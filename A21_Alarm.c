#include "main.h"
#include "lcd.h"
#include "keypad.h"

#include <stdio.h>
#include <string.h>

void SystemClock_Config(void);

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


// makes time formatting easier
static uint32_t bcd(uint32_t value)
{
    return ((value / 10U) << 4) | (value % 10U);
}

void RTC_init(int hour, int minute, int second)
{
	// on
    RCC->APB1ENR1 |= RCC_APB1ENR1_PWREN;
    PWR->CR1 |= PWR_CR1_DBP;
    while (!(PWR->CR1 & PWR_CR1_DBP)) {} // wait for dbp

    RCC->CSR |= RCC_CSR_LSION;
    while (!(RCC->CSR & RCC_CSR_LSIRDY)) {} // wait for LSIRDY

    // "backup" control, idrk why its needed but docs said to add it
    RCC->BDCR |= RCC_BDCR_BDRST;
    RCC->BDCR &= ~RCC_BDCR_BDRST;
    RCC->BDCR |= RCC_BDCR_RTCSEL_1 | RCC_BDCR_RTCEN;

    RTC->WPR = 0xCA;
    RTC->WPR = 0x53;

    RTC->ISR |= RTC_ISR_INIT;
    while (!(RTC->ISR & RTC_ISR_INITF)) {} // wait for init

    // time/date setting stuff
    RTC->CR = 0;
    RTC->PRER = (127U << 16) | 249U;
    RTC->TR = (bcd(hour) << 16) | (bcd(minute) << 8) | bcd(second); // hour, minute, second
    RTC->DR = (bcd(26) << 16) | (5U << 13) | (bcd(10) << 8) | bcd(30);

    RTC->ISR &= ~RTC_ISR_INIT; // init!
    RTC->WPR = 0xFF;
}

// day: 1 = Monday, 7 = Sunday. hour: 0-23. minute: 0-59.
void set_alarm(int day, int hour, int minute)
{
    if (day < 1 || day > 7 || hour < 0 || hour > 23 || minute < 0 || minute > 59) return;

    RTC->WPR = 0xCA;
    RTC->WPR = 0x53;

    RTC->CR &= ~RTC_CR_ALRAE;
    while (!(RTC->ISR & RTC_ISR_ALRAWF)) {}

    RTC->ALRMAR = RTC_ALRMAR_WDSEL | ((uint32_t)day << 24) | (bcd((uint32_t)hour) << 16) | (bcd((uint32_t)minute) << 8);

    RTC->ALRMASSR = 0;
    RTC->ISR &= ~RTC_ISR_ALRAF;
    RTC->CR |= RTC_CR_ALRAE;

    RTC->WPR = 0xFF;
    GPIOA->BRR = GPIO_PIN_5;
}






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


	// alarm clock stuff
	RCC->AHB2ENR |= RCC_AHB2ENR_GPIOAEN;
	GPIOA->MODER &= ~GPIO_MODER_MODE5;
	GPIOA->MODER |= GPIO_MODER_MODE5_0;
	GPIOA->OTYPER &= ~GPIO_OTYPER_OT5;
	GPIOA->PUPDR &= ~GPIO_PUPDR_PUPD5;
	GPIOA->BRR = GPIO_PIN_5;



	RTC_init(7, 9, 53); // hour min sec
	set_alarm(5, 7, 10); // day, hour, min



	// flicker LED to show we're turning on
	GPIOB->BSRR = GPIO_PIN_8;
	HAL_Delay(500);
	GPIOB->BRR = GPIO_PIN_8;

	// lcd crap
	LCD_init();
	LCD_command(0x01); // clear screen
	LCD_command(0x80); // write to top line
	LCD_write_string("it worked");
	//	LCD_command(0xC0); // write to bottom line
	LCD_command(0x80);

	GPIOB->BRR = GPIO_PIN_8; // LED off by default


	char printable[11]; // bc we're rewriting it repeatedly

	// wait for clok
	while (!(RTC->ISR & RTC_ISR_RSF)) {}

	char current_time[9];

	while (1)
	{
	    uint32_t raw_time_value = RTC->TR;
	    (void)RTC->DR;

	    //
	    int hour   = ((raw_time_value >> 20) & 3) * 10 + ((raw_time_value >> 16) & 15);
	    int minute = ((raw_time_value >> 12) & 7) * 10 + ((raw_time_value >> 8) & 15);
	    int second = ((raw_time_value >> 4) & 7) * 10 + (raw_time_value & 15);

	    // had to use sprintf. i miss python
	    sprintf(current_time, "%02d:%02d:%02d", hour, minute, second);

	    LCD_command(0x01); // clr screen
	    LCD_command(0x80); // write to top
	    LCD_write_string(current_time); // time display

	    if (RTC->ISR & RTC_ISR_ALRAF) // alarm! watch the LED.
	    {
	        RTC->ISR &= ~RTC_ISR_ALRAF;
	        GPIOA->BSRR = GPIO_PIN_5;
	    }

	    HAL_Delay(1000);
	}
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
