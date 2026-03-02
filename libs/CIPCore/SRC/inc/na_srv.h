/*****************************************************************************
** (C)	Copyright OMRON Corporation 2001 : All Rights Reserved
******************************************************************************
*/
/*****************************************************************************
** Description
** -----------
** CIP core public interface of application server.
******************************************************************************
*/
#ifndef NA_SRV_H
#define NA_SRV_H

/*****************************************************************************
** Application server service IDs
******************************************************************************
*/
typedef enum AppSidType
{
	/*
	** DV (device manager service) section
	*/
	ASID_DV_RESET					= 0x0001,	/* Param: DV_ResetRequestType			*/ /* 0x0001 */
	ASID_DV_RESET_CHECK,						/* Param: DV_ResetRequestType			*/ /* 0x0002 */
	ASID_DV_REVISION_1, 						/* Param: DV_RevisionRequestType		*/ /* 0x0003 */
	ASID_DV_REVISION_2, 						/* Param: DV_RevisionRequestType		*/ /* 0x0004 */
	ASID_DV_REVISION_3, 						/* Param: DV_RevisionRequestType		*/ /* 0x0005 */
	ASID_DV_REVISION_4, 						/* Param: DV_RevisionRequestType		*/ /* 0x0006 */
	ASID_DV_REVISION_5, 						/* Param: DV_RevisionRequestType		*/ /* 0x0007 */
	ASID_DV_CONFIG_CHECK,						/* Param: DV_ConfigCheckRequestType 	*/ /* 0x0008 */
	/*
	** ME (memory manager service) section
	*/
	ASID_ME_OPEN,								/* Param: ME_OpenRequestType			*/ /* 0x0009 */
	ASID_ME_OPEN_COMPLETE,						/* Param: ME_OpenCompleteType			*/ /* 0x000A */
	ASID_ME_CLOSE,								/* Param: ME_CloseRequestType			*/ /* 0x000B */
	ASID_ME_DATA_ACCESS,						/* Param: ME_DataAccessRequestType		*/ /* 0x000C */
	ASID_ME_SYNC_NUT,							/*										*/ /* 0x000D */
	/*
	** MS (memory storage service) section
	*/
	ASID_MS_WRITE_DATA_ADDRESS, 				/* Param: MS_ReadWriteType				*/ /* 0x000E */
	ASID_MS_READ_DATA_ADDRESS,					/* Param: MS_ReadWriteType				*/ /* 0x000F */
	ASID_MS_CLEAR_PARAMETER,					/* Param: MS_AreaType					*/ /* 0x0010 */
	ASID_MS_SUM_CHECK,							/* Param: MS_SumCheckType				*/ /* 0x0011 */
	ASID_MS_EXIST_CHECK,						/*										*/ /* 0x0012 */
	ASID_MS_START_PARAMETER,					/* Param: MS_AreaType					*/ /* 0x0013 */
	ASID_MS_START_WITH_RANGE,					/* Param: MS_StartWithRangeType 		*/ /* 0x0014 */
	ASID_MS_END_PARAMETER,						/* Param: MS_AreaType					*/ /* 0x0015 */
	ASID_MS_WRITE_DATA_BLOCK,                   /*										*/ /* 0x0016 */
	ASID_MS_READ_DATA_BLOCK,					/*										*/ /* 0x0017 */
	ASID_MS_ABORT,								/* Param: MS_AreaType					*/ /* 0x0018 */
	/*
	** ST (status) section
	*/
	/* server request */
	ASID_ST_DEVICE_STS_GET, 					/* Param: ST_GetDeviceStsType			*/ /* 0x0019 */
	/* nv parameter status */
	ASID_ST_NV_PARAM_EXIST_STATUS,				/* Param: ST_NvParamExistStsType		*/ /* 0x001A */
	ASID_ST_NV_STORAGE_STATUS,					/* Param: ST_NvStorageStsType			*/ /* 0x001B */
	ASID_ST_NV_UPDATE_STATUS,					/* Param: ST_NvUpdateStsType			*/ /* 0x001C */
	ASID_ST_NV_ACCESS_STATUS,					/* Param: ST_NvAccessStsType			*/ /* 0x001D */
	ASID_ST_NV_PARAM_ERROR, 					/* Param: ST_NvParamErrorType			*/ /* 0x001E */
	/* i/o connection status */
	ASID_ST_CM_START_SCAN,						/* Param: ST_CmStartStopType			*/ /* 0x001F */
	ASID_ST_CM_STOP_SCAN,						/* Param: ST_CmStartStopType			*/ /* 0x0020 */
	ASID_ST_CM_ORG_ERR_OPEN,					/* Param: ST_CmOrgOpenErrType			*/ /* 0x0021 */
	ASID_ST_CM_ORG_TMO_OPEN,					/* Param: ST_CmOrgOpenErrType			*/ /* 0x0022 */
	ASID_ST_CM_ORG_REGIST_TBL,					/* Param: ST_CmOrgRegistConTblType		*/ /* 0x0023 */
	ASID_ST_CM_ORG_OPEN,						/* Param: ST_CmOrgOpenStatusType		*/ /* 0x0024 */
	ASID_ST_CM_ORG_CLOSE,						/* Param: ST_CmOrgCloseStatusType		*/ /* 0x0025 */
	ASID_ST_CM_ORG_TIMEOUT, 					/* Param: ST_CmOrgCloseStatusType		*/ /* 0x0026 */
	ASID_ST_CM_TRG_OPEN,						/* Param: ST_CmTrgOpenStatusType		*/ /* 0x0027 */
	ASID_ST_CM_TRG_CLOSE,						/* Param: ST_CmTrgCloseStatusType		*/ /* 0x0028 */
	ASID_ST_CM_TRG_TIMEOUT, 					/* Param: ST_CmTrgCloseStatusType		*/ /* 0x0029 */
	/* message connection status */
	ASID_ST_CM_GEN_OPEN,						/* Param: ST_CmGenOpenStatusType		*/ /* 0x002A */
	ASID_ST_CM_GEN_CLOSE,						/* Param: ST_CmGenCloseStatusType		*/ /* 0x002B */
	ASID_ST_CM_GEN_TIMEOUT, 					/* Param: ST_CmGenCloseStatusType		*/ /* 0x002C */
	ASID_ST_CM_GEN_REGIST_TBL,					/* Param: ST_CmGenRegistConTblType		*/ /* 0x002D */
	/* port status */
	ASID_ST_PT_ONLINE_STATUS,					/* Param: ST_PtLineStsType				*/ /* 0x002E */
	ASID_ST_PT_OFFLINE_STATUS,					/* Param: ST_PtLineStsType				*/ /* 0x002F */
	ASID_ST_PT_DUPLICATE_MACID_STATUS,			/* Param: CI_NetworkIdType				*/ /* 0x0030 */
	ASID_ST_PT_CONFIG_ERR_STATUS,				/* Param: ST_PtConfigErrType			*/ /* 0x0031 */
	ASID_ST_PT_CONTROLLER_FAULT_STATUS, 		/* Param: ST_PtContFaultStsType 		*/ /* 0x0032 */
	ASID_ST_PT_KEEPER_STATUS,					/* Param: ST_PtKeeperStsType			*/ /* 0x0033 */
	/*
	** UM (unit manager) section
	*/
	ASID_UM_HANDLE_CHECK,						/* Param: UM_HandleCheckType			*/ /* 0x0034 */
	ASID_UM_ID_INDICATE,						/* Param: UM_IdIndicateType 			*/ /* 0x0035 */
	ASID_UM_ACCESS_CHECK,						/* Param: non							*/ /* 0x0036 */
	ASID_UM_ACCESS_LOCK,						/* Param: non							*/ /* 0x0037 */
	ASID_UM_ACCESS_RELEASE, 					/* Param: non							*/ /* 0x0038 */
	ASID_UM_NV_LOCK,							/* Param: non							*/ /* 0x0039 */
	ASID_UM_NV_RELEASE, 						/* Param: non							*/ /* 0x0040 */
	/*
	** End marker
	*/
	ASID_LAST_NUMBER
} AppSidType;

/*****************************************************************************
** Message type
******************************************************************************
*/
/*----------------------------------------------------------------------------
** NV Memory error codes.
**----------------------------------------------------------------------------
*/
typedef enum NvMemErrCodeType
{
	MEM_READ_ERROR	= 1,
	MEM_WRITE_ERROR
} NvMemErrCodeType;
/*----------------------------------------------------------------------------
** NV Logical error codes.
**----------------------------------------------------------------------------
*/
typedef enum NvLogicErrCodeType
{
	/* general */
	MEM_LOGIC_BAD_DATA	= 1
} NvLogicErrCodeType;
/*----------------------------------------------------------------------------
** NV Parameter IDs.
**----------------------------------------------------------------------------
*/
typedef enum NvParamIdType
{
	NV_PARAM_ID_ID	= 0,	/* Identity parameter							*/
	NV_PARAM_ID_SY, 		/* Asembly parameter							*/
	NV_PARAM_ID_KP, 		/* Keeper mac parameter 						*/
	NV_PARAM_ID_CC, 		/* Connection configuration parameter			*/
	NV_PARAM_ID_TN, 		/* Tag name parameter							*/
	NV_PARAM_LAST_ID
} NvParamIdType;
/*----------------------------------------------------------------------------
** NV access status codes.
**----------------------------------------------------------------------------
*/
typedef enum NvAccessCodeType
{
	/* general */
	NV_WT_START = 1,
	NV_WT_STOP,
	NV_WT_ABORT
} NvAccessCodeType;

/*----------------------------------------------------------------------------
** PT Controller fault IDs.
**----------------------------------------------------------------------------
*/
typedef enum PtContFaultIdType
{
	PT_SMAC_FAULT		= 0x0100,
	PT_SMAC_DMA_FAULT
} PtContFaultIdType;

/*----------------------------------------------------------------------------
** NA_OpenParamType
**----------------------------------------------------------------------------
*/
typedef struct NA_OpenParamType
{
	CI_NetworkIdType	xNetworkId; 	/* A:	*/
} NA_OpenParamType;

/*----------------------------------------------------------------------------
** NA_CloseParamType
**----------------------------------------------------------------------------
*/
typedef struct NA_CloseParamType
{
	UINT8	bPortNum;	/* A:	*/
} NA_CloseParamType;

/*----------------------------------------------------------------------------
** NA_ChangeMacParamType
**----------------------------------------------------------------------------
*/
typedef struct NA_ChangeMacParamType
{
	CI_NetworkIdType	xNetworkId; 	/* A:	*/
} NA_ChangeMacParamType;

/*----------------------------------------------------------------------------
** DV Reset request
**----------------------------------------------------------------------------
*/
typedef struct DV_ResetRequestType
{
	BOOL8	fDefaultParam;			/* C: 0:Normal Reset/1:Default parameter	*/
	UINT8	bPad1;
} DV_ResetRequestType;

/*----------------------------------------------------------------------------
** DV Configuration check request
**----------------------------------------------------------------------------
*/
typedef struct DV_ConfigCheckRequestType
{
	BOOL8	fConfigEnable;			/* A: 0:Disable/1:Enable	*/
	UINT8	bPad1;
} DV_ConfigCheckRequestType;

/*----------------------------------------------------------------------------
** DV Revision request
**----------------------------------------------------------------------------
*/
typedef struct DV_RevisionRequestType
{
	UINT8	bMajorRevision; 		/* A:	*/
	UINT8	bMinorRevision; 		/* A:	*/
} DV_RevisionRequestType;

/*----------------------------------------------------------------------------
** NA_DiGetProductNameType
**----------------------------------------------------------------------------
*/
typedef struct NA_DiGetProductNameType
{
	UINT8			*pbName;		/* C:	*/
	UINT16			iNameSize;		/* C:	*/
	UINT16			iPad;
} NA_DiGetProductNameType;


/*----------------------------------------------------------------------------
** ME Open request
**----------------------------------------------------------------------------
*/
typedef struct ME_OpenRequestType
{
	UINT16			iClass; 		/* C: destination object class number		*/
	UINT16			iInstance;		/* C: destination object instance number	*/
	UINT32			lTid;			/* C: Transport ID							*/
	union {
		UINT16		WORD;
		struct {
			UINT16	EndFlag :1;
			UINT16	Id		:15;
		} BIT;
	} Refresh;						/* C: Refresh ID							*/
	BOOL8			fConsume;		/* C: FALSE:Producer TRUE:Consumer			*/
	BOOL8			fTarget;		/* C: FALSE:Originate TRUE:Target			*/
	UINT16			iTranBufOffset; /* C: Offset of sunc data in buffer of bit	*/
	UINT16			iSyncSize;		/* C: Sync size of bit						*/
	UINT16			iSYInstance;	/* C: SY Instance Number					*/
	UINT16			iCCInstance;	/* C: CC Instance Number					*/
} ME_OpenRequestType;

/*----------------------------------------------------------------------------
** ME Open complete
**----------------------------------------------------------------------------
*/
typedef BOOL8	(*pFuncIndicateType)	( UINT16 lAid, UINT8 *pbData );

typedef struct ME_OpenCompleteType
{
	UINT16				iClass; 			/* C: destination object class number		*/
	UINT16				iInstance;			/* C: destination object instance number	*/
	UINT32				lTid;				/* C: Transport ID							*/
	UINT16				iCid;				/* C: Connection ID 						*/
	UINT16				iAid;				/* A: Application Id						*/
	pFuncIndicateType	pFuncIndicate;		/* A: Pointer to the indicate func			*/
} ME_OpenCompleteType;

/*----------------------------------------------------------------------------
** ME Close request
**----------------------------------------------------------------------------
*/
typedef struct ME_CloseRequestType
{
	UINT16	iClass; 		/* C: destination object class number		*/
	UINT16	iInstance;		/* C: destination object instance number	*/
	UINT32	lTid;			/* C: Transport ID							*/
} ME_CloseRequestType;

/*----------------------------------------------------------------------------
** ME Data Access request
**----------------------------------------------------------------------------
*/
typedef struct ME_DataAccessRequestType
{
	UINT16			iClass; 		/* C: destination object class number		*/
	UINT16			iInstance;		/* C: destination object instance number	*/
	BOOL8			fGet;			/* C: FALSE:Set TRUE:Get					*/
	BOOL8			fLastMember;	/* C: FALSE:Not Last Member TRUE:Last Member */
	UINT16			iOffsetOfTrg;	/* C: Offset bit of target					*/
	UINT16			iOffsetOfBuf;	/* C: Offset bit of data buffer 			*/
	UINT16			iDataSize;		/* C: Access size of bit					*/
	UINT8			*pbBuffer;		/* C: pointer to data buffer				*/
} ME_DataAccessRequestType;

/*----------------------------------------------------------------------------
** MS read / write request
**----------------------------------------------------------------------------
*/
typedef struct MS_ReadWriteType
{
	NvParamIdType	nArea;			/* C: Parameter ID								*/
	UINT32			lSize;			/* C: Size in words 							*/
	UINT32			lOffset;		/* C: Offset address of area section in bytes	*/
	UINT16			*piBuffer;		/* C: Buffer pointer of Read / Write data		*/
} MS_ReadWriteType;

/*----------------------------------------------------------------------------
** MS check sum request
**----------------------------------------------------------------------------
*/
#define MS_SUM_CHECK_RESULT_OK		0

typedef struct MS_SumCheckType
{
	NvParamIdType	nArea;			/* C: Parameter ID								*/
	UINT16			iResult;		/* A: Result									*/
	UINT16			iPad1;
} MS_SumCheckType;

/*----------------------------------------------------------------------------
** MS start with range request
**----------------------------------------------------------------------------
*/
typedef struct MS_StartWithRangeType
{
	NvParamIdType	nArea;			/* C: Parameter ID								*/
	UINT32			lSize;			/* C: Size in bytes 							*/
} MS_StartWithRangeType;

/*----------------------------------------------------------------------------
** MS parameter area request
**----------------------------------------------------------------------------
*/
typedef struct MS_AreaType
{
	NvParamIdType	nArea;			/* C: Parameter ID	*/
} MS_AreaType;

/*----------------------------------------------------------------------------
** ST get device status
**----------------------------------------------------------------------------
*/
typedef union ST_GetDeviceStsType
{
	UINT16		WORD;					/* A:		*/
	struct {
		UINT8	Reserved1			:4; /* A:		*/
		UINT8	MajorUnrecFault 	:1; /* A:		*/
		UINT8	MajorRecFault		:1; /* A:		*/
		UINT8	MinorUnrecFault 	:1; /* A:		*/
		UINT8	MinorRecFault		:1; /* A:		*/
		UINT8	ExtDevSts			:4; /* A:		*/
		UINT8	Reserved2			:1; /* A:		*/
		UINT8	Configured			:1; /* A:		*/
		UINT8	Reserved3			:1; /* A:		*/
		UINT8	Owned				:1; /* A:		*/
	} BIT;
} ST_GetDeviceStsType;

/*----------------------------------------------------------------------------
** ST non-volatile parameter exist status
**----------------------------------------------------------------------------
*/
typedef struct ST_NvParamExistStsType
{
	NvParamIdType	nArea;			/* C: Parameter ID	*/
	BOOL8			fExist;
	UINT8			abPad[3];
} ST_NvParamExistStsType;

/*----------------------------------------------------------------------------
** ST non-volatile parameter storage status
**----------------------------------------------------------------------------
*/
typedef struct ST_NvStorageStsType
{
	NvParamIdType		nArea;			/* C: Parameter ID	*/
	NvMemErrCodeType	nNvErrCode; 	/* C:				*/
	UINT16				iStErrCode; 	/* C:				*/
	UINT16				iPad1;
} ST_NvStorageStsType;

/*----------------------------------------------------------------------------
** ST non-volatile parameter update status
**----------------------------------------------------------------------------
*/
typedef struct ST_NvUpdateStsType
{
	NvParamIdType	nArea;		/* C: Parameter ID	*/
} ST_NvUpdateStsType;

/*----------------------------------------------------------------------------
** ST non-volatile access status
**----------------------------------------------------------------------------
*/
typedef struct ST_NvAccessStsType
{
	NvParamIdType		nArea;		/* C: Parameter ID	*/
	NvAccessCodeType	nStsCode;	/* C:				*/
} ST_NvAccessStsType;

/*----------------------------------------------------------------------------
** ST non-volatile parameter error status
**----------------------------------------------------------------------------
*/
typedef struct ST_NvParamErrorType
{
	NvParamIdType		nArea;		/* C: Parameter ID	*/
} ST_NvParamErrorType;

/*----------------------------------------------------------------------------
** ST Connection Manager connection start / stop status
**----------------------------------------------------------------------------
*/
typedef struct ST_CmStartStopType
{
	UINT32	lTid;					/* C: Transport ID (It is valid at fType=2)  */
	UINT8	bType;					/* C: Unit of Connection					 */
									/*	  0: Use Tid							 */
									/*	  1: All originator connections 		 */
									/*	  2: All Target connections 			 */
									/*	  3: All connections					 */
} ST_CmStartStopType;

/*----------------------------------------------------------------------------
** ST Connection manager connection originate open error status
**----------------------------------------------------------------------------
*/
typedef struct ST_CmOrgOpenErrType
{
	UINT16				iErrCode;		/* C:		*/
	UINT16				iInstanceId;	/* C:		*/
	CI_NetworkIdType	xNetworkId; 	/* C:		*/
} ST_CmOrgOpenErrType;

/*----------------------------------------------------------------------------
** ST Connection manager register originate connection table
**----------------------------------------------------------------------------
*/
typedef struct ST_OrgConParamType
{
	UINT16			iInstanceId;			/* C:		*/
	UINT8			bUserNum;				/* C:		*/
	struct {
		UINT8		bStsEnable		:1; 	/* C:		*/
		UINT8		Reserved1		:3;
		UINT8		bPortNum		:4; 	/* C:		*/
	} sStsPort;
} ST_OrgConParamType;

typedef struct ST_CmOrgRegistConTblType
{
	UINT16			iParamNum;				/* C:		*/
	UINT16			iPad1;
/*	ST_OrgConParamType	sParam[]; */		/* C:		*/
} ST_CmOrgRegistConTblType;

/*----------------------------------------------------------------------------
** ST Connection manager originate open status
**----------------------------------------------------------------------------
*/
typedef struct ST_CmOrgOpenStatusType
{
	UINT32				lTid;				/* C:		*/
	UINT16				iProduceCid;		/* C:		*/
	UINT16				iConsumeCid;		/* C:		*/
	UINT16				iInstanceId;		/* C:		*/
	CI_NetworkIdType	xNetworkId; 		/* C:		*/
} ST_CmOrgOpenStatusType;

/*----------------------------------------------------------------------------
** ST Connection manager originate close status
**---------------------------------------------------------------------------
*/
typedef struct ST_CmOrgCloseStatusType
{
	UINT32				lTid;				/* C:		*/
	UINT16				iPad1;
	UINT16				iPad2;
	UINT16				iInstanceId;		/* C:		*/
	CI_NetworkIdType	xNetworkId; 		/* C:		*/
} ST_CmOrgCloseStatusType;

/*----------------------------------------------------------------------------
** ST Connection manager target open status
**----------------------------------------------------------------------------
*/
typedef struct ST_CmTrgOpenStatusType
{
	UINT32				lTid;				/* C:		*/
	UINT16				iProduceCid;		/* C:		*/
	UINT16				iConsumeCid;		/* C:		*/
	UINT16				iPad1;
	CI_NetworkIdType	xNetworkId; 		/* C:		*/
} ST_CmTrgOpenStatusType;

/*----------------------------------------------------------------------------
** ST Connection manager target close status
**----------------------------------------------------------------------------
*/
typedef struct ST_CmTrgCloseStatusType
{
	UINT32				lTid;				/* C:		*/
	UINT16				iPad1;
	UINT16				iPad2;
	UINT16				iPad3;
	CI_NetworkIdType	xNetworkId; 		/* C:		*/
} ST_CmTrgCloseStatusType;

/*----------------------------------------------------------------------------
** ST Connection manager message connection open status
**----------------------------------------------------------------------------
*/
#define ST_CM_TYPE_CLIENT			0x00
#define ST_CM_TYPE_TARGET			0x01
#define ST_CM_TYPE_BRIDGE			0x02

typedef struct ST_CmGenOpenStatusType
{
	UINT32				lTid;				/* C: Transport ID		*/
	UINT32				lAid;				/* C: Application Id	*/
	UINT8				bType;				/* C:					*/
	UINT8				bClass; 			/* C:					*/
	UINT16				iPad1;
	CI_NetworkIdType	xNetworkId1;		/* C:					*/
	CI_NetworkIdType	xNetworkId2;		/* C:					*/
} ST_CmGenOpenStatusType;

/*----------------------------------------------------------------------------
** ST Connection manager message connection close status
**----------------------------------------------------------------------------
*/
typedef struct ST_CmGenCloseStatusType
{
	UINT32				lTid;				/* C: Transport ID		*/
} ST_CmGenCloseStatusType;

/*----------------------------------------------------------------------------
** ST Connection manager register originate connection table
**----------------------------------------------------------------------------
*/
typedef struct ST_CmGenRegistConTblType
{
	UINT16		iParamNum;					/* C:					*/
/*	UINT16		iInstanceId[]; */			/* C:					*/
} ST_CmGenRegistConTblType;

/*----------------------------------------------------------------------------
** ST Port online / offline status
**----------------------------------------------------------------------------
*/
typedef struct ST_PtLineStsType
{
	UINT8	bPortNum;	/* C:		*/
} ST_PtLineStsType;

/*----------------------------------------------------------------------------
** ST Port configuration error status
**----------------------------------------------------------------------------
*/
typedef struct ST_PtConfigErrType
{
	UINT8	bPortNum;	/* C:		*/
	UINT8	bPad1;
	UINT16	iErrCode;	/* C:		*/
} ST_PtConfigErrType;

/*----------------------------------------------------------------------------
** ST Port controller fault status
**----------------------------------------------------------------------------
*/
typedef struct ST_PtContFaultStsType
{
	UINT8				bPortNum;	/* C:		*/
	UINT8				abPad1[3];
	PtContFaultIdType	nFaultCode; /* C:		*/
} ST_PtContFaultStsType;

/*----------------------------------------------------------------------------
** ST Port kepper mac parameter status
**----------------------------------------------------------------------------
*/
#define ST_PT_KP_DEFAULT	0
#define ST_PT_KP_MATCH		1
#define ST_PT_KP_MISMATCH	2

typedef struct	ST_PtKeeperStsType
{
	UINT16	iStatus;	/* C:		*/
} ST_PtKeeperStsType;

/*----------------------------------------------------------------------------
** UM Handle check
**----------------------------------------------------------------------------
*/
typedef struct UM_HandleCheckType
{
	UINT16	iHandle;	/* C:		*/
} UM_HandleCheckType;

/*----------------------------------------------------------------------------
** UM Id indicate
**----------------------------------------------------------------------------
*/
typedef struct UM_IdIndicateType
{
	BOOL8	fExist; 	/* C:		*/
	UINT8	bPad1;
	UINT16	iId;		/* C:		*/
} UM_IdIndicateType;

EXTFUNC NaStatusType NAI_GetProductName( NA_DiGetProductNameType* pNaDiGetProductName );	/* NSID_NAI_GET_PRODUCT_NAME	*/

#endif

