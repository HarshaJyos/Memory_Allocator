#include "unity_lite.h"
#include "allocator.h"
#include <stdint.h>

void test_alignment(void) {
    TEST_START("test_alignment");
    
    void* p1 = mem_alloc(7);
    void* p2 = mem_alloc(13);
    
    /* Verify alignment (MEM_ALIGNMENT is usually 8) */
    ASSERT_TRUE(((uintptr_t)p1 % 8) == 0);
    ASSERT_TRUE(((uintptr_t)p2 % 8) == 0);
    
    mem_free(p1);
    mem_free(p2);
    
    TEST_END();
}

int main() {
    mem_init(1024 * 1024);
    RUN_TEST(test_alignment);
    TEST_REPORT();
    return tests_failed;
}
