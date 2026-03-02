/****************************************************************************
**
** File Name
** ---------
**
** CI_UTIL.C
**
*****************************************************************************
**
** Description
** -----------
**
** ControlNet International General Utilities.
**
** This source module contains a collection of ControlNet related utilities
** that are primarily involved with message parsing.
**
*****************************************************************************
*/
/****************************************************************************
**
** (C)	Copyright OMRON Corporation 2001 : All Rights Reserved
**
*****************************************************************************
*/
#include "CiComm.h"

#include "ab.h" 		/* basic services API public interfaces 		   */
#include "gs.h" 		/* general services public interfaces			   */
#include "cb.h" 		/* communication buffers public interfaces		   */
#ifdef	TN_USE_SERVICE
#include "tn.h" 		/* Tag name server Object public interfaces 	   */
#endif
#include "ci.h" 		/* General ControlNet definitions				   */
#include "cd.h" 		/* communications device public interfaces		   */

/****************************************************************************
**
** Public Services
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
** CI_SearchMacPortKey()
**---------------------------------------------------------------------------
*/
NaStatusType	CI_SearchMacPortKey( UINT16 *piPort, UINT32 *plMacId, CI_KeyType *psKey, INT16 iPathSize, UINT8 *pbPath )
{
	UINT8			bSegment;
	UINT16			iSegSize;
	CI_LeKeyType	*psLeKey;
	UINT8			bAddressSize;
	UINT8			*pbMacBuff;
	BOOL8			fPortSet;
	NaStatusType	eNaStatus;

	fPortSet = FALSE;
	while( iPathSize > 0 )
	{
		if( ( bSegment = *pbPath ) == 0x61 )
		{
			bSegment = 0x91;
		}
		if( ( bSegment & CI_SEGMENT_TYPE_MASK ) == CI_PATH_SEGMENT )
		{
			if( ( bSegment & CI_PATH_SEG_SIZE_MASK ) == CI_PATH_SEG_N_BIT )
			{
				if( !fPortSet )
				{
					*piPort = ( UINT16 )( bSegment & CI_PATH_SEG_PORT_MASK );
					bAddressSize = *( pbPath + 1 );
					if( ( pbMacBuff = GS_Malloc( bAddressSize + 1 ) ) == NULL )
					{
						return( CD_MACID_INVALID );
					}
					UC_CopyMem( pbMacBuff, pbPath + 2, (UINT16)bAddressSize );
					*( pbMacBuff + bAddressSize ) = 0x00;
					if( ( eNaStatus = CD_ConvFlexAddress( plMacId, *piPort, (INT8 *)pbMacBuff ) ) == NA_SUCCESS )
					{
						GS_Free( pbMacBuff );
					}
					else
					{
						GS_Free( pbMacBuff );
						return( eNaStatus );
					}
					fPortSet = TRUE;
				}
				iSegSize = ( ( *( pbPath + 1 ) + 1 ) >> 1 ) + 1;
			}
			else
			{
				if( !fPortSet )
				{
					*piPort		= ( UINT16 )( bSegment & CI_PATH_SEG_PORT_MASK );
					*plMacId	= ( UINT32 )( *( pbPath + 1 ) );
					fPortSet = TRUE;
				}
				iSegSize = 1;
			}
		}
		else if( ( bSegment & CI_SEGMENT_TYPE_MASK ) == CI_NETWORK_SEGMENT )
		{
			if( ( bSegment & CI_NETWORK_SEG_FORMAT_MASK ) == CI_NETWORK_SEG_1_BYTE )
			{
				iSegSize = 1;
			}
			else
			{
				iSegSize = ( UINT16 )( *( pbPath + 1 ) ) + 1;
			}
		}
		else
		{
			switch( bSegment )
			{
				case CI_LOGICAL_SEGMENT + CI_LOGICAL_SEG_CLASS + CI_LOGICAL_SEG_8_BIT:
				case CI_LOGICAL_SEGMENT + CI_LOGICAL_SEG_INSTANCE + CI_LOGICAL_SEG_8_BIT:
				case CI_LOGICAL_SEGMENT + CI_LOGICAL_SEG_CON_POINT + CI_LOGICAL_SEG_8_BIT:
					/*
					** 8 bit class segment.
					*/
					iSegSize = 1;
					break;

				case CI_LOGICAL_SEGMENT + CI_LOGICAL_SEG_CLASS + CI_LOGICAL_SEG_16_BIT:
				case CI_LOGICAL_SEGMENT + CI_LOGICAL_SEG_INSTANCE + CI_LOGICAL_SEG_16_BIT:
				case CI_LOGICAL_SEGMENT + CI_LOGICAL_SEG_CON_POINT + CI_LOGICAL_SEG_16_BIT:
					/*
					** 16 bit class segment.
					*/
					iSegSize = 2;
					break;

				case CI_DATA_SEGMENT + CI_DATA_SEG_SYMBOL:
					/*
					** ANSI Extended Symbol segment.
					*/
					iSegSize = ( ( *( pbPath + 1 ) + 1 ) >> 1 ) + 1;
					break;

				case CI_DATA_SEGMENT:
					/*
					** Data segment.
					*/
					iSegSize = *( pbPath + 1 ) + 1;
					break;

				case CI_LOGICAL_SEGMENT + CI_LOGICAL_SEG_KEY:
					/*
					** Electronic key segment.
					** Parse out and convert the details.
					*/
					psLeKey = (void*)( pbPath + 2 );
					psKey->iVendorId	   = UC_iTOiLe( psLeKey->iLeVendorId );
					psKey->iProductType    = UC_iTOiLe( psLeKey->iLeProductType );
					psKey->iProductCode    = UC_iTOiLe( psLeKey->iLeProductCode );
					psKey->fUpdatesAllowed = psLeKey->bMajorRevision & CI_KEY_UPDATES_OK_MASK;
					psKey->bMajorRevision  = psLeKey->bMajorRevision & CI_KEY_MAJOR_REV_MASK;
					psKey->bMinorRevision  = psLeKey->bMinorRevision;
					if( !fPortSet )
					{
						return( CD_PORTID_INVALID );
					}
					return( NA_SUCCESS );

				default:
					/*
					** Unknown segment. Force a bail out with an error.
					*/
					if( !fPortSet )
					{
						return( CD_PORTID_INVALID );
					}
					return( NA_SUCCESS );
			}
		}
		/*
		** Bump the parsing pointer and remaining size counter.
		*/
		pbPath		+= iSegSize << 1;
		iPathSize	-= (INT16)iSegSize;
	}
	if( !fPortSet )
	{
		return( CD_PORTID_INVALID );
	}
	return( NA_SUCCESS );
}

/*---------------------------------------------------------------------------
** CI_SearchSegment()
**---------------------------------------------------------------------------
*/
UINT8	*CI_SearchSegment( UINT8 bSegType, UINT8 bSegForm, UINT8 bSegMask, UINT8 *pbPath, INT16 iPathSize )
{
	UINT8	bSegment;
	UINT16	iSegSize;

	while( iPathSize > 0 )
	{
		if( ( bSegment = *pbPath ) == 0x61 )
		{
			bSegment = 0x91;
		}
		if( ( bSegment & bSegMask ) == ( bSegType | bSegForm ) )
		{
			return( pbPath );
		}
		switch( bSegment & CI_SEGMENT_TYPE_MASK )
		{
			case CI_PATH_SEGMENT:
 			   	if( ( bSegment & CI_PATH_SEG_SIZE_MASK ) == CI_PATH_SEG_N_BIT )
			   	{
					iSegSize = ( ( *( pbPath + 1 ) + 1 ) >> 1 ) + 1;
				}
				else
				{
					iSegSize = 1;
				}
				break;

			case CI_LOGICAL_SEGMENT:
				switch( bSegment )
				{
					case CI_LOGICAL_SEGMENT + CI_LOGICAL_SEG_CLASS + CI_LOGICAL_SEG_8_BIT:
					case CI_LOGICAL_SEGMENT + CI_LOGICAL_SEG_INSTANCE + CI_LOGICAL_SEG_8_BIT:
					case CI_LOGICAL_SEGMENT + CI_LOGICAL_SEG_CON_POINT + CI_LOGICAL_SEG_8_BIT:
						iSegSize = 1;
						break;

					case CI_LOGICAL_SEGMENT + CI_LOGICAL_SEG_CLASS + CI_LOGICAL_SEG_16_BIT:
					case CI_LOGICAL_SEGMENT + CI_LOGICAL_SEG_INSTANCE + CI_LOGICAL_SEG_16_BIT:
					case CI_LOGICAL_SEGMENT + CI_LOGICAL_SEG_CON_POINT + CI_LOGICAL_SEG_16_BIT:
						iSegSize = 2;
						break;

					case CI_LOGICAL_SEGMENT + CI_LOGICAL_SEG_KEY:
						iSegSize = *( pbPath + 1 ) + 1;
						break;

					default:
				   		return( NULL );
				}
				break;

			case CI_NETWORK_SEGMENT:
				if( ( bSegment & CI_NETWORK_SEG_FORMAT_MASK ) == CI_NETWORK_SEG_1_BYTE )
				{
					iSegSize = 1;
				}
				else
				{
					iSegSize = ( UINT16 )( *( pbPath + 1 ) ) + 1;
				}
				break;

			case CI_DATA_SEGMENT:
				if( ( bSegment & CI_DATA_SEG_TYPE_MASK ) == CI_DATA_SEG_SYMBOL )
				{
					iSegSize = ( ( *( pbPath + 1 ) + 1 ) >> 1 ) + 1;
				}
				else
				{
					iSegSize = *( pbPath + 1 ) + 1;
				}
				break;

			default:
		   		return( NULL );
		}
		pbPath		+= iSegSize << 1;
		iPathSize	-= (INT16)iSegSize;
	}
	return( NULL );
}

/*---------------------------------------------------------------------------
** CI_CountSegment()
**---------------------------------------------------------------------------
*/
UINT16	CI_CountSegment( UINT8 bSegType, UINT8 bSegForm, UINT8 bSegMask, UINT8 *pbPath, INT16 iPathSize )
{
	UINT8	bSegment;
	UINT16	iSegSize;
	UINT16	iSegCount;

	iSegCount = 0;
	while( iPathSize > 0 )
	{
		if( ( bSegment = *pbPath ) == 0x61 )
		{
			bSegment = 0x91;
		}
		if( ( bSegment & bSegMask ) == ( bSegType | bSegForm ) )
		{
			iSegCount++;
		}
		switch( bSegment & CI_SEGMENT_TYPE_MASK )
		{
			case CI_PATH_SEGMENT:
 			   	if( ( bSegment & CI_PATH_SEG_SIZE_MASK ) == CI_PATH_SEG_N_BIT )
			   	{
					iSegSize = ( ( *( pbPath + 1 ) + 1 ) >> 1 ) + 1;
				}
				else
				{
					iSegSize = 1;
				}
				break;

			case CI_LOGICAL_SEGMENT:
				switch( bSegment )
				{
					case CI_LOGICAL_SEGMENT + CI_LOGICAL_SEG_CLASS + CI_LOGICAL_SEG_8_BIT:
					case CI_LOGICAL_SEGMENT + CI_LOGICAL_SEG_INSTANCE + CI_LOGICAL_SEG_8_BIT:
					case CI_LOGICAL_SEGMENT + CI_LOGICAL_SEG_CON_POINT + CI_LOGICAL_SEG_8_BIT:
						iSegSize = 1;
						break;

					case CI_LOGICAL_SEGMENT + CI_LOGICAL_SEG_CLASS + CI_LOGICAL_SEG_16_BIT:
					case CI_LOGICAL_SEGMENT + CI_LOGICAL_SEG_INSTANCE + CI_LOGICAL_SEG_16_BIT:
					case CI_LOGICAL_SEGMENT + CI_LOGICAL_SEG_CON_POINT + CI_LOGICAL_SEG_16_BIT:
						iSegSize = 2;
						break;

					case CI_LOGICAL_SEGMENT + CI_LOGICAL_SEG_KEY:
						iSegSize = *( pbPath + 1 ) + 1;
						break;

					default:
				   		return( iSegCount );
				}
				break;

			case CI_NETWORK_SEGMENT:
				if( ( bSegment & CI_NETWORK_SEG_FORMAT_MASK ) == CI_NETWORK_SEG_1_BYTE )
				{
					iSegSize = 1;
				}
				else
				{
					iSegSize = ( UINT16 )( *( pbPath + 1 ) ) + 1;
				}
				break;

			case CI_DATA_SEGMENT:
				if( ( bSegment & CI_DATA_SEG_TYPE_MASK ) == CI_DATA_SEG_SYMBOL )
				{
					iSegSize = ( ( *( pbPath + 1 ) + 1 ) >> 1 ) + 1;
				}
				else
				{
					iSegSize = *( pbPath + 1 ) + 1;
				}
				break;

			default:
		   		return( iSegCount );
		}
		pbPath		+= iSegSize << 1;
		iPathSize	-= (INT16)iSegSize;
	}
	return( iSegCount );
}

/*---------------------------------------------------------------------------
** CI_BridgeCountCalc()
**---------------------------------------------------------------------------
*/
UINT16	CI_BridgeCountCalc( UINT16 iPathSize, UINT8 *pbPath )
{
	UINT16	iBridgeCount;
	UINT16	iSegSize;

	iBridgeCount = 0;
	while( iPathSize != 0 )
	{
		if( ( *pbPath & CI_SEGMENT_TYPE_MASK ) == CI_NETWORK_SEGMENT )
		{
			if( ( *pbPath & CI_NETWORK_SEG_FORMAT_MASK ) == CI_NETWORK_SEG_1_BYTE )
			{
				iSegSize = 2;
			}
			else
			{
				iSegSize = ( ( UINT16 )( *( pbPath + 1 ) ) << 1 ) + 2;
			}
		}
		else if( ( *pbPath & CI_SEGMENT_TYPE_MASK ) == CI_PATH_SEGMENT )
		{
			if( ( *pbPath & CI_PATH_SEG_SIZE_MASK ) == CI_PATH_SEG_8_BIT )
			{
				iSegSize = 2;
			}
			else
			{
				if( ( iSegSize = ( UINT16 )( *( pbPath + 1 ) ) ) == 0 )
				{
					return( iBridgeCount );
				}
				iSegSize = ( iSegSize & 1 ) ? iSegSize + 1 + 2 : iSegSize + 2;
			}
			iBridgeCount++;
		}
		else
		{
			return( iBridgeCount );
		}
		pbPath += iSegSize;
		iPathSize = ( iPathSize < iSegSize ) ? 0 : iPathSize - iSegSize;
	}
	return( iBridgeCount );
}

/*---------------------------------------------------------------------------
** CI_ParseElectronicKey()
**---------------------------------------------------------------------------
*/
UINT8 CI_ParseElectronicKey( CB_ComBufType *pCombuf, CI_KeyType *psKey, BOOL8 *pIsFound )
{
	UINT8	bSizeOfWord;
	UINT8	bSizeStartOfWord;
	UINT8	bStatus;
	UINT8	bSegment;
	UINT8   bKeyFormat;
	UINT8	*pIOI;
	UINT8	*pIOIStart;
	CI_LeKeyType	*psLeKey;

	*pIsFound = FALSE;

	if( CB_GetDataSizeComBuf( pCombuf ) < 2 )
	{
		return( CI_GRC_BAD_PATH_SIZE );
	}
	pIOIStart = pIOI = (UINT8 *)( CB_GetDataPtrComBuf( pCombuf ) ) + 1;
	/*
	** Grab the IOI/path size (in words).
	*/
	bSizeStartOfWord = bSizeOfWord = *pIOI;
	pIOI++;
	/*
	** Quick sanity check for an oversized IOI.
	*/
	if( ( bSizeOfWord << 1 ) > ( CB_GetDataSizeComBuf( pCombuf ) - 2 ) )
	{
		return( CI_GRC_BAD_PATH_SIZE );
	}
	/*
	** Set up the default values.
	** Look for a class and an instance segment or one attribute.
	** A class without an instance is also valid, so ignore a zero size error status from parsing the instance.
	*/
	bStatus = CI_GRC_SUCCESS;

	/* Check if the request path exists */
	if( bSizeOfWord > 0 )
	{
		bSegment = *pIOI;
		if( ( ( bSegment & CI_SEGMENT_TYPE_MASK ) == CI_LOGICAL_SEGMENT ) && ( ( bSegment & CI_LOGICAL_SEG_TYPE_MASK ) == CI_LOGICAL_SEG_KEY ) )
		{	// Electronic Key 
			bKeyFormat =  *( pIOI + 1 );
			switch( bKeyFormat )
			{
			case CI_LOGICAL_SEG_KEY_FORMAT_KEY:
				if( bSizeOfWord < 5 )
				{
					bStatus = CI_GRC_BAD_PATH_SIZE;
				}
				else
				{
					psLeKey = (void*)( pIOI + 2 );
					psKey->iVendorId       = UC_iTOiLe( psLeKey->iLeVendorId );
					psKey->iProductType    = UC_iTOiLe( psLeKey->iLeProductType );
					psKey->iProductCode    = UC_iTOiLe( psLeKey->iLeProductCode );
					psKey->fUpdatesAllowed = psLeKey->bMajorRevision & CI_KEY_UPDATES_OK_MASK;
					psKey->bMajorRevision  = psLeKey->bMajorRevision & CI_KEY_MAJOR_REV_MASK;
					psKey->bMinorRevision  = psLeKey->bMinorRevision;
					pIOI        += 10;
					bSizeOfWord -= 5;
					*pIsFound = TRUE;
				}
				break;
			case CI_LOGICAL_SEG_KEY_FORMAT_SERIAL:
			default:
				bStatus = CI_GRC_BAD_PATH;
				break;
			}
		}
	}
	else
	{
		/* Request path not exists */
		bStatus = CI_GRC_BAD_PATH_SIZE;
	}

	/*
	** Parsing the IOI/path from the head of the packet.
	** Shrink the combuf by the parsed amount & put in the remaining size.
	*/
	CB_ShrinkComBuf( pCombuf, ( bSizeStartOfWord - bSizeOfWord ) << 1 );
	*--pIOI = bSizeOfWord;
	/*
	** Retain the service code when parsing an IOI.
	*/
	*--pIOI = *--pIOIStart;

	return bStatus;
}

/*--------------------------------------------------------------------------
** CI_ParseLogicalSeg()
**---------------------------------------------------------------------------
*/
BOOL8	CI_ParseLogicalSeg( UINT8 **ppIOI, UINT8 *pbSize, UINT8 bSegType, UINT16 *pData, UINT8 *bStatus )
{
	UINT8	bSegment;

	if( *pbSize > 0 )
	{
		bSegment = **ppIOI;
		if( ( ( bSegment & CI_SEGMENT_TYPE_MASK ) == CI_LOGICAL_SEGMENT ) && ( ( bSegment & CI_LOGICAL_SEG_TYPE_MASK ) == bSegType ) )
		{
			switch( bSegment & CI_LOGICAL_SEG_FORMAT_MASK )
			{
				case  CI_LOGICAL_SEG_8_BIT:
					*ppIOI	+= 1;
					*pData	 = *( (UINT8 *)( *ppIOI ) );
					*ppIOI	+= 1;
					*pbSize -= 1;
					*bStatus = CI_GRC_SUCCESS;
					break;

				case  CI_LOGICAL_SEG_16_BIT:
					if( *pbSize < 2 )
					{
						*bStatus = CI_GRC_BAD_PATH_SIZE;
					}
					else
					{
						*ppIOI	+= 2;
						*pData	 = UC_iTOiLe( *( (UINT16 *)( *ppIOI ) ) );
						*ppIOI	+= 2;
						*pbSize -= 2;
						*bStatus = CI_GRC_SUCCESS;
					}
					break;

				default:
					*bStatus = CI_GRC_BAD_PATH;
					break;
			}
			return( TRUE );
		}
		*bStatus = CI_GRC_BAD_PATH;
		return( TRUE );
	}
	return( FALSE );
}

/*--------------------------------------------------------------------------
** CI_ParseDataSeg()
**---------------------------------------------------------------------------
*/
BOOL8	CI_ParseDataSeg( UINT8 **ppIOI, UINT8 *pbSize, UINT8 bSegType, UINT8 *pbDataSize, UINT8 **ppData, UINT8 *bStatus )
{
	UINT8	bSegment;
	UINT16	iSymSize;

	if( *pbSize > 0 )
	{
		bSegment = **ppIOI;
		if( bSegment == 0x61 )
		{
			bSegment = 0x91;
		}
		if( ( ( bSegment & CI_SEGMENT_TYPE_MASK ) == CI_DATA_SEGMENT ) && ( ( bSegment & CI_DATA_SEG_TYPE_MASK ) == bSegType ) )
		{
			if( ( bSegment & CI_DATA_SEG_TYPE_MASK ) == CI_DATA_SEG_SYMBOL )
			{
				iSymSize = (UINT16)( *( (UINT8 *)( *ppIOI ) + 1 ) );
				if( ( ( *pbSize - 1 ) == 0 )||( ( *pbSize - 1 ) < ( ( iSymSize + 1 ) >> 1 ) ) )
				{
					*bStatus = CI_GRC_BAD_PATH_SIZE;
				}
				else
				{
					*pbDataSize = (UINT8)iSymSize;
					*ppData = (UINT8 *)( *ppIOI ) + 2;
					if( iSymSize & 0x0001 )
					{
						iSymSize++;
					}
					*ppIOI	+= ( 2 + iSymSize );
					*pbSize -= ( 1 + ( iSymSize >> 1 ) );
					*bStatus = CI_GRC_SUCCESS;
				}
				return( TRUE );
			}
		}
	}
	return( FALSE );
}

/*---------------------------------------------------------------------------
** CI_ParseIoi()
**---------------------------------------------------------------------------
*/
UINT8	CI_ParseIoi( CB_ComBufType *pCombuf, UINT16 *pClass, UINT16 *pInstAttr )
{
	UINT8	bSize;
	UINT8	bSizeStart;
	UINT8	bStatus;
	UINT8	*pIOI;
	UINT8	*pIOIStart;
	UINT8	bDataSize;
	UINT8	*pData;
#ifdef	TN_USE_SERVICE
	UINT16	iTnInst;
#endif

	if( CB_GetDataSizeComBuf( pCombuf ) < 2 )
	{
		return( CI_GRC_BAD_PATH_SIZE );
	}
	pIOIStart = pIOI = (UINT8 *)( CB_GetDataPtrComBuf( pCombuf ) ) + 1;
	/*
	** Grab the IOI/path size (in words).
	*/
	bSizeStart = bSize = *pIOI;
	pIOI++;
	/*
	** Quick sanity check for an oversized IOI.
	*/
	if( ( bSize << 1 ) > ( CB_GetDataSizeComBuf( pCombuf ) - 2 ) )
	{
		return( CI_GRC_BAD_PATH_SIZE );
	}
	/*
	** Set up the default values.
	** Look for a class and an instance segment or one attribute.
	** A class without an instance is also valid, so ignore a zero size error status from parsing the instance.
	*/
	bStatus = CI_GRC_SUCCESS;

	if( pClass != NULL )
	{
		if( CI_ParseDataSeg( &pIOI, &bSize, CI_DATA_SEG_SYMBOL, &bDataSize, &pData, &bStatus ) )
		{
			if( bStatus != CI_GRC_SUCCESS )
			{
				return( bStatus );
			}
#ifdef	TN_USE_SERVICE
			if( ( bStatus = TN_IoiGetByName( ( UINT16 )bDataSize, pData, pClass, pInstAttr, &iTnInst ) ) != CI_GRC_SUCCESS )
			{
				return( bStatus );
			}
#else
			return( CI_GRC_BAD_PATH );
#endif
		}
		else
		{
			if( CI_ParseLogicalSeg( &pIOI, &bSize, CI_LOGICAL_SEG_CLASS, pClass, &bStatus ) )
			{
				if( bStatus != CI_GRC_SUCCESS )
				{
					return( bStatus );
				}
			}
			else
			{
				return( CI_GRC_BAD_PATH_SIZE );
			}
			if( CI_ParseLogicalSeg( &pIOI, &bSize, CI_LOGICAL_SEG_INSTANCE, pInstAttr, &bStatus ) )
			{
				if( bStatus != CI_GRC_SUCCESS )
				{
					return( bStatus );
				}
			}
			else
			{
				return( CI_GRC_BAD_PATH_SIZE );
			}
		}
	}
	else
	{
		if( CI_ParseLogicalSeg( &pIOI, &bSize, CI_LOGICAL_SEG_ATTRIBUTE, pInstAttr, &bStatus ) )
		{
			if( bStatus != CI_GRC_SUCCESS )
			{
				return( bStatus );
			}
		}
		else
		{
			return( CI_GRC_BAD_PATH_SIZE );
		}
	}
	/*
	** Parsing the IOI/path from the head of the packet.
	** Shrink the combuf by the parsed amount & put in the remaining size.
	*/
	CB_ShrinkComBuf( pCombuf, ( bSizeStart - bSize ) << 1 );
	*--pIOI = bSize;
	/*
	** Retain the service code when parsing an IOI.
	*/
	*--pIOI = *--pIOIStart;
	return( bStatus );
}

/*---------------------------------------------------------------------------
** CI_PrependReplyHeader()
**---------------------------------------------------------------------------
*/
void CI_PrependReplyHeader( CB_ComBufType *pCombuf, UINT8 bRequestCode, UINT8 bGenStatus )
{
	CI_GoodReplyHeaderType *pHeader;

	CB_ExpandComBuf( pCombuf, sizeof( CI_GoodReplyHeaderType ) );
	pHeader = CB_GetDataPtrComBuf( pCombuf );
	pHeader->bService		 = bRequestCode | CI_SC_REPLY_MASK;
	pHeader->bIoiSize		 = 0;
	pHeader->bGenStatus 	 = bGenStatus;
	pHeader->bObjStatusSize  = 0;
}

/*---------------------------------------------------------------------------
** CI_PrependReplyHeaderExt()
**---------------------------------------------------------------------------
*/
void	CI_PrependReplyHeaderExt( CB_ComBufType *pCombuf, UINT8 bRequestCode, UINT8 bGenStatus, UINT16 iObjStatus )
{
	CI_LeBadReplyHeaderType *pHeader;
	UINT8					bObjStatusLen;

	bObjStatusLen = ( iObjStatus == 0 ) ? 0 : 1;
	CB_ExpandComBuf( pCombuf, ( sizeof( CI_GoodReplyHeaderType ) + ( bObjStatusLen << 1 ) ) );
	pHeader = CB_GetDataPtrComBuf( pCombuf );
	pHeader->bService		 = bRequestCode | CI_SC_REPLY_MASK;
	pHeader->bIoiSize		 = 0;
	pHeader->bGenStatus 	 = bGenStatus;
	pHeader->bObjStatusSize  = bObjStatusLen;
	if( bObjStatusLen )
	{
		pHeader->iLeObjStatus = UC_iTOiLe( iObjStatus );
	}
}

/*---------------------------------------------------------------------------
** CI_PrependReplyHeaderAdd()
**---------------------------------------------------------------------------
*/
void	CI_PrependReplyHeaderAdd( CB_ComBufType *pCombuf, UINT8 bRequestCode, UINT8 bGenStatus, UINT8 iAddStatusSize, UINT16 *pAddStatus )
{
	CI_LeBadReplyHeaderAddType	*pHeader;
	LeUINT16					*pLeObjStatus;
	UINT16						i;

	CB_ExpandComBuf( pCombuf, ( sizeof( CI_GoodReplyHeaderType ) + ( iAddStatusSize << 1 ) ) );
	pHeader = CB_GetDataPtrComBuf( pCombuf );
	pHeader->bService		 = bRequestCode | CI_SC_REPLY_MASK;
	pHeader->bIoiSize		 = 0;
	pHeader->bGenStatus 	 = bGenStatus;
	pHeader->bObjStatusSize  = iAddStatusSize;

	pLeObjStatus = ( LeUINT16 * )( pHeader + 1 );
	for( i = 0 ; i < iAddStatusSize ; i++ )
	{
		if ( i >= CI_ERC_MAX_RESPONSE_SIZE ) {
			break;
		}
		*( pLeObjStatus + i ) = UC_iTOiLe( *pAddStatus );
		pAddStatus++;
	}
}

/*---------------------------------------------------------------------------
** CI_DevPrependReplyHeaderExt()
**---------------------------------------------------------------------------
*/
void	CI_DevPrependReplyHeaderExt( CB_ComBufType *pCombuf, UINT8 bRequestCode, UINT8 bGenStatus, UINT16 iObjStatus, UINT16 iLeTransId )
{
	CI_LeDevBadReplyHeaderType	*pHeader;
	UINT8						bObjStatusLen;

	bObjStatusLen = ( iObjStatus == 0 ) ? 0 : 1;
	CB_ExpandComBuf( pCombuf, ( sizeof( CI_DevUsGoodReplyHeaderType ) + ( bObjStatusLen << 1 ) ) );
	pHeader = CB_GetDataPtrComBuf( pCombuf );
	pHeader->bService		 = bRequestCode | CI_SC_REPLY_MASK;
	pHeader->iTransId[ 0 ]	 = ( UINT8 )( ( iLeTransId >> 8 ) & 0x00FF );
	pHeader->iTransId[ 1 ]	 = ( UINT8 )( iLeTransId & 0x00FF );
	pHeader->bGenStatus 	 = bGenStatus;
	pHeader->bObjStatusSize  = bObjStatusLen;
	if( bObjStatusLen )
	{
		pHeader->iLeObjStatus[ 0 ]	 = ( UINT8 )( iObjStatus & 0x00FF );
		pHeader->iLeObjStatus[ 1 ]	 = ( UINT8 )( ( iObjStatus >> 8 ) & 0x00FF );
	}
}

/*---------------------------------------------------------------------------
** CI_PhyMacToNetworkId()
**---------------------------------------------------------------------------
*/
UINT16	CI_PhyMacToNetworkId( UINT8 bPort, UINT32 lMac, UINT8 *pbNetworkId )
{
	UINT16	iRetByteSize;
	UINT8	*p;

	if( ( UINT16 )bPort > CD_LAST_PORT )
	{
		return( 0 );
	}
	switch( CD_p[ bPort ].iPortType )
	{
		case CD_ETHERNET_TYPE:
			p = (UINT8 *)&lMac;
			iRetByteSize = UC_ConvertIpStr( pbNetworkId + 2, p );
			*( pbNetworkId + 1 ) = (UINT8)iRetByteSize;
			if( iRetByteSize & 0x0001 )
			{
				*( pbNetworkId + 2 + iRetByteSize ) = 0x00;
				iRetByteSize++;
			}
			*pbNetworkId = bPort | CI_PATH_SEG_N_BIT;
			iRetByteSize += 2;
			return( iRetByteSize );

		case CD_PC21BUS_TYPE:
		case CD_CONTROLNET_TYPE:
		case CD_SERIAL_USB_TYPE:
		case CD_SERIAL_232_TYPE:
		case CD_DEVICENET_TYPE:
			*pbNetworkId			= bPort;
			*( pbNetworkId + 1 )	= ( UINT8 )lMac;
			return( 2 );
	}
	return( 0 );
}

