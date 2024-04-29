/*
 * DispData.c
 *
 *  Created on: Oct 17, 2023
 *      Author: hayaya
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "DispData.h"

/**
 * @def DATA_CTRL_POS
 * @brief data control bits position
 *
 */
#define DATA_CTRL_POS			14

/**
 * @def DATA_DP_BIT_POS
 * @brief drive mode select bit position
 *
 */
#define DATA_DP_BIT_POS			0x04

/**
 * @def DATA_DQ_BIT_POS
 * @brief AD, DSP function select bit position
 *
 */
#define DATA_DQ_BIT_POS			0x02

/**
 * @def DATA_IDX_BIT_POS
 * @brief data index bit position
 *
 */
#define DATA_IDX_BIT_POS		0x01

static void update_data( DISP_DATA_HANDLE *handle);
static void update_data_ic1( DISP_DATA_HANDLE *handle, uint8_t *src);
static void update_data_ic2( DISP_DATA_HANDLE *handle, uint8_t *src);

/**
 * @fn DISP_DATA_HANDLE DISP_DATA_Init*(SPI_HandleTypeDef*, DISP_DATA_IO)
 * @brief Initialize Display data
 *
 * @pre 				initialize spi_handle, io
 * @post
 * @param spi_handle	SPI handle
 * @param io			LC7582 CS IO
 * @return				Display data handle
 */
DISP_DATA_HANDLE *DISP_DATA_Init( SPI_HandleTypeDef *spi_handle, DISP_DATA_IO io)
{
	DISP_DATA_HANDLE *ret = malloc( sizeof(DISP_DATA_HANDLE));
	if( ret == NULL) return ret;

	ret->SPI_HANDLE = spi_handle;
	ret->IO = io;

	return ret;
}

/**
 * @fn bool DISP_DATA_Start(DISP_DATA_HANDLE*)
 * @brief Display data update start
 *
 * @pre 			initialize Display data / Stop Display data
 * @post
 * @param handle	Display data handle
 * @return			true : start / false : cannot start
 */
bool DISP_DATA_Start( DISP_DATA_HANDLE *handle)
{
	HAL_StatusTypeDef ret;

	ret = HAL_SPI_Receive_IT( handle->SPI_HANDLE, handle->SPI_DATA, DISP_SPI_DATA_SIZE);
	return ( ret == HAL_OK)? true: false;
}

/**
 * @fn bool DISP_DATA_Stop(DISP_DATA_HANDLE*)
 * @brief Display data update stop
 *
 * @pre 			Start Display data
 * @post
 * @param handle	Display data handle
 * @return			true : stop / false : cannot stop
 */
bool DISP_DATA_Stop( DISP_DATA_HANDLE *handle)
{
	HAL_StatusTypeDef ret;

	ret = HAL_SPI_Abort_IT( handle->SPI_HANDLE);
	return ( ret == HAL_OK)? true: false;
}

/**
 * @fn bool DISP_DATA_Updated(DISP_DATA_HANDLE*)
 * @brief get Display data updated flag
 *
 * @pre
 * @post
 * @param handle	Display data handle
 * @return			true : updated / false : not updated
 */
bool DISP_DATA_Updated( DISP_DATA_HANDLE *handle)
{
	return handle->UPDATED;
}

/**
 * @fn void DIPS_DATA_UpdateClear(DISP_DATA_HANDLE*)
 * @brief Display data updated flag clear
 *
 * @pre
 * @post
 * @param handle	Display data handle
 */
void DIPS_DATA_UpdateClear( DISP_DATA_HANDLE *handle)
{
	__disable_irq();
	handle->UPDATED = false;
	__enable_irq();
}


/**
 * @fn void DISP_DATA_RxCpltCallback(DISP_DATA_HANDLE*, SPI_HandleTypeDef*)
 * @brief update display data
 *
 * @pre
 * @post
 * @param handle		Display data handle
 */
void DISP_DATA_RxCpltCallback( DISP_DATA_HANDLE *handle)
{
	update_data( handle);
	HAL_SPI_Receive_IT( handle->SPI_HANDLE, handle->SPI_DATA, DISP_SPI_DATA_SIZE);
}

static uint8_t HOGE0[14];
static uint8_t HOGE1[14];

/**
 * @fn void update_data(DISP_DATA_HANDLE*)
 * @brief update data
 *
 * @pre
 * @post
 * @param handle	Display data handle
 */
static void update_data( DISP_DATA_HANDLE *handle)
{
	bool update_flg = true;
	GPIO_PinState cs0;
	GPIO_PinState cs1;

	cs0 = HAL_GPIO_ReadPin( handle->IO.CS0.PORT, handle->IO.CS0.PIN);
	cs1 = HAL_GPIO_ReadPin( handle->IO.CS1.PORT, handle->IO.CS1.PIN);

	if( ( cs0 == GPIO_PIN_SET) && ( cs1 == GPIO_PIN_RESET)){
		memcpy( HOGE0, handle->SPI_DATA, 14);
/*		printf( "cs0 %02x %02x %02x %02x %02x %02x %02x %02x %02x %02x %02x %02x %02x %02x\n",
				HOGE[0], HOGE[1], HOGE[2], HOGE[3], HOGE[4], HOGE[5], HOGE[6], HOGE[7], HOGE[8], HOGE[9], HOGE[10], HOGE[11], HOGE[12], HOGE[13]);
*/		update_data_ic1( handle, handle->SPI_DATA);
	}else if( ( cs0 == GPIO_PIN_RESET) && ( cs1 == GPIO_PIN_SET)){
		memcpy( HOGE1, handle->SPI_DATA, 14);
/*		printf( "cs1 %02x %02x %02x %02x %02x %02x %02x %02x %02x %02x %02x %02x %02x %02x\n",
				HOGE[0], HOGE[1], HOGE[2], HOGE[3], HOGE[4], HOGE[5], HOGE[6], HOGE[7], HOGE[8], HOGE[9], HOGE[10], HOGE[11], HOGE[12], HOGE[13]);
*/		update_data_ic2( handle, handle->SPI_DATA);
	}else{
		update_flg = false;
	}
	if( update_flg){
		handle->UPDATED = true;
	}
}

/**
 * @fn bool update_data_ic1(DISP_DATA_HANDLE*, uint8_t*)
 * @brief update data to IC1
 *
 * @pre
 * @post
 * @param handle	Display data handle
 * @param src		data source
 */
static void update_data_ic1( DISP_DATA_HANDLE *handle, uint8_t *src)
{
	handle->COMP_DATA.TONE_MODE    = ( src[1]  & 0x80)? true: false;
	handle->COMP_DATA.FM_MODE      = ( src[1]  & 0x08)? true: false;
	handle->COMP_DATA.MAIN_COMMA   = ( src[2]  & 0x80)? true: false;
	handle->COMP_DATA.TS_MODE      = ( src[2]  & 0x08)? true: false;
	handle->COMP_DATA.AM_MODE      = ( src[3]  & 0x80)? true: false;
	handle->COMP_DATA.MAIN_DOT     = ( src[3]  & 0x08)? true: false;
	handle->COMP_DATA.NARROW_MODE  = ( src[4]  & 0x80)? true: false;
	handle->COMP_DATA.CW_MODE      = ( src[4]  & 0x08)? true: false;
	handle->COMP_DATA.THRU_MODE    = ( src[4]  & 0x02)? true: false;
	handle->COMP_DATA.LOCK_MODE    = ( src[4]  & 0x01)? true: false;
	handle->COMP_DATA.USB_MODE     = ( src[11] & 0x08)? true: false;
	handle->COMP_DATA.LSB_MODE     = ( src[11] & 0x04)? true: false;
	handle->COMP_DATA.EXT_MODE     = ( src[11] & 0x02)? true: false;
	handle->COMP_DATA.TUNE_MODE    = ( src[11] & 0x01)? true: false;

	handle->COMP_DATA.MAIN_FREQ[0] = ( ( src[1] & 0x30) >> 4) | ( ( src[8]  & 0xf0) << 0);
	handle->COMP_DATA.MAIN_FREQ[1] = ( ( src[1] & 0x03) >> 0) | ( ( src[8]  & 0x0f) << 4);
	handle->COMP_DATA.MAIN_FREQ[2] = ( ( src[2] & 0x30) >> 4) | ( ( src[9]  & 0xf0) << 0);
	handle->COMP_DATA.MAIN_FREQ[3] = ( ( src[2] & 0x03) >> 0) | ( ( src[9]  & 0x0f) << 4);
	handle->COMP_DATA.MAIN_FREQ[4] = ( ( src[3] & 0x30) >> 4) | ( ( src[10] & 0xf0) << 0);
	handle->COMP_DATA.MAIN_FREQ[5] = ( ( src[3] & 0x03) >> 0) | ( ( src[10] & 0x0f) << 4);
	handle->COMP_DATA.MAIN_FREQ[6] = ( ( src[4] & 0x30) >> 4) | ( ( src[11] & 0xf0) << 0);
}

/**
 * @fn bool update_data_ic2(DISP_DATA_HANDLE*, uint8_t*)
 * @brief update data to IC2
 *
 * @pre
 * @post
 * @param handle	Display data handle
 * @param src		data source
 */
static void update_data_ic2( DISP_DATA_HANDLE *handle, uint8_t *src)
{
	handle->COMP_DATA.CH_MODE     = ( src[0]  & 0x80)? true: false;
	handle->COMP_DATA.SELECT_MODE = ( src[0]  & 0x08)? true: false;
	handle->COMP_DATA.BLANK_MODE  = ( src[1]  & 0x80)? true: false;
	handle->COMP_DATA.MEMO_MODE   = ( src[1]  & 0x08)? true: false;
	handle->COMP_DATA.SUB_COMMA   = ( src[2]  & 0x80)? true: false;
	handle->COMP_DATA.SPLIT_MODE  = ( src[2]  & 0x08)? true: false;
	handle->COMP_DATA.D_TX_MODE   = ( src[3]  & 0x80)? true: false;
	handle->COMP_DATA.SUB_DOT     = ( src[3]  & 0x08)? true: false;
	handle->COMP_DATA.RIT_MODE    = ( src[4]  & 0x80)? true: false;
	handle->COMP_DATA.FT_MODE     = ( src[4]  & 0x08)? true: false;
	handle->COMP_DATA.XFC_MODE    = ( src[4]  & 0x04)? true: false;
	handle->COMP_DATA.VFOB_MODE   = ( src[11] & 0x80)? true: false;
	handle->COMP_DATA.VFOA_MODE   = ( src[11] & 0x40)? true: false;

	handle->COMP_DATA.MEMO_CH[0]  = ( ( src[0] & 0x30) >> 4) | ( ( src[7]  & 0xf0) << 0);
	handle->COMP_DATA.MEMO_CH[1]  = ( ( src[0] & 0x03) >> 0) | ( ( src[7]  & 0x0f) << 4);
	handle->COMP_DATA.SUB_FREQ[0] = ( ( src[1] & 0x30) >> 4) | ( ( src[8]  & 0xf0) << 0);
	handle->COMP_DATA.SUB_FREQ[1] = ( ( src[1] & 0x03) >> 0) | ( ( src[8]  & 0x0f) << 4);
	handle->COMP_DATA.SUB_FREQ[2] = ( ( src[2] & 0x30) >> 4) | ( ( src[9]  & 0xf0) << 0);
	handle->COMP_DATA.SUB_FREQ[3] = ( ( src[2] & 0x03) >> 0) | ( ( src[9]  & 0x0f) << 4);
	handle->COMP_DATA.SUB_FREQ[4] = ( ( src[3] & 0x30) >> 4) | ( ( src[10] & 0xf0) << 0);
	handle->COMP_DATA.SUB_FREQ[5] = ( ( src[3] & 0x03) >> 0) | ( ( src[10] & 0x0f) << 4);
	handle->COMP_DATA.SUB_FREQ[6] = ( ( src[4] & 0x30) >> 4) | ( ( src[11] & 0xf0) << 0);
}
