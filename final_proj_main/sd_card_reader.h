/*
 * sd_card_reader.h
 * code for sd card functions and initializations
 *
 * Author: David Carter, Gage Matt, Peter Webster
 * License: MIT (see LICENSE)
 */
#ifndef SD_CARD_READER_H
#define SD_CARD_READER_H

/** Mount the card and open a file for appending.
 *   path:   file name on the card, e.g. "log.csv"
 *   header: written first, only if the file is new
 * Returns false if the card or file can't be opened. */

#include "pico/stdlib.h"
#include "hardware/spi.h"
#include "hardware/gpio.h"
#include "hardware/adc.h"
#include "hardware/spi.h"
#include "tf_card.h" // pico_fatfs: SD card pins and clock

void sd_logger_init(void);
void halt(void);

bool sd_logger_open(const char *path, const char *header);

/** Append one line and sync it to the card.
 * Returns false if any part didn't reach the card. */
bool sd_logger_write(float time_s, float pressure_hpa, float depth, float lux, float temp_c);

/** Close the file and unmount. Safe to remove after. */
void sd_logger_close(void);
#endif
