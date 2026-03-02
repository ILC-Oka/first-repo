/****************************************************************************
** (C)	Copyright OMRON Corporation 2001,2002-2007 : All Rights Reserved
*****************************************************************************
*/
/*****************************************************************************
** Description
** -----------
** CIP Interface Services Module.
*****************************************************************************
*/
/*-----debug-----*/
enum { eDebug = 0 };

#include <CiComm.h>

#ifdef CD_EN_OBJECTS
#include <stdio.h>
#include <string.h>
#include "eusvc.h"
#endif

#include <ab.h> 		/* basic services API public interfaces 		   */
#include <gs.h> 		/* General Services 							   */
#include <cb.h> 		/* ComBuf support								   */

#ifdef	SY_USE_SERVICE
#include <sy.h> 		/* Assembly Object public interfaces			   */
#endif

#ifdef	TN_USE_SERVICE
#include "tn.h" 			/* Tag name server Object public interfaces 	   */
#endif

#include "na.h" 			/* CIP application public interface 			   */
#include "cd.h" 			/* Communications Device public interfaces		   */

#ifdef CD_SM_OBJECTS
#include "cn.h" 			/* ControlNet object public interfaces			   */
#include "sm.h" 			/* Smac driver internal definitions 			   */
#endif

#ifdef CD_EN_OBJECTS
#include "en.h" 			/* Ethernet CD public interfaces				   */
#include "tp.h" 			/* TCP/IP interface public interfaces			   */
#include "ei.h"				/* Ethernet List Identity public interfaces		   */
#ifdef	EN_USE_CLASS_1
#include "er.h"				/* Ethernet real-time driver public interfaces	   */
#endif
#endif

#include "mg.h"
#include "na_inf.h" 		/* CIP application private interface			   */

#include <FgwError.h>
#include <vardata.h>


static void na_SrvNamAddObject( CIPAppCell* cell );
static void na_SrvNamAddObject2( CIPAppCell* cell );
static void na_SrvNamAddObject3( CIPAppCell* cell );
static void na_SrvNamDelObject( CIPAppCell* cell );
static void na_SrvNauMessageSend( CIPAppCell* cell );
static void na_SrvC3ConnectionOpen(CIPAppCell* cell);
static void na_SrvC3ConnectionClose(CIPAppCell* cell);
static void na_SrvC3MessageSend(CIPAppCell* cell);
static void na_SrvRespRxExplicit3( CIPAppCell* cell );
static void na_SrvGetCIPObjectClassID(CIPAppCell* cell);
static void na_SrvGetCIPObjectList(CIPAppCell* cell);
static void na_SrvGetEIPNodeListRequest( CIPAppCell* cell );
static void na_SrvGetCIPCoreSupportVersionList( CIPAppCell* cell );
static void na_SrvRegisterAppService( CIPAppCell* cell );

#if 0	//not_use
static void na_SrvNamClose( NA_MessageType *na_msg );
static void na_SrvNamChangeMac( NA_MessageType *na_msg );
static void na_SrvNamClearParam( NA_MessageType *na_msg );
static void na_SrvNa1StartScan( NA_MessageType *na_msg );
static void na_SrvNa1StopScan( NA_MessageType *na_msg );
static void na_SrvNa1CloseConnect( NA_MessageType *na_msg );
static void na_SrvNa1RunIdle( NA_MessageType *na_msg );
static void na_SrvNacGetModerator( NA_MessageType *na_msg );
static void na_SrvNacTxAvailSts( NA_MessageType *na_msg );
static void na_SrvNatIoiGetByName( NA_MessageType *na_msg );
static void na_SrvNatIoiGetByNameEx( NA_MessageType *na_msg );
static void na_SrvNatNameGetByTnIns( NA_MessageType *na_msg );
static void na_SrvNatHandleRelease( NA_MessageType *na_msg );
static void na_SrvNadCipAbortPackets( NA_MessageType *na_msg );
static void na_SrvNadIpAbortPackets( NA_MessageType *na_msg );
static void na_SrvNadGetPerformance( NA_MessageType *na_msg );
static void na_SrvNaiGetProductName( NA_MessageType *na_msg );
static void na_SrvNaiGetIdentity( NA_MessageType *na_msg );
static void na_SrvNaaGetAssemblyTable( NA_MessageType *na_msg );
static void na_SrvRespSend( NA_MessageType *na_msg, NaStatusType eNaStatus );
#endif

/****************************************************************************
** Public data
*****************************************************************************
*/
extern GS_MsgQueueType gSrvObjectTaskQueue;
extern na_RegAppServiceType na_RegAppServiceTbl[ ASID_LAST_NUMBER ];
extern AppCallbackFunction gAppCallbacks[];
extern na_RespCodeIndexType na_RespCodeIndexTbl[ ASID_LAST_NUMBER ];
extern UINT16 na_RespCodeIndexMax;
extern na_DataType na_s;
extern const ID	AppSrvRespEid[];
extern const BOOL8 AppSrvRespUse[];
extern const NvParamIdType na_UseNvParamId[];

extern void			mr_RegisterObject( MR_RegistrationTrrblType *pTrrbl );
extern StatusType	MR_GetCIPObjectListService( NA_ClassInfoParamType** psList, UINT32 *lObjectNum );
extern StatusType	MR_GetCIPObjectClassIDService( NA_ClassInfoParamType* psNA_ClassInfoParam );

#ifdef CD_EN_OBJECTS
/* extern GS_MsgQueueType	TP_xQid; */
/* extern GS_MsgQueueType	EL_xQid; */
#endif

extern	CIPAppHandle gNaAppHandle;

static CIPCoreVersionDataType	sCIPCoreSupportVersionList;

/****************************************************************************
** Private Globals
*****************************************************************************
*/
const NA_pFuncCommandType2 NaSrvCommandFunc[ NSID_LAST_NUMBER ] =
{
	NULL,
	/*
	** Network maintenance service
	*/
	NULL,												/*na_SrvNamOpen,			*/
	NULL,												/*na_SrvNamClose,			*/
	NULL,												/*na_SrvNamChangeMac,		*/
 	na_SrvNamAddObject,
	na_SrvNamAddObject2,
	na_SrvNamAddObject3,
	na_SrvNamDelObject,
	NULL,												/*na_SrvNamClearParam,		*/
	/*
	** UCMM message service
	*/
	na_SrvNauMessageSend,
	na_SrvNauMessageSend,
	/*
	** I/O connection service
	*/
	NULL,												/*na_SrvNa1StartScan,		*/
	NULL,												/*na_SrvNa1StopScan,		*/
	NULL,												/*na_SrvNa1CloseConnect,	*/
	NULL,												/*na_SrvNa1RunIdle,			*/
	/*
	** ControlNet service
	*/
	NULL,												/*na_SrvNacGetModerator,	*/
	NULL,												/*na_SrvNacTxAvailSts,		*/
	/*
	** TNS service
	*/
	NULL,												/*na_SrvNatIoiGetByName,	*/
	NULL,												/*na_SrvNatIoiGetByNameEx,	*/
	NULL,												/*na_SrvNatNameGetByTnIns,	*/
	NULL,												/*na_SrvNatHandleRelease,	*/
	/*
	** Diagnostic service
	*/
	NULL,												/*na_SrvNadCipAbortPackets,	*/
	NULL,												/*na_SrvNadIpAbortPackets,	*/
	NULL,												/*na_SrvNadGetPerformance,	*/
	/*
	** Device information service
	*/
	NULL,												/*na_SrvNaiGetProductName,	*/
	NULL,												/*na_SrvNaiGetIdentity,		*/
	/*
	** Assembly service
	*/
	NULL,												/*na_SrvNaaGetAssemblyTable,*/
	/*
	** Class3 Connection service
	*/
	na_SrvC3ConnectionOpen,
	na_SrvC3ConnectionClose,
	na_SrvC3MessageSend,

	/*
	** NetworkWho Request service
	*/
	na_SrvGetEIPNodeListRequest,
	/*
	** CIPCore Infomation Service
	*/
	na_SrvGetCIPObjectClassID,
	na_SrvGetCIPObjectList,
 	na_SrvGetCIPCoreSupportVersionList,
	na_SrvRegisterAppService
};

/****************************************************************************
**
** Private Services
**
*****************************************************************************
*/
#if 0
/*---------------------------------------------------------------------------
** na_SrvNamOpen()
**---------------------------------------------------------------------------
*/
static void na_SrvNamOpen( NA_MessageType* na_msg )
{
	NA_OpenParamType	*pOpenParam;
	CD_OnlineTrrblType	*pOnlineTrrbl;
	UINT8				*pb;

	pOpenParam = (NA_OpenParamType *)CB_GetDataPtrComBuf( na_msg->pComBuf );

	pOnlineTrrbl = GS_NewTrrbl( CD_OnlineTrrblType );
	pOnlineTrrbl->eRequest = TREQ_GO_ONLINE;
	pOnlineTrrbl->bPort = pOpenParam->xNetworkId.PortNum.BIT.Id;
	pOnlineTrrbl->xUserHandle = (void *)na_msg;
	pOnlineTrrbl->xReturnQueue = gSrvObjectTaskQueue;

	if( pOpenParam->xNetworkId.PortNum.BIT.ExtSize == 0 )
	{
		/*----- -----*/
		pOnlineTrrbl->FixAd = pOpenParam->xNetworkId.Address.FixAd;
		GS_PutMsgQueue( CD_p[ pOpenParam->xNetworkId.PortNum.BIT.Id ].xConfigQid, pOnlineTrrbl );
		return;
	}

	/*----- -----*/
	if( ( pOpenParam->xNetworkId.Address.FlexAd.AdSize == 0 )
	||	( pOpenParam->xNetworkId.Address.FlexAd.AdSize > EN_TCP_MAX_HOSTNAME_LENGTH ) )
	{
		GS_DeleteTrrbl( pOnlineTrrbl );
		na_ResponseSend( na_msg, NA_BAD_PARAM_SIZE, NULL, NULL, CIPAPP_EVENTID_TYPE_NORMAL );
		return;
	}

	/*----- -----*/
	pOnlineTrrbl->FlexAd.AdSize = pOpenParam->xNetworkId.Address.FlexAd.AdSize;
	pb = &pOpenParam->xNetworkId.Address.FlexAd.AdSize;
	pb++;
	UC_CopyMem( &pOnlineTrrbl->FlexAd.Ad[ 0 ], pb, pOpenParam->xNetworkId.Address.FlexAd.AdSize );
	GS_PutMsgQueue( CD_p[ pOpenParam->xNetworkId.PortNum.BIT.Id ].xConfigQid, pOnlineTrrbl );
}
#endif /*0*/

#if 0	//not_use
/*---------------------------------------------------------------------------
** na_SrvNamClose()
**---------------------------------------------------------------------------
*/
static void na_SrvNamClose( NA_MessageType *na_msg )
{
	NA_CloseParamType	*pCloseParam;
	CD_OnlineTrrblType	*pOnlineTrrbl;

	pCloseParam = (NA_CloseParamType *)CB_GetDataPtrComBuf( na_msg->pComBuf );

	pOnlineTrrbl = GS_NewTrrbl( CD_OnlineTrrblType );
	pOnlineTrrbl->bPort 		= pCloseParam->bPortNum;
	pOnlineTrrbl->eRequest		= TREQ_GO_OFFLINE;
	pOnlineTrrbl->xUserHandle	= (void *)na_msg;
	pOnlineTrrbl->xReturnQueue	= gSrvObjectTaskQueue;

	GS_PutMsgQueue( CD_p[ pCloseParam->bPortNum ].xConfigQid, pOnlineTrrbl );
}
#endif

#if 0	//not_use
/*---------------------------------------------------------------------------
** na_SrvNamChangeMac()
**---------------------------------------------------------------------------
*/
static void na_SrvNamChangeMac( NA_MessageType *na_msg )
{
	NA_ChangeMacParamType	*pChangeMacParam;
	CD_OnlineTrrblType		*pOnlineTrrbl;
	UINT8					*pb;

	pChangeMacParam = (NA_ChangeMacParamType *)CB_GetDataPtrComBuf( na_msg->pComBuf );

	pOnlineTrrbl = GS_NewTrrbl( CD_OnlineTrrblType );
	pOnlineTrrbl->eRequest		= TREQ_CHANGE_MAC_ID;
	pOnlineTrrbl->bPort 		= pChangeMacParam->xNetworkId.PortNum.BIT.Id;
	pOnlineTrrbl->xUserHandle	= (void *)na_msg;
	pOnlineTrrbl->xReturnQueue	= gSrvObjectTaskQueue;
	if( pChangeMacParam->xNetworkId.PortNum.BIT.ExtSize == 0 )
	{
		pOnlineTrrbl->FixAd = pChangeMacParam->xNetworkId.Address.FixAd;
		GS_PutMsgQueue( CD_p[ pChangeMacParam->xNetworkId.PortNum.BIT.Id ].xConfigQid, pOnlineTrrbl );
	}
	else
	{
		if( ( pChangeMacParam->xNetworkId.Address.FlexAd.AdSize == 0 )||
			( pChangeMacParam->xNetworkId.Address.FlexAd.AdSize > EN_TCP_MAX_HOSTNAME_LENGTH ) )
		{
			GS_DeleteTrrbl( pOnlineTrrbl );
			na_ResponseSend( na_msg, NA_BAD_PARAM_SIZE, NULL, 0, CIPAPP_EVENTID_TYPE_NORMAL );
		}
		else
		{
			pOnlineTrrbl->FlexAd.AdSize = pChangeMacParam->xNetworkId.Address.FlexAd.AdSize;
			pb = &pChangeMacParam->xNetworkId.Address.FlexAd.AdSize;
			pb++;
			UC_CopyMem( &pOnlineTrrbl->FlexAd.Ad[ 0 ], pb, pChangeMacParam->xNetworkId.Address.FlexAd.AdSize );
			GS_PutMsgQueue( CD_p[ pChangeMacParam->xNetworkId.PortNum.BIT.Id ].xConfigQid, pOnlineTrrbl );
		}
	}
}
#endif

/*---------------------------------------------------------------------------
** na_SrvNamAddObject()
**---------------------------------------------------------------------------
*/
static void na_SrvNamAddObject( CIPAppCell* cell )
{
	NA_MessageType* 			received_na_msg;
	NA_MessageType* 			na_msg				= NULL;
	CB_ComBufType* 				pReqComBuf			= NULL;
	NA_AddObj3ParamType*		psAddObjParam;
	NaStatusType 				eNaStatus 			= NA_SUCCESS;
	IOVector 					vector[5];
	int							vectorCount = 5;
	int							returnVectorCount;
	na_RespDataSendReqType		sRespDataSendReq = { 0 };


	/*----- Get Receive Cell Data -----*/
	returnVectorCount = CIPAppCell_deserializeDataWithoutCopy( cell, &received_na_msg, vector, vectorCount );
	if ( returnVectorCount <= vectorCount )
	{
		/*----- Build na_msg -----*/
		na_msg = (NA_MessageType*)calloc( 1,sizeof( *na_msg ) );
		if( na_msg != NULL )
		{
			memcpy( na_msg, received_na_msg, sizeof( *na_msg ) );

			/*----- Make Add application object service parameter -----*/
			pReqComBuf = CB_NewComBuf( sizeof( NA_AddObj3ParamType ) );
			if( pReqComBuf != NULL )
			{
				if( vector[0].iov_len == sizeof( NA_AddObj3ParamType ) )
				{
					CB_PrependComBuf( pReqComBuf, (UINT8*)( vector[0].iov_base ), sizeof( NA_AddObj3ParamType ) );
					na_msg->pComBuf = (NaComBufType*)pReqComBuf;
					psAddObjParam = (NA_AddObj3ParamType*)CB_GetDataPtrComBuf( pReqComBuf );

					/*----- Call MG_AddAppObject -----*/
					eNaStatus = MG_AddAppObject( psAddObjParam, gSrvObjectTaskQueue, (void *)na_msg, FALSE );
				}
				else
				{
					eNaStatus = NA_BAD_PARAM_SIZE;
				}
			}
			else
			{
				eNaStatus = NA_RESOURCES_UNAVAILABLE;
			}
		}
		else
		{
			eNaStatus = NA_RESOURCES_UNAVAILABLE;
		}
	}
	else
	{
		eNaStatus = NA_RESOURCES_UNAVAILABLE;
	}

	/*----- Send Error message -----*/
	if( eNaStatus != NA_SUCCESS )
	{
		if( pReqComBuf != NULL )
		{
			CB_DeleteComBuf( pReqComBuf );
		}
		sRespDataSendReq.iSize = (UINT16)vector[0].iov_len;
		sRespDataSendReq.pData = (void*)vector[0].iov_base;
		na_ResponseSend( received_na_msg, eNaStatus, (na_RespDataSendReqType*)&sRespDataSendReq, 1, CIPAPP_EVENTID_TYPE_NORMAL );
		if( na_msg != NULL )
		{
			free( na_msg );
		}
	}
	return;
}

/*---------------------------------------------------------------------------
** na_SrvNamAddObject2()
**---------------------------------------------------------------------------
*/
static void na_SrvNamAddObject2( CIPAppCell* cell )
{
	NA_MessageType* 			received_na_msg;
	NA_MessageType* 			na_msg				= NULL;
	CB_ComBufType* 				pReqComBuf			= NULL;
	NA_AddObj3ParamType*	psAddObjParam;
	NaStatusType 				eNaStatus 			= NA_SUCCESS;
	IOVector 					vector[5];
	int							vectorCount = 5;
	int							returnVectorCount;
	na_RespDataSendReqType		sRespDataSendReq = { 0 };


	/*----- Get Receive Cell Data -----*/
	returnVectorCount = CIPAppCell_deserializeDataWithoutCopy( cell, &received_na_msg, vector, vectorCount );
	if ( returnVectorCount <= vectorCount )
	{
		/*----- Build na_msg -----*/
		na_msg = (NA_MessageType*)calloc( 1,sizeof( *na_msg ) );
		if( na_msg != NULL )
		{
			memcpy( na_msg, received_na_msg, sizeof( *na_msg ) );

			/*----- Make Add application object service parameter -----*/
			pReqComBuf = CB_NewComBuf( sizeof( NA_AddObj3ParamType ) );
			if( pReqComBuf != NULL )
			{
				if( vector[0].iov_len == sizeof( NA_AddObj3ParamType ) )
				{
					CB_PrependComBuf( pReqComBuf, (UINT8*)( vector[0].iov_base ), sizeof( NA_AddObj3ParamType ) );
					na_msg->pComBuf = (NaComBufType*)pReqComBuf;
					psAddObjParam = (NA_AddObj3ParamType*)CB_GetDataPtrComBuf( pReqComBuf );

					/*----- Call MG_AddAppObject -----*/
					eNaStatus = MG_AddAppObject( psAddObjParam, gSrvObjectTaskQueue, (void *)na_msg, TRUE );
				}
				else
				{
					eNaStatus = NA_BAD_PARAM_SIZE;
				}
			}
			else
			{
				eNaStatus = NA_RESOURCES_UNAVAILABLE;
			}
		}
		else
		{
			eNaStatus = NA_RESOURCES_UNAVAILABLE;
		}
	}
	else
	{
		eNaStatus = NA_RESOURCES_UNAVAILABLE;
	}

	/*----- Send Error message -----*/
	if( eNaStatus != NA_SUCCESS )
	{
		if( pReqComBuf != NULL )
		{
			CB_DeleteComBuf( pReqComBuf );
		}
		sRespDataSendReq.iSize = (UINT16)vector[0].iov_len;
		sRespDataSendReq.pData = (void*)vector[0].iov_base;
		na_ResponseSend( received_na_msg, eNaStatus, (na_RespDataSendReqType*)&sRespDataSendReq, 1, CIPAPP_EVENTID_TYPE_NORMAL );
		if( na_msg != NULL )
		{
			free( na_msg );
		}
	}
	return;
}

/*---------------------------------------------------------------------------
** na_SrvNamAddObject3()
**---------------------------------------------------------------------------
*/
static void na_SrvNamAddObject3( CIPAppCell* cell )
{
	NA_MessageType* 				received_na_msg;
	NA_MessageType* 				na_msg				= NULL;
	CB_ComBufType* 					pReqComBuf			= NULL;
	NA_AddObj3ParamType*		psAddObjParam;
	NaStatusType 					eNaStatus 			= NA_SUCCESS;
	IOVector 						vector[5];
	int								vectorCount = 5;
	int								returnVectorCount;
	na_RespDataSendReqType			sRespDataSendReq = { 0 };


	/*----- Get Receive Cell Data -----*/
	returnVectorCount = CIPAppCell_deserializeDataWithoutCopy( cell, &received_na_msg, vector, vectorCount );
	if ( returnVectorCount <= vectorCount )
	{

		/*----- Build na_msg -----*/
		na_msg = (NA_MessageType*)calloc( 1,sizeof( *na_msg ) );
		if( na_msg != NULL )
		{
			memcpy( na_msg, received_na_msg, sizeof( *na_msg ) );

			/*----- Make Add application object service parameter -----*/
			pReqComBuf = CB_NewComBuf( sizeof( NA_AddObj3ParamType ) );
			if( pReqComBuf != NULL )
			{
				if( vector[0].iov_len == sizeof( NA_AddObj3ParamType ) )
				{
					CB_PrependComBuf( pReqComBuf, (UINT8*)( vector[0].iov_base ), sizeof( NA_AddObj3ParamType ) );
					na_msg->pComBuf = (NaComBufType*)pReqComBuf;
					psAddObjParam = (NA_AddObj3ParamType*)CB_GetDataPtrComBuf( pReqComBuf );

					/*----- Call MG_AddAppObject -----*/
					eNaStatus = MG_AddAppObject3( psAddObjParam, gSrvObjectTaskQueue, (void *)na_msg /*, FALSE */ );
				}
				else
				{
					eNaStatus = NA_BAD_PARAM_SIZE;
				}
			}
			else
			{
				eNaStatus = NA_RESOURCES_UNAVAILABLE;
			}
		}
		else
		{
			eNaStatus = NA_RESOURCES_UNAVAILABLE;
		}
	}
	else
	{
		eNaStatus = NA_RESOURCES_UNAVAILABLE;
	}

	/*----- Send Error message -----*/
	if( eNaStatus != NA_SUCCESS )
	{
		if( pReqComBuf != NULL )
		{
			CB_DeleteComBuf( pReqComBuf );
		}
		sRespDataSendReq.iSize = (UINT16)vector[0].iov_len;
		sRespDataSendReq.pData = (void*)vector[0].iov_base;
		na_ResponseSend( received_na_msg, eNaStatus, (na_RespDataSendReqType*)&sRespDataSendReq, 1, CIPAPP_EVENTID_TYPE_NORMAL );
		if( na_msg != NULL )
		{
			free( na_msg );
		}
	}
	return;
}

/*---------------------------------------------------------------------------
** na_SrvNamDelObject()
**---------------------------------------------------------------------------
*/
static void na_SrvNamDelObject( CIPAppCell* cell )
{

	NA_MessageType* 		received_na_msg;
	NA_MessageType* 		na_msg				= NULL;
	CB_ComBufType* 			pReqComBuf			= NULL;
	NA_DelObjParamType*		psDelObjParam;
	NaStatusType 			eNaStatus 			= NA_SUCCESS;
	IOVector 				vector[5];
	int						vectorCount = 5;
	int						returnVectorCount;
	na_RespDataSendReqType	sRespDataSendReq = { 0 };

	/*----- Get Receive Cell Data -----*/
	returnVectorCount = CIPAppCell_deserializeDataWithoutCopy( cell, &received_na_msg, vector, vectorCount );
	if ( returnVectorCount <= vectorCount )
	{
		/*----- Build na_msg -----*/
		na_msg = (NA_MessageType*)calloc( 1,sizeof (*na_msg ) );
		if( na_msg != NULL )
		{
			memcpy( na_msg, received_na_msg, sizeof( *na_msg ) );

			/*----- Make Del application object service parameter -----*/
			pReqComBuf = CB_NewComBuf( sizeof( NA_DelObjParamType ) );
			if( pReqComBuf != NULL )
			{
				if( sizeof( NA_DelObjParamType ) == vector[0].iov_len )
				{
					CB_PrependComBuf( pReqComBuf, (UINT8*)( vector[0].iov_base ), sizeof( NA_DelObjParamType ) );
					na_msg->pComBuf = (NaComBufType*)pReqComBuf;
					psDelObjParam = (NA_DelObjParamType*)CB_GetDataPtrComBuf( pReqComBuf );

					/*----- Call MG_DelAppObject -----*/
					eNaStatus = MG_DelAppObject( psDelObjParam, gSrvObjectTaskQueue, (void *)na_msg );
				}
				else
				{
					eNaStatus = NA_BAD_PARAM_SIZE;
				}
			}
			else
			{
				eNaStatus = NA_RESOURCES_UNAVAILABLE;
			}
		}
		else
		{
			eNaStatus = NA_RESOURCES_UNAVAILABLE;
		}
	}
	else
	{
		eNaStatus = NA_RESOURCES_UNAVAILABLE;
	}
	/*----- Send Error message -----*/
	if( eNaStatus != NA_SUCCESS )
	{
		if( pReqComBuf != NULL )
		{
			CB_DeleteComBuf( pReqComBuf );
		}
		sRespDataSendReq.iSize = (UINT16)vector[0].iov_len;
		sRespDataSendReq.pData = (void*)vector[0].iov_base;
		na_ResponseSend( received_na_msg, eNaStatus, (na_RespDataSendReqType*)&sRespDataSendReq, 1, CIPAPP_EVENTID_TYPE_NORMAL );
		if( na_msg != NULL )
		{
			free( na_msg );
		}
	}
	return;
}

#if 0	//not_use
/*---------------------------------------------------------------------------
** na_SrvNamClearParam()
**---------------------------------------------------------------------------
*/
static void na_SrvNamClearParam( NA_MessageType *na_msg )
{
	NV_ReqTrrblType 	*NvMsg;
#ifdef CD_EN_OBJECTS
	EN_ClearTrrblType	*EnMsg;
#endif

	if( na_UseNvParamId[ 0 ] != NV_PARAM_LAST_ID )
	{
		if( GS_GetSemaphorePoll( CIP_SID_NV_RESOURCE ) == GS_OK )
		{
			NvMsg = GS_NewTrrbl( NV_ReqTrrblType );
			NvMsg->nArea		= na_UseNvParamId[ 0 ];
			NvMsg->eRequest 	= TREQ_NV_CLEAR;
			NvMsg->xReturnQueue = gSrvObjectTaskQueue;
			NvMsg->xUserHandle	= (void *)na_msg;
			GS_PutMsgQueue( NV_xQid, NvMsg );

			na_s.pClearParamMsg = NULL;
		}
		else
		{
			na_s.pClearParamMsg = na_msg;
		}
	}
	else
	{
#ifdef CD_EN_OBJECTS
		if( GS_GetSemaphorePoll( CIP_SID_EV_RESOURCE ) == GS_OK )
		{
			EnMsg = GS_NewTrrbl( EN_ClearTrrblType );
			EnMsg->eRequest 	= TREQ_EN_PARAM_CLEAR;
			EnMsg->xReturnQueue = gSrvObjectTaskQueue;
			EnMsg->xUserHandle	= (void *)na_msg;
			EnMsg->iAreaIndex	= 0;
			GS_PutMsgQueue( TP_xQid, EnMsg );

			na_s.pClearParamMsg = NULL;
		}
		else
		{
			na_s.pClearParamMsg = na_msg;
		}
#else
		na_ResponseSend( na_msg, NA_SUCCESS, NULL, 0, CIPAPP_EVENTID_TYPE_NORMAL );
#endif
	}
}
#endif

/*---------------------------------------------------------------------------
** na_SrvNauMessageSend()
**---------------------------------------------------------------------------
*/
static void na_SrvNauMessageSend(
	CIPAppCell* cell
	)
{
	NA_MessageType* 	 received_na_msg;
	NA_MessageType* 	 na_msg;
	NaStatusType 		 eNaStatus = NA_SUCCESS;
	NA_SendMsgParamType* pNaSendMsgParam;
	CB_ComBufType* 		 pReqComBuf;
	CB_ComBufType* 		 explicitMessage;
	CB_ComBufType* 		 targetPath = NULL;

	IOVector vector[5];
	int vectorCount = 5;
	int returnVectorCount;
	na_RespDataSendReqType			asRespDataSendReq[2] = {{0,0},{0,0}};
	NA_UCMMReplyHeaderType			sUCMMReplyHeader = { 0 };


	/*-----scatter received data to IOVector-----*/
	returnVectorCount = CIPAppCell_deserializeDataWithoutCopy( cell, &received_na_msg, vector, vectorCount);
	if ( returnVectorCount > vectorCount )
	{
		/* ERROR */
		sUCMMReplyHeader.bGeneralStatus = CI_GRC_CONN_RELATED_FAILURE;
		sUCMMReplyHeader.bReplyService = ( *(BYTE*)vector[2].iov_base | CI_SC_REPLY_MASK );
		asRespDataSendReq[0].iSize = vector[0].iov_len;
		asRespDataSendReq[0].pData = vector[0].iov_base;
		asRespDataSendReq[1].iSize = sizeof(NA_UCMMReplyHeaderType);
		asRespDataSendReq[1].pData = &sUCMMReplyHeader;
		eNaStatus = NA_RESOURCES_UNAVAILABLE;		/* 2008/06/09 Errorの場合にもNA_SUCCESSが返るため、修正 */
		if( ( received_na_msg->iSrvcode  & NA_SERVICE_CODE_MASK ) == NSID_NAU_MESSAGE_SEND )
		{
			na_ResponseSend( received_na_msg, eNaStatus, &asRespDataSendReq[0], 2, CIPAPP_EVENTID_TYPE_EXPMSG );
		}
		else
		{
			na_ResponseSend( received_na_msg, eNaStatus, &asRespDataSendReq[0], 2, CIPAPP_EVENTID_TYPE_NORMAL );
		}
		return;
	}

	if( ( na_msg = (NA_MessageType*)calloc( 1, sizeof(*na_msg) ) ) == NULL )
	{
		/* ERROR */
		sUCMMReplyHeader.bGeneralStatus = CI_GRC_CONN_RELATED_FAILURE;
		sUCMMReplyHeader.bReplyService = ( *(BYTE*)vector[2].iov_base | CI_SC_REPLY_MASK );
		asRespDataSendReq[0].iSize = vector[0].iov_len;
		asRespDataSendReq[0].pData = vector[0].iov_base;
		asRespDataSendReq[1].iSize = sizeof(NA_UCMMReplyHeaderType);
		asRespDataSendReq[1].pData = &sUCMMReplyHeader;
		eNaStatus = NA_RESOURCES_UNAVAILABLE;		/* 2008/06/09 Errorの場合にもNA_SUCCESSが返るため、修正 */
		if( ( received_na_msg->iSrvcode  & NA_SERVICE_CODE_MASK ) == NSID_NAU_MESSAGE_SEND )
		{
			na_ResponseSend( received_na_msg, eNaStatus, &asRespDataSendReq[0], 2, CIPAPP_EVENTID_TYPE_EXPMSG );
		}
		else
		{
			na_ResponseSend( received_na_msg, eNaStatus, &asRespDataSendReq[0], 2, CIPAPP_EVENTID_TYPE_NORMAL );
		}
		return;
	}
	memcpy(na_msg, received_na_msg, sizeof(*na_msg));

	/*-----vector[0]:NA_SendMsgParamType-----*/
	if( ( pReqComBuf = CB_NewComBuf( sizeof(NA_SendMsgParamType) ) ) == NULL )
	{
		/* ERROR */
		sUCMMReplyHeader.bGeneralStatus = CI_GRC_CONN_RELATED_FAILURE;
		sUCMMReplyHeader.bReplyService = ( *(BYTE*)vector[2].iov_base | CI_SC_REPLY_MASK );
		asRespDataSendReq[0].iSize = vector[0].iov_len;
		asRespDataSendReq[0].pData = vector[0].iov_base;
		asRespDataSendReq[1].iSize = sizeof(NA_UCMMReplyHeaderType);
		asRespDataSendReq[1].pData = &sUCMMReplyHeader;
		eNaStatus = NA_RESOURCES_UNAVAILABLE;		/* 2008/06/09 Errorの場合にもNA_SUCCESSが返るため、修正 */
		if( ( received_na_msg->iSrvcode  & NA_SERVICE_CODE_MASK ) == NSID_NAU_MESSAGE_SEND )
		{
			na_ResponseSend( received_na_msg, eNaStatus, &asRespDataSendReq[0], 2, CIPAPP_EVENTID_TYPE_EXPMSG );
		}
		else
		{
			na_ResponseSend( received_na_msg, eNaStatus, &asRespDataSendReq[0], 2, CIPAPP_EVENTID_TYPE_NORMAL );
		}
		free( na_msg );
		return;
	}
	CB_PrependComBuf( pReqComBuf, (UINT8*)(vector[0].iov_base), vector[0].iov_len);
	na_msg->pComBuf = (NaComBufType*)pReqComBuf;

	/*-----vector[1]:TargetPath-----*/
	if( vector[1].iov_len != 0 )
	{
		targetPath = CB_NewComBuf(vector[1].iov_len);
		if( targetPath == NULL )
		{
			/* ERROR */
			CB_DeleteComBuf( pReqComBuf );
			sUCMMReplyHeader.bGeneralStatus = CI_GRC_CONN_RELATED_FAILURE;
			sUCMMReplyHeader.bReplyService = ( *(BYTE*)vector[2].iov_base | CI_SC_REPLY_MASK );
			asRespDataSendReq[0].iSize = vector[0].iov_len;
			asRespDataSendReq[0].pData = vector[0].iov_base;
			asRespDataSendReq[1].iSize = sizeof(NA_UCMMReplyHeaderType);
			asRespDataSendReq[1].pData = &sUCMMReplyHeader;
			eNaStatus = NA_RESOURCES_UNAVAILABLE;		/* 2008/06/09 Errorの場合にもNA_SUCCESSが返るため、修正 */
			if( ( received_na_msg->iSrvcode  & NA_SERVICE_CODE_MASK ) == NSID_NAU_MESSAGE_SEND )
			{
				na_ResponseSend( received_na_msg, eNaStatus, &asRespDataSendReq[0], 2, CIPAPP_EVENTID_TYPE_EXPMSG );
			}
			else
			{
				na_ResponseSend( received_na_msg, eNaStatus, &asRespDataSendReq[0], 2, CIPAPP_EVENTID_TYPE_NORMAL );
			}
			free( na_msg );
			return;
		}
		else
		{
			CB_PrependComBuf( targetPath, (UINT8*)(vector[1].iov_base), vector[1].iov_len);
		}
	}

	/*-----vector[2]:explicitMessage-----*/
	explicitMessage = CB_NewComBuf(vector[2].iov_len);
	if( explicitMessage == NULL )
	{
		/* ERROR */
		CB_DeleteComBuf( pReqComBuf );
		if( targetPath != NULL )
		{
			CB_DeleteComBuf( targetPath );
		}
		sUCMMReplyHeader.bGeneralStatus = CI_GRC_CONN_RELATED_FAILURE;
		sUCMMReplyHeader.bReplyService = ( *(BYTE*)vector[2].iov_base | CI_SC_REPLY_MASK );
		asRespDataSendReq[0].iSize = vector[0].iov_len;
		asRespDataSendReq[0].pData = vector[0].iov_base;
		asRespDataSendReq[1].iSize = sizeof(NA_UCMMReplyHeaderType);
		asRespDataSendReq[1].pData = &sUCMMReplyHeader;
		eNaStatus = NA_RESOURCES_UNAVAILABLE;		/* 2008/06/09 Errorの場合にもNA_SUCCESSが返るため、修正 */
		if( ( received_na_msg->iSrvcode  & NA_SERVICE_CODE_MASK ) == NSID_NAU_MESSAGE_SEND )
		{
			na_ResponseSend( received_na_msg, eNaStatus, &asRespDataSendReq[0], 2, CIPAPP_EVENTID_TYPE_EXPMSG );
		}
		else
		{
			na_ResponseSend( received_na_msg, eNaStatus, &asRespDataSendReq[0], 2, CIPAPP_EVENTID_TYPE_NORMAL );
		}
		free( na_msg );
		return;
	}
	CB_PrependComBuf( explicitMessage, (UINT8*)(vector[2].iov_base), vector[2].iov_len);
	pNaSendMsgParam = (NA_SendMsgParamType*)CB_GetDataPtrComBuf(pReqComBuf);
	pNaSendMsgParam->pTargetPath = (NaComBufType*)targetPath;
	pNaSendMsgParam->pExpMessage = (NaComBufType*)explicitMessage;

	eNaStatus = MG_UcmmClientSend( pNaSendMsgParam, gSrvObjectTaskQueue, (void *)na_msg );
	if( eNaStatus != NA_SUCCESS )
	{
		CHECKPOINT;
		/* ERROR */
		CB_DeleteComBuf( pReqComBuf );
		if( targetPath != NULL )
		{
			CB_DeleteComBuf( targetPath );
		}
		CB_DeleteComBuf( explicitMessage );
		sUCMMReplyHeader.bGeneralStatus = CI_GRC_CONN_RELATED_FAILURE;
		sUCMMReplyHeader.bReplyService = ( *(BYTE*)vector[2].iov_base | CI_SC_REPLY_MASK );
		asRespDataSendReq[0].iSize = vector[0].iov_len;
		asRespDataSendReq[0].pData = vector[0].iov_base;
		asRespDataSendReq[1].iSize = sizeof(NA_UCMMReplyHeaderType);
		asRespDataSendReq[1].pData = &sUCMMReplyHeader;
		if( ( received_na_msg->iSrvcode  & NA_SERVICE_CODE_MASK ) == NSID_NAU_MESSAGE_SEND )
		{
			na_ResponseSend( received_na_msg, eNaStatus, &asRespDataSendReq[0], 2, CIPAPP_EVENTID_TYPE_EXPMSG );
		}
		else
		{
			na_ResponseSend( received_na_msg, eNaStatus, &asRespDataSendReq[0], 2, CIPAPP_EVENTID_TYPE_NORMAL );
		}
		free( na_msg );
	}
	return;
}

#if 0	//not_use
/*---------------------------------------------------------------------------
** na_SrvNa1StartScan()
**---------------------------------------------------------------------------
*/
static void na_SrvNa1StartScan( NA_MessageType *na_msg )
{
	CM_C1AllowTrrblType *C1Allow;
	NA_C1ConnUnitType	*pNaC1Start;

	pNaC1Start = (NA_C1ConnUnitType *)CB_GetDataPtrComBuf( na_msg->pComBuf );
	switch( pNaC1Start->bType )
	{
		case CM_ALL_CONNECTION:
		case CM_TARGET_CONNECTION:
			C1Allow = GS_NewTrrbl( CM_C1AllowTrrblType );
			C1Allow->eRequest		= TREQ_C1_CONNECT_ENABLE;
			C1Allow->bConnUnit		= pNaC1Start->bType;
			C1Allow->xReturnQueue	= gSrvObjectTaskQueue;
			C1Allow->xUserHandle	= (void *)na_msg;
			GS_PutMsgQueue( CM_xQid, C1Allow );
			break;
		case CM_ORIGINATOR_CONNECTION:
		case CM_TID_CONNECTION:
		default:
			na_ResponseSend( na_msg, NA_BAD_PARAM_VALUE, NULL, 0, CIPAPP_EVENTID_TYPE_NORMAL );
			break;
	}
}

/*---------------------------------------------------------------------------
** na_SrvNa1StopScan()
**---------------------------------------------------------------------------
*/
static void na_SrvNa1StopScan( NA_MessageType *na_msg )
{
	CM_C1AllowTrrblType *C1Allow;
	NA_C1ConnUnitType	*pNaC1Stop;

	pNaC1Stop = (NA_C1ConnUnitType *)CB_GetDataPtrComBuf( na_msg->pComBuf );
	switch ( pNaC1Stop->bType )
	{
	case CM_ALL_CONNECTION:
	case CM_ORIGINATOR_CONNECTION:
		C1Allow = GS_NewTrrbl( CM_C1AllowTrrblType );
		C1Allow->eRequest		= TREQ_C1_CONNECT_DISABLE;
		C1Allow->bConnUnit		= pNaC1Stop->bType;
		C1Allow->xReturnQueue	= gSrvObjectTaskQueue;
		C1Allow->xUserHandle	= (void *)na_msg;
		GS_PutMsgQueue( CM_xQid, C1Allow );
		break;

	case CM_TARGET_CONNECTION:
	case CM_TID_CONNECTION:
	default:
		na_ResponseSend( na_msg, NA_BAD_PARAM_VALUE, NULL, 0, CIPAPP_EVENTID_TYPE_NORMAL );
		break;
	}
}

/*---------------------------------------------------------------------------
** na_SrvNa1CloseConnect()
**---------------------------------------------------------------------------
*/
static void na_SrvNa1CloseConnect( NA_MessageType *na_msg )
{
#ifdef	SY_USE_SERVICE
	SY_CloseTrrblType	*SyClose;
	NA_C1ConnUnitType	*pNaC1Close;

	pNaC1Close = (NA_C1ConnUnitType *)CB_GetDataPtrComBuf( na_msg->pComBuf );
	switch ( pNaC1Close->bType )
	{
		case CM_TID_CONNECTION:
			SyClose = GS_NewTrrbl( SY_CloseTrrblType );
			SyClose->eRequest		= TREQ_SY_CLOSE;
			SyClose->xReturnQueue	= gSrvObjectTaskQueue;
			SyClose->lTid			= pNaC1Close->lTid;
			SyClose->xUserHandle	= (void *)na_msg;
			GS_PutMsgQueue( SY_xQid, SyClose );
			break;

		case CM_ALL_CONNECTION:
		case CM_ORIGINATOR_CONNECTION:
		case CM_TARGET_CONNECTION:
		default:
		na_ResponseSend( na_msg, NA_BAD_PARAM_VALUE, NULL, 0, CIPAPP_EVENTID_TYPE_NORMAL );

			break;
	}
#endif
}

/*---------------------------------------------------------------------------
** na_SrvNa1RunIdle()
**---------------------------------------------------------------------------
*/
static void na_SrvNa1RunIdle( NA_MessageType *na_msg )
{
#ifdef	SY_USE_SERVICE
	NA_C1RunIdleType	*pRunIdleParam;

	pRunIdleParam = (NA_C1RunIdleType *)CB_GetDataPtrComBuf( na_msg->pComBuf );
	SY_RunIdleSet( pRunIdleParam->fRun );
#ifdef	CD_EN_OBJECTS
	EN_RunIdleSet( pRunIdleParam->fRun );
	if( pRunIdleParam->fRun )
	{
		EN_RefreshClass1Recv();
	}
#endif
	na_ResponseSend( na_msg, NA_SUCCESS, NULL, 0, CIPAPP_EVENTID_TYPE_NORMAL );
#else
	na_ResponseSend( na_msg, NA_UNSUPPORTED_REQUEST, NULL, 0, CIPAPP_EVENTID_TYPE_NORMAL );
#endif
}

/*---------------------------------------------------------------------------
** na_SrvNacGetModerator()
**---------------------------------------------------------------------------
*/
static void na_SrvNacGetModerator( NA_MessageType *na_msg )
{
#ifdef CD_SM_OBJECTS
	CD_PacketTrrblType	*pTrrbl;
	CB_ComBufType		*pComBuf;
	UINT8				*pbDat;

	pComBuf = CB_NewComBuf( sizeof( CI_IoiCIType ) + 2 );
	CB_ExpandComBuf( pComBuf, sizeof( CI_IoiType ) + 2 );
	pbDat = (UINT8 *)CB_GetDataPtrComBuf( pComBuf );
	*pbDat++	= CI_SC_GET_ATTR_SINGLE;
	*pbDat++	= 1;
	*pbDat++	= CI_LOGICAL_SEGMENT | CI_LOGICAL_SEG_ATTRIBUTE | CI_LOGICAL_SEG_8_BIT;
	*pbDat++	= CN_IA_DIAG_COUNTERS;

	pTrrbl = GS_NewTrrbl( CD_PacketTrrblType );
	pTrrbl->eRequest		= TREQ_GET_MODERATOR;
	pTrrbl->xReturnQueue	= gSrvObjectTaskQueue;
	pTrrbl->iClass			= CN_CLASS_NUMBER;
	pTrrbl->iInstance		= 1;
	pTrrbl->xCdHandle		= (void *)na_msg;
	pTrrbl->pComBuf 		= pComBuf;
	GS_PutMsgQueue( CN_xQid, pTrrbl );
#else
	na_ResponseSend( na_msg, NA_UNSUPPORTED_REQUEST, NULL, 0, CIPAPP_EVENTID_TYPE_NORMAL );
#endif
}
#endif

#if 0	//not_use
/*---------------------------------------------------------------------------
** na_SrvNacTxAvailSts()
**---------------------------------------------------------------------------
*/
static void na_SrvNacTxAvailSts( NA_MessageType *na_msg )
{
#ifdef CD_SM_OBJECTS
	NA_CnTxAvailStsType *pNaCnTxAvailSts;

	pNaCnTxAvailSts = (NA_CnTxAvailStsType *)CB_GetDataPtrComBuf( na_msg->pComBuf );
	SM_CD_TxAvailSts( &pNaCnTxAvailSts->fSchAvail, &pNaCnTxAvailSts->fUnschAvail );
	na_ResponseSend( na_msg, NA_SUCCESS, NULL, NULL, CIPAPP_EVENTID_TYPE_NORMAL );
#else
	na_ResponseSend( na_msg, NA_UNSUPPORTED_REQUEST, NULL, 0, CIPAPP_EVENTID_TYPE_NORMAL );
#endif
}
#endif

#if 0	//not_use
/*---------------------------------------------------------------------------
** na_SrvNatIoiGetByName()
**---------------------------------------------------------------------------
*/
static void na_SrvNatIoiGetByName( NA_MessageType *na_msg )
{
#ifdef	TN_USE_QUERY
	NA_TnIoiGetByNameType	*pNaTnIoiGetByName;
	UINT16					iTnInst;

	pNaTnIoiGetByName = (NA_TnIoiGetByNameType *)CB_GetDataPtrComBuf( na_msg->pComBuf );
	switch( TN_IoiGetByName( CB_GetDataSizeComBuf( (CB_ComBufType *)pNaTnIoiGetByName->pName ),
							 CB_GetDataPtrComBuf( (CB_ComBufType *)pNaTnIoiGetByName->pName ),
							 &pNaTnIoiGetByName->iClass,
							 &pNaTnIoiGetByName->iInstance,
							 &iTnInst ) )
	{
		case CI_GRC_SUCCESS:
			na_ResponseSend( na_msg, NA_SUCCESS, NULL, 0, CIPAPP_EVENTID_TYPE_NORMAL );
			break;

		case CI_GRC_BAD_OBJ_MODE:
			na_ResponseSend( na_msg, TN_BAD_OBJ_MODE, NULL, 0, CIPAPP_EVENTID_TYPE_NORMAL );
			break;

		default:
			na_ResponseSend( na_msg, TN_BAD_CLASS_INSTANCE, NULL, 0, CIPAPP_EVENTID_TYPE_NORMAL );
			break;
	}
#else
	na_ResponseSend( na_msg, NA_BAD_SERVICE, NULL, 0, CIPAPP_EVENTID_TYPE_NORMAL );
#endif
}
#endif

#if 0	//not_use
/*---------------------------------------------------------------------------
** na_SrvNatIoiGetByNameEx()
**---------------------------------------------------------------------------
*/
static void na_SrvNatIoiGetByNameEx( NA_MessageType *na_msg )
{
#ifdef	TN_USE_QUERY
	NA_TnIoiGetByNameExType *pNaTnIoiGetByNameEx;

	pNaTnIoiGetByNameEx = (NA_TnIoiGetByNameExType *)CB_GetDataPtrComBuf( na_msg->pComBuf );
	switch( TN_IoiGetByName( CB_GetDataSizeComBuf( (CB_ComBufType *)pNaTnIoiGetByNameEx->pName ),
							 CB_GetDataPtrComBuf( (CB_ComBufType *)pNaTnIoiGetByNameEx->pName ),
							 &pNaTnIoiGetByNameEx->iClass,
							 &pNaTnIoiGetByNameEx->iInstance,
							 &pNaTnIoiGetByNameEx->iTnInstance ) )
	{
		case CI_GRC_SUCCESS:
			na_ResponseSend( na_msg, NA_SUCCESS, NULL, 0, CIPAPP_EVENTID_TYPE_NORMAL );
			break;

		case CI_GRC_BAD_OBJ_MODE:
			na_ResponseSend( na_msg, TN_BAD_OBJ_MODE, NULL, 0, CIPAPP_EVENTID_TYPE_NORMAL );
			break;

		default:
			na_ResponseSend( na_msg, TN_BAD_CLASS_INSTANCE, NULL, 0, CIPAPP_EVENTID_TYPE_NORMAL );
			break;
	}
#else
	na_ResponseSend( na_msg, NA_BAD_SERVICE, NULL, 0, CIPAPP_EVENTID_TYPE_NORMAL );
#endif
}
#endif

#if 0	//not_use
/*---------------------------------------------------------------------------
** na_SrvNatNameGetByTnIns()
**---------------------------------------------------------------------------
*/
static void na_SrvNatNameGetByTnIns( NA_MessageType *na_msg )
{
#ifdef	TN_USE_QUERY
	NA_TnNameGetByTnInsType *pNaNameGetByTnIns;

	pNaNameGetByTnIns = (NA_TnNameGetByTnInsType *)CB_GetDataPtrComBuf( na_msg->pComBuf );
	switch( TN_NameGetByTnIns( pNaNameGetByTnIns->pbName,
							   &pNaNameGetByTnIns->iNameSize,
							   &pNaNameGetByTnIns->iClass,
							   &pNaNameGetByTnIns->iInstance,
							   pNaNameGetByTnIns->iTnInstance ) )
	{
		case CI_GRC_SUCCESS:
			na_ResponseSend( na_msg, NA_SUCCESS, NULL, 0, CIPAPP_EVENTID_TYPE_NORMAL );
			break;

		case CI_GRC_BAD_OBJ_MODE:
			na_ResponseSend( na_msg, TN_BAD_OBJ_MODE, NULL, 0, CIPAPP_EVENTID_TYPE_NORMAL );
			break;

		case CI_GRC_RESPONSE_TOO_LARGE:
			na_ResponseSend( na_msg, TN_BAD_NAME_SIZE, NULL, 0, CIPAPP_EVENTID_TYPE_NORMAL );
			break;

		default:
			na_ResponseSend( na_msg, TN_BAD_CLASS_INSTANCE, NULL, 0, CIPAPP_EVENTID_TYPE_NORMAL );
			break;
	}
#else
	na_ResponseSend( na_msg, NA_BAD_SERVICE, NULL, 0, CIPAPP_EVENTID_TYPE_NORMAL );
#endif
}
#endif

#if 0	//not_use
/*---------------------------------------------------------------------------
** na_SrvNatHandleRelease()
**---------------------------------------------------------------------------
*/
static void na_SrvNatHandleRelease( NA_MessageType *na_msg )
{
#ifdef	TN_USE_ACCESS_RIGHT
	TN_HandleRelTrrblType	*pTrrbl;
	NA_TnHandleReleaseType	*pNaTnHandleRelease;

	pNaTnHandleRelease = (NA_TnHandleReleaseType *)CB_GetDataPtrComBuf( na_msg->pComBuf );

	pTrrbl = GS_NewTrrbl( TN_HandleRelTrrblType );
	pTrrbl->eRequest		= TREQ_TN_HANDLE_RELEASE;
	pTrrbl->xReturnQueue	= gSrvObjectTaskQueue;
	pTrrbl->xUserHandle 	= (void *)na_msg;
	pTrrbl->iHandle 		= pNaTnHandleRelease->iHandle;
	GS_PutMsgQueue( TN_xQid, pTrrbl );
#else
	na_ResponseSend( na_msg, NA_BAD_SERVICE, NULL, 0, CIPAPP_EVENTID_TYPE_NORMAL );
#endif
}
#endif

#if 0	//not_use
/*---------------------------------------------------------------------------
** na_SrvNadCipAbortPackets()
**---------------------------------------------------------------------------
*/
static void na_SrvNadCipAbortPackets( NA_MessageType *na_msg )
{
	NA_DgAbortPacketsType	*pNaDgAbortPackets;

	pNaDgAbortPackets = (NA_DgAbortPacketsType *)CB_GetDataPtrComBuf( na_msg->pComBuf );
	CD_CipAbortCountGet( pNaDgAbortPackets );
	na_ResponseSend( na_msg, NA_SUCCESS, NULL, 0, CIPAPP_EVENTID_TYPE_NORMAL );
}
#endif

#if 0	//not_use
/*---------------------------------------------------------------------------
** na_SrvNadIpAbortPackets()
**---------------------------------------------------------------------------
*/
static void na_SrvNadIpAbortPackets( NA_MessageType *na_msg )
{
	NA_DgAbortPacketsType	*pNaDgAbortPackets;

	pNaDgAbortPackets = (NA_DgAbortPacketsType *)CB_GetDataPtrComBuf( na_msg->pComBuf );
	CD_IpAbortCountGet( pNaDgAbortPackets );
	na_ResponseSend( na_msg, NA_SUCCESS, NULL, 0, CIPAPP_EVENTID_TYPE_NORMAL );
}
#endif

#if 0	//not_use
/*---------------------------------------------------------------------------
** na_SrvNadGetPerformance()
**---------------------------------------------------------------------------
*/
static void na_SrvNadGetPerformance( NA_MessageType *na_msg )
{
	NA_DgGetPerformanceType *pNaDgGetPerformance;

	pNaDgGetPerformance = (NA_DgGetPerformanceType *)CB_GetDataPtrComBuf( na_msg->pComBuf );
	pNaDgGetPerformance->iRespNum = 0;
#ifdef CD_EN_OBJECTS
	if( pNaDgGetPerformance->plBuff != NULL )
	{
		/* *( pNaDgGetPerformance->plBuff ) = ER_GetCurrentUdpPps(); */
	}
	pNaDgGetPerformance->iRespNum = 1;
#endif
	na_ResponseSend( na_msg, NA_SUCCESS, NULL, 0, CIPAPP_EVENTID_TYPE_NORMAL );
}
#endif

#if 0	//not_use
/*---------------------------------------------------------------------------
** na_SrvNaiGetProductName()
**---------------------------------------------------------------------------
*/
static void na_SrvNaiGetProductName( NA_MessageType *na_msg )
{
	NA_DiGetProductNameType *pNaDiGetProductName;

	pNaDiGetProductName = (NA_DiGetProductNameType *)CB_GetDataPtrComBuf( na_msg->pComBuf );
	if( ID_GetProductName( pNaDiGetProductName->pbName, &pNaDiGetProductName->iNameSize ) != CI_GRC_SUCCESS )
	{
		na_ResponseSend( na_msg, NA_BAD_SERVICE_MODE, NULL, 0, CIPAPP_EVENTID_TYPE_NORMAL );
	}
	else
	{
		na_ResponseSend( na_msg, NA_SUCCESS, NULL, 0, CIPAPP_EVENTID_TYPE_NORMAL );
	}
}
#endif

#if 0	//not_use
/*---------------------------------------------------------------------------
** na_SrvNaiGetIdentity()
**---------------------------------------------------------------------------
*/
static void na_SrvNaiGetIdentity( NA_MessageType *na_msg )
{
	NA_DiGetIdentityType *pNaDiGetIdentity;

	pNaDiGetIdentity = (NA_DiGetIdentityType *)CB_GetDataPtrComBuf( na_msg->pComBuf );
	if( ID_GetIdentityInternal( pNaDiGetIdentity ) != CI_GRC_SUCCESS )
	{
		na_ResponseSend( na_msg, NA_BAD_SERVICE_MODE, NULL, 0, CIPAPP_EVENTID_TYPE_NORMAL );
	}
	else
	{
		na_ResponseSend( na_msg, NA_SUCCESS, NULL, 0, CIPAPP_EVENTID_TYPE_NORMAL );
	}
}
#endif

#if 0	//not_use
/*---------------------------------------------------------------------------
** na_SrvNaaGetAssemblyTable()
**---------------------------------------------------------------------------
*/
static void na_SrvNaaGetAssemblyTable( NA_MessageType *na_msg )
{
#ifdef	SY_USE_SERVICE
	NA_AssemDataType *pNaAssemData;
	NaStatusType	 eNaStatus;

	pNaAssemData = (NA_AssemDataType *)CB_GetDataPtrComBuf( na_msg->pComBuf );
	eNaStatus = SY_GetAssemblyTable( pNaAssemData );
	na_ResponseSend( na_msg, eNaStatus, NULL, 0 , CIPAPP_EVENTID_TYPE_NORMAL );
#else
	na_ResponseSend( na_msg, NA_UNSUPPORTED_REQUEST, NULL, 0, CIPAPP_EVENTID_TYPE_NORMAL );
#endif
}
#endif

/*------------------------------------------------------------------------------*/
/* na_SrvC3ConnectionOpen														*/
/*------------------------------------------------------------------------------*/
static void	na_SrvC3ConnectionOpen(CIPAppCell* cell)
{
	NA_MessageType* 				received_na_msg;
	NA_MessageType* 				na_msg						= NULL;
	NaStatusType 					eNaStatus 					= NA_SUCCESS;
	CB_ComBufType* 					pReqComBuf					= NULL;
	NA_C3ConnectionOpenParamType* 	psNA_C3ConnectionOpenParam	= NULL;
	CB_ComBufType*					pTargetPath					= NULL;
	IOVector 						vector[5];
	int								vectorCount = 5;
	int								returnVectorCount;
	int								pathsizework;
	na_RespDataSendReqType			asRespDataSendReq[2] = {{0},{0}};
	NA_C3ConnectionReplyHeaderType	sConnectionReplyHeader = { 0 };

	/*----- Get Receive Cell Data -----*/
	returnVectorCount = CIPAppCell_deserializeDataWithoutCopy( cell, &received_na_msg, vector, vectorCount );
	if ( returnVectorCount <= vectorCount )
	{
		/*----- Build na_msg -----*/
		na_msg = (NA_MessageType*)calloc( 1, sizeof(*na_msg) );
		if( na_msg != NULL )
		{
			memcpy( na_msg, received_na_msg, sizeof(*na_msg) );

			/*-----vector[0]:NA_C3ConnectionOpenParamType-----*/
			pReqComBuf = CB_NewComBuf( sizeof(NA_C3ConnectionOpenParamType) );
			if( pReqComBuf != NULL )
			{
				if( vector[0].iov_len == sizeof(NA_C3ConnectionOpenParamType) )
				{
					CB_PrependComBuf( pReqComBuf, (UINT8*)(vector[0].iov_base), sizeof(NA_C3ConnectionOpenParamType) );
					na_msg->pComBuf = (NaComBufType*)pReqComBuf;
					psNA_C3ConnectionOpenParam = (NA_C3ConnectionOpenParamType*)CB_GetDataPtrComBuf( pReqComBuf );

					/*-----vector[1]:ConnectionPath-----*/
					pathsizework = vector[1].iov_len;

					if( pathsizework & 0x01 )
					{
						pathsizework++;
					}
					pTargetPath = CB_NewComBuf( pathsizework );
					if( pTargetPath != NULL )
					{
						if( pathsizework != 0 )
						{
							if( ( ( vector[1].iov_len ) & 0x01 ) )
							{
								CB_PreSetComBuf( pTargetPath, 0x00 );
							}
							CB_PrependComBuf( pTargetPath, (UINT8*)( vector[1].iov_base ), vector[1].iov_len );
						}
						psNA_C3ConnectionOpenParam->pTargetPath = (NaComBufType*)pTargetPath;
						/*----- Request ConnectionOpen ----*/
   						/* debug *//*printf("NA ConnectionOpen Request\n");*/
						eNaStatus = MG_C3ConnectionOpen( psNA_C3ConnectionOpenParam, gSrvObjectTaskQueue, (void *)na_msg );
					}
					else
					{
						eNaStatus = NA_RESOURCES_UNAVAILABLE;
					}
				}
				else
				{
					eNaStatus = NA_BAD_PARAM_SIZE;
				}
			}
			else
			{
				eNaStatus = NA_RESOURCES_UNAVAILABLE;
			}
		}
		else
		{
			eNaStatus = NA_RESOURCES_UNAVAILABLE ;
		}
	}
	else
	{
		eNaStatus = NA_RESOURCES_UNAVAILABLE;
	}
	/*----- send error data -----*/
	if( eNaStatus != NA_SUCCESS )
	{
		if( psNA_C3ConnectionOpenParam != NULL && psNA_C3ConnectionOpenParam->pTargetPath != NULL )
		{
			CB_DeleteComBuf( (CB_ComBufType*)psNA_C3ConnectionOpenParam->pTargetPath );
		}
		if( pReqComBuf != NULL )
		{
			CB_DeleteComBuf( pReqComBuf );
		}

		sConnectionReplyHeader.bGeneralStatus = CI_GRC_CONN_RELATED_FAILURE;

		asRespDataSendReq[0].iSize = vector[0].iov_len;
		asRespDataSendReq[0].pData = vector[0].iov_base;
		asRespDataSendReq[1].iSize = sizeof(NA_C3ConnectionReplyHeaderType);
		asRespDataSendReq[1].pData = &sConnectionReplyHeader;

		na_ResponseSend( received_na_msg, eNaStatus, &asRespDataSendReq[0], 2, CIPAPP_EVENTID_TYPE_NORMAL );

		if( na_msg != NULL )
		{
			free( na_msg );
		}
	}
	return;
}

/*------------------------------------------------------------------------------*/
/* na_SrvC3ConnectionClose														*/
/*------------------------------------------------------------------------------*/
static void	na_SrvC3ConnectionClose(CIPAppCell* cell)
{
	NA_MessageType* 				received_na_msg;
	NA_MessageType*	 				na_msg 						= NULL;
	NaStatusType 					eNaStatus 					= NA_SUCCESS;
	CB_ComBufType* 					pReqComBuf					= NULL;
	NA_C3ConnectionCloseParamType* 	psNA_C3ConnectionCloseParam = NULL;
	CB_ComBufType*					pTargetPath					= NULL;
	IOVector 						vector[5];
	int								vectorCount = 5;
	int								returnVectorCount;
	int								pathsizework;
	na_RespDataSendReqType			asRespDataSendReq[2] = {{0},{0}};
	NA_C3ConnectionReplyHeaderType	sConnectionReplyHeader = { 0 };

	/*----- Get Receive Cell Data -----*/
	returnVectorCount = CIPAppCell_deserializeDataWithoutCopy( cell, &received_na_msg, vector, vectorCount );
	if ( returnVectorCount <= vectorCount )
	{
		na_msg = (NA_MessageType*)calloc( 1, sizeof(*na_msg) );
        if( na_msg != NULL )
        {
			memcpy( na_msg, received_na_msg, sizeof(*na_msg) );

			/*-----vector[0]:NA_C3ConnectionCloseParamType-----*/
			pReqComBuf = CB_NewComBuf( sizeof(NA_C3ConnectionCloseParamType) );
			if( pReqComBuf != NULL )
			{
				if( vector[0].iov_len == sizeof(NA_C3ConnectionCloseParamType) )
				{
					CB_PrependComBuf( pReqComBuf, (UINT8*)( vector[0].iov_base ), sizeof(NA_C3ConnectionCloseParamType) );
					na_msg->pComBuf = (NaComBufType*)pReqComBuf;
					psNA_C3ConnectionCloseParam = (NA_C3ConnectionCloseParamType*)CB_GetDataPtrComBuf( pReqComBuf );

					/*-----vector[1]:ConnectionPath-----*/
					pathsizework = vector[1].iov_len ;
					if( pathsizework & 0x01 )
					{
						pathsizework++;
					}
					pTargetPath = CB_NewComBuf( pathsizework );
					if( pTargetPath != NULL )
					{
						if( pathsizework != 0 )
						{
							if( ( ( vector[1].iov_len )  & 0x01 ) )
							{
								CB_PreSetComBuf( pTargetPath , 0x00 );
							}
							CB_PrependComBuf( pTargetPath, (UINT8*)( vector[1].iov_base ), vector[1].iov_len );
						}
						psNA_C3ConnectionCloseParam->pTargetPath = (NaComBufType*)pTargetPath;
   						/* debug *//*printf("NA ConnectionClose Request\n");*/
						/*----- Request ConnectionClose ----*/
						eNaStatus = MG_C3ConnectionClose( psNA_C3ConnectionCloseParam, gSrvObjectTaskQueue, (void *)na_msg );
					}
					else
					{
						eNaStatus = NA_RESOURCES_UNAVAILABLE;
					}
				}
				else
				{
					eNaStatus = NA_BAD_PARAM_SIZE;
				}
			}
			else
			{
				eNaStatus = NA_RESOURCES_UNAVAILABLE;
			}
		}
		else
		{
			eNaStatus = NA_RESOURCES_UNAVAILABLE;
		}
	}
	else
	{
		eNaStatus = NA_RESOURCES_UNAVAILABLE;
	}
	/*----- send error data -----*/
	if( eNaStatus != NA_SUCCESS )
	{
		if( psNA_C3ConnectionCloseParam != NULL && psNA_C3ConnectionCloseParam->pTargetPath != NULL )
		{
			CB_DeleteComBuf( (CB_ComBufType*)psNA_C3ConnectionCloseParam->pTargetPath );
		}
		if( pReqComBuf != NULL )
		{
			CB_DeleteComBuf( pReqComBuf );
		}

		sConnectionReplyHeader.bGeneralStatus = CI_GRC_CONN_RELATED_FAILURE;

		asRespDataSendReq[0].iSize = vector[0].iov_len;
		asRespDataSendReq[0].pData = vector[0].iov_base;
		asRespDataSendReq[1].iSize = sizeof(NA_C3ConnectionReplyHeaderType);
		asRespDataSendReq[1].pData = &sConnectionReplyHeader;

		na_ResponseSend( received_na_msg, eNaStatus, &asRespDataSendReq[0], 2, CIPAPP_EVENTID_TYPE_NORMAL );
	}

	return;
}

/*------------------------------------------------------------------------------*/
/* na_SrvC3MessageSend															*/
/*------------------------------------------------------------------------------*/
static void	na_SrvC3MessageSend(CIPAppCell* cell)
{
	NA_MessageType* 		received_na_msg;
	NA_MessageType* 		na_msg				= NULL;
	NaStatusType 			eNaStatus			= NA_SUCCESS;
	CB_ComBufType* 			pReqComBuf			= NULL;
	NA_C3MessageParamType* 	psNA_C3MessageParam;
	CB_ComBufType* 			pMessageComBuf		= NULL;
	IOVector 				vector[5];
	int						vectorCount = 5;
	int						returnVectorCount;
	na_RespDataSendReqType	asRespDataSendReq[2] = {{0},{0}};
	NA_C3ReplyHeaderType	sC3ReplyHeader = { 0 };
	/*----- Get Receive Cell Data -----*/
	returnVectorCount = CIPAppCell_deserializeDataWithoutCopy( cell, &received_na_msg, vector, vectorCount );
	if ( returnVectorCount <= vectorCount )
	{
		/*----- Build na_msg -----*/
		na_msg = (NA_MessageType*)calloc( 1, sizeof(*na_msg) );
		if( na_msg != NULL )
		{
			memcpy( na_msg, received_na_msg, sizeof(*na_msg) );
			/*-----vector[0]:NA_C3MessageParamType-----*/
			pReqComBuf = CB_NewComBuf( sizeof(NA_C3MessageParamType) );
			if( pReqComBuf != NULL )
			{
				if( vector[0].iov_len == sizeof(NA_C3MessageParamType) )
				{

					CB_PrependComBuf( pReqComBuf, (UINT8*)( vector[0].iov_base ), sizeof(NA_C3MessageParamType) );
					na_msg->pComBuf = (NaComBufType*)pReqComBuf;

					/*-----vector[1]:Message-----*/
					pMessageComBuf = CB_NewComBuf( vector[1].iov_len );
					if( pMessageComBuf != NULL )
					{

						
						CB_PrependComBuf( pMessageComBuf, (UINT8*)( vector[1].iov_base ), vector[1].iov_len );
						psNA_C3MessageParam = (NA_C3MessageParamType*)CB_GetDataPtrComBuf( pReqComBuf );
						psNA_C3MessageParam->pMessage = (NaComBufType*)pMessageComBuf;
						/*----- Request Send Class3 Message ----*/
						/* debug *//*printf("NA MessageSend Request\n");*/
						eNaStatus = MG_C3ClientMessageSend( psNA_C3MessageParam, gSrvObjectTaskQueue, (void *)na_msg );

					}
					else
					{
						eNaStatus = NA_RESOURCES_UNAVAILABLE;
					}
				}
				else
				{
					eNaStatus = NA_BAD_PARAM_SIZE;
				}
			}
			else
			{
				eNaStatus = NA_RESOURCES_UNAVAILABLE;
			}
		}
		else
		{
			eNaStatus = NA_RESOURCES_UNAVAILABLE;
		}
	}
	else
	{
		eNaStatus = NA_RESOURCES_UNAVAILABLE;
	}
	if( eNaStatus != NA_SUCCESS )
	{
		if( pReqComBuf != NULL )
		{
			CB_DeleteComBuf( pReqComBuf );
		}
		if( pMessageComBuf != NULL )
		{
			CB_DeleteComBuf( pMessageComBuf );
		}
		sC3ReplyHeader.bGeneralStatus = CI_GRC_CONN_RELATED_FAILURE;
		sC3ReplyHeader.bReplyService  = ( *(BYTE*)vector[1].iov_base) | CI_SC_REPLY_MASK;
		asRespDataSendReq[0].iSize = (UINT16)vector[0].iov_len;
		asRespDataSendReq[0].pData = (void*)vector[0].iov_base;
		asRespDataSendReq[1].iSize = sizeof(NA_C3ReplyHeaderType);
		asRespDataSendReq[1].pData = &sC3ReplyHeader;

		na_ResponseSend( received_na_msg, eNaStatus, &asRespDataSendReq[0], 2, CIPAPP_EVENTID_TYPE_EXPMSG );
		if( na_msg != NULL )
		{
			free( na_msg );
		}
	}

	return;
}

/*----------------------------------------------------------------------*/
/* na_SrvRespRxExplicit3												*/
/*----------------------------------------------------------------------*/
static void	na_SrvRespRxExplicit3( CIPAppCell* cell )
{
	NA_MessageType* 			received_na_msg;
//	CD_PacketTrrblType*			pTrrbl;
	NA_ExplicitSrvReqParam3Type	*psExpSrvReqParam	= NULL;
	IOVector 					vector[5];
	int							vectorCount = 5;
	int							returnVectorCount;
//	UINT8						bServiceCode;
	UINT8*						pExpMsgData;
	UINT16						iExpMsgDataSize;

	/*----- Get Receive Cell Data -----*/
	returnVectorCount = CIPAppCell_deserializeDataWithoutCopy( cell, &received_na_msg, vector, vectorCount );

	if ( returnVectorCount <= vectorCount )
	{

		/*----- Vector[0] ExplicitServerRequestParam -----*/
		if( vector[0].iov_len == sizeof(NA_ExplicitSrvReqParam3Type) )
		{
			psExpSrvReqParam = (NA_ExplicitSrvReqParam3Type*)vector[0].iov_base;

			/*------ Vector[1] Responce ExplicitMessage Data -----*/
			pExpMsgData = (UINT8*)vector[1].iov_base;
			iExpMsgDataSize = vector[1].iov_len;
			MG_RespRxExplicit( psExpSrvReqParam->lNaHandle, pExpMsgData, iExpMsgDataSize );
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
#if 0
	na_ResponseSend( received_na_msg, eNaStatus, NULL, 0, CIPAPP_EVENTID_TYPE_NORMAL );
#endif
	return;
}

/*----------------------------------------------------------------------*/
/* na_SrvGetEIPNodeListRequest											*/
/*----------------------------------------------------------------------*/
static void	na_SrvGetEIPNodeListRequest( CIPAppCell* cell )
{
	NA_MessageType* 				received_na_msg;
	NA_MessageType* 				na_msg				= NULL;
	NaStatusType 					eNaStatus			= NA_SUCCESS;
	IOVector 						vector[5];
	int								vectorCount = 5;
	int								returnVectorCount;
	CD_GetNodeListReqTrrblType		*pGetNodeListReqTrrbl;

	/*----- Get Receive Cell Data -----*/
	returnVectorCount = CIPAppCell_deserializeDataWithoutCopy( cell, &received_na_msg, vector, vectorCount );
	if ( returnVectorCount <= vectorCount )
	{
		/*----- Build na_msg -----*/
		na_msg = (NA_MessageType*)calloc( 1, sizeof(*na_msg) );
		if( na_msg != NULL )
		{
			memcpy( na_msg, received_na_msg, sizeof(*na_msg) );

			/*----- Build GetEIPNodeListRequestTribble -----*/
			pGetNodeListReqTrrbl = GS_NewTrrbl( CD_GetNodeListReqTrrblType );
			if( pGetNodeListReqTrrbl != NULL )
			{
				pGetNodeListReqTrrbl->xUserHandle	= (void*)na_msg;
				pGetNodeListReqTrrbl->xReturnQueue 	= gSrvObjectTaskQueue;
				pGetNodeListReqTrrbl->eRequest		= TREQ_NETWORK_WHO_REQUEST;

				GS_PutMsgQueue( EI_xQid, pGetNodeListReqTrrbl );
			}
			else
			{
				eNaStatus = NA_RESOURCES_UNAVAILABLE;
			}
		}
		else
		{
			eNaStatus = NA_RESOURCES_UNAVAILABLE;
		}
	}
	else
	{
		eNaStatus = NA_RESOURCES_UNAVAILABLE;
	}
	if( eNaStatus != NA_SUCCESS )
	{
		na_ResponseSend( received_na_msg, eNaStatus, NULL, 0, CIPAPP_EVENTID_TYPE_NORMAL );
		if( na_msg != NULL )
		{
			free( na_msg );
		}
	}

	return;
}

/*------------------------------------------------------------------------------*/
/* na_SrvGetCIPObjectClassID 													*/
/*------------------------------------------------------------------------------*/
static void	na_SrvGetCIPObjectClassID(CIPAppCell* cell)
{
	NA_MessageType* 		received_na_msg;
	NaStatusType 			eNaStatus			= NA_SUCCESS;
	NA_ClassInfoParamType 	sNA_ClassInfoParam = {0};
	IOVector 				vector[5];
	int						vectorCount = 5;
	int						returnVectorCount;
	na_RespDataSendReqType	asRespDataSendReq[1] = {0};

	/*----- Get Receive Cell Data -----*/
	returnVectorCount = CIPAppCell_deserializeDataWithoutCopy( cell, &received_na_msg, vector, vectorCount );
	if ( returnVectorCount <= vectorCount )
	{
		/*-----vector[0]:NA_C3MessageParamType-----*/
		if( vector[0].iov_len == sizeof(NA_ClassInfoParamType) )
		{
			memcpy( &sNA_ClassInfoParam, (UINT8*)( vector[0].iov_base ), sizeof(NA_ClassInfoParamType) );
			/*----- Request Send Class3 Message ----*/
			eNaStatus = MR_GetCIPObjectClassIDService( &sNA_ClassInfoParam );
		}
		else
		{
			eNaStatus = NA_BAD_PARAM_SIZE;
		}
	}
	else
	{
		eNaStatus = NA_RESOURCES_UNAVAILABLE;
	}
	if( eNaStatus == NA_SUCCESS )
	{
		asRespDataSendReq[0].iSize = sizeof(NA_ClassInfoParamType);
		asRespDataSendReq[0].pData = (void*)&sNA_ClassInfoParam;
	}
	else
	{
		asRespDataSendReq[0].iSize = (UINT16)vector[0].iov_len;
		asRespDataSendReq[0].pData = (void*)vector[0].iov_base;
	}

	na_ResponseSend( received_na_msg, eNaStatus, &asRespDataSendReq[0], 1, CIPAPP_EVENTID_TYPE_NORMAL );

	return;
}

/*------------------------------------------------------------------------------*/
/* na_SrvGetCIPObjectList	 													*/
/*------------------------------------------------------------------------------*/
static void	na_SrvGetCIPObjectList(CIPAppCell* cell)
{
	NA_MessageType* 		received_na_msg;
	NaStatusType 			eNaStatus			= NA_SUCCESS;
	NA_ClassInfoParamType 	*psCIPObjectList;
	UINT32					lObjectNum;
	IOVector 				vector[5];
	int						vectorCount = 5;
	int						returnVectorCount;
	na_RespDataSendReqType	asRespDataSendReq[1] = {0};

	/*----- Get Receive Cell Data -----*/
	returnVectorCount = CIPAppCell_deserializeDataWithoutCopy( cell, &received_na_msg, vector, vectorCount );
	if ( returnVectorCount <= vectorCount )
	{
		eNaStatus = MR_GetCIPObjectListService( &psCIPObjectList, &lObjectNum );
	}
	else
	{
		eNaStatus = NA_RESOURCES_UNAVAILABLE;
	}
	if( eNaStatus == NA_SUCCESS )
	{
		asRespDataSendReq[0].iSize = ( sizeof(NA_ClassInfoParamType) * lObjectNum + sizeof(DWORD) );
		asRespDataSendReq[0].pData = (void*)psCIPObjectList;
		na_ResponseSend( received_na_msg, eNaStatus, &asRespDataSendReq[0], 1, CIPAPP_EVENTID_TYPE_NORMAL );
	}
	else
	{
		na_ResponseSend( received_na_msg, eNaStatus, NULL, 0 , CIPAPP_EVENTID_TYPE_NORMAL );
	}
	GS_Free( psCIPObjectList );
	return;
}

/*------------------------------------------------------------------------------*/
/* na_SrvGetCIPCoreSupportVersionList											*/
/*------------------------------------------------------------------------------*/
static void	na_SrvGetCIPCoreSupportVersionList( CIPAppCell* cell )
{

	NA_MessageType* 			received_na_msg;
//	NA_GetCoreVerDataParamType 	sNA_GetCIPCoreVerData = {0};
	IOVector 					vector[5];
	int							vectorCount = 5;
	int							returnVectorCount;
	na_RespDataSendReqType		asRespDataSendReq[1] = {0};


	/*----- CIPCoreVersion -----*/
	sCIPCoreSupportVersionList.lSupportVersionNum = 1;
	sCIPCoreSupportVersionList.sSupportVersionData[0].major = CIPCORE_MAJOR_REVISION;
	sCIPCoreSupportVersionList.sSupportVersionData[0].minor = CIPCORE_MINOR_REVISION;

	/*----- Get Receive Cell Data -----*/
	returnVectorCount = CIPAppCell_deserializeDataWithoutCopy( cell, &received_na_msg, vector, vectorCount );
	if ( returnVectorCount <= vectorCount )
	{
		asRespDataSendReq[0].iSize = ( sizeof(UINT16) * sCIPCoreSupportVersionList.lSupportVersionNum + sizeof(UINT32) );
		asRespDataSendReq[0].pData = (void*)&sCIPCoreSupportVersionList;
		na_ResponseSend( received_na_msg, NA_SUCCESS, &asRespDataSendReq[0], 1, CIPAPP_EVENTID_TYPE_NORMAL );
	}
	else
	{
		na_ResponseSend( received_na_msg, NA_RESOURCES_UNAVAILABLE, NULL, 0, CIPAPP_EVENTID_TYPE_NORMAL );
	}
	return;
}

/*------------------------------------------------------------------------------*/
/* na_SrvRegisterAppService														*/
/*------------------------------------------------------------------------------*/
static void	na_SrvRegisterAppService( CIPAppCell* cell )
{
	NA_MessageType* 		received_na_msg;
	NA_RegAppSrvParamType 	*psNA_RegAppSrvParam;
	na_RegAppServiceType	*pReg;
	IOVector 				vector[5];
	int						vectorCount = 5;
	int						returnVectorCount;
	NaStatusType 			eNaStatus = NA_SUCCESS;

	/*----- Get Receive Cell Data -----*/
	returnVectorCount = CIPAppCell_deserializeDataWithoutCopy( cell, &received_na_msg, vector, vectorCount );
	if ( returnVectorCount <= vectorCount )
	{
		/*-----vector[0]:NA_RegAppSrvParamType-----*/
		if( vector[0].iov_len == sizeof(NA_RegAppSrvParamType) )
		{
			psNA_RegAppSrvParam = (NA_RegAppSrvParamType*)vector[0].iov_base;

			if( psNA_RegAppSrvParam->iApplicationServiceId < ASID_LAST_NUMBER )
			{
				if( na_RespCodeIndexMax <= ASID_LAST_NUMBER )
				{
					pReg = &na_RegAppServiceTbl[ psNA_RegAppSrvParam->iApplicationServiceId ];
					pReg->iDtskid		 = 0;
					pReg->iDmbxid		 = 0;
					pReg->iSrvcode		 = 0;
					pReg->pFunc			 = NULL;
					pReg->lApplicationId = psNA_RegAppSrvParam->lApplicationId;

					if( AppSrvRespUse[ psNA_RegAppSrvParam->iApplicationServiceId ] )
					{
						na_RespCodeIndexTbl[ na_RespCodeIndexMax ].iSrvcode = psNA_RegAppSrvParam->iApplicationServiceId;
						na_RespCodeIndexTbl[ na_RespCodeIndexMax ].nSid 	= (AppSidType)psNA_RegAppSrvParam->iApplicationServiceId;
						na_RespCodeIndexMax++;
						if( AppSrvRespEid[ psNA_RegAppSrvParam->iApplicationServiceId ] != 0 )
						{
							GS_ClearEvent( AppSrvRespEid[ psNA_RegAppSrvParam->iApplicationServiceId ] );
						}
					}
				}
				else
				{
					eNaStatus = NA_APP_SERVER_OVERFLOW;
				}
			}
			else
			{
				eNaStatus = NA_INVALID_SID;
			}
		}
		else
		{
			eNaStatus = NA_BAD_PARAM_SIZE;
		}
	}
	else
	{
		eNaStatus = NA_RESOURCES_UNAVAILABLE;
	}

	/*----- Send Message to Applicaiton -----*/
	na_ResponseSend( received_na_msg, eNaStatus, NULL, 0, CIPAPP_EVENTID_TYPE_NORMAL );
	return;

}

#if 0		//not_use
/*------------------------------------------------------------------------------*/
/* na_SrvRespAppService															*/
/*------------------------------------------------------------------------------*/
static AppSidType na_SrvRespAppService( CIPAppCell* cell )
{

	NA_MessageType* 		received_na_msg;
	NA_RegAppSrvParamType 	*psNA_RegAppSrvParam;
	na_RegAppServiceType	*pReg;
	IOVector 				vector[5];
	int						vectorCount = 5;
	int						returnVectorCount;
	NaStatusType 			eNaStatus = NA_SUCCESS;

	/*----- Get Receive Cell Data -----*/
	returnVectorCount = CIPAppCell_deserializeDataWithoutCopy( cell, &received_na_msg, vector, vectorCount );
	if ( returnVectorCount <= vectorCount )
	{
		/*-----vector[0]:NA_RegAppSrvParamType-----*/
		if( vector[0].iov_len == sizeof(NA_RegAppSrvParamType) )
		{
			psNA_RegAppSrvParam = (NA_RegAppSrvParamType*)vector[0].iov_base;

			if( psNA_RegAppSrvParam->iApplicationServiceId < ASID_LAST_NUMBER )
			{
				if( na_RespCodeIndexMax <= ASID_LAST_NUMBER )
				{
					pReg = &na_RegAppServiceTbl[ psNA_RegAppSrvParam->iApplicationServiceId ];
					pReg->iDtskid		 = 0;
					pReg->iDmbxid		 = 0;
					pReg->iSrvcode		 = 0;
					pReg->pFunc			 = NULL;
					pReg->lApplicationId = psNA_RegAppSrvParam->lApplicationId;

					if( AppSrvRespUse[ psNA_RegAppSrvParam->iApplicationServiceId ] )
					{
						na_RespCodeIndexTbl[ na_RespCodeIndexMax ].iSrvcode = 0;
						na_RespCodeIndexTbl[ na_RespCodeIndexMax ].nSid 	= (AppSidType)psNA_RegAppSrvParam->iApplicationServiceId;
						na_RespCodeIndexMax++;
						if( AppSrvRespEid[ psNA_RegAppSrvParam->iApplicationServiceId ] != 0 )
						{
							GS_ClearEvent( AppSrvRespEid[ psNA_RegAppSrvParam->iApplicationServiceId ] );
						}
					}
				}
				else
				{
					eNaStatus = NA_APP_SERVER_OVERFLOW;
				}
			}
			else
			{
				eNaStatus = NA_INVALID_SID;
			}
		}
		else
		{
			eNaStatus = NA_BAD_PARAM_SIZE;
		}
	}
	else
	{
		eNaStatus = NA_RESOURCES_UNAVAILABLE;
	}

	/*----- Send Message to Applicaiton -----*/
	na_ResponseSend( received_na_msg, eNaStatus, NULL, 0, CIPAPP_EVENTID_TYPE_NORMAL );
	return;

}
#endif


/*-----------------------------------------------------------------------------*/
/* na_buildResponseMessage													   */
/*-----------------------------------------------------------------------------*/
void na_buildResponseMessage(
	NA_MessageType* message,
	NaStatusType eNaStatus
	)
{
	if( message->iSrvcode & NA_RSP_SUPPRESSED_FLG )
	{
		return;
	}
	message->iDtskid 	= message->iStskid;
	message->iDmbxid 	= message->iSmbxid;
	message->iStskid 	= CIP_TID_NA;
	message->iSmbxid 	= CIP_MID_NA;
	message->iSrvcode	|= NA_RSP_MSG_FLG;
	message->iRespsts	= (UINT16)eNaStatus;
}

/*------------------------------------------------------------------------------*/
/* na_ResponseSend																*/
/*------------------------------------------------------------------------------*/
void na_ResponseSend(
						NA_MessageType*				na_msg,
						NaStatusType 				eNaStatus,
						na_RespDataSendReqType*		pSendData,
						UINT16 						SendDataBlockNum,
						DWORD 						eventID_Type
)
{
	IOVector		vector[5];
	IOVector		*vectorPtr = vector;
	int				vectorcount = 0;
	int				peerAppID;
//	UINT16			i;
	BOOL8			fSendResult = TRUE;

	if( !( na_msg->iSrvcode & NA_RSP_SUPPRESSED_FLG ) )
	{
		/*----- Build na_msg -----*/
		na_buildResponseMessage( na_msg, eNaStatus );

		/*----- Response Data address and size set -----*/
		while( SendDataBlockNum != 0 )
		{
			vector[vectorcount].iov_len 	= pSendData->iSize;
			vector[vectorcount].iov_base	= pSendData->pData;
			vectorcount++;
			vectorPtr++;
			pSendData++;
			SendDataBlockNum--;
		}
		/*-----get peer app from na_msg-----*/
		peerAppID 	= na_msg->appID;

		fSendResult = CIPApp_sendData( gNaAppHandle, peerAppID, na_msg, vector, vectorcount, eventID_Type, FALSE );
		if( fSendResult != TRUE )
		{
			CHECKPOINT;
		}

	}
}

/*------------------------------------------------------------------------------*/
/* na_ReceiveAppServiceResponse													*/
/*------------------------------------------------------------------------------*/
static void na_ReceiveAppServiceResponse( CIPAppCell* cell, AppSidType nSid )
{
	NA_MessageType* 		received_na_msg;
//	NaStatusType 			eNaStatus			= NA_SUCCESS;
	IOVector 				vector[5];
	int						vectorCount = 5;
	int						returnVectorCount;
	NaComBufType*			pSaveComBuf = NULL;
	UINT16					iDataSizeByte = 0;

	/*----- Get Receive Cell Data -----*/
	returnVectorCount = CIPAppCell_deserializeDataWithoutCopy( cell, &received_na_msg, vector, vectorCount );
	if ( returnVectorCount <= vectorCount )
	{
		/*----- Set AppServerServiceRequest ComBuf ----- */
		pSaveComBuf = na_RegAppServiceTbl[ nSid ].pSaveComBuf;
		if( pSaveComBuf != NULL )
		{
			/* 2008/06/09  pSaveComBufのNULLチェック後に移動 */
			iDataSizeByte = CB_GetDataSizeComBuf( (CB_ComBufType*)(na_RegAppServiceTbl[ nSid ].pSaveComBuf ) );

			/*-----vector[0]:AppServerService Resoponse Data-----*/
			if( vector[0].iov_len == iDataSizeByte )
			{
				CB_ClearComBuf( pSaveComBuf );
				CB_PrependComBuf( pSaveComBuf, (UINT8*)( vector[0].iov_base ), iDataSizeByte );
				na_RegAppServiceTbl[ nSid ].pSaveComBuf = NULL;
			}
			else
			{
				/*----- Response Data Error -----*/
				CHECKPOINT;
			}
		}
		else
		{
			CHECKPOINT;
		}

	}
	else
	{
		/* Fatal Error */
		CHECKPOINT;
	}
	return;

}

/*---------------------------------------------------------------------------
** NA_Task()
**---------------------------------------------------------------------------
*/
TASKRETURN	NA_Task( TASKPARAM )
{
	NA_MessageType* na_msg;
	UINT16			i;
	UINT16			iSrvcode;
	AppSidType 		nSid;
	int 			cellIndex;
	CIPAppCell* 	cell;

	while( 1 )
	{
		GS_MeasurePoint( CIP_TID_NA, 0xFF );
		cellIndex = CIPApp_recvCellWithoutRelease( gNaAppHandle, NA_RECVCELLTIM_INFINITE, CIPAPP_EVENTID_TYPE_NORMAL, FALSE );

		if( eDebug )
		{
			CHECKPOINT;
		}
		if ( cellIndex == -1 )
		{
			continue;
		}
		GS_MeasurePoint( CIP_TID_NA, 0x00 );
		cell = CIPApp_getCell(gNaAppHandle, cellIndex, CIPAPP_EVENTID_TYPE_NORMAL);
		na_msg = (NA_MessageType*)( cell->data );

		/*-----command-----*/

		if( !( na_msg->iSrvcode & NA_RSP_MSG_FLG ) )
		{
			iSrvcode = na_msg->iSrvcode & NA_SERVICE_CODE_MASK;

			if( ( iSrvcode == 0 )||( iSrvcode >= NSID_LAST_NUMBER ) )
			{
				na_ResponseSend( na_msg, NA_BAD_SERVICE, NULL, 0, CIPAPP_EVENTID_TYPE_NORMAL );
			}
			else
			{

				( NaSrvCommandFunc[ iSrvcode ] )( cell );
			}
		}
		/*-----response-----*/
		else
		{
			iSrvcode = na_msg->iSrvcode & NA_SERVICE_CODE_MASK;
			if( MG_MatchSrvCodeRegObjRecs( iSrvcode ) )
			{
				na_SrvRespRxExplicit3( cell );
			}
			else
			{
				for( i = 0 ; i < na_RespCodeIndexMax ; i++ )
				{
					if( na_RespCodeIndexTbl[ i ].iSrvcode == iSrvcode )
					{
						AppCallbackFunction callback;

						nSid = na_RespCodeIndexTbl[ i ].nSid;
						if( ( callback = gAppCallbacks[ nSid ] ) != NULL )
						{
							gAppCallbacks[ nSid ] = NULL;
							(callback)( na_msg->iRespsts );
						}
						if( AppSrvRespEid[ nSid ] != 0 )
						{
							na_ReceiveAppServiceResponse( cell, nSid );
							na_RegAppServiceTbl[ nSid ].iRespsts = na_msg->iRespsts;
							GS_SetEvent( AppSrvRespEid[ nSid ] );
						}
						break;
					}
				}
			}
			GS_ReleaseBlock( CIP_PID_NA, na_msg );

			if( na_s.pClearParamMsg != NULL )
			{
				if( eDebug )
				{
					CHECKPOINT;
				}
				if( GS_SendMessage( na_s.pClearParamMsg->iDmbxid, na_s.pClearParamMsg ) != GS_OK )
				{
					na_ResponseSend( na_s.pClearParamMsg, NA_RESOURCES_UNAVAILABLE, NULL, 0, CIPAPP_EVENTID_TYPE_NORMAL );
				}
			}
			if( na_s.pClearParamTrrbl != NULL )
			{
				GS_PutMsgQueue( gSrvObjectTaskQueue, na_s.pClearParamTrrbl );
			}
		}
		/*-----release received Cell-----*/
		CIPApp_releaseReceivedCell( gNaAppHandle ,CIPAPP_EVENTID_TYPE_NORMAL );
	}
}

/*---------------------------------------------------------------------------*/
#if 0
const ID gNA_API_Events[ NSID_LAST_NUMBER ] =
{
	0,									/* Reserved 							*/
	CIP_EID_CR_NAM_OPEN,				/* NSID_NAM_OPEN						*/
	CIP_EID_CR_NAM_CLOSE,				/* NSID_NAM_CLOSE						*/
	CIP_EID_CR_NAM_CHANGE_MAC,			/* NSID_NAM_CHANGE_MAC					*/
	CIP_EID_CR_NAM_ADD_OBJECT,			/* NSID_NAM_ADD_OBJECT					*/
	CIP_EID_CR_NAM_ADD_OBJECT2, 		/* NSID_NAM_ADD_OBJECT2 				*/
	CIP_EID_CR_NAM_DEL_OBJECT,			/* NSID_NAM_DEL_OBJECT					*/
	CIP_EID_CR_NAM_CLEAR_PARAM, 		/* NSID_NAM_CLEAR_PARAM 				*/
	CIP_EID_CR_NAU_MESSAGE_SEND,		/* NSID_NAU_MESSAGE_SEND				*/
	CIP_EID_CR_NA1_START_SCAN,			/* NSID_NA1_START_SCAN					*/
	CIP_EID_CR_NA1_STOP_SCAN,			/* NSID_NA1_STOP_SCAN					*/
	CIP_EID_CR_NA1_CLOSE_CONNECT,		/* NSID_NA1_CLOSE_CONNECT				*/
	0,									/* NSID_NA1_RUN_IDLE					*/
	CIP_EID_CR_NAC_GET_MODERATOR,		/* NSID_NAC_GET_MODERATOR				*/
	0,									/* NSID_NAC_TX_AVAIL_STS				*/
	0,									/* NSID_NAT_IOI_GET_BY_NAME 			*/
	0,									/* NSID_NAT_IOI_GET_BY_NAME_EX			*/
	0,									/* NSID_NAT_NAME_GET_BY_TNINS			*/
	0,									/* NSID_NAT_HANDLE_RELEASE				*/
	0,									/* NSID_NAD_CIP_ABORT_PACKETS			*/
	0,									/* NSID_NAD_IP_ABORT_PACKETS			*/
	0,									/* NSID_NAD_GET_PERFORMANCE 			*/
	0,									/* NSID_NAI_GET_PRODUCT_NAME			*/
	0,									/* NSID_NAI_GET_IDENTITY				*/
	CIP_EID_CR_NAA_GET_ASSEMBLY_TABLE	/* NSID_NAA_GET_ASSEMBLY_TABLE			*/
};
/*---------------------------------------------------------------------------
** NA_ApiTask()
**---------------------------------------------------------------------------
*/
TASKRETURN	NA_ApiTask( TASKPARAM )
{
	NA_MessageType* message;

	while( 1 )
	{
		GS_MeasurePoint( CIP_TID_NA_API, 0xFF );
		GS_ReceiveMessage( &message, CIP_MID_NA_API );
		GS_MeasurePoint( CIP_TID_NA_API, 0x00 );

		GS_SetEvent( gNA_API_Events[ message->iSrvcode & NA_SERVICE_CODE_MASK ] );
	}
}
#endif
