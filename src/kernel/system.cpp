#include "todos/system.hpp"
#include "todos/drivers/vga.hpp"
#include <kstl/types.hpp>

namespace todos {
    [[noreturn]] void panic() {
        drv::vga_t vga;
        vga.init();
        kstd::string s = "Kernel Panic! GGs";
        vga.write(0x4F, { s.data(), s.size() }, 40 - 8, 12);
        vga.shutdown();

        // asm volatile ("ud2");
        while (true) {}
    }
}
