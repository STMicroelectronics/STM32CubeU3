/**
  ******************************************************************************
  * @file    st77916.c
  * @author  MCD Application Team
  * @brief   This file includes the driver for ST77916 LCD.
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
#include "st77916.h"

/** @addtogroup BSP
  * @{
  */

/** @addtogroup Components
  * @{
  */

/** @addtogroup ST77916
  * @{
  */

/** @defgroup ST77916_Private_Types ST77916 Private Types
  * @{
  */
/**
  * @}
  */

/** @defgroup ST77916_Private_Defines ST77916 Private Defines
  * @{
  */
/**
  * @}
  */

/** @defgroup ST77916_Private_Variables ST77916 Private Variables
  * @{
  */
static uint8_t ST77916_LineBuffer[ST77916_SIZE_X * 2U];

/* LCD initialization command, list */
ST77916_CmdValue_t ST77916_Command_List1[] =
{
  {0xF0, 0x28},
  {0xF2, 0x28},
  {0x73, 0xF0},
  {0x76, 0x0F},
  {0x7C, 0xD1},
  {0x83, 0xE0},
  {0x84, 0x61},
  {0xF2, 0x82},
  {0xF0, 0x00},
  {0xF0, 0x01},
  {0xF1, 0x01},
  {0xB0, 0x52}, /* GVDD SET */
  {0xB1, 0x49},
  {0xB2, 0x24},
  {0xB3, 0x01},
  {0xB4, 0x66},
  {0xB5, 0x44},
  {0xB6, 0xC5},
  {0xB7, 0x40},
  {0xB8, 0x86},
  {0xB9, 0x15},
  {0xBA, 0x00}, /* TCON_SET */
  {0xBB, 0x08}, /* RGBVBP (BBh): RGB_VBP */
  {0xBC, 0x08}, /* RGBHBP (BCh): RGB_HBP */
  {0xBD, 0x00}, /* RGBSET (BDh): RGB_SET */
  {0xBE, 0x00}, /* CABCSET1 (BEh): CABC_SET1 */
  {0xBF, 0x07}, /* CABCSET2 (BFh): CABC_SET2 */
  {0xC0, 0x80}, /* FRCTRA1 (C0h): Frame Rate Control A1 in Normal Mode */
  {0xC1, 0x10}, /* FRCTRA2 (C1h): Frame Rate Control A2 in Normal Mode */
  {0xC2, 0x37},
  {0xC3, 0x80},
  {0xC4, 0x10},
  {0xC5, 0x37},
  {0xC6, 0xA9},
  {0xC7, 0x41},
  {0xC8, 0x01},
  {0xC9, 0xA9},
  {0xCA, 0x41},
  {0xCB, 0x01},
  {0xCC, 0x7F},
  {0xCD, 0x7F},
  {0xCE, 0xFF},
  {0xD0, 0x91},
  {0xD1, 0x68},
  {0xD2, 0x86},
};

uint8_t ST77916_Command_Para1[] =
{
  0xF5, 0x00, 0xA5
};

ST77916_CmdValue_t ST77916_Command_List2[] =
{
  {0xF1, 0x10},
  {0xF0, 0x00},
  {0xF0, 0x02},
};

/* GAMCTRP1 (E0h): Positive Voltage Gamma Control, 14-Parameter */
uint8_t ST77916_Command_Para2[] =
{
  0xE0, 0xF0, 0x0E, 0x14, 0x0B, 0x0B, 0x16, 0x3A, 0x44, 0x4E, 0x18, 0x14, 0x13, 0x2F, 0x35
};

/* GAMCTRN1 (E1h): Negative Voltage Gamma Control, 14-Parameter */
uint8_t ST77916_Command_Para3[] =
{
  0xE1, 0xF0, 0x0D, 0x13, 0x0B, 0x0A, 0x16, 0x39, 0x43, 0x4E, 0x17, 0x13, 0x13, 0x2E, 0x34
};

ST77916_CmdValue_t ST77916_Command_List3[] =
{
  {0xF0, 0x10},
  {0xF3, 0x10},
  {0xE0, 0x09},
  {0xE1, 0x00},
  {0xE2, 0x03},
  {0xE3, 0x00},
  {0xE4, 0xE0},
  {0xE5, 0x06},
  {0xE6, 0x21},
  {0xE7, 0x00},
  {0xE8, 0x05},
  {0xE9, 0x82},
  {0xEA, 0xDE},
  {0xEB, 0xC0},
  {0xEC, 0x40},
  {0xED, 0x84},
  {0xEE, 0xFF},
  {0xEF, 0x71},
  {0xF8, 0xFF},
  {0xF9, 0x50},
  {0xFA, 0xFF},
  {0xFB, 0xF3},
  {0xFC, 0x00},
  {0xFD, 0x00},
  {0xFE, 0x00},
  {0xFF, 0x00},
  {0x60, 0x42},
  {0x61, 0xDF},
  {0x62, 0x40},
  {0x63, 0x40},
  {0x64, 0x02},
  {0x65, 0x00},
  {0x66, 0x00},
  {0x67, 0x00},
  {0x68, 0x00},
  {0x69, 0x00},
  {0x6A, 0x00},
  {0x6B, 0x00},
  {0x70, 0x42},
  {0x71, 0xDF},
  {0x72, 0x40},
  {0x73, 0x40},
  {0x74, 0x01},
  {0x75, 0x00},
  {0x76, 0x00},
  {0x77, 0x00},
  {0x78, 0x00},
  {0x79, 0x00},
  {0x7A, 0x00},
  {0x7B, 0x00},
  {0x80, 0x48},
  {0x81, 0x00},
  {0x82, 0x04},
  {0x83, 0x02},
  {0x84, 0xDC},
  {0x85, 0x00},
  {0x86, 0x00},
  {0x87, 0x00},
  {0x88, 0x48},
  {0x89, 0x00},
  {0x8A, 0x06},
  {0x8B, 0x02},
  {0x8C, 0xDE},
  {0x8D, 0x00},
  {0x8E, 0x00},
  {0x8F, 0x00},
  {0x90, 0x48},
  {0x91, 0x00},
  {0x92, 0x08},
  {0x93, 0x02},
  {0x94, 0xE0},
  {0x95, 0x00},
  {0x96, 0x00},
  {0x97, 0x00},
  {0x98, 0x48},
  {0x99, 0x00},
  {0x9A, 0x0A},
  {0x9B, 0x02},
  {0x9C, 0xE2},
  {0x9D, 0x00},
  {0x9E, 0x00},
  {0x9F, 0x00},
  {0xA0, 0x48},
  {0xA1, 0x00},
  {0xA2, 0x03},
  {0xA3, 0x02},
  {0xA4, 0xDB},
  {0xA5, 0x00},
  {0xA6, 0x00},
  {0xA7, 0x00},
  {0xA8, 0x48},
  {0xA9, 0x00},
  {0xAA, 0x05},
  {0xAB, 0x02},
  {0xAC, 0xDD},
  {0xAD, 0x00},
  {0xAE, 0x00},
  {0xAF, 0x00},
  {0xB0, 0x48},
  {0xB1, 0x00},
  {0xB2, 0x07},
  {0xB3, 0x02},
  {0xB4, 0xDF},
  {0xB5, 0x00},
  {0xB6, 0x00},
  {0xB7, 0x00},
  {0xB8, 0x48},
  {0xB9, 0x00},
  {0xBA, 0x09},
  {0xBB, 0x02},
  {0xBC, 0xE1},
  {0xBD, 0x00},
  {0xBE, 0x00},
  {0xBF, 0x00},
  {0xC0, 0x65},
  {0xC1, 0x74},
  {0xC2, 0x47},
  {0xC3, 0x56},
  {0xC4, 0xAA},
  {0xC5, 0x11},
  {0xC6, 0x00},
  {0xC7, 0x2A},
  {0xC8, 0xA2},
  {0xC9, 0x33},
  {0xD0, 0x65},
  {0xD1, 0x74},
  {0xD2, 0x47},
  {0xD3, 0x56},
  {0xD4, 0xAA},
  {0xD5, 0x11},
  {0xD6, 0x00},
  {0xD7, 0x2A},
  {0xD8, 0xA2},
  {0xD9, 0x33},
  {0xF3, 0x01},
  {0xF0, 0x00},
};

/* LCD driver structure initialization */
ST77916_Drv_t ST77916_Driver =
{
  ST77916_Init,
  ST77916_DeInit,
  ST77916_ReadID,
  ST77916_DisplayOn,
  ST77916_DisplayOff,
  ST77916_SetBrightness,
  ST77916_GetBrightness,
  ST77916_SetOrientation,
  ST77916_GetOrientation,
  ST77916_SetCursor,
  ST77916_DrawBitmap,
  ST77916_FillRGBRect,
  ST77916_DrawHLine,
  ST77916_DrawVLine,
  ST77916_FillRect,
  ST77916_GetPixel,
  ST77916_SetPixel,
  ST77916_GetXSize,
  ST77916_GetYSize
};
/**
  * @}
  */

/** @defgroup ST77916_Private_FunctionPrototypes ST77916 Private Function Prototypes
  * @{
  */
static int32_t ST77916_ReadCmdWrap(void *handle, uint8_t Cmd, uint8_t *Data, uint32_t Length);
static int32_t ST77916_WriteCmdWrap(void *handle, uint8_t Cmd, uint8_t *Data, uint32_t Length);
static void    ST77916_Delay(ST77916_Object_t *pObj, uint32_t Delay);
static int32_t ST77916_SetAddressWindow(ST77916_Object_t *pObj, uint32_t XStart, uint32_t YStart,
                                        uint32_t XEnd, uint32_t YEnd);
/**
  * @}
  */

/** @addtogroup ST77916_Exported_Functions
  * @{
  */
/**
  * @brief  Function to register IO bus.
  * @param  pObj Component object pointer.
  * @param  pIO  Component IO pointer.
  * @retval Error status.
  */
int32_t ST77916_RegisterBusIO(ST77916_Object_t *pObj, ST77916_IO_t *pIO)
{
  int32_t ret;

  if (pObj == NULL)
  {
    ret = ST77916_ERROR;
  }
  else
  {
    pObj->IO.Init      = pIO->Init;
    pObj->IO.DeInit    = pIO->DeInit;
    pObj->IO.Address   = pIO->Address;
    pObj->IO.WriteCmd  = pIO->WriteCmd;
    pObj->IO.ReadCmd   = pIO->ReadCmd;
    pObj->IO.GetTick   = pIO->GetTick;

    pObj->Ctx.ReadCmd  = ST77916_ReadCmdWrap;
    pObj->Ctx.WriteCmd = ST77916_WriteCmdWrap;
    pObj->Ctx.handle   = pObj;

    if (pObj->IO.Init != NULL)
    {
      ret = pObj->IO.Init();
    }
    else
    {
      ret = ST77916_ERROR;
    }
  }

  return ret;
}

/**
  * @brief  Initialize the LCD driver component and the control interface.
  * @param  pObj pointer to component object.
  * @param  ColorCoding Color coding.
  * @param  Orientation Orientation.
  * @retval Component status.
  */
int32_t ST77916_Init(ST77916_Object_t *pObj, uint32_t ColorCoding, uint32_t Orientation)
{
  int32_t ret = ST77916_OK;
  uint8_t pData[2];
  uint8_t num;

  pData[1] = 0x00U;

  if (pObj->IsInitialized == 0U)
  {
    /* command list 1 */
    for (num = 0; num < (sizeof(ST77916_Command_List1) / sizeof(ST77916_CmdValue_t)); num++)
    {
      pData[0] = ST77916_Command_List1[num].Value;
      ret += st77916_write_cmd(&pObj->Ctx, ST77916_Command_List1[num].Command, pData, 1);
    }
    /* command_parameter 1 */
    num = sizeof(ST77916_Command_Para1) - 1;
    ret += st77916_write_cmd(&pObj->Ctx, ST77916_Command_Para1[0], &ST77916_Command_Para1[1], num);
    /* command list 2 */
    for (num = 0; num < (sizeof(ST77916_Command_List2) / sizeof(ST77916_CmdValue_t)); num++)
    {
      pData[0] = ST77916_Command_List2[num].Value;
      ret += st77916_write_cmd(&pObj->Ctx, ST77916_Command_List2[num].Command, pData, 1);
    }
    /* command_parameter 2 */
    num = sizeof(ST77916_Command_Para2) - 1;
    ret += st77916_write_cmd(&pObj->Ctx, ST77916_Command_Para2[0], &ST77916_Command_Para2[1], num);
    /* command_parameter 3 */
    num = sizeof(ST77916_Command_Para3) - 1;
    ret += st77916_write_cmd(&pObj->Ctx, ST77916_Command_Para3[0], &ST77916_Command_Para3[1], num);
    /* command list 3 */
    for (num = 0; num < (sizeof(ST77916_Command_List3) / sizeof(ST77916_CmdValue_t)); num++)
    {
      pData[0] = ST77916_Command_List3[num].Value;
      ret += st77916_write_cmd(&pObj->Ctx, ST77916_Command_List3[num].Command, pData, 1);
    }
    /* ColorCoding */
    pData[0] = ColorCoding & 0xFF;
    ret += st77916_write_cmd(&pObj->Ctx, ST77916_COLMOD, pData, 1);
    /* Orientation, to be done */
    pData[0] = 0;
    if (Orientation == ST77916_ORIENTATION_LANDSCAPE)
      /* D5,MV(Page/Column Order) = 1 */
      pData[0] ^= 0x20;
    ret += st77916_write_cmd(&pObj->Ctx, ST77916_MADCTL, pData, 1);
    /* Display Inversion On */
    ret += st77916_write_cmd(&pObj->Ctx, ST77916_INVON, pData, 0);
    /* Sleep Out */
    ret += st77916_write_cmd(&pObj->Ctx, ST77916_SLPOUT, pData, 0);
    ST77916_Delay(pObj, 120); /* Wait at least 120ms */
    pObj->IsInitialized = 1U;
    pObj->Orientation   = Orientation;
  }

  if (ret != ST77916_OK)
  {
    ret = ST77916_ERROR;
  }

  return ret;
}

/**
  * @brief  De-Initialize the LCD driver component.
  * @param  pObj pointer to component object.
  * @retval Component status.
  */
int32_t ST77916_DeInit(ST77916_Object_t *pObj)
{
  int32_t ret = ST77916_OK;

  if (pObj->IsInitialized != 0U)
  {
    ret += ST77916_DisplayOff(pObj);

    pObj->IsInitialized = 0;
  }

  if (ret != ST77916_OK)
  {
    ret = ST77916_ERROR;
  }
  else
  {
    if (pObj->IO.DeInit != NULL)
    {
      ret = pObj->IO.DeInit();
    }
    else
    {
      ret = ST77916_ERROR;
    }
  }

  return ret;
}

/**
  * @brief  Read the LCD component ID.
  * @param  pObj pointer to component object.
  * @param  Id   pointer to component id.
  * @retval Component status.
  */
int32_t ST77916_ReadID(ST77916_Object_t *pObj, uint32_t *Id)
{
  int32_t ret;
  uint8_t st77916_id[4];

  /* Get ID from component */
  ret = st77916_read_cmd(&pObj->Ctx, ST77916_RDDID, st77916_id, 4);

  /* 0x7F7f7f or 0x770916 expected by default */
  *Id = ((uint32_t)st77916_id[1] << 16U) | \
        ((uint32_t)st77916_id[2] << 8U) | \
        ((uint32_t)st77916_id[3] << 0U);

  if (ret != ST77916_OK)
  {
    ret = ST77916_ERROR;
  }

  return ret;
}

/**
  * @brief  Set the display on.
  * @param  pObj pointer to component object.
  * @retval Component status.
  */
int32_t ST77916_DisplayOn(ST77916_Object_t *pObj)
{
  int32_t ret = ST77916_OK;
  uint8_t pData[2];

  pData[1] = 0x00U;

  /* Display On */
  ret += st77916_write_cmd(&pObj->Ctx, ST77916_DISPON, pData, 0);

  if (ret != ST77916_OK)
  {
    ret = ST77916_ERROR;
  }

  return ret;
}

/**
  * @brief  Set the display off.
  * @param  pObj pointer to component object.
  * @retval Component status.
  */
int32_t ST77916_DisplayOff(ST77916_Object_t *pObj)
{
  int32_t ret = ST77916_OK;
  uint8_t pData[2];

  pData[1] = 0x00U;

  /* Display Off */

  ret += st77916_write_cmd(&pObj->Ctx, ST77916_DISPOFF, pData, 0);

  if (ret != ST77916_OK)
  {
    ret = ST77916_ERROR;
  }

  return ret;
}

/**
  * @brief  Set the display brightness.
  * @param  pObj Pointer to component object.
  * @param  Brightness Display brightness to be set.
  * @retval Component status.
  */
int32_t ST77916_SetBrightness(ST77916_Object_t *pObj, uint32_t Brightness)
{
  int32_t ret = ST77916_OK;
  uint8_t reg;
  uint8_t ctrl;

  if ((pObj == NULL) || (Brightness > BRIGHTNESS_CEIL_100))
  {
    return ST77916_ERROR;
  }

  /* Enable backlight control: BL bit */
  ctrl = ENABLE_BACKLIGHT_CTRL;
  ret += st77916_write_cmd(&pObj->Ctx, ST77916_WRCTRLD, &ctrl, 1U);

  /* Map 0..100 to 0..255 */
  reg = (uint8_t)((Brightness * MAX_CHAR + BRIGHTNESS_CEIL_100/2) / BRIGHTNESS_CEIL_100);
  ret += st77916_write_cmd(&pObj->Ctx, ST77916_WRDISBV, &reg, 1U);

  return (ret == ST77916_OK) ? ST77916_OK : ST77916_ERROR;
}

/**
  * @brief  Get the display brightness.
  * @param  pObj Pointer to component object.
  * @param  Brightness Current display brightness.
  * @retval Component status.
  */
int32_t ST77916_GetBrightness(ST77916_Object_t *pObj, uint32_t *Brightness)
{
  int32_t ret = ST77916_OK;
  uint8_t reg = 0U;

  if ((pObj == NULL) || (Brightness == NULL))
  {
    return ST77916_ERROR;
  }

  ret += st77916_read_cmd(&pObj->Ctx, ST77916_RDDISBV, &reg, 1U);

  if (ret == ST77916_OK)
  {
    *Brightness = (uint32_t)((reg * 100U + 127U) / 255U);
    return ST77916_OK;
  }

  return ST77916_ERROR;
}

/**
  * @brief  Set the display orientation.
  * @param  pObj Pointer to component object.
  * @param  Orientation Display orientation to be set.
  * @retval Component status.
  */
int32_t ST77916_SetOrientation(ST77916_Object_t *pObj, uint32_t Orientation)
{
  int32_t  ret = ST77916_OK;
  uint8_t  madctl;

  if (pObj == NULL)
  {
    return ST77916_ERROR;
  }

  switch (Orientation)
  {
    case ST77916_ORIENTATION_PORTRAIT:
      madctl = 0x00U;
      break;

    case ST77916_ORIENTATION_LANDSCAPE:
      madctl = 0x20U;
      break;

    case ST77916_ORIENTATION_PORTRAIT_ROT180:
      madctl = 0xC0U;
      break;

    case ST77916_ORIENTATION_LANDSCAPE_ROT180:
      madctl = 0xE0U;
      break;

    default:
      return ST77916_ERROR;
  }

  ret += st77916_write_cmd(&pObj->Ctx, ST77916_MADCTL, &madctl, 1U);
  if (ret == ST77916_OK)
  {
    pObj->Orientation = Orientation;
  }

  return (ret == ST77916_OK) ? ST77916_OK : ST77916_ERROR;
}

/**
  * @brief  Get the display orientation.
  * @param  pObj Pointer to component object.
  * @param  Orientation Current display orientation.
  * @retval Component status.
  */
int32_t ST77916_GetOrientation(ST77916_Object_t *pObj, uint32_t *Orientation)
{
  int32_t  ret = ST77916_OK;

  *Orientation = pObj->Orientation;

  return ret;
}

/**
  * @brief  Set cursor.
  * @param  pObj Pointer to component object.
  * @param  Xpos X position on LCD.
  * @param  Ypos Y position on LCD.
  * @retval Component status.
  */
int32_t ST77916_SetCursor(ST77916_Object_t *pObj, uint32_t Xpos, uint32_t Ypos)
{
  uint32_t x_size;
  uint32_t y_size;
  int32_t status = ST77916_OK;

  if (pObj == NULL)
  {
    return ST77916_ERROR;
  }

  status = ST77916_GetXSize(pObj, &x_size);

  if(status != ST77916_OK)
  {
    return ST77916_ERROR;
  }

  status = ST77916_GetYSize(pObj, &y_size);

  if(status != ST77916_OK)
  {
    return ST77916_ERROR;
  }

  if (Xpos >= x_size)
  {
    Xpos = x_size - 1U;
  }
  if (Ypos >= y_size)
  {
    Ypos = y_size - 1U;
  }

  return ST77916_SetAddressWindow(pObj, Xpos, Ypos, x_size - 1U, y_size - 1U);
}

/**
  * @brief  Set an exact rectangular address window.
  * @param  pObj Pointer to component object.
  * @param  XStart Horizontal start coordinate.
  * @param  YStart Vertical start coordinate.
  * @param  XEnd Horizontal end coordinate.
  * @param  YEnd Vertical end coordinate.
  * @retval Component status.
  */
static int32_t ST77916_SetAddressWindow(ST77916_Object_t *pObj, uint32_t XStart, uint32_t YStart,
                                        uint32_t XEnd, uint32_t YEnd)
{
  int32_t ret = ST77916_OK;
  uint8_t pData[4];
  uint32_t x_size;
  uint32_t y_size;
  int32_t status = ST77916_OK;

  if (pObj == NULL)
  {
    return ST77916_ERROR;
  }

  status = ST77916_GetXSize(pObj, &x_size);

  if(status != ST77916_OK)
  {
    return ST77916_ERROR;
  }

  status = ST77916_GetYSize(pObj, &y_size);

  if(status != ST77916_OK)
  {
    return ST77916_ERROR;
  }

  if ((XStart >= x_size) || (YStart >= y_size) || (XEnd >= x_size) || (YEnd >= y_size)
      || (XStart > XEnd) || (YStart > YEnd))
  {
    return ST77916_ERROR;
  }

  pData[0] = (uint8_t)(YStart >> 8);
  pData[1] = (uint8_t)(YStart & 0xFFU);
  pData[2] = (uint8_t)(YEnd >> 8);
  pData[3] = (uint8_t)(YEnd & 0xFFU);
  ret += st77916_write_cmd(&pObj->Ctx, ST77916_ROW_ADDRESS, pData, 4U);

  pData[0] = (uint8_t)(XStart >> 8);
  pData[1] = (uint8_t)(XStart & 0xFFU);
  pData[2] = (uint8_t)(XEnd >> 8);
  pData[3] = (uint8_t)(XEnd & 0xFFU);
  ret += st77916_write_cmd(&pObj->Ctx, ST77916_COLUMN_ADDRESS, pData, 4U);

  return (ret == ST77916_OK) ? ST77916_OK : ST77916_ERROR;
}

/**
  * @brief  Display a bitmap picture.
  * @param  pObj Pointer to component object.
  * @param  Xpos X position on LCD.
  * @param  Ypos Y position on LCD.
  * @param  pBmp Pointer to bitmap.
  * @retval Component status.
  */
int32_t ST77916_DrawBitmap(ST77916_Object_t *pObj, uint32_t Xpos, uint32_t Ypos, uint8_t *pBmp)
{
  int32_t   ret = ST77916_OK;
  uint32_t  index;
  uint32_t  width;
  int32_t   heightSigned;
  uint32_t  height;
  uint16_t  bpp;
  uint32_t  compression;
  uint32_t  rowSize;
  uint32_t  row;
  uint32_t  col;
  uint32_t  drawWidth;
  uint32_t  drawHeight;
  uint32_t  lcdY;
  uint8_t  *pRow;

  if ((pObj == NULL) || (pBmp == NULL))
  {
    return ST77916_ERROR;
  }

  /* Check BMP signature: 'B' 'M' */
  if ((pBmp[ST77916_BMP_SIGNATURE_OFFSET_0] != ST77916_BMP_SIGNATURE_CHAR_B) ||
      (pBmp[ST77916_BMP_SIGNATURE_OFFSET_1] != ST77916_BMP_SIGNATURE_CHAR_M))
  {
    return ST77916_ERROR;
  }

  /* Pixel array offset */
  index = ((uint32_t)pBmp[ST77916_BMP_PIXEL_DATA_OFFSET_FIELD]) |
          ((uint32_t)pBmp[ST77916_BMP_PIXEL_DATA_OFFSET_FIELD + 1U] << 8) |
          ((uint32_t)pBmp[ST77916_BMP_PIXEL_DATA_OFFSET_FIELD + 2U] << 16) |
          ((uint32_t)pBmp[ST77916_BMP_PIXEL_DATA_OFFSET_FIELD + 3U] << 24);

  /* Width */
  width = ((uint32_t)pBmp[ST77916_BMP_WIDTH_OFFSET]) |
          ((uint32_t)pBmp[ST77916_BMP_WIDTH_OFFSET + 1U] << 8) |
          ((uint32_t)pBmp[ST77916_BMP_WIDTH_OFFSET + 2U] << 16) |
          ((uint32_t)pBmp[ST77916_BMP_WIDTH_OFFSET + 3U] << 24);

  /* Signed height: positive = bottom-up, negative = top-down */
  heightSigned = (int32_t)(((uint32_t)pBmp[ST77916_BMP_HEIGHT_OFFSET]) |
                           ((uint32_t)pBmp[ST77916_BMP_HEIGHT_OFFSET + 1U] << 8) |
                           ((uint32_t)pBmp[ST77916_BMP_HEIGHT_OFFSET + 2U] << 16) |
                           ((uint32_t)pBmp[ST77916_BMP_HEIGHT_OFFSET + 3U] << 24));

  height = (heightSigned < 0) ? (uint32_t)(-heightSigned) : (uint32_t)heightSigned;

  /* Bits per pixel */
  bpp = (uint16_t)(((uint16_t)pBmp[ST77916_BMP_BPP_OFFSET]) |
                   ((uint16_t)pBmp[ST77916_BMP_BPP_OFFSET + 1U] << 8));

  /* Compression method: require BI_RGB (0) for 24bpp, and accept 0 for raw 16bpp */
  compression = ((uint32_t)pBmp[ST77916_BMP_COMPRESSION_OFFSET]) |
                ((uint32_t)pBmp[ST77916_BMP_COMPRESSION_OFFSET + 1U] << 8) |
                ((uint32_t)pBmp[ST77916_BMP_COMPRESSION_OFFSET + 2U] << 16) |
                ((uint32_t)pBmp[ST77916_BMP_COMPRESSION_OFFSET + 3U] << 24);

  if (!((bpp == ST77916_BMP_BPP_16) || (bpp == ST77916_BMP_BPP_24)))
  {
    return ST77916_ERROR;
  }

  if (compression != ST77916_BMP_COMPRESSION_RGB)
  {
    return ST77916_ERROR;
  }

  if ((width == 0U) || (height == 0U))
  {
    return ST77916_ERROR;
  }

  if ((Xpos >= ST77916_SIZE_X) || (Ypos >= ST77916_SIZE_Y))
  {
    return ST77916_ERROR;
  }

  drawWidth  = width;
  drawHeight = height;

  if ((Xpos + drawWidth) > ST77916_SIZE_X)
  {
    drawWidth = ST77916_SIZE_X - Xpos;
  }

  if ((Ypos + drawHeight) > ST77916_SIZE_Y)
  {
    drawHeight = ST77916_SIZE_Y - Ypos;
  }

  if ((drawWidth == 0U) || (drawHeight == 0U) || (drawWidth > ST77916_LINE_BUFFER_MAX_PIXELS))
  {
    return ST77916_ERROR;
  }

  /* Each BMP row is padded to 4-byte boundary */
  if (bpp == ST77916_BMP_BPP_16)
  {
    rowSize = ((width * ST77916_BMP_BYTES_PER_PIXEL_16BPP) + ST77916_BMP_ROW_PADDING_MASK) &
                (~ST77916_BMP_ROW_PADDING_MASK);
  }
  else
  {
    rowSize = ((width * ST77916_BMP_BYTES_PER_PIXEL_24BPP) + ST77916_BMP_ROW_PADDING_MASK) &
                (~ST77916_BMP_ROW_PADDING_MASK);
  }

  for (row = 0U; row < drawHeight; row++)
  {
    lcdY = Ypos + row;

    /* Select source row depending on BMP storage direction */
    if (heightSigned > 0)
    {
      /* bottom-up BMP */
      pRow = &pBmp[index + ((height - 1U - row) * rowSize)];
    }
    else
    {
      /* top-down BMP */
      pRow = &pBmp[index + (row * rowSize)];
    }

    if (bpp == ST77916_BMP_BPP_16)
    {
      /*
       * Assume BMP payload already stores RGB565 little-endian:
       *   byte0 = low
       *   byte1 = high
       * Convert to bus order expected by this driver:
       *   [high][low]
       */
      for (col = 0U; col < drawWidth; col++)
      {
        uint8_t lo = pRow[ST77916_BMP_BYTES_PER_PIXEL_16BPP * col];
        uint8_t hi = pRow[(ST77916_BMP_BYTES_PER_PIXEL_16BPP * col) + 1U];

        ST77916_LineBuffer[ST77916_BMP_BYTES_PER_PIXEL_16BPP * col] = hi;
        ST77916_LineBuffer[(ST77916_BMP_BYTES_PER_PIXEL_16BPP * col) + 1U] = lo;
      }
    }
    else /* 24bpp */
    {
      /*
       * BMP 24bpp pixel order is B, G, R.
       * Convert BGR888 -> RGB565
       */
      for (col = 0U; col < drawWidth; col++)
      {
        uint8_t blue = pRow[ST77916_BMP_BYTES_PER_PIXEL_24BPP * col];
        uint8_t green = pRow[(ST77916_BMP_BYTES_PER_PIXEL_24BPP * col) + 1U];
        uint8_t red = pRow[(ST77916_BMP_BYTES_PER_PIXEL_24BPP * col) + 2U];
        uint16_t rgb565;

        rgb565 = (uint16_t)((((uint16_t)(red & 0xF8U)) << 8) |
                            (((uint16_t)(green & 0xFCU)) << 3) |
                            (((uint16_t)(blue & 0xF8U)) >> 3));

        ST77916_LineBuffer[ST77916_RGB565_BYTES_PER_PIXEL * col] = (uint8_t)(rgb565 >> 8);
        ST77916_LineBuffer[(ST77916_RGB565_BYTES_PER_PIXEL * col) + 1U] = (uint8_t)(rgb565 & 0xFFU);
      }
    }

    /* Set current row cursor/window */
    ret += ST77916_SetCursor(pObj, Xpos, lcdY);

    /* Send row in RGB565 */
    ret += st77916_write_cmd(&pObj->Ctx, ST77916_RAMWR, ST77916_LineBuffer, ST77916_RGB565_BYTES_PER_PIXEL);
    if (drawWidth > 1U)
    {
      ret += st77916_write_cmd(&pObj->Ctx, ST77916_RAMWRC, &ST77916_LineBuffer[ST77916_RGB565_BYTES_PER_PIXEL],
	                           (drawWidth * ST77916_RGB565_BYTES_PER_PIXEL) - ST77916_RGB565_BYTES_PER_PIXEL);
    }
  }

  return (ret == ST77916_OK) ? ST77916_OK : ST77916_ERROR;
}

/**
  * @brief  Fill rectangle with RGB buffer.
  * @param  pObj Pointer to component object.
  * @param  Xpos X position on LCD.
  * @param  Ypos Y position on LCD.
  * @param  pData Pointer on RGB pixels buffer.
  * @param  Width Width of the rectangle.
  * @param  Height Height of the rectangle.
  * @retval Component status.
  */
int32_t ST77916_FillRGBRect(ST77916_Object_t *pObj, uint32_t Xpos, uint32_t Ypos, uint8_t *pData, uint32_t Width,
                            uint32_t Height)
{
  int32_t  ret = ST77916_OK;
  uint8_t *pTmp;
  uint32_t i;
  uint32_t j;
  uint32_t max_width;

  if ((pObj == NULL) || (pData == NULL) || (Width == 0U) || (Height == 0U))
  {
    return ST77916_ERROR;
  }

  if ((pObj->Orientation == ST77916_ORIENTATION_PORTRAIT)
      || (pObj->Orientation == ST77916_ORIENTATION_PORTRAIT_ROT180))
  {
    max_width = ST77916_SIZE_X;
  }
  else
  {
    max_width = ST77916_SIZE_Y;
  }

  if (Width > max_width)
  {
    return ST77916_ERROR;
  }

  pTmp = pData;

  for (i = 0U; i < Height; i++)
  {
    ret += ST77916_SetCursor(pObj, Xpos, Ypos + i);

    for (j = 0U; j < Width; j++)
    {
      ST77916_LineBuffer[(2U * j) + 1U] = *pTmp;
      pTmp++;
      ST77916_LineBuffer[2U * j] = *pTmp;
      pTmp++;
    }

    ret += st77916_write_cmd(&pObj->Ctx, ST77916_RAMWR, ST77916_LineBuffer, 2U);
    if (Width > 1U)
    {
      ret += st77916_write_cmd(&pObj->Ctx, ST77916_RAMWRC, ST77916_LineBuffer + 2, (Width * 2U) - 2U);
    }
  }

  return (ret == ST77916_OK) ? ST77916_OK : ST77916_ERROR;
}

/**
  * @brief  Display a horizontal line.
  * @param  pObj Pointer to component object.
  * @param  Xpos X position on LCD.
  * @param  Ypos Y position on LCD.
  * @param  Length Length of the line.
  * @param  Color  Color of the line.
  * @retval Component status.
  */
int32_t ST77916_DrawHLine(ST77916_Object_t *pObj, uint32_t Xpos, uint32_t Ypos, uint32_t Length, uint32_t Color)
{
  int32_t  ret = ST77916_OK;
  uint32_t x_size;
  uint32_t y_size;
  uint32_t remaining;
  uint32_t chunk;
  uint32_t i;
  int32_t status = ST77916_OK;

  if (pObj == NULL)
  {
    return ST77916_ERROR;
  }

  status = ST77916_GetXSize(pObj, &x_size);

  if(status != ST77916_OK)
  {
    return ST77916_ERROR;
  }

  status = ST77916_GetYSize(pObj, &y_size);

  if(status != ST77916_OK)
  {
    return ST77916_ERROR;
  }

  if ((Length == 0U) || (Xpos >= x_size) || (Ypos >= y_size) || (Length > (x_size - Xpos)))
  {
    return ST77916_ERROR;
  }

  ret = ST77916_SetAddressWindow(pObj, Xpos, Ypos, Xpos + Length - 1U, Ypos);
  remaining = Length;
  while ((ret == ST77916_OK) && (remaining != 0U))
  {
    chunk = (remaining > ST77916_LINE_BUFFER_MAX_PIXELS) ? ST77916_LINE_BUFFER_MAX_PIXELS : remaining;
    for (i = 0U; i < chunk; i++)
    {
      ST77916_LineBuffer[2U * i] = (uint8_t)(Color >> 8);
      ST77916_LineBuffer[(2U * i) + 1U] = (uint8_t)Color;
    }
    ret += st77916_write_cmd(&pObj->Ctx, (remaining == Length) ? ST77916_RAMWR : ST77916_RAMWRC,
                             ST77916_LineBuffer, chunk * ST77916_RGB565_BYTES_PER_PIXEL);
    remaining -= chunk;
  }

  return (ret == ST77916_OK) ? ST77916_OK : ST77916_ERROR;
}

/**
  * @brief  Display a vertical line.
  * @param  pObj Pointer to component object.
  * @param  Xpos X position on LCD.
  * @param  Ypos Y position on LCD.
  * @param  Length Length of the line.
  * @param  Color  Color of the line.
  * @retval Component status.
  */
int32_t ST77916_DrawVLine(ST77916_Object_t *pObj, uint32_t Xpos, uint32_t Ypos, uint32_t Length, uint32_t Color)
{
  int32_t  ret = ST77916_OK;
  uint32_t remaining;
  uint32_t chunk;
  uint32_t i;
  uint32_t x_size;
  uint32_t y_size;
  int32_t status = ST77916_OK;

  if (pObj == NULL)
  {
    return ST77916_ERROR;
  }

  status = ST77916_GetXSize(pObj, &x_size);

  if(status != ST77916_OK)
  {
    return ST77916_ERROR;
  }

  status = ST77916_GetYSize(pObj, &y_size);

  if(status != ST77916_OK)
  {
    return ST77916_ERROR;
  }

  if ((Length == 0U) || (Xpos >= x_size) || (Ypos >= y_size) || (Length > (y_size - Ypos)))
  {
    return ST77916_ERROR;
  }

  ret = ST77916_SetAddressWindow(pObj, Xpos, Ypos, Xpos, Ypos + Length - 1U);
  remaining = Length;
  while ((ret == ST77916_OK) && (remaining != 0U))
  {
    chunk = 1U;
    for (i = 0U; i < chunk; i++)
    {
      ST77916_LineBuffer[2U * i] = (uint8_t)(Color >> 8);
      ST77916_LineBuffer[(2U * i) + 1U] = (uint8_t)Color;
    }
    ret += st77916_write_cmd(&pObj->Ctx, (remaining == Length) ? ST77916_RAMWR : ST77916_RAMWRC,
                             ST77916_LineBuffer, chunk * 2U);
    remaining -= chunk;
  }

  return (ret == ST77916_OK) ? ST77916_OK : ST77916_ERROR;
}

/**
  * @brief  Fill rectangle.
  * @param  pObj Pointer to component object.
  * @param  Xpos X position on LCD.
  * @param  Ypos Y position on LCD.
  * @param  Width Width of the rectangle.
  * @param  Height Height of the rectangle.
  * @param  Color  Color of the rectangle.
  * @retval Component status.
  */
int32_t ST77916_FillRect(ST77916_Object_t *pObj, uint32_t Xpos, uint32_t Ypos, uint32_t Width, uint32_t Height,
                         uint32_t Color)
{
  int32_t  ret = ST77916_OK;
  uint32_t remaining;
  uint32_t chunk;
  uint32_t i;
  uint32_t x_size;
  uint32_t y_size;
  int32_t status = ST77916_OK;

  if (pObj == NULL)
  {
    return ST77916_ERROR;
  }

  status = ST77916_GetXSize(pObj, &x_size);

  if(status != ST77916_OK)
  {
    return ST77916_ERROR;
  }

  status = ST77916_GetYSize(pObj, &y_size);

  if(status != ST77916_OK)
  {
    return ST77916_ERROR;
  }

  if ((Width == 0U) || (Height == 0U) || (Xpos >= x_size) || (Ypos >= y_size)
      || (Width > (x_size - Xpos)) || (Height > (y_size - Ypos)))
  {
    return ST77916_ERROR;
  }

  ret = ST77916_SetAddressWindow(pObj, Xpos, Ypos, Xpos + Width - 1U, Ypos + Height - 1U);
  remaining = Width * Height;
  while ((ret == ST77916_OK) && (remaining != 0U))
  {
    chunk = (remaining > Width) ? Width : remaining;
    for (i = 0U; i < chunk; i++)
    {
      ST77916_LineBuffer[2U * i] = (uint8_t)(Color >> 8);
      ST77916_LineBuffer[(2U * i) + 1U] = (uint8_t)Color;
    }
    ret += st77916_write_cmd(&pObj->Ctx, (remaining == (Width * Height)) ? ST77916_RAMWR : ST77916_RAMWRC,
                             ST77916_LineBuffer, chunk * 2U);
    remaining -= chunk;
  }

  return (ret == ST77916_OK) ? ST77916_OK : ST77916_ERROR;
}

/**
  * @brief  Get pixel.
  * @param  pObj Pointer to component object.
  * @param  Xpos X position on LCD.
  * @param  Ypos Y position on LCD.
  * @param  Color Color of the pixel.
  * @retval Component status.
  */
int32_t ST77916_GetPixel(ST77916_Object_t *pObj, uint32_t Xpos, uint32_t Ypos, uint32_t *Color)
{
  int32_t  ret = ST77916_OK;
  uint8_t  pData[6];

  /* Set Cursor */
  ret += ST77916_SetCursor(pObj, Xpos, Ypos);

  /* Set color in RGB565 format */
  *Color = ((((uint32_t)pData[3] << 8) & 0xF800U) |
            (((uint32_t)pData[2] << 3) & 0x07E0U) |
            (((uint32_t)pData[5] >> 3) & 0x001FU));

  if (ret != ST77916_OK)
  {
    ret = ST77916_ERROR;
  }

  return ret;
}

/**
  * @brief  Set pixel.
  * @param  pObj Pointer to component object.
  * @param  Xpos X position on LCD.
  * @param  Ypos Y position on LCD.
  * @param  Color Color of the pixel.
  * @retval Component status.
  */
int32_t ST77916_SetPixel(ST77916_Object_t *pObj, uint32_t Xpos, uint32_t Ypos, uint32_t Color)
{
  int32_t  ret = ST77916_OK;
  uint8_t  buffer[2];

  /* Set Cursor */
  ret += ST77916_SetCursor(pObj, Xpos, Ypos);

  /* write pixel */
  buffer[0] = (Color >> 8) & 0xFF;
  buffer[1] = (Color) & 0xFF;
  ret += st77916_write_cmd(&pObj->Ctx, ST77916_RAMWR, buffer, 2);

  if (ret != ST77916_OK)
  {
    ret = ST77916_ERROR;
  }

  return ret;
}

/**
  * @brief  Get X size.
  * @param  pObj Pointer to component object.
  * @param  Xsize X size of LCD.
  * @retval Component status.
  */
int32_t ST77916_GetXSize(ST77916_Object_t *pObj, uint32_t *Xsize)
{
  if ((pObj == NULL) || (Xsize == NULL))
  {
    return ST77916_ERROR;
  }

  if ((pObj->Orientation == ST77916_ORIENTATION_PORTRAIT) ||
      (pObj->Orientation == ST77916_ORIENTATION_PORTRAIT_ROT180))
  {
    *Xsize = ST77916_SIZE_X;
  }
  else
  {
    *Xsize = ST77916_SIZE_Y;
  }

  return ST77916_OK;
}

/**
  * @brief  Get Y size.
  * @param  pObj Pointer to component object.
  * @param  Ysize Y size of LCD.
  * @retval Component status.
  */
int32_t ST77916_GetYSize(ST77916_Object_t *pObj, uint32_t *Ysize)
{
  if ((pObj == NULL) || (Ysize == NULL))
  {
    return ST77916_ERROR;
  }

  if ((pObj->Orientation == ST77916_ORIENTATION_PORTRAIT) ||
      (pObj->Orientation == ST77916_ORIENTATION_PORTRAIT_ROT180))
  {
    *Ysize = ST77916_SIZE_Y;
  }
  else
  {
    *Ysize = ST77916_SIZE_X;
  }

  return ST77916_OK;
}
/**
  * @}
  */

/** @defgroup ST77916_Private_Functions ST77916 Private Functions
  * @{
  */
/**
  * @brief  Read register wrapped function.
  * @param  handle  Component object handle.
  * @param  Cmd     The target Command to read.
  * @param  pData   The target register value to be red.
  * @param  Length  Buffer size to be red.
  * @retval error status.
  */
static int32_t ST77916_ReadCmdWrap(void *handle, uint8_t Cmd, uint8_t *pData, uint32_t Length)
{
  ST77916_Object_t *pObj = (ST77916_Object_t *)handle;

  return pObj->IO.ReadCmd(pObj->IO.Address, Cmd, pData, Length);
}

/**
  * @brief  Write register wrapped function.
  * @param  handle Component object handle.
  * @param  Cmd    The target Command to write.
  * @param  pData  The target register value to be written.
  * @param  Length Buffer size to be written.
  * @retval error status.
  */
static int32_t ST77916_WriteCmdWrap(void *handle, uint8_t Cmd, uint8_t *pData, uint32_t Length)
{
  ST77916_Object_t *pObj = (ST77916_Object_t *)handle;

  return pObj->IO.WriteCmd(pObj->IO.Address, Cmd, pData, Length);
}

/**
  * @brief  ST77916 delay
  * @param  Delay  Delay in ms
  * @retval Component error status
  */
static void ST77916_Delay(ST77916_Object_t *pObj, uint32_t Delay)
{
  uint32_t tickstart;
  tickstart = pObj->IO.GetTick();
  while ((pObj->IO.GetTick() - tickstart) < Delay)
  {
  }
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
