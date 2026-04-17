#ifndef GPIO_MGR_H
#define GPIO_MGR_H

#include <zephyr/types.h>
#include <stdbool.h>

// Professional Enum for your IO slots
typedef enum {
    IO_OUT_0,  // Onboard LED
    IO_OUT_1,  // Extra Output
    IO_IN_0,   // Onboard Button
    IO_IN_1    // Extra Input
} sys_io_t;

// Function Prototypes
int  gpio_mgr_init(void);
void gpio_mgr_set(sys_io_t pin, bool state);
bool gpio_mgr_get(sys_io_t pin);
void gpio_mgr_toggle(sys_io_t pin);

#endif