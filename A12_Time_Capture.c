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
    /* USER CODE BEGIN 1 */
    /* USER CODE END 1 */

    SystemClock_Config();
    MX_GPIO_Init();

    /* USER CODE BEGIN 2 */
    delay_init();
    LCD_init();

    LCD_command(0x80);
    LCD_write_string("Waiting for PWM");

    setup_input_capture();
    __enable_irq();
    /* USER CODE END 2 */

    /* USER CODE BEGIN WHILE */
    while (1)
    {
        /* USER CODE END WHILE */

        /* USER CODE BEGIN 3 */
        if (new_duty) {
            new_duty = 0;
            LCD_show_duty(duty_tenths);
        }

        delay_ms(100);
    }
    /* USER CODE END 3 */
}

void SystemClock_Config(void)
{
    // Enable the internal 16 MHz clock.
    RCC->CR |= (0x1 << 8);

    while (!(RCC->CR & (0x1 << 10))) {}

    // Select HSI as the system clock.
    RCC->CFGR &= ~(0x3 << 0);
    RCC->CFGR |= (0x1 << 0);

    while ((RCC->CFGR & (0x3 << 2)) != (0x1 << 2)) {}

    // No division on the AHB or APB clocks.
    RCC->CFGR &= ~(0xF << 4);
    RCC->CFGR &= ~(0x7 << 8);
    RCC->CFGR &= ~(0x7 << 11);

    SystemCoreClock = 16000000;
    SysTick->CTRL = 0;
}

static void MX_GPIO_Init(void)
{
    // Enable GPIOA, GPIOB and GPIOC.
    RCC->AHB2ENR |= (0x1 << 0);
    RCC->AHB2ENR |= (0x1 << 1);
    RCC->AHB2ENR |= (0x1 << 2);

    (void)RCC->AHB2ENR;

    // PA0: RS output.
    GPIOA->BRR = (0x1 << 0);
    GPIOA->MODER &= ~(0x3 << 0);
    GPIOA->MODER |= (0x1 << 0);
    GPIOA->OTYPER &= ~(0x1 << 0);
    GPIOA->PUPDR &= ~(0x3 << 0);

    // PA1: RW output.
    GPIOA->BRR = (0x1 << 1);
    GPIOA->MODER &= ~(0x3 << 2);
    GPIOA->MODER |= (0x1 << 2);
    GPIOA->OTYPER &= ~(0x1 << 1);
    GPIOA->PUPDR &= ~(0x3 << 2);

    // PA4: Enable output.
    GPIOA->BRR = (0x1 << 4);
    GPIOA->MODER &= ~(0x3 << 8);
    GPIOA->MODER |= (0x1 << 8);
    GPIOA->OTYPER &= ~(0x1 << 4);
    GPIOA->PUPDR &= ~(0x3 << 8);

    // Clear all eight LCD data bits.
    GPIOC->BRR = (0xFF << 0);

    // PC0 output.
    GPIOC->MODER &= ~(0x3 << 0);
    GPIOC->MODER |= (0x1 << 0);

    // PC1 output.
    GPIOC->MODER &= ~(0x3 << 2);
    GPIOC->MODER |= (0x1 << 2);

    // PC2 output.
    GPIOC->MODER &= ~(0x3 << 4);
    GPIOC->MODER |= (0x1 << 4);

    // PC3 output.
    GPIOC->MODER &= ~(0x3 << 6);
    GPIOC->MODER |= (0x1 << 6);

    // PC4 output.
    GPIOC->MODER &= ~(0x3 << 8);
    GPIOC->MODER |= (0x1 << 8);

    // PC5 output.
    GPIOC->MODER &= ~(0x3 << 10);
    GPIOC->MODER |= (0x1 << 10);

    // PC6 output.
    GPIOC->MODER &= ~(0x3 << 12);
    GPIOC->MODER |= (0x1 << 12);

    // PC7 output.
    GPIOC->MODER &= ~(0x3 << 14);
    GPIOC->MODER |= (0x1 << 14);

    // Set the data pins to push-pull.
    GPIOC->OTYPER &= ~(0x1 << 0);
    GPIOC->OTYPER &= ~(0x1 << 1);
    GPIOC->OTYPER &= ~(0x1 << 2);
    GPIOC->OTYPER &= ~(0x1 << 3);
    GPIOC->OTYPER &= ~(0x1 << 4);
    GPIOC->OTYPER &= ~(0x1 << 5);
    GPIOC->OTYPER &= ~(0x1 << 6);
    GPIOC->OTYPER &= ~(0x1 << 7);

    // Disable pull-up and pull-down resistors.
    GPIOC->PUPDR &= ~(0x3 << 0);
    GPIOC->PUPDR &= ~(0x3 << 2);
    GPIOC->PUPDR &= ~(0x3 << 4);
    GPIOC->PUPDR &= ~(0x3 << 6);
    GPIOC->PUPDR &= ~(0x3 << 8);
    GPIOC->PUPDR &= ~(0x3 << 10);
    GPIOC->PUPDR &= ~(0x3 << 12);
    GPIOC->PUPDR &= ~(0x3 << 14);
}

/* USER CODE BEGIN 4 */

void delay_init(void)
{
    // Enable TIM6.
    RCC->APB1ENR1 |= (0x1 << 4);

    (void)RCC->APB1ENR1;

    TIM6->CR1 = 0;
    TIM6->DIER = 0;

    // 16 MHz / 16 = 1 MHz.
    TIM6->PSC = 15;
    TIM6->ARR = 0xFFFF;

    // Load the prescaler and clear flags.
    TIM6->EGR = (0x1 << 0);
    TIM6->SR = 0;

    // Start TIM6.
    TIM6->CR1 |= (0x1 << 0);
}

void delay_us(uint16_t us)
{
    uint16_t start = TIM6->CNT;

    // The cast handles the counter rolling over.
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

    // PB3: alternate function mode.
    GPIOB->MODER &= ~(0x3 << 6);
    GPIOB->MODER |= (0x2 << 6);

    GPIOB->PUPDR &= ~(0x3 << 6);

    // AF1 connects PB3 to TIM2 channel 2.
    GPIOB->AFR[0] &= ~(0xF << 12);
    GPIOB->AFR[0] |= (0x1 << 12);

    TIM2->CR1 = 0;
    TIM2->DIER = 0;
    TIM2->CCER = 0;
    TIM2->SMCR = 0;
    TIM2->CCMR1 = 0;

    // Each timer count equals one microsecond.
    TIM2->PSC = 15;
    TIM2->ARR = 0xFFFFFFFF;
    TIM2->CNT = 0;

    // Channel 2 directly captures PB3.
    TIM2->CCMR1 |= (0x1 << 8);

    // Channel 1 indirectly captures the same input.
    TIM2->CCMR1 |= (0x1 << 1);

    // Channel 1 captures falling edges.
    TIM2->CCER |= (0x1 << 1);

    // Enable both capture channels.
    TIM2->CCER |= (0x1 << 0);
    TIM2->CCER |= (0x1 << 4);

    // Select TI2 as the trigger.
    TIM2->SMCR |= (0x1 << 6);
    TIM2->SMCR |= (0x1 << 5);

    // Reset the counter at each rising edge.
    TIM2->SMCR |= (0x1 << 2);

    TIM2->EGR = (0x1 << 0);
    TIM2->SR = 0;

    first_rising = 1;

    // Enable the channel 2 capture interrupt.
    TIM2->DIER |= (0x1 << 2);

    NVIC_ClearPendingIRQ(TIM2_IRQn);
    NVIC_EnableIRQ(TIM2_IRQn);

    // Start TIM2.
    TIM2->CR1 |= (0x1 << 0);
}

void TIM2_IRQHandler(void)
{
    uint32_t flags = TIM2->SR;

    if (flags & (0x1 << 2)) {
        // Reading these registers clears their capture flags.
        uint32_t period = TIM2->CCR2;
        uint32_t high_time = TIM2->CCR1;
        uint32_t missed = TIM2->SR;

        // Clear overcapture flags without clearing other pending flags.
        TIM2->SR = ~(0x1 << 9);
        TIM2->SR = ~(0x1 << 10);

        // The first rising edge only starts the measurement.
        if (first_rising) {
            first_rising = 0;
            return;
        }

        if ((flags & (0x1 << 1)) &&
            !(missed & (0x1 << 9)) &&
            !(missed & (0x1 << 10)) &&
            period > 0 && high_time <= period) {

            // Store tenths of a percent: 500 means 50.0%.
            duty_tenths =
                ((uint64_t)high_time * 1000 + period / 2) / period;

            new_duty = 1;
        }
    }
}

void LCD_show_duty(uint32_t duty)
{
    char message[17];

    duty = 1000 - duty;

    snprintf(message, sizeof(message), "Duty: %3d.%d%%    ",
             (int)(duty / 10), (int)(duty % 10));

    LCD_command(0x80);
    LCD_write_string(message);
}

void LCD_init(void)
{
    GPIOA->BRR = (0x1 << 0);
    GPIOA->BRR = (0x1 << 1);
    GPIOA->BRR = (0x1 << 4);

    delay_ms(40);

    LCD_command(0x30);
    delay_ms(5);

    LCD_command(0x30);
    delay_ms(1);

    LCD_command(0x30);

    LCD_command(0x38);  // 8-bit mode, two lines.
    LCD_command(0x08);  // Display off.
    LCD_command(0x01);  // Clear screen.
    LCD_command(0x06);  // Move cursor forward after each character.
    LCD_command(0x0C);  // Display on, cursor off.
}

void LCD_command(uint8_t command)
{
    GPIOA->BRR = (0x1 << 0);  
    GPIOA->BRR = (0x1 << 1);  
    GPIOA->BRR = (0x1 << 4);  

    set_bits(command);
    delay_us(1);

    GPIOA->BSRR = (0x1 << 4);
    delay_us(1);

    GPIOA->BRR = (0x1 << 4);
    delay_ms(2);
}

void LCD_write_char(uint8_t letter)
{
    GPIOA->BSRR = (0x1 << 0);  
    GPIOA->BRR = (0x1 << 1);
    GPIOA->BRR = (0x1 << 4);

    set_bits(letter);
    delay_us(1);

    GPIOA->BSRR = (0x1 << 4);
    delay_us(1);

    GPIOA->BRR = (0x1 << 4);
    delay_us(50);
}

void LCD_write_string(const char *text)
{
    int i = 0;

    while (text[i] != '\0') {
        LCD_write_char(text[i]);
        i++;
    }
}

void set_bits(uint8_t bits)
{
    // Update the eight data lines while Enable is low.
    GPIOC->BRR = (0xFF << 0);
    GPIOC->BSRR = (bits << 0);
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

