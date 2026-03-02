/****************************************************************************
** (C)	Copyright OMRON  Corporation 2001,2002-2007 : All Rights Reserved
*****************************************************************************
*/
/****************************************************************************
** Description
** -----------
** CIP Interface Services Module.
*****************************************************************************
*/
#include <CiComm.h>

#ifdef CD_EN_OBJECTS
#include <stdio.h>
#include <string.h>
#include "eusvc.h"
#endif

#include <ab.h> 		/* basic services API public interfaces 		   */
#include <gs.h> 		/* General Services 							   */

#ifdef	SY_USE_SERVICE
#include <sy.h> 		/* Assembly Object public interfaces			   */
#endif

#ifdef	BF_USE_SERVICE
#include "bf.h" 			/* Buffer fragment mapper interface 			   */
#endif

#ifdef	TN_USE_SERVICE
#include <tn.h> 		/* Tag name server Object public interfaces 	   */
#endif

#include "na.h" 			/* CIP application public interface 			   */

#ifdef CD_SM_OBJECTS
#include "cn.h" 			/* ControlNet object public interfaces			   */
#include "sm.h" 			/* Smac driver internal definitions 			   */
#endif

#ifdef CD_EN_OBJECTS
#include "en.h" 			/* Ethernet CD public interfaces				   */
#ifdef EN_USE_CLASS_1
#include "er.h"				/* Ethernet real-time driver public interfaces	   */
#endif
#endif

#include "na_inf.h" 		/* CIP application private interface			   */

#include <FgwError.h>

extern TASKRETURN NA_Task( TASKPARAM );

/****************************************************************************
** Public data
*****************************************************************************
*/
WDTFunction	NA_pFuncWdt;

#ifdef CD_EN_OBJECTS
/* extern GS_MsgQueueType	TP_xQid; */
/* extern GS_MsgQueueType	EL_xQid; */
#endif

/****************************************************************************
** Private Globals
*****************************************************************************
*/
na_RegAppServiceType na_RegAppServiceTbl[ ASID_LAST_NUMBER ];
AppCallbackFunction gAppCallbacks[ ASID_LAST_NUMBER ];
na_DataType na_s;

extern	CIPAppHandle gNaAppHandle;
extern UINT16 na_RespCodeIndexMax;
extern const NA_pFuncCommandType NaSrvCommandFunc[];

const	ID						AppSrvRespEid[ ASID_LAST_NUMBER ] =
{
	0,								/* Reserved 							*/
	0,								/* ASID_DV_RESET						*/
	CIP_EID_IR_DV_RESET_CHECK,		/* ASID_DV_RESET_CHECK					*/
	0,								/* ASID_DV_REVISION_1					*/
	0,								/* ASID_DV_REVISION_2					*/
	0,								/* ASID_DV_REVISION_3					*/
	0,								/* ASID_DV_REVISION_4					*/
	0,								/* ASID_DV_REVISION_5					*/
	CIP_EID_IR_DV_CONFIG_CHECK, 	/* ASID_DV_CONFIG_CHECK 				*/
	CIP_EID_IR_ME_OPEN, 			/* ASID_ME_OPEN 						*/
	CIP_EID_IR_ME_OPEN_COMPLETE,	/* ASID_ME_OPEN_COMPLETE				*/
	CIP_EID_IR_ME_CLOSE,			/* ASID_ME_CLOSE						*/
	CIP_EID_IR_ME_DATA_ACCESS,		/* ASID_ME_DATA_ACCESS					*/
	0,								/* ASID_ME_SYNC_NUT 					*/
	CIP_EID_IR_MS_WRITE,			/* ASID_MS_WRITE_DATA_ADDRESS			*/
	CIP_EID_IR_MS_READ, 			/* ASID_MS_READ_DATA_ADDRESS			*/
	CIP_EID_IR_MS_CLEAR,			/* ASID_MS_CLEAR_PARAMETER				*/
	CIP_EID_IR_MS_SUM_CHECK,		/* ASID_MS_SUM_CHECK					*/
	CIP_EID_IR_MS_EXIST_CHECK,		/* ASID_MS_EXIST_CHECK					*/
	CIP_EID_IR_MS_START_PARAMETER,	/* ASID_MS_START_PARAMETER				*/
	CIP_EID_IR_MS_START_WITH_RANGE, /* ASID_MS_START_WITH_RANGE 			*/
	CIP_EID_IR_MS_END_PARAMETER,	/* ASID_MS_END_PARAMETER				*/
	CIP_EID_IR_MS_WRITE_DATA_BLOCK, /* ASID_MS_WRITE_DATA_BLOCK 			*/
	CIP_EID_IR_MS_READ_DATA_BLOCK,	/* ASID_MS_READ_DATA_BLOCK				*/
	CIP_EID_IR_MS_ABORT,			/* ASID_MS_ABORT						*/
	CIP_EID_IR_ST_DEVICE_STS_GET,	/* ASID_ST_DEVICE_STS_GET				*/
	0,								/* ASID_ST_NV_PARAM_EXIST_STATUS		*/
	0,								/* ASID_ST_NV_STORAGE_STATUS			*/
	0,								/* ASID_ST_NV_UPDATE_STATUS 			*/
	0,								/* ASID_ST_NV_ACCESS_STATUS 			*/
	0,								/* ASID_ST_NV_PARAM_ERROR				*/
	0,								/* ASID_ST_CM_START_SCAN				*/
	0,								/* ASID_ST_CM_STOP_SCAN 				*/
	0,								/* ASID_ST_CM_ORG_ERR_OPEN				*/
	0,								/* ASID_ST_CM_ORG_TMO_OPEN				*/
	0,								/* ASID_ST_CM_ORG_REGIST_TBL			*/
	0,								/* ASID_ST_CM_ORG_OPEN					*/
	0,								/* ASID_ST_CM_ORG_CLOSE 				*/
	0,								/* ASID_ST_CM_ORG_TIMEOUT				*/
	0,								/* ASID_ST_CM_TRG_OPEN					*/
	0,								/* ASID_ST_CM_TRG_CLOSE 				*/
	0,								/* ASID_ST_CM_TRG_TIMEOUT				*/
	0,								/* ASID_ST_CM_GEN_OPEN					*/
	0,								/* ASID_ST_CM_GEN_CLOSE 				*/
	0,								/* ASID_ST_CM_GEN_TIMEOUT				*/
	0,								/* ASID_ST_CM_GEN_REGIST_TBL			*/
	0,								/* ASID_ST_PT_ONLINE_STATUS 			*/
	0,								/* ASID_ST_PT_OFFLINE_STATUS			*/
	0,								/* ASID_ST_PT_DUPLICATE_MACID_STATUS	*/
	0,								/* ASID_ST_PT_CONFIG_ERR_STATUS 		*/
	0,								/* ASID_ST_PT_CONTROLLER_FAULT_STATUS	*/
	0,								/* ASID_ST_PT_KEEPER_STATUS 			*/
	CIP_EID_IR_UM_HANDLE_CHECK, 	/* ASID_UM_HANDLE_CHECK 				*/
	0,								/* ASID_UM_ID_INDICATE					*/
	CIP_EID_IR_UM_ACCESS_CHECK, 	/* ASID_UM_ACCESS_CHECK 				*/
	0,								/* ASID_UM_ACCESS_LOCK					*/
	0,								/* ASID_UM_ACCESS_RELEASE				*/
	0,								/* ASID_UM_NV_LOCK						*/
	0								/* ASID_UM_NV_RELEASE					*/
};


/****************************************************************************
** Private Services
*****************************************************************************
*/
/****************************************************************************
** Public Application Services
*****************************************************************************
*/
#ifdef NOTUSE
/*---------------------------------------------------------------------------
** NAB_NewComBuf()
**---------------------------------------------------------------------------
*/
NaStatusType NAB_NewComBuf( NaComBufType** pComBuf, UINT16 iSize )
{
	if( ( *pComBuf = (NaComBufType*)CB_NewComBuf( iSize + DL_PACKET_HEADER_SIZE ) ) == NULL )
	{
		return NA_RESOURCES_UNAVAILABLE;
	}
	return NA_SUCCESS;
}
#endif /*NOTUSE*/
#ifdef NOTUSE
/*---------------------------------------------------------------------------
** NAB_DeleteComBuf()
**---------------------------------------------------------------------------
*/
NaStatusType NAB_DeleteComBuf( NaComBufType* pComBuf )
{
	CB_DeleteComBuf( (CB_ComBufType*)pComBuf );
	return NA_SUCCESS;
}
#endif /*NOTUSE*/
#ifdef NOTUSE
/*---------------------------------------------------------------------------
** NAR_RxGetBf()
**---------------------------------------------------------------------------
*/
NaStatusType	NAR_RxGetBf( UINT32 lTid, UINT8 **pbRxData )
{
#ifdef	SY_USE_SERVICE
#ifdef	BF_USE_SERVICE
	return( SY_RxGetBf( lTid, (UINT16 **)pbRxData ) );
#else
	return( NA_UNSUPPORTED_REQUEST );
#endif
#else
	return( NA_UNSUPPORTED_REQUEST );
#endif
}
#endif /*NOTUSE*/
#ifdef NOTUSE
/*---------------------------------------------------------------------------
** NAR_RxReleaseBf()
**---------------------------------------------------------------------------
*/
NaStatusType	NAR_RxReleaseBf( UINT32 lTid )
{
#ifdef	SY_USE_SERVICE
#ifdef	BF_USE_SERVICE
	return( SY_RxReleaseBf( lTid ) );
#else
	return( NA_UNSUPPORTED_REQUEST );
#endif
#else
	return( NA_UNSUPPORTED_REQUEST );
#endif
}
#endif /*NOTUSE*/
#ifdef NOTUSE
/*---------------------------------------------------------------------------
** NAR_TxGetBf()
**---------------------------------------------------------------------------
*/
NaStatusType	NAR_TxGetBf( UINT32 lTid, UINT8 **pbTxData )
{
#ifdef	SY_USE_SERVICE
#ifdef	BF_USE_SERVICE
	return( SY_TxGetBf( lTid, (UINT16 **)pbTxData ) );
#else
	return( NA_UNSUPPORTED_REQUEST );
#endif
#else
	return( NA_UNSUPPORTED_REQUEST );
#endif
}
#endif /*NOTUSE*/
#ifdef NOTUSE
/*---------------------------------------------------------------------------
** NAR_TxReleaseBf()
**---------------------------------------------------------------------------
*/
NaStatusType	NAR_TxReleaseBf( UINT32 lTid )
{
#ifdef	SY_USE_SERVICE
#ifdef	BF_USE_SERVICE
	return( SY_TxReleaseBf( lTid ) );
#else
	return( NA_UNSUPPORTED_REQUEST );
#endif
#else
	return( NA_UNSUPPORTED_REQUEST );
#endif
}
#endif /*NOTUSE*/
#ifdef NOTUSE
/*---------------------------------------------------------------------------
** NAR_TxGetCurrentBf()
**---------------------------------------------------------------------------
*/
NaStatusType	NAR_TxGetCurrentBf	( UINT32 lTid, UINT8 **pbTxCurrentData )
{
#ifdef	SY_USE_SERVICE
#ifdef	BF_USE_SERVICE
	return( SY_TxGetCurrentBf( lTid, (UINT16 **)pbTxCurrentData ) );
#else
	return( NA_UNSUPPORTED_REQUEST );
#endif
#else
	return( NA_UNSUPPORTED_REQUEST );
#endif
}
#endif /*NOTUSE*/
/*---------------------------------------------------------------------------
** NAT_IoiGetByName()
**---------------------------------------------------------------------------
*/
#ifdef	TN_USE_QUERY
NaStatusType	NAT_IoiGetByName( NA_TnIoiGetByNameType *pNaTnIoiGetByName )
{
	UINT16	iTnInst;

	switch( TN_IoiGetByName( CB_GetDataSizeComBuf( (CB_ComBufType *)pNaTnIoiGetByName->pName ),
							 CB_GetDataPtrComBuf( (CB_ComBufType *)pNaTnIoiGetByName->pName ),
							 &pNaTnIoiGetByName->iClass,
							 &pNaTnIoiGetByName->iInstance,
							 &iTnInst ) )
	{
	case CI_GRC_SUCCESS:
		return NA_SUCCESS;

	case CI_GRC_BAD_OBJ_MODE:
		return TN_BAD_OBJ_MODE;

	default:
		return TN_BAD_CLASS_INSTANCE;
	}
}
#endif

/*---------------------------------------------------------------------------
** NAT_IoiGetByNameEx()
**---------------------------------------------------------------------------
*/
#ifdef	TN_USE_QUERY
NaStatusType NAT_IoiGetByNameEx( NA_TnIoiGetByNameExType *pNaTnIoiGetByNameEx )
{
	switch( TN_IoiGetByName( CB_GetDataSizeComBuf( (CB_ComBufType *)pNaTnIoiGetByNameEx->pName ),
							 CB_GetDataPtrComBuf( (CB_ComBufType *)pNaTnIoiGetByNameEx->pName ),
							 &pNaTnIoiGetByNameEx->iClass,
							 &pNaTnIoiGetByNameEx->iInstance,
							 &pNaTnIoiGetByNameEx->iTnInstance ) )
	{
	case CI_GRC_SUCCESS:
		return( NA_SUCCESS );

	case CI_GRC_BAD_OBJ_MODE:
		return( TN_BAD_OBJ_MODE );

	default:
		return( TN_BAD_CLASS_INSTANCE );
	}
}
#endif
/*---------------------------------------------------------------------------
** NAT_NameGetByTnIns()
**---------------------------------------------------------------------------
*/
#ifdef	TN_USE_QUERY
NaStatusType NAT_NameGetByTnIns( NA_TnNameGetByTnInsType *pNaNameGetByTnIns )
{
	switch( TN_NameGetByTnIns( pNaNameGetByTnIns->pbName,
							   &pNaNameGetByTnIns->iNameSize,
							   &pNaNameGetByTnIns->iClass,
							   &pNaNameGetByTnIns->iInstance,
							   pNaNameGetByTnIns->iTnInstance ) )
	{
	case CI_GRC_SUCCESS:
		return( NA_SUCCESS );

	case CI_GRC_BAD_OBJ_MODE:
		return( TN_BAD_OBJ_MODE );

	case CI_GRC_RESPONSE_TOO_LARGE:
		return( TN_BAD_NAME_SIZE );

	default:
		return( TN_BAD_CLASS_INSTANCE );
	}
}
#endif

#ifdef	TN_USE_ACCESS_RIGHT
/*---------------------------------------------------------------------------
** NAT_HandleRelease()
**---------------------------------------------------------------------------
*/
NaStatusType	NAT_HandleRelease( NA_TnHandleReleaseType *pNaTnHandleRelease )
{
	NA_MessageType	*na_msg;
	CB_ComBufType	*pReqComBuf;

	if( ( pReqComBuf = CB_NewComBuf( sizeof( NA_TnHandleReleaseType ) ) ) == NULL )
	{
		return( NA_RESOURCES_UNAVAILABLE );
	}
	CB_PrependComBuf( pReqComBuf, (UINT8 *)pNaTnHandleRelease, sizeof( NA_TnHandleReleaseType ) );

	GS_GetBlock( &na_msg, CIP_PID_NA );
	na_msg->lMsghead	= 0;
	na_msg->iDtskid 	= CIP_TID_NA;
	na_msg->iDmbxid 	= CIP_MID_NA;
	na_msg->iStskid 	= CIP_TID_NA_API;
	na_msg->iSmbxid 	= CIP_MID_NA_API;
	na_msg->iSrvcode	= (UINT16)( NSID_NAT_HANDLE_RELEASE | NA_RSP_SUPPRESSED_FLG );
	na_msg->pComBuf 	= (NaComBufType *)pReqComBuf;
	if( GS_SendMessage( na_msg->iDmbxid, na_msg ) != GS_OK )
	{
		CB_DeleteComBuf( (CB_ComBufType *)na_msg->pComBuf );
		GS_ReleaseBlock( CIP_PID_NA, na_msg );
	}
	else
	{
		return( NA_SUCCESS );
	}
}
#endif
/*---------------------------------------------------------------------------
** NAD_CipAbortPackets()
**---------------------------------------------------------------------------
*/
NaStatusType NAD_CipAbortPackets( NA_DgAbortPacketsType *pNaDgAbortPackets )
{
	CD_CipAbortCountGet( pNaDgAbortPackets );
	return NA_SUCCESS;
}
#ifdef NOTUSE
/*---------------------------------------------------------------------------
** NAD_IpAbortPackets()
**---------------------------------------------------------------------------
*/
NaStatusType NAD_IpAbortPackets( NA_DgAbortPacketsType *pNaDgAbortPackets )
{
	CD_IpAbortCountGet( pNaDgAbortPackets );
	return NA_SUCCESS;
}
#endif /*NOTUSE*/
#ifdef NOTUSE
/*---------------------------------------------------------------------------
** NAD_GetPerformance()
**---------------------------------------------------------------------------
*/
NaStatusType	NAD_GetPerformance( NA_DgGetPerformanceType *pNaDgGetPerformance )
{
	pNaDgGetPerformance->iRespNum = 0;
#ifdef CD_EN_OBJECTS
	if( pNaDgGetPerformance->plBuff != NULL )
	{
		/* *( pNaDgGetPerformance->plBuff ) = ER_GetCurrentUdpPps(); */
	}
	pNaDgGetPerformance->iRespNum = 1;
#endif
	return NA_SUCCESS;
}
#endif /*NOTUSE*/
#ifdef NOTUSE
/*---------------------------------------------------------------------------
** NAD_GetHeapBlocks()
**---------------------------------------------------------------------------
*/
NaStatusType	NAD_GetHeapBlocks( NA_DgGetHeapBlocksType *pNaDgGetHeapBlocks )
{
	GS_GetHeapBlocks( pNaDgGetHeapBlocks );
	return NA_SUCCESS;
}
#endif
#ifdef NOTUSE
/*---------------------------------------------------------------------------
** NAI_GetProductName()
**---------------------------------------------------------------------------
*/
NaStatusType	NAI_GetProductName( NA_DiGetProductNameType *pNaDiGetProductName )
{
	if( ID_GetProductName( pNaDiGetProductName->pbName, &pNaDiGetProductName->iNameSize ) != CI_GRC_SUCCESS )
	{
		return( NA_BAD_SERVICE_MODE );
	}
	return( NA_SUCCESS );
}
#endif /*NOTUSE*/
#ifdef NOTUSE
/*---------------------------------------------------------------------------
** NAI_GetIdentity()
**---------------------------------------------------------------------------
*/
NaStatusType	NAI_GetIdentity( NA_DiGetIdentityType *pNaDiGetIdentity )
{
	if( ID_GetIdentityInternal( pNaDiGetIdentity ) != CI_GRC_SUCCESS )
	{
		return( NA_BAD_SERVICE_MODE );
	}
	return( NA_SUCCESS );
}
#endif /*NOTUSE*/
/****************************************************************************
**
** Public Core Services
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
** NA_AppServerWait()
**---------------------------------------------------------------------------
*/
#if 0
NaStatusType NA_AppServerWait( AppSidType AppSid, NaComBufType *pNaComBuf, NA_RespWaitType eWaitType )
{
	NA_MessageType* na_msg;
	na_RegAppServiceType* pRegAppService;

	pRegAppService = &na_RegAppServiceTbl[ AppSid ];

	GS_GetBlock( &na_msg, CIP_PID_NA );
	na_msg->lMsghead	= 0;
	na_msg->iDtskid 	= pRegAppService->iDtskid;
	na_msg->iDmbxid 	= pRegAppService->iDmbxid;
	na_msg->iStskid 	= CIP_TID_NA;
	na_msg->iSmbxid 	= CIP_MID_NA;
	na_msg->iSrvcode	= pRegAppService->iSrvcode;
	na_msg->pComBuf 	= pNaComBuf;
	switch( eWaitType )
	{
	case NA_RWAIT_EVENT:
		GS_ClearEvent( AppSrvRespEid[ AppSid ] );
		if( GS_SendMessage( na_msg->iDmbxid, na_msg ) != GS_OK )
		{
			GS_ReleaseBlock( CIP_PID_NA, na_msg );
			return NA_RESOURCES_UNAVAILABLE;
		}
		GS_WaitEvent( AppSrvRespEid[ AppSid ] );
		return (NaStatusType)pRegAppService->iRespsts;

	case NA_RWAIT_NON:
		na_msg->iSrvcode |= NA_RSP_SUPPRESSED_FLG;
		if( GS_SendMessage( na_msg->iDmbxid, na_msg ) != GS_OK )
		{
			if( na_msg->pComBuf != NULL )
			{
				CB_DeleteComBuf( (CB_ComBufType *)na_msg->pComBuf );
			}
			GS_ReleaseBlock( CIP_PID_NA, na_msg );
			return NA_RESOURCES_UNAVAILABLE;
		}
		return NA_SUCCESS;

	case NA_RWAIT_CALLBACK:
		if( GS_SendMessage( na_msg->iDmbxid, na_msg ) != GS_OK )
		{
			if( na_msg->pComBuf != NULL )
			{
				CB_DeleteComBuf( (CB_ComBufType *)na_msg->pComBuf );
			}
			GS_ReleaseBlock( CIP_PID_NA, na_msg );
			return NA_RESOURCES_UNAVAILABLE;
		}
		return NA_SUCCESS;
	}
	return FAILURE;
}
#endif
NaStatusType NA_AppServerWait( AppSidType AppSid, NaComBufType *pNaComBuf, NA_RespWaitType eWaitType )
{
	NA_MessageType			na_msg;
	na_RegAppServiceType*	pRegAppService;
	UINT16					iSendDataBlockNum;
	int						peerAppID;
	IOVector				vector[5];
	IOVector*				vectorPtr = vector;
	int						vectorcount = 0;
	BOOL8					fSendStatus;
	NaStatusType			eNaStatus;


	pRegAppService = &na_RegAppServiceTbl[ AppSid ];

	na_msg.lMsghead	= 0;
	na_msg.appID 	= CIPApp_getAppIDByName( gNaAppHandle, "NA_TASK" );
	na_msg.iSrvcode	= AppSid;
	na_msg.pComBuf 	= pNaComBuf;
	na_msg.iRespsts	= NA_SUCCESS;
	peerAppID		= pRegAppService->lApplicationId;
	
	if( pNaComBuf != NULL )
	{
		/*----- vector[0]:ApplicationServerServiceMessage -----*/
		vectorPtr->iov_len = CB_GetDataSizeComBuf( (CB_ComBufType*)pNaComBuf );
		vectorPtr->iov_base = (void*)CB_GetDataPtrComBuf( (CB_ComBufType*)pNaComBuf );
		vectorPtr++;
		vectorcount++;

	
		switch( eWaitType )
		{
			case NA_RWAIT_EVENT:
			GS_ClearEvent( AppSrvRespEid[ AppSid ] );
			pRegAppService->pSaveComBuf = pNaComBuf;
			fSendStatus = CIPApp_sendData( gNaAppHandle, peerAppID, &na_msg, vector, vectorcount, CIPAPP_EVENTID_TYPE_APPSRV, FALSE );
			if( fSendStatus != TRUE )
			{
				eNaStatus = NA_RESOURCES_UNAVAILABLE;
			}
			else
			{
				GS_WaitEvent( AppSrvRespEid[ AppSid ] );
				eNaStatus = (NaStatusType)pRegAppService->iRespsts;
			}
			break;

		case NA_RWAIT_NON:
			na_msg.iSrvcode |= NA_RSP_SUPPRESSED_FLG;
			pRegAppService->pSaveComBuf = NULL;
			fSendStatus = CIPApp_sendData( gNaAppHandle, peerAppID, &na_msg, vector, vectorcount, CIPAPP_EVENTID_TYPE_APPSRV, FALSE );
			if( fSendStatus != TRUE )
			{
				eNaStatus = NA_RESOURCES_UNAVAILABLE;
			}
			else
			{
				eNaStatus = NA_SUCCESS;
			}
			if( pNaComBuf != NULL )
			{
				CB_DeleteComBuf( (CB_ComBufType *)pNaComBuf );
			}
			break;
		case NA_RWAIT_CALLBACK:
			pRegAppService->pSaveComBuf = NULL;
			fSendStatus = CIPApp_sendData( gNaAppHandle, peerAppID, &na_msg, vector, vectorcount, CIPAPP_EVENTID_TYPE_APPSRV, FALSE );
			if( fSendStatus != TRUE )
			{
				if( pNaComBuf != NULL )
				{
					CB_DeleteComBuf( (CB_ComBufType *)pNaComBuf );
				}
				eNaStatus = NA_RESOURCES_UNAVAILABLE;
			}
			else
			{
				eNaStatus = NA_SUCCESS;
			}
			break;
		default:
			CHECKPOINT;
			break;
		}
	}
	else
	{
		CHECKPOINT;
		eNaStatus = FAILURE;
	}
	return( eNaStatus );

}

/*---------------------------------------------------------------------------
** NA_DvResetNonWait
**---------------------------------------------------------------------------
*/
void	NA_DvResetNonWait( DV_ResetRequestType *pDvResetRequest )
{
	CB_ComBufType	*pComBuf;

	if( na_RegAppServiceTbl[ ASID_DV_RESET ].pFunc != NULL )
	{
		( na_RegAppServiceTbl[ ASID_DV_RESET ].pFunc )( (void*)pDvResetRequest );
		return;
	}
	/* if( na_RegAppServiceTbl[ ASID_DV_RESET ].iDtskid == 0 ) */
	if( na_RegAppServiceTbl[ ASID_DV_RESET ].lApplicationId == 0 )
	{
		return;
	}
	pComBuf = CB_NewComBuf( sizeof( DV_ResetRequestType ) );
	CB_PrependComBuf( pComBuf, pDvResetRequest, sizeof( DV_ResetRequestType ) );
	NA_AppServerWait( ASID_DV_RESET, (NaComBufType *)pComBuf, NA_RWAIT_NON );
}
/*---------------------------------------------------------------------------
** NA_DvResetCheckWait
**---------------------------------------------------------------------------
*/
StatusType	NA_DvResetCheckWait( DV_ResetRequestType *pDvResetRequest )
{
	CB_ComBufType	*pComBuf;
	NaStatusType	eNaStatus;

	if( na_RegAppServiceTbl[ ASID_DV_RESET_CHECK ].pFunc != NULL )
	{
		return( ( na_RegAppServiceTbl[ ASID_DV_RESET_CHECK ].pFunc )( (void*)pDvResetRequest ) );
	}
	/* if( na_RegAppServiceTbl[ ASID_DV_RESET_CHECK ].iDtskid != 0 ) */
	if( na_RegAppServiceTbl[ ASID_DV_RESET_CHECK ].lApplicationId != 0 )
	{
		pComBuf = CB_NewComBuf( sizeof( DV_ResetRequestType ) );
		CB_PrependComBuf( pComBuf, pDvResetRequest, sizeof( DV_ResetRequestType ) );
		eNaStatus = NA_AppServerWait( ASID_DV_RESET_CHECK, (NaComBufType *)pComBuf, NA_RWAIT_EVENT );
		CB_DeleteComBuf( pComBuf );
		return( eNaStatus );
	}
	return( NA_UNSUPPORTED_REQUEST );
}

/*---------------------------------------------------------------------------
** NA_DvConfigCheckWait
**---------------------------------------------------------------------------
*/
BOOL8	NA_DvConfigCheckWait( UINT8 bParam )
{
	DV_ConfigCheckRequestType	sConfigCheckRequest;
	DV_ConfigCheckRequestType	*pReq;
	CB_ComBufType				*pComBuf;

	if( na_RegAppServiceTbl[ ASID_DV_CONFIG_CHECK ].pFunc != NULL )
	{
		sConfigCheckRequest.bPad1 = bParam;
		if( ( na_RegAppServiceTbl[ ASID_DV_CONFIG_CHECK ].pFunc )( (void*)&sConfigCheckRequest ) == NA_SUCCESS )
		{
			return( sConfigCheckRequest.fConfigEnable );
		}
		else
		{
			return( FALSE );
		}
	}
	/* if( na_RegAppServiceTbl[ ASID_DV_CONFIG_CHECK ].iDtskid != 0 ) */
	if( na_RegAppServiceTbl[ ASID_DV_CONFIG_CHECK ].lApplicationId != 0 )
	{
		GS_GetSemaphore( CIP_SID_IR_DV_CONFIG_CHECK );
		{
			pComBuf = CB_NewComBuf( sizeof( DV_ConfigCheckRequestType ) );
			CB_ExpandComBuf( pComBuf, sizeof( DV_ConfigCheckRequestType ) );
			pReq = (DV_ConfigCheckRequestType *)CB_GetDataPtrComBuf( pComBuf );
			pReq->bPad1 = bParam;
			if( NA_AppServerWait( ASID_DV_CONFIG_CHECK, (NaComBufType *)pComBuf, NA_RWAIT_EVENT ) == NA_SUCCESS )
			{
				sConfigCheckRequest.fConfigEnable = ( (DV_ConfigCheckRequestType *)CB_GetDataPtrComBuf( pComBuf ) )->fConfigEnable;
				CB_DeleteComBuf( pComBuf );
				GS_PutSemaphore( CIP_SID_IR_DV_CONFIG_CHECK );
				return( sConfigCheckRequest.fConfigEnable );
			}
			else
			{
				CB_DeleteComBuf( pComBuf );
				GS_PutSemaphore( CIP_SID_IR_DV_CONFIG_CHECK );
				return( FALSE );
			}
		}
	}
	return( TRUE );
}

/*---------------------------------------------------------------------------
** NA_MeOpenWait
**---------------------------------------------------------------------------
*/
StatusType	NA_MeOpenWait( ME_OpenRequestType *pOpenReq )
{
	CB_ComBufType	*pComBuf;
	NaStatusType	eNaStatus;

	if( na_RegAppServiceTbl[ ASID_ME_OPEN ].pFunc != NULL )
	{
		return( ( na_RegAppServiceTbl[ ASID_ME_OPEN ].pFunc )( (void*)pOpenReq ) );
	}
	/* if( na_RegAppServiceTbl[ ASID_ME_OPEN ].iDtskid != 0 ) */
	if( na_RegAppServiceTbl[ ASID_ME_OPEN ].lApplicationId != 0 )
	{
		pComBuf = CB_NewComBuf( sizeof( ME_OpenRequestType ) );
		CB_PrependComBuf( pComBuf, pOpenReq, sizeof( ME_OpenRequestType ) );
		eNaStatus = NA_AppServerWait( ASID_ME_OPEN, (NaComBufType *)pComBuf, NA_RWAIT_EVENT );
		CB_DeleteComBuf( pComBuf );
		return( eNaStatus );
	}
	return( NA_UNSUPPORTED_REQUEST );
}

/*---------------------------------------------------------------------------
** NA_MeOpenCompleteWait
**---------------------------------------------------------------------------
*/
StatusType	NA_MeOpenCompleteWait( ME_OpenCompleteType *pCompleteReq )
{
	CB_ComBufType		*pComBuf;
	ME_OpenCompleteType *pResp;
	NaStatusType		eNaStatus;

	if( na_RegAppServiceTbl[ ASID_ME_OPEN_COMPLETE ].pFunc != NULL )
	{
		return( ( na_RegAppServiceTbl[ ASID_ME_OPEN_COMPLETE ].pFunc )( (void*)pCompleteReq ) );
	}
	/* if( na_RegAppServiceTbl[ ASID_ME_OPEN_COMPLETE ].iDtskid != 0 ) */
	if( na_RegAppServiceTbl[ ASID_ME_OPEN_COMPLETE ].lApplicationId != 0 )
	{
		pComBuf = CB_NewComBuf( sizeof( ME_OpenCompleteType ) );
		CB_PrependComBuf( pComBuf, pCompleteReq, sizeof( ME_OpenCompleteType ) );
		pResp = (ME_OpenCompleteType *)CB_GetDataPtrComBuf( pComBuf );
		if( ( eNaStatus = NA_AppServerWait( ASID_ME_OPEN_COMPLETE, (NaComBufType *)pComBuf, NA_RWAIT_EVENT ) ) == NA_SUCCESS )
		{
			pCompleteReq->iAid			= pResp->iAid;
			pCompleteReq->pFuncIndicate = pResp->pFuncIndicate;
		}
		CB_DeleteComBuf( pComBuf );
		return( eNaStatus );
	}
	return( NA_UNSUPPORTED_REQUEST );
}

/*---------------------------------------------------------------------------
** NA_MeCloseWait
**---------------------------------------------------------------------------
*/
StatusType	NA_MeCloseWait( ME_CloseRequestType *pCloseReq )
{
	CB_ComBufType	*pComBuf;
	NaStatusType	eNaStatus;

	if( na_RegAppServiceTbl[ ASID_ME_CLOSE ].pFunc != NULL )
	{
		return( ( na_RegAppServiceTbl[ ASID_ME_CLOSE ].pFunc )( (void*)pCloseReq ) );
	}
	/* if( na_RegAppServiceTbl[ ASID_ME_CLOSE ].iDtskid != 0 ) */
	if( na_RegAppServiceTbl[ ASID_ME_CLOSE ].lApplicationId != 0 )
	{
		pComBuf = CB_NewComBuf( sizeof( ME_CloseRequestType ) );
		CB_PrependComBuf( pComBuf, pCloseReq, sizeof( ME_CloseRequestType ) );
		eNaStatus = NA_AppServerWait( ASID_ME_CLOSE, (NaComBufType *)pComBuf, NA_RWAIT_EVENT );
		CB_DeleteComBuf( pComBuf );
		return( eNaStatus );
	}
	return( NA_UNSUPPORTED_REQUEST );
}

/*---------------------------------------------------------------------------
** NA_MeDataAccessWait
**---------------------------------------------------------------------------
*/
StatusType	NA_MeDataAccessWait( ME_DataAccessRequestType *pDataAccessReq )
{
	CB_ComBufType				*pComBuf;
	NaStatusType				eNaStatus;

	if( na_RegAppServiceTbl[ ASID_ME_DATA_ACCESS ].pFunc != NULL )
	{
		return ( na_RegAppServiceTbl[ ASID_ME_DATA_ACCESS ].pFunc )( (void*)pDataAccessReq );
	}
	/* if( na_RegAppServiceTbl[ ASID_ME_DATA_ACCESS ].iDtskid != 0 ) */
	if( na_RegAppServiceTbl[ ASID_ME_DATA_ACCESS ].lApplicationId != 0 )
	{
		pComBuf = CB_NewComBuf( sizeof( ME_DataAccessRequestType ) );
		CB_PrependComBuf( pComBuf, pDataAccessReq, sizeof( ME_DataAccessRequestType ) );
		eNaStatus = NA_AppServerWait( ASID_ME_DATA_ACCESS, (NaComBufType *)pComBuf, NA_RWAIT_EVENT );
		CB_DeleteComBuf( pComBuf );
		return eNaStatus;
	}
	return NA_UNSUPPORTED_REQUEST;
}

/*---------------------------------------------------------------------------
** NA_MeSyncNutCallBack
**---------------------------------------------------------------------------
*/
BOOL8	NA_MeSyncNutCallBack( AppCallbackFunction pFunc )
{
	/* if( na_RegAppServiceTbl[ ASID_ME_SYNC_NUT ].iDtskid == 0 ) */
	if( na_RegAppServiceTbl[ ASID_ME_SYNC_NUT ].lApplicationId == 0 )
	{
		return FALSE;
	}
	gAppCallbacks[ ASID_ME_SYNC_NUT ] = pFunc;
	NA_AppServerWait( ASID_ME_SYNC_NUT, NULL, NA_RWAIT_CALLBACK );
	return TRUE;
}
/*---------------------------------------------------------------------------
** NA_MsWriteDataWait
**---------------------------------------------------------------------------
*/
StatusType	NA_MsWriteDataWait( MS_ReadWriteType *pMsReadWriteType )
{
	CB_ComBufType	*pComBuf;
	NaStatusType	eNaStatus;

	/* if( na_RegAppServiceTbl[ ASID_MS_WRITE_DATA_ADDRESS ].iDtskid == 0 ) */
	if( na_RegAppServiceTbl[ ASID_MS_WRITE_DATA_ADDRESS ].lApplicationId == 0 )
	{
		return( NA_UNSUPPORTED_REQUEST );
	}
	pComBuf = CB_NewComBuf( sizeof( MS_ReadWriteType ) );
	CB_PrependComBuf( pComBuf, pMsReadWriteType, sizeof( MS_ReadWriteType ) );
	eNaStatus = NA_AppServerWait( ASID_MS_WRITE_DATA_ADDRESS, (NaComBufType *)pComBuf, NA_RWAIT_EVENT );
	CB_DeleteComBuf( pComBuf );
	return( eNaStatus );
}

/*---------------------------------------------------------------------------
** NA_MsAbortWait
**---------------------------------------------------------------------------
*/
StatusType	NA_MsAbortWait( MS_AreaType *pMsArea )
{
	CB_ComBufType	*pComBuf;
	NaStatusType	eNaStatus;

	/* if( na_RegAppServiceTbl[ ASID_MS_ABORT ].iDtskid == 0 ) */
	if( na_RegAppServiceTbl[ ASID_MS_ABORT ].lApplicationId == 0 )
	{
		return( NA_UNSUPPORTED_REQUEST );
	}
	pComBuf = CB_NewComBuf( sizeof( MS_AreaType ) );
	CB_PrependComBuf( pComBuf, pMsArea, sizeof( MS_AreaType ) );
	eNaStatus = NA_AppServerWait( ASID_MS_ABORT, (NaComBufType *)pComBuf, NA_RWAIT_EVENT );
	CB_DeleteComBuf( pComBuf );
	return( eNaStatus );
}

/*---------------------------------------------------------------------------
** NA_MsReadDataWait
**---------------------------------------------------------------------------
*/
StatusType	NA_MsReadDataWait( MS_ReadWriteType *pMsReadWriteType )
{
	CB_ComBufType	*pComBuf;
	NaStatusType	eNaStatus;

	/* if( na_RegAppServiceTbl[ ASID_MS_READ_DATA_ADDRESS ].iDtskid == 0 ) */
	if( na_RegAppServiceTbl[ ASID_MS_READ_DATA_ADDRESS ].lApplicationId == 0 )
	{
		return( NA_UNSUPPORTED_REQUEST );
	}
	pComBuf = CB_NewComBuf( sizeof( MS_ReadWriteType ) );
	CB_PrependComBuf( pComBuf, pMsReadWriteType, sizeof( MS_ReadWriteType ) );
	eNaStatus = NA_AppServerWait( ASID_MS_READ_DATA_ADDRESS, (NaComBufType *)pComBuf, NA_RWAIT_EVENT );
	CB_DeleteComBuf( pComBuf );
	return( eNaStatus );
}

/*---------------------------------------------------------------------------
** NA_MsClearParamWait
**---------------------------------------------------------------------------
*/
StatusType	NA_MsClearParamWait( MS_AreaType *pMsArea )
{
	CB_ComBufType	*pComBuf;
	NaStatusType	eNaStatus;

	/* if( na_RegAppServiceTbl[ ASID_MS_CLEAR_PARAMETER ].iDtskid == 0 ) */
	if( na_RegAppServiceTbl[ ASID_MS_CLEAR_PARAMETER ].lApplicationId == 0 )
	{
		return( NA_UNSUPPORTED_REQUEST );
	}
	pComBuf = CB_NewComBuf( sizeof( MS_AreaType ) );
	CB_PrependComBuf( pComBuf, pMsArea, sizeof( MS_AreaType ) );
	eNaStatus = NA_AppServerWait( ASID_MS_CLEAR_PARAMETER, (NaComBufType *)pComBuf, NA_RWAIT_EVENT );
	CB_DeleteComBuf( pComBuf );
	return( eNaStatus );
}

/*---------------------------------------------------------------------------
** NA_MsSumCheckWait
**---------------------------------------------------------------------------
*/
StatusType	NA_MsSumCheckWait( MS_SumCheckType *pMsSumCheck )
{
	CB_ComBufType	*pComBuf;
	NaStatusType	eNaStatus;
	MS_SumCheckType *pResp;

	/* if( na_RegAppServiceTbl[ ASID_MS_SUM_CHECK ].iDtskid == 0 ) */
	if( na_RegAppServiceTbl[ ASID_MS_SUM_CHECK ].lApplicationId == 0 )
	{
		return( NA_UNSUPPORTED_REQUEST );
	}
	pComBuf = CB_NewComBuf( sizeof( MS_SumCheckType ) );
	CB_PrependComBuf( pComBuf, pMsSumCheck, sizeof( MS_SumCheckType ) );
	pResp = (MS_SumCheckType *)CB_GetDataPtrComBuf( pComBuf );
	eNaStatus = NA_AppServerWait( ASID_MS_SUM_CHECK, (NaComBufType *)pComBuf, NA_RWAIT_EVENT );
	pMsSumCheck->iResult = pResp->iResult;
	CB_DeleteComBuf( pComBuf );
	return( eNaStatus );
}

/*---------------------------------------------------------------------------
** NA_MsOpenWait
**---------------------------------------------------------------------------
*/
StatusType	NA_MsOpenWait( MS_AreaType *pMsArea )
{
	CB_ComBufType	*pComBuf;
	NaStatusType	eNaStatus;

	/*if( na_RegAppServiceTbl[ ASID_MS_START_PARAMETER ].iDtskid == 0 ) */
	if( na_RegAppServiceTbl[ ASID_MS_START_PARAMETER ].lApplicationId == 0 ) 
	{
		return( NA_UNSUPPORTED_REQUEST );
	}
	pComBuf = CB_NewComBuf( sizeof( MS_AreaType ) );
	CB_PrependComBuf( pComBuf, pMsArea, sizeof( MS_AreaType ) );
	eNaStatus = NA_AppServerWait( ASID_MS_START_PARAMETER, (NaComBufType *)pComBuf, NA_RWAIT_EVENT );
	CB_DeleteComBuf( pComBuf );
	return( eNaStatus );
}

/*---------------------------------------------------------------------------
** NA_MsOpenWithRangeWait
**---------------------------------------------------------------------------
*/
StatusType	NA_MsOpenWithRangeWait( MS_StartWithRangeType *pStartWithRange )
{
	CB_ComBufType	*pComBuf;
	NaStatusType	eNaStatus;

	/* if( na_RegAppServiceTbl[ ASID_MS_START_WITH_RANGE ].iDtskid == 0 ) */
	if( na_RegAppServiceTbl[ ASID_MS_START_WITH_RANGE ].lApplicationId == 0 )
	{
		return( NA_UNSUPPORTED_REQUEST );
	}
	pComBuf = CB_NewComBuf( sizeof( MS_StartWithRangeType ) );
	CB_PrependComBuf( pComBuf, pStartWithRange, sizeof( MS_StartWithRangeType ) );
	eNaStatus = NA_AppServerWait( ASID_MS_START_WITH_RANGE, (NaComBufType *)pComBuf, NA_RWAIT_EVENT );
	CB_DeleteComBuf( pComBuf );
	return( eNaStatus );
}

/*---------------------------------------------------------------------------
** NA_MsCloseWait
**---------------------------------------------------------------------------
*/
StatusType	NA_MsCloseWait( MS_AreaType *pMsArea )
{
	CB_ComBufType	*pComBuf;
	NaStatusType	eNaStatus;

	/* if( na_RegAppServiceTbl[ ASID_MS_END_PARAMETER ].iDtskid == 0 ) */
	if( na_RegAppServiceTbl[ ASID_MS_END_PARAMETER ].lApplicationId == 0 )
	{
		return( NA_UNSUPPORTED_REQUEST );
	}
	pComBuf = CB_NewComBuf( sizeof( MS_AreaType ) );
	CB_PrependComBuf( pComBuf, pMsArea, sizeof( MS_AreaType ) );
	eNaStatus = NA_AppServerWait( ASID_MS_END_PARAMETER, (NaComBufType *)pComBuf, NA_RWAIT_EVENT );
	CB_DeleteComBuf( pComBuf );
	return( eNaStatus );
}

/*---------------------------------------------------------------------------
** NA_DevStsGet
**---------------------------------------------------------------------------
*/
UINT16	NA_DevStsGet( void )
{
	ST_GetDeviceStsType StGetDeviceSts;
	CB_ComBufType		*pComBuf;

	if( na_RegAppServiceTbl[ ASID_ST_DEVICE_STS_GET ].pFunc != NULL )
	{
		if( ( na_RegAppServiceTbl[ ASID_ST_DEVICE_STS_GET ].pFunc )( (void*)&StGetDeviceSts ) == NA_SUCCESS )
		{
			return( StGetDeviceSts.WORD );
		}
		else
		{
			return 0;
		}
	}
	/* if( na_RegAppServiceTbl[ ASID_ST_DEVICE_STS_GET ].iDtskid != 0 ) */
	if( na_RegAppServiceTbl[ ASID_ST_DEVICE_STS_GET ].lApplicationId != 0 )
	{
#ifdef	ID_USE_GET_IDENTITY
		GS_GetSemaphore( CIP_SID_IR_ST_DEVICE_STS_GET );
		{
#endif
			pComBuf = CB_NewComBuf( sizeof( ST_GetDeviceStsType ) );
			CB_ExpandComBuf( pComBuf, sizeof( ST_GetDeviceStsType ) );
			if( NA_AppServerWait( ASID_ST_DEVICE_STS_GET, (NaComBufType *)pComBuf, NA_RWAIT_EVENT ) == NA_SUCCESS )
			{
				StGetDeviceSts.WORD = ( (ST_GetDeviceStsType *)CB_GetDataPtrComBuf( pComBuf ) )->WORD;
				CB_DeleteComBuf( pComBuf );
#ifdef	ID_USE_GET_IDENTITY
				GS_PutSemaphore( CIP_SID_IR_ST_DEVICE_STS_GET );
#endif
				return StGetDeviceSts.WORD;
			}
			else
			{
				CB_DeleteComBuf( pComBuf );
#ifdef	ID_USE_GET_IDENTITY
				GS_PutSemaphore( CIP_SID_IR_ST_DEVICE_STS_GET );
#endif
				return 0;
			}
#ifdef	ID_USE_GET_IDENTITY
		}
		GS_PutSemaphore( CIP_SID_IR_ST_DEVICE_STS_GET );
#endif
	}
	return 0;
}

/*---------------------------------------------------------------------------
** NA_DevRevisionGet
**---------------------------------------------------------------------------
*/
BOOL8	NA_DevRevisionGet( UINT16 iGetRevNum, DV_RevisionRequestType *pDvRevisionRequest )
{
	AppSidType nSid;

	nSid = ASID_DV_REVISION_1 + (UINT32)(iGetRevNum - 1);

	if( na_RegAppServiceTbl[ nSid ].pFunc == NULL )
	{
		return FALSE;
	}
	if( ( na_RegAppServiceTbl[ nSid ].pFunc )( (void*)pDvRevisionRequest ) != NA_SUCCESS )
	{
		return FALSE;
	}
	return TRUE;
}

/*---------------------------------------------------------------------------
** NA_NvParamExistIndiNonWait
**---------------------------------------------------------------------------
*/
void	NA_NvParamExistIndiNonWait( NvParamIdType nArea, BOOL8 fExist )
{
	CB_ComBufType			*pComBuf;
	ST_NvParamExistStsType	*pStNvParamExistSts;

	/* if( na_RegAppServiceTbl[ ASID_ST_NV_PARAM_EXIST_STATUS ].iDtskid == 0 ) */
	if( na_RegAppServiceTbl[ ASID_ST_NV_PARAM_EXIST_STATUS ].lApplicationId == 0 )
	{
		return;
	}
	pComBuf = CB_NewComBuf( sizeof( ST_NvParamExistStsType ) );
	CB_ExpandComBuf( pComBuf, sizeof( ST_NvParamExistStsType ) );
	pStNvParamExistSts = (ST_NvParamExistStsType *)CB_GetDataPtrComBuf( pComBuf );
	pStNvParamExistSts->nArea	= nArea;
	pStNvParamExistSts->fExist	= fExist;
	NA_AppServerWait( ASID_ST_NV_PARAM_EXIST_STATUS, (NaComBufType *)pComBuf, NA_RWAIT_NON );
}

/*---------------------------------------------------------------------------
** NA_NvStorageStsIndiNonWait
**---------------------------------------------------------------------------
*/
void	NA_NvStorageStsIndiNonWait( NvParamIdType nArea, NvMemErrCodeType nNvErrCode, UINT16 iStErrCode )
{
	CB_ComBufType		*pComBuf;
	ST_NvStorageStsType *pStNvStorageSts;

	/* if( na_RegAppServiceTbl[ ASID_ST_NV_STORAGE_STATUS ].iDtskid == 0 ) */
	if( na_RegAppServiceTbl[ ASID_ST_NV_STORAGE_STATUS ].lApplicationId == 0 )
	{
		return;
	}
	pComBuf = CB_NewComBuf( sizeof( ST_NvStorageStsType ) );
	CB_ExpandComBuf( pComBuf, sizeof( ST_NvStorageStsType ) );
	pStNvStorageSts = (ST_NvStorageStsType *)CB_GetDataPtrComBuf( pComBuf );
	pStNvStorageSts->nArea		= nArea;
	pStNvStorageSts->nNvErrCode = nNvErrCode;
	pStNvStorageSts->iStErrCode = iStErrCode;
	NA_AppServerWait( ASID_ST_NV_STORAGE_STATUS, (NaComBufType *)pComBuf, NA_RWAIT_NON );
}

/*---------------------------------------------------------------------------
** NA_NvUpdateIndiNonWait
**---------------------------------------------------------------------------
*/
void	NA_NvUpdateIndiNonWait( NvParamIdType nArea )
{
	CB_ComBufType		*pComBuf;
	ST_NvUpdateStsType	*pStNvUpdateSts;

	/* if( na_RegAppServiceTbl[ ASID_ST_NV_UPDATE_STATUS ].iDtskid == 0 ) */
	if( na_RegAppServiceTbl[ ASID_ST_NV_UPDATE_STATUS ].lApplicationId == 0 )
	{
		return;
	}
	pComBuf = CB_NewComBuf( sizeof( ST_NvUpdateStsType ) );
	CB_ExpandComBuf( pComBuf, sizeof( ST_NvUpdateStsType ) );
	pStNvUpdateSts = (ST_NvUpdateStsType *)CB_GetDataPtrComBuf( pComBuf );
	pStNvUpdateSts->nArea = nArea;
	NA_AppServerWait( ASID_ST_NV_UPDATE_STATUS, (NaComBufType *)pComBuf, NA_RWAIT_NON );
}

/*---------------------------------------------------------------------------
** NA_NvAccessStsIndiNonWait
**---------------------------------------------------------------------------
*/
void	NA_NvAccessStsIndiNonWait( NvParamIdType nArea, NvAccessCodeType nStsCode )
{
	CB_ComBufType		*pComBuf;
	ST_NvAccessStsType	*pStNvAccessSts;

	/* if( na_RegAppServiceTbl[ ASID_ST_NV_ACCESS_STATUS ].iDtskid == 0 ) */
	if( na_RegAppServiceTbl[ ASID_ST_NV_ACCESS_STATUS ].lApplicationId == 0 )
	{
		return;
	}
	pComBuf = CB_NewComBuf( sizeof( ST_NvAccessStsType ) );
	CB_ExpandComBuf( pComBuf, sizeof( ST_NvAccessStsType ) );
	pStNvAccessSts = (ST_NvAccessStsType *)CB_GetDataPtrComBuf( pComBuf );
	pStNvAccessSts->nArea		= nArea;
	pStNvAccessSts->nStsCode	= nStsCode;
	NA_AppServerWait( ASID_ST_NV_ACCESS_STATUS, (NaComBufType *)pComBuf, NA_RWAIT_NON );
}

/*---------------------------------------------------------------------------
** NA_NvParamErrorIndiNonWait
**---------------------------------------------------------------------------
*/
void	NA_NvParamErrorIndiNonWait( NvParamIdType nArea )
{
	CB_ComBufType		*pComBuf;
	ST_NvParamErrorType *pStNvParamError;

	/* if( na_RegAppServiceTbl[ ASID_ST_NV_PARAM_ERROR ].iDtskid == 0 ) */
	if( na_RegAppServiceTbl[ ASID_ST_NV_PARAM_ERROR ].lApplicationId == 0 )
	{
		return;
	}
	pComBuf = CB_NewComBuf( sizeof( ST_NvParamErrorType ) );
	CB_ExpandComBuf( pComBuf, sizeof( ST_NvParamErrorType ) );
	pStNvParamError = (ST_NvParamErrorType *)CB_GetDataPtrComBuf( pComBuf );
	pStNvParamError->nArea = nArea;
	NA_AppServerWait( ASID_ST_NV_PARAM_ERROR, (NaComBufType *)pComBuf, NA_RWAIT_NON );
}

/*---------------------------------------------------------------------------
** NA_CmStartScanIndiNonWait
**---------------------------------------------------------------------------
*/
void	NA_CmStartScanIndiNonWait( UINT32 lTid, UINT8 bType )
{
	CB_ComBufType		*pComBuf;
	ST_CmStartStopType	*pStCmStartScan;

	/* if( na_RegAppServiceTbl[ ASID_ST_CM_START_SCAN ].iDtskid == 0 ) */
	if( na_RegAppServiceTbl[ ASID_ST_CM_START_SCAN ].lApplicationId == 0 )
	{
		return;
	}
	pComBuf = CB_NewComBuf( sizeof( ST_CmStartStopType ) );
	CB_ExpandComBuf( pComBuf, sizeof( ST_CmStartStopType ) );
	pStCmStartScan = (ST_CmStartStopType *)CB_GetDataPtrComBuf( pComBuf );
	pStCmStartScan->lTid = lTid;
	pStCmStartScan->bType = bType;
	NA_AppServerWait( ASID_ST_CM_START_SCAN, (NaComBufType *)pComBuf, NA_RWAIT_NON );
}

/*---------------------------------------------------------------------------
** NA_CmStopScanIndiNonWait
**---------------------------------------------------------------------------
*/
void	NA_CmStopScanIndiNonWait( UINT32 lTid, UINT8 bType )
{
	CB_ComBufType		*pComBuf;
	ST_CmStartStopType	*pStCmStopScan;

	/* if( na_RegAppServiceTbl[ ASID_ST_CM_STOP_SCAN ].iDtskid == 0 ) */
	if( na_RegAppServiceTbl[ ASID_ST_CM_STOP_SCAN ].lApplicationId == 0 )
	{
		return;
	}
	pComBuf = CB_NewComBuf( sizeof( ST_CmStartStopType ) );
	CB_ExpandComBuf( pComBuf, sizeof( ST_CmStartStopType ) );
	pStCmStopScan = (ST_CmStartStopType *)CB_GetDataPtrComBuf( pComBuf );
	pStCmStopScan->lTid = lTid;
	pStCmStopScan->bType = bType;
	NA_AppServerWait( ASID_ST_CM_STOP_SCAN, (NaComBufType *)pComBuf, NA_RWAIT_NON );
}

/*---------------------------------------------------------------------------
** NA_CmOrgErrOpenIndiNonWait
**---------------------------------------------------------------------------
*/
void	NA_CmOrgErrOpenIndiNonWait( UINT16 iErrCode, UINT16 iInstanceId, UINT8 bPort, UINT8 bMac )
{
	CB_ComBufType		*pComBuf;
	ST_CmOrgOpenErrType *pCmOrgOpenErr;

	/* if( na_RegAppServiceTbl[ ASID_ST_CM_ORG_ERR_OPEN ].iDtskid == 0 ) */
	if( na_RegAppServiceTbl[ ASID_ST_CM_ORG_ERR_OPEN ].lApplicationId == 0 )
	{
		return;
	}
	pComBuf = CB_NewComBuf( sizeof( ST_CmOrgOpenErrType ) );
	CB_ExpandComBuf( pComBuf, sizeof( ST_CmOrgOpenErrType ) );
	pCmOrgOpenErr = (ST_CmOrgOpenErrType *)CB_GetDataPtrComBuf( pComBuf );
	pCmOrgOpenErr->iErrCode 				= iErrCode;
	pCmOrgOpenErr->iInstanceId				= iInstanceId;
	pCmOrgOpenErr->xNetworkId.PortNum.BYTE	= bPort;
	pCmOrgOpenErr->xNetworkId.Address.FixAd = bMac;
	NA_AppServerWait( ASID_ST_CM_ORG_ERR_OPEN, (NaComBufType *)pComBuf, NA_RWAIT_NON );
}

/*---------------------------------------------------------------------------
** NA_CmOrgTmoOpenIndiNonWait
**---------------------------------------------------------------------------
*/
void	NA_CmOrgTmoOpenIndiNonWait( UINT16 iErrCode, UINT16 iInstanceId, UINT8 bPort, UINT8 bMac )
{
	CB_ComBufType		*pComBuf;
	ST_CmOrgOpenErrType *pCmOrgOpenErr;

	/* if( na_RegAppServiceTbl[ ASID_ST_CM_ORG_TMO_OPEN ].iDtskid == 0 ) */
	if( na_RegAppServiceTbl[ ASID_ST_CM_ORG_TMO_OPEN ].lApplicationId == 0 )
	{
		return;
	}
	pComBuf = CB_NewComBuf( sizeof( ST_CmOrgOpenErrType ) );
	CB_ExpandComBuf( pComBuf, sizeof( ST_CmOrgOpenErrType ) );
	pCmOrgOpenErr = (ST_CmOrgOpenErrType *)CB_GetDataPtrComBuf( pComBuf );
	pCmOrgOpenErr->iErrCode 				= iErrCode;
	pCmOrgOpenErr->iInstanceId				= iInstanceId;
	pCmOrgOpenErr->xNetworkId.PortNum.BYTE	= bPort;
	pCmOrgOpenErr->xNetworkId.Address.FixAd = bMac;
	NA_AppServerWait( ASID_ST_CM_ORG_TMO_OPEN, (NaComBufType *)pComBuf, NA_RWAIT_NON );
}

/*---------------------------------------------------------------------------
** NA_CmOrgRegistConTblIndiNonWait
**---------------------------------------------------------------------------
*/
void	NA_CmOrgRegistConTblIndiNonWait( ST_CmOrgRegistConTblType *pOrgRegistConTbl )
{
	CB_ComBufType	*pComBuf;
	UINT16			iParamSize;

	/* if( na_RegAppServiceTbl[ ASID_ST_CM_ORG_REGIST_TBL ].iDtskid == 0 ) */
	if( na_RegAppServiceTbl[ ASID_ST_CM_ORG_REGIST_TBL ].lApplicationId == 0 )
	{
		return;
	}
	iParamSize = sizeof( ST_CmOrgRegistConTblType ) + ( pOrgRegistConTbl->iParamNum * sizeof( ST_OrgConParamType ) );
	pComBuf = CB_NewComBuf( iParamSize );
	CB_PrependComBuf( pComBuf, pOrgRegistConTbl, iParamSize );
	NA_AppServerWait( ASID_ST_CM_ORG_REGIST_TBL, (NaComBufType *)pComBuf, NA_RWAIT_NON );
}

/*---------------------------------------------------------------------------
** NA_CmOrgOpenIndiNonWait
**---------------------------------------------------------------------------
*/
void	NA_CmOrgOpenIndiNonWait( UINT32 lTid, UINT16 iProduceCid, UINT16 iConsumeCid, UINT16 iInstanceId, UINT8 bPort, UINT8 bMac )
{
	CB_ComBufType			*pComBuf;
	ST_CmOrgOpenStatusType	*pCmOrgOpenStatus;

	/* if( na_RegAppServiceTbl[ ASID_ST_CM_ORG_OPEN ].iDtskid == 0 ) */
	if( na_RegAppServiceTbl[ ASID_ST_CM_ORG_OPEN ].lApplicationId == 0 )
	{
		return;
	}
	pComBuf = CB_NewComBuf( sizeof( ST_CmOrgOpenStatusType ) );
	CB_ExpandComBuf( pComBuf, sizeof( ST_CmOrgOpenStatusType ) );
	pCmOrgOpenStatus = (ST_CmOrgOpenStatusType *)CB_GetDataPtrComBuf( pComBuf );
	pCmOrgOpenStatus->lTid						= lTid;
	pCmOrgOpenStatus->iProduceCid				= iProduceCid;
	pCmOrgOpenStatus->iConsumeCid				= iConsumeCid;
	pCmOrgOpenStatus->iInstanceId				= iInstanceId;
	pCmOrgOpenStatus->xNetworkId.PortNum.BYTE	= bPort;
	pCmOrgOpenStatus->xNetworkId.Address.FixAd	= bMac;
	NA_AppServerWait( ASID_ST_CM_ORG_OPEN, (NaComBufType *)pComBuf, NA_RWAIT_NON );
}
/*---------------------------------------------------------------------------
** NA_PtOfflineIndiNonWait
**---------------------------------------------------------------------------
*/
void	NA_PtOfflineIndiNonWait( UINT8 bPortNum )
{
	CB_ComBufType		*pComBuf;
	ST_PtLineStsType	*pStPtLineSts;

	/* if( na_RegAppServiceTbl[ ASID_ST_PT_OFFLINE_STATUS ].iDtskid == 0 ) */
	if( na_RegAppServiceTbl[ ASID_ST_PT_OFFLINE_STATUS ].lApplicationId == 0 )
	{
		return;
	}
	pComBuf = CB_NewComBuf( sizeof( ST_PtLineStsType ) );
	CB_ExpandComBuf( pComBuf, sizeof( ST_PtLineStsType ) );
	pStPtLineSts = (ST_PtLineStsType *)CB_GetDataPtrComBuf( pComBuf );
	pStPtLineSts->bPortNum	= bPortNum;
	NA_AppServerWait( ASID_ST_PT_OFFLINE_STATUS, (NaComBufType *)pComBuf, NA_RWAIT_NON );
}
/*---------------------------------------------------------------------------
** NA_CmGenCloseIndiNonWait
**---------------------------------------------------------------------------
*/
#ifdef	NA_USE_C3_INDICATE
void	NA_CmGenCloseIndiNonWait( UINT32 lTid )
{
	CB_ComBufType			*pComBuf;
	ST_CmGenCloseStatusType *pCmGenCloseStatus;

	/* if( na_RegAppServiceTbl[ ASID_ST_CM_GEN_CLOSE ].iDtskid == 0 ) */
	if( na_RegAppServiceTbl[ ASID_ST_CM_GEN_CLOSE ].lApplicationId == 0 )
	{
		return;
	}
	pComBuf = CB_NewComBuf( sizeof( ST_CmGenCloseStatusType ) );
	CB_ExpandComBuf( pComBuf, sizeof( ST_CmGenCloseStatusType ) );
	pCmGenCloseStatus		= (ST_CmGenCloseStatusType *)CB_GetDataPtrComBuf( pComBuf );
	pCmGenCloseStatus->lTid = lTid;
	NA_AppServerWait( ASID_ST_CM_GEN_CLOSE, (NaComBufType *)pComBuf, NA_RWAIT_NON );
}
#endif
/*---------------------------------------------------------------------------
** NA_CmOrgCloseIndiNonWait
**---------------------------------------------------------------------------
*/
void	NA_CmOrgCloseIndiNonWait( UINT32 lTid, UINT16 iInstanceId, UINT8 bPort, UINT8 bMac )
{
	CB_ComBufType			*pComBuf;
	ST_CmOrgCloseStatusType *pCmOrgCloseStatus;

	/* if( na_RegAppServiceTbl[ ASID_ST_CM_ORG_CLOSE ].iDtskid == 0 ) */
	if( na_RegAppServiceTbl[ ASID_ST_CM_ORG_CLOSE ].lApplicationId == 0 )
	{
		return;
	}
	pComBuf = CB_NewComBuf( sizeof( ST_CmOrgCloseStatusType ) );
	CB_ExpandComBuf( pComBuf, sizeof( ST_CmOrgCloseStatusType ) );
	pCmOrgCloseStatus = (ST_CmOrgCloseStatusType *)CB_GetDataPtrComBuf( pComBuf );
	pCmOrgCloseStatus->lTid 					= lTid;
	pCmOrgCloseStatus->iInstanceId				= iInstanceId;
	pCmOrgCloseStatus->xNetworkId.PortNum.BYTE	= bPort;
	pCmOrgCloseStatus->xNetworkId.Address.FixAd = bMac;
	NA_AppServerWait( ASID_ST_CM_ORG_CLOSE, (NaComBufType *)pComBuf, NA_RWAIT_NON );
}

/*---------------------------------------------------------------------------
** NA_CmOrgTimeoutIndiNonWait
**---------------------------------------------------------------------------
*/
void	NA_CmOrgTimeoutIndiNonWait( UINT32 lTid, UINT16 iInstanceId, UINT8 bPort, UINT8 bMac )
{
	CB_ComBufType			*pComBuf;
	ST_CmOrgCloseStatusType *pCmOrgCloseStatus;

	/* if( na_RegAppServiceTbl[ ASID_ST_CM_ORG_TIMEOUT ].iDtskid == 0 ) */
	if( na_RegAppServiceTbl[ ASID_ST_CM_ORG_TIMEOUT ].lApplicationId == 0 )
	{
		return;
	}
	pComBuf = CB_NewComBuf( sizeof( ST_CmOrgCloseStatusType ) );
	CB_ExpandComBuf( pComBuf, sizeof( ST_CmOrgCloseStatusType ) );
	pCmOrgCloseStatus = (ST_CmOrgCloseStatusType *)CB_GetDataPtrComBuf( pComBuf );
	pCmOrgCloseStatus->lTid 					= lTid;
	pCmOrgCloseStatus->iInstanceId				= iInstanceId;
	pCmOrgCloseStatus->xNetworkId.PortNum.BYTE	= bPort;
	pCmOrgCloseStatus->xNetworkId.Address.FixAd = bMac;
	NA_AppServerWait( ASID_ST_CM_ORG_TIMEOUT, (NaComBufType *)pComBuf, NA_RWAIT_NON );
}

/*---------------------------------------------------------------------------
** NA_CmTrgOpenIndiNonWait
**---------------------------------------------------------------------------
*/
void	NA_CmTrgOpenIndiNonWait( UINT32 lTid, UINT16 iProduceCid, UINT16 iConsumeCid, UINT8 bPort, UINT8 bMac )
{
	CB_ComBufType			*pComBuf;
	ST_CmTrgOpenStatusType	*pCmTrgOpenStatus;

	/* if( na_RegAppServiceTbl[ ASID_ST_CM_TRG_OPEN ].iDtskid == 0 ) */
	if( na_RegAppServiceTbl[ ASID_ST_CM_TRG_OPEN ].lApplicationId == 0 )
	{
		return;
	}
	pComBuf = CB_NewComBuf( sizeof( ST_CmTrgOpenStatusType ) );
	CB_ExpandComBuf( pComBuf, sizeof( ST_CmTrgOpenStatusType ) );
	pCmTrgOpenStatus = (ST_CmTrgOpenStatusType *)CB_GetDataPtrComBuf( pComBuf );
	pCmTrgOpenStatus->lTid						= lTid;
	pCmTrgOpenStatus->iProduceCid				= iProduceCid;
	pCmTrgOpenStatus->iConsumeCid				= iConsumeCid;
	pCmTrgOpenStatus->xNetworkId.PortNum.BYTE	= bPort;
	pCmTrgOpenStatus->xNetworkId.Address.FixAd	= bMac;
	NA_AppServerWait( ASID_ST_CM_TRG_OPEN, (NaComBufType *)pComBuf, NA_RWAIT_NON );
}

/*---------------------------------------------------------------------------
** NA_CmTrgCloseIndiNonWait
**---------------------------------------------------------------------------
*/
void	NA_CmTrgCloseIndiNonWait( UINT32 lTid, UINT8 bPort, UINT8 bMac )
{
	CB_ComBufType			*pComBuf;
	ST_CmTrgCloseStatusType *pCmTrgCloseStatus;

	/* if( na_RegAppServiceTbl[ ASID_ST_CM_TRG_CLOSE ].iDtskid == 0 ) */
	if( na_RegAppServiceTbl[ ASID_ST_CM_TRG_CLOSE ].lApplicationId == 0 )
	{
		return;
	}
	pComBuf = CB_NewComBuf( sizeof( ST_CmTrgCloseStatusType ) );
	CB_ExpandComBuf( pComBuf, sizeof( ST_CmTrgCloseStatusType ) );
	pCmTrgCloseStatus = (ST_CmTrgCloseStatusType *)CB_GetDataPtrComBuf( pComBuf );
	pCmTrgCloseStatus->lTid 					= lTid;
	pCmTrgCloseStatus->xNetworkId.PortNum.BYTE	= bPort;
	pCmTrgCloseStatus->xNetworkId.Address.FixAd = bMac;
	NA_AppServerWait( ASID_ST_CM_TRG_CLOSE, (NaComBufType *)pComBuf, NA_RWAIT_NON );
}

/*---------------------------------------------------------------------------
** NA_CmTrgTimeoutIndiNonWait
**---------------------------------------------------------------------------
*/
void	NA_CmTrgTimeoutIndiNonWait( UINT32 lTid, UINT8 bPort, UINT8 bMac )
{
	CB_ComBufType			*pComBuf;
	ST_CmTrgCloseStatusType *pCmTrgCloseStatus;

	/* if( na_RegAppServiceTbl[ ASID_ST_CM_TRG_TIMEOUT ].iDtskid == 0 ) */
	if( na_RegAppServiceTbl[ ASID_ST_CM_TRG_TIMEOUT ].lApplicationId == 0 )
	{
		return;
	}
	pComBuf = CB_NewComBuf( sizeof( ST_CmTrgCloseStatusType ) );
	CB_ExpandComBuf( pComBuf, sizeof( ST_CmTrgCloseStatusType ) );
	pCmTrgCloseStatus = (ST_CmTrgCloseStatusType *)CB_GetDataPtrComBuf( pComBuf );
	pCmTrgCloseStatus->lTid 					= lTid;
	pCmTrgCloseStatus->xNetworkId.PortNum.BYTE	= bPort;
	pCmTrgCloseStatus->xNetworkId.Address.FixAd = bMac;
	NA_AppServerWait( ASID_ST_CM_TRG_TIMEOUT, (NaComBufType *)pComBuf, NA_RWAIT_NON );
}

/*---------------------------------------------------------------------------
** NA_CmGenOpenIndiNonWait
**---------------------------------------------------------------------------
*/
#ifdef	NA_USE_C3_INDICATE
void	NA_CmGenOpenIndiNonWait( UINT32 lTid, UINT32 lAid, UINT8 bType, UINT8 bClass, UINT8 bPart1, UINT32 lMac1, UINT8 bPart2, UINT32 lMac2 )
{
	UINT8					*pbNetworkId1, *pbNetworkId2;
	UINT16					iSize1, iSize2;
	UINT16					iPadSize;
	CB_ComBufType			*pComBuf;
	UINT8					*pbDat;
	ST_CmGenOpenStatusType	*pCmGenOpenStatus;

	/* if( na_RegAppServiceTbl[ ASID_ST_CM_GEN_OPEN ].iDtskid == 0 ) */
	if( na_RegAppServiceTbl[ ASID_ST_CM_GEN_OPEN ].lApplicationId == 0 )
	{
		return;
	}
	pbNetworkId1 = (UINT8 *)GS_Malloc( 20 );
	iSize1 = CI_PhyMacToNetworkId( bPart1, lMac1, pbNetworkId1 );
	if( bType == ST_CM_TYPE_BRIDGE )
	{
		pbNetworkId2	= (UINT8 *)GS_Malloc( 20 );
		iSize2			= CI_PhyMacToNetworkId( bPart2, lMac2, pbNetworkId2 );
	}
	else
	{
		pbNetworkId2	= NULL;
		iSize2			= 0;
	}
	iPadSize = ( 4 - ( ( iSize1 + iSize2 ) & 0x0003 ) ) & 0x0003;
	pComBuf = CB_NewComBuf( 12 + iSize1 + iSize2 + iPadSize );
	if( iPadSize != 0 )
	{
		CB_ExpandComBuf( pComBuf, iPadSize );
		pbDat = (UINT8 *)CB_GetDataPtrComBuf( pComBuf );
		UC_SetMem( pbDat, 0x00, iPadSize );
	}
	if( iSize2 != 0 )
	{
		CB_ExpandComBuf( pComBuf, iSize2 );
		pbDat = (UINT8 *)CB_GetDataPtrComBuf( pComBuf );
		UC_CopyMem( pbDat, pbNetworkId2, iSize2 );
	}
	CB_ExpandComBuf( pComBuf, iSize1 );
	pbDat = (UINT8 *)CB_GetDataPtrComBuf( pComBuf );
	UC_CopyMem( pbDat, pbNetworkId1, iSize1 );
	GS_Free( pbNetworkId1 );
	if( pbNetworkId2 != NULL )
	{
		GS_Free( pbNetworkId2 );
	}
	CB_ExpandComBuf( pComBuf, 12 );
	pCmGenOpenStatus = (ST_CmGenOpenStatusType *)CB_GetDataPtrComBuf( pComBuf );
	pCmGenOpenStatus->lTid		= lTid;
	pCmGenOpenStatus->lAid		= lAid;
	pCmGenOpenStatus->bType 	= bType;
	pCmGenOpenStatus->bClass	= bClass;
	pCmGenOpenStatus->iPad1 	= 0x00;
	NA_AppServerWait( ASID_ST_CM_GEN_OPEN, (NaComBufType *)pComBuf, NA_RWAIT_NON );
}
#endif

/*---------------------------------------------------------------------------
** NA_CmGenTimeoutIndiNonWait
**---------------------------------------------------------------------------
*/
#ifdef	NA_USE_C3_INDICATE
void	NA_CmGenTimeoutIndiNonWait( UINT32 lTid )
{
	CB_ComBufType			*pComBuf;
	ST_CmGenCloseStatusType *pCmGenCloseStatus;

	/* if( na_RegAppServiceTbl[ ASID_ST_CM_GEN_TIMEOUT ].iDtskid == 0 ) */
	if( na_RegAppServiceTbl[ ASID_ST_CM_GEN_TIMEOUT ].lApplicationId == 0 )
	{
		return;
	}
	pComBuf = CB_NewComBuf( sizeof( ST_CmGenCloseStatusType ) );
	CB_ExpandComBuf( pComBuf, sizeof( ST_CmGenCloseStatusType ) );
	pCmGenCloseStatus		= (ST_CmGenCloseStatusType *)CB_GetDataPtrComBuf( pComBuf );
	pCmGenCloseStatus->lTid = lTid;
	NA_AppServerWait( ASID_ST_CM_GEN_TIMEOUT, (NaComBufType *)pComBuf, NA_RWAIT_NON );
}
#endif

/*---------------------------------------------------------------------------
** NA_CmGenRegistConTblIndiNonWait
**---------------------------------------------------------------------------
*/
#ifdef	NA_USE_C3_INDICATE
void	NA_CmGenRegistConTblIndiNonWait( ST_CmGenRegistConTblType *pGenRegistConTbl )
{
	CB_ComBufType	*pComBuf;
	UINT16			iParamSize;

	/* if( na_RegAppServiceTbl[ ASID_ST_CM_GEN_REGIST_TBL ].iDtskid == 0 ) */
	if( na_RegAppServiceTbl[ ASID_ST_CM_GEN_REGIST_TBL ].lApplicationId == 0 )
	{
		return;
	}
	iParamSize = sizeof( ST_CmGenRegistConTblType ) + ( pGenRegistConTbl->iParamNum * sizeof( UINT16 ) );
	pComBuf = CB_NewComBuf( iParamSize );
	CB_PrependComBuf( pComBuf, pGenRegistConTbl, iParamSize );
	NA_AppServerWait( ASID_ST_CM_GEN_REGIST_TBL, (NaComBufType *)pComBuf, NA_RWAIT_NON );
}
#endif


/*---------------------------------------------------------------------------
** NA_PtOnlineIndiNonWait
**---------------------------------------------------------------------------
*/
void	NA_PtOnlineIndiNonWait( UINT8 bPortNum )
{
	CB_ComBufType		*pComBuf;
	ST_PtLineStsType	*pStPtLineSts;

	/* if( na_RegAppServiceTbl[ ASID_ST_PT_ONLINE_STATUS ].iDtskid == 0 ) */
	if( na_RegAppServiceTbl[ ASID_ST_PT_ONLINE_STATUS ].lApplicationId == 0 )
	{
		return;
	}
	pComBuf = CB_NewComBuf( sizeof( ST_PtLineStsType ) );
	CB_ExpandComBuf( pComBuf, sizeof( ST_PtLineStsType ) );
	pStPtLineSts = (ST_PtLineStsType *)CB_GetDataPtrComBuf( pComBuf );
	pStPtLineSts->bPortNum	= bPortNum;
	NA_AppServerWait( ASID_ST_PT_ONLINE_STATUS, (NaComBufType *)pComBuf, NA_RWAIT_NON );
}


/*---------------------------------------------------------------------------
** NA_PtDuplicateMacIdIndiNonWait
**---------------------------------------------------------------------------
*/
void	NA_PtDuplicateMacIdIndiNonWait( UINT8 bPortNum, UINT8 bMacId )
{
	CB_ComBufType		*pComBuf;
	CI_NetworkIdType	*pCiNetworkId;

	/* if( na_RegAppServiceTbl[ ASID_ST_PT_DUPLICATE_MACID_STATUS ].iDtskid == 0 ) */
	if( na_RegAppServiceTbl[ ASID_ST_PT_DUPLICATE_MACID_STATUS ].lApplicationId == 0 )
	{
		return;
	}
	pComBuf = CB_NewComBuf( sizeof( CI_NetworkIdType ) );
	CB_ExpandComBuf( pComBuf, sizeof( CI_NetworkIdType ) );
	pCiNetworkId = (CI_NetworkIdType *)CB_GetDataPtrComBuf( pComBuf );
	pCiNetworkId->PortNum.BYTE	= bPortNum;
	pCiNetworkId->Address.FixAd = bMacId;
	NA_AppServerWait( ASID_ST_PT_DUPLICATE_MACID_STATUS, (NaComBufType *)pComBuf, NA_RWAIT_NON );
}

/*---------------------------------------------------------------------------
** NA_PtConfigErrIndiNonWait
**---------------------------------------------------------------------------
*/
void	NA_PtConfigErrIndiNonWait( UINT8 bPortNum, UINT16 iErrCode )
{
	CB_ComBufType		*pComBuf;
	ST_PtConfigErrType	*pPtConfigErr;

	/* if( na_RegAppServiceTbl[ ASID_ST_PT_CONFIG_ERR_STATUS ].iDtskid == 0 ) */
	if( na_RegAppServiceTbl[ ASID_ST_PT_CONFIG_ERR_STATUS ].lApplicationId == 0 )
	{
		return;
	}
	pComBuf = CB_NewComBuf( sizeof( ST_PtConfigErrType ) );
	CB_ExpandComBuf( pComBuf, sizeof( ST_PtConfigErrType ) );
	pPtConfigErr = (ST_PtConfigErrType *)CB_GetDataPtrComBuf( pComBuf );
	pPtConfigErr->bPortNum	= bPortNum;
	pPtConfigErr->iErrCode	= iErrCode;
	NA_AppServerWait( ASID_ST_PT_CONFIG_ERR_STATUS, (NaComBufType *)pComBuf, NA_RWAIT_NON );
}

/*---------------------------------------------------------------------------
** NA_PtControllerFaultIndiNonWait
**---------------------------------------------------------------------------
*/
void	NA_PtControllerFaultIndiNonWait( UINT8 bPortNum, PtContFaultIdType nFaultCode )
{
	CB_ComBufType			*pComBuf;
	ST_PtContFaultStsType	*pStPtContFaultSts;

	/* if( na_RegAppServiceTbl[ ASID_ST_PT_CONTROLLER_FAULT_STATUS ].iDtskid == 0 ) */
	if( na_RegAppServiceTbl[ ASID_ST_PT_CONTROLLER_FAULT_STATUS ].lApplicationId == 0 )
	{
		return;
	}
	pComBuf = CB_NewComBuf( sizeof( ST_PtContFaultStsType ) );
	CB_ExpandComBuf( pComBuf, sizeof( ST_PtContFaultStsType ) );
	pStPtContFaultSts = (ST_PtContFaultStsType *)CB_GetDataPtrComBuf( pComBuf );
	pStPtContFaultSts->bPortNum 	= bPortNum;
	pStPtContFaultSts->nFaultCode	= nFaultCode;
	NA_AppServerWait( ASID_ST_PT_CONTROLLER_FAULT_STATUS, (NaComBufType *)pComBuf, NA_RWAIT_NON );
}

/*---------------------------------------------------------------------------
** NA_PtKeeperStsIndiNonWait
**---------------------------------------------------------------------------
*/
void	NA_PtKeeperStsIndiNonWait( ST_PtKeeperStsType *pStPtKeeperSts )
{
	CB_ComBufType	*pComBuf;

	if( na_RegAppServiceTbl[ ASID_ST_PT_KEEPER_STATUS ].pFunc != NULL )
	{
		( na_RegAppServiceTbl[ ASID_ST_PT_KEEPER_STATUS ].pFunc )( (void*)pStPtKeeperSts );
		return;
	}
	/* if( na_RegAppServiceTbl[ ASID_ST_PT_KEEPER_STATUS ].iDtskid == 0 ) */
	if( na_RegAppServiceTbl[ ASID_ST_PT_KEEPER_STATUS ].lApplicationId == 0 )
	{
		return;
	}
	pComBuf = CB_NewComBuf( sizeof( ST_PtKeeperStsType ) );
	CB_PrependComBuf( pComBuf, pStPtKeeperSts, sizeof( ST_PtKeeperStsType ) );
	NA_AppServerWait( ASID_ST_PT_KEEPER_STATUS, (NaComBufType *)pComBuf, NA_RWAIT_NON );
}

/*---------------------------------------------------------------------------
** NA_UmHandleCheck
**---------------------------------------------------------------------------
*/
#ifdef	TN_USE_ACCESS_RIGHT
StatusType	NA_UmHandleCheck( UM_HandleCheckType *pUmHandleCheck )
{
	CB_ComBufType	*pComBuf;
	NaStatusType	eNaStatus;

	if( na_RegAppServiceTbl[ ASID_UM_HANDLE_CHECK ].pFunc != NULL )
	{
		return( ( na_RegAppServiceTbl[ ASID_UM_HANDLE_CHECK ].pFunc )( (void*)pUmHandleCheck ) );
	}
	/* if( na_RegAppServiceTbl[ ASID_UM_HANDLE_CHECK ].iDtskid != 0 ) */
	if( na_RegAppServiceTbl[ ASID_UM_HANDLE_CHECK ].lApplicationId != 0 )
	{
		pComBuf = CB_NewComBuf( sizeof( UM_HandleCheckType ) );
		CB_PrependComBuf( pComBuf, pUmHandleCheck, sizeof( UM_HandleCheckType ) );
		eNaStatus = NA_AppServerWait( ASID_UM_HANDLE_CHECK, (NaComBufType *)pComBuf, NA_RWAIT_EVENT );
		CB_DeleteComBuf( pComBuf );
		return( eNaStatus );
	}
	return( NA_UNSUPPORTED_REQUEST );
}
#endif

/*---------------------------------------------------------------------------
** NA_UmIdIndicate
**---------------------------------------------------------------------------
*/
#ifdef	TN_USE_ACCESS_RIGHT
void	NA_UmIdIndicate( UM_IdIndicateType *pUmIdIndicate )
{
	CB_ComBufType	*pComBuf;

	if( na_RegAppServiceTbl[ ASID_UM_ID_INDICATE ].pFunc != NULL )
	{
		( na_RegAppServiceTbl[ ASID_UM_ID_INDICATE ].pFunc )( (void*)pUmIdIndicate );
		return;
	}
	/* if( na_RegAppServiceTbl[ ASID_UM_ID_INDICATE ].iDtskid == 0 ) */
	if( na_RegAppServiceTbl[ ASID_UM_ID_INDICATE ].lApplicationId == 0 )
	{
		return;
	}
	pComBuf = CB_NewComBuf( sizeof( UM_IdIndicateType ) );
	CB_PrependComBuf( pComBuf, pUmIdIndicate, sizeof( UM_IdIndicateType ) );
	NA_AppServerWait( ASID_UM_ID_INDICATE, (NaComBufType *)pComBuf, NA_RWAIT_NON );
}
#endif

/*---------------------------------------------------------------------------
** NA_UmAccessCheck
**---------------------------------------------------------------------------
*/
#ifdef	TN_USE_ACCESS_RIGHT
StatusType	NA_UmAccessCheck( void )
{
	if( na_RegAppServiceTbl[ ASID_UM_ACCESS_CHECK ].pFunc != NULL )
	{
		return( ( na_RegAppServiceTbl[ ASID_UM_ACCESS_CHECK ].pFunc )( NULL ) );
	}
	/* if( na_RegAppServiceTbl[ ASID_UM_ACCESS_CHECK ].iDtskid != 0 ) */
	if( na_RegAppServiceTbl[ ASID_UM_ACCESS_CHECK ].lApplicationId != 0 )
	{
		return( NA_AppServerWait( ASID_UM_ACCESS_CHECK, NULL, NA_RWAIT_EVENT ) );
	}
	return( NA_SUCCESS );
}
#endif

/*---------------------------------------------------------------------------
** NA_UmAccessLockIndicate
**---------------------------------------------------------------------------
*/
#ifdef	TN_USE_ACCESS_RIGHT
void	NA_UmAccessLockIndicate( void )
{
	if( na_RegAppServiceTbl[ ASID_UM_ACCESS_LOCK ].pFunc != NULL )
	{
		( na_RegAppServiceTbl[ ASID_UM_ACCESS_LOCK ].pFunc )( NULL );
		return;
	}
	/* if( na_RegAppServiceTbl[ ASID_UM_ACCESS_LOCK ].iDtskid == 0 ) */
	if( na_RegAppServiceTbl[ ASID_UM_ACCESS_LOCK ].lApplicationId == 0 )
	{
		return;
	}
	NA_AppServerWait( ASID_UM_ACCESS_LOCK, NULL, NA_RWAIT_NON );
}
#endif

/*---------------------------------------------------------------------------
** NA_UmAccessReleaseIndicate
**---------------------------------------------------------------------------
*/
#ifdef	TN_USE_ACCESS_RIGHT
void	NA_UmAccessReleaseIndicate( void )
{
	if( na_RegAppServiceTbl[ ASID_UM_ACCESS_RELEASE ].pFunc != NULL )
	{
		( na_RegAppServiceTbl[ ASID_UM_ACCESS_RELEASE ].pFunc )( NULL );
		return;
	}
	/* if( na_RegAppServiceTbl[ ASID_UM_ACCESS_RELEASE ].iDtskid == 0 ) */
	if( na_RegAppServiceTbl[ ASID_UM_ACCESS_RELEASE ].lApplicationId == 0 )
	{
		return;
	}
	NA_AppServerWait( ASID_UM_ACCESS_RELEASE, NULL, NA_RWAIT_NON );
}
#endif

/*---------------------------------------------------------------------------
** NA_UmNvLockIndicate
**---------------------------------------------------------------------------
*/
#ifdef	TN_USE_ACCESS_RIGHT
void	NA_UmNvLockIndicate( void )
{
	if( na_RegAppServiceTbl[ ASID_UM_NV_LOCK ].pFunc != NULL )
	{
		( na_RegAppServiceTbl[ ASID_UM_NV_LOCK ].pFunc )( NULL );
		return;
	}
	/* if( na_RegAppServiceTbl[ ASID_UM_NV_LOCK ].iDtskid == 0 ) */
	if( na_RegAppServiceTbl[ ASID_UM_NV_LOCK ].lApplicationId == 0 )
	{
		return;
	}
	NA_AppServerWait( ASID_UM_NV_LOCK, NULL, NA_RWAIT_NON );
}
#endif

/*---------------------------------------------------------------------------
** NA_UmNvReleaseIndicate
**---------------------------------------------------------------------------
*/
#ifdef	TN_USE_ACCESS_RIGHT
void	NA_UmNvReleaseIndicate( void )
{
	if( na_RegAppServiceTbl[ ASID_UM_NV_RELEASE ].pFunc != NULL )
	{
		( na_RegAppServiceTbl[ ASID_UM_NV_RELEASE ].pFunc )( NULL );
		return;
	}
	/* if( na_RegAppServiceTbl[ ASID_UM_NV_RELEASE ].iDtskid == 0 ) */
	if( na_RegAppServiceTbl[ ASID_UM_NV_RELEASE ].lApplicationId == 0 )
	{
		return;
	}
	NA_AppServerWait( ASID_UM_NV_RELEASE, NULL, NA_RWAIT_NON );
}
#endif

/*---------------------------------------------------------------------------
** NA_ServiceRegistCheck
**---------------------------------------------------------------------------
*/
BOOL8	NA_ServiceRegistCheck( AppSidType AppSid )
{
	if( na_RegAppServiceTbl[ AppSid ].pFunc != NULL )
	{
		return TRUE;
	}
	/* if( na_RegAppServiceTbl[ AppSid ].iDtskid != 0 ) */
	if( na_RegAppServiceTbl[ AppSid ].lApplicationId != 0 )
	{
		return TRUE;
	}
	return FALSE;
}

