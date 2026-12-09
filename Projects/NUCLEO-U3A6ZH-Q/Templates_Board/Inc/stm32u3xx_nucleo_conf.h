/**
  ******************************************************************************
  * @file    stm32u3xx_nucleo_conf.h
  * @brief   STM32U3xx Nucleo BSP configuration file.
  ******************************************************************************
  */

#ifndef STM32U3XX_NUCLEO_CONF_H
#define STM32U3XX_NUCLEO_CONF_H

#ifdef __cplusplus
extern "C" {
#endif

#include "stm32u3xx_hal.h"

#define USE_STM32U3XX_NUCLEO
#define USE_NUCLEO_144
#define USE_COM_LOG                         1U
#define USE_BSP_COM_FEATURE                 1U
#define BSP_BUTTON_USER_IT_PRIORITY         15U

#ifdef __cplusplus
}
#endif

#endif /* STM32U3XX_NUCLEO_CONF_H */