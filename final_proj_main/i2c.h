/*
 * imu.h
 * The IMU setup for the BNO080 sensor.
 *
 * Author: David Carter
 * License: MIT (see LICENSE)
 */
#ifndef IMU_H
#define IMU_H
#include <stdbool.h>
#include <stdint.h>
#include "hardware/i2c.h"   // i2c_inst_t, for imu_init()

/** One orientation reading. Angles in degrees; the quaternion is unitless. */
typedef struct {
  uint8_t PORT; 
  uint8_t SDA;
  uint8_t SCL;
  uint32_t HZ;
} i2c_t;

static void init_i2c_bus(i2c_t *i2c);


#endif
