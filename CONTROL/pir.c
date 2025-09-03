/*
 * pir.c
 *
 *  Created on: ٠٦‏/١١‏/٢٠٢٤
 *      Author: LENOVO
 */
#include"pir.h"
#include"gpio.h"
void PIR_init(void)
{
	GPIO_setupPinDirection(PIR_PORTID,PIR_PINID,PIN_INPUT);
}
uint8 PIR_getState(void)
{
	return GPIO_readPin(PIR_PORTID,PIR_PINID);
}

