# Beginner's Walkthrough

This guide explains how to use and understand the Custom Memory Allocator.

## 1. Initialization
Before any allocations, call `mem_init`. This sets up the initial free block covering the entire heap.
```c
mem_init(1024 * 1024); // 1MB
```

## 2. Basic Allocation
Request memory using `mem_alloc`.
```c
int* my_array = (int*)mem_alloc(10 * sizeof(int));
```
Behind the scenes, the allocator:
1. Aligns `40 bytes` to `40 bytes` (if 8-byte aligned).
2. Finds the 1MB free block.
3. Splits it into a 40-byte USED block and a ~1MB FREE block.
4. Returns the address after the header.

## 3. Freeing Memory
Always free memory when done.
```c
mem_free(my_array);
```
The allocator:
1. Validates the header checksum.
2. Marks it as FREE.
3. Merges it with the adjacent FREE block.

## 4. Monitoring
Use `mem_dump_heap()` to see the physical list and `stats_print()` for high-level metrics.
```c
mem_dump_heap();
stats_update();
stats_print();
```
The ASCII visualization (`mem_visualize_heap()`) gives an immediate sense of how fragmented your memory is.
