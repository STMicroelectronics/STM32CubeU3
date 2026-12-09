/**
  ******************************************************************************
  * @file    st77916_reg.c
  * @author  MCD Application Team
  * @brief   This file provides unitary register function to control the ST77916
  *          LCD driver.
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

/* Includes ------------------------------------------------------------------*/
#include "st77916_reg.h"

/** @addtogroup BSP
  * @{
  */

/** @addtogroup Components
  * @{
  */

/** @addtogroup ST77916
  * @{
  */

/** @addtogroup ST77916_REG_Exported_Functions
  * @{
  */
/*******************************************************************************
  * Function Name : st77916_read_cmd.
  * Description   : Generic Reading function.
  * Input         : Driver context, Command, length of buffer.
  * Output        : Status.
  *******************************************************************************/
int32_t st77916_read_cmd(ST77916_ctx_t *ctx, uint8_t cmd, uint8_t *data, uint32_t length)
{
  return ctx->ReadCmd(ctx->handle, cmd, data, length);
}

/*******************************************************************************
  * Function Name : st77916_write_cmd.
  * Description   : Generic Writing function.
  * Input         : Driver context, Command, data to be written,
                  length of buffer.
  * Output        : Status.
  *******************************************************************************/
int32_t st77916_write_cmd(ST77916_ctx_t *ctx, uint8_t cmd, uint8_t *data, uint32_t length)
{
  return ctx->WriteCmd(ctx->handle, cmd, data, length);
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

/**
  * @}
  */
