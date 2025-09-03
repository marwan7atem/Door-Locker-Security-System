/*
 * timers.c
 *
 *  Created on: ٠٥‏/١١‏/٢٠٢٤
 *      Author: LENOVO
 */
#include<avr/io.h>
#include<avr/interrupt.h>
#include"timers.h"


static void (*g_callBackPtr_timer0)(void) = NULL_PTR;
static void (*g_callBackPtr_timer1)(void) = NULL_PTR;
static  void (*g_callBackPtr_timer2)(void) = NULL_PTR;
ISR(TIMER0_OVF_vect)
{
	if(g_callBackPtr_timer0!=NULL_PTR)
	{
		(*g_callBackPtr_timer0)();
	}
}
ISR(TIMER1_OVF_vect)
{
	if(g_callBackPtr_timer1!=NULL_PTR)
	{
		(*g_callBackPtr_timer1)();
	}
}
ISR(TIMER2_OVF_vect)
{
	if(g_callBackPtr_timer2!=NULL_PTR)
	{
		(*g_callBackPtr_timer2)();
	}
}
ISR( TIMER0_COMP_vect)
{
	if(g_callBackPtr_timer0!=NULL_PTR)
		{
			(*g_callBackPtr_timer0)();
		}
}

ISR(TIMER1_COMPA_vect)
{
	if(g_callBackPtr_timer1!=NULL_PTR)
		{
			(*g_callBackPtr_timer1)();
		}
}
ISR( TIMER2_COMP_vect)
{
	if(g_callBackPtr_timer2!=NULL_PTR)
		{
			(*g_callBackPtr_timer2)();
		}
}

void Timer_init(const Timer_ConfigType * Config_Ptr)
{

	if((Config_Ptr->timer_ID==TIMER0_ID)&&(Config_Ptr->timer_mode==TIMER_NORMAL))
		{
		     TCNT0=(uint8)Config_Ptr->timer_InitialValue;
	     	 TIMSK|=(1<<TOIE0);
		     TCCR0=(1<<FOC0)|(Config_Ptr->timer_clock);
		}
		else if((Config_Ptr->timer_ID==TIMER0_ID)&&(Config_Ptr->timer_mode==TIMER_COMPARE))
		{
		     TCNT0=(uint8)Config_Ptr->timer_InitialValue;
		     TCCR0=(1<<FOC0)|(uint8)(Config_Ptr->timer_clock)|(1<<WGM01);
		     OCR0=(uint8)Config_Ptr->timer_compare_MatchValue;
		     TIMSK|=(1<<OCIE0);
		}
	if((Config_Ptr->timer_ID==TIMER1_ID)&&(Config_Ptr->timer_mode==TIMER_NORMAL))
			{
				TCCR1B|=(Config_Ptr->timer_clock);
				TCCR1A |= (1<<FOC1A)|(1<<FOC1B) ;
				TCNT1=Config_Ptr->timer_InitialValue;
				TIMSK|=(1<<TOIE1);
			}
			else if((Config_Ptr->timer_ID==TIMER1_ID)&&(Config_Ptr->timer_mode==TIMER_COMPARE))
			{
				TCNT1 = Config_Ptr->timer_InitialValue;
				OCR1A = Config_Ptr->timer_compare_MatchValue;
				TIMSK |= (1<<OCIE1A);
				TCCR1A = (1<<FOC1A);
				TCCR1B |= (1<<WGM12) | Config_Ptr->timer_clock;
			}
		if((Config_Ptr->timer_ID==TIMER2_ID)&&(Config_Ptr->timer_mode==TIMER_NORMAL))
		{
			TCCR2=(1<<FOC2)|(uint8)(Config_Ptr->timer_clock);
			TCNT2=(uint8)Config_Ptr->timer_InitialValue;
			TIMSK|=(1<<TOIE2);
		}
		else if((Config_Ptr->timer_ID==TIMER2_ID)&&(Config_Ptr->timer_mode==TIMER_COMPARE))
			{
			     TCNT2=(uint8)Config_Ptr->timer_InitialValue;
					TCCR2|=(1<<FOC2);
					TCCR2 = (TCCR2 & 0xf8) | ((Config_Ptr->timer_clock));
			     OCR2=(uint8)Config_Ptr->timer_compare_MatchValue;
			     TIMSK|=(1<<OCIE2);
			}

}
void Timer_deInit(Timer_ID_Type timer_type)
{
	if(timer_type==TIMER0_ID)
	{
		TCCR0=0;
		g_callBackPtr_timer0= NULL_PTR;
	}
	else if(timer_type==TIMER1_ID)
		{
			TCCR1B=0;
		}
	else
	{
		TCCR2=2;
		g_callBackPtr_timer1= NULL_PTR;
	}
}
void Timer_setCallBack(void(*a_ptr)(void), Timer_ID_Type a_timer_ID )
{
	if(a_timer_ID==TIMER0_ID)
	{
		g_callBackPtr_timer0=a_ptr;
	}
	else if(a_timer_ID==TIMER1_ID)
		{
			g_callBackPtr_timer1=a_ptr;
		}
	else
	{
		g_callBackPtr_timer2=a_ptr;
	}
}


