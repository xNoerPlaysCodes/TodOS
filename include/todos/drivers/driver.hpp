#pragma once

#include "kstl/memory.hpp"
#include <kstl/types.hpp>

namespace todos::drv {
    enum class event_e : int {
        null = 0,
    };

    struct event_t {
        event_e type = event_e::null;
        void *data = nullptr;
    };

    struct information_t {
        const char *name = nullptr;
        uint32_t version = 0;
    };

    class driver_i {
    public:
        virtual void init() = 0;
        virtual void send_event(event_t event) = 0;
        virtual information_t get_info() const = 0;
        virtual void shutdown() = 0;
    public:
        virtual ~driver_i();
    };

    void register_drv(kstd::unique_ptr<driver_i> &&driver);
    void shutdown_all();
}

