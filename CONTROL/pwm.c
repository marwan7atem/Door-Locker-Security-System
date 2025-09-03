/*
 * pwm.c
 *
 *  Created on: ٠٦‏/١١‏/٢٠٢٤
 *      Author: LENOVO
 */
#include<avr/io.h>
#include"pwm.h"
#include"gpio.h"
void PWM_Timer0_Start(uint8 duty_cycle)
{
	TCNT0=0;


	 TCCR0=(1<<WGM00)|(1<<WGM01)|(1<<COM01)|(1<<CS01)|(1<<CS00);
	OCR0=(255*duty_cycle)/100;
	GPIO_setupPinDirection(1,3,PIN_OUTPUT);
}


