

#ifndef PROFILER_MEMORY_PROFILER_H
#define PROFILER_MEMORY_PROFILER_H

#pragma once
#include <cstddef>

void memory_allocation(void* address, size_t size);

void memory_deallocation(void* address);

void profiler_report();


#endif //PROFILER_MEMORY_PROFILER_H