/*
 *	(c) Copyright OMRON Corporation 2007
 *	All Rights Reserved
 */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <FgwShmem.h>
#include <FgwSyncObj.h>

#define cNetworkPathSizeMax 512
#define cDataSizeMax 512


typedef struct
{
	time_t 	time;
	char 	tag[32];
	WORD 	line;
	DWORD	messageID;
	int		networkPathSize;
	BYTE	networkPath[cNetworkPathSizeMax];
	WORD 	dataSize;
	BYTE 	data[cDataSizeMax];
} tCIPMsgLogRec, *pCIPMsgLogRec;

#define cCIPMsgLog_MaxRecs 100
#define cCIPMsgLog_MaxCaptureTarget 16

typedef struct
{
	DWORD 		  numRecs;
	DWORD 		  maxRecs;
	BOOL 		  filterTarget;
	WORD		  filteredNum;
	BYTE 		  captureTargetPath[cCIPMsgLog_MaxCaptureTarget][cNetworkPathSizeMax];
	int			  captureTargetPathSize[cCIPMsgLog_MaxCaptureTarget];
	tCIPMsgLogRec recs[cCIPMsgLog_MaxRecs];
} tCIPMsgLogMem,*pCIPMsgLogMem;

#ifdef __cplusplus
extern "C" {
#endif

HANDLE 	CIPMsgLog_new();
void 	CIPMsgLog_delete();
BOOL 	CIPMsgLog_get( int requireRecs,	BOOL bDetail );
BOOL 	CIPMsgLog_put(
	char* 	tag,
	WORD 	line,
	DWORD	messageID,
	BYTE*	networkPath,
	int		networkPathSize,
	BYTE* 	data,
	WORD 	dataLen
);
void 	CIPMsgLog_printLog();
void 	CIPMsgLog_setFilter( BOOL enable );
void 	CIPMsgLog_addFilter( BYTE* networkPath, int networkPathSize );
void 	CIPMsgLog_clearLog();

#ifdef __cplusplus
}
#endif
