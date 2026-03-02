/****************************************************************************
**
** File Name
** ---------
**
** CC_OBJ.H
**
*****************************************************************************
**
** Description
** -----------
**
** Private interfaces for the Connection Scheduling/Configuration Objects.
**
*****************************************************************************
*/
/****************************************************************************
**
** (C)	Copyright OMRON  Corporation. 1999 : All Rights Reserved
**
*****************************************************************************
*/
#ifndef CC_OBJ_H
#define CC_OBJ_H

/****************************************************************************
**
** Constants
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
**
** Number of attributes in a connection/schedule record.
** Used to generalize parsing a create or set attribute.
**
**---------------------------------------------------------------------------
*/
#define CC_NUM_ATTRIBUTES	  		17

/*---------------------------------------------------------------------------
**
** Number of attributes which is settable in a connection/schedule record.
** Used to generalize parsing a create or set attribute.
**
**---------------------------------------------------------------------------
*/
#define	CC_NUM_OF_IA_SETTABLE		14

/*---------------------------------------------------------------------------
**
** Bit message bit assignments.
**
**---------------------------------------------------------------------------
*/
#define CC_WATCHDOG_BIT 	  		0x0001
#define CC_OPEN_CONN_BIT	  		0x0002
#define CC_TARGET_RESP_BIT	  		0x0004
#define CC_IM_ALIVE_WAIT_BIT   		0x0008
#define CC_ERROR_WAIT_BIT			0x0020

#ifdef	CS_USE_SERVICE
#define CS_WATCHDOG_BIT 	  		0x0010
#endif
/*---------------------------------------------------------------------------
**
** Watchdog timer and connection open retry timer durations.
**
**---------------------------------------------------------------------------
*/
#define CC_WATCHDOG_TIME	  		60000L
#define CC_OPEN_CONN_TIME	  		20L
#define CC_TARGET_RESP_TIME			100L
#define CC_IM_ALIVE_WAIT_TIME		2000L
#define CC_ERROR_WAIT_TIME			1500L

#ifdef CS_USE_SERVICE
#define CS_WATCHDOG_TIME	  		60000L
#endif

#define CC_TARGET_RESP_MAX_COUNT	4		/* 10s / ( ( CC_MAX_INSTANCES / 10 ) * CC_TARGET_RESP_TIME ) */

#define CC_MAX_FWD_REQUEST			16

/*---------------------------------------------------------------------------
**
** Processing states of the connection records.
**
**---------------------------------------------------------------------------
*/
#define CC_PS_OPENED		  		0x0001
#define CC_PS_OPENING		  		0x0002
#define CC_PS_CLOSED		  		0x0004
#define CC_PS_CLOSING		  		0x0008

#define CC_CONN_STS_CLOSE_STOP	   	0x00
#define CC_CONN_STS_REQ_WAIT  	  	0x01
#define CC_CONN_STS_REQ_COMPLETE   	0x02

#define CC_REC_BUFFER_SIZE		 	( ( sizeof( cc_LeRecordHeaderType ) + CC_INSTANCE_REC_SIZE ) * CC_MAX_INSTANCES )

#define CC_MAX_GET_STATUS_COUNT   	( ( ( CD_MAX_UNSCHEDULED_DATA_SIZE - sizeof( CI_GoodReplyHeaderType ) ) - sizeof( CC_GetStatusHeaderType ) )	\
										/ sizeof( CC_GetStatusInstanceType ) )

/*---------------------------------------------------------------------------
**
** Processing states of the Forward Open Request.
**
**---------------------------------------------------------------------------
*/
#define	CC_FWD_OPEN_IDLE			0x0000
#define	CC_FWD_OPEN_REQUESTING		0x0001
#define	CC_FWD_OPEN_TIMEOUT			0x0002
#define	CC_FWD_OPEN_ERROR_WAIT		0x0004

/*---------------------------------------------------------------------------
**
** Connection enbale status
**
**---------------------------------------------------------------------------
*/
#define	CC_ENABLE_CONN_STATUS_OK		0x00
#define CC_ENABLE_CONN_STATUS_CLOSE		0x01
#define CC_ENABLE_CONN_STATUS_STOP		0x02

/****************************************************************************
**
** Typedefs
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
**
** cc_InsIndexQueueType
**
**---------------------------------------------------------------------------
*/
typedef struct cc_InsIndexQueueType
{
   	LQ_DOUBLE_LINK_HEADER( cc_InsIndexQueueType );
	UINT16	iIndex;
}
cc_InsIndexQueueType;

/*---------------------------------------------------------------------------
**
** cc_FwdReqIndexType
**
**---------------------------------------------------------------------------
*/
typedef struct cc_FwdReqIndexType
{
	UINT32					lMacId;
	cc_InsIndexQueueType	*pCurrentIndexQueue;
	cc_InsIndexQueueType	*pActiveIndexQueue;
	UINT16					iState;
}
cc_FwdReqIndexType;

/*---------------------------------------------------------------------------
**
** cc_FwdReqTblType
**
**---------------------------------------------------------------------------
*/
typedef struct cc_FwdReqTblType
{
	UINT16					iMaxTbl;
	UINT16					iCurrentTbl;
	cc_InsIndexQueueType	*pFreeIndexQueue;
	cc_FwdReqIndexType		sFwdReqIndex[ CC_MAX_INSTANCES ];
	UINT16					iReqNum;
}
cc_FwdReqTblType;

/*---------------------------------------------------------------------------
**
** cc_C1TblUpdateIndType
**
**---------------------------------------------------------------------------
*/
typedef struct cc_C1TblUpdateIndType
{
	ST_CmOrgRegistConTblType	sHeader;
	ST_OrgConParamType			sParam[ CC_MAX_INSTANCES ];
}
cc_C1TblUpdateIndType;

/*---------------------------------------------------------------------------
**
** cc_C3TblUpdateIndType
**
**---------------------------------------------------------------------------
*/
typedef struct cc_C3TblUpdateIndType
{
	ST_CmGenRegistConTblType	sHeader;
	UINT16						iInstanceId[ CC_MAX_INSTANCES ];
}
cc_C3TblUpdateIndType;

/*---------------------------------------------------------------------------
**
** Internal state of the CC object.
**
**---------------------------------------------------------------------------
*/
typedef enum cc_StateType
{
   	CC_POWER_UP,
   	CC_IDLE,
   	CC_EDITING,
   	CC_NV_WRITING
}
cc_StateType;

/*---------------------------------------------------------------------------
**
** Temporary connection record attribute data type for use during initial
** parsing of create and set attribute requests and record construction.
** Holds the size of the fixed length portion of the attribute, details
** about the variable length portion and how to determine how big that
** is, the total size after calculation amd a pointer to the data
** for each attribute.
**
**---------------------------------------------------------------------------
*/
typedef struct cc_AttrParseType
{
   	UINT16	iSizeFixed;
   	UINT16	iSizeOffset;
   	UINT16	iSizeLength;
   	UINT16	iSizeMultiplier;
   	UINT16	iSize;
   	void	*psData;
}
cc_AttrParseType;

/*---------------------------------------------------------------------------
**
** First portion of a compressed connection record.
** Useful for quick access to the size and state info.
** Although the header portion of the record has no little endian data,
** the remainder of the record does so name this struct accordingly.
**
**---------------------------------------------------------------------------
*/
typedef struct cc_LeRecordHeaderType
{
   	/*
   	** Total record size.
   	** Record state.
   	** Connection manager's id for this connection.
   	*/
   	UINT16	iSize;
   	UINT16	iState;
   	UINT16	iRecordId;
   	UINT16	iInstanceId;
}
cc_LeRecordHeaderType;

/*---------------------------------------------------------------------------
**
** Structure of structure pointers into the various bits and pieces of
** a compressed connection record.
** Size and state are for internal use only.
** The remainder of the structures represent individual instance attributes
** and are in the order of a get or set attribute all request.
**
**---------------------------------------------------------------------------
*/
typedef struct cc_LeRecordAccessType
{
   	UINT16						   *piSize;
   	UINT16						   *piState;
   	UINT16						   *piRecordId;
   	UINT16						   *piInstanceId;
   	CC_LeIAConnStatusType		   *psLeConnStatus;
   	CC_LeIAConnFlagsType		   *psLeConnFlags;
   	CC_LeIADeviceIdType 		   *psLeDeviceId;
   	CC_LeIAInstanceNumberType	   *psLeInstanceNumber;
   	CC_LeIAConnParamsType		   *psLeConnParams;
   	CC_LeIAConnPathType 		   *psLeConnPath;
   	CC_LeIAModuleConfigType 	   *psLeModuleConfig1;
	CC_LeIAModuleConfigType 	   *psLeModuleConfig2;
   	CC_LeIAConnNameType 		   *psLeConnName;
   	CC_LeIAImpDefinedType	 	   *psLeImpDefined;
   	CC_LeIAImpDefinedDetailType	   *psLeImpDetails;
   	CC_LeIADeviceIdType 		   *psLeProxyDeviceId;
   	CC_LeIASafetyParamType		   *psLeSafetyParam;
   	CC_LeIAConnParamCRCType		   *psLeConnParamCRC;
   	CC_LeIAConfigInstanceType	   *psLeConfigInstance;
   	CC_LeIAIdAllocationType		   *psLeIdAllocation;
   	CC_LeIATargetConnSerialNumType *psLeTargetConnSerialNum;
   	CC_IAConnDisableType		   *psConnDisable;
}
cc_LeRecordAccessType;

/*---------------------------------------------------------------------------
**
** First portion of the connection path attribute in a connection record.
** This is where the schedule information is stashed for connections
** we originate.  The format is a little different for target connections.
**
**---------------------------------------------------------------------------
*/
typedef struct cc_ConnPathType
{
   	UINT8  	bOpenPathSize;
   	UINT8  	bClosePathSize;

   	UINT8  	bOTNetSeg;
   	UINT8  	bOTSchedule;
   	UINT8  	bPortSeg;
   	UINT8  	bMacId;
   	UINT8  	bTONetSeg;
   	UINT8  	bTOSchedule;
}
cc_ConnPathType;

typedef struct cc_ConnPathTargetType
{
	UINT8  	bOpenPathSize;
  	UINT8  	bClosePathSize;

   	UINT8  	bClassSeg;
   	UINT8  	bClass;
   	UINT8  	bInstanceSeg;
   	UINT8  	bInstance;
   	UINT8  	bConnPointSegRx;
   	UINT8  	bConnPointRx;
   	UINT8  	bConnPointSegTx;
   	UINT8	bConnPointTx;
}
cc_ConnPathTargetType;

/*---------------------------------------------------------------------------
**
** cc_NvReqSaveType
**
**---------------------------------------------------------------------------
*/
typedef  struct  cc_NvReqSaveType
{
	CD_PacketTrrblType	*psTrrbl;
	CB_ComBufType  		*pComBuf;
}
cc_NvReqSaveType;

/*---------------------------------------------------------------------------
**
** cc_ClDlReqSaveType
**
**---------------------------------------------------------------------------
*/
typedef  struct  cc_ClDlReqSaveType
{
	CD_PacketTrrblType	*psTrrbl;
	CB_ComBufType  		*pComBuf;
   	UINT16		   		iInstance;
   	BOOL8				fForwardClose;
   	BOOL8				fDeleteAll;
}
cc_ClDlReqSaveType;

/*---------------------------------------------------------------------------
**
** cc_RecBuffType
**
**---------------------------------------------------------------------------
*/
typedef struct cc_RecBuffType
{
	UINT32	lTotalSize;
	UINT8	abRec[ CC_REC_BUFFER_SIZE ];
	UINT8	bCurrentRecord[ CC_MAX_INSTANCES ][ sizeof( cc_LeRecordHeaderType ) + CC_INSTANCE_REC_SIZE ];
}
cc_RecBuffType;

/*---------------------------------------------------------------------------
**
** cc_OpenErrorStsType
**
**---------------------------------------------------------------------------
*/
typedef struct cc_OpenErrorStsType
{
	UINT8	bCCStatus;
	UINT8	bGenStatus;
	UINT16	iExtStatus;
}
cc_OpenErrorStsType;

/*---------------------------------------------------------------------------
**
** cc_InsMacPortKeyType
**
**---------------------------------------------------------------------------
*/
typedef struct cc_InsMacPortKeyType
{
	UINT32			lMacId;
	UINT16			iPortId;
	CI_KeyType		sKey;
	NaStatusType	eStatus;
}
cc_InsMacPortKeyType;

/*---------------------------------------------------------------------------
**
** CC object internal data structure.
**
**---------------------------------------------------------------------------
*/
typedef struct cc_DataType
{
	cc_StateType			eState;
	UINT32		   			lNetSignature;
	UINT16					iInstances;
	UINT16					iMaxInstance;
	UINT16					iTrgRespIndex;
	BOOL8					fImAliveWait;
	UINT16					iUcmmReqIndex;
	BOOL8					fInternalEnabledConns;
	UINT8  					bEnabledConns[ CC_MAX_INSTANCES ];
	cc_OpenErrorStsType		sOpenError[ CC_MAX_INSTANCES ];
	UINT16					aiTrgErrCount[ CC_MAX_INSTANCES ];
	cc_LeRecordHeaderType	*apsLeRecordData[ CC_MAX_INSTANCES ];
	cc_LeRecordHeaderType	*apsLeBackupRecordData[ CC_MAX_INSTANCES ];
	cc_AttrParseType		asAttrParse[ CC_NUM_ATTRIBUTES ];
	UINT16				  	iNVIndex;
	UINT16				  	iNVCurrent;
	UINT16				  	iNVSize;
	CD_PacketTrrblType 		*pNVTrrbl;
	UINT8					bNVService;
	GS_TimerType			xOpenTimer;
	GS_TimerType			xWdtTimer;
	GS_TimerType			xTrgTimer;
	GS_TimerType			xImAliveWaitTimer;
	GS_TimerType			xErrorWaitTimer;
	cc_NvReqSaveType		sNvReqSave;
	cc_ClDlReqSaveType		sDlReqSave;
	cc_ClDlReqSaveType		sClReqSave;
	cc_C1TblUpdateIndType	sC1TblUpdateInd;
	cc_C3TblUpdateIndType	sC3TblUpdateInd;
}
cc_DataType;

/*---------------------------------------------------------------------------
**
** Union of pointers to all tribble types used by the CC/CS objects.
** Helps to eliminate those unsightly type casts.
**
**---------------------------------------------------------------------------
*/
typedef union cc_upsTrrblType
{
   	GS_TrrblType			*Generic;
   	GS_BitMsgTrrblType		*BitMsg;
   	CD_PacketTrrblType		*Packet;
   	CM_OriginateTrrblType	*Originate;
	NV_ReqTrrblType			*NvMsg;
}
cc_upsTrrblType;

#ifdef CS_USE_SERVICE
/*---------------------------------------------------------------------------
**
** CS object internal data structure.
**
**---------------------------------------------------------------------------
*/
typedef struct cs_DataType
{
	BOOL8  			fChangeInProgress;
	UINT16			iInstances;
	GS_TimerType	xWdtTimer;
}
cs_DataType;
#endif

/****************************************************************************
**
** Globals
**
*****************************************************************************
*/
extern	cc_DataType	cc_s;

/****************************************************************************
**
** Services
**
*****************************************************************************
*/
/* cc */
void		cc_RecordInit			( void );
void 		cc_UpdateMaxInstanceNo	( void );
void 		cc_UpdateNumOfInstance	( void );
void		cc_SetFwdReqTbl			( UINT16 iIndex );
void		cc_DelFwdReqTbl			( UINT16 iIndex );
BOOL8		cc_ReadCurrentIndex		( UINT16 *piIndex );
BOOL8		cc_LoadFromNonVol		( void );
void		cc_ParseTblSet			( cc_AttrParseType *psParse, UINT16 iFixed, UINT16 iOffset, UINT16 iLength, UINT16 iMultiplier );
BOOL8		cc_CloseSubProc			( UINT16 iInstance, BOOL8 fForwardClose );
BOOL8		cc_DeleteSubProc		( UINT16 iInstance );
void		cc_AccessRecord			( UINT16 iIndex, cc_LeRecordAccessType *psAccess );
UINT16		cc_AuditChanges			( CD_PacketTrrblType *pTrrbl );
UINT16		cc_ChangeComplete		( CD_PacketTrrblType *pTrrbl );
void		cc_ChangeCompRet		( NV_ReqTrrblType *pTrrbl );
UINT16		cc_ChangeStart			( CD_PacketTrrblType *pTrrbl );
UINT16		cc_KickTimer			( CD_PacketTrrblType *pTrrbl );
UINT16		cc_RestoreAllInstance	( CD_PacketTrrblType *pTrrbl );
UINT16		cc_RestoreInstance		( CD_PacketTrrblType *pTrrbl, UINT16 iInstance );
void		cc_IssueOpenRequest		( cc_LeRecordAccessType *psLeAccess, UINT16 iIndex );
void		cc_IssueCloseRequest	( cc_LeRecordAccessType *psLeAccess, UINT16 iIndex );
UINT16		cc_SetConnRecord		( UINT16 iIndex );
UINT16 		cc_CompressConnRecord	( void );
UINT16		cc_CreateAllInstance	( CD_PacketTrrblType *pTrrbl, UINT16 *piExStatus );
void		cc_CloseConnRecordRet	( void );
void		cc_DeleteConnRecordRet	( void );
UINT16		cc_DeleteAllInstance	( CD_PacketTrrblType *pTrrbl );
UINT16		cc_DeleteInstance		( CD_PacketTrrblType *pTrrbl, UINT16 iInstance );
UINT16		cc_GetAttributeAllClass	( CD_PacketTrrblType *pTrrbl );
UINT16		cc_SetAttributeSingleClass( CD_PacketTrrblType *pTrrbl );
UINT16		cc_GetAttributeAllInstance	( CD_PacketTrrblType *pTrrbl, UINT16 iInstance );
UINT16		cc_GetAttributeSingleInstance( CD_PacketTrrblType *pTrrbl, UINT16 iInstance );
UINT16		cc_SetAttributeAllInstance( CD_PacketTrrblType *pTrrbl, UINT16 iInstance, UINT16 *piExStatus );
UINT16		cc_OpenConnectClass		( CD_PacketTrrblType *pTrrbl );
UINT16		cc_OpenConnectInstance	( CD_PacketTrrblType *pTrrbl, UINT16 iInstance );
UINT16		cc_CloseConnectClass	( CD_PacketTrrblType *pTrrbl, BOOL8 fForwardClose );
UINT16		cc_CloseConnectInstance	( CD_PacketTrrblType *pTrrbl, UINT16 iInstance, BOOL8 fForwardClose );
UINT16		cc_GetStatusClass		( CD_PacketTrrblType *pTrrbl );
void		cc_EditTimeOut			( void );
void		cc_OpenConnections		( void );
void		cc_TargetRespCheck		( void );
void		cc_RetryOpenErrorConnection	( void );
void		cc_TblUpdateIndicate	( void );
UINT16		cc_ParseAttr			( CB_ComBufType *pComBuf, UINT16 iAttribute );
void		cc_ProcessCloseReply	( CM_OriginateTrrblType *pTrrbl );
void		cc_ProcessOpenReply		( CM_OriginateTrrblType *pTrrbl );
UINT8		*cc_RecAlloc			( UINT16 iReqSize );
void		cc_ProcessRequests		( CD_PacketTrrblType *pTrrbl );

#ifdef	CS_USE_SERVICE
void		cs_EditTimeOut			( void );
UINT16		cs_GetAttributeClass	( CD_PacketTrrblType *pTrrbl );
UINT16		cs_CreateClass			( CD_PacketTrrblType *pTrrbl, UINT16 *piExStatus );
void		cs_ProcessRequests		( CD_PacketTrrblType *pTrrbl );
#endif
#endif

