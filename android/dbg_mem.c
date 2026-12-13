/* Development aid: searches this process's memory (the guest's memory is part of it) on request and writes what it finds
 * beside the game's files, so game structures can be located while the game runs. Idle unless <files>/dbg/req.txt exists.
 *
 *   find <hex bytes> [context bytes]    every match in readable private memory, with the bytes around it
 *   ascii <text> [context bytes]        the same for a string
 *   dump <hex address> <length>         raw bytes
 *
 * Results: dbg/out.txt (a line per match: address, region) and dbg/hit_<n>.bin (the context, the match at offset
 * `before`, the first 256 bytes before it). req.txt is removed when it has been handled. */
#define _GNU_SOURCE
#include <android/log.h>
#include <ctype.h>
#include <fcntl.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

#define MAX_HITS 96
#define CHUNK (1u << 20)
/* Guest addresses sit below this; the host keeps a second view of the whole memfd far above it. */
#define GUEST_TOP 0x4000000000ul

static char dir[1100];

/* Reading a page of the sparse guest memfd that was never written allocates it: a scan over the whole reservation
 * fills the device's memory and the system kills the game. Only pages already resident are read. */
static unsigned char residency[CHUNK / 4096 + 1];
static int resident_any(unsigned long a, size_t n) {
    if (mincore((void *)a, n, residency)) return 0;
    for (size_t i = 0; i < (n + 4095) / 4096; i++)
        if (residency[i] & 1) return 1;
    return 0;
}
static int page_resident(unsigned long a, unsigned long chunk_base) { return residency[(a - chunk_base) / 4096] & 1; }

static int parse_hex(const char *s, unsigned char *out, int max) {
    int n = 0;
    while (*s && n < max) {
        while (*s == ' ') s++;
        if (!isxdigit((unsigned char)s[0]) || !isxdigit((unsigned char)s[1])) break;
        char two[3] = {s[0], s[1], 0};
        out[n++] = (unsigned char)strtoul(two, NULL, 16);
        s += 2;
    }
    return n;
}

static void search(const unsigned char *needle, int len, int context, FILE *out) {
    FILE *maps = fopen("/proc/self/maps", "r");
    int mem = open("/proc/self/mem", O_RDONLY);
    if (!maps || mem < 0) { fprintf(out, "cannot open maps/mem\n"); return; }
    unsigned char *buf = malloc(CHUNK + 4096);
    char line[512];
    int hits = 0;
    const int before = 256;
    while (fgets(line, sizeof line, maps) && hits < MAX_HITS) {
        unsigned long lo, hi;
        char perms[8] = "", path[400] = "";
        if (sscanf(line, "%lx-%lx %7s %*s %*s %*s %399[^\n]", &lo, &hi, perms, path) < 3) continue;
        if (perms[0] != 'r') continue;
        const char *p = path;
        while (*p == ' ') p++;
        /* The guest's memory is a shared memfd mapped at its guest addresses (plus one host view of all of it, skipped). */
        if (perms[3] == 's' && !(strstr(p, "dcp-guest-memory") && lo < GUEST_TOP)) continue;
        if (!strncmp(p, "/dev", 4) || !strncmp(p, "/system", 7) || !strncmp(p, "/apex", 5) || !strncmp(p, "/vendor", 7) ||
            strstr(p, ".so") || strstr(p, "dmabuf") || strstr(p, "kgsl"))
            continue;
        for (unsigned long a = lo; a < hi && hits < MAX_HITS; a += CHUNK) {
            size_t want = hi - a < CHUNK + 4096 ? hi - a : CHUNK + 4096;
            const int shared = perms[3] == 's';
            if (shared && !resident_any(a, want)) continue;
            if (shared) { /* zero the pages that are not resident instead of reading them */
                for (size_t pg = 0; pg < want; pg += 4096) {
                    size_t len2 = want - pg < 4096 ? want - pg : 4096;
                    if (page_resident(a + pg, a)) { if (pread(mem, buf + pg, len2, (off_t)(a + pg)) != (ssize_t)len2) memset(buf + pg, 0, len2); }
                    else memset(buf + pg, 0, len2);
                }
            }
            ssize_t got = shared ? (ssize_t)want : pread(mem, buf, want, (off_t)a);
            if (got < len) continue;
            for (ssize_t i = 0; i + len <= got && i < (ssize_t)CHUNK && hits < MAX_HITS; i++) {
                if (buf[i] != needle[0] || memcmp(buf + i, needle, (size_t)len)) continue;
                unsigned long at = a + (unsigned long)i;
                unsigned char *ctx = malloc((size_t)(before + context));
                ssize_t c = pread(mem, ctx, (size_t)(before + context), (off_t)(at - before));
                char name[1200];
                snprintf(name, sizeof name, "%s/hit_%d.bin", dir, hits);
                FILE *f = fopen(name, "wb");
                if (f) { if (c > 0) fwrite(ctx, 1, (size_t)c, f); fclose(f); chmod(name, 0666); }
                free(ctx);
                fprintf(out, "hit %d at 0x%lx (%s %s) context %zd\n", hits, at, perms, p, c);
                hits++;
            }
        }
    }
    fprintf(out, "%d hits\n", hits);
    free(buf);
    fclose(maps);
    close(mem);
}

/* Guest regions (memfd mappings at guest addresses): calls fn for each. */
static void guest_regions(void (*fn)(unsigned long lo, unsigned long hi, void *arg), void *arg) {
    FILE *maps = fopen("/proc/self/maps", "r");
    char line[512];
    while (maps && fgets(line, sizeof line, maps)) {
        unsigned long lo, hi;
        char perms[8] = "", path[400] = "";
        if (sscanf(line, "%lx-%lx %7s %*s %*s %*s %399[^\n]", &lo, &hi, perms, path) < 3) continue;
        if (perms[0] != 'r' || perms[1] != 'w' || !strstr(path, "dcp-guest-memory") || lo >= GUEST_TOP) continue;
        fn(lo, hi, arg);
    }
    if (maps) fclose(maps);
}

struct snap_ctx { FILE *index, *data, *out; int mem; unsigned long total; };

static void snap_region(unsigned long lo, unsigned long hi, void *arg) {
    struct snap_ctx *c = arg;
    unsigned char *buf = malloc(CHUNK);
    for (unsigned long a = lo; a < hi; a += CHUNK) {
        size_t n = hi - a < CHUNK ? hi - a : CHUNK;
        memset(buf, 0, n);
        if (resident_any(a, n))
            for (size_t pg = 0; pg < n; pg += 4096) {
                size_t len2 = n - pg < 4096 ? n - pg : 4096;
                if (page_resident(a + pg, a) && pread(c->mem, buf + pg, len2, (off_t)(a + pg)) != (ssize_t)len2)
                    memset(buf + pg, 0, len2);
            }
        fwrite(buf, 1, n, c->data);
    }
    fprintf(c->index, "%lx %lx\n", lo, hi);
    c->total += hi - lo;
    free(buf);
}

/* snap <name>: every writable guest region into dbg/snap_<name>.bin, the ranges into dbg/snap_<name>.idx. */
static void snapshot(const char *name, FILE *out) {
    char idx[1200], dat[1200];
    snprintf(idx, sizeof idx, "%s/snap_%s.idx", dir, name);
    snprintf(dat, sizeof dat, "%s/snap_%s.bin", dir, name);
    struct snap_ctx c = {fopen(idx, "w"), fopen(dat, "wb"), out, open("/proc/self/mem", O_RDONLY), 0};
    if (!c.index || !c.data || c.mem < 0) { fprintf(out, "snap: cannot open files\n"); return; }
    guest_regions(snap_region, &c);
    fclose(c.index);
    fclose(c.data);
    close(c.mem);
    chmod(idx, 0666);
    fprintf(out, "snap %s: %lu MiB\n", name, c.total >> 20);
}

/* diff <a> <b> [<c>]: 32-bit words that differ between snapshots a and b (and, with c, that also equal b in c, or
 * differ again: "c=" keeps words unchanged from b to c, "c!" those changed again). Lists up to 4000 words; values
 * under 65536 first, as flags and counters are. */
static void diff(const char *a, const char *b, const char *c, FILE *out) {
    char ia[1200], da[1200], db[1200], dc[1200];
    snprintf(ia, sizeof ia, "%s/snap_%s.idx", dir, a);
    snprintf(da, sizeof da, "%s/snap_%s.bin", dir, a);
    snprintf(db, sizeof db, "%s/snap_%s.bin", dir, b);
    int keep_same = 0;
    if (c && *c) {
        char name[64];
        snprintf(name, sizeof name, "%s", c);
        size_t l = strlen(name);
        keep_same = name[l - 1] == '=';
        name[l - 1] = 0;
        snprintf(dc, sizeof dc, "%s/snap_%s.bin", dir, name);
    }
    FILE *fi = fopen(ia, "r"), *fa = fopen(da, "rb"), *fb = fopen(db, "rb"), *fc = c && *c ? fopen(dc, "rb") : NULL;
    if (!fi || !fa || !fb || (c && *c && !fc)) { fprintf(out, "diff: missing snapshot\n"); goto done; }
    unsigned long lo, hi, small = 0, large = 0;
    unsigned char *ba = malloc(CHUNK), *bb = malloc(CHUNK), *bc = malloc(CHUNK);
    while (fscanf(fi, "%lx %lx", &lo, &hi) == 2) {
        for (unsigned long at = lo; at < hi; at += CHUNK) {
            size_t n = hi - at < CHUNK ? hi - at : CHUNK;
            if (fread(ba, 1, n, fa) != n || fread(bb, 1, n, fb) != n) goto stop;
            if (fc && fread(bc, 1, n, fc) != n) goto stop;
            if (!memcmp(ba, bb, n)) continue;
            for (size_t i = 0; i + 4 <= n; i += 4) {
                unsigned va, vb, vc = 0;
                memcpy(&va, ba + i, 4);
                memcpy(&vb, bb + i, 4);
                if (va == vb) continue;
                if (fc) {
                    memcpy(&vc, bc + i, 4);
                    if (keep_same ? vc != vb : vc == vb) continue;
                }
                const int is_small = va < 65536 && vb < 65536;
                if (is_small ? small < 3000 : large < 1000) {
                    if (fc) fprintf(out, "%lx %x %x %x\n", at + i, va, vb, vc);
                    else fprintf(out, "%lx %x %x\n", at + i, va, vb);
                }
                if (is_small) small++; else large++;
            }
        }
    }
stop:
    fprintf(out, "changed words: %lu small, %lu large\n", small, large);
    free(ba); free(bb); free(bc);
done:
    if (fi) fclose(fi);
    if (fa) fclose(fa);
    if (fb) fclose(fb);
    if (fc) fclose(fc);
}

static void handle(const char *line, FILE *out) {
    char cmd[16] = "";
    int off = 0;
    if (sscanf(line, "%15s %n", cmd, &off) < 1) return;
    const char *arg = line + off;
    unsigned char needle[256];
    if (!strcmp(cmd, "find") || !strcmp(cmd, "ascii")) {
        int len, context = 512;
        char *end = NULL;
        if (!strcmp(cmd, "find")) {
            len = parse_hex(arg, needle, sizeof needle);
            const char *tail = arg;
            while (*tail && (isxdigit((unsigned char)*tail) || *tail == ' ')) tail++;
            (void)tail;
        } else {
            len = (int)strcspn(arg, "\n");
            if (len > 255) len = 255;
            memcpy(needle, arg, (size_t)len);
        }
        (void)end;
        if (len <= 0) { fprintf(out, "empty needle\n"); return; }
        fprintf(out, "%s: %d bytes\n", cmd, len);
        search(needle, len, context, out);
    } else if (!strcmp(cmd, "snap")) {
        char name[64] = "";
        if (sscanf(arg, "%63s", name) == 1) snapshot(name, out);
    } else if (!strcmp(cmd, "diff")) {
        char a[64] = "", b[64] = "", c[64] = "";
        if (sscanf(arg, "%63s %63s %63s", a, b, c) >= 2) diff(a, b, c, out);
    } else if (!strcmp(cmd, "dump")) {
        unsigned long addr = 0, n = 0;
        if (sscanf(arg, "%lx %lu", &addr, &n) == 2 && n && n <= (64ul << 20)) {
            int mem = open("/proc/self/mem", O_RDONLY);
            unsigned char *b = malloc(n);
            ssize_t got = mem >= 0 ? pread(mem, b, n, (off_t)addr) : -1;
            char name[1200];
            snprintf(name, sizeof name, "%s/dump_%lx.bin", dir, addr);
            FILE *f = fopen(name, "wb");
            if (f && got > 0) fwrite(b, 1, (size_t)got, f);
            if (f) { fclose(f); chmod(name, 0666); }
            fprintf(out, "dumped %zd bytes from 0x%lx\n", got, addr);
            free(b);
            if (mem >= 0) close(mem);
        }
    }
}

static void *watch(void *unused) {
    (void)unused;
    char req[1200], res[1200];
    umask(0); /* results readable by adb shell */
    snprintf(req, sizeof req, "%s/req.txt", dir);
    snprintf(res, sizeof res, "%s/out.txt", dir);
    for (;;) {
        sleep(1);
        FILE *in = fopen(req, "r");
        if (!in) continue;
        char lines[8][600];
        int n = 0;
        while (n < 8 && fgets(lines[n], sizeof lines[n], in)) n++;
        fclose(in);
        unlink(req);
        FILE *out = fopen(res, "w");
        if (!out) continue;
        for (int i = 0; i < n; i++) handle(lines[i], out);
        fprintf(out, "done\n");
        fclose(out);
        chmod(res, 0666);
    }
    return NULL;
}

void dcp_dbg_mem_start(const char *root) {
    snprintf(dir, sizeof dir, "%s/dbg", root);
    mkdir(dir, 0777);
    chmod(dir, 0777);
    pthread_t t;
    if (!pthread_create(&t, NULL, watch, NULL)) pthread_detach(t);
}
