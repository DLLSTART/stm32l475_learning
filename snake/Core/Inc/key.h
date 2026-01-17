/**
  ******************************************************************************
  * @file           : key.h
  * @brief          : 按键驱动头文件
  * @author         : STM32L475VET6 项目组
  * @date           : 2026-01-17
  ******************************************************************************
  * @attention
  * 
  * 根据潘多拉开发板引脚分配表配置：
  * - KEY_UP (WK_UP): PC13 - 上拉输入，按下为高电平
  * - KEY0: PD10 - 下拉输入，按下为低电平
  * - KEY1: PD9  - 下拉输入，按下为低电平
  * - KEY2: PD8  - 下拉输入，按下为低电平
  * 
  ******************************************************************************
  */

#ifndef __KEY_H__
#define __KEY_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "main.h"
#include "stdbool.h"

/* ==================== 按键引脚定义 ==================== */

/* KEY_UP (WK_UP) - PC13 */
#define KEY_UP_GPIO_PORT              GPIOC
#define KEY_UP_GPIO_PIN               GPIO_PIN_13
#define KEY_UP_GPIO_CLK_ENABLE()      __HAL_RCC_GPIOC_CLK_ENABLE()

/* KEY0 - PD10 */
#define KEY0_GPIO_PORT                GPIOD
#define KEY0_GPIO_PIN                 GPIO_PIN_10
#define KEY0_GPIO_CLK_ENABLE()        __HAL_RCC_GPIOD_CLK_ENABLE()

/* KEY1 - PD9 */
#define KEY1_GPIO_PORT                GPIOD
#define KEY1_GPIO_PIN                 GPIO_PIN_9
#define KEY1_GPIO_CLK_ENABLE()        __HAL_RCC_GPIOD_CLK_ENABLE()

/* KEY2 - PD8 */
#define KEY2_GPIO_PORT                GPIOD
#define KEY2_GPIO_PIN                 GPIO_PIN_8
#define KEY2_GPIO_CLK_ENABLE()        __HAL_RCC_GPIOD_CLK_ENABLE()

/* ==================== 按键值定义 ==================== */
#define KEY_NONE                      0    /* 无按键按下 */
#define KEY_UP_PRESSED                1    /* KEY_UP 按下 */
#define KEY0_PRESSED                  2    /* KEY0 按下 */
#define KEY1_PRESSED                  3    /* KEY1 按下 */
#define KEY2_PRESSED                  4    /* KEY2 按下 */

/* ==================== 按键扫描模式 ==================== */
#define KEY_SCAN_MODE_CONTINUOUS      0    /* 连续扫描模式 */
#define KEY_SCAN_MODE_SINGLE          1    /* 单次扫描模式（支持长按） */

/* ==================== 导出函数 ==================== */

/**
  * @brief  初始化按键 GPIO
  * @param  None
  * @retval None
  */
void Key_Init(void);

/**
  * @brief  扫描按键状态
  * @param  mode: 扫描模式
  *   @arg KEY_SCAN_MODE_CONTINUOUS: 连续扫描，支持长按
  *   @arg KEY_SCAN_MODE_SINGLE: 单次扫描，按下后需松开才能再次触发
  * @retval 按键值：KEY_NONE / KEY_UP_PRESSED / KEY0_PRESSED / KEY1_PRESSED / KEY2_PRESSED
  */
uint8_t Key_Scan(uint8_t mode);

/**
  * @brief  读取 KEY_UP 状态
  * @retval true: 按下, false: 未按下
  */
bool Key_ReadKeyUp(void);

/**
  * @brief  读取 KEY0 状态
  * @retval true: 按下, false: 未按下
  */
bool Key_ReadKey0(void);

/**
  * @brief  读取 KEY1 状态
  * @retval true: 按下, false: 未按下
  */
bool Key_ReadKey1(void);

/**
  * @brief  读取 KEY2 状态
  * @retval true: 按下, false: 未按下
  */
bool Key_ReadKey2(void);

#ifdef __cplusplus
}
#endif

#endif /* __KEY_H__ */
