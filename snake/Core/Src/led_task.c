/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    led_task.c
  * @brief   LED任务实现文件，实现LED按2Hz频率闪烁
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
#include "led_task.h"
#include "gpio.h"

/* Private typedef -----------------------------------------------------------*/

/* Private define ------------------------------------------------------------*/

/* Private macro -------------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/

/* Private function prototypes -----------------------------------------------*/

/* Private user code ---------------------------------------------------------*/

/**
  * @brief  LED任务初始化函数
  * @note   配置LED GPIO引脚为输出模式
  * @retval None
  */
void Led_Task_Init(void)
{
    GPIO_InitTypeDef gpio_init_struct = {0};

    /* 使能GPIO时钟 */
    LED_TASK_GPIO_CLK_ENABLE();

    /* 配置GPIO引脚 */
    gpio_init_struct.Pin = LED_TASK_GPIO_PIN;
    gpio_init_struct.Mode = GPIO_MODE_OUTPUT_PP;        /* 推挽输出 */
    gpio_init_struct.Pull = GPIO_NOPULL;                /* 无上下拉 */
    gpio_init_struct.Speed = GPIO_SPEED_FREQ_LOW;       /* 低速 */

    HAL_GPIO_Init(LED_TASK_GPIO_PORT, &gpio_init_struct);

    /* 初始化LED为熄灭状态 */
    HAL_GPIO_WritePin(LED_TASK_GPIO_PORT, LED_TASK_GPIO_PIN, GPIO_PIN_RESET);
}

/**
  * @brief  LED任务入口函数
  * @note   按照2Hz频率闪烁LED（每秒闪烁2次）
  *         周期 = 1000ms / 2Hz = 500ms
  *         每个状态（亮/灭）持续250ms
  * @param  argument: 任务参数（未使用）
  * @retval None
  */
void Led_Task_Entry(void *argument)
{
    /* 初始化LED GPIO */
    Led_Task_Init();

    /* 无限循环 */
    for(;;)
    {
        /* 翻转LED状态 */
        HAL_GPIO_TogglePin(LED_TASK_GPIO_PORT, LED_TASK_GPIO_PIN);

        /* 延时，实现2Hz闪烁频率 */
        osDelay(LED_TASK_TOGGLE_PERIOD_MS);
    }
}
