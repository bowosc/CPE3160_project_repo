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



void SystemClock_Config(void);



int display_digit_on_leds(int digit);

void LCD_init(void);

void LCD_command(uint8_t command);

void LCD_write_char(uint8_t letter);

void LCD_write_string(const char *text);

void set_bits(uint8_t bits);

// PC0-PC7 => D0-D7
// GND => K
// 5V => A
// GND => VSS
// 5V => VDD
// 3v3 => Potentiometer => V0
// PA0 => RS
// PA1 => RW
// PA4 => E

int main(void)

{

	HAL_Init();


	SystemClock_Config();



	RCC->AHB2ENR |= RCC_AHB2ENR_GPIOCEN;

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

	GPIO_MODER_MODE7);



	GPIOC->MODER |= (GPIO_MODER_MODE0_0 |

	GPIO_MODER_MODE1_0 |

	GPIO_MODER_MODE2_0 |

	GPIO_MODER_MODE3_0 |

	GPIO_MODER_MODE4_0 |

	GPIO_MODER_MODE5_0 |

	GPIO_MODER_MODE6_0 |

	GPIO_MODER_MODE7_0);



	GPIOC->PUPDR &= ~(GPIO_PUPDR_PUPD0 |

	GPIO_PUPDR_PUPD1 |

	GPIO_PUPDR_PUPD2 |

	GPIO_PUPDR_PUPD3 |

	GPIO_PUPDR_PUPD4 |

	GPIO_PUPDR_PUPD5 |

	GPIO_PUPDR_PUPD6 |

	GPIO_PUPDR_PUPD7);



	GPIOC->PUPDR |= (GPIO_PUPDR_PUPD0_1 |

	GPIO_PUPDR_PUPD1_1 |

	GPIO_PUPDR_PUPD2_1 |

	GPIO_PUPDR_PUPD3_1 |

	GPIO_PUPDR_PUPD4_1 |

	GPIO_PUPDR_PUPD5_1 |

	GPIO_PUPDR_PUPD6_1 |

	GPIO_PUPDR_PUPD7_1);



	GPIOC->BRR = GPIO_PIN_0;

	//


	LCD_init();
	LCD_command(0x80); // Beginning of top line
	LCD_write_string("Hello World");

	LCD_command(0xC0); // Beginning of bottom line
	LCD_write_string("Assignment 3");

	while (1)
	{
	}

}


void LCD_write_string(const char *stringy)
{
    while (*text != '\0') // end of string array, stop.
    {
        LCD_write_char(*stringy);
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

