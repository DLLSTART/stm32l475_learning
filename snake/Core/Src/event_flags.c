/**
  ******************************************************************************
  * @file           : event_flags.c
  * @brief          : Event flags implementation
  ******************************************************************************
  */

#include "event_flags.h"
#include <stdio.h>
#include <string.h>

/* Event Flags Group Handle */
osEventFlagsId_t system_event_flags = NULL;

/* Shared Data */
IMU_Angle_Data_t shared_imu_data = {0};
LCD_Message_t shared_lcd_message = {0};

/**
  * @brief  Initialize event flags
  * @retval osStatus_t
  */
osStatus_t Event_Flags_Init(void)
{
    /* Create event flags group */
    system_event_flags = osEventFlagsNew(NULL);
    
    if (system_event_flags == NULL) {
        printf("[Event] ERROR: Failed to create event flags group!\r\n");
        return osError;
    }
    
    printf("[Event] Event flags initialized successfully\r\n");
    return osOK;
}

/**
  * @brief  Trigger LED event
  * @param  event: LED event flag
  * @retval osStatus_t
  */
osStatus_t Trigger_LED_Event(uint32_t event)
{
    if (system_event_flags == NULL) {
        return osError;
    }
    
    uint32_t flags = osEventFlagsSet(system_event_flags, event);
    if ((flags & 0x80000000U) != 0) {
        return osError;
    }
    
    return osOK;
}

/**
  * @brief  Trigger LCD event
  * @param  event: LCD event flag
  * @retval osStatus_t
  */
osStatus_t Trigger_LCD_Event(uint32_t event)
{
    if (system_event_flags == NULL) {
        return osError;
    }
    
    uint32_t flags = osEventFlagsSet(system_event_flags, event);
    if ((flags & 0x80000000U) != 0) {
        return osError;
    }
    
    return osOK;
}

/**
  * @brief  Trigger IMU event
  * @param  event: IMU event flag
  * @retval osStatus_t
  */
osStatus_t Trigger_IMU_Event(uint32_t event)
{
    if (system_event_flags == NULL) {
        return osError;
    }
    
    uint32_t flags = osEventFlagsSet(system_event_flags, event);
    if ((flags & 0x80000000U) != 0) {
        return osError;
    }
    
    return osOK;
}

/**
  * @brief  Update shared IMU data
  * @param  pitch: Pitch angle
  * @param  roll: Roll angle
  * @param  yaw: Yaw angle
  * @retval None
  */
void Update_Shared_IMU_Data(float pitch, float roll, float yaw)
{
    shared_imu_data.pitch = pitch;
    shared_imu_data.roll = roll;
    shared_imu_data.yaw = yaw;
    shared_imu_data.timestamp = osKernelGetTickCount();
}
