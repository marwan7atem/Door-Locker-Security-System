/*
 * pir.h
 *
 *  Created on: ٠٦‏/١١‏/٢٠٢٤
 *      Author: LENOVO
 */

#ifndef PIR_H_
#define PIR_H_
#include"std_types.h"

#define PIR_PORTID  PORTC_ID
#define PIR_PINID   PIN2_ID



void PIR_init(void);
uint8 PIR_getState(void);




#endif /* PIR_H_ */
