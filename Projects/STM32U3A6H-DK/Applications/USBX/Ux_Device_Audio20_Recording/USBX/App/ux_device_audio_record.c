/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    ux_device_audio_record.c
  * @author  MCD Application Team
  * @brief   USBX Device Audio applicative source file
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

/* Includes ------------------------------------------------------------------*/
#include "ux_device_audio_record.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN PV */

/* Double BUFFER for Input Audio stream */
__ALIGN_BEGIN AUDIO_IN_BufferCtl_t BufferCtl __ALIGN_END;
static cmm4030_config_t MicConfig;
static uint16_t MicPcmScratch[MIC_PCM_HALF_SAMPLES];
static bool MicIsInitialized;

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  USBD_AUDIO_RecordingStreamChange
  *         This function is invoked to inform application that the
  *         alternate setting are changed.
  * @param  audio_record_stream: Pointer to audio recording class stream instance.
  * @param  alternate_setting: interface alternate setting.
  * @retval none
  */
VOID USBD_AUDIO_RecordingStreamChange(UX_DEVICE_CLASS_AUDIO_STREAM *audio_record_stream,
                                      ULONG alternate_setting)
{
  /* USER CODE BEGIN USBD_AUDIO_RecordingStreamChange */
  if (alternate_setting == 0U)
  {
    BufferCtl.buffer_offset = BUFFER_OFFSET_NONE;
    BufferCtl.state = AUDIOMIC_STOP;
    BufferCtl.ready = false;
    BufferCtl.write_ptr = 0U;
    return;
  }

  BufferCtl.state = AUDIOMIC_START;
  BufferCtl.ready = false;
  BufferCtl.write_ptr = 0U;

  ux_device_class_audio_frame_write(audio_record_stream, (UCHAR *)BufferCtl.alt_buffer, PACKET_LENGTH);

  /* Start sending valid frames in the audio class */
  ux_device_class_audio_transmission_start(audio_record_stream);
  /* USER CODE END USBD_AUDIO_RecordingStreamChange */

  return;
}

/**
  * @brief  USBD_AUDIO_RecordingStreamFrameDone
  *         This function is invoked whenever a USB packet (audio frame) is received
  *         from the host.
  * @param  audio_record_stream: Pointer to audio recording class stream instance.
  * @param  length: transfer length.
  * @retval none
  */
VOID USBD_AUDIO_RecordingStreamFrameDone(UX_DEVICE_CLASS_AUDIO_STREAM *audio_record_stream,
                                        ULONG length)
{
  /* USER CODE BEGIN USBD_AUDIO_RecordingStreamFrameDone */
  if (BufferCtl.muted || (BufferCtl.state != AUDIOMIC_START) || !BufferCtl.ready)
  {
    /* Send silence while muted or while capture has not produced a frame. */
    ux_device_class_audio_frame_write(audio_record_stream,
                                      (UCHAR *)BufferCtl.alt_buffer,
                                      PACKET_LENGTH);
    return;
  }
  /* Submit one full-speed USB frame from the PCM ring. */
  if (BufferCtl.buffer_offset == BUFFER_OFFSET_HALF || BufferCtl.buffer_offset == BUFFER_OFFSET_FULL)
  {
    ux_device_class_audio_frame_write(audio_record_stream,
                                     (UCHAR *)(BufferCtl.pcm_buffer + BufferCtl.write_ptr),
                                     PACKET_LENGTH);
    BufferCtl.write_ptr += PACKET_LENGTH / sizeof(BufferCtl.pcm_buffer[0]);
    if (BufferCtl.write_ptr >= AUDIO_BLOCK_SIZE)
    {
      BufferCtl.write_ptr = 0U;
    }
  }
  /* USER CODE END USBD_AUDIO_RecordingStreamFrameDone */

  return;
}

/**
  * @brief  USBD_AUDIO_RecordingStreamGetMaxFrameBufferNumber
  *         This function is invoked to set audio recording stream max frame buffer number.
  * @param  none
  * @retval max frame buffer number
  */
ULONG USBD_AUDIO_RecordingStreamGetMaxFrameBufferNumber(VOID)
{
  ULONG max_frame_buffer_number = 0U;

  /* USER CODE BEGIN USBD_AUDIO_RecordingStreamGetMaxFrameBufferNumber */
  max_frame_buffer_number = 3U;
  /* USER CODE END USBD_AUDIO_RecordingStreamGetMaxFrameBufferNumber */

  return max_frame_buffer_number;
}

/**
  * @brief  USBD_AUDIO_RecordingStreamGetMaxFrameBufferSize
  *         This function is invoked to set audio recording stream max frame buffer size.
  * @param  none
  * @retval max frame buffer size
  */
ULONG USBD_AUDIO_RecordingStreamGetMaxFrameBufferSize(VOID)
{
  ULONG max_frame_buffer_size = 0U;

  /* USER CODE BEGIN USBD_AUDIO_RecordingStreamGetMaxFrameBufferSize */
  max_frame_buffer_size = USBD_AUDIO_RECORD_EPIN_FS_MPS;
  /* USER CODE END USBD_AUDIO_RecordingStreamGetMaxFrameBufferSize */

  return max_frame_buffer_size;
}

/* USER CODE BEGIN 1 */

/**
  * @brief  Function implementing the audio recording thread.
  * @param  arg: Not used
  * @retval None
  */
VOID usbx_audio_record_app_thread(ULONG arg)
{
  uint32_t pcm_samples;
  uint32_t sample_index;
  int32_t mic_status;

  while (1U)
  {
    if (BufferCtl.state == AUDIOMIC_START)
    {
      if (!MicIsInitialized)
      {
        MicConfig.pdm_clock_hz = CMM4030_ADF1_OUTPUT_CLOCK_HZ;
        MicConfig.pcm_sample_rate_hz = 48000U;
        MicConfig.slot = CMM4030_SLOT_LEFT;
        MicConfig.pcm_format = CMM4030_PCM_OUT_INT16;
        MicConfig.channels = 1U;
        MicConfig.mic_dma_buffer_bytes = MIC_DMA_BUFFER_BYTES;
        MicConfig.pcm_buffer_samples = MIC_PCM_HALF_SAMPLES;

        if (BSP_MIC_Init(0U, &MicConfig, (uint8_t *)BufferCtl.internal_buffer,
                         MicPcmScratch) != BSP_ERROR_NONE)
        {
          BufferCtl.state = AUDIOMIC_ERROR;
          continue;
        }
        MicIsInitialized = true;
      }

      /* Start Recording: PDM DMA target buffer was already bound at BSP_MIC_Init() */
      if (BSP_MIC_Start(0U) != BSP_ERROR_NONE)
      {
        BufferCtl.state = AUDIOMIC_ERROR;
        continue;
      }

      while (BufferCtl.state == AUDIOMIC_START)
      {
        /* Poll for half-block ready: BSP_MIC_ProcessHalf reports samples>0
           only once per DMA half event, so its return value doubles as the
           notification without needing a BSP-side callback. */
          do
          {
            pcm_samples = 0U;
            mic_status = BSP_MIC_ProcessHalf(0U, &pcm_samples);
            if (mic_status != BSP_ERROR_NONE)
            {
              BufferCtl.state = AUDIOMIC_ERROR;
              break;
            }
            if ((pcm_samples == 0U) && (BufferCtl.state == AUDIOMIC_START))
          {
            tx_thread_sleep(1U);
          }
          } while ((pcm_samples == 0U) && (BufferCtl.state == AUDIOMIC_START));

          if (BufferCtl.state == AUDIOMIC_START)
        {
            if (pcm_samples <= MIC_PCM_HALF_SAMPLES)
          {
            for (sample_index = 0U; sample_index < pcm_samples; sample_index++)
            {
              BufferCtl.pcm_buffer[2U * sample_index] = MicPcmScratch[sample_index];
              BufferCtl.pcm_buffer[(2U * sample_index) + 1U] = MicPcmScratch[sample_index];
            }
          BufferCtl.buffer_offset = BUFFER_OFFSET_HALF;
              BufferCtl.ready = true;
          }
            else
            {
              BufferCtl.state = AUDIOMIC_ERROR;
            }
        }

        /* Poll for full-block ready, same principle as above. */
        if (BufferCtl.state != AUDIOMIC_START)
        {
          break;
        }
        do
        {
            pcm_samples = 0U;
          mic_status = BSP_MIC_ProcessFull(0U, &pcm_samples);
          if (mic_status != BSP_ERROR_NONE)
          {
            BufferCtl.state = AUDIOMIC_ERROR;
            break;
          }
          if ((pcm_samples == 0U) && (BufferCtl.state == AUDIOMIC_START))
            {
            tx_thread_sleep(1U);
            }
        } while ((pcm_samples == 0U) && (BufferCtl.state == AUDIOMIC_START));

        if (BufferCtl.state == AUDIOMIC_START)
          {
          if (pcm_samples <= MIC_PCM_HALF_SAMPLES)
          {
            for (sample_index = 0U; sample_index < pcm_samples; sample_index++)
            {
              BufferCtl.pcm_buffer[(AUDIO_BLOCK_SIZE / 2U) + (2U * sample_index)] =
                MicPcmScratch[sample_index];
              BufferCtl.pcm_buffer[(AUDIO_BLOCK_SIZE / 2U) + (2U * sample_index) + 1U] =
                MicPcmScratch[sample_index];
            }
            BufferCtl.buffer_offset = BUFFER_OFFSET_FULL;
            BufferCtl.ready = true;
          }
          else
          {
            BufferCtl.state = AUDIOMIC_ERROR;
          }
        }
      }
      if (BSP_MIC_Stop(0U) != BSP_ERROR_NONE)
      {
        BufferCtl.state = AUDIOMIC_ERROR;
      }
    }
    else
    {
      tx_thread_sleep(1U);
    }
  }
}
/* USER CODE END 1 */
