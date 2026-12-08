// Code for the button trigger to get the pressure sensor reading

// A2_Digital _IO 
// David Carter 
// OCE_560
// Sept. 27, 2026

#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/gpio.h"
#include "pico/time.h"
#include "push_button.h"

// Button Edition
#define BLUE_BUTTON 14

// Time keeping 
volatile uint64_t Blue_last_time = 0;
// volatile uint64_t blue_count = 0;
int blue_count = 0;

#define DEBOUNCE_TIME_US 2000 // 2 ms

// Push Button handles
void gpio_irq_handler(void)
{
    uint64_t now = time_us_64();

    // Read the interrupt status for GPIO bank 0
    uint32_t Blue_event = gpio_get_irq_event_mask(BLUE_BUTTON);

    // Button 1 pressing
    if (Blue_event & GPIO_IRQ_EDGE_FALL)
    {
        // Time check
        if ((now - Blue_last_time) > DEBOUNCE_TIME_US)
        {
            Blue_last_time = now;

            gpio_acknowledge_irq(BLUE_BUTTON, GPIO_IRQ_EDGE_FALL);
        }
    }
}

// Callback for button pushing (single button)
 void gpio_callback(uint gpio, uint32_t events)
{
    bool level_blue = gpio_get(gpio);
    if (level_blue)
    {
        (blue_count)++;
        printf("GPIO_blue %d is HIGH\r\n", gpio);
        // return blue_count;
    }
    else
    {
        printf("GPIO_blue %d is LOW\r\n", gpio);

    }

}
// Initialize the GPIO for the LED
void pico_led_init(int *blue_count)
{
    // set pin function for button press
    gpio_init(BLUE_BUTTON);
    gpio_set_dir(BLUE_BUTTON, GPIO_IN);
    gpio_pull_up(BLUE_BUTTON);

    // Install the raw IRQ handler
    gpio_add_raw_irq_handler(BLUE_BUTTON, gpio_irq_handler);

    // Enable falling-edge interrupts
    gpio_set_irq_enabled(BLUE_BUTTON, GPIO_IRQ_EDGE_FALL, true);

    // Enable GPIO interrupt processing
    irq_set_enabled(IO_IRQ_BANK0, true);

    // Single button callback
      gpio_set_irq_enabled_with_callback(
        BLUE_BUTTON,
        GPIO_IRQ_EDGE_RISE | GPIO_IRQ_EDGE_FALL,
        true,
        &gpio_callback);
}
