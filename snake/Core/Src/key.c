/**
  ******************************************************************************
  * @file           : key.c
  * @brief          : 按键驱动实现文件
  * @author         : STM32L475VET6 项目组
  * @date           : 2026-01-17
  ******************************************************************************
  * @attention
  * 
  * 按键说明：
  * - KEY_UP: 按下为高电平（上拉输入）
  * - KEY0/KEY1/KEY2: 按下为低电平（下拉输入）
  * 
  * 消抖处理：软件延时消抖（10ms）
  * 
  ******************************************************************************
  */

#include "key.h"
#include "gpio.h"
#include <stdio.h>

/* 按键消抖延时（单位：ms） */
#define KEY_DEBOUNCE_DELAY_MS    10

/**
  * @brief  初始化按键 GPIO
  * @param  None
  * @retval None
  */
void Key_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  /* Print initialization info */
  printf("[Key] Initializing Key GPIOs...\r\n");

  /* Enable GPIO clocks */
  KEY_UP_GPIO_CLK_ENABLE();
  KEY0_GPIO_CLK_ENABLE();
  KEY1_GPIO_CLK_ENABLE();
  KEY2_GPIO_CLK_ENABLE();

  /* Configure KEY_UP - PC13 (Pull-down, pressed = HIGH) */
  GPIO_InitStruct.Pin = KEY_UP_GPIO_PIN;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLDOWN;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(KEY_UP_GPIO_PORT, &GPIO_InitStruct);

  /* Configure KEY0 - PD10 (Pull-up, pressed = LOW) */
  GPIO_InitStruct.Pin = KEY0_GPIO_PIN;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(KEY0_GPIO_PORT, &GPIO_InitStruct);

  /* Configure KEY1 - PD9 (Pull-up, pressed = LOW) */
  GPIO_InitStruct.Pin = KEY1_GPIO_PIN;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(KEY1_GPIO_PORT, &GPIO_InitStruct);

  /* Configure KEY2 - PD8 (Pull-up, pressed = LOW) */
  GPIO_InitStruct.Pin = KEY2_GPIO_PIN;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(KEY2_GPIO_PORT, &GPIO_InitStruct);

  printf("[Key] Key initialization completed\r\n");
  printf("[Key] KEY_UP: PC13 (Pressed = HIGH)\r\n");
  printf("[Key] KEY0:   PD10 (Pressed = LOW)\r\n");
  printf("[Key] KEY1:   PD9  (Pressed = LOW)\r\n");
  printf("[Key] KEY2:   PD8  (Pressed = LOW)\r\n");
}

/**
  * @brief  扫描按键状态（带消抖）
  * @param  mode: 扫描模式
  *   @arg KEY_SCAN_MODE_CONTINUOUS: 连续扫描，支持长按
  *   @arg KEY_SCAN_MODE_SINGLE: 单次扫描，按下后需松开才能再次触发
  * @retval 按键值：KEY_NONE / KEY_UP_PRESSED / KEY0_PRESSED / KEY1_PRESSED / KEY2_PRESSED
  */
uint8_t Key_Scan(uint8_t mode)
{
  static uint8_t key_released = 1;  /* 按键释放标志，用于单次扫描模式 */
  uint8_t key_value = KEY_NONE;

  /* 单次扫描模式：需要等待按键释放 */
  if (mode == KEY_SCAN_MODE_SINGLE)
  {
    if (key_released && (Key_ReadKeyUp() || Key_ReadKey0() || 
                         Key_ReadKey1() || Key_ReadKey2()))
    {
      HAL_Delay(KEY_DEBOUNCE_DELAY_MS);  /* 消抖延时 */
      key_released = 0;  /* 标记按键已按下 */
      
      /* 检测具体哪个按键 */
      if (Key_ReadKeyUp())
        key_value = KEY_UP_PRESSED;
      else if (Key_ReadKey0())
        key_value = KEY0_PRESSED;
      else if (Key_ReadKey1())
        key_value = KEY1_PRESSED;
      else if (Key_ReadKey2())
        key_value = KEY2_PRESSED;
    }
    else if (!Key_ReadKeyUp() && !Key_ReadKey0() && 
             !Key_ReadKey1() && !Key_ReadKey2())
    {
      key_released = 1;  /* 所有按键都释放 */
    }
  }
  /* 连续扫描模式：支持长按 */
  else
  {
    if (Key_ReadKeyUp() || Key_ReadKey0() || 
        Key_ReadKey1() || Key_ReadKey2())
    {
      HAL_Delay(KEY_DEBOUNCE_DELAY_MS);  /* 消抖延时 */
      
      /* 再次确认按键状态 */
      if (Key_ReadKeyUp())
        key_value = KEY_UP_PRESSED;
      else if (Key_ReadKey0())
        key_value = KEY0_PRESSED;
      else if (Key_ReadKey1())
        key_value = KEY1_PRESSED;
      else if (Key_ReadKey2())
        key_value = KEY2_PRESSED;
    }
  }

  return key_value;
}

/**
  * @brief  读取 KEY_UP 状态
  * @retval true: 按下, false: 未按下
  */
bool Key_ReadKeyUp(void)
{
  /* KEY_UP 按下时为高电平 */
  return (HAL_GPIO_ReadPin(KEY_UP_GPIO_PORT, KEY_UP_GPIO_PIN) == GPIO_PIN_SET);
}

/**
  * @brief  读取 KEY0 状态
  * @retval true: 按下, false: 未按下
  */
bool Key_ReadKey0(void)
{
  /* KEY0 按下时为低电平 */
  return (HAL_GPIO_ReadPin(KEY0_GPIO_PORT, KEY0_GPIO_PIN) == GPIO_PIN_RESET);
}

/**
  * @brief  读取 KEY1 状态
  * @retval true: 按下, false: 未按下
  */
bool Key_ReadKey1(void)
{
  /* KEY1 按下时为低电平 */
  return (HAL_GPIO_ReadPin(KEY1_GPIO_PORT, KEY1_GPIO_PIN) == GPIO_PIN_RESET);
}

/**
  * @brief  读取 KEY2 状态
  * @retval true: 按下, false: 未按下
  */
bool Key_ReadKey2(void)
{
  /* KEY2 按下时为低电平 */
  return (HAL_GPIO_ReadPin(KEY2_GPIO_PORT, KEY2_GPIO_PIN) == GPIO_PIN_RESET);
}
