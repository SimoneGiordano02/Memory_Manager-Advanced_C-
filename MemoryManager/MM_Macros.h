#pragma once

#include "MemoryManager.h"

// Costruttore di un oggetto singolo
#define MM_NEW(T, ...) new (MemoryManager::Get().Allocate(sizeof(T))) T(__VA_ARGS__)

// Distruzione e deallocazione
#define MM_DELETE(ptr, T)         \
    do {                          \
        if (ptr) {                \
            ptr->~T();            \
            MemoryManager::Get().Deallocate(ptr); \
            ptr = nullptr;        \
        }                         \
    } while (0)

// malloc-style
#define MM_MALLOC(size) MemoryManager::Get().Allocate(size)
#define MM_FREE(ptr) MemoryManager::Get().Deallocate(ptr)


// NEW array
#define MM_NEW_A(T, count) \
    ([](std::size_t n) -> T* { \
        std::size_t totalSize = sizeof(std::size_t) + n * sizeof(T); \
        void* raw = MemoryManager::Get().Allocate(totalSize); \
        std::size_t* meta = static_cast<std::size_t*>(raw); \
        *meta = n; \
        T* array = reinterpret_cast<T*>(meta + 1); \
        for (std::size_t i = 0; i < n; ++i) \
            new (&array[i]) T(); \
        return array; \
    }(count))

// DELETE array
#define MM_DELETE_A(ptr, T) \
    do { \
        if (ptr) { \
            std::size_t* meta = reinterpret_cast<std::size_t*>(ptr) - 1; \
            std::size_t n = *meta; \
            for (std::size_t i = 0; i < n; ++i) \
                ptr[i].~T(); \
            MemoryManager::Get().Deallocate(meta); \
            ptr = nullptr; \
        } \
    } while (0)
