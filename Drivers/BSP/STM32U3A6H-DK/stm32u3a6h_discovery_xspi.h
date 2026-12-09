/**
  ******************************************************************************
  * @file    stm32u3a6h_discovery_xspi.h
  * @author  MCD Application Team
  * @brief   This file contains the common defines and functions prototypes for
  *          the stm32u3a6h_discovery_xspi.c driver.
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
#ifndef STM32U3A6H_DISCOVERY_XSPI_H
#define STM32U3A6H_DISCOVERY_XSPI_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32u3a6h_discovery_conf.h"
#include "stm32u3a6h_discovery_errno.h"
#include "../Components/is25lx512m/is25lx512m.h"

/** @addtogroup BSP
  * @{
  */

/** @addtogroup STM32U3A6H_DK
  * @{
  */

/** @addtogroup STM32U3A6H_DK_XSPI
  * @{
  */

/* Exported types ------------------------------------------------------------*/
/** @defgroup STM32U3A6H_DK_XSPI_Exported_Types XSPI Exported Types
  * @{
  */
typedef enum
{
  XSPI_ACCESS_NONE = 0,          /*!<  Instance not initialized,              */
  XSPI_ACCESS_INDIRECT,          /*!<  Instance use indirect mode access      */
  XSPI_ACCESS_MMP                /*!<  Instance use Memory Mapped Mode read   */
} XSPI_Access_t;

#if (USE_HAL_XSPI_REGISTER_CALLBACKS == 1)
typedef struct
{
  pXSPI_CallbackTypeDef  pMspInitCb;
  pXSPI_CallbackTypeDef  pMspDeInitCb;
} BSP_XSPI_Cb_t;
#endif /* (USE_HAL_XSPI_REGISTER_CALLBACKS == 1) */

typedef struct
{
  uint32_t MemorySize;
  uint32_t ClockPrescaler;
  uint32_t SampleShifting;
  uint32_t TransferRate;
} MX_XSPI_InitTypeDef;
/**
  * @}
  */

/** @defgroup STM32U3A6H_DK_XSPI_NOR_Exported_Types XSPI_NOR Exported Types
  * @{
  */
#define BSP_XSPI_NOR_Info_t                IS25LX512M_Info_t
#define BSP_XSPI_NOR_Interface_t           IS25LX512M_Interface_t
#define BSP_XSPI_NOR_Transfer_t            IS25LX512M_Transfer_t
#define BSP_XSPI_NOR_Erase_t               IS25LX512M_Erase_t
#define BSP_XSPI_NOR_AddressSize_t         IS25LX512M_AddressSize_t

typedef struct
{
  XSPI_Access_t              IsInitialized;  /*!< Instance access Flash method     */
  BSP_XSPI_NOR_Interface_t   InterfaceMode;  /*!< Flash Interface mode of Instance */
  BSP_XSPI_NOR_Transfer_t    TransferRate;   /*!< Flash Transfer mode of Instance  */
  BSP_XSPI_NOR_AddressSize_t AddressSize;    /*!< Flash address size in SPI mode   */
} XSPI_NOR_Ctx_t;

typedef struct
{
  BSP_XSPI_NOR_Interface_t   InterfaceMode;   /*!< Current Flash Interface mode    */
  BSP_XSPI_NOR_Transfer_t    TransferRate;    /*!< Current Flash Transfer rate     */
} BSP_XSPI_NOR_Init_t;
/**
  * @}
  */

/* Exported constants --------------------------------------------------------*/
/** @defgroup STM32U3A6H_DK_XSPI_Exported_Constants XSPI Exported Constants
  * @{
  */

/* Definition for XSPI NOR clock resources */
#define XSPI_NOR_CLK_ENABLE()                 __HAL_RCC_OCTOSPI1_CLK_ENABLE()
#define XSPI_NOR_CLK_DISABLE()                __HAL_RCC_OCTOSPI1_CLK_DISABLE()

#define XSPI_NOR_FORCE_RESET()                __HAL_RCC_OCTOSPI1_FORCE_RESET()
#define XSPI_NOR_RELEASE_RESET()              __HAL_RCC_OCTOSPI1_RELEASE_RESET()

#define XSPI_NOR_CLK_GPIO_CLK_ENABLE()        __HAL_RCC_GPIOB_CLK_ENABLE()
#define XSPI_NOR_DQS_GPIO_CLK_ENABLE()        __HAL_RCC_GPIOE_CLK_ENABLE()
#define XSPI_NOR_CS_GPIO_CLK_ENABLE()         __HAL_RCC_GPIOB_CLK_ENABLE()
#define XSPI_NOR_D0_GPIO_CLK_ENABLE()         __HAL_RCC_GPIOE_CLK_ENABLE()
#define XSPI_NOR_D1_GPIO_CLK_ENABLE()         __HAL_RCC_GPIOE_CLK_ENABLE()
#define XSPI_NOR_D2_GPIO_CLK_ENABLE()         __HAL_RCC_GPIOE_CLK_ENABLE()
#define XSPI_NOR_D3_GPIO_CLK_ENABLE()         __HAL_RCC_GPIOE_CLK_ENABLE()
#define XSPI_NOR_D4_GPIO_CLK_ENABLE()         __HAL_RCC_GPIOC_CLK_ENABLE()
#define XSPI_NOR_D5_GPIO_CLK_ENABLE()         __HAL_RCC_GPIOC_CLK_ENABLE()
#define XSPI_NOR_D6_GPIO_CLK_ENABLE()         __HAL_RCC_GPIOD_CLK_ENABLE()
#define XSPI_NOR_D7_GPIO_CLK_ENABLE()         __HAL_RCC_GPIOD_CLK_ENABLE()

/* Definition for NOR XSPI Pins */
/* XSPI_CLK */
#define XSPI_NOR_CLK_PIN                      GPIO_PIN_10
#define XSPI_NOR_CLK_GPIO_PORT                GPIOB
#define XSPI_NOR_CLK_PIN_AF                   GPIO_AF10_OCTOSPIM_P1
/* XSPI_DQS */
#define XSPI_NOR_DQS_PIN                      GPIO_PIN_3
#define XSPI_NOR_DQS_GPIO_PORT                GPIOE
#define XSPI_NOR_DQS_PIN_AF                   GPIO_AF3_OCTOSPIM_P1
/* XSPI_CS */
#define XSPI_NOR_CS_PIN                       GPIO_PIN_11
#define XSPI_NOR_CS_GPIO_PORT                 GPIOB
#define XSPI_NOR_CS_PIN_AF                    GPIO_AF10_OCTOSPIM_P1
/* XSPI_D0 */
#define XSPI_NOR_D0_PIN                       GPIO_PIN_12
#define XSPI_NOR_D0_GPIO_PORT                 GPIOE
#define XSPI_NOR_D0_PIN_AF                    GPIO_AF10_OCTOSPIM_P1
/* XSPI_D1 */
#define XSPI_NOR_D1_PIN                       GPIO_PIN_13
#define XSPI_NOR_D1_GPIO_PORT                 GPIOE
#define XSPI_NOR_D1_PIN_AF                    GPIO_AF10_OCTOSPIM_P1
/* XSPI_D2 */
#define XSPI_NOR_D2_PIN                       GPIO_PIN_14
#define XSPI_NOR_D2_GPIO_PORT                 GPIOE
#define XSPI_NOR_D2_PIN_AF                    GPIO_AF10_OCTOSPIM_P1
/* XSPI_D3 */
#define XSPI_NOR_D3_PIN                       GPIO_PIN_15
#define XSPI_NOR_D3_GPIO_PORT                 GPIOE
#define XSPI_NOR_D3_PIN_AF                    GPIO_AF10_OCTOSPIM_P1
/* XSPI_D4 */
#define XSPI_NOR_D4_PIN                       GPIO_PIN_1
#define XSPI_NOR_D4_GPIO_PORT                 GPIOC
#define XSPI_NOR_D4_PIN_AF                    GPIO_AF10_OCTOSPIM_P1
/* XSPI_D5 */
#define XSPI_NOR_D5_PIN                       GPIO_PIN_2
#define XSPI_NOR_D5_GPIO_PORT                 GPIOC
#define XSPI_NOR_D5_PIN_AF                    GPIO_AF10_OCTOSPIM_P1
/* XSPI_D6 */
#define XSPI_NOR_D6_PIN                       GPIO_PIN_6
#define XSPI_NOR_D6_GPIO_PORT                 GPIOD
#define XSPI_NOR_D6_PIN_AF                    GPIO_AF10_OCTOSPIM_P1
/* XSPI_D7 */
#define XSPI_NOR_D7_PIN                       GPIO_PIN_7
#define XSPI_NOR_D7_GPIO_PORT                 GPIOD
#define XSPI_NOR_D7_PIN_AF                    GPIO_AF10_OCTOSPIM_P1

/**
  * @}
  */

/** @defgroup STM32U3A6H_DK_XSPI_NOR_Exported_Constants XSPI_NOR Exported Constants
  * @{
  */
#define XSPI_NOR_INSTANCES_NUMBER         1U

/* Definition for XSPI modes */
#define BSP_XSPI_NOR_SPI_MODE (BSP_XSPI_NOR_Interface_t)IS25LX512M_SPI_MODE /* 1 Cmd, 1 Address and 1 Data Lines */
#define BSP_XSPI_NOR_OPI_MODE (BSP_XSPI_NOR_Interface_t)IS25LX512M_OPI_MODE /* 8 Cmd, 8 Address and 8 Data Lines */

/* Definition for XSPI transfer rates */
#define BSP_XSPI_NOR_STR_TRANSFER  (BSP_XSPI_NOR_Transfer_t)IS25LX512M_STR_TRANSFER   /* Single Transfer Rate */
#define BSP_XSPI_NOR_DTR_TRANSFER  (BSP_XSPI_NOR_Transfer_t)IS25LX512M_DTR_TRANSFER   /* Double Transfer Rate */

/* XSPI erase types */
#define BSP_XSPI_NOR_ERASE_4K             IS25LX512M_ERASE_4K
#define BSP_XSPI_NOR_ERASE_32K            IS25LX512M_ERASE_32K
#define BSP_XSPI_NOR_ERASE_128K           IS25LX512M_ERASE_128K
#define BSP_XSPI_NOR_ERASE_CHIP           IS25LX512M_ERASE_CHIP

/* XSPI block sizes */
#define BSP_XSPI_NOR_BLOCK_4K             IS25LX512M_SUBSECTOR_4K
#define BSP_XSPI_NOR_BLOCK_32K            IS25LX512M_SUBSECTOR_32K
#define BSP_XSPI_NOR_BLOCK_128K           IS25LX512M_SECTOR_128K
/**
  * @}
  */

/* Exported variables --------------------------------------------------------*/

/** @defgroup STM32U3A6H_DK_XSPI_NOR_Exported_Variables XSPI_NOR Exported Variables
  * @{
  */
extern XSPI_HandleTypeDef hxspi_nor[XSPI_NOR_INSTANCES_NUMBER];
extern XSPI_NOR_Ctx_t XSPI_Nor_Ctx[XSPI_NOR_INSTANCES_NUMBER];
/**
  * @}
  */

/* Exported functions --------------------------------------------------------*/

/** @defgroup STM32U3A6H_DK_XSPI_NOR_Exported_Functions XSPI_NOR Exported Functions
  * @{
  */
int32_t BSP_XSPI_NOR_Init(uint32_t Instance, BSP_XSPI_NOR_Init_t *Init);
int32_t BSP_XSPI_NOR_DeInit(uint32_t Instance);
#if (USE_HAL_XSPI_REGISTER_CALLBACKS == 1)
int32_t BSP_XSPI_NOR_RegisterMspCallbacks(uint32_t Instance, BSP_XSPI_Cb_t *CallBacks);
int32_t BSP_XSPI_NOR_RegisterDefaultMspCallbacks(uint32_t Instance);
#endif /* (USE_HAL_XSPI_REGISTER_CALLBACKS == 1) */
int32_t BSP_XSPI_NOR_Read(uint32_t Instance, uint8_t *pData, uint32_t ReadAddr, uint32_t Size);
int32_t BSP_XSPI_NOR_Write(uint32_t Instance, const uint8_t *pData, uint32_t WriteAddr, uint32_t Size);
int32_t BSP_XSPI_NOR_Erase_Block(uint32_t Instance, uint32_t BlockAddress, BSP_XSPI_NOR_Erase_t BlockSize);
int32_t BSP_XSPI_NOR_Erase_Chip(uint32_t Instance);
int32_t BSP_XSPI_NOR_GetStatus(uint32_t Instance);
int32_t BSP_XSPI_NOR_GetInfo(uint32_t Instance, BSP_XSPI_NOR_Info_t *pInfo);
int32_t BSP_XSPI_NOR_EnableMemoryMappedMode(uint32_t Instance);
int32_t BSP_XSPI_NOR_DisableMemoryMappedMode(uint32_t Instance);
int32_t BSP_XSPI_NOR_ReadID(uint32_t Instance, uint8_t *Id);
int32_t BSP_XSPI_NOR_ConfigFlash(uint32_t Instance, BSP_XSPI_NOR_Interface_t Mode, BSP_XSPI_NOR_Transfer_t Rate);
int32_t BSP_XSPI_NOR_SuspendErase(uint32_t Instance);
int32_t BSP_XSPI_NOR_ResumeErase(uint32_t Instance);
int32_t BSP_XSPI_NOR_EnterDeepPowerDown(uint32_t Instance);
int32_t BSP_XSPI_NOR_LeaveDeepPowerDown(uint32_t Instance);
int32_t BSP_XSPI_NOR_Enter4ByteAddressMode(uint32_t Instance);
int32_t BSP_XSPI_NOR_Exit4ByteAddressMode(uint32_t Instance);

/**
  * @}
  */

/** @defgroup STM32U3A6H_DK_XSPI_Exported_Init_Functions XSPI_Init Exported Functions
  * @{
  */

/* These functions can be modified in case the current settings
   need to be changed for specific application needs */

HAL_StatusTypeDef MX_XSPI_NOR_Init(XSPI_HandleTypeDef *hxspi, MX_XSPI_InitTypeDef *Init);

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

#endif /* STM32U3A6H_DISCOVERY_XSPI_H */
