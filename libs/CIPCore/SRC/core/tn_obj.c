/****************************************************************************
**
** File Name
** ---------
**
** TN_OBJ.C
**
*****************************************************************************
**
** Description
** -----------
**
** This source module implements the Tag name server Object.
**
*****************************************************************************
*/
/****************************************************************************
**
** (C)	Copyright OMRON Corporation 2002 : All Rights Reserved
**
*****************************************************************************
*/
#include "CiComm.h"

#ifdef	TN_USE_SERVICE

#include "ab.h" 		/* basic services API public interfaces 		   */
#include "gs.h" 		/* General Services 							   */
#include "cb.h" 		/* ComBuf support								   */
#include "ci.h" 		/* General ControlNet definitions				   */
#include "cd.h" 		/* Communications Device public interfaces		   */
#include "mr.h" 		/* Message Router public interfaces 			   */

#ifdef	BF_USE_SERVICE
#include "bf.h" 		/* Buffer fragment mapper interface 			   */
#endif

#include "cm.h" 		/* Connection Manager public interfaces 		   */
#include "um.h" 		/* UCMM interfaces (for rx packet pre-routing)	   */
#include "nv.h" 		/* Non-Volatile object public interfaces		   */
#include "tn.h" 		/* Tag name server Object public interfaces 	   */
#include "na.h" 		/* CIP application public interface 			   */

#ifdef	TN_USE_CF
#include "mtcfg.h"
#include "mtlib.h"
#include "mtio.h"
#include "mtstdio.h"
#include "mtdata.h"
#include "userio.h"
#endif

#include "tn_obj.h" 	/* Tag name server Object private interfaces	   */

/****************************************************************************
**
** Public Globals
**
*****************************************************************************
*/
GS_MsgQueueType  TN_xQid;

/****************************************************************************
**
** Private Globals
**
*****************************************************************************
*/
tn_DataType 			tn_s;
LQ_QueueHeadNodeType	tn_NameQueueHead[ TN_MAX_INSTANCES ];
tn_NameRecType			tn_NameRecs[ TN_MAX_INSTANCES ];
tn_InstanceType 		tn_Instance[ TN_MAX_INSTANCES ];
tn_HashType 			tn_HashBuff[ TN_MAX_INSTANCES ];
tn_NameRecType			*tn_NvInsNameRec;
LQ_QueueHeadNodeType	tn_HashRecs[ TN_HASH_SIZE ];
UINT8					tn_ListBuffer[ CD_MAX_UNSCHEDULED_DATA_SIZE - sizeof( CI_GoodReplyHeaderType ) ];
UINT8					tn_UppStringWorkBuff[ TN_SYMBOL_REGIST_MAX_BYTE ];
tn_NvHeaderType 		tn_NvHeader;
tn_AddStatusSaveType	tn_AddStatusSave;
UINT8					tn_NvWorkBuff[ TN_NV_WORK_RAM_SIZE_BYTE ];

#ifdef	TN_USE_CF
UINT8					tn_CfWorkBuff[ 2048 ];
BOOL8					tn_fCfRead = FALSE;
#endif

const	GS_TaskSeedType 		tn_TaskSeed[] =
{
	{ CIP_TID_TN,	(GS_TaskFuncType)TN_ObjectTask, CIP_PRI_TN, CIP_STK_TN, "CIP_TN_TASK"	},
	{ GS_TID_NULL,	NULL, 0, 0, ""	}
};

const	GS_EventSeedType		tn_EventSeed[] =
{
	{ CIP_EID_TN_QUEUE, 		"CIP_TN_QUEUE_Event"		},
	{ GS_EID_NULL,	""	}
};

const	GS_SemaphoreSeedType	tn_SemaphoreSeed[] =
{
	{ CIP_SID_TN_BUFFER,	"CIP_TN_BUFFER_Sem" },
	{ GS_SID_NULL,	""	}
};

/****************************************************************************
**
** Private Services
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
** tn_AllocateNameRecs()
**---------------------------------------------------------------------------
*/
tn_NameRecType	*tn_AllocateNameRecs( void )
{
	tn_NameRecType	*psNameRecs;

	if( ( psNameRecs = tn_s.psFreeNameRecs ) == NULL )
	{
		return( NULL );
	}
	psNameRecs			= tn_s.psFreeNameRecs;
	tn_s.psFreeNameRecs = psNameRecs->pNext;
	return( psNameRecs );
}

/*---------------------------------------------------------------------------
** tn_DeallocateNameRecs()
**---------------------------------------------------------------------------
*/
void	tn_DeallocateNameRecs( tn_InstanceType *pInstance )
{
	tn_NameRecType	*psNameRecs;

	psNameRecs = pInstance->psNameRecs;
	while( 1 )
	{
		if( ( psNameRecs = psNameRecs->pNext ) == pInstance->psNameRecs )
		{
			return;
		}
		else
		{
			LQ_RemoveDoubleLinkQueue( psNameRecs );
			psNameRecs->pNext	= tn_s.psFreeNameRecs;
			tn_s.psFreeNameRecs = psNameRecs;
			psNameRecs = pInstance->psNameRecs;
		}
	}
}

/*---------------------------------------------------------------------------
** tn_CompareNameRecs()
**---------------------------------------------------------------------------
*/
BOOL8	tn_CompareNameRecs( tn_InstanceType *pInstance, UINT8 *pUpperName )
{
	tn_NameRecType	*psNameRecs;
	UINT16			iCurrentNameSize;
	UINT16			iWriteNameSize;
	UINT16			i;

	if( pInstance->sv.iNameSize != 0 )
	{
		psNameRecs = pInstance->psNameRecs;
		if( ( psNameRecs = psNameRecs->pNext ) == pInstance->psNameRecs )
		{
			return( FALSE );
		}
		iCurrentNameSize = 0;
		while( pInstance->sv.iNameSize != iCurrentNameSize )
		{
			if( ( pInstance->sv.iNameSize - iCurrentNameSize ) <= TN_SYMBOL_SIZE_MAX_BYTE )
			{
				iWriteNameSize = pInstance->sv.iNameSize - iCurrentNameSize;
			}
			else
			{
				iWriteNameSize = TN_SYMBOL_SIZE_MAX_BYTE;
			}
			for( i = 0 ; i < iWriteNameSize ; i++ )
			{
				if( UC_Upper( psNameRecs->aName[ i ] ) != *pUpperName++ )
				{
					return( FALSE );
				}
			}
			iCurrentNameSize += iWriteNameSize;
			psNameRecs = psNameRecs->pNext;
		}
	}
	return( TRUE );
}

/*---------------------------------------------------------------------------
** tn_GetNameRecs()
**---------------------------------------------------------------------------
*/
void	tn_GetNameRecs( tn_InstanceType *pInstance, UINT8 *pName )
{
	tn_NameRecType	*psNameRecs;
	UINT16			iCurrentNameSize;
	UINT16			iWriteNameSize;

	psNameRecs = pInstance->psNameRecs;
	if( ( psNameRecs = psNameRecs->pNext ) == pInstance->psNameRecs )
	{
		return;
	}
	iCurrentNameSize = 0;
	while( pInstance->sv.iNameSize != iCurrentNameSize )
	{
		if( ( pInstance->sv.iNameSize - iCurrentNameSize ) <= TN_SYMBOL_SIZE_MAX_BYTE )
		{
			iWriteNameSize = pInstance->sv.iNameSize - iCurrentNameSize;
		}
		else
		{
			iWriteNameSize = TN_SYMBOL_SIZE_MAX_BYTE;
		}
		UC_CopyMem( pName, &psNameRecs->aName[ 0 ], iWriteNameSize );
		iCurrentNameSize += iWriteNameSize;
		pName += iWriteNameSize;
		psNameRecs = psNameRecs->pNext;
	}
	return;
}

/*---------------------------------------------------------------------------
** tn_AllocActiveHash()
**---------------------------------------------------------------------------
*/
void	tn_AllocActiveHash( UINT16 iTableIndex, tn_InstanceType *pInstance )
{
	tn_HashType *pHashRecs;

	pHashRecs = tn_s.pFreeHashRecs;
	tn_s.pFreeHashRecs = pHashRecs->pNext;
	pHashRecs->pInstance = pInstance;
	LQ_PutDoubleLinkQueue( tn_s.pActiveHashRecs[ iTableIndex ], pHashRecs );
}

/*---------------------------------------------------------------------------
** tn_DeallocActiveHash()
**---------------------------------------------------------------------------
*/
void	tn_DeallocActiveHash( UINT16 iTableIndex, tn_InstanceType *pInstance )
{
	tn_HashType *pHashRecs;

	if( ( pHashRecs = tn_MatchInsPtrHash( iTableIndex, pInstance ) ) == NULL )
	{
		return;
	}
	LQ_RemoveDoubleLinkQueue( pHashRecs );
	pHashRecs->pNext	= tn_s.pFreeHashRecs;
	tn_s.pFreeHashRecs	= pHashRecs;
	return;
}

/*---------------------------------------------------------------------------
** tn_MatchInsPtrHash()
**---------------------------------------------------------------------------
*/
tn_HashType *tn_MatchInsPtrHash( UINT16 iTableIndex, tn_InstanceType *pInstance )
{
	tn_HashType *pHashRecs;

	pHashRecs = tn_s.pActiveHashRecs[ iTableIndex ];
	while( 1 )
	{
		if( ( pHashRecs = pHashRecs->pNext ) == tn_s.pActiveHashRecs[ iTableIndex ] )
		{
			return( NULL );
		}
		else
		{
			if( pHashRecs->pInstance == pInstance )
			{
				return( pHashRecs );
			}
		}
	}
}

/*---------------------------------------------------------------------------
** tn_HashCalc()
**---------------------------------------------------------------------------
*/
UINT16	tn_HashCalc( UINT16 iSize, UINT8 *pString, UINT8 *pUpperString )
{
	UINT32	lHashValue;
	UINT16	i;
	UINT32	lDat;

	lHashValue = 0;
	for( i = 0 ; i < iSize ; i++ )
	{
		lDat = (UINT32)( *pUpperString++ = UC_Upper( *pString ) );
		pString++;
		if( i == 0 )
		{
			lDat *= TN_HASH_MULTIPLIER_1ST;
		}
		if( ( i + 1 ) == iSize )
		{
			lDat *= TN_HASH_MULTIPLIER_2ND;
		}
		lHashValue += lDat;
	}
	return( (UINT16)( lHashValue % TN_HASH_SIZE ) );
}

/*---------------------------------------------------------------------------
** tn_AllocateInstance()
**---------------------------------------------------------------------------
*/
tn_InstanceType *tn_AllocateInstance( UINT16 *pInsNum )
{
	UINT16	i;

	for( i = 0 ; i < TN_MAX_INSTANCES ; i++ )
	{
		if( !tn_Instance[ i ].fActive )
		{
			*pInsNum = i + 1;
			return( &tn_Instance[ i ] );
		}
	}
	return( NULL );
}

/*---------------------------------------------------------------------------
** tn_DeallocateInstance()
**---------------------------------------------------------------------------
*/
void	tn_DeallocateInstance( tn_InstanceType *pInstance )
{
	UINT16	i, j;

	pInstance->fActive = FALSE;

	tn_s.iNumInstance--;
	j = tn_s.iMaxInstance - 1;
	tn_s.iMaxInstance = 0;
	for( i = 0 ; i <= j ; i++ )
	{
		if( tn_Instance[ i ].fActive )
		{
			tn_s.iMaxInstance = i + 1;
		}
	}
}

/*---------------------------------------------------------------------------
** tn_FindActiveInstance()
**---------------------------------------------------------------------------
*/
tn_InstanceType *tn_FindActiveInstance( UINT16 iStartInsNum )
{
	UINT16	i;

	for( i = ( iStartInsNum - 1 ) ; i < TN_MAX_INSTANCES ; i++ )
	{
		if( tn_Instance[ i ].fActive )
		{
			return( &tn_Instance[ i ] );
		}
	}
	return( NULL );
}

/*---------------------------------------------------------------------------
** tn_InitResource
**---------------------------------------------------------------------------
*/
void	tn_InitResource( BOOL8 fClearParamId )
{
	tn_InstanceType *pInstance;
	UINT16			i;

	if( fClearParamId )
	{
		tn_s.iParamId = 0;
	}
	tn_s.iMaxInstance	= 0;
	tn_s.iNumInstance	= 0;
	tn_s.pFreeHashRecs	= NULL;
	tn_s.psFreeNameRecs = NULL;
	pInstance = &tn_Instance[ 0 ];
	for( i = 0 ; i < TN_MAX_INSTANCES ; i++ )
	{
		tn_HashBuff[ i ].pNext = tn_s.pFreeHashRecs;
		tn_s.pFreeHashRecs = &tn_HashBuff[ i ];

		tn_NameRecs[ i ].pNext	= tn_s.psFreeNameRecs;
		tn_s.psFreeNameRecs 	= &tn_NameRecs[ i ];

		pInstance->fActive				= FALSE;
		pInstance->sv.iInstanceNumber	= i + 1;
		pInstance->psNameRecs			= (tn_NameRecType *)&tn_NameQueueHead[ i ];
		LQ_InitDoubleLinkQueue( pInstance->psNameRecs );
		pInstance++;
	}
	for( i = 0 ; i < TN_HASH_SIZE ; i++ )
	{
		tn_s.pActiveHashRecs[ i ] = (tn_HashType *)&tn_HashRecs[ i ];
		LQ_InitDoubleLinkQueue( tn_s.pActiveHashRecs[ i ] );
	}
}

/*---------------------------------------------------------------------------
** tn_ParamUpdateIndi()
**---------------------------------------------------------------------------
*/
void	tn_ParamUpdateIndi( BOOL8 fNvSuccess, UINT16 iParamId )
{
#ifdef	TN_USE_ACCESS_RIGHT
	UM_IdIndicateType	sUmIdIndicate;
#endif

	if( fNvSuccess )
	{
		tn_s.iParamId = iParamId;
	}
#ifdef	TN_USE_ACCESS_RIGHT
	sUmIdIndicate.fExist	= fNvSuccess;
	sUmIdIndicate.iId		= tn_s.iParamId;
	NA_UmIdIndicate( &sUmIdIndicate );
#endif
	if( tn_s.iNumInstance )
	{
		NA_NvParamExistIndiNonWait( NV_PARAM_ID_TN, TRUE );
	}
	else
	{
		NA_NvParamExistIndiNonWait( NV_PARAM_ID_TN, FALSE );
	}
}

/*---------------------------------------------------------------------------
** tn_InitComplete()
**---------------------------------------------------------------------------
*/
void	tn_InitComplete( void )
{
	NA_StartCompTrrblType	*pNaStartCompTrrbl;

	/*
	** Start the ethernet stuff rolling by sending a tribble its way
	*/
	pNaStartCompTrrbl = GS_NewTrrbl( NA_StartCompTrrblType );
	pNaStartCompTrrbl->eRequest = TREQ_NA_START_COMPLETE;
	pNaStartCompTrrbl->iFlag	= NA_IWAIT_BIT_TN;

	GS_PutMsgQueue( gSrvObjectTaskQueue, pNaStartCompTrrbl );
}

/*---------------------------------------------------------------------------
** tn_QueryIoi()
**---------------------------------------------------------------------------
*/
BOOL8	tn_QueryIoi( UINT16 iHashValue, UINT16 iSize, UINT8 *pUpperString, UINT16 *piClass, UINT16 *piInstance, UINT16 *piTnInstance )
{
	tn_InstanceType *pInstance;
	tn_HashType 	*pHashRecs;

	pHashRecs = tn_s.pActiveHashRecs[ iHashValue ];
	while( 1 )
	{
		if( ( pHashRecs = pHashRecs->pNext ) == tn_s.pActiveHashRecs[ iHashValue ] )
		{
			return FALSE;
		}

		pInstance = pHashRecs->pInstance;
		if( pInstance->sv.iNameSize == iSize )
		{
			if( tn_CompareNameRecs( pInstance, pUpperString ) )
			{
				*piClass		= pInstance->sv.iClass;
				*piInstance 	= pInstance->sv.iInstance;
				*piTnInstance	= pInstance->sv.iInstanceNumber;
				return( TRUE );
			}
		}
	}
}

/*---------------------------------------------------------------------------
** tn_NvParamSet()
**---------------------------------------------------------------------------
*/
void	tn_NvParamSet( tn_NvSaveParamType *psHed )
{
	tn_InstanceType *pInstance;

	pInstance = &tn_Instance[ psHed->iInstanceNumber - 1 ];
	pInstance->fActive				= TRUE;
	pInstance->sv.iTableIndex		= psHed->iTableIndex;
	pInstance->sv.iClass			= psHed->iClass;
	pInstance->sv.iInstance 		= psHed->iInstance;
	pInstance->sv.bCharacterCode	= psHed->bCharacterCode;
	pInstance->sv.iNameSize 		= psHed->iNameSize;

	LQ_InitDoubleLinkQueue( pInstance->psNameRecs );
	tn_AllocActiveHash( psHed->iTableIndex, pInstance );

	tn_s.iNumInstance++;
	if( tn_s.iMaxInstance < psHed->iInstanceNumber )
	{
		tn_s.iMaxInstance = psHed->iInstanceNumber;
	}
}

/*---------------------------------------------------------------------------
** tn_NvParamNameRecAdd()
**---------------------------------------------------------------------------
*/
void	tn_NvParamNameRecAdd( tn_NvSaveParamType *psHed, tn_NameRecType *psNameRec )
{
	tn_InstanceType *pInstance;

	pInstance = &tn_Instance[ psHed->iInstanceNumber - 1 ];
	if( psNameRec != NULL )
	{
		LQ_PutDoubleLinkQueue( pInstance->psNameRecs, psNameRec );
	}
}

/*---------------------------------------------------------------------------
** tn_NvParamNameRecGet()
**---------------------------------------------------------------------------
*/
tn_NameRecType	*tn_NvParamNameRecGet( tn_InstanceType *pInstance, tn_NameRecType *psNameRecPrev )
{
	tn_NameRecType *psNameRecs;

	if( psNameRecPrev == NULL )
	{
		psNameRecs = pInstance->psNameRecs;
		if( ( psNameRecs = psNameRecs->pNext ) == pInstance->psNameRecs )
		{
			return( NULL );
		}
		return( psNameRecs );
	}
	else
	{
		return( psNameRecPrev->pNext );
	}
}

/*---------------------------------------------------------------------------
** tn_ReturnNVTrrbl()
**---------------------------------------------------------------------------
*/
void	tn_ReturnNVTrrbl( UINT16 iStatus, UINT8 bRequestCode, tn_ReqSaveType *pReqSave )
{
	CB_ClearComBuf( pReqSave->pComBuf );
	CI_PrependReplyHeader( pReqSave->pComBuf, bRequestCode, (UINT8)iStatus );
	GS_ReturnTrrblCombuf( pReqSave->psTrrbl );
	pReqSave->psTrrbl = NULL;
}

/*---------------------------------------------------------------------------
** tn_NvLoadComplete()
**---------------------------------------------------------------------------
*/
void	tn_NvLoadComplete( UINT16 iStatus )
{
	switch( tn_s.nNvLoadMode )
	{
		case TN_NV_LOAD_INIT:
			if( iStatus == CI_GRC_SUCCESS )
			{
				tn_ParamUpdateIndi( TRUE, (UINT16)tn_NvHeader.lParamId );
			}
			else
			{
				tn_ParamUpdateIndi( FALSE, (UINT16)tn_NvHeader.lParamId );
			}
			tn_InitComplete();
#ifdef	TN_USE_ACCESS_RIGHT
			NA_UmAccessReleaseIndicate();
#endif
			tn_s.eState = TN_RUN;
			break;

		case TN_NV_LOAD_RESTORE:
#ifdef	TN_USE_ACCESS_RIGHT
			NA_UmNvReleaseIndicate();
#endif
			tn_ReturnNVTrrbl( iStatus, CI_SC_RESTORE, &tn_s.xNvReqLoad );
			break;

		case TN_NV_LOAD_EDIT_TIMEOUT:
#ifdef	TN_USE_ACCESS_RIGHT
			NA_UmNvReleaseIndicate();
			NA_UmAccessReleaseIndicate();
#endif
			tn_s.eState = TN_RUN;
			break;

		case TN_NV_LOAD_HANDLE_RELEASE:
#ifdef	TN_USE_ACCESS_RIGHT
			NA_UmNvReleaseIndicate();
			NA_UmAccessReleaseIndicate();
#endif
			if( iStatus == CI_GRC_SUCCESS )
			{
				tn_s.xNvReqLoad.psTrrbl->eStatus = NA_SUCCESS;
			}
			else
			{
				tn_s.xNvReqLoad.psTrrbl->eStatus = TN_BAD_OBJ_MODE;
			}
			GS_ReturnTrrbl( tn_s.xNvReqLoad.psTrrbl );
			tn_s.xNvReqLoad.psTrrbl = NULL;
			tn_s.eState = TN_RUN;
			break;
	}
}

/*---------------------------------------------------------------------------
** tn_LoadFromNV()
**---------------------------------------------------------------------------
*/
UINT16	tn_LoadFromNV( NV_ReqTrrblType *pTrrbl )
{
	UINT16				iTsize;
	UINT16				iRsize;
	UINT16				iTotalNameSize;
	UINT32				lReadSizeByte;
	tn_NvSaveParamType	*psHed;

	if( pTrrbl == NULL )
	{
		GS_GetSemaphore( CIP_SID_NV_RESOURCE );
#ifdef	TN_USE_ACCESS_RIGHT
		if( tn_s.nNvLoadMode != TN_NV_LOAD_INIT )
		{
			NA_UmNvLockIndicate();
		}
#endif
		pTrrbl = GS_NewTrrbl( NV_ReqTrrblType );
		pTrrbl->nArea			= NV_PARAM_ID_TN;
		pTrrbl->eRequest		= TREQ_NV_FIND_DATA;
		pTrrbl->xReturnQueue	= TN_xQid;
		GS_PutMsgQueue( NV_xQid, pTrrbl );
		tn_s.eNvState			= TN_NV_READ_FIND;
		return( CI_GRC_STILL_PROCESSING );
	}
	if( pTrrbl->eStatus != NA_SUCCESS )
	{
		GS_PutSemaphore( CIP_SID_NV_RESOURCE );
		GS_DeleteTrrbl( pTrrbl );
		tn_s.eNvState = TN_NV_IDLE;
		tn_InitResource( TRUE );
		tn_NvLoadComplete( CI_GRC_DATA_WRITE_FAILURE );
		return( CI_GRC_DATA_WRITE_FAILURE );
	}
	switch( tn_s.eNvState )
	{
		case TN_NV_READ_FIND:
			pTrrbl->eRequest	= TREQ_NV_READ_CHECK_ID;
			GS_PutMsgQueue( NV_xQid, pTrrbl );
			tn_s.eNvState		= TN_NV_READ_CHECK_ID;
			return( CI_GRC_STILL_PROCESSING );

		case TN_NV_READ_CHECK_ID:
			pTrrbl->eRequest	= TREQ_NV_READ_DATA;
			pTrrbl->lSize		= sizeof( tn_NvHeaderType ) >> 1;
			pTrrbl->lOffset 	= 0;
			pTrrbl->piBuffer	= (UINT16 *)&tn_NvHeader;
			GS_PutMsgQueue( NV_xQid, pTrrbl );
			tn_s.eNvState		= TN_NV_READ_HEADER;
			tn_s.lNvOffset		= sizeof( tn_NvHeaderType );
			return( CI_GRC_STILL_PROCESSING );

		case TN_NV_READ_HEADER:
			if( tn_NvHeader.lCurrentCount != 0 )
			{
				if( ( tn_NvHeader.lCurrentSizeWord << 1 ) <= TN_NV_WORK_RAM_SIZE_BYTE )
				{
					tn_s.lNvReadSizeByte = tn_NvHeader.lCurrentSizeWord << 1;
				}
				else
				{
					tn_s.lNvReadSizeByte = TN_NV_WORK_RAM_SIZE_BYTE;
				}
				pTrrbl->eRequest			= TREQ_NV_READ_DATA;
				pTrrbl->lSize				= tn_s.lNvReadSizeByte >> 1;
				pTrrbl->lOffset 			= tn_s.lNvOffset;
				pTrrbl->piBuffer			= (UINT16 *)&tn_NvWorkBuff[ 0 ];
				GS_PutMsgQueue( NV_xQid, pTrrbl );
				tn_s.eNvState				= TN_NV_READ_DATA;
				tn_s.lNvCount				= 0;
				tn_s.lNvTotalReadSizeByte	= 0;
				return( CI_GRC_STILL_PROCESSING );
			}
			else
			{
				GS_PutSemaphore( CIP_SID_NV_RESOURCE );
				GS_DeleteTrrbl( pTrrbl );
				tn_s.eNvState = TN_NV_IDLE;
				tn_NvLoadComplete( CI_GRC_SUCCESS );
				return( CI_GRC_SUCCESS );
			}
			break;

		case TN_NV_READ_DATA:
			lReadSizeByte = 0;
			while( 1 )
			{
				if( tn_s.lNvCount >= tn_NvHeader.lCurrentCount )
				{
					GS_PutSemaphore( CIP_SID_NV_RESOURCE );
					GS_DeleteTrrbl( pTrrbl );
					tn_s.eNvState = TN_NV_IDLE;
					tn_NvLoadComplete( CI_GRC_SUCCESS );
					return( CI_GRC_SUCCESS );
				}
				if( ( tn_s.lNvReadSizeByte - lReadSizeByte ) < sizeof( tn_NvSaveParamType ) )
				{
					break;
				}
				psHed = (tn_NvSaveParamType *)&tn_NvWorkBuff[ lReadSizeByte ];
				iTotalNameSize = psHed->iNameSize;
				iTotalNameSize += ( psHed->iNameSize & 0x0001 ) ? 1 : 0;
				if( ( ( tn_s.lNvReadSizeByte - lReadSizeByte ) - sizeof( tn_NvSaveParamType ) ) < (UINT32)iTotalNameSize )
				{
					break;
				}
				tn_s.lNvCount++;
				tn_NvParamSet( psHed );
				lReadSizeByte += sizeof( tn_NvSaveParamType );
				if( iTotalNameSize != 0 )
				{
					iTsize = 0;
					while( iTsize < iTotalNameSize )
					{
						if( ( tn_NvInsNameRec = tn_AllocateNameRecs() ) == NULL )
						{
							GS_PutSemaphore( CIP_SID_NV_RESOURCE );
							GS_DeleteTrrbl( pTrrbl );
							tn_s.eNvState = TN_NV_IDLE;
							tn_InitResource( TRUE );
							tn_NvLoadComplete( CI_GRC_DATA_WRITE_FAILURE );
							return( CI_GRC_DATA_WRITE_FAILURE );
						}
						else
						{
							if( ( iTotalNameSize - iTsize ) <= TN_SYMBOL_SIZE_MAX_BYTE )
							{
								iRsize = iTotalNameSize - iTsize;
								iRsize += ( iRsize & 0x0001 ) ? 1 : 0;
							}
							else
							{
								iRsize = TN_SYMBOL_SIZE_MAX_BYTE;
							}
							UC_CopyMemWords( (UINT16 *)&tn_NvInsNameRec->aName[ 0 ], (UINT16 *)&tn_NvWorkBuff[ lReadSizeByte ], (UINT32)( iRsize >> 1 ) );
							tn_NvParamNameRecAdd( psHed, tn_NvInsNameRec );
							iTsize		  += iRsize;
							lReadSizeByte += (UINT32)iRsize;
						}
					}
				}
			}
			tn_s.lNvOffset				+= lReadSizeByte;
			tn_s.lNvTotalReadSizeByte	+= lReadSizeByte;
			if( ( ( tn_NvHeader.lCurrentSizeWord << 1 ) - tn_s.lNvTotalReadSizeByte ) <= TN_NV_WORK_RAM_SIZE_BYTE )
			{
				tn_s.lNvReadSizeByte = ( tn_NvHeader.lCurrentSizeWord << 1 ) - tn_s.lNvTotalReadSizeByte;
			}
			else
			{
				tn_s.lNvReadSizeByte = TN_NV_WORK_RAM_SIZE_BYTE;
			}
			pTrrbl->eRequest			= TREQ_NV_READ_DATA;
			pTrrbl->lSize				= tn_s.lNvReadSizeByte >> 1;
			pTrrbl->lOffset 			= tn_s.lNvOffset;
			pTrrbl->piBuffer			= (UINT16 *)&tn_NvWorkBuff[ 0 ];
			GS_PutMsgQueue( NV_xQid, pTrrbl );
			tn_s.eNvState				= TN_NV_READ_DATA;
			return( CI_GRC_STILL_PROCESSING );
	}
}

/*---------------------------------------------------------------------------
** tn_SaveToNV()
**---------------------------------------------------------------------------
*/
UINT16	tn_SaveToNV( NV_ReqTrrblType *pTrrbl )
{
	tn_InstanceType *pNvInstance;
	UINT32			lNvOffset;
	UINT16			iNvCurrentNameSize;
	tn_NameRecType	*pNvInsNameRec;
	UINT32			lWriteSize;
	UINT16			iWriteNameSize;

	if( pTrrbl == NULL )
	{
		GS_GetSemaphore( CIP_SID_NV_RESOURCE );

		tn_s.eNvState = TN_NV_WRITE_OPEN;

#ifdef	TN_USE_ACCESS_RIGHT
		NA_UmNvLockIndicate();
#endif
		tn_NvHeader.lParamId			= (UINT32)tn_s.iParamId;
		tn_NvHeader.lCurrentCount		= 0;
		tn_NvHeader.lCurrentSizeWord	= 0;

		tn_s.iNvCurrentInstance 		= 1;
		while( ( pNvInstance = tn_FindActiveInstance( tn_s.iNvCurrentInstance ) ) != NULL )
		{
			tn_NvHeader.lCurrentCount++;
			tn_NvHeader.lCurrentSizeWord	+= sizeof( tn_NvSaveParamType ) >> 1;
			tn_NvHeader.lCurrentSizeWord	+= (UINT32)( ( pNvInstance->sv.iNameSize + 1 ) >> 1 );
			tn_s.iNvCurrentInstance 		= pNvInstance->sv.iInstanceNumber + 1;
		}
		pTrrbl = GS_NewTrrbl( NV_ReqTrrblType );
		pTrrbl->nArea			= NV_PARAM_ID_TN;
		pTrrbl->lSize			= tn_NvHeader.lCurrentSizeWord + ( sizeof( tn_NvHeaderType ) >> 1 );
		pTrrbl->eRequest		= TREQ_NV_WRITE_OPEN_WITH_RANGE;
		pTrrbl->xReturnQueue	= TN_xQid;
		GS_PutMsgQueue( NV_xQid, pTrrbl );
		return( CI_GRC_STILL_PROCESSING );
	}
	/*
	** Response from a previously issued NV object service request.
	** If any part failed, abandon the loading and go back to default data.
	*/
	if( pTrrbl->eStatus != NA_SUCCESS )
	{
		GS_PutSemaphore( CIP_SID_NV_RESOURCE );
		tn_s.eNvState = TN_NV_IDLE;

#ifdef	TN_USE_ACCESS_RIGHT
		NA_UmNvReleaseIndicate();
#endif
		if( tn_s.xNvReqSave.psTrrbl != NULL )
		{
			if( tn_s.xNvReqAbort.psTrrbl != NULL )
			{
				tn_ReturnNVTrrbl( CI_GRC_SUCCESS, CI_SC_SAVE, &tn_s.xNvReqSave );
			}
			else
			{
				tn_ReturnNVTrrbl( CI_GRC_DATA_WRITE_FAILURE, CI_SC_SAVE, &tn_s.xNvReqSave );
			}
		}
		if( tn_s.xNvReqAbort.psTrrbl != NULL )
		{
			tn_ReturnNVTrrbl( CI_GRC_SUCCESS, TN_SC_ABORT, &tn_s.xNvReqAbort );
		}
		GS_DeleteTrrbl( pTrrbl );
		return( CI_GRC_DATA_WRITE_FAILURE );
	}
	switch( tn_s.eNvState )
	{
		case TN_NV_WRITE_OPEN:
			pTrrbl->eRequest = TREQ_NV_WRITE_CHECK_ID;
			GS_PutMsgQueue( NV_xQid, pTrrbl );
			tn_s.eNvState = TN_NV_WRITE_CHECK_ID;
			tn_s.iNvCurrentInstance = 1;
			tn_s.lNvOffset = sizeof( tn_NvHeaderType );
			return( CI_GRC_STILL_PROCESSING );

		case TN_NV_WRITE_CHECK_ID:
		case TN_NV_WRITE_DATA:
			lNvOffset = 0;
			while( 1 )
			{
				if( ( pNvInstance = tn_FindActiveInstance( tn_s.iNvCurrentInstance ) ) == NULL )
				{
					if( lNvOffset == 0 )
					{
						pTrrbl->eRequest = TREQ_NV_WRITE_DATA;
						pTrrbl->lSize	 = sizeof( tn_NvHeaderType ) >> 1;
						pTrrbl->lOffset  = 0;
						pTrrbl->piBuffer = (UINT16 *)&tn_NvHeader;
						GS_PutMsgQueue( NV_xQid, pTrrbl );
						tn_s.eNvState = TN_NV_WRITE_COUNT_END;
						return( CI_GRC_STILL_PROCESSING );
					}
					tn_s.eNvState = TN_NV_WRITE_COUNT;
					break;
				}
				else
				{
					lWriteSize = sizeof( tn_NvSaveParamType ) + (UINT32)pNvInstance->sv.iNameSize + ( ( pNvInstance->sv.iNameSize & 0x0001 ) ? 1 : 0 );
					if( ( TN_NV_WORK_RAM_SIZE_BYTE - lNvOffset ) >= lWriteSize )
					{
						*( (tn_NvSaveParamType *)&tn_NvWorkBuff[ lNvOffset ] ) = pNvInstance->sv;
						tn_s.iNvCurrentInstance = pNvInstance->sv.iInstanceNumber + 1;
						lNvOffset				+= sizeof( tn_NvSaveParamType );
						iNvCurrentNameSize		= 0;
						pNvInsNameRec			= NULL;
						while( pNvInstance->sv.iNameSize != iNvCurrentNameSize )
						{
							pNvInsNameRec = tn_NvParamNameRecGet( pNvInstance, pNvInsNameRec );
							if( ( pNvInstance->sv.iNameSize - iNvCurrentNameSize ) <= TN_SYMBOL_SIZE_MAX_BYTE )
							{
								iWriteNameSize = pNvInstance->sv.iNameSize - iNvCurrentNameSize;
							}
							else
							{
								iWriteNameSize = TN_SYMBOL_SIZE_MAX_BYTE;
							}
							UC_CopyMemWords( (UINT16 *)&tn_NvWorkBuff[ lNvOffset ], (UINT16 *)&pNvInsNameRec->aName[ 0 ], (UINT32)( ( iWriteNameSize + 1 ) >> 1 ) );
							lNvOffset			+= (UINT32)iWriteNameSize;
							lNvOffset			+= ( iWriteNameSize & 0x0001 ) ? 1 : 0;
							iNvCurrentNameSize	+= iWriteNameSize;
						}
					}
					else
					{
						tn_s.eNvState = TN_NV_WRITE_DATA;
						break;
					}
				}
			}
			pTrrbl->eRequest = TREQ_NV_WRITE_DATA;
			pTrrbl->lSize	 = lNvOffset >> 1;
			pTrrbl->lOffset  = tn_s.lNvOffset;
			pTrrbl->piBuffer = (UINT16 *)&tn_NvWorkBuff[0];
			GS_PutMsgQueue( NV_xQid, pTrrbl );
			tn_s.lNvOffset+=lNvOffset;
			return( CI_GRC_STILL_PROCESSING );

		case TN_NV_WRITE_COUNT:
			pTrrbl->eRequest = TREQ_NV_WRITE_DATA;
			pTrrbl->lSize	 = sizeof( tn_NvHeaderType ) >> 1;
			pTrrbl->lOffset  = 0;
			pTrrbl->piBuffer = (UINT16 *)&tn_NvHeader;
			GS_PutMsgQueue( NV_xQid, pTrrbl );
			tn_s.eNvState = TN_NV_WRITE_COUNT_END;
			return( CI_GRC_STILL_PROCESSING );

		case TN_NV_WRITE_COUNT_END:
			pTrrbl->eRequest = TREQ_NV_WRITE_CLOSE;
			GS_PutMsgQueue( NV_xQid, pTrrbl );
			tn_s.eNvState = TN_NV_WRITE_CLOSE;
			return( CI_GRC_STILL_PROCESSING );

		case TN_NV_WRITE_CLOSE:
			GS_PutSemaphore( CIP_SID_NV_RESOURCE );
			tn_s.eNvState = TN_NV_IDLE;

#ifdef	TN_USE_ACCESS_RIGHT
			NA_UmNvReleaseIndicate();
#endif
			if( tn_s.xNvReqSave.psTrrbl != NULL )
			{
				if( pTrrbl->eStatus != NA_SUCCESS )
				{
					if( tn_s.xNvReqAbort.psTrrbl != NULL )
					{
						tn_ReturnNVTrrbl( CI_GRC_SUCCESS, CI_SC_SAVE, &tn_s.xNvReqSave );
					}
					else
					{
						tn_ReturnNVTrrbl( CI_GRC_DATA_WRITE_FAILURE, CI_SC_SAVE, &tn_s.xNvReqSave );
					}
				}
				else
				{
					tn_ReturnNVTrrbl( CI_GRC_SUCCESS, CI_SC_SAVE, &tn_s.xNvReqSave );
				}
			}
			if( tn_s.xNvReqAbort.psTrrbl != NULL )
			{
				tn_ReturnNVTrrbl( CI_GRC_SUCCESS, TN_SC_ABORT, &tn_s.xNvReqAbort );
			}
			GS_DeleteTrrbl( pTrrbl );
			return( CI_GRC_SUCCESS );
	}
}

/*---------------------------------------------------------------------------
** tn_HandleCheck()
**---------------------------------------------------------------------------
*/
#ifdef	TN_USE_ACCESS_RIGHT
UINT16	tn_HandleCheck( UINT16 iHandle )
{
	UM_HandleCheckType	sUmHandleCheck;
	StatusType			xStatus;

	sUmHandleCheck.iHandle = iHandle;
	xStatus = NA_UmHandleCheck( &sUmHandleCheck );
	if( ( xStatus == NA_SUCCESS )||( xStatus == NA_UNSUPPORTED_REQUEST ) )
	{
		return( CI_GRC_SUCCESS );
	}
	return( CI_GRC_UNEXPECTED_ATTR );
}
#endif

/*---------------------------------------------------------------------------
** tn_CreateSet()
**---------------------------------------------------------------------------
*/
UINT16	tn_CreateSet( tn_InstanceType *pInstance, UINT16 iReqSize, UINT8 *pDat )
{
	tn_LeInsAttrType	*pLeAttribute;
	UINT8				*pString, *pWriteString;
	UINT16				iClass, iInstance;
	UINT16				iNameSize;
	tn_NameRecType		*psNameRecs;
	UINT16				iCurrentNameSize;
	UINT16				iSetNameSize;
	UINT16				iHashValue;
	UINT16				iTnInstance;

	if( iReqSize < sizeof( tn_LeInsAttrType ) )
	{
		return( CI_GRC_CONFIG_TOO_SMALL );
	}
	pLeAttribute	= (tn_LeInsAttrType *)pDat;
	if( ( iNameSize = UC_iTOiLe( pLeAttribute->iLeNameSize ) ) > TN_SYMBOL_REGIST_MAX_BYTE )
	{
		return( CI_GRC_BAD_DATA );
	}
	pString 		= pDat + sizeof( tn_LeInsAttrType );
	if( iReqSize < ( iNameSize + sizeof( tn_LeInsAttrType ) ) )
	{
		return( CI_GRC_CONFIG_TOO_SMALL );
	}
	if( iReqSize > ( iNameSize + sizeof( tn_LeInsAttrType ) ) )
	{
		return( CI_GRC_CONFIG_TOO_BIG );
	}
	iHashValue = tn_HashCalc( iNameSize, pString, &tn_UppStringWorkBuff[ 0 ] );
	if( tn_QueryIoi( iHashValue, iNameSize, &tn_UppStringWorkBuff[ 0 ], &iClass, &iInstance, &iTnInstance ) )
	{
		return( CI_GRC_OBJ_ALREADY_EXISTS );
	}
	LQ_InitDoubleLinkQueue( pInstance->psNameRecs );

	iCurrentNameSize = 0;
	pWriteString = pString;
	while( iNameSize != iCurrentNameSize )
	{
		if( ( iNameSize - iCurrentNameSize ) <= TN_SYMBOL_SIZE_MAX_BYTE )
		{
			iSetNameSize = iNameSize - iCurrentNameSize;
		}
		else
		{
			iSetNameSize = TN_SYMBOL_SIZE_MAX_BYTE;
		}
		if( ( psNameRecs = tn_AllocateNameRecs() ) == NULL )
		{
			tn_DeallocateNameRecs( pInstance );
			return( CI_GRC_NO_RESOURCE );
		}
		UC_CopyMem( &psNameRecs->aName[ 0 ], pWriteString, iSetNameSize );
		pWriteString += iSetNameSize;
		iCurrentNameSize += iSetNameSize;
		LQ_PutDoubleLinkQueue( pInstance->psNameRecs, psNameRecs );
	}
	pInstance->fActive				= TRUE;
	pInstance->sv.iTableIndex		= iHashValue;
	pInstance->sv.iClass			= UC_iTOiLe( pLeAttribute->iLeClass );
	pInstance->sv.iInstance 		= UC_iTOiLe( pLeAttribute->iLeInstance );
	pInstance->sv.bCharacterCode	= pLeAttribute->bCharacterCode;
	pInstance->sv.iNameSize 		= iNameSize;

	tn_AllocActiveHash( pInstance->sv.iTableIndex, pInstance );

	return( CI_GRC_SUCCESS );
}

/*---------------------------------------------------------------------------
** tn_CreateClassInstance()
**---------------------------------------------------------------------------
*/
UINT16	tn_CreateClassInstance( CD_PacketTrrblType *psTrrbl )
{
	CB_ComBufType	*pComBuf;
	CI_IoiType		*pIOI;
	UINT16			iReqSize;
	UINT8			*pDat;
	tn_InstanceType *pInstance;
	UINT16			iInstance;
	UINT16			iGrc;
#ifdef	TN_USE_ACCESS_RIGHT
	UINT16			iHandle;
#endif

	pComBuf = psTrrbl->pComBuf;
	pIOI	= CB_GetDataPtrComBuf( pComBuf );
	if( pIOI->bIoiSize != 0 )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_PATH );
	}
	if( tn_s.eNvState != TN_NV_IDLE )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_OBJ_MODE );
	}
	if( ( tn_s.eState != TN_CHANGE_EDIT ) && ( tn_s.eState != TN_ADD_EDIT ) )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_OBJ_MODE );
	}
	CB_ShrinkComBuf( pComBuf, CI_IoiSize( pIOI ) );
	iReqSize	= CB_GetDataSizeComBuf( pComBuf );
	pDat		= CB_GetDataPtrComBuf( pComBuf );
	if( iReqSize < sizeof( UINT16 ) )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_CONFIG_TOO_SMALL );
	}
#ifdef	TN_USE_ACCESS_RIGHT
	iHandle = UC_iTOiLe( *(UINT16 *)pDat );
	if( ( iGrc = tn_HandleCheck( iHandle ) ) != CI_GRC_SUCCESS )
	{
		CB_ClearComBuf( pComBuf );
		return( iGrc );
	}
#endif
	iReqSize	-= sizeof( UINT16 );
	pDat		+= sizeof( UINT16 );

	if( ( pInstance = tn_AllocateInstance( &iInstance ) ) == NULL )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_NO_RESOURCE );
	}
	if( ( iGrc = tn_CreateSet( pInstance, iReqSize, pDat ) ) != CI_GRC_SUCCESS )
	{
		CB_ClearComBuf( pComBuf );
		return( iGrc );
	}
	tn_s.iNumInstance++;
	if( tn_s.iMaxInstance < iInstance )
	{
		tn_s.iMaxInstance = iInstance;
	}
	CB_ClearComBuf( pComBuf );
	if( tn_s.eState == TN_ADD_EDIT )
	{
		tn_AddStatusSave.afAddIns[ iInstance - 1 ] = TRUE;
	}
	CB_PreSetComBufWord( pComBuf, UC_iTOiLe( iInstance ) );
	return( CI_GRC_SUCCESS );
}

/*---------------------------------------------------------------------------
** tn_DeleteAllInstance()
**---------------------------------------------------------------------------
*/
UINT16	tn_DeleteAllInstance( CD_PacketTrrblType *psTrrbl )
{
	CB_ComBufType	*pComBuf;
	CI_IoiType		*pIOI;
	UINT16			iReqSize;
	UINT16			i;
#ifdef	TN_USE_ACCESS_RIGHT
	UINT8			*pDat;
	UINT16			iGrc;
	UINT16			iHandle;
#endif

	pComBuf = psTrrbl->pComBuf;
	pIOI	= CB_GetDataPtrComBuf( pComBuf );
	if( pIOI->bIoiSize != 0 )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_PATH );
	}
	if( tn_s.eNvState != TN_NV_IDLE )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_OBJ_MODE );
	}
	if( ( tn_s.eState != TN_CHANGE_EDIT ) && ( tn_s.eState != TN_ADD_EDIT ) )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_OBJ_MODE );
	}
	if( tn_s.eState == TN_ADD_EDIT )
	{
		if( tn_AddStatusSave.iNumInstance != 0 )
		{
			CB_ClearComBuf( pComBuf );
			return( CI_GRC_BAD_OBJ_MODE );
		}
	}
	CB_ShrinkComBuf( pComBuf, CI_IoiSize( pIOI ) );
	iReqSize	= CB_GetDataSizeComBuf( pComBuf );
	if( iReqSize < sizeof( UINT16 ) )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_CONFIG_TOO_SMALL );
	}
	if( iReqSize > sizeof( UINT16 ) )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_CONFIG_TOO_BIG );
	}
#ifdef	TN_USE_ACCESS_RIGHT
	pDat	= CB_GetDataPtrComBuf( pComBuf );
	iHandle = UC_iTOiLe( *(UINT16 *)pDat );
	if( ( iGrc = tn_HandleCheck( iHandle ) ) != CI_GRC_SUCCESS )
	{
		CB_ClearComBuf( pComBuf );
		return( iGrc );
	}
#endif
	tn_InitResource( FALSE );
	CB_ClearComBuf( pComBuf );
	if( tn_s.eState == TN_ADD_EDIT )
	{
		for( i = 0 ; i < TN_MAX_INSTANCES ; i++ )
		{
			tn_AddStatusSave.afAddIns[ i ] = FALSE;
		}
	}
	return( CI_GRC_SUCCESS );
}

/*---------------------------------------------------------------------------
** tn_GetAttributeAllClass()
**---------------------------------------------------------------------------
*/
UINT16	tn_GetAttributeAllClass( CD_PacketTrrblType *psTrrbl )
{
	CB_ComBufType		*pComBuf;
	CB_ComBufType		*pComBufNew;
	CI_IoiType			*pIOI;
	tn_LeClassAttrType	*pLeClassAttr;

	pComBuf = psTrrbl->pComBuf;
	pIOI	= CB_GetDataPtrComBuf( pComBuf );
	if( pIOI->bIoiSize != 0 )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_PATH );
	}
	if( tn_s.eNvState >= TN_NV_READ )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_OBJ_MODE );
	}
	if( ( pComBufNew = CB_TradeForBiggerClear( pComBuf, sizeof( CI_GoodReplyHeaderType ) + DL_PACKET_HEADER_SIZE + sizeof( tn_LeClassAttrType ) ) ) == NULL )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_NO_RESOURCE );
	}
	psTrrbl->pComBuf = pComBufNew;
	CB_ExpandComBuf( pComBufNew, sizeof( tn_LeClassAttrType ) );
	pLeClassAttr = (tn_LeClassAttrType *)CB_GetDataPtrComBuf( pComBufNew );
	pLeClassAttr->iLeRevision			= UC_iTOiLe( TN_REVISION );
	pLeClassAttr->iLeMaxInstance		= UC_iTOiLe( tn_s.iMaxInstance );
	pLeClassAttr->iLeNumInstance		= UC_iTOiLe( tn_s.iNumInstance );
	pLeClassAttr->iLeAvailableInstance	= UC_iTOiLe( TN_MAX_INSTANCES );
	pLeClassAttr->iLeParamId			= UC_iTOiLe( tn_s.iParamId );
	return( CI_GRC_SUCCESS );
}

/*---------------------------------------------------------------------------
** tn_GetAttributeSingleClass()
**---------------------------------------------------------------------------
*/
UINT16	tn_GetAttributeSingleClass( CD_PacketTrrblType *psTrrbl )
{
	CB_ComBufType		*pComBuf;
	CB_ComBufType		*pComBufNew;
	UINT16				iAttribute;
	UINT16				iGrc;
	CI_IoiType			*pIOI;

	pComBuf = psTrrbl->pComBuf;
	if( ( iGrc = CI_ParseIoi( pComBuf, NULL, &iAttribute ) ) != CI_GRC_SUCCESS )
	{
		CB_ClearComBuf( pComBuf );
		return( iGrc );
	}
	pIOI	= CB_GetDataPtrComBuf( pComBuf );
	if( pIOI->bIoiSize != 0 )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_PATH );
	}
	if( tn_s.eNvState >= TN_NV_READ )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_OBJ_MODE );
	}
	switch( iAttribute )
	{
		case TN_CA_REVISION:
			if( ( pComBufNew = CB_TradeForBiggerClear( pComBuf, sizeof( CI_GoodReplyHeaderType ) + DL_PACKET_HEADER_SIZE + sizeof( UINT16 ) ) ) == NULL )
			{
				CB_ClearComBuf( pComBuf );
				return( CI_GRC_NO_RESOURCE );
			}
			psTrrbl->pComBuf = pComBufNew;
			CB_PreSetComBufWord( pComBufNew, UC_iTOiLe( TN_REVISION ) );
			return( CI_GRC_SUCCESS );

		case TN_CA_MAX_INSTANCE:
			if( ( pComBufNew = CB_TradeForBiggerClear( pComBuf, sizeof( CI_GoodReplyHeaderType ) + DL_PACKET_HEADER_SIZE + sizeof( UINT16 ) ) ) == NULL )
			{
				CB_ClearComBuf( pComBuf );
				return( CI_GRC_NO_RESOURCE );
			}
			psTrrbl->pComBuf = pComBufNew;
			CB_PreSetComBufWord( pComBufNew, UC_iTOiLe( tn_s.iMaxInstance ) );
			return( CI_GRC_SUCCESS );

		case TN_CA_NUM_INSTANCE:
			if( ( pComBufNew = CB_TradeForBiggerClear( pComBuf, sizeof( CI_GoodReplyHeaderType ) + DL_PACKET_HEADER_SIZE + sizeof( UINT16 ) ) ) == NULL )
			{
				CB_ClearComBuf( pComBuf );
				return( CI_GRC_NO_RESOURCE );
			}
			psTrrbl->pComBuf = pComBufNew;
			CB_PreSetComBufWord( pComBufNew, UC_iTOiLe( tn_s.iNumInstance ) );
			return( CI_GRC_SUCCESS );

		case TN_CA_AVAILABLE_INSTANCE:
			if( ( pComBufNew = CB_TradeForBiggerClear( pComBuf, sizeof( CI_GoodReplyHeaderType ) + DL_PACKET_HEADER_SIZE + sizeof( UINT16 ) ) ) == NULL )
			{
				CB_ClearComBuf( pComBuf );
				return( CI_GRC_NO_RESOURCE );
			}
			psTrrbl->pComBuf = pComBufNew;
			CB_PreSetComBufWord( pComBufNew, UC_iTOiLe( TN_MAX_INSTANCES ) );
			return( CI_GRC_SUCCESS );

		case TN_CA_PARAM_ID:
			if( ( pComBufNew = CB_TradeForBiggerClear( pComBuf, sizeof( CI_GoodReplyHeaderType ) + DL_PACKET_HEADER_SIZE + sizeof( UINT16 ) ) ) == NULL )
			{
				CB_ClearComBuf( pComBuf );
				return( CI_GRC_NO_RESOURCE );
			}
			psTrrbl->pComBuf = pComBufNew;
			CB_PreSetComBufWord( pComBufNew, UC_iTOiLe( tn_s.iParamId ) );
			return( CI_GRC_SUCCESS );

		default:
			CB_ClearComBuf( pComBuf );
			return( CI_GRC_UNDEFINED_ATTR );
	}
}

/*---------------------------------------------------------------------------
** tn_SetIdNumber()
**---------------------------------------------------------------------------
*/
UINT16	tn_SetIdNumber( CD_PacketTrrblType *psTrrbl )
{
	CB_ComBufType	*pComBuf;
	CI_IoiType		*pIOI;
	UINT16			iReqSize;
	UINT8			*pDat;
#ifdef	TN_USE_ACCESS_RIGHT
	UINT16			iGrc;
	UINT16			iHandle;
#endif

	pComBuf = psTrrbl->pComBuf;
	pIOI	= CB_GetDataPtrComBuf( pComBuf );
	if( pIOI->bIoiSize != 0 )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_PATH );
	}
	if( tn_s.eNvState != TN_NV_IDLE )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_OBJ_MODE );
	}
	if( ( tn_s.eState != TN_CHANGE_EDIT ) && ( tn_s.eState != TN_ADD_EDIT ) )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_OBJ_MODE );
	}
	CB_ShrinkComBuf( pComBuf, CI_IoiSize( pIOI ) );
	iReqSize	= CB_GetDataSizeComBuf( pComBuf );
	pDat		= CB_GetDataPtrComBuf( pComBuf );
	if( iReqSize < sizeof( UINT16 ) )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_CONFIG_TOO_SMALL );
	}
#ifdef	TN_USE_ACCESS_RIGHT
	iHandle = UC_iTOiLe( *(UINT16 *)pDat );
	if( ( iGrc = tn_HandleCheck( iHandle ) ) != CI_GRC_SUCCESS )
	{
		CB_ClearComBuf( pComBuf );
		return( iGrc );
	}
#endif
	iReqSize	-= sizeof( UINT16 );
	pDat		+= sizeof( UINT16 );
	if( iReqSize < sizeof( UINT16 ) )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_CONFIG_TOO_SMALL );
	}
	if( iReqSize > sizeof( UINT16 ) )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_CONFIG_TOO_BIG );
	}
	tn_s.iParamId = UC_iTOiLe( *(UINT16 *)pDat );
	CB_ClearComBuf( pComBuf );
	return( CI_GRC_SUCCESS );
}

/*---------------------------------------------------------------------------
** tn_ProcessSave()
**---------------------------------------------------------------------------
*/
UINT16	tn_ProcessSave( CD_PacketTrrblType *psTrrbl )
{
	CB_ComBufType	*pComBuf;
	CI_IoiType		*pIOI;
	UINT16			iReqSize;
	UINT16			iGrc;
#ifdef	TN_USE_ACCESS_RIGHT
	UINT8			*pDat;
	UINT16			iHandle;
#endif

	pComBuf = psTrrbl->pComBuf;
	pIOI	= CB_GetDataPtrComBuf( pComBuf );
	if( pIOI->bIoiSize != 0 )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_PATH );
	}
	if( tn_s.eNvState != TN_NV_IDLE )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_OBJ_MODE );
	}
	if( tn_s.eState != TN_RUN )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_OBJ_MODE );
	}
	CB_ShrinkComBuf( pComBuf, CI_IoiSize( pIOI ) );
	iReqSize = CB_GetDataSizeComBuf( pComBuf );
	if( iReqSize < sizeof( UINT16 ) )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_CONFIG_TOO_SMALL );
	}
	if( iReqSize > sizeof( UINT16 ) )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_CONFIG_TOO_BIG );
	}
	if( ID_CheckResetState() )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_DEV_IN_WRONG_STATE );
	}
#ifdef	TN_USE_ACCESS_RIGHT
	pDat	= CB_GetDataPtrComBuf( pComBuf );
	iHandle = UC_iTOiLe( *(UINT16 *)pDat );
	if( ( iGrc = tn_HandleCheck( iHandle ) ) != CI_GRC_SUCCESS )
	{
		CB_ClearComBuf( pComBuf );
		return( iGrc );
	}
#endif
	if( ( iGrc = tn_SaveToNV( NULL ) ) == CI_GRC_STILL_PROCESSING )
	{
		tn_s.xNvReqSave.psTrrbl = psTrrbl;
		tn_s.xNvReqSave.pComBuf = pComBuf;
	}
	else
	{
		CB_ClearComBuf( pComBuf );
	}
	return( iGrc );
}

/*---------------------------------------------------------------------------
** tn_ProcessNonBlockSave()
**---------------------------------------------------------------------------
*/
UINT16	tn_ProcessNonBlockSave( CD_PacketTrrblType *psTrrbl )
{
	CB_ComBufType	*pComBuf;
	CI_IoiType		*pIOI;
	UINT16			iReqSize;
	UINT16			iGrc;
#ifdef	TN_USE_ACCESS_RIGHT
	UINT8			*pDat;
	UINT16			iHandle;
#endif

	pComBuf = psTrrbl->pComBuf;
	pIOI	= CB_GetDataPtrComBuf( pComBuf );
	if( pIOI->bIoiSize != 0 )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_PATH );
	}
	if( ( tn_s.eNvState >= TN_NV_READ ) && ( tn_s.eNvState <= TN_NV_READ_DATA ) )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_OBJ_MODE );
	}
	if( tn_s.eState != TN_RUN )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_OBJ_MODE );
	}
	CB_ShrinkComBuf( pComBuf, CI_IoiSize( pIOI ) );
	iReqSize = CB_GetDataSizeComBuf( pComBuf );
	if( iReqSize < sizeof( UINT16 ) )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_CONFIG_TOO_SMALL );
	}
	if( iReqSize > sizeof( UINT16 ) )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_CONFIG_TOO_BIG );
	}
	if( ID_CheckResetState() )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_DEV_IN_WRONG_STATE );
	}
#ifdef	TN_USE_ACCESS_RIGHT
	pDat	= CB_GetDataPtrComBuf( pComBuf );
	iHandle = UC_iTOiLe( *(UINT16 *)pDat );
	if( ( iGrc = tn_HandleCheck( iHandle ) ) != CI_GRC_SUCCESS )
	{
		CB_ClearComBuf( pComBuf );
		return( iGrc );
	}
#endif
	if( ( tn_s.eNvState >= TN_NV_WRITE_OPEN ) && ( tn_s.eNvState <= TN_NV_WRITE_CLOSE ) )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_SUCCESS );
	}
	if( ( iGrc = tn_SaveToNV( NULL ) ) == CI_GRC_STILL_PROCESSING )
	{
		iGrc = CI_GRC_SUCCESS;
	}
	CB_ClearComBuf( pComBuf );
	return( iGrc );
}

/*---------------------------------------------------------------------------
** tn_ProcessAbort()
**---------------------------------------------------------------------------
*/
UINT16	tn_ProcessAbort( CD_PacketTrrblType *psTrrbl )
{
	CB_ComBufType	*pComBuf;
	CI_IoiType		*pIOI;
	UINT16			iReqSize;
	UINT16			iGrc;
	StatusType		eStatus;
	MS_AreaType 	sMsArea;
#ifdef	TN_USE_ACCESS_RIGHT
	UINT8			*pDat;
	UINT16			iHandle;
#endif

	pComBuf = psTrrbl->pComBuf;
	pIOI	= CB_GetDataPtrComBuf( pComBuf );
	if( pIOI->bIoiSize != 0 )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_PATH );
	}
	CB_ShrinkComBuf( pComBuf, CI_IoiSize( pIOI ) );
	iReqSize = CB_GetDataSizeComBuf( pComBuf );
	if( iReqSize < sizeof( UINT16 ) )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_CONFIG_TOO_SMALL );
	}
	if( iReqSize > sizeof( UINT16 ) )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_CONFIG_TOO_BIG );
	}
#ifdef	TN_USE_ACCESS_RIGHT
	pDat	= CB_GetDataPtrComBuf( pComBuf );
	iHandle = UC_iTOiLe( *(UINT16 *)pDat );
	if( ( iGrc = tn_HandleCheck( iHandle ) ) != CI_GRC_SUCCESS )
	{
		CB_ClearComBuf( pComBuf );
		return( iGrc );
	}
#endif
	if( tn_s.eState != TN_RUN )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_SUCCESS );
	}
	if( ( tn_s.eNvState < TN_NV_WRITE_OPEN )||( tn_s.eNvState > TN_NV_WRITE_CLOSE ) )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_SUCCESS );
	}
	sMsArea.nArea = NV_PARAM_ID_TN;
	if( ( eStatus = NA_MsAbortWait( &sMsArea ) ) == NA_UNSUPPORTED_REQUEST )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_SERVICE );
	}
	if ( eStatus != NA_SUCCESS )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_OBJ_MODE );
	}
	tn_s.xNvReqAbort.psTrrbl	= psTrrbl;
	tn_s.xNvReqAbort.pComBuf	= pComBuf;
	return( CI_GRC_STILL_PROCESSING );
}

/*---------------------------------------------------------------------------
** tn_ProcessRestore()
**---------------------------------------------------------------------------
*/
UINT16	tn_ProcessRestore( CD_PacketTrrblType *psTrrbl )
{
	CB_ComBufType	*pComBuf;
	CI_IoiType		*pIOI;
	UINT16			iReqSize;
	UINT16			iGrc;
	UINT16			i;
	tn_InstanceType *pInstance;
#ifdef	TN_USE_ACCESS_RIGHT
	UINT8			*pDat;
	UINT16			iHandle;
#endif

	pComBuf = psTrrbl->pComBuf;
	pIOI	= CB_GetDataPtrComBuf( pComBuf );
	if( pIOI->bIoiSize != 0 )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_PATH );
	}
	if( tn_s.eNvState != TN_NV_IDLE )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_OBJ_MODE );
	}
	if( ( tn_s.eState != TN_CHANGE_EDIT ) && ( tn_s.eState != TN_ADD_EDIT ) )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_OBJ_MODE );
	}
	CB_ShrinkComBuf( pComBuf, CI_IoiSize( pIOI ) );
	iReqSize = CB_GetDataSizeComBuf( pComBuf );
	if( iReqSize < sizeof( UINT16 ) )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_CONFIG_TOO_SMALL );
	}
	if( iReqSize > sizeof( UINT16 ) )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_CONFIG_TOO_BIG );
	}
#ifdef	TN_USE_ACCESS_RIGHT
	pDat	= CB_GetDataPtrComBuf( pComBuf );
	iHandle = UC_iTOiLe( *(UINT16 *)pDat );
	if( ( iGrc = tn_HandleCheck( iHandle ) ) != CI_GRC_SUCCESS )
	{
		CB_ClearComBuf( pComBuf );
		return( iGrc );
	}
#endif
	if( tn_s.eState == TN_ADD_EDIT )
	{
		tn_s.iParamId = tn_AddStatusSave.iParamId;
		for( i = 0 ; i < TN_MAX_INSTANCES ; i++ )
		{
			if( tn_AddStatusSave.afAddIns[ i ] )
			{
				tn_AddStatusSave.afAddIns[ i ] = FALSE;
				pInstance = &tn_Instance[ i ];
				tn_DeallocActiveHash( pInstance->sv.iTableIndex, pInstance );
				tn_DeallocateNameRecs( pInstance );
				tn_DeallocateInstance( pInstance );
			}
		}
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_SUCCESS );
	}
	else
	{
		tn_InitResource( TRUE );
		tn_s.nNvLoadMode = TN_NV_LOAD_RESTORE;
		if( ( iGrc = tn_LoadFromNV( NULL ) ) == CI_GRC_STILL_PROCESSING )
		{
			tn_s.xNvReqLoad.psTrrbl = psTrrbl;
			tn_s.xNvReqLoad.pComBuf = pComBuf;
		}
		else
		{
			CB_ClearComBuf( pComBuf );
		}
		return( iGrc );
	}
}

/*---------------------------------------------------------------------------
** tn_ProcessQuery()
**---------------------------------------------------------------------------
*/
UINT16	tn_ProcessQuery( CD_PacketTrrblType *psTrrbl, UINT8 bService )
{
	CB_ComBufType	*pComBuf;
	CB_ComBufType	*pComBufNew;
	CI_IoiType		*pIOI;
	UINT16			iReqSize;
	UINT8			*pDat;
	UINT16			iSize;
	UINT16			iClass;
	UINT16			iInstance;
	UINT16			iHashValue;
	UINT16			iTnInstance;

	pComBuf = psTrrbl->pComBuf;
	pIOI	= CB_GetDataPtrComBuf( pComBuf );
	if( pIOI->bIoiSize != 0 )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_PATH );
	}
	CB_ShrinkComBuf( pComBuf, CI_IoiSize( pIOI ) );
	if( ( iReqSize = CB_GetDataSizeComBuf( pComBuf ) ) < sizeof( UINT16 ) )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_CONFIG_TOO_SMALL );
	}
	pDat = CB_GetDataPtrComBuf( pComBuf );
	if( ( iSize = UC_iTOiLe( *( (UINT16 *)pDat ) ) ) > TN_SYMBOL_REGIST_MAX_BYTE )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_DATA );
	}
	if( iReqSize < ( iSize + sizeof( UINT16 ) ) )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_CONFIG_TOO_SMALL );
	}
	if( iReqSize > ( iSize + sizeof( UINT16 ) ) )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_CONFIG_TOO_BIG );
	}
	if( tn_s.eNvState >= TN_NV_READ )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_OBJ_MODE );
	}
	iHashValue = tn_HashCalc( iSize, pDat + 2, &tn_UppStringWorkBuff[ 0 ] );
	if( !tn_QueryIoi( iHashValue, iSize, &tn_UppStringWorkBuff[ 0 ], &iClass, &iInstance, &iTnInstance ) )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_CLASS_INSTANCE );
	}
	if( bService == TN_SC_QUERY )
	{
		if( ( pComBufNew = CB_TradeForBiggerClear( pComBuf, sizeof( CI_GoodReplyHeaderType ) + DL_PACKET_HEADER_SIZE
													 + sizeof( UINT16 ) + sizeof( UINT16 ) ) ) == NULL )
		{
			CB_ClearComBuf( pComBuf );
			return( CI_GRC_NO_RESOURCE );
		}
	}
	else
	{
		if( ( pComBufNew = CB_TradeForBiggerClear( pComBuf, sizeof( CI_GoodReplyHeaderType ) + DL_PACKET_HEADER_SIZE
													 + sizeof( UINT16 ) + sizeof( UINT16 ) + sizeof( UINT16 ) ) ) == NULL )
		{
			CB_ClearComBuf( pComBuf );
			return( CI_GRC_NO_RESOURCE );
		}
		CB_PreSetComBufWord( pComBufNew, UC_iTOiLe( iTnInstance ) );
	}
	CB_PreSetComBufWord( pComBufNew, UC_iTOiLe( iInstance ) );
	CB_PreSetComBufWord( pComBufNew, UC_iTOiLe( iClass ) );
	psTrrbl->pComBuf = pComBufNew;
	return( CI_GRC_SUCCESS );
}

/*---------------------------------------------------------------------------
** tn_ProcessGetInstanceList()
**---------------------------------------------------------------------------
*/
UINT16	tn_ProcessGetInstanceList( CD_PacketTrrblType *psTrrbl )
{
	CB_ComBufType				*pComBuf;
	CB_ComBufType				*pComBufNew;
	CI_IoiType					*pIOI;
	UINT16						iReqSize;
	tn_LeInstanceListReqType	*pLeInstanceListReq;
	tn_LeInstanceListResType	*pLeInstanceListRes;
	UINT16						iNumInstance;
	UINT16						iAnsSize;
	UINT16						i;
	UINT16						*piLeIns;
	UINT16						iInstance;
	tn_InstanceType 			*pInstance;
	tn_LeInsAttrType			*pLeInsAttr;
	BOOL8						fPadding;

	pComBuf = psTrrbl->pComBuf;
	pIOI	= CB_GetDataPtrComBuf( pComBuf );
	if( pIOI->bIoiSize != 0 )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_PATH );
	}
	CB_ShrinkComBuf( pComBuf, CI_IoiSize( pIOI ) );
	if( ( iReqSize = CB_GetDataSizeComBuf( pComBuf ) ) < sizeof( tn_LeInstanceListReqType ) )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_CONFIG_TOO_SMALL );
	}
	pLeInstanceListReq = ( tn_LeInstanceListReqType * )CB_GetDataPtrComBuf( pComBuf );
	iNumInstance = UC_iTOiLe( pLeInstanceListReq->iLeNumInstance );
	if( iReqSize < ( sizeof( tn_LeInstanceListReqType ) + ( iNumInstance * sizeof( UINT16 ) ) ) )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_CONFIG_TOO_SMALL );
	}
	if( iReqSize > ( sizeof( tn_LeInstanceListReqType ) + ( iNumInstance * sizeof( UINT16 ) ) ) )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_CONFIG_TOO_BIG );
	}
	if( tn_s.eNvState >= TN_NV_READ )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_OBJ_MODE );
	}
	*( (UINT16 *)&tn_ListBuffer[ 0 ] ) = UC_iTOiLe( 0 );
	iAnsSize = sizeof( UINT16 );
	piLeIns = (UINT16 *)( (UINT8 *)pLeInstanceListReq + sizeof( tn_LeInstanceListReqType ) );
	for( i = 0 ; i < iNumInstance ; i++ )
	{
		if( iAnsSize & 0x0001 )
		{
			tn_ListBuffer[ iAnsSize ] = 0;
			iAnsSize++;
			fPadding = TRUE;
		}
		else
		{
			fPadding = FALSE;
		}
		if( ( iAnsSize + sizeof( tn_LeInstanceListResType ) ) > sizeof( tn_ListBuffer ) )
		{
			if( fPadding )
			{
				iAnsSize--;
			}
			break;
		}
		pLeInstanceListRes = ( tn_LeInstanceListResType * )&tn_ListBuffer[ iAnsSize ];
		pLeInstanceListRes->iLeInstance = *piLeIns;
		pLeInstanceListRes->bPad1		= 0x00;
		iInstance = UC_iTOiLe( *piLeIns );
		if( ( iInstance < 1 )||( iInstance >= ( 1 + TN_MAX_INSTANCES ) ) )
		{
			pLeInstanceListRes->bGenStatus = CI_GRC_BAD_DATA;
			iAnsSize += sizeof( tn_LeInstanceListResType );
		}
		else
		{
			pInstance = &tn_Instance[ iInstance - 1 ];
			if( !pInstance->fActive )
			{
				pLeInstanceListRes->bGenStatus = CI_GRC_BAD_CLASS_INSTANCE;
				iAnsSize += sizeof( tn_LeInstanceListResType );
			}
			else
			{
				if( ( iAnsSize + sizeof( tn_LeInstanceListResType ) + sizeof( tn_LeInsAttrType ) + pInstance->sv.iNameSize ) > sizeof( tn_ListBuffer ) )
				{
					if( fPadding )
					{
						iAnsSize--;
					}
					break;
				}
				pLeInstanceListRes->bGenStatus = CI_GRC_SUCCESS;
				iAnsSize += sizeof( tn_LeInstanceListResType );
				pLeInsAttr = (tn_LeInsAttrType *)&tn_ListBuffer[ iAnsSize ];
				pLeInsAttr->iLeClass		= UC_iTOiLe( pInstance->sv.iClass );
				pLeInsAttr->iLeInstance 	= UC_iTOiLe( pInstance->sv.iInstance );
				pLeInsAttr->bCharacterCode	= pInstance->sv.bCharacterCode;
				pLeInsAttr->bPad1			= 0x00;
				pLeInsAttr->iLeNameSize 	= UC_iTOiLe( pInstance->sv.iNameSize );
				iAnsSize += sizeof( tn_LeInsAttrType );
				tn_GetNameRecs( pInstance, &tn_ListBuffer[ iAnsSize ] );
				iAnsSize += pInstance->sv.iNameSize;
			}
		}
		piLeIns++;
		*( (UINT16 *)&tn_ListBuffer[ 0 ] ) = UC_iTOiLe( i + 1 );
	}
	if( ( pComBufNew = CB_TradeForBiggerClear( pComBuf, sizeof( CI_GoodReplyHeaderType ) + DL_PACKET_HEADER_SIZE + iAnsSize ) ) == NULL )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_NO_RESOURCE );
	}
	psTrrbl->pComBuf = pComBufNew;
	CB_PrependComBuf( pComBufNew, &tn_ListBuffer[ 0 ], iAnsSize );
	CB_WordAlignComBuf( pComBufNew, TRUE );
	return( CI_GRC_SUCCESS );
}

/*---------------------------------------------------------------------------
** tn_ProcessCreateList()
**---------------------------------------------------------------------------
*/
UINT16	tn_ProcessCreateList( CD_PacketTrrblType *psTrrbl )
{
	CB_ComBufType				*pComBuf;
	CB_ComBufType				*pComBufNew;
	CI_IoiType					*pIOI;
	tn_LeInstanceListReqType	*pLeInstanceListReq;
	tn_LeInstanceListResType	*pLeInstanceListRes;
	UINT16						iNumInstance;
	UINT16						iAnsSize;
	UINT16						i;
	UINT16						iInstance;
	tn_InstanceType 			*pInstance;
	tn_LeInsAttrType			*pLeInsAttr;
	UINT16						iInsReqSize;
	UINT16						iReqSize;
	UINT8						*pDat;
	UINT8						*pStartDat;
	UINT16						iNameSize;
#ifdef	TN_USE_ACCESS_RIGHT
	UINT16						iHandle;
	UINT16						iGrc;
#endif

	pComBuf = psTrrbl->pComBuf;
	pIOI	= CB_GetDataPtrComBuf( pComBuf );
	if( pIOI->bIoiSize != 0 )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_PATH );
	}
	if( tn_s.eNvState != TN_NV_IDLE )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_OBJ_MODE );
	}
	if( ( tn_s.eState != TN_CHANGE_EDIT ) && ( tn_s.eState != TN_ADD_EDIT ) )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_OBJ_MODE );
	}
	CB_ShrinkComBuf( pComBuf, CI_IoiSize( pIOI ) );
	iReqSize	= CB_GetDataSizeComBuf( pComBuf );
	pDat		= CB_GetDataPtrComBuf( pComBuf );
	if( iReqSize < sizeof( UINT16 ) )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_CONFIG_TOO_SMALL );
	}
#ifdef	TN_USE_ACCESS_RIGHT
	iHandle = UC_iTOiLe( *(UINT16 *)pDat );
	if( ( iGrc = tn_HandleCheck( iHandle ) ) != CI_GRC_SUCCESS )
	{
		CB_ClearComBuf( pComBuf );
		return( iGrc );
	}
#endif
	iReqSize	-= sizeof( UINT16 );
	pDat		+= sizeof( UINT16 );
	pStartDat	= pDat;
	if( iReqSize < sizeof( tn_LeInstanceListReqType ) )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_CONFIG_TOO_SMALL );
	}
	pLeInstanceListReq = (tn_LeInstanceListReqType *)pDat;
	iNumInstance = UC_iTOiLe( pLeInstanceListReq->iLeNumInstance );
	if( iReqSize < ( sizeof( tn_LeInstanceListReqType ) + ( iNumInstance * ( sizeof( UINT16 ) + sizeof( tn_LeInsAttrType ) ) ) ) )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_CONFIG_TOO_SMALL );
	}
	*( (UINT16 *)&tn_ListBuffer[ 0 ] ) = UC_iTOiLe( 0 );
	iAnsSize = sizeof( UINT16 );
	pDat = (UINT8 *)( (UINT8 *)pLeInstanceListReq + sizeof( tn_LeInstanceListReqType ) );
	for( i = 0 ; i < iNumInstance ; i++ )
	{
		pLeInstanceListRes = ( tn_LeInstanceListResType * )&tn_ListBuffer[ iAnsSize ];
		pLeInstanceListRes->iLeInstance = *(UINT16 *)pDat;
		pLeInstanceListRes->bGenStatus	= CI_GRC_SUCCESS;
		pLeInstanceListRes->bPad1 = 0x00;
		iAnsSize += sizeof( tn_LeInstanceListResType );

		iInstance = UC_iTOiLe( *(UINT16 *)pDat );
		pDat += sizeof( UINT16 );
		pLeInsAttr = (tn_LeInsAttrType *)pDat;
		pDat += sizeof( tn_LeInsAttrType );

		iNameSize = UC_iTOiLe( pLeInsAttr->iLeNameSize );
		if( ( iNumInstance == 1 ) && ( iReqSize < ( ( sizeof( tn_LeInstanceListReqType ) + sizeof( UINT16 ) + sizeof( tn_LeInsAttrType ) + iNameSize ) ) ) )
		{
			CB_ClearComBuf( pComBuf );
			return( CI_GRC_CONFIG_TOO_SMALL );
		}
		iInsReqSize = sizeof( tn_LeInsAttrType ) + iNameSize;
		pDat += iNameSize;
		if( iNameSize & 0x0001 )
		{
			pDat++;
		}
		if( iInstance >= ( 1 + TN_MAX_INSTANCES ) )
		{
			pLeInstanceListRes->bGenStatus = CI_GRC_BAD_DATA;
		}
		else
		{
			if( iInstance == 0 )
			{
				if( ( pInstance = tn_AllocateInstance( &iInstance ) ) == NULL )
				{
					pLeInstanceListRes->bGenStatus = CI_GRC_NO_RESOURCE;
				}
			}
			else
			{
				pInstance = &tn_Instance[ iInstance - 1 ];
				if( pInstance->fActive )
				{
					pLeInstanceListRes->bGenStatus = CI_GRC_OBJ_ALREADY_EXISTS;
				}
			}
			if( pLeInstanceListRes->bGenStatus == CI_GRC_SUCCESS )
			{
				if( ( pLeInstanceListRes->bGenStatus = (UINT8)( tn_CreateSet( pInstance, iInsReqSize, (UINT8 *)pLeInsAttr ) ) ) == CI_GRC_SUCCESS )
				{
					pLeInstanceListRes->iLeInstance = UC_iTOiLe( iInstance );
					tn_s.iNumInstance++;
					if( tn_s.iMaxInstance < iInstance )
					{
						tn_s.iMaxInstance = iInstance;
					}
				}
			}
		}
		if( tn_s.eState == TN_ADD_EDIT )
		{
			if( pLeInstanceListRes->bGenStatus == CI_GRC_SUCCESS )
			{
				tn_AddStatusSave.afAddIns[ iInstance - 1 ] = TRUE;
			}
		}
		*( (UINT16 *)&tn_ListBuffer[ 0 ] ) = UC_iTOiLe( i + 1 );
	}
	if( (UINT16)( pDat - pStartDat ) < iReqSize )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_CONFIG_TOO_BIG );
	}
	if( ( pComBufNew = CB_TradeForBiggerClear( pComBuf, sizeof( CI_GoodReplyHeaderType ) + DL_PACKET_HEADER_SIZE + iAnsSize ) ) == NULL )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_NO_RESOURCE );
	}
	psTrrbl->pComBuf = pComBufNew;
	CB_PrependComBuf( pComBufNew, &tn_ListBuffer[ 0 ], iAnsSize );
	return( CI_GRC_SUCCESS );
}

/*---------------------------------------------------------------------------
** tn_ChangeStart()
**---------------------------------------------------------------------------
*/
UINT16	tn_ChangeStart( CD_PacketTrrblType *psTrrbl )
{
	CB_ComBufType	*pComBuf;
	CI_IoiType		*pIOI;
	UINT16			iReqSize;
	UINT8			*pDat;
#ifdef	TN_USE_ACCESS_RIGHT
	UINT16			iHandle;
	UINT16			iGrc;
#endif

	pComBuf = psTrrbl->pComBuf;
	pIOI	= CB_GetDataPtrComBuf( pComBuf );
	if( pIOI->bIoiSize != 0 )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_PATH );
	}
	if( tn_s.eNvState != TN_NV_IDLE )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_OBJ_MODE );
	}
	if( ( tn_s.eState != TN_RUN ) && ( tn_s.eState != TN_CHANGE_EDIT ) )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_OBJ_MODE );
	}
	CB_ShrinkComBuf( pComBuf, CI_IoiSize( pIOI ) );
	iReqSize	= CB_GetDataSizeComBuf( pComBuf );
	pDat		= CB_GetDataPtrComBuf( pComBuf );
	if( iReqSize < ( sizeof( UINT16 ) + sizeof( UINT32 ) ) )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_CONFIG_TOO_SMALL );
	}
	if( iReqSize > ( sizeof( UINT16 ) + sizeof( UINT32 ) ) )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_CONFIG_TOO_BIG );
	}
	if( !NA_DvConfigCheckWait( 0 ) )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_DEV_IN_WRONG_STATE );
	}
#ifdef	TN_USE_ACCESS_RIGHT
	if( NA_UmAccessCheck() != NA_SUCCESS )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_DEV_IN_WRONG_STATE );
	}
#endif
#ifdef	TN_USE_ACCESS_RIGHT
	iHandle = UC_iTOiLe( *(UINT16 *)pDat );
	if( ( iGrc = tn_HandleCheck( iHandle ) ) != CI_GRC_SUCCESS )
	{
		CB_ClearComBuf( pComBuf );
		return( iGrc );
	}
#endif
	pDat += sizeof( UINT16 );
	tn_s.xWdtValue = (GS_MSecType)( UC_lTOlLe( *(UINT32 *)pDat ) );
	if( ( tn_s.xWdtValue <= 0 ) || ( tn_s.xWdtValue > GS_MAX_TIMEOUT ) )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_DATA );
	}
#ifdef	TN_USE_ACCESS_RIGHT
	NA_UmAccessLockIndicate();
#endif
	tn_s.eState = TN_CHANGE_EDIT;

	CB_ClearComBuf( pComBuf );
	return( CI_GRC_SUCCESS );
}

/*---------------------------------------------------------------------------
** tn_AddStart()
**---------------------------------------------------------------------------
*/
UINT16	tn_AddStart( CD_PacketTrrblType *psTrrbl )
{
	CB_ComBufType	*pComBuf;
	CI_IoiType		*pIOI;
	UINT16			iReqSize;
	UINT8			*pDat;
	UINT16			i;
#ifdef	TN_USE_ACCESS_RIGHT
	UINT16			iHandle;
	UINT16			iGrc;
#endif

	pComBuf = psTrrbl->pComBuf;
	pIOI	= CB_GetDataPtrComBuf( pComBuf );
	if( pIOI->bIoiSize != 0 )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_PATH );
	}
	if( tn_s.eNvState != TN_NV_IDLE )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_OBJ_MODE );
	}
	if( ( tn_s.eState != TN_RUN ) && ( tn_s.eState != TN_ADD_EDIT ) )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_OBJ_MODE );
	}
	CB_ShrinkComBuf( pComBuf, CI_IoiSize( pIOI ) );
	iReqSize	= CB_GetDataSizeComBuf( pComBuf );
	pDat		= CB_GetDataPtrComBuf( pComBuf );
	if( iReqSize < ( sizeof( UINT16 ) + sizeof( UINT32 ) ) )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_CONFIG_TOO_SMALL );
	}
	if( iReqSize > ( sizeof( UINT16 ) + sizeof( UINT32 ) ) )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_CONFIG_TOO_BIG );
	}
	if( !NA_DvConfigCheckWait( 0 ) )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_DEV_IN_WRONG_STATE );
	}
#ifdef	TN_USE_ACCESS_RIGHT
	if( NA_UmAccessCheck() != NA_SUCCESS )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_DEV_IN_WRONG_STATE );
	}
#endif
#ifdef	TN_USE_ACCESS_RIGHT
	iHandle = UC_iTOiLe( *(UINT16 *)pDat );
	if( ( iGrc = tn_HandleCheck( iHandle ) ) != CI_GRC_SUCCESS )
	{
		CB_ClearComBuf( pComBuf );
		return( iGrc );
	}
#endif
	pDat += sizeof( UINT16 );
	tn_s.xWdtValue = (GS_MSecType)( UC_lTOlLe( *(UINT32 *)pDat ) );
	if( ( tn_s.xWdtValue <= 0 ) || ( tn_s.xWdtValue > GS_MAX_TIMEOUT ) )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_DATA );
	}

#ifdef	TN_USE_ACCESS_RIGHT
	NA_UmAccessLockIndicate();
#endif
	if( tn_s.eState == TN_RUN )
	{
		tn_AddStatusSave.iParamId		= tn_s.iParamId;
		tn_AddStatusSave.iNumInstance	= tn_s.iNumInstance;
		for( i = 0 ; i < TN_MAX_INSTANCES ; i++ )
		{
			tn_AddStatusSave.afAddIns[ i ] = FALSE;
		}
	}
	tn_s.eState = TN_ADD_EDIT;

	CB_ClearComBuf( pComBuf );
	return( CI_GRC_SUCCESS );
}

/*---------------------------------------------------------------------------
** tn_ChangeComplete()
**---------------------------------------------------------------------------
*/
UINT16	tn_ChangeComplete( CD_PacketTrrblType *psTrrbl )
{
	CB_ComBufType	*pComBuf;
	CI_IoiType		*pIOI;
	UINT16			iReqSize;
	UINT8			*pDat;
#ifdef	TN_USE_ACCESS_RIGHT
	UINT16			iHandle;
	UINT16			iGrc;
#endif

	pComBuf = psTrrbl->pComBuf;
	pIOI	= CB_GetDataPtrComBuf( pComBuf );
	if( pIOI->bIoiSize != 0 )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_PATH );
	}
	if( tn_s.eNvState != TN_NV_IDLE )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_OBJ_MODE );
	}
	if( tn_s.eState != TN_CHANGE_EDIT )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_OBJ_MODE );
	}
	CB_ShrinkComBuf( pComBuf, CI_IoiSize( pIOI ) );
	iReqSize = CB_GetDataSizeComBuf( pComBuf );

	if( iReqSize < ( sizeof( UINT16 ) + sizeof( UINT16 ) ) )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_CONFIG_TOO_SMALL );
	}
	if( iReqSize > ( sizeof( UINT16 ) + sizeof( UINT16 ) ) )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_CONFIG_TOO_BIG );
	}
	pDat = CB_GetDataPtrComBuf( pComBuf );
#ifdef	TN_USE_ACCESS_RIGHT
	iHandle = UC_iTOiLe( *(UINT16 *)pDat );
	if( ( iGrc = tn_HandleCheck( iHandle ) ) != CI_GRC_SUCCESS )
	{
		CB_ClearComBuf( pComBuf );
		return( iGrc );
	}
#endif
	pDat += sizeof( UINT16 );
	tn_s.iParamId = UC_iTOiLe( *(UINT16 *)pDat );

#ifdef	TN_USE_ACCESS_RIGHT
	NA_UmAccessReleaseIndicate();
#endif
	GS_StopBitMsgTimer( tn_s.xWdtTimer );

	tn_ParamUpdateIndi( TRUE, tn_s.iParamId );
	tn_s.eState = TN_RUN;

	CB_ClearComBuf( pComBuf );
	return( CI_GRC_SUCCESS );
}

/*---------------------------------------------------------------------------
** tn_AddComplete()
**---------------------------------------------------------------------------
*/
UINT16	tn_AddComplete( CD_PacketTrrblType *psTrrbl )
{
	CB_ComBufType	*pComBuf;
	CI_IoiType		*pIOI;
	UINT16			iReqSize;
	UINT8			*pDat;
	UINT16			iGrc;
#ifdef	TN_USE_ACCESS_RIGHT
	UINT16			iHandle;
#endif

	pComBuf = psTrrbl->pComBuf;
	pIOI	= CB_GetDataPtrComBuf( pComBuf );
	if( pIOI->bIoiSize != 0 )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_PATH );
	}
	if( tn_s.eNvState != TN_NV_IDLE )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_OBJ_MODE );
	}
	if( tn_s.eState != TN_ADD_EDIT )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_OBJ_MODE );
	}
	CB_ShrinkComBuf( pComBuf, CI_IoiSize( pIOI ) );
	iReqSize = CB_GetDataSizeComBuf( pComBuf );

	if( iReqSize < ( sizeof( UINT16 ) + sizeof( UINT16 ) ) )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_CONFIG_TOO_SMALL );
	}
	if( iReqSize > ( sizeof( UINT16 ) + sizeof( UINT16 ) ) )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_CONFIG_TOO_BIG );
	}
	pDat = CB_GetDataPtrComBuf( pComBuf );
#ifdef	TN_USE_ACCESS_RIGHT
	iHandle = UC_iTOiLe( *(UINT16 *)pDat );
	if( ( iGrc = tn_HandleCheck( iHandle ) ) != CI_GRC_SUCCESS )
	{
		CB_ClearComBuf( pComBuf );
		return( iGrc );
	}
#endif
	pDat += sizeof( UINT16 );
	tn_s.iParamId = UC_iTOiLe( *(UINT16 *)pDat );

#ifdef	TN_USE_ACCESS_RIGHT
	NA_UmAccessReleaseIndicate();
#endif
	GS_StopBitMsgTimer( tn_s.xWdtTimer );

	tn_ParamUpdateIndi( TRUE, tn_s.iParamId );
	tn_s.eState = TN_RUN;

	if( ( iGrc = tn_SaveToNV( NULL ) ) == CI_GRC_STILL_PROCESSING )
	{
		iGrc = CI_GRC_SUCCESS;
	}
	CB_ClearComBuf( pComBuf );
	return( iGrc );
}

/*---------------------------------------------------------------------------
** tn_KickTimer()
**---------------------------------------------------------------------------
*/
UINT16	tn_KickTimer( CD_PacketTrrblType *psTrrbl )
{
	CB_ComBufType	*pComBuf;
	CI_IoiType		*pIOI;
	UINT16			iReqSize;
#ifdef	TN_USE_ACCESS_RIGHT
	UINT8			*pDat;
	UINT16			iHandle;
	UINT16			iGrc;
#endif

	pComBuf = psTrrbl->pComBuf;
	pIOI	= CB_GetDataPtrComBuf( pComBuf );
	if( pIOI->bIoiSize != 0 )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_PATH );
	}
	if( ( tn_s.eState != TN_CHANGE_EDIT ) && ( tn_s.eState != TN_ADD_EDIT ) )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_OBJ_MODE );
	}
	if( tn_s.eNvState != TN_NV_IDLE )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_OBJ_MODE );
	}
	CB_ShrinkComBuf( pComBuf, CI_IoiSize( pIOI ) );
	iReqSize = CB_GetDataSizeComBuf( pComBuf );
	if( iReqSize < sizeof( UINT16 ) )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_CONFIG_TOO_SMALL );
	}
	if( iReqSize > sizeof( UINT16 ) )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_CONFIG_TOO_BIG );
	}
#ifdef	TN_USE_ACCESS_RIGHT
	pDat	= CB_GetDataPtrComBuf( pComBuf );
	iHandle = UC_iTOiLe( *(UINT16 *)pDat );
	if( ( iGrc = tn_HandleCheck( iHandle ) ) != CI_GRC_SUCCESS )
	{
		CB_ClearComBuf( pComBuf );
		return( iGrc );
	}
#endif
	CB_ClearComBuf( pComBuf );
	return( CI_GRC_SUCCESS );
}

/*---------------------------------------------------------------------------
** tn_CreateInstance()
**---------------------------------------------------------------------------
*/
UINT16	tn_CreateInstance( CD_PacketTrrblType *psTrrbl, UINT16 iInstance )
{
	CB_ComBufType		*pComBuf;
	CI_IoiType			*pIOI;
	UINT16				iReqSize;
	UINT8				*pDat;
	tn_InstanceType 	*pInstance;
	UINT16				iGrc;
#ifdef	TN_USE_ACCESS_RIGHT
	UINT16				iHandle;
#endif

	pComBuf = psTrrbl->pComBuf;
	pIOI	= CB_GetDataPtrComBuf( pComBuf );
	if( pIOI->bIoiSize != 0 )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_PATH );
	}
	if( tn_s.eNvState != TN_NV_IDLE )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_OBJ_MODE );
	}
	if( ( tn_s.eState != TN_CHANGE_EDIT ) && ( tn_s.eState != TN_ADD_EDIT ) )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_OBJ_MODE );
	}
	CB_ShrinkComBuf( pComBuf, CI_IoiSize( pIOI ) );
	iReqSize	= CB_GetDataSizeComBuf( pComBuf );
	pDat		= CB_GetDataPtrComBuf( pComBuf );
	if( iReqSize < sizeof( UINT16 ) )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_CONFIG_TOO_SMALL );
	}
#ifdef	TN_USE_ACCESS_RIGHT
	iHandle = UC_iTOiLe( *(UINT16 *)pDat );
	if( ( iGrc = tn_HandleCheck( iHandle ) ) != CI_GRC_SUCCESS )
	{
		CB_ClearComBuf( pComBuf );
		return( iGrc );
	}
#endif
	iReqSize	-= sizeof( UINT16 );
	pDat		+= sizeof( UINT16 );
	if( ( iInstance < 1 )||( iInstance >= ( 1 + TN_MAX_INSTANCES ) ) )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_CLASS_INSTANCE );
	}
	pInstance = &tn_Instance[ iInstance - 1 ];
	if( pInstance->fActive )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_OBJ_ALREADY_EXISTS );
	}
	if( ( iGrc = tn_CreateSet( pInstance, iReqSize, pDat ) ) != CI_GRC_SUCCESS )
	{
		CB_ClearComBuf( pComBuf );
		return( iGrc );
	}
	tn_s.iNumInstance++;
	if( tn_s.iMaxInstance < iInstance )
	{
		tn_s.iMaxInstance = iInstance;
	}
	CB_ClearComBuf( pComBuf );
	if( tn_s.eState == TN_ADD_EDIT )
	{
		tn_AddStatusSave.afAddIns[ iInstance - 1 ] = TRUE;
	}
	return( CI_GRC_SUCCESS );
}

/*---------------------------------------------------------------------------
** tn_DeleteInstance()
**---------------------------------------------------------------------------
*/
UINT16	tn_DeleteInstance( CD_PacketTrrblType *psTrrbl, UINT16 iInstance )
{
	CB_ComBufType	*pComBuf;
	CI_IoiType		*pIOI;
	tn_InstanceType *pInstance;
	UINT16			iReqSize;
#ifdef	TN_USE_ACCESS_RIGHT
	UINT8			*pDat;
	UINT16			iGrc;
	UINT16			iHandle;
#endif

	pComBuf = psTrrbl->pComBuf;
	pIOI	= CB_GetDataPtrComBuf( pComBuf );
	if( pIOI->bIoiSize != 0 )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_PATH );
	}
	if( tn_s.eNvState != TN_NV_IDLE )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_OBJ_MODE );
	}
	if( ( tn_s.eState != TN_CHANGE_EDIT ) && ( tn_s.eState != TN_ADD_EDIT ) )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_OBJ_MODE );
	}
	CB_ShrinkComBuf( pComBuf, CI_IoiSize( pIOI ) );
	iReqSize = CB_GetDataSizeComBuf( pComBuf );
	if( iReqSize < sizeof( UINT16 ) )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_CONFIG_TOO_SMALL );
	}
	if( iReqSize > sizeof( UINT16 ) )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_CONFIG_TOO_BIG );
	}
#ifdef	TN_USE_ACCESS_RIGHT
	pDat	= CB_GetDataPtrComBuf( pComBuf );
	iHandle = UC_iTOiLe( *(UINT16 *)pDat );
	if( ( iGrc = tn_HandleCheck( iHandle ) ) != CI_GRC_SUCCESS )
	{
		CB_ClearComBuf( pComBuf );
		return( iGrc );
	}
#endif
	if( ( iInstance < 1 )||( iInstance >= ( 1 + TN_MAX_INSTANCES ) ) )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_CLASS_INSTANCE );
	}
	if( tn_s.eState == TN_ADD_EDIT )
	{
		if( !tn_AddStatusSave.afAddIns[ iInstance - 1 ] )
		{
			CB_ClearComBuf( pComBuf );
			return( CI_GRC_BAD_OBJ_MODE );
		}
	}
	pInstance = &tn_Instance[ iInstance - 1 ];
	if( !pInstance->fActive )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_CLASS_INSTANCE );
	}
	tn_DeallocActiveHash( pInstance->sv.iTableIndex, pInstance );
	tn_DeallocateNameRecs( pInstance );
	tn_DeallocateInstance( pInstance );

	CB_ClearComBuf( pComBuf );
	if( tn_s.eState == TN_ADD_EDIT )
	{
		tn_AddStatusSave.afAddIns[ iInstance - 1 ] = FALSE;
	}
	return( CI_GRC_SUCCESS );
}

/*---------------------------------------------------------------------------
** tn_GetAttributeAllInstance()
**---------------------------------------------------------------------------
*/
UINT16	tn_GetAttributeAllInstance( CD_PacketTrrblType *psTrrbl, UINT16 iInstance )
{
	CB_ComBufType		*pComBuf;
	CB_ComBufType		*pComBufNew;
	CI_IoiType			*pIOI;
	tn_InstanceType 	*pInstance;
	tn_LeInsAttrType	*pLeInsAttr;

	pComBuf = psTrrbl->pComBuf;
	pIOI	= CB_GetDataPtrComBuf( pComBuf );
	if( pIOI->bIoiSize != 0 )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_PATH );
	}
	if( tn_s.eNvState >= TN_NV_READ )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_OBJ_MODE );
	}
	if( ( iInstance < 1 )||( iInstance >= ( 1 + TN_MAX_INSTANCES ) ) )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_CLASS_INSTANCE );
	}
	pInstance = &tn_Instance[ iInstance - 1 ];
	if( !pInstance->fActive )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_CLASS_INSTANCE );
	}
	if( ( pComBufNew = CB_TradeForBiggerClear( pComBuf, sizeof( CI_GoodReplyHeaderType ) + DL_PACKET_HEADER_SIZE + sizeof( tn_LeInsAttrType ) + pInstance->sv.iNameSize ) ) == NULL )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_NO_RESOURCE );
	}
	psTrrbl->pComBuf = pComBufNew;
	CB_ExpandComBuf( pComBufNew, pInstance->sv.iNameSize );
	tn_GetNameRecs( pInstance, (UINT8 *)CB_GetDataPtrComBuf( pComBufNew ) );
	CB_WordAlignComBuf( pComBufNew, TRUE );
	CB_ExpandComBuf( pComBufNew, sizeof( tn_LeInsAttrType ) );
	pLeInsAttr = (tn_LeInsAttrType *)CB_GetDataPtrComBuf( pComBufNew );
	pLeInsAttr->iLeClass		= UC_iTOiLe( pInstance->sv.iClass );
	pLeInsAttr->iLeInstance 	= UC_iTOiLe( pInstance->sv.iInstance );
	pLeInsAttr->bCharacterCode	= pInstance->sv.bCharacterCode;
	pLeInsAttr->bPad1			= 0x00;
	pLeInsAttr->iLeNameSize 	= UC_iTOiLe( pInstance->sv.iNameSize );
	return( CI_GRC_SUCCESS );
}

/*---------------------------------------------------------------------------
** tn_GetAttributeSingleInstance()
**---------------------------------------------------------------------------
*/
UINT16	tn_GetAttributeSingleInstance( CD_PacketTrrblType *psTrrbl, UINT16 iInstance )
{
	CB_ComBufType		*pComBuf;
	CB_ComBufType		*pComBufNew;
	UINT16				iAttribute;
	UINT16				iGrc;
	CI_IoiType			*pIOI;
	tn_InstanceType 	*pInstance;
	UINT16				iNameSize;

	pComBuf = psTrrbl->pComBuf;
	if( ( iGrc = CI_ParseIoi( pComBuf, NULL, &iAttribute ) ) != CI_GRC_SUCCESS )
	{
		CB_ClearComBuf( pComBuf );
		return( iGrc );
	}
	pIOI	= CB_GetDataPtrComBuf( pComBuf );
	if( pIOI->bIoiSize != 0 )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_PATH );
	}
	if( tn_s.eNvState >= TN_NV_READ )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_OBJ_MODE );
	}
	if( ( iInstance < 1 )||( iInstance >= ( 1 + TN_MAX_INSTANCES ) ) )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_CLASS_INSTANCE );
	}
	pInstance = &tn_Instance[ iInstance - 1 ];
	if( !pInstance->fActive )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_CLASS_INSTANCE );
	}
	switch( iAttribute )
	{
		case TN_IA_CLASS_ID:
			if( ( pComBufNew = CB_TradeForBiggerClear( pComBuf, sizeof( CI_GoodReplyHeaderType ) + DL_PACKET_HEADER_SIZE + sizeof( UINT16 ) ) ) == NULL )
			{
				CB_ClearComBuf( pComBuf );
				return( CI_GRC_NO_RESOURCE );
			}
			psTrrbl->pComBuf = pComBufNew;
			CB_PreSetComBufWord( pComBufNew, UC_iTOiLe( pInstance->sv.iClass ) );
			return( CI_GRC_SUCCESS );

		case TN_IA_INSTANCE_ID:
			if( ( pComBufNew = CB_TradeForBiggerClear( pComBuf, sizeof( CI_GoodReplyHeaderType ) + DL_PACKET_HEADER_SIZE + sizeof( UINT16 ) ) ) == NULL )
			{
				CB_ClearComBuf( pComBuf );
				return( CI_GRC_NO_RESOURCE );
			}
			psTrrbl->pComBuf = pComBufNew;
			CB_PreSetComBufWord( pComBufNew, UC_iTOiLe( pInstance->sv.iInstance ) );
			return( CI_GRC_SUCCESS );

		case TN_IA_CHARACTER_CODE:
			if( ( pComBufNew = CB_TradeForBiggerClear( pComBuf, sizeof( CI_GoodReplyHeaderType ) + DL_PACKET_HEADER_SIZE + sizeof( UINT8 ) ) ) == NULL )
			{
				CB_ClearComBuf( pComBuf );
				return( CI_GRC_NO_RESOURCE );
			}
			psTrrbl->pComBuf = pComBufNew;
			CB_PreSetComBuf( pComBufNew, pInstance->sv.bCharacterCode );
			return( CI_GRC_SUCCESS );

		case TN_IA_NAME:
			if( ( pComBufNew = CB_TradeForBiggerClear( pComBuf, sizeof( CI_GoodReplyHeaderType ) + DL_PACKET_HEADER_SIZE + sizeof( UINT16 ) + pInstance->sv.iNameSize ) ) == NULL )
			{
				CB_ClearComBuf( pComBuf );
				return( CI_GRC_NO_RESOURCE );
			}
			psTrrbl->pComBuf = pComBufNew;
			CB_ExpandComBuf( pComBufNew, pInstance->sv.iNameSize );
			tn_GetNameRecs( pInstance, (UINT8 *)CB_GetDataPtrComBuf( pComBufNew ) );
			iNameSize = UC_iTOiLe( pInstance->sv.iNameSize);
			CB_PrependComBuf( pComBufNew, &iNameSize, sizeof( pInstance->sv.iNameSize ));
			return( CI_GRC_SUCCESS );

		default:
			CB_ClearComBuf( pComBuf );
			return( CI_GRC_UNDEFINED_ATTR );
	}
}

/*---------------------------------------------------------------------------
** tn_ProcessRequest()
**---------------------------------------------------------------------------
*/
void	tn_ProcessRequest( CD_PacketTrrblType *psTrrbl )
{
	CB_ComBufType	*pComBuf;
	CI_IoiType		*pIOI;
	UINT8			bService;
	UINT16			iGrc;

	if( ( tn_s.eState == TN_CHANGE_EDIT ) || ( tn_s.eState == TN_ADD_EDIT ) )
	{
		GS_ReloadBitMsgTimer( tn_s.xWdtTimer, tn_s.xWdtValue );
	}
	/*
	** A received packet with a class or instance service
	** or attribute request. Pull out the combuf pointer and service
	** code if we need to return the packet later.
	*/
	pComBuf  = psTrrbl->pComBuf;
	pIOI	 = CB_GetDataPtrComBuf(pComBuf);
	bService = pIOI->bService;
	/*
	** Class or instance request?
	*/
	if( psTrrbl->iInstance == 0 )
	{
		/*
		** Class attributes
		*/
		switch( bService )
		{
			case CI_SC_CREATE:
				iGrc = tn_CreateClassInstance( psTrrbl );
				break;

			case CI_SC_DELETE:
				iGrc = tn_DeleteAllInstance( psTrrbl );
				break;

			case CI_SC_GET_ATTR_ALL:
				iGrc = tn_GetAttributeAllClass( psTrrbl );
				break;

			case CI_SC_GET_ATTR_SINGLE:
				iGrc = tn_GetAttributeSingleClass( psTrrbl );
				break;

			case CI_SC_SAVE:
				iGrc = tn_ProcessSave( psTrrbl );
				break;

			case CI_SC_RESTORE:
				iGrc = tn_ProcessRestore( psTrrbl );
				break;

			case TN_SC_SET_ID_NUMBER:
				iGrc = tn_SetIdNumber( psTrrbl );
				break;

			case TN_SC_QUERY:
			case TN_SC_QUERY_EX:
				iGrc = tn_ProcessQuery( psTrrbl, bService );
				break;

			case TN_SC_GET_INSTANCE_LIST:
				iGrc = tn_ProcessGetInstanceList( psTrrbl );
				break;

			case TN_SC_CREATE_LIST:
				iGrc = tn_ProcessCreateList( psTrrbl );
				break;

			case TN_SC_CHANGE_START:
				iGrc = tn_ChangeStart( psTrrbl );
				break;

			case TN_SC_CHANGE_COMPLETE:
				iGrc = tn_ChangeComplete( psTrrbl );
				break;

			case TN_SC_KICK_TIMER:
				iGrc = tn_KickTimer( psTrrbl );
				break;

			case TN_SC_NONBLOCKING_SAVE:
				iGrc = tn_ProcessNonBlockSave( psTrrbl );
				break;

			case TN_SC_ABORT:
				iGrc = tn_ProcessAbort( psTrrbl );
				break;

			case TN_SC_ADD_START:
				iGrc = tn_AddStart( psTrrbl );
				break;

			case TN_SC_ADD_COMPLETE:
				iGrc = tn_AddComplete( psTrrbl );
				break;

			default:
				CB_ClearComBuf( pComBuf );
				iGrc = CI_GRC_BAD_SERVICE;
				break;
		}
	}
	/*
	** Instance attributes
	*/
	else
	{
		switch( bService )
		{
			case CI_SC_CREATE:
				iGrc = tn_CreateInstance( psTrrbl, psTrrbl->iInstance );
				break;

			case CI_SC_DELETE:
				iGrc = tn_DeleteInstance( psTrrbl, psTrrbl->iInstance );
				break;

			case CI_SC_GET_ATTR_ALL:
				iGrc = tn_GetAttributeAllInstance( psTrrbl, psTrrbl->iInstance );
				break;

			case CI_SC_GET_ATTR_SINGLE:
				iGrc = tn_GetAttributeSingleInstance( psTrrbl, psTrrbl->iInstance );
				break;

			default:
				/*
				** Unsupported Service Code
				*/
				CB_ClearComBuf( pComBuf );
				iGrc = CI_GRC_BAD_SERVICE;
				break;
		}
	}
	if( iGrc != CI_GRC_STILL_PROCESSING )
	{
		pComBuf  = psTrrbl->pComBuf;
		CI_PrependReplyHeader( pComBuf, bService, iGrc );
		GS_ReturnTrrblCombuf( psTrrbl );
	}
}

/*---------------------------------------------------------------------------
** tn_ProcessHandleRelease()
**---------------------------------------------------------------------------
*/
void	tn_ProcessHandleRelease( TN_HandleRelTrrblType *psTrrbl )
{
	UINT16			i;
	tn_InstanceType *pInstance;

	/*
	** Verify that we're in edit mode.
	*/
	if( ( tn_s.eState != TN_CHANGE_EDIT ) && ( tn_s.eState != TN_ADD_EDIT ) )
	{
		psTrrbl->eStatus = TN_BAD_OBJ_MODE;
		GS_ReturnTrrbl( psTrrbl );
		return;
	}
	if( tn_s.eNvState != TN_NV_IDLE )
	{
		psTrrbl->eStatus = TN_BAD_OBJ_MODE;
		GS_ReturnTrrbl( psTrrbl );
		return;
	}
	GS_StopBitMsgTimer( tn_s.xWdtTimer );

	if( tn_s.eState == TN_ADD_EDIT )
	{
		tn_s.iParamId = tn_AddStatusSave.iParamId;
		for( i = 0 ; i < TN_MAX_INSTANCES ; i++ )
		{
			if( tn_AddStatusSave.afAddIns[ i ] )
			{
				tn_AddStatusSave.afAddIns[ i ] = FALSE;
				pInstance = &tn_Instance[ i ];
				tn_DeallocActiveHash( pInstance->sv.iTableIndex, pInstance );
				tn_DeallocateNameRecs( pInstance );
				tn_DeallocateInstance( pInstance );
			}
		}
#ifdef	TN_USE_ACCESS_RIGHT
		NA_UmAccessReleaseIndicate();
#endif
		tn_s.eState = TN_RUN;
		tn_SaveToNV( NULL );
		psTrrbl->eStatus = NA_SUCCESS;
		GS_ReturnTrrbl( psTrrbl );
	}
	else
	{
		tn_InitResource( TRUE );
		tn_s.xNvReqLoad.psTrrbl = (CD_PacketTrrblType *)psTrrbl;
		tn_s.nNvLoadMode = TN_NV_LOAD_HANDLE_RELEASE;
		tn_LoadFromNV( NULL );
	}
}

/*---------------------------------------------------------------------------
** tn_EditTimeOut()
**---------------------------------------------------------------------------
*/
void	tn_EditTimeOut( void )
{
	UINT16			i;
	tn_InstanceType *pInstance;

	/*
	** Verify that we're in edit mode.
	*/
	if( ( tn_s.eState != TN_CHANGE_EDIT ) && ( tn_s.eState != TN_ADD_EDIT ) )
	{
		return;
	}
	if( tn_s.eNvState != TN_NV_IDLE )
	{
		return;
	}
	if( tn_s.eState == TN_ADD_EDIT )
	{
		tn_s.iParamId = tn_AddStatusSave.iParamId;
		for( i = 0 ; i < TN_MAX_INSTANCES ; i++ )
		{
			if( tn_AddStatusSave.afAddIns[ i ] )
			{
				tn_AddStatusSave.afAddIns[ i ] = FALSE;
				pInstance = &tn_Instance[ i ];
				tn_DeallocActiveHash( pInstance->sv.iTableIndex, pInstance );
				tn_DeallocateNameRecs( pInstance );
				tn_DeallocateInstance( pInstance );
			}
		}
#ifdef	TN_USE_ACCESS_RIGHT
		NA_UmAccessReleaseIndicate();
#endif
		tn_s.eState = TN_RUN;
		tn_SaveToNV( NULL );
	}
	else
	{
		tn_InitResource( TRUE );
		tn_s.nNvLoadMode = TN_NV_LOAD_EDIT_TIMEOUT;
		tn_LoadFromNV( NULL );
	}
}

#ifdef	TN_USE_CF
/*---------------------------------------------------------------------------
** tn_CfFileSize()
**---------------------------------------------------------------------------
*/
UINT32	tn_CfFileSize( void )
{
	UINT32			lRetSize;
	tn_InstanceType *pInstance;
	UINT16			iInsStart;

	lRetSize = 48 + sizeof( UINT16 ) + sizeof( UINT16 );
	iInsStart = 1;
	while( 1 )
	{
		if( ( pInstance = tn_FindActiveInstance( iInsStart ) ) == NULL )
		{
			break;
		}
		iInsStart = pInstance->sv.iInstanceNumber + 1;
		lRetSize += sizeof( UINT16 );
		lRetSize += sizeof( tn_LeInsAttrType );
		lRetSize += ( UINT32 )pInstance->sv.iNameSize;
		if( pInstance->sv.iNameSize & 0x0001 )
		{
			lRetSize++;
		}
	}
	return( lRetSize );
}
#endif

/****************************************************************************
**
** Public Services
**
*****************************************************************************
*/
#ifdef	TN_USE_CF
/*---------------------------------------------------------------------------
** NAT_TNS_DownloadParameter()
**---------------------------------------------------------------------------
*/
UINT16	NAT_TNS_DownloadParameter( FNSM0_SP_MEDIA_INFO *MInfo, MTFILE *fp, UINT32 *DlByte )
{
	INT32				lLengs;
	UINT16				iReturnCode;
	UINT16				iNumInstance;
	UINT16				iParamId;
	UINT16				i;
	UINT16				iInstance;
	tn_LeInsAttrType	*pLeInsAttr;
	tn_InstanceType 	*pInstance;
	UINT16				iNameSize, iReqNameSize;

	iReturnCode = R_NORMAL_END;
	iParamId = 0;
	tn_InitResource( TRUE );
	*DlByte = 0;
	if( fp == NULL )
	{
		iReturnCode = R_NORMAL_END;
		goto BailOut;
	}
	if( ( lLengs = ( (INT32)fp->fsp.p.dire.filesize - 48 ) ) < 0 )
	{
		iReturnCode = R_MEMORY_ERR;
		goto BailOut;
	}
	*DlByte = 0;
	if( lLengs == 0 )
	{
		iReturnCode = R_NORMAL_END;
		goto BailOut;
	}
	if( mt_fread( &tn_CfWorkBuff[ 0 ], 1, sizeof( UINT16 ), fp ) != sizeof( UINT16 ) )
	{
		iReturnCode = R_RENEW_FAIL;
		goto BailOut;
	}
	if( ( tn_CfWorkBuff[ 0 ] != 0 )||( tn_CfWorkBuff[ 1 ] != 0 ) )
	{
		iReturnCode = R_RD_NO_FILE;
		goto BailOut;
	}
	mt_fseek( fp, 48, (UINT32)SEEK_SET );
	if( mt_fread( &tn_CfWorkBuff[ 0 ], 1, sizeof( UINT16 ), fp ) != sizeof( UINT16 ) )
	{
		iReturnCode = R_RENEW_FAIL;
		goto BailOut;
	}
	iParamId = UC_iTOiLe( *(UINT16 *)tn_CfWorkBuff );
	*DlByte += sizeof( UINT16 );
	lLengs	-= sizeof( UINT16 );
	if( mt_fread( &tn_CfWorkBuff[ 0 ], 1, sizeof( UINT16 ), fp ) != sizeof( UINT16 ) )
	{
		iReturnCode = R_RENEW_FAIL;
		goto BailOut;
	}
	iNumInstance = UC_iTOiLe( *(UINT16 *)tn_CfWorkBuff );
	*DlByte += sizeof( UINT16 );
	lLengs	-= sizeof( UINT16 );
	for( i = 0 ; i < iNumInstance ; i++ )
	{
		if( mt_fread( &tn_CfWorkBuff[ 0 ], 1, sizeof( UINT16 ), fp ) != sizeof( UINT16 ) )
		{
			iReturnCode = R_RENEW_FAIL;
			goto BailOut;
		}
		iInstance = UC_iTOiLe( *(UINT16 *)tn_CfWorkBuff );
		*DlByte += sizeof( UINT16 );
		lLengs	-= sizeof( UINT16 );
		if( mt_fread( &tn_CfWorkBuff[ 0 ], 1, sizeof( tn_LeInsAttrType ), fp ) != sizeof( tn_LeInsAttrType ) )
		{
			iReturnCode = R_RENEW_FAIL;
			goto BailOut;
		}
		pLeInsAttr = (tn_LeInsAttrType *)tn_CfWorkBuff;
		*DlByte += sizeof( tn_LeInsAttrType );
		lLengs	-= sizeof( tn_LeInsAttrType );
		iNameSize = UC_iTOiLe( pLeInsAttr->iLeNameSize );
		iReqNameSize = ( iNameSize & 0x0001 ) ? iNameSize + 1 : iNameSize;
		if( iReqNameSize > ( sizeof( tn_CfWorkBuff ) - sizeof( tn_LeInsAttrType ) ) )
		{
			iReturnCode = R_RENEW_FAIL;
			goto BailOut;
		}
		if( mt_fread( &tn_CfWorkBuff[ sizeof( tn_LeInsAttrType ) ], 1, iReqNameSize, fp ) != iReqNameSize )
		{
			iReturnCode = R_RENEW_FAIL;
			goto BailOut;
		}
		*DlByte += iReqNameSize;
		lLengs	-= iReqNameSize;
		if( ( iInstance == 0 )||( iInstance >= ( 1 + TN_MAX_INSTANCES ) ) )
		{
			iReturnCode = R_RENEW_FAIL;
			goto BailOut;
		}
		pInstance = &tn_Instance[ iInstance - 1 ];
		if( pInstance->fActive )
		{
			iReturnCode = R_RENEW_FAIL;
			goto BailOut;
		}
		if( tn_CreateSet( pInstance, sizeof( tn_LeInsAttrType ) + iNameSize, (UINT8 *)pLeInsAttr ) != CI_GRC_SUCCESS )
		{
			iReturnCode = R_RENEW_FAIL;
			goto BailOut;
		}
		tn_s.iNumInstance++;
		if( tn_s.iMaxInstance < iInstance )
		{
			tn_s.iMaxInstance = iInstance;
		}
	}
BailOut:
	if( iReturnCode == R_NORMAL_END )
	{
		tn_s.iParamId	= iParamId;
		tn_fCfRead		= TRUE;
	}
	else
	{
		tn_InitResource( TRUE );
	}
	return( iReturnCode );
}

/*---------------------------------------------------------------------------
** NAT_TNS_UploadParameter
**---------------------------------------------------------------------------
*/
UINT16	NAT_TNS_UploadParameter( FNSM0_SP_MEDIA_INFO *MInfo, MTFILE *fp, UINT32 *UlByte )
{
	UINT16				iReturnCode;
	UINT16				iInsStart;
	tn_InstanceType 	*pInstance;
	tn_LeInsAttrType	*pLeInsAttr;
	UINT16				iWriteInsSize;

	if( tn_s.eState != TN_RUN )
	{
		return( R_MEMORY_ERR );
	}
	GS_GetSemaphore( CIP_SID_TN_BUFFER );
	{
		if( tn_s.eNvState >= TN_NV_READ )
		{
			GS_PutSemaphore( CIP_SID_TN_BUFFER );
			return( R_MEMORY_ERR );
		}
		iReturnCode = R_NORMAL_END;
		if( MInfo->empty_capa < tn_CfFileSize() )
		{
			iReturnCode = R_AREA_OVER;
			goto BailOut;
		}
		UC_SetMem( &tn_CfWorkBuff[ 0 ], 0x00, 48 );
		if( mt_fwrite( &tn_CfWorkBuff[ 0 ], 1, 48, fp ) != 48 )
		{
			iReturnCode = R_MEMORY_ERR;
			goto BailOut;
		}
		*UlByte = 0;
		*(UINT16 *)tn_CfWorkBuff = UC_iTOiLe( tn_s.iParamId );
		if( mt_fwrite( &tn_CfWorkBuff[ 0 ], 1, sizeof( UINT16 ), fp ) != sizeof( UINT16 ) )
		{
			iReturnCode = R_MEMORY_ERR;
			goto BailOut;
		}
		*UlByte += sizeof( UINT16 );
		*(UINT16 *)tn_CfWorkBuff = UC_iTOiLe( tn_s.iNumInstance );
		if( mt_fwrite( &tn_CfWorkBuff[ 0 ], 1, sizeof( UINT16 ), fp ) != sizeof( UINT16 ) )
		{
			iReturnCode = R_MEMORY_ERR;
			goto BailOut;
		}
		*UlByte += sizeof( UINT16 );
		iInsStart = 1;
		while( 1 )
		{
			if( ( pInstance = tn_FindActiveInstance( iInsStart ) ) == NULL )
			{
				goto BailOut;
			}
			iInsStart = pInstance->sv.iInstanceNumber + 1;
			*(UINT16 *)tn_CfWorkBuff = UC_iTOiLe( pInstance->sv.iInstanceNumber );
			if( mt_fwrite( &tn_CfWorkBuff[ 0 ], 1, sizeof( UINT16 ), fp ) != sizeof( UINT16 ) )
			{
				iReturnCode = R_MEMORY_ERR;
				goto BailOut;
			}
			*UlByte += sizeof( UINT16 );
			pLeInsAttr = (tn_LeInsAttrType *)&tn_CfWorkBuff[ 0 ];
			pLeInsAttr->iLeClass		= UC_iTOiLe( pInstance->sv.iClass );
			pLeInsAttr->iLeInstance 	= UC_iTOiLe( pInstance->sv.iInstance );
			pLeInsAttr->bCharacterCode	= pInstance->sv.bCharacterCode;
			pLeInsAttr->bPad1			= 0x00;
			pLeInsAttr->iLeNameSize 	= UC_iTOiLe( pInstance->sv.iNameSize );
			if( pInstance->sv.iNameSize > ( sizeof( tn_CfWorkBuff ) - sizeof( tn_LeInsAttrType ) ) )
			{
				iReturnCode = R_MEMORY_ERR;
				goto BailOut;
			}
			tn_GetNameRecs( pInstance, &tn_CfWorkBuff[ sizeof( tn_LeInsAttrType ) ] );
			iWriteInsSize = sizeof( tn_LeInsAttrType ) + pInstance->sv.iNameSize;
			if( pInstance->sv.iNameSize & 0x0001 )
			{
				tn_CfWorkBuff[ iWriteInsSize ] = 0x00;
				iWriteInsSize++;
			}
			if( mt_fwrite( &tn_CfWorkBuff[ 0 ], 1, iWriteInsSize, fp ) != iWriteInsSize )
			{
				iReturnCode = R_MEMORY_ERR;
				goto BailOut;
			}
			*UlByte += iWriteInsSize;
		}
	}
BailOut:
	GS_PutSemaphore( CIP_SID_TN_BUFFER );
	return( iReturnCode );
}

/*---------------------------------------------------------------------------
** NAT_TNS_CompareParameter
**---------------------------------------------------------------------------
*/
UINT16	NAT_TNS_CompareParameter( MTFILE *fp, UINT32 *CmpByte )
{
	INT32				lLengs;
	UINT16				i, j;
	UINT16				iReturnCode;
	UINT16				iInstance;
	tn_InstanceType 	*pInstance;
	tn_LeInsAttrType	*pLeInsAttr;
	UINT16				iReqNameSize;

	if( tn_s.eState != TN_RUN )
	{
		return( R_MEMORY_ERR );
	}
	GS_GetSemaphore( CIP_SID_TN_BUFFER );
	{
		if( tn_s.eNvState >= TN_NV_READ )
		{
			GS_PutSemaphore( CIP_SID_TN_BUFFER );
			return( R_MEMORY_ERR );
		}
		iReturnCode = R_NORMAL_END;
		if( ( lLengs = ( (INT32)fp->fsp.p.dire.filesize - 48 ) ) < 0 )
		{
			iReturnCode = R_MEMORY_ERR;
			goto BailOut;
		}
		*CmpByte = 0;
		if( lLengs == 0 )
		{
			if( tn_s.iNumInstance != 0 )
			{
				iReturnCode = R_RD_VF_ERR;
			}
			goto BailOut;
		}
		if( mt_fread( &tn_CfWorkBuff[ 0 ], 1, sizeof( UINT16 ), fp ) != sizeof( UINT16 ) )
		{
			iReturnCode = R_MEMORY_ERR;
			goto BailOut;
		}
		if( ( tn_CfWorkBuff[ 0 ] != 0 )||( tn_CfWorkBuff[ 1 ] != 0 ) )
		{
			iReturnCode = R_RD_VF_ERR;
			goto BailOut;
		}
		mt_fseek( fp, 48, (UINT32)SEEK_SET );
		if( mt_fread( &tn_CfWorkBuff[ 0 ], 1, sizeof( UINT16 ), fp ) != sizeof( UINT16 ) )
		{
			iReturnCode = R_MEMORY_ERR;
			goto BailOut;
		}
		if( UC_iTOiLe( *(UINT16 *)tn_CfWorkBuff ) != tn_s.iParamId )
		{
			iReturnCode = R_RD_VF_ERR;
			goto BailOut;
		}
		*CmpByte += sizeof( UINT16 );
		if( mt_fread( &tn_CfWorkBuff[ 0 ], 1, sizeof( UINT16 ), fp ) != sizeof( UINT16 ) )
		{
			iReturnCode = R_MEMORY_ERR;
			goto BailOut;
		}
		if( UC_iTOiLe( *(UINT16 *)tn_CfWorkBuff ) != tn_s.iNumInstance )
		{
			iReturnCode = R_RD_VF_ERR;
			goto BailOut;
		}
		*CmpByte += sizeof( UINT16 );
		for( i = 0 ; i < tn_s.iNumInstance ; i++ )
		{
			if( mt_fread( &tn_CfWorkBuff[ 0 ], 1, sizeof( UINT16 ), fp ) != sizeof( UINT16 ) )
			{
				iReturnCode = R_MEMORY_ERR;
				goto BailOut;
			}
			*CmpByte += sizeof( UINT16 );
			iInstance = UC_iTOiLe( *(UINT16 *)tn_CfWorkBuff );
			if( ( iInstance == 0 )||( iInstance >= ( 1 + TN_MAX_INSTANCES ) ) )
			{
				iReturnCode = R_RD_VF_ERR;
				goto BailOut;
			}
			pInstance = &tn_Instance[ iInstance - 1 ];
			if( !pInstance->fActive )
			{
				iReturnCode = R_RD_VF_ERR;
				goto BailOut;
			}
			if( mt_fread( &tn_CfWorkBuff[ 0 ], 1, sizeof( tn_LeInsAttrType ), fp ) != sizeof( tn_LeInsAttrType ) )
			{
				iReturnCode = R_MEMORY_ERR;
				goto BailOut;
			}
			*CmpByte += sizeof( tn_LeInsAttrType );
			pLeInsAttr = (tn_LeInsAttrType *)&tn_CfWorkBuff[ 0 ];
			if( ( pLeInsAttr->iLeClass			!= UC_iTOiLe( pInstance->sv.iClass ) )||
				( pLeInsAttr->iLeInstance		!= UC_iTOiLe( pInstance->sv.iInstance ) )||
				( pLeInsAttr->bCharacterCode	!= pInstance->sv.bCharacterCode )||
				( pLeInsAttr->iLeNameSize		!= UC_iTOiLe( pInstance->sv.iNameSize ) ) )
			{
				iReturnCode = R_RD_VF_ERR;
				goto BailOut;
			}
			if( ( iReqNameSize = pInstance->sv.iNameSize ) > TN_SYMBOL_REGIST_MAX_BYTE )
			{
				iReturnCode = R_RD_VF_ERR;
				goto BailOut;
			}
			if( iReqNameSize & 0x0001 )
			{
				iReqNameSize++;
			}
			if( mt_fread( &tn_CfWorkBuff[ 0 ], 1, iReqNameSize, fp ) != iReqNameSize )
			{
				iReturnCode = R_MEMORY_ERR;
				goto BailOut;
			}
			for( j = 0 ; j < iReqNameSize ; j++ )
			{
				tn_UppStringWorkBuff[ j ] = UC_Upper( tn_CfWorkBuff[ j ] );
			}
			*CmpByte += iReqNameSize;
			if( !tn_CompareNameRecs( pInstance, &tn_UppStringWorkBuff[ 0 ] ) )
			{
				iReturnCode = R_RD_VF_ERR;
				goto BailOut;
			}
		}
	}
BailOut:
	GS_PutSemaphore( CIP_SID_TN_BUFFER );
	return( iReturnCode );
}

/*---------------------------------------------------------------------------
** NAT_TNS_DownloadFile()
**---------------------------------------------------------------------------
*/
UINT16	NAT_TNS_DownloadFile( FNSM0_SP_MEDIA_INFO *MInfo, MTFILE *fp, UINT32 *DlByte )
{
	INT32				lLengs;
	UINT16				iReturnCode;
	UINT16				iNumInstance;
	UINT16				iParamId;
	UINT16				i;
	UINT16				iInstance;
	tn_LeInsAttrType	*pLeInsAttr;
	tn_InstanceType 	*pInstance;
	UINT16				iNameSize, iReqNameSize;

	if( tn_s.eState != TN_CHANGE_EDIT )
	{
		return( R_MEMORY_ERR );
	}
	GS_GetSemaphore( CIP_SID_TN_BUFFER );
	{
		if( tn_s.eNvState != TN_NV_IDLE )
		{
			GS_PutSemaphore( CIP_SID_TN_BUFFER );
			return( R_MEMORY_ERR );
		}
		iReturnCode = R_NORMAL_END;
		iParamId = 0;
		tn_InitResource( TRUE );
		*DlByte = 0;
		if( fp == NULL )
		{
			iReturnCode = R_NORMAL_END;
			goto BailOut;
		}
		if( ( lLengs = ( (INT32)fp->fsp.p.dire.filesize - 48 ) ) < 0 )
		{
			iReturnCode = R_MEMORY_ERR;
			goto BailOut;
		}
		if( lLengs == 0 )
		{
			iReturnCode = R_NORMAL_END;
			goto BailOut;
		}
		if( mt_fread( &tn_CfWorkBuff[ 0 ], 1, sizeof( UINT16 ), fp ) != sizeof( UINT16 ) )
		{
			iReturnCode = R_RENEW_FAIL;
			goto BailOut;
		}
		if( ( tn_CfWorkBuff[ 0 ] != 0 )||( tn_CfWorkBuff[ 1 ] != 0 ) )
		{
			iReturnCode = R_RD_NO_FILE;
			goto BailOut;
		}
		mt_fseek( fp, 48, (UINT32)SEEK_SET );
		if( mt_fread( &tn_CfWorkBuff[ 0 ], 1, sizeof( UINT16 ), fp ) != sizeof( UINT16 ) )
		{
			iReturnCode = R_RENEW_FAIL;
			goto BailOut;
		}
		iParamId = UC_iTOiLe( *(UINT16 *)tn_CfWorkBuff );
		*DlByte += sizeof( UINT16 );
		lLengs	-= sizeof( UINT16 );
		if( mt_fread( &tn_CfWorkBuff[ 0 ], 1, sizeof( UINT16 ), fp ) != sizeof( UINT16 ) )
		{
			iReturnCode = R_RENEW_FAIL;
			goto BailOut;
		}
		iNumInstance = UC_iTOiLe( *(UINT16 *)tn_CfWorkBuff );
		*DlByte += sizeof( UINT16 );
		lLengs	-= sizeof( UINT16 );
		for( i = 0 ; i < iNumInstance ; i++ )
		{
			if( mt_fread( &tn_CfWorkBuff[ 0 ], 1, sizeof( UINT16 ), fp ) != sizeof( UINT16 ) )
			{
				iReturnCode = R_RENEW_FAIL;
				goto BailOut;
			}
			iInstance = UC_iTOiLe( *(UINT16 *)tn_CfWorkBuff );
			*DlByte += sizeof( UINT16 );
			lLengs	-= sizeof( UINT16 );
			if( mt_fread( &tn_CfWorkBuff[ 0 ], 1, sizeof( tn_LeInsAttrType ), fp ) != sizeof( tn_LeInsAttrType ) )
			{
				iReturnCode = R_RENEW_FAIL;
				goto BailOut;
			}
			pLeInsAttr = (tn_LeInsAttrType *)tn_CfWorkBuff;
			*DlByte += sizeof( tn_LeInsAttrType );
			lLengs	-= sizeof( tn_LeInsAttrType );
			iNameSize = UC_iTOiLe( pLeInsAttr->iLeNameSize );
			iReqNameSize = ( iNameSize & 0x0001 ) ? iNameSize + 1 : iNameSize;
			if( iReqNameSize > ( sizeof( tn_CfWorkBuff ) - sizeof( tn_LeInsAttrType ) ) )
			{
				iReturnCode = R_RENEW_FAIL;
				goto BailOut;
			}
			if( mt_fread( &tn_CfWorkBuff[ sizeof( tn_LeInsAttrType ) ], 1, iReqNameSize, fp ) != iReqNameSize )
			{
				iReturnCode = R_RENEW_FAIL;
				goto BailOut;
			}
			*DlByte += iReqNameSize;
			lLengs	-= iReqNameSize;
			if( ( iInstance == 0 )||( iInstance >= ( 1 + TN_MAX_INSTANCES ) ) )
			{
				iReturnCode = R_RENEW_FAIL;
				goto BailOut;
			}
			pInstance = &tn_Instance[ iInstance - 1 ];
			if( pInstance->fActive )
			{
				iReturnCode = R_RENEW_FAIL;
				goto BailOut;
			}
			if( tn_CreateSet( pInstance, sizeof( tn_LeInsAttrType ) + iNameSize, (UINT8 *)pLeInsAttr ) != CI_GRC_SUCCESS )
			{
				iReturnCode = R_RENEW_FAIL;
				goto BailOut;
			}
			tn_s.iNumInstance++;
			if( tn_s.iMaxInstance < iInstance )
			{
				tn_s.iMaxInstance = iInstance;
			}
		}
BailOut:
		if( iReturnCode == R_NORMAL_END )
		{
			tn_s.iParamId = iParamId;
		}
		else
		{
			tn_InitResource( TRUE );
		}
	}
	GS_PutSemaphore( CIP_SID_TN_BUFFER );
	return( iReturnCode );
}

/*---------------------------------------------------------------------------
** NAT_TNS_UploadFile
**---------------------------------------------------------------------------
*/
UINT16	NAT_TNS_UploadFile( FNSM0_SP_MEDIA_INFO *MInfo, MTFILE *fp, UINT32 *UlByte )
{
	return( NAT_TNS_UploadParameter( MInfo, fp, UlByte ) );
}

/*---------------------------------------------------------------------------
** NAT_TNS_CompareFile
**---------------------------------------------------------------------------
*/
UINT16	NAT_TNS_CompareFile( MTFILE *fp, UINT32 *CmpByte )
{
	return( NAT_TNS_CompareParameter( fp, CmpByte ) );
}
#endif

/*---------------------------------------------------------------------------
** TN_IoiGetByName()
**---------------------------------------------------------------------------
*/
UINT8	TN_IoiGetByName( UINT16 iSize, UINT8 *pString, UINT16 *piClass, UINT16 *piInstance, UINT16 *piTnInstance )
{
	UINT8	bSts;
	UINT16	iHashValue;

	if( tn_s.eState == TN_INIT )
	{
		return( CI_GRC_BAD_OBJ_MODE );
	}
	GS_GetSemaphore( CIP_SID_TN_BUFFER );
	if( tn_s.eNvState >= TN_NV_READ )
	{
		bSts = CI_GRC_BAD_OBJ_MODE;
		goto BailOut;
	}
	if( iSize > TN_SYMBOL_REGIST_MAX_BYTE )
	{
		bSts = CI_GRC_BAD_DATA;
		goto BailOut;
	}
	iHashValue = tn_HashCalc( iSize, pString, &tn_UppStringWorkBuff[ 0 ] );
	if( tn_QueryIoi( iHashValue, iSize, &tn_UppStringWorkBuff[ 0 ], piClass, piInstance, piTnInstance ) )
	{
		bSts = CI_GRC_SUCCESS;
	}
	else
	{
		bSts = CI_GRC_BAD_CLASS_INSTANCE;
	}
BailOut:
	GS_PutSemaphore( CIP_SID_TN_BUFFER );
	return( bSts );
}

/*---------------------------------------------------------------------------
** TN_NameGetByTnIns()
**---------------------------------------------------------------------------
*/
#ifdef	TN_USE_QUERY
UINT8	TN_NameGetByTnIns( UINT8 *pString, UINT16 *piSize, UINT16 *piClass, UINT16 *piInstance, UINT16 iTnInstance )
{
	UINT8			bSts;
	tn_InstanceType *pInstance;

	if( tn_s.eState == TN_INIT )
	{
		return( CI_GRC_BAD_OBJ_MODE );
	}
	GS_GetSemaphore( CIP_SID_TN_BUFFER );
	if( tn_s.eNvState >= TN_NV_READ )
	{
		bSts = CI_GRC_BAD_OBJ_MODE;
		goto BailOut;
	}
	if( ( iTnInstance < 1 )||( iTnInstance >= ( 1 + TN_MAX_INSTANCES ) ) )
	{
		bSts = CI_GRC_BAD_CLASS_INSTANCE;
		goto BailOut;
	}
	pInstance = &tn_Instance[ iTnInstance - 1 ];
	if( !pInstance->fActive )
	{
		bSts = CI_GRC_BAD_CLASS_INSTANCE;
		goto BailOut;
	}
	if( pInstance->sv.iNameSize > 256 )
	{
		bSts = CI_GRC_RESPONSE_TOO_LARGE;
		goto BailOut;
	}
	tn_GetNameRecs( pInstance, pString );
	*piSize 	= pInstance->sv.iNameSize;
	*piClass	= pInstance->sv.iClass;
	*piInstance = pInstance->sv.iInstance;
	bSts		= CI_GRC_SUCCESS;
BailOut:
	GS_PutSemaphore( CIP_SID_TN_BUFFER );
	return( bSts );
}
#endif

/*---------------------------------------------------------------------------
** TN_ObjectTask()
**---------------------------------------------------------------------------
*/
TASKRETURN	TN_ObjectTask( TASKPARAM )
{
	tn_upsTrrblType upsTrrbl;

	/*
	** Register the object with the message router.
	*/
	upsTrrbl.Register = GS_NewTrrbl( MR_RegistrationTrrblType );
	upsTrrbl.Register->eRequest 	= TREQ_REGISTER_OBJECT;
	upsTrrbl.Register->iClass		= TN_CLASS_NUMBER;
	upsTrrbl.Register->pParam		= (void *)TN_xQid;
	upsTrrbl.Register->pFunc		= NULL;
	GS_PutMsgQueue( MR_xQid, upsTrrbl.Register );

	tn_s.xWdtTimer = GS_NewBitMsgTimer( TN_WATCHDOG_TIME, TN_WATCHDOG_TIME, TN_xQid, TN_WATCHDOG_BIT );

#ifdef	TN_USE_CF
	if( !tn_fCfRead )
	{
		tn_s.nNvLoadMode = TN_NV_LOAD_INIT;
#ifdef	TN_USE_ACCESS_RIGHT
		NA_UmAccessLockIndicate();
#endif
		tn_LoadFromNV( NULL );
	}
	else
	{
		tn_ParamUpdateIndi( TRUE, tn_s.iParamId );
		tn_InitComplete();
		tn_s.eState = TN_RUN;
	}
#else
	tn_s.nNvLoadMode = TN_NV_LOAD_INIT;
#ifdef	TN_USE_ACCESS_RIGHT
	NA_UmAccessLockIndicate();
#endif
	tn_LoadFromNV( NULL );
#endif
	while( 1 )
	{
		GS_MeasurePoint( CIP_TID_TN, 0xFF );
		upsTrrbl.Generic = GS_TakeMsgQueue( TN_xQid );
		GS_MeasurePoint( CIP_TID_TN, 0x00 );
		switch( upsTrrbl.Generic->eRequest )
		{
			case TREQ_BIT_MSG:
				if( ( upsTrrbl.BitMsg->iBitMsg & TN_WATCHDOG_BIT )&&( upsTrrbl.BitMsg->iActiveTimer & TN_WATCHDOG_BIT ) )
				{
					GS_GetSemaphore( CIP_SID_TN_BUFFER );
					{
						tn_EditTimeOut();
					}
					GS_PutSemaphore( CIP_SID_TN_BUFFER );
				}
				continue;

			case TREQ_RX_UNSCHEDULED_PACKET:
			case TREQ_MR_UNSCHEDULED_PACKET:
				GS_GetSemaphore( CIP_SID_TN_BUFFER );
				{
					tn_ProcessRequest( upsTrrbl.Packet );
				}
				GS_PutSemaphore( CIP_SID_TN_BUFFER );
				break;

			case TREQ_TN_HANDLE_RELEASE:
				GS_GetSemaphore( CIP_SID_TN_BUFFER );
				{
					tn_ProcessHandleRelease( upsTrrbl.HandleRel );
				}
				GS_PutSemaphore( CIP_SID_TN_BUFFER );
				break;

#ifdef	TN_USE_CF
			case TREQ_TN_PARAM_BACKUP:
				if( tn_fCfRead )
				{
					tn_SaveToNV( NULL );
				}
				GS_ReturnTrrbl( upsTrrbl.Generic );
				break;
#endif

			case TREQ_NV_FIND_DATA:
			case TREQ_NV_READ_DATA:
			case TREQ_NV_READ_CHECK_ID:
				tn_LoadFromNV( upsTrrbl.NvMsg );
				break;

			case TREQ_NV_WRITE_DATA:
			case TREQ_NV_WRITE_CLOSE:
			case TREQ_NV_WRITE_CHECK_ID:
			case TREQ_NV_WRITE_OPEN_WITH_RANGE:
				tn_SaveToNV( upsTrrbl.NvMsg );
				break;
		}
	}
}

/*---------------------------------------------------------------------------
** TN_Init()
**---------------------------------------------------------------------------
*/
void	TN_Init( AB_ParamType nParam )
{
	UINT16	i;

	switch( nParam )
	{
		case AB_CREATE_RESOURCE:
			/*
			** Create the task.
			*/
			for( i = 0 ; tn_TaskSeed[ i ].xTid != GS_TID_NULL ; i++ )
			{
				GS_CreateTask( &tn_TaskSeed[ i ] );
				AB_Wdt();
			}
			/*
			** Create the event.
			*/
			for( i = 0 ; tn_EventSeed[ i ].xEid != GS_EID_NULL ; i++ )
			{
				GS_CreateEvent( tn_EventSeed[ i ].xEid, tn_EventSeed[ i ].pName );
				AB_Wdt();
			}
			/*
			** Create the semaphore.
			*/
			for( i = 0 ; tn_SemaphoreSeed[ i ].xSid != GS_SID_NULL ; i++ )
			{
				GS_CreateSemaphore( tn_SemaphoreSeed[ i ].xSid, tn_SemaphoreSeed[ i ].pName );
				AB_Wdt();
			}
			break;

		case AB_INIT_RESOURCE:
			tn_s.eState 				= TN_INIT;
			tn_s.eNvState				= TN_NV_IDLE;
			tn_s.xNvReqSave.psTrrbl 	= NULL;
			tn_s.xNvReqSave.pComBuf 	= NULL;
			tn_s.xNvReqLoad.psTrrbl 	= NULL;
			tn_s.xNvReqLoad.pComBuf 	= NULL;
			tn_s.xNvReqAbort.psTrrbl	= NULL;
			tn_s.xNvReqAbort.pComBuf	= NULL;
#ifdef	TN_USE_CF
			if( !tn_fCfRead )
			{
				tn_InitResource( TRUE );
			}
#else
			tn_InitResource( TRUE );
#endif
			TN_xQid = GS_NewTskMsg( CIP_TID_TN, CIP_EID_TN_QUEUE );
			break;

		case AB_START_TASK:
			for( i = 0 ; tn_TaskSeed[ i ].xTid != GS_TID_NULL ; i++ )
			{
				GS_StartTask( &tn_TaskSeed[ i ], NULL );
				AB_Wdt();
			}
			break;
	}
}
#endif	/* TN_USE_SERVICE */
