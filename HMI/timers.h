/*
 * timers.h
 *
 *  Created on: ٠٥‏/١١‏/٢٠٢٤
 *      Author: LENOVO
 */

#ifndef TIMERS_H_
#define TIMERS_H_
#include"std_types.h"

typedef enum
{
	TIMER0_ID,TIMER1_ID,TIMER2_ID
}Timer_ID_Type;
typedef enum
{
	NO_PRESCALAR=1,PRESCALAR_8=2,TIMER1_PRESCALAR_64=3,TIMER1_PRESCALAR_256=4,TIMER1_PRESCALAR_1024=5,TIMER2_PRESCALAR_32=3,TIMER2_PRESCALAR_64=4,TIMER2_PRESCALAR_128=5,TIMER2_PRESCALAR_256=5,TIMER2_PRESCALAR_1024=7
}Timer_ClockType;
typedef enum
{
	TIMER_COMPARE,TIMER_NORMAL
}Timer_ModeType;
typedef struct
{
uint16 timer_InitialValue;
uint16 timer_compare_MatchValue; /*it will be used in compare mode only*/
Timer_ID_Type timer_ID;
Timer_ClockType timer_clock;
Timer_ModeType timer_mode;
}Timer_ConfigType;


/*******************************************************************************
 *                      Functions Prototypes(Private)                          *
 *******************************************************************************/
void Timer_init(const Timer_ConfigType * Config_Ptr);
void Timer_deInit(Timer_ID_Type timer_type);
void Timer_setCallBack(void(*a_ptr)(void), Timer_ID_Type a_timer_ID );



#endif /* TIMERS_H_ */
