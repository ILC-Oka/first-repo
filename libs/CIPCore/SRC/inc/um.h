/****************************************************************************
**
** File Name
** ---------
**
** UM.H
**
*****************************************************************************
**
** Description
** -----------
**
** This source file contains the public interface definitions for the
** Unconnected Message Manager (UCMM).
**
*****************************************************************************
*/
/****************************************************************************
**
** (C)	Copyright OMRON Corporation 1999 : All Rights Reserved
**
*****************************************************************************
*/
#include <cb.h> 		/* ComBuf support								   */
#include <cd.h> 		/* Communications Device public interfaces		   */

#ifndef UM_H
#define UM_H

/****************************************************************************
**
** Constants
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
**
** UCMM Control Byte Codes
**
**---------------------------------------------------------------------------
*/
/*
** Request codes.
** These are used to select which type of client request to issue.
*/
#define UM_REQUEST_ACKED	0x02   /* UCMM request w/ ack			  */
#define UM_REQUEST_NO_ACK	0x07   /* UCMM request w/o ack			  */
#define UM_REQUEST_NO_RETRY 0x08   /* UCMM request w/o ack or retry   */
#define UM_DATAGRAM 		0x04   /* UCMM datagram 				  */

/*
** Response and ack codes.
** These are used internally by the UCMM protocol.
*/
#define UM_REQUEST_ACK		0x01   /* UCMM request acknowledgement	  */
#define UM_RESPONSE 		0x03   /* UCMM response 				  */
#define UM_RESPONSE_ACK 	0x05   /* UCMM response acknowledgement   */
#define UM_RESPONSE_NO_ACK	0x06   /* UCMM response w/o ack 		  */

/****************************************************************************
**
** Typedefs
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
**
** UM_AbortCountType
**
**---------------------------------------------------------------------------
*/
typedef struct UM_AbortCountType
{
	UINT32	lRequest;
	UINT32	lTimeout;
}
UM_AbortCountType;

/*---------------------------------------------------------------------------
**
** UM_DiagCountType
**
**---------------------------------------------------------------------------
*/
#ifdef UM_USE_DIAGNOSTIC
typedef struct UM_DiagCountType
{
	UINT32	lSrvDuplicate;
	UINT32	lSrvTimeInsuffe;
	UINT32	lSrvRecOut;
	UINT32	lSrvUnRouting;
	UINT32	lSrvNotWaitRespAck;
	UINT32	lSrvTimeOut;
	UINT32	lSrvImAlive;
	UINT32	lSrvNotWaitResp;
	UINT32	lSrvNoRespData;
	UINT32	lCliNoSendTrrbl;
	UINT32	lCliTimeInsuffe;
	UINT32	lCliRecOut;
	UINT32	lCliTimeOut;
}
UM_DiagCountType;
#endif

/*---------------------------------------------------------------------------
**
** UCMM packet header data type.
**
**---------------------------------------------------------------------------
*/
typedef struct UM_UcmmHeaderType
{
	UINT8	bLinkControl;		 /* UCMM Link Control Byte					*/
	UINT8	bResponseTime;		 /* UCMM Response Timeout (encoded) 		*/
	UINT16	iTransID;			 /* UCMM transaction id and sequence no.	*/
}
UM_UcmmHeaderType;

/*---------------------------------------------------------------------------
**
** Tribble used to initiate UCMM client requests.
** Used with the TREQ_UCMM_CLIENT_REQUEST tribble request codes.
**
**---------------------------------------------------------------------------
*/
typedef struct UM_ClientTrrblType
{
	GS_TRRBL_HEADER;						/* the standard tribble header							*/
	void					*xUserHandle;	/* Handle for use by task issuing the client request	*/
	CB_ComBufType			*pRequest;		/* request combuf pointer								*/
	CB_ComBufType			*pResponse; 	/* response combuf pointer								*/
	GS_MSecType 			nTimeout;		/* millisecond response timeout 						*/
	UINT8					bFixedTag;		/* set to either 0x83 or 0x88							*/
	UINT8					bUcmmCode;		/* UCMM client request link code						*/
	UINT16					iPort;			/* communications port number							*/
	UINT32					lDestMac;		/* destination Mac-Id									*/
	void					*pConnRecord;
	CD_ClientMessageType	sMessageType;
	UINT8					bRemainHops;
	UINT8					bRemainingPathSize;
	UINT16					iExtStatus;
#ifdef EN_USE_CLASS_1
	UINT16					iOTPort;
	UINT16					iTOPort;
	UINT32					lOTAddr;
	UINT32					lTOAddr;
#endif
#ifdef CD_GN_OBJECTS
	void					*pBridgeTidRec;
#endif
	UINT32					lUserTimeout;
}
UM_ClientTrrblType;

/*---------------------------------------------------------------------------
**
** UM_TxAbortTrrblType
**
**---------------------------------------------------------------------------
*/
typedef struct UM_TxAbortTrrblType
{
	GS_TRRBL_HEADER;
	UINT16	iPort;
	UINT16	iTransID;
	UINT16	iExtStatus;
	BOOL8	fSocketOpen;
}
UM_TxAbortTrrblType;

/****************************************************************************
**
** Globals
**
*****************************************************************************
*/
extern	GS_MsgQueueType 	UM_xQid;
extern	UM_AbortCountType	UM_ServerAbortCount[ CD_LAST_PORT + 1 ];

#ifdef UM_USE_DIAGNOSTIC
extern	UM_DiagCountType	UM_DiagCount;
#endif

/****************************************************************************
**
** Public Services
**
*****************************************************************************
*/
EXTFUNC UINT8		UM_EncodeResponseTimeout	( GS_MSecType nTimeOut );
EXTFUNC GS_MSecType UM_DecodeResponseTimeout	( UINT8 bTimeout );
EXTFUNC TASKRETURN	UM_ObjectTask				( TASKPARAM );
EXTFUNC void		UM_Init 					( AB_ParamType nParam );

#define UM_SrvReqAbortCountGet( x ) ( UM_ServerAbortCount[ ( x ) ].lRequest )
#define UM_SrvTimAbortCountGet( x ) ( UM_ServerAbortCount[ ( x ) ].lTimeout )
#define UM_SrvReqAbortCountClr( x ) ( UM_ServerAbortCount[ ( x ) ].lRequest = 0 )
#define UM_SrvTimAbortCountClr( x ) ( UM_ServerAbortCount[ ( x ) ].lTimeout = 0 )

#endif

