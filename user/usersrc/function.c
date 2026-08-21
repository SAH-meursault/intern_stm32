/* Core/user/usersrc/function.c */

#include "function.h"
#include "uart.h"
#include "key.h"
#include "main.h"
#include <stdint.h>

// 显示缓冲区：DIG顺序 1 2 3 0
uint8_t disp_buf[4] = {2, 0, 2, 6};
static uint8_t scan_index = 0;


void Display_Scan(void)
{
    /* ========== 1. 关所有位 ========== */
    HAL_GPIO_WritePin(DIG_CTRL0_GPIO_Port, DIG_CTRL0_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(DIG_CTRL1_GPIO_Port, DIG_CTRL1_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(DIG_CTRL2_GPIO_Port, DIG_CTRL2_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(DIG_CTRL3_GPIO_Port, DIG_CTRL3_Pin, GPIO_PIN_SET);

    /* ========== 2. 消隐（所有段 SET = 灭） ========== */
    // a b c d e f g dp  (05732164)
    HAL_GPIO_WritePin(Led_6_GPIO_Port, Led_6_Pin, GPIO_PIN_SET); // a
    HAL_GPIO_WritePin(Led_5_GPIO_Port, Led_5_Pin, GPIO_PIN_SET); // b (5)
    HAL_GPIO_WritePin(Led_7_GPIO_Port, Led_7_Pin, GPIO_PIN_SET); // c (7)
    HAL_GPIO_WritePin(Led_3_GPIO_Port, Led_3_Pin, GPIO_PIN_SET); // d (3)
    HAL_GPIO_WritePin(Led_2_GPIO_Port, Led_2_Pin, GPIO_PIN_SET); // e (2)
    HAL_GPIO_WritePin(Led_1_GPIO_Port, Led_1_Pin, GPIO_PIN_SET); // f (1)
    HAL_GPIO_WritePin(Led_0_GPIO_Port, Led_0_Pin, GPIO_PIN_SET); // g
    HAL_GPIO_WritePin(Led_4_GPIO_Port, Led_4_Pin, GPIO_PIN_SET); // dp(4)

    /* ========== 3. 取当前位要显示的数字 ========== */
    uint8_t num = disp_buf[scan_index];

    /* ========== 4. 按数字亮段（05732164） ========== */
    switch(num)
    {
        case 0: // 0: a b c d e f (057321)
            HAL_GPIO_WritePin(Led_6_GPIO_Port, Led_6_Pin, GPIO_PIN_RESET); // a
            HAL_GPIO_WritePin(Led_5_GPIO_Port, Led_5_Pin, GPIO_PIN_RESET); // b
            HAL_GPIO_WritePin(Led_7_GPIO_Port, Led_7_Pin, GPIO_PIN_RESET); // c
            HAL_GPIO_WritePin(Led_3_GPIO_Port, Led_3_Pin, GPIO_PIN_RESET); // d
            HAL_GPIO_WritePin(Led_2_GPIO_Port, Led_2_Pin, GPIO_PIN_RESET); // e
            HAL_GPIO_WritePin(Led_1_GPIO_Port, Led_1_Pin, GPIO_PIN_RESET); // f
            break;

        case 1: // 1: b c (57)
            HAL_GPIO_WritePin(Led_5_GPIO_Port, Led_5_Pin, GPIO_PIN_RESET); // b
            HAL_GPIO_WritePin(Led_7_GPIO_Port, Led_7_Pin, GPIO_PIN_RESET); // c
            break;

        case 2: // 2: a b d e g (05726)
            HAL_GPIO_WritePin(Led_6_GPIO_Port, Led_6_Pin, GPIO_PIN_RESET); // a
            HAL_GPIO_WritePin(Led_5_GPIO_Port, Led_5_Pin, GPIO_PIN_RESET); // b
            HAL_GPIO_WritePin(Led_3_GPIO_Port, Led_3_Pin, GPIO_PIN_RESET); // d
            HAL_GPIO_WritePin(Led_2_GPIO_Port, Led_2_Pin, GPIO_PIN_RESET); // e
            HAL_GPIO_WritePin(Led_0_GPIO_Port, Led_0_Pin, GPIO_PIN_RESET); // g
            break;

        case 3: // 3: a b c d g (05736)
            HAL_GPIO_WritePin(Led_6_GPIO_Port, Led_6_Pin, GPIO_PIN_RESET); // a
            HAL_GPIO_WritePin(Led_5_GPIO_Port, Led_5_Pin, GPIO_PIN_RESET); // b
            HAL_GPIO_WritePin(Led_7_GPIO_Port, Led_7_Pin, GPIO_PIN_RESET); // c
            HAL_GPIO_WritePin(Led_3_GPIO_Port, Led_3_Pin, GPIO_PIN_RESET); // d
            HAL_GPIO_WritePin(Led_0_GPIO_Port, Led_0_Pin, GPIO_PIN_RESET); // g
            break;

        case 4: // 4: b c f g (5716)
            HAL_GPIO_WritePin(Led_5_GPIO_Port, Led_5_Pin, GPIO_PIN_RESET); // b
            HAL_GPIO_WritePin(Led_7_GPIO_Port, Led_7_Pin, GPIO_PIN_RESET); // c
            HAL_GPIO_WritePin(Led_1_GPIO_Port, Led_1_Pin, GPIO_PIN_RESET); // f
            HAL_GPIO_WritePin(Led_0_GPIO_Port, Led_0_Pin, GPIO_PIN_RESET); // g
            break;

        case 5: // 5: a c d f g (07316)
            HAL_GPIO_WritePin(Led_6_GPIO_Port, Led_6_Pin, GPIO_PIN_RESET); // a
            HAL_GPIO_WritePin(Led_7_GPIO_Port, Led_7_Pin, GPIO_PIN_RESET); // c
            HAL_GPIO_WritePin(Led_3_GPIO_Port, Led_3_Pin, GPIO_PIN_RESET); // d
            HAL_GPIO_WritePin(Led_1_GPIO_Port, Led_1_Pin, GPIO_PIN_RESET); // f
            HAL_GPIO_WritePin(Led_0_GPIO_Port, Led_0_Pin, GPIO_PIN_RESET); // g
            break;

        case 6: // 6: a c d e f g (073216)
            HAL_GPIO_WritePin(Led_6_GPIO_Port, Led_6_Pin, GPIO_PIN_RESET); // a
            HAL_GPIO_WritePin(Led_7_GPIO_Port, Led_7_Pin, GPIO_PIN_RESET); // c
            HAL_GPIO_WritePin(Led_3_GPIO_Port, Led_3_Pin, GPIO_PIN_RESET); // d
            HAL_GPIO_WritePin(Led_2_GPIO_Port, Led_2_Pin, GPIO_PIN_RESET); // e
            HAL_GPIO_WritePin(Led_1_GPIO_Port, Led_1_Pin, GPIO_PIN_RESET); // f
            HAL_GPIO_WritePin(Led_0_GPIO_Port, Led_0_Pin, GPIO_PIN_RESET); // g
            break;

        case 7: // 7: a b c (057)
            HAL_GPIO_WritePin(Led_6_GPIO_Port, Led_6_Pin, GPIO_PIN_RESET); // a
            HAL_GPIO_WritePin(Led_5_GPIO_Port, Led_5_Pin, GPIO_PIN_RESET); // b
            HAL_GPIO_WritePin(Led_7_GPIO_Port, Led_7_Pin, GPIO_PIN_RESET); // c
            break;

        case 8: // 8: a b c d e f g (0573216)
            HAL_GPIO_WritePin(Led_6_GPIO_Port, Led_6_Pin, GPIO_PIN_RESET); // a
            HAL_GPIO_WritePin(Led_5_GPIO_Port, Led_5_Pin, GPIO_PIN_RESET); // b
            HAL_GPIO_WritePin(Led_7_GPIO_Port, Led_7_Pin, GPIO_PIN_RESET); // c
            HAL_GPIO_WritePin(Led_3_GPIO_Port, Led_3_Pin, GPIO_PIN_RESET); // d
            HAL_GPIO_WritePin(Led_2_GPIO_Port, Led_2_Pin, GPIO_PIN_RESET); // e
            HAL_GPIO_WritePin(Led_1_GPIO_Port, Led_1_Pin, GPIO_PIN_RESET); // f
            HAL_GPIO_WritePin(Led_0_GPIO_Port, Led_0_Pin, GPIO_PIN_RESET); // g
            break;

        case 9: // 9: a b c d f g (057316)
            HAL_GPIO_WritePin(Led_6_GPIO_Port, Led_6_Pin, GPIO_PIN_RESET); // a
            HAL_GPIO_WritePin(Led_5_GPIO_Port, Led_5_Pin, GPIO_PIN_RESET); // b
            HAL_GPIO_WritePin(Led_7_GPIO_Port, Led_7_Pin, GPIO_PIN_RESET); // c
            HAL_GPIO_WritePin(Led_3_GPIO_Port, Led_3_Pin, GPIO_PIN_RESET); // d
            HAL_GPIO_WritePin(Led_1_GPIO_Port, Led_1_Pin, GPIO_PIN_RESET); // f
            HAL_GPIO_WritePin(Led_0_GPIO_Port, Led_0_Pin, GPIO_PIN_RESET); // g
            break;
    }

    /* ========== 5. 打开当前位（DIG 顺序 1 2 3 0） ========== */
    switch(scan_index)
    {
        case 0: // 第1位 -> DIG1
            HAL_GPIO_WritePin(DIG_CTRL1_GPIO_Port, DIG_CTRL1_Pin, GPIO_PIN_RESET);
            break;
        case 1: // 第2位 -> DIG2
            HAL_GPIO_WritePin(DIG_CTRL2_GPIO_Port, DIG_CTRL2_Pin, GPIO_PIN_RESET);
            break;
        case 2: // 第3位 -> DIG3
            HAL_GPIO_WritePin(DIG_CTRL3_GPIO_Port, DIG_CTRL3_Pin, GPIO_PIN_RESET);
            break;
        case 3: // 第4位 -> DIG0
            HAL_GPIO_WritePin(DIG_CTRL0_GPIO_Port, DIG_CTRL0_Pin, GPIO_PIN_RESET);
            break;
    }

    /* ========== 6. 扫描索引 ========== */
    scan_index++;
    if(scan_index >= 4) scan_index = 0;
}



//——————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————
//——————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————




static void Button3_Add(void)
{
    uint8_t g = disp_buf[3] + 1;
    uint8_t s = disp_buf[2];
    uint8_t b = disp_buf[1];
    uint8_t q = disp_buf[0];
    if(g > 9){g=0; s++;}
    if(s > 9){s=0; b++;}
    if(b > 9){b=0; q++;}
    if(q > 9){q=0;}
    disp_buf[3]=g; disp_buf[2]=s; disp_buf[1]=b; disp_buf[0]=q;
}

static void Button2_Add(void)
{
    uint8_t g = disp_buf[3];
    uint8_t s = disp_buf[2] + 1;
    uint8_t b = disp_buf[1];
    uint8_t q = disp_buf[0];
    if(s > 9){s=0; b++;}
    if(b > 9){b=0; q++;}
    if(q > 9){q=0;}
    disp_buf[3]=g; disp_buf[2]=s; disp_buf[1]=b; disp_buf[0]=q;
}

static void Button1_Add(void)
{
    uint8_t g = disp_buf[3];
    uint8_t s = disp_buf[2];
    uint8_t b = disp_buf[1] + 1;
    uint8_t q = disp_buf[0];
    if(b > 9){b=0; q++;}
    if(q > 9){q=0;}
    disp_buf[3]=g; disp_buf[2]=s; disp_buf[1]=b; disp_buf[0]=q;
}

static void Button0_Add(void)
{
    uint8_t g = disp_buf[3];
    uint8_t s = disp_buf[2];
    uint8_t b = disp_buf[1];
    uint8_t q = disp_buf[0] + 1;
    if(q > 9){q=0;}
    disp_buf[3]=g; disp_buf[2]=s; disp_buf[1]=b; disp_buf[0]=q;
}

void Button_Scan(void)
{
    if(key_get_press_event(KEY_BUTTON0))
    {
        Button0_Add();
        UART_Printf_Key(0);
    }
    if(key_get_press_event(KEY_BUTTON1))
    {
        Button1_Add();
        UART_Printf_Key(1);
    }
    if(key_get_press_event(KEY_BUTTON2))
    {
        Button2_Add();
        UART_Printf_Key(2);
    }
    if(key_get_press_event(KEY_BUTTON3))
    {
        Button3_Add();
        UART_Printf_Key(3);
    }
}


//——————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————
//——————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————


uint8_t* Get_Disp_Buf(void)
{
    return disp_buf;
}
