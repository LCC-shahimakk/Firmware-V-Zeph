#pragma once
#include <zephyr/drivers/gpio.h>

#define LED0_NODE DT_ALIAS(led0)
#define LED1_NODE DT_ALIAS(led1)
#define LED2_NODE DT_ALIAS(led2)

#define IN0_NODE DT_ALIAS(in0)
#define IN1_NODE DT_ALIAS(in1)
#define IN2_NODE DT_ALIAS(in2)

extern const struct gpio_dt_spec led0;
extern const struct gpio_dt_spec led1;
extern const struct gpio_dt_spec led2;

extern const struct gpio_dt_spec in0;
extern const struct gpio_dt_spec in1;
extern const struct gpio_dt_spec in2;

void init_gpio(void);