# Benchmarking and Performance

The project includes a benchmarking suite in `src/benchmark.c`.

## Methodology
The benchmark performs a stress test:
1. **Allocation Storm**: 1000+ allocations of random sizes (16 - 256 bytes).
2. **Shuffle-Free**: Frees blocks in a random order to induce fragmentation.
3. **Timing**: Uses `QueryPerformanceCounter` for microsecond-level accuracy.

## Key Metrics
- **Throughput (ops/sec)**: How many `alloc/free` pairs the system can handle per second.
- **Fragmentation Ratio**: Calculated as `(Total Free - Largest Free) / Total Free`. A higher ratio means more small, unusable gaps.

## Performance Trade-offs
- **First-Fit**: Faster allocation (O(n) worst case, but usually stops early).
- **Best-Fit**: Slower allocation (always O(n) to find the minimum), but better for long-term heap health and lower fragmentation.

Change the strategy in `include/config.h` and compare the "Fragmentation Ratio" and "Throughput" results.
临
