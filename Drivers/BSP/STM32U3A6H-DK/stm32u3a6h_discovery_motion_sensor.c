/**
  ******************************************************************************
  * @file    stm32u3a6h_discovery_motion_sensor.c
  * @brief   This file provides a generic wrapper to use the LSM6DSV16X motion
  *          sensor on the STM32U3A6H-DK board.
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
#include "stm32u3a6h_discovery_motion_sensor.h"

/* Private variables ---------------------------------------------------------*/
static LSM6DSV16X_Object_t MotionObj[MOTION_SENSOR_INSTANCES_NBR];
static LSM6DSV16X_IO_t MotionIO[MOTION_SENSOR_INSTANCES_NBR];
static uint32_t MotionIsInitialized[MOTION_SENSOR_INSTANCES_NBR];

/* Private function prototypes -----------------------------------------------*/
static int32_t MOTION_GetTick(void);
static void MOTION_Delay(uint32_t DelayMs);
static int32_t MOTION_I2C_Init(void);
static int32_t MOTION_I2C_DeInit(void);
static int32_t MOTION_WriteReg(uint16_t DevAddr, uint16_t Reg, uint8_t *pData, uint16_t Length);
static int32_t MOTION_ReadReg(uint16_t DevAddr, uint16_t Reg, uint8_t *pData, uint16_t Length);
static int32_t MOTION_IsSupportedFunction(uint32_t Function);

/* Private functions ---------------------------------------------------------*/
/**
  * @brief  Return the current system tick.
  * @retval Tick value in milliseconds.
  */
static int32_t MOTION_GetTick(void)
{
  return (int32_t)BSP_GetTick();
}

/**
  * @brief  Delay helper used by the component driver.
  * @param  DelayMs Delay duration in milliseconds.
  */
static void MOTION_Delay(uint32_t DelayMs)
{
  HAL_Delay(DelayMs);
}

/**
  * @brief  Initialize the bus used by the motion sensor.
  * @retval LSM6DSV16X status.
  */
static int32_t MOTION_I2C_Init(void)
{
#if (STM32U3A6H_DK_LSM6DSV16X_BUS == STM32U3A6H_DK_LSM6DSV16X_BUS_I2C3)
  return (BSP_I2C3_Init() == BSP_ERROR_NONE) ? LSM6DSV16X_OK : LSM6DSV16X_ERROR;
#elif (STM32U3A6H_DK_LSM6DSV16X_BUS == STM32U3A6H_DK_LSM6DSV16X_BUS_I3C1)
  return (BSP_I3C1_Init() == BSP_ERROR_NONE) ? LSM6DSV16X_OK : LSM6DSV16X_ERROR;
#else
  return LSM6DSV16X_ERROR;
#endif /* (STM32U3A6H_DK_LSM6DSV16X_BUS == STM32U3A6H_DK_LSM6DSV16X_BUS_I2C3) */
}

/**
  * @brief  De-initialize the bus used by the motion sensor.
  * @retval LSM6DSV16X status.
  */
static int32_t MOTION_I2C_DeInit(void)
{
#if (STM32U3A6H_DK_LSM6DSV16X_BUS == STM32U3A6H_DK_LSM6DSV16X_BUS_I2C3)
  return (BSP_I2C3_DeInit() == BSP_ERROR_NONE) ? LSM6DSV16X_OK : LSM6DSV16X_ERROR;
#elif (STM32U3A6H_DK_LSM6DSV16X_BUS == STM32U3A6H_DK_LSM6DSV16X_BUS_I3C1)
  return (BSP_I3C1_DeInit() == BSP_ERROR_NONE) ? LSM6DSV16X_OK : LSM6DSV16X_ERROR;
#else
  return LSM6DSV16X_ERROR;
#endif /* (STM32U3A6H_DK_LSM6DSV16X_BUS == STM32U3A6H_DK_LSM6DSV16X_BUS_I2C3) */
}

/**
  * @brief  Write sensor registers over the selected board bus.
  * @param  DevAddr Sensor I2C address.
  * @param  Reg Register address.
  * @param  pData Pointer to the data buffer.
  * @param  Length Number of bytes to write.
  * @retval LSM6DSV16X status.
  */
static int32_t MOTION_WriteReg(uint16_t DevAddr, uint16_t Reg, uint8_t *pData, uint16_t Length)
{
#if (STM32U3A6H_DK_LSM6DSV16X_BUS == STM32U3A6H_DK_LSM6DSV16X_BUS_I2C3)
  return (BSP_I2C3_WriteReg(DevAddr, Reg, pData, Length) == BSP_ERROR_NONE) ? LSM6DSV16X_OK : LSM6DSV16X_ERROR;
#elif (STM32U3A6H_DK_LSM6DSV16X_BUS == STM32U3A6H_DK_LSM6DSV16X_BUS_I3C1)
  return (BSP_I3C1_WriteReg(DevAddr, Reg, pData, Length) == BSP_ERROR_NONE) ? LSM6DSV16X_OK : LSM6DSV16X_ERROR;
#else
  UNUSED(DevAddr);
  UNUSED(Reg);
  UNUSED(pData);
  UNUSED(Length);
  return LSM6DSV16X_ERROR;
#endif /* (STM32U3A6H_DK_LSM6DSV16X_BUS == STM32U3A6H_DK_LSM6DSV16X_BUS_I2C3) */
}

/**
  * @brief  Read sensor registers over the selected board bus.
  * @param  DevAddr Sensor I2C address.
  * @param  Reg Register address.
  * @param  pData Pointer to the destination buffer.
  * @param  Length Number of bytes to read.
  * @retval LSM6DSV16X status.
  */
static int32_t MOTION_ReadReg(uint16_t DevAddr, uint16_t Reg, uint8_t *pData, uint16_t Length)
{
#if (STM32U3A6H_DK_LSM6DSV16X_BUS == STM32U3A6H_DK_LSM6DSV16X_BUS_I2C3)
  return (BSP_I2C3_ReadReg(DevAddr, Reg, pData, Length) == BSP_ERROR_NONE) ? LSM6DSV16X_OK : LSM6DSV16X_ERROR;
#elif (STM32U3A6H_DK_LSM6DSV16X_BUS == STM32U3A6H_DK_LSM6DSV16X_BUS_I3C1)
  return (BSP_I3C1_ReadReg(DevAddr, Reg, pData, Length) == BSP_ERROR_NONE) ? LSM6DSV16X_OK : LSM6DSV16X_ERROR;
#else
  UNUSED(DevAddr);
  UNUSED(Reg);
  UNUSED(pData);
  UNUSED(Length);
  return LSM6DSV16X_ERROR;
#endif /* (STM32U3A6H_DK_LSM6DSV16X_BUS == STM32U3A6H_DK_LSM6DSV16X_BUS_I2C3) */
}

/**
  * @brief  Check whether a function selector is supported by the wrapper.
  * @param  Function Requested function bit.
  * @retval BSP status.
  */
static int32_t MOTION_IsSupportedFunction(uint32_t Function)
{
  if ((Function == MOTION_SENSOR_FUNCTION_ACCELERO) || (Function == MOTION_SENSOR_FUNCTION_GYRO))
  {
    return BSP_ERROR_NONE;
  }

  return BSP_ERROR_WRONG_PARAM;
}

/* Exported functions --------------------------------------------------------*/
/**
  * @brief  Initialize the motion sensor component.
  * @param  Instance Motion sensor instance index.
  * @param  Functions Bitmask of functions to enable.
  * @retval BSP status.
  */
int32_t BSP_MOTION_SENSOR_Init(uint32_t Instance, uint32_t Functions)
{
  int32_t ret = BSP_ERROR_NONE;

  if ((Instance >= MOTION_SENSOR_INSTANCES_NBR) || (Functions == 0U) ||
      ((Functions & ~(MOTION_SENSOR_FUNCTION_ACCELERO | MOTION_SENSOR_FUNCTION_GYRO)) != 0U))
  {
    return BSP_ERROR_WRONG_PARAM;
  }

  MotionIO[Instance].Init = MOTION_I2C_Init;
  MotionIO[Instance].DeInit = MOTION_I2C_DeInit;
#if (STM32U3A6H_DK_LSM6DSV16X_BUS == STM32U3A6H_DK_LSM6DSV16X_BUS_I2C3)
  MotionIO[Instance].BusType = LSM6DSV16X_I2C_BUS;
#elif (STM32U3A6H_DK_LSM6DSV16X_BUS == STM32U3A6H_DK_LSM6DSV16X_BUS_I3C1)
  MotionIO[Instance].BusType = LSM6DSV16X_I3C_BUS;
#else
  MotionIO[Instance].BusType = LSM6DSV16X_I2C_BUS;
#endif /* (STM32U3A6H_DK_LSM6DSV16X_BUS == STM32U3A6H_DK_LSM6DSV16X_BUS_I2C3) */
  MotionIO[Instance].Address = STM32U3A6H_DK_LSM6DSV16X_I2C_ADDRESS;
  MotionIO[Instance].WriteReg = MOTION_WriteReg;
  MotionIO[Instance].ReadReg = MOTION_ReadReg;
  MotionIO[Instance].GetTick = MOTION_GetTick;
  MotionIO[Instance].Delay = MOTION_Delay;

  if (LSM6DSV16X_RegisterBusIO(&MotionObj[Instance], &MotionIO[Instance]) != LSM6DSV16X_OK)
  {
    ret = BSP_ERROR_COMPONENT_FAILURE;
  }
  else if (LSM6DSV16X_Init(&MotionObj[Instance]) != LSM6DSV16X_OK)
  {
    ret = BSP_ERROR_COMPONENT_FAILURE;
  }
  else
  {
    if (((Functions & MOTION_SENSOR_FUNCTION_ACCELERO) != 0U) &&
        (LSM6DSV16X_ACC_Enable(&MotionObj[Instance]) != LSM6DSV16X_OK))
    {
      ret = BSP_ERROR_COMPONENT_FAILURE;
    }
    else if (((Functions & MOTION_SENSOR_FUNCTION_GYRO) != 0U) &&
             (LSM6DSV16X_GYRO_Enable(&MotionObj[Instance]) != LSM6DSV16X_OK))
    {
      ret = BSP_ERROR_COMPONENT_FAILURE;
    }
  }

  if (ret == BSP_ERROR_NONE)
  {
    MotionIsInitialized[Instance] = 1U;
  }

  return ret;
}

/**
  * @brief  De-initialize the motion sensor component.
  * @param  Instance Motion sensor instance index.
  * @retval BSP status.
  */
int32_t BSP_MOTION_SENSOR_DeInit(uint32_t Instance)
{
  if (Instance >= MOTION_SENSOR_INSTANCES_NBR)
  {
    return BSP_ERROR_WRONG_PARAM;
  }

  if (LSM6DSV16X_DeInit(&MotionObj[Instance]) != LSM6DSV16X_OK)
  {
    return BSP_ERROR_COMPONENT_FAILURE;
  }

  if (MOTION_I2C_DeInit() != LSM6DSV16X_OK)
  {
    return BSP_ERROR_BUS_FAILURE;
  }

  MotionIsInitialized[Instance] = 0U;
  return BSP_ERROR_NONE;
}

/**
  * @brief  Read the motion sensor identifier.
  * @param  Instance Motion sensor instance index.
  * @param  Id Pointer to the device identifier output.
  * @retval BSP status.
  */
int32_t BSP_MOTION_SENSOR_ReadID(uint32_t Instance, uint8_t *Id)
{
  if ((Instance >= MOTION_SENSOR_INSTANCES_NBR) || (Id == NULL))
  {
    return BSP_ERROR_WRONG_PARAM;
  }

  if (LSM6DSV16X_ReadID(&MotionObj[Instance], Id) != LSM6DSV16X_OK)
  {
    return BSP_ERROR_COMPONENT_FAILURE;
  }

  return BSP_ERROR_NONE;
}

/**
  * @brief  Get the motion sensor capabilities.
  * @param  Instance Motion sensor instance index.
  * @param  Capabilities Pointer to the capabilities structure.
  * @retval BSP status.
  */
int32_t BSP_MOTION_SENSOR_GetCapabilities(uint32_t Instance, BSP_MOTION_SENSOR_Capabilities_t *Capabilities)
{
  if ((Instance >= MOTION_SENSOR_INSTANCES_NBR) || (Capabilities == NULL))
  {
    return BSP_ERROR_WRONG_PARAM;
  }

  if (LSM6DSV16X_GetCapabilities(&MotionObj[Instance], Capabilities) != LSM6DSV16X_OK)
  {
    return BSP_ERROR_COMPONENT_FAILURE;
  }

  return BSP_ERROR_NONE;
}

/**
  * @brief  Enable one motion sensing function.
  * @param  Instance Motion sensor instance index.
  * @param  Function One of MOTION_SENSOR_FUNCTION_* values.
  * @retval BSP status.
  */
int32_t BSP_MOTION_SENSOR_Enable(uint32_t Instance, uint32_t Function)
{
  if ((Instance >= MOTION_SENSOR_INSTANCES_NBR) || (MotionIsInitialized[Instance] == 0U) ||
      (MOTION_IsSupportedFunction(Function) != BSP_ERROR_NONE))
  {
    return BSP_ERROR_WRONG_PARAM;
  }

  if (Function == MOTION_SENSOR_FUNCTION_ACCELERO)
  {
    return (LSM6DSV16X_ACC_Enable(&MotionObj[Instance]) == LSM6DSV16X_OK) ?
           BSP_ERROR_NONE : BSP_ERROR_COMPONENT_FAILURE;
  }

  return (LSM6DSV16X_GYRO_Enable(&MotionObj[Instance]) ==
          LSM6DSV16X_OK) ? BSP_ERROR_NONE : BSP_ERROR_COMPONENT_FAILURE;
}

/**
  * @brief  Disable one motion sensing function.
  * @param  Instance Motion sensor instance index.
  * @param  Function One of MOTION_SENSOR_FUNCTION_* values.
  * @retval BSP status.
  */
int32_t BSP_MOTION_SENSOR_Disable(uint32_t Instance, uint32_t Function)
{
  if ((Instance >= MOTION_SENSOR_INSTANCES_NBR) || (MotionIsInitialized[Instance] == 0U) ||
      (MOTION_IsSupportedFunction(Function) != BSP_ERROR_NONE))
  {
    return BSP_ERROR_WRONG_PARAM;
  }

  if (Function == MOTION_SENSOR_FUNCTION_ACCELERO)
  {
    return (LSM6DSV16X_ACC_Disable(&MotionObj[Instance]) ==
            LSM6DSV16X_OK) ? BSP_ERROR_NONE : BSP_ERROR_COMPONENT_FAILURE;
  }

  return (LSM6DSV16X_GYRO_Disable(&MotionObj[Instance]) ==
          LSM6DSV16X_OK) ? BSP_ERROR_NONE : BSP_ERROR_COMPONENT_FAILURE;
}

/**
  * @brief  Get the sensitivity of one motion sensing function.
  * @param  Instance Motion sensor instance index.
  * @param  Function One of MOTION_SENSOR_FUNCTION_* values.
  * @param  Sensitivity Pointer to the sensitivity output.
  * @retval BSP status.
  */
int32_t BSP_MOTION_SENSOR_GetSensitivity(uint32_t Instance, uint32_t Function, float *Sensitivity)
{
  if ((Instance >= MOTION_SENSOR_INSTANCES_NBR) || (Sensitivity == NULL) ||
      (MOTION_IsSupportedFunction(Function) != BSP_ERROR_NONE))
  {
    return BSP_ERROR_WRONG_PARAM;
  }

  if (Function == MOTION_SENSOR_FUNCTION_ACCELERO)
  {
    return (LSM6DSV16X_ACC_GetSensitivity(&MotionObj[Instance], Sensitivity) == LSM6DSV16X_OK) ? BSP_ERROR_NONE :
           BSP_ERROR_COMPONENT_FAILURE;
  }

  return (LSM6DSV16X_GYRO_GetSensitivity(&MotionObj[Instance], Sensitivity) == LSM6DSV16X_OK) ? BSP_ERROR_NONE :
         BSP_ERROR_COMPONENT_FAILURE;
}

/**
  * @brief  Get the output data rate of one motion sensing function.
  * @param  Instance Motion sensor instance index.
  * @param  Function One of MOTION_SENSOR_FUNCTION_* values.
  * @param  Odr Pointer to the output data rate.
  * @retval BSP status.
  */
int32_t BSP_MOTION_SENSOR_GetOutputDataRate(uint32_t Instance, uint32_t Function, float *Odr)
{
  if ((Instance >= MOTION_SENSOR_INSTANCES_NBR) || (Odr == NULL) ||
      (MOTION_IsSupportedFunction(Function) != BSP_ERROR_NONE))
  {
    return BSP_ERROR_WRONG_PARAM;
  }

  if (Function == MOTION_SENSOR_FUNCTION_ACCELERO)
  {
    return (LSM6DSV16X_ACC_GetOutputDataRate(&MotionObj[Instance], Odr) == LSM6DSV16X_OK) ? BSP_ERROR_NONE :
           BSP_ERROR_COMPONENT_FAILURE;
  }

  return (LSM6DSV16X_GYRO_GetOutputDataRate(&MotionObj[Instance], Odr) ==
          LSM6DSV16X_OK) ? BSP_ERROR_NONE : BSP_ERROR_COMPONENT_FAILURE;
}

/**
  * @brief  Set the output data rate of one motion sensing function.
  * @param  Instance Motion sensor instance index.
  * @param  Function One of MOTION_SENSOR_FUNCTION_* values.
  * @param  Odr Requested output data rate.
  * @retval BSP status.
  */
int32_t BSP_MOTION_SENSOR_SetOutputDataRate(uint32_t Instance, uint32_t Function, float Odr)
{
  if ((Instance >= MOTION_SENSOR_INSTANCES_NBR) ||
      (MOTION_IsSupportedFunction(Function) != BSP_ERROR_NONE))
  {
    return BSP_ERROR_WRONG_PARAM;
  }

  if (Function == MOTION_SENSOR_FUNCTION_ACCELERO)
  {
    return (LSM6DSV16X_ACC_SetOutputDataRate(&MotionObj[Instance], Odr) == LSM6DSV16X_OK) ? BSP_ERROR_NONE :
           BSP_ERROR_COMPONENT_FAILURE;
  }

  return (LSM6DSV16X_GYRO_SetOutputDataRate(&MotionObj[Instance], Odr) ==
          LSM6DSV16X_OK) ? BSP_ERROR_NONE : BSP_ERROR_COMPONENT_FAILURE;
}

/**
  * @brief  Get the full-scale setting of one motion sensing function.
  * @param  Instance Motion sensor instance index.
  * @param  Function One of MOTION_SENSOR_FUNCTION_* values.
  * @param  FullScale Pointer to the full-scale output.
  * @retval BSP status.
  */
int32_t BSP_MOTION_SENSOR_GetFullScale(uint32_t Instance, uint32_t Function, int32_t *FullScale)
{
  if ((Instance >= MOTION_SENSOR_INSTANCES_NBR) || (FullScale == NULL) ||
      (MOTION_IsSupportedFunction(Function) != BSP_ERROR_NONE))
  {
    return BSP_ERROR_WRONG_PARAM;
  }

  if (Function == MOTION_SENSOR_FUNCTION_ACCELERO)
  {
    return (LSM6DSV16X_ACC_GetFullScale(&MotionObj[Instance], FullScale) == LSM6DSV16X_OK) ? BSP_ERROR_NONE :
           BSP_ERROR_COMPONENT_FAILURE;
  }

  return (LSM6DSV16X_GYRO_GetFullScale(&MotionObj[Instance], FullScale) == LSM6DSV16X_OK) ? BSP_ERROR_NONE :
         BSP_ERROR_COMPONENT_FAILURE;
}

/**
  * @brief  Set the full-scale setting of one motion sensing function.
  * @param  Instance Motion sensor instance index.
  * @param  Function One of MOTION_SENSOR_FUNCTION_* values.
  * @param  FullScale Requested full-scale setting.
  * @retval BSP status.
  */
int32_t BSP_MOTION_SENSOR_SetFullScale(uint32_t Instance, uint32_t Function, int32_t FullScale)
{
  if ((Instance >= MOTION_SENSOR_INSTANCES_NBR) ||
      (MOTION_IsSupportedFunction(Function) != BSP_ERROR_NONE))
  {
    return BSP_ERROR_WRONG_PARAM;
  }

  if (Function == MOTION_SENSOR_FUNCTION_ACCELERO)
  {
    return (LSM6DSV16X_ACC_SetFullScale(&MotionObj[Instance], FullScale) == LSM6DSV16X_OK) ? BSP_ERROR_NONE :
           BSP_ERROR_COMPONENT_FAILURE;
  }

  return (LSM6DSV16X_GYRO_SetFullScale(&MotionObj[Instance], FullScale) == LSM6DSV16X_OK) ? BSP_ERROR_NONE :
         BSP_ERROR_COMPONENT_FAILURE;
}

/**
  * @brief  Read converted axes data from one motion sensing function.
  * @param  Instance Motion sensor instance index.
  * @param  Function One of MOTION_SENSOR_FUNCTION_* values.
  * @param  Axes Pointer to the axes output structure.
  * @retval BSP status.
  */
int32_t BSP_MOTION_SENSOR_GetAxes(uint32_t Instance, uint32_t Function, BSP_MOTION_SENSOR_Axes_t *Axes)
{
  if ((Instance >= MOTION_SENSOR_INSTANCES_NBR) || (Axes == NULL) ||
      (MOTION_IsSupportedFunction(Function) != BSP_ERROR_NONE))
  {
    return BSP_ERROR_WRONG_PARAM;
  }

  if (Function == MOTION_SENSOR_FUNCTION_ACCELERO)
  {
    return (LSM6DSV16X_ACC_GetAxes(&MotionObj[Instance], Axes) ==
            LSM6DSV16X_OK) ? BSP_ERROR_NONE : BSP_ERROR_COMPONENT_FAILURE;
  }

  return (LSM6DSV16X_GYRO_GetAxes(&MotionObj[Instance], Axes) ==
          LSM6DSV16X_OK) ? BSP_ERROR_NONE : BSP_ERROR_COMPONENT_FAILURE;
}

/**
  * @brief  Read raw axes data from one motion sensing function.
  * @param  Instance Motion sensor instance index.
  * @param  Function One of MOTION_SENSOR_FUNCTION_* values.
  * @param  Axes Pointer to the raw axes output structure.
  * @retval BSP status.
  */
int32_t BSP_MOTION_SENSOR_GetAxesRaw(uint32_t Instance, uint32_t Function, BSP_MOTION_SENSOR_AxesRaw_t *Axes)
{
  if ((Instance >= MOTION_SENSOR_INSTANCES_NBR) || (Axes == NULL) ||
      (MOTION_IsSupportedFunction(Function) != BSP_ERROR_NONE))
  {
    return BSP_ERROR_WRONG_PARAM;
  }

  if (Function == MOTION_SENSOR_FUNCTION_ACCELERO)
  {
    return (LSM6DSV16X_ACC_GetAxesRaw(&MotionObj[Instance], Axes) ==
            LSM6DSV16X_OK) ? BSP_ERROR_NONE : BSP_ERROR_COMPONENT_FAILURE;
  }

  return (LSM6DSV16X_GYRO_GetAxesRaw(&MotionObj[Instance], Axes) ==
          LSM6DSV16X_OK) ? BSP_ERROR_NONE : BSP_ERROR_COMPONENT_FAILURE;
}
