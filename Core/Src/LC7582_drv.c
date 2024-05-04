/*
 * LC7582_drv.c
 *
 *  Created on: Apr 30, 2024
 *      Author: hayan
 */

#include <stdlib.h>
#include <string.h>
#include "LC7582_drv.h"

/**
 * @fn LC7582_HANDLE *LC7582_Init( LC7582_IO)
 * @brief pseudo-LC7582 initialize
 *
 * @param io	LC7582 IO
 * @return		LC7582 driver handle
 */
LC7582_HANDLE *LC7582_Init( LC7582_IO io)
{
	LC7582_HANDLE *ret = malloc( sizeof(LC7582_HANDLE));
	if( ret == NULL) return ret;

	memset( ret, 0, sizeof(LC7582_HANDLE));
	ret->PINS = io;
	ret->STATE = LC7582_IDLE;

	return ret;
}

/**
 * @fn bool LC7582_GetDat0Fin( LC7582_HANDLE *)
 * @brief get CS0 ON/OFF
 *
 * @param handle	LC7582 driver handle
 * @return			CS0 ON/OFF flag
 */
bool LC7582_GetDat0Fin( LC7582_HANDLE *handle)
{
	bool ret;

	__disable_irq();
	ret = handle->DATA0_FIN;
	__enable_irq();

	return ret;
}

/**
 * @fn bool LC7582_GetDat1Fin( LC7582_HANDLE *)
 * @brief get CS1 ON/OFF
 *
 * @param handle	LC7582 driver handle
 * @return			CS1 ON/OFF flag
 */
bool LC7582_GetDat1Fin( LC7582_HANDLE *handle)
{
	bool ret;

	__disable_irq();
	ret = handle->DATA1_FIN;
	__enable_irq();

	return ret;
}

/**
 * @brief get serial0 packet counter
 *
 * @param handle	LC7582 driver handle
 * @return			packet counter
 */
uint32_t LC7582_GetPacket0Cnt( LC7582_HANDLE *handle)
{
	uint32_t ret;

	__disable_irq();
	ret = handle->PACKET0_CNT;
	__enable_irq();

	return ret;
}

/**
 * @brief get serial1 packet counter
 *
 * @param handle	LC7582 driver handle
 * @return			packet counter
 */
uint32_t LC7582_GetPacket1Cnt( LC7582_HANDLE *handle)
{
	uint32_t ret;

	__disable_irq();
	ret = handle->PACKET1_CNT;
	__enable_irq();

	return ret;
}

/**
 * @brief get serial0 received data
 *
 * @param handle	LC7582 driver handle
 * @param data		serial0 received data
 */
void LC7582_GetDat0( LC7582_HANDLE *handle, uint8_t *data)
{
	__disable_irq();
	memcpy( data, handle->SERIAL_DATA0, SERIAL_DATA_SIZE * sizeof(uint8_t));
	memset( handle->SERIAL_DATA0, 0, SERIAL_DATA_SIZE);
	handle->DATA0_FIN = false;
	__enable_irq();
}

/**
 * @brief get serial1 received data
 *
 * @param handle	LC7582 driver handle
 * @param data		serial1 received data
 */
void LC7582_GetDat1( LC7582_HANDLE *handle, uint8_t *data)
{
	__disable_irq();
	memcpy( data, handle->SERIAL_DATA1, SERIAL_DATA_SIZE * sizeof(uint8_t));
	memset( handle->SERIAL_DATA1, 0, SERIAL_DATA_SIZE);
	handle->DATA1_FIN = false;
	__enable_irq();
}

/**
 * @brief LC7582 IO interrupt
 *
 * @param handle	LC7582 driver handle
 * @param GPIO_Pin	interrupted pin
 */
void LC7582_EXTI_Callback( LC7582_HANDLE *handle, uint16_t GPIO_Pin)
{
	if( GPIO_Pin == CS0_Pin){
		if( HAL_GPIO_ReadPin( handle->PINS.CS0.PORT, handle->PINS.CS0.PIN) == GPIO_PIN_SET){
			handle->STATE = LC7582_READ0;
			handle->BIT_INDEX0 = 0;
			handle->PACKET1_CNT = 0;
			handle->PACKET0_CNT++;
		}else{
			handle->STATE = LC7582_IDLE;
			handle->DATA0_FIN = true;
		}
	}else if( GPIO_Pin == CS1_Pin){
		if( HAL_GPIO_ReadPin( handle->PINS.CS1.PORT, handle->PINS.CS1.PIN) == GPIO_PIN_SET){
			handle->STATE = LC7582_READ1;
			handle->BIT_INDEX1 = 0;
			handle->PACKET0_CNT = 0;
			handle->PACKET1_CNT++;
		}else{
			handle->STATE = LC7582_IDLE;
			handle->DATA1_FIN = true;
		}
	}else if( GPIO_Pin == SCK_Pin){
		if( handle->STATE == LC7582_READ0){
			int byte_index = handle->BIT_INDEX0 / 8;
			int bit_index  = 7 - handle->BIT_INDEX0 % 8;
			int data       = ( HAL_GPIO_ReadPin( handle->PINS.DAT.PORT, handle->PINS.DAT.PIN) == GPIO_PIN_SET)? 1: 0;
			handle->SERIAL_DATA0[byte_index] |= data << bit_index;
			handle->BIT_INDEX0++;
		}else if( handle->STATE == LC7582_READ1){
			int byte_index = handle->BIT_INDEX1 / 8;
			int bit_index  = 7 - handle->BIT_INDEX1 % 8;
			int data       = ( HAL_GPIO_ReadPin( handle->PINS.DAT.PORT, handle->PINS.DAT.PIN) == GPIO_PIN_SET)? 1: 0;
			handle->SERIAL_DATA1[byte_index] |= data << bit_index;
			handle->BIT_INDEX1++;
		}else{
			// do nothing
		}
	}
}
