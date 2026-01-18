/**
  ******************************************************************************
  * @file           : imu_task.c
  * @brief          : IMU data acquisition task implementation
  * @author         : STM32L475VET6 Project Team
  * @date           : 2026-01-18
  ******************************************************************************
  */

#include "imu_task.h"
#include "event_flags.h"  /* Event-driven model */
#include "icm20608.h"
#include "i2c.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>      /* 用于atan2f() */

/* Private variables */
static uint32_t g_sample_count = 0;

/* Tilt state enum */
typedef enum {
    TILT_STATE_LEVEL = 0,   /* 水平 */
    TILT_STATE_LEFT,        /* 左倾 */
    TILT_STATE_RIGHT        /* 右倾 */
} Tilt_State_e;

/**
 * @brief  IMU task initialization
 * @retval None
 */
void Imu_Task_Init(void)
{
    printf("[IMU Task] Initialization (Event-driven mode)\r\n");
    printf("[IMU Task] I2C3 initialized\r\n");
}

/**
 * @brief  IMU task entry function
 * @param  argument: Task parameter (unused)
 * @retval None
 */
void Imu_Task_Entry(void *argument)
{
    Icm20608_Data_t imu_data;
    /* 不再使用四元数，简化CPU占用 */
    bool init_result;
    uint8_t device_id = 0;
    HAL_StatusTypeDef i2c_status;
    uint8_t found_addr = 0;
    
    /* Initialize */
    Imu_Task_Init();
    
    /* Full I2C bus scan */
    printf("[IMU Task] ========================================\r\n");
    printf("[IMU Task] Starting I2C3 Bus Scan...\r\n");
    printf("[IMU Task] ========================================\r\n");
    
    for (uint8_t addr = 1; addr < 128; addr++)
    {
        i2c_status = HAL_I2C_IsDeviceReady(&hi2c3, addr << 1, 1, 10);
        if (i2c_status == HAL_OK)
        {
            printf("[IMU Task] Device found at 7-bit addr: 0x%02X (8-bit: 0x%02X)\r\n", 
                   addr, addr << 1);
            
            // Check if it might be ICM20608
            if (addr == 0x68 || addr == 0x69)
            {
                printf("[IMU Task] >>> This could be ICM20608! <<<\r\n");
                found_addr = addr << 1;
            }
        }
    }
    
    printf("[IMU Task] ========================================\r\n");
    printf("[IMU Task] I2C Bus Scan Complete\r\n");
    printf("[IMU Task] ========================================\r\n\r\n");
    
    if (found_addr == 0)
    {
        printf("[IMU Task] [CRITICAL] No I2C devices found on the bus!\r\n");
        printf("[IMU Task] Hardware checks:\r\n");
        printf("[IMU Task]   1. Verify PC0 (I2C3_SCL) connection\r\n");
        printf("[IMU Task]   2. Verify PC1 (I2C3_SDA) connection\r\n");
        printf("[IMU Task]   3. Check ICM20608 power supply (3.3V)\r\n");
        printf("[IMU Task]   4. Check pull-up resistors on SDA/SCL\r\n");
        printf("[IMU Task]   5. Verify ICM20608 is soldered on board\r\n\r\n");
    }
    else
    {
        printf("[IMU Task] Testing ICM20608 communication at 0x%02X...\r\n", found_addr);
    }
    
    /* Try reading device ID at found address */
    if (found_addr != 0)
    {
        i2c_status = HAL_I2C_Mem_Read(&hi2c3, found_addr, ICM20608_REG_WHO_AM_I, 
                                       I2C_MEMADD_SIZE_8BIT, &device_id, 1, 100);
        if (i2c_status == HAL_OK)
        {
            printf("[IMU Task] WHO_AM_I register read: 0x%02X (Expected: 0xAF or 0xAE)\r\n", device_id);
            if (device_id == ICM20608_DEVICE_ID || device_id == ICM20608_DEVICE_ID_ALT)
            {
                printf("[IMU Task] ICM20608 confirmed!\r\n\r\n");
            }
            else
            {
                printf("[IMU Task] [WARNING] Device ID mismatch - not ICM20608\r\n\r\n");
            }
        }
        else
        {
            printf("[IMU Task] [ERROR] Failed to read WHO_AM_I register (Error: %d)\r\n\r\n", i2c_status);
        }
    }
    
    /* Initialize ICM20608 */
    printf("[IMU Task] Initializing ICM20608...\r\n");
    init_result = Icm20608_Init();
    
    if (init_result)
    {
        printf("[IMU Task] ICM20608 initialization SUCCESS\r\n");
        printf("[IMU Task] Starting gyroscope data output...\r\n");
        printf("[IMU Task] Output format: Raw data (LSB) + Physical units\r\n");
        printf("[IMU Task] Sample rate: %d ms per sample\r\n\r\n", IMU_TASK_SAMPLE_PERIOD_MS);
    }
    else
    {
        printf("[IMU Task] ICM20608 initialization FAILED\r\n");
        printf("[IMU Task] Please check I2C connection and sensor power\r\n\r\n");
    }
    
    /* Infinite loop */
    for(;;)
    {
        /* Read ICM20608 all data */
        bool read_success = Icm20608_ReadData(&imu_data);
        
        if (!read_success)
        {
            printf("[IMU #%lu] [ERROR] Failed to read sensor data! I2C communication error.\r\n\r\n", g_sample_count);
            g_sample_count++;
            osDelay(IMU_TASK_SAMPLE_PERIOD_MS);
            continue;
        }
        
        /* Debug: Print raw sensor data every 20 samples (2 seconds) to reduce serial overhead */
        if (g_sample_count % 20 == 0) {
            printf("\r\n[IMU DEBUG #%lu] ========== Raw Sensor Data ==========\r\n", g_sample_count);
            printf("[IMU DEBUG] Accel Raw: X=%6d Y=%6d Z=%6d\r\n", 
                   imu_data.accel_x_raw, imu_data.accel_y_raw, imu_data.accel_z_raw);
            printf("[IMU DEBUG] Gyro  Raw: X=%6d Y=%6d Z=%6d\r\n", 
                   imu_data.gyro_x_raw, imu_data.gyro_y_raw, imu_data.gyro_z_raw);
            
            int ax_int = (int)(imu_data.accel_x * 1000);
            int ay_int = (int)(imu_data.accel_y * 1000);
            int az_int = (int)(imu_data.accel_z * 1000);
            int gx_int = (int)(imu_data.gyro_x * 100);
            int gy_int = (int)(imu_data.gyro_y * 100);
            int gz_int = (int)(imu_data.gyro_z * 100);
            
            printf("[IMU DEBUG] Accel: X=%+d.%03d Y=%+d.%03d Z=%+d.%03d m/s^2\r\n",
                   ax_int/1000, abs(ax_int)%1000,
                   ay_int/1000, abs(ay_int)%1000,
                   az_int/1000, abs(az_int)%1000);
            printf("[IMU DEBUG] Gyro:  X=%+d.%02d Y=%+d.%02d Z=%+d.%02d deg/s\r\n",
                   gx_int/100, abs(gx_int)%100,
                   gy_int/100, abs(gy_int)%100,
                   gz_int/100, abs(gz_int)%100);
        }
        
        /* ========== 简化倾斜检测：直接用加速度计计算角度 ========== */
        static Tilt_State_e last_state = TILT_STATE_LEVEL;
        Tilt_State_e current_state;
        
        /* 计算Pitch, Roll, Yaw角度 */
        float roll_angle = atan2f(imu_data.accel_y, imu_data.accel_z) * 57.2958f;
        float pitch_angle = atan2f(-imu_data.accel_x, sqrtf(imu_data.accel_y * imu_data.accel_y + imu_data.accel_z * imu_data.accel_z)) * 57.2958f;
        float yaw_angle = 0.0f;  // 加速度计无法测量Yaw，需要陀螺仪积分或磁力计
        
        /* 更新共享IMU数据 */
        Update_Shared_IMU_Data(pitch_angle, roll_angle, yaw_angle);
        
        /* Simplified tilt detection */
        if (roll_angle < -TILT_THRESHOLD_LEFT) {
            current_state = TILT_STATE_LEFT;
        } else if (roll_angle > TILT_THRESHOLD_RIGHT) {
            current_state = TILT_STATE_RIGHT;
        } else {
            current_state = TILT_STATE_LEVEL;
        }
        
        /* 触发事件：根据倾斜状态控制LED（只在状态改变时） */
        if (current_state != last_state) {
            printf("[IMU Task] State Change: ");
            switch (current_state) {
                case TILT_STATE_LEVEL:
                    /* 水平状态 - 蓝灯常亮 */
                    printf("Roll=%.1f° → [LEVEL] ", roll_angle);
                    Trigger_LED_Event(EVENT_LED_BLINK_SLOW);  // 事件名保持不变，但LED任务会常亮
                    Trigger_IMU_Event(EVENT_IMU_LEVEL);
                    printf("Event: LED Blue Constant\r\n");
                    break;
                case TILT_STATE_LEFT:
                    /* 左倾 - 绿灯常亮 */
                    printf("Roll=%.1f° → [LEFT] ", roll_angle);
                    Trigger_LED_Event(EVENT_LED_ON);
                    Trigger_IMU_Event(EVENT_IMU_TILT_LEFT);
                    printf("Event: LED Green Constant\r\n");
                    break;
                case TILT_STATE_RIGHT:
                    /* 右倾 - 红灯快闪 */
                    printf("Roll=%.1f° → [RIGHT] ", roll_angle);
                    Trigger_LED_Event(EVENT_LED_BLINK_FAST);
                    Trigger_IMU_Event(EVENT_IMU_TILT_RIGHT);
                    printf("Event: LED Red Blink\r\n");
                    break;
            }
            last_state = current_state;
        }
        
        /* ========== 触发LCD更新事件 (每5次采样) ========== */
        static uint32_t lcd_update_counter = 0;
        lcd_update_counter++;
        if (lcd_update_counter >= 5) {  // 每500ms更新一次LCD
            lcd_update_counter = 0;
            Trigger_LCD_Event(EVENT_LCD_UPDATE_ANGLE);
        }
        
        g_sample_count++;
        
        /* IMU log is now disabled - only state change logs are printed above */
        
        #if 0  /* Detailed IMU data printing - temporarily disabled for LCD debug */
        /* ========== Detailed Sensor Data Output (Disabled) ========== */
        printf("[IMU #%lu] ========== Sensor Data ==========\r\n", g_sample_count);
        
        /* Accelerometer data (Raw LSB values) */
        printf("[IMU #%lu] Accel Raw:  X=%6d  Y=%6d  Z=%6d LSB\r\n",
               g_sample_count,
               imu_data.accel_x_raw, imu_data.accel_y_raw, imu_data.accel_z_raw);
        
        /* Gyroscope data (Raw LSB values) */
        printf("[IMU #%lu] Gyro  Raw:  X=%6d  Y=%6d  Z=%6d LSB\r\n",
               g_sample_count,
               imu_data.gyro_x_raw, imu_data.gyro_y_raw, imu_data.gyro_z_raw);
        
        /* Temperature data (Raw LSB values) */
        printf("[IMU #%lu] Temp  Raw:  %6d LSB\r\n",
               g_sample_count,
               imu_data.temp_raw);
        
        /* Print physical units (already converted) */
        int accel_x_int = (int)(imu_data.accel_x * 1000);
        int accel_y_int = (int)(imu_data.accel_y * 1000);
        int accel_z_int = (int)(imu_data.accel_z * 1000);
        printf("[IMU #%lu] Accel Unit: X=%+d.%03d  Y=%+d.%03d  Z=%+d.%03d m/s^2\r\n",
               g_sample_count,
               accel_x_int/1000, abs(accel_x_int)%1000,
               accel_y_int/1000, abs(accel_y_int)%1000,
               accel_z_int/1000, abs(accel_z_int)%1000);
        
        int gyro_x_int = (int)(imu_data.gyro_x * 100);
        int gyro_y_int = (int)(imu_data.gyro_y * 100);
        int gyro_z_int = (int)(imu_data.gyro_z * 100);
        printf("[IMU #%lu] Gyro  Unit: X=%+d.%02d Y=%+d.%02d Z=%+d.%02d deg/s\r\n",
               g_sample_count,
               gyro_x_int/100, abs(gyro_x_int)%100,
               gyro_y_int/100, abs(gyro_y_int)%100,
               gyro_z_int/100, abs(gyro_z_int)%100);
        
        int temp_int = (int)(imu_data.temperature * 100);
        printf("[IMU #%lu] Temp  Unit: %+d.%02d Celsius\r\n",
               g_sample_count,
               temp_int/100, abs(temp_int)%100);
        
        /* Print quaternion */
        int q0_int = (int)(quaternion.q0 * 10000);
        int q1_int = (int)(quaternion.q1 * 10000);
        int q2_int = (int)(quaternion.q2 * 10000);
        int q3_int = (int)(quaternion.q3 * 10000);
        printf("[IMU #%lu] Quaternion: q0=%+d.%04d q1=%+d.%04d q2=%+d.%04d q3=%+d.%04d\r\n",
               g_sample_count,
               q0_int/10000, abs(q0_int)%10000,
               q1_int/10000, abs(q1_int)%10000,
               q2_int/10000, abs(q2_int)%10000,
               q3_int/10000, abs(q3_int)%10000);
        
        /* Print Euler angles */
        int roll_int = (int)(quaternion.roll * 100);
        int pitch_int = (int)(quaternion.pitch * 100);
        int yaw_int = (int)(quaternion.yaw * 100);
        printf("[IMU #%lu] Euler Angles: Roll=%+d.%02d Pitch=%+d.%02d Yaw=%+d.%02d deg\r\n",
               g_sample_count,
               roll_int/100, abs(roll_int)%100,
               pitch_int/100, abs(pitch_int)%100,
               yaw_int/100, abs(yaw_int)%100);
        
        printf("[IMU #%lu] ====================================\r\n\r\n", g_sample_count);
        #endif  /* End of detailed IMU data printing */
        
        /* Delay */
        osDelay(IMU_TASK_SAMPLE_PERIOD_MS);
    }
}