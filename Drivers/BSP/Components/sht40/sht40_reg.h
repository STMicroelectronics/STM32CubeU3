/**
  ******************************************************************************
  * @file    sht40_reg.c
  * @author  MCD Application Team
  * @brief   This is a header file for internal functions needed to manage the
  *          environmental sensors available on STM32U366E-DK board(MB2284)
  *          from STMicroelectronics.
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
#ifndef SHT40_REGS_H
#define SHT40_REGS_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include <stdint.h>

/** @addtogroup sht40
  * @{
  */


/** @defgroup sht40_interface
  * @{
  */

typedef int32_t (*sht40_write_ptr)(void *, uint8_t);
typedef int32_t (*sht40_read_ptr)(void *, uint8_t *, uint16_t);

typedef struct
{
  /** Component mandatory fields **/
  sht40_write_ptr  write_cmd;
  sht40_read_ptr   read_data;
  /** Customizable optional pointer **/
  void *handle;
} sht40_ctx_t;

/**
  * @}
  */

/** @defgroup sht40_Infos
  * @{
  */

/** I2C Device Address 8 bit format  **/
#define SHT40_I2C_ADDRESS   0x88

/** Device Identification (Who am I), pseudo ID value **/
#define SHT40_ID            0x40U

/** SHT40 commands **/
#define SHT40_CMD_MEASURE_HPM   0xFDU
#define SHT40_CMD_MEASURE_MPM   0xF6U
#define SHT40_CMD_MEASURE_LPM   0xE0U
#define SHT40_CMD_READ_SERIAL   0x89U
#define SHT40_CMD_SOFT_RESET    0x94U
/* heater related: 200/110/20mW, for 1s/0.1s, including a high precision
measurement just before deactivation */
#define SHT40_CMD_HEATER_200MW_10S_HPM  0x39U
#define SHT40_CMD_HEATER_200MW_01S_HPM  0x32U
#define SHT40_CMD_HEATER_110MW_10S_HPM  0x2FU
#define SHT40_CMD_HEATER_110MW_01S_HPM  0x24U
#define SHT40_CMD_HEATER_20MW_10S_HPM   0x1EU
#define SHT40_CMD_HEATER_20MW_01S_HPM   0x15U

#define SHT4X_CMD_DURATION_MS               1U
/* 2.5ms "low repeatability" */
#define SHT4X_MEASUREMENT_DURATION_LPM_MS   3U
/* 10ms "high repeatability" */
#define SHT40_MEASUREMENT_DURATION_MS       10U
/* 1100ms for HEATER_xxxMW_10S */
#define SHT40_HEATER10S_DURATION_MS         1100U
/* 110ms for HEATER_xxxMW_01S */
#define SHT40_HEATER01S_DURATION_MS         110U

#define CRC8_POLYNOMIAL 0x31
#define CRC8_INIT 0xFF
#define CRC8_LEN 1

/**
  * @}
  */

int32_t sht40_read_data(sht40_ctx_t *ctx, uint8_t *data, uint16_t len);
int32_t sht40_write_cmd(sht40_ctx_t *ctx, uint8_t cmd);

int32_t sht40_get_serial(sht40_ctx_t *ctx, uint32_t *serial);

int32_t sht40_get_temp_hum(sht40_ctx_t *ctx, int32_t *temperature, int32_t *humidity);

int32_t sht40_device_id_get(sht40_ctx_t *ctx, uint8_t *buff);

int32_t sht40_heater_hpm(sht40_ctx_t *ctx, uint8_t val);

/**
  * @}
  */

#ifdef __cplusplus
}
#endif

#endif /*SHT40_REGS_H */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
