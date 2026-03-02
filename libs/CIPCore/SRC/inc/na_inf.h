/****************************************************************************
** (C)	Copyright OMRON Corporation 2001 : All Rights Reserved
*****************************************************************************
*/
/****************************************************************************
** Description
** -----------
** Private definitions for the CIP Interface Services Module.
*****************************************************************************
*/
#ifndef NA_INF_H
#define NA_INF_H
#include <um.h> 		/* UCMM interfaces (for rx packet pre-routing)	*/
#include <mr.h> 		/* Message router component public interfaces	   */
#include <cm.h> 		/* Connection manager public interfaces 		   */
#include <nv.h> 		/* Non-Volatile object public interfaces		   */

#include "na.h" 		/* CIP application public interface 			   */
#include "tn.h"
#include "sy.h"
#include "en.h"

/****************************************************************************
** Typedefs
*****************************************************************************
*/

/*---------------------------------------------------------------------------
** NA_pFuncCommandType
**---------------------------------------------------------------------------
*/
typedef void (*NA_pFuncCommandType)( NA_MessageType* );
typedef void (*NA_pFuncCommandType2)( CIPAppCell* cell);

/*---------------------------------------------------------------------------
** na_RegAppServiceType
**---------------------------------------------------------------------------
*/
typedef  struct  na_RegAppServiceType
{
	UINT16				iDtskid;
	UINT16				iDmbxid;
	UINT16				iSrvcode;
	pFuncNaClientType	pFunc;
	UINT16				iRespsts;
 	UINT32				lApplicationId;
 	NaComBufType*		pSaveComBuf;
} na_RegAppServiceType;

/*---------------------------------------------------------------------------
** na_RespCodeIndexType
**---------------------------------------------------------------------------
*/
typedef  struct  na_RespCodeIndexType
{
	UINT16		iSrvcode;
	AppSidType	nSid;
} na_RespCodeIndexType;

/*---------------------------------------------------------------------------
** na_upsTrrblType
**---------------------------------------------------------------------------
*/
typedef union na_upsTrrblType
{
	GS_TrrblType					*Generic;
	NA_StartCompTrrblType			*pStartCompTrrbl;
	UM_ClientTrrblType				*UmClient;
	MR_RegistrationTrrblType		*Register;
	CD_PacketTrrblType				*Packet;
	CD_OnlineTrrblType				*Online;
	NV_ReqTrrblType 				*NvMsg;
	CM_C1AllowTrrblType 			*C1Allow;
#ifdef	TN_USE_SERVICE
	TN_HandleRelTrrblType			*HandleRel;
#endif
#ifdef	SY_USE_SERVICE
	SY_CloseTrrblType				*SyClose;
#endif
#ifdef CD_EN_OBJECTS
	EN_ClearTrrblType				*EnMsg;
#endif
	CM_OriginateTrrblType			*ConnOriginate;
	CM_AppOpenCloseTrrblType		*AppOpen;
	CD_GetNodeListReqTrrblType		*GetEIPNodeList;
}
na_upsTrrblType;

/*----------------------------------------------------------------------------
** FuncPanicType
**----------------------------------------------------------------------------
*/
typedef void (*FuncPanicType)( UINT32, UINT32, UINT32, UINT32, UINT32 );
/*
** System service					(function only)
*/
EXTFUNC NaStatusType	NAS_CreateResource( WDTFunction pFuncWdt );
EXTFUNC NaStatusType	NAS_RegAppService( AppSidType nSid, UINT16 iDtskid, UINT16 iDmbxid, UINT16 iSrvcode, pFuncNaClientType pFunc );
EXTFUNC NaStatusType	NAS_Init( FuncPanicType pFuncPanic );
EXTFUNC NaStatusType	NAS_Start( void );
EXTFUNC NaStatusType	NAS_Stop( void );
EXTFUNC NaStatusType	NAS_TimerTick( void );
EXTFUNC NaStatusType	NAS_TimerTickISR( void );
EXTFUNC NaStatusType	NAS_GetNumConnections(UINT16 *piConnect, UINT16 *piUnconnect );

/*
** Refresh buffer services			(function only)
*/
EXTFUNC NaStatusType	NAR_RxGetBf( UINT32 lTid, UINT8 **pbRxData );
EXTFUNC NaStatusType	NAR_RxReleaseBf( UINT32 lTid );
EXTFUNC NaStatusType	NAR_TxGetBf( UINT32 lTid, UINT8 **pbTxData );
EXTFUNC NaStatusType	NAR_TxReleaseBf( UINT32 lTid );
EXTFUNC NaStatusType	NAR_TxGetCurrentBf		( UINT32 lTid, UINT8 **pbTxCurrentData );

/*---------------------------------------------------------------------------
** na_DataType
**---------------------------------------------------------------------------
*/
typedef struct na_DataType
{
	UINT16			iStartComp;
	UINT16			iStartCompWaitBit;
	FuncPanicType	pFuncPanic;
	NA_MessageType	*pClearParamMsg;
	NV_ReqTrrblType	*pClearParamTrrbl;
} na_DataType;


/****************************************************************************
**
** Services
**
*****************************************************************************
*/
void na_ResponseSend( NA_MessageType* pna_msg, NaStatusType eNaStatus, na_RespDataSendReqType* pSendData, UINT16 SendDataBlockNum, DWORD eventID_Type );
BOOL8 na_MessageSendtoApp( NA_MessageType* pna_msg, NaStatusType eNaStatus, na_RespDataSendReqType* pSendData, UINT16 SendDataBlockNum, DWORD eventID_Type );
void na_buildResponseMessage( NA_MessageType* message, NaStatusType eNaStatus );

#endif

