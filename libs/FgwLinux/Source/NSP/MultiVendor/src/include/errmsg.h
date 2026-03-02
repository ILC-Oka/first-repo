/*-----------------------------------------------------
 * (c) Copyright OMRON Corporation 1999
 *		All Rights Reserved
 *-----------------------------------------------------*/
#ifndef __ERRMSG_H__
#define __ERRMSG_H__

#include <FgwLog.h>

enum{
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
	eLogEnd
};

extern tFgwLogMessageForm gLogForms[];

#endif	/* __ERRMSG_H__ */

