/*-----------------------------------------------------
 * (c) Copyright OMRON Corporation 1999
 *		All Rights Reserved
 *-----------------------------------------------------*/
#ifndef __ERRMSG_H__
#define __ERRMSG_H__

#include <FgwLog.h>

#if defined(DEBUG_HLK)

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
	WarnDelimiterSend,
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
	InfoSendDelimiter,
	InfoConvFinsToSerial,
	InfoStopReceiver,
	InfoAppNotify,
	InfoAppNotifyConnected,
	InfoAppNotifyDisconnected,
	InfoAppNotifyLinestat,
	InfoModeToMonitor,
	eLogEnd
};

  static tFgwLogMessageForm gLogForms[] =
  {
	{ ErrArgment,						"[%s] Error   : Argument mismatch.(argc = %d, argv[0] = %s)" },
	{ ErrUnitID,						"[%s] Error   : my UnitID (%d)" },
	{ ErrNodeID,						"[%s] Error   : my NodeID (%d)" },
	{ ErrFinsNew,						"[%s] Error   : Fins_new failed.(%s)" },
	{ ErrConnectRut,					"[%s] Error   : It didn't connect with RUT."},
	{ ErrConnectSend,					"[%s] Error   : It failed to the transmission of connect (to Rut)."},
	{ ErrDisConnectRut,					"[%s] Error   : It didn't disconnect with RUT."},
	{ ErrDisConnectSend,				"[%s] Error   : It failed to the transmission of disconnect (to Rut)."},
	{ ErrSetComParam,					"[%s] Error   : A communication condition wasn't set up."},
	{ ErrSetComParamSend,				"[%s] Error   : It failed to the transmission of setcomparam (to Rut)."},
	{ ErrFinsNet,						"[%s] Error   : Fins_changeNetworkProvider failed." },
	{ ErrSetPriority,					"[%s] Error   : Fgw_setPriority failed." },
	{ ErrNotExistUnit,					"[%s] Error   : Not exist unit." },
	{ ErrNotExistRUTName,				"[%s] Error   : Not exist RemoteUART.(Name:%s)" },
	{ ErrLogFgwShmem_new,				"[%s] Error   : FgwShmem_new faild." },
	{ WarnMallocConvertTable,			"[%s] Warning : No RAM available(malloc ConvertTable)." },
	{ WarnNotExistSectionNetworkTable,	"[%s] Warning : Section isn't registered to Network Table" },
	{ WarnNotExistDataNetworkTable,		"[%s] Warning : The node isn't registered to Network Table" },
	{ WarnFileOpenConvertTable,			"[%s] Warning : convert table don't exist, or don't open." },
	{ WarnFileReadConvertTable,			"[%s] Warning : convert table can't read. (section num)" },
	{ WarnFileOpenNetworkTable,			"[%s] Warning : NetTable don't exist, or don't open." },
	{ WarnComParameter,					"[%s] Warning : The COM parameter is wrong.(%s)" },
	{ WarnNetTblPath,					"[%s] Warning : Not found NetTblPath section." },
	{ WarnDataPath,						"[%s] Warning : Not found DataPath section." },
	{ WarnNetID,						"[%s] Warning : my NetID.(%d)" },
	{ WarnTimeOut,						"[%s] Warning : Timeout value (%s)" },
	{ WarnRetryCount,					"[%s] Warning : Retry count (%s)" },
	{ WarnRetryOver,					"[%s] Warning : Retry count over. (%d)" },
	{ WarnRecvSignal,					"[%s] Warning : receive signal" },
	{ WarnFinsNode,						"[%s] Warning : to FinsNode address(line:%d)" },
	{ WarnGokiNo,						"[%s] Warning : Node number didn't convert to numeric(line:%d)" },
	{ WarnProtocolType,					"[%s] Warning : Protocol type isn't defined.(line:%d)" },
	{ WarnNotExistPLC,					"[%s] Warning : PLC type isn't defined.(line:%d)" },
	{ WarnNodeDuplicate,				"[%s] Warning : FinsNode address already used.(NodeID = %d)" },
	{ WarnAppNotifyCode,				"[%s] Warning : It didn't understand notify code.(AppNotify Code = 0x%X)" },
	{ WarnDispID,						"[%s] Warning : It didn't understand dispID.(DispID = 0x%X)" },
	{ WarnResponseFinsSend,				"[%s] Warning : It failed to the transmission of fins response (to App)."},
	{ WarnDelimiterSend,				"[%s] Warning : It failed to the transmission of Delimiter (to Rut)."},
	{ WarnCommandSend,					"[%s] Warning : It failed to the transmission of command (to Rut)."},
	{ WarnAbortCommandSend,				"[%s] Warning : It failed to the transmission of Abort command (to Rut)."},
	{ InfoStartReceiver,				"[%s] Info    : start to running." },
	{ InfoConnectRut,					"[%s] Info    : It connected with RUT."},
	{ InfoSetComParam,					"[%s] Info    : A communication condition was set up."},
	{ InfoDisconnectRut,				"[%s] Info    : It disconnected with RUT."},
	{ InfoRecvFins,						"[%s] Info    : FINS message was received."},
	{ InfoSendFins,						"[%s] Info    : FINS message was transmitted."},
	{ InfoRecvSerial,					"[%s] Info    : Serial message was received."},
	{ InfoSendSerial,					"[%s] Info    : Serial message was transmitted."},
	{ InfoSendDelimiter,				"[%s] Info    : Serial Deliiter was transmitted."},
	{ InfoConvFinsToSerial,				"[%s] Info    : FINS message was transformed into serial message."},
	{ InfoStopReceiver,					"[%s] Info    : stop to running." },
	{ InfoAppNotify,					"[%s] Info    : AppNotify message was received." },
	{ InfoAppNotifyConnected,			"[%s] Info    : AppNotify(Connected) message was received." },
	{ InfoAppNotifyDisconnected,		"[%s] Info    : AppNotify(Disconnected) message was received." },
	{ InfoAppNotifyLinestat,			"[%s] Info    : AppNotify(Linestat) message was received.(Param2 = 0x%X)" },
	{ InfoModeToMonitor,				"[%s] Info    : Change PLC modo from RUN to MON." },
	{ eLogEnd, NULL }
  };


 #define _FgwLogRepo( tp,nm )			FgwLog_report( ld->hLog, tp, nm, gLogForms, NULL, 0 )
 #define _FgwLogRepo1(tp,nm,a )			FgwLog_report( ld->hLog, tp, nm, gLogForms, NULL, 0, a )
 #define _FgwLogRepo2(tp,nm,a,b )		FgwLog_report( ld->hLog, tp, nm, gLogForms, NULL, 0, a,b )
 #define _FgwLogRepo3(tp,nm,a,b,c )		FgwLog_report( ld->hLog, tp, nm, gLogForms, NULL, 0, a, b, c )
 #define _FgwLogRepo4(tp,nm,a,b,c,d )	FgwLog_report( ld->hLog, tp, nm, gLogForms, NULL, 0, a, b, c, d )

 #define DBG_PRINT(a)					printf(a)
 #define DBG_PRINT1(a)					printf(a)
 #define DBG_PRINT2(a,b)				printf(a,b)
 #define DBG_PRINT3(a,b,c)				printf(a,b,c)
 #define DBG_PRINT4(a,b,c,d)			printf(a,b,c,d)
 #define DBG_PRINT5(a,b,c,d,e)			printf(a,b,c,d,e)
 #define DBG_PRINT6(a,b,c,d,e,f)		printf(a,b,c,d,e,f)
 #define DBG_PRINT7(a,b,c,d,e,f,g)		printf(a,b,c,d,e,f,g)
#else
 #define _FgwLogRepo( tp,nm )
 #define _FgwLogRepo1(tp,nm,a )
 #define _FgwLogRepo2(tp,nm,a,b )
 #define _FgwLogRepo3(tp,nm,a,b,c )
 #define _FgwLogRepo4(tp,nm,a,b,c,d )

 #define DBG_PRINT(a)
 #define DBG_PRINT1(a)
 #define DBG_PRINT2(a,b)
 #define DBG_PRINT3(a,b,c)
 #define DBG_PRINT4(a,b,c,d)
 #define DBG_PRINT5(a,b,c,d,e)
 #define DBG_PRINT6(a,b,c,d,e,f)
 #define DBG_PRINT7(a,b,c,d,e,f,g)
#endif

#if defined(DEBUG_DUMP)
	#define DUMP_FINSMSG(msg,head,cmd,size)	{\
		printf( msg "\n");\
		printf("---<header>---\n");\
		DumpDataPrint2(stdout, head, sizeof(FINSHEAD) );\
		printf("---<message>---\n");\
		DumpDataPrint2(stdout, cmd, size);\
	}
#else
	#define DUMP_FINSMSG( msg, head, cmd, size )
#endif

#endif	/* __ERRMSG_H__ */

