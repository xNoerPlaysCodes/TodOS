#pragma once

#include "todos/drivers/driver.hpp"
#include <kstl/vector.hpp>
#include <kstl/span.hpp>
#include <kstl/string.hpp>

namespace todos::drv {
    class vga_t : public driver_i {
    public:
        struct cell_t {
            uint8_t clr;
            char chr;
        };
    private:
        kstd::vector<cell_t> backbuffer;
        kstd::span<volatile uint16_t> vram;

        int cx{}, cy{};
    public:
        void init() override;
        void send_event(event_t event) override;
        information_t get_info() const override;
        void shutdown() override;
    public:
        void clear(uint8_t clr = 0x0F);
    public:
        void write(kstd::span<cell_t> cells, int x, int y);
        void write(uint8_t clr, kstd::span<char> buffer, int x, int y);

        void print(uint8_t clr, kstd::span<char> buffer);
        void println(uint8_t clr, kstd::span<char> buffer);

        void print(uint8_t clr, const char *str);
        void println(uint8_t clr, const char *str);

        void print(uint8_t clr, const kstd::string &s);
        void println(uint8_t clr, const kstd::string &s);
    public:
        ~vga_t();
    };
}
