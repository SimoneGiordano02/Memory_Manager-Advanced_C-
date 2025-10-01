#pragma once
#include <cstddef>
#include <memory>
#include "MemoryManager.h"

template <typename T>
class MMAllocator {
public:
    using value_type = T;

    MMAllocator() = default;

    template <typename U>
    MMAllocator(const MMAllocator<U>&) {}

    T* allocate(std::size_t n) {
        std::size_t size = n * sizeof(T);
        void* ptr = MemoryManager::Get().Allocate(size);
        return static_cast<T*>(ptr);
    }

    void deallocate(T* ptr, std::size_t) {
        MemoryManager::Get().Deallocate(ptr);
    }

    template <typename U>
    struct rebind {
        using other = MMAllocator<U>;
    };

    // Facoltativi (ma utili per evitare warning/conflitti)
    using pointer = T*;
    using const_pointer = const T*;
    using reference = T&;
    using const_reference = const T&;
    using size_type = std::size_t;
    using difference_type = std::ptrdiff_t;
};

// Operatori richiesti per compatibilità con STL
template <typename T, typename U>
bool operator==(const MMAllocator<T>&, const MMAllocator<U>&) { return true; }

template <typename T, typename U>
bool operator!=(const MMAllocator<T>&, const MMAllocator<U>&) { return false; }

