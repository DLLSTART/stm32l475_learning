/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : lcd.h
  * @brief          : LCD ST7789 driver header file
  ******************************************************************************
  */
/* USER CODE END Header */

#ifndef __LCD_H__
#define __LCD_H__

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "spi.h"
#include <stdint.h>
#include <stdbool.h>

/* LCD GPIO 引脚定义 */
#define LCD_CS_PORT     GPIOD
#define LCD_CS_PIN      GPIO_PIN_7

#define LCD_DC_PORT     GPIOB
#define LCD_DC_PIN      GPIO_PIN_4

#define LCD_RST_PORT    GPIOB
#define LCD_RST_PIN     GPIO_PIN_6

#define LCD_PWR_PORT    GPIOB
#define LCD_PWR_PIN     GPIO_PIN_7

/* LCD 控制宏 */
#define LCD_CS_LOW()    HAL_GPIO_WritePin(LCD_CS_PORT, LCD_CS_PIN, GPIO_PIN_RESET)
#define LCD_CS_HIGH()   HAL_GPIO_WritePin(LCD_CS_PORT, LCD_CS_PIN, GPIO_PIN_SET)

#define LCD_DC_LOW()    HAL_GPIO_WritePin(LCD_DC_PORT, LCD_DC_PIN, GPIO_PIN_RESET)
#define LCD_DC_HIGH()   HAL_GPIO_WritePin(LCD_DC_PORT, LCD_DC_PIN, GPIO_PIN_SET)

#define LCD_RST_LOW()   HAL_GPIO_WritePin(LCD_RST_PORT, LCD_RST_PIN, GPIO_PIN_RESET)
#define LCD_RST_HIGH()  HAL_GPIO_WritePin(LCD_RST_PORT, LCD_RST_PIN, GPIO_PIN_SET)

#define LCD_PWR_ON()    HAL_GPIO_WritePin(LCD_PWR_PORT, LCD_PWR_PIN, GPIO_PIN_SET)
#define LCD_PWR_OFF()   HAL_GPIO_WritePin(LCD_PWR_PORT, LCD_PWR_PIN, GPIO_PIN_RESET)

/* LCD 参数 */
#define LCD_WIDTH       240
#define LCD_HEIGHT      320

/* 颜色定义 RGB565 */
#define WHITE           0xFFFF
#define BLACK           0x0000
#define BLUE            0x001F
#define BRED            0XF81F
#define GRED            0XFFE0
#define GBLUE           0X07FF
#define RED             0xF800
#define MAGENTA         0xF81F
#define GREEN           0x07E0
#define CYAN            0x7FFF
#define YELLOW          0xFFE0
#define BROWN           0XBC40
#define BRRED           0XFC07
#define GRAY            0X8430
#define DARKBLUE        0X01CF
#define LIGHTBLUE       0X7D7C
#define GRAYBLUE        0X5458
#define LIGHTGREEN      0X841F
#define LGRAY           0XC618
#define LGRAYBLUE       0XA651
#define LBBLUE          0X2B12

/* LCD 方向定义 */
#define LCD_DIRECTION_0     0  // 竖屏
#define LCD_DIRECTION_90    1  // 横屏
#define LCD_DIRECTION_180   2
#define LCD_DIRECTION_270   3

/* 函数声明 */
void LCD_Init(void);
void LCD_Clear(uint16_t color);
void LCD_Fill(uint16_t x_start, uint16_t y_start, uint16_t x_end, uint16_t y_end, uint16_t color);
void LCD_DrawPoint(uint16_t x, uint16_t y, uint16_t color);
void LCD_DrawLine(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2, uint16_t color);
void LCD_DrawRectangle(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2, uint16_t color);
void LCD_DrawCircle(uint16_t x0, uint16_t y0, uint8_t r, uint16_t color);

void LCD_ShowChar(uint16_t x, uint16_t y, char chr, uint8_t size, uint16_t color, uint16_t back_color);
void LCD_ShowString(uint16_t x, uint16_t y, const char *str, uint8_t size, uint16_t color, uint16_t back_color);
void LCD_ShowNum(uint16_t x, uint16_t y, uint32_t num, uint8_t len, uint8_t size, uint16_t color, uint16_t back_color);
void LCD_ShowFloat(uint16_t x, uint16_t y, float num, uint8_t int_len, uint8_t frac_len, uint8_t size, uint16_t color, uint16_t back_color);

void LCD_SetDirection(uint8_t direction);
void LCD_SetBacklight(uint8_t brightness);  // 0-100

#ifdef __cplusplus
}
#endif

#endif /* __LCD_H__ */
