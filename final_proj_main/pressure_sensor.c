
/*  
New Pressure sensor code base from chatgpt conversion of arduiono code from here: 
 https://learn.adafruit.com/adafruit-lps28-pressure-sensor/arduino 
 
 */

#include "pico/stdlib.h"
#include "hardware/i2c.h"
#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include "lps28dfw_reg.h"
#include "i2c.h"



/* -------------------------------
   LPS28 Configuration
-------------------------------- */
// #define I2C_HZ (100 * 1000)
// #define SCAN_TIMEOUT_US 10000

#define LPS28_ADDRESS   0x5C

/* Sensor registers */
#define WHO_AM_I        0x0F
#define CTRL_REG1       0x10
#define CTRL_REG2       0x11
#define CTRL_REG3       0x12
#define CTRL_REG4       0x13

// #define STATUS_REG      0x27
#define PRESS_OUT       0x28

#define TEMP_OUT        0x2B

#define LPS28_ID        0xB4

#define I2C_PORT        i2c0

// #define PRESS_READY     0x01

/* -------------------------------
   I2C Register Functions
-------------------------------- */

/* Read sensor registers */
bool LPS28_ReadRegisters(uint8_t reg, uint8_t *data, uint8_t length)
{
    int result;

    result = i2c_write_blocking(I2C_PORT, LPS28_ADDRESS, &reg, 1, true);

    if (result < 0)
        return false;

    result = i2c_read_blocking(I2C_PORT, LPS28_ADDRESS, data, length, false);

    return result == length;
}

/* Write one sensor register */
bool LPS28_WriteRegister(uint8_t reg, uint8_t value)
{
    uint8_t buffer[2];

    buffer[0] = reg;
    buffer[1] = value;

    return i2c_write_blocking(I2C_PORT, LPS28_ADDRESS, buffer, 2, false) == 2;
}

/* Read one register */
uint8_t LPS28_ReadRegister(uint8_t reg)
{
    uint8_t data = 0;

    LPS28_ReadRegisters(reg, &data, 1);

    return data;
}

/* -------------------------------
   Initialize LPS28 Sensor
-------------------------------- */
void lps28dfw_init_1260hpa(void) {
    // CTRL_REG2 (0x11):
    // Bit 6 (FS_MODE) = 0 -> 1260 hPa full scale (Mode 1)
    // Bit 3 (BDU)     = 1 -> Block Data Update enabled
    // uint8_t ctrl2 = (0 << 6) | (1 << 3);
    uint8_t ctrl2 = (1 << 3) | (false ? (1 << 6) : 0);
    LPS28_WriteRegister(CTRL_REG2, ctrl2);

    // CTRL_REG1 (0x10):
    // ODR[3:0] = 0011 (10 Hz) shifted to bits 6:3 -> 0x18
    // AVG[2:0] = 000  (4 samples) in bits 2:0     -> 0x00
//     uint8_t ctrl1 = (0x03 << 3) | 0x00;
       uint8_t ctrl1 = (0x04 << 3) | 0x03;
LPS28_WriteRegister(CTRL_REG1, ctrl1);
}

bool LPS28_Init(void)
{
    uint8_t sensor_id;

    /* Check sensor identity */
    sensor_id = LPS28_ReadRegister(WHO_AM_I);
    if (sensor_id != LPS28_ID)
    {
        return false;
    }

    // /* Set 200 Hz ODR and 4-sample averaging */
    // if (!LPS28_WriteRegister(CTRL_REG1, 0x40))
    //     return false;

    // /* Enable 4060 hPa full-scale mode */
    // if (!LPS28_WriteRegister(CTRL_REG2, 0x40))
    //     return false;

    // /* Active-high, push-pull interrupt */
    // if (!LPS28_WriteRegister(CTRL_REG3, 0x08))
    //     return false;

    // /* Enable data-ready interrupt */
    // if (!LPS28_WriteRegister(CTRL_REG4, 0x20))
    //     return false;


    // // Added to potentially fix issue with pressure being to high by changing 
    // // The full-scale mode to 1260 hPa. This is done by setting the FS_MODE bit in CTRL_REG2 to 0.---- 12/5/26
    // lps28dfw_init_1260hpa();
    // CTRL_REG3 (0x12): Keep bit 0 (IF_ADD_INC = 1) enabled!
    // Use 0x09 if you need active-high interrupt + auto-increment, or 0x01 for default.
    if (!LPS28_WriteRegister(CTRL_REG3, 0x09))
        return false;

    // CTRL_REG4 (0x13): Enable data-ready on INT pin (optional if polling STATUS_REG)
    if (!LPS28_WriteRegister(CTRL_REG4, 0x20))
        return false;

    // CTRL_REG2 (0x11): FS_MODE = 0 (1260 hPa), BDU = 1 (Block Data Update)
    if (!LPS28_WriteRegister(CTRL_REG2, 0x08))
        return false;

    // CTRL_REG1 (0x10): ODR = 25 Hz (0x04 << 3), AVG = 32 samples (0x03)
    if (!LPS28_WriteRegister(CTRL_REG1, (0x04 << 3) | 0x03))
        return false;

    return true;
}

/* -------------------------------
   Read Pressure
-------------------------------- */

float LPS28_ReadPressure(void)
{
    uint8_t data[3];
    uint32_t raw_pressure;

    if (!LPS28_ReadRegisters(PRESS_OUT, data, 3))
        return -1.0f;

    raw_pressure = ((uint32_t)data[2] << 16) | ((uint32_t)data[1] << 8)  | ((uint32_t)data[0]);
    /* FS_MODE = 1:
       Resolution = 1/2048 hPa per LSB
    */

    // Sign-extend from 24-bit to 32-bit signed integer (two's complement)
    if (raw_pressure & 0x00800000) {
        raw_pressure |= 0xFF000000;
    }

    // return (float)raw_pressure / 2048.0f;
    return (float)raw_pressure / 4096.0f; // for 1260 hPa scale mode, resolution is 1/4096 hPa per LSB

}

float LPS28_ReadTemperature(void)
{
    uint8_t data[2];
    int16_t raw_temperature;

    if (!LPS28_ReadRegisters(TEMP_OUT, data, 2))
        return -999.0f;

    // raw_temperature = (int16_t)(((uint16_t)data[1] << 8) | data[0] );

    // /* Resolution = 0.01 degrees C */

    // return (float)raw_temperature * 0.01f;
     // Combine 16-bit signed temperature (100 LSB/°C)
    int16_t temp_counts = (int16_t)(((uint16_t)data[1] << 8) | data[0]);
    return temp_counts / 100.0f;
}