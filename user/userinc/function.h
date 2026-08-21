/* Core/Inc/function.h */

#ifndef __FUNCTION_H
#define __FUNCTION_H

#include "main.h"


void Display_Scan(void);
void Led_All_Off(void);
void Led_Show_Digit(uint8_t num);
void Digit_On(uint8_t index);

void Button_Scan(void);

extern uint8_t disp_buf[4];

uint8_t* Get_Disp_Buf(void);

#endif
