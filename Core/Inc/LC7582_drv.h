/*
 * LC7582_drv.h
 *
 *  Created on: Apr 30, 2024
 *      Author: hayan
 */

#ifndef INC_LC7582_DRV_H_
#define INC_LC7582_DRV_H_

#include <stdbool.h>
#include "main.h"
#include "Tools.h"

/**
 * @def SERIAL_DATA_SIZE
 * @brief LC7582 receive data size
 *
 */
#define SERIAL_DATA_SIZE		7

/**
 * @enum _LC7582_STATE
 * @brief LC7582 receive state
 *
 */
typedef enum _LC7582_STATE{
	LC7582_IDLE,	/**< LC7582_IDLE */
	LC7582_READ0,	/**< LC7582_READ0 */
	LC7582_READ1,	/**< LC7582_READ1 */
} LC7582_STATE;

/**
 * @struct _IO_PORT_HANDLE
 * @brief IO Port handle
 *
 */
typedef struct _LC7582_IO{
	IO_PIN CS0;
	IO_PIN CS1;
	IO_PIN SCK;
	IO_PIN DAT;
} LC7582_IO;

/**
 * @struct _LC7582_DRV_HANDLE
 * @brief LC7582 receive driver handle
 *
 */
typedef struct _LC7582_HANDLE{
	LC7582_IO PINS;
	LC7582_STATE STATE;						// receive state
	bool DATA0_FIN;							// serial0 receive data finish flag
	bool DATA1_FIN;							// serial1 receive data finish flag
	uint32_t PACKET0_CNT;					// serial0 receive packet counter
	uint32_t PACKET1_CNT;					// serial1 receive packet counter
	uint32_t BIT_INDEX0;					// serial0 receive bit index
	uint32_t BIT_INDEX1;					// serial1 receive bit index
	uint8_t SERIAL_DATA0[SERIAL_DATA_SIZE];	// serial0 receive data
	uint8_t SERIAL_DATA1[SERIAL_DATA_SIZE];	// serial1 receive data
} LC7582_HANDLE;

LC7582_HANDLE *LC7582_Init( LC7582_IO io);
bool LC7582_GetDat0Fin( LC7582_HANDLE *handle);
bool LC7582_GetDat1Fin( LC7582_HANDLE *handle);
uint32_t LC7582_GetPacket0Cnt( LC7582_HANDLE *handle);
uint32_t LC7582_GetPacket1Cnt( LC7582_HANDLE *handle);
void LC7582_GetDat0( LC7582_HANDLE *handle, uint8_t *data);
void LC7582_GetDat1( LC7582_HANDLE *handle, uint8_t *data);
void LC7582_EXTI_Callback( LC7582_HANDLE *handle, uint16_t GPIO_Pin);

#endif /* INC_LC7582_DRV_H_ */
