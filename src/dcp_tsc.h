/* Time stamp counter: rdtsc on x86-64, the generic timer (cntvct_el0) on arm64. */
#ifndef DCP_TSC_H
#define DCP_TSC_H
#include <stdint.h>
#if defined(__aarch64__)
static inline uint64_t dcp_rdtsc(void) {
    uint64_t v;
    __asm__ volatile("isb\n mrs %0, cntvct_el0" : "=r"(v));
    return v;
}
static inline void dcp_cpu_relax(void) { __asm__ volatile("yield"); }
#else
#include <x86intrin.h>
static inline uint64_t dcp_rdtsc(void) { return __rdtsc(); }
static inline void dcp_cpu_relax(void) { _mm_pause(); }
#endif
#endif
