#include <kstl/runtime.hpp>
#include "kstl/memory.hpp"
#include "todos/allocator_interface.hpp"
#include "todos/drivers/vga.hpp"
#include "todos/system.hpp"
#include "lib/stb_sprintf.h"

struct multiboot_tag {
    uint32_t type;
    uint32_t size;
};

struct multiboot_info {
    uint32_t total_size;
    uint32_t reserved;
    uint8_t  data[];
};

extern uint8_t __kernel_end[];

extern "C" [[noreturn]] void kernel_main(uint32_t magic, multiboot_info *mb_info, const char *kernel_args) {
    uint8_t* ptr = (uint8_t*)&mb_info->data;

    while (true && false) {
        auto* tag = (multiboot_tag*)ptr;

        if (tag->type == 0) break;

        ptr += (tag->size + 7) & ~7; // 8-byte align
    }

    todos::heap_init(__kernel_end, 0x1000);
    
    kstd::rt_init init_data = {
        .allocator_info = {
            .alloc = todos::kmalloc,
            .free = todos::kfree
        },
        .panic = todos::panic
    };

    if (!kstd::init(init_data)) {
        todos::panic();
    }

    // kstd::unique_ptr<todos::drv::driver_i> vga_driver(new todos::drv::vga_t);
    // todos::drv::register_drv(kstd::move(vga_driver));

    todos::drv::vga_t vga;
    vga.init();
    
    {
        kstd::string s = "Hello, world!";
        vga.println(0x0F, "Hello, world!");
        vga.println(0x0F, "Welcome to TodOS");
    }

    char *buf = (char*) todos::kmalloc(128);

    vga.println(0x0F, "Current VGA Driver Info:");
    auto info = vga.get_info();
    stbsp_snprintf(buf, 128, "    Name: %s", info.name);
    vga.println(0x0F, buf);
    for (size_t i = 0; i < 128; ++i) buf[i] = '\0';
    stbsp_snprintf(buf, 128, "    Version: %d", info.version);
    vga.println(0x0F, buf);

    for (volatile size_t i = 0; i < 5000; i += 1) {
        for (volatile size_t i = 0; i < 5'000'000; i += 1) {}
    }

    // {
    //     volatile uint16_t *vram = (uint16_t*) 0xB8000;
    //
    //     for (size_t i = 0; i < 2000; ++i) {
    //         vram[i] = 0x0F << 8 | ' ';
    //     }
    //
    //     vram[0] = 0x0F << 8 | '$';
    // }

    todos::drv::shutdown_all();

    todos::panic(); // don't return :(
}
