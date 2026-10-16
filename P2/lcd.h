/*
 * lcd.h
 *
 *  Created on: Sep 25, 2026
 *      Author: bowman & justin
 */


#ifndef LCD_H
#define LCD_H

#include "main.h"

void LCD_init(void);
void LCD_command(uint8_t command);
void LCD_write_char(uint8_t letter);
void LCD_write_string(const char *text);
void set_bits(uint8_t bits);

#endif
