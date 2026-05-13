#ifndef PLATFORM_H
#define PLATFORM_H

/**
 * @file platform.h
 * @brief Platform-specific abstractions for Windows.
 */

#include <windows.h>
#include <stdint.h>
#include <stdbool.h>

/* --- Synchronization --- */
typedef CRITICAL_SECTION mem_mutex_t;

static inline void mem_mutex_init(mem_mutex_t* mutex) {
    InitializeCriticalSection(mutex);
}

static inline void mem_mutex_lock(mem_mutex_t* mutex) {
    EnterCriticalSection(mutex);
}

static inline void mem_mutex_unlock(mem_mutex_t* mutex) {
    LeaveCriticalSection(mutex);
}

static inline void mem_mutex_destroy(mem_mutex_t* mutex) {
    DeleteCriticalSection(mutex);
}

/* --- Timing --- */
typedef struct {
    LARGE_INTEGER start;
    LARGE_INTEGER frequency;
} mem_timer_t;

static inline void mem_timer_start(mem_timer_t* timer) {
    QueryPerformanceFrequency(&timer->frequency);
    QueryPerformanceCounter(&timer->start);
}

static inline double mem_timer_elapsed_ms(mem_timer_t* timer) {
    LARGE_INTEGER end;
    QueryPerformanceCounter(&end);
    return (double)(end.QuadPart - timer->start.QuadPart) * 1000.0 / (double)timer->frequency.QuadPart;
}

#endif /* PLATFORM_H */
