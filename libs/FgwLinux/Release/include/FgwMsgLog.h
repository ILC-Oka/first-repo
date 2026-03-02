/*
 * (c) Copyright OMRON Corporation 2000
 * All Rights Reserved
 */
#ifndef _FgwMsgLog_h_
#define _FgwMsgLog_h_

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <Fgw/FgwShmem.h>
#include <Fgw/finsgw.h>
#include <Fgw/FgwSyncObj.h>

typedef struct
{
//	time_t time;
	struct timespec time;
//	char tag[5];
//	WORD line;
	WORD dataSize;
	BYTE tag;
	UNITID unitId;
	FINSHEAD head;
	BYTE data[cFgwMsgLog_DataSizeMax];
} tFgwMsgLogRec, *pFgwMsgLogRec;

typedef struct
{
	WORD numRecs;
	WORD maxRecs;
	BOOL filterUnit;
	int captureUnits[cFgwMsgLog_MaxCaptureUnit];
	tFgwMsgLogRec recs[cFgwMsgLog_MaxRecs];
} tFgwMsgLogMem,*pFgwMsgLogMem;

#ifdef __cplusplus
extern "C" {
#endif

HANDLE FgwMsgLog_new();
void FgwMsgLog_delete();
BOOL FgwMsgLog_get(
	int requireRecs,
	BOOL bDetail
	);
BOOL FgwMsgLog_put(
	char* tag,
	WORD line,
	UNITID unitId,
	FINSHEAD* head,
	BYTE* data,
	WORD dataLen
	);
void FgwMsgLog_printLog(
	);
void FgwMsgLog_setFilter(
	BOOL enable
	);
void FgwMsgLog_addCaptureUnit(
	UNITID unitId
	);
void FgwMsgLog_clearCaptureUnits(
	);
void FgwMsgLog_clear(
	);

#ifdef __cplusplus
}
#endif
#endif //_FgwMsgLog_h_
