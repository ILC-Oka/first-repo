/****************************************************************************
**
** File Name
** ---------
**
** BF.H
**
*****************************************************************************
**
** Description
** -----------
**
** Public interface definitions for the Buffer Fragment mapper.
**
**
*****************************************************************************
*/
/****************************************************************************
**
** (C)	Copyright OMRON Corporation 2001 : All Rights Reserved
**
*****************************************************************************
*/
#ifdef	BF_USE_SERVICE

#ifndef BF_H
#define BF_H

/****************************************************************************
**
** Typedefs
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
**
** BF_InstanceType
**
**---------------------------------------------------------------------------
*/
typedef struct BF_InstanceType
{
	LQ_DOUBLE_LINK_HEADER( BF_InstanceType );

	UINT16	iCurrentIndex;
	BOOL8	fAppLock;
	UINT16	iAppLockIndex;
	UINT16	iOffsetWord;
#ifdef CD_EN_OBJECTS
	UINT16	iTxSeqCount;
#ifndef EN_USE_REAL_UDP
	UINT16	aiLeTxSeqCount[ 2 ];
#endif
#endif
#ifdef CD_GN_OBJECTS
	BOOL8	fTxWait;
	BOOL8	fTxWaitSet;
#endif
	UINT16	*abBuff[ 2 ];
	UINT16	*pTxExchange;
	UINT8	bTransportClass;
}
BF_InstanceType;

/****************************************************************************
**
** Services
**
*****************************************************************************
*/
EXTFUNC void			BF_Init 				( AB_ParamType nParam );
EXTFUNC BF_InstanceType *BF_AllocateInstance	( UINT16 iRefreshWord, UINT16 iHeaderByte, UINT8 bTransportClass, BOOL8 fAppTx );
EXTFUNC void			BF_DeallocateInstance	( BF_InstanceType *pRec );
#ifdef CD_GN_OBJECTS
EXTFUNC BOOL8			BF_GetTxWait			( BF_InstanceType *pRec );
#endif

/*---------------------------------------------------------------------------
**
** ifdef EN_USE_REAL_UDP
**
**---------------------------------------------------------------------------
*/
#ifdef EN_USE_REAL_UDP
#define BF_ConsumeCurrentExg( pRec, pRxBuff, pRetBuff  )																\
{																														\
	if( ( (BF_InstanceType *)pRec )->fAppLock ) 																		\
	{																													\
		( (BF_InstanceType *)pRec )->iCurrentIndex = ( (BF_InstanceType *)pRec )->iAppLockIndex ^ 0x0001;				\
	}																													\
	( pRetBuff ) = (UINT8 *)( ( (BF_InstanceType *)pRec )->abBuff[ ( (BF_InstanceType *)pRec )->iCurrentIndex ] );		\
	( (BF_InstanceType *)pRec )->abBuff[ ( (BF_InstanceType *)pRec )->iCurrentIndex ] = ( pRxBuff );					\
}

#define BF_ProduceCurrentLock( pRec, pRetBuff ) 										   							\
{																													\
	( pRetBuff ) = (UINT8 *)( ( (BF_InstanceType *)pRec )->abBuff[ ( (BF_InstanceType *)pRec )->iCurrentIndex ] );	\
}

#define BF_AppConsumeCurrentGet( x, pRec )																										\
{																																				\
	( (BF_InstanceType *)pRec )->iAppLockIndex = ( (BF_InstanceType *)pRec )->iCurrentIndex;													\
	( (BF_InstanceType *)pRec )->fAppLock = TRUE;																								\
	( x ) = ( &( (BF_InstanceType *)pRec )->abBuff[ ( (BF_InstanceType *)pRec )->iAppLockIndex ][ ( (BF_InstanceType *)pRec )->iOffsetWord ] ); \
}

#define BF_AppConsumeCurrentRelease( pRec ) 		\
{													\
	( (BF_InstanceType *)pRec )->fAppLock = FALSE;	\
}

#define BF_AppProduceCurrentGet( x, pRec )																  \
{																										  \
	( x ) = ( &( (BF_InstanceType *)pRec )->pTxExchange[ ( (BF_InstanceType *)pRec )->iOffsetWord ] );	  \
}

#define BF_AppProduceNonCurrentGet( x, pRec )																										\
{																																					\
	( x ) = ( &( (BF_InstanceType *)pRec )->abBuff[ ( (BF_InstanceType *)pRec )->iCurrentIndex ][ ( (BF_InstanceType *)pRec )->iOffsetWord ] ); 	\
}

#define BF_AppProduceCurrentRelease( pRec ) 																												\
{																																							\
	UINT16	iCurrentIndex;																																	\
	UINT16	*piExg; 																																		\
																																							\
	iCurrentIndex = ( (BF_InstanceType *)pRec )->iCurrentIndex; 																							\
	iCurrentIndex ^= 0x0001;																																\
	piExg = ( (BF_InstanceType *)pRec )->abBuff[ iCurrentIndex ];																							\
	if( *( piExg + EN_TX_WAIT_CHECK_OFFSET_WORD ) == 0 )																									\
	{																																						\
		( (BF_InstanceType *)pRec )->abBuff[ iCurrentIndex ] = ( (BF_InstanceType *)pRec )->pTxExchange;													\
		( (BF_InstanceType *)pRec )->pTxExchange = piExg;																									\
		if( ( (BF_InstanceType *)pRec )->bTransportClass == 1 ) 																							\
		{																																					\
			( (BF_InstanceType *)pRec )->iTxSeqCount++; 																									\
			*( ( (BF_InstanceType *)pRec )->abBuff[ iCurrentIndex ] + EN_C1SEQUENCE_OFFSET_WORD ) = UC_iTOiLe( ( (BF_InstanceType *)pRec )->iTxSeqCount );	\
		}																																					\
		( (BF_InstanceType *)pRec )->iCurrentIndex = iCurrentIndex; 																						\
	}																																						\
}

/*---------------------------------------------------------------------------
**
** ifndef EN_USE_REAL_UDP
**
**---------------------------------------------------------------------------
*/
#else
#define BF_ConsumeCurrentSet( pRec, pabPacket, iRefreshSize )																									\
{																																								\
	if( ( (BF_InstanceType *)pRec )->fAppLock ) 																												\
	{																																							\
		( (BF_InstanceType *)pRec )->iCurrentIndex = ( (BF_InstanceType *)pRec )->iAppLockIndex ^ 0x0001;														\
	}																																							\
	UC_CopyMemWords( ( (BF_InstanceType *)pRec )->abBuff[ ( (BF_InstanceType *)pRec )->iCurrentIndex ], (UINT16 *)( pabPacket ), (UINT32)( iRefreshSize ) );	\
}

#define BF_ProduceCurrentSet( pRec, pabPacket, iRefreshSize )																									\
{																																								\
	UC_CopyMemWords( (UINT16 *)( pabPacket ), ( (BF_InstanceType *)pRec )->abBuff[ ( (BF_InstanceType *)pRec )->iCurrentIndex ], (UINT32)( iRefreshSize ) );	\
/* #ifdef CD_EN_OBJECTS */ \
	*( (UINT16 *)( pabPacket ) - 1 ) = ( (BF_InstanceType *)pRec )->aiLeTxSeqCount[ ( (BF_InstanceType *)pRec )->iCurrentIndex ];								\
/* #endif */ \
}

#define BF_AppConsumeCurrentGet( x, pRec )															\
{																									\
	( (BF_InstanceType *)pRec )->iAppLockIndex = ( (BF_InstanceType *)pRec )->iCurrentIndex;		\
	( (BF_InstanceType *)pRec )->fAppLock = TRUE;													\
	( x ) = ( ( (BF_InstanceType *)pRec )->abBuff[ ( (BF_InstanceType *)pRec )->iAppLockIndex ] );	\
}
#define BF_AppConsumeCurrentRelease( pRec ) 		\
{													\
	( (BF_InstanceType *)pRec )->fAppLock = FALSE;	\
}

#define BF_AppProduceCurrentGet( x, pRec )																	\
{																											\
	( x ) = ( ( (BF_InstanceType *)pRec )->abBuff[ ( (BF_InstanceType *)pRec )->iCurrentIndex ^ 0x0001 ] ); \
}

#define BF_AppProduceNonCurrentGet( x, pRec )																										\
{																																					\
	( x ) = ( &( (BF_InstanceType *)pRec )->abBuff[ ( (BF_InstanceType *)pRec )->iCurrentIndex ][ ( (BF_InstanceType *)pRec )->iOffsetWord ] ); 	\
}

#define BF_AppProduceCurrentRelease( pRec ) 																				\
{																															\
	UINT16	iCurrentIndex;																									\
																															\
	iCurrentIndex = ( (BF_InstanceType *)pRec )->iCurrentIndex; 															\
	iCurrentIndex ^= 0x0001;																								\
/* #ifdef CD_EN_OBJECTS */	 \
	if( ( (BF_InstanceType *)pRec )->bTransportClass == 1 ) 																\
	{																														\
		( (BF_InstanceType *)pRec )->iTxSeqCount++; 																		\
		( (BF_InstanceType *)pRec )->aiLeTxSeqCount[ iCurrentIndex ] = UC_iTOiLe( ( (BF_InstanceType *)pRec )->iTxSeqCount );	\
	}																														\
/* #endif */				  \
	( (BF_InstanceType *)pRec )->iCurrentIndex = iCurrentIndex; 															\
}
#endif

#endif
#endif

