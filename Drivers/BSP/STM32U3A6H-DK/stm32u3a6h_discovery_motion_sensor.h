/**
  ******************************************************************************
  * @file    stm32u3a6h_discovery_motion_sensor.h
  * @brief   This file contains definitions for the LSM6DSV16X motion sensor BSP
  *          wrapper.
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
#ifndef STM32U3A6H_DISCOVERY_MOTION_SENSOR_H
#define STM32U3A6H_DISCOVERY_MOTION_SENSOR_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32u3a6h_discovery_conf.h"
#include "stm32u3a6h_discovery_errno.h"
#include "stm32u3a6h_discovery_bus.h"
#include "motion_sensor.h"
#include "lsm6dsv16x.h"

/** @addtogroup BSP
  * @{
  */

/** @addtogroup STM32U3A6H_DK
  * @{
  */

/** @defgroup STM32U3A6H_DK_MOTION_SENSOR STM32U3A6H-DK Motion Sensor
  * @brief BSP wrapper for the LSM6DSV16X motion sensor.
  * @{
  */

/* Motion sensor instances number */
#define MOTION_SENSOR_INSTANCES_NBR                 1U

/* Motion sensor function bitmasks */
#define MOTION_SENSOR_FUNCTION_ACCELERO             0x01U
#define MOTION_SENSOR_FUNCTION_GYRO                 0x02U

/* Select the board bus used by the LSM6DSV16X wrapper. I3C1 is the board
   default; override the selector from project configuration if needed. */
#define STM32U3A6H_DK_LSM6DSV16X_BUS_I2C3           3U
#define STM32U3A6H_DK_LSM6DSV16X_BUS_I3C1           4U

#ifndef STM32U3A6H_DK_LSM6DSV16X_BUS
#define STM32U3A6H_DK_LSM6DSV16X_BUS                STM32U3A6H_DK_LSM6DSV16X_BUS_I3C1
#endif /* STM32U3A6H_DK_LSM6DSV16X_BUS */

#ifndef STM32U3A6H_DK_LSM6DSV16X_I2C_ADDRESS
#define STM32U3A6H_DK_LSM6DSV16X_I2C_ADDRESS        LSM6DSV16X_I2C_ADD_H
#endif /* STM32U3A6H_DK_LSM6DSV16X_I2C_ADDRESS */

typedef LSM6DSV16X_Axes_t BSP_MOTION_SENSOR_Axes_t;
typedef LSM6DSV16X_AxesRaw_t BSP_MOTION_SENSOR_AxesRaw_t;
typedef LSM6DSV16X_Capabilities_t BSP_MOTION_SENSOR_Capabilities_t;

/* Exported functions --------------------------------------------------------*/
/**
  * @brief  Initialize the motion sensor instance.
  * @param  Instance Motion sensor instance index.
  * @param  Functions Bitmask of functions to enable.
  * @retval BSP status.
  */
int32_t BSP_MOTION_SENSOR_Init(uint32_t Instance, uint32_t Functions);

/**
  * @brief  De-initialize the motion sensor instance.
  * @param  Instance Motion sensor instance index.
  * @retval BSP status.
  */
int32_t BSP_MOTION_SENSOR_DeInit(uint32_t Instance);

/**
  * @brief  Read the motion sensor device identifier.
  * @param  Instance Motion sensor instance index.
  * @param  Id Pointer to the device identifier output.
  * @retval BSP status.
  */
int32_t BSP_MOTION_SENSOR_ReadID(uint32_t Instance, uint8_t *Id);

/**
  * @brief  Get the motion sensor capabilities.
  * @param  Instance Motion sensor instance index.
  * @param  Capabilities Pointer to the capabilities structure.
  * @retval BSP status.
  */
int32_t BSP_MOTION_SENSOR_GetCapabilities(uint32_t Instance, BSP_MOTION_SENSOR_Capabilities_t *Capabilities);

/**
  * @brief  Enable one motion sensing function.
  * @param  Instance Motion sensor instance index.
  * @param  Function One of MOTION_SENSOR_FUNCTION_* values.
  * @retval BSP status.
  */
int32_t BSP_MOTION_SENSOR_Enable(uint32_t Instance, uint32_t Function);

/**
  * @brief  Disable one motion sensing function.
  * @param  Instance Motion sensor instance index.
  * @param  Function One of MOTION_SENSOR_FUNCTION_* values.
  * @retval BSP status.
  */
int32_t BSP_MOTION_SENSOR_Disable(uint32_t Instance, uint32_t Function);

/**
  * @brief  Get the sensitivity of one motion sensing function.
  * @param  Instance Motion sensor instance index.
  * @param  Function One of MOTION_SENSOR_FUNCTION_* values.
  * @param  Sensitivity Pointer to the sensitivity output.
  * @retval BSP status.
  */
int32_t BSP_MOTION_SENSOR_GetSensitivity(uint32_t Instance, uint32_t Function, float *Sensitivity);

/**
  * @brief  Get the output data rate of one motion sensing function.
  * @param  Instance Motion sensor instance index.
  * @param  Function One of MOTION_SENSOR_FUNCTION_* values.
  * @param  Odr Pointer to the output data rate.
  * @retval BSP status.
  */
int32_t BSP_MOTION_SENSOR_GetOutputDataRate(uint32_t Instance, uint32_t Function, float *Odr);

/**
  * @brief  Set the output data rate of one motion sensing function.
  * @param  Instance Motion sensor instance index.
  * @param  Function One of MOTION_SENSOR_FUNCTION_* values.
  * @param  Odr Requested output data rate.
  * @retval BSP status.
  */
int32_t BSP_MOTION_SENSOR_SetOutputDataRate(uint32_t Instance, uint32_t Function, float Odr);

/**
  * @brief  Get the full-scale setting of one motion sensing function.
  * @param  Instance Motion sensor instance index.
  * @param  Function One of MOTION_SENSOR_FUNCTION_* values.
  * @param  FullScale Pointer to the full-scale output.
  * @retval BSP status.
  */
int32_t BSP_MOTION_SENSOR_GetFullScale(uint32_t Instance, uint32_t Function, int32_t *FullScale);

/**
  * @brief  Set the full-scale setting of one motion sensing function.
  * @param  Instance Motion sensor instance index.
  * @param  Function One of MOTION_SENSOR_FUNCTION_* values.
  * @param  FullScale Requested full-scale setting.
  * @retval BSP status.
  */
int32_t BSP_MOTION_SENSOR_SetFullScale(uint32_t Instance, uint32_t Function, int32_t FullScale);

/**
  * @brief  Read converted axes data from one motion sensing function.
  * @param  Instance Motion sensor instance index.
  * @param  Function One of MOTION_SENSOR_FUNCTION_* values.
  * @param  Axes Pointer to the axes output structure.
  * @retval BSP status.
  */
int32_t BSP_MOTION_SENSOR_GetAxes(uint32_t Instance, uint32_t Function, BSP_MOTION_SENSOR_Axes_t *Axes);

/**
  * @brief  Read raw axes data from one motion sensing function.
  * @param  Instance Motion sensor instance index.
  * @param  Function One of MOTION_SENSOR_FUNCTION_* values.
  * @param  Axes Pointer to the raw axes output structure.
  * @retval BSP status.
  */
int32_t BSP_MOTION_SENSOR_GetAxesRaw(uint32_t Instance, uint32_t Function, BSP_MOTION_SENSOR_AxesRaw_t *Axes);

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

#endif /* STM32U3A6H_DISCOVERY_MOTION_SENSOR_H */
