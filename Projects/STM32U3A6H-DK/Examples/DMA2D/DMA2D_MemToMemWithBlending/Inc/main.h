/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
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

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32u3xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "stm32u3a6h_discovery_lcd.h"
#include "stm32u3a6h_discovery.h"
#include "lcd.h"
#include <string.h>
/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */

/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define LED_GREEN_Pin GPIO_PIN_1
#define LED_GREEN_GPIO_Port GPIOE
#define LED_BLUE_Pin GPIO_PIN_2
#define LED_BLUE_GPIO_Port GPIOE
#define LED_RED_Pin GPIO_PIN_5
#define LED_RED_GPIO_Port GPIOF
#define LCD_RESET_N_Pin GPIO_PIN_11
#define LCD_RESET_N_GPIO_Port GPIOF
#define LCD_BACKLIGHT_N_Pin GPIO_PIN_11
#define LCD_BACKLIGHT_N_GPIO_Port GPIOE
#define LCD_TE_Pin GPIO_PIN_13
#define LCD_TE_GPIO_Port GPIOF

/* USER CODE BEGIN Private defines */
#define LAYER_SIZE_X      240
#define LAYER_SIZE_Y      130
#define LAYER_BYTE_PER_PIXEL  2


#define LCD_FRAME_BUFFER  ((uint32_t)lcd_frame_buffer)


#define WVGA_RES_X  480
#define WVGA_RES_Y  272

#define ARGB8888_BYTE_PER_PIXEL  4
#define RGB565_BYTE_PER_PIXEL    2

extern uint16_t lcd_frame_buffer[LAYER_SIZE_X * LAYER_SIZE_Y];
/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
