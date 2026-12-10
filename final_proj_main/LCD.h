/*
 * LCD.h
 * LCD screen functions and in itialization
 *
 * Author: David Carter, Gage Matt, Peter Webster
 * License: MIT (see LICENSE)
 */
#ifndef LCD_H
#define LCD_H

#include "pico/stdlib.h"
#include "hardware/i2c.h"
#include <stdint.h>
#include <stdbool.h>
#include "i2c.h"

#include "veml7700.h" // Include the library header"
#include "hardware/clocks.h"
#include "hardware/sync.h"

typedef struct {
    i2c_inst_t *i2c;
    
    uint8_t address;
    uint sda_pin;
    uint scl_pin;

    uint columns;
    uint lines;

    uint cursor_x;
    uint cursor_y;

    bool backlight;
    bool implied_newline;
} lcd_t;

// void lcd_init(lcd_t *lcd, i2c_inst_t *i2c,
//               uint sda, uint scl,
//               uint8_t address,
//               uint columns, uint lines);
void lcd_init(lcd_t *lcd, i2c_t *i2c, uint8_t address, uint8_t columns, uint8_t lines);
void lcd_clear(lcd_t *lcd);
void lcd_home(lcd_t *lcd);

void lcd_display_on(lcd_t *lcd);
void lcd_display_off(lcd_t *lcd);

void lcd_show_cursor(lcd_t *lcd);
void lcd_hide_cursor(lcd_t *lcd);

void lcd_blink_cursor_on(lcd_t *lcd);
void lcd_blink_cursor_off(lcd_t *lcd);

void lcd_backlight_on(lcd_t *lcd);
void lcd_backlight_off(lcd_t *lcd);

void lcd_move_to(lcd_t *lcd, uint x, uint y);

void lcd_putchar(lcd_t *lcd, char c);
void lcd_puts(lcd_t *lcd, const char *str);

void lcd_custom_char(lcd_t *lcd, uint location,
                     const uint8_t charmap[8]);

#endif
