/**
  ******************************************************************************
  * @file    sht40.h
  * @author  MCD Application Team
  * @brief   This is header file for functions needed to manage the environmental
  *          sensors available on STM32U366E-DK board(MB2284) from STMicroelectronics.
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
  /**
  ******************************************************************************
  * @file    sht40.h
  * @author  MEMS Application Team
  * @version V1.0.0
  * @date    2025
  * @brief   SHT40 header driver file
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; COPYRIGHT(c) 2017 STMicroelectronics</center></h2>
  *
  * Redistribution and use in source and binary forms, with or without modification,
  * are permitted provided that the following conditions are met:
  *   1. Redistributions of source code must retain the above copyright notice,
  *      this list of conditions and the following disclaimer.
  *   2. Redistributions in binary form must reproduce the above copyright notice,
  *      this list of conditions and the following disclaimer in the documentation
  *      and/or other materials provided with the distribution.
  *   3. Neither the name of STMicroelectronics nor the names of its contributors
  *      may be used to endorse or promote products derived from this software
  *      without specific prior written permission.
  *
  * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
  * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
  * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
  * DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE
  * FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
  * DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR
  * SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER
  * CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY,
  * OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
  * OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
  *
  ******************************************************************************
  */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef SHT40_H
#define SHT40_H

#ifdef __cplusplus
extern "C"
{
#endif /* __cplusplus */

/* Includes ------------------------------------------------------------------*/
#include "sht40_reg.h"
#include <stddef.h>
#include <string.h>
/** @addtogroup BSP
  * @{
  */

/** @addtogroup Component
  * @{
  */

/** @addtogroup SHT40
  * @{
  */

/** @defgroup SHT40_Exported_Types SHT40 Exported Types
  * @{
  */
typedef int32_t (*SHT40_Init_Func)(void);
typedef int32_t (*SHT40_DeInit_Func)(void);
typedef int32_t (*SHT40_GetTick_Func)(void);
typedef int32_t (*SHT40_WriteData_Func)(uint16_t, uint8_t *, uint16_t);
typedef int32_t (*SHT40_ReadData_Func)(uint16_t, uint8_t *, uint16_t);

typedef struct
{
  SHT40_Init_Func           Init;
  SHT40_DeInit_Func         DeInit;
  uint32_t                  BusType; /*0 means I2C, (1 means SPI-3-Wires) */
  uint8_t                   Address;
  SHT40_WriteData_Func      WriteData;
  SHT40_ReadData_Func       ReadData;
  SHT40_GetTick_Func        GetTick;
} SHT40_IO_t;

typedef struct
{
  SHT40_IO_t        IO;
  sht40_ctx_t       Ctx;
  uint8_t           IsInitialized;
} SHT40_Object_t;

typedef struct
{
  uint8_t Temperature;
  uint8_t Humidity;
} SHT40_Capabilities_t;

typedef struct
{
  int32_t (*Init)(SHT40_Object_t *);
  int32_t (*DeInit)(SHT40_Object_t *);
  int32_t (*ReadID)(SHT40_Object_t *, uint8_t *);
  int32_t (*GetCapabilities)(SHT40_Object_t *, SHT40_Capabilities_t *);
  int32_t (*GetSerial)(SHT40_Object_t *, uint32_t *);
  int32_t (*SoftReset)(SHT40_Object_t *);
  int32_t (*GetValues)(SHT40_Object_t *, int32_t *, int32_t *);
  int32_t (*EnableLowPower)(SHT40_Object_t *, uint8_t);
  int32_t (*HeaterHPM)(SHT40_Object_t *, int32_t *, int32_t *);
} SHT40_CommonDrv_t;

/**
  * @}
  */

/** @defgroup SHT40_Exported_Constants SHT40 Exported Constants
  * @{
  */
#define SHT40_I2C_BUS           0U
#define SHT40_SPI_3WIRES_BUS    1U

/** SHT40 error codes  **/
#define SHT40_OK                 0
#define SHT40_ERROR             -1

/**
  * @}
  */

/** @addtogroup SHT40_Exported_Functions
  * @{
  */
int32_t SHT40_RegisterBusIO(SHT40_Object_t *pObj, SHT40_IO_t *pIO);
int32_t SHT40_Init(SHT40_Object_t *pObj);
int32_t SHT40_DeInit(SHT40_Object_t *pObj);
int32_t SHT40_ReadID(SHT40_Object_t *pObj, uint8_t *Id);
int32_t SHT40_GetCapabilities(SHT40_Object_t *pObj, SHT40_Capabilities_t *Capabilities);
int32_t SHT40_GetSerial(SHT40_Object_t *pObj, uint32_t *Serial);
int32_t SHT40_SoftReset(SHT40_Object_t *pObj);
int32_t SHT40_GetValues(SHT40_Object_t *pObj, int32_t *Temperature, int32_t *Humidity);
int32_t SHT40_EnableLowPower(SHT40_Object_t *pObj, uint8_t LowPower);
int32_t SHT40_HeaterHPM(SHT40_Object_t *pObj, int32_t *Temperature, int32_t *Humidity);


/**
  * @}
  */

/** @addtogroup SHT40_Exported_Variables
  * @{
  */
extern SHT40_CommonDrv_t SHT40_COMMON_Driver;

/**
  * @}
  */
#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* SHT40_H */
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
