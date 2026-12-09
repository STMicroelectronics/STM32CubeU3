/**
  ******************************************************************************
  * @file    app_main.c
  * @author  MCD Application Team
  * @brief   Main application (root menu) implementation
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2023 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */

/* Includes ------------------------------------------------------------------*/
#include "app_main.h"
#include "touchsensing.h"
#include "tsl.h"
#include "stm32u3a6h_discovery_lcd.h"
#include "stm32u3a6h_discovery_mic.h"
#include "stm32u3a6h_discovery_ranging.h"
#include "lsm6dsv16x.h"
#include "vl53l8cx.h"

/* Exported types ------------------------------------------------------------*/
I2C_HandleTypeDef hi2c1;
extern I2C_HandleTypeDef hbus_i2c1;
extern RTC_HandleTypeDef hrtc;
/* Private constants ---------------------------------------------------------*/
#define MIC_PDM_CLOCK_HZ              2000000U
/* Effective PCM output sample rate after the current MDF decimation chain. */
#define MIC_PCM_SAMPLE_RATE_HZ        15625U
#define MIC_DMA_BUFFER_BYTES          2048U
#define MIC_PCM_WORK_BUFFER_SAMPLES   (MIC_DMA_BUFFER_BYTES / (2U * sizeof(int16_t)))
#define MIC_DISPLAY_PERIOD_MS         250U
#define DEMO_TFT_TEXT_Y               180U
#define DEMO_TFT_CHAR_WIDTH           18U
#define DEMO_TFT_CHAR_HEIGHT          21U
#define DEMO_TFT_SECOND_LINE_Y        210U
#define DEMO_RTC_WAKE_TICKS_500MS      1024U

/* For capturing audio for 1sec, make MIC_DEBUG_WAV_CAPTURE as 1 */
#ifndef MIC_DEBUG_WAV_CAPTURE
#define MIC_DEBUG_WAV_CAPTURE         0U
#endif

/* A PCM16 capture consumes a lot of RAM region. Keep the debugger-exportable
capture to one second. */
#define MIC_DEBUG_WAV_SECONDS         1U
#define MIC_WAV_HEADER_BYTES          44U
#define MIC_DEBUG_WAV_PCM_BYTES       (MIC_PCM_SAMPLE_RATE_HZ * MIC_DEBUG_WAV_SECONDS * sizeof(int16_t))
#define MIC_DEBUG_WAV_TOTAL_BYTES     (MIC_WAV_HEADER_BYTES + MIC_DEBUG_WAV_PCM_BYTES)


/* Private function prototypes -----------------------------------------------*/
static void SystemClock_3MHz(void);
void SystemClock_Config(void);
static int32_t Demo_TftInit(void);
static void Demo_DisplayClear(void);
static void Demo_DisplayString(uint8_t *Text);
static void Demo_DisplayStringColor(uint8_t *Text, uint32_t Color);
static void Demo_DrawCenteredString(uint8_t *Text);
static void Demo_DrawCenteredStringAt(uint8_t *Text, uint32_t Y);
static void Demo_DrawCenteredStringStable(uint8_t *Text);
static void Demo_ResetStableText(void);
static void Demo_DisplayTwoLines(uint8_t *FirstLine, uint8_t *SecondLine);
static void Demo_DisplayLowPowerCurrent(void);
static void Demo_DisplayLowPowerImage(uint32_t Frame);
static void Demo_DisplayFinalLowPowerFrame(void);
static void Demo_RunSleepDisplayDemo(void);
static void Demo_HoldTftResetReleased(void);
static JOYPin_TypeDef Demo_WaitForJoystickPress(void);
static void Demo_WaitForJoystickRelease(void);
static void Demo_ClearTextArea(void);
static void Demo_ScrollSentence(uint8_t *Text, uint32_t Repetition, uint32_t Speed);
void JOY_Config(void);
static uint32_t IntegerSqrt64(uint64_t value);
static void Microphone_ConsumePcmSamples(const int16_t *Samples, uint32_t SampleCount,
                                         uint64_t *WindowEnergy, uint32_t *WindowTotalSamples);
#if (MIC_DEBUG_WAV_CAPTURE != 0U)
static void Microphone_DebugWavReset(void);
static void Microphone_DebugWavAppendSamples(const int16_t *Samples, uint32_t SampleCount);
static void Microphone_DebugWavUpdateHeader(uint8_t *Buffer, uint32_t PcmDataBytes);
static int32_t Microphone_DebugWavPauseAndFreeze(void);
static void Microphone_WriteLe16(uint8_t *Buffer, uint16_t Value);
static void Microphone_WriteLe32(uint8_t *Buffer, uint32_t Value);
#endif

/* Private Variable ----------------------------------------------------------*/
/* Menu / Application management */
uint32_t AppStatus = 0x00;
FlagStatus AppLaunched = RESET;
uint8_t DemoIndex = 0;
uint8_t ModeIndex = 0;

JOYPin_TypeDef JoyState = JOY_NONE;
int32_t Joy_State;

uint32_t joystickstatus = JOY_NONE;

/* initialization variable */
__IO FlagStatus KeyPressed = RESET;
FlagStatus LPModesInitialized     = RESET;
FlagStatus TouchWakeupInitialized = RESET;
FlagStatus JoyInitialized         = RESET;
FlagStatus LedInitialized         = RESET;
FlagStatus LcdInitialized         = RESET;

uint8_t msg[32];
uint8_t buf_rx[8];
uint8_t buf_tx[8];

uint16_t tab[6];

#if (MIC_DEBUG_WAV_CAPTURE != 0U)
uint8_t MicDebugWavBuffer[MIC_DEBUG_WAV_TOTAL_BYTES];
volatile uint32_t MicDebugWavSizeBytes = MIC_WAV_HEADER_BYTES;
volatile uint32_t MicDebugWavCapturedBytes = 0U;
volatile uint32_t MicDebugWavCapturedSamples = 0U;
volatile uint32_t MicDebugWavReady = 0U;
volatile uint32_t MicDebugWavSampleRateHz = MIC_PCM_SAMPLE_RATE_HZ;
volatile uint32_t MicDebugWavSnapshotPending = 0U;
#endif

static __IO uint32_t TimingDelay;

uint8_t ModeStatus = 0;

/* TSC variable and define */
extern uint32_t idx_bank_it;
extern uint32_t config_done_it;
extern uint32_t acq_done_it;

#define TKEY_DET(NB) (MyTKeys[(NB)].p_Data->StateId == TSL_STATEID_DETECT)
#define TKEY_PRX(NB) (MyTKeys[(NB)].p_Data->StateId == TSL_STATEID_PROX)
#define TKEY_REL(NB) (MyTKeys[(NB)].p_Data->StateId == TSL_STATEID_RELEASE)
#define TKEY_CAL(NB) (MyTKeys[(NB)].p_Data->StateId == TSL_STATEID_CALIB)
extern __IO TSL_tTick_ms_T ECSLastTick;

extern TSL_TouchKeyParam_T MyTKeys_Param[];
uint32_t uwTSC_WakeupDetected = 0;

/* 5x7 font used for all application text on LCD2/TFT. */
static const uint8_t Demo_Font[41][5] =
{
  {0x3E,0x51,0x49,0x45,0x3E}, {0x00,0x42,0x7F,0x40,0x00},
  {0x42,0x61,0x51,0x49,0x46}, {0x21,0x41,0x45,0x4B,0x31},
  {0x18,0x14,0x12,0x7F,0x10}, {0x27,0x45,0x45,0x45,0x39},
  {0x3C,0x4A,0x49,0x49,0x30}, {0x01,0x71,0x09,0x05,0x03},
  {0x36,0x49,0x49,0x49,0x36}, {0x06,0x49,0x49,0x29,0x1E},
  {0x7E,0x11,0x11,0x11,0x7E}, {0x7F,0x49,0x49,0x49,0x36},
  {0x3E,0x41,0x41,0x41,0x22}, {0x7F,0x41,0x41,0x22,0x1C},
  {0x7F,0x49,0x49,0x49,0x41}, {0x7F,0x09,0x09,0x09,0x01},
  {0x3E,0x41,0x49,0x49,0x7A}, {0x7F,0x08,0x08,0x08,0x7F},
  {0x00,0x41,0x7F,0x41,0x00}, {0x20,0x40,0x41,0x3F,0x01},
  {0x7F,0x08,0x14,0x22,0x41}, {0x7F,0x40,0x40,0x40,0x40},
  {0x7F,0x02,0x0C,0x02,0x7F}, {0x7F,0x04,0x08,0x10,0x7F},
  {0x3E,0x41,0x41,0x41,0x3E}, {0x7F,0x09,0x09,0x09,0x06},
  {0x3E,0x41,0x51,0x21,0x5E}, {0x7F,0x09,0x19,0x29,0x46},
  {0x46,0x49,0x49,0x49,0x31}, {0x01,0x01,0x7F,0x01,0x01},
  {0x3F,0x40,0x40,0x40,0x3F}, {0x1F,0x20,0x40,0x20,0x1F},
  {0x3F,0x40,0x38,0x40,0x3F}, {0x63,0x14,0x08,0x14,0x63},
  {0x07,0x08,0x70,0x08,0x07}, {0x61,0x51,0x49,0x45,0x43},
  {0x00,0x00,0x00,0x00,0x00}, {0x00,0x00,0x40,0x00,0x00},
  {0x08,0x08,0x08,0x08,0x08}, {0x00,0x3C,0x40,0x40,0x7C},
  {0x08,0x08,0x3E,0x08,0x08}
};

static uint32_t Demo_TextColor = LCD_COLOR_RGB565_WHITE;
static uint8_t Demo_PreviousText[21];
static uint8_t Demo_StableTextInitialized = 0U;

/**
  * @brief  Draw one character using the local 5x7 TFT font.
  * @param  X Horizontal character position in pixels.
  * @param  Y Vertical character position in pixels.
  * @param  Character Character to draw.
  * @retval None
  */
static void Demo_DisplayChar(uint32_t X, uint32_t Y, char Character)
{
  uint32_t index;
  uint32_t column;
  uint32_t row;

  if ((Character >= '0') && (Character <= '9'))
  {
    index = (uint32_t)(Character - '0');
  }
  else
  {
    if ((Character >= 'a') && (Character <= 'z') && (Character != 'u'))
    {
      Character = (char)(Character - ('a' - 'A'));
    }
    if ((Character >= 'A') && (Character <= 'Z'))
    {
      index = (uint32_t)(Character - 'A' + 10);
    }
    else if (Character == '.')
    {
      index = 37U;
    }
    else if (Character == '-')
    {
      index = 38U;
    }
    else if (Character == 'u')
    {
      index = 39U;
    }
    else if (Character == '+')
    {
      index = 40U;
    }
    else
    {
      index = 36U;
    }
  }

  (void)BSP_LCD2_FillRect(0, X, Y, DEMO_TFT_CHAR_WIDTH - 3U, DEMO_TFT_CHAR_HEIGHT,
                          LCD_COLOR_RGB565_BLACK);

  if (Character == ' ')
  {
    return;
  }

  for (column = 0U; column < 5U; column++)
  {
    for (row = 0U; row < 7U; row++)
    {
      if ((Demo_Font[index][column] & (1U << row)) != 0U)
      {
        (void)BSP_LCD2_FillRect(0, X + (column * 3U), Y + (row * 3U), 3U, 3U,
                                Demo_TextColor);
      }
    }
  }
}

/**
  * @brief  Display a centered string on the TFT LCD.
  * @param  Text Null-terminated text to display.
  * @retval None
  */
static void Demo_DisplayString(uint8_t *Text)
{
  Demo_ClearTextArea();
  Demo_DrawCenteredString(Text);
}

/**
  * @brief  Display a centered string using the specified text color.
  * @param  Text Null-terminated text to display.
  * @param  Color RGB565 text color.
  * @retval None
  */
static void Demo_DisplayStringColor(uint8_t *Text, uint32_t Color)
{
  Demo_TextColor = Color;
  Demo_DisplayString(Text);
}

/**
  * @brief  Draw a string centered on the default TFT text row.
  * @param  Text Null-terminated text to draw.
  * @retval None
  */
static void Demo_DrawCenteredString(uint8_t *Text)
{
  Demo_DrawCenteredStringAt(Text, DEMO_TFT_TEXT_Y);
}

/**
  * @brief  Draw a string centered at the specified TFT vertical position.
  * @param  Text Null-terminated text to draw.
  * @param  Y Vertical text position in pixels.
  * @retval None
  */
static void Demo_DrawCenteredStringAt(uint8_t *Text, uint32_t Y)
{
  uint32_t start = 0U;
  uint32_t length = 0U;
  uint32_t index = 0U;
  uint32_t x;

  while ((Text[start] == ' ') && (Text[start] != '\0'))
  {
    start++;
  }
  while ((Text[start + length] != '\0') && (length < 20U))
  {
    length++;
  }
  while ((length > 0U) && (Text[start + length - 1U] == ' '))
  {
    length--;
  }
  x = (360U - (length * DEMO_TFT_CHAR_WIDTH)) / 2U;
  while (index < length)
  {
    Demo_DisplayChar(x + (index * DEMO_TFT_CHAR_WIDTH), Y,
                     (char)Text[start + index]);
    index++;
  }
}

/**
  * @brief  Update only the characters changed from the previous TFT string.
  * @param  Text Null-terminated text to draw.
  * @retval None
  */
static void Demo_DrawCenteredStringStable(uint8_t *Text)
{
  uint32_t length = 0U;
  uint32_t index;
  uint32_t x;

  while ((Text[length] != '\0') && (length < 20U))
  {
    length++;
  }
  x = (360U - (length * DEMO_TFT_CHAR_WIDTH)) / 2U;

  if (Demo_StableTextInitialized == 0U)
  {
    memset(Demo_PreviousText, 0, sizeof(Demo_PreviousText));
    Demo_StableTextInitialized = 1U;
  }

  for (index = 0U; index < length; index++)
  {
    if (Demo_PreviousText[index] != Text[index])
    {
      Demo_DisplayChar(x + (index * DEMO_TFT_CHAR_WIDTH), DEMO_TFT_TEXT_Y,
                       (char)Text[index]);
      Demo_PreviousText[index] = Text[index];
    }
  }
  while (index < 20U)
  {
    if (Demo_PreviousText[index] != 0U)
    {
      Demo_DisplayChar(x + (index * DEMO_TFT_CHAR_WIDTH), DEMO_TFT_TEXT_Y, ' ');
      Demo_PreviousText[index] = 0U;
    }
    index++;
  }
}

/**
  * @brief  Reset the cached text used by the stable TFT string renderer.
  * @param  None
  * @retval None
  */
static void Demo_ResetStableText(void)
{
  memset(Demo_PreviousText, 0, sizeof(Demo_PreviousText));
  Demo_StableTextInitialized = 0U;
}

/**
  * @brief  Display two centered strings on separate TFT rows.
  * @param  FirstLine Null-terminated first-line text.
  * @param  SecondLine Null-terminated second-line text.
  * @retval None
  */
static void Demo_DisplayTwoLines(uint8_t *FirstLine, uint8_t *SecondLine)
{
  Demo_DisplayClear();
  Demo_DrawCenteredStringAt(FirstLine, DEMO_TFT_TEXT_Y - 25U);
  Demo_DrawCenteredStringAt(SecondLine, DEMO_TFT_SECOND_LINE_Y);
}

/**
  * @brief  Clear the TFT area reserved for the primary centered text row.
  * @retval None
  */
static void Demo_ClearTextArea(void)
{
  (void)BSP_LCD2_FillRect(0, 0U, DEMO_TFT_TEXT_Y, 360U, DEMO_TFT_CHAR_HEIGHT + 4U,
                          LCD_COLOR_RGB565_BLACK);
}

/**
  * @brief  Clear the complete TFT display to black.
  * @param  None
  * @retval None
  */
static void Demo_DisplayClear(void)
{
  (void)BSP_LCD2_DisplayClear(0, LCD_COLOR_RGB565_BLACK);
}

/**
  * @brief  Scroll a sentence across the TFT text area.
  * @param  Text Null-terminated text to scroll.
  * @param  Repetition Number of times to repeat the scroll.
  * @param  Speed Scroll speed selection.
  * @retval None
  */
static void Demo_ScrollSentence(uint8_t *Text, uint32_t Repetition, uint32_t Speed)
{
  uint32_t length = 0U;
  uint32_t frame_delay;
  uint32_t start;
  uint8_t window[21];
  uint32_t repeat;

  frame_delay = (Speed == SCROLL_SPEED_HIGH) ? 180U :
                (Speed == SCROLL_SPEED_LOW) ? 400U : 300U;
  while ((Text[length] != '\0') && (length < 255U))
  {
    length++;
  }
  for (repeat = 0U; repeat < Repetition; repeat++)
  {
    for (start = 0U; start < ((length > 20U) ? (length - 19U) : 1U); start++)
    {
      uint32_t count = 0U;
      while ((count < 20U) && ((start + count) < length))
      {
        window[count] = Text[start + count];
        count++;
      }
      window[count] = '\0';
      Demo_ClearTextArea();
      Demo_DrawCenteredString(window);
      HAL_Delay(frame_delay);
    }
  }
  HAL_Delay(1200U);
}

/**
  * @brief  Initialize the TFT LCD and make the cleared display visible.
  * @param  None
  * @retval BSP status code.
  */
static int32_t Demo_TftInit(void)
{
  int32_t status = BSP_LCD2_Init(0, LCD_ORIENTATION_PORTRAIT);

  if (status == BSP_ERROR_NONE)
  {
    (void)BSP_LCD2_SetBrightness(0, 80U);
    Demo_DisplayClear();
    status = BSP_LCD2_DisplayOn(0);
  }
  return status;
}

/**
  * @brief  Wait for a debounced joystick press.
  * @param  None
  * @retval Stable joystick state, or JOY_NONE if the press bounced.
  */
static JOYPin_TypeDef Demo_WaitForJoystickPress(void)
{
  JOYPin_TypeDef state = JOY_NONE;

  while (state == JOY_NONE)
  {
    state = (JOYPin_TypeDef)BSP_JOY_GetState(JOY1);
    HAL_Delay(10U);
  }

  HAL_Delay(20U);
  if ((JOYPin_TypeDef)BSP_JOY_GetState(JOY1) != state)
  {
    return JOY_NONE;
  }

  return state;
}

/**
  * @brief  Wait for a debounced joystick release.
  * @param  None
  * @retval None
  */
static void Demo_WaitForJoystickRelease(void)
{
  while (BSP_JOY_GetState(JOY1) != JOY_NONE)
  {
    HAL_Delay(10U);
  }

  HAL_Delay(20U);
}

/* Private typedef -----------------------------------------------------------*/
typedef enum
{
  DEMO_STATE_TOUCH_WAKEUP,              /*!< Touch Wakeup application launched */
  DEMO_STATE_LOW_POWER_MODES,           /*!< Low Power Modes application launched */
  DEMO_STATE_FIRST_STARTUP,             /*!< Demo first Startup */
  DEMO_STATE_IDLE,                      /*!< Demo in idle */
} Demo_StateTypeDef;

Demo_Typedef  MainMenuItems[]=
{
  {TouchWakeup_demo, " TOUCH", DEMO_STATE_TOUCH_WAKEUP},
  {LPModes_demo, " ULP", DEMO_STATE_LOW_POWER_MODES},
  {Microphone_demo, " MIC", 0},
  {MotionSensor_demo, " IMU", 0},
  {TFTDisplay_demo, " TFT", 0},
  {TimeOfFlightSensor_demo, " TOF", 0}
};

StopModes_Typedef  StopModesItems[]=
{
  {Standby_Mode, " STDBY", 0,"" },
  {Sleep_Mode, " SLEEP", 1,"" },
  {LpSleep_Mode, "LP SLP", 2,"" },
  {Stop2_Mode, " STOP2", 4,"" },
  {Stop3_Mode, " STOP3", 3,"" }
};

/* Private define ------------------------------------------------------------*/
#define LED_TOGGLE_DELAY         100

static const uint32_t Demo_MenuColors[] =
{
  LCD_COLOR_RGB565_CYAN,
  LCD_COLOR_RGB565_YELLOW,
  LCD_COLOR_RGB565_GREEN,
  LCD_COLOR_RGB565_ORANGE,
  LCD_COLOR_RGB565_MAGENTA,
  LCD_COLOR_RGB565_BLUE,
  LCD_COLOR_RGB565_RED
};

/* External variables --------------------------------------------------------*/


/* Private function ----------------------------------------------------------*/

void Demo_Start(void)
{
  uint8_t i = 0;
  uint8_t menudisplay[DEMO_NAME_CHAR_NB + 5] = {0};
  uint8_t last_menu_index = 0xFFU;

  AppStatus = DEMO_STATE_FIRST_STARTUP;
  
  /* Menu display first characters initialization */
  for(i = 0; i < 5; i++)
  {
    menudisplay[i] = ' ';
  }

  while(1)
  {
    if(TAMP->BKP0R == 1U)
    {
      DemoIndex = TAMP->BKP2R;
      ModeIndex = TAMP->BKP1R;
      Demo_TextColor = Demo_MenuColors[DemoIndex];
      MainMenuItems[DemoIndex].DemoFunc();
      last_menu_index = 0xFFU;
    }
    if (last_menu_index != DemoIndex)
    {
      /* Prepare a fixed-width, space-padded buffer for the centered menu item. */
      uint8_t k;
      for (k = 0; k < (DEMO_NAME_CHAR_NB + 5); k++)
      {
        menudisplay[k] = ' ';
      }
      menudisplay[DEMO_NAME_CHAR_NB + 4] = '\0';

      /* Copy only the actual name length to preserve trailing spaces in the
        menudisplay buffer. */
      {
        size_t namelen = strlen((char*)MainMenuItems[DemoIndex].DemoName);
        if (namelen > DEMO_NAME_CHAR_NB)
        {
          namelen = DEMO_NAME_CHAR_NB;
        }
        memcpy(menudisplay, MainMenuItems[DemoIndex].DemoName, namelen);
      }
      menudisplay[DEMO_NAME_CHAR_NB] = '\0';

      /* Remove the previous demo's graphics and text before returning to the menu. */
      Demo_DisplayClear();
      Demo_DisplayStringColor(menudisplay, Demo_MenuColors[DemoIndex]);
      last_menu_index = DemoIndex;
    }
      HAL_Delay(50);

    while (joystickstatus  == JOY_NONE)
    {
      /* Get JoyStick status */
      joystickstatus  = BSP_JOY_GetState(JOY1);
      HAL_Delay(20);
    }

    if (joystickstatus  == JOY_UP)
    {
      DemoIndex++;
      if (DemoIndex >= COUNT_OF_EXAMPLE(MainMenuItems))
      {
         DemoIndex = 0U;
      }
    }

    if (joystickstatus  == JOY_DOWN)
    {
      DemoIndex--;
      if (DemoIndex >= COUNT_OF_EXAMPLE(MainMenuItems))
      {
        DemoIndex = (COUNT_OF_EXAMPLE(MainMenuItems) - 1);
      }
    }

    if ((joystickstatus  == JOY_SEL) || (joystickstatus  == JOY_RIGHT))
    {
      /* Set Application status in case of specific joystick usage */
      AppStatus = MainMenuItems[DemoIndex].DemoIndex;
      Demo_TextColor = Demo_MenuColors[DemoIndex];

      /* launched application */
      MainMenuItems[DemoIndex].DemoFunc();
      last_menu_index = 0xFFU;

        /* Set Application status to Idle */
        AppStatus = DEMO_STATE_IDLE;

        joystickstatus = JOY_NONE;
    }
    joystickstatus  = JOY_NONE;
  }

}


/**
  * @brief  Low Power Modes demonstration.
  * @param  None
  * @retval None
  */
void LPModes_demo(void)
{
  uint8_t modedisplay[MODE_NAME_CHAR_NB + 5] = {0};
  uint8_t i = 0;
  uint8_t last_mode_index = 0xFFU;
  JOYPin_TypeDef joystick_event;


   /* Menu display first characters initialization */
  for(i = 0; i < 5; i++)
  {
    modedisplay[i] = ' ';
  }
  ModeStatus = 0;
  joystickstatus  = JOY_NONE;

  /* Ensure that MSI is wake-up system clock */ 
  HAL_RCCEx_StopWakeupSysclkConfig(RCC_STOP_WKUP_SYSCLK_MSIS);

  /* Configure the system Power */
  SystemPower_Config();

    /* Turn all LEDs off initially. Red and green remain off; blue becomes the
      ULP menu activity indicator after a mode label is displayed. */
  BSP_LED_Off(LED_RED);
  BSP_LED_Off(LED_BLUE);
  BSP_LED_Off(LED_GREEN);

  /* Consume the select/right event that opened the ULP menu. */
  Demo_WaitForJoystickRelease();
  ModeIndex = 0;
  while(1)
  {
    if(TAMP->BKP0R == 1U)
    {
      DemoIndex = TAMP->BKP2R;
      ModeIndex = TAMP->BKP1R;
      TAMP->BKP0R = 0U;
    }
    /* Refresh the mode label only after a selection change or Standby wake;
       avoiding repeated writes keeps the ULP menu responsive and stable. */
    if (last_mode_index != ModeIndex)
    {
      for(i = 0; i < MODE_NAME_CHAR_NB; i++)
      {
        modedisplay[i] = StopModesItems[ModeIndex].ModeName[i];
      }
      ModeStatus = 2;
      /* Display the newly selected mode name on the TFT. */
      Demo_DisplayString(modedisplay);
      last_mode_index = ModeIndex;
    }

    /* Wait for a debounced joystick event without continuously polling the GPIO. */
    joystick_event = Demo_WaitForJoystickPress();
    if (joystick_event == JOY_NONE)
    {
      continue;
    }

    if (joystick_event == JOY_UP)
    {
      ModeIndex++;
      if (ModeIndex >= COUNT_OF_MODES(StopModesItems))
      {
        ModeIndex = 0U;
      }
      ModeStatus = 1; 
    }

    if (joystick_event == JOY_DOWN)
    {
      ModeIndex--;
      if (ModeIndex >= COUNT_OF_MODES(StopModesItems))
      {
        ModeIndex = (COUNT_OF_MODES(StopModesItems) - 1);
      }
      ModeStatus = 2;
    }

    if ((joystick_event == JOY_SEL) || (joystick_event == JOY_RIGHT))
    {      
      /* Blue may have toggled while browsing; force it off before low-power entry. */
      BSP_LED_Off(LED_BLUE);
      ModeStatus = 0;
      /* Disable all used wakeup source */
      HAL_RTCEx_DeactivateWakeUpTimer(&hrtc);

      /* Set the default wakeup timer for STOP2, STOP3, and Standby. SLEEP and
        LP SLEEP replace it with short timers in Demo_RunSleepDisplayDemo(). */
      /* The maximum 0xFFFF counter yields an approximately 32-second interval
        from the 32.768 kHz LSE clock with RTC_WAKEUPCLOCK_RTCCLK_DIV16. */

      /* The default wake timer is configured to approximately 32 seconds with 0xFFFF.
      SLEEP and LP SLEEP do not use this interval; their helper replaces it
      with three 500 ms RTC wake intervals. */
      if (HAL_RTCEx_SetWakeUpTimer_IT(&hrtc, 0xFFFF,
                                      RTC_WAKEUPCLOCK_RTCCLK_DIV16, 0) != HAL_OK)
      {
        Error_Handler();
      }

      Demo_DisplayLowPowerCurrent();
      HAL_Delay(2000U);

      /* Write the final TFT frame immediately before entering the selected
         low-power mode. The frame remains visible until the MCU can run again. */
      Demo_DisplayFinalLowPowerFrame();

      /* Suspend Systick */
      HAL_SuspendTick();

      StopModesItems[ModeIndex].ModeFunc();
      
      /* ... Resume Tick ... */
      HAL_ResumeTick();

      /* Signal that the MCU has returned from the selected ULP mode. */
      BSP_LED_On(LED_BLUE);

      /* Low-power entry uses the 3 MHz MSI clock. Restore the normal system
        clock before updating LCD2 or returning to the ULP/root menu; this
        keeps wake-up rendering and joystick response at normal speed. */
      SystemClock_Config();

      /* Replace the low-power image with the mode label after every non-Standby
        return path. The ST77916 remains available, so render the label
        immediately without resetting the TFT. */
      Demo_DisplayClear();
      Demo_DisplayString(modedisplay);
      last_mode_index = ModeIndex;
      ModeStatus = 2;

      /* Configure the Joystick */
      JOY_Config();
      TAMP->BKP0R = 0U;
      joystickstatus = JOY_NONE;
      Demo_WaitForJoystickRelease();
    }

    if (joystick_event == JOY_LEFT)
    {
      Demo_WaitForJoystickRelease();
      TAMP->BKP0R = 0U;
      return;
    }

    Demo_WaitForJoystickRelease();
  }
  
}

/**
  * @brief  Display the estimated current for the selected low-power mode.
  * @param  None
  * @retval None
  */
static void Demo_DisplayLowPowerCurrent(void)
{
  static const uint8_t *const current_text[] =
  {
    (const uint8_t *)"1.92uA",
    (const uint8_t *)"245.6uA",
    (const uint8_t *)"245.3uA",
    (const uint8_t *)"25.43uA",
    (const uint8_t *)"21.47uA"
  };

  Demo_DisplayTwoLines(StopModesItems[ModeIndex].ModeName,
                       (uint8_t *)current_text[ModeIndex]);
}

/**
  * @brief  Draw one low-power demonstration image on the TFT.
  * @param  Frame Image frame index used to select color and position.
  * @retval None
  */
static void Demo_DisplayLowPowerImage(uint32_t Frame)
{
  uint32_t x_size = 0U;
  uint32_t y_size = 0U;
  uint32_t inset = 60U;
  uint32_t border = 4U;
  uint32_t inner_width;
  uint32_t inner_height;
  uint32_t center_x = x_size / 2U;
  uint32_t center_y = y_size / 2U;
  static const uint32_t frame_colors[] =
  {
    LCD_COLOR_RGB565_CYAN,
    LCD_COLOR_RGB565_YELLOW,
    LCD_COLOR_RGB565_GREEN,
    LCD_COLOR_RGB565_MAGENTA
  };
  uint32_t color = frame_colors[Frame % (sizeof(frame_colors) / sizeof(frame_colors[0]))];
  uint32_t offset = (Frame % 4U) * 12U;

  (void)BSP_LCD2_GetXSize(0, &x_size);
  (void)BSP_LCD2_GetYSize(0, &y_size);
  /* The portrait glass exposes a 360-row active area; keep the test pattern
     inside that area even though the component reports a 390-row memory map. */
  if (y_size > 360U)
  {
    y_size = 360U;
  }
  inner_width = x_size - (2U * inset);
  inner_height = y_size - (2U * inset);
  center_x = x_size / 2U;
  center_y = y_size / 2U;

  (void)BSP_LCD2_FillRect(0, inset, inset, inner_width, inner_height,
                  LCD_COLOR_RGB565_BLACK);
  /* Use filled strips instead of line primitives so all four border sides
    render consistently on the ST77916 panel in every orientation. */
  (void)BSP_LCD2_FillRect(0, inset, inset, inner_width, border, color);
  (void)BSP_LCD2_FillRect(0, inset, y_size - inset - border,
                  inner_width, border, color);
  (void)BSP_LCD2_FillRect(0, inset, inset, border, inner_height, color);
  (void)BSP_LCD2_FillRect(0, x_size - inset - border, inset,
                  border, inner_height, color);
  (void)BSP_LCD2_FillRect(0, center_x - 32U + offset, center_y - 32U,
                          64U, 64U, color);
  (void)BSP_LCD2_FillRect(0, center_x - 20U + offset, center_y - 20U,
                          40U, 40U, LCD_COLOR_RGB565_BLACK);
}

/**
  * @brief  Write the final TFT frame before entering low power.
  * @param  None
  * @retval None
  * @note   This function is called for every low-power mode while the MCU and
  *         TFT bus are still running. The written frame is static during the
  *         low-power interval for every mode. SLEEP and LP SLEEP write new
  *         frames between timed sleep intervals; STOP2, STOP3, and Standby
  *         write again only after the MCU wakes or resets.
  */
static void Demo_DisplayFinalLowPowerFrame(void)
{
  /* Use frame zero as the common pre-entry image for all low-power modes. */
  Demo_DisplayLowPowerImage(0U);
}

/**
  * @brief  Keep the direct TFT reset pin released in deep low-power modes.
  * @param  None
  * @retval None
  */
static void Demo_HoldTftResetReleased(void)
{
    /* The active BSP configuration drives LCD_RST directly on PF11. Hardware
      testing shows that STOP3 and Standby need this low-power pull-up to keep
      ST77916 GRAM intact; STOP2 retains the image without it. */
  HAL_PWREx_EnablePullUpPullDownConfig();
  if (HAL_PWREx_EnableGPIOPullUp(PWR_GPIO_F, PWR_GPIO_BIT_11) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief  Demonstrate TFT updates between three timed sleep intervals.
  * @retval None
  * @note   Used by both SLEEP and LP SLEEP helpers. This function replaces the
  *         default 32-second RTC wake timer with three 500 ms RTC wake
  *         intervals. The final pre-entry frame remains static during each WFI
  *         interval; after each wakeup, the MCU writes the next frame before
  *         entering sleep again.
  */
static void Demo_RunSleepDisplayDemo(void)
{
  uint32_t frame;

  SystemClock_3MHz();
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_RCC_RTCAPB_CLK_SLEEP_ENABLE();
  HAL_SuspendTick();

  for (frame = 1U; frame < 4U; frame++)
  {
    HAL_RTCEx_DeactivateWakeUpTimer(&hrtc);
    HAL_NVIC_ClearPendingIRQ(RTC_IRQn);
    if (HAL_RTCEx_SetWakeUpTimer_IT(&hrtc, DEMO_RTC_WAKE_TICKS_500MS,
                                    RTC_WAKEUPCLOCK_RTCCLK_DIV16, 0) != HAL_OK)
    {
      Error_Handler();
    }
    HAL_PWR_EnterSLEEPMode((StopModesItems[ModeIndex].ModeFunc == LpSleep_Mode) ?
                           PWR_LOWPOWERREGULATOR_ON : PWR_MAINREGULATOR_ON,
                           PWR_SLEEPENTRY_WFI);
    BSP_LED_On(LED_BLUE);
    Demo_DisplayLowPowerImage(frame);
    BSP_LED_Off(LED_BLUE);
  }

  HAL_RTCEx_DeactivateWakeUpTimer(&hrtc);
}

/**
  * @brief  Enter low-power sleep and update the TFT after each wakeup.
  * @param  None
  * @retval None
  */
void LpSleep_Mode(void)
{
    /* LCD2 remains accessible after each wakeup, so the resumed MCU can update
      the framebuffer without reinitializing the TFT bus. */
  Demo_RunSleepDisplayDemo();
}

/**
  * @brief  Enter Sleep mode demonstration helper.
  * @param  None
  * @retval None
  */
void Sleep_Mode(void)
{
    /* LCD2 remains accessible after each wake-up, so the resumed MCU can update
      the framebuffer without reinitializing the TFT bus. */
  Demo_RunSleepDisplayDemo();
}

/**
  * @brief  Enter Stop3 mode demonstration helper.
  * @param  None
  * @retval None
  */
void Stop3_Mode(void)
{
  /* The final TFT frame was attempted immediately before this entry. */
  SystemClock_3MHz();
  Demo_HoldTftResetReleased();
  /* Clear Stop Flag if returned from Stop3 mode */
  if ( __HAL_PWR_GET_FLAG(PWR_FLAG_STOPF))
  {
    __HAL_PWR_CLEAR_FLAG(PWR_FLAG_STOPF);
  }

  HAL_PWR_EnterSTOPMode(PWR_LOWPOWERMODE_STOP3, PWR_STOPENTRY_WFI);
}

/**
  * @brief  Enter Stop2 mode demonstration helper.
  * @param  None
  * @retval None
  */
void Stop2_Mode(void)
{
  /* The final TFT frame was attempted immediately before this entry. */
  SystemClock_3MHz();
  /* Clear Stop Flag if returned from Stop2 mode */
  if ( __HAL_PWR_GET_FLAG(PWR_FLAG_STOPF))
  {
    __HAL_PWR_CLEAR_FLAG(PWR_FLAG_STOPF);
  }

  HAL_PWR_EnterSTOPMode(PWR_LOWPOWERMODE_STOP2, PWR_STOPENTRY_WFI);
}

/**
  * @brief  Enter Standby mode demonstration helper.
  * @param  None
  * @retval None
  */
void Standby_Mode(void)
{
  /* The final TFT frame was attempted immediately before this entry. */
  /* Clear StandBy Flag if returned from StandBy mode */
  if ( __HAL_PWR_GET_FLAG(PWR_FLAG_SBF) )
  {
    __HAL_PWR_CLEAR_FLAG(PWR_FLAG_SBF);
  }
  SystemClock_3MHz();
  Demo_HoldTftResetReleased();
  __HAL_RCC_PWR_CLK_ENABLE();
  
  HAL_PWR_EnableBkUpAccess();

  TAMP->BKP0R = 1U;
  TAMP->BKP1R = ModeIndex;
  TAMP->BKP2R = DemoIndex;
  HAL_SuspendTick();
  HAL_PWR_EnterSTANDBYMode();
}

/**
  * @brief  Configure common power settings for the low-power demonstrations.
  * @note   Enables ultra-low-power mode and the selected wakeup line used by
  *         the demonstration project.
  * @retval None
  */
void SystemPower_Config(void)
{
  /* Enable Power Clock */
  __HAL_RCC_PWR_CLK_ENABLE();

  /* Enable Ultra low power mode */
  HAL_PWREx_EnableUltraLowPowerMode();

  /* Enable the fast wake up from Ultra low power mode */
  HAL_PWR_EnableWakeUpLine(PWR_WAKEUP_LINE7, PWR_WAKEUP_SELECT_3, PWR_WAKEUP_POLARITY_LOW);
}

/**
  * @brief  Configure the joystick GPIO interface.
  * @retval None
  */
void JOY_Config(void)
{
  /* This function should be implemented by the user application.
  It is called into this driver when an event on Button is triggered. */

  /* Initialize the joystick */
  BSP_JOY_Init(JOY1);
  /* Set Joystick init flag */
  JoyInitialized = SET;
   __HAL_RCC_LCD_CLK_ENABLE();
   __HAL_RCC_PWR_CLK_ENABLE();
}

/**
  * @brief SYSTICK callback
  * @param None
  * @retval None
  */
void HAL_SYSTICK_Callback(void)
{
  if (MainMenuItems[DemoIndex].DemoIndex == DEMO_STATE_LOW_POWER_MODES)
  {
    if (ModeStatus != 0)
    {
      if (TimingDelay != 0)
      {
        TimingDelay--;
      }
      else
      {
        /* Toggle LED3 */
        BSP_LED_Toggle(LED3);
        TimingDelay = LED_TOGGLE_DELAY;
      }
    }
  }
}

/**
  * @brief  TouchWakeup/Touchsensing Demonstration
  * @note  Goal of the demonstration is to detect a touch on Touchsensor button TS1
  * @param  None
  * @retval None
  */
void TouchWakeup_demo(void)
{
  uint32_t tickstart;
  uint32_t count_nb_acq = 2000;

  /* ShutDown the debugger to reduce current consumption */
  HAL_DBGMCU_DisableDBGStopMode();

  /* Display "TOUCH SETUP IN PROGRESS" at startup */
  Demo_DisplayClear();
  Demo_DisplayTwoLines((uint8_t *)"TOUCH SETUP", (uint8_t *)"IN PROGRESS");

  /* Let TSC and TSL run for 5s to set up ECS */
  while (count_nb_acq)
  {
    if (tsl_user_Exec() != TSL_USER_STATUS_BUSY)
    {
      /* Restart TSLPRM_TOTAL_BANKS banks acquisition */
      idx_bank_it = 0;
      acq_done_it = 0;
      TSL_acq_BankConfig(idx_bank_it);
      TSL_acq_BankStartAcq_IT();
      count_nb_acq--;
    }
    else
    {
      HAL_Delay(1);
    }
  }

  BSP_LED_Off(LED1);
  BSP_LED_Off(LED2);
  BSP_LED_Off(LED3);

  Demo_DisplayTwoLines((uint8_t *)"TOUCH SETUP", (uint8_t *)"COMPLETE");
  HAL_Delay(1200);

  Demo_DisplayTwoLines((uint8_t *)"VALIDATING", (uint8_t *)"TOUCH DETECTION");

  /* Reduce the discharge time of the sampling capacitor */
  TSL_Globals.DelayDischarge = 0;

  /* Start RTC Timer for 250ms interval */
  HAL_RTCEx_SetWakeUpTimer_IT(&hrtc, 0x1ff, RTC_WAKEUPCLOCK_RTCCLK_DIV16, 0x0);

  while(1)
  {
    /* Run TSC acquisition in blocking mode after wake up */
    if (tsl_user_Exec() != TSL_USER_STATUS_BUSY)
    {
      int id;
      for (id=0; id < TSLPRM_TOTAL_CHANNELS; id++)
      {
        if (!TKEY_CAL(id))
        {
          if (TKEY_DET(id))
          {
            BSP_LED_On(LED3);
            Demo_DisplayTwoLines((uint8_t *)"WAKEUP", (uint8_t *)"TOUCH DETECTED");
            HAL_Delay(1000);
            uwTSC_WakeupDetected = 1;
          }
          else if (TKEY_REL(id) && (uwTSC_WakeupDetected == 1))
          {
            BSP_LED_Off(LED3);
            Demo_DisplayTwoLines((uint8_t *)"ENTERING", (uint8_t *)"STOP2 MODE");
            HAL_Delay(1000);
            Demo_DisplayTwoLines((uint8_t *)"STOP2 MODE", (uint8_t *)"ACTIVE");
            uwTSC_WakeupDetected = 0;
          }
        }
      }

      /* Go into stop 2 mode */
      HAL_SuspendTick();
      HAL_PWR_EnterSTOPMode(PWR_LOWPOWERMODE_STOP2, PWR_STOPENTRY_WFI);
      HAL_ResumeTick();

      /* Clear Wakeup flag */
      SET_BIT(RTC->SCR,RTC_SCR_CWUTF);

      /* Wakeup and Restart TSLPRM_TOTAL_BANKS banks acquisition */
      idx_bank_it = 0;
      acq_done_it = 0;
      TSL_acq_BankConfig(idx_bank_it);
      TSL_acq_BankStartAcq_IT();
    }
    else
    {
      /* SuspendTick to reduce current consumption BUT ECS WILL NOT WORK */
      HAL_SuspendTick();
      /* Enter the CPU to SLEEP mode */
      HAL_PWR_EnterSLEEPMode(PWR_MAINREGULATOR_ON, PWR_SLEEPENTRY_WFI);
      HAL_ResumeTick();
    }

    JoyState =  (JOYPin_TypeDef)BSP_JOY_GetState(JOY1);
    tickstart = HAL_GetTick();
    while(JoyState == JOY_LEFT)
    {
      JoyState =  (JOYPin_TypeDef)BSP_JOY_GetState(JOY1);
      if ((HAL_GetTick() - tickstart) > 100)
      {
        return;
      }
    }
  }
}

/**
  * @brief  Display the demo description on the TFT.
  * @retval None
  */
void Display_DemoDescription(void)
{

  /* Clear the LCD */
  Demo_DisplayClear();

  /* Display the title as one stable frame before the menu preview. */
  Demo_DisplayString((uint8_t *)"STM32U3A6H-DK DEMO");

  /* Keep a clear gap between the title and the menu preview. */
  HAL_Delay(2200);

  /* Show each demo name long enough to be readable. */
  {
    uint8_t j;

    for (j = 0; j < (uint8_t)COUNT_OF_EXAMPLE(MainMenuItems); j++)
    {
      Demo_DisplayClear();
      Demo_DisplayStringColor((uint8_t*)MainMenuItems[j].DemoName, Demo_MenuColors[j]);
      HAL_Delay(1800);
    }
  }
}

/**
  * @brief  System Power Configuration at Boot
  * @retval None
  */
void SystemHardwareInit(void)
{
  /* Init LED1, LED2 and LED3  */
  if (LedInitialized != SET)
  {
    BSP_LED_Init(LED_BLUE);
    BSP_LED_Init(LED_RED);
    BSP_LED_Init(LED_GREEN);
    BSP_LED_On(LED_BLUE);
    BSP_LED_On(LED_RED);
    BSP_LED_On(LED_GREEN);
    LedInitialized = SET;
  }

  /* Init STM32U3A6H-DK joystick in interrupt mode */
  if (JoyInitialized != SET)
  {
    BSP_JOY_Init(JOY1);
    JoyInitialized = SET;
  }

  /* Initialize the LCD */
  if (LcdInitialized != SET)
  {
    if (Demo_TftInit() != BSP_ERROR_NONE)
    {
      Error_Handler();
    }
    LcdInitialized = SET;
  }

  /* Enable PWR clock */
  __HAL_RCC_PWR_CLK_ENABLE();
}


/**
  * @brief  De-initialize demonstration hardware
  * @retval None
  */
void SystemHardwareDeInit(void)
{
  RCC_OscInitTypeDef oscinitstruct = {0};

  if (LedInitialized != RESET)
  {
    BSP_LED_DeInit(LED_RED);
    BSP_LED_DeInit(LED_GREEN);
    BSP_LED_DeInit(LED_BLUE);
    LedInitialized = RESET;
  }

  if (JoyInitialized != RESET)
  {
    BSP_JOY_DeInit(JOY1);
    JoyInitialized = RESET;
  }

  if (LcdInitialized != RESET)
  {
    (void)BSP_LCD2_DisplayOff(0);
    (void)BSP_LCD2_DeInit(0);
    LcdInitialized = RESET;
  }


  /* LSE off in all modes */
  if (__HAL_RCC_GET_FLAG(RCC_FLAG_LSERDY) != RESET)
  {
    oscinitstruct.OscillatorType = RCC_OSCILLATORTYPE_LSE;
    oscinitstruct.LSEState       = RCC_LSE_OFF;
    if (HAL_RCC_OscConfig(&oscinitstruct) != HAL_OK)
    {
      Error_Handler();
    }
  }

  HAL_PWR_DisableBkUpAccess();

  /* Disable remaining clocks */
  __HAL_RCC_PWR_CLK_DISABLE();
  HAL_PWREx_DisablePullUpPullDownConfig();


  __HAL_RCC_FLASH_CLK_DISABLE();
  __HAL_RCC_SYSCFG_CLK_DISABLE();
  __HAL_RCC_GPIOA_CLK_DISABLE();
  __HAL_RCC_GPIOB_CLK_DISABLE();
  __HAL_RCC_GPIOC_CLK_DISABLE();
  __HAL_RCC_GPIOD_CLK_DISABLE();
  __HAL_RCC_GPIOE_CLK_DISABLE();
  __HAL_RCC_I2C1_CLK_DISABLE();

  RCC->AHB1SLPENR1 = 0x0;
  RCC->APB1SLPENR1 = 0x0;
  RCC->APB1SLPENR2 = 0x0;
}


/**
  * @brief  Configure system clock frequency to 3MHz.
  * @param  None.
  * @retval System Status.
  */
static void SystemClock_3MHz(void)
{
  RCC_ClkInitTypeDef RCC_ClkInitStruct;
  RCC_OscInitTypeDef RCC_OscInitStruct;
  if (HAL_PWREx_ControlVoltageScaling(PWR_REGULATOR_VOLTAGE_SCALE2) != HAL_OK)
  {
    Error_Handler();
  }

  RCC_OscInitStruct.OscillatorType      = RCC_OSCILLATORTYPE_MSIS;
  RCC_OscInitStruct.MSISSource          = RCC_MSI_RC1;
  RCC_OscInitStruct.MSISState           = RCC_MSI_ON;
  RCC_OscInitStruct.MSISDiv             = RCC_MSI_DIV8;

  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = (RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2 | RCC_CLOCKTYPE_PCLK3);
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_MSIS;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB3CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0))
  {
    /* HAL RCC configuration error */
    Error_Handler();
  }
}

/* Sensor demo implementations ------------------------------------------------*/

/**
  * @brief  Check whether the user requested exit from the active sensor demo.
  * @retval 1 if the user long-pressed left, 0 otherwise.
  */
static uint8_t Sensor_DemoExitRequested(void)
{
  uint32_t tickstart;

  JoyState = (JOYPin_TypeDef)BSP_JOY_GetState(JOY1);
  tickstart = HAL_GetTick();
  while (JoyState == JOY_LEFT)
  {
    JoyState = (JOYPin_TypeDef)BSP_JOY_GetState(JOY1);
    if ((HAL_GetTick() - tickstart) > 100U)
    {
      joystickstatus = JOY_NONE;
      return 1U;
    }
  }

  return 0U;
}

/**
  * @brief  Display a blocking error message on the TFT LCD.
  * @param  Text Null-terminated message to scroll on the LCD.
  * @retval None
  */
static void Sensor_DisplayError(const char *Text)
{
  Demo_DisplayClear();
  Demo_ScrollSentence((uint8_t *)Text, 1, SCROLL_SPEED_MEDIUM);
  HAL_Delay(1000);
}

/**
  * @brief  Compute the integer square root of a 64-bit unsigned value.
  * @param  value Input value.
  * @retval Floor of the square root of value.
  */
static uint32_t IntegerSqrt64(uint64_t value)
{
  uint64_t bit = (uint64_t)1 << 62;
  uint64_t result = 0;

  while (bit > value)
  {
    bit >>= 2;
  }

  while (bit != 0U)
  {
    if (value >= (result + bit))
    {
      value -= result + bit;
      result = (result >> 1) + bit;
    }
    else
    {
      result >>= 1;
    }

    bit >>= 2;
  }

  return (uint32_t)result;
}

#if (MIC_DEBUG_WAV_CAPTURE != 0U)
/**
  * @brief  Write a 16-bit little-endian value into a byte buffer.
  * @param  Buffer Destination buffer.
  * @param  Value Value to write.
  * @retval None.
  */
static void Microphone_WriteLe16(uint8_t *Buffer, uint16_t Value)
{
  Buffer[0] = (uint8_t)(Value & 0xFFU);
  Buffer[1] = (uint8_t)((Value >> 8) & 0xFFU);
}

/**
  * @brief  Write a 32-bit little-endian value into a byte buffer.
  * @param  Buffer Destination buffer.
  * @param  Value Value to write.
  * @retval None.
  */
static void Microphone_WriteLe32(uint8_t *Buffer, uint32_t Value)
{
  Buffer[0] = (uint8_t)(Value & 0xFFU);
  Buffer[1] = (uint8_t)((Value >> 8) & 0xFFU);
  Buffer[2] = (uint8_t)((Value >> 16) & 0xFFU);
  Buffer[3] = (uint8_t)((Value >> 24) & 0xFFU);
}

/**
  * @brief  Refresh the debugger-exportable PCM16 WAV header.
  * @param  PcmDataBytes Number of valid PCM payload bytes following the header.
  * @retval None.
  */
static void Microphone_DebugWavUpdateHeader(uint8_t *Buffer, uint32_t PcmDataBytes)
{
  if (Buffer == NULL)
  {
    return;
  }

  memcpy(&Buffer[0], "RIFF", 4U);
  Microphone_WriteLe32(&Buffer[4], 36U + PcmDataBytes);
  memcpy(&Buffer[8], "WAVE", 4U);
  memcpy(&Buffer[12], "fmt ", 4U);
  Microphone_WriteLe32(&Buffer[16], 16U);
  Microphone_WriteLe16(&Buffer[20], 1U);
  Microphone_WriteLe16(&Buffer[22], 1U);
  Microphone_WriteLe32(&Buffer[24], MIC_PCM_SAMPLE_RATE_HZ);
  Microphone_WriteLe32(&Buffer[28], MIC_PCM_SAMPLE_RATE_HZ * sizeof(int16_t));
  Microphone_WriteLe16(&Buffer[32], sizeof(int16_t));
  Microphone_WriteLe16(&Buffer[34], 16U);
  memcpy(&Buffer[36], "data", 4U);
  Microphone_WriteLe32(&Buffer[40], PcmDataBytes);
}

/**
  * @brief  Reset the debugger-exportable WAV capture buffer.
  * @retval None.
  */
static void Microphone_DebugWavReset(void)
{
  memset(MicDebugWavBuffer, 0, sizeof(MicDebugWavBuffer));
  MicDebugWavCapturedBytes = 0U;
  MicDebugWavCapturedSamples = 0U;
  MicDebugWavSizeBytes = MIC_WAV_HEADER_BYTES;
  MicDebugWavReady = 0U;
  MicDebugWavSnapshotPending = 0U;
  MicDebugWavSampleRateHz = MIC_PCM_SAMPLE_RATE_HZ;
  Microphone_DebugWavUpdateHeader(MicDebugWavBuffer, 0U);
}

/**
  * @brief  Pause capture and freeze completed WAV for debugger export.
  * @retval None.
  */
static int32_t Microphone_DebugWavPauseAndFreeze(void)
{
  if (MicDebugWavSnapshotPending == 0U)
  {
    return BSP_ERROR_NONE;
  }

  if (BSP_MIC_Stop(0U) != BSP_ERROR_NONE)
  {
    return BSP_ERROR_PERIPH_FAILURE;
  }

  MicDebugWavSnapshotPending = 0U;
  MicDebugWavReady = 1U;
  MicDebugWavSizeBytes = MIC_WAV_HEADER_BYTES + MicDebugWavCapturedBytes;
  Microphone_DebugWavUpdateHeader(MicDebugWavBuffer, MicDebugWavCapturedBytes);

  return BSP_ERROR_NONE;
}

/**
  * @brief  Append signed PCM16 samples to the debugger-exportable WAV buffer.
  * @param  Samples PCM16 samples.
  * @param  SampleCount Number of samples to append.
  * @retval None.
  */
static void Microphone_DebugWavAppendSamples(const int16_t *Samples, uint32_t SampleCount)
{
  uint32_t sample_index;
  uint32_t captured_bytes;

  if ((Samples == NULL) || (MicDebugWavSnapshotPending != 0U))
  {
    return;
  }

  captured_bytes = MicDebugWavCapturedBytes;
  for (sample_index = 0U; sample_index < SampleCount; sample_index++)
  {
    uint32_t write_offset;
    uint16_t sample_word;

    if ((captured_bytes + sizeof(int16_t)) > MIC_DEBUG_WAV_PCM_BYTES)
    {
      break;
    }

    write_offset = MIC_WAV_HEADER_BYTES + captured_bytes;
    sample_word = (uint16_t)Samples[sample_index];
    MicDebugWavBuffer[write_offset] = (uint8_t)(sample_word & 0xFFU);
    MicDebugWavBuffer[write_offset + 1U] = (uint8_t)(sample_word >> 8);
    captured_bytes += sizeof(int16_t);
    MicDebugWavCapturedSamples++;
  }

  MicDebugWavCapturedBytes = captured_bytes;
  if (captured_bytes >= MIC_DEBUG_WAV_PCM_BYTES)
  {
    MicDebugWavSnapshotPending = 1U;
  }
}
#endif /* MIC_DEBUG_WAV_CAPTURE */

/**
  * @brief  Feed PCM samples into the WAV debug capture and RMS window accumulation.
  * @param  Samples PCM16 samples.
  * @param  SampleCount Number of samples to process.
  * @param  WindowEnergy Running sum of squares for the display window.
  * @param  WindowTotalSamples Running sample count for the display window.
  * @retval None.
  */
static void Microphone_ConsumePcmSamples(const int16_t *Samples, uint32_t SampleCount,
                                         uint64_t *WindowEnergy, uint32_t *WindowTotalSamples)
{
  uint32_t sample_index;

  if ((Samples == NULL) || (WindowEnergy == NULL) || (WindowTotalSamples == NULL))
  {
    return;
  }

#if (MIC_DEBUG_WAV_CAPTURE != 0U)
  Microphone_DebugWavAppendSamples(Samples, SampleCount);
#endif

  for (sample_index = 0U; sample_index < SampleCount; sample_index++)
  {
    int16_t sample = Samples[sample_index];
    *WindowEnergy += (uint64_t)((int32_t)sample * (int32_t)sample);
    (*WindowTotalSamples)++;
  }
}


/**
  * @brief  Microphone (PDM) demonstration.
  * @param  None
  * @retval None
  * @note   The demo captures mono microphone samples through the MDF frontend,
  *         computes an RMS-based digital audio level in dBFS, and displays it
  *         together with the sound activity event count. The displayed dBFS
  *         value is relative to PCM16 full scale and is not an acoustic dB SPL
  *         measurement.
  */
void Microphone_demo(void)
{
  cmm4030_config_t mic_config;

  /* DMA capture buffer for the board microphone frontend. */
  static uint8_t mic_dma_buffer[MIC_DMA_BUFFER_BYTES];

  /* PCM16 work buffer for one processed DMA half-block. */
  static int16_t mic_pcm_buffer[MIC_PCM_WORK_BUFFER_SAMPLES];
  uint32_t event_count = 0U;
  uint32_t last_sad_event_count = 0U;
#if (MIC_DEBUG_WAV_CAPTURE != 0U)
  uint32_t wav_ready_latch = 0U;
#endif
  uint32_t pcm_samples = 0U;
  uint32_t window_total_samples = 0U;
  uint64_t window_energy = 0U;
  uint32_t half_status;
  uint32_t full_status;
  uint32_t last_refresh_tick;
  uint8_t event_display[16];
  uint8_t audio_display[16];

  /* Configure the mono microphone capture path. The frontend is clocked at
     MIC_PDM_CLOCK_HZ, the effective PCM output rate is MIC_PCM_SAMPLE_RATE_HZ,
     and the block sizes reflect one circular DMA buffer plus a PCM16 workspace
     sized for one processed DMA half-buffer. */
  mic_config.pdm_clock_hz = MIC_PDM_CLOCK_HZ;
  mic_config.pcm_sample_rate_hz = MIC_PCM_SAMPLE_RATE_HZ;
  mic_config.slot = CMM4030_SLOT_RIGHT;
  mic_config.pcm_format = CMM4030_PCM_OUT_INT16;
  mic_config.channels = 1U;
  mic_config.mic_dma_buffer_bytes = sizeof(mic_dma_buffer);
  mic_config.pcm_buffer_samples = sizeof(mic_pcm_buffer) / sizeof(mic_pcm_buffer[0]);

  Demo_DisplayClear();
#if (MIC_DEBUG_WAV_CAPTURE != 0U)
  Microphone_DebugWavReset();
#endif
  BSP_CMM4030_ResetSadEvents();

  if (BSP_MIC_Init(0U, &mic_config, mic_dma_buffer, mic_pcm_buffer) != BSP_ERROR_NONE)
  {
    Sensor_DisplayError(" MIC INIT ERR ");
    return;
  }

  if (BSP_MIC_Start(0U) != BSP_ERROR_NONE)
  {
    Sensor_DisplayError(" MIC START ERR ");
    (void)BSP_MIC_DeInit(0U);
    return;
  }

  Demo_DisplayClear();
  last_refresh_tick = HAL_GetTick();

  while (Sensor_DemoExitRequested() == 0U)
  {
    uint32_t processed_any = 0U;

#if (MIC_DEBUG_WAV_CAPTURE != 0U)
    if (MicDebugWavReady == 0U)
#endif
    do
    {
      processed_any = 0U;

      half_status = (uint32_t)BSP_MIC_ProcessHalf(0U, &pcm_samples);
      if (half_status == (uint32_t)BSP_ERROR_PERIPH_FAILURE)
      {
        (void)BSP_MIC_Stop(0U);
        if (BSP_MIC_Start(0U) != BSP_ERROR_NONE)
        {
          Sensor_DisplayError(" MIC DMA OVR ERR ");
          goto mic_demo_exit;
        }
        window_total_samples = 0U;
        window_energy = 0U;
#if (MIC_DEBUG_WAV_CAPTURE != 0U)
        Microphone_DebugWavReset();
#endif
        continue;
      }
      if (half_status != (uint32_t)BSP_ERROR_NONE)
      {
        Sensor_DisplayError(" MIC AUDIO STREAM ERR ");
        goto mic_demo_exit;
      }

      if (pcm_samples > 0U)
      {
        processed_any = 1U;
        Microphone_ConsumePcmSamples(mic_pcm_buffer, pcm_samples, &window_energy,
                                     &window_total_samples);
      }

      full_status = (uint32_t)BSP_MIC_ProcessFull(0U, &pcm_samples);
      if (full_status == (uint32_t)BSP_ERROR_PERIPH_FAILURE)
      {
        (void)BSP_MIC_Stop(0U);
        if (BSP_MIC_Start(0U) != BSP_ERROR_NONE)
        {
          Sensor_DisplayError(" MIC DMA OVR ERR ");
          goto mic_demo_exit;
        }
        window_total_samples = 0U;
        window_energy = 0U;
#if (MIC_DEBUG_WAV_CAPTURE != 0U)
        Microphone_DebugWavReset();
#endif
        continue;
      }
      if (full_status != (uint32_t)BSP_ERROR_NONE)
      {
        Sensor_DisplayError(" MIC AUDIO STREAM ERR ");
        goto mic_demo_exit;
      }

      if (pcm_samples > 0U)
      {
        processed_any = 1U;
        Microphone_ConsumePcmSamples(mic_pcm_buffer, pcm_samples, &window_energy,
                                     &window_total_samples);
      }
#if (MIC_DEBUG_WAV_CAPTURE != 0U)
      if (MicDebugWavSnapshotPending != 0U)
      {
        processed_any = 0U;
      }
#endif
    } while (processed_any != 0U);

#if (MIC_DEBUG_WAV_CAPTURE != 0U)
    if (MicDebugWavSnapshotPending != 0U)
    {
      if (Microphone_DebugWavPauseAndFreeze() != BSP_ERROR_NONE)
      {
        Sensor_DisplayError(" MIC WAV SNAP ERR ");
        goto mic_demo_exit;
      }
    }
#endif

    if ((HAL_GetTick() - last_refresh_tick) >= MIC_DISPLAY_PERIOD_MS)
    {
      uint32_t now_tick = HAL_GetTick();
      uint32_t window_rms = 0U;
      uint32_t sad_event_count = BSP_CMM4030_GetSadEvents();
      uint32_t display_locked = 0U;
      float_t rms_fs = 0.0f;
      float_t dbfs = -90.0f;
      int32_t dbfs_display = -90;
      /* Convert the PCM16 window statistics into a digital audio level in
         dBFS. RMS is computed from the accumulated sum of squares and then
         normalized to the full-scale signed 16-bit amplitude (32767). Silence
         and very small signals are clamped to a display floor of -90 dBFS in
         order to avoid log10(0) and to keep the TFT readout bounded. */
      if (window_total_samples > 0U)
      {
        /* RMS = sqrt(sum(sample^2) / N) */
        window_rms = IntegerSqrt64(window_energy / window_total_samples);
        rms_fs = (float_t)window_rms;

        if (rms_fs >= 1.0f)
        {
          dbfs = 20.0f * log10f(rms_fs / 32767.0f);

          if (dbfs < -90.0f)
          {
            dbfs = -90.0f;
          }
          else if (dbfs > 0.0f)
          {
            dbfs = 0.0f;
          }
        }
      }

      dbfs_display = (int32_t)(dbfs + ((dbfs >= 0.0f) ? 0.5f : -0.5f));

      if (sad_event_count != last_sad_event_count)
      {
        uint32_t sad_delta = sad_event_count - last_sad_event_count;
        last_sad_event_count = sad_event_count;

        if (sad_delta > 999U)
        {
          sad_delta = 999U;
        }

        event_count += sad_delta;
        while (event_count > 999U)
        {
          event_count -= 999U;
        }
      }

#if (MIC_DEBUG_WAV_CAPTURE != 0U)
      if (MicDebugWavReady == 0U)
      {
        uint32_t rec_percent = (MicDebugWavCapturedBytes * 100U) / MIC_DEBUG_WAV_PCM_BYTES;
        if (rec_percent > 100U)
        {
          rec_percent = 100U;
        }
        (void)sprintf((char *)msg, "REC%03lu", (unsigned long)rec_percent);
        display_locked = 1U;
      }
      else if (wav_ready_latch == 0U)
      {
        wav_ready_latch = 1U;
        (void)sprintf((char *)msg, "WAVOK ");
        display_locked = 1U;
      }
      else
      {
        (void)sprintf((char *)msg, "WAVOK ");
        display_locked = 1U;
      }
#endif
      if (display_locked == 0U)
      {
        (void)sprintf((char *)event_display, "EVT%03lu", (unsigned long)event_count);
        /* Display the relative digital audio level using the compact "-60DB"
           style, meaning the current RMS signal is approximately 60 dB below
           PCM16 full scale. */
        (void)sprintf((char *)audio_display, "%+03ldDB", (long)dbfs_display);
        Demo_DrawCenteredStringAt(event_display, DEMO_TFT_TEXT_Y - 25U);
        Demo_DrawCenteredStringAt(audio_display, DEMO_TFT_SECOND_LINE_Y);
      }
      else
      {
        Demo_DisplayString(msg);
      }

      window_total_samples = 0U;
      window_energy = 0U;
      last_refresh_tick = now_tick;
    }
  }

mic_demo_exit:
  (void)BSP_MIC_Stop(0U);
  (void)BSP_MIC_DeInit(0U);
}


/**
  * @brief  Motion sensor (IMU) demonstration.
  * @param  None
  * @retval None
  */
void MotionSensor_demo(void)
{
  BSP_MOTION_SENSOR_Axes_t acceleration;
  BSP_MOTION_SENSOR_Axes_t angular_rate;
  uint8_t sensor_id = 0U;
  int32_t status;
  uint8_t display_gyro = 0U;

  memset(&acceleration, 0, sizeof(acceleration));
  memset(&angular_rate, 0, sizeof(angular_rate));

  Demo_DisplayClear();
  Demo_ScrollSentence((uint8_t *)" MOTION AND GYROSCOPE DEMO ", 1, SCROLL_SPEED_MEDIUM);
  Demo_ClearTextArea();
  Demo_ResetStableText();

  status = BSP_MOTION_SENSOR_Init(0U, MOTION_SENSOR_FUNCTION_ACCELERO | MOTION_SENSOR_FUNCTION_GYRO);
  if (status != BSP_ERROR_NONE)
  {
    Sensor_DisplayError(" MOTION INIT ERROR ");
    return;
  }

  if (BSP_MOTION_SENSOR_ReadID(0U, &sensor_id) != BSP_ERROR_NONE)
  {
    Sensor_DisplayError(" MOTION READ ERR ");
    (void)BSP_MOTION_SENSOR_DeInit(0U);
    return;
  }

  if (sensor_id != LSM6DSV16X_ID)
  {
    Sensor_DisplayError(" MOTION ID ERROR ");
    (void)BSP_MOTION_SENSOR_DeInit(0U);
    return;
  }

  while (Sensor_DemoExitRequested() == 0U)
  {
    joystickstatus = BSP_JOY_GetState(JOY1);
    if (joystickstatus == JOY_SEL)
    {
      display_gyro ^= 1U;
      Demo_ClearTextArea();
      Demo_ResetStableText();
      HAL_Delay(300);
    }

    if (display_gyro == 0U)
    {
      if (BSP_MOTION_SENSOR_GetAxes(0U, MOTION_SENSOR_FUNCTION_ACCELERO, &acceleration) != BSP_ERROR_NONE)
      {
        Sensor_DisplayError(" MOTION READ ERR ");
        break;
      }
      /* Change to acceleration.y_axes or acceleration.z_axes depending on what needs
      to be displayed */
      (void)sprintf((char *)msg, "AX %+08ld", (long)acceleration.x_axes);
    }
    else
    {
      if (BSP_MOTION_SENSOR_GetAxes(0U, MOTION_SENSOR_FUNCTION_GYRO, &angular_rate) != BSP_ERROR_NONE)
      {
        Sensor_DisplayError(" MOTION READ ERR ");
        break;
      }
      /* Change to angular_rate.x_axes or angular_rate.y_axes depending on what needs
      to be displayed */
      (void)sprintf((char *)msg, "GZ %+08ld", (long)angular_rate.z_axes);
    }
    Demo_DrawCenteredStringStable(msg);
    HAL_Delay(100);
  }

  (void)BSP_MOTION_SENSOR_DeInit(0U);
}

/**
  * @brief  TFT display graphics demonstration.
  * @param  None
  * @retval None
  */
void TFTDisplay_demo(void)
{
  uint32_t x_size = 0U;
  uint32_t y_size = 0U;
  uint32_t step = 0U;
  uint32_t colors[] = {
    LCD_COLOR_RGB565_RED,
    LCD_COLOR_RGB565_GREEN,
    LCD_COLOR_RGB565_BLUE,
    LCD_COLOR_RGB565_YELLOW,
    LCD_COLOR_RGB565_MAGENTA,
    LCD_COLOR_RGB565_CYAN
  };

  Demo_DisplayClear();
  Demo_ScrollSentence((uint8_t *)" TFT COLOR AND GEOMETRY DEMO ", 1, SCROLL_SPEED_MEDIUM);
  (void)BSP_LCD2_GetXSize(0, &x_size);
  (void)BSP_LCD2_GetYSize(0, &y_size);
  if (y_size > 360U)
  {
    y_size = 360U;
  }
  while (Sensor_DemoExitRequested() == 0U)
  {
    uint32_t color = colors[step % (sizeof(colors) / sizeof(colors[0]))];
    uint32_t inset = 60U + ((step * 12U) % 72U);
    uint32_t rectangle_width = x_size - (2U * inset);
    uint32_t rectangle_height = y_size - (2U * inset);

    (void)BSP_LCD2_DisplayClear(0, LCD_COLOR_RGB565_BLACK);
    (void)BSP_LCD2_FillRect(0, inset, inset, rectangle_width, rectangle_height, color);
    (void)BSP_LCD2_DrawHLine(0, 0U, y_size / 2U, x_size, LCD_COLOR_RGB565_WHITE);
    (void)BSP_LCD2_DrawVLine(0, x_size / 2U, 0U, y_size, LCD_COLOR_RGB565_WHITE);

    step++;
    HAL_Delay(300);
  }

}

/**
  * @brief  Time-of-Flight (VL53L8CX) ranging demonstration.
  * @param  None
  * @retval None
  */
void TimeOfFlightSensor_demo(void)
{
  static VL53L8CX_ProfileConfig_t profile;
  static VL53L8CX_Result_t result;
  uint32_t tof_id = 0U;
  uint8_t tof_started = 0U;

  Demo_DisplayClear();
  Demo_ScrollSentence((uint8_t *)" 4X4 TIME OF FLIGHT RANGING DEMO ", 1, SCROLL_SPEED_MEDIUM);

  memset(&profile, 0, sizeof(profile));

  profile.RangingProfile = VL53L8CX_PROFILE_4x4_CONTINUOUS;
  profile.TimingBudget = 20U;
  profile.Frequency = 10U;
  profile.EnableAmbient = 1U;
  profile.EnableSignal = 1U;

  Demo_DisplayClear();
  Demo_ScrollSentence((uint8_t *)" INIT STARTED ", 1, SCROLL_SPEED_MEDIUM);

  if (BSP_RANGING_Init(0U) != BSP_ERROR_NONE)
  {
    Sensor_DisplayError("TOF ERR: Init");
    return;
  }

  if (BSP_RANGING_ReadID(0U, &tof_id) != BSP_ERROR_NONE)
  {
    Sensor_DisplayError("TOF ERR: ReadID");
    (void)BSP_RANGING_DeInit(0U);
    return;
  }

  if (tof_id != VL53L8CX_ID)
  {
    (void)sprintf((char *)msg, "TOF ID 0x%08lX", (unsigned long)tof_id);
    Demo_DisplayString(msg);
    Sensor_DisplayError("TOF ERR: ID MISMATCH");
    (void)BSP_RANGING_DeInit(0U);
    return;
  }

  if (BSP_RANGING_ConfigProfile(0U, &profile) != BSP_ERROR_NONE)
  {
    Sensor_DisplayError("TOF ERR: ConfigProfile");
    (void)BSP_RANGING_DeInit(0U);
    return;
  }

  Demo_DisplayClear();
  Demo_ScrollSentence((uint8_t *)" MEASURING DISTANCE", 1, SCROLL_SPEED_MEDIUM);

  if (BSP_RANGING_Start(0U, VL53L8CX_MODE_BLOCKING_CONTINUOUS) != BSP_ERROR_NONE)
  {
    Sensor_DisplayError("TOF ERR: Start");
    (void)BSP_RANGING_DeInit(0U);
    return;
  }

  tof_started = 1U;
  HAL_Delay(1000U);
  Demo_ClearTextArea();

  while (Sensor_DemoExitRequested() == 0U)
  {
    uint8_t has_valid_target = 0U;
    uint32_t min_distance = 0xFFFFFFFFU;
    uint32_t zone_index;

    memset(&result, 0, sizeof(result));

    if (BSP_RANGING_GetDistance(0U, &result) != BSP_ERROR_NONE)
    {
      Sensor_DisplayError(" TOF READ ERROR ");
      break;
    }

    for (zone_index = 0U; zone_index < result.NumberOfZones; zone_index++)
    {
      if ((result.ZoneResult[zone_index].NumberOfTargets > 0U) &&
          (result.ZoneResult[zone_index].Status[0] == 0U))
      {
        has_valid_target = 1U;
        if (result.ZoneResult[zone_index].Distance[0] < min_distance)
        {
          min_distance = result.ZoneResult[zone_index].Distance[0];
        }
      }
    }

    {
      char disp[7];

      if (has_valid_target != 0U)
      {
        uint32_t d = min_distance;
        if (d > 9999U)
        {
          d = 9999U;
        }
        (void)sprintf(disp, "%04lumm", (unsigned long)d);
      }
      else
      {
        (void)sprintf(disp, "----mm");
      }

      Demo_DrawCenteredString((uint8_t *)disp);
    }

    HAL_Delay(200U);
  }

  if (tof_started != 0U)
  {
    (void)BSP_RANGING_Stop(0U);
  }
  (void)BSP_RANGING_DeInit(0U);
}
