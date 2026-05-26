#pragma once

#include <kstl/types.hpp>

namespace todos {
    void heap_init(void *mem, size_t sz);
    void* kmalloc(size_t);
    void kfree(void*);
}
