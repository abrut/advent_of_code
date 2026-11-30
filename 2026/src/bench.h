#ifndef AOC_BENCH_H
#define AOC_BENCH_H

// this file is generated

#if defined(__linux__) && !defined(_POSIX_C_SOURCE)
#define _POSIX_C_SOURCE 199309L
#endif

#include <stdint.h>
#include <stdio.h>
#include <time.h>

static uint64_t bench_t0 = 0;

static inline uint64_t bench_now_ns(void)
{
#if defined(CLOCK_MONOTONIC)
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (uint64_t)ts.tv_sec * 1000000000ULL + (uint64_t)ts.tv_nsec;
#else
    struct timespec ts;
    timespec_get(&ts, TIME_UTC);
    return (uint64_t)ts.tv_sec * 1000000000ULL + (uint64_t)ts.tv_nsec;
#endif
}

static inline void bench_print(const char *label, uint64_t dt)
{
    if (dt < 1000ULL)
        printf("[%-6s] %llu ns\n", label, (unsigned long long)dt);
    else if (dt < 1000000ULL)
        printf("[%-6s] %.2f us\n", label, (double)dt / 1e3);
    else
        printf("[%-6s] %.3f ms\n", label, (double)dt / 1e6);
}

static inline uint64_t tic(void)
{
    bench_t0 = bench_now_ns();
    return bench_t0;
}

static inline void toc(const char *label)
{
    bench_print(label, bench_now_ns() - bench_t0);
}

static inline void toc_from(uint64_t start_ns, const char *label)
{
    bench_print(label, bench_now_ns() - start_ns);
}

#endif /* AOC_BENCH_H */
