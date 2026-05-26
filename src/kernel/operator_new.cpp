#include <kstl/runtime.hpp>
#include <new>

namespace kstl_globals {
    extern kstd::rt_init g_init_data;
    extern void* (*malloc)(size_t);
    extern void (*free)(void*);
    extern void* (*aligned_alloc)(size_t, size_t);
}

// void* operator new(size_t sz) {
//     if (void* mem = kstl_globals::malloc(sz)) {
//         return mem;
//     }
//
//     throw std::bad_alloc{};
// }

void operator delete(void* mem) noexcept {
    kstl_globals::free(mem);
}

// void* operator new[](size_t sz) {
//     if (void* mem = kstl_globals::malloc(sz)) {
//         return mem;
//     }
//
//     throw std::bad_alloc{};
// }

void operator delete[](void* mem) noexcept {
    kstl_globals::free(mem);
}

void operator delete(void* mem, size_t sz) noexcept {
    (void)sz;
    kstl_globals::free(mem);
}

void operator delete[](void* mem, size_t sz) noexcept {
    (void)sz;
    kstl_globals::free(mem);
}

void* operator new(size_t sz, const std::nothrow_t&) noexcept {
    return kstl_globals::malloc(sz);
}

void* operator new[](size_t sz, const std::nothrow_t&) noexcept {
    return kstl_globals::malloc(sz);
}

void* operator new(size_t sz) {
    if (void* mem = kstl_globals::malloc(sz)) {
        return mem;
    }

    kstl_globals::g_init_data.panic();
    __builtin_unreachable();
}

void* operator new[](size_t sz) {
    if (void* mem = kstl_globals::malloc(sz)) {
        return mem;
    }

    kstl_globals::g_init_data.panic();
    __builtin_unreachable();
}

void operator delete(void* mem, const std::nothrow_t&) noexcept {
    kstl_globals::free(mem);
}

void operator delete[](void* mem, const std::nothrow_t&) noexcept {
    kstl_globals::free(mem);
}

// void* operator new(size_t sz, std::align_val_t align) {
//     if (void* mem = kstl_globals::aligned_alloc(
//             static_cast<size_t>(align),
//             sz)) {
//         return mem;
//     }
//
//     throw std::bad_alloc{};
// }
//
// void* operator new[](size_t sz, std::align_val_t align) {
//     if (void* mem = kstl_globals::aligned_alloc(
//             static_cast<size_t>(align),
//             sz)) {
//         return mem;
//     }
//
//     throw std::bad_alloc{};
// }

void operator delete(void* mem, std::align_val_t) noexcept {
    kstl_globals::free(mem);
}

void operator delete[](void* mem, std::align_val_t) noexcept {
    kstl_globals::free(mem);
}

void operator delete(
    void* mem,
    size_t,
    std::align_val_t) noexcept {

    kstl_globals::free(mem);
}

void operator delete[](
    void* mem,
    size_t,
    std::align_val_t) noexcept {

    kstl_globals::free(mem);
}
