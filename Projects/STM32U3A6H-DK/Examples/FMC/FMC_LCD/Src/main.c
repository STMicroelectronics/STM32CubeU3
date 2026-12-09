/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    FMC/FMC_LCD/Src/main.c
  * @author  MCD Application Team
  * @brief   This example shows how to drive the ST77916 LCD through the FMC
  *          interface on STM32U3A6H-DK.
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
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

typedef struct
{
  uint32_t color;
  uint32_t x_pos;
  uint32_t y_pos;
  uint32_t width;
  uint32_t height;
} LCD_DemoRect_t;

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define LCD_DEMO_RECT_NBR       4U
#define LCD_DEMO_FRAME_OFFSET   8U
#define LCD_DEMO_STEP_DELAY_MS  1000U
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
static uint32_t LcdXSize;
static uint32_t LcdYSize;
static uint32_t LcdId;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_ICACHE_Init(void);
/* USER CODE BEGIN PFP */
static void LCD_DemoErrorHandler(int32_t status);
static void LCD_DemoInit(void);
static void LCD_DemoDrawPattern(void);
static void LCD_DemoDrawFrame(uint32_t color);
static void LCD_DemoDrawMovingRect(uint32_t step_index);
static void LCD_DemoToggleStatusLed(void);
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */
  BSP_LED_Init(LED_GREEN);
  BSP_LED_Init(LED_BLUE);
  BSP_LED_Init(LED_RED);
  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_ICACHE_Init();
  /* USER CODE BEGIN 2 */
  LCD_DemoInit();
  LCD_DemoDrawPattern();
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    static uint32_t step_index = 0U;
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
    LCD_DemoDrawMovingRect(step_index);
    LCD_DemoToggleStatusLed();
    step_index++;
    HAL_Delay(LCD_DEMO_STEP_DELAY_MS);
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
  if (HAL_PWREx_ControlVoltageScaling(PWR_REGULATOR_VOLTAGE_SCALE2) != HAL_OK)
  {
    Error_Handler();
  }

  /** Set Flash latency before increasing MSIS
  */
  __HAL_FLASH_SET_LATENCY(FLASH_LATENCY_2);

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_MSIS;
  RCC_OscInitStruct.MSISState = RCC_MSI_ON;
  RCC_OscInitStruct.MSISSource = RCC_MSI_RC0;
  RCC_OscInitStruct.MSISDiv = RCC_MSI_DIV2;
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

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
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

  /** Enable instruction cache (default 2-ways set associative cache)
  */
  if (HAL_ICACHE_Enable() != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN ICACHE_Init 2 */

  /* USER CODE END ICACHE_Init 2 */

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  /* USER CODE BEGIN MX_GPIO_Init_1 */

  /* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOE_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOF_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOE, LED_GREEN_Pin|LED_BLUE_Pin|LCD_BACKLIGHT_N_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(LED_RED_GPIO_Port, LED_RED_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(LCD_RESET_N_GPIO_Port, LCD_RESET_N_Pin, GPIO_PIN_SET);

  /*Configure GPIO pins : LED_GREEN_Pin LED_BLUE_Pin */
  GPIO_InitStruct.Pin = LED_GREEN_Pin|LED_BLUE_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOE, &GPIO_InitStruct);

  /*Configure GPIO pin : PA13 */
  GPIO_InitStruct.Pin = GPIO_PIN_13;
  GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  GPIO_InitStruct.Alternate = GPIO_AF0_SWJ;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pin : PA14 */
  GPIO_InitStruct.Pin = GPIO_PIN_14;
  GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
  GPIO_InitStruct.Pull = GPIO_PULLDOWN;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  GPIO_InitStruct.Alternate = GPIO_AF0_SWJ;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pins : LED_RED_Pin LCD_RESET_N_Pin */
  GPIO_InitStruct.Pin = LED_RED_Pin|LCD_RESET_N_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOF, &GPIO_InitStruct);

  /*Configure GPIO pin : LCD_BACKLIGHT_N_Pin */
  GPIO_InitStruct.Pin = LCD_BACKLIGHT_N_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_MEDIUM;
  HAL_GPIO_Init(LCD_BACKLIGHT_N_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pin : LCD_TE_Pin */
  GPIO_InitStruct.Pin = LCD_TE_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(LCD_TE_GPIO_Port, &GPIO_InitStruct);

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */
/**
  * @brief  Check the BSP LCD status and enter error state on failure.
  * @param  status BSP status.
  * @retval None
  */
static void LCD_DemoErrorHandler(int32_t status)
{
  if (status != BSP_ERROR_NONE)
  {
    Error_Handler();
  }
}

/**
  * @brief  Initialize the ST77916 LCD through the BSP FMC bus path.
  * @retval None
  */
static void LCD_DemoInit(void)
{
  int32_t status;
  
  status = BSP_LCD2_Init(0, LCD_ORIENTATION_LANDSCAPE);
  LCD_DemoErrorHandler(status);

  status = BSP_LCD2_DisplayOn(0);
  LCD_DemoErrorHandler(status);
  
  status = BSP_LCD2_ReadID(0, &LcdId);
  LCD_DemoErrorHandler(status);
  
  status = BSP_LCD2_GetXSize(0, &LcdXSize);
  LCD_DemoErrorHandler(status);
  
  status = BSP_LCD2_GetYSize(0, &LcdYSize);
  LCD_DemoErrorHandler(status);
  
  status = BSP_LCD2_DisplayClear(0, LCD_COLOR_RGB565_BLACK);
  LCD_DemoErrorHandler(status);
  
  /* Quick test: write a single pixel to verify GRAM access */
  status = BSP_LCD2_WritePixel(0, 10U, 10U, LCD_COLOR_RGB565_RED);
  if (status != BSP_ERROR_NONE)
  {
    BSP_LED_On(LED_BLUE);  /* Pixel write failed after clear */
    Error_Handler();
  }
}

/**
  * @brief  Draw a static pattern with FMC write accesses to the LCD GRAM.
  * @retval None
  */
static void LCD_DemoDrawPattern(void)
{
  uint32_t half_x;
  uint32_t half_y;
  uint32_t width_left;
  uint32_t width_right;
  uint32_t height_top;
  uint32_t height_bottom;
  uint32_t center_x;
  uint32_t center_y;

  half_x = LcdXSize / 2U;
  half_y = LcdYSize / 2U;
  width_left = half_x;
  width_right = LcdXSize - half_x;
  height_top = half_y;
  height_bottom = LcdYSize - half_y;

  LCD_DemoErrorHandler(BSP_LCD2_FillRect(0, 0U, 0U, width_left, height_top,
                                         LCD_COLOR_RGB565_ST_BLUE));
  LCD_DemoErrorHandler(BSP_LCD2_FillRect(0, half_x, 0U, width_right, height_top,
                                         LCD_COLOR_RGB565_ST_GREEN_LIGHT));
  LCD_DemoErrorHandler(BSP_LCD2_FillRect(0, 0U, half_y, width_left, height_bottom,
                                         LCD_COLOR_RGB565_ST_GRAY_LIGHT));
  LCD_DemoErrorHandler(BSP_LCD2_FillRect(0, half_x, half_y, width_right, height_bottom,
                                         LCD_COLOR_RGB565_ST_BLUE_DARK));

  center_x = LcdXSize / 2U;
  center_y = LcdYSize / 2U;

  LCD_DemoDrawFrame(LCD_COLOR_RGB565_WHITE);
  LCD_DemoErrorHandler(BSP_LCD2_DrawHLine(0, LCD_DEMO_FRAME_OFFSET, center_y,
                                          (LcdXSize - (2U * LCD_DEMO_FRAME_OFFSET)) + 1U,
                                          LCD_COLOR_RGB565_YELLOW));
  LCD_DemoErrorHandler(BSP_LCD2_DrawVLine(0, center_x, LCD_DEMO_FRAME_OFFSET,
                                          (LcdYSize - (2U * LCD_DEMO_FRAME_OFFSET)) + 1U,
                                          LCD_COLOR_RGB565_YELLOW));
}

/**
  * @brief  Draw a rectangular frame around the visible area.
  * @param  color RGB565 color.
  * @retval None
  */
static void LCD_DemoDrawFrame(uint32_t color)
{
  uint32_t width;
  uint32_t height;

  width = (LcdXSize - (2U * LCD_DEMO_FRAME_OFFSET)) + 1U;
  height = (LcdYSize - (2U * LCD_DEMO_FRAME_OFFSET)) + 1U;

  LCD_DemoErrorHandler(BSP_LCD2_DrawHLine(0, LCD_DEMO_FRAME_OFFSET, LCD_DEMO_FRAME_OFFSET, width, color));
  LCD_DemoErrorHandler(BSP_LCD2_DrawHLine(0, LCD_DEMO_FRAME_OFFSET, LcdYSize - LCD_DEMO_FRAME_OFFSET, width, color));
  LCD_DemoErrorHandler(BSP_LCD2_DrawVLine(0, LCD_DEMO_FRAME_OFFSET, LCD_DEMO_FRAME_OFFSET, height, color));
  LCD_DemoErrorHandler(BSP_LCD2_DrawVLine(0, LcdXSize - (LCD_DEMO_FRAME_OFFSET+30), LCD_DEMO_FRAME_OFFSET, height, color));
}

/**
  * @brief  Move a small rectangle to show repeated FMC GRAM write cycles.
  * @param  step_index Animation step.
  * @retval None
  */
static void LCD_DemoDrawMovingRect(uint32_t step_index)
{
  uint32_t rect_x;
  uint32_t rect_y;
  uint32_t rect_size;
  uint32_t x_span;
  uint32_t y_span;

  rect_size = 32U;
  x_span = LcdXSize - (2U * LCD_DEMO_FRAME_OFFSET);
  y_span = LcdYSize - (2U * LCD_DEMO_FRAME_OFFSET);

  if (x_span <= rect_size)
  {
    rect_x = LCD_DEMO_FRAME_OFFSET;
  }
  else
  {
    rect_x = LCD_DEMO_FRAME_OFFSET + ((step_index * 24U) % (x_span - rect_size));
  }

  if (y_span <= rect_size)
  {
    rect_y = LCD_DEMO_FRAME_OFFSET;
  }
  else
  {
    rect_y = LCD_DEMO_FRAME_OFFSET + ((step_index * 16U) % (y_span - rect_size));
  }

  LCD_DemoDrawPattern();
  LCD_DemoErrorHandler(BSP_LCD2_FillRect(0, rect_x, rect_y, rect_size, rect_size, LCD_COLOR_RGB565_ORANGE));
  LCD_DemoErrorHandler(BSP_LCD2_WritePixel(0, rect_x, rect_y, LCD_COLOR_RGB565_RED));
  LCD_DemoErrorHandler(BSP_LCD2_WritePixel(0, rect_x + rect_size - 1U, rect_y, LCD_COLOR_RGB565_RED));
  LCD_DemoErrorHandler(BSP_LCD2_WritePixel(0, rect_x, rect_y + rect_size - 1U, LCD_COLOR_RGB565_RED));
  LCD_DemoErrorHandler(BSP_LCD2_WritePixel(0, rect_x + rect_size - 1U, rect_y + rect_size - 1U,
                                           LCD_COLOR_RGB565_RED));
}

/**
  * @brief  Toggle the status LED after one LCD refresh sequence.
  * @retval None
  */
static void LCD_DemoToggleStatusLed(void)
{
  BSP_LED_Toggle(LED_GREEN);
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
  __disable_irq();
  while (1)
  {
    BSP_LED_On(LED_RED);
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
  UNUSED(file);
  UNUSED(line);
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
