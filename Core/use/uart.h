#ifndef __UART_H
#define __UART_H

void UartCmd_Init(void);     /* 初始化后调用一次：启动接收中断 */
void UartCmd_Poll(void);     /* 主循环里反复调用：解析命令 -> 驱动舵机 -> 回显 */

#endif /* __UART_H */
