/****************************************************************************
**
** File Name
** ---------
**
** UC_UTIL.C
**
*****************************************************************************
**
** Description
** -----------
**
** Low level utilities component.
**
** This source file contains the lowest level utilities that form the
** basis of a common environment.  Most of the routines provided in this
** module are for the benefit of embedded developers who do not want to
** include routines from the compiler libraries in their final ROM image.
**
*****************************************************************************
*/
#include "CiComm.h"

#include "ab.h"         /* basic services API public interfaces            */
#include "bu.h"         /* bit utilities public interfaces                 */
#include "uc.h"         /* utility collection public interfaces            */

/****************************************************************************
**
** Public Services
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
** UC_bTOlSwap()
**---------------------------------------------------------------------------
*/
UINT32	UC_bTOlSwap( UINT8 *X )
{
	union {
		UINT32	DWORD;
		UINT8	BYTE[ 4 ];
	}dat;

	dat.BYTE[ 0 ] = *( X + 0 );
	dat.BYTE[ 1 ] = *( X + 1 );
	dat.BYTE[ 2 ] = *( X + 2 );
	dat.BYTE[ 3 ] = *( X + 3 );
	return( dat.DWORD );
}

/*---------------------------------------------------------------------------
** UC_lTObLong()
**---------------------------------------------------------------------------
*/
void	UC_lTObLong( UINT8 *pDest, UINT32 X )
{
	union {
		UINT32	DWORD;
		UINT8	BYTE[ 4 ];
	}dat;

	dat.DWORD = X;
	*( pDest + 0 ) = dat.BYTE[ 0 ];
	*( pDest + 1 ) = dat.BYTE[ 1 ];
	*( pDest + 2 ) = dat.BYTE[ 2 ];
	*( pDest + 3 ) = dat.BYTE[ 3 ];
}

/*---------------------------------------------------------------------------
** UC_bTOlLong()
**---------------------------------------------------------------------------
*/
UINT32	UC_bTOlLong( UINT8 *X )
{
	union {
		UINT32	DWORD;
		UINT8	BYTE[ 4 ];
	}dat;

	dat.BYTE[ 0 ] = *( X + 0 );
	dat.BYTE[ 1 ] = *( X + 1 );
	dat.BYTE[ 2 ] = *( X + 2 );
	dat.BYTE[ 3 ] = *( X + 3 );
	return( dat.DWORD );
}

/*---------------------------------------------------------------------------
** UC_ComparebLong()
**---------------------------------------------------------------------------
*/
BOOL8	UC_ComparebLong( UINT8 *pDest, UINT8 *X )
{
	if( ( *( pDest + 0 ) == *( X + 0 ) )&&
	    ( *( pDest + 1 ) == *( X + 1 ) )&&
	    ( *( pDest + 2 ) == *( X + 2 ) )&&
	    ( *( pDest + 3 ) == *( X + 3 ) ) )
	{
		return( TRUE );
	}
	else {
		return( FALSE );
	}
}

/*---------------------------------------------------------------------------
** UC_lTObSwap()
**---------------------------------------------------------------------------
*/
void	UC_lTObSwap( UINT8 *pDest, UINT32 X )
{
	union {
		UINT32	DWORD;
		UINT8	BYTE[ 4 ];
	}dat;

	dat.DWORD = X;
	*( pDest + 0 ) = dat.BYTE[ 0 ];
	*( pDest + 1 ) = dat.BYTE[ 1 ];
	*( pDest + 2 ) = dat.BYTE[ 2 ];
	*( pDest + 3 ) = dat.BYTE[ 3 ];
}

/*---------------------------------------------------------------------------
** UC_CopyMemWords()
**---------------------------------------------------------------------------
*/
void	UC_CopyMemWords( UINT16 *pDest, UINT16 *pSource, UINT32 lCount )
{
   UINT32	i;

   for( i = lCount ; i ; i-- )
   {
      *pDest++ = *pSource++;
   }
}

/*---------------------------------------------------------------------------
** UC_CopyMemDWords()
**---------------------------------------------------------------------------
*/
void	UC_CopyMemDWords( UINT32 *pDest, UINT32 *pSource, UINT32 lCount )
{
   UINT32	i;

   for( i = lCount ; i ; i-- )
   {
      *pDest++ = *pSource++;
   }
}

/*---------------------------------------------------------------------------
** UC_CopyMem()
**---------------------------------------------------------------------------
*/
void	UC_CopyMem( UINT8 *pDest, UINT8 *pSource, UINT16 iCount )
{
	UINT16 	i;

   	for( i = iCount ; i ; i-- )
   	{
      	*pDest++ = *pSource++;
   	}
}

/*---------------------------------------------------------------------------
** UC_SetMem()
**---------------------------------------------------------------------------
*/
void	UC_SetMem( UINT8 *pDest, UINT8 bData, UINT16 iCount )
{
   	UINT16 	i;

   	for( i = iCount ; i ; i-- )
   	{
      	*pDest++ = bData;
   	}
}

/*---------------------------------------------------------------------------
** UC_SetMemWords()
**---------------------------------------------------------------------------
*/
void	UC_SetMemWords( UINT16 *pDest, UINT16 iData, UINT16 iCount )
{
	UINT16	i;

	for( i = iCount ; i ; i-- )
	{
    	*pDest++ = iData;
	}
}

/*---------------------------------------------------------------------------
** UC_SetMemDWords()
**---------------------------------------------------------------------------
*/
void	UC_SetMemDWords( UINT32 *pDest, UINT32 lData, UINT16 iCount )
{
	UINT16	i;

	for( i = iCount ; i ; i-- )
	{
    	*pDest++ = lData;
	}
}

/*---------------------------------------------------------------------------
** UC_bTObLong()
**---------------------------------------------------------------------------
*/
void	UC_bTObLong( UINT8 *pDest, UINT8 *X )
{
	*( pDest + 0 ) = *( X + 0 );
	*( pDest + 1 ) = *( X + 1 );
	*( pDest + 2 ) = *( X + 2 );
	*( pDest + 3 ) = *( X + 3 );
}

/*---------------------------------------------------------------------------
** UC_bTObLongSwap()
**---------------------------------------------------------------------------
*/
void	UC_bTObLongSwap( UINT8 *pDest, UINT8 *X )
{
	*( pDest + 0 ) = *( X + 0 );
	*( pDest + 1 ) = *( X + 1 );
	*( pDest + 2 ) = *( X + 2 );
	*( pDest + 3 ) = *( X + 3 );
}

/*---------------------------------------------------------------------------
** UC_CompareMem()
**---------------------------------------------------------------------------
*/
BOOL8	UC_CompareMem( UINT8 *pDest, UINT8 *pSource, UINT16 n )
{
   	UINT16 	i;

   	for( i = n ; i ; i-- )
   	{
      	if( *pDest++ != *pSource++ )
      	{
         	return( FALSE );
      	}
   	}
   	return( TRUE );
}

/*---------------------------------------------------------------------------
** UC_CompareMemWords()
**---------------------------------------------------------------------------
*/
BOOL8	UC_CompareMemWords( UINT16 *pDest, UINT16 *pSource, UINT16 n )
{
	UINT16 	i;

   	for( i = n ; i ; i-- )
   	{
      	if( *pDest++ != *pSource++ )
      	{
         	return( FALSE );
      	}
   	}
   	return( TRUE );
}

/*---------------------------------------------------------------------------
** UC_ConvLtoADec()
**---------------------------------------------------------------------------
*/
UINT16	UC_ConvLtoADec( UINT8 *pbStr, UINT8 bDat )
{
	UINT8	bSet;
	UINT16	iLen;

	iLen = 0;
	bSet = bDat / 100;
	if( bSet != 0 )
	{
		*( pbStr + iLen ) = bSet + 0x30;
		iLen++;
	}
	bDat %= 100;
	bSet = bDat / 10;
	if( ( bSet != 0 )||( iLen != 0 ) )
	{
		*( pbStr + iLen ) = bSet + 0x30;
		iLen++;
	}
	bDat %= 10;
	*( pbStr + iLen ) = bDat + 0x30;
	iLen++;
	return( iLen );
}

/*---------------------------------------------------------------------------
** UC_ConvertIpStr()
**---------------------------------------------------------------------------
*/
UINT16	UC_ConvertIpStr( UINT8 *pbStr, UINT8 *pbAddr )
{
	UINT16	iLen;
	UINT16	iTotalLen;

	iTotalLen = 0;
	iLen = UC_ConvLtoADec( pbStr, *pbAddr );
	pbStr += iLen;
	*pbStr = '.';
	pbStr++;
	pbAddr++;
	iTotalLen += iLen + 1;
	iLen = UC_ConvLtoADec( pbStr, *pbAddr );
	pbStr += iLen;
	*pbStr = '.';
	pbStr++;
	pbAddr++;
	iTotalLen += iLen + 1;
	iLen = UC_ConvLtoADec( pbStr, *pbAddr );
	pbStr += iLen;
	*pbStr = '.';
	pbStr++;
	pbAddr++;
	iTotalLen += iLen + 1;
	iLen = UC_ConvLtoADec( pbStr, *pbAddr );
	pbStr += iLen;
	*pbStr = 0;
	iTotalLen += iLen;
	return( iTotalLen );
}

