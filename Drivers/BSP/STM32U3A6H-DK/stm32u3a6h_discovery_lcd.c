/* HwB update: add BSP_LCD2_SetBrightness(), TIMx_PWM_Init(), TIMx_PWM_DeInit() */
/**
  ******************************************************************************
  * @file    stm32u3a6h_discovery_lcd.c
  * @author  MCD Application Team
  * @brief   This file includes the driver for Liquid Crystal Display (LCD) module
  *          mounted on STM32U3A6H-DK board(MB2433).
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
  @verbatim
  1. How To use this driver:
  --------------------------
     - This driver is used to drive indirectly an LCD TFT.
     - This driver supports the ST77916 LCD mounted
     - The ST77916 component driver MUST be included with this driver.

  2. Driver description:
  ----------------------
    + Initialization steps:
       o Initialize the LCD using the BSP_LCD2_Init() function. You can select
         display orientation with "Orientation" parameter (portrait, landscape,
         portrait with 180 degrees rotation or landscape with 180 degrees
         rotation).
       o Call BSP_LCD2_GetXSize() and BSP_LCD2_GetYSize() to get respectively
         width and height in pixels of LCD in the current orientation.
       o Call BSP_LCD2_SetBrightness() and BSP_LCD2_GetBrightness() to
         respectively set and get LCD brightness.
       o Call BSP_LCD2_SetActiveLayer() to select the current active layer.
       o Call BSP_LCD2_GetFormat() to get LCD pixel format supported.

    + Display on LCD:
       o Call BSP_LCD2_DisplayOn() and BSP_LCD2_DisplayOff() to respectively
         switch on and switch off the LCD display.
       o Call BSP_LCD2_WritePixel() and BSP_LCD2_ReadPixel() to respectively write
         and read a pixel.
       o Call BSP_LCD2_DrawHLine() to draw a horizontal line.
       o Call BSP_LCD2_DrawVLine() to draw a vertical line.
       o Call BSP_LCD2_DrawBitmap() to draw a bitmap.
       o Call BSP_LCD2_FillRect() to draw a rectangle.
       o Call BSP_LCD2_FillRGBRect() to draw a rectangle with RGB buffer.

    + De-initialization steps:
       o De-initialize the LCD using the BSP_LCD2_DeInit() function.

  @endverbatim
  ******************************************************************************
  */

/* Includes ------------------------------------------------------------------*/
#include "stm32u3a6h_discovery_lcd.h"
#include "stm32u3xx_hal_sram.h"
#include "stm32u3xx_ll_fmc.h"
/* #include "stm32u3a6h_discovery_io.h" */

/** @addtogroup BSP
  * @{
  */

/** @addtogroup STM32U3A6H_DK
  * @{
  */

/** @defgroup STM32U3A6H_DK_LCD STM32U3A6H-DK TFT LCD
  * @{
  */

/** @defgroup STM32U3A6H_DK_LCD_Private_Defines LCD Private Defines
  * @{
  */
#define LCD_CS_AT_PG9
/* #define LCD_CS_GPIO_MODE */

#if defined(LCD_CS_GPIO_MODE)
#define LCD_CS_GPIO_PORT            GPIOF
#define LCD_CS_GPIO_PIN             GPIO_PIN_12
#endif /* defined(LCD_CS_GPIO_MODE) */

#if defined(BOARD_HAS_LCD_BACKLIGHT_CONTROL)
#define LCD_BACKLIGHT_GPIO_PORT           GPIOE
#define LCD_BACKLIGHT_GPIO_PIN            GPIO_PIN_11
#define LCD_BACKLIGHT_GPIO_CLOCK_ENABLE() __HAL_RCC_GPIOE_CLK_ENABLE()
#endif /* defined(BOARD_HAS_LCD_BACKLIGHT_CONTROL) */

#if defined(LCD_CS_AT_PG9)
#define LCD_COMMAND_ADDR    FMC_BANK1_2
#define LCD_DATA_ADDR       (FMC_BANK1_2 | 0x00000001UL)
#else
#define LCD_COMMAND_ADDR    FMC_BANK1_4
#define LCD_DATA_ADDR       (FMC_BANK1_4 | 0x00000001UL)
#endif /* defined(LCD_CS_AT_PG9) */

#define LCD_FMC_ADDRESS   1U
/**
  * @}
  */

/** @defgroup STM32U3A6H_DK_LCD_Private_Variables LCD Private Variables
  * @{
  */
#if (USE_HAL_SRAM_REGISTER_CALLBACKS > 0)
static uint32_t Lcd_IsSramMspCbValid[LCD_INSTANCES_NBR] = {0};
#endif /* USE_HAL_SRAM_REGISTER_CALLBACKS */
static uint32_t Lcd_Brightness[LCD_INSTANCES_NBR] = {100U};
/**
  * @}
  */

/** @addtogroup STM32U3A6H_DK_LCD_Exported_Variables
  * @{
  */
SRAM_HandleTypeDef hlcd_sram[LCD_INSTANCES_NBR] = {0};

void      *Lcd_CompObj[LCD_INSTANCES_NBR] = {NULL};
LCD_Drv_t *Lcd_Drv[LCD_INSTANCES_NBR] = {NULL};
/**
  * @}
  */

/** @defgroup STM32U3A6H_DK_LCD_Private_FunctionPrototypes LCD Private Function Prototypes
  * @{
  */
static int32_t ST77916_Probe(uint32_t Orientation);
static int32_t ST77916_PowerUp(void);
static int32_t ST77916_PowerDown(void);

static int32_t LCD_FMC_Init(void);
static int32_t LCD_FMC_DeInit(void);
static int32_t LCD_FMC_WriteCmd8(uint16_t DevAddr, uint8_t Cmd, uint8_t *pData, uint32_t Length);
static int32_t LCD_FMC_ReadCmd8(uint16_t DevAddr, uint8_t Cmd, uint8_t *pData, uint32_t Length);
static int32_t LCD_FMC_GetTick(void);
/* Weak, externally-overridable FMC BANK init (user may provide their own) */
HAL_StatusTypeDef MX_FMC_BANK_Init(SRAM_HandleTypeDef *hSram);
static void    FMC_MspInit(const SRAM_HandleTypeDef *hSram);
static void    FMC_MspDeInit(const SRAM_HandleTypeDef *hSram);
/**
  * @}
  */

/** @defgroup STM32U3A6H_DK_LCD_Private_TypesDefinitions LCD Private TypesDefinitions
  * @{
  */
const LCD_UTILS_Drv_t LCD_Driver =
{
  BSP_LCD2_DrawBitmap,
  BSP_LCD2_FillRGBRect,
  BSP_LCD2_DrawHLine,
  BSP_LCD2_DrawVLine,
  BSP_LCD2_FillRect,
  BSP_LCD2_ReadPixel,
  BSP_LCD2_WritePixel,
  BSP_LCD2_GetXSize,
  BSP_LCD2_GetYSize,
  BSP_LCD2_SetActiveLayer,
  BSP_LCD2_GetPixelFormat
};

/**
  * @}
  */

/** @addtogroup STM32U3A6H_DK_LCD_Exported_Functions
  * @{
  */
/**
   * @brief  Initialize the LCD.
   * @param  Instance LCD Instance.
   * @param  Orientation LCD_ORIENTATION_PORTRAIT, LCD_ORIENTATION_LANDSCAPE,
   *                     LCD_ORIENTATION_PORTRAIT_ROT180 or LCD_ORIENTATION_LANDSCAPE_ROT180.
  * @retval BSP status.
  */
int32_t BSP_LCD2_Init(uint32_t Instance, uint32_t Orientation)
{
  int32_t status = BSP_ERROR_NONE;

  if ((Instance >= LCD_INSTANCES_NBR) || (Orientation > LCD_ORIENTATION_LANDSCAPE_ROT180))
  {
    status = BSP_ERROR_WRONG_PARAM;
  }
  else
  {
    /* Power up LCD */
    if (ST77916_PowerUp() != BSP_ERROR_NONE)
    {
      status = BSP_ERROR_COMPONENT_FAILURE;
    }
    else
    {
      /* Probe the LCD driver */
      if (ST77916_Probe(Orientation) != BSP_ERROR_NONE)
      {
        status = BSP_ERROR_COMPONENT_FAILURE;
      }
    }
  }

  return status;
}

/**
   * @brief  De-Initialize the LCD.
   * @param  Instance LCD Instance.
  * @retval BSP status.
  */
int32_t BSP_LCD2_DeInit(uint32_t Instance)
{
  int32_t status = BSP_ERROR_NONE;

  if (Instance >= LCD_INSTANCES_NBR)
  {
    status = BSP_ERROR_WRONG_PARAM;
  }
  else
  {
    /* De-Init the LCD driver */
    if (Lcd_Drv[Instance]->DeInit(Lcd_CompObj[Instance]) < 0)
    {
      status = BSP_ERROR_COMPONENT_FAILURE;
    }
    /* Power down LCD */
    if (ST77916_PowerDown() != BSP_ERROR_NONE)
    {
      status = BSP_ERROR_COMPONENT_FAILURE;
    }
  }

  return status;
}

/**
  * @brief  Read the LCD identifier.
  * @param  Instance LCD instance.
  * @param  id Pointer to the LCD identifier output.
  * @retval BSP status.
  */
int32_t BSP_LCD2_ReadID(uint32_t Instance, uint32_t *id)
{
  int32_t status = BSP_ERROR_NONE;
  uint8_t tmp[4];

  if (Instance >= LCD_INSTANCES_NBR)
  {
    status = BSP_ERROR_WRONG_PARAM;
  }
  else
  {
    /* if (ST77916_ReadID(&ST77916Obj, id) != ST77916_OK) */
    if (LCD_FMC_ReadCmd8(LCD_FMC_ADDRESS, ST77916_RDDID, tmp, 4) != BSP_ERROR_NONE)
    {
      status = BSP_ERROR_COMPONENT_FAILURE;
    }
    /* LCD_FMC_ReadCmd8(uint16_t DevAddr, uint8_t Cmd, uint8_t *pData, uint32_t Length) */
    *id = ((uint32_t)tmp[1] << 16U) | \
          ((uint32_t)tmp[2] << 8U) | \
          ((uint32_t)tmp[3] << 0U);
  }

  return status;
}

#define LCD_SIZE    (360U * 390U)

/**
  * @brief  Clear the LCD display.
  * @param  Instance LCD instance.
  * @param  Color RGB565 color used to clear the display.
  * @retval BSP status.
  */
int32_t BSP_LCD2_DisplayClear(uint32_t Instance, uint32_t Color)
{
  int32_t status = BSP_ERROR_NONE;
  uint8_t  pData[2];
  uint32_t i;

  if (Instance >= LCD_INSTANCES_NBR)
  {
    status = BSP_ERROR_WRONG_PARAM;
  }
  else
  {
    /* SetCursor: 0,0 */
    if (Lcd_Drv[Instance]->SetCursor(Lcd_CompObj[Instance], 0, 0) < 0)
    {
      status = BSP_ERROR_COMPONENT_FAILURE;
    }
    pData[0] = (uint8_t)((Color >> 8) & 0xFFU);
    pData[1] = (uint8_t)(Color & 0xFFU);
    for (i = 0; i < LCD_SIZE; i++)
    {
      if (i == 0)
      {
        LCD_FMC_WriteCmd8(LCD_FMC_ADDRESS, ST77916_RAMWR, pData, 2);
      }
      else
        LCD_FMC_WriteCmd8(LCD_FMC_ADDRESS, ST77916_RAMWRC, pData, 2);
    }
  }

  return status;
}

/**
  * @brief  Set the display on.
  * @param  Instance LCD Instance.
  * @retval BSP status.
  */
int32_t BSP_LCD2_DisplayOn(uint32_t Instance)
{
  int32_t status = BSP_ERROR_NONE;

  if (Instance >= LCD_INSTANCES_NBR)
  {
    status = BSP_ERROR_WRONG_PARAM;
  }
  else
  {
    /* Set the display on */
    if (Lcd_Drv[Instance]->DisplayOn(Lcd_CompObj[Instance]) < 0)
    {
      status = BSP_ERROR_COMPONENT_FAILURE;
    }
    else
    {
#if defined(BOARD_HAS_LCD_BACKLIGHT_CONTROL)
      /* Expose the panel only after its controller has been initialized. */
      HAL_GPIO_WritePin(LCD_BACKLIGHT_GPIO_PORT, LCD_BACKLIGHT_GPIO_PIN, GPIO_PIN_RESET);
#endif /* defined(BOARD_HAS_LCD_BACKLIGHT_CONTROL) */
    }
  }

  return status;
}

/**
   * @brief  Set the display off.
   * @param  Instance LCD Instance.
  * @retval BSP status.
  */
int32_t BSP_LCD2_DisplayOff(uint32_t Instance)
{
  int32_t status = BSP_ERROR_NONE;

  if (Instance >= LCD_INSTANCES_NBR)
  {
    status = BSP_ERROR_WRONG_PARAM;
  }
  else
  {
#if defined(BOARD_HAS_LCD_BACKLIGHT_CONTROL)
    /* Deactivate backlight */
    HAL_GPIO_WritePin(LCD_BACKLIGHT_GPIO_PORT, LCD_BACKLIGHT_GPIO_PIN, GPIO_PIN_SET);
#endif /* defined(BOARD_HAS_LCD_BACKLIGHT_CONTROL) */

    /* Set the display off */
    if (Lcd_Drv[Instance]->DisplayOff(Lcd_CompObj[Instance]) < 0)
    {
      status = BSP_ERROR_COMPONENT_FAILURE;
    }
  }

  return status;
}

#if defined(BOARD_HAS_LCD_BACKLIGHT_CONTROL)
/* Keep the TFT visually blank while the MCU cannot update the display
   framebuffer, such as during Standby and early wake-up. */
void BSP_LCD2_ForceBacklightOff(void)
{
  GPIO_InitTypeDef GPIO_InitStruct;

  LCD_BACKLIGHT_GPIO_CLOCK_ENABLE();
  GPIO_InitStruct.Mode      = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull      = GPIO_PULLUP;
  GPIO_InitStruct.Speed     = GPIO_SPEED_FREQ_MEDIUM;
  GPIO_InitStruct.Pin       = LCD_BACKLIGHT_GPIO_PIN;
  HAL_GPIO_Init(LCD_BACKLIGHT_GPIO_PORT, &GPIO_InitStruct);
  HAL_GPIO_WritePin(LCD_BACKLIGHT_GPIO_PORT, LCD_BACKLIGHT_GPIO_PIN, GPIO_PIN_SET);
}
#endif /* defined(BOARD_HAS_LCD_BACKLIGHT_CONTROL) */

/**
   * @brief  Set the display brightness.
   * @param  Instance LCD Instance.
  * @param  Brightness [00: Min (black), 100 Max].
  * @retval BSP status.
  */
int32_t BSP_LCD2_SetBrightness(uint32_t Instance, uint32_t Brightness)
{
  int32_t status = BSP_ERROR_NONE;

  if ((Instance >= LCD_INSTANCES_NBR) || (Brightness > 100U))
  {
    status = BSP_ERROR_WRONG_PARAM;
  }
  else
  {
    if (Lcd_Drv[Instance]->SetBrightness(Lcd_CompObj[Instance], Brightness) < 0)
    {
      status = BSP_ERROR_COMPONENT_FAILURE;
    }
    else
    {
      Lcd_Brightness[Instance] = Brightness;
    }
  }

  return status;
}

/**
   * @brief  Get the display brightness.
   * @param  Instance LCD Instance.
  * @param  Brightness [00: Min (black), 100 Max].
  * @retval BSP status.
  */
int32_t BSP_LCD2_GetBrightness(const uint32_t Instance, uint32_t *Brightness)
{
  int32_t status = BSP_ERROR_NONE;

  if ((Instance >= LCD_INSTANCES_NBR) || (Brightness == NULL))
  {
    status = BSP_ERROR_WRONG_PARAM;
  }
  else
  {
    if (Lcd_Drv[Instance]->GetBrightness(Lcd_CompObj[Instance], Brightness) < 0)
    {
      /* Fallback to cached value if readback is not supported/reliable */
      *Brightness = Lcd_Brightness[Instance];
    }
    else
    {
      Lcd_Brightness[Instance] = *Brightness;
    }
  }

  return status;
}

/**
   * @brief  Get the LCD X size.
   * @param  Instance LCD Instance.
   * @param  Xsize LCD X size.
  * @retval BSP status.
  */
int32_t BSP_LCD2_GetXSize(const uint32_t Instance, uint32_t *Xsize)
{
  int32_t status = BSP_ERROR_NONE;

  if ((Instance >= LCD_INSTANCES_NBR) || (Xsize == NULL))
  {
    status = BSP_ERROR_WRONG_PARAM;
  }
  else
  {
    /* Get the display Xsize */
    if (Lcd_Drv[Instance]->GetXSize(Lcd_CompObj[Instance], Xsize) < 0)
    {
      status = BSP_ERROR_COMPONENT_FAILURE;
    }
  }

  return status;
}

/**
   * @brief  Get the LCD Y size.
   * @param  Instance LCD Instance.
   * @param  Ysize LCD Y size.
  * @retval BSP status.
  */
int32_t BSP_LCD2_GetYSize(uint32_t Instance, uint32_t *Ysize)
{
  int32_t status = BSP_ERROR_NONE;

  if ((Instance >= LCD_INSTANCES_NBR) || (Ysize == NULL))
  {
    status = BSP_ERROR_WRONG_PARAM;
  }
  else
  {
    /* Get the display Ysize */
    if (Lcd_Drv[Instance]->GetYSize(Lcd_CompObj[Instance], Ysize) < 0)
    {
      status = BSP_ERROR_COMPONENT_FAILURE;
    }
  }

  return status;
}

/**
   * @brief  Set the LCD active layer.
   * @param  Instance LCD Instance.
  * @param  LayerIndex Active layer index.
  * @retval BSP status.
  */
int32_t BSP_LCD2_SetActiveLayer(uint32_t Instance, uint32_t LayerIndex)
{
  int32_t status;

  if (Instance >= LCD_INSTANCES_NBR)
  {
    status = BSP_ERROR_WRONG_PARAM;
  }
  else
  {
    /* Nothing to do */
    UNUSED(LayerIndex);

    /* Feature not supported */
    status = BSP_ERROR_FEATURE_NOT_SUPPORTED;
  }

  return status;
}

/**
   * @brief  Draw a bitmap on LCD.
   * @param  Instance LCD Instance.
  * @param  Xpos X position.
  * @param  Ypos Y position.
  * @param  pBmp Pointer to bitmap.
  * @retval BSP status.
  */
int32_t BSP_LCD2_DrawBitmap(const uint32_t Instance, uint32_t Xpos, uint32_t Ypos, uint8_t *pBmp)
{
  int32_t status = BSP_ERROR_NONE;

  if (Instance >= LCD_INSTANCES_NBR)
  {
    status = BSP_ERROR_WRONG_PARAM;
  }
  else
  {
    /* Draw the bitmap on LCD */
    if (Lcd_Drv[Instance]->DrawBitmap(Lcd_CompObj[Instance], Xpos, Ypos, pBmp) < 0)
    {
      status = BSP_ERROR_COMPONENT_FAILURE;
    }
  }

  return status;
}

/**
   * @brief  Fill rectangle with RGB buffer.
   * @param  Instance LCD Instance.
   * @param  Xpos X position on LCD.
  * @param  Ypos Y position on LCD.
  * @param  pData Pointer on RGB pixels buffer.
  * @param  Width Width of the rectangle.
  * @param  Height Height of the rectangle.
  * @retval BSP status.
  */
int32_t BSP_LCD2_FillRGBRect(const uint32_t Instance, uint32_t Xpos, uint32_t Ypos, uint8_t *pData, uint32_t Width,
                             uint32_t Height)
{
  int32_t status = BSP_ERROR_NONE;

  if (Instance >= LCD_INSTANCES_NBR)
  {
    status = BSP_ERROR_WRONG_PARAM;
  }
  else
  {
    /* Fill rectangle on LCD */
    if (Lcd_Drv[Instance]->FillRGBRect(Lcd_CompObj[Instance], Xpos, Ypos, pData, Width, Height) < 0)
    {
      status = BSP_ERROR_COMPONENT_FAILURE;
    }
  }

  return status;
}

/**
   * @brief  Draw a horizontal line on LCD.
   * @param  Instance LCD Instance.
  * @param  Xpos X position.
  * @param  Ypos Y position.
  * @param  Length Length of the line.
  * @param  Color Color of the line.
  * @retval BSP status.
  */
int32_t BSP_LCD2_DrawHLine(uint32_t Instance, uint32_t Xpos, uint32_t Ypos, uint32_t Length, uint32_t Color)
{
  int32_t status = BSP_ERROR_NONE;

  if (Instance >= LCD_INSTANCES_NBR)
  {
    status = BSP_ERROR_WRONG_PARAM;
  }
  else
  {
    /* Draw the horizontal line on LCD */
    if (Lcd_Drv[Instance]->DrawHLine(Lcd_CompObj[Instance], Xpos, Ypos, Length, Color) < 0)
    {
      status = BSP_ERROR_COMPONENT_FAILURE;
    }
  }

  return status;
}

/**
   * @brief  Draw a vertical line on LCD.
   * @param  Instance LCD Instance.
  * @param  Xpos X position.
  * @param  Ypos Y position.
  * @param  Length Length of the line.
  * @param  Color Color of the line.
  * @retval BSP status.
  */
int32_t BSP_LCD2_DrawVLine(uint32_t Instance, uint32_t Xpos, uint32_t Ypos, uint32_t Length, uint32_t Color)
{
  int32_t status = BSP_ERROR_NONE;

  if (Instance >= LCD_INSTANCES_NBR)
  {
    status = BSP_ERROR_WRONG_PARAM;
  }
  else
  {
    /* Draw the vertical line on LCD */
    if (Lcd_Drv[Instance]->DrawVLine(Lcd_CompObj[Instance], Xpos, Ypos, Length, Color) < 0)
    {
      status = BSP_ERROR_COMPONENT_FAILURE;
    }
  }

  return status;
}

/**
   * @brief  Draw and fill a rectangle on LCD.
   * @param  Instance LCD Instance.
  * @param  Xpos X position.
  * @param  Ypos Y position.
  * @param  Width Width of the rectangle.
  * @param  Height Height of the rectangle.
  * @param  Color Color of the rectangle.
  * @retval BSP status.
  */
int32_t BSP_LCD2_FillRect(uint32_t Instance, uint32_t Xpos, uint32_t Ypos, uint32_t Width, uint32_t Height,
                          uint32_t Color)
{
  int32_t status = BSP_ERROR_NONE;

  if (Instance >= LCD_INSTANCES_NBR)
  {
    status = BSP_ERROR_WRONG_PARAM;
  }
  else
  {
    /* Draw and fill rectangle on LCD */
    if (Lcd_Drv[Instance]->FillRect(Lcd_CompObj[Instance], Xpos, Ypos, Width, Height, Color) < 0)
    {
      status = BSP_ERROR_COMPONENT_FAILURE;
    }
  }

  return status;
}

/**
   * @brief  Read a pixel on LCD.
   * @param  Instance LCD Instance.
  * @param  Xpos X position.
  * @param  Ypos Y position.
  * @param  Color Pointer to the pixel.
  * @retval BSP status.
  */
int32_t BSP_LCD2_ReadPixel(const uint32_t Instance, uint32_t Xpos, uint32_t Ypos, uint32_t *Color)
{
  int32_t status = BSP_ERROR_NONE;

  if (Instance >= LCD_INSTANCES_NBR)
  {
    status = BSP_ERROR_WRONG_PARAM;
  }
  else
  {
    /* Read pixel on LCD */
    if (Lcd_Drv[Instance]->GetPixel(Lcd_CompObj[Instance], Xpos, Ypos, Color) < 0)
    {
      status = BSP_ERROR_COMPONENT_FAILURE;
    }
  }

  return status;
}

/**
   * @brief  Write a pixel on LCD.
   * @param  Instance LCD Instance.
  * @param  Xpos X position.
  * @param  Ypos Y position.
  * @param  Color Pixel.
  * @retval BSP status.
  */
int32_t BSP_LCD2_WritePixel(uint32_t Instance, uint32_t Xpos, uint32_t Ypos, uint32_t Color)
{
  int32_t status = BSP_ERROR_NONE;

  if (Instance >= LCD_INSTANCES_NBR)
  {
    status = BSP_ERROR_WRONG_PARAM;
  }
  else
  {
    /* Write pixel on LCD */
    if (Lcd_Drv[Instance]->SetPixel(Lcd_CompObj[Instance], Xpos, Ypos, Color) < 0)
    {
      status = BSP_ERROR_COMPONENT_FAILURE;
    }
  }

  return status;
}

/**
   * @brief  Get pixel format supported by LCD.
   * @param  Instance LCD Instance.
  * @param  Format Pointer on pixel format.
  * @retval BSP status.
  */
int32_t BSP_LCD2_GetPixelFormat(uint32_t Instance, uint32_t *Format)
{
  int32_t status = BSP_ERROR_NONE;

  if (Instance >= LCD_INSTANCES_NBR)
  {
    status = BSP_ERROR_WRONG_PARAM;
  }
  else
  {
    /* Get pixel format supported by LCD */
    *Format = LCD_PIXEL_FORMAT_RGB565;
  }

  return status;
}

/**
  * @brief  MX FMC BANK initialization.
  * @param  hSram SRAM handle.
  * @retval HAL status.
  */
__weak HAL_StatusTypeDef MX_FMC_BANK_Init(SRAM_HandleTypeDef *hSram)
{
  static FMC_NORSRAM_TimingTypeDef  SramTiming = {0};
  HAL_StatusTypeDef status;

  /* SRAM device configuration */
  hSram->Init.DataAddressMux         = FMC_DATA_ADDRESS_MUX_DISABLE;
  hSram->Init.MemoryType             = FMC_MEMORY_TYPE_SRAM;
  /* 8-bit */
  hSram->Init.MemoryDataWidth        = FMC_NORSRAM_MEM_BUS_WIDTH_8;
  hSram->Init.BurstAccessMode        = FMC_BURST_ACCESS_MODE_DISABLE;
  hSram->Init.WaitSignalPolarity     = FMC_WAIT_SIGNAL_POLARITY_LOW;
  hSram->Init.WaitSignalActive       = FMC_WAIT_TIMING_BEFORE_WS;
  hSram->Init.WriteOperation         = FMC_WRITE_OPERATION_ENABLE;
  hSram->Init.WaitSignal             = FMC_WAIT_SIGNAL_DISABLE;
  hSram->Init.ExtendedMode           = FMC_EXTENDED_MODE_DISABLE;
  hSram->Init.AsynchronousWait       = FMC_ASYNCHRONOUS_WAIT_DISABLE;
  hSram->Init.WriteBurst             = FMC_WRITE_BURST_DISABLE;
  hSram->Init.ContinuousClock        = FMC_CONTINUOUS_CLOCK_SYNC_ASYNC;
  hSram->Init.WriteFifo              = FMC_WRITE_FIFO_DISABLE;
  hSram->Init.PageSize               = FMC_PAGE_SIZE_NONE;
  hSram->Init.NBLSetupTime           = FMC_NBL_SETUPTIME_0;
  hSram->Init.MaxChipSelectPulse     = DISABLE;
  hSram->Init.MaxChipSelectPulseTime = 1;

  SramTiming.AddressSetupTime      = 10;
  SramTiming.AddressHoldTime       = 10;
  SramTiming.DataSetupTime         = 10;
  SramTiming.DataHoldTime          = 3;
  SramTiming.BusTurnAroundDuration = 1;
  SramTiming.CLKDivision           = 2;
  SramTiming.DataLatency           = 2;
  SramTiming.AccessMode            = FMC_ACCESS_MODE_A;

  status = HAL_SRAM_Init(hSram, &SramTiming, &SramTiming);
  return status;
}

#if (USE_HAL_SRAM_REGISTER_CALLBACKS > 0)
/**
  * @brief  Register Default LCD Msp Callbacks
  * @retval BSP status
  */
int32_t BSP_LCD2_RegisterDefaultMspCallbacks(uint32_t Instance)
{
  int32_t ret = BSP_ERROR_NONE;

  if (Instance >= LCD_INSTANCES_NBR)
  {
    ret = BSP_ERROR_WRONG_PARAM;
  }
  else
  {
    __HAL_SRAM_RESET_HANDLE_STATE(&hlcd_sram[Instance]);

    /* Register default MspInit/MspDeInit Callback */
    if (HAL_SRAM_RegisterCallback(&hlcd_sram[Instance], HAL_SRAM_MSP_INIT_CB_ID, FMC_MspInit) != HAL_OK)
    {
      ret = BSP_ERROR_PERIPH_FAILURE;
    }
    else if (HAL_SRAM_RegisterCallback(&hlcd_sram[Instance], HAL_SRAM_MSP_DEINIT_CB_ID, FMC_MspDeInit) != HAL_OK)
    {
      ret = BSP_ERROR_PERIPH_FAILURE;
    }
    else
    {
      Lcd_IsSramMspCbValid[Instance] = 1U;
    }
  }

  /* BSP status */
  return ret;
}

/**
  * @brief Register LCD Msp Callback registering
  * @param Callbacks pointer to LCD MspInit/MspDeInit callback functions
  * @retval BSP status
  */
int32_t BSP_LCD2_RegisterMspCallbacks(uint32_t Instance, BSP_LCD_Cb_t *Callback)
{
  int32_t ret = BSP_ERROR_NONE;

  if (Instance >= LCD_INSTANCES_NBR)
  {
    ret = BSP_ERROR_WRONG_PARAM;
  }
  else
  {
    __HAL_SRAM_RESET_HANDLE_STATE(&hlcd_sram[Instance]);

    /* Register MspInit/MspDeInit Callbacks */
    if (HAL_SRAM_RegisterCallback(&hlcd_sram[Instance], HAL_SRAM_MSP_INIT_CB_ID, Callback->pMspFmcInitCb) != HAL_OK)
    {
      ret = BSP_ERROR_PERIPH_FAILURE;
    }
    else if (HAL_SRAM_RegisterCallback(&hlcd_sram[Instance], HAL_SRAM_MSP_DEINIT_CB_ID,
                                       Callback->pMspFmcDeInitCb) != HAL_OK)
    {
      ret = BSP_ERROR_PERIPH_FAILURE;
    }
    else
    {
      Lcd_IsSramMspCbValid[Instance] = 1U;
    }
  }

  /* BSP status */
  return ret;
}
#endif /* USE_HAL_SRAM_REGISTER_CALLBACKS */
/**
  * @}
  */

/** @defgroup STM32U3A6H_DK_LCD_Private_Functions Private Functions
  * @{
  */
/**
  * @brief  Probe the ST77916 LCD driver.
  * @param  Orientation LCD_ORIENTATION_PORTRAIT or LCD_ORIENTATION_LANDSCAPE.
  * @retval BSP status.
  */
static int32_t ST77916_Probe(uint32_t Orientation)
{
  int32_t                  status;
  ST77916_IO_t             IOCtx;
  uint32_t                 st77916_id;
  static ST77916_Object_t  ST77916Obj;
  uint32_t                 lcd_orientation;

  /* Configure the LCD driver */
  IOCtx.Address     = LCD_FMC_ADDRESS;
  IOCtx.Init        = LCD_FMC_Init;
  IOCtx.DeInit      = LCD_FMC_DeInit;
  IOCtx.ReadCmd     = LCD_FMC_ReadCmd8;
  IOCtx.WriteCmd    = LCD_FMC_WriteCmd8;
  IOCtx.GetTick     = LCD_FMC_GetTick;

  if (ST77916_RegisterBusIO(&ST77916Obj, &IOCtx) != ST77916_OK)
  {
    status = BSP_ERROR_BUS_FAILURE;
  }
  else if (ST77916_ReadID(&ST77916Obj, &st77916_id) != ST77916_OK)
  {
    status = BSP_ERROR_COMPONENT_FAILURE;
  }
  else if ((st77916_id != 0x7F7F7FU) && (st77916_id != 0x770916U))
  {
    status = BSP_ERROR_UNKNOWN_COMPONENT;
  }
  else
  {
    Lcd_CompObj[0] = &ST77916Obj;
    Lcd_Drv[0] = (LCD_Drv_t *) &ST77916_Driver;
    if (Orientation == LCD_ORIENTATION_PORTRAIT)
    {
      lcd_orientation = ST77916_ORIENTATION_PORTRAIT;
    }
    else if (Orientation == LCD_ORIENTATION_LANDSCAPE)
    {
      lcd_orientation = ST77916_ORIENTATION_LANDSCAPE;
    }
    else if (Orientation == LCD_ORIENTATION_PORTRAIT_ROT180)
    {
      lcd_orientation = ST77916_ORIENTATION_PORTRAIT_ROT180;
    }
    else
    {
      lcd_orientation = ST77916_ORIENTATION_LANDSCAPE_ROT180;
    }
    if (Lcd_Drv[0]->Init(Lcd_CompObj[0], ST77916_FORMAT_RBG565, lcd_orientation) < 0)
    {
      status = BSP_ERROR_COMPONENT_FAILURE;
    }
    else
    {
      status = BSP_ERROR_NONE;
    }
  }

  return status;
}

/**
  * @brief  Un-reset ST77916 and activate backlight.
  * @retval BSP status.
  */
static int32_t ST77916_PowerUp(void)
{
  int32_t status;

#if (USE_BSP_IO_CLASS > 0)
  BSP_IO_Init_t    IO_Init;

#if defined(BOARD_HAS_LCD_BACKLIGHT_CONTROL)
  /* Force the backlight off before touching the controller reset line. */
  BSP_LCD2_ForceBacklightOff();
#endif /* defined(BOARD_HAS_LCD_BACKLIGHT_CONTROL) */

  /* Initialize the BSP IO driver and configure the ST77916 reset pin */
  IO_Init.Pin  = IO_PIN_12;
  IO_Init.Mode = IO_MODE_OUTPUT_OD;
  IO_Init.Pull = IO_NOPULL;
  status = BSP_IO_Init(0, &IO_Init);
  if (status == BSP_ERROR_NONE)
  {
    /* Un-reset the ST77916 */
    status = BSP_IO_WritePin(0, IO_PIN_12, IO_PIN_SET);
    if (status == BSP_ERROR_NONE)
    {
      HAL_Delay(5);
      /* Reset the ST77916 */
      status = BSP_IO_WritePin(0, IO_PIN_12, IO_PIN_RESET);
      if (status == BSP_ERROR_NONE)
      {
        HAL_Delay(5);
        /* Un-reset the ST77916 */
        status = BSP_IO_WritePin(0, IO_PIN_12, IO_PIN_SET);
        if (status == BSP_ERROR_NONE)
        {
          /* Wait 120ms according ST77916 datasheet */
          HAL_Delay(120);
        }
      }
    }
  }
#else /* USE_BSP_IO_CLASS > 0 */
  /* status = BSP_ERROR_FEATURE_NOT_SUPPORTED; */
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  /* Enable GPIOs clock */
  __HAL_RCC_GPIOF_CLK_ENABLE();
  /* LCD_RST, GPIO output, PF11 */
  GPIO_InitStruct.Mode      = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Speed     = GPIO_SPEED_FREQ_LOW;
  GPIO_InitStruct.Pull      = GPIO_NOPULL;
  GPIO_InitStruct.Pin       = GPIO_PIN_11;
  HAL_GPIO_Init(GPIOF, &GPIO_InitStruct);
  /* LCD_RST sequence */
  HAL_GPIO_WritePin(GPIOF, GPIO_PIN_11, GPIO_PIN_SET);
  HAL_Delay(1);
  HAL_GPIO_WritePin(GPIOF, GPIO_PIN_11, GPIO_PIN_RESET);
  HAL_Delay(1);
  HAL_GPIO_WritePin(GPIOF, GPIO_PIN_11, GPIO_PIN_SET);
  /* max 120ms after LCD_RST, 150ms used */
  HAL_Delay(150);
  status = BSP_ERROR_NONE;
#endif /* USE_BSP_IO_CLASS > 0 */

  return status;
}

/**
  * @brief  Reset ST77916 and deactivate backlight.
  * @retval BSP status.
  */
static int32_t ST77916_PowerDown(void)
{
  int32_t status;

#if (USE_BSP_IO_CLASS > 0)
#if defined(BOARD_HAS_LCD_BACKLIGHT_CONTROL)
  /* Deactivate backlight */
  HAL_GPIO_WritePin(LCD_BACKLIGHT_GPIO_PORT, LCD_BACKLIGHT_GPIO_PIN, GPIO_PIN_SET);
#endif /* defined(BOARD_HAS_LCD_BACKLIGHT_CONTROL) */

  /* Reset the ST77916 */
  status = BSP_IO_WritePin(0, IO_PIN_12, IO_PIN_RESET);
  if (status == BSP_ERROR_NONE)
  {
    /* De-initialize the BSP IO driver */
    status = BSP_IO_DeInit(0);
  }
#else /* USE_BSP_IO_CLASS > 0 */
  status = BSP_ERROR_FEATURE_NOT_SUPPORTED;
#endif /* USE_BSP_IO_CLASS > 0 */

  return status;
}

/**
  * @brief  Initialize FMC.
  * @retval BSP status.
  */
static int32_t LCD_FMC_Init(void)
{
  int32_t status = BSP_ERROR_NONE;

  hlcd_sram[0].Instance    = FMC_NORSRAM_DEVICE;
  hlcd_sram[0].Extended    = FMC_NORSRAM_EXTENDED_DEVICE;
#if defined(LCD_CS_AT_PG9)
  hlcd_sram[0].Init.NSBank = FMC_NORSRAM_BANK2;
#else
  hlcd_sram[0].Init.NSBank = FMC_NORSRAM_BANK4;
#endif /* defined(LCD_CS_AT_PG9) */

  if (HAL_SRAM_GetState(&hlcd_sram[0]) == HAL_SRAM_STATE_RESET)
  {
#if (USE_HAL_SRAM_REGISTER_CALLBACKS == 0)
    /* Init the FMC Msp */
    FMC_MspInit(&hlcd_sram[0]);

    if (MX_FMC_BANK_Init(&hlcd_sram[0]) != HAL_OK)
    {
      status = BSP_ERROR_BUS_FAILURE;
    }
#else
    if (Lcd_IsSramMspCbValid[0] == 0U)
    {
      if (BSP_LCD2_RegisterDefaultMspCallbacks(0) != BSP_ERROR_NONE)
      {
        status = BSP_ERROR_MSP_FAILURE;
      }
    }

    if (status == BSP_ERROR_NONE)
    {
      if (MX_FMC_BANK_Init(&hlcd_sram[0]) != HAL_OK)
      {
        status = BSP_ERROR_BUS_FAILURE;
      }
    }
#endif /* USE_HAL_SRAM_REGISTER_CALLBACKS */
  }

  return status;
}

/**
  * @brief  DeInitialize BSP FMC.
  * @retval BSP status.
  */
static int32_t LCD_FMC_DeInit(void)
{
  int32_t status = BSP_ERROR_NONE;

#if (USE_HAL_SRAM_REGISTER_CALLBACKS == 0)
  FMC_MspDeInit(&hlcd_sram[0]);
#endif /* USE_HAL_SRAM_REGISTER_CALLBACKS */

  /* De-Init the FMC */
  if (HAL_SRAM_DeInit(&hlcd_sram[0]) != HAL_OK)
  {
    status = BSP_ERROR_PERIPH_FAILURE;
  }

  return status;
}

/**
  * @brief  Write 8bit values with command of the device through BUS.
  * @param  DevAddr Device address on Bus.
  * @param  Cmd     The target Command to write.
  * @param  pData   Pointer to data buffer.
  * @param  Length  Number of data.
  * @retval BSP status.
  */
static int32_t LCD_FMC_WriteCmd8(const uint16_t DevAddr, uint8_t Cmd, uint8_t *pData, uint32_t Length)
{
  int32_t  ret = BSP_ERROR_NONE;
  uint32_t i = 0;

  /* Length can be zero */
  if ((DevAddr != LCD_FMC_ADDRESS) || (pData == NULL))
  {
    ret = BSP_ERROR_WRONG_PARAM;
  }
  else
  {
    /* Guard: ensure FMC/SDRAM is initialised and ready before accessing memory */
    if (HAL_SRAM_GetState(&hlcd_sram[0]) != HAL_SRAM_STATE_READY)
    {
      return BSP_ERROR_PERIPH_FAILURE;
    }
    /* Write Command @register address */
#if defined(LCD_CS_GPIO_MODE)
    LCD_CS_GPIO_PORT->BRR  = (uint32_t)LCD_CS_GPIO_PIN;
    *(uint8_t *)LCD_COMMAND_ADDR = Cmd;
    LCD_CS_GPIO_PORT->BSRR = (uint32_t)LCD_CS_GPIO_PIN;
#else
    *(uint8_t *)LCD_COMMAND_ADDR = Cmd;
#endif /* defined(LCD_CS_GPIO_MODE) */
    while (i < (1U * Length))
    {
      /* Write data value */
#if defined(LCD_CS_GPIO_MODE)
      LCD_CS_GPIO_PORT->BRR  = (uint32_t)LCD_CS_GPIO_PIN;
      *(uint8_t *)LCD_DATA_ADDR = pData[i];
      LCD_CS_GPIO_PORT->BSRR = (uint32_t)LCD_CS_GPIO_PIN;
#else
      *(uint8_t *)LCD_DATA_ADDR = pData[i];
#endif /* defined(LCD_CS_GPIO_MODE) */
      /* Update data pointer */
      i += 1U;
    }
  }

  /* BSP status */
  return ret;
}

/**
  * @brief  Read 8bit values with command of the device through BUS.
  * @param  DevAddr Device address on Bus.
  * @param  Cmd     The target Command to read.
  * @param  pData   Pointer to data buffer.
  * @param  Length  Number of data.
  * @retval BSP status.
  */
static int32_t LCD_FMC_ReadCmd8(uint16_t DevAddr, uint8_t Cmd, uint8_t *pData, uint32_t Length)
{
  int32_t  ret = BSP_ERROR_NONE;
  uint32_t i = 0;

  if ((DevAddr != LCD_FMC_ADDRESS) || (pData == NULL) || (Length == 0U))
  {
    ret = BSP_ERROR_WRONG_PARAM;
  }
  else
  {
    /* Guard: ensure FMC/SDRAM is initialised and ready before accessing memory */
    if (HAL_SRAM_GetState(&hlcd_sram[0]) != HAL_SRAM_STATE_READY)
    {
      return BSP_ERROR_PERIPH_FAILURE;
    }
    /* Write Command @register address */
#if defined(LCD_CS_GPIO_MODE)
    LCD_CS_GPIO_PORT->BRR  = (uint32_t)LCD_CS_GPIO_PIN;
    *(uint8_t *)LCD_COMMAND_ADDR = Cmd;
    LCD_CS_GPIO_PORT->BSRR = (uint32_t)LCD_CS_GPIO_PIN;
#else
    *(uint8_t *)LCD_COMMAND_ADDR = Cmd;
#endif /* defined(LCD_CS_GPIO_MODE) */
    while (i < Length)
    {
#if defined(LCD_CS_GPIO_MODE)
      LCD_CS_GPIO_PORT->BRR  = (uint32_t)LCD_CS_GPIO_PIN;
      pData[i] = *(uint8_t *)LCD_DATA_ADDR;
      LCD_CS_GPIO_PORT->BSRR = (uint32_t)LCD_CS_GPIO_PIN;
#else
      pData[i] = *(uint8_t *)LCD_DATA_ADDR;
#endif /* defined(LCD_CS_GPIO_MODE) */
      /* Update data pointer */
      i += 1U;
    }
  }

  /* BSP status */
  return ret;
}

/**
  * @brief  Provide a tick value in millisecond.
  * @retval Tick value.
  */
static int32_t LCD_FMC_GetTick(void)
{
  uint32_t ret;
  ret = HAL_GetTick();
  return (int32_t)ret;
}

/**
  * @brief  Initializes FMC MSP.
  * @param  hSram : SRAM handler
  * @retval None
  */
static void  FMC_MspInit(const SRAM_HandleTypeDef *hSram)
{
  GPIO_InitTypeDef  gpio_init_structure;

  /* Prevent unused argument(s) compilation warning */
  UNUSED(hSram);

  /*** Configure the GPIOs ***/

  /* Enable VddIO2 for GPIOG */
  __HAL_RCC_PWR_CLK_ENABLE();
  HAL_PWREx_EnableVddIO2();

  /* Enable FMC clock */
  __HAL_RCC_FSMC_CLK_ENABLE();

  /* Enable GPIOs clock */
  __HAL_RCC_GPIOD_CLK_ENABLE();
  __HAL_RCC_GPIOE_CLK_ENABLE();
  __HAL_RCC_GPIOF_CLK_ENABLE();
  __HAL_RCC_GPIOG_CLK_ENABLE();

  /* Common GPIO configuration */
  gpio_init_structure.Mode      = GPIO_MODE_AF_PP;
  gpio_init_structure.Speed     = GPIO_SPEED_FREQ_HIGH;
  gpio_init_structure.Alternate = GPIO_AF12_FMC;
  gpio_init_structure.Pull      = GPIO_NOPULL;

#if defined(LCD_CS_GPIO_MODE)
  /* NE configuration */
  /* LCD /CS : LCD, PF12(not FMC pin)-GPIO mode used */
  gpio_init_structure.Mode      = GPIO_MODE_OUTPUT_PP;
  gpio_init_structure.Speed     = GPIO_SPEED_FREQ_VERY_HIGH;
  gpio_init_structure.Pin       = GPIO_PIN_12;
  HAL_GPIO_Init(GPIOF, &gpio_init_structure);
  gpio_init_structure.Mode      = GPIO_MODE_AF_PP;
#else
  /* NE configuration */
#if defined(LCD_CS_AT_PG9)
  /* LCD /CS, PF12(not FMC pin)---fly-wire---PG9(FMC pin) */
  gpio_init_structure.Pin = GPIO_PIN_9;
  HAL_GPIO_Init(GPIOG, &gpio_init_structure);
#else
  /* NE4 : LCD, PF12(not FMC pin)---fly-wire---PG12(FMC pin) */
  gpio_init_structure.Pin = GPIO_PIN_12;
  HAL_GPIO_Init(GPIOG, &gpio_init_structure);
#endif /* defined(LCD_CS_AT_PG9)    */
#endif /* defined(LCD_CS_GPIO_MODE) */

  /* NOE and NWE configuration */
  gpio_init_structure.Pin = GPIO_PIN_4 | GPIO_PIN_5;
  HAL_GPIO_Init(GPIOD, &gpio_init_structure);

  /* RS configuration, FMC_A0 PF0 */
  gpio_init_structure.Pin = GPIO_PIN_0;
  HAL_GPIO_Init(GPIOF, &gpio_init_structure);

  /* Data Bus */
  gpio_init_structure.Pull      = GPIO_NOPULL;
  /* GPIOD configuration */
  gpio_init_structure.Pin = GPIO_PIN_0  | GPIO_PIN_1  | \
                            GPIO_PIN_14 | GPIO_PIN_15;
  HAL_GPIO_Init(GPIOD, &gpio_init_structure);

  /* GPIOE configuration */
  gpio_init_structure.Pin   = GPIO_PIN_7  | GPIO_PIN_8  | GPIO_PIN_9  | GPIO_PIN_10;
  HAL_GPIO_Init(GPIOE, &gpio_init_structure);
  /* LCD_TE, GPIO input, PF13 */
  gpio_init_structure.Mode      = GPIO_MODE_INPUT;
  gpio_init_structure.Pin       = GPIO_PIN_13;
  HAL_GPIO_Init(GPIOF, &gpio_init_structure);
  HAL_GPIO_WritePin(GPIOF, GPIO_PIN_11, GPIO_PIN_SET);
}

/**
  * @brief  DeInitializes FMC MSP.
  * @param  hSram : SRAM handler
  * @retval None
  */
static void FMC_MspDeInit(const SRAM_HandleTypeDef *hSram)
{
  GPIO_InitTypeDef gpio_init_structure;

  /* Prevent unused argument(s) compilation warning */
  UNUSED(hSram);

  /* GPIOD configuration */
  gpio_init_structure.Pin = GPIO_PIN_0  | GPIO_PIN_1  | \
                            GPIO_PIN_14 | GPIO_PIN_15;
  HAL_GPIO_DeInit(GPIOD, gpio_init_structure.Pin);

  /* GPIOE configuration */
  gpio_init_structure.Pin = GPIO_PIN_7  | GPIO_PIN_8  | GPIO_PIN_9  | GPIO_PIN_10;
  HAL_GPIO_DeInit(GPIOE, gpio_init_structure.Pin);

  /* GPIOG configuration */
  gpio_init_structure.Pin   = GPIO_PIN_12;
  HAL_GPIO_DeInit(GPIOG, gpio_init_structure.Pin);

  /* Disable FMC clock */
  __HAL_RCC_FSMC_CLK_DISABLE();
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
