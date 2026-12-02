#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/gpio.h"
#include "hardware/adc.h"
#include "hardware/spi.h"
#include "hardware/i2c.h"
#include "hardware/pwm.h"
#include <stdint.h>
#include "tf_card.h"
#include "light_sensor.h"
#include "pressure_sensor.h"
#include "push_button.h"
#include "sd_card_reader.h" // SD card logging
#include "hardware/i2c.h"
#include "bno08x.h"
#include "air530.h"
#include "pico/stdlib.h"
#include "lcd.h"
#include "pico/stdlib.h"
#include "lcd.h"
#include "i2c.h"

// #include "VEML7700.h"

/* -------------------------------
   LPS28 Configuration
-------------------------------- */
/* Sensor registers */
#define STATUS_REG 0x27
#define PRESS_READY 0x01

#define LCD_ADDRESS 0x27
#define SENSOR_ADDRESS 0x5C

#define LOG_HEADER "time_s, pressure, lux\r\n"
#define PATH "Pressure Sensor Data.csv" // file name on the SD card

// Write a complete 16-character LCD line
static void lcd_write_line(lcd_t *lcd, uint row, const char *text)
{
    char line[17];
    snprintf(line, sizeof(line), "%-16.16s", text);
    lcd_move_to(lcd, 0, row);
    lcd_puts(lcd, line);
}

int main()
{
    // Initialize standard I/O (for printf)
    stdio_init_all();
    sleep_ms(2000); // Delay to allow terminal to open
    printf("Start - VEML7700 example\n");

    i2c_t i2c={0};
    I2C_Init(&i2c);


    // LCD configuration (newer)
    lcd_t lcd;

    // Initialize LCD using I2C0
    lcd_init(&lcd, &i2c, LCD_ADDRESS, 16, 2);
    lcd_clear(&lcd);

    lcd_write_line(&lcd, 0, "Starting system");
    sleep_ms(2000);
    lcd_write_line(&lcd, 1, "Please wait...");
    sleep_ms(2000);

    lcd_clear(&lcd);
}
