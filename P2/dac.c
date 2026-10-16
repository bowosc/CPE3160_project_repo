/*
 * dac.c
 *
 *  Created on: Oct 16, 2026
 *      Author: bowman
 */

#include "keypad.h"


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



