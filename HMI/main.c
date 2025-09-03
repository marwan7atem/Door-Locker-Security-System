/*
 * main.c
 *
 *  Created on: ٢٤‏/١٠‏/٢٠٢٤
 *      Author: LENOVO
 */
#include<avr/io.h>
#include<util/delay.h>
#include"std_types.h"
#include"uart.h"
#include"timers.h"
#include"lcd.h"
#include"keypad.h"


#define SUCCESS 1
#define FAILED 0
#define NO_PEPOLE_IN 0
#define NO_COMPAREVALUE 0
#define RIGHT_PASS 1
#define WRONG_PASS 0
#define INITIALVALUE_TIMER2 0


uint16 calc_timer2;
uint16 delay_timer2=0;
uint8  passw1[5];
uint8  passw2[5];
uint8  count_wrongpass=0;
uint8  lock=0;
uint8 flag=0;
uint8 passw=2;

void passw_set(void);
uint8 passw_import(void);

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
		Timer_deInit(TIMER2_ID);
		calc_timer2=0;
	}
}
void passw_set(void)
{
	flag=0;
	LCD_clearScreen();
	LCD_displayString("Enter NEW Pass:");
	LCD_moveCursor(1,0);
	while(KEYPAD_getPressedKey()!='=')
	{
	    passw1[flag]=KEYPAD_getPressedKey();

	LCD_displayCharacter('*');
		flag++;
		_delay_ms(500);
	}

	LCD_clearScreen();
	LCD_displayString("PLZ re-enter THE");
	LCD_moveCursor(1,0);
	LCD_displayString("SAME PASS:");
	flag=0;

	while(KEYPAD_getPressedKey()!='=')
		{
		    passw2[flag]=KEYPAD_getPressedKey();

			LCD_displayCharacter('*');
			flag++;
			_delay_ms(500);
		}
	UART_sendByte(2);
	flag=0;
	while(flag<5)
		{
			UART_sendByte(passw1[flag]);
			flag++;
		}
		flag=0;
			while(flag<5)
		{
			UART_sendByte(passw2[flag]);
		    flag++;
		}
			if(UART_recieveByte()==SUCCESS)
			{
				LCD_clearScreen();
				LCD_moveCursor(0,0);
				LCD_displayString("  NEW PASSWORD");
				LCD_moveCursor(1,0);
				LCD_displayString("  HAS BEEN SET");
				_delay_ms(500);
			}
			else
			{
				LCD_clearScreen();
				LCD_moveCursor(0,0);
				LCD_displayString("  NOT MATCHED");
			    _delay_ms(750);
			    passw_set();
			}
}
uint8 passw_import(void)
{
	flag=0;
	LCD_clearScreen();
	LCD_displayString("PLZ Enter pass:");
	LCD_moveCursor(1,0);
	while(KEYPAD_getPressedKey()!='=')
		 	{
			    passw1[flag]=KEYPAD_getPressedKey();

				LCD_displayCharacter('*');
				flag++;
				_delay_ms(500);
			}
	UART_sendByte(1);
	flag=0;
	while(flag<5)
			{
				UART_sendByte(passw1[flag]);
			    flag++;
			}
	return UART_recieveByte();
}

int main(void)
{
	LCD_init();
	SREG|=(1<<7);
	UART_ConfigType send_password={UART_8BIT_DATA,Parity_OFF,StopBit_1,9600};
	UART_init(&send_password);
	LCD_displayString("Door lock system");
	_delay_ms(500);
	 passw_set();
	 Timer_ConfigType setting={INITIALVALUE_TIMER2,NO_COMPAREVALUE,TIMER2_ID,TIMER2_PRESCALAR_1024,TIMER_NORMAL};
	 Timer_setCallBack(delay,TIMER2_ID);
	 while(1)
	 {
		 LCD_clearScreen();
		 LCD_displayString("+: OPEN DOOR");
		 LCD_moveCursor(1,0);
		 LCD_displayString("-: CHANGE PASS");
		 if(KEYPAD_getPressedKey()=='-')
		 {
			 passw=passw_import();
			 if(passw==RIGHT_PASS)
			 {
				 count_wrongpass=0;
				 LCD_clearScreen();
				 LCD_displayString("  CORRECT PASS");
				 _delay_ms(500);
				 passw_set();
			 }
			 else if(passw==WRONG_PASS)
			 {
				 for(int i=0;i<2;i++)
				 	{
				 		LCD_clearScreen();
				 		LCD_displayString("   WRONG PASS");
				 		_delay_ms(500);
				        if(1==(passw_import()))
				 		{
				 			LCD_displayString("  CORRECT PASS");
				 			 passw_set();
				 			break;
				 		}

				 		if(i==1)
				 		{
				 			Timer_init(&setting);
				 			_delay_ms(250);
				 			LCD_clearScreen();
				 			LCD_displayString("     Error");
				 			while(delay_timer2);
				 			count_wrongpass=0;
				 		    break;
				        }
				 	}
			    }
		   }

		 else
		 {

			 passw=passw_import();
			 if(passw==RIGHT_PASS)
			 {
				 LCD_clearScreen();
				 LCD_displayString("  CORRECT PASS");
				 _delay_ms(500);
				 count_wrongpass=0;
				 UART_sendByte(3);
				 Timer_ConfigType setting={INITIALVALUE_TIMER2,NO_COMPAREVALUE,TIMER2_ID,TIMER2_PRESCALAR_1024,TIMER_NORMAL};
				Timer_setCallBack(calculate_timer2,TIMER2_ID);
				Timer_init(&setting);
				LCD_clearScreen();
				_delay_ms(250);


					 LCD_moveCursor(0,0);
					 LCD_displayString("DOOR IS opening");
					 Timer_setCallBack(calculate_timer2,TIMER2_ID);
					 Timer_init(&setting);
					 while (calc_timer2)
					 {

					 }

				LCD_moveCursor(0,0);
				LCD_displayString("wait for people");

				if(UART_recieveByte()==NO_PEPOLE_IN)
				{
					Timer_ConfigType setting={INITIALVALUE_TIMER2,NO_COMPAREVALUE,TIMER2_ID,TIMER2_PRESCALAR_1024,TIMER_NORMAL};
	                Timer_setCallBack(calculate_timer2,TIMER2_ID);
					Timer_init(&setting);
					_delay_ms(250);
					while (calc_timer2)
									{
										 LCD_moveCursor(0,0);
										 LCD_displayString("DOOR IS closing");
									}
				}
			 }
			 else if(passw==WRONG_PASS)
			 {
				 for(int i=0;i<2;i++)
				 				 	{
				 				 		LCD_clearScreen();
				 				 		LCD_displayString("   WRONG PASS");
				 				 		_delay_ms(500);
				 				        if(1==(passw_import()))
				 				 		{
				 				 			LCD_displayString("  CORRECT PASS");
				 				 			 passw_set();
				 				 			break;
				 				 		}

				 				 		if(i==1)
				 				 		{
				 				 			Timer_init(&setting);
				 				 			_delay_ms(250);
				 				 			LCD_clearScreen();
				 				 			LCD_displayString("     Error");
				 				 			while(delay_timer2);
				 				 			count_wrongpass=0;
				 				 		    break;
				 				 		}
			 }

		 }


	 }
	 }
}








