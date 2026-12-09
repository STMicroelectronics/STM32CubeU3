/**
  ******************************************************************************
  * @file    stm32u3a6h_discovery_conf.h
  * @brief   STM32U3A6H-DK board configuration file.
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

/* Board features ------------------------------------------------------------*/
#define USE_BSP_JOY_FEATURE                 1U
#define USE_ENV_SENSOR_STTS22H_0            1U

#if defined(USE_VCP_CONNECTION)
#define USE_BSP_COM_FEATURE                 1U
#define USE_COM_LOG                         1U
#else
#define USE_BSP_COM_FEATURE                 0U
#define USE_COM_LOG                         0U
#endif /* USE_VCP_CONNECTION */

/* IRQ priorities ------------------------------------------------------------*/
#define BSP_BUTTON_USER_IT_PRIORITY        15U

/* I2C1 frequency in Hz ------------------------------------------------------*/
#define BUS_I2C1_FREQUENCY                  100000UL

#define STM32U3A6H_DK_I2C_Init              BSP_I2C1_Init
#define STM32U3A6H_DK_I2C_DeInit            BSP_I2C1_DeInit
#define STM32U3A6H_DK_I2C_ReadReg           BSP_I2C1_ReadReg
#define STM32U3A6H_DK_I2C_WriteReg          BSP_I2C1_WriteReg
#define STM32U3A6H_DK_I2C_ReadData         BSP_I2C1_ReadData
#define STM32U3A6H_DK_I2C_WriteData        BSP_I2C1_WriteData
#define STM32U3A6H_DK_GetTick               BSP_GetTick

#ifdef __cplusplus
}
#endif

#endif /* STM32U3A6H_DK_CONF_H */