/**
  ******************************************************************************
  * @file    stm32u3a6h_discovery_ranging.c
  * @brief   This file provides a generic wrapper to use VL53L8CX ranging sensor
  *          on the STM32U3A6H-DK board.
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

/* Includes ------------------------------------------------------------------*/
#include "stm32u3a6h_discovery_ranging.h"
#include "stm32u3a6h_discovery.h"
#include <string.h>

/* Private variables ---------------------------------------------------------*/
static VL53L8CX_Object_t RangingObj[RANGING_INSTANCES_NBR];
static VL53L8CX_IO_t    RangingIO[RANGING_INSTANCES_NBR];

/* Private function prototypes ------------------------------------------------*/
static int32_t RANGING_GetTick(void);
static int32_t RANGING_I2C_Init(void);
static int32_t RANGING_I2C_DeInit(void);
static int32_t RANGING_WriteReg(uint16_t DevAddr, uint16_t Reg, uint8_t *pData, uint16_t Length);
static int32_t RANGING_ReadReg(uint16_t DevAddr, uint16_t Reg, uint8_t *pData, uint16_t Length);

/* Private functions ---------------------------------------------------------*/
/**
  * @brief  Return the current system tick.
  * @retval Tick value in milliseconds.
  */
static int32_t RANGING_GetTick(void)
{
  return (int32_t)BSP_GetTick();
}

/**
  * @brief  Initialize the bus used by the ranging sensor.
  * @retval VL53L8CX status.
  */
static int32_t RANGING_I2C_Init(void)
{
  return (BSP_I2C3_Init() == BSP_ERROR_NONE) ? VL53L8CX_OK : VL53L8CX_ERROR;
}

/**
  * @brief  De-initialize the bus used by the ranging sensor.
  * @retval VL53L8CX status.
  */
static int32_t RANGING_I2C_DeInit(void)
{
  return (BSP_I2C3_DeInit() == BSP_ERROR_NONE) ? VL53L8CX_OK : VL53L8CX_ERROR;
}

/**
  * @brief  Write sensor registers over the board bus.
  * @param  DevAddr Sensor I2C address.
  * @param  Reg Register address.
  * @param  pData Pointer to the data buffer.
  * @param  Length Number of bytes to write.
  * @retval VL53L8CX status.
  */
static int32_t RANGING_WriteReg(uint16_t DevAddr, uint16_t Reg, uint8_t *pData, uint16_t Length)
{
  return (BSP_I2C3_WriteReg16(DevAddr, Reg, pData, Length) == BSP_ERROR_NONE) ? VL53L8CX_OK : VL53L8CX_ERROR;
}

/**
  * @brief  Read sensor registers over the board bus.
  * @param  DevAddr Sensor I2C address.
  * @param  Reg Register address.
  * @param  pData Pointer to the destination buffer.
  * @param  Length Number of bytes to read.
  * @retval VL53L8CX status.
  */
static int32_t RANGING_ReadReg(uint16_t DevAddr, uint16_t Reg, uint8_t *pData, uint16_t Length)
{
  return (BSP_I2C3_ReadReg16(DevAddr, Reg, pData, Length) == BSP_ERROR_NONE) ? VL53L8CX_OK : VL53L8CX_ERROR;
}

/* Exported functions --------------------------------------------------------*/
/**
  * @brief  Initialize the ranging sensor component.
  * @param  Instance Ranging instance index.
  * @retval BSP status.
  */
int32_t BSP_RANGING_Init(uint32_t Instance)
{
  int32_t init_status = VL53L8CX_ERROR;
  uint32_t init_retry;

  if (Instance >= RANGING_INSTANCES_NBR)
  {
    return BSP_ERROR_WRONG_PARAM;
  }

  memset(&RangingObj[Instance], 0, sizeof(RangingObj[Instance]));
  memset(&RangingIO[Instance], 0, sizeof(RangingIO[Instance]));

  /* Prepare IO structure */
  RangingIO[Instance].Init = RANGING_I2C_Init;
  RangingIO[Instance].DeInit = RANGING_I2C_DeInit;
  RangingIO[Instance].Address = VL53L8CX_DEVICE_ADDRESS;
  RangingIO[Instance].WriteReg = RANGING_WriteReg;
  RangingIO[Instance].ReadReg = RANGING_ReadReg;
  RangingIO[Instance].GetTick = RANGING_GetTick;

  if (VL53L8CX_RegisterBusIO(&RangingObj[Instance], &RangingIO[Instance]) != VL53L8CX_OK)
  {
    return BSP_ERROR_COMPONENT_FAILURE;
  }

  for (init_retry = 0U; init_retry < 3U; init_retry++)
  {
    init_status = VL53L8CX_Init(&RangingObj[Instance]);
    if (init_status == VL53L8CX_OK)
    {
      return BSP_ERROR_NONE;
    }

    (void)VL53L8CX_DeInit(&RangingObj[Instance]);
    HAL_Delay(50U);

    if (VL53L8CX_RegisterBusIO(&RangingObj[Instance], &RangingIO[Instance]) != VL53L8CX_OK)
    {
      return BSP_ERROR_COMPONENT_FAILURE;
    }
  }

  return BSP_ERROR_COMPONENT_FAILURE;
}

/**
  * @brief  De-initialize the ranging sensor component.
  * @param  Instance Ranging instance index.
  * @retval BSP status.
  */
int32_t BSP_RANGING_DeInit(uint32_t Instance)
{
  if (Instance >= RANGING_INSTANCES_NBR)
  {
    return BSP_ERROR_WRONG_PARAM;
  }

  if (VL53L8CX_DeInit(&RangingObj[Instance]) != VL53L8CX_OK)
  {
    return BSP_ERROR_COMPONENT_FAILURE;
  }

  return BSP_ERROR_NONE;
}

/**
  * @brief  Read the ranging sensor identifier.
  * @param  Instance Ranging instance index.
  * @param  Id Pointer to the device identifier output.
  * @retval BSP status.
  */
int32_t BSP_RANGING_ReadID(uint32_t Instance, uint32_t *Id)
{
  if ((Instance >= RANGING_INSTANCES_NBR) || (Id == NULL))
  {
    return BSP_ERROR_WRONG_PARAM;
  }

  if (VL53L8CX_ReadID(&RangingObj[Instance], Id) != VL53L8CX_OK)
  {
    return BSP_ERROR_COMPONENT_FAILURE;
  }

  return BSP_ERROR_NONE;
}

/**
  * @brief  Configure the ranging sensor profile.
  * @param  Instance Ranging instance index.
  * @param  Profile Pointer to the profile configuration.
  * @retval BSP status.
  */
int32_t BSP_RANGING_ConfigProfile(uint32_t Instance, VL53L8CX_ProfileConfig_t *Profile)
{
  if ((Instance >= RANGING_INSTANCES_NBR) || (Profile == NULL))
  {
    return BSP_ERROR_WRONG_PARAM;
  }

  if (VL53L8CX_ConfigProfile(&RangingObj[Instance], Profile) != VL53L8CX_OK)
  {
    return BSP_ERROR_COMPONENT_FAILURE;
  }

  return BSP_ERROR_NONE;
}

/**
  * @brief  Retrieve the latest ranging results.
  * @param  Instance Ranging instance index.
  * @param  Result Pointer to the result structure.
  * @retval BSP status.
  */
int32_t BSP_RANGING_GetDistance(uint32_t Instance, VL53L8CX_Result_t *Result)
{
  if ((Instance >= RANGING_INSTANCES_NBR) || (Result == NULL))
  {
    return BSP_ERROR_WRONG_PARAM;
  }

  if (VL53L8CX_GetDistance(&RangingObj[Instance], Result) != VL53L8CX_OK)
  {
    return BSP_ERROR_COMPONENT_FAILURE;
  }

  return BSP_ERROR_NONE;
}

/**
  * @brief  Start ranging measurements.
  * @param  Instance Ranging instance index.
  * @param  Mode Sensor operating mode.
  * @retval BSP status.
  */
int32_t BSP_RANGING_Start(uint32_t Instance, uint32_t Mode)
{
  if (Instance >= RANGING_INSTANCES_NBR)
  {
    return BSP_ERROR_WRONG_PARAM;
  }

  if (VL53L8CX_Start(&RangingObj[Instance], Mode) != VL53L8CX_OK)
  {
    return BSP_ERROR_COMPONENT_FAILURE;
  }

  return BSP_ERROR_NONE;
}

/**
  * @brief  Stop ranging measurements.
  * @param  Instance Ranging instance index.
  * @retval BSP status.
  */
int32_t BSP_RANGING_Stop(uint32_t Instance)
{
  if (Instance >= RANGING_INSTANCES_NBR)
  {
    return BSP_ERROR_WRONG_PARAM;
  }

  if (VL53L8CX_Stop(&RangingObj[Instance]) != VL53L8CX_OK)
  {
    return BSP_ERROR_COMPONENT_FAILURE;
  }

  return BSP_ERROR_NONE;
}
