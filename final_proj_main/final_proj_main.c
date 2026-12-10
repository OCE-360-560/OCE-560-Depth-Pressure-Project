/*
 * final_proj_main.c
 * Main driver for project
 *
 * Authors: David Carter, Gage Matt , Peter Webster
 * License: MIT (see LICENSE)
 */
#include <stdio.h>
#include "pico/stdlib.h"
#include <stdint.h>

#include "hardware/gpio.h"
#include "hardware/adc.h"
#include "hardware/spi.h"
#include "hardware/i2c.h"
#include "hardware/pwm.h"
#include "hardware/uart.h"

#include "bno08x.h"
#include "air530.h"

#include "tf_card.h"
#include "light_sensor.h"
#include "pressure_sensor.h"
#include "push_button.h"
#include "sd_card_reader.h" // SD card logging
#include "LCD.h"
#include "VEML7700.h"
#include "lps28dfw_reg.h"
#include "i2c.h"
#include "pressure_depth.h"

/* -------------------------------
   LPS28 Configuration
-------------------------------- */
/* Sensor registers */
#define STATUS_REG 0x27
#define PRESS_READY 0x01

#define LCD_ADDRESS 0x20
#define SENSOR_ADDRESS 0x5C
#define SAMPLE_PERIOD_MS 500


#define LOG_HEADER "time(s), pressure (hpa), depth(m), lux, temperature (C)\r\n"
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
    double next_sample_t = get_absolute_time();                     // first sample delayed by one period
    char filepath[64]; // large enough to hold the path

    // Initialize standard I/O (for printf)
    stdio_init_all();
    sleep_ms(SAMPLE_PERIOD_MS); // Delay to allow terminal to open
    printf("Start - VEML7700 example\n");

    // Push button?
    push_button_init();

    // Initialize I2C for the light sensor and LCD
    i2c_t i2c={0};
    I2C_Init(&i2c);

    // initialize the SD card and SPI pins
    sd_logger_init(); 
    if (!sd_logger_open(PATH, LOG_HEADER))
    {
        printf("# SD open failed\r\n");
        halt();
    }

    // Light sensor state structure initialization
    veml7700_sensor_t light_sensor;
    lux_reading lux_reading;
    float status_lux = light_sensor_init(&light_sensor);
    int status_id= read_sensor_device_id(&light_sensor);

    // Power on the sensor (it's enabled by default after init, but can be toggled)
    veml7700_power_on(&light_sensor);
    sleep_ms(SAMPLE_PERIOD_MS); // Short pause after power on

    // Pressure sensor initialization
    uint8_t status_pres;
    float pressure_hpa;
    float temperature;
    float depth;
    float density = 1025.0f; // Seawater density kg/m3
    //float density = 1000.0f; // Fresh water density kg/m3
    char Depth_text[17];
    char Light_text[17];
    printf("\nLPS28 Test\n");
    sleep_ms(SAMPLE_PERIOD_MS);

    /* Initialize sensor */
    if (!LPS28_Init())
    {
        printf("Failed to find LPS28 sensor!\n");
        while (1)
        {
            sleep_ms(SAMPLE_PERIOD_MS);
        }
    }
    printf("LPS28 sensor found!\n");

    
    // LCD configuration
    lcd_t lcd;

    // Initialize LCD using I2C0
    lcd_init(&lcd, &i2c, LCD_ADDRESS, 16, 2);
    lcd_clear(&lcd);

    lcd_write_line(&lcd, 0, "Starting system");
    lcd_write_line(&lcd, 1, "Please wait...");

    // Initialize pressure sensor
    //    if (!lps28dfw_init(i2c0, SENSOR_ADDRESS))
    if (!LPS28_Init())
    {
        lcd_clear(&lcd);
        lcd_write_line(&lcd, 0, "Sensor ERROR");
        lcd_write_line(&lcd, 1, "Check wiring");
    }

    lcd_clear(&lcd);

    uint32_t last_count = push_button_get_count();

    lcd_write_line(&lcd, 0, "Calibrating:");
    sleep_ms(500);
    status_pres = LPS28_ReadRegister(STATUS_REG);
    float calibration;
    if (status_pres & PRESS_READY){
        calibration = LPS28_ReadPressure();
        snprintf(Depth_text, 17, "%.2f m",calibration);
        lcd_write_line(&lcd, 1, Depth_text);
        sleep_ms(500);
    }
    else{
        lcd_write_line(&lcd, 1, "No workie :((");
        sleep_ms(2000);
    }
    lcd_write_line(&lcd, 1, "Press Button UwU");
    while (true)
    {
        uint32_t current_count = push_button_get_count();
        if (current_count != last_count)
        {
            last_count = current_count;
            sd_logger_close(); // close the previous run's file
            snprintf(filepath, sizeof(filepath), "run_%03lu.csv", (unsigned long)current_count);
            if (!sd_logger_open(filepath, LOG_HEADER))
            {
                printf("# SD open failed\r\n");
                halt();
            }
            printf("Button pressed: logging to %s\r\n", filepath);
            lcd_write_line(&lcd, 1, filepath);
        }
        // Read in both ambient light and ALS light
        status_lux = read_light_sensor(&lux_reading, &light_sensor);
        snprintf(Light_text, 17, "%.2f lux",lux_reading.lux_value);

        // Pressure Sensor readings
        /* Check pressure data-ready flag */
        status_pres = LPS28_ReadRegister(STATUS_REG);

        if (status_pres & PRESS_READY)
        {
             /* Read pressure */
            pressure_hpa = LPS28_ReadPressure();

            temperature = LPS28_ReadTemperature();

            /* Print measurements */
            if (pressure_hpa >= 0.0f &&
                temperature != -999.0f)
            {
                depth = hpa_to_depth_m(pressure_hpa, density, calibration); // Assuming seawater density
                
                printf("Depth (m): %.2f\n",
                       depth);
                printf("----------------------\n");
                
                printf("Temperature (°C): %.2f\n",
                       temperature);
                printf("----------------------\n");
                snprintf(Depth_text, 17, "Depth: %.2f m",depth);
            }
            else
            {
                lcd_write_line(&lcd, 0, "Sensor read ERROR");
                lcd_write_line(&lcd, 1, "Check connection");
            } 
         }

         float next_sample_t = to_ms_since_boot(get_absolute_time())/1000.0f;                  // first sample delayed by one period
        // Write the data to the SD card for stretch goal
        lcd_write_line(&lcd, 0, Depth_text);
        //lcd_write_line(&lcd, 1, Light_text);
        if (!sd_logger_write(next_sample_t, pressure_hpa, depth, lux_reading.lux_value, temperature))
            //sleep_until(next_sample_t);
        sleep_ms(SAMPLE_PERIOD_MS);
    }
}
