/**
  ******************************************************************************
  * @file    stm32u3a6h_discovery_ranging.h
  * @brief   This file contains definitions for the ranging sensor BSP wrapper
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
#ifndef STM32U3A6H_DISCOVERY_RANGING_H
#define STM32U3A6H_DISCOVERY_RANGING_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32u3a6h_discovery_conf.h"
#include "stm32u3a6h_discovery_errno.h"
#include "stm32u3a6h_discovery_bus.h"
#include "vl53l8cx.h"
#include "ranging_sensor.h"

/** @addtogroup BSP
  * @{
  */

/** @addtogroup STM32U3A6H_DK
  * @{
  */

/** @defgroup STM32U3A6H_DK_RANGING_SENSOR STM32U3A6H-DK Ranging Sensor
  * @brief BSP wrapper for the VL53L8CX ranging sensor.
  * @{
  */

/* Ranging instances number */
#define RANGING_INSTANCES_NBR    1U

/* VL53L8CX board control and interrupt wiring. */
#define TOF_LPN_PIN                        GPIO_PIN_0
#define TOF_LPN_GPIO_PORT                  GPIOG
#define TOF_LPN_GPIO_CLK_ENABLE()          __HAL_RCC_GPIOG_CLK_ENABLE()
#define TOF_LPN_GPIO_CLK_DISABLE()         __HAL_RCC_GPIOG_CLK_DISABLE()
#define TOF_LPN_EXTI_IRQn                  EXTI0_IRQn
#define TOF_LPN_EXTI_LINE                  EXTI_LINE_0

#define TOF_INT_PIN                        GPIO_PIN_1
#define TOF_INT_GPIO_PORT                  GPIOG
#define TOF_INT_GPIO_CLK_ENABLE()          __HAL_RCC_GPIOG_CLK_ENABLE()
#define TOF_INT_GPIO_CLK_DISABLE()         __HAL_RCC_GPIOG_CLK_DISABLE()
#define TOF_INT_EXTI_IRQn                  EXTI1_IRQn
#define TOF_INT_EXTI_LINE                  EXTI_LINE_1

#define LSM_INT_PIN                        GPIO_PIN_6
#define LSM_INT_GPIO_PORT                  GPIOG
#define LSM_INT_GPIO_CLK_ENABLE()          __HAL_RCC_GPIOG_CLK_ENABLE()
#define LSM_INT_GPIO_CLK_DISABLE()         __HAL_RCC_GPIOG_CLK_DISABLE()
#define LSM_INT_EXTI_IRQn                  EXTI6_IRQn
#define LSM_INT_EXTI_LINE                  EXTI_LINE_6

/* Exported functions ------------------------------------------------------- */
/**
  * @brief  Initialize the ranging sensor instance.
  * @param  Instance Ranging instance index.
  * @retval BSP status.
  */
int32_t BSP_RANGING_Init(uint32_t Instance);

/**
  * @brief  De-initialize the ranging sensor instance.
  * @param  Instance Ranging instance index.
  * @retval BSP status.
  */
int32_t BSP_RANGING_DeInit(uint32_t Instance);

/**
  * @brief  Read the ranging sensor device identifier.
  * @param  Instance Ranging instance index.
  * @param  Id Pointer to the device identifier output.
  * @retval BSP status.
  */
int32_t BSP_RANGING_ReadID(uint32_t Instance, uint32_t *Id);

/**
  * @brief  Configure the ranging sensor profile.
  * @param  Instance Ranging instance index.
  * @param  Profile Pointer to the profile configuration.
  * @retval BSP status.
  */
int32_t BSP_RANGING_ConfigProfile(uint32_t Instance, VL53L8CX_ProfileConfig_t *Profile);

/**
  * @brief  Read the latest ranging results.
  * @param  Instance Ranging instance index.
  * @param  Result Pointer to the result structure.
  * @retval BSP status.
  */
int32_t BSP_RANGING_GetDistance(uint32_t Instance, VL53L8CX_Result_t *Result);

/**
  * @brief  Start ranging measurements.
  * @param  Instance Ranging instance index.
  * @param  Mode Sensor operating mode.
  * @retval BSP status.
  */
int32_t BSP_RANGING_Start(uint32_t Instance, uint32_t Mode);

/**
  * @brief  Stop ranging measurements.
  * @param  Instance Ranging instance index.
  * @retval BSP status.
  */
int32_t BSP_RANGING_Stop(uint32_t Instance);

/**
  * @}
  */

/**
  * @}
  */

/**
  * @}
  */

#ifdef __cplusplus
}
#endif

#endif /* STM32U3A6H_DISCOVERY_RANGING_H */

