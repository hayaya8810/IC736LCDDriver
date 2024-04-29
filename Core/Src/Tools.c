/*
 * Tool.c
 *
 *  Created on: Oct 16, 2023
 *      Author: hayaya
 */

#include "Tools.h"

/**
 * @fn bool Seg2Digit(int8_t, int8_t*)
 * @brief 7 segment code -> digit
 * @details	code matches IC-736 LCD
 *
 * @pre
 * @post
 * @param code		7 segment code
 * @param digit		digit
 * @return			true : convert / false : cannot convert
 */
bool Seg2Digit( uint8_t code, int8_t *digit)
{
	bool ret = true;

	switch( code){
	case 0x3b:	*digit =  0;	break;
	case 0x60:	*digit =  1;	break;
	case 0x53:	*digit =  2;	break;
	case 0x63:	*digit =  3;	break;
	case 0x6c:	*digit =  4;	break;
	case 0x2f:	*digit =  5;	break;
	case 0x3f:	*digit =  6;	break;
	case 0x61:	*digit =  7;	break;
	case 0x7f:	*digit =  8;	break;
	case 0x6f:	*digit =  9;	break;
	default:	ret = false;	break;
	}
	return ret;
}
