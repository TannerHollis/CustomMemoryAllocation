
#include <cassert>

extern "C"
{
#include "memory_alloc.h"
}

int main()
{
    // Test 1: Initial allocation
    int8_t h1 = memory_alloc_init(10);
    assert(h1 != -1);
    uint8_t* ptr1 = (uint8_t*)memory_alloc_get_ptr(h1);
    assert(ptr1 != nullptr);

    // Test 2: Another allocation
    int8_t h2 = memory_alloc_init(200);
    assert(h2 != -1);

    // Test 3: Free the first allocation
    assert(memory_alloc_free(h1) == 1);

    // Test 4: Allocate again, should reuse the first block
    int8_t h3 = memory_alloc_init(5);
    assert(h3 == h1);

    // Test 5: Consolidation
    memory_alloc_consolidate();

    // Test 6: Get a pointer after consolidation and write to it
    uint8_t* ptr3 = (uint8_t*)memory_alloc_get_ptr(h3);
    assert(ptr3 != nullptr);
    for (int i = 0; i < 5; i++)
    {
        ptr3[i] = i;
    }

    // Test 7: Allocate a large block after consolidation
    int8_t h4 = memory_alloc_init(40000);
    assert(h4 != -1);

    // Test 8: Free all allocations
    assert(memory_alloc_free(h2) == 1);
    assert(memory_alloc_free(h3) == 1);
    assert(memory_alloc_free(h4) == 1);

    // Test 9: Final large allocation
    int8_t h5 = memory_alloc_init(48000);
    assert(h5 != -1);

    return 0;
}