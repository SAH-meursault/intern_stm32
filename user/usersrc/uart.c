#include "uart.h"
#include "key.h"
#include "function.h"
#include "main.h"
#include "stm32c0xx_hal_uart.h"
#include <stdint.h>

extern UART_HandleTypeDef huart1;
extern uint8_t disp_buf[4];

static uint8_t buf[4] = {0};

void UART_StartReceiveIT(void)
{
    HAL_UART_Receive_IT(&huart1, buf, 4);
}

void UART_SendString(char *str)
{
    uint8_t len = 0;
    while(str[len]) len++;
    HAL_UART_Transmit(&huart1, (uint8_t*)str, len, 100);
}

void UART_Printf_Disp(void)
{
    char buf[16] = "DISP: 0000\r\n";
    buf[6] = disp_buf[0] + '0';
    buf[7] = disp_buf[1] + '0';
    buf[8] = disp_buf[2] + '0';
    buf[9] = disp_buf[3] + '0';
    UART_SendString(buf);
}

void UART_Printf_Key(uint8_t key_id)
{
    UART_Printf_Disp();
}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    if(huart->Instance == USART1)
    {
        if( buf[0] >= '0' && buf[0] <= '9' &&
            buf[1] >= '0' && buf[1] <= '9' &&
            buf[2] >= '0' && buf[2] <= '9' &&
            buf[3] >= '0' && buf[3] <= '9')
        {
            disp_buf[0] = buf[0] - '0';
            disp_buf[1] = buf[1] - '0';
            disp_buf[2] = buf[2] - '0';
            disp_buf[3] = buf[3] - '0';
        }

        HAL_UART_Receive_IT(&huart1, buf, 4);  // 重新启动，等下一轮4字节
    }
}