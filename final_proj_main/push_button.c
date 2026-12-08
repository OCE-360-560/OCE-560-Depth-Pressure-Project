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
#define PUSH_BUTTON 27

// Time keeping 
volatile uint64_t Button_last_time = 0;
// volatile uint64_t count = 0;
int count = 0;

#define DEBOUNCE_TIME_US 2000 // 2 ms

// Push Button handles
void gpio_irq_handler(void)
{
    uint64_t now = time_us_64();

    // Read the interrupt status for GPIO bank 0
    uint32_t Button_event = gpio_get_irq_event_mask(PUSH_BUTTON);

    // Button 1 pressing
    if (Button_event & GPIO_IRQ_EDGE_FALL)
    {
        // Time check
        if ((now - Button_last_time) > DEBOUNCE_TIME_US)
        {
            Button_last_time = now;

            gpio_acknowledge_irq(PUSH_BUTTON, GPIO_IRQ_EDGE_FALL);
        }
    }
}

// Callback for button pushing (single button)
 void gpio_callback(uint gpio, uint32_t events)
{
    bool level_Button = gpio_get(gpio);
    if (level_Button)
    {
        (count)++;
        printf("GPIO_Button %d is HIGH\r\n", gpio);
        // return count;
    }
    else
    {
        printf("GPIO_Button %d is LOW\r\n", gpio);

    }

}
// Initialize the GPIO for the LED
void pico_led_init(int *count)
{
    // set pin function for button press
    gpio_init(PUSH_BUTTON);
    gpio_set_dir(PUSH_BUTTON, GPIO_IN);
    gpio_pull_up(PUSH_BUTTON);

    // Install the raw IRQ handler
    gpio_add_raw_irq_handler(PUSH_BUTTON, gpio_irq_handler);

    // Enable falling-edge interrupts
    gpio_set_irq_enabled(PUSH_BUTTON, GPIO_IRQ_EDGE_FALL, true);

    // Enable GPIO interrupt processing
    irq_set_enabled(IO_IRQ_BANK0, true);

    // Single button callback
      gpio_set_irq_enabled_with_callback(
        PUSH_BUTTON,
        GPIO_IRQ_EDGE_RISE | GPIO_IRQ_EDGE_FALL,
        true,
        &gpio_callback);
}
