#ifndef __UART_CMD_H
#define __UART_CMD_H

#include "main.h"
#include <stdint.h>

/*********************************************************************************
 * 文件说明: UART命令接收处理模块
 * 创建时间: 2026-01-18
 * 
 * 功能: 接收串口命令并分发处理
 *********************************************************************************/

#define UART_CMD_BUFFER_SIZE  128

void UART_Cmd_Init(void);
void UART_Cmd_Process(void);
void UART_Cmd_PrintPrompt(void);

#endif /* __UART_CMD_H */
