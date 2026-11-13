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

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
UART_HandleTypeDef huart2;

/* USER CODE BEGIN PV */
volatile uint16_t ADC_value = 0; //global for interrupt access
volatile uint16_t ADC_flag = 0; //global for interrupt access

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_USART2_UART_Init(void);
/* USER CODE BEGIN PFP */
void ADC_init(void);
void UART_print(const char string[]);
void UART_print_mV(uint16_t mv);
uint16_t ADC_to_mV(uint16_t value);

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{
  /* USER CODE BEGIN 1 */
  uint16_t inputs[20];
  uint32_t min, max, sum, avg;

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_USART2_UART_Init();
  /* USER CODE BEGIN 2 */
  ADC_init();
  __enable_irq();

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
    for (uint8_t i = 0; i < 20; i++)
    {
    	ADC1->CR |= ADC_CR_ADSTART;
    	while (!ADC_flag);
    	inputs[i] = ADC_value;
    	ADC_flag = 0;
    }

    min = max = inputs[0];
    sum = 0;

    for (uint8_t i = 0; i < 20; i++)
    {
      if (inputs[i] < min)
        min = inputs[i];

      if (inputs[i] > max)
        max = inputs[i];

      sum += inputs[i];
    }

    avg = sum / 20;

    UART_print("Min: ");
    UART_print_mV(ADC_to_mV(min));
    UART_print(" V  Max: ");
    UART_print_mV(ADC_to_mV(max));
    UART_print(" V  Avg: ");
    UART_print_mV(ADC_to_mV(avg));
    UART_print(" V\r\n");

    HAL_Delay(500);
  }
  /* USER CODE END 3 */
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

// PA4 is ADC1 channel 9 on the STM32L476RG.
void ADC_init(void)
{
    HAL_Init();

    // Turn on clock for ADC
    RCC->AHB2ENR |= RCC_AHB2ENR_ADCEN;

    // ADC clock = HCLK / 1
    ADC123_COMMON->CCR = (ADC123_COMMON->CCR & ~ADC_CCR_CKMODE) | ADC_CCR_CKMODE_0;

    // Power up ADC and voltage regulator
    ADC1->CR &= ~ADC_CR_DEEPPWD;
    ADC1->CR |= ADC_CR_ADVREGEN;

    // Wait for ADC voltage regulator to power up
    for (volatile uint16_t i = 0; i < 1000; i++)
        for (volatile uint16_t j = 0; j < 100; j++);

    // Calibrate ADC in single-ended mode
    ADC1->CR &= ~(ADC_CR_ADEN | ADC_CR_ADCALDIF);
    ADC1->CR |= ADC_CR_ADCAL;          // start calibration
    while (ADC1->CR & ADC_CR_ADCAL);   // wait for calibration

    // PA0 is ADC1_IN5, single-ended mode
    ADC1->DIFSEL &= ~ADC_DIFSEL_DIFSEL_5;

    // Enable ADC
    ADC1->ISR = ADC_ISR_ADRDY;         // clear ADC Ready flag
    ADC1->CR |= ADC_CR_ADEN;
    while (!(ADC1->ISR & ADC_ISR_ADRDY));
    ADC1->ISR = ADC_ISR_ADRDY;         // clear ADC Ready flag

  // ADC1->SMPR1 = (ADC1->SMPR1 & ~(7 << 15)) | (0 << 15); // 2.5 clock cycles

  // ADC1->SMPR1 = (ADC1->SMPR1 & ~(7 << 15)) | (4 << 15); // 47.5 clock cyles
     ADC1->SMPR1 = (ADC1->SMPR1 & ~(7 << 15)) | (7 << 15); // 640.5 clock cycles

    // One conversion on channel 5
    ADC1->SQR1 = ADC_SQR1_SQ1_2 | ADC_SQR1_SQ1_0;


    // Enable ADC end-of-conversion interrupt
    ADC1->IER |= ADC_IER_EOCIE;
    ADC1->ISR = ADC_ISR_EOC;           // clear EOC by writing 1

    NVIC->ISER[0] = (1 << (ADC1_2_IRQn & 0x1F));
    __enable_irq();

    // Configure PA0 as analog input
    RCC->AHB2ENR |= RCC_AHB2ENR_GPIOAEN;
    GPIOA->AFR[0] = GPIOA->AFR[0] & ~0xF;
    GPIOA->MODER |= (0x3 << 0);
    GPIOA->ASCR |= GPIO_ASCR_ASC0;

}

void ADC1_2_IRQHandler(void)
{
    // Check for ADC1 end of conversion
    if (ADC1->ISR & ADC_ISR_EOC)
    {
        ADC_value = ADC1->DR; // reading DR also clears EOC
        ADC_flag = 1;
    }
}

void UART_print(const char string[])
{
  for (int i = 0; string[i] != '\0'; i++)
  {
    while (!(USART2->ISR & USART_ISR_TXE));
    USART2->TDR = (uint8_t)string[i];
  }
}

void UART_print_mV(uint16_t mv)
{
  char output[] = "0.00";
  uint16_t value = (mv + 5) / 10;

  output[0] = '0' + (value / 100);         // Volts digit (integer part)
  output[1] = '.';                         // Decimal point
  output[2] = '0' + ((value / 10) % 10);   // Tenths digit
  output[3] = '0' + (value % 10);          // Hundredths digit
  output[4] = '\0';                        // String terminator

  UART_print(output);
}

uint16_t ADC_to_mV(uint16_t value)
{
    int32_t mv = ((int32_t)value * 3300) / 4095; // 3.3 V and ADC range 0-4095

    if (mv < 0)
        mv = 0;

    return (uint16_t)mv;
}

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
