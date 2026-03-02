// (c) Copyright OMRON Corporation 1999
// All Rights Reserved

#include "FgwLog_LibMgr.h"

//--------------------------------
// Generic lib Error Log Messages
//--------------------------------
tFgwLogMessageForm gLogForms_LibMgr[] = 
{
	{ eLogStart, "OMRON FinsGateway LibMgr start to running-%s %s (Build %d),%s,%s" },
	{ eLogTerminate, "OMRON FinsGateway LibMgr stop to running" },
	{ eLogSignalReceived, "signal received (signo=%d)" },
	{ eLogAttachName, "Unable to attach name %s: %s" },
	{ eLogSetPflag, "Error on qnx_pflags(): %s" },
	{ eLogShmOpenAttach, "shm_open error:%d,%s" },
	{ eLogShmOpenCreate, "shm_open error:%d,%s" },
	{ eLogLtruc, "ltrunc error:%d,%s" },
	{ eLogMmap, "mmap error:%d,%s" },
	{ eLogImagePath, "invalid image path of Service %s" },
	{ eLogChdir, "invalid initial path of Service %s" },
	{ eLogSpawn, "spawn error: %d, %s" },
	{ eLogMapFins, "mmap for FinsMsg error:%d,%s" },
	{ eLogMapEm, "mmap for EventMemory error:%d,%s" },
	{ eLogMqopen, "mq_open failed: %d, %s" },
	{ eLogMqsend, "mq_send failed: %d, %s" },
	{ eLogShmemMax, "Shmem MaxCount is %d" },
	{ eLogShmemMngAllocFailure, "ShmemMng structures allocation failure" },
	{ eLogOpenEvent, "Event open failure" },
	{ eLogEmOpen, "EM(%s) open failure." },
	{ eLogPortDevOpen, "IO port(%s) open failure." },
	{ eLogCs1Open, "Innerbus dev(%s) open failure." },
	{ eLogPortCheckInterval, "Illegal port check interval %d." },
	{ eLogSameAddr, "Write addresses is same. Rumode:%d Batt:%d PushSW:%d" },
	{ eLogBattUpdate, "Battery info. update failure." },
	{ eLogPushSwUpdate, "PushSW info. update failure." },
	{ eLogCpuInfo, "iocntl failure." },
	{ eLogRunModeUpdate, "RunMode info. update failure." },
	{ eLogIllegalLedArg, "Illegal LED arg." },
	{ eLogIllegalLedModeArg, "Illegal LED update mode.mode:%s" },
	{ eLogIllegalLedAddrArg, "Illegal LED update Adrr.Addr:%s" },
	{ eLogIllegalLedCntlArg, "Illegal LED update control.control:%s" },
	{ eLogIllegalPermit, "Not permit." },
	{ eLogDlOpen,	"dlopen failed.libray path:%s %s" },
	{ eLogDlsym,	"dlsym failed.libray path:%s %s" },
	{ eLogDlInit,	"PlugIn initial failed.(name:%s)" },
	{ eLogIllegalService, "Unknown service. eventId:%d" },
	{ cFGWLOG_MSGTERMINATE, NULL },
};
