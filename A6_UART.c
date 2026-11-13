#include "main.h"

void SystemClock_Config(void);

void flicker_led(void);
void init_led(void);

void UART_init(void)
{
    // set up GPIOA and USART2 clocks
    RCC->AHB2ENR |= RCC_AHB2ENR_GPIOAEN;
    RCC->APB1ENR1 |= RCC_APB1ENR1_USART2EN;
    RCC->CCIPR &= ~RCC_CCIPR_USART2SEL; // USART2 clock == PCLK1 == 4 MHz

    // set tx and rx pins to alt function mode 10 to connect them
    GPIOA->MODER &= ~((3 << 4) | (3 << 6)); // PA2 == TX, PA3 == RX
    GPIOA->MODER |= ((2 << 4) | (2 << 6));

    // set to alt function mode 7
    GPIOA->AFR[0] &= ~((15 << 8) | (15 << 12)); // clear
    GPIOA->AFR[0] |= ((7 << 8) | (7 << 12));
    GPIOA->OTYPER &= ~((1 << 2) | (1 << 3)); // set push/pull
    GPIOA->PUPDR &= ~((3 << 4) | (3 << 6)); // no pull resistors

    // set up USART2 while disabled
    USART2->CR1 = 0; // default is 8 data bits, no parity bits, 16x oversampling
    USART2->CR2 = 0; // default is 1 stop bit
    USART2->CR3 = 0; // default is no flow control
    USART2->BRR = 35; // set baud divider for 4 MHz clk and 115200 baud

    // set up transmitter, receiver, USART
    USART2->CR1 = USART_CR1_TE | USART_CR1_RE;
    USART2->CR1 |= USART_CR1_UE;
    while (!(USART2->ISR & USART_ISR_TEACK)) {} // wait until ISR_TEACK is ready
}

void UART_print(const char *text)
{
    while (*text != '\0') // stop at the terminating character
    {
        while (!(USART2->ISR & USART_ISR_TXE)) {} // wait for space in the signal
        USART2->TDR = (unsigned char)(*text); // format char nicely, send char
        text++; // tick up
    }
}

void USART_ESC_Code(const char *code)
{
    while (!(USART2->ISR & USART_ISR_TXE)) {} // wait for space in the signal
    USART2->TDR = 0x1B; // send ESC char
    UART_print(code);  // send the rest of the ESC code
}

void USART2_IRQHandler(void)
{

	// for keyboard input from other side of USART connection


    if (USART2->ISR & USART_ISR_RXNE) // we got a character!
    {
        // read the character
        unsigned char received = (unsigned char)USART2->RDR;


        // if color, set color
        switch (received)
		{
			case 'R':
				USART_ESC_Code("[31m"); // red code
				break;

			case 'B':
				USART_ESC_Code("[34m"); // blue
				break;

			case 'G':
				USART_ESC_Code("[32m"); // green
				break;

			case 'W':
				USART_ESC_Code("[37m"); // white
				break;

			default:
				while (!(USART2->ISR & USART_ISR_TXE)) {} // wait for space in the signal
				USART2->TDR = received; // write the character back
				break;
		}

    }

}

int main(void)
{

	// screen /dev/cu.usbmodem1103 115200
	//OPEN UART RECIEVER IN CONSOLE

	// 115200 baud
	// 8 data bits
	// no parity
	// 1 stop bit
	// no flow control

	HAL_Init();
	// do not call SystemClock_Config(), we need the default 4MHz clk

	// turn on stuff
	RCC->AHB2ENR |= RCC_AHB2ENR_GPIOCEN; // gpioc
	RCC->APB2ENR |= RCC_APB2ENR_SYSCFGEN; // whatever this is
	RCC->AHB2ENR |= RCC_AHB2ENR_GPIOAEN; // gpioa is initted in other functions but this is just in case

	// set up onboard LED
	init_led();
	flicker_led();


	UART_init();
	UART_print("it works\r\n"); //next try with \r\n
	HAL_Delay(5000);

	USART_ESC_Code("[2J");  // TEST clear screen
	USART_ESC_Code("[1;1H"); // move to top left

	// actual instructions

	USART_ESC_Code("[3B"); // down 3 lines
	USART_ESC_Code("[5C"); // right 5 cols

	UART_print("All good students read the");

	HAL_Delay(1000);

	USART_ESC_Code("[1B"); // down 1 line
	USART_ESC_Code("[21D"); // left 21 cols

	USART_ESC_Code("[5m"); // enable blink

	UART_print("Reference Manual");

	HAL_Delay(1000);


	USART_ESC_Code("[1;1H"); // move to top left
	USART_ESC_Code("[0m"); // reset char attributes

	UART_print("Input: ");



	// start listening for input
	USART2->CR1 |= USART_CR1_RXNEIE; // turn on interrupt
	NVIC_EnableIRQ(USART2_IRQn); // enable USART2 interrupts in the cpu (mcu?)



	while(1) {

	//		UART_print("it works\r\n");
	//		HAL_Delay(1000);

	} // wait forever
}







void init_led() {
	// onboard LED

	RCC->AHB2ENR |= RCC_AHB2ENR_GPIOAEN;  // if not already
	GPIOA->MODER &= ~(3 << 10);
	GPIOA->MODER |=  (1 << 10);

}
void flicker_led() {

	GPIOA->BRR = (1 << 5);
	HAL_Delay(200);
	GPIOA->BSRR = (1 << 5);
	HAL_Delay(200);
	GPIOA->BRR = (1 << 5);
	HAL_Delay(200);
	GPIOA->BSRR = (1 << 5);
	HAL_Delay(200);
	GPIOA->BRR = (1 << 5);
	HAL_Delay(200);
	GPIOA->BSRR = (1 << 5);
	HAL_Delay(200);
	GPIOA->BRR = (1 << 5);
	HAL_Delay(200);
	GPIOA->BSRR = (1 << 5);
	HAL_Delay(200);
	GPIOA->BRR = (1 << 5);
	HAL_Delay(200);
	GPIOA->BSRR = (1 << 5);
	HAL_Delay(200);
	GPIOA->BRR = (1 << 5);
	HAL_Delay(200);
	GPIOA->BSRR = (1 << 5);
	HAL_Delay(200);
	GPIOA->BRR = (1 << 5);
	HAL_Delay(200);
	GPIOA->BSRR = (1 << 5);
	HAL_Delay(200);
	GPIOA->BRR = (1 << 5);
	HAL_Delay(200);
	GPIOA->BSRR = (1 << 5);
	HAL_Delay(200);
	GPIOA->BRR = (1 << 5);
}



