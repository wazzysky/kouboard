/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    bringup_stage.c
  * @brief   Independent bring-up stages for board verification.
  ******************************************************************************
  */
/* USER CODE END Header */

#include "bringup_stage.h"

#include "board_led.h"
#include "gpio.h"
#include "lwip.h"
#include "lwip/timeouts.h"
#include "soft_spi.h"

extern void SystemClock_Config(void);

static const BringupStageId kActiveBringupStage = BRINGUP_STAGE3_ETH_LWIP;
static void (* volatile lwip_timeout_ref)(void) = sys_check_timeouts;

static void Stage0_Run(void);
static void Stage1_Run(void);
static void Stage2_Run(void);
static void Stage3_Run(void);
static void LAN8720_Reset(void);
static void AuxLeds_Off(void);
static void Stage0_ShowAlternatingPair(uint8_t phase);
static void ShowPhyResetIndicator(void);
static void ShowStage3Checkpoint(uint8_t step);

void BringupStage_RunSelected(void)
{
  switch (kActiveBringupStage)
  {
    case BRINGUP_STAGE0_GPIO_ONLY:
      Stage0_Run();
      break;

    case BRINGUP_STAGE1_CLOCK_GPIO:
      Stage1_Run();
      break;

    case BRINGUP_STAGE2_PHY_RESET:
      Stage2_Run();
      break;

    case BRINGUP_STAGE3_ETH_LWIP:
      Stage3_Run();
      break;

    default:
      Error_Handler();
      break;
  }
}

static void Stage0_Run(void)
{
  uint32_t tick = 0U;
  uint8_t phase = 0U;

  MX_GPIO_Init();
  AuxLeds_Off();
  BoardLed_LinkDown();
  HAL_GPIO_WritePin(EXT_LED_GPIO_Port, EXT_LED_Pin, GPIO_PIN_RESET);

  while (1)
  {
    if ((HAL_GetTick() - tick) >= 500U)
    {
      tick = HAL_GetTick();
      Stage0_ShowAlternatingPair(phase);
      phase ^= 1U;
    }
  }
}

static void Stage1_Run(void)
{
  uint32_t tick = 0U;

  MX_GPIO_Init();
  AuxLeds_Off();
  BoardLed_LinkDown();
  HAL_GPIO_WritePin(EXT_LED_GPIO_Port, EXT_LED_Pin, GPIO_PIN_RESET);

  SystemClock_Config();

  while (1)
  {
    if ((HAL_GetTick() - tick) >= 500U)
    {
      tick = HAL_GetTick();
      BoardLed_Heartbeat();
    }
  }
}

static void Stage2_Run(void)
{
  uint32_t tick = 0U;

  MX_GPIO_Init();
  AuxLeds_Off();
  BoardLed_LinkDown();
  HAL_GPIO_WritePin(EXT_LED_GPIO_Port, EXT_LED_Pin, GPIO_PIN_RESET);

  SystemClock_Config();

  ShowPhyResetIndicator();
  LAN8720_Reset();
  BoardLed_LinkDown();
  HAL_Delay(300U);

  while (1)
  {
    if ((HAL_GetTick() - tick) >= 500U)
    {
      tick = HAL_GetTick();
      BoardLed_Heartbeat();
    }
  }
}

static void Stage3_Run(void)
{
  uint32_t tick = 0U;

  MX_GPIO_Init();
  AuxLeds_Off();
  BoardLed_LinkDown();
  HAL_GPIO_WritePin(EXT_LED_GPIO_Port, EXT_LED_Pin, GPIO_PIN_RESET);

  ShowStage3Checkpoint(0U);
  SystemClock_Config();

  ShowStage3Checkpoint(1U);
  ShowPhyResetIndicator();
  LAN8720_Reset();
  BoardLed_LinkDown();
  ShowStage3Checkpoint(2U);

  if (lwip_timeout_ref == 0)
  {
    Error_Handler();
  }

  ShowStage3Checkpoint(3U);
  MX_LWIP_Init();
  ShowStage3Checkpoint(4U);
  BoardLed_LinkDown();

  while (1)
  {
    MX_LWIP_Process();

    if ((HAL_GetTick() - tick) >= 500U)
    {
      tick = HAL_GetTick();
      BoardLed_Heartbeat();
    }
  }
}

static void LAN8720_Reset(void)
{
  HAL_GPIO_WritePin(ETH_NRST_GPIO_Port, ETH_NRST_Pin, GPIO_PIN_RESET);
  HAL_Delay(10U);
  HAL_GPIO_WritePin(ETH_NRST_GPIO_Port, ETH_NRST_Pin, GPIO_PIN_SET);
  HAL_Delay(100U);
}

static void AuxLeds_Off(void)
{
  HAL_GPIO_WritePin(AUX_LED1_GPIO_Port, AUX_LED1_Pin, GPIO_PIN_RESET);
  HAL_GPIO_WritePin(AUX_LED2_GPIO_Port, AUX_LED2_Pin, GPIO_PIN_RESET);
}

static void Stage0_ShowAlternatingPair(uint8_t phase)
{
  if (phase == 0U)
  {
    BoardLed_LinkUp();
    HAL_GPIO_WritePin(EXT_LED_GPIO_Port, EXT_LED_Pin, GPIO_PIN_RESET);
  }
  else
  {
    BoardLed_LinkDown();
    HAL_GPIO_WritePin(EXT_LED_GPIO_Port, EXT_LED_Pin, GPIO_PIN_SET);
  }
}

static void ShowPhyResetIndicator(void)
{
  uint8_t i;

  BoardLed_LinkDown();
  HAL_GPIO_WritePin(EXT_LED_GPIO_Port, EXT_LED_Pin, GPIO_PIN_RESET);

  for (i = 0U; i < 3U; i++)
  {
    BoardLed_LinkUp();
    HAL_Delay(200U);
    BoardLed_LinkDown();
    HAL_Delay(120U);
  }

  BoardLed_LinkUp();
  HAL_Delay(600U);
}

static void ShowStage3Checkpoint(uint8_t step)
{
  uint8_t i;

  BoardLed_LinkDown();
  HAL_GPIO_WritePin(EXT_LED_GPIO_Port, EXT_LED_Pin, GPIO_PIN_RESET);

  switch (step)
  {
    case 0U:
      HAL_GPIO_WritePin(EXT_LED_GPIO_Port, EXT_LED_Pin, GPIO_PIN_SET);
      HAL_Delay(800U);
      HAL_GPIO_WritePin(EXT_LED_GPIO_Port, EXT_LED_Pin, GPIO_PIN_RESET);
      HAL_Delay(180U);
      break;

    case 1U:
      for (i = 0U; i < 2U; i++)
      {
        HAL_GPIO_WritePin(EXT_LED_GPIO_Port, EXT_LED_Pin, GPIO_PIN_SET);
        HAL_Delay(220U);
        HAL_GPIO_WritePin(EXT_LED_GPIO_Port, EXT_LED_Pin, GPIO_PIN_RESET);
        HAL_Delay(140U);
      }
      break;

    case 2U:
      for (i = 0U; i < 2U; i++)
      {
        BoardLed_LinkUp();
        HAL_Delay(220U);
        BoardLed_LinkDown();
        HAL_Delay(140U);
      }
      break;

    case 3U:
      BoardLed_LinkUp();
      HAL_GPIO_WritePin(EXT_LED_GPIO_Port, EXT_LED_Pin, GPIO_PIN_SET);
      HAL_Delay(700U);
      BoardLed_LinkDown();
      HAL_GPIO_WritePin(EXT_LED_GPIO_Port, EXT_LED_Pin, GPIO_PIN_RESET);
      HAL_Delay(150U);
      break;

    case 4U:
      for (i = 0U; i < 3U; i++)
      {
        BoardLed_LinkUp();
        HAL_Delay(180U);
        BoardLed_LinkDown();
        HAL_Delay(120U);
      }
      break;

    case 5U:
      for (i = 0U; i < 3U; i++)
      {
        HAL_GPIO_WritePin(EXT_LED_GPIO_Port, EXT_LED_Pin, GPIO_PIN_SET);
        HAL_Delay(180U);
        HAL_GPIO_WritePin(EXT_LED_GPIO_Port, EXT_LED_Pin, GPIO_PIN_RESET);
        HAL_Delay(120U);
      }
      break;

    default:
      break;
  }
}
