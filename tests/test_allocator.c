#include "unity_lite.h"
#include "allocator.h"
#include "config.h"

void test_basic_alloc_free(void) {
    TEST_START("test_basic_alloc_free");
    void* p = mem_alloc(100);
    ASSERT_NOT_NULL(p);
    mem_free(p);
    TEST_END();
}

void test_multiple_allocs(void) {
    TEST_START("test_multiple_allocs");
    void* p1 = mem_alloc(100);
    void* p2 = mem_alloc(200);
    ASSERT_NOT_NULL(p1);
    ASSERT_NOT_NULL(p2);
    ASSERT_TRUE(p1 != p2);
    mem_free(p1);
    mem_free(p2);
    TEST_END();
}

void test_realloc(void) {
    TEST_START("test_realloc");
    void* p = mem_alloc(100);
    void* p2 = mem_realloc(p, 200);
    ASSERT_NOT_NULL(p2);
    mem_free(p2);
    TEST_END();
}

int main() {
    mem_init(1024 * 1024);
    RUN_TEST(test_basic_alloc_free);
    RUN_TEST(test_multiple_allocs);
    RUN_TEST(test_realloc);
    TEST_REPORT();
    return tests_failed;
}
