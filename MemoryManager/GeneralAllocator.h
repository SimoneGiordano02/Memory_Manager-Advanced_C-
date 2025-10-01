#pragma once
#include <cstdlib>

class GeneralAllocator {
public:
    void* Allocate(std::size_t size) {
        return std::malloc(size);
    }

    void Deallocate(void* ptr) {
        std::free(ptr);
    }
};
