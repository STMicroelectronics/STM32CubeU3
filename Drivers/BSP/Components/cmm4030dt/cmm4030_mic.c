/**
    ******************************************************************************
    * @file    cmm4030_mic.c
    * @author  BSP Team
    * @brief   CMM4030 PDM microphone host-side driver implementation
    ******************************************************************************
    * @attention
    *
    * Copyright (c) 2026.
    * All rights reserved.
    *
    * This software is licensed under terms that can be found in the LICENSE file
    * in the root directory of this software component.
    * If no LICENSE file comes with this software, it is provided AS-IS.
    *
    ******************************************************************************
    */

/* Includes ------------------------------------------------------------------*/
#include "cmm4030_mic.h"

/**
    * @brief  Validate a cmm4030_config_t instance
    * @param  cfg  pointer to the configuration to validate
    * @retval true  configuration is valid
    * @retval false configuration is invalid
    */
static bool cmm4030_validate_config(const cmm4030_config_t *cfg)
{
    if (cfg == NULL)
        return false;

    /* This driver object represents one physical microphone instance */
    if (cfg->channels != 1U)
        return false;

    if (cfg->mic_dma_buffer_bytes == 0U)
        return false;

    /* Half-buffer processing requires an even-sized PDM DMA buffer */
    if ((cfg->mic_dma_buffer_bytes & 1U) != 0U)
        return false;

    if (cfg->pcm_buffer_samples == 0U)
        return false;

    if ((cfg->slot != CMM4030_SLOT_LEFT) &&
        (cfg->slot != CMM4030_SLOT_RIGHT))
    {
        return false;
    }

    if ((cfg->pcm_format != CMM4030_PCM_OUT_INT16) &&
        (cfg->pcm_format != CMM4030_PCM_OUT_INT32))
    {
        return false;
    }

    if (!cmm4030_is_valid_clock(cfg->pdm_clock_hz))
        return false;

    return true;
}

/**
    * @brief  Detect microphone operating mode from a PDM clock frequency
    * @param  pdm_clock_hz  PDM clock frequency in Hz
    * @retval cmm4030_mic_mode_t detected operating mode
    */
cmm4030_mic_mode_t cmm4030_detect_mode_from_clock(uint32_t pdm_clock_hz)
{
    /* Datasheet:
     * Sleep mode      : FCLOCK <= 10 kHz
     * Low-power mode  : 150 kHz <= FCLOCK <= 900 kHz
     * Normal mode     : 1.3 MHz <= FCLOCK <= 4.8 MHz
     */
    if (pdm_clock_hz <= 10000UL)
        return CMM4030_MIC_MODE_SLEEP;

    if ((pdm_clock_hz >= 150000UL) && (pdm_clock_hz <= 900000UL))
        return CMM4030_MIC_MODE_LOW_POWER;

    if ((pdm_clock_hz >= 1300000UL) && (pdm_clock_hz <= 4800000UL))
        return CMM4030_MIC_MODE_NORMAL;

    return CMM4030_MIC_MODE_INVALID;
}

/**
    * @brief  Check whether a PDM clock frequency is valid for this device
    * @param  pdm_clock_hz  PDM clock frequency in Hz
    * @retval true  clock frequency is valid
    * @retval false clock frequency is not valid
    */
bool cmm4030_is_valid_clock(uint32_t pdm_clock_hz)
{
    return (cmm4030_detect_mode_from_clock(pdm_clock_hz) != CMM4030_MIC_MODE_INVALID);
}

/**
    * @brief  Initialize the CMM4030 host driver object
    * @param  dev       pointer to driver object to initialize
    * @param  ops       pointer to backend ADF operations
    * @param  handle    opaque handle passed to backend ops
    * @param  cfg       pointer to device configuration
    * @param  pdm_buf   pointer to PDM DMA buffer (caller-owned)
    * @param  pcm_buf   pointer to PCM output buffer (caller-owned)
    * @retval int32_t   status code (CMM4030_OK on success)
    */
int32_t cmm4030_init(cmm4030_t *dev,
                     const cmm4030_adf_ops_t *ops,
                     void *handle,
                     const cmm4030_config_t *cfg,
                     uint8_t *pdm_buf,
                     void *pcm_buf)
{
    if ((dev == NULL) || (ops == NULL) || (cfg == NULL) || (pdm_buf == NULL) || (pcm_buf == NULL))
        return CMM4030_E_NULL;

    if ((ops->set_clock_hz == NULL) ||
        (ops->start_dma == NULL) ||
        (ops->stop_dma == NULL) ||
        (ops->enable == NULL) ||
        (ops->disable == NULL) ||
        (ops->pdm_to_pcm == NULL) ||
        (ops->delay_ms == NULL))
    {
        return CMM4030_E_NULL;
    }

    if (!cmm4030_validate_config(cfg))
        return CMM4030_E_PARAM;

    dev->ops = *ops;
    dev->handle = handle;
    dev->cfg = *cfg;
    dev->state = CMM4030_STATE_READY;
    dev->mic_mode = cmm4030_detect_mode_from_clock(cfg->pdm_clock_hz);
    dev->pdm_buf = pdm_buf;
    dev->pcm_buf = pcm_buf;
    dev->half_complete = false;
    dev->full_complete = false;
    dev->overrun = false;

    return CMM4030_OK;
}

/**
    * @brief  Start PDM capture and DMA
    * @param  dev  pointer to initialized driver object
    * @retval int32_t status code (CMM4030_OK on success)
    */
int32_t cmm4030_start(cmm4030_t *dev)
{
    if (dev == NULL)
        return CMM4030_E_NULL;

    if ((dev->state != CMM4030_STATE_READY) && (dev->state != CMM4030_STATE_STOPPED))
        return CMM4030_E_STATE;

    dev->mic_mode = cmm4030_detect_mode_from_clock(dev->cfg.pdm_clock_hz);
    if (dev->mic_mode == CMM4030_MIC_MODE_INVALID)
        return CMM4030_E_PARAM;

    if (dev->ops.set_clock_hz(dev->handle, dev->cfg.pdm_clock_hz) != 0)
        return CMM4030_E_IO;

    /* Optional hook:
     * If the L/R pin is hard-wired on the board, set_slot may be NULL.
     * If the backend can manage or record the slot selection, it may use this.
     */
    if (dev->ops.set_slot != NULL)
    {
        if (dev->ops.set_slot(dev->handle, dev->cfg.slot) != 0)
            return CMM4030_E_IO;
    }

    if (dev->ops.enable(dev->handle) != 0)
        return CMM4030_E_IO;

    /* Datasheet startup / wake-up / mode-switch time = 20 ms */
    dev->ops.delay_ms(dev->handle, 20U);

    dev->half_complete = false;
    dev->full_complete = false;
    dev->overrun = false;

    if (dev->ops.start_dma(dev->handle, dev->pdm_buf, dev->cfg.mic_dma_buffer_bytes) != 0)
        return CMM4030_E_IO;

    dev->state = CMM4030_STATE_RUNNING;

    return CMM4030_OK;
}

/**
    * @brief  Stop PDM DMA and disable the device
    * @param  dev  pointer to running driver object
    * @retval int32_t status code (CMM4030_OK on success)
    */
int32_t cmm4030_stop(cmm4030_t *dev)
{
    if (dev == NULL)
        return CMM4030_E_NULL;

    if (dev->state != CMM4030_STATE_RUNNING)
        return CMM4030_E_STATE;

    if (dev->ops.stop_dma(dev->handle) != 0)
        return CMM4030_E_IO;

    if (dev->ops.disable(dev->handle) != 0)
        return CMM4030_E_IO;

    dev->state = CMM4030_STATE_STOPPED;
    return CMM4030_OK;
}

/**
    * @brief  Process a PDM buffer block into PCM
    * @param  dev          pointer to running driver object
    * @param  pdm_offset   start offset in the PDM DMA buffer
    * @param  pdm_size     PDM block size in bytes
    * @param  pcm_samples  pointer that will receive number of PCM samples
    * @retval int32_t      status code (CMM4030_OK on success)
    */
static int32_t cmm4030_process_block(cmm4030_t *dev,
                                     uint32_t pdm_offset,
                                     uint32_t pdm_size,
                                     uint32_t *pcm_samples)
{
    uint32_t out_samples = 0U;

    if ((dev == NULL) || (pcm_samples == NULL))
        return CMM4030_E_NULL;

    if (dev->state != CMM4030_STATE_RUNNING)
        return CMM4030_E_STATE;

    if (dev->overrun)
        return CMM4030_E_OVERRUN;

    if (dev->ops.pdm_to_pcm(dev->handle,
                            &dev->pdm_buf[pdm_offset],
                            pdm_size,
                            dev->pcm_buf,
                            dev->cfg.pcm_format,
                            dev->cfg.pcm_buffer_samples,
                            &out_samples) != 0)
    {
        return CMM4030_E_IO;
    }

    if (out_samples > dev->cfg.pcm_buffer_samples)
        return CMM4030_E_RANGE;

    *pcm_samples = out_samples;
    return CMM4030_OK;
}

/**
    * @brief  Process the first half of the PDM buffer into PCM
    * @param  dev         pointer to running driver object
    * @param  pcm_samples pointer that will receive number of PCM samples
    * @retval int32_t     status code (CMM4030_OK on success)
    */
int32_t cmm4030_process_half(cmm4030_t *dev, uint32_t *pcm_samples)
{
    if ((dev == NULL) || (pcm_samples == NULL))
        return CMM4030_E_NULL;

    if (dev->state != CMM4030_STATE_RUNNING)
        return CMM4030_E_STATE;

    if (dev->overrun)
        return CMM4030_E_OVERRUN;

    if (!dev->half_complete)
    {
        *pcm_samples = 0U;
        return CMM4030_OK;
    }

    dev->half_complete = false;

    return cmm4030_process_block(dev,
                                 0U,
                                 dev->cfg.mic_dma_buffer_bytes / 2U,
                                 pcm_samples);
}

/**
    * @brief  Process the second half (full) of the PDM buffer into PCM
    * @param  dev         pointer to running driver object
    * @param  pcm_samples pointer that will receive number of PCM samples
    * @retval int32_t     status code (CMM4030_OK on success)
    */
int32_t cmm4030_process_full(cmm4030_t *dev, uint32_t *pcm_samples)
{
    if ((dev == NULL) || (pcm_samples == NULL))
        return CMM4030_E_NULL;

    if (dev->state != CMM4030_STATE_RUNNING)
        return CMM4030_E_STATE;

    if (dev->overrun)
        return CMM4030_E_OVERRUN;

    if (!dev->full_complete)
    {
        *pcm_samples = 0U;
        return CMM4030_OK;
    }

    dev->full_complete = false;

    return cmm4030_process_block(dev,
                                 dev->cfg.mic_dma_buffer_bytes / 2U,
                                 dev->cfg.mic_dma_buffer_bytes / 2U,
                                 pcm_samples);
}

/**
    * @brief  DMA half-complete callback
    * @param  dev  pointer to driver object
    */
void cmm4030_on_dma_half_complete(cmm4030_t *dev)
{
    if (dev == NULL)
        return;

    dev->half_complete = true;
}

/**
    * @brief  DMA full-complete callback
    * @param  dev  pointer to driver object
    */
void cmm4030_on_dma_full_complete(cmm4030_t *dev)
{
    if (dev == NULL)
        return;

    dev->full_complete = true;
}

/**
    * @brief  DMA error callback
    * @param  dev  pointer to driver object
    */
void cmm4030_on_dma_error(cmm4030_t *dev)
{
    if (dev == NULL)
        return;

    dev->overrun = true;
}
