#ifndef UNITY_LITE_H
#define UNITY_LITE_H

#include <stdio.h>
#include <stdbool.h>

/**
 * @file unity_lite.h
 * @brief Simple test framework for unit testing.
 */

static int tests_run = 0;
static int tests_failed = 0;

#define TEST_START(name) printf("Running %s... ", name); tests_run++

#define ASSERT_TRUE(condition) \
    if (!(condition)) { \
        printf("\x1b[31mFAILED\x1b[0m (Line %d)\n", __LINE__); \
        tests_failed++; \
        return; \
    }

#define ASSERT_FALSE(condition) ASSERT_TRUE(!(condition))

#define ASSERT_NOT_NULL(ptr) ASSERT_TRUE((ptr) != NULL)
#define ASSERT_NULL(ptr) ASSERT_TRUE((ptr) == NULL)

#define TEST_END() printf("\x1b[32mPASSED\x1b[0m\n")

#define RUN_TEST(test_func) test_func()

#define TEST_REPORT() \
    printf("\n--- Test Report ---\n"); \
    printf("Total Tests:  %d\n", tests_run); \
    printf("Failed:       %d\n", tests_failed); \
    printf("Result:       %s\n", (tests_failed == 0) ? "\x1b[32mSUCCESS\x1b[0m" : "\x1b[31mFAILURE\x1b[0m"); \
    printf("-------------------\n")

#endif /* UNITY_LITE_H */
