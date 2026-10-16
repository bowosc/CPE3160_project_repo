/*
 * dac.h
 *
 *  Created on: Oct 16, 2026
 *      Author: bowman
 */
#ifndef DAC_H
#define DAC_H

#include "main.h"

void DAC_init(void);
void DAC_write(uint16_t value);
uint16_t DAC_volt_conv(uint16_t voltage_mv);

#endif
