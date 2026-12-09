/**
  ******************************************************************************
  * @file    sht40_reg.c
  * @author  MCD Application Team
  * @brief   This file provides a set of internal functions needed to manage the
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

#include "sht40_reg.h"

/** @defgroup SHT40_Private_Variables Private Variables
  * @{
  */

/**
  * @}
  */
static int32_t sht40_both_raw_get(sht40_ctx_t *ctx, uint8_t *buff);
static int8_t sht40_common_check_crc(const uint8_t *data, uint16_t count,
                                     uint8_t checksum);
static uint8_t sht40_common_generate_crc(const uint8_t *data,
                                         uint16_t count);
/**
  * @addtogroup  sht40
  * @brief  This file provides a set of functions needed to drive the
  *         sht40 enanced inertial module.
  * @{
  */

/**
  * @addtogroup  interfaces_functions
  * @brief  This section provide a set of functions used to read and write
  *         a generic register of the device.
  * @{
  */

/**
  * @brief  Read generic device register
  *
  * @param  sht40_ctx_t* ctx: read / write interface definitions
  * @param  uint8_t* data: pointer to buffer that store the data read
  * @param  uint16_t len: number of consecutive register to read
  * @retval return read status
  *
  */
int32_t sht40_read_data(sht40_ctx_t *ctx, uint8_t *data, uint16_t len)
{
  int32_t ret;
  ret = ctx->read_data(ctx->handle, data, len);
  return ret;
}

/**
  * @brief  Write generic device register
  *
  * @param  sht40_ctx_t *ctx: read / write interface definitions
  * @param  uint8_t cmd: command to write
  *
  */
int32_t sht40_write_cmd(sht40_ctx_t *ctx, uint8_t cmd)
{
  int32_t ret;
  ret = ctx->write_cmd(ctx->handle, cmd);
  return ret;
}

/**
  * @}
  */

/**
  * @addtogroup  data_generation_c
  * @brief   This section group all the functions concerning data generation
  * @{
  */

/**
  * @brief  both_raw: [get]  Temperature+Humidity((both: 2-byte and 1-byte crc)) output value
  *
  * @param  sht40_ctx_t *ctx: read / write interface definitions
  * @param  uint8_t * : buffer that stores data read
  *
  */
int32_t sht40_get_temp_hum(sht40_ctx_t *ctx, int32_t *temperature, int32_t *humidity)
{
  int32_t ret;
  uint8_t data[6];
  uint16_t hword;

  ret = sht40_both_raw_get(ctx, data);
  if (ret != 0)
  {
    return ret;
  }
  /**
    * formulas for conversion of the sensor signals, optimized for fixed point algebra:
    * Temperature = 175 * S_T / 65535 - 45
    * Relative Humidity = 125 * (S_RH / 65535) - 6
    */
  ret = sht40_common_check_crc(&data[0], 2, data[2]);
  if (ret != 0)
  {
    return ret;
  }
  ret = sht40_common_check_crc(&data[3], 2, data[5]);
  if (ret != 0)
  {
    return ret;
  }
  hword = ((uint16_t)data[0] << 8) | data[1];
  /* resolution: 0.001 */
  *temperature = ((21875 * (int32_t)hword) >> 13) - 45000;
  hword = ((uint16_t)data[3] << 8) | data[5];
  /* resolution: 0.001 */
  *humidity = ((15625 * (int32_t)hword) >> 13) - 6000;
  return 0;
}

/**
  * @brief  both_raw: [get]  Temperature+Humidity((both: 2-byte and 1-byte crc)) output value
  *
  * @param  sht40_ctx_t *ctx: read / write interface definitions
  * @param  uint8_t * : buffer that stores data read
  *
  */
int32_t sht40_both_raw_get(sht40_ctx_t *ctx, uint8_t *buff)
{
  return sht40_read_data(ctx, buff, 6);
}

/**
  * @brief  heater_hpm  enable Heater for some time and do high precision measurement.
  *
  * @param  sht40_ctx_t *ctx: read / write interface definitions
  * @param  uint8_t val: enable heater in different configuration
  *
  */
int32_t sht40_heater_hpm(sht40_ctx_t *ctx, uint8_t val)
{
  int32_t ret;

  switch (val)
  {
    case SHT40_CMD_HEATER_200MW_10S_HPM:
    case SHT40_CMD_HEATER_200MW_01S_HPM:
    case SHT40_CMD_HEATER_110MW_10S_HPM:
    case SHT40_CMD_HEATER_110MW_01S_HPM:
    case SHT40_CMD_HEATER_20MW_10S_HPM:
    case SHT40_CMD_HEATER_20MW_01S_HPM:
      ret = sht40_write_cmd(ctx, val);
      break;
    default:
      return -1; /*error*/
      break;
  }

  return ret;
}

/**
  * @}
  */

/**
  * @addtogroup  common
  * @brief   This section group common useful functions
  * @{
  */

/**
  * @brief  device_id: [get] DeviceWhoamI.
  *
  * @param  sht40_ctx_t *ctx: read / write interface definitions
  * @param  uint8_t * : buffer that stores data read
  *
  */
int32_t sht40_device_id_get(sht40_ctx_t *ctx, uint8_t *buff)
{
  return -1; /* feature not supported */
}

/**
  * @brief  get_serail  get serail number(32-bit)
  *
  * @param  sht40_ctx_t *ctx: read / write interface definitions
  * @param  uint32_t * : serial that stores serial-data read
  *
  */
int32_t sht40_get_serial(sht40_ctx_t *ctx, uint32_t *serial)
{
  int32_t ret;
  uint8_t data[6];

  ret = sht40_read_data(ctx, data, 6);;
  if (ret != 0)
  {
    return ret;
  }
  ret = sht40_common_check_crc(&data[0], 2, data[2]);
  if (ret != 0)
  {
    return ret;
  }
  ret = sht40_common_check_crc(&data[3], 2, data[5]);
  if (ret != 0)
  {
    return ret;
  }

  *serial = ((uint32_t)data[0] << 24) | (data[1] << 16) | \
            (data[3] << 8)  | (data[4] << 0);
  return ret;
}

uint8_t sht40_common_generate_crc(const uint8_t *data, uint16_t count)
{
  uint16_t current_byte;
  uint8_t crc = CRC8_INIT;
  uint8_t crc_bit;

  /* calculates 8-Bit checksum with given polynomial */
  for (current_byte = 0; current_byte < count; ++current_byte)
  {
    crc ^= (data[current_byte]);
    for (crc_bit = 8; crc_bit > 0; --crc_bit)
    {
      if (crc & 0x80)
      {
        crc = (crc << 1) ^ CRC8_POLYNOMIAL;
      }
      else
      {
        crc = (crc << 1);
      }
    }
  }
  return crc;
}

int8_t sht40_common_check_crc(const uint8_t *data, uint16_t count,
                              uint8_t checksum)
{
  if (sht40_common_generate_crc(data, count) != checksum)
  {
    return -1;
  }
  return 0;
}

/**
  * @}
  */


/**
  * @}
  */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
