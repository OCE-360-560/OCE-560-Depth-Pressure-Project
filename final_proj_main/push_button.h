// Code for the button trigger to get the pressure sensor reading

// A2_Digital _IO 
// David Carter 
// OCE_560
// Sept. 27, 2026

#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/gpio.h"
#include "pico/time.h"


// Push Button handles
void gpio_irq_handler(void);

// Callback for button pushing (single button)
 void gpio_callback(uint gpio, uint32_t events);


// Initialize the GPIO for the LED
void pico_led_init(int *blue_count); // add to while loop