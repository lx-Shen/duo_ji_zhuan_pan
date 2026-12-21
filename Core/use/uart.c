#include "uart.h"
#include "usart.h"
#include "servo.h"
#include <stdio.h>      /* snprintf */

#define CMD_LINE_MAX 16

/* 收到的字符 -> 目标角度 映射表，改角度只改这里 */
typedef struct {
    char  cmd;
    float deg;
} CmdMap_t;

static const CmdMap_t cmd_map[] = {
    { '1',  90.0f },
    { '2', -90.0f },

};

static char rx_line[CMD_LINE_MAX];
static uint8_t rx_len = 0;
static uint8_t rx_byte;
static volatile uint8_t cmd_ready = 0;
static float cur_deg = 0.0f;

void UartCmd_Init(void)
{
    HAL_UART_Receive_IT(&huart1, &rx_byte, 1);
}

/* 收到 1 个字节进一次：只拼行、置标志，不解析、不延时、不发送 */
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    if (huart->Instance == USART1)
    {
        char c = (char)rx_byte;

        if (c == '\r' || c == '\n')
        {
            if (rx_len > 0)
            {
                rx_line[rx_len] = '\0';
                rx_len = 0;
                cmd_ready = 1;
            }
        }
        else if (rx_len < CMD_LINE_MAX - 1)
        {
            rx_line[rx_len++] = c;
        }
        else
        {
            rx_len = 0;                      /* 超长丢弃 */
        }

        HAL_UART_Receive_IT(&huart1, &rx_byte, 1);   /* 重新挂接收 */
    }
}

/* 串口出错（ORE/FE/NE/PE）后 HAL 会结束接收，清错并重新挂上 */
void HAL_UART_ErrorCallback(UART_HandleTypeDef *huart)
{
    if (huart->Instance == USART1)
    {
        __HAL_UART_CLEAR_OREFLAG(huart);
        HAL_UART_Receive_IT(&huart1, &rx_byte, 1);
    }
}

void UartCmd_Poll(void)
{
    if (!cmd_ready) return;
    cmd_ready = 0;

    float deg = -1.0f;
    for (uint8_t i = 0; i < sizeof(cmd_map) / sizeof(cmd_map[0]); i++)
    {
        if (rx_line[0] == cmd_map[i].cmd)
        {
            deg = cmd_map[i].deg;
            break;
        }
    }

    if (deg < 0.0f) return;                  /* 不认识的命令忽略 */

    cur_deg += deg;
    if(cur_deg > 180.0f) cur_deg = 0.0f;
    Servo_SetAngle(cur_deg);

    char msg[24];
    int n = snprintf(msg, sizeof(msg),"OK:%d\r\n",(int)cur_deg);
    if(n > 0)
    {
        HAL_UART_Transmit(&huart1, (uint8_t*)msg, (uint16_t)n, 100);
    }
}
