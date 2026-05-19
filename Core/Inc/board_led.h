/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    board_led.h
  * @brief   Board LED helper functions for bring-up stages.
  ******************************************************************************
  */
/* USER CODE END Header */

#ifndef __BOARD_LED_H__
#define __BOARD_LED_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "main.h"

void BoardLed_Heartbeat(void);
void BoardLed_LinkUp(void);
void BoardLed_LinkDown(void);
void BoardLed_ErrorBlink(void);

#ifdef __cplusplus
}
#endif

#endif /* __BOARD_LED_H__ */
