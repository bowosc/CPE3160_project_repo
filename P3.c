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

// PINOUT

// == motor stuff ==
// PA0 -> RPWM1 (TIM2 signal) white
// PA6 -> LPWM1 (TIM3 signal)
// 5V -> R_EN1, L_EN1, VCC1, R_EN2, L_EN2, VCC2
// GND -> GND1, GND2
// PA1 -> RPWM2 (TIM2 signal)
// PA7 -> LPWM2 (TIM3 signal)

// == sensor stuff ==
// PC0 -> ECHO
// PC1 -> TRIG
// PC2 -> LED in


#include "main.h"

void TIM2_IRQHandler(void)
{
    if (TIM2->SR & TIM_SR_UIF) {
        TIM2->SR = ~TIM_SR_UIF;

        if (tim2_status == 0) {


        	GPIOA->BSRR |= (1 << 7); // turn on pulse
        	GPIOA->BSRR |= (1 << 1); // PA1 high


        	tim2_status ++;

        } else if (tim2_status == 1) {

        	GPIOA->BRR |= (1 << 7); // turn off pulse
        	GPIOA->BRR |= (1 << 1); // PA1 low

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
    if (TIM3->SR & TIM_SR_UIF) {
        TIM3->SR = ~TIM_SR_UIF;


		if (tim3_status == 0) {

			GPIOA->BSRR |= (1 << 0); // turn on pulse
			GPIOA->BSRR |= (1 << 1);

			tim3_status ++;

		} else if (tim3_status == 1) {

			GPIOA->BRR |= (1 << 0); // turn off pulse
			GPIOA->BRR |= (1 << 1);

			tim3_status ++;

		} else if (tim3_status == 3) {

			// reset counter
			tim3_status = 0;

		} else {

			tim3_status ++;
		}



    }
}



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
    TIM3->CCR1 = period * duty / 100;
    TIM3->CCR2 = TIM3->CCR1;



    TIM3->EGR = TIM_EGR_UG;
    TIM3->CR1 |= TIM_CR1_CEN;
}



void set_motor(uint32_t motor, int duty)
{
	// Positive = forward, negative = backward, zero = stop.
	// Both timers must already be running at the same PWM frequency.

    volatile uint32_t *forward;
    volatile uint32_t *reverse;

    if (motor == 1) {              // Left wheel
        forward = &TIM3->CCR1;     // PA6: left forward
        reverse = &TIM3->CCR2;     // PA7: left backward
    } else if (motor == 2) {       // Right wheel
        forward = &TIM2->CCR2;     // PA1: right forward
        reverse = &TIM2->CCR1;     // PA0: right backward
    } else {
        return;
    }

    if (duty > 100) duty = 100;
    if (duty < -100) duty = -100;

    uint32_t period = TIM2->ARR + 1U;

    if (duty >= 0) {
        *reverse = 0;
        *forward = period * (uint32_t) duty / 100U;
    } else {
        *forward = 0;
        *reverse = period * (uint32_t)(-duty) / 100U;
    }
}


void test_motors() {
	set_PWM_1(20000, 0); // start low
	set_PWM_2(20000, 0);

	set_motor(1, 75);      // Left forward  (PA6)
	set_motor(2, -75);     // Right backward (PA0)
	HAL_Delay(500);

	set_motor(1, 0);
	set_motor(2, 0);
	HAL_Delay(500);

	set_motor(1, -75);     // Left backward (PA7)
	set_motor(2, 75);      // Right forward (PA1)
	HAL_Delay(500);

	// turn off
	set_motor(1, 0);
	set_motor(2, 0);
	HAL_Delay(500);

	set_motor(1, 75); // turn on left wheel
	HAL_Delay(500);

	set_motor(2, 75); // add right wheel
	HAL_Delay(500);

	set_motor(1, 0);
	set_motor(2, 0);

}





// ==== sensor stuff =====

static void hcsr04_init(void)
{
    RCC->AHB2ENR |= RCC_AHB2ENR_GPIOCEN;

    GPIOC->BRR = (1 << 1); // Start TRIG low
    GPIOC->MODER &= ~((3 << 0) | (3 << 2));
    GPIOC->MODER |= (1 << 2); // PC0 input, PC1 output
    GPIOC->OTYPER &= ~(1 << 1); // PC1 push-pull
    GPIOC->PUPDR &= ~((3 << 0) | (3 << 2));

    // enable the Cortex-M4 cycle counter
    // so we can do microsecond timing
    CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
    DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;
}

// Returns distance in cm, or negative value if no valid echo arrives.
static float hcsr04_read_cm(void)
{
    const uint32_t cycles_per_us = SystemCoreClock / 1000000;
    const uint32_t timeout = 30000 * cycles_per_us;
    const uint32_t echo = 1 << 0;
    const uint32_t trig = 1 << 1;

    if (GPIOC->IDR & echo) return -1.0f; // ECHO should start low

    GPIOC->BSRR = trig;
    uint32_t start = DWT->CYCCNT;

    // waiitttt
    while ((DWT->CYCCNT - start) < 10 * cycles_per_us) {}

    GPIOC->BRR = trig;

    // wait for ECHO to go high
    start = DWT->CYCCNT;
    while ((GPIOC->IDR & echo) == 0) {
        if ((DWT->CYCCNT - start) >= timeout) return -2.0f;
    }

    // measure how long ECHO stays high
    uint32_t rising_edge = DWT->CYCCNT;
    while (GPIOC->IDR & echo) {
        if ((DWT->CYCCNT - rising_edge) >= timeout) return -3.0f;
    }

    uint32_t pulse_cycles = DWT->CYCCNT - rising_edge;
    return pulse_cycles / (cycles_per_us * 58.0f);
}





// main

int main(void) {

	volatile float distance_cm = -1.0f;  // Watch this in the debugger

	HAL_Init();
	SystemClock_Config();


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

	GPIOA->AFR[0] = (GPIOA->AFR[0] & ~15) | 1; // AF1

	GPIOA->MODER = (GPIOA->MODER & ~(3 << 12)) | (2 << 12); // CHANGE 11/5
	GPIOA->AFR[0] = (GPIOA->AFR[0] & ~(15 << 24)) | (2 << 24); // CHANGE 11/5


	// a1 and a7 pins
	GPIOA->MODER = (GPIOA->MODER & ~((3 << 2) | (3 << 14))) | (2 << 2) | (2 << 14);

	GPIOA->AFR[0] = (GPIOA->AFR[0] & ~((15 << 4) | (15 << 28))) | (1 << 4) | (2 << 28);

	GPIOA->OTYPER &= ~((1 << 1) | (1 << 7));
	GPIOA->PUPDR &= ~((3 << 2) | (3 << 14));


	TIM2->CR1 = TIM_CR1_ARPE;
	TIM2->PSC = 79; // 1 MHz counter aka 1000000 Hz. 79 bc STM has 80MHz clock
	TIM2->CCMR1 = (6 << TIM_CCMR1_OC1M_Pos) | TIM_CCMR1_OC1PE; // like CCR1
	TIM2->CCER = TIM_CCER_CC1E;

	TIM3->CR1 = TIM_CR1_ARPE;
	TIM3->PSC = 79; // 1 MHz counter aka 1000000 Hz. 79 bc STM has 80MHz clock
	TIM3->CCMR1 = (6 << TIM_CCMR1_OC1M_Pos) | TIM_CCMR1_OC1PE; // like CCR1
	TIM3->CCER = TIM_CCER_CC1E;

	TIM2->CCMR1 |= (6 << TIM_CCMR1_OC2M_Pos) | TIM_CCMR1_OC2PE;
	TIM3->CCMR1 |= (6 << TIM_CCMR1_OC2M_Pos) | TIM_CCMR1_OC2PE;

	TIM2->CCR2 = 0;
	TIM3->CCR2 = 0;

	TIM2->CCER |= TIM_CCER_CC2E;
	TIM3->CCER |= TIM_CCER_CC2E;


	// Sensor stuff
	uint32_t fields = (3 << 0) | (3 << 2) | (3 << 4);

	GPIOC->MODER &= ~fields;
	GPIOC->MODER |= ((1 << 2) | (1 << 4)); // PC2 and PC1 output
	GPIOC->OTYPER &= ~((1 << 1) | (1 << 2)); // PC2 and PC1 push-pull
	GPIOC->PUPDR &= ~fields; // No internal pulls
	//GPIOC->OSPEEDR &= ~fields; // Low speed


	GPIOC->BSRR = (1 << 1); // put PC1 high

	// to read pc0: uint32_t pc0 = GPIOC->IDR & (1 << 0);



	// ======= Fun stuff =======

	test_motors();
	GPIOC->BSRR = (1 << 2);  // put PC2 high
//
//	set_motor(1, -75);     // Left backward (PA7)
//	set_motor(2, 75);
//	HAL_Delay(500);
//	set_motor(1, 0);
//	set_motor(2, 0);


	// get the thing ready
	hcsr04_init();

	int turn_speed = 75;
	int turn_time_ms = 450; // how long to turn
	int forward_speed = 50;


	// === default algorithm ===
	// 0) check distance
	// 1) if distance < 20cm, turn left
	// 2) else (if distance > 20cm), go forward
	// 3) repeat from 0

//	while (1) {
//		// read
//		distance_cm = hcsr04_read_cm();
//
//
//		if (distance_cm < 20) {
//
//			set_motor(1, turn_speed);
//			set_motor(2, -turn_speed);
//
//			HAL_Delay(turn_time_ms);
//
//			set_motor(1, 0);
//			set_motor(2, 0);
//
//		} else {
//
//			set_motor(1, forward_speed);
//			set_motor(2, forward_speed);
//
//		}
//
//		HAL_Delay(250); // should be more than 65 ms, bc of the echo response window from the sensor
//	}


	// === advanced algorithm ===
	// 0) check distance
	// 1) if distance < 20 cm,

	int time_for_one_full_rotation = 0;
	int clock_angles = 36; // also used as len(surroundings)
	uint32_t *surroundings[clock_angles];


	void update_surroundings(uint32_t *surroundings) {

		for (int i = 0; i < clock_angles; i++) {
			surroundings[i] = hcsr04_read_cm();
		}

	}


	void find_direction(uint32_t *surroundings) {

		// 1: get avg
		uint32_t sum = 0;
		for (int i = 0; i < clock_angles; i++) {
			sum += surroundings[i];
		}
		uint32_t avg = sum / clock_angles;

		// 2: find widest stretches of distance that are above the avg
		// e.g. 000111155511224222933333000 would find the 555 group
		int widest_stretch_width = 0;
		int widest_stretch_start = 0;
		int current_stretch_width = 0;
		int current_stretch_start = 0;

		for (int i = 0; i < clock_angles; i++) {
			if (surroundings[i] > avg) {
				current_stretch_width += 1;

				if (current_stretch_width > widest_stretch_width) {
					widest_stretch_width = current_stretch_width;
					widest_stretch_start = current_stretch_start;
				}

			} else {
				current_stretch_width = 0;
				current_stretch_start = i + 1;
			}
		};

		int middle_of_target_pos = widest_stretch_start + (int)(widest_stretch_width / 2);

		int time_to_turn_for_target = (time_for_one_full_rotation / clock_angles) * middle_of_target_pos;
		HAL_Delay(time_to_turn_for_target);


	}

	set_motor(1, turn_speed);
	set_motor(2, -turn_speed);

	while (1) {



		}
	// HAL_Delay(70); // should be more than 65 ms, bc of the echo response window from the sensor



}




// for testing sensor
//		if (distance_cm < 20) {
//			set_motor(1, turn_speed);
//			set_motor(2, 0);
//		} else {
//			set_motor(2, turn_speed);
//			set_motor(1, 0);
//		}



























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
