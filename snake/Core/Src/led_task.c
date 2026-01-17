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
#include "key.h"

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
  * @brief  LED任务入口函数
  * @note   根据按键控制LED状态：
  *         - KEY_UP: 红灯常亮，其他灯灭
  *         - KEY0: 蓝灯常亮，其他灯灭
  *         - KEY2: 绿灯常亮，其他灯灭
  *         - KEY1: 三盏灯都亮
  * @param  argument: 任务参数（未使用）
  * @retval None
  */
void Led_Task_Entry(void *argument)
{
    uint8_t key_value = KEY_NONE;

    /* 初始化LED GPIO */
    Led_Task_Init();
    
    /* 初始化按键GPIO */
    Key_Init();

    /* 初始状态：蓝灯闪烁（保持原有开机闪烁效果） */
    uint8_t blink_state = 1;  /* 闪烁状态标志 */

    /* 无限循环 */
    for(;;)
    {
        /* 扫描按键 */
        key_value = Key_Scan(KEY_SCAN_MODE_SINGLE);

        switch(key_value)
        {
            case KEY_UP_PRESSED:
                /* 按下 KEY_UP：红灯常亮，其他灯灭 */
                LED_ALL_OFF();
                LED_R_ON();
                blink_state = 0;  /* 停止闪烁 */
                break;

            case KEY0_PRESSED:
                /* 按下 KEY0：蓝灯常亮，其他灯灭 */
                LED_ALL_OFF();
                LED_B_ON();
                blink_state = 0;  /* 停止闪烁 */
                break;

            case KEY2_PRESSED:
                /* 按下 KEY2：绿灯常亮，其他灯灭 */
                LED_ALL_OFF();
                LED_G_ON();
                blink_state = 0;  /* 停止闪烁 */
                break;

            case KEY1_PRESSED:
                /* 按下 KEY1：三盏灯都亮 */
                LED_ALL_ON();
                blink_state = 0;  /* 停止闪烁 */
                break;

            case KEY_NONE:
                /* 无按键按下：如果处于闪烁状态，继续闪烁蓝灯 */
                if (blink_state)
                {
                    LED_B_TOGGLE();
                }
                break;

            default:
                break;
        }

        /* 延时，控制扫描周期 */
        osDelay(LED_TASK_SCAN_PERIOD_MS);
    }
}
