#include <todos/system.hpp>
#include <kstl/types.hpp>
#include <kstl/stdlib.hpp>

extern "C" void __cxa_pure_virtual() {
    todos::panic();
}

extern "C" void memcpy(void *__restrict dst, const void *__restrict src, size_t len) {
    kstd::memcpy(dst, src, len);
}

extern "C" void memset(void *dst, int c, size_t count) {
    __builtin_memset(dst, c, count);
}

extern "C" int __cxa_guard_acquire(unsigned long long* g) {
    return !*(char*)g;
}

extern "C" void __cxa_guard_release(unsigned long long* g) {
    *(char*)g = 1;
}

extern "C" void __cxa_guard_abort(unsigned long long*) {}

extern "C" int __cxa_atexit(void (*func)(void*), void* arg, void* dso) {
    (void)func; (void)arg; (void)dso;
    return 0;
}

extern "C" void* __dso_handle = (void*)0;
