#include "allocator.h"
#include "heap.h"
#include "config.h"
#include <stdio.h>

/**
 * @file visualization.c
 * @brief Terminal-based heap visualization.
 */

void mem_visualize_heap(void) {
    block_header_t* current = (block_header_t*)heap_get_start();
    size_t total_size = heap_get_size();
    
    printf("\nHeap Layout Visualization (%zu bytes total):\n", total_size);
    printf("|");

    while (current != NULL) {
        /* Scale visualization: 1 character per ~256 bytes (adjustable) */
        size_t chars = (current->size + HEADER_SIZE) / 2048;
        if (chars == 0) chars = 1;

        for (size_t i = 0; i < chars; i++) {
#if ENABLE_COLOR_OUTPUT
            if (current->is_free) {
                printf("\x1b[42m \x1b[0m"); /* Green background for FREE */
            } else {
                printf("\x1b[41m#\x1b[0m"); /* Red background for USED */
            }
#else
            printf(current->is_free ? "." : "#");
#endif
        }
        printf("|");
        current = current->next;
    }
    printf("\nLegend: ");
#if ENABLE_COLOR_OUTPUT
    printf("\x1b[42m \x1b[0m FREE  \x1b[41m#\x1b[0m USED\n");
#else
    printf(". FREE  # USED\n");
#endif
}
