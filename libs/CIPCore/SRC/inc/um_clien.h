/****************************************************************************
**
** File Name
** ---------
**
** UM_CLIEN.H
**
*****************************************************************************
**
** Description
** -----------
**
** Unconnected Message Manager Client private interfaces.
**
** This source file contains the interface definitions which are private to
** the Client side of the Unconnected Message Manager.
**
*****************************************************************************
*/
/****************************************************************************
**
** (C)	Copyright OMRON Corporation 1999 : All Rights Reserved
**
*****************************************************************************
*/
#ifndef UM_CLIEN_H
#define UM_CLIEN_H

/****************************************************************************
**
** Data Types
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
**
** um_CleanupType
**
**---------------------------------------------------------------------------
*/
typedef enum um_CleanupType
{
   	UM_TR_ABORT,
   	UM_TR_TIMEOUT,
   	UM_TR_RX_RESPONSE
}
um_CleanupType;

/*---------------------------------------------------------------------------
**
** um_ClientTransRecType
**
**---------------------------------------------------------------------------
*/
typedef struct um_ClientTransRecType
{
	struct um_TransRecType	sCommon;	   	/* nested structure definition	 	*/
   	UM_ClientTrrblType		*pReqTrrbl;    	/* ptr to client request tribble 	*/
   	UINT16					iCiTransRecNo;
   	UINT16					iLcTransRecNo;
   	UINT16					iCrTransRecNo;
}
um_ClientTransRecType;

/*---------------------------------------------------------------------------
**
** um_ClientDiscardSockRecType
**
**---------------------------------------------------------------------------
*/
typedef struct um_ClientDiscardSockRecType
{
	LQ_DOUBLE_LINK_HEADER( um_ClientDiscardSockRecType );
	UINT16	iPort;
	UINT32	lMacId;
}
um_ClientDiscardSockRecType;

/****************************************************************************
**
** Globals
**
*****************************************************************************
*/
/* --------------- CIPCore.ini-file Setting ----------------------- */
/*
extern	um_TransRecType 			*um_apsClientTransRecPtrs[];
extern	um_ClientDiscardSockRecType	um_ClientDiscardSockRec[];
*/
extern	um_TransRecType 			**um_apsClientTransRecPtrs;
extern	um_ClientDiscardSockRecType	*um_ClientDiscardSockRec;
/* --------------- CIPCore.ini-file Setting End ------------------- */

extern	um_ClientDiscardSockRecType	*pActiveDiscardSockRec;
extern	um_ClientDiscardSockRecType	*pFreeDiscardSockRec;
extern	UINT16						um_CurrentClientTransRec;

/****************************************************************************
**
** Services
**
*****************************************************************************
*/
EXTFUNC um_TransRecPtrType	um_AllocateClientTransRec	( UM_ClientTrrblType *pTrrbl );
EXTFUNC um_TransRecPtrType 	um_GetClientTransRecPtr		( UINT16 iPort, UINT32 lMacId, UINT16 iUcmmRecNo );
EXTFUNC void				um_ClientMallocDiscardSock	( UINT16 iPort, UINT32 lMacId );
EXTFUNC void				um_ClientFreeDiscardSock	( UINT16 iPort, UINT32 lMacId );
EXTFUNC BOOL8				um_ClientFindDiscardSock	( UINT16 iPort, UINT32 lMacId );
EXTFUNC void				um_ClientSetAbortSlave		( UM_ClientTrrblType *pReqTrrbl, BOOL8 fTimeOut, UINT16 iExtStatus );
EXTFUNC void				um_ClientSlaveDiscardSock	( UINT16 iPort, UINT32 lMacId );
EXTFUNC void 				um_InitClient				( void );
EXTFUNC void 				um_ProcessClientRequest		( UM_ClientTrrblType *pReqTrrbl );
EXTFUNC void 				um_ProcessClientTimeout		( um_TimeoutTrrblType *pTrrbl );
EXTFUNC void				um_ProcessClientDiscardSock	( CD_DiscardTrrblType *pTrrbl );
EXTFUNC void				um_ProcessClientOverflow	( CD_PacketTrrblType *pTrrbl );
EXTFUNC void				um_ProcessTxAbortPacket		( UM_TxAbortTrrblType *pTrrbl );
EXTFUNC void 				um_ProcessRequestAck		( CD_PacketTrrblType *pTrrbl, UINT16 iUcmmRecNo );
EXTFUNC void 				um_ProcessResponse			( CD_PacketTrrblType *pTrrbl, UINT16 iUcmmRecNo, UINT16 iSendAck );
EXTFUNC void 				um_QueueTransmitRequest		( UM_ClientTrrblType *pReqTrrbl );
EXTFUNC void 				um_TransRecCleanup			( um_TransRecPtrType upsTR, um_CleanupType eCalledFrom );

#endif

