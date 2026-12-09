/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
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
/* USER CODE END Header */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32u3xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "stm32u3a6h_discovery.h"

/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */

/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */
/* Memory size */
#define IS25LX512M_PAGE_SIZE                       256U

/* SPI commands */
#define IS25LX512M_WRITE_ENABLE_CMD                0x06U
#define IS25LX512M_READ_STATUS_CMD                 0x05U
#define IS25LX512M_WRITE_CONFIG_CMD                0x81U
#define IS25LX512M_RESET_ENABLE_CMD                0x66U
#define IS25LX512M_RESET_MEMORY_CMD                0x99U

/* Octal DTR commands */
#define IS25LX512M_OCTAL_READ_DTR_CMD              0xFD02U
#define IS25LX512M_OCTAL_PAGE_PROGRAM_CMD          0x02FDU
#define IS25LX512M_OCTAL_ERASE_SUBSECTOR_4K_CMD    0x20DFU
#define IS25LX512M_OCTAL_WRITE_ENABLE_CMD          0x06F9U
#define IS25LX512M_OCTAL_READ_STATUS_CMD           0x05FAU
#define IS25LX512M_OCTAL_READ_FLAG_CMD             0x70F0U
#define IS25LX512M_OCTAL_READ_CONFIG_CMD           0x8585U
#define IS25LX512M_OCTAL_RESET_ENABLE_CMD          0x6699U
#define IS25LX512M_OCTAL_RESET_MEMORY_CMD          0x9966U

/* Status register values */
#define IS25LX512M_SR_WIP_MASK                     0x01U
#define IS25LX512M_SR_WIP_READY                    0x00U
#define IS25LX512M_SR_WEL                          0x02U

/* Flag status register values */
#define IS25LX512M_FSR_PROTECTION                 0x02U
#define IS25LX512M_FSR_PROGRAM_SUSPEND            0x04U
#define IS25LX512M_FSR_PROGRAM_FAIL               0x10U
#define IS25LX512M_FSR_ERASE_FAIL                 0x20U
#define IS25LX512M_FSR_ERASE_SUSPEND              0x40U
#define IS25LX512M_FSR_READY                      0x80U

/* Configuration register addresses and values */
#define IS25LX512M_CR_ADDR_MODE                    0x00000000U
#define IS25LX512M_CR_DOPI                         0xE7U
#define IS25LX512M_CR_ADDR_DC                      0x00000001U
#define IS25LX512M_CR_ADDR_ODS                     0x00000003U
#define IS25LX512M_CR_ODS_50_OHMS                  0xFFU

/* Memory timing */
#define IS25LX512M_DUMMY_CYCLES_OCTAL_READ         13U
#define IS25LX512M_DUMMY_CYCLES_OCTAL_REG          8U
#define IS25LX512M_DRIVER_STRENGTH                 IS25LX512M_CR_ODS_50_OHMS
#define IS25LX512M_AUTOPOLLING_INTERVAL_TIME       0x10U
#define IS25LX512M_WRITE_REG_MAX_TIME              40U
#define IS25LX512M_RESET_MAX_TIME                  100U

/* Size of buffers */
#define BUFFER_SIZE                                IS25LX512M_PAGE_SIZE

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
