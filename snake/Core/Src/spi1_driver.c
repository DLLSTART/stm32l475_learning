#include "spi1_driver.h"
#include "stm32l4xx_hal.h"

/*********************************************************************************
 * 文件说明: SPI1驱动实现，用于TF卡通信
 * 创建时间: 2026-01-18
 *********************************************************************************/

extern SPI_HandleTypeDef hspi1;

/**
 * @brief  SPI1驱动初始化（使用已有的MX_SPI1_Init）
 * @param  void
 * @return void
 */
void SPI1_Driver_Init(void)
{
    // SPI1已在MX_SPI1_Init中初始化
    // 这里只需要确保SPI1已使能
    __HAL_SPI_ENABLE(&hspi1);
    
    // 发送空数据启动
    SPI1_WriteByte(0xFF);
}

/**
 * @brief  SPI1速度设置函数
 * @param  spi_baud_rate_prescaler: SPI_BAUDRATEPRESCALER_2~SPI_BAUDRATEPRESCALER_256
 * @return void
 */
void SPI1_SetSpeed(uint8_t spi_baud_rate_prescaler)
{
    assert_param(IS_SPI_BAUDRATE_PRESCALER(spi_baud_rate_prescaler));
    __HAL_SPI_DISABLE(&hspi1);            // 关闭SPI
    hspi1.Instance->CR1 &= 0XFFC7;        // 位3-5清零，用来设置波特率
    hspi1.Instance->CR1 |= spi_baud_rate_prescaler; // 设置SPI速度
    __HAL_SPI_ENABLE(&hspi1);             // 使能SPI
}

/**
 * @brief  SPI1 读写一个字节
 * @param  tx_data: 要写入的字节
 * @return uint8_t: 读取到的字节
 */
uint8_t SPI1_ReadWriteByte(uint8_t tx_data)
{
    uint8_t rx_data;
    HAL_SPI_TransmitReceive(&hspi1, &tx_data, &rx_data, 1, 1000);
    return rx_data;
}

/**
 * @brief  SPI1 写入一个字节
 * @param  tx_data: 要写入的字节
 * @return uint8_t: 0:写入成功,其他:写入失败
 */
uint8_t SPI1_WriteByte(uint8_t tx_data)
{
    return HAL_SPI_Transmit(&hspi1, &tx_data, 1, 1000);
}
