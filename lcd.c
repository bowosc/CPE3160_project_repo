void LCD_command(uint8_t command) {

	// Put E signal high
	GPIOA->BRR = (GPIO_PIN_0);

	// RS & RW always 0?
	GPIOA->BSRR = (GPIO_PIN_1);
	GPIOA->BSRR = (GPIO_PIN_2);

	// turn all command bits off by default
	GPIOC->BSRR = (GPIO_PIN_0);
	GPIOC->BSRR = (GPIO_PIN_1);
	GPIOC->BSRR = (GPIO_PIN_2);
	GPIOC->BSRR = (GPIO_PIN_3);
	GPIOC->BSRR = (GPIO_PIN_4);
	GPIOC->BSRR = (GPIO_PIN_5);
	GPIOC->BSRR = (GPIO_PIN_6);
	GPIOC->BSRR = (GPIO_PIN_7);

	if ((command & 0b00000001) == 0b00000001) {
		// if 0th bit is on
		GPIOC->BRR = (GPIO_PIN_0); // turn on PC0
	}

	if ((command & 0b00000010) == 0b00000010) {
		// if 1st bit is on
		GPIOC->BRR = (GPIO_PIN_1); // turn on PC1
	}

	if ((command & 0b00000100) == 0b00000100) {
		// if 2nd bit is on
		GPIOC->BRR = (GPIO_PIN_2); // turn on PC2
	}

	if ((command & 0b00001000) == 0b00001000) {
		// if 3rd bit is on
		GPIOC->BRR = (GPIO_PIN_3); // turn on PC3
	}

	if ((command & 0b00010000) == 0b00010000) {
		// if 4th bit is on
		GPIOC->BRR = (GPIO_PIN_4); // turn on PC4
	}

	if ((command & 0b00010000) == 0b00100000) {
		// if 5th bit is on
		GPIOC->BRR = (GPIO_PIN_5); // turn on PC5
	}

	if ((command & 0b01000000) == 0b01000000) {
		// if 6th bit is on
		GPIOC->BRR = (GPIO_PIN_6); // turn on PC6
	}

	if ((command & 0b10000000) == 0b10000000) {
		// if 7th bit is on
		GPIOC->BRR = (GPIO_PIN_7); // turn on PC7
	}


	// put E signal low again
	GPIOA->BRR = (GPIO_PIN_0);


}
