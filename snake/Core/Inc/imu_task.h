/**
  ******************************************************************************
  * @file           : imu_task.h
  * @brief          : IMU数据采集任务头文件
  * @author         : STM32L475VET6 项目组
  * @date           : 2026-01-17
  ******************************************************************************
  * @attention
  * 
  * 本任务负责：
  * 1. 初始化ICM20608陀螺仪
  * 2. 周期性采集传感器数据
  * 3. 通过UART串口打印数据（ST-LINK虚拟串口）
  * 4. 可选：保存数据到Flash存储器
  * 
  ******************************************************************************
  */

#ifndef __IMU_TASK_H__
#define __IMU_TASK_H__

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "cmsis_os.h"
#include <stdbool.h>

/* Exported constants --------------------------------------------------------*/
/* IMU任务采样周期(ms) */
#define IMU_TASK_SAMPLE_PERIOD_MS       50       /* 20Hz采样率 - 更快响应，降低CPU占用 */

/* 数据输出模式 */
#define IMU_OUTPUT_RAW_DATA             0x01    /* 输出原始数据 */
#define IMU_OUTPUT_CONVERTED_DATA       0x02    /* 输出转换后的数据 */
#define IMU_OUTPUT_QUATERNION           0x04    /* 输出四元数和欧拉角 */

/* 倾斜检测阈值（度）- 更灵敏的阈值 */
#define TILT_THRESHOLD_LEFT             8.0f    /* 左倾阈值: Roll < -8度 */
#define TILT_THRESHOLD_RIGHT            8.0f    /* 右倾阈值: Roll > +8度 */

/* 默认输出模式 */
#define IMU_DEFAULT_OUTPUT_MODE         (IMU_OUTPUT_CONVERTED_DATA | IMU_OUTPUT_QUATERNION)

/* Exported functions prototypes ---------------------------------------------*/

/**
 * @brief  IMU任务初始化
 * @retval None
 */
void Imu_Task_Init(void);

/**
 * @brief  IMU任务入口函数
 * @param  argument: 任务参数（未使用）
 * @retval None
 */
void Imu_Task_Entry(void *argument);

/**
 * @brief  设置IMU输出模式
 * @param  mode: 输出模式（可以使用位或组合多种模式）
 * @retval None
 */
void Imu_Task_SetOutputMode(uint8_t mode);

/**
 * @brief  获取当前IMU输出模式
 * @retval 当前输出模式
 */
uint8_t Imu_Task_GetOutputMode(void);

/**
 * @brief  使能/禁用数据保存到Flash
 * @param  enable: true-使能, false-禁用
 * @retval None
 */
void Imu_Task_EnableDataSave(bool enable);

#ifdef __cplusplus
}
#endif

#endif /* __IMU_TASK_H__ */
