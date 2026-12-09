/**
  ******************************************************************************
  * @file    is25lx512m.c
  * @modify  MCD Application Team
  * @brief   This file provides the IS25LX512M OctoSPI memory drivers.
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
  * IS25LX512M action :
  *   The memory accepts standard SPI commands after power-on reset.
  *   Octal DDR commands use 8-8-8 transfers with a 16-bit instruction,
  *   double data rate address and data phases, and DQS on read operations.
  *   The flag status register ready bit is used to detect completion of
  *   program and erase operations.
  *
  *   Memory commands support STR transfers in SPI mode and DTR transfers
  *   in octal mode.
  ******************************************************************************
  */

/* Includes ------------------------------------------------------------------*/
#include "is25lx512m.h"

/** @addtogroup BSP
  * @{
  */

/** @addtogroup Components
  * @{
  */

/** @defgroup IS25LX512M IS25LX512M
  * @{
  */

/** @defgroup IS25LX512M_Exported_Functions IS25LX512M Exported Functions
  * @{
  */

/**
  * @brief  Configure an XSPI command for the selected ISSI interface.
  * @param  Command Pointer to the XSPI command structure.
  * @param  Mode Interface mode.
  * @param  Rate Transfer rate.
  * @param  Instruction Command instruction.
  * @param  Address Command address.
  * @param  AddressMode XSPI address mode.
  * @param  DataMode XSPI data mode.
  * @param  DataLength Number of data bytes.
  * @param  DummyCycles Number of dummy cycles.
  * @retval None
  */
static void IS25LX512M_Command(XSPI_RegularCmdTypeDef *Command, IS25LX512M_Interface_t Mode,
                               IS25LX512M_Transfer_t Rate, uint32_t Instruction, uint32_t Address,
                               uint32_t AddressMode, uint32_t DataMode, uint32_t DataLength, uint32_t DummyCycles)
{
  Command->OperationType = HAL_XSPI_OPTYPE_COMMON_CFG;
  Command->IOSelect = HAL_XSPI_SELECT_IO_7_0;
  Command->InstructionMode = (Mode == IS25LX512M_SPI_MODE)
                             ? HAL_XSPI_INSTRUCTION_1_LINE
                             : HAL_XSPI_INSTRUCTION_8_LINES;
  Command->InstructionDTRMode = (Rate == IS25LX512M_DTR_TRANSFER)
                                ? HAL_XSPI_INSTRUCTION_DTR_ENABLE
                                : HAL_XSPI_INSTRUCTION_DTR_DISABLE;
  Command->InstructionWidth = (Mode == IS25LX512M_SPI_MODE)
                              ? HAL_XSPI_INSTRUCTION_8_BITS
                              : HAL_XSPI_INSTRUCTION_16_BITS;
  Command->Instruction = Instruction;
  Command->AddressMode = AddressMode;
  Command->AddressDTRMode = (Rate == IS25LX512M_DTR_TRANSFER)
                            ? HAL_XSPI_ADDRESS_DTR_ENABLE
                            : HAL_XSPI_ADDRESS_DTR_DISABLE;
  Command->AddressWidth = (Mode == IS25LX512M_SPI_MODE)
                          ? HAL_XSPI_ADDRESS_24_BITS
                          : HAL_XSPI_ADDRESS_32_BITS;
  Command->Address = Address;
  Command->AlternateBytesMode = HAL_XSPI_ALT_BYTES_NONE;
  Command->DataMode = DataMode;
  Command->DataDTRMode = (Rate == IS25LX512M_DTR_TRANSFER) ? HAL_XSPI_DATA_DTR_ENABLE : HAL_XSPI_DATA_DTR_DISABLE;
  Command->DummyCycles = DummyCycles;
  Command->DataLength = DataLength;
  Command->DQSMode = (Rate == IS25LX512M_DTR_TRANSFER) ? HAL_XSPI_DQS_ENABLE : HAL_XSPI_DQS_DISABLE;
#if defined (XSPI_CCR_SIOO)
  Command->SIOOMode = HAL_XSPI_SIOO_INST_EVERY_CMD;
#endif /* XSPI_CCR_SIOO */
}

/**
  * @brief  Send a command without address or data phases.
  * @param  Ctx Component object pointer.
  * @param  Mode Interface mode.
  * @param  Rate Transfer rate.
  * @param  Instruction Command instruction.
  * @retval error status
  */
static int32_t IS25LX512M_Send(XSPI_HandleTypeDef *Ctx, IS25LX512M_Interface_t Mode,
                               IS25LX512M_Transfer_t Rate, uint32_t Instruction)
{
  XSPI_RegularCmdTypeDef command = {0};

  IS25LX512M_Command(&command, Mode, Rate, Instruction, 0U, HAL_XSPI_ADDRESS_NONE, HAL_XSPI_DATA_NONE, 0U, 0U);

  return (HAL_XSPI_Command(Ctx, &command, HAL_XSPI_TIMEOUT_DEFAULT_VALUE) == HAL_OK) ? IS25LX512M_OK : IS25LX512M_ERROR;
}

/**
  * @brief  Get Flash information.
  * @param  pInfo Pointer to the information structure.
  * @retval error status
  */
int32_t IS25LX512M_GetFlashInfo(IS25LX512M_Info_t *pInfo)
{
  pInfo->FlashSize = IS25LX512M_FLASH_SIZE;
  pInfo->EraseSectorSize = IS25LX512M_SECTOR_128K;
  pInfo->EraseSectorsNumber = IS25LX512M_FLASH_SIZE / IS25LX512M_SECTOR_128K;
  pInfo->EraseSubSectorSize = IS25LX512M_SUBSECTOR_4K;
  pInfo->EraseSubSectorNumber = IS25LX512M_FLASH_SIZE / IS25LX512M_SUBSECTOR_4K;
  pInfo->EraseSubSector1Size = IS25LX512M_SUBSECTOR_32K;
  pInfo->EraseSubSector1Number = IS25LX512M_FLASH_SIZE / IS25LX512M_SUBSECTOR_32K;
  pInfo->ProgPageSize = IS25LX512M_PAGE_SIZE;
  pInfo->ProgPagesNumber = IS25LX512M_FLASH_SIZE / IS25LX512M_PAGE_SIZE;

  return IS25LX512M_OK;
}

/**
  * @brief  Poll the ISSI flag status register until the memory is ready.
  * @param  Ctx Component object pointer.
  * @param  Mode Interface mode.
  * @param  Rate Transfer rate.
  * @retval error status
  */
int32_t IS25LX512M_AutoPollingMemReady(XSPI_HandleTypeDef *Ctx, IS25LX512M_Interface_t Mode, IS25LX512M_Transfer_t Rate)
{
  XSPI_RegularCmdTypeDef command = {0};
  XSPI_AutoPollingTypeDef config = {0};
  uint32_t instruction = (Mode == IS25LX512M_SPI_MODE)
                         ? IS25LX512M_READ_STATUS_CMD
                         : IS25LX512M_OCTAL_READ_STATUS_CMD;
  uint32_t addressMode = HAL_XSPI_ADDRESS_NONE;
  uint32_t dataMode = (Mode == IS25LX512M_SPI_MODE) ? HAL_XSPI_DATA_1_LINE : HAL_XSPI_DATA_8_LINES;

  IS25LX512M_Command(&command, Mode, Rate, instruction, 0U, addressMode, dataMode,
                     (Rate == IS25LX512M_DTR_TRANSFER) ? 2U : 1U,
                     (Mode == IS25LX512M_SPI_MODE) ? 0U : IS25LX512M_DUMMY_CYCLES_OCTAL_REG);
  config.MatchValue = IS25LX512M_SR_WIP_READY;
  config.MatchMask = IS25LX512M_SR_WIP_MASK;
  config.MatchMode = HAL_XSPI_MATCH_MODE_AND;
  config.IntervalTime = IS25LX512M_AUTOPOLLING_INTERVAL_TIME;
  config.AutomaticStop = HAL_XSPI_AUTOMATIC_STOP_ENABLE;

  if (HAL_XSPI_Command(Ctx, &command, HAL_XSPI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
  {
    return IS25LX512M_ERROR;
  }

  if (HAL_XSPI_AutoPolling(Ctx, &config, HAL_XSPI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
  {
    return IS25LX512M_ERROR;
  }

  return IS25LX512M_OK;
}

/**
  * @brief  Read an amount of data from the memory in STR mode.
  * @param  Ctx Component object pointer.
  * @param  AddressSize Address size.
  * @param  pData Pointer to the data buffer.
  * @param  ReadAddr Read start address.
  * @param  Size Size of data to read.
  * @retval error status
  */
int32_t IS25LX512M_ReadSTR(XSPI_HandleTypeDef *Ctx, IS25LX512M_AddressSize_t AddressSize,
                           uint8_t *pData, uint32_t ReadAddr, uint32_t Size)
{
  XSPI_RegularCmdTypeDef command = {0};

  IS25LX512M_Command(&command, IS25LX512M_SPI_MODE, IS25LX512M_STR_TRANSFER, IS25LX512M_FAST_READ_CMD,
                     ReadAddr, HAL_XSPI_ADDRESS_1_LINE, HAL_XSPI_DATA_1_LINE, Size,
                     IS25LX512M_DUMMY_CYCLES_FAST_READ);
  command.AddressWidth = (AddressSize == IS25LX512M_3BYTES_SIZE) ? HAL_XSPI_ADDRESS_24_BITS : HAL_XSPI_ADDRESS_32_BITS;

  if (HAL_XSPI_Command(Ctx, &command, HAL_XSPI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
  {
    return IS25LX512M_ERROR;
  }
  if (HAL_XSPI_Receive(Ctx, pData, HAL_XSPI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
  {
    return IS25LX512M_ERROR;
  }

  return IS25LX512M_OK;
}

/**
  * @brief  Read an amount of data from the memory in octal DDR mode.
  * @param  Ctx Component object pointer.
  * @param  pData Pointer to the data buffer.
  * @param  ReadAddr Read start address.
  * @param  Size Size of data to read.
  * @retval error status
  */
int32_t IS25LX512M_ReadDTR(XSPI_HandleTypeDef *Ctx, uint8_t *pData, uint32_t ReadAddr, uint32_t Size)
{
  XSPI_RegularCmdTypeDef command = {0};

  IS25LX512M_Command(&command, IS25LX512M_OPI_MODE, IS25LX512M_DTR_TRANSFER, IS25LX512M_OCTAL_READ_DTR_CMD, ReadAddr,
                     HAL_XSPI_ADDRESS_8_LINES, HAL_XSPI_DATA_8_LINES, Size, IS25LX512M_DUMMY_CYCLES_OCTAL_READ);

  if (HAL_XSPI_Command(Ctx, &command, HAL_XSPI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
  {
    return IS25LX512M_ERROR;
  }
  if (HAL_XSPI_Receive(Ctx, pData, HAL_XSPI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
  {
    return IS25LX512M_ERROR;
  }

  return IS25LX512M_OK;
}

/**
  * @brief  Program an amount of data to the memory in STR mode.
  * @param  Ctx Component object pointer.
  * @param  AddressSize Address size.
  * @param  pData Pointer to the data buffer.
  * @param  WriteAddr Write start address.
  * @param  Size Size of data to program, from 1 to IS25LX512M_PAGE_SIZE.
  * @retval error status
  */
int32_t IS25LX512M_PageProgramSTR(XSPI_HandleTypeDef *Ctx, IS25LX512M_AddressSize_t AddressSize,
                                  uint8_t *pData, uint32_t WriteAddr, uint32_t Size)
{
  XSPI_RegularCmdTypeDef command = {0};
  IS25LX512M_Command(&command, IS25LX512M_SPI_MODE, IS25LX512M_STR_TRANSFER, IS25LX512M_PAGE_PROGRAM_CMD,
                     WriteAddr, HAL_XSPI_ADDRESS_1_LINE, HAL_XSPI_DATA_1_LINE, Size, 0U);
  command.AddressWidth = (AddressSize == IS25LX512M_3BYTES_SIZE) ? HAL_XSPI_ADDRESS_24_BITS : HAL_XSPI_ADDRESS_32_BITS;

  if (HAL_XSPI_Command(Ctx, &command, HAL_XSPI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
  {
    return IS25LX512M_ERROR;
  }
  if (HAL_XSPI_Transmit(Ctx, pData, HAL_XSPI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
  {
    return IS25LX512M_ERROR;
  }

  return IS25LX512M_OK;
}

/**
  * @brief  Program an amount of data to the memory in octal DDR mode.
  * @param  Ctx Component object pointer.
  * @param  pData Pointer to the data buffer.
  * @param  WriteAddr Write start address.
  * @param  Size Size of data to program, from 1 to IS25LX512M_PAGE_SIZE.
  * @retval error status
  */
int32_t IS25LX512M_PageProgramDTR(XSPI_HandleTypeDef *Ctx, uint8_t *pData, uint32_t WriteAddr, uint32_t Size)
{
  XSPI_RegularCmdTypeDef command = {0};

  IS25LX512M_Command(&command, IS25LX512M_OPI_MODE, IS25LX512M_DTR_TRANSFER, IS25LX512M_OCTAL_PAGE_PROGRAM_CMD,
                     WriteAddr,
                     HAL_XSPI_ADDRESS_8_LINES, HAL_XSPI_DATA_8_LINES, Size, 0U);
  command.DQSMode = HAL_XSPI_DQS_DISABLE;

  if (HAL_XSPI_Command(Ctx, &command, HAL_XSPI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
  {
    return IS25LX512M_ERROR;
  }
  if (HAL_XSPI_Transmit(Ctx, pData, HAL_XSPI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
  {
    return IS25LX512M_ERROR;
  }

  return IS25LX512M_OK;
}

/**
  * @brief  Erase a block of the memory.
  * @param  Ctx Component object pointer.
  * @param  Mode Interface mode.
  * @param  Rate Transfer rate.
  * @param  AddressSize Address size.
  * @param  BlockAddress Block address to erase.
  * @param  BlockSize Block erase type.
  * @retval error status
  */
int32_t IS25LX512M_BlockErase(XSPI_HandleTypeDef *Ctx, IS25LX512M_Interface_t Mode, IS25LX512M_Transfer_t Rate,
                              IS25LX512M_AddressSize_t AddressSize, uint32_t BlockAddress, IS25LX512M_Erase_t BlockSize)
{
  XSPI_RegularCmdTypeDef command = {0};
  uint32_t instruction;

  if (BlockSize == IS25LX512M_ERASE_CHIP)
  {
    return IS25LX512M_ChipErase(Ctx, Mode, Rate);
  }
  if (BlockSize == IS25LX512M_ERASE_4K)
  {
    instruction = (Mode == IS25LX512M_SPI_MODE)
                  ? IS25LX512M_ERASE_SUBSECTOR_4K_CMD
                  : IS25LX512M_OCTAL_ERASE_SUBSECTOR_4K_CMD;
  }
  else if (BlockSize == IS25LX512M_ERASE_128K)
  {
    instruction = (Mode == IS25LX512M_SPI_MODE)
                  ? IS25LX512M_ERASE_SECTOR_128K_CMD
                  : IS25LX512M_OCTAL_ERASE_SECTOR_128K_CMD;
  }
  else
  {
    instruction = (Mode == IS25LX512M_SPI_MODE)
                  ? IS25LX512M_ERASE_SUBSECTOR_32K_CMD
                  : IS25LX512M_OCTAL_ERASE_SUBSECTOR_32K_CMD;
  }

  IS25LX512M_Command(&command, Mode, Rate, instruction, BlockAddress,
                     (Mode == IS25LX512M_SPI_MODE) ? HAL_XSPI_ADDRESS_1_LINE : HAL_XSPI_ADDRESS_8_LINES,
                     HAL_XSPI_DATA_NONE, 0U, 0U);
  if ((Mode == IS25LX512M_OPI_MODE) && (AddressSize == IS25LX512M_3BYTES_SIZE))
  {
    return IS25LX512M_ERROR;
  }
  command.AddressWidth = (AddressSize == IS25LX512M_3BYTES_SIZE) ? HAL_XSPI_ADDRESS_24_BITS : HAL_XSPI_ADDRESS_32_BITS;

  return (HAL_XSPI_Command(Ctx, &command, HAL_XSPI_TIMEOUT_DEFAULT_VALUE) == HAL_OK) ? IS25LX512M_OK : IS25LX512M_ERROR;
}

/**
  * @brief  Erase the whole memory.
  * @param  Ctx Component object pointer.
  * @param  Mode Interface mode.
  * @param  Rate Transfer rate.
  * @retval error status
  */
int32_t IS25LX512M_ChipErase(XSPI_HandleTypeDef *Ctx, IS25LX512M_Interface_t Mode, IS25LX512M_Transfer_t Rate)
{
  return IS25LX512M_Send(Ctx, Mode, Rate,
                         (Mode == IS25LX512M_SPI_MODE) ? IS25LX512M_ERASE_CHIP_CMD : IS25LX512M_OCTAL_ERASE_CHIP_CMD);
}

/**
  * @brief  Suspend an in-progress program or erase operation.
  * @param  Ctx Component object pointer.
  * @param  Mode Interface mode.
  * @param  Rate Transfer rate.
  * @retval error status
  */
int32_t IS25LX512M_Suspend(XSPI_HandleTypeDef *Ctx, IS25LX512M_Interface_t Mode, IS25LX512M_Transfer_t Rate)
{
  return IS25LX512M_Send(Ctx, Mode, Rate,
                         (Mode == IS25LX512M_SPI_MODE) ? IS25LX512M_SUSPEND_CMD : IS25LX512M_OCTAL_SUSPEND_CMD);
}

/**
  * @brief  Resume a suspended program or erase operation.
  * @param  Ctx Component object pointer.
  * @param  Mode Interface mode.
  * @param  Rate Transfer rate.
  * @retval error status
  */
int32_t IS25LX512M_Resume(XSPI_HandleTypeDef *Ctx, IS25LX512M_Interface_t Mode, IS25LX512M_Transfer_t Rate)
{
  return IS25LX512M_Send(Ctx, Mode, Rate,
                         (Mode == IS25LX512M_SPI_MODE) ? IS25LX512M_RESUME_CMD : IS25LX512M_OCTAL_RESUME_CMD);
}

/**
  * @brief  Enable write and erase operations.
  * @param  Ctx Component object pointer.
  * @param  Mode Interface mode.
  * @param  Rate Transfer rate.
  * @retval error status
  */
int32_t IS25LX512M_WriteEnable(XSPI_HandleTypeDef *Ctx, IS25LX512M_Interface_t Mode, IS25LX512M_Transfer_t Rate)
{
  return IS25LX512M_Send(Ctx, Mode, Rate,
                         (Mode == IS25LX512M_SPI_MODE) ? IS25LX512M_WRITE_ENABLE_CMD
                         : IS25LX512M_OCTAL_WRITE_ENABLE_CMD);
}

/**
  * @brief  Disable write and erase operations.
  * @param  Ctx Component object pointer.
  * @param  Mode Interface mode.
  * @param  Rate Transfer rate.
  * @retval error status
  */
int32_t IS25LX512M_WriteDisable(XSPI_HandleTypeDef *Ctx, IS25LX512M_Interface_t Mode, IS25LX512M_Transfer_t Rate)
{
  return IS25LX512M_Send(Ctx, Mode, Rate,
                         (Mode == IS25LX512M_SPI_MODE)
                         ? IS25LX512M_WRITE_DISABLE_CMD
                         : IS25LX512M_OCTAL_WRITE_DISABLE_CMD);
}

/**
  * @brief  Read a one-byte ISSI register.
  * @param  Ctx Component object pointer.
  * @param  Mode Interface mode.
  * @param  Rate Transfer rate.
  * @param  Instruction Register read instruction.
  * @param  Address Register address.
  * @param  AddressMode XSPI address mode.
  * @param  Value Pointer to the returned register value.
  * @retval error status
  */
static int32_t IS25LX512M_ReadRegister(XSPI_HandleTypeDef *Ctx, IS25LX512M_Interface_t Mode, IS25LX512M_Transfer_t Rate,
                                       IS25LX512M_AddressSize_t AddressSize, uint32_t Instruction, uint32_t Address,
                                       uint32_t AddressMode, uint8_t *Value)
{
  XSPI_RegularCmdTypeDef command = {0};
  uint8_t data[2] = {0};

  IS25LX512M_Command(&command, Mode, Rate, Instruction, Address, AddressMode,
                     (Mode == IS25LX512M_SPI_MODE) ? HAL_XSPI_DATA_1_LINE : HAL_XSPI_DATA_8_LINES,
                     (Rate == IS25LX512M_DTR_TRANSFER) ? 2U : 1U,
                     (Mode == IS25LX512M_SPI_MODE) ? 0U : IS25LX512M_DUMMY_CYCLES_OCTAL_REG);
  command.AddressWidth = (AddressSize == IS25LX512M_3BYTES_SIZE) ? HAL_XSPI_ADDRESS_24_BITS : HAL_XSPI_ADDRESS_32_BITS;
  if (HAL_XSPI_Command(Ctx, &command, HAL_XSPI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
  {
    return IS25LX512M_ERROR;
  }
  if (HAL_XSPI_Receive(Ctx, data, HAL_XSPI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
  {
    return IS25LX512M_ERROR;
  }

  *Value = data[0];

  return IS25LX512M_OK;
}

/**
  * @brief  Read a volatile configuration register.
  * @param  Ctx Component object pointer.
  * @param  Mode Interface mode.
  * @param  Rate Transfer rate.
  * @param  AddressSize Address size.
  * @param  ReadAddr Configuration register address.
  * @param  Value Pointer to the returned register value.
  * @retval error status
  */
int32_t IS25LX512M_ReadConfigRegister(XSPI_HandleTypeDef *Ctx, IS25LX512M_Interface_t Mode,
                                      IS25LX512M_Transfer_t Rate, IS25LX512M_AddressSize_t AddressSize,
                                      uint32_t ReadAddr, uint8_t *Value)
{
  uint32_t instruction = (Mode == IS25LX512M_SPI_MODE)
                         ? IS25LX512M_READ_CONFIG_CMD
                         : IS25LX512M_OCTAL_READ_CONFIG_CMD;

  return IS25LX512M_ReadRegister(Ctx, Mode, Rate, AddressSize, instruction, ReadAddr,
                                 (Mode == IS25LX512M_SPI_MODE) ? HAL_XSPI_ADDRESS_1_LINE : HAL_XSPI_ADDRESS_8_LINES,
                                 Value);
}

/**
  * @brief  Write a volatile configuration register.
  * @param  Ctx Component object pointer.
  * @param  Mode Interface mode.
  * @param  Rate Transfer rate.
  * @param  AddressSize Address size.
  * @param  WriteAddr Configuration register address.
  * @param  Value Register value to write.
  * @retval error status
  */
int32_t IS25LX512M_WriteConfigRegister(XSPI_HandleTypeDef *Ctx, IS25LX512M_Interface_t Mode,
                                       IS25LX512M_Transfer_t Rate, IS25LX512M_AddressSize_t AddressSize,
                                       uint32_t WriteAddr, uint8_t Value)
{
  XSPI_RegularCmdTypeDef command = {0};
  uint32_t instruction = (Mode == IS25LX512M_SPI_MODE)
                         ? IS25LX512M_WRITE_CONFIG_CMD
                         : IS25LX512M_OCTAL_WRITE_CONFIG_CMD;

  IS25LX512M_Command(&command, Mode, Rate, instruction, WriteAddr,
                     (Mode == IS25LX512M_SPI_MODE) ? HAL_XSPI_ADDRESS_1_LINE : HAL_XSPI_ADDRESS_8_LINES,
                     (Mode == IS25LX512M_SPI_MODE) ? HAL_XSPI_DATA_1_LINE : HAL_XSPI_DATA_8_LINES,
                     (Rate == IS25LX512M_DTR_TRANSFER) ? 2U : 1U, 0U);
  command.AddressWidth = (AddressSize == IS25LX512M_3BYTES_SIZE) ? HAL_XSPI_ADDRESS_24_BITS : HAL_XSPI_ADDRESS_32_BITS;

  if (HAL_XSPI_Command(Ctx, &command, HAL_XSPI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
  {
    return IS25LX512M_ERROR;
  }
  if (HAL_XSPI_Transmit(Ctx, &Value, HAL_XSPI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
  {
    return IS25LX512M_ERROR;
  }

  return IS25LX512M_OK;
}

/**
  * @brief  Read the ISSI status register.
  * @param  Ctx Component object pointer.
  * @param  Mode Interface mode.
  * @param  Rate Transfer rate.
  * @param  Value Pointer to the returned register value.
  * @retval error status
  */
int32_t IS25LX512M_ReadStatusRegister(XSPI_HandleTypeDef *Ctx, IS25LX512M_Interface_t Mode, IS25LX512M_Transfer_t Rate,
                                      uint8_t *Value)
{
  return IS25LX512M_ReadRegister(Ctx, Mode, Rate,
                                 IS25LX512M_3BYTES_SIZE,
                                 (Mode == IS25LX512M_SPI_MODE)
                                 ? IS25LX512M_READ_STATUS_CMD
                                 : IS25LX512M_OCTAL_READ_STATUS_CMD,
                                 0U, HAL_XSPI_ADDRESS_NONE,
                                 Value);
}

/**
  * @brief  Read the ISSI flag status register.
  * @param  Ctx Component object pointer.
  * @param  Mode Interface mode.
  * @param  Rate Transfer rate.
  * @param  Value Pointer to the returned register value.
  * @retval error status
  */
int32_t IS25LX512M_ReadFlagStatusRegister(XSPI_HandleTypeDef *Ctx, IS25LX512M_Interface_t Mode,
                                          IS25LX512M_Transfer_t Rate, uint8_t *Value)
{
  return IS25LX512M_ReadRegister(Ctx, Mode, Rate,
                                 IS25LX512M_3BYTES_SIZE,
                                 (Mode == IS25LX512M_SPI_MODE)
                                 ? IS25LX512M_READ_FLAG_STATUS_CMD
                                 : IS25LX512M_OCTAL_READ_FLAG_CMD,
                                 0U, HAL_XSPI_ADDRESS_NONE,
                                 Value);
}

/**
  * @brief  Write the ISSI status register.
  * @param  Ctx Component object pointer.
  * @param  Mode Interface mode.
  * @param  Rate Transfer rate.
  * @param  Value Register value to write.
  * @retval error status
  */
int32_t IS25LX512M_WriteStatusRegister(XSPI_HandleTypeDef *Ctx, IS25LX512M_Interface_t Mode, IS25LX512M_Transfer_t Rate,
                                       uint8_t Value)
{
  XSPI_RegularCmdTypeDef command = {0};

  IS25LX512M_Command(&command, Mode, Rate,
                     (Mode == IS25LX512M_SPI_MODE) ? IS25LX512M_WRITE_STATUS_CMD : IS25LX512M_OCTAL_WRITE_STATUS_CMD,
                     0U,
                     (Mode == IS25LX512M_SPI_MODE) ? HAL_XSPI_ADDRESS_NONE : HAL_XSPI_ADDRESS_8_LINES,
                     (Mode == IS25LX512M_SPI_MODE) ? HAL_XSPI_DATA_1_LINE : HAL_XSPI_DATA_8_LINES, 1U, 0U);

  if (HAL_XSPI_Command(Ctx, &command, HAL_XSPI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
  {
    return IS25LX512M_ERROR;
  }
  if (HAL_XSPI_Transmit(Ctx, &Value, HAL_XSPI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
  {
    return IS25LX512M_ERROR;
  }

  return IS25LX512M_OK;
}

/**
  * @brief  Read the JEDEC identification bytes.
  * @param  Ctx Component object pointer.
  * @param  Mode Interface mode.
  * @param  Rate Transfer rate.
  * @param  ID Pointer to the returned identification data.
  * @retval error status
  */
int32_t IS25LX512M_ReadID(XSPI_HandleTypeDef *Ctx, IS25LX512M_Interface_t Mode, IS25LX512M_Transfer_t Rate, uint8_t *ID)
{
  XSPI_RegularCmdTypeDef command = {0};

  IS25LX512M_Command(&command, Mode, Rate,
                     (Mode == IS25LX512M_SPI_MODE) ? IS25LX512M_READ_ID_CMD : IS25LX512M_OCTAL_READ_ID_CMD,
                     0U, HAL_XSPI_ADDRESS_NONE,
                     (Mode == IS25LX512M_SPI_MODE) ? HAL_XSPI_DATA_1_LINE : HAL_XSPI_DATA_8_LINES,
                     (Rate == IS25LX512M_DTR_TRANSFER) ? 4U : 3U,
                     (Mode == IS25LX512M_SPI_MODE) ? 0U : IS25LX512M_DUMMY_CYCLES_OCTAL_REG);

  if (HAL_XSPI_Command(Ctx, &command, HAL_XSPI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
  {
    return IS25LX512M_ERROR;
  }
  if (HAL_XSPI_Receive(Ctx, ID, HAL_XSPI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
  {
    return IS25LX512M_ERROR;
  }

  return IS25LX512M_OK;
}

/**
  * @brief  Enable the software reset sequence.
  * @param  Ctx Component object pointer.
  * @param  Mode Interface mode.
  * @param  Rate Transfer rate.
  * @retval error status
  */
int32_t IS25LX512M_ResetEnable(XSPI_HandleTypeDef *Ctx, IS25LX512M_Interface_t Mode, IS25LX512M_Transfer_t Rate)
{
  return IS25LX512M_Send(Ctx, Mode, Rate,
                         (Mode == IS25LX512M_SPI_MODE)
                         ? IS25LX512M_RESET_ENABLE_CMD
                         : IS25LX512M_OCTAL_RESET_ENABLE_CMD);
}

/**
  * @brief  Reset the memory after reset enable.
  * @param  Ctx Component object pointer.
  * @param  Mode Interface mode.
  * @param  Rate Transfer rate.
  * @retval error status
  */
int32_t IS25LX512M_ResetMemory(XSPI_HandleTypeDef *Ctx, IS25LX512M_Interface_t Mode, IS25LX512M_Transfer_t Rate)
{
  return IS25LX512M_Send(Ctx, Mode, Rate,
                         (Mode == IS25LX512M_SPI_MODE)
                         ? IS25LX512M_RESET_MEMORY_CMD
                         : IS25LX512M_OCTAL_RESET_MEMORY_CMD);
}

/**
  * @brief  Enter deep power-down mode.
  * @param  Ctx Component object pointer.
  * @param  Mode Interface mode.
  * @param  Rate Transfer rate.
  * @retval error status
  */
int32_t IS25LX512M_EnterPowerDown(XSPI_HandleTypeDef *Ctx, IS25LX512M_Interface_t Mode, IS25LX512M_Transfer_t Rate)
{
  return IS25LX512M_Send(Ctx, Mode, Rate,
                         (Mode == IS25LX512M_SPI_MODE)
                         ? IS25LX512M_ENTER_POWER_DOWN_CMD
                         : IS25LX512M_OCTAL_ENTER_POWER_DOWN_CMD);
}

/**
  * @brief  Exit deep power-down mode.
  * @param  Ctx Component object pointer.
  * @param  Mode Interface mode.
  * @param  Rate Transfer rate.
  * @retval error status
  */
int32_t IS25LX512M_ExitPowerDown(XSPI_HandleTypeDef *Ctx, IS25LX512M_Interface_t Mode, IS25LX512M_Transfer_t Rate)
{
  return IS25LX512M_Send(Ctx, Mode, Rate,
                         (Mode == IS25LX512M_SPI_MODE)
                         ? IS25LX512M_EXIT_POWER_DOWN_CMD
                         : IS25LX512M_OCTAL_EXIT_POWER_DOWN_CMD);
}

/**
  * @brief  Enter 4-byte address mode in extended SPI mode.
  * @param  Ctx Component object pointer.
  * @param  Mode Interface mode.
  * @param  Rate Transfer rate.
  * @retval error status
  */
int32_t IS25LX512M_Enter4ByteAddressMode(XSPI_HandleTypeDef *Ctx, IS25LX512M_Interface_t Mode,
                                         IS25LX512M_Transfer_t Rate)
{
  if ((Mode != IS25LX512M_SPI_MODE) || (Rate != IS25LX512M_STR_TRANSFER))
  {
    return IS25LX512M_ERROR;
  }

  return IS25LX512M_Send(Ctx, IS25LX512M_SPI_MODE, IS25LX512M_STR_TRANSFER,
                         IS25LX512M_ENTER_4BYTE_ADDR_CMD);
}

/**
  * @brief  Exit 4-byte address mode in extended SPI mode.
  * @param  Ctx Component object pointer.
  * @param  Mode Interface mode.
  * @param  Rate Transfer rate.
  * @retval error status
  */
int32_t IS25LX512M_Exit4ByteAddressMode(XSPI_HandleTypeDef *Ctx, IS25LX512M_Interface_t Mode,
                                        IS25LX512M_Transfer_t Rate)
{
  if ((Mode != IS25LX512M_SPI_MODE) || (Rate != IS25LX512M_STR_TRANSFER))
  {
    return IS25LX512M_ERROR;
  }

  return IS25LX512M_Send(Ctx, IS25LX512M_SPI_MODE, IS25LX512M_STR_TRANSFER,
                         IS25LX512M_EXIT_4BYTE_ADDR_CMD);
}

/**
  * @brief  Enable memory-mapped mode for STR transfers.
  * @param  Ctx Component object pointer.
  * @param  Mode Interface mode.
  * @param  AddressSize Address size.
  * @retval error status
  */
int32_t IS25LX512M_EnableMemoryMappedSTR(XSPI_HandleTypeDef *Ctx, IS25LX512M_Interface_t Mode,
                                         IS25LX512M_AddressSize_t AddressSize)
{
  XSPI_RegularCmdTypeDef command = {0};
  XSPI_MemoryMappedTypeDef config = {0};

  /* This function is expected to be called only in SPI STR configuration */
  if (Mode != IS25LX512M_SPI_MODE)
  {
    return IS25LX512M_ERROR;
  }

  IS25LX512M_Command(&command, Mode, IS25LX512M_STR_TRANSFER,
                     IS25LX512M_FAST_READ_CMD, 0U,
                     HAL_XSPI_ADDRESS_1_LINE, HAL_XSPI_DATA_1_LINE, 0U,
                     IS25LX512M_DUMMY_CYCLES_FAST_READ);
  command.OperationType = HAL_XSPI_OPTYPE_READ_CFG;
  command.AddressWidth = (AddressSize == IS25LX512M_3BYTES_SIZE) ? HAL_XSPI_ADDRESS_24_BITS : HAL_XSPI_ADDRESS_32_BITS;

  if (HAL_XSPI_Command(Ctx, &command, HAL_XSPI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
  {
    return IS25LX512M_ERROR;
  }
  command.OperationType = HAL_XSPI_OPTYPE_WRITE_CFG;
  command.Instruction = IS25LX512M_PAGE_PROGRAM_CMD;
  command.DummyCycles = 0U;

  if (HAL_XSPI_Command(Ctx, &command, HAL_XSPI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
  {
    return IS25LX512M_ERROR;
  }
  config.TimeOutActivation = HAL_XSPI_TIMEOUT_COUNTER_DISABLE;

  return (HAL_XSPI_MemoryMapped(Ctx, &config) == HAL_OK) ? IS25LX512M_OK : IS25LX512M_ERROR;
}

/**
  * @brief  Enable memory-mapped mode for octal DDR transfers.
  * @param  Ctx Component object pointer.
  * @param  Mode Interface mode.
  * @retval error status
  */
int32_t IS25LX512M_EnableMemoryMappedDTR(XSPI_HandleTypeDef *Ctx, IS25LX512M_Interface_t Mode)
{
  XSPI_RegularCmdTypeDef command = {0};
  XSPI_MemoryMappedTypeDef config = {0};

  if (Mode != IS25LX512M_OPI_MODE)
  {
    return IS25LX512M_ERROR;
  }

  IS25LX512M_Command(&command, IS25LX512M_OPI_MODE, IS25LX512M_DTR_TRANSFER, IS25LX512M_OCTAL_READ_DTR_CMD, 0U,
                     HAL_XSPI_ADDRESS_8_LINES, HAL_XSPI_DATA_8_LINES, 0U, IS25LX512M_DUMMY_CYCLES_OCTAL_READ);

  command.OperationType = HAL_XSPI_OPTYPE_READ_CFG;
  if (HAL_XSPI_Command(Ctx, &command, HAL_XSPI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
  {
    return IS25LX512M_ERROR;
  }
  command.OperationType = HAL_XSPI_OPTYPE_WRITE_CFG;
  command.Instruction = IS25LX512M_OCTAL_PAGE_PROGRAM_CMD;
  command.DummyCycles = 0U;
  command.DQSMode = HAL_XSPI_DQS_DISABLE;
  if (HAL_XSPI_Command(Ctx, &command, HAL_XSPI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
  {
    return IS25LX512M_ERROR;
  }
  config.TimeOutActivation = HAL_XSPI_TIMEOUT_COUNTER_DISABLE;

  return (HAL_XSPI_MemoryMapped(Ctx, &config) == HAL_OK) ? IS25LX512M_OK : IS25LX512M_ERROR;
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
