// Push button interrupt: counts debounced presses on GPIO 27

// A2_Digital _IO
// David Carter
// OCE_560
// Sept. 27, 2026

#ifndef PUSH_BUTTON_H
#define PUSH_BUTTON_H

#include <stdint.h>

// Set up the button pin and interrupt
void push_button_init(void);

// Number of presses
uint32_t push_button_get_count(void);

#endif
