#include "main.h"

#define MODE 2  // 0 = Run, 1 = Sleep, 2 = Stop 2

void SystemClock_Config(void);

int main(void)
{


	// start up on normal mode
	// flicker led
	// wait
	// flicker led
	// switch to low power mode




	RCC->AHB2ENR |= RCC_AHB2ENR_GPIOAEN;
    HAL_Init();

    HAL_Delay(1000);

    GPIOA->MODER &= ~(3 << 10);
	GPIOA->MODER |=  (1 << 10); // PA5 output: onboard LED
	GPIOA->OTYPER &= ~(1 << 5);
	GPIOA->PUPDR &= ~(3 << 10);
	GPIOA->OSPEEDR &= ~(3 << 10);
	GPIOA->BSRR = (1 << 5);

	// flicker LED

	for (int i = 0; i < 7; i++) {
	    GPIOA->BSRR = (1 << 5);  // LED on
	    HAL_Delay(200);
	    GPIOA->BRR = (1 << 5);   // LED off
	    HAL_Delay(200);
	}

	HAL_Delay(7000);

	// flicker LED again
		for (int i = 0; i < 3; i++) {
		    GPIOA->BSRR = (1 << 5);  // LED on
		    HAL_Delay(200);
		    GPIOA->BRR = (1 << 5);   // LED off
		    HAL_Delay(200);
		}

    SystemClock_Config();
    HAL_SuspendTick();  // Prevent periodic wake-ups

	#if MODE == 1
			HAL_PWR_EnterSLEEPMode(PWR_MAINREGULATOR_ON, PWR_SLEEPENTRY_WFI);
	#elif MODE == 2
			HAL_PWREx_EnterSTOP2Mode(PWR_STOPENTRY_WFI);
	#endif

    while (1)
    {


    }
}