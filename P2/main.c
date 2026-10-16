#include "main.h"
#include "lcd.h"
#include "keypad.h"

#include <stdio.h>
#include <string.h>

void SystemClock_Config(void);

// KEYPAD PINOUT
// PB0-6 => P0-6

// LED PINOUT (just the one LED)
// PB8 => Resistor => LED => GND

// DAC PINOUT
// PA4 => CS
// PA5 => SCK
// PA7 => SDO (wired to the DAC's SDI)

void wave_step(int frequency, int duty_cycle, char* waveform);

int main(void)
{
	HAL_Init();

	SystemClock_Config();


	// === ASSIGNING PINS AND WHATEVER ===

	RCC->AHB2ENR |= RCC_AHB2ENR_GPIOCEN;
	RCC->AHB2ENR |= RCC_AHB2ENR_GPIOBEN;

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


	// === FUN CODE ===

	// Keypad init
	// start with all columns high
	GPIOB->BSRR = C1_PIN | C2_PIN | C3_PIN;

	// DAC init
	MX_GPIO_Init();
	DAC_init();
	DAC_write(DAC_volt_conv(2000)); // high voltage

	// flicker LED to show we're turning on
	GPIOB->BSRR = GPIO_PIN_8;
	HAL_Delay(500);
	GPIOB->BRR = GPIO_PIN_8;

	volatile uint32_t i;

	// "Upon power-up, the function generator will display
	//  a 100 Hz square wave with 50% duty cycle."

	// "The keypad buttons 1-5 will set the waveform frequency
	// in 100 Hz increments (1 for 100 Hz, 2 for 200 Hz, etc)."

	//	a. The 6 key will change the output to a sine waveform
	//	b. The 7 key will change the output to a triangle waveform
	//	c. The 8 key will change the output to a sawtooth waveform
	//	d. The 9 key will change the output to a square waveform

	//	a. The ✱ key will decrease the duty cycle by 10% down to a minimum of 10%.
	//	b. The # key will increase the duty cycle by 10% up to a maximum of 90%
	//	c. The 0 key will reset the duty cycle to 50%
	//	d. The keys ✱, 0, and # will not affect the sine, sawtooth, or triangle waveforms.

	int MAX_STEPS_PER_SECOND = 10000; // TODO: find this number. idk this number
	int step_counter = 0; // counter

	int wave_frequency = 100; // in Hz
	int duty_cycle = 50; // out of 100
	char* waveform_type = "square"; // out of "square", "sine", "triangle", "sawtooth"

	while (1) {
		char key = keypad();

		if (key == '1') wave_frequency = 100;
		else if (key == '2') wave_frequency = 200;
		else if (key == '3') wave_frequency = 300;
		else if (key == '4') wave_frequency = 400;
		else if (key == '5') wave_frequency = 500;

		else if (key == '6') waveform_type = "sine";
		else if (key == '7') waveform_type = "triangle";
		else if (key == '8') waveform_type = "sawtooth";
		else if (key == '9') waveform_type = "square";

		else if (key == '*') duty_cycle -= 10;
		else if (key == '#') duty_cycle += 10;
		else if (key == '0') duty_cycle = 50;

		if (duty_cycle < 10) duty_cycle = 10;
		if (duty_cycle > 90) duty_cycle = 90;


		// TODO double check this math lol
		max_steps_per_wave = MAX_STEPS_PER_SECOND / frequency;


		// end of this wave, time for the next
		if (step_counter >= max_steps_per_wave) {
			step_counter = 0;
		}

		// frequency is handled above, not in this function
		wave_step(duty_cycle, waveform_type, step_counter, total_steps = MAX_STEPS);
		step_counter++;


//		// If the key is pressed, wait for a bit.
//		if (key != '\0') HAL_Delay(20);
	}
}



void wave_step(int duty_cycle, char* waveform, int step, int max_steps_per_wave) {
	/*

	 Duty_cycle should only affect the square waveform.
	 Waveform should be one of the following:
	 	 "square", "sine", "triangle", "sawtooth"

	 */
	Vmax = 3000; // mV
	Vmin = 0;

	def go_high() {
		DAC_write(DAC_volt_conv(Vmax));
	}
	def go_low() {
		DAC_write(DAC_volt_conv(Vmin));
	}
	def set_voltage_as_percentage(int percentage) {

		// gotta do multiplication first so the division works, remember these are all ints
		int mv_voltage = (3000 * percentage) / 100;

		DAC_write(DAC_volt_conv(mv_voltage));
	}

	if (strcmp("square", waveform)) {
		// --__--__--__--__

		// ex: duty cycle is 70% (duty_cycle == 70)
		//     max_steps_per_wave == 10000
		// so (max_steps_per_wave * duty cycle) / 100 == max_steps_per_wave * (duty cycle / 100)
		//    == 10000 * (70/100) == 7000
		//    == -------___-------___-------___-------___-------___

		// gotta do multiplication first so the division works, remember these are all ints
		step_at_which_to_set_the_signal_low = (max_steps_per_wave * duty_cycle) / 100;

		if (step == 0) go_high();
		if (step == step_at_which_to_set_the_signal_low) go_low();

	} else if (strcmp("sine", waveform)) {
		//  ~~~~~~~~
		// should probably be a pre-computed look-up table, see directions

	} else if (strcmp("triangle", waveform)) {
		//  /\/\/\/\/\


	} else if (strcmp("sawtooth", waveform)) {
		//  /|/|/|/|/|/|

		percent_of_wave_complete = (step * 100) / max_steps_per_wave;
		set_voltage_as_percentage(percent_of_wave_complete);

	} else {

		println("Invalid waveform type!\n");
	}


	return;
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
