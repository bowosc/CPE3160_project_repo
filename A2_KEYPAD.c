/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define R1_Port GPIOC
#define R1_PIN (0x1) // PC0

#define R2_Port GPIOC
#define R2_PIN (0x1 << 1) // PC1

#define R3_Port GPIOC
#define R3_PIN (0x1 << 2) // PC2

#define R4_Port GPIOC
#define R4_PIN (0x1 << 3) // PC3

#define C1_Port GPIOC
#define C1_PIN (0x1 << 4) // PC4

#define C2_Port GPIOC
#define C2_PIN (0x1 << 5) // PC5

#define C3_Port GPIOC
#define C3_PIN (0x1 << 6) // PC6
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
UART_HandleTypeDef huart2;

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_USART2_UART_Init(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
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

int main(){
  //	var_type main_var;
  HAL_Init();

  SystemClock_Config();

  RCC->AHB2ENR |= RCC_AHB2ENR_GPIOCEN;

  // PC0–PC3: keypad rows, inputs
  GPIOC->MODER &= ~(GPIO_MODER_MODE0 | GPIO_MODER_MODE1 |
                    GPIO_MODER_MODE2 | GPIO_MODER_MODE3);

  /* PC4–PC6: keypad columns, outputs
      PC7–PC10: binary LEDs, outputs */
  GPIOC->MODER &= ~(GPIO_MODER_MODE4  | GPIO_MODER_MODE5  |
                    GPIO_MODER_MODE6  | GPIO_MODER_MODE7  |
                    GPIO_MODER_MODE8  | GPIO_MODER_MODE9  |
                    GPIO_MODER_MODE10);

  GPIOC->MODER |=  (GPIO_MODER_MODE4_0  | GPIO_MODER_MODE5_0 |
                    GPIO_MODER_MODE6_0  | GPIO_MODER_MODE7_0 |
                    GPIO_MODER_MODE8_0  | GPIO_MODER_MODE9_0 |
                    GPIO_MODER_MODE10_0);

  // Rows use pull-ups
  GPIOC->PUPDR &= ~(GPIO_PUPDR_PUPD0 | GPIO_PUPDR_PUPD1 |
                    GPIO_PUPDR_PUPD2 | GPIO_PUPDR_PUPD3);

  GPIOC->PUPDR |=  (GPIO_PUPDR_PUPD0_0 | GPIO_PUPDR_PUPD1_0 |
                    GPIO_PUPDR_PUPD2_0 | GPIO_PUPDR_PUPD3_0);

  // Start columns high and LEDs off
  GPIOC->BSRR = C1_PIN | C2_PIN | C3_PIN |
                GPIO_PIN_7 | GPIO_PIN_8 |
                GPIO_PIN_9 | GPIO_PIN_10;


  int counter = 0;
  int display_digit_on_leds(int digit);

  while (1) {

    char key = keypad();

    if (key >= '0' && key <= '9')
        {
            display_digit_on_leds(key - '0');
            HAL_Delay(100);
        }
    else if (key == '*' || key == '#'){

      display_digit_on_leds(key);
      HAL_Delay(100);
        }


    HAL_Delay(300);

    counter ++;
    if (counter > 9) {
      counter = 0;
    }
  }
}


int display_digit_on_leds(int digit)
{
    GPIOC->BRR = GPIO_PIN_7 | GPIO_PIN_8 |
                  GPIO_PIN_9 | GPIO_PIN_10;  // all LEDs off

    switch (digit)
    {
        case 0:
            break;

        case 1:                         // 0001
            GPIOC->BSRR = GPIO_PIN_7;
            break;

        case 2:                         // 0010
            GPIOC->BSRR = GPIO_PIN_8;
            break;

        case 3:                         // 0011
            GPIOC->BSRR = GPIO_PIN_8 | GPIO_PIN_7;
            break;

        case 4:                         // 0100
            GPIOC->BSRR = GPIO_PIN_9;
            break;

        case 5:                         // 0101
            GPIOC->BSRR = GPIO_PIN_9 | GPIO_PIN_7;
            break;

        case 6:                         // 0110
            GPIOC->BSRR = GPIO_PIN_9 | GPIO_PIN_8;
            break;

        case 7:                         // 0111
            GPIOC->BSRR = GPIO_PIN_9 | GPIO_PIN_8 | GPIO_PIN_7;
            break;

        case 8:                         // 1000
            GPIOC->BSRR = GPIO_PIN_10;
            break;

        case 9:                         // 1001
            GPIOC->BSRR = GPIO_PIN_10 | GPIO_PIN_7;
            break;

        case '*':
        	GPIOC->BSRR = GPIO_PIN_7 | GPIO_PIN_8 |
        	              GPIO_PIN_9 | GPIO_PIN_10;  // all LEDs off
        	break;

        case '#':
        	GPIOC->BRR = GPIO_PIN_7 | GPIO_PIN_8 |
        	              GPIO_PIN_9 | GPIO_PIN_10;  // all LEDs on
        	break;

        default:
            return 1;
    }

    return 0;
}

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */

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
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLM = 1;
  RCC_OscInitStruct.PLL.PLLN = 10;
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

/**
  * @brief USART2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_USART2_UART_Init(void)
{

  /* USER CODE BEGIN USART2_Init 0 */

  /* USER CODE END USART2_Init 0 */

  /* USER CODE BEGIN USART2_Init 1 */

  /* USER CODE END USART2_Init 1 */
  huart2.Instance = USART2;
  huart2.Init.BaudRate = 115200;
  huart2.Init.WordLength = UART_WORDLENGTH_8B;
  huart2.Init.StopBits = UART_STOPBITS_1;
  huart2.Init.Parity = UART_PARITY_NONE;
  huart2.Init.Mode = UART_MODE_TX_RX;
  huart2.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart2.Init.OverSampling = UART_OVERSAMPLING_16;
  huart2.Init.OneBitSampling = UART_ONE_BIT_SAMPLE_DISABLE;
  huart2.AdvancedInit.AdvFeatureInit = UART_ADVFEATURE_NO_INIT;
  if (HAL_UART_Init(&huart2) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART2_Init 2 */

  /* USER CODE END USART2_Init 2 */

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
/* USER CODE BEGIN MX_GPIO_Init_1 */
/* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOH_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(LD2_GPIO_Port, LD2_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin : B1_Pin */
  GPIO_InitStruct.Pin = B1_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_FALLING;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(B1_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pin : LD2_Pin */
  GPIO_InitStruct.Pin = LD2_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(LD2_GPIO_Port, &GPIO_InitStruct);

/* USER CODE BEGIN MX_GPIO_Init_2 */
/* USER CODE END MX_GPIO_Init_2 */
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
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */