/**
  ******************************************************************************
  * @file    stm32u3a6h_discovery_conf.h
  * @author  MCD Application Team
  * @brief   STM32U3A6H-DK board configuration file.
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

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef STM32U3A6H_DK_CONF_H
#define STM32U3A6H_DK_CONF_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32u3xx_hal.h"
#include "stm32u3xx_hal_i2c.h"
#include "stm32u3xx_hal_i3c.h"
#include "stm32u3xx_hal_spi.h"

/** @addtogroup BSP
  * @{
  */

/** @addtogroup STM32U3A6H_DK
  * @{
  */

/** @defgroup STM32U3A6H_DK_CONFIG Config
  * @{
  */

/** @defgroup STM32U3A6H_DK_CONFIG_Exported_Constants Exported Constants
  * @{
  */

/* JOY define */
#define USE_BSP_JOY_FEATURE                 0U

/* COM port usage */
#if defined(USE_VCP_CONNECTION)
#define USE_BSP_COM_FEATURE                 1U
#define USE_COM_LOG                         1U
#else
#define USE_BSP_COM_FEATURE                 0U
#define USE_COM_LOG                         0U
#endif /* USE_VCP_CONNECTION */

/* IRQ priorities */
#define BSP_BUTTON_USER_IT_PRIORITY         1U

/* Bus frequencies in Hz */
#define BUS_I2C1_FREQUENCY                  400000UL
#define BUS_I2C2_FREQUENCY                  100000UL
#define BUS_I2C3_FREQUENCY                  400000UL

#define STM32U3A6H_DK_I2C_Init              BSP_I2C1_Init
#define STM32U3A6H_DK_I2C_DeInit            BSP_I2C1_DeInit
#define STM32U3A6H_DK_I2C_ReadReg           BSP_I2C1_ReadReg
#define STM32U3A6H_DK_I2C_WriteReg          BSP_I2C1_WriteReg

#define STM32U3A6H_DK_GetTick               BSP_GetTick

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

#ifdef __cplusplus
}
#endif

#endif /* STM32U3A6H_DK_CONF_H */
