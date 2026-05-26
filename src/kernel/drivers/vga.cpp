#include "todos/drivers/vga.hpp"
#include "todos/drivers/driver.hpp"
#include "todos/system.hpp"

namespace todos::drv {
    void vga_t::init() {
        this->vram = {
            reinterpret_cast<volatile uint16_t*>(0xB8000),
            80 * 25
        };

        this->cx = 0;
        this->cy = 0;

        // backbuffer.resize(80 * 25);
        // kstd::fill(backbuffer.begin(), backbuffer.end(), cell_t {});
    }

    void vga_t::send_event(event_t event) {
        // TODO: Handle
    }

    information_t vga_t::get_info() const {
        return {
            .name = "Text-based VGA Driver",
            .version = 1
        };
    }

    void vga_t::shutdown() {
        this->backbuffer.resize(0);
    }

    void vga_t::clear() {
        for (size_t i = 0; i < 80*25; ++i) {
            this->vram[i] = (0x0F << 8) | ' ';
        }
        this->cx = 0;
        this->cy = 0;
    }

    void vga_t::write(kstd::span<cell_t> cells, int x, int y) {
        for (size_t i = 0; i < cells.size(); ++i) {
            uint16_t combined = cells[i].clr << 8 | cells[i].chr;
            size_t idx = y * 80 + (x + i);

            if (idx >= this->vram.size()) {
                return;
            }

            this->vram[idx] = combined;
            // this->backbuffer[idx] = { cells[i].clr, cells[i].chr };
        }
    }

    void vga_t::write(uint8_t clr, kstd::span<char> buffer, int x, int y) {
        for (size_t i = 0; i < buffer.size(); ++i) {
            uint16_t combined = clr << 8 | buffer[i];
            size_t idx = y * 80 + (x + i);

            if (idx >= this->vram.size()) {
                return;
            }

            this->vram[idx] = combined;
            // this->backbuffer[idx] = { clr, buffer[i] };
        }
    }

    void vga_t::print(uint8_t clr, kstd::span<char> buffer) {
        for (auto &c : buffer) {
            if (this->cx >= 80) {
                this->cx = 0;
                ++this->cy;
            }

            if (this->cy >= 25) {
                for (size_t i = 0; i < 80*25; ++i) {
                    this->vram[i] = 0x0F << 8 | ' ';
                }

                cy = 0;
            }
            size_t idx = this->cy * 80 + this->cx++;

            if (idx >= this->vram.size()) {
                return;
            }

            this->vram[idx] = clr << 8 | c;
            // this->backbuffer[idx] = { clr, c };
        }
    }

    void vga_t::println(uint8_t clr, kstd::span<char> buffer) {
        this->print(clr, buffer);
        ++cy;
        cx = 0;
    }

    void vga_t::print(uint8_t clr, const char *buffer) {
        this->print(clr, kstd::span<char> { (char*) buffer, kstd::strlen(buffer) });
    }

    void vga_t::println(uint8_t clr, const char *buffer) {
        this->println(clr, kstd::span<char> { (char*) buffer, kstd::strlen(buffer) });
    }

    void vga_t::print(uint8_t clr, const kstd::string &s) {
        this->print(clr, { s.data(), s.size() });
    }
    
    void vga_t::println(uint8_t clr, const kstd::string &s) {
        this->println(clr, { s.data(), s.size() });
    }

    vga_t::~vga_t() {}
}
