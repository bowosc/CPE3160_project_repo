/*
 * lcd.c
 *
 *  Created on: Sep 25, 2026
 *      Author: bowman & justin
 */

#include "lcd.h"

void LCD_write_string(const char *stringy)
{
	/*
	Writes a series of characters to the LCD screen.
	*/

	int text = 0;
    while (stringy[text] != '\0') // end of string array, stop.
    {
        LCD_write_char(stringy[text]);
        text++;
    }
}

void LCD_init(void)
{
	/*
	Start up the LCD screen.
	*/

    GPIOA->BRR = GPIO_PIN_0; // RS = 0
    GPIOA->BRR = GPIO_PIN_1; // RW = 0
    GPIOA->BRR = GPIO_PIN_4; // E = 0

    HAL_Delay(40);

    LCD_command(0x30);
    HAL_Delay(5);

    LCD_command(0x30);
    HAL_Delay(1);

    LCD_command(0x30);
    HAL_Delay(1);

    // set to 8 bit, 2 lines
    LCD_command(0x38);

    // turn off display
    LCD_command(0x08);

    // clear screen
    LCD_command(0x01);
    HAL_Delay(2);

    // cursor goes right to left
    LCD_command(0x06);

    // display and cursor on
    LCD_command(0x0F);
    // no cursor version
    // LCD_command(0x0C);
}

void LCD_command(uint8_t command)
{
	/*
	Sends a command to the LCD screen by setting the bits, then flicking enable on and off.
	*/

    GPIOA->BRR = GPIO_PIN_0; // RS = 0
    GPIOA->BRR = GPIO_PIN_1; // RW = 0
    GPIOA->BRR = GPIO_PIN_4; // E = 0
    //GPIOA->BRR = GPIO_PIN_2; // E = 0

    set_bits(command);

    GPIOA->BSRR = GPIO_PIN_4; // E = 1
    HAL_Delay(1);
    GPIOA->BRR = GPIO_PIN_4;  // E = 0

    HAL_Delay(1);
}

void LCD_write_char(uint8_t letter)
{
	/*
	Write a single character to the LCD display.
	*/

    GPIOA->BSRR = GPIO_PIN_0; // RS = 1
    GPIOA->BRR  = GPIO_PIN_1; // RW = 0
    GPIOA->BRR  = GPIO_PIN_4; // E = 0

    set_bits(letter);

    // enable then stop enabling. "writes" command so screen recieves it
    GPIOA->BSRR = GPIO_PIN_4; // E = 1
    HAL_Delay(1);
    GPIOA->BRR = GPIO_PIN_4;  // E = 0

    HAL_Delay(1);
}

void set_bits(uint8_t bits)
{
	/*
	Directly set bits on the wires going to the LCD.
	*/

	GPIOC->BRR = GPIO_PIN_0;
	GPIOC->BRR = GPIO_PIN_1;
	GPIOC->BRR = GPIO_PIN_2;
	GPIOC->BRR = GPIO_PIN_3;
	GPIOC->BRR = GPIO_PIN_4;
	GPIOC->BRR = GPIO_PIN_5;
	GPIOC->BRR = GPIO_PIN_6;
	GPIOC->BRR = GPIO_PIN_7;

	if ((bits & 0b00000001) == 0b00000001)
	{
		GPIOC->BSRR = GPIO_PIN_0;
	}

	if ((bits & 0b00000010) == 0b00000010)
	{
		GPIOC->BSRR = GPIO_PIN_1;
	}

	if ((bits & 0b00000100) == 0b00000100)
	{
		GPIOC->BSRR = GPIO_PIN_2;
	}

	if ((bits & 0b00001000) == 0b00001000)
	{
		GPIOC->BSRR = GPIO_PIN_3;
	}

	if ((bits & 0b00010000) == 0b00010000)
	{
		GPIOC->BSRR = GPIO_PIN_4;
	}

	if ((bits & 0b00100000) == 0b00100000)
	{
		GPIOC->BSRR = GPIO_PIN_5;
	}

	if ((bits & 0b01000000) == 0b01000000)
	{
		GPIOC->BSRR = GPIO_PIN_6;
	}

	if ((bits & 0b10000000) == 0b10000000)
	{
		GPIOC->BSRR = GPIO_PIN_7;
	}
}

