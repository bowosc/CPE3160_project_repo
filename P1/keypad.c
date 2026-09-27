/*
 * keypad.c
 *
 *  Created on: Sep 25, 2026
 *      Author: bowman & justin
 */


#include "keypad.h"

char keypad(void)
{
	/*
	"Listen" to the keypad and see what button is currently being pressed.
	*/

	C1_Port->BRR = C1_PIN; // reset low for column 1
	C2_Port->BSRR = C2_PIN; // set high for column 2
	C3_Port->BSRR = C3_PIN; // set high for column 3

	if((R1_Port->IDR & R1_PIN) == 0)
			return '1';
	if((R2_Port->IDR & R2_PIN) == 0)
			return '4';
	if((R3_Port->IDR & R3_PIN) == 0)
			return '7';
	if((R4_Port->IDR & R4_PIN) == 0)
			return '*';

	C1_Port->BSRR = C1_PIN; // set high for column 1
	C2_Port->BRR = C2_PIN; // reset low for column 2
	C3_Port->BSRR = C3_PIN; // set high for column 3

	if((R1_Port->IDR & R1_PIN) == 0)
			return '2';
	if((R2_Port->IDR & R2_PIN) == 0)
			return '5';
	if((R3_Port->IDR & R3_PIN) == 0)
			return '8';
	if((R4_Port->IDR & R4_PIN) == 0)
			return '0';

	C1_Port->BSRR = C1_PIN; // set high for column 1
	C2_Port->BSRR = C2_PIN; // set high for column 2
	C3_Port->BRR = C3_PIN; // reset low for column 3

	if((R1_Port->IDR & R1_PIN) == 0)
			return '3';
	if((R2_Port->IDR & R2_PIN) == 0)
			return '6';
	if((R3_Port->IDR & R3_PIN) == 0)
			return '9';
	if((R4_Port->IDR & R4_PIN) == 0)
			return '#';

	return '\0'; // no key detected in C1, C2, or C3
}
