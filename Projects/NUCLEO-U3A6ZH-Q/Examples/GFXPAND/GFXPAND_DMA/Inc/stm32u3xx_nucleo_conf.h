/**
  ******************************************************************************
  * @file    stm32u3xx_nucleo_conf.h
  * @author  MCD Application Team
  * @brief   STM32U3xx Nucleo board configuration file.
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

#ifndef STM32U3XX_NUCLEO_CONF_H
#define STM32U3XX_NUCLEO_CONF_H

#ifdef __cplusplus
extern "C" {
#endif

#include "stm32u3xx_hal.h"

#define USE_NUCLEO_144

#define USE_BSP_COM_FEATURE 0U
#define USE_COM_LOG         0U

#define BSP_BUTTON_USER_IT_PRIORITY 15U

#ifdef __cplusplus
}
#endif

#endif /* STM32U3XX_NUCLEO_CONF_H */