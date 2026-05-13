# Debugging Guide

The allocator includes several features to help catch common C memory bugs.

## Corruption Detection
If you see `[ERROR] Block at 0x... has invalid magic number!`:
- This means a buffer overflow from a *previous* block likely overwrote the header of the current block.
- Check the code that wrote to the pointer immediately preceding this address in the heap dump.

## Integrity Verification
`mem_validate_heap()` iterates through the entire list and checks every header's checksum and magic number.
- Call this frequently during development to find the exact point where corruption occurs.

## Memory Poisoning
- **Allocated memory** is filled with `0xCC`. If you see `0xCCCCCCCC` in your debugger for a variable you haven't initialized, you know it's freshly allocated.
- **Freed memory** is filled with `0xEF`. If you see `0xEFEFEFEF`, you are likely performing a **Use-After-Free**.

## Logging
Set `ENABLE_DEBUG_LOGS` to `1` in `config.h` to see every allocation and free event in real-time. This is helpful for tracing leaks.
