/****************************************************************************
**
** File Name
** ---------
**
** BU_BITS.C
**
*****************************************************************************
**
** Description
** -----------
**
** Bit Utilities Code Source File
**
** This source file contains two global scope tables that provide bit number
** to bit mask conversion services.
**
*****************************************************************************
*/
#include "CiComm.h"

#include "ab.h"         /* basic services API public interfaces            */
#include "bu.h"         /* bit utilities component public interfaces       */

/****************************************************************************
**
**    Public Data Storage
**
*****************************************************************************
*/
UINT16 const BU_BitTbl[ 16 ] = 
{
	0x0001, 0x0002, 0x0004, 0x0008,
	0x0010, 0x0020, 0x0040, 0x0080,
	0x0100, 0x0200, 0x0400, 0x0800,
	0x1000, 0x2000, 0x4000, 0x8000
};

UINT16 const BU_NotBitTbl[ 16 ] =
{
	0xFFFE, 0xFFFD, 0xFFFB, 0xFFF7,
    0xFFEF, 0xFFDF, 0xFFBF, 0xFF7F,
	0xFEFF, 0xFDFF, 0xFBFF, 0xF7FF,
	0xEFFF, 0xDFFF, 0xBFFF, 0x7FFF
};

