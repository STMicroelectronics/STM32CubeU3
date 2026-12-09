/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    XSPI/XSPI_NOR_ReadWrite_DMA_DTR/Src/main.c
  * @author  MCD Application Team
  * @brief   XSPI NOR DMA read/write example in octal DTR mode.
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

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

XSPI_HandleTypeDef hxspi1;
DMA_HandleTypeDef handle_GPDMA1_Channel1;
DMA_HandleTypeDef handle_GPDMA1_Channel0;

/* USER CODE BEGIN PV */
/* Buffer used for transmission */
static uint8_t TxBuffer[BUFFER_SIZE];

/* Buffer used for reception */
static uint8_t RxBuffer[BUFFER_SIZE];

static __IO uint8_t CommandCompleted;
static __IO uint8_t TxCompleted;
static __IO uint8_t RxCompleted;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_GPDMA1_Init(void);
static void MX_ICACHE_Init(void);
static void MX_OCTOSPI1_Init(void);
/* USER CODE BEGIN PFP */
static void XSPI_ConfigCommand(XSPI_RegularCmdTypeDef *command, uint32_t instruction,
                               uint32_t instruction_mode, uint32_t instruction_width,
                               uint32_t instruction_dtr_mode, uint32_t address_mode,
                               uint32_t address_width, uint32_t address_dtr_mode,
                               uint32_t data_mode, uint32_t data_dtr_mode,
                               uint32_t data_length, uint32_t dummy_cycles);
static void XSPI_ResetMemory(XSPI_HandleTypeDef *hxspi);
static void XSPI_SendResetSequence(XSPI_HandleTypeDef *hxspi, uint32_t instruction_mode,
                                   uint32_t instruction_width, uint32_t instruction_dtr_mode,
                                   uint32_t reset_enable_instruction, uint32_t reset_memory_instruction);
static void XSPI_EnterOctalDTRMode(XSPI_HandleTypeDef *hxspi);
static void XSPI_WriteEnableSPI(XSPI_HandleTypeDef *hxspi);
static void XSPI_WriteConfigRegisterSPI(XSPI_HandleTypeDef *hxspi, uint32_t address, uint8_t value);
static void XSPI_AutoPollingMemReadySPI(XSPI_HandleTypeDef *hxspi);
static void XSPI_WriteEnable(XSPI_HandleTypeDef *hxspi);
static void XSPI_AutoPollingMemReady(XSPI_HandleTypeDef *hxspi);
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
  XSPI_RegularCmdTypeDef command = {0};
  uint32_t address = 0U;
  uint32_t index;
  uint32_t error_count;
  uint32_t step = 0U;
  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */
  /* Initialize LEDs used to report the example status. */
  BSP_LED_Init(LED_GREEN);
  BSP_LED_Init(LED_RED);

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_GPDMA1_Init();
  MX_ICACHE_Init();
  MX_OCTOSPI1_Init();
  /* USER CODE BEGIN 2 */
  /* Initialize transmission and reception buffers. */
  for (index = 0U; index < BUFFER_SIZE; index++)
  {
    TxBuffer[index] = (uint8_t)index;
    RxBuffer[index] = 0U;
  }

  /* Reset the memory and configure it in octal DTR mode. */
  XSPI_ResetMemory(&hxspi1);
  XSPI_EnterOctalDTRMode(&hxspi1);
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
    switch (step)
    {
      case 0U:
        CommandCompleted = 0U;
        error_count = 0U;

        /* Initialize transmission and reception buffers. */
        for (index = 0U; index < BUFFER_SIZE; index++)
        {
          TxBuffer[index] = (uint8_t)index;
          RxBuffer[index] = 0U;
        }

        /* Enable write operation and erase the 4-Kbyte subsector at address. */
        XSPI_WriteEnable(&hxspi1);
        XSPI_ConfigCommand(&command, IS25LX512M_OCTAL_ERASE_SUBSECTOR_4K_CMD,
                           HAL_XSPI_INSTRUCTION_8_LINES, HAL_XSPI_INSTRUCTION_16_BITS,
                           HAL_XSPI_INSTRUCTION_DTR_ENABLE, HAL_XSPI_ADDRESS_8_LINES,
                           HAL_XSPI_ADDRESS_32_BITS, HAL_XSPI_ADDRESS_DTR_ENABLE,
                           HAL_XSPI_DATA_NONE, HAL_XSPI_DATA_DTR_ENABLE, 0U, 0U);
        command.Address = address;
        if (HAL_XSPI_Command_IT(&hxspi1, &command) != HAL_OK)
        {
          Error_Handler();
        }
        step++;
        break;

      case 1U:
        if (CommandCompleted != 0U)
        {
          CommandCompleted = 0U;
          TxCompleted = 0U;

          /* Wait for erase completion, then program one page using DMA. */
          XSPI_AutoPollingMemReady(&hxspi1);
          XSPI_WriteEnable(&hxspi1);
          XSPI_ConfigCommand(&command, IS25LX512M_OCTAL_PAGE_PROGRAM_CMD,
                             HAL_XSPI_INSTRUCTION_8_LINES, HAL_XSPI_INSTRUCTION_16_BITS,
                             HAL_XSPI_INSTRUCTION_DTR_ENABLE, HAL_XSPI_ADDRESS_8_LINES,
                             HAL_XSPI_ADDRESS_32_BITS, HAL_XSPI_ADDRESS_DTR_ENABLE,
                             HAL_XSPI_DATA_8_LINES, HAL_XSPI_DATA_DTR_ENABLE, BUFFER_SIZE, 0U);
          command.Address = address;
          command.DQSMode = HAL_XSPI_DQS_DISABLE;
          if ((HAL_XSPI_Command(&hxspi1, &command, HAL_XSPI_TIMEOUT_DEFAULT_VALUE) != HAL_OK) ||
              (HAL_XSPI_Transmit_DMA(&hxspi1, TxBuffer) != HAL_OK))
          {
            Error_Handler();
          }
          step++;
        }
        break;

      case 2U:
        if (TxCompleted != 0U)
        {
          TxCompleted = 0U;
          RxCompleted = 0U;

          /* Wait for program completion, then read one page using DMA. */
          XSPI_AutoPollingMemReady(&hxspi1);
          XSPI_ConfigCommand(&command, IS25LX512M_OCTAL_READ_DTR_CMD,
                             HAL_XSPI_INSTRUCTION_8_LINES, HAL_XSPI_INSTRUCTION_16_BITS,
                             HAL_XSPI_INSTRUCTION_DTR_ENABLE, HAL_XSPI_ADDRESS_8_LINES,
                             HAL_XSPI_ADDRESS_32_BITS, HAL_XSPI_ADDRESS_DTR_ENABLE,
                             HAL_XSPI_DATA_8_LINES, HAL_XSPI_DATA_DTR_ENABLE, BUFFER_SIZE,
                             IS25LX512M_DUMMY_CYCLES_OCTAL_READ);
          command.Address = address;
          if ((HAL_XSPI_Command(&hxspi1, &command, HAL_XSPI_TIMEOUT_DEFAULT_VALUE) != HAL_OK) ||
              (HAL_XSPI_Receive_DMA(&hxspi1, RxBuffer) != HAL_OK))
          {
            Error_Handler();
          }
          step++;
        }
        break;

      case 3U:
        if (RxCompleted != 0U)
        {
          RxCompleted = 0U;

          /* Compare the data transferred through DMA. */
          for (index = 0U; index < BUFFER_SIZE; index++)
          {
            if (RxBuffer[index] != TxBuffer[index])
            {
              error_count++;
            }
          }

          if (error_count != 0U)
          {
            BSP_LED_On(LED_RED);
          }
          else
          {
            BSP_LED_Toggle(LED_GREEN);
            HAL_Delay(50U);
          }

          address += IS25LX512M_PAGE_SIZE;
          if (address >= XSPI_END_ADDRESS)
          {
            address = 0U;
          }
          step = 0U;
        }
        break;

      default:
        Error_Handler();
        break;
    }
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
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_MSIS|RCC_OSCILLATORTYPE_MSIK;
  RCC_OscInitStruct.MSISState = RCC_MSI_ON;
  RCC_OscInitStruct.MSISSource = RCC_MSI_RC0;
  RCC_OscInitStruct.MSISDiv = RCC_MSI_DIV1;
  RCC_OscInitStruct.MSIKState = RCC_MSI_ON;
  RCC_OscInitStruct.MSIKSource = RCC_MSI_RC0;
  RCC_OscInitStruct.MSIKDiv = RCC_MSI_DIV1;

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

/**
  * @brief OCTOSPI1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_OCTOSPI1_Init(void)
{

  /* USER CODE BEGIN OCTOSPI1_Init 0 */
  HAL_XSPI_DLYB_CfgTypeDef HAL_XSPI_DLYB_Cfg_Struct_test;
  uint32_t div_value = 4U;

  /* USER CODE END OCTOSPI1_Init 0 */

  XSPIM_CfgTypeDef sXspiManagerCfg = {0};
  HAL_XSPI_DLYB_CfgTypeDef HAL_XSPI_DLYB_Cfg_Struct = {0};

  /* USER CODE BEGIN OCTOSPI1_Init 1 */

  /* USER CODE END OCTOSPI1_Init 1 */
  /* OCTOSPI1 parameter configuration*/
  hxspi1.Instance = OCTOSPI1;
  hxspi1.Init.FifoThresholdByte = 4;
  hxspi1.Init.MemoryMode = HAL_XSPI_SINGLE_MEM;
  hxspi1.Init.MemoryType = HAL_XSPI_MEMTYPE_MICRON;
  hxspi1.Init.MemorySize = 26;
  hxspi1.Init.ChipSelectHighTimeCycle = 2;
  hxspi1.Init.FreeRunningClock = HAL_XSPI_FREERUNCLK_DISABLE;
  hxspi1.Init.ClockMode = HAL_XSPI_CLOCK_MODE_0;
  hxspi1.Init.WrapSize = HAL_XSPI_WRAP_NOT_SUPPORTED;
  hxspi1.Init.ClockPrescaler = 1;
  hxspi1.Init.SampleShifting = HAL_XSPI_SAMPLE_SHIFT_NONE;
  hxspi1.Init.DelayHoldQuarterCycle = HAL_XSPI_DHQC_ENABLE;
  hxspi1.Init.ChipSelectBoundary = 0;
  hxspi1.Init.DelayBlockBypass = HAL_XSPI_DELAY_BLOCK_ON;
  hxspi1.Init.MaxTran = 0;
  hxspi1.Init.Refresh = 0;
  if (HAL_XSPI_Init(&hxspi1) != HAL_OK)
  {
    Error_Handler();
  }
  sXspiManagerCfg.ClkPort = 1;
  sXspiManagerCfg.DQSPort = 1;
  sXspiManagerCfg.NCSPort = 1;
  sXspiManagerCfg.IOLowPort = HAL_XSPIM_IOPORT_1_LOW;
  sXspiManagerCfg.IOHighPort = HAL_XSPIM_IOPORT_1_HIGH;

  if (HAL_XSPIM_Config(&hxspi1, &sXspiManagerCfg, HAL_XSPI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
  {
    Error_Handler();
  }
  HAL_XSPI_DLYB_Cfg_Struct.Units = 0;
  HAL_XSPI_DLYB_Cfg_Struct.PhaseSel = 0;
  if (HAL_XSPI_DLYB_SetConfig(&hxspi1, &HAL_XSPI_DLYB_Cfg_Struct) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN OCTOSPI1_Init 2 */
  /* Calibrate the delay block from the free-running XSPI clock. */
  if (HAL_XSPI_DLYB_GetClockPeriod(&hxspi1, &HAL_XSPI_DLYB_Cfg_Struct) != HAL_OK)
  {
    Error_Handler();
  }
  /* Use empirical quarter-period phase */
  HAL_XSPI_DLYB_Cfg_Struct.PhaseSel /= div_value;
  HAL_XSPI_DLYB_Cfg_Struct_test = HAL_XSPI_DLYB_Cfg_Struct;
  if (HAL_XSPI_DLYB_SetConfig(&hxspi1, &HAL_XSPI_DLYB_Cfg_Struct) != HAL_OK)
  {
    Error_Handler();
  }
  /* Confirm that both calibrated DLYB values were accepted by hardware. */
  if (HAL_XSPI_DLYB_GetConfig(&hxspi1, &HAL_XSPI_DLYB_Cfg_Struct) != HAL_OK ||
      HAL_XSPI_DLYB_Cfg_Struct.PhaseSel != HAL_XSPI_DLYB_Cfg_Struct_test.PhaseSel ||
      HAL_XSPI_DLYB_Cfg_Struct.Units != HAL_XSPI_DLYB_Cfg_Struct_test.Units)
  {
    Error_Handler();
  }
  /* USER CODE END OCTOSPI1_Init 2 */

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
  __HAL_RCC_GPIOE_CLK_ENABLE();
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();
  __HAL_RCC_GPIOD_CLK_ENABLE();

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */
void HAL_XSPI_CmdCpltCallback(XSPI_HandleTypeDef *hxspi)
{
  UNUSED(hxspi);
  CommandCompleted = 1U;
}

void HAL_XSPI_TxCpltCallback(XSPI_HandleTypeDef *hxspi)
{
  UNUSED(hxspi);
  TxCompleted = 1U;
}

void HAL_XSPI_RxCpltCallback(XSPI_HandleTypeDef *hxspi)
{
  UNUSED(hxspi);
  RxCompleted = 1U;
}

void HAL_XSPI_ErrorCallback(XSPI_HandleTypeDef *hxspi)
{
  UNUSED(hxspi);
  Error_Handler();
}

static void XSPI_ConfigCommand(XSPI_RegularCmdTypeDef *command, uint32_t instruction,
                               uint32_t instruction_mode, uint32_t instruction_width,
                               uint32_t instruction_dtr_mode, uint32_t address_mode,
                               uint32_t address_width, uint32_t address_dtr_mode,
                               uint32_t data_mode, uint32_t data_dtr_mode,
                               uint32_t data_length, uint32_t dummy_cycles)
{
  /* OPI DTR commands use 8-line instruction/address/data phases. The caller
     selects the phase widths and transfer rates so the same helper also builds
     SPI STR commands used before the memory enters DOPI. */
  command->OperationType = HAL_XSPI_OPTYPE_COMMON_CFG;
  command->IOSelect = HAL_XSPI_SELECT_IO_7_0;
  command->Instruction = instruction;
  command->InstructionMode = instruction_mode;
  command->InstructionWidth = instruction_width;
  command->InstructionDTRMode = instruction_dtr_mode;
  command->AddressMode = address_mode;
  command->AddressWidth = address_width;
  command->AddressDTRMode = address_dtr_mode;
  command->AlternateBytesMode = HAL_XSPI_ALT_BYTES_NONE;
  command->DataMode = data_mode;
  command->DataDTRMode = data_dtr_mode;
  command->DataLength = data_length;
  command->DummyCycles = dummy_cycles;

  /* DQS is required for DTR reads and register polling. Page program disables
     it explicitly because the IS25LX512M program data phase uses clock edges. */
  command->DQSMode = HAL_XSPI_DQS_ENABLE;
#if defined(XSPI_CCR_SIOO)
  command->SIOOMode = HAL_XSPI_SIOO_INST_EVERY_CMD;
#endif
}

/**
  * @brief  Reset the memory independently of its current protocol mode.
  * @param  hxspi XSPI handle.
  * @retval None
  */
static void XSPI_ResetMemory(XSPI_HandleTypeDef *hxspi)
{
  /* Try reset in every protocol the memory may currently be using. */
  /* SPI STR is the power-on protocol. */
  XSPI_SendResetSequence(hxspi, HAL_XSPI_INSTRUCTION_1_LINE,
                         HAL_XSPI_INSTRUCTION_8_BITS, HAL_XSPI_INSTRUCTION_DTR_DISABLE,
                         IS25LX512M_RESET_ENABLE_CMD, IS25LX512M_RESET_MEMORY_CMD);

  /* OPI STR may be active after a previous application run. */
  XSPI_SendResetSequence(hxspi, HAL_XSPI_INSTRUCTION_8_LINES,
                         HAL_XSPI_INSTRUCTION_16_BITS, HAL_XSPI_INSTRUCTION_DTR_DISABLE,
                         IS25LX512M_OCTAL_RESET_ENABLE_CMD, IS25LX512M_OCTAL_RESET_MEMORY_CMD);

  /* OPI DTR may be active when the example starts. */
  XSPI_SendResetSequence(hxspi, HAL_XSPI_INSTRUCTION_8_LINES,
                         HAL_XSPI_INSTRUCTION_16_BITS, HAL_XSPI_INSTRUCTION_DTR_ENABLE,
                         IS25LX512M_OCTAL_RESET_ENABLE_CMD, IS25LX512M_OCTAL_RESET_MEMORY_CMD);

  /* After software reset, wait in case reset occurred during an erase operation. */
  HAL_Delay(IS25LX512M_RESET_MAX_TIME);
}

/**
  * @brief  Send reset-enable and reset-memory commands in one protocol mode.
  * @param  hxspi XSPI handle.
  * @param  instruction_mode Instruction bus width.
  * @param  instruction_width Instruction size.
  * @param  instruction_dtr_mode Instruction transfer rate.
  * @param  reset_enable_instruction Reset-enable instruction.
  * @param  reset_memory_instruction Reset-memory instruction.
  * @retval None
  */
static void XSPI_SendResetSequence(XSPI_HandleTypeDef *hxspi, uint32_t instruction_mode,
                                   uint32_t instruction_width, uint32_t instruction_dtr_mode,
                                   uint32_t reset_enable_instruction, uint32_t reset_memory_instruction)
{
  XSPI_RegularCmdTypeDef command = {0};

  /* Send reset-enable followed by reset-memory. */
  XSPI_ConfigCommand(&command, reset_enable_instruction,
                     instruction_mode, instruction_width,
                     instruction_dtr_mode, HAL_XSPI_ADDRESS_NONE,
                     HAL_XSPI_ADDRESS_24_BITS, HAL_XSPI_ADDRESS_DTR_DISABLE,
                     HAL_XSPI_DATA_NONE, HAL_XSPI_DATA_DTR_DISABLE, 0U, 0U);
  command.DQSMode = (instruction_dtr_mode == HAL_XSPI_INSTRUCTION_DTR_ENABLE)
                    ? HAL_XSPI_DQS_ENABLE : HAL_XSPI_DQS_DISABLE;
  if (HAL_XSPI_Command(hxspi, &command, HAL_XSPI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
  {
    Error_Handler();
  }

  command.Instruction = reset_memory_instruction;
  if (HAL_XSPI_Command(hxspi, &command, HAL_XSPI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief  Configure the memory in octal DTR mode.
  * @param  hxspi XSPI handle.
  * @retval None
  */
static void XSPI_EnterOctalDTRMode(XSPI_HandleTypeDef *hxspi)
{
  /* These register writes must be sent in the default SPI STR protocol. */
  /* Configure the dummy cycles used by OPI DTR read and register commands. */
  XSPI_WriteEnableSPI(hxspi);
  XSPI_WriteConfigRegisterSPI(hxspi, IS25LX512M_CR_ADDR_DC, IS25LX512M_DUMMY_CYCLES_OCTAL_READ);
  XSPI_AutoPollingMemReadySPI(hxspi);

  /* Configure the memory output-driver strength for the board signal path. */
  XSPI_WriteEnableSPI(hxspi);
  XSPI_WriteConfigRegisterSPI(hxspi, IS25LX512M_CR_ADDR_ODS, IS25LX512M_DRIVER_STRENGTH);
  XSPI_AutoPollingMemReadySPI(hxspi);

  /* Write CR0 to switch the memory from SPI STR to OPI DTR. */
  XSPI_WriteEnableSPI(hxspi);
  XSPI_WriteConfigRegisterSPI(hxspi, IS25LX512M_CR_ADDR_MODE, IS25LX512M_CR_DOPI);
  HAL_Delay(IS25LX512M_WRITE_REG_MAX_TIME);

  /* The next command is the first one issued in the new OPI DTR protocol. */
  XSPI_AutoPollingMemReady(hxspi);
}

/**
  * @brief  Send write enable in SPI mode and wait until it is effective.
  * @param  hxspi XSPI handle.
  * @retval None
  */
static void XSPI_WriteEnableSPI(XSPI_HandleTypeDef *hxspi)
{
  XSPI_RegularCmdTypeDef command = {0};
  XSPI_AutoPollingTypeDef config = {0};

  /* Enable configuration-register writes while the memory is still in SPI STR. */
  XSPI_ConfigCommand(&command, IS25LX512M_WRITE_ENABLE_CMD,
                     HAL_XSPI_INSTRUCTION_1_LINE, HAL_XSPI_INSTRUCTION_8_BITS,
                     HAL_XSPI_INSTRUCTION_DTR_DISABLE, HAL_XSPI_ADDRESS_NONE,
                     HAL_XSPI_ADDRESS_24_BITS, HAL_XSPI_ADDRESS_DTR_DISABLE,
                     HAL_XSPI_DATA_NONE, HAL_XSPI_DATA_DTR_DISABLE, 0U, 0U);
  command.DQSMode = HAL_XSPI_DQS_DISABLE;
  if (HAL_XSPI_Command(hxspi, &command, HAL_XSPI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
  {
    Error_Handler();
  }

  /* Poll WEL so the following SPI configuration write is accepted. */
  command.Instruction = IS25LX512M_READ_STATUS_CMD;
  command.DataMode = HAL_XSPI_DATA_1_LINE;
  command.DataLength = 1U;
  if (HAL_XSPI_Command(hxspi, &command, HAL_XSPI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
  {
    Error_Handler();
  }

  config.MatchValue = IS25LX512M_SR_WEL;
  config.MatchMask = IS25LX512M_SR_WEL;
  config.MatchMode = HAL_XSPI_MATCH_MODE_AND;
  config.IntervalTime = IS25LX512M_AUTOPOLLING_INTERVAL_TIME;
  config.AutomaticStop = HAL_XSPI_AUTOMATIC_STOP_ENABLE;
  if (HAL_XSPI_AutoPolling(hxspi, &config, HAL_XSPI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief  Write volatile configuration register in SPI mode.
  * @param  hxspi XSPI handle.
  * @param  address Configuration register address.
  * @param  value Value to write.
  * @retval None
  */
static void XSPI_WriteConfigRegisterSPI(XSPI_HandleTypeDef *hxspi, uint32_t address, uint8_t value)
{
  XSPI_RegularCmdTypeDef command = {0};

  /* Configuration registers are written as one SPI STR address/data byte. */
  XSPI_ConfigCommand(&command, IS25LX512M_WRITE_CONFIG_CMD,
                     HAL_XSPI_INSTRUCTION_1_LINE, HAL_XSPI_INSTRUCTION_8_BITS,
                     HAL_XSPI_INSTRUCTION_DTR_DISABLE, HAL_XSPI_ADDRESS_1_LINE,
                     HAL_XSPI_ADDRESS_24_BITS, HAL_XSPI_ADDRESS_DTR_DISABLE,
                     HAL_XSPI_DATA_1_LINE, HAL_XSPI_DATA_DTR_DISABLE, 1U, 0U);
  command.Address = address;
  command.DQSMode = HAL_XSPI_DQS_DISABLE;
  if ((HAL_XSPI_Command(hxspi, &command, HAL_XSPI_TIMEOUT_DEFAULT_VALUE) != HAL_OK) ||
      (HAL_XSPI_Transmit(hxspi, &value, HAL_XSPI_TIMEOUT_DEFAULT_VALUE) != HAL_OK))
  {
    Error_Handler();
  }
}

/**
  * @brief  Poll the status register in SPI mode until the memory is ready.
  * @param  hxspi XSPI handle.
  * @retval None
  */
static void XSPI_AutoPollingMemReadySPI(XSPI_HandleTypeDef *hxspi)
{
  XSPI_RegularCmdTypeDef command = {0};
  XSPI_AutoPollingTypeDef config = {0};

  /* Poll SPI STR WIP until the configuration-register write is complete. */
  XSPI_ConfigCommand(&command, IS25LX512M_READ_STATUS_CMD,
                     HAL_XSPI_INSTRUCTION_1_LINE, HAL_XSPI_INSTRUCTION_8_BITS,
                     HAL_XSPI_INSTRUCTION_DTR_DISABLE, HAL_XSPI_ADDRESS_NONE,
                     HAL_XSPI_ADDRESS_24_BITS, HAL_XSPI_ADDRESS_DTR_DISABLE,
                     HAL_XSPI_DATA_1_LINE, HAL_XSPI_DATA_DTR_DISABLE, 1U, 0U);
  command.DQSMode = HAL_XSPI_DQS_DISABLE;
  if (HAL_XSPI_Command(hxspi, &command, HAL_XSPI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
  {
    Error_Handler();
  }

  config.MatchValue = IS25LX512M_SR_WIP_READY;
  config.MatchMask = IS25LX512M_SR_WIP_MASK;
  config.MatchMode = HAL_XSPI_MATCH_MODE_AND;
  config.IntervalTime = IS25LX512M_AUTOPOLLING_INTERVAL_TIME;
  config.AutomaticStop = HAL_XSPI_AUTOMATIC_STOP_ENABLE;
  if (HAL_XSPI_AutoPolling(hxspi, &config, HAL_XSPI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief  Send write enable in octal DTR mode and wait until it is effective.
  * @param  hxspi XSPI handle.
  * @retval None
  */
static void XSPI_WriteEnable(XSPI_HandleTypeDef *hxspi)
{
  XSPI_RegularCmdTypeDef command = {0};
  XSPI_AutoPollingTypeDef config = {0};

  /* Enable erase/program operations in OPI DTR. */
  XSPI_ConfigCommand(&command, IS25LX512M_OCTAL_WRITE_ENABLE_CMD,
                     HAL_XSPI_INSTRUCTION_8_LINES, HAL_XSPI_INSTRUCTION_16_BITS,
                     HAL_XSPI_INSTRUCTION_DTR_ENABLE, HAL_XSPI_ADDRESS_NONE,
                     HAL_XSPI_ADDRESS_32_BITS, HAL_XSPI_ADDRESS_DTR_ENABLE,
                     HAL_XSPI_DATA_NONE, HAL_XSPI_DATA_DTR_ENABLE, 0U, 0U);
  if (HAL_XSPI_Command(hxspi, &command, HAL_XSPI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
  {
    Error_Handler();
  }

  /* Poll the two-byte DTR status response until WEL is set. */
  XSPI_ConfigCommand(&command, IS25LX512M_OCTAL_READ_STATUS_CMD,
                     HAL_XSPI_INSTRUCTION_8_LINES, HAL_XSPI_INSTRUCTION_16_BITS,
                     HAL_XSPI_INSTRUCTION_DTR_ENABLE, HAL_XSPI_ADDRESS_NONE,
                     HAL_XSPI_ADDRESS_32_BITS, HAL_XSPI_ADDRESS_DTR_ENABLE,
                     HAL_XSPI_DATA_8_LINES, HAL_XSPI_DATA_DTR_ENABLE, 2U,
                     IS25LX512M_DUMMY_CYCLES_OCTAL_REG);
  if (HAL_XSPI_Command(hxspi, &command, HAL_XSPI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
  {
    Error_Handler();
  }

  config.MatchValue = IS25LX512M_SR_WEL;
  config.MatchMask = IS25LX512M_SR_WEL;
  config.MatchMode = HAL_XSPI_MATCH_MODE_AND;
  config.IntervalTime = IS25LX512M_AUTOPOLLING_INTERVAL_TIME;
  config.AutomaticStop = HAL_XSPI_AUTOMATIC_STOP_ENABLE;
  if (HAL_XSPI_AutoPolling(hxspi, &config, HAL_XSPI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief  Poll the status register in octal DTR mode until the memory is ready.
  * @param  hxspi XSPI handle.
  * @retval None
  */
static void XSPI_AutoPollingMemReady(XSPI_HandleTypeDef *hxspi)
{
  XSPI_RegularCmdTypeDef command = {0};
  XSPI_AutoPollingTypeDef config = {0};

  /* Poll the two-byte OPI DTR status response until WIP is clear. */
  XSPI_ConfigCommand(&command, IS25LX512M_OCTAL_READ_STATUS_CMD,
                     HAL_XSPI_INSTRUCTION_8_LINES, HAL_XSPI_INSTRUCTION_16_BITS,
                     HAL_XSPI_INSTRUCTION_DTR_ENABLE, HAL_XSPI_ADDRESS_NONE,
                     HAL_XSPI_ADDRESS_32_BITS, HAL_XSPI_ADDRESS_DTR_ENABLE,
                     HAL_XSPI_DATA_8_LINES, HAL_XSPI_DATA_DTR_ENABLE, 2U,
                     IS25LX512M_DUMMY_CYCLES_OCTAL_REG);
  if (HAL_XSPI_Command(hxspi, &command, HAL_XSPI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
  {
    Error_Handler();
  }

  config.MatchValue = IS25LX512M_SR_WIP_READY;
  config.MatchMask = IS25LX512M_SR_WIP_MASK;
  config.MatchMode = HAL_XSPI_MATCH_MODE_AND;
  config.IntervalTime = IS25LX512M_AUTOPOLLING_INTERVAL_TIME;
  config.AutomaticStop = HAL_XSPI_AUTOMATIC_STOP_ENABLE;
  if (HAL_XSPI_AutoPolling(hxspi, &config, HAL_XSPI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
  {
    Error_Handler();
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
  /* Toggle LED_RED to report a HAL operation error. */
  while (1)
  {
    BSP_LED_Toggle(LED_RED);
    HAL_Delay(250U);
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
  (void)file;
  (void)line;
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
