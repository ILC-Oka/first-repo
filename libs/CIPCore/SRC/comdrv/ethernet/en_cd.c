/****************************************************************************
**
** File Name
** ---------
**
** EN_CD.C
**
*****************************************************************************
**
** Description
** -----------
**
** TCPIP version of the device independent communications services.
** The device independent CD interface shields the upper level software
** from any device specific details.
**
*****************************************************************************
*/
/****************************************************************************
**
** (C)  Copyright OMRON Corporation 2001 : All Rights Reserved
**
*****************************************************************************
*/
#include <stdio.h>
#include <stdlib.h>		//rand(), srand()
#ifdef NB_V1
#include <arpa/inet.h>  // htonl/htons の定義を含む
#endif
#include "CiComm.h"
#include "eusvc.h"

#include "ab.h"         /* basic services API public interfaces            */
#include "gs.h"         /* General Services                                */
#include "cb.h"         /* ComBuf support                                  */
#include "ci.h"         /* General ControlNet definitions                  */
#include "cd.h"         /* Communications Device public interfaces         */
#include "um.h"         /* UCMM Client request interfaces                  */

#ifdef  BF_USE_SERVICE
#include "bf.h"         /* Buffer fragment mapper interface                */
#endif

#include "cm.h"         /* Connection Manager public interfaces            */
#include "en.h"         /* Ethernet backplane CD public interfaces         */

#ifdef  TN_USE_SERVICE
#include "tn.h"         /* Tag name server Object public interfaces        */
#endif

#include "tp.h"         /* TCP/IP interface public interfaces              */
#ifdef  EN_USE_CLASS_1
#include "er.h"         /* Ethernet real-time driver public interfaces     */
#endif
#include "en_sock.h"
#include "en_encap.h"
#include "en_cd.h"

/* --------------- CIPCore.ini-file Setting ----------------------- */
#include "def_ini_ext.h"
/* --------------- CIPCore.ini-file Setting End ------------------- */

/* extern   INT16   PLC_HNC_GetHandleNumber( UINT16 iInstance, UINT16 *piHandleNumber ); */

/****************************************************************************
**
** Public Globals
**
*****************************************************************************
*/
extern  ENCAP_OBJ_TARGET    list_target_data;
extern  CPFHDR              cpfhdr_tmpl;

/* --------------- CIPCore.ini-file Setting ----------------------- */
/*
extern  PKTBUF              sPktbufTable[ PKTBUF_TBL_MAX ];
*/
extern  PKTBUF              *sPktbufTable;
/* --------------- CIPCore.ini-file Setting End ------------------- */

extern  PKTBUF              *psFreePktbufRecs;
extern  UINT32              lEnBroadcastIpAddr;

en_DataType                 en_s;
EN_StateType                EN_eEnState = EN_STATE_INIT;
BOOL8                       EN_fTxRun = FALSE;
BOOL8                       en_fTxCurrentMode = FALSE;

/****************************************************************************
**
** Private Globals
**
*****************************************************************************
*/
/* --------------- CIPCore.ini-file Setting ----------------------- */
/*
en_EncapTaskInfoType        en_EncapTaskInfo[ EN_MAX_TCP_SOCKETS ];
*/
en_EncapTaskInfoType        *en_EncapTaskInfo;
/* --------------- CIPCore.ini-file Setting End ------------------- */

en_EncapTaskInfoType        en_UDPTaskInfo;

#ifdef EN_USE_CLASS_1
/* --------------- CIPCore.ini-file Setting ----------------------- */
/*
en_SchTxListEntryType       en_SchTxListRecs[ CD_NUM_CLASS_1 ];
*/
en_SchTxListEntryType       *en_SchTxListRecs;
/* --------------- CIPCore.ini-file Setting End ------------------- */

#ifdef  EN_USE_REAL_UDP
en_SchTxWaitInfoType        en_SchTxWaitRpi;
#endif
#endif

/* --------------- CIPCore.ini-file Setting ----------------------- */
GS_TaskSeedType         en_TaskSeed[] =
{
    { CIP_TID_EN_CD_CONFIG,       (GS_TaskFuncType)EN_CD_ConfigTask,           0, CIP_STK_EN_CD_CONFIG,     "CIP_EN_CD_CONFIG_TASK"        },
    { CIP_TID_EN_CD_TX_UNSCH,     (GS_TaskFuncType)EN_CD_TxUnscheduledTask,    0, CIP_STK_EN_CD_TX_UNSCH,   "CIP_EN_CD_TX_UNSCH_TASK"      },
    { CIP_TID_EN_CD_PASSIVE_WAIT, (GS_TaskFuncType)en_cd_PassiveWaitTask,      0, CIP_STK_EN_CD_PASSIVE_WAIT,"CIP_EN_CD_PASSIVE_WAIT_TASK" },
    { CIP_TID_EN_CD_OUTGOING,     (GS_TaskFuncType)en_cd_MngOutgoingEncapTask, 0, CIP_STK_EN_CD_OUTGOING,   "CIP_EN_CD_OUTGOING_TASK"      },
    { CIP_TID_EN_CD_UDP_RECV,     (GS_TaskFuncType)en_cd_UDPRecvTask,          0, CIP_STK_EN_CD_UDP_RECV,   "CIP_EN_CD_UDP_RECV_TASK"      },
    { CIP_TID_EN_CD_UDP_SEND,     (GS_TaskFuncType)en_cd_UDPSendTask,          0, CIP_STK_EN_CD_UDP_SEND,   "CIP_EN_CD_UDP_SEND_TASK"      },
#ifdef EN_USE_CLASS_1
#ifdef EN_USE_REAL_UDP
    { CIP_TID_EN_CD_CLASS1_SEND,  (GS_TaskFuncType)EN_CD_RealRPITxTask,        0, CIP_STK_EN_CD_CLASS1_SEND, "CIP_EN_CD_CLASS1_SEND_TASK"  },
#else
    { CIP_TID_EN_CD_CLASS1_RECV,  (GS_TaskFuncType)en_cd_Class1RecvTask,       0, CIP_STK_EN_CD_CLASS1_RECV,  "CIP_EN_CD_CLASS1_RECV_TASK" },
    { CIP_TID_EN_CD_CLASS1_SEND,  (GS_TaskFuncType)EN_CD_SockAPITxTask,        0, CIP_STK_EN_CD_CLASS1_SEND,  "CIP_EN_CD_CLASS1_SEND_TASK" },
#endif
#endif
    { GS_TID_NULL, NULL, 0, 0, ""  }
};
/* --------------- CIPCore.ini-file Setting End ------------------- */

/* --------------- CIPCore.ini-file Setting ----------------------- */
/*
GS_TaskSeedType     en_TCPRecvTask[ EN_MAX_TCP_SOCKETS ];
GS_TaskSeedType     en_TCPSendTask[ EN_MAX_TCP_SOCKETS ];
*/
GS_TaskSeedType     *en_TCPRecvTask;
GS_TaskSeedType     *en_TCPSendTask;
/* --------------- CIPCore.ini-file Setting End ------------------- */

const   GS_EventSeedType        en_EventSeed[] =
{
    { CIP_EID_EN_CD_TX_UNSCH_QUEUE,         "CIP_EN_CD_TX_UNSCH_QUEUE_Event"        },
    { CIP_EID_EN_CD_CONFIG_QUEUE,           "CIP_EN_CD_CONFIG_QUEUE_Event"          },
#ifdef EN_USE_CLASS_1
#ifdef EN_USE_REAL_UDP
    { CIP_EID_EN_CD_RPI_TX,                 "CIP_EN_CD_RPI_TX_Event"                },
#endif
#endif
    { GS_EID_NULL,  ""  }
};

const   GS_SemaphoreSeedType    en_SemaphoreSeed[] =
{
    { CIP_SID_EN_SOCKET,        "CIP_EN_SOCKET_Sem" },
    { CIP_SID_EN_USE_TCP_COUNT, "CIP_SID_EN_USE_TCP_COUNT_Sem" },
    { GS_SID_NULL,  ""  }
};

const   GS_MsgBoxSeedType       en_MsgBoxSeed[] =
{
    { CIP_MID_EN_OUT_GOING_ENCAP,   "CIP_EN_OUT_GOING_ENCAP_Mbox"   },
    { CIP_MID_EN_CD_UDP_SEND,       "CIP_EN_CD_UDP_SEND_Mbox"       },
    { GS_MID_NULL,  ""  }
};

/* --------------- CIPCore.ini-file Setting ----------------------- */
/*
static  char    recv_task_name  [ EN_MAX_TCP_SOCKETS ][ 32 ];
static  char    send_task_name  [ EN_MAX_TCP_SOCKETS ][ 32 ];
static  char    event_name      [ EN_MAX_TCP_SOCKETS ][ 32 ];
static  char    recv_mbox_name  [ EN_MAX_TCP_SOCKETS ][ 32 ];
static  char    send_mbox_name  [ EN_MAX_TCP_SOCKETS ][ 32 ];
static  char    tmp_mbox_name   [ EN_MAX_TCP_SOCKETS ][ 32 ];
static  char    start_mbox_name [ EN_MAX_TCP_SOCKETS ][ 32 ];
*/
char    **recv_task_name;
char    **send_task_name;
char    **event_name;
char    **recv_mbox_name;
char    **send_mbox_name;
char    **tmp_mbox_name;
char    **start_mbox_name;
/* --------------- CIPCore.ini-file Setting End ------------------- */

/****************************************************************************
**
** Private Services
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
** en_AllocateTaskRecs()
**---------------------------------------------------------------------------
*/
en_EncapTaskInfoType    *en_AllocateTaskRecs( void )
{
    en_EncapTaskInfoType    *pTaskRec;

    if( ( pTaskRec = en_s.psFreeEncapTaskRecs ) == NULL )
    {
        CHECKPOINT;
        return( NULL );
    }
    en_s.psFreeEncapTaskRecs = pTaskRec->pNext;
    return( pTaskRec );
}

/*---------------------------------------------------------------------------
** en_DeallocateTaskRecs()
**---------------------------------------------------------------------------
*/
void    en_DeallocateTaskRecs( en_EncapTaskInfoType *pTaskRec )
{
    pTaskRec->pNext = en_s.psFreeEncapTaskRecs;
    en_s.psFreeEncapTaskRecs = pTaskRec;
}

/*---------------------------------------------------------------------------
** en_cd_TxFixedTagPacket()
**---------------------------------------------------------------------------
*/
void    en_cd_TxFixedTagPacket( CD_PacketTrrblType *pTrrbl )
{
    UINT16              iSize;
    PKTBUF              *psPktbuf;
    EnCdMessageType     *pEnCdMessage;
    UM_UcmmHeaderType   *pUcmmHeader;
    UINT32              lRespTimeout;
    CD_PacketTrrblType  *pTrrblCopy;
    UINT32              fCritSts;
    ECE                 *pECE;

    pUcmmHeader = (UM_UcmmHeaderType *)CB_GetDataPtrComBuf( pTrrbl->pComBuf );
    /*
    ** We only accept packets with an open socket.  If the application wants to
    ** send packets to its own node, let it open a socket to it
    */
    if( pUcmmHeader->bLinkControl != UM_REQUEST_NO_RETRY )
    {
        /*
        ** This request originated from a client on another machine.  Lookup the correct
        ** information so we can send the buffer out. Collect the header information for
        ** the packet from the tribble. This gets loaded into the buffer ahead of the packet.
        **
        ** Recover the pointer to the original message and insure non-zero!
        */
        if( ( psPktbuf = pTrrbl->xCdHandle ) == NULL )
        {
            CB_DeleteComBuf( pTrrbl->pComBuf );
            pTrrbl->pComBuf = NULL;
            return;
        }
        if( psPktbuf->sEce.sAddr.sin_addr.s_addr == CD_p[ CD_ETHERNET_PORT ].lMacId )
        {
            /*
            ** Allocate a trrbl & combuf from memory
            */
            pTrrblCopy = GS_NewTrrbl( CD_PacketTrrblType );
            pTrrblCopy->pComBuf         = pTrrbl->pComBuf;
            pTrrbl->pComBuf             = NULL;
            /*
            ** Save the original message, which also has ece context which we will use for the reply
            */
            pTrrblCopy->iPort               = pTrrbl->iPort;
            pTrrblCopy->lMacId              = pTrrbl->lMacId;
            pTrrblCopy->discern.Fixed.bTag  = pTrrbl->discern.Fixed.bTag;
            pTrrblCopy->fFixed              = pTrrbl->fFixed;
            pTrrblCopy->iTransport          = 0;
            pTrrblCopy->xReturnQueue        = CD_p[ CD_ETHERNET_PORT ].xTxUnschedLoQid;
            pTrrblCopy->eRequest            = TREQ_RX_FIXED_TAG_PACKET;
            pTrrblCopy->fOpenCIPConnection  = pTrrbl->fOpenCIPConnection;
            pTrrblCopy->fCloseCIPConnection = pTrrbl->fCloseCIPConnection;

            GS_PutMsgQueue( UM_xQid, pTrrblCopy );
            en_cd_PktbufFree( psPktbuf );
            return;
        }
        pEnCdMessage = (EnCdMessageType *)GS_Malloc( sizeof( EnCdMessageType ) );
        pEnCdMessage->lMsghead  = 0;
        pEnCdMessage->lDestHost = 0;
        /*
        ** setup the SockAddr Info Data types in the packet addenda if needed
        */
#ifdef EN_USE_CLASS_1
        psPktbuf->sEce.sSa.sReceive.sin_port            = pTrrbl->iOTPort;
        psPktbuf->sEce.sSa.sReceive.sin_addr.s_addr     = pTrrbl->lOTAddr;
        psPktbuf->sEce.sSa.sTransmit.sin_port           = pTrrbl->iTOPort;
        psPktbuf->sEce.sSa.sTransmit.sin_addr.s_addr    = pTrrbl->lTOAddr;
#endif
        en_cd_SetSocketAddresses( psPktbuf, &psPktbuf->sEce.sSa );
        /*
        ** msg should still have the original command, and options (both in host order) in it.
        ** Context is also preserved, though the order was never changed
        */
        CB_ShrinkComBuf( pTrrbl->pComBuf, sizeof( UM_UcmmHeaderType ) );

        iSize = CB_GetDataSizeComBuf( pTrrbl->pComBuf );
        psPktbuf->sEncap.sPkt_tag.sTag.iTag_length = iSize;
        psPktbuf->lLength = iSize;
        /*
        ** Instead of copying the data to a new buffer, just attach the combuff and send it to the transmission task
        */
        psPktbuf->pData = pTrrbl->pComBuf->pData;   /* point the datapointer to the combuffer */
        psPktbuf->pCb   = pTrrbl->pComBuf;
        pEnCdMessage->Command       = SENDCOMMBUF;  /* Send the attached message using a combuf */
        pEnCdMessage->pS.PacketBuf  = psPktbuf;     /* Tcpip message to be sent.  It will be deleted by the send task */
        pEnCdMessage->lConnectTimeout   = pTrrbl->lConnectTimeout;
        /*
        ** Send to queue the message at the send task, or the management task depending on connection state
        */
        fCritSts = GS_EnterCritical();
        if( en_cd_SendEceUseAndUniCheck( &psPktbuf->sEce ) )
        {
            /* Check CIP Connection is opened or not */
            if( pTrrbl->fOpenCIPConnection == TRUE )
            {
                pECE = (ECE *)psPktbuf->sEce.pEceAddress;
                GS_GetSemaphore( CIP_SID_EN_USE_TCP_COUNT );
                {
                    pECE->lUseCount++;      /* Count CIP Connections */
                }
                GS_PutSemaphore( CIP_SID_EN_USE_TCP_COUNT );
            }
            if( GS_SendMessageIsr( psPktbuf->sEce.pTaskRec->xSendMid, pEnCdMessage ) != GS_OK )
            {
                CD_AbortCountUp( &CD_p[ CD_ETHERNET_PORT ].lCipAbortTx );
                GS_ExitCritical( fCritSts );
                CB_DeleteComBuf( pEnCdMessage->pS.PacketBuf->pCb );
                en_cd_PktbufFree( pEnCdMessage->pS.PacketBuf );
                GS_Free( pEnCdMessage );
            }
            else
            {
                if( pTrrbl->fCloseCIPConnection == TRUE )
                {
                    pECE = (ECE *)psPktbuf->sEce.pEceAddress;
                    en_cd_CloseEceCrit( pECE, FALSE );
                }
                GS_ExitCritical( fCritSts );
            }
        }
        else
        {
            GS_ExitCritical( fCritSts );
            CB_DeleteComBuf( pEnCdMessage->pS.PacketBuf->pCb );
            en_cd_PktbufFree( pEnCdMessage->pS.PacketBuf );
            GS_Free( pEnCdMessage );
        }
    }
    else
    {
        /*
        ** Message is originating on this board.  Allocate message dynamically
        */
        if( ( psPktbuf = en_cd_PktbufAlloc() ) == NULL )
        {
            /*
            ** We haven't enough memory to get this message.  Don't fatal because we may recover.
            */
            if( pTrrbl->sMessageType.BIT.bRequest != CD_MSG_CS_REQUEST )
            {
                CB_DeleteComBuf( pTrrbl->pComBuf );
                pTrrbl->pComBuf = NULL;
            }
            else
            {
                pTrrblCopy = GS_NewTrrbl( CD_PacketTrrblType );
                *pTrrblCopy = *pTrrbl;
                pTrrbl->pComBuf             = NULL;
                pTrrblCopy->eRequest        = TREQ_TX_FIXED_TAG_OVERFLOW;
                pTrrblCopy->xReturnQueue    = GS_NO_QUEUE;
                GS_PutMsgQueue( UM_xQid, pTrrblCopy );
            }
            return;
        }
        if( pTrrbl->lMacId == CD_p[ CD_ETHERNET_PORT ].lMacId )
        {
            psPktbuf->sEce.sAddr.sin_addr.s_addr        = CD_p[ CD_ETHERNET_PORT ].lMacId;
            psPktbuf->sEncap.sHdr.alEncaph_context[ 1 ] = ( UINT32 )pUcmmHeader->iTransID;
            /*
            ** Allocate a trrbl & combuf from memory
            */
            pTrrblCopy = GS_NewTrrbl( CD_PacketTrrblType );
            pTrrblCopy->pComBuf         = pTrrbl->pComBuf;
            pTrrbl->pComBuf             = NULL;
            /*
            ** Save the original message, which also has ece context which we will use for the reply
            */
            pTrrblCopy->iPort               = pTrrbl->iPort;
            pTrrblCopy->lMacId              = pTrrbl->lMacId;
            pTrrblCopy->discern.Fixed.bTag  = pTrrbl->discern.Fixed.bTag;
            pTrrblCopy->fFixed              = pTrrbl->fFixed;
            pTrrblCopy->iTransport          = 0;
            pTrrblCopy->xReturnQueue        = CD_p[ CD_ETHERNET_PORT ].xTxUnschedLoQid;
            pTrrblCopy->eRequest            = TREQ_RX_FIXED_TAG_PACKET;
            pTrrblCopy->xCdHandle           = psPktbuf;
            pTrrblCopy->fOpenCIPConnection  = pTrrbl->fOpenCIPConnection;
            pTrrblCopy->fCloseCIPConnection = pTrrbl->fCloseCIPConnection;
            GS_PutMsgQueue( UM_xQid, pTrrblCopy );
            return;
        }
        /*
        ** Transfer host name in case we need to connect. Send this message on to the management task.
        ** Depending on whether this host has a session set up or not, we may need to do a lot of pre-processing.
        */
        pEnCdMessage = (EnCdMessageType *)GS_Malloc( sizeof( EnCdMessageType ) );
        pEnCdMessage->lMsghead  = 0;
        pEnCdMessage->lDestHost = pTrrbl->lMacId;

        psPktbuf->sEncap.sHdr.iEncaph_command       = ENCAP_CMD_SEND_RRDATA;
        psPktbuf->sEncap.sHdr.lEncaph_session       = 0;
        psPktbuf->sEncap.sHdr.lEncaph_status        = 0;
        psPktbuf->sEncap.sHdr.lEncaph_opt           = 0;
        psPktbuf->sEncap.sDt_hdr.lDt_target         = 0;
        lRespTimeout = (UINT32)UM_DecodeResponseTimeout( pUcmmHeader->bResponseTime );
        lRespTimeout = ( lRespTimeout + 999 ) / 1000;
        if( lRespTimeout > 0x0000ffff )
        {
            lRespTimeout = 0x0000ffff;
        }
        psPktbuf->sEncap.sDt_hdr.iDt_timeout        = (UINT16)lRespTimeout;
        psPktbuf->sEncap.sAdr_tag.sTag.iTag_length  = 0;
        psPktbuf->sEncap.sAdr_tag.sTag.iTag_type    = 0;
        psPktbuf->sEncap.sObj_list.iO_count         = 2; /* Address and unconnected message only */
        psPktbuf->sEncap.sPkt_tag.sTag.iTag_type    = CPF_TAG_PKT_UCMM;
        psPktbuf->sEncap.lValid                     = PKTBUF_ENCAPV_DT  |   /* Data transfer field is valid */
                                                      PKTBUF_ENCAPV_OBJ |   /* Object list field is valid   */
                                                      PKTBUF_ENCAPV_ADR |   /* CPF Address tag is valid     */
                                                      PKTBUF_ENCAPV_PKT;    /* CPF packet tag is valid      */
        /*
        ** Decided not to save the Cd Packet tribble handle in the context.  This would have
        ** required us to save the tribble, and then create some way of recovering the tribbles
        ** should the return message not be sent.  Instead we will only save the xUmHandle in the
        ** context and let the UCMM worry about how to handle unreturned responses
        */
        psPktbuf->sEncap.sHdr.alEncaph_context[ 1 ] = ( UINT32 )pUcmmHeader->iTransID;
        /*
        ** Encode our IP address into the 0 context field.  This will help
        ** determine that the incoming message is a reply to us and not an
        ** illegal request from an originator coming in on the wrong socket.
        */
        psPktbuf->sEncap.sHdr.alEncaph_context[ 0 ] = list_target_data.sS.s_sock.lSin_addr;
        /*
        ** setup the SockAddr Info Data types in the packet addenda if needed
        */
#ifdef EN_USE_CLASS_1
        psPktbuf->sEce.sSa.sReceive.sin_port            = pTrrbl->iOTPort;
        psPktbuf->sEce.sSa.sReceive.sin_addr.s_addr     = pTrrbl->lOTAddr;
        psPktbuf->sEce.sSa.sTransmit.sin_port           = pTrrbl->iTOPort;
        psPktbuf->sEce.sSa.sTransmit.sin_addr.s_addr    = pTrrbl->lTOAddr;
#endif
        en_cd_SetSocketAddresses( psPktbuf, &psPktbuf->sEce.sSa );
        /*
        ** msg should still have the original command, and options (both in host order) in it.
        ** Context is also preserved, though the order was never changed
        */
        CB_ShrinkComBuf( pTrrbl->pComBuf, sizeof( UM_UcmmHeaderType ) );

        iSize = CB_GetDataSizeComBuf( pTrrbl->pComBuf );
        psPktbuf->sEncap.sPkt_tag.sTag.iTag_length = iSize;
        psPktbuf->lLength = iSize;
        /*
        ** Instead of copying the data to a new buffer, just attach the combuff and send it to the transmission task
        */
        psPktbuf->pData = pTrrbl->pComBuf->pData;
        psPktbuf->pCb   = pTrrbl->pComBuf;
        pEnCdMessage->Command           = SENDCOMMBUF;
        pEnCdMessage->pS.PacketBuf      = psPktbuf;
        pEnCdMessage->sMessageType.BYTE = pTrrbl->sMessageType.BYTE;
        pEnCdMessage->bRemainHops       = pTrrbl->bRemainHops;
        pEnCdMessage->lConnectTimeout   = pTrrbl->lConnectTimeout;
        /*
        ** Send to queue the message at the send task, or the management task depending on connection state
        */
        if( GS_SendMessage( CIP_MID_EN_OUT_GOING_ENCAP, pEnCdMessage ) != GS_OK )
        {
            if( pTrrbl->sMessageType.BIT.bRequest != CD_MSG_CS_REQUEST )
            {
                CD_AbortCountUp( &CD_p[ CD_ETHERNET_PORT ].lCipAbortTx );
                CB_DeleteComBuf( pTrrbl->pComBuf );
                pTrrbl->pComBuf = NULL;
                en_cd_PktbufFree( psPktbuf );
                GS_Free( pEnCdMessage );
            }
            else
            {
                en_cd_PktbufFree( psPktbuf );
                GS_Free( pEnCdMessage );
                CB_ExpandComBuf( pTrrbl->pComBuf, sizeof( UM_UcmmHeaderType ) );
                pTrrblCopy = GS_NewTrrbl( CD_PacketTrrblType );
                *pTrrblCopy = *pTrrbl;
                pTrrbl->pComBuf = NULL;
                pTrrblCopy->eRequest        = TREQ_TX_FIXED_TAG_OVERFLOW;
                pTrrblCopy->xReturnQueue    = GS_NO_QUEUE;
                GS_PutMsgQueue( UM_xQid, pTrrblCopy );
            }
        }
    }
}

/*---------------------------------------------------------------------------
** en_cd_RxDiscardPacket()
**---------------------------------------------------------------------------
*/
void    en_cd_RxDiscardPacket( CD_PacketTrrblType *pTrrbl )
{
    PKTBUF  *psPktbuf;

    if( pTrrbl->pComBuf != NULL )
    {
        CB_DeleteComBuf( pTrrbl->pComBuf );
    }
    if( ( psPktbuf = pTrrbl->xCdHandle ) != NULL )
    {
        en_cd_PktbufFree( psPktbuf );
    }
}

/*---------------------------------------------------------------------------
** en_cd_RxDiscardSocket()
**---------------------------------------------------------------------------
*/
void    en_cd_RxDiscardSocket( CD_DiscardTrrblType *pTrrbl )
{
    EnCdMessageType *pEnCdMessage;


    pTrrbl->eStatus = NA_SUCCESS;
    if( pTrrbl->lMacId == CD_p[ CD_ETHERNET_PORT ].lMacId )
    {
        GS_ReturnTrrbl( pTrrbl );
        return;
    }
    pEnCdMessage = (EnCdMessageType *)GS_Malloc( sizeof( EnCdMessageType ) );
    pEnCdMessage->lMsghead          = 0;
    pEnCdMessage->Command           = CLOSECONNECTION_FROM_AP;
    pEnCdMessage->lDestHost         = pTrrbl->lMacId;
    pEnCdMessage->pS.pTrrbl         = pTrrbl;
    pEnCdMessage->sMessageType.BYTE = pTrrbl->sMessageType.BYTE;
    pEnCdMessage->bRemainHops       = pTrrbl->bRemainHops;

    if( GS_SendMessage( CIP_MID_EN_OUT_GOING_ENCAP, pEnCdMessage ) != GS_OK )
    {
        GS_ReturnTrrbl( pTrrbl );
        GS_Free( pEnCdMessage );
    }
}

/*---------------------------------------------------------------------------
** en_cd_ConnectCheck()
**---------------------------------------------------------------------------
*/
void    en_cd_ConnectCheck( void )
{
    EnCdMessageType *pEnCdMessage;
    ECE             *psEce;
    UINT32          fCritSts;
    UINT32          i;
FILE *fp;

    for( i = 0 ; i < en_s.lConCheckCounter ; i++ )
    {
        if( en_s.iConCheckIndex < EN_MAX_OUTGOING_CONNECTIONS )
        {
            psEce = &sOutHostList[ en_s.iConCheckIndex ];
        }
        else
        {
            psEce = &sIncHostList[ en_s.iConCheckIndex - EN_MAX_OUTGOING_CONNECTIONS ];
        }
        fCritSts = GS_EnterCritical();
        {
            if( psEce->lUse == ECE_USE_CONNECT )
            {
                if( psEce->lState >= ECE_STATE_CONNECTED )
                {
                    if( !psEce->fActTimerSet )
                    {
                        psEce->fActTimerSet = TRUE;
                        pEnCdMessage = (EnCdMessageType *)GS_MallocCriti( sizeof( EnCdMessageType ) );
                        pEnCdMessage->lMsghead      = 0;
                        pEnCdMessage->Command       = ACTIVE_CHECK;
                        pEnCdMessage->pS.PacketBuf  = NULL;
                        if( GS_SendMessageIsr( psEce->pTaskRec->xSendMid, pEnCdMessage ) != GS_OK )
                        {
                            psEce->fActTimerSet = FALSE;
                            GS_FreeCriti( pEnCdMessage );
                        }
                    }
                }
            }
        }
        GS_ExitCritical( fCritSts );
        en_s.iConCheckIndex++;
        if( en_s.iConCheckIndex >= ( EN_MAX_OUTGOING_CONNECTIONS + EN_MAX_INCOMING_CONNECTIONS ) )
        {
            en_s.iConCheckIndex = 0;
        }
    }

    GS_RestartBitMsgTimer( en_s.xConCheckTimer );
}

#ifdef  EN_USE_CLASS_1
/*---------------------------------------------------------------------------
** en_cd_NewProduceGenTag()
**---------------------------------------------------------------------------
*/
StatusType  en_cd_NewProduceGenTag( CD_TransportRecordType *pTr, UINT32 lTxTime, struct sockaddr_in *pTa )
{
    UINT16                  i;
    UINT32                  fCritSts;
    en_SchTxListEntryType   *psSchTxList, *psFindSchTxList;
    CPFHDR                  *pCpfhdr;
#ifdef EN_USE_REAL_UDP
    UINT16                  *piBuff[ 3 ];
#endif
    UINT16                  iSequenceCountSize;

    for( i = 1 ; i < ( CD_EN_GEN_TAG_MAX + 1 ) ; i++ )
    {
        if( en_s.asGenTags[ i ].eState == EN_GEN_TAG_STATE_UNUSE )
        {
            en_s.asGenTags[ i ].pTranRec            = pTr;
            en_s.asGenTags[ i ].sEce.sSa.sTransmit  = *pTa;
#ifdef EN_USE_REAL_UDP
            iSequenceCountSize = ( pTr->bClass == CM_TCT_CLASS_0 ) ? 0 : 2;
            if( pTr->pTxGetBuffFunction == NULL )
            {
                return( CD_RESOURCE_UNAVAILABLE );
            }
            if( !( ( pTr->pTxGetBuffFunction )( pTr->xTxAppSpecific, pTr->iTxUniCode, &piBuff[ 0 ] ) ) )
            {
                return( CD_RESOURCE_UNAVAILABLE );
            }
            if( ETN_InitFrame( pTa->sin_addr.s_addr,
                               pTa->sin_port,
                               htons( CLASS1_UDP_PORT ),
                               (char *)piBuff[ 0 ],
                               pTr->iDataSize + iSequenceCountSize + sizeof( CPFHDR ) ) != ETN_REALUDPSUCCESS )
            {
                return( CD_RESOURCE_UNAVAILABLE );
            }
            pCpfhdr = (CPFHDR *)( (UINT8 *)piBuff[ 0 ] + ENET_UDP_HEADER_SIZE );
            UC_CopyMemWords( (UINT16 *)pCpfhdr, (UINT16 *)&cpfhdr_tmpl, sizeof( CPFHDR ) >> 1 );
            pCpfhdr->iAs_type = 0;
            UC_lTObSwap( (UINT8 *)&pCpfhdr->aiAs_cid[ 0 ], pTr->Tag.DWORD.lTx );
            pCpfhdr->iDs_length = UC_iTOiLe( pTr->iDataSize + iSequenceCountSize );
            UC_CopyMemWords( piBuff[ 1 ], piBuff[ 0 ], ( ENET_UDP_HEADER_SIZE + sizeof( CPFHDR ) ) >> 1 );
            UC_CopyMemWords( piBuff[ 2 ], piBuff[ 0 ], ( ENET_UDP_HEADER_SIZE + sizeof( CPFHDR ) ) >> 1 );
#endif
#ifdef CM_USE_IO_BRIDGE
            if( !pTr->fBridge )
            {
#endif
                fCritSts = GS_EnterCritical();
                {
                    if( ( psSchTxList = en_s.psFreeSchTxList ) == NULL )
                    {
                        GS_ExitCritical( fCritSts );
                        return( CD_OUT_OF_CONNECTIONS );
                    }
                    en_s.psFreeSchTxList        = psSchTxList->pNext;
                    psSchTxList->pTransport     = pTr;
                    psSchTxList->lTxRate        = lTxTime;
                    psSchTxList->iTxSize        = pTr->iDataSize + EN_REAL_HEADER_BYTE + EN_SCH_TX_IPG_SIZE + EN_SCH_TX_PREAMBLE_SIZE;
#ifndef EN_USE_REAL_UDP
                    psSchTxList->pbTxBuff       = (UINT8 *)GS_MallocCriti( pTr->iDataSize + iSequenceCountSize + sizeof( CPFHDR ) );
                    pCpfhdr = (CPFHDR *)( psSchTxList->pbTxBuff );
                    UC_CopyMemWords( (UINT16 *)pCpfhdr, (UINT16 *)&cpfhdr_tmpl, sizeof( CPFHDR ) >> 1 );
                    UC_lTObSwap( (UINT8 *)&pCpfhdr->aiAs_cid[ 0 ], pTr->Tag.DWORD.lTx );
                    pCpfhdr->iDs_length = UC_iTOiLe( pTr->iDataSize + iSequenceCountSize );
#endif
                    /* RPIが短いコネクション順にQueueを登録 */
                    psFindSchTxList = en_s.psActiveSchTxList;
                    while( 1 )
                    {
                        if( ( psFindSchTxList = psFindSchTxList->pNext ) == en_s.psActiveSchTxList )
                        {
                            psSchTxList->lTxCount = lTxTime;
                            break;
                        }
                        else
                        {
                            if( psSchTxList->lTxRate < psFindSchTxList->lTxRate )
                            {
                                psSchTxList->lTxCount = lTxTime;
                                break;
                            }
                            else if( psSchTxList->lTxRate == psFindSchTxList->lTxRate )
                            {
                                /* 既に同じRPIのコネクションが登録されている場合は、送信タイミング500μsをずらす */
                                psSchTxList->lTxCount = psFindSchTxList->lTxCount + 1;
                                break;
                            }
                        }
                    }
                    LQ_PutDoubleLinkQueue( psFindSchTxList, psSchTxList );
                }
                GS_ExitCritical( fCritSts );
#ifdef CM_USE_IO_BRIDGE
            }
#endif
            en_s.asGenTags[ i ].eState = EN_GEN_TAG_STATE_START;
            pTr->lCdLayerId = ( UINT32 )i;
            return( NA_SUCCESS );
        }
    }
    return( CD_RESOURCE_UNAVAILABLE );
}

/*---------------------------------------------------------------------------
** en_cd_NewConsumeGenTag()
**---------------------------------------------------------------------------
*/
StatusType  en_cd_NewConsumeGenTag( CD_TransportRecordType *pTr, struct sockaddr_in *pRa )
{
    UINT16          i;
    struct ip_mreq  sMreq;

    for( i = 1 ; i < ( CD_EN_GEN_TAG_MAX + 1 ) ; i++ )
    {
        if( en_s.asGenTags[ i ].eState == EN_GEN_TAG_STATE_UNUSE )
        {
            if( pTr->iOptSetPort )
            {
                sMreq.imr_interface.s_addr = htonl( CD_p[ CD_ETHERNET_PORT ].lMacId );
                sMreq.imr_multiaddr.s_addr = htonl( pTr->lOptSetAddr );
#ifdef  EN_USE_REAL_UDP
                if( ETN_SetRealUdpOpt( pTr->iOptSetPort, SOL_SOCKET, IP_ADD_MEMBERSHIP, (char *)&sMreq, sizeof( sMreq ) ) )
#else
                if( setsockopt( sClass1Ece.lSockFd, IPPROTO_IP, IP_ADD_MEMBERSHIP, (char *)&sMreq, sizeof( sMreq ) ) != 0 )
#endif
                {
                    return( CD_RESOURCE_UNAVAILABLE );
                }
            }
            en_s.asGenTags[ i ].pTranRec            = pTr;
            en_s.asGenTags[ i ].sEce.sSa.sReceive   = *pRa;
            en_s.asGenTags[ i ].eState = EN_GEN_TAG_STATE_START;
            pTr->lCdLayerId = ( UINT32 )i;
            return( NA_SUCCESS );
        }
    }
    return( CD_RESOURCE_UNAVAILABLE );
}

/*---------------------------------------------------------------------------
** en_cd_DelProduceGenTag()
**---------------------------------------------------------------------------
*/
void    en_cd_DelProduceGenTag( CD_TransportRecordType *pTr )
{
    UINT32                  fCritSts;
    en_SchTxListEntryType   *psSchTxList;

    if( en_s.asGenTags[ pTr->lCdLayerId ].eState == EN_GEN_TAG_STATE_UNUSE )
    {
        return;
    }
    en_s.asGenTags[ pTr->lCdLayerId ].eState = EN_GEN_TAG_STATE_UNUSE;
    fCritSts = GS_EnterCritical();
    {
        psSchTxList = en_s.psActiveSchTxList;
        while( 1 )
        {
            if( ( psSchTxList = psSchTxList->pNext ) == en_s.psActiveSchTxList )
            {
                break;
            }
            else
            {
                if( psSchTxList->pTransport == pTr )
                {
                    LQ_RemoveDoubleLinkQueue( psSchTxList );
                    psSchTxList->pNext      = en_s.psFreeSchTxList;
                    en_s.psFreeSchTxList    = psSchTxList;
                    break;
                }
            }
        }
    }
    GS_ExitCritical( fCritSts );
}

/*---------------------------------------------------------------------------
** en_cd_DelConsumeGenTag()
**---------------------------------------------------------------------------
*/
void    en_cd_DelConsumeGenTag( CD_TransportRecordType *pTr )
{
    struct ip_mreq  sMreq;

    if( en_s.asGenTags[ pTr->lCdLayerId ].eState == EN_GEN_TAG_STATE_UNUSE )
    {
        return;
    }
    if( pTr->iOptSetPort )
    {
        sMreq.imr_interface.s_addr = htonl( CD_p[ CD_ETHERNET_PORT ].lMacId );
        sMreq.imr_multiaddr.s_addr = htonl( pTr->lOptSetAddr );
#ifdef  EN_USE_REAL_UDP
        ETN_SetRealUdpOpt( pTr->iOptSetPort, SOL_SOCKET, IP_DROP_MEMBERSHIP, (char *)&sMreq, sizeof( sMreq ) );
#else
        setsockopt( sClass1Ece.lSockFd, IPPROTO_IP, IP_DROP_MEMBERSHIP, (char *)&sMreq, sizeof( sMreq ) );
#endif
    }
    en_s.asGenTags[ pTr->lCdLayerId ].eState = EN_GEN_TAG_STATE_UNUSE;
}
#endif

/*---------------------------------------------------------------------------
** en_cd_ReserveGenTag()
**---------------------------------------------------------------------------
*/
BOOL8   en_cd_ReserveGenTag( CD_TransportRecordType *pTr )
{
    UINT16  i;

    for( i = 1 ; i < ( CD_EN_GEN_TAG_MAX + 1 ) ; i++ )
    {
        if( en_s.asGenTags[ i ].eState == EN_GEN_TAG_STATE_UNUSE )
        {
            en_s.asGenTags[ i ].pTranRec    = pTr;
            en_s.asGenTags[ i ].eState      = EN_GEN_TAG_STATE_RESERVE;
            pTr->lCdLayerId = ( UINT32 )i;
            return( TRUE );
        }
    }
    return( FALSE );
}

/*---------------------------------------------------------------------------
** en_cd_StartGenTag()
**---------------------------------------------------------------------------
*/
BOOL8   en_cd_StartGenTag( CD_TransportRecordType *pTr, CD_TransportTrrblType *pTrrbl )
{
    UINT32  fCritSts;
    ECE     *psEce;
    struct  sockaddr_in sIP_Server;
    BOOL8   fClosing = FALSE;

    if( (PKTBUF *)pTrrbl->xCdHandle == NULL )
    {
        /*
        ** Client
        */
        UC_SetMem( (UINT8 *)&sIP_Server, 0, sizeof( sIP_Server ) );
        sIP_Server.sin_family      = AF_INET;
        sIP_Server.sin_port        = htons( ENCAP_SERVER_PORT );
        sIP_Server.sin_addr.s_addr = pTrrbl->lMacId;

        fCritSts = GS_EnterCritical();

        psEce = en_cd_FindActiveOutEce( &sIP_Server, &fClosing, TRUE );

        if( fClosing )
        {
            GS_ExitCritical( fCritSts );
            return( FALSE );
        }
        en_s.asGenTags[ pTr->lCdLayerId ].sEce = *psEce;
        GS_ExitCritical( fCritSts );
        en_s.asGenTags[ pTr->lCdLayerId ].eState = EN_GEN_TAG_STATE_START;
        return( TRUE );
    }
    else
    {
        /*
        ** Server
        */
        en_s.asGenTags[ pTr->lCdLayerId ].sEce      = ( (PKTBUF *)( pTrrbl->xCdHandle) )->sEce;
        en_s.asGenTags[ pTr->lCdLayerId ].eState    = EN_GEN_TAG_STATE_START;
        return( TRUE );
    }
}

/*---------------------------------------------------------------------------
** en_cd_DelGenTag()
**---------------------------------------------------------------------------
*/
void    en_cd_DelGenTag( CD_TransportRecordType *pTr, CD_TransportTrrblType *pTrrbl )
{
    if( en_s.asGenTags[ pTr->lCdLayerId ].eState != EN_GEN_TAG_STATE_UNUSE )
    {
        en_s.asGenTags[ pTr->lCdLayerId ].eState = EN_GEN_TAG_STATE_UNUSE;
    }
}

/*---------------------------------------------------------------------------
** en_LookupGenTagEce()
**---------------------------------------------------------------------------
*/
ECE     *en_LookupGenTagEce( UINT32 lTagId )
{
    if( en_s.asGenTags[ lTagId ].eState != EN_GEN_TAG_STATE_START )
    {
        return( NULL );
    }
    return( &en_s.asGenTags[ lTagId ].sEce );
}

#ifdef CM_USE_IO_BRIDGE
/*---------------------------------------------------------------------------
** en_RxExchangeCriti()
**---------------------------------------------------------------------------
*/
void    *en_RxExchangeCriti( void *pAppSpecific, UINT16 iRxUniCode, UINT8 *pabPacket )
{
    CD_TransportRecordType  *pTr;
    void                    *pSharBuf;

    if( ( pTr = (CD_TransportRecordType *)pAppSpecific ) == NULL )
    {
        return( pabPacket );
    }
    if( pTr->iRxUniCode != iRxUniCode )
    {
        return( pabPacket );
    }
    pSharBuf = GN_C1TxExchangeCriti( pTr->iBridgeTxTid, pabPacket );
    return( pSharBuf );
}
#endif

/*---------------------------------------------------------------------------
** en_cd_NewProduceTrans()
**---------------------------------------------------------------------------
*/
#ifdef  EN_USE_CLASS_1
StatusType  en_cd_NewProduceTrans( CD_TransportTrrblType *pTrrbl )
{
    CD_TransportRecordType  *pTr;
    struct sockaddr_in      sTransmit;
    UINT32                  lApi;
    UINT32                  lTickCount;
    StatusType              eStatus;

    if( ( pTr = CD_TransportRecAlloc( ( pTrrbl->bClassTrigger & CM_TCT_CLASS_MASK ), pTrrbl, CD_ETHERNET_PORT, FALSE ) ) == NULL )
    {
        return( CD_OUT_OF_CONNECTIONS );
    }
    pTr->pMulticastAp = NULL;
    UC_SetMem( (UINT8 *)&sTransmit, 0, sizeof( sTransmit ) );
    if( pTrrbl->eAddressing == CD_ADM_OTHER )
    {
        sTransmit.sin_port          = ( pTrrbl->iSocPort ) ? pTrrbl->iSocPort : htons( CLASS1_UDP_PORT );
        sTransmit.sin_addr.s_addr   = ( pTrrbl->lSocAddr ) ? pTrrbl->lSocAddr : pTrrbl->lMacId;
        sTransmit.sin_family        = htons( AF_INET );
    }
    else
    {
        pTrrbl->Tag.DWORD.lTx = ( UINT32 )pTr->iTransportId | ( ( UINT32 )CD_p[ CD_ETHERNET_PORT ].iIncarnationId << 16 );
        if( pTrrbl->eAddressing == CD_ADM_SELF_MULTICAST )
        {
            pTr->pMulticastAp = (void *)en_cd_AllocMcastAddress();
            sTransmit = ( (MCAST *)( pTr->pMulticastAp ) )->sMc_addr;
        }
        else
        {
            sTransmit.sin_addr.s_addr   = pTrrbl->lMacId;
            sTransmit.sin_family        = htons( AF_INET );
            sTransmit.sin_port          = htons( CLASS1_UDP_PORT );
        }
    }
    pTr->Tag.DWORD.lTx      = pTrrbl->Tag.DWORD.lTx;
    pTr->fServerConsumer    = FALSE;
#if 0
    if( ( eStatus = ER_TxApiExchange( pTrrbl->lRpi, &lApi, &lTickCount ) ) != NA_SUCCESS )
    {
        goto ErrBailout;
    }
#endif
#if 0
    if( !ER_AddSchedule( lApi ) )
    {
        eStatus = CD_UNSUPPORTED_BANDWIDTH;
        goto ErrBailout;
    }
#endif
    if( ( eStatus = en_cd_NewProduceGenTag( pTr, lTickCount, &sTransmit ) ) != NA_SUCCESS )
    {
/*      ER_DelSchedule( lApi ); */
        goto ErrBailout;
    }
    pTrrbl->iTransportId    = pTr->iTransportId;
    pTrrbl->lSocAddr        = sTransmit.sin_addr.s_addr;
    pTrrbl->iSocPort        = sTransmit.sin_port;
    pTrrbl->lRpi            = lApi;
    return( NA_SUCCESS );

ErrBailout:
    if( pTr->pMulticastAp != NULL )
    {
        en_cd_FreeMcastAddress( (MCAST *)( pTr->pMulticastAp ) );
    }
    CD_TransportRecFree( pTr );
    return( eStatus );
}
#endif

/*---------------------------------------------------------------------------
** en_cd_NewConsumeTrans()
**---------------------------------------------------------------------------
*/
#ifdef  EN_USE_CLASS_1
StatusType  en_cd_NewConsumeTrans( CD_TransportTrrblType *pTrrbl )
{
    CD_TransportRecordType  *pTr;
    BOOL8                   fServerConsumer = FALSE;
    BOOL8                   fRxMulticast = FALSE;
    struct sockaddr_in      sMyRec;
    struct sockaddr_in      sReceive;
#ifdef CM_USE_IO_BRIDGE
    UINT32                  fCritSts;
#endif
    StatusType              eStatus;

#ifdef CM_USE_IO_BRIDGE
    if( pTrrbl->fBridge )
    {
        fRxMulticast = FALSE;
        pTrrbl->pRxCopyFunction = en_RxExchangeCriti;
        pTrrbl->xRxAppSpecific  = NULL;
        if( pTrrbl->fOriginator )
        {
            if( ( pTrrbl->iTOConnParams & CM_CP_TYPE_MASK ) == CM_CP_TYPE_MULTICAST )
            {
                fRxMulticast = TRUE;
            }
        }
        else
        {
            if( ( pTrrbl->iOTConnParams & CM_CP_TYPE_MASK ) == CM_CP_TYPE_MULTICAST )
            {
                fRxMulticast = TRUE;
            }
        }
    }
    else
    {
#endif
        fRxMulticast = ( pTrrbl->pRxCopyFunction == NULL ) ? TRUE : FALSE;
#ifdef CM_USE_IO_BRIDGE
    }
#endif
    if( fRxMulticast )
    {
        if( ( pTr = CD_TransportRxTagCheck( (UINT8 *)&pTrrbl->Tag.DWORD.lRx, CD_ETHERNET_PORT ) ) != NULL )
        {
            if( !pTr->fRxMulticast )
            {
                return( CD_BAD_TAG_INDEX );
            }
            if( pTr->fRxTimeout )
            {
                return( CD_RESOURCE_UNAVAILABLE );
            }
            if( !CD_SetRxRecordId( pTrrbl->iRecordId, pTr->psActiveRecordIds ) )
            {
                return( CD_OUT_OF_CONNECTIONS );
            }
            GS_RetriggerTimer( pTr->xRxTimer );
            pTrrbl->iTransportId = pTr->iTransportId;
            return( NA_SUCCESS );
        }
    }

    if( ( pTr = CD_TransportRecAlloc( ( pTrrbl->bClassTrigger & CM_TCT_CLASS_MASK ), pTrrbl, CD_ETHERNET_PORT, fRxMulticast ) ) == NULL )
    {
        return( CD_OUT_OF_CONNECTIONS );
    }
#ifdef CM_USE_IO_BRIDGE
    if( pTrrbl->fBridge )
    {
        fCritSts = GS_EnterCritical();
        {
            pTr->xRxAppSpecific = pTr;
        }
        GS_ExitCritical( fCritSts );
    }
#endif
    pTr->pMulticastAp   = NULL;
    pTr->iOptSetPort    = 0;
    UC_SetMem( (UINT8 *)&sReceive, 0, sizeof( sReceive ) );
    sReceive.sin_addr.s_addr    = pTrrbl->lMacId;
    sReceive.sin_family         = htons( AF_INET );
    sReceive.sin_port           = htons( CLASS1_UDP_PORT );

    UC_SetMem( (UINT8 *)&sMyRec, 0, sizeof( sMyRec ) );
    if( pTrrbl->eAddressing == CD_ADM_OTHER )
    {
        sMyRec.sin_port         = htons( CLASS1_UDP_PORT );
        sMyRec.sin_addr.s_addr  = ( pTrrbl->lSocAddr ) ? pTrrbl->lSocAddr : pTrrbl->lMacId;
        sMyRec.sin_family       = htons( AF_INET );
        if( IN_MULTICAST( sMyRec.sin_addr.s_addr ) )
        {
            pTr->iOptSetPort = sMyRec.sin_port;
            pTr->lOptSetAddr = sMyRec.sin_addr.s_addr;
        }
    }
    else
    {
        pTrrbl->Tag.DWORD.lRx = ( UINT32 )pTr->iTransportId | ( ( UINT32 )CD_p[ CD_ETHERNET_PORT ].iIncarnationId << 16 );
        if( pTrrbl->eAddressing == CD_ADM_SELF_MULTICAST )
        {
            pTr->pMulticastAp = (void *)en_cd_AllocMcastAddress();
            sMyRec = ( (MCAST *)( pTr->pMulticastAp ) )->sMc_addr;
            pTr->iOptSetPort = sMyRec.sin_port;
            pTr->lOptSetAddr = sMyRec.sin_addr.s_addr;
        }
        else
        {
            sMyRec.sin_addr.s_addr  = CD_p[ CD_ETHERNET_PORT ].lMacId;
            sMyRec.sin_family       = htons( AF_INET );
            sMyRec.sin_port         = htons( CLASS1_UDP_PORT );
        }
    }
    pTr->Tag.DWORD.lRx      = pTrrbl->Tag.DWORD.lRx;
    pTr->fServerConsumer    = TRUE;

    if( fRxMulticast )
    {
        if( !CD_SetRxRecordId( pTrrbl->iRecordId, pTr->psActiveRecordIds ) )
        {
            if( pTr->pMulticastAp != NULL )
            {
                en_cd_FreeMcastAddress( (MCAST *)( pTr->pMulticastAp ) );
            }
            CD_TransportRecFree( pTr );
            return( CD_OUT_OF_CONNECTIONS );
        }
    }
    pTr->pRxTot                 = GS_NewTrrbl( CD_TimeoutTrrblType );
    pTr->pRxTot->eRequest       = TREQ_TIMER_EXPIRED;
    pTr->pRxTot->iId            = pTrrbl->iRecordId;
    pTr->pRxTot->iCdTranportId  = pTr->iTransportId;
    pTr->xRxTimer   = GS_NewLinkedMsgTimer( ( pTrrbl->lConnTimeout > CD_CONNECTION_HOLD_TIME ) ? pTrrbl->lConnTimeout : CD_CONNECTION_HOLD_TIME,
                                              pTrrbl->lConnTimeout,
                                              CD_p[ CD_ETHERNET_PORT ].xConfigQid, pTr->pRxTot );
    GS_StartLinkedMsgTimer( pTr->xRxTimer );
#if 0
    if( !ER_AddSchedule( pTrrbl->lRpi ) )
    {
        if( fRxMulticast )
        {
            CD_DelRxRecordId( pTrrbl->iRecordId, pTr->psActiveRecordIds );
            if( pTr->pMulticastAp != NULL )
            {
                en_cd_FreeMcastAddress( (MCAST *)( pTr->pMulticastAp ) );
            }
        }
        CD_TransportTimerRelease( pTr );
        CD_TransportRecFree( pTr );
        return( CD_UNSUPPORTED_BANDWIDTH );
    }
#endif
    if( ( eStatus = en_cd_NewConsumeGenTag( pTr, &sReceive ) ) != NA_SUCCESS )
    {
        if( fRxMulticast )
        {
            CD_DelRxRecordId( pTrrbl->iRecordId, pTr->psActiveRecordIds );
            if( pTr->pMulticastAp != NULL )
            {
                en_cd_FreeMcastAddress( (MCAST *)( pTr->pMulticastAp ) );
            }
        }
        CD_TransportTimerRelease( pTr );
        CD_TransportRecFree( pTr );
/*      ER_DelSchedule( pTrrbl->lRpi ); */
        return( eStatus );
    }
    pTrrbl->iTransportId    = pTr->iTransportId;
    pTrrbl->lSocAddr        = sMyRec.sin_addr.s_addr;
    pTrrbl->iSocPort        = sMyRec.sin_port;
    return( NA_SUCCESS );
}
#endif

/*---------------------------------------------------------------------------
** en_cd_DelProduceTrans()
**---------------------------------------------------------------------------
*/
#ifdef  EN_USE_CLASS_1
StatusType  en_cd_DelProduceTrans( CD_TransportTrrblType *pTrrbl )
{
    CD_TransportRecordType  *pTr;

    if( ( pTr = CD_LookupTransportRecord( pTrrbl->iTransportId ) ) == NULL )
    {
        return( CD_TRANSPORT_NOT_FOUND );
    }
#ifdef CM_USE_IO_BRIDGE
    if( ( pTr->fBridge ) && ( pTr->fOriginator ) )
    {
        CD_ChangeBridgeTxTid( pTrrbl->iTransportId, 0 );
    }
#endif
/*  ER_DelSchedule( pTrrbl->lRpi ); */
    en_cd_DelProduceGenTag( pTr );

    if( pTr->pMulticastAp != NULL )
    {
        en_cd_FreeMcastAddress( (MCAST *)( pTr->pMulticastAp ) );
    }
#ifdef CM_USE_IO_BRIDGE
    GS_DelayTask( 1 );
#endif
    CD_TransportTimerRelease( pTr );
    CD_TransportRecFree( pTr );
    return( NA_SUCCESS );
}
#endif

/*---------------------------------------------------------------------------
** en_cd_DelConsumeTrans()
**---------------------------------------------------------------------------
*/
#ifdef  EN_USE_CLASS_1
StatusType  en_cd_DelConsumeTrans( CD_TransportTrrblType *pTrrbl )
{
    CD_TransportRecordType  *pTr;
    UINT16                  iRecordId;
    CD_TimeoutTrrblType     *pRxTot;

    /*
    ** Lookup the transport record. Bail if it's invalid.
    */
    if( ( pTr = CD_LookupTransportRecord( pTrrbl->iTransportId ) ) == NULL )
    {
        return( CD_TRANSPORT_NOT_FOUND );
    }
    if( pTr->fRxMulticast )
    {
        CD_DelRxRecordId( pTrrbl->iRecordId, pTr->psActiveRecordIds );
        if( CD_GetRxRecordId( &iRecordId, pTr->psActiveRecordIds ) )
        {
            if( pTr->fRxTimeout )
            {
                pRxTot = GS_NewTrrbl( CD_TimeoutTrrblType );
                pRxTot->eRequest        = TREQ_TIMER_EXPIRED;
                pRxTot->iId             = iRecordId;
                pRxTot->iCdTranportId   = pTr->iTransportId;
                GS_PutMsgQueue( CM_xQid, pRxTot );
            }
            return( NA_SUCCESS );
        }
    }
/*  ER_DelSchedule( pTrrbl->lRpi ); */
    en_cd_DelConsumeGenTag( pTr );

    if( pTr->pMulticastAp != NULL )
    {
        en_cd_FreeMcastAddress( (MCAST *)( pTr->pMulticastAp ) );
    }
    /*
    ** If we have a receive watchdog timer, shut it down.
    ** Nullify or delete the timeout tribble as appropriate.
    */
    CD_TransportTimerRelease( pTr );
    /*
    ** All cleaned up. Toss the transport record itself.
    */
    CD_TransportRecFree( pTr );

    return( NA_SUCCESS );
}
#endif

/*---------------------------------------------------------------------------
** en_cd_RemoveOrgFwdTransport()
**---------------------------------------------------------------------------
*/
StatusType  en_cd_RemoveOrgFwdTransport( CD_TransportTrrblType *pTrrbl )
{
    UINT32  fCritSts;
    ECE     *psEce;

    fCritSts = GS_EnterCritical();
    psEce = psActiveOutHost;

    while( 1 )
    {
        if( ( psEce = psEce->pNext ) == psActiveOutHost )
        {
            GS_ExitCritical( fCritSts );
            return( NA_SUCCESS );
        }
        else
        {
            if( ( psEce->fConnection ) && ( psEce->sAddr.sin_addr.s_addr == pTrrbl->lMacId ) )
            {
                en_cd_CloseEceCrit( psEce, FALSE );
                GS_ExitCritical( fCritSts );
                return( NA_SUCCESS );
            }
        }
    }
}

/*---------------------------------------------------------------------------
** en_cd_RemoveTrgFwdTransport()
**---------------------------------------------------------------------------
*/
StatusType  en_cd_RemoveTrgFwdTransport( CD_TransportTrrblType *pTrrbl )
{
    UINT32  fCritSts;
    ECE     *psEce;

    fCritSts = GS_EnterCritical();
    psEce = psActiveIncHost;
    while( 1 )
    {
        if( ( psEce = psEce->pNext ) == psActiveIncHost )
        {
            GS_ExitCritical( fCritSts );
            return( NA_SUCCESS );
        }
        else
        {
            if( psEce == ( (ECE *)( (CM_ConnectionRecordType *)( pTrrbl->pConnRecord ) )->pInboundEce ) )
            {
                if( psEce->iUniCount == ( (CM_ConnectionRecordType *)( pTrrbl->pConnRecord ) )->iEceUniCount )
                {
                    en_cd_CloseEceCrit( psEce, FALSE );
                    GS_ExitCritical( fCritSts );
                    return( NA_SUCCESS );
                }
            }
        }
    }
}

/*---------------------------------------------------------------------------
** en_cd_ReserveTransport()
**---------------------------------------------------------------------------
*/
StatusType  en_cd_ReserveTransport( CD_TransportTrrblType *pTrrbl )
{
    StatusType              eStatus;
    UINT8                   bClass;
    CD_TransportRecordType  *pTr;
	FILE *fp;
    eStatus = NA_SUCCESS;
    pTr     = NULL;
    /*
    ** Is this a class 1 or class 3 connection?
    ** For class 1 connections, both the Pro & Con transports are used.
    ** For class 3 connections, only the Con transport is used.
    */
    bClass = pTrrbl->bClassTrigger & CM_TCT_CLASS_MASK;
    /*
    ** If this is a Class 4 or Class 5 bridged connection, pretend that
    ** it is a class 3 as far as the transports are concerned.
    */
    if( ( bClass == CM_TCT_CLASS_4 ) || ( bClass == CM_TCT_CLASS_5 ) || ( bClass == CM_TCT_CLASS_6 ) )
    {
        bClass = CM_TCT_CLASS_3;
    }
    if( bClass != CM_TCT_CLASS_3 )
    {
        eStatus = CD_UNSUPPORTED_TRANSPORT;
        goto Bailout;
    }
    if( ( ( pTrrbl->iOTConnParams & CM_CP_TYPE_MASK ) == CM_CP_TYPE_MULTICAST ) ||
        ( ( pTrrbl->iTOConnParams & CM_CP_TYPE_MASK ) == CM_CP_TYPE_MULTICAST ) )
    {
        /*
        ** Unsupported transport class.
        */
        eStatus = CD_UNSUPPORTED_CONNECTON_PARAM;
        goto Bailout;
    }
    if( ( pTr = CD_TransportRecAlloc( bClass, pTrrbl, CD_ETHERNET_PORT, FALSE ) ) == NULL )
    {
        eStatus = CD_OUT_OF_CONNECTIONS;
        goto Bailout;
    }
    pTrrbl->Tag.DWORD.lRx   = ( UINT32 )pTr->iTransportId | ( ( UINT32 )CD_p[ CD_ETHERNET_PORT ].iIncarnationId << 16 );
    pTr->Tag.DWORD.lRx      = pTrrbl->Tag.DWORD.lRx;
    pTr->Tag.DWORD.lTx      = pTrrbl->Tag.DWORD.lTx;

    pTr->fServerConsumer = pTrrbl->bClassTrigger & CM_TCT_CLIENTSERVER_MASK;
    /*
    ** Create the Rx watchdog timer.
    */
    if( pTrrbl->lConnTimeout != 0 )
    {

        pTr->pRxTot = GS_NewTrrbl( CD_TimeoutTrrblType );
        pTr->pRxTot->eRequest       = TREQ_TIMER_EXPIRED;
        pTr->pRxTot->iId            = pTrrbl->iRecordId;
        pTr->pRxTot->iCdTranportId  = pTr->iTransportId;
//=======================================================================================
//  [ NSV3 Pordting ]   Changes for Rreconsumption timer timeout test errror for 10500 ms 
//=======================================================================================	
#if 0       
	   pTr->xRxTimer = GS_NewLinkedMsgTimer( ( pTrrbl->lConnTimeout > CD_CONNECTION_HOLD_TIME ) ? pTrrbl->lConnTimeout : CD_CONNECTION_HOLD_TIME,
                                              pTrrbl->lConnTimeout,
                                              CD_p[ CD_ETHERNET_PORT ].xConfigQid, pTr->pRxTot );
#else
		 pTr->xRxTimer = GS_NewLinkedMsgTimer( ( pTrrbl->lConnTimeout > CD_CONNECTION_HOLD_TIME ) ? pTrrbl->lConnTimeout-(pTrrbl->lConnTimeout/10) : (CD_CONNECTION_HOLD_TIME-(CD_CONNECTION_HOLD_TIME/10)),
                                              pTrrbl->lConnTimeout-(pTrrbl->lConnTimeout/10),
                                              CD_p[ CD_ETHERNET_PORT ].xConfigQid, pTr->pRxTot );									  
											  
#endif


											  GS_StartLinkedMsgTimer( pTr->xRxTimer );
    }

    if( !en_cd_ReserveGenTag( pTr ) )
    {

        eStatus = CD_RESOURCE_UNAVAILABLE;
    }
Bailout:
    if( eStatus != NA_SUCCESS )
    {
        if( pTr != NULL )
        {

            CD_TransportTimerRelease( pTr );
            CD_TransportRecFree( pTr );
        }
    }
    else
    {
        pTrrbl->iTransportId = pTr->iTransportId;
    }
    return( eStatus );
}

/*---------------------------------------------------------------------------
** en_cd_StartTransport()
**---------------------------------------------------------------------------
*/
StatusType  en_cd_StartTransport( CD_TransportTrrblType *pTrrbl )
{
    CD_TransportRecordType  *pTr;

    if( ( pTr = CD_LookupTransportRecord( pTrrbl->iTransportId ) ) == NULL )
    {
        return( CD_RESOURCE_UNAVAILABLE );
    }
    pTr->Tag.DWORD.lRx = pTrrbl->Tag.DWORD.lRx;
    pTr->Tag.DWORD.lTx = pTrrbl->Tag.DWORD.lTx;
    if( !en_cd_StartGenTag( pTr, pTrrbl ) )
    {
        return( CD_RESOURCE_UNAVAILABLE );
    }
    return( NA_SUCCESS );
}

/*---------------------------------------------------------------------------
** en_cd_C1BridgeTransport()
**---------------------------------------------------------------------------
*/
#ifdef  CM_USE_IO_BRIDGE
StatusType  en_cd_C1BridgeTransport( CD_TransportTrrblType *pTrrbl )
{
    CD_TransportRecordType  *pTr, *pBr;
    UINT32                  fCritSts;

    fCritSts = GS_EnterCritical();
    if( ( pTr = CD_LookupTransportRecord( pTrrbl->iSTxId ) ) == NULL )
    {
        GS_ExitCritical( fCritSts );
        return( CD_RESOURCE_UNAVAILABLE );
    }
    if( pTr->iBridgeRxTid == 0 )
    {
        pTr->iBridgeRxTid = pTrrbl->iARxId;
    }
    if( ( pTr = CD_LookupTransportRecord( pTrrbl->iSRxId ) ) == NULL )
    {
        GS_ExitCritical( fCritSts );
        return( CD_RESOURCE_UNAVAILABLE );
    }
    if( pTr->iBridgeTxTid == 0 )
    {
        pTr->iBridgeTxTid = pTrrbl->iATxId;
    }
    if( ( pBr = CD_LookupTransportRecord( pTrrbl->iATxId ) ) == NULL )
    {
        GS_ExitCritical( fCritSts );
        return( CD_RESOURCE_UNAVAILABLE );
    }
    if( pBr->iBridgeRxTid == 0 )
    {
        pBr->iBridgeRxTid = pTrrbl->iSRxId;
    }
    if( pBr->iBridgeTxTid == 0 )
    {
        pBr->iBridgeTxTid = pTrrbl->iSTxId;
    }
    GS_ExitCritical( fCritSts );
    return( NA_SUCCESS );
}
#endif

/*---------------------------------------------------------------------------
** en_cd_C3BridgeTransport()
**---------------------------------------------------------------------------
*/
StatusType  en_cd_C3BridgeTransport( CD_TransportTrrblType *pTrrbl )
{
    CD_TransportRecordType  *pTr, *pBr;
    UINT32                  fCritSts;

    fCritSts = GS_EnterCritical();
    if( ( pTr = CD_LookupTransportRecord( pTrrbl->iTransportId ) ) == NULL )
    {
        GS_ExitCritical( fCritSts );
        return( CD_RESOURCE_UNAVAILABLE );
    }
    pTr->iBridgeTid = pTrrbl->iBridgeTid;
    if( ( pBr = CD_LookupTransportRecord( pTrrbl->iBridgeTid ) ) == NULL )
    {
        GS_ExitCritical( fCritSts );
        return( CD_RESOURCE_UNAVAILABLE );
    }
    pBr->iBridgeTid = pTrrbl->iTransportId;
    GS_ExitCritical( fCritSts );
    return( NA_SUCCESS );
}

/*---------------------------------------------------------------------------
** en_cd_RemoveTransport()
**---------------------------------------------------------------------------
*/
StatusType  en_cd_RemoveTransport( CD_TransportTrrblType *pTrrbl )
{
    CD_TransportRecordType  *pTr;

    /*
    ** Lookup the transport record. Bail if it's invalid.
    */
    if( ( pTr = CD_LookupTransportRecord( pTrrbl->iTransportId ) ) == NULL )
    {
        return( CD_TRANSPORT_NOT_FOUND );
    }
    en_cd_DelGenTag( pTr, pTrrbl );
    /*
    ** If we have a receive watchdog timer, shut it down.
    ** Nullify or delete the timeout tribble as appropriate.
    */
    CD_TransportTimerRelease( pTr );
    /*
    ** All cleaned up. Toss the transport record itself.
    */
    CD_TransportRecFree( pTr );

    return( NA_SUCCESS );
}

/*---------------------------------------------------------------------------
** en_cd_TxClass3Packet( )
**---------------------------------------------------------------------------
*/
StatusType en_cd_TxClass3Packet( CD_TransportRecordType *pTr, CD_PacketTrrblType *pTrrbl, BOOL8 fBridge )
{
    PKTBUF          *psPktbuf;
    EnCdMessageType *pEnCdMessage;
    ECE             *psTagEce;
    UINT16          iSize;
    UINT32          fCritSts;
    CB_ComBufType   *pComBufNew;
    ECE             *pECE;

    if( ( psPktbuf = en_cd_PktbufAlloc() ) == NULL )
    {
        /*
        ** We haven't enough memory to get this message.  Don't fatal because we may recover.
        */
        CB_DeleteComBuf( pTrrbl->pComBuf );
        pTrrbl->pComBuf = NULL;
        CHECKPOINT;
        return( EN_RESOURCES_UNAVAILABLE );
    }
    if( ( psTagEce = en_LookupGenTagEce( pTr->lCdLayerId ) ) == NULL )
    {
        en_cd_PktbufFree( psPktbuf );
        CB_DeleteComBuf( pTrrbl->pComBuf );
        pTrrbl->pComBuf = NULL;
        return( EN_FAULT_TYPE );
    }
    psPktbuf->sEce = *psTagEce;

    pEnCdMessage = (EnCdMessageType *)GS_Malloc( sizeof( EnCdMessageType ) );
    pEnCdMessage->lMsghead = 0;

    psPktbuf->sEncap.sHdr.iEncaph_command       = ENCAP_CMD_SEND_UNITDATA;
    psPktbuf->sEncap.sHdr.lEncaph_status        = 0;
    psPktbuf->sEncap.sHdr.lEncaph_opt           = 0;
    psPktbuf->sEncap.sDt_hdr.lDt_target         = 0;
    psPktbuf->sEncap.sDt_hdr.iDt_timeout        = 0;
    psPktbuf->sEncap.sAdr_tag.sTag.iTag_type    = CPF_TAG_ADR_CONNECTED;
    psPktbuf->sEncap.sObj_list.iO_count         = 2;
    psPktbuf->sEncap.sPkt_tag.sTag.iTag_type    = CPF_TAG_PKT_CONNECTED;    /* unconnected message */
    psPktbuf->sEncap.lValid                     = PKTBUF_ENCAPV_DT  |       /* Data transfer field is valid */
                                                  PKTBUF_ENCAPV_OBJ |       /* Object list field is valid */
                                                  PKTBUF_ENCAPV_ADR |       /* CPF Address tag is valid */
                                                  PKTBUF_ENCAPV_PKT;        /* CPF packet tag is valid */
    /*
    ** We are in a bit of a bind here.  In the original control net the sequence number was not part of the
    ** message.  In TCPIP it is.  If we simply prepend the sequence number on we will get into
    ** trouble with re-transmits.  A re-transmit reuses the original combuf.  IF we modify it here, then
    ** get it back as a re-transmit we will unknowingly modify it again with the sequence number resulting in
    ** a corrupt message.  The only thing we can do is rebuild the message in the buffer space
    ** provided in msg->data and include the sequence count.
    */
    if( !fBridge )
    {
        pComBufNew = CB_TradeCheckEmptySize( pTrrbl->pComBuf, sizeof( UINT16 ) );
        pTrrbl->pComBuf = pComBufNew;
        CB_WordAlignComBuf( pTrrbl->pComBuf, TRUE );
        CB_PreSetComBufWord( pTrrbl->pComBuf, pTrrbl->discern.Generic.iLeSeqCount );
    }
    else
    {
        CB_WordAlignComBuf( pTrrbl->pComBuf, TRUE );
    }
    iSize = CB_GetDataSizeComBuf( pTrrbl->pComBuf );
    psPktbuf->sEncap.sAdr_tag.sTag.iTag_length = sizeof( UINT32 );
    psPktbuf->sEncap.sPkt_tag.sTag.iTag_length = iSize;
    psPktbuf->lLength = iSize;
    psPktbuf->sEncap.sAdr_tag.data.sC.lCid = UC_lTOlLe( pTr->Tag.DWORD.lTx );
    /*
    ** Instead of copying the data to a new buffer, just attach the combuff and send it to the transmission task
    */
    psPktbuf->pData = pTrrbl->pComBuf->pData;   /* point the datapointer to the combuffer */
    psPktbuf->pCb   = pTrrbl->pComBuf;
    pEnCdMessage->Command       = SENDCOMMBUF;  /* Send the attached message using a combuf */
    pEnCdMessage->pS.PacketBuf  = psPktbuf;     /* Tcpip message to be sent.  It will be deleted by the send task */
    /*
    ** Send to queue the message at the send task, or the management task depending on connection state
    */
    fCritSts = GS_EnterCritical();
    if( en_cd_SendEceUseAndUniCheck( &psPktbuf->sEce ) )
    {
        /* Check CIP Connection is established or not */
        if( pTrrbl->fOpenCIPConnection == TRUE )
        {
            pECE = (ECE *)psPktbuf->sEce.pEceAddress;
            GS_GetSemaphore( CIP_SID_EN_USE_TCP_COUNT );
            {
                pECE->lUseCount++;      /* Count CIP Connections */
            }
            GS_PutSemaphore( CIP_SID_EN_USE_TCP_COUNT );
        }
        if( GS_SendMessageIsr( psPktbuf->sEce.pTaskRec->xSendMid, pEnCdMessage ) != GS_OK )
        {
            CD_AbortCountUp( &CD_p[ CD_ETHERNET_PORT ].lCipAbortTx );
            GS_ExitCritical( fCritSts );
            CB_DeleteComBuf( pEnCdMessage->pS.PacketBuf->pCb );
        	pTrrbl->pComBuf = NULL;
            en_cd_PktbufFree( pEnCdMessage->pS.PacketBuf );
            GS_Free( pEnCdMessage );
            return( EN_FAULT_TYPE );
        }
        else
        {
            if( pTrrbl->fCloseCIPConnection == TRUE )
            {
                pECE = (ECE *)psPktbuf->sEce.pEceAddress;
                en_cd_CloseEceCrit( pECE, FALSE );
            }
            GS_ExitCritical( fCritSts );
            pTrrbl->xReturnQueue = NULL;
            return( NA_SUCCESS );
        }
    }
    else
    {
        GS_ExitCritical( fCritSts );
        CB_DeleteComBuf( pEnCdMessage->pS.PacketBuf->pCb );
        pTrrbl->pComBuf = NULL;
        en_cd_PktbufFree( pEnCdMessage->pS.PacketBuf );
        GS_Free( pEnCdMessage );
        return( EN_FAULT_TYPE );
    }
}

/*---------------------------------------------------------------------------
** en_cd_ListIdentityTimeout()
**---------------------------------------------------------------------------
*/
void    en_cd_ListIdentityTimeout( void )
{
    CD_DeviceLstTrrblType   *pTrrbl;
    UINT32                  fCritSts;

    fCritSts = GS_EnterCritical();
    {
        if( ( pTrrbl = en_s.DevLstSave ) != NULL )
        {
            en_s.DevLstSave = NULL;
            GS_ExitCritical( fCritSts );
            pTrrbl->eStatus = NA_SUCCESS;
            GS_ReturnTrrbl( pTrrbl );
            return;
        }
    }
    GS_ExitCritical( fCritSts );
}

/*---------------------------------------------------------------------------
** en_cd_ListIdentityRequest()
**---------------------------------------------------------------------------
*/
void    en_cd_ListIdentityRequest( CD_DeviceLstTrrblType *pTrrbl )
{
    PKTBUF          *psPktBuf;
    EnCdMessageType *pEnCdMessage;

    if( en_s.DevLstSave != NULL )
    {
        pTrrbl->eStatus = CD_DEVICE_FAULTED;
        GS_ReturnTrrbl( pTrrbl );
        return;
    }
    if( EN_eEnState != EN_STATE_ONLINE )
    {
        pTrrbl->eStatus = CD_DEVICE_FAULTED;
        GS_ReturnTrrbl( pTrrbl );
        return;
    }
    if( ( psPktBuf = en_cd_PktbufAlloc() ) == NULL )
    {
        pTrrbl->eStatus = CD_RESOURCE_UNAVAILABLE;
        GS_ReturnTrrbl( pTrrbl );
        return;
    }
    psPktBuf->sEncap.sHdr.iEncaph_command       = ENCAP_CMD_LISTIDENTITY;
    psPktBuf->sEncap.sHdr.lEncaph_status        = 0;
    psPktBuf->sEncap.sHdr.lEncaph_session       = 0;
    psPktBuf->sEncap.sHdr.alEncaph_context[ 0 ] = 0;
    psPktBuf->sEncap.sHdr.alEncaph_context[ 1 ] = 0;
    psPktBuf->sEncap.sHdr.iEncaph_length        = 0;
    psPktBuf->sEncap.lValid                     = 0;
    psPktBuf->lLength                           = 0;
    psPktBuf->sEce.sAddr.sin_family             = AF_INET;
    psPktBuf->sEce.sAddr.sin_port               = htons( ENCAP_SERVER_PORT );
    psPktBuf->sEce.sAddr.sin_addr.s_addr        = lEnBroadcastIpAddr;

    if( ( pEnCdMessage = (EnCdMessageType *)GS_Malloc( sizeof( EnCdMessageType ) ) ) == NULL )
    {
        en_cd_PktbufFree( psPktBuf );
        pTrrbl->eStatus = CD_RESOURCE_UNAVAILABLE;
        GS_ReturnTrrbl( pTrrbl );
        return;
    }
    pEnCdMessage->lMsghead      = 0;
    pEnCdMessage->Command       = SENDINCORPMESSAGE;
    pEnCdMessage->pS.PacketBuf  = psPktBuf;

    pTrrbl->iSetList = 0;
    en_s.DevLstSave = pTrrbl;
    GS_ReloadBitMsgTimer( en_s.xListWaitTimer, EN_CD_LIST_WAIT_DELAY );

    if( GS_SendMessage( en_UDPTaskInfo.xSendMid, pEnCdMessage ) != GS_OK )
    {
        GS_StopBitMsgTimer( en_s.xListWaitTimer );
        en_s.DevLstSave = NULL;
        en_cd_PktbufFree( psPktBuf );
        GS_Free( pEnCdMessage );
        pTrrbl->eStatus = CD_RESOURCE_UNAVAILABLE;
        GS_ReturnTrrbl( pTrrbl );
        return;
    }
}

/****************************************************************************
**
** Public Services
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
** EN_CD_ListIdentityResponse()
**---------------------------------------------------------------------------
*/
void    EN_CD_ListIdentityResponse( UINT32 lSrcHost )
{
    UINT32  fCritSts;

    fCritSts = GS_EnterCritical();
    {
        if( en_s.DevLstSave == NULL )
        {
            GS_ExitCritical( fCritSts );
            return;
        }
        if( en_s.DevLstSave->iMaxList > en_s.DevLstSave->iSetList )
        {
            en_s.DevLstSave->plList[ en_s.DevLstSave->iSetList++ ] = lSrcHost;
            if( CD_p[ CD_ETHERNET_PORT ].lMacId != lSrcHost )
            {
                GS_ReloadBitMsgTimerCriti( en_s.xListWaitTimer, EN_CD_LIST_WAIT_RETRIGGER );
            }
        }
    }
    GS_ExitCritical( fCritSts );
}

/*---------------------------------------------------------------------------
** EN_CD_ConfigTask()
**---------------------------------------------------------------------------
*/
TASKRETURN  EN_CD_ConfigTask( TASKPARAM )
{

    cd_upsTrrblType upsTrrbl;
    UINT32          lIntervalTime;
    UINT32          lw;
    UINT32          i;

    lw = EN_CD_CONN_CHECK_INTERVAL / 10L;
    if( lw >= ( EN_MAX_INCOMING_CONNECTIONS + EN_MAX_OUTGOING_CONNECTIONS ) )
    {
        lw = lw + ( EN_MAX_INCOMING_CONNECTIONS + EN_MAX_OUTGOING_CONNECTIONS ) - 1L;
        lIntervalTime = ( lw / ( EN_MAX_INCOMING_CONNECTIONS + EN_MAX_OUTGOING_CONNECTIONS ) ) * 10L;
        en_s.lConCheckCounter = 1;
    }
    else
    {
        lIntervalTime = 10L;
        en_s.lConCheckCounter = ( ( EN_MAX_INCOMING_CONNECTIONS + EN_MAX_OUTGOING_CONNECTIONS ) + lw - 1L ) / lw;
    }
    en_s.xConCheckTimer = GS_NewBitMsgTimer( ( GS_MSecType )lIntervalTime, ( GS_MSecType )lIntervalTime, CD_p[ CD_ETHERNET_PORT ].xConfigQid, EN_CD_CONN_CHECK_BIT );
    en_s.xListWaitTimer = GS_NewBitMsgTimer( EN_CD_LIST_WAIT_DELAY, EN_CD_LIST_WAIT_DELAY, CD_p[ CD_ETHERNET_PORT ].xConfigQid, EN_CD_LIST_WAIT_BIT );
    /*
    ** Now enter the task loop to accept and process (and serialize) requests
    ** from other tasks for Communications Device Configuration operations.
    */
    while( 1 )
    {
        GS_MeasurePoint( CIP_TID_EN_CD_CONFIG, 0xFF );
        upsTrrbl.Generic = GS_TakeMsgQueue( CD_p[ CD_ETHERNET_PORT ].xConfigQid );
        GS_MeasurePoint( CIP_TID_EN_CD_CONFIG, 0x00 );
        upsTrrbl.Generic->eStatus = NA_SUCCESS;

        switch ( upsTrrbl.Generic->eRequest )
        {
            case TREQ_BIT_MSG:
                if( ( upsTrrbl.Bit->iBitMsg & EN_CD_CONN_CHECK_BIT )&&( upsTrrbl.Bit->iActiveTimer & EN_CD_CONN_CHECK_BIT ) )
                {

                    GS_DelayTask(0);//[NSV3 Porting] : synchronise GS_TimerTask().
                    en_cd_ConnectCheck();
                }
                if( ( upsTrrbl.Bit->iBitMsg & EN_CD_LIST_WAIT_BIT )&&( upsTrrbl.Bit->iActiveTimer & EN_CD_LIST_WAIT_BIT ) )
                {
                    en_cd_ListIdentityTimeout();
                }
                continue;

            case TREQ_NEW_TRANSPORT:        /* Class1 */
                if( EN_eEnState != EN_STATE_ONLINE )
                {
                    upsTrrbl.Generic->eStatus = EN_OFF_LINE;
                }
                else
                {
#ifdef  EN_USE_CLASS_1
                    if( upsTrrbl.Tran->fTx )
                    {
                        upsTrrbl.Generic->eStatus = en_cd_NewProduceTrans( upsTrrbl.Tran );
                    }
                    else
                    {
                        upsTrrbl.Generic->eStatus = en_cd_NewConsumeTrans( upsTrrbl.Tran );
                    }
#else
                    upsTrrbl.Generic->eStatus = CD_UNSUPPORTED_TRANSPORT;
#endif
                }
                break;

            case TREQ_DELETE_TRANSPORT:     /* Class1 */
                if( EN_eEnState != EN_STATE_ONLINE )
                {
                    upsTrrbl.Generic->eStatus = EN_OFF_LINE;
                }
                else
                {
#ifdef  EN_USE_CLASS_1
                    if( upsTrrbl.Tran->fTx )
                    {
                        upsTrrbl.Generic->eStatus = en_cd_DelProduceTrans( upsTrrbl.Tran );
                    }
                    else
                    {
                        upsTrrbl.Generic->eStatus = en_cd_DelConsumeTrans( upsTrrbl.Tran );
                    }
#else
                    upsTrrbl.Generic->eStatus = CD_UNSUPPORTED_TRANSPORT;
#endif
                }
                break;

            case TREQ_HOLD_TRANSPORT:       /* Class1 */
                if( EN_eEnState != EN_STATE_ONLINE )
                {
                    upsTrrbl.Generic->eStatus = EN_OFF_LINE;
                }
                else
                {
                    upsTrrbl.Generic->eRequest  = TREQ_DELETE_TRANSPORT;
                    upsTrrbl.Generic->eStatus   = NA_SUCCESS;
                }
                break;

            case TREQ_REMOVE_ORG_FWD_TRANSPORT:     /* Class1,3 */
                if( EN_eEnState != EN_STATE_ONLINE )
                {
                    upsTrrbl.Generic->eStatus = EN_OFF_LINE;
                }
                else
                {
                    upsTrrbl.Generic->eStatus = en_cd_RemoveOrgFwdTransport( upsTrrbl.Tran );
                }
                break;

            case TREQ_REMOVE_TRG_FWD_TRANSPORT: /* Class1 */
                if( EN_eEnState != EN_STATE_ONLINE )
                {
                    upsTrrbl.Generic->eStatus = EN_OFF_LINE;
                }
                else
                {
                    upsTrrbl.Generic->eStatus = en_cd_RemoveTrgFwdTransport( upsTrrbl.Tran );
                }
                break;
            case TREQ_RESERVE_TRANSPORTS:   /* Class3 */
                if( EN_eEnState != EN_STATE_ONLINE )
                {
                    upsTrrbl.Generic->eStatus = EN_OFF_LINE;
                }
                else
                {
                    upsTrrbl.Generic->eStatus = en_cd_ReserveTransport( upsTrrbl.Tran );
                }
                break;

            case TREQ_START_TRANSPORTS:     /* Class3 */
                if( EN_eEnState != EN_STATE_ONLINE )
                {
                    upsTrrbl.Generic->eStatus = EN_OFF_LINE;
                }
                else
                {
                    upsTrrbl.Generic->eStatus = en_cd_StartTransport( upsTrrbl.Tran );
                }
                break;

            case TREQ_IO_BRIDGE_TRANSPORTS: /* Class1 */
                if( EN_eEnState != EN_STATE_ONLINE )
                {
                    upsTrrbl.Generic->eStatus = EN_OFF_LINE;
                }
                else
                {
#ifdef  CM_USE_IO_BRIDGE
                    upsTrrbl.Generic->eStatus = en_cd_C1BridgeTransport( upsTrrbl.Tran );
#endif
                }
                break;

            case TREQ_BRIDGE_TRANSPORTS:    /* Class3 */
                if( EN_eEnState != EN_STATE_ONLINE )
                {
                    upsTrrbl.Generic->eStatus = EN_OFF_LINE;
                }
                else
                {
                    upsTrrbl.Generic->eStatus = en_cd_C3BridgeTransport( upsTrrbl.Tran );
                }
                break;

            case TREQ_REMOVE_TRANSPORT:     /* Class3 */
                if( EN_eEnState != EN_STATE_ONLINE )
                {
                    upsTrrbl.Generic->eStatus = EN_OFF_LINE;
                }
                else
                {
                    upsTrrbl.Generic->eStatus = en_cd_RemoveTransport( upsTrrbl.Tran );
                }
                break;

            case TREQ_GO_ONLINE:
                /*
                ** Set IncarnationId
                */
                srand( time( NULL ) );
                CD_p[ CD_ETHERNET_PORT ].iIncarnationId = (UINT16)rand();
                /*
                ** Initialize network storage
                */
                TP_InitConfig();
                en_cd_InitTargetData();
                CD_p[ CD_ETHERNET_PORT ].lMacId = (UINT32)list_target_data.sS.s_sock.lSin_addr;
                en_s.fReqOnline = TRUE;
                GS_StartTask( &en_TaskSeed[ 2 ], 0 );       /* CIP_TID_EN_CD_PASSIVE_WAIT */
                GS_StartTask( &en_TaskSeed[ 3 ], 0 );       /* CIP_TID_EN_CD_OUTGOING */
                GS_StartTask( &en_TaskSeed[ 4 ], 0 );       /* CIP_TID_EN_CD_UDP_RECV */

                for( i = 0 ; i < EN_MAX_TCP_SOCKETS ; i++ )
                {
                    GS_StartTask( &en_TCPRecvTask[ i ], en_EncapTaskInfo[ i ].xRecvMid );
                    GS_StartTask( &en_TCPSendTask[ i ], en_EncapTaskInfo[ i ].xStartMid );
                }

#ifdef EN_USE_CLASS_1
#ifndef EN_USE_REAL_UDP
                GS_StartTask( &en_TaskSeed[ 6 ], 0 );       /* CIP_TID_EN_CD_CLASS1_RECV */
#endif
#endif
                EN_eEnState = EN_STATE_ONLINE;
                GS_RestartBitMsgTimer( en_s.xConCheckTimer );
#ifdef EN_USE_CLASS_1
#ifdef EN_USE_REAL_UDP
                GS_StartTask( &en_TaskSeed[ 6 ], 0 );       /* CIP_TID_EN_CD_CLASS1_SEND */
                ETN_Bind( en_cd_Class1RecvFunc, en_cd_Class1SendCmpFunc, EN_CD_RealRPITxExtCount, htons( CLASS1_UDP_PORT ) );
#endif
#endif
                break;

            case TREQ_CHANGE_MAC_ID:
                if( !en_s.fReqOnline )
                {
                    upsTrrbl.Generic->eStatus = CD_INVALID_REQUEST;
                }
                break;

            case TREQ_GET_DEVICE_LIST:
            case TREQ_NETWORK_WHO_RESPONSE:
                en_cd_ListIdentityRequest( upsTrrbl.DevLst );
                continue;

            case TREQ_TIMER_EXPIRED:
                if( !CD_TransportTimerTimeout( upsTrrbl.Timeout ) )
                {
                    GS_DeleteTrrbl( upsTrrbl.Generic );
                }
                else
                {
                    GS_PutMsgQueue( CM_xQid, upsTrrbl.Generic );
                }
                continue;

            default:
                break;
        }
        /*
        ** Return the tribble to the sender. All return info is already there.
        */
        GS_ReturnTrrbl( upsTrrbl.Generic );
    }
}

/*---------------------------------------------------------------------------
** EN_CD_TxUnscheduledTask( )
**---------------------------------------------------------------------------
*/
TASKRETURN  EN_CD_TxUnscheduledTask( TASKPARAM )
{
    CD_TransportRecordType  *pTr;
    cd_upsTrrblType         upsTrrbl;
    StatusType              eStatus;
    CB_ComBufType           *pCb;

    while( 1 )
    {
        eStatus = NA_SUCCESS;
        GS_MeasurePoint( CIP_TID_EN_CD_TX_UNSCH, 0xFF );
        upsTrrbl.Generic = GS_TakeMsgQueuePair( CD_p[ CD_ETHERNET_PORT ].xTxUnschedHiQid, CD_p[ CD_ETHERNET_PORT ].xTxUnschedLoQid );
        GS_MeasurePoint( CIP_TID_EN_CD_TX_UNSCH, 0x00 );

        switch( upsTrrbl.Generic->eRequest )
        {
            case TREQ_TX_FIXED_TAG:
                if( ( pCb = upsTrrbl.Packet->pComBuf ) != NULL )
                {
                    if( EN_eEnState != EN_STATE_ONLINE )
                    {
                        CB_DeleteComBuf( pCb );
                        eStatus = EN_OFF_LINE;
                    }
                    else
                    {
                        en_cd_TxFixedTagPacket( upsTrrbl.Packet );
                    }
                }
                break;

            case TREQ_RX_CLASS3_PACKET:
            case TREQ_RX_UNSCHEDULED_PACKET:
            case TREQ_TX_CLASS3_PACKET:
                if( ( pCb = upsTrrbl.Packet->pComBuf ) != NULL )
                {
                    if( EN_eEnState != EN_STATE_ONLINE )
                    {
                        CB_DeleteComBuf( pCb );
                        upsTrrbl.Packet->pComBuf = NULL;
                        eStatus = EN_OFF_LINE;
                    }
                    else
                    {
                        if( ( pTr = CD_LookupTransportRecord( upsTrrbl.Packet->iTransport ) ) != NULL )
                        {
                            eStatus = en_cd_TxClass3Packet( pTr, upsTrrbl.Packet, FALSE );
                        }
                        else
                        {
                            CB_DeleteComBuf( pCb );
                        	upsTrrbl.Packet->pComBuf = NULL;
                            eStatus = EN_TRANSPORT_NOT_EXIST;
                        }
                    }
                }
                else
                {
                    eStatus = EN_FAULT_TYPE;
                }
                break;

            case TREQ_TX_CLASS3_BRIDGE:
                if( ( pCb = upsTrrbl.Packet->pComBuf ) != NULL )
                {
                    if( EN_eEnState != EN_STATE_ONLINE )
                    {
                        CB_DeleteComBuf( pCb );
                        eStatus = EN_OFF_LINE;
                    }
                    else
                    {
                        if( ( pTr = CD_LookupTransportRecord( upsTrrbl.Packet->iTransport ) ) != NULL )
                        {
                            eStatus = en_cd_TxClass3Packet( pTr, upsTrrbl.Packet, TRUE );
                        }
                        else
                        {
                            CB_DeleteComBuf( pCb );
                        }
                    }
                }
                break;

            case TREQ_RX_DISCARD_PACKET:
                if( EN_eEnState != EN_STATE_ONLINE )
                {
                    if( ( pCb = upsTrrbl.Packet->pComBuf ) != NULL )
                    {
                        CB_DeleteComBuf( pCb );
                    }
                    eStatus = EN_OFF_LINE;
                }
                else
                {
                    en_cd_RxDiscardPacket( upsTrrbl.Packet );
                }
                break;

            case TREQ_RX_DISCARD_SOCKET:
                if( EN_eEnState != EN_STATE_ONLINE )
                {
                    upsTrrbl.Disc->eStatus = EN_OFF_LINE;
                    GS_ReturnTrrbl( upsTrrbl.Disc );
                }
                else
                {
                    en_cd_RxDiscardSocket( upsTrrbl.Disc );
                }
                continue;

            default:
                break;
        }
        if( ( upsTrrbl.Generic->xReturnQueue == CD_p[ CD_ETHERNET_PORT ].xTxUnschedHiQid ) ||
            ( upsTrrbl.Generic->xReturnQueue == CD_p[ CD_ETHERNET_PORT ].xTxUnschedLoQid ) )
        {
            GS_DeleteTrrbl( upsTrrbl.Generic );
        }
        else
        {
            upsTrrbl.Generic->eStatus = eStatus;
            GS_ReturnTrrbl( upsTrrbl.Generic );
        }
    }
}

#ifdef EN_USE_CLASS_1
#ifdef EN_USE_REAL_UDP
/*---------------------------------------------------------------------------
** EN_CD_RealRPITxExtCount( )
**---------------------------------------------------------------------------
*/
void    EN_CD_RealRPITxExtCount( void )
{
    en_SchTxListEntryType   *psSchTxList;
    UINT16                  iTxSize;
    UINT16                  iTxCheckSize;
    BOOL8                   fEvent = FALSE;

    iTxSize = 0;
    iTxCheckSize = 0;

    psSchTxList = en_s.psActiveSchTxList;
    for( ; ; )
    {
        if( ( psSchTxList = psSchTxList->pNext ) == en_s.psActiveSchTxList )
        {
            break;
        }
        if( psSchTxList->lTxCount == 0 )
        {
            continue;
        }
        psSchTxList->lTxCount--;
        if( psSchTxList->lTxCount == 0 )
        {
            /* 500μ間で送信可能な最大サイズ(=6250Byteの75％)を超えた場合は送信を次回に見送る */
            if( ( iTxCheckSize = ( iTxSize + psSchTxList->iTxSize ) ) <= EN_SCH_TX_MAX_SIZE )
            {
                iTxSize = iTxCheckSize;
                en_SchTxWaitRpi.pList[ en_SchTxWaitRpi.iWritep ] = psSchTxList;
                en_SchTxWaitRpi.iWritep = ( en_SchTxWaitRpi.iWritep < EN_SCH_TX_WAIT_TBL_MAX_INDEX ) ? en_SchTxWaitRpi.iWritep + 1 : 0;
                fEvent = TRUE;
            }
            else
            {
                psSchTxList->lTxCount = 1;
            }
        }
    }
    if( fEvent )
    {
        GS_SetEventIsr( CIP_EID_EN_CD_RPI_TX );
    }
}

/*---------------------------------------------------------------------------
** EN_CD_RealRPITxTask( )
**---------------------------------------------------------------------------
*/
TASKRETURN  EN_CD_RealRPITxTask( TASKPARAM )
{
    CD_TransportRecordType  *pTr;
    CPFHDR                  *psMsg;
    UINT8                   *pB;
    en_SchTxListEntryType   *psSchTxList;
    CPFHDR                  *pCpfhdr;
    UINT16                  iWritep;
    UINT16                  iSequenceCountSize;

    for( ; ; )
    {
        GS_MeasurePoint( CIP_TID_EN_CD_CLASS1_SEND, 0xFF );
        GS_WaitEvent( CIP_EID_EN_CD_RPI_TX );
        GS_MeasurePoint( CIP_TID_EN_CD_CLASS1_SEND, 0x00 );

        iWritep = en_SchTxWaitRpi.iWritep;
        while( en_SchTxWaitRpi.iReadp != iWritep )
        {
            if( ( psSchTxList = en_SchTxWaitRpi.pList[ en_SchTxWaitRpi.iReadp ] ) != NULL )
            {
                if( ( pTr = psSchTxList->pTransport ) != NULL )
                {
                    if( pTr->pTxCopyFunction != NULL )
                    {
                        if( ( UINT32 )( pB = (UINT8 *)( ( pTr->pTxCopyFunction )( pTr->xTxAppSpecific, pTr->iTxUniCode ) ) ) != NULL )
                        {
                            psMsg = (CPFHDR *)( pB + ENET_UDP_HEADER_SIZE );
                            if( psMsg->iAs_type != 0 )
                            {
                                ETN_SendCompleteProc();
                                if( psMsg->iAs_type != 0 )
                                {
                                    psSchTxList->lTxCount = 1;
                                    en_SchTxWaitRpi.iReadp = ( en_SchTxWaitRpi.iReadp < EN_SCH_TX_WAIT_TBL_MAX_INDEX ) ? en_SchTxWaitRpi.iReadp + 1 : 0;
                                    continue;
                                }
                            }
#ifndef BF_USE_SERVICE
                            pTr->iLeSeqCount++;
                            *(UINT16 *)( pB + EN_C1SEQUENCE_OFFSET_BYTE ) = UC_iTOiLe( pTr->iLeSeqCount );
#endif
                            UC_lTObSwap( (UINT8 *)&psMsg->aiAs_seq[ 0 ], pTr->lTxEncapSeqCount );
                            pTr->lTxEncapSeqCount++;
                            psMsg->iAs_type = UC_iTOiLe( CPF_TAG_ADR_SEQUENCED );
                            if( pTr->bTxHeaderFormat == CM_RI_ZERO_LENGTH )
                            {
                                iSequenceCountSize = ( pTr->bClass == CM_TCT_CLASS_0 ) ? 0 : 2;
                                pCpfhdr = (CPFHDR *)( (UINT8 *)pB + ENET_UDP_HEADER_SIZE );
                                if( ( EN_fTxRun ) && ( pCpfhdr->iDs_length == UC_iTOiLe( iSequenceCountSize ) ) )
                                {
                                    pCpfhdr->iDs_length = UC_iTOiLe( pTr->iDataSize + iSequenceCountSize );
                                    if( ETN_ChangeSend( (char *)pB, pTr->iDataSize + sizeof( CPFHDR ) + iSequenceCountSize ) != ETN_REALUDPSUCCESS )
                                    {
                                        psMsg->iAs_type = 0;
                                    }
                                }
                                else if( !( EN_fTxRun ) && ( pCpfhdr->iDs_length == UC_iTOiLe( pTr->iDataSize + iSequenceCountSize ) ) )
                                {
                                    pCpfhdr->iDs_length = UC_iTOiLe( iSequenceCountSize );
                                    if( ETN_ChangeSend( (char *)pB, sizeof( CPFHDR ) + iSequenceCountSize ) != ETN_REALUDPSUCCESS )
                                    {
                                        psMsg->iAs_type = 0;
                                    }
                                }
                                else
                                {
                                    if( ETN_RefreshSend( (char *)pB ) != ETN_REALUDPSUCCESS )
                                    {
                                        psMsg->iAs_type = 0;
                                    }
                                }
                            }
                            else
                            {
                                if( ETN_RefreshSend( (char *)pB ) != ETN_REALUDPSUCCESS )
                                {
                                    psMsg->iAs_type = 0;
                                }
                            }
                        }
                    }
                    psSchTxList->lTxCount = psSchTxList->lTxRate;
                }
            }
            en_SchTxWaitRpi.iReadp = ( en_SchTxWaitRpi.iReadp < EN_SCH_TX_WAIT_TBL_MAX_INDEX ) ? en_SchTxWaitRpi.iReadp + 1 : 0;
        }
    }
}

#else
/*---------------------------------------------------------------------------
** EN_CD_SockAPITxTask( )
**---------------------------------------------------------------------------
*/
TASKRETURN  EN_CD_SockAPITxTask( TASKPARAM )
{
    CD_TransportRecordType  *pTr;
    CPFHDR                  *msg;
    UINT8                   *pb;
    struct sockaddr_in      sto;
    ECE                     *psTagEce;
    en_SchTxListEntryType   *psSchTxList;
    UINT16                  iSequenceCountSize;

    while( 1 )
    {
        GS_MeasurePoint( CIP_TID_EN_CD_CLASS1_SEND, 0xFF );
        GS_DelayTask( EN_API_TIMER_TICK_PRIOD );
        GS_MeasurePoint( CIP_TID_EN_CD_CLASS1_SEND, 0x00 );

        psSchTxList = en_s.psActiveSchTxList;
        while( 1 )
        {
            if( ( psSchTxList = psSchTxList->pNext ) == en_s.psActiveSchTxList )
            {
                break;
            }
            if( ( pTr = psSchTxList->pTransport ) == NULL )
            {
                continue;
            }
            if( ( psTagEce = en_LookupGenTagEce( pTr->lCdLayerId ) ) == NULL )
            {
                continue;
            }
            if( pTr->pTxCopyFunction == NULL )
            {
                continue;
            }
            if( psSchTxList->lTxCount <= 1 )
            {
                psSchTxList->lTxCount = psSchTxList->lTxRate;

                msg = (CPFHDR *)psSchTxList->pbTxBuff;
                pb = (UINT8 *)&msg->iDs_length;
#ifndef BF_USE_SERVICE
                pTr->iLeSeqCount++;
                *(UINT16 *)pb = UC_iTOiLe( pTr->iLeSeqCount );
#endif
                ( pTr->pTxCopyFunction )( pTr->xTxAppSpecific, pb, pTr->iTxUniCode, pTr->iDataSize );
                UC_lTObSwap( (UINT8 *)&msg->aiAs_seq[ 0 ], pTr->lTxEncapSeqCount );
                pTr->lTxEncapSeqCount++;
                sto = psTagEce->sSa.sTransmit;

                iSequenceCountSize = ( pTr->bClass == CM_TCT_CLASS_0 ) ? 0 : 2;

                /* Send implicit message with "zero length format" */
                if( pTr->bTxHeaderFormat == CM_RI_ZERO_LENGTH )
                {
                    if( EN_fTxRun )
                    {
                        sendto( sClass1Ece.lSockFd, (char *)msg, pTr->iDataSize + sizeof( CPFHDR ) + iSequenceCountSize, 0, (struct sockaddr *)&sto, sizeof(struct sockaddr_in) );
                    }
                    else
                    {
                        sendto( sClass1Ece.lSockFd, (char *)msg, sizeof( CPFHDR ) + iSequenceCountSize, 0, (struct sockaddr *)&sto, sizeof(struct sockaddr_in) );
                    }
                }
                /* Send implicit message with "modeless format" or "32bit run/idle header format" */
                else
                {
                    sendto( sClass1Ece.lSockFd, (char *)msg, sizeof( CPFHDR ) + iSequenceCountSize, 0, (struct sockaddr *)&sto, sizeof(struct sockaddr_in) );
                }
            }
            else
            {
                psSchTxList->lTxCount--;
            }
        }
    }
}
#endif
#endif

/*---------------------------------------------------------------------------
** EN_C1RefreshSend()
**---------------------------------------------------------------------------
*/
#ifdef CM_USE_IO_BRIDGE
BOOL8   EN_C1RefreshSend( UINT16 iTid )
{
    CD_TransportRecordType  *pTr;
    UINT8                   *pB;
    BF_InstanceType         *pBfInstance;
    CPFHDR                  *psMsg;

    if( iTid == 0 )
    {
        return( FALSE );
    }
    if( ( pTr = CD_LookupTransportRecord( iTid ) ) == NULL )
    {
        return( FALSE );
    }
    pBfInstance = ( (cm_AppIfRecordType *)( pTr->xTxAppSpecific ) )->pBfInstance;
    pB = (UINT8 *)( &pBfInstance->abBuff[ pBfInstance->iCurrentIndex ][ 0 ] );
    psMsg = (CPFHDR *)( pB + ENET_UDP_HEADER_SIZE );
    UC_lTObSwap( (UINT8 *)&psMsg->aiAs_seq[ 0 ], pTr->lTxEncapSeqCount );
    pTr->lTxEncapSeqCount++;
    psMsg->iAs_type = UC_iTOiLe( CPF_TAG_ADR_SEQUENCED );
    ETN_RefreshSend( (char *)pB );
    return( TRUE );
}
#endif

#ifdef  EN_USE_CLASS1
/*---------------------------------------------------------------------------
** EN_RefreshClass1Recv()
**---------------------------------------------------------------------------
*/
void EN_RefreshClass1Recv( void )
{
    UINT32  fCritSts;
    CD_TransRecBuffType *pTransRecBuff;

    fCritSts = GS_EnterCritical();
    {
        pTransRecBuff = CD_s.psActiveTransRecs;
        while( 1 )
        {
            if( ( pTransRecBuff = pTransRecBuff->pNext ) == CD_s.psActiveTransRecs )
            {
                break;
            }
            else
            {
                pTransRecBuff->rec.fC1FirstMsgRec = FALSE;
            }
        }
    }
    GS_ExitCritical( fCritSts );
}
#endif  /* EN_USE_CLASS1 */

/*---------------------------------------------------------------------------
** EN_CD_Init( )
**---------------------------------------------------------------------------
*/
void    EN_CD_Init( AB_ParamType nParam )
{
	UINT16          i;
	UINT32          lTid;
	UINT32          lMid;
	UINT32          lEid;
//	GS_TaskSeedType xTaskSeed;

    switch( nParam )
    {
        case AB_CREATE_RESOURCE:
            /*
            ** Create the task.
            */
            for( i = 0 ; en_TaskSeed[ i ].xTid != GS_TID_NULL ; i++ )
            {
                GS_CreateTask( &en_TaskSeed[ i ] );
                AB_Wdt();
            }

            lTid = CIP_TID_EN_CD_ENCAP_RECV;
            for( i = 0 ; i < EN_MAX_TCP_SOCKETS ; i++ )
            {
                en_TCPRecvTask[ i ].xTid        = (GS_TaskType)lTid;
                en_TCPRecvTask[ i ].pFunc       = (GS_TaskFuncType)en_cd_EncapRecvTask;
                en_TCPRecvTask[ i ].nPrio       = CIP_PRI_EN_CD_ENCAP_RECV;
                en_TCPRecvTask[ i ].lStackSize  = CIP_STK_EN_CD_ENCAP_RECV;
                sprintf(recv_task_name[ i ], "CIP_EN_CD_ENCAP_RECV_TASK_%x", i);
                en_TCPRecvTask[ i ].pName       = recv_task_name[ i ];
                GS_CreateTask( &xTaskSeed );
                lTid++;
                AB_Wdt();
            }

            lTid = CIP_TID_EN_CD_ENCAP_SEND;
            for( i = 0 ; i < EN_MAX_TCP_SOCKETS ; i++ )
            {
                en_TCPSendTask[ i ].xTid        = (GS_TaskType)lTid;
                en_TCPSendTask[ i ].pFunc       = (GS_TaskFuncType)en_cd_EncapSendTask;
                en_TCPSendTask[ i ].nPrio       = CIP_PRI_EN_CD_ENCAP_SEND;
                en_TCPSendTask[ i ].lStackSize  = CIP_STK_EN_CD_ENCAP_SEND;
                sprintf(send_task_name[ i ], "CIP_EN_CD_ENCAP_SEND_TASK_%x", i);
                en_TCPSendTask[ i ].pName       = send_task_name[ i ];
                GS_CreateTask( &xTaskSeed );
                lTid++;
                AB_Wdt();
            }
            /*
            ** Create the event.
            */
            for( i = 0 ; en_EventSeed[ i ].xEid != GS_EID_NULL ; i++ )
            {
                GS_CreateEvent( en_EventSeed[ i ].xEid, en_EventSeed[ i ].pName );
                AB_Wdt();
            }
            lEid = CIP_EID_EN_CD_ENCAP_RELEASE;
            for( i = 0 ; i < EN_MAX_TCP_SOCKETS ; i++ )
            {
                sprintf(event_name[ i ], "CIP_ENCAP_RELEASE_Event_%x", i);
                GS_CreateEvent( (GS_EventType)lEid, event_name[ i ] );
                lEid++;
                AB_Wdt();
            }
            /*
            ** Create the semaphore.
            */
            for( i = 0 ; en_SemaphoreSeed[ i ].xSid != GS_SID_NULL ; i++ )
            {
                GS_CreateSemaphore( en_SemaphoreSeed[ i ].xSid, en_SemaphoreSeed[ i ].pName );
                AB_Wdt();
            }
            /*
            ** Create the message box.
            */
            for( i = 0 ; en_MsgBoxSeed[ i ].xMid != GS_MID_NULL ; i++ )
            {
                GS_CreateMsgBox( en_MsgBoxSeed[ i ].xMid, en_MsgBoxSeed[ i ].pName );
                AB_Wdt();
            }
            lMid = CIP_MID_EN_CD_ENCAP_RECV;
            for( i = 0 ; i < EN_MAX_TCP_SOCKETS ; i++ )
            {
                sprintf(recv_mbox_name[ i ], "CIP_EN_CD_ENCAP_RECV_Mbox_%x", i);
                GS_CreateMsgBox( (GS_MsgBoxType)lMid, recv_mbox_name[ i ] );
                lMid++;
                AB_Wdt();
            }
            lMid = CIP_MID_EN_CD_ENCAP_SEND;
            for( i = 0 ; i < EN_MAX_TCP_SOCKETS ; i++ )
            {
                sprintf(send_mbox_name[ i ], "CIP_EN_CD_ENCAP_SEND_Mbox_%x", i);
                GS_CreateMsgBox( (GS_MsgBoxType)lMid, send_mbox_name[ i ] );
                lMid++;
                AB_Wdt();
            }
            lMid = CIP_MID_EN_CD_ENCAP_TEMP;
            for( i = 0 ; i < EN_MAX_TCP_SOCKETS ; i++ )
            {
                sprintf(tmp_mbox_name[ i ], "CIP_EN_CD_ENCAP_TEMP_Mbox_%x", i);
                GS_CreateMsgBox( (GS_MsgBoxType)lMid, tmp_mbox_name[ i ] );
                lMid++;
                AB_Wdt();
            }

            lMid = CIP_MID_EN_CD_ENCAP_START;
            for( i = 0 ; i < EN_MAX_TCP_SOCKETS ; i++ )
            {
                sprintf(start_mbox_name[ i ], "CIP_EN_CD_ENCAP_START_Mbox_%x", i);
                GS_CreateMsgBox( (GS_MsgBoxType)lMid, start_mbox_name[ i ] );
                lMid++;
                AB_Wdt();
            }
            break;

        case AB_INIT_RESOURCE:
            EN_eEnState       = EN_STATE_INIT;
            en_s.fReqOnline   = FALSE;
            en_s.DevLstSave   = NULL;
            EN_fTxRun         = TRUE;
            en_fTxCurrentMode = TRUE;

            psFreePktbufRecs = NULL;
            for( i = 0 ; i < PKTBUF_TBL_MAX ; i++ )
            {
                sPktbufTable[ i ].pNext = psFreePktbufRecs;
                psFreePktbufRecs = &sPktbufTable[ i ];
            }

            psFreeIncHost = NULL;
            for( i = 0 ; i < EN_MAX_INCOMING_CONNECTIONS ; i++ )
            {
                UC_SetMem( (UINT8 *)&sIncHostList[ i ], 0, sizeof( ECE ) );
                sIncHostList[ i ].pNext = psFreeIncHost;
                psFreeIncHost = &sIncHostList[ i ];
            }
            psActiveIncHost = GS_MallocStatic( sizeof( LQ_QueueHeadNodeType ) );
            LQ_InitDoubleLinkQueue( psActiveIncHost );

            psFreeOutHost = NULL;
            for( i = 0 ; i < EN_MAX_OUTGOING_CONNECTIONS ; i++ )
            {
                UC_SetMem( (UINT8 *)&sOutHostList[ i ], 0, sizeof( ECE ) );
                sOutHostList[ i ].pNext = psFreeOutHost;
                psFreeOutHost = &sOutHostList[ i ];
            }
				psActiveOutHost = GS_MallocStatic( sizeof( LQ_QueueHeadNodeType ) );
				LQ_InitDoubleLinkQueue( psActiveOutHost );

				en_s.iConCheckIndex = 0;

				for( i = 0 ; i < ( CD_EN_GEN_TAG_MAX + 1 ) ; i++ )
				{
					en_s.asGenTags[ i ].eState = EN_GEN_TAG_STATE_UNUSE;
				}
#ifdef EN_USE_CLASS_1
				en_s.psFreeSchTxList = NULL;
				for( i = 0 ; i < CD_NUM_CLASS_1 ; i++ )
				{
					en_SchTxListRecs[ i ].pNext = en_s.psFreeSchTxList;
					en_s.psFreeSchTxList = &en_SchTxListRecs[ i ];
				}
				en_s.psActiveSchTxList = GS_MallocStatic( sizeof( LQ_QueueHeadNodeType ) );
				LQ_InitDoubleLinkQueue( en_s.psActiveSchTxList );
#ifdef  EN_USE_REAL_UDP
				en_SchTxWaitRpi.iReadp  = 0;
				en_SchTxWaitRpi.iWritep = 0;
#endif
#endif
				lTid = CIP_TID_EN_CD_ENCAP_RECV;
				lMid = CIP_MID_EN_CD_ENCAP_RECV;
				for( i = 0 ; i < EN_MAX_TCP_SOCKETS ; i++ )
				{
					en_EncapTaskInfo[ i ].xRecvTid  = lTid;
					en_EncapTaskInfo[ i ].xRecvMid  = lMid;
					en_EncapTaskInfo[ i ].iIndex    = i;
					lTid++;
					lMid++;
				}
				lTid = CIP_TID_EN_CD_ENCAP_SEND;
				lMid = CIP_MID_EN_CD_ENCAP_SEND;
				for( i = 0 ; i < EN_MAX_TCP_SOCKETS ; i++ )
				{
					en_EncapTaskInfo[ i ].xSendTid = lTid;
					en_EncapTaskInfo[ i ].xSendMid = lMid;
					lTid++;
					lMid++;
				}
				lMid = CIP_MID_EN_CD_ENCAP_TEMP;
				for( i = 0 ; i < EN_MAX_TCP_SOCKETS ; i++ )
				{
					en_EncapTaskInfo[ i ].xTempMid = lMid;
					lMid++;
				}

				lMid = CIP_MID_EN_CD_ENCAP_START;
				for( i = 0 ; i < EN_MAX_TCP_SOCKETS ; i++ )
				{
					en_EncapTaskInfo[ i ].xStartMid = lMid;
					lMid++;
				}

				lEid = CIP_EID_EN_CD_ENCAP_RELEASE;
				for( i = 0 ; i < EN_MAX_TCP_SOCKETS ; i++ )
				{
					en_EncapTaskInfo[ i ].xReleaseEid = lEid;
					lEid++;
				}
				en_s.psFreeEncapTaskRecs = NULL;
				for( i = 0 ; i < EN_MAX_TCP_SOCKETS ; i++ )
				{
					en_EncapTaskInfo[ i ].pNext = en_s.psFreeEncapTaskRecs;
					en_s.psFreeEncapTaskRecs = &en_EncapTaskInfo[ i ];
				}
				en_UDPTaskInfo.xSendTid = CIP_TID_EN_CD_UDP_SEND;
				en_UDPTaskInfo.xSendMid = CIP_MID_EN_CD_UDP_SEND;

				CD_p[ CD_ETHERNET_PORT ].lMacId             = 0;
				CD_p[ CD_ETHERNET_PORT ].iPortType          = CD_ETHERNET_TYPE;
				CD_p[ CD_ETHERNET_PORT ].iPortSize          = CD_ETHERNET_PORT_SIZE;
				CD_p[ CD_ETHERNET_PORT ].nLinkTimeout       = CD_ETHERNET_MIN_LINK_TIMEOUT;
				CD_p[ CD_ETHERNET_PORT ].bRetryLimit        = EN_UCMM_RETRY_LIMIT;
				CD_p[ CD_ETHERNET_PORT ].nUCMMTimeout       = CD_p[ CD_ETHERNET_PORT ].bRetryLimit * CD_p[ CD_ETHERNET_PORT ].nLinkTimeout;
				CD_p[ CD_ETHERNET_PORT ].nUCMMTimeoutPer2   = ( CD_p[ CD_ETHERNET_PORT ].nUCMMTimeout + 1 ) >> 1;
				CD_p[ CD_ETHERNET_PORT ].nForwardReqTime    = CD_ETHERNET_FORWARD_REQ_TIMEOUT;
				CD_p[ CD_ETHERNET_PORT ].nResetWaitTime     = CD_ETHERNET_RESET_WAIT_TIMEOUT;
				CD_p[ CD_ETHERNET_PORT ].bFixedTag          = EN_UCMM_FTAG;
				CD_p[ CD_ETHERNET_PORT ].bUcmmCodeOverRide  = UM_REQUEST_NO_RETRY;

				CD_p[ CD_ETHERNET_PORT ].lCipAbortRx        = 0;
				CD_p[ CD_ETHERNET_PORT ].lCipAbortTx        = 0;
				CD_p[ CD_ETHERNET_PORT ].lIpAbortRx         = 0;
				CD_p[ CD_ETHERNET_PORT ].lIpAbortTx         = 0;
				/*
				** Create the config task.
				*/
				CD_p[ CD_ETHERNET_PORT ].xConfigQid     = GS_NewTskMsg( CIP_TID_EN_CD_CONFIG, CIP_EID_EN_CD_CONFIG_QUEUE );
				/*
				** Create the tx unscheduled task.
				*/
				CD_p[ CD_ETHERNET_PORT ].xTxUnschedLoQid = GS_NewTskMsg( CIP_TID_EN_CD_TX_UNSCH, CIP_EID_EN_CD_TX_UNSCH_QUEUE );
				CD_p[ CD_ETHERNET_PORT ].xTxUnschedHiQid = GS_NewMsgQueue( CIP_EID_EN_CD_TX_UNSCH_QUEUE );
				break;

		case AB_START_TASK:
			GS_StartTask( &en_TaskSeed[ 0 ], 0 );   /* CIP_TID_EN_CD_CONFIG */
			GS_StartTask( &en_TaskSeed[ 1 ], 0 );   /* CIP_TID_EN_CD_TX_UNSCH */
			break;
	}
}

