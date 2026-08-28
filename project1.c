/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2021 STMicroelectronics.
  * All rights reserved.</center></h2>
  *
  * This software component is licensed by ST under BSD 3-Clause license,
  * the "License"; You may not use this file except in compliance with the
  * License. You may obtain a copy of the License at:
  *                        opensource.org/licenses/BSD-3-Clause
  *
  ******************************************************************************
  */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include <stdio.h>

////////////////////////
////// LED BLINK ///////
////////////////////////



void SystemClock_Config(void);

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

//	var_type main_var;
	HAL_Init();

	SystemClock_Config();

	// configure PC0, PC1 for GPIO output, push-pull
	// no pull up / pull down, high speed

	RCC->AHB2ENR |= (RCC_AHB2ENR_GPIOCEN);

	GPIOC->MODER &= ~(GPIO_MODER_MODE0 | GPIO_MODER_MODE1 | GPIO_MODER_MODE2);
	GPIOC->MODER |= (GPIO_MODER_MODE0_0 | GPIO_MODER_MODE1_0 | GPIO_MODER_MODE2_0);
	GPIOC->OTYPER &= ~(GPIO_OTYPER_OT0 | GPIO_OTYPER_OT1 | GPIO_OTYPER_OT2);
	GPIOC->PUPDR &= ~(GPIO_PUPDR_PUPD0 | GPIO_PUPDR_PUPD1 | GPIO_PUPDR_PUPD2);
	GPIOC->OSPEEDR |= ((3 << GPIO_OSPEEDR_OSPEED0_Pos) |(3 << GPIO_OSPEEDR_OSPEED1_Pos) | (3 << GPIO_OSPEEDR_OSPEED2_Pos));


	// configure PA4 for pull up / pull down

	RCC->AHB2ENR |= RCC_AHB2ENR_GPIOAEN; // clk on

	GPIOA->MODER &= ~(GPIO_MODER_MODE4);   // PA4 is input

	GPIOA->PUPDR &= ~(GPIO_PUPDR_PUPD4); // clears PU/PD reg
	GPIOA->PUPDR |= GPIO_PUPDR_PUPD4_1;   // sets to pull-down




	GPIOC->BRR = (GPIO_PIN_0); // preset PC0, PC1 to 0


	int counter = 0;
	int display_digit_on_leds(int digit);

	while (1) {

		if (GPIOA->IDR & GPIO_PIN_4) {
			display_digit_on_leds(counter);
		} else {
			display_digit_on_leds(0);
		}

		HAL_Delay(500);

		counter ++;
		if (counter > 7) {
			counter = 0;
		}



	}




//	  if (GPIOA->ODR & GPIO_PIN_5)
//		  GPIOA->BRR = GPIO_PIN_5;
//	  else
//		  GPIOA->BSRR = GPIO_PIN_5;
//	  HAL_Delay(500);


}

int display_digit_on_leds(int digit)
	{

	switch (digit) {
		case 0:
			// 0 0 0
			GPIOC->BRR = (GPIO_PIN_0); // turn on PC0
			GPIOC->BRR = (GPIO_PIN_1); // turn on PC1
			GPIOC->BRR = (GPIO_PIN_2); // turn on PC2

			break;
		case 1:

			// 0 0 1
			GPIOC->BRR = (GPIO_PIN_0);
			GPIOC->BRR = (GPIO_PIN_1);
			GPIOC->BSRR = (GPIO_PIN_2);

			break;
		case 2:

			// 0 1 0
			GPIOC->BRR = (GPIO_PIN_0);
			GPIOC->BSRR = (GPIO_PIN_1);
			GPIOC->BRR = (GPIO_PIN_2);

			break;
		case 3:
			// 0 1 1
			GPIOC->BRR = (GPIO_PIN_0);
			GPIOC->BSRR = (GPIO_PIN_1);
			GPIOC->BSRR = (GPIO_PIN_2);

			break;

		case 4:
			// 1 0 0

			GPIOC->BSRR = (GPIO_PIN_0);
			GPIOC->BRR = (GPIO_PIN_1);
			GPIOC->BRR = (GPIO_PIN_2);

			break;

		case 5:
			// 1 0 1
			GPIOC->BSRR = (GPIO_PIN_0);
			GPIOC->BRR = (GPIO_PIN_1);
			GPIOC->BSRR = (GPIO_PIN_2);

			break;

		case 6:

			// 1 1 0
			GPIOC->BSRR = (GPIO_PIN_0);
			GPIOC->BSRR = (GPIO_PIN_1);
			GPIOC->BRR = (GPIO_PIN_2);

			break;

		case 7:

			// 1 1 1
			GPIOC->BSRR = (GPIO_PIN_0);
			GPIOC->BSRR = (GPIO_PIN_1);
			GPIOC->BSRR = (GPIO_PIN_2);


			break;

		default:
			printf("Digit is too bit! ( <7 ) \n");
			return 1;
			break;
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

  /** Configure the main internal regulator output voltage
  */
  if (HAL_PWREx_ControlVoltageScaling(PWR_REGULATOR_VOLTAGE_SCALE1) != HAL_OK)
  {
    Error_Handler();
  }
  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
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
  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_4) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}

#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add their own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
