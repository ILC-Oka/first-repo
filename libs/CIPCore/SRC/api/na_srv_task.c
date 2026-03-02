/****************************************************************************
** (C)  Copyright OMRON Corporation 2001 : All Rights Reserved
*****************************************************************************
*/
/****************************************************************************
** Description
** -----------
** CIP Interface Services Module.
*****************************************************************************
*/
enum {eDebug = 0};
#include <CiComm.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef CD_EN_OBJECTS
#include "eusvc.h"
#endif

#include <ab.h>        /* basic services API public interfaces        */
#include <gs.h>         /* General Services                            */

#ifdef  SY_USE_SERVICE
#include <sy.h>        /* Assembly Object public interfaces           */
#endif

#ifdef  TN_USE_SERVICE
#include <tn.h>        /* Tag name server Object public interfaces    */
#endif

#include "na.h"             /* CIP application public interface                */

#ifdef CD_SM_OBJECTS
#include "cn.h"             /* ControlNet object public interfaces             */
#include "sm.h"             /* Smac driver internal definitions                */
#endif

#ifdef CD_EN_OBJECTS
#include "en.h"             /* Ethernet CD public interfaces                   */
#include "er.h"             /* Ethernet real-time driver public interfaces */
#endif

#include "na_inf.h"         /* CIP application private interface               */
#include "mg.h"             /* Message utility public interface            */

#include <FgwError.h>
#include <vardata.h>

static void na_RspNa1StopScan( CM_C1AllowTrrblType *pTrrbl );
static void ns_RspGetModerator( CD_PacketTrrblType *pTrrbl );
#ifdef  SY_USE_SERVICE
static void na_RspNa1Close( SY_CloseTrrblType *pTrrbl );
#endif
#ifdef  TN_USE_ACCESS_RIGHT
static void ns_RspHandleRelease( TN_HandleRelTrrblType *pTrrbl );
#endif
static void na_RspNa1StartScan( CM_C1AllowTrrblType *pTrrbl );
#ifdef CD_EN_OBJECTS
static void na_RspEnClearParam( EN_ClearTrrblType *pTrrbl );
#endif
/*
** Communication buffer services    (function only)
*/

extern CIPAppHandle     gNaAppHandle;

/****************************************************************************
** Public data
*****************************************************************************
*/
extern na_DataType na_s;

const NvParamIdType na_UseNvParamId[] =
{
#ifdef  TN_USE_SERVICE
    NV_PARAM_ID_TN,
#endif
#ifdef  SY_USE_SERVICE
    NV_PARAM_ID_SY,
#endif
#ifdef  CD_SM_OBJECTS
    NV_PARAM_ID_KP,
#endif
#ifdef  CC_USE_SERVICE
    NV_PARAM_ID_CC,
#endif
    NV_PARAM_LAST_ID
};

static void na_RspNamClearParam( NV_ReqTrrblType *pTrrbl );
static void na_RspNamDelObject( CIPAppHandle appHandleID, MR_RegistrationTrrblType *pTrrbl );
static void na_RspNamAddObject( CIPAppHandle appHandleID, MR_RegistrationTrrblType *pTrrbl );
static void na_RspChangeMac( CD_OnlineTrrblType *pTrrbl );
static void na_RspOffline( CD_OnlineTrrblType *pTrrbl );
static void na_RspOnline( CD_OnlineTrrblType *pTrrbl );
static void na_StartComplete( NA_StartCompTrrblType *pStartCompTrrbl );

/*---------------------------------------------------------------------------
** na_StartComplete()
**---------------------------------------------------------------------------
*/
static void na_StartComplete( NA_StartCompTrrblType *pStartCompTrrbl )
{
    na_s.iStartComp |= pStartCompTrrbl->iFlag;
    if( ( na_s.iStartComp & na_s.iStartCompWaitBit ) == na_s.iStartCompWaitBit )
    {
        GS_SetEvent( CIP_EID_CR_NA_START );
    }
}
/*---------------------------------------------------------------------------
** na_RspOnline()
**---------------------------------------------------------------------------
*/
static void na_RspOnline( CD_OnlineTrrblType *pTrrbl )
{
    NA_MessageType  *na_msg;

    if( ( na_msg = (NA_MessageType *)pTrrbl->xUserHandle ) != NULL )
    {
        na_ResponseSend( na_msg, pTrrbl->eStatus, NULL, 0, CIPAPP_EVENTID_TYPE_NORMAL );
    }
    if( pTrrbl->eStatus == NA_SUCCESS )
    {
        NA_PtOnlineIndiNonWait( pTrrbl->bPort );
    }
    GS_DeleteTrrbl( pTrrbl );
}
/*---------------------------------------------------------------------------
** na_RspOffline()
**---------------------------------------------------------------------------
*/
void    na_RspOffline( CD_OnlineTrrblType *pTrrbl )
{
    NA_MessageType  *na_msg;

    if( ( na_msg = (NA_MessageType *)pTrrbl->xUserHandle ) != NULL )
    {
        na_ResponseSend( na_msg, pTrrbl->eStatus, NULL, 0, CIPAPP_EVENTID_TYPE_NORMAL );
    }
    if( pTrrbl->eStatus == NA_SUCCESS )
    {
        NA_PtOfflineIndiNonWait( pTrrbl->bPort );
    }
    GS_DeleteTrrbl( pTrrbl );
}
/*---------------------------------------------------------------------------
** na_RspChangeMac()
**---------------------------------------------------------------------------
*/
static void na_RspChangeMac( CD_OnlineTrrblType *pTrrbl )
{
    NA_MessageType  *na_msg;

    if( ( na_msg = (NA_MessageType *)pTrrbl->xUserHandle ) != NULL )
    {
        na_ResponseSend( na_msg, pTrrbl->eStatus, NULL, 0, CIPAPP_EVENTID_TYPE_NORMAL );
    }
    GS_DeleteTrrbl( pTrrbl );
}
/*---------------------------------------------------------------------------*/
/* na_RspNauMessage                                                          */
/*---------------------------------------------------------------------------*/
static void na_RspNauMessage( CIPAppHandle appHandleID, UM_ClientTrrblType *pTrrbl )
{
    CB_ComBufType*       pComBuf;
    NA_MessageType*      na_msg;
    NA_SendMsgParamType* pNaSendMsgParam;
#ifdef  CD_GN_OBJECTS
    CI_DevUsGoodReplyHeaderType *pDevUsHeader;
    UINT16                      iTransId;
#endif
    IOVector  iovector[5];
    IOVector* vectorPtr = iovector;
    int       vectorCount = 0;
    int       peerAppID;
    int       responseDataSize;

    /*-----na_msg:build response message-----*/
    na_msg = (NA_MessageType *)pTrrbl->xUserHandle;
    if( na_msg == NULL )
    {
        CHECKPOINT;
    }
    if(  na_msg->pComBuf == NULL )
    {
        CHECKPOINT;
    }
    pNaSendMsgParam = (NA_SendMsgParamType *)CB_GetDataPtrComBuf( na_msg->pComBuf );
    pComBuf = pTrrbl->pResponse;

    if( pComBuf == NULL )
    {
        CHECKPOINT;
    }
    if( ( pTrrbl->eStatus != NA_SUCCESS ) && ( pTrrbl->eStatus != UM_CLIENT_RESPONSE_TIMEOUT )
        && ( pTrrbl->eStatus != UM_CLIENT_ABORT_PACKET ) && ( pTrrbl->eStatus != UM_CLIENT_ABORT_PACKET_NO_SOCKET ) )
    {
        if( pComBuf != NULL )
        {
            CB_DeleteComBuf( pComBuf );
        }
        goto BailOut;
    }

#ifdef  CD_GN_OBJECTS
    if( pTrrbl->pBridgeTidRec != NULL )
    {
        if( CB_GetDataSizeComBuf( pComBuf ) < sizeof( CI_DevUsGoodReplyHeaderType ) )
        {
            pTrrbl->eStatus = NA_INVALID_RESPONSE_DATA_SIZE;
            if( pComBuf != NULL )
            {
                CB_DeleteComBuf( pComBuf );
            }
            goto BailOut;
        }
        pDevUsHeader = (CI_DevUsGoodReplyHeaderType *)CB_GetDataPtrComBuf( pComBuf );
        iTransId = ( ( UINT16 )pDevUsHeader->iTransId[ 0 ] << 8 ) | ( UINT16 )pDevUsHeader->iTransId[ 1 ];
        if( iTransId != ( (CM_BridgeTidRecType *)( pTrrbl->pBridgeTidRec ) )->Id.WORD )
        {
            pTrrbl->eStatus = NA_INVALID_TRANSPORT_ID;
            if( pComBuf != NULL )
            {
                CB_DeleteComBuf( pComBuf );
            }
            goto BailOut;
        }
        CB_ShrinkOffsetComBuf( pComBuf, sizeof( UINT8 ), sizeof( UINT8 ) );
        *( (UINT8 *)CB_GetDataPtrComBuf( pComBuf ) + sizeof( UINT8 ) ) = 0;
        CB_WordAlignComBuf( pComBuf, TRUE );
    }
    else
    {
#endif
        if( pComBuf != NULL )
        {
            if( CB_GetDataSizeComBuf( pComBuf ) < sizeof( CI_GoodReplyHeaderType ) )
            {
                pTrrbl->eStatus = NA_INVALID_RESPONSE_DATA_SIZE;
                if( pComBuf != NULL )
                {
                    CB_DeleteComBuf( pComBuf );
                }
                goto BailOut;
            }
        }
#ifdef  CD_GN_OBJECTS
    }
#endif
    /*-----iovector[0]:NA_SendMsgParamType-----*/
    vectorPtr->iov_len = sizeof( *pNaSendMsgParam );
    vectorPtr->iov_base = (void *)pNaSendMsgParam;
    vectorPtr++;
    vectorCount++;

    if( pComBuf != NULL )
    {
        if( pNaSendMsgParam->pExpMessage != NULL )
        {
            CB_DeleteComBuf( (CB_ComBufType *)pNaSendMsgParam->pExpMessage );
        }
        pNaSendMsgParam->pExpMessage = (NaComBufType *)pComBuf;
        responseDataSize = CB_GetDataSizeComBuf(pNaSendMsgParam->pExpMessage);
    }
    else
    {
        UINT8                   bServiceCode;
        NA_UCMMReplyHeaderType  *pNaReplyHeader;

        if( pNaSendMsgParam->pExpMessage == NULL )
        {
            CHECKPOINT;
        }
        bServiceCode = *(UINT8 *)( CB_GetDataPtrComBuf( pNaSendMsgParam->pExpMessage ) );
        CB_ClearAndExpandComBuf( pNaSendMsgParam->pExpMessage, sizeof(*pNaReplyHeader) );
        pNaReplyHeader = (NA_UCMMReplyHeaderType *)CB_GetDataPtrComBuf( pNaSendMsgParam->pExpMessage );
        pNaReplyHeader->bReplyService       = bServiceCode | CI_SC_REPLY_MASK;
        pNaReplyHeader->Reserve             = 0;
        pNaReplyHeader->bGeneralStatus      = CI_GRC_FAILURE;
        pNaReplyHeader->bExtStatusSizeWord  = 1;
        pNaReplyHeader->iExtStatus          = UC_iTOiLe( pTrrbl->iExtStatus );
        pNaReplyHeader->bRemainingPathSize  = pTrrbl->bRemainingPathSize;
        responseDataSize = CB_GetDataSizeComBuf(pNaSendMsgParam->pExpMessage) - 1;  /* "1" : Pad Size */
    }

    /*-----iovector[1]:Explicit Message-----*/
    vectorPtr->iov_len = responseDataSize;
    vectorPtr->iov_base = (void*)CB_GetDataPtrComBuf(pNaSendMsgParam->pExpMessage);
    vectorPtr++;
    vectorCount++;

BailOut:
    na_buildResponseMessage( na_msg, pTrrbl->eStatus );

    /*-----get peer app from na_msg-----*/
    peerAppID = na_msg->appID;

    if( ( na_msg->iSrvcode & NA_SERVICE_CODE_MASK ) == NSID_NAU_MESSAGE_SEND )
    {
        CIPApp_sendData( appHandleID, peerAppID, na_msg, iovector, vectorCount, CIPAPP_EVENTID_TYPE_EXPMSG, FALSE );
    }
    else
    {
        CIPApp_sendData( appHandleID, peerAppID, na_msg, iovector, vectorCount, CIPAPP_EVENTID_TYPE_NORMAL, FALSE );
    }
    if( pNaSendMsgParam->pTargetPath != NULL )
    {
        CB_DeleteComBuf( (CB_ComBufType *)pNaSendMsgParam->pTargetPath );
    }
#if 0
    CB_DeleteComBuf( (CB_ComBufType *)pNaSendMsgParam->pExpMessage );
    CB_DeleteComBuf( (CB_ComBufType *)na_msg->pComBuf );
    free( na_msg );
#else
    if( pNaSendMsgParam->pExpMessage != NULL )
    {
        CB_DeleteComBuf( (CB_ComBufType *)pNaSendMsgParam->pExpMessage );
    }
    else
    {
        CHECKPOINT;
    }
    if( na_msg->pComBuf != NULL )
    {
        CB_DeleteComBuf( (CB_ComBufType *)na_msg->pComBuf );
    }
    else
    {
        CHECKPOINT;
    }
    free( na_msg );
#endif

#ifdef  CD_GN_OBJECTS
    if( pTrrbl->pBridgeTidRec != NULL )
    {
        CM_FreeBridgeTid( (CM_BridgeTidRecType *)( pTrrbl->pBridgeTidRec ) );
    }
#endif
    GS_DeleteTrrbl( pTrrbl );
}

/*---------------------------------------------------------------------------*/
/* na_RspNamAddObject                                                        */
/*---------------------------------------------------------------------------*/
static void na_RspNamAddObject(CIPAppHandle appHandleID, MR_RegistrationTrrblType *pTrrbl )
{
    NA_MessageType              *na_msg;
    NA_AddObj3ParamType *psNA_AddObjParam;
    IOVector                    iovector[1];
    int                         vectorcount = 0;
    int                         peerAppID;
    UINT16                      eStatus;

    eStatus = pTrrbl->eStatus;

    /*----- get CIPCore message pointer -----*/
    na_msg = (NA_MessageType *)pTrrbl->xUserHandle;

    /*----- get parameter pointer -----*/
    psNA_AddObjParam = (NA_AddObj3ParamType*)CB_GetDataPtrComBuf( na_msg->pComBuf );

    /*----- service request to Message Utility -----*/
    MG_RespAddAppObject(psNA_AddObjParam, pTrrbl->eStatus );

    /*----- stores a parameter in Vector[0] -----*/
    iovector[0].iov_len = sizeof(NA_AddObj3ParamType);
    iovector[0].iov_base = (void*)psNA_AddObjParam;
    vectorcount = 1;

    /*----- create CIPCore Message -----*/
    na_buildResponseMessage( na_msg, eStatus);

    /*----- get peer application ID from CIPCore Message -----*/
    peerAppID = na_msg->appID;

    /*----- response send to peer application -----*/
    CIPApp_sendData(appHandleID, peerAppID, na_msg, iovector, vectorcount, CIPAPP_EVENTID_TYPE_NORMAL, FALSE );

    /*----- CommunicationBuffer、Message,Tribble delete -----*/
    CB_DeleteComBuf( (CB_ComBufType *)na_msg->pComBuf );
    free(na_msg);
    GS_DeleteTrrbl( pTrrbl );

    return;

}

/*---------------------------------------------------------------------------
** na_RspNamDelObject()
**---------------------------------------------------------------------------
*/
static void na_RspNamDelObject( CIPAppHandle appHandleID,MR_RegistrationTrrblType *pTrrbl )
{
    NA_MessageType          *na_msg;
    NA_DelObjParamType      *psNA_DelObjParam;
    IOVector                iovector[1];
    int                     vectorcount = 0;
    int                     peerAppID;
    UINT16                  eStatus;

    if( pTrrbl->eStatus == MR_OBJECT_UNREGISTERD )
    {
        eStatus = NA_UNREGISTED_CLASS_ID;
    }
    else
    {
        eStatus = pTrrbl->eStatus;
    }

    /*----- get CIPCore message pointer -----*/
    na_msg = (NA_MessageType *)pTrrbl->xUserHandle;

    /*----- get parameter pointe r-----*/
    psNA_DelObjParam = (NA_DelObjParamType*)CB_GetDataPtrComBuf( na_msg->pComBuf );

    /*----- service request to Message Utility -----*/
    MG_RespDelAppObject( psNA_DelObjParam, pTrrbl->eStatus );

    /*---- stores a parameter in Vector[0] -----*/
    iovector[0].iov_len = sizeof(NA_DelObjParamType);
    iovector[0].iov_base = (void*)psNA_DelObjParam;
    vectorcount = 1;

    /*----- create CIPCore Message -----*/
    na_buildResponseMessage( na_msg, eStatus );

    /*----- get peer application ID from CIPCore Message -----*/
    peerAppID = na_msg->appID;

    /*----- response send to peer application -----*/
    CIPApp_sendData( appHandleID, peerAppID, na_msg, iovector, vectorcount, CIPAPP_EVENTID_TYPE_NORMAL, FALSE );

    /*----- CommunicationBuffer、Message,Tribble delete -----*/
    CB_DeleteComBuf( (CB_ComBufType *)na_msg->pComBuf );
    free(na_msg);
    GS_DeleteTrrbl( pTrrbl );

    return;
}

/*---------------------------------------------------------------------------
** na_RspNamClearParam()
**---------------------------------------------------------------------------
*/
static void na_RspNamClearParam( NV_ReqTrrblType *pTrrbl )
{
    NA_MessageType      *na_msg;
#ifdef CD_EN_OBJECTS
    EN_ClearTrrblType   *EnMsg;
#endif
    UINT16              i;

    if( pTrrbl->eStatus == NA_SUCCESS )
    {
        i = 0;
        while( na_UseNvParamId[ i ] != pTrrbl->nArea )
        {
            i++;
        }
        if( na_UseNvParamId[ i + 1 ] != NV_PARAM_LAST_ID )
        {
            pTrrbl->nArea = na_UseNvParamId[ i + 1 ];
            GS_PutMsgQueue( NV_xQid, pTrrbl );
            return;
        }
#ifdef CD_EN_OBJECTS
        if( GS_GetSemaphorePoll( CIP_SID_EV_RESOURCE ) == GS_OK )
        {
            EnMsg = GS_NewTrrbl( EN_ClearTrrblType );
            EnMsg->eRequest     = TREQ_EN_PARAM_CLEAR;
            EnMsg->xReturnQueue = gSrvObjectTaskQueue;
            EnMsg->xUserHandle  = pTrrbl->xUserHandle;
            EnMsg->iAreaIndex   = 0;
            GS_DeleteTrrbl( pTrrbl );
            /* GS_PutMsgQueue( TP_xQid, EnMsg ); */

            na_s.pClearParamTrrbl = NULL;
        }
        else
        {
            na_s.pClearParamTrrbl = pTrrbl;
        }
        return;
#endif
    }
    na_msg = (NA_MessageType *)pTrrbl->xUserHandle;
    na_ResponseSend( na_msg, pTrrbl->eStatus, NULL, 0, CIPAPP_EVENTID_TYPE_NORMAL );
    GS_DeleteTrrbl( pTrrbl );
    GS_PutSemaphore( CIP_SID_NV_RESOURCE );
    return;
}
#ifdef CD_EN_OBJECTS
/*---------------------------------------------------------------------------
** na_RspEnClearParam()
**---------------------------------------------------------------------------
*/
static void na_RspEnClearParam( EN_ClearTrrblType *pTrrbl )
{
    NA_MessageType      *na_msg;

    if( pTrrbl->eStatus == NA_SUCCESS )
    {
        if( pTrrbl->iAreaIndex == 0 )
        {
            pTrrbl->iAreaIndex++;
            /* GS_PutMsgQueue( EL_xQid, pTrrbl ); */
            return;
        }
    }
    na_msg = (NA_MessageType *)pTrrbl->xUserHandle;
    na_ResponseSend( na_msg, pTrrbl->eStatus, NULL, 0, CIPAPP_EVENTID_TYPE_NORMAL );
    GS_DeleteTrrbl( pTrrbl );
    GS_PutSemaphore( CIP_SID_EV_RESOURCE );
    GS_PutSemaphore( CIP_SID_NV_RESOURCE );
    return;
}
#endif
/*---------------------------------------------------------------------------
** na_RspNa1StartScan()
**---------------------------------------------------------------------------
*/
static void na_RspNa1StartScan( CM_C1AllowTrrblType *pTrrbl )
{
    NA_MessageType  *na_msg;

    na_msg = (NA_MessageType *)pTrrbl->xUserHandle;
    na_ResponseSend( na_msg, pTrrbl->eStatus, NULL, 0, CIPAPP_EVENTID_TYPE_NORMAL );
    GS_DeleteTrrbl( pTrrbl );
}

/*---------------------------------------------------------------------------
** na_RspNa1StopScan()
**---------------------------------------------------------------------------
*/
static void na_RspNa1StopScan( CM_C1AllowTrrblType *pTrrbl )
{
    NA_MessageType  *na_msg;

    na_msg = (NA_MessageType *)pTrrbl->xUserHandle;
    na_ResponseSend( na_msg, pTrrbl->eStatus, NULL, 0, CIPAPP_EVENTID_TYPE_NORMAL );
    GS_DeleteTrrbl( pTrrbl );
}
/*---------------------------------------------------------------------------
** na_RspNa1Close()
**---------------------------------------------------------------------------
*/
#ifdef  SY_USE_SERVICE
static void na_RspNa1Close( SY_CloseTrrblType *pTrrbl )
{
    NA_MessageType  *na_msg;

    na_msg = (NA_MessageType *)pTrrbl->xUserHandle;
    na_ResponseSend( na_msg, pTrrbl->eStatus, NULL, 0, CIPAPP_EVENTID_TYPE_NORMAL );
    GS_DeleteTrrbl( pTrrbl );
}
#endif
/*---------------------------------------------------------------------------
** ns_RspGetModerator()
**---------------------------------------------------------------------------
*/
static void ns_RspGetModerator( CD_PacketTrrblType *pTrrbl )
{
#ifdef CD_SM_OBJECTS
    NA_MessageType              *na_msg;
    NA_CnGetModeratorType       *pNaCnGetMod;
    NaStatusType                eNaStatus;
    CI_GoodReplyHeaderType      *pHeader;
    cn_LeIAttrDiagCountersType  *pDiagCounters;

    na_msg = (NA_MessageType *)pTrrbl->xCdHandle;

    if( ( eNaStatus = pTrrbl->eStatus ) == NA_SUCCESS )
    {
        if( pTrrbl->pComBuf == NULL )
        {
            eNaStatus = FAILURE;
        }
        else
        {
            pHeader     = (CI_GoodReplyHeaderType *)CB_GetDataPtrComBuf( pTrrbl->pComBuf );
            pNaCnGetMod = (NA_CnGetModeratorType *)CB_GetDataPtrComBuf( na_msg->pComBuf );
            if( pHeader->bGenStatus != CI_GRC_SUCCESS )
            {
                eNaStatus = FAILURE;
                pNaCnGetMod->bModMacId = 0x00;
            }
            else
            {
                pDiagCounters   = (cn_LeIAttrDiagCountersType *)( (UINT8 *)pHeader + sizeof( CI_GoodReplyHeaderType ) + ( pHeader->bObjStatusSize << 1 ) );
                pNaCnGetMod->bModMacId = pDiagCounters->bModMacId;
            }
        }
    }
    na_ResponseSend( na_msg, eNaStatus, NULL, 0, CIPAPP_EVENTID_TYPE_NORMAL );

    if( pTrrbl->pComBuf != NULL )
    {
        CB_DeleteComBuf( pTrrbl->pComBuf );
    }
    GS_DeleteTrrbl( pTrrbl );
#endif
}

#ifdef  TN_USE_ACCESS_RIGHT
/*---------------------------------------------------------------------------
** ns_RspHandleRelease()
**---------------------------------------------------------------------------
*/
static void ns_RspHandleRelease( TN_HandleRelTrrblType *pTrrbl )
{
    NA_MessageType  *na_msg;

    na_msg = (NA_MessageType *)pTrrbl->xUserHandle;
    na_ResponseSend( na_msg, pTrrbl->eStatus, NULL, 0, CIPAPP_EVENTID_TYPE_NORMAL );
    GS_DeleteTrrbl( pTrrbl );
}
#endif

/*------------------------------------------------------------------------------*/
/* na_RspC3ConnectionOpen                                                       */
/*------------------------------------------------------------------------------*/
static void na_RspC3ConnectionOpen( CIPAppHandle appHandleID , CM_OriginateTrrblType *pTrrbl )
{

    NA_MessageType                      *na_msg;
    NA_C3ConnectionOpenParamType        *psNA_C3ConnectionOpenParam;
    IOVector                            iovector[5];
    IOVector                            *vectorPtr = iovector;
    NA_C3ConnectionReplyHeaderType      sNA_C3ConnectionReply = { 0 };
    MG_C3ExpMsgRecordListType           *pC3ExpMsgRecordList = NULL;
    int                                 vectorcount = 0;
    int                                 peerAppID;
    UINT16                              eStatus;
    BOOL8                               fSendStatus;

    eStatus = pTrrbl->eStatus;

    /*----- Get CIPCore Message Pointer -----*/
    na_msg = (NA_MessageType *)pTrrbl->xUserHandle;
    if( na_msg == NULL )
    {
        CHECKPOINT;
    }
    if( na_msg->pComBuf == NULL )
    {
        CHECKPOINT;
    }
    if( pTrrbl->bGenStatus == CI_GRC_SUCCESS )
    {
       	pC3ExpMsgRecordList = MG_AllocateC3ExpMsgRecordList( pTrrbl->iPortId, pTrrbl->lMacId, pTrrbl->iRecordId, pTrrbl->iTransportId, (void*)na_msg );
	}

    /*----- iovector[0]:NA_C3ConnectionOpenParamType -----*/
    psNA_C3ConnectionOpenParam = (NA_C3ConnectionOpenParamType*)CB_GetDataPtrComBuf( na_msg->pComBuf );
    psNA_C3ConnectionOpenParam->iConnectionHandle = pTrrbl->iRecordId;
	/* debug *//*printf("na_RspC3ConnectionOpen ConnectionID = %d\n",psNA_C3ConnectionOpenParam->iConnectionHandle);*/

    vectorPtr->iov_len = sizeof(NA_C3ConnectionOpenParamType);
    vectorPtr->iov_base = (void*)psNA_C3ConnectionOpenParam;
    vectorPtr++;
    vectorcount++;

    /*----- iovector[1]:NA_C3ConnectionReplyHeaderType -----*/
    if( pTrrbl->fLargeForwardOpen )
    {
        sNA_C3ConnectionReply.bReplyService  = CM_SC_LARGE_FWD_OPEN | CI_SC_REPLY_MASK ;
    }
    else
    {
        sNA_C3ConnectionReply.bReplyService  = CM_SC_FWD_OPEN | CI_SC_REPLY_MASK ;
    }
    sNA_C3ConnectionReply.Reserve            = 0;
    sNA_C3ConnectionReply.bGeneralStatus     = pTrrbl->bGenStatus;
    sNA_C3ConnectionReply.bExtStatusSizeWord = pTrrbl->bExtStatusSizeWord;
    sNA_C3ConnectionReply.iExtStatus         = pTrrbl->iExtStatus;
    sNA_C3ConnectionReply.iTConnMaxSize      = pTrrbl->iTConnMaxSize;
    sNA_C3ConnectionReply.bRemainingPathSize = pTrrbl->bOpenPathSizeWord;
    vectorPtr->iov_len  = sizeof( sNA_C3ConnectionReply );
    vectorPtr->iov_base = (void*)&sNA_C3ConnectionReply;
    vectorPtr++;
    vectorcount++;

    /*----- na_msg:build response message -----*/
    na_buildResponseMessage( na_msg, eStatus );
    /*----- get peer app from na_msg -----*/
    peerAppID = na_msg->appID;

    fSendStatus = CIPApp_sendData( appHandleID, peerAppID, na_msg, iovector, vectorcount, CIPAPP_EVENTID_TYPE_NORMAL, FALSE );
    if( fSendStatus != TRUE )
    {
		CHECKPOINT;
	}
    /*----- Delete CommunicationBuffer,Tribble & CIPCore Message -----*/
    if( psNA_C3ConnectionOpenParam->pTargetPath != NULL )
    {
        CB_DeleteComBuf( (CB_ComBufType *)psNA_C3ConnectionOpenParam->pTargetPath );
        psNA_C3ConnectionOpenParam->pTargetPath = NULL;
    }
    if( ( eStatus != NA_SUCCESS ) || ( fSendStatus != TRUE ) || ( pTrrbl->bGenStatus != CI_GRC_SUCCESS ) )
    {
        if( na_msg->pComBuf != NULL )
        {
            CB_DeleteComBuf( (CB_ComBufType *)na_msg->pComBuf );
        }
        free( na_msg );

		if( pC3ExpMsgRecordList != NULL )
		{
			MG_DeallocateC3ExpMsgRecordList( pTrrbl->iRecordId );
		}
    }
    else
    {
        /*----- Reset appID because changed by CIPApp_sendData module -----*/
        na_msg->appID = peerAppID;
    }

    GS_DeleteTrrbl( pTrrbl );
    /* debug *//*printf("NA_SRV ConnOpen Response\n");*/

    return;
 }
/*------------------------------------------------------------------------------*/
/* na_RspC3ConnectionClose                                                      */
/*------------------------------------------------------------------------------*/
static void na_RspC3ConnectionClose( CIPAppHandle appHandleID , CM_OriginateTrrblType *pTrrbl )
{
    NA_MessageType                  *na_msg;
    NA_MessageType                  *open_na_msg = NULL;
    NA_C3ConnectionCloseParamType   sNA_C3ConnectionCloseParam = { 0 };
    NA_C3ConnectionCloseParamType   *psNA_C3ConnectionCloseParam = NULL;
    NA_C3ConnectionOpenParamType	*psNA_C3ConnectionOpenParam = NULL;
    NA_C3ConnectionReplyHeaderType  sNA_C3ConnectionReply = { 0 };
    MG_C3ExpMsgRecordListType       *pC3ExpMsgRecordList = NULL;
    IOVector                        iovector[5];
    IOVector                        *vectorPtr = iovector;
    int                             vectorcount = 0;
    int                             peerAppID;
    UINT16                          eStatus;

	/*----- Ger CIPCore Message Pointer -----*/
    na_msg = (NA_MessageType *)pTrrbl->xUserHandle;
    if( na_msg == NULL )
    {
        CHECKPOINT;
    }
    if( na_msg->pComBuf == NULL )
    {
        CHECKPOINT;
    }

    /*----- iovector[0]:NA_C3ConnectionCloseParamType -----*/
    if( pTrrbl->eCauseClose == CM_CLOSE_TIMEOUT )
    {
        psNA_C3ConnectionCloseParam = (NA_C3ConnectionCloseParamType *)&sNA_C3ConnectionCloseParam;
        eStatus = CM_CONNECTION_CLASS_3_TIMEOUT;
        na_msg->iSrvcode = NSID_CLASS3_CONNECTION_CLOSE;
		psNA_C3ConnectionOpenParam = (NA_C3ConnectionOpenParamType *)CB_GetDataPtrComBuf( na_msg->pComBuf );
		psNA_C3ConnectionCloseParam->lAppHandle = psNA_C3ConnectionOpenParam->lAppHandle;
    }
    else
    {
        psNA_C3ConnectionCloseParam = (NA_C3ConnectionCloseParamType*)CB_GetDataPtrComBuf( na_msg->pComBuf );
        eStatus = pTrrbl->eStatus;

		GS_GetSemaphore( CIP_SID_MG_ACTIVE_MESSAGE_RECORD_LIST );
		{
	        pC3ExpMsgRecordList = MG_FindC3ExpMsgRecordList( pTrrbl->iRecordId, TRUE );
	        if( pC3ExpMsgRecordList != NULL )
	        {
	        	open_na_msg = pC3ExpMsgRecordList->xOpenUserHandle;

				if( open_na_msg != NULL )
				{
					if( open_na_msg->pComBuf != NULL )
					{
						CB_DeleteComBuf( (CB_ComBufType *)open_na_msg->pComBuf );
					}
					free( open_na_msg );
				}
	        }
		}
		GS_PutSemaphore( CIP_SID_MG_ACTIVE_MESSAGE_RECORD_LIST );
    }

    /*----- Delete MessageRecordList -----*/
    MG_DeallocateC3ExpMsgRecordList( pTrrbl->iRecordId );

/*  psNA_C3ConnectionCloseParam->lAppHandle = *( (UINT32 *)CB_GetDataPtrComBuf( na_msg->pComBuf ) );*/
    psNA_C3ConnectionCloseParam->iConnectionHandle = pTrrbl->iRecordId;
    psNA_C3ConnectionCloseParam->iPad = 0;
    vectorPtr->iov_len = sizeof(NA_C3ConnectionCloseParamType);
    vectorPtr->iov_base = (void*)psNA_C3ConnectionCloseParam;
    vectorPtr++;
    vectorcount++;

    /*-----iovector[1]:NA_C3ConnectionReplyHeaderType-----*/
    sNA_C3ConnectionReply.bReplyService         = CM_SC_FWD_CLOSE | CI_SC_REPLY_MASK ;
    sNA_C3ConnectionReply.Reserve               = 0;
    sNA_C3ConnectionReply.bGeneralStatus        = pTrrbl->bGenStatus;
    sNA_C3ConnectionReply.bExtStatusSizeWord    = ( pTrrbl->bGenStatus == 0 ) ? 0 : 1;
    if( pTrrbl->bGenStatus != 0 )
    {
        sNA_C3ConnectionReply.iExtStatus         = pTrrbl->iExtStatus;
        sNA_C3ConnectionReply.bRemainingPathSize = pTrrbl->bClosePathSizeWord;
    }
    if( pTrrbl->bGenStatus == 0 )
    {
        vectorPtr->iov_len = sizeof( sNA_C3ConnectionReply ) - 4;   /* 4 : "Extended Status + Remaining Path + Pad" size */
    }
    else if( eStatus == CM_CONNECTION_CLASS_3_TIMEOUT )
    {
        vectorPtr->iov_len = sizeof( sNA_C3ConnectionReply ) - 2;   /* 2 : "Remaining Path + Pad" size */
    }
    else
    {
        vectorPtr->iov_len = sizeof( sNA_C3ConnectionReply );
    }
    vectorPtr->iov_base = (void*)&sNA_C3ConnectionReply;
    vectorPtr++;
    vectorcount++;

    /*----- na_msg:build response message -----*/
    na_buildResponseMessage( na_msg, eStatus );

    /*----- get peer app from na_msg -----*/
    peerAppID = na_msg->appID;
    if( pTrrbl->eCauseClose == CM_CLOSE_TIMEOUT )
    {
        CIPApp_sendData( appHandleID, peerAppID, na_msg, iovector, vectorcount, CIPAPP_EVENTID_TYPE_EXPMSG, FALSE );
    }
    else
    {
        CIPApp_sendData( appHandleID, peerAppID, na_msg, iovector, vectorcount, CIPAPP_EVENTID_TYPE_NORMAL, FALSE );
    }
    /*----- Delete CommunicationBuffer,Tribble & CIPCore Message -----*/
    if( psNA_C3ConnectionCloseParam->pTargetPath != NULL )
    {
        CB_DeleteComBuf( (CB_ComBufType *)psNA_C3ConnectionCloseParam->pTargetPath );
    }
    if( na_msg->pComBuf != NULL )
    {
        CB_DeleteComBuf( (CB_ComBufType *)na_msg->pComBuf );
    }
    free( na_msg );
    GS_DeleteTrrbl( pTrrbl );
    /* debug *//*printf("NA_SRV ConnClose Response\n");*/
    return;
}

/*------------------------------------------------------------------------------*/
/* na_RspC3ClientMessage                                                        */
/*------------------------------------------------------------------------------*/
static void na_RspC3ClientMessage( CIPAppHandle appHandleID , CD_PacketTrrblType *pTrrbl )
{

    NA_C3MessageParamType*      psNA_C3MessageParam;
    NA_MessageType*             na_msg;
    UINT32                      lAppHandle;
    UINT16                      iConnectionHandle;
    IOVector                    iovector[5];
    IOVector*                   vectorPtr = iovector;
    int                         vectorcount = 0;
    int                         peerAppID;
	BOOL						fSendStatus;
	INT32						lMessageParam;

    /*----- Get na_msg & param -----*/
    na_msg = MG_C3ClientMessageReceive( pTrrbl, &lAppHandle, &iConnectionHandle, &lMessageParam );
    if( na_msg != NULL )
    {
        /*-----iovector[0]:NA_C3MessageParamType-----*/
        if( na_msg->pComBuf != NULL )
        {
        	psNA_C3MessageParam = (NA_C3MessageParamType*)CB_GetDataPtrComBuf( na_msg->pComBuf );

        	psNA_C3MessageParam->lAppHandle         = lAppHandle;
        	psNA_C3MessageParam->iConnectionHandle  = iConnectionHandle;
        	psNA_C3MessageParam->messageParamID     = lMessageParam;
        	psNA_C3MessageParam->iPad               = 0;
        	vectorPtr->iov_len = sizeof(NA_C3MessageParamType);
        	vectorPtr->iov_base = (void*)psNA_C3MessageParam;
       	vectorPtr++;
        	vectorcount++;

        	if( pTrrbl->eStatus == NA_SUCCESS )
        	{
            	/*-----iovector[1]:Response Data-----*/
            	if( pTrrbl->pComBuf != NULL )
            	{
                	vectorPtr->iov_len = CB_GetDataSizeComBuf( pTrrbl->pComBuf );
                	vectorPtr->iov_base = (void*)CB_GetDataPtrComBuf( pTrrbl->pComBuf );
                	vectorPtr++;
                	vectorcount++;
            	}
            }

       		/*----- Send Data to Application -----*/
        	na_buildResponseMessage( na_msg, pTrrbl->eStatus );
        	peerAppID = na_msg->appID;
			fSendStatus = CIPApp_sendData( appHandleID, peerAppID, na_msg, iovector, vectorcount, CIPAPP_EVENTID_TYPE_EXPMSG, FALSE );
        	/*----- Delete CommunicationBuffer,Tribble & CIPCore Message -----*/
        	CB_DeleteComBuf( (CB_ComBufType *)na_msg->pComBuf );

			if( fSendStatus != TRUE )
			{
				CHECKPOINT;
			}
        }
    	else
    	{
       		CHECKPOINT;
    	}
        free( na_msg );
    }
    else
    {
        CHECKPOINT;
    }
    if( pTrrbl->pComBuf != NULL )
    {
        CB_DeleteComBuf( (CB_ComBufType *)pTrrbl->pComBuf );
    }
    /*----- Delete Tribble -----*/
    GS_DeleteTrrbl( pTrrbl );

    return;
}

/*------------------------------------------------------------------------------*/
/* na_RespEIPNodeListRequest                                                    */
/*------------------------------------------------------------------------------*/
static void na_RespEIPNodeListRequest( CIPAppHandle appHandleID, CD_GetNodeListReqTrrblType *pGetNodeListReqTrrbl )
{
    NA_MessageType      *na_msg;
    IOVector            iovector[5];
    IOVector            *vectorPtr = iovector;
    int                 vectorcount = 0;
    int                 peerAppID;
    NaStatusType        eStatus;
    UINT32              lDeviceNodeNum = 0;

    /*----- Get NetworkWho Status ----- */
    eStatus = pGetNodeListReqTrrbl->eStatus;

    if( eStatus == NA_SUCCESS )
    {
        if( pGetNodeListReqTrrbl->pComBuf != NULL )
        {
            /*----- iovector[0]:DeviceList -----*/
            vectorPtr->iov_len = CB_GetDataSizeComBuf( pGetNodeListReqTrrbl->pComBuf );
            vectorPtr->iov_base = (void*)CB_GetDataPtrComBuf( pGetNodeListReqTrrbl->pComBuf );
            vectorPtr++;
            vectorcount++;
        }
        else
        {
            eStatus = EI_GET_DEVICELIST_FAULT;
            /*----- iovector[0]:DeviceList -----*/
            vectorPtr->iov_len = 4; /* lDeviceNodeNum(32bit) */
            vectorPtr->iov_base = (UINT8*)&lDeviceNodeNum;
            vectorPtr++;
            vectorcount++;
        }
    }

    /*----- Ger CIPCore Message Pointer -----*/
    na_msg = (NA_MessageType *)pGetNodeListReqTrrbl->xUserHandle;
    if( na_msg != NULL )
    {
        /*----- na_msg:build response message -----*/
        na_buildResponseMessage( na_msg, eStatus );

        /*----- get peer app from na_msg -----*/
        peerAppID = na_msg->appID;
        CIPApp_sendData( appHandleID, peerAppID, na_msg, iovector, vectorcount, CIPAPP_EVENTID_TYPE_NORMAL, FALSE );
    }

    /*----- Delete CommunicationBuffer,Tribble & CIPCore Message -----*/
    if( pGetNodeListReqTrrbl->pComBuf != NULL )
    {
        CB_DeleteComBuf( pGetNodeListReqTrrbl->pComBuf );
    }
    free( na_msg );
    GS_DeleteTrrbl( pGetNodeListReqTrrbl );

    return;
}

/*---------------------------------------------------------------------------
** NA_SrvObjectTask()
**---------------------------------------------------------------------------
*/
TASKRETURN  NA_SrvObjectTask( TASKPARAM )
{
    na_upsTrrblType upsTrrbl;

    CM_ConnectionRecordType *psConnRecord;

    /*
    ** Process request tribbles one at a time (in an endless task loop).
    */
    while( 1 )
    {
        /*
        ** Process tribbles one at a time.
        ** Make sure we've gotten an expected tribble.
        */
        GS_MeasurePoint( CIP_TID_NA_SRV, 0xFF );
        upsTrrbl.Generic = GS_TakeMsgQueue( gSrvObjectTaskQueue );
        GS_MeasurePoint( CIP_TID_NA_SRV, 0x00 );

        switch( upsTrrbl.Generic->eRequest )
        {
            case TREQ_NA_START_COMPLETE:
                na_StartComplete( upsTrrbl.pStartCompTrrbl );
                GS_ReturnTrrbl( upsTrrbl.pStartCompTrrbl );
                break;

            case TREQ_GO_ONLINE:
                na_RspOnline( upsTrrbl.Online );
                break;

            case TREQ_GO_OFFLINE:
                na_RspOffline( upsTrrbl.Online );
                break;

            case TREQ_CHANGE_MAC_ID:
                na_RspChangeMac( upsTrrbl.Online );
                break;

            case TREQ_UCMM_CLIENT_REQUEST:
                na_RspNauMessage( gNaAppHandle, upsTrrbl.UmClient );
                break;

            case TREQ_ORIG_OPEN_CONNECTION:
                na_RspC3ConnectionOpen( gNaAppHandle, upsTrrbl.ConnOriginate );
                break;

            case TREQ_ORIG_CLOSE_CONNECTION:
                na_RspC3ConnectionClose( gNaAppHandle, upsTrrbl.ConnOriginate );
                break;

            case TREQ_APP_OPEN:
                if( upsTrrbl.Packet->iInstance != 1 )
                {
                    upsTrrbl.AppOpen->psConnRecord->bGenStatus = CI_GRC_FAILURE;
                    upsTrrbl.AppOpen->psConnRecord->iObjStatus = CM_ERC_BAD_SEGMENT;
                    upsTrrbl.AppOpen->psConnRecord->iTConnMaxSize = 0;
                    upsTrrbl.AppOpen->psConnRecord->bObjStatusSizeWord = 0;
                    GS_ReturnTrrbl( upsTrrbl.Generic );
                    break;
                }
                if( ( ( upsTrrbl.AppOpen->psConnRecord->bClassTrigger & CM_TCT_CLASS_MASK ) != CM_TCT_CLASS_3 ) ||
                    ( ( upsTrrbl.AppOpen->psConnRecord->bClassTrigger & CM_TCT_CLIENTSERVER_MASK ) != CM_TCT_SERVER ) )
				{
                    upsTrrbl.AppOpen->psConnRecord->bGenStatus = CI_GRC_FAILURE;
                    upsTrrbl.AppOpen->psConnRecord->iObjStatus = CM_ERC_BAD_TRANSPORT;
                    upsTrrbl.AppOpen->psConnRecord->iTConnMaxSize = 0;
                    upsTrrbl.AppOpen->psConnRecord->bObjStatusSizeWord = 0;
                    GS_ReturnTrrbl( upsTrrbl.Generic );
                    break;
                }
                psConnRecord = upsTrrbl.AppOpen->psConnRecord;
                psConnRecord->xQid  = gSrvObjectTaskQueue;
                GS_ReturnTrrbl( upsTrrbl.Generic );
                break;

            case TREQ_APP_OPEN_COMPLETE:
                GS_ReturnTrrbl( upsTrrbl.Generic );
                break;

            case TREQ_APP_CLOSE:
                if( upsTrrbl.AppOpen->pComBuf != NULL )
                {
                    CB_ClearComBuf( upsTrrbl.AppOpen->pComBuf );
                }
                GS_ReturnTrrbl( upsTrrbl.Generic );
                break;

            case TREQ_RX_CLASS3_PACKET:
            case TREQ_TX_CLASS3_PACKET:
                na_RspC3ClientMessage( gNaAppHandle, upsTrrbl.Packet );
                break;

            case TREQ_REGISTER_OBJECT:
            case TREQ_REGISTER_LARGE_OBJECT:
                na_RspNamAddObject( gNaAppHandle, upsTrrbl.Register );
                break;

            case TREQ_DEREGISTER_OBJECT:
                na_RspNamDelObject( gNaAppHandle, upsTrrbl.Register );
                break;

            case TREQ_NV_CLEAR:
                na_RspNamClearParam( upsTrrbl.NvMsg );
                break;

#ifdef CD_EN_OBJECTS
            case TREQ_EN_PARAM_CLEAR:
                na_RspEnClearParam( upsTrrbl.EnMsg );
                break;
#endif
            case TREQ_C1_CONNECT_ENABLE:
                na_RspNa1StartScan( upsTrrbl.C1Allow );
                break;

            case TREQ_C1_CONNECT_DISABLE:
                na_RspNa1StopScan( upsTrrbl.C1Allow );
                break;

#ifdef  SY_USE_SERVICE
            case TREQ_SY_CLOSE:
                na_RspNa1Close( upsTrrbl.SyClose );
                break;
#endif

            case TREQ_GET_MODERATOR:
                ns_RspGetModerator( upsTrrbl.Packet );
                break;

#ifdef  TN_USE_ACCESS_RIGHT
            case TREQ_TN_HANDLE_RELEASE:
                ns_RspHandleRelease( upsTrrbl.HandleRel );
                break;
#endif
            case TREQ_NETWORK_WHO_REQUEST:
                na_RespEIPNodeListRequest( gNaAppHandle, upsTrrbl.GetEIPNodeList );
                break;

            default:
                break;

        }
    }
}
