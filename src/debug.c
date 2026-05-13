#include "debug.h"
#include "config.h"
#include "allocator.h"
#include <stdio.h>
#include <stdarg.h>
#include <string.h>

/**
 * @file debug.c
 * @brief Implementation of debug and validation.
 */

#define MAGIC_NUMBER 0xABCDE123

void mem_log(log_level_t level, const char* format, ...) {
#if ENABLE_DEBUG_LOGS
    const char* level_str = "INFO";
    const char* color_code = "";

    switch (level) {
        case LOG_INFO:  level_str = "INFO";  color_code = "\x1b[32m"; break;
        case LOG_WARN:  level_str = "WARN";  color_code = "\x1b[33m"; break;
        case LOG_ERROR: level_str = "ERROR"; color_code = "\x1b[31m"; break;
        case LOG_DEBUG: level_str = "DEBUG"; color_code = "\x1b[36m"; break;
    }

#if ENABLE_COLOR_OUTPUT
    printf("%s[%s]\x1b[0m ", color_code, level_str);
#else
    printf("[%s] ", level_str);
#endif

    va_list args;
    va_start(args, format);
    vprintf(format, args);
    va_end(args);
    printf("\n");
#endif
}

uint32_t debug_calc_checksum(void* header, size_t size) {
    uint8_t* p = (uint8_t*)header;
    uint32_t sum = 0;
    /* Skip the checksum field itself (offset 16-19 usually) */
    for (size_t i = 0; i < size; i++) {
        if (i >= offsetof(block_header_t, checksum) && i < offsetof(block_header_t, checksum) + 4) {
            continue;
        }
        sum += p[i];
    }
    return sum;
}

bool debug_verify_block(void* h) {
    block_header_t* header = (block_header_t*)h;
    
    if (header->magic != MAGIC_NUMBER) {
        mem_log(LOG_ERROR, "Block at %p has invalid magic number!", h);
        return false;
    }

#if ENABLE_CHECKSUMS
    uint32_t current_sum = debug_calc_checksum(header, sizeof(block_header_t));
    if (current_sum != header->checksum) {
        mem_log(LOG_ERROR, "Block at %p checksum failed! Expected %X, got %X", h, header->checksum, current_sum);
        return false;
    }
#endif

#if ENABLE_GUARD_BYTES
    /* Verify guard bytes if it's an allocated block */
    if (!header->is_free) {
        uint8_t* payload = (uint8_t*)header + sizeof(block_header_t);
        /* We assume the last 4 bytes of the block size are the guard */
        uint32_t* end_guard = (uint32_t*)(payload + header->size - sizeof(uint32_t));
        
        if (*end_guard != GUARD_PATTERN_END) {
            mem_log(LOG_ERROR, "Block at %p: Buffer overflow detected (End guard corrupted! Expected %X, got %X)", h, GUARD_PATTERN_END, *end_guard);
            return false;
        }
    }
#endif

    return true;
}

void debug_poison_memory(void* ptr, size_t size, uint8_t pattern) {
#if ENABLE_POISONING
    memset(ptr, pattern, size);
#endif
}

bool debug_verify_guards(void* payload, size_t size) {
#if ENABLE_GUARD_BYTES
    uint32_t* end_guard = (uint32_t*)((uint8_t*)payload + size);
    if (*end_guard != GUARD_PATTERN_END) {
        return false;
    }
#endif
    return true;
}
