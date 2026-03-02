/****************************************************************************
**
** File Name
** ---------
**
** BF_UTIL.C
**
*****************************************************************************
**
** Description
** -----------
**
** Application Buffer Fragment Mapper.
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

#ifdef	BF_USE_SERVICE

#include "ab.h" 		/* basic services API public interfaces 		   */
#include "gs.h" 		/* General Services 							   */
#include "cb.h" 		/* ComBuf support								   */
#include "ci.h" 		/* General ControlNet definitions				   */
#include "cd.h" 		/* Communications device public interfaces		   */
#include "bf.h" 		/* Buffer fragment mapper interface 			   */

#include "bf_util.h"	/* Buffer fragment mapper private interfaces	   */

#ifdef EN_USE_CLASS_1
/* #include "eusvc.h" */
#endif

/****************************************************************************
**
** Private Globals
**
*****************************************************************************
*/
BF_InstanceType *bf_pFreeInstanceRecs;
BF_InstanceType bf_Instance[ BF_MAX_INSTANCE ];
#ifndef EN_USE_REAL_UDP
UINT16			bf_abDataBuff[ BF_MAX_INSTANCE << 1 ][ CD_MAX_SCHEDULED_DATA_SIZE >> 1 ];
#endif

/****************************************************************************
**
** Public Services
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
** BF_Init()
**---------------------------------------------------------------------------
*/
void	BF_Init( AB_ParamType nParam )
{
	UINT16	i, j;

	switch( nParam )
	{
		case AB_CREATE_RESOURCE:
			break;

		case AB_INIT_RESOURCE:
			bf_pFreeInstanceRecs = NULL;
			j = 0;
			for( i = 0 ; i < BF_MAX_INSTANCE ; i++ )
			{
#ifndef EN_USE_REAL_UDP
				bf_Instance[ i ].abBuff[ 0 ] = &bf_abDataBuff[ j++ ][ 0 ];
				bf_Instance[ i ].abBuff[ 1 ] = &bf_abDataBuff[ j++ ][ 0 ];
#else
				bf_Instance[ i ].abBuff[ 0 ] = NULL;
				bf_Instance[ i ].abBuff[ 1 ] = NULL;
				bf_Instance[ i ].pTxExchange = NULL;
#endif
				bf_Instance[ i ].pNext	= bf_pFreeInstanceRecs;
				bf_pFreeInstanceRecs	= &bf_Instance[ i ];
			}
			break;

		case AB_START_TASK:
			break;
	}
}

/*---------------------------------------------------------------------------
** BF_AllocateInstance()
**---------------------------------------------------------------------------
*/
BF_InstanceType *BF_AllocateInstance( UINT16 iRefreshWord, UINT16 iHeaderByte, UINT8 bTransportClass, BOOL8 fAppTx )
{
	BF_InstanceType *pRec;

	if( ( pRec = bf_pFreeInstanceRecs ) == NULL )
	{
		return( NULL );
	}
#ifdef EN_USE_REAL_UDP
	if( ( pRec->abBuff[ 0 ] = (UINT16 *)ETN_NewShaBuf() ) == NULL )
	{
		return( NULL );
	}
	if( ( pRec->abBuff[ 1 ] = (UINT16 *)ETN_NewShaBuf() ) == NULL )
	{
		ETN_DeleteShaBuf( (void *)pRec->abBuff[ 0 ] );
		return( NULL );
	}
	if( fAppTx )
	{
		if( ( pRec->pTxExchange = (UINT16 *)ETN_NewShaBuf() ) == NULL )
		{
			ETN_DeleteShaBuf( (void *)pRec->abBuff[ 0 ] );
			ETN_DeleteShaBuf( (void *)pRec->abBuff[ 1 ] );
			return( NULL );
		}
	}
	else
	{
		pRec->pTxExchange = NULL;
	}
	if( bTransportClass == 1 )
	{
		pRec->iOffsetWord = ( EN_REAL_HEADER_BYTE + iHeaderByte ) >> 1;
	}
	else
	{
		pRec->iOffsetWord = ( ( EN_REAL_HEADER_BYTE - 2 ) + iHeaderByte ) >> 1;
	}
	UC_SetMemWords( &pRec->abBuff[ 0 ][ pRec->iOffsetWord ], 0, iRefreshWord );
	UC_SetMemWords( &pRec->abBuff[ 1 ][ pRec->iOffsetWord ], 0, iRefreshWord );
	if( fAppTx )
	{
		UC_SetMemWords( &pRec->pTxExchange[ pRec->iOffsetWord ], 0, iRefreshWord );
		pRec->abBuff[ 0 ][ EN_TX_WAIT_CHECK_OFFSET_WORD ] = 0;
		pRec->abBuff[ 1 ][ EN_TX_WAIT_CHECK_OFFSET_WORD ] = 0;
		pRec->pTxExchange[ EN_TX_WAIT_CHECK_OFFSET_WORD ] = 0;
	}
#else
	pRec->iOffsetWord = 0;
	UC_SetMemWords( &pRec->abBuff[ 0 ][ 0 ], 0, iRefreshWord );
	UC_SetMemWords( &pRec->abBuff[ 1 ][ 0 ], 0, iRefreshWord );
#endif
	bf_pFreeInstanceRecs		= pRec->pNext;
	pRec->iCurrentIndex 		= 0;
	pRec->fAppLock				= FALSE;
#ifdef CD_GN_OBJECTS
	pRec->fTxWait				= FALSE;
	pRec->fTxWaitSet			= FALSE;
#endif
#ifdef CD_EN_OBJECTS
	pRec->iTxSeqCount			= 0;
#ifdef EN_USE_REAL_UDP
	*( pRec->abBuff[ 0 ] + EN_C1SEQUENCE_OFFSET_WORD ) = 0;
	*( pRec->abBuff[ 1 ] + EN_C1SEQUENCE_OFFSET_WORD ) = 0;
	if( fAppTx )
	{
		*( pRec->pTxExchange + EN_C1SEQUENCE_OFFSET_WORD ) = 0;
	}
#else
	pRec->aiLeTxSeqCount[ 0 ]	= 0;
	pRec->aiLeTxSeqCount[ 1 ]	= 0;
#endif
#endif
	pRec->bTransportClass = bTransportClass;
	return( pRec );
}

/*---------------------------------------------------------------------------
** BF_DeallocateInstance()
**---------------------------------------------------------------------------
*/
void	BF_DeallocateInstance( BF_InstanceType *pRec )
{
#ifdef EN_USE_REAL_UDP
	if( pRec->pTxExchange != NULL )
	{
		/* We are now deallocating Tx BF Instance */
		while( 1 )
		{
			if( *( pRec->abBuff[ 0 ] + EN_TX_WAIT_CHECK_OFFSET_WORD ) == 0 )
			{
				ETN_DeleteShaBuf( pRec->abBuff[ 0 ] );
				break;
			}
			else
			{
				GS_DelayTask( 1 );
			}
		}
		while( 1 )
		{
			if( *( pRec->abBuff[ 1 ] + EN_TX_WAIT_CHECK_OFFSET_WORD ) == 0 )
			{
				ETN_DeleteShaBuf( pRec->abBuff[ 1 ] );
				break;
			}
			else
			{
				GS_DelayTask( 1 );
			}
		}
		while( 1 )
		{
			if( *( pRec->pTxExchange + EN_TX_WAIT_CHECK_OFFSET_WORD ) == 0 )
			{
				ETN_DeleteShaBuf( pRec->pTxExchange );
				break;
			}
			else
			{
				GS_DelayTask( 1 );
			}
		}
	}
	else
	{
		/* We are now deallocating Rx BF Instance */
		ETN_DeleteShaBuf( pRec->abBuff[ 0 ] );
		ETN_DeleteShaBuf( pRec->abBuff[ 1 ] );
	}
#endif
	pRec->pNext = bf_pFreeInstanceRecs;
	bf_pFreeInstanceRecs = pRec;
}

/*---------------------------------------------------------------------------
** BF_GetTxWait()
**---------------------------------------------------------------------------
*/
#ifdef CD_GN_OBJECTS
BOOL8	BF_GetTxWait( BF_InstanceType *pRec )
{
	return( pRec->fTxWait );
}
#endif

#endif	/* BF_USE_SERVICE */

