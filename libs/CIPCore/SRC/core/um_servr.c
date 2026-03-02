/****************************************************************************
**
** File Name
** ---------
**
** UM_SERVR.C
**
*****************************************************************************
**
** Description
** -----------
**
** This component is the Unconnected Message Manager (UCMM) Server.
**
** The UCMM supports a protocol for transmission and reception of unconnected
** (and unsolicited) messages.  This module implements the server side of
** the UCMM protocol, as well as the main UCMM Object task.  Client side
** functionality is implemented in a separate module with conditional
** compilation.  Support functions required by both the UCMM client and
** UCMM server are also included in this module.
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

#include "ab.h"         /* basic services API public interfaces            */
#include "gs.h"         /* General Services                                */
#include "cb.h"         /* ComBuf support                                  */
#include "ci.h"         /* General ControlNet definitions                  */
#include "cd.h"         /* communications device public interfaces         */
#include "mr.h"         /* message router public interfaces                */
#include "um.h"         /* UCMM public interfaces                          */

#include "um_servr.h"   /* local scope definitions for this module         */
#include "um_clien.h"   /* local scope definitions for the client module   */

/* --------------- CIPCore.ini-file Setting ----------------------- */
#include "def_ini_ext.h"
/* --------------- CIPCore.ini-file Setting End ------------------- */

/****************************************************************************
**
** Public Globals
**
*****************************************************************************
*/
GS_MsgQueueType     UM_xQid;
UM_AbortCountType   UM_ServerAbortCount[ CD_LAST_PORT + 1 ];

#ifdef UM_USE_DIAGNOSTIC
UM_DiagCountType    UM_DiagCount;
#endif

/****************************************************************************
**
** Private Globals
**
*****************************************************************************
*/
um_TransRecType             *um_psActiveServerTransRecs;
um_TransRecType             *um_psFreeServerTransRecs;

UINT16                      um_ServerTransRecIndex;
UINT16                      um_ClientTransRecIndex;

/* --------------- CIPCore.ini-file Setting ----------------------- */
/*
um_ServerTransRecType       um_ServerTransRecBuffer[ UM_UCMM_MAX_SERVER_TRANS_RECS ];
um_ClientTransRecType       um_ClientTransRecBuffer[ UM_UCMM_MAX_CLIENT_TRANS_RECS ];
*/
um_ServerTransRecType       *um_ServerTransRecBuffer;
um_ClientTransRecType       *um_ClientTransRecBuffer;
/*
const   GS_TaskSeedType     um_TaskSeed[] =
{
    { CIP_TID_UM,   (GS_TaskFuncType)UM_ObjectTask, CIP_PRI_UM, CIP_STK_UM, "CIP_UM_TASK"   },
    { GS_TID_NULL,  NULL, 0, 0, ""  }
};
*/
GS_TaskSeedType     um_TaskSeed[] =
{
    { CIP_TID_UM,   (GS_TaskFuncType)UM_ObjectTask, 0,          CIP_STK_UM, "CIP_UM_TASK"   },
    { GS_TID_NULL,  NULL, 0, 0, ""  }
};
/* --------------- CIPCore.ini-file Setting End ------------------- */

const   GS_EventSeedType    um_EventSeed[] =
{
    { CIP_EID_UM_QUEUE,     "CIP_UM_QUEUE_Event"        },
    { GS_EID_NULL,  ""  }
};

/****************************************************************************
**
** Private Services
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
** um_InitServer()
**---------------------------------------------------------------------------
*/
void    um_InitServer( void )
{
    um_TransRecPtrType  upsTR;
    UINT16              i;

    /*
    ** Create as many server transaction records as were configured.  Put
    ** all of them into the free server transaction records list.
    */
    um_psFreeServerTransRecs = NULL;

    for( i = UM_UCMM_MAX_SERVER_TRANS_RECS ; i ; i-- )
    {
        /*
        ** Allocate another transaction record and put it into the free server
        ** transaction records list.
        */
        upsTR = um_NewTransRec( UM_SERVER );
        upsTR.Common->pNext      = um_psFreeServerTransRecs;
        um_psFreeServerTransRecs = upsTR.Common;
    }
    /*
    ** Allocate a dummy head node for the active server transaction records
    ** list.  Initialize this list to an empty condition.
    */
    um_psActiveServerTransRecs = GS_MallocStatic( sizeof( LQ_QueueHeadNodeType ) );
    LQ_InitDoubleLinkQueue( um_psActiveServerTransRecs );
}

/*---------------------------------------------------------------------------
** um_AllocateServerTransRec()
**---------------------------------------------------------------------------
*/
um_TransRecPtrType  um_AllocateServerTransRec( UINT8 bUcmmCode, UINT16 iTransRecNo, GS_MSecType nRespTimeout, CD_PacketTrrblType *pTrrbl )
{
    um_TransRecPtrType  upsTR;

    /*
    ** Check if there are still available (unassigned) server transaction records.
    */
    if( ( upsTR.Common = um_psFreeServerTransRecs ) == NULL )
    {
        return( upsTR );
    }
    /*
    ** Otherwise, allocate the next free server transaction record.
    */
    um_psFreeServerTransRecs = upsTR.Common->pNext;
    /*
    ** Update the transaction record common fields.
    */
    upsTR.Common->eState      = UM_SERVER_WAIT_RESPONSE;
    upsTR.Common->iRetry      = (UINT16)( CD_p[ pTrrbl->iPort ].bRetryLimit );
    /*
    ** Then update the msg dependent server transaction fields from data in the tribble.
    */
    upsTR.Server->iTransRecNo = iTransRecNo;
    upsTR.Server->bUcmmCode   = bUcmmCode;
    upsTR.Server->iPort       = pTrrbl->iPort;
    upsTR.Server->lSrcMac     = pTrrbl->lMacId;
    upsTR.Server->bFixedTag   = pTrrbl->discern.Fixed.bTag;
    upsTR.Server->xCdHandle   = pTrrbl->xCdHandle;
    upsTR.Server->pTrrbl      = pTrrbl;
    /*
    ** Next, compute the UCMM response timeout from the value encoded in
    ** the UCMM header.  This value is a byte in which bits 0 thru 2
    ** represent the mantissa (with an implied leading "1" bit) and bits
    ** 3 thru 7 represent the exponent.  The base value is 1/8 msec tick,
    ** so this really is a byte-sized floating point value.  If there are
    ** any bits to the right of the binary point (at 1 msec) then round up
    ** to the nearest millisec.
    */
    if( nRespTimeout != 0 )
    {
        GS_ReloadLinkedMsgTimer( upsTR.Common->pTimer, nRespTimeout, upsTR.Common->pToT );
        upsTR.Common->fTimerStart = TRUE;
    }
    else
    {
        upsTR.Common->fTimerStart = FALSE;
    }
    LQ_PutDoubleLinkQueue( um_psActiveServerTransRecs, upsTR.Common );
    return( upsTR );
}

/*---------------------------------------------------------------------------
** um_DeallocateServerTransRec()
**---------------------------------------------------------------------------
*/
void    um_DeallocateServerTransRec( um_TransRecPtrType upsTR )
{
    CB_ComBufType   *pCb;

    /*
    ** Deallocate a server transaction record.  This service ASSUMES that the
    ** transaction record timer has ALREADY been stopped!  This is a crucial
    ** point.  If the timer has not yet been stopped, and times out after
    ** deallocation, then the timeout tribble will get queued corresponding
    ** to either an idle or a re-used transaction record.  This MUST NOT be
    ** allowed to happen.
    */
    /*
    ** If a response ComBuf is still attached then delete it, and
    ** then clear the dangling pointer in the transaction record.
    */
    if( pCb = upsTR.Server->pResponse )
    {
        CB_DeleteComBuf( pCb );
        upsTR.Server->pResponse = NULL;
    }
    /*
    ** Reset the transaction record state to IDLE.
    */
    upsTR.Common->eState = UM_TRANSREC_IDLE;
    /*
    ** DeQueue the server transaction record from the active list and move it to the free list.
    */
    LQ_RemoveDoubleLinkQueue( upsTR.Common );
    upsTR.Common->pNext      = um_psFreeServerTransRecs;
    um_psFreeServerTransRecs = upsTR.Common;
}

/*---------------------------------------------------------------------------
** um_AbortServerTransRecs()
**---------------------------------------------------------------------------
*/
void    um_AbortServerTransRecs( UINT32 lMacId, UINT16 iPort )
{
    um_TransRecPtrType  upsTR;

    upsTR.Common = um_psActiveServerTransRecs;
    while( 1 )
    {
        /*
        ** Get ptr to successor node in the list, and then check to see if it equals the head of the list.
        */
        if( ( upsTR.Common = upsTR.Common->pNext ) == um_psActiveServerTransRecs )
        {
            return;
        }
        else
        {
            if( ( upsTR.Server->lSrcMac == lMacId ) && ( upsTR.Server->iPort == iPort ) )
            {
#ifdef UM_USE_DIAGNOSTIC
                UM_DiagCount.lSrvImAlive++;
#endif
                upsTR.Server->pTrrbl->pTransRec = NULL;
                um_StopTransRecTimer( upsTR );
                um_DeallocateServerTransRec( upsTR );
                upsTR.Common = um_psActiveServerTransRecs;
            }
        }
    }
}

/*---------------------------------------------------------------------------
** um_MatchServerTransRec()
**---------------------------------------------------------------------------
*/
um_TransRecPtrType  um_MatchServerTransRec( UINT16 iTransRecNo, CD_PacketTrrblType *pTrrbl )
{
    um_TransRecPtrType  upsTR;

    upsTR.Common = um_psActiveServerTransRecs;
    while( 1 )
    {
        /*
        ** Get ptr to successor node in the list, and then check to see if
        ** it equals the head of the list.
        */
        if( ( upsTR.Common = upsTR.Common->pNext ) == um_psActiveServerTransRecs )
        {
            /*
            ** If back at head, then no match found, return NULL.
            */
            upsTR.Common = NULL;
            return( upsTR );
        }
        else
        {
            /*
            ** Otherwise, check successor for match on transaction record id,
            ** source MacID, and communications port number.  If match all,
            ** then return pointer to that transaction record.
            */
            if( ( upsTR.Server->iTransRecNo == iTransRecNo ) &&
                ( upsTR.Server->lSrcMac     == pTrrbl->lMacId )  &&
                ( upsTR.Server->iPort       == pTrrbl->iPort ) )
            {
                return( upsTR );
            }
        }
    }
}

/*---------------------------------------------------------------------------
** um_NewTransRec()
**---------------------------------------------------------------------------
*/
um_TransRecPtrType  um_NewTransRec( um_TransRecSelectorType eType )
{
    um_TransRecPtrType  upsTR;
    um_TimeoutTrrblType *pToT;

    /*
    ** Allocate a new timeout tribble.
    */
    pToT = GS_NewTrrbl( um_TimeoutTrrblType );
    /*
    ** Take separate paths for CLIENT and SERVER transaction record types.
    */
    if( eType == UM_SERVER )
    {
        /*
        ** Set the tribble request code in the timeout tribble.
        */
        pToT->eRequest = TREQ_UCMM_SERVER_TIMER_EXPIRED;
        /*
        ** Allocate space for a new server transaction record.
        */
        upsTR.Server = &um_ServerTransRecBuffer[ um_ServerTransRecIndex ];
        um_ServerTransRecIndex++;
        /*
        ** Null out the tribble pointer and the response combuf pointer in
        ** the new server transaction record.
        */
        upsTR.Server->pTrrbl    = NULL;
        upsTR.Server->pResponse = NULL;
    }
    if( eType == UM_CLIENT )
    {
        /*
        ** Set the tribble request code in the timeout tribble.
        */
        pToT->eRequest = TREQ_UCMM_CLIENT_TIMER_EXPIRED;
        /*
        ** Allocate space for a new client transaction record and initialize
        ** all server specific fields.
        */
        upsTR.Client = &um_ClientTransRecBuffer[ um_ClientTransRecIndex ];
        um_ClientTransRecIndex++;
        /*
        ** Null out the tribble pointer in the new client transaction record.
        */
        upsTR.Client->pReqTrrbl = NULL;
    }
    /*
    ** Now, initialize all common transaction record fields.
    ** Set the transaction record state to IDLE.
    */
    upsTR.Common->eState = UM_TRANSREC_IDLE;
    /*
    ** Cross-link the transaction record and the timeout tribble.
    */
    upsTR.Common->pToT = pToT;
    pToT->upsTransRec  = upsTR;
    /*
    ** Create a response/retry timer and attach it to the transaction
    ** record.  DO NOT "arm" the timer (or provide it with a timeout tribble)
    ** at this time.
    */
    upsTR.Common->pTimer        = GS_NewLinkedMsgTimer( 0, 0, UM_xQid, NULL );
    upsTR.Common->fTimerStart   = FALSE;
    /*
    ** Return a pointer to the new transaction record.
    */
    return( upsTR );
}

/*---------------------------------------------------------------------------
** um_PrependUcmmHeader()
**---------------------------------------------------------------------------
*/
void    um_PrependUcmmHeader( CB_ComBufType *pCb, UINT8 bUcmmCode, UINT8 bUcmmTimeout, UINT16 iUcmmRecNo )
{
    UM_UcmmHeaderType   *pHdr;

    /*
    ** Allocate space in the ComBuf for the UCMM header and create the header.
    */
    CB_ExpandComBuf( pCb, UM_SIZE_HEADER );
    pHdr = CB_GetDataPtrComBuf( pCb );
    pHdr->bLinkControl  = bUcmmCode;
    pHdr->bResponseTime = bUcmmTimeout;
    pHdr->iTransID      = UC_iTOiLe( iUcmmRecNo );
}

/*---------------------------------------------------------------------------
** um_ProcessObjectResponse()
**---------------------------------------------------------------------------
*/
void    um_ProcessObjectResponse( CD_PacketTrrblType *pTrrbl )
{
    um_TransRecPtrType  upsTR;
    CB_ComBufType       *pCb;
    UINT8               bUcmmCode;
    CB_ComBufType       *pComBufNew;
    /*
    ** Server response received from the target object.  Recover the
    ** transaction record ptr from the returned tribble (in pTransRec).
    */
    if( ( upsTR.Server = (um_ServerTransRecType *)pTrrbl->pTransRec ) == NULL )
    {
#ifdef UM_USE_DIAGNOSTIC
        UM_DiagCount.lSrvNotWaitResp++;
#endif
        goto DiscardPacket;
    }
    um_StopTransRecTimer( upsTR );
    if( pTrrbl->eStatus == UM_NO_RESPONSE )
    {
        /*
        ** Have we been asked to not respond to this request?
        ** If so, abort it now.
        */
        um_DeallocateServerTransRec( upsTR );
        goto DiscardPacket;
    }
    if( pTrrbl->pComBuf == NULL )
    {
#ifdef UM_USE_DIAGNOSTIC
        UM_DiagCount.lSrvNoRespData++;
#endif
        um_DeallocateServerTransRec( upsTR );
        goto DiscardPacket;
    }
    pComBufNew = CB_TradeCheckEmptySize( pTrrbl->pComBuf, DL_PACKET_HEADER_SIZE );
    pTrrbl->pComBuf = pComBufNew;
    CB_WordAlignComBuf( pTrrbl->pComBuf, TRUE );
    pCb = upsTR.Server->pResponse = pTrrbl->pComBuf;
    /*
    ** Select the correct UCMM link code to use for sending the response back to the client.
    ** If request type was "no retry" then send back a "response no-ack".
    */
    if( upsTR.Server->bUcmmCode == UM_REQUEST_NO_RETRY )
    {
        bUcmmCode = UM_RESPONSE_NO_ACK;
    }
    else
    {
        bUcmmCode = UM_RESPONSE;
    }
    /*
    ** Next, format the response message UCMM header and overwrite
    ** the tribble request code.  Transmit the response message to
    ** the client.  Forward the original tribble that was allocated
    ** by the CD async service routine, passed up to UCMM, passed
    ** through the Router, passed to Object, and now finally returned
    ** here to the unscheduled transmit task where the tribble will
    ** be deallocated after the attached combuf has been transmitted.
    ** "Attach" the ComBuf so that if the transaction record gets deleted
    ** before the actual transmission takes place the ComBuf will not be
    ** deleted.  The GS_PutTrrbl() below is the "focus" of the entire
    ** server UCMM - it is what transmits response packets!
    */
    um_PrependUcmmHeader( pCb, bUcmmCode, 0, upsTR.Server->iTransRecNo );
    pTrrbl->eRequest                    = TREQ_TX_FIXED_TAG;
    pTrrbl->xReturnQueue                = GS_NO_QUEUE;
    pTrrbl->iPort                       = upsTR.Server->iPort;
    pTrrbl->sMessageType.BIT.bRequest   = CD_MSG_CS_RESPONSE;
    /*
    ** Attach the combuf for transaction record ownership of the ComBuf.
    */
    CB_AttachComBuf( upsTR.Server->pResponse );
    /*
    ** OK - Let's go transmit the response packet !
    */
    GS_PutMsgQueue( CD_p[ pTrrbl->iPort ].xTxUnschedLoQid, pTrrbl );
    /*
    ** Check if the original UCMM Request was of the "no-retry" type.
    */
    if( upsTR.Server->bUcmmCode != UM_REQUEST_NO_RETRY )
    {
        /*
        ** If not, then reset the transaction record state and then
        ** restart the timer for timing out receiving a response ack.
        */
        upsTR.Common->eState = UM_SERVER_RESPONSE_SENT;
        GS_ReloadLinkedMsgTimer( upsTR.Common->pTimer, CD_p[ pTrrbl->iPort ].nLinkTimeout, upsTR.Common->pToT );
        upsTR.Common->fTimerStart = TRUE;
    }
    else
    {
        /*
        ** Otherwise, this was a "no-retry" request type, so the
        ** request is now completed.  Deallocate the transaction
        ** record.  No Response Ack should be forthcoming since the
        ** Response w/o Ack link command was sent.  If a Response-Ack
        ** is erroneously received, it will mismatch on active transaction
        ** record number and be discarded anyway.
        */
        um_DeallocateServerTransRec( upsTR );
    }
    return;
DiscardPacket:
    if( ( pTrrbl->iPort == CD_ETHERNET_PORT ) || ( pTrrbl->iPort == CD_GENERAL_PORT ) )
    {
        pTrrbl->eRequest     = TREQ_RX_DISCARD_PACKET;
        pTrrbl->xReturnQueue = GS_NO_QUEUE;
        GS_PutMsgQueue( CD_p[ pTrrbl->iPort ].xTxUnschedLoQid, pTrrbl );
    }
    else
    {
        GS_DeleteTrrblAndComBuf( pTrrbl );
    }
}

/*---------------------------------------------------------------------------
** um_ProcessReceivedUcmmPacket()
**---------------------------------------------------------------------------
*/
void    um_ProcessReceivedUcmmPacket( CD_PacketTrrblType *pTrrbl )
{
    CB_ComBufType       *pCb;
    UM_UcmmHeaderType   *pHdr;
    UINT8               bUcmmCode;
    UINT16              iUcmmRecNo;
    UINT8               bTimeout;

    /*
    ** Extract the ComBuf pointer and the UCMM header pointer from tribble.
    */
    pCb  = pTrrbl->pComBuf;
    pHdr = CB_GetDataPtrComBuf( pCb );
    /*
    ** Next, decode the UCMM header using local ComBuf buffer pointer.
    ** Extract the UCMM command code, the response timeout, and the
    ** transaction record number.
    */
    bUcmmCode   = pHdr->bLinkControl;
    bTimeout    = pHdr->bResponseTime;
    iUcmmRecNo  = UC_iTOiLe( pHdr->iTransID );
    /*
    ** Shrink the ComBuf to skip over the (now decoded) UCMM header.
    ** The combuf pointer will then point to the byte immediately
    ** following the UCMM header.  This is the first byte of the
    ** Internal Object Identifier (IOI), which happens to be the
    ** CIP Messaging Service Code.
    */
    CB_ShrinkComBuf( pCb, sizeof( UM_UcmmHeaderType ) );
    /*
    ** Switch on the type of UCMM Packet just received.
    */
    switch( bUcmmCode )
    {
        case UM_REQUEST_ACKED:                 /* Server */
        case UM_REQUEST_NO_ACK:                /* Server */
        case UM_REQUEST_NO_RETRY:              /* Server */
            um_ProcessServerRequest( pTrrbl, bUcmmCode, bTimeout, iUcmmRecNo );
            break;

        case UM_DATAGRAM:                      /* Server */
            um_ProcessServerDatagram( pTrrbl );
            break;

        case UM_RESPONSE_ACK:                  /* Server */
            um_ProcessResponseAck( pTrrbl, iUcmmRecNo );
            break;

        case UM_REQUEST_ACK:                   /* Client */
            um_ProcessRequestAck( pTrrbl, iUcmmRecNo );
            break;

        case UM_RESPONSE:                      /* Client */
            um_ProcessResponse( pTrrbl, iUcmmRecNo, 1 );
            break;

        case UM_RESPONSE_NO_ACK:               /* Client */
            um_ProcessResponse( pTrrbl, iUcmmRecNo, 0 );
            break;

        default:
            /*
            ** If an unknown UCMM link command code was received, then just discard
            ** the packet and raise a warning fault.
            */
            GS_DeleteTrrblAndComBuf( pTrrbl );
    }
}

/*---------------------------------------------------------------------------
** um_ProcessResponseAck()
**---------------------------------------------------------------------------
*/
void    um_ProcessResponseAck( CD_PacketTrrblType *pTrrbl, UINT16 iUcmmRecNo )
{
    um_TransRecPtrType upsTR;

    /*
    ** Attempt to match the Response Ack msg UCMM transaction ID
    ** with a transaction record in the active server transaction
    ** records queue.
    */
    upsTR = um_MatchServerTransRec( iUcmmRecNo, pTrrbl );
    if( upsTR.Common != NULL )
    {
        /*
        ** If UCMM Response Ack matches all of: transaction ID (and sequence
        ** n umber), source MacID, and communications port number, then check
        ** if the transaction record is in the correct state.  If the
        ** transaction record state is UM_RESPONSE_SENT then the transaction
        ** has completed and the transaction record can be deallocated.
        ** Remember to stop the transaction record timer before deallocating.
        */
        if( upsTR.Common->eState == UM_SERVER_RESPONSE_SENT )
        {
            um_StopTransRecTimer( upsTR );
            um_DeallocateServerTransRec( upsTR );
        }
    }
    else
    {
#ifdef UM_USE_DIAGNOSTIC
        UM_DiagCount.lSrvNotWaitRespAck++;
#endif
    }
    /*
    ** In either case (of match or no-match), now delete the tribble and
    ** combuf containing the received response ack UCMM packet.
    */
    GS_DeleteTrrblAndComBuf( pTrrbl );
}

/*---------------------------------------------------------------------------
** um_ProcessServerDatagram()
**---------------------------------------------------------------------------
*/
void    um_ProcessServerDatagram( CD_PacketTrrblType *pTrrbl )
{
    void                *pParam;
    MR_pFuncRoutingType pMrFunc;

    /*
    ** If UCMM Datagram, then no transaction record is needed.
    ** Indicate no return queue.  Then route the request.
    */
    pTrrbl->xReturnQueue        = GS_NO_QUEUE;
    pTrrbl->eRequest            = TREQ_RX_UNSCHEDULED_PACKET;
    pTrrbl->pTransRec           = NULL;
    pTrrbl->iExplicitMaxSize    = CD_MAX_UNSCHEDULED_DATA_SIZE;

    if( ( pParam = MR_GetMsgQueueByCombuf( pTrrbl, &pMrFunc ) ) == NULL )
    {
        pTrrbl->eStatus = MR_UNROUTABLE_PACKET;
        GS_ReturnTrrblCombuf( pTrrbl );
    }
    else
    {
        pTrrbl->eStatus = NA_SUCCESS;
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
** um_ProcessServerRequest()
**---------------------------------------------------------------------------
*/
void    um_ProcessServerRequest( CD_PacketTrrblType *pTrrbl, UINT8 bUcmmCode, UINT8 bTimeout, UINT16 iUcmmRecNo )
{
    um_TransRecPtrType  upsTR;
    CD_PacketTrrblType  *pTxTrrbl;
    void                *pParam;
    MR_pFuncRoutingType pMrFunc;
    GS_MSecType         nRespTimeout;

    if( pTrrbl->iPort == CD_ETHERNET_PORT )
    {
        upsTR.Common = NULL;
    }
    else
    {
        upsTR = um_MatchServerTransRec( iUcmmRecNo, pTrrbl );
        if( upsTR.Common != NULL )
        {
#ifdef UM_USE_DIAGNOSTIC
            UM_DiagCount.lSrvDuplicate++;
#endif
            /*
            ** If match, then this is a duplicate request.  If in the state
            ** "WAIT_FOR_RESPONSE" then send the client a Request Ack and discard
            ** the duplicate.  If in the state "RESPONSE_SENT" then the client must
            ** have missed both the Request Ack and the Response, so re-transmit
            ** the Response and discard the duplicate request packet.
            */
            if( pTrrbl->iPort == CD_CONTROLNET_PORT )
            {
                switch( upsTR.Common->eState )
                {
                    case UM_SERVER_WAIT_RESPONSE:
                        /*
                        ** If transaction record state is "WAIT_FOR_RESPONSE"
                        ** then if request was of type CN_UCMM_REQUEST then send
                        ** a UCMM ACK message.  Either way, delete the request
                        ** packet because it is a duplicate.
                        */
                        if( bUcmmCode == UM_REQUEST_ACKED )
                        {
                            um_SendUcmmLinkMsg( UM_REQUEST_ACK, upsTR.Server->iTransRecNo, upsTR.Server->iPort, upsTR.Server->lSrcMac, upsTR.Server->bFixedTag );
                        }
                        break;

                    case UM_SERVER_RESPONSE_SENT:
                        /*
                        ** If transaction record state is "response sent" then
                        ** re-transmit the response.  Also discard the duplicate
                        ** request packet when done.  The only way to get to
                        ** this state is if the original UCMM link command code
                        ** is something other than CN_UCMM_REQUEST_NO_RETRY.
                        */
                        pTxTrrbl = GS_NewTrrbl( CD_PacketTrrblType );
                        pTxTrrbl->pComBuf                   = upsTR.Server->pResponse;
                        pTxTrrbl->lMacId                    = upsTR.Server->lSrcMac;
                        pTxTrrbl->discern.Fixed.bTag        = upsTR.Server->bFixedTag;
                        pTxTrrbl->fFixed                    = TRUE;
                        pTxTrrbl->eRequest                  = TREQ_TX_FIXED_TAG;
                        pTxTrrbl->iPort                     = upsTR.Server->iPort;
                        pTxTrrbl->sMessageType.BIT.bRequest = CD_MSG_CS_RESPONSE;
                        pTxTrrbl->fOpenCIPConnection        = FALSE;
                        pTxTrrbl->fCloseCIPConnection       = FALSE;

                        CB_AttachComBuf( pTxTrrbl->pComBuf );
                        GS_PutMsgQueue( CD_p[ pTxTrrbl->iPort ].xTxUnschedLoQid, pTxTrrbl );
                        break;
                }
                goto DiscardPacket;
            }
            else
            {
                upsTR.Server->pTrrbl->pTransRec = NULL;
                um_StopTransRecTimer( upsTR );
                um_DeallocateServerTransRec( upsTR );
            }
        }
        /*
        ** If new UCMM Request (due to NO match on transaction record)
        ** then try to allocate a new server transaction record.  If none
        ** are available then NULL will be returned.  "Allocate" attaches
        ** the request tribble to the transaction record.  "Allocate" also
        ** starts the retry (or response) timer for the transaction record.
        */
        if( pTrrbl->iPort == CD_CONTROLNET_PORT )
        {
            if( bTimeout == 0 )
            {
#ifdef UM_USE_DIAGNOSTIC
                UM_DiagCount.lSrvTimeInsuffe++;
#endif
                um_AbortCountUp( &UM_ServerAbortCount[ pTrrbl->iPort ].lRequest );
                goto DiscardPacket;
            }
        }
    }
    if( bTimeout != 0 )
    {
        nRespTimeout = (GS_MSecType)( 0x08 | ( bTimeout & 0x07 ) );
        if( bTimeout >= 0x18 )
        {
            nRespTimeout <<= ( ( bTimeout >> 3 ) - 3 );
        }
        else
        {
            nRespTimeout = ( ( nRespTimeout << ( bTimeout >> 3 ) ) + 0x07 ) >> 4;
        }
        if( pTrrbl->iPort == CD_CONTROLNET_PORT )
        {
            if( nRespTimeout <= CD_p[ pTrrbl->iPort ].nUCMMTimeoutPer2 )
            {
#ifdef UM_USE_DIAGNOSTIC
                UM_DiagCount.lSrvTimeInsuffe++;
#endif
                um_AbortCountUp( &UM_ServerAbortCount[ pTrrbl->iPort ].lRequest );
                goto DiscardPacket;
            }
            nRespTimeout -= CD_p[ pTrrbl->iPort ].nUCMMTimeoutPer2;
        }
    }
    else
    {
        nRespTimeout = 0;
    }
    upsTR = um_AllocateServerTransRec( bUcmmCode, iUcmmRecNo, nRespTimeout, pTrrbl );

    if( upsTR.Common == NULL )
    {
#ifdef UM_USE_DIAGNOSTIC
        UM_DiagCount.lSrvRecOut++;
#endif
        um_AbortCountUp( &UM_ServerAbortCount[ pTrrbl->iPort ].lRequest );
        goto DiscardPacket;
    }
    /*
    ** Transaction record was allocated OK.  Send the UCMM Ack to the client if the request type is CN_UCMM_REQUEST.
    */
    if( bUcmmCode == UM_REQUEST_ACKED )
    {
        um_SendUcmmLinkMsg( UM_REQUEST_ACK, upsTR.Server->iTransRecNo, upsTR.Server->iPort, upsTR.Server->lSrcMac, upsTR.Server->bFixedTag );
    }
    /*
    ** Overwrite the request tribble request code and return queue id.  Link the transaction record to the tribble.
    */
    pTrrbl->xReturnQueue        = UM_xQid;
    pTrrbl->eRequest            = TREQ_RX_UNSCHEDULED_PACKET;
    pTrrbl->pTransRec           = (void *)upsTR.Server;
    pTrrbl->iExplicitMaxSize    = CD_MAX_UNSCHEDULED_DATA_SIZE;

    /*
    ** Next invoke the message router function to forward the received UCMM request packet to the correct object.
    */

    if( ( pParam = MR_GetMsgQueueByCombuf( pTrrbl, &pMrFunc ) ) == NULL )
    {
#ifdef UM_USE_DIAGNOSTIC
        UM_DiagCount.lSrvUnRouting++;
#endif
        pTrrbl->eStatus = MR_UNROUTABLE_PACKET;
        GS_ReturnTrrblCombuf( pTrrbl );
    }
    else
    {
        pTrrbl->eStatus = CI_GRC_SUCCESS;
        if( pMrFunc == NULL )
        {
            GS_PutMsgQueue( (GS_MsgQueueType)pParam, pTrrbl );
        }
        else
        {
            ( pMrFunc )( pParam, (GS_TrrblType *)pTrrbl );
        }
    }
    return;
DiscardPacket:
    if( ( pTrrbl->iPort == CD_ETHERNET_PORT ) || ( pTrrbl->iPort == CD_GENERAL_PORT ) )
    {
        pTrrbl->eRequest     = TREQ_RX_DISCARD_PACKET;
        pTrrbl->xReturnQueue = GS_NO_QUEUE;
        GS_PutMsgQueue( CD_p[ pTrrbl->iPort ].xTxUnschedLoQid, pTrrbl );
    }
    else
    {
        GS_DeleteTrrblAndComBuf( pTrrbl );
    }
}

/*---------------------------------------------------------------------------
** um_ProcessServerTimeout()
**---------------------------------------------------------------------------
*/
void    um_ProcessServerTimeout( um_TimeoutTrrblType *pTrrbl )
{
    um_TransRecPtrType  upsTR;
    CD_PacketTrrblType  *pTxTrrbl;

    /*
    ** Either a response or a retry timer expired.  Determine which one
    ** from the state of the transaction record that was linked to the
    ** received timeout tribble.
    */
    upsTR = pTrrbl->upsTransRec;
    /*
    ** Check for a "nullified" transaction record pointer.
    */
    if( upsTR.Server == NULL )
    {
        /*
        ** If the transaction record pointer has been nullified, then delete the timeout tribble and return.
        */
        GS_DeleteTrrbl( pTrrbl );
        return;
    }
    /*
    ** If not null, then switch on the transaction record state.
    */
    switch( upsTR.Common->eState )
    {
        case UM_SERVER_WAIT_RESPONSE:
            /*
            ** If still waiting for a response when the response timer
            ** expired, then nullify the transaction record link in the
            ** request tribble and then deallocate the transaction record.
            ** This is done because the response which may be returned later
            ** is no longer of any interest.  It is not necessary to null the
            ** transaction record pointer from inside of a critical section
            ** because transaction record pointers are private to the UCMM
            ** even though the tribbles which contain them are not.
            */
            um_AbortCountUp( &UM_ServerAbortCount[ upsTR.Server->iPort ].lTimeout );
            upsTR.Server->pTrrbl->pTransRec = NULL;
            um_DeallocateServerTransRec( upsTR );
            return;

        case  UM_SERVER_RESPONSE_SENT:
            /*
            ** Timed out waiting for a response-ack.  Check if the retry count has been exhausted.
            */
            if( ( --( upsTR.Common->iRetry ) ) )
            {
                /*
                ** If the retry count is not exhausted, retrigger the
                ** retry timer (with a re-cycled timeout tribble) and then
                ** retransmit the response packet.  Note that the timeout tribble
                ** is recycled since after processing the timeout condition, it
                ** is free and available.
                */
                GS_ReloadLinkedMsgTimer( upsTR.Common->pTimer, CD_p[ upsTR.Server->iPort ].nLinkTimeout, upsTR.Common->pToT );
                upsTR.Common->fTimerStart = TRUE;

                pTxTrrbl                            = GS_NewTrrbl( CD_PacketTrrblType );
                pTxTrrbl->pComBuf                   = upsTR.Server->pResponse;
                pTxTrrbl->lMacId                    = upsTR.Server->lSrcMac;
                pTxTrrbl->discern.Fixed.bTag        = upsTR.Server->bFixedTag;
                pTxTrrbl->fFixed                    = TRUE;
                pTxTrrbl->eRequest                  = TREQ_TX_FIXED_TAG;
                pTxTrrbl->iPort                     = upsTR.Server->iPort;
                pTxTrrbl->xCdHandle                 = upsTR.Server->xCdHandle;
                pTxTrrbl->sMessageType.BIT.bRequest = CD_MSG_CS_RESPONSE;
                pTxTrrbl->fOpenCIPConnection        = FALSE;
                pTxTrrbl->fCloseCIPConnection       = FALSE;
                CB_AttachComBuf( pTxTrrbl->pComBuf );
                GS_PutMsgQueue( CD_p[ pTxTrrbl->iPort ].xTxUnschedLoQid, pTxTrrbl );
            }
            else
            {
                /*
                ** If the retry count is exhausted, then just deallocate the transaction record.
                */
                um_DeallocateServerTransRec( upsTR );
            }
            return;
    }
}

/*---------------------------------------------------------------------------
** um_SendUcmmLinkMsg()
**---------------------------------------------------------------------------
*/
void    um_SendUcmmLinkMsg( UINT8 bUcmmCode, UINT16 iTransRecNo, UINT16 iPort, UINT32 lDestMac, UINT8 bFixedTag )
{
    CD_PacketTrrblType  *pTrrbl;
    CB_ComBufType       *pComBuf;

    /*
    ** Allocate a new ComBuf big enough for a UCMM link message.  If the
    ** allocation fails then just don't send the message right now.  The
    ** protocol will retry a little later.
    */
    if( ( pComBuf = CB_NewComBuf( UM_SIZE_ACK ) ) == NULL )
    {
        return;
    }
    /*
    ** Now, allocate a tribble for sending the UCMM link message.  If this
    ** allocation fails, a FATAL fault will occur in the GS_NewTrrbl()
    ** service (so it isn't necessary to free the ComBuf already allocated
    ** in the previous steps).
    */
    pTrrbl = GS_NewTrrbl( CD_PacketTrrblType );
    /*
    ** Attach the ComBuf to the tribble.  Load the UCMM fixed tag, destination
    ** MacId, and communications port number.
    */
    pTrrbl->pComBuf             = pComBuf;
    pTrrbl->discern.Fixed.bTag  = bFixedTag;
    pTrrbl->fFixed              = TRUE;
    pTrrbl->lMacId              = lDestMac;
    pTrrbl->iPort               = iPort;
    /*
    ** Prepend the UCMM header, setup the tribble request code, then transmit
    ** the packet - without status back.  The transmit task will delete both
    ** the ComBuf and the tribble.
    */
    um_PrependUcmmHeader( pComBuf, bUcmmCode, 0, iTransRecNo );
    pTrrbl->eRequest                    = TREQ_TX_FIXED_TAG;
    pTrrbl->sMessageType.BIT.bRequest   = CD_MSG_CS_RESPONSE;
    pTrrbl->fOpenCIPConnection          = FALSE;
    pTrrbl->fCloseCIPConnection         = FALSE;
    GS_PutMsgQueue( CD_p[ pTrrbl->iPort ].xTxUnschedLoQid, pTrrbl );
}

/*---------------------------------------------------------------------------
** um_StopTransRecTimer()
**---------------------------------------------------------------------------
*/
void    um_StopTransRecTimer( um_TransRecPtrType upsTR )
{
    um_TimeoutTrrblType *pToT;

    /*
    ** Stop the transaction record timer.  Save time remaining in the timer.
    */
    if( !upsTR.Common->fTimerStart )
    {
        return;
    }
    if( !GS_StopLinkedMsgTimer( upsTR.Common->pTimer ) )
    {
        /*
        ** The response/retry timer has expired, but the timeout tribble
        ** has not yet been de-queued.  Nullify the tribble's transaction
        ** record pointer in order to render its subsequent reception harmless.
        ** It is not necessary to null the transaction record pointer from
        ** inside of a critical section because transaction record pointers
        ** are private to the UCMM, even though the tribbles that may contain
        ** them are not.
        */
        upsTR.Common->pToT->upsTransRec.Common = NULL;
        /*
        ** Allocate a new timeout tribble.  Preserve the same tribble request
        ** code that was in the original timeout tribble (CLIENT or SERVER
        ** variant) by copying it over.
        */
        pToT = GS_NewTrrbl( um_TimeoutTrrblType );
        pToT->eRequest = upsTR.Common->pToT->eRequest;
        /*
        ** Finally, cross-link the timeout tribble to the transaction record.
        */
        upsTR.Common->pToT = pToT;
        pToT->upsTransRec = upsTR;
    }
}

/*---------------------------------------------------------------------------
** um_AbortCountUp()
**---------------------------------------------------------------------------
*/
void    um_AbortCountUp( UINT32 *plCount )
{
    UINT32  fCritSts;

    fCritSts = GS_EnterCritical();
    {
        if( *plCount < 0xffffffff )
        {
            ( *plCount )++;
        }
    }
    GS_ExitCritical( fCritSts );
}

/****************************************************************************
**
** Public Services
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
** UM_EncodeResponseTimeout()
**---------------------------------------------------------------------------
*/
UINT8   UM_EncodeResponseTimeout( GS_MSecType nTimeOut )
{
    INT16   iHighBit;
    INT16   iBit;
    UINT32  lMag;
    INT16   i;

    if( nTimeOut == 0 )
    {
        return( 0 );
    }
    if( nTimeOut >= 0xF0000000L )
    {
        return( 0xFF );
    }
    iHighBit = 0;
    iBit     = 16;
    lMag     = 1L << 16;
    for( i = 0; i < 5; i++ )
    {
        if( nTimeOut >= (GS_MSecType)lMag )
        {
            iHighBit |= iBit;
            iBit >>= 1;
            lMag <<= iBit;
        }
        else
        {
            iBit >>= 1;
            lMag >>= iBit;
        }
    }
    nTimeOut += ( 0x0FFFFFFFL >> ( 31 - iHighBit ) );
    if( iHighBit > 3 )
    {
        nTimeOut >>= iHighBit - 3;
    }
    else
    {
        nTimeOut <<= 3 - iHighBit;
    }
    return( ( iHighBit << 3 ) + nTimeOut - 8 );
}

/*---------------------------------------------------------------------------
** UM_DecodeResponseTimeout()
**---------------------------------------------------------------------------
*/
GS_MSecType UM_DecodeResponseTimeout( UINT8 bTimeout )
{
    GS_MSecType nRespTimeout;

    if( bTimeout == 0 )
    {
        return( 0 );
    }
    nRespTimeout = (GS_MSecType)( 0x08 | ( bTimeout & 0x07 ) );
    if( bTimeout >= 0x18 )
    {
        nRespTimeout <<= ( ( bTimeout >> 3 ) - 3 );
    }
    else
    {
        nRespTimeout = ( ( nRespTimeout << ( bTimeout >> 3 ) ) + 0x07 ) >> 4;
    }
    return( nRespTimeout );
}

/*---------------------------------------------------------------------------
** UM_ObjectTask()
**---------------------------------------------------------------------------
*/
TASKRETURN  UM_ObjectTask( TASKPARAM )
{
    um_TrrblPtrType upsTrrbl;

    /*
    ** Initialize the free server and client transaction records lists.
    */
    um_InitServer();
    um_InitClient();
    /*
    ** UCMM Task loop.  Keep fetching tribbles out of the request queue and
    ** process each one.  Requests into this queue may come from receiving
    ** a UCMM packet, from receiving a response message from an object, or
    ** from a timer timing out, or from the return of an unscheduled transmit
    ** tribble (in the case of client recycle type requests).  Dequeue each
    ** tribble and switch on the tribble request code.
    */

    while( 1 )
    {
        GS_MeasurePoint( CIP_TID_UM, 0xFF );
        upsTrrbl.Generic = GS_TakeMsgQueue( UM_xQid );
        GS_MeasurePoint( CIP_TID_UM, 0x00 );

        switch( upsTrrbl.Generic->eRequest )
        {
            case TREQ_RX_FIXED_TAG_PACKET:          /* Server and Client */
                /*
                ** A new UCMM packet has been received.
                */
                um_ProcessReceivedUcmmPacket( upsTrrbl.Packet );
                break;

            case TREQ_RX_UNSCHEDULED_PACKET:        /* Server */
                /*
                ** A response message was returned to the server by an object.
                ** Complete the server transaction processing steps, including
                ** transmitting the response.
                */
                um_ProcessObjectResponse( upsTrrbl.Packet );
                break;

            case TREQ_UCMM_CLIENT_REQUEST:          /* Client */
            case TREQ_UCMM_BRIDGE_REQUEST:          /* Client */
                /*
                ** This is a new client request. A recycle request indicates that
                ** originator wants the request ComBuf returned, instead of freed,
                ** when the tribble is returned.
                */
                um_ProcessClientRequest( upsTrrbl.Request );
                break;

            case TREQ_UCMM_SERVER_TIMER_EXPIRED:    /* Server */
                /*
                ** A server transaction timeout has occurred.  Complete the server
                ** transaction timeout processing steps.
                */
#ifdef UM_USE_DIAGNOSTIC
                UM_DiagCount.lSrvTimeOut++;
#endif
                um_ProcessServerTimeout( upsTrrbl.Timeout );
                break;

            case TREQ_UCMM_CLIENT_TIMER_EXPIRED:    /* Client */
                /*
                ** A client transaction timeout has occurred.  Complete the client
                ** transaction timeout processing steps.
                */
#ifdef UM_USE_DIAGNOSTIC
                UM_DiagCount.lCliTimeOut++;
#endif
                um_ProcessClientTimeout( upsTrrbl.Timeout );
                break;

            case TREQ_TX_FIXED_TAG_OVERFLOW:        /* Client */
                um_ProcessClientOverflow( upsTrrbl.Packet );
                break;

            case TREQ_RX_IM_ALIVE:                  /* Server and Client */
                um_AbortServerTransRecs( upsTrrbl.Packet->lMacId, upsTrrbl.Packet->iPort );
                GS_DeleteTrrbl( upsTrrbl.Packet );
                break;

            case TREQ_RX_DISCARD_SOCKET:            /* Client */
                um_ProcessClientDiscardSock( upsTrrbl.Disc );
                break;

            case TREQ_TX_ABORT_PACKET:              /* Client */
                um_ProcessTxAbortPacket( upsTrrbl.TxAbort );
                break;

            case TREQ_APP_OPEN:
                /*
                ** Somebody's trying to connect to us. Just say NO!
                */
                upsTrrbl.Generic->eStatus = CM_UNCONNECTABLE_OBJECT;
                GS_ReturnTrrbl( upsTrrbl.Generic );
                break;
        }
    }
}

/*---------------------------------------------------------------------------
** UM_Init()
**---------------------------------------------------------------------------
*/
void    UM_Init( AB_ParamType nParam )
{
    UINT16  i;

    switch( nParam )
    {
        case AB_CREATE_RESOURCE:
            /*
            ** Create the task.
            */
            for( i = 0 ; um_TaskSeed[ i ].xTid != GS_TID_NULL ; i++ )
            {
                GS_CreateTask( &um_TaskSeed[ i ] );
                AB_Wdt();
            }
            /*
            ** Create the event.
            */
            for( i = 0 ; um_EventSeed[ i ].xEid != GS_EID_NULL ; i++ )
            {
                GS_CreateEvent( um_EventSeed[ i ].xEid, um_EventSeed[ i ].pName );
                AB_Wdt();
            }
            break;

        case AB_INIT_RESOURCE:
            um_ServerTransRecIndex      = 0;
            um_ClientTransRecIndex      = 0;
            um_CurrentClientTransRec    = 0;
            for( i = 0 ; i <= CD_LAST_PORT ; i++ )
            {
                UM_ServerAbortCount[ i ].lRequest   = 0;
                UM_ServerAbortCount[ i ].lTimeout   = 0;
            }
            pActiveDiscardSockRec       = GS_MallocStatic( sizeof( LQ_QueueHeadNodeType ) );
            UM_xQid = GS_NewTskMsg( CIP_TID_UM, CIP_EID_UM_QUEUE );
#ifdef UM_USE_DIAGNOSTIC
            UC_SetMemWords( (UINT16 *)&UM_DiagCount, 0, sizeof( UM_DiagCountType ) >> 1 );
#endif
            break;

        case AB_START_TASK:
            for( i = 0 ; um_TaskSeed[ i ].xTid != GS_TID_NULL ; i++ )
            {
                GS_StartTask( &um_TaskSeed[ i ], NULL );
                AB_Wdt();
            }
            break;
    }
}

