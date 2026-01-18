/**
  ******************************************************************************
  * @file           : event_flags.h
  * @brief          : Event flags definitions for inter-task communication
  ******************************************************************************
  * @attention
  *
  * Event-driven model for LED and LCD control
  * 
  ******************************************************************************
  */

#ifndef __EVENT_FLAGS_H
#define __EVENT_FLAGS_H

#ifdef __cplusplus
extern "C" {
#endif

#include "cmsis_os.h"

/* Event Flags Group Handle */
extern osEventFlagsId_t system_event_flags;

/* ========== Event Flags Definitions ========== */

/* LED Control Events (Bits 0-7) */
#define EVENT_LED_TOGGLE        (1UL << 0)   /* Toggle LED state */
#define EVENT_LED_ON            (1UL << 1)   /* Turn LED on */
#define EVENT_LED_OFF           (1UL << 2)   /* Turn LED off */
#define EVENT_LED_BLINK_FAST    (1UL << 3)   /* Fast blink (100ms) */
#define EVENT_LED_BLINK_SLOW    (1UL << 4)   /* Slow blink (500ms) */

/* LCD Display Events (Bits 8-15) */
#define EVENT_LCD_UPDATE_ANGLE  (1UL << 8)   /* Update angle display */
#define EVENT_LCD_UPDATE_STATUS (1UL << 9)   /* Update status text */
#define EVENT_LCD_CLEAR         (1UL << 10)  /* Clear screen */
#define EVENT_LCD_REFRESH       (1UL << 11)  /* Full refresh */
#define EVENT_LCD_SHOW_MESSAGE  (1UL << 12)  /* Show message */

/* IMU Events (Bits 16-23) */
#define EVENT_IMU_DATA_READY    (1UL << 16)  /* IMU data ready */
#define EVENT_IMU_TILT_LEFT     (1UL << 17)  /* Tilt left detected */
#define EVENT_IMU_TILT_RIGHT    (1UL << 18)  /* Tilt right detected */
#define EVENT_IMU_TILT_FORWARD  (1UL << 19)  /* Tilt forward detected */
#define EVENT_IMU_TILT_BACKWARD (1UL << 20)  /* Tilt backward detected */
#define EVENT_IMU_LEVEL         (1UL << 21)  /* Level position */

/* System Events (Bits 24-31) */
#define EVENT_SYSTEM_ERROR      (1UL << 24)  /* System error */
#define EVENT_SYSTEM_WARNING    (1UL << 25)  /* System warning */
#define EVENT_SYSTEM_INFO       (1UL << 26)  /* System info */

/* Event Groups */
#define EVENT_LED_MASK          (0x000000FFUL)  /* All LED events */
#define EVENT_LCD_MASK          (0x0000FF00UL)  /* All LCD events */
#define EVENT_IMU_MASK          (0x00FF0000UL)  /* All IMU events */
#define EVENT_SYSTEM_MASK       (0xFF000000UL)  /* All system events */

/* ========== Shared Data Structures ========== */

/* IMU Data Structure (for sharing between tasks) */
typedef struct {
    float pitch;    /* Pitch angle (degrees) */
    float roll;     /* Roll angle (degrees) */
    float yaw;      /* Yaw angle (degrees) */
    uint32_t timestamp; /* Update timestamp */
} IMU_Angle_Data_t;

/* LCD Message Structure */
typedef struct {
    char message[64];   /* Message text */
    uint16_t x;         /* X position */
    uint16_t y;         /* Y position */
    uint16_t size;      /* Font size */
    uint16_t color;     /* Text color */
    uint16_t bg_color;  /* Background color */
} LCD_Message_t;

/* Shared data (protected by mutex or used carefully) */
extern IMU_Angle_Data_t shared_imu_data;
extern LCD_Message_t shared_lcd_message;

/* ========== Helper Functions ========== */

/**
  * @brief  Initialize event flags
  * @retval osStatus_t
  */
osStatus_t Event_Flags_Init(void);

/**
  * @brief  Trigger LED event
  * @param  event: LED event flag
  * @retval osStatus_t
  */
osStatus_t Trigger_LED_Event(uint32_t event);

/**
  * @brief  Trigger LCD event
  * @param  event: LCD event flag
  * @retval osStatus_t
  */
osStatus_t Trigger_LCD_Event(uint32_t event);

/**
  * @brief  Trigger IMU event
  * @param  event: IMU event flag
  * @retval osStatus_t
  */
osStatus_t Trigger_IMU_Event(uint32_t event);

/**
  * @brief  Update shared IMU data
  * @param  pitch: Pitch angle
  * @param  roll: Roll angle
  * @param  yaw: Yaw angle
  * @retval None
  */
void Update_Shared_IMU_Data(float pitch, float roll, float yaw);

#ifdef __cplusplus
}
#endif

#endif /* __EVENT_FLAGS_H */
