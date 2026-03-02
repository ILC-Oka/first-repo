/****************************************************************************
**
** File Name
** ---------
**
** NA.H
**
*****************************************************************************
**
** Description
** -----------
**
** CIP core public interface definitions.
**
*****************************************************************************
*/
/****************************************************************************
**
** (C)	Copyright OMRON Corporation 2001 : All Rights Reserved
**
*****************************************************************************
*/
#ifndef NA_H
#define NA_H

#include "na_api.h"		/* CIP core public interface						*/
#include "na_srv.h"

/****************************************************************************
**
** Constants
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
**
** Initial wait bit.
**
**---------------------------------------------------------------------------
*/
#define NA_IWAIT_BIT_ID		0x0001
#define NA_IWAIT_BIT_KP		0x0002
#define NA_IWAIT_BIT_CC		0x0004
#define NA_IWAIT_BIT_SY		0x0008
#define NA_IWAIT_BIT_TN		0x0010
#define NA_IWAIT_BIT_PC		0x0020

#define NA_RECVCELLTIM_INFINITE 0xFFFFFFFF

/*---------------------------------------------------------------------------
**
** NA_RespWaitType
**
**---------------------------------------------------------------------------
*/
typedef enum NA_RespWaitType
{
	NA_RWAIT_NON,
	NA_RWAIT_EVENT,
	NA_RWAIT_CALLBACK
}
NA_RespWaitType;

/****************************************************************************
**
** Typedefs
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
**
** NA_StartCompTrrblType
**
**---------------------------------------------------------------------------
*/
typedef struct NA_StartCompTrrblType
{
   	GS_TRRBL_HEADER;				 /* The standard tribble header 		*/
	UINT16	iFlag;
}
NA_StartCompTrrblType;

typedef struct
{
	UINT8	bMajor;
	UINT8	bMinor;
}NA_VersionType;

/****************************************************************************
** Globals
*****************************************************************************
*/
extern	GS_MsgQueueType	gSrvObjectTaskQueue;
extern	WDTFunction 	NA_pFuncWdt;

/****************************************************************************
** Services
*****************************************************************************
*/
EXTFUNC	void			NA_Init							( AB_ParamType nParam );
EXTFUNC	TASKRETURN		NA_SrvObjectTask				( TASKPARAM );
EXTFUNC	TASKRETURN		NA_Task							( TASKPARAM );
EXTFUNC	TASKRETURN		NA_ApiTask						( TASKPARAM );
EXTFUNC	NaStatusType	NA_AppServerWait( AppSidType AppSid, NaComBufType *pNaComBuf, NA_RespWaitType eWaitType );
EXTFUNC	void			NA_DvResetNonWait				( DV_ResetRequestType *pDvResetRequest );
EXTFUNC	StatusType		NA_DvResetCheckWait				( DV_ResetRequestType *pDvResetRequest );
EXTFUNC	BOOL8			NA_DvConfigCheckWait			( UINT8 bParam );
EXTFUNC	StatusType		NA_MeOpenWait					( ME_OpenRequestType *pOpenReq );
EXTFUNC	StatusType		NA_MeOpenCompleteWait			( ME_OpenCompleteType *pCompleteReq );
EXTFUNC	StatusType		NA_MeCloseWait					( ME_CloseRequestType *pCloseReq );
EXTFUNC	StatusType		NA_MeDataAccessWait				( ME_DataAccessRequestType *pDataAccessReq );
EXTFUNC	BOOL8			NA_MeSyncNutCallBack( AppCallbackFunction pFunc );
EXTFUNC	StatusType		NA_MsWriteDataWait				( MS_ReadWriteType *pMsReadWriteType );
EXTFUNC	StatusType		NA_MsAbortWait					( MS_AreaType *pMsArea );
EXTFUNC	StatusType		NA_MsReadDataWait				( MS_ReadWriteType *pMsReadWriteType );
EXTFUNC	StatusType		NA_MsClearParamWait				( MS_AreaType *pMsArea );
EXTFUNC	StatusType		NA_MsSumCheckWait				( MS_SumCheckType *pMsSumCheck );
EXTFUNC	StatusType		NA_MsOpenWait					( MS_AreaType *pMsArea );
EXTFUNC	StatusType		NA_MsOpenWithRangeWait			( MS_StartWithRangeType *pStartWithRange );
EXTFUNC	StatusType		NA_MsCloseWait					( MS_AreaType *pMsArea );
EXTFUNC	UINT16			NA_DevStsGet					( void );
EXTFUNC	BOOL8			NA_DevRevisionGet				( UINT16 iGetRevNum, DV_RevisionRequestType *pDvRevisionRequest );
EXTFUNC	void			NA_NvParamExistIndiNonWait		( NvParamIdType nArea, BOOL8 fExist );
EXTFUNC	void			NA_NvStorageStsIndiNonWait		( NvParamIdType nArea, NvMemErrCodeType nNvErrCode, UINT16 iStErrCode );
EXTFUNC	void			NA_NvUpdateIndiNonWait			( NvParamIdType nArea );
EXTFUNC	void			NA_NvAccessStsIndiNonWait		( NvParamIdType nArea, NvAccessCodeType nStsCode );
EXTFUNC	void			NA_NvParamErrorIndiNonWait		( NvParamIdType nArea );
EXTFUNC	void			NA_CmStartScanIndiNonWait		( UINT32 lTid, UINT8 bType );
EXTFUNC	void			NA_CmStopScanIndiNonWait		( UINT32 lTid, UINT8 bType );
EXTFUNC	void			NA_CmOrgErrOpenIndiNonWait		( UINT16 iErrCode, UINT16 iInstanceId, UINT8 bPort, UINT8 bMac );
EXTFUNC	void			NA_CmOrgTmoOpenIndiNonWait		( UINT16 iErrCode, UINT16 iInstanceId, UINT8 bPort, UINT8 bMac );
EXTFUNC	void			NA_CmOrgRegistConTblIndiNonWait	( ST_CmOrgRegistConTblType *pOrgRegistConTbl );
EXTFUNC	void			NA_CmOrgOpenIndiNonWait			( UINT32 lTid, UINT16 iProduceCid, UINT16 iConsumeCid, UINT16 iInstanceId, UINT8 bPort, UINT8 bMac );
EXTFUNC	void			NA_CmOrgCloseIndiNonWait		( UINT32 lTid, UINT16 iInstanceId, UINT8 bPort, UINT8 bMac );
EXTFUNC	void			NA_CmOrgTimeoutIndiNonWait		( UINT32 lTid, UINT16 iInstanceId, UINT8 bPort, UINT8 bMac );
EXTFUNC	void			NA_CmTrgOpenIndiNonWait			( UINT32 lTid, UINT16 iProduceCid, UINT16 iConsumeCid, UINT8 bPort, UINT8 bMac );
EXTFUNC	void			NA_CmTrgCloseIndiNonWait		( UINT32 lTid, UINT8 bPort, UINT8 bMac );
EXTFUNC	void			NA_CmTrgTimeoutIndiNonWait		( UINT32 lTid, UINT8 bPort, UINT8 bMac );
#ifdef	NA_USE_C3_INDICATE
EXTFUNC	void			NA_CmGenOpenIndiNonWait			( UINT32 lTid, UINT32 lAid, UINT8 bType, UINT8 bClass, UINT8 bPart1, UINT32 lMac1, UINT8 bPart2, UINT32 lMac2 );
EXTFUNC	void			NA_CmGenCloseIndiNonWait		( UINT32 lTid );
EXTFUNC	void			NA_CmGenTimeoutIndiNonWait		( UINT32 lTid );
EXTFUNC	void			NA_CmGenRegistConTblIndiNonWait	( ST_CmGenRegistConTblType *pGenRegistConTbl );
#endif
EXTFUNC	void			NA_PtOnlineIndiNonWait			( UINT8 bPortNum );
EXTFUNC	void			NA_PtOfflineIndiNonWait			( UINT8 bPortNum );
EXTFUNC	void			NA_PtDuplicateMacIdIndiNonWait	( UINT8 bPortNum, UINT8 bMacId );
EXTFUNC	void			NA_PtConfigErrIndiNonWait		( UINT8 bPortNum, UINT16 iErrCode );
EXTFUNC	void			NA_PtControllerFaultIndiNonWait	( UINT8 bPortNum, PtContFaultIdType nFaultCode );
EXTFUNC	void			NA_PtKeeperStsIndiNonWait		( ST_PtKeeperStsType *pStPtKeeperSts );
#ifdef	TN_USE_ACCESS_RIGHT
EXTFUNC	StatusType		NA_UmHandleCheck				( UM_HandleCheckType *pUmHandleCheck );
EXTFUNC	void			NA_UmIdIndicate					( UM_IdIndicateType *pUmIdIndicate );
EXTFUNC	StatusType		NA_UmAccessCheck				( void );
EXTFUNC	void			NA_UmAccessLockIndicate			( void );
EXTFUNC	void			NA_UmAccessReleaseIndicate		( void );
EXTFUNC	void			NA_UmNvLockIndicate				( void );
EXTFUNC	void			NA_UmNvReleaseIndicate			( void );
#endif
EXTFUNC	BOOL8			NA_ServiceRegistCheck( AppSidType AppSid );
EXTFUNC	void			NA_Panic						( UINT32 lModuleCode, UINT32 lErrCode );
#endif
