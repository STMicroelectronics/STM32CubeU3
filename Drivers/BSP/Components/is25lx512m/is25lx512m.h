/**
  ******************************************************************************
  * @file    is25lx512m.h
  * @modify  MCD Application Team
  * @brief   This file contains all the description of the
  *          IS25LX512M OctoSPI memory.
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

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef IS25LX512M_H
#define IS25LX512M_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "is25lx512m_conf.h"

/** @addtogroup BSP
  * @{
  */

/** @addtogroup Components
  * @{
  */

/** @addtogroup IS25LX512M
  * @{
  */

/** @defgroup IS25LX512M_Exported_Constants IS25LX512M Exported Constants
  * @{
  */

/**
  * @brief  IS25LX512M Size configuration
  */
#define IS25LX512M_FLASH_SIZE                (uint32_t)(64U * 1024U * 1024U) /*!< 512 Mbits = 64 MBytes                        */
#define IS25LX512M_PAGE_SIZE                 256U                            /*!< Page size in bytes                           */
#define IS25LX512M_SUBSECTOR_4K              (uint32_t)(4U * 1024U)          /*!< 4-KByte subsector                            */
#define IS25LX512M_SUBSECTOR_32K             (uint32_t)(32U * 1024U)         /*!< 32-KByte subsector                           */
#define IS25LX512M_SECTOR_128K               (uint32_t)(128U * 1024U)        /*!< 128-KByte sector                             */

/**
  * @brief  IS25LX512M Timing configuration
  */
#define IS25LX512M_BULK_ERASE_MAX_TIME       460000U                         /*!< Maximum chip erase time in milliseconds      */
#define IS25LX512M_SECTOR_ERASE_MAX_TIME     2000U                           /*!< Maximum 128-KByte erase time in milliseconds */
#define IS25LX512M_SUBSECTOR_ERASE_MAX_TIME  500U                            /*!< Maximum 4-KByte erase time in milliseconds   */
#define IS25LX512M_WRITE_REG_MAX_TIME        40U                             /*!< Maximum register write time in milliseconds  */

#define IS25LX512M_RESET_MAX_TIME            100U                            /*!< Maximum reset time in milliseconds           */

#define IS25LX512M_AUTOPOLLING_INTERVAL_TIME 0x10U                           /*!< Automatic polling interval                   */

/**
  * @brief  IS25LX512M Error codes
  */
#define IS25LX512M_OK                        0                               /*!< Operation completed successfully             */
#define IS25LX512M_ERROR                     (-1)                            /*!< Operation failed                             */

/******************************************************************************
  * @brief  IS25LX512M Commands
  ****************************************************************************/

/*******************************************************************/
/********************************* SPI  ****************************/
/*******************************************************************/
#define IS25LX512M_READ_CMD                        0x03U   /*!< Read data bytes                               */
#define IS25LX512M_FAST_READ_CMD                   0x0BU   /*!< Read data bytes at high speed                 */
#define IS25LX512M_PAGE_PROGRAM_CMD                0x02U   /*!< Page program                                  */
#define IS25LX512M_ERASE_SUBSECTOR_4K_CMD          0x20U   /*!< Erase 4-KByte subsector                       */
#define IS25LX512M_ERASE_SUBSECTOR_32K_CMD         0x52U   /*!< Erase 32-KByte subsector                      */
#define IS25LX512M_ERASE_SECTOR_128K_CMD           0xD8U   /*!< Erase 128-KByte sector                        */
#define IS25LX512M_ERASE_CHIP_CMD                  0xC7U   /*!< Chip erase                                    */
#define IS25LX512M_WRITE_ENABLE_CMD                0x06U   /*!< Write enable                                  */
#define IS25LX512M_WRITE_DISABLE_CMD               0x04U   /*!< Write disable                                 */
#define IS25LX512M_READ_ID_CMD                     0x9FU   /*!< Read JEDEC identification                     */
#define IS25LX512M_READ_STATUS_CMD                 0x05U   /*!< Read status register                          */
#define IS25LX512M_READ_FLAG_STATUS_CMD            0x70U   /*!< Read flag status register                     */
#define IS25LX512M_READ_CONFIG_CMD                 0x85U   /*!< Read configuration register                   */
#define IS25LX512M_WRITE_CONFIG_CMD                0x81U   /*!< Write configuration register                  */
#define IS25LX512M_WRITE_STATUS_CMD                0x01U   /*!< Write status register                         */
#define IS25LX512M_RESET_ENABLE_CMD                0x66U   /*!< Reset enable                                  */
#define IS25LX512M_RESET_MEMORY_CMD                0x99U   /*!< Reset memory                                  */
#define IS25LX512M_SUSPEND_CMD                     0x75U   /*!< Program/erase suspend                         */
#define IS25LX512M_RESUME_CMD                      0x7AU   /*!< Program/erase resume                          */
#define IS25LX512M_ENTER_POWER_DOWN_CMD            0xB9U   /*!< Enter deep power-down                         */
#define IS25LX512M_EXIT_POWER_DOWN_CMD             0xABU   /*!< Exit deep power-down                          */
#define IS25LX512M_ENTER_4BYTE_ADDR_CMD            0xB7U   /*!< Enter 4-byte address mode                     */
#define IS25LX512M_EXIT_4BYTE_ADDR_CMD             0xE9U   /*!< Exit 4-byte address mode                      */

/*******************************************************************/
/********************************* OPI  ****************************/
/*******************************************************************/

/***** READ/WRITE MEMORY Operations  ****************************/
#define IS25LX512M_OCTAL_READ_DTR_CMD              0xFD02U /*!< Octal DTR read                                */
#define IS25LX512M_OCTAL_PAGE_PROGRAM_CMD          0x02FDU /*!< Octal page program                            */
#define IS25LX512M_OCTAL_ERASE_SUBSECTOR_4K_CMD    0x20DFU /*!< Octal 4-KByte subsector erase                 */
#define IS25LX512M_OCTAL_ERASE_SUBSECTOR_32K_CMD   0x52ADU /*!< Octal 32-KByte subsector erase                */
#define IS25LX512M_OCTAL_ERASE_SECTOR_128K_CMD     0xD827U /*!< Octal 128-KByte sector erase                  */
#define IS25LX512M_OCTAL_ERASE_CHIP_CMD            0xC738U /*!< Octal chip erase                              */
/***** Setting commands *******************************************************/
#define IS25LX512M_OCTAL_WRITE_ENABLE_CMD          0x06F9U /*!< Octal write enable                            */
#define IS25LX512M_OCTAL_WRITE_DISABLE_CMD         0x04FBU /*!< Octal write disable                           */
#define IS25LX512M_OCTAL_READ_ID_CMD               0x9F60U /*!< Octal Read JEDEC identification               */
#define IS25LX512M_OCTAL_READ_STATUS_CMD           0x05FAU /*!< Octal read status register                    */
#define IS25LX512M_OCTAL_READ_FLAG_CMD             0x70F0U /*!< Octal read flag status register               */
#define IS25LX512M_OCTAL_READ_CONFIG_CMD           0x8585U /*!< Octal read configuration register             */
#define IS25LX512M_OCTAL_WRITE_CONFIG_CMD          0x8181U /*!< Octal write configuration register            */
#define IS25LX512M_OCTAL_WRITE_STATUS_CMD          0x01FEU /*!< Octal write status register                   */
#define IS25LX512M_OCTAL_RESET_ENABLE_CMD          0x6699U /*!< Octal reset enable                            */
#define IS25LX512M_OCTAL_RESET_MEMORY_CMD          0x9966U /*!< Octal reset memory                            */
#define IS25LX512M_OCTAL_SUSPEND_CMD               0x758AU /*!< Octal program/erase suspend                   */
#define IS25LX512M_OCTAL_RESUME_CMD                0x7A85U /*!< Octal program/erase resume                    */
#define IS25LX512M_OCTAL_ENTER_POWER_DOWN_CMD      0xB946U /*!< Octal Enter deep power-down                   */
#define IS25LX512M_OCTAL_EXIT_POWER_DOWN_CMD       0xAB54U /*!< Octal Exit deep power-down                    */

/******************************************************************************
  * @brief  IS25LX512M Registers
  ****************************************************************************/
/* Status Register */
#define IS25LX512M_SR_WIP_MASK               0x01U   /*!< Status register write-in-progress bit              */
#define IS25LX512M_SR_WIP_READY              0x00U   /*!< Status register write-in-progress ready            */
#define IS25LX512M_SR_WIP_BUSY               0x01U   /*!< Status register write-in-progress busy             */
#define IS25LX512M_SR_WEL                    0x02U   /*!< Status register write-enable-latch bit             */
#define IS25LX512M_SR_BP                     0x5CU   /*!< Block Protection against program and erase operations */

/* Flag Status Register */
#define IS25LX512M_FSR_ADDRESSING            0x01U   /*!< Flag status register 3 or 4 bytes address mode bit */
#define IS25LX512M_FSR_PROTECTION            0x02U   /*!< Flag status register protection error bit          */
#define IS25LX512M_FSR_PROGRAM_SUSPEND       0x04U   /*!< Flag status register program-suspend bit           */
#define IS25LX512M_FSR_PROGRAM_FAIL          0x10U   /*!< Flag status register program-fail bit              */
#define IS25LX512M_FSR_ERASE_FAIL            0x20U   /*!< Flag status register erase-fail bit                */
#define IS25LX512M_FSR_ERASE_SUSPEND         0x40U   /*!< Flag status register erase-suspend bit             */
#define IS25LX512M_FSR_READY                 0x80U   /*!< Flag status register ready bit                     */

/* Configuration Registers */
/* Address : 0x00000000 : I/O mode */
#define IS25LX512M_CR_ADDR_MODE              0x00000000U  /*!< I/O protocol and DQS configuration register   */
#define IS25LX512M_CR_SPI                    0xFFU        /*!< STR SPI Enable                                */
#define IS25LX512M_CR_DOPI                   0xE7U        /*!< DTR OPI Enable                                */

/* Address : 0x00000001 : Dummy cycles */
#define IS25LX512M_CR_ADDR_DC                0x00000001U  /*!< Dummy-cycle configuration register            */
#define IS25LX512M_CR_DC                     0x1FU        /*!< Dummy cycle mask                              */
#define IS25LX512M_CR_DC_01_CYCLE            0x01U        /*!< 1 Dummy cycle                                 */
#define IS25LX512M_CR_DC_02_CYCLES           0x02U        /*!< 2 Dummy cycles                                */
#define IS25LX512M_CR_DC_03_CYCLES           0x03U        /*!< 3 Dummy cycles                                */
#define IS25LX512M_CR_DC_04_CYCLES           0x04U        /*!< 4 Dummy cycles                                */
#define IS25LX512M_CR_DC_05_CYCLES           0x05U        /*!< 5 Dummy cycles                                */
#define IS25LX512M_CR_DC_06_CYCLES           0x06U        /*!< 6 Dummy cycles                                */
#define IS25LX512M_CR_DC_07_CYCLES           0x07U        /*!< 7 Dummy cycles                                */
#define IS25LX512M_CR_DC_08_CYCLES           0x08U        /*!< 8 Dummy cycles                                */
#define IS25LX512M_CR_DC_09_CYCLES           0x09U        /*!< 9 Dummy cycles                                */
#define IS25LX512M_CR_DC_10_CYCLES           0x0AU        /*!< 10 Dummy cycles                               */
#define IS25LX512M_CR_DC_11_CYCLES           0x0BU        /*!< 11 Dummy cycles                               */
#define IS25LX512M_CR_DC_12_CYCLES           0x0CU        /*!< 12 Dummy cycles                               */
#define IS25LX512M_CR_DC_13_CYCLES           0x0DU        /*!< 13 Dummy cycles                               */
#define IS25LX512M_CR_DC_14_CYCLES           0x0EU        /*!< 14 Dummy cycles                               */
#define IS25LX512M_CR_DC_15_CYCLES           0x0FU        /*!< 15 Dummy cycles                               */
#define IS25LX512M_CR_DC_16_CYCLES           0x10U        /*!< 16 Dummy cycles                               */
#define IS25LX512M_CR_DC_17_CYCLES           0x11U        /*!< 17 Dummy cycles                               */
#define IS25LX512M_CR_DC_18_CYCLES           0x12U        /*!< 18 Dummy cycles                               */
#define IS25LX512M_CR_DC_19_CYCLES           0x13U        /*!< 19 Dummy cycles                               */
#define IS25LX512M_CR_DC_20_CYCLES           0x14U        /*!< 20 Dummy cycles                               */
#define IS25LX512M_CR_DC_21_CYCLES           0x15U        /*!< 21 Dummy cycles                               */
#define IS25LX512M_CR_DC_22_CYCLES           0x16U        /*!< 22 Dummy cycles                               */
#define IS25LX512M_CR_DC_23_CYCLES           0x17U        /*!< 23 Dummy cycles                               */
#define IS25LX512M_CR_DC_24_CYCLES           0x18U        /*!< 24 Dummy cycles                               */
#define IS25LX512M_CR_DC_25_CYCLES           0x19U        /*!< 25 Dummy cycles                               */
#define IS25LX512M_CR_DC_26_CYCLES           0x1AU        /*!< 26 Dummy cycles                               */
#define IS25LX512M_CR_DC_27_CYCLES           0x1BU        /*!< 27 Dummy cycles                               */
#define IS25LX512M_CR_DC_28_CYCLES           0x1CU        /*!< 28 Dummy cycles                               */
#define IS25LX512M_CR_DC_29_CYCLES           0x1DU        /*!< 29 Dummy cycles                               */
#define IS25LX512M_CR_DC_30_CYCLES           0x1EU        /*!< 30 Dummy cycles                               */
#define IS25LX512M_CR_DC_31_CYCLES           0x1FU        /*!< 31 Dummy cycles                               */

/* Address : 0x00000003 :  Output-driver-strength */
#define IS25LX512M_CR_ADDR_ODS               0x00000003U  /*!< Output-driver-strength configuration register */
#define IS25LX512M_CR_ODS_50_OHMS            0xFFU        /*!< Output-driver-strength set to 50 Ohms         */
#define IS25LX512M_CR_ODS_35_OHMS            0xFEU        /*!< Output-driver-strength set to 35 Ohms         */
#define IS25LX512M_CR_ODS_25_OHMS            0xFDU        /*!< Output-driver-strength set to 25 Ohms         */
#define IS25LX512M_CR_ODS_18_OHMS            0xFCU        /*!< Output-driver-strength set to 18 Ohms         */

/**
  * @}
  */

/** @defgroup IS25LX512M_Exported_Types IS25LX512M Exported Types
  * @{
  */

typedef struct
{
  uint32_t FlashSize;                        /*!< Size of the flash                             */
  uint32_t EraseSectorSize;                  /*!< Size of sectors for the erase operation       */
  uint32_t EraseSectorsNumber;               /*!< Number of sectors for the erase operation     */
  uint32_t EraseSubSectorSize;               /*!< Size of subsector for the erase operation     */
  uint32_t EraseSubSectorNumber;             /*!< Number of subsector for the erase operation   */
  uint32_t EraseSubSector1Size;              /*!< Size of subsector 1 for the erase operation   */
  uint32_t EraseSubSector1Number;            /*!< Number of subsector 1 for the erase operation */
  uint32_t ProgPageSize;                     /*!< Size of pages for the program operation       */
  uint32_t ProgPagesNumber;                  /*!< Number of pages for the program operation     */
} IS25LX512M_Info_t;

typedef enum
{
  IS25LX512M_SPI_MODE = 0,                   /*!< 1-1-1 commands, Power on H/W default setting  */
  IS25LX512M_OPI_MODE                        /*!< 8-8-8 commands                                */
} IS25LX512M_Interface_t;

typedef enum
{
  IS25LX512M_STR_TRANSFER = 0,               /*!< Single Transfer Rate                          */
  IS25LX512M_DTR_TRANSFER                    /*!< Double Transfer Rate                          */
} IS25LX512M_Transfer_t;

typedef enum
{
  IS25LX512M_ERASE_4K = 0,                   /*!< 4K size subsector erase                       */
  IS25LX512M_ERASE_32K,                      /*!< 32K size subsector erase                      */
  IS25LX512M_ERASE_128K,                     /*!< 128K size sector erase                        */
  IS25LX512M_ERASE_CHIP                      /*!< Chip erase                                    */
} IS25LX512M_Erase_t;

typedef enum
{
  IS25LX512M_3BYTES_SIZE = 0,                /*!< 3 Bytes address mode                          */
  IS25LX512M_4BYTES_SIZE                     /*!< 4 Bytes address mode                          */
} IS25LX512M_AddressSize_t;

/**
  * @}
  */

/** @defgroup IS25LX512M_Exported_Functions IS25LX512M Exported Functions
  * @{
  */

/* Combined commands */
int32_t IS25LX512M_GetFlashInfo(IS25LX512M_Info_t *pInfo);
int32_t IS25LX512M_AutoPollingMemReady(XSPI_HandleTypeDef *Ctx, IS25LX512M_Interface_t Mode,
                                       IS25LX512M_Transfer_t Rate);

/* Read/Write Array Commands **************************************************/
int32_t IS25LX512M_ReadSTR(XSPI_HandleTypeDef *Ctx, IS25LX512M_AddressSize_t AddressSize,
                           uint8_t *pData, uint32_t ReadAddr, uint32_t Size);
int32_t IS25LX512M_ReadDTR(XSPI_HandleTypeDef *Ctx, uint8_t *pData, uint32_t ReadAddr, uint32_t Size);
int32_t IS25LX512M_PageProgramSTR(XSPI_HandleTypeDef *Ctx, IS25LX512M_AddressSize_t AddressSize,
                                  uint8_t *pData, uint32_t WriteAddr, uint32_t Size);
int32_t IS25LX512M_PageProgramDTR(XSPI_HandleTypeDef *Ctx, uint8_t *pData, uint32_t WriteAddr, uint32_t Size);
int32_t IS25LX512M_BlockErase(XSPI_HandleTypeDef *Ctx, IS25LX512M_Interface_t Mode, IS25LX512M_Transfer_t Rate,
                              IS25LX512M_AddressSize_t AddressSize,
                              uint32_t BlockAddress, IS25LX512M_Erase_t BlockSize);
int32_t IS25LX512M_ChipErase(XSPI_HandleTypeDef *Ctx, IS25LX512M_Interface_t Mode, IS25LX512M_Transfer_t Rate);
int32_t IS25LX512M_EnableMemoryMappedSTR(XSPI_HandleTypeDef *Ctx, IS25LX512M_Interface_t Mode,
                                         IS25LX512M_AddressSize_t AddressSize);
int32_t IS25LX512M_EnableMemoryMappedDTR(XSPI_HandleTypeDef *Ctx, IS25LX512M_Interface_t Mode);
int32_t IS25LX512M_Suspend(XSPI_HandleTypeDef *Ctx, IS25LX512M_Interface_t Mode, IS25LX512M_Transfer_t Rate);
int32_t IS25LX512M_Resume(XSPI_HandleTypeDef *Ctx, IS25LX512M_Interface_t Mode, IS25LX512M_Transfer_t Rate);

/* Register/Setting Commands **************************************************/
int32_t IS25LX512M_WriteEnable(XSPI_HandleTypeDef *Ctx, IS25LX512M_Interface_t Mode, IS25LX512M_Transfer_t Rate);
int32_t IS25LX512M_WriteDisable(XSPI_HandleTypeDef *Ctx, IS25LX512M_Interface_t Mode, IS25LX512M_Transfer_t Rate);
int32_t IS25LX512M_ReadStatusRegister(XSPI_HandleTypeDef *Ctx, IS25LX512M_Interface_t Mode,
                                      IS25LX512M_Transfer_t Rate, uint8_t *Value);
int32_t IS25LX512M_ReadFlagStatusRegister(XSPI_HandleTypeDef *Ctx, IS25LX512M_Interface_t Mode,
                                          IS25LX512M_Transfer_t Rate, uint8_t *Value);
int32_t IS25LX512M_ReadConfigRegister(XSPI_HandleTypeDef *Ctx, IS25LX512M_Interface_t Mode,
                                      IS25LX512M_Transfer_t Rate, IS25LX512M_AddressSize_t AddressSize,
                                      uint32_t ReadAddr, uint8_t *Value);
int32_t IS25LX512M_WriteStatusRegister(XSPI_HandleTypeDef *Ctx, IS25LX512M_Interface_t Mode, IS25LX512M_Transfer_t Rate,
                                       uint8_t Value);
int32_t IS25LX512M_WriteConfigRegister(XSPI_HandleTypeDef *Ctx, IS25LX512M_Interface_t Mode,
                                       IS25LX512M_Transfer_t Rate, IS25LX512M_AddressSize_t AddressSize,
                                       uint32_t WriteAddr, uint8_t Value);

/* ID/Security Commands *******************************************************/
int32_t IS25LX512M_ReadID(XSPI_HandleTypeDef *Ctx, IS25LX512M_Interface_t Mode, IS25LX512M_Transfer_t Rate,
                          uint8_t *ID);

/* Reset Commands *************************************************************/
int32_t IS25LX512M_ResetEnable(XSPI_HandleTypeDef *Ctx, IS25LX512M_Interface_t Mode, IS25LX512M_Transfer_t Rate);
int32_t IS25LX512M_ResetMemory(XSPI_HandleTypeDef *Ctx, IS25LX512M_Interface_t Mode, IS25LX512M_Transfer_t Rate);
int32_t IS25LX512M_EnterPowerDown(XSPI_HandleTypeDef *Ctx, IS25LX512M_Interface_t Mode, IS25LX512M_Transfer_t Rate);
int32_t IS25LX512M_ExitPowerDown(XSPI_HandleTypeDef *Ctx, IS25LX512M_Interface_t Mode, IS25LX512M_Transfer_t Rate);
int32_t IS25LX512M_Enter4ByteAddressMode(XSPI_HandleTypeDef *Ctx, IS25LX512M_Interface_t Mode,
                                         IS25LX512M_Transfer_t Rate);
int32_t IS25LX512M_Exit4ByteAddressMode(XSPI_HandleTypeDef *Ctx, IS25LX512M_Interface_t Mode,
                                        IS25LX512M_Transfer_t Rate);

/**
  * @}
  */

#ifdef __cplusplus
}
#endif

#endif /* IS25LX512M_H */

/**
  * @}
  */

/**
  * @}
  */

/**
  * @}
  */
