/*
 * DispLcd.c
 *
 *  Created on: Oct 22, 2023
 *      Author: hayan
 */


#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "DispLcd.h"
#include "Tools.h"


static void disp_ext( DISP_LCD_HANDLE *handle);
static void disp_tune( DISP_LCD_HANDLE *handle);
static void disp_mode( DISP_LCD_HANDLE *handle);
static void disp_vfo( DISP_LCD_HANDLE *handle);
static void disp_lock( DISP_LCD_HANDLE *handle);
static void disp_xfc( DISP_LCD_HANDLE *handle);
static void disp_ft( DISP_LCD_HANDLE *handle);
static void disp_rit( DISP_LCD_HANDLE *handle);
static void disp_dtx( DISP_LCD_HANDLE *handle);
static void disp_memo( DISP_LCD_HANDLE *handle);
static void disp_blank( DISP_LCD_HANDLE *handle);
static void disp_split( DISP_LCD_HANDLE *handle);
static void disp_ts( DISP_LCD_HANDLE *handle);
static void disp_main_freq( DISP_LCD_HANDLE *handle);
static void disp_sub_freq( DISP_LCD_HANDLE *handle);
static void disp_ch( DISP_LCD_HANDLE *handle);
static char *get_freq_text( const bool comma, const bool dot, const int8_t *freq, char *text);

/**
 * @brief Display LCD initialize
 *
 * @param timer			SC2004CS I/O control timer
 * @param lcd_handle	SC2004CS driver handle
 * @param data_handle	Display data handle
 * @return				Display LCD handle
 */
DISP_LCD_HANDLE *DISP_LCD_Init( TIM_HandleTypeDef *timer_handle, SC2004CS_HANDLE *lcd_handle, DISP_DATA_HANDLE *data_handle)
{
	DISP_LCD_HANDLE *ret = malloc( sizeof(DISP_LCD_HANDLE));
	if( ret == NULL) return ret;

	memset( ret, 0, sizeof(DISP_LCD_HANDLE));
	memset( ret->DISP_IMAGE, ' ', SC2004CS_ROWS * SC2004CS_COLS * sizeof(uint8_t));

	ret->TIMER_HANDLE = timer_handle;
	ret->LCD_HANDLE = lcd_handle;
	ret->DATA_HANDLE = data_handle;
	ret->STATE = DISP_LCD_IDLE;

	return ret;
}

void DISP_LCD_DispStart( DISP_LCD_HANDLE *handle)
{
	HAL_TIM_Base_Start_IT( handle->TIMER_HANDLE);
}

/**
 * @brief Display fix data
 *
 * @param handle	Display LCD handle
 */
void DISP_LCD_DispFixData( DISP_LCD_HANDLE *handle)
{
	char text[40];

	sprintf( text, "k");
	strncpy( (char*)&handle->DISP_IMAGE[2][9], text, strlen( text));
	strncpy( (char*)&handle->DISP_IMAGE[3][9], text, strlen( text));

	sprintf( text, "CH");
	strncpy( (char*)&handle->DISP_IMAGE[3][18], text, strlen( text));
}

void DISP_LCD_DispValData( DISP_LCD_HANDLE *handle)
{
	DISP_LCD_STATE state;

	__disable_irq();
	state = handle->STATE;
	__enable_irq();

	if( DISP_DATA_Updated( handle->DATA_HANDLE)){
		if( state == DISP_LCD_IDLE){
			disp_ext( handle);
			disp_tune( handle);
			disp_mode( handle);
			disp_vfo( handle);
			disp_lock( handle);
			disp_xfc( handle);
			disp_ft( handle);
			disp_rit( handle);
			disp_dtx( handle);
			disp_memo( handle);
			disp_blank( handle);
			disp_split( handle);
			disp_ts( handle);
			disp_main_freq( handle);
			disp_sub_freq( handle);
			disp_ch( handle);
			__disable_irq();
			handle->UPDATED = true;
			__enable_irq();
		}
		DIPS_DATA_UpdateClear( handle->DATA_HANDLE);
	}
}

void DISP_LCD_PeriodElapsedCallback( DISP_LCD_HANDLE *handle)
{
	if( handle->STATE == DISP_LCD_IDLE){
		if( handle->UPDATED){
			handle->COL = 0;
			handle->ROW = 0;
			handle->STATE = DISP_LCD_ADDR;
		}
	}else if( handle->STATE == DISP_LCD_ADDR){
		SC2004CS_SetPos( handle->LCD_HANDLE, handle->ROW, handle->COL);
		handle->STATE = DISP_LCD_WRITE;
	}else if( handle->STATE == DISP_LCD_WRITE){
		SC2004CS_SetData( handle->LCD_HANDLE, handle->DISP_IMAGE[handle->ROW][handle->COL]);
		if( handle->COL < SC2004CS_COLS - 1){
			handle->COL++;
		}else{
			handle->COL = 0;
			if( handle->ROW < SC2004CS_ROWS - 1){
				handle->ROW++;
				handle->STATE = DISP_LCD_ADDR;
			}else{
				handle->ROW = 0;
				handle->STATE = DISP_LCD_IDLE;
				handle->UPDATED = false;
			}
		}
	}else{
		// do nothing
	}
}

/**
 * @fn void disp_ext(DISP_LCD_HANDLE*)
 * @brief display EXT enable / disable
 *
 * @pre
 * @post
 * @param handle	Display LCD handle
 */
static void disp_ext( DISP_LCD_HANDLE *handle)
{
	char text[40];

	if( handle->COMP_DATA.EXT_MODE == handle->DATA_HANDLE->COMP_DATA.EXT_MODE) return;
	handle->COMP_DATA.EXT_MODE = handle->DATA_HANDLE->COMP_DATA.EXT_MODE;

	if( handle->COMP_DATA.EXT_MODE){
		sprintf( text, "EX");
	}else{
		sprintf( text, "  ");
	}
	strncpy( (char*)&handle->DISP_IMAGE[0][0], text, strlen( text));
}

/**
 * @fn void disp_tune(DISP_LCD_HANDLE*)
 * @brief display TUNE enable / disable
 *
 * @pre
 * @post
 * @param handle	Display LCD handle
 */
static void disp_tune( DISP_LCD_HANDLE *handle)
{
	char text[40];

	if( ( handle->COMP_DATA.TUNE_MODE == handle->DATA_HANDLE->COMP_DATA.TUNE_MODE) &&
		( handle->COMP_DATA.THRU_MODE == handle->DATA_HANDLE->COMP_DATA.THRU_MODE)) return;
	handle->COMP_DATA.TUNE_MODE = handle->DATA_HANDLE->COMP_DATA.TUNE_MODE;
	handle->COMP_DATA.THRU_MODE = handle->DATA_HANDLE->COMP_DATA.THRU_MODE;

	if( handle->COMP_DATA.TUNE_MODE){
		sprintf( text, "TUN");
	}else{
		sprintf( text, "THR");
	}
	strncpy( (char*)&handle->DISP_IMAGE[1][0], text, strlen( text));
}

/**
 * @fn void disp_mode(DISP_LCD_HANDLE*)
 * @brief display transfer mode
 *
 * @pre
 * @post
 * @param handle	Display LCD handle
 */
static void disp_mode( DISP_LCD_HANDLE *handle)
{
	char text[40];

	if( ( handle->COMP_DATA.CW_MODE     == handle->DATA_HANDLE->COMP_DATA.CW_MODE) &&
		( handle->COMP_DATA.NARROW_MODE == handle->DATA_HANDLE->COMP_DATA.NARROW_MODE) &&
		( handle->COMP_DATA.USB_MODE    == handle->DATA_HANDLE->COMP_DATA.USB_MODE) &&
		( handle->COMP_DATA.LSB_MODE    == handle->DATA_HANDLE->COMP_DATA.LSB_MODE) &&
		( handle->COMP_DATA.AM_MODE     == handle->DATA_HANDLE->COMP_DATA.AM_MODE) &&
		( handle->COMP_DATA.FM_MODE     == handle->DATA_HANDLE->COMP_DATA.FM_MODE) &&
		( handle->COMP_DATA.FT_MODE     == handle->DATA_HANDLE->COMP_DATA.FT_MODE)) return;
	handle->COMP_DATA.CW_MODE     = handle->DATA_HANDLE->COMP_DATA.CW_MODE;
	handle->COMP_DATA.NARROW_MODE = handle->DATA_HANDLE->COMP_DATA.NARROW_MODE;
	handle->COMP_DATA.USB_MODE    = handle->DATA_HANDLE->COMP_DATA.USB_MODE;
	handle->COMP_DATA.LSB_MODE    = handle->DATA_HANDLE->COMP_DATA.LSB_MODE;
	handle->COMP_DATA.AM_MODE     = handle->DATA_HANDLE->COMP_DATA.AM_MODE;
	handle->COMP_DATA.FM_MODE     = handle->DATA_HANDLE->COMP_DATA.FM_MODE;
	handle->COMP_DATA.FT_MODE     = handle->DATA_HANDLE->COMP_DATA.FT_MODE;

	if( handle->COMP_DATA.CW_MODE){
		sprintf( text, "CW ");
	}else if( handle->COMP_DATA.NARROW_MODE){
		sprintf( text, "CWN");
	}else if( handle->COMP_DATA.USB_MODE){
		sprintf( text, "USB");
	}else if( handle->COMP_DATA.LSB_MODE){
		sprintf( text, "LSB");
	}else if( handle->COMP_DATA.AM_MODE){
		sprintf( text, "AM ");
	}else if( handle->COMP_DATA.FM_MODE){
		sprintf( text, "FM ");
	}else if( handle->COMP_DATA.FT_MODE){
		sprintf( text, "FMT");
	}else{
		sprintf( text, "   ");
	}
	strncpy( (char*)&handle->DISP_IMAGE[0][3], text, strlen( text));
}

/**
 * @fn void disp_vfo(DISP_LCD_HANDLE*)
 * @brief display VFO-A / VFO-B
 *
 * @pre
 * @post
 * @param handle	Display LCD handle
 */
static void disp_vfo( DISP_LCD_HANDLE *handle)
{
	char text[40];

	if( ( handle->COMP_DATA.VFOA_MODE == handle->DATA_HANDLE->COMP_DATA.VFOA_MODE) &&
		( handle->COMP_DATA.VFOB_MODE == handle->DATA_HANDLE->COMP_DATA.VFOB_MODE)) return;
	handle->COMP_DATA.VFOA_MODE = handle->DATA_HANDLE->COMP_DATA.VFOA_MODE;
	handle->COMP_DATA.VFOB_MODE = handle->DATA_HANDLE->COMP_DATA.VFOB_MODE;

	if( handle->COMP_DATA.VFOA_MODE){
		sprintf( text, "VFOa");
	}else if( handle->COMP_DATA.VFOB_MODE){
		sprintf( text, "VFOb");
	}else{
		sprintf( text, "    ");
	}
	strncpy( (char*)&handle->DISP_IMAGE[0][7], text, strlen( text));
}

static void disp_lock( DISP_LCD_HANDLE *handle)
{
	char text[40];

	if( handle->COMP_DATA.LOCK_MODE == handle->DATA_HANDLE->COMP_DATA.LOCK_MODE) return;
	handle->COMP_DATA.LOCK_MODE = handle->DATA_HANDLE->COMP_DATA.LOCK_MODE;

	if( handle->COMP_DATA.LOCK_MODE){
		sprintf( text, "LOCK");
	}else{
		sprintf( text, "    ");
	}
	strncpy( (char*)&handle->DISP_IMAGE[1][7], text, strlen( text));
}

static void disp_xfc( DISP_LCD_HANDLE *handle)
{
	char text[40];

	if( handle->COMP_DATA.XFC_MODE == handle->DATA_HANDLE->COMP_DATA.XFC_MODE) return;
	handle->COMP_DATA.XFC_MODE = handle->DATA_HANDLE->COMP_DATA.XFC_MODE;

	if( handle->COMP_DATA.XFC_MODE){
		sprintf( text, ">");
	}else{
		sprintf( text, " ");
	}
	strncpy( (char*)&handle->DISP_IMAGE[2][10], text, strlen( text));
}

static void disp_ft( DISP_LCD_HANDLE *handle)
{
	char text[40];

	if( handle->COMP_DATA.FT_MODE == handle->DATA_HANDLE->COMP_DATA.FT_MODE) return;
	handle->COMP_DATA.FT_MODE = handle->DATA_HANDLE->COMP_DATA.FT_MODE;

	if( handle->COMP_DATA.FT_MODE){
		sprintf( text, "<");
	}else{
		sprintf( text, " ");
	}
	strncpy( (char*)&handle->DISP_IMAGE[3][10], text, strlen( text));
}

/**
 * @fn void disp_rit(DISP_LCD_HANDLE*)
 * @brief display RIT enable / disable
 *
 * @pre
 * @post
 * @param handle	Display LCD handle
 */
static void disp_rit( DISP_LCD_HANDLE *handle)
{
	char text[40];

	if( handle->COMP_DATA.RIT_MODE == handle->DATA_HANDLE->COMP_DATA.RIT_MODE) return;
	handle->COMP_DATA.RIT_MODE = handle->DATA_HANDLE->COMP_DATA.RIT_MODE;

	if( handle->COMP_DATA.RIT_MODE){
		sprintf( text, "RIT");
	}else{
		sprintf( text, "   ");
	}
	strncpy( (char*)&handle->DISP_IMAGE[0][12], text, strlen( text));
}

/**
 * @fn void disp_dtx(DISP_LCD_HANDLE*)
 * @brief display dTX enable / disable
 *
 * @pre
 * @post
 * @param handle	Display LCD handle
 */
static void disp_dtx( DISP_LCD_HANDLE *handle)
{
	char text[40];

	if( handle->COMP_DATA.D_TX_MODE == handle->DATA_HANDLE->COMP_DATA.D_TX_MODE) return;
	handle->COMP_DATA.D_TX_MODE = handle->DATA_HANDLE->COMP_DATA.D_TX_MODE;

	if( handle->COMP_DATA.D_TX_MODE){
		sprintf( text, "dTX");
	}else{
		sprintf( text, "   ");
	}
	strncpy( (char*)&handle->DISP_IMAGE[1][12], text, strlen( text));
}

/**
 * @fn void disp_memo(DISP_LCD_HANDLE*)
 * @brief display MEMO enable / disable
 *
 * @pre
 * @post
 * @param handle	Display LCD handle
 */
static void disp_memo( DISP_LCD_HANDLE *handle)
{
	char text[40];

	if( handle->COMP_DATA.MEMO_MODE == handle->DATA_HANDLE->COMP_DATA.MEMO_MODE) return;
	handle->COMP_DATA.MEMO_MODE = handle->DATA_HANDLE->COMP_DATA.MEMO_MODE;

	if( handle->COMP_DATA.MEMO_MODE){
		sprintf( text, "MEM");
	}else{
		sprintf( text, "   ");
	}
	strncpy( (char*)&handle->DISP_IMAGE[3][12], text, strlen( text));
}

/**
 * @fn void disp_blank(DISP_LCD_HANDLE*)
 * @brief display BLANK enable / disable
 *
 * @pre
 * @post
 * @param handle	Display LCD handle
 */
static void disp_blank( DISP_LCD_HANDLE *handle)
{
	char text[40];

	if( handle->COMP_DATA.BLANK_MODE == handle->DATA_HANDLE->COMP_DATA.BLANK_MODE) return;
	handle->COMP_DATA.BLANK_MODE = handle->DATA_HANDLE->COMP_DATA.BLANK_MODE;

	if( handle->COMP_DATA.BLANK_MODE){
		sprintf( text, "BLK");
	}else{
		sprintf( text, "   ");
	}
	strncpy( (char*)&handle->DISP_IMAGE[2][12], text, strlen( text));
}

/**
 * @fn void disp_split(DISP_LCD_HANDLE*)
 * @brief display SPLIT enable / disable
 *
 * @pre
 * @post
 * @param handle	Display LCD handle
 */
static void disp_split( DISP_LCD_HANDLE *handle)
{
	char text[40];

	if( handle->COMP_DATA.SPLIT_MODE == handle->DATA_HANDLE->COMP_DATA.SPLIT_MODE) return;
	handle->COMP_DATA.SPLIT_MODE = handle->DATA_HANDLE->COMP_DATA.SPLIT_MODE;

	if( handle->COMP_DATA.SPLIT_MODE){
		sprintf( text, "SPLT");
	}else{
		sprintf( text, "    ");
	}
	strncpy( (char*)&handle->DISP_IMAGE[1][16], text, strlen( text));
}

/**
 * @brief display Tuning step enable / disable
 *
 * @param handle	Display LCD handle
 */
static void disp_ts( DISP_LCD_HANDLE *handle)
{
	char text[40];

	if( handle->COMP_DATA.TS_MODE == handle->DATA_HANDLE->COMP_DATA.TS_MODE) return;
	handle->COMP_DATA.TS_MODE = handle->DATA_HANDLE->COMP_DATA.TS_MODE;

	if( handle->COMP_DATA.TS_MODE){
		sprintf( text, "_");
	}else{
		sprintf( text, " ");
	}
	strncpy( (char*)&handle->DISP_IMAGE[1][5], text, strlen( text));
}

/**
 * @fn void disp_main_freq(DISP_LCD_HANDLE*)
 * @brief display main frequency
 *
 * @pre
 * @post
 * @param handle	Display LCD handle
 */
static void disp_main_freq( DISP_LCD_HANDLE *handle)
{
	char text[40];

	if( ( handle->COMP_DATA.MAIN_COMMA   == handle->DATA_HANDLE->COMP_DATA.MAIN_COMMA) &&
		( handle->COMP_DATA.MAIN_DOT     == handle->DATA_HANDLE->COMP_DATA.MAIN_DOT) &&
		( handle->COMP_DATA.MAIN_FREQ[0] == handle->DATA_HANDLE->COMP_DATA.MAIN_FREQ[0]) &&
		( handle->COMP_DATA.MAIN_FREQ[1] == handle->DATA_HANDLE->COMP_DATA.MAIN_FREQ[1]) &&
		( handle->COMP_DATA.MAIN_FREQ[2] == handle->DATA_HANDLE->COMP_DATA.MAIN_FREQ[2]) &&
		( handle->COMP_DATA.MAIN_FREQ[3] == handle->DATA_HANDLE->COMP_DATA.MAIN_FREQ[3]) &&
		( handle->COMP_DATA.MAIN_FREQ[4] == handle->DATA_HANDLE->COMP_DATA.MAIN_FREQ[4]) &&
		( handle->COMP_DATA.MAIN_FREQ[5] == handle->DATA_HANDLE->COMP_DATA.MAIN_FREQ[5]) &&
		( handle->COMP_DATA.MAIN_FREQ[6] == handle->DATA_HANDLE->COMP_DATA.MAIN_FREQ[6])) return;
	handle->COMP_DATA.MAIN_COMMA = handle->DATA_HANDLE->COMP_DATA.MAIN_COMMA;
	handle->COMP_DATA.MAIN_DOT   = handle->DATA_HANDLE->COMP_DATA.MAIN_DOT;
	for( int32_t i = 0; i < 7; i++){
		handle->COMP_DATA.MAIN_FREQ[i] = handle->DATA_HANDLE->COMP_DATA.MAIN_FREQ[i];
	}

	get_freq_text( handle->COMP_DATA.MAIN_COMMA,
					handle->COMP_DATA.MAIN_DOT,
					handle->COMP_DATA.MAIN_FREQ,
					text);
	strncpy( (char*)&handle->DISP_IMAGE[2][0], text, strlen( text));
}

/**
 * @fn void disp_sub_freq(DISP_LCD_HANDLE*)
 * @brief display sub frequency
 *
 * @pre
 * @post
 * @param handle	Display LCD handle
 */
static void disp_sub_freq( DISP_LCD_HANDLE *handle)
{
	char text[40];

	if( ( handle->COMP_DATA.SUB_COMMA   == handle->DATA_HANDLE->COMP_DATA.SUB_COMMA) &&
		( handle->COMP_DATA.SUB_DOT     == handle->DATA_HANDLE->COMP_DATA.SUB_DOT) &&
		( handle->COMP_DATA.SUB_FREQ[0] == handle->DATA_HANDLE->COMP_DATA.SUB_FREQ[0]) &&
		( handle->COMP_DATA.SUB_FREQ[1] == handle->DATA_HANDLE->COMP_DATA.SUB_FREQ[1]) &&
		( handle->COMP_DATA.SUB_FREQ[2] == handle->DATA_HANDLE->COMP_DATA.SUB_FREQ[2]) &&
		( handle->COMP_DATA.SUB_FREQ[3] == handle->DATA_HANDLE->COMP_DATA.SUB_FREQ[3]) &&
		( handle->COMP_DATA.SUB_FREQ[4] == handle->DATA_HANDLE->COMP_DATA.SUB_FREQ[4]) &&
		( handle->COMP_DATA.SUB_FREQ[5] == handle->DATA_HANDLE->COMP_DATA.SUB_FREQ[5]) &&
		( handle->COMP_DATA.SUB_FREQ[6] == handle->DATA_HANDLE->COMP_DATA.SUB_FREQ[6])) return;
	handle->COMP_DATA.SUB_COMMA = handle->DATA_HANDLE->COMP_DATA.SUB_COMMA;
	handle->COMP_DATA.SUB_DOT   = handle->DATA_HANDLE->COMP_DATA.SUB_DOT;
	for( int32_t i = 0; i < 7; i++){
		handle->COMP_DATA.SUB_FREQ[i] = handle->DATA_HANDLE->COMP_DATA.SUB_FREQ[i];
	}

	get_freq_text( handle->COMP_DATA.SUB_COMMA,
					handle->COMP_DATA.SUB_DOT,
					handle->COMP_DATA.SUB_FREQ,
					text);
	strncpy( (char*)&handle->DISP_IMAGE[3][0], text, strlen( text));
}

/**
 * @fn void disp_ch(DISP_LCD_HANDLE*)
 * @brief display ch number
 *
 * @pre
 * @post
 * @param handle	Display LCD handle
 */
static void disp_ch( DISP_LCD_HANDLE *handle)
{
	char text[40];
	int8_t digit;

	if( ( handle->COMP_DATA.MEMO_CH[0] == handle->DATA_HANDLE->COMP_DATA.MEMO_CH[0]) &&
		( handle->COMP_DATA.MEMO_CH[1] == handle->DATA_HANDLE->COMP_DATA.MEMO_CH[1])) return;

	for( int32_t i = 0; i < 2; i++){
		handle->COMP_DATA.MEMO_CH[i] = handle->DATA_HANDLE->COMP_DATA.MEMO_CH[i];

		if( Seg2Digit( handle->COMP_DATA.MEMO_CH[i], &digit)){
			text[1 - i] = digit + 0x30;
		}else{
			text[1 - i] = ' ';
		}
	}
	text[2] = 0x00;
	strncpy( (char*)&handle->DISP_IMAGE[3][16], text, strlen( text));
}

/**
 * @fn char get_freq_text*(const bool, const bool, const int8_t*, char*)
 * @brief get frequency data text
 *
 * @pre
 * @post
 * @param comma		comma flag
 * @param dot		dot flag
 * @param freq		frequency code
 * @param text		frequency text
 * @return			frequency text
 */
static char *get_freq_text( const bool comma, const bool dot, const int8_t *freq, char *text)
{
	int8_t digit;

	if( comma){
		text[2] = ',';
	}else{
		text[2] = ' ';
	}
	if( dot){
		text[6] = ',';
	}else{
		text[6] = ' ';
	}
	if( Seg2Digit( freq[0], &digit)){
		text[8] = digit + 0x30;
	}else{
		text[8] = ' ';
	}
	if( Seg2Digit( freq[1], &digit)){
		text[7] = digit + 0x30;
	}else{
		text[7] = ' ';
	}
	if( Seg2Digit( freq[2], &digit)){
		text[5] = digit + 0x30;
	}else{
		text[5] = ' ';
	}
	if( Seg2Digit( freq[3], &digit)){
		text[4] = digit + 0x30;
	}else{
		text[4] = ' ';
	}
	if( Seg2Digit( freq[4], &digit)){
		text[3] = digit + 0x30;
	}else{
		text[3] = ' ';
	}
	if( Seg2Digit( freq[5], &digit)){
		text[1] = digit + 0x30;
	}else{
		text[1] = ' ';
	}
	if( Seg2Digit( freq[6], &digit)){
		text[0] = digit + 0x30;
	}else{
		text[0] = ' ';
	}
	text[9] = 0x00;
	return text;
}
