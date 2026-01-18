/**
  ******************************************************************************
  * @file           : icm20608.h
  * @brief          : ICM20608 六轴陀螺仪加速度计驱动头文件
  * @author         : STM32L475VET6 项目组
  * @date           : 2026-01-17
  ******************************************************************************
  * @attention
  * 
  * ICM20608 是一款高性能6轴运动传感器，集成了3轴陀螺仪和3轴加速度计
  * 通信接口：I2C
  * I2C地址：0xD0 (当AD0接地) 或 0xD2 (当AD0接VDD)
  * 
  * 引脚连接：
  * - PC0: I2C_SCL (时钟线)
  * - PC1: I2C_SDA (数据线)
  * - PD0: ICM_INT (中断引脚)
  * 
  ******************************************************************************
  */

#ifndef __ICM20608_H__
#define __ICM20608_H__

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "stdbool.h"

/* ICM20608 设备地址 (7位地址) --------------------------------------------*/
/* ICM20608 的 I2C 地址取决于 AD0 引脚的状态：
 * AD0 = GND (0) -> 7位地址 = 0x68 -> 8位写地址 = 0xD0
 * AD0 = VCC (1) -> 7位地址 = 0x69 -> 8位写地址 = 0xD2
 * HAL_I2C 函数使用 7位地址左移1位的格式，所以这里定义 8位地址
 */
#define ICM20608_I2C_ADDR           (0x68 << 1)    /* AD0接地时的地址: 0xD0 */
#define ICM20608_I2C_ADDR_ALT       (0x69 << 1)    /* AD0接VCC时的地址: 0xD2 */

/* ICM20608 寄存器地址 -----------------------------------------------------*/
#define ICM20608_REG_SELF_TEST_X_GYRO   0x00
#define ICM20608_REG_SELF_TEST_Y_GYRO   0x01
#define ICM20608_REG_SELF_TEST_Z_GYRO   0x02
#define ICM20608_REG_SELF_TEST_X_ACCEL  0x0D
#define ICM20608_REG_SELF_TEST_Y_ACCEL  0x0E
#define ICM20608_REG_SELF_TEST_Z_ACCEL  0x0F

#define ICM20608_REG_XG_OFFS_USRH       0x13
#define ICM20608_REG_XG_OFFS_USRL       0x14
#define ICM20608_REG_YG_OFFS_USRH       0x15
#define ICM20608_REG_YG_OFFS_USRL       0x16
#define ICM20608_REG_ZG_OFFS_USRH       0x17
#define ICM20608_REG_ZG_OFFS_USRL       0x18

#define ICM20608_REG_SMPLRT_DIV         0x19    /* 采样率分频器 */
#define ICM20608_REG_CONFIG             0x1A    /* 配置寄存器 */
#define ICM20608_REG_GYRO_CONFIG        0x1B    /* 陀螺仪配置 */
#define ICM20608_REG_ACCEL_CONFIG       0x1C    /* 加速度计配置 */
#define ICM20608_REG_ACCEL_CONFIG2      0x1D    /* 加速度计配置2 */
#define ICM20608_REG_LP_MODE_CFG        0x1E    /* 低功耗模式配置 */

#define ICM20608_REG_FIFO_EN            0x23    /* FIFO使能 */
#define ICM20608_REG_INT_PIN_CFG        0x37    /* 中断引脚配置 */
#define ICM20608_REG_INT_ENABLE         0x38    /* 中断使能 */
#define ICM20608_REG_INT_STATUS         0x3A    /* 中断状态 */

/* 传感器数据寄存器 */
#define ICM20608_REG_ACCEL_XOUT_H       0x3B
#define ICM20608_REG_ACCEL_XOUT_L       0x3C
#define ICM20608_REG_ACCEL_YOUT_H       0x3D
#define ICM20608_REG_ACCEL_YOUT_L       0x3E
#define ICM20608_REG_ACCEL_ZOUT_H       0x3F
#define ICM20608_REG_ACCEL_ZOUT_L       0x40

#define ICM20608_REG_TEMP_OUT_H         0x41
#define ICM20608_REG_TEMP_OUT_L         0x42

#define ICM20608_REG_GYRO_XOUT_H        0x43
#define ICM20608_REG_GYRO_XOUT_L        0x44
#define ICM20608_REG_GYRO_YOUT_H        0x45
#define ICM20608_REG_GYRO_YOUT_L        0x46
#define ICM20608_REG_GYRO_ZOUT_H        0x47
#define ICM20608_REG_GYRO_ZOUT_L        0x48

#define ICM20608_REG_SIGNAL_PATH_RESET  0x68
#define ICM20608_REG_USER_CTRL          0x6A
#define ICM20608_REG_PWR_MGMT_1         0x6B    /* 电源管理1 */
#define ICM20608_REG_PWR_MGMT_2         0x6C    /* 电源管理2 */

#define ICM20608_REG_FIFO_COUNTH        0x72
#define ICM20608_REG_FIFO_COUNTL        0x73
#define ICM20608_REG_FIFO_R_W           0x74

#define ICM20608_REG_WHO_AM_I           0x75    /* 设备ID寄存器 */

/* ICM20608 设备ID */
/* ICM20608 有不同的版本，WHO_AM_I 可能返回不同的值：
 * 0xAF - ICM-20608-G（最常见）
 * 0xAE - ICM-20608（某些批次/替代版本）
 */
#define ICM20608_DEVICE_ID              0xAF    /* 主要版本 */
#define ICM20608_DEVICE_ID_ALT          0xAE    /* 备用版本 */

/* 陀螺仪量程配置 */
typedef enum {
    ICM20608_GYRO_RANGE_250DPS  = 0x00,     /* ±250°/s */
    ICM20608_GYRO_RANGE_500DPS  = 0x08,     /* ±500°/s */
    ICM20608_GYRO_RANGE_1000DPS = 0x10,     /* ±1000°/s */
    ICM20608_GYRO_RANGE_2000DPS = 0x18      /* ±2000°/s */
} Icm20608_Gyro_Range_t;

/* 加速度计量程配置 */
typedef enum {
    ICM20608_ACCEL_RANGE_2G  = 0x00,        /* ±2g */
    ICM20608_ACCEL_RANGE_4G  = 0x08,        /* ±4g */
    ICM20608_ACCEL_RANGE_8G  = 0x10,        /* ±8g */
    ICM20608_ACCEL_RANGE_16G = 0x18         /* ±16g */
} Icm20608_Accel_Range_t;

/* 传感器数据结构体 */
typedef struct {
    int16_t accel_x_raw;        /* 加速度X轴原始数据 */
    int16_t accel_y_raw;        /* 加速度Y轴原始数据 */
    int16_t accel_z_raw;        /* 加速度Z轴原始数据 */
    
    int16_t gyro_x_raw;         /* 陀螺仪X轴原始数据 */
    int16_t gyro_y_raw;         /* 陀螺仪Y轴原始数据 */
    int16_t gyro_z_raw;         /* 陀螺仪Z轴原始数据 */
    
    int16_t temp_raw;           /* 温度原始数据 */
    
    float accel_x;              /* 加速度X轴(m/s²) */
    float accel_y;              /* 加速度Y轴(m/s²) */
    float accel_z;              /* 加速度Z轴(m/s²) */
    
    float gyro_x;               /* 陀螺仪X轴(°/s) */
    float gyro_y;               /* 陀螺仪Y轴(°/s) */
    float gyro_z;               /* 陀螺仪Z轴(°/s) */
    
    float temperature;          /* 温度(℃) */
} Icm20608_Data_t;

/* 四元数结构体（用于姿态解算） */
typedef struct {
    float q0;                   /* 四元数w分量 */
    float q1;                   /* 四元数x分量 */
    float q2;                   /* 四元数y分量 */
    float q3;                   /* 四元数z分量 */
    
    float roll;                 /* 横滚角(°) */
    float pitch;                /* 俯仰角(°) */
    float yaw;                  /* 航向角(°) */
} Icm20608_Quaternion_t;

/* I2C句柄（外部定义） */
extern I2C_HandleTypeDef hi2c1;

/* 函数声明 ----------------------------------------------------------------*/

/**
 * @brief  初始化ICM20608
 * @retval true: 成功, false: 失败
 */
bool Icm20608_Init(void);

/**
 * @brief  读取ICM20608设备ID
 * @param  device_id: 存储设备ID的指针
 * @retval true: 成功, false: 失败
 */
bool Icm20608_ReadId(uint8_t *device_id);

/**
 * @brief  读取原始传感器数据
 * @param  data: 存储数据的结构体指针
 * @retval true: 成功, false: 失败
 */
bool Icm20608_ReadRawData(Icm20608_Data_t *data);

/**
 * @brief  读取并转换传感器数据
 * @param  data: 存储数据的结构体指针
 * @retval true: 成功, false: 失败
 */
bool Icm20608_ReadData(Icm20608_Data_t *data);

/**
 * @brief  设置陀螺仪量程
 * @param  range: 陀螺仪量程
 * @retval true: 成功, false: 失败
 */
bool Icm20608_SetGyroRange(Icm20608_Gyro_Range_t range);

/**
 * @brief  设置加速度计量程
 * @param  range: 加速度计量程
 * @retval true: 成功, false: 失败
 */
bool Icm20608_SetAccelRange(Icm20608_Accel_Range_t range);

/**
 * @brief  读取温度
 * @param  temperature: 存储温度的指针(℃)
 * @retval true: 成功, false: 失败
 */
bool Icm20608_ReadTemperature(float *temperature);

/**
 * @brief  更新四元数（简单的互补滤波）
 * @param  data: 传感器数据
 * @param  quat: 四元数数据
 * @param  dt: 时间间隔(秒)
 * @retval None
 */
void Icm20608_UpdateQuaternion(Icm20608_Data_t *data, Icm20608_Quaternion_t *quat, float dt);

/**
 * @brief  将传感器数据格式化为字符串
 * @param  data: 传感器数据
 * @param  buffer: 字符串缓冲区
 * @param  buffer_size: 缓冲区大小
 * @retval 格式化的字符串长度
 */
uint16_t Icm20608_FormatDataString(Icm20608_Data_t *data, char *buffer, uint16_t buffer_size);

/**
 * @brief  将四元数数据格式化为字符串
 * @param  quat: 四元数数据
 * @param  buffer: 字符串缓冲区
 * @param  buffer_size: 缓冲区大小
 * @retval 格式化的字符串长度
 */
uint16_t Icm20608_FormatQuaternionString(Icm20608_Quaternion_t *quat, char *buffer, uint16_t buffer_size);

#ifdef __cplusplus
}
#endif

#endif /* __ICM20608_H__ */
