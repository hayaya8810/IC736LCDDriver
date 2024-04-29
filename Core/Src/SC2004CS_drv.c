/*
 * SC2004CS_drv.c
 *
 *  Created on: Oct 19, 2023
 *      Author: hayan
 */

#include <stdlib.h>
#include "SC2004CS_drv.h"

/**
 * @def RS_EN_DELAY
 * @brief RS -> EN delay : 140[ns]
 *
 */
#if defined( DEBUG)
#define RS_EN_DELAY		5
#else
#define RS_EN_DELAY		5
#endif

/**
 * @def DT_HOLD_WAIT
 * @brief data hold wait : 450[ns]
 *
 */
#if defined( DEBUG)
#define DT_HOLD_WAIT	20
#else
#define DT_HOLD_WAIT	20
#endif

/**
 * @def NEXT_SEQ_WAIT
 * @brief next sequence start wait
 *
 */
#if defined( DEBUG)
#define NEXT_SEQ_WAIT	10
#else
#define NEXT_SEQ_WAIT	10
#endif

/**
 * @def DELAY_1530
 * @brief 1530[us] delay
 *
 */
#if defined( DEBUG)
#define DELAY_1530		21700
#else
#define DELAY_1530		21700
#endif

/**
 * @def DELAY_37
 * @brief 37[us] delay
 *
 */
#if defined( DEBUG)
#define DELAY_37		600
#else
#define DELAY_37		600
#endif

/**
 * @def DELAY
 * @brief delay loop
 *
 */
#define DELAY( a) \
	do{ \
		for( volatile int32_t i = 0; i < a; i++); \
	} while( 0);

/**
 * @brief column address / ROWs
 */
static uint8_t ROW[4] =
{
		0x00,
		0x40,
		0x14,
		0x54
};

static void initialze( SC2004CS_HANDLE *handle);
static void write( SC2004CS_HANDLE *handle, uint8_t data, bool rs);
static void read( SC2004CS_HANDLE *handle, uint8_t *data, bool rs);

/**
 * @brief SC2004CS initialize
 *
 * @param io			SC2004CS IO
 * @return				SC2004CS driver handle
 */
SC2004CS_HANDLE *SC2004CS_Init( SC2004CS_IO io)
{
	SC2004CS_HANDLE *ret = malloc( sizeof(SC2004CS_HANDLE));

	if( ret == NULL) return ret;

	ret->PINS = io;

	initialze( ret);

	return ret;
}

/**
 * @brief view clear
 *
 * @param handle	SC2004CS driver handle
 */
void SC2004CS_Clear( SC2004CS_HANDLE *handle)
{
	write( handle, 0x01, false);
	DELAY( DELAY_1530);
}

/**
 * @brief set cursor to home
 *
 * @param handle	SC2004CS driver handle
 */
void SC2004CS_CursorHome( SC2004CS_HANDLE *handle)
{
	write( handle, 0x02, false);
	DELAY( DELAY_1530);
}

/**
 * @brief set entry mode
 *
 * @param handle	SC2004CS driver handle
 * @param flg		entry mode flag
 */
void SC2004CS_SetEntryMode( SC2004CS_HANDLE *handle, SC2004CS_ENTRY_MODE flg)
{
	uint8_t data;

	data = ( flg & 0x03) | 0x04;
	write( handle, data, false);
	DELAY( DELAY_37);
}

/**
 * @brief set view ON/OFF
 *
 * @param handle	SC2004CS driver handle
 * @param flg		view ON/OFF flag
 */
void SC2004CS_SetViewOnOff( SC2004CS_HANDLE *handle, SC2004CS_VIEW_ON_OFF flg)
{
	uint8_t data;

	data = ( flg & 0x07) | 0x08;
	write( handle, data, false);
	DELAY( DELAY_37);
}

/**
 * @brief set shift cursor / view
 *
 * @param handle	SC2004CS driver handle
 * @param flg		shift cursor / view flag
 */
void SC2004CS_ShiftCurView( SC2004CS_HANDLE *handle, SC2004CS_SHIFT_CUR_VIEW flg)
{
	uint8_t data;

	data = ( flg & 0x0c) | 0x10;
	write( handle, data, false);
	DELAY( DELAY_37);
}

/**
 * @brief set function set
 *
 * @param handle	SC2004CS driver handle
 * @param flg		function set flag
 */
void SC2004CS_SetFunction( SC2004CS_HANDLE *handle, SC2004CS_FUNCTION flg)
{
	uint8_t data;

	data = ( flg & 0x1c) | 0x20;
	write( handle, data, false);
	DELAY( DELAY_37);
}

/**
 * @brief set CG-RAM address
 *
 * @param handle	SC2004CS driver handle
 * @param addr		CG-RAM address
 */
void SC2004CS_SetCgAddr( SC2004CS_HANDLE *handle, uint8_t addr)
{
	uint8_t data;

	data = ( addr & 0x3f) | 0x40;
	write( handle, data, false);
	DELAY( DELAY_37);
}

/**
 * @brief set DD-RAM address
 *
 * @param handle	SC2004CS driver handle
 * @param addr		DD-RAM address
 */
void SC2004CS_SetDdAddr( SC2004CS_HANDLE *handle, uint8_t addr)
{
	uint8_t data;

	data = ( addr & 0xff) | 0x80;
	write( handle, data, false);
	DELAY( DELAY_37);
}

/**
 * @brief get SC2004CS status
 *
 * @param handle	SC2004CS driver handle
 * @param busy		SC2004CS busy flag
 * @param addr		SC2004CS current address
 */
void SC2004CS_GetBusy( SC2004CS_HANDLE *handle, bool *busy, uint8_t *addr)
{
	uint8_t data;

	read( handle, &data, false);

	*busy = ( data & 0x80)? true: false;
	*addr = data & 0x7f;
}

/**
 * @brief set SC2004CS data
 *
 * @param handle	SC2004CS driver handle
 * @param data		data
 */
void SC2004CS_SetData( SC2004CS_HANDLE *handle, uint8_t data)
{
	write( handle, data, true);
	DELAY( DELAY_37);
}

/**
 * @brief get SC2004CS data
 *
 * @param handle	SC2004CS driver handle
 * @param data		data
 */
void SC2004CS_GetData( SC2004CS_HANDLE *handle, uint8_t *data)
{
	read( handle, data, true);
	DELAY( DELAY_37);
}

/**
 * @brief SC2004CS set char
 *
 * @param handle	SC2004CS driver handle
 * @param row		char column
 * @param col		char row
 * @param data		char data
 * @return			ttrue : set / false : cannot set
 */
bool SC2004CS_SetChar( SC2004CS_HANDLE *handle, int32_t row, int32_t col, char data)
{
	if( ( row < 0) || ( row >= SC2004CS_COLS) || ( col < 0) || ( col >= SC2004CS_ROWS)) return false;

	SC2004CS_SetDdAddr( handle, ( ROW[row] + col));
	SC2004CS_SetData( handle, data);
	return true;
}

/**
 * @brief SC2004CS set text
 *
 * @param handle	SC2004CS driver handle
 * @param col		text column
 * @param row		1st char row
 * @param len		text length
 * @param data		text data
 * @return			true : set / false : cannot set
 */
bool SC2004CS_SetText( SC2004CS_HANDLE *handle, int32_t row, int32_t col, char *data, int32_t len)
{

	if( ( row < 0) || ( row >= SC2004CS_COLS) || ( col < 0) || ( ( col + len) >= SC2004CS_ROWS)) return false;

	SC2004CS_SetDdAddr( handle, ( ROW[row] + col));
	for( int32_t i = 0; i < len; i++){
		SC2004CS_SetData( handle, data[i]);
	}
	return true;
}

/**
 * @brief SC2004CS initialize sequence
 *
 * @param handle	SC2004CS driver handle
 */
static void initialze( SC2004CS_HANDLE *handle)
{
	HAL_Delay( 15);
	SC2004CS_SetFunction( handle, SC2004CS_FUNCTION_8BIT);
	HAL_Delay( 5);
	SC2004CS_SetFunction( handle, SC2004CS_FUNCTION_8BIT);
	HAL_Delay( 5);
	SC2004CS_SetFunction( handle, SC2004CS_FUNCTION_8BIT);
	HAL_Delay( 5);
	SC2004CS_SetFunction( handle, SC2004CS_FUNCTION_8BIT | SC2004CS_FUNCTION_2LINES | SC2004CS_FUNCTION_7DOT);
	HAL_Delay( 5);
	SC2004CS_SetViewOnOff( handle, SC2004CS_VIEW_ON_OFF_ALL_ON | SC2004CS_VIEW_ON_OFF_CUR_OFF | SC2004CS_VIEW_ON_OFF_BLK_OFF);
	HAL_Delay( 5);
	SC2004CS_Clear( handle);
	HAL_Delay( 5);
	SC2004CS_SetEntryMode( handle, SC2004CS_ENTRY_MODE_INC | SC2004CS_ENTRY_MODE_FIX);
	HAL_Delay( 5);
}

/**
 * @brief SC2004CS write sequence
 *
 * @param handle	SC2004CS driver handle
 * @param data		write data
 * @param rs		RS flag
 */
static void write( SC2004CS_HANDLE *handle, uint8_t data, bool rs)
{
	HAL_GPIO_WritePin( handle->PINS.RS.PORT, handle->PINS.RS.PIN, rs? GPIO_PIN_SET: GPIO_PIN_RESET);
	HAL_GPIO_WritePin( handle->PINS.RW.PORT, handle->PINS.RW.PIN, GPIO_PIN_RESET);
	DELAY( RS_EN_DELAY);
	HAL_GPIO_WritePin( handle->PINS.EN.PORT, handle->PINS.EN.PIN, GPIO_PIN_SET);

	for( int32_t i = 0; i < 8; i++){
		HAL_GPIO_WritePin( handle->PINS.DB[i].PORT, handle->PINS.DB[i].PIN, ( ( data >> i) & 0x01)? GPIO_PIN_SET: GPIO_PIN_RESET);
	}
	DELAY( DT_HOLD_WAIT);
	HAL_GPIO_WritePin( handle->PINS.EN.PORT, handle->PINS.EN.PIN, GPIO_PIN_RESET);
	DELAY( NEXT_SEQ_WAIT);
}

/**
 * @brief SC2004CS read sequence
 *
 * @param handle	SC2004CS driver handle
 * @param data		read data
 * @param rs		RS flag
 */
static void read( SC2004CS_HANDLE *handle, uint8_t *data, bool rs)
{
	*data = 0x00;

	HAL_GPIO_WritePin( handle->PINS.RS.PORT, handle->PINS.RS.PIN, rs? GPIO_PIN_SET: GPIO_PIN_RESET);
	HAL_GPIO_WritePin( handle->PINS.RW.PORT, handle->PINS.RW.PIN, GPIO_PIN_SET);
	DELAY( RS_EN_DELAY);
	HAL_GPIO_WritePin( handle->PINS.EN.PORT, handle->PINS.EN.PIN, GPIO_PIN_SET);

	for( int32_t i = 0; i < 8; i++){
		*data |= ( HAL_GPIO_ReadPin( handle->PINS.DB[i].PORT, handle->PINS.DB[i].PIN) == GPIO_PIN_SET)? ( 0x01 >> i): 0x00;
	}
	DELAY( DT_HOLD_WAIT);
	HAL_GPIO_WritePin( handle->PINS.EN.PORT, handle->PINS.EN.PIN, GPIO_PIN_RESET);
	DELAY( NEXT_SEQ_WAIT);
}
