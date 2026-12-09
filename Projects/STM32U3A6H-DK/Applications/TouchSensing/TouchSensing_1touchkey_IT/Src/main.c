/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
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
#include "main.h"
#include "touchsensing.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "tsl.h"
#include "stm32u3a6h_discovery.h"
#define USE_LCD (1)
#if USE_LCD > 0
#include "stm32u3a6h_discovery_lcd.h"
#endif /* USE_LCD > 0 */

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#if USE_LCD > 0
#define TFT_CHAR_WIDTH       18U
#define TFT_CHAR_HEIGHT      21U
#define TFT_TITLE_Y          145U
#define TFT_SUBTITLE_Y       175U
#define TFT_STATUS_Y         225U
#endif /* USE_LCD > 0 */
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

TSC_HandleTypeDef htsc;

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_ICACHE_Init(void);
static void MX_TSC_Init(void);
/* USER CODE BEGIN PFP */

void Process_Sensors(tsl_user_status_t status);
#if USE_LCD > 0
static void TFT_Init(void);
static void TFT_DisplayChar(uint32_t x, uint32_t y, char character);
static void TFT_DrawCenteredString(uint8_t *text, uint32_t y, uint32_t color);
static void TFT_DisplayTouchState(uint8_t detected);
#endif /* USE_LCD > 0 */
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

#if USE_LCD > 0
static const uint8_t TFT_Font[37][5] =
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
  {0x00,0x00,0x00,0x00,0x00}
};

static uint32_t TFT_TextColor = LCD_COLOR_RGB565_WHITE;
static uint8_t TFT_PreviousTouchState = 0xFFU;

/**
  * @brief  Draw one character using the local 5x7 TFT font.
  * @param  x Horizontal character position in pixels.
  * @param  y Vertical character position in pixels.
  * @param  character Character to draw.
  * @retval None
  */
static void TFT_DisplayChar(uint32_t x, uint32_t y, char character)
{
  uint32_t index;
  uint32_t column;
  uint32_t row;

  if ((character >= '0') && (character <= '9'))
  {
    index = (uint32_t)(character - '0');
  }
  else if ((character >= 'A') && (character <= 'Z'))
  {
    index = (uint32_t)(character - 'A' + 10);
  }
  else
  {
    index = 36U;
  }

  (void)BSP_LCD2_FillRect(0, x, y, TFT_CHAR_WIDTH - 3U, TFT_CHAR_HEIGHT,
                          LCD_COLOR_RGB565_BLACK);

  for (column = 0U; column < 5U; column++)
  {
    for (row = 0U; row < 7U; row++)
    {
      if ((TFT_Font[index][column] & (1U << row)) != 0U)
      {
        (void)BSP_LCD2_FillRect(0, x + (column * 3U), y + (row * 3U), 3U, 3U,
                                TFT_TextColor);
      }
    }
  }
}

/**
  * @brief  Draw a centered string on the TFT LCD.
  * @param  text Null-terminated text to draw.
  * @param  y Vertical text position in pixels.
  * @param  color RGB565 text color.
  * @retval None
  */
static void TFT_DrawCenteredString(uint8_t *text, uint32_t y, uint32_t color)
{
  uint32_t length = 0U;
  uint32_t index;
  uint32_t x;

  while ((text[length] != '\0') && (length < 20U))
  {
    length++;
  }

  TFT_TextColor = color;
  x = (LCD_DEFAULT_WIDTH - (length * TFT_CHAR_WIDTH)) / 2U;
  for (index = 0U; index < length; index++)
  {
    TFT_DisplayChar(x + (index * TFT_CHAR_WIDTH), y, (char)text[index]);
  }
}

/**
  * @brief  Initialize and clear the TFT LCD.
  * @param  None
  * @retval None
  */
static void TFT_Init(void)
{
  if (BSP_LCD2_Init(0, LCD_ORIENTATION_PORTRAIT) != BSP_ERROR_NONE)
  {
    Error_Handler();
  }

  (void)BSP_LCD2_SetBrightness(0, 80U);
  (void)BSP_LCD2_DisplayClear(0, LCD_COLOR_RGB565_BLACK);
  (void)BSP_LCD2_DisplayOn(0);
  TFT_DrawCenteredString((uint8_t *)"TOUCHSENSING", TFT_TITLE_Y, LCD_COLOR_RGB565_CYAN);
  TFT_DrawCenteredString((uint8_t *)"IT APPLICATION", TFT_SUBTITLE_Y, LCD_COLOR_RGB565_CYAN);
}

/**
  * @brief  Display the current touchkey state on the TFT LCD.
  * @param  detected Touch detection state.
  * @retval None
  */
static void TFT_DisplayTouchState(uint8_t detected)
{
  if (detected == TFT_PreviousTouchState)
  {
    return;
  }

  (void)BSP_LCD2_FillRect(0, 0U, TFT_STATUS_Y, LCD_DEFAULT_WIDTH, TFT_CHAR_HEIGHT,
                          LCD_COLOR_RGB565_BLACK);
  if (detected != 0U)
  {
    TFT_DrawCenteredString((uint8_t *)"DETECT", TFT_STATUS_Y, LCD_COLOR_RGB565_GREEN);
  }
  else
  {
    TFT_DrawCenteredString((uint8_t *)"RELEASE", TFT_STATUS_Y, LCD_COLOR_RGB565_RED);
  }
  TFT_PreviousTouchState = detected;
}
#endif /* USE_LCD > 0 */

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */
  tsl_user_status_t tsl_status;

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_ICACHE_Init();
  MX_TSC_Init();
  MX_TOUCHSENSING_Init();
  /* USER CODE BEGIN 2 */

  /* LEDs Initialisation */
  BSP_LED_Init(LED1);
  BSP_LED_Init(LED3);
  BSP_LED_Init(LED2);

  /* Just to indicate the fw is alive... */
  BSP_LED_On(LED1);
  BSP_LED_On(LED3);
  BSP_LED_On(LED2);

#if USE_LCD > 0
  /* Configure TFT LCD */
  TFT_Init();
#endif /* USE_LCD > 0 */

  BSP_LED_Off(LED1);
  BSP_LED_Off(LED3);
  BSP_LED_Off(LED2);

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* Execute STMTouch Driver state machine */
    tsl_status = tsl_user_Exec_IT();
    if (tsl_status != TSL_USER_STATUS_BUSY)
    {
      Process_Sensors(tsl_status);

      /* Add a delay of 10 ms, for efficiency of the debounce to prevent false detection,
         for example during FTP (Fast Transient Burst) */
      HAL_Delay(10);
    }
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the System Power Supply
  */
  if (HAL_PWREx_ConfigSupply(PWR_SMPS_SUPPLY) != HAL_OK)
  {
    Error_Handler();
  }

  /** Enable Epod Booster
  */
  if (HAL_RCCEx_EpodBoosterClkConfig(RCC_EPODBOOSTER_SOURCE_MSIS, RCC_EPODBOOSTER_DIV1) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_PWREx_EnableEpodBooster() != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure the main internal regulator output voltage
  */
  if (HAL_PWREx_ControlVoltageScaling(PWR_REGULATOR_VOLTAGE_SCALE1) != HAL_OK)
  {
    Error_Handler();
  }

  /** Set Flash latency before increasing MSIS
  */
  __HAL_FLASH_SET_LATENCY(FLASH_LATENCY_3);

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_MSIS;
  RCC_OscInitStruct.MSISState = RCC_MSI_ON;
  RCC_OscInitStruct.MSISSource = RCC_MSI_RC0;
  RCC_OscInitStruct.MSISDiv = RCC_MSI_DIV1;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2
                              |RCC_CLOCKTYPE_PCLK3;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_MSIS;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB3CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_3) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief ICACHE Initialization Function
  * @param None
  * @retval None
  */
static void MX_ICACHE_Init(void)
{

  /* USER CODE BEGIN ICACHE_Init 0 */

  /* USER CODE END ICACHE_Init 0 */

  /* USER CODE BEGIN ICACHE_Init 1 */

  /* USER CODE END ICACHE_Init 1 */

  /** Enable instruction cache in 1-way (direct mapped cache)
  */
  if (HAL_ICACHE_ConfigAssociativityMode(ICACHE_1WAY) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_ICACHE_Enable() != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN ICACHE_Init 2 */

  /* USER CODE END ICACHE_Init 2 */

}

/**
  * @brief TSC Initialization Function
  * @param None
  * @retval None
  */
static void MX_TSC_Init(void)
{

  /* USER CODE BEGIN TSC_Init 0 */

  /* USER CODE END TSC_Init 0 */

  /* USER CODE BEGIN TSC_Init 1 */

  /* USER CODE END TSC_Init 1 */

  /** Configure the TSC peripheral
  */
  htsc.Instance = TSC;
  htsc.Init.CTPulseHighLength = TSC_CTPH_9CYCLES;
  htsc.Init.CTPulseLowLength = TSC_CTPL_9CYCLES;
  htsc.Init.SpreadSpectrum = DISABLE;
  htsc.Init.SpreadSpectrumDeviation = 1;
  htsc.Init.SpreadSpectrumPrescaler = TSC_SS_PRESC_DIV1;
  htsc.Init.PulseGeneratorPrescaler = TSC_PG_PRESC_DIV16;
  htsc.Init.MaxCountValue = TSC_MCV_16383;
  htsc.Init.IODefaultMode = TSC_IODEF_OUT_PP_LOW;
  htsc.Init.SynchroPinPolarity = TSC_SYNC_POLARITY_FALLING;
  htsc.Init.AcquisitionMode = TSC_ACQ_MODE_NORMAL;
  htsc.Init.MaxCountInterrupt = DISABLE;
  htsc.Init.ChannelIOs = TSC_GROUP6_IO2;
  htsc.Init.ShieldIOs = TSC_GROUP1_IO1;
  htsc.Init.SamplingIOs = TSC_GROUP1_IO2|TSC_GROUP6_IO1;
  if (HAL_TSC_Init(&htsc) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TSC_Init 2 */

  /* USER CODE END TSC_Init 2 */

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  /* USER CODE BEGIN MX_GPIO_Init_1 */

  /* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOD_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /* USER CODE BEGIN MX_GPIO_Init_2 */
  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */

/**
   * @brief  Display sensors information on LEDs and TFT LCD
  * @param  status TSL user status
  * @retval None
  */
void Process_Sensors(tsl_user_status_t status)
{
  /* LED3 is ON when TS1 on board is touched */
  if ((MyTKeys[0].p_Data->StateId == TSL_STATEID_DETECT) ||
      (MyTKeys[0].p_Data->StateId == TSL_STATEID_TOUCH))
  {
    BSP_LED_On(LED3);
#if USE_LCD > 0
    TFT_DisplayTouchState(1U);
#endif /* USE_LCD > 0 */
  }
  else
  {
    BSP_LED_Off(LED3);
#if USE_LCD > 0
    TFT_DisplayTouchState(0U);
#endif /* USE_LCD > 0 */
  }

  /* ECS information */
  switch (status)
  {
    case TSL_USER_STATUS_OK_ECS_OFF:
      BSP_LED_Off(LED1);
      break;
    case TSL_USER_STATUS_OK_ECS_ON:
      BSP_LED_Toggle(LED1);
      break;
    default:
      break;
  }
}

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @param None
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
    BSP_LED_Toggle(LED2);
    HAL_Delay(200);
  }
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  while (1)
  {
  }
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
