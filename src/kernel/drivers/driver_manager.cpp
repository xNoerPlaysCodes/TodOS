#include "kstl/memory.hpp"
#include <todos/drivers/driver.hpp>
#include <kstl/vector.hpp>

namespace todos::drv {
    static kstd::vector<kstd::unique_ptr<driver_i>>& get_drv_ls() {
        static kstd::vector<kstd::unique_ptr<driver_i>> registered_drivers;
        return registered_drivers;
    }

    void register_drv(kstd::unique_ptr<driver_i> &&drv) {
        get_drv_ls().push_back(kstd::move(drv));
    }

    void shutdown_all() {
        for (auto &drv : get_drv_ls()) {
            drv->shutdown();
        } 
    }
}
