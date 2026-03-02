/*
 * CommonDef.h
 *
 *  Created on: 2010/04/28
 *      Author: aimnext
 */

#ifndef COMMONDEF_H_
#define COMMONDEF_H_

typedef unsigned char  uchar;
typedef unsigned short ushort;
typedef unsigned int   uint;
typedef unsigned long  ulong;
typedef unsigned long  u_int32;

typedef unsigned char  BYTE;
typedef unsigned short WORD;

typedef struct
{
    unsigned char bit0:1;
    unsigned char bit1:1;
    unsigned char bit2:1;
    unsigned char bit3:1;
    unsigned char bit4:1;
    unsigned char bit5:1;
    unsigned char bit6:1;
    unsigned char bit7:1;
}ucharbit;

typedef union
{
	ucharbit charBit;
	uchar    c;
}charunion;

typedef union
{
	ushort   us;
	struct{
		uchar high;
		uchar low;
	}bigendian;

	ucharbit ucb[2];
}wordunion;

static const int APETN_FATAL_ERROR = -1;

#endif /* COMMONDEF_H_ */
