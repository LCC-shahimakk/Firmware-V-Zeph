#include "gpio_mgr.h"
#include <zephyr/drivers/gpio.h>
#include <zephyr/logging/log.h>

LOG_MODULE_REGISTER(gpio_mgr);

// Get specs from DeviceTree Aliases
static const struct gpio_dt_spec io_map[] = {
    [IO_OUT_0] = GPIO_DT_SPEC_GET(DT_ALIAS(out0), gpios),
    [IO_OUT_1] = GPIO_DT_SPEC_GET(DT_ALIAS(out1), gpios),
    [IO_IN_0]  = GPIO_DT_SPEC_GET(DT_ALIAS(in0), gpios),
    [IO_IN_1]  = GPIO_DT_SPEC_GET(DT_ALIAS(in1), gpios),
};

int gpio_mgr_init(void) {
    int ret;
    for (int i = 0; i < ARRAY_SIZE(io_map); i++) {
        if (!gpio_is_ready_dt(&io_map[i])) {
            LOG_ERR("GPIO slot %d not ready", i);
            return -1;
        }

        // Configure Outputs vs Inputs
        if (i <= IO_OUT_1) {
            ret = gpio_pin_configure_dt(&io_map[i], GPIO_OUTPUT_INACTIVE);
        } else {
            ret = gpio_pin_configure_dt(&io_map[i], GPIO_INPUT);
        }
        
        if (ret < 0) return ret;
    }
    return 0;
}

void gpio_mgr_set(sys_io_t pin, bool state) {
    gpio_pin_set_dt(&io_map[pin], state);
}

bool gpio_mgr_get(sys_io_t pin) {
    return gpio_pin_get_dt(&io_map[pin]);
}

void gpio_mgr_toggle(sys_io_t pin) {
    gpio_pin_toggle_dt(&io_map[pin]);
}