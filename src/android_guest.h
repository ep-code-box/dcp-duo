/* Android arm64: the PS4 game's x86-64 code runs in embedded Box64 (android/README.md). */
#ifndef DCP_ANDROID_GUEST_H
#define DCP_ANDROID_GUEST_H
#include <stddef.h>
#include <stdint.h>
#include <signal.h>
#ifdef __cplusplus
extern "C" {
#endif
#if defined(__aarch64__)
#define DCP_BOX64 1
void dcp_android_guest_init(void);
/* Guest x86 code: executable for Box64, never for the host. */
void dcp_android_guest_code(void *address, size_t size);
/* Host function -> address guest code can call (a Box64 bridge). */
uintptr_t dcp_android_host_callable(uintptr_t host_function, const char *name);
/* The calling host thread's guest TLS base (GS and FS of its Box64 context). */
void dcp_android_set_guest_tls(void *base);
/* entry(arg0, arg1) as guest code with rsp = top. */
void dcp_android_enter_on_stack(void *entry, void *arg0, void *arg1, void *top);
/* Context of a guest thread on a given guest stack, made current for the calling host thread. */
void *dcp_android_thread_context(void *stack, size_t size);
void *dcp_android_current_context(void);
void dcp_android_set_current_context(void *context);
/* Installs handler for SIGSEGV/SIGBUS/SIGILL in front of Box64's own. */
void dcp_android_install_fault_handler(void (*handler)(int, siginfo_t *, void *));
/* In the port's fault handler: a host call into guest code, or a fault Box64 owns. 1: handled, resume. */
int dcp_android_fault(int sig, siginfo_t *info, void *context);
uint64_t dcp_android_counter(void);
/* ADPF (Android performance hints): the calling thread joins the frame-thread session, whose work
 * each presented frame is reported against a 60 fps target so the scheduler gives it fast cores. */
void dcp_adpf_add_current_thread(const char *name);
void dcp_adpf_frame(void);
/* The display's latest vsync (CLOCK_MONOTONIC) and refresh period; 0 until known. */
int dcp_vsync_get(int64_t *last_ns, int64_t *period_ns);
void dcp_vsync_set_tick(int64_t ns);
int64_t dcp_vsync_tick(void);
#endif
#ifdef __cplusplus
}
#endif
#endif
