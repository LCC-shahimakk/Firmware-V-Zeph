#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>
#include "app/sys_manager.h"

LOG_MODULE_REGISTER(main);

int main(void) {
    // Initialize all hardware via the manager
    if (sys_manager_init() < 0) {
        LOG_ERR("System initialization failed. Halting.");
        return 0; 
    }

    LOG_INF("Firmware-V-Zeph started successfully.");

    while (1) {
        // Main thread can now be used for system heartbeats
        // or low-priority background monitoring.
        k_msleep(1000);
    }
    
    return 0;
}