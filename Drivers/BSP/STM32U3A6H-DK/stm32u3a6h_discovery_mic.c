/**
  ******************************************************************************
  * @file    stm32u3a6h_discovery_mic.c
  * @brief   This file provides a generic wrapper to use the CMM4030 microphone
  *          on the STM32U3A6H-DK board.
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

/* Includes ------------------------------------------------------------------*/
#include "stm32u3a6h_discovery_mic.h"
#include "stm32u3a6h_discovery.h"
#include "stm32u3xx_hal_dma_ex.h"
#include <string.h>

/* Private variables ---------------------------------------------------------*/
static cmm4030_t MicObj[MIC_INSTANCES_NBR];
static uint32_t MicIsInitialized[MIC_INSTANCES_NBR];
static uint32_t MicMspIsInitialized;
static uint32_t MicBackendIsInitialized;
static uint32_t MicKernelClockHz;
static int32_t MicMspInitStatus = BSP_ERROR_NONE;
static cmm4030_config_t MicConfig;
static MDF_HandleTypeDef MicMdfHandle;
static MDF_FilterConfigTypeDef MicMdfFilterConfig;
static DMA_NodeTypeDef MicDmaNode;
static DMA_QListTypeDef MicDmaQueue;
static DMA_HandleTypeDef MicDmaHandle;
static volatile uint32_t MicSadEventCount;

/* Private function prototypes -----------------------------------------------*/
static int32_t MIC_StatusToBsp(int32_t Status);
static int32_t MIC_EnableAdfKernelClock(void);
static uint32_t MIC_GetRequiredPcmSamples(uint32_t DmaBufferBytes);
static int32_t MIC_ConfigFilter(uint32_t InputClockHz);
static int32_t MIC_SetClockHz(void *Handle, uint32_t Hz);
static int32_t MIC_StartDma(void *Handle, void *PdmBuffer, uint32_t PdmBytes);
static int32_t MIC_StopDma(void *Handle);
static int32_t MIC_Enable(void *Handle);
static int32_t MIC_Disable(void *Handle);
static int32_t MIC_DmaBlockToPcm(void *Handle, const uint8_t *Pdm,
                                 uint32_t PdmBytes, void *Pcm,
                                 cmm4030_pcm_format_t PcmFormat,
                                 uint32_t PcmCapacitySamples,
                                 uint32_t *PcmSamples);
static void MIC_DelayMs(void *Handle, uint32_t DelayMs);

/* Private functions ---------------------------------------------------------*/
/**
  * @brief  Translate CMM4030 status codes to BSP status codes.
  * @param  Status Component driver status code.
  * @retval BSP status.
  */
static int32_t MIC_StatusToBsp(int32_t Status)
{
  switch (Status)
  {
    case CMM4030_OK:
      return BSP_ERROR_NONE;

    case CMM4030_E_NULL:
    case CMM4030_E_PARAM:
    case CMM4030_E_RANGE:
      return BSP_ERROR_WRONG_PARAM;

    case CMM4030_E_STATE:
      return BSP_ERROR_BUSY;

    case CMM4030_E_OVERRUN:
      return BSP_ERROR_PERIPH_FAILURE;

    case CMM4030_E_IO:
    default:
      return BSP_ERROR_COMPONENT_FAILURE;
  }
}

/**
  * @brief  Enable the dedicated ADF kernel clock source used by the microphone.
  * @retval BSP status.
  */
static int32_t MIC_EnableAdfKernelClock(void)
{
  RCC_OscInitTypeDef OscInitStruct = {0};
  RCC_PeriphCLKInitTypeDef PeriphClkInit = {0};

  OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_MSIK;
  OscInitStruct.MSIKState = RCC_MSI_ON;
  OscInitStruct.MSIKSource = RCC_MSI_RC0;
  OscInitStruct.MSIKDiv = RCC_MSI_DIV2;
  if (HAL_RCC_OscConfig(&OscInitStruct) != HAL_OK)
  {
    return BSP_ERROR_CLOCK_FAILURE;
  }

  PeriphClkInit.PeriphClockSelection = RCC_PERIPHCLK_ADF1;
  PeriphClkInit.Adf1ClockSelection = RCC_ADF1CLKSOURCE_MSIK;
  if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInit) != HAL_OK)
  {
    return BSP_ERROR_CLOCK_FAILURE;
  }

  MicKernelClockHz = MSIRC0_VALUE / 2U;
  (void)MicKernelClockHz;
  return BSP_ERROR_NONE;
}

/**
  * @brief  Compute the PCM output capacity required for one DMA half-buffer.
  * @param  DmaBufferBytes Full DMA buffer size in bytes.
  * @retval Required PCM sample capacity for one half-buffer.
  */
static uint32_t MIC_GetRequiredPcmSamples(uint32_t DmaBufferBytes)
{
  return DmaBufferBytes / (2U * sizeof(int16_t));
}

/**
  * @brief  Configure the MDF filter for the active microphone stream.
  * @param  InputClockHz MDF output clock routed to the microphone.
  * @retval BSP status.
  */
static int32_t MIC_ConfigFilter(uint32_t InputClockHz)
{
  if (InputClockHz != CMM4030_ADF1_OUTPUT_CLOCK_HZ)
  {
    return BSP_ERROR_CLOCK_FAILURE;
  }

  memset(&MicMdfFilterConfig, 0, sizeof(MicMdfFilterConfig));
  MicMdfFilterConfig.DataSource = MDF_DATA_SOURCE_BSMX;
  MicMdfFilterConfig.Delay = 0U;
  MicMdfFilterConfig.CicMode = MDF_ONE_FILTER_SINC5;
  MicMdfFilterConfig.DecimationRatio = CMM4030_ADF1_FILTER_DECIMATION;
  MicMdfFilterConfig.Gain = CMM4030_ADF1_FILTER_GAIN;
  MicMdfFilterConfig.ReshapeFilter.Activation = ENABLE;
  MicMdfFilterConfig.ReshapeFilter.DecimationRatio = CMM4030_ADF1_RSF_DECIMATION;
  MicMdfFilterConfig.HighPassFilter.Activation = ENABLE;
  MicMdfFilterConfig.HighPassFilter.CutOffFrequency = MDF_HPF_CUTOFF_0_0025FPCM;
  MicMdfFilterConfig.SoundActivity.Activation = ENABLE;
  MicMdfFilterConfig.SoundActivity.Mode = MDF_SAD_VOICE_ACTIVITY_DETECTOR;
  MicMdfFilterConfig.SoundActivity.FrameSize = MDF_SAD_8_PCM_SAMPLES;
  MicMdfFilterConfig.SoundActivity.Hysteresis = ENABLE;
  MicMdfFilterConfig.SoundActivity.SoundTriggerEvent = MDF_SAD_ENTER_EXIT_DETECT;
  MicMdfFilterConfig.SoundActivity.DataMemoryTransfer = MDF_SAD_MEMORY_TRANSFER_ALWAYS;
  MicMdfFilterConfig.SoundActivity.MinNoiseLevel = MIC_MIN_NOISE_LEVEL;
  MicMdfFilterConfig.SoundActivity.HangoverWindow = MDF_SAD_HANGOVER_512_FRAMES;
  MicMdfFilterConfig.SoundActivity.LearningFrames = MDF_SAD_LEARNING_2_FRAMES;
  MicMdfFilterConfig.SoundActivity.AmbientNoiseSlope = 0;
  MicMdfFilterConfig.SoundActivity.SignalNoiseThreshold = MDF_SAD_SIGNAL_NOISE_6DB;
  MicMdfFilterConfig.SoundActivity.SoundLevelInterrupt = DISABLE;
  MicMdfFilterConfig.AcquisitionMode = MDF_MODE_ASYNC_CONT;
  MicMdfFilterConfig.FifoThreshold = MDF_FIFO_THRESHOLD_NOT_EMPTY;
  MicMdfFilterConfig.DiscardSamples = 0U;
  return BSP_ERROR_NONE;
}

/**
  * @brief  Configure the microphone clock backend.
  * @param  Handle Unused backend handle.
  * @param  Hz Requested clock frequency in hertz.
  * @retval BSP status.
  */
static int32_t MIC_SetClockHz(void *Handle, uint32_t Hz)
{
  UNUSED(Handle);
  return BSP_CMM4030_SetClockHz(Hz);
}

/**
  * @brief  Start the microphone DMA transfer.
  * @param  Handle Unused backend handle.
  * @param  PdmBuffer Pointer to the PDM destination buffer.
  * @param  PdmBytes Size of the DMA transfer in bytes.
  * @retval BSP status.
  */
static int32_t MIC_StartDma(void *Handle, void *PdmBuffer, uint32_t PdmBytes)
{
  UNUSED(Handle);
  return BSP_CMM4030_StartDma(PdmBuffer, PdmBytes);
}

/**
  * @brief  Stop the microphone DMA transfer.
  * @param  Handle Unused backend handle.
  * @retval BSP status.
  */
static int32_t MIC_StopDma(void *Handle)
{
  UNUSED(Handle);
  return BSP_CMM4030_StopDma();
}

/**
  * @brief  Enable the microphone frontend backend.
  * @param  Handle Unused backend handle.
  * @retval BSP status.
  */
static int32_t MIC_Enable(void *Handle)
{
  UNUSED(Handle);
  return BSP_CMM4030_Enable();
}

/**
  * @brief  Disable the microphone frontend backend.
  * @param  Handle Unused backend handle.
  * @retval BSP status.
  */
static int32_t MIC_Disable(void *Handle)
{
  UNUSED(Handle);
  return BSP_CMM4030_Disable();
}

/**
  * @brief  Convert one microphone DMA block into PCM samples.
  * @param  Handle Unused backend handle.
  * @param  Pdm Pointer to the microphone DMA input buffer.
  * @param  PdmBytes Size of the DMA input buffer in bytes.
  * @param  Pcm Pointer to the PCM output buffer.
  * @param  PcmFormat Requested PCM output format.
  * @param  PcmCapacitySamples Capacity of the PCM output buffer in samples.
  * @param  PcmSamples Pointer to the produced sample count.
  * @retval BSP status.
  * @note   In the current STM32U3A6H-DK microphone path, the MDF frontend
  *         already performs the filtering and decimation stage. This helper
  *         therefore forwards the DMA block as PCM16 samples into the work
  *         buffer rather than performing a software PDM bitstream decoding.
  */
static int32_t MIC_DmaBlockToPcm(void *Handle, const uint8_t *Pdm,
                                 uint32_t PdmBytes, void *Pcm,
                                 cmm4030_pcm_format_t PcmFormat,
                                 uint32_t PcmCapacitySamples,
                                 uint32_t *PcmSamples)
{
  uint32_t produced_samples;

  UNUSED(Handle);

  if ((Pcm == NULL) || (PcmSamples == NULL))
  {
    return BSP_ERROR_WRONG_PARAM;
  }

  if (PcmFormat != CMM4030_PCM_OUT_INT16)
  {
    return BSP_ERROR_FEATURE_NOT_SUPPORTED;
  }

  produced_samples = PdmBytes / sizeof(int16_t);
  if (produced_samples > PcmCapacitySamples)
  {
    return BSP_ERROR_WRONG_PARAM;
  }

  return BSP_CMM4030_DmaBlockToPcm(Pdm, PdmBytes, (int16_t *)Pcm, PcmSamples);
}

/**
  * @brief  Delay helper used by the component driver.
  * @param  Handle Unused backend handle.
  * @param  DelayMs Delay duration in milliseconds.
  */
static void MIC_DelayMs(void *Handle, uint32_t DelayMs)
{
  UNUSED(Handle);
  HAL_Delay(DelayMs);
}

/* Exported functions --------------------------------------------------------*/
/**
  * @brief  Initialize the microphone component wrapper.
  * @param  Instance Microphone instance index.
  * @param  Config Pointer to the microphone configuration.
  * @param  PdmBuffer Pointer to the PDM DMA buffer.
  * @param  PcmBuffer Pointer to the PCM output buffer.
  * @retval BSP status.
  */
int32_t BSP_MIC_Init(uint32_t Instance, const cmm4030_config_t *Config, uint8_t *PdmBuffer, void *PcmBuffer)
{
  cmm4030_adf_ops_t ops;
  uint32_t required_pcm_samples;

  if ((Instance >= MIC_INSTANCES_NBR) || (Config == NULL) || (PdmBuffer == NULL) || (PcmBuffer == NULL))
  {
    return BSP_ERROR_WRONG_PARAM;
  }

  if (BSP_CMM4030_MspInit() != BSP_ERROR_NONE)
  {
    return BSP_ERROR_MSP_FAILURE;
  }

  required_pcm_samples = MIC_GetRequiredPcmSamples(Config->mic_dma_buffer_bytes);
  if ((required_pcm_samples == 0U) || (Config->pcm_buffer_samples < required_pcm_samples))
  {
    return BSP_ERROR_WRONG_PARAM;
  }

  MicConfig = *Config;

  ops.set_clock_hz = MIC_SetClockHz;
  ops.start_dma = MIC_StartDma;
  ops.stop_dma = MIC_StopDma;
  ops.enable = MIC_Enable;
  ops.disable = MIC_Disable;
  ops.set_slot = NULL;
  ops.pdm_to_pcm = MIC_DmaBlockToPcm;
  ops.delay_ms = MIC_DelayMs;

  if (Config->pcm_format != CMM4030_PCM_OUT_INT16)
  {
    return BSP_ERROR_FEATURE_NOT_SUPPORTED;
  }

  if (cmm4030_init(&MicObj[Instance], &ops, NULL, Config, PdmBuffer, PcmBuffer) != CMM4030_OK)
  {
    return BSP_ERROR_COMPONENT_FAILURE;
  }

  MicIsInitialized[Instance] = 1U;
  return BSP_ERROR_NONE;
}

/**
  * @brief  De-initialize the microphone component wrapper.
  * @param  Instance Microphone instance index.
  * @retval BSP status.
  */
int32_t BSP_MIC_DeInit(uint32_t Instance)
{
  if (Instance >= MIC_INSTANCES_NBR)
  {
    return BSP_ERROR_WRONG_PARAM;
  }

  if ((MicIsInitialized[Instance] != 0U) && (MicObj[Instance].state == CMM4030_STATE_RUNNING))
  {
    if (cmm4030_stop(&MicObj[Instance]) != CMM4030_OK)
    {
      return BSP_ERROR_COMPONENT_FAILURE;
    }
  }

  MicIsInitialized[Instance] = 0U;
  MicObj[Instance].state = CMM4030_STATE_RESET;
  memset(&MicConfig, 0, sizeof(MicConfig));

  if (BSP_CMM4030_MspDeInit() != BSP_ERROR_NONE)
  {
    return BSP_ERROR_MSP_FAILURE;
  }

  return BSP_ERROR_NONE;
}

/**
  * @brief  Start microphone capture.
  * @param  Instance Microphone instance index.
  * @retval BSP status.
  */
int32_t BSP_MIC_Start(uint32_t Instance)
{
  if ((Instance >= MIC_INSTANCES_NBR) || (MicIsInitialized[Instance] == 0U))
  {
    return BSP_ERROR_WRONG_PARAM;
  }

  return MIC_StatusToBsp(cmm4030_start(&MicObj[Instance]));
}

/**
  * @brief  Stop microphone capture.
  * @param  Instance Microphone instance index.
  * @retval BSP status.
  */
int32_t BSP_MIC_Stop(uint32_t Instance)
{
  if ((Instance >= MIC_INSTANCES_NBR) || (MicIsInitialized[Instance] == 0U))
  {
    return BSP_ERROR_WRONG_PARAM;
  }

  return MIC_StatusToBsp(cmm4030_stop(&MicObj[Instance]));
}

/**
  * @brief  Process the first half of the PDM DMA buffer.
  * @param  Instance Microphone instance index.
  * @param  PcmSamples Pointer to the produced PCM sample count.
  * @retval BSP status.
  */
int32_t BSP_MIC_ProcessHalf(uint32_t Instance, uint32_t *PcmSamples)
{
  if ((Instance >= MIC_INSTANCES_NBR) || (MicIsInitialized[Instance] == 0U) || (PcmSamples == NULL))
  {
    return BSP_ERROR_WRONG_PARAM;
  }

  return MIC_StatusToBsp(cmm4030_process_half(&MicObj[Instance], PcmSamples));
}

/**
  * @brief  Process the second half of the PDM DMA buffer.
  * @param  Instance Microphone instance index.
  * @param  PcmSamples Pointer to the produced PCM sample count.
  * @retval BSP status.
  */
int32_t BSP_MIC_ProcessFull(uint32_t Instance, uint32_t *PcmSamples)
{
  if ((Instance >= MIC_INSTANCES_NBR) || (MicIsInitialized[Instance] == 0U) || (PcmSamples == NULL))
  {
    return BSP_ERROR_WRONG_PARAM;
  }

  return MIC_StatusToBsp(cmm4030_process_full(&MicObj[Instance], PcmSamples));
}

/**
  * @brief  Notify the component driver that the first DMA half completed.
  * @param  Instance Microphone instance index.
  */
void BSP_MIC_DmaHalfCpltCallback(uint32_t Instance)
{
  if ((Instance < MIC_INSTANCES_NBR) && (MicIsInitialized[Instance] != 0U))
  {
    cmm4030_on_dma_half_complete(&MicObj[Instance]);
  }
}

/**
  * @brief  Notify the component driver that the full DMA buffer completed.
  * @param  Instance Microphone instance index.
  */
void BSP_MIC_DmaCpltCallback(uint32_t Instance)
{
  if ((Instance < MIC_INSTANCES_NBR) && (MicIsInitialized[Instance] != 0U))
  {
    cmm4030_on_dma_full_complete(&MicObj[Instance]);
  }
}

/**
  * @brief  Notify the component driver that a DMA error occurred.
  * @param  Instance Microphone instance index.
  */
void BSP_MIC_DmaErrorCallback(uint32_t Instance)
{
  if ((Instance < MIC_INSTANCES_NBR) && (MicIsInitialized[Instance] != 0U))
  {
    cmm4030_on_dma_error(&MicObj[Instance]);
  }
}

/**
  * @brief  Initialize the microphone GPIO alternate functions.
  * @retval BSP status.
  */
int32_t BSP_CMM4030_MspInit(void)
{
  if (MicMspIsInitialized != 0U)
  {
    return BSP_ERROR_NONE;
  }

  MicMspIsInitialized = 1U;
  return BSP_ERROR_NONE;
}

/**
  * @brief  DeInitialize the microphone GPIO alternate functions.
  * @retval BSP status.
  */
int32_t BSP_CMM4030_MspDeInit(void)
{
  if (MicMspIsInitialized == 0U)
  {
    return BSP_ERROR_NONE;
  }

  if (MicBackendIsInitialized != 0U)
  {
    (void)HAL_MDF_DeInit(&MicMdfHandle);
    MicBackendIsInitialized = 0U;
  }

  MicKernelClockHz = 0U;

  MicMspIsInitialized = 0U;
  return BSP_ERROR_NONE;
}

/**
  * @brief  Configure the microphone clock and MDF frontend.
  * @param  ClockHz Requested PDM clock frequency in hertz.
  * @retval BSP status.
  */
int32_t BSP_CMM4030_SetClockHz(uint32_t ClockHz)
{
  uint32_t actual_clock_hz;

  if ((MicMspIsInitialized == 0U) || !cmm4030_is_valid_clock(ClockHz))
  {
    return BSP_ERROR_WRONG_PARAM;
  }

  if (MIC_EnableAdfKernelClock() != BSP_ERROR_NONE)
  {
    return BSP_ERROR_CLOCK_FAILURE;
  }

  if (ClockHz != CMM4030_ADF1_OUTPUT_CLOCK_HZ)
  {
    return BSP_ERROR_CLOCK_FAILURE;
  }

  actual_clock_hz = CMM4030_ADF1_OUTPUT_CLOCK_HZ;

  if (MIC_ConfigFilter(actual_clock_hz) != BSP_ERROR_NONE)
  {
    return BSP_ERROR_CLOCK_FAILURE;
  }

  MicMdfHandle.Instance = ADF1_Filter0;
  MicMdfHandle.Init.CommonParam.ProcClockDivider = CMM4030_ADF1_PROC_CLOCK_DIVIDER;
  MicMdfHandle.Init.CommonParam.OutputClock.Activation = ENABLE;
  MicMdfHandle.Init.CommonParam.OutputClock.Pins = MDF_OUTPUT_CLOCK_1;
  MicMdfHandle.Init.CommonParam.OutputClock.Divider = CMM4030_ADF1_OUTPUT_CLOCK_DIVIDER;
  MicMdfHandle.Init.CommonParam.OutputClock.Trigger.Activation = DISABLE;
  MicMdfHandle.Init.CommonParam.OutputClock.Trigger.Source = MDF_CLOCK_TRIG_EXTI15;
  MicMdfHandle.Init.CommonParam.OutputClock.Trigger.Edge = MDF_CLOCK_TRIG_RISING_EDGE;
  MicMdfHandle.Init.SerialInterface.Activation = ENABLE;
  MicMdfHandle.Init.SerialInterface.Mode = MDF_SITF_NORMAL_SPI_MODE;
  MicMdfHandle.Init.SerialInterface.ClockSource = MDF_SITF_CCK1_SOURCE;
  MicMdfHandle.Init.SerialInterface.Threshold = 31U;
  MicMdfHandle.Init.FilterBistream = CMM4030_ADF1_BITSTREAM_EDGE;

  if (MicBackendIsInitialized != 0U)
  {
    (void)HAL_MDF_DeInit(&MicMdfHandle);
    MicBackendIsInitialized = 0U;
  }

  __HAL_RCC_ADF1_CLK_ENABLE();

  MicMspInitStatus = BSP_ERROR_NONE;
  if (HAL_MDF_Init(&MicMdfHandle) != HAL_OK)
  {
    return BSP_ERROR_CLOCK_FAILURE;
  }

  if (MicMspInitStatus != BSP_ERROR_NONE)
  {
    (void)HAL_MDF_DeInit(&MicMdfHandle);
    return MicMspInitStatus;
  }

  MicBackendIsInitialized = 1U;

  return BSP_ERROR_NONE;
}

/**
  * @brief  Start the microphone DMA transfer.
  * @param  PdmBuffer Pointer to the destination PDM buffer.
  * @param  PdmBytes Size of the transfer in bytes.
  * @retval BSP status.
  */
int32_t BSP_CMM4030_StartDma(void *PdmBuffer, uint32_t PdmBytes)
{
  MDF_DmaConfigTypeDef dma_config;

  if ((MicBackendIsInitialized == 0U) || (PdmBuffer == NULL) || ((PdmBytes == 0U) || ((PdmBytes & 1U) != 0U)))
  {
    return BSP_ERROR_WRONG_PARAM;
  }

  dma_config.Address = (uint32_t)PdmBuffer;
  dma_config.DataLength = PdmBytes;
  dma_config.MsbOnly = ENABLE;

  if (HAL_MDF_AcqStart_DMA(&MicMdfHandle, &MicMdfFilterConfig, &dma_config) != HAL_OK)
  {
    return BSP_ERROR_PERIPH_FAILURE;
  }

  return BSP_ERROR_NONE;
}

/**
  * @brief  Stop the microphone DMA transfer.
  * @retval BSP status.
  */
int32_t BSP_CMM4030_StopDma(void)
{
  if (MicBackendIsInitialized == 0U)
  {
    return BSP_ERROR_NONE;
  }

  if (HAL_MDF_AcqStop_DMA(&MicMdfHandle) != HAL_OK)
  {
    return BSP_ERROR_PERIPH_FAILURE;
  }

  return BSP_ERROR_NONE;
}

/**
  * @brief  Enable the microphone frontend.
  * @retval BSP status.
  */
int32_t BSP_CMM4030_Enable(void)
{
  return (MicBackendIsInitialized != 0U) ? BSP_ERROR_NONE : BSP_ERROR_NO_INIT;
}

/**
  * @brief  Disable the microphone frontend.
  * @retval BSP status.
  */
int32_t BSP_CMM4030_Disable(void)
{
  if (MicBackendIsInitialized == 0U)
  {
    return BSP_ERROR_NONE;
  }

  if (HAL_MDF_DeInit(&MicMdfHandle) != HAL_OK)
  {
    return BSP_ERROR_PERIPH_FAILURE;
  }

  MicBackendIsInitialized = 0U;
  return BSP_ERROR_NONE;
}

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
                                  int16_t *PcmBuffer, uint32_t *PcmSamples)
{
  uint32_t produced_samples;
  const int16_t *source_samples = (const int16_t *)PdmBuffer;
  uint32_t sample_index;

  if ((PdmBuffer == NULL) ||
      (PcmBuffer == NULL) ||
      (PcmSamples == NULL) ||
      ((PdmBytes == 0U) || ((PdmBytes & 1U) != 0U)))
  {
    return BSP_ERROR_WRONG_PARAM;
  }

  produced_samples = PdmBytes / sizeof(int16_t);

  for (sample_index = 0U; sample_index < produced_samples; sample_index++)
  {
    PcmBuffer[sample_index] = source_samples[sample_index];
  }

  *PcmSamples = produced_samples;
  return BSP_ERROR_NONE;
}

/**
  * @brief  MDF MSP init callback used by HAL_MDF_Init.
  * @param  hmdf MDF handle.
  * @retval None.
  */
void HAL_MDF_MspInit(MDF_HandleTypeDef *hmdf)
{
  GPIO_InitTypeDef gpio_init_structure = {0};
  DMA_NodeConfTypeDef dma_node_config = {0};
  RCC_PeriphCLKInitTypeDef PeriphClkInit = {0};

  if ((hmdf == NULL) || (hmdf->Instance != ADF1_Filter0) || (MicMspIsInitialized == 0U))
  {
    return;
  }

  PeriphClkInit.PeriphClockSelection = RCC_PERIPHCLK_ADF1;
  PeriphClkInit.Adf1ClockSelection = RCC_ADF1CLKSOURCE_MSIK;
  if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInit) != HAL_OK)
  {
    MicMspInitStatus = BSP_ERROR_CLOCK_FAILURE;
    return;
  }

  __HAL_RCC_ADF1_CLK_ENABLE();
  __HAL_RCC_GPDMA1_CLK_ENABLE();
  CMM4030_ADF1_CK_GPIO_CLK_ENABLE();
  CMM4030_ADF1_SDI_GPIO_CLK_ENABLE();

  gpio_init_structure.Pin = CMM4030_ADF1_CK_PIN | CMM4030_ADF1_SDI_PIN;
  gpio_init_structure.Mode = GPIO_MODE_AF_PP;
  gpio_init_structure.Pull = GPIO_NOPULL;
  gpio_init_structure.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
  gpio_init_structure.Alternate = CMM4030_ADF1_CK_AF;
  HAL_GPIO_Init(CMM4030_ADF1_CK_GPIO_PORT, &gpio_init_structure);

  memset(&MicDmaNode, 0, sizeof(MicDmaNode));
  memset(&MicDmaQueue, 0, sizeof(MicDmaQueue));
  memset(&MicDmaHandle, 0, sizeof(MicDmaHandle));

  dma_node_config.NodeType = DMA_GPDMA_LINEAR_NODE;
  dma_node_config.Init.Request = GPDMA1_REQUEST_ADF1_FLT0;
  dma_node_config.Init.BlkHWRequest = DMA_BREQ_SINGLE_BURST;
  dma_node_config.Init.Direction = DMA_PERIPH_TO_MEMORY;
  dma_node_config.Init.SrcInc = DMA_SINC_FIXED;
  dma_node_config.Init.DestInc = DMA_DINC_INCREMENTED;
  dma_node_config.Init.SrcDataWidth = DMA_SRC_DATAWIDTH_HALFWORD;
  dma_node_config.Init.DestDataWidth = DMA_DEST_DATAWIDTH_HALFWORD;
  dma_node_config.Init.SrcBurstLength = 1U;
  dma_node_config.Init.DestBurstLength = 1U;
  dma_node_config.Init.TransferAllocatedPort = DMA_SRC_ALLOCATED_PORT0 | DMA_DEST_ALLOCATED_PORT1;
  dma_node_config.Init.TransferEventMode = DMA_TCEM_BLOCK_TRANSFER;
  dma_node_config.Init.Mode = DMA_NORMAL;
  dma_node_config.TriggerConfig.TriggerPolarity = DMA_TRIG_POLARITY_MASKED;
  dma_node_config.DataHandlingConfig.DataExchange = DMA_EXCHANGE_NONE;
  dma_node_config.DataHandlingConfig.DataAlignment = DMA_DATA_RIGHTALIGN_ZEROPADDED;

  if (HAL_DMAEx_List_BuildNode(&dma_node_config, &MicDmaNode) != HAL_OK)
  {
    MicMspInitStatus = BSP_ERROR_PERIPH_FAILURE;
    return;
  }

  if (HAL_DMAEx_List_InsertNode(&MicDmaQueue, NULL, &MicDmaNode) != HAL_OK)
  {
    MicMspInitStatus = BSP_ERROR_PERIPH_FAILURE;
    return;
  }

  if (HAL_DMAEx_List_SetCircularMode(&MicDmaQueue) != HAL_OK)
  {
    MicMspInitStatus = BSP_ERROR_PERIPH_FAILURE;
    return;
  }

  MicDmaHandle.Instance = GPDMA1_Channel0;
  MicDmaHandle.InitLinkedList.Priority = DMA_LOW_PRIORITY_HIGH_WEIGHT;
  MicDmaHandle.InitLinkedList.LinkStepMode = DMA_LSM_FULL_EXECUTION;
  MicDmaHandle.InitLinkedList.LinkAllocatedPort = DMA_LINK_ALLOCATED_PORT1;
  MicDmaHandle.InitLinkedList.TransferEventMode = DMA_TCEM_BLOCK_TRANSFER;
  MicDmaHandle.InitLinkedList.LinkedListMode = DMA_LINKEDLIST_CIRCULAR;

  if (HAL_DMAEx_List_Init(&MicDmaHandle) != HAL_OK)
  {
    MicMspInitStatus = BSP_ERROR_PERIPH_FAILURE;
    return;
  }

  if (HAL_DMAEx_List_LinkQ(&MicDmaHandle, &MicDmaQueue) != HAL_OK)
  {
    MicMspInitStatus = BSP_ERROR_PERIPH_FAILURE;
    return;
  }

  __HAL_LINKDMA(hmdf, hdma, MicDmaHandle);

  if (HAL_DMA_ConfigChannelAttributes(&MicDmaHandle, DMA_CHANNEL_NPRIV) != HAL_OK)
  {
    MicMspInitStatus = BSP_ERROR_PERIPH_FAILURE;
    return;
  }

  HAL_NVIC_SetPriority(ADF1_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(ADF1_IRQn);
  HAL_NVIC_SetPriority(GPDMA1_Channel0_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(GPDMA1_Channel0_IRQn);
}

/**
  * @brief  MDF MSP de-init callback used by HAL_MDF_DeInit.
  * @param  hmdf MDF handle.
  * @retval None.
  */
void HAL_MDF_MspDeInit(MDF_HandleTypeDef *hmdf)
{
  if ((hmdf == NULL) || (hmdf->Instance != ADF1_Filter0))
  {
    return;
  }

  HAL_NVIC_DisableIRQ(ADF1_IRQn);
  HAL_NVIC_DisableIRQ(GPDMA1_Channel0_IRQn);
  HAL_GPIO_DeInit(CMM4030_ADF1_CK_GPIO_PORT, CMM4030_ADF1_CK_PIN | CMM4030_ADF1_SDI_PIN);
  HAL_DMA_DeInit(hmdf->hdma);
  __HAL_RCC_ADF1_CLK_DISABLE();
}

/**
  * @brief  MDF DMA half complete callback.
  * @param  hmdf MDF handle.
  * @retval None.
  */
void HAL_MDF_AcqHalfCpltCallback(MDF_HandleTypeDef *hmdf)
{
  if ((hmdf != NULL) && (hmdf->Instance == ADF1_Filter0))
  {
    BSP_MIC_DmaHalfCpltCallback(0U);
  }
}

/**
  * @brief  MDF DMA full complete callback.
  * @param  hmdf MDF handle.
  * @retval None.
  */
void HAL_MDF_AcqCpltCallback(MDF_HandleTypeDef *hmdf)
{
  if ((hmdf != NULL) && (hmdf->Instance == ADF1_Filter0))
  {
    BSP_MIC_DmaCpltCallback(0U);
  }
}

/**
  * @brief  MDF SAD event callback.
  * @param  hmdf MDF handle.
  * @retval None.
  */
void HAL_MDF_SadCallback(MDF_HandleTypeDef *hmdf)
{
  if ((hmdf != NULL) && (hmdf->Instance == ADF1_Filter0))
  {
    MicSadEventCount++;
  }
}

/**
  * @brief  MDF error callback.
  * @param  hmdf MDF handle.
  * @retval None.
  */
void HAL_MDF_ErrorCallback(MDF_HandleTypeDef *hmdf)
{
  if ((hmdf != NULL) && (hmdf->Instance == ADF1_Filter0))
  {
    uint32_t error_code = HAL_MDF_GetError(hmdf);

    /* Only latch stream overrun on true data-path failures. Saturation events
       are signal-quality warnings and should not stop capture processing. */
    if ((error_code &
         (MDF_ERROR_DMA | MDF_ERROR_ACQUISITION_OVERFLOW |
          MDF_ERROR_RSF_OVERRUN | MDF_ERROR_CLOCK_ABSENCE)) != 0U)
    {
      BSP_MIC_DmaErrorCallback(0U);
    }
  }
}

/**
  * @brief  Handle the MDF global interrupt.
  * @retval None.
  */
void BSP_CMM4030_IRQHandler(void)
{
  if (MicBackendIsInitialized != 0U)
  {
    HAL_MDF_IRQHandler(&MicMdfHandle);
  }
}

/**
  * @brief  Handle the GPDMA interrupt used by MDF.
  * @retval None.
  */
void BSP_CMM4030_DMA_IRQHandler(void)
{
  if (MicBackendIsInitialized != 0U)
  {
    HAL_DMA_IRQHandler(&MicDmaHandle);
  }
}

/**
  * @brief  Get the current SAD event counter value.
  * @retval Monotonic SAD event count.
  */
uint32_t BSP_CMM4030_GetSadEvents(void)
{
  return MicSadEventCount;
}

/**
  * @brief  Reset the SAD event counter.
  * @retval None.
  */
void BSP_CMM4030_ResetSadEvents(void)
{
  MicSadEventCount = 0U;
}
