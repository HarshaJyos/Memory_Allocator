#include "allocator.h"
#include "stats.h"
#include "debug.h"
#include "config.h"
#include <stdio.h>

/* Forward declarations from other files */
void mem_visualize_heap(void);
void run_benchmark(int iterations);

/**
 * @file main.c
 * @brief Demo and entry point.
 */

int main(int argc, char* argv[]) {
    printf("========================================\n");
    printf("  Advanced Custom Memory Allocator v1.0\n");
    printf("========================================\n\n");

    /* Initialize allocator with 1MB heap */
    mem_init(HEAP_SIZE_DEFAULT);

    mem_log(LOG_INFO, "Demonstrating basic allocations...");
    
    void* p1 = mem_alloc(100);
    void* p2 = mem_alloc(250);
    void* p3 = mem_alloc(500);

    mem_dump_heap();
    mem_visualize_heap();

    mem_log(LOG_INFO, "Freeing middle block to create a hole...");
    mem_free(p2);
    
    stats_update();
    stats_print();
    mem_visualize_heap();

    mem_log(LOG_INFO, "Allocating a small block that should fit in the hole...");
    void* p4 = mem_alloc(50);
    
    mem_dump_heap();
    mem_visualize_heap();

    mem_log(LOG_INFO, "Validating heap integrity...");
    if (mem_validate_heap()) {
        mem_log(LOG_INFO, "Heap is healthy.");
    } else {
        mem_log(LOG_ERROR, "Heap corruption detected!");
    }

    /* Run performance benchmark */
    run_benchmark(1000);

    /* Cleanup (in this sim, we just stop) */
    mem_log(LOG_INFO, "Demo complete.");

    return 0;
}
