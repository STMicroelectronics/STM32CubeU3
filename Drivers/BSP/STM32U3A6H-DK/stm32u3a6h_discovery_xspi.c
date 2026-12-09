/**
  ******************************************************************************
  * @file    stm32u3a6h_discovery_xspi.c
  * @author  MCD Application Team
  * @brief   This file includes a standard driver for the IS25LX512M
             XSPI memory mounted on the STM32U3A6H-DK board.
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
  @verbatim
  ==============================================================================
                     ##### How to use this driver #####
  ==============================================================================
  [..]
   (#) This driver is used to drive the IS25LX512M Octal NOR memory mounted on STM32U3A6H-DK board.

   (#) This driver need specific component driver (IS25LX512M) to be included with.

   (#) IS25LX512M Initialization steps:
       (++) Initialize the XSPI external memory using the BSP_XSPI_NOR_Init() function. This
            function includes the MSP layer hardware resources initialization and the
            XSPI interface with the external memory.

   (#) IS25LX512M Octal NOR memory operations
       (++) XSPI memory can be accessed with read/write operations once it is
            initialized.
            Read/write operation can be performed with AHB access using the functions
            BSP_XSPI_NOR_Read()/BSP_XSPI_NOR_Write().
       (++) The function BSP_XSPI_NOR_GetInfo() returns the configuration of the XSPI memory.
            (see the XSPI memory data sheet)
       (++) Perform erase block operation using the function BSP_XSPI_NOR_Erase_Block() and by
            specifying the block address. You can perform an erase operation of the whole
            chip by calling the function BSP_XSPI_NOR_Erase_Chip().
       (++) The function BSP_XSPI_NOR_GetStatus() returns the current status of the XSPI memory.
            (see the XSPI memory data sheet)
       (++) The memory access can be configured in memory-mapped mode with the call of
            function BSP_XSPI_NOR_EnableMemoryMapped(). To go back in indirect mode, the
            function BSP_XSPI_NOR_DisableMemoryMapped() should be used.
       (++) The erase operation can be suspend and resume with using functions
            BSP_XSPI_NOR_SuspendErase() and BSP_XSPI_NOR_ResumeErase()
       (++) The function BSP_XSPI_NOR_ReadID() returns the identifier of the memory
            (see the XSPI memory data sheet)
        (++) The configuration of the interface between peripheral and memory is done by
          the function BSP_XSPI_NOR_ConfigFlash(). Two configurations are supported:
          - SPI STR (1S1S1S): instruction, address and data on one line
          - OPI DTR (8D8D8D): instruction, address and data on eight lines with sampling on both edges of the clock.

  @endverbatim
  ******************************************************************************
  */

/* Includes ------------------------------------------------------------------*/
#include "stm32u3a6h_discovery_xspi.h"

/** @addtogroup BSP
  * @{
  */

/** @addtogroup STM32U3A6H_DK
  * @{
  */

/** @defgroup STM32U3A6H_DK_XSPI XSPI
  * @{
  */

/* Exported variables --------------------------------------------------------*/
/** @addtogroup STM32U3A6H_DK_XSPI_NOR_Exported_Variables
  * @{
  */
XSPI_HandleTypeDef hxspi_nor[XSPI_NOR_INSTANCES_NUMBER] = {0};
XSPI_NOR_Ctx_t XSPI_Nor_Ctx[XSPI_NOR_INSTANCES_NUMBER]  = {{
    XSPI_ACCESS_NONE,
    IS25LX512M_SPI_MODE,
    IS25LX512M_STR_TRANSFER,
    IS25LX512M_3BYTES_SIZE
  }
};
/**
  * @}
  */

/* Private constants --------------------------------------------------------*/
/** @defgroup STM32U3A6H_DK_XSPI_NOR_Private_Constants XSPI_NOR Private Constants
  * @{
  */
#if (IS25LX512M_DUMMY_CYCLES_FAST_READ >= IS25LX512M_CR_DC_05_CYCLES)
#define XSPI_NOR_STR_MEMORY_MAX_FREQ 133000000U /* Fmax of memory is 133 MHz */
#elif (IS25LX512M_DUMMY_CYCLES_FAST_READ == IS25LX512M_CR_DC_04_CYCLES)
#define XSPI_NOR_STR_MEMORY_MAX_FREQ 120000000U /* Fmax of memory is 120 MHz */
#elif (IS25LX512M_DUMMY_CYCLES_FAST_READ == IS25LX512M_CR_DC_03_CYCLES)
#define XSPI_NOR_STR_MEMORY_MAX_FREQ 104000000U /* Fmax of memory is 104 MHz */
#elif (IS25LX512M_DUMMY_CYCLES_FAST_READ == IS25LX512M_CR_DC_02_CYCLES)
#define XSPI_NOR_STR_MEMORY_MAX_FREQ 88000000U /* Fmax of memory is 88 MHz */
#else
#define XSPI_NOR_STR_MEMORY_MAX_FREQ 70000000U  /* Fmax of memory is 70 MHz  */
#endif /* IS25LX512M_DUMMY_CYCLES_FAST_READ */

#if (IS25LX512M_DUMMY_CYCLES_OCTAL_READ >= IS25LX512M_CR_DC_13_CYCLES)
#define XSPI_NOR_DTR_MEMORY_MAX_FREQ 133000000U /* Fmax of memory is 133 MHz */
#elif (IS25LX512M_DUMMY_CYCLES_OCTAL_READ == IS25LX512M_CR_DC_12_CYCLES)
#define XSPI_NOR_DTR_MEMORY_MAX_FREQ 124000000U /* Fmax of memory is 124 MHz */
#elif (IS25LX512M_DUMMY_CYCLES_OCTAL_READ == IS25LX512M_CR_DC_11_CYCLES)
#define XSPI_NOR_DTR_MEMORY_MAX_FREQ 114000000U /* Fmax of memory is 114 MHz */
#elif (IS25LX512M_DUMMY_CYCLES_OCTAL_READ == IS25LX512M_CR_DC_10_CYCLES)
#define XSPI_NOR_DTR_MEMORY_MAX_FREQ 105000000U /* Fmax of memory is 105 MHz */
#elif (IS25LX512M_DUMMY_CYCLES_OCTAL_READ == IS25LX512M_CR_DC_09_CYCLES)
#define XSPI_NOR_DTR_MEMORY_MAX_FREQ 95000000U  /* Fmax of memory is 95 MHz  */
#elif (IS25LX512M_DUMMY_CYCLES_OCTAL_READ == IS25LX512M_CR_DC_08_CYCLES)
#define XSPI_NOR_DTR_MEMORY_MAX_FREQ 83000000U  /* Fmax of memory is 83 MHz  */
#elif (IS25LX512M_DUMMY_CYCLES_OCTAL_READ == IS25LX512M_CR_DC_07_CYCLES)
#define XSPI_NOR_DTR_MEMORY_MAX_FREQ 66000000U  /* Fmax of memory is 66 MHz  */
#elif (IS25LX512M_DUMMY_CYCLES_OCTAL_READ == IS25LX512M_CR_DC_06_CYCLES)
#define XSPI_NOR_DTR_MEMORY_MAX_FREQ 50000000U  /* Fmax of memory is 50 MHz  */
#elif (IS25LX512M_DUMMY_CYCLES_OCTAL_READ == IS25LX512M_CR_DC_05_CYCLES)
#define XSPI_NOR_DTR_MEMORY_MAX_FREQ 40000000U  /* Fmax of memory is 40 MHz  */
#elif (IS25LX512M_DUMMY_CYCLES_OCTAL_READ == IS25LX512M_CR_DC_04_CYCLES)
#define XSPI_NOR_DTR_MEMORY_MAX_FREQ 33000000U  /* Fmax of memory is 33 MHz  */
#else
#define XSPI_NOR_DTR_MEMORY_MAX_FREQ 16000000U  /* Fmax of memory is 16 MHz  */
#endif /* IS25LX512M_DUMMY_CYCLES_OCTAL_READ */

#define XSPI_NOR_STR_CONTROLLER_MAX_FREQ 96000000U /* Fmax of XSPI in STR mode */
#define XSPI_NOR_DTR_CONTROLLER_MAX_FREQ 48000000U /* Fmax of XSPI in DTR mode */

#if (XSPI_NOR_STR_MEMORY_MAX_FREQ < XSPI_NOR_STR_CONTROLLER_MAX_FREQ)
#define XSPI_NOR_STR_MAX_FREQ XSPI_NOR_STR_MEMORY_MAX_FREQ
#else
#define XSPI_NOR_STR_MAX_FREQ XSPI_NOR_STR_CONTROLLER_MAX_FREQ
#endif /* XSPI_NOR_STR_MEMORY_MAX_FREQ */

#if (XSPI_NOR_DTR_MEMORY_MAX_FREQ < XSPI_NOR_DTR_CONTROLLER_MAX_FREQ)
#define XSPI_NOR_DTR_MAX_FREQ XSPI_NOR_DTR_MEMORY_MAX_FREQ
#else
#define XSPI_NOR_DTR_MAX_FREQ XSPI_NOR_DTR_CONTROLLER_MAX_FREQ
#endif /* XSPI_NOR_DTR_MEMORY_MAX_FREQ */
/**
  * @}
  */

/* Private variables ---------------------------------------------------------*/
/** @defgroup STM32U3A6H_DK_XSPI_NOR_Private_Variables XSPI_NOR Private Variables
  * @{
  */
#if (USE_HAL_XSPI_REGISTER_CALLBACKS == 1)
static uint32_t XSPINor_IsMspCbValid[XSPI_NOR_INSTANCES_NUMBER] = {0};
#endif /* USE_HAL_XSPI_REGISTER_CALLBACKS */
/**
  * @}
  */

/* Private functions ---------------------------------------------------------*/

/** @defgroup STM32U3A6H_DK_XSPI_NOR_Private_Functions XSPI_NOR Private Functions
  * @{
  */
static void     XSPI_NOR_MspInit(XSPI_HandleTypeDef *hxspi);
static void     XSPI_NOR_MspDeInit(XSPI_HandleTypeDef *hxspi);
static int32_t  XSPI_NOR_ResetMemory(uint32_t Instance);
static int32_t  XSPI_NOR_EnterOPIDTRMode(uint32_t Instance);
static int32_t  XSPI_NOR_EnterSPISTRMode(uint32_t Instance);
static int32_t  XSPI_DLYB_Enable(XSPI_HandleTypeDef *hxspi);
static uint32_t XSPI_NOR_GetClockPrescaler(uint32_t xspi_clk,
                                           BSP_XSPI_NOR_Transfer_t transfer_rate);
/**
  * @}
  */

/* Exported functions ---------------------------------------------------------*/

/** @addtogroup STM32U3A6H_DK_XSPI_NOR_Exported_Functions
  * @{
  */

/**
  * @brief  Initializes the XSPI interface.
  * @param  Instance   XSPI Instance
  * @param  Init       XSPI Init structure
  * @retval BSP status
  */
int32_t BSP_XSPI_NOR_Init(uint32_t Instance, BSP_XSPI_NOR_Init_t *Init)
{
  int32_t ret;
  BSP_XSPI_NOR_Info_t pInfo = {0};
  MX_XSPI_InitTypeDef xspi_init;
  uint32_t xspi_clk;

  /* Check if the instance is supported */
  if (Instance >= XSPI_NOR_INSTANCES_NUMBER)
  {
    ret = BSP_ERROR_WRONG_PARAM;
  }
  else
  {
    /* Check if the instance is already initialized */
    if (XSPI_Nor_Ctx[Instance].IsInitialized == XSPI_ACCESS_NONE)
    {
#if (USE_HAL_XSPI_REGISTER_CALLBACKS == 0)
      /* Msp XSPI initialization */
      XSPI_NOR_MspInit(&hxspi_nor[Instance]);
#else
      /* Register the XSPI MSP Callbacks */
      if (XSPINor_IsMspCbValid[Instance] == 0UL)
      {
        if (BSP_XSPI_NOR_RegisterDefaultMspCallbacks(Instance) != BSP_ERROR_NONE)
        {
          return BSP_ERROR_PERIPH_FAILURE;
        }
      }
#endif /* USE_HAL_XSPI_REGISTER_CALLBACKS */

      /* Get Flash information of one memory */
      (void)IS25LX512M_GetFlashInfo(&pInfo);

      /* Fill config structure */
      xspi_clk = HAL_RCCEx_GetPeriphCLKFreq(RCC_PERIPHCLK_OCTOSPI);
      xspi_init.ClockPrescaler = XSPI_NOR_GetClockPrescaler(xspi_clk, Init->TransferRate);
      xspi_init.MemorySize     = (uint32_t)POSITION_VAL((uint32_t)pInfo.FlashSize) - 1U;
      xspi_init.SampleShifting = HAL_XSPI_SAMPLE_SHIFT_NONE;
      xspi_init.TransferRate   = (uint32_t)Init->TransferRate;

      /* STM32 XSPI interface initialization */
      if (MX_XSPI_NOR_Init(&hxspi_nor[Instance], &xspi_init) != HAL_OK)
      {
        ret = BSP_ERROR_PERIPH_FAILURE;
      }
      /* XSPI Delay Block enable */
      else if (XSPI_DLYB_Enable(&hxspi_nor[Instance]) != BSP_ERROR_NONE)
      {
        ret = BSP_ERROR_COMPONENT_FAILURE;
      }
      /* XSPI memory reset */
      else if (XSPI_NOR_ResetMemory(Instance) != BSP_ERROR_NONE)
      {
        ret = BSP_ERROR_COMPONENT_FAILURE;
      }
      /* Check if memory is ready */
      else if (IS25LX512M_AutoPollingMemReady(&hxspi_nor[Instance], XSPI_Nor_Ctx[Instance].InterfaceMode,
                                              XSPI_Nor_Ctx[Instance].TransferRate) != IS25LX512M_OK)
      {
        ret = BSP_ERROR_COMPONENT_FAILURE;
      }
      /* Configure the memory */
      else if (BSP_XSPI_NOR_ConfigFlash(Instance, Init->InterfaceMode, Init->TransferRate) != BSP_ERROR_NONE)
      {
        ret = BSP_ERROR_COMPONENT_FAILURE;
      }
      else
      {
        ret = BSP_ERROR_NONE;
        XSPI_Nor_Ctx[Instance].AddressSize = (Init->InterfaceMode == IS25LX512M_SPI_MODE)
                                             ? IS25LX512M_3BYTES_SIZE : IS25LX512M_4BYTES_SIZE;
      }
    }
    else
    {
      ret = BSP_ERROR_NONE;
    }
  }

  /* Return BSP status */
  return ret;
}

/**
  * @brief  De-Initializes the XSPI interface.
  * @param  Instance   XSPI Instance
  * @retval BSP status
  */
int32_t BSP_XSPI_NOR_DeInit(uint32_t Instance)
{
  int32_t ret = BSP_ERROR_NONE;

  /* Check if the instance is supported */
  if (Instance >= XSPI_NOR_INSTANCES_NUMBER)
  {
    ret = BSP_ERROR_WRONG_PARAM;
  }
  else
  {
    /* Check if the instance is already initialized */
    if (XSPI_Nor_Ctx[Instance].IsInitialized != XSPI_ACCESS_NONE)
    {
      /* Disable Memory mapped mode */
      if (XSPI_Nor_Ctx[Instance].IsInitialized == XSPI_ACCESS_MMP)
      {
        if (BSP_XSPI_NOR_DisableMemoryMappedMode(Instance) != BSP_ERROR_NONE)
        {
          return BSP_ERROR_COMPONENT_FAILURE;
        }
      }

      /* Set default XSPI_Nor_Ctx values */
      XSPI_Nor_Ctx[Instance].IsInitialized = XSPI_ACCESS_NONE;
      XSPI_Nor_Ctx[Instance].InterfaceMode = BSP_XSPI_NOR_SPI_MODE;
      XSPI_Nor_Ctx[Instance].TransferRate  = BSP_XSPI_NOR_STR_TRANSFER;

#if (USE_HAL_XSPI_REGISTER_CALLBACKS == 0)
      XSPI_NOR_MspDeInit(&hxspi_nor[Instance]);
#endif /* (USE_HAL_XSPI_REGISTER_CALLBACKS == 0) */

      /* Call the DeInit function to reset the driver */
      if (HAL_XSPI_DeInit(&hxspi_nor[Instance]) != HAL_OK)
      {
        ret = BSP_ERROR_PERIPH_FAILURE;
      }
    }
  }

  /* Return BSP status */
  return ret;
}
/**
  * @}
  */

/** @addtogroup STM32U3A6H_DK_XSPI_Exported_Init_Functions
  * @{
  */
/**
  * @brief  Initializes the XSPI interface.
  * @param  hxspi          XSPI handle
  * @param  Init           XSPI config structure
  * @retval BSP status
  */
__weak HAL_StatusTypeDef MX_XSPI_NOR_Init(XSPI_HandleTypeDef *hxspi, MX_XSPI_InitTypeDef *Init)
{
  /* XSPI initialization */
  hxspi->Instance = OCTOSPI1;

  hxspi->Init.FifoThresholdByte       = 4;
  hxspi->Init.MemorySize              = Init->MemorySize; /* 512 MBits */
  hxspi->Init.ChipSelectHighTimeCycle = 2;
  hxspi->Init.FreeRunningClock        = HAL_XSPI_FREERUNCLK_DISABLE;
  hxspi->Init.ClockMode               = HAL_XSPI_CLOCK_MODE_0;
  hxspi->Init.DelayHoldQuarterCycle   = HAL_XSPI_DHQC_DISABLE;
  hxspi->Init.ClockPrescaler          = Init->ClockPrescaler;
  hxspi->Init.SampleShifting          = Init->SampleShifting;
  hxspi->Init.ChipSelectBoundary      = HAL_XSPI_BONDARYOF_NONE;
  hxspi->Init.MemoryMode              = HAL_XSPI_SINGLE_MEM;
  hxspi->Init.WrapSize                = HAL_XSPI_WRAP_NOT_SUPPORTED;
  hxspi->Init.MemoryType              = HAL_XSPI_MEMTYPE_MICRON;

  if (Init->TransferRate == (uint32_t) BSP_XSPI_NOR_DTR_TRANSFER)
  {
    hxspi->Init.DelayHoldQuarterCycle = HAL_XSPI_DHQC_ENABLE;
  }
  else
  {
    hxspi->Init.DelayHoldQuarterCycle = HAL_XSPI_DHQC_DISABLE;
  }
  return HAL_XSPI_Init(hxspi);
}
/**
  * @}
  */

/** @addtogroup STM32U3A6H_DK_XSPI_NOR_Exported_Functions
  * @{
  */
#if (USE_HAL_XSPI_REGISTER_CALLBACKS == 1)
/**
  * @brief Default BSP XSPI Msp Callbacks
  * @param Instance      XSPI Instance
  * @retval BSP status
  */
int32_t BSP_XSPI_NOR_RegisterDefaultMspCallbacks(uint32_t Instance)
{
  int32_t ret = BSP_ERROR_NONE;

  /* Check if the instance is supported */
  if (Instance >= XSPI_NOR_INSTANCES_NUMBER)
  {
    ret = BSP_ERROR_WRONG_PARAM;
  }
  else
  {
    /* Register MspInit/MspDeInit Callbacks */
    if (HAL_XSPI_RegisterCallback(&hxspi_nor[Instance], HAL_XSPI_MSP_INIT_CB_ID, XSPI_NOR_MspInit) != HAL_OK)
    {
      ret = BSP_ERROR_PERIPH_FAILURE;
    }
    else if (HAL_XSPI_RegisterCallback(&hxspi_nor[Instance], HAL_XSPI_MSP_DEINIT_CB_ID, XSPI_NOR_MspDeInit) != HAL_OK)
    {
      ret = BSP_ERROR_PERIPH_FAILURE;
    }
    else
    {
      XSPINor_IsMspCbValid[Instance] = 1U;
    }
  }

  /* Return BSP status */
  return ret;
}

/**
  * @brief BSP XSPI Msp Callback registering
  * @param Instance     XSPI Instance
  * @param CallBacks    pointer to MspInit/MspDeInit callbacks functions
  * @retval BSP status
  */
int32_t BSP_XSPI_NOR_RegisterMspCallbacks(uint32_t Instance, BSP_XSPI_Cb_t *CallBacks)
{
  int32_t ret = BSP_ERROR_NONE;

  /* Check if the instance is supported */
  if (Instance >= XSPI_NOR_INSTANCES_NUMBER)
  {
    ret = BSP_ERROR_WRONG_PARAM;
  }
  else
  {
    /* Register MspInit/MspDeInit Callbacks */
    if (HAL_XSPI_RegisterCallback(&hxspi_nor[Instance], HAL_XSPI_MSP_INIT_CB_ID, CallBacks->pMspInitCb) != HAL_OK)
    {
      ret = BSP_ERROR_PERIPH_FAILURE;
    }
    else if (HAL_XSPI_RegisterCallback(&hxspi_nor[Instance],
                                       HAL_XSPI_MSP_DEINIT_CB_ID, CallBacks->pMspDeInitCb) != HAL_OK)
    {
      ret = BSP_ERROR_PERIPH_FAILURE;
    }
    else
    {
      XSPINor_IsMspCbValid[Instance] = 1U;
    }
  }

  /* Return BSP status */
  return ret;
}
#endif /* (USE_HAL_XSPI_REGISTER_CALLBACKS == 1) */

/**
  * @brief  Reads an amount of data from the XSPI memory.
  * @param  Instance  XSPI instance
  * @param  pData     Pointer to data to be read
  * @param  ReadAddr  Read start address
  * @param  Size      Size of data to read
  * @retval BSP status
  */
int32_t BSP_XSPI_NOR_Read(uint32_t Instance, uint8_t *pData, uint32_t ReadAddr, uint32_t Size)
{
  int32_t ret;

  /* Check if the instance is supported */
  if (Instance >= XSPI_NOR_INSTANCES_NUMBER)
  {
    ret = BSP_ERROR_WRONG_PARAM;
  }
  else
  {
    if (XSPI_Nor_Ctx[Instance].TransferRate == BSP_XSPI_NOR_STR_TRANSFER)
    {
      if (IS25LX512M_ReadSTR(&hxspi_nor[Instance], XSPI_Nor_Ctx[Instance].AddressSize,
                             pData, ReadAddr, Size) != IS25LX512M_OK)
      {
        ret = BSP_ERROR_COMPONENT_FAILURE;
      }
      else
      {
        ret = BSP_ERROR_NONE;
      }
    }
    else
    {
      if (IS25LX512M_ReadDTR(&hxspi_nor[Instance], pData, ReadAddr, Size) != IS25LX512M_OK)
      {
        ret = BSP_ERROR_COMPONENT_FAILURE;
      }
      else
      {
        ret = BSP_ERROR_NONE;
      }
    }
  }

  /* Return BSP status */
  return ret;
}

/**
  * @brief  Writes an amount of data to the XSPI memory.
  * @param  Instance  XSPI instance
  * @param  pData     Pointer to data to be written
  * @param  WriteAddr Write start address
  * @param  Size      Size of data to write
  * @retval BSP status
  */
int32_t BSP_XSPI_NOR_Write(uint32_t Instance, const uint8_t *pData, uint32_t WriteAddr, uint32_t Size)
{
  int32_t ret = BSP_ERROR_NONE;
  uint32_t end_addr;
  uint32_t current_size;
  uint32_t current_addr;
  uint32_t data_addr;

  /* Check if the instance is supported */
  if (Instance >= XSPI_NOR_INSTANCES_NUMBER)
  {
    ret = BSP_ERROR_WRONG_PARAM;
  }
  else
  {
    /* Calculation of the size between the write address and the end of the page */
    current_size = IS25LX512M_PAGE_SIZE - (WriteAddr % IS25LX512M_PAGE_SIZE);

    /* Check if the size of the data is less than the remaining place in the page */
    if (current_size > Size)
    {
      current_size = Size;
    }

    /* Initialize the address variables */
    current_addr = WriteAddr;
    end_addr = WriteAddr + Size;
    data_addr = (uint32_t)pData;

    /* Perform the write page by page */
    do
    {
      /* Check if Flash busy ? */
      if (IS25LX512M_AutoPollingMemReady(&hxspi_nor[Instance], XSPI_Nor_Ctx[Instance].InterfaceMode,
                                         XSPI_Nor_Ctx[Instance].TransferRate) != IS25LX512M_OK)
      {
        ret = BSP_ERROR_COMPONENT_FAILURE;
      }/* Enable write operations */
      else if (IS25LX512M_WriteEnable(&hxspi_nor[Instance], XSPI_Nor_Ctx[Instance].InterfaceMode,
                                      XSPI_Nor_Ctx[Instance].TransferRate) != IS25LX512M_OK)
      {
        ret = BSP_ERROR_COMPONENT_FAILURE;
      }
      else
      {
        if (XSPI_Nor_Ctx[Instance].TransferRate == BSP_XSPI_NOR_STR_TRANSFER)
        {
          /* Issue page program command */
          if (IS25LX512M_PageProgramSTR(&hxspi_nor[Instance], XSPI_Nor_Ctx[Instance].AddressSize,
                                        (uint8_t *)data_addr, current_addr,
                                        current_size) != IS25LX512M_OK)
          {
            ret = BSP_ERROR_COMPONENT_FAILURE;
          }
        }
        else
        {
          /* Issue page program command */
          if (IS25LX512M_PageProgramDTR(&hxspi_nor[Instance], (uint8_t *)data_addr, current_addr,
                                        current_size) != IS25LX512M_OK)
          {
            ret = BSP_ERROR_COMPONENT_FAILURE;
          }
        }

        if (ret == BSP_ERROR_NONE)
        {
          /* Configure automatic polling mode to wait for end of program */
          if (IS25LX512M_AutoPollingMemReady(&hxspi_nor[Instance], XSPI_Nor_Ctx[Instance].InterfaceMode,
                                             XSPI_Nor_Ctx[Instance].TransferRate) != IS25LX512M_OK)
          {
            ret = BSP_ERROR_COMPONENT_FAILURE;
          }
          else
          {
            /* Update the address and size variables for next page programming */
            current_addr += current_size;
            data_addr += current_size;
            current_size = ((current_addr + IS25LX512M_PAGE_SIZE) > end_addr)
                           ? (end_addr - current_addr)
                           : IS25LX512M_PAGE_SIZE;
          }
        }
      }
    } while ((current_addr < end_addr) && (ret == BSP_ERROR_NONE));
  }

  /* Return BSP status */
  return ret;
}

/**
  * @brief  Erases the specified block of the XSPI memory.
  * @param  Instance     XSPI instance
  * @param  BlockAddress Block address to erase
  * @param  BlockSize    Erase Block size
  * @note   The function returns after issuing the erase command. Use
  *         BSP_XSPI_NOR_GetStatus() to wait for completion when required.
  * @retval BSP status
  */
int32_t BSP_XSPI_NOR_Erase_Block(uint32_t Instance, uint32_t BlockAddress, BSP_XSPI_NOR_Erase_t BlockSize)
{
  int32_t ret;

  /* Check if the instance is supported */
  if (Instance >= XSPI_NOR_INSTANCES_NUMBER)
  {
    ret = BSP_ERROR_WRONG_PARAM;
  }
  else
  {
    /* Check Flash busy */
    if (IS25LX512M_AutoPollingMemReady(&hxspi_nor[Instance], XSPI_Nor_Ctx[Instance].InterfaceMode,
                                       XSPI_Nor_Ctx[Instance].TransferRate) != IS25LX512M_OK)
    {
      ret = BSP_ERROR_COMPONENT_FAILURE;
    }/* Enable write operations */
    else if (IS25LX512M_WriteEnable(&hxspi_nor[Instance], XSPI_Nor_Ctx[Instance].InterfaceMode,
                                    XSPI_Nor_Ctx[Instance].TransferRate) != IS25LX512M_OK)
    {
      ret = BSP_ERROR_COMPONENT_FAILURE;
    }/* Issue Block Erase command */
    else if (IS25LX512M_BlockErase(&hxspi_nor[Instance], XSPI_Nor_Ctx[Instance].InterfaceMode,
                                   XSPI_Nor_Ctx[Instance].TransferRate,
                                   (XSPI_Nor_Ctx[Instance].InterfaceMode == IS25LX512M_SPI_MODE)
                                   ? XSPI_Nor_Ctx[Instance].AddressSize : IS25LX512M_4BYTES_SIZE,
                                   BlockAddress, BlockSize) != IS25LX512M_OK)
    {
      ret = BSP_ERROR_COMPONENT_FAILURE;
    }
    else
    {
      ret = BSP_ERROR_NONE;
    }
  }

  /* Return BSP status */
  return ret;
}

/**
  * @brief  Erases the entire XSPI memory.
  * @param  Instance  XSPI instance
  * @retval BSP status
  */
int32_t BSP_XSPI_NOR_Erase_Chip(uint32_t Instance)
{
  int32_t ret;

  /* Check if the instance is supported */
  if (Instance >= XSPI_NOR_INSTANCES_NUMBER)
  {
    ret = BSP_ERROR_WRONG_PARAM;
  }
  else
  {
    /* Check Flash busy */
    if (IS25LX512M_AutoPollingMemReady(&hxspi_nor[Instance], XSPI_Nor_Ctx[Instance].InterfaceMode,
                                       XSPI_Nor_Ctx[Instance].TransferRate) != IS25LX512M_OK)
    {
      ret = BSP_ERROR_COMPONENT_FAILURE;
    }/* Enable write operations */
    else if (IS25LX512M_WriteEnable(&hxspi_nor[Instance], XSPI_Nor_Ctx[Instance].InterfaceMode,
                                    XSPI_Nor_Ctx[Instance].TransferRate) != IS25LX512M_OK)
    {
      ret = BSP_ERROR_COMPONENT_FAILURE;
    }/* Issue Chip erase command */
    else if (IS25LX512M_ChipErase(&hxspi_nor[Instance], XSPI_Nor_Ctx[Instance].InterfaceMode,
                                  XSPI_Nor_Ctx[Instance].TransferRate) != IS25LX512M_OK)
    {
      ret = BSP_ERROR_COMPONENT_FAILURE;
    }
    else
    {
      ret = BSP_ERROR_NONE;
    }
  }

  /* Return BSP status */
  return ret;
}

/**
  * @brief  Reads current status of the XSPI memory.
  * @param  Instance  XSPI instance
  * @retval BSP_ERROR_NONE                 Memory is ready.
  * @retval BSP_ERROR_WRONG_PARAM          Instance is not supported.
  * @retval BSP_ERROR_COMPONENT_FAILURE    Register access failed, or a program or erase
  *                                        failure flag is set.
  * @retval BSP_ERROR_XSPI_SUSPENDED       A program or erase operation is suspended.
  * @retval BSP_ERROR_BUSY                 A program or erase operation is in progress.
  */
int32_t BSP_XSPI_NOR_GetStatus(uint32_t Instance)
{
  uint8_t reg[2];
  int32_t ret;

  /* Check if the instance is supported */
  if (Instance >= XSPI_NOR_INSTANCES_NUMBER)
  {
    ret = BSP_ERROR_WRONG_PARAM;
  }
  else
  {
    if (IS25LX512M_ReadFlagStatusRegister(&hxspi_nor[Instance], XSPI_Nor_Ctx[Instance].InterfaceMode,
                                          XSPI_Nor_Ctx[Instance].TransferRate, reg) != IS25LX512M_OK)
    {
      ret = BSP_ERROR_COMPONENT_FAILURE;
    }
    /* Check program and erase failure flags. */
    else if ((reg[0] & (IS25LX512M_FSR_PROGRAM_FAIL | IS25LX512M_FSR_ERASE_FAIL)) != 0U)
    {
      ret = BSP_ERROR_COMPONENT_FAILURE;
    }
    /* Check program and erase suspend flags. */
    else if ((reg[0] & (IS25LX512M_FSR_PROGRAM_SUSPEND | IS25LX512M_FSR_ERASE_SUSPEND)) != 0U)
    {
      ret = BSP_ERROR_XSPI_SUSPENDED;
    }
    else if (IS25LX512M_ReadStatusRegister(&hxspi_nor[Instance], XSPI_Nor_Ctx[Instance].InterfaceMode,
                                           XSPI_Nor_Ctx[Instance].TransferRate, reg) != IS25LX512M_OK)
    {
      ret = BSP_ERROR_COMPONENT_FAILURE;
    }
    /* Check the write-in-progress flag. */
    else if ((reg[0] & IS25LX512M_SR_WIP_MASK) != IS25LX512M_SR_WIP_READY)
    {
      ret = BSP_ERROR_BUSY;
    }
    else
    {
      ret = BSP_ERROR_NONE;
    }
  }

  /* Return BSP status */
  return ret;
}

/**
  * @brief  Return the configuration of the XSPI memory.
  * @param  Instance  XSPI instance
  * @param  pInfo     pointer on the configuration structure
  * @retval BSP status
  */
int32_t BSP_XSPI_NOR_GetInfo(uint32_t Instance, BSP_XSPI_NOR_Info_t *pInfo)
{
  int32_t ret = BSP_ERROR_NONE;

  /* Check if the instance is supported */
  if (Instance >= XSPI_NOR_INSTANCES_NUMBER)
  {
    ret = BSP_ERROR_WRONG_PARAM;
  }
  else
  {
    (void)IS25LX512M_GetFlashInfo(pInfo);
  }

  /* Return BSP status */
  return ret;
}

/**
  * @brief  Configure the XSPI in memory-mapped mode
  * @param  Instance  XSPI instance
  * @retval BSP status
  */
int32_t BSP_XSPI_NOR_EnableMemoryMappedMode(uint32_t Instance)
{
  int32_t ret = BSP_ERROR_NONE;

  /* Check if the instance is supported */
  if (Instance >= XSPI_NOR_INSTANCES_NUMBER)
  {
    ret = BSP_ERROR_WRONG_PARAM;
  }
  else
  {
    if (XSPI_Nor_Ctx[Instance].TransferRate == BSP_XSPI_NOR_STR_TRANSFER)
    {
      if (IS25LX512M_EnableMemoryMappedSTR(&hxspi_nor[Instance], XSPI_Nor_Ctx[Instance].InterfaceMode,
                                           XSPI_Nor_Ctx[Instance].AddressSize) != IS25LX512M_OK)
      {
        ret = BSP_ERROR_COMPONENT_FAILURE;
      }
      else /* Update XSPI context if all operations are well done */
      {
        XSPI_Nor_Ctx[Instance].IsInitialized = XSPI_ACCESS_MMP;
      }
    }
    else
    {
      if (IS25LX512M_EnableMemoryMappedDTR(&hxspi_nor[Instance],
                                           XSPI_Nor_Ctx[Instance].InterfaceMode) != IS25LX512M_OK)
      {
        ret = BSP_ERROR_COMPONENT_FAILURE;
      }
      else /* Update XSPI context if all operations are well done */
      {
        XSPI_Nor_Ctx[Instance].IsInitialized = XSPI_ACCESS_MMP;
      }
    }
  }

  /* Return BSP status */
  return ret;
}

/**
  * @brief  Exit form memory-mapped mode
  *         Only 1 Instance can running MMP mode. And it will lock system at this mode.
  * @param  Instance  XSPI instance
  * @retval BSP status
  */
int32_t BSP_XSPI_NOR_DisableMemoryMappedMode(uint32_t Instance)
{
  int32_t ret = BSP_ERROR_NONE;

  /* Check if the instance is supported */
  if (Instance >= XSPI_NOR_INSTANCES_NUMBER)
  {
    ret = BSP_ERROR_WRONG_PARAM;
  }
  else
  {
    if (XSPI_Nor_Ctx[Instance].IsInitialized != XSPI_ACCESS_MMP)
    {
      ret = BSP_ERROR_XSPI_MMP_UNLOCK_FAILURE;
    }/* Abort MMP back to indirect mode */
    else if (HAL_XSPI_Abort(&hxspi_nor[Instance]) != HAL_OK)
    {
      ret = BSP_ERROR_PERIPH_FAILURE;
    }
    else /* Update XSPI NOR context if all operations are well done */
    {
      XSPI_Nor_Ctx[Instance].IsInitialized = XSPI_ACCESS_INDIRECT;
    }
  }

  /* Return BSP status */
  return ret;
}

/**
  * @brief  Get flash ID 3 Bytes:
  *         Manufacturer ID, Memory type, Memory density
  * @param  Instance  XSPI instance
  * @param  Id Pointer to flash ID bytes
  * @retval BSP status
  */
int32_t BSP_XSPI_NOR_ReadID(uint32_t Instance, uint8_t *Id)
{
  int32_t ret;

  /* Check if the instance is supported */
  if (Instance >= XSPI_NOR_INSTANCES_NUMBER)
  {
    ret = BSP_ERROR_WRONG_PARAM;
  }
  else if (IS25LX512M_ReadID(&hxspi_nor[Instance], XSPI_Nor_Ctx[Instance].InterfaceMode,
                             XSPI_Nor_Ctx[Instance].TransferRate, Id) != IS25LX512M_OK)
  {
    ret = BSP_ERROR_COMPONENT_FAILURE;
  }
  else
  {
    ret = BSP_ERROR_NONE;
  }

  /* Return BSP status */
  return ret;
}

/**
  * @brief  Set Flash to desired Interface mode. And this instance becomes current instance.
  *         If current instance running at MMP mode then this function doesn't work.
  *         Indirect -> Indirect
  * @param  Instance  XSPI instance
  * @param  Mode      XSPI mode
  * @param  Rate      XSPI transfer rate
  * @retval BSP status
  */
int32_t BSP_XSPI_NOR_ConfigFlash(uint32_t Instance, BSP_XSPI_NOR_Interface_t Mode, BSP_XSPI_NOR_Transfer_t Rate)
{
  int32_t ret = BSP_ERROR_NONE;

  /* Check if the instance is supported */
  if (Instance >= XSPI_NOR_INSTANCES_NUMBER)
  {
    ret = BSP_ERROR_WRONG_PARAM;
  }
  else
  {
    /* Check if MMP mode locked ************************************************/
    if (XSPI_Nor_Ctx[Instance].IsInitialized == XSPI_ACCESS_MMP)
    {
      ret = BSP_ERROR_XSPI_MMP_LOCK_FAILURE;
    }
    else
    {
      /* Setup Flash interface ***************************************************/
      switch (XSPI_Nor_Ctx[Instance].InterfaceMode)
      {
        case BSP_XSPI_NOR_OPI_MODE :  /* 8-8-8 commands */
          if ((Mode == BSP_XSPI_NOR_SPI_MODE) && (Rate == BSP_XSPI_NOR_STR_TRANSFER))
          {
            /* Switch from OPI DTR to SPI STR. */
            ret = XSPI_NOR_EnterSPISTRMode(Instance);
          }
          else if (Rate != BSP_XSPI_NOR_DTR_TRANSFER)
          {
            ret = BSP_ERROR_WRONG_PARAM;
          }
          else
          {
            /* Do nothing */
          }
          break;

        case BSP_XSPI_NOR_SPI_MODE :  /* 1-1-1 commands, Power on H/W default setting */
        default :
          if ((Mode == BSP_XSPI_NOR_OPI_MODE) && (Rate == BSP_XSPI_NOR_DTR_TRANSFER))
          {
            /* Switch from SPI STR to OPI DTR. */
            ret = XSPI_NOR_EnterOPIDTRMode(Instance);
          }
          else if ((Mode != BSP_XSPI_NOR_SPI_MODE) || (Rate != BSP_XSPI_NOR_STR_TRANSFER))
          {
            ret = BSP_ERROR_WRONG_PARAM;
          }
          else
          {
            /* Do nothing */
          }
          break;
      }

      /* Update XSPI context if all operations are well done */
      if (ret == BSP_ERROR_NONE)
      {
        /* Update current status parameter *****************************************/
        XSPI_Nor_Ctx[Instance].IsInitialized = XSPI_ACCESS_INDIRECT;
        XSPI_Nor_Ctx[Instance].InterfaceMode = Mode;
        XSPI_Nor_Ctx[Instance].TransferRate  = Rate;
        XSPI_Nor_Ctx[Instance].AddressSize = (Mode == IS25LX512M_SPI_MODE)
                                             ? IS25LX512M_3BYTES_SIZE : IS25LX512M_4BYTES_SIZE;
      }
    }
  }

  /* Return BSP status */
  return ret;
}

/**
  * @brief  Switch the SPI STR flash to 4-byte address mode.
  * @param  Instance  XSPI instance
  * @retval BSP status
  */
int32_t BSP_XSPI_NOR_Enter4ByteAddressMode(uint32_t Instance)
{
  int32_t ret;

  if (Instance >= XSPI_NOR_INSTANCES_NUMBER)
  {
    ret = BSP_ERROR_WRONG_PARAM;
  }
  else if ((XSPI_Nor_Ctx[Instance].IsInitialized != XSPI_ACCESS_INDIRECT) ||
           (XSPI_Nor_Ctx[Instance].InterfaceMode != IS25LX512M_SPI_MODE) ||
           (XSPI_Nor_Ctx[Instance].TransferRate != IS25LX512M_STR_TRANSFER))
  {
    ret = BSP_ERROR_WRONG_PARAM;
  }
  else if (IS25LX512M_Enter4ByteAddressMode(&hxspi_nor[Instance], IS25LX512M_SPI_MODE,
                                            IS25LX512M_STR_TRANSFER) != IS25LX512M_OK)
  {
    ret = BSP_ERROR_COMPONENT_FAILURE;
  }
  else
  {
    XSPI_Nor_Ctx[Instance].AddressSize = IS25LX512M_4BYTES_SIZE;
    ret = BSP_ERROR_NONE;
  }

  return ret;
}

/**
  * @brief  Switch the SPI STR flash to 3-byte address mode.
  * @param  Instance  XSPI instance
  * @retval BSP status
  */
int32_t BSP_XSPI_NOR_Exit4ByteAddressMode(uint32_t Instance)
{
  int32_t ret;

  if (Instance >= XSPI_NOR_INSTANCES_NUMBER)
  {
    ret = BSP_ERROR_WRONG_PARAM;
  }
  else if ((XSPI_Nor_Ctx[Instance].IsInitialized != XSPI_ACCESS_INDIRECT) ||
           (XSPI_Nor_Ctx[Instance].InterfaceMode != IS25LX512M_SPI_MODE) ||
           (XSPI_Nor_Ctx[Instance].TransferRate != IS25LX512M_STR_TRANSFER))
  {
    ret = BSP_ERROR_WRONG_PARAM;
  }
  else if (IS25LX512M_Exit4ByteAddressMode(&hxspi_nor[Instance], IS25LX512M_SPI_MODE,
                                           IS25LX512M_STR_TRANSFER) != IS25LX512M_OK)
  {
    ret = BSP_ERROR_COMPONENT_FAILURE;
  }
  else
  {
    XSPI_Nor_Ctx[Instance].AddressSize = IS25LX512M_3BYTES_SIZE;
    ret = BSP_ERROR_NONE;
  }

  return ret;
}

/**
  * @brief  This function suspends an ongoing erase command.
  * @param  Instance  XSPI instance
  * @retval BSP status
  */
int32_t BSP_XSPI_NOR_SuspendErase(uint32_t Instance)
{
  int32_t ret;

  /* Check if the instance is supported */
  if (Instance >= XSPI_NOR_INSTANCES_NUMBER)
  {
    ret = BSP_ERROR_WRONG_PARAM;
  }
  /* Check whether the device is busy (erase operation is in progress). */
  else if (BSP_XSPI_NOR_GetStatus(Instance) != BSP_ERROR_BUSY)
  {
    ret = BSP_ERROR_COMPONENT_FAILURE;
  }
  else if (IS25LX512M_Suspend(&hxspi_nor[Instance], XSPI_Nor_Ctx[Instance].InterfaceMode,
                              XSPI_Nor_Ctx[Instance].TransferRate) != IS25LX512M_OK)
  {
    ret = BSP_ERROR_COMPONENT_FAILURE;
  }
  else if (BSP_XSPI_NOR_GetStatus(Instance) != BSP_ERROR_XSPI_SUSPENDED)
  {
    ret = BSP_ERROR_COMPONENT_FAILURE;
  }
  else
  {
    ret = BSP_ERROR_NONE;
  }

  /* Return BSP status */
  return ret;
}

/**
  * @brief  This function resumes a paused erase command.
  * @param  Instance  XSPI instance
  * @retval BSP status
  */
int32_t BSP_XSPI_NOR_ResumeErase(uint32_t Instance)
{
  int32_t ret;

  /* Check if the instance is supported */
  if (Instance >= XSPI_NOR_INSTANCES_NUMBER)
  {
    ret = BSP_ERROR_WRONG_PARAM;
  }
  /* Check whether the device is busy (erase operation is in progress). */
  else if (BSP_XSPI_NOR_GetStatus(Instance) != BSP_ERROR_XSPI_SUSPENDED)
  {
    ret = BSP_ERROR_COMPONENT_FAILURE;
  }
  else if (IS25LX512M_Resume(&hxspi_nor[Instance], XSPI_Nor_Ctx[Instance].InterfaceMode,
                             XSPI_Nor_Ctx[Instance].TransferRate) != IS25LX512M_OK)
  {
    ret = BSP_ERROR_COMPONENT_FAILURE;
  }
  /*
  When this command is executed, the status register write in progress bit is set to 1, and
  the flag status register program erase controller bit is set to 0. This command is ignored
  if the device is not in a suspended state.
  */
  else if (BSP_XSPI_NOR_GetStatus(Instance) != BSP_ERROR_BUSY)
  {
    ret = BSP_ERROR_COMPONENT_FAILURE;
  }
  else
  {
    ret = BSP_ERROR_NONE;
  }

  /* Return BSP status */
  return ret;
}

/**
  * @brief  This function enter the XSPI memory in deep power down mode.
  * @param  Instance  XSPI instance
  * @retval BSP status
  */
int32_t BSP_XSPI_NOR_EnterDeepPowerDown(uint32_t Instance)
{
  int32_t ret;

  /* Check if the instance is supported */
  if (Instance >= XSPI_NOR_INSTANCES_NUMBER)
  {
    ret = BSP_ERROR_WRONG_PARAM;
  }
  else if (IS25LX512M_EnterPowerDown(&hxspi_nor[Instance], XSPI_Nor_Ctx[Instance].InterfaceMode,
                                     XSPI_Nor_Ctx[Instance].TransferRate) != IS25LX512M_OK)
  {
    ret = BSP_ERROR_COMPONENT_FAILURE;
  }
  else
  {
    ret = BSP_ERROR_NONE;
  }

  /* --- Memory takes 10us max to enter deep power down                         --- */

  /* Return BSP status */
  return ret;
}

/**
  * @brief  This function leave the XSPI memory from deep power down mode.
  * @param  Instance  XSPI instance
  * @retval BSP status
  */
int32_t BSP_XSPI_NOR_LeaveDeepPowerDown(uint32_t Instance)
{
  int32_t ret;

  /* Check if the instance is supported */
  if (Instance >= XSPI_NOR_INSTANCES_NUMBER)
  {
    return (BSP_ERROR_WRONG_PARAM);
  }

  if (IS25LX512M_ExitPowerDown(&hxspi_nor[Instance], XSPI_Nor_Ctx[Instance].InterfaceMode,
                               XSPI_Nor_Ctx[Instance].TransferRate) != IS25LX512M_OK)
  {
    ret = BSP_ERROR_COMPONENT_FAILURE;
  }
  else
  {
    ret = BSP_ERROR_NONE;
  }

  /* --- The dedicated exit command keeps nCS low for the required minimum time --- */
  /* --- Memory takes 30us min to leave deep power down                         --- */

  /* Return BSP status */
  return ret;
}

/**
  * @}
  */

/** @addtogroup STM32U3A6H_DK_XSPI_NOR_Private_Functions
  * @{
  */

/**
  * @brief  Initializes the XSPI MSP.
  * @param  hxspi XSPI handle
  * @retval None
  */
static void XSPI_NOR_MspInit(XSPI_HandleTypeDef *hxspi)
{
  GPIO_InitTypeDef GPIO_InitStruct;

  /* hxspi unused argument(s) compilation warning */
  UNUSED(hxspi);

#if defined(OCTOSPIM)
  /* Enable and reset OCTOSPIM  */
  __HAL_RCC_OCTOSPIM_CLK_ENABLE();
  __HAL_RCC_OCTOSPIM_FORCE_RESET();
  __HAL_RCC_OCTOSPIM_RELEASE_RESET();
#endif /* OCTOSPIM */

  /* Enable the XSPI memory interface clock */
  XSPI_NOR_CLK_ENABLE();

  /* Reset the XSPI memory interface */
  XSPI_NOR_FORCE_RESET();
  XSPI_NOR_RELEASE_RESET();

  /* Enable GPIO clocks */
  XSPI_NOR_CLK_GPIO_CLK_ENABLE();
  XSPI_NOR_DQS_GPIO_CLK_ENABLE();
  XSPI_NOR_CS_GPIO_CLK_ENABLE();
  XSPI_NOR_D0_GPIO_CLK_ENABLE();
  XSPI_NOR_D1_GPIO_CLK_ENABLE();
  XSPI_NOR_D2_GPIO_CLK_ENABLE();
  XSPI_NOR_D3_GPIO_CLK_ENABLE();
  XSPI_NOR_D4_GPIO_CLK_ENABLE();
  XSPI_NOR_D5_GPIO_CLK_ENABLE();
  XSPI_NOR_D6_GPIO_CLK_ENABLE();
  XSPI_NOR_D7_GPIO_CLK_ENABLE();

  /* XSPI CS GPIO pin configuration  */
  GPIO_InitStruct.Pin       = XSPI_NOR_CS_PIN;
  GPIO_InitStruct.Mode      = GPIO_MODE_AF_PP;
  GPIO_InitStruct.Pull      = GPIO_PULLUP;
  GPIO_InitStruct.Speed     = GPIO_SPEED_FREQ_VERY_HIGH;
  GPIO_InitStruct.Alternate = XSPI_NOR_CS_PIN_AF;
  HAL_GPIO_Init(XSPI_NOR_CS_GPIO_PORT, &GPIO_InitStruct);

  /* XSPI DQS GPIO pin configuration  */
  GPIO_InitStruct.Pin       = XSPI_NOR_DQS_PIN;
  GPIO_InitStruct.Alternate = XSPI_NOR_DQS_PIN_AF;
  HAL_GPIO_Init(XSPI_NOR_DQS_GPIO_PORT, &GPIO_InitStruct);

  /* XSPI CLK GPIO pin configuration  */
  GPIO_InitStruct.Pin       = XSPI_NOR_CLK_PIN;
  GPIO_InitStruct.Pull      = GPIO_NOPULL;
  GPIO_InitStruct.Alternate = XSPI_NOR_CLK_PIN_AF;
  HAL_GPIO_Init(XSPI_NOR_CLK_GPIO_PORT, &GPIO_InitStruct);

  /* XSPI D0 GPIO pin configuration  */
  GPIO_InitStruct.Pin       = XSPI_NOR_D0_PIN;
  GPIO_InitStruct.Alternate = XSPI_NOR_D0_PIN_AF;
  HAL_GPIO_Init(XSPI_NOR_D0_GPIO_PORT, &GPIO_InitStruct);

  /* XSPI D1 GPIO pin configuration  */
  GPIO_InitStruct.Pin       = XSPI_NOR_D1_PIN;
  GPIO_InitStruct.Alternate = XSPI_NOR_D1_PIN_AF;
  HAL_GPIO_Init(XSPI_NOR_D1_GPIO_PORT, &GPIO_InitStruct);

  /* XSPI D2 GPIO pin configuration  */
  GPIO_InitStruct.Pin       = XSPI_NOR_D2_PIN;
  GPIO_InitStruct.Alternate = XSPI_NOR_D2_PIN_AF;
  HAL_GPIO_Init(XSPI_NOR_D2_GPIO_PORT, &GPIO_InitStruct);

  /* XSPI D3 GPIO pin configuration  */
  GPIO_InitStruct.Pin       = XSPI_NOR_D3_PIN;
  GPIO_InitStruct.Alternate = XSPI_NOR_D3_PIN_AF;
  HAL_GPIO_Init(XSPI_NOR_D3_GPIO_PORT, &GPIO_InitStruct);

  /* XSPI D4 GPIO pin configuration  */
  GPIO_InitStruct.Pin       = XSPI_NOR_D4_PIN;
  GPIO_InitStruct.Alternate = XSPI_NOR_D4_PIN_AF;
  HAL_GPIO_Init(XSPI_NOR_D4_GPIO_PORT, &GPIO_InitStruct);

  /* XSPI D5 GPIO pin configuration  */
  GPIO_InitStruct.Pin       = XSPI_NOR_D5_PIN;
  GPIO_InitStruct.Alternate = XSPI_NOR_D5_PIN_AF;
  HAL_GPIO_Init(XSPI_NOR_D5_GPIO_PORT, &GPIO_InitStruct);

  /* XSPI D6 GPIO pin configuration  */
  GPIO_InitStruct.Pin       = XSPI_NOR_D6_PIN;
  GPIO_InitStruct.Alternate = XSPI_NOR_D6_PIN_AF;
  HAL_GPIO_Init(XSPI_NOR_D6_GPIO_PORT, &GPIO_InitStruct);

  /* XSPI D7 GPIO pin configuration  */
  GPIO_InitStruct.Pin       = XSPI_NOR_D7_PIN;
  GPIO_InitStruct.Alternate = XSPI_NOR_D7_PIN_AF;
  HAL_GPIO_Init(XSPI_NOR_D7_GPIO_PORT, &GPIO_InitStruct);
}

/**
  * @brief  De-Initializes the XSPI MSP.
  * @param  hxspi XSPI handle
  * @retval None
  */
static void XSPI_NOR_MspDeInit(XSPI_HandleTypeDef *hxspi)
{
  /* hxspi unused argument(s) compilation warning */
  UNUSED(hxspi);

  /* XSPI GPIO pins de-configuration  */
  HAL_GPIO_DeInit(XSPI_NOR_CLK_GPIO_PORT, XSPI_NOR_CLK_PIN);
  HAL_GPIO_DeInit(XSPI_NOR_DQS_GPIO_PORT, XSPI_NOR_DQS_PIN);
  HAL_GPIO_DeInit(XSPI_NOR_CS_GPIO_PORT, XSPI_NOR_CS_PIN);
  HAL_GPIO_DeInit(XSPI_NOR_D0_GPIO_PORT, XSPI_NOR_D0_PIN);
  HAL_GPIO_DeInit(XSPI_NOR_D1_GPIO_PORT, XSPI_NOR_D1_PIN);
  HAL_GPIO_DeInit(XSPI_NOR_D2_GPIO_PORT, XSPI_NOR_D2_PIN);
  HAL_GPIO_DeInit(XSPI_NOR_D3_GPIO_PORT, XSPI_NOR_D3_PIN);
  HAL_GPIO_DeInit(XSPI_NOR_D4_GPIO_PORT, XSPI_NOR_D4_PIN);
  HAL_GPIO_DeInit(XSPI_NOR_D5_GPIO_PORT, XSPI_NOR_D5_PIN);
  HAL_GPIO_DeInit(XSPI_NOR_D6_GPIO_PORT, XSPI_NOR_D6_PIN);
  HAL_GPIO_DeInit(XSPI_NOR_D7_GPIO_PORT, XSPI_NOR_D7_PIN);

  /* Reset the XSPI memory interface */
  XSPI_NOR_FORCE_RESET();
  XSPI_NOR_RELEASE_RESET();

  /* Disable the XSPI memory interface clock */
  XSPI_NOR_CLK_DISABLE();
}

/**
  * @brief  Calculate the XSPI clock prescaler for the selected transfer rate.
  * @param  xspi_clk       XSPI peripheral clock frequency
  * @param  transfer_rate  XSPI transfer rate
  * @retval Zero-based XSPI clock prescaler
  */
static uint32_t XSPI_NOR_GetClockPrescaler(uint32_t xspi_clk,
                                           BSP_XSPI_NOR_Transfer_t transfer_rate)
{
  uint32_t max_freq;
  uint32_t divider;

  if (transfer_rate == BSP_XSPI_NOR_DTR_TRANSFER)
  {
    max_freq = XSPI_NOR_DTR_MAX_FREQ;
  }
  else
  {
    max_freq = XSPI_NOR_STR_MAX_FREQ;
  }

  divider = xspi_clk / max_freq;
  if ((xspi_clk % max_freq) != 0U)
  {
    divider++;
  }

  return (divider > 0U) ? (divider - 1U) : 0U;
}

/**
  * @brief  This function reset the XSPI memory.
  * @param  Instance  XSPI instance
  * @retval BSP status
  */
static int32_t XSPI_NOR_ResetMemory(uint32_t Instance)
{
  int32_t ret = BSP_ERROR_NONE;

  if (IS25LX512M_ResetEnable(&hxspi_nor[Instance], BSP_XSPI_NOR_SPI_MODE,
                             BSP_XSPI_NOR_STR_TRANSFER) != IS25LX512M_OK)
  {
    ret = BSP_ERROR_COMPONENT_FAILURE;
  }
  else if (IS25LX512M_ResetMemory(&hxspi_nor[Instance], BSP_XSPI_NOR_SPI_MODE,
                                  BSP_XSPI_NOR_STR_TRANSFER) != IS25LX512M_OK)
  {
    ret = BSP_ERROR_COMPONENT_FAILURE;
  }
  else if (IS25LX512M_ResetEnable(&hxspi_nor[Instance], BSP_XSPI_NOR_OPI_MODE,
                                  BSP_XSPI_NOR_STR_TRANSFER) != IS25LX512M_OK)
  {
    ret = BSP_ERROR_COMPONENT_FAILURE;
  }
  else if (IS25LX512M_ResetMemory(&hxspi_nor[Instance], BSP_XSPI_NOR_OPI_MODE,
                                  BSP_XSPI_NOR_STR_TRANSFER) != IS25LX512M_OK)
  {
    ret = BSP_ERROR_COMPONENT_FAILURE;
  }
  else if (IS25LX512M_ResetEnable(&hxspi_nor[Instance], BSP_XSPI_NOR_OPI_MODE,
                                  BSP_XSPI_NOR_DTR_TRANSFER) != IS25LX512M_OK)
  {
    ret = BSP_ERROR_COMPONENT_FAILURE;
  }
  else if (IS25LX512M_ResetMemory(&hxspi_nor[Instance], BSP_XSPI_NOR_OPI_MODE,
                                  BSP_XSPI_NOR_DTR_TRANSFER) != IS25LX512M_OK)
  {
    ret = BSP_ERROR_COMPONENT_FAILURE;
  }
  else
  {
    XSPI_Nor_Ctx[Instance].IsInitialized = XSPI_ACCESS_INDIRECT;     /* After reset S/W setting to indirect access  */
    XSPI_Nor_Ctx[Instance].InterfaceMode = BSP_XSPI_NOR_SPI_MODE;    /* After reset H/W back to SPI mode by default */
    XSPI_Nor_Ctx[Instance].TransferRate  = BSP_XSPI_NOR_STR_TRANSFER; /* After reset S/W setting to STR mode        */

    /* After SWreset CMD, wait in case SWReset occurred during erase operation */
    HAL_Delay(IS25LX512M_RESET_MAX_TIME);
  }

  /* Return BSP status */
  return ret;
}

/**
  * @brief  This function enables the octal DTR mode of the memory.
  * @param  Instance  XSPI instance
  * @retval BSP status
  */
static int32_t XSPI_NOR_EnterOPIDTRMode(uint32_t Instance)
{
  int32_t ret;
  uint8_t reg[2] = {0};
  uint32_t xspi_clk;
  /* Direct mapping between IS25LX512 dummy cycles number, and final value written in configuration register */
  uint8_t dummy_cycles = IS25LX512M_DUMMY_CYCLES_OCTAL_READ;

  /* Enable write operations */
  if (IS25LX512M_WriteEnable(&hxspi_nor[Instance], XSPI_Nor_Ctx[Instance].InterfaceMode,
                             XSPI_Nor_Ctx[Instance].TransferRate) != IS25LX512M_OK)
  {
    ret = BSP_ERROR_COMPONENT_FAILURE;
  }
  /* Write Configuration register (with new dummy cycles) */
  else if (IS25LX512M_WriteConfigRegister(&hxspi_nor[Instance], XSPI_Nor_Ctx[Instance].InterfaceMode,
                                          XSPI_Nor_Ctx[Instance].TransferRate, IS25LX512M_3BYTES_SIZE,
                                          IS25LX512M_CR_ADDR_DC,
                                          dummy_cycles) != IS25LX512M_OK)
  {
    ret = BSP_ERROR_COMPONENT_FAILURE;
  }
  /* Write Configuration register (with selected driver strength) */
  else if (IS25LX512M_WriteEnable(&hxspi_nor[Instance], XSPI_Nor_Ctx[Instance].InterfaceMode,
                                  XSPI_Nor_Ctx[Instance].TransferRate) != IS25LX512M_OK)
  {
    ret = BSP_ERROR_COMPONENT_FAILURE;
  }
  else if (IS25LX512M_WriteConfigRegister(&hxspi_nor[Instance], XSPI_Nor_Ctx[Instance].InterfaceMode,
                                          XSPI_Nor_Ctx[Instance].TransferRate, IS25LX512M_3BYTES_SIZE,
                                          IS25LX512M_CR_ADDR_ODS,
                                          IS25LX512M_DRIVER_STRENGTH) != IS25LX512M_OK)
  {
    ret = BSP_ERROR_COMPONENT_FAILURE;
  }
  /* Enable write operation */
  else if (IS25LX512M_WriteEnable(&hxspi_nor[Instance], XSPI_Nor_Ctx[Instance].InterfaceMode,
                                  XSPI_Nor_Ctx[Instance].TransferRate) != IS25LX512M_OK)
  {
    ret = BSP_ERROR_COMPONENT_FAILURE;
  }
  /* Write Configuration register 2 (with Octal I/O SPI protocol) */
  else if (IS25LX512M_WriteConfigRegister(&hxspi_nor[Instance], XSPI_Nor_Ctx[Instance].InterfaceMode,
                                          XSPI_Nor_Ctx[Instance].TransferRate, IS25LX512M_3BYTES_SIZE,
                                          IS25LX512M_CR_ADDR_MODE,
                                          IS25LX512M_CR_DOPI) != IS25LX512M_OK)
  {
    ret = BSP_ERROR_COMPONENT_FAILURE;
  }
  else
  {
    /* Wait that the configuration is effective and check that memory is ready */
    HAL_Delay(IS25LX512M_WRITE_REG_MAX_TIME);

    /* Reconfigure the memory type of the peripheral */
    hxspi_nor[Instance].Init.MemoryType            = HAL_XSPI_MEMTYPE_MICRON;
    hxspi_nor[Instance].Init.DelayHoldQuarterCycle = HAL_XSPI_DHQC_ENABLE;
    xspi_clk = HAL_RCCEx_GetPeriphCLKFreq(RCC_PERIPHCLK_OCTOSPI);
    hxspi_nor[Instance].Init.ClockPrescaler = XSPI_NOR_GetClockPrescaler(xspi_clk, BSP_XSPI_NOR_DTR_TRANSFER);
    if (HAL_XSPI_Init(&hxspi_nor[Instance]) != HAL_OK)
    {
      ret = BSP_ERROR_PERIPH_FAILURE;
    }
    /* Check Flash busy */
    else if (IS25LX512M_AutoPollingMemReady(&hxspi_nor[Instance], BSP_XSPI_NOR_OPI_MODE,
                                            BSP_XSPI_NOR_DTR_TRANSFER) != IS25LX512M_OK)
    {
      ret = BSP_ERROR_COMPONENT_FAILURE;
    }
    /* Check the configuration has been correctly done */
    else if (IS25LX512M_ReadConfigRegister(&hxspi_nor[Instance], BSP_XSPI_NOR_OPI_MODE, BSP_XSPI_NOR_DTR_TRANSFER,
                                           IS25LX512M_4BYTES_SIZE, IS25LX512M_CR_ADDR_MODE, reg) != IS25LX512M_OK)
    {
      ret = BSP_ERROR_COMPONENT_FAILURE;
    }
    else if (reg[0] != IS25LX512M_CR_DOPI)
    {
      ret = BSP_ERROR_COMPONENT_FAILURE;
    }
    else
    {
      ret = BSP_ERROR_NONE;
    }
  }

  /* Return BSP status */
  return ret;
}

/**
  * @brief  This function enables the SPI STR mode of the memory.
  * @param  Instance  XSPI instance
  * @retval BSP status
  */
static int32_t XSPI_NOR_EnterSPISTRMode(uint32_t Instance)
{
  int32_t ret;
  uint8_t reg[2] = {0};
  uint32_t xspi_clk;
  /* Direct mapping between IS25LX512 dummy cycles number, and final value written in configuration register */
  uint8_t dummy_cycles = IS25LX512M_DUMMY_CYCLES_FAST_READ;

  /* Enable write operations */
  if (IS25LX512M_WriteEnable(&hxspi_nor[Instance], XSPI_Nor_Ctx[Instance].InterfaceMode,
                             XSPI_Nor_Ctx[Instance].TransferRate) != IS25LX512M_OK)
  {
    ret = BSP_ERROR_COMPONENT_FAILURE;
  }
  /* Write Configuration register 2 (with new dummy cycles) */
  else if (IS25LX512M_WriteConfigRegister(&hxspi_nor[Instance], XSPI_Nor_Ctx[Instance].InterfaceMode,
                                          XSPI_Nor_Ctx[Instance].TransferRate, IS25LX512M_4BYTES_SIZE,
                                          IS25LX512M_CR_ADDR_DC,
                                          dummy_cycles) != IS25LX512M_OK)
  {
    ret = BSP_ERROR_COMPONENT_FAILURE;
  }
  /* Write Configuration register (with selected driver strength) */
  else if (IS25LX512M_WriteEnable(&hxspi_nor[Instance], XSPI_Nor_Ctx[Instance].InterfaceMode,
                                  XSPI_Nor_Ctx[Instance].TransferRate) != IS25LX512M_OK)
  {
    ret = BSP_ERROR_COMPONENT_FAILURE;
  }
  else if (IS25LX512M_WriteConfigRegister(&hxspi_nor[Instance], XSPI_Nor_Ctx[Instance].InterfaceMode,
                                          XSPI_Nor_Ctx[Instance].TransferRate, IS25LX512M_4BYTES_SIZE,
                                          IS25LX512M_CR_ADDR_ODS,
                                          IS25LX512M_DRIVER_STRENGTH) != IS25LX512M_OK)
  {
    ret = BSP_ERROR_COMPONENT_FAILURE;
  }
  /* Enable write operations */
  else if (IS25LX512M_WriteEnable(&hxspi_nor[Instance], XSPI_Nor_Ctx[Instance].InterfaceMode,
                                  XSPI_Nor_Ctx[Instance].TransferRate) != IS25LX512M_OK)
  {
    ret = BSP_ERROR_COMPONENT_FAILURE;
  }
  /* Write Configuration register (with Octal DTR protocol) */
  else if (IS25LX512M_WriteConfigRegister(&hxspi_nor[Instance], XSPI_Nor_Ctx[Instance].InterfaceMode,
                                          XSPI_Nor_Ctx[Instance].TransferRate, IS25LX512M_4BYTES_SIZE,
                                          IS25LX512M_CR_ADDR_MODE,
                                          IS25LX512M_CR_SPI) != IS25LX512M_OK)
  {
    ret = BSP_ERROR_COMPONENT_FAILURE;
  }
  else
  {
    /* Wait that the configuration is effective and check that memory is ready */
    HAL_Delay(IS25LX512M_WRITE_REG_MAX_TIME);

    /* Reconfigure the peripheral after the memory has switched to SPI. */
    hxspi_nor[Instance].Init.DelayHoldQuarterCycle = HAL_XSPI_DHQC_DISABLE;
    xspi_clk = HAL_RCCEx_GetPeriphCLKFreq(RCC_PERIPHCLK_OCTOSPI);
    hxspi_nor[Instance].Init.ClockPrescaler = XSPI_NOR_GetClockPrescaler(xspi_clk, BSP_XSPI_NOR_STR_TRANSFER);
    if (HAL_XSPI_Init(&hxspi_nor[Instance]) != HAL_OK)
    {
      ret = BSP_ERROR_PERIPH_FAILURE;
    }
    /* Check Flash busy */
    else if (IS25LX512M_AutoPollingMemReady(&hxspi_nor[Instance], BSP_XSPI_NOR_SPI_MODE,
                                            BSP_XSPI_NOR_STR_TRANSFER) != IS25LX512M_OK)
    {
      ret = BSP_ERROR_COMPONENT_FAILURE;
    }
    /* Check the configuration has been correctly done */
    else if (IS25LX512M_ReadConfigRegister(&hxspi_nor[Instance], BSP_XSPI_NOR_SPI_MODE, BSP_XSPI_NOR_STR_TRANSFER,
                                           IS25LX512M_3BYTES_SIZE, IS25LX512M_CR_ADDR_MODE, reg) != IS25LX512M_OK)
    {
      ret = BSP_ERROR_COMPONENT_FAILURE;
    }
    else if (reg[0] != IS25LX512M_CR_SPI)
    {
      ret = BSP_ERROR_COMPONENT_FAILURE;
    }
    else
    {
      ret = BSP_ERROR_NONE;
    }
  }

  /* Return BSP status */
  return ret;
}

/**
  * @brief  This function enables delay block.
  * @param  hxspi OSPI handle
  * @retval BSP status
  */
static int32_t XSPI_DLYB_Enable(XSPI_HandleTypeDef *hxspi)
{
  HAL_XSPI_DLYB_CfgTypeDef dlyb_cfg, dlyb_cfg_test;
  int32_t ret = BSP_ERROR_NONE;
  uint32_t div_value = 4;

  /* Delay block configuration ------------------------------------------------ */
  if (HAL_XSPI_DLYB_GetClockPeriod(hxspi, &dlyb_cfg) != HAL_OK)
  {
    ret = BSP_ERROR_PERIPH_FAILURE;
  }

  /* PhaseSel is divided by 4 (emperic value)*/
  dlyb_cfg.PhaseSel /= div_value;

  /* save the present configuration for check*/
  dlyb_cfg_test = dlyb_cfg;

  /*set delay block configuration*/
  if (HAL_XSPI_DLYB_SetConfig(hxspi, &dlyb_cfg) != HAL_OK)
  {
    ret = BSP_ERROR_PERIPH_FAILURE;
  }

  /*check the set value*/
  if (HAL_XSPI_DLYB_GetConfig(hxspi, &dlyb_cfg) != HAL_OK)
  {
    ret = BSP_ERROR_PERIPH_FAILURE;
  }

  if ((dlyb_cfg.PhaseSel != dlyb_cfg_test.PhaseSel) || (dlyb_cfg.Units != dlyb_cfg_test.Units))
  {
    ret = BSP_ERROR_PERIPH_FAILURE;
  }

  /* Return BSP status */
  return ret;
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

/**
  * @}
  */

/**
  * @}
  */

