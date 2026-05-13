#include "allocator.h"
#include "heap.h"
#include "config.h"
#include "debug.h"
#include "stats.h"
#include "platform.h"
#include <stdio.h>
#include <string.h>

/**
 * @file allocator.c
 * @brief Implementation of the memory allocator logic.
 */

#define MAGIC_NUMBER 0xABCDE123

/* Global mutex for thread safety */
static mem_mutex_t g_mutex;
static bool g_initialized = false;

/* Helper functions for pointer alignment */
extern size_t align_up(size_t size);

/**
 * @brief Updates the checksum of a block header.
 */
static void update_header_checksum(block_header_t* header) {
    header->magic = MAGIC_NUMBER;
    header->checksum = debug_calc_checksum(header, sizeof(block_header_t));
}

/**
 * @brief Split a block into two if it's large enough.
 */
static void split_block(block_header_t* block, size_t size) {
    size_t full_required_size = size + HEADER_SIZE;
    
    /* Only split if remaining space can hold at least another header + minimum payload */
    if (block->size >= (full_required_size + MIN_ALLOC_SIZE)) {
        block_header_t* next_block = (block_header_t*)((uint8_t*)block + full_required_size);
        
        next_block->size = block->size - full_required_size;
        next_block->is_free = true;
        next_block->next = block->next;
        next_block->prev = block;
        
        if (next_block->next != NULL) {
            next_block->next->prev = next_block;
            update_header_checksum(next_block->next);
        }
        
        block->next = next_block;
        block->size = size;
        
        update_header_checksum(next_block);
    }
}

/**
 * @brief Coalesce (merge) adjacent free blocks.
 */
static void coalesce_blocks(block_header_t* block) {
    if (!block || !block->is_free) return;

    /* Merge with next block if it's free */
    if (block->next && block->next->is_free) {
        block->size += block->next->size + HEADER_SIZE;
        block->next = block->next->next;
        if (block->next) {
            block->next->prev = block;
            update_header_checksum(block->next);
        }
    }

    /* Merge with previous block if it's free */
    if (block->prev && block->prev->is_free) {
        block->prev->size += block->size + HEADER_SIZE;
        block->prev->next = block->next;
        if (block->next) {
            block->next->prev = block->prev;
            update_header_checksum(block->next);
        }
        block = block->prev;
    }
    
    update_header_checksum(block);
}

void mem_init(size_t heap_size) {
#if ENABLE_THREAD_SAFE
    mem_mutex_init(&g_mutex);
#endif

    heap_init(heap_size);
    
    block_header_t* initial_block = (block_header_t*)heap_get_start();
    initial_block->size = heap_size - HEADER_SIZE;
    initial_block->is_free = true;
    initial_block->next = NULL;
    initial_block->prev = NULL;
    
    update_header_checksum(initial_block);
    
    g_initialized = true;
    mem_log(LOG_INFO, "Allocator initialized with %zu bytes", heap_size);
}

void* mem_alloc(size_t size) {
    if (!g_initialized) return NULL;
    if (size == 0) return NULL;

    size_t aligned_size = align_up(size);
    size_t total_required = aligned_size;
#if ENABLE_GUARD_BYTES
    total_required += sizeof(uint32_t); /* End guard only for simplicity */
#endif

#if ENABLE_THREAD_SAFE
    mem_mutex_lock(&g_mutex);
#endif

    block_header_t* current = (block_header_t*)heap_get_start();
    block_header_t* best_fit = NULL;

    while (current != NULL) {
        if (current->is_free && current->size >= total_required) {
#ifdef STRATEGY_BEST_FIT
            if (best_fit == NULL || current->size < best_fit->size) {
                best_fit = current;
                if (best_fit->size == total_required) break;
            }
#else
            best_fit = current;
            break;
#endif
        }
        current = current->next;
    }

    void* result = NULL;
    if (best_fit != NULL) {
        split_block(best_fit, total_required);
        best_fit->is_free = false;
        update_header_checksum(best_fit);
        
        result = (void*)((uint8_t*)best_fit + HEADER_SIZE);
        
#if ENABLE_GUARD_BYTES
        uint32_t* end_guard = (uint32_t*)((uint8_t*)result + aligned_size);
        *end_guard = GUARD_PATTERN_END;
#endif

        debug_poison_memory(result, aligned_size, POISON_BYTE_ALLOC);
        
        mem_log(LOG_DEBUG, "Allocated %zu bytes at %p", size, result);
    } else {
        mem_log(LOG_ERROR, "Failed to allocate %zu bytes: Out of memory", size);
    }

#if ENABLE_THREAD_SAFE
    mem_mutex_unlock(&g_mutex);
#endif

    return result;
}

void mem_free(void* ptr) {
    if (!ptr || !g_initialized) return;

#if ENABLE_THREAD_SAFE
    mem_mutex_lock(&g_mutex);
#endif

    block_header_t* header = (block_header_t*)((uint8_t*)ptr - HEADER_SIZE);

    if (!heap_is_valid_ptr(header) || !debug_verify_block(header)) {
        mem_log(LOG_ERROR, "Invalid free at %p", ptr);
    } else if (header->is_free) {
        mem_log(LOG_WARN, "Double free detected at %p", ptr);
    } else {
        header->is_free = true;
        debug_poison_memory(ptr, header->size, POISON_BYTE_FREE);
        coalesce_blocks(header);
        mem_log(LOG_DEBUG, "Freed block at %p", ptr);
    }

#if ENABLE_THREAD_SAFE
    mem_mutex_unlock(&g_mutex);
#endif
}

void* mem_calloc(size_t count, size_t size) {
    size_t total = count * size;
    void* ptr = mem_alloc(total);
    if (ptr) {
        memset(ptr, 0, total);
    }
    return ptr;
}

void* mem_realloc(void* ptr, size_t new_size) {
    if (!ptr) return mem_alloc(new_size);
    if (new_size == 0) {
        mem_free(ptr);
        return NULL;
    }

    block_header_t* header = (block_header_t*)((uint8_t*)ptr - HEADER_SIZE);
    if (header->size >= new_size) {
        /* Already big enough. We could split here if it's much bigger. */
        return ptr;
    }

    void* new_ptr = mem_alloc(new_size);
    if (new_ptr) {
        memcpy(new_ptr, ptr, header->size);
        mem_free(ptr);
    }
    return new_ptr;
}

bool mem_validate_heap(void) {
    block_header_t* current = (block_header_t*)heap_get_start();
    bool valid = true;

    while (current != NULL) {
        if (!debug_verify_block(current)) {
            valid = false;
        }
        current = current->next;
    }
    return valid;
}

void mem_dump_heap(void) {
    block_header_t* current = (block_header_t*)heap_get_start();
    printf("\n--- Heap Dump ---\n");
    while (current != NULL) {
        printf("[%p] Size: %-6zu | %-6s | Next: %p | Prev: %p\n", 
               current, current->size, current->is_free ? "FREE" : "USED", 
               current->next, current->prev);
        current = current->next;
    }
    printf("-----------------\n");
}
