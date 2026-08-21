// uart.h
#ifndef __UART_H
#define __UART_H
#include "main.h"

void UART_StartReceiveIT(void);
void UART_SendString(char *str);
void UART_Printf_Disp(void); // 打印当前显示的数字
void UART_Printf_Key(uint8_t key_id); // 打印按键事件


#endif