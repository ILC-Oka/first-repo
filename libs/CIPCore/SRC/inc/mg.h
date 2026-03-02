/****************************************************************************
**
** File Name
** ---------
**
** MG.H
**
*****************************************************************************
**
** Description
** -----------
**
** This module contains the public interfaces for Message utility.
**
*****************************************************************************
*/
/****************************************************************************
**
** (C)	Copyright OMRON Corporation 2001 : All Rights Reserved
**
*****************************************************************************
*/
#ifndef MG_H
#define MG_H

#define MG_EXPMSG_LIMIT_PER_CONNECTION 16

/****************************************************************************/
/* typedefs */
/****************************************************************************/
/*--------------------------------------------------------------------------
** mg_C3ExpMsgRecordType
**--------------------------------------------------------------------------
*/
typedef struct mg_C3ExpMsgRecordType
{
	LQ_DOUBLE_LINK_HEADER( mg_C3ExpMsgRecordType );
	void			*xUserHandle;		/* CIPCore Msg						*/
	UINT32			lAPPHandle;			/* Application Handle				*/
	UINT16			iSequenceCount;		/* SequenceCountNumber				*/
	UINT16			iPad;
	INT32			lMessageID;
} mg_C3ExpMsgRecordType;

/*--------------------------------------------------------------------------
** mg_C3ExpMsgRecordQueueType
**--------------------------------------------------------------------------
*/
typedef struct MG_C3ExpMsgRecordQueueType
{
	LQ_QueueHeadNodeType		xActiveQueueC3ExpMsgRecord;
	mg_C3ExpMsgRecordType		*psFreeQueueC3ExpMsgRecord;
} mg_C3ExpMsgRecordQueueType;

/*--------------------------------------------------------------------------
** mg_C3ExpMsgRecordListType
**--------------------------------------------------------------------------
*/
typedef struct MG_C3ExpMsgRecordListType
{
	LQ_DOUBLE_LINK_HEADER( MG_C3ExpMsgRecordListType );
	mg_C3ExpMsgRecordQueueType	mg_C3ExpMsgRecordQueue;
	mg_C3ExpMsgRecordType 		mg_C3ExpMsgRecord[ MG_EXPMSG_LIMIT_PER_CONNECTION ];
	UINT32						lMacId;							/* Target NetworkAddress					*/
	UINT16						iPortId;						/* PortID									*/
	UINT16						iConnectionHandle;				/* ConnectionHandle(ConnectionRecordID) 	*/
	UINT16						iTransportId;					/* TransportID								*/
	UINT16						iLastSequenceCount;				/* Last SequenceCount at This Connection	*/
	BOOL8						fSequenceCountWrapped;			/* SequenceCountWrapped						*/
	UINT8						bPad[3];
	void*						xOpenUserHandle;				/* OpenRec xUserHandle						*/
} MG_C3ExpMsgRecordListType;

/*---------------------------------------------------------------------------
** mg_C3ExpMsgRecordListQueueType
**---------------------------------------------------------------------------
*/
typedef struct mg_C3ExpMsgRecordListQueueType
{
	LQ_QueueHeadNodeType			xActiveQueueC3ExpMsgRecordList;
	MG_C3ExpMsgRecordListType		*psFreeQueueC3ExpMsgRecordList;
} MG_C3ExpMsgRecordListQueueType;


/* --------------- CIPCore.ini-file Setting ----------------------- */
/*---------------------------------------------------------------------------
** mg_RegObjRecType
**---------------------------------------------------------------------------
*/
typedef struct mg_RegObjRecType
{
   	LQ_DOUBLE_LINK_HEADER( mg_RegObjRecType );
	NA_AddObj3ParamType	xParam;
} mg_RegObjRecType;

/*--------------------------------------------------------------------------
** mg_ExpMsgServerTblType
**--------------------------------------------------------------------------
*/
typedef struct mg_ExpMsgServerTblType
{
	BOOL8 				fUse;
	CD_PacketTrrblType	*pTrrbl;
} mg_ExpMsgServerTblType;

/* --------------- CIPCore.ini-file Setting End ------------------- */

/****************************************************************************
**
** Services
**
*****************************************************************************
*/
EXTFUNC StatusType					MG_UcmmClientSend				( NA_SendMsgParamType *pNaSendMsgParam, GS_MsgQueueType xReturnQueue, void *xUserHandle );
EXTFUNC	StatusType					MG_AddAppObject					( NA_AddObj3ParamType *pAddObjParam, GS_MsgQueueType xReturnQueue, void *xUserHandle, BOOL8 fClientInfo );
EXTFUNC	StatusType					MG_AddAppObject3				( NA_AddObj3ParamType *pAddObjParam, GS_MsgQueueType xReturnQueue, void *xUserHandle );
EXTFUNC StatusType					MG_DelAppObject					( NA_DelObjParamType *pDelObjParam, GS_MsgQueueType xReturnQueue, void *xUserHandle );
EXTFUNC void						MG_RespAddAppObject				( NA_AddObj3ParamType *pAddObjParam, StatusType eStatus );
EXTFUNC	void						MG_RespDelAppObject				( NA_DelObjParamType *pDelObjParam, StatusType eStatus );
EXTFUNC BOOL8						MG_MatchSrvCodeRegObjRecs		( UINT16 iServiceCode );
EXTFUNC void						MG_RxExplicit					( void *pParam, GS_TrrblType *pTrrbl );
EXTFUNC void						MG_RxExplicit2					( void *pParam, GS_TrrblType *pTrrbl );
EXTFUNC void						MG_RxExplicit3					( void *pParam, GS_TrrblType *pTrrbl );
EXTFUNC void 						MG_RespRxExplicit				( UINT32 lNaHandle, UINT8* pExpMsgData, UINT16 iExpMsgDataSize );
EXTFUNC void						MG_Init							( AB_ParamType nParam );

EXTFUNC StatusType 					MG_C3ConnectionOpen				( NA_C3ConnectionOpenParamType* psNA_C3ConnectionOpenParam , GS_MsgQueueType xReturnQueue , void* xUserHandle);
EXTFUNC	StatusType 					MG_C3ConnectionClose			( NA_C3ConnectionCloseParamType* psNA_C3ConnectionCloseParam , GS_MsgQueueType xReturnQueue , void* xUserHandle);
EXTFUNC	StatusType 					MG_C3ClientMessageSend			( NA_C3MessageParamType* psNA_C3MessageSendParam , GS_MsgQueueType xReturnQueue , void* xUserHandle);
EXTFUNC NA_MessageType* 			MG_C3ClientMessageReceive( CD_PacketTrrblType *pTrrbl, UINT32 *plAppHandle, UINT16 *piConnectionHandle, INT32 *lMessageID );
EXTFUNC MG_C3ExpMsgRecordListType*	MG_FindC3ExpMsgRecordList		( UINT16 iRecordID, BOOL8 fConnRecUse );
EXTFUNC MG_C3ExpMsgRecordListType*  MG_AllocateC3ExpMsgRecordList   ( UINT16 iPortID, UINT32 lMacID, UINT16 iRecordID, UINT16 iTransportID, void* xUserHandle );

EXTFUNC void 						MG_DeallocateC3ExpMsgRecordList	( UINT16 iRecordID );

#endif

