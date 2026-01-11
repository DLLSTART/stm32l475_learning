/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    led_task.h
  * @brief   LED任务头文件，实现LED闪烁功能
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
#ifndef __LED_TASK_H__
#define __LED_TASK_H__

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "cmsis_os.h"

/* Exported types ------------------------------------------------------------*/

/* Exported constants --------------------------------------------------------*/
/* LED闪烁频率定义 - 2Hz表示每秒闪烁2次，周期为500ms */
#define LED_TASK_BLINK_FREQ_HZ          2
#define LED_TASK_TOGGLE_PERIOD_MS       (1000 / LED_TASK_BLINK_FREQ_HZ / 2)

/* LED GPIO引脚定义 - 开发板蓝色LED位于PE9 */
#define LED_TASK_GPIO_PORT              GPIOE
#define LED_TASK_GPIO_PIN               GPIO_PIN_9
#define LED_TASK_GPIO_CLK_ENABLE()      __HAL_RCC_GPIOE_CLK_ENABLE()

/* Exported macro ------------------------------------------------------------*/

/* Exported functions prototypes ---------------------------------------------*/
void Led_Task_Init(void);
void Led_Task_Entry(void *argument);

#ifdef __cplusplus
}
#endif

#endif /* __LED_TASK_H__ */
