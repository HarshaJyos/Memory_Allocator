#include "unity_lite.h"
#include "allocator.h"
#include <stdlib.h>
#include <time.h>

/**
 * @file test_stress.c
 * @brief High-frequency allocation/deallocation stress test.
 */

#define MAX_PTRS 500
#define ITERATIONS 5000

void test_stress_random(void) {
    TEST_START("test_stress_random");
    
    void* ptrs[MAX_PTRS] = {0};
    srand(42); /* Deterministic seed for testing */

    for (int i = 0; i < ITERATIONS; i++) {
        int idx = rand() % MAX_PTRS;
        
        if (ptrs[idx]) {
            mem_free(ptrs[idx]);
            ptrs[idx] = NULL;
        } else {
            size_t size = (rand() % 512) + 1;
            ptrs[idx] = mem_alloc(size);
            /* We don't ASSERT_NOT_NULL here because the heap might legitimately be full */
        }

        /* Occasionally validate heap health */
        if (i % 500 == 0) {
            ASSERT_TRUE(mem_validate_heap());
        }
    }

    /* Cleanup */
    for (int i = 0; i < MAX_PTRS; i++) {
        if (ptrs[i]) mem_free(ptrs[i]);
    }

    ASSERT_TRUE(mem_validate_heap());
    TEST_END();
}

int main() {
    mem_init(1024 * 1024);
    RUN_TEST(test_stress_random);
    TEST_REPORT();
    return tests_failed;
}
