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

static void update_data_ic1( DISP_DATA_HANDLE *handle, uint8_t *src);
static void update_data_ic2( DISP_DATA_HANDLE *handle, uint8_t *src);

/**
 * @fn DISP_DATA_HANDLE DISP_DATA_Init*(LC7582_DRV_HANDLE*)
 * @brief Initialize Display data
 *
 * @pre 				initialize spi_handle
 * @post
 * @param handle		LC7582 handle
 * @return				Display data handle
 */
DISP_DATA_HANDLE *DISP_DATA_Init( LC7582_HANDLE *handle)
{
	DISP_DATA_HANDLE *ret = malloc( sizeof(DISP_DATA_HANDLE));
	if( ret == NULL) return ret;

	ret->LC7582_HANDLE = handle;

	return ret;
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
	handle->UPDATED = false;
}

/**
 * @fn void DIPS_DATA_Update(DISP_DATA_HANDLE*)
 * @brief Display data update
 *
 * @param handle	Display data handle
 */
void DISP_DATA_Update( DISP_DATA_HANDLE *handle)
{
	uint8_t data[SERIAL_DATA_SIZE];

	if( LC7582_GetDat0Fin( handle->LC7582_HANDLE)){
		LC7582_GetDat0( handle->LC7582_HANDLE, data);
		update_data_ic1( handle, data);
	}else if( LC7582_GetDat1Fin( handle->LC7582_HANDLE)){
		LC7582_GetDat1( handle->LC7582_HANDLE, data);
		update_data_ic2( handle, data);
	}else{
		// do nothing
	}
}

static uint8_t HOGE00[7];
static uint8_t HOGE01[7];
static uint8_t HOGE10[7];
static uint8_t HOGE11[7];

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
	uint32_t cnt;

	cnt = LC7582_GetPacket0Cnt( handle->LC7582_HANDLE);

	if( cnt == 1){
		memcpy( HOGE00, src, 7);

		handle->COMP_DATA.TONE_MODE    = ( src[2] & 0x80)? true: false;
		handle->COMP_DATA.FM_MODE      = ( src[3] & 0x80)? true: false;
		handle->COMP_DATA.MAIN_COMMA   = ( src[4] & 0x80)? true: false;
		handle->COMP_DATA.TS_MODE      = ( src[5] & 0x80)? true: false;

		handle->COMP_DATA.MAIN_FREQ[0] = src[2] & 0x7f;
		handle->COMP_DATA.MAIN_FREQ[1] = src[3] & 0x7f;
		handle->COMP_DATA.MAIN_FREQ[2] = src[4] & 0x7f;
		handle->COMP_DATA.MAIN_FREQ[3] = src[5] & 0x7f;
	}else if( cnt == 2){
		memcpy( HOGE01, src, 7);

		handle->COMP_DATA.AM_MODE      = ( src[0] & 0x80)? true: false;
		handle->COMP_DATA.MAIN_DOT     = ( src[1] & 0x80)? true: false;
		handle->COMP_DATA.NARROW_MODE  = ( src[2] & 0x80)? true: false;
		handle->COMP_DATA.CW_MODE      = ( src[3] & 0x80)? true: false;
		handle->COMP_DATA.USB_MODE     = ( src[3] & 0x40)? true: false;
		handle->COMP_DATA.LSB_MODE     = ( src[3] & 0x10)? true: false;
		handle->COMP_DATA.THRU_MODE    = ( src[3] & 0x08)? true: false;
		handle->COMP_DATA.EXT_MODE     = ( src[3] & 0x04)? true: false;
		handle->COMP_DATA.LOCK_MODE    = ( src[3] & 0x02)? true: false;
		handle->COMP_DATA.TUNE_MODE    = ( src[3] & 0x01)? true: false;

		handle->COMP_DATA.MAIN_FREQ[4] = src[0] & 0x7f;
		handle->COMP_DATA.MAIN_FREQ[5] = src[1] & 0x7f;
		handle->COMP_DATA.MAIN_FREQ[6] = src[2] & 0x7f;

		handle->UPDATED = true;
	}else{
		// do nothing
	}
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
	uint32_t cnt = LC7582_GetPacket1Cnt( handle->LC7582_HANDLE);

	if( cnt == 1){
		memcpy( HOGE10, src, 7);

		handle->COMP_DATA.CH_MODE     = ( src[0] & 0x80)? true: false;
		handle->COMP_DATA.SELECT_MODE = ( src[1] & 0x80)? true: false;
		handle->COMP_DATA.BLANK_MODE  = ( src[2] & 0x80)? true: false;
		handle->COMP_DATA.MEMO_MODE   = ( src[3] & 0x80)? true: false;
		handle->COMP_DATA.SUB_COMMA   = ( src[4] & 0x80)? true: false;
		handle->COMP_DATA.SPLIT_MODE  = ( src[5] & 0x80)? true: false;

		handle->COMP_DATA.MEMO_CH[0]  = src[0] & 0x7f;
		handle->COMP_DATA.MEMO_CH[1]  = src[1] & 0x7f;
		handle->COMP_DATA.SUB_FREQ[0] = src[2] & 0x7f;
		handle->COMP_DATA.SUB_FREQ[1] = src[3] & 0x7f;
		handle->COMP_DATA.SUB_FREQ[2] = src[4] & 0x7f;
		handle->COMP_DATA.SUB_FREQ[3] = src[5] & 0x7f;
	}else if( cnt == 2){
		memcpy( HOGE11, src, 7);

		handle->COMP_DATA.D_TX_MODE   = ( src[0] & 0x80)? true: false;
		handle->COMP_DATA.SUB_DOT     = ( src[1] & 0x80)? true: false;
		handle->COMP_DATA.RIT_MODE    = ( src[2] & 0x80)? true: false;
		handle->COMP_DATA.FT_MODE     = ( src[3] & 0x80)? true: false;
		handle->COMP_DATA.VFOB_MODE   = ( src[3] & 0x40)? true: false;
		handle->COMP_DATA.XFC_MODE    = ( src[3] & 0x20)? true: false;
		handle->COMP_DATA.VFOA_MODE   = ( src[3] & 0x10)? true: false;

		handle->COMP_DATA.SUB_FREQ[4] = src[0] & 0x7f;
		handle->COMP_DATA.SUB_FREQ[5] = src[1] & 0x7f;
		handle->COMP_DATA.SUB_FREQ[6] = src[2] & 0x7f;

		handle->UPDATED = true;
	}else{
		// do nothing
	}
}
