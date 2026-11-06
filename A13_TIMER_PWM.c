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

void TIM2_IRQHandler(void)
{
    if (TIM2->SR & TIM_SR_UIF) {
        TIM2->SR = ~TIM_SR_UIF;

        if (tim2_status == 0) {


        	// turn on pulse

        	tim2_status ++;

        } else if (tim2_status == 1) {

        	// turn off pulse

        	tim2_status ++;

        } else if (tim2_status == 3) {

        	// reset counter
        	tim2_status = 0;

        } else {

        	tim2_status ++;
        }

    }
}

void TIM3_IRQHandler(void)
{
    if (TIM3->SR & TIM_SR_UIF) { // CHANGE 11/5
        TIM3->SR = ~TIM_SR_UIF; // CHANGE 11/5




    }
}



void set_PWM_1(uint32_t frequency, uint32_t duty)
{

    uint32_t period = 1000000U / frequency;

    // set stuff
    TIM2->CR1 &= ~TIM_CR1_CEN;
    TIM2->ARR = period - 1;
    TIM2->CCR1 = period * duty / 100;



    TIM2->EGR = TIM_EGR_UG;
    TIM2->CR1 |= TIM_CR1_CEN;
}

void set_PWM_2(uint32_t frequency, uint32_t duty)
{

    uint32_t period = 1000000U / frequency;

    // set stuff
    TIM3->CR1 &= ~TIM_CR1_CEN;
    TIM3->ARR = period - 1;
    TIM3->CCR1 = period * duty / 100;



    TIM3->EGR = TIM_EGR_UG;
    TIM3->CR1 |= TIM_CR1_CEN;
}


int main(void) { // CHANGE 11/5

	HAL_Init(); // CHANGE 11/5
	SystemClock_Config(); // CHANGE 11/5


	// PINOUT
	// PA0 -> TIM2 signal // CHANGE 11/5
	// PA6 -> TIM3 signal // CHANGE 11/5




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


	GPIOC->OSPEEDR |= (3U << GPIO_OSPEEDR_OSPEED0_Pos);

	GPIOC->BRR = GPIO_PIN_0;   // Start with PC0 low.



	GPIOA->MODER = (GPIOA->MODER & ~3U) | 2U; // PA0 alternate function

	GPIOA->AFR[0] = (GPIOA->AFR[0] & ~15U) | 1U; // AF1

	GPIOA->MODER = (GPIOA->MODER & ~(3U << 12)) | (2U << 12); // CHANGE 11/5
	GPIOA->AFR[0] = (GPIOA->AFR[0] & ~(15U << 24)) | (2U << 24); // CHANGE 11/5

	TIM2->CR1 = TIM_CR1_ARPE;
	TIM2->PSC = 79; // 1 MHz counter aka 1000000 Hz. 79 bc STM has 80MHz clock
	TIM2->CCMR1 = (6U << TIM_CCMR1_OC1M_Pos) | TIM_CCMR1_OC1PE; // like CCR1
	TIM2->CCER = TIM_CCER_CC1E;

	TIM3->CR1 = TIM_CR1_ARPE;
	TIM3->PSC = 79; // 1 MHz counter aka 1000000 Hz. 79 bc STM has 80MHz clock
	TIM3->CCMR1 = (6U << TIM_CCMR1_OC1M_Pos) | TIM_CCMR1_OC1PE; // like CCR1
	TIM3->CCER = TIM_CCER_CC1E;

//	set_PWM_1(1000, 50); // default
//	set_PWM_2(1000, 50); // default




	// ======= Fun stuff =======

	set_PWM_1(500, 25); // 500 Hz, 25% duty

	set_PWM_2(500, 25);


	while(1) {};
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
