#ifndef STATS_H
#define STATS_H

#include <stddef.h>

/**
 * @file stats.h
 * @brief Memory allocation statistics tracking.
 */

typedef struct {
    size_t total_heap_size;
    size_t used_bytes;
    size_t free_bytes;
    size_t peak_used_bytes;
    size_t allocation_count;
    size_t free_count;
    size_t largest_free_block;
    float fragmentation_ratio;
} mem_stats_t;

/**
 * @brief Updates the global statistics based on current heap state.
 */
void stats_update(void);

/**
 * @brief Returns the current statistics.
 */
mem_stats_t stats_get(void);

/**
 * @brief Prints the current statistics to stdout.
 */
void stats_print(void);

#endif /* STATS_H */
