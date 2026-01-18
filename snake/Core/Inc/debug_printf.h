/**
  ******************************************************************************
  * @file    debug_printf.h
  * @brief   调试打印重定向头文件 - 使用 UART 输出
  ******************************************************************************
  */

#ifndef __DEBUG_PRINTF_H__
#define __DEBUG_PRINTF_H__

#ifdef __cplusplus
extern "C" {
#endif

#include <stdio.h>
#include <stdint.h>

/**
 * @brief  初始化调试输出
 * @note   当前使用 UART 输出，不需要特殊初始化
 *         printf 会自动通过 USART1 输出到串口
 */
static inline void Debug_Printf_Init(void)
{
    /* UART 输出模式，不需要额外初始化 */
    /* USART1 已在 main.c 中通过 MX_USART1_UART_Init() 初始化 */
}

/**
 * @brief  如果需要切换回 SWO/ITM 输出，取消下面的注释
 */
#if 0
static inline void Debug_Printf_Init_SWO(void)
{
    /* 启用 ITM 和 DWT */
    CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
    
    /* 解锁 ITM */
    ITM->LAR = 0xC5ACCE55;
    
    /* 启用 ITM 端口 0 */
    ITM->TER = 0x1;
    
    /* 启用 ITM */
    ITM->TCR = ITM_TCR_ITMENA_Msk;
}
#endif

#ifdef __cplusplus
}
#endif

#endif /* __DEBUG_PRINTF_H__ */
