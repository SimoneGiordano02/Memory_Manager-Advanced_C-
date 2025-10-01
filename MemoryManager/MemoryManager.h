#pragma once
#include <cstddef>
#include <unordered_map>
#include <mutex>
#include "SmallObjectAllocator.h"
#include "GeneralAllocator.h"

class MemoryManager {
public:
    static MemoryManager& Get();

    void* Allocate(std::size_t size);
    void Deallocate(void* ptr);
    void PrintStats() const;

private:
    MemoryManager();
    ~MemoryManager();

    static constexpr std::size_t SMALL_OBJECT_THRESHOLD = 64;

    SmallObjectAllocator smallAllocator;
    GeneralAllocator generalAllocator;

    mutable std::mutex mutex;
    std::unordered_map<void*, std::size_t> allocations;
};
