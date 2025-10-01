#include "MemoryManager.h"
#include <iostream>
#include <cassert>
#include <cstdlib> // per malloc/free fallback

MemoryManager& MemoryManager::Get() {
    static MemoryManager instance;
    return instance;
}

MemoryManager::MemoryManager() {
    std::cout << "[MemoryManager] Constructing\n";
}

MemoryManager::~MemoryManager() {
    PrintStats();

    if (!allocations.empty()) {
        std::cerr << "\n[MEMORY LEAK DETECTED]\n";
        for (const auto& pair : allocations) {
            void* ptr = pair.first;
            std::size_t size = pair.second;
            std::cerr << " - Leak at: " << ptr << " (" << size << " bytes)\n";
        }
    }
}

void* MemoryManager::Allocate(std::size_t size) {
    void* ptr = nullptr;

    if (size <= SMALL_OBJECT_THRESHOLD) {
        ptr = smallAllocator.Allocate(size);
    }
    else {
        ptr = generalAllocator.Allocate(size);
    }

    std::cout << "[MemoryManager] Allocated " << size << " bytes at " << ptr << "\n";

    std::lock_guard<std::mutex> lock(mutex);
    allocations[ptr] = size;
    return ptr;
}

void MemoryManager::Deallocate(void* ptr) {
    if (!ptr) return;

    std::size_t size = 0;

    {
        std::lock_guard<std::mutex> lock(mutex);
        auto it = allocations.find(ptr);
        assert(it != allocations.end() && "Invalid or double delete");

        size = it->second;
        allocations.erase(it);
    }

    if (size <= SMALL_OBJECT_THRESHOLD) {
        smallAllocator.Deallocate(ptr);
    }
    else {
        generalAllocator.Deallocate(ptr);
    }

    std::cout << "[MemoryManager] Deallocated " << size << " bytes from " << ptr << "\n";
}

void MemoryManager::PrintStats() const {
    std::lock_guard<std::mutex> lock(mutex);

    std::cout << "\n[MemoryManager Stats]\n";
    std::cout << " - Allocated blocks: " << allocations.size() << "\n";

    std::size_t totalBytes = 0;
    for (const auto& pair : allocations) {
        totalBytes += pair.second;
    }

    std::cout << " - Total bytes allocated (not freed): " << totalBytes << " bytes\n";
}
