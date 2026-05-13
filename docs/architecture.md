# System Architecture

The Memory Allocator follows a modular design to separate low-level memory management from high-level allocation strategies and diagnostics.

## Layered Design

1. **Platform Layer (`platform.h`)**:
   - Abstracts Windows-specific primitives (`CRITICAL_SECTION`, `QueryPerformanceCounter`).
   - Ensures portability by isolating OS calls.

2. **Heap Layer (`heap.c/h`)**:
   - Manages the raw byte pool.
   - Provides boundary checking for pointers.

3. **Core Allocator Layer (`allocator.c/h`)**:
   - Implements the linked-list block management.
   - Handles splitting and coalescing logic.
   - Enforces alignment requirements.

4. **Safety & Diagnostics Layer (`debug.c`, `stats.c`, `visualization.c`)**:
   - Provides integrity checks (checksums, magic numbers).
   - Tracks usage statistics and fragmentation.
   - Renders ASCII maps of memory state.

## Block Structure
Every memory block is prefixed by a `block_header_t`:
- `size`: Payload size.
- `is_free`: Status flag.
- `next/prev`: Pointers for the doubly-linked list.
- `checksum`: Integrity data.
- `magic`: Validation constant.

The payload immediately follows the header and is aligned to the configured boundary.
