#include "main.h"
#include "dac.h"
#include "keypad.h"

#include <stdio.h>
#include <string.h>
#include <math.h>


void SystemClock_Config(void);
static void MX_GPIO_Init(void);

volatile int tim2_status;
volatile int tim3_status;


#include "main.h"



void set_PWM_1(uint32_t frequency, uint32_t duty)
{

    uint32_t period = 1000000U / frequency;

    // set stuff
    TIM2->CR1 &= ~TIM_CR1_CEN;
    TIM2->ARR = period - 1;
    TIM2->CCR1 = period * duty / 100;
    TIM2->CCR2 = TIM2->CCR1;


    TIM2->EGR = TIM_EGR_UG;
    TIM2->CR1 |= TIM_CR1_CEN;
}

void set_PWM_2(uint32_t frequency, uint32_t duty)
{

    uint32_t period = 1000000U / frequency;

    // set stuff
    TIM3->CR1 &= ~TIM_CR1_CEN;
    TIM3->ARR = period - 1;
    TIM3->CCR1 = period - (period * duty / 100);
    TIM3->CCR2 = TIM3->CCR1;



    TIM3->EGR = TIM_EGR_UG;
    TIM3->CR1 |= TIM_CR1_CEN;
}


int main(void) { // CHANGE 11/5

	HAL_Init(); // CHANGE 11/5
	SystemClock_Config(); // CHANGE 11/5


	// PINOUT
	// PA0 -> RPWM1 (TIM2 signal)
	// PA6 -> LPWM1 (TIM3 signal)
	// 5V -> R_EN1, L_EN1, VCC1, R_EN2, L_EN2, VCC2
	// GND -> GND1, GND2

	// PA1 -> RPWM2 (TIM2 signal)
	// PA7 -> LPWM2 (TIM3 signal)




	// ====== Register setting ======

	// set clocks !!!
	RCC->AHB2ENR |= RCC_AHB2ENR_GPIOAEN;
	RCC->APB1ENR1 |= RCC_APB1ENR1_TIM2EN | RCC_APB1ENR1_TIM3EN; // CHANGE 11/5

	// for pwm output.
	RCC->AHB2ENR |= RCC_AHB2ENR_GPIOCEN;

	GPIOC->MODER &= ~GPIO_MODER_MODE0;
	GPIOC->MODER &= ~GPIO_MODER_MODE1;

	GPIOC->MODER |= GPIO_MODER_MODE0_0;
	GPIOC->MODER |= GPIO_MODER_MODE1_0; // CHANGE 11/5

	GPIOC->OTYPER &= ~GPIO_OTYPER_OT0;
	GPIOC->OTYPER &= ~GPIO_OTYPER_OT1;

	GPIOC->PUPDR &= ~GPIO_PUPDR_PUPD0;
	GPIOC->PUPDR &= ~GPIO_PUPDR_PUPD1;

	GPIOC->OSPEEDR |= (3 << GPIO_OSPEEDR_OSPEED0_Pos);

	GPIOC->BRR = GPIO_PIN_0;   // Start with PC0 low.




	GPIOA->MODER = (GPIOA->MODER & ~3) | 2; // PA0 alternate function

	GPIOA->AFR[0] = (GPIOA->AFR[0] & ~15) | 1; // AF1 (A.F. = Alternate Function)

	GPIOA->MODER = (GPIOA->MODER & ~(3 << 12)) | (2 << 12); // CHANGE 11/5
	GPIOA->AFR[0] = (GPIOA->AFR[0] & ~(15 << 24)) | (2 << 24); // CHANGE 11/5


	// a1 and a7 pins
	GPIOA->MODER = (GPIOA->MODER & ~((3 << 2) | (3 << 14)))
	            | (2 << 2) | (2 << 14);

	GPIOA->AFR[0] = (GPIOA->AFR[0] & ~((15 << 4) | (15 << 28)))
	             | (1 << 4) | (2 << 28);

	GPIOA->OTYPER &= ~((1 << 1) | (1 << 7));
	GPIOA->PUPDR &= ~((3 << 2) | (3 << 14));


	TIM2->CR1 = TIM_CR1_ARPE; // stop tim2
	TIM2->PSC = 79; // 1 MHz counter aka 1,000,000 Hz. 79 bc STM has 80MHz clock
	TIM2->CCMR1 = (6 << TIM_CCMR1_OC1M_Pos) | TIM_CCMR1_OC1PE; // like CCR1
	TIM2->CCER = TIM_CCER_CC1E;

	TIM3->CR1 = TIM_CR1_ARPE; // stop tim3
	TIM3->PSC = 79; // 1 MHz counter aka 1,000,000 Hz. 79 bc STM has 80MHz clock
	TIM3->CCMR1 = (7 << TIM_CCMR1_OC1M_Pos) | TIM_CCMR1_OC1PE; // like CCR1
	TIM3->CCER = TIM_CCER_CC1E;

	TIM2->CCMR1 |= (6 << TIM_CCMR1_OC2M_Pos) | TIM_CCMR1_OC2PE;
	TIM3->CCMR1 |= (7 << TIM_CCMR1_OC2M_Pos) | TIM_CCMR1_OC2PE;

	TIM2->CCR2 = 0;
	TIM3->CCR2 = 0;

	TIM2->CCER |= TIM_CCER_CC2E;
	TIM3->CCER |= TIM_CCER_CC2E;


	// ======= Fun stuff =======

	TIM2->CR1 = TIM_CR1_ARPE; // stop tim2
	TIM3->CR1 = TIM_CR1_ARPE | TIM_CR1_OPM; // stop tim3  (automatically, on pulse)

	TIM2->CCER = 0; // tim2 output channels off
	TIM3->CCER = 0; // and tim3

	TIM2->SMCR = 0; // clear sync settings
	TIM3->SMCR = 0;
	TIM2->CR2 = 0; // clear trigger output settings

	TIM2->PSC = 79; // 1 tick/microsecond
	TIM3->PSC = 79;

	uint32_t period = 20000; // repeat every 50 us AKA 20 kHz k50 = 1/20000
	uint32_t pulse = 5000; // both pulses last 12 us
	uint32_t delay = 10000; // tim3 waits 25 us before going high

	TIM2->ARR = period - 1; // count up to period then restart
	TIM2->CCR1 = pulse; // keep channel 1 high while count < 12
	TIM2->CCR2 = pulse; // same w channel 2

	TIM3->ARR = delay + pulse - 1; // Count 0–36, then reset and stop
	TIM3->CCR1 = delay; // channel 1 high after 25 for 12 ticks
	TIM3->CCR2 = delay; // same w channel 2

	TIM3->EGR = TIM_EGR_UG; // apply tim3 settings and reset its counter
	TIM2->EGR = TIM_EGR_UG; // same w tim2

	TIM2->CR2 = (2U << TIM_CR2_MMS_Pos); // snd an internal trigger whenever tim2 wraps

	TIM3->SMCR = (1U << TIM_SMCR_TS_Pos) | (6U << TIM_SMCR_SMS_Pos);
	// recieve tim2's trigger through ITR1 and start tim3 when that trigger arrives

	TIM2->CNT = period - 1; // start at period-1, so next count wraps and will trigger tim3
	TIM3->CNT = 0; // start tim3 at zero, waiting for its trigger

	TIM2->CCER = TIM_CCER_CC1E | TIM_CCER_CC2E; // enable tim2 channels 1 and 2
	TIM3->CCER = TIM_CCER_CC1E | TIM_CCER_CC2E; // enable tim3 channels 1 and 2

	TIM2->CR1 |= TIM_CR1_CEN; // Start tim2 (will trigger tim3)

	while (1) {}; // cpu waits
}




























static void MX_GPIO_Init(void)
{
    __HAL_RCC_GPIOC_CLK_ENABLE();
    __HAL_RCC_GPIOH_CLK_ENABLE();
    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_GPIOB_CLK_ENABLE();
}

// ALL THAT FOLLOWS IS STMSLOP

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
