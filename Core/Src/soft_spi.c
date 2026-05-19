/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    soft_spi.c
  * @brief   Mode 0 software SPI for PA4/PA5/PA6/PB10 extension pins.
  ******************************************************************************
  */
/* USER CODE END Header */

#include "soft_spi.h"

static void SoftSPI_Delay(void)
{
  volatile uint32_t delay = 20;
  while (delay-- != 0U)
  {
    __NOP();
  }
}

void SoftSPI_Init(void)
{
  SoftSPI_CS_High();
  HAL_GPIO_WritePin(EXT_CLK_GPIO_Port, EXT_CLK_Pin, GPIO_PIN_RESET);
  HAL_GPIO_WritePin(EXT_MOSI_GPIO_Port, EXT_MOSI_Pin, GPIO_PIN_RESET);
}

void SoftSPI_CS_Low(void)
{
  HAL_GPIO_WritePin(EXT_NSS_GPIO_Port, EXT_NSS_Pin, GPIO_PIN_RESET);
}

void SoftSPI_CS_High(void)
{
  HAL_GPIO_WritePin(EXT_NSS_GPIO_Port, EXT_NSS_Pin, GPIO_PIN_SET);
}

uint8_t SoftSPI_TransferByte(uint8_t tx)
{
  uint8_t rx = 0;
  uint8_t mask;

  for (mask = 0x80U; mask != 0U; mask >>= 1)
  {
    HAL_GPIO_WritePin(EXT_MOSI_GPIO_Port, EXT_MOSI_Pin,
                      ((tx & mask) != 0U) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    SoftSPI_Delay();

    HAL_GPIO_WritePin(EXT_CLK_GPIO_Port, EXT_CLK_Pin, GPIO_PIN_SET);
    SoftSPI_Delay();

    if (HAL_GPIO_ReadPin(EXT_MISO_GPIO_Port, EXT_MISO_Pin) == GPIO_PIN_SET)
    {
      rx |= mask;
    }

    HAL_GPIO_WritePin(EXT_CLK_GPIO_Port, EXT_CLK_Pin, GPIO_PIN_RESET);
    SoftSPI_Delay();
  }

  return rx;
}

void SoftSPI_Transfer(const uint8_t *tx, uint8_t *rx, uint16_t len)
{
  uint16_t i;

  for (i = 0; i < len; i++)
  {
    uint8_t tx_byte = (tx != NULL) ? tx[i] : 0xFFU;
    uint8_t rx_byte = SoftSPI_TransferByte(tx_byte);

    if (rx != NULL)
    {
      rx[i] = rx_byte;
    }
  }
}

void SoftSPI_SelfTestOnce(void)
{
  uint8_t tx = 0xA5U;
  uint8_t rx;

  SoftSPI_CS_Low();
  rx = SoftSPI_TransferByte(tx);
  SoftSPI_CS_High();

  (void)rx;
}
