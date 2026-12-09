/**
  *
  * Copyright (c) 2021 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */

#include "platform.h"

/**
	* @brief Read one byte from a sensor register.
	* @param p_platform Platform context containing the read callback.
	* @param RegisterAdress Sensor register address.
	* @param p_value Output byte.
	* @retval 0 on success, otherwise a platform error code.
	*/
uint8_t VL53L8CX_RdByte(
		VL53L8CX_Platform *p_platform,
		uint16_t RegisterAdress,
		uint8_t *p_value)
{
  return p_platform->Read(p_platform->address, RegisterAdress, p_value, 1U);
}

/**
	* @brief Write one byte to a sensor register.
	* @param p_platform Platform context containing the write callback.
	* @param RegisterAdress Sensor register address.
	* @param value Byte to write.
	* @retval 0 on success, otherwise a platform error code.
	*/
uint8_t VL53L8CX_WrByte(
		VL53L8CX_Platform *p_platform,
		uint16_t RegisterAdress,
		uint8_t value)
{
  return p_platform->Write(p_platform->address, RegisterAdress, &value, 1U);
}

/**
	* @brief Write a block of bytes to consecutive sensor registers.
	* @param p_platform Platform context containing the write callback.
	* @param RegisterAdress First sensor register address.
	* @param p_values Data to write.
	* @param size Number of bytes to write.
	* @retval 0 on success, otherwise a platform error code.
	*/
uint8_t VL53L8CX_WrMulti(
		VL53L8CX_Platform *p_platform,
		uint16_t RegisterAdress,
		uint8_t *p_values,
		uint32_t size)
{
  return p_platform->Write(p_platform->address, RegisterAdress, p_values, size);
}

/**
	* @brief Read a block of bytes from consecutive sensor registers.
	* @param p_platform Platform context containing the read callback.
	* @param RegisterAdress First sensor register address.
	* @param p_values Output data buffer.
	* @param size Number of bytes to read.
	* @retval 0 on success, otherwise a platform error code.
	*/
uint8_t VL53L8CX_RdMulti(
		VL53L8CX_Platform *p_platform,
		uint16_t RegisterAdress,
		uint8_t *p_values,
		uint32_t size)
{
  return p_platform->Read(p_platform->address, RegisterAdress, p_values, size);
}

/**
	* @brief Reverse the byte order of each 32-bit word in a buffer.
	* @param buffer Buffer modified in place.
	* @param size Buffer size in bytes; it must be a multiple of four.
	* @retval None.
	*/
void VL53L8CX_SwapBuffer(
		uint8_t 		*buffer,
		uint16_t 	 	 size)
{
    uint32_t i;
    uint32_t tmp;
	
	/* Example of possible implementation using <string.h> */
	for(i = 0; i < size; i = i + 4) 
	{
		tmp = (
		  buffer[i]<<24)
		|(buffer[i+1]<<16)
		|(buffer[i+2]<<8)
		|(buffer[i+3]);
		
		memcpy(&(buffer[i]), &tmp, 4);
	}
}	

/**
	* @brief Wait for a platform duration.
	* @param p_platform Platform context containing the tick callback.
	* @param TimeMs Delay in milliseconds.
	* @retval 0.
	*/
uint8_t VL53L8CX_WaitMs(
		VL53L8CX_Platform *p_platform,
		uint32_t TimeMs)
{
  uint32_t tickstart;
  tickstart = p_platform->GetTick();

  while ((p_platform->GetTick() - tickstart) < TimeMs);

  return 0;
}

