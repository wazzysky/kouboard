/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    board_led.c
  * @brief   Board LED helper functions for bring-up stages.
  ******************************************************************************
  */
/* USER CODE END Header */

#include "board_led.h"

static void BoardLed_ExtOff(void)
{
  HAL_GPIO_WritePin(EXT_LED_GPIO_Port, EXT_LED_Pin, GPIO_PIN_RESET);
}

void BoardLed_Heartbeat(void)
{
  HAL_GPIO_TogglePin(EXT_LED_GPIO_Port, EXT_LED_Pin);
}

void BoardLed_LinkUp(void)
{
  HAL_GPIO_WritePin(ETH_LED_GPIO_Port, ETH_LED_Pin, GPIO_PIN_SET);
}

void BoardLed_LinkDown(void)
{
  HAL_GPIO_WritePin(ETH_LED_GPIO_Port, ETH_LED_Pin, GPIO_PIN_RESET);
}

void BoardLed_ErrorBlink(void)
{
  BoardLed_ExtOff();
  HAL_GPIO_TogglePin(ETH_LED_GPIO_Port, ETH_LED_Pin);
  HAL_Delay(120);
}
