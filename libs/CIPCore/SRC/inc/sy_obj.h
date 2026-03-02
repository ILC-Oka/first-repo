/****************************************************************************
**
** File name
** ---------
**
** SY_OBJ.H
**
*****************************************************************************
**
** Description
** -----------
**
** Assembly Object private definitions.
**
*****************************************************************************
*/
/****************************************************************************
**
** (C)	Copyright OMRON  Corporation. 1999 : All Rights Reserved
**
*****************************************************************************
*/
#ifndef SY_OBJ_H
#define SY_OBJ_H

/****************************************************************************
**
** Constants
**
*****************************************************************************
*/
#define SY_WORK_MEMBERS				8
#define SY_TOTAL_MEMBERS			( SY_MAX_INSTANCE * SY_MAX_MEMBERS + SY_WORK_MEMBERS )

#define SY_CONNECT_CONSUMER_BIT   	0x8000

#define SY_LINK_IDLE				0
#define SY_FORWARD_OPEN 			1
#define SY_LINK_ON					2

#define SY_ISTATE_OPEN_DISABLE		bit0
#define SY_ISTATE_DELETE_WAIT		bit1

#ifdef CD_SM_OBJECTS
#define SY_MAX_INT_COUNT_MOD		128 	 /* NUTS per macrocycle */
#endif

/*---------------------------------------------------------------------------
**
** RunIdleCheckBits.
**
**---------------------------------------------------------------------------
*/
#define SY_RIB_VENDOR	0x0001
#define SY_RIB_TYPE 	0x0002
#define SY_RIB_CODE 	0x0004
#define SY_RIB_MAJOR	0x0008
#define SY_RIB_MINOR	0x0010

#define SY_RIB_ALL		( SY_RIB_VENDOR | SY_RIB_TYPE | SY_RIB_CODE | SY_RIB_MAJOR | SY_RIB_MINOR )
#define SY_RIB_NULL 	0x0000

/****************************************************************************
**
** Typedefs
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
**
** sy_RunIdleDisDevRecsType
**
**---------------------------------------------------------------------------
*/
typedef struct sy_RunIdleDisDevRecsType
{
	UINT16	iCheckBit;
	UINT16	iVendorId;
	UINT16	iProductType;
	UINT16	iProductCode;
	UINT8	bMajorRevision;
	UINT8	bMinorRevision;
}
sy_RunIdleDisDevRecsType;

/*---------------------------------------------------------------------------
**
** Internal state of the SY non-volatile support code.
**
**---------------------------------------------------------------------------
*/
typedef enum sy_NVStateType
{
	SY_NV_IDLE,
	SY_NV_WRITE,
	SY_NV_WRITE_OPEN,
	SY_NV_WRITE_CHECK_ID,
	SY_NV_WRITE_COUNT,
	SY_NV_WRITE_DATA,
	SY_NV_WRITE_CLOSE,
	SY_NV_READ,
	SY_NV_READ_FIND,
	SY_NV_READ_CHECK_ID,
	SY_NV_READ_COUNT,
	SY_NV_READ_DATA
}
sy_NVStateType;

/*---------------------------------------------------------------------------
**
** sy_LeClassAttrType
**
**---------------------------------------------------------------------------
*/
typedef struct sy_LeClassAttrType
{
	UINT16	iLeRevision;
	UINT16	lLeMaxInstance;
	UINT16	lLeNumInstance;
}
sy_LeClassAttrType;

/*---------------------------------------------------------------------------
**
** sy_FragmentReqType
**
**---------------------------------------------------------------------------
*/
typedef struct sy_FragmentReqType
{
	UINT16	iDataSizeBit;
	UINT16	iOffsetSizeBit;
}
sy_FragmentReqType;

/*---------------------------------------------------------------------------
**
** sy_ReqSaveType
**
**---------------------------------------------------------------------------
*/
typedef struct	sy_ReqSaveType
{
	CD_PacketTrrblType	*psTrrbl;
	CB_ComBufType		*pComBuf;
	UINT8				bService;
}
sy_ReqSaveType;

/*---------------------------------------------------------------------------
**
** sy_NvSaveParamType
**
**---------------------------------------------------------------------------
*/
typedef struct sy_NvSaveParamType
{
	UINT16		iInstanceNumber;
	UINT16		iNumberMember;
	struct
	{
		UINT16	iDataSizeBit;
		UINT16	iPathSizeByte;
		UINT8	aPath[ SY_MAX_MEMBER_PATH_SIZE ];
	}
	Member[ SY_MAX_MEMBERS ];
}
sy_NvSaveParamType;

/*---------------------------------------------------------------------------
**
** sy_MemberType
**
**---------------------------------------------------------------------------
*/
typedef struct sy_MemberType
{
	LQ_DOUBLE_LINK_HEADER( sy_MemberType );

	UINT16	iDataSizeBit;
	UINT16	iPathSizeByte;
	UINT8	aPath[ SY_MAX_MEMBER_PATH_SIZE ];
}
sy_MemberType;

/*---------------------------------------------------------------------------
**
** sy_InstanceType
**
**---------------------------------------------------------------------------
*/
typedef struct sy_InstanceType
{
	LQ_DOUBLE_LINK_HEADER( sy_InstanceType );

	sy_MemberType	*pMember[ SY_MAX_MEMBERS ];
	UINT16			iState;
	UINT16			iSizeByte;
	UINT16			iNumberMember;
	UINT16			iRxTransportId;
	UINT16			iInstanceNumber;
	UINT8			bRxlink;
}
sy_InstanceType;

/*---------------------------------------------------------------------------
**
** sy_MemAidFuncType
**
**---------------------------------------------------------------------------
*/
typedef struct sy_MemAidFuncType
{
	LQ_DOUBLE_LINK_HEADER( sy_MemAidFuncType );

	UINT16				iCount;
	UINT16				iAid[ SY_MAX_MEMBERS ];
	pFuncIndicateType	pFuncIndicate[ SY_MAX_MEMBERS ];
}
sy_MemAidFuncType;

/*---------------------------------------------------------------------------
**
** sy_AppIfRecordType
**
**---------------------------------------------------------------------------
*/
typedef struct sy_AppIfRecordType
{
	LQ_DOUBLE_LINK_HEADER( sy_AppIfRecordType );

	sy_MemAidFuncType	*pMemAidFunc;
#ifdef	BF_USE_SERVICE
	BF_InstanceType 	*pBfInstance;
#endif
	BOOL8				fOpen;
	BOOL8				fRefreshComp;
	UINT8				bLink;
	BOOL8				fRxRunIdleCheck;
	UINT16				iUniCode;
	UINT16				iHeaderSize;
	UINT16				iRefreshWord;
}
sy_AppIfRecordType;

/*---------------------------------------------------------------------------
**s
** sy_ConnRecordType
**
**---------------------------------------------------------------------------
*/
typedef struct sy_ConnRecordType
{
	LQ_DOUBLE_LINK_HEADER( sy_ConnRecordType );

	sy_InstanceType 	*pTxInstance;
	sy_InstanceType 	*pRxInstance;
	sy_AppIfRecordType	*pTxAppIfRecord;
	sy_AppIfRecordType	*pRxAppIfRecord;
	UINT32				lTxRpi;
	UINT16				iRecordID;				/* Local unique record ID				*/
	UINT16				iTxTransportId; 		/* Transport ID if active, 0 if not 	*/
	UINT16				iTxHeaderSize;
	UINT16				iRxHeaderSize;
	UINT16				iConnParams;
#ifdef EN_USE_CLASS_1
	UINT16				iTxSocPort;
	UINT32				lTxSocAddr;
#endif
	UINT8				bTimeoutMult;			/* 4 << this * API is the conn timeout	*/
#ifdef CD_SM_OBJECTS
	UINT8				bTxStartNut;
#endif
	UINT8				bLink;
	UINT8				bTxHeaderFormat;
	UINT8				bRxHeaderFormat;
	BOOL8				fMulticast;
}
sy_ConnRecordType;

/*---------------------------------------------------------------------------
**
** Union of pointers to all tribble types used by the assembly object.
** Helps to eliminate those unsightly type casts.
**
**---------------------------------------------------------------------------
*/
typedef union sy_upsTrrblType
{
	GS_TrrblType				*Generic;
	CD_PacketTrrblType			*Packet;
	CM_AppOpenCloseTrrblType	*AppOpenClose;
	MR_RegistrationTrrblType	*Register;
	NV_ReqTrrblType 			*NvMsg;
	SY_CloseTrrblType			*SyClose;
}
sy_upsTrrblType;

/*---------------------------------------------------------------------------
**
** SY object internal data structure.
**
**---------------------------------------------------------------------------
*/
typedef struct sy_DataType
{
	sy_NVStateType			eNvState;
	UINT32					lNvCount;
	UINT32					lNvCurrentCount;
	sy_InstanceType 		*iNvCurrentInstance;
	UINT32					lNvOffset;
	sy_MemberType			*pFreeMemberRecs;
	UINT16					iMaxInstance;
	UINT16					iNumInstance;
	sy_ReqSaveType			xNvReqSave;
	sy_ReqSaveType			xDelInsReqSave;
	BOOL8					fDelInsAll;
	sy_AppIfRecordType		*pActiveAppIfRecord;
	sy_AppIfRecordType		*pFreeAppIfRecord;
	sy_MemAidFuncType		*pFreeMemAidFunc;
	UINT16					iUniCode;
	BOOL8					fUniCodeWrapped;
	UINT16					iNumErrorCode;
	sy_ConnRecordType		*psActiveConnRecs;
	sy_ConnRecordType		*psFreeConnRecs;
	sy_InstanceType 		*psActiveInstance;
	sy_InstanceType 		*psFreeInstance;
}
sy_DataType;

/****************************************************************************
**
** Private Services Prototype
**
*****************************************************************************
*/
sy_InstanceType 	*sy_MallocInstance			( void );
#ifdef CD_SM_OBJECTS
BOOL8				sy_AddSchTxListSize 		( UINT16 iTxRate, UINT16 iTxStartNut, UINT16 iDataSize );
void				sy_DelSchTxListSize 		( UINT16 iTxRate, UINT16 iTxStartNut, UINT16 iDataSize );
#endif
BOOL8				sy_FindUniCode				( UINT16 iUniCode );
UINT16				sy_SelectUniCode			( void );
sy_AppIfRecordType	*sy_AllocateAppIfRecord 	( UINT16 iNumberMember, UINT16 iHeaderSize, UINT16 iRefreshWord );
void				sy_DeallocateAppIfRecord	( sy_AppIfRecordType *pRec );
BOOL8				sy_CheckUseRunIdle			( CI_KeyType *psKey );
sy_InstanceType 	*sy_AllocateInstance		( UINT16 *pInsNum );
void				sy_FreeMember				( sy_InstanceType *pInstance );
sy_MemberType		*sy_AllocateMember			( void );
sy_ConnRecordType	*sy_FindRecordID			( UINT16 iRecordID );
sy_ConnRecordType	*sy_FindConnectTxTransport	( sy_InstanceType *pTxInstance, CM_ConnectionRecordType *psConnRec, UINT8 bTxHeaderFormat, BOOL8 *pfFined );
BOOL8				sy_FindConnectTxInstance	( sy_AppIfRecordType *pTxAppIfRecord );
sy_ConnRecordType	*sy_FindConnectAllInstance	( sy_InstanceType *pInstance );
BOOL8				sy_InsCloseDelete			( sy_InstanceType *pInstance );
UINT16				sy_CreateSet				( sy_InstanceType *pInstance, UINT16 iInsNum, UINT16 iReqSize, UINT8 *pDat );
UINT16				sy_SetMemberList			( sy_InstanceType *pInstance, UINT16 iReqSize, UINT8 *pDat );
UINT16				sy_CreateAllInstance		( CD_PacketTrrblType *psTrrbl );
UINT16				sy_DeleteAllInstance		( CD_PacketTrrblType *psTrrbl );
UINT16				sy_GetAttributeAllClass 	( CD_PacketTrrblType *psTrrbl );
UINT16				sy_GetAttributeSingleClass	( CD_PacketTrrblType *psTrrbl );
UINT16				sy_ProcessSave				( CD_PacketTrrblType *psTrrbl );
UINT16				sy_GetAttributeSingleIns	( CD_PacketTrrblType *psTrrbl, UINT16 iInstance );
UINT16				sy_SetAttributeSingleIns	( CD_PacketTrrblType *psTrrbl, UINT16 iInstance );
UINT16				sy_GetAttributeFragmentIns	( CD_PacketTrrblType *psTrrbl, UINT16 iInstance );
UINT16				sy_SetAttributeFragmentIns	( CD_PacketTrrblType *psTrrbl, UINT16 iInstance );
UINT16				sy_CreateInstance			( CD_PacketTrrblType *psTrrbl, UINT16 iInstance );
UINT16				sy_DeleteInstance			( CD_PacketTrrblType *psTrrbl, UINT16 iInstance );
UINT16				sy_AppErrCodeCheck			( StatusType eStatus );
UINT16				sy_MemberOpen				( sy_AppIfRecordType *pAppIfRecord, sy_InstanceType *pInstance, UINT16 iCCInstance, UINT16 bConnectFlag );
UINT16				sy_MemberOpenComplete		( sy_AppIfRecordType *pAppIfRecord, sy_InstanceType *pInstance, UINT16 iRecordId, sy_MemAidFuncType *pMemAidFunc );
void				sy_MemberClose				( sy_AppIfRecordType *pAppIfRecord, sy_InstanceType *pInstance );
void				sy_ProcessAppOpen			( CM_AppOpenCloseTrrblType *psTrrbl );
void				sy_ProcessAppOpenComplete	( CM_AppOpenCloseTrrblType *psTrrbl );
void				sy_ProcessAppClose			( CM_AppOpenCloseTrrblType *psTrrbl );
void				sy_ProcessRequest			( CD_PacketTrrblType *psTrrbl );
void				sy_ProcessSyClose			( SY_CloseTrrblType *SyClose );
void				sy_ParamSet 				( sy_NvSaveParamType *pNvBuffer );
void				sy_ParamGet 				( sy_NvSaveParamType *pNvBuffer, sy_InstanceType *pInstance );
void				sy_ReturnNVTrrbl			( UINT16 iStatus );
void				sy_LoadFromNV				( NV_ReqTrrblType *pTrrbl );
UINT16				sy_SaveToNV 				( NV_ReqTrrblType *pTrrbl );
void				sy_InitResource 			( void );
void				sy_InitComplete 			( void );
#ifdef EN_USE_REAL_UDP
void				*sy_RxExchange				( void *pAppSpecific, UINT16 iRxUniCode, UINT8 *pabPacket );
void				*sy_TxLock					( void *pAppSpecific, UINT16 iTxUniCode );
BOOL8				sy_TxGetBuff				( void *pAppSpecific, UINT16 iTxUniCode, UINT16 **piBuff );
#else
void				sy_RxCopy					( void *pAppSpecific, UINT16 iRxUniCode, UINT8 *pabPacket );
void				sy_TxCopy					( void *pAppSpecific, UINT8 *pabPacket, UINT16 iTxUniCode, UINT16 iTxSizeByte );
#endif
sy_InstanceType 	*sy_GetInstanceData 		( UINT16 iInstanceNo );
UINT16				sy_GetInstanceTableNo		( UINT16 iInstanceNo );
BOOL8				sy_CheckInstanceNo			( UINT16 iInstanceNo );
#endif

