/****************************************************************************
**
** File Name
** ---------
**
** UM_CLIEN.C
**
*****************************************************************************
**
** Description
** -----------
**
** This component is the Unconnected Message Manager (UCMM) Client.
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

#ifdef  BF_USE_SERVICE
#include "bf.h"         /* Buffer fragment mapper interface                */
#endif

#include "um.h"         /* UCMM public interfaces                          */
#include "cm.h"         /* Connection Manager public interfaces            */

#include "um_servr.h"   /* need access to several low level ucmm services  */
#include "um_clien.h"   /* local scope definitions for this module         */

/* --------------- CIPCore.ini-file Setting ----------------------- */
#include "def_ini_ext.h"
/* --------------- CIPCore.ini-file Setting End ------------------- */
/* debug */#include <FgwError.h>
/****************************************************************************
**
** Private Globals
**
*****************************************************************************
*/
/* --------------- CIPCore.ini-file Setting ----------------------- */
/*
um_TransRecType             *um_apsClientTransRecPtrs[ UM_UCMM_MAX_CLIENT_TRANS_RECS ];
um_ClientDiscardSockRecType um_ClientDiscardSockRec[ UM_UCMM_MAX_CLIENT_TRANS_RECS ];
*/
um_TransRecType             **um_apsClientTransRecPtrs;
um_ClientDiscardSockRecType *um_ClientDiscardSockRec;
/* --------------- CIPCore.ini-file Setting End ------------------- */

um_ClientDiscardSockRecType *pActiveDiscardSockRec;
um_ClientDiscardSockRecType *pFreeDiscardSockRec;
UINT16                      um_CurrentClientTransRec;

/****************************************************************************
**
** Private Services
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
** um_AllocateClientTransRec()
**---------------------------------------------------------------------------
*/
um_TransRecPtrType  um_AllocateClientTransRec( UM_ClientTrrblType *pReqTrrbl )
{
    um_TransRecPtrType  upsTR;
    UINT16              i;

    for( i = 0 ; i < UM_UCMM_MAX_CLIENT_TRANS_RECS ; i++ )
    {
        upsTR.Common = um_apsClientTransRecPtrs[ um_CurrentClientTransRec++ ];
        if( um_CurrentClientTransRec >= UM_UCMM_MAX_CLIENT_TRANS_RECS )
        {
            um_CurrentClientTransRec = 0;
        }
        if( upsTR.Common->eState == UM_TRANSREC_IDLE )
        {
            upsTR.Client->pReqTrrbl     = pReqTrrbl;
            upsTR.Common->iRetry        = CD_p[ pReqTrrbl->iPort ].bRetryLimit;
            upsTR.Client->iCrTransRecNo = ( pReqTrrbl->iPort == CD_CONTROLNET_PORT ) ? upsTR.Client->iCiTransRecNo : upsTR.Client->iLcTransRecNo;
            return( upsTR );
        }
    }
    upsTR.Common = NULL;
    return( upsTR );
}

/*---------------------------------------------------------------------------
** um_GetClientTransRecPtr()
**---------------------------------------------------------------------------
*/
um_TransRecPtrType  um_GetClientTransRecPtr( UINT16 iPort, UINT32 lMacId, UINT16 iUcmmRecNo )
{
    um_TransRecPtrType  upsTR;
    UINT16              iRecNo;
    UM_ClientTrrblType  *pReqTrrbl;

    if( ( iRecNo = ( iUcmmRecNo & UM_LC_TRANS_REC_MASK ) ) >= UM_UCMM_MAX_CLIENT_TRANS_RECS )
    {
        upsTR.Common = NULL;
        return( upsTR );
    }
    upsTR.Common = um_apsClientTransRecPtrs[ iRecNo ];
    if( ( upsTR.Common->eState == UM_TRANSREC_IDLE )
     || ( upsTR.Common->eState == UM_CLIENT_ABORT_MASTER_REC )
     || ( upsTR.Common->eState == UM_CLIENT_ABORT_SLAVE_REC ) )
    {
        upsTR.Common = NULL;
        return( upsTR );
    }
    pReqTrrbl = upsTR.Client->pReqTrrbl;
    if( lMacId != 0xffffffff )
    {
        if( iPort == CD_CONTROLNET_PORT )
        {
            if( pReqTrrbl->lDestMac != 0xff )
            {
                if( pReqTrrbl->lDestMac != lMacId )
                {
                    upsTR.Common = NULL;
                    return( upsTR );
                }
            }
        }
        else
        {
            if( pReqTrrbl->lDestMac != lMacId )
            {
                upsTR.Common = NULL;
                return( upsTR );
            }
        }
    }
    if( ( upsTR.Client->iCrTransRecNo != iUcmmRecNo ) || ( pReqTrrbl->iPort != iPort ) )
    {
        upsTR.Common = NULL;
        return( upsTR );
    }
    return( upsTR );
}

/*---------------------------------------------------------------------------
** um_ClientMallocDiscardSock()
**---------------------------------------------------------------------------
*/
void    um_ClientMallocDiscardSock( UINT16 iPort, UINT32 lMacId )
{
    um_ClientDiscardSockRecType *pRec;

    if( ( pRec = pFreeDiscardSockRec ) == NULL )
    {
        return;
    }
    pFreeDiscardSockRec = pRec->pNext;
    pRec->iPort     = iPort;
    pRec->lMacId    = lMacId;
    LQ_PutDoubleLinkQueue( pActiveDiscardSockRec, pRec );
}

/*---------------------------------------------------------------------------
** um_ClientFreeDiscardSock()
**---------------------------------------------------------------------------
*/
void    um_ClientFreeDiscardSock( UINT16 iPort, UINT32 lMacId )
{
    um_ClientDiscardSockRecType *pRec;

    pRec = pActiveDiscardSockRec;
    while( 1 )
    {
        if( ( pRec = pRec->pNext ) == pActiveDiscardSockRec )
        {
            return;
        }
        else
        {
            if( ( pRec->iPort == iPort ) && ( pRec->lMacId == lMacId ) )
            {
                LQ_RemoveDoubleLinkQueue( pRec );
                pRec->pNext = pFreeDiscardSockRec;
                pFreeDiscardSockRec = pRec;
                return;
            }
        }
    }
}

/*---------------------------------------------------------------------------
** um_ClientFindDiscardSock()
**---------------------------------------------------------------------------
*/
BOOL8   um_ClientFindDiscardSock( UINT16 iPort, UINT32 lMacId )
{
    um_ClientDiscardSockRecType *pRec;

    pRec = pActiveDiscardSockRec;
    while( 1 )
    {
        if( ( pRec = pRec->pNext ) == pActiveDiscardSockRec )
        {
            return( FALSE );
        }
        else
        {
            if( ( pRec->iPort == iPort ) && ( pRec->lMacId == lMacId ) )
            {
                return( TRUE );
            }
        }
    }
}

/*---------------------------------------------------------------------------
** um_ClientSetAbortSlave()
**---------------------------------------------------------------------------
*/
void    um_ClientSetAbortSlave( UM_ClientTrrblType *pMasterTrrbl, BOOL8 fTimeOut, UINT16 iExtStatus )
{
    um_TransRecPtrType  upsTR;
    UM_ClientTrrblType  *pReqTrrbl;
    UINT16              i;

    for( i = 0 ; i < UM_UCMM_MAX_CLIENT_TRANS_RECS ; i++ )
    {
        upsTR.Common = um_apsClientTransRecPtrs[ i ];
        if( ( upsTR.Common->eState != UM_TRANSREC_IDLE )
         && ( upsTR.Common->eState != UM_CLIENT_ABORT_MASTER_REC )
         && ( upsTR.Common->eState != UM_CLIENT_ABORT_SLAVE_REC ) )
        {
            pReqTrrbl = upsTR.Client->pReqTrrbl;

            if( ( pReqTrrbl->iPort == pMasterTrrbl->iPort ) && ( pReqTrrbl->lDestMac == pMasterTrrbl->lDestMac )
             && ( ( pReqTrrbl->sMessageType.BIT.bType == CD_MSG_TP_GENERAL )
               || ( pReqTrrbl->sMessageType.BIT.bType == CD_MSG_TP_UNCONNECTEDSEND ) ) )
            {
                if( fTimeOut )
                {
                    pReqTrrbl->eStatus = UM_CLIENT_RESPONSE_TIMEOUT;
                    pReqTrrbl->iExtStatus = CM_ERC_UCSEND_TIMED_OUT;
                    um_StopTransRecTimer( upsTR );
                    upsTR.Common->eState = UM_CLIENT_ABORT_SLAVE_REC;
                }
                else
                {
                    pReqTrrbl->eStatus      = UM_CLIENT_ABORT_PACKET;
                    pReqTrrbl->iExtStatus   = iExtStatus;
                    um_TransRecCleanup( upsTR, UM_TR_ABORT );
                }
            }
        }
    }
}

/*---------------------------------------------------------------------------
** um_ClientSlaveDiscardSock()
**---------------------------------------------------------------------------
*/
void    um_ClientSlaveDiscardSock( UINT16 iPort, UINT32 lMacId )
{
    um_TransRecPtrType  upsTR;
    UM_ClientTrrblType  *pReqTrrbl;
    UINT16              i;

    for( i = 0 ; i < UM_UCMM_MAX_CLIENT_TRANS_RECS ; i++ )
    {
        upsTR.Common = um_apsClientTransRecPtrs[ i ];
        if( upsTR.Common->eState == UM_CLIENT_ABORT_SLAVE_REC )
        {
            pReqTrrbl = upsTR.Client->pReqTrrbl;
            if( ( pReqTrrbl->iPort == iPort ) && ( pReqTrrbl->lDestMac == lMacId ) )
            {
                um_TransRecCleanup( upsTR, UM_TR_TIMEOUT );
            }
        }
    }
}

/*---------------------------------------------------------------------------
** um_InitClient()
**---------------------------------------------------------------------------
*/
void    um_InitClient( void )
{
    um_TransRecPtrType  upsTR;
    UINT16              i;

    pFreeDiscardSockRec = NULL;
    LQ_InitDoubleLinkQueue( pActiveDiscardSockRec );

    i = UM_UCMM_MAX_CLIENT_TRANS_RECS;
    while( i )
    {
        i--;
        upsTR = um_NewTransRec( UM_CLIENT );
        upsTR.Client->iCiTransRecNo     = i;
        upsTR.Client->iLcTransRecNo     = i;
        um_apsClientTransRecPtrs[ i ]   = upsTR.Common;

        um_ClientDiscardSockRec[ i ].pNext = pFreeDiscardSockRec;
        pFreeDiscardSockRec = &um_ClientDiscardSockRec[ i ];
    }
}

/*---------------------------------------------------------------------------
** um_ProcessClientRequest()
**---------------------------------------------------------------------------
*/
void    um_ProcessClientRequest( UM_ClientTrrblType *pReqTrrbl )
{
    um_TransRecPtrType  upsTR;
    CB_ComBufType       *pCb;
    UINT8               bUcmmCode;

    /*
    ** The client has received some sort of Request packet to send.  To start,
    ** NULL out the response ComBuf pointer in the tribble.  This way, any of
    ** the error paths through the client will return a null response pointer
    ** (we cannot count on the application to have already nulled this field).
    ** Clear out the status field as well, in case this was only partly
    ** recycled by the user.
    */
    pReqTrrbl->pResponse = NULL;
    pReqTrrbl->eStatus   = NA_SUCCESS;
    /*
    ** Extract the request ComBuf from the request tribble.
    */
    pCb = CB_TradeCheckEmptySize( pReqTrrbl->pRequest, DL_PACKET_HEADER_SIZE );
    CB_WordAlignComBuf( pCb, TRUE );
    pReqTrrbl->pRequest = pCb;
    /*
    ** There may be an UCMM override code in CD overrides. If so, use it.
    */
    if( CD_p[ pReqTrrbl->iPort ].bUcmmCodeOverRide )
    {
        pReqTrrbl->bUcmmCode = CD_p[ pReqTrrbl->iPort ].bUcmmCodeOverRide;
    }
    /*
    ** Grab the UCMM request link command code from the client request tribble.
    */
    bUcmmCode = pReqTrrbl->bUcmmCode;
    /*
    ** Check for DATAGRAM type request.
    */
    if( bUcmmCode == UM_DATAGRAM )
    {
        /*
        ** Now build a Datagram UCMM header in front of the application packet.
        ** The ControlNet International Specification for UCMM Transports
        ** specifies that the Response Timeout and Transaction/Sequence Number
        ** fields are zero for Datagram type requests.
        */
        um_PrependUcmmHeader( pCb, UM_DATAGRAM, 0, 0 );
        /*
        ** Transmit the datagram packet.
        */
        um_QueueTransmitRequest( pReqTrrbl );
        /*
        ** Delete the Request ComBuf (note if processing a "recycle" request
        ** then an extra attachment has been performed to prevent actual
        ** deletion of the request ComBuf.
        */
        CB_DeleteComBuf( pReqTrrbl->pRequest );
        /*
        ** Now, attempt to return the client request tribble to its original
        ** owner (or to delete it) as commanded by the user application.
        */
        pReqTrrbl->pRequest = NULL;
        GS_ReturnTrrbl( pReqTrrbl );
        return;
    }
    if( pReqTrrbl->nTimeout == 0 )
    {
#ifdef UM_USE_DIAGNOSTIC
        UM_DiagCount.lCliTimeInsuffe++;
#endif
        pReqTrrbl->eStatus = UM_CLIENT_RESPONSE_TIMEOUT;
        pReqTrrbl->iExtStatus = CM_ERC_UCSEND_TIMED_OUT;
        CB_DeleteComBuf( pReqTrrbl->pRequest );
        pReqTrrbl->pRequest = NULL;
        GS_ReturnTrrbl( pReqTrrbl );
        return;
    }
    if( ( ( pReqTrrbl->sMessageType.BIT.bType == CD_MSG_TP_GENERAL ) )
       || ( pReqTrrbl->sMessageType.BIT.bType == CD_MSG_TP_UNCONNECTEDSEND ) )
    {
        if( um_ClientFindDiscardSock( pReqTrrbl->iPort, pReqTrrbl->lDestMac ) )
        {
            pReqTrrbl->eStatus = UM_CLIENT_RESPONSE_TIMEOUT;
            pReqTrrbl->iExtStatus = CM_ERC_UCSEND_TIMED_OUT;
            CB_DeleteComBuf( pReqTrrbl->pRequest );
            pReqTrrbl->pRequest = NULL;
            GS_ReturnTrrbl( pReqTrrbl );
            return;
        }
    }
    /*
    ** Attempt to allocate a new client transaction record for the request.
    */
    upsTR = um_AllocateClientTransRec( pReqTrrbl );
    if( upsTR.Common == NULL )
    {
        CHECKPOINT;
        /*
        ** If the allocation failed, then return the client request tribble to the requestor with an error status.
        */
#ifdef UM_USE_DIAGNOSTIC
        UM_DiagCount.lCliRecOut++;
#endif
        pReqTrrbl->eStatus      = UM_CLIENT_ABORT_PACKET;
        pReqTrrbl->iExtStatus   = CM_ERC_NO_CM_RESOURCES;
        CB_DeleteComBuf( pReqTrrbl->pRequest );
        pReqTrrbl->pRequest = NULL;
        GS_ReturnTrrbl( pReqTrrbl );
        return;
    }
    /*
    ** Ready to roll!  Build a Request UCMM header in front of the client request ComBuf.
    */
    um_PrependUcmmHeader( pCb, bUcmmCode, UM_EncodeResponseTimeout( pReqTrrbl->nTimeout ), upsTR.Client->iCrTransRecNo );
    /*
    ** Transmit the request ComBuf.
    */
    um_QueueTransmitRequest( pReqTrrbl );
    /*
    ** Update the client transaction record state.  The client transaction
    ** record is now in the UM_CLIENT_REQUEST_SENT state, unless the UCMM
    ** link command was UM_NO_RETRY, in which case it must now be set to
    ** the UM_CLIENT_WAIT_RESPONSE state.
    */
    switch( bUcmmCode )
    {
        case UM_REQUEST_ACKED:
        case UM_REQUEST_NO_ACK:
            /*
            ** Start the retry timer.
            */
            GS_ReloadLinkedMsgTimer( upsTR.Common->pTimer, CD_p[ pReqTrrbl->iPort ].nLinkTimeout, upsTR.Common->pToT );
            upsTR.Common->fTimerStart = TRUE;
            /*
            ** Set the state to "Request-Sent".
            */
            upsTR.Common->eState = UM_CLIENT_REQUEST_SENT;
            break;

        case UM_REQUEST_NO_RETRY:
            /*
            ** If no retries, the the original request ComBuf can be deallocated right now.
            */
            CB_DeleteComBuf( pCb );
            /*
            ** Start the response timer.
            */
            GS_ReloadLinkedMsgTimer( upsTR.Common->pTimer, pReqTrrbl->nTimeout, upsTR.Common->pToT );
            upsTR.Common->fTimerStart = TRUE;
            /*
            ** Set the state to "Wait-Response".
            */
            upsTR.Common->eState = UM_CLIENT_WAIT_RESPONSE;
            break;
    }
}

/*---------------------------------------------------------------------------
** um_ProcessClientTimeout()
**---------------------------------------------------------------------------
*/
void    um_ProcessClientTimeout( um_TimeoutTrrblType *pTrrbl )
{
    um_TransRecPtrType  upsTR;
    UM_ClientTrrblType  *pReqTrrbl;
    CD_DiscardTrrblType *pDisTrrbl;

    /*
    ** Extract the transaction record pointer from the timeout tribble.
    */
    upsTR = pTrrbl->upsTransRec;
    /*
    ** If the response was previously received, then the transaction record
    ** pointer in the timeout tribble will have already been "nullified".
    ** It is necessary to check for this.  Note that timeouts of "recycle"
    ** type client requests DO NOT OCCUR in the deferred state when waiting
    ** for returned tx tribble after the response has been received.  The
    ** reason: as soon as the response is received, the timer is stopped and
    ** the transaction record is deallocated.
    */
    if( upsTR.Client == NULL )
    {
        /*
        ** If the transaction record pointer has been nullified, then
        ** delete the timeout tribble and return.
        */
        GS_DeleteTrrbl( pTrrbl );
        return;
    }
    /*
    ** If not null, then extract the original client request tribble pointer
    ** from the transaction record.
    */
    pReqTrrbl = upsTR.Client->pReqTrrbl;
    /*
    ** Either a response or a retry timer expired.  Determine which one
    ** from the state of the transaction record that was linked to the
    ** received timeout tribble.  Switch on the client transaction record
    ** state.  The states are:
    **
    ** UM_CLIENT_REQUEST_SENT   Means waiting for a request ack from server.
    **                          (a response without ack will also be accepted)
    **
    ** UM_CLIENT_WAIT_RESPONSE  Means waiting for a response msg from server.
    **
    */
    switch( upsTR.Common->eState )
    {
        case  UM_CLIENT_REQUEST_SENT:
            /*
            ** Timed out waiting for a request-ack from server.  Check if the
            ** retry count has been exhausted.
            */
            if( ( --( upsTR.Common->iRetry ) ) )
            {
                /*
                ** If the retry count is not exhausted, retrigger the
                ** retry timer (with a re-cycled timeout tribble) and then
                ** retransmit the request packet.  It is not necessary to
                ** call um_StopTransRecTimer() because a timeout tribble is
                ** being processed and it is certain that the timer expired
                ** already!  Note that the timeout tribble is recycled
                ** since, after processing the timeout condition, it is free
                ** and available.  When a timer expires the linkage between
                ** the timer block and the timeout tribble is broken, but the
                ** linkage from the transaction record to the timeout tribble
                ** is still intact (the only time this linkage gets broken is
                ** during "ToT" nullification and this is handled automatically
                ** in the function um_StopTransRecTimer() of the module UM_SERVR.C).
                */
                /*
                ** If this is a request with no ack then set the timeout
                ** to be the remainder of the response time interval.
                */
                if ( ( pReqTrrbl->bUcmmCode == UM_REQUEST_NO_ACK ) && ( upsTR.Common->iRetry == 1 ) )
                {
                    GS_ReloadLinkedMsgTimer( upsTR.Common->pTimer, pReqTrrbl->nTimeout - ( ( CD_p[ pReqTrrbl->iPort ].bRetryLimit - upsTR.Common->iRetry ) * CD_p[ pReqTrrbl->iPort ].nLinkTimeout ), upsTR.Common->pToT );
                    upsTR.Common->fTimerStart = TRUE;
                }
                else
                {
                    GS_ReloadLinkedMsgTimer( upsTR.Common->pTimer, CD_p[ pReqTrrbl->iPort ].nLinkTimeout, upsTR.Common->pToT );
                    upsTR.Common->fTimerStart = TRUE;
                }
                /*
                ** Now, queue the tribble to transmit a retry of the original request ComBuf.
                */
                um_QueueTransmitRequest( pReqTrrbl );
                return;
            }
            /*
            ** If retries have been exhausted, then done - the UCMM specification
            ** requires that this timeout status be passed up to the Application
            ** and the response (if it comes in later) will be discarded.  Also,
            ** remember to deallocate the Request ComBuf just as would have been
            ** done if a Response ComBuf had been received.
            */
            pReqTrrbl->eStatus = UM_CLIENT_RETRY_TIMEOUT;
            break;

        case  UM_CLIENT_WAIT_RESPONSE:
            /*
            ** Attempt to return the client request tribble to its original owner
            ** with an error response code (in the case of a "recycle" type
            ** request, there may still be some deferred processing, waiting for
            ** tx return tribbles to come back).
            */
            pReqTrrbl->eStatus = UM_CLIENT_RESPONSE_TIMEOUT;
        	CHECKPOINT;	/* debug */
            break;
    }
    pReqTrrbl->iExtStatus = CM_ERC_UCSEND_TIMED_OUT;

    if( ( pReqTrrbl->iPort == CD_ETHERNET_PORT )
     && ( ( pReqTrrbl->sMessageType.BIT.bType == CD_MSG_TP_GENERAL )
       || ( pReqTrrbl->sMessageType.BIT.bType == CD_MSG_TP_UNCONNECTEDSEND ) ) )
    {
        upsTR.Common->eState = UM_CLIENT_ABORT_MASTER_REC;
        um_ClientSetAbortSlave( pReqTrrbl, TRUE, 0x0000 );
        um_ClientMallocDiscardSock( pReqTrrbl->iPort, pReqTrrbl->lDestMac );

        pDisTrrbl = GS_NewTrrbl( CD_DiscardTrrblType );
        pDisTrrbl->xReturnQueue         = UM_xQid;
        pDisTrrbl->eRequest             = TREQ_RX_DISCARD_SOCKET;
        pDisTrrbl->lMacId               = pReqTrrbl->lDestMac;
        pDisTrrbl->sMessageType.BYTE    = pReqTrrbl->sMessageType.BYTE;
        pDisTrrbl->bRemainHops          = pReqTrrbl->bRemainHops;
        pDisTrrbl->pConnRecord          = pReqTrrbl->pConnRecord;
        pDisTrrbl->iCrTransRecNo        = upsTR.Client->iCrTransRecNo;
        GS_PutMsgQueue( CD_p[ pReqTrrbl->iPort ].xTxUnschedLoQid, pDisTrrbl );
    }
    else
    {
        um_TransRecCleanup( upsTR, UM_TR_TIMEOUT );
    }
}

/*---------------------------------------------------------------------------
** um_ProcessClientDiscardSock()
**---------------------------------------------------------------------------
*/
void    um_ProcessClientDiscardSock( CD_DiscardTrrblType *pTrrbl )
{
    um_TransRecPtrType  upsTR;
    UM_ClientTrrblType  *pReqTrrbl;
    UINT16              iPort;
    UINT32              lMacId;

    upsTR.Common    = um_apsClientTransRecPtrs[ pTrrbl->iCrTransRecNo & UM_LC_TRANS_REC_MASK ];
    pReqTrrbl       = upsTR.Client->pReqTrrbl;
    iPort           = pReqTrrbl->iPort;
    lMacId          = pReqTrrbl->lDestMac;
    GS_DeleteTrrbl( pTrrbl );
    um_TransRecCleanup( upsTR, UM_TR_TIMEOUT );
    um_ClientSlaveDiscardSock( iPort, lMacId );
    um_ClientFreeDiscardSock( iPort, lMacId );
}

/*---------------------------------------------------------------------------
** um_ProcessClientOverflow()
**---------------------------------------------------------------------------
*/
void    um_ProcessClientOverflow( CD_PacketTrrblType *pTrrbl )
{
    UM_UcmmHeaderType   *pHdr;
    UINT16              iUcmmRecNo;
    um_TransRecPtrType  upsTR;
    UM_ClientTrrblType  *pReqTrrbl;

    pHdr = CB_GetDataPtrComBuf( pTrrbl->pComBuf );
    iUcmmRecNo  = UC_iTOiLe( pHdr->iTransID );
    upsTR = um_GetClientTransRecPtr( pTrrbl->iPort, pTrrbl->lMacId, iUcmmRecNo );
    if( upsTR.Client == NULL )
    {
        GS_DeleteTrrblAndComBuf( pTrrbl );
        return;
    }
    pReqTrrbl = upsTR.Client->pReqTrrbl;
    pReqTrrbl->eStatus      = UM_CLIENT_ABORT_PACKET;
    pReqTrrbl->iExtStatus   = CM_ERC_NO_CM_RESOURCES;
    GS_DeleteTrrblAndComBuf( pTrrbl );
    um_TransRecCleanup( upsTR, UM_TR_ABORT );
}

/*---------------------------------------------------------------------------
** um_ProcessTxAbortPacket()
**---------------------------------------------------------------------------
*/
void    um_ProcessTxAbortPacket( UM_TxAbortTrrblType *pTrrbl )
{
	UINT16              iUcmmRecNo;
	um_TransRecPtrType  upsTR;
	UM_ClientTrrblType  *pReqTrrbl;
	UINT16              iPort;
//	UINT32              lMacId;
	UINT16              iExtStatus;

	iUcmmRecNo  = UC_iTOiLe( pTrrbl->iTransID );
	upsTR = um_GetClientTransRecPtr( pTrrbl->iPort, 0xffffffff, iUcmmRecNo );
	if( upsTR.Client == NULL )
	{
		GS_DeleteTrrbl( pTrrbl );
		return;
	}
	pReqTrrbl   = upsTR.Client->pReqTrrbl;

	iPort       = pReqTrrbl->iPort;
//	lMacId      = pReqTrrbl->lDestMac;
	iExtStatus  = pTrrbl->iExtStatus;

	if( iPort == CD_ETHERNET_PORT )
	{
		if( !pTrrbl->fSocketOpen )
		{
		    pReqTrrbl->eStatus  = UM_CLIENT_ABORT_PACKET_NO_SOCKET;
		}
		else
		{
		    pReqTrrbl->eStatus  = UM_CLIENT_ABORT_PACKET;
		}
	}
	else
	{
		pReqTrrbl->eStatus      = UM_CLIENT_ABORT_PACKET;
	}
	pReqTrrbl->iExtStatus   = iExtStatus;
	GS_DeleteTrrbl( pTrrbl );
	um_TransRecCleanup( upsTR, UM_TR_ABORT );

	if( iPort == CD_ETHERNET_PORT )
	{
		if( ( pReqTrrbl->sMessageType.BIT.bType == CD_MSG_TP_GENERAL )
		 || ( pReqTrrbl->sMessageType.BIT.bType == CD_MSG_TP_UNCONNECTEDSEND ) )
		{
		    um_ClientSetAbortSlave( pReqTrrbl, FALSE, iExtStatus );
		}
	}
}

/*---------------------------------------------------------------------------
** um_ProcessRequestAck()
**---------------------------------------------------------------------------
*/
void    um_ProcessRequestAck( CD_PacketTrrblType *pTrrbl, UINT16 iUcmmRecNo )
{
    um_TransRecPtrType  upsTR;
    UM_ClientTrrblType  *pReqTrrbl;

    /*
    ** A server request-ack message has been received.  Go lookup the corresponding client transaction record.
    */
    upsTR = um_GetClientTransRecPtr( pTrrbl->iPort, pTrrbl->lMacId, iUcmmRecNo );
    /*
    ** If the transaction record pointer is NULL, or if the transaction
    ** record state is not UM_CLIENT_REQUEST_SENT then discard the packet
    ** and exit.
    */
    if( upsTR.Common != NULL )
    {
        if( upsTR.Common->eState == UM_CLIENT_REQUEST_SENT )
        {
            /*
            ** Everything matches.  Start processing by extracting the original
            ** client request tribble pointer from client transaction record.
            */
            pReqTrrbl = upsTR.Client->pReqTrrbl;
            /*
            ** Stop the retry timer and capture the time remaining.
            */
            um_StopTransRecTimer( upsTR );
            /*
            ** Restart the transaction record timer for timing out the response
            ** using the adjusted response timeout value.
            */
            GS_ReloadLinkedMsgTimer( upsTR.Common->pTimer,
                                     pReqTrrbl->nTimeout - ( ( CD_p[ pReqTrrbl->iPort ].bRetryLimit - upsTR.Common->iRetry ) * CD_p[ pReqTrrbl->iPort ].nLinkTimeout ),
                                     upsTR.Common->pToT );
            upsTR.Common->fTimerStart = TRUE;
            /*
            ** Finally, set the transaction record state to indicate that the
            ** Request-Ack was received and the UCMM Client is now waiting for
            ** the Response to arrive.
            */
            upsTR.Common->eState = UM_CLIENT_WAIT_RESPONSE;
            /*
            ** Delete the Request ComBuf (note if processing a "recycle" request
            ** then an extra attachment has been performed to prevent actual
            ** deletion of the request ComBuf).
            */
            CB_DeleteComBuf( pReqTrrbl->pRequest );
        }
    }
    /*
    ** In all cases, discard the ACK packet.
    */
    GS_DeleteTrrblAndComBuf( pTrrbl );
}

/*---------------------------------------------------------------------------
** um_ProcessResponse()
**---------------------------------------------------------------------------
*/
void    um_ProcessResponse( CD_PacketTrrblType *pTrrbl, UINT16 iUcmmRecNo, UINT16 iSendAck )
{
    um_TransRecPtrType  upsTR;
    UM_ClientTrrblType  *pReqTrrbl;

    /*
    ** The server's response message has been received.  Recover the client
    ** transaction record pointer from the transaction record number field
    ** in the received response message.
    */
    upsTR = um_GetClientTransRecPtr( pTrrbl->iPort, pTrrbl->lMacId, iUcmmRecNo );
    /*
    ** Check if the transaction record was found.
    */
    if( upsTR.Common == NULL )
    {
        /*
        ** If the transaction record could not be found, or the sequence number
        ** did not match, or the transaction record was not in the correct
        ** state, etc. then a NULL pointer will be returned.  In all of these
        ** cases, discard the response combuf and its tribble and then exit.
        */
        GS_DeleteTrrblAndComBuf( pTrrbl );
        return;
    }
    /*
    ** Recover the pointer to the original client request tribble
    ** from the Client transaction record.
    */
    pReqTrrbl = upsTR.Client->pReqTrrbl;
    /*
    ** Connect the response combuf to the original request tribble.
    */
    pReqTrrbl->pResponse = pTrrbl->pComBuf;

#ifdef EN_USE_CLASS_1
    pReqTrrbl->iOTPort  = pTrrbl->iOTPort;
    pReqTrrbl->iTOPort  = pTrrbl->iTOPort;
    pReqTrrbl->lOTAddr  = pTrrbl->lOTAddr;
    pReqTrrbl->lTOAddr  = pTrrbl->lTOAddr;
#endif
    /*
    ** If server wants a response-ack, then send it one.
    */
    if( iSendAck )
    {
        /*
        ** Make sure to send the Response Ack message to the source MacId of
        ** the incoming response.  Do NOT send the Response Ack to the transmit
        ** address that is in the client request tribble because it may have
        ** been a BROADCAST address (for example for Keeper traffic).
        */
        um_SendUcmmLinkMsg( UM_RESPONSE_ACK, upsTR.Client->iCrTransRecNo, pReqTrrbl->iPort, pTrrbl->lMacId, pReqTrrbl->bFixedTag );
    }
    /*
    ** Start all clean-up operations now that the response processing is complete.
    **
    ** First, delete the UCMM response packet tribble just received.
    */
    GS_DeleteTrrbl( pTrrbl );
    um_TransRecCleanup( upsTR, UM_TR_RX_RESPONSE );
}

/*---------------------------------------------------------------------------
** um_QueueTransmitRequest()
**---------------------------------------------------------------------------
*/
void    um_QueueTransmitRequest( UM_ClientTrrblType *pReqTrrbl )
{
    CD_PacketTrrblType  *pTrrbl;

    /*
    ** First, allocate a tribble to transmit the request packet.
    */
    if( ( pTrrbl = GS_NewTrrbl( CD_PacketTrrblType ) ) == NULL )
    {
#ifdef UM_USE_DIAGNOSTIC
        UM_DiagCount.lCliNoSendTrrbl++;
#endif
        return;
    }
    /*
    ** Extract the request ComBuf from the request tribble.
    ** Connect the combuf to the transmit packet tribble.
    */
    pTrrbl->pComBuf     = pReqTrrbl->pRequest;
    /*
    ** Setup remaining parameters in the transmit packet tribble.
    */
    pTrrbl->iPort               = pReqTrrbl->iPort;
    pTrrbl->lMacId              = pReqTrrbl->lDestMac;
    pTrrbl->discern.Fixed.bTag  = pReqTrrbl->bFixedTag;
    pTrrbl->fFixed              = TRUE;
    pTrrbl->eRequest            = TREQ_TX_FIXED_TAG;
    pTrrbl->sMessageType.BYTE   = pReqTrrbl->sMessageType.BYTE;
    pTrrbl->bRemainHops         = pReqTrrbl->bRemainHops;
    pTrrbl->pConnRecord         = pReqTrrbl->pConnRecord;
#ifdef EN_USE_CLASS_1
    pTrrbl->iOTPort             = pReqTrrbl->iOTPort;
    pTrrbl->iTOPort             = pReqTrrbl->iTOPort;
    pTrrbl->lOTAddr             = pReqTrrbl->lOTAddr;
    pTrrbl->lTOAddr             = pReqTrrbl->lTOAddr;
#endif
    pTrrbl->lConnectTimeout     = pReqTrrbl->lUserTimeout;
    pTrrbl->fOpenCIPConnection  = FALSE;
    pTrrbl->fCloseCIPConnection = FALSE;
    /*
    ** Perform an extra attachment to the request ComBuf so that transmit
    ** retries are possible.  The original request ComBuf is finally freed
    ** exactly when:
    */
    CB_AttachComBuf( pReqTrrbl->pRequest );
    /*
    ** Queue the transmit tribble which has now been set up.
    */
    GS_PutMsgQueue( CD_p[ pTrrbl->iPort ].xTxUnschedLoQid, pTrrbl );

}

/*---------------------------------------------------------------------------
** um_TransRecCleanup()
**---------------------------------------------------------------------------
*/
void    um_TransRecCleanup( um_TransRecPtrType upsTR, um_CleanupType eCalledFrom )
{
    UM_ClientTrrblType  *pReqTrrbl;

    /*
    ** Extract client request tribble pointer from client transrec.
    */
    pReqTrrbl = upsTR.Client->pReqTrrbl;
    /*
    ** All (or enough) requests and/or responses are in, so do final cleanup:
    */
    if( eCalledFrom != UM_TR_TIMEOUT )
    {
        /*
        ** As soon as possible, stop the client transaction record timer
        ** (the stop timer service takes care of the race condition and
        ** performs Timeout Tribble, or "ToT", nullification").  Note
        ** that ALL non-idle transaction records have an active timer
        ** associated with them.
        */
        um_StopTransRecTimer( upsTR );
    }
    if( upsTR.Common->eState == UM_CLIENT_REQUEST_SENT )
    {
        /*
        ** If still waiting for a request ack, then delete the original
        ** request ComBuf.
        ** Note if processing a "recycle" request
        ** then an extra attachment has been performed to prevent actual
        ** deletion of the request ComBuf.  These actions are
        ** the same as those performed when a request "ACK" is received from
        ** a UCMM server.
        */
        CB_DeleteComBuf( pReqTrrbl->pRequest );
    }
    /*
    ** Next, deallocate the client transaction record.  This will
    ** automatically increment the transaction sequence number and will result
    ** in any late response being discarded due to sequence number mismatch.
    */
    upsTR.Common->eState        = UM_TRANSREC_IDLE;
    upsTR.Client->iCiTransRecNo += UM_CI_SEQ_NO_INCR;
    upsTR.Client->iLcTransRecNo += UM_LC_SEQ_NO_INCR;
    /*
    ** Now attempt to return the client request tribble to its original owner.
    */
    pReqTrrbl->pRequest = NULL;
    GS_ReturnTrrbl( pReqTrrbl );
}

