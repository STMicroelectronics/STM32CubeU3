/**
  ******************************************************************************
  * @file    stm32u3a6h_discovery_bus.c
  * @author  MCD Application Team
  * @brief   This file provides a set of firmware functions to communicate
  *          with  external devices available on STM32U3A6H-DK board (MB2433) from
  *          STMicroelectronics
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */

/* Includes ------------------------------------------------------------------*/
#include "stm32u3a6h_discovery_bus.h"
#include <string.h>

/** @addtogroup BSP
  * @{
  */

/** @addtogroup STM32U3A6H_DK
  * @{
  */

/** @defgroup STM32U3A6H_DK_BUS BUS
  * @{
  */

/** @defgroup STM32U3A6H_DK_BUS_Private_Constants Private Constants
  * @{
  */
#ifndef I2C_VALID_TIMING_NBR
#define I2C_VALID_TIMING_NBR                 128U
#endif /* I2C_VALID_TIMING_NBR */
#define I2C_SPEED_FREQ_STANDARD                0U    /* 100 kHz */
#define I2C_SPEED_FREQ_FAST                    1U    /* 400 kHz */
#define I2C_SPEED_FREQ_FAST_PLUS               2U    /* 1 MHz */
#define I2C_ANALOG_FILTER_DELAY_MIN            50U   /* ns */
#define I2C_ANALOG_FILTER_DELAY_MAX            260U  /* ns */
#define I2C_USE_ANALOG_FILTER                  1U
#define I2C_DIGITAL_FILTER_COEF                0U
#define I2C_PRESC_MAX                          16U
#define I2C_SCLDEL_MAX                         16U
#define I2C_SDADEL_MAX                         16U
#define I2C_SCLH_MAX                           256U
#define I2C_SCLL_MAX                           256U
#define I3C1_REG_ADDR_MAX_LEN                  2U
#define I3C1_MAX_WRITE_CHUNK_SIZE              256U
#define I3C1_TRANSFER_TIMEOUT                  1000U
#define I2C3_TRANSFER_TIMEOUT                  3000U
#define I3C1_CCC_DISEC                         0x01U
#define I3C1_CCC_RSTDAA                        0x06U
#define I3C1_CCC_SETDASA                       0x87U
#define I3C1_LSM6DSV16X_STATIC_ADDR            0x6BU
#define I3C1_LSM6DSV16X_DYNAMIC_ADDR           0x32U
#define SEC2NSEC                               1000000000UL
/**
  * @}
  */

/** @defgroup STM32U3A6H_DK_BUS_Private_Types Private Types
  * @{
  */
typedef struct
{
  uint32_t freq;       /* Frequency in Hz */
  uint32_t freq_min;   /* Minimum frequency in Hz */
  uint32_t freq_max;   /* Maximum frequency in Hz */
  uint32_t hddat_min;  /* Minimum data hold time in ns */
  uint32_t vddat_max;  /* Maximum data valid time in ns */
  uint32_t sudat_min;  /* Minimum data setup time in ns */
  uint32_t lscl_min;   /* Minimum low period of the SCL clock in ns */
  uint32_t hscl_min;   /* Minimum high period of SCL clock in ns */
  uint32_t trise;      /* Rise time in ns */
  uint32_t tfall;      /* Fall time in ns */
  uint32_t dnf;        /* Digital noise filter coefficient */
} I2C_Charac_t;

typedef struct
{
  uint32_t presc;      /* Timing prescaler */
  uint32_t tscldel;    /* SCL delay */
  uint32_t tsdadel;    /* SDA delay */
  uint32_t sclh;       /* SCL high period */
  uint32_t scll;       /* SCL low period */
} I2C_Timings_t;
/**
  * @}
  */

/** @addtogroup STM32U3A6H_DK_BUS_Private_Constants
  * @{
  */
static const I2C_Charac_t I2C_Charac[] =
{
  [I2C_SPEED_FREQ_STANDARD] =
  {
    .freq = 100000,
    .freq_min = 80000,
    .freq_max = 120000,
    .hddat_min = 0,
    .vddat_max = 3450,
    .sudat_min = 250,
    .lscl_min = 4700,
    .hscl_min = 4000,
    .trise = 640,
    .tfall = 20,
    .dnf = I2C_DIGITAL_FILTER_COEF,
  },
  [I2C_SPEED_FREQ_FAST] =
  {
    .freq = 400000,
    .freq_min = 320000,
    .freq_max = 480000,
    .hddat_min = 0,
    .vddat_max = 900,
    .sudat_min = 100,
    .lscl_min = 1300,
    .hscl_min = 600,
    .trise = 250,
    .tfall = 100,
    .dnf = I2C_DIGITAL_FILTER_COEF,
  },
  [I2C_SPEED_FREQ_FAST_PLUS] =
  {
    .freq = 1000000,
    .freq_min = 800000,
    .freq_max = 1200000,
    .hddat_min = 0,
    .vddat_max = 450,
    .sudat_min = 50,
    .lscl_min = 500,
    .hscl_min = 260,
    .trise = 60,
    .tfall = 100,
    .dnf = I2C_DIGITAL_FILTER_COEF,
  },
};
/**
  * @}
  */

/** @defgroup STM32U3A6H_DK_BUS_Private_Variables Private Variables
  * @{
  */
static I2C_Timings_t I2c_valid_timing[I2C_VALID_TIMING_NBR];
static uint32_t      I2c_valid_timing_nbr = 0;

#if (USE_HAL_I2C_REGISTER_CALLBACKS == 1)
static uint32_t IsI2c1MspCbValid = 0;
#endif /* (USE_HAL_I2C_REGISTER_CALLBACKS == 1) */
static uint32_t I2c1InitCounter = 0;
#if defined(BSP_USE_CMSIS_OS)
static osSemaphoreId BspI2c1Semaphore = 0;
#endif /* BSP_USE_CMSIS_OS */
/* I2C3 separate runtime state */
#if (USE_HAL_I2C_REGISTER_CALLBACKS == 1)
static uint32_t IsI2c3MspCbValid = 0;
#endif /* (USE_HAL_I2C_REGISTER_CALLBACKS == 1) */
static uint32_t I2c3InitCounter = 0;
#if defined(BSP_USE_CMSIS_OS)
static osSemaphoreId BspI2c3Semaphore = 0;
#endif /* BSP_USE_CMSIS_OS */
static uint32_t I3c1InitCounter = 0;
#if defined(BSP_USE_CMSIS_OS)
static osSemaphoreId BspI3c1Semaphore = 0;
#endif /* BSP_USE_CMSIS_OS */
static volatile uint32_t I3c1XferComplete = 0U;
static volatile uint32_t I3c1XferError = 0U;
static volatile uint32_t I3c1DaaComplete = 0U;
static volatile uint32_t I3c1DaaError = 0U;
static uint8_t I3c1Lsm6dsv16xDynamicAddr = 0U;
static volatile uint32_t I3c1DaaHalError = HAL_I3C_ERROR_NONE;
static volatile uint32_t I3c1DaaStatusError = 0U;
static volatile uint32_t I3c1DaaEventStatus = 0U;
static volatile uint64_t I3c1DaaTargetPayload = 0U;
static volatile HAL_StatusTypeDef I3c1DaaSetAddressStatus = HAL_OK;
/**
  * @}
  */

/** @defgroup STM32U3A6H_DK_BUS_Exported_Variables Exported Variables
  * @{
  */
I2C_HandleTypeDef hbus_i2c1;
I2C_HandleTypeDef hbus_i2c3;
static I3C_HandleTypeDef hbus_i3c1;
static uint8_t I3c1TxBuffer[I3C1_REG_ADDR_MAX_LEN + I3C1_MAX_WRITE_CHUNK_SIZE];
/**
  * @}
  */

/** @defgroup STM32U3A6H_DK_BUS_Private_FunctionPrototypes BUS Private FunctionPrototypes
  * @{
  */
static void I2C3_MspInit(I2C_HandleTypeDef *phi2c);
static void I2C3_MspDeInit(I2C_HandleTypeDef *phi2c);
static void I3C1_MspInit(I3C_HandleTypeDef *phi3c);
static void I3C1_MspDeInit(I3C_HandleTypeDef *phi3c);
static int32_t I2C3_WriteReg(uint16_t DevAddr, uint16_t Reg, uint16_t MemAddSize, uint8_t *pData, uint16_t Length);
static int32_t I2C3_ReadReg(uint16_t DevAddr, uint16_t Reg, uint16_t MemAddSize, uint8_t *pData, uint16_t Length);
static int32_t I3C1_WriteReg(uint16_t DevAddr, uint16_t Reg, uint16_t MemAddSize, uint8_t *pData, uint16_t Length);
static int32_t I3C1_ReadReg(uint16_t DevAddr, uint16_t Reg, uint16_t MemAddSize, uint8_t *pData, uint16_t Length);
static int32_t I3C1_WaitForReady(void);
static int32_t I3C1_BootstrapLsm6dsv16x(void);
static uint32_t I2C_GetTiming(uint32_t clock_src_freq, uint32_t i2c_freq);
static uint32_t I2C_Compute_SCLL_SCLH(uint32_t clock_src_freq, uint32_t I2C_speed);
static void     I2C_Compute_PRESC_SCLDEL_SDADEL(uint32_t clock_src_freq, uint32_t I2C_speed);

static void I2C1_MspInit(I2C_HandleTypeDef *phi2c);
static void I2C1_MspDeInit(I2C_HandleTypeDef *phi2c);
static int32_t I2C1_WriteReg(uint16_t DevAddr, uint16_t Reg, uint16_t MemAddSize, uint8_t *pData, uint16_t Length);
static int32_t I2C1_ReadReg(uint16_t DevAddr, uint16_t Reg, uint16_t MemAddSize, uint8_t *pData, uint16_t Length);
/**
  * @}
  */

/** @defgroup STM32U3A6H_DK_BUS_Exported_Functions Exported Functions
  * @{
  */


/**
  * @brief  Initialize I2C3 HAL bus.
  * @retval BSP status.
  */
int32_t BSP_I2C3_Init(void)
{
  int32_t ret = BSP_ERROR_NONE;

  hbus_i2c3.Instance = BUS_I2C3;

  if (I2c3InitCounter == 0U)
  {
    if (HAL_I2C_GetState(&hbus_i2c3) == HAL_I2C_STATE_RESET)
    {
#if defined(BSP_USE_CMSIS_OS)
      if (BspI2c3Semaphore == NULL)
      {
        osSemaphoreDef(BSP_I2C_SEM);
        BspI2c3Semaphore = osSemaphoreCreate(osSemaphore(BSP_I2C_SEM), 1);
      }
#endif /* BSP_USE_CMSIS_OS */
#if (USE_HAL_I2C_REGISTER_CALLBACKS == 0)
  I2C3_MspInit(&hbus_i2c3);
#else
      if (IsI2c3MspCbValid == 0U)
      {
        if (BSP_I2C3_RegisterDefaultMspCallbacks() != BSP_ERROR_NONE)
        {
          ret = BSP_ERROR_MSP_FAILURE;
        }
      }
      if (ret == BSP_ERROR_NONE)
      {
#endif /* (USE_HAL_I2C_REGISTER_CALLBACKS == 0) */
      if (MX_I2C3_Init(&hbus_i2c3, I2C_GetTiming(HAL_RCC_GetPCLK1Freq(), BUS_I2C3_FREQUENCY)) != HAL_OK)
      {
        ret = BSP_ERROR_BUS_FAILURE;
      }
#if (USE_HAL_I2C_REGISTER_CALLBACKS == 1)
      }
#endif /* (USE_HAL_I2C_REGISTER_CALLBACKS == 1) */
    }

    if (ret == BSP_ERROR_NONE)
    {
      I2c3InitCounter++;
    }
  }
  else
  {
    I2c3InitCounter++;
  }

  return ret;
}

/**
  * @brief  De-initialize I2C3 HAL bus.
  * @retval BSP status.
  */
int32_t BSP_I2C3_DeInit(void)
{
  int32_t ret  = BSP_ERROR_NONE;

  if (I2c3InitCounter == 0U)
  {
    return ret;
  }

  I2c3InitCounter--;

  if (I2c3InitCounter == 0U)
  {
#if (USE_HAL_I2C_REGISTER_CALLBACKS == 0)
    I2C3_MspDeInit(&hbus_i2c3);
#endif /* (USE_HAL_I2C_REGISTER_CALLBACKS == 0) */

    if (HAL_I2C_DeInit(&hbus_i2c3) != HAL_OK)
    {
      ret = BSP_ERROR_BUS_FAILURE;
    }
  }

  return ret;
}

/**
  * @brief  Write one or more 8-bit addressed registers over I2C3.
  * @param  DevAddr Device address.
  * @param  Reg Register address.
  * @param  pData Data buffer.
  * @param  Length Number of bytes to write.
  * @retval BSP status.
  */
int32_t BSP_I2C3_WriteReg(uint16_t DevAddr, uint16_t Reg, uint8_t *pData, uint16_t Length)
{
  int32_t ret;
#if defined(BSP_USE_CMSIS_OS)
  osSemaphoreWait(BspI2c3Semaphore, osWaitForever);
#endif /* BSP_USE_CMSIS_OS */
  if (I2C3_WriteReg(DevAddr, Reg, I2C_MEMADD_SIZE_8BIT, pData, Length) == 0)
  {
    ret = BSP_ERROR_NONE;
  }
  else
  {
    if (HAL_I2C_GetError(&hbus_i2c3) == HAL_I2C_ERROR_AF)
    {
      ret = BSP_ERROR_BUS_ACKNOWLEDGE_FAILURE;
    }
    else
    {
      ret =  BSP_ERROR_PERIPH_FAILURE;
    }
  }
#if defined(BSP_USE_CMSIS_OS)
  osSemaphoreRelease(BspI2c3Semaphore);
#endif /* BSP_USE_CMSIS_OS */
  return ret;
}

/**
  * @brief  Read one or more 8-bit addressed registers over I2C3.
  * @param  DevAddr Device address.
  * @param  Reg Register address.
  * @param  pData Data buffer.
  * @param  Length Number of bytes to read.
  * @retval BSP status.
  */
int32_t BSP_I2C3_ReadReg(uint16_t DevAddr, uint16_t Reg, uint8_t *pData, uint16_t Length)
{
  int32_t ret;
#if defined(BSP_USE_CMSIS_OS)
  osSemaphoreWait(BspI2c3Semaphore, osWaitForever);
#endif /* BSP_USE_CMSIS_OS */
  if (I2C3_ReadReg(DevAddr, Reg, I2C_MEMADD_SIZE_8BIT, pData, Length) == 0)
  {
    ret = BSP_ERROR_NONE;
  }
  else
  {
    if (HAL_I2C_GetError(&hbus_i2c3) == HAL_I2C_ERROR_AF)
    {
      ret = BSP_ERROR_BUS_ACKNOWLEDGE_FAILURE;
    }
    else
    {
      ret =  BSP_ERROR_PERIPH_FAILURE;
    }
  }
#if defined(BSP_USE_CMSIS_OS)
  osSemaphoreRelease(BspI2c3Semaphore);
#endif /* BSP_USE_CMSIS_OS */
  return ret;
}

/**
  * @brief  Write one or more 16-bit addressed registers over I2C3.
  * @param  DevAddr Device address.
  * @param  Reg Register address.
  * @param  pData Data buffer.
  * @param  Length Number of bytes to write.
  * @retval BSP status.
  */
int32_t BSP_I2C3_WriteReg16(uint16_t DevAddr, uint16_t Reg, uint8_t *pData, uint16_t Length)
{
  int32_t ret;
#if defined(BSP_USE_CMSIS_OS)
  osSemaphoreWait(BspI2c3Semaphore, osWaitForever);
#endif /* BSP_USE_CMSIS_OS */
  if (I2C3_WriteReg(DevAddr, Reg, I2C_MEMADD_SIZE_16BIT, pData, Length) == 0)
  {
    ret = BSP_ERROR_NONE;
  }
  else
  {
    if (HAL_I2C_GetError(&hbus_i2c3) == HAL_I2C_ERROR_AF)
    {
      ret = BSP_ERROR_BUS_ACKNOWLEDGE_FAILURE;
    }
    else
    {
      ret =  BSP_ERROR_PERIPH_FAILURE;
    }
  }
#if defined(BSP_USE_CMSIS_OS)
  osSemaphoreRelease(BspI2c3Semaphore);
#endif /* BSP_USE_CMSIS_OS */
  return ret;
}

/**
  * @brief  Read one or more 16-bit addressed registers over I2C3.
  * @param  DevAddr Device address.
  * @param  Reg Register address.
  * @param  pData Data buffer.
  * @param  Length Number of bytes to read.
  * @retval BSP status.
  */
int32_t BSP_I2C3_ReadReg16(uint16_t DevAddr, uint16_t Reg, uint8_t *pData, uint16_t Length)
{
  int32_t ret;
#if defined(BSP_USE_CMSIS_OS)
  osSemaphoreWait(BspI2c3Semaphore, osWaitForever);
#endif /* BSP_USE_CMSIS_OS */
  if (I2C3_ReadReg(DevAddr, Reg, I2C_MEMADD_SIZE_16BIT, pData, Length) == 0)
  {
    ret = BSP_ERROR_NONE;
  }
  else
  {
    if (HAL_I2C_GetError(&hbus_i2c3) == HAL_I2C_ERROR_AF)
    {
      ret = BSP_ERROR_BUS_ACKNOWLEDGE_FAILURE;
    }
    else
    {
      ret =  BSP_ERROR_PERIPH_FAILURE;
    }
  }
#if defined(BSP_USE_CMSIS_OS)
  osSemaphoreRelease(BspI2c3Semaphore);
#endif /* BSP_USE_CMSIS_OS */
  return ret;
}

/**
  * @brief  Receive data over I2C3 using the provided memory address size.
  * @param  DevAddr Device address.
  * @param  Reg Register or memory address.
  * @param  MemAddSize Internal memory address size.
  * @param  pData Data buffer.
  * @param  Length Number of bytes to read.
  * @retval BSP status.
  */
int32_t BSP_I2C3_Recv(uint16_t DevAddr, uint16_t Reg, uint16_t MemAddSize, uint8_t *pData, uint16_t Length)
{
  int32_t ret;
#if defined(BSP_USE_CMSIS_OS)
  osSemaphoreWait(BspI2c3Semaphore, osWaitForever);
#endif /* BSP_USE_CMSIS_OS */
  if (I2C3_ReadReg(DevAddr, Reg, MemAddSize, pData, Length) == 0)
  {
    ret = BSP_ERROR_NONE;
  }
  else
  {
    if (HAL_I2C_GetError(&hbus_i2c3) == HAL_I2C_ERROR_AF)
    {
      ret = BSP_ERROR_BUS_ACKNOWLEDGE_FAILURE;
    }
    else
    {
      ret =  BSP_ERROR_PERIPH_FAILURE;
    }
  }
#if defined(BSP_USE_CMSIS_OS)
  osSemaphoreRelease(BspI2c3Semaphore);
#endif /* BSP_USE_CMSIS_OS */
  return ret;
}

/**
  * @brief  Send data over I2C3 using the provided memory address size.
  * @param  DevAddr Device address.
  * @param  Reg Register or memory address.
  * @param  MemAddSize Internal memory address size.
  * @param  pData Data buffer.
  * @param  Length Number of bytes to write.
  * @retval BSP status.
  */
int32_t BSP_I2C3_Send(uint16_t DevAddr, uint16_t Reg, uint16_t MemAddSize, uint8_t *pData, uint16_t Length)
{
  int32_t ret;
#if defined(BSP_USE_CMSIS_OS)
  osSemaphoreWait(BspI2c3Semaphore, osWaitForever);
#endif /* BSP_USE_CMSIS_OS */
  if (I2C3_WriteReg(DevAddr, Reg, MemAddSize, pData, Length) == 0)
  {
    ret = BSP_ERROR_NONE;
  }
  else
  {
    if (HAL_I2C_GetError(&hbus_i2c3) == HAL_I2C_ERROR_AF)
    {
      ret = BSP_ERROR_BUS_ACKNOWLEDGE_FAILURE;
    }
    else
    {
      ret =  BSP_ERROR_PERIPH_FAILURE;
    }
  }
#if defined(BSP_USE_CMSIS_OS)
  osSemaphoreRelease(BspI2c3Semaphore);
#endif /* BSP_USE_CMSIS_OS */
  return ret;
}

/**
  * @brief  Check whether an I2C3 device is ready.
  * @param  DevAddr Device address.
  * @param  Trials Number of readiness trials.
  * @retval BSP status.
  */
int32_t BSP_I2C3_IsReady(uint16_t DevAddr, uint32_t Trials)
{
  int32_t ret = BSP_ERROR_NONE;
#if defined(BSP_USE_CMSIS_OS)
  osSemaphoreWait(BspI2c3Semaphore, osWaitForever);
#endif /* BSP_USE_CMSIS_OS */
  if (HAL_I2C_IsDeviceReady(&hbus_i2c3, DevAddr, Trials, 1000) != HAL_OK)
  {
    ret = BSP_ERROR_BUSY;
  }
#if defined(BSP_USE_CMSIS_OS)
  osSemaphoreRelease(BspI2c3Semaphore);
#endif /* BSP_USE_CMSIS_OS */
  return ret;
}

/**
  * @brief  Initialize I3C1 HAL bus and bootstrap the default target.
  * @retval BSP status.
  */
int32_t BSP_I3C1_Init(void)
{
  int32_t ret = BSP_ERROR_NONE;

  hbus_i3c1.Instance = BUS_I3C1;

  if (I3c1InitCounter == 0U)
  {
    if (HAL_I3C_GetState(&hbus_i3c1) == HAL_I3C_STATE_RESET)
    {
#if defined(BSP_USE_CMSIS_OS)
      if (BspI3c1Semaphore == NULL)
      {
        osSemaphoreDef(BSP_I2C_SEM);
        BspI3c1Semaphore = osSemaphoreCreate(osSemaphore(BSP_I2C_SEM), 1);
      }
#endif /* BSP_USE_CMSIS_OS */
      I3C1_MspInit(&hbus_i3c1);

      if (MX_I3C1_Init(&hbus_i3c1) != HAL_OK)
      {
        ret = BSP_ERROR_BUS_FAILURE;
      }
    }

    if ((ret == BSP_ERROR_NONE) && (I3C1_BootstrapLsm6dsv16x() != BSP_ERROR_NONE))
    {
      ret = BSP_ERROR_BUS_FAILURE;
    }

    if (ret == BSP_ERROR_NONE)
    {
      I3c1InitCounter++;
    }
  }
  else
  {
    I3c1InitCounter++;
  }

  return ret;
}

/**
  * @brief  De-initialize I3C1 HAL bus.
  * @retval BSP status.
  */
int32_t BSP_I3C1_DeInit(void)
{
  int32_t ret = BSP_ERROR_NONE;

  if (I3c1InitCounter == 0U)
  {
    return ret;
  }

  I3c1InitCounter--;

  if (I3c1InitCounter == 0U)
  {
    if (HAL_I3C_DeInit(&hbus_i3c1) != HAL_OK)
    {
      ret = BSP_ERROR_BUS_FAILURE;
    }

#if (USE_HAL_I2C_REGISTER_CALLBACKS == 0)
    I3C1_MspDeInit(&hbus_i3c1);
#endif /* (USE_HAL_I2C_REGISTER_CALLBACKS == 0) */
  }

  return ret;
}

/**
  * @brief  Write one or more 8-bit addressed registers over I3C1.
  * @param  DevAddr Device address.
  * @param  Reg Register address.
  * @param  pData Data buffer.
  * @param  Length Number of bytes to write.
  * @retval BSP status.
  */
int32_t BSP_I3C1_WriteReg(uint16_t DevAddr, uint16_t Reg, uint8_t *pData, uint16_t Length)
{
  int32_t ret;
#if defined(BSP_USE_CMSIS_OS)
  osSemaphoreWait(BspI3c1Semaphore, osWaitForever);
#endif /* BSP_USE_CMSIS_OS */
  if (I3C1_WriteReg(DevAddr, Reg, I2C_MEMADD_SIZE_8BIT, pData, Length) == 0)
  {
    ret = BSP_ERROR_NONE;
  }
  else
  {
    if ((HAL_I3C_GetError(&hbus_i3c1) & (HAL_I3C_ERROR_ADDRESS_NACK | HAL_I3C_ERROR_DATA_NACK)) != 0U)
    {
      ret = BSP_ERROR_BUS_ACKNOWLEDGE_FAILURE;
    }
    else
    {
      ret = BSP_ERROR_PERIPH_FAILURE;
    }
  }
#if defined(BSP_USE_CMSIS_OS)
  osSemaphoreRelease(BspI3c1Semaphore);
#endif /* BSP_USE_CMSIS_OS */
  return ret;
}

/**
  * @brief  Read one or more 8-bit addressed registers over I3C1.
  * @param  DevAddr Device address.
  * @param  Reg Register address.
  * @param  pData Data buffer.
  * @param  Length Number of bytes to read.
  * @retval BSP status.
  */
int32_t BSP_I3C1_ReadReg(uint16_t DevAddr, uint16_t Reg, uint8_t *pData, uint16_t Length)
{
  int32_t ret;
#if defined(BSP_USE_CMSIS_OS)
  osSemaphoreWait(BspI3c1Semaphore, osWaitForever);
#endif /* BSP_USE_CMSIS_OS */
  if (I3C1_ReadReg(DevAddr, Reg, I2C_MEMADD_SIZE_8BIT, pData, Length) == 0)
  {
    ret = BSP_ERROR_NONE;
  }
  else
  {
    if ((HAL_I3C_GetError(&hbus_i3c1) & (HAL_I3C_ERROR_ADDRESS_NACK | HAL_I3C_ERROR_DATA_NACK)) != 0U)
    {
      ret = BSP_ERROR_BUS_ACKNOWLEDGE_FAILURE;
    }
    else
    {
      ret = BSP_ERROR_PERIPH_FAILURE;
    }
  }
#if defined(BSP_USE_CMSIS_OS)
  osSemaphoreRelease(BspI3c1Semaphore);
#endif /* BSP_USE_CMSIS_OS */
  return ret;
}

/**
  * @brief  Write one or more 16-bit addressed registers over I3C1.
  * @param  DevAddr Device address.
  * @param  Reg Register address.
  * @param  pData Data buffer.
  * @param  Length Number of bytes to write.
  * @retval BSP status.
  */
int32_t BSP_I3C1_WriteReg16(uint16_t DevAddr, uint16_t Reg, uint8_t *pData, uint16_t Length)
{
  int32_t ret;
#if defined(BSP_USE_CMSIS_OS)
  osSemaphoreWait(BspI3c1Semaphore, osWaitForever);
#endif /* BSP_USE_CMSIS_OS */
  if (I3C1_WriteReg(DevAddr, Reg, I2C_MEMADD_SIZE_16BIT, pData, Length) == 0)
  {
    ret = BSP_ERROR_NONE;
  }
  else
  {
    if ((HAL_I3C_GetError(&hbus_i3c1) & (HAL_I3C_ERROR_ADDRESS_NACK | HAL_I3C_ERROR_DATA_NACK)) != 0U)
    {
      ret = BSP_ERROR_BUS_ACKNOWLEDGE_FAILURE;
    }
    else
    {
      ret = BSP_ERROR_PERIPH_FAILURE;
    }
  }
#if defined(BSP_USE_CMSIS_OS)
  osSemaphoreRelease(BspI3c1Semaphore);
#endif /* BSP_USE_CMSIS_OS */
  return ret;
}

/**
  * @brief  Read one or more 16-bit addressed registers over I3C1.
  * @param  DevAddr Device address.
  * @param  Reg Register address.
  * @param  pData Data buffer.
  * @param  Length Number of bytes to read.
  * @retval BSP status.
  */
int32_t BSP_I3C1_ReadReg16(uint16_t DevAddr, uint16_t Reg, uint8_t *pData, uint16_t Length)
{
  int32_t ret;
#if defined(BSP_USE_CMSIS_OS)
  osSemaphoreWait(BspI3c1Semaphore, osWaitForever);
#endif /* BSP_USE_CMSIS_OS */
  if (I3C1_ReadReg(DevAddr, Reg, I2C_MEMADD_SIZE_16BIT, pData, Length) == 0)
  {
    ret = BSP_ERROR_NONE;
  }
  else
  {
    if ((HAL_I3C_GetError(&hbus_i3c1) & (HAL_I3C_ERROR_ADDRESS_NACK | HAL_I3C_ERROR_DATA_NACK)) != 0U)
    {
      ret = BSP_ERROR_BUS_ACKNOWLEDGE_FAILURE;
    }
    else
    {
      ret = BSP_ERROR_PERIPH_FAILURE;
    }
  }
#if defined(BSP_USE_CMSIS_OS)
  osSemaphoreRelease(BspI3c1Semaphore);
#endif /* BSP_USE_CMSIS_OS */
  return ret;
}

/**
  * @brief  Receive data over I3C1 using the provided memory address size.
  * @param  DevAddr Device address.
  * @param  Reg Register or memory address.
  * @param  MemAddSize Internal memory address size.
  * @param  pData Data buffer.
  * @param  Length Number of bytes to read.
  * @retval BSP status.
  */
int32_t BSP_I3C1_Recv(uint16_t DevAddr, uint16_t Reg, uint16_t MemAddSize, uint8_t *pData, uint16_t Length)
{
  int32_t ret;
#if defined(BSP_USE_CMSIS_OS)
  osSemaphoreWait(BspI3c1Semaphore, osWaitForever);
#endif /* BSP_USE_CMSIS_OS */
  if (I3C1_ReadReg(DevAddr, Reg, MemAddSize, pData, Length) == 0)
  {
    ret = BSP_ERROR_NONE;
  }
  else
  {
    if ((HAL_I3C_GetError(&hbus_i3c1) & (HAL_I3C_ERROR_ADDRESS_NACK | HAL_I3C_ERROR_DATA_NACK)) != 0U)
    {
      ret = BSP_ERROR_BUS_ACKNOWLEDGE_FAILURE;
    }
    else
    {
      ret = BSP_ERROR_PERIPH_FAILURE;
    }
  }
#if defined(BSP_USE_CMSIS_OS)
  osSemaphoreRelease(BspI3c1Semaphore);
#endif /* BSP_USE_CMSIS_OS */
  return ret;
}

/**
  * @brief  Send data over I3C1 using the provided memory address size.
  * @param  DevAddr Device address.
  * @param  Reg Register or memory address.
  * @param  MemAddSize Internal memory address size.
  * @param  pData Data buffer.
  * @param  Length Number of bytes to write.
  * @retval BSP status.
  */
int32_t BSP_I3C1_Send(uint16_t DevAddr, uint16_t Reg, uint16_t MemAddSize, uint8_t *pData, uint16_t Length)
{
  int32_t ret;
#if defined(BSP_USE_CMSIS_OS)
  osSemaphoreWait(BspI3c1Semaphore, osWaitForever);
#endif /* BSP_USE_CMSIS_OS */
  if (I3C1_WriteReg(DevAddr, Reg, MemAddSize, pData, Length) == 0)
  {
    ret = BSP_ERROR_NONE;
  }
  else
  {
    if ((HAL_I3C_GetError(&hbus_i3c1) & (HAL_I3C_ERROR_ADDRESS_NACK | HAL_I3C_ERROR_DATA_NACK)) != 0U)
    {
      ret = BSP_ERROR_BUS_ACKNOWLEDGE_FAILURE;
    }
    else
    {
      ret = BSP_ERROR_PERIPH_FAILURE;
    }
  }
#if defined(BSP_USE_CMSIS_OS)
  osSemaphoreRelease(BspI3c1Semaphore);
#endif /* BSP_USE_CMSIS_OS */
  return ret;
}

/**
  * @brief  Check whether the default I3C1 target is ready.
  * @param  DevAddr Device address.
  * @param  Trials Number of readiness trials.
  * @retval BSP status.
  */
int32_t BSP_I3C1_IsReady(uint16_t DevAddr, uint32_t Trials)
{
  int32_t ret = BSP_ERROR_NONE;
#if defined(BSP_USE_CMSIS_OS)
  osSemaphoreWait(BspI3c1Semaphore, osWaitForever);
#endif /* BSP_USE_CMSIS_OS */
  UNUSED(DevAddr);
  if ((I3c1Lsm6dsv16xDynamicAddr == 0U) ||
      (HAL_I3C_Ctrl_IsDeviceI3C_Ready(&hbus_i3c1, I3c1Lsm6dsv16xDynamicAddr,
                                       Trials, I3C1_TRANSFER_TIMEOUT) != HAL_OK))
  {
    ret = BSP_ERROR_BUSY;
  }
#if defined(BSP_USE_CMSIS_OS)
  osSemaphoreRelease(BspI3c1Semaphore);
#endif /* BSP_USE_CMSIS_OS */
  return ret;
}

/**
  * @brief  Handles I3C1 event interrupts.
  * @retval None
  */
void BSP_I3C1_EV_IRQHandler(void)
{
  HAL_I3C_EV_IRQHandler(&hbus_i3c1);
}

/**
  * @brief  Handles I3C1 error interrupts and preserves bootstrap diagnostics.
  * @retval None
  */
void BSP_I3C1_ER_IRQHandler(void)
{
  if (hbus_i3c1.State == HAL_I3C_STATE_BUSY_DAA)
  {
    I3c1DaaEventStatus = I3C1->EVR;
    I3c1DaaStatusError = I3C1->SER;
  }

  HAL_I3C_ER_IRQHandler(&hbus_i3c1);
}

#if (USE_HAL_I2C_REGISTER_CALLBACKS == 1)
int32_t BSP_I2C3_RegisterDefaultMspCallbacks(void)
{
  int32_t ret = BSP_ERROR_NONE;
#if defined(BSP_USE_CMSIS_OS)
  osSemaphoreWait(BspI2c3Semaphore, osWaitForever);
#endif /* BSP_USE_CMSIS_OS */
  __HAL_I2C_RESET_HANDLE_STATE(&hbus_i2c3);

  if (HAL_I2C_RegisterCallback(&hbus_i2c3, HAL_I2C_MSPINIT_CB_ID, I2C3_MspInit) != HAL_OK)
  {
    ret = BSP_ERROR_PERIPH_FAILURE;
  }
  else if (HAL_I2C_RegisterCallback(&hbus_i2c3, HAL_I2C_MSPDEINIT_CB_ID, I2C3_MspDeInit) != HAL_OK)
  {
    ret = BSP_ERROR_PERIPH_FAILURE;
  }
  else
  {
    IsI2c3MspCbValid = 1U;
  }
#if defined(BSP_USE_CMSIS_OS)
  osSemaphoreRelease(BspI2c3Semaphore);
#endif /* BSP_USE_CMSIS_OS */
  return ret;
}

int32_t BSP_I2C3_RegisterMspCallbacks(BSP_I2C_Cb_t *Callback)
{
  int32_t ret = BSP_ERROR_NONE;
#if defined(BSP_USE_CMSIS_OS)
  osSemaphoreWait(BspI2c3Semaphore, osWaitForever);
#endif /* BSP_USE_CMSIS_OS */
  __HAL_I2C_RESET_HANDLE_STATE(&hbus_i2c3);

  if (HAL_I2C_RegisterCallback(&hbus_i2c3, HAL_I2C_MSPINIT_CB_ID, Callback->MspInitCallback) != HAL_OK)
  {
    ret = BSP_ERROR_PERIPH_FAILURE;
  }
  else if (HAL_I2C_RegisterCallback(&hbus_i2c3, HAL_I2C_MSPDEINIT_CB_ID, Callback->MspDeInitCallback) != HAL_OK)
  {
    ret = BSP_ERROR_PERIPH_FAILURE;
  }
  else
  {
    IsI2c3MspCbValid = 1U;
  }
#if defined(BSP_USE_CMSIS_OS)
  osSemaphoreRelease(BspI2c3Semaphore);
#endif /* BSP_USE_CMSIS_OS */
  return ret;
}
#endif /* USE_HAL_I2C_REGISTER_CALLBACKS */

__weak HAL_StatusTypeDef MX_I2C3_Init(I2C_HandleTypeDef *hI2c, uint32_t timing)
{
  HAL_StatusTypeDef status = HAL_OK;

  hI2c->Init.Timing           = timing;
  hI2c->Init.OwnAddress1      = 0;
  hI2c->Init.AddressingMode   = I2C_ADDRESSINGMODE_7BIT;
  hI2c->Init.DualAddressMode  = I2C_DUALADDRESS_DISABLE;
  hI2c->Init.OwnAddress2      = 0;
  hI2c->Init.OwnAddress2Masks = I2C_OA2_NOMASK;
  hI2c->Init.GeneralCallMode  = I2C_GENERALCALL_DISABLE;
  hI2c->Init.NoStretchMode    = I2C_NOSTRETCH_DISABLE;

  if (HAL_I2C_Init(hI2c) != HAL_OK)
  {
    status = HAL_ERROR;
  }
  else
  {
    uint32_t analog_filter;

    analog_filter = I2C_ANALOGFILTER_ENABLE;
    if (HAL_I2CEx_ConfigAnalogFilter(hI2c, analog_filter) != HAL_OK)
    {
      status = HAL_ERROR;
    }
    else if (HAL_I2CEx_ConfigDigitalFilter(hI2c, I2C_DIGITAL_FILTER_COEF) != HAL_OK)
    {
      status = HAL_ERROR;
    }
  }

  return status;
}

__weak HAL_StatusTypeDef MX_I3C1_Init(I3C_HandleTypeDef *hI3c)
{
  HAL_StatusTypeDef status;
  RCC_PeriphCLKInitTypeDef periph_clk_init = {0};
  I3C_FifoConfTypeDef fifo_config = {0};
  I3C_CtrlConfTypeDef ctrl_config = {0};

  periph_clk_init.PeriphClockSelection = RCC_PERIPHCLK_I3C1;
  periph_clk_init.I3c1ClockSelection = RCC_I3C1CLKSOURCE_PCLK1;
  if (HAL_RCCEx_PeriphCLKConfig(&periph_clk_init) != HAL_OK)
  {
    return HAL_ERROR;
  }

  hI3c->Mode = HAL_I3C_MODE_CONTROLLER;
  hI3c->Init.CtrlBusCharacteristic.SDAHoldTime = HAL_I3C_SDA_HOLD_TIME_0_5;
  hI3c->Init.CtrlBusCharacteristic.WaitTime = HAL_I3C_OWN_ACTIVITY_STATE_0;
  hI3c->Init.CtrlBusCharacteristic.SCLPPLowDuration = 0x2f;
  hI3c->Init.CtrlBusCharacteristic.SCLI3CHighDuration = 0x2f;
  hI3c->Init.CtrlBusCharacteristic.SCLODLowDuration = 0x2f;
  hI3c->Init.CtrlBusCharacteristic.SCLI2CHighDuration = 0x00;
  hI3c->Init.CtrlBusCharacteristic.BusFreeDuration = 0x14;
  hI3c->Init.CtrlBusCharacteristic.BusIdleDuration = 0x5e;

  status = HAL_I3C_Init(hI3c);
  if (status != HAL_OK)
  {
    return status;
  }

  fifo_config.RxFifoThreshold = HAL_I3C_RXFIFO_THRESHOLD_1_4;
  fifo_config.TxFifoThreshold = HAL_I3C_TXFIFO_THRESHOLD_1_4;
  fifo_config.ControlFifo = HAL_I3C_CONTROLFIFO_DISABLE;
  fifo_config.StatusFifo = HAL_I3C_STATUSFIFO_DISABLE;

  status = HAL_I3C_SetConfigFifo(hI3c, &fifo_config);
  if (status != HAL_OK)
  {
    return status;
  }

  ctrl_config.DynamicAddr = 0;
  ctrl_config.StallTime = 0x00;
  ctrl_config.HotJoinAllowed = DISABLE;
  ctrl_config.ACKI2CAddrState = DISABLE;
  ctrl_config.ACKI2CWriteState = DISABLE;
  ctrl_config.ACKI2CReadState = DISABLE;
  ctrl_config.ACKStallState = DISABLE;
  ctrl_config.CCCStallState = DISABLE;
  ctrl_config.TxStallState = DISABLE;
  ctrl_config.RxStallState = DISABLE;
  ctrl_config.HighKeeperSDA = DISABLE;

  return HAL_I3C_Ctrl_Config(hI3c, &ctrl_config);
}

/**
  * @brief  Delay function
  * @retval Tick value
  */
int32_t BSP_GetTick(void)
{
  return (int32_t)HAL_GetTick();
}

/**
  * @}
  */

/** @defgroup STM32U3A6H_DK_BUS_Private_Functions Private Functions
  * @{
  */
/**
  * @brief  Compute I2C timing according current I2C clock source and required I2C clock.
  * @param  clock_src_freq I2C clock source in Hz.
  * @param  i2c_freq Required I2C clock in Hz.
  * @retval I2C timing or 0 in case of error.
  */
static uint32_t I2C_GetTiming(uint32_t clock_src_freq, uint32_t i2c_freq)
{
  uint32_t ret = 0;
  uint32_t speed;
  uint32_t idx;

  if ((clock_src_freq != 0U) && (i2c_freq != 0U))
  {
    for (speed = 0 ; speed <= (uint32_t)I2C_SPEED_FREQ_FAST_PLUS ; speed++)
    {
      if ((i2c_freq >= I2C_Charac[speed].freq_min) &&
          (i2c_freq <= I2C_Charac[speed].freq_max))
      {
        I2C_Compute_PRESC_SCLDEL_SDADEL(clock_src_freq, speed);
        idx = I2C_Compute_SCLL_SCLH(clock_src_freq, speed);

        if (idx < I2C_VALID_TIMING_NBR)
        {
          ret = ((I2c_valid_timing[idx].presc  & 0x0FU) << 28) |  \
                ((I2c_valid_timing[idx].tscldel & 0x0FU) << 20) | \
                ((I2c_valid_timing[idx].tsdadel & 0x0FU) << 16) | \
                ((I2c_valid_timing[idx].sclh & 0xFFU) << 8) |     \
                ((I2c_valid_timing[idx].scll & 0xFFU) << 0);
        }
        break;
      }
    }
  }

  return ret;
}

/**
  * @brief  Compute PRESC, SCLDEL and SDADEL.
  * @param  clock_src_freq I2C source clock in HZ.
  * @param  I2C_speed I2C frequency (index).
  * @retval None.
  */
static void I2C_Compute_PRESC_SCLDEL_SDADEL(uint32_t clock_src_freq, uint32_t I2C_speed)
{
  uint32_t prev_presc = I2C_PRESC_MAX;
  uint32_t ti2cclk;
  int32_t  tsdadel_min;
  int32_t  tsdadel_max;
  int32_t  tscldel_min;
  uint32_t presc;
  uint32_t scldel;
  uint32_t sdadel;
  uint32_t tafdel_min;
  uint32_t tafdel_max;

  ti2cclk   = (SEC2NSEC + (clock_src_freq / 2U)) / clock_src_freq;

  tafdel_min = I2C_ANALOG_FILTER_DELAY_MIN;
  tafdel_max = I2C_ANALOG_FILTER_DELAY_MAX;

  /* tDNF = DNF x tI2CCLK
     tPRESC = (PRESC+1) x tI2CCLK
     SDADEL >= {tf +tHD;DAT(min) - tAF(min) - tDNF - [3 x tI2CCLK]} / tPRESC
     SDADEL <= {tVD;DAT(max) - tr - tAF(max) - tDNF- [4 x tI2CCLK]} / tPRESC */

  tsdadel_min = (int32_t)I2C_Charac[I2C_speed].tfall + (int32_t)I2C_Charac[I2C_speed].hddat_min -
                (int32_t)tafdel_min - (int32_t)(((int32_t)I2C_Charac[I2C_speed].dnf + 3) * (int32_t)ti2cclk);

  tsdadel_max = (int32_t)I2C_Charac[I2C_speed].vddat_max - (int32_t)I2C_Charac[I2C_speed].trise -
                (int32_t)tafdel_max - (int32_t)(((int32_t)I2C_Charac[I2C_speed].dnf + 4) * (int32_t)ti2cclk);


  /* {[tr+ tSU;DAT(min)] / [tPRESC]} - 1 <= SCLDEL */
  tscldel_min = (int32_t)I2C_Charac[I2C_speed].trise + (int32_t)I2C_Charac[I2C_speed].sudat_min;

  if (tsdadel_min <= 0)
  {
    tsdadel_min = 0;
  }

  if (tsdadel_max <= 0)
  {
    tsdadel_max = 0;
  }

  for (presc = 0; presc < I2C_PRESC_MAX; presc++)
  {
    for (scldel = 0; scldel < I2C_SCLDEL_MAX; scldel++)
    {
      /* TSCLDEL = (SCLDEL+1) * (PRESC+1) * TI2CCLK */
      uint32_t tscldel = (scldel + 1U) * (presc + 1U) * ti2cclk;

      if (tscldel >= (uint32_t)tscldel_min)
      {
        for (sdadel = 0; sdadel < I2C_SDADEL_MAX; sdadel++)
        {
          /* TSDADEL = SDADEL * (PRESC+1) * TI2CCLK */
          uint32_t tsdadel = (sdadel * (presc + 1U)) * ti2cclk;

          if ((tsdadel >= (uint32_t)tsdadel_min) && (tsdadel <= (uint32_t)tsdadel_max))
          {
            if (presc != prev_presc)
            {
              I2c_valid_timing[I2c_valid_timing_nbr].presc = presc;
              I2c_valid_timing[I2c_valid_timing_nbr].tscldel = scldel;
              I2c_valid_timing[I2c_valid_timing_nbr].tsdadel = sdadel;
              prev_presc = presc;
              I2c_valid_timing_nbr ++;

              if (I2c_valid_timing_nbr >= I2C_VALID_TIMING_NBR)
              {
                return;
              }
            }
          }
        }
      }
    }
  }
}

/**
  * @brief  Calculate SCLL and SCLH and find best configuration.
  * @param  clock_src_freq I2C source clock in HZ.
  * @param  I2C_speed I2C frequency (index).
  * @retval config index (0 to I2C_VALID_TIMING_NBR], 0xFFFFFFFF for no valid config.
  */
static uint32_t I2C_Compute_SCLL_SCLH(uint32_t clock_src_freq, uint32_t I2C_speed)
{
  uint32_t ret = 0xFFFFFFFFU;
  uint32_t ti2cclk;
  uint32_t ti2cspeed;
  uint32_t prev_error;
  uint32_t dnf_delay;
  uint32_t clk_min;
  uint32_t clk_max;
  uint32_t scll;
  uint32_t sclh;
  uint32_t tafdel_min;

  ti2cclk   = (SEC2NSEC + (clock_src_freq / 2U)) / clock_src_freq;
  ti2cspeed   = (SEC2NSEC + (I2C_Charac[I2C_speed].freq / 2U)) / I2C_Charac[I2C_speed].freq;

  tafdel_min = I2C_ANALOG_FILTER_DELAY_MIN;

  /* tDNF = DNF x tI2CCLK */
  dnf_delay = I2C_Charac[I2C_speed].dnf * ti2cclk;

  clk_max = SEC2NSEC / I2C_Charac[I2C_speed].freq_min;
  clk_min = SEC2NSEC / I2C_Charac[I2C_speed].freq_max;

  prev_error = ti2cspeed;

  for (uint32_t count = 0; count < I2c_valid_timing_nbr; count++)
  {
    /* tPRESC = (PRESC+1) x tI2CCLK*/
    uint32_t tpresc = (I2c_valid_timing[count].presc + 1U) * ti2cclk;

    for (scll = 0; scll < I2C_SCLL_MAX; scll++)
    {
      /* tLOW(min) <= tAF(min) + tDNF + 2 x tI2CCLK + [(SCLL+1) x tPRESC ] */
      uint32_t tscl_l = tafdel_min + dnf_delay + (2U * ti2cclk) + ((scll + 1U) * tpresc);


      /* The I2CCLK period tI2CCLK must respect the following conditions:
      tI2CCLK < (tLOW - tfilters) / 4 and tI2CCLK < tHIGH */
      if ((tscl_l > I2C_Charac[I2C_speed].lscl_min) && (ti2cclk < ((tscl_l - tafdel_min - dnf_delay) / 4U)))
      {
        for (sclh = 0; sclh < I2C_SCLH_MAX; sclh++)
        {
          /* tHIGH(min) <= tAF(min) + tDNF + 2 x tI2CCLK + [(SCLH+1) x tPRESC] */
          uint32_t tscl_h = tafdel_min + dnf_delay + (2U * ti2cclk) + ((sclh + 1U) * tpresc);

          /* tSCL = tf + tLOW + tr + tHIGH */
          uint32_t tscl = tscl_l + tscl_h + I2C_Charac[I2C_speed].trise + I2C_Charac[I2C_speed].tfall;

          if ((tscl >= clk_min) &&
              (tscl <= clk_max) &&
              (tscl_h >= I2C_Charac[I2C_speed].hscl_min) &&
              (ti2cclk < tscl_h))
          {
            int32_t error = (int32_t)tscl - (int32_t)ti2cspeed;

            if (error < 0)
            {
              error = -error;
            }

            /* look for the timings with the lowest clock error */
            if ((uint32_t)error < prev_error)
            {
              prev_error = (uint32_t)error;
              I2c_valid_timing[count].scll = scll;
              I2c_valid_timing[count].sclh = sclh;
              ret = count;
            }
          }
        }
      }
    }
  }

  return ret;
}

/**
  * @brief  Initializes I2C MSP.
  * @param  phi2c  I2C handler
  * @retval None
  */
/**
  * @brief  Initializes I2C3 MSP.
  * @param  phi2c  I2C handler
  * @retval None
  */
static void I2C3_MspInit(I2C_HandleTypeDef *phi2c)
{
  GPIO_InitTypeDef  gpio_init_structure;

  UNUSED(phi2c);
  /* Enable VddIO2 for GPIOG (required before using GPIOG pins) */
  __HAL_RCC_PWR_CLK_ENABLE();
  HAL_PWREx_EnableVddIO2();

  BUS_I2C3_SCL_GPIO_CLK_ENABLE();
  BUS_I2C3_SDA_GPIO_CLK_ENABLE();

  /* Configure I2C SCL */
  gpio_init_structure.Pin       = BUS_I2C3_SCL_PIN;
  gpio_init_structure.Mode      = GPIO_MODE_AF_OD;
  gpio_init_structure.Pull      = GPIO_PULLUP;
  gpio_init_structure.Speed     = GPIO_SPEED_FREQ_MEDIUM;
  gpio_init_structure.Alternate = BUS_I2C3_SCL_AF;
  HAL_GPIO_Init(BUS_I2C3_SCL_GPIO_PORT, &gpio_init_structure);

  /* Configure I2C SDA */
  gpio_init_structure.Pin       = BUS_I2C3_SDA_PIN;
  gpio_init_structure.Mode      = GPIO_MODE_AF_OD;
  gpio_init_structure.Pull      = GPIO_PULLUP;
  gpio_init_structure.Speed     = GPIO_SPEED_FREQ_MEDIUM;
  gpio_init_structure.Alternate = BUS_I2C3_SDA_AF;
  HAL_GPIO_Init(BUS_I2C3_SDA_GPIO_PORT, &gpio_init_structure);

  /* Enable and reset peripheral clock */
  BUS_I2C3_CLK_ENABLE();
  BUS_I2C3_FORCE_RESET();
  BUS_I2C3_RELEASE_RESET();
}

/**
  * @brief  DeInitializes I2C MSP.
  * @param  phi2c  I2C handler
  * @retval None
  */
static void I2C1_MspDeInit(I2C_HandleTypeDef *phi2c)
{
  /* Prevent unused argument(s) compilation warning */
  UNUSED(phi2c);

  HAL_GPIO_DeInit(BUS_I2C1_SCL_GPIO_PORT, BUS_I2C1_SCL_PIN);
  HAL_GPIO_DeInit(BUS_I2C1_SDA_GPIO_PORT, BUS_I2C1_SDA_PIN);

  /* Disable I2C clock */
  BUS_I2C1_CLK_DISABLE();
}

/**
  * @brief  DeInitializes I2C3 MSP.
  * @param  phi2c  I2C handler
  * @retval None
  */
static void I2C3_MspDeInit(I2C_HandleTypeDef *phi2c)
{
  /* Prevent unused argument(s) compilation warning */
  UNUSED(phi2c);

  HAL_GPIO_DeInit(BUS_I2C3_SCL_GPIO_PORT, BUS_I2C3_SCL_PIN);
  HAL_GPIO_DeInit(BUS_I2C3_SDA_GPIO_PORT, BUS_I2C3_SDA_PIN);

  BUS_I2C3_CLK_DISABLE();
}

/**
  * @brief  Initializes I3C1 MSP.
  * @param  phi3c  I3C handler
  * @retval None
  */
static void I3C1_MspInit(I3C_HandleTypeDef *phi3c)
{
  GPIO_InitTypeDef gpio_init_structure;

  UNUSED(phi3c);
  /* Enable VddIO2 for GPIOG (required before using GPIOG pins) */
  __HAL_RCC_PWR_CLK_ENABLE();
  HAL_PWREx_EnableVddIO2();

  BUS_I3C1_SCL_GPIO_CLK_ENABLE();
  BUS_I3C1_SDA_GPIO_CLK_ENABLE();
  BUS_I3C1_CLK_ENABLE();
  BUS_I3C1_FORCE_RESET();
  BUS_I3C1_RELEASE_RESET();

  gpio_init_structure.Pin = BUS_I3C1_SDA_PIN;
  gpio_init_structure.Mode = GPIO_MODE_AF_PP;
  gpio_init_structure.Pull = GPIO_NOPULL;
  gpio_init_structure.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
  gpio_init_structure.Alternate = BUS_I3C1_SDA_AF;
  HAL_GPIO_Init(BUS_I3C1_SDA_GPIO_PORT, &gpio_init_structure);

  gpio_init_structure.Pin = BUS_I3C1_SCL_PIN;
  gpio_init_structure.Alternate = BUS_I3C1_SCL_AF;
  HAL_GPIO_Init(BUS_I3C1_SCL_GPIO_PORT, &gpio_init_structure);

  HAL_Delay(1);

  HAL_NVIC_DisableIRQ(I3C1_EV_IRQn);
  HAL_NVIC_DisableIRQ(I3C1_ER_IRQn);
  HAL_NVIC_ClearPendingIRQ(I3C1_EV_IRQn);
  HAL_NVIC_ClearPendingIRQ(I3C1_ER_IRQn);
  HAL_NVIC_SetPriority(I3C1_EV_IRQn, 0U, 0U);
  HAL_NVIC_EnableIRQ(I3C1_EV_IRQn);
  HAL_NVIC_SetPriority(I3C1_ER_IRQn, 0U, 0U);
  HAL_NVIC_EnableIRQ(I3C1_ER_IRQn);
}

/**
  * @brief  DeInitializes I3C1 MSP.
  * @param  phi3c  I3C handler
  * @retval None
  */
static void I3C1_MspDeInit(I3C_HandleTypeDef *phi3c)
{
  UNUSED(phi3c);

  HAL_GPIO_DeInit(BUS_I3C1_SDA_GPIO_PORT, BUS_I3C1_SDA_PIN);
  HAL_GPIO_DeInit(BUS_I3C1_SCL_GPIO_PORT, BUS_I3C1_SCL_PIN);

  HAL_NVIC_DisableIRQ(I3C1_EV_IRQn);
  HAL_NVIC_DisableIRQ(I3C1_ER_IRQn);

  BUS_I3C1_CLK_DISABLE();
}

/**
  * @brief  Write a value in a register of the device through BUS using I2C3.
  */
static int32_t I2C3_WriteReg(uint16_t DevAddr, uint16_t Reg, uint16_t MemAddSize, uint8_t *pData, uint16_t Length)
{
  if (HAL_I2C_Mem_Write(&hbus_i2c3, DevAddr, Reg, MemAddSize, pData, Length, I2C3_TRANSFER_TIMEOUT) == HAL_OK)
  {
    return BSP_ERROR_NONE;
  }

  return BSP_ERROR_BUS_FAILURE;
}

/**
  * @brief  Read a register of the device through BUS using I2C3
  */
static int32_t I2C3_ReadReg(uint16_t DevAddr, uint16_t Reg, uint16_t MemAddSize, uint8_t *pData, uint16_t Length)
{
  if (HAL_I2C_Mem_Read(&hbus_i2c3, DevAddr, Reg, MemAddSize, pData, Length, I2C3_TRANSFER_TIMEOUT) == HAL_OK)
  {
    return BSP_ERROR_NONE;
  }

  return BSP_ERROR_BUS_FAILURE;
}

/**
  * @brief  Write a value in a register of the device through the logical I3C1-side bus.
  * @param  DevAddr    Device address on Bus.
  * @param  MemAddSize Size of internal memory address
  * @param  Reg        The target register address to write
  * @param  pData      The target register value to be written
  * @param  Length     data length in bytes
  * @retval BSP status
  */
static int32_t I3C1_WriteReg(uint16_t DevAddr, uint16_t Reg, uint16_t MemAddSize, uint8_t *pData, uint16_t Length)
{
  uint32_t offset = 0U;
  uint32_t reg_size;
  uint8_t target_addr;
  uint32_t transfer_option;

  if ((MemAddSize != I2C_MEMADD_SIZE_8BIT) && (MemAddSize != I2C_MEMADD_SIZE_16BIT))
  {
    return BSP_ERROR_BUS_FAILURE;
  }

  if (I3C1_WaitForReady() != BSP_ERROR_NONE)
  {
    return BSP_ERROR_BUS_FAILURE;
  }

  if (I3c1Lsm6dsv16xDynamicAddr == 0U)
  {
    return BSP_ERROR_BUS_FAILURE;
  }

  reg_size = (MemAddSize == I2C_MEMADD_SIZE_16BIT) ? 2U : 1U;
  UNUSED(DevAddr);
  target_addr = I3c1Lsm6dsv16xDynamicAddr;
  transfer_option = I3C_PRIVATE_WITH_ARB_STOP;

  while (offset < Length)
  {
    I3C_PrivateTypeDef private_desc;
    I3C_XferTypeDef xfer_data = {0};
    uint32_t control_buffer[1];
    uint32_t chunk_length = Length - offset;
    uint16_t current_reg = (uint16_t)(Reg + offset);

    if (chunk_length > I3C1_MAX_WRITE_CHUNK_SIZE)
    {
      chunk_length = I3C1_MAX_WRITE_CHUNK_SIZE;
    }

    if (reg_size == 2U)
    {
      I3c1TxBuffer[0] = (uint8_t)(current_reg >> 8);
      I3c1TxBuffer[1] = (uint8_t)current_reg;
    }
    else
    {
      I3c1TxBuffer[0] = (uint8_t)current_reg;
    }

    if (chunk_length > 0U)
    {
      memcpy(&I3c1TxBuffer[reg_size], &pData[offset], chunk_length);
    }

    private_desc.TargetAddr = target_addr;
    private_desc.TxBuf.pBuffer = I3c1TxBuffer;
    private_desc.TxBuf.Size = reg_size + chunk_length;
    private_desc.RxBuf.pBuffer = NULL;
    private_desc.RxBuf.Size = 0U;
    private_desc.Direction = HAL_I3C_DIRECTION_WRITE;

    xfer_data.CtrlBuf.pBuffer = control_buffer;
    xfer_data.CtrlBuf.Size = 1U;
    xfer_data.TxBuf.pBuffer = I3c1TxBuffer;
    xfer_data.TxBuf.Size = reg_size + chunk_length;

    if ((HAL_I3C_AddDescToFrame(&hbus_i3c1, NULL, &private_desc, &xfer_data, 1U, transfer_option) != HAL_OK) ||
        (HAL_I3C_Ctrl_Transmit(&hbus_i3c1, &xfer_data, I3C1_TRANSFER_TIMEOUT) != HAL_OK))
    {
      return BSP_ERROR_BUS_FAILURE;
    }

    offset += chunk_length;
  }

  if (Length == 0U)
  {
    I3C_PrivateTypeDef private_desc;
    I3C_XferTypeDef xfer_data = {0};
    uint32_t control_buffer[1];

    if (reg_size == 2U)
    {
      I3c1TxBuffer[0] = (uint8_t)(Reg >> 8);
      I3c1TxBuffer[1] = (uint8_t)Reg;
    }
    else
    {
      I3c1TxBuffer[0] = (uint8_t)Reg;
    }

    private_desc.TargetAddr = target_addr;
    private_desc.TxBuf.pBuffer = I3c1TxBuffer;
    private_desc.TxBuf.Size = reg_size;
    private_desc.RxBuf.pBuffer = NULL;
    private_desc.RxBuf.Size = 0U;
    private_desc.Direction = HAL_I3C_DIRECTION_WRITE;

    xfer_data.CtrlBuf.pBuffer = control_buffer;
    xfer_data.CtrlBuf.Size = 1U;
    xfer_data.TxBuf.pBuffer = I3c1TxBuffer;
    xfer_data.TxBuf.Size = reg_size;

    if ((HAL_I3C_AddDescToFrame(&hbus_i3c1, NULL, &private_desc, &xfer_data, 1U, transfer_option) != HAL_OK) ||
        (HAL_I3C_Ctrl_Transmit(&hbus_i3c1, &xfer_data, I3C1_TRANSFER_TIMEOUT) != HAL_OK))
    {
      return BSP_ERROR_BUS_FAILURE;
    }
  }

  return BSP_ERROR_NONE;
}

/**
  * @brief  Read a register of the device through I3C1.
  * @param  DevAddr    Device address on BUS
  * @param  MemAddSize Size of internal memory address
  * @param  Reg        The target register address to read
  * @param  pData      The target register value to be read
  * @param  Length     data length in bytes
  * @retval BSP status
  */
static int32_t I3C1_ReadReg(uint16_t DevAddr, uint16_t Reg, uint16_t MemAddSize, uint8_t *pData, uint16_t Length)
{
  uint32_t offset = 0U;
  uint32_t reg_size;
  uint8_t target_addr;
  uint32_t transfer_option;

  if ((MemAddSize != I2C_MEMADD_SIZE_8BIT) && (MemAddSize != I2C_MEMADD_SIZE_16BIT))
  {
    return BSP_ERROR_BUS_FAILURE;
  }

  if (I3C1_WaitForReady() != BSP_ERROR_NONE)
  {
    return BSP_ERROR_BUS_FAILURE;
  }

  if (I3c1Lsm6dsv16xDynamicAddr == 0U)
  {
    return BSP_ERROR_BUS_FAILURE;
  }

  reg_size = (MemAddSize == I2C_MEMADD_SIZE_16BIT) ? 2U : 1U;
  UNUSED(DevAddr);
  target_addr = I3c1Lsm6dsv16xDynamicAddr;
  transfer_option = I3C_PRIVATE_WITH_ARB_RESTART;

  while (offset < Length)
  {
    I3C_PrivateTypeDef private_desc[2];
    I3C_XferTypeDef xfer_data = {0};
    uint32_t control_buffer[2];
    uint32_t chunk_length = Length - offset;
    uint16_t current_reg = (uint16_t)(Reg + offset);
    uint32_t tickstart;

    if (chunk_length > I3C1_MAX_WRITE_CHUNK_SIZE)
    {
      chunk_length = I3C1_MAX_WRITE_CHUNK_SIZE;
    }

    if (reg_size == 2U)
    {
      I3c1TxBuffer[0] = (uint8_t)(current_reg >> 8);
      I3c1TxBuffer[1] = (uint8_t)current_reg;
    }
    else
    {
      I3c1TxBuffer[0] = (uint8_t)current_reg;
    }

    private_desc[0].TargetAddr = target_addr;
    private_desc[0].TxBuf.pBuffer = I3c1TxBuffer;
    private_desc[0].TxBuf.Size = reg_size;
    private_desc[0].RxBuf.pBuffer = NULL;
    private_desc[0].RxBuf.Size = 0U;
    private_desc[0].Direction = HAL_I3C_DIRECTION_WRITE;

    private_desc[1].TargetAddr = target_addr;
    private_desc[1].TxBuf.pBuffer = NULL;
    private_desc[1].TxBuf.Size = 0U;
    private_desc[1].RxBuf.pBuffer = &pData[offset];
    private_desc[1].RxBuf.Size = chunk_length;
    private_desc[1].Direction = HAL_I3C_DIRECTION_READ;

    xfer_data.CtrlBuf.pBuffer = control_buffer;
    xfer_data.CtrlBuf.Size = 2U;
    xfer_data.TxBuf.pBuffer = I3c1TxBuffer;
    xfer_data.TxBuf.Size = reg_size;
    xfer_data.RxBuf.pBuffer = &pData[offset];
    xfer_data.RxBuf.Size = chunk_length;

    I3c1XferComplete = 0U;
    I3c1XferError = 0U;
    HAL_NVIC_DisableIRQ(I3C1_EV_IRQn);
    HAL_NVIC_DisableIRQ(I3C1_ER_IRQn);
    HAL_NVIC_ClearPendingIRQ(I3C1_EV_IRQn);
    HAL_NVIC_ClearPendingIRQ(I3C1_ER_IRQn);

    if ((HAL_I3C_AddDescToFrame(&hbus_i3c1, NULL, private_desc, &xfer_data, 2U, transfer_option) != HAL_OK) ||
        (HAL_I3C_Ctrl_MultipleTransfer_IT(&hbus_i3c1, &xfer_data) != HAL_OK))
    {
      return BSP_ERROR_BUS_FAILURE;
    }

    tickstart = HAL_GetTick();
    while ((I3c1XferComplete == 0U) && (I3c1XferError == 0U))
    {
      if (__HAL_I3C_GET_FLAG(&hbus_i3c1, HAL_I3C_FLAG_ERRF) == SET)
      {
        HAL_I3C_ER_IRQHandler(&hbus_i3c1);
      }
      else
      {
        HAL_I3C_EV_IRQHandler(&hbus_i3c1);
      }

      if ((HAL_GetTick() - tickstart) > I3C1_TRANSFER_TIMEOUT)
      {
        return BSP_ERROR_BUS_FAILURE;
      }
    }

    if (I3c1XferError != 0U)
    {
      return BSP_ERROR_BUS_FAILURE;
    }

    offset += chunk_length;
  }

  return BSP_ERROR_NONE;
}

/**
  * @brief  Waits for I3C1 to become ready for a new transfer.
  * @retval BSP status
  */
static int32_t I3C1_WaitForReady(void)
{
  uint32_t tickstart = HAL_GetTick();
  HAL_I3C_StateTypeDef state;

  do
  {
    state = HAL_I3C_GetState(&hbus_i3c1);
    if ((state == HAL_I3C_STATE_READY) || (state == HAL_I3C_STATE_LISTEN))
    {
      return BSP_ERROR_NONE;
    }

    if (state == HAL_I3C_STATE_RESET)
    {
      return BSP_ERROR_BUS_FAILURE;
    }
  } while ((HAL_GetTick() - tickstart) <= I3C1_TRANSFER_TIMEOUT);

  return BSP_ERROR_BUSY;
}

/**
  * @brief  Assigns the LSM6DSV16X native I3C dynamic address from its static address.
  * @retval BSP status
  */
static int32_t I3C1_BootstrapLsm6dsv16x(void)
{
  static uint8_t disec_data[] = {0x08U};
  static uint8_t dynamic_address_data[] =
  {
    I3C1_LSM6DSV16X_DYNAMIC_ADDR << 1U
  };
  I3C_CCCTypeDef broadcast_ccc[] =
  {
    {0U, I3C1_CCC_DISEC, {disec_data, sizeof(disec_data)}, HAL_I3C_DIRECTION_WRITE},
    {0U, I3C1_CCC_RSTDAA, {NULL, 0U}, HAL_I3C_DIRECTION_WRITE}
  };
  I3C_CCCTypeDef setdasa_ccc[] =
  {
    {I3C1_LSM6DSV16X_STATIC_ADDR, I3C1_CCC_SETDASA,
     {dynamic_address_data, sizeof(dynamic_address_data)}, HAL_I3C_DIRECTION_WRITE}
  };
  I3C_XferTypeDef xfer_data = {0};
  uint32_t control_buffer[2];
  uint8_t ccc_tx_buffer[1] = {0U};
  uint32_t tickstart;

  I3c1DaaComplete = 0U;
  I3c1DaaError = 0U;
  I3c1Lsm6dsv16xDynamicAddr = 0U;
  I3c1DaaHalError = HAL_I3C_ERROR_NONE;
  I3c1DaaStatusError = 0U;
  I3c1DaaEventStatus = 0U;
  I3c1DaaTargetPayload = 0U;
  I3c1DaaSetAddressStatus = HAL_OK;

  xfer_data.CtrlBuf.pBuffer = control_buffer;
  xfer_data.CtrlBuf.Size = 2U;
  xfer_data.TxBuf.pBuffer = ccc_tx_buffer;
  xfer_data.TxBuf.Size = sizeof(ccc_tx_buffer);

  if ((HAL_I3C_AddDescToFrame(&hbus_i3c1, broadcast_ccc, NULL, &xfer_data,
                              2U, I3C_BROADCAST_WITHOUT_DEFBYTE_RESTART) != HAL_OK) ||
      (HAL_I3C_Ctrl_TransmitCCC_IT(&hbus_i3c1, &xfer_data) != HAL_OK))
  {
    return BSP_ERROR_BUS_FAILURE;
  }

  tickstart = HAL_GetTick();
  while ((HAL_I3C_GetState(&hbus_i3c1) != HAL_I3C_STATE_READY) && (I3c1DaaError == 0U))
  {
    if ((HAL_GetTick() - tickstart) > I3C1_TRANSFER_TIMEOUT)
    {
      return BSP_ERROR_BUS_FAILURE;
    }
  }

  if (I3c1DaaError != 0U)
  {
    return BSP_ERROR_BUS_FAILURE;
  }

  xfer_data.CtrlBuf.pBuffer = control_buffer;
  xfer_data.CtrlBuf.Size = 2U;
  xfer_data.TxBuf.pBuffer = dynamic_address_data;
  xfer_data.TxBuf.Size = sizeof(dynamic_address_data);

  if ((HAL_I3C_AddDescToFrame(&hbus_i3c1, setdasa_ccc, NULL, &xfer_data,
                              1U, I3C_DIRECT_WITHOUT_DEFBYTE_STOP) != HAL_OK) ||
      (HAL_I3C_Ctrl_TransmitCCC_IT(&hbus_i3c1, &xfer_data) != HAL_OK))
  {
    return BSP_ERROR_BUS_FAILURE;
  }

  tickstart = HAL_GetTick();
  while ((HAL_I3C_GetState(&hbus_i3c1) != HAL_I3C_STATE_READY) && (I3c1DaaError == 0U))
  {
    if ((HAL_GetTick() - tickstart) > I3C1_TRANSFER_TIMEOUT)
    {
      return BSP_ERROR_BUS_FAILURE;
    }
  }

  if (I3c1DaaError != 0U)
  {
    return BSP_ERROR_BUS_FAILURE;
  }

  I3c1Lsm6dsv16xDynamicAddr = I3C1_LSM6DSV16X_DYNAMIC_ADDR;
  I3c1DaaComplete = 1U;
  return BSP_ERROR_NONE;
}

/**
  * @brief  Handles I3C1 multiple-transfer completion.
  * @param  hi3c I3C handle that completed the transfer.
  * @retval None
  */
void HAL_I3C_CtrlMultipleXferCpltCallback(I3C_HandleTypeDef *hi3c)
{
  if (hi3c == &hbus_i3c1)
  {
    I3c1XferComplete = 1U;
  }
}

/**
  * @brief  Captures I3C1 transfer errors and bootstrap diagnostics.
  * @param  hi3c I3C handle that reported the error.
  * @retval None
  */
void HAL_I3C_ErrorCallback(I3C_HandleTypeDef *hi3c)
{
  if (hi3c == &hbus_i3c1)
  {
    I3c1XferError = 1U;
    I3c1DaaHalError = hi3c->ErrorCode;
    I3c1DaaError = 1U;
  }
}


/**
  * @brief  Initializes I2C HAL.
  * @retval BSP status
  */
int32_t BSP_I2C1_Init(void)
{
  int32_t ret = BSP_ERROR_NONE;

  hbus_i2c1.Instance = BUS_I2C1;

  if (I2c1InitCounter == 0U)
  {
    I2c1InitCounter++;

    if (HAL_I2C_GetState(&hbus_i2c1) == HAL_I2C_STATE_RESET)
    {
#if defined(BSP_USE_CMSIS_OS)
      if (BspI2c1Semaphore == NULL)
      {
        /* Create semaphore to prevent multiple I2C access */
        osSemaphoreDef(BSP_I2C_SEM);
        BspI2c1Semaphore = osSemaphoreCreate(osSemaphore(BSP_I2C_SEM), 1);
      }
#endif /* BSP_USE_CMSIS_OS */
#if (USE_HAL_I2C_REGISTER_CALLBACKS == 0)
      /* Init the I2C1 Msp */
      I2C1_MspInit(&hbus_i2c1);
#else
      if (IsI2c1MspCbValid == 0U)
      {
        if (BSP_I2C1_RegisterDefaultMspCallbacks() != BSP_ERROR_NONE)
        {
          ret = BSP_ERROR_MSP_FAILURE;
        }
      }
      if (ret == BSP_ERROR_NONE)
      {
#endif /* (USE_HAL_I2C_REGISTER_CALLBACKS == 0) */
      if (MX_I2C1_Init(&hbus_i2c1, I2C_GetTiming(HAL_RCC_GetPCLK1Freq(), BUS_I2C1_FREQUENCY)) != HAL_OK)
      {
        ret = BSP_ERROR_BUS_FAILURE;
      }
#if (USE_HAL_I2C_REGISTER_CALLBACKS == 1)
      }
#endif /* (USE_HAL_I2C_REGISTER_CALLBACKS == 1) */
    }
  }

  return ret;
}

/**
  * @brief  DeInitializes I2C HAL.
  * @retval BSP status
  */
int32_t BSP_I2C1_DeInit(void)
{
  int32_t ret  = BSP_ERROR_NONE;

  I2c1InitCounter--;

  if (I2c1InitCounter == 0U)
  {
#if (USE_HAL_I2C_REGISTER_CALLBACKS == 0)
    I2C1_MspDeInit(&hbus_i2c1);
#endif /* (USE_HAL_I2C_REGISTER_CALLBACKS == 0) */

    /* Init the I2C */
    if (HAL_I2C_DeInit(&hbus_i2c1) != HAL_OK)
    {
      ret = BSP_ERROR_BUS_FAILURE;
    }
  }

  return ret;
}

/**
  * @brief  MX I2C1 initialization.
  * @param  hI2c I2C handle
  * @param  timing I2C timing
  * @retval HAL status
  */
__weak HAL_StatusTypeDef MX_I2C1_Init(I2C_HandleTypeDef *hI2c, uint32_t timing)
{
  HAL_StatusTypeDef status = HAL_OK;

  hI2c->Init.Timing           = timing;
  hI2c->Init.OwnAddress1      = 0;
  hI2c->Init.AddressingMode   = I2C_ADDRESSINGMODE_7BIT;
  hI2c->Init.DualAddressMode  = I2C_DUALADDRESS_DISABLE;
  hI2c->Init.OwnAddress2      = 0;
  hI2c->Init.OwnAddress2Masks = I2C_OA2_NOMASK;
  hI2c->Init.GeneralCallMode  = I2C_GENERALCALL_DISABLE;
  hI2c->Init.NoStretchMode    = I2C_NOSTRETCH_DISABLE;

  if (HAL_I2C_Init(hI2c) != HAL_OK)
  {
    status = HAL_ERROR;
  }
  else
  {
    uint32_t analog_filter;

    analog_filter = I2C_ANALOGFILTER_ENABLE;
    if (HAL_I2CEx_ConfigAnalogFilter(hI2c, analog_filter) != HAL_OK)
    {
      status = HAL_ERROR;
    }
    else
    {
      if (HAL_I2CEx_ConfigDigitalFilter(hI2c, I2C_DIGITAL_FILTER_COEF) != HAL_OK)
      {
        status = HAL_ERROR;
      }
    }
  }

  return status;
}

/**
  * @brief  Write a 8bit value in a register of the device through BUS.
  * @param  DevAddr Device address on Bus.
  * @param  Reg    The target register address to write
  * @param  pData  The target register value to be written
  * @param  Length buffer size to be written
  * @retval BSP status
  */
int32_t BSP_I2C1_WriteReg(uint16_t DevAddr, uint16_t Reg, uint8_t *pData, uint16_t Length)
{
  int32_t ret;
#if defined(BSP_USE_CMSIS_OS)
  /* Get semaphore to prevent multiple I2C access */
  osSemaphoreWait(BspI2c1Semaphore, osWaitForever);
#endif /* BSP_USE_CMSIS_OS */
  if (I2C1_WriteReg(DevAddr, Reg, I2C_MEMADD_SIZE_8BIT, pData, Length) == 0)
  {
    ret = BSP_ERROR_NONE;
  }
  else
  {
    if (HAL_I2C_GetError(&hbus_i2c1) == HAL_I2C_ERROR_AF)
    {
      ret = BSP_ERROR_BUS_ACKNOWLEDGE_FAILURE;
    }
    else
    {
      ret =  BSP_ERROR_PERIPH_FAILURE;
    }
  }
#if defined(BSP_USE_CMSIS_OS)
  /* Release semaphore to prevent multiple I2C access */
  osSemaphoreRelease(BspI2c1Semaphore);
#endif /* BSP_USE_CMSIS_OS */
  return ret;
}

/**
  * @brief  Read a 8bit register of the device through BUS
  * @param  DevAddr Device address on BUS
  * @param  Reg     The target register address to read
  * @param  pData   Pointer to data buffer
  * @param  Length  Length of the data
  * @retval BSP status
  */
int32_t BSP_I2C1_ReadReg(uint16_t DevAddr, uint16_t Reg, uint8_t *pData, uint16_t Length)
{
  int32_t ret;
#if defined(BSP_USE_CMSIS_OS)
  /* Get semaphore to prevent multiple I2C access */
  osSemaphoreWait(BspI2c1Semaphore, osWaitForever);
#endif /* BSP_USE_CMSIS_OS */
  if (I2C1_ReadReg(DevAddr, Reg, I2C_MEMADD_SIZE_8BIT, pData, Length) == 0)
  {
    ret = BSP_ERROR_NONE;
  }
  else
  {
    if (HAL_I2C_GetError(&hbus_i2c1) == HAL_I2C_ERROR_AF)
    {
      ret = BSP_ERROR_BUS_ACKNOWLEDGE_FAILURE;
    }
    else
    {
      ret =  BSP_ERROR_PERIPH_FAILURE;
    }
  }
#if defined(BSP_USE_CMSIS_OS)
  /* Release semaphore to prevent multiple I2C access */
  osSemaphoreRelease(BspI2c1Semaphore);
#endif /* BSP_USE_CMSIS_OS */
  return ret;
}

/**
  * @brief  Write a 16bit value in a register of the device through BUS.
  * @param  DevAddr Device address on Bus.
  * @param  Reg    The target register address to write
  * @param  pData  The target register value to be written
  * @param  Length buffer size to be written
  * @retval BSP status
  */
int32_t BSP_I2C1_WriteReg16(uint16_t DevAddr, uint16_t Reg, uint8_t *pData, uint16_t Length)
{
  int32_t ret;
#if defined(BSP_USE_CMSIS_OS)
  /* Get semaphore to prevent multiple I2C access */
  osSemaphoreWait(BspI2c1Semaphore, osWaitForever);
#endif /* BSP_USE_CMSIS_OS */
  if (I2C1_WriteReg(DevAddr, Reg, I2C_MEMADD_SIZE_16BIT, pData, Length) == 0)
  {
    ret = BSP_ERROR_NONE;
  }
  else
  {
    if (HAL_I2C_GetError(&hbus_i2c1) == HAL_I2C_ERROR_AF)
    {
      ret = BSP_ERROR_BUS_ACKNOWLEDGE_FAILURE;
    }
    else
    {
      ret =  BSP_ERROR_PERIPH_FAILURE;
    }
  }
#if defined(BSP_USE_CMSIS_OS)
  /* Release semaphore to prevent multiple I2C access */
  osSemaphoreRelease(BspI2c1Semaphore);
#endif /* BSP_USE_CMSIS_OS */
  return ret;
}

/**
  * @brief  Read a 16bit register of the device through BUS
  * @param  DevAddr Device address on BUS
  * @param  Reg     The target register address to read
  * @param  pData   Pointer to data buffer
  * @param  Length  Length of the data
  * @retval BSP status
  */
int32_t BSP_I2C1_ReadReg16(uint16_t DevAddr, uint16_t Reg, uint8_t *pData, uint16_t Length)
{
  int32_t ret;
#if defined(BSP_USE_CMSIS_OS)
  /* Get semaphore to prevent multiple I2C access */
  osSemaphoreWait(BspI2c1Semaphore, osWaitForever);
#endif /* BSP_USE_CMSIS_OS */
  if (I2C1_ReadReg(DevAddr, Reg, I2C_MEMADD_SIZE_16BIT, pData, Length) == 0)
  {
    ret = BSP_ERROR_NONE;
  }
  else
  {
    if (HAL_I2C_GetError(&hbus_i2c1) == HAL_I2C_ERROR_AF)
    {
      ret = BSP_ERROR_BUS_ACKNOWLEDGE_FAILURE;
    }
    else
    {
      ret =  BSP_ERROR_PERIPH_FAILURE;
    }
  }
#if defined(BSP_USE_CMSIS_OS)
  /* Release semaphore to prevent multiple I2C access */
  osSemaphoreRelease(BspI2c1Semaphore);
#endif /* BSP_USE_CMSIS_OS */
  return ret;
}

/**
  * @brief  Write some 8bit data through BUS.
  * @param  DevAddr Device address on Bus.
  * @param  pData  The target data to be written
  * @param  Length buffer size to be written
  * @retval BSP status
  */
int32_t BSP_I2C1_WriteData(uint16_t DevAddr, uint8_t *pData, uint16_t Length)
{
  int32_t ret;
#if defined(BSP_USE_CMSIS_OS)
  /* Get semaphore to prevent multiple I2C access */
  osSemaphoreWait(BspI2c1Semaphore, osWaitForever);
#endif /* BSP_USE_CMSIS_OS */
  if (HAL_I2C_Master_Transmit(&hbus_i2c1, DevAddr, pData, Length, 1000) == 0)
  {
    ret = BSP_ERROR_NONE;
  }
  else
  {
    if (HAL_I2C_GetError(&hbus_i2c1) == HAL_I2C_ERROR_AF)
    {
      ret = BSP_ERROR_BUS_ACKNOWLEDGE_FAILURE;
    }
    else
    {
      ret =  BSP_ERROR_PERIPH_FAILURE;
    }
  }
#if defined(BSP_USE_CMSIS_OS)
  /* Release semaphore to prevent multiple I2C access */
  osSemaphoreRelease(BspI2c1Semaphore);
#endif /* BSP_USE_CMSIS_OS */
  return ret;
}

/**
  * @brief  Read some 8bit data through BUS.
  * @param  DevAddr Device address on BUS
  * @param  pData   Pointer to data buffer
  * @param  Length  Length of the data
  * @retval BSP status
  */
int32_t BSP_I2C1_ReadData(uint16_t DevAddr, uint8_t *pData, uint16_t Length)
{
  int32_t ret;
#if defined(BSP_USE_CMSIS_OS)
  /* Get semaphore to prevent multiple I2C access */
  osSemaphoreWait(BspI2c1Semaphore, osWaitForever);
#endif /* BSP_USE_CMSIS_OS */
  if (HAL_I2C_Master_Receive(&hbus_i2c1, DevAddr, pData, Length, 1000) == 0)
  {
    ret = BSP_ERROR_NONE;
  }
  else
  {
    if (HAL_I2C_GetError(&hbus_i2c1) == HAL_I2C_ERROR_AF)
    {
      ret = BSP_ERROR_BUS_ACKNOWLEDGE_FAILURE;
    }
    else
    {
      ret =  BSP_ERROR_PERIPH_FAILURE;
    }
  }
#if defined(BSP_USE_CMSIS_OS)
  /* Release semaphore to prevent multiple I2C access */
  osSemaphoreRelease(BspI2c1Semaphore);
#endif /* BSP_USE_CMSIS_OS */
  return ret;
}

/**
  * @brief  Checks if target device is ready for communication.
  * @note   This function is used with Memory devices
  * @param  DevAddr  Target device address
  * @param  Trials      Number of trials
  * @retval BSP status
  */
int32_t BSP_I2C1_IsReady(uint16_t DevAddr, uint32_t Trials)
{
  int32_t ret = BSP_ERROR_NONE;
#if defined(BSP_USE_CMSIS_OS)
  /* Get semaphore to prevent multiple I2C access */
  osSemaphoreWait(BspI2c1Semaphore, osWaitForever);
#endif /* BSP_USE_CMSIS_OS */
  if (HAL_I2C_IsDeviceReady(&hbus_i2c1, DevAddr, Trials, 1000) != HAL_OK)
  {
    ret = BSP_ERROR_BUSY;
  }
#if defined(BSP_USE_CMSIS_OS)
  /* Release semaphore to prevent multiple I2C access */
  osSemaphoreRelease(BspI2c1Semaphore);
#endif /* BSP_USE_CMSIS_OS */
  return ret;
}

#if (USE_HAL_I2C_REGISTER_CALLBACKS == 1)
/**
  * @brief Register Default I2C1 Bus Msp Callbacks
  * @retval BSP status
  */
int32_t BSP_I2C1_RegisterDefaultMspCallbacks(void)
{
  int32_t ret = BSP_ERROR_NONE;
#if defined(BSP_USE_CMSIS_OS)
  /* Get semaphore to prevent multiple I2C access */
  osSemaphoreWait(BspI2c1Semaphore, osWaitForever);
#endif /* BSP_USE_CMSIS_OS */
  __HAL_I2C_RESET_HANDLE_STATE(&hbus_i2c1);

  /* Register default MspInit/MspDeInit Callback */
  if (HAL_I2C_RegisterCallback(&hbus_i2c1, HAL_I2C_MSPINIT_CB_ID, I2C1_MspInit) != HAL_OK)
  {
    ret = BSP_ERROR_PERIPH_FAILURE;
  }
  else if (HAL_I2C_RegisterCallback(&hbus_i2c1, HAL_I2C_MSPDEINIT_CB_ID, I2C1_MspDeInit) != HAL_OK)
  {
    ret = BSP_ERROR_PERIPH_FAILURE;
  }
  else
  {
    IsI2c1MspCbValid = 1U;
  }
#if defined(BSP_USE_CMSIS_OS)
  /* Release semaphore to prevent multiple I2C access */
  osSemaphoreRelease(BspI2c1Semaphore);
#endif /* BSP_USE_CMSIS_OS */
  /* BSP status */
  return ret;
}

/**
  * @brief Register I2C1 Bus Msp Callback registering
  * @param Callbacks     pointer to I2C1 MspInit/MspDeInit callback functions
  * @retval BSP status
  */
int32_t BSP_I2C1_RegisterMspCallbacks(BSP_I2C_Cb_t *Callback)
{
  int32_t ret = BSP_ERROR_NONE;
#if defined(BSP_USE_CMSIS_OS)
  /* Get semaphore to prevent multiple I2C access */
  osSemaphoreWait(BspI2c1Semaphore, osWaitForever);
#endif /* BSP_USE_CMSIS_OS */
  __HAL_I2C_RESET_HANDLE_STATE(&hbus_i2c1);

  /* Register MspInit/MspDeInit Callbacks */
  if (HAL_I2C_RegisterCallback(&hbus_i2c1, HAL_I2C_MSPINIT_CB_ID, Callback->MspInitCallback) != HAL_OK)
  {
    ret = BSP_ERROR_PERIPH_FAILURE;
  }
  else if (HAL_I2C_RegisterCallback(&hbus_i2c1, HAL_I2C_MSPDEINIT_CB_ID, Callback->MspDeInitCallback) != HAL_OK)
  {
    ret = BSP_ERROR_PERIPH_FAILURE;
  }
  else
  {
    IsI2c1MspCbValid = 1U;
  }
#if defined(BSP_USE_CMSIS_OS)
  /* Release semaphore to prevent multiple I2C access */
  osSemaphoreRelease(BspI2c1Semaphore);
#endif /* BSP_USE_CMSIS_OS */
  /* BSP status */
  return ret;
}
#endif /* USE_HAL_I2C_REGISTER_CALLBACKS */

/**
  * @brief  Initializes I2C MSP.
  * @param  phi2c  I2C handler
  * @retval None
  */
static void I2C1_MspInit(I2C_HandleTypeDef *phi2c)
{
  GPIO_InitTypeDef  gpio_init_structure;

  /* Prevent unused argument(s) compilation warning */
  UNUSED(phi2c);

  /* PB6&PB7 - I2C1 */
  /*** Configure the GPIOs ***/
  /* Enable SCL GPIO clock */
  BUS_I2C1_SCL_GPIO_CLK_ENABLE();
  /* Enable SDA GPIO clock */
  BUS_I2C1_SDA_GPIO_CLK_ENABLE();

  /* Configure I2C Tx as alternate function */
  gpio_init_structure.Pin       = BUS_I2C1_SCL_PIN;
  gpio_init_structure.Mode      = GPIO_MODE_AF_OD;
  gpio_init_structure.Pull      = GPIO_NOPULL;
  gpio_init_structure.Speed     = GPIO_SPEED_FREQ_MEDIUM;
  gpio_init_structure.Alternate = BUS_I2C1_SCL_AF;
  HAL_GPIO_Init(BUS_I2C1_SCL_GPIO_PORT, &gpio_init_structure);

  /* Configure I2C Rx as alternate function */
  gpio_init_structure.Pin       = BUS_I2C1_SDA_PIN;
  gpio_init_structure.Mode      = GPIO_MODE_AF_OD;
  gpio_init_structure.Pull      = GPIO_NOPULL;
  gpio_init_structure.Speed     = GPIO_SPEED_FREQ_MEDIUM;
  gpio_init_structure.Alternate = BUS_I2C1_SDA_AF;
  HAL_GPIO_Init(BUS_I2C1_SDA_GPIO_PORT, &gpio_init_structure);

  /*** Configure the I2C peripheral ***/
  /* Enable I2C clock */
  BUS_I2C1_CLK_ENABLE();

  /* Force the I2C peripheral clock reset */
  BUS_I2C1_FORCE_RESET();

  /* Release the I2C peripheral clock reset */
  BUS_I2C1_RELEASE_RESET();
}

/**
  * @brief  Write a value in a register of the device through BUS.
  * @param  DevAddr    Device address on Bus.
  * @param  MemAddSize Size of internal memory address
  * @param  Reg        The target register address to write
  * @param  pData      The target register value to be written
  * @param  Length     data length in bytes
  * @retval BSP status
  */
static int32_t I2C1_WriteReg(uint16_t DevAddr, uint16_t Reg, uint16_t MemAddSize, uint8_t *pData, uint16_t Length)
{
  if (HAL_I2C_Mem_Write(&hbus_i2c1, DevAddr, Reg, MemAddSize, pData, Length, 1000) == HAL_OK)
  {
    return BSP_ERROR_NONE;
  }

  return BSP_ERROR_BUS_FAILURE;
}

/**
  * @brief  Read a register of the device through BUS
  * @param  DevAddr    Device address on BUS
  * @param  MemAddSize Size of internal memory address
  * @param  Reg        The target register address to read
  * @param  pData      The target register value to be read
  * @param  Length     data length in bytes
  * @retval BSP status
  */
static int32_t I2C1_ReadReg(uint16_t DevAddr, uint16_t Reg, uint16_t MemAddSize, uint8_t *pData, uint16_t Length)
{
  if (HAL_I2C_Mem_Read(&hbus_i2c1, DevAddr, Reg, MemAddSize, pData, Length, 1000) == HAL_OK)
  {
    return BSP_ERROR_NONE;
  }

  return BSP_ERROR_BUS_FAILURE;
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
