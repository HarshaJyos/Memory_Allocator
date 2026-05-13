#include "unity_lite.h"
#include "allocator.h"
#include "stats.h"

void test_fragmentation_coalescing(void) {
    TEST_START("test_fragmentation_coalescing");
    
    void* p1 = mem_alloc(1000);
    void* p2 = mem_alloc(1000);
    void* p3 = mem_alloc(1000);
    
    /* Free middle block */
    mem_free(p2);
    
    /* Free surrounding blocks - should coalesce into one large block */
    mem_free(p1);
    mem_free(p3);
    
    stats_update();
    mem_stats_t s = stats_get();
    
    /* After coalescing all, largest free block should be close to total heap size */
    ASSERT_TRUE(s.largest_free_block > 1024 * 1000);
    
    TEST_END();
}

int main() {
    mem_init(1024 * 1024);
    RUN_TEST(test_fragmentation_coalescing);
    TEST_REPORT();
    return tests_failed;
}
