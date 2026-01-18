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
#include "event_flags.h"
#include "gpio.h"
#include "key.h"
#include <stdio.h>

/* Private typedef -----------------------------------------------------------*/

/* Private define ------------------------------------------------------------*/

/* Private macro -------------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/

/* Private function prototypes -----------------------------------------------*/

/* Private user code ---------------------------------------------------------*/

/**
  * @brief  LED任务初始化函数
  * @note   配置 RGB LED GPIO引脚为输出模式
  * @retval None
  */
void Led_Task_Init(void)
{
    GPIO_InitTypeDef gpio_init_struct = {0};

    /* 使能GPIO时钟 */
    LED_R_GPIO_CLK_ENABLE();
    LED_G_GPIO_CLK_ENABLE();
    LED_B_GPIO_CLK_ENABLE();

    /* 配置红色LED - PE7 */
    gpio_init_struct.Pin = LED_R_GPIO_PIN;
    gpio_init_struct.Mode = GPIO_MODE_OUTPUT_PP;        /* 推挽输出 */
    gpio_init_struct.Pull = GPIO_NOPULL;                /* 无上下拉 */
    gpio_init_struct.Speed = GPIO_SPEED_FREQ_LOW;       /* 低速 */
    HAL_GPIO_Init(LED_R_GPIO_PORT, &gpio_init_struct);

    /* 配置绿色LED - PE8 */
    gpio_init_struct.Pin = LED_G_GPIO_PIN;
    HAL_GPIO_Init(LED_G_GPIO_PORT, &gpio_init_struct);

    /* 配置蓝色LED - PE9 */
    gpio_init_struct.Pin = LED_B_GPIO_PIN;
    HAL_GPIO_Init(LED_B_GPIO_PORT, &gpio_init_struct);

    /* 初始化所有LED为熄灭状态 */
    LED_ALL_OFF();
}

/**
  * @brief  LED任务入口函数 (Event-driven)
  * @note   等待LED事件并相应控制LED状态
  * @param  argument: 任务参数（未使用）
  * @retval None
  */
void Led_Task_Entry(void *argument)
{
    uint32_t flags;
    static uint32_t event_count = 0;

    /* Initialize LED GPIO */
    Led_Task_Init();

    /* Print task startup info */
    printf("\r\n[LED Task] Task started (Event-driven mode)\r\n");
    printf("[LED Task] Waiting for LED events...\r\n\r\n");

    /* Initial state: Blue LED blinking slowly */
    LED_B_ON();
    uint32_t blink_period = 500;  /* 500ms = slow blink */
    uint8_t blink_enabled = 1;  /* Enable default blink */

    /* Infinite loop */
    for(;;)
    {
        /* Wait for LED events (timeout: blink_period ms) */
        flags = osEventFlagsWait(
            system_event_flags,
            EVENT_LED_MASK,         /* Wait for any LED event */
            osFlagsWaitAny,         /* Any flag will trigger */
            blink_period            /* Timeout for blink control */
        );
        
        /* Check for timeout (no events) */
        if ((flags & 0x80000000U) != 0) {
            /* Timeout - perform blink action if enabled */
            if (blink_enabled) {
                LED_B_TOGGLE();
            }
            continue;
        }
        
        /* Process LED events */
        event_count++;
        
        if (flags & EVENT_LED_TOGGLE) {
            /* Toggle LED */
            printf("[LED Task] Event #%lu: TOGGLE\r\n", event_count);
            LED_B_TOGGLE();
            blink_enabled = 0;  /* Disable auto-blink */
        }
        
        if (flags & EVENT_LED_ON) {
            /* Turn all LEDs on (constant) */
            printf("[LED Task] Event #%lu: ALL ON (Constant)\r\n", event_count);
            LED_ALL_OFF();
            LED_G_ON();  /* 绿灯常亮表示左倾 */
            blink_enabled = 0;  /* Disable auto-blink */
        }
        
        if (flags & EVENT_LED_OFF) {
            /* Turn all LEDs off */
            printf("[LED Task] Event #%lu: ALL OFF\r\n", event_count);
            LED_ALL_OFF();
            blink_enabled = 0;  /* Disable auto-blink */
        }
        
        if (flags & EVENT_LED_BLINK_FAST) {
            /* Fast blink (100ms) - 右倾 */
            printf("[LED Task] Event #%lu: FAST BLINK (100ms) - Right Tilt\r\n", event_count);
            LED_ALL_OFF();
            blink_period = 100;
            blink_enabled = 1;  /* Enable auto-blink */
            LED_R_ON();  /* 立即打开红灯 */
        }
        
        if (flags & EVENT_LED_BLINK_SLOW) {
            /* Slow blink (500ms) - 水平 → 改为常亮 */
            printf("[LED Task] Event #%lu: BLUE ON (Constant) - Level\r\n", event_count);
            LED_ALL_OFF();
            LED_B_ON();  /* 蓝灯常亮 */
            blink_enabled = 0;  /* ✅ 禁用闪烁，保持常亮 */
        }
    }
}
