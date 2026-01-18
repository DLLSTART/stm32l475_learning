/**
  ******************************************************************************
  * @file           : icm20608.c
  * @brief          : ICM20608 六轴陀螺仪加速度计驱动实现
  * @author         : STM32L475VET6 项目组
  * @date           : 2026-01-17
  ******************************************************************************
  */

#include "icm20608.h"
#include "i2c.h"
#include <string.h>
#include <stdio.h>
#include <math.h>

/* 私有变量 ----------------------------------------------------------------*/
static Icm20608_Gyro_Range_t g_gyro_range = ICM20608_GYRO_RANGE_2000DPS;
static Icm20608_Accel_Range_t g_accel_range = ICM20608_ACCEL_RANGE_8G;

/* 私有函数声明 ------------------------------------------------------------*/
static bool Icm20608_WriteReg(uint8_t reg, uint8_t data);
static bool Icm20608_ReadReg(uint8_t reg, uint8_t *data);
static bool Icm20608_ReadMultiReg(uint8_t reg, uint8_t *data, uint16_t len);
static float Icm20608_GetGyroScale(void);
static float Icm20608_GetAccelScale(void);

/**
 * @brief  写ICM20608寄存器
 * @param  reg: 寄存器地址
 * @param  data: 写入的数据
 * @retval true: 成功, false: 失败
 */
static bool Icm20608_WriteReg(uint8_t reg, uint8_t data)
{
    HAL_StatusTypeDef status;
    status = HAL_I2C_Mem_Write(&hi2c3, ICM20608_I2C_ADDR, reg, 
                               I2C_MEMADD_SIZE_8BIT, &data, 1, 100);
    return (status == HAL_OK);
}

/**
 * @brief  读ICM20608寄存器
 * @param  reg: 寄存器地址
 * @param  data: 读取的数据指针
 * @retval true: 成功, false: 失败
 */
static bool Icm20608_ReadReg(uint8_t reg, uint8_t *data)
{
    HAL_StatusTypeDef status;
    status = HAL_I2C_Mem_Read(&hi2c3, ICM20608_I2C_ADDR, reg, 
                              I2C_MEMADD_SIZE_8BIT, data, 1, 100);
    return (status == HAL_OK);
}

/**
 * @brief  读ICM20608多个寄存器
 * @param  reg: 起始寄存器地址
 * @param  data: 读取的数据指针
 * @param  len: 读取的数据长度
 * @retval true: 成功, false: 失败
 */
static bool Icm20608_ReadMultiReg(uint8_t reg, uint8_t *data, uint16_t len)
{
    HAL_StatusTypeDef status;
    status = HAL_I2C_Mem_Read(&hi2c3, ICM20608_I2C_ADDR, reg, 
                              I2C_MEMADD_SIZE_8BIT, data, len, 100);
    return (status == HAL_OK);
}

/**
 * @brief  获取陀螺仪量程对应的缩放因子
 * @retval 缩放因子(LSB/(°/s))
 */
static float Icm20608_GetGyroScale(void)
{
    float scale = 0.0f;
    
    switch (g_gyro_range) {
        case ICM20608_GYRO_RANGE_250DPS:
            scale = 131.0f;      /* ±250°/s, 131 LSB/(°/s) */
            break;
        case ICM20608_GYRO_RANGE_500DPS:
            scale = 65.5f;       /* ±500°/s, 65.5 LSB/(°/s) */
            break;
        case ICM20608_GYRO_RANGE_1000DPS:
            scale = 32.8f;       /* ±1000°/s, 32.8 LSB/(°/s) */
            break;
        case ICM20608_GYRO_RANGE_2000DPS:
            scale = 16.4f;       /* ±2000°/s, 16.4 LSB/(°/s) */
            break;
    }
    
    return scale;
}

/**
 * @brief  获取加速度计量程对应的缩放因子
 * @retval 缩放因子(LSB/g)
 */
static float Icm20608_GetAccelScale(void)
{
    float scale = 0.0f;
    
    switch (g_accel_range) {
        case ICM20608_ACCEL_RANGE_2G:
            scale = 16384.0f;    /* ±2g, 16384 LSB/g */
            break;
        case ICM20608_ACCEL_RANGE_4G:
            scale = 8192.0f;     /* ±4g, 8192 LSB/g */
            break;
        case ICM20608_ACCEL_RANGE_8G:
            scale = 4096.0f;     /* ±8g, 4096 LSB/g */
            break;
        case ICM20608_ACCEL_RANGE_16G:
            scale = 2048.0f;     /* ±16g, 2048 LSB/g */
            break;
    }
    
    return scale;
}

/**
 * @brief  初始化ICM20608
 * @retval true: 成功, false: 失败
 */
bool Icm20608_Init(void)
{
    uint8_t device_id = 0;
    
    /* 等待传感器上电稳定 */
    HAL_Delay(50);
    
    /* 读取设备ID */
    if (!Icm20608_ReadId(&device_id)) {
        return false;
    }
    
    /* 验证设备ID */
    if (device_id != ICM20608_DEVICE_ID && device_id != ICM20608_DEVICE_ID_ALT) {
        return false;
    }
    
    /* 复位设备 */
    if (!Icm20608_WriteReg(ICM20608_REG_PWR_MGMT_1, 0x80)) {
        return false;
    }
    HAL_Delay(100);  /* 等待复位完成 */
    
    /* 唤醒设备，选择自动选择最佳时钟源 */
    if (!Icm20608_WriteReg(ICM20608_REG_PWR_MGMT_1, 0x01)) {
        return false;
    }
    HAL_Delay(10);
    
    /* 配置采样率分频器: 1kHz / (1 + 4) = 200Hz */
    if (!Icm20608_WriteReg(ICM20608_REG_SMPLRT_DIV, 0x04)) {
        return false;
    }
    
    /* 配置低通滤波器: DLPF_CFG = 3 (Gyro: 41Hz, Accel: 44.8Hz) */
    if (!Icm20608_WriteReg(ICM20608_REG_CONFIG, 0x03)) {
        return false;
    }
    
    /* 配置陀螺仪量程 */
    if (!Icm20608_SetGyroRange(g_gyro_range)) {
        return false;
    }
    
    /* 配置加速度计量程 */
    if (!Icm20608_SetAccelRange(g_accel_range)) {
        return false;
    }
    
    /* 使能所有轴 */
    if (!Icm20608_WriteReg(ICM20608_REG_PWR_MGMT_2, 0x00)) {
        return false;
    }
    
    HAL_Delay(10);
    
    return true;
}

/**
 * @brief  读取ICM20608设备ID
 * @param  device_id: 存储设备ID的指针
 * @retval true: 成功, false: 失败
 */
bool Icm20608_ReadId(uint8_t *device_id)
{
    return Icm20608_ReadReg(ICM20608_REG_WHO_AM_I, device_id);
}

/**
 * @brief  设置陀螺仪量程
 * @param  range: 陀螺仪量程
 * @retval true: 成功, false: 失败
 */
bool Icm20608_SetGyroRange(Icm20608_Gyro_Range_t range)
{
    g_gyro_range = range;
    return Icm20608_WriteReg(ICM20608_REG_GYRO_CONFIG, (uint8_t)range);
}

/**
 * @brief  设置加速度计量程
 * @param  range: 加速度计量程
 * @retval true: 成功, false: 失败
 */
bool Icm20608_SetAccelRange(Icm20608_Accel_Range_t range)
{
    g_accel_range = range;
    return Icm20608_WriteReg(ICM20608_REG_ACCEL_CONFIG, (uint8_t)range);
}

/**
 * @brief  读取原始传感器数据
 * @param  data: 存储数据的结构体指针
 * @retval true: 成功, false: 失败
 */
bool Icm20608_ReadRawData(Icm20608_Data_t *data)
{
    uint8_t buffer[14];
    
    /* 连续读取14个字节（加速度6字节 + 温度2字节 + 陀螺仪6字节） */
    if (!Icm20608_ReadMultiReg(ICM20608_REG_ACCEL_XOUT_H, buffer, 14)) {
        return false;
    }
    
    /* 解析数据（高字节在前） */
    data->accel_x_raw = (int16_t)((buffer[0] << 8) | buffer[1]);
    data->accel_y_raw = (int16_t)((buffer[2] << 8) | buffer[3]);
    data->accel_z_raw = (int16_t)((buffer[4] << 8) | buffer[5]);
    
    data->temp_raw = (int16_t)((buffer[6] << 8) | buffer[7]);
    
    data->gyro_x_raw = (int16_t)((buffer[8] << 8) | buffer[9]);
    data->gyro_y_raw = (int16_t)((buffer[10] << 8) | buffer[11]);
    data->gyro_z_raw = (int16_t)((buffer[12] << 8) | buffer[13]);
    
    return true;
}

/**
 * @brief  读取并转换传感器数据
 * @param  data: 存储数据的结构体指针
 * @retval true: 成功, false: 失败
 */
bool Icm20608_ReadData(Icm20608_Data_t *data)
{
    float gyro_scale;
    float accel_scale;
    
    /* 读取原始数据 */
    if (!Icm20608_ReadRawData(data)) {
        return false;
    }
    
    /* 获取缩放因子 */
    gyro_scale = Icm20608_GetGyroScale();
    accel_scale = Icm20608_GetAccelScale();
    
    /* 转换陀螺仪数据(°/s) */
    data->gyro_x = (float)data->gyro_x_raw / gyro_scale;
    data->gyro_y = (float)data->gyro_y_raw / gyro_scale;
    data->gyro_z = (float)data->gyro_z_raw / gyro_scale;
    
    /* 转换加速度计数据(g) -> (m/s²) */
    data->accel_x = ((float)data->accel_x_raw / accel_scale) * 9.8f;
    data->accel_y = ((float)data->accel_y_raw / accel_scale) * 9.8f;
    data->accel_z = ((float)data->accel_z_raw / accel_scale) * 9.8f;
    
    /* 转换温度数据(℃) */
    data->temperature = ((float)data->temp_raw / 326.8f) + 25.0f;
    
    return true;
}

/**
 * @brief  读取温度
 * @param  temperature: 存储温度的指针(℃)
 * @retval true: 成功, false: 失败
 */
bool Icm20608_ReadTemperature(float *temperature)
{
    uint8_t buffer[2];
    int16_t temp_raw;
    
    if (!Icm20608_ReadMultiReg(ICM20608_REG_TEMP_OUT_H, buffer, 2)) {
        return false;
    }
    
    temp_raw = (int16_t)((buffer[0] << 8) | buffer[1]);
    *temperature = ((float)temp_raw / 326.8f) + 25.0f;
    
    return true;
}

/**
 * @brief  更新四元数（简单的互补滤波）
 * @param  data: 传感器数据
 * @param  quat: 四元数数据
 * @param  dt: 时间间隔(秒)
 * @retval None
 */
void Icm20608_UpdateQuaternion(Icm20608_Data_t *data, Icm20608_Quaternion_t *quat, float dt)
{
    /* 陀螺仪数据转换为弧度/秒 */
    float gx = data->gyro_x * 0.0174533f;  /* °/s -> rad/s */
    float gy = data->gyro_y * 0.0174533f;
    float gz = data->gyro_z * 0.0174533f;
    
    /* 加速度计归一化 */
    float norm = sqrtf(data->accel_x * data->accel_x + 
                      data->accel_y * data->accel_y + 
                      data->accel_z * data->accel_z);
    
    float ax = data->accel_x / norm;
    float ay = data->accel_y / norm;
    float az = data->accel_z / norm;
    
    /* 四元数微分方程 */
    float q0_dot = 0.5f * (-quat->q1 * gx - quat->q2 * gy - quat->q3 * gz);
    float q1_dot = 0.5f * (quat->q0 * gx + quat->q2 * gz - quat->q3 * gy);
    float q2_dot = 0.5f * (quat->q0 * gy - quat->q1 * gz + quat->q3 * gx);
    float q3_dot = 0.5f * (quat->q0 * gz + quat->q1 * gy - quat->q2 * gx);
    
    /* 更新四元数 */
    quat->q0 += q0_dot * dt;
    quat->q1 += q1_dot * dt;
    quat->q2 += q2_dot * dt;
    quat->q3 += q3_dot * dt;
    
    /* 归一化四元数 */
    norm = sqrtf(quat->q0 * quat->q0 + quat->q1 * quat->q1 + 
                 quat->q2 * quat->q2 + quat->q3 * quat->q3);
    quat->q0 /= norm;
    quat->q1 /= norm;
    quat->q2 /= norm;
    quat->q3 /= norm;
    
    /* 计算欧拉角(°) */
    quat->roll = atan2f(2.0f * (quat->q0 * quat->q1 + quat->q2 * quat->q3),
                        1.0f - 2.0f * (quat->q1 * quat->q1 + quat->q2 * quat->q2)) * 57.29578f;
    
    quat->pitch = asinf(2.0f * (quat->q0 * quat->q2 - quat->q3 * quat->q1)) * 57.29578f;
    
    quat->yaw = atan2f(2.0f * (quat->q0 * quat->q3 + quat->q1 * quat->q2),
                       1.0f - 2.0f * (quat->q2 * quat->q2 + quat->q3 * quat->q3)) * 57.29578f;
}

/**
 * @brief  将传感器数据格式化为字符串
 * @param  data: 传感器数据
 * @param  buffer: 字符串缓冲区
 * @param  buffer_size: 缓冲区大小
 * @retval 格式化的字符串长度
 */
uint16_t Icm20608_FormatDataString(Icm20608_Data_t *data, char *buffer, uint16_t buffer_size)
{
    return snprintf(buffer, buffer_size,
        "Accel(m/s²): X=%.3f, Y=%.3f, Z=%.3f | "
        "Gyro(°/s): X=%.2f, Y=%.2f, Z=%.2f | "
        "Temp: %.1f°C\r\n",
        data->accel_x, data->accel_y, data->accel_z,
        data->gyro_x, data->gyro_y, data->gyro_z,
        data->temperature
    );
}

/**
 * @brief  将四元数数据格式化为字符串
 * @param  quat: 四元数数据
 * @param  buffer: 字符串缓冲区
 * @param  buffer_size: 缓冲区大小
 * @retval 格式化的字符串长度
 */
uint16_t Icm20608_FormatQuaternionString(Icm20608_Quaternion_t *quat, char *buffer, uint16_t buffer_size)
{
    return snprintf(buffer, buffer_size,
        "Quaternion: q0=%.4f, q1=%.4f, q2=%.4f, q3=%.4f | "
        "Euler(°): Roll=%.2f, Pitch=%.2f, Yaw=%.2f\r\n",
        quat->q0, quat->q1, quat->q2, quat->q3,
        quat->roll, quat->pitch, quat->yaw
    );
}
