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
 * @fn DISP_DATA_HANDLE DISP_DATA_Init*(SPI_HandleTypeDef*, DISP_DATA_IO)
 * @brief Initialize Display data
 *
 * @pre 				initialize spi_handle
 * @post
 * @param spi_handle	SPI handle
 * @return				Display data handle
 */
DISP_DATA_HANDLE *DISP_DATA_Init( SPI_HandleTypeDef *spi_handle)
{
	DISP_DATA_HANDLE *ret = malloc( sizeof(DISP_DATA_HANDLE));
	if( ret == NULL) return ret;

	ret->SPI_HANDLE = spi_handle;

	return ret;
}

/**
 * @fn DISP_DATA_IntCs0(DISP_DATA_HANDLE*)
 * @brief get CS0 interrupt
 *
 * @param handle	Display data handle
 * @return			true : detect CS0 interrupt / false : not detect
 */
bool DISP_DATA_IntCs0( DISP_DATA_HANDLE *handle)
{
	return handle->INT_CS0;
}

/**
 * @fn bool DISP_DATA_IntCs1(DISP_DATA_HANDLE*)
 * @brief get CS1 interrupt
 *
 * @param handle	Display data handle
 * @return			true : detect CS1 interrupt / false : not detect
 */
bool DISP_DATA_IntCs1( DISP_DATA_HANDLE *handle)
{
	return handle->INT_CS1;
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
 * @fn void DISP_DATA_IntCs0Clear(DISP_DATA_HASNDLE*)
 * @brief CS0 interrupt flag clear
 *
 * @param handle	Display data handle
 * @return
 */
void DISP_DATA_IntCs0Clear( DISP_DATA_HANDLE *handle)
{
	__disable_irq();
	handle->INT_CS0 = false;
	__enable_irq();
}

/**
 * @fn void DISP_DATA_IntCs1Clear(DISP_DATA_HASNDLE*)
 * @brief CS1 interrupt flag clear
 *
 * @param handle	Display data handle
 * @return
 */
void DISP_DATA_IntCs1Clear( DISP_DATA_HANDLE *handle)
{
	__disable_irq();
	handle->INT_CS1 = false;
	__enable_irq();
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
	HAL_StatusTypeDef ret = HAL_OK;
	bool cs0;
	bool cs1;

	cs0 = DISP_DATA_IntCs0( handle);
	cs1 = DISP_DATA_IntCs1( handle);

	if( cs0 || cs1){
		if( ret == HAL_OK) ret = HAL_SPI_Receive( handle->SPI_HANDLE, handle->SPI_DATA, DISP_SPI_DATA_SIZE, 2);
		if( ret == HAL_OK) handle->UPDATED = true;
	}
	if( cs0){
		if( ret == HAL_OK) update_data_ic1( handle, handle->SPI_DATA);
		DISP_DATA_IntCs0Clear( handle);
	}else if( cs1){
		if( ret == HAL_OK) update_data_ic2( handle, handle->SPI_DATA);
		DISP_DATA_IntCs1Clear( handle);
	}else{
		// do nothing
	}
}

/**
 * @fn void DISP_DATA_EXTI_Callback( DISP_DATA_HANDLE*, bool, bool)
 * @brief update CSx interrupt flag
 *
 * @param handle	Display data handle
 * @param cs0		CS0 interrupt flag
 * @param cs1		CS1 interrupt flag
 */
void DISP_DATA_EXTI_Callback( DISP_DATA_HANDLE *handle, bool cs0, bool cs1)
{
	handle->INT_CS0 = cs0;
	handle->INT_CS1 = cs1;
}

static uint8_t HOGE0[14];
static uint8_t HOGE1[14];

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
