/**
  ******************************************************************************
  * @file    stm32u3a6h_discovery_mic.h
  * @brief   This file contains definitions for the CMM4030 microphone BSP wrapper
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
#ifndef STM32U3A6H_DISCOVERY_MIC_H
#define STM32U3A6H_DISCOVERY_MIC_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32u3a6h_discovery_conf.h"
#include "stm32u3a6h_discovery_errno.h"
#include "cmm4030_mic.h"

/** @addtogroup BSP
  * @{
  */

/** @addtogroup STM32U3A6H_DK
  * @{
  */

/** @defgroup STM32U3A6H_DK_MICROPHONE STM32U3A6H-DK Microphone
  * @brief BSP wrapper and board configuration for the CMM4030 microphone.
  * @{
  */

/* Microphone instances number */
#define MIC_INSTANCES_NBR    1U

/* CMM4030 microphone board wiring on ADF1. */
#define CMM4030_ADF1_CK_PIN                GPIO_PIN_10
#define CMM4030_ADF1_CK_GPIO_PORT          GPIOC
#define CMM4030_ADF1_CK_GPIO_CLK_ENABLE()  __HAL_RCC_GPIOC_CLK_ENABLE()
#define CMM4030_ADF1_CK_GPIO_CLK_DISABLE() __HAL_RCC_GPIOC_CLK_DISABLE()
#define CMM4030_ADF1_CK_AF                 GPIO_AF3_ADF1

#define CMM4030_ADF1_SDI_PIN                GPIO_PIN_11
#define CMM4030_ADF1_SDI_GPIO_PORT          GPIOC
#define CMM4030_ADF1_SDI_GPIO_CLK_ENABLE()  __HAL_RCC_GPIOC_CLK_ENABLE()
#define CMM4030_ADF1_SDI_GPIO_CLK_DISABLE() __HAL_RCC_GPIOC_CLK_DISABLE()
#define CMM4030_ADF1_SDI_AF                 GPIO_AF3_ADF1

/* A/B test presets for the CMM4030 hardware ADF/MDF path.
   Config A: recorder-style settings with FALLING edge.
   Config B: same settings with RISING edge. */
#define CMM4030_ADF1_CONFIG_A               0U
#define CMM4030_ADF1_CONFIG_B               1U

#ifndef CMM4030_ADF1_CONFIG_SELECT
#define CMM4030_ADF1_CONFIG_SELECT          CMM4030_ADF1_CONFIG_A
#endif /* CMM4030_ADF1_CONFIG_SELECT */

#if (CMM4030_ADF1_CONFIG_SELECT == CMM4030_ADF1_CONFIG_A)
#define CMM4030_ADF1_BITSTREAM_EDGE         MDF_BITSTREAM0_FALLING
#elif (CMM4030_ADF1_CONFIG_SELECT == CMM4030_ADF1_CONFIG_B)
#define CMM4030_ADF1_BITSTREAM_EDGE         MDF_BITSTREAM0_RISING
#else
#error "Unsupported CMM4030_ADF1_CONFIG_SELECT value"
#endif /* (CMM4030_ADF1_CONFIG_SELECT == CMM4030_ADF1_CONFIG_A) */

/* ADF configuration for CMM4030DT PCM recording. */
#ifndef CMM4030_ADF1_OUTPUT_CLOCK_HZ
#define CMM4030_ADF1_OUTPUT_CLOCK_HZ        2000000U
#endif /* CMM4030_ADF1_OUTPUT_CLOCK_HZ */

#ifndef CMM4030_ADF1_PROC_CLOCK_DIVIDER
#define CMM4030_ADF1_PROC_CLOCK_DIVIDER     2U
#endif /* CMM4030_ADF1_PROC_CLOCK_DIVIDER */

#ifndef CMM4030_ADF1_OUTPUT_CLOCK_DIVIDER
#define CMM4030_ADF1_OUTPUT_CLOCK_DIVIDER   12U
#endif /* CMM4030_ADF1_OUTPUT_CLOCK_DIVIDER */

#ifndef CMM4030_ADF1_FILTER_DECIMATION
#define CMM4030_ADF1_FILTER_DECIMATION      32U
#endif /* CMM4030_ADF1_FILTER_DECIMATION */

#ifndef CMM4030_ADF1_FILTER_GAIN
#define CMM4030_ADF1_FILTER_GAIN            -10
#endif /* CMM4030_ADF1_FILTER_GAIN */

#ifndef CMM4030_ADF1_RSF_DECIMATION
#define CMM4030_ADF1_RSF_DECIMATION         MDF_RSF_DECIMATION_RATIO_4
#endif /* CMM4030_ADF1_RSF_DECIMATION */

#define MIC_MIN_NOISE_LEVEL  200


/* Exported functions --------------------------------------------------------*/
/**
  * @brief  Initialize the microphone instance.
  * @param  Instance Microphone instance index.
  * @param  Config Pointer to the microphone configuration.
  * @param  PdmBuffer Pointer to the PDM DMA buffer.
  * @param  PcmBuffer Pointer to the PCM output buffer.
  * @retval BSP status.
  */
int32_t BSP_MIC_Init(uint32_t Instance, const cmm4030_config_t *Config, uint8_t *PdmBuffer, void *PcmBuffer);

/**
  * @brief  De-initialize the microphone instance.
  * @param  Instance Microphone instance index.
  * @retval BSP status.
  */
int32_t BSP_MIC_DeInit(uint32_t Instance);

/**
  * @brief  Start microphone capture.
  * @param  Instance Microphone instance index.
  * @retval BSP status.
  */
int32_t BSP_MIC_Start(uint32_t Instance);

/**
  * @brief  Stop microphone capture.
  * @param  Instance Microphone instance index.
  * @retval BSP status.
  */
int32_t BSP_MIC_Stop(uint32_t Instance);

/**
  * @brief  Convert the first DMA half-buffer from PDM to PCM.
  * @param  Instance Microphone instance index.
  * @param  PcmSamples Pointer to the produced PCM sample count.
  * @retval BSP status.
  */
int32_t BSP_MIC_ProcessHalf(uint32_t Instance, uint32_t *PcmSamples);

/**
  * @brief  Convert the second DMA half-buffer from PDM to PCM.
  * @param  Instance Microphone instance index.
  * @param  PcmSamples Pointer to the produced PCM sample count.
  * @retval BSP status.
  */
int32_t BSP_MIC_ProcessFull(uint32_t Instance, uint32_t *PcmSamples);

/**
  * @brief  Notify the component driver that the first DMA half completed.
  * @param  Instance Microphone instance index.
  */
void BSP_MIC_DmaHalfCpltCallback(uint32_t Instance);

/**
  * @brief  Notify the component driver that the full DMA buffer completed.
  * @param  Instance Microphone instance index.
  */
void BSP_MIC_DmaCpltCallback(uint32_t Instance);

/**
  * @brief  Notify the component driver about a DMA error.
  * @param  Instance Microphone instance index.
  */
void BSP_MIC_DmaErrorCallback(uint32_t Instance);

int32_t BSP_CMM4030_MspInit(void);
int32_t BSP_CMM4030_MspDeInit(void);

/* Board backend hooks used by the component driver wrapper. */
/**
  * @brief  Configure the microphone input clock.
  * @param  ClockHz Requested PDM clock frequency in hertz.
  * @retval BSP status.
  */
int32_t BSP_CMM4030_SetClockHz(uint32_t ClockHz);

/**
  * @brief  Start the PDM DMA transfer.
  * @param  PdmBuffer Pointer to the destination PDM buffer.
  * @param  PdmBytes Size of the PDM buffer in bytes.
  * @retval BSP status.
  */
int32_t BSP_CMM4030_StartDma(void *PdmBuffer, uint32_t PdmBytes);

/**
  * @brief  Stop the PDM DMA transfer.
  * @retval BSP status.
  */
int32_t BSP_CMM4030_StopDma(void);

/**
  * @brief  Enable the microphone frontend.
  * @retval BSP status.
  */
int32_t BSP_CMM4030_Enable(void);

/**
  * @brief  Disable the microphone frontend.
  * @retval BSP status.
  */
int32_t BSP_CMM4030_Disable(void);

/**
  * @brief  Convert one microphone DMA block to PCM samples.
  * @param  PdmBuffer Pointer to the DMA input buffer.
  * @param  PdmBytes Size of the DMA input buffer in bytes.
  * @param  PcmBuffer Pointer to the PCM output buffer.
  * @param  PcmSamples Pointer to the produced sample count.
  * @retval BSP status.
  * @note   The STM32U3A6H-DK microphone frontend uses the MDF hardware path
  *         to perform filtering and decimation before DMA transfer. As a
  *         result, this function copies the produced int16 sample block into
  *         the PCM workspace instead of running a software PDM-to-PCM
  *         conversion algorithm.
  */
int32_t BSP_CMM4030_DmaBlockToPcm(const uint8_t *PdmBuffer, uint32_t PdmBytes,
                                  int16_t *PcmBuffer, uint32_t *PcmSamples);

/**
  * @brief  Handle the MDF global interrupt for the board microphone path.
  * @retval None.
  */
void BSP_CMM4030_IRQHandler(void);

/**
  * @brief  Handle the GPDMA interrupt used by the board microphone path.
  * @retval None.
  */
void BSP_CMM4030_DMA_IRQHandler(void);

/**
  * @brief  Get the number of MDF sound activity events since last reset.
  * @retval Monotonic SAD event counter.
  */
uint32_t BSP_CMM4030_GetSadEvents(void);

/**
  * @brief  Reset the MDF sound activity event counter.
  * @retval None.
  */
void BSP_CMM4030_ResetSadEvents(void);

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

#endif /* STM32U3A6H_DISCOVERY_MIC_H */

