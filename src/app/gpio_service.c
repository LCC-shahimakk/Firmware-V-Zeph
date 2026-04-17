#include <zephyr/kernel.h>
#include "hardware/io/gpio_mgr.h"

/* 1. Task Configuration lives here now */
#define GPIO_STACK_SIZE 512
#define GPIO_PRIORITY 7

/* 2. The logic remains encapsulated here */
void gpio_service_handler(void *p1, void *p2, void *p3) {
    while (1) {
        if (gpio_mgr_get(IO_IN_0)) {
            gpio_mgr_set(IO_OUT_0, true);
        } else {
            gpio_mgr_set(IO_OUT_0, false);
        }
        k_msleep(50); 
    }
}

/* 3. Static Thread Definition */
K_THREAD_DEFINE(gpio_service_id, GPIO_STACK_SIZE,
                gpio_service_handler, NULL, NULL, NULL,
                GPIO_PRIORITY, 0, 0);