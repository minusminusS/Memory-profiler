#include "memory_profiler.h"

int main() {
    int* a = new int[10];
    int* b = new int[5];
    delete[] a;

}
