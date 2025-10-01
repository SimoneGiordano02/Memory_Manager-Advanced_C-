#pragma once
#include <cstddef>

class IAllocator {
public:
    virtual ~IAllocator() = default;

    virtual void* Allocate(std::size_t size) = 0;
    virtual void Deallocate(void* ptr) = 0;
};
