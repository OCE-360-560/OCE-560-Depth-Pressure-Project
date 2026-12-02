#include "pico/stdlib.h"
#include "hardware/i2c.h"
#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include "i2c.h"


//  Assignmnt 6
#define I2C_PORT        i2c0
#define I2C_SDA         16
#define I2C_SCL         17
// 100 kHz, not 400
#define I2C_HZ (100 * 1000)
#define SCAN_TIMEOUT_US 10000

/** Set up the I2C bus that the IMU (and later the INA219) share. */
static void I2C_Init(i2c_t *i2c)
{
    i2c_init(I2C_PORT, I2C_HZ);

    gpio_set_function(I2C_SDA, GPIO_FUNC_I2C);
    gpio_set_function(I2C_SCL, GPIO_FUNC_I2C);

    gpio_pull_up(I2C_SDA);
    gpio_pull_up(I2C_SCL);

    i2c->PORT = I2C_PORT;
    i2c->SDA = I2C_SDA; 
    i2c->SCL = I2C_SCL;
    i2c->HZ = I2C_HZ;
    return i2c;
}