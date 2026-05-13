#include "config.h"
#include <stddef.h>
#include <stdint.h>

/**
 * @file utils.c
 * @brief Helper functions for alignment and pointer arithmetic.
 */

size_t align_up(size_t size) {
    return (size + (MEM_ALIGNMENT - 1)) & ~(MEM_ALIGNMENT - 1);
}

void* align_ptr(void* ptr) {
    uintptr_t addr = (uintptr_t)ptr;
    return (void*)((addr + (MEM_ALIGNMENT - 1)) & ~(MEM_ALIGNMENT - 1));
}
