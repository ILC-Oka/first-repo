/*-----------------------------------------------------
 * (c) Copyright OMRON Corporation 1999
 *		All Rights Reserved
 *-----------------------------------------------------*/
#ifndef __ERRMSG_H__
#define __ERRMSG_H__

#include <FgwLog.h>

enum {
	ErrArgment,
	ErrUnitID,
	ErrNodeID,
	ErrFinsNew,
	ErrConnectRut,
	ErrConnectSend,
	ErrDisConnectRut,
	ErrDisConnectSend,
	ErrSetComParam,
	ErrSetComParamSend,
	ErrFinsNet,
	ErrSetPriority,
	ErrNotExistUnit,
	ErrNotExistRUTName,
	ErrNotExistRUTAddr,	//NB_V1
	ErrLogFgwShmem_new,
	WarnMallocConvertTable,
	WarnNotExistSectionNetworkTable,
	WarnNotExistDataNetworkTable,
	WarnFileOpenConvertTable,
	WarnFileReadConvertTable,
	WarnFileOpenNetworkTable,
	WarnComParameter,
	WarnNetTblPath,
	WarnDataPath,
	WarnNetID,
	WarnTimeOut,
	WarnRetryCount,
	WarnRetryOver,
	WarnRecvSignal,
	WarnFinsNode,
	WarnGokiNo,
	WarnProtocolType,
	WarnNotExistPLC,
	WarnNodeDuplicate,
	WarnAppNotifyCode,
	WarnDispID,
	WarnResponseFinsSend,
	WarnDelimitorSend,
	WarnCommandSend,
	WarnAbortCommandSend,
	InfoStartReceiver,
	InfoConnectRut,
	InfoSetComParam,
	InfoDisconnectRut,
	InfoRecvFins,
	InfoSendFins,
	InfoRecvSerial,
	InfoSendSerial,
	InfoConvFinsToSerial,
	InfoStopReceiver,
	InfoAppNotify,
	InfoAppNotifyConnected,
	InfoAppNotifyDisconnected,
	InfoAppNotifyLinestat,
	InfoAppNotifyNTLKError,
	eLogEnd
};

extern tFgwLogMessageForm gLogForms[];

#ifdef __FGW_LOG_REPORT__
	#define		Repo0(a,b)		FgwLog_report(ld->hLog,a,b,gLogForms,NULL,0,ld->cUnitProcName)
	#define		Repo1(a,b,c)	FgwLog_report(ld->hLog,a,b,gLogForms,NULL,0,ld->cUnitProcName, c)
	#define		Repo2(a,b,c,d)	FgwLog_report(ld->hLog,a,b,gLogForms,NULL,0,ld->cUnitProcName, c, d)
#else
	#define		Repo0(a,b)		
	#define		Repo1(a,b,c)		
	#define		Repo2(a,b,c,d)	
#endif

//#define DBG_LOG
#if defined(DBG_LOG)
	#define	DBG_LOGP(a)		printf a
#else
	#define	DBG_LOGP(a)
#endif

#endif							/* __ERRMSG_H__ */
