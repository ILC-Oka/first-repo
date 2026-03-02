/*-------------------------------------------------------
 * (c) Copyright OMRON Corporation 2000
 * All Rights Reserved
 *-------------------------------------------------------*/
#include <string.h>
#include <errno.h>
#include <Fgw/FgwMsgLog.h>

pFgwShmemHandle ghMem;
pFgwMsgLogMem ghLog;

#ifdef cFgwPlatform_OS9
static void _initializeFgwMsgLog(
	void *baseAddr,
	BOOL *isCreate
	)
{
	*isCreate = TRUE;
}
#endif //cFgwPlatform_OS9
/*----------------------------------------------------------
 * Create log records
 *----------------------------------------------------------*/
HANDLE FgwMsgLog_new()
{
	//BOOL isCreate = FALSE;
	BOOL isCreate;

	if ( ghLog != NULL )
		return ghLog;

	ghMem = FgwShmem_new(
		"FgwMsgLog",
		sizeof(tFgwMsgLogMem),
		eFgwSyncObj_Type_monitor,
		//_initializeFgwMsgLog,
		&isCreate
		);
	if ( ghMem == NULL )
	{
		return NULL;
	}
	ghLog = (pFgwMsgLogMem)ghMem->baseAddr->data;

	if ( isCreate == TRUE )
	{
		/*-------------------*/
		/*Lock the memory*/
		/*-------------------*/
		if ( FgwShmem_lock(ghMem) == -1 )
		{
			printf("lock failed: errrno %d, %s\n", errno, strerror(errno));
		}

		{
			size_t index;

			ghLog->maxRecs = cFgwMsgLog_MaxRecs;
			ghLog->numRecs = 0;
			ghLog->filterUnit = TRUE;
			for ( index = 0; index < cFgwMsgLog_MaxCaptureUnit; index++)
			{
				ghLog->captureUnits[index] = -1;
			}
		}

		/*-------------------*/
		/*Unlock the memory*/
		/*-------------------*/
		if ( FgwShmem_unlock(ghMem) == -1 )
		{
			printf("unlock failed: errrno %d, %s\n", errno, strerror(errno));
		}
	}

	return ghLog;
}
void FgwMsgLog_delete()
{
	if ( ghLog == NULL )
		return;
	FgwShmem_delete(ghMem);
	ghMem = NULL;
	ghLog = NULL;
}
/*-----------------------------------------
 * Get string of time
 *-----------------------------------------*/
static char* _getTimeStr(
//	time_t* time
	struct timespec* time
	)
{
	static char str[32];
#if 1
	struct tm* tmData = localtime(&time->tv_sec);
	sprintf(str,
	//	"%02d:%02d:%02d.%03ld", 
		"%02d:%02d:%02d.%06ld", 
		tmData->tm_hour,
		tmData->tm_min,
		tmData->tm_sec,
	//	time->tv_nsec / 1000000	//nsec -> msec
		time->tv_nsec / 1000	//nsec -> usec
		);
#else
	struct tm* tmData = localtime(time);
	/*
	sprintf(str, "%02d/%02d/%02d %02d:%02d:%02d", 
		tmData->tm_year%100,
		tmData->tm_mon,
		tmData->tm_mday,
		tmData->tm_hour,
		tmData->tm_min,
		tmData->tm_sec
		);
	*/
	sprintf(str, "%02d:%02d:%02d", 
		tmData->tm_hour,
		tmData->tm_min,
		tmData->tm_sec
		);
#endif
	return str;
}
/*-----------------------------------------
 * Get string of FINSHEAD
 *-----------------------------------------*/
static char* _getFinsHeadStr(
	FINSHEAD* head,
	BOOL bDetail
	)
{
	static char str[sizeof(FINSHEAD)*2+1];
	char* strPtr = str;
	BYTE* bytePtr;
	int sizeOfDump;
	int index;

	if ( head == NULL )
	{
		return NULL;
	}

	if ( bDetail )
	{
		// dump FINSHEAD without ommission
		bytePtr = (BYTE*)head;
		sizeOfDump = sizeof(FINSHEAD);
	}
	else
	{
#if 1
		// dump SID only
		sprintf(str, "%02X", head->finsPci.SID );
		return str;
#else
		// dump only FINSPCI block of FINSHEAD
		bytePtr = (BYTE*)(&head->finsPci);
		sizeOfDump = sizeof(FINSPCI);
#endif
	}

	for ( index = 0; index < sizeOfDump; index++)
	{
		strPtr += sprintf(strPtr, "%02x", *bytePtr);
		bytePtr++;
	}
	return str;
}
/*-----------------------------------------
 * Get string of FINS message dump
 *-----------------------------------------*/
static char* _getDataStr(
	WORD dataSize,
	BYTE* data,
	BOOL bDetail
	)
{
	static char str[cFgwMsgLog_DataSizeMax*2+1+1];
	char* strPtr = str;
	BYTE* bytePtr = data;
	int sizeOfDump;
	int index;

	sizeOfDump = bDetail? dataSize : min(dataSize, 32);
	sizeOfDump = min(sizeOfDump, cFgwMsgLog_DataSizeMax);

	for ( index = 0; index < sizeOfDump; index++)
	{
		strPtr += sprintf(strPtr, "%02x", *bytePtr++);
	}
	if ( sizeOfDump != dataSize )
		sprintf(strPtr, "-");
	return str;
}
/*-----------------------------------------
 * Print a record
 *-----------------------------------------*/
static void FgwMsgLog_printRec(
	int index,
	pFgwMsgLogRec rec,
	BOOL bDetail
	)
{
	if ( rec != NULL )
	{
		if ( bDetail ){
			printf("%04d|%s|%03d|%c=%04d|%s|%s\n",
				index,
				_getTimeStr(&rec->time),
				rec->unitId,
				rec->tag,
			//	rec->line,
				rec->dataSize,
				_getFinsHeadStr(&rec->head, bDetail),
				_getDataStr(rec->dataSize, rec->data, bDetail)
				);
		}else{
			printf("%04d|%s|%03d|%c=%04d|%02X|%s\n",
				index,
				_getTimeStr(&rec->time),
				rec->unitId,
				rec->tag,
				rec->dataSize,
				rec->head.finsPci.SID,
				_getDataStr(rec->dataSize, rec->data, bDetail)
				);
		}
	}
}
/*-----------------------------------------
 * Print the current status of log
 *-----------------------------------------*/
void FgwMsgLog_printLog(
	)
{
	if ( ghMem != NULL && ghLog != NULL )
	{
		/* lock shmem */
		FgwShmem_lock(ghMem);

		printf("numRec %d, maxRecs %d, filter %s", 
			ghLog->numRecs,
			ghLog->maxRecs,
			ghLog->filterUnit? "TRUE":"FALSE"
			);

		if ( ghLog->filterUnit )
		{
			size_t index;
			printf("(");
			for ( index = 0; index < cFgwMsgLog_MaxCaptureUnit; index++)
			{
				if ( ghLog->captureUnits[index] != -1 )
					printf("%d,", ghLog->captureUnits[index]);
			}
			printf(")");
		}
		printf("\n");
		
		/* unlock shmem */
		FgwShmem_unlock(ghMem);
	}
}
/*-----------------------------------------
 * Set/Reset Filter Enabling flag
 *-----------------------------------------*/
void FgwMsgLog_setFilter(
	BOOL enable
	)
{
	if ( ghMem != NULL && ghLog != NULL )
	{
		/* lock shmem */
		FgwShmem_lock(ghMem);

		ghLog->filterUnit = enable;

		/* unlock shmem */
		FgwShmem_unlock(ghMem);
	}
}
/*-----------------------------------------
 * Remove all from captute unit list
 *-----------------------------------------*/
void FgwMsgLog_clearCaptureUnits(
	)
{
	size_t index;

	if ( ghMem != NULL && ghLog != NULL )
	{
		/* lock shmem */
		FgwShmem_lock(ghMem);

		for ( index = 0; index < cFgwMsgLog_MaxCaptureUnit; index++)
		{
			ghLog->captureUnits[index] = -1;
		}

		/* unlock shmem */
		FgwShmem_unlock(ghMem);
	}
}
/*-----------------------------------------
 * Clear all records
 *-----------------------------------------*/
void FgwMsgLog_clear(
	)
{
	if ( ghMem != NULL && ghLog != NULL )
	{
		/* lock shmem */
		FgwShmem_lock(ghMem);

		ghLog->numRecs = 0;

		/* unlock shmem */
		FgwShmem_unlock(ghMem);
	}
}
/*-----------------------------------------
 * Add unit number to capturing unit list
 *-----------------------------------------*/
void FgwMsgLog_addCaptureUnit(
	UNITID unitId
	)
{
	size_t index;

	if ( ghMem != NULL && ghLog != NULL )
	{
		/* lock shmem */
		FgwShmem_lock(ghMem);

		for (index = cFgwMsgLog_MaxCaptureUnit; index > 1; index-- )
		{
			ghLog->captureUnits[index - 1] = ghLog->captureUnits[index - 2];
		}
		ghLog->captureUnits[0] = unitId;

		/* unlock shmem */
		FgwShmem_unlock(ghMem);
	}
}
/*-----------------------------------------
 * check whether it is the unit to caputure
 *-----------------------------------------*/
BOOL FgwMsgLog_isCapturedUnit(
	UNITID unitId
	)
{
	size_t index;

	if ( ghMem != NULL && ghLog != NULL )
	{
		for ( index = 0; index < cFgwMsgLog_MaxCaptureUnit; index++ ) {
			if ( unitId == ghLog->captureUnits[index] ) {
				return TRUE;
			}
		}
	}
	return FALSE;
}
/*-----------------------------------------
 * print log records
 *-----------------------------------------*/
BOOL FgwMsgLog_get(
	int requireRecs,
	BOOL bDetail
	)
{
	WORD startIndex;
	WORD lastIndex;
	WORD index;

	if ( ghLog == NULL )
		return FALSE;

	if ( ghLog->numRecs == 0 )
		return TRUE;

	if ( ghLog->numRecs < ghLog->maxRecs )
	{
		lastIndex  = ghLog->numRecs - 1;
		startIndex = 0;
		if ( ( requireRecs > 0 ) && ( lastIndex >= requireRecs ) )
			startIndex = lastIndex - requireRecs;
	}
	else
	{
		startIndex = (ghLog->numRecs  ) % ghLog->maxRecs;
		lastIndex  = (ghLog->numRecs-1) % ghLog->maxRecs;
	}

	/*
		printf("1234|hh:mm:ss.mse|123|1234:1234|01234567890123456789")
	*/
	if ( bDetail ){
		printf("indx|time           |unt|d=size|head, msg\n");
		printf("----|--------.------|---|------|----------------------\n");
	}else{
		printf("indx|tim            |unt|d=size|SID|msg\n");
		printf("----|--------.------|---|------|--|-------------------\n");
	}

	// Previously, output was from newest to oldest.
	// But, the oldest logs might be overwritten by newely arrived logs duling output.
	// To avoid it, we revese the orfer (from oldest to newest).
	for ( index = startIndex; requireRecs--; )
	{
		FgwMsgLog_printRec(index, &ghLog->recs[index], bDetail);

		if ( index == lastIndex )
			break;

		if ( ++index == ghLog->maxRecs )
			index = 0;
	}
	return TRUE;
}

BOOL FgwMsgLog_put(
	char* tag,
	WORD line,
	UNITID unitId,
	FINSHEAD* head,
	BYTE* data,
	WORD dataLen
	)
{
	tFgwMsgLogRec	rec;

	if ( ghMem == NULL || ghLog == NULL )
		return FALSE;

	/* filter setting */
	if ( ghLog->filterUnit ) {
		if ( !FgwMsgLog_isCapturedUnit(unitId) ) {
			return TRUE;
		}
	}

//	time(&rec.time);
	clock_gettime(CLOCK_REALTIME, &rec.time);
//	memcpy( rec.tag, tag, sizeof(rec.tag));
	rec.tag = tag[0];
	rec.unitId = unitId;
//	rec.line = line;
	(void)line;
	rec.head = *head;
//	memset( rec.data, 0, sizeof(rec.data));
	rec.dataSize = dataLen;
	memcpy( rec.data, data, min(sizeof(rec.data), dataLen) );

	/* lock shmem */
	FgwShmem_lock(ghMem);
	
	/* write record */
	{
		/* 
		pFgwMsgLogMem mem = (gFgwMsgLogMem)ghLog->baseaddr->data;
		*/

		int index = ghLog->numRecs % ghLog->maxRecs;
		ghLog->numRecs++;
		/*
		{
			CString msg;
			msg.Format("numrecs %d, index %d", ghLog->numRecs , index);
			AfxMessageBox(msg);
		}
		*/
		ghLog->recs[index] = rec;
	}

	/* unlock shmem */
	FgwShmem_unlock(ghMem);

	return 0;
}

