/**
  ******************************************************************************
  * @file    sht40.c
  * @author  MCD Application Team
  * @brief   This file provides a set of functions needed to manage the
  *          environmental sensors available on STM32U366E-DK board(MB2284)
  *          from STMicroelectronics.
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
#include "sht40.h"

/** @addtogroup BSP
  * @{
  */

/** @addtogroup Component
  * @{
  */

/** @defgroup SHT40 SHT40
  * @{
  */

/** @defgroup SHT40_Exported_Variables SHT40 Exported Variables
  * @{
  */
SHT40_CommonDrv_t SHT40_COMMON_Driver =
{
  SHT40_Init,
  SHT40_DeInit,
  SHT40_ReadID,
  SHT40_GetCapabilities,
  SHT40_GetSerial,
  SHT40_SoftReset,
  SHT40_GetValues,
  SHT40_EnableLowPower,
  SHT40_HeaterHPM,
};

/**
  * @}
  */

/** @defgroup SHT40_Private_Variables Private Variables
  * @{
  */

static uint8_t SHT40_CmdMeasure = SHT40_CMD_MEASURE_HPM;
static uint16_t SHT40_DelayMs = SHT40_MEASUREMENT_DURATION_MS;
static uint16_t SHT40_HeaterCmd = SHT40_CMD_HEATER_110MW_10S_HPM;
static uint16_t SHT40_HeaterDelayMs = SHT40_HEATER10S_DURATION_MS;

/**
  * @}
  */

/** @defgroup SHT40_Private_Function_Prototypes SHT40 Private Function Prototypes
  * @{
  */
static int32_t SHT40_Delay(SHT40_Object_t *pObj, uint32_t Delay);
static int32_t ReadDataWrap(void *handle, uint8_t *pData, uint16_t Length);
static int32_t WriteCmdWrap(void *handle, uint8_t Cmd);

/**
  * @}
  */

/** @defgroup SHT40_Exported_Functions SHT40 Exported Functions
  * @{
  */
/**
  * @brief  Register Component Bus IO operations
  * @param  Component object pointer
  * @retval Component status
  */
int32_t SHT40_RegisterBusIO(SHT40_Object_t *pObj, SHT40_IO_t *pIO)
{
  int32_t ret;

  if (pObj == NULL)
  {
    ret = SHT40_ERROR;
  }
  else
  {
    pObj->IO.Init      = pIO->Init;
    pObj->IO.DeInit    = pIO->DeInit;
    pObj->IO.BusType   = pIO->BusType;
    pObj->IO.Address   = pIO->Address;
    pObj->IO.WriteData = pIO->WriteData;
    pObj->IO.ReadData  = pIO->ReadData;
    pObj->IO.GetTick   = pIO->GetTick;

    pObj->Ctx.read_data = ReadDataWrap;
    pObj->Ctx.write_cmd = WriteCmdWrap;
    pObj->Ctx.handle    = pObj;

    if (pObj->IO.Init != NULL)
    {
      ret = pObj->IO.Init();
    }
    else
    {
      ret = SHT40_ERROR;
    }
  }

  return ret;
}

/**
  * @brief  Function
  * @param  Component object pointer
  * @retval Component status
  */
int32_t SHT40_Init(SHT40_Object_t *pObj)
{
  if (pObj->IsInitialized == 0U)
  {
    /* Initialize IO BUS layer */
    pObj->IO.Init();

    pObj->IsInitialized = 1U;
  }

  return SHT40_OK;
}

/**
  * @brief Deinitialize the SHT40 sensor
  * @param pObj the device pObj
  * @retval 0 in case of success, an error code otherwise
  */
int32_t SHT40_DeInit(SHT40_Object_t *pObj)
{
  if (pObj->IsInitialized == 1U)
  {
    pObj->IsInitialized = 0U;
  }

  return SHT40_OK;
}

/**
  * @brief  Function
  * @param  Component object pointer
  * @retval Component status
  */
int32_t SHT40_ReadID(SHT40_Object_t *pObj, uint8_t *id)
{
  if (sht40_device_id_get(&(pObj->Ctx), id) != SHT40_OK)
  {
    return SHT40_ERROR;
  }

  return SHT40_OK;
}

/**
  * @brief  Get SHT40 sensor capabilities
  * @param  pObj Component object pointer
  * @param  Capabilities pointer to SHT40 sensor capabilities
  * @retval Component status
  */
int32_t SHT40_GetCapabilities(SHT40_Object_t *pObj, SHT40_Capabilities_t *Capabilities)
{
  /* Prevent unused argument(s) compilation warning */
  (void)(pObj);

  Capabilities->Humidity    = 1;
  Capabilities->Temperature = 1;
  return SHT40_OK;
}

/**
  * @brief Get the serail number(32-bit)
  * @param pObj the device pObj
  * @param Serial pointer where the Serial Number is written
  * @retval 0 in case of success, an error code otherwise
  */
int32_t SHT40_GetSerial(SHT40_Object_t *pObj, uint32_t *Serial)
{
  int32_t ret;

  ret = sht40_write_cmd(&(pObj->Ctx), SHT40_CMD_READ_SERIAL);
  SHT40_Delay(pObj, SHT4X_CMD_DURATION_MS);
  ret |= sht40_get_serial(&(pObj->Ctx), Serial);
  if (ret != SHT40_OK)
  {
    return SHT40_ERROR;
  }

  return SHT40_OK;
}

/**
  * @brief Do SoftReset
  * @param pObj the device pObj
  * @retval 0 in case of success, an error code otherwise
  */
int32_t SHT40_SoftReset(SHT40_Object_t *pObj)
{
  int32_t ret;

  ret = sht40_write_cmd(&(pObj->Ctx), SHT40_CMD_SOFT_RESET);
  if (ret != SHT40_OK)
  {
    return SHT40_ERROR;
  }

  return SHT40_OK;
}

/**
  * @brief Get the SHT40 temperature & humidity value
  * @param pObj the device pObj
  * @param Temperature pointer where the temperature value(resolution: 0.001) is written
  * @param Humidity pointer where the humidity value(resolution: 0.001) is written
  * @retval 0 in case of success, an error code otherwise
  */
int32_t SHT40_GetValues(SHT40_Object_t *pObj, int32_t *Temperature, int32_t *Humidity)
{
  int16_t ret;

  ret = sht40_write_cmd(&(pObj->Ctx), SHT40_CmdMeasure);
  SHT40_Delay(pObj, SHT40_DelayMs);
  ret |= sht40_get_temp_hum(&(pObj->Ctx), Temperature, Humidity);
  if (ret != SHT40_OK)
  {
    return SHT40_ERROR;
  }

  return SHT40_OK;
}

/**
  * @brief Enable/Disable SHT40 LowPower mode
  * @param pObj the device pObj
  * @param LowPower: enable(1)/disable(0) LowPower mode
  * @retval 0 in case of success, an error code otherwise
  */
int32_t SHT40_EnableLowPower(SHT40_Object_t *pObj, uint8_t LowPower)
{

  if (LowPower)
  {
    /* enable LowPower mode: measure T & RH with lowest precision (low repeatability) */
    SHT40_CmdMeasure = SHT40_CMD_MEASURE_LPM;
    SHT40_DelayMs    = SHT4X_MEASUREMENT_DURATION_LPM_MS;
    /* enable LowPower mode: heater 110mW & 0.1s duration */
    SHT40_HeaterCmd  = SHT40_CMD_HEATER_110MW_01S_HPM;
    SHT40_HeaterDelayMs = SHT40_HEATER01S_DURATION_MS;
  }
  else
  {
    /* disable LowPower mode: measure T & RH with high precision (high repeatability) */
    SHT40_CmdMeasure = SHT40_CMD_MEASURE_HPM;
    SHT40_DelayMs = SHT40_MEASUREMENT_DURATION_MS;
    /* enable LowPower mode: heater 110mW & 1.0s duration */
    SHT40_HeaterCmd  = SHT40_CMD_HEATER_110MW_10S_HPM;
    SHT40_HeaterDelayMs = SHT40_HEATER10S_DURATION_MS;
  }

  return SHT40_OK;
}

/**
  * @brief Activate Heater, then Do HPM and Get the SHT40 temperature & humidity value
  * @param pObj the device pObj
  * @param Temperature pointer where the temperature value(resolution: 0.001) is written
  * @param Humidity pointer where the humidity value(resolution: 0.001) is written
  * @retval 0 in case of success, an error code otherwise
  */
int32_t SHT40_HeaterHPM(SHT40_Object_t *pObj, int32_t *Temperature, int32_t *Humidity)
{
  int32_t ret;

  ret = sht40_write_cmd(&(pObj->Ctx), SHT40_HeaterCmd);
  SHT40_Delay(pObj, SHT40_HeaterDelayMs);
  ret |= sht40_get_temp_hum(&(pObj->Ctx), Temperature, Humidity);
  if (ret != SHT40_OK)
  {
    return SHT40_ERROR;
  }

  return SHT40_OK;
}

/**
  * @brief This function provides accurate delay (in milliseconds)
  * @param pObj Component object pointer
  * @param Delay specifies the delay time length, in milliseconds
  * @retval SHT40_OK
  */
static int32_t SHT40_Delay(SHT40_Object_t *pObj, uint32_t Delay)
{
  uint32_t tickstart;
  tickstart = pObj->IO.GetTick();
  while ((pObj->IO.GetTick() - tickstart) <= Delay)
  {
  }
  return SHT40_OK;
}

/**
  * @brief  Function
  * @param  handle: Component object handle
  * @param  pData The target data to be written
  * @param  Length Buffer size to be read
  * @retval Component status
  */
static int32_t ReadDataWrap(void *handle, uint8_t *pData, uint16_t Length)
{
  SHT40_Object_t *pObj = (SHT40_Object_t *)handle; /* Derogation MISRAC2012-Rule-11.5 */
  return pObj->IO.ReadData(pObj->IO.Address, pData, Length);
}

/**
  * @brief  Function
  * @param  handle: Component object handle
  * @param  Cmd The target command to write
  * @param  pData The target register value to be written
  * @retval Component status
  */
static int32_t WriteCmdWrap(void *handle, uint8_t Cmd)
{
  SHT40_Object_t *pObj = (SHT40_Object_t *)handle; /* Derogation MISRAC2012-Rule-11.5 */
  return pObj->IO.WriteData(pObj->IO.Address, &Cmd, 1);
}

/**
  * @}
  */

/**
  * @}
  */

/**
  * @}
  */

/**
  * @}
  */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
