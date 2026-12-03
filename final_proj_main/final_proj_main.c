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

#define LCD_ADDRESS 0x20
#define DEPTH_SENSOR_ADDRESS 0x5C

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


    // Light sensor state structure initialization
    veml7700_sensor_t light_sensor;
    lux_reading lux_reading;

    float status_lux = light_sensor_init(&light_sensor);

    // Power on the sensor (it's enabled by default after init, but can be toggled)
    veml7700_power_on(&light_sensor);

    sleep_ms(1000); // Short pause after power on

    // Pressure sensor initialization
    uint8_t status_pres;
    float pressure;
    char pressure_text[17];
    char lux_text[17];
    printf("\nLPS28 Test\n");
    sleep_ms(100);

    /* Initialize sensor */
    if (!LPS28_Init())
    {
        printf("Failed to find LPS28 sensor!\n");
        while (1)
        {
            sleep_ms(100);
        }
    }
    printf("LPS28 sensor found!\n");

    // LCD configuration (newer)
    lcd_t lcd;

    // Initialize LCD using I2C0
    lcd_init(&lcd, &i2c, LCD_ADDRESS, 16, 2);
    lcd_clear(&lcd);

    lcd_write_line(&lcd, 0, "Starting system");
    lcd_write_line(&lcd, 1, "Please wait...");
    sleep_ms(1000);

    // Initialize pressure sensor
    //    if (!lps28dfw_init(i2c0, SENSOR_ADDRESS))
    if (!LPS28_Init())
    {
        lcd_clear(&lcd);
        lcd_write_line(&lcd, 0, "Sensor ERROR");
        lcd_write_line(&lcd, 1, "Check wiring");
        while (1)
        {
            sleep_ms(100);
        }
    }

    lcd_clear(&lcd);

    while (true)
    {
        // Read in both ambient light and ALS light
        status_lux = read_light_sensor(&lux_reading, &light_sensor);
        sleep_ms(500); // Wait 1 second before next reading

        // Pressure Sensor readings
        /* Check pressure data-ready flag */
        status_pres = LPS28_ReadRegister(STATUS_REG);
        snprintf(lux_text, 17, "%.2f lux",lux_reading.lux_value);
        lcd_write_line(&lcd,1,lux_text);

        if (status_pres & PRESS_READY)
        {
            /* Read pressure */
            pressure = LPS28_ReadPressure();

            /* Print measurements */
            if (pressure >= 0.0f)
            {
                printf("Pressure (hPa): %.2f\n",
                       pressure);
                printf("----------------------\n");
                snprintf(pressure_text, 17, "%.2f hPa",pressure);
                lcd_write_line(&lcd, 0, pressure_text);
            }
            else
            {
                lcd_write_line(&lcd, 0, "Sensor read ERROR");
                lcd_write_line(&lcd, 1, "Check connection");
            }
        //     if (!sd_logger_write(time_s, pressure, lux_reading.lux_value))
        //     {
        //         printf("Failed to write to SD card\n");
        //     }
        //     else
        //     {
        //         printf("Data written to SD card\n");
        //     }
        //     sleep_until(next_sample_t);
         }
    }
}
