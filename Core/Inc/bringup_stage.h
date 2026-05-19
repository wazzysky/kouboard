/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    bringup_stage.h
  * @brief   Stage-based bring-up entry points.
  ******************************************************************************
  */
/* USER CODE END Header */

#ifndef __BRINGUP_STAGE_H__
#define __BRINGUP_STAGE_H__

#ifdef __cplusplus
extern "C" {
#endif

typedef enum
{
  BRINGUP_STAGE0_GPIO_ONLY = 0,
  BRINGUP_STAGE1_CLOCK_GPIO,
  BRINGUP_STAGE2_PHY_RESET,
  BRINGUP_STAGE3_ETH_LWIP
} BringupStageId;

void BringupStage_RunSelected(void);

#ifdef __cplusplus
}
#endif

#endif /* __BRINGUP_STAGE_H__ */
