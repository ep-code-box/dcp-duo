/* Android arm64: glue between the port's runtime and the embedded Box64 (android/README.md).
 * Guest -> host: guest code calls host functions directly; Box64 (box64embed patch) turns any jump into host code into
 * a native call with SysV arguments moved to AAPCS64 registers. Imports go through bridges, which the dynarec calls
 * without leaving the translated code.
 * Host -> guest: guest pages are never executable for the host, so a host call into guest code faults on the first
 * instruction fetch; the fault handler continues in dcp_guest_call_trampoline, which runs the function in Box64. */
#define _GNU_SOURCE
#include "android_guest.h"
#if defined(DCP_BOX64)
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ucontext.h>
#include <dlfcn.h>
#include <signal.h>
#include <unistd.h>
#include <android/log.h>
#include <sys/mman.h>
#include "box64embed.h"
#include "guest_cpu.h"
#include "guest_hook.h"
#include "character_highlight.h"

/* box64_embed_call maps x[0..5] to SysV registers, x[6..7] and later arguments to the guest stack. */
uint64_t guest_call_xmm(uintptr_t entry, const uint64_t *args, unsigned count,
                        const uint64_t *xmm, unsigned xmm_count) {
    if (!entry || count > GUEST_CALL_MAX_ARGS || xmm_count > GUEST_CALL_MAX_XMM) return 0;
    uint64_t x[GUEST_CALL_MAX_ARGS] = {0}, q[GUEST_CALL_MAX_XMM][2] = {{0}}, out[6];
    if (count) memcpy(x, args, count * sizeof(*args));
    for (unsigned i = 0; i < xmm_count; ++i) q[i][0] = xmm[i];
    box64_embed_call(box64_embed_current(), entry, x, xmm_count ? q : NULL, x + 8,
                     count > 8 ? (int)count - 8 : 0, out);
    return out[0];
}
uint64_t guest_call(uintptr_t entry, const uint64_t *args, unsigned count) {
    return guest_call_xmm(entry, args, count, NULL, 0);
}

void dcp_guest_call_trampoline(void);
void dcp_guest_call_c(uintptr_t target, const uint64_t *x, const void *q, const uint64_t *stack, uint64_t *out);
__asm__(".text\n.globl dcp_guest_call_trampoline\n.type dcp_guest_call_trampoline,%function\n"
        "dcp_guest_call_trampoline:\n"
        " stp x29, x30, [sp, -16]!\n mov x29, sp\n sub sp, sp, #240\n"
        " stp x0, x1, [sp]\n stp x2, x3, [sp, 16]\n stp x4, x5, [sp, 32]\n stp x6, x7, [sp, 48]\n"
        " stp q0, q1, [sp, 64]\n stp q2, q3, [sp, 96]\n stp q4, q5, [sp, 128]\n stp q6, q7, [sp, 160]\n"
        " mov x0, x16\n mov x1, sp\n add x2, sp, 64\n add x3, x29, 16\n add x4, sp, 192\n"
        " bl dcp_guest_call_c\n"
        " ldp x0, x1, [sp, 192]\n ldp q0, q1, [sp, 208]\n"
        " mov sp, x29\n ldp x29, x30, [sp], 16\n ret\n"
        ".size dcp_guest_call_trampoline,.-dcp_guest_call_trampoline\n");

static uint64_t guest_calls;
void dcp_guest_call_c(uintptr_t target, const uint64_t *x, const void *q, const uint64_t *stack, uint64_t *out) {
    __atomic_add_fetch(&guest_calls, 1, __ATOMIC_RELAXED);
    box64_embed_call(box64_embed_current(), target, x, q, stack, 8, out);
}
uint64_t dcp_android_counter(void) { return guest_calls; }

void dcp_android_guest_init(void) {
    /* Box64 settings for this game unless the environment (env.txt) says otherwise. */
    setenv("BOX64_NOBANNER", "0", 0);
    setenv("BOX64_LOG", "1", 0);
    setenv("BOX64_DYNAREC_CALLRET", "0", 0);
    setenv("BOX64_AVX", "1", 0);
    box64_embed_init();
    guest_hooks_set_guest_call(guest_call);
    guest_hooks_set_guest_call_xmm(guest_call_xmm);
    character_highlight_set_game_call(guest_hook_call);
}
void dcp_android_guest_code(void *address, size_t size) { box64_embed_add_guest_code((uintptr_t)address, size); }
uintptr_t dcp_android_host_callable(uintptr_t fn, const char *name) {
    return fn ? box64_embed_bridge((void *)fn, name) : 0;
}
void dcp_android_set_guest_tls(void *base) {
    x64emu_t *emu = box64_embed_current();
    box64_embed_set_segment(emu, 0, (uintptr_t)base);
    box64_embed_set_segment(emu, 1, (uintptr_t)base);
}
void dcp_android_copy_tls(void *to, void *from) {
    if (!to || !from) return;
    box64_embed_set_segment(to, 0, box64_embed_get_segment(from, 0));
    box64_embed_set_segment(to, 1, box64_embed_get_segment(from, 1));
}
void *dcp_android_current_context(void) { return box64_embed_current(); }
void dcp_android_set_current_context(void *context) { box64_embed_set_current(context); }
void *dcp_android_thread_context(void *stack, size_t size) {
    x64emu_t *emu = box64_embed_new_emu(stack, size);
    box64_embed_set_current(emu);
    return emu;
}
void dcp_android_enter_on_stack(void *entry, void *arg0, void *arg1, void *top) {
    x64emu_t *emu = box64_embed_current();
    uintptr_t saved = box64_embed_get_rsp(emu);
    box64_embed_set_rsp(emu, ((uintptr_t)top) & ~(uintptr_t)15);
    uint64_t x[8] = {(uint64_t)(uintptr_t)arg0, (uint64_t)(uintptr_t)arg1, 0, 0, 0, 0, 0, 0}, out[6];
    box64_embed_call(emu, (uintptr_t)entry, x, NULL, NULL, 0, out);
    box64_embed_set_rsp(emu, saved);
}

static struct sigaction box64_actions[32];
void dcp_android_install_fault_handler(void (*handler)(int, siginfo_t *, void *)) {
    static const int signals[] = {SIGSEGV, SIGBUS, SIGILL, SIGABRT};
    for (unsigned i = 0; i < sizeof(signals) / sizeof(*signals); ++i) {
        struct sigaction ours = {0};
        sigaction(signals[i], NULL, &box64_actions[signals[i]]);
        ours.sa_sigaction = handler;
        ours.sa_flags = SA_SIGINFO | SA_ONSTACK | SA_NODEFER | SA_RESTART;
        sigemptyset(&ours.sa_mask);
        sigaction(signals[i], &ours, NULL);
    }
}
int dcp_android_fault(int sig, siginfo_t *info, void *context) {
    ucontext_t *uc = context;
    uintptr_t pc = (uintptr_t)uc->uc_mcontext.pc;
    if (sig == SIGSEGV && pc == (uintptr_t)info->si_addr && box64_embed_is_guest_code(pc)) {
        uc->uc_mcontext.regs[16] = pc;
        uc->uc_mcontext.pc = (uint64_t)(uintptr_t)dcp_guest_call_trampoline;
        return 1;
    }
    if (sig == SIGABRT) {
        /* An abort (libc heap checks, driver asserts): Box64 takes it over and debuggerd writes no tombstone, so
         * the host call chain is logged here, by frame pointers from the aborting frame. */
        uintptr_t fp = (uintptr_t)uc->uc_mcontext.regs[29];
        uintptr_t pcs[32];
        int n = 0;
        pcs[n++] = pc;
        pcs[n++] = (uintptr_t)uc->uc_mcontext.regs[30];
        for (int i = 0; i < 30 && n < 32 && fp && !(fp & 15); ++i) {
            uintptr_t next = ((uintptr_t *)fp)[0], ret = ((uintptr_t *)fp)[1];
            if (!ret) break;
            pcs[n++] = ret;
            if (next <= fp) break;
            fp = next;
        }
        printf("Abort: host call chain (thread %d)\n", gettid());
        for (int i = 0; i < n; ++i) {
            Dl_info d = {0};
            dladdr((void *)pcs[i], &d);
            const char *lib = d.dli_fname ? strrchr(d.dli_fname, '/') : NULL;
            printf("  #%02d %#lx %s+%#lx %s+%#lx\n", i, (unsigned long)pcs[i], lib ? lib + 1 : "?",
                   (unsigned long)(pcs[i] - (uintptr_t)d.dli_fbase), d.dli_sname ? d.dli_sname : "?",
                   (unsigned long)(pcs[i] - (uintptr_t)d.dli_saddr));
            __android_log_print(ANDROID_LOG_ERROR, "dcp", "abort #%02d %s+%#lx %s", i, lib ? lib + 1 : "?",
                                (unsigned long)(pcs[i] - (uintptr_t)d.dli_fbase), d.dli_sname ? d.dli_sname : "?");
        }
        fflush(stdout);
    }
    {
        /* Everything not ours goes to Box64; record where, since Box64 reports host addresses as "???". */
        Dl_info a = {0}, l = {0};
        uintptr_t lr = (uintptr_t)uc->uc_mcontext.regs[30];
        dladdr((void *)pc, &a);
        dladdr((void *)lr, &l);
        __android_log_print(ANDROID_LOG_WARN, "dcp",
                            "signal %d at pc %#lx (%s+%#lx %s) lr %#lx (%s+%#lx %s) addr %p code %d", sig,
                            (unsigned long)pc, a.dli_fname ? a.dli_fname : "?",
                            (unsigned long)(pc - (uintptr_t)a.dli_fbase), a.dli_sname ? a.dli_sname : "",
                            (unsigned long)lr, l.dli_fname ? l.dli_fname : "?",
                            (unsigned long)(lr - (uintptr_t)l.dli_fbase), l.dli_sname ? l.dli_sname : "",
                            info->si_addr, info->si_code);
    }
    struct sigaction *next = &box64_actions[sig];
    if ((next->sa_flags & SA_SIGINFO) && next->sa_sigaction) {
        next->sa_sigaction(sig, info, context);
        return 1;
    }
    return 0;
}

/* ADPF frame-thread session. Threads join as they start; the session is recreated with the full
 * list (API 33 has no setThreads). Each frame reports the largest CPU time any frame thread used
 * since the last frame. */
#include <android/performance_hint.h>
#include <sched.h>
#include <pthread.h>
#include <time.h>
#include <unistd.h>
#define ADPF_MAX 8
static pthread_mutex_t adpf_lock = PTHREAD_MUTEX_INITIALIZER;
static int32_t adpf_tids[ADPF_MAX];
static clockid_t adpf_clocks[ADPF_MAX];
static int64_t adpf_last[ADPF_MAX];
static int adpf_count;
static APerformanceHintSession *adpf_session;
static const int64_t adpf_target_ns = 16666667;

static int64_t adpf_now(clockid_t clock) {
    struct timespec ts;
    if (clock_gettime(clock, &ts)) return -1;
    return (int64_t)ts.tv_sec * 1000000000 + ts.tv_nsec;
}

void dcp_adpf_add_current_thread(const char *name) {
    /* The GPU command processor (the busiest thread: it turns the game's PM4 commands into Vulkan) gets the
     * fastest core to itself; the other frame threads, the game's main thread included (mostly waiting for the
     * vblank), share the performance cores (3-6 on the Duo's Snapdragon). */
    {
        cpu_set_t set;
        CPU_ZERO(&set);
        const int cores = (int)sysconf(_SC_NPROCESSORS_CONF);
        if (!strcmp(name, "shadPS4:GpuCommandProcessor")) {
            CPU_SET(cores - 1, &set);
        } else {
            for (int c = cores / 2 - 1; c < cores - 1; ++c) CPU_SET(c, &set);
        }
        if (cores >= 8) sched_setaffinity(0, sizeof(set), &set);
    }
    APerformanceHintManager *manager = APerformanceHint_getManager();
    if (!manager) return;
    pthread_mutex_lock(&adpf_lock);
    if (adpf_count < ADPF_MAX) {
        adpf_tids[adpf_count] = gettid();
        if (pthread_getcpuclockid(pthread_self(), &adpf_clocks[adpf_count])) adpf_clocks[adpf_count] = (clockid_t)-1;
        adpf_last[adpf_count] = adpf_now(adpf_clocks[adpf_count]);
        ++adpf_count;
        APerformanceHintSession *old = adpf_session;
        adpf_session = APerformanceHint_createSession(manager, adpf_tids, (size_t)adpf_count, adpf_target_ns);
        if (old) APerformanceHint_closeSession(old);
        printf("ADPF: %s joined, hint session for %d frame threads %s\n", name, adpf_count,
               adpf_session ? "started" : "unavailable");
    }
    pthread_mutex_unlock(&adpf_lock);
}

void dcp_adpf_frame(void) {
    pthread_mutex_lock(&adpf_lock);
    int64_t work = 0;
    for (int i = 0; i < adpf_count; ++i) {
        const int64_t now = adpf_now(adpf_clocks[i]);
        if (now < 0) continue;
        const int64_t used = now - adpf_last[i];
        adpf_last[i] = now;
        if (used > work) work = used;
    }
    if (adpf_session && work > 0) APerformanceHint_reportActualWorkDuration(adpf_session, work);
    pthread_mutex_unlock(&adpf_lock);
}
#endif

/* ---- Display vsync ---------------------------------------------------------------------------------------------
 * The emulated vblank is a timer; left free-running it drifts against the display, and every time it crosses a
 * refresh one frame is shown for 8 ms and the next for 25 ms (120 Hz panel). A Choreographer thread records the
 * display's vsync times so the vblank timer can keep to them. */
#include <android/choreographer.h>
#include <android/looper.h>
#include <stdatomic.h>
static _Atomic int64_t vsync_last_ns, vsync_period_ns;
static void vsync_frame(int64_t frame_ns, void *data) {
    atomic_store_explicit(&vsync_last_ns, frame_ns, memory_order_release);
    AChoreographer_postFrameCallback64((AChoreographer *)data, vsync_frame, data);
}
static void vsync_rate(int64_t period_ns, void *data) {
    (void)data;
    atomic_store_explicit(&vsync_period_ns, period_ns, memory_order_release);
    printf("Vsync: display period %.3f ms\n", period_ns / 1e6);
}
static void *vsync_thread(void *arg) {
    (void)arg;
    pthread_setname_np(pthread_self(), "dcp:vsync");
    ALooper_prepare(0);
    AChoreographer *c = AChoreographer_getInstance();
    if (!c) { printf("Vsync: no Choreographer\n"); return NULL; }
    AChoreographer_registerRefreshRateCallback(c, vsync_rate, NULL);
    AChoreographer_postFrameCallback64(c, vsync_frame, c);
    for (;;) ALooper_pollOnce(-1, NULL, NULL, NULL);
    return NULL;
}
static void vsync_start(void) {
    pthread_t t;
    if (!pthread_create(&t, NULL, vsync_thread, NULL)) pthread_detach(t);
}
/* The vsync the current vblank tick was aligned to (0: not aligned), for the presenter's desired present time. */
static _Atomic int64_t vsync_tick_ns;
void dcp_vsync_set_tick(int64_t ns) { atomic_store_explicit(&vsync_tick_ns, ns, memory_order_release); }
int64_t dcp_vsync_tick(void) { return atomic_load_explicit(&vsync_tick_ns, memory_order_acquire); }
int dcp_vsync_get(int64_t *last_ns, int64_t *period_ns) {
    static pthread_once_t once = PTHREAD_ONCE_INIT;
    pthread_once(&once, vsync_start);
    *last_ns = atomic_load_explicit(&vsync_last_ns, memory_order_acquire);
    *period_ns = atomic_load_explicit(&vsync_period_ns, memory_order_acquire);
    return *last_ns > 0 && *period_ns > 0;
}
