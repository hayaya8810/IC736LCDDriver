/*
 * DispData.h
 *
 *  Created on: Oct 16, 2023
 *      Author: hayaya
 */

#ifndef DISPDATA_H_
#define DISPDATA_H_

#include <stdbool.h>
#include "main.h"
#include "Tools.h"

/**
 * @def DISP_SPI_DATA_SIZE
 * @brief LC7582 receive data size
 *
 */
#define DISP_SPI_DATA_SIZE		14

/**
 * @struct _DISP_DATA_IO
 * @brief LC7582 CS IO
 *
 */
typedef struct _DISP_DATA_IO{
	IO_PIN CS0;
	IO_PIN CS1;
} DISP_DATA_IO;

/**
 * @struct _DISP_DATA
 * @brief Display data
 *
 */
typedef struct _DISP_DATA{
	bool EXT_MODE;			// EXT
	bool TUNE_MODE;			// Tune
	bool THRU_MODE;			// Throw
	bool LSB_MODE;			// LSB
	bool USB_MODE;			// USB
	bool CW_MODE;			// CW
	bool NARROW_MODE;		// CW Narrow
	bool AM_MODE;			// AM
	bool FM_MODE;			// FM
	bool TONE_MODE;			// FM tone
	bool VFOA_MODE;			// VFOA
	bool VFOB_MODE;			// VFOB
	bool MEMO_MODE;			// MEMO
	bool BLANK_MODE;		// Blank
	bool SPLIT_MODE;		// Split
	bool SELECT_MODE;		// Select
	bool CH_MODE;			// ch
	bool D_TX_MODE;			// delta-Tx
	bool RIT_MODE;			// RIT
	bool LOCK_MODE;			// Lock
	bool TS_MODE;			// TS
	bool XFC_MODE;			// XFC
	bool FT_MODE;			// FT
	bool MAIN_COMMA;		// main Frequency comma
	bool MAIN_DOT;			// main Frequency dot
	bool SUB_COMMA;			// sub Frequency comma
	bool SUB_DOT;			// sub Frequency dot
	int8_t MAIN_FREQ[7];	// main Frequency
	int8_t SUB_FREQ[7];		// sub Frequency
	int8_t MEMO_CH[2];		// CH number
} DISP_DATA;

/**
 * @struct _DISP_DATA_HANDLE
 * @brief Display Data handle
 *
 */
typedef struct _DISP_DATA_HANDLE{
	SPI_HandleTypeDef *SPI_HANDLE;
	DISP_DATA_IO      IO;
	DISP_DATA COMP_DATA;
	bool      UPDATED;
	uint8_t   SPI_DATA[DISP_SPI_DATA_SIZE];
} DISP_DATA_HANDLE;

DISP_DATA_HANDLE *DISP_DATA_Init( SPI_HandleTypeDef *spi_handle, DISP_DATA_IO io);
bool DISP_DATA_Start( DISP_DATA_HANDLE *handle);
bool DISP_DATA_Stop( DISP_DATA_HANDLE *handle);
bool DISP_DATA_Updated( DISP_DATA_HANDLE *handle);
void DIPS_DATA_UpdateClear( DISP_DATA_HANDLE *handle);
void DISP_DATA_RxCpltCallback( DISP_DATA_HANDLE *handle);

#endif /* DISPDATA_H_ */
