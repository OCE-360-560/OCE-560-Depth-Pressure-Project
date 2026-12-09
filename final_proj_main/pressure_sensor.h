
/*  
New Pressure sensor code base from chatgpt conversion of arduiono code from here: 
 https://learn.adafruit.com/adafruit-lps28-pressure-sensor/arduino 
 
 */

#ifndef PRESSURE_SENSOR_H
#define PRESSURE_SENSOR_H


#include "pico/stdlib.h"
#include "hardware/i2c.h"
#include <stdint.h>
#include <stdbool.h>
#include "lps28dfw_reg.h"
#include "i2c.h"

i2c_t i2c;


bool LPS28_ReadRegisters(uint8_t reg, uint8_t *data, uint8_t length, i2c_t *i2c);

void lps28dfw_init_1260hpa(void);

bool LPS28_WriteRegister(uint8_t reg, uint8_t value);

/* Read one register */
uint8_t LPS28_ReadRegister(uint8_t reg);

bool LPS28_Init(void);

float LPS28_ReadPressure(void);

float LPS28_ReadTemperature(void);

#endif