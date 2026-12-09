/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file         stm32u3xx_hal_msp.c
  * @brief        This file provides code for the MSP Initialization
  *               and de-Initialization codes.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2024 STMicroelectronics.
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
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN TD */

/* USER CODE END TD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN Define */

/* USER CODE END Define */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN Macro */

/* USER CODE END Macro */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* External functions --------------------------------------------------------*/
/* USER CODE BEGIN ExternalFunctions */

/* USER CODE END ExternalFunctions */

/* USER CODE BEGIN 0 */

/* USER CODE END 0 */
/**
  * Initializes the Global MSP.
  */
void HAL_MspInit(void)
{

  /* USER CODE BEGIN MspInit 0 */
  __HAL_RCC_SYSCFG_CLK_ENABLE();
  __HAL_RCC_RTCAPB_CLK_ENABLE();
  /* USER CODE END MspInit 0 */

  __HAL_RCC_PWR_CLK_ENABLE();

  /* System interrupt init*/

  /* USER CODE BEGIN MspInit 1 */

  /* USER CODE END MspInit 1 */
}

/**
  * @brief I3C MSP Initialization
  * This function configures the hardware resources used in this example
  * @param hi3c: I3C handle pointer
  * @retval None
  */
void HAL_I3C_MspInit(I3C_HandleTypeDef* hi3c)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  RCC_PeriphCLKInitTypeDef PeriphClkInit = {0};
  if(hi3c->Instance==I3C2)
  {
    /* USER CODE BEGIN I3C2_MspInit 0 */

    /* USER CODE END I3C2_MspInit 0 */

  /** Initializes the peripherals clock
  */
    PeriphClkInit.PeriphClockSelection = RCC_PERIPHCLK_I3C2;
    PeriphClkInit.I3c2ClockSelection = RCC_I3C2CLKSOURCE_MSIK;
    if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInit) != HAL_OK)
    {
      Error_Handler();
    }

    /* Peripheral clock enable */
    __HAL_RCC_I3C2_CLK_ENABLE();

    __HAL_RCC_GPIOB_CLK_ENABLE();
    /**I3C2 GPIO Configuration
    PB13     ------> I3C2_SCL
    PB14     ------> I3C2_SDA
    */
    GPIO_InitStruct.Pin = GPIO_PIN_13|GPIO_PIN_14;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
    GPIO_InitStruct.Alternate = GPIO_AF6_I3C2;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

    /* I3C2 interrupt Init */
    HAL_NVIC_SetPriority(I3C2_EV_IRQn, 0, 0);
    HAL_NVIC_EnableIRQ(I3C2_EV_IRQn);
    HAL_NVIC_SetPriority(I3C2_ER_IRQn, 0, 0);
    HAL_NVIC_EnableIRQ(I3C2_ER_IRQn);
    /* USER CODE BEGIN I3C2_MspInit 1 */

    /* USER CODE END I3C2_MspInit 1 */

  }

}

/**
  * @brief I3C MSP De-Initialization
  * This function freeze the hardware resources used in this example
  * @param hi3c: I3C handle pointer
  * @retval None
  */
void HAL_I3C_MspDeInit(I3C_HandleTypeDef* hi3c)
{
  if(hi3c->Instance==I3C2)
  {
    /* USER CODE BEGIN I3C2_MspDeInit 0 */

    /* USER CODE END I3C2_MspDeInit 0 */
    /* Peripheral clock disable */
    __HAL_RCC_I3C2_CLK_DISABLE();

    /**I3C2 GPIO Configuration
    PB13     ------> I3C2_SCL
    PB14     ------> I3C2_SDA
    */
    HAL_GPIO_DeInit(GPIOB, GPIO_PIN_13|GPIO_PIN_14);

    /* I3C2 interrupt DeInit */
    HAL_NVIC_DisableIRQ(I3C2_EV_IRQn);
    HAL_NVIC_DisableIRQ(I3C2_ER_IRQn);
    /* USER CODE BEGIN I3C2_MspDeInit 1 */

    /* USER CODE END I3C2_MspDeInit 1 */
  }

}

/* USER CODE BEGIN 1 */

/* USER CODE END 1 */
