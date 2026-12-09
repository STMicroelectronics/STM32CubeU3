/**
    ******************************************************************************
    * @file    cmm4030_mic.h
    * @author  BSP Team
    * @brief   CMM4030 PDM microphone host-side driver header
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

#ifndef CMM4030_MIC_H
#define CMM4030_MIC_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

/* =========================================================
 * Status
 * ========================================================= */
typedef enum
{
    CMM4030_OK = 0,
    CMM4030_E_NULL = -1,
    CMM4030_E_PARAM = -2,
    CMM4030_E_IO = -3,
    CMM4030_E_STATE = -4,
    CMM4030_E_OVERRUN = -5,
    CMM4030_E_RANGE = -6
} cmm4030_status_t;

/* =========================================================
 * Mic operating mode from clock frequency
 * ========================================================= */
typedef enum
{
    CMM4030_MIC_MODE_SLEEP = 0,
    CMM4030_MIC_MODE_LOW_POWER,
    CMM4030_MIC_MODE_NORMAL,
    CMM4030_MIC_MODE_INVALID
} cmm4030_mic_mode_t;

/* =========================================================
 * L/R pin selection
 * =========================================================
 * The datasheet defines the L/R pin as the microphone select:
 *  - L/R = GND : "left" timing/phase
 *  - L/R = VDD : "right" timing/phase
 *
 * In many hardware designs this pin is strapped on the PCB and is
 * not software-controlled. The backend hook set_slot() is therefore
 * optional and may be NULL when the pin is fixed by hardware.
 * ========================================================= */
typedef enum
{
    CMM4030_SLOT_LEFT = 0,
    CMM4030_SLOT_RIGHT = 1
} cmm4030_slot_t;

/* =========================================================
 * Audio output format
 * ========================================================= */
typedef enum
{
    CMM4030_PCM_OUT_INT16 = 0,
    CMM4030_PCM_OUT_INT32 = 1
} cmm4030_pcm_format_t;

/* =========================================================
 * Driver state
 * ========================================================= */
typedef enum
{
    CMM4030_STATE_RESET = 0,
    CMM4030_STATE_READY,
    CMM4030_STATE_RUNNING,
    CMM4030_STATE_STOPPED
} cmm4030_state_t;

/* =========================================================
 * ADF backend ops
 * Host-side implementation hooks
 * ========================================================= */
typedef struct
{
    int32_t (*set_clock_hz)(void *handle, uint32_t hz);
    int32_t (*start_dma)(void *handle, void *pdm_buf, uint32_t pdm_bytes);
    int32_t (*stop_dma)(void *handle);
    int32_t (*enable)(void *handle);
    int32_t (*disable)(void *handle);

    /* Optional:
     * Configure or record the microphone slot / L-R selection.
     * This may be NULL when the L/R pin is hard-wired on the board.
     */
    int32_t (*set_slot)(void *handle, cmm4030_slot_t slot);

    int32_t (*pdm_to_pcm)(void *handle,
                          const uint8_t *pdm,
                          uint32_t pdm_bytes,
                          void *pcm,
                          cmm4030_pcm_format_t pcm_format,
                          uint32_t pcm_capacity_samples,
                          uint32_t *pcm_samples);

    void (*delay_ms)(void *handle, uint32_t ms);
} cmm4030_adf_ops_t;

/* =========================================================
 * Config
 * =========================================================
 * This driver object models one physical microphone instance.
 * For that reason, channels must be set to 1.
 *
 * If an application uses two microphones on a shared interface,
 * it should either:
 *  - instantiate two logical device objects at a higher layer, or
 *  - provide a dedicated multi-mic backend that performs the
 *    required demultiplexing.
 * ========================================================= */
typedef struct
{
    uint32_t pdm_clock_hz;
    uint32_t pcm_sample_rate_hz;
    cmm4030_slot_t slot;
    cmm4030_pcm_format_t pcm_format;
    uint8_t channels;
    uint32_t mic_dma_buffer_bytes;
    uint32_t pcm_buffer_samples;
} cmm4030_config_t;

/* =========================================================
 * Driver object
 * ========================================================= */
typedef struct
{
    cmm4030_adf_ops_t ops;
    void *handle;

    cmm4030_config_t cfg;
    cmm4030_state_t state;
    cmm4030_mic_mode_t mic_mode;

    uint8_t *pdm_buf;
    void *pcm_buf;

    volatile bool half_complete;
    volatile bool full_complete;
    volatile bool overrun;
} cmm4030_t;

/* =========================================================
 * API
 * ========================================================= */
int32_t cmm4030_init(cmm4030_t *dev,
                     const cmm4030_adf_ops_t *ops,
                     void *handle,
                     const cmm4030_config_t *cfg,
                     uint8_t *pdm_buf,
                     void *pcm_buf);

int32_t cmm4030_start(cmm4030_t *dev);
int32_t cmm4030_stop(cmm4030_t *dev);

int32_t cmm4030_process_half(cmm4030_t *dev, uint32_t *pcm_samples);
int32_t cmm4030_process_full(cmm4030_t *dev, uint32_t *pcm_samples);

void cmm4030_on_dma_half_complete(cmm4030_t *dev);
void cmm4030_on_dma_full_complete(cmm4030_t *dev);
void cmm4030_on_dma_error(cmm4030_t *dev);

cmm4030_mic_mode_t cmm4030_detect_mode_from_clock(uint32_t pdm_clock_hz);
bool cmm4030_is_valid_clock(uint32_t pdm_clock_hz);

#ifdef __cplusplus
}
#endif

#endif /* CMM4030_MIC_H */

