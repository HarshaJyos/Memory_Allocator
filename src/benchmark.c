#include "platform.h"
#include "allocator.h"
#include "debug.h"
#include <stdio.h>
#include <stdlib.h>

/**
 * @file benchmark.c
 * @brief Performance benchmarking logic.
 */

void run_benchmark(int iterations) {
    mem_timer_t timer;
    void** ptrs = malloc(sizeof(void*) * iterations);
    
    mem_log(LOG_INFO, "Starting benchmark with %d iterations...", iterations);
    
    mem_timer_start(&timer);
    
    /* Allocation phase */
    for (int i = 0; i < iterations; i++) {
        ptrs[i] = mem_alloc((rand() % 256) + 16);
    }
    
    /* Free phase (shuffled/random) */
    for (int i = 0; i < iterations; i++) {
        int idx = rand() % iterations;
        if (ptrs[idx]) {
            mem_free(ptrs[idx]);
            ptrs[idx] = NULL;
        }
    }
    
    double elapsed = mem_timer_elapsed_ms(&timer);
    
    printf("\n--- Benchmark Results ---\n");
    printf("Iterations:     %d\n", iterations);
    printf("Total Time:      %.3f ms\n", elapsed);
    printf("Throughput:      %.2f ops/sec\n", (iterations * 2) / (elapsed / 1000.0));
    printf("-------------------------\n");
    
    free(ptrs);
}
