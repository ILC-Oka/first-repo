/****************************************************************************
**
** File Name
** ---------
**
** UM_SERVR.H
**
*****************************************************************************
**
** Description
** -----------
**
** Unconnected Message Manager Server private interfaces.
**
** This source file contains the interface definitions which are private to
** the Unconnected Message Manager Server.
**
*****************************************************************************
*/
/****************************************************************************
**
** (C)  Copyright OMRON Corporation 1999 : All Rights Reserved
**
*****************************************************************************
*/
#ifndef UM_UCMM_H
#define UM_UCMM_H

/****************************************************************************
**
** Constants
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
**
** Masks and General Constants
**
**---------------------------------------------------------------------------
*/
#define UM_SIZE_ACK         0x08       /* size in bytes of UCMM ack msgs  */
#define UM_SIZE_HEADER      0x04       /* size in bytes of UCMM header    */
#define UM_CODE_OFFSET      0x04       /* ucmm code is at this offset     */
#define UM_TIMEOUT_OFFSET   0x05       /* ucmm timeout is at this offset  */
#define UM_HEADER_OFFSET    0x06       /* ucmm header is at this offset   */

/****************************************************************************
**
** Typedefs
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
**
** UCMM transaction record pointer union type.
**
**---------------------------------------------------------------------------
*/
typedef union um_TransRecPtrType
{
   	struct um_TransRecType        	*Common;
	struct um_ServerTransRecType  	*Server;
   	struct um_ClientTransRecType	*Client;
}
um_TransRecPtrType;

/*---------------------------------------------------------------------------
**
** UCMM transaction record selector enumeration.
**
**---------------------------------------------------------------------------
*/
typedef enum um_TransRecSelectorType
{
	UM_SERVER,                 /* Server Selector */
   	UM_CLIENT                  /* Client Selector */
}
um_TransRecSelectorType;

/*---------------------------------------------------------------------------
**
** This tribble structure is used with the TREQ_UCMM_SERVER_TIMER_EXPIRED
** and also the TREQ_UCMM_CLIENT_TIMER_EXPIRED tribble request codes for
** notification of UCMM timeouts (for both retry and response timeouts).
**
**---------------------------------------------------------------------------
*/
typedef struct um_TimeoutTrrblType
{
   GS_TRRBL_HEADER;
   um_TransRecPtrType upsTransRec;     /* pointer to appropriate transrec  */
}
um_TimeoutTrrblType;

/*---------------------------------------------------------------------------
**
** UCMM transaction record states for both server and client processing.
**
**---------------------------------------------------------------------------
*/
typedef enum um_TransRecStateType
{
   	UM_TRANSREC_IDLE,          	/* Transaction Record is in free list (idle) */
   	UM_SERVER_WAIT_RESPONSE,   	/* Server waiting for response from object   */
   	UM_SERVER_RESPONSE_SENT,   	/* Server waiting for client response Ack    */
   	UM_CLIENT_REQUEST_SENT,    	/* Client waiting for Ack back from server   */
   	UM_CLIENT_WAIT_RESPONSE,   	/* Client waiting for response from server   */
   	UM_CLIENT_ABORT_MASTER_REC,
   	UM_CLIENT_ABORT_SLAVE_REC
}
um_TransRecStateType;

/*---------------------------------------------------------------------------
**
** UCMM transaction record common fields.  Used for the processing of both
** UCMM client side requests and server side responses.  Both client and
** server have additional data stored in their respective transaction record
** types.
**
**---------------------------------------------------------------------------
*/
typedef struct um_TransRecType
{
   	LQ_DOUBLE_LINK_HEADER( um_TransRecType );
   	enum um_TransRecStateType   eState;       	/* transaction record state   	*/
   	UINT16                      iRetry;       	/* Packet retry counter       	*/
   	GS_TimerType                pTimer;       	/* Response and Retry timer   	*/
   	um_TimeoutTrrblType			*pToT;         	/* Timeout tribble pointer    	*/
	BOOL8						fTimerStart;
}
um_TransRecType;

/*---------------------------------------------------------------------------
**
** UCMM server transaction record.
**
**---------------------------------------------------------------------------
*/
typedef struct um_ServerTransRecType
{
   	struct um_TransRecType  sCommon;       	/* nested structure definition   */
 	CD_PacketTrrblType		*pTrrbl;		/* pointer to request tribble    */
   	CB_ComBufType          	*pResponse;     /* response packet from object   */
   	UINT16                  iTransRecNo;  	/* Transaction record no.     	*/
   	UINT16                  iPort;         	/* Communications Port No.       */
   	UINT32                 	lSrcMac;       	/* Src Mac addr of request       */
   	UINT8                   bFixedTag;     	/* UCMM fixed tag (0x83 or 0x88) */
	UINT8                   bUcmmCode;     	/* UCMM Request link code        */
   	void					*xCdHandle;     /* handle for use by cd layer    */
}
um_ServerTransRecType;

/*---------------------------------------------------------------------------
**
** UCMM tribble pointer union type.
**
**---------------------------------------------------------------------------
*/
typedef union um_TrrblPtrType
{
   	GS_TrrblType        *Generic;
   	CD_PacketTrrblType  *Packet;
   	um_TimeoutTrrblType	*Timeout;
   	UM_ClientTrrblType	*Request;
	CD_DiscardTrrblType	*Disc;
	UM_TxAbortTrrblType	*TxAbort;
}
um_TrrblPtrType;

/****************************************************************************
**
** Globals
**
*****************************************************************************
*/
extern um_TransRecType 	*um_psActiveServerTransRecs;
extern um_TransRecType 	*um_psFreeServerTransRecs;
extern UINT8 			um_fRunning;

/****************************************************************************
**
** Services
**
*****************************************************************************
*/
EXTFUNC um_TransRecPtrType 	um_AllocateServerTransRec		( UINT8 bUcmmCode, UINT16 iTransRecNo, GS_MSecType nRespTimeout, CD_PacketTrrblType *pTrrbl );
EXTFUNC void 				um_DeallocateServerTransRec		( um_TransRecPtrType upsTR );
EXTFUNC void				um_AbortServerTransRecs			( UINT32 lMacId, UINT16 iPort );
EXTFUNC void 				um_InitServer					( void );
EXTFUNC um_TransRecPtrType 	um_MatchServerTransRec			( UINT16 iTransRecNo, CD_PacketTrrblType *pTrrbl );
um_TransRecPtrType 			um_NewTransRec					( um_TransRecSelectorType eType );
EXTFUNC void 				um_PrependUcmmHeader			( CB_ComBufType *pCB, UINT8 bUcmmCode, UINT8 bUcmmTimeout, UINT16 iUcmmRecNo );
EXTFUNC void 				um_ProcessObjectResponse		( CD_PacketTrrblType *pTrrbl );
EXTFUNC void 				um_ProcessReceivedUcmmPacket	( CD_PacketTrrblType *pTrrbl );
EXTFUNC void 				um_ProcessResponseAck			( CD_PacketTrrblType *pTrrbl, UINT16 iUcmmRecNo );
EXTFUNC void 				um_ProcessServerDatagram		( CD_PacketTrrblType *pTrrbl );
EXTFUNC void 				um_ProcessServerRequest			( CD_PacketTrrblType *pTrrbl, UINT8 bUcmmCode, UINT8 bTimeout, UINT16 iUcmmRecNo );
EXTFUNC void 				um_ProcessServerTimeout			( um_TimeoutTrrblType *pTrrbl );
EXTFUNC void 				um_SendUcmmLinkMsg				( UINT8  bUcmmCode, UINT16 iTransRecNo, UINT16 iPort, UINT32 lDestMac, UINT8 bFixedTag );
EXTFUNC void		 		um_StopTransRecTimer			( um_TransRecPtrType upsTR );
EXTFUNC void				um_AbortCountUp					( UINT32 *plCount );

#endif

