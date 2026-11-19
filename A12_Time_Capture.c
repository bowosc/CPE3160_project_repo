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

/* USER CODE BEGIN Includes */
#include <stdint.h>
#include <stdio.h>
/* USER CODE END Includes */

/* USER CODE BEGIN PV */
volatile uint32_t duty_tenths = 0;
volatile uint8_t new_duty = 0;

static uint8_t first_rising = 1;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);

/* USER CODE BEGIN PFP */
void delay_init(void);
void delay_us(uint16_t us);
void delay_ms(uint32_t ms);
void setup_input_capture(void);

void LCD_init(void);
void LCD_command(uint8_t command);
void LCD_write_char(uint8_t letter);
void LCD_write_string(const char *text);
void set_bits(uint8_t bits);
void LCD_show_duty(uint32_t duty);
/* USER CODE END PFP */

/* USER CODE BEGIN 0 */
// LCD data: PC0-PC7
// LCD controls: PA0 = RS, PA1 = RW, PA4 = E
// Pulse input: PB3 / D3, 50 Hz, 0 to 3.3 V
// TIM2 measures the pulse. TIM6 supplies delays.
/* USER CODE END 0 */

int main(void)
{

    SystemClock_Config();
    MX_GPIO_Init();

    delay_init();
    LCD_init();

    LCD_command(0x80);
    LCD_write_string("Waiting for PWM");

    setup_input_capture();
    __enable_irq();

    while (1)
    {
        if (new_duty) {
            new_duty = 0;
            LCD_show_duty(duty_tenths);
        }

        delay_ms(100);
    }
}

void SystemClock_Config(void)
{
    RCC->CR |= (0x1 << 8); // enable

    while (!(RCC->CR & (0x1 << 10))) {}

    // select HSI as the system clock.
    RCC->CFGR &= ~(0x3 << 0);
    RCC->CFGR |= (0x1 << 0);

    while ((RCC->CFGR & (0x3 << 2)) != (0x1 << 2)) {}

    // no division on the AHB or APB clocks
    RCC->CFGR &= ~(0xF << 4);
    RCC->CFGR &= ~(0x7 << 8);
    RCC->CFGR &= ~(0x7 << 11);

    SystemCoreClock = 16000000;
    SysTick->CTRL = 0;
}

static void MX_GPIO_Init(void)
{
    RCC->AHB2ENR |= (0x1 << 0); // gpio a 
    RCC->AHB2ENR |= (0x1 << 1); // gpio b
    RCC->AHB2ENR |= (0x1 << 2); // gpio c

    (void)RCC->AHB2ENR;

    // PA0 is RS 
    GPIOA->BRR = (0x1 << 0);
    GPIOA->MODER &= ~(0x3 << 0);
    GPIOA->MODER |= (0x1 << 0);
    GPIOA->OTYPER &= ~(0x1 << 0);
    GPIOA->PUPDR &= ~(0x3 << 0);

    // PA1 is RW 
    GPIOA->BRR = (0x1 << 1);
    GPIOA->MODER &= ~(0x3 << 2);
    GPIOA->MODER |= (0x1 << 2);
    GPIOA->OTYPER &= ~(0x1 << 1);
    GPIOA->PUPDR &= ~(0x3 << 2);

    // PA4 is EN
    GPIOA->BRR = (0x1 << 4);
    GPIOA->MODER &= ~(0x3 << 8);
    GPIOA->MODER |= (0x1 << 8);
    GPIOA->OTYPER &= ~(0x1 << 4);
    GPIOA->PUPDR &= ~(0x3 << 8);

    // clear lcd data bits
    GPIOC->BRR = (0xFF << 0);

    // PC0 out
    GPIOC->MODER &= ~(0x3 << 0);
    GPIOC->MODER |= (0x1 << 0);

    // PC1 out
    GPIOC->MODER &= ~(0x3 << 2);
    GPIOC->MODER |= (0x1 << 2);

    // PC2 out
    GPIOC->MODER &= ~(0x3 << 4);
    GPIOC->MODER |= (0x1 << 4);

    // PC3 out
    GPIOC->MODER &= ~(0x3 << 6);
    GPIOC->MODER |= (0x1 << 6);

    // guess what... PC4 out
    GPIOC->MODER &= ~(0x3 << 8);
    GPIOC->MODER |= (0x1 << 8);

    // PC5 out
    GPIOC->MODER &= ~(0x3 << 10);
    GPIOC->MODER |= (0x1 << 10);

    // PC6 out
    GPIOC->MODER &= ~(0x3 << 12);
    GPIOC->MODER |= (0x1 << 12);

    // PC7 out
    GPIOC->MODER &= ~(0x3 << 14);
    GPIOC->MODER |= (0x1 << 14);

    // set data pins to push-pull
    GPIOC->OTYPER &= ~(0x1 << 0);
    GPIOC->OTYPER &= ~(0x1 << 1);
    GPIOC->OTYPER &= ~(0x1 << 2);
    GPIOC->OTYPER &= ~(0x1 << 3);
    GPIOC->OTYPER &= ~(0x1 << 4);
    GPIOC->OTYPER &= ~(0x1 << 5);
    GPIOC->OTYPER &= ~(0x1 << 6);
    GPIOC->OTYPER &= ~(0x1 << 7);

    // turn off pull-ups and pull-downs
    GPIOC->PUPDR &= ~(0x3 << 0);
    GPIOC->PUPDR &= ~(0x3 << 2);
    GPIOC->PUPDR &= ~(0x3 << 4);
    GPIOC->PUPDR &= ~(0x3 << 6);
    GPIOC->PUPDR &= ~(0x3 << 8);
    GPIOC->PUPDR &= ~(0x3 << 10);
    GPIOC->PUPDR &= ~(0x3 << 12);
    GPIOC->PUPDR &= ~(0x3 << 14);
}


void delay_init(void)
{
    // enable TIM6.
    RCC->APB1ENR1 |= (0x1 << 4);

    (void)RCC->APB1ENR1;

    TIM6->CR1 = 0;
    TIM6->DIER = 0;

    // 16 MHz / 16 = 1 MHz
    TIM6->PSC = 15;
    TIM6->ARR = 0xFFFF;

    // load prescaler and clear flags
    TIM6->EGR = (0x1 << 0);
    TIM6->SR = 0;

    // start TIM6! 
    TIM6->CR1 |= (0x1 << 0);
}

void delay_us(uint16_t us)
{
    uint16_t start = TIM6->CNT;

    // the cast handles the counter rolling over
    while ((uint16_t)(TIM6->CNT - start) < us) {}
}

void delay_ms(uint32_t ms)
{
    while (ms > 0) {
        delay_us(1000);
        ms--;
    }
}

void setup_input_capture(void)
{

    RCC->APB1ENR1 |= (0x1 << 0);

    (void)RCC->APB1ENR1;
    //RCC->APB1ENR1;

    // set pb3 t alternate function mode.
    GPIOB->MODER &= ~(0x3 << 6);
    GPIOB->MODER |= (0x2 << 6);

    GPIOB->PUPDR &= ~(0x3 << 6);

    // use AF1 to cnct PB3 to TIM2 channel 2
    GPIOB->AFR[0] &= ~(0xF << 12);
    GPIOB->AFR[0] |= (0x1 << 12);

    TIM2->CR1 = 0; // 0
    TIM2->DIER = 0;
    TIM2->CCER = 0;
    TIM2->SMCR = 0;
    TIM2->CCMR1 = 0;

    // 1 tick = 1 ms
    TIM2->PSC = 15;
    TIM2->ARR = 0xFFFFFFFF;
    TIM2->CNT = 0;

    // channel 2 gets pb3
    TIM2->CCMR1 |= (0x1 << 8);

    // channel 1 also gets pb3
    TIM2->CCMR1 |= (0x1 << 1);

    // falling edge
    TIM2->CCER |= (0x1 << 1);

    // turn on channels
    TIM2->CCER |= (0x1 << 0);
    TIM2->CCER |= (0x1 << 4);

    // select TI2 as the trigger
    TIM2->SMCR |= (0x1 << 6);
    TIM2->SMCR |= (0x1 << 5);

    // rst the counter on tick.
    TIM2->SMCR |= (0x1 << 2);

    TIM2->EGR = (0x1 << 0);
    TIM2->SR = 0;

    first_rising = 1;

    // enabj the channel 2 capture interrupt
    TIM2->DIER |= (0x1 << 2);

    NVIC_ClearPendingIRQ(TIM2_IRQn);
    NVIC_EnableIRQ(TIM2_IRQn);

    // start tim2
    TIM2->CR1 |= (0x1 << 0);
}

void TIM2_IRQHandler(void)
{
    uint32_t flags = TIM2->SR;

    if (flags & (0x1 << 2)) {
        // if you read these registers it clears their capture flags!!
        uint32_t period = TIM2->CCR2;
        uint32_t high_time = TIM2->CCR1;
        uint32_t missed = TIM2->SR;

        // clear "overcapture" flags 
        TIM2->SR = ~(0x1 << 9);
        TIM2->SR = ~(0x1 << 10);

        // ignore first tick
        if (first_rising) {
            first_rising = 0;
            return;
        }

        if ((flags & (0x1 << 1)) && !(missed & (0x1 << 9)) && // big if statement but i kinda like it
        !(missed & (0x1 << 10)) && period > 0 && high_time <= period) {

            // 100 => 10%, bc ms
            duty_tenths = ((uint64_t)high_time * 1000 + period / 2) / period;

            new_duty = 1;
        }
    }
}

void LCD_show_duty(uint32_t duty)
{
    char message[17];

    duty = 1000 - duty;

    // format string
    snprintf(message, sizeof(message), "Duty: %3d.%d%%    ", (int)(duty / 10), (int)(duty % 10));

    // print ts
    LCD_command(0x80);
    LCD_write_string(message);
}



/////// FROM PROJ 1 ////////////////////


void LCD_init(void)
{
	/*
	Start up the LCD screen.
	*/

    GPIOA->BRR = GPIO_PIN_0; // RS = 0
    GPIOA->BRR = GPIO_PIN_1; // RW = 0
    GPIOA->BRR = GPIO_PIN_4; // E = 0

    HAL_Delay(40);

    LCD_command(0x30);
    HAL_Delay(5);

    LCD_command(0x30);
    HAL_Delay(1);

    LCD_command(0x30);
    HAL_Delay(1);

    // set to 8 bit, 2 lines
    LCD_command(0x38);

    // turn off display
    LCD_command(0x08);

    // clear screen
    LCD_command(0x01);
    HAL_Delay(2);

    // cursor goes right to left
    LCD_command(0x06);

    // display and cursor on
    LCD_command(0x0F);
    // no cursor version
    // LCD_command(0x0C);
}

void LCD_command(uint8_t command)
{
	/*
	Sends a command to the LCD screen by setting the bits, then flicking enable on and off.
	*/

    GPIOA->BRR = GPIO_PIN_0; // RS = 0
    GPIOA->BRR = GPIO_PIN_1; // RW = 0
    GPIOA->BRR = GPIO_PIN_4; // E = 0
    //GPIOA->BRR = GPIO_PIN_2; // E = 0

    set_bits(command);

    GPIOA->BSRR = GPIO_PIN_4; // E = 1
    HAL_Delay(1);
    GPIOA->BRR = GPIO_PIN_4;  // E = 0

    HAL_Delay(1);
}

void LCD_write_char(uint8_t letter)
{
	/*
	Write a single character to the LCD display.
	*/

    GPIOA->BSRR = GPIO_PIN_0; // RS = 1
    GPIOA->BRR  = GPIO_PIN_1; // RW = 0
    GPIOA->BRR  = GPIO_PIN_4; // E = 0

    set_bits(letter);

    // enable then stop enabling. "writes" command so screen recieves it
    GPIOA->BSRR = GPIO_PIN_4; // E = 1
    HAL_Delay(1);
    GPIOA->BRR = GPIO_PIN_4;  // E = 0

    HAL_Delay(1);
}

void set_bits(uint8_t bits)
{
	/*
	Directly set bits on the wires going to the LCD.
	*/

	GPIOC->BRR = GPIO_PIN_0;
	GPIOC->BRR = GPIO_PIN_1;
	GPIOC->BRR = GPIO_PIN_2;
	GPIOC->BRR = GPIO_PIN_3;
	GPIOC->BRR = GPIO_PIN_4;
	GPIOC->BRR = GPIO_PIN_5;
	GPIOC->BRR = GPIO_PIN_6;
	GPIOC->BRR = GPIO_PIN_7;

	if ((bits & 0b00000001) == 0b00000001)
	{
		GPIOC->BSRR = GPIO_PIN_0;
	}

	if ((bits & 0b00000010) == 0b00000010)
	{
		GPIOC->BSRR = GPIO_PIN_1;
	}

	if ((bits & 0b00000100) == 0b00000100)
	{
		GPIOC->BSRR = GPIO_PIN_2;
	}

	if ((bits & 0b00001000) == 0b00001000)
	{
		GPIOC->BSRR = GPIO_PIN_3;
	}

	if ((bits & 0b00010000) == 0b00010000)
	{
		GPIOC->BSRR = GPIO_PIN_4;
	}

	if ((bits & 0b00100000) == 0b00100000)
	{
		GPIOC->BSRR = GPIO_PIN_5;
	}

	if ((bits & 0b01000000) == 0b01000000)
	{
		GPIOC->BSRR = GPIO_PIN_6;
	}

	if ((bits & 0b10000000) == 0b10000000)
	{
		GPIOC->BSRR = GPIO_PIN_7;
	}
}


/* USER CODE END 4 */

void Error_Handler(void)
{
    /* USER CODE BEGIN Error_Handler_Debug */
    __disable_irq();

    while (1) {}
    /* USER CODE END Error_Handler_Debug */
}

#ifdef USE_FULL_ASSERT

void assert_failed(uint8_t *file, uint32_t line)
{
    /* USER CODE BEGIN 6 */
    (void)file;
    (void)line;
    /* USER CODE END 6 */
}

#endif

