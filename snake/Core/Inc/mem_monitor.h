/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    mem_monitor.h
  * @brief   内存监控模块头文件，提供堆栈和堆内存监控功能
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MEM_MONITOR_H
#define __MEM_MONITOR_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "FreeRTOS.h"
#include "task.h"
#include <stdint.h>
#include <stddef.h>

/* Exported types ------------------------------------------------------------*/

/**
 * @brief 内存错误类型枚举
 */
typedef enum {
    MEM_ERROR_NONE = 0,           /**< 无错误 */
    MEM_ERROR_STACK_OVERFLOW,     /**< 堆栈溢出 */
    MEM_ERROR_HEAP_FAILED         /**< 堆内存分配失败 */
} Mem_Error_Type_e;

/* Exported constants --------------------------------------------------------*/

/* Exported macro ------------------------------------------------------------*/

/* Exported functions prototypes ---------------------------------------------*/

/**
 * @brief  获取当前任务剩余堆栈大小
 * @param  task_handle: 任务句柄，NULL表示当前任务
 * @retval 剩余堆栈大小（单位：字，1字 = 4字节）
 * @note   返回值越小表示堆栈使用越多，接近0时需要注意堆栈溢出风险
 */
uint32_t Mem_Get_Task_Stack_Free(TaskHandle_t task_handle);

/**
 * @brief  获取FreeRTOS堆剩余空间
 * @retval 剩余堆空间（单位：字节）
 * @note   此函数返回当前FreeRTOS堆中可用的内存大小
 */
size_t Mem_Get_Free_Heap_Size(void);

/**
 * @brief  打印所有任务的堆栈使用情况到串口
 * @retval None
 * @note   此函数会通过USART1打印所有任务的堆栈使用情况和FreeRTOS堆使用情况
 * @note   需要在调用前确保串口已初始化
 */
void Mem_Print_Tasks_Stack_Info(void);

/* FreeRTOS钩子函数（由系统自动调用，用户无需手动调用）-----------------------*/

/**
 * @brief  堆栈溢出钩子函数
 * @param  xTask: 发生溢出的任务句柄
 * @param  pcTaskName: 发生溢出的任务名称
 * @retval None
 * @note   当检测到任务堆栈溢出时，FreeRTOS会自动调用此函数
 * @note   错误提示：红灯快速闪烁（100ms周期）
 */
void vApplicationStackOverflowHook(TaskHandle_t xTask, char *pcTaskName);

/**
 * @brief  堆内存分配失败钩子函数
 * @retval None
 * @note   当pvPortMalloc()或相关函数分配失败时，FreeRTOS会自动调用此函数
 * @note   错误提示：绿灯快速闪烁（100ms周期）
 */
void vApplicationMallocFailedHook(void);

#ifdef __cplusplus
}
#endif

#endif /* __MEM_MONITOR_H */
