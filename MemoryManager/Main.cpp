#include <iostream>
#include <vector>
#include "MM_Macros.h"
#include "MMAllocator.h"

struct Foo {
    int x;
    Foo(int v = 0) : x(v) {
        std::cout << "[Foo ctor] x=" << x << "\n";
    }
    ~Foo() {
        std::cout << "[Foo dtor] x=" << x << "\n";
    }
};

int main() {
    std::cout << "=== Memory Manager Final Test ===\n";

    // 1. Uso MM_NEW / MM_DELETE
    Foo* f = MM_NEW(Foo, 42);
    std::cout << "Foo value: " << f->x << "\n";
    MM_DELETE(f, Foo);

    // 2. Uso array con MM_NEW_A / MM_DELETE_A
    Foo* arr = MM_NEW_A(Foo, 3);
    arr[0].x = 1; arr[1].x = 2; arr[2].x = 3;
    for (int i = 0; i < 3; i++)
        std::cout << "arr[" << i << "]=" << arr[i].x << "\n";
    MM_DELETE_A(arr, Foo);

    // 3. Uso stile malloc/free
    void* raw = MM_MALLOC(128);
    std::cout << "Allocated 128 bytes via MM_MALLOC\n";
    MM_FREE(raw);

    // 4. Uso STL con MMAllocator
    std::vector<int, MMAllocator<int>> vec;
    vec.push_back(10);
    vec.push_back(20);
    vec.push_back(30);
    std::cout << "Vector values:";
    for (int v : vec) std::cout << " " << v;
    std::cout << "\n";

    // Stampa finale delle stats
    MemoryManager::Get().PrintStats();

    return 0;
}
