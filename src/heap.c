#include "heap.h"
#include "config.h"
#include <string.h>
#include <stdlib.h>

/**
 * @file heap.c
 * @brief Manages the raw memory pool.
 */

/* Static buffer for the heap */
static uint8_t g_heap_pool[HEAP_SIZE_DEFAULT];
static size_t g_heap_size = HEAP_SIZE_DEFAULT;
static bool g_initialized = false;

void heap_init(size_t size) {
    if (size > HEAP_SIZE_DEFAULT) {
        /* In a real system, we might use VirtualAlloc here, 
           but for this simulation we use a static pool */
        size = HEAP_SIZE_DEFAULT;
    }
    g_heap_size = size;
    memset(g_heap_pool, 0, g_heap_size);
    g_initialized = true;
}

void heap_reset(void) {
    if (g_initialized) {
        memset(g_heap_pool, 0, g_heap_size);
    }
}

void* heap_get_start(void) {
    return (void*)g_heap_pool;
}

size_t heap_get_size(void) {
    return g_heap_size;
}

bool heap_is_valid_ptr(void* ptr) {
    uint8_t* p = (uint8_t*)ptr;
    return (p >= g_heap_pool && p < (g_heap_pool + g_heap_size));
}
