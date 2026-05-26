#include "kstl/types.hpp"
// yeah it can be used as a C header too

__attribute__((aligned(4096)))
uint32_t page_directory[1024];

__attribute__((aligned(4096)))
uint32_t first_page_table[1024];

extern void kernel_main(uint32_t, void*, const char *args);

void kload_main(uint32_t arg1, void *arg2) {
    for (int i = 0; i < 1024; ++i) {
        first_page_table[i] = (i * 0x1000) | 0x3;
    }

    page_directory[0] = ((uint32_t) first_page_table) | 3;

    __asm__ volatile ("mov %0, %%cr3" :: "r"(page_directory));

    uint32_t cr0 = 0;
    __asm__ volatile ("mov %0, %%cr0" :: "r"(cr0));
    cr0 |= 0x80000000;

    kernel_main(arg1, arg2, "default_graphics_driver=vgatext");
}
