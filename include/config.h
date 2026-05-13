#ifndef CONFIG_H
#define CONFIG_H

/**
 * @file config.h
 * @brief Compile-time configuration for the custom memory allocator.
 */

/* --- Heap Configuration --- */
#define HEAP_SIZE_DEFAULT (1024 * 1024)  /* 1 MB default heap size */
#define MIN_ALLOC_SIZE    16             /* Minimum allocation size in bytes */

/* --- Alignment --- */
/* Options: 4, 8, 16 */
#define MEM_ALIGNMENT     8

/* --- Allocation Strategy --- */
/* Define one of: STRATEGY_FIRST_FIT, STRATEGY_BEST_FIT */
#define STRATEGY_FIRST_FIT

/* --- Debug Features --- */
#define ENABLE_DEBUG_LOGS    1
#define ENABLE_GUARD_BYTES   1
#define ENABLE_POISONING     1
#define ENABLE_CHECKSUMS      1
#define ENABLE_THREAD_SAFE   1

/* --- Visuals --- */
#define ENABLE_COLOR_OUTPUT  1

/* Guard Byte Pattern */
#define GUARD_PATTERN_START  0xDEADC0DE
#define GUARD_PATTERN_END    0xFEEDFACE
#define POISON_BYTE_FREE     0xEF
#define POISON_BYTE_ALLOC    0xCC

#endif /* CONFIG_H */
