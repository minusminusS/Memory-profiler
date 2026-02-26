/*
    HOW IT WORKS
    ------------
    This library overrides the global new/delete operators and tracks every
    memory allocation made by your application. Each allocated block is stored
    in a lightweight fixed-size table together with its size and creation time.

    When the program exits, the profiler automatically prints a detailed report:
      - total allocated memory
      - total freed memory
      - total memory leak
      - list of all leaked blocks with their sizes and lifetimes

    HOW TO USE
    ----------

    1. Add this file to your project and compile it together with your code.
    2. Run your program as usual.
    3. When the program terminates, the profiler will print a leak report
       to the console.

*/

#include "memory_profiler.h"
#include <iostream>
#include <chrono>
#include <cstdlib>



struct ProfilerFinalizer {
    ~ProfilerFinalizer() {
        profiler_report();
    }
};

static ProfilerFinalizer finalizer;

struct AllocationInfo {
    void* ptr;
    size_t size;
    std::chrono::steady_clock::time_point created;
};


static size_t g_total_alloc = 0;
static size_t g_total_free = 0;


static thread_local bool inside = false;

// ------------------------------------------------------------
//                  Allocation array
// ------------------------------------------------------------

static const int MAX_ALLOCS = 4096;
static AllocationInfo g_allocs[MAX_ALLOCS];
static int g_count = 0;

static void add_alloc(void* ptr, size_t size) {
    if (!ptr) return;
    if (g_count >= MAX_ALLOCS) return;

    g_allocs[g_count].ptr = ptr;
    g_allocs[g_count].size = size;
    g_allocs[g_count].created = std::chrono::steady_clock::now();
    g_count++;

    g_total_alloc += size;
}

static void remove_alloc(void* ptr) {
    for (int i = 0; i < g_count; i++) {
        if (g_allocs[i].ptr == ptr) {
            g_total_free += g_allocs[i].size;
            g_allocs[i] = g_allocs[g_count - 1];
            g_count--;

            return;
        }
    }
}

// ------------------------------------------------------------
//             Redefined new/delete operators
// ------------------------------------------------------------

void* operator new(size_t size) {
    void* ptr = std::malloc(size);
    add_alloc(ptr, size);
    return ptr;
}

void operator delete(void* ptr) noexcept {
    if (!ptr) return;
    remove_alloc(ptr);
    std::free(ptr);

    inside = false;
}

void* operator new[](size_t size) {
    void* ptr = std::malloc(size);
    add_alloc(ptr, size);
    return ptr;
}

void operator delete[](void* ptr) noexcept {
    if (!ptr) return;
    remove_alloc(ptr);
    std::free(ptr);
}

// ------------------------------------------------------------
//                          Report
// ------------------------------------------------------------

void profiler_report() {
    std::cout << "Memory Profiler Report:\n";
    std::cout << "------------------------\n";
    std::cout << "Total allocations: " << g_total_alloc << "\n";
    std::cout << "Total deallocations: " << g_total_free << "\n\n";
    std::cout << "Total leak: " << (g_total_alloc - g_total_free) << "\n";
    std::cout << "------------------------\n";

    if (g_count == 0) {
        std::cout << "No memory leaks detected!\n";
        return;
    }

    auto now = std::chrono::steady_clock::now();
    std::cout << "Leaks detected:\n";

    for (int i = 0; i < g_count; i++) {
        auto lifetime = std::chrono::duration_cast<std::chrono::milliseconds>(
            now - g_allocs[i].created
        ).count();

        std::cout << " - Leak at " << g_allocs[i].ptr
                  << ", size = " << g_allocs[i].size
                  << " bytes, lifetime = " << lifetime << " ms\n";
    }
}
