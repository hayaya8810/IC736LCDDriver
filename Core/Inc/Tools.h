/*
 * Tools.h
 *
 *  Created on: Oct 16, 2023
 *      Author: hayaya
 */

#ifndef TOOLS_H_
#define TOOLS_H_

#include <stdbool.h>
#include "stm32g4xx_hal.h"

/**
 * @def MIN
 * @brief minimum number of both i and j
 *
 */
#define MIN( i, j) (((i) < (j) ? (i) : (j)))

/**
 * @def MAX
 * @brief maximum number of both i and j
 *
 */
#define MAX( i, j) (((i) > (j) ? (i) : (j)))

/**
 * @struct _IO_PIN
 * @brief IO port / pin structure
 *
 */
typedef struct _IO_PIN{
	GPIO_TypeDef *PORT;
	uint16_t PIN;
} IO_PIN;

bool Seg2Digit( uint8_t code, int8_t *digit);

#endif /* TOOLS_H_ */
