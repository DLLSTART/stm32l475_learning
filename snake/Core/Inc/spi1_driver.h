#ifndef __SPI1_DRIVER_H
#define __SPI1_DRIVER_H

#include "sys.h"
#include "spi.h"

/*********************************************************************************
 * 文件说明: SPI1驱动，用于TF卡通信
 * 创建时间: 2026-01-18
 *********************************************************************************/

void SPI1_Driver_Init(void);
void SPI1_SetSpeed(uint8_t spi_baud_rate_prescaler);
uint8_t SPI1_ReadWriteByte(uint8_t tx_data);
uint8_t SPI1_WriteByte(uint8_t tx_data);

#endif /* __SPI1_DRIVER_H */
