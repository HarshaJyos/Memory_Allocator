cmake_minimum_required(VERSION 3.10)
project(MemoryAllocator C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)

# Configuration
include_directories(include)

# Source Files
set(SOURCES
    src/allocator.c
    src/heap.c
    src/debug.c
    src/stats.c
    src/visualization.c
    src/benchmark.c
    src/utils.c
)

# Main Executable
add_executable(memory_allocator src/main.c ${SOURCES})

# Thread safety requires threading library on some platforms
if(WIN32)
    # Windows doesn't need extra flag for CriticalSection
else()
    find_package(Threads REQUIRED)
    target_link_libraries(memory_allocator Threads::Threads)
endif()

# Tests
enable_testing()

function(add_mem_test name src)
    add_executable(${name} ${src} ${SOURCES})
    add_test(NAME ${name} COMMAND ${name})
endfunction()

add_mem_test(test_allocator tests/test_allocator.c)
add_mem_test(test_fragmentation tests/test_fragmentation.c)
add_mem_test(test_alignment tests/test_alignment.c)
add_mem_test(test_stress tests/test_stress.c)

# Build Flags for Debug/Release
if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    add_definitions(-DDEBUG)
endif()
