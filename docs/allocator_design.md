# Allocator Design Internals

## Linked List Management
The allocator treats the heap as a chain of blocks. 
- When a request is made, the allocator traverses the list to find a suitable FREE block.
- **First-Fit**: Uses the first block that is large enough.
- **Best-Fit**: Scans the entire list to find the block closest to the requested size (minimizes internal fragmentation).

## Splitting Logic
If a found FREE block is significantly larger than the request, it is "split".
- The first part becomes a USED block of the requested size.
- The remainder becomes a new FREE block added to the list.

## Coalescing Logic
To prevent "checkerboard" fragmentation, the `mem_free` function checks adjacent blocks.
- If the `next` block is FREE, they are merged.
- If the `prev` block is FREE, they are merged.
- This creates larger contiguous blocks for future allocations.

## Pointer Arithmetic
The allocator relies heavily on casting pointers to `uint8_t*` for byte-accurate offsetting:
```c
void* payload = (uint8_t*)header + sizeof(block_header_t);
```
Header retrieval from a user pointer:
```c
block_header_t* header = (block_header_t*)((uint8_t*)ptr - sizeof(block_header_t));
```
