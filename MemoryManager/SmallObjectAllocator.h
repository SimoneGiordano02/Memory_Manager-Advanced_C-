#pragma once
#include <cstddef>

class SmallObjectAllocator {
    static constexpr std::size_t BLOCK_SIZE = 64;
    static constexpr std::size_t BLOCK_COUNT = 1024;

    char memory[BLOCK_SIZE * BLOCK_COUNT];
    void* freeList[BLOCK_COUNT];
    std::size_t freeIndex;

public:
    SmallObjectAllocator();
    void* Allocate(std::size_t size);
    void Deallocate(void* ptr);
};
