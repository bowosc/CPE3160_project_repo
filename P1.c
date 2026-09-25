/*

* @file : main.c

* @brief : Main program body

*

* @attention

*

* <h2><center>&copy; Copyright (c) 2021 STMicroelectronics.

* All rights reserved.</center></h2>

*

* This software component is licensed by ST under BSD 3-Clause license,

* the "License"; You may not use this file except in compliance with the

* License. You may obtain a copy of the License at:

* opensource.org/licenses/BSD-3-Clause

*/



/* Includes ------------------------------------------------------------------*/

#include "main.h"

#include <stdio.h>
#include <string.h>



void SystemClock_Config(void);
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

int display_digit_on_leds(int digit);

void LCD_init(void);

void LCD_command(uint8_t command);

void LCD_write_char(uint8_t letter);

void LCD_write_string(const char *text);

void set_bits(uint8_t bits);

char keypad(void);

// LCD PINOUT
// PC0-PC7 => D0-D7
// GND => K
// 5V => A
// GND => VSS
// 5V => VDD
// 3v3 => Potentiometer => V0
// PA0 => RS
// PA1 => RW
// PA4 => E

// KEYPAD PINOUT
// PB0-6 => P0-6

// LED PINOUT
// PB8 => Resistor => LED => GND


int main(void)

{

	HAL_Init();


	SystemClock_Config();



	RCC->AHB2ENR |= RCC_AHB2ENR_GPIOCEN;
	RCC->AHB2ENR |= RCC_AHB2ENR_GPIOBEN;
	RCC->AHB2ENR |= RCC_AHB2ENR_GPIOAEN;



	GPIOA->MODER &= ~(GPIO_MODER_MODE0 |
	                  GPIO_MODER_MODE1 |
	                  GPIO_MODER_MODE4);

	GPIOA->MODER |= (GPIO_MODER_MODE0_0 |
	                 GPIO_MODER_MODE1_0 |
	                 GPIO_MODER_MODE4_0);

	GPIOA->PUPDR &= ~(GPIO_PUPDR_PUPD0 |
	                  GPIO_PUPDR_PUPD1 |
	                  GPIO_PUPDR_PUPD4);



	GPIOC->MODER &= ~(GPIO_MODER_MODE0 |

	GPIO_MODER_MODE1 |

	GPIO_MODER_MODE2 |

	GPIO_MODER_MODE3 |

	GPIO_MODER_MODE4 |

	GPIO_MODER_MODE5 |

	GPIO_MODER_MODE6 |

	GPIO_MODER_MODE7
	);



	GPIOC->MODER |= (GPIO_MODER_MODE0_0 |

	GPIO_MODER_MODE1_0 |

	GPIO_MODER_MODE2_0 |

	GPIO_MODER_MODE3_0 |

	GPIO_MODER_MODE4_0 |

	GPIO_MODER_MODE5_0 |

	GPIO_MODER_MODE6_0 |

	GPIO_MODER_MODE7_0

	);



	GPIOC->PUPDR &= ~(GPIO_PUPDR_PUPD0 |

	GPIO_PUPDR_PUPD1 |

	GPIO_PUPDR_PUPD2 |

	GPIO_PUPDR_PUPD3 |

	GPIO_PUPDR_PUPD4 |

	GPIO_PUPDR_PUPD5 |

	GPIO_PUPDR_PUPD6 |

	GPIO_PUPDR_PUPD7
	);



	GPIOC->PUPDR |= (GPIO_PUPDR_PUPD0_1 |

	GPIO_PUPDR_PUPD1_1 |

	GPIO_PUPDR_PUPD2_1 |

	GPIO_PUPDR_PUPD3_1 |

	GPIO_PUPDR_PUPD4_1 |

	GPIO_PUPDR_PUPD5_1 |

	GPIO_PUPDR_PUPD6_1 |

	GPIO_PUPDR_PUPD7_1

	);


	// PB8, just for LED output
	GPIOB->MODER &= ~GPIO_MODER_MODE8;
	GPIOB->MODER |= GPIO_MODER_MODE8_0;

	GPIOB->OTYPER &= ~GPIO_OTYPER_OT8;  // Push-pull
	GPIOB->PUPDR &= ~GPIO_PUPDR_PUPD8;  // No pull-up/down




	GPIOC->BRR = GPIO_PIN_0;


	// PB0-PB3 ar keypad row inputs
	GPIOB->MODER &= ~(GPIO_MODER_MODE0 |
	                  GPIO_MODER_MODE1 |
	                  GPIO_MODER_MODE2 |
	                  GPIO_MODER_MODE3);

	// PB4-PB6 are keypad column outputs
	GPIOB->MODER &= ~(GPIO_MODER_MODE4 |
	                  GPIO_MODER_MODE5 |
	                  GPIO_MODER_MODE6);

	GPIOB->MODER |= (GPIO_MODER_MODE4_0 |
	                 GPIO_MODER_MODE5_0 |
	                 GPIO_MODER_MODE6_0);

	// PB0-PB3 use pull-up resistors
	GPIOB->PUPDR &= ~(GPIO_PUPDR_PUPD0 |
	                  GPIO_PUPDR_PUPD1 |
	                  GPIO_PUPDR_PUPD2 |
	                  GPIO_PUPDR_PUPD3);

	GPIOB->PUPDR |= (GPIO_PUPDR_PUPD0_0 |
	                 GPIO_PUPDR_PUPD1_0 |
	                 GPIO_PUPDR_PUPD2_0 |
	                 GPIO_PUPDR_PUPD3_0);

	// start with all columns high
	GPIOB->BSRR = C1_PIN | C2_PIN | C3_PIN;


	// flicker LED to show we're turning on
	GPIOB->BSRR = GPIO_PIN_8;
	HAL_Delay(500);
	GPIOB->BRR = GPIO_PIN_8;


	// lcd crap
	LCD_init();
	LCD_command(0x80); // write to top line
	LCD_write_string("Enter your code");
	LCD_command(0xC0); // write to bottom line


	char CODE[5] = "1234";
	char current_code[5] = {0}; // empty string of length 4
	int lock_status = 0; // 1 = unlocked, 0 = locked
	GPIOB->BRR = GPIO_PIN_8; // LED off by default

	//	char s[10] = {'\0'};


	int char_index = 0;


	void reset_code_screen() {
		LCD_command(0x01); // clear screen
		LCD_command(0x80); // write to top row

		if (lock_status == 1) {

			// unlocked
			LCD_write_string("Box is unlocked!");

			LCD_command(0xC0); // write to bottom row

			LCD_write_string(CODE);



		} else if (lock_status == 0){

			// locked

			LCD_write_string("Enter code:");
			LCD_command(0xC0); // write to bottom row

			// show code as of now
			LCD_write_string(current_code);


		} else if (lock_status == 2) {
			// resettign code
			LCD_write_string("Enter new code:");
			LCD_command(0xC0);
			LCD_write_string(current_code);

		}

	}

	void reset_code_entry() {
		// reset entry
		char_index = 0;

		// empty mem
		memset(current_code, 0, sizeof current_code);

	}

	reset_code_screen();
	while (1) {

		char key = keypad();


		if (char_index == 4 && lock_status == 0) {

			LCD_command(0x80); // top line
			LCD_command(0x01); // clear

			if (strcmp(current_code, CODE) == 0) {

				LCD_write_string("Correct!");
				LCD_command(0x0C); // turn cursor off

				// turn on that LED
				GPIOB->BSRR = GPIO_PIN_8;
				lock_status = 1; // unlocked


			} else {

				LCD_write_string("Incorrect!");


			}

			LCD_command(0xC0); // back to bottom line
			HAL_Delay(1500);

			reset_code_entry();
			reset_code_screen();



		}
			else if (char_index == 4 && lock_status == 2)
		{
			// set new code

			strcpy(CODE, current_code);

			LCD_command(0x01);
			LCD_command(0x80);
			LCD_write_string("Code changed.");

			LCD_command(0xC0);
			LCD_write_string(CODE);

			HAL_Delay(1500);

			lock_status = 1;  // stay unlocked
			reset_code_entry();
			reset_code_screen();
		}


		if (key >= '0' && key <= '9' && lock_status != 1)
		{

			// add item to current_code
			current_code[char_index] = key;
			char_index++;
			current_code[char_index] = '\0'; // keep string ended

			reset_code_screen();

			HAL_Delay(100);
		}
		else if (key == '*')
		{
			if (lock_status == 0) {
				// clear code
				reset_code_entry();
				reset_code_screen();

			} else if (lock_status == 1) {

				lock_status = 2; // set-new-code mode

				LCD_command(0x80);
				LCD_write_string("Setting new code:");
				LCD_command(0xC0);

				reset_code_entry();
				reset_code_screen();
				LCD_command(0x0F);
			}


		}
		else if (key == '#')
		{
			// relock the box

			lock_status = 0;
			reset_code_screen();

			LCD_command(0x80);
			LCD_write_string("Re-locking box!");
			LCD_command(0xC0);

			HAL_Delay(2000);
			reset_code_entry();
			reset_code_screen();

			LCD_command(0x0F); // turn cursor on again
			GPIOB->BRR = GPIO_PIN_8; // turn led off again


		}

		HAL_Delay(20);

	}


	}


void LCD_write_string(const char *stringy)
{
	int text = 0;
    while (stringy[text] != '\0') // end of string array, stop.
    {
        LCD_write_char(stringy[text]);
        text++;
    }
}

void LCD_init(void)
{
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

char keypad(void){
	C1_Port->BRR = C1_PIN; // reset low for column 1

	C2_Port->BSRR = C2_PIN; // set high for column 2

	C3_Port->BSRR = C3_PIN; // set high for column 3


	if((R1_Port->IDR & R1_PIN) == 0)
			return '1';
	if((R2_Port->IDR & R2_PIN) == 0)
			return '4';
	if((R3_Port->IDR & R3_PIN) == 0)
			return '7';
	if((R4_Port->IDR & R4_PIN) == 0)
			return '*';


	C1_Port->BSRR = C1_PIN; // set high for column 1

	C2_Port->BRR = C2_PIN; // reset low for column 2

	C3_Port->BSRR = C3_PIN; // set high for column 3


	if((R1_Port->IDR & R1_PIN) == 0)
			return '2';
	if((R2_Port->IDR & R2_PIN) == 0)
			return '5';
	if((R3_Port->IDR & R3_PIN) == 0)
			return '8';
	if((R4_Port->IDR & R4_PIN) == 0)
			return '0';

	C1_Port->BSRR = C1_PIN; // set high for column 1

	C2_Port->BSRR = C2_PIN; // set high for column 2

	C3_Port->BRR = C3_PIN; // reset low for column 3

	if((R1_Port->IDR & R1_PIN) == 0)
			return '3';
	if((R2_Port->IDR & R2_PIN) == 0)
			return '6';
	if((R3_Port->IDR & R3_PIN) == 0)
			return '9';
	if((R4_Port->IDR & R4_PIN) == 0)
			return '#';

	return '\0'; // no key detected in C1, C2, or C3
}

int display_digit_on_leds(int digit)
	{

	switch (digit)

		{

		case 0:

		GPIOC->BRR = GPIO_PIN_0;

		GPIOC->BRR = GPIO_PIN_1;

		GPIOC->BRR = GPIO_PIN_2;

		break;



		case 1:

		GPIOC->BRR = GPIO_PIN_0;

		GPIOC->BRR = GPIO_PIN_1;

		GPIOC->BSRR = GPIO_PIN_2;

		break;



		case 2:

		GPIOC->BRR = GPIO_PIN_0;

		GPIOC->BSRR = GPIO_PIN_1;

		GPIOC->BRR = GPIO_PIN_2;

		break;



		case 3:

		GPIOC->BRR = GPIO_PIN_0;

		GPIOC->BSRR = GPIO_PIN_1;

		GPIOC->BSRR = GPIO_PIN_2;

		break;



		case 4:

		GPIOC->BSRR = GPIO_PIN_0;

		GPIOC->BRR = GPIO_PIN_1;

		GPIOC->BRR = GPIO_PIN_2;

		break;



		case 5:

		GPIOC->BSRR = GPIO_PIN_0;

		GPIOC->BRR = GPIO_PIN_1;

		GPIOC->BSRR = GPIO_PIN_2;

		break;



		case 6:

		GPIOC->BSRR = GPIO_PIN_0;

		GPIOC->BSRR = GPIO_PIN_1;

		GPIOC->BRR = GPIO_PIN_2;

		break;



		case 7:

		GPIOC->BSRR = GPIO_PIN_0;

		GPIOC->BSRR = GPIO_PIN_1;

		GPIOC->BSRR = GPIO_PIN_2;

		break;



		default:

		printf("Digit is too big! (< 7)\r\n");

		return 1;

	}



	return 0;

}



















/**

* @brief System Clock Configuration

* @retval None

*/

void SystemClock_Config(void)
	{
	RCC_OscInitTypeDef RCC_OscInitStruct = {0};
	RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};



	if (HAL_PWREx_ControlVoltageScaling(PWR_REGULATOR_VOLTAGE_SCALE1) != HAL_OK)
	{
		Error_Handler();
	}



	RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_MSI;

	RCC_OscInitStruct.MSIState = RCC_MSI_ON;

	RCC_OscInitStruct.MSICalibrationValue = 0;

	RCC_OscInitStruct.MSIClockRange = RCC_MSIRANGE_6;

	RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;

	RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_MSI;

	RCC_OscInitStruct.PLL.PLLM = 1;

	RCC_OscInitStruct.PLL.PLLN = 40;

	RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV7;

	RCC_OscInitStruct.PLL.PLLQ = RCC_PLLQ_DIV2;

	RCC_OscInitStruct.PLL.PLLR = RCC_PLLR_DIV2;



	if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
	{

		Error_Handler();

	}



	RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK |

	RCC_CLOCKTYPE_SYSCLK |

	RCC_CLOCKTYPE_PCLK1 |

	RCC_CLOCKTYPE_PCLK2;



	RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;

	RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;

	RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;

	RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;



	if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_4) != HAL_OK)

	{

	Error_Handler();

	}

}



void Error_Handler(void)
{

	__disable_irq();



	while (1)
	{

	}

}



#ifdef USE_FULL_ASSERT



void assert_failed(uint8_t *file, uint32_t line)

{

	(void)file;

	(void)line;

}



#endif

