/****************************************************************************
**
** File Name
** ---------
**
** CM_TARGT.C
**
*****************************************************************************
**
** Description
** -----------
**
** Target portion of the Connection Manager object.
**
*****************************************************************************
*/
/****************************************************************************
**
** (C)  Copyright OMRON Corporation 1999 : All Rights Reserved
**
*****************************************************************************
*/
#include "CiComm.h"

#include "ab.h"         /* basic services API public interfaces                 */
#include "gs.h"         /* General Services                                     */
#include "cb.h"         /* ComBuf support                                       */
#include "ci.h"         /* General ControlNet definitions                       */
#include "cd.h"         /* Communications Device public interfaces              */
#include "id.h"         /* Identity Object public interfaces                    */
#include "mr.h"         /* Message Router Public Interfaces                     */
#include "um.h"         /* UCMM Client request interfaces                       */

#ifdef  BF_USE_SERVICE
#include "bf.h"         /* Buffer fragment mapper interface                     */
#endif

#include "cm.h"         /* Connection Manager public interfaces                 */

#ifdef  SY_USE_SERVICE
#include "sy.h"         /* Assembly Object component public interfaces          */
#endif

#include "cm_targt.h"   /* Connection Manager Target private interfaces         */
#include "cm_orig.h"    /* Connection Manager Origination private interfaces    */
#include "cm_bridge.h"  /* Connection Manager Bridge private interfaces         */
#include "na.h"         /* CIP application public interface                     */

/* --------------- CIPCore.ini-file Setting ----------------------- */
#include "def_ini_ext.h"
/* --------------- CIPCore.ini-file Setting End ------------------- */

/****************************************************************************
**
** Public data
**
*****************************************************************************
*/
GS_MsgQueueType CM_xQid;

//=====================================================================
// [NSV3 Porting] Forward close: variable added for storing FWD open IP
//=====================================================================

UINT32 fwd_OpenIP;

/****************************************************************************
**
** Private data
**
*****************************************************************************
*/
cm_StateType                    cm_eState = CM_INITIAL;
cm_DataType                     cm_s;

/* --------------- CIPCore.ini-file Setting ----------------------- */
/*
CM_ConnectionRecordType         cm_ConnectionRec[ CM_MAX_CONNECTIONS ];
cm_CloseReqRecType              cm_CloseReqRec[ CM_MAX_CONNECTIONS ];
*/
CM_ConnectionRecordType         *cm_ConnectionRec;
cm_CloseReqRecType              *cm_CloseReqRec;
/* --------------- CIPCore.ini-file Setting End ------------------- */

#ifdef  CD_GN_OBJECTS
/* --------------- CIPCore.ini-file Setting ----------------------- */
/*
cm_ForwardReqRecType            cm_ForwardReqRec[ CM_MAX_CONNECTIONS + CM_MAX_UCMM_SERVER_RESOURCES ];
CM_BridgeTidRecType             cm_BridgeTidRec[ CM_MAX_UCMM_CLIENT_RESOURCES ];
UINT16                          cm_FoPacketRec[ CM_MAX_CONNECTIONS ][ CD_MAX_UNSCHEDULED_DATA_SIZE >> 1 ];
UINT16                          cm_FcPacketRec[ CM_MAX_CONNECTIONS ][ CD_MAX_UNSCHEDULED_DATA_SIZE >> 1 ];
UINT16                          cm_FoReplyPacketRec[ CM_MAX_CONNECTIONS ][ CD_MAX_UNSCHEDULED_DATA_SIZE >> 1 ];
*/
cm_ForwardReqRecType            *cm_ForwardReqRec;
CM_BridgeTidRecType             *cm_BridgeTidRec;
UINT16                          **cm_FoPacketRec;
UINT16                          **cm_FcPacketRec;
UINT16                          **cm_FoReplyPacketRec;
/* --------------- CIPCore.ini-file Setting End ------------------- */
#endif

#ifdef CM_USE_IO_BRIDGE
/* --------------- CIPCore.ini-file Setting ----------------------- */
/*
cm_AppIfRecordType              cm_AppIfRecord[ CM_CLASS_1_CONNECTIONS ];
*/
cm_AppIfRecordType              *cm_AppIfRecord;
/* --------------- CIPCore.ini-file Setting End ------------------- */

#endif

/* --------------- CIPCore.ini-file Setting ----------------------- */
/*
const   GS_TaskSeedType         cm_TaskSeed[] =
{
    { CIP_TID_CM,   (GS_TaskFuncType)CM_ObjectTask, CIP_PRI_CM, CIP_STK_CM, "CIP_CM_TASK"   },
    { GS_TID_NULL,  NULL, 0, 0, ""  }
};
*/
GS_TaskSeedType         cm_TaskSeed[] =
{
    { CIP_TID_CM,   (GS_TaskFuncType)CM_ObjectTask, 0,          CIP_STK_CM, "CIP_CM_TASK"   },
    { GS_TID_NULL,  NULL, 0, 0, ""  }
};
/* --------------- CIPCore.ini-file Setting End ------------------- */

const   GS_EventSeedType        cm_EventSeed[] =
{
    { CIP_EID_CM_QUEUE,         "CIP_CM_QUEUE_Event"        },
    { GS_EID_NULL,  ""  }
};

const   GS_SemaphoreSeedType    cm_SemaphoreSeed[] =
{
#ifdef  CD_GN_OBJECTS
    { CIP_SID_CM_BRIDGE_TID,        "CIP_CM_BRIDGE_TID_Sem"     },
#endif
/*   { CIP_SID_CM_CONNECTION_RECORD, "CIP_CONNECTION_RECORD_Sem" }, */
    { GS_SID_NULL,  ""  }
};

const UINT8     CM_ClassName[] = "Connection_Manager";

/****************************************************************************
**
** Private services
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
** cm_MallocConnRec()
**---------------------------------------------------------------------------
*/
CM_ConnectionRecordType *cm_MallocConnRec( void )
{
    CM_ConnectionRecordType *pConnRecord;
#ifdef  CD_GN_OBJECTS
    UINT16                  *pFoPacket;
    UINT16                  *pFcPacket;
    UINT16                  *pFoReplyPacket;
#endif

    if( ( pConnRecord = cm_s.psFreeConnectionRec ) == NULL )
    {
        return( NULL );
    }
    cm_s.psFreeConnectionRec = pConnRecord->pNext;
#ifdef  CD_GN_OBJECTS
    pFoPacket       = pConnRecord->pFoPacket;
    pFcPacket       = pConnRecord->pFcPacket;
    pFoReplyPacket  = pConnRecord->pFoReplyPacket;
#endif
/*  UC_SetMemDWords( (UINT32 *)pConnRecord, 0, sizeof( CM_ConnectionRecordType ) >> 2 );*/
    UC_SetMem( (UINT8 *)pConnRecord, 0, sizeof( CM_ConnectionRecordType ) );
#ifdef  CD_GN_OBJECTS
    pConnRecord->pFoPacket      = pFoPacket;
    pConnRecord->pFcPacket      = pFcPacket;
    pConnRecord->pFoReplyPacket = pFoReplyPacket;
#endif
    pConnRecord->iRecordId = cm_SelectRecordId();
    /* debug *//*printf("CM Allocate ConnRec RecordID = %d\n",pConnRecord->iRecordId);*/
    return( pConnRecord );
}

/*---------------------------------------------------------------------------
** cm_FreeConnRec()
**---------------------------------------------------------------------------
*/
void    cm_FreeConnRec( CM_ConnectionRecordType *pConnRecord )
{
    if( pConnRecord->pFoBridgePathComBuf != NULL )
    {
        CB_DeleteComBuf( pConnRecord->pFoBridgePathComBuf );
    }
    if( pConnRecord->pFcBridgePathComBuf != NULL )
    {
        CB_DeleteComBuf( pConnRecord->pFcBridgePathComBuf );
    }
    if( pConnRecord->pFwdOpenReplyData != NULL )
    {
        CB_DeleteComBuf( pConnRecord->pFwdOpenReplyData );
    }
    if( pConnRecord->pFwdCloseReplyData != NULL )
    {
        CB_DeleteComBuf( pConnRecord->pFwdCloseReplyData );
    }
#ifdef CM_USE_IO_BRIDGE
    if( !( pConnRecord->iState & CM_PS_ORIGINATOR ) )
    {
        if( pConnRecord->xTxAppSpecific != NULL )
        {
            cm_BridgeAppClose( pConnRecord->xTxAppSpecific );
        }
        if( pConnRecord->xRxAppSpecific != NULL )
        {
            cm_BridgeAppClose( pConnRecord->xRxAppSpecific );
        }
    }
#endif
    /* debug *//*printf("CM Free ConnRec RecordID = %d\n",pConnRecord->iRecordId);*/
    pConnRecord->pNext          = cm_s.psFreeConnectionRec;
    cm_s.psFreeConnectionRec    = pConnRecord;
}

/*---------------------------------------------------------------------------
** cm_ConnClosingCheck()
**---------------------------------------------------------------------------
*/
BOOL8   cm_ConnClosingCheck( CM_ConnectionRecordType *pConnRecord )
{
    CM_ConnectionRecordType *pTrg;

    if( !( pConnRecord->iState & CM_PS_CLOSING ) )
    {
        if( pConnRecord->fBridge )
        {
            pTrg = (CM_ConnectionRecordType *)( pConnRecord->pLinkPri );
            if( !( pTrg->iState & CM_PS_CLOSING ) )
            {
                return( FALSE );
            }
            return( TRUE );
        }
        return( FALSE );
    }
    return( TRUE );
}

/*---------------------------------------------------------------------------
** cm_CloseReqRegist()
**---------------------------------------------------------------------------
*/
void    cm_CloseReqRegist( UINT16 iRecordId )
{
    cm_CloseReqRecType  *pCloseReqRec;

    pCloseReqRec = cm_s.psActiveCloseReq;
    while( ( pCloseReqRec = pCloseReqRec->pNext ) != cm_s.psActiveCloseReq )
    {
        if( pCloseReqRec->iId == iRecordId )
        {
            return;
        }
    }
    if( ( pCloseReqRec = cm_s.psFreeCloseReq ) != NULL )
    {
        cm_s.psFreeCloseReq = pCloseReqRec->pNext;
        pCloseReqRec->iId   = iRecordId;
        LQ_PutDoubleLinkQueue( cm_s.psActiveCloseReq, pCloseReqRec );
    }
}

/*---------------------------------------------------------------------------
** cm_ForwardReqRegistCheck()
**---------------------------------------------------------------------------
*/
#ifdef  CD_GN_OBJECTS
BOOL8   cm_ForwardReqRegistCheck( CD_PacketTrrblType *pTrrbl, BOOL8 fClose )
{
    if( fClose )
    {
        return( TRUE );
    }
    if( cm_s.sCurrentRec.fForward )
    {
        if( ( pTrrbl->iPort  == cm_s.sCurrentRec.iDisPortId ) &&
            ( pTrrbl->lMacId == cm_s.sCurrentRec.lDisMacId ) )
        {
            if( pTrrbl->lMacId < CD_p[ pTrrbl->iPort ].lMacId )
            {
                return( TRUE );
            }
        }
    }
    return( FALSE );
}
#endif

/*---------------------------------------------------------------------------
** cm_ForwardReqRegistSet()
**---------------------------------------------------------------------------
*/
#ifdef  CD_GN_OBJECTS
BOOL8   cm_ForwardReqRegistSet( cm_ForwardReqCode eReqCode, GS_TrrblType *pTrrbl )
{
    cm_ForwardReqRecType    *pForwardReqRec;

    if( ( pForwardReqRec = cm_s.psFreeForwardReq ) != NULL )
    {
        cm_s.psFreeForwardReq = pForwardReqRec->pNext;
        pForwardReqRec->eReqCode    = eReqCode;
        pForwardReqRec->pTrrbl      = pTrrbl;
        LQ_PutDoubleLinkQueue( cm_s.psActiveForwardReq, pForwardReqRec );
        return( TRUE );
    }
    return( FALSE );
}
#endif

/*---------------------------------------------------------------------------
** cm_TimeOutCalculation()
**---------------------------------------------------------------------------
*/
UINT32  cm_TimeOutCalculation( UINT32 lBaseTime, UINT8 bMultiplier )
{
    UINT32  lUsec;
    UINT32  lMsec;
    UINT32  lMultiTime;

    lMsec = lBaseTime / 1000;
    lUsec = lBaseTime % 1000;
    lMultiTime = 4;
    lMultiTime <<= ( UINT32 )( bMultiplier & CM_TMO_MULTI_MASK );
    return( ( lMsec * lMultiTime ) + ( ( lUsec * lMultiTime ) / 1000 ) );
}

/*---------------------------------------------------------------------------
** cm_BuildFwdErrorReply()
**---------------------------------------------------------------------------
*/
void    cm_BuildFwdErrorReply( CB_ComBufType *pComBuf,
                               LeUINT16      iLeOConnectionSn,
                               LeUINT16      iLeOVendorId,
                               UINT32        lLeODeviceSn,
                               UINT8         bServiceCode,
                               UINT8         bGRC,
                               UINT16        iORC,
                               UINT8         bRemainingPathSizeWord )
{
    CM_LeFwdOpenErrorReplyType  *pLeFwdReply;

    CB_ClearComBuf( pComBuf );
    /*
    ** Build a zero length data segment in the combuf.
    */
    CB_PreSetComBuf( pComBuf, 0x00 );
    CB_PreSetComBuf( pComBuf, bRemainingPathSizeWord );
    /*
    ** Build general forward open/close error reply packet.
    ** Good forward close reply is the same format.
    */
    CB_ExpandComBuf( pComBuf, sizeof( CM_LeFwdOpenErrorReplyType ) );
    pLeFwdReply = CB_GetDataPtrComBuf( pComBuf );

    UC_lTObLong( &pLeFwdReply->lLeODeviceSn[0], lLeODeviceSn );
    pLeFwdReply->iLeOVendorId     = iLeOVendorId;
    pLeFwdReply->iLeOConnectionSn = iLeOConnectionSn;
    /*
    ** Build a good or bad reply header based on the status codes.
    */
    CI_PrependReplyHeaderExt( pComBuf, bServiceCode, bGRC, iORC );
}

/*---------------------------------------------------------------------------
** cm_BuildFwdErrorReplyAdd()
**---------------------------------------------------------------------------
*/
void    cm_BuildFwdErrorReplyAdd( CB_ComBufType *pComBuf,
                                  LeUINT16   iLeOConnectionSn,
                                  LeUINT16   iLeOVendorId,
                                  UINT32     lLeODeviceSn,
                                  UINT8      bServiceCode,
                                  UINT8      bGRC,
                                  UINT8      iAddStatusSize,
                                  UINT16     *pAddStatus,
                                  UINT8      bRemainingPathSizeWord )
{
    CM_LeFwdOpenErrorReplyType  *pLeFwdReply;

    CB_ClearComBuf( pComBuf );
    /*
    ** Build a zero length data segment in the combuf.
    */
    CB_PreSetComBuf( pComBuf, 0x00 );
    CB_PreSetComBuf( pComBuf, bRemainingPathSizeWord );
    /*
    ** Build general forward open/close error reply packet.
    ** Good forward close reply is the same format.
    */
    CB_ExpandComBuf( pComBuf, sizeof( CM_LeFwdOpenErrorReplyType ) );
    pLeFwdReply = CB_GetDataPtrComBuf( pComBuf );

    UC_lTObLong( &pLeFwdReply->lLeODeviceSn[ 0 ], lLeODeviceSn );
    pLeFwdReply->iLeOVendorId     = iLeOVendorId;
    pLeFwdReply->iLeOConnectionSn = iLeOConnectionSn;
    /*
    ** Build a good or bad reply header based on the status codes.
    */
    CI_PrependReplyHeaderAdd( pComBuf, bServiceCode, bGRC, iAddStatusSize, pAddStatus );
}

/*---------------------------------------------------------------------------
** cm_ContinueClosing()
**---------------------------------------------------------------------------
*/
void    cm_ContinueClosing( CM_ConnectionRecordType *pConnRecord )
{
    BOOL8   fOpenErr;
	UINT32					fCritSts; /* test */

    if( pConnRecord->iState & CM_PS_ORIGINATOR )
    {
        /*
        ** If we haven't issued a forward open, skip this whole mess.
        */
        if( pConnRecord->lSteps & CM_PT_FO_ISSUED )
        {
            if( !( pConnRecord->lSteps & CM_PT_FC_ISSUED ) )
            {
                cm_IssueFwdClose( pConnRecord );
                return;
            }
            if( !( pConnRecord->lSteps & CM_PT_FC_RETURNED ) )
            {
                return;
            }
        }
    }
    if( !( pConnRecord->lSteps & CM_PT_AC_ISSUED ) )
    {
        cm_IssueAppOpenClose( pConnRecord );
        return;
    }
    if( !( pConnRecord->lSteps & CM_PT_AC_RETURNED ) )
    {
        return;
    }
    /*
    ** Mark unstarted transports as unused to simplify detection of when everything is in a cleaned up state.
    */
    if( ( ( pConnRecord->bClassTrigger & CM_TCT_CLASS_MASK ) == CM_TCT_CLASS_0 )
     || ( ( pConnRecord->bClassTrigger & CM_TCT_CLASS_MASK ) == CM_TCT_CLASS_1 ) )
    {
        if( ( pConnRecord->iRxTransportId == CM_TRAN_ID_UNSTARTED )||( pConnRecord->iRxTransportId == CM_TRAN_ID_POSTPONED ) )
        {
            pConnRecord->iRxTransportId = CM_TRAN_ID_UNUSED;
        }
        if( ( pConnRecord->iTxTransportId == CM_TRAN_ID_UNSTARTED )||( pConnRecord->iTxTransportId == CM_TRAN_ID_POSTPONED ) )
        {
            pConnRecord->iTxTransportId = CM_TRAN_ID_UNUSED;
        }
        cm_IssueDeleteTransports( pConnRecord );

        if( ( pConnRecord->iRxTransportId != CM_TRAN_ID_UNUSED ) || ( pConnRecord->iTxTransportId != CM_TRAN_ID_UNUSED ) )
        {
            return;
        }
    }
    else
    {
        if( ( pConnRecord->lSteps & CM_PT_R_TRAN_ISSUED ) && !( pConnRecord->lSteps & CM_PT_R_TRAN_RETURNED  ) )
        {
            return;
        }
        if( ( pConnRecord->lSteps & CM_PT_S_TRAN_ISSUED ) && !( pConnRecord->lSteps & CM_PT_S_TRAN_RETURNED  ) )
        {
            return;
        }
        if( pConnRecord->fTransportSet )
        {
            if( !( pConnRecord->lSteps & CM_PT_D_TRAN_ISSUED ) )
            {
                cm_IssueRemoveTransport( pConnRecord );
            }
        }
        else
        {
            pConnRecord->lSteps |= CM_PT_D_TRAN_ISSUED;
            pConnRecord->lSteps |= CM_PT_D_TRAN_RETURNED;
        }
        if( !( pConnRecord->lSteps & CM_PT_D_TRAN_RETURNED ) )
        {
            return;
        }
    }
    /*
    ** Return any forward open and forward close response packets.
    ** Forward open is handled on the first call, forward close on the second.
    */
    if( pConnRecord->pTrrblFO != NULL )
    {
        pConnRecord->lSteps |= CM_PT_S_SOCKC_NOREQ;
        cm_IssueFwdReply( pConnRecord, TRUE );
    }
    if( pConnRecord->pTrrblFC != NULL )
    {
        pConnRecord->lSteps |= CM_PT_S_SOCKC_NOREQ;
        cm_IssueFwdReply( pConnRecord, FALSE );
    }
    /*
    ** close tcp/ip connection.
    */
    if( pConnRecord->iState & CM_PS_ORIGINATOR )
    {
        if( pConnRecord->iPortId == CD_ETHERNET_PORT )
        {
            if( !( pConnRecord->lSteps & CM_PT_F_TRAN_ISSUED ) )
            {
                cm_IssueRemoveOrgFwdTransport( pConnRecord );
            }
            if( !( pConnRecord->lSteps & CM_PT_F_TRAN_RETURNED ) )
            {
                return;
            }
        }
    }
	/* サーバCIPコネクション切断時TCPを切断しない(E/IPコンフォーマンス対応) */
	//======================================================================
	// [NSV3 Porting] : close the TCP connection from an originator immediately when its CIP connections from that originator all timeout
	// [Vol 2 Ed 1.25 section 2-5.5.2]
	//======================================================================
    else
    {
        if( ( pConnRecord->iPortId == CD_ETHERNET_PORT ) && /*( !( pConnRecord->lSteps & CM_PT_S_SOCKC_NOREQ ) )*/(pConnRecord->eCauseClose == CM_CLOSE_TIMEOUT) )
        {
            if( !( pConnRecord->lSteps & CM_PT_S_SOCKC_ISSUED ) )
            {
                cm_IssueRemoveTrgFwdTransport( pConnRecord );
            }
            if( !( pConnRecord->lSteps & CM_PT_S_SOCKC_RETURNED ) )
            {
                return;
            }
        }
    }

    pConnRecord->iState |= CM_PS_CLOSE;

    /*
    ** status indicate.
    */
    fOpenErr = FALSE;
    if( ( ( pConnRecord->bClassTrigger & CM_TCT_CLASS_MASK ) == CM_TCT_CLASS_0 )
       || ( ( pConnRecord->bClassTrigger & CM_TCT_CLASS_MASK ) == CM_TCT_CLASS_1 ) )
    {
        if( pConnRecord->iState & CM_PS_ORIGINATOR )
        {
            if( pConnRecord->iState & CM_PS_OPEN )
            {
                if( pConnRecord->eCauseClose == CM_CLOSE_TIMEOUT )
                {
                    NA_CmOrgTimeoutIndiNonWait( (UINT32)pConnRecord,
                                                (UINT16)pConnRecord->xUserHandle + 1,
                                                (UINT8)pConnRecord->iPortId,
                                                (UINT8)pConnRecord->lMacId );
                }
                else
                {
                    NA_CmOrgCloseIndiNonWait( (UINT32)pConnRecord,
                                              (UINT16)pConnRecord->xUserHandle + 1,
                                              (UINT8)pConnRecord->iPortId,
                                              (UINT8)pConnRecord->lMacId );
                }
            }
            else
            {
                if( pConnRecord->eFwdOpenSts == CM_FWD_REQ_TIMEOUT )
                {
                    NA_CmOrgTmoOpenIndiNonWait( pConnRecord->iObjStatus,
                                                (UINT16)pConnRecord->xUserHandle + 1,
                                                (UINT8)pConnRecord->iPortId,
                                                (UINT8)pConnRecord->lMacId );
                }
                else
                {
                    if( pConnRecord->pTrrblOrig != NULL )
                    {
                        if( pConnRecord->pTrrblOrig->fTargetResp )
                        {
                            if( pConnRecord->iObjStatus == CM_ERC_CONN_UNCONFIGURED )
                            {
                                NA_CmOrgTmoOpenIndiNonWait( pConnRecord->iObjStatus,
                                                            (UINT16)pConnRecord->xUserHandle + 1,
                                                            (UINT8)pConnRecord->iPortId,
                                                            (UINT8)pConnRecord->lMacId );
                            }
                            else
                            {
                                NA_CmOrgErrOpenIndiNonWait( pConnRecord->iObjStatus,
                                                            (UINT16)pConnRecord->xUserHandle + 1,
                                                            (UINT8)pConnRecord->iPortId,
                                                            (UINT8)pConnRecord->lMacId );
                            }
                        }
                    }
                    fOpenErr = TRUE;
                }
            }
        }
        else
        {
            if( pConnRecord->iState & CM_PS_OPEN )
            {
                cm_s.iC1OwnerCount--;
                if( pConnRecord->eCauseClose == CM_CLOSE_TIMEOUT )
                {
                    NA_CmTrgTimeoutIndiNonWait( (UINT32)pConnRecord,
                                                (UINT8)pConnRecord->iPortId,
                                                (UINT8)pConnRecord->lMacId );
                }
                else
                {
                    NA_CmTrgCloseIndiNonWait( (UINT32)pConnRecord,
                                              (UINT8)pConnRecord->iPortId,
                                              (UINT8)pConnRecord->lMacId );
                }
            }
        }
    }
    else
    {
        if( pConnRecord->iState & CM_PS_OPEN )
        {
            if( !( pConnRecord->iState & CM_PS_ORIGINATOR ) )
            {
                cm_s.iC3OwnerCount--;
            }
#ifdef  NA_USE_C3_INDICATE
            if( pConnRecord->eCauseClose == CM_CLOSE_TIMEOUT )
            {
                NA_CmGenTimeoutIndiNonWait( ( UINT32 )pConnRecord );
            }
            else
            {
                NA_CmGenCloseIndiNonWait( ( UINT32 )pConnRecord );
            }
#endif
        }
    }
	fCritSts = GS_EnterCritical();						/* test */
	{
	    if( pConnRecord->iState & CM_PS_ORIGINATOR )
	    {
	        cm_ReturnOrigTrrbl( pConnRecord, fOpenErr );
	    }
#if 0
	    GS_GetSemaphore( CIP_SID_CM_CONNECTION_RECORD );
	    {
#endif
	        LQ_RemoveDoubleLinkQueue( pConnRecord );
#if 0
	    }
	    GS_PutSemaphore( CIP_SID_CM_CONNECTION_RECORD );
#endif
	    cm_FreeConnRec( pConnRecord );
	}
	GS_ExitCritical( fCritSts ); 						/* test */
#ifdef  CD_GN_OBJECTS
    cm_s.sCurrentRec.iRecordId = 0;
#endif
}

/*---------------------------------------------------------------------------
** cm_ContinueOpening()
**---------------------------------------------------------------------------
*/
void    cm_ContinueOpening( CM_ConnectionRecordType *pConnRecord )
{
    UINT16  iProduceCid;
    UINT16  iConsumeCid;
    UINT8   bType;

    /*
    ** Make sure we received the app open reply before continuing.
    */
    if( !( pConnRecord->lSteps & CM_PT_AO_RETURNED ) )
    {
        return;
    }
    /*
    ** If there are transports to start, get them started.
    ** If all the transports that are to be started at this time aren't, bail.
    */
    if( ( ( pConnRecord->bClassTrigger & CM_TCT_CLASS_MASK ) == CM_TCT_CLASS_0 )
     || ( ( pConnRecord->bClassTrigger & CM_TCT_CLASS_MASK ) == CM_TCT_CLASS_1 ) )
    {
        if( pConnRecord->iTxTransportId == CM_TRAN_ID_UNSTARTED )
        {
            cm_IssueNewTransport( pConnRecord, TRUE );
            pConnRecord->iTxTransportId = CM_TRAN_ID_STARTING;
        }
        if( pConnRecord->iRxTransportId == CM_TRAN_ID_UNSTARTED )
        {
            cm_IssueNewTransport( pConnRecord, FALSE );
            pConnRecord->iRxTransportId = CM_TRAN_ID_STARTING;
        }
        if( ( pConnRecord->iTxTransportId > CM_TRAN_ID_POSTPONED )
        ||  ( pConnRecord->iRxTransportId > CM_TRAN_ID_POSTPONED ) )
        {
            return;
        }
    }
    else
    {
        if( !( pConnRecord->lSteps & CM_PT_R_TRAN_ISSUED ) )
        {
            cm_IssueReserveTransport( pConnRecord );
        }
        if( !( pConnRecord->lSteps & CM_PT_R_TRAN_RETURNED ) )
        {
            return;
        }
    }
    /*
    ** If we're originating this connection, issue the forward open packet to the target.
    ** Wait for the response to continue processing.
    */
    if( pConnRecord->iState & CM_PS_ORIGINATOR )
    {
        if( !( pConnRecord->lSteps & CM_PT_FO_ISSUED ) )
        {
#ifdef  CM_USE_LARGE_FOPEN
            if( pConnRecord->fLargeOpen )
            {
                cm_IssueLargeFwdOpen( pConnRecord );
            }
            else
            {
                cm_IssueFwdOpen( pConnRecord );
            }
#else
            cm_IssueFwdOpen( pConnRecord );
#endif
            return;
        }
        if( !( pConnRecord->lSteps & CM_PT_FO_RETURNED ) )
        {
            return;
        }
    }
    if( ( ( pConnRecord->bClassTrigger & CM_TCT_CLASS_MASK ) == CM_TCT_CLASS_0 )
     || ( ( pConnRecord->bClassTrigger & CM_TCT_CLASS_MASK ) == CM_TCT_CLASS_1 ) )
    {
    }
    else
    {
        if( !( pConnRecord->lSteps & CM_PT_S_TRAN_ISSUED ) )
        {
            cm_IssueStartTransport( pConnRecord );
        }
        if( !( pConnRecord->lSteps & CM_PT_S_TRAN_RETURNED ) )
        {
            return;
        }
    }
    /*
    ** Issue an app open complete to the object being connected to.
    ** Wait for the response before continuing.
    */
    if( !( pConnRecord->lSteps & CM_PT_AOC_ISSUED ) )
    {
        cm_IssueAppOpenClose( pConnRecord );
        return;
    }
    if( !( pConnRecord->lSteps & CM_PT_AOC_RETURNED ) )
    {
        return;
    }
    /*
    ** Return the forward open reply if we're a target.
    ** Return the originate tribble if we're the originator.
    */
    if( pConnRecord->pTrrblFO != NULL )
    {
        cm_IssueFwdReply( pConnRecord, TRUE );
    }
    /*
    ** Bump the connection state to indicate successful opening.
    */
    pConnRecord->iState |= CM_PS_OPEN;
    /*
    ** status indicate.
    */
    if( ( ( pConnRecord->bClassTrigger & CM_TCT_CLASS_MASK ) == CM_TCT_CLASS_0 )
     || ( ( pConnRecord->bClassTrigger & CM_TCT_CLASS_MASK ) == CM_TCT_CLASS_1 ) )
    {
        if( pConnRecord->iConnPointProducer != 0 )
        {
            iProduceCid = pConnRecord->iTxTransportId;
        }
        else
        {
            iProduceCid = 0;
        }
        if( pConnRecord->iConnPointConsumer != 0 )
        {
            iConsumeCid = pConnRecord->iRxTransportId;
        }
        else
        {
            iConsumeCid = 0;
        }
        if( pConnRecord->iState & CM_PS_ORIGINATOR )
        {
            NA_CmOrgOpenIndiNonWait( (UINT32)pConnRecord,
                                     iProduceCid,
                                     iConsumeCid,
                                     (UINT16)pConnRecord->xUserHandle + 1,
                                     (UINT8)pConnRecord->iPortId,
                                     (UINT8)pConnRecord->lMacId );
        }
        else
        {
            cm_s.iC1OwnerCount++;
            NA_CmTrgOpenIndiNonWait( (UINT32)pConnRecord,
                                     iProduceCid,
                                     iConsumeCid,
                                     (UINT8)pConnRecord->iPortId,
                                     (UINT8)pConnRecord->lMacId );
        }
    }
    else
    {
        if( pConnRecord->iState & CM_PS_ORIGINATOR )
        {
            bType = ST_CM_TYPE_CLIENT;
        }
        else
        {
            cm_s.iC3OwnerCount++;
            bType = ST_CM_TYPE_TARGET;
        }
#ifdef  NA_USE_C3_INDICATE
        NA_CmGenOpenIndiNonWait( ( UINT32 )pConnRecord,
                                 0x00000000,
                                 bType,
                                 pConnRecord->bClassTrigger & CM_TCT_CLASS_MASK,
                                 (UINT8)pConnRecord->iPortId,
                                 pConnRecord->lMacId,
                                 0, 0 );
#endif
    }
    if( pConnRecord->iState & CM_PS_ORIGINATOR )
    {
        cm_ReturnOrigTrrbl( pConnRecord, FALSE );
    }
#ifdef  CD_GN_OBJECTS
    cm_s.sCurrentRec.iRecordId = 0;
#endif
}

/*---------------------------------------------------------------------------
** cm_ContinueProcessing()
**---------------------------------------------------------------------------
*/
void    cm_ContinueProcessing( CM_ConnectionRecordType *pConnRecord )
{
    /*
    ** If there was an error, close down the connection.
    */
    if( pConnRecord->bGenStatus != CI_GRC_SUCCESS )
    {
        pConnRecord->iState |= CM_PS_CLOSING;
    }
    /*
    ** Continue opening or closing as appropriate.
    */
    if( pConnRecord->iState & CM_PS_CLOSING )
    {
        if( !pConnRecord->fBridge )
        {
            cm_ContinueClosing( pConnRecord );
        }
        else
        {
            cm_BridgeContinueClosing( pConnRecord );
        }
    }
    else
    {
        if( !pConnRecord->fBridge )
        {
            cm_ContinueOpening( pConnRecord );
        }
        else
        {
            cm_BridgeContinueOpening( pConnRecord );
        }
    }
}

/*---------------------------------------------------------------------------
** cm_FindConnectionVendor()
**---------------------------------------------------------------------------
*/
CM_ConnectionRecordType *cm_FindConnectionVendor( UINT16 iPort, UINT16 iOVendorId, UINT32 lODeviceSn, UINT16 iOConnectionSn )
{
    CM_ConnectionRecordType *pConnRecord;

    pConnRecord = cm_s.xQueueConnRecords.pNext;

    while( (void*)( pConnRecord ) != &cm_s.xQueueConnRecords )
    {
        if( !( pConnRecord->iState & CM_PS_ORIGINATOR ) )
        {
            if( ( pConnRecord->iPortId          == iPort ) &&
                ( pConnRecord->iOVendorId       == iOVendorId ) &&
                ( pConnRecord->lODeviceSn       == lODeviceSn ) &&
                ( pConnRecord->iOConnectionSn   == iOConnectionSn ) )
            {
                return( pConnRecord );
            }
        }
        pConnRecord = pConnRecord->pNext;
    }
    return( NULL );
}

/*---------------------------------------------------------------------------
** cm_FindDuplicateConnection()
**---------------------------------------------------------------------------
*/
CM_ConnectionRecordType *cm_FindDuplicateConnection( CM_ConnectionRecordType *pConnRecord )
{
    CM_ConnectionRecordType *pRetRecord;

    pRetRecord = cm_s.xQueueConnRecords.pNext;

    while( (void *)( pRetRecord ) != &cm_s.xQueueConnRecords )
    {
        if( ( !( pRetRecord->iState & CM_PS_ORIGINATOR ) )&&
            ( !( pRetRecord->fBridge ) )&&
            ( ( ( pRetRecord->bClassTrigger & CM_TCT_CLASS_MASK ) == CM_TCT_CLASS_0 )
          ||  ( ( pRetRecord->bClassTrigger & CM_TCT_CLASS_MASK ) == CM_TCT_CLASS_1 ) ) )
        {
            if( ( pRetRecord->iPortId       == pConnRecord->iPortId )&&
                ( pRetRecord->lMacId        == pConnRecord->lMacId )&&
                ( pRetRecord->iOVendorId    == pConnRecord->iOVendorId )&&
                ( pRetRecord->lODeviceSn    == pConnRecord->lODeviceSn ) )
            {
                if( ( pRetRecord->iClass                == pConnRecord->iClass )&&
                    ( pRetRecord->iInstance             == pConnRecord->iInstance )&&
                    ( pRetRecord->iConnPointProducer    == pConnRecord->iConnPointProducer )&&
                    ( pRetRecord->iConnPointConsumer    == pConnRecord->iConnPointConsumer ) )
                {
                    return( pRetRecord );
                }
            }
        }
        pRetRecord = pRetRecord->pNext;
    }
    return( NULL );
}

/*---------------------------------------------------------------------------
** cm_IssueAppOpenClose()
**---------------------------------------------------------------------------
*/
void    cm_IssueAppOpenClose( CM_ConnectionRecordType *pConnRecord )
{
    CM_AppOpenCloseTrrblType    *pTrrbl;
    void                        *pParam;
    MR_pFuncRoutingType         pMrFunc;

    /*
    ** Allocate a tribble and fill in the common stuff.
    ** Switch to fill in the specific details.
    */
    pTrrbl = GS_NewTrrbl( CM_AppOpenCloseTrrblType );
    pTrrbl->xReturnQueue    = CM_xQid;
    pTrrbl->psConnRecord    = pConnRecord;
    pTrrbl->pComBuf         = NULL;

    if( pConnRecord->iState & CM_PS_CLOSING )
    {
        /*
        ** Build an app close tribble when we're shutting down (cleanly or otherwise...)
        */
        pTrrbl->eRequest = TREQ_APP_CLOSE;
        if( pConnRecord->pTrrblFC != NULL )
        {
            pTrrbl->pComBuf = pConnRecord->pTrrblFC->pComBuf;
        }
        pConnRecord->lSteps |= CM_PT_AC_ISSUED;
    }
    else if( pConnRecord->iState & CM_PS_OPENING )
    {
        /*
        ** Build an app open complete tribble for final notification to the object that the connection is up and running.
        */
        pTrrbl->eRequest = TREQ_APP_OPEN_COMPLETE;
        if( pConnRecord->pTrrblFO != NULL )
        {
            pTrrbl->pComBuf = pConnRecord->pTrrblFO->pComBuf;
        }
        pConnRecord->lSteps |= CM_PT_AOC_ISSUED;
    }
    else
    {
        /*
        ** Build an app open tribble to get initial approval of the connection from the object we're trying to connect to.
        */
        pTrrbl->eRequest = TREQ_APP_OPEN;
        if( pConnRecord->pTrrblFO != NULL )
        {
            pTrrbl->pComBuf = pConnRecord->pTrrblFO->pComBuf;
        }
        pConnRecord->lSteps |= CM_PT_AO_ISSUED;
        pConnRecord->iState |= CM_PS_OPENING;
    }
    /*
    ** Route the request to the object we're connecting to.
    */
    pTrrbl->iClass      = pConnRecord->iClass;
    pTrrbl->iInstance   = pConnRecord->iInstance;
    pTrrbl->iState      = pConnRecord->iState;

    pTrrbl->eStatus = NA_SUCCESS;

    if( pTrrbl->iClass == NA_SRV_TASK_CLASS )
    {
        pParam = gSrvObjectTaskQueue;
        pMrFunc = NULL;
    }
    else if( ( pParam = MR_GetMsgQueueByClass( pTrrbl->iClass, &pMrFunc ) ) == NULL )
    {
        pTrrbl->eStatus = MR_UNROUTABLE_PACKET;
        GS_ReturnTrrbl( pTrrbl );
    }
    if( pParam != NULL )
    {
        switch( pConnRecord->bClassTrigger & CM_TCT_CLASS_MASK )
        {
#if defined ( CD_USE_CLASS_0 ) || defined ( CD_USE_CLASS_1 )
            case CM_TCT_CLASS_0:
            case CM_TCT_CLASS_1:
                if( pConnRecord->iClass != SY_CLASS_NUMBER )
                {
                    pTrrbl->eStatus = CM_UNCONNECTABLE_OBJECT;
                    GS_ReturnTrrbl( pTrrbl );
                }
                break;
#endif
            case CM_TCT_CLASS_3:
            case CM_TCT_CLASS_4:
            case CM_TCT_CLASS_5:
            case CM_TCT_CLASS_6:
                if( ( pConnRecord->iClass != MR_CLASS_NUMBER ) && ( pConnRecord->iClass != NA_SRV_TASK_CLASS ) )
                {
                    pTrrbl->eStatus = CM_UNCONNECTABLE_OBJECT;
                    GS_ReturnTrrbl( pTrrbl );
                }
                break;

            default:
                pTrrbl->eStatus = CM_UNCONNECTABLE_OBJECT;
                GS_ReturnTrrbl( pTrrbl );
                break;
        }
    }
    if( pTrrbl->eStatus == NA_SUCCESS )
    {
        if( pMrFunc == NULL )
        {
            GS_PutMsgQueue( (GS_MsgQueueType)pParam, pTrrbl );
        }
        else
        {
            ( pMrFunc )( pParam, (GS_TrrblType *)pTrrbl );
        }
    }
}

/*---------------------------------------------------------------------------
** cm_IssueFwdReply()
**---------------------------------------------------------------------------
*/
void    cm_IssueFwdReply( CM_ConnectionRecordType *pConnRecord, BOOL8 fOpen )
{
    CB_ComBufType       *pComBuf;
    CD_PacketTrrblType  *pTrrbl;
    CD_PacketTrrblType  **ppTrrbl;
    UINT8               bServiceCode;

    /*
    ** We're a target.
    ** Issue either a forward open reply or a forward close reply.
    */
    if( fOpen )
    {
        ppTrrbl = &( pConnRecord->pTrrblFO );
        pTrrbl  = pConnRecord->pTrrblFO;
        pComBuf = pTrrbl->pComBuf;
    }
    else
    {
        ppTrrbl = &( pConnRecord->pTrrblFC );
        pTrrbl  = pConnRecord->pTrrblFC;
        pComBuf = pTrrbl->pComBuf;
    }
    /*
    ** Choose a response packet to build.
    */
    if( fOpen && ( pConnRecord->bGenStatus == CI_GRC_SUCCESS ) )
    {
        /*
        ** Build good forward open response.
        ** Declare pointer to forward open reply structure for temp use.
        */
        CM_LeFwdOpenReplyType   *pLeFwdReply;

        CB_ExpandComBuf( pComBuf, sizeof( CM_LeFwdOpenReplyType ) );
        pLeFwdReply = CB_GetDataPtrComBuf( pComBuf );

        if( ( ( pConnRecord->bClassTrigger & CM_TCT_CLASS_MASK ) == CM_TCT_CLASS_0 )
         || ( ( pConnRecord->bClassTrigger & CM_TCT_CLASS_MASK ) == CM_TCT_CLASS_1 ) )
        {
            if( pConnRecord->iPortId == CD_CONTROLNET_PORT )
            {
                pLeFwdReply->sLeOTConnId.T24.iLeConnNumber = UC_iTOiLe( pConnRecord->sOTConnId.T24.iConnNumber );
                pLeFwdReply->sLeOTConnId.T24.bMacId        = pConnRecord->sOTConnId.T24.bMacId;
                pLeFwdReply->sLeTOConnId.T24.iLeConnNumber = UC_iTOiLe( pConnRecord->sTOConnId.T24.iConnNumber );
                pLeFwdReply->sLeTOConnId.T24.bMacId        = pConnRecord->sTOConnId.T24.bMacId;
            }
            else
            {
                UC_lTObSwap( &pLeFwdReply->sLeOTConnId.aT32[ 0 ], pConnRecord->sOTConnId.lT32 );
                UC_lTObSwap( &pLeFwdReply->sLeTOConnId.aT32[ 0 ], pConnRecord->sTOConnId.lT32 );
#ifdef EN_USE_CLASS_1
                if( pConnRecord->iRxSocPort )
                {
                    pTrrbl->iOTPort = pConnRecord->iRxSocPort;
                    pTrrbl->lOTAddr = pConnRecord->lRxSocAddr;
                }
                else
                {
                    pTrrbl->iOTPort = 0;
                    pTrrbl->lOTAddr = 0;
                }
                if( pConnRecord->iTxSocPort )
                {
                    pTrrbl->iTOPort = pConnRecord->iTxSocPort;
                    pTrrbl->lTOAddr = pConnRecord->lTxSocAddr;
                }
                else
                {
                    pTrrbl->iTOPort = 0;
                    pTrrbl->lTOAddr = 0;
                }
#endif
            }
        }
        else
        {
            UC_lTObSwap( &pLeFwdReply->sLeOTConnId.aT32[ 0 ], pConnRecord->sOTConnId.lT32 );
            UC_lTObSwap( &pLeFwdReply->sLeTOConnId.aT32[ 0 ], pConnRecord->sTOConnId.lT32 );
        }
        pLeFwdReply->iLeOConnectionSn = UC_iTOiLe( pConnRecord->iOConnectionSn );
        pLeFwdReply->iLeOVendorId     = UC_iTOiLe( pConnRecord->iOVendorId );

        UC_lTObSwap( &pLeFwdReply->lLeODeviceSn[ 0 ], pConnRecord->lODeviceSn );
        UC_lTObSwap( &pLeFwdReply->lLeOTApi[ 0 ], pConnRecord->lOTApi );
        UC_lTObSwap( &pLeFwdReply->lLeTOApi[ 0 ], pConnRecord->lTOApi );

		/* サーバCIPコネクションカウントしない(=CIP切断時TCPを切断しない)(E/IPコンフォーマンス対応) */
        /*pTrrbl->fOpenCIPConnection = TRUE;*/
        pTrrbl->fOpenCIPConnection = FALSE;
    }
    else
    {
        /*
        ** Build forward open error response or any forward close response.
        ** They are all the same format.
        ** Declare pointer to forward open error reply structure for temp use.
        */
        CM_LeFwdOpenErrorReplyType  *pLeFwdReply;

        if( pConnRecord->bGenStatus != CI_GRC_SUCCESS )
        {
            CB_ClearComBuf( pComBuf );
            CB_PreSetComBuf( pComBuf, 0x00 );
            if( fOpen )
            {
                CB_PreSetComBuf( pComBuf, pConnRecord->bOpenPathSizeWord );
            }
            else
            {
                CB_PreSetComBuf( pComBuf, pConnRecord->bClosePathSizeWord );
            }
        }
        else    /* Forward Close & Success */
        {
			/* ForwardClose正常終了時はTCPコネクションを切断しないようにする(E/IPコンフォーマンス対応) */
            /*pTrrbl->fCloseCIPConnection = TRUE;*/
            pTrrbl->fCloseCIPConnection = FALSE;
        }
        CB_ExpandComBuf( pComBuf, sizeof( CM_LeFwdOpenErrorReplyType ) );
        pLeFwdReply = CB_GetDataPtrComBuf( pComBuf );

        UC_lTObSwap( &pLeFwdReply->lLeODeviceSn[ 0 ], pConnRecord->lODeviceSn );
        pLeFwdReply->iLeOVendorId     = UC_iTOiLe( pConnRecord->iOVendorId );
        pLeFwdReply->iLeOConnectionSn = UC_iTOiLe( pConnRecord->iOConnectionSn );
    }

    if( fOpen )
    {
#ifdef  CM_USE_LARGE_FOPEN
        bServiceCode = pConnRecord->fLargeOpen ? CM_SC_LARGE_FWD_OPEN : CM_SC_FWD_OPEN;
#else
        bServiceCode = CM_SC_FWD_OPEN;
#endif
    }
    else
    {
        bServiceCode = CM_SC_FWD_CLOSE;
    }
    CI_PrependReplyHeaderExt( pComBuf, bServiceCode, pConnRecord->bGenStatus, pConnRecord->iObjStatus );
    GS_ReturnTrrblCombuf( pTrrbl );
    *ppTrrbl = NULL;
}

/*---------------------------------------------------------------------------
** cm_IssueNewTransport()
**---------------------------------------------------------------------------
*/
void    cm_IssueNewTransport( CM_ConnectionRecordType *pConnRecord, BOOL8 fTx )
{
    CD_TransportTrrblType *pTrrbl;

    /*
    ** Allocate and initialize a fresh transport tribble.
    */
    pTrrbl = GS_NewTrrbl( CD_TransportTrrblType );
    pTrrbl->eRequest            = TREQ_NEW_TRANSPORT;
    pTrrbl->xReturnQueue        = CM_xQid;
    pTrrbl->lMacId              = pConnRecord->lMacId;
    pTrrbl->iRecordId           = pConnRecord->iRecordId;
    pTrrbl->pConnRecord         = (void *)pConnRecord;
    /*
    ** Fill in the transport specifics.
    */
    pTrrbl->bClassTrigger       = pConnRecord->bClassTrigger;
    pTrrbl->iOTConnParams       = pConnRecord->iOTConnParams;
    pTrrbl->iTOConnParams       = pConnRecord->iTOConnParams;
    pTrrbl->lConnTimeout        = pConnRecord->lTimeout;
#ifdef CD_SM_OBJECTS
    pTrrbl->bTxRate             = pConnRecord->bTxRate;
    pTrrbl->bTxStartNut         = pConnRecord->bTxStartNut;
#endif
    pTrrbl->fOriginator         = ( pConnRecord->iState & CM_PS_ORIGINATOR ) ? TRUE : FALSE;
    pTrrbl->fTx                 = fTx;
    pTrrbl->iRxDataSize         =
    pTrrbl->iTxDataSize         = fTx ? pConnRecord->iTxDataSize : pConnRecord->iRxDataSize;
    pTrrbl->pRxCopyFunction     = pConnRecord->pRxCopyFunction;
    pTrrbl->pTxCopyFunction     = pConnRecord->pTxCopyFunction;
#ifdef EN_USE_REAL_UDP
    pTrrbl->pTxGetBuffFunction  = pConnRecord->pTxGetBuffFunction;
#endif
#ifdef EN_USE_CLASS_1
    if( pConnRecord->iState & CM_PS_ORIGINATOR )
    {
        pTrrbl->bTxHeaderFormat     = pConnRecord->bOTHeaderFormat;
        pTrrbl->bRxHeaderFormat     = pConnRecord->bTOHeaderFormat;
    }
    else
    {
        pTrrbl->bTxHeaderFormat     = pConnRecord->bTOHeaderFormat;
        pTrrbl->bRxHeaderFormat     = pConnRecord->bOTHeaderFormat;
    }
    if( fTx )
    {
        pTrrbl->eAddressing     = pConnRecord->eTxAddressing;
        pTrrbl->iSocPort        = pConnRecord->iTxSocPort;
        pTrrbl->lSocAddr        = pConnRecord->lTxSocAddr;
        pTrrbl->lRpi            = pConnRecord->lTxRpi;
    }
    else
    {
        pTrrbl->eAddressing     = pConnRecord->eRxAddressing;
        pTrrbl->iSocPort        = pConnRecord->iRxSocPort;
        pTrrbl->lSocAddr        = pConnRecord->lRxSocAddr;
        pTrrbl->lRpi            = pConnRecord->lRxRpi;
    }
#endif
    pTrrbl->xTxAppSpecific      = pConnRecord->xTxAppSpecific;
    pTrrbl->xRxAppSpecific      = pConnRecord->xRxAppSpecific;
    pTrrbl->iTxUniCode          = pConnRecord->iTxUniCode;
    pTrrbl->iRxUniCode          = pConnRecord->iRxUniCode;
    pTrrbl->xQid                = pConnRecord->xQid;
    pTrrbl->fBridge             = pConnRecord->fBridge;

    if( pConnRecord->iPortId == CD_CONTROLNET_PORT )
    {
        UC_CopyMem( pTrrbl->Tag.BYTE.abRx, pConnRecord->LeRxTag.BYTE, 3 );
        UC_CopyMem( pTrrbl->Tag.BYTE.abTx, pConnRecord->LeTxTag.BYTE, 3 );
    }
    else
    {
        pTrrbl->Tag.DWORD.lRx = pConnRecord->LeRxTag.DWORD;
        pTrrbl->Tag.DWORD.lTx = pConnRecord->LeTxTag.DWORD;
    }
    /*
    ** Send the request to the comm device task.
    */
    GS_PutMsgQueue( CD_p[ pConnRecord->iPortId ].xConfigQid, pTrrbl );
}

/*---------------------------------------------------------------------------
** cm_IssueReserveTransport()
**---------------------------------------------------------------------------
*/
void    cm_IssueReserveTransport( CM_ConnectionRecordType *pConnRecord )
{
    CD_TransportTrrblType *pTrrbl;

    /*
    ** Allocate and initialize a fresh transport tribble.
    */
    pTrrbl = GS_NewTrrbl( CD_TransportTrrblType );
    pTrrbl->eRequest            = TREQ_RESERVE_TRANSPORTS;
    pTrrbl->xReturnQueue        = CM_xQid;
    pTrrbl->lMacId              = pConnRecord->lMacId;
    pTrrbl->iPortId             = pConnRecord->iPortId;
    pTrrbl->iRecordId           = pConnRecord->iRecordId;
    pTrrbl->pConnRecord         = (void *)pConnRecord;
    /*
    ** Fill in the transport specifics.
    */
    pTrrbl->bClassTrigger       = pConnRecord->bClassTrigger;
    pTrrbl->iOTConnParams       = pConnRecord->iOTConnParams;
    pTrrbl->iTOConnParams       = pConnRecord->iTOConnParams;
    pTrrbl->lConnTimeout        = pConnRecord->lTimeout;
#ifdef CD_SM_OBJECTS
    pTrrbl->bTxRate             = pConnRecord->bTxRate;
    pTrrbl->bTxStartNut         = pConnRecord->bTxStartNut;
#endif
    pTrrbl->fOriginator         = ( pConnRecord->iState & CM_PS_ORIGINATOR ) ? TRUE : FALSE;
    pTrrbl->fTx                 = ( pConnRecord->iState & CM_PS_ORIGINATOR ) ? TRUE : FALSE;
    pTrrbl->iRxDataSize         = pConnRecord->iRxDataSize;
    pTrrbl->iTxDataSize         = pConnRecord->iTxDataSize;
    pTrrbl->pRxCopyFunction     = pConnRecord->pRxCopyFunction;
    pTrrbl->pTxCopyFunction     = pConnRecord->pTxCopyFunction;
#ifdef EN_USE_REAL_UDP
    pTrrbl->pTxGetBuffFunction  = pConnRecord->pTxGetBuffFunction;
#endif
    pTrrbl->xTxAppSpecific      = pConnRecord->xTxAppSpecific;
    pTrrbl->xRxAppSpecific      = pConnRecord->xRxAppSpecific;
    pTrrbl->iTxUniCode          = pConnRecord->iTxUniCode;
    pTrrbl->iRxUniCode          = pConnRecord->iRxUniCode;
    pTrrbl->xQid                = pConnRecord->xQid;
    pTrrbl->fBridge             = pConnRecord->fBridge;

    if( pConnRecord->iState & CM_PS_ORIGINATOR )
    {
        pTrrbl->Tag.DWORD.lTx   = pConnRecord->sOTConnId.lT32;
        pTrrbl->Tag.DWORD.lRx   = pConnRecord->sTOConnId.lT32;
    }
    else
    {
        pTrrbl->Tag.DWORD.lRx   = pConnRecord->sOTConnId.lT32;
        pTrrbl->Tag.DWORD.lTx   = pConnRecord->sTOConnId.lT32;
    }
    pConnRecord->lSteps |= CM_PT_R_TRAN_ISSUED;
    /*
    ** Send the request to the comm device task.
    */
    GS_PutMsgQueue( CD_p[ pConnRecord->iPortId ].xConfigQid, pTrrbl );
}

/*---------------------------------------------------------------------------
** cm_IssueStartTransport()
**---------------------------------------------------------------------------
*/
void    cm_IssueStartTransport( CM_ConnectionRecordType *pConnRecord )
{
    CD_TransportTrrblType *pTrrbl;

    /*
    ** Allocate and initialize a fresh transport tribble.
    */
    pTrrbl = GS_NewTrrbl( CD_TransportTrrblType );
    pTrrbl->eRequest        = TREQ_START_TRANSPORTS;
    pTrrbl->xReturnQueue    = CM_xQid;
    pTrrbl->lMacId          = pConnRecord->lMacId;
    pTrrbl->iRecordId       = pConnRecord->iRecordId;
    pTrrbl->pConnRecord     = (void *)pConnRecord;
    pTrrbl->iTransportId    = pConnRecord->iTxTransportId;
    pTrrbl->fBridge         = pConnRecord->fBridge;
    pTrrbl->bClassTrigger   = pConnRecord->bClassTrigger;
    pTrrbl->lConnTimeout    = pConnRecord->lTimeout;
    pTrrbl->xTxAppSpecific  = pConnRecord->xTxAppSpecific;
    pTrrbl->xRxAppSpecific  = pConnRecord->xRxAppSpecific;
    pTrrbl->fTx             = ( pConnRecord->iState & CM_PS_ORIGINATOR ) ? TRUE : FALSE;
    if( pConnRecord->pTrrblFO == NULL )
    {
        /*
        ** Client
        */
        pTrrbl->Tag.DWORD.lTx   = pConnRecord->sOTConnId.lT32;
        pTrrbl->Tag.DWORD.lRx   = pConnRecord->sTOConnId.lT32;
        pTrrbl->xCdHandle       = NULL;
    }
    else
    {
        /*
        ** Server
        */
        pTrrbl->Tag.DWORD.lRx   = pConnRecord->sOTConnId.lT32;
        pTrrbl->Tag.DWORD.lTx   = pConnRecord->sTOConnId.lT32;
        pTrrbl->xCdHandle       = pConnRecord->pTrrblFO->xCdHandle;
    }
    pConnRecord->lSteps |= CM_PT_S_TRAN_ISSUED;
    /*
    ** Send the request to the comm device task.
    */
    GS_PutMsgQueue( CD_p[ pConnRecord->iPortId ].xConfigQid, pTrrbl );
}

/*---------------------------------------------------------------------------
** cm_IssueDeleteTransports()
**---------------------------------------------------------------------------
*/
void    cm_IssueDeleteTransports( CM_ConnectionRecordType *pConnRecord )
{
    CD_TransportTrrblType *pTrrbl;

    /*
    ** Issue delete transport requests for any and all transports
    ** associated with this connection.
    */
    if( pConnRecord->iRxTransportId < CM_TRAN_ID_REAL )
    {
        pTrrbl = GS_NewTrrbl( CD_TransportTrrblType );
        pTrrbl->eRequest        = TREQ_DELETE_TRANSPORT;
        pTrrbl->xReturnQueue    = CM_xQid;
        pTrrbl->iRecordId       = pConnRecord->iRecordId;
        pTrrbl->pConnRecord     = (void *)pConnRecord;
        pTrrbl->iTransportId    = pConnRecord->iRxTransportId;
        pTrrbl->bClassTrigger   = pConnRecord->bClassTrigger;
#ifdef EN_USE_CLASS_1
        pTrrbl->lRpi            = pConnRecord->lRxRpi;
#endif
        pTrrbl->fTx             = FALSE;
        GS_PutMsgQueue( CD_p[ pConnRecord->iPortId ].xConfigQid, pTrrbl );
        pConnRecord->iRxTransportId = CM_TRAN_ID_STOPPING;
    }
    if( pConnRecord->iTxTransportId < CM_TRAN_ID_REAL )
    {
        pTrrbl = GS_NewTrrbl( CD_TransportTrrblType );
        pTrrbl->eRequest = TREQ_DELETE_TRANSPORT;
#ifdef  SY_USE_SERVICE
        if( SY_TxTransportFree( pConnRecord->iConnPointProducer, pConnRecord->iTxTransportId ) )
        {
            pTrrbl->eRequest = TREQ_DELETE_TRANSPORT;
        }
        else
        {
            pTrrbl->eRequest = TREQ_HOLD_TRANSPORT;
        }
#endif
#ifdef  CM_USE_IO_BRIDGE
        if( pConnRecord->xTxAppSpecific != NULL )
        {
            if( ( (cm_AppIfRecordType *)( pConnRecord->xTxAppSpecific ) )->iUserCount <= 1 )
            {
                pTrrbl->eRequest = TREQ_DELETE_TRANSPORT;
            }
            else
            {
                pTrrbl->eRequest = TREQ_HOLD_TRANSPORT;
            }
        }
#endif
        pTrrbl->xReturnQueue    = CM_xQid;
        pTrrbl->iRecordId       = pConnRecord->iRecordId;
        pTrrbl->iTransportId    = pConnRecord->iTxTransportId;
        pTrrbl->pConnRecord     = (void *)pConnRecord;
#ifdef EN_USE_CLASS_1
        pTrrbl->lRpi            = pConnRecord->lTxRpi;
#endif
        pTrrbl->fTx             = TRUE;
        GS_PutMsgQueue( CD_p[ pConnRecord->iPortId ].xConfigQid, pTrrbl );
        pConnRecord->iTxTransportId = CM_TRAN_ID_STOPPING;
    }
}

/*---------------------------------------------------------------------------
** cm_IssueRemoveOrgFwdTransport()
**---------------------------------------------------------------------------
*/
void    cm_IssueRemoveOrgFwdTransport( CM_ConnectionRecordType *pConnRecord )
{
    CD_TransportTrrblType *pTrrbl;

    pTrrbl = GS_NewTrrbl( CD_TransportTrrblType );
    pTrrbl->eRequest        = TREQ_REMOVE_ORG_FWD_TRANSPORT;
    pTrrbl->xReturnQueue    = CM_xQid;
    pTrrbl->iRecordId       = pConnRecord->iRecordId;
    pTrrbl->lMacId          = pConnRecord->lMacId;
    pConnRecord->lSteps |= CM_PT_F_TRAN_ISSUED;
    GS_PutMsgQueue( CD_p[ pConnRecord->iPortId ].xConfigQid, pTrrbl );
}

/*---------------------------------------------------------------------------
** cm_IssueRemoveTrgFwdTransport()
**---------------------------------------------------------------------------
*/
void    cm_IssueRemoveTrgFwdTransport( CM_ConnectionRecordType *pConnRecord )
{
    CD_TransportTrrblType *pTrrbl;

    pTrrbl = GS_NewTrrbl( CD_TransportTrrblType );
    pTrrbl->eRequest        = TREQ_REMOVE_TRG_FWD_TRANSPORT;
    pTrrbl->xReturnQueue    = CM_xQid;
    pTrrbl->iRecordId       = pConnRecord->iRecordId;
    pTrrbl->pConnRecord     = (void *)pConnRecord;
    pConnRecord->lSteps |= CM_PT_S_SOCKC_ISSUED;
    GS_PutMsgQueue( CD_p[ pConnRecord->iPortId ].xConfigQid, pTrrbl );
}

/*---------------------------------------------------------------------------
** cm_IssueRemoveTransport()
**---------------------------------------------------------------------------
*/
void    cm_IssueRemoveTransport( CM_ConnectionRecordType *pConnRecord )
{
    CD_TransportTrrblType *pTrrbl;

    /*
    ** Issue delete transport requests for any and all transports
    ** associated with this connection.
    */
    pTrrbl = GS_NewTrrbl( CD_TransportTrrblType );
    pTrrbl->eRequest        = TREQ_REMOVE_TRANSPORT;
    pTrrbl->xReturnQueue    = CM_xQid;
    pTrrbl->iRecordId       = pConnRecord->iRecordId;
    pTrrbl->iTransportId    = pConnRecord->iTxTransportId;
    pTrrbl->bClassTrigger   = pConnRecord->bClassTrigger;
    pTrrbl->pConnRecord     = (void *)pConnRecord;
    pTrrbl->fTx             = ( pConnRecord->iState & CM_PS_ORIGINATOR ) ? TRUE : FALSE;
    pConnRecord->lSteps |= CM_PT_D_TRAN_ISSUED;
    GS_PutMsgQueue( CD_p[ pConnRecord->iPortId ].xConfigQid, pTrrbl );
}

#ifdef CD_SM_OBJECTS
/*---------------------------------------------------------------------------
** cm_TimeOutValueCheck()
**---------------------------------------------------------------------------
*/
BOOL8   cm_TimeOutValueCheck( UINT32 lApi, CM_ConnectionRecordType *psConnRecord )
{
    UINT32  lTimeout;
    UINT32  lRpi;

    if( psConnRecord->iPortId == CD_CONTROLNET_PORT )
    {
        if( ( ( psConnRecord->bClassTrigger & CM_TCT_CLASS_MASK ) == CM_TCT_CLASS_0 )
           || ( psConnRecord->bClassTrigger & CM_TCT_CLASS_MASK ) == CM_TCT_CLASS_1 ) )
        {
            if( !SM_CD_CheckSmaxNetParams() )
            {
                return( FALSE );
            }
            lTimeout = lApi * ( 4 << psConnRecord->bTimeoutMult );
            lRpi = SM_CD_GetNutTimeParams() * ( UINT32 )psConnRecord->bTxRate;
            if( ( lRpi * 3 ) > lTimeout )
            {
                return( FALSE );
            }
        }
        else
        {
            lTimeout = lApi * ( 4 << psConnRecord->bTimeoutMult );
            lRpi = SM_CD_GetNutTimeParams() * ( UINT32 )psConnRecord->bTxRate;
            if( lRpi > lTimeout )
            {
                return( FALSE );
            }
        }
    }
    return( TRUE );
}
#endif

/*---------------------------------------------------------------------------
** cm_ProcessAppClose()
**---------------------------------------------------------------------------
*/
void    cm_ProcessAppClose( CM_AppOpenCloseTrrblType *pTrrbl )
{
    CB_ComBufType           *pComBuf;
    CM_ConnectionRecordType *pConnRecord;

    /*
    ** Get the connection record pointer & toss the tribble.
    */
    pConnRecord = pTrrbl->psConnRecord;
    GS_DeleteTrrbl( pTrrbl );
    /*
    ** If the app returned an empty combuf, build a word aligned zero length
    ** data segment in it before going any further.
    */
    if( pConnRecord->pTrrblFC != NULL )
    {
        pComBuf = pConnRecord->pTrrblFC->pComBuf;
        if( ( pComBuf != NULL ) && ( CB_GetDataSizeComBuf( pComBuf ) == 0 ) )
        {
            CB_ClearAndExpandComBuf( pComBuf, 2 );
            *( (UINT16 *)CB_GetDataPtrComBuf( pComBuf ) ) = 0;
        }
    }
    /*
    ** Note that we've received the response and continue processing.
    */
    pConnRecord->lSteps |= CM_PT_AC_RETURNED;
    cm_ContinueProcessing( pConnRecord );
}

/*---------------------------------------------------------------------------
** cm_ProcessAppOpen()
**---------------------------------------------------------------------------
*/
void    cm_ProcessAppOpen( CM_AppOpenCloseTrrblType *pTrrbl )
{
    CB_ComBufType           *pComBuf;
    CM_ConnectionRecordType *pConnRecord;

    /*
    ** Get the connection record pointer and the remains of the forward open.
    */
    pConnRecord = pTrrbl->psConnRecord;
    pComBuf = pTrrbl->pComBuf;
    /*
    ** If the app returned an empty combuf, build a word aligned zero length
    ** data segment in it before going any further.
    */
    if( ( pComBuf != NULL ) && ( CB_GetDataSizeComBuf( pComBuf ) == 0 ) )
    {
        CB_ClearAndExpandComBuf( pComBuf, 2 );
        *( (UINT16 *)CB_GetDataPtrComBuf( pComBuf ) ) = 0;
    }
    if( pTrrbl->eStatus != NA_SUCCESS )
    {
        /*
        ** If the object doesn't exist or can't accept connections,
        ** put the appropriate status details into the connection record.
        */
        pConnRecord->bGenStatus     = CI_GRC_FAILURE;
        pConnRecord->eCauseClose    = CM_CLOSE_APP_FAILURE;

        if( pTrrbl->eStatus == MR_UNROUTABLE_PACKET )
        {
            pConnRecord->iObjStatus = CM_ERC_BAD_SEGMENT;
        }
        else if( pTrrbl->eStatus == CM_UNCONNECTABLE_OBJECT )
        {
            pConnRecord->iObjStatus = CM_ERC_NO_APP_RESOURCES;
        }
        else
        {
            pConnRecord->iObjStatus = CM_ERC_MISCELLANEOUS;
        }
        /*
        ** If there was a problem, bump the processing state so we don't bother the app object anymore.
        */
        if( pConnRecord->iState & CM_PS_ORIGINATOR )
        {
            pConnRecord->lSteps |= ( CM_PT_FC_ISSUED | CM_PT_FC_RETURNED );
        }
        pConnRecord->lSteps |= ( CM_PT_AC_ISSUED | CM_PT_AC_RETURNED );
    }
    /*
    ** Discard the app open response tribble.
    ** Note that we've received the response.
    */
    GS_DeleteTrrbl( pTrrbl );
    pConnRecord->lSteps |= CM_PT_AO_RETURNED;

    if( pConnRecord->bGenStatus != CI_GRC_SUCCESS )
    {
        pConnRecord->lSteps |= ( CM_PT_AOC_ISSUED | CM_PT_AOC_RETURNED );
    }
    /*
    ** Continue processing this connection.
    */
    cm_ContinueProcessing( pConnRecord );
}

/*---------------------------------------------------------------------------
** cm_ProcessAppOpenComplete()
**---------------------------------------------------------------------------
*/
void    cm_ProcessAppOpenComplete( CM_AppOpenCloseTrrblType *pTrrbl )
{
    CM_ConnectionRecordType *pConnRecord;

    /*
    ** Grab the stuff of interest from the response tribble & toss it.
    */
    pConnRecord = pTrrbl->psConnRecord;
    GS_DeleteTrrbl( pTrrbl );
    /*
    ** Put the tags we picked into the connection record so they get
    ** put into the forward open response back to the originator.
    */
    if( ( ( pConnRecord->bClassTrigger & CM_TCT_CLASS_MASK ) == CM_TCT_CLASS_0 )
     || ( ( pConnRecord->bClassTrigger & CM_TCT_CLASS_MASK ) == CM_TCT_CLASS_1 ) )
    {
        if( ( pConnRecord->iOTConnParams & CM_CP_TYPE_MASK ) == CM_CP_TYPE_POINT )
        {
            /*
            ** Originator to target connection (O-T).
            ** Point to point, we pick the tag.
            */
            if( pConnRecord->iPortId == CD_CONTROLNET_PORT )
            {
                pConnRecord->sOTConnId.T24.bMacId      = (UINT8)CD_p[ pConnRecord->iPortId ].lMacId;
                pConnRecord->sOTConnId.T24.iConnNumber = pConnRecord->iRxTransportId;

                pConnRecord->LeRxTag.BYTE[ 0 ] = (UINT8)CD_p[ pConnRecord->iPortId ].lMacId;
                pConnRecord->LeRxTag.BYTE[ 1 ] = (UINT8)( pConnRecord->iRxTransportId & 0x00ff );
                pConnRecord->LeRxTag.BYTE[ 2 ] = (UINT8)( ( pConnRecord->iRxTransportId >> 8 ) & 0x00ff );
            }
            else
            {
                pConnRecord->sOTConnId.lT32 = ( UINT32 )pConnRecord->iRxTransportId | ( ( UINT32 )CD_p[ CD_ETHERNET_PORT ].iIncarnationId << 16 );
                pConnRecord->LeRxTag.DWORD  = ( UINT32 )pConnRecord->iRxTransportId | ( ( UINT32 )CD_p[ CD_ETHERNET_PORT ].iIncarnationId << 16 );
            }
        }
        if( ( pConnRecord->iTOConnParams & CM_CP_TYPE_MASK ) == CM_CP_TYPE_MULTICAST )
        {
            /*
            ** Target to originator connection (T-O).
            ** Multicast, we pick the tag.
            */
            if( pConnRecord->iPortId == CD_CONTROLNET_PORT )
            {
                pConnRecord->sTOConnId.T24.bMacId      = (UINT8)CD_p[ pConnRecord->iPortId ].lMacId;
                pConnRecord->sTOConnId.T24.iConnNumber = pConnRecord->iTxTransportId;

                pConnRecord->LeTxTag.BYTE[ 0 ] = (UINT8)CD_p[ pConnRecord->iPortId ].lMacId;
                pConnRecord->LeTxTag.BYTE[ 1 ] = (UINT8)( pConnRecord->iTxTransportId & 0x00ff );
                pConnRecord->LeTxTag.BYTE[ 2 ] = (UINT8)( ( pConnRecord->iTxTransportId >> 8 ) & 0x00ff );
            }
            else
            {
                pConnRecord->sTOConnId.lT32 = ( UINT32 )pConnRecord->iTxTransportId | ( ( UINT32 )CD_p[ CD_ETHERNET_PORT ].iIncarnationId << 16 );
                pConnRecord->LeTxTag.DWORD  = ( UINT32 )pConnRecord->iTxTransportId | ( ( UINT32 )CD_p[ CD_ETHERNET_PORT ].iIncarnationId << 16 );
            }
        }
    }
    /*
    ** Note that we've received the response.
    ** Continue processing the connection.
    */
    pConnRecord->lSteps |= CM_PT_AOC_RETURNED;
    cm_ContinueProcessing( pConnRecord );
}

/*---------------------------------------------------------------------------
** cm_ParseIoiPath()
**---------------------------------------------------------------------------
*/
UINT8   cm_ParseIoiPath( CM_ConnectionRecordType *pConnRecord, UINT8 *pbPath, INT16 iSize, UINT16 *piObjStatus )
{
    INT16           iSegSize;
    UINT8           bSegment;
    BOOL8           fPointFirst, fSetClass;
    UINT16          iClass, iInstance;
    CI_LeKeyType    *psLeKey;
#ifdef  TN_USE_SERVICE
    UINT16          iTnInst;
#endif

    fPointFirst = TRUE;
    fSetClass   = FALSE;
    while( iSize > 0 )
    {
        if( ( bSegment = *pbPath ) == 0x61 )
        {
            bSegment = 0x91;
        }
        if( ( bSegment & CI_SEGMENT_TYPE_MASK ) == CI_NETWORK_SEGMENT )
        {
            if( ( bSegment & CI_NETWORK_SEG_FORMAT_MASK ) == CI_NETWORK_SEG_1_BYTE )
            {
#ifdef CD_SM_OBJECTS
                if( ( bSegment & CI_NETWORK_SEG_TYPE_MASK ) == CI_NETWORK_SEG_SCHEDULE )
                {
                    cm_UnpackSchedule( pConnRecord, *( (UINT8 *)( pbPath + 1 ) ) );
                }
#endif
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
                    /*
                    ** 8 bit class segment.
                    */
                    pConnRecord->iClass = *( pbPath + 1 );
                    fSetClass = TRUE;
                    iSegSize = 1;
                    break;

                case CI_LOGICAL_SEGMENT + CI_LOGICAL_SEG_CLASS + CI_LOGICAL_SEG_16_BIT:
                    /*
                    ** 16 bit class segment.
                    */
                    pConnRecord->iClass = UC_iTOiLe( *( (UINT16*)( pbPath + 2 ) ) );
                    fSetClass = TRUE;
                    iSegSize = 2;
                    break;

                case CI_LOGICAL_SEGMENT + CI_LOGICAL_SEG_CON_POINT + CI_LOGICAL_SEG_8_BIT:
                    /*
                    ** Connection point segment.
                    ** First connection point is for Class1 O-T (consumer) or Class3 ClassID,
                    ** second is for Class1 T-O (producer)  or Class3 InstanceID.
                    */
                    if( fPointFirst )
                    {
                        pConnRecord->iConnPointProducer = (UINT16)( *( pbPath + 1 ) );
                        pConnRecord->iConnPointConsumer = 0x0000;

                        if( !pConnRecord->iConnPointProducer )
                        {
                            pConnRecord->bHeaderProducer = 0;
                            pConnRecord->bTOHeaderFormat = CM_RI_HEART_BEAT;
                        }
                        else
                        {
#if defined ( CD_USE_RUN_IDLE_HEADER )
                            pConnRecord->bTOHeaderFormat = CM_RI_32BIT_HEADER;
                            pConnRecord->bHeaderProducer = 4;
#elif defined ( CD_USE_ZERO_LENGTH_FORMAT)
                            pConnRecord->bTOHeaderFormat = CM_RI_ZERO_LENGTH;
                            pConnRecord->bHeaderProducer = 0;
#else
                            pConnRecord->bTOHeaderFormat = CM_RI_PURE_DATA;
                            pConnRecord->bHeaderProducer = 0;
#endif
                        }
                        pConnRecord->bHeaderConsumer = 0;
                        pConnRecord->bOTHeaderFormat = CM_RI_HEART_BEAT;
                        fPointFirst = FALSE;
                    }
                    else
                    {
                        pConnRecord->iConnPointConsumer = pConnRecord->iConnPointProducer;
                        pConnRecord->iConnPointProducer = (UINT16)( *( pbPath + 1 ) );
                        pConnRecord->bHeaderConsumer    = pConnRecord->bHeaderProducer;
                        pConnRecord->bOTHeaderFormat    = pConnRecord->bTOHeaderFormat;

                        if( !pConnRecord->iConnPointProducer )
                        {
                            pConnRecord->bHeaderProducer = 0;
                            pConnRecord->bTOHeaderFormat = CM_RI_HEART_BEAT;
                        }
                        else
                        {
#if defined ( CD_USE_RUN_IDLE_HEADER )
                            pConnRecord->bTOHeaderFormat = CM_RI_32BIT_HEADER;
                            pConnRecord->bHeaderProducer = 4;
#elif defined ( CD_USE_ZERO_LENGTH_FORMAT)
                            pConnRecord->bTOHeaderFormat = CM_RI_ZERO_LENGTH;
                            pConnRecord->bHeaderProducer = 0;
#else
                            pConnRecord->bTOHeaderFormat = CM_RI_PURE_DATA;
                            pConnRecord->bHeaderProducer = 0;
#endif
                        }
                    }
                    iSegSize = 1;
                    break;

                case CI_LOGICAL_SEGMENT + CI_LOGICAL_SEG_CON_POINT + CI_LOGICAL_SEG_16_BIT:
                    /*
                    ** Connection point segment.
                    ** First connection point is for O-T (consumer),
                    ** second is for T-O (producer).
                    */
                    if( fPointFirst )
                    {
                        pConnRecord->iConnPointProducer = UC_iTOiLe( *( (UINT16*)( pbPath + 2 ) ) );
                        pConnRecord->iConnPointConsumer = 0x0000;

                        if( !pConnRecord->iConnPointProducer )
                        {
                            pConnRecord->bHeaderProducer = 0;
                            pConnRecord->bTOHeaderFormat = CM_RI_HEART_BEAT;
                        }
                        else
                        {
#if defined ( CD_USE_RUN_IDLE_HEADER )
                            pConnRecord->bTOHeaderFormat = CM_RI_32BIT_HEADER;
                            pConnRecord->bHeaderProducer = 4;
#elif defined ( CD_USE_ZERO_LENGTH_FORMAT)
                            pConnRecord->bTOHeaderFormat = CM_RI_ZERO_LENGTH;
                            pConnRecord->bHeaderProducer = 0;
#else
                            pConnRecord->bTOHeaderFormat = CM_RI_PURE_DATA;
                            pConnRecord->bHeaderProducer = 0;
#endif
                        }
                        pConnRecord->bHeaderConsumer = 0;
                        pConnRecord->bOTHeaderFormat = CM_RI_HEART_BEAT;
                        fPointFirst = FALSE;
                    }
                    else
                    {
                        pConnRecord->iConnPointConsumer = pConnRecord->iConnPointProducer;
                        pConnRecord->iConnPointProducer = UC_iTOiLe( *( (UINT16*)( pbPath + 2 ) ) );
                        pConnRecord->bHeaderConsumer    = pConnRecord->bHeaderProducer;
                        pConnRecord->bOTHeaderFormat    = pConnRecord->bTOHeaderFormat;
                        if( !pConnRecord->iConnPointProducer )
                        {
                            pConnRecord->bHeaderProducer = 0;
                            pConnRecord->bTOHeaderFormat = CM_RI_HEART_BEAT;
                        }
                        else
                        {
#if defined ( CD_USE_RUN_IDLE_HEADER )
                            pConnRecord->bTOHeaderFormat = CM_RI_32BIT_HEADER;
                            pConnRecord->bHeaderProducer = 4;
#elif defined ( CD_USE_ZERO_LENGTH_FORMAT)
                            pConnRecord->bTOHeaderFormat = CM_RI_ZERO_LENGTH;
                            pConnRecord->bHeaderProducer = 0;
#else
                            pConnRecord->bTOHeaderFormat = CM_RI_PURE_DATA;
                            pConnRecord->bHeaderProducer = 0;
#endif
                        }
                    }
                    iSegSize = 2;
                    break;

                case CI_DATA_SEGMENT + CI_DATA_SEG_SYMBOL:
                    /*
                    ** ANSI Extended Symbol segment.
                    */
#ifdef  TN_USE_SERVICE
						if( TN_IoiGetByName( (UINT16)( *( pbPath + 1 ) ), pbPath + 2, &iClass, &iInstance, &iTnInst ) != CI_GRC_SUCCESS )
						{
							*piObjStatus = CM_ERC_BAD_CONN_POINT;
							return( CI_GRC_FAILURE );
						}
#else
                    *piObjStatus = CM_ERC_BAD_SEGMENT;
                    return( CI_GRC_FAILURE );
#endif
                    if( ( ( pConnRecord->bClassTrigger & CM_TCT_CLASS_MASK ) == CM_TCT_CLASS_0 )
                     || ( ( pConnRecord->bClassTrigger & CM_TCT_CLASS_MASK ) == CM_TCT_CLASS_1 ) )
                    {
                        pConnRecord->iClass     = iClass;
                        pConnRecord->iInstance  = 1;
                        if( fPointFirst )
                        {
                            pConnRecord->iConnPointProducer = iInstance;
                            pConnRecord->iConnPointConsumer = 0x0000;

                            if( !pConnRecord->iConnPointProducer )
                            {
                                pConnRecord->bHeaderProducer = 0;
                                pConnRecord->bTOHeaderFormat = CM_RI_HEART_BEAT;
                            }
                            else
                            {
#if defined ( CD_USE_RUN_IDLE_HEADER )
                            pConnRecord->bTOHeaderFormat = CM_RI_32BIT_HEADER;
                            pConnRecord->bHeaderProducer = 4;
#elif defined ( CD_USE_ZERO_LENGTH_FORMAT)
                            pConnRecord->bTOHeaderFormat = CM_RI_ZERO_LENGTH;
                            pConnRecord->bHeaderProducer = 0;
#else
                            pConnRecord->bTOHeaderFormat = CM_RI_PURE_DATA;
                            pConnRecord->bHeaderProducer = 0;
#endif
                            }
                            pConnRecord->bHeaderConsumer = 0;
                            pConnRecord->bOTHeaderFormat = CM_RI_HEART_BEAT;
                            fPointFirst = FALSE;
                        }
                        else
                        {
                            pConnRecord->iConnPointConsumer = pConnRecord->iConnPointProducer;
                            pConnRecord->iConnPointProducer = iInstance;
                            pConnRecord->bHeaderConsumer    = pConnRecord->bHeaderProducer;
                            pConnRecord->bOTHeaderFormat    = pConnRecord->bTOHeaderFormat;
                            if( !pConnRecord->iConnPointProducer )
                            {
                                pConnRecord->bHeaderProducer = 0;
                                pConnRecord->bTOHeaderFormat = CM_RI_HEART_BEAT;
                            }
                            else
                            {
#if defined ( CD_USE_RUN_IDLE_HEADER )
                                pConnRecord->bTOHeaderFormat = CM_RI_32BIT_HEADER;
                                pConnRecord->bHeaderProducer = 4;
#elif defined ( CD_USE_ZERO_LENGTH_FORMAT)
                                pConnRecord->bTOHeaderFormat = CM_RI_ZERO_LENGTH;
                                pConnRecord->bHeaderProducer = 0;
#else
                                pConnRecord->bTOHeaderFormat = CM_RI_PURE_DATA;
                                pConnRecord->bHeaderProducer = 0;
#endif
                            }
                        }
                    }
                    else
                    {
                        if( !fSetClass )
                        {
                            pConnRecord->iClass     = iClass;
                            pConnRecord->iInstance  = iInstance;
                            fSetClass = TRUE;
                        }
                        else
                        {
                            pConnRecord->iConnPointConsumer = iClass;
                            pConnRecord->iConnPointProducer = iInstance;
                            fPointFirst = FALSE;
                        }
                    }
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
                    psLeKey = (void *)( pbPath + 2 );
                    iSegSize = *( pbPath + 1 ) + 1;

                    pConnRecord->sKey.iVendorId       = UC_iTOiLe( psLeKey->iLeVendorId );
                    pConnRecord->sKey.iProductType    = UC_iTOiLe( psLeKey->iLeProductType );
                    pConnRecord->sKey.iProductCode    = UC_iTOiLe( psLeKey->iLeProductCode );
                    pConnRecord->sKey.fUpdatesAllowed = psLeKey->bMajorRevision & CI_KEY_UPDATES_OK_MASK;
                    pConnRecord->sKey.bMajorRevision  = psLeKey->bMajorRevision & CI_KEY_MAJOR_REV_MASK;
                    pConnRecord->sKey.bMinorRevision  = psLeKey->bMinorRevision;
                    break;

                case CI_LOGICAL_SEGMENT + CI_LOGICAL_SEG_INSTANCE + CI_LOGICAL_SEG_8_BIT:
                    /*
                    ** 8 bit instance segment.
                    */
                    pConnRecord->iInstance = *( (UINT8*)( pbPath + 1 ) );
                    iSegSize = 1;
                    break;

                case CI_LOGICAL_SEGMENT + CI_LOGICAL_SEG_INSTANCE + CI_LOGICAL_SEG_16_BIT:
                    /*
                    ** 16 bit instance segment.
                    */
                    pConnRecord->iInstance = UC_iTOiLe( *( (UINT16 *)( pbPath + 2 ) ) );
                    iSegSize = 2;
                    break;

                default:
                    /*
                    ** Unknown segment. Force a bail out with an error.
                    */
                    pConnRecord->bGenStatus = CI_GRC_FAILURE;
                    pConnRecord->iObjStatus = CM_ERC_BAD_SEGMENT;
                    iSegSize = iSize;
                    break;
            }
        }
        /*
        ** Bump the parsing pointer and remaining size counter.
        */
        pbPath += iSegSize << 1;
        iSize  -= iSegSize;
    }
    /*
    ** Done parsing. The remaining size should be 0. Complain if it isn't.
    */
    if( iSize < 0 )
    {
        *piObjStatus = CM_ERC_BAD_SEGMENT;
        return( CI_GRC_FAILURE );
    }
    return( CI_GRC_SUCCESS );
}

/*---------------------------------------------------------------------------
** cm_GetMacFromPath()
**---------------------------------------------------------------------------
*/
BOOL8   cm_GetMacFromPath( UINT8 *pbPath, UINT16 *piSegSize, UINT16 *piPort, UINT32 *plMacId, UINT16 *piObjStatus )
{
    UINT8   *pbAddressSeg;
    UINT8   bAddressSize;
    UINT8   *pbMacBuff;

    *piObjStatus = 0;
    /*
    ** Get the port number, and test for valid port number.
    */
    if( ( *piPort = ( UINT16 )( *pbPath & CI_PATH_SEG_PORT_MASK ) ) > CD_LAST_PORT )
    {
        *piObjStatus = CM_ERC_BAD_PORT;
        return( FALSE );
    }
    /*
    ** Check port and addressing used
    */
    switch( CD_p[ *piPort ].iPortType )
    {
        case CD_ETHERNET_TYPE:
            if( !( *pbPath & CI_PATH_SEG_N_BIT ) )
            {
                *piObjStatus = CM_ERC_BAD_PORT;
                return( FALSE );
            }
            bAddressSize    = *( pbPath + 1 );
            pbAddressSeg    = pbPath + 2;
            *piSegSize      = 2 + bAddressSize;
            if( bAddressSize & 0x01 )
            {
                *piSegSize = *piSegSize + 1;
            }
            break;

        case CD_PC21BUS_TYPE:
        case CD_CONTROLNET_TYPE:
        case CD_SERIAL_USB_TYPE:
        case CD_SERIAL_232_TYPE:
        case CD_DEVICENET_TYPE:
            if( *pbPath & CI_PATH_SEG_N_BIT )
            {
                *piObjStatus = CM_ERC_BAD_PORT;
                return( FALSE );
            }
            bAddressSize = 1;
            pbAddressSeg = pbPath + 1;
            *piSegSize = 2;
            break;

        default:
            *piObjStatus = CM_ERC_BAD_PORT;
            return( FALSE );
    }
    if( bAddressSize == 1 )
    {
        *plMacId = (UINT32)( *pbAddressSeg );
    }
    else
    {
        if( ( pbMacBuff = GS_Malloc( bAddressSize + 1 ) ) == NULL )
        {
            *piObjStatus = CM_ERC_NO_CM_RESOURCES;
            return( FALSE );
        }
        UC_CopyMem( pbMacBuff, pbAddressSeg, (UINT16)bAddressSize );
        *( pbMacBuff + bAddressSize ) = 0x00;
        if( CD_ConvFlexAddress( plMacId, *piPort, (INT8 *)pbMacBuff ) == NA_SUCCESS )
        {
            GS_Free( pbMacBuff );
        }
        else
        {
            GS_Free( pbMacBuff );
            *piObjStatus = CM_ERC_BAD_LINK_ADDRESS;
            return( FALSE );
        }
    }
    return( TRUE );
}

/*---------------------------------------------------------------------------
** cm_ParseNetworkPath()
**---------------------------------------------------------------------------
*/
BOOL8   cm_ParseNetworkPath( UINT8 *pbPath, UINT8 *pbPathSizeWord, BOOL8 *pfBridge, UINT16 *piObjStatus )
{
    UINT16  iPort;
    UINT16  iSegSize;
    UINT32  lDestMac;
    UINT16  iPathSizeByte;

    iSegSize = 0;
    iPathSizeByte = ( UINT16 )( *pbPathSizeWord ) << 1;
    while( 1 )
    {
        if( iPathSizeByte == 0 )
        {
            *pfBridge = FALSE;
            break;
        }
        if( ( *pbPath & CI_SEGMENT_TYPE_MASK ) != CI_PATH_SEGMENT )
        {
            *pfBridge = FALSE;
            break;
        }
        if( !cm_GetMacFromPath( pbPath, &iSegSize, &iPort, &lDestMac, piObjStatus ) )
        {
            return( FALSE );
        }
        if( CD_p[ iPort ].lMacId != lDestMac )
        {
            *pfBridge = TRUE;
            break;
        }
        if( iPathSizeByte < iSegSize )
        {
            *piObjStatus = CM_ERC_BAD_LINK_ADDRESS;
            return( FALSE );
        }
        iPathSizeByte -= iSegSize;
        UC_CopyMem( pbPath, pbPath + iSegSize, iPathSizeByte );
    }
    *pbPathSizeWord = ( UINT8 )( iPathSizeByte >> 1 );
    return( TRUE );
}

/*---------------------------------------------------------------------------
** cm_ParseNetworkCPUPath()
**---------------------------------------------------------------------------
*/
#ifdef ENABLE_SAMSUNG_SPEC
UINT8 *cm_ParseNetworkCPUPath( UINT8 *pbPath )
{
    UINT8   *pbRetPath;
    UINT16  iPort;
    UINT16  iSegSize;
    UINT32  lDestMac;
    UINT16  iObjStatus;

    pbRetPath = NULL;
    if( cm_GetMacFromPath( pbPath, &iSegSize, &iPort, &lDestMac, &iObjStatus ) == TRUE )
    {
        if( ( CD_p[ iPort ].iPortType == CD_PC21BUS_TYPE ) && ( lDestMac == 0UL ) )
        {
            pbPath += iSegSize;
            if( ( *pbPath & CI_SEGMENT_TYPE_MASK ) != CI_PATH_SEGMENT )
            {
                pbRetPath = pbPath;
            }
        }
    }
    return( pbRetPath );
}
#endif

/*---------------------------------------------------------------------------
** cm_ProcessFwdOpen()
**---------------------------------------------------------------------------
*/
void    cm_ProcessFwdOpen( CD_PacketTrrblType *pTrrbl, BOOL8 fTReq )
{
    CB_ComBufType           *pComBuf;
    CM_ConnectionRecordType *pConnRecord;
    CM_ConnectionRecordType *pDupRecord;
    CM_LeFwdOpenType        *pLeFwdOpen;
    CI_IoiType              *pIOI;
    UINT32                  LeDeviceSn;
    BOOL8                   fBridge;
    UINT8                   bTrpClass;
    UINT8                   *pbPath;
    UINT8                   bStatus;
    UINT16                  iObjStatus;
    UINT8                   bConnPathSize;
    UINT16                  iOTConnParams;
    UINT16                  iTOConnParams;
    UINT16                  iIoiSize;

    pComBuf = pTrrbl->pComBuf;
    pIOI    = CB_GetDataPtrComBuf( pComBuf );
    if( pIOI->bIoiSize != 0 )
    {
        CB_ClearComBuf( pComBuf );
        CI_PrependReplyHeader( pComBuf, CM_SC_FWD_OPEN, CI_GRC_BAD_PATH );
        GS_ReturnTrrblCombuf( pTrrbl );
        return;
    }
    iIoiSize = CI_IoiSize( pIOI );
    CB_ShrinkComBuf( pComBuf, iIoiSize );
    if( CB_GetDataSizeComBuf( pComBuf ) < sizeof( CM_LeFwdOpenType ) )
    {
        CB_ClearComBuf( pComBuf );
        CI_PrependReplyHeader( pComBuf, CM_SC_FWD_OPEN, CI_GRC_CONFIG_TOO_SMALL );
        GS_ReturnTrrblCombuf( pTrrbl );
        return;
    }
    pLeFwdOpen = (CM_LeFwdOpenType *)CB_GetDataPtrComBuf( pComBuf );
    if( ( (UINT16)pLeFwdOpen->bConnPathSize << 1 ) < ( CB_GetDataSizeComBuf( pComBuf ) - sizeof( CM_LeFwdOpenType ) ) )
    {
        CB_ClearComBuf( pComBuf );
        CI_PrependReplyHeader( pComBuf, CM_SC_FWD_OPEN, CI_GRC_CONFIG_TOO_BIG );
        GS_ReturnTrrblCombuf( pTrrbl );
        return;
    }
    if( ( (UINT16)pLeFwdOpen->bConnPathSize << 1 ) > ( CB_GetDataSizeComBuf( pComBuf ) - sizeof( CM_LeFwdOpenType ) ) )
    {
        CB_ClearComBuf( pComBuf );
        CI_PrependReplyHeader( pComBuf, CM_SC_FWD_OPEN, CI_GRC_CONFIG_TOO_SMALL );
        GS_ReturnTrrblCombuf( pTrrbl );
        return;
    }
    LeDeviceSn      = UC_bTOlLong( &pLeFwdOpen->lLeODeviceSn[ 0 ] );

    pbPath          = (UINT8 *)( (UINT32)CB_GetDataPtrComBuf( pComBuf ) + sizeof( CM_LeFwdOpenType ) );
    bConnPathSize   = pLeFwdOpen->bConnPathSize;
#ifdef  CD_GN_OBJECTS
    if( fTReq )
    {
        if( cm_s.sCurrentRec.iRecordId != 0 )
        {
            if( cm_ForwardReqRegistCheck( pTrrbl, FALSE ) )
            {
                if( cm_ForwardReqRegistSet( CM_FWD_CODE_OPEN, (GS_TrrblType *)pTrrbl ) )
                {
                    CB_ExpandComBuf( pComBuf, iIoiSize );
                    return;
                }
            }
            cm_BuildFwdErrorReply( pComBuf,
                                   pLeFwdOpen->iLeOConnectionSn,
                                   pLeFwdOpen->iLeOVendorId,
                                   LeDeviceSn,
                                   CM_SC_FWD_OPEN, CI_GRC_FAILURE, CM_ERC_NO_BUFFER, bConnPathSize );
            GS_ReturnTrrblCombuf( pTrrbl );
            return;
        }
    }
#endif
    if( !cm_ParseNetworkPath( pbPath, &pLeFwdOpen->bConnPathSize, &fBridge, &iObjStatus ) )
    {
        cm_BuildFwdErrorReply( pComBuf,
                               pLeFwdOpen->iLeOConnectionSn,
                               pLeFwdOpen->iLeOVendorId,
                               LeDeviceSn,
                               CM_SC_FWD_OPEN, CI_GRC_FAILURE, iObjStatus, bConnPathSize );
        GS_ReturnTrrblCombuf( pTrrbl );
        return;
    }
    bTrpClass = pLeFwdOpen->bClassTrigger & CM_TCT_CLASS_MASK;
#ifdef CD_USE_CLASS_0
    if( ( bTrpClass == CM_TCT_CLASS_0 ) && ( !( cm_s.bAllowClass1 & CM_ALLOW_TARGET ) || ( !cm_s.fC1ExtTargetEnable ) ) )
    {
        cm_BuildFwdErrorReply( pComBuf,
                               pLeFwdOpen->iLeOConnectionSn,
                               pLeFwdOpen->iLeOVendorId,
                               LeDeviceSn,
                               CM_SC_FWD_OPEN, CI_GRC_FAILURE, CM_ERC_CONN_UNCONFIGURED, bConnPathSize );
        GS_ReturnTrrblCombuf( pTrrbl );
        return;
    }
#endif
#ifdef CD_USE_CLASS_1
    if( ( bTrpClass == CM_TCT_CLASS_1 ) && ( !( cm_s.bAllowClass1 & CM_ALLOW_TARGET ) || ( !cm_s.fC1ExtTargetEnable ) ) )
    {
        cm_BuildFwdErrorReply( pComBuf,
                               pLeFwdOpen->iLeOConnectionSn,
                               pLeFwdOpen->iLeOVendorId,
                               LeDeviceSn,
                               CM_SC_FWD_OPEN, CI_GRC_FAILURE, CM_ERC_CONN_UNCONFIGURED, bConnPathSize );
        GS_ReturnTrrblCombuf( pTrrbl );
        return;
    }
#endif
    if( fBridge )
    {
        switch( bTrpClass )
        {
#if defined ( CD_USE_CLASS_0 ) && defined ( CD_C0_BRIDGE )
            case CM_TCT_CLASS_0:
#endif
#ifdef CD_USE_CLASS_1
#if defined ( CD_C1_BRIDGE ) || defined ( ENABLE_SAMSUNG_SPEC )
            case CM_TCT_CLASS_1:
#ifdef ENABLE_SAMSUNG_SPEC
                if( ( pbPath = cm_ParseNetworkCPUPath( pbPath ) ) != NULL )
                {
                    fBridge = FALSE;
                    pLeFwdOpen->bConnPathSize -= 1;
                }
                else
                {
                    cm_BuildFwdErrorReply( pComBuf,
                                           pLeFwdOpen->iLeOConnectionSn,
                                           pLeFwdOpen->iLeOVendorId,
                                           LeDeviceSn,
                                           CM_SC_FWD_OPEN, CI_GRC_FAILURE, CM_ERC_BAD_TRANSPORT, bConnPathSize );
                    GS_ReturnTrrblCombuf( pTrrbl );
                    return;
                }
                break;
#endif
#endif
#endif
            case CM_TCT_CLASS_3:
            case CM_TCT_CLASS_4:
            case CM_TCT_CLASS_5:
            case CM_TCT_CLASS_6:
                break;
            default:
                cm_BuildFwdErrorReply( pComBuf,
                                       pLeFwdOpen->iLeOConnectionSn,
                                       pLeFwdOpen->iLeOVendorId,
                                       LeDeviceSn,
                                       CM_SC_FWD_OPEN, CI_GRC_FAILURE, CM_ERC_BAD_TRANSPORT, bConnPathSize );
                GS_ReturnTrrblCombuf( pTrrbl );
                return;
        }
    }
    else
    {
        switch( bTrpClass )
        {
#if defined ( CD_USE_CLASS_0 ) && defined ( CD_C0_ENDPOINT )
            case CM_TCT_CLASS_0:
#endif
#if defined ( CD_USE_CLASS_1 ) && defined ( CD_C1_ENDPOINT )
            case CM_TCT_CLASS_1:
#endif
            case CM_TCT_CLASS_3:
                break;
            default:
                cm_BuildFwdErrorReply( pComBuf,
                                       pLeFwdOpen->iLeOConnectionSn,
                                       pLeFwdOpen->iLeOVendorId,
                                       LeDeviceSn,
                                       CM_SC_FWD_OPEN, CI_GRC_FAILURE, CM_ERC_BAD_TRANSPORT, bConnPathSize );
                GS_ReturnTrrblCombuf( pTrrbl );
                return;
        }
    }
    iOTConnParams = UC_iTOiLe( pLeFwdOpen->iLeOTConnParams );
    if( ( ( iOTConnParams & CM_CP_TYPE_MASK ) != CM_CP_TYPE_MULTICAST ) && ( ( iOTConnParams & CM_CP_TYPE_MASK ) != CM_CP_TYPE_POINT ) )
    {
        cm_BuildFwdErrorReply( pComBuf,
                               pLeFwdOpen->iLeOConnectionSn,
                               pLeFwdOpen->iLeOVendorId,
                               LeDeviceSn,
                               CM_SC_FWD_OPEN, CI_GRC_FAILURE, CM_ERC_BAD_CONN_TYPE, bConnPathSize );
        GS_ReturnTrrblCombuf( pTrrbl );
        return;
    }
    iTOConnParams = UC_iTOiLe( pLeFwdOpen->iLeTOConnParams );
    if( ( ( iTOConnParams & CM_CP_TYPE_MASK ) != CM_CP_TYPE_MULTICAST ) && ( ( iTOConnParams & CM_CP_TYPE_MASK ) != CM_CP_TYPE_POINT ) )
    {
        cm_BuildFwdErrorReply( pComBuf,
                               pLeFwdOpen->iLeOConnectionSn,
                               pLeFwdOpen->iLeOVendorId,
                               LeDeviceSn,
                               CM_SC_FWD_OPEN, CI_GRC_FAILURE, CM_ERC_BAD_CONN_TYPE, bConnPathSize );
        GS_ReturnTrrblCombuf( pTrrbl );
        return;
    }
    if( ( pConnRecord = cm_FindConnectionVendor( pTrrbl->iPort, UC_iTOiLe( pLeFwdOpen->iLeOVendorId ), UC_lTOlLe( LeDeviceSn ), UC_iTOiLe( pLeFwdOpen->iLeOConnectionSn ) ) ) != NULL )
    {
        if( fBridge )
        {
            if( ( bTrpClass == CM_TCT_CLASS_0 ) || ( bTrpClass == CM_TCT_CLASS_1 ) )
            {
                cm_BuildFwdErrorReply( pComBuf,
                                       pLeFwdOpen->iLeOConnectionSn,
                                       pLeFwdOpen->iLeOVendorId,
                                       LeDeviceSn,
                                       CM_SC_FWD_OPEN, CI_GRC_FAILURE, CM_ERC_ALREADY_ESTABLISHED, bConnPathSize );
                GS_ReturnTrrblCombuf( pTrrbl );
                return;
            }
        }
        cm_BuildFwdErrorReply( pComBuf,
                               pLeFwdOpen->iLeOConnectionSn,
                               pLeFwdOpen->iLeOVendorId,
                               LeDeviceSn,
                               CM_SC_FWD_OPEN, CI_GRC_FAILURE, CM_ERC_ALREADY_USED, bConnPathSize );
        GS_ReturnTrrblCombuf( pTrrbl );
        return;
    }
    if( ( pConnRecord = cm_MallocConnRec() ) == NULL )
    {
        cm_BuildFwdErrorReply( pComBuf,
                               pLeFwdOpen->iLeOConnectionSn,
                               pLeFwdOpen->iLeOVendorId,
                               LeDeviceSn,
                               CM_SC_FWD_OPEN, CI_GRC_FAILURE, CM_ERC_NO_CM_RESOURCES, bConnPathSize );
        GS_ReturnTrrblCombuf( pTrrbl );
        return;
    }
#ifdef  CM_USE_LARGE_FOPEN
    pConnRecord->fLargeOpen             = FALSE;
#endif
    pConnRecord->iPortId                = pTrrbl->iPort;
    pConnRecord->lMacId                 = pTrrbl->lMacId;
    pConnRecord->pTrrblFO               = pTrrbl;
    pConnRecord->pTrrblFC               = NULL;
    pConnRecord->bOpenPriorityTickTime  = pLeFwdOpen->bOpenPriorityTickTime;
    pConnRecord->bOpenTimeoutTicks      = pLeFwdOpen->bOpenTimeoutTicks;
    pConnRecord->fBridge                = fBridge;
    pConnRecord->xQid                   = GS_NO_QUEUE;
    pConnRecord->bOpenPathSizeWord      = bConnPathSize;

//=====================================================================
// [NSV3 Porting] Forward close: storing FWD open IP
//=====================================================================

	 fwd_OpenIP = pTrrbl->lMacId; // copy Fwd Open IP


    if( ( pTrrbl->iPort == CD_CONTROLNET_PORT ) && ( ( bTrpClass == CM_TCT_CLASS_0 ) || ( bTrpClass == CM_TCT_CLASS_1 ) ) )
    {
        pConnRecord->sOTConnId.T24.iConnNumber  = UC_iTOiLe( pLeFwdOpen->sLeOTConnId.T24.iLeConnNumber );
        pConnRecord->sOTConnId.T24.bMacId       = pLeFwdOpen->sLeOTConnId.T24.bMacId;
        pConnRecord->sTOConnId.T24.iConnNumber  = UC_iTOiLe( pLeFwdOpen->sLeTOConnId.T24.iLeConnNumber );
        pConnRecord->sTOConnId.T24.bMacId       = pLeFwdOpen->sLeTOConnId.T24.bMacId;
    }
    else
    {
        pConnRecord->sOTConnId.lT32             = UC_bTOlSwap( &pLeFwdOpen->sLeOTConnId.aT32[ 0 ] );
        pConnRecord->sTOConnId.lT32             = UC_bTOlSwap( &pLeFwdOpen->sLeTOConnId.aT32[ 0 ] );
    }
    pConnRecord->iOConnectionSn         = UC_iTOiLe( pLeFwdOpen->iLeOConnectionSn );
    pConnRecord->iOVendorId             = UC_iTOiLe( pLeFwdOpen->iLeOVendorId );
    pConnRecord->lODeviceSn             = UC_bTOlSwap( &pLeFwdOpen->lLeODeviceSn[ 0 ] );
    pConnRecord->bTimeoutMult           = pLeFwdOpen->bTimeoutMult;
    pConnRecord->lOTApi                 = UC_bTOlSwap( &pLeFwdOpen->lLeOTRpi[ 0 ] );
    pConnRecord->lTOApi                 = UC_bTOlSwap( &pLeFwdOpen->lLeTORpi[ 0 ] );
    if( ( ( pTrrbl->iPort == CD_ETHERNET_PORT ) || ( pTrrbl->iPort == CD_GENERAL_PORT ) )
        && ( ( bTrpClass == CM_TCT_CLASS_0 ) || ( bTrpClass == CM_TCT_CLASS_1 ) ) )
    {
        pConnRecord->lTxRpi             = pConnRecord->lTOApi;
        pConnRecord->lRxRpi             = pConnRecord->lOTApi;
    }
    pConnRecord->lTimeout               = cm_TimeOutCalculation( pConnRecord->lOTApi, pConnRecord->bTimeoutMult );

    pConnRecord->iOTConnParams          = iOTConnParams;
    pConnRecord->iTOConnParams          = iTOConnParams;

    switch( bTrpClass )
    {
        case CM_TCT_CLASS_0:
            pConnRecord->iRxDataSize        = pConnRecord->iOTConnParams & CM_CP_SIZE_MASK;
            pConnRecord->iTxDataSize        = pConnRecord->iTOConnParams & CM_CP_SIZE_MASK;
            break;

        case CM_TCT_CLASS_1:
        case CM_TCT_CLASS_3:
            pConnRecord->iRxDataSize        = ( UINT16 )( ( pConnRecord->iOTConnParams & CM_CP_SIZE_MASK ) - 2 );
            pConnRecord->iTxDataSize        = ( UINT16 )( ( pConnRecord->iTOConnParams & CM_CP_SIZE_MASK ) - 2 );
            break;
    }
    pConnRecord->bClassTrigger          = pLeFwdOpen->bClassTrigger;
#ifdef CD_SM_OBJECTS
    pConnRecord->bTxRate                = 1;
    pConnRecord->bTxStartNut            = 0;
#endif
#ifdef CD_EN_OBJECTS
    if( pTrrbl->iPort == CD_ETHERNET_PORT )
    {
        pConnRecord->pInboundEce        = pTrrbl->pInboundEce;
        pConnRecord->iEceUniCount       = pTrrbl->iEceUniCount;
    }
#endif
    if( !fBridge )
    {
        if( ( bStatus = cm_ParseIoiPath( pConnRecord, pbPath, (INT16)pLeFwdOpen->bConnPathSize, &iObjStatus ) ) != CI_GRC_SUCCESS )
        {
            cm_FreeConnRec( pConnRecord );
            cm_BuildFwdErrorReply( pComBuf,
                                   pLeFwdOpen->iLeOConnectionSn,
                                   pLeFwdOpen->iLeOVendorId,
                                   LeDeviceSn, CM_SC_FWD_OPEN, bStatus, iObjStatus, bConnPathSize );
            GS_ReturnTrrblCombuf( pTrrbl );
            return;
        }
        if( !CM_ValidateKey( &pConnRecord->sKey, &iObjStatus ) )
        {
            cm_FreeConnRec( pConnRecord );
            cm_BuildFwdErrorReply( pComBuf,
                                   pLeFwdOpen->iLeOConnectionSn,
                                   pLeFwdOpen->iLeOVendorId,
                                   LeDeviceSn, CM_SC_FWD_OPEN, CI_GRC_FAILURE, iObjStatus, bConnPathSize );
            GS_ReturnTrrblCombuf( pTrrbl );
            return;
        }
        CB_ClearComBuf( pComBuf );
    }
#ifdef CD_SM_OBJECTS
    if( !cm_TimeOutValueCheck( pConnRecord->lTOApi, pConnRecord ) )
    {
        cm_FreeConnRec( pConnRecord );
        cm_BuildFwdErrorReply( pComBuf,
                               pLeFwdOpen->iLeOConnectionSn,
                               pLeFwdOpen->iLeOVendorId,
                               LeDeviceSn, CM_SC_FWD_OPEN, CI_GRC_FAILURE, CM_ERC_BAD_RPI, bConnPathSize );
        GS_ReturnTrrblCombuf( pTrrbl );
        return;
    }
#endif
    /*
    ** Fill in the tags in the connection record.
    ** For the tags we pick & use the transport ID, leave them zero.
    ** We fill those in after we get the new transport reply.
    */
    pConnRecord->iRxTransportId = CM_TRAN_ID_UNSTARTED;
    pConnRecord->iTxTransportId = CM_TRAN_ID_UNSTARTED;
    pConnRecord->fTransportSet  = FALSE;

    if( ( bTrpClass == CM_TCT_CLASS_0 ) || ( bTrpClass == CM_TCT_CLASS_1 ) )
    {
        if( ( pConnRecord->iOTConnParams & CM_CP_TYPE_MASK ) == CM_CP_TYPE_MULTICAST )
        {
            /*
            ** Originator to target connection (O-T).
            ** Multicast, they pick the tag.
            */
            if( pConnRecord->iPortId == CD_CONTROLNET_PORT )
            {
                pConnRecord->LeRxTag.BYTE[ 0 ] = pConnRecord->sOTConnId.T24.bMacId;
                pConnRecord->LeRxTag.BYTE[ 1 ] = (UINT8)( pConnRecord->sOTConnId.T24.iConnNumber & 0x00FF );
                pConnRecord->LeRxTag.BYTE[ 2 ] = (UINT8)( ( pConnRecord->sOTConnId.T24.iConnNumber >> 8 ) & 0x00ff );
            }
            else
            {
                pConnRecord->LeRxTag.DWORD = pConnRecord->sOTConnId.lT32;
#ifdef EN_USE_CLASS_1
                pConnRecord->eRxAddressing  = CD_ADM_OTHER;
                if( pConnRecord->iPortId == CD_ETHERNET_PORT )
                {
                    if( ( pTrrbl->iOTPort != 0 ) && ( pTrrbl->lOTAddr != 0 ) )
                    {
                        pConnRecord->iRxSocPort = pTrrbl->iOTPort;
                        pConnRecord->lRxSocAddr = pTrrbl->lOTAddr;
                    }
                    else
                    {
                        cm_FreeConnRec( pConnRecord );
                        cm_BuildFwdErrorReply( pComBuf,
                                               pLeFwdOpen->iLeOConnectionSn,
                                               pLeFwdOpen->iLeOVendorId,
                                               LeDeviceSn, CM_SC_FWD_OPEN, CI_GRC_FAILURE, CM_ERC_UCSEND_PARAM_ERR, bConnPathSize );
                        GS_ReturnTrrblCombuf( pTrrbl );
                        return;
                    }
                }
#endif
            }
        }
        else
        {
#ifdef EN_USE_CLASS_1
            pConnRecord->eRxAddressing  = CD_ADM_SELF_UNICAST;
#endif
        }
        if( ( pConnRecord->iTOConnParams & CM_CP_TYPE_MASK ) == CM_CP_TYPE_POINT )
        {
            /*
            ** Target to originator connection (T-O) Point to point, they pick the tag.
            */
            if( pConnRecord->iPortId == CD_CONTROLNET_PORT )
            {
                pConnRecord->LeTxTag.BYTE[ 0 ] = pConnRecord->sTOConnId.T24.bMacId;
                pConnRecord->LeTxTag.BYTE[ 1 ] = (UINT8)( pConnRecord->sTOConnId.T24.iConnNumber & 0x00FF );
                pConnRecord->LeTxTag.BYTE[ 2 ] = (UINT8)( ( pConnRecord->sTOConnId.T24.iConnNumber >> 8 ) & 0x00ff );
            }
            else
            {
                pConnRecord->LeTxTag.DWORD = pConnRecord->sTOConnId.lT32;
#ifdef EN_USE_CLASS_1
                pConnRecord->eTxAddressing  = CD_ADM_OTHER;
                pConnRecord->iTxSocPort     = pTrrbl->iTOPort;
                pConnRecord->lTxSocAddr     = pTrrbl->lTOAddr;
#endif
            }
        }
        else
        {
#ifdef EN_USE_CLASS_1
            pConnRecord->eTxAddressing  = CD_ADM_SELF_MULTICAST;
#endif
        }
    }
    if( !fBridge )
    {
        if( ( bTrpClass == CM_TCT_CLASS_0 ) || ( bTrpClass == CM_TCT_CLASS_1 ) )
        {
            if( ( pDupRecord = cm_FindDuplicateConnection( pConnRecord ) ) != NULL )
            {
                cm_CloseReqRegist( pDupRecord->iRecordId );
                cm_FreeConnRec( pConnRecord );
                cm_BuildFwdErrorReply( pComBuf,
                                       pLeFwdOpen->iLeOConnectionSn,
                                       pLeFwdOpen->iLeOVendorId,
                                       LeDeviceSn, CM_SC_FWD_OPEN, CI_GRC_FAILURE, CM_ERC_OWNER_CONFLICT, bConnPathSize );
                GS_ReturnTrrblCombuf( pTrrbl );
                return;
            }
        }
#ifdef  CD_GN_OBJECTS
        cm_s.sCurrentRec.iRecordId  = pConnRecord->iRecordId;
        cm_s.sCurrentRec.fForward   = FALSE;
#endif
#if 0
        GS_GetSemaphore( CIP_SID_CM_CONNECTION_RECORD );
        {
#endif
            LQ_PutDoubleLinkQueue( &cm_s.xQueueConnRecords, pConnRecord );
#if 0
        }
        GS_PutSemaphore( CIP_SID_CM_CONNECTION_RECORD );
#endif
        cm_IssueAppOpenClose( pConnRecord );
    }
    else
    {
        cm_ProcessBridgeFwdOpen( pTrrbl, pConnRecord );
    }
}

/*---------------------------------------------------------------------------
** cm_ProcessLargeFwdOpen()
**---------------------------------------------------------------------------
*/
#ifdef  CM_USE_LARGE_FOPEN
void    cm_ProcessLargeFwdOpen( CD_PacketTrrblType *pTrrbl, BOOL8 fTReq )
{
    CB_ComBufType           *pComBuf;
    CM_ConnectionRecordType *pConnRecord;
    CM_ConnectionRecordType *pDupRecord;
    CM_LeLargeFwdOpenType   *pLeFwdOpen;
    CI_IoiType              *pIOI;
    UINT32                  LeDeviceSn;
    BOOL8                   fBridge;
    UINT8                   bTrpClass;
    UINT8                   *pbPath;
    UINT8                   bStatus;
    UINT16                  iObjStatus;
    UINT8                   bConnPathSize;
    UINT32                  lOTConnParams;
    UINT32                  lTOConnParams;
    UINT16                  iIoiSize;
    UINT8                   iAddStatusSize;
    UINT16                  iAddStatus[ 2 ];

    pComBuf = pTrrbl->pComBuf;
    pIOI    = CB_GetDataPtrComBuf( pComBuf );
    if( pIOI->bIoiSize != 0 )
    {
        CB_ClearComBuf( pComBuf );
        CI_PrependReplyHeader( pComBuf, CM_SC_LARGE_FWD_OPEN, CI_GRC_BAD_PATH );
        GS_ReturnTrrblCombuf( pTrrbl );
        return;
    }
    iIoiSize = CI_IoiSize( pIOI );
    CB_ShrinkComBuf( pComBuf, iIoiSize );
    if( CB_GetDataSizeComBuf( pComBuf ) < sizeof( CM_LeLargeFwdOpenType ) )
    {
        CB_ClearComBuf( pComBuf );
        CI_PrependReplyHeader( pComBuf, CM_SC_LARGE_FWD_OPEN, CI_GRC_CONFIG_TOO_SMALL );
        GS_ReturnTrrblCombuf( pTrrbl );
        return;
    }
    pLeFwdOpen = (CM_LeLargeFwdOpenType *)CB_GetDataPtrComBuf( pComBuf );
    if( ( (UINT16)pLeFwdOpen->bConnPathSize << 1 ) < ( CB_GetDataSizeComBuf( pComBuf ) - sizeof( CM_LeLargeFwdOpenType ) ) )
    {
        CB_ClearComBuf( pComBuf );
        CI_PrependReplyHeader( pComBuf, CM_SC_LARGE_FWD_OPEN, CI_GRC_CONFIG_TOO_BIG );
        GS_ReturnTrrblCombuf( pTrrbl );
        return;
    }
    if( ( (UINT16)pLeFwdOpen->bConnPathSize << 1 ) > ( CB_GetDataSizeComBuf( pComBuf ) - sizeof( CM_LeLargeFwdOpenType ) ) )
    {
        CB_ClearComBuf( pComBuf );
        CI_PrependReplyHeader( pComBuf, CM_SC_LARGE_FWD_OPEN, CI_GRC_CONFIG_TOO_SMALL );
        GS_ReturnTrrblCombuf( pTrrbl );
        return;
    }
    LeDeviceSn      = UC_bTOlLong( &pLeFwdOpen->lLeODeviceSn[ 0 ] );
    pbPath          = (UINT8 *)( (UINT32)CB_GetDataPtrComBuf( pComBuf ) + sizeof( CM_LeLargeFwdOpenType ) );
    bConnPathSize   = pLeFwdOpen->bConnPathSize;
#ifdef  CD_GN_OBJECTS
    if( fTReq )
    {
        if( cm_s.sCurrentRec.iRecordId != 0 )
        {
            if( cm_ForwardReqRegistCheck( pTrrbl, FALSE ) )
            {
                if( cm_ForwardReqRegistSet( CM_FWD_CODE_LARGE_OPEN, (GS_TrrblType *)pTrrbl ) )
                {
                    CB_ExpandComBuf( pComBuf, iIoiSize );
                    return;
                }
            }
            cm_BuildFwdErrorReply( pComBuf,
                                   pLeFwdOpen->iLeOConnectionSn,
                                   pLeFwdOpen->iLeOVendorId,
                                   LeDeviceSn,
                                   CM_SC_LARGE_FWD_OPEN, CI_GRC_FAILURE, CM_ERC_NO_BUFFER, bConnPathSize );
            GS_ReturnTrrblCombuf( pTrrbl );
            return;
        }
    }
#endif
    if( !cm_ParseNetworkPath( pbPath, &pLeFwdOpen->bConnPathSize, &fBridge, &iObjStatus ) )
    {
        cm_BuildFwdErrorReply( pComBuf,
                               pLeFwdOpen->iLeOConnectionSn,
                               pLeFwdOpen->iLeOVendorId,
                               LeDeviceSn,
                               CM_SC_LARGE_FWD_OPEN, CI_GRC_FAILURE, iObjStatus, bConnPathSize );
        GS_ReturnTrrblCombuf( pTrrbl );
        return;
    }
    bTrpClass = pLeFwdOpen->bClassTrigger & CM_TCT_CLASS_MASK;
#ifdef CD_USE_CLASS_0
    if( ( bTrpClass == CM_TCT_CLASS_0 ) && ( !( cm_s.bAllowClass1 & CM_ALLOW_TARGET ) || ( !cm_s.fC1ExtTargetEnable ) ) )
    {
        cm_BuildFwdErrorReply( pComBuf,
                               pLeFwdOpen->iLeOConnectionSn,
                               pLeFwdOpen->iLeOVendorId,
                               LeDeviceSn,
                               CM_SC_LARGE_FWD_OPEN, CI_GRC_FAILURE, CM_ERC_CONN_UNCONFIGURED, bConnPathSize );
        GS_ReturnTrrblCombuf( pTrrbl );
        return;
    }
#endif
#ifdef CD_USE_CLASS_1
    if( ( bTrpClass == CM_TCT_CLASS_1 ) && ( !( cm_s.bAllowClass1 & CM_ALLOW_TARGET ) || ( !cm_s.fC1ExtTargetEnable ) ) )
    {
        cm_BuildFwdErrorReply( pComBuf,
                               pLeFwdOpen->iLeOConnectionSn,
                               pLeFwdOpen->iLeOVendorId,
                               LeDeviceSn,
                               CM_SC_LARGE_FWD_OPEN, CI_GRC_FAILURE, CM_ERC_CONN_UNCONFIGURED, bConnPathSize );
        GS_ReturnTrrblCombuf( pTrrbl );
        return;
    }
#endif
    if( fBridge )
    {
#ifdef ENABLE_SAMSUNG_SPEC
        switch( bTrpClass )
        {
#ifdef CD_USE_CLASS_1
            case CM_TCT_CLASS_1:
                if( ( pbPath = cm_ParseNetworkCPUPath( pbPath ) ) != NULL )
                {
                    fBridge = FALSE;
                    pLeFwdOpen->bConnPathSize -= 1;
                }
                else
                {
                    cm_BuildFwdErrorReply( pComBuf,
                                           pLeFwdOpen->iLeOConnectionSn,
                                           pLeFwdOpen->iLeOVendorId,
                                           LeDeviceSn,
                                           CM_SC_LARGE_FWD_OPEN, CI_GRC_FAILURE, CM_ERC_BAD_TRANSPORT, bConnPathSize );
                    GS_ReturnTrrblCombuf( pTrrbl );
                    return;
                }
                break;
#endif
            case CM_TCT_CLASS_3:
                break;
            default:
                cm_BuildFwdErrorReply( pComBuf,
                       pLeFwdOpen->iLeOConnectionSn,
                       pLeFwdOpen->iLeOVendorId,
                       LeDeviceSn,
                       CM_SC_LARGE_FWD_OPEN, CI_GRC_FAILURE, CM_ERC_BAD_TRANSPORT, bConnPathSize );
                GS_ReturnTrrblCombuf( pTrrbl );
                return;
        }
#else
        switch( bTrpClass )
        {
            case CM_TCT_CLASS_3:
                break;
            default:
                cm_BuildFwdErrorReply( pComBuf,
                                       pLeFwdOpen->iLeOConnectionSn,
                                       pLeFwdOpen->iLeOVendorId,
                                       LeDeviceSn,
                                       CM_SC_LARGE_FWD_OPEN, CI_GRC_FAILURE, CM_ERC_BAD_TRANSPORT, bConnPathSize );
                GS_ReturnTrrblCombuf( pTrrbl );
                return;
                break;
        }
#endif
    }
    else
    {
        switch( bTrpClass )
        {
#if defined ( CD_USE_CLASS_0 ) && defined ( CD_C0_ENDPOINT )
            case CM_TCT_CLASS_0:
#endif
#if defined ( CD_USE_CLASS_1 ) && defined ( CD_C1_ENDPOINT )
            case CM_TCT_CLASS_1:
#endif
            case CM_TCT_CLASS_3:
                break;
            default:
                cm_BuildFwdErrorReply( pComBuf,
                                       pLeFwdOpen->iLeOConnectionSn,
                                       pLeFwdOpen->iLeOVendorId,
                                       LeDeviceSn,
                                       CM_SC_LARGE_FWD_OPEN, CI_GRC_FAILURE, CM_ERC_BAD_TRANSPORT, bConnPathSize );
                GS_ReturnTrrblCombuf( pTrrbl );
                return;
        }
    }
    lOTConnParams = UC_bTOlSwap( &pLeFwdOpen->lLeOTConnParams[ 0 ] );
    if( ( ( lOTConnParams & CM_CP_LE_TYPE_MASK ) != CM_CP_LE_TYPE_MULTICAST ) && ( ( lOTConnParams & CM_CP_LE_TYPE_MASK ) != CM_CP_LE_TYPE_POINT ) )
    {
        cm_BuildFwdErrorReply( pComBuf,
                               pLeFwdOpen->iLeOConnectionSn,
                               pLeFwdOpen->iLeOVendorId,
                               LeDeviceSn,
                               CM_SC_LARGE_FWD_OPEN, CI_GRC_FAILURE, CM_ERC_BAD_CONN_TYPE, bConnPathSize );
        GS_ReturnTrrblCombuf( pTrrbl );
        return;
    }
    lTOConnParams = UC_bTOlSwap( &pLeFwdOpen->lLeTOConnParams[ 0 ] );
    if( ( ( lTOConnParams & CM_CP_LE_TYPE_MASK ) != CM_CP_LE_TYPE_MULTICAST ) && ( ( lTOConnParams & CM_CP_LE_TYPE_MASK ) != CM_CP_LE_TYPE_POINT ) )
    {
        cm_BuildFwdErrorReply( pComBuf,
                               pLeFwdOpen->iLeOConnectionSn,
                               pLeFwdOpen->iLeOVendorId,
                               LeDeviceSn,
                               CM_SC_LARGE_FWD_OPEN, CI_GRC_FAILURE, CM_ERC_BAD_CONN_TYPE, bConnPathSize );
        GS_ReturnTrrblCombuf( pTrrbl );
        return;
    }
    if( ( pConnRecord = cm_FindConnectionVendor( pTrrbl->iPort, UC_iTOiLe( pLeFwdOpen->iLeOVendorId ), UC_lTOlLe( LeDeviceSn ), UC_iTOiLe( pLeFwdOpen->iLeOConnectionSn ) ) ) != NULL )
    {
        if( fBridge )
        {
            if( ( bTrpClass == CM_TCT_CLASS_0 ) || ( bTrpClass == CM_TCT_CLASS_1 ) )
            {
                cm_BuildFwdErrorReply( pComBuf,
                                       pLeFwdOpen->iLeOConnectionSn,
                                       pLeFwdOpen->iLeOVendorId,
                                       LeDeviceSn,
                                       CM_SC_LARGE_FWD_OPEN, CI_GRC_FAILURE, CM_ERC_ALREADY_ESTABLISHED, bConnPathSize );
                GS_ReturnTrrblCombuf( pTrrbl );
                return;
            }
        }
        cm_BuildFwdErrorReply( pComBuf,
                               pLeFwdOpen->iLeOConnectionSn,
                               pLeFwdOpen->iLeOVendorId,
                               LeDeviceSn,
                               CM_SC_LARGE_FWD_OPEN, CI_GRC_FAILURE, CM_ERC_ALREADY_USED, bConnPathSize );
        GS_ReturnTrrblCombuf( pTrrbl );
        return;
    }
    if( ( pConnRecord = cm_MallocConnRec() ) == NULL )
    {
        cm_BuildFwdErrorReply( pComBuf,
                               pLeFwdOpen->iLeOConnectionSn,
                               pLeFwdOpen->iLeOVendorId,
                               LeDeviceSn,
                               CM_SC_LARGE_FWD_OPEN, CI_GRC_FAILURE, CM_ERC_NO_CM_RESOURCES, bConnPathSize );
        GS_ReturnTrrblCombuf( pTrrbl );
        return;
    }
    pConnRecord->fLargeOpen             = TRUE;
    pConnRecord->iPortId                = pTrrbl->iPort;
    pConnRecord->lMacId                 = pTrrbl->lMacId;
    pConnRecord->pTrrblFO               = pTrrbl;
    pConnRecord->pTrrblFC               = NULL;
    pConnRecord->bOpenPriorityTickTime  = pLeFwdOpen->bOpenPriorityTickTime;
    pConnRecord->bOpenTimeoutTicks      = pLeFwdOpen->bOpenTimeoutTicks;
    pConnRecord->fBridge                = fBridge;
    pConnRecord->xQid                   = GS_NO_QUEUE;
    pConnRecord->bOpenPathSizeWord      = bConnPathSize;
    if( ( pTrrbl->iPort == CD_CONTROLNET_PORT ) && ( ( bTrpClass == CM_TCT_CLASS_0 ) || ( bTrpClass == CM_TCT_CLASS_1 ) ) )
    {
        pConnRecord->sOTConnId.T24.iConnNumber  = UC_iTOiLe( pLeFwdOpen->sLeOTConnId.T24.iLeConnNumber );
        pConnRecord->sOTConnId.T24.bMacId       = pLeFwdOpen->sLeOTConnId.T24.bMacId;
        pConnRecord->sTOConnId.T24.iConnNumber  = UC_iTOiLe( pLeFwdOpen->sLeTOConnId.T24.iLeConnNumber );
        pConnRecord->sTOConnId.T24.bMacId       = pLeFwdOpen->sLeTOConnId.T24.bMacId;
    }
    else
    {
        pConnRecord->sOTConnId.lT32             = UC_bTOlSwap( &pLeFwdOpen->sLeOTConnId.aT32[ 0 ] );
        pConnRecord->sTOConnId.lT32             = UC_bTOlSwap( &pLeFwdOpen->sLeTOConnId.aT32[ 0 ] );
    }
    pConnRecord->iOConnectionSn         = UC_iTOiLe( pLeFwdOpen->iLeOConnectionSn );
    pConnRecord->iOVendorId             = UC_iTOiLe( pLeFwdOpen->iLeOVendorId );
    pConnRecord->lODeviceSn             = UC_bTOlSwap( &pLeFwdOpen->lLeODeviceSn[ 0 ] );
    pConnRecord->bTimeoutMult           = pLeFwdOpen->bTimeoutMult;
    pConnRecord->lOTApi                 = UC_bTOlSwap( &pLeFwdOpen->lLeOTRpi[ 0 ] );
    pConnRecord->lTOApi                 = UC_bTOlSwap( &pLeFwdOpen->lLeTORpi[ 0 ] );
    if( ( ( pTrrbl->iPort == CD_ETHERNET_PORT ) || ( pTrrbl->iPort == CD_GENERAL_PORT ) )
        && ( ( bTrpClass == CM_TCT_CLASS_0 ) || ( bTrpClass == CM_TCT_CLASS_1 ) ) )
    {
        pConnRecord->lTxRpi             = pConnRecord->lTOApi;
        pConnRecord->lRxRpi             = pConnRecord->lOTApi;
    }
    pConnRecord->lTimeout               = cm_TimeOutCalculation( pConnRecord->lOTApi, pConnRecord->bTimeoutMult );

    pConnRecord->iOTConnParams          = ( UINT16 )( lOTConnParams >> 16 );
    pConnRecord->iTOConnParams          = ( UINT16 )( lTOConnParams >> 16 );

    switch( bTrpClass )
    {
        case CM_TCT_CLASS_0:
            pConnRecord->iRxDataSize        = ( UINT16 )( lOTConnParams & CM_CP_LE_SIZE_MASK );
            pConnRecord->iTxDataSize        = ( UINT16 )( lTOConnParams & CM_CP_LE_SIZE_MASK );
            break;

        case CM_TCT_CLASS_1:
            pConnRecord->iRxDataSize        = ( UINT16 )( ( lOTConnParams & CM_CP_LE_SIZE_MASK ) - 2 );
            pConnRecord->iTxDataSize        = ( UINT16 )( ( lTOConnParams & CM_CP_LE_SIZE_MASK ) - 2 );
            break;

        case CM_TCT_CLASS_3:
            if( ( ( lOTConnParams & CM_CP_LE_SIZE_MASK ) > CD_p[ pTrrbl->iPort ].iPortSize ) ||
                ( ( lTOConnParams & CM_CP_LE_SIZE_MASK ) > CD_p[ pTrrbl->iPort ].iPortSize ) )
            {
                iAddStatusSize  = ( sizeof( UINT16 ) * 2 ) >> 1;
                iAddStatus[ 0 ] = CM_ERC_BAD_CONN_SIZE;
                iAddStatus[ 1 ] = CD_p[ pTrrbl->iPort ].iPortSize;

                cm_FreeConnRec( pConnRecord );
                cm_BuildFwdErrorReplyAdd( pComBuf,
                                          pLeFwdOpen->iLeOConnectionSn,
                                          pLeFwdOpen->iLeOVendorId,
                                          LeDeviceSn,
                                          CM_SC_LARGE_FWD_OPEN, CI_GRC_FAILURE, iAddStatusSize, &iAddStatus[ 0 ], bConnPathSize );
                GS_ReturnTrrblCombuf( pTrrbl );
                return;
            }
            pConnRecord->iRxDataSize        = ( UINT16 )( ( lOTConnParams & CM_CP_LE_SIZE_MASK ) - 2 );
            pConnRecord->iTxDataSize        = ( UINT16 )( ( lTOConnParams & CM_CP_LE_SIZE_MASK ) - 2 );
            break;
    }
    pConnRecord->bClassTrigger          = pLeFwdOpen->bClassTrigger;
#ifdef CD_SM_OBJECTS
    pConnRecord->bTxRate                = 1;
    pConnRecord->bTxStartNut            = 0;
#endif
#ifdef CD_EN_OBJECTS
    if( pTrrbl->iPort == CD_ETHERNET_PORT )
    {
        pConnRecord->pInboundEce        = pTrrbl->pInboundEce;
        pConnRecord->iEceUniCount       = pTrrbl->iEceUniCount;
    }
#endif
    if( !fBridge )
    {
        if( ( bStatus = cm_ParseIoiPath( pConnRecord, pbPath, (INT16)pLeFwdOpen->bConnPathSize, &iObjStatus ) ) != CI_GRC_SUCCESS )
        {
            cm_FreeConnRec( pConnRecord );
            cm_BuildFwdErrorReply( pComBuf,
                                       pLeFwdOpen->iLeOConnectionSn,
                                       pLeFwdOpen->iLeOVendorId,
                                       LeDeviceSn, CM_SC_LARGE_FWD_OPEN, bStatus, iObjStatus, bConnPathSize );
            GS_ReturnTrrblCombuf( pTrrbl );
            return;
        }
        if( !CM_ValidateKey( &pConnRecord->sKey, &iObjStatus ) )
        {
            cm_FreeConnRec( pConnRecord );
            cm_BuildFwdErrorReply( pComBuf,
                                   pLeFwdOpen->iLeOConnectionSn,
                                   pLeFwdOpen->iLeOVendorId,
                                   LeDeviceSn, CM_SC_LARGE_FWD_OPEN, CI_GRC_FAILURE, iObjStatus, bConnPathSize );
            GS_ReturnTrrblCombuf( pTrrbl );
            return;
        }
        CB_ClearComBuf( pComBuf );
    }
#ifdef CD_SM_OBJECTS
    if( !cm_TimeOutValueCheck( pConnRecord->lTOApi, pConnRecord ) )
    {
        cm_FreeConnRec( pConnRecord );
        cm_BuildFwdErrorReply( pComBuf,
                               pLeFwdOpen->iLeOConnectionSn,
                               pLeFwdOpen->iLeOVendorId,
                               LeDeviceSn, CM_SC_LARGE_FWD_OPEN, CI_GRC_FAILURE, CM_ERC_BAD_RPI, bConnPathSize );
        GS_ReturnTrrblCombuf( pTrrbl );
        return;
    }
#endif
    /*
    ** Fill in the tags in the connection record.
    ** For the tags we pick & use the transport ID, leave them zero.
    ** We fill those in after we get the new transport reply.
    */
    pConnRecord->iRxTransportId = CM_TRAN_ID_UNSTARTED;
    pConnRecord->iTxTransportId = CM_TRAN_ID_UNSTARTED;
    pConnRecord->fTransportSet  = FALSE;

    if( ( bTrpClass == CM_TCT_CLASS_0 ) || ( bTrpClass == CM_TCT_CLASS_1 ) )
    {
        if( ( lOTConnParams & CM_CP_LE_TYPE_MASK ) == CM_CP_LE_TYPE_MULTICAST )
        {
            /*
            ** Originator to target connection (O-T).
            ** Multicast, they pick the tag.
            */
            if( pConnRecord->iPortId == CD_CONTROLNET_PORT )
            {
                pConnRecord->LeRxTag.BYTE[ 0 ] = pConnRecord->sOTConnId.T24.bMacId;
                pConnRecord->LeRxTag.BYTE[ 1 ] = (UINT8)( pConnRecord->sOTConnId.T24.iConnNumber & 0x00FF );
                pConnRecord->LeRxTag.BYTE[ 2 ] = (UINT8)( ( pConnRecord->sOTConnId.T24.iConnNumber >> 8 ) & 0x00ff );
            }
            else
            {
                pConnRecord->LeRxTag.DWORD = pConnRecord->sOTConnId.lT32;
#ifdef EN_USE_CLASS_1
                pConnRecord->eRxAddressing  = CD_ADM_OTHER;
                if( ( pTrrbl->iOTPort != 0 ) && ( pTrrbl->lOTAddr != 0 ) )
                {
                    pConnRecord->iRxSocPort     = pTrrbl->iOTPort;
                    pConnRecord->lRxSocAddr     = pTrrbl->lOTAddr;
                }
                else
                {
                    cm_FreeConnRec( pConnRecord );
                    cm_BuildFwdErrorReply( pComBuf,
                                           pLeFwdOpen->iLeOConnectionSn,
                                           pLeFwdOpen->iLeOVendorId,
                                           LeDeviceSn, CM_SC_LARGE_FWD_OPEN, CI_GRC_FAILURE, CM_ERC_UCSEND_PARAM_ERR, bConnPathSize );
                    GS_ReturnTrrblCombuf( pTrrbl );
                    return;
                }
#endif
            }
        }
        else
        {
#ifdef EN_USE_CLASS_1
            pConnRecord->eRxAddressing  = CD_ADM_SELF_UNICAST;
#endif
        }
        if( ( lTOConnParams & CM_CP_LE_TYPE_MASK ) == CM_CP_LE_TYPE_POINT )
        {
            /*
            ** Target to originator connection (T-O) Point to point, they pick the tag.
            */
            if( pConnRecord->iPortId == CD_CONTROLNET_PORT )
            {
                pConnRecord->LeTxTag.BYTE[ 0 ] = pConnRecord->sTOConnId.T24.bMacId;
                pConnRecord->LeTxTag.BYTE[ 1 ] = (UINT8)( pConnRecord->sTOConnId.T24.iConnNumber & 0x00FF );
                pConnRecord->LeTxTag.BYTE[ 2 ] = (UINT8)( ( pConnRecord->sTOConnId.T24.iConnNumber >> 8 ) & 0x00ff );
            }
            else
            {
                pConnRecord->LeTxTag.DWORD = pConnRecord->sTOConnId.lT32;
#ifdef EN_USE_CLASS_1
                pConnRecord->eTxAddressing  = CD_ADM_OTHER;
                pConnRecord->iTxSocPort     = pTrrbl->iTOPort;
                pConnRecord->lTxSocAddr     = pTrrbl->lTOAddr;
#endif
            }
        }
        else
        {
#ifdef EN_USE_CLASS_1
            pConnRecord->eTxAddressing  = CD_ADM_SELF_MULTICAST;
#endif
        }
    }
    if( !fBridge )
    {
        if( ( bTrpClass == CM_TCT_CLASS_0 ) || ( bTrpClass == CM_TCT_CLASS_1 ) )
        {
            if( ( pDupRecord = cm_FindDuplicateConnection( pConnRecord ) ) != NULL )
            {
                cm_CloseReqRegist( pDupRecord->iRecordId );
                cm_FreeConnRec( pConnRecord );
                cm_BuildFwdErrorReply( pComBuf,
                                       pLeFwdOpen->iLeOConnectionSn,
                                       pLeFwdOpen->iLeOVendorId,
                                       LeDeviceSn, CM_SC_LARGE_FWD_OPEN, CI_GRC_FAILURE, CM_ERC_OWNER_CONFLICT, bConnPathSize );
                GS_ReturnTrrblCombuf( pTrrbl );
                return;
            }
        }
#ifdef  CD_GN_OBJECTS
        cm_s.sCurrentRec.iRecordId  = pConnRecord->iRecordId;
        cm_s.sCurrentRec.fForward   = FALSE;
#endif
#if 0
        GS_GetSemaphore( CIP_SID_CM_CONNECTION_RECORD );
        {
#endif
            LQ_PutDoubleLinkQueue( &cm_s.xQueueConnRecords, pConnRecord );
#if 0
        }
        GS_PutSemaphore( CIP_SID_CM_CONNECTION_RECORD );
#endif
        cm_IssueAppOpenClose( pConnRecord );
    }
    else
    {
        cm_ProcessBridgeLargeFwdOpen( pTrrbl, pConnRecord );
    }
}
#endif

/*---------------------------------------------------------------------------
** cm_ProcessFwdClose()
**---------------------------------------------------------------------------
*/
void    cm_ProcessFwdClose( CD_PacketTrrblType *pTrrbl, BOOL8 fTReq )
{
    CM_ConnectionRecordType *pConnRecord;
    CB_ComBufType           *pComBuf;
    CM_LeFwdCloseType       *pLeFwdClose;
    CI_IoiType              *pIOI;
    UINT32                  LeDeviceSn;
    UINT8                   *pbPath;
    BOOL8                   fBridge;
    UINT16                  iObjStatus;
    UINT8                   bConnPathSize;
    UINT16                  iIoiSize;

    pComBuf = pTrrbl->pComBuf;
    pIOI    = CB_GetDataPtrComBuf( pComBuf );
    if( pIOI->bIoiSize != 0 )
    {
        CB_ClearComBuf( pComBuf );
        CI_PrependReplyHeader( pComBuf, CM_SC_FWD_CLOSE, CI_GRC_BAD_PATH );
        GS_ReturnTrrblCombuf( pTrrbl );
        return;
    }
    iIoiSize = CI_IoiSize( pIOI );
    CB_ShrinkComBuf( pComBuf, iIoiSize );
    if( CB_GetDataSizeComBuf( pComBuf ) < sizeof( CM_LeFwdCloseType ) )
    {
        CB_ClearComBuf( pComBuf );
        CI_PrependReplyHeader( pComBuf, CM_SC_FWD_CLOSE, CI_GRC_CONFIG_TOO_SMALL );
        GS_ReturnTrrblCombuf( pTrrbl );
        return;
    }
    pLeFwdClose     = (CM_LeFwdCloseType *)CB_GetDataPtrComBuf( pComBuf );
    LeDeviceSn      = UC_bTOlLong( &pLeFwdClose->lLeODeviceSn[ 0 ] );
    pbPath          = (UINT8 *)( (UINT32)CB_GetDataPtrComBuf( pComBuf ) + sizeof( CM_LeFwdCloseType ) );
    bConnPathSize   = pLeFwdClose->bClosePathSize;
#ifdef  CD_GN_OBJECTS
    if( fTReq )
    {
        if( cm_s.sCurrentRec.iRecordId != 0 )
        {
            if( cm_ForwardReqRegistCheck( pTrrbl, TRUE ) )
            {
                if( cm_ForwardReqRegistSet( CM_FWD_CODE_CLOSE, (GS_TrrblType *)pTrrbl ) )
                {
                    CB_ExpandComBuf( pComBuf, iIoiSize );
                    return;
                }
            }
            cm_BuildFwdErrorReply( pComBuf,
                                   pLeFwdClose->iLeOConnectionSn,
                                   pLeFwdClose->iLeOVendorId,
                                   LeDeviceSn,
                                   CM_SC_FWD_CLOSE, CI_GRC_FAILURE, CM_ERC_NO_BUFFER, bConnPathSize );
            GS_ReturnTrrblCombuf( pTrrbl );
            return;
        }
    }
#endif
    /*
    ** Look for a matching connection.
    */
 
//===================================================================================
// [NSV3 Porting] Forward close: compared Open Connection IP and Close connection  IP
//===================================================================================

    // if OPened connection IP is not as close connection reply with privilege violation error


   if(fwd_OpenIP != pTrrbl->lMacId){
    	cm_BuildFwdErrorReply( pComBuf,
								   pLeFwdClose->iLeOConnectionSn,
								   pLeFwdClose->iLeOVendorId,
								   LeDeviceSn,
								   CM_SC_FWD_CLOSE, CM_ERC_PRIV_VOIL, NULL , bConnPathSize );
    	            GS_ReturnTrrblCombuf( pTrrbl );
    	            return;
    }




    if( ( pConnRecord = cm_FindConnectionVendor( pTrrbl->iPort, UC_iTOiLe( pLeFwdClose->iLeOVendorId ), UC_lTOlLe( LeDeviceSn ), UC_iTOiLe( pLeFwdClose->iLeOConnectionSn ) ) ) == NULL )
    {
        if( ( (UINT16)bConnPathSize << 1 ) != ( CB_GetDataSizeComBuf( pComBuf ) - sizeof( CM_LeFwdCloseType ) ) )
        {
            cm_BuildFwdErrorReply( pComBuf,
                                   pLeFwdClose->iLeOConnectionSn,
                                   pLeFwdClose->iLeOVendorId,
                                   LeDeviceSn,
                                   CM_SC_FWD_CLOSE, CI_GRC_FAILURE, CM_ERC_BAD_CLOSE, bConnPathSize );
            GS_ReturnTrrblCombuf( pTrrbl );
            return;
        }
        if( !cm_ParseNetworkPath( pbPath, &pLeFwdClose->bClosePathSize, &fBridge, &iObjStatus ) )
        {
            cm_BuildFwdErrorReply( pComBuf,
                                   pLeFwdClose->iLeOConnectionSn,
                                   pLeFwdClose->iLeOVendorId,
                                   LeDeviceSn,
                                   CM_SC_FWD_CLOSE, CI_GRC_FAILURE, iObjStatus, bConnPathSize );
            GS_ReturnTrrblCombuf( pTrrbl );
            return;
        }
        if( !fBridge )
        {
            cm_BuildFwdErrorReply( pComBuf,
                                   pLeFwdClose->iLeOConnectionSn,
                                   pLeFwdClose->iLeOVendorId,
                                   LeDeviceSn,
                                   CM_SC_FWD_CLOSE, CI_GRC_FAILURE, CM_ERC_BAD_CONNECTION, bConnPathSize );
            GS_ReturnTrrblCombuf( pTrrbl );
            return;
        }
        if( ( pConnRecord = cm_MallocConnRec() ) == NULL )
        {
            cm_BuildFwdErrorReply( pComBuf,
                                   pLeFwdClose->iLeOConnectionSn,
                                   pLeFwdClose->iLeOVendorId,
                                   LeDeviceSn,
                                   CM_SC_FWD_CLOSE, CI_GRC_FAILURE, CM_ERC_NO_CM_RESOURCES, bConnPathSize );
            GS_ReturnTrrblCombuf( pTrrbl );
            return;
        }
        pConnRecord->fClosePasses   = TRUE;
        pConnRecord->fBridge        = fBridge;
        pConnRecord->iPortId        = pTrrbl->iPort;
        pConnRecord->lMacId         = pTrrbl->lMacId;
        pConnRecord->iOConnectionSn = UC_iTOiLe( pLeFwdClose->iLeOConnectionSn );
        pConnRecord->iOVendorId     = UC_iTOiLe( pLeFwdClose->iLeOVendorId );
        pConnRecord->lODeviceSn     = UC_bTOlSwap( &pLeFwdClose->lLeODeviceSn[ 0 ] );
    }
    else
    {
        if( cm_ConnClosingCheck( pConnRecord ) )
        {
            cm_BuildFwdErrorReply( pComBuf,
                                   pLeFwdClose->iLeOConnectionSn,
                                   pLeFwdClose->iLeOVendorId,
                                   LeDeviceSn,
                                   CM_SC_FWD_CLOSE, CI_GRC_FAILURE, CM_ERC_BAD_CONN_POINT, bConnPathSize );
            GS_ReturnTrrblCombuf( pTrrbl );
            return;
        }
        if( pConnRecord->fBridge )
        {
            if( ( (UINT16)bConnPathSize << 1 ) != ( CB_GetDataSizeComBuf( pComBuf ) - sizeof( CM_LeFwdCloseType ) ) )
            {
                cm_BuildFwdErrorReply( pComBuf,
                                       pLeFwdClose->iLeOConnectionSn,
                                       pLeFwdClose->iLeOVendorId,
                                       LeDeviceSn,
                                       CM_SC_FWD_CLOSE, CI_GRC_FAILURE, CM_ERC_BAD_CLOSE, bConnPathSize );
                GS_ReturnTrrblCombuf( pTrrbl );
                return;
            }
            if( !cm_ParseNetworkPath( pbPath, &pLeFwdClose->bClosePathSize, &fBridge, &iObjStatus ) )
            {
                cm_BuildFwdErrorReply( pComBuf,
                                       pLeFwdClose->iLeOConnectionSn,
                                       pLeFwdClose->iLeOVendorId,
                                       LeDeviceSn,
                                       CM_SC_FWD_CLOSE, CI_GRC_FAILURE, iObjStatus, bConnPathSize );
                GS_ReturnTrrblCombuf( pTrrbl );
                return;
            }
        }
    }
    pConnRecord->bClosePathSizeWord     = bConnPathSize;
    pConnRecord->bClosePriorityTickTime = pLeFwdClose->bOpenPriorityTickTime;
    pConnRecord->bCloseTimeoutTicks     = pLeFwdClose->bOpenTimeoutTicks;
#ifdef CD_EN_OBJECTS
    if( pConnRecord->fClosePasses )
    {
        if( pTrrbl->iPort == CD_ETHERNET_PORT )
        {
            pConnRecord->pInboundEce    = pTrrbl->pInboundEce;
            pConnRecord->iEceUniCount   = pTrrbl->iEceUniCount;
        }
    }
#endif
    if( !pConnRecord->fBridge )
    {
        CB_ShrinkComBuf( pComBuf, sizeof( CM_LeFwdCloseType ) );
        pConnRecord->pTrrblFC       = pTrrbl;
        pConnRecord->iState         |= CM_PS_CLOSING;
        pConnRecord->eCauseClose    = CM_CLOSE_FORWARD;
#ifdef  CD_GN_OBJECTS
        cm_s.sCurrentRec.iRecordId  = pConnRecord->iRecordId;
        cm_s.sCurrentRec.fForward   = FALSE;
#endif
        cm_ContinueProcessing( pConnRecord );
    }
    else
    {
        cm_ProcessBridgeFwdClose( pTrrbl, pConnRecord );
    }
}

/*---------------------------------------------------------------------------
** cm_ProcessC1CloseReq()
**---------------------------------------------------------------------------
*/
void    cm_ProcessC1CloseReq( void )
{
    cm_CloseReqRecType      *pCloseReqRec;
    CM_ConnectionRecordType *pConnRecord;

#ifdef  CD_GN_OBJECTS
    if( cm_s.sCurrentRec.iRecordId != 0 )
    {
        return;
    }
#endif
    pCloseReqRec = cm_s.psActiveCloseReq;
    while( 1 )
    {
        if( ( pCloseReqRec = pCloseReqRec->pNext ) == cm_s.psActiveCloseReq )
        {
            break;
        }
        else
        {
            if( ( pConnRecord = cm_FindRecordId( pCloseReqRec->iId ) ) == NULL )
            {
                LQ_RemoveDoubleLinkQueue( pCloseReqRec );
                pCloseReqRec->pNext = cm_s.psFreeCloseReq;
                cm_s.psFreeCloseReq = pCloseReqRec;
                pCloseReqRec = cm_s.psActiveCloseReq;
            }
            else
            {
                if( !cm_ConnClosingCheck( pConnRecord ) )
                {
                    LQ_RemoveDoubleLinkQueue( pCloseReqRec );
                    pCloseReqRec->pNext = cm_s.psFreeCloseReq;
                    cm_s.psFreeCloseReq = pCloseReqRec;

                    pConnRecord->bGenStatus = CI_GRC_FAILURE;
                    pConnRecord->iObjStatus = CM_ERC_NO_APP_RESOURCES;
                    if( pConnRecord->iState & CM_PS_ORIGINATOR )
                    {
                        pConnRecord->lSteps |= ( CM_PT_FC_ISSUED | CM_PT_FC_RETURNED );
                    }
                    pConnRecord->eCauseClose = CM_CLOSE_APP_FAILURE;
#ifdef  CD_GN_OBJECTS
                    cm_s.sCurrentRec.iRecordId  = pConnRecord->iRecordId;
                    cm_s.sCurrentRec.fForward   = FALSE;
#endif
                    cm_ContinueProcessing( pConnRecord );
                    return;
                }
                else
                {
                    break;
                }
            }
        }
    }
    if( cm_s.bAllowClass1 != CM_ALLOW_ALL_CONNECTION )
    {
        pConnRecord = cm_s.xQueueConnRecords.pNext;
        while( (void*)( pConnRecord ) != &cm_s.xQueueConnRecords )
        {
            if( ( ( ( pConnRecord->bClassTrigger & CM_TCT_CLASS_MASK ) == CM_TCT_CLASS_0 )
                 || ( ( pConnRecord->bClassTrigger & CM_TCT_CLASS_MASK ) == CM_TCT_CLASS_1 ) ) )
            {
                if( !cm_ConnClosingCheck( pConnRecord ) )
                {
                    /*
                    ** Shut down this connection.
                    */
                    switch( cm_s.bAllowClass1 )
                    {
                        case CM_ALLOW_ORIGINATOR:
                            /* permit only originator connection */
                            if( !( pConnRecord->iState & CM_PS_ORIGINATOR ) )
                            {
                                pConnRecord->bGenStatus     = CI_GRC_FAILURE;
                                pConnRecord->eCauseClose    = CM_CLOSE_APP_REQUEST;
#ifdef  CD_GN_OBJECTS
                                cm_s.sCurrentRec.iRecordId  = pConnRecord->iRecordId;
                                cm_s.sCurrentRec.fForward   = FALSE;
#endif
                                cm_ContinueProcessing( pConnRecord );
                            }
                            break;

                        case CM_ALLOW_TARGET:
                            /* permit only target connection */
                            if( pConnRecord->iState & CM_PS_ORIGINATOR )
                            {
                                pConnRecord->bGenStatus     = CI_GRC_FAILURE;
                                pConnRecord->lSteps         |= ( CM_PT_FC_ISSUED | CM_PT_FC_RETURNED );
                                pConnRecord->eCauseClose    = CM_CLOSE_APP_REQUEST;
#ifdef  CD_GN_OBJECTS
                                cm_s.sCurrentRec.iRecordId  = pConnRecord->iRecordId;
                                cm_s.sCurrentRec.fForward   = FALSE;
#endif
                                cm_ContinueProcessing( pConnRecord );
                            }
                            break;

                        case CM_ALLOW_NO_ONE:
                            /* Not permit all connection */
                            pConnRecord->bGenStatus = CI_GRC_FAILURE;
                            if( pConnRecord->iState & CM_PS_ORIGINATOR )
                            {
                                pConnRecord->lSteps |= ( CM_PT_FC_ISSUED | CM_PT_FC_RETURNED );
                            }
                            pConnRecord->eCauseClose = CM_CLOSE_APP_REQUEST;
#ifdef  CD_GN_OBJECTS
                            cm_s.sCurrentRec.iRecordId  = pConnRecord->iRecordId;
                            cm_s.sCurrentRec.fForward   = FALSE;
#endif
                            cm_ContinueProcessing( pConnRecord );
                            break;

                        default:
                            break;
                    }
#ifdef  CD_GN_OBJECTS
                    if( cm_s.sCurrentRec.iRecordId != 0 )
                    {
                        return;
                    }
#endif
                }
            }
            /*
            ** Next connection in list.
            */
            pConnRecord = pConnRecord->pNext;
        }
    }
}

/*---------------------------------------------------------------------------
** cm_ForwardReprocessing()
**---------------------------------------------------------------------------
*/
#ifdef  CD_GN_OBJECTS
void    cm_ForwardReprocessing( void )
{
    cm_ForwardReqRecType    *pForwardReqRec;
    cm_ForwardReqCode       eReqCode;
    GS_TrrblType            *pTrrbl;

    if( cm_s.sCurrentRec.iRecordId != 0 )
    {
        return;
    }
    pForwardReqRec = cm_s.psActiveForwardReq;
    while( 1 )
    {
        if( ( pForwardReqRec = pForwardReqRec->pNext ) == cm_s.psActiveForwardReq )
        {
            return;
        }
        eReqCode    = pForwardReqRec->eReqCode;
        pTrrbl      = pForwardReqRec->pTrrbl;
        LQ_RemoveDoubleLinkQueue( pForwardReqRec );
        pForwardReqRec->pNext = cm_s.psFreeForwardReq;
        cm_s.psFreeForwardReq = pForwardReqRec;
        pForwardReqRec = cm_s.psActiveForwardReq;
        switch( eReqCode )
        {
            case CM_FWD_CODE_OPEN:
                cm_ProcessFwdOpen( (CD_PacketTrrblType *)pTrrbl, FALSE );
                break;

#ifdef  CM_USE_LARGE_FOPEN
            case CM_FWD_CODE_LARGE_OPEN:
                cm_ProcessLargeFwdOpen( (CD_PacketTrrblType *)pTrrbl, FALSE );
                break;
#endif
            case CM_FWD_CODE_CLOSE:
                cm_ProcessFwdClose( (CD_PacketTrrblType *)pTrrbl, FALSE );
                break;

            case CM_FWD_CODE_TIMEOUT:
                cm_ProcessTimer( (CD_TimeoutTrrblType *)pTrrbl, FALSE );
                break;
        }
        if( cm_s.sCurrentRec.iRecordId != 0 )
        {
            return;
        }
    }
}
#endif

/*---------------------------------------------------------------------------
** cm_ProcessC1TrgExtStatus()
**---------------------------------------------------------------------------
*/
void    cm_ProcessC1TrgExtStatus( CD_PacketTrrblType *pTrrbl, BOOL8 fReq )
{
    CB_ComBufType   *pComBuf;
    CI_IoiType      *pIOI;
    UINT8           bService;

    pComBuf     = pTrrbl->pComBuf;
    pIOI        = CB_GetDataPtrComBuf( pComBuf );
    bService    = pIOI->bService;
    if( pIOI->bIoiSize != 0 )
    {
        CB_ClearComBuf( pComBuf );
        CI_PrependReplyHeader( pComBuf, bService, CI_GRC_BAD_PATH );
        GS_ReturnTrrblCombuf( pTrrbl );
        return;
    }
    CB_ShrinkComBuf( pComBuf, CI_IoiSize( pIOI ) );
    if( CB_GetDataSizeComBuf( pComBuf ) != 0 )
    {
        CB_ClearComBuf( pComBuf );
        CI_PrependReplyHeader( pComBuf, bService, CI_GRC_REQUEST_TOO_LARGE );
        GS_ReturnTrrblCombuf( pTrrbl );
        return;
    }
    cm_s.fC1ExtTargetEnable = fReq;
    CB_ClearComBuf( pComBuf );
    CI_PrependReplyHeader( pComBuf, bService, CI_GRC_SUCCESS );
    GS_ReturnTrrblCombuf( pTrrbl );
}

/*---------------------------------------------------------------------------
** cm_ProcessNewRxPacket()
**---------------------------------------------------------------------------
*/
void    cm_ProcessNewRxPacket( cm_upsTrrblType upsTrrbl )
{
    CB_ComBufType   *pComBuf;
    CI_IoiType      *pIOI;
    UINT8           bService;

    /*
    ** Freshly received packet from the outside world.
    ** Find out what kind and process appropriately.
    **
    ** Target node support only.
    ** Originator unsupported at this time...
    */
    pComBuf     = upsTrrbl.Packet->pComBuf;
    pIOI        = CB_GetDataPtrComBuf( pComBuf );
    bService    = pIOI->bService;

    /*
    ** Class Services
    */
    if( upsTrrbl.Packet->iInstance == 0 )
    {
        switch( bService )
        {
            case CM_SC_C1_TARGET_CLOSE:
                cm_ProcessC1TrgExtStatus( upsTrrbl.Packet, FALSE );
                break;

            case CM_SC_C1_TARGET_OPEN:
                cm_ProcessC1TrgExtStatus( upsTrrbl.Packet, TRUE );
                break;

            default:
                if( pComBuf != NULL )
                {
                    CB_ClearComBuf( pComBuf );
                    CI_PrependReplyHeader( pComBuf, bService, CI_GRC_BAD_SERVICE );
                }
                GS_ReturnTrrbl( upsTrrbl.Generic );
                break;
        }
    }
    /*
    ** Instance Services
    */
    else if( upsTrrbl.Packet->iInstance == 1 )
    {
        switch( bService )
        {
        /*
            ** Packet from a connection originator.
            */
            case CM_SC_FWD_OPEN:
                cm_ProcessFwdOpen( upsTrrbl.Packet, TRUE );
                break;

#ifdef  CM_USE_LARGE_FOPEN
            case CM_SC_LARGE_FWD_OPEN:
                cm_ProcessLargeFwdOpen( upsTrrbl.Packet, TRUE );
                break;
#endif

            case CM_SC_FWD_CLOSE:
                cm_ProcessFwdClose( upsTrrbl.Packet, TRUE );
                break;

            case CM_SC_UNCONNECTED_SEND:
                cm_ProcessUnconnectedSend( upsTrrbl.Packet );
                break;

            case CM_SC_C1_TARGET_CLOSE:
                cm_ProcessC1TrgExtStatus( upsTrrbl.Packet, FALSE );
                break;

            case CM_SC_C1_TARGET_OPEN:
                cm_ProcessC1TrgExtStatus( upsTrrbl.Packet, TRUE );
                break;

            default:
                if( pComBuf != NULL )
                {
                    CB_ClearComBuf( pComBuf );
                    CI_PrependReplyHeader( pComBuf, bService, CI_GRC_BAD_SERVICE );
                }
                GS_ReturnTrrbl( upsTrrbl.Generic );
                break;
        }
    }
    else
    {
        CB_ClearComBuf( pComBuf );
        CI_PrependReplyHeader( pComBuf, bService, CI_GRC_BAD_CLASS_INSTANCE );
        GS_ReturnTrrblCombuf( upsTrrbl.Packet );
        return;
    }
}

/*---------------------------------------------------------------------------
** cm_ProcessNewTransport()
**---------------------------------------------------------------------------
*/
void    cm_ProcessNewTransport( CD_TransportTrrblType *pTrrbl )
{
    UINT16                  iTransport;
    CM_ConnectionRecordType *pConnRecord;
    UINT8                   bClassTrigger;

    /*
    ** Look up the appropriate connection record.
    ** Note the success or failure of the operation.
    */
    if( ( pConnRecord = cm_FindRecordId( pTrrbl->iRecordId ) ) == NULL )
    {
        GS_DeleteTrrbl( pTrrbl );
        return;
    }
    if( pTrrbl->eStatus == NA_SUCCESS )
    {
        iTransport = pTrrbl->iTransportId;
    }
    else
    {
        iTransport                  = CM_TRAN_ID_UNUSED;
        pConnRecord->bGenStatus     = CI_GRC_FAILURE;
        pConnRecord->eCauseClose    = CM_CLOSE_TRANSPORT_FAILURE;
        switch( pTrrbl->eStatus )
        {
            case CD_UNSUPPORTED_BANDWIDTH:
                pConnRecord->iObjStatus = CM_ERC_NO_BANDWIDTH;
                break;

            case ER_SMALLER_RPI:
                pConnRecord->iObjStatus = CM_ERC_RPI_SMALLER;
                break;

            case ER_BIGGER_RPI:
                pConnRecord->iObjStatus = CM_ERC_BAD_RPI;
                break;

            case CD_OUT_OF_CONNECTIONS:
                pConnRecord->iObjStatus = CM_ERC_NO_CM_RESOURCES;
                break;

            case CD_UNSUPPORTED_TRANSPORT:
                pConnRecord->iObjStatus = CM_ERC_BAD_TRANSPORT;
                break;

            default:
                pConnRecord->iObjStatus = CM_ERC_CONN_UNCONFIGURED;
                break;
        }
    }
    /*
    ** Mark the appropriate transport as started or dead.
    */
    bClassTrigger = pConnRecord->bClassTrigger & CM_TCT_CLASS_MASK;
    if( pTrrbl->fTx )
    {
        pConnRecord->iTxTransportId = iTransport;
#ifdef EN_USE_CLASS_1
        pConnRecord->iTxSocPort = pTrrbl->iSocPort;
        pConnRecord->lTxSocAddr = pTrrbl->lSocAddr;
#endif
        if( ( pConnRecord->iPortId == CD_ETHERNET_PORT ) &&
            ( ( bClassTrigger == CM_TCT_CLASS_0 ) || ( bClassTrigger == CM_TCT_CLASS_1 ) ) )
        {
            pConnRecord->lTxRpi = pTrrbl->lRpi;
            if( pConnRecord->iState & CM_PS_ORIGINATOR )
            {
                pConnRecord->lOTApi = pTrrbl->lRpi;
            }
            else
            {
                pConnRecord->lTOApi = pTrrbl->lRpi;
            }
        }
    }
    else
    {
        pConnRecord->iRxTransportId = iTransport;
#ifdef EN_USE_CLASS_1
        pConnRecord->iRxSocPort = pTrrbl->iSocPort;
        pConnRecord->lRxSocAddr = pTrrbl->lSocAddr;
#endif
    }
#ifdef CM_USE_IO_BRIDGE
    if( pConnRecord->fBridge )
    {
        if( ( pConnRecord->iPortId == CD_ETHERNET_PORT ) &&
            ( ( bClassTrigger == CM_TCT_CLASS_0 ) || ( bClassTrigger == CM_TCT_CLASS_1 ) ) )
        {
            if( pTrrbl->fTx )
            {
                if( pConnRecord->iState & CM_PS_ORIGINATOR )
                {
                    pConnRecord->sOTConnId.lT32 = pTrrbl->Tag.DWORD.lTx;
                }
                else
                {
                    pConnRecord->sTOConnId.lT32 = pTrrbl->Tag.DWORD.lTx;
                }
            }
            else
            {
                if( pConnRecord->iState & CM_PS_ORIGINATOR )
                {
                    pConnRecord->sTOConnId.lT32 = pTrrbl->Tag.DWORD.lRx;
                }
                else
                {
                    pConnRecord->sOTConnId.lT32 = pTrrbl->Tag.DWORD.lRx;
                }
            }
        }
    }
#endif
    /*
    ** Discard the response tribble.
    ** Continue processing this connection.
    */
    GS_DeleteTrrbl( pTrrbl );
    cm_ContinueProcessing( pConnRecord );
}

/*---------------------------------------------------------------------------
** cm_ProcessReserveTransport()
**---------------------------------------------------------------------------
*/
void    cm_ProcessReserveTransport( CD_TransportTrrblType *pTrrbl )
{
    CM_ConnectionRecordType *pConnRecord;

    /*
    ** Look up the appropriate connection record.
    ** Note the success or failure of the operation.
    */
    if( ( pConnRecord = cm_FindRecordId( pTrrbl->iRecordId ) ) == NULL )
    {
        GS_DeleteTrrbl( pTrrbl );
        return;
    }
    if( pTrrbl->eStatus == NA_SUCCESS )
    {
        pConnRecord->fTransportSet  = TRUE;
        pConnRecord->iTxTransportId = pTrrbl->iTransportId;
        pConnRecord->iRxTransportId = pTrrbl->iTransportId;
        if( pConnRecord->iState & CM_PS_ORIGINATOR )
        {
            pConnRecord->sOTConnId.lT32 = pTrrbl->Tag.DWORD.lTx;
            pConnRecord->sTOConnId.lT32 = pTrrbl->Tag.DWORD.lRx;
        }
        else
        {
            pConnRecord->sOTConnId.lT32 = pTrrbl->Tag.DWORD.lRx;
            pConnRecord->sTOConnId.lT32 = pTrrbl->Tag.DWORD.lTx;
        }
    }
    else
    {
        pConnRecord->fTransportSet  = FALSE;
        pConnRecord->bGenStatus     = CI_GRC_FAILURE;
        pConnRecord->eCauseClose    = CM_CLOSE_TRANSPORT_FAILURE;
        switch( pTrrbl->eStatus )
        {
#ifdef CD_GN_OBJECTS
            case GN_BAD_TRANSPORT_SERVICE:
                pConnRecord->iObjStatus = pTrrbl->iObjStatus;
                break;
#endif
            case CD_UNSUPPORTED_BANDWIDTH:
                pConnRecord->iObjStatus = CM_ERC_NO_BANDWIDTH;
                break;

            case ER_SMALLER_RPI:
                pConnRecord->iObjStatus = CM_ERC_RPI_SMALLER;
                break;

            case ER_BIGGER_RPI:
                pConnRecord->iObjStatus = CM_ERC_BAD_RPI;
                break;

            case CD_UNSUPPORTED_TRANSPORT:
                pConnRecord->iObjStatus = CM_ERC_BAD_TRANSPORT;
                break;

            case CD_UNSUPPORTED_CONNECTON_PARAM:
                pConnRecord->iObjStatus = CM_ERC_BAD_CONN_TYPE;
                break;

            case CD_OUT_OF_CONNECTIONS:
                pConnRecord->iObjStatus = CM_ERC_NO_CM_RESOURCES;
                break;

            default:
                pConnRecord->iObjStatus = CM_ERC_CONN_UNCONFIGURED;
                break;
        }
    }
    /*
    ** Discard the response tribble.
    ** Continue processing this connection.
    */
    pConnRecord->lSteps |= CM_PT_R_TRAN_RETURNED;
    GS_DeleteTrrbl( pTrrbl );
    cm_ContinueProcessing( pConnRecord );
}

/*---------------------------------------------------------------------------
** cm_ProcessStartTransport()
**---------------------------------------------------------------------------
*/
void    cm_ProcessStartTransport( CD_TransportTrrblType *pTrrbl )
{
    CM_ConnectionRecordType *pConnRecord;

    /*
    ** Look up the appropriate connection record.
    ** Note the success or failure of the operation.
    */
    if( ( pConnRecord = cm_FindRecordId( pTrrbl->iRecordId ) ) == NULL )
    {
        GS_DeleteTrrbl( pTrrbl );
        return;
    }
    if( pTrrbl->eStatus != NA_SUCCESS )
    {
        pConnRecord->bGenStatus     = CI_GRC_FAILURE;
        pConnRecord->eCauseClose    = CM_CLOSE_TRANSPORT_FAILURE;
        if( pTrrbl->eStatus == CD_UNSUPPORTED_BANDWIDTH )
        {
            pConnRecord->iObjStatus = CM_ERC_NO_BANDWIDTH;
        }
        else
        {
            pConnRecord->iObjStatus = CM_ERC_CONN_UNCONFIGURED;
        }
    }
    /*
    ** Discard the response tribble.
    ** Continue processing this connection.
    */
    pConnRecord->lSteps |= CM_PT_S_TRAN_RETURNED;
    GS_DeleteTrrbl( pTrrbl );
    cm_ContinueProcessing( pConnRecord );
}

/*---------------------------------------------------------------------------
** cm_ProcessBridgeTransport()
**---------------------------------------------------------------------------
*/
void    cm_ProcessBridgeTransport( CD_TransportTrrblType *pTrrbl )
{
    CM_ConnectionRecordType *pConnRecord;

    /*
    ** Look up the appropriate connection record.
    ** Note the success or failure of the operation.
    */
    if( ( pConnRecord = cm_FindRecordId( pTrrbl->iRecordId ) ) == NULL )
    {
        GS_DeleteTrrbl( pTrrbl );
        return;
    }
    if( pTrrbl->eStatus != NA_SUCCESS )
    {
        pConnRecord->bGenStatus     = CI_GRC_FAILURE;
        pConnRecord->eCauseClose    = CM_CLOSE_TRANSPORT_FAILURE;
        if( pTrrbl->eStatus == CD_UNSUPPORTED_BANDWIDTH )
        {
            pConnRecord->iObjStatus = CM_ERC_NO_BANDWIDTH;
        }
        else
        {
            pConnRecord->iObjStatus = CM_ERC_CONN_UNCONFIGURED;
        }
    }
    /*
    ** Discard the response tribble.
    ** Continue processing this connection.
    */
    pConnRecord->lSteps |= CM_PT_B_TRAN_RETURNED;
    GS_DeleteTrrbl( pTrrbl );
    cm_ContinueProcessing( pConnRecord );
}

/*---------------------------------------------------------------------------
** cm_ProcessIoBridgeTransport()
**---------------------------------------------------------------------------
*/
#ifdef CM_USE_IO_BRIDGE
void    cm_ProcessIoBridgeTransport( CD_TransportTrrblType *pTrrbl )
{
    CM_ConnectionRecordType *pConnRecord;

    /*
    ** Look up the appropriate connection record.
    ** Note the success or failure of the operation.
    */
    if( ( pConnRecord = cm_FindRecordId( pTrrbl->iRecordId ) ) == NULL )
    {
        GS_DeleteTrrbl( pTrrbl );
        return;
    }
    if( pTrrbl->eStatus != NA_SUCCESS )
    {
        pConnRecord->bGenStatus     = CI_GRC_FAILURE;
        pConnRecord->eCauseClose    = CM_CLOSE_TRANSPORT_FAILURE;
        if( pTrrbl->eStatus == CD_UNSUPPORTED_BANDWIDTH )
        {
            pConnRecord->iObjStatus = CM_ERC_NO_BANDWIDTH;
        }
        else
        {
            pConnRecord->iObjStatus = CM_ERC_CONN_UNCONFIGURED;
        }
    }
    /*
    ** Discard the response tribble.
    ** Continue processing this connection.
    */
    pConnRecord->lSteps |= CM_PT_B_TRAN_RETURNED;
    GS_DeleteTrrbl( pTrrbl );
    cm_ContinueProcessing( pConnRecord );
}
#endif

/*---------------------------------------------------------------------------
** cm_ProcessTimer()
**---------------------------------------------------------------------------
*/
void    cm_ProcessTimer( CD_TimeoutTrrblType *pTrrbl, BOOL8 fTReq )
{
    CM_ConnectionRecordType *pConnRecord;

    if( ( pConnRecord = cm_FindRecordId( pTrrbl->iId ) ) == NULL )
    {
        GS_DeleteTrrbl( pTrrbl );
        return;
    }
    if( cm_ConnClosingCheck( pConnRecord ) )
    {
        GS_DeleteTrrbl( pTrrbl );
        return;
    }
#ifdef  CD_GN_OBJECTS
    if( ( cm_s.sCurrentRec.iRecordId != 0 ) && ( fTReq ) )
    {
        if( !cm_ForwardReqRegistSet( CM_FWD_CODE_TIMEOUT, (GS_TrrblType *)pTrrbl ) )
        {
            GS_PutMsgQueue( CM_xQid, pTrrbl );
        }
        return;
    }
#endif
    pConnRecord->bGenStatus = CI_GRC_FAILURE;
    pConnRecord->iObjStatus = CM_ERC_CONN_TIMED_OUT;
    GS_DeleteTrrbl( pTrrbl );
    if( pConnRecord->iState & CM_PS_ORIGINATOR )
    {
        pConnRecord->lSteps |= ( CM_PT_FC_ISSUED | CM_PT_FC_RETURNED );
    }
    pConnRecord->eCauseClose = CM_CLOSE_TIMEOUT;
#ifdef  CD_GN_OBJECTS
    cm_s.sCurrentRec.iRecordId  = pConnRecord->iRecordId;
    cm_s.sCurrentRec.fForward   = FALSE;
#endif
    cm_ContinueProcessing( pConnRecord );
}

/*---------------------------------------------------------------------------
** cm_ProcessC1Enable()
**---------------------------------------------------------------------------
*/
void    cm_ProcessC1Enable( CM_C1AllowTrrblType *pTrrbl )
{
    cm_s.bAllowClass1 |= ( pTrrbl->bConnUnit & CM_ALLOW_MASK );
    NA_CmStartScanIndiNonWait( 0, pTrrbl->bConnUnit );
    GS_ReturnTrrbl( pTrrbl );
}

/*---------------------------------------------------------------------------
** cm_ProcessC1Disable()
**---------------------------------------------------------------------------
*/
void    cm_ProcessC1Disable( CM_C1AllowTrrblType *pTrrbl )
{
    cm_s.bAllowClass1 &= ~( pTrrbl->bConnUnit & CM_ALLOW_MASK );
    NA_CmStopScanIndiNonWait( 0, pTrrbl->bConnUnit );
    GS_ReturnTrrbl( pTrrbl );
}

/*---------------------------------------------------------------------------
** cm_ProcessRemoveOrgFwdTransport()
**---------------------------------------------------------------------------
*/
void    cm_ProcessRemoveOrgFwdTransport( CD_TransportTrrblType *pTrrbl )
{
    CM_ConnectionRecordType *pConnRecord;

    if( ( pConnRecord = cm_FindRecordId( pTrrbl->iRecordId ) ) == NULL )
    {
        GS_DeleteTrrbl( pTrrbl );
        return;
    }
    GS_DeleteTrrbl( pTrrbl );
    pConnRecord->lSteps |= CM_PT_F_TRAN_RETURNED;
    cm_ContinueProcessing( pConnRecord );
}

/*---------------------------------------------------------------------------
** cm_ProcessRemoveTrgFwdTransport()
**---------------------------------------------------------------------------
*/
void    cm_ProcessRemoveTrgFwdTransport( CD_TransportTrrblType *pTrrbl )
{
    CM_ConnectionRecordType *pConnRecord;

    if( ( pConnRecord = cm_FindRecordId( pTrrbl->iRecordId ) ) == NULL )
    {
        GS_DeleteTrrbl( pTrrbl );
        return;
    }
    GS_DeleteTrrbl( pTrrbl );
    pConnRecord->lSteps |= CM_PT_S_SOCKC_RETURNED;
    cm_ContinueProcessing( pConnRecord );
}

/*---------------------------------------------------------------------------
** cm_ProcessDeleteTransport()
**---------------------------------------------------------------------------
*/
void    cm_ProcessDeleteTransport( CD_TransportTrrblType *pTrrbl )
{
    BOOL8                   fTx;
    CM_ConnectionRecordType *pConnRecord;

    /*
    ** Save the items of interest from the tribble, then toss it.
    */
    if( ( pConnRecord = cm_FindRecordId( pTrrbl->iRecordId ) ) == NULL )
    {
        GS_DeleteTrrbl( pTrrbl );
        return;
    }
    fTx = pTrrbl->fTx;
    GS_DeleteTrrbl( pTrrbl );
    /*
    ** Mark the appropriate channel as stopped.
    */
    if( fTx )
    {
        pConnRecord->iTxTransportId = CM_TRAN_ID_UNUSED;
    }
    else
    {
        pConnRecord->iRxTransportId = CM_TRAN_ID_UNUSED;
    }
    /*
    ** Continue to process the connection.
    */
    cm_ContinueProcessing( pConnRecord );
}

/*---------------------------------------------------------------------------
** cm_ProcessRemoveTransport()
**---------------------------------------------------------------------------
*/
void    cm_ProcessRemoveTransport( CD_TransportTrrblType *pTrrbl )
{
    CM_ConnectionRecordType *pConnRecord;

    /*
    ** Save the items of interest from the tribble, then toss it.
    */
    if( ( pConnRecord = cm_FindRecordId( pTrrbl->iRecordId ) ) == NULL )
    {
        GS_DeleteTrrbl( pTrrbl );
        return;
    }
    GS_DeleteTrrbl( pTrrbl );
    /*
    ** Mark the appropriate channel as stopped.
    */
    pConnRecord->fTransportSet = FALSE;
    /*
    ** Continue to process the connection.
    */
    cm_ContinueProcessing( pConnRecord );
}

/*---------------------------------------------------------------------------
** cm_SelectRecordId()
**---------------------------------------------------------------------------
*/
UINT16  cm_SelectRecordId( void )
{
    UINT16  iConnId;

    /*
    ** Pick a unique local connection ID for this connection.
    */
    if( cm_s.fConnIdWrapped )
    {
        /*
        ** We're reusing IDs. Scan the active connection list until we find
        ** an unused one. Skip over connection ID 0, which is used as a flag.
        */
        while( cm_FindRecordId( cm_s.iConnId ) != NULL )
        {
            cm_s.iConnId += ( cm_s.iConnId == 0xFFFF ) ? 2 : 1;
        }
    }
    iConnId = cm_s.iConnId;
    /*
    ** Bump the connection ID to prepare for the next time, checking for and noting if we wrap.
    */
    if( cm_s.iConnId == 0xFFFF )
    {
        cm_s.iConnId = 1;
        cm_s.fConnIdWrapped = TRUE;
    }
    else
    {
        cm_s.iConnId++;
    }
    /*
    ** Return the selected connection ID.
    */
    return( iConnId );
}

#ifdef CD_SM_OBJECTS
/*---------------------------------------------------------------------------
** cm_UnpackSchedule()
**---------------------------------------------------------------------------
*/
void    cm_UnpackSchedule( CM_ConnectionRecordType *pRec, UINT8 bSchedule )
{
    UINT8   b;

    /*
    ** Find the highest 1 bit in the schedule byte.  That's the rate.
    */
    pRec->bTxRate = 1;
    b = bSchedule;
    while( b > 1 )
    {
        pRec->bTxRate <<= 1;
        b >>= 1;
    }
    /*
    ** All bits lower than the rate bit are the starting NUT number.
    */
    pRec->bTxStartNut = bSchedule & ~pRec->bTxRate;
}
#endif

/*---------------------------------------------------------------------------
** CM_ValidateKey()
**---------------------------------------------------------------------------
*/
BOOL8   CM_ValidateKey( CI_KeyType *psKey, UINT16 *piObjStatus )
{
    UINT8 bMajorRevision;

    /*
    ** Check for match or wildcard on vendor ID, product type, & product code.
    */
    if( ( psKey->iVendorId != ID_CurrentSts.iVendor ) && ( psKey->iVendorId != 0 ) )
    {
        *piObjStatus = CM_ERC_BAD_VENDOR_PRODUCT;
        return( FALSE );
    }
    if( ( psKey->iProductType != ID_CurrentSts.iProductType ) && ( psKey->iProductType != 0 ) )
    {
        *piObjStatus = CM_ERC_BAD_DEVICE_TYPE;
        return( FALSE );
    }
    if( ( psKey->iProductCode != ID_CurrentSts.iProductCode ) && ( psKey->iProductCode != 0 ) )
    {
        *piObjStatus = CM_ERC_BAD_VENDOR_PRODUCT;
        return( FALSE );
    }
    /*
    ** Major rev wild card is an automatic match.
    ** Artificially make a minor rev wild card match to ease comparison.
    */
//=============================================================================
//[NSV3 Porting] : changes for when Compatiblity =1 & when Major Revision received 0, Send Error Response
//=============================================================================

#if 0
		if( psKey->bMajorRevision == 0 )		//OS0009
		{
			return( TRUE );
		}


#else

    if( psKey->fUpdatesAllowed )				//Checking for Compatibility bit
    {
		if( psKey->bMajorRevision == 0 )
		{
            *piObjStatus = CM_ERC_BAD_REVISION;				//Send Error Response Extended=0x0116
            return( FALSE );
		}
    }
    else
    {
		if( psKey->bMajorRevision == 0 )
		{
			return( TRUE );					//Send Success Response
		}
    }

#endif



//=============================================================================
//[NSV3 Porting] : changes for when Compatiblity =1 & when Minor Revision received 0, Send Error Response
//=============================================================================

#if 0
	    if( psKey->bMinorRevision == 0 )			//OS0009
	    {
		psKey->bMinorRevision = ID_CurrentSts.bMinorRevision;
	    }

#else
    if( psKey->fUpdatesAllowed )					//Checking for Compatibility bit
    {
		if( psKey->bMinorRevision == 0 )
		{

		    *piObjStatus = CM_ERC_BAD_REVISION;				//Send Error Response Extended=0x0116
		    return( FALSE );

		}
    }
    else
    {

	    if( psKey->bMinorRevision == 0 )
	    {
		psKey->bMinorRevision = ID_CurrentSts.bMinorRevision;	//Send Default value
	    }
    }
#endif
    /*
    ** Check for exact match on revision numbers.
    ** Strip off the 'updates allowed' bit from our major version number first.
    */
    bMajorRevision = ID_CurrentSts.bMajorRevision & CI_KEY_MAJOR_REV_MASK;
    if( psKey->fUpdatesAllowed )
    {
        if( psKey->bMajorRevision < bMajorRevision )
        {
            return( TRUE );
        }
        else if( psKey->bMajorRevision == bMajorRevision )
        {
            if( psKey->bMinorRevision <= ID_CurrentSts.bMinorRevision )
            {
                return( TRUE );
            }
            else
            {
                *piObjStatus = CM_ERC_BAD_REVISION;
                return( FALSE );
            }
        }
        else
        {
            *piObjStatus = CM_ERC_BAD_REVISION;
            return( FALSE );
        }
    }
    else
    {
        if( ( psKey->bMajorRevision == bMajorRevision ) && ( psKey->bMinorRevision == ID_CurrentSts.bMinorRevision ) )
        {
            return( TRUE );
        }
        else
        {
            *piObjStatus = CM_ERC_BAD_REVISION;
            return( FALSE );
        }
    }
}

/*---------------------------------------------------------------------------
** cm_ProcessImAlive()
**---------------------------------------------------------------------------
*/
void    cm_ProcessImAlive( CD_PacketTrrblType *pTrrbl )
{
    CM_ConnectionRecordType *pConnRecord;

    pConnRecord = cm_s.xQueueConnRecords.pNext;
    while( (void *)( pConnRecord ) != &cm_s.xQueueConnRecords )
    {
        if( ( pConnRecord->iPortId  == pTrrbl->iPort )&&
            ( pConnRecord->lMacId   == pTrrbl->lMacId )&&
            ( !( pConnRecord->iState & CM_PS_ORIGINATOR ) ) )
        {
            cm_CloseReqRegist( pConnRecord->iRecordId );
        }
        pConnRecord = pConnRecord->pNext;
    }
    GS_PutMsgQueue( UM_xQid, pTrrbl );
}

/****************************************************************************
**
** Public Services
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
** CM_AllocBridgeTid
**---------------------------------------------------------------------------
*/
#ifdef  CD_GN_OBJECTS
CM_BridgeTidRecType *CM_AllocBridgeTid( void )
{
    CM_BridgeTidRecType *pBridgeTidRec;

    GS_GetSemaphore( CIP_SID_CM_BRIDGE_TID );
    if( ( pBridgeTidRec = cm_s.psFreeBridgeTidRec ) == NULL )
    {
        GS_PutSemaphore( CIP_SID_CM_BRIDGE_TID );
        return( NULL );
    }
    cm_s.psFreeBridgeTidRec = pBridgeTidRec->pNext;
    GS_PutSemaphore( CIP_SID_CM_BRIDGE_TID );
    pBridgeTidRec->Id.BYTE.bSequenceId++;
    return( pBridgeTidRec );
}
#endif

/*---------------------------------------------------------------------------
** CM_FreeBridgeTid
**---------------------------------------------------------------------------
*/
#ifdef  CD_GN_OBJECTS
void    CM_FreeBridgeTid( CM_BridgeTidRecType *pBridgeTidRec )
{
    GS_GetSemaphore( CIP_SID_CM_BRIDGE_TID );
    pBridgeTidRec->pNext    = cm_s.psFreeBridgeTidRec;
    cm_s.psFreeBridgeTidRec = pBridgeTidRec;
    GS_PutSemaphore( CIP_SID_CM_BRIDGE_TID );
}
#endif

/*---------------------------------------------------------------------------
** CM_EncodeTimePerTickAndTicks()
**---------------------------------------------------------------------------
*/
void    CM_EncodeTimePerTickAndTicks( GS_MSecType nTimeout, UINT8 *pbTimePerTick , UINT8 *pbNumTicks )
{
    UINT8   bTimePerTick;

    /*
    ** Given a time in milli-seconds, calulate the the number of ticks and time per tick.
    ** See Chapter 4, section 4.2.6 of the ControlNet spec.
    */
    bTimePerTick = 0;
    /*
    ** Note that the ( 8 + bTimePerTick ) is used because *pbNumTicks is an 8 bit value.
    */
    while( nTimeout >= (GS_MSecType)( (UINT32)1 << ( 8 + (UINT32)bTimePerTick ) ) )
    {
        bTimePerTick++;
        if( bTimePerTick >= CM_PTT_TICKTIME_MASK )
        {
            break;
        }
    }
    *pbTimePerTick  = bTimePerTick;
    *pbNumTicks     = (UINT8)( (UINT32)nTimeout / ( (UINT32)1 << (UINT32)bTimePerTick ) );
}

/*---------------------------------------------------------------------------
** CM_ServerConnection()
**---------------------------------------------------------------------------
*/
BOOL8   CM_ServerConnection( void )
{
    return( ( ( cm_s.iC1OwnerCount + cm_s.iC3OwnerCount ) > 0 ) ? TRUE : FALSE );
}

/*---------------------------------------------------------------------------
** CM_MacReset()
**---------------------------------------------------------------------------
*/
void    CM_MacReset( void )
{
    if( cm_eState == CM_RUN )
    {
        GS_PutMsgQueueBits( CM_xQid, 0x01 );
    }
}

/*---------------------------------------------------------------------------
** cm_FindRecordId()
**---------------------------------------------------------------------------
*/
CM_ConnectionRecordType *cm_FindRecordId( UINT16 iRecordId )
{
    CM_ConnectionRecordType *pConnRecord;
#if 0
    GS_GetSemaphore( CIP_SID_CM_CONNECTION_RECORD );
    {
#endif
        pConnRecord = cm_s.xQueueConnRecords.pNext;
        while( (void *)( pConnRecord ) != &cm_s.xQueueConnRecords )
        {
            /* debug */ /*printf("iRecordId = %d,pConnRecord->iRecordId = %d\n",iRecordId,pConnRecord->iRecordId );*/
            if( iRecordId == 0 )
            {
                break;
            }
            if( pConnRecord->iRecordId == iRecordId )
            {
#if 0
                GS_PutSemaphore( CIP_SID_CM_CONNECTION_RECORD );
#endif
                return( pConnRecord );
            }
            pConnRecord = pConnRecord->pNext;
        }
#if 0
    }
    GS_PutSemaphore( CIP_SID_CM_CONNECTION_RECORD );
#endif
    return( NULL );
}

/*---------------------------------------------------------------------------
** CM_ObjectTask()
**---------------------------------------------------------------------------
*/
TASKRETURN  CM_ObjectTask( TASKPARAM )
{
    cm_upsTrrblType             upsTrrbl;
    MR_RegistrationTrrblType    *pMrTrrbl;

    /*
    ** Register ourselves with the message router.
    */
    pMrTrrbl = GS_NewTrrbl( MR_RegistrationTrrblType );
    pMrTrrbl->eRequest  = TREQ_REGISTER_OBJECT;
    pMrTrrbl->iClass    = CM_CLASS_NUMBER;
    pMrTrrbl->pParam    = (void *)CM_xQid;
    pMrTrrbl->pFunc     = NULL;
    pMrTrrbl->iClassNameLength  = CM_CLASSNAME_LENGTH;
    pMrTrrbl->pClassName        = &CM_ClassName[0];
    GS_PutMsgQueue( MR_xQid, pMrTrrbl );

    cm_eState = CM_RUN;
    /*
    ** Keep us here for a while.
    */
    while( 1 )
    {
        /*
        ** Grab a request from the queue & dispatch to the appropriate processing code.
        */
        GS_MeasurePoint( CIP_TID_CM, 0xFF );
        upsTrrbl.Generic = GS_TakeMsgQueue( CM_xQid );
        GS_MeasurePoint( CIP_TID_CM, 0x00 );

        switch( upsTrrbl.Generic->eRequest )
        {
            case TREQ_ORIG_OPEN_CONNECTION:
                /*
                ** Open (originator) a connection.
                */
                cm_OpenConnection( upsTrrbl.Originate );
                break;

            case TREQ_ORIG_CLOSE_CONNECTION:
                /*
                ** Close (originator) a connection.
                */
                cm_CloseConnection( upsTrrbl.Originate );
                break;

            case TREQ_UCMM_CLIENT_REQUEST:
                /*
                ** Process a forward open or close reply from a connection target.
                */
                cm_ProcessFwdReply( upsTrrbl.Client );
                break;

            case TREQ_UCMM_BRIDGE_REQUEST:
                /*
                ** Process a bridge reply from a connection target.
                */
                cm_ProcessUnSendReply( upsTrrbl.Client );
                break;

            case TREQ_RX_IM_ALIVE:
                /*
                ** I'm alive! packet received from another node.
                ** Scan the active connections list and shut down any existing
                ** connections with the other node (or all nodes).
                */
                cm_ProcessImAlive( upsTrrbl.Packet );
                break;

            case TREQ_RX_UNSCHEDULED_PACKET:
            case TREQ_MR_UNSCHEDULED_PACKET:
                /*
                ** Process a new unscheduled Rx packet,
                ** most likely a forward open or forward close.
                */
                cm_ProcessNewRxPacket( upsTrrbl );
                break;

            case TREQ_C1_CONNECT_ENABLE:
                cm_ProcessC1Enable( upsTrrbl.C1Allow );
                break;

            case TREQ_C1_CONNECT_DISABLE:
                cm_ProcessC1Disable( upsTrrbl.C1Allow );
                break;

            case TREQ_C1_CONNECT_CLOSE:
                cm_CloseReqRegist( upsTrrbl.SyClose->iId );
                GS_DeleteTrrbl( upsTrrbl.SyClose );
                break;

            /*
            ** Internal reply from some portion of processing an open.
            */
            case TREQ_APP_OPEN:
                cm_ProcessAppOpen( upsTrrbl.AppOpenClose );
                break;

            case TREQ_APP_OPEN_COMPLETE:
                cm_ProcessAppOpenComplete( upsTrrbl.AppOpenClose );
                break;

            case TREQ_APP_CLOSE:
                cm_ProcessAppClose( upsTrrbl.AppOpenClose );
                break;

            case TREQ_NEW_TRANSPORT:
                cm_ProcessNewTransport( upsTrrbl.Transport );
                break;

            case TREQ_RESERVE_TRANSPORTS:
                cm_ProcessReserveTransport( upsTrrbl.Transport );
                break;

            case TREQ_START_TRANSPORTS:
                cm_ProcessStartTransport( upsTrrbl.Transport );
                break;

            case TREQ_BRIDGE_TRANSPORTS:
                cm_ProcessBridgeTransport( upsTrrbl.Transport );
                break;

#ifdef CM_USE_IO_BRIDGE
            case TREQ_IO_BRIDGE_TRANSPORTS:
                cm_ProcessIoBridgeTransport( upsTrrbl.Transport );
                break;
#endif

            case TREQ_DELETE_TRANSPORT:
                cm_ProcessDeleteTransport( upsTrrbl.Transport );
                break;

            case TREQ_REMOVE_ORG_FWD_TRANSPORT:
                cm_ProcessRemoveOrgFwdTransport( upsTrrbl.Transport );
                break;

            case TREQ_REMOVE_TRG_FWD_TRANSPORT:
                cm_ProcessRemoveTrgFwdTransport( upsTrrbl.Transport );
                break;

            case TREQ_REMOVE_TRANSPORT:
                cm_ProcessRemoveTransport( upsTrrbl.Transport );
                break;

            case TREQ_TIMER_EXPIRED:
                cm_ProcessTimer( upsTrrbl.Timeout, TRUE );
                break;
        }
        cm_ProcessC1CloseReq();
#ifdef  CD_GN_OBJECTS
        cm_ForwardReprocessing();
#endif
    }
}

/*---------------------------------------------------------------------------
** CM_Init()
**---------------------------------------------------------------------------
*/
void    CM_Init( AB_ParamType nParam )
{
    UINT16  i;

    switch( nParam )
    {
        case AB_CREATE_RESOURCE:
            /*
            ** Create the task.
            */
            for( i = 0 ; cm_TaskSeed[ i ].xTid != GS_TID_NULL ; i++ )
            {
                GS_CreateTask( &cm_TaskSeed[ i ] );
                AB_Wdt();
            }
            /*
            ** Create the event.
            */
            for( i = 0 ; cm_EventSeed[ i ].xEid != GS_EID_NULL ; i++ )
            {
                GS_CreateEvent( cm_EventSeed[ i ].xEid, cm_EventSeed[ i ].pName );
                AB_Wdt();
            }
            /*
            ** Create the semaphore.
            */
            for( i = 0 ; cm_SemaphoreSeed[ i ].xSid != GS_SID_NULL ; i++ )
            {
                GS_CreateSemaphore( cm_SemaphoreSeed[ i ].xSid, cm_SemaphoreSeed[ i ].pName );
                AB_Wdt();
            }
            break;

        case AB_INIT_RESOURCE:
            /*
            ** Initialize (empty) the connection record list.
            */
            cm_s.psFreeConnectionRec = NULL;
            for( i = 0 ; i < CM_MAX_CONNECTIONS ; i++ )
            {
                cm_ConnectionRec[ i ].pNext = cm_s.psFreeConnectionRec;
                cm_s.psFreeConnectionRec = &cm_ConnectionRec[ i ];
#ifdef  CD_GN_OBJECTS
                cm_ConnectionRec[ i ].pFoPacket         = &cm_FoPacketRec[ i ][ 0 ];
                cm_ConnectionRec[ i ].pFcPacket         = &cm_FcPacketRec[ i ][ 0 ];
                cm_ConnectionRec[ i ].pFoReplyPacket    = &cm_FoReplyPacketRec[ i ][ 0 ];
#endif
            }
            LQ_InitDoubleLinkQueue( &cm_s.xQueueConnRecords );
            cm_s.iConnId                = 1;
            cm_s.fConnIdWrapped         = FALSE;
#ifdef  CD_GN_OBJECTS
            cm_s.sCurrentRec.iRecordId  = 0;
#endif
            cm_s.bAllowClass1           = CM_ALLOW_NO_ONE;
            cm_s.fC1ExtTargetEnable     = TRUE;
            cm_s.iC1OwnerCount          = 0;
            cm_s.iC3OwnerCount          = 0;

            LQ_InitDoubleLinkQueue( &cmbs_sUnRecordList );

            cm_s.psFreeCloseReq = NULL;
            for( i = 0 ; i < CM_MAX_CONNECTIONS ; i++ )
            {
                cm_CloseReqRec[ i ].pNext = cm_s.psFreeCloseReq;
                cm_s.psFreeCloseReq = &cm_CloseReqRec[ i ];
            }
            cm_s.psActiveCloseReq = GS_MallocStatic( sizeof( LQ_QueueHeadNodeType ) );
            LQ_InitDoubleLinkQueue( cm_s.psActiveCloseReq );

#ifdef CM_USE_IO_BRIDGE
            cm_s.psFreeAppIfReq = NULL;
            for( i = 0 ; i < CD_NUM_CLASS_1 ; i++ )
            {
                cm_AppIfRecord[ i ].pNext = cm_s.psFreeAppIfReq;
                cm_s.psFreeAppIfReq = &cm_AppIfRecord[ i ];
            }
            cm_s.psActiveAppIfReq = GS_MallocStatic( sizeof( LQ_QueueHeadNodeType ) );
            LQ_InitDoubleLinkQueue( cm_s.psActiveAppIfReq );
#endif
#ifdef  CD_GN_OBJECTS
            cm_s.psFreeBridgeTidRec = NULL;
            for( i = 0 ; i < UM_UCMM_MAX_CLIENT_TRANS_RECS ; i++ )
            {
                cm_BridgeTidRec[ i ].Id.BYTE.bSequenceId    = 0;
                cm_BridgeTidRec[ i ].Id.BYTE.bRecId         = i;
                cm_BridgeTidRec[ i ].pNext = cm_s.psFreeBridgeTidRec;
                cm_s.psFreeBridgeTidRec = &cm_BridgeTidRec[ i ];
            }
            cm_s.psFreeForwardReq = NULL;
            for( i = 0 ; i < ( CD_NUM_CONNECTIONS + UM_UCMM_MAX_SERVER_TRANS_RECS ) ; i++ )
            {
                cm_ForwardReqRec[ i ].pNext = cm_s.psFreeForwardReq;
                cm_s.psFreeForwardReq = &cm_ForwardReqRec[ i ];
            }
            cm_s.psActiveForwardReq = GS_MallocStatic( sizeof( LQ_QueueHeadNodeType ) );
            LQ_InitDoubleLinkQueue( cm_s.psActiveForwardReq );
#endif
            CM_xQid = GS_NewTskMsg( CIP_TID_CM, CIP_EID_CM_QUEUE );
            break;

        case AB_START_TASK:
            for( i = 0 ; cm_TaskSeed[ i ].xTid != GS_TID_NULL ; i++ )
            {
                GS_StartTask( &cm_TaskSeed[ i ], NULL );
                AB_Wdt();
            }
            break;
    }
}
