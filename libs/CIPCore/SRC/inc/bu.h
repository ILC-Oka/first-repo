/****************************************************************************
**
** File Name
** ---------
**
** BU.H
**
*****************************************************************************
**
** Description
** -----------
**
** Bit Utilities Component Public Interfaces Header File
**
** This source file defines the public interfaces to the bit utilities
** component.  This component contains a collection of services that provide
** encapsulation of low level bit masking and setting operations.  Among
** the services provided are a set for converting from bit number (0..15)
** to a bit setting mask or a bit clearing mask.  A service for byte swapping
** 16-bit words is also provided.
**
*****************************************************************************
*/
/****************************************************************************
**
** (C)  Copyright OMRON Corporation 1999 : All Rights Reserved
**
*****************************************************************************
*/
#ifndef BU_H
#define BU_H

/****************************************************************************
**
**    Globals
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
**
** The two tables below are used to rapidly translate from bit numbers to bit
** masks.  A lookup through "BitTbl" would, for instance, be used to change
** 0x03 to 00001000 binary and a corresponding lookup through "NotBitTbl"
** would be used to change 0x03 to 11110111 (inverted mask). These tables are
** usable up to a range of 16 bits (width).
**
**---------------------------------------------------------------------------
*/
extern UINT16 const BU_BitTbl[];
extern UINT16 const BU_NotBitTbl[];

/****************************************************************************
**
**    Services
**
*****************************************************************************
*/
#define BU_BitNumToMask( iX )  		BU_BitTbl[ iX ]
#define BU_BitNumToNotMask( iX )  	BU_NotBitTbl[ iX ]
#define BU_HiByte( iX )  			( ( (iX) & 0xff00 ) >> 8 )
#define BU_HiWord( lX )  			( (UINT16)(  ( (lX) & 0xffff0000L ) >> 16) )
#define BU_LoByte( iX )  			( (iX) & 0x00ff )
#define BU_LoWord( lX )  			( (UINT16)( (lX) & 0x0000ffffL ) )
#define BU_ShiftLeft( nX )  		(nX) += (nX)
#define BU_SwapBytes( iX )	        ( ( ( (iX) & cCIP_HIBYTE ) >> 8 ) | ( ( (iX) & cCIP_LOBYTE ) << 8 ) )

#endif

