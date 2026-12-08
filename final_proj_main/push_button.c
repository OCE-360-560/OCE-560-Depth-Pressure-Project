// Code for the button trigger to get the pressure sensor reading

// A2_Digital _IO
// David Carter
// OCE_560
// Sept. 27, 2026

#include "pico/stdlib.h"
#include "hardware/gpio.h"
#include "push_button.h"

#define PUSH_BUTTON      27
#define DEBOUNCE_TIME_US 50000 // 50 ms

static volatile uint32_t count = 0;
static volatile uint64_t last_press_us = 0;

static void button_callback(uint gpio, uint32_t events)
{
    if (gpio != PUSH_BUTTON || !(events & GPIO_IRQ_EDGE_FALL))
        return;

    uint64_t now = time_us_64();
    if (now - last_press_us > DEBOUNCE_TIME_US)
    {
        last_press_us = now;
        count++;
    }
}

void push_button_init(void)
{
    gpio_init(PUSH_BUTTON);
    gpio_set_dir(PUSH_BUTTON, GPIO_IN);
    gpio_pull_up(PUSH_BUTTON);
    gpio_set_irq_enabled_with_callback(PUSH_BUTTON, GPIO_IRQ_EDGE_FALL, true, &button_callback);
}

uint32_t push_button_get_count(void)
{
    return count;
}
