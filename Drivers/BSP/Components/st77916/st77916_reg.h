/**
  ******************************************************************************
  * @file    st77916_reg.h
  * @author  MCD Application Team
  * @brief   This file contains all the functions prototypes for the st77916_reg.c
  *          driver.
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
#ifndef ST77916_REG_H
#define ST77916_REG_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include <stdint.h>

/** @addtogroup BSP
  * @{
  */

/** @addtogroup Components
  * @{
  */

/** @addtogroup ST77916
  * @{
  */

/** @defgroup ST77916_REG_Exported_Constants ST77916_CMD Exported Constants
  * @{
  */
/**
  * @brief  ST77916 Command Table, Datasheet Version 1.0 2022/08
  */
/* ST77916 Command Table 1 */
/* page 146 */
#define ST77916_NOP                         0x00U
#define ST77916_SWRESET                     0x01U
#define ST77916_RDDID                       0x04U
#define ST77916_RDDST                       0x09U
#define ST77916_RDDPM                       0x0AU
#define ST77916_RDDMADCTL                   0x0BU
/* page 147 */
#define ST77916_RDDCOLMOD                   0x0CU
#define ST77916_RDDIM                       0x0DU
#define ST77916_RDDSM                       0x0EU
#define ST77916_RDBST                       0x0FU
#define ST77916_SLPIN                       0x10U
#define ST77916_SLPOUT                      0x11U
#define ST77916_NOROFF                      0x12U
#define ST77916_NORON                       0x13U
#define ST77916_INVOFF                      0x20U
/* page 148 */
#define ST77916_INVON                       0x21U
#define ST77916_DISPOFF                     0x28U
#define ST77916_DISPON                      0x29U
#define ST77916_CASET                       0x2AU
#define ST77916_RASET                       0x2BU
#define ST77916_RAMWR                       0x2CU
#define ST77916_RAMRD                       0x2EU
/* page 149 */
#define ST77916_VSCRDEF                     0x33U
#define ST77916_TEOFF                       0x34U
#define ST77916_TEON                        0x35U
#define ST77916_MADCTL                      0x36U
#define ST77916_VSCRSADD                    0x37U
#define ST77916_IDMOFF                      0x38U
#define ST77916_IDMON                       0x39U
#define ST77916_COLMOD                      0x3AU
#define ST77916_RAMWRC                      0x3CU
/* page 150 */
#define ST77916_RAMRDC                      0x3EU
#define ST77916_HSCRDEF                     0x43U
#define ST77916_TESLWR                      0x44U
#define ST77916_TESLRD                      0x45U
#define ST77916_HSCRSADD                    0x47U
#define ST77916_RAMCLACT                    0x4CU
#define ST77916_RAMCLSETR                   0x4DU
#define ST77916_RAMCLSETG                   0x4EU
#define ST77916_RAMCLSETB                   0x4FU
/* page 151 */
#define ST77916_CDCCTR                      0x50U
#define ST77916_WRDISBV                     0x51U
#define ST77916_RDDISBV                     0x52U
#define ST77916_WRCTRLD                     0x53U
#define ST77916_RDCTRLD                     0x54U
#define ST77916_CPRAMWR                     0x6CU
#define ST77916_CPRAMWRC                    0x6DU
#define ST77916_CPCTRL                      0x6FU
#define ST77916_RDID1                       0xDAU
#define ST77916_RDID2                       0xDBU
#define ST77916_RDID3                       0xDCU
/* ST77916 Command Table 2 */
/* page 214 */
#define ST77916_OTP_MODE_SEL                0xA0U
#define ST77916_OTP_PAGE_ADDR               0xA3U
#define ST77916_OTP_DATA_IN                 0xA4U
#define ST77916_OTP_CMD_ACK                 0xA5U

#define ST77916_GVDD_SET                    0xB0U
#define ST77916_GVCL_SET                    0xB1U
#define ST77916_VCOM_GND_SET                0xB2U
#define ST77916_GVDD_GVEE_SET               0xB4U
#define ST77916_STEP_SET1                   0xB5U
/* page 215 */
#define ST77916_STEP_SET2                   0xB6U
#define ST77916_SVDD_SVCL_SET               0xB7U
#define ST77916_TCON_SET                    0xBAU
#define ST77916_RGB_VBP                     0xBBU
#define ST77916_RGB_HBP                     0xBCU
#define ST77916_RGB_SET                     0xBDU
#define ST77916_CABC_SET1                   0xBEU
#define ST77916_CABC_SET2                   0xBFU
#define ST77916_FRCTRA1                     0xC0U
#define ST77916_FRCTRA2                     0xC1U
#define ST77916_FRCTRA3                     0xC2U
#define ST77916_FRCTRB1                     0xC3U
#define ST77916_FRCTRB2                     0xC4U
#define ST77916_FRCTRB3                     0xC5U
#define ST77916_PWRCTRA1                    0xC6U
/* page 216 */
#define ST77916_PWRCTRA2                    0xC7U
#define ST77916_PWRCTRA3                    0xC8U
#define ST77916_PWRCTRB1                    0xC9U
#define ST77916_PWRCTRB2                    0xCAU
#define ST77916_PWRCTRB3                    0xCBU
#define ST77916_DSTB_DSLP                   0xCFU

#define ST77916_RES_SET1                    0xD0U
#define ST77916_RES_SET2                    0xD1U
#define ST77916_RES_SET3                    0xD2U
#define ST77916_FLICKER_ADJ                 0xDDU
#define ST77916_FLICKER_ADJ_NEW             0xDEU

#define ST77916_GAMCTRP1                    0xE0U
/* page 217 */
#define ST77916_GAMCTRN1                    0xE1U
/* ST77916 Page Set Table, for Command Table 2 */
/* page 141 */
#define ST77916_CSC1                        0xF0U
#define ST77916_CSC2                        0xF1U
#define ST77916_CSC3                        0xF2U
#define ST77916_CSC4                        0xF3U
#define ST77916_SPIOR                       0xF4U

/* alias */
#define ST77916_ROW_ADDRESS     ST77916_RASET
#define ST77916_COLUMN_ADDRESS  ST77916_CASET


/**
  * @}
  */

/** @defgroup ST77916_REG_Exported_Types ST77916_REG Exported Types
  * @{
  */
typedef int32_t (*ST77916_Write_Func)(void *, uint8_t, uint8_t *, uint32_t);
typedef int32_t (*ST77916_Read_Func)(void *, uint8_t, uint8_t *, uint32_t);

typedef struct
{
  ST77916_Write_Func   WriteCmd;
  ST77916_Read_Func    ReadCmd;
  void                 *handle;
} ST77916_ctx_t;
/**
  * @}
  */

/** @defgroup ST77916_REG_Exported_Functions ST77916_REG Exported Functions
  * @{
  */
int32_t st77916_write_cmd(ST77916_ctx_t *ctx, uint8_t cmd, uint8_t *pdata, uint32_t length);
int32_t st77916_read_cmd(ST77916_ctx_t *ctx, uint8_t cmd, uint8_t *pdata, uint32_t length);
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

#endif /* ST77916_REG_H */
