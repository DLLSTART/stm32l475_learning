/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * File Name          : freertos.c
  * Description        : Code for freertos applications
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

/* Includes ------------------------------------------------------------------*/
#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "led_task.h"
#include "imu_task.h"
#include "lcd_task.h"    /* New LCD display task */
#include "event_flags.h" /* Event-driven model */
#include "mem_monitor.h"
#include "usart.h"
#include <stdio.h>
#include <string.h>
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN Variables */
/* Task handles */
osThreadId_t led_task_handle;
osThreadId_t imu_task_handle;
osThreadId_t lcd_task_handle;  /* New LCD display task */

/* Task attributes */
const osThreadAttr_t led_task_attributes = {
  .name = "ledTask",
  .stack_size = 128 * 4,  /* 512 bytes */
  .priority = (osPriority_t) osPriorityBelowNormal,  /* Lower priority */
};

const osThreadAttr_t imu_task_attributes = {
  .name = "imuTask",
  .stack_size = 768 * 4,  /* 3072 bytes - reduced from 4096 */
  .priority = (osPriority_t) osPriorityNormal,  /* Keep normal */
};

const osThreadAttr_t lcd_task_attributes = {
  .name = "lcdTask",
  .stack_size = 512 * 4,  /* 2048 bytes - for LCD operations */
  .priority = (osPriority_t) osPriorityBelowNormal,  /* Lower priority */
};
/* USER CODE END Variables */
/* Definitions for defaultTask - REMOVED, no longer needed */

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */

/* USER CODE END FunctionPrototypes */

/* DefaultTask removed - using event-driven model */

void MX_FREERTOS_Init(void); /* (MISRA C 2004 rule 8.1) */

/**
  * @brief  FreeRTOS initialization
  * @param  None
  * @retval None
  */
void MX_FREERTOS_Init(void) {
  /* USER CODE BEGIN Init */
  
  /* USER CODE END Init */

  /* USER CODE BEGIN RTOS_MUTEX */
  /* add mutexes, ... */
  /* USER CODE END RTOS_MUTEX */

  /* USER CODE BEGIN RTOS_SEMAPHORES */
  /* add semaphores, ... */
  /* USER CODE END RTOS_SEMAPHORES */

  /* USER CODE BEGIN RTOS_TIMERS */
  /* start timers, add new ones, ... */
  /* USER CODE END RTOS_TIMERS */

  /* USER CODE BEGIN RTOS_QUEUES */
  /* add queues, ... */
  /* USER CODE END RTOS_QUEUES */

  /* Create the thread(s) */
  /* DefaultTask removed - using event-driven model */

  /* USER CODE BEGIN RTOS_THREADS */
  
  /* Initialize event flags for event-driven model (after osKernelInitialize) */
  printf("[FreeRTOS] Initializing event flags...\r\n");
  if (Event_Flags_Init() != osOK) {
      printf("[FreeRTOS] ERROR: Event flags initialization FAILED!\r\n");
      return;
  }
  
  printf("[FreeRTOS] ========================================\r\n");
  printf("[FreeRTOS] Creating tasks (Event-driven model)...\r\n");
  printf("[FreeRTOS] ========================================\r\n");
  
  /* creation of ledTask */
  led_task_handle = osThreadNew(Led_Task_Entry, NULL, &led_task_attributes);
  if (led_task_handle != NULL) {
      printf("[FreeRTOS] ✓ ledTask created (Priority: BelowNormal, Stack: 512B)\r\n");
  } else {
      printf("[FreeRTOS] ✗ ERROR: ledTask creation FAILED!\r\n");
  }
  
  /* creation of lcdTask */
  lcd_task_handle = osThreadNew(LCD_Task_Entry, NULL, &lcd_task_attributes);
  if (lcd_task_handle != NULL) {
      printf("[FreeRTOS] ✓ lcdTask created (Priority: BelowNormal, Stack: 2048B)\r\n");
  } else {
      printf("[FreeRTOS] ✗ ERROR: lcdTask creation FAILED!\r\n");
  }
  
  /* creation of imuTask */
  imu_task_handle = osThreadNew(Imu_Task_Entry, NULL, &imu_task_attributes);
  if (imu_task_handle != NULL) {
      printf("[FreeRTOS] ✓ imuTask created (Priority: Normal, Stack: 3072B)\r\n");
  } else {
      printf("[FreeRTOS] ✗ ERROR: imuTask creation FAILED!\r\n");
      printf("[FreeRTOS]   Possible causes:\r\n");
      printf("[FreeRTOS]   - Insufficient heap memory\r\n");
      printf("[FreeRTOS]   - Stack size too large (current: %lu bytes)\r\n", 
             (unsigned long)(imu_task_attributes.stack_size));
      printf("[FreeRTOS]   - Free heap: %lu bytes\r\n", (unsigned long)xPortGetFreeHeapSize());
  }
  
  printf("[FreeRTOS] ========================================\r\n");
  printf("[FreeRTOS] Task creation completed\r\n");
  printf("[FreeRTOS] Free heap: %lu bytes\r\n", (unsigned long)xPortGetFreeHeapSize());
  printf("[FreeRTOS] ========================================\r\n\r\n");
  /* add threads, ... */
  /* USER CODE END RTOS_THREADS */

  /* USER CODE BEGIN RTOS_EVENTS */
  /* add events, ... */
  /* USER CODE END RTOS_EVENTS */

}

/* USER CODE BEGIN Header_StartDefaultTask */
/**
  * @brief  DefaultTask removed - using event-driven model
  * @note   All tasks now communicate via event flags
  */
/* USER CODE END Header_StartDefaultTask */
/* DefaultTask implementation removed */

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */

/* 内存错误标志 - 使用 mem_monitor.h 中定义的类型 */
static volatile Mem_Error_Type_e mem_error_type = MEM_ERROR_NONE;
static char mem_error_task_name[configMAX_TASK_NAME_LEN] = {0};

/**
  * @brief  内存错误LED闪烁提示
  * @note   不同错误类型使用不同的LED闪烁模式
  * @param  error_type: 错误类型
  * @retval None
  */
static void Mem_Error_Led_Blink(Mem_Error_Type_e error_type)
{
    while(1)
    {
        if (error_type == MEM_ERROR_STACK_OVERFLOW)
        {
            /* 堆栈溢出：红灯快速闪烁（每100ms切换一次） */
            LED_R_TOGGLE();
            LED_G_OFF();
            LED_B_OFF();
            HAL_Delay(100);
        }
        else if (error_type == MEM_ERROR_HEAP_FAILED)
        {
            /* 堆内存分配失败：绿灯快速闪烁（每100ms切换一次） */
            LED_R_OFF();
            LED_G_TOGGLE();
            LED_B_OFF();
            HAL_Delay(100);
        }
    }
}

/**
  * @brief  Print memory error info to UART
  * @param  error_type: Error type
  * @param  task_name: Task name
  * @retval None
  */
static void Mem_Error_Print(Mem_Error_Type_e error_type, const char *task_name)
{
    if (error_type == MEM_ERROR_STACK_OVERFLOW)
    {
        printf("\r\n\r\n!!!!! CRITICAL ERROR: STACK OVERFLOW !!!!!\r\n");
        printf("Task: %s\r\n", task_name);
        printf("Error: Task stack overflow! Increase stack size\r\n");
        printf("Red LED fast blinking indicates stack overflow\r\n\r\n");
    }
    else if (error_type == MEM_ERROR_HEAP_FAILED)
    {
        printf("\r\n\r\n!!!!! CRITICAL ERROR: HEAP MALLOC FAILED !!!!!\r\n");
        printf("Task: %s\r\n", task_name);
        printf("Error: Heap memory allocation failed!\r\n");
        printf("Green LED fast blinking indicates heap error\r\n");
        printf("Suggestion: Increase configTOTAL_HEAP_SIZE value\r\n\r\n");
    }
}

/**
  * @brief  获取当前任务剩余堆栈大小
  * @param  task_handle: 任务句柄，NULL表示当前任务
  * @retval 剩余堆栈大小（单位：字）
  */
uint32_t Mem_Get_Task_Stack_Free(TaskHandle_t task_handle)
{
    return uxTaskGetStackHighWaterMark(task_handle);
}

/**
  * @brief  获取FreeRTOS堆剩余空间
  * @retval 剩余堆空间（单位：字节）
  */
size_t Mem_Get_Free_Heap_Size(void)
{
    return xPortGetFreeHeapSize();
}

/**
  * @brief  Print all tasks stack usage
  * @retval None
  */
void Mem_Print_Tasks_Stack_Info(void)
{
    uint32_t stack_free;
    size_t free_heap;
    
    /* Print header */
    printf("\r\n========== Task Stack Usage ==========\r\n");
    
    /* Print ledTask */
    if (led_task_handle != NULL)
    {
        stack_free = uxTaskGetStackHighWaterMark(led_task_handle);
        printf("ledTask:     Free %lu words (Config: 128)\r\n",
               (unsigned long)stack_free);
    }
    
    /* Print lcdTask */
    if (lcd_task_handle != NULL)
    {
        stack_free = uxTaskGetStackHighWaterMark(lcd_task_handle);
        printf("lcdTask:     Free %lu words (Config: 512)\r\n",
               (unsigned long)stack_free);
    }
    
    /* Print imuTask */
    if (imu_task_handle != NULL)
    {
        stack_free = uxTaskGetStackHighWaterMark(imu_task_handle);
        printf("imuTask:     Free %lu words (Config: 768)\r\n",
               (unsigned long)stack_free);
    }
    
    /* Print heap usage */
    free_heap = xPortGetFreeHeapSize();
    printf("\r\nFreeRTOS Heap: Free %lu bytes (Config: 15000)\r\n",
           (unsigned long)free_heap);
    
    printf("======================================\r\n\r\n");
}

/**
  * @brief  堆栈溢出钩子函数
  * @param  xTask: 发生溢出的任务句柄
  * @param  pcTaskName: 发生溢出的任务名称
  * @retval None
  */
void vApplicationStackOverflowHook(TaskHandle_t xTask, char *pcTaskName)
{
    (void)xTask;
    
    /* 记录错误信息 */
    mem_error_type = MEM_ERROR_STACK_OVERFLOW;
    if (pcTaskName != NULL)
    {
        strncpy(mem_error_task_name, pcTaskName, configMAX_TASK_NAME_LEN - 1);
        mem_error_task_name[configMAX_TASK_NAME_LEN - 1] = '\0';
    }
    
    /* 禁用中断 */
    taskDISABLE_INTERRUPTS();
    
    /* 打印错误信息 */
    Mem_Error_Print(MEM_ERROR_STACK_OVERFLOW, mem_error_task_name);
    
    /* LED闪烁提示（红灯） */
    Mem_Error_Led_Blink(MEM_ERROR_STACK_OVERFLOW);
}

/**
  * @brief  堆内存分配失败钩子函数
  * @note   当pvPortMalloc()或相关函数分配失败时调用
  * @retval None
  */
void vApplicationMallocFailedHook(void)
{
    /* 记录错误信息 */
    mem_error_type = MEM_ERROR_HEAP_FAILED;
    
    /* 尝试获取当前任务名称 */
    TaskHandle_t current_task = xTaskGetCurrentTaskHandle();
    if (current_task != NULL)
    {
        const char *task_name = pcTaskGetName(current_task);
        if (task_name != NULL)
        {
            strncpy(mem_error_task_name, task_name, configMAX_TASK_NAME_LEN - 1);
            mem_error_task_name[configMAX_TASK_NAME_LEN - 1] = '\0';
        }
    }
    
    /* 禁用中断 */
    taskDISABLE_INTERRUPTS();
    
    /* 打印错误信息 */
    Mem_Error_Print(MEM_ERROR_HEAP_FAILED, mem_error_task_name);
    
    /* LED闪烁提示（绿灯） */
    Mem_Error_Led_Blink(MEM_ERROR_HEAP_FAILED);
}

/* USER CODE END Application */

