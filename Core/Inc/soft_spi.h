/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    soft_spi.h
  * @brief   Software SPI interface for the extension connector.
  ******************************************************************************
  */
/* USER CODE END Header */

#ifndef __SOFT_SPI_H__
#define __SOFT_SPI_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "main.h"

void SoftSPI_Init(void);
uint8_t SoftSPI_TransferByte(uint8_t tx);
void SoftSPI_Transfer(const uint8_t *tx, uint8_t *rx, uint16_t len);
void SoftSPI_CS_Low(void);
void SoftSPI_CS_High(void);
void SoftSPI_SelfTestOnce(void);

#ifdef __cplusplus
}
#endif

#endif /* __SOFT_SPI_H__ */
