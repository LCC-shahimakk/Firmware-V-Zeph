#include "sys_manager.h"
#include "hardware/io/gpio_mgr.h"
#include <zephyr/logging/log.h>

LOG_MODULE_REGISTER(sys_mgr);

int sys_manager_init(void) {
    int err;

    // 1. Initialize GPIO
    err = gpio_mgr_init();
    if (err) {
        LOG_ERR("GPIO Init Failed: %d", err);
        return err;
    }

    // 2. Initialize UART (Add this later)
    // err = uart_mgr_init();
    
    // 3. Initialize I2C (Add this later)
    // err = i2c_mgr_init();

    LOG_INF("System Hardware Initialized Successfully");
    return 0;
}