#include "todos/system.hpp"
#include "todos/drivers/vga.hpp"
#include <kstl/types.hpp>
#include <kstl/span.hpp>
#include <lib/stb_sprintf.h>

namespace todos {
    [[noreturn]] void panic() {
        drv::vga_t vga;
        vga.init();
        auto die = [&vga] (const char *time) {
            vga.clear(0x1F);
            const char *s = " System ";
            vga.write(0x71, kstd::span<char> { (char*) s, kstd::strlen(s) }, 40 - 4, 6);
            
            constexpr int line_width = 30;
            s = "A fatal exception has occured.";
            vga.write(0x1F, kstd::span<char> { (char*) s, kstd::strlen(s) }, 40 - (line_width / 2), 8);
            
            s = "TodOS will restart in ";
            char buf[128];
            size_t len = kstd::strlen(s);
            for (size_t i = 0; i < len; ++i) {
                buf[i] = s[i];
            }
            buf[len] = time[0];
            vga.write(0x1F, kstd::span<char> { buf, len + 1 }, 40 - (line_width / 2), 9);
        };
        for (int i = 5; i >= 0; --i) {
            char c = '0' + i;
            die(&c);

            for (volatile size_t i = 0; i < 1'000'000'000; i += 1) {}
        }
        vga.shutdown();

        // Triple-fault to reboot
        asm volatile ("ud2");

        while (true) {
            asm volatile ("hlt");
        }
    }
}
