/****************************************************************************
**
** File Name
** ---------
**
** CM_BRIDGE.H
**
*****************************************************************************
**
** Description
** -----------
**
** Private definitions for the originator portion of the
** Connection Manager Object.
**
*****************************************************************************
*/
/****************************************************************************
**
** (C)  Copyright OMRON Corporation 2001 : All Rights Reserved
**
*****************************************************************************
*/
#ifndef CM_BRIDGE_H
#define CM_BRIDGE_H

/****************************************************************************
**
** Typedefs
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
**
** cm_UnconnSendRecordType
**
**---------------------------------------------------------------------------
*/
typedef struct cm_UnconnSendRecordType
{
	/*
   	** Information needed to handle the double linked list of conn records.
   	*/
   	LQ_DOUBLE_LINK_HEADER( cm_UnconnSendRecordType );

	CD_PacketTrrblType	*pRetTrrbl;
   	CB_ComBufType       *pRetComBuf;
	UINT8				bConnectionPath_size;
	UINT8				bPriorityTickTime;
   	UINT8   			bTimeoutTicks;
	UINT8				*pMessagePDU;
	UINT16				iMessage_size;
   	UINT16    			iPort;
   	UINT32          	lDestMac;
#ifdef  CD_GN_OBJECTS
   	UINT16    			iLeTransId;
#endif
}
cm_UnconnSendRecordType;

/*---------------------------------------------------------------------------
**
** CM_LeUnSendReqType
**
**---------------------------------------------------------------------------
*/
typedef struct CM_LeUnSendReqType
{
	UINT8	bPriorityTickTime;
   	UINT8   bTimeoutTicks;
	UINT16	iLeMessage_size;
	UINT8	iMessagePDU;
	/* Connection Path... */
}
CM_LeUnSendReqType;

/****************************************************************************
**
** Private data
**
*****************************************************************************
*/
extern	LQ_QueueHeadNodeType	cmbs_sUnRecordList;

/****************************************************************************
**
** Private Services
**
*****************************************************************************
*/
#ifdef	CD_GN_OBJECTS
void					cm_ConnRecordRetryInit			( CM_ConnectionRecordType *pConnRecord );
#endif
cm_UnconnSendRecordType	*cm_FindBridgeConnection		( void *xUserHandle );
#ifdef  CD_GN_OBJECTS
BOOL8   				cm_IssueUnClientReq				( cm_UnconnSendRecordType *psUnConnRecord, UINT8 *pbGRC, UINT16 *piERC, UINT16 iBridgeCount, CM_BridgeTidRecType *pBridgeTidRec );
#else
BOOL8   				cm_IssueUnClientReq				( cm_UnconnSendRecordType *psUnConnRecord, UINT8 *pbGRC, UINT16 *piERC, UINT16 iBridgeCount );
#endif
#ifdef CM_USE_IO_BRIDGE
cm_AppIfRecordType		*cm_BridgeAppOpen				( UINT16 iDataSizeByte, UINT16 iOrgPort, UINT32 lOrgMacId, UINT16 iTrgPort, UINT32 lTrgMacId, UINT32 lConnId, BOOL8 fMulticast );
void					cm_BridgeAppClose				( cm_AppIfRecordType *pAppIfRecord );
cm_AppIfRecordType		*cm_SearchAppMultiOrg			( UINT16 iOrgPort, UINT32 lOrgMacId, UINT32 lConnId );
cm_AppIfRecordType		*cm_SearchAppMultiTrg			( cm_AppIfRecordType *pCurrentApp, UINT16 iTrgPort, UINT32 lTrgMacId, UINT32 lConnId );
void 					cm_BridgeAppInfoSet				( CM_ConnectionRecordType *pConnRecord, CM_ConnectionRecordType *pLinkRecord );
BOOL8					cm_BridgeTxGetBuff				( void *pAppSpecific, UINT16 iTxUniCode, UINT16 **piBuff );
void					*cm_BridgeTxLock				( void *pAppSpecific, UINT16 iTxUniCode );
#endif

/****************************************************************************
**
** Public Services
**
*****************************************************************************
*/
EXTFUNC void			cm_ProcessUnSendReply			( UM_ClientTrrblType *pTrrbl );
EXTFUNC	void			cm_ProcessUnconnectedSend		( CD_PacketTrrblType *pTrrbl );
EXTFUNC	CB_ComBufType	*cm_BuildBridgeFwdOpen			( CM_ConnectionRecordType *pConnRecord, UINT16 *piBridgeCount );
EXTFUNC	void			cm_IssueBridgeFwdOpen			( CM_ConnectionRecordType *pConnRecord );
EXTFUNC	void			cm_IssueBridgeFwdClose			( CM_ConnectionRecordType *pConnRecord );
#ifdef CM_USE_IO_BRIDGE
EXTFUNC	void			cm_IssueC1BridgeTransport		( CM_ConnectionRecordType *pConnRecord, CM_ConnectionRecordType *pLinkRecord );
#endif
EXTFUNC	void			cm_IssueC3BridgeTransport		( CM_ConnectionRecordType *pConnRecord, CM_ConnectionRecordType *pLinkRecord );
EXTFUNC	void			cm_ProcessBridgeFwdOpen			( CD_PacketTrrblType *pTrrbl, CM_ConnectionRecordType *pConnRecord );
#ifdef	CM_USE_LARGE_FOPEN
EXTFUNC	void			cm_ProcessBridgeLargeFwdOpen	( CD_PacketTrrblType *pTrrbl, CM_ConnectionRecordType *pConnRecord );
EXTFUNC	CB_ComBufType	*cm_BuildBridgeLargeFwdOpen		( CM_ConnectionRecordType *pConnRecord, UINT16 *piBridgeCount );
EXTFUNC	void			cm_IssueBridgeLargeFwdOpen		( CM_ConnectionRecordType *pConnRecord );
#endif
EXTFUNC	void			cm_ProcessBridgeFwdClose		( CD_PacketTrrblType *pTrrbl, CM_ConnectionRecordType *pConnRecord );
EXTFUNC	void			cm_BridgeContinueOpening		( CM_ConnectionRecordType *pConnRecord );
EXTFUNC	void			cm_BridgeContinueClosing		( CM_ConnectionRecordType *pConnRecord );

#endif

