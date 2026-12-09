/**
  ******************************************************************************
  * @file    is25lx512m_conf_template.h
  * @author  MCD Application Team
  * @brief   IS25LX512M OctoSPI memory configuration template file.
  *          This file should be copied to the application folder and renamed
  *          to is25lx512m_conf.h.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE
  * file in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef IS25LX512M_CONF_H
#define IS25LX512M_CONF_H

#ifdef __cplusplus
extern "C" {
#endif

#include "stm32xxxx_hal.h"

/** @addtogroup BSP
  * @{
  */

/** @addtogroup Components
  * @{
  */

/** @addtogroup IS25LX512M
  * @{
  */

#define IS25LX512M_DUMMY_CYCLES_FAST_READ     IS25LX512M_CR_DC_08_CYCLES
#define IS25LX512M_DUMMY_CYCLES_OCTAL_READ    IS25LX512M_CR_DC_13_CYCLES
#define IS25LX512M_DUMMY_CYCLES_OCTAL_REG     IS25LX512M_CR_DC_08_CYCLES
#define IS25LX512M_DRIVER_STRENGTH            IS25LX512M_CR_ODS_50_OHMS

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

#endif /* IS25LX512M_CONF_H */
