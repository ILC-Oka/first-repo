/****************************************************************************
**
** File Name
** ---------
**
** CC_OBJ.C
**
*****************************************************************************
**
** Description
** -----------
**
** This source module implements the Connection Scheduling/Configuration Objects.
**
*****************************************************************************
*/
/****************************************************************************
**
** (C)	Copyright OMRON Corporation 1999 : All Rights Reserved
**
*****************************************************************************
*/
#include "CiComm.h"

#ifdef	CC_USE_SERVICE

#include "ab.h" 		/* basic services API public interfaces 		   */
#include "gs.h" 		/* General Services 							   */
#include "cb.h" 		/* ComBuf support								   */
#include "ci.h" 		/* General ControlNet definitions				   */
#include "cd.h" 		/* communications device public interfaces		   */
#include "id.h" 		/* Identity Object public interfaces			   */
#include "cc.h" 		/* Us											   */
#include "mr.h" 		/* Message Router public interfaces 			   */

#ifdef	BF_USE_SERVICE
#include "bf.h" 		/* Buffer fragment mapper interface 			   */
#endif

#include "cm.h" 		/* Connection Manager public interfaces 		   */
#include "um.h" 		/* UCMM interfaces (for rx packet pre-routing)	   */
#include "nv.h" 		/* Non-Volatile object public interfaces		   */

#ifdef	TN_USE_SERVICE
#include "tn.h" 		/* Tag name server Object public interfaces 	   */
#endif

#include "na.h" 		/* CIP application public interface 			   */

#ifdef CD_SM_OBJECTS
#include "cn.h" 		/* ControlNet object public interfaces			   */
#include "sm.h" 		/* SMAC ASIC public interfaces					   */
#endif

#ifdef CD_EN_OBJECTS
#include "en.h" 		/* Ethernet CD public interfaces				   */
#endif

#include "cc_obj.h"

/****************************************************************************
**
** Public Globals
**
*****************************************************************************
*/
GS_MsgQueueType CC_xQid;

/****************************************************************************
**
** Private Globals
**
*****************************************************************************
*/
cc_DataType 					cc_s;
cc_InsMacPortKeyType			cc_InsMacPortKey[ CC_MAX_INSTANCES ];
cc_InsIndexQueueType			cc_InsIndexQueue[ CC_MAX_INSTANCES ];
LQ_QueueHeadNodeType			cc_InsIndexHead[ CC_MAX_INSTANCES ];
cc_LeRecordAccessType			cc_sLeAccess[ CC_MAX_INSTANCES ];
BOOL8							cc_fEditConnRecord[ CC_MAX_INSTANCES ];
cc_FwdReqTblType				cc_FwdReqTbl;
#ifdef CD_SM_OBJECTS
BOOL8							cc_fTaskStart = FALSE;
BOOL8							cc_NetModeSave = FALSE;
#endif
cc_RecBuffType					cc_sRecBuff;
UINT16							cc_StatusListBuffer[ ( ( CD_MAX_UNSCHEDULED_DATA_SIZE - sizeof( CI_GoodReplyHeaderType ) ) + 1 ) >> 1 ];

#ifdef	CS_USE_SERVICE
cs_DataType 					cs_s;
#endif

const	GS_TaskSeedType 		cc_TaskSeed[] =
{
	{ CIP_TID_CC,	(GS_TaskFuncType)CC_ObjectTask, CIP_PRI_CC, CIP_STK_CC, "CIP_CC_TASK"	},
	{ GS_TID_NULL,	NULL, 0, 0, ""	}
};

const	GS_EventSeedType		cc_EventSeed[] =
{
	{ CIP_EID_CC_QUEUE, 		"CIP_CC_QUEUE_Event"		},
	{ GS_EID_NULL,	""	}
};

/****************************************************************************
**
** Private Services
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
** cc_RecordInit
**---------------------------------------------------------------------------
*/
void	cc_RecordInit( void )
{
	UINT16	i;

	cc_s.iInstances 				= 0;
	cc_s.iMaxInstance 				= 0;
	cc_sRecBuff.lTotalSize			= 0;
	cc_FwdReqTbl.iMaxTbl			= 0;
	cc_FwdReqTbl.iCurrentTbl		= 0;
	cc_FwdReqTbl.iReqNum			= 0;
	cc_FwdReqTbl.pFreeIndexQueue	= NULL;
	for( i = 0 ; i < CC_MAX_INSTANCES ; i++ )
	{
		cc_s.apsLeRecordData[ i ]	= NULL;
		cc_s.apsLeBackupRecordData[ i ]	= NULL;
		cc_s.aiTrgErrCount[ i ] 	= 0;
		cc_FwdReqTbl.sFwdReqIndex[ i ].iState = 0;
		cc_fEditConnRecord[ i ] = FALSE;
		cc_InsIndexQueue[ i ].pNext = cc_FwdReqTbl.pFreeIndexQueue;
		cc_FwdReqTbl.pFreeIndexQueue = &cc_InsIndexQueue[ i ];
		cc_FwdReqTbl.sFwdReqIndex[ i ].pActiveIndexQueue = (cc_InsIndexQueueType *)&cc_InsIndexHead[ i ];
		LQ_InitDoubleLinkQueue( cc_FwdReqTbl.sFwdReqIndex[ i ].pActiveIndexQueue );
		cc_FwdReqTbl.sFwdReqIndex[ i ].pCurrentIndexQueue = cc_FwdReqTbl.sFwdReqIndex[ i ].pActiveIndexQueue;
	}
}

/*---------------------------------------------------------------------------
** cc_UpdateMaxInstanceNo
**---------------------------------------------------------------------------
*/
void cc_UpdateMaxInstanceNo( void )
{
	int i;

	cc_s.iMaxInstance = 0;
	for( i = 1 ; i <= CC_MAX_INSTANCES; i++ )
	{
		if( cc_s.apsLeRecordData[ CC_MAX_INSTANCES - i ] != NULL )
		{
			cc_s.iMaxInstance = CC_MAX_INSTANCES - i + 1;
			return;
		}
	}
}

/*---------------------------------------------------------------------------
** cc_UpdateNumOfInstance
**---------------------------------------------------------------------------
*/
void cc_UpdateNumOfInstance( void )
{
	int i;

	cc_s.iInstances = 0;
	for( i=0; i<CC_MAX_INSTANCES; i++ )
	{
		if( cc_s.apsLeRecordData[ i ] != NULL )
		{
			cc_s.iInstances++;
		}
	}
}

/*---------------------------------------------------------------------------
** cc_SetFwdReqTbl
**---------------------------------------------------------------------------
*/
void	cc_SetFwdReqTbl( UINT16 iIndex )
{
	cc_LeRecordAccessType	*psLeAccess;
	cc_InsMacPortKeyType	*pMpk;
	cc_InsIndexQueueType	*pIndexQueue;
	cc_FwdReqIndexType		*pFwdReqIndex;
	UINT16					i;
	BOOL8					fFind;

	if( cc_s.apsLeRecordData[ iIndex ] == NULL )
	{
		return;
	}
	psLeAccess = &cc_sLeAccess[ iIndex ];
	pMpk = &cc_InsMacPortKey[ iIndex ];
	pMpk->eStatus = CI_SearchMacPortKey( &pMpk->iPortId, &pMpk->lMacId, &pMpk->sKey, ( INT16 )psLeAccess->psLeConnPath->bOpenPathSize, (UINT8 *)( psLeAccess->psLeConnPath + 1 ) );

	pIndexQueue = cc_FwdReqTbl.pFreeIndexQueue;
	cc_FwdReqTbl.pFreeIndexQueue = pIndexQueue->pNext;
	pIndexQueue->iIndex = iIndex;
	fFind = FALSE;
	for( i = 0 ; i < cc_FwdReqTbl.iMaxTbl ; i++ )
	{
		if( cc_FwdReqTbl.sFwdReqIndex[ i ].lMacId == pMpk->lMacId )
		{
			pFwdReqIndex = &cc_FwdReqTbl.sFwdReqIndex[ i ];
			fFind = TRUE;
			break;
		}
	}
	if( !fFind )
	{
		pFwdReqIndex = &cc_FwdReqTbl.sFwdReqIndex[ cc_FwdReqTbl.iMaxTbl++ ];
		pFwdReqIndex->lMacId = pMpk->lMacId;
	}
	LQ_PutDoubleLinkQueue( pFwdReqIndex->pActiveIndexQueue, pIndexQueue );
	pFwdReqIndex->pCurrentIndexQueue = pFwdReqIndex->pActiveIndexQueue;
}

/*---------------------------------------------------------------------------
** cc_DelFwdReqTbl
**---------------------------------------------------------------------------
*/
void	cc_DelFwdReqTbl( UINT16 iIndex )
{
	cc_FwdReqIndexType		*pFwdReqIndex;
	cc_InsIndexQueueType	*pIndexQueue;
	UINT16					i;

	for( i = 0 ; i < cc_FwdReqTbl.iMaxTbl ; i++ )
	{
		if( cc_FwdReqTbl.sFwdReqIndex[ i ].lMacId == cc_InsMacPortKey[ iIndex ].lMacId )
		{
			pFwdReqIndex = &cc_FwdReqTbl.sFwdReqIndex[ i ];
			pIndexQueue = pFwdReqIndex->pActiveIndexQueue;
			while( 1 )
			{
				if( ( pIndexQueue = pIndexQueue->pNext ) == pFwdReqIndex->pActiveIndexQueue )
				{
					return;
				}
				else
				{
					if( pIndexQueue->iIndex == iIndex )
					{
						LQ_RemoveDoubleLinkQueue( pIndexQueue );
						pIndexQueue->pNext = cc_FwdReqTbl.pFreeIndexQueue;
						cc_FwdReqTbl.pFreeIndexQueue = pIndexQueue;
						pFwdReqIndex->pCurrentIndexQueue = pFwdReqIndex->pActiveIndexQueue;
						break;
					}
				}
			}
			pIndexQueue = pFwdReqIndex->pActiveIndexQueue;
			if( ( pIndexQueue = pIndexQueue->pNext ) == pFwdReqIndex->pActiveIndexQueue )
			{
				for( ; i < ( cc_FwdReqTbl.iMaxTbl - 1 ) ; i++ )
				{
					cc_FwdReqTbl.sFwdReqIndex[ i ] = cc_FwdReqTbl.sFwdReqIndex[ i + 1 ];
				}
				cc_FwdReqTbl.iMaxTbl--;
				cc_FwdReqTbl.iCurrentTbl = 0;
			}
			return;
		}
	}
}

/*---------------------------------------------------------------------------
** cc_ReadCurrentIndex
**---------------------------------------------------------------------------
*/
BOOL8	cc_ReadCurrentIndex( UINT16 *piIndex )
{
	cc_FwdReqIndexType		*pFwdReqIndex;
	cc_InsIndexQueueType	*pIndexQueue;
	BOOL8					nRet;

	if( cc_FwdReqTbl.sFwdReqIndex[ cc_FwdReqTbl.iCurrentTbl ].iState == CC_FWD_OPEN_IDLE )
	{
		pFwdReqIndex = &cc_FwdReqTbl.sFwdReqIndex[ cc_FwdReqTbl.iCurrentTbl ];
		pIndexQueue = pFwdReqIndex->pCurrentIndexQueue->pNext;
		*piIndex = pIndexQueue->iIndex;
		pFwdReqIndex->pCurrentIndexQueue = ( pIndexQueue->pNext == pFwdReqIndex->pActiveIndexQueue ) ? pFwdReqIndex->pActiveIndexQueue : pIndexQueue;
		nRet = TRUE;
	}
	else
	{
		nRet = FALSE;
	}

	cc_FwdReqTbl.iReqNum++;
	if( ++cc_FwdReqTbl.iCurrentTbl >= cc_FwdReqTbl.iMaxTbl )
	{
		cc_FwdReqTbl.iCurrentTbl = 0;
	}
	return( nRet );
}

/*---------------------------------------------------------------------------
** cc_LoadFromNonVol
**---------------------------------------------------------------------------
*/
BOOL8	cc_LoadFromNonVol( void )
{
	cc_LeRecordHeaderType	*pRecordHeader;
	UINT32					lReadp;
	UINT16					iIndex;
	BOOL8					fSts;

	cc_RecordInit();
	GS_GetSemaphore( CIP_SID_NV_RESOURCE );
	{
		fSts = NV_FlashDirectReadIdCheck( (UINT16 *)&cc_sRecBuff.lTotalSize, NV_PARAM_ID_CC );
	}
	GS_PutSemaphore( CIP_SID_NV_RESOURCE );
	if( !fSts )
	{
		return( FALSE );
	}
	else
	{
		lReadp = 0;
		while( lReadp < cc_sRecBuff.lTotalSize )
		{
			pRecordHeader = (cc_LeRecordHeaderType *)( &cc_sRecBuff.abRec[ lReadp ] );
			iIndex = pRecordHeader->iInstanceId - 1;

			UC_CopyMem( (UINT8 *)( &cc_sRecBuff.bCurrentRecord[ iIndex ][ 0 ] ), (UINT8 *)pRecordHeader, pRecordHeader->iSize );

			cc_s.apsLeRecordData[ iIndex ] = (cc_LeRecordHeaderType *)( &cc_sRecBuff.bCurrentRecord[ iIndex ][ 0 ] );
			cc_s.apsLeRecordData[ iIndex ]->iState 		= CC_PS_CLOSED;
			cc_s.apsLeRecordData[ iIndex ]->iRecordId	= 0;
			cc_s.apsLeRecordData[ iIndex ]->iInstanceId = pRecordHeader->iInstanceId;
			cc_AccessRecord( iIndex, &cc_sLeAccess[ iIndex ] );

			cc_s.apsLeBackupRecordData[ iIndex ] = pRecordHeader;
			lReadp += (UINT32)( ( cc_s.apsLeRecordData[ iIndex ]->iSize + 3 ) & 0xfffc );

			if( !cc_sLeAccess[ iIndex ].psConnDisable->fConnDisable )
			{
				cc_s.bEnabledConns[ iIndex ] = CC_ENABLE_CONN_STATUS_OK;
			}
			else
			{
				cc_s.bEnabledConns[ iIndex ] = CC_ENABLE_CONN_STATUS_CLOSE;
			}
			cc_s.sOpenError[ iIndex ].bCCStatus = CC_CONN_STS_REQ_WAIT;
			cc_SetFwdReqTbl( iIndex );
			cc_s.iInstances++;
		}
		cc_UpdateMaxInstanceNo();
		return( TRUE );
	}
}

/*---------------------------------------------------------------------------
** cc_AccessRecord()
**---------------------------------------------------------------------------
*/
void	cc_AccessRecord( UINT16 iIndex, cc_LeRecordAccessType *psLeAccess )
{
	UINT8	*pb;
	UINT16	iSize;

	pb = (UINT8 *)( cc_s.apsLeRecordData[ iIndex ] );

	psLeAccess->piSize = (UINT16 *)( pb );
	pb += sizeof( UINT16 );

	psLeAccess->piState = (UINT16 *)( pb );
	pb += sizeof( UINT16 );

	psLeAccess->piRecordId = (UINT16 *)( pb );
	pb += sizeof( UINT16 );

	psLeAccess->piInstanceId = (UINT16 *)( pb );
	pb += sizeof( UINT16 );

	/* Connection Status(Attribute No.1) */
	psLeAccess->psLeConnStatus = (CC_LeIAConnStatusType *)( pb );
	pb += sizeof( CC_LeIAConnStatusType );

	/* Connection Flags(Attribute No.2) */
	psLeAccess->psLeConnFlags = (CC_LeIAConnFlagsType *)( pb );
	pb += sizeof( CC_LeIAConnFlagsType );

	/* Target Device ID(Attribute No.3) */
	psLeAccess->psLeDeviceId = (CC_LeIADeviceIdType *)( pb );
	pb += sizeof( CC_LeIADeviceIdType );

	/* CS Data Index Number(Attribute No.4) */
	psLeAccess->psLeInstanceNumber = (CC_LeIAInstanceNumberType *)( pb );
	pb += sizeof( CC_LeIAInstanceNumberType );

	/* Net Connection Parameters(Attribute No.5) */
	psLeAccess->psLeConnParams = (CC_LeIAConnParamsType *)( pb );
	pb += sizeof( CC_LeIAConnParamsType );

	/* Connection Path(Attribute No.6) */
	psLeAccess->psLeConnPath = (CC_LeIAConnPathType *)( pb );
	pb += sizeof( CC_LeIAConnPathType ) + ( psLeAccess->psLeConnPath->bOpenPathSize << 1 );

	/* Config #1 Data(Attribute No.7) */
	psLeAccess->psLeModuleConfig1 = (CC_LeIAModuleConfigType *)( pb );
	iSize = UC_iTOiLe( psLeAccess->psLeModuleConfig1->iLeSize );
	if( iSize & (UINT16)0x0001 )
	{
		iSize += (UINT16)0x0001;
	}
	pb += sizeof( CC_LeIAModuleConfigType ) + iSize;

	/* Config #2 Data(Attribute No.10) */
	psLeAccess->psLeModuleConfig2 = (CC_LeIAModuleConfigType *)( pb );
	iSize = UC_iTOiLe( psLeAccess->psLeModuleConfig2->iLeSize );
	if( iSize & (UINT16)0x0001 )
	{
		iSize += (UINT16)0x0001;
	}
	pb += sizeof( CC_LeIAModuleConfigType ) + iSize;

	/* Connection Name(Attribute No.8) */
	psLeAccess->psLeConnName = (CC_LeIAConnNameType *)( pb );
	pb += sizeof( CC_LeIAConnNameType ) + ( psLeAccess->psLeConnName->bSize << 1 );

	/* I/O Mapping(Attribute No.9) */
	psLeAccess->psLeImpDefined = (CC_LeIAImpDefinedType *)( pb );
	pb += sizeof( CC_LeIAImpDefinedType );
	psLeAccess->psLeImpDetails = (CC_LeIAImpDefinedDetailType *)( pb );
	pb += sizeof( CC_LeIAImpDefinedDetailType );

	/* Proxy Device ID(Attribute No.11) */
	psLeAccess->psLeProxyDeviceId = (CC_LeIADeviceIdType *)( pb );
	pb += sizeof( CC_LeIADeviceIdType );

	/* Safety Parameters ID(Attribute No.13) */
	psLeAccess->psLeSafetyParam = (CC_LeIASafetyParamType *)( pb );
	pb += sizeof( CC_LeIASafetyParamType );

	/* Connection Parameter CRC(Attribute No.14) */
	psLeAccess->psLeConnParamCRC = (CC_LeIAConnParamCRCType *)( pb );
	pb += sizeof( CC_LeIAConnParamCRCType );

	/* Configuration Instance(Attribute No.15) */
	psLeAccess->psLeConfigInstance = (CC_LeIAConfigInstanceType *)( pb );
	pb += sizeof( CC_LeIAConfigInstanceType );

	/* Id Allocation(Attribute No.16) */
	psLeAccess->psLeIdAllocation = (CC_LeIAIdAllocationType *)( pb );
	pb += sizeof( CC_LeIAIdAllocationType );

	/* Target Connection Serial Number(Attribute No.17) */
	psLeAccess->psLeTargetConnSerialNum = (CC_LeIATargetConnSerialNumType *)( pb );
	pb += sizeof( CC_LeIATargetConnSerialNumType );

	/* Connection Disable(Attribute No.12) */
	psLeAccess->psConnDisable = (CC_IAConnDisableType *)( pb );
}

/*---------------------------------------------------------------------------
** cc_AuditChanges()
**---------------------------------------------------------------------------
*/
UINT16	cc_AuditChanges( CD_PacketTrrblType *pTrrbl )
{
	CB_ComBufType	*pComBuf;
	CI_IoiType		*pIOI;

	pComBuf = pTrrbl->pComBuf;
	pIOI	= CB_GetDataPtrComBuf( pComBuf );
	if( pIOI->bIoiSize != 0 )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_PATH );
	}
	if( cc_s.eState != CC_EDITING )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_OBJ_MODE );
	}
	CB_ClearComBuf( pComBuf );
	return( CI_GRC_SUCCESS );
}

/*---------------------------------------------------------------------------
** cc_ChangeComplete()
**---------------------------------------------------------------------------
*/
UINT16	cc_ChangeComplete( CD_PacketTrrblType *pTrrbl )
{
	NV_ReqTrrblType *pCcTrrbl;
	CB_ComBufType	*pComBuf;
	CI_IoiType		*pIOI;
	UINT16			iGrc;

	pComBuf = pTrrbl->pComBuf;
	pIOI	= CB_GetDataPtrComBuf( pComBuf );
	if( pIOI->bIoiSize != 0 )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_PATH );
	}
	if( cc_s.eState != CC_EDITING )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_OBJ_MODE );
	}
	if( ( cc_s.sNvReqSave.psTrrbl != NULL ) ||
		( cc_s.sDlReqSave.psTrrbl != NULL ) ||
		( cc_s.sClReqSave.psTrrbl != NULL ) )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_OBJ_MODE );
	}
	if( ID_CheckResetState() )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_DEV_IN_WRONG_STATE );
	}
	if( ( iGrc = cc_CompressConnRecord() ) != CI_GRC_SUCCESS  )
	{
		CB_ClearComBuf( pComBuf );
		return( iGrc );
	}

	cc_s.sNvReqSave.psTrrbl 	= pTrrbl;
	cc_s.sNvReqSave.pComBuf 	= pComBuf;

	cc_s.eState = CC_NV_WRITING;

	GS_GetSemaphore( CIP_SID_NV_RESOURCE );
	{
		pCcTrrbl = GS_NewTrrbl( NV_ReqTrrblType );
		pCcTrrbl->eRequest		= TREQ_NV_DIRECT_CHECKID_WRITE;
		pCcTrrbl->nArea 		= NV_PARAM_ID_CC;
		pCcTrrbl->lSize 		= ( sizeof( UINT32 ) + cc_sRecBuff.lTotalSize ) >> 1;
		pCcTrrbl->lOffset		= 0;
		pCcTrrbl->piBuffer		= (UINT16 *)&cc_sRecBuff.lTotalSize;
		pCcTrrbl->xReturnQueue	= CC_xQid;
	}
	GS_PutMsgQueue( NV_xQid, pCcTrrbl );

	return( CI_GRC_STILL_PROCESSING );
}

/*---------------------------------------------------------------------------
** cc_ChangeCompRet()
**---------------------------------------------------------------------------
*/
void	cc_ChangeCompRet( NV_ReqTrrblType *pTrrbl )
{
	StatusType	eStatus;
	UINT16		iStatus;
	UINT16		i;

	eStatus = pTrrbl->eStatus;
	GS_DeleteTrrbl(pTrrbl);

	if( cc_s.sNvReqSave.psTrrbl == NULL )
	{
		return;
	}
	if( eStatus == NA_SUCCESS )
	{
		iStatus = CI_GRC_SUCCESS;
		if( cc_s.iInstances != 0 )
		{
			NA_NvParamExistIndiNonWait( NV_PARAM_ID_CC, TRUE );
		}
		else
		{
			NA_NvParamExistIndiNonWait( NV_PARAM_ID_CC, FALSE );
		}
	}
	else
	{
		iStatus = CI_GRC_DATA_WRITE_FAILURE;
		NA_NvParamExistIndiNonWait( NV_PARAM_ID_CC, FALSE );
	}
	for( i=0; i<CC_MAX_INSTANCES; i++ )
	{
		cc_fEditConnRecord[ i ] = FALSE;
	}
	cc_s.eState = CC_IDLE;
	GS_StopBitMsgTimer( cc_s.xWdtTimer );
	/*
	** Table Update Indication
	*/
	cc_TblUpdateIndicate();
	/*
	** Open connections per the edits just made.
	*/
	cc_OpenConnections();
	CB_ClearComBuf( cc_s.sNvReqSave.pComBuf );
	CI_PrependReplyHeader( cc_s.sNvReqSave.pComBuf, CC_SC_CHANGE_COMPLETE, (UINT8)iStatus );
	GS_ReturnTrrblCombuf( cc_s.sNvReqSave.psTrrbl );
	cc_s.sNvReqSave.psTrrbl = NULL;
}

/*---------------------------------------------------------------------------
** cc_ChangeStart()
**---------------------------------------------------------------------------
*/
UINT16	cc_ChangeStart( CD_PacketTrrblType *pTrrbl )
{
	CB_ComBufType	*pComBuf;
	CI_IoiType		*pIOI;

	pComBuf = pTrrbl->pComBuf;
	pIOI	= CB_GetDataPtrComBuf( pComBuf );
	if( pIOI->bIoiSize != 0 )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_PATH );
	}
	if( cc_s.eState != CC_IDLE )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_OBJ_MODE );
	}
	if( ( cc_s.sNvReqSave.psTrrbl != NULL ) ||
		( cc_s.sDlReqSave.psTrrbl != NULL ) ||
		( cc_s.sClReqSave.psTrrbl != NULL ) )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_OBJ_MODE );
	}
	if( !NA_DvConfigCheckWait( 0 ) )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_DEV_IN_WRONG_STATE );
	}
	/*
	** Note that a change is in progress.
	** Start the watchdog timer.
	*/
	cc_s.eState = CC_EDITING;
	GS_RestartBitMsgTimer( cc_s.xWdtTimer );
	CB_ClearComBuf( pComBuf );
	return( CI_GRC_SUCCESS );
}

/*---------------------------------------------------------------------------
** cc_KickTimer()
**---------------------------------------------------------------------------
*/
UINT16	cc_KickTimer( CD_PacketTrrblType *pTrrbl )
{
	CB_ComBufType	*pComBuf;
	CI_IoiType		*pIOI;

	pComBuf = pTrrbl->pComBuf;
	pIOI	= CB_GetDataPtrComBuf( pComBuf );
	if( pIOI->bIoiSize != 0 )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_PATH );
	}
	if( cc_s.eState != CC_EDITING )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_OBJ_MODE );
	}
	CB_ClearComBuf( pComBuf );
	return( CI_GRC_SUCCESS );
}

/*---------------------------------------------------------------------------
** cc_RestoreSubProc()
**---------------------------------------------------------------------------
*/
void	cc_RestoreSubProc( UINT16 iIndex )
{
	cc_LeRecordHeaderType	*pRecordHeader;

	if( cc_s.apsLeBackupRecordData[ iIndex ] != NULL )
	{
		UC_CopyMem( &cc_sRecBuff.bCurrentRecord[ iIndex ][ 0 ], cc_s.apsLeBackupRecordData[ iIndex ], cc_s.apsLeBackupRecordData[ iIndex ]->iSize );
	}
	else
	{
		UC_SetMem( &cc_sRecBuff.bCurrentRecord[ iIndex ][ 0 ], 0, cc_s.apsLeRecordData[ iIndex ]->iSize );
	}
	pRecordHeader = (cc_LeRecordHeaderType *)( &cc_sRecBuff.bCurrentRecord[ iIndex ][ 0 ] );
	if( pRecordHeader->iInstanceId != 0 )
	{
		cc_s.apsLeRecordData[ iIndex ] = (cc_LeRecordHeaderType *)( &cc_sRecBuff.bCurrentRecord[ iIndex ][ 0 ] );
		cc_AccessRecord( iIndex, &cc_sLeAccess[ iIndex ] );
		cc_s.sOpenError[ iIndex ].bCCStatus = CC_CONN_STS_REQ_WAIT;
	}
	else
	{
		cc_s.apsLeRecordData[ iIndex ] = NULL;
		UC_SetMem( (UINT8 *)&cc_sLeAccess[ iIndex ], 0, sizeof( cc_LeRecordAccessType ) );
		cc_s.sOpenError[ iIndex ].bCCStatus = CC_CONN_STS_CLOSE_STOP;
	}
	cc_s.apsLeRecordData[ iIndex ]->iState 		= CC_PS_CLOSED;
	cc_s.apsLeRecordData[ iIndex ]->iRecordId	= 0;
	cc_s.bEnabledConns[ iIndex ] = CC_ENABLE_CONN_STATUS_OK;

	/* Delete current forward open request table, and set new parameter to the table */
	cc_DelFwdReqTbl( iIndex );
	cc_SetFwdReqTbl( iIndex );
}

/*---------------------------------------------------------------------------
** cc_RestoreAllInstance()
**---------------------------------------------------------------------------
*/
UINT16	cc_RestoreAllInstance( CD_PacketTrrblType *pTrrbl )
{
	CB_ComBufType			*pComBuf;
	CI_IoiType				*pIOI;
	UINT16 					i;

	pComBuf = pTrrbl->pComBuf;
	pIOI	= CB_GetDataPtrComBuf( pComBuf );
	if( pIOI->bIoiSize != 0 )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_PATH );
	}
	if( cc_s.eState != CC_EDITING )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_OBJ_MODE );
	}
	if( ( cc_s.sNvReqSave.psTrrbl != NULL ) || ( cc_s.sDlReqSave.psTrrbl != NULL ) || ( cc_s.sClReqSave.psTrrbl != NULL ) )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_OBJ_MODE );
	}

	for( i=0; i<CC_MAX_INSTANCES; i++ )
	{
		if( cc_fEditConnRecord[ i ] )
		{
			cc_RestoreSubProc( i );
			cc_fEditConnRecord[ i ] = FALSE;
		}
	}
	cc_UpdateMaxInstanceNo();
	cc_UpdateNumOfInstance();

	cc_s.eState = CC_IDLE;
	GS_StopBitMsgTimer( cc_s.xWdtTimer );

	cc_OpenConnections();

	CB_ClearComBuf( pComBuf );
	return( CI_GRC_SUCCESS );
}

/*---------------------------------------------------------------------------
** cc_RestoreInstance()
**---------------------------------------------------------------------------
*/
UINT16	cc_RestoreInstance( CD_PacketTrrblType *pTrrbl, UINT16 iInstance )
{
	CB_ComBufType			*pComBuf;
	CI_IoiType				*pIOI;

	pComBuf = pTrrbl->pComBuf;
	pIOI	= CB_GetDataPtrComBuf( pComBuf );
	if( pIOI->bIoiSize != 0 )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_PATH );
	}
	if( cc_s.eState != CC_EDITING )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_OBJ_MODE );
	}
	if( ( cc_s.sNvReqSave.psTrrbl != NULL ) || ( cc_s.sDlReqSave.psTrrbl != NULL ) || ( cc_s.sClReqSave.psTrrbl != NULL ) )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_OBJ_MODE );
	}
	if( iInstance > CC_MAX_INSTANCES )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_CLASS_INSTANCE );
	}

	if( cc_fEditConnRecord[ iInstance - 1 ] )
	{
		cc_RestoreSubProc( iInstance - 1 );
		cc_UpdateMaxInstanceNo();
		cc_UpdateNumOfInstance();
		cc_fEditConnRecord[ iInstance - 1 ] = FALSE;
	}
	CB_ClearComBuf( pComBuf );
	return( CI_GRC_SUCCESS );
}

/*---------------------------------------------------------------------------
** cc_IssueOpenRequest()
**---------------------------------------------------------------------------
*/
void	cc_IssueOpenRequest( cc_LeRecordAccessType *psLeAccess, UINT16 iIndex )
{
	CM_OriginateTrrblType	*pTrrbl;

	pTrrbl = GS_NewTrrbl( CM_OriginateTrrblType );
	pTrrbl->eRequest			= TREQ_ORIG_OPEN_CONNECTION;
	pTrrbl->xReturnQueue		= CC_xQid;
	pTrrbl->xUserHandle 		= (void *)iIndex;
	pTrrbl->fTargetResp			= ( cc_s.aiTrgErrCount[ iIndex ] >= CC_TARGET_RESP_MAX_COUNT ) ? TRUE : FALSE;
	pTrrbl->iPortId				= cc_InsMacPortKey[ iIndex ].iPortId;
	pTrrbl->lMacId				= cc_InsMacPortKey[ iIndex ].lMacId;
	pTrrbl->sKey				= cc_InsMacPortKey[ iIndex ].sKey;
	pTrrbl->eStatus				= cc_InsMacPortKey[ iIndex ].eStatus;
	pTrrbl->bTimeoutMult		= psLeAccess->psLeConnParams->bTimeoutMult & CC_TMO_MULTI_MASK;
	pTrrbl->bClassTrigger		= psLeAccess->psLeConnParams->bClassTrigger;
	UC_bTObLong( &pTrrbl->lLeOTRpi[ 0 ], &( psLeAccess->psLeConnParams->lLeOTRpi[ 0 ] ) );
	pTrrbl->iLeOTParams 		= psLeAccess->psLeConnParams->iLeOTParams;
	UC_bTObLong( &pTrrbl->lLeTORpi[ 0 ], &( psLeAccess->psLeConnParams->lLeTORpi[ 0 ] ) );
	pTrrbl->iLeTOParams 		= psLeAccess->psLeConnParams->iLeTOParams;
	pTrrbl->bPathSize			= psLeAccess->psLeConnPath->bOpenPathSize;
	pTrrbl->paiLePath			= (LeUINT16 *)( psLeAccess->psLeConnPath + 1 );
	pTrrbl->bConfigSize1		= UC_iTOiLe( psLeAccess->psLeModuleConfig1->iLeSize ) >> 1;
	pTrrbl->bConfigSize2		= UC_iTOiLe( psLeAccess->psLeModuleConfig2->iLeSize ) >> 1;
	pTrrbl->paiLeConfig1		= (LeUINT16 *)( (UINT8 *)( psLeAccess->psLeModuleConfig1 ) + sizeof( UINT16 ) );
	pTrrbl->paiLeConfig2		= (LeUINT16 *)( (UINT8 *)( psLeAccess->psLeModuleConfig2 ) + sizeof( UINT16 ) );
	pTrrbl->iClass				= UC_iTOiLe( psLeAccess->psLeImpDetails->iLeClassTO );
	pTrrbl->iInstanceConsumer	= UC_iTOiLe( psLeAccess->psLeImpDetails->iLeInstanceTO );
	pTrrbl->iInstanceProducer	= UC_iTOiLe( psLeAccess->psLeImpDetails->iLeInstanceOT );
	pTrrbl->bOTHeaderFormat		= UC_iTOiLe( psLeAccess->psLeConnFlags->iLeFlags ) & CC_CF_STYLE_MASK;
	pTrrbl->bTOHeaderFormat		= ( UC_iTOiLe( psLeAccess->psLeConnFlags->iLeFlags ) >> 3 ) & CC_CF_STYLE_MASK;
	pTrrbl->bHeaderProducer		= ( pTrrbl->bOTHeaderFormat == CC_CF_STYLE_32_BIT_RP ) ? 4 : 0;
	pTrrbl->bHeaderConsumer		= ( pTrrbl->bTOHeaderFormat == CC_CF_STYLE_32_BIT_RP ) ? 4 : 0;
	pTrrbl->bOTSchedule 		= psLeAccess->psLeImpDetails->bOTSchedule;
	pTrrbl->bTOSchedule 		= psLeAccess->psLeImpDetails->bTOSchedule;
#ifdef	CM_USE_LARGE_FOPEN
	pTrrbl->iConnectSizeOT		= UC_iTOiLe( psLeAccess->psLeImpDetails->iLeConnectSizeOT );
	pTrrbl->iConnectSizeTO		= UC_iTOiLe( psLeAccess->psLeImpDetails->iLeConnectSizeTO );
#endif
	GS_PutMsgQueue( CM_xQid, pTrrbl );
	*( psLeAccess->piState ) |= CC_PS_OPENING;
}

/*---------------------------------------------------------------------------
** cc_IssueCloseRequest()
**---------------------------------------------------------------------------
*/
void	cc_IssueCloseRequest( cc_LeRecordAccessType *psLeAccess, UINT16 iIndex )
{
	CM_OriginateTrrblType  *pTrrbl;

	pTrrbl = GS_NewTrrbl( CM_OriginateTrrblType );
	pTrrbl->eRequest			= TREQ_ORIG_CLOSE_CONNECTION;
	pTrrbl->xReturnQueue		= CC_xQid;
	pTrrbl->xUserHandle 		= (void*)iIndex;
	pTrrbl->iRecordId			= *( psLeAccess->piRecordId );
	pTrrbl->bPathSize			= psLeAccess->psLeConnPath->bOpenPathSize;
	pTrrbl->paiLePath			= (LeUINT16 *)( psLeAccess->psLeConnPath + 1 );
	pTrrbl->bConfigSize1		= UC_iTOiLe( psLeAccess->psLeModuleConfig1->iLeSize ) >> 1;
	pTrrbl->bConfigSize2		= UC_iTOiLe( psLeAccess->psLeModuleConfig2->iLeSize ) >> 1;
	pTrrbl->paiLeConfig1		= (LeUINT16 *)( (UINT8 *)( psLeAccess->psLeModuleConfig1 ) + sizeof( UINT16 ) );
	pTrrbl->paiLeConfig2		= (LeUINT16 *)( (UINT8 *)( psLeAccess->psLeModuleConfig2 ) + sizeof( UINT16 ) );
	pTrrbl->bOTSchedule 		= psLeAccess->psLeImpDetails->bOTSchedule;
	pTrrbl->bTOSchedule 		= psLeAccess->psLeImpDetails->bTOSchedule;

	if( cc_s.bEnabledConns[ iIndex ] != CC_ENABLE_CONN_STATUS_STOP )
	{
		pTrrbl->fIssueForwardClose = TRUE;
	}
	else
	{
		pTrrbl->fIssueForwardClose = FALSE;
	}
	GS_PutMsgQueue( CM_xQid, pTrrbl );
	*( psLeAccess->piState ) |= CC_PS_CLOSING;
}

/*---------------------------------------------------------------------------
** cc_SetConnRecord()
**---------------------------------------------------------------------------
*/
UINT16	cc_SetConnRecord( UINT16 iIndex )
{
	UINT16					i;
	UINT16					ii;
	UINT8					*pb;
	CC_LeIAImpDefinedType	*psLeImpDefined;
	cc_AttrParseType		*psParse;
	cc_LeRecordHeaderType	*psLeRecord;
	UINT16					iTotalSize;

	if( ( psLeImpDefined = cc_s.asAttrParse[ CC_IA_IMP_DEFINED - 1 ].psData ) != NULL )
	{
		if( psLeImpDefined->iLeRevision != UC_iTOiLe( CC_IMP_DEFINED_REV ) )
		{
			return( CI_GRC_BAD_DATA );
		}
	}

	iTotalSize = sizeof( cc_LeRecordHeaderType );
	for( i = 0 ; i < CC_NUM_ATTRIBUTES ; i++ )
	{
		iTotalSize += UC_Max( cc_s.asAttrParse[ i ].iSize, cc_s.asAttrParse[ i ].iSizeFixed );
	}
	if( iTotalSize > CD_MAX_UNSCHEDULED_DATA_SIZE )
	{
		return( CI_GRC_NO_RESOURCE );
	}
	else
	{
		psLeRecord = (cc_LeRecordHeaderType *)( &cc_sRecBuff.bCurrentRecord[ iIndex ][ 0 ] );
	}
	psLeRecord->iSize		= iTotalSize;
	psLeRecord->iState		= CC_PS_CLOSED;
	psLeRecord->iRecordId	= 0;
	psLeRecord->iInstanceId	= iIndex + 1;
	pb = (UINT8*)( psLeRecord + 1 );
	for( i = 1 ; i <= CC_NUM_ATTRIBUTES ; i++ )
	{
		switch( i )
		{
			case 8:
				ii = 10;
				break;

			case 9:
				ii = 8;
				break;

			case 10:
				ii = 9;
				break;

			case 12: case 13: case 14: case 15: case 16:
				ii = i + 1;
				break;

			case 17:
				ii = 12;
				break;

			default:
				ii = i;
				break;
		}
		psParse = &( cc_s.asAttrParse[ ii - 1 ] );
		if( psParse->iSize > 0 )
		{
			/*
			** Copy actual data into the record.
			*/
			UC_CopyMem( pb, psParse->psData, psParse->iSize );
			pb += psParse->iSize;
		}
		else
		{
			/*
			** No real data.
			** Fill the fixed length portion of the attribute with zeros.
			*/
			UC_SetMem( pb, 0, psParse->iSizeFixed );
			pb += psParse->iSizeFixed;
		}
	}
	/*
	** Move the new information into the connection table.
	*/
	cc_s.apsLeRecordData[ iIndex ] = psLeRecord;
	cc_AccessRecord( iIndex, &cc_sLeAccess[ iIndex ] );
	cc_s.aiTrgErrCount[ iIndex ] = 0;

	/* Delete current forward open request table, and set new parameter to the table */
	cc_DelFwdReqTbl( iIndex );
	cc_SetFwdReqTbl( iIndex );
	return( CI_GRC_SUCCESS );
}

/*---------------------------------------------------------------------------
** cc_CompressConnRecord()
**---------------------------------------------------------------------------
*/
UINT16 cc_CompressConnRecord( void )
{
	cc_LeRecordHeaderType	*psLeRecord;
	UINT16					iTotalSize;
	UINT16 					i;

	cc_sRecBuff.lTotalSize = 0;

	for( i=0; i < cc_s.iMaxInstance; i++ )
	{
		if( cc_s.apsLeRecordData[ i ] != NULL )
		{
			if( ( psLeRecord = (cc_LeRecordHeaderType *)cc_RecAlloc( cc_s.apsLeRecordData[ i ]->iSize ) ) == NULL )
			{
				return( CI_GRC_NO_RESOURCE );
			}
			UC_CopyMem( (UINT8 *)psLeRecord, (UINT8 *)( cc_s.apsLeRecordData[ i ] ), cc_s.apsLeRecordData[ i ]->iSize );
			cc_s.apsLeBackupRecordData[ i ] = psLeRecord;
		}
		else
		{
			cc_s.apsLeBackupRecordData[ i ] = NULL;
		}
	}
	return( CI_GRC_SUCCESS );
}

/*---------------------------------------------------------------------------
** cc_CreateAllInstance()
**---------------------------------------------------------------------------
*/
UINT16	cc_CreateAllInstance( CD_PacketTrrblType *pTrrbl, UINT16 *piExStatus )
{
	UINT8			iGrc;
	UINT16			i;
	UINT16			iAttribute;
	UINT16			iIndex;
	INT16			iPairs;
	CB_ComBufType	*pComBuf;
	CB_ComBufType	*pComBufNew;
	CI_IoiType		*pIOI;

	pComBuf = pTrrbl->pComBuf;
	pIOI	= CB_GetDataPtrComBuf( pComBuf );
	if( pIOI->bIoiSize != 0 )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_PATH );
	}
	CB_ShrinkComBuf( pComBuf, CI_IoiSize( pIOI ) );

	if( cc_s.eState != CC_EDITING )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_OBJ_MODE );
	}
	if( ( cc_s.sNvReqSave.psTrrbl != NULL ) ||
		( cc_s.sDlReqSave.psTrrbl != NULL ) ||
		( cc_s.sClReqSave.psTrrbl != NULL ) )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_OBJ_MODE );
	}
	/*
	** Locate an available instance.
	** Remember that the table index is the instance - 1.
	*/
	for( iIndex = 0 ; iIndex < CC_MAX_INSTANCES ; iIndex++ )
	{
		if( cc_s.apsLeRecordData[ iIndex ] == NULL )
		{
			break;
		}
	}
	if( iIndex == CC_MAX_INSTANCES )
	{
		CB_ClearComBuf( pComBuf );
		if( ( pComBufNew = CB_TradeForBiggerClear( pComBuf, sizeof( CI_GoodReplyHeaderType ) + DL_PACKET_HEADER_SIZE + sizeof( UINT16 ) ) ) == NULL )
		{
			return( CI_GRC_NO_RESOURCE );
		}
		pTrrbl->pComBuf = pComBufNew;
		*piExStatus = CC_ERC_NORES_INSTANCE;
		return( CI_GRC_NO_RESOURCE );
	}
	iGrc = CI_GRC_SUCCESS;

	for( i = 0 ; i < CC_NUM_ATTRIBUTES ; i++ )
	{
		cc_s.asAttrParse[ i ].psData	= NULL;
		cc_s.asAttrParse[ i ].iSize 	= 0;
	}
	if( ( iGrc = cc_ParseAttr( pComBuf, CC_IA_CONN_FLAGS ) ) != CI_GRC_SUCCESS )
	{
		CB_ClearComBuf( pComBuf );
		return( iGrc );
	}

	CB_StripComBuf( pComBuf, &iPairs, sizeof( INT16 ) );
	iPairs = UC_iTOiLe( iPairs );

	while( ( iPairs > 0 ) && ( CB_GetDataSizeComBuf( pComBuf ) > 0 ) )
	{
		CB_StripComBuf( pComBuf, &iAttribute, sizeof( UINT16 ) );
		iAttribute = UC_iTOiLe( iAttribute );
		switch( iAttribute )
		{
			case CC_IA_CONN_FLAGS:
			case CC_IA_DEVICE_ID:
			case CC_IA_INSTANCE_NUMBER:
			case CC_IA_CONN_PARAMS:
			case CC_IA_CONN_PATH:
			case CC_IA_MODULE_CONFIG1:
			case CC_IA_CONN_NAME:
			case CC_IA_IMP_DEFINED:
			case CC_IA_MODULE_CONFIG2:
			case CC_IA_PROXY_DEVICE_ID:
			case CC_IA_CONNECTION_DISABLE:
				iGrc = cc_ParseAttr( pComBuf, iAttribute );
				break;

			case CC_IA_CONN_STATUS:
				iGrc = CI_GRC_ATTR_NOT_SETTABLE;
				break;

			default:
				iGrc = CI_GRC_UNDEFINED_ATTR;
				break;
		}
		/*
		** If this one went well, on to the next attribute number/data pair.
		** If we had trouble, bail out now.
		*/
		if( iGrc != CI_GRC_SUCCESS )
		{
			CB_ClearComBuf( pComBuf );
			return( iGrc );
		}
		iPairs--;
	}
	/*
	** Verify that we ended where we thought we should.
	*/
	if( iPairs > 0 )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_CONFIG_TOO_SMALL );
	}
	else if( CB_GetDataSizeComBuf( pComBuf ) > 0 )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_CONFIG_TOO_BIG );
	}
	if( ( iGrc = cc_SetConnRecord( iIndex ) ) == CI_GRC_SUCCESS )
	{
		cc_s.bEnabledConns[ iIndex ] = CC_ENABLE_CONN_STATUS_CLOSE;
		cc_s.sOpenError[ iIndex ].bCCStatus = CC_CONN_STS_CLOSE_STOP;
		cc_fEditConnRecord[ iIndex ] = TRUE;
		cc_s.iInstances++;
		cc_UpdateMaxInstanceNo();

		CB_ClearComBuf( pComBuf );
		if( ( pComBufNew = CB_TradeForBiggerClear( pComBuf, sizeof( CI_GoodReplyHeaderType ) + DL_PACKET_HEADER_SIZE + sizeof( UINT16 ) ) ) == NULL )
		{
			return( CI_GRC_NO_RESOURCE );
		}
		pTrrbl->pComBuf = pComBufNew;
		iIndex = UC_iTOiLe( iIndex + 1 );
		CB_PreSetComBufWord( pComBufNew, iIndex );
	}
	else
	{
		CB_ClearComBuf( pComBuf );
		if( iGrc == CI_GRC_NO_RESOURCE )
		{
			if( ( pComBufNew = CB_TradeForBiggerClear( pComBuf, sizeof( CI_GoodReplyHeaderType ) + DL_PACKET_HEADER_SIZE + sizeof( UINT16 ) ) ) == NULL )
			{
				return( CI_GRC_NO_RESOURCE );
			}
			pTrrbl->pComBuf = pComBufNew;
			*piExStatus = CC_ERC_NORES_MEMORY;
		}
	}
	return( iGrc );
}

/*---------------------------------------------------------------------------
** cc_CloseSubProc()
**---------------------------------------------------------------------------
*/
BOOL8	cc_CloseSubProc( UINT16 iInstance, BOOL8 fForwardClose )
{
	cc_LeRecordAccessType	*psLeAccess;

	if( cc_s.apsLeRecordData[ iInstance ] != NULL )
	{
		psLeAccess = &cc_sLeAccess[ iInstance ];
		if( fForwardClose )
		{
			cc_s.bEnabledConns[ iInstance ] = CC_ENABLE_CONN_STATUS_CLOSE;
		}
		else
		{
			cc_s.bEnabledConns[ iInstance ] = CC_ENABLE_CONN_STATUS_STOP;
		}

		if( *( psLeAccess->piState ) & CC_PS_OPENED )
		{
			if( !( *( psLeAccess->piState ) & CC_PS_CLOSING ) )
			{
				if( cc_s.iUcmmReqIndex < CC_MAX_FWD_REQUEST )
				{
					cc_s.iUcmmReqIndex++;
					cc_IssueCloseRequest( psLeAccess, iInstance );
				}
			}
			return( FALSE );
		}
		if( ( *( psLeAccess->piState ) & CC_PS_OPENING ) || ( *( psLeAccess->piState ) & CC_PS_CLOSING ) )
		{
			return( FALSE );
		}
		return( TRUE );
	}
	return( TRUE );
}

/*---------------------------------------------------------------------------
** cc_DeleteSubProc()
**---------------------------------------------------------------------------
*/
BOOL8	cc_DeleteSubProc( UINT16 iIndex )
{
	cc_LeRecordAccessType	*psLeAccess;

	if( cc_s.apsLeRecordData[ iIndex ] != NULL )
	{
		psLeAccess = &cc_sLeAccess[ iIndex ];
		if( *( psLeAccess->piState ) & CC_PS_OPENED )
		{
			if( !( *( psLeAccess->piState ) & CC_PS_CLOSING ) )
			{
				if( cc_s.iUcmmReqIndex < CC_MAX_FWD_REQUEST )
				{
					cc_s.iUcmmReqIndex++;
					cc_IssueCloseRequest( psLeAccess, iIndex );
				}
			}
			return( FALSE );
		}
		if( ( *( psLeAccess->piState ) & CC_PS_OPENING ) || ( *( psLeAccess->piState ) & CC_PS_CLOSING ) )
		{
			return( FALSE );
		}
		cc_DelFwdReqTbl( iIndex );
		cc_s.aiTrgErrCount[ iIndex ] = 0;
		cc_s.apsLeRecordData[ iIndex ] = NULL;
		cc_fEditConnRecord[ iIndex ] = TRUE;
		UC_SetMemWords( (UINT16 *)&cc_sRecBuff.bCurrentRecord[ iIndex ][ 0 ], 0, ( sizeof( cc_LeRecordHeaderType ) + CC_INSTANCE_REC_SIZE ) >> 1 );
		cc_s.iInstances--;
		cc_UpdateMaxInstanceNo();
	}
	return( TRUE );
}

/*---------------------------------------------------------------------------
** cc_CloseConnRecordRet()
**---------------------------------------------------------------------------
*/
void	cc_CloseConnRecordRet( void )
{
	UINT16	i;

	if( cc_s.sClReqSave.iInstance == 0 )
	{
		for( i = 0 ; i < CC_MAX_INSTANCES ; i++ )
		{
			if( !cc_CloseSubProc( i, cc_s.sClReqSave.fForwardClose ) )
			{
				return;
			}
		}
	}
	else
	{
		if( !cc_CloseSubProc( ( cc_s.sClReqSave.iInstance - 1 ), cc_s.sClReqSave.fForwardClose ) )
		{
			return;
		}
	}
	cc_s.fInternalEnabledConns = TRUE;
	CB_ClearComBuf( cc_s.sClReqSave.pComBuf );
	CI_PrependReplyHeader( cc_s.sClReqSave.pComBuf, CC_SC_CLOSE_CONNECTION, CI_GRC_SUCCESS );
	GS_ReturnTrrblCombuf( cc_s.sClReqSave.psTrrbl );
	cc_s.sClReqSave.psTrrbl = NULL;
	return;
}

/*---------------------------------------------------------------------------
** cc_DeleteConnRecordRet()
**---------------------------------------------------------------------------
*/
void	cc_DeleteConnRecordRet( void )
{
	UINT16	i;

	if( cc_s.sDlReqSave.iInstance == 0 )
	{
		for( i = 0 ; i < CC_MAX_INSTANCES ; i++ )
		{
			if( !cc_DeleteSubProc( i ) )
			{
				return;
			}
		}
	}
	else
	{
		if( !cc_DeleteSubProc( cc_s.sDlReqSave.iInstance - 1 ) )
		{
			return;
		}
	}
	CB_ClearComBuf( cc_s.sDlReqSave.pComBuf );
	CI_PrependReplyHeader( cc_s.sDlReqSave.pComBuf, CI_SC_DELETE, CI_GRC_SUCCESS );
	GS_ReturnTrrblCombuf( cc_s.sDlReqSave.psTrrbl );
	cc_s.sDlReqSave.psTrrbl = NULL;
	return;
}

/*---------------------------------------------------------------------------
** cc_DeleteAllInstance()
**---------------------------------------------------------------------------
*/
UINT16	cc_DeleteAllInstance( CD_PacketTrrblType *pTrrbl )
{
	CB_ComBufType	*pComBuf;
	CI_IoiType		*pIOI;
	UINT16			i;

	pComBuf = pTrrbl->pComBuf;
	pIOI	= CB_GetDataPtrComBuf( pComBuf );
	if( pIOI->bIoiSize != 0 )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_PATH );
	}
	if( cc_s.eState != CC_EDITING )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_OBJ_MODE );
	}
	if( ( cc_s.sNvReqSave.psTrrbl != NULL ) || ( cc_s.sDlReqSave.psTrrbl != NULL ) || ( cc_s.sClReqSave.psTrrbl != NULL ) )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_OBJ_MODE );
	}
	for( i = 0 ; i < CC_MAX_INSTANCES ; i++ )
	{
		if( !cc_DeleteSubProc( i ) )
		{
			cc_s.sDlReqSave.psTrrbl    = pTrrbl;
			cc_s.sDlReqSave.pComBuf    = pComBuf;
			cc_s.sDlReqSave.iInstance  = 0;
			return( CI_GRC_STILL_PROCESSING );
		}
	}
	CB_ClearComBuf( pComBuf );
	return( CI_GRC_SUCCESS );
}

/*---------------------------------------------------------------------------
** cc_DeleteInstance()
**---------------------------------------------------------------------------
*/
UINT16	cc_DeleteInstance( CD_PacketTrrblType *pTrrbl, UINT16 iInstance )
{
	CB_ComBufType	*pComBuf;
	CI_IoiType		*pIOI;

	pComBuf = pTrrbl->pComBuf;
	pIOI	= CB_GetDataPtrComBuf( pComBuf );
	if( pIOI->bIoiSize != 0 )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_PATH );
	}
	if( cc_s.eState != CC_EDITING )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_OBJ_MODE );
	}
	if( ( cc_s.sNvReqSave.psTrrbl != NULL ) || ( cc_s.sDlReqSave.psTrrbl != NULL ) || ( cc_s.sClReqSave.psTrrbl != NULL ) )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_OBJ_MODE );
	}
	if( iInstance > cc_s.iMaxInstance )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_CLASS_INSTANCE );
	}
	if( cc_s.apsLeRecordData[ iInstance - 1 ] == NULL )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_CLASS_INSTANCE );
	}
	if( !cc_DeleteSubProc( iInstance - 1 ) )
	{
		cc_s.sDlReqSave.psTrrbl = pTrrbl;
		cc_s.sDlReqSave.pComBuf = pComBuf;
		cc_s.sDlReqSave.iInstance  = iInstance;
		return( CI_GRC_STILL_PROCESSING );
	}
	CB_ClearComBuf( pComBuf );
	return( CI_GRC_SUCCESS );
}

/*---------------------------------------------------------------------------
** cc_ParseTblSet()
**---------------------------------------------------------------------------
*/
void	cc_ParseTblSet( cc_AttrParseType *psParse, UINT16 iFixed, UINT16 iOffset, UINT16 iLength, UINT16 iMultiplier )
{
	psParse->iSizeFixed 	 = iFixed;
	psParse->iSizeOffset	 = iOffset;
	psParse->iSizeLength	 = iLength;
	psParse->iSizeMultiplier = iMultiplier;
}

/*---------------------------------------------------------------------------
** cc_GetAttributeAllClass()
**---------------------------------------------------------------------------
*/
UINT16	cc_GetAttributeAllClass( CD_PacketTrrblType *pTrrbl )
{
	CB_ComBufType			*pComBuf;
	CB_ComBufType			*pComBufNew;
	CI_IoiType				*pIOI;
	CC_LeClassAttributeType *psLeAttr;

	pComBuf = pTrrbl->pComBuf;
	pIOI	= CB_GetDataPtrComBuf( pComBuf );
	if( pIOI->bIoiSize != 0 )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_PATH );
	}
	if( cc_s.sDlReqSave.psTrrbl != NULL )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_OBJ_MODE );
	}
	/*
	** Class attributes.
	** Make sure there is enough room for the reply in the combuf.
	*/
	if( ( pComBufNew = CB_TradeForBiggerClear( pComBuf, sizeof( CI_GoodReplyHeaderType ) + DL_PACKET_HEADER_SIZE + sizeof( CC_LeClassAttributeType ) ) ) == NULL )
	{
		return( CI_GRC_NO_RESOURCE );
	}
	pTrrbl->pComBuf = pComBufNew;
	/*
	** Fill in the class data. Header will be added by the guy who called us.
	*/
	CB_ExpandComBuf( pComBufNew, sizeof( CC_LeClassAttributeType ) );
	psLeAttr = (CC_LeClassAttributeType *)CB_GetDataPtrComBuf( pComBufNew );
	psLeAttr->iLeRevision = UC_iTOiLe( CC_REVISION );
	UC_lTObSwap( &psLeAttr->lLeMaxInstance[ 0 ], (UINT32)cc_s.iMaxInstance );
	UC_lTObSwap( &psLeAttr->lLeNumInstances[ 0 ], ( UINT32 )cc_s.iInstances );
	UC_lTObSwap( &psLeAttr->lLeNetSignature[ 0 ], cc_s.lNetSignature );
	UC_lTObSwap( &psLeAttr->iLeImpDefinedRev[ 0 ], CC_IMP_DEFINED_REV );
	return( CI_GRC_SUCCESS );
}

/*---------------------------------------------------------------------------
** cc_SetAttributeSingleClass()
**---------------------------------------------------------------------------
*/
UINT16	cc_SetAttributeSingleClass( CD_PacketTrrblType *pTrrbl )
{
	CB_ComBufType	*pComBuf;
	CB_ComBufType	*pComBufNew;
	CI_IoiType		*pIOI;
	UINT16			iAttribute;
	UINT16			iGrc;
	UINT16			iReqSize;

	pComBuf = pTrrbl->pComBuf;
	if( ( iGrc = CI_ParseIoi( pComBuf, NULL, &iAttribute ) ) != CI_GRC_SUCCESS )
	{
		CB_ClearComBuf( pComBuf );
		return( iGrc );
	}
	pIOI = CB_GetDataPtrComBuf( pComBuf );
	if( pIOI->bIoiSize != 0 )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_PATH );
	}
	CB_ShrinkComBuf( pComBuf, CI_IoiSize( pIOI ) );
	switch( iAttribute )
	{
		case CC_CA_SIGNATURE:
			iReqSize = CB_GetDataSizeComBuf( pComBuf );
			if( iReqSize < sizeof( UINT32 ) )
			{
				CB_ClearComBuf( pComBuf );
				return( CI_GRC_CONFIG_TOO_SMALL );
			}
			if( iReqSize > sizeof( UINT32 ) )
			{
				CB_ClearComBuf( pComBuf );
				return( CI_GRC_CONFIG_TOO_BIG );
			}
			cc_s.lNetSignature = *(UINT32 *)CB_GetDataPtrComBuf( pComBuf );
			CB_ClearComBuf( pComBuf );
			return( CI_GRC_SUCCESS );

		case CC_CA_REVISION:
		case CC_CA_MAX_INSTANCE:
		case CC_CA_NUM_INSTANCES:
		case CC_CA_REV_OF_IA_IMP_DEF:
			CB_ClearComBuf( pComBuf );
			return( CI_GRC_ATTR_NOT_SETTABLE );

		default:
			CB_ClearComBuf( pComBuf );
			return( CI_GRC_UNDEFINED_ATTR );
	}
}

/*---------------------------------------------------------------------------
** cc_GetAttributeAllInstance()
**---------------------------------------------------------------------------
*/
UINT16	cc_GetAttributeAllInstance( CD_PacketTrrblType *pTrrbl, UINT16 iInstance )
{
	CB_ComBufType			*pComBuf;
	CB_ComBufType			*pComBufNew;
	CI_IoiType				*pIOI;
	UINT8					*pb;
	cc_LeRecordHeaderType	*psLeRecord;

	pComBuf = pTrrbl->pComBuf;
	pIOI	= CB_GetDataPtrComBuf( pComBuf );
	if( pIOI->bIoiSize != 0 )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_PATH );
	}
	if( cc_s.sDlReqSave.psTrrbl != NULL )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_OBJ_MODE );
	}
	if( ( iInstance > CC_MAX_INSTANCES )||( ( psLeRecord = cc_s.apsLeRecordData[ iInstance - 1 ] ) == NULL ) )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_CLASS_INSTANCE );
	}
	/*
	** Valid instance number.
	** Make sure we have enough room for the reply in the combuf.
	*/
	if( ( pComBufNew = CB_TradeForBiggerClear( pComBuf, sizeof( CI_GoodReplyHeaderType ) + DL_PACKET_HEADER_SIZE + ( psLeRecord->iSize - ( sizeof( UINT16 ) << 1 ) ) ) ) == NULL )
	{
		return( CI_GRC_NO_RESOURCE );
	}
	pTrrbl->pComBuf = pComBufNew;
	/*
	** Copy the whole record in one blob.  The data is kept in the format of the get attribute all
	** (which is NOT the numerical order of the individual attributes...)
	*/
	pb = (UINT8 *)psLeRecord;
	pb += sizeof( cc_LeRecordHeaderType );

	( (CC_LeIAConnStatusType *)pb )->bPad = 0;
	switch( cc_s.sOpenError[ iInstance - 1 ].bCCStatus )
	{
		case CC_CONN_STS_CLOSE_STOP:
			( (CC_LeIAConnStatusType *)pb )->bStatus			= CC_GRC_EXTENDED;
			( (CC_LeIAConnStatusType *)pb )->iLeExtendedStatus	= UC_iTOiLe( CC_ERC_CONN_CLOSED_STOPED );
			break;
		case CC_CONN_STS_REQ_WAIT:
			( (CC_LeIAConnStatusType *)pb )->bStatus			= CC_GRC_EXTENDED;
			( (CC_LeIAConnStatusType *)pb )->iLeExtendedStatus	= UC_iTOiLe( CC_ERC_CONN_OPEN_PEND );
			break;
		case CC_CONN_STS_REQ_COMPLETE:
			( (CC_LeIAConnStatusType *)pb )->bStatus			= cc_s.sOpenError[ iInstance - 1 ].bGenStatus;
			( (CC_LeIAConnStatusType *)pb )->iLeExtendedStatus	= UC_iTOiLe( cc_s.sOpenError[ iInstance - 1 ].iExtStatus );
			break;
	};
	CB_PrependComBuf( pComBufNew, pb, psLeRecord->iSize - sizeof( cc_LeRecordHeaderType ) );
	return( CI_GRC_SUCCESS );
}

/*---------------------------------------------------------------------------
** cc_GetAttributeSingleInstance()
**---------------------------------------------------------------------------
*/
UINT16	cc_GetAttributeSingleInstance( CD_PacketTrrblType *pTrrbl, UINT16 iInstance )
{
	CB_ComBufType			*pComBuf;
	CB_ComBufType			*pComBufNew;
	CI_IoiType				*pIOI;
	cc_LeRecordAccessType	*psLeAccess;
	UINT16					iAttribute;
	UINT8					bGeneralStatus;

	pComBuf = pTrrbl->pComBuf;

	if( ( bGeneralStatus = CI_ParseIoi( pComBuf, NULL, &iAttribute ) ) != CI_GRC_SUCCESS )
	{
		CB_ClearComBuf( pComBuf );
		return( bGeneralStatus );
	}
	pIOI	= CB_GetDataPtrComBuf( pComBuf );
	if( pIOI->bIoiSize != 0 )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_PATH );
	}
	if( ( iInstance > CC_MAX_INSTANCES )||( cc_s.apsLeRecordData[ iInstance - 1 ] == NULL ) )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_CLASS_INSTANCE );
	}

	psLeAccess = &cc_sLeAccess[ iInstance - 1 ];

	switch( iAttribute )
	{
		/* Connection Status(Attribute No.1) */
		case CC_IA_CONN_STATUS:
		{
			CC_LeIAConnStatusType sConnectionStatus;

			if( ( pComBufNew = CB_TradeForBiggerClear( pComBuf, sizeof( CI_GoodReplyHeaderType ) + DL_PACKET_HEADER_SIZE + sizeof( CC_LeIAConnStatusType ) ) ) == NULL )
			{
				return( CI_GRC_NO_RESOURCE );
			}
			pTrrbl->pComBuf = pComBufNew;

			switch( cc_s.sOpenError[ iInstance - 1 ].bCCStatus )
			{
				case CC_CONN_STS_CLOSE_STOP:
					sConnectionStatus.bStatus			= CC_GRC_EXTENDED;
					sConnectionStatus.iLeExtendedStatus	= UC_iTOiLe( CC_ERC_CONN_CLOSED_STOPED );
					break;

				case CC_CONN_STS_REQ_WAIT:
					sConnectionStatus.bStatus			= CC_GRC_EXTENDED;
					sConnectionStatus.iLeExtendedStatus	= UC_iTOiLe( CC_ERC_CONN_OPEN_PEND );
					break;

				case CC_CONN_STS_REQ_COMPLETE:
					sConnectionStatus.bStatus			= cc_s.sOpenError[ iInstance - 1 ].bGenStatus;
					sConnectionStatus.iLeExtendedStatus	= UC_iTOiLe( cc_s.sOpenError[ iInstance - 1 ].iExtStatus );
					break;
			};
			sConnectionStatus.bPad = 0;

			CB_PrependComBuf( pComBufNew, &sConnectionStatus, sizeof( CC_LeIAConnStatusType ) );
			return( CI_GRC_SUCCESS );
		}

		/* Connection Flags(Attribute No.2) */
		case CC_IA_CONN_FLAGS:
			if( ( pComBufNew = CB_TradeForBiggerClear( pComBuf, sizeof( CI_GoodReplyHeaderType ) + DL_PACKET_HEADER_SIZE + sizeof( CC_LeIAConnFlagsType ) ) ) == NULL )
			{
				return( CI_GRC_NO_RESOURCE );
			}
			pTrrbl->pComBuf = pComBufNew;

			CB_PrependComBuf( pComBufNew, psLeAccess->psLeConnFlags, sizeof( UINT16 ) );
			return( CI_GRC_SUCCESS );

		/* Target Device ID(Attribute No.3) */
		case CC_IA_DEVICE_ID:
			if( ( pComBufNew = CB_TradeForBiggerClear( pComBuf, sizeof( CI_GoodReplyHeaderType ) + DL_PACKET_HEADER_SIZE + sizeof( CC_LeIADeviceIdType ) ) ) == NULL )
			{
				return( CI_GRC_NO_RESOURCE );
			}
			pTrrbl->pComBuf = pComBufNew;

			CB_PrependComBuf( pComBufNew, psLeAccess->psLeDeviceId, sizeof( CC_LeIADeviceIdType ) );
			return( CI_GRC_SUCCESS );

		/* CS Data Index Number(Attribtue No.4) */
		case CC_IA_INSTANCE_NUMBER:
			if( ( pComBufNew = CB_TradeForBiggerClear( pComBuf, sizeof( CI_GoodReplyHeaderType ) + DL_PACKET_HEADER_SIZE + sizeof( CC_LeIAInstanceNumberType ) ) ) == NULL )
			{
				return( CI_GRC_NO_RESOURCE );
			}
			pTrrbl->pComBuf = pComBufNew;

			CB_PrependComBuf( pComBufNew, psLeAccess->psLeInstanceNumber, sizeof( CC_LeIAInstanceNumberType ) );
			return( CI_GRC_SUCCESS );

		/* Net Connection Parameters(Attribute No.5) */
		case CC_IA_CONN_PARAMS:
			if( ( pComBufNew = CB_TradeForBiggerClear( pComBuf, sizeof( CI_GoodReplyHeaderType ) + DL_PACKET_HEADER_SIZE + sizeof( CC_LeIAConnParamsType ) ) ) == NULL )
			{
				return( CI_GRC_NO_RESOURCE );
			}
			pTrrbl->pComBuf = pComBufNew;

			CB_PrependComBuf( pComBufNew, psLeAccess->psLeConnParams, sizeof( CC_LeIAConnParamsType ) );
			return( CI_GRC_SUCCESS );

		/* Connection Path(Attribute No.6) */
		case CC_IA_CONN_PATH:
			if( ( pComBufNew = CB_TradeForBiggerClear( pComBuf, sizeof( CI_GoodReplyHeaderType ) + DL_PACKET_HEADER_SIZE + sizeof( CC_LeIAConnPathType ) ) ) == NULL )
			{
				return( CI_GRC_NO_RESOURCE );
			}
			pTrrbl->pComBuf = pComBufNew;

			CB_ExpandComBuf( pComBufNew, ( psLeAccess->psLeConnPath->bOpenPathSize << 1 ) );
			UC_CopyMem( CB_GetDataPtrComBuf( pComBufNew ), (UINT8 *)( psLeAccess->psLeConnPath + 1 ), ( psLeAccess->psLeConnPath->bOpenPathSize << 1 ) );

			CB_PrependComBuf( pComBufNew, psLeAccess->psLeConnPath, sizeof( CC_LeIAConnPathType ) );
			return( CI_GRC_SUCCESS );

		/* Config #1 Data(Attribute No.7) */
		case CC_IA_MODULE_CONFIG1:
			if( ( pComBufNew = CB_TradeForBiggerClear( pComBuf, sizeof( CI_GoodReplyHeaderType ) + DL_PACKET_HEADER_SIZE + sizeof( CC_LeIAModuleConfigType ) + UC_iTOiLe( psLeAccess->psLeModuleConfig1->iLeSize ) ) ) == NULL )
			{
				return( CI_GRC_NO_RESOURCE );
			}
			pTrrbl->pComBuf = pComBufNew;

			CB_ExpandComBuf( pComBufNew, UC_iTOiLe( psLeAccess->psLeModuleConfig1->iLeSize ) );
			UC_CopyMem( CB_GetDataPtrComBuf( pComBufNew ), (UINT8 *)( psLeAccess->psLeModuleConfig1 + 1 ), psLeAccess->psLeModuleConfig1->iLeSize );

			CB_PrependComBuf( pComBufNew, psLeAccess->psLeModuleConfig1, sizeof( CC_LeIAModuleConfigType ) );
			return( CI_GRC_SUCCESS );

		/* Connection Name(Attribute No.8) */
		case CC_IA_CONN_NAME:
			if( ( pComBufNew = CB_TradeForBiggerClear( pComBuf, sizeof( CI_GoodReplyHeaderType ) + DL_PACKET_HEADER_SIZE + sizeof( CC_LeIAConnNameType ) + ( psLeAccess->psLeConnName->bSize << 1 ) ) ) == NULL )
			{
				return( CI_GRC_NO_RESOURCE );
			}
			pTrrbl->pComBuf = pComBufNew;

			CB_ExpandComBuf( pComBufNew, ( psLeAccess->psLeConnName->bSize << 1 ) );
			UC_CopyMem( CB_GetDataPtrComBuf( pComBufNew ), (UINT8 *)( psLeAccess->psLeConnName + 1 ), ( psLeAccess->psLeConnName->bSize << 1 ) );

			CB_PrependComBuf( pComBufNew, psLeAccess->psLeConnName, sizeof( CC_LeIAConnNameType ) );
			return( CI_GRC_SUCCESS );

		/* I/O Mapping(Attribute No.9) */
		case CC_IA_IMP_DEFINED:
			if( ( pComBufNew = CB_TradeForBiggerClear( pComBuf, sizeof( CI_GoodReplyHeaderType ) + DL_PACKET_HEADER_SIZE + sizeof( CC_LeIAImpDefinedType ) + sizeof( CC_LeIAImpDefinedDetailType ) ) ) == NULL )
			{
				return( CI_GRC_NO_RESOURCE );
			}
			pTrrbl->pComBuf = pComBufNew;

			CB_PrependComBuf( pComBufNew, psLeAccess->psLeImpDetails, sizeof( CC_LeIAImpDefinedDetailType ) );
			CB_PrependComBuf( pComBufNew, psLeAccess->psLeImpDefined, sizeof( CC_LeIAImpDefinedType ) );
			return( CI_GRC_SUCCESS );

		/* Config #2 Data(Attribute No.10) */
		case CC_IA_MODULE_CONFIG2:
			if( ( pComBufNew = CB_TradeForBiggerClear( pComBuf, sizeof( CI_GoodReplyHeaderType ) + DL_PACKET_HEADER_SIZE + sizeof( CC_LeIAModuleConfigType ) + UC_iTOiLe( psLeAccess->psLeModuleConfig1->iLeSize ) ) ) == NULL )
			{
				return( CI_GRC_NO_RESOURCE );
			}
			pTrrbl->pComBuf = pComBufNew;

			CB_ExpandComBuf( pComBufNew, UC_iTOiLe( psLeAccess->psLeModuleConfig2->iLeSize ) );
			UC_CopyMem( CB_GetDataPtrComBuf( pComBufNew ), (UINT8 *)( psLeAccess->psLeModuleConfig2 + 1 ), psLeAccess->psLeModuleConfig2->iLeSize );

			CB_PrependComBuf( pComBufNew, psLeAccess->psLeModuleConfig2, sizeof( CC_LeIAModuleConfigType ) );
			return( CI_GRC_SUCCESS );

		/* Proxy Device ID(Attribute No.11) */
		case CC_IA_PROXY_DEVICE_ID:
			if( ( pComBufNew = CB_TradeForBiggerClear( pComBuf, sizeof( CI_GoodReplyHeaderType ) + DL_PACKET_HEADER_SIZE + sizeof( CC_LeIADeviceIdType ) ) ) == NULL )
			{
				return( CI_GRC_NO_RESOURCE );
			}
			pTrrbl->pComBuf = pComBufNew;

			CB_PrependComBuf( pComBufNew, psLeAccess->psLeProxyDeviceId, sizeof( CC_LeIADeviceIdType ) );
			return( CI_GRC_SUCCESS );

		/* Connection Disable(Attribute No.12) */
		case CC_IA_CONNECTION_DISABLE:
			if( ( pComBufNew = CB_TradeForBiggerClear( pComBuf, sizeof( CI_GoodReplyHeaderType ) + DL_PACKET_HEADER_SIZE + sizeof( CC_IAConnDisableType ) ) ) == NULL )
			{
				return( CI_GRC_NO_RESOURCE );
			}
			pTrrbl->pComBuf = pComBufNew;
			if( cc_s.sOpenError[ iInstance - 1 ].bCCStatus == CC_CONN_STS_CLOSE_STOP )
			{
				CB_PreSetComBuf( pComBufNew, CC_CONN_DISABLE );
			}
			else
			{
				CB_PreSetComBuf( pComBufNew, CC_CONN_ENABLE );
			}
			return( CI_GRC_SUCCESS );

		default:
			CB_ClearComBuf( pComBuf );
			return( CI_GRC_UNDEFINED_ATTR );
	}
}

/*---------------------------------------------------------------------------
** cc_SetAttributeAllInstance()
**---------------------------------------------------------------------------
*/
UINT16	cc_SetAttributeAllInstance( CD_PacketTrrblType *pTrrbl, UINT16 iInstance, UINT16 *piExStatus )
{
	CB_ComBufType	*pComBuf;
	CB_ComBufType	*pComBufNew;
	CI_IoiType		*pIOI;
	UINT16			iSize;
	UINT16			iReadParamNumber;
	UINT16			iAttribute;
	UINT16			iGrc;
	UINT16 			i;

	pComBuf = pTrrbl->pComBuf;
	pIOI	= CB_GetDataPtrComBuf( pComBuf );
	if( pIOI->bIoiSize != 0 )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_PATH );
	}
	CB_ShrinkComBuf( pComBuf, CI_IoiSize( pIOI ) );

	if( cc_s.eState != CC_EDITING )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_OBJ_MODE );
	}
	if( ( cc_s.sNvReqSave.psTrrbl != NULL ) ||
		( cc_s.sDlReqSave.psTrrbl != NULL ) ||
		( cc_s.sClReqSave.psTrrbl != NULL ) )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_OBJ_MODE );
	}
	if( iInstance > cc_s.iMaxInstance )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_CLASS_INSTANCE );
	}
	if( cc_s.apsLeRecordData[ iInstance - 1 ] == NULL )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_CLASS_INSTANCE );
	}
	iSize = CB_GetDataSizeComBuf( pComBuf );
	if( iSize < ( sizeof( CC_LeIAConnFlagsType )
				+ ( sizeof( CC_LeIADeviceIdType ) * 2 )
				+ sizeof( CC_LeIAInstanceNumberType )
				+ sizeof( CC_LeIAConnParamsType )
				+ sizeof( CC_LeIAConnPathType )
				+ ( sizeof( CC_LeIAModuleConfigType ) * 2 )
				+ sizeof( CC_LeIAConnNameType )
				+ sizeof( CC_LeIAImpDefinedType )
				+ sizeof( CC_LeIASafetyParamType )
				+ sizeof( CC_LeIAConfigInstanceType )
				+ sizeof( CC_LeIAIdAllocationType )
				+ sizeof( CC_IAConnDisableType ) ) )
	{
		CB_ClearComBuf( pComBuf );
		return ( CI_GRC_CONFIG_TOO_SMALL );
	}

	for( i = 0 ; i < CC_NUM_ATTRIBUTES ; i++ )
	{
		cc_s.asAttrParse[ i ].psData	= NULL;
		cc_s.asAttrParse[ i ].iSize 	= 0;
	}

	iReadParamNumber = 1;
	iGrc = CI_GRC_SUCCESS;

	while( ( iReadParamNumber <= CC_NUM_OF_IA_SETTABLE ) && ( CB_GetDataSizeComBuf( pComBuf ) > 0 ) )
	{
		switch( iReadParamNumber )
		{
			case 8:
			case 9:
				iAttribute = iReadParamNumber;
				break;

			case 11:
				iAttribute = iReadParamNumber + 2;
				break;

			case 7:
			case 12:
			case 13:
				iAttribute = iReadParamNumber + 3;
				break;

			case 14:
				iAttribute = iReadParamNumber - 2;
				break;

			default:
				iAttribute = iReadParamNumber + 1;
				break;
		}
		iGrc = cc_ParseAttr( pComBuf, iAttribute );
		if( iGrc != CI_GRC_SUCCESS )
		{
			CB_ClearComBuf( pComBuf );
			return( iGrc );
		}
		iReadParamNumber++;
	}
	if( CB_GetDataSizeComBuf( pComBuf ) > 0 )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_CONFIG_TOO_BIG );
	}

	if( ( iGrc = cc_SetConnRecord( iInstance - 1 ) ) == CI_GRC_SUCCESS )
	{
		if( !cc_sLeAccess[ iInstance - 1 ].psConnDisable->fConnDisable )
		{
			cc_s.bEnabledConns[ iInstance - 1 ] = CC_ENABLE_CONN_STATUS_OK;
			cc_s.sOpenError[ iInstance - 1 ].bCCStatus = CC_CONN_STS_REQ_WAIT;
		}
		else
		{
			cc_s.bEnabledConns[ iInstance - 1 ] = CC_ENABLE_CONN_STATUS_CLOSE;
			cc_s.sOpenError[ iInstance - 1 ].bCCStatus = CC_CONN_STS_CLOSE_STOP;
		}
		cc_fEditConnRecord[ iInstance - 1 ] = TRUE;
		CB_ClearComBuf( pComBuf );
	}
	else
	{
		if( iGrc == CI_GRC_NO_RESOURCE )
		{
			if( ( pComBufNew = CB_TradeForBiggerClear( pComBuf, sizeof( CI_GoodReplyHeaderType ) + DL_PACKET_HEADER_SIZE + sizeof( UINT16 ) ) ) == NULL )
			{
				return( CI_GRC_NO_RESOURCE );
			}
			pTrrbl->pComBuf = pComBufNew;
			*piExStatus = CC_ERC_NORES_MEMORY;
		}
		else
		{
			CB_ClearComBuf( pComBuf );
		}
	}
	return( iGrc );
}

/*---------------------------------------------------------------------------
** cc_OpenConnectClass()
**---------------------------------------------------------------------------
*/
UINT16	cc_OpenConnectClass( CD_PacketTrrblType *pTrrbl )
{
	CB_ComBufType	*pComBuf;
	CI_IoiType		*pIOI;
	UINT16			i;

	pComBuf = pTrrbl->pComBuf;
	pIOI	= CB_GetDataPtrComBuf( pComBuf );
	if( pIOI->bIoiSize != 0 )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_PATH );
	}
	if( ( cc_s.sDlReqSave.psTrrbl != NULL ) || ( cc_s.sClReqSave.psTrrbl != NULL ) )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_OBJ_MODE );
	}
	for( i = 0 ; i < CC_MAX_INSTANCES ; i++ )
	{
		cc_s.bEnabledConns[ i ] = CC_ENABLE_CONN_STATUS_OK;
		cc_sLeAccess[ i ].psConnDisable->fConnDisable = FALSE;

		if( cc_s.sOpenError[ i ].bCCStatus == CC_CONN_STS_CLOSE_STOP )
		{
			cc_s.sOpenError[ i ].bCCStatus = CC_CONN_STS_REQ_WAIT;
		}
	}
	cc_OpenConnections();
	CB_ClearComBuf( pComBuf );
	return( CI_GRC_SUCCESS );
}

/*---------------------------------------------------------------------------
** cc_OpenConnectInstance()
**---------------------------------------------------------------------------
*/
UINT16	cc_OpenConnectInstance( CD_PacketTrrblType *pTrrbl, UINT16 iInstance )
{
	cc_LeRecordAccessType	*psLeAccess;
	CB_ComBufType			*pComBuf;
	CI_IoiType				*pIOI;

	pComBuf = pTrrbl->pComBuf;
	pIOI	= CB_GetDataPtrComBuf( pComBuf );
	if( pIOI->bIoiSize != 0 )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_PATH );
	}
	if( ( cc_s.sDlReqSave.psTrrbl != NULL )||( cc_s.sClReqSave.psTrrbl != NULL ) )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_OBJ_MODE );
	}
	if( ( iInstance > CC_MAX_INSTANCES )||( cc_s.apsLeRecordData[ iInstance - 1 ] == NULL ) )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_CLASS_INSTANCE );
	}

	iInstance--;
	cc_s.bEnabledConns[ iInstance ] = CC_ENABLE_CONN_STATUS_OK;
	cc_sLeAccess[ iInstance ].psConnDisable->fConnDisable = FALSE;

	if( cc_s.sOpenError[ iInstance ].bCCStatus == CC_CONN_STS_CLOSE_STOP )
	{
		cc_s.sOpenError[ iInstance ].bCCStatus = CC_CONN_STS_REQ_WAIT;
	}
	if( cc_s.eState != CC_IDLE )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_SUCCESS );
	}
#ifdef CD_SM_OBJECTS
	if( ( cc_NetModeSave != SM_CD_NM_ON_LINE )||( cc_s.fImAliveWait ) )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_SUCCESS );
	}
	if( SM_CD_CheckDefaultNetParams() == MATCH_DEFAULT )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_SUCCESS );
	}
	if( !SM_CD_CheckSmaxNetParams() )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_SUCCESS );
	}
#endif
#ifdef CD_EN_OBJECTS
	if( EN_eEnState != EN_STATE_ONLINE )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_SUCCESS );
	}
#endif
	if( cc_s.apsLeRecordData[ iInstance ] != NULL )
	{
		psLeAccess = &cc_sLeAccess[ iInstance ];
		if( ( ( UC_iTOiLe( psLeAccess->psLeConnFlags->iLeFlags ) & CC_CF_TYPE_MASK ) == CC_CF_TYPE_ORIGINATOR ) &&
			( psLeAccess->psLeConnParams != NULL ) &&
			( psLeAccess->psLeConnPath	 != NULL ) &&
			( psLeAccess->psLeImpDetails != NULL ) )
		{
			if( !( *( psLeAccess->piState ) & ( CC_PS_OPENING | CC_PS_CLOSING ) ) )
			{
				if( *( psLeAccess->piState ) & CC_PS_CLOSED )
				{
					if( cc_s.iUcmmReqIndex < CC_MAX_FWD_REQUEST )
					{
						cc_s.iUcmmReqIndex++;
						cc_IssueOpenRequest( psLeAccess, iInstance );
					}
				}
			}
		}
	}
	CB_ClearComBuf( pComBuf );
	return( CI_GRC_SUCCESS );
}

/*---------------------------------------------------------------------------
** cc_CloseConnectClass()
**---------------------------------------------------------------------------
*/
UINT16	cc_CloseConnectClass( CD_PacketTrrblType *pTrrbl, BOOL8 fForwardClose )
{
	CB_ComBufType			*pComBuf;
	CI_IoiType				*pIOI;
	UINT16					i;

	pComBuf = pTrrbl->pComBuf;
	pIOI	= CB_GetDataPtrComBuf( pComBuf );
	if( pIOI->bIoiSize != 0 )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_PATH );
	}
	if( ( cc_s.sDlReqSave.psTrrbl != NULL )||( cc_s.sClReqSave.psTrrbl != NULL ) )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_OBJ_MODE );
	}
	for( i = 0 ; i < CC_MAX_INSTANCES ; i++ )
	{
		if( ( cc_s.sOpenError[ i ].bCCStatus == CC_CONN_STS_REQ_WAIT )
	 	 || ( cc_s.sOpenError[ i ].bGenStatus != CI_GRC_SUCCESS ) )
		{
			cc_s.sOpenError[ i ].bCCStatus = CC_CONN_STS_CLOSE_STOP;
		}
		cc_sLeAccess[ i ].psConnDisable->fConnDisable = TRUE;
	}
	for( i = 0 ; i < CC_MAX_INSTANCES ; i++ )
	{
		if( !cc_CloseSubProc( i, fForwardClose ) )
		{
			cc_s.fInternalEnabledConns		= FALSE;
			cc_s.sClReqSave.psTrrbl 		= pTrrbl;
			cc_s.sClReqSave.pComBuf 		= pComBuf;
			cc_s.sClReqSave.iInstance		= 0;
			cc_s.sClReqSave.fForwardClose	= fForwardClose;
			return( CI_GRC_STILL_PROCESSING );
		}
	}
	CB_ClearComBuf( pComBuf );
	return( CI_GRC_SUCCESS );
}

/*---------------------------------------------------------------------------
** cc_CloseConnectInstance()
**---------------------------------------------------------------------------
*/
UINT16	cc_CloseConnectInstance( CD_PacketTrrblType *pTrrbl, UINT16 iInstance, BOOL8 fForwardClose )
{
	CB_ComBufType	*pComBuf;
	CI_IoiType		*pIOI;

	pComBuf = pTrrbl->pComBuf;
	pIOI	= CB_GetDataPtrComBuf( pComBuf );
	if( pIOI->bIoiSize != 0 )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_PATH );
	}
	if( ( cc_s.sDlReqSave.psTrrbl != NULL )||( cc_s.sClReqSave.psTrrbl != NULL ) )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_OBJ_MODE );
	}
	if( ( iInstance > CC_MAX_INSTANCES )||( cc_s.apsLeRecordData[ iInstance - 1 ] == NULL ) )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_CLASS_INSTANCE );
	}

	if( ( cc_s.sOpenError[ iInstance - 1 ].bCCStatus == CC_CONN_STS_REQ_WAIT )
 	 || ( cc_s.sOpenError[ iInstance - 1 ].bGenStatus != CI_GRC_SUCCESS ) )
	{
		cc_s.sOpenError[ iInstance - 1 ].bCCStatus = CC_CONN_STS_CLOSE_STOP;
	}
	cc_sLeAccess[ iInstance - 1 ].psConnDisable->fConnDisable = TRUE;

	if( !cc_CloseSubProc( ( iInstance - 1 ), fForwardClose ) )
	{
		cc_s.fInternalEnabledConns		= FALSE;
		cc_s.sClReqSave.psTrrbl 		= pTrrbl;
		cc_s.sClReqSave.pComBuf 		= pComBuf;
		cc_s.sClReqSave.iInstance		= iInstance;
		cc_s.sClReqSave.fForwardClose	= fForwardClose;
		return( CI_GRC_STILL_PROCESSING );
	}
	CB_ClearComBuf( pComBuf );
	return( CI_GRC_SUCCESS );
}

/*---------------------------------------------------------------------------
** cc_GetStatusClass()
**---------------------------------------------------------------------------
*/
UINT16	cc_GetStatusClass( CD_PacketTrrblType *pTrrbl )
{
	CB_ComBufType				*pComBuf;
	CB_ComBufType				*pComBufNew;
	CI_IoiType					*pIOI;
	UINT16						iReqSize;
	UINT16						iSetCount;
	UINT32						lIndex;
	UINT16						iSetSize;
	BOOL8						fEnd;
	CC_GetStatusHeaderType		*pStatusHeader;
	CC_GetStatusInstanceType	*pStatusInstance;

	pComBuf = pTrrbl->pComBuf;
	pIOI	= CB_GetDataPtrComBuf( pComBuf );
	if( pIOI->bIoiSize != 0 )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_PATH );
	}
	CB_ShrinkComBuf( pComBuf, CI_IoiSize( pIOI ) );
	iReqSize = CB_GetDataSizeComBuf( pComBuf );
	if( iReqSize < sizeof( UINT32 ) )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_CONFIG_TOO_SMALL );
	}
	if( iReqSize > sizeof( UINT32 ) )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_CONFIG_TOO_BIG );
	}
	if( cc_s.sDlReqSave.psTrrbl != NULL )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_OBJ_MODE );
	}
	pStatusHeader	= (CC_GetStatusHeaderType *)&cc_StatusListBuffer[ 0 ];
	pStatusInstance = (CC_GetStatusInstanceType *)&cc_StatusListBuffer[ sizeof( CC_GetStatusHeaderType ) >> 1 ];
	lIndex = ( UINT32 )UC_bTOlSwap( (UINT8 *)CB_GetDataPtrComBuf( pComBuf ) );
	if( lIndex > CC_MAX_INSTANCES )
	{
		iSetCount = 0;
		fEnd = TRUE;
	}
	else
	{
		iSetCount = 0;
		lIndex = ( lIndex > 0 ) ? lIndex - 1 : 0;
		while( 1 )
		{
			if( cc_s.apsLeRecordData[ lIndex ] != NULL )
			{
				UC_lTObSwap( &pStatusInstance->lLeInstanceNumber[ 0 ], lIndex + 1 );
				pStatusInstance->sStatus.bPad = 0;
				switch( cc_s.sOpenError[ lIndex ].bCCStatus )
				{
					case CC_CONN_STS_CLOSE_STOP:
						pStatusInstance->sStatus.bStatus			= CC_GRC_EXTENDED;
						pStatusInstance->sStatus.iLeExtendedStatus	= UC_iTOiLe( CC_ERC_CONN_CLOSED_STOPED );
						break;
					case CC_CONN_STS_REQ_WAIT:
						pStatusInstance->sStatus.bStatus			= CC_GRC_EXTENDED;
						pStatusInstance->sStatus.iLeExtendedStatus	= UC_iTOiLe( CC_ERC_CONN_OPEN_PEND );
						break;
					case CC_CONN_STS_REQ_COMPLETE:
						pStatusInstance->sStatus.bStatus			= cc_s.sOpenError[ lIndex ].bGenStatus;
						pStatusInstance->sStatus.iLeExtendedStatus	= UC_iTOiLe( cc_s.sOpenError[ lIndex ].iExtStatus );
						break;
				};
				pStatusInstance++;
				iSetCount++;
				if( iSetCount >= cc_s.iInstances )
				{
					fEnd = TRUE;
					break;
				}
				if( iSetCount >= CC_MAX_GET_STATUS_COUNT )
				{
					fEnd = TRUE;
					lIndex++;
					for( ; lIndex < CC_MAX_INSTANCES ; lIndex++ )
					{
						if( cc_s.apsLeRecordData[ lIndex ] != NULL )
						{
							fEnd = FALSE;
							break;
						}
					}
					break;
				}
			}
			lIndex++;
			if( lIndex >= CC_MAX_INSTANCES )
			{
				fEnd = TRUE;
				break;
			}
		}
	}
	pStatusHeader->iLeIndicator = ( fEnd ) ? UC_iTOiLe( 1 ) : 0;
	pStatusHeader->iLeNumStatus = UC_iTOiLe( iSetCount );
	iSetSize = sizeof( CC_GetStatusHeaderType ) + ( sizeof( CC_GetStatusInstanceType ) * iSetCount );
	if( ( pComBufNew = CB_TradeForBiggerClear( pComBuf, sizeof( CI_GoodReplyHeaderType ) + DL_PACKET_HEADER_SIZE + iSetSize ) ) == NULL )
	{
		return( CI_GRC_NO_RESOURCE );
	}
	pTrrbl->pComBuf = pComBufNew;
	CB_PrependComBuf( pComBufNew, (UINT8 *)&cc_StatusListBuffer[ 0 ], iSetSize );
	return( CI_GRC_SUCCESS );
}

/*---------------------------------------------------------------------------
** cc_EditTimeOut()
**---------------------------------------------------------------------------
*/
void	cc_EditTimeOut( void )
{
	UINT16 i;

	/*
	** Verify that we're in edit mode.
	*/
	if( cc_s.eState != CC_EDITING )
	{
		return;
	}
	for( i = 0 ; i < CC_MAX_INSTANCES ; i++ )
	{
		if( cc_fEditConnRecord[ i ] )
		{
			cc_RestoreSubProc( i );
			cc_fEditConnRecord[ i ] = FALSE;
		}
	}
	cc_UpdateMaxInstanceNo();
	cc_UpdateNumOfInstance();
	cc_s.eState = CC_IDLE;
	/*
	** Table Update Indication
	*/
	cc_TblUpdateIndicate();
	/*
	** Open connections per the edits just made.
	*/
	cc_OpenConnections();
}

/*---------------------------------------------------------------------------
** cc_OpenConnections()
**---------------------------------------------------------------------------
*/
void	cc_OpenConnections( void )
{
	UINT16					iCheckCount;
	UINT16					i;
	UINT16 					iIndex;
	cc_LeRecordAccessType	*psLeAccess;

	if( cc_s.eState != CC_IDLE )
	{
		return;
	}
	if( !cc_s.fInternalEnabledConns )
	{
		GS_RestartBitMsgTimer( cc_s.xOpenTimer );
		return;
	}
#ifdef CD_SM_OBJECTS
	if( ( cc_NetModeSave != SM_CD_NM_ON_LINE ) || ( cc_s.fImAliveWait ) )
	{
		GS_RestartBitMsgTimer( cc_s.xOpenTimer );
		return;
	}
	if( SM_CD_CheckDefaultNetParams() == MATCH_DEFAULT )
	{
		GS_RestartBitMsgTimer( cc_s.xOpenTimer );
		return;
	}
	if( !SM_CD_CheckSmaxNetParams() )
	{
		GS_RestartBitMsgTimer( cc_s.xOpenTimer );
		return;
	}
#endif
#ifdef CD_EN_OBJECTS
	if( EN_eEnState != EN_STATE_ONLINE )
	{
		GS_RestartBitMsgTimer( cc_s.xOpenTimer );
		return;
	}
#endif
	iCheckCount	= ( cc_s.iInstances < CC_MAX_FWD_REQUEST ) ? cc_s.iInstances : CC_MAX_FWD_REQUEST;
	for( i = 0 ; i < iCheckCount ; i++ )
	{
		if( cc_s.iUcmmReqIndex >= CC_MAX_FWD_REQUEST )
		{
			break;
		}
		if( !cc_ReadCurrentIndex( &iIndex ) )
		{
			continue;
		}
		if( cc_s.apsLeRecordData[ iIndex ] != NULL )
		{
			psLeAccess = &cc_sLeAccess[ iIndex ];
			if( ( ( UC_iTOiLe( psLeAccess->psLeConnFlags->iLeFlags ) & CC_CF_TYPE_MASK ) == CC_CF_TYPE_TARGET ) ||
				( psLeAccess->psLeConnParams == NULL ) ||
				( psLeAccess->psLeConnPath	 == NULL ) ||
				( psLeAccess->psLeImpDetails == NULL ) )
			{
			}
			else
			{
				if( !( *( psLeAccess->piState ) & ( CC_PS_OPENING | CC_PS_CLOSING ) ) )
				{
					if( ( *( psLeAccess->piState ) & CC_PS_CLOSED ) && ( cc_s.bEnabledConns[ iIndex ] == CC_ENABLE_CONN_STATUS_OK ) )
					{
						cc_s.iUcmmReqIndex++;
						cc_FwdReqTbl.sFwdReqIndex[ ( cc_FwdReqTbl.iCurrentTbl == 0 ) ? cc_FwdReqTbl.iMaxTbl - 1 : cc_FwdReqTbl.iCurrentTbl - 1 ].iState |= CC_FWD_OPEN_REQUESTING;
						cc_IssueOpenRequest( psLeAccess, iIndex );
					}
					else if( ( *( psLeAccess->piState ) & CC_PS_OPENED ) && ( cc_s.bEnabledConns[ iIndex ] != CC_ENABLE_CONN_STATUS_OK ) )
					{
						cc_s.iUcmmReqIndex++;
						cc_IssueCloseRequest( psLeAccess, iIndex );
					}
				}
			}
		}
	}
	if( cc_FwdReqTbl.iReqNum >= cc_s.iInstances )
	{
		for( i = 0; i < cc_FwdReqTbl.iMaxTbl; i++ )
		{
			cc_FwdReqTbl.sFwdReqIndex[ i ].iState &= ~CC_FWD_OPEN_TIMEOUT;
		}
		cc_FwdReqTbl.iReqNum = 0;
	}
	GS_RestartBitMsgTimer( cc_s.xOpenTimer );
}

/*---------------------------------------------------------------------------
** cc_TargetRespCheck()
**---------------------------------------------------------------------------
*/
void	cc_TargetRespCheck( void )
{
	UINT16	i;
	UINT16	iTrgErrCount;

	if( cc_s.eState == CC_IDLE )
	{
		for( i = 0 ; i < 10 ; i++ )
		{
			iTrgErrCount = cc_s.aiTrgErrCount[ cc_s.iTrgRespIndex ];
			if( ( iTrgErrCount != 0 ) && ( iTrgErrCount != 0xFFFF ) )
			{
				iTrgErrCount++;
			}
			cc_s.aiTrgErrCount[ cc_s.iTrgRespIndex ] = iTrgErrCount;
			cc_s.iTrgRespIndex++;
			if( cc_s.iTrgRespIndex >= CC_MAX_INSTANCES )
			{
				cc_s.iTrgRespIndex = 0;
			}
		}
	}
	GS_RestartBitMsgTimer( cc_s.xTrgTimer );
}

/*---------------------------------------------------------------------------
** cc_RetryOpenErrorConnection()
**---------------------------------------------------------------------------
*/
void	cc_RetryOpenErrorConnection( void )
{
	UINT16	i;

	for( i = 0; i < cc_FwdReqTbl.iMaxTbl; i++ )
	{
		cc_FwdReqTbl.sFwdReqIndex[ i ].iState &= ~CC_FWD_OPEN_ERROR_WAIT;
	}
	GS_RestartBitMsgTimer( cc_s.xErrorWaitTimer );
}

/*---------------------------------------------------------------------------
** cc_TblUpdateIndicate()
**---------------------------------------------------------------------------
*/
void	cc_TblUpdateIndicate( void )
{
	UINT16					i, j;
	UINT16					iC1Count;
#ifdef	NA_USE_C3_INDICATE
	UINT16					iC3Count;
#endif
	cc_LeRecordAccessType	*psLeAccess;
	ST_OrgConParamType		*pC1Param;

	i			= 0;
	j			= 0;
	iC1Count	= 0;
#ifdef	NA_USE_C3_INDICATE
	iC3Count	= 0;
#endif
	pC1Param	= &cc_s.sC1TblUpdateInd.sParam[ 0 ];
	while( i < cc_s.iInstances )
	{
		if( cc_s.apsLeRecordData[ j ] != NULL )
		{
			psLeAccess = &cc_sLeAccess[ j ];
			if( ( ( UC_iTOiLe( psLeAccess->psLeConnFlags->iLeFlags ) & CC_CF_TYPE_MASK ) == CC_CF_TYPE_TARGET ) ||
				( psLeAccess->psLeConnParams == NULL ) ||
				( psLeAccess->psLeConnPath	 == NULL ) ||
				( psLeAccess->psLeImpDetails == NULL ) )
			{
			}
			else
			{
				if( ( psLeAccess->psLeConnParams->bClassTrigger & CC_TCT_CLASS_MASK ) == CC_TCT_CLASS_1 )
				{
					pC1Param->iInstanceId			= j + 1;
					pC1Param->sStsPort.bStsEnable	= ( psLeAccess->psLeImpDetails->bStsEnable == 0 ) ? 0 : 1;
					pC1Param->sStsPort.bPortNum 	= psLeAccess->psLeImpDetails->bPortNum & 0x0f;
					pC1Param->bUserNum				= psLeAccess->psLeImpDetails->bUserNum;
					pC1Param++;
					iC1Count++;
				}
#ifdef	NA_USE_C3_INDICATE
				else
				{
					cc_s.sC3TblUpdateInd.iInstanceId[ iC3Count++ ] = j + 1;
				}
#endif
			}
			i++;
		}
		j++;
	}
	cc_s.sC1TblUpdateInd.sHeader.iParamNum = iC1Count;
	NA_CmOrgRegistConTblIndiNonWait( (ST_CmOrgRegistConTblType *)&cc_s.sC1TblUpdateInd.sHeader );
#ifdef	NA_USE_C3_INDICATE
	cc_s.sC3TblUpdateInd.sHeader.iParamNum = iC3Count;
	NA_CmGenRegistConTblIndiNonWait( (ST_CmGenRegistConTblType *)&cc_s.sC3TblUpdateInd.sHeader );
#endif
}

/*---------------------------------------------------------------------------
** cc_ParseAttr()
**---------------------------------------------------------------------------
*/
UINT16	cc_ParseAttr( CB_ComBufType *pComBuf, UINT16 iAttribute )
{
	cc_AttrParseType  *psParse;

	/*
	** Get a convenience pointer to the parsing structure.
	*/
	psParse = &(cc_s.asAttrParse[ iAttribute - 1 ]);
	/*
	** Determine the size of the variable length portion of the attribute.
	*/
	switch( psParse->iSizeLength )
	{
		case 1:
			psParse->iSize = *( (UINT8*)CB_GetDataPtrComBuf( pComBuf ) + psParse->iSizeOffset );
			break;

		case 2:
			psParse->iSize = *( (UINT16*)( (UINT8*)CB_GetDataPtrComBuf( pComBuf ) + psParse->iSizeOffset ) );
			psParse->iSize = UC_iTOiLe( psParse->iSize );
			break;

		default:
			psParse->iSize = 0;
			break;
	}
	/*
	** Adjust for the size units & add in the fixed length portion.
	*/
	psParse->iSize = ( psParse->iSize * psParse->iSizeMultiplier ) + psParse->iSizeFixed;

	if( ( iAttribute == CC_IA_MODULE_CONFIG1 ) || ( iAttribute == CC_IA_IMP_DEFINED ) || ( iAttribute == CC_IA_MODULE_CONFIG2 ) )
	{
		if( psParse->iSize & 0x0001 )
		{
			psParse->iSize += 0x0001;
		}
	}
	/*
	** One last check if the packet contains sufficient data.
	*/
	if( CB_GetDataSizeComBuf( pComBuf ) < psParse->iSize )
	{
		return( CI_GRC_CONFIG_TOO_SMALL );
	}
	/*
	** Save a pointer into the combuf to the start of the attribute data.
	** Adjust the combuf to "remove" the data. (We'll copy it into the
	** final working/non-volatile format record directly from the
	** combuf at a later time.)
	*/
	psParse->psData = CB_GetDataPtrComBuf( pComBuf );
	switch( iAttribute )
	{
		case CC_IA_CONN_FLAGS:
			if( ( *(UINT16 *)psParse->psData & CC_CF_STYLE_MASK ) > CC_CF_STYLE_HEART_BEAT )
			{
				return( CI_GRC_BAD_DATA );
			}
			break;

		case CC_IA_CONNECTION_DISABLE:
			if( *(UINT8 *)psParse->psData & 0xFE )
			{
				return( CI_GRC_BAD_DATA );
			}
			break;

		case CC_IA_SAFETY_PARAMS:
		case CC_IA_CONFIG_INSTANCE:
		case CC_IA_ID_ALLOCATION:
			/* Ignore Safety Attributes */
			CB_ShrinkComBuf( pComBuf, psParse->iSize );
			psParse->iSize = 0;
			return( CI_GRC_SUCCESS );

		default:
			break;
	}
	CB_ShrinkComBuf( pComBuf, psParse->iSize );
	return( CI_GRC_SUCCESS );
}

/*---------------------------------------------------------------------------
** cc_ProcessCloseReply()
**---------------------------------------------------------------------------
*/
void	cc_ProcessCloseReply( CM_OriginateTrrblType *pTrrbl )
{
	UINT16					iIndex;
	cc_LeRecordAccessType	*psLeAccess;

	iIndex = (UINT16)( pTrrbl->xUserHandle );
	if( cc_s.apsLeRecordData[ iIndex ] != NULL )
	{
		psLeAccess = &cc_sLeAccess[ iIndex ];
		cc_s.aiTrgErrCount[ iIndex ] = 0;
		if( *( psLeAccess->piState ) & CC_PS_CLOSING )
		{
			cc_s.iUcmmReqIndex--;
		}
		*( psLeAccess->piState ) &= ~( CC_PS_CLOSING | CC_PS_OPENED );
		*( psLeAccess->piState ) |= CC_PS_CLOSED;
		if( cc_s.bEnabledConns[ iIndex ] == CC_ENABLE_CONN_STATUS_OK )
		{
			if( pTrrbl->eStatus == CM_CLASS1_DISABLE )
			{
				cc_s.sOpenError[ iIndex ].bCCStatus = CC_CONN_STS_CLOSE_STOP;
			}
			else
			{
				cc_s.sOpenError[ iIndex ].bCCStatus  = CC_CONN_STS_REQ_COMPLETE;
				cc_s.sOpenError[ iIndex ].bGenStatus = pTrrbl->bGenStatus;
				cc_s.sOpenError[ iIndex ].iExtStatus = pTrrbl->iExtStatus;
			}
		}
		else
		{
			cc_s.sOpenError[ iIndex ].bCCStatus = CC_CONN_STS_CLOSE_STOP;
		}
	}
	GS_DeleteTrrbl( pTrrbl );
	if( cc_s.sClReqSave.psTrrbl != NULL )
	{
		cc_CloseConnRecordRet();
	}
	if( cc_s.sDlReqSave.psTrrbl != NULL )
	{
		cc_DeleteConnRecordRet();
	}
	cc_OpenConnections();
}

/*---------------------------------------------------------------------------
** cc_ProcessOpenReply()
**---------------------------------------------------------------------------
*/
void	cc_ProcessOpenReply( CM_OriginateTrrblType *pTrrbl )
{
	UINT16					iIndex;
	UINT16					i;
	cc_LeRecordAccessType	*psLeAccess;

	iIndex = (UINT16)( pTrrbl->xUserHandle );
	if( pTrrbl->eStatus == NA_SUCCESS )
	{
		if( cc_s.apsLeRecordData[ iIndex ] != NULL )
		{
			psLeAccess = &cc_sLeAccess[ iIndex ];
			cc_s.sOpenError[ iIndex ].bCCStatus 	= CC_CONN_STS_REQ_COMPLETE;
			cc_s.sOpenError[ iIndex ].bGenStatus	= 0x00;
			cc_s.sOpenError[ iIndex ].iExtStatus	= 0x0000;
			*( psLeAccess->piRecordId )	= pTrrbl->iRecordId;
			*( psLeAccess->piState )	&= ~( CC_PS_OPENING | CC_PS_CLOSED );
			*( psLeAccess->piState )	|= CC_PS_OPENED;
			cc_s.aiTrgErrCount[ iIndex ] = 0;

			for( i = 0; i < cc_FwdReqTbl.iMaxTbl; i++ )
			{
				if( cc_FwdReqTbl.sFwdReqIndex[ i ].lMacId == pTrrbl->lMacId )
				{
					cc_FwdReqTbl.sFwdReqIndex[ i ].iState &= ~CC_FWD_OPEN_REQUESTING;
					break;
				}
			}
			cc_s.iUcmmReqIndex--;
			cc_OpenConnections();
		}
	}
	else
	{
		if( cc_s.apsLeRecordData[ iIndex ] != NULL )
		{
			psLeAccess = &cc_sLeAccess[ iIndex ];
			if( cc_s.bEnabledConns[ iIndex ] == CC_ENABLE_CONN_STATUS_OK )
			{
				if( pTrrbl->eStatus == CM_CLASS1_DISABLE )
				{
					cc_s.sOpenError[ iIndex ].bCCStatus 	= CC_CONN_STS_CLOSE_STOP;
				}
				else
				{
					cc_s.sOpenError[ iIndex ].bCCStatus 	= CC_CONN_STS_REQ_COMPLETE;
					cc_s.sOpenError[ iIndex ].bGenStatus	= pTrrbl->bGenStatus;
					cc_s.sOpenError[ iIndex ].iExtStatus	= pTrrbl->iExtStatus;
				}
			}
			else
			{
				cc_s.sOpenError[ iIndex ].bCCStatus = CC_CONN_STS_CLOSE_STOP;
			}
			if( pTrrbl->fOpenError )
			{
				if( !cc_s.aiTrgErrCount[ iIndex ] )
				{
					cc_s.aiTrgErrCount[ iIndex ] = 1;
				}
			}
			else
			{
				cc_s.aiTrgErrCount[ iIndex ] = 0;
			}
			*( psLeAccess->piState ) &= ~( CC_PS_OPENING );
			for( i = 0; i < cc_FwdReqTbl.iMaxTbl; i++ )
			{
				if( cc_FwdReqTbl.sFwdReqIndex[ i ].lMacId == pTrrbl->lMacId )
				{
					if( pTrrbl->iExtStatus == CM_ERC_UCSEND_TIMED_OUT )
					{
						cc_FwdReqTbl.sFwdReqIndex[ i ].iState = CC_FWD_OPEN_TIMEOUT;
					}
					else if( pTrrbl->eStatus != CM_CLASS1_DISABLE )
					{
						cc_FwdReqTbl.sFwdReqIndex[ i ].iState = CC_FWD_OPEN_ERROR_WAIT;
					}
					else
					{
						cc_FwdReqTbl.sFwdReqIndex[ i ].iState = CC_FWD_OPEN_IDLE;
					}
					break;
				}
			}
			cc_s.iUcmmReqIndex--;
		}
	}
	GS_DeleteTrrbl( pTrrbl );
	if( cc_s.sClReqSave.psTrrbl != NULL )
	{
		cc_CloseConnRecordRet();
	}
	if( cc_s.sDlReqSave.psTrrbl != NULL )
	{
		cc_DeleteConnRecordRet();
	}
}

/*---------------------------------------------------------------------------
** cc_RecAlloc()
**---------------------------------------------------------------------------
*/
UINT8	*cc_RecAlloc( UINT16 iReqSize )
{
	UINT32	lAllocSize;
	UINT8	*pbRet;

	lAllocSize = (UINT32)( ( iReqSize + 3 ) & 0xfffc );
	if( ( CC_REC_BUFFER_SIZE - cc_sRecBuff.lTotalSize ) < lAllocSize )
	{
		return( (UINT8 *)NULL );
	}
	pbRet = &cc_sRecBuff.abRec[ cc_sRecBuff.lTotalSize ];
	cc_sRecBuff.lTotalSize += lAllocSize;
	return( pbRet );
}

/*---------------------------------------------------------------------------
** cc_ProcessRequests()
**---------------------------------------------------------------------------
*/
void	cc_ProcessRequests( CD_PacketTrrblType *pTrrbl )
{
	CI_IoiType	*pIOI;
	UINT8		bService;
	UINT16		iGrc;
	UINT16		iExStatus;

	if( cc_s.eState == CC_EDITING )
	{
		GS_RestartBitMsgTimer( cc_s.xWdtTimer );
	}
	/*
	** A received packet with a class or instance service
	** or attribute request. Pull out the combuf pointer and service
	** code if we need to return the packet later.
	*/
	pIOI		= CB_GetDataPtrComBuf( pTrrbl->pComBuf );
	bService	= pIOI->bService;
	iExStatus	= 0;
	/*
	** Class attributes
	*/
	if( pTrrbl->iInstance == 0 )
	{
		switch( bService )
		{
			case CI_SC_CREATE:
				iGrc = cc_CreateAllInstance( pTrrbl, &iExStatus );
				break;

			case CI_SC_DELETE:
				iGrc = cc_DeleteAllInstance( pTrrbl );
				break;

			case CI_SC_GET_ATTR_ALL:
				iGrc = cc_GetAttributeAllClass( pTrrbl );
				break;

			case CI_SC_SET_ATTR_SINGLE:
				iGrc = cc_SetAttributeSingleClass( pTrrbl );
				break;

			case CI_SC_RESTORE:
				iGrc = cc_RestoreAllInstance( pTrrbl );
				break;

			case CC_SC_AUDIT_CHANGES:
				iGrc = cc_AuditChanges( pTrrbl );
				break;

			case CC_SC_CHANGE_COMPLETE:
				iGrc = cc_ChangeComplete( pTrrbl );
				break;

			case CC_SC_CHANGE_START:
				iGrc = cc_ChangeStart( pTrrbl );
				break;

			case CC_SC_KICK_TIMER:
				iGrc = cc_KickTimer( pTrrbl );
				break;

			case CC_SC_OPEN_CONNECTION:
				iGrc = cc_OpenConnectClass( pTrrbl );
				break;

			case CC_SC_CLOSE_CONNECTION:
				iGrc = cc_CloseConnectClass( pTrrbl, TRUE );
				break;

			case CC_SC_STOP_CONNECTION:
				iGrc = cc_CloseConnectClass( pTrrbl, FALSE );
				break;

			case CC_SC_GET_STATUS:
				iGrc = cc_GetStatusClass( pTrrbl );
				break;

			default:
				iGrc = CI_GRC_BAD_SERVICE;
				CB_ClearComBuf( pTrrbl->pComBuf );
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
			case CI_SC_GET_ATTR_ALL:
				iGrc = cc_GetAttributeAllInstance( pTrrbl, pTrrbl->iInstance );
				break;

			case CI_SC_GET_ATTR_SINGLE:
				iGrc = cc_GetAttributeSingleInstance( pTrrbl, pTrrbl->iInstance );
				break;

			case CI_SC_SET_ATTR_ALL:
				iGrc = cc_SetAttributeAllInstance( pTrrbl, pTrrbl->iInstance, &iExStatus );
				break;

			case CI_SC_DELETE:
				iGrc = cc_DeleteInstance( pTrrbl, pTrrbl->iInstance );
				break;

			case CI_SC_RESTORE:
				iGrc = cc_RestoreInstance( pTrrbl, pTrrbl->iInstance );
				break;

			case CC_SC_OPEN_CONNECTION:
				iGrc = cc_OpenConnectInstance( pTrrbl, pTrrbl->iInstance );
				break;

			case CC_SC_CLOSE_CONNECTION:
				iGrc = cc_CloseConnectInstance( pTrrbl, pTrrbl->iInstance, TRUE );
				break;

			case CC_SC_STOP_CONNECTION:
				iGrc = cc_CloseConnectInstance( pTrrbl, pTrrbl->iInstance, FALSE );
				break;

			default:
				iGrc = CI_GRC_BAD_SERVICE;
				CB_ClearComBuf( pTrrbl->pComBuf );
				break;
		}
	}
	if( iGrc != CI_GRC_STILL_PROCESSING )
	{
		CI_PrependReplyHeaderExt( pTrrbl->pComBuf, bService, (UINT8)iGrc, iExStatus );
		GS_ReturnTrrbl( pTrrbl );
	}
}

#ifdef	CS_USE_SERVICE
/*---------------------------------------------------------------------------
** cs_EditTimeOut()
**---------------------------------------------------------------------------
*/
void	cs_EditTimeOut( void )
{
	cs_s.fChangeInProgress	= FALSE;
	cs_s.iInstances 		= 0;
}

/*---------------------------------------------------------------------------
** cs_GetAttributeClass()
**---------------------------------------------------------------------------
*/
UINT16	cs_GetAttributeClass( CD_PacketTrrblType *pTrrbl )
{
	CB_ComBufType			*pComBuf;
	CB_ComBufType			*pComBufNew;
	CI_IoiType				*pIOI;
	CS_LeClassAttributeType *psLeAttr;

	pComBuf = pTrrbl->pComBuf;
	pIOI	= CB_GetDataPtrComBuf( pComBuf );
	if( pIOI->bIoiSize != 0 )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_PATH );
	}
	/*
	** Class attributes.
	** Make sure there is enough room for the reply in the combuf.
	*/
	if( ( pComBufNew = CB_TradeForBiggerClear( pComBuf, sizeof( CI_GoodReplyHeaderType ) + DL_PACKET_HEADER_SIZE + sizeof( CS_LeClassAttributeType ) ) ) == NULL )
	{
		return( CI_GRC_NO_RESOURCE );
	}
	pTrrbl->pComBuf = pComBufNew;
	/*
	** Fill in the class data. Header will be added by the guy who called us.
	*/
	CB_ExpandComBuf( pComBufNew, sizeof( CS_LeClassAttributeType ) );
	psLeAttr = (CS_LeClassAttributeType *)CB_GetDataPtrComBuf( pComBufNew );
	psLeAttr->iLeRevision = UC_iTOiLe( CS_REVISION );
	UC_lTObSwap( &psLeAttr->lLeMaxInstance[ 0 ], CS_MAX_INSTANCES );
	UC_lTObSwap( &psLeAttr->lLeNumInstances[ 0 ], cs_s.fChangeInProgress ? 1 : 0 );
	return( CI_GRC_SUCCESS );
}

/*---------------------------------------------------------------------------
** cs_CreateClass()
**---------------------------------------------------------------------------
*/
UINT16	cs_CreateClass( CD_PacketTrrblType *pTrrbl, UINT16 *piExStatus )
{
	CI_IoiType		*pIOI;
	CB_ComBufType	*pComBuf;
	CB_ComBufType	*pComBufNew;

	pComBuf = pTrrbl->pComBuf;
	pIOI	= CB_GetDataPtrComBuf( pComBuf );
	if( pIOI->bIoiSize != 0 )
	{
		CB_ClearComBuf( pComBuf );
		return( CI_GRC_BAD_PATH );
	}
	if( cs_s.fChangeInProgress )
	{
		if( ( pComBufNew = CB_TradeForBiggerClear( pComBuf, sizeof( CI_GoodReplyHeaderType ) + DL_PACKET_HEADER_SIZE + sizeof( UINT16 ) ) ) == NULL )
		{
			return( CI_GRC_NO_RESOURCE );
		}
		pTrrbl->pComBuf = pComBufNew;
		*piExStatus = CC_ERC_NORES_INSTANCE;
		return( CI_GRC_NO_RESOURCE );
	}
	cs_s.fChangeInProgress	= TRUE;
	cs_s.iInstances 		= 1;
	GS_RestartBitMsgTimer( cs_s.xWdtTimer );

	CB_ClearComBuf( pComBuf );
	return( CI_GRC_SUCCESS );
}

/*---------------------------------------------------------------------------
** cs_ProcessRequests()
**---------------------------------------------------------------------------
*/
void	cs_ProcessRequests( CD_PacketTrrblType *pTrrbl )
{
	CI_IoiType	*pIOI;
	UINT8		bService;
	UINT16		iGrc;
	UINT16		iExStatus;

	/*
	** A received packet with a class or instance service
	** or attribute request. Pull out the combuf pointer and service
	** code if we need to return the packet later.
	*/
	pIOI		= CB_GetDataPtrComBuf( pTrrbl->pComBuf );
	bService	= pIOI->bService;
	iExStatus	= 0;
	/*
	** Class attributes
	*/
	if( pTrrbl->iInstance == 0 )
	{
		switch( bService )
		{
			case CI_SC_CREATE:
				iGrc = cs_CreateClass( pTrrbl, &iExStatus );
				break;

			case CI_SC_GET_ATTR_ALL:
				iGrc = cs_GetAttributeClass( pTrrbl );
				break;

			case CS_SC_RESTART_CONNECTIONS:
				iGrc = CI_GRC_BAD_SERVICE;
				CB_ClearComBuf( pTrrbl->pComBuf );
				break;

			default:
				iGrc = CI_GRC_BAD_SERVICE;
				CB_ClearComBuf( pTrrbl->pComBuf );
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
			case CI_SC_DELETE:
			case CS_SC_KICK_TIMER:
			case CS_SC_READ:
			case CS_SC_CONDITIONAL_WRITE:
			case CS_SC_CHANGE_START:
			case CS_SC_BREAK_CONNECTIONS:
			case CS_SC_CHANGE_COMPLETE:
				iGrc = CI_GRC_BAD_SERVICE;
				CB_ClearComBuf( pTrrbl->pComBuf );
				break;

			default:
				iGrc = CI_GRC_BAD_SERVICE;
				CB_ClearComBuf( pTrrbl->pComBuf );
				break;
		}
	}
	if( iGrc != CI_GRC_STILL_PROCESSING )
	{
		CI_PrependReplyHeaderExt( pTrrbl->pComBuf, bService, (UINT8)iGrc, iExStatus );
		GS_ReturnTrrbl( pTrrbl );
	}
}
#endif

/****************************************************************************
**
** Public Services
**
*****************************************************************************
*/
#ifdef CD_SM_OBJECTS
/*---------------------------------------------------------------------------
** CC_NetModeCgangeInfo
**---------------------------------------------------------------------------
*/
void	CC_NetModeCgangeInfo( UINT8 NewMode )
{
	if( cc_fTaskStart )
	{
		if( ( cc_NetModeSave != SM_CD_NM_ON_LINE )&&( NewMode == SM_CD_NM_ON_LINE ) )
		{
			GS_StopBitMsgTimer( cc_s.xImAliveWaitTimer );
			cc_s.fImAliveWait = TRUE;
			GS_RestartBitMsgTimer( cc_s.xImAliveWaitTimer );
		}
		cc_NetModeSave = NewMode;
	}
}
#endif

/*---------------------------------------------------------------------------
** CC_ObjectTask()
**---------------------------------------------------------------------------
*/
TASKRETURN	CC_ObjectTask( TASKPARAM )
{
	MR_RegistrationTrrblType	*pTrrbl;
	cc_upsTrrblType 			upsTrrbl;
	NA_StartCompTrrblType		*pNaStartCompTrrbl;

#ifdef CS_USE_SERVICE
	/*
	** Register ourselves with the message router.(CS)
	*/
	pTrrbl = GS_NewTrrbl( MR_RegistrationTrrblType );
	pTrrbl->eRequest	= TREQ_REGISTER_OBJECT;
	pTrrbl->iClass		= CS_CLASS_NUMBER;
	pTrrbl->pParam		= (void *)CC_xQid;
	pTrrbl->pFunc		= NULL;
	GS_PutMsgQueue( MR_xQid, pTrrbl );
#endif

	/*
	** Register ourselves with the message router.(CC)
	*/
	pTrrbl = GS_NewTrrbl( MR_RegistrationTrrblType );
	pTrrbl->eRequest	= TREQ_REGISTER_OBJECT;
	pTrrbl->iClass		= CC_CLASS_NUMBER;
	pTrrbl->pParam		= (void *)CC_xQid;
	pTrrbl->pFunc		= NULL;
	GS_PutMsgQueue( MR_xQid, pTrrbl );

	cc_s.xOpenTimer 		= GS_NewBitMsgTimer( CC_OPEN_CONN_TIME, CC_OPEN_CONN_TIME, CC_xQid, CC_OPEN_CONN_BIT );
	cc_s.xWdtTimer			= GS_NewBitMsgTimer( CC_WATCHDOG_TIME, CC_WATCHDOG_TIME, CC_xQid, CC_WATCHDOG_BIT );
	cc_s.xTrgTimer			= GS_NewBitMsgTimer( CC_TARGET_RESP_TIME, CC_TARGET_RESP_TIME, CC_xQid, CC_TARGET_RESP_BIT );
	cc_s.xImAliveWaitTimer	= GS_NewBitMsgTimer( CC_IM_ALIVE_WAIT_TIME, CC_IM_ALIVE_WAIT_TIME, CC_xQid, CC_IM_ALIVE_WAIT_BIT );
	cc_s.xErrorWaitTimer	= GS_NewBitMsgTimer( CC_ERROR_WAIT_TIME, CC_ERROR_WAIT_TIME, CC_xQid, CC_ERROR_WAIT_BIT );

#ifdef	CS_USE_SERVICE
	cs_s.xWdtTimer			= GS_NewBitMsgTimer( CS_WATCHDOG_TIME, CS_WATCHDOG_TIME, CC_xQid, CS_WATCHDOG_BIT );
#endif
	GS_RestartBitMsgTimer( cc_s.xErrorWaitTimer );

#ifdef CD_SM_OBJECTS
	cc_s.fImAliveWait	= TRUE;
	GS_RestartBitMsgTimer( cc_s.xImAliveWaitTimer );
	cc_NetModeSave 		= SM_CD_GetNetMode();
	cc_fTaskStart		= TRUE;
#endif
	cc_OpenConnections();
	cc_TargetRespCheck();

	pNaStartCompTrrbl = GS_NewTrrbl( NA_StartCompTrrblType );
	pNaStartCompTrrbl->eRequest = TREQ_NA_START_COMPLETE;
	pNaStartCompTrrbl->iFlag	= NA_IWAIT_BIT_CC;
	GS_PutMsgQueue( gSrvObjectTaskQueue, pNaStartCompTrrbl );

	/*
	** Process request tribbles one at a time (in an endless task loop).
	*/
	while( 1 )
	{
		/*
		** Grab a tribble from our request queue.
		** Do a first pass check on the validity of the request.
		*/
		GS_MeasurePoint( CIP_TID_CC, 0xFF );
		upsTrrbl.Generic = GS_TakeMsgQueue( CC_xQid );
		GS_MeasurePoint( CIP_TID_CC, 0x00 );
		switch( upsTrrbl.Generic->eRequest )
		{
			case TREQ_BIT_MSG:
				if( ( upsTrrbl.BitMsg->iBitMsg & CC_WATCHDOG_BIT )&&( upsTrrbl.BitMsg->iActiveTimer & CC_WATCHDOG_BIT ) )
				{
					cc_EditTimeOut();
				}
				if( ( upsTrrbl.BitMsg->iBitMsg & CC_OPEN_CONN_BIT )&&( upsTrrbl.BitMsg->iActiveTimer & CC_OPEN_CONN_BIT ) )
				{
					cc_OpenConnections();
				}
				if( ( upsTrrbl.BitMsg->iBitMsg & CC_TARGET_RESP_BIT )&&( upsTrrbl.BitMsg->iActiveTimer & CC_TARGET_RESP_BIT ) )
				{
					cc_TargetRespCheck();
				}
				if( ( upsTrrbl.BitMsg->iBitMsg & CC_IM_ALIVE_WAIT_BIT )&&( upsTrrbl.BitMsg->iActiveTimer & CC_IM_ALIVE_WAIT_BIT ) )
				{
					cc_s.fImAliveWait = FALSE;
				}
				if( ( upsTrrbl.BitMsg->iBitMsg & CC_ERROR_WAIT_BIT )&&( upsTrrbl.BitMsg->iActiveTimer & CC_ERROR_WAIT_BIT ) )
				{
					cc_RetryOpenErrorConnection();
				}
#ifdef CS_USE_SERVICE
				if( ( upsTrrbl.BitMsg->iBitMsg & CS_WATCHDOG_BIT )&&( upsTrrbl.BitMsg->iActiveTimer & CS_WATCHDOG_BIT ) )
				{
					cs_EditTimeOut();
				}
#endif
				continue;

			case TREQ_RX_UNSCHEDULED_PACKET:
			case TREQ_MR_UNSCHEDULED_PACKET:
				/*
				** Unscheduled packet received.
				** Just fall through to the packet processing code.
				*/
				break;

			case TREQ_ORIG_OPEN_CONNECTION:
				/*
				** Connection open (originate) request that's completed.
				*/
				cc_ProcessOpenReply( upsTrrbl.Originate );
				continue;

			case TREQ_ORIG_CLOSE_CONNECTION:
				/*
				** Connection close (originate) request that's completed.
				*/
				cc_ProcessCloseReply( upsTrrbl.Originate );
				continue;

			case TREQ_ENABLE_CONNECTIONS:
			case TREQ_DISABLE_CONNECTIONS:
				/*
				** Enable or disable some portion of the connections we originate.
				*/
				GS_ReturnTrrbl( upsTrrbl.Generic );
				continue;

			case TREQ_NV_DIRECT_CHECKID_WRITE:
				GS_PutSemaphore( CIP_SID_NV_RESOURCE );
				cc_ChangeCompRet( upsTrrbl.NvMsg );
				continue;

			default:
				/*
				** A completely unexpected tribble. Pull the plug.
				*/
				break;
		}
		/*
		** Process requests for both the CC and CS objects.
		** Grab the service code first so we can use common code to build
		** an appropriate reply packet after the request is processed.
		*/

#ifdef CS_USE_SERVICE
		if( upsTrrbl.Packet->iClass == CS_CLASS_NUMBER )
		{
			cs_ProcessRequests( upsTrrbl.Packet );
		}
		else
		{
			cc_ProcessRequests( upsTrrbl.Packet );
		}
#else
		cc_ProcessRequests( upsTrrbl.Packet );
#endif
	}
}

/*---------------------------------------------------------------------------
** CC_Init()
**---------------------------------------------------------------------------
*/
void	CC_Init( AB_ParamType nParam )
{
	UINT16	i;

	switch( nParam )
	{
		case AB_CREATE_RESOURCE:
			/*
			** Create the task.
			*/
			for( i = 0 ; cc_TaskSeed[ i ].xTid != GS_TID_NULL ; i++ )
			{
				GS_CreateTask( &cc_TaskSeed[ i ] );
				AB_Wdt();
			}
			/*
			** Create the event.
			*/
			for( i = 0 ; cc_EventSeed[ i ].xEid != GS_EID_NULL ; i++ )
			{
				GS_CreateEvent( cc_EventSeed[ i ].xEid, cc_EventSeed[ i ].pName );
				AB_Wdt();
			}
			break;

		case AB_INIT_RESOURCE:
			/*
			** Initialize the internal data structure.
			*/
			UC_SetMem( (UINT8 *)&cc_s, 0, sizeof( cc_DataType ) );
#ifdef CS_USE_SERVICE
			UC_SetMem( (UINT8 *)&cs_s, 0, sizeof( cs_DataType ) );
#endif
			cc_s.eState = CC_POWER_UP;
			for( i = 0 ; i < CC_MAX_INSTANCES ; i++ )
			{
				cc_s.bEnabledConns[ i ] = CC_ENABLE_CONN_STATUS_CLOSE;
				cc_s.sOpenError[ i ].bCCStatus = CC_CONN_STS_CLOSE_STOP;
			}
			cc_s.fInternalEnabledConns	= TRUE;
			cc_s.iTrgRespIndex			= 0;
			cc_s.iUcmmReqIndex			= 0;
			cc_s.sNvReqSave.psTrrbl 	= NULL;
			cc_s.sDlReqSave.psTrrbl 	= NULL;
			cc_s.sClReqSave.psTrrbl 	= NULL;

			cc_ParseTblSet( &(cc_s.asAttrParse[ CC_IA_CONN_STATUS - 1 ]),				sizeof( CC_LeIAConnStatusType ),	 	  0, 0, 0 );
			cc_ParseTblSet( &(cc_s.asAttrParse[ CC_IA_CONN_FLAGS - 1 ]),				sizeof( CC_LeIAConnFlagsType ), 	 	  0, 0, 0 );
			cc_ParseTblSet( &(cc_s.asAttrParse[ CC_IA_DEVICE_ID - 1 ]), 				sizeof( CC_LeIADeviceIdType ),		 	  0, 0, 0 );
			cc_ParseTblSet( &(cc_s.asAttrParse[ CC_IA_INSTANCE_NUMBER - 1 ]),			sizeof( CC_LeIAInstanceNumberType ), 	  0, 0, 0 );
			cc_ParseTblSet( &(cc_s.asAttrParse[ CC_IA_CONN_PARAMS - 1 ]),				sizeof( CC_LeIAConnParamsType ),	 	  0, 0, 0 );
			cc_ParseTblSet( &(cc_s.asAttrParse[ CC_IA_CONN_PATH - 1 ]), 				sizeof( CC_LeIAConnPathType ),		 	  0, 1, 2 );
			cc_ParseTblSet( &(cc_s.asAttrParse[ CC_IA_MODULE_CONFIG1 - 1 ]),			sizeof( CC_LeIAModuleConfigType ),	 	  0, 2, 1 );
			cc_ParseTblSet( &(cc_s.asAttrParse[ CC_IA_CONN_NAME - 1 ]), 				sizeof( CC_LeIAConnNameType ),		 	  0, 1, 2 );
			cc_ParseTblSet( &(cc_s.asAttrParse[ CC_IA_IMP_DEFINED - 1 ]),				sizeof( CC_LeIAImpDefinedType ),	 	  2, 2, 1 );
			cc_ParseTblSet( &(cc_s.asAttrParse[ CC_IA_MODULE_CONFIG2 - 1 ]),			sizeof( CC_LeIAModuleConfigType ),	 	  0, 2, 1 );
			cc_ParseTblSet( &(cc_s.asAttrParse[ CC_IA_PROXY_DEVICE_ID - 1 ]), 			sizeof( CC_LeIADeviceIdType ),		 	  0, 0, 0 );
			cc_ParseTblSet( &(cc_s.asAttrParse[ CC_IA_CONNECTION_DISABLE - 1 ]),		sizeof( CC_IAConnDisableType ),		 	  0, 0, 0 );
			cc_ParseTblSet( &(cc_s.asAttrParse[ CC_IA_SAFETY_PARAMS - 1 ]),				sizeof( CC_LeIASafetyParamType ),		  0, 0, 0 );
			cc_ParseTblSet( &(cc_s.asAttrParse[ CC_IA_CONN_PRAM_CRC - 1 ]),				sizeof( CC_LeIAConnParamCRCType ),		  0, 0, 0 );
			cc_ParseTblSet( &(cc_s.asAttrParse[ CC_IA_CONFIG_INSTANCE - 1 ]),			sizeof( CC_LeIAConfigInstanceType ),	  0, 0, 0 );
			cc_ParseTblSet( &(cc_s.asAttrParse[ CC_IA_ID_ALLOCATION - 1 ]),				sizeof( CC_LeIAIdAllocationType ),		  0, 0, 0 );
			cc_ParseTblSet( &(cc_s.asAttrParse[ CC_IA_TARGET_CONN_SERIAL_NUMBER - 1 ]),	sizeof( CC_LeIATargetConnSerialNumType ), 0, 0, 0 );
			if( cc_LoadFromNonVol() )
			{
				NA_NvParamExistIndiNonWait( NV_PARAM_ID_CC, TRUE );
			}
			else
			{
				NA_NvParamExistIndiNonWait( NV_PARAM_ID_CC, FALSE );
			}
			/*
			** Table Update Indication
			*/
			cc_TblUpdateIndicate();
			cc_s.eState = CC_IDLE;
			CC_xQid = GS_NewTskMsg( CIP_TID_CC, CIP_EID_CC_QUEUE );
			break;

		case AB_START_TASK:
			GS_StartTask( CIP_TID_CC, 0 );
			break;
	}
}

#endif	/* CC_USE_SERVICE */

