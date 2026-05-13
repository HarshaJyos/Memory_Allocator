#ifndef DEBUG_H
#define DEBUG_H

#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

/**
 * @file debug.h
 * @brief Debugging, logging, and integrity checks.
 */

/* Log levels */
typedef enum {
    LOG_INFO,
    LOG_WARN,
    LOG_ERROR,
    LOG_DEBUG
} log_level_t;

/**
 * @brief Core logging function.
 */
void mem_log(log_level_t level, const char* format, ...);

/**
 * @brief Validates a block's integrity (checksums, guards).
 * @param header Pointer to the block header.
 * @return true if valid, false otherwise.
 */
bool debug_verify_block(void* header);

/**
 * @brief Poison a memory range with a specific pattern.
 */
void debug_poison_memory(void* ptr, size_t size, uint8_t pattern);

/**
 * @brief Verify guard patterns around a payload.
 */
bool debug_verify_guards(void* payload, size_t size);

/**
 * @brief Calculate and verify checksum for a header.
 */
uint32_t debug_calc_checksum(void* header, size_t size);

#endif /* DEBUG_H */
