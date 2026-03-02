/****************************************************************************
**
** File Name
** ---------
**
** CM_TARGT.H
**
*****************************************************************************
**
** Description
** -----------
**
** Private definitions for the target portion of the
** Connection Manager Object.
**
*****************************************************************************
*/
/****************************************************************************
**
** (C)	Copyright OMRON Corporation 1999 : All Rights Reserved
**
*****************************************************************************
*/
#ifndef CM_TARGT_H
#define CM_TARGT_H

/****************************************************************************
**
** Constants
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
**
** Connection processing state & steps completed bit masks.
** Used in setting/reading iState in connection record.
**
**---------------------------------------------------------------------------
*/
/*
** Reserve, start, delete transport processing steps.
*/
#define CM_PT_R_TRAN_ISSUED 	0x00000001
#define CM_PT_R_TRAN_RETURNED	0x00000002
#define CM_PT_S_TRAN_ISSUED 	0x00000004
#define CM_PT_S_TRAN_RETURNED	0x00000008
#define CM_PT_D_TRAN_ISSUED 	0x00000010
#define CM_PT_D_TRAN_RETURNED	0x00000020
#define CM_PT_F_TRAN_ISSUED 	0x00000040
#define CM_PT_F_TRAN_RETURNED	0x00000080
/*
** Steps completed in talking to the object being connected to.
*/
#define CM_PT_AO_ISSUED 		0x00000100
#define CM_PT_AO_RETURNED		0x00000200
#define CM_PT_AOC_ISSUED		0x00000400
#define CM_PT_AOC_RETURNED		0x00000800
#define CM_PT_AC_ISSUED 		0x00001000
#define CM_PT_AC_RETURNED		0x00002000
/*
** Bridge
*/
#define CM_PT_B_SET_TAG 		0x00000100
#define CM_PT_B_TRAN_ISSUED 	0x00000200
#define CM_PT_B_TRAN_RETURNED	0x00000400
/*
** Steps completed in talking to the target node (connection originator only).
*/
#define CM_PT_FO_ISSUED 		0x00004000
#define CM_PT_FO_RETURNED		0x00008000
#define CM_PT_FC_ISSUED 		0x00010000
#define CM_PT_FC_RETURNED		0x00020000

/*
** Socket close request
*/
#define CM_PT_S_SOCKC_NOREQ   	0x00040000
#define CM_PT_S_SOCKC_ISSUED	0x00080000
#define CM_PT_S_SOCKC_RETURNED	0x00100000
/*---------------------------------------------------------------------------
**
** cm_StateType
**
**---------------------------------------------------------------------------
*/
typedef enum  cm_StateType
{
	CM_INITIAL,
	CM_RUN
}
cm_StateType;

/*---------------------------------------------------------------------------
**
** cm_ForwardReqCode
**
**---------------------------------------------------------------------------
*/
#ifdef	CD_GN_OBJECTS
typedef enum  cm_ForwardReqCode
{
	CM_FWD_CODE_OPEN,
#ifdef	CM_USE_LARGE_FOPEN
	CM_FWD_CODE_LARGE_OPEN,
#endif
	CM_FWD_CODE_CLOSE,
	CM_FWD_CODE_TIMEOUT
}
cm_ForwardReqCode;
#endif

/****************************************************************************
**
** Typedefs
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
**
** cm_ForwardReqRecType
**
**---------------------------------------------------------------------------
*/
#ifdef	CD_GN_OBJECTS
typedef struct cm_ForwardReqRecType
{
	LQ_DOUBLE_LINK_HEADER( cm_ForwardReqRecType );
	cm_ForwardReqCode	eReqCode;
	GS_TrrblType		*pTrrbl;
}
cm_ForwardReqRecType;
#endif

/*---------------------------------------------------------------------------
**
** cm_CloseReqRecType
**
**---------------------------------------------------------------------------
*/
typedef struct cm_CloseReqRecType
{
	LQ_DOUBLE_LINK_HEADER( cm_CloseReqRecType );
	UINT16	iId;
}
cm_CloseReqRecType;

/*---------------------------------------------------------------------------
**
** cm_TagType
**
**---------------------------------------------------------------------------
*/
typedef union cm_TagType
{
	UINT8			BYTE[ 4 ];
	UINT32			DWORD;
	struct {
		LeUINT16	iLeConnNumber;	 /* Second and third gen tag bytes	 */
		UINT8		bMacId; 		 /* First gen tag byte				 */
		UINT8		bAbandoned; 	 /* Connection Type Identifier		 */
	} T24;
}
cm_TagType;

/*---------------------------------------------------------------------------
**
** cm_CurrentRecType
**
**---------------------------------------------------------------------------
*/
typedef struct cm_CurrentRecType
{
	BOOL8	fForward;
	UINT16	iRecordId;
	UINT16	iDisPortId;
	UINT32	lDisMacId;
}
cm_CurrentRecType;

/*---------------------------------------------------------------------------
**
** Private data for the connection manager's use.
**
**---------------------------------------------------------------------------
*/
typedef struct cm_DataType
{
	/*
	** Dummy head node in connection record list.
	*/
	LQ_QueueHeadNodeType	xQueueConnRecords;
	CM_ConnectionRecordType *psFreeConnectionRec;
	/*
	** Details for selecting a connection identifier.
	*/
	UINT16					iConnId;
	BOOL8					fConnIdWrapped;
	UINT8					bAllowClass1;
	BOOL8					fC1ExtTargetEnable;
	UINT16					iC1OwnerCount;
	UINT16					iC3OwnerCount;
	cm_CloseReqRecType		*psActiveCloseReq;
	cm_CloseReqRecType		*psFreeCloseReq;
#ifdef	CD_GN_OBJECTS
	CM_BridgeTidRecType		*psFreeBridgeTidRec;
	cm_CurrentRecType		sCurrentRec;
	cm_ForwardReqRecType	*psActiveForwardReq;
	cm_ForwardReqRecType	*psFreeForwardReq;
#endif
#ifdef CM_USE_IO_BRIDGE
	cm_AppIfRecordType		*psActiveAppIfReq;
	cm_AppIfRecordType		*psFreeAppIfReq;
#endif
}
cm_DataType;

/*---------------------------------------------------------------------------
**
** Union of pointers to all tribble types used by the connection manager.
** Helps to eliminate those unsightly type casts.
**
**---------------------------------------------------------------------------
*/
typedef union cm_upsTrrblType
{
	GS_TrrblType				*Generic;
	CD_PacketTrrblType			*Packet;
	CD_TimeoutTrrblType 		*Timeout;
	CD_TransportTrrblType		*Transport;
	CD_C1CloseTrrblType 		*SyClose;
	CM_AppOpenCloseTrrblType	*AppOpenClose;
	CM_OriginateTrrblType		*Originate;
	CM_C1AllowTrrblType 		*C1Allow;
	UM_ClientTrrblType			*Client;
}
cm_upsTrrblType;

/****************************************************************************
**
** Globals
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
**
** Data structure holding private globals.
**
**---------------------------------------------------------------------------
*/
extern cm_DataType cm_s;

/****************************************************************************
**
** Services
**
*****************************************************************************
*/
EXTFUNC CM_ConnectionRecordType *cm_MallocConnRec				( void );
EXTFUNC void					cm_FreeConnRec					( CM_ConnectionRecordType *pConnRecord );
EXTFUNC BOOL8					cm_ConnClosingCheck				( CM_ConnectionRecordType *pConnRecord );
EXTFUNC void					cm_CloseReqRegist				( UINT16 iRecordId );
#ifdef	CD_GN_OBJECTS
EXTFUNC BOOL8					cm_ForwardReqRegistCheck		( CD_PacketTrrblType *pTrrbl, BOOL8 fClose );
EXTFUNC BOOL8					cm_ForwardReqRegistSet			( cm_ForwardReqCode eReqCode, GS_TrrblType *pTrrbl );
#endif
EXTFUNC UINT32					cm_TimeOutCalculation			( UINT32 lBaseTime, UINT8 bMultiplier );
EXTFUNC void					cm_BuildFwdErrorReply			( CB_ComBufType *pComBuf,
															  		LeUINT16	  iLeOConnectionSn,
															  		LeUINT16	  iLeOVendorId,
															  		UINT32		  lLeODeviceSn,
															  		UINT8		  bServiceCode,
															  		UINT8		  bGRC,
															  		UINT16		  iORC,
															  		UINT8		  bRemainingPathSizeWord );
EXTFUNC void					cm_BuildFwdErrorReplyAdd		( CB_ComBufType *pComBuf,
															  		LeUINT16	  iLeOConnectionSn,
															  		LeUINT16	  iLeOVendorId,
															  		UINT32		  lLeODeviceSn,
															  		UINT8		  bServiceCode,
															  		UINT8		  bGRC,
															  		UINT8		  iAddStatusSize,
															  		UINT16		  *iAddStatus,
															  		UINT8		  bRemainingPathSizeWord );
EXTFUNC void					cm_ContinueClosing				( CM_ConnectionRecordType *pConnRecord );
EXTFUNC void					cm_ContinueOpening				( CM_ConnectionRecordType *pConnRecord );
EXTFUNC void					cm_ContinueProcessing			( CM_ConnectionRecordType *pConnRecord );
EXTFUNC CM_ConnectionRecordType *cm_FindConnectionVendor		( UINT16 iPort, UINT16 iOVendorId, UINT32 lODeviceSn, UINT16 iOConnectionSn );
EXTFUNC CM_ConnectionRecordType *cm_FindDuplicateConnection 	( CM_ConnectionRecordType *pConnRecord );
EXTFUNC CM_ConnectionRecordType *cm_FindRecordId				( UINT16 iRecordId );
EXTFUNC void					cm_IssueAppOpenClose			( CM_ConnectionRecordType *pConnRecord );
EXTFUNC void					cm_IssueFwdReply				( CM_ConnectionRecordType *pConnRecord, BOOL8 fOpen );
EXTFUNC void					cm_IssueNewTransport			( CM_ConnectionRecordType *pConnRecord, BOOL8 fTx );
EXTFUNC void					cm_IssueReserveTransport		( CM_ConnectionRecordType *pConnRecord );
EXTFUNC void					cm_IssueStartTransport			( CM_ConnectionRecordType *pConnRecord );
EXTFUNC void					cm_IssueDeleteTransports		( CM_ConnectionRecordType *pConnRecord );
EXTFUNC void					cm_IssueRemoveOrgFwdTransport  	( CM_ConnectionRecordType *pConnRecord );
EXTFUNC void					cm_IssueRemoveTrgFwdTransport  	( CM_ConnectionRecordType *pConnRecord );
EXTFUNC void					cm_IssueRemoveTransport 		( CM_ConnectionRecordType *pConnRecord );
#ifdef CD_SM_OBJECTS
EXTFUNC BOOL8					cm_TimeOutValueCheck			( UINT32 lApi, CM_ConnectionRecordType *psConnRecord );
#endif
EXTFUNC void					cm_ProcessAppClose				( CM_AppOpenCloseTrrblType *pTrrbl );
EXTFUNC void					cm_ProcessAppOpen				( CM_AppOpenCloseTrrblType *pTrrbl );
EXTFUNC void					cm_ProcessAppOpenComplete		( CM_AppOpenCloseTrrblType *pTrrbl );
EXTFUNC void					cm_ProcessDeleteTransport		( CD_TransportTrrblType *pTrrbl );
EXTFUNC void					cm_ProcessRemoveOrgFwdTransport	( CD_TransportTrrblType *pTrrbl );
EXTFUNC void					cm_ProcessRemoveTrgFwdTransport	( CD_TransportTrrblType *pTrrbl );
EXTFUNC void					cm_ProcessRemoveTransport		( CD_TransportTrrblType *pTrrbl );
EXTFUNC void					cm_ProcessNewTransport			( CD_TransportTrrblType *pTrrbl );
EXTFUNC void					cm_ProcessReserveTransport		( CD_TransportTrrblType *pTrrbl );
EXTFUNC void					cm_ProcessStartTransport		( CD_TransportTrrblType *pTrrbl );
EXTFUNC void					cm_ProcessBridgeTransport		( CD_TransportTrrblType *pTrrbl );
#ifdef CM_USE_IO_BRIDGE
EXTFUNC void					cm_ProcessIoBridgeTransport		( CD_TransportTrrblType *pTrrbl );
#endif
EXTFUNC UINT8					cm_ParseIoiPath 				( CM_ConnectionRecordType *pConnRecord, UINT8 *pbPath, INT16 iSize, UINT16 *piObjStatus );
EXTFUNC BOOL8					cm_GetMacFromPath				( UINT8 *pbPath, UINT16 *piSegSize, UINT16 *piPort, UINT32 *plMacId, UINT16 *piObjStatus );
EXTFUNC BOOL8					cm_ParseNetworkPath 			( UINT8 *pbPath, UINT8 *pbPathSizeWord, BOOL8 *pfBridge, UINT16 *piObjStatus );
#ifdef ENABLE_SAMSUNG_SPEC
EXTFUNC	UINT8					*cm_ParseNetworkCPUPath			( UINT8 *pbPath );
#endif
EXTFUNC void					cm_ProcessFwdOpen				( CD_PacketTrrblType *pTrrbl, BOOL8 fTReq );
#ifdef	CM_USE_LARGE_FOPEN
EXTFUNC void					cm_ProcessLargeFwdOpen			( CD_PacketTrrblType *pTrrbl, BOOL8 fTReq );
#endif
EXTFUNC void					cm_ProcessFwdClose				( CD_PacketTrrblType *pTrrbl, BOOL8 fTReq );
EXTFUNC void					cm_ProcessC1CloseReq			( void );
#ifdef	CD_GN_OBJECTS
EXTFUNC void					cm_ForwardReprocessing			( void );
#endif
EXTFUNC void					cm_ProcessC1TrgExtStatus		( CD_PacketTrrblType *pTrrbl, BOOL8 fReq );
EXTFUNC void					cm_ProcessNewRxPacket			( cm_upsTrrblType upsTrrbl );
EXTFUNC void					cm_ProcessTimer 				( CD_TimeoutTrrblType *pTrrbl, BOOL8 fTReq );
EXTFUNC void					cm_ProcessC1Enable				( CM_C1AllowTrrblType *pTrrbl );
EXTFUNC void					cm_ProcessC1Disable 			( CM_C1AllowTrrblType *pTrrbl );
EXTFUNC UINT16					cm_SelectRecordId				( void );
#ifdef CD_SM_OBJECTS
EXTFUNC void					cm_UnpackSchedule				( CM_ConnectionRecordType *psConnRecord, UINT8 bSchedule );
#endif
EXTFUNC void					cm_ProcessImAlive				( CD_PacketTrrblType *pTrrbl );

#endif

