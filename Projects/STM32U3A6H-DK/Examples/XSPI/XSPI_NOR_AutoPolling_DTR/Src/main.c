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

/* USER CODE BEGIN PV */
/* Buffer used for transmission */
static uint8_t TxBuffer[BUFFER_SIZE];

/* Buffer used for reception */
static uint8_t RxBuffer[BUFFER_SIZE];

/* Last flash Flag Status Register value, kept for debugger inspection. */
volatile uint8_t XSPI_FlagStatus;

/* Last flash Status Register value, kept for debugger inspection. */
volatile uint8_t XSPI_StatusRegister;

/* Status Register values captured after erase and page program. */
volatile uint8_t XSPI_EraseStatusRegister;
volatile uint8_t XSPI_ProgramStatusRegister;

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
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
static void XSPI_ReadConfigRegisterDTR(XSPI_HandleTypeDef *hxspi, uint32_t address, uint8_t *value);
static void XSPI_ReadFlagStatusDTR(XSPI_HandleTypeDef *hxspi, uint8_t *value);
static void XSPI_ReadStatusRegisterDTR(XSPI_HandleTypeDef *hxspi, uint8_t *value);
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
  uint32_t index;
  uint32_t error_count = 0U;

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
  MX_ICACHE_Init();
  MX_OCTOSPI1_Init();
  /* USER CODE BEGIN 2 */
  /* Initialize transmission and reception buffers. */
  for (index = 0U; index < BUFFER_SIZE; index++)
  {
    TxBuffer[index] = (uint8_t)index;
    RxBuffer[index] = 0U;
  }

  XSPI_ResetMemory(&hxspi1);
  XSPI_EnterOctalDTRMode(&hxspi1);

  /* Read configuration register 0 in OPI DTR. 0xE7 confirms that DOPI is active. */
  uint8_t config_value = 0U;
  XSPI_ReadConfigRegisterDTR(&hxspi1, IS25LX512M_CR_ADDR_MODE, &config_value);
  if (config_value != IS25LX512M_CR_DOPI)
  {
    Error_Handler();
  }

  /* Erasing sequence: WEL, 4-KB erase command, WIP polling, then FSR check. */
  XSPI_WriteEnable(&hxspi1);
  XSPI_ReadStatusRegisterDTR(&hxspi1, (uint8_t *)&XSPI_StatusRegister);
  if ((XSPI_StatusRegister & IS25LX512M_SR_WEL) == 0U)
  {
    Error_Handler();
  }

  XSPI_ConfigCommand(&command, IS25LX512M_OCTAL_ERASE_SUBSECTOR_4K_CMD,
                     HAL_XSPI_INSTRUCTION_8_LINES, HAL_XSPI_INSTRUCTION_16_BITS,
                     HAL_XSPI_INSTRUCTION_DTR_ENABLE, HAL_XSPI_ADDRESS_8_LINES,
                     HAL_XSPI_ADDRESS_32_BITS, HAL_XSPI_ADDRESS_DTR_ENABLE,
                     HAL_XSPI_DATA_NONE, HAL_XSPI_DATA_DTR_ENABLE, 0U, 0U);
  command.Address = 0U;
  if (HAL_XSPI_Command(&hxspi1, &command, HAL_XSPI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
  {
    Error_Handler();
  }

  /* Configure automatic polling mode to wait for end of erase. */
  XSPI_AutoPollingMemReady(&hxspi1);
  XSPI_ReadStatusRegisterDTR(&hxspi1, (uint8_t *)&XSPI_EraseStatusRegister);
  if ((XSPI_EraseStatusRegister & IS25LX512M_SR_WEL) != 0U)
  {
    Error_Handler();
  }
  XSPI_ReadFlagStatusDTR(&hxspi1, (uint8_t *)&XSPI_FlagStatus);
  if ((XSPI_FlagStatus & (IS25LX512M_FSR_PROTECTION |
                          IS25LX512M_FSR_ERASE_FAIL |
                          IS25LX512M_FSR_ERASE_SUSPEND)) != 0U ||
      (XSPI_FlagStatus & IS25LX512M_FSR_READY) == 0U)
  {
    Error_Handler();
  }

  /* Writing sequence: WEL, one 256-byte page program, WIP polling, then FSR check. */
  XSPI_WriteEnable(&hxspi1);
  XSPI_ReadStatusRegisterDTR(&hxspi1, (uint8_t *)&XSPI_StatusRegister);
  if ((XSPI_StatusRegister & IS25LX512M_SR_WEL) == 0U)
  {
    Error_Handler();
  }

  XSPI_ConfigCommand(&command, IS25LX512M_OCTAL_PAGE_PROGRAM_CMD,
                     HAL_XSPI_INSTRUCTION_8_LINES, HAL_XSPI_INSTRUCTION_16_BITS,
                     HAL_XSPI_INSTRUCTION_DTR_ENABLE, HAL_XSPI_ADDRESS_8_LINES,
                     HAL_XSPI_ADDRESS_32_BITS, HAL_XSPI_ADDRESS_DTR_ENABLE,
                     HAL_XSPI_DATA_8_LINES, HAL_XSPI_DATA_DTR_ENABLE, BUFFER_SIZE, 0U);
  command.Address = 0U;
  command.DQSMode = HAL_XSPI_DQS_DISABLE;
  if ((HAL_XSPI_Command(&hxspi1, &command, HAL_XSPI_TIMEOUT_DEFAULT_VALUE) != HAL_OK) ||
      (HAL_XSPI_Transmit(&hxspi1, TxBuffer, HAL_XSPI_TIMEOUT_DEFAULT_VALUE) != HAL_OK))
  {
    Error_Handler();
  }

  /* Configure automatic polling mode to wait for end of program. */
  XSPI_AutoPollingMemReady(&hxspi1);
  XSPI_ReadStatusRegisterDTR(&hxspi1, (uint8_t *)&XSPI_ProgramStatusRegister);
  if ((XSPI_ProgramStatusRegister & IS25LX512M_SR_WEL) != 0U)
  {
    Error_Handler();
  }
  XSPI_ReadFlagStatusDTR(&hxspi1, (uint8_t *)&XSPI_FlagStatus);
  if ((XSPI_FlagStatus & (IS25LX512M_FSR_PROTECTION |
                          IS25LX512M_FSR_PROGRAM_FAIL |
                          IS25LX512M_FSR_PROGRAM_SUSPEND)) != 0U ||
      (XSPI_FlagStatus & IS25LX512M_FSR_READY) == 0U)
  {
    Error_Handler();
  }

  /* Reading sequence: OPI DTR read with 13 dummy cycles and DQS enabled. */
  XSPI_ConfigCommand(&command, IS25LX512M_OCTAL_READ_DTR_CMD,
                     HAL_XSPI_INSTRUCTION_8_LINES, HAL_XSPI_INSTRUCTION_16_BITS,
                     HAL_XSPI_INSTRUCTION_DTR_ENABLE, HAL_XSPI_ADDRESS_8_LINES,
                     HAL_XSPI_ADDRESS_32_BITS, HAL_XSPI_ADDRESS_DTR_ENABLE,
                     HAL_XSPI_DATA_8_LINES, HAL_XSPI_DATA_DTR_ENABLE, BUFFER_SIZE,
                     IS25LX512M_DUMMY_CYCLES_OCTAL_READ);
  command.Address = 0U;
  if ((HAL_XSPI_Command(&hxspi1, &command, HAL_XSPI_TIMEOUT_DEFAULT_VALUE) != HAL_OK) ||
      (HAL_XSPI_Receive(&hxspi1, RxBuffer, HAL_XSPI_TIMEOUT_DEFAULT_VALUE) != HAL_OK))
  {
    Error_Handler();
  }

  /* Compare the received page with the generated transmit pattern. */
  for (index = 0U; index < BUFFER_SIZE; index++)
  {
    if (RxBuffer[index] != TxBuffer[index])
    {
      error_count++;
    }
  }

  if (error_count == 0U)
  {
    /* Turn LED_GREEN on when the transmitted and received buffers match. */
    BSP_LED_On(LED_GREEN);
  }
  else
  {
    /* Turn LED_RED on when a comparison error occurs. */
    BSP_LED_On(LED_RED);
  }

  /* De-initialize XSPI. */
  if (HAL_XSPI_DeInit(&hxspi1) != HAL_OK)
  {
    Error_Handler();
  }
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
  __HAL_RCC_GPIOD_CLK_ENABLE();
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */
/**
  * @brief  Fill an XSPI regular-command structure.
  * @param  command Pointer to the command structure.
  * @param  instruction Memory instruction.
  * @param  instruction_mode Instruction bus width.
  * @param  instruction_width Instruction size.
  * @param  instruction_dtr_mode Instruction transfer rate.
  * @param  address_mode Address bus width.
  * @param  address_width Address size.
  * @param  address_dtr_mode Address transfer rate.
  * @param  data_mode Data bus width.
  * @param  data_dtr_mode Data transfer rate.
  * @param  data_length Number of data bytes.
  * @param  dummy_cycles Number of dummy cycles.
  * @retval None
  */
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
  * @brief  Read a configuration register in octal DTR mode.
  * @param  hxspi XSPI handle.
  * @param  address Configuration register address.
  * @param  value Pointer to the returned register value.
  * @retval None
  */
static void XSPI_ReadConfigRegisterDTR(XSPI_HandleTypeDef *hxspi, uint32_t address, uint8_t *value)
{
  XSPI_RegularCmdTypeDef command = {0};
  uint8_t data[2] = {0U};

  /* DTR register reads return two transferred bytes; the first is the value. */
  XSPI_ConfigCommand(&command, IS25LX512M_OCTAL_READ_CONFIG_CMD,
                     HAL_XSPI_INSTRUCTION_8_LINES, HAL_XSPI_INSTRUCTION_16_BITS,
                     HAL_XSPI_INSTRUCTION_DTR_ENABLE, HAL_XSPI_ADDRESS_8_LINES,
                     HAL_XSPI_ADDRESS_32_BITS, HAL_XSPI_ADDRESS_DTR_ENABLE,
                     HAL_XSPI_DATA_8_LINES, HAL_XSPI_DATA_DTR_ENABLE, 2U,
                     IS25LX512M_DUMMY_CYCLES_OCTAL_REG);
  command.Address = address;
  if ((HAL_XSPI_Command(hxspi, &command, HAL_XSPI_TIMEOUT_DEFAULT_VALUE) != HAL_OK) ||
      (HAL_XSPI_Receive(hxspi, data, HAL_XSPI_TIMEOUT_DEFAULT_VALUE) != HAL_OK))
  {
    Error_Handler();
  }

  *value = data[0];
}

/**
  * @brief  Read the flag status register in octal DTR mode.
  * @param  hxspi XSPI handle.
  * @param  value Pointer to the returned register value.
  * @retval None
  */
static void XSPI_ReadFlagStatusDTR(XSPI_HandleTypeDef *hxspi, uint8_t *value)
{
  XSPI_RegularCmdTypeDef command = {0};
  uint8_t data[2] = {0U};

  /* FSR reports ready, protection, program-fail, and erase-fail conditions. */
  XSPI_ConfigCommand(&command, IS25LX512M_OCTAL_READ_FLAG_CMD,
                     HAL_XSPI_INSTRUCTION_8_LINES, HAL_XSPI_INSTRUCTION_16_BITS,
                     HAL_XSPI_INSTRUCTION_DTR_ENABLE, HAL_XSPI_ADDRESS_NONE,
                     HAL_XSPI_ADDRESS_32_BITS, HAL_XSPI_ADDRESS_DTR_ENABLE,
                     HAL_XSPI_DATA_8_LINES, HAL_XSPI_DATA_DTR_ENABLE, 2U,
                     IS25LX512M_DUMMY_CYCLES_OCTAL_REG);
  if ((HAL_XSPI_Command(hxspi, &command, HAL_XSPI_TIMEOUT_DEFAULT_VALUE) != HAL_OK) ||
      (HAL_XSPI_Receive(hxspi, data, HAL_XSPI_TIMEOUT_DEFAULT_VALUE) != HAL_OK))
  {
    Error_Handler();
  }

  *value = data[0];
}

/**
  * @brief  Read the status register in octal DTR mode.
  * @param  hxspi XSPI handle.
  * @param  value Pointer to the returned register value.
  * @retval None
  */
static void XSPI_ReadStatusRegisterDTR(XSPI_HandleTypeDef *hxspi, uint8_t *value)
{
  XSPI_RegularCmdTypeDef command = {0};
  uint8_t data[2] = {0U};

  /* Status reads return two DTR bytes; WEL and WIP are taken from byte 0. */
  XSPI_ConfigCommand(&command, IS25LX512M_OCTAL_READ_STATUS_CMD,
                     HAL_XSPI_INSTRUCTION_8_LINES, HAL_XSPI_INSTRUCTION_16_BITS,
                     HAL_XSPI_INSTRUCTION_DTR_ENABLE, HAL_XSPI_ADDRESS_NONE,
                     HAL_XSPI_ADDRESS_32_BITS, HAL_XSPI_ADDRESS_DTR_ENABLE,
                     HAL_XSPI_DATA_8_LINES, HAL_XSPI_DATA_DTR_ENABLE, 2U,
                     IS25LX512M_DUMMY_CYCLES_OCTAL_REG);
  if ((HAL_XSPI_Command(hxspi, &command, HAL_XSPI_TIMEOUT_DEFAULT_VALUE) != HAL_OK) ||
      (HAL_XSPI_Receive(hxspi, data, HAL_XSPI_TIMEOUT_DEFAULT_VALUE) != HAL_OK))
  {
    Error_Handler();
  }

  *value = data[0];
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
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
    /* Toggle LED_RED to report a HAL operation error. */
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
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  (void)file;
  (void)line;
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
