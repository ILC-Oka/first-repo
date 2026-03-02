// (c) Copyright OMRON Corporation 1999
// All Rights Reserved
#ifndef _FgwLog_LigMgr_h
#define _FgwLog_LigMgr_h

#include <Fgw/FgwLog.h>

#ifdef __cplusplus
extern "C" {
#endif
//--------------------------------
// Error Log
//--------------------------------
enum
{
	eLogStart, 
	eLogTerminate,
	eLogSignalReceived,
	eLogAttachName,
	eLogSetPflag,
	eLogShmOpenAttach,
	eLogShmOpenCreate,
	eLogLtruc,
	eLogMmap,
	eLogImagePath,
	eLogSpawn,
	eLogMapFins,
	eLogMapEm,
	eLogMqopen,
	eLogMqsend,
	eLogShmemMax,
	eLogShmemMngAllocFailure,
	eLogChdir,
	eLogEnd,
	eLogOpenEvent,
	eLogEmOpen,
	eLogPortDevOpen,
	eLogCs1Open,
	eLogPortCheckInterval,
	eLogSameAddr,
	eLogBattUpdate,
	eLogPushSwUpdate,
	eLogCpuInfo,
	eLogRunModeUpdate,
	eLogIllegalLedArg,
	eLogIllegalLedModeArg,
	eLogIllegalLedAddrArg,
	eLogIllegalLedCntlArg,
	eLogIllegalPermit,
	eLogDlOpen,
	eLogDlsym,
	eLogDlInit,
	eLogIllegalService,
};

extern tFgwLogMessageForm gLogForms_LibMgr[];

#ifdef __cplusplus
};
#endif
#endif //_FgwLog_LigMgr_h
