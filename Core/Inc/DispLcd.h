/*
 * DispLcd.h
 *
 *  Created on: Oct 22, 2023
 *      Author: hayan
 */

#ifndef INC_DISPLCD_H_
#define INC_DISPLCD_H_

#include "SC2004CS_drv.h"
#include "DispData.h"

/**
 * @struct __DISP_LCD_HANDLE
 * @brief DispLcd handle
 *
 */
typedef struct _DISP_LCD_HANDLE{
	SC2004CS_HANDLE  *LCD_HANDLE;
	DISP_DATA_HANDLE *DATA_HANDLE;
	DISP_DATA COMP_DATA;
} DISP_LCD_HANDLE;

DISP_LCD_HANDLE *DISP_LCD_Init( SC2004CS_HANDLE *lcd_handle, DISP_DATA_HANDLE *data_handle);
void DISP_LCD_DispFixData( DISP_LCD_HANDLE *handle);
void DISP_LCD_DispValData( DISP_LCD_HANDLE *handle);

#endif /* INC_DISPLCD_H_ */
