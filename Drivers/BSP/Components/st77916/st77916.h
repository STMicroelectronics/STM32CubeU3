/**
  ******************************************************************************
  * @file    st77916.h
  * @author  MCD Application Team
  * @brief   This file contains all the functions prototypes for the st77916.c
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
#ifndef ST77916_H
#define ST77916_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "st77916_reg.h"
#include <stddef.h>

/** @addtogroup BSP
  * @{
  */

/** @addtogroup Components
  * @{
  */

/** @addtogroup ST77916
  * @{
  */

/** @defgroup ST77916_Exported_Types ST77916 Exported Types
  * @{
  */
typedef struct
{
  uint8_t   Command;
  uint8_t   Value;
} ST77916_CmdValue_t;

typedef int32_t (*ST77916_Init_Func)(void);
typedef int32_t (*ST77916_DeInit_Func)(void);
typedef int32_t (*ST77916_GetTick_Func)(void);
typedef int32_t (*ST77916_Delay_Func)(uint32_t);
typedef int32_t (*ST77916_WriteCmd_Func)(uint16_t, uint8_t, uint8_t *, uint32_t);
typedef int32_t (*ST77916_ReadCmd_Func)(uint16_t, uint8_t, uint8_t *, uint32_t);

typedef struct
{
  ST77916_Init_Func          Init;
  ST77916_DeInit_Func        DeInit;
  uint16_t                   Address;
  ST77916_WriteCmd_Func      WriteCmd;
  ST77916_ReadCmd_Func       ReadCmd;
  ST77916_GetTick_Func       GetTick;
} ST77916_IO_t;

typedef struct
{
  ST77916_IO_t         IO;
  ST77916_ctx_t        Ctx;
  uint8_t              IsInitialized;
  uint32_t             Orientation;
} ST77916_Object_t;

typedef struct
{
  /* Control functions */
  int32_t (*Init)(ST77916_Object_t *, uint32_t, uint32_t);
  int32_t (*DeInit)(ST77916_Object_t *);
  int32_t (*ReadID)(ST77916_Object_t *, uint32_t *);
  int32_t (*DisplayOn)(ST77916_Object_t *);
  int32_t (*DisplayOff)(ST77916_Object_t *);
  int32_t (*SetBrightness)(ST77916_Object_t *, uint32_t);
  int32_t (*GetBrightness)(ST77916_Object_t *, uint32_t *);
  int32_t (*SetOrientation)(ST77916_Object_t *, uint32_t);
  int32_t (*GetOrientation)(ST77916_Object_t *, uint32_t *);

  /* Drawing functions*/
  int32_t (*SetCursor)(ST77916_Object_t *, uint32_t, uint32_t);
  int32_t (*DrawBitmap)(ST77916_Object_t *, uint32_t, uint32_t, uint8_t *);
  int32_t (*FillRGBRect)(ST77916_Object_t *, uint32_t, uint32_t, uint8_t *, uint32_t, uint32_t);
  int32_t (*DrawHLine)(ST77916_Object_t *, uint32_t, uint32_t, uint32_t, uint32_t);
  int32_t (*DrawVLine)(ST77916_Object_t *, uint32_t, uint32_t, uint32_t, uint32_t);
  int32_t (*FillRect)(ST77916_Object_t *, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
  int32_t (*GetPixel)(ST77916_Object_t *, uint32_t, uint32_t, uint32_t *);
  int32_t (*SetPixel)(ST77916_Object_t *, uint32_t, uint32_t, uint32_t);
  int32_t (*GetXSize)(ST77916_Object_t *, uint32_t *);
  int32_t (*GetYSize)(ST77916_Object_t *, uint32_t *);
} ST77916_Drv_t;
/**
  * @}
  */

/** @defgroup ST77916_Exported_Constants ST77916 Exported Constants
  * @{
  */
#define ST77916_OK                (0)
#define ST77916_ERROR             (-1)

#define ST77916_ID              0x7F7F7FU
#define BRIGHTNESS_CEIL_100     0x100U
#define MAX_CHAR                0x255U
#define ENABLE_BACKLIGHT_CTRL   0x20U

#define ST77916_ORIENTATION_PORTRAIT           0x00U /* Portrait orientation choice of LCD screen */
#define ST77916_ORIENTATION_LANDSCAPE          0x01U /* Landscape orientation choice of LCD screen */
#define ST77916_ORIENTATION_PORTRAIT_ROT180    0x02U /* Portrait with 180 degrees orientation choice of LCD screen */
#define ST77916_ORIENTATION_LANDSCAPE_ROT180   0x03U /* Landscape with 180 degrees orientation choice of LCD screen */

#define ST77916_FORMAT_RBG444          0x03U /* Pixel format chosen is RGB444 : 12 bpp (currently not supported) */
#define ST77916_FORMAT_RBG565          0x55U /* Pixel format chosen is RGB565 : 16 bpp */
#define ST77916_FORMAT_RBG666          0x66U /* Pixel format chosen is RGB666 : 18 bpp (currently not supported) */

#define ST77916_SIZE_X 360U
#define ST77916_SIZE_Y 390U

/* BMP header field offsets */
#define ST77916_BMP_SIGNATURE_OFFSET_0         0U
#define ST77916_BMP_SIGNATURE_OFFSET_1         1U
#define ST77916_BMP_PIXEL_DATA_OFFSET_FIELD    10U
#define ST77916_BMP_WIDTH_OFFSET               18U
#define ST77916_BMP_HEIGHT_OFFSET              22U
#define ST77916_BMP_BPP_OFFSET                 28U
#define ST77916_BMP_COMPRESSION_OFFSET         30U

/* BMP signature and format constants */
#define ST77916_BMP_SIGNATURE_CHAR_B           0x42U
#define ST77916_BMP_SIGNATURE_CHAR_M           0x4DU
#define ST77916_BMP_BPP_16                     16U
#define ST77916_BMP_BPP_24                     24U
#define ST77916_BMP_COMPRESSION_RGB            0U

/* BMP row layout constants */
#define ST77916_BMP_BYTES_PER_PIXEL_16BPP      2U
#define ST77916_BMP_BYTES_PER_PIXEL_24BPP      3U
#define ST77916_BMP_ROW_PADDING_MASK           3U

/* ST77916 bitmap drawing constants */
#define ST77916_RGB565_BYTES_PER_PIXEL         2U
#define ST77916_LINE_BUFFER_MAX_PIXELS         360U

/**
  * @}
  */

/** @defgroup ST77916_Exported_Variables ST77916 Exported Variables
  * @{
  */
extern ST77916_Drv_t ST77916_Driver;
/**
  * @}
  */

/** @defgroup ST77916_Exported_Functions ST77916 Exported Functions
  * @{
  */
int32_t ST77916_RegisterBusIO(ST77916_Object_t *pObj, ST77916_IO_t *pIO);
int32_t ST77916_Init(ST77916_Object_t *pObj, uint32_t ColorCoding, uint32_t Orientation);
int32_t ST77916_DeInit(ST77916_Object_t *pObj);
int32_t ST77916_ReadID(ST77916_Object_t *pObj, uint32_t *Id);
int32_t ST77916_DisplayOn(ST77916_Object_t *pObj);
int32_t ST77916_DisplayOff(ST77916_Object_t *pObj);
int32_t ST77916_SetBrightness(ST77916_Object_t *pObj, uint32_t Brightness);
int32_t ST77916_GetBrightness(ST77916_Object_t *pObj, uint32_t *Brightness);
int32_t ST77916_SetOrientation(ST77916_Object_t *pObj, uint32_t Orientation);
int32_t ST77916_GetOrientation(ST77916_Object_t *pObj, uint32_t *Orientation);
int32_t ST77916_SetCursor(ST77916_Object_t *pObj, uint32_t Xpos, uint32_t Ypos);
int32_t ST77916_DrawBitmap(ST77916_Object_t *pObj, uint32_t Xpos, uint32_t Ypos, uint8_t *pBmp);
int32_t ST77916_FillRGBRect(ST77916_Object_t *pObj, uint32_t Xpos, uint32_t Ypos, uint8_t *pData, uint32_t Width,
                            uint32_t Height);
int32_t ST77916_DrawHLine(ST77916_Object_t *pObj, uint32_t Xpos, uint32_t Ypos, uint32_t Length, uint32_t Color);
int32_t ST77916_DrawVLine(ST77916_Object_t *pObj, uint32_t Xpos, uint32_t Ypos, uint32_t Length, uint32_t Color);
int32_t ST77916_FillRect(ST77916_Object_t *pObj, uint32_t Xpos, uint32_t Ypos, uint32_t Width, uint32_t Height,
                         uint32_t Color);
int32_t ST77916_GetPixel(ST77916_Object_t *pObj, uint32_t Xpos, uint32_t Ypos, uint32_t *Color);
int32_t ST77916_SetPixel(ST77916_Object_t *pObj, uint32_t Xpos, uint32_t Ypos, uint32_t Color);
int32_t ST77916_GetXSize(ST77916_Object_t *pObj, uint32_t *Xsize);
int32_t ST77916_GetYSize(ST77916_Object_t *pObj, uint32_t *Ysize);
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

#endif /* ST77916_H */
