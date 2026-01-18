/**
  ******************************************************************************
  * @file           : lcd_task.c
  * @brief          : LCD display task implementation (Event-driven)
  ******************************************************************************
  * @attention
  *
  * This task waits for LCD events and updates the display accordingly
  * 
  ******************************************************************************
  */

#include "lcd_task.h"
#include "event_flags.h"
#include "lcd.h"
#include <stdio.h>
#include <string.h>

/* Private variables */
static uint32_t lcd_update_counter = 0;

/* Private function prototypes */
static void LCD_Display_Angle(float pitch, float roll, float yaw);
static void LCD_Display_Status(const char *status);
static void LCD_Display_Message(LCD_Message_t *msg);

/**
  * @brief  LCD task initialization
  * @retval None
  */
void LCD_Task_Init(void)
{
    printf("[LCD Task] Initializing LCD display...\r\n");
    
    /* Initialize LCD hardware first */
    LCD_Init();
    
    /* Clear screen */
    LCD_Clear(BLACK);
    
    /* Display header */
    LCD_ShowString(50, 10, "IMU Monitor", 16, CYAN, BLACK);
    LCD_ShowString(20, 30, "Event-Driven Model", 12, GREEN, BLACK);
    
    /* Display labels */
    LCD_ShowString(10, 60, "Pitch:", 16, YELLOW, BLACK);
    LCD_ShowString(10, 85, "Roll: ", 16, YELLOW, BLACK);
    LCD_ShowString(10, 110, "Yaw:  ", 16, YELLOW, BLACK);
    
    /* Display status */
    LCD_ShowString(10, 140, "Status: Waiting...", 12, WHITE, BLACK);
    
    printf("[LCD Task] LCD initialized\r\n");
}

/**
  * @brief  LCD task entry function
  * @param  argument: Not used
  * @retval None
  */
void LCD_Task_Entry(void *argument)
{
    uint32_t flags;
    
    /* Initialize LCD display */
    LCD_Task_Init();
    
    printf("[LCD Task] Started, waiting for events...\r\n");
    
    /* Infinite loop */
    for(;;)
    {
        /* Wait for LCD events (timeout: 1000ms) */
        flags = osEventFlagsWait(
            system_event_flags,
            EVENT_LCD_MASK,         /* Wait for any LCD event */
            osFlagsWaitAny,         /* Any flag will trigger */
            1000                    /* 1 second timeout */
        );
        
        /* Check for timeout */
        if ((flags & 0x80000000U) != 0) {
            /* Timeout - no events, continue waiting */
            continue;
        }
        
        /* Process LCD events */
        if (flags & EVENT_LCD_UPDATE_ANGLE) {
            /* Update angle display */
            LCD_Display_Angle(
                shared_imu_data.pitch,
                shared_imu_data.roll,
                shared_imu_data.yaw
            );
            lcd_update_counter++;
        }
        
        if (flags & EVENT_LCD_UPDATE_STATUS) {
            /* Update status display */
            LCD_Display_Status("Running");
        }
        
        if (flags & EVENT_LCD_CLEAR) {
            /* Clear screen */
            LCD_Clear(BLACK);
        }
        
        if (flags & EVENT_LCD_REFRESH) {
            /* Full refresh */
            LCD_Task_Init();
        }
        
        if (flags & EVENT_LCD_SHOW_MESSAGE) {
            /* Show custom message */
            LCD_Display_Message(&shared_lcd_message);
        }
    }
}

/**
  * @brief  Display angle values on LCD
  * @param  pitch: Pitch angle
  * @param  roll: Roll angle
  * @param  yaw: Yaw angle
  * @retval None
  */
static void LCD_Display_Angle(float pitch, float roll, float yaw)
{
    char buffer[32];
    
    /* Display pitch */
    snprintf(buffer, sizeof(buffer), "%6.2f deg  ", pitch);
    LCD_ShowString(70, 60, buffer, 16, WHITE, BLACK);
    
    /* Display roll */
    snprintf(buffer, sizeof(buffer), "%6.2f deg  ", roll);
    LCD_ShowString(70, 85, buffer, 16, WHITE, BLACK);
    
    /* Display yaw */
    snprintf(buffer, sizeof(buffer), "%6.2f deg  ", yaw);
    LCD_ShowString(70, 110, buffer, 16, WHITE, BLACK);
    
    /* Display update counter */
    snprintf(buffer, sizeof(buffer), "Updates: %lu  ", (unsigned long)lcd_update_counter);
    LCD_ShowString(10, 165, buffer, 12, GRAY, BLACK);
}

/**
  * @brief  Display status text on LCD
  * @param  status: Status text
  * @retval None
  */
static void LCD_Display_Status(const char *status)
{
    char buffer[64];
    snprintf(buffer, sizeof(buffer), "Status: %-20s", status);
    LCD_ShowString(10, 140, buffer, 12, WHITE, BLACK);
}

/**
  * @brief  Display custom message on LCD
  * @param  msg: Message structure
  * @retval None
  */
static void LCD_Display_Message(LCD_Message_t *msg)
{
    if (msg == NULL) {
        return;
    }
    
    LCD_ShowString(msg->x, msg->y, msg->message, msg->size, msg->color, msg->bg_color);
}
