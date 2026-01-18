#include "uart_cmd.h"
#include "usart.h"
#include "sd_file_cmd.h"
#include <string.h>
#include <stdio.h>

/*********************************************************************************
 * 文件说明: UART命令接收处理实现
 * 创建时间: 2026-01-18
 *********************************************************************************/

static char uart_cmd_buffer[UART_CMD_BUFFER_SIZE];
static uint16_t uart_cmd_index = 0;
static uint8_t uart_rx_byte;

/**
 * @brief  UART命令模块初始化
 * @param  void
 * @return void
 */
void UART_Cmd_Init(void)
{
    // 清空命令缓冲区
    memset(uart_cmd_buffer, 0, sizeof(uart_cmd_buffer));
    uart_cmd_index = 0;
    
    // 启动UART接收中断
    HAL_UART_Receive_IT(&huart1, &uart_rx_byte, 1);
    
    printf("\r\n");
    printf("========================================\r\n");
    printf("[UART_CMD] UART Command System Started\r\n");
    printf("========================================\r\n");
    printf("[UART_CMD] Baud Rate: 115200\r\n");
    printf("[UART_CMD] Type 'help' for command list\r\n");
    printf("========================================\r\n\r\n");
    
    UART_Cmd_PrintPrompt();
}

/**
 * @brief  打印命令提示符
 * @param  void
 * @return void
 */
void UART_Cmd_PrintPrompt(void)
{
    printf("> ");
    fflush(stdout);
}

/**
 * @brief  处理接收到的字符
 * @param  ch: 接收到的字符
 * @return void
 */
static void process_rx_char(uint8_t ch)
{
    // 回显字符（除了某些特殊字符）
    if (ch >= 0x20 && ch < 0x7F) {
        HAL_UART_Transmit(&huart1, &ch, 1, 100);
    }
    
    // 处理退格键
    if (ch == 0x08 || ch == 0x7F) {  // Backspace or DEL
        if (uart_cmd_index > 0) {
            uart_cmd_index--;
            uart_cmd_buffer[uart_cmd_index] = '\0';
            // 发送退格序列：\b \b（退格，空格，退格）
            printf("\b \b");
            fflush(stdout);
        }
        return;
    }
    
    // 处理回车键
    if (ch == '\r' || ch == '\n') {
        if (uart_cmd_index > 0) {
            printf("\r\n");
            uart_cmd_buffer[uart_cmd_index] = '\0';
            
            // 处理命令
            SD_File_Cmd_Process(uart_cmd_buffer);
            
            // 清空缓冲区
            uart_cmd_index = 0;
            memset(uart_cmd_buffer, 0, sizeof(uart_cmd_buffer));
            
            UART_Cmd_PrintPrompt();
        } else {
            printf("\r\n");
            UART_Cmd_PrintPrompt();
        }
        return;
    }
    
    // 添加字符到缓冲区
    if (ch >= 0x20 && ch < 0x7F) {
        if (uart_cmd_index < UART_CMD_BUFFER_SIZE - 1) {
            uart_cmd_buffer[uart_cmd_index++] = ch;
        } else {
            printf("\r\n[UART_CMD] Error: Command buffer full!\r\n");
            uart_cmd_index = 0;
            memset(uart_cmd_buffer, 0, sizeof(uart_cmd_buffer));
            UART_Cmd_PrintPrompt();
        }
    }
}

/**
 * @brief  UART接收完成回调函数
 * @param  huart: UART句柄
 * @return void
 */
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    if (huart->Instance == USART1) {
        // 处理接收到的字符
        process_rx_char(uart_rx_byte);
        
        // 重新启动接收
        HAL_UART_Receive_IT(&huart1, &uart_rx_byte, 1);
    }
}

/**
 * @brief  UART命令处理循环（在主循环中调用）
 * @param  void
 * @return void
 */
void UART_Cmd_Process(void)
{
    // 此函数预留用于非中断模式的命令处理
    // 当前实现使用中断模式，所以这里为空
}
