/*
 *	(c) Copyright OMRON Corporation 2007
 *	All Rights Reserved
 */
#include "CIPMsgLog.h"
#include <string.h>

extern void DumpDataPrint2( 
	 FILE* ,
	 void *,
	 int 
	);

pFgwShmemHandle ghCIPLogMem;
pCIPMsgLogMem ghCIPLog;


#ifdef OS9000
/*----------------------------------------------------------*/
/* _initializeCIPMsgLog()									*/
/*----------------------------------------------------------*/
static void _initializeCIPMsgLog(
	void *baseAddr,
	BOOL *isCreate
	)
{
	*isCreate = TRUE;
}
#endif

/*----------------------------------------------------------*/
/* CIPMsgLog_new()											*/
/*----------------------------------------------------------*/
HANDLE CIPMsgLog_new()
{
	BOOL isCreate = FALSE;

	if ( ghCIPLog != NULL )
		return ghCIPLog;

	ghCIPLogMem = FgwShmem_new(
		"CIPMsgLog",
		sizeof(tCIPMsgLogMem),
		eFgwSyncObj_Type_monitor,
//		_initializeCIPMsgLog,		//Linux
		&isCreate
		);
	if ( ghCIPLogMem == NULL ) {
		return NULL;
	}
	ghCIPLog = (pCIPMsgLogMem)ghCIPLogMem->baseAddr->data;

	if ( isCreate )
	{
		int index;

		ghCIPLog->maxRecs 		= cCIPMsgLog_MaxRecs;
		ghCIPLog->numRecs 		= 0;
		ghCIPLog->filterTarget 	= TRUE;
		ghCIPLog->filteredNum 	= 0;
		for ( index = 0; index < sizeof(ghCIPLog->captureTargetPath)/sizeof(ghCIPLog->captureTargetPath[0]);index++)
		{
			memset( ghCIPLog->captureTargetPath[index], 0, cNetworkPathSizeMax);
			ghCIPLog->captureTargetPathSize[index] = -1;
		}
	}
	return ghCIPLog;
}


/*----------------------------------------------------------*/
/* CIPMsgLog_delete()										*/
/*----------------------------------------------------------*/
void CIPMsgLog_delete()
{
	if ( ghCIPLog == NULL )
		return;
	FgwShmem_delete(ghCIPLogMem);
	ghCIPLogMem = NULL;
	ghCIPLog = NULL;
}


/*----------------------------------------------------------*/
/* _getTimeStr()											*/
/*----------------------------------------------------------*/
static char* _getTimeStr(
	time_t* time
	)
{
	static char str[50];
	struct tm* tmData;
	tmData = localtime(time);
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
	return str;
}


/*----------------------------------------------------------*/
/* _getTimeStr()											*/
/*----------------------------------------------------------*/

static char* _getDataStr(
	WORD dataSize,
	BYTE* data,
	BOOL bDetail
	)
{
	static char str[cDataSizeMax*2+1];
	char* strPtr = str;
	BYTE* bytePtr = data;
	int sizeOfDump;
	int index;

	sizeOfDump = bDetail? dataSize : min(dataSize, 15);

	for ( index = 0; index < sizeOfDump; index++)
	{
		strPtr += sprintf(strPtr, "%02x", *bytePtr);
		bytePtr++;
	}
	return str;
}


/*----------------------------------------------------------*/
/* CIPMsgLog_printRec()										*/
/*----------------------------------------------------------*/
void CIPMsgLog_printRec(
	int index,
	pCIPMsgLogRec rec,
	BOOL bDetail
	)
{
	int printSize;

	if ( rec != NULL )
	{
		printf("Index  | %04d\n", index);
		printf("Time   | %s\n", _getTimeStr(&rec->time));
		printf("Tag    | %s\n", rec->tag);
		printf("Line   | %04d\n", rec->line);
		printf("MsgID  | 0x%08lx\n", rec->messageID);
		printf("Target | \n");
		DumpDataPrint2(stdout, rec->networkPath, rec->networkPathSize );
		printf("Data   | \n");
		printSize = bDetail ? rec->dataSize : min(20, rec->dataSize);
		DumpDataPrint2(stdout, rec->data, printSize );
	}

}


/*----------------------------------------------------------*/
/* CIPMsgLog_printLog()										*/
/*----------------------------------------------------------*/
void CIPMsgLog_printLog(
	)
{
	if ( ghCIPLogMem != NULL && ghCIPLog != NULL )
	{
		/* lock shmem */
		FgwShmem_lock(ghCIPLogMem);

		printf("numRec %lu, maxRecs %lu, filter %s, filteredNum %d\n",
			ghCIPLog->numRecs,
			ghCIPLog->maxRecs,
			ghCIPLog->filterTarget? "TRUE":"FALSE",
			ghCIPLog->filteredNum
		);

		if ( ghCIPLog->filterTarget )
		{
			int index;

			printf("(");
			for ( index = 0; index < sizeof(ghCIPLog->captureTargetPath)/sizeof(ghCIPLog->captureTargetPath[0]); index++)
			{
				if ( ghCIPLog->captureTargetPathSize[index] != -1 )
				{
					printf("%s,", _getDataStr( ghCIPLog->captureTargetPathSize[index], ghCIPLog->captureTargetPath[index], TRUE ) );
				}
			}
			printf(")");
		}
		printf("\n");

		/* unlock shmem */
		FgwShmem_unlock(ghCIPLogMem);
	}
}


/*----------------------------------------------------------*/
/* CIPMsgLog_setFilter()									*/
/*----------------------------------------------------------*/
void CIPMsgLog_setFilter( BOOL enable )
{
	if ( ghCIPLogMem != NULL && ghCIPLog != NULL )
	{
		/* lock shmem */
		FgwShmem_lock(ghCIPLogMem);

		ghCIPLog->filterTarget = enable;

		/* unlock shmem */
		FgwShmem_unlock(ghCIPLogMem);
	}
}


/*----------------------------------------------------------*/
/* CIPMsgLog_clearFilter()									*/
/*----------------------------------------------------------*/
void CIPMsgLog_clearFilter()
{
	int index;

	if ( ghCIPLogMem != NULL && ghCIPLog != NULL )
	{
		/* lock shmem */
		FgwShmem_lock(ghCIPLogMem);

		for ( index = 0; index < sizeof(ghCIPLog->captureTargetPath)/sizeof(ghCIPLog->captureTargetPath[0]); index++)
		{
			ghCIPLog->captureTargetPathSize[index] = -1;
		}
		/* unlock shmem */
		FgwShmem_unlock(ghCIPLogMem);
	}
}


/*----------------------------------------------------------*/
/* CIPMsgLog_clear()										*/
/*----------------------------------------------------------*/
void CIPMsgLog_clearLog()
{
	if ( ghCIPLogMem != NULL && ghCIPLog != NULL )
	{
		/* lock shmem */
		FgwShmem_lock(ghCIPLogMem);

		ghCIPLog->numRecs = 0;

		/* unlock shmem */
		FgwShmem_unlock(ghCIPLogMem);
	}
}


/*----------------------------------------------------------*/
/* CIPMsgLog_addFilter()									*/
/*----------------------------------------------------------*/
void CIPMsgLog_addFilter( BYTE* networkPath, int networkPathSize )
{
	if ( ghCIPLogMem != NULL && ghCIPLog != NULL && networkPath != NULL
		&& networkPathSize >= 0 && ( networkPathSize <= cNetworkPathSizeMax ) )
	{
		if( ghCIPLog->filteredNum == cCIPMsgLog_MaxCaptureTarget )
		{
			printf( "Capture Target patameter already full : %d\n", ghCIPLog->filteredNum );
		}
		else
		{
			/* lock shmem */
			FgwShmem_lock(ghCIPLogMem);
			memcpy( ghCIPLog->captureTargetPath[ghCIPLog->filteredNum], networkPath, networkPathSize );
			ghCIPLog->captureTargetPathSize[ghCIPLog->filteredNum] = networkPathSize;
			ghCIPLog->filteredNum++;

			/* unlock shmem */
			FgwShmem_unlock(ghCIPLogMem);
		}
	}
}


/*----------------------------------------------------------*/
/* CIPMsgLog_isCapturedTarget()								*/
/*----------------------------------------------------------*/
static BOOL CIPMsgLog_isCapturedTarget( BYTE* networkPath, int networkPathSize )
{
	int index;

	if ( ghCIPLogMem != NULL && ghCIPLog != NULL && networkPath != NULL
		&& networkPathSize >= 0 && ( networkPathSize <= cNetworkPathSizeMax ) )
	{
		for ( index = 0; index < sizeof(ghCIPLog->captureTargetPath)/sizeof(ghCIPLog->captureTargetPath[0]); index++ )
		{
			if( networkPathSize == ghCIPLog->captureTargetPathSize[index] )
			{
				if ( memcmp( networkPath, ghCIPLog->captureTargetPath[index], networkPathSize ) == 0 )
				{
					return TRUE;
				}
			}
		}
	}
	return FALSE;
}


/*----------------------------------------------------------*/
/* CIPMsgLog_get()											*/
/*----------------------------------------------------------*/
BOOL CIPMsgLog_get( int requireRecs, BOOL bDetail )
{
	DWORD startIndex;
	DWORD lastIndex;
	DWORD index;

	if ( ghCIPLog == NULL )
		return FALSE;

	if ( ghCIPLog->numRecs == 0 )
		return TRUE;

	if ( ghCIPLog->numRecs < ghCIPLog->maxRecs )
	{
		startIndex = 0;
	}
	else
	{
		startIndex = (ghCIPLog->numRecs ) % ghCIPLog->maxRecs;
	}

	lastIndex = (ghCIPLog->numRecs-1) % ghCIPLog->maxRecs;


	for ( index = lastIndex; ; )
	{
		if ( 0 == requireRecs-- )
			break;

		CIPMsgLog_printRec(index, &ghCIPLog->recs[index], bDetail);

		if ( index == startIndex )
		{
			break;
		}
		if ( index == 0 )
		{
			index = ghCIPLog->maxRecs ;
		}

		index = index - 1;
	}
	return TRUE;
}

/*----------------------------------------------------------*/
/* CIPMsgLog_put()											*/
/*----------------------------------------------------------*/
BOOL CIPMsgLog_put(
	char* 	tag,
	WORD 	line,
	DWORD	messageID,
	BYTE*	networkPath,
	int		networkPathSize,
	BYTE* 	data,
	WORD 	dataLen
)
{
	tCIPMsgLogRec	rec;
	if ( ghCIPLogMem == NULL || ghCIPLog == NULL	|| networkPathSize < 0 || networkPathSize > cNetworkPathSizeMax	|| dataLen > cDataSizeMax )
		return FALSE;

	/* filter setting */
	if ( ghCIPLog->filterTarget ) {
		if ( !CIPMsgLog_isCapturedTarget( networkPath, networkPathSize ) ) {
			return TRUE;
		}
	}

	time(&rec.time);
	memcpy( rec.tag, tag, sizeof(rec.tag));
	rec.line = line;
	rec.messageID = messageID;
	memset( rec.networkPath, 0, sizeof(rec.networkPath));
	if( ( networkPath != NULL ) && ( networkPathSize != 0 ) )
	{
		rec.networkPathSize = networkPathSize;
		memcpy( rec.networkPath, networkPath, networkPathSize );
	}
	else
	{
		rec.networkPathSize = 0;
	}
	memset( rec.data, 0, sizeof(rec.data));
	if( ( data != NULL ) && ( dataLen != 0 ) )
	{
		rec.dataSize = min(sizeof(rec.data), dataLen);
		memcpy( rec.data, data, rec.dataSize );
	}
	else
	{
		rec.dataSize = 0;
	}
	/* lock shmem */
	FgwShmem_lock(ghCIPLogMem);

	/* write record */
	{
		DWORD index = ghCIPLog->numRecs % ghCIPLog->maxRecs;
		ghCIPLog->numRecs++;

		ghCIPLog->recs[ index ]  = rec;
	}

	/* unlock shmem */
	FgwShmem_unlock(ghCIPLogMem);

	return 0;
}

