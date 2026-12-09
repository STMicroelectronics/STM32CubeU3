/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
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
#include "gfxpand_gen_qoi_argb8888_128x128_input.h"
#include "gfxpand_gen_qoi_argb8888_128x128_output.h"
#include <string.h>
#include <stdio.h>
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

GFXPAND_HandleTypeDef hgfxpand;
DMA_HandleTypeDef handle_GPDMA1_Channel1;
DMA_HandleTypeDef handle_GPDMA1_Channel0;

/* USER CODE BEGIN PV */
/* Flags updated by GFXPAND callbacks. */
static volatile uint32_t gfxpand_conversion_complete;
static volatile uint32_t gfxpand_conversion_error;

/* Output buffer holding the decompressed ARGB8888 image. */
static __ALIGNED(32) uint32_t gfxpand_output_words[GFXPAND_QOI_ARGB8888_128X128_OUTPUT_SIZE_WORDS];
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPDMA1_Init(void);
static void MX_GFXPAND_Init(void);
static void MX_ICACHE_Init(void);
/* USER CODE BEGIN PFP */
static void GFXPAND_PrintStatus(const char *p_message);
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
/**
  * @brief  GFXPAND transfer complete callback.
  * @param  hgfx Pointer to the GFXPAND handle
  * @retval None
  */
void HAL_GFXPAND_DataProcessingCompleteCallback(GFXPAND_HandleTypeDef *hgfx)
{
  UNUSED(hgfx);
  gfxpand_conversion_complete = 1U;
}

/**
  * @brief  GFXPAND transfer error callback.
  * @param  hgfx Pointer to the GFXPAND handle
  * @retval None
  */
void HAL_GFXPAND_ErrorCallback(GFXPAND_HandleTypeDef *hgfx)
{
  UNUSED(hgfx);
  gfxpand_conversion_error = 1U;
}

/**
  * @brief  Print a short status message on the console.
  * @param  p_message Pointer to the message string
  * @retval None
  */
static void GFXPAND_PrintStatus(const char *p_message)
{
  printf("%s\r\n", p_message);
}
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

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPDMA1_Init();
  MX_GFXPAND_Init();
  MX_ICACHE_Init();
  /* USER CODE BEGIN 2 */
  BSP_LED_Init(LED_GREEN);

  GFXPAND_PrintStatus("GFXPAND DMA example start");

  /* Clear the output buffer and reset end-of-transfer flags. */
  memset(gfxpand_output_words, 0, sizeof(gfxpand_output_words));
  gfxpand_conversion_complete = 0U;
  gfxpand_conversion_error = 0U;

  /* Start QOI to ARGB8888 processing using DMA. */
  if (HAL_GFXPAND_Convert_DMA(&hgfxpand,
                              (uint32_t *)gfxpand_qoi_128x128_input_words,
                              GFXPAND_QOI_128X128_INPUT_SIZE_WORDS,
                              gfxpand_output_words,
                              GFXPAND_QOI_ARGB8888_128X128_OUTPUT_SIZE_WORDS) != HAL_OK)
  {
    GFXPAND_PrintStatus("GFXPAND DMA launch failed");
    Error_Handler();
  }

  /* Wait until processing is completed or an error is reported. */
  while ((gfxpand_conversion_complete == 0U) && (gfxpand_conversion_error == 0U))
  {
  }

  /* Check the processing result against the golden reference buffer. */
  if ((gfxpand_conversion_error != 0U) ||
      (memcmp(gfxpand_output_words,
              gfxpand_qoi_128x128_argb8888_output_words,
              sizeof(gfxpand_output_words)) != 0))
  {
    GFXPAND_PrintStatus("GFXPAND DMA conversion mismatch");
    Error_Handler();
  }

  GFXPAND_PrintStatus("GFXPAND DMA conversion passed");
  BSP_LED_On(LED_GREEN);
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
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
  * @brief GFXPAND Initialization Function
  * @param None
  * @retval None
  */
static void MX_GFXPAND_Init(void)
{

  /* USER CODE BEGIN GFXPAND_Init 0 */

  /* USER CODE END GFXPAND_Init 0 */

  /* USER CODE BEGIN GFXPAND_Init 1 */

  /* USER CODE END GFXPAND_Init 1 */
  hgfxpand.Instance = GFXPAND1;
  hgfxpand.Init.InputFormat = GFXPAND_INPUT_FORMAT_QOI;
  hgfxpand.Init.A4RLEFRunEnable = GFXPAND_A4RLE_FRUN_DISABLE;
  hgfxpand.Init.OutputFormat = GFXPAND_OUTPUT_FORMAT_ARGB8888;
  hgfxpand.Init.ImageWidth = 128;
  hgfxpand.Init.ImageHeight = 128;
  hgfxpand.Init.IFT = GFXPAND_FIFO_THRESHOLD_32B;
  hgfxpand.Init.OFT = GFXPAND_FIFO_THRESHOLD_32B;
  hgfxpand.Init.AlphaPosition = GFXPAND_ALPHA_POSITION_REGULAR;
  hgfxpand.Init.RedBlueSwap = GFXPAND_RB_REGULAR;
  hgfxpand.Init.AlphaInverted = GFXPAND_REGULAR_ALPHA;
  if (HAL_GFXPAND_Init(&hgfxpand) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN GFXPAND_Init 2 */

  /* USER CODE END GFXPAND_Init 2 */

}

/**
  * @brief GPDMA1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPDMA1_Init(void)
{

  /* USER CODE BEGIN GPDMA1_Init 0 */

  /* USER CODE END GPDMA1_Init 0 */

  /* Peripheral clock enable */
  __HAL_RCC_GPDMA1_CLK_ENABLE();

  /* GPDMA1 interrupt Init */
    HAL_NVIC_SetPriority(GPDMA1_Channel0_IRQn, 0, 0);
    HAL_NVIC_EnableIRQ(GPDMA1_Channel0_IRQn);
    HAL_NVIC_SetPriority(GPDMA1_Channel1_IRQn, 0, 0);
    HAL_NVIC_EnableIRQ(GPDMA1_Channel1_IRQn);

  /* USER CODE BEGIN GPDMA1_Init 1 */

  /* USER CODE END GPDMA1_Init 1 */
  /* USER CODE BEGIN GPDMA1_Init 2 */

  /* USER CODE END GPDMA1_Init 2 */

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

/* USER CODE BEGIN 4 */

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
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
