#include "todos/allocator_interface.hpp"
#include "todos/system.hpp"

#include "lib/stb_sprintf.h"

namespace todos {
    static uint8_t* heap_start;
    static uint8_t* heap_end;
    static uint8_t* heap_ptr;

    void heap_init(uint8_t *start, uint8_t *end) {
        heap_start = start;
        heap_end = end;
        heap_ptr = start;
    }

    void* kmalloc(size_t size) {
        size = (size + 7) & ~7; // align 8 bytes

        if (heap_ptr + size > heap_end) {
            return nullptr;
        }

        void *addr = heap_ptr;
        heap_ptr += size;
        return addr;
    }

    void kfree(void *) {}
}
