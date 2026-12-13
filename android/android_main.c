/* Android entry: SDLActivity loads libmain.so and calls SDL_main. The game folders live in the app's external files
 * directory (/sdcard/Android/data/<package>/files): app0, image/CUSA10209-1.00 (boot.bin, content.bin), user, logs.
 * files/env.txt (NAME=value lines) sets environment variables first, e.g. BOX64_* or DCP_* switches. */
#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>
#include <pthread.h>
#include <android/log.h>
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

int dcp_loader_main(int argc, char **argv);

static void load_env(const char *base) {
    char path[1024], line[1024];
    snprintf(path, sizeof(path), "%s/env.txt", base);
    FILE *f = fopen(path, "r");
    if (!f) return;
    while (fgets(line, sizeof(line), f)) {
        line[strcspn(line, "\r\n")] = 0;
        char *eq = strchr(line, '=');
        if (line[0] == '#' || !eq) continue;
        *eq = 0;
        setenv(line, eq + 1, 1);
        __android_log_print(ANDROID_LOG_INFO, "dcp", "env %s=%s", line, eq + 1);
    }
    fclose(f);
}

/* stdout/stderr also go to logcat (tag dcp) until the runtime log takes over. */
static int log_pipe[2];
static void *log_thread(void *arg) {
    (void)arg;
    char buffer[2048];
    ssize_t n;
    while ((n = read(log_pipe[0], buffer, sizeof(buffer) - 1)) > 0) {
        buffer[n] = 0;
        __android_log_write(ANDROID_LOG_INFO, "dcp", buffer);
    }
    return NULL;
}

extern void dcp_dbg_mem_start(const char *root);

int SDL_main(int argc, char **argv) {
    (void)argc; (void)argv;
    const char *base = SDL_GetAndroidExternalStoragePath();
    if (!base) {
        __android_log_print(ANDROID_LOG_ERROR, "dcp", "no external storage path: %s", SDL_GetError());
        return 1;
    }
    static char root[1024], boot[1200], content[1200], app0[1200], user[1200], logs[1200];
    snprintf(root, sizeof(root), "%s", base);
    load_env(root);
    setenv("DCP_FILES", root, 1);
    snprintf(boot, sizeof(boot), "%s/image/CUSA10209-1.00/boot.bin", root);
    snprintf(content, sizeof(content), "%s/image/CUSA10209-1.00/content.bin", root);
    snprintf(app0, sizeof(app0), "%s/app0", root);
    snprintf(user, sizeof(user), "%s/user", root);
    snprintf(logs, sizeof(logs), "%s/logs", root);
    mkdir(user, 0755);
    dcp_dbg_mem_start(root);
    mkdir(logs, 0755);
    if (!pipe(log_pipe)) {
        pthread_t thread;
        setvbuf(stdout, NULL, _IOLBF, 0);
        dup2(log_pipe[1], 1);
        dup2(log_pipe[1], 2);
        pthread_create(&thread, NULL, log_thread, NULL);
        pthread_detach(thread);
    }
    __android_log_print(ANDROID_LOG_INFO, "dcp", "Android: boot=%s app0=%s", boot, app0);
    char *args[] = {"dragons_crown_pro", boot, "--content-profile", content, "--app0", app0, "--user", user,
                    "--logs", logs, "--dcp-skip-launcher", NULL};
    return dcp_loader_main((int)(sizeof(args) / sizeof(*args)) - 1, args);
}
