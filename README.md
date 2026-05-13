# Advanced Custom Memory Allocator in C

A production-style custom heap memory allocator implementation in pure C, featuring block management, corruption detection, and performance benchmarking.

## Features
- **Custom Heap Manager**: Manages a static 1MB pool (configurable).
- **Standard API**: `mem_alloc`, `mem_free`, `mem_calloc`, `mem_realloc`.
- **Algorithms**: Supports **First-Fit** and **Best-Fit** strategies.
- **Robustness**: 
  - Header checksums for corruption detection.
  - Guard bytes (canaries) for buffer overflow detection.
  - Double-free and invalid-free protection.
  - Memory poisoning (fill with 0xCC/0xEF).
- **Diagnostics**:
  - ASCII Heap Visualization.
  - Fragmentation statistics.
  - Peak usage tracking.
- **Thread Safety**: Windows `CRITICAL_SECTION` support.
- **Performance**: High-resolution timing for throughput benchmarking.

## Project Structure
- `include/`: API and configuration headers.
- `src/`: Core implementation logic.
- `tests/`: Unit and stress tests.
- `docs/`: Technical documentation and walkthroughs.

## Build Instructions (MinGW64)
1. Ensure `gcc`, `cmake`, and `mingw32-make` are in your PATH.
2. Open terminal in the project root:
   ```bash
   mkdir build
   cd build
   cmake .. -G "MinGW Makefiles"
   mingw32-make
   ```
3. Run the demo:
   ```bash
   ./memory_allocator.exe
   ```

## Running Tests
After building, run:
```bash
ctest
```
Or execute individual test binaries:
```bash
./test_allocator.exe
```

## Performance Benchmark
The `memory_allocator` executable includes a built-in benchmark that performs 1000+ random allocations/deallocations and reports throughput (ops/sec).

## License
MIT
