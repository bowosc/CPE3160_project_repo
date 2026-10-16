/*
 * keypad.h
 *
 *  Created on: Sep 25, 2026
 *      Author: bowman & justin
 */


#ifndef KEYPAD_H
#define KEYPAD_H

#include "main.h"

#define R1_Port GPIOB
#define R1_PIN  GPIO_PIN_0

#define R2_Port GPIOB
#define R2_PIN  GPIO_PIN_1

#define R3_Port GPIOB
#define R3_PIN  GPIO_PIN_2

#define R4_Port GPIOB
#define R4_PIN  GPIO_PIN_3

#define C1_Port GPIOB
#define C1_PIN  GPIO_PIN_4

#define C2_Port GPIOB
#define C2_PIN  GPIO_PIN_5

#define C3_Port GPIOB
#define C3_PIN  GPIO_PIN_6

char keypad(void);

#endif
