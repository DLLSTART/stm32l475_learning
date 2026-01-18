/**
  ******************************************************************************
  * @file           : lcd_task.h
  * @brief          : LCD display task header
  ******************************************************************************
  * @attention
  *
  * Event-driven LCD display task
  * 
  ******************************************************************************
  */

#ifndef __LCD_TASK_H
#define __LCD_TASK_H

#ifdef __cplusplus
extern "C" {
#endif

#include "cmsis_os.h"

/* Task entry function */
void LCD_Task_Entry(void *argument);

/* Task initialization function */
void LCD_Task_Init(void);

#ifdef __cplusplus
}
#endif

#endif /* __LCD_TASK_H */
