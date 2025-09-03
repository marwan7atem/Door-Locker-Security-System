/*
 * main.c
 *
 *  Created on: ٢٤‏/١٠‏/٢٠٢٤
 *      Author: LENOVO
 */
#include<util/delay.h>
#include"dc_motor.h"
#include"external_eeprom.h"
#include"pwm.h"
#include"timers.h"
#include"twi.h"
#include"uart.h"
#include"gpio.h"
#include"pir.h"
#include"buzzer.h"
#include<avr/io.h>
#include"std_types.h"

#define SUCCESS 1
#define FAILED 0
#define NO_PEPOLE_IN 0
#define NO_COMPAREVALUE 0
#define RIGHT_PASS 1
#define WRONG_PASS 0
#define INITIALVALUE_TIMER2 0


uint16 calc_timer2=0;
uint16 delay_timer2=0;
uint8  recivemode=0;
uint8  passw1[5];
uint8  passw2[5];
uint8  count_wrongpass=0;
uint8  lock=0;

void menu(void);
void pass_check(void);

void delay(void)
{
	delay_timer2++;
	if(delay_timer2==1830)
	{
		Timer_deInit(TIMER2_ID);
		delay_timer2=0;
	}
}
void calculate_timer2(void)
{
	calc_timer2++;
	if(calc_timer2==458)
	{
		DcMotor_Rotate(OFF,100);
		Timer_deInit(TIMER2_ID);
		calc_timer2=0;
	}
}

void dcmotor(void)
{


	DcMotor_Rotate(CW,100);
	Timer_ConfigType setting={INITIALVALUE_TIMER2,NO_COMPAREVALUE,TIMER2_ID,TIMER2_PRESCALAR_1024,TIMER_NORMAL};
	Timer_setCallBack(calculate_timer2,TIMER2_ID );
	Timer_init(&setting);
	_delay_ms(250);
	while(calc_timer2);
	while(PIR_getState());
	if((~(GPIO_readPin(PIR_PORTID,PIR_PINID))))
		 {
			 DcMotor_Rotate(ACW,100);
			 Timer_ConfigType setting={INITIALVALUE_TIMER2,NO_COMPAREVALUE,TIMER2_ID,TIMER2_PRESCALAR_1024,TIMER_NORMAL};
			 Timer_setCallBack(calculate_timer2,TIMER2_ID);
			 Timer_init(&setting);
			 UART_sendByte(NO_PEPOLE_IN);

		 }
}

void pass_check(void)
{
	uint8 i=0;
	Timer_ConfigType setting={INITIALVALUE_TIMER2,NO_COMPAREVALUE,TIMER2_ID,TIMER2_PRESCALAR_1024,TIMER_NORMAL};
	 Timer_setCallBack(delay,TIMER2_ID);
	 while(i<5)
	 	{
	 		passw1[i]=UART_recieveByte();
	 		i++;
	 	}
	 	i=0;
	 	while(i<5)
	 	{
	 		EEPROM_readByte((0x0300+i),&lock);
	 		if(passw1[i]!=lock)
	 		{
	 			count_wrongpass++;
	 			UART_sendByte(WRONG_PASS);
	 			if(count_wrongpass==3)
	 			{
	 				 Timer_init(&setting);
	 				 _delay_ms(250);
	 				Buzzer_on();
	 				while(delay_timer2);
	 				Buzzer_off();
	 				count_wrongpass=0;
	 			}

	 			return ;
	 		}
	 		i++;
	 	}
	 	count_wrongpass=0;
	 	UART_sendByte(RIGHT_PASS);
}
void menu(void)
{
	uint8 i=0;
		while(i<5)
		{
			passw1[i]=UART_recieveByte();
			i++;
		}
		i=0;
		while(i<5)
		{
			passw2[i]=UART_recieveByte();
			i++;
		}
		i=0;
		while(i<5)
		{
			if(passw1[i]!=passw2[i])
			{
				UART_sendByte(FAILED);
				return;
			}
			i++;
		}
		i=0;
			while(i<5)
			{
			EEPROM_writeByte((0x0300+i),passw2[i]);
			_delay_ms(10);
			i++;
			}
			UART_sendByte(SUCCESS);
}





int main(void)
{
	Buzzer_init();
	UART_ConfigType recieve_password={UART_8BIT_DATA,Parity_OFF,StopBit_1,9600};

	 SREG|=(1<<7);
	UART_init(&recieve_password);
	DcMotor_Init();
	PIR_init();
	while(1)
	{
		recivemode=UART_recieveByte();

		 if(recivemode==2)
		{
			menu();
		}
		 else if(recivemode==1)
				{
					pass_check();
				}
		else if(recivemode==3)
		{
			dcmotor();
		}
	}

}

