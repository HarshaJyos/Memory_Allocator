#include "stats.h"
#include "allocator.h"
#include "heap.h"
#include "debug.h"
#include <stdio.h>

/**
 * @file stats.c
 * @brief Implementation of stats tracking.
 */

static mem_stats_t g_stats = {0};

void stats_update(void) {
    block_header_t* current = (block_header_t*)heap_get_start();
    
    g_stats.total_heap_size = heap_get_size();
    g_stats.used_bytes = 0;
    g_stats.free_bytes = 0;
    g_stats.allocation_count = 0;
    g_stats.free_count = 0;
    g_stats.largest_free_block = 0;

    while (current != NULL) {
        if (current->is_free) {
            g_stats.free_bytes += current->size;
            g_stats.free_count++;
            if (current->size > g_stats.largest_free_block) {
                g_stats.largest_free_block = current->size;
            }
        } else {
            g_stats.used_bytes += current->size;
            g_stats.allocation_count++;
        }
        current = current->next;
    }

    if (g_stats.used_bytes > g_stats.peak_used_bytes) {
        g_stats.peak_used_bytes = g_stats.used_bytes;
    }

    /* Fragmentation Ratio: (Total Free - Largest Free) / Total Free */
    if (g_stats.free_bytes > 0) {
        g_stats.fragmentation_ratio = (float)(g_stats.free_bytes - g_stats.largest_free_block) / g_stats.free_bytes;
    } else {
        g_stats.fragmentation_ratio = 0.0f;
    }
}

mem_stats_t stats_get(void) {
    return g_stats;
}

void stats_print(void) {
    printf("\n--- Memory Statistics ---\n");
    printf("Total Heap:      %zu bytes\n", g_stats.total_heap_size);
    printf("Used Memory:     %zu bytes\n", g_stats.used_bytes);
    printf("Free Memory:     %zu bytes\n", g_stats.free_bytes);
    printf("Peak Usage:      %zu bytes\n", g_stats.peak_used_bytes);
    printf("Allocations:     %zu\n", g_stats.allocation_count);
    printf("Free Blocks:     %zu\n", g_stats.free_count);
    printf("Largest Free:    %zu bytes\n", g_stats.largest_free_block);
    printf("Fragmentation:   %.2f%%\n", g_stats.fragmentation_ratio * 100.0f);
    printf("-------------------------\n");
}
