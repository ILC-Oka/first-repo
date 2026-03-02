/****************************************************************************
** (C)	Copyright OMRON Corporation 2001 : All Rights Reserved
*****************************************************************************
*/
/****************************************************************************
** Description
** -----------
** This source module implements the Message utility.
*****************************************************************************
*/
enum {eDebug = 0};

#include "CiComm.h"

#include "ab.h" 		/* basic services API public interfaces 		   */
#include "gs.h" 		/* General Services 							   */
#include "cb.h" 		/* ComBuf support								   */
#include "ci.h" 		/* General ControlNet definitions				   */
#include "cd.h" 		/* Communications device public interfaces		   */
#include "um.h" 		/* UCMM interfaces (for rx packet pre-routing)	   */
#include "mr.h" 		/* Message Router public interfaces 			   */
#include "na_inf.h"

#ifdef	BF_USE_SERVICE
#include "bf.h" 		/* Buffer fragment mapper interface 			   */
#endif

#include "cm.h" 		/* Connection Manager public interfaces 		   */
#include "mg.h" 		/* Message utility public interface 			   */

#ifdef	TN_USE_SERVICE
#include "tn.h" 		/* Tag name server Object public interfaces 	   */
#endif

#include "na.h" 		/* CIP application public interface 			   */

#ifdef CD_SM_OBJECTS
#include "cn.h" 		/* ControlNet object specific					   */
#include "sm.h" 		/* SMAC ASIC public interfaces					   */
#include "kp.h" 		/* Keeper Object public services				   */
#endif

#ifdef CD_PC_OBJECTS
#include "pc.h" 		/* PC21Bus Backplane public interfaces			   */
#endif

#include <FgwError.h>
#include <stdlib.h>		//free()
/* debug */#include <stdio.h>
/* --------------- CIPCore.ini-file Setting ----------------------- */
#include "def_ini_ext.h"
/* --------------- CIPCore.ini-file Setting End ------------------- */

const	GS_SemaphoreSeedType	mg_SemaphoreSeed[] =
{
	{ CIP_SID_MG_ACTIVE_MESSAGE_RECORD_LIST,"CIP_MG_ACTIVE_MESSAGE_RECORD_LIST_Sem" },
	{ CIP_SID_MG_FREE_MESSAGE_RECORD_LIST,	"CIP_MG_FREE_MESSAGE_RECORD_LIST_Sem"	},
	{ CIP_SID_MG_EXPMSGSERVER_TBL,			"CIP_MG_EXPMSGSERVER_TBL_Sem"			},
	{ GS_SID_NULL,	""	}
};
/****************************************************************************
** Typedefs
*****************************************************************************
*/
/*----------------------------------------------------------------------------
** UCMM Receive explicit message
**----------------------------------------------------------------------------
*/
typedef struct UM_ReceiveExpMsgType
{
	UINT16			iClass; 		/* C: destination object class number		*/
	UINT16			iInstance;		/* C: destination object instance number	*/
	UINT32			lNaHandle;		/* C: request handle use for cip core		*/
	NaComBufType	*pExpMessage;	/* C: pointer to packet ComBuf				*/
} UM_ReceiveExpMsgType;

/*----------------------------------------------------------------------------
** UCMM Receive explicit message 2
**----------------------------------------------------------------------------
*/
typedef struct UM_ReceiveExpMsg2Type
{
	UINT16			iClass; 		/* C: destination object class number		*/
	UINT16			iInstance;		/* C: destination object instance number	*/
	UINT32			lNaHandle;		/* C: request handle use for cip core		*/
	NaComBufType	*pClientPath;	/* C: pointer to client path				*/
	NaComBufType	*pExpMessage;	/* C: pointer to packet ComBuf				*/
} UM_ReceiveExpMsg2Type;


/*---------------------------------------------------------------------------
** mg_RegObjRecType
**---------------------------------------------------------------------------
*/
/* --------------- CIPCore.ini-file Setting ----------------------- */
/*
typedef struct mg_RegObjRecType
{
	LQ_DOUBLE_LINK_HEADER( mg_RegObjRecType );
	NA_AddObj3ParamType xParam;
} mg_RegObjRecType;
*/
/* --------------- CIPCore.ini-file Setting End ------------------- */

/*---------------------------------------------------------------------------
** mg_DataType
**---------------------------------------------------------------------------
*/
typedef struct mg_DataType
{
	mg_RegObjRecType	*psActiveRegObjRecs;
	mg_RegObjRecType	*psFreeRegObjRecs;
} mg_DataType;

/****************************************************************************
** Private Services Prototype
*****************************************************************************
*/
static mg_RegObjRecType* mg_MatchIdRegObjRecs( UINT16 iId );
static void mg_DeallocateRegObjRecs( UINT16 iClassId );
static NA_AddObj3ParamType* mg_AllocateRegObjRecs( NA_AddObj3ParamType *pParam );
#ifdef	CD_GN_OBJECTS
static StatusType mg_ExpMsgBuild( CB_ComBufType **pNewComBuf, NA_SendMsgParamType *pNaSendMsgParam, UINT32 lReqTime, UINT16 iPort );
#else
static StatusType mg_ExpMsgBuild( CB_ComBufType **pNewComBuf, NA_SendMsgParamType *pNaSendMsgParam, UINT32 lReqTime );
#endif
static StatusType mg_TargetBuild( UINT16 *piPort, UINT32 *plDestMac, CB_ComBufType *pTargetPath , BOOL8 fUCMM );
static UINT8 mg_FixedTagBuild( UINT16 iPort, UINT32 lDestMac, CB_ComBufType *pExpComBuf );
static void mg_TickTimeBuild( UINT8 *pbTick, UINT8 *pbTickCount, UINT32 lReqTime );
static mg_C3ExpMsgRecordType* mg_AllocateC3ExpMsgRecord( MG_C3ExpMsgRecordListType* pC3ExpMsgRecordList );
static void mg_DeallocateC3ExpMsgRecord( MG_C3ExpMsgRecordListType* pC3ExpMsgRecordList, mg_C3ExpMsgRecordType* pC3ExpMsgRecord );
static mg_C3ExpMsgRecordType*  mg_FindC3ExpMsgRecord( MG_C3ExpMsgRecordListType* pC3ExpMsgRecordList , UINT16 iSequenceCount );
static UINT16 mg_SelectSequenceCount( MG_C3ExpMsgRecordListType*	pC3ExpMsgRecordList );

extern CIPAppHandle gNaAppHandle;

/****************************************************************************
**
** Private Globals
**
*****************************************************************************
*/
mg_DataType 			mg_s;
/* --------------- CIPCore.ini-file Setting ----------------------- */
/*
mg_RegObjRecType		mg_RegObjRecs[ MR_USER_OBJECTS ];
*/
mg_RegObjRecType		*mg_RegObjRecs;
mg_ExpMsgServerTblType	*mg_ExpMsgServerTbl;

/* --------------- CIPCore.ini-file Setting End ------------------- */
MG_C3ExpMsgRecordListQueueType		mg_C3ExpMsgRecordListQueue;
MG_C3ExpMsgRecordListType			*mg_C3ExpMsgRecordList;

/****************************************************************************
**
** Private Services
**
****************************************************************************/
/*---------------------------------------------------------------------------
** mg_TickTimeBuild()
**---------------------------------------------------------------------------
*/
static void mg_TickTimeBuild( UINT8 *pbTick, UINT8 *pbTickCount, UINT32 lReqTime )
{
	UINT8	bT;

	bT = 0;
	while( lReqTime & 0xFFFFFF00 )
	{
		lReqTime >>= 1;
		bT++;
	}
	*pbTick = bT;
	*pbTickCount = (UINT8)lReqTime;
}

/*---------------------------------------------------------------------------
** mg_FixedTagBuild()
**---------------------------------------------------------------------------
*/
static UINT8 mg_FixedTagBuild( UINT16 iPort, UINT32 lDestMac, CB_ComBufType *pExpComBuf )
{
	UINT8			bFixedTag;

	bFixedTag = CD_p[ iPort ].bFixedTag;
#ifdef CD_SM_OBJECTS
	if( iPort == CD_CONTROLNET_PORT )
	{
		UINT16 iClass;
		UINT8* pb;
		CI_IoiCIType* pCIHed;

		pCIHed = (CI_IoiCIType *)CB_GetDataPtrComBuf( pExpComBuf );
		if( !( pCIHed->bClassSeg & CI_LOGICAL_SEG_16_BIT ) )
		{
			iClass = (UINT16)pCIHed->bClass;
		}
		else
		{
			pb = &pCIHed->bClass;
			pb++;
			iClass = UC_iTOiLe( *( (UINT16 *)(pb) ) );
		}
		if( ( iClass == KP_CLASS_NUMBER )&&( lDestMac == CN_BROADCAST_MAC_ID ) )
		{
			bFixedTag = CN_UCMM_ALT_FTAG;
		}
	}
#endif
	return( bFixedTag );
}

/*---------------------------------------------------------------------------
** mg_TargetBuild()
**---------------------------------------------------------------------------
*/
static StatusType mg_TargetBuild( UINT16 *piPort, UINT32 *plDestMac, CB_ComBufType *pTargetPath , BOOL8 fUCMM )
{
	UINT8	*pbPath;
	UINT16	iSize, iPathSize;
	UINT8	*pbMacBuff;

	if( pTargetPath == NULL )
	{
		*piPort 	= CD_DEFAULT_PORT;
		*plDestMac	= CD_p[ CD_DEFAULT_PORT ].lMacId;
		return NA_SUCCESS;
	}

	pbPath = (UINT8 *)CB_GetDataPtrComBuf( pTargetPath );
	if( ( *pbPath & CI_SEGMENT_TYPE_MASK ) != CI_PATH_SEGMENT )
	{
		return( NA_BAD_PATH );
	}

	if( ( *piPort = ( *pbPath & CI_PATH_SEG_PORT_MASK ) ) > CD_LAST_PORT )
	{
		return( NA_BAD_PATH );
	}

	if( CD_p[ *piPort ].iPortType == 0 )
	{
		return( NA_BAD_PATH );
	}

	if( ( *pbPath & CI_PATH_SEG_SIZE_MASK ) == CI_PATH_SEG_8_BIT )
	{
		if( CB_GetDataSizeComBuf( pTargetPath ) < 2 )
		{
			return( NA_BAD_PATH );
		}
		*plDestMac = (UINT32)( *(pbPath + 1) );
		CB_ShrinkComBuf( pTargetPath, 2 );
		return( NA_SUCCESS );
	}
	else
	{
		if( CB_GetDataSizeComBuf( pTargetPath ) < 2 )
		{
			return( NA_BAD_PATH );
		}
		if( ( iSize = (UINT16)( *( pbPath + 1 ) ) ) == 0 )
		{
			return( NA_BAD_PATH );
		}
		iPathSize = ( iSize & 1 ) ? iSize + 1 + 2 : iSize + 2;
		if( CB_GetDataSizeComBuf( pTargetPath ) < iPathSize )
		{
			return( NA_BAD_PATH );
		}
		if( ( pbMacBuff = GS_Malloc( iSize + 1 ) ) == NULL )
		{
			return( NA_RESOURCES_UNAVAILABLE );
		}
		UC_CopyMem( pbMacBuff, pbPath + 2, iSize );
		*( pbMacBuff + iSize ) = 0x00;

		if( fUCMM )
		{
			CB_ShrinkComBuf( pTargetPath, iPathSize );
		}

		if( CD_ConvFlexAddress( plDestMac, *piPort, (INT8 *)pbMacBuff ) == NA_SUCCESS )
		{
			GS_Free( pbMacBuff );
			return( NA_SUCCESS );
		}
		else
		{
			GS_Free( pbMacBuff );
			return( NA_MACID_INVALID );
		}
	}
}

/*---------------------------------------------------------------------------
** mg_ExpMsgBuild()
**---------------------------------------------------------------------------
*/
#ifdef	CD_GN_OBJECTS
static StatusType mg_ExpMsgBuild( CB_ComBufType **pNewComBuf, NA_SendMsgParamType *pNaSendMsgParam, UINT32 lReqTime, UINT16 iPort )
#else
static StatusType mg_ExpMsgBuild( CB_ComBufType **pNewComBuf, NA_SendMsgParamType *pNaSendMsgParam, UINT32 lReqTime )
#endif
{
	UINT16			iReqSize;
	UINT16			iReqActSize;
	UINT16			iBridgeSize;
	UINT16			iPathSize;
	CB_ComBufType	*pAnsComBuf;
	UINT8			*pDat;
	UINT16			*piDat;
	CI_IoiCIType	*pCIHed;
	CB_ComBufType	*pReqComBuf;
	CB_ComBufType	*pTargetPath;
	BOOL8			fBridge = FALSE;

	iPathSize = 0;

	pReqComBuf	= (CB_ComBufType *)pNaSendMsgParam->pExpMessage;
	pTargetPath = (CB_ComBufType *)pNaSendMsgParam->pTargetPath;

	if( pTargetPath != NULL )
	{
		if( ( iPathSize = CB_GetDataSizeComBuf( pTargetPath ) ) != 0 )
		{
			fBridge = TRUE;
		}
	}
	if( fBridge )
	{
		iReqActSize = iReqSize = CB_GetDataSizeComBuf( pReqComBuf );
		if( ( iReqSize & 0x0001 ) != 0 )
		{
			iReqActSize++;
		}
		iBridgeSize = sizeof( CI_IoiCIType ) + 2 + 2 + iReqActSize + 2 + iPathSize;
		if( iBridgeSize > CD_MAX_UNSCHEDULED_DATA_SIZE )
		{
			return( NA_REQUEST_TOO_LARGE );
		}
#ifdef	CD_GN_OBJECTS
		if( CD_p[ iPort ].iPortType == CD_DEVICENET_TYPE )
		{
			if( ( pAnsComBuf = CB_NewComBuf( DL_PACKET_HEADER_SIZE + sizeof( UINT16 ) + iBridgeSize ) ) == NULL )
			{
				return( NA_RESOURCES_UNAVAILABLE );
			}
		}
		else
		{
			if( ( pAnsComBuf = CB_NewComBuf( DL_PACKET_HEADER_SIZE + iBridgeSize ) ) == NULL )
			{
				return( NA_RESOURCES_UNAVAILABLE );
			}
		}
#else
		if( ( pAnsComBuf = CB_NewComBuf( DL_PACKET_HEADER_SIZE + iBridgeSize ) ) == NULL )
		{
			return( NA_RESOURCES_UNAVAILABLE );
		}
#endif
		/* path */
		piDat = (UINT16 *)CB_GetDataPtrComBuf( pTargetPath );
		CB_PrependComBufWord( pAnsComBuf, piDat, iPathSize >> 1 );
		/* path size, reserved */
		CB_PreSetComBuf( pAnsComBuf, 0x00 );
		CB_PreSetComBuf( pAnsComBuf, (UINT8)( iPathSize >> 1 ) );
		/* message pad */
		if( ( iReqSize & 0x0001 ) != 0 )
		{
			CB_PreSetComBuf( pAnsComBuf, 0 );
		}
		/* message pdu */
		pDat = CB_GetDataPtrComBuf( pReqComBuf );
		CB_PrependComBuf( pAnsComBuf, pDat, iReqSize );
		/* message size */
		CB_ExpandComBuf( pAnsComBuf, 2 );
		piDat = (UINT16 *)CB_GetDataPtrComBuf( pAnsComBuf );
		*piDat = UC_iTOiLe( iReqSize );
		/* tick time */
		CB_ExpandComBuf( pAnsComBuf, 2 );
		pDat = CB_GetDataPtrComBuf( pAnsComBuf );
		mg_TickTimeBuild( pDat, pDat + 1, lReqTime );
#ifdef	CD_GN_OBJECTS
		/* transaction id */
		if( CD_p[ iPort ].iPortType == CD_DEVICENET_TYPE )
		{
			CB_ExpandComBuf( pAnsComBuf, sizeof( UINT16 ) );
		}
#endif
		/* ioi */
		CB_ExpandComBuf( pAnsComBuf, sizeof( CI_IoiCIType ) );
		pCIHed = (CI_IoiCIType *)CB_GetDataPtrComBuf( pAnsComBuf );
		pCIHed->bService	 = CM_SC_UNCONNECTED_SEND;
		pCIHed->bIoiSize	 = 2;
		pCIHed->bClassSeg	 = CI_LOGICAL_SEGMENT | CI_LOGICAL_SEG_CLASS;
		pCIHed->bClass		 = CM_CLASS_NUMBER;
		pCIHed->bInstanceSeg = CI_LOGICAL_SEGMENT | CI_LOGICAL_SEG_INSTANCE;
		pCIHed->bInstance	 = 0x01;
	}
	else
	{
		UINT8	bServiceCode;

		iReqSize = CB_GetDataSizeComBuf( pReqComBuf );
		if( iReqSize > CD_MAX_UNSCHEDULED_DATA_SIZE )
		{
			return( NA_REQUEST_TOO_LARGE );
		}
		bServiceCode = *(UINT8 *)CB_GetDataPtrComBuf( pReqComBuf );

		if( ( pAnsComBuf = CB_TradeCheckEmptySize( pReqComBuf, DL_PACKET_HEADER_SIZE ) ) == NULL )
		{
			return( NA_RESOURCES_UNAVAILABLE );
		}
		pNaSendMsgParam->pExpMessage = (NaComBufType *)CB_NewComBuf( sizeof( CI_GoodReplyHeaderType ) );
		if( pNaSendMsgParam->pExpMessage == NULL )
		{
			CB_DeleteComBuf( (CB_ComBufType*)pAnsComBuf );
			return( NA_RESOURCES_UNAVAILABLE );
		}
		CB_PreSetComBuf( pNaSendMsgParam->pExpMessage, bServiceCode );
		CB_WordAlignComBuf( pAnsComBuf, TRUE );
	}
	*pNewComBuf = pAnsComBuf;
	return( NA_SUCCESS );
}

/*---------------------------------------------------------------------------
** mg_AllocateRegObjRecs()
**---------------------------------------------------------------------------
*/
NA_AddObj3ParamType *mg_AllocateRegObjRecs( NA_AddObj3ParamType *pParam )
{
	mg_RegObjRecType	*pRegObjRec;

	if( ( pRegObjRec = mg_s.psFreeRegObjRecs ) == NULL )
	{
		return( NULL );
	}
	mg_s.psFreeRegObjRecs = pRegObjRec->pNext;
	pRegObjRec->xParam = *pParam;
	LQ_PutDoubleLinkQueue( mg_s.psActiveRegObjRecs, pRegObjRec );
	return &pRegObjRec->xParam;
}

/*---------------------------------------------------------------------------
** mg_DeallocateRegObjRecs()
**---------------------------------------------------------------------------
*/
static void mg_DeallocateRegObjRecs( UINT16 iClassId )
{
	mg_RegObjRecType	*pRegObjRec;

	if( ( pRegObjRec = mg_MatchIdRegObjRecs( iClassId ) ) == NULL )
	{
		return;
	}
	LQ_RemoveDoubleLinkQueue( pRegObjRec );
	pRegObjRec->pNext	  = mg_s.psFreeRegObjRecs;
	mg_s.psFreeRegObjRecs = pRegObjRec;
}

/*---------------------------------------------------------------------------
** mg_MatchIdRegObjRecs()
**---------------------------------------------------------------------------
*/
static mg_RegObjRecType* mg_MatchIdRegObjRecs( UINT16 iId )
{
	mg_RegObjRecType	*pRegObjRec;

	pRegObjRec = mg_s.psActiveRegObjRecs;
	while( 1 )
	{
		if( ( pRegObjRec = pRegObjRec->pNext ) == mg_s.psActiveRegObjRecs )
		{
			return( NULL );
		}
		else
		{
			if( pRegObjRec->xParam.iClassId == iId )
			{
				return( pRegObjRec );
			}
		}
	}
}

/*---------------------------------------------------------------------------*/
/* mg_AllocateC3ExpMsgRecord()													 */
/*---------------------------------------------------------------------------*/
mg_C3ExpMsgRecordType* mg_AllocateC3ExpMsgRecord( MG_C3ExpMsgRecordListType* pC3ExpMsgRecordList )
{

	mg_C3ExpMsgRecordType*		pC3ExpMsgRecord;
	NA_MessageType*				na_msg;

	pC3ExpMsgRecord = pC3ExpMsgRecordList->mg_C3ExpMsgRecordQueue.psFreeQueueC3ExpMsgRecord;
	if( pC3ExpMsgRecord != NULL )
	{
		pC3ExpMsgRecordList->mg_C3ExpMsgRecordQueue.psFreeQueueC3ExpMsgRecord = pC3ExpMsgRecord->pNext;
	}
	else
	{
		pC3ExpMsgRecord = pC3ExpMsgRecordList->mg_C3ExpMsgRecordQueue.xActiveQueueC3ExpMsgRecord.pNext;
		LQ_RemoveDoubleLinkQueue( pC3ExpMsgRecord );
		if( pC3ExpMsgRecord->xUserHandle != NULL )
		{
			na_msg = pC3ExpMsgRecord->xUserHandle;
			if( na_msg->pComBuf != NULL )
			{
				CB_DeleteComBuf( (CB_ComBufType*)na_msg->pComBuf );
				na_msg->pComBuf = NULL;
			}
			free( na_msg );
			pC3ExpMsgRecord->xUserHandle = NULL;
		}
	}
	return( pC3ExpMsgRecord );
}

/*---------------------------------------------------------------------------*/
/* mg_DeallocateC3ExpMsgRecord()											 */
/*---------------------------------------------------------------------------*/
void	mg_DeallocateC3ExpMsgRecord( MG_C3ExpMsgRecordListType* pC3ExpMsgRecordList, mg_C3ExpMsgRecordType* pC3ExpMsgRecord )
{
	pC3ExpMsgRecord->xUserHandle	= NULL;
	pC3ExpMsgRecord->pNext	= pC3ExpMsgRecordList->mg_C3ExpMsgRecordQueue.psFreeQueueC3ExpMsgRecord;
	pC3ExpMsgRecordList->mg_C3ExpMsgRecordQueue.psFreeQueueC3ExpMsgRecord = pC3ExpMsgRecord;
}

/*---------------------------------------------------------------------------
** mg_FindC3ExpMsgRecord()
**---------------------------------------------------------------------------
*/
mg_C3ExpMsgRecordType*	mg_FindC3ExpMsgRecord( MG_C3ExpMsgRecordListType* pC3ExpMsgRecordList , UINT16 iSequenceCount )
{
	mg_C3ExpMsgRecordType		*pC3ExpMsgRecord;

	/*----- Get Next record pointer -----*/
	pC3ExpMsgRecord = pC3ExpMsgRecordList->mg_C3ExpMsgRecordQueue.xActiveQueueC3ExpMsgRecord.pNext;
	/*
	** Find Msg record which has same Sequence count as requested one.
	*/
	while( (void *)( pC3ExpMsgRecord ) != &(pC3ExpMsgRecordList->mg_C3ExpMsgRecordQueue.xActiveQueueC3ExpMsgRecord) )
	{
		if( iSequenceCount == 0 )
		{
			break;
		}
		if( pC3ExpMsgRecord->iSequenceCount == iSequenceCount )
		{
			return( pC3ExpMsgRecord );
		}
		pC3ExpMsgRecord = pC3ExpMsgRecord->pNext;
	}
	return( NULL );
}

/*---------------------------------------------------------------------------
** mg_SelectSequenceCount()
**---------------------------------------------------------------------------
*/
UINT16 mg_SelectSequenceCount( MG_C3ExpMsgRecordListType*	pC3ExpMsgRecordList )
{
	UINT16	iSequenceCount;

	/*
	** Pick a unique local Sequence count for this message record.
	*/
	if( pC3ExpMsgRecordList->fSequenceCountWrapped )
	{
		/*
		** We're reusing Sequence counts. Scan the active message list until we find
		** an unused one. Skip over sequence count 0, which is used as a flag.
		*/
		while( mg_FindC3ExpMsgRecord( pC3ExpMsgRecordList, pC3ExpMsgRecordList->iLastSequenceCount ) != NULL )
		{
			pC3ExpMsgRecordList->iLastSequenceCount += ( pC3ExpMsgRecordList->iLastSequenceCount == 0xFFFF ) ? 2 : 1;
		}
	}
	iSequenceCount = pC3ExpMsgRecordList->iLastSequenceCount;
	/*
	** Bump the sequence count to prepare for the next time, checking for and noting if we wrap.
	*/
	if( pC3ExpMsgRecordList->iLastSequenceCount == 0xFFFF )
	{
		pC3ExpMsgRecordList->iLastSequenceCount = 1;
		pC3ExpMsgRecordList->fSequenceCountWrapped = TRUE;
	}
	else
	{
		pC3ExpMsgRecordList->iLastSequenceCount++;
	}
	/*
	** Return the selected sequence count.
	*/
	return( iSequenceCount );
}

/****************************************************************************
**
** Public Services
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
** MG_UcmmClientSend()
**---------------------------------------------------------------------------
*/
StatusType MG_UcmmClientSend(
	NA_SendMsgParamType* pNaSendMsgParam,
	GS_MsgQueueType xReturnQueue,
	void* xUserHandle
	)
{
	StatusType			eStatus;
	UINT16				iPort;
	UINT32				lDestMac;
	CB_ComBufType		*pNewComBuf;
	UINT32				lTimeout;
	UM_ClientTrrblType	*pTrrblUcmm;
	UINT16				iBridgeCount;
	UINT8				bRemainingPathSize = 0;

	if( pNaSendMsgParam->pTargetPath != NULL )
	{
		bRemainingPathSize = CB_GetDataSizeComBuf( (CB_ComBufType *)pNaSendMsgParam->pTargetPath );
	}
	eStatus = mg_TargetBuild( &iPort, &lDestMac, (CB_ComBufType *)pNaSendMsgParam->pTargetPath, TRUE );
	if( eStatus != NA_SUCCESS )
	{
		return eStatus;
	}

	iBridgeCount = 0;
	lTimeout = (UINT32)CD_p[ iPort ].nUCMMTimeout + pNaSendMsgParam->lTimeout;
	if( pNaSendMsgParam->pTargetPath != NULL )
	{
		iBridgeCount = CI_BridgeCountCalc(
								CB_GetDataSizeComBuf( (CB_ComBufType *)pNaSendMsgParam->pTargetPath ),
								(UINT8 *)CB_GetDataPtrComBuf( (CB_ComBufType *)pNaSendMsgParam->pTargetPath )
								);
		lTimeout += ( (UINT32)iBridgeCount * CD_MAX_UCMM_TIMEOUT );
	}

#ifdef	CD_GN_OBJECTS
	if( ( eStatus = mg_ExpMsgBuild( &pNewComBuf, pNaSendMsgParam, lTimeout, iPort ) ) != NA_SUCCESS )
#else
	if( ( eStatus = mg_ExpMsgBuild( &pNewComBuf, pNaSendMsgParam, lTimeout ) ) != NA_SUCCESS )
#endif
	{
		return eStatus;
	}

	if( ( pTrrblUcmm = GS_NewTrrbl( UM_ClientTrrblType ) ) == NULL )
	{
		CB_DeleteComBuf( pNewComBuf );
		return NA_RESOURCES_UNAVAILABLE;
	}

#ifdef	CD_GN_OBJECTS
	pTrrblUcmm->pBridgeTidRec = NULL;
	if( CD_p[ iPort ].iPortType == CD_DEVICENET_TYPE )
	{
		if( iBridgeCount != 0 )
		{
			if( ( pTrrblUcmm->pBridgeTidRec = (void *)CM_AllocBridgeTid() ) == NULL )
			{
				CB_DeleteComBuf( pNewComBuf );
				GS_DeleteTrrbl( pTrrblUcmm );
				return( NA_RESOURCES_UNAVAILABLE );
			}
			*( (UINT16 *)( (UINT8 *)CB_GetDataPtrComBuf( pNewComBuf ) + sizeof( CI_IoiCIType ) ) ) =
				( (CM_BridgeTidRecType *)( pTrrblUcmm->pBridgeTidRec ) )->Id.WORD;
		}
	}
#endif
	pTrrblUcmm->eRequest				  = TREQ_UCMM_CLIENT_REQUEST;
	pTrrblUcmm->xUserHandle 			  = xUserHandle;
	pTrrblUcmm->nTimeout				  = (GS_MSecType)lTimeout;
	pTrrblUcmm->pRequest				  = pNewComBuf;
	pTrrblUcmm->pResponse				  = NULL;
	pTrrblUcmm->iPort					  = iPort;
	pTrrblUcmm->lDestMac				  = lDestMac;
	pTrrblUcmm->bFixedTag				  = mg_FixedTagBuild( iPort, lDestMac, pNewComBuf );
	pTrrblUcmm->bUcmmCode				  = UM_REQUEST_ACKED;
	pTrrblUcmm->xReturnQueue			  = xReturnQueue;
	pTrrblUcmm->sMessageType.BIT.bRequest = CD_MSG_CS_REQUEST;
	pTrrblUcmm->sMessageType.BIT.bType	  = ( iBridgeCount != 0 ) ? CD_MSG_TP_UNCONNECTEDSEND : CD_MSG_TP_GENERAL;
	pTrrblUcmm->bRemainHops 			  = ( UINT8 )iBridgeCount;
	pTrrblUcmm->bRemainingPathSize		  = bRemainingPathSize >> 1;

#ifdef EN_USE_CLASS_1
	pTrrblUcmm->iOTPort 		= 0;
	pTrrblUcmm->iTOPort 		= 0;
	pTrrblUcmm->lOTAddr 		= 0;
	pTrrblUcmm->lTOAddr 		= 0;
#endif
	pTrrblUcmm->lUserTimeout = pNaSendMsgParam->lTimeout;

	if ( eDebug )
	{
		CHECKPOINT;
	}

	GS_PutMsgQueue( UM_xQid, pTrrblUcmm );
	return NA_SUCCESS;
}

/*---------------------------------------------------------------------------
** MG_AddAppObject()
**---------------------------------------------------------------------------
*/
StatusType	MG_AddAppObject( NA_AddObj3ParamType *pAddObjParam, GS_MsgQueueType xReturnQueue, void *xUserHandle, BOOL8 fClientInfo )
{
	MR_RegistrationTrrblType	*pTrrbl;
	NA_AddObj3ParamType *pParam;


	/*----- Allocate RegistrationObjectRecord -----*/
	if( ( pParam = mg_AllocateRegObjRecs( pAddObjParam ) ) == NULL )
	{
		return( MR_ROUTING_TABLE_OVERFLOW );
	}

	/*----- Make RegistrationTribble -----*/
	pTrrbl = GS_NewTrrbl( MR_RegistrationTrrblType );
	pTrrbl->eRequest			= TREQ_REGISTER_OBJECT;
	pTrrbl->xReturnQueue		= xReturnQueue;
	pTrrbl->iClass				= pAddObjParam->iClassId;
	if( pAddObjParam->iMessageSize == 0 )
	{
		pTrrbl->iMessageSize	= CD_MAX_UNSCHEDULED_DATA_SIZE;
	}
	else
	{
		pTrrbl->iMessageSize	= pAddObjParam->iMessageSize;
	}
	pTrrbl->iClassNameLength	= pAddObjParam->iClassNameLength;
	pTrrbl->pClassName			= &( pParam->abClassName[0] );
	pTrrbl->pParam				= (void *)pParam;
	if( fClientInfo )
	{
		pTrrbl->pFunc		= MG_RxExplicit2;
	}
	else
	{
		pTrrbl->pFunc		= MG_RxExplicit;
	}
	pTrrbl->xUserHandle 	= xUserHandle;

	GS_PutMsgQueue( MR_xQid, pTrrbl );

	return( NA_SUCCESS );
}

/*---------------------------------------------------------------------------
** MG_AddAppObject3()
**---------------------------------------------------------------------------
*/
StatusType	MG_AddAppObject3( NA_AddObj3ParamType *pAddObjParam, GS_MsgQueueType xReturnQueue, void *xUserHandle )
{
	MR_RegistrationTrrblType	*pTrrbl;
	NA_AddObj3ParamType *pParam;


	/*----- Allocate RegistrationObjectRecord -----*/
	if( ( pParam = mg_AllocateRegObjRecs( pAddObjParam ) ) == NULL )
	{
		return( MR_ROUTING_TABLE_OVERFLOW );
	}

	/*----- Make RegistrationTribble -----*/
	pTrrbl = GS_NewTrrbl( MR_RegistrationTrrblType );
	pTrrbl->eRequest			= TREQ_REGISTER_LARGE_OBJECT;
	pTrrbl->xReturnQueue		= xReturnQueue;
	pTrrbl->iClass				= pAddObjParam->iClassId;
	pTrrbl->iMessageSize		= pAddObjParam->iMessageSize;
	pTrrbl->pParam				= (void *)pParam;
	pTrrbl->pFunc				= MG_RxExplicit3;
	pTrrbl->iClassNameLength	= pAddObjParam->iClassNameLength;
	pTrrbl->pClassName			= &( pParam->abClassName[0] );
	pTrrbl->xUserHandle 		= xUserHandle;

	GS_PutMsgQueue( MR_xQid, pTrrbl );

	return( NA_SUCCESS );
}

/*---------------------------------------------------------------------------
** MG_DelAppObject()
**---------------------------------------------------------------------------
*/
StatusType	MG_DelAppObject( NA_DelObjParamType *pDelObjParam, GS_MsgQueueType xReturnQueue, void *xUserHandle )
{
	MR_RegistrationTrrblType	*pTrrbl;

	/*----- Make RegistrationTribble -----*/
	pTrrbl = GS_NewTrrbl( MR_RegistrationTrrblType );
	pTrrbl->eRequest		= TREQ_DEREGISTER_OBJECT;
	pTrrbl->xReturnQueue	= xReturnQueue;
	pTrrbl->iClass			= pDelObjParam->iClassId;
	pTrrbl->xUserHandle 	= xUserHandle;

	GS_PutMsgQueue( MR_xQid, pTrrbl );

	return( NA_SUCCESS );
}

/*---------------------------------------------------------------------------
** MG_RespAddAppObject()
**---------------------------------------------------------------------------
*/
void	MG_RespAddAppObject( NA_AddObj3ParamType *pAddObjParam, StatusType eStatus )
{
	if( eStatus != NA_SUCCESS )
	{
		/*----- Error:Deallocate RegistrationObjectRecord -----*/
		mg_DeallocateRegObjRecs( pAddObjParam->iClassId );
	}
}

/*---------------------------------------------------------------------------
** MG_RespDelAppObject()
**---------------------------------------------------------------------------
*/
void	MG_RespDelAppObject( NA_DelObjParamType *pDelObjParam, StatusType eStatus )
{
	if( eStatus != NA_SUCCESS )
	{
		return;
	}
	/*----- Deallocate RegistrationObjectRecord -----*/
	mg_DeallocateRegObjRecs( pDelObjParam->iClassId );
}

/*---------------------------------------------------------------------------
** MG_MatchSrvCodeRegObjRecs()
**---------------------------------------------------------------------------
*/
BOOL8	MG_MatchSrvCodeRegObjRecs( UINT16 iServiceCode )
{
	mg_RegObjRecType	*pRegObjRec;

	pRegObjRec = mg_s.psActiveRegObjRecs;
	while( 1 )
	{
		if( ( pRegObjRec = pRegObjRec->pNext ) == mg_s.psActiveRegObjRecs )
		{
			return( FALSE );
		}
		else
		{
			if( pRegObjRec->xParam.iSrvcode == iServiceCode )
			{
				return( TRUE );
			}
		}
	}
}

/*------------------------------------------------------------------------------*/
/* MG_RxExplicit																*/
/*------------------------------------------------------------------------------*/
void MG_RxExplicit( void *pParam, GS_TrrblType *pTrrbl )
{

	CB_ComBufType*				pComBuf;
	NA_ExplicitSrvReqParamType	sExpSrvReqParam;
//	UINT16						iClientPathLength;
//	UINT8						abClientPath[20];
	UINT32						lNaHandleID = 0;
	CI_GoodReplyHeaderType		*pReply;
	UINT8						bService;
	NA_MessageType				na_msg;
	IOVector					vector[5];
	IOVector*					vectorPtr = vector;
	int 						vectorcount = 0;
	int 						peerAppID;
	BOOL8						fSendStatus;


	pComBuf = ( (CD_PacketTrrblType *)pTrrbl )->pComBuf;

	GS_GetSemaphore( CIP_SID_MG_EXPMSGSERVER_TBL );
	{
		while( mg_ExpMsgServerTbl[ lNaHandleID ].fUse == TRUE )
		{
			lNaHandleID++;
			/*----- Free lNaHandleID None -----*/
			if( lNaHandleID == MG_EXPSERVER_MSG_RESOURCES )
			{
				/*----- Error -----*/
				GS_PutSemaphore( CIP_SID_MG_EXPMSGSERVER_TBL );
				pReply	 = CB_GetDataPtrComBuf( pComBuf );
				bService = pReply->bService;
				CB_ClearComBuf( pComBuf );
				CI_PrependReplyHeader( pComBuf, bService, CI_GRC_NO_RESOURCE );

				/*----- Unroutable. Return the tribble back to the sender -----*/
				pTrrbl->eStatus = NA_RESOURCES_UNAVAILABLE;
				GS_ReturnTrrblCombuf( (CD_PacketTrrblType *)pTrrbl );
				return;
			}
		}
		mg_ExpMsgServerTbl[ lNaHandleID ].fUse = TRUE;
		mg_ExpMsgServerTbl[ lNaHandleID ].pTrrbl = (CD_PacketTrrblType *)pTrrbl;
	}
	GS_PutSemaphore( CIP_SID_MG_EXPMSGSERVER_TBL );

	/*----- vector[0]:ExplicitServerRequest Parameter -----*/
	sExpSrvReqParam.iClassID	= ( (CD_PacketTrrblType *)pTrrbl )->iClass;
	sExpSrvReqParam.iInstanceID = ( (CD_PacketTrrblType *)pTrrbl )->iInstance;
	sExpSrvReqParam.lNaHandle	= lNaHandleID;

	vectorPtr->iov_len	= sizeof(NA_ExplicitSrvReqParamType);
	vectorPtr->iov_base = (void*)(&sExpSrvReqParam);
	vectorPtr++;
	vectorcount++;

	/*----- vector[1]:ExplicitMessage -----*/
	vectorPtr->iov_len	= CB_GetDataSizeComBuf ( pComBuf );
	vectorPtr->iov_base = (void*)CB_GetDataPtrComBuf( pComBuf );
	vectorPtr++;
	vectorcount++;

	/*----- na_msg -----*/
	na_msg.lMsghead 	= 0;
	na_msg.appID		= CIPApp_getAppIDByName( gNaAppHandle, "NA_TASK" );
	na_msg.iSrvcode 	= ( (NA_AddObj3ParamType *)pParam )->iSrvcode;
	na_msg.pComBuf		= NULL;
	na_msg.iRespsts 	= NA_SUCCESS;

	/*----- Send Data -----*/
	peerAppID	= ( (NA_AddObj3ParamType *)pParam )->lAppID;
	fSendStatus = CIPApp_sendData( gNaAppHandle, peerAppID, &na_msg, vector, vectorcount, CIPAPP_EVENTID_TYPE_EXPMSG, FALSE );
	if( fSendStatus != TRUE )
	{
		/*----- Error -----*/
		GS_GetSemaphore( CIP_SID_MG_EXPMSGSERVER_TBL );
		{
			mg_ExpMsgServerTbl[ lNaHandleID ].fUse = FALSE;
			mg_ExpMsgServerTbl[ lNaHandleID ].pTrrbl = NULL;
		}
		GS_PutSemaphore( CIP_SID_MG_EXPMSGSERVER_TBL );

		/*----- Unroutable. Return the tribble back to the sender -----*/
		pReply	 = CB_GetDataPtrComBuf( pComBuf );
		bService = pReply->bService;
		CB_ClearComBuf( pComBuf );
		CI_PrependReplyHeader( pComBuf, bService, CI_GRC_NO_RESOURCE );
		pTrrbl->eStatus = NA_RESOURCES_UNAVAILABLE;
		GS_ReturnTrrblCombuf( (CD_PacketTrrblType *)pTrrbl );
	}

	return;
}

/*------------------------------------------------------------------------------*/
/* MG_RxExplicit2																*/
/*------------------------------------------------------------------------------*/
void MG_RxExplicit2( void *pParam, GS_TrrblType *pTrrbl )
{

	CB_ComBufType*				pComBuf;
	NA_ExplicitSrvReqParamType	sExpSrvReqParam;
#if 0
	UINT16						iClientPathLength;
	UINT8						abClientPath[20];
#endif
	UINT32						lNaHandleID = 0;
	CI_GoodReplyHeaderType		*pReply;
	UINT8						bService;
	NA_MessageType				na_msg;
	IOVector					vector[5];
	IOVector*					vectorPtr = vector;
	int 						vectorcount = 0;
	int 						peerAppID;
	BOOL8						fSendStatus;

	pComBuf = ( (CD_PacketTrrblType *)pTrrbl )->pComBuf;

	GS_GetSemaphore( CIP_SID_MG_EXPMSGSERVER_TBL );
	{
		while( mg_ExpMsgServerTbl[ lNaHandleID ].fUse == TRUE )
		{
			lNaHandleID++;
			/*----- Free lNaHandleID None -----*/
			if( lNaHandleID == MG_EXPSERVER_MSG_RESOURCES )
			{
				/*----- Error -----*/
				GS_PutSemaphore( CIP_SID_MG_EXPMSGSERVER_TBL );
				pReply	 = CB_GetDataPtrComBuf( pComBuf );
				bService = pReply->bService;
				CB_ClearComBuf( pComBuf );
				CI_PrependReplyHeader( pComBuf, bService, CI_GRC_NO_RESOURCE );

				/*----- Unroutable. Return the tribble back to the sender -----*/
				pTrrbl->eStatus = NA_RESOURCES_UNAVAILABLE;
				GS_ReturnTrrblCombuf( (CD_PacketTrrblType *)pTrrbl );
				return;
			}
		}
		mg_ExpMsgServerTbl[ lNaHandleID ].fUse = TRUE;
		mg_ExpMsgServerTbl[ lNaHandleID ].pTrrbl = (CD_PacketTrrblType *)pTrrbl;
	}
	GS_PutSemaphore( CIP_SID_MG_EXPMSGSERVER_TBL );

	/*----- vector[0]:ExplicitServerRequest Parameter -----*/
	sExpSrvReqParam.iClassID	= ( (CD_PacketTrrblType *)pTrrbl )->iClass;
	sExpSrvReqParam.iInstanceID = ( (CD_PacketTrrblType *)pTrrbl )->iInstance;
	sExpSrvReqParam.lNaHandle	= lNaHandleID;
	vectorPtr->iov_len = sizeof(NA_ExplicitSrvReqParamType);
	vectorPtr->iov_base = (void*)(&sExpSrvReqParam);
	vectorPtr++;
	vectorcount++;

	/*----- vector[1]:ExplicitMessage -----*/
	vectorPtr->iov_len	= CB_GetDataSizeComBuf ( pComBuf );
	vectorPtr->iov_base = (void*)CB_GetDataPtrComBuf( pComBuf );
	vectorPtr++;
	vectorcount++;
#if 0
	/*----- vector[2]:ClientPath -----*/
	iClientPathLength = CI_PhyMacToNetworkId(
							( UINT8 )( ( (CD_PacketTrrblType *)pTrrbl )->iPort ),
							( (CD_PacketTrrblType *)pTrrbl )->lMacId,
							(UINT8 *)(&abClientPath[0])
						);
	vectorPtr->iov_len	= iClientPathLength;
	vectorPtr->iov_base = (void*)(&abClientPath[0]);
	vectorPtr++;
	vectorcount++;
#endif
	/*----- na_msg -----*/
	na_msg.lMsghead 	= 0;
	na_msg.appID		= CIPApp_getAppIDByName( gNaAppHandle, "NA_TASK" );
	na_msg.iSrvcode 	= ( (NA_AddObj3ParamType *)pParam )->iSrvcode;
	na_msg.pComBuf		= NULL;
	na_msg.iRespsts 	= NA_SUCCESS;

	/*----- Send Data -----*/
	peerAppID	= ( (NA_AddObj3ParamType *)pParam )->lAppID;
	fSendStatus = CIPApp_sendData( gNaAppHandle, peerAppID, &na_msg, vector, vectorcount, CIPAPP_EVENTID_TYPE_EXPMSG, FALSE );
	if( fSendStatus != TRUE )
	{
		/*----- Error -----*/
		GS_GetSemaphore( CIP_SID_MG_EXPMSGSERVER_TBL );
		{
			mg_ExpMsgServerTbl[ lNaHandleID ].fUse = FALSE;
			mg_ExpMsgServerTbl[ lNaHandleID ].pTrrbl = NULL;
		}
		GS_PutSemaphore( CIP_SID_MG_EXPMSGSERVER_TBL );

		/*----- Unroutable. Return the tribble back to the sender -----*/
		pReply	 = CB_GetDataPtrComBuf( pComBuf );
		bService = pReply->bService;
		CB_ClearComBuf( pComBuf );
		CI_PrependReplyHeader( pComBuf, bService, CI_GRC_NO_RESOURCE );
		pTrrbl->eStatus = NA_RESOURCES_UNAVAILABLE;
		GS_ReturnTrrblCombuf( (CD_PacketTrrblType *)pTrrbl );
	}

	return;
}

/*------------------------------------------------------------------------------*/
/* MG_RxExplicit3																*/
/*------------------------------------------------------------------------------*/
void MG_RxExplicit3( void *pParam, GS_TrrblType *pTrrbl )
{
	CB_ComBufType*				pComBuf;
	NA_ExplicitSrvReqParam3Type sLSizeExpSrvReqParam;
#if 0
	UINT16						iClientPathLength;
	UINT8						abClientPath[20];
#endif
	UINT32						lNaHandleID = 0;
	CI_GoodReplyHeaderType		*pReply;
	UINT8						bService;
	NA_MessageType				na_msg;
	IOVector					vector[5];
	IOVector*					vectorPtr = vector;
	int 						vectorcount = 0;
	int 						peerAppID;
	BOOL8						fSendStatus;

	pComBuf = ( (CD_PacketTrrblType *)pTrrbl )->pComBuf;

	GS_GetSemaphore( CIP_SID_MG_EXPMSGSERVER_TBL );
	{
		while( mg_ExpMsgServerTbl[ lNaHandleID ].fUse == TRUE )
		{
			lNaHandleID++;
			/*----- Free lNaHandleID None -----*/
			if( lNaHandleID == MG_EXPSERVER_MSG_RESOURCES )
			{
				/*----- Error -----*/
				GS_PutSemaphore( CIP_SID_MG_EXPMSGSERVER_TBL );
				pReply	 = CB_GetDataPtrComBuf( pComBuf );
				bService = pReply->bService;
				CB_ClearComBuf( pComBuf );
				CI_PrependReplyHeader( pComBuf, bService, CI_GRC_NO_RESOURCE );

				/*----- Unroutable. Return the tribble back to the sender -----*/
				pTrrbl->eStatus = NA_RESOURCES_UNAVAILABLE;
				GS_ReturnTrrblCombuf( (CD_PacketTrrblType *)pTrrbl );
				return;
			}
		}
		mg_ExpMsgServerTbl[ lNaHandleID ].fUse = TRUE;
		mg_ExpMsgServerTbl[ lNaHandleID ].pTrrbl = (CD_PacketTrrblType *)pTrrbl;
	}
	GS_PutSemaphore( CIP_SID_MG_EXPMSGSERVER_TBL );

	/*----- vector[0]:ExplicitServerRequest Parameter -----*/
	sLSizeExpSrvReqParam.iClassID			= ( (CD_PacketTrrblType *)pTrrbl )->iClass;
	sLSizeExpSrvReqParam.iInstanceID		= ( (CD_PacketTrrblType *)pTrrbl )->iInstance;
	sLSizeExpSrvReqParam.iExplicitMaxSize	= ( (CD_PacketTrrblType *)pTrrbl )->iExplicitMaxSize;
	sLSizeExpSrvReqParam.lNaHandle			= lNaHandleID;
	vectorPtr->iov_len	= sizeof(NA_ExplicitSrvReqParam3Type);
	vectorPtr->iov_base = (void*)(&sLSizeExpSrvReqParam);
	vectorPtr++;
	vectorcount++;

	/*----- vector[1]:ExplicitMessage -----*/
	vectorPtr->iov_len	= CB_GetDataSizeComBuf ( pComBuf );
	vectorPtr->iov_base = (void*)CB_GetDataPtrComBuf( pComBuf );
	vectorPtr++;
	vectorcount++;

#if 0
	/*----- vector[2]:ClientPath -----*/
	iClientPathLength = CI_PhyMacToNetworkId(
							( UINT8 )( ( (CD_PacketTrrblType *)pTrrbl )->iPort ),
							( (CD_PacketTrrblType *)pTrrbl )->lMacId,
							(UINT8 *)(&abClientPath[0])
						);
	vectorPtr->iov_len	= iClientPathLength;
	vectorPtr->iov_base = (void*)(&abClientPath[0]);
	vectorPtr++;
	vectorcount++;
#endif

	/*----- na_msg -----*/
	na_msg.lMsghead 	= 0;
	na_msg.appID		= CIPApp_getAppIDByName( gNaAppHandle, "NA_TASK" );
	na_msg.iSrvcode 	= ( (NA_AddObj3ParamType *)pParam )->iSrvcode;
	na_msg.pComBuf		= NULL;
	na_msg.iRespsts 	= NA_SUCCESS;

	/*----- Send Data -----*/
	peerAppID	= ( (NA_AddObj3ParamType *)pParam )->lAppID;
	fSendStatus = CIPApp_sendData( gNaAppHandle, peerAppID, &na_msg, vector, vectorcount, CIPAPP_EVENTID_TYPE_EXPMSG, FALSE );
	if( fSendStatus != TRUE )
	{
		/*----- Error -----*/
		GS_GetSemaphore( CIP_SID_MG_EXPMSGSERVER_TBL );
		{
			mg_ExpMsgServerTbl[ lNaHandleID ].fUse = FALSE;
			mg_ExpMsgServerTbl[ lNaHandleID ].pTrrbl = NULL;
		}
		GS_PutSemaphore( CIP_SID_MG_EXPMSGSERVER_TBL );

		/*----- Unroutable. Return the tribble back to the sender -----*/
		pReply	 = CB_GetDataPtrComBuf( pComBuf );
		bService = pReply->bService;
		CB_ClearComBuf( pComBuf );
		CI_PrependReplyHeader( pComBuf, bService, CI_GRC_NO_RESOURCE );
		pTrrbl->eStatus = NA_RESOURCES_UNAVAILABLE;
		GS_ReturnTrrblCombuf( (CD_PacketTrrblType *)pTrrbl );
	}

	return;
}

/*------------------------------------------------------------------------------*/
/*	MG_RespRxExplicit															*/
/*------------------------------------------------------------------------------*/
void MG_RespRxExplicit( UINT32 lNaHandleID, UINT8* pExpMsgData, UINT16 iExpMsgDataSize )
{
	CB_ComBufType*		pRespExpMsgComBuf = NULL;
	CD_PacketTrrblType	*pTrrbl;
//	UINT8				bServiceCode;

	/*----- Get CommunicationDriver Packet Tribble -----*/
	if( lNaHandleID <= MG_EXPSERVER_MSG_RESOURCES )
	{
		GS_GetSemaphore( CIP_SID_MG_EXPMSGSERVER_TBL );
		{
			if( mg_ExpMsgServerTbl[ lNaHandleID ].fUse == TRUE )
			{
				pTrrbl = mg_ExpMsgServerTbl[ lNaHandleID ].pTrrbl;
				mg_ExpMsgServerTbl[ lNaHandleID ].fUse = FALSE;
				mg_ExpMsgServerTbl[ lNaHandleID ].pTrrbl = NULL;
			}
			else
			{
				pTrrbl = NULL;
				CHECKPOINT;
			}
		}
		GS_PutSemaphore( CIP_SID_MG_EXPMSGSERVER_TBL );
	}
	else
	{
		CHECKPOINT;
	}

	/*----- Set Responce ExplicitMessage to ComBuf -----*/
	if( pTrrbl != NULL )
	{
		if( iExpMsgDataSize != 0 )
		{
			if( iExpMsgDataSize <= pTrrbl->iExplicitMaxSize )
			{
				if( pTrrbl->pComBuf != NULL )
				{
					pRespExpMsgComBuf = CB_TradeForBiggerClear( pTrrbl->pComBuf, iExpMsgDataSize );
					if( pRespExpMsgComBuf != NULL )
					{
						CB_PrependComBuf( pRespExpMsgComBuf, pExpMsgData, iExpMsgDataSize );
					}
					else
					{
						CB_DeleteComBuf( pTrrbl->pComBuf );
					}
				}
			}
			else
			{
				if( pTrrbl->pComBuf != NULL )
				{
					CB_DeleteComBuf( pTrrbl->pComBuf );
				}
			}
		}
		else
		{
			if( pTrrbl->pComBuf != NULL )
			{
				CB_DeleteComBuf( pTrrbl->pComBuf );
			}
		}

		/*----- Set RespExpMsgComBuf Pointer to Packet Tribble -----*/
		pTrrbl->pComBuf = pRespExpMsgComBuf;

		/*----- Send Tribble to ReturnQueue -----*/
		GS_ReturnTrrblCombuf( pTrrbl );
	}

	return;

}

/*---------------------------------------------------------------------------
** MG_FindC3ExpMsgRecordList()
**---------------------------------------------------------------------------
*/
MG_C3ExpMsgRecordListType* MG_FindC3ExpMsgRecordList( UINT16 iRecordID, BOOL8 fConnRecUse )
{
	MG_C3ExpMsgRecordListType  *pC3ExpMsgRecordList;
	UINT16					   iCheckRecordID;

	/*----- Get Next record pointer -----*/
	pC3ExpMsgRecordList = mg_C3ExpMsgRecordListQueue.xActiveQueueC3ExpMsgRecordList.pNext;
	/*
	** Find Msg record which has same Sequence count as requested one.
	*/
	while( (void *)( pC3ExpMsgRecordList ) != &mg_C3ExpMsgRecordListQueue.xActiveQueueC3ExpMsgRecordList )
	{
		if( fConnRecUse == TRUE )
		{
			iCheckRecordID = pC3ExpMsgRecordList->iConnectionHandle;
		}
		else
		{
			iCheckRecordID = pC3ExpMsgRecordList->iTransportId;
		}
		if( iCheckRecordID == iRecordID )
		{
			return( pC3ExpMsgRecordList );
		}
		pC3ExpMsgRecordList = pC3ExpMsgRecordList->pNext;
	}
	return( NULL );
}

/*---------------------------------------------------------------------------*/
/* MG_AllocateC3ExpMsgRecordList()											 */
/*---------------------------------------------------------------------------*/
MG_C3ExpMsgRecordListType* MG_AllocateC3ExpMsgRecordList( UINT16 iPortID, UINT32 lMacID, UINT16 iRecordID, UINT16 iTransportID, void* xUserHandle )
{
	MG_C3ExpMsgRecordListType	*pC3ExpMsgRecordList;
	UINT16						i;

	GS_GetSemaphore( CIP_SID_MG_FREE_MESSAGE_RECORD_LIST );
	{
		if( ( pC3ExpMsgRecordList = mg_C3ExpMsgRecordListQueue.psFreeQueueC3ExpMsgRecordList ) == NULL )
		{
			GS_PutSemaphore( CIP_SID_MG_FREE_MESSAGE_RECORD_LIST );
			return( NULL );
		}
		mg_C3ExpMsgRecordListQueue.psFreeQueueC3ExpMsgRecordList = pC3ExpMsgRecordList->pNext;
	}
	GS_PutSemaphore( CIP_SID_MG_FREE_MESSAGE_RECORD_LIST );

	pC3ExpMsgRecordList->mg_C3ExpMsgRecordQueue.psFreeQueueC3ExpMsgRecord = NULL;
	for( i = 0 ; i < MG_EXPMSG_LIMIT_PER_CONNECTION ; i++ )
	{
		pC3ExpMsgRecordList->mg_C3ExpMsgRecord[ i ].lAPPHandle		= 0;
		pC3ExpMsgRecordList->mg_C3ExpMsgRecord[ i ].iSequenceCount	= 0;
		pC3ExpMsgRecordList->mg_C3ExpMsgRecord[ i ].xUserHandle 	= NULL;
		pC3ExpMsgRecordList->mg_C3ExpMsgRecord[ i ].pNext = pC3ExpMsgRecordList->mg_C3ExpMsgRecordQueue.psFreeQueueC3ExpMsgRecord;
		pC3ExpMsgRecordList->mg_C3ExpMsgRecordQueue.psFreeQueueC3ExpMsgRecord = &pC3ExpMsgRecordList->mg_C3ExpMsgRecord[ i ];
	}
	LQ_InitDoubleLinkQueue( &pC3ExpMsgRecordList->mg_C3ExpMsgRecordQueue.xActiveQueueC3ExpMsgRecord );

	pC3ExpMsgRecordList->iLastSequenceCount = 1;
	pC3ExpMsgRecordList->fSequenceCountWrapped = FALSE;
	pC3ExpMsgRecordList->iPortId			= iPortID;
	pC3ExpMsgRecordList->lMacId 			= lMacID;
	pC3ExpMsgRecordList->iConnectionHandle	= iRecordID;
	pC3ExpMsgRecordList->iTransportId		= iTransportID;
	pC3ExpMsgRecordList->xOpenUserHandle	= xUserHandle;

	GS_GetSemaphore( CIP_SID_MG_ACTIVE_MESSAGE_RECORD_LIST );
	{
		LQ_PutDoubleLinkQueue( &mg_C3ExpMsgRecordListQueue.xActiveQueueC3ExpMsgRecordList, pC3ExpMsgRecordList );
	}
	GS_PutSemaphore( CIP_SID_MG_ACTIVE_MESSAGE_RECORD_LIST );

	return( pC3ExpMsgRecordList );
}

/*---------------------------------------------------------------------------*/
/* MG_DeallocateC3ExpMsgRecordList()										 */
/*---------------------------------------------------------------------------*/
void MG_DeallocateC3ExpMsgRecordList( UINT16 iRecordID )
{
	NA_MessageType				*na_msg;
	mg_C3ExpMsgRecordType		*pC3ExpMsgRecord;
    MG_C3ExpMsgRecordListType   *pC3ExpMsgRecordList = NULL;
	/*----- Remove C3ExpMsgRecordList from ActiveQueue -----*/
	GS_GetSemaphore( CIP_SID_MG_ACTIVE_MESSAGE_RECORD_LIST );
	{
		pC3ExpMsgRecordList = MG_FindC3ExpMsgRecordList( iRecordID, TRUE );
		if( pC3ExpMsgRecordList != NULL )
		{
			LQ_RemoveDoubleLinkQueue( pC3ExpMsgRecordList );

			/*----- Initialize C3ExpMsgRecordQueue -----*/
			pC3ExpMsgRecord = pC3ExpMsgRecordList->mg_C3ExpMsgRecordQueue.xActiveQueueC3ExpMsgRecord.pNext;
			while( (void *)( pC3ExpMsgRecord ) != &(pC3ExpMsgRecordList->mg_C3ExpMsgRecordQueue.xActiveQueueC3ExpMsgRecord) )
			{
				if( pC3ExpMsgRecord->xUserHandle != NULL )
				{
					na_msg = (NA_MessageType *)pC3ExpMsgRecord->xUserHandle;
					if( na_msg->pComBuf != NULL )
					{
						CB_DeleteComBuf( (CB_ComBufType *)na_msg->pComBuf );
						na_msg->pComBuf = NULL;
					}
					free( na_msg );
					pC3ExpMsgRecord->xUserHandle = NULL;
				}
				pC3ExpMsgRecord = pC3ExpMsgRecord->pNext;
			}
		}
	}
	GS_PutSemaphore( CIP_SID_MG_ACTIVE_MESSAGE_RECORD_LIST );

	if( pC3ExpMsgRecordList != NULL )
	{
		/*----- Deallocate C3ExpMsgRecordListQueue -----*/
		GS_GetSemaphore( CIP_SID_MG_FREE_MESSAGE_RECORD_LIST );
		{
			pC3ExpMsgRecordList->pNext = mg_C3ExpMsgRecordListQueue.psFreeQueueC3ExpMsgRecordList;
			mg_C3ExpMsgRecordListQueue.psFreeQueueC3ExpMsgRecordList = pC3ExpMsgRecordList;
		}
		GS_PutSemaphore( CIP_SID_MG_FREE_MESSAGE_RECORD_LIST );
	}
	return;
}

/*------------------------------------------------------------------------------*/
/*	MG_C3ConnectionOpen 														*/
/*------------------------------------------------------------------------------*/
StatusType MG_C3ConnectionOpen(NA_C3ConnectionOpenParamType* psNA_C3ConnectionOpenParam , GS_MsgQueueType xReturnQueue , void* xUserHandle)
{
	CM_OriginateTrrblType*	pTrrbl			= NULL;
	StatusType				eStatus 		= NA_SUCCESS;
	UINT16					iPort			= 0;
	UINT32					lDestMac		= 0;
	UINT16					iBridgeCount	= 0;
	UINT8*					pbPath;
	UINT16					iPathSize;
	UINT32					lTimeout		= 0;
	UINT8					mr_RoutePath[4] = {0x20,0x02,0x24,0x01};
	UINT8*					pmr_RoutePath	= mr_RoutePath;
	CB_ComBufType*			pConnectionPath = NULL;

	/*----- ConnectionPath Size -----*/
	iPathSize = CB_GetDataSizeComBuf( (CB_ComBufType *)psNA_C3ConnectionOpenParam->pTargetPath );
	/* if( ( iPathSize + sizeof(mr_RoutePath) ) <= 510 ) */
	if( ( iPathSize + sizeof(mr_RoutePath) ) <= ( UCHAR_MAX << 1 ) ) /* bPathSize:8bit 255Word) = 510Byte UCHAR_MAX = 255 */
	{
		if( iPathSize != 0 )
		{
			eStatus = mg_TargetBuild( &iPort, &lDestMac, (CB_ComBufType *)psNA_C3ConnectionOpenParam->pTargetPath, FALSE );

			iBridgeCount = CI_BridgeCountCalc(
								CB_GetDataSizeComBuf( (CB_ComBufType *)psNA_C3ConnectionOpenParam->pTargetPath ),
								(UINT8 *)CB_GetDataPtrComBuf( (CB_ComBufType *)psNA_C3ConnectionOpenParam->pTargetPath )
								) - 1;		/* "1" : Bridge count to next node	*/
			lTimeout = ( (UINT32)iBridgeCount * CD_MAX_UCMM_TIMEOUT );
		}
		else
		{
			eStatus = mg_TargetBuild( &iPort, &lDestMac, NULL, FALSE );
		}
		lTimeout += (UINT32)CD_p[ iPort ].nUCMMTimeout + ( ( psNA_C3ConnectionOpenParam->lRpi << 2 ) / 1000 );

		if( eStatus == NA_SUCCESS )
		{
			/*----- Add RoutePath(MessageRouter) to ConnectionPath -----*/
			pConnectionPath = CB_NewComBuf( iPathSize + sizeof(mr_RoutePath) );
			if( pConnectionPath != NULL )
			{
				CB_PrependComBuf( pConnectionPath, pmr_RoutePath, sizeof(mr_RoutePath) );
				CB_PrependComBuf( pConnectionPath, CB_GetDataPtrComBuf( (CB_ComBufType *)psNA_C3ConnectionOpenParam->pTargetPath ), iPathSize );
				CB_DeleteComBuf( (CB_ComBufType *)psNA_C3ConnectionOpenParam->pTargetPath );
				psNA_C3ConnectionOpenParam->pTargetPath = (NaComBufType*)pConnectionPath;

				pbPath = CB_GetDataPtrComBuf( (CB_ComBufType *)psNA_C3ConnectionOpenParam->pTargetPath );

				/*----- Make ConnectionOpen OriginateTribble -----*/
				pTrrbl = GS_NewTrrbl( CM_OriginateTrrblType );
				if( pTrrbl	!= NULL )
				{
					UC_SetMem( (UINT8*)pTrrbl, 0, sizeof( CM_OriginateTrrblType ) );
					pTrrbl->eRequest			= TREQ_ORIG_OPEN_CONNECTION;
					pTrrbl->xReturnQueue		= xReturnQueue;
					pTrrbl->eStatus 			= eStatus;
					pTrrbl->xUserHandle 		= xUserHandle;

					pTrrbl->iPortId 			= iPort;
					pTrrbl->lMacId				= lDestMac;

					pTrrbl->bTimeoutMult		= CM_TM_CLASS3CLIENT_DEFAULT;
					pTrrbl->bClassTrigger		= CM_TCT_SERVER | CM_TCT_TRIGGER_APP | CM_TCT_CLASS_3;
					UC_lTObSwap( &pTrrbl->lLeOTRpi[0] ,psNA_C3ConnectionOpenParam->lRpi );
					pTrrbl->iLeOTParams 		= UC_iTOiLe( CM_CP_TYPE_POINT | CM_CP_VARIABLE_SIZE | ( psNA_C3ConnectionOpenParam->iConnectionSize & CM_FO_MAX_CONNECTION_SIZE ) );
					UC_lTObSwap( &pTrrbl->lLeTORpi[0] ,psNA_C3ConnectionOpenParam->lRpi );
					pTrrbl->iLeTOParams 		= pTrrbl->iLeOTParams;
#ifdef	CM_USE_LARGE_FOPEN
					pTrrbl->iConnectSizeOT		= psNA_C3ConnectionOpenParam->iConnectionSize + CM_SEQUENCE_COUNT_SIZE;
					pTrrbl->iConnectSizeTO		= psNA_C3ConnectionOpenParam->iConnectionSize + CM_SEQUENCE_COUNT_SIZE;
					if( ( pTrrbl->iConnectSizeOT > CM_FO_MAX_CONNECTION_SIZE ) || ( pTrrbl->iConnectSizeTO > CM_FO_MAX_CONNECTION_SIZE ) )
					{
						pTrrbl->fLargeForwardOpen	= TRUE;
					}
					else
					{
						pTrrbl->fLargeForwardOpen	= FALSE;
					}
#endif
					pTrrbl->bPathSize			= (UINT8)( ( iPathSize + sizeof(mr_RoutePath) ) >> 1 );
					pTrrbl->paiLePath			= (LeUINT16*)( pbPath );
					pTrrbl->iClass				= NA_SRV_TASK_CLASS;
					pTrrbl->lForwardOpenCloseTimeout = lTimeout;
					pTrrbl->lUserTimeout		= ( ( psNA_C3ConnectionOpenParam->lRpi << 2 ) / 1000 );
                    pTrrbl->bOpenPathSizeWord	= pTrrbl->bPathSize;
					GS_PutMsgQueue( CM_xQid, pTrrbl );
				}
				else
				{
					eStatus = NA_RESOURCES_UNAVAILABLE ;
				}
			}
			else
			{
				eStatus = NA_RESOURCES_UNAVAILABLE ;
			}
		}
	}
	else
	{
		eStatus = NA_BAD_PATH;
	}

	if( eStatus != NA_SUCCESS )
	{
		if( pConnectionPath != NULL )
		{
			CB_DeleteComBuf( (CB_ComBufType*)pConnectionPath );
			psNA_C3ConnectionOpenParam->pTargetPath = NULL;   /* 2008/06/09 psNA_C3ConnectionOpenParam->pTargetPath = pConnectionPathのため、Delete後はNULLにする必要あり */
		}
	}
	return( eStatus );
}

/*------------------------------------------------------------------------------*/
/* MG_C3ConnectionClose 														*/
/*------------------------------------------------------------------------------*/
StatusType MG_C3ConnectionClose( NA_C3ConnectionCloseParamType* psNA_C3ConnectionCloseParam , GS_MsgQueueType xReturnQueue , void* xUserHandle )
{
	CM_OriginateTrrblType*		pTrrbl				= NULL;
//	CM_ConnectionRecordType*	psConnectionRecord	= NULL;
	UINT8*						pbPath;
	UINT16						iPathSize;
	StatusType					eStatus 			= NA_SUCCESS;
	UINT8						mr_RoutePath[4] 	= {0x20,0x02,0x24,0x01};
	UINT8*						pmr_RoutePath		= mr_RoutePath;
	CB_ComBufType*				pConnectionPath 	= NULL;
/*	CB_ComBufType*				pOpenReqComBuf		= NULL; */
//	NA_MessageType* 			na_msg;

	/*----- Get ConnectionRecord -----*/
	/* debug *//*printf("MG_C3ConnectionClose ConnectionID = %d\n",psNA_C3ConnectionCloseParam->iConnectionHandle); */
	/*----- ConnectionPath Size -----*/
	iPathSize = CB_GetDataSizeComBuf( (CB_ComBufType *)psNA_C3ConnectionCloseParam->pTargetPath );
	if( ( iPathSize + sizeof(mr_RoutePath) ) <= 510 )
	{
		/*----- Add RoutePath(MessageRouter) to ConnectionPath -----*/
		pConnectionPath = CB_NewComBuf( iPathSize + sizeof(mr_RoutePath) );
		if( pConnectionPath  != NULL )
		{
			CB_PrependComBuf( pConnectionPath, pmr_RoutePath, sizeof(mr_RoutePath) );
			CB_PrependComBuf( pConnectionPath, CB_GetDataPtrComBuf( (CB_ComBufType *)psNA_C3ConnectionCloseParam->pTargetPath ), iPathSize );
			CB_DeleteComBuf( (CB_ComBufType *)psNA_C3ConnectionCloseParam->pTargetPath );
			psNA_C3ConnectionCloseParam->pTargetPath = (NaComBufType*)pConnectionPath ;

			pbPath = CB_GetDataPtrComBuf( (CB_ComBufType *)psNA_C3ConnectionCloseParam->pTargetPath );

			/*----- Make ConnectionClose OriginateTribble -----*/
			pTrrbl = GS_NewTrrbl( CM_OriginateTrrblType );
			if( pTrrbl != NULL )
			{
				UC_SetMem( (UINT8*)pTrrbl, 0, sizeof( CM_OriginateTrrblType ) );
				pTrrbl->eRequest			= TREQ_ORIG_CLOSE_CONNECTION;
				pTrrbl->xReturnQueue		= xReturnQueue;
				pTrrbl->eStatus 			= NA_SUCCESS;
				pTrrbl->xUserHandle 		= xUserHandle;
				pTrrbl->iRecordId			= psNA_C3ConnectionCloseParam->iConnectionHandle;

				pTrrbl->bPathSize			= (UINT8)( ( iPathSize + sizeof(mr_RoutePath) ) >> 1 );
				pTrrbl->paiLePath			= (LeUINT16 *)( pbPath );
				pTrrbl->paiLeConfig1		= NULL;
				pTrrbl->paiLeConfig2		= NULL;
				pTrrbl->fIssueForwardClose	= TRUE;
                pTrrbl->bClosePathSizeWord	= pTrrbl->bPathSize;
				GS_PutMsgQueue( CM_xQid, pTrrbl );
				eStatus = NA_SUCCESS;
			}
			else
			{
				eStatus = NA_RESOURCES_UNAVAILABLE;
			}
		}
		else
		{
			eStatus = NA_RESOURCES_UNAVAILABLE;
		}
	}
	else
	{
		eStatus = NA_INVALID_CONNECTION_PATH;
	}
	if( eStatus != NA_SUCCESS )
	{
		if( pConnectionPath != NULL )
		{
			CB_DeleteComBuf( (CB_ComBufType*)pConnectionPath );
			psNA_C3ConnectionCloseParam->pTargetPath = NULL;   /* 2008/06/09 psNA_C3ConnectionCloseParam->pTargetPath = pConnectionPathのため、Delete後はNULLにする必要あり */
		}
	}
	return( eStatus );
}

/*------------------------------------------------------------------------------*/
/* MG_C3ClientMessageSend														*/
/*------------------------------------------------------------------------------*/
StatusType MG_C3ClientMessageSend( NA_C3MessageParamType* psNA_C3MessageSendParam , GS_MsgQueueType xReturnQueue , void* xUserHandle )
{

	CD_PacketTrrblType* 		pTrrbl				= NULL;
	MG_C3ExpMsgRecordListType*	pC3ExpMsgRecordList = NULL;
	mg_C3ExpMsgRecordType*		pC3ExpMsgRecord 	= NULL;
	StatusType					eStatus 			= NA_SUCCESS;
	UINT16						iExpMsgSize;

	/*----- ExplicitMessageSize Check-----*/
	iExpMsgSize = CB_GetDataSizeComBuf( (CB_ComBufType *)psNA_C3MessageSendParam->pMessage );
	if( iExpMsgSize >= 6 ) /* ServiceCode(1Byte) + IOISize(1Byte) + ClassID(2Byte) + InstanceID(2Byte) */
	{
		pTrrbl = GS_NewTrrbl( CD_PacketTrrblType );
		if( pTrrbl != NULL )
		{
			/*----- Tribble Header -----*/
			pTrrbl->eRequest					= TREQ_TX_CLASS3_PACKET;
			pTrrbl->xReturnQueue				= xReturnQueue;
			pTrrbl->pComBuf 					= (CB_ComBufType*)psNA_C3MessageSendParam->pMessage;

			/*----- Connection Parameter -----*/
			pTrrbl->fFixed						= FALSE;
			pTrrbl->fOpenCIPConnection			= FALSE;
			pTrrbl->fCloseCIPConnection 		= FALSE;

			GS_GetSemaphore( CIP_SID_MG_ACTIVE_MESSAGE_RECORD_LIST );
			{
				/*----- Get MessageRecordList-----*/
				pC3ExpMsgRecordList = MG_FindC3ExpMsgRecordList( psNA_C3MessageSendParam->iConnectionHandle, TRUE );
				if( pC3ExpMsgRecordList != NULL )
				{
	 				if( iExpMsgSize <= CD_p[ pC3ExpMsgRecordList->iPortId ].iPortSize - 2 ) /* 2 = SequesceCountSize */
	 				{
						pTrrbl->iPort		= pC3ExpMsgRecordList->iPortId;
						pTrrbl->iTransport 	= pC3ExpMsgRecordList->iTransportId;
						pTrrbl->lMacId		= pC3ExpMsgRecordList->lMacId;

						/*----- make MessageRecord -----*/
						pC3ExpMsgRecord = mg_AllocateC3ExpMsgRecord( pC3ExpMsgRecordList );
						if( pC3ExpMsgRecord != NULL )
						{
							pC3ExpMsgRecord->lAPPHandle			= psNA_C3MessageSendParam->lAppHandle;
							pC3ExpMsgRecord->xUserHandle		= xUserHandle;
							pC3ExpMsgRecord->lMessageID			= psNA_C3MessageSendParam->messageParamID;
							pC3ExpMsgRecord->iSequenceCount 	= mg_SelectSequenceCount( pC3ExpMsgRecordList );

							pTrrbl->discern.Generic.iLeSeqCount = UC_iTOiLe( pC3ExpMsgRecord->iSequenceCount );
							LQ_PutDoubleLinkQueue( &pC3ExpMsgRecordList->mg_C3ExpMsgRecordQueue.xActiveQueueC3ExpMsgRecord , pC3ExpMsgRecord );
           				}
           				else
           				{
							eStatus = NA_RESOURCES_UNAVAILABLE;
						}
					}
					else
					{
                       	eStatus = NA_INVALID_EXPLICIT_DATA_SIZE;
					}
				}
				else
				{
					eStatus = CM_INVALID_CONNECTION_ID;
				}
			}
			GS_PutSemaphore( CIP_SID_MG_ACTIVE_MESSAGE_RECORD_LIST );

			if( eStatus == NA_SUCCESS )
			{
				GS_PutMsgQueue( CD_p[ pTrrbl->iPort ].xTxUnschedHiQid, pTrrbl );
			}
			else
			{
				GS_DeleteTrrbl( pTrrbl );
			}
		}
		else
		{
			/*----- failed allocate Tribble -----*/
			eStatus = NA_RESOURCES_UNAVAILABLE;
		}
	}
	else
	{
		eStatus = NA_INVALID_EXPLICIT_DATA_SIZE;
	}
	return( eStatus );
}

/*------------------------------------------------------------------------------*/
/*	MG_C3ClientMessageReceive													*/
/*------------------------------------------------------------------------------*/
NA_MessageType* MG_C3ClientMessageReceive( CD_PacketTrrblType *pTrrbl, UINT32 *plAppHandle, UINT16 *piConnectionHandle, INT32 *lMessageID )
{
	MG_C3ExpMsgRecordListType	*pC3ExpMsgRecordList = NULL;
	mg_C3ExpMsgRecordType		*pC3ExpMsgRecord = NULL;
	NA_MessageType* 			na_msg = NULL;
	UINT16						iSequenceCount;

	/*----- Get ExplicitMessageRecordList -----*/
	GS_GetSemaphore( CIP_SID_MG_ACTIVE_MESSAGE_RECORD_LIST );
	{
		pC3ExpMsgRecordList = MG_FindC3ExpMsgRecordList( pTrrbl->iTransport, FALSE );
		if( pC3ExpMsgRecordList != NULL )
		{
			/*----- Get MessageRecord -----*/
			iSequenceCount = UC_iTOiLe( pTrrbl->discern.Generic.iLeSeqCount );
			pC3ExpMsgRecord = mg_FindC3ExpMsgRecord( pC3ExpMsgRecordList, iSequenceCount );

			if( pC3ExpMsgRecord != NULL )
			{
				LQ_RemoveDoubleLinkQueue( pC3ExpMsgRecord );

				/*----- Get na_msg -----*/
				na_msg = pC3ExpMsgRecord->xUserHandle;

				/*----- Get ApplicationHandle & ConnectionHandle -----*/
				*plAppHandle			= pC3ExpMsgRecord->lAPPHandle;
				*lMessageID				= pC3ExpMsgRecord->lMessageID;
				*piConnectionHandle 	= pC3ExpMsgRecordList->iConnectionHandle;

				/*----- Deallocate MessageRecord -----*/
				mg_DeallocateC3ExpMsgRecord( pC3ExpMsgRecordList, pC3ExpMsgRecord );
			}
			else
			{
				CHECKPOINT;
			}
		}
		else
		{
			CHECKPOINT;
		}
	}
	GS_PutSemaphore( CIP_SID_MG_ACTIVE_MESSAGE_RECORD_LIST );
	return( na_msg );
}

/*---------------------------------------------------------------------------
** MG_Init()
**---------------------------------------------------------------------------
*/
void	MG_Init( AB_ParamType nParam )
{
	UINT16	i;

	switch( nParam )
	{
		case AB_CREATE_RESOURCE:
			/*
			** Create the semaphore.
			*/
			for( i = 0 ; mg_SemaphoreSeed[ i ].xSid != GS_SID_NULL ; i++ )
			{
				GS_CreateSemaphore( mg_SemaphoreSeed[ i ].xSid, mg_SemaphoreSeed[ i ].pName );
				AB_Wdt();
			}
			break;

		case AB_INIT_RESOURCE:
			mg_s.psFreeRegObjRecs = NULL;
			for( i = 0 ; i < MR_USER_OBJECTS ; i++ )
			{
				mg_RegObjRecs[ i ].pNext = mg_s.psFreeRegObjRecs;
				mg_s.psFreeRegObjRecs = &mg_RegObjRecs[ i ];
			}
			mg_s.psActiveRegObjRecs = GS_MallocStatic( sizeof( LQ_QueueHeadNodeType ) );
			LQ_InitDoubleLinkQueue( mg_s.psActiveRegObjRecs );

			mg_C3ExpMsgRecordListQueue.psFreeQueueC3ExpMsgRecordList = NULL;
			for( i = 0 ; i < CIP_CLASS_3_CONNECTIONS ; i++ )
			{
				mg_C3ExpMsgRecordList[ i ].pNext = mg_C3ExpMsgRecordListQueue.psFreeQueueC3ExpMsgRecordList;
				mg_C3ExpMsgRecordListQueue.psFreeQueueC3ExpMsgRecordList = &mg_C3ExpMsgRecordList[ i ];
			}
			LQ_InitDoubleLinkQueue( &mg_C3ExpMsgRecordListQueue.xActiveQueueC3ExpMsgRecordList );

			for( i = 0 ; i < MG_EXPSERVER_MSG_RESOURCES ; i++ )
			{
				mg_ExpMsgServerTbl[ i ].fUse = FALSE;
				mg_ExpMsgServerTbl[ i ].pTrrbl = NULL;
			}
			break;

		case AB_START_TASK:
			break;
	}
}



