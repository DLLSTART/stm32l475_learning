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
/* LED GPIO引脚定义（根据潘多拉开发板引脚分配表） */
/* 红色 LED - PE7 */
#define LED_R_GPIO_PORT                 GPIOE
#define LED_R_GPIO_PIN                  GPIO_PIN_7
#define LED_R_GPIO_CLK_ENABLE()         __HAL_RCC_GPIOE_CLK_ENABLE()

/* 绿色 LED - PE8 */
#define LED_G_GPIO_PORT                 GPIOE
#define LED_G_GPIO_PIN                  GPIO_PIN_8
#define LED_G_GPIO_CLK_ENABLE()         __HAL_RCC_GPIOE_CLK_ENABLE()

/* 蓝色 LED - PE9 */
#define LED_B_GPIO_PORT                 GPIOE
#define LED_B_GPIO_PIN                  GPIO_PIN_9
#define LED_B_GPIO_CLK_ENABLE()         __HAL_RCC_GPIOE_CLK_ENABLE()

/* LED 控制宏 */
#define LED_R_ON()      HAL_GPIO_WritePin(LED_R_GPIO_PORT, LED_R_GPIO_PIN, GPIO_PIN_SET)
#define LED_R_OFF()     HAL_GPIO_WritePin(LED_R_GPIO_PORT, LED_R_GPIO_PIN, GPIO_PIN_RESET)
#define LED_R_TOGGLE()  HAL_GPIO_TogglePin(LED_R_GPIO_PORT, LED_R_GPIO_PIN)

#define LED_G_ON()      HAL_GPIO_WritePin(LED_G_GPIO_PORT, LED_G_GPIO_PIN, GPIO_PIN_SET)
#define LED_G_OFF()     HAL_GPIO_WritePin(LED_G_GPIO_PORT, LED_G_GPIO_PIN, GPIO_PIN_RESET)
#define LED_G_TOGGLE()  HAL_GPIO_TogglePin(LED_G_GPIO_PORT, LED_G_GPIO_PIN)

#define LED_B_ON()      HAL_GPIO_WritePin(LED_B_GPIO_PORT, LED_B_GPIO_PIN, GPIO_PIN_SET)
#define LED_B_OFF()     HAL_GPIO_WritePin(LED_B_GPIO_PORT, LED_B_GPIO_PIN, GPIO_PIN_RESET)
#define LED_B_TOGGLE()  HAL_GPIO_TogglePin(LED_B_GPIO_PORT, LED_B_GPIO_PIN)

#define LED_ALL_ON()    do { LED_R_ON(); LED_G_ON(); LED_B_ON(); } while(0)
#define LED_ALL_OFF()   do { LED_R_OFF(); LED_G_OFF(); LED_B_OFF(); } while(0)

/* 任务扫描周期 */
#define LED_TASK_SCAN_PERIOD_MS         20

/* Exported macro ------------------------------------------------------------*/

/* Exported functions prototypes ---------------------------------------------*/
void Led_Task_Init(void);
void Led_Task_Entry(void *argument);

#ifdef __cplusplus
}
#endif

#endif /* __LED_TASK_H__ */
