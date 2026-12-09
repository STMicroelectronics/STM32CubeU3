/**
  ******************************************************************************
  * @file    stm32u3a6h_discovery_conf.h
  * @author  MCD Application Team
  * @brief   STM32U3A6H-DK board configuration file.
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

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef STM32U3A6H_DK_CONF_H
#define STM32U3A6H_DK_CONF_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32u3xx.h"
#include "stm32u3xx_hal.h"

/* JOY define */
#define USE_BSP_JOY_FEATURE                 1U

/* COM port usage */
#if defined(USE_VCP_CONNECTION)
#define USE_BSP_COM_FEATURE                  1U
#define USE_COM_LOG                          1U
#else
#define USE_BSP_COM_FEATURE                  0U
#define USE_COM_LOG                          0U
#endif /* USE_VCP_CONNECTION */

/* IRQ priorities */
#define BSP_BUTTON_USER_IT_PRIORITY         1U

/* 48 MHz / 2 / 5 = 4.8 MHz PDM clock; 4.8 MHz / 25 / 4 = 48 kHz PCM. */
#define CMM4030_ADF1_OUTPUT_CLOCK_HZ         4800000U
#define CMM4030_ADF1_PROC_CLOCK_DIVIDER      2U
#define CMM4030_ADF1_OUTPUT_CLOCK_DIVIDER    5U
#define CMM4030_ADF1_FILTER_DECIMATION       25U
#define CMM4030_ADF1_FILTER_GAIN             0

/* I2C1 Frequency in Hz  */
#define BUS_I2C1_FREQUENCY                   100000UL /* Frequency of I2C1 = 100 KHz*/

#define STM32U3A6H_DK_I2C_Init BSP_I2C1_Init
#define STM32U3A6H_DK_I2C_DeInit BSP_I2C1_DeInit
#define STM32U3A6H_DK_I2C_ReadData BSP_I2C1_ReadData
#define STM32U3A6H_DK_I2C_WriteData BSP_I2C1_WriteData

#define STM32U3A6H_DK_GetTick BSP_GetTick

#ifdef __cplusplus
}
#endif

#endif /* STM32U3A6H_DK_CONF_H */
