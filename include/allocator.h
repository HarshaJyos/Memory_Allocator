#ifndef ALLOCATOR_H
#define ALLOCATOR_H

#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

/**
 * @file allocator.h
 * @brief Main API for the custom memory allocator.
 */

/**
 * @brief Block Header Structure
 * 
 * This header precedes every allocated and free block in the heap.
 */
typedef struct block_header {
    size_t size;            /* Size of the payload (excluding header) */
    bool is_free;           /* Is the block currently available? */
    struct block_header* next; /* Next block in the heap (physically adjacent) */
    struct block_header* prev; /* Previous block in the heap (physically adjacent) */
    uint32_t checksum;      /* Integrity check */
    uint32_t magic;         /* Magic number to identify a valid header */
} block_header_t;

#define HEADER_SIZE sizeof(block_header_t)

/**
 * @brief Initialize the memory allocator.
 * @param heap_size Total size of the heap to manage.
 */
void mem_init(size_t heap_size);

/**
 * @brief Allocate a block of memory.
 * @param size Number of bytes to allocate.
 * @return Pointer to the allocated memory, or NULL if failed.
 */
void* mem_alloc(size_t size);

/**
 * @brief Free a previously allocated block of memory.
 * @param ptr Pointer to the memory to free.
 */
void mem_free(void* ptr);

/**
 * @brief Allocate and zero-initialize memory.
 */
void* mem_calloc(size_t count, size_t size);

/**
 * @brief Reallocate a block of memory with a new size.
 */
void* mem_realloc(void* ptr, size_t new_size);

/**
 * @brief Verify the entire heap integrity.
 * @return true if heap is healthy, false if corruption detected.
 */
bool mem_validate_heap(void);

/**
 * @brief Dump the current heap state to console.
 */
void mem_dump_heap(void);

#endif /* ALLOCATOR_H */
