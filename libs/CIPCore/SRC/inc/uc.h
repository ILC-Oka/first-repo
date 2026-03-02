/****************************************************************************
**
** File Name
** ---------
**
** UC.H
**
*****************************************************************************
**
** Description
** -----------
**
** This source file contains the public interfaces for the Utility Component.
**
** Mostly, the services contained in this component are embedded replacements
** for certain standard library routines.  Some embedded developers WILL NOT
** accept the inclusion of standard library routines into an embedded
** firmware product (for licensing, reliability, or other reasons).
**
*****************************************************************************
*/
/****************************************************************************
**
** (C)  Copyright OMRON Corporation 1999 : All Rights Reserved
**
*****************************************************************************
*/
#ifndef UC_H
#define UC_H

/****************************************************************************
**
** Services
**
*****************************************************************************
*/
EXTFUNC BOOL8	UC_CompareMem		( UINT8 *pDest, UINT8 *pSource, UINT16 n );
EXTFUNC BOOL8 	UC_CompareMemWords	( UINT16 *pDest, UINT16 *pSource, UINT16 i );
EXTFUNC void 	UC_CopyMem			( UINT8 *pDest, UINT8 *pSrc, UINT16 n );
EXTFUNC void 	UC_CopyMemWords		( UINT16 *pDest, UINT16 *pSrc, UINT32 n );
EXTFUNC void	UC_CopyMemDWords	( UINT32 *pDest, UINT32 *pSource, UINT32 lCount );
EXTFUNC void	UC_SetMem			( UINT8 *pDest, UINT8 bX, UINT16 n );
EXTFUNC void	UC_SetMemWords		( UINT16 *pDest, UINT16 iX, UINT16 n );
EXTFUNC void	UC_SetMemDWords		( UINT32 *pDest, UINT32 lX, UINT16 n );
EXTFUNC void	UC_lTObSwap			( UINT8 *pDest, UINT32 X );
EXTFUNC UINT32	UC_bTOlSwap			( UINT8 *X );
EXTFUNC void	UC_lTObLong			( UINT8 *pDest, UINT32 X );
EXTFUNC UINT32	UC_bTOlLong			( UINT8 *X );
EXTFUNC void	UC_bTObLong			( UINT8 *pDest, UINT8 *X );
EXTFUNC void	UC_bTObLongSwap		( UINT8 *pDest, UINT8 *X );
EXTFUNC BOOL8	UC_ComparebLong		( UINT8 *pDest, UINT8 *X );
EXTFUNC UINT16	UC_ConvLtoADec		( UINT8 *pbStr, UINT8 bDat );
EXTFUNC UINT16	UC_ConvertIpStr		( UINT8 *pbStr, UINT8 *pbAddr );

#define LONGB0			0x000000ffL
#define LONGB1			0x0000ff00L
#define LONGB2			0x00ff0000L
#define LONGB3			0xff000000L

#define UC_iTOiLe( iFoo )			(iFoo)
#define UC_lTOlLe( lFoo )			(lFoo)

#define UC_iTOiLeSET( iFoo )		( iFoo ) = UC_iTOiLe( ( iFoo ) )
#define UC_lTOlLeSET( lFoo )		( lFoo ) = UC_lTOlLe( ( lFoo ) )


#define UC_Max( nX, nY )   			( ( (nX) > (nY) ) ? (nX) : (nY) )
#define UC_Min( nX, nY )   			( ( (nX) < (nY) ) ? (nX) : (nY) )
#define UC_PtrGT( pX, pY ) 			( (UINT32)(pX) > (UINT32)(pY) )
#define UC_PtrLT( pX, pY ) 			( (UINT32)(pX) < (UINT32)(pY) )

#define UC_Upper( c )   			( ( ( (c) >= 'a' )&&( (c) <= 'z' ) ) ? (c) - 0x20 : (c) )

#endif

