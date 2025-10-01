#include "SmallObjectAllocator.h"
#include <cassert>
#include <iostream>

SmallObjectAllocator::SmallObjectAllocator() : freeIndex(BLOCK_COUNT) {
    for (std::size_t i = 0; i < BLOCK_COUNT; ++i) {
        freeList[i] = memory + i * BLOCK_SIZE;
    }
    std::cout << "[SmallObjectAllocator] Initialized " << BLOCK_COUNT << " blocks\n";
}

void* SmallObjectAllocator::Allocate(std::size_t size) {
    if (size > BLOCK_SIZE || freeIndex == 0) {
        std::cerr << "[SmallObjectAllocator] Allocation failed for " << size << " bytes\n";
        return nullptr;
    }
    void* ptr = freeList[--freeIndex];
    std::cout << "[SmallObjectAllocator] Allocated " << size << " bytes at " << ptr << "\n";
    return ptr;
}

void SmallObjectAllocator::Deallocate(void* ptr) {
    assert(freeIndex < BLOCK_COUNT);
    freeList[freeIndex++] = ptr;
    std::cout << "[SmallObjectAllocator] Deallocated block at " << ptr << "\n";
}
