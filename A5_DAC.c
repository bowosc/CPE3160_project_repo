
#include "main.h"

void SystemClock_Config(void);
static void MX_GPIO_Init(void);

void DAC_init(void)
{

	// a7 is SDO (which is SDI from the DAC's perspective)
	// a5 is SCK
	// a4 is CS

    RCC->AHB2ENR |= (RCC_AHB2ENR_GPIOAEN);

    // PA5 (SCK) to alternate-function mode
    GPIOA->MODER &= ~(3 << 10);
    GPIOA->MODER |= (2 << 10);

    // PA7 (MOSI) to alternate-function mode
    GPIOA->MODER &= ~(3 << 14);
    GPIOA->MODER |= (2 << 14);

    // Set PA5/PA7 to alternate function mode for SPI1 (AF5)
    GPIOA->AFR[0] &= ~((0xF << 20) | (0xF << 28));
    GPIOA->AFR[0] |= ((5 << 20) | (5 << 28));

    // PA4 (CS) to general purpose output
    GPIOA->MODER &= ~(3 << 8);
    GPIOA->MODER |= (1 << 8);

    // Set PA4 to start high
    GPIOA->BSRR = (1 << 4);

    // Enable clock for SPI1
    RCC->APB2ENR |= (RCC_APB2ENR_SPI1EN);

    SPI1->CR1 = (1 << 2) | // MSTR
                (1 << 9) | // SSM
                (1 << 8) | // SSI
                (2 << 3);

    SPI1->CR2 = (15 << 8);     // DS[3:0] = 1111 = 16-bit data size
    SPI1->CR1 |= SPI_CR1_SPE;  // enable SPI1
}

void DAC_write(uint16_t value)
{
    if (value > 4095) // make sure value stays in bound of DAC
    {
        value = 4095;
    }

    uint16_t command = 0x3000 | value; // active, 1x gain, unbuffered

    GPIOA->BRR = (1 << 4);

    while (!(SPI1->SR & SPI_SR_TXE))
    {
    }

    SPI1->DR = command;

    while (SPI1->SR & SPI_SR_BSY)
    {
    }

    (void)SPI1->DR; // clear unused received SPI data

    GPIOA->BSRR = (1 << 4);
}

uint16_t DAC_volt_conv(uint16_t voltage_mv)
{
    if (voltage_mv >= 3300)
    {
        return 4095;
    }

    return (uint16_t)(((uint32_t)voltage_mv * 4095U) / 3300U);
}

int main(void)
{

    HAL_Init();

    /* Configure the system clock */
    SystemClock_Config();


    /* Initialize all configured peripherals */
    MX_GPIO_Init();

    DAC_init();

    DAC_write(DAC_volt_conv(2000)); // high voltage

    volatile uint32_t i;

    /* Infinite loop */
    while (1)
    {
    	DAC_write(DAC_volt_conv(2000));;   // 2 V high

		for (i = 0; i < 100000; i++)
		{
		}

		DAC_write(DAC_volt_conv(1000));   // 1 V low

		for (i = 0; i < 300000; i++)
		{
		}


    }
}

/**
 * @brief  System Clock Configuration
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
     *  in the RCC_OscInitTypeDef structure.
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
    RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK
                               | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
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
 * @brief  USART2 Initialization Function
 * @param  None
 * @retval None
 */
static void MX_GPIO_Init(void)
{
    __HAL_RCC_GPIOC_CLK_ENABLE();
    __HAL_RCC_GPIOH_CLK_ENABLE();
    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_GPIOB_CLK_ENABLE();
}
/**
 * @brief  GPIO Initialization Function
 * @param  None
 * @retval None
 */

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

#ifdef USE_FULL_ASSERT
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
