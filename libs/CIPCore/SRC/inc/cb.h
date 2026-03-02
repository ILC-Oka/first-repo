/****************************************************************************
**
** File Name
** ---------
**
** CB.H
**
*****************************************************************************
**
** Description
** -----------
**
** Communication buffer services definitions.
**
** Communications buffers (ComBufs) are a structure with an attached buffer
** that provides a way for headers to be prepended and stripped from a packet
** as it passes through the communications stack without data copies or
** moves.
**
*****************************************************************************
*/
#ifndef CB_H
#define CB_H

/****************************************************************************
**
** Typedefs
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
**
** CB_ComBufType
**
** Combuf control structure definition. It is assumed that the data buffer
** immediately follows this structure.
**
**---------------------------------------------------------------------------
*/
typedef struct CB_ComBufType
{
   	UINT8	*pData;          /* pointer to start of active buffer data    */
   	UINT16 	iReqSize;        /* requested allocation size                 */
   	UINT16 	iBufSize;        /* max size of the buffer (heap block size)  */
   	UINT16 	iDataSize;       /* size of active data in buffer             */
   	UINT8  	bUseCount;       /* use count for shared ComBufs              */
	UINT8  	bPad;            /* make sure things stay word aligned        */
} CB_ComBufType;

/****************************************************************************
**
** Public Services
**
*****************************************************************************
*/
EXTFUNC CB_ComBufType	*CB_NewComBuf				( UINT16 iSize );
EXTFUNC void			CB_DeleteComBuf				( CB_ComBufType *pComBuf );
EXTFUNC void			CB_AttachComBuf				( CB_ComBufType *pComBuf );
EXTFUNC CB_ComBufType 	*CB_TradeForBiggerClear		( CB_ComBufType *pComBuf, UINT16 iNewDataSize );
EXTFUNC CB_ComBufType 	*CB_TradeCheckEmptySize		( CB_ComBufType *pComBuf, UINT16 iReqEmptySize );
EXTFUNC BOOL8			CB_TradeCheckBufferSize		( CB_ComBufType **pCB, UINT16 iBufSize );
EXTFUNC void			CB_WordAlignComBuf			( CB_ComBufType *pComBuf, BOOL8 fMoveData );
EXTFUNC void			CB_DoubleWordAlignComBuf	( CB_ComBufType *pComBuf, BOOL8 fMoveData );

#define CB_DeleteComBufCriti( pComBuf )                 														\
{                                               																\
   	if( --( ( pComBuf )->bUseCount ) == 0 )																		\
   	{																											\
      	GS_FreeCriti( ( pComBuf ) );																			\
   	}																											\
}

#define CB_ClearComBuf( pComBuf )                  																\
{                                               																\
	( pComBuf )->iDataSize = 0;                    																\
	( pComBuf )->pData = (UINT8 *)( pComBuf ) + sizeof( CB_ComBufType ) + ( pComBuf )->iBufSize;				\
}

#define CB_ClearAndExpandComBuf( pComBuf, iSize )       														\
{                                                    															\
	( pComBuf )->iDataSize = ( iSize );                   														\
    ( pComBuf )->pData = (UINT8 *)( pComBuf ) + sizeof( CB_ComBufType ) + ( pComBuf )->iBufSize - ( iSize );	\
}

#define CB_ExpandComBuf( pComBuf, iSize ) 																		\
{                                      																			\
	( pComBuf )->pData     -= ( iSize );    																	\
    ( pComBuf )->iDataSize += ( iSize );    																	\
}

#define CB_GetDataPtrComBuf( pComBuf )		( (void *)( pComBuf )->pData )
#define CB_GetDataSizeComBuf( pComBuf )		( ( pComBuf )->iDataSize )

#define CB_PrependComBuf( pComBuf, pSrc, iSize )       															\
{                                                   															\
	( pComBuf )->iDataSize += ( iSize );                 														\
    ( pComBuf )->pData -= ( iSize );                     														\
    UC_CopyMem( (UINT8 *)( ( pComBuf )->pData ), (UINT8 *)( pSrc ), ( iSize ) );								\
}

#define CB_PrependComBufWord( pComBuf, pSrc, iSize )       														\
{                                                   															\
	( pComBuf )->iDataSize += ( ( iSize ) << 1 );            													\
    ( pComBuf )->pData -= ( ( iSize ) << 1 );                													\
    UC_CopyMemWords( (UINT16 *)( ( pComBuf )->pData ), (UINT16 *)( pSrc ), ( iSize ) );							\
}

#define CB_PreSetComBuf( pComBuf, bDat )       																	\
{                                                   															\
	( pComBuf )->iDataSize += 1;                 																\
    ( pComBuf )->pData -= 1;                     																\
	*( (UINT8 *)( ( pComBuf )->pData ) ) = ( bDat );															\
}

#define CB_PreSetComBufWord( pComBuf, iDat )       																\
{                                                   															\
	( pComBuf )->iDataSize += 2;                 																\
    ( pComBuf )->pData -= 2;                     																\
	*( (UINT16 *)( ( pComBuf )->pData ) ) = ( iDat );															\
}

#define CB_ShrinkComBuf( pComBuf, iSize ) 																		\
{                                      																			\
	( pComBuf )->iDataSize -= ( iSize );    																	\
    ( pComBuf )->pData += ( iSize );        																	\
}

#define CB_StripComBuf( pC, pDest, iSize )         																\
{                                               																\
	UC_CopyMem( (UINT8 *)( pDest ), (UINT8 *)( ( pC )->pData ), ( iSize ) );									\
    (pC)->iDataSize -= (iSize);                  																\
    (pC)->pData += (iSize);                      																\
}

#define CB_ShrinkOffsetComBuf( pComBuf, iOffset, iSize )            											\
{                                                                 												\
	if( ( ( pComBuf )->iDataSize - ( iOffset ) - ( iSize ) ) > 0 )       										\
    {                                                              												\
    	UC_CopyMem( (UINT8 *)( ( pComBuf )->pData + ( iOffset ) ),												\
					(UINT8 *)( ( pComBuf )->pData + ( iOffset ) + ( iSize ) ),									\
                    ( pComBuf )->iDataSize - ( iOffset ) - ( iSize ) );											\
	}                                                              												\
    ( pComBuf )->iDataSize -= ( iSize );                               											\
}

#endif

