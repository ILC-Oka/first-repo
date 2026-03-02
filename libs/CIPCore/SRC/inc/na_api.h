/*****************************************************************************
** (C)	Copyright OMRON Corporation 2001 : All Rights Reserved
******************************************************************************
*/
/*****************************************************************************
** Description
** -----------
** CIP core public interface of network API.
******************************************************************************
*/
#ifndef NA_API_H
#define NA_API_H


#if 0	//linux
#include <os9def.h>		/*struct iovec*/
#include <fd.h>
#else
		//linux
typedef	int		event_id;
#include <fd.h>
#include <semaphore.h>
#include "en_sock.h"		/*struct iovec*/
#endif

#include <na_stat.h>
#include <FgwGenericType.h>
#include <FgwError.h>
#include <FgwShmem.h>
#include "CIPCoreAPI.h"

#include <mqueue.h>

#ifdef __cplusplus
extern "C" {
#endif

/*****************************************************************************
** Comon constants & message types
******************************************************************************/

#define NA_SRV_TASK_CLASS	0xFFFF

/*----------------------------------------------------------------------------
** CM Unit of connection to start or stop or close.
**----------------------------------------------------------------------------
*/
#define	CM_TID_CONNECTION			0x00
#define	CM_ORIGINATOR_CONNECTION	0x01
#define	CM_TARGET_CONNECTION		0x02
#define	CM_ALL_CONNECTION			0x03

/*----------------------------------------------------------------------------
** MR ClassNamesize
**----------------------------------------------------------------------------
*/
#define	MR_CLASS_NAME_LENGTH_MAX	48

/*----------------------------------------------------------------------------
** CIPCore API Library
**----------------------------------------------------------------------------
*/
#define	APP_DATA_NOTUSECODE					-1

#define CIPAPP_EVENTID_TYPE_NORMAL			0
#define CIPAPP_EVENTID_TYPE_EXPMSG			1
#define CIPAPP_EVENTID_TYPE_APPSRV			2

#define CIPAPP_MAX_APP_HANDLE_NUM			16
#define CIPAPP_MAX_MSG_PARAM_NUM			128
#define CIPAPP_MAX_OBJECT_LIST_NUM			255

#define	CIPAPP_MAX_APP_NAMESIZE				64

#define	CIPAPP_DEFAULT_MESSAGESIZE			502

/*****************************************************************************/
/* typedef																	 */
/*****************************************************************************/
typedef struct iovec 				IOVector;
typedef struct CIPAppShmem 			CIPAppShmem;
typedef struct CIPAppMessageQueue	CIPAppMessageQueue;
typedef struct CIPApp 	 			CIPApp;
typedef struct CIPAppCell 			CIPAppCell;
typedef struct CIPAppHandleParam 	CIPAppHandleParam;
typedef struct CIPAppMessageParam 	CIPAppMessageParam;
typedef NaStatusType	(*pFuncNaClientType)(void*);

enum
{
	eAttributeCIPApp_Normal = 0x01,
	eAttributeCIPApp_CIPObject = 0x02
};

/*----------------------------------------------------------------------------*/
/* CIP Application Message Queue											  */
/*----------------------------------------------------------------------------*/
struct CIPAppMessageQueue
{
	char	name[32];
	mqd_t	id;
	INT32	maxMsgSize;
	void*	buf;
};

/*----------------------------------------------------------------------------*/
/* CIP Application ControlData												  */
/*----------------------------------------------------------------------------*/
struct CIPApp
{
	BOOL					isUse;
	DWORD 					appID;						/* Application ID				  */
	char					appName[64];				/* Application Name(Max64char)	  */
	CIPAppMessageQueue		normal_send;
	CIPAppMessageQueue		normal_receive;
	CIPAppMessageQueue		expmsg_send;
	CIPAppMessageQueue		expmsg_receive;
	CIPAppMessageQueue		appSrv_send;
	CIPAppMessageQueue		appSrv_receive;
	int						receiveCells_norm;			/* Recieved Cell Index 			  */
	int						receiveCells_exp;			/* Recieved Cell Index 			  */
	int						receiveCells_appSrv;		/* Recieved Cell Index			  */
	int						attributeCIPApp;

	CIPApp_cipcoreVersion coreVersion;
};

/*----------------------------------------------------------------------------*/
/* CIP Cell ControlData														  */
/*----------------------------------------------------------------------------*/
struct CIPAppCell
{
	int 	next;
	int 	priority;
	DWORD 	dataByteSize;
	UINT32 	vectorCount;
	BYTE 	data[2500]	;		/*sizeof(combuf+sizeof(explicitmessage)+sizeof(networkpath)*/
};

/*----------------------------------------------------------------------------*/
/* CIP ShareMemory Data														  */
/*----------------------------------------------------------------------------*/
struct CIPAppShmem
{
	CIPApp 		apps[256];
	int 		freeCells_norm;
	int			freeCells_exp;
	int			freeCells_appSrv;
	BOOL		appIDWrapped;
	DWORD		appID;
	DWORD		appCnt;
	CIPAppCell 	cells_norm[32];
	CIPAppCell 	cells_exp[32];
	CIPAppCell	cells_appSrv[8];
};

/*----------------------------------------------------------------------------*/
/* CIP ApplicationHandle Data												  */
/*----------------------------------------------------------------------------*/
struct CIPAppHandleParam
{
	pFgwShmemHandle shmemHandle;
	CIPAppShmem* 	shmem;
	CIPApp* 		thisApp;
	WORD			responsestatus;
};

/*----------------------------------------------------------------------------*/
/* CIP ApplicationMessage Data												  */
/*----------------------------------------------------------------------------*/
struct CIPAppMessageParam
{
	CIPAppHandle	appHandle;
	CIPExplicitType	type;
	CIPNetworkPath	networkPath;
	DWORD			timeoutMilisec;
	DWORD			explicitMessageMaxSize;
	WORD			connectionID;
	WORD			connectionStatus;
	BOOL			useStatus;
};

/*----------------------------------------------------------------------------
** CI Netwotk ID
**----------------------------------------------------------------------------
*/
typedef struct CI_NetworkIdType
{
	union
	{
		UINT8			BYTE;
		struct
		{
			UINT8		SegType :3;
			UINT8		ExtSize :1;
			UINT8		Id		:4;
		} BIT;
	} PortNum;
	union
	{
		UINT8			FixAd;
		struct
		{
			UINT8		AdSize;
		/*	UINT8		bAd[]; */
		} FlexAd;
	} Address;
} CI_NetworkIdType;

/*----------------------------------------------------------------------------
** CIPCoreVersionDataType
**----------------------------------------------------------------------------
*/
typedef struct CIPCoreVersionDataType
{
	UINT32					lSupportVersionNum;  	/* SupportVersionNum	*/
	CIPApp_cipcoreVersion	sSupportVersionData[1];	/* SupportVersionList	*/
} CIPCoreVersionDataType;

/*****************************************************************************
** Communication buffer type
******************************************************************************
*/
typedef struct NaComBufType
{
	UINT8	*pData; 		/* pointer to start of active buffer data		*/
	UINT16	iReqSize;		/* requested allocation size					*/
	UINT16	iBufSize;		/* max size of the buffer (heap block size) 	*/
	UINT16	iDataSize;		/* size of active data in buffer				*/
	UINT8	bUseCount;		/* use count for shared ComBufs 				*/
	UINT8	bPad;			/* make sure things stay word aligned			*/
} NaComBufType;

/*****************************************************************************
** Message type
******************************************************************************
*/
#define NA_RSP_MSG_FLG			0x8000	/* Response message flag				*/
#define NA_RSP_SUPPRESSED_FLG	0x4000	/* Response message suppressive flag	*/
//#define NA_RSP_MSG_FLG			0x00	/* Response message flag				*/
//#define NA_RSP_SUPPRESSED_FLG	0x00	/* Response message suppressive flag	*/
#define NA_SERVICE_CODE_MASK	0x3FFF

typedef struct NA_MessageType
{
	UINT32			lMsghead;
	UINT16			iDtskid;
	UINT16			iDmbxid;
	UINT16			iStskid;
	UINT16			iSmbxid;
	UINT16			iSrvcode;
	UINT16			iRespsts;
	UINT32			appID;
	UINT8			abPad[4];
	NaComBufType	*pComBuf;
} NA_MessageType;

/*---------------------------------------------------------------------------
** na_RespDataSendReqType
**---------------------------------------------------------------------------
*/
typedef struct na_RespDataSendReqType
{
	UINT16	iSize;
	void*	pData;
} na_RespDataSendReqType;

/*****************************************************************************
** Incluide application service
******************************************************************************
*/
/*#include "na_srv.h"*/

/*****************************************************************************
** NA service IDs
******************************************************************************
*/
typedef enum NaSidType
{
	/*
	** Network maintenance service
	*/
	NSID_NAM_OPEN			= 0x0001,	/* Param: NA_OpenParamType					*/ /* 0x0001 */
	NSID_NAM_CLOSE, 					/* Param: NA_CloseParamType 				*/ /* 0x0002 */
	NSID_NAM_CHANGE_MAC,				/* Param: NA_ChangeMacParamType 			*/ /* 0x0003 */
	NSID_NAM_ADD_OBJECT,				/* Param: NA_AddObj3ParamType				*/ /* 0x0004 */
	NSID_NAM_ADD_OBJECT2,				/* Param: NA_AddObj3ParamType				*/ /* 0x0005 */
	NSID_NAM_ADD_OBJECT3,				/* Param: NA_AddObj3ParamType				*/ /* 0x0006 */
	NSID_NAM_DEL_OBJECT,				/* Param: NA_DelObjParamType				*/ /* 0x0007 */
	NSID_NAM_CLEAR_PARAM,				/* Param: non								*/ /* 0x0008 */
	/*
	** Unconnected message service
	*/
	NSID_NAU_MESSAGE_SEND,				/* Param: NA_SendMsgParamType				*/ /* 0x0009 */
	NSID_NAU_MESSAGE_SEND_EXIST_CONFIRM,/* Param: NA_SendMsgParamType				*/ /* 0x000A */
	/*
	** I/O connection service
	*/
	NSID_NA1_START_SCAN,				/* Param: NA_CmStartStopType				*/ /* 0x000B */
	NSID_NA1_STOP_SCAN, 				/* Param: NA_CmStartStopType				*/ /* 0x000C */
	NSID_NA1_CLOSE_CONNECT, 			/* Param: NA_C1CloseType					*/ /* 0x000D */
	NSID_NA1_RUN_IDLE,					/* Param: NA_C1RunIdleType					*/ /* 0x000E */
	/*
	** ControlNet service
	*/
	NSID_NAC_GET_MODERATOR, 			/* Param: NA_CnGetModeratorType 			*/ /* 0x000F */
	NSID_NAC_TX_AVAIL_STS,				/* Param: NA_CnTxAvailStsType				*/ /* 0x0010 */
	/*
	** TNS service
	*/
	NSID_NAT_IOI_GET_BY_NAME,			/* Param: NA_TnIoiGetByNameType 			*/ /* 0x0011 */
	NSID_NAT_IOI_GET_BY_NAME_EX,		/* Param: NA_TnIoiGetByNameExType			*/ /* 0x0012 */
	NSID_NAT_NAME_GET_BY_TNINS, 		/* Param: NA_TnNameGetByTnInsType			*/ /* 0x0013 */
	NSID_NAT_HANDLE_RELEASE,			/* Param: NA_TnHandleReleaseType			*/ /* 0x0014 */
	/*
	** Diagnostic service
	*/
	NSID_NAD_CIP_ABORT_PACKETS, 		/* Param: NA_DgAbortPacketsType 			*/ /* 0x0015 */
	NSID_NAD_IP_ABORT_PACKETS,			/* Param: NA_DgAbortPacketsType 			*/ /* 0x0016 */
	NSID_NAD_GET_PERFORMANCE,			/* Param: NA_DgGetPerformanceType			*/ /* 0x0017 */
	/*
	** Device information service
	*/
	NSID_NAI_GET_PRODUCT_NAME,			/* Param: NA_DiGetProductNameType			*/ /* 0x0018 */
	NSID_NAI_GET_IDENTITY,				/* Param: NA_DiGetIdentityType	 			*/ /* 0x0019 */
	/*
	** Assembly service
	*/
	NSID_NAA_GET_ASSEMBLY_TABLE,		/* Param: NA_AssemDataType					*/ /* 0x001A */
	/*
	** Class3 Connection service
	*/
	NSID_CLASS3_CONNECTION_OPEN,		/* Param: NA_C3ConnectionOpenParamType		*/ /* 0x001B */
	NSID_CLASS3_CONNECTION_CLOSE, 		/* Param: NA_C3ConnectionCloseParamType		*/ /* 0x001C */
	NSID_CLASS3_MESSAGE_SEND, 			/* Param: NA_C3MessageParamType				*/ /* 0x001D */
	/*
	** NetworkWho Request service
	*/
	NSID_NETWORKWHO_REQUEST,			/* Param: -									*/ /* 0x001E */
	/*
	** CIPCore Infomation Service
	*/
	NSID_GET_COREOBJ_CLASSID,			/* Param: NA_ClassInfoParamType				*/ /* 0x001F */
	NSID_GET_CIPOBJLIST,				/* Param: - 								*/ /* 0x0020 */
	NSID_GET_CORE_VERSION_REQUEST,		/* Param: -									*/ /* 0x0021 */
	/*
	** Registar ApplicaitonService Service
	*/
	NSID_REGSTER_APPSERVICE,			/* Param: NA_RegAppSrvParamType				*/ /* 0x0022 */ /* nsc_changed 20080110 */
	/*
	** End marker
	*/
	NSID_LAST_NUMBER
} NaSidType;

#define	API_SID_RX_EXPLICIT3	0x3FFF

/*****************************************************************************
** API & Message parameter type
******************************************************************************
*/

/*----------------------------------------------------------------------------
** NA_AddObjParamType
**----------------------------------------------------------------------------
*/
typedef struct NA_AddObjParamType
{
	UINT16				iClassId;								/* A:								*/
	UINT16				iSrvcode;								/* A:								*/
	pFuncNaClientType	pFunc;									/* A:								*/
	UINT32				lAppID;									/* ApplicationID					*/
	UINT16				iClassNameLength;						/* ClassNameSize(Byte)				*/
	UINT8				abClassName[MR_CLASS_NAME_LENGTH_MAX];	/* ClassName						*/
} NA_AddObjParamType;

/*----------------------------------------------------------------------------
** NA_AddObj3ParamType
**----------------------------------------------------------------------------
*/
typedef struct NA_AddObj3ParamType
{
	UINT16				iClassId;								/* Application ClassID				*/
	UINT16				iSrvcode;								/* Regist Service Code				*/
	pFuncNaClientType	pFunc;									/* Regist FunctionPointer			*/
	UINT32				lAppID;									/* ApplicationID					*/
	UINT16				iMessageSize;							/* ExpMsgSize that can be received	*/
	UINT16				iClassNameLength;						/* ClassNameSize(Byte)				*/
	UINT8				abClassName[MR_CLASS_NAME_LENGTH_MAX];	/* ClassName						*/
} NA_AddObj3ParamType;

/*----------------------------------------------------------------------------
** NA_ClassInfoParamType
**----------------------------------------------------------------------------
*/
typedef struct NA_ClassInfoParamType
{
	UINT32				lClassId;								/* A:								*/
	UINT32				lClassNameLength;						/* ClassNameSize(Byte)				*/
	UINT8				abClassName[MR_CLASS_NAME_LENGTH_MAX];	/* ClassName						*/
} NA_ClassInfoParamType;

/*----------------------------------------------------------------------------
** NA_DelObjParamType
**----------------------------------------------------------------------------
*/
typedef struct NA_DelObjParamType
{
	UINT16	iClassId;	/* A:	*/
} NA_DelObjParamType;

/*----------------------------------------------------------------------------
** NA_SendMsgParamType
**----------------------------------------------------------------------------
*/
typedef struct NA_SendMsgParamType
{
	UINT32			lAppHandle; 		/* A:								*/
	NaComBufType* 	pTargetPath;		/* A:								*/
	NaComBufType* 	pExpMessage;		/* A:								*/
	UINT32			lTimeout;			/* A: millisecond response timeout	*/
} NA_SendMsgParamType;

/*----------------------------------------------------------------------------
** NA_GetCoreVerDataParamType
**----------------------------------------------------------------------------
*/
typedef struct NA_GetCoreVerDataParamType
{
	BYTE			bLastMajor;
	BYTE			bLastMinor;
	BYTE			bCurrentMajor;
	BYTE			bCurrentMinor;
}NA_GetCoreVerDataParamType;

/*----------------------------------------------------------------------------
** NA_SetCoreVerDataParamType
**----------------------------------------------------------------------------
*/
typedef struct NA_SetCoreVerDataParamType
{
	BYTE			bMajor;
	BYTE			bMinor;
}NA_SetCoreVerDataParamType;

/*----------------------------------------------------------------------------
** NA_RegAppSrvParamType
**----------------------------------------------------------------------------
*/
typedef struct NA_RegAppSrvParamType
{
	UINT32			lApplicationId;
	UINT16			iApplicationServiceId;
}NA_RegAppSrvParamType;

/*----------------------------------------------------------------------------
** NA_C1CloseType
**----------------------------------------------------------------------------
*/
typedef struct NA_C1CloseType
{
	UINT32	lTid;			/* A: Transport ID						*/
} NA_C1CloseType;

/*----------------------------------------------------------------------------
** NA_C1RunIdleType
**----------------------------------------------------------------------------
*/
typedef struct NA_C1RunIdleType
{
	BOOL8	fRun;			/* A: 1=RUN 0=IDLE						*/
} NA_C1RunIdleType;

/*----------------------------------------------------------------------------
** NA_C1RegInsType
**----------------------------------------------------------------------------
*/
typedef struct NA_C1RegMemberType
{
	UINT16				iDataSizeBit;			/* A:	*/
	UINT16				iClass; 				/* A:	*/
	UINT16				iInstance;				/* A:	*/
} NA_C1RegMemberType;

typedef struct NA_C1RegInsType
{
	UINT16				iInsNumber; 			/* A:	*/
	UINT16				iNumMember; 			/* A:	*/
/*	NA_C1RegMemberType	sMember[]; */			/* A:	*/
} NA_C1RegInsType;

/*----------------------------------------------------------------------------
** NA_C1RegInsType
**----------------------------------------------------------------------------
*/
typedef struct NA_C1RegCodeDefType
{
	UINT32				lNaStatus;				/* A:	*/
	UINT16				iCiCode;				/* A:	*/
	UINT16				iPad;
} NA_C1RegCodeDefType;

typedef struct NA_C1RegErrorCodeType
{
	UINT16				iNumCode;				/* A:	*/
	UINT16				iPad;					/* A:	*/
/*	NA_C1RegCodeDefType sCode[]; */ 			/* A:	*/
} NA_C1RegErrorCodeType;

/*----------------------------------------------------------------------------
** NA_C1ConnUnitType
**----------------------------------------------------------------------------
*/
typedef struct NA_C1ConnUnitType
{
	UINT32	lTid;					/* A: Transport ID (It is valid at fType=2)  */
	UINT8	bType;					/* A: Unit of Connection					 */
									/*	  0: Use Tid							 */
									/*	  1: All originator connections 		 */
									/*	  2: All Target connections 			 */
									/*	  3: All connections					 */
} NA_C1ConnUnitType;

/*----------------------------------------------------------------------------
** NA_CnGetModeratorType
**----------------------------------------------------------------------------
*/
typedef struct NA_CnGetModeratorType
{
	UINT8	bModMacId;		/* C:	*/
} NA_CnGetModeratorType;

/*----------------------------------------------------------------------------
** NA_CnTxAvailStsType
**----------------------------------------------------------------------------
*/
typedef struct NA_CnTxAvailStsType
{
	BOOL8	fSchAvail;		/* C:	*/
	BOOL8	fUnschAvail;	/* C:	*/
} NA_CnTxAvailStsType;

/*----------------------------------------------------------------------------
** NA_TnIoiGetByNameType
**----------------------------------------------------------------------------
*/
typedef struct NA_TnIoiGetByNameType
{
	NaComBufType	*pName; 	/* A:	*/
	UINT16			iClass; 	/* C:	*/
	UINT16			iInstance;	/* C:	*/
} NA_TnIoiGetByNameType;

/*----------------------------------------------------------------------------
** NA_TnIoiGetByNameExType
**----------------------------------------------------------------------------
*/
typedef struct NA_TnIoiGetByNameExType
{
	NaComBufType	*pName; 		/* A:	*/
	UINT16			iClass; 		/* C:	*/
	UINT16			iInstance;		/* C:	*/
	UINT16			iTnInstance;	/* C:	*/
	UINT16			iPad;
} NA_TnIoiGetByNameExType;

/*----------------------------------------------------------------------------
** NA_TnNameGetByTnInsType
**----------------------------------------------------------------------------
*/
typedef struct NA_TnNameGetByTnInsType
{
	UINT8			*pbName;		/* C:	*/
	UINT16			iNameSize;		/* C:	*/
	UINT16			iClass; 		/* C:	*/
	UINT16			iInstance;		/* C:	*/
	UINT16			iTnInstance;	/* A:	*/
} NA_TnNameGetByTnInsType;

/*----------------------------------------------------------------------------
** NA_TnHandleReleaseType
**----------------------------------------------------------------------------
*/
typedef struct NA_TnHandleReleaseType
{
	UINT16	iHandle;				/* A:	*/
} NA_TnHandleReleaseType;

/*----------------------------------------------------------------------------
** NA_DgAbortPacketsType
**----------------------------------------------------------------------------
*/
typedef struct NA_DgAbortPacketsType
{
	BOOL8	fClear; 				/* A:	*/
	UINT8	bPad;
	UINT16	iPad;
	struct
	{
		UINT32	lRx;				/* C:	*/
		UINT32	lTx;				/* C:	*/
	} sPort[ 4 ];
} NA_DgAbortPacketsType;

/*----------------------------------------------------------------------------
** NA_DgGetPerformanceType
**----------------------------------------------------------------------------
*/
typedef struct NA_DgGetPerformanceType
{
	UINT16	iMaxNum;				/* A:	*/
	UINT16	iRespNum;				/* C:	*/
	UINT32	*plBuff;				/* A:	*/
} NA_DgGetPerformanceType;

/*----------------------------------------------------------------------------
** NA_DgGetHeapBlocksType
**----------------------------------------------------------------------------
*/
typedef struct NA_DgGetHeapMemberType
{
	UINT32					lSize;					/* C:	*/
	UINT32					lCapacities;			/* C:	*/
	UINT32					lPopulations;			/* C:	*/
} NA_DgGetHeapMemberType;

typedef struct NA_DgGetHeapBlocksType
{
	UINT16					iGetPartitions; 		/* A:	*/
	UINT16					iMaxPartitions; 		/* C:	*/
/*	NA_DgGetHeapMemberType	sMember[];	*/
} NA_DgGetHeapBlocksType;

/*----------------------------------------------------------------------------
** NA_DiGetIdentityType
**----------------------------------------------------------------------------
*/
typedef struct NA_DiGetIdentityType
{
	UINT16	iVendor;				/* C:	*/
   	UINT16	iProductType;			/* C:	*/
   	UINT16	iProductCode;			/* C:	*/
   	UINT8	bMajorRevision;			/* C:	*/
   	UINT8	bMinorRevision;			/* C:	*/
	UINT16	iReserved1;
   	UINT8	lSerialNumber[ 4 ];		/* C:	*/
   	UINT8  	bProductNameLength;		/* C:	*/
   	UINT8  	abProductName[ 32 ];	/* C:	*/
	UINT8	bReserved2;
} NA_DiGetIdentityType;

/*----------------------------------------------------------------------------
** NA_AssemMemType
**----------------------------------------------------------------------------
*/
typedef struct NA_AssemMemType
{
	UINT16	iMemClsID;				/* C: */
	UINT16	iMemInsID;				/* C: */
	UINT16	iMemOffset;				/* C: */
} NA_AssemMemType;

/*----------------------------------------------------------------------------
** NA_AssemInsType
**----------------------------------------------------------------------------
*/

typedef struct NA_AssemInsType
{
  /*struct
	{ */
		UINT16				iAssemInsID;	/* C: */
		UINT16				iTotalMemNum;	/* C: */
	/* NA_AssemMemType* 	sMember[]; */	/* C: */
  /*}
	sInstance[];*/
} NA_AssemInsType;

/*----------------------------------------------------------------------------
** NA_AssemDataType
**----------------------------------------------------------------------------
*/
typedef struct NA_AssemDataType
{
	UINT16				iReqTableNo;	/* A:	*/
	UINT16				iTotal; 		/* C:	*/
	UINT16				iGetInsNum; 	/* C:	*/
	NA_AssemInsType 	*pInstance; 	/* C:	*/
} NA_AssemDataType;

/*---------------------------------------------------------------------------*/
/* NA_C3ConnectionOpenParamType												 */
/*---------------------------------------------------------------------------*/
typedef struct	NA_C3ConnectionOpenParamType
{
	UINT32			lAppHandle;
	UINT32			lRpi;
	UINT16			iConnectionHandle;
	UINT16			iConnectionSize;
	NaComBufType*	pTargetPath;
}NA_C3ConnectionOpenParamType;

/*---------------------------------------------------------------------------*/
/* NA_C3ConnectionCloseParamType 											 */
/*---------------------------------------------------------------------------*/
typedef struct	NA_C3ConnectionCloseParamType
{
	UINT32			lAppHandle;
	UINT16			iConnectionHandle;
	UINT16			iPad;
	NaComBufType*	pTargetPath;
}NA_C3ConnectionCloseParamType;

/*---------------------------------------------------------------------------*/
/* NA_C3ConnectionReplyHeaderType 											 */
/*---------------------------------------------------------------------------*/
typedef struct	NA_C3ConnectionReplyHeaderType
{
	UINT8			bReplyService;
	UINT8			Reserve;
	UINT8			bGeneralStatus;
	UINT8			bExtStatusSizeWord;
	UINT16			iExtStatus;
	UINT16			iTConnMaxSize;
	UINT8			bRemainingPathSize;
	UINT8			bPad[3];
}NA_C3ConnectionReplyHeaderType;

/*---------------------------------------------------------------------------*/
/* NA_C3ReplyHeaderType		 												 */
/*---------------------------------------------------------------------------*/
typedef struct	NA_C3ReplyHeaderType
{
	UINT8			bReplyService;
	UINT8			Reserve;
	UINT8			bGeneralStatus;
	UINT8			bExtStatusSizeWord;
	UINT16			iExtStatus;
	UINT16			iPad;
}NA_C3ReplyHeaderType;

/*---------------------------------------------------------------------------*/
/* NA_UCMMReplyHeaderType 													 */
/*---------------------------------------------------------------------------*/
typedef struct	NA_UCMMReplyHeaderType
{
	UINT8			bReplyService;
	UINT8			Reserve;
	UINT8			bGeneralStatus;
	UINT8			bExtStatusSizeWord;
	UINT16			iExtStatus;
	UINT8			bRemainingPathSize;
	UINT8			bPad;
}NA_UCMMReplyHeaderType;

/*---------------------------------------------------------------------------*/
/* NA_C3MessageParamType	 											 	 */
/*---------------------------------------------------------------------------*/
typedef struct	NA_C3MessageParamType
{
	UINT32				lAppHandle;
	UINT16				iConnectionHandle;
	UINT16				iPad;
	NaComBufType*		pMessage;
	INT32				messageParamID;
}NA_C3MessageParamType;

/*--------------------------------------------------------------------------*/
/* UCMM / Class3 Receive Explicit Message (Normal / with ClientPath)		*/
/*--------------------------------------------------------------------------*/
typedef struct NA_ExplicitSrvReqParamType
{
	UINT16				iClassID; 		 	/* destination object class number		*/
	UINT16				iInstanceID;		/* destination object instance number	*/
	UINT32	 			lNaHandle;			/* pointer to packet trrible			*/
}NA_ExplicitSrvReqParamType;

/*--------------------------------------------------------------------------*/
/* UCMM / Class3 Receive Explicit Message (LargeSizeExplicit/ ClientPath)	*/
/*--------------------------------------------------------------------------*/
typedef struct NA_ExplicitSrvReqParam3Type
{
	UINT16				iClassID; 		 	/* destination object class number		*/
	UINT16				iInstanceID;	 	/* destination object instance number	*/
	UINT32	 			lNaHandle;			/* pointer to packet trrible			*/
	UINT16				iExplicitMaxSize;	/* max message size by root : (BYTE)	*/
	UINT16				iPad;				/* Padding Data							*/
}NA_ExplicitSrvReqParam3Type;

/*****************************************************************************
**
** Extern
**
*******************************************************************************/
/*
** CIP Application Programing Interface Service
*/
/*---------------------------------------------------------------------------*/
/* CIPApp_sendData															 */
/*---------------------------------------------------------------------------*/
EXTFUNC	BOOL CIPApp_sendData(
						CIPAppHandle 	handle,
						const DWORD 	appID,
						NA_MessageType* message,		/*in/out*/
						const 			IOVector* vector,
						const int 		vectorCount,
						DWORD			eventID_Type,
						BOOL			isExternalApp
);
/*---------------------------------------------------------------------------*/
/* CIPApp_recvCellWithoutRelease											 */
/*---------------------------------------------------------------------------*/
EXTFUNC int CIPApp_recvCellWithoutRelease(				/* return: cellIndex */
									CIPAppHandle 	handle,
									DWORD 			timeoutMilisec,
									DWORD			eventID_Type,
									BOOL			isExternalApp
);

/*---------------------------------------------------------------------------*/
/* CIPApp_releaseReceivedCell												 */
/*---------------------------------------------------------------------------*/
EXTFUNC BOOL CIPApp_releaseReceivedCell(
	CIPAppHandle appHandleID,
	DWORD	eventID_Type
);

/*---------------------------------------------------------------------------*/
/* CIPAppCell_deserializeDataWithoutCopy									 */
/*---------------------------------------------------------------------------*/
EXTFUNC int CIPAppCell_deserializeDataWithoutCopy(		/*return:vectorCount*/
										CIPAppCell* cell,
										NA_MessageType** na_msg,
										IOVector* vector,
										UINT32 vectorCount
);

/*---------------------------------------------------------------------------*/
/* CIPApp_getCell													 		 */
/*---------------------------------------------------------------------------*/
EXTFUNC CIPAppCell* CIPApp_getCell(CIPAppHandle appHandleID,
									int cellIndex,
									DWORD	eventID_Type	/*return:cellIndex*/
);

/*---------------------------------------------------------------------------*/
/* CIPApp_getAppIDByName													 */
/*---------------------------------------------------------------------------*/
EXTFUNC DWORD CIPApp_getAppIDByName(			/*return:appID*/
	CIPAppHandle appHandleID,
	const char* appName
);

#if 0
/*
** Network maintenance service		(function / message)
*/
EXTFUNC NaStatusType	NAM_Open( NA_OpenParamType *pNaOpenParam ); 					/* NSID_NAM_OPEN				*/
EXTFUNC NaStatusType	NAM_Close( NA_CloseParamType *pNaCloseParam );					/* NSID_NAM_CLOSE				*/
EXTFUNC NaStatusType	NAM_ChangeMac( NA_ChangeMacParamType *pNaChangeMacParam );		/* NSID_NAM_CHANGE_MAC			*/
EXTFUNC NaStatusType	NAM_AddObject( NA_AddObjParamType *pNaAddObjParam ); 			/* NSID_NAM_ADD_OBJECT			*/
EXTFUNC NaStatusType	NAM_AddObject2( NA_AddObjParamType *pNaAddObjParam ); 			/* NSID_NAM_ADD_OBJECT2 		*/
EXTFUNC NaStatusType	NAM_DelObject( NA_DelObjParamType *pNaDelObjParam ); 			/* NSID_NAM_DEL_OBJECT			*/
EXTFUNC NaStatusType	NAM_ClearParam( void );											/* NSID_NAM_CLEAR_PARAM 		*/
#endif /*0*/

#if 0
/*
** Communication buffer services	(function only)
*/
EXTFUNC NaStatusType	NAB_NewComBuf			( NaComBufType **pComBuf, UINT16 iSize );
EXTFUNC NaStatusType	NAB_DeleteComBuf		( NaComBufType *pComBuf );
EXTFUNC NaStatusType	NAB_AttachComBuf		( NaComBufType *pComBuf );
EXTFUNC NaStatusType	NAB_TradeForBiggerClear ( NaComBufType **pComBuf, UINT16 iNewSize );
#endif
/*
** Unconnected message service
*/
/*									(function / message)	*/
EXTFUNC NaStatusType	NAU_SendExpMessage		( NA_SendMsgParamType *pNaSendMsgParam );			/* NSID_NAU_MESSAGE_SEND		*/
/*									(function only) 		*/
EXTFUNC NaStatusType	NAU_RespExpMessage		( NA_MessageType *pNaMessage );
EXTFUNC NaStatusType	NAU_SendExpMessageNB	( NA_MessageType *pNaMessage );
/*
** I/O connection service
*/
/*									(function / message)	*/
EXTFUNC NaStatusType	NA1_StartScan			( NA_C1ConnUnitType *pNaC1ConnUnit );				/* NSID_NA1_START_SCAN			*/
EXTFUNC NaStatusType	NA1_StopScan			( NA_C1ConnUnitType *pNaC1ConnUnit );				/* NSID_NA1_STOP_SCAN			*/
EXTFUNC NaStatusType	NA1_CloseConnect		( NA_C1ConnUnitType *pNaC1ConnUnit );				/* NSID_NA1_CLOSE_CONNECT		*/
EXTFUNC NaStatusType	NA1_RunIdle 			( NA_C1RunIdleType *pNaC1RunIdle ); 				/* NSID_NA1_RUN_IDLE			*/
/*									(function only) 		*/
EXTFUNC NaStatusType	NA1_RegInsService		( NA_C1RegInsType *pNaC1RegIns );
EXTFUNC NaStatusType	NA1_RegErrorCode		( NA_C1RegErrorCodeType *pNaC1RegErrorCode );
/*
** ControlNet service				(function / message)
*/
EXTFUNC NaStatusType	NAC_GetModerator		( NA_CnGetModeratorType *pNaCnGetMod ); 			/* NSID_NAC_GET_MODERATOR		*/
EXTFUNC NaStatusType	NAC_TxAvailSts			( NA_CnTxAvailStsType *pNaCnTxAvailSts );			/* NSID_NAC_TX_AVAIL_STS		*/
/*
** TNS service						(function / message)
*/
#ifdef	TN_USE_QUERY
EXTFUNC NaStatusType	NAT_IoiGetByName		( NA_TnIoiGetByNameType *pNaTnIoiGetByName );		/* NSID_NAT_IOI_GET_BY_NAME 	*/
EXTFUNC NaStatusType	NAT_IoiGetByNameEx		( NA_TnIoiGetByNameExType *pNaTnIoiGetByNameEx );	/* NSID_NAT_IOI_GET_BY_NAME_EX	*/
EXTFUNC NaStatusType	NAT_NameGetByTnIns		( NA_TnNameGetByTnInsType *pNaNameGetByTnIns ); 	/* NSID_NAT_NAME_GET_BY_TNINS	*/
#endif
#ifdef	TN_USE_ACCESS_RIGHT
EXTFUNC NaStatusType	NAT_HandleRelease		( NA_TnHandleReleaseType *pNaTnHandleRelease ); 	/* NSID_NAT_HANDLE_RELEASE		*/
#endif
/*
** Diagnostic service				(function / message)
*/
EXTFUNC NaStatusType	NAD_CipAbortPackets 	( NA_DgAbortPacketsType *pNaDgAbortPackets );		/* NSID_NAD_CIP_ABORT_PACKETS	*/
EXTFUNC NaStatusType	NAD_IpAbortPackets		( NA_DgAbortPacketsType *pNaDgAbortPackets );		/* NSID_NAD_IP_ABORT_PACKETS	*/
EXTFUNC NaStatusType	NAD_GetPerformance		( NA_DgGetPerformanceType *pNaDgGetPerformance );	/* NSID_NAD_GET_PERFORMANCE 	*/
/*									(function only) 		*/
EXTFUNC NaStatusType	NAD_GetHeapBlocks		( NA_DgGetHeapBlocksType *pNaDgGetHeapBlocks );
/*
** Device information service		(function / message)
*/
EXTFUNC NaStatusType	NAI_GetIdentity			( NA_DiGetIdentityType *pNaDiGetIdentity );   		/* NSID_NAI_GET_IDENTITY   		*/

/*
** Assembly Service 				(function / message)
*/
EXTFUNC NaStatusType	NAA_GetAssemblyTable	( NA_AssemDataType *pNaAssemData ); 				/* NSID_NAA_GET_ASSEMBLY_TABLE	*/

#ifdef __cplusplus
};
#endif


#endif

