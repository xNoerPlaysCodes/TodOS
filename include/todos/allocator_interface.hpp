#pragma once

#include <kstl/types.hpp>

namespace todos {
    void heap_init(uint8_t *start, uint8_t *end);
    void* kmalloc(size_t);
    void kfree(void*);
}
