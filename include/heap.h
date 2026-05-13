#ifndef HEAP_H
#define HEAP_H

#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

/**
 * @file heap.h
 * @brief Raw heap memory management.
 */

/* Forward declaration of block header to avoid circular dependency */
typedef struct block_header block_header_t;

/**
 * @brief Initializes the virtual heap with a given size.
 * @param size Size of the heap in bytes.
 */
void heap_init(size_t size);

/**
 * @brief Resets the heap to an empty state.
 */
void heap_reset(void);

/**
 * @brief Returns the start address of the heap.
 */
void* heap_get_start(void);

/**
 * @brief Returns the total size of the heap.
 */
size_t heap_get_size(void);

/**
 * @brief Verifies if a pointer is within the heap bounds.
 */
bool heap_is_valid_ptr(void* ptr);

#endif /* HEAP_H */
