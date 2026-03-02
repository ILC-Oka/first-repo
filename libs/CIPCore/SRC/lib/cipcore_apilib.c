/****************************************************************************
** (C)	Copyright OMRON  Corporation 2001,2002-2007
** All Rights Reserved
*****************************************************************************
*/
/****************************************************************************
** Description
** -----------
** CIP Interface Services Module.
*****************************************************************************
*/
enum {eDebug = 0};

#include <stdio.h>
#include <string.h>
#include <limits.h>

#define	LINUX

#ifndef NB_V1
	#define	_BITS_UIO_H	//linux
#endif

//	#include <events.h> 			/* _os_ev_XX */	//linux
	#include <sys/types.h>		/* _os_ev_XX */
//	#include <sys/modes.h>		/* _os_ev_XX */
//	#include <const.h>			/* SUCCESS	 */
	#include <netdb.h>			/* struct in_addr */
	#include <pthread.h>			/* _pthread_xxx */
	#include <signal.h>			/* signal */
//	#include <alarm.h>			/* alm_xxx */
	#include <semaphore.h>
	#include <sys/eventfd.h>
	#include <sys/msg.h>
	#define semaphore	sem_t

	typedef	signed long		int32;
	typedef	unsigned long		error_code;
	typedef	signed long		signal_code;
	typedef	signed long		prio_level;

#include "na_api.h"
#include <CIPCommon.h>
#include <CIPMsgLog.h>
#include <fcntl.h>
#include <time.h>
#include <sys/stat.h>

#undef MEASURE_ALARM_EV_WAIT_PERIOD

/* #ifdef MEASURE_ALARM_EV_WAIT_PERIOD */
/*#include "appdbg.h"*/
#include "vardata.h"
/* #endif */

#define	SUCCESS	0

#define DEBUG_LOG_EXPLICIT
#undef USE_API_EXCLUSIVE

typedef struct {
	DWORD						 size;
	NA_C3ConnectionOpenParamType param;
} CIPResponseOpenClass3NaParam;

typedef struct {
	DWORD						  size;
	NA_C3ConnectionCloseParamType param;
} CIPResponseCloseClass3NaParam;

typedef struct {
	DWORD				 size;
	NA_SendMsgParamType  param;
} CIPResponseSendUCMMNaParam;

typedef struct {
	DWORD					size;
	NA_C3MessageParamType	param;
} CIPResponseSendClass3NaParam;

typedef struct {
	DWORD						size;
	CIPExplicitRequestHeader	header;
} CIPRequestReceiveExplicitHeader;

typedef struct {
	DWORD						size;
	CIPExplicitResponseHeader	header;
} CIPResponseSendExplicitHeader;

typedef struct {
	DWORD							size;
	NA_ExplicitSrvReqParam3Type 	param;
} CIPExplicitServerParam;

typedef struct {
	DWORD						size;
	NA_ClassInfoParamType		param;
} CIPResponseGetObjClassIdHeader;

typedef struct {
	DWORD						size1;
	DWORD						lDeviceNodeCnt;
} CIPResponseNetworkWhoHeader;

typedef struct {
	DWORD						size;
	NA_GetCoreVerDataParamType	param;
} CIPResponse_GetCIPCoreVerheader;

typedef struct {
	DWORD						size;
	NA_SetCoreVerDataParamType	param;
} CIPResponse_SetCIPCoreVerheader;

typedef struct {
	DWORD						size;
	DWORD						listMemberNum;
} CIPResponseObjListHeader,CIPResponseVerListheader;

typedef struct {
	CIPAppHandleParam	handleParam;
	BOOL				fUse;
	semaphore			lock;
}CIPAppHandleParamType;

typedef struct {
	CIPAppMessageParam	messageParam;
	BOOL				fUse;
}CIPAppMessageArrayType;

typedef struct {
	CIPAppMessageArrayType	messageParamArray[CIPAPP_MAX_MSG_PARAM_NUM];
	DWORD					searchMessageID;
	semaphore				lock;
	BOOL					init;
}CIPAppMessageParamType;


/* for linux porting */
typedef struct {
    long mtype;       /* message type, must be > 0 */
} mess_t;

/*UINT32	AllocateMsgParamNum = 0;*/


#define mGetArrayMaxIndex(array)	\
				( sizeof(array) / sizeof((array)[0]))

/*****************************************************************************/
/* Global																	 */
/*****************************************************************************/
CIPAppHandleParamType	gAppHandleParam[ CIPAPP_MAX_APP_HANDLE_NUM ];
CIPAppMessageParamType	gAppMessageParam = { 0 };

//
extern char *inet_ntoa (struct in_addr __in);

/*****************************************************************************/
/* CIP Application Interface Private Services								 */
/*****************************************************************************/
/*---------------------------------------------------------------------------*/
/* API_EnterCritical														 */
/*---------------------------------------------------------------------------*/
unsigned long   API_EnterCritical( void )
{
	pthread_t			tid;
	struct sched_param	param;
	int					policy;
	int					pri_max;
	int 				before;
	int					error;

	tid = pthread_self();
	if( ( error = pthread_getschedparam (tid, &policy, &param) ) != 0 )
	{
		CHECKPOINT;
	}

	pri_max = sched_get_priority_max( policy );
	before = param.sched_priority;
	param.sched_priority = pri_max;

	if( ( error = pthread_setschedparam( tid, policy, &param ) ) != 0 )
	{
		CHECKPOINT;
	}

	return	before;
}
/*---------------------------------------------------------------------------*/
/* API_ExitCritical															 */
/*---------------------------------------------------------------------------*/
#define API_ExitCritical( x )		pthread_setschedprio( pthread_self(), x )

/*---------------------------------------------------------------------------*/
/* __Cell_putFree															 */
/*---------------------------------------------------------------------------*/
void __Cell_putFree(	CIPAppShmem* shmem,
						int index,
						DWORD	eventID_Type
)
{

	if( eventID_Type == CIPAPP_EVENTID_TYPE_EXPMSG )
	{
		shmem->cells_exp[index].next = shmem->freeCells_exp;
		shmem->freeCells_exp = index;
	}
	else if( eventID_Type == CIPAPP_EVENTID_TYPE_NORMAL )
	{
		shmem->cells_norm[index].next = shmem->freeCells_norm;
		shmem->freeCells_norm = index;
	}
	else if( eventID_Type == CIPAPP_EVENTID_TYPE_APPSRV )
	{
		shmem->cells_appSrv[index].next = shmem->freeCells_appSrv;
		shmem->freeCells_appSrv = index;
	}
	else
	{
		/* Error */
		CHECKPOINT;
	}
}

/*---------------------------------------------------------------------------*/
/* __Cell_getFree															 */
/*---------------------------------------------------------------------------*/
int __Cell_getFree( 	CIPAppShmem* shmem,
						DWORD	eventID_Type
 )
{

	int freeCell;

	if( eventID_Type == CIPAPP_EVENTID_TYPE_EXPMSG )
	{
		freeCell = shmem->freeCells_exp;
		if( freeCell != APP_DATA_NOTUSECODE )
		{
			shmem->freeCells_exp = shmem->cells_exp[freeCell].next;
			shmem->cells_exp[freeCell].next = APP_DATA_NOTUSECODE;
		}
	}
	else if( eventID_Type == CIPAPP_EVENTID_TYPE_NORMAL )
	{
		freeCell = shmem->freeCells_norm;
		if( freeCell != APP_DATA_NOTUSECODE )
		{
			shmem->freeCells_norm = shmem->cells_norm[freeCell].next;
			shmem->cells_norm[freeCell].next = APP_DATA_NOTUSECODE;
		}
	}
	else if( eventID_Type == CIPAPP_EVENTID_TYPE_APPSRV )
	{
		freeCell = shmem->freeCells_appSrv;
		if( freeCell != APP_DATA_NOTUSECODE )
		{
			shmem->freeCells_appSrv = shmem->cells_appSrv[freeCell].next;
			shmem->cells_appSrv[freeCell].next = APP_DATA_NOTUSECODE;
		}
	}
	else
	{
		/* Error */
		CHECKPOINT;
		freeCell = APP_DATA_NOTUSECODE;
	}

	return freeCell;
}

/*---------------------------------------------------------------------------*/
/* __Cell_initialize														 */
/*---------------------------------------------------------------------------*/
static void __Cell_initialize(	CIPAppShmem* shmem)
{
	int index;

	shmem->freeCells_exp = APP_DATA_NOTUSECODE;
	shmem->freeCells_norm = APP_DATA_NOTUSECODE;
	shmem->freeCells_appSrv = APP_DATA_NOTUSECODE;

	for( index = 0; index < mGetArrayMaxIndex(shmem->cells_exp); index++ )
	{
		__Cell_putFree(shmem, index, CIPAPP_EVENTID_TYPE_EXPMSG);
	}
	for( index = 0; index < mGetArrayMaxIndex(shmem->cells_norm); index++ )
	{
		__Cell_putFree(shmem, index, CIPAPP_EVENTID_TYPE_NORMAL);
	}
	for( index = 0; index < mGetArrayMaxIndex(shmem->cells_appSrv); index++)
	{
		__Cell_putFree(shmem, index, CIPAPP_EVENTID_TYPE_APPSRV);
	}
}

/*---------------------------------------------------------------------------*/
/* __MessageQueue_initialize												 */
/*---------------------------------------------------------------------------*/
static void __MessageQueue_initialize( CIPAppMessageQueue* messageQueuePtr )
{
	if( messageQueuePtr == NULL )
	{
		CHECKPOINT;
		return;
	}

	memset( messageQueuePtr, 0, sizeof( struct CIPAppMessageQueue ) );
	messageQueuePtr->id = APP_DATA_NOTUSECODE;
}

/*---------------------------------------------------------------------------*/
/* __MessageQueue_remove													 */
/*---------------------------------------------------------------------------*/
static void __MessageQueue_remove( CIPAppMessageQueue* messageQueuePtr )
{
	if( messageQueuePtr == NULL )
	{
		CHECKPOINT;
		return;
	}

	if( messageQueuePtr->id < 0 )
	{
		CHECKPOINT;
		return;
	}

	mq_close( messageQueuePtr->id );
	mq_unlink( messageQueuePtr->name );
	if( messageQueuePtr->buf != NULL )
	{
		free( messageQueuePtr->buf );
	}
	__MessageQueue_initialize( messageQueuePtr );
}

/*---------------------------------------------------------------------------*/
/* __MessageQueue_open														 */
/*---------------------------------------------------------------------------*/
static mqd_t __MessageQueue_open( CIPAppMessageQueue* messageQueuePtr,
								  const char * queueName,
								  int oflag,
								  mode_t mode,
								  struct mq_attr * attr )
{
	struct mq_attr tmp_attr;
	int result = -1;

	if( messageQueuePtr == NULL )
	{
		CHECKPOINT;
		return result;
	}

	if( ( oflag & O_CREAT ) > 0 )
	{
		messageQueuePtr->id = mq_open( queueName, oflag, mode, attr );
	}
	else
	{
		messageQueuePtr->id = mq_open( queueName, oflag );
	}
	
	if (messageQueuePtr->id < 0)
	{
		// open faild.
		CHECKPOINT;
		return messageQueuePtr->id;
	}

	strcpy( messageQueuePtr->name, queueName );

	result = mq_getattr( messageQueuePtr->id, &tmp_attr );
	if( result == -1 )
	{
		CHECKPOINT;
		goto Error;
	}

	messageQueuePtr->maxMsgSize = tmp_attr.mq_msgsize;

	messageQueuePtr->buf = malloc( messageQueuePtr->maxMsgSize );
	if( messageQueuePtr->buf == NULL )
	{
		CHECKPOINT;
		goto Error;
	}

	return messageQueuePtr->id;

Error:
	__MessageQueue_remove( messageQueuePtr );

	return -1;
}

/*---------------------------------------------------------------------------*/
/* __initializeShmem														 */
/*---------------------------------------------------------------------------*/
static void __initializeShmem(	void* baseAddress	)
{
	int index;
	CIPApp* app;
	CIPAppShmem* shmem = (CIPAppShmem*)baseAddress;

	/*-----initialize cells-----*/
	__Cell_initialize(shmem);

	/*-----foreach CIPApp -----*/
	for( index = 0, app = shmem->apps; index < mGetArrayMaxIndex(shmem->apps);index++,app++)
	{
		memset(app->appName, 0, sizeof(app->appName));
		app->receiveCells_norm		= APP_DATA_NOTUSECODE;
		app->receiveCells_exp		= APP_DATA_NOTUSECODE;
		app->receiveCells_appSrv	= APP_DATA_NOTUSECODE;

		/* message queue initialize */
		__MessageQueue_initialize( &app->normal_send );
		__MessageQueue_initialize( &app->normal_receive );
		__MessageQueue_initialize( &app->expmsg_send );
		__MessageQueue_initialize( &app->expmsg_receive );
		__MessageQueue_initialize( &app->appSrv_send );
		__MessageQueue_initialize( &app->appSrv_receive );
		/* message queue initialize end */

		app->isUse					= FALSE;
	}
	shmem->appIDWrapped = FALSE;
	shmem->appID = 0;
	shmem->appCnt = 0;
}

/*---------------------------------------------------------------------------*/
/* __findAbsentApp															 */
/*---------------------------------------------------------------------------*/
CIPApp* __findAbsentApp(
	CIPAppShmem* shmem
	)
{
	CIPApp* app = shmem->apps;
	int index;

	for( index = 0; index < mGetArrayMaxIndex( shmem->apps ) ; app++, index++ )
	{
		if ( ! app->isUse )
		{
			return( app );
		}
	}
	return( NULL );
}

#if 0	// nobody calls it
/*---------------------------------------------------------------------------*/
/* __App_offUse 															 */
/*---------------------------------------------------------------------------*/
void __App_offUse(
	CIPApp* app
	)
{
	app->ev_ID			= APP_DATA_NOTUSECODE;
	app->ev_ID_Expmsg	= APP_DATA_NOTUSECODE;
	app->ev_ID_appSrv	= APP_DATA_NOTUSECODE;
	app->isUse			= FALSE;

	while( app->receiveCells_exp != APP_DATA_NOTUSECODE )
	{
		/*free all receiveCells*/
	}
	while( app->receiveCells_norm != APP_DATA_NOTUSECODE )
	{
		/*free all receiveCells*/
	}
	while( app->receiveCells_appSrv != APP_DATA_NOTUSECODE )
	{
		/*free all receiveCells*/
	}
}
#endif

/*---------------------------------------------------------------------------*/
/* __makeInternalEventName													 */
/*---------------------------------------------------------------------------*/
char* __makeInternalEventName(
	char* name,
	DWORD nameByteSize,
	const char* appName,
	const DWORD appID
)
{
	sprintf( name, "%s.%lx", appName, appID );
	return name;
}

/*---------------------------------------------------------------------------*/
/* __makeInternalEventNameEx												 */
/*---------------------------------------------------------------------------*/
char* __makeInternalEventNameEx(
	char* name,
	DWORD nameByteSize,
	const char* appName,
	const DWORD appID
)
{
	sprintf( name, "_%s.%lx", appName, appID );
	return( name );
}

/*---------------------------------------------------------------------------*/
/* __makeInternalEventNameAppSrv											 */
/*---------------------------------------------------------------------------*/
char* __makeInternalEventNameAppSrv(
	char* name,
	DWORD nameByteSize,
	const char* appName,
	const DWORD appID
)
{
	sprintf( name, "%s.%lx_", appName, appID );
	return( name );
}

/*---------------------------------------------------------------------------*/
/* __findAppByAppID 														 */
/*---------------------------------------------------------------------------*/
CIPApp* __findAppByAppID(
	CIPAppShmem* shmem,
	const DWORD appID
)
{
	CIPApp* app = shmem->apps;
	int index;

	for( index = 0; index < mGetArrayMaxIndex( shmem->apps ) ; app++, index++ )
	{
		if ( !app->isUse )
		{
			continue;
		}
		if ( app->appID == appID )
		{
			return app;
		}
	}
	mFgwError_pushPoint();

	return( NULL );
}

/*---------------------------------------------------------------------------*/
/* __findAppByAppName														 */
/*---------------------------------------------------------------------------*/
CIPApp* __findAppByAppName(
	CIPAppShmem* shmem,
	const char* appName
)
{
	CIPApp* app = shmem->apps;
	int index;

	for( index = 0; index < mGetArrayMaxIndex( shmem->apps ) ; app++, index++ )
	{
		if ( !app->isUse )
		{
			continue;
		}
		if ( strcmp( appName, app->appName ) == 0 )
		{
			return app;
		}
	}
	CHECKPOINT;
	mFgwError_pushPoint();

	return( NULL );
}

#if 0	// nobody calls it
/*---------------------------------------------------------------------------*/
/* __findObjByClassID														 */
/*---------------------------------------------------------------------------*/
CIPObjectListDataType* __findObjByClassID(
	CIPObjectListDataType* listData,
	int 		listMemberNum,
	int 		classID
)
{
	int iCount = 0;

	while( iCount < listMemberNum )
	{
		if( listData->classID == classID )
		{
			return( listData );
		}

		listData++;
		iCount++;
	}
	return( NULL );
}
#endif

#if 0	// nobody calls it
/*---------------------------------------------------------------------------*/
/* __findClassIdByClassName 												 */
/*---------------------------------------------------------------------------*/
int __findClassIdByClassName(
	CIPObjectListDataType* listData,
	int 		listMemberNum,
	BYTE*		className
)
{
	int iCount = 0;

	while( iCount < listMemberNum )
	{
		if( strcmp( (char*)className, (char*)(listData->className) ) )
		{
			return( listData->classID );
		}

		listData++;
		iCount++;
	}
	return( APP_DATA_NOTUSECODE );
}
#endif

/*---------------------------------------------------------------------------*/
/* _selectAppId 												 */
/*---------------------------------------------------------------------------*
*/
DWORD	_selectAppId( CIPAppShmem* shmem )
{
	DWORD	appID;

	if( shmem->appIDWrapped )
	{
		while( __findAppByAppID( shmem, shmem->appID ) != NULL )
		{
			if( shmem->appID != 0x7FFFFFFF )
			{
				shmem->appID ++;
			}
			else
			{
				shmem->appID = 0;
			}
		}
	}
	appID = shmem->appID;
	/*
	*/
	if( shmem->appID == 0x7FFFFFFF )
	{
		shmem->appID = 0;
		shmem->appIDWrapped = TRUE;
	}
	else
	{
		shmem->appID++;
	}
	/*
	** Return the selected connection ID.
	*/
	return( appID );
}
int recv_id = 0;
int  signal_flag = 0;
/*---------------------------------------------------------------------------*/
/* cipApp_timeoutHandler													 */
/*---------------------------------------------------------------------------*/
void cipApp_timeoutHandler( int signo )
{
	// This method exists to stop msgrcv().

		mess_t				msg = { 1 };
		size_t				length = 0;

		if (recv_id != 0)
		{
		signal_flag = 1;
		msgsnd( recv_id, &msg, length, 0);
		}
		recv_id = 0;
}

/*---------------------------------------------------------------------------*/
/* CIPApp_add																 */
/*---------------------------------------------------------------------------*/
CIPApp* CIPApp_add( 	/*this function shall works in FgwShmem_lock() */
	CIPAppShmem* shmem,
	const char* appName,
	DWORD appID,
	DWORD appNamesize,
	BOOL  isExternalApp
)
{
	CIPApp* app;

//==========================================================
// [NSV3 Porting] : Not in NSV2 source code
//==========================================================
#if 0
	if ( __findAppByAppName(shmem, appName) != NULL )
	{
		CHECKPOINT;
		return( NULL );
	}
#endif

	/*----- check appID already use -----*/
	if ( __findAppByAppID( shmem, appID ) != NULL )
	{
		mFgwError_pushPoint();
		CHECKPOINT;
		return( NULL );
	}

	/*----- find absent App -----*/
	if ( ( app = __findAbsentApp( shmem ) ) == NULL )
	{
		/*ERROR*/
		mFgwError_pushPoint();

		CHECKPOINT;
		return( NULL );
	}

	/*----- open event for this app ( CIP Apprication Object) -----*/
	if(isExternalApp)
	{
		__MessageQueue_open( &app->normal_send, "/Mq_App_send", (O_CREAT | O_WRONLY), (S_IRWXU | S_IRWXG | S_IRWXO), NULL );
		__MessageQueue_open( &app->normal_receive, "/Mq_App_receive", (O_CREAT | O_RDONLY), (S_IRWXU | S_IRWXG | S_IRWXO), NULL );
	}
	else
	{
		__MessageQueue_open( &app->normal_send, "/Mq_App_send", (O_CREAT | O_RDONLY), (S_IRWXU | S_IRWXG | S_IRWXO), NULL );
		__MessageQueue_open( &app->normal_receive, "/Mq_App_receive", (O_CREAT | O_WRONLY), (S_IRWXU | S_IRWXG | S_IRWXO), NULL );
	}
	if( (app->normal_send.id < 0) || (app->normal_receive.id < 0))
	{
		CHECKPOINT;
		goto Error;
	}

	/* Create event for Explicit message API(send receive) */
	if(isExternalApp)
	{
		__MessageQueue_open( &app->expmsg_send, "/Mq_Expmsg_send", (O_CREAT | O_WRONLY), (S_IRWXU | S_IRWXG | S_IRWXO), NULL );
		__MessageQueue_open( &app->expmsg_receive, "/Mq_Expmsg_receive", (O_CREAT | O_RDONLY), (S_IRWXU | S_IRWXG | S_IRWXO), NULL );
	}
	else
	{
		__MessageQueue_open( &app->expmsg_send, "/Mq_Expmsg_send", (O_CREAT | O_RDONLY), (S_IRWXU | S_IRWXG | S_IRWXO), NULL );
		__MessageQueue_open( &app->expmsg_receive, "/Mq_Expmsg_receive", (O_CREAT | O_WRONLY), (S_IRWXU | S_IRWXG | S_IRWXO), NULL );
	}
	if( (app->expmsg_send.id < 0) || (app->expmsg_receive.id < 0) )
	{
		CHECKPOINT;
		goto Error;
	}

	/* Create event for AppServerService API(receive) */
	if(isExternalApp)
	{
		__MessageQueue_open( &app->appSrv_send, "/Mq_AppSrv_send", (O_CREAT | O_WRONLY), (S_IRWXU | S_IRWXG | S_IRWXO), NULL );
		__MessageQueue_open( &app->appSrv_receive, "/Mq_AppSrv_receive", (O_CREAT | O_RDONLY), (S_IRWXU | S_IRWXG | S_IRWXO), NULL );
	}
	else
	{
		__MessageQueue_open( &app->appSrv_send, "/Mq_AppSrv_send", (O_CREAT | O_RDONLY), (S_IRWXU | S_IRWXG | S_IRWXO), NULL );
		__MessageQueue_open( &app->appSrv_receive, "/Mq_AppSrv_receive", (O_CREAT | O_WRONLY), (S_IRWXU | S_IRWXG | S_IRWXO), NULL );
	}
	if( (app->appSrv_send.id < 0) || (app->appSrv_receive.id < 0) )
	{
		CHECKPOINT;
		goto Error;
	}

	/*-----regist this app on shmem-----*/
	app->appID	= appID;

	strncpy( app->appName, appName, sizeof(app->appName) );
	app->isUse = TRUE;

	return( app );

Error:
	__MessageQueue_remove( &app->appSrv_send );
	__MessageQueue_remove( &app->appSrv_receive );
	__MessageQueue_remove( &app->expmsg_send );
	__MessageQueue_remove( &app->expmsg_receive );
	__MessageQueue_remove( &app->normal_send );
	__MessageQueue_remove( &app->normal_receive );

	return( NULL );
}

/*---------------------------------------------------------------------------*/
/* CIPShmem_new 															 */
/*---------------------------------------------------------------------------*/
pFgwShmemHandle CIPShmem_new()
{
	BOOL isCreate = FALSE;
	pFgwShmemHandle handle = FgwShmem_new(
									"CIPAPI",
									sizeof(CIPAppShmem),
									eFgwSyncObj_Type_monitor,
								//	__initializeShmem,
									&isCreate
								//	NULL
									);

	if ( handle == NULL )
	{
		return( NULL );
	}

	if (isCreate)
	{
		__initializeShmem( handle->baseAddr->data );
	}

	return( handle );
}

/*---------------------------------------------------------------------------*/
/* CIPApp_remove															 */
/*---------------------------------------------------------------------------*/
BOOL CIPApp_remove( CIPApp* app )
{
	__MessageQueue_remove( &app->normal_send );
	__MessageQueue_remove( &app->normal_receive );
	__MessageQueue_remove( &app->expmsg_send );
	__MessageQueue_remove( &app->expmsg_receive );
	__MessageQueue_remove( &app->appSrv_send );
	__MessageQueue_remove( &app->appSrv_receive );

	memset(app->appName, 0, sizeof(app->appName));
	app->isUse = FALSE;
	app->receiveCells_norm		= APP_DATA_NOTUSECODE;
	app->receiveCells_exp		= APP_DATA_NOTUSECODE;
	app->receiveCells_appSrv	= APP_DATA_NOTUSECODE;
	app->appID					= APP_DATA_NOTUSECODE;
	return( TRUE );
}

/*---------------------------------------------------------------------------*/
/* CIPShmem_delete															 */
/*---------------------------------------------------------------------------*/
void CIPShmem_delete(
	void* argHandle
	)
{
	pFgwShmemHandle handle = argHandle;
	FgwShmem_delete(handle);
}

#if 0	// The function which calls it is the unused function.
/*---------------------------------------------------------------------------*/
/* CIPAppCell_deserializeData												 */
/*---------------------------------------------------------------------------*/
int CIPAppCell_deserializeData( 		/*return:vectorCount*/
	CIPAppCell* 	cell,
	NA_MessageType* na_msg,
	IOVector*		vector,
	UINT32			vectorCount
	)
{
	BYTE*	data;
	int 	index;

	/*----- Argument Check -----*/
	if( (cell == NULL) || (na_msg == NULL) )
	{
		return(APP_DATA_NOTUSECODE);
	}
	if ( (vector == NULL) || ( vectorCount < cell->vectorCount ) )
	{
		return( cell->vectorCount );
	}

	vectorCount = cell->vectorCount;

	/*----- get NA_MessageType -----*/
	data		= cell->data;
	memcpy( na_msg, data, sizeof(*na_msg) );
	data += sizeof( *na_msg );

	/*-----foreach vectorCount, get data-----*/
	for( index = 0; index < vectorCount; vector++, index++)
	{
		memcpy( &vector->iov_len, data, sizeof(vector->iov_len) );
		data += sizeof(vector->iov_len);
		memcpy( vector->iov_base, data, vector->iov_len );
		data += vector->iov_len;
	}
	return( cell->vectorCount );
}
#endif

/*---------------------------------------------------------------------------*/
/* CIPAppCell_deserializeDataWithoutCopy									 */
/*---------------------------------------------------------------------------*/
int CIPAppCell_deserializeDataWithoutCopy(		/*return:vectorCount*/
										CIPAppCell* cell,
										NA_MessageType** na_msg,
										IOVector* vector,
										UINT32 vectorCount
)
{
	BYTE* data;
	int index;

	/*------ Argument Check -----*/
	if( ( cell == NULL ) || ( na_msg == NULL ) )
	{
		return( APP_DATA_NOTUSECODE );
	}
	if ( (vector == NULL ) || ( vectorCount < cell->vectorCount ) )
	{
		return( cell->vectorCount );
	}

	vectorCount = cell->vectorCount;

	/*----- get NA_MessageType -----*/
	data		= cell->data;
	*na_msg = (NA_MessageType*)data;
	data += sizeof( **na_msg );

	/*----- foreach vectorCount, get data -----*/
	for( index = 0; index < vectorCount; vector++,index++ )
	{
		memcpy( &vector->iov_len, data, sizeof(vector->iov_len) );
		data += sizeof(vector->iov_len);
		vector->iov_base = data;
		data += vector->iov_len;
	}
	return( cell->vectorCount );
}

/*---------------------------------------------------------------------------*/
/* CIPAppCell_serializeData 												 */
/*---------------------------------------------------------------------------*/
int CIPAppCell_serializeData(		/*return: byte size*/
	CIPAppCell* cell,
	NA_MessageType* message,
	const IOVector* vector,
	UINT32 vectorCount
	)
{
	BYTE* data;
	int index;
	int iRestCellSize = 2500;	/*sizeof(combuf+sizeof(explicitmessage)+sizeof(networkpath)*/

	/*----- clear buffer -----*/
	memset( cell->data, 0, sizeof(cell->data) );
	cell->dataByteSize = 0;
	cell->vectorCount = 0;
	if( vector == NULL )
	{
		return( 0 );
	}

	/*----- stuff NA_MessageType -----*/
	data = cell->data;
	memcpy( data, message, sizeof(*message) );
	data += sizeof(*message);

	iRestCellSize -= sizeof(*message);

	/*-----foreach vector, stuff length and data on cell->data-----*/
	for( index = 0; index < vectorCount ; vector++, index++ )
	{
		iRestCellSize -= ( sizeof(vector->iov_len) + vector->iov_len );
		if( iRestCellSize < 0 )
		{
			return( 0 );
		}
		memcpy( data, &vector->iov_len, sizeof(vector->iov_len) );
		data += sizeof( vector->iov_len );
		if( vector->iov_base != NULL )
		{
			memcpy( data, vector->iov_base, vector->iov_len );
			data += vector->iov_len;
		}
	}
	cell->dataByteSize = (DWORD)( data - cell->data );
	cell->vectorCount = vectorCount;

	return( (int)(cell->dataByteSize) );

}

/*---------------------------------------------------------------------------*/
/* CIPApp_putReceiveQueue													 */
/*---------------------------------------------------------------------------*/
void CIPApp_putReceiveQueue(
	CIPAppShmem* shmem,
	CIPApp* peer,
	int cellIndex,
	DWORD	eventID_Type
	)
{
	int* list;

	if( eventID_Type == CIPAPP_EVENTID_TYPE_EXPMSG )
	{
		list = (int*)&(peer->receiveCells_exp);
		for( ; *list != APP_DATA_NOTUSECODE; list = &(shmem->cells_exp[*list].next) )
			;
		*list = cellIndex;
	}
	else if( eventID_Type == CIPAPP_EVENTID_TYPE_NORMAL )
	{
		list = (int*)&(peer->receiveCells_norm);
		for( ; *list != APP_DATA_NOTUSECODE; list = &(shmem->cells_norm[*list].next) )
			;
		*list = cellIndex;
	}

	else if( eventID_Type == CIPAPP_EVENTID_TYPE_APPSRV )
	{
		list = (int*)&(peer->receiveCells_appSrv);
		for( ; *list != APP_DATA_NOTUSECODE; list = &(shmem->cells_appSrv[*list].next) )
			;
		*list = cellIndex;
	}
	else
	{
		/* Error */
		CHECKPOINT;
	}
}

/*---------------------------------------------------------------------------*/
/* CIPApp_getReceivedCell													 */
/*---------------------------------------------------------------------------*/
int CIPApp_getReceivedCell( 			/*return:cellIndex*/
	CIPApp* peer,
	DWORD	eventID_Type
	)
{
	//printf("\nDEBUG------CIPApp_getReceivedCell------\n");
	printf("DEBUG------%d %d %d\n\n",peer->receiveCells_exp,peer->receiveCells_norm,peer->receiveCells_appSrv);
	if( eventID_Type == CIPAPP_EVENTID_TYPE_EXPMSG )
	{
		return peer->receiveCells_exp;
	}
	else if( eventID_Type == CIPAPP_EVENTID_TYPE_NORMAL )
	{
		return peer->receiveCells_norm;
	}
	else if( eventID_Type == CIPAPP_EVENTID_TYPE_APPSRV )
	{
		return peer->receiveCells_appSrv;
	}
	else
	{
		/* Error */
		CHECKPOINT;
		return( APP_DATA_NOTUSECODE );
	}
}

/*---------------------------------------------------------------------------*/
/* CIPApp_getCell															 */
/*---------------------------------------------------------------------------*/
CIPAppCell* CIPApp_getCell(CIPAppHandle appHandleID,
									int cellIndex,
									DWORD	eventID_Type)	/*return:cellIndex*/
{
	if( eventID_Type == CIPAPP_EVENTID_TYPE_EXPMSG )
	{
		return( &( gAppHandleParam[appHandleID].handleParam.shmem->cells_exp[cellIndex] ) );
	}
	else if( eventID_Type == CIPAPP_EVENTID_TYPE_NORMAL )
	{
		return( &( gAppHandleParam[appHandleID].handleParam.shmem->cells_norm[cellIndex] ) );
	}
	else if( eventID_Type == CIPAPP_EVENTID_TYPE_APPSRV )
	{
		return( &( gAppHandleParam[appHandleID].handleParam.shmem->cells_appSrv[cellIndex] ) );
	}
	else
	{
		/* Error */
		CHECKPOINT;
		return		(CIPAppCell*) APP_DATA_NOTUSECODE;
	}
}

/*---------------------------------------------------------------------------*/
/* CIPApp_releaseReceivedCell												 */
/*---------------------------------------------------------------------------*/
BOOL CIPApp_releaseReceivedCell(
	CIPAppHandle appHandleID,
	DWORD	eventID_Type
)
{
	int cellIndex;

	cellIndex = CIPApp_getReceivedCell( gAppHandleParam[appHandleID].handleParam.thisApp ,eventID_Type);

	if ( cellIndex == APP_DATA_NOTUSECODE )
	{
		/*NO Receive Data*/
		return( TRUE );
	}
	FgwShmem_lock( gAppHandleParam[appHandleID].handleParam.shmemHandle );
	{
		if( eventID_Type == CIPAPP_EVENTID_TYPE_EXPMSG )
		{
			gAppHandleParam[appHandleID].handleParam.thisApp->receiveCells_exp =  gAppHandleParam[appHandleID].handleParam.shmem->cells_exp[cellIndex].next;
			__Cell_putFree( gAppHandleParam[appHandleID].handleParam.shmem, cellIndex, eventID_Type );
		}
		else if( eventID_Type == CIPAPP_EVENTID_TYPE_NORMAL )
		{

			gAppHandleParam[appHandleID].handleParam.thisApp->receiveCells_norm =  gAppHandleParam[appHandleID].handleParam.shmem->cells_norm[cellIndex].next;
			__Cell_putFree( gAppHandleParam[appHandleID].handleParam.shmem, cellIndex, eventID_Type );
		}
		else if( eventID_Type == CIPAPP_EVENTID_TYPE_APPSRV )
		{
			gAppHandleParam[appHandleID].handleParam.thisApp->receiveCells_appSrv =  gAppHandleParam[appHandleID].handleParam.shmem->cells_appSrv[cellIndex].next;
			__Cell_putFree( gAppHandleParam[appHandleID].handleParam.shmem, cellIndex, eventID_Type );
		}
		else
		{
			/* Error */
			CHECKPOINT;
			FgwShmem_unlock( gAppHandleParam[appHandleID].handleParam.shmemHandle );
			return( FALSE );
		}
	}
	FgwShmem_unlock( gAppHandleParam[appHandleID].handleParam.shmemHandle );

	return( TRUE );
}

/*---------------------------------------------------------------------------*/
/* CIPApp_recvCellWithoutRelease											 */
/*---------------------------------------------------------------------------*/
int CIPApp_recvCellWithoutRelease(				/* return: cellIndex */
									CIPAppHandle	appHandleID,
									DWORD			timeoutMilisec,
									DWORD			eventID_Type,
									BOOL			isExternalApp
)
{
	int 			cellIndex;
	BOOL			enableTimeout = FALSE;
	mqd_t			queueID = -1;
	error_code 		status = -1;
	INT32			maxMsgSize = 0;
	void*			buf = NULL;

	if( ( eventID_Type != CIPAPP_EVENTID_TYPE_EXPMSG )
		&& ( eventID_Type != CIPAPP_EVENTID_TYPE_NORMAL )
		&& ( eventID_Type != CIPAPP_EVENTID_TYPE_APPSRV ) )
	{
		/* Error */
		CHECKPOINT;
		return( APP_DATA_NOTUSECODE );
	}

	if( eventID_Type == CIPAPP_EVENTID_TYPE_EXPMSG )
	{
		if(isExternalApp)
		{
			queueID = gAppHandleParam[appHandleID].handleParam.thisApp->expmsg_receive.id;
			maxMsgSize = gAppHandleParam[appHandleID].handleParam.thisApp->expmsg_receive.maxMsgSize;
			buf = gAppHandleParam[appHandleID].handleParam.thisApp->expmsg_receive.buf;
		}
		else
		{
			queueID = gAppHandleParam[appHandleID].handleParam.thisApp->expmsg_send.id;
			maxMsgSize = gAppHandleParam[appHandleID].handleParam.thisApp->expmsg_send.maxMsgSize;
			buf = gAppHandleParam[appHandleID].handleParam.thisApp->expmsg_send.buf;
		}
	}
	else if( eventID_Type == CIPAPP_EVENTID_TYPE_NORMAL )
	{
		if(isExternalApp)
		{
			queueID = gAppHandleParam[appHandleID].handleParam.thisApp->normal_receive.id;
			maxMsgSize = gAppHandleParam[appHandleID].handleParam.thisApp->normal_receive.maxMsgSize;
			buf = gAppHandleParam[appHandleID].handleParam.thisApp->normal_receive.buf;
		}
		else
		{
			queueID = gAppHandleParam[appHandleID].handleParam.thisApp->normal_send.id;
			maxMsgSize = gAppHandleParam[appHandleID].handleParam.thisApp->normal_send.maxMsgSize;
			buf = gAppHandleParam[appHandleID].handleParam.thisApp->normal_send.buf;
		}
	}
	else
	{
		// eventID_Type == CIPAPP_EVENTID_TYPE_APPSRV
		if(isExternalApp)
		{
			queueID = gAppHandleParam[appHandleID].handleParam.thisApp->appSrv_receive.id;
			maxMsgSize = gAppHandleParam[appHandleID].handleParam.thisApp->appSrv_receive.maxMsgSize;
			buf = gAppHandleParam[appHandleID].handleParam.thisApp->appSrv_receive.buf;
		}
		else
		{
			queueID = gAppHandleParam[appHandleID].handleParam.thisApp->appSrv_send.id;
			maxMsgSize = gAppHandleParam[appHandleID].handleParam.thisApp->appSrv_send.maxMsgSize;
			buf = gAppHandleParam[appHandleID].handleParam.thisApp->appSrv_send.buf;
		}
	}

	/* Has timeout check */
	if ( timeoutMilisec != INFINITE && timeoutMilisec != 0)
	{
		enableTimeout = TRUE;
	}

#ifdef MEASURE_ALARM_EV_WAIT_PERIOD
	struct timeval tv;
	gettimeofday(&tv, NULL);
	printf("Event Wait Start Time (%ld.%03ld)\n\n", tv.tv_sec%100000, tv.tv_usec );
#endif

	if(enableTimeout)
	{
		time_t seconds = timeoutMilisec / 1000;
		long nsec = timeoutMilisec * 1000000; /* msec -> nsec */
		struct timespec ts;
		clock_gettime( CLOCK_REALTIME, &ts );
		if( seconds < 1 )
		{
			ts.tv_nsec += nsec;
		}
		else
		{
			ts.tv_sec += seconds;
		}
		status = mq_timedreceive( queueID, buf, maxMsgSize, NULL, &ts );
	}
	else
	{
		status = mq_receive( queueID, buf, maxMsgSize, NULL );
	}

	if ((int)status > 0)
	{
		status = 0;
	}

	if ( status != SUCCESS )
	{
		/* timeout */
		CHECKPOINT;
		return APP_DATA_NOTUSECODE;
	}

	cellIndex = CIPApp_getReceivedCell( gAppHandleParam[appHandleID].handleParam.thisApp, eventID_Type );
	return cellIndex;
}

/*---------------------------------------------------------------------------*/
/* CIPApp_sendData															 */
/*---------------------------------------------------------------------------*/
BOOL CIPApp_sendData(
						CIPAppHandle	appHandleID,
						const DWORD 	appID,
						NA_MessageType* message,		/*in/out*/
						const IOVector* vector,
						const int		vectorCount,
						DWORD			eventID_Type,
						BOOL			isExternalApp
)
{
	CIPApp* peer;

	/*-----find peer entry-----*/
	peer = __findAppByAppID((CIPAppShmem*)gAppHandleParam[appHandleID].handleParam.shmem, appID);
	if ( peer == NULL )
	{

		/*-----peer not found-----*/
		mFgwError_pushPoint();
		return( FALSE );
	}
	FgwShmem_lock( gAppHandleParam[appHandleID].handleParam.shmemHandle );
	{
		int cellIndex;
		int byteSize;

		/*-----get free data-----*/
		cellIndex = __Cell_getFree(gAppHandleParam[appHandleID].handleParam.shmem,eventID_Type);
		if ( cellIndex == APP_DATA_NOTUSECODE )
		{
			/*ERROR*/
			FgwShmem_unlock( gAppHandleParam[appHandleID].handleParam.shmemHandle );
			return(FALSE);
		}

		/*-----stuff data-----*/
		message->appID	 = gAppHandleParam[appHandleID].handleParam.thisApp->appID;

		if( eventID_Type == CIPAPP_EVENTID_TYPE_EXPMSG )
		{
			byteSize = CIPAppCell_serializeData(
							&(gAppHandleParam[appHandleID].handleParam.shmem->cells_exp[cellIndex]),
							message,
							vector,
							vectorCount
					);
		}
		else if( eventID_Type == CIPAPP_EVENTID_TYPE_NORMAL )
		{

			byteSize = CIPAppCell_serializeData(
							&(gAppHandleParam[appHandleID].handleParam.shmem->cells_norm[cellIndex]),
							message,
							vector,
							vectorCount
					);

		}

		else if( eventID_Type == CIPAPP_EVENTID_TYPE_APPSRV )
		{
			byteSize = CIPAppCell_serializeData(
							&(gAppHandleParam[appHandleID].handleParam.shmem->cells_appSrv[cellIndex]),
							message,
							vector,
							vectorCount
					);
		}
		else
		{
			/* Error */
			CHECKPOINT;
			FgwShmem_unlock( gAppHandleParam[appHandleID].handleParam.shmemHandle );
			return(FALSE);
		}

		if( byteSize == 0 )
		{
			CHECKPOINT;
			__Cell_putFree(gAppHandleParam[appHandleID].handleParam.shmem, cellIndex,eventID_Type);
			FgwShmem_unlock( gAppHandleParam[appHandleID].handleParam.shmemHandle );
			return(FALSE);
		}

		/*-----put data on peer-----*/
		CIPApp_putReceiveQueue(gAppHandleParam[appHandleID].handleParam.shmem, peer, cellIndex ,eventID_Type);

		/*-----send event to peer-----*/
		{
			error_code status;

			if( eventID_Type == CIPAPP_EVENTID_TYPE_EXPMSG )
			{
				mess_t				msg = { 1 };
				size_t				length = 0;

				if(isExternalApp)
				{
#ifdef NB_V1
					status = mq_send( gAppHandleParam[appHandleID].handleParam.thisApp->expmsg_send.id, (const char*)&msg, length, NULL );
#else
					status = mq_send( gAppHandleParam[appHandleID].handleParam.thisApp->expmsg_send.id, &msg, length, NULL );
#endif
				}
				else
				{
					status = mq_send( gAppHandleParam[appHandleID].handleParam.thisApp->expmsg_receive.id, (const char*)&msg, length, NULL );
				}

			}
			else if( eventID_Type == CIPAPP_EVENTID_TYPE_NORMAL )
			{
				mess_t				msg = { 1 };
				size_t				length = 0;

				if(isExternalApp)
				{
					status = mq_send( gAppHandleParam[appHandleID].handleParam.thisApp->normal_send.id, (const char*)&msg, length, NULL );
				}
				else
				{
					status = mq_send( gAppHandleParam[appHandleID].handleParam.thisApp->normal_receive.id, (const char*)&msg, length, NULL );
				}

			}
			else if( eventID_Type == CIPAPP_EVENTID_TYPE_APPSRV )
			{
				mess_t				msg = { 1 };
				size_t				length = 0;

				if(isExternalApp)
				{
					status = mq_send( gAppHandleParam[appHandleID].handleParam.thisApp->appSrv_send.id, (const char*)&msg, length, NULL );
				}
				else
				{
					status = mq_send( gAppHandleParam[appHandleID].handleParam.thisApp->appSrv_receive.id, (const char*)&msg, length, NULL );
				}

			}
			else
			{

				/* Error */
				CHECKPOINT;
				FgwShmem_unlock( gAppHandleParam[appHandleID].handleParam.shmemHandle );
				return(FALSE);
			}
			if ( status > 0 )
			{
				CHECKPOINT;
				mFgwError_pushOsError();
				__Cell_putFree(gAppHandleParam[appHandleID].handleParam.shmem, cellIndex,eventID_Type);

				FgwShmem_unlock( gAppHandleParam[appHandleID].handleParam.shmemHandle );
				return(FALSE);
			}
		}
	}
	FgwShmem_unlock( gAppHandleParam[appHandleID].handleParam.shmemHandle );
	return( TRUE );
}

/*---------------------------------------------------------------------------*/
/* CIPApp_receiveData														 */
/*---------------------------------------------------------------------------*/
int CIPApp_receiveData( 			/* Return: Receive data byte(size) */
	CIPAppHandle	appHandleID,
	NA_MessageType* na_msg,
	BYTE*			data,
	const int		dataByteSize,
	DWORD			timeoutMilisec,
	DWORD			eventID_Type
)
{
	int cellIndex;
	int receiveByteSize = 0;
	BYTE* receiveDataPtr;

	/*-----wait receiving data-----*/
	cellIndex = CIPApp_recvCellWithoutRelease( appHandleID, timeoutMilisec, eventID_Type, TRUE );

	if ( cellIndex == APP_DATA_NOTUSECODE)
	{
		/*NO Receive Data*/
		CHECKPOINT;
		return( APP_DATA_NOTUSECODE );
	}

	/*-----get received data-----*/
	if ( (dataByteSize > 0) && (data != NULL))
	{

		if( eventID_Type == CIPAPP_EVENTID_TYPE_EXPMSG )
		{
			receiveDataPtr = gAppHandleParam[appHandleID].handleParam.shmem->cells_exp[cellIndex].data;
			receiveByteSize = gAppHandleParam[appHandleID].handleParam.shmem->cells_exp[cellIndex].dataByteSize;
		}
		else if( eventID_Type == CIPAPP_EVENTID_TYPE_NORMAL )
		{
			receiveDataPtr = gAppHandleParam[appHandleID].handleParam.shmem->cells_norm[cellIndex].data;
			receiveByteSize = gAppHandleParam[appHandleID].handleParam.shmem->cells_norm[cellIndex].dataByteSize;

		}
		else if( eventID_Type == CIPAPP_EVENTID_TYPE_APPSRV )
		{
			receiveDataPtr = gAppHandleParam[appHandleID].handleParam.shmem->cells_appSrv[cellIndex].data;
			receiveByteSize = gAppHandleParam[appHandleID].handleParam.shmem->cells_appSrv[cellIndex].dataByteSize;
		}
		else
		{

			/* Error */
			CHECKPOINT;
			return( APP_DATA_NOTUSECODE );
		}
		if( receiveByteSize > dataByteSize )
		{

			/* Error */
			CHECKPOINT;
			return( APP_DATA_NOTUSECODE );
		}
		memcpy(na_msg, receiveDataPtr, sizeof(*na_msg));
		receiveDataPtr += sizeof(*na_msg);
		memcpy(data, receiveDataPtr, receiveByteSize);
	}

	/*-----release received Cell-----*/
	CIPApp_releaseReceivedCell( appHandleID ,eventID_Type );

	return( receiveByteSize - sizeof(*na_msg) );
}

#if 0	// nobody calls it
/*---------------------------------------------------------------------------*/
/* CIPApp_getAppIndex														 */
/*---------------------------------------------------------------------------*/
int CIPApp_getAppIndex(
	CIPAppHandle appHandleID
	)
{
	if ( gAppHandleParam[appHandleID].fUse == FALSE )
	{
		return APP_DATA_NOTUSECODE;
	}
	return gAppHandleParam[appHandleID].handleParam.thisApp - gAppHandleParam[appHandleID].handleParam.shmem->apps;
}
#endif

/*---------------------------------------------------------------------------*/
/* cipApp_receiveResponseUCMM												 */
/*---------------------------------------------------------------------------*/
int cipApp_receiveResponseUCMM( 	/* Return : received response data size(byte) */
	CIPAppHandle		appHandleID,
	DWORD*				messageID,
	DWORD				receiveDataBufferByteSize,
	BYTE*				receiveData,
	DWORD				timeoutMilisec, 	/* Timeout period(ms)						*/
	DWORD				*api_Status
)
{
	NA_MessageType					na_msg;
	DWORD							receiveDataBuffer[ 512 ] = {0};
	int 							receiveDataSize;
	CIPResponseSendExplicitHeader*	responseParam;

	receiveDataSize = CIPApp_receiveData( appHandleID, &na_msg, (BYTE*)receiveDataBuffer, sizeof( receiveDataBuffer ), timeoutMilisec, CIPAPP_EVENTID_TYPE_NORMAL );
	if( receiveDataSize <= 0 )
	{
		/* receive error */
		CHECKPOINT;
		*api_Status = AP_MESSAGE_TIMEOUT;
	}
	else
	{

		if( na_msg.iSrvcode == ( NSID_NAU_MESSAGE_SEND_EXIST_CONFIRM | NA_RSP_MSG_FLG ) )
		{
			/*-----NA_SendMsgParamType-----------*/
			*messageID		  = ( (CIPResponseSendUCMMNaParam *)receiveDataBuffer )->param.lAppHandle;
			responseParam	  = (CIPResponseSendExplicitHeader *)( (BYTE*)receiveDataBuffer + sizeof( CIPResponseSendUCMMNaParam ) );
			receiveDataSize   -= ( sizeof( CIPResponseSendUCMMNaParam ) + 4 );

			if( receiveDataSize > 0 )
			{
				if( receiveDataSize <= receiveDataBufferByteSize )
				{
					memcpy( receiveData, (const void*)&responseParam->header, receiveDataSize );
					*api_Status = na_msg.iRespsts;
				}
				else
				{
					receiveDataSize = -1;
					*api_Status = AP_RESOURCES_UNAVAILABLE;
				}
			}
		}
		else
		{
			receiveDataSize = -1;
			*api_Status = AP_INVALID_RESPONSE_RECEIVED;
		}

	}
	return( receiveDataSize );
}

/*---------------------------------------------------------------------------*/
/* cipApp_receiveResponseOpenMessage										 */
/*---------------------------------------------------------------------------*/
int cipApp_receiveResponseOpenMessage(	/* Return : received response data size(byte)*/
	CIPAppHandle		appHandleID,
	DWORD*				messageID,
	DWORD				receiveDataBufferByteSize,
	BYTE*				receiveData,
	DWORD				timeoutMilisec,
	WORD				*connectionID,
	DWORD				*api_Status
)
{
	NA_MessageType					na_msg;
	DWORD							receiveDataBuffer[ 512 ] = {0};
	int 							receiveDataSize;
	CIPResponseSendExplicitHeader*	responseParam;
	CIPResponseOpenClass3NaParam*	responseOpenParam;

	receiveDataSize = CIPApp_receiveData( appHandleID, &na_msg, (BYTE*)receiveDataBuffer, sizeof( receiveDataBuffer ), timeoutMilisec, CIPAPP_EVENTID_TYPE_NORMAL );

	if( receiveDataSize <= 0 )
	{
		/* receive error */
		CHECKPOINT;
		*api_Status = AP_MESSAGE_TIMEOUT;
	}
	else
	{

		/*-----NA_C3ConnectionOpenParamType-----------*/
		if( na_msg.iSrvcode == (UINT16)( NSID_CLASS3_CONNECTION_OPEN | NA_RSP_MSG_FLG ) )
		{
			responseOpenParam = (CIPResponseOpenClass3NaParam *)receiveDataBuffer;
			*messageID		  = responseOpenParam->param.lAppHandle;
			*connectionID	  = responseOpenParam->param.iConnectionHandle;
			receiveDataSize  -= sizeof( CIPResponseOpenClass3NaParam );
		}
		else
		{
			/* Bad response */
			CHECKPOINT;
			receiveDataSize = -1;
			*api_Status = AP_INVALID_RESPONSE_RECEIVED;
		}
	}
	/*-----Response Explicit Message-----*/
	if( receiveDataSize > 0 )
	{
		responseParam		  = (CIPResponseSendExplicitHeader *)( responseOpenParam + 1 );
		receiveDataSize 	 -= 4;
		if( receiveDataSize <= receiveDataBufferByteSize )
		{
			memcpy( receiveData, (const void*)&responseParam->header, receiveDataSize );
			*api_Status = na_msg.iRespsts;
		}
		else
		{
			receiveDataSize = -1;
			*api_Status = AP_RESOURCES_UNAVAILABLE;
		}
	}

	return( receiveDataSize );
}

/*---------------------------------------------------------------------------*/
/* cipApp_receiveResponseCloseMessage										 */
/*---------------------------------------------------------------------------*/
int cipApp_receiveResponseCloseMessage( /* Return : received response data size(byte) */
	CIPAppHandle		appHandleID,
	DWORD*				messageID,
	DWORD				receiveDataBufferByteSize,
	BYTE*				receiveData,
	DWORD				timeoutMilisec,
	WORD				*connectionID,
	DWORD				*api_Status
)
{
	NA_MessageType					na_msg;
	DWORD							receiveDataBuffer[ 512 ] = {0};
	int 							receiveDataSize;
	CIPResponseSendExplicitHeader*	responseParam;
	CIPResponseCloseClass3NaParam*	responseCloseParam;

	receiveDataSize = CIPApp_receiveData( appHandleID, &na_msg, (BYTE*)receiveDataBuffer, sizeof( receiveDataBuffer ), timeoutMilisec, CIPAPP_EVENTID_TYPE_NORMAL );
	if( receiveDataSize <= 0 )
	{
		/* receive error */
		CHECKPOINT;
		*api_Status = AP_MESSAGE_TIMEOUT;
	}
	else
	{
		/*-----NA_C3ConnectionCloseParamType-----------*/
		if( na_msg.iSrvcode == (UINT16)( NSID_CLASS3_CONNECTION_CLOSE | NA_RSP_MSG_FLG ) )
		{
			responseCloseParam = (CIPResponseCloseClass3NaParam *)receiveDataBuffer;
			*messageID		   = responseCloseParam->param.lAppHandle;
			*connectionID	   = responseCloseParam->param.iConnectionHandle;
			receiveDataSize   -= sizeof( CIPResponseCloseClass3NaParam );
		}
		else
		{
			/* Bad response */
			CHECKPOINT;
			receiveDataSize = -1;
			*api_Status = AP_INVALID_RESPONSE_RECEIVED;
		}
	}
	/*-----Response Explicit Message-----*/
	if( receiveDataSize > 0 )
	{
		responseParam		  = (CIPResponseSendExplicitHeader *)( responseCloseParam + 1 );
		receiveDataSize 	 -= 4;
		if( receiveDataSize <= receiveDataBufferByteSize )
		{
			memcpy( receiveData, (const void*)&responseParam->header, receiveDataSize );
			*api_Status = na_msg.iRespsts;
		}
		else
		{
			receiveDataSize = -1;
			*api_Status = AP_RESOURCES_UNAVAILABLE;
		}
	}
	return( receiveDataSize );
}

/*****************************************************************************/
/* CIP Application Interface Pablic Services								 */
/*****************************************************************************/
/*---------------------------------------------------------------------------*/
/* CIPApp_new																 */
/*---------------------------------------------------------------------------*/
CIPAppHandle CIPApp_new(
	const char* appName,
	CIPApp_cipcoreVersion*	requestVersion
)
{
	int 	appHandleID =0;

	appHandleID = CIPApp_new_impl( appName, requestVersion, TRUE );

	return( appHandleID );
}

/*---------------------------------------------------------------------------*/
/* CIPApp_new																 */
/*---------------------------------------------------------------------------*/
CIPAppHandle CIPApp_new_impl(
	const char* 			appName,
	CIPApp_cipcoreVersion*	requestVersion,
	BOOL					isExternalApp
)
{
	int 	iNameCnt = 0;
	int 	appHandleID =0;
	DWORD	appID = 0;
	CIPApp* app;

	/* Argument check */
	if( ( appName == NULL ) || ( requestVersion == NULL) )
	{
		/* Error */
		mFgwError_pushPoint();
		CHECKPOINT;
		return( APP_DATA_NOTUSECODE );
	}

	/*app name check*/
	while( appName[ iNameCnt ] )
	{
		iNameCnt++;
	}

	if( (iNameCnt > CIPAPP_MAX_APP_NAMESIZE ) || ( iNameCnt < 1 ) )
	{
		/* Error */
		mFgwError_pushPoint();
		CHECKPOINT;
		return( APP_DATA_NOTUSECODE );
	}

	/*** Caution! below code is not "thread safe" ***/
	/*** We need to revise this code.			  ***/
	/* Search Free AppHandle */
	while( gAppHandleParam[appHandleID].fUse == TRUE )
	{
		appHandleID++;
		/*Free AppHandle None*/
		if(appHandleID == CIPAPP_MAX_APP_HANDLE_NUM)
		{
			/*Error*/
			mFgwError_pushPoint();
			CHECKPOINT;
			return( APP_DATA_NOTUSECODE );
		}
	}
	gAppHandleParam[appHandleID].fUse = TRUE;
	/*** Caution! above code is not "thread safe" ***/
	/*** We need to revise this code.			  ***/

	/*semaphore init*/
#ifdef USE_API_EXCLUSIVE
	cipApp_initSemaphore(&(gAppHandleParam[appHandleID]));
#endif

	/*-----open Shmem-----*/
	 gAppHandleParam[appHandleID].handleParam.shmemHandle = CIPShmem_new();
	  
	if ( gAppHandleParam[appHandleID].handleParam.shmemHandle == NULL)
	{
		/*Error*/
		mFgwError_pushPoint();
		CHECKPOINT;
		gAppHandleParam[appHandleID].fUse = FALSE;
		/*semaphore term*/
#ifdef USE_API_EXCLUSIVE
		cipApp_termSemaphore(&(gAppHandleParam[appHandleID]));
#endif
		return( APP_DATA_NOTUSECODE );
	}

	/*-----stuff App Handle data-----*/
	gAppHandleParam[appHandleID].handleParam.shmem = (CIPAppShmem*)(gAppHandleParam[appHandleID].handleParam.shmemHandle->baseAddr->data);

	/*-----add this App on Shmem-----*/
	FgwShmem_lock( gAppHandleParam[appHandleID].handleParam.shmemHandle );
	{
		appID = _selectAppId((CIPAppShmem*)gAppHandleParam[appHandleID].handleParam.shmem);
		gAppHandleParam[appHandleID].handleParam.thisApp = CIPApp_add((CIPAppShmem*)gAppHandleParam[appHandleID].handleParam.shmem,
																			appName,
																			appID,
																			iNameCnt,
																			isExternalApp
																			);
		if(gAppHandleParam[appHandleID].handleParam.thisApp != NULL)
		{
			gAppHandleParam[appHandleID].handleParam.shmem->appCnt++;

			/* Set Request Version */
			app = gAppHandleParam[appHandleID].handleParam.thisApp;
			app->coreVersion.major = requestVersion->major;
			app->coreVersion.minor = requestVersion->minor;
		}
	}
	FgwShmem_unlock( gAppHandleParam[appHandleID].handleParam.shmemHandle );

	if (gAppHandleParam[appHandleID].handleParam.thisApp == NULL )
	{
		mFgwError_pushPoint();
		CIPShmem_delete( gAppHandleParam[appHandleID].handleParam.shmemHandle );
		CHECKPOINT;
		gAppHandleParam[appHandleID].fUse = FALSE;
		/*semaphore term*/
#ifdef USE_API_EXCLUSIVE
		cipApp_termSemaphore(&(gAppHandleParam[appHandleID]));
#endif
		return( APP_DATA_NOTUSECODE );
	}

	/*----- Init MessageParamArray Semaphore -----*/
	if( gAppMessageParam.init == FALSE )
	{
		cipApp_initSemaphore( &(gAppMessageParam) );
		gAppMessageParam.init = TRUE;
	}

	return( appHandleID );
}

/*---------------------------------------------------------------------------*/
/* CIPApp_delete															 */
/*---------------------------------------------------------------------------*/
BOOL CIPApp_delete( CIPAppHandle appHandleID )
{
	BOOL fResult;

	/*AppHandleID check*/
	if( ( appHandleID < 0 ) || ( appHandleID >= CIPAPP_MAX_APP_HANDLE_NUM ) || ( gAppHandleParam[appHandleID].fUse == FALSE ) )
	{
		return( FALSE );
	}

	FgwShmem_lock( gAppHandleParam[appHandleID].handleParam.shmemHandle );
	{
		fResult = CIPApp_remove( gAppHandleParam[appHandleID].handleParam.thisApp );
		if(fResult)
		{
			gAppHandleParam[appHandleID].handleParam.shmem->appCnt--;
		}
	}
	FgwShmem_unlock( gAppHandleParam[appHandleID].handleParam.shmemHandle );

	if(!fResult)
	{
		return( FALSE );
	}

	CIPShmem_delete( gAppHandleParam[appHandleID].handleParam.shmemHandle );

	gAppHandleParam[appHandleID].fUse = FALSE;
	/*semaphore term*/
#ifdef USE_API_EXCLUSIVE
	cipApp_termSemaphore(&(gAppHandleParam[appHandleID]));
#endif
	/*----- Term MessageParamArray Semaphore -----*/
	if( gAppMessageParam.init != FALSE )
	{
		cipApp_termSemaphore( &(gAppMessageParam) );
		memset( &(gAppMessageParam.lock), 0, sizeof(semaphore) );
		gAppMessageParam.init = FALSE;
	}
	return( TRUE );
}


/*---------------------------------------------------------------------------*/
/* CIPApp_getAppIDByName													 */
/*---------------------------------------------------------------------------*/
DWORD CIPApp_getAppIDByName(			/*return:appID*/
	CIPAppHandle appHandleID,
	const char* appName
	)
{
	CIPApp* app;
	int index;

	/* appHandleID check */
	if( ( appHandleID < 0 ) || ( appHandleID >= CIPAPP_MAX_APP_HANDLE_NUM ) || ( gAppHandleParam[appHandleID].fUse == FALSE ) )
	{
		mFgwError_pushPoint();
		CHECKPOINT;
		return( APP_DATA_NOTUSECODE );
	}


	/*----- Argument check -----*/
	if(appName == NULL)
	{
		mFgwError_pushPoint();
		CHECKPOINT;
		gAppHandleParam[appHandleID].handleParam.responsestatus = AP_INVALID_PARAM;

		return( APP_DATA_NOTUSECODE );
	}

	FgwShmem_lock( gAppHandleParam[appHandleID].handleParam.shmemHandle );
	
	/* serch appID*/
	app = gAppHandleParam[appHandleID].handleParam.shmem->apps;

	for( index = 0; index < mGetArrayMaxIndex(gAppHandleParam[appHandleID].handleParam.shmem->apps);app++, index++ )
	{
		if ( ! app->isUse )
		{
			continue;
		}
		if ( ! strcmp(appName, app->appName) )
		{
			FgwShmem_unlock( gAppHandleParam[appHandleID].handleParam.shmemHandle );
			gAppHandleParam[appHandleID].handleParam.responsestatus = NA_SUCCESS;

			return( app->appID );
		}
	}

	mFgwError_pushPoint();
	CHECKPOINT;
	gAppHandleParam[appHandleID].handleParam.responsestatus = AP_INVALID_PARAM;

	FgwShmem_unlock( gAppHandleParam[appHandleID].handleParam.shmemHandle );

	return( APP_DATA_NOTUSECODE );
}

#if 0	// nobody calls it
/*---------------------------------------------------------------------------*/
/* CIPApp_enumApplications													 */
/*---------------------------------------------------------------------------*/
int CIPApp_enumApplications(CIPAppHandle			appHandleID,
							DWORD					appListNum,
							CIPAppSpecificType* 	cipApplicationList
							)
{
	int 	iAppCnt = 0;
	int 	index;
	CIPApp* app;

	/* appHandleID check */
	if( ( appHandleID < 0 ) || ( appHandleID >= CIPAPP_MAX_APP_HANDLE_NUM ) || ( gAppHandleParam[appHandleID].fUse == FALSE ) )
	{
		mFgwError_pushPoint();
		CHECKPOINT;
		return( APP_DATA_NOTUSECODE );
	}

#ifdef USE_API_EXCLUSIVE
	/*----- Get Semaphore -----*/
	cipApp_lockSemaphore( &(gAppHandleParam[appHandleID]) );
	{
#endif
		/*----- Argument check -----*/
		if( cipApplicationList == NULL )
		{
			mFgwError_pushPoint();
			CHECKPOINT;
			gAppHandleParam[appHandleID].handleParam.responsestatus = AP_INVALID_PARAM;

#ifdef USE_API_EXCLUSIVE
			/*----- put Semaphore -----*/
			cipApp_unlockSemaphore( &(gAppHandleParam[appHandleID]) );
#endif
			return( APP_DATA_NOTUSECODE );
		}

		/*get application data*/
		FgwShmem_lock( gAppHandleParam[appHandleID].handleParam.shmemHandle );

		app = gAppHandleParam[appHandleID].handleParam.shmem->apps;
		iAppCnt = gAppHandleParam[appHandleID].handleParam.shmem->appCnt;

		if( appListNum == 0 )
		{
			gAppHandleParam[appHandleID].handleParam.responsestatus = NA_SUCCESS;
		}
		else if( iAppCnt <= appListNum )
		{
			for( index = 0; index < mGetArrayMaxIndex(gAppHandleParam[appHandleID].handleParam.shmem->apps);app++, index++)
			{
				if ( app->isUse )
				{
					cipApplicationList->appID = app->appID;
					memcpy( cipApplicationList->className, app->appName, CIPAPP_MAX_APP_NAMESIZE );
					cipApplicationList->version.major = app->coreVersion.major;
					cipApplicationList->version.minor = app->coreVersion.minor;
					cipApplicationList++;
				}
			}
			gAppHandleParam[appHandleID].handleParam.responsestatus = NA_SUCCESS;
		}
		else
		{
			gAppHandleParam[appHandleID].handleParam.responsestatus = AP_RESOURCES_UNAVAILABLE;
		}
		FgwShmem_unlock( gAppHandleParam[appHandleID].handleParam.shmemHandle );

		gAppHandleParam[appHandleID].handleParam.responsestatus = NA_SUCCESS;
#ifdef USE_API_EXCLUSIVE
	}
	/*----- put Semaphore -----*/
	cipApp_unlockSemaphore( &(gAppHandleParam[appHandleID]) );
#endif
	return(iAppCnt);
}
#endif

/*---------------------------------------------------------------------------*/
/* CIPApp_enumCIPCoreSupportVersion 										 */
/*---------------------------------------------------------------------------*/
int CIPApp_enumCIPCoreSupportVersion(DWORD	supportVersionListNum,
									CIPApp_cipcoreVersion*	supportVersionList
									)
{
	CIPAppHandle					appHandleID = APP_DATA_NOTUSECODE;
	CIPApp_cipcoreVersion			requestVersion;
	NA_MessageType					na_msg = {0};
	CIPResponseVerListheader*		resGetVerListParam;
	DWORD							timeoutMilisec = 5000;
	BOOL							fSendResult = TRUE;
	BOOL							fRet = TRUE;
	IOVector						vector[5];
	int 							vectorCount = 0;
	int 							receiveDataSize = 0;
	int 							receiveVerListNum = 0;
	DWORD							receiveDataBuffer[ 512 ] = {0};
	CIPApp_cipcoreVersion*			responseData;

	/*----- Argument check -----*/
	if( supportVersionList == NULL )
	{
		/* Error */
		return(APP_DATA_NOTUSECODE);
	}

	/*----- get new apphandle -----*/
	requestVersion.major = CIPCORE_MAJOR_REVISION;
	requestVersion.minor = CIPCORE_MINOR_REVISION;

	appHandleID = CIPApp_new( "GetVersionWorkTask" , &requestVersion );
	if( appHandleID < 0 )
	{
		/* Error */
		return(APP_DATA_NOTUSECODE);
	}
#ifdef USE_API_EXCLUSIVE
	/*----- Get Semaphore -----*/
	cipApp_lockSemaphore( &(gAppHandleParam[appHandleID]) );
	{
#endif
		/*----- send request -----*/

		na_msg.iSrvcode = (UINT16)NSID_GET_CORE_VERSION_REQUEST;
		na_msg.appID = gAppHandleParam[appHandleID].handleParam.thisApp->appID;

		fSendResult = CIPApp_sendData(appHandleID,
									CIPApp_getAppIDByName( appHandleID, "NA_TASK" ),
									&na_msg,
									vector,
									vectorCount,
									CIPAPP_EVENTID_TYPE_NORMAL,
									TRUE );
		if(fSendResult == FALSE)
		{
			/* Error */
			fRet = FALSE;
			receiveVerListNum = -1;
		}

		/*----- receive Response -----*/
		if(fRet)
		{
			receiveDataSize = CIPApp_receiveData( appHandleID,
												&na_msg,
												(BYTE*)receiveDataBuffer,
												sizeof( receiveDataBuffer ),
												timeoutMilisec,
												CIPAPP_EVENTID_TYPE_NORMAL );
			if(receiveDataSize < 0)
			{
				/* Error */
				fRet = FALSE;
				receiveVerListNum = -1;
			}
		}

		/*----- response service code check -----*/
		if(fRet)
		{
			if( na_msg.iSrvcode != (UINT16)( NSID_GET_CORE_VERSION_REQUEST | NA_RSP_MSG_FLG ))
			{
				/* Error */
				fRet = FALSE;
				receiveVerListNum = -1;
			}
		}

		/*----- get NA_Status -----*/
		if(fRet)
		{
			if( na_msg.iRespsts != NA_SUCCESS)
			{
				/* Error */
				fRet = FALSE;
				receiveVerListNum = -1;
			}
		}

		/*----- get VerListData -----*/
		if(fRet)
		{
			resGetVerListParam = (CIPResponseVerListheader *)receiveDataBuffer;
			receiveVerListNum = resGetVerListParam->listMemberNum;
			responseData = (CIPApp_cipcoreVersion*)( resGetVerListParam + 1 );

			if( receiveVerListNum <= supportVersionListNum )
			{
				memcpy( supportVersionList,
						responseData,
						receiveVerListNum * sizeof( CIPApp_cipcoreVersion )
						);
			}
		}
#ifdef USE_API_EXCLUSIVE
	}
	/*----- put Semaphore -----*/
	cipApp_unlockSemaphore( &(gAppHandleParam[appHandleID]) );
#endif

	/*----- release apphandle -----*/
	if( appHandleID >= 0 )
	{
		CIPApp_delete(appHandleID);
	}

	return( receiveVerListNum );	/*return result*/
}

/*---------------------------------------------------------------------------*/
/* CIPApp_getCIPErrorStatus 												 */
/*---------------------------------------------------------------------------*/
DWORD  CIPApp_getCIPErrorStatus(CIPAppHandle	appHandleID)
{
	DWORD errStatus;

	/*----- handleID check -----*/
	if( ( appHandleID < 0 ) || ( appHandleID >= CIPAPP_MAX_APP_HANDLE_NUM ) || ( gAppHandleParam[appHandleID].fUse == FALSE ) )
	{
		/* Error (Bad Argument)*/
		errStatus = AP_GET_ERROR_STATUS_FAILED;
	}
	else
	{
#ifdef USE_API_EXCLUSIVE
		/*----- Get CIPApp_enumCIPCoreSupportVersion API Semaphore -----*/
		cipApp_lockSemaphore( &(gAppHandleParam[appHandleID]) );
#endif
		/*----- get Error Status -----*/
		errStatus = gAppHandleParam[appHandleID].handleParam.responsestatus;

		/*----- clear Error Status -----*/
		gAppHandleParam[appHandleID].handleParam.responsestatus = NA_SUCCESS;
#ifdef USE_API_EXCLUSIVE
		/*----- put CIPApp_enumCIPCoreSupportVersion API Semaphore -----*/
		cipApp_unlockSemaphore( &(gAppHandleParam[appHandleID]) );
#endif
	}

	/*----- return result -----*/
	return( errStatus );
}

#if 0	//nobody calls it
/*---------------------------------------------------------------------------*/
/* CIPApp_registerCIPObject 												 */
/*---------------------------------------------------------------------------*/
BOOL CIPApp_registerCIPObject(CIPAppHandle		appHandleID,
								const DWORD 	messageSize,
								const DWORD 	classID,
								const char* 	className )
{

	NA_MessageType		na_msg = {0};
	IOVector			vector[5];
	IOVector*			vectorPtr = vector;
	int 				vectorCount = 0;
	NA_AddObj3ParamType addObjectParam;
	int 				receiveDataSize = 0;
	DWORD				receiveDataBuffer[ 512 ] = {0};
	DWORD				timeoutMilisec = 5000;
	BOOL				fRet = TRUE;
	BOOL				fSendResult = TRUE;
	int 				iCount = 0;
	UINT16				srvCodeSave;
	const char* 		pbNameData;

	/*----- appHandleID check -----*/
	if( ( appHandleID < 0 ) || ( appHandleID >= CIPAPP_MAX_APP_HANDLE_NUM ) || ( gAppHandleParam[appHandleID].fUse == FALSE ) )
	{
		mFgwError_pushPoint();
		CHECKPOINT;
		return(FALSE);
	}
#ifdef USE_API_EXCLUSIVE
	/*----- Get API Semaphore -----*/
	cipApp_lockSemaphore( &(gAppHandleParam[appHandleID]) );
	{
#endif
		/*----- Argument check -----*/
		if(className == NULL)
		{
			mFgwError_pushPoint();
			CHECKPOINT;
			gAppHandleParam[appHandleID].handleParam.responsestatus = AP_INVALID_PARAM;
			fRet =	FALSE;
		}

		/* CIPCore MessageParam Set */
		if(fRet)
		{
			na_msg.iSrvcode = (UINT16)NSID_NAM_ADD_OBJECT3;
			na_msg.appID = gAppHandleParam[appHandleID].handleParam.thisApp->appID;

			/*Service Code Save (to Response Service Code check)*/
			srvCodeSave = na_msg.iSrvcode;

			/*add object param set*/
			addObjectParam.iClassId = classID;
			addObjectParam.lAppID	= gAppHandleParam[appHandleID].handleParam.thisApp->appID;
			if( messageSize == 0 )
			{
				addObjectParam.iMessageSize = CIPAPP_DEFAULT_MESSAGESIZE;
			}
			else
			{
				addObjectParam.iMessageSize = messageSize;
			}
			addObjectParam.iSrvcode = API_SID_RX_EXPLICIT3;

			/*Class Name Length calculate*/
			pbNameData = className;
			while( *pbNameData )
			{
				iCount++;
				pbNameData++;
			}

			if( ( iCount < 1 ) || ( MR_CLASS_NAME_LENGTH_MAX < iCount ) )
			{
				mFgwError_pushPoint();
				CHECKPOINT;
				fRet =	FALSE;
				gAppHandleParam[appHandleID].handleParam.responsestatus = MR_BAD_CLASSNAME_LENGTH;
			}
			else
			{
				addObjectParam.iClassNameLength = iCount;
				memcpy( &addObjectParam.abClassName[0], className, iCount );
			}
		}

		/*send request*/
		if(fRet)
		{
			/*add object param stored in vector[0]*/

			vectorPtr->iov_len = sizeof( addObjectParam );
			vectorPtr->iov_base = (void *)&addObjectParam;
			vectorPtr++;
			vectorCount++;

			/*send request to CIPCore(other API Event Use)*/
			fSendResult = CIPApp_sendData(	appHandleID,
											CIPApp_getAppIDByName(appHandleID, "NA_TASK"),
											&na_msg,
											vector,
											vectorCount,
											CIPAPP_EVENTID_TYPE_NORMAL );
			/*Check SendResult*/
			if(fSendResult == FALSE)
			{
				/* Error */
				mFgwError_pushPoint();
				CHECKPOINT;
				fRet =	FALSE;
				gAppHandleParam[appHandleID].handleParam.responsestatus = AP_REQUEST_SEND_ERROR;
			}
		}

		/*receive request response*/
		if(fRet){
			/*receive request response(other API Event Use)*/
			receiveDataSize = CIPApp_receiveData(	appHandleID,
													&na_msg,
													(BYTE*)receiveDataBuffer,
													sizeof( receiveDataBuffer ),
													timeoutMilisec,
													CIPAPP_EVENTID_TYPE_NORMAL );

			/*Check Recive DataSize*/
			if(receiveDataSize <= 0)
			{
				/* Error */
				mFgwError_pushPoint();
				CHECKPOINT;
				fRet =	FALSE;
				gAppHandleParam[appHandleID].handleParam.responsestatus = AP_RESPONSE_RECEIVE_ERROR;
			}
		}

		/*response service code check*/
		if(fRet){
			if( na_msg.iSrvcode != (UINT16)( srvCodeSave | NA_RSP_MSG_FLG ) )
			{
				/* Error */
				mFgwError_pushPoint();
				CHECKPOINT;
				fRet =	FALSE;
				gAppHandleParam[appHandleID].handleParam.responsestatus = AP_INVALID_RESPONSE_RECEIVED;
			}
		}

		/*get NA_Status*/
		if(fRet)
		{
			gAppHandleParam[appHandleID].handleParam.responsestatus = na_msg.iRespsts;
			if(  na_msg.iRespsts != NA_SUCCESS )
			{
				/* Error */
				mFgwError_pushPoint();
				CHECKPOINT;
				fRet =	FALSE;
			}
		}
#ifdef USE_API_EXCLUSIVE
	}
	/*----- put CIPApp_registerCIPObject API Semaphore -----*/
	cipApp_unlockSemaphore( &(gAppHandleParam[appHandleID]) );
#endif
	/*return result*/
	return(fRet);
}
#endif

#if 0	//nobody calls it
/*---------------------------------------------------------------------------*/
/* CIPApp_unregisterCIPObject												 */
/*---------------------------------------------------------------------------*/
BOOL CIPApp_unregisterCIPObject(CIPAppHandle appHandleID,
								const DWORD classID )
{
	NA_MessageType				na_msg = {0};
	NA_DelObjParamType			delObjectParam;
	IOVector					vector[5];
	IOVector*					vectorPtr = vector;
	int 						vectorCount = 0;
	int 						receiveDataSize = 0;
	DWORD						receiveDataBuffer[ 512 ] = {0};
	DWORD						timeoutMilisec = 5000;
	BOOL						fRet = TRUE;
	BOOL						fSendResult = TRUE;

	/* appHandleID check */
	if( ( appHandleID < 0 ) || ( appHandleID >= CIPAPP_MAX_APP_HANDLE_NUM ) || ( gAppHandleParam[appHandleID].fUse == FALSE ) )
	{
		/* Error */
		mFgwError_pushPoint();
		CHECKPOINT;
		return(FALSE);
	}
#ifdef USE_API_EXCLUSIVE
	/*----- Get Semaphore -----*/
	cipApp_lockSemaphore( &(gAppHandleParam[appHandleID]) );
	{
#endif
		/*----- request send -----*/
		na_msg.iSrvcode = (UINT16)NSID_NAM_DEL_OBJECT;
		na_msg.appID = gAppHandleParam[appHandleID].handleParam.thisApp->appID;
		delObjectParam.iClassId = classID;

		vectorPtr->iov_len = sizeof( delObjectParam );
		vectorPtr->iov_base = (void *)&delObjectParam;
		vectorPtr++;
		vectorCount++;


		fSendResult = CIPApp_sendData(	appHandleID,
										CIPApp_getAppIDByName(appHandleID, "NA_TASK"),
										&na_msg,
										vector,
										vectorCount,
										CIPAPP_EVENTID_TYPE_NORMAL );
		if(fSendResult == FALSE)
		{
			/* Error */
			fRet =	FALSE;
			gAppHandleParam[appHandleID].handleParam.responsestatus = AP_REQUEST_SEND_ERROR;

		}

		/*----- receive response -----*/
		if(fRet)
		{
			receiveDataSize = CIPApp_receiveData( appHandleID,
														&na_msg,
														(BYTE*)receiveDataBuffer,
														sizeof( receiveDataBuffer ),
														timeoutMilisec,
														CIPAPP_EVENTID_TYPE_NORMAL );
			if(receiveDataSize <= 0)
			{
				/* Error */
				gAppHandleParam[appHandleID].handleParam.responsestatus = AP_RESPONSE_RECEIVE_ERROR;
				fRet =	FALSE;
			}
		}

		/*----- response service code check -----*/
		if(fRet)
		{
			if( na_msg.iSrvcode != (UINT16)( NSID_NAM_DEL_OBJECT | NA_RSP_MSG_FLG ))
			{
				/* Error */
				fRet =	FALSE;
				gAppHandleParam[appHandleID].handleParam.responsestatus = AP_INVALID_RESPONSE_RECEIVED;
			}
		}

		/*----- get NA_Status -----*/
		if(fRet)
		{
			gAppHandleParam[appHandleID].handleParam.responsestatus = na_msg.iRespsts;
			if(na_msg.iRespsts != NA_SUCCESS)
			{
				/* Error */
				fRet =	FALSE;
			}
		}
#ifdef USE_API_EXCLUSIVE
	}
	/*----- put Semaphore -----*/
	cipApp_unlockSemaphore( &(gAppHandleParam[appHandleID]) );
#endif
	/*return result*/
	return(fRet);
}
#endif

#if 0	// nobody calls it
/*---------------------------------------------------------------------------*/
/* CIPApp_getCIPObjectClassIDByName 										 */
/*---------------------------------------------------------------------------*/
BOOL CIPApp_getCIPObjectClassIDByName(CIPAppHandle appHandleID,
								const char*  className,
								DWORD*		 classID)
{
	NA_MessageType					na_msg = {0};

	NA_ClassInfoParamType			classIdParam;
	CIPResponseGetObjClassIdHeader* resGetObjListHeader;
	DWORD							timeoutMilisec = 5000;
	BOOL							fSendResult = TRUE;
	int 							iCount = 0;
	IOVector						vector[5];
	IOVector*						vectorPtr = vector;
	int 							vectorCount = 0;
	int 							receiveDataSize = 0;
	DWORD							receiveDataBuffer[ 512 ] = {0};
	BOOL							fRet;

	/*----- appHandleID check -----*/
	if( ( appHandleID < 0 ) || ( appHandleID >= CIPAPP_MAX_APP_HANDLE_NUM ) || ( gAppHandleParam[appHandleID].fUse == FALSE ) )
	{
		mFgwError_pushPoint();
		CHECKPOINT;
		return(FALSE);
	}

#ifdef USE_API_EXCLUSIVE
	/*----- Get Semaphore -----*/
	cipApp_lockSemaphore( &(gAppHandleParam[appHandleID]) );
	{
#endif
		/*----- Argument check -----*/
		if( (className == NULL) || ( classID == NULL ) )
		{
			gAppHandleParam[appHandleID].handleParam.responsestatus = AP_INVALID_PARAM;
			fRet =	FALSE;
		}

		if(fRet)
		{

			/*----- Calucate class name length -----*/
			while( className[ iCount ] )
			{
				iCount++;
			}

			if( ( iCount < 0 ) || ( iCount > MR_CLASS_NAME_LENGTH_MAX ) )
			{
				/* Error */
				gAppHandleParam[appHandleID].handleParam.responsestatus = MR_BAD_CLASSNAME_LENGTH;
				fRet = FALSE;
			}
		}

		if(fRet)
		{
			/*----- Send Request -----*/
			na_msg.iSrvcode = (UINT16)NSID_GET_COREOBJ_CLASSID;
			na_msg.appID = gAppHandleParam[appHandleID].handleParam.thisApp->appID;

			classIdParam.lClassNameLength = iCount;
			strncpy( (char*)classIdParam.abClassName, className, sizeof(classIdParam.abClassName) );

			vectorPtr->iov_len = sizeof( classIdParam );
			vectorPtr->iov_base = (void *)&classIdParam;
			vectorPtr++;
			vectorCount++;

			fSendResult = CIPApp_sendData(appHandleID,
										CIPApp_getAppIDByName(appHandleID, "NA_TASK"),
										&na_msg,
										vector,
										vectorCount,
										CIPAPP_EVENTID_TYPE_NORMAL );

			if(fSendResult == FALSE)
			{
				/* Error */
				gAppHandleParam[appHandleID].handleParam.responsestatus = AP_REQUEST_SEND_ERROR;
				fRet =	FALSE;
			}
			else
			{
				/*----- Receive request response -----*/
				receiveDataSize = CIPApp_receiveData( appHandleID,
													&na_msg,
													(BYTE*)receiveDataBuffer,
													sizeof( receiveDataBuffer ),
													timeoutMilisec,
													CIPAPP_EVENTID_TYPE_NORMAL );

				if( receiveDataSize <= 0 )
				{
					/* Error */
					gAppHandleParam[appHandleID].handleParam.responsestatus = AP_RESPONSE_RECEIVE_ERROR;
					fRet =	FALSE;
				}
				else
				{
					/*----- Response service code check -----*/
					if( na_msg.iSrvcode != (UINT16)( NSID_GET_COREOBJ_CLASSID | NA_RSP_MSG_FLG ))
					{
						/* Error */
						fRet =	FALSE;
						gAppHandleParam[appHandleID].handleParam.responsestatus = AP_INVALID_RESPONSE_RECEIVED;
					}
					else
					{
						gAppHandleParam[appHandleID].handleParam.responsestatus = na_msg.iRespsts;
						/*get NA_Status*/
						if( na_msg.iRespsts!= NA_SUCCESS )
						{
							/* Error */
							fRet =	FALSE;
						}
						else
						{
							/*Get Vector[0]*/
							resGetObjListHeader = (CIPResponseGetObjClassIdHeader *)receiveDataBuffer;
							*classID = resGetObjListHeader->param.lClassId;
							fRet = TRUE;
						}
					}
				}
			}
		}
#ifdef USE_API_EXCLUSIVE
	}
	/*----- Pet CIPApp_getCIPObjectClassIDByName API Semaphore -----*/
	cipApp_unlockSemaphore( &(gAppHandleParam[appHandleID]) );
#endif

	/*----- Return Result -----*/
	return(fRet);
}
#endif

#if 0	//nobody call it
/*---------------------------------------------------------------------------*/
/* CIPApp_enumCIPObjects														 */
/*---------------------------------------------------------------------------*/
int  CIPApp_enumCIPObjects(CIPAppHandle 		appHandleID,
							DWORD				cipObjectListNum,
							CIPObjectListType*	cipObjectList
)
{
	NA_MessageType					na_msg = {0};
	CIPResponseObjListHeader*		resGetObjListParam;
	DWORD							timeoutMilisec = 5000;
	BOOL							fSendResult = TRUE;
	IOVector					  vector[5];
	int 							vectorCount = 0;
	int 							receiveDataSize = 0;
	int 							receiveObjectNum = 0;
	DWORD							receiveDataBuffer[ 512 ] = {0};
	NA_ClassInfoParamType*			responseData;

	/* appHandleID check */
	if( ( appHandleID < 0 ) || ( appHandleID >= CIPAPP_MAX_APP_HANDLE_NUM ) || ( gAppHandleParam[appHandleID].fUse == FALSE ) )
	{
		mFgwError_pushPoint();
		CHECKPOINT;
		return( APP_DATA_NOTUSECODE);

	}
#ifdef USE_API_EXCLUSIVE
	/*----- Get Semaphore -----*/
	cipApp_lockSemaphore( &(gAppHandleParam[appHandleID]) );
	{
#endif
		/* Argument check */
		if( cipObjectList == NULL )
		{
			/* Error */
			receiveObjectNum = APP_DATA_NOTUSECODE;
			gAppHandleParam[appHandleID].handleParam.responsestatus = AP_INVALID_PARAM;
		}
		else
		{

			/*----- Send Request -----*/
			na_msg.iSrvcode = (UINT16)NSID_GET_CIPOBJLIST;
			na_msg.appID = gAppHandleParam[appHandleID].handleParam.thisApp->appID;

			fSendResult = CIPApp_sendData(	appHandleID,
											CIPApp_getAppIDByName(appHandleID, "NA_TASK"),
											&na_msg,
											vector,
											vectorCount,
											CIPAPP_EVENTID_TYPE_NORMAL );

			if(fSendResult == FALSE)
			{
				/* Error */
				receiveObjectNum = APP_DATA_NOTUSECODE;
				gAppHandleParam[appHandleID].handleParam.responsestatus = AP_REQUEST_SEND_ERROR;
			}
			else
			{
				/*----- Receive request response -----*/
				receiveDataSize = CIPApp_receiveData(	appHandleID,
														&na_msg,
														(BYTE*)receiveDataBuffer,
														sizeof( receiveDataBuffer ),
														timeoutMilisec,
														CIPAPP_EVENTID_TYPE_NORMAL );

				if(receiveDataSize <= 0)
				{
					/* Error */
					receiveObjectNum = APP_DATA_NOTUSECODE;
					gAppHandleParam[appHandleID].handleParam.responsestatus = AP_RESPONSE_RECEIVE_ERROR;
				}
				else
				{
					/*----- Response service code check -----*/
					if( na_msg.iSrvcode != (UINT16)( NSID_GET_CIPOBJLIST | NA_RSP_MSG_FLG ))
					{
						/* Error */
						receiveObjectNum = APP_DATA_NOTUSECODE;
						gAppHandleParam[appHandleID].handleParam.responsestatus = NA_INVALID_SERVICE_RESPONSE;
					}
					else
					{
						/*----- Get NA_Status -----*/
						gAppHandleParam[appHandleID].handleParam.responsestatus = na_msg.iRespsts;
						if( na_msg.iRespsts != NA_SUCCESS)
						{
							/* Error */
							receiveObjectNum = APP_DATA_NOTUSECODE;
						}
						else
						{

							/*----- Get ObjListDataParam -----*/
							resGetObjListParam = (CIPResponseObjListHeader *)receiveDataBuffer;

							/*Object List Cnt Copy*/
							receiveObjectNum = resGetObjListParam->listMemberNum;
							responseData = (NA_ClassInfoParamType*)( resGetObjListParam + 1 );
							if( receiveObjectNum <= cipObjectListNum )
							{
								/*Object List Data Copy*/
								memcpy( cipObjectList,
										responseData,
										receiveObjectNum * sizeof( NA_ClassInfoParamType )
									);
							}
							else
							{
								gAppHandleParam[appHandleID].handleParam.responsestatus = AP_RESOURCES_UNAVAILABLE;
							}
						}
					}
				}
			}
		}
#ifdef USE_API_EXCLUSIVE
	}
	/*----- Put Semaphore -----*/
	cipApp_unlockSemaphore( &(gAppHandleParam[appHandleID]) );
#endif
	/*----- return result -----*/
	return(receiveObjectNum);
}
#endif

#if 0	//nobody calls it
/*---------------------------------------------------------------------------*/
/* CIPApp_registerAppService												 */
/*---------------------------------------------------------------------------*/
BOOL CIPApp_registerAppService( CIPAppHandle appHandleID,
								const DWORD  appServiceID
)
{
	NA_MessageType				na_msg = {0};
	NA_RegAppSrvParamType		regAppServiceParam;
	IOVector					vector[5];
	IOVector*					vectorPtr = vector;
	int 						vectorCount = 0;
	int 						receiveDataSize = 0;
	DWORD						receiveDataBuffer[ 512 ] = {0};
	DWORD						timeoutMilisec = 5000;
	BOOL						fRet = TRUE;
	BOOL						fSendResult = TRUE;


	/*----- appHandleID check -----*/
	if( ( appHandleID < 0 ) || ( appHandleID >= CIPAPP_MAX_APP_HANDLE_NUM ) || ( gAppHandleParam[appHandleID].fUse == FALSE ) )
	{
		/* Error */
		mFgwError_pushPoint();
		CHECKPOINT;
		return(FALSE);
	}
#ifdef USE_API_EXCLUSIVE
	/*----- Get Semaphore -----*/
	cipApp_lockSemaphore( &(gAppHandleParam[appHandleID]) );
	{
#endif
		/*----- Argument check -----*/
		if( appServiceID >= USHRT_MAX )
		{
			/* Error */
			fRet =	FALSE;
			gAppHandleParam[appHandleID].handleParam.responsestatus = AP_INVALID_PARAM;
		}
		else
		{

			/*----- Send Request -----*/
			na_msg.iSrvcode = (UINT16)NSID_REGSTER_APPSERVICE;
			na_msg.appID = gAppHandleParam[appHandleID].handleParam.thisApp->appID;

			regAppServiceParam.lApplicationId		 = gAppHandleParam[appHandleID].handleParam.thisApp->appID;
			regAppServiceParam.iApplicationServiceId = (UINT16)appServiceID;

			vectorPtr->iov_len = sizeof( regAppServiceParam );
			vectorPtr->iov_base = (void *)&regAppServiceParam;
			vectorPtr++;
			vectorCount++;

			fSendResult = CIPApp_sendData(	appHandleID,
											CIPApp_getAppIDByName(appHandleID, "NA_TASK"),
											&na_msg,
											vector,
											vectorCount,
											CIPAPP_EVENTID_TYPE_NORMAL );

			if(fSendResult == FALSE)
			{
				/* Error */
				fRet =	FALSE;
				gAppHandleParam[appHandleID].handleParam.responsestatus = AP_REQUEST_SEND_ERROR;
				CHECKPOINT;

			}
			else
			{
				/*----- Receive Response -----*/
				receiveDataSize = CIPApp_receiveData( appHandleID,
															&na_msg,
															(BYTE*)receiveDataBuffer,
															sizeof( receiveDataBuffer ),
															timeoutMilisec,
															CIPAPP_EVENTID_TYPE_NORMAL );

				if(receiveDataSize < 0)
				{
					/* Error */
					gAppHandleParam[appHandleID].handleParam.responsestatus = AP_RESPONSE_RECEIVE_ERROR;
					fRet =	FALSE;
					CHECKPOINT;

				}
				else
				{
					/*----- response service code check -----*/
					if( na_msg.iSrvcode != (UINT16)( NSID_REGSTER_APPSERVICE | NA_RSP_MSG_FLG ))
					{
						/* Error */
						fRet =	FALSE;
						gAppHandleParam[appHandleID].handleParam.responsestatus = AP_INVALID_RESPONSE_RECEIVED;
						CHECKPOINT;
					}
					else
					{
						/*----- Get NA_Status -----*/
						gAppHandleParam[appHandleID].handleParam.responsestatus = na_msg.iRespsts;
						if(na_msg.iRespsts != NA_SUCCESS)
						{
							/* Error */
							fRet =	FALSE;
							CHECKPOINT;
						}
					}
				}
			}
		}
#ifdef USE_API_EXCLUSIVE
	}
	/*----- Put Semaphore -----*/
	cipApp_unlockSemaphore( &(gAppHandleParam[appHandleID]) );
#endif

	/*----- return result -----*/
	return(fRet);
}
#endif

#if 0	// nobody calls it
/*---------------------------------------------------------------------------*/
/* CIPApp_receiveAppService 								 */
/*---------------------------------------------------------------------------*/
int CIPApp_receiveAppService(		/* Return : received response data size(byte) */
						CIPAppHandle		appHandleID,
						DWORD				receiveDataBufferByteSize,
						BYTE*				receiveData,
						DWORD				timeoutMilisec, 			/* Timeout period(ms) */
						DWORD*				appServiceID				/* ApplicationServiceID */
)
{
	NA_MessageType	na_msg;
	DWORD			receiveDataBuffer[ 512 ] = {0};
	int 			receiveDataSize;
	BYTE*			appServerReqMsgdata;
	int 			receiveAppServerReqMsgSize;

	/*----- appHandelID check -----*/
	if( ( appHandleID < 0 ) || ( appHandleID >= CIPAPP_MAX_APP_HANDLE_NUM ) ||( gAppHandleParam[appHandleID].fUse == FALSE ) )
	{
		/* Error */
		mFgwError_pushPoint();
		CHECKPOINT;
		return(APP_DATA_NOTUSECODE);
	}

	/*----- Argument check -----*/
	if( ( receiveData == NULL ) || ( appServiceID == NULL ) )
	{
		/* Error */
		gAppHandleParam[appHandleID].handleParam.responsestatus = AP_INVALID_PARAM;
		receiveAppServerReqMsgSize =  APP_DATA_NOTUSECODE;
	}
	else
	{
		/*----- ApplicationServerRequest Recieve -----*/
		receiveDataSize = CIPApp_receiveData(
									appHandleID,
									&na_msg,
									(BYTE*)receiveDataBuffer,
									sizeof( receiveDataBuffer ),
									timeoutMilisec,
									CIPAPP_EVENTID_TYPE_APPSRV
								);

		if( receiveDataSize <= 0 )
		{
			/* receive timeout or Error */
			gAppHandleParam[appHandleID].handleParam.responsestatus = AP_MESSAGE_TIMEOUT;
		}
		else
		{
			/*----- Get Recieved Param & Data -----*/
			gAppHandleParam[appHandleID].handleParam.responsestatus = na_msg.iRespsts;
			*appServiceID = (DWORD)na_msg.iSrvcode;
			appServerReqMsgdata = (BYTE*)receiveDataBuffer + sizeof(DWORD);
			receiveAppServerReqMsgSize = receiveDataSize - sizeof(DWORD);
			if( receiveAppServerReqMsgSize <= receiveDataBufferByteSize )
			{
				memcpy( receiveData, appServerReqMsgdata, receiveAppServerReqMsgSize );
			}
			else
			{
				gAppHandleParam[appHandleID].handleParam.responsestatus = AP_RESOURCES_UNAVAILABLE;
			}
		}
	}
	/*----- Return Result -----*/
	return( receiveAppServerReqMsgSize );
}
#endif

#if 0	// nobody calls it
/*---------------------------------------------------------------------------*/
/* CIPApp_sendResponseAppService								 */
/*---------------------------------------------------------------------------*/
BOOL CIPApp_sendResponseAppService( 	/* Return : TRUE:Success FALSE:Error */
						CIPAppHandle		appHandleID,
						DWORD				responseDataSize,
						BYTE*				responseData,
						DWORD				appServiceID,
						DWORD				status
)
{
	NA_MessageType			na_msg;
	IOVector					vector[1];
	int 						vectorCount = 0;
	BOOL						fSendResult = TRUE;
	BOOL						fRet = TRUE;

	/*----- appHandleID check -----*/
	if( ( appHandleID < 0 ) || ( appHandleID >= CIPAPP_MAX_APP_HANDLE_NUM ) || ( gAppHandleParam[appHandleID].fUse == FALSE ) )
	{
		/* Error */
		mFgwError_pushPoint();
		CHECKPOINT;
		return(FALSE);
	}
	/*----- Argument check -----*/
	if( responseData == NULL )
	{
		/* Error */
		gAppHandleParam[appHandleID].handleParam.responsestatus = AP_INVALID_PARAM;
		fRet = FALSE;
	}
	else
	{
		/*----- Send Response -----*/
		na_msg.iSrvcode = (UINT16)appServiceID | NA_RSP_MSG_FLG;
		na_msg.iRespsts  = (UINT16)status;

		vector[0].iov_len = responseDataSize;
		vector[0].iov_base = (void *)responseData;
		vectorCount = 1;

		fSendResult = CIPApp_sendData(
						appHandleID,
						CIPApp_getAppIDByName( appHandleID, "NA_TASK" ),
						&na_msg,
						vector,
						vectorCount,
						CIPAPP_EVENTID_TYPE_NORMAL );
		if( fSendResult != TRUE )
		{
			gAppHandleParam[appHandleID].handleParam.responsestatus = AP_REQUEST_SEND_ERROR;
			fRet = FALSE;
		}
		else
		{
			gAppHandleParam[appHandleID].handleParam.responsestatus = NA_SUCCESS;
		}
	}
	/*-----  Return Result -----*/
	return( fRet );
}
#endif

/*---------------------------------------------------------------------------*/
/* cipapp_openconnectionexplicit											 */
/*---------------------------------------------------------------------------*/
CIPAppExplicitParam CIPApp_openConnectionExplicit(	/* Return : pMessageParam	*/
													/*		  : "NULL" = Error	*/
	CIPAppHandle			appHandleID,
	int 					messageType,
	CIPNetworkPath* 		networkPath,
	BYTE*					generalStatus,
	CIPAdditionalStatus*	additionalStatus,
	BYTE*					remainingPathSize,
	DWORD					timeoutMilisec,
	DWORD					connectionSize
)
{
	int 						 messageParamID;
	int 						 messageParamCount = 0;
	NA_MessageType				 na_msg;
	NA_SendMsgParamType 		 sendUCMMParam;
	NA_C3ConnectionOpenParamType openClass3Param;
	void*						 networkPathBuffer;
	CIPExplicitRequestHeader*	 explicitRequestHeader;
	BYTE						 explicitMessage[ 8 ];
	CIPRequestPath				 requestPath;
	DWORD						 requestPathSize;
	IOVector					 vector[5];
	IOVector*					 vectorPtr = vector;
	int 						 vectorCount = 0;
	WORD						 connectionID = 0;
	BOOL						 returnFlag;
	DWORD						 api_status;

	/* Argument check				*/
	if( ( appHandleID < 0 ) || ( appHandleID >= CIPAPP_MAX_APP_HANDLE_NUM ) || ( gAppHandleParam[appHandleID].fUse == FALSE )
	 || ( networkPath == NULL )
	 || ( generalStatus == NULL )
	 || ( additionalStatus == NULL )
	 || ( remainingPathSize == NULL )
	 || ( ( networkPath->path == NULL )  && ( networkPath->byteSize != 0 ) )
	 || ( ( networkPath->path != NULL )  && ( networkPath->byteSize == 0 ) )
	 )
	{

		/* Error */
		if( ( appHandleID >= 0) && ( appHandleID < CIPAPP_MAX_APP_HANDLE_NUM ) && ( gAppHandleParam[appHandleID].fUse == TRUE ) )
		{
#ifdef USE_API_EXCLUSIVE
			/*----- Get Semaphore -----*/
			cipApp_lockSemaphore( &(gAppHandleParam[appHandleID]) );
#endif
			gAppHandleParam[appHandleID].handleParam.responsestatus = AP_INVALID_PARAM;
#ifdef USE_API_EXCLUSIVE
			/*----- Put Semaphore -----*/
			cipApp_unlockSemaphore( &(gAppHandleParam[appHandleID]) );
#endif

		}
		if( generalStatus != NULL )
		{
			*generalStatus = CIP_GSC_VENDOR_SPECIFIC_ERROR;
		}
		if( additionalStatus != NULL )
		{
			additionalStatus->wordSize = 0;
		}
		if( remainingPathSize != NULL )
		{
			if( networkPath != NULL )
			{
				*remainingPathSize = ( networkPath->byteSize >> 1 );
			}
			else
			{
				*remainingPathSize = 0;
			}
		}
		mFgwError_pushPoint();
		CHECKPOINT;
		return( APP_DATA_NOTUSECODE );
	}
	/*----- Get MessageParamArray Semaphore -----*/
	cipApp_lockSemaphore( &(gAppMessageParam) );
	{
		/* search Free MessageParam */
		messageParamID = gAppMessageParam.searchMessageID;
		while(gAppMessageParam.messageParamArray[messageParamID].fUse == TRUE)
		{
			messageParamCount++;
			messageParamID = ( ( messageParamID + 1 ) % CIPAPP_MAX_MSG_PARAM_NUM );
			/*Free messageParam None*/
			if( messageParamCount == CIPAPP_MAX_MSG_PARAM_NUM )
			{
				/*Error*/
				mFgwError_pushPoint();
				CHECKPOINT;
				*generalStatus = CIP_GSC_VENDOR_SPECIFIC_ERROR;
				additionalStatus->wordSize = 0;
				*remainingPathSize = ( networkPath->byteSize >> 1 );
				gAppHandleParam[appHandleID].handleParam.responsestatus = AP_RESOURCES_UNAVAILABLE;
				/*----- Put MessageParamArray Semaphore -----*/
				cipApp_unlockSemaphore( &(gAppMessageParam) );
				return( APP_DATA_NOTUSECODE );
			}
		}
		gAppMessageParam.messageParamArray[messageParamID].fUse = TRUE;
		gAppMessageParam.searchMessageID = ( ( messageParamID + 1 ) % CIPAPP_MAX_MSG_PARAM_NUM );
		/*appdbg_printf( "AllocateMsgParamNum = %d\n", ++AllocateMsgParamNum );*/
	}
	/*----- Put MessageParamArray Semaphore -----*/
	cipApp_unlockSemaphore( &(gAppMessageParam) );

#ifdef USE_API_EXCLUSIVE
	/*----- Get Semaphore -----*/
	cipApp_lockSemaphore( &(gAppHandleParam[appHandleID]) );
	{
#endif
		switch( messageType )
		{
			case CIPExplicitType_UCMM:
				/*========================================================*/
				/* Existence confirmation of target node				  */
				/*	Get_Attribute_All : Identity Object : Instance = 0x01 */
				/*========================================================*/
				/*----- na_msg ----- */
				na_msg.iSrvcode = (UINT16)NSID_NAU_MESSAGE_SEND_EXIST_CONFIRM;

				/*-----vector[0]:NA_SendMsgParamType-----*/
				sendUCMMParam.lAppHandle = (UINT32)&(gAppMessageParam.messageParamArray[messageParamID].messageParam);
				sendUCMMParam.lTimeout	 = timeoutMilisec;

				vectorPtr->iov_len = sizeof( sendUCMMParam );
				vectorPtr->iov_base = (void *)&sendUCMMParam;
				vectorPtr++;
				vectorCount++;

				/*-----vector[1]:TargetPath-----*/
				vectorPtr->iov_len = networkPath->byteSize;
				vectorPtr->iov_base = (void *)networkPath->path;
				vectorPtr++;
				vectorCount++;

				/*-----vector[2]:explicitMessage-----*/
				explicitRequestHeader = (CIPExplicitRequestHeader *)explicitMessage;
				explicitRequestHeader->serviceCode		= 0x01; 			/* Get_Attribute_All */
				requestPath.path = ( explicitRequestHeader + 1 );
				requestPath.byteSize = sizeof( explicitMessage ) - 2;
				requestPathSize = CIPUtil_constructRequestPathWithCIA( 0x01, 0x01, 0x00, &requestPath );
				explicitRequestHeader->requestPathSize	= (BYTE)(requestPathSize >> 1);
				vectorPtr->iov_len = 2 + requestPathSize;
				vectorPtr->iov_base = (void *)explicitRequestHeader;
				vectorPtr++;
				vectorCount++;
				break;

			case CIPExplicitType_CLASS3:
				if( ( connectionSize < 2 ) || ( ( USHRT_MAX - 2 ) < connectionSize ) )
				{
					*generalStatus = CIP_GSC_VENDOR_SPECIFIC_ERROR;
					gAppHandleParam[appHandleID].handleParam.responsestatus = AP_INVALID_PARAM;
					additionalStatus->wordSize = 0;
					*remainingPathSize = ( networkPath->byteSize >> 1 );
					gAppMessageParam.messageParamArray[messageParamID].fUse = FALSE;
					/*appdbg_printf( "DeallocateMsgParamNum1 = %d\n", --AllocateMsgParamNum );*/
					mFgwError_pushPoint();
					CHECKPOINT;
#ifdef USE_API_EXCLUSIVE
					/*----- Put Semaphore -----*/
					cipApp_unlockSemaphore( &(gAppHandleParam[appHandleID]) );
#endif
					return( APP_DATA_NOTUSECODE );
				}
				/*----- na_msg ----- */
				na_msg.iSrvcode = (UINT16)NSID_CLASS3_CONNECTION_OPEN;

				/*-----vector[0]:NA_C3ConnectionOpenParamType-----*/
				openClass3Param.lAppHandle			= (UINT32)&(gAppMessageParam.messageParamArray[messageParamID].messageParam);
				if( timeoutMilisec == 0 )
				{
					timeoutMilisec = 5000;
				}
				openClass3Param.lRpi				= ( timeoutMilisec >> 2 ) * 1000;  /* ms -> us */
				openClass3Param.iConnectionSize 	= (WORD)connectionSize;
				gAppMessageParam.messageParamArray[messageParamID].messageParam.explicitMessageMaxSize = connectionSize ;
				vectorPtr->iov_len = sizeof( openClass3Param );
				vectorPtr->iov_base = (void *)&openClass3Param;
				vectorPtr++;
				vectorCount++;

				/*-----vector[1]:TargetPath-----*/
				vectorPtr->iov_len = networkPath->byteSize;
				vectorPtr->iov_base = (void *)networkPath->path;
				vectorPtr++;
				vectorCount++;
				break;

			default:
				/* Error */
				*generalStatus = CIP_GSC_VENDOR_SPECIFIC_ERROR;
				gAppHandleParam[appHandleID].handleParam.responsestatus = AP_INVALID_PARAM;
				additionalStatus->wordSize = 0;
				*remainingPathSize = ( networkPath->byteSize >> 1 );
				gAppMessageParam.messageParamArray[messageParamID].fUse = FALSE;
				/*appdbg_printf( "DeallocateMsgParamNum2 = %d\n", --AllocateMsgParamNum );*/
#ifdef USE_API_EXCLUSIVE
				/*----- Put Semaphore -----*/
				cipApp_unlockSemaphore( &(gAppHandleParam[appHandleID]) );
#endif
				return( APP_DATA_NOTUSECODE );
		}
		//printf("\nDEBUG-------------------------------------------- 2\n\n");
		/*====================================*/
		/* Send Request Explicit Message	  */
		/*====================================*/
		returnFlag = CIPApp_sendData(
						appHandleID,
						CIPApp_getAppIDByName(appHandleID, "NA_TASK"),
						&na_msg,
						vector,
						vectorCount,
						CIPAPP_EVENTID_TYPE_NORMAL,
						TRUE );

		/* Logging Explicit Message */
#ifdef DEBUG_LOG_EXPLICIT
		CIPMsgLog_put(
			"OPEN_CONNECTION_REQUEST",
			__LINE__,
			messageParamID,
			networkPath->path,
			networkPath->byteSize,
			NULL,
			0
		);
#endif
		//printf("\nDEBUG-------------------------------------------- 3 returnFlag = %d\n\n",returnFlag);
		if( !returnFlag )
		{
			/* Error */
			mFgwError_pushPoint();
			CHECKPOINT;
			*generalStatus = CIP_GSC_VENDOR_SPECIFIC_ERROR;
			gAppHandleParam[appHandleID].handleParam.responsestatus = AP_REQUEST_SEND_ERROR;
			additionalStatus->wordSize = 0;
			*remainingPathSize = ( networkPath->byteSize >> 1 );
			gAppMessageParam.messageParamArray[messageParamID].fUse = FALSE;
			/*appdbg_printf( "DeallocateMsgParamNum3 = %d\n", --AllocateMsgParamNum );*/
#ifdef USE_API_EXCLUSIVE
			/*----- Put Semaphore -----*/
			cipApp_unlockSemaphore( &(gAppHandleParam[appHandleID]) );
#endif
			return( APP_DATA_NOTUSECODE );
		}

		/*===================================*/
		/* Receive Response Explicit Message */
		/*===================================*/
		{
			int 						receiveDataSize;
			DWORD						messageID = 0;
			CIPExplicitResponseHeader*	cipResponseHeader;
			BYTE						receiveDataBuffer[ 512 ] = {0};

			while(1)
			{
				receiveDataSize 		= 0;
				messageID				= 0;
				cipResponseHeader		= NULL;
				memset( receiveDataBuffer, 0, sizeof( receiveDataBuffer ) );

				if( messageType == CIPExplicitType_UCMM )
				{
					//printf("\nDEBUG========================================================== 1\n\n");
					receiveDataSize = cipApp_receiveResponseUCMM(
											appHandleID,
											&messageID,
											sizeof( receiveDataBuffer ),
											(BYTE*)receiveDataBuffer,
											timeoutMilisec,
											&api_status
										);
				}
				else
				{
					//printf("\nDEBUG========================================================== 2\n\n");
					receiveDataSize = cipApp_receiveResponseOpenMessage(
											appHandleID,
											&messageID,
											sizeof( receiveDataBuffer ),
											(BYTE*)receiveDataBuffer,
											timeoutMilisec,
											&connectionID,
											&api_status
										);
				}

				/* Logging Explicit Message */
#ifdef DEBUG_LOG_EXPLICIT
				CIPMsgLog_put(
					"OPEN_CONNECTION_RESPONSE",
					__LINE__,
					messageParamID,
					networkPath->path,
					networkPath->byteSize,
					NULL,
					0
				);
#endif
				//printf("\nDEBUG========================================================== 3 receiveDataSize = %d\n\n",receiveDataSize);
				if( receiveDataSize <= 0 )
				{
					/* Error */
					mFgwError_pushPoint();
					CHECKPOINT;
					*generalStatus = CIP_GSC_VENDOR_SPECIFIC_ERROR;
					additionalStatus->wordSize = 0;
					*remainingPathSize = ( networkPath->byteSize >> 1 );
					gAppHandleParam[appHandleID].handleParam.responsestatus = api_status;
					gAppMessageParam.messageParamArray[messageParamID].fUse = FALSE;
					/*appdbg_printf( "DeallocateMsgParamNum4 = %d\n", --AllocateMsgParamNum );*/
#ifdef USE_API_EXCLUSIVE
					/*----- Put Semaphore -----*/
					cipApp_unlockSemaphore( &(gAppHandleParam[appHandleID]) );
#endif
					return( APP_DATA_NOTUSECODE );
				}
				else if( messageID != (DWORD)&(gAppMessageParam.messageParamArray[messageParamID].messageParam) )
				{
				}
				else
				{
					//printf("\nDEBUG-----------------------------------------------\n");
					//for(int i=0;i<receiveDataSize;i++)
					//	printf("%02x ",receiveDataBuffer[i]);
					//printf("\nDEBUG-----------------------------------------------\n");
					cipResponseHeader = (CIPExplicitResponseHeader *)receiveDataBuffer;
					*generalStatus = cipResponseHeader->generalStatus;
					additionalStatus->wordSize = cipResponseHeader->additionalStatusSize;
					//printf("\nDEBUG======================================================= 1.1 *generalStatus = %d \n\n",*generalStatus);
					if( *generalStatus != 0 )
					{
						WORD*	readStatus;
						int i;

						readStatus = (WORD *)(cipResponseHeader + 1);

						for( i=0; i<cipResponseHeader->additionalStatusSize; i++ )
						{
							if( messageType == CIPExplicitType_UCMM )
							{
								additionalStatus->status[i] = *readStatus;
							}
							else
							{
								additionalStatus->status[i] = *readStatus;
							}
							readStatus++;
						}
						if( messageType == CIPExplicitType_UCMM )
						{
							*remainingPathSize = *( (BYTE *)(cipResponseHeader + 1) + ( cipResponseHeader->additionalStatusSize << 1 ) );	/* additinalstatus * 2 */
						}
						else
						{
							*remainingPathSize = *( (BYTE *)(cipResponseHeader + 1) + ( ( cipResponseHeader->additionalStatusSize + 1 ) << 1 ) );
						}
					}
					else
					{
						*remainingPathSize = 0;
					}
					break;
				}
			}
		}
		//printf("\nDEBUG======================================================= *generalStatus = %d \n\n",*generalStatus);
		if( *generalStatus == 0x00 )		/* 0x00 : Success */
		{
			/*==================================*/
			/* Construct Explicit Message Param */
			/*==================================*/
			if( networkPath->byteSize != 0 )
			{
				networkPathBuffer = (void *)calloc( 1, networkPath->byteSize );
				if( networkPathBuffer == NULL )
				{
					/*Error*/
					mFgwError_pushPoint();
					CHECKPOINT;
					*generalStatus = CIP_GSC_VENDOR_SPECIFIC_ERROR;
					additionalStatus->wordSize = 0;
					*remainingPathSize = ( networkPath->byteSize >> 1 );
					gAppHandleParam[appHandleID].handleParam.responsestatus = AP_RESOURCES_UNAVAILABLE;
					gAppMessageParam.messageParamArray[messageParamID].fUse = FALSE;
					/*appdbg_printf( "DeallocateMsgParamNum5 = %d\n", --AllocateMsgParamNum );*/
#ifdef USE_API_EXCLUSIVE
					/*----- Put Semaphore -----*/
					cipApp_unlockSemaphore( &(gAppHandleParam[appHandleID]) );
#endif
					return( APP_DATA_NOTUSECODE );
				}
				memcpy( networkPathBuffer, networkPath->path, networkPath->byteSize );
				gAppMessageParam.messageParamArray[messageParamID].messageParam.networkPath.path = networkPathBuffer;
			}
			else
			{
				gAppMessageParam.messageParamArray[messageParamID].messageParam.networkPath.path = NULL;
			}
			gAppMessageParam.messageParamArray[messageParamID].messageParam.appHandle				= appHandleID;
			gAppMessageParam.messageParamArray[messageParamID].messageParam.networkPath.byteSize	= networkPath->byteSize;
			gAppMessageParam.messageParamArray[messageParamID].messageParam.type					= messageType;
			gAppMessageParam.messageParamArray[messageParamID].messageParam.timeoutMilisec		= timeoutMilisec;
			gAppMessageParam.messageParamArray[messageParamID].messageParam.connectionID			= connectionID;

			gAppHandleParam[appHandleID].handleParam.responsestatus = api_status;
#ifdef USE_API_EXCLUSIVE
			/*----- Put Semaphore -----*/
			cipApp_unlockSemaphore( &(gAppHandleParam[appHandleID]) );
#endif
			return( messageParamID );
		}

		/* Error */
		mFgwError_pushPoint();
		CHECKPOINT;
		gAppHandleParam[appHandleID].handleParam.responsestatus = api_status;
		gAppMessageParam.messageParamArray[messageParamID].fUse = FALSE;
		/*appdbg_printf( "DeallocateMsgParamNum6 = %d\n", --AllocateMsgParamNum );*/
#ifdef USE_API_EXCLUSIVE
	}
	/*----- Put Semaphore -----*/
	cipApp_unlockSemaphore( &(gAppHandleParam[appHandleID]) );
#endif

	return( APP_DATA_NOTUSECODE );

}

/*---------------------------------------------------------------------------*/
/* CIPApp_closeConnectionExplicit											 */
/*---------------------------------------------------------------------------*/
BOOL CIPApp_closeConnectionExplicit(
	CIPAppHandle			appHandleID,
	CIPAppExplicitParam 	messageParamID,
	BYTE*					generalStatus,
	CIPAdditionalStatus*	additionalStatus,
	BYTE*					remainingPathSize
)
{
	NA_MessageType				  na_msg;
	NA_C3ConnectionCloseParamType closeClass3Param;
	IOVector					  vector[5];
	IOVector*					  vectorPtr = vector;
	int 						  vectorCount = 0;
	BOOL						  returnFlag = TRUE;
	DWORD						  api_status;

	/* Argument check				*/
	if( ( appHandleID < 0 ) || ( appHandleID >= CIPAPP_MAX_APP_HANDLE_NUM ) || ( gAppHandleParam[appHandleID].fUse == FALSE )
	 || ( generalStatus == NULL )
	 || ( additionalStatus == NULL )
	 || ( remainingPathSize == NULL )
	 || ( messageParamID < 0 )
	 || ( messageParamID >= CIPAPP_MAX_MSG_PARAM_NUM )
	 || ( gAppMessageParam.messageParamArray[messageParamID].fUse == FALSE )
	 || ( appHandleID != gAppMessageParam.messageParamArray[messageParamID].messageParam.appHandle )
	)
	{
		if( ( appHandleID >= 0 ) && ( appHandleID < CIPAPP_MAX_APP_HANDLE_NUM ) && ( gAppHandleParam[appHandleID].fUse == TRUE ) )
		{
#ifdef USE_API_EXCLUSIVE
			/*----- Get Semaphore -----*/
			cipApp_lockSemaphore( &(gAppHandleParam[appHandleID]) );
#endif
			gAppHandleParam[appHandleID].handleParam.responsestatus = AP_INVALID_PARAM;
#ifdef USE_API_EXCLUSIVE
			/*----- Put Semaphore -----*/
			cipApp_unlockSemaphore( &(gAppHandleParam[appHandleID]) );
#endif
		}
		/* Error */
		if( generalStatus != NULL)
		{
			*generalStatus = CIP_GSC_VENDOR_SPECIFIC_ERROR;
		}
		if( additionalStatus != NULL )
		{
			additionalStatus->wordSize = 0;
		}
		if( remainingPathSize != NULL )
		{
			if( ( messageParamID < 0 ) || ( messageParamID >= CIPAPP_MAX_MSG_PARAM_NUM ) )
			{
				*remainingPathSize = 0;
			}
			else
			{
				*remainingPathSize = ( gAppMessageParam.messageParamArray[messageParamID].messageParam.networkPath.byteSize >> 1 );
			}
		}
		return( FALSE );
	}
#ifdef USE_API_EXCLUSIVE
	/*----- Get Semaphore -----*/
	cipApp_lockSemaphore( &(gAppHandleParam[appHandleID]) );
	{
#endif
		switch( gAppMessageParam.messageParamArray[messageParamID].messageParam.type )
		{
			case CIPExplicitType_UCMM:
				*generalStatus = 0;
				additionalStatus->wordSize = 0;
				*remainingPathSize = 0;
				break;

			case CIPExplicitType_CLASS3:
				if( gAppMessageParam.messageParamArray[messageParamID].messageParam.connectionStatus != CM_CONNECTION_CLASS_3_TIMEOUT )
				{
					/*-----na_msg--------------------------- */
					na_msg.iSrvcode = (UINT16)NSID_CLASS3_CONNECTION_CLOSE;

					/*-----vector[0]:NA_C3ConnectionOpenParamType-----*/
					closeClass3Param.lAppHandle 		= (UINT32)&(gAppMessageParam.messageParamArray[messageParamID].messageParam);
					closeClass3Param.iConnectionHandle	= gAppMessageParam.messageParamArray[messageParamID].messageParam.connectionID;
					vectorPtr->iov_len	= sizeof( closeClass3Param );
					vectorPtr->iov_base = (void *)&closeClass3Param;
					vectorPtr++;
					vectorCount++;

					/*-----vector[1]:TargetPath-----*/
					vectorPtr->iov_len	= gAppMessageParam.messageParamArray[messageParamID].messageParam.networkPath.byteSize;
					vectorPtr->iov_base = (void *)gAppMessageParam.messageParamArray[messageParamID].messageParam.networkPath.path;
					vectorPtr++;
					vectorCount++;

					/*====================================*/
					/* Send Request Explicit Message	  */
					/*====================================*/
					returnFlag = CIPApp_sendData(appHandleID,
									CIPApp_getAppIDByName(appHandleID, "NA_TASK"),
									&na_msg,
									vector,
									vectorCount,
									CIPAPP_EVENTID_TYPE_NORMAL,
									TRUE
								);
					/* Logging Explicit Message */
#ifdef DEBUG_LOG_EXPLICIT
					CIPMsgLog_put(
						"CLOSE_CONNECTION_REQUEST",
						__LINE__,
						messageParamID,
						gAppMessageParam.messageParamArray[messageParamID].messageParam.networkPath.path,
						gAppMessageParam.messageParamArray[messageParamID].messageParam.networkPath.byteSize,
						NULL,
						0
					);
#endif
					if( !returnFlag )
					{
						/* Error */
						CHECKPOINT;
						gAppHandleParam[appHandleID].handleParam.responsestatus = AP_REQUEST_SEND_ERROR;
						*generalStatus = CIP_GSC_VENDOR_SPECIFIC_ERROR;
						additionalStatus->wordSize = 0;
						*remainingPathSize = ( gAppMessageParam.messageParamArray[messageParamID].messageParam.networkPath.byteSize >> 1 );
#ifdef USE_API_EXCLUSIVE
						/*----- Put Semaphore -----*/
						cipApp_unlockSemaphore( &(gAppHandleParam[appHandleID]) );
#endif
						return( FALSE );
					}

					/*===================================*/
					/* Receive Response Explicit Message */
					/*===================================*/
					{
						CIPExplicitResponseHeader*	cipResponseHeader;
						int 						receiveDataSize;
						DWORD						messageID = 0;
						WORD						closedConnectionID = 0;
						BYTE						receiveDataBuffer[ 512 ] = { 0 };

						while(1)
						{
							receiveDataSize 		= 0;
							messageID				= 0;
							cipResponseHeader		= NULL;
							closedConnectionID = 0;
							memset( receiveDataBuffer, 0, sizeof( receiveDataBuffer ) );

							receiveDataSize = cipApp_receiveResponseCloseMessage(
												appHandleID,
												&messageID,
												sizeof( receiveDataBuffer ),
												receiveDataBuffer,
												INFINITE,
												&closedConnectionID,
												&api_status
										);

							/* Logging Explicit Message */
#ifdef DEBUG_LOG_EXPLICIT
							CIPMsgLog_put(
								"CLOSE_CONNECTION_RESPONSE",
								__LINE__,
								messageParamID,
								gAppMessageParam.messageParamArray[messageParamID].messageParam.networkPath.path,
								gAppMessageParam.messageParamArray[messageParamID].messageParam.networkPath.byteSize,
								NULL,
								0
							);
#endif
							if( receiveDataSize <= 0 )
							{
								/* Error */
								CHECKPOINT;
								gAppHandleParam[appHandleID].handleParam.responsestatus = api_status;
								*generalStatus = CIP_GSC_VENDOR_SPECIFIC_ERROR;
								additionalStatus->wordSize = 0;
								*remainingPathSize = ( gAppMessageParam.messageParamArray[messageParamID].messageParam.networkPath.byteSize >> 1 );
#ifdef USE_API_EXCLUSIVE
								/*----- Put Semaphore -----*/
								cipApp_unlockSemaphore( &(gAppHandleParam[appHandleID]) );
#endif
								return( FALSE );
							}
							else if( messageID != (UINT32)&(gAppMessageParam.messageParamArray[messageParamID].messageParam) )
							{
#if 0
								/* Error */
								gAppHandleParam[appHandleID].handleParam.responsestatus = AP_INVALID_EXPMESSAGE_RECEIVED;
								*generalStatus = CIP_GSC_VENDOR_SPECIFIC_ERROR;
								additionalStatus->wordSize = 0;
								*remainingPathSize = ( gAppMessageParam.messageParamArray[messageParamID].messageParam.networkPath.byteSize >> 1 );
#ifdef USE_API_EXCLUSIVE
								/*----- Put Semaphore -----*/
								cipApp_unlockSemaphore( &(gAppHandleParam[appHandleID]) );
#endif
								return( FALSE );
#endif
							}
							else if( closedConnectionID != gAppMessageParam.messageParamArray[messageParamID].messageParam.connectionID )
							{
								/* Error */
								CHECKPOINT;
								gAppHandleParam[appHandleID].handleParam.responsestatus = AP_INVALID_EXPMESSAGE_RECEIVED;
								*generalStatus = CIP_GSC_VENDOR_SPECIFIC_ERROR;
								additionalStatus->wordSize = 0;
								*remainingPathSize = ( gAppMessageParam.messageParamArray[messageParamID].messageParam.networkPath.byteSize >> 1 );
#ifdef USE_API_EXCLUSIVE
								/*----- Put Semaphore -----*/
								cipApp_unlockSemaphore( &(gAppHandleParam[appHandleID]) );
#endif
								return( FALSE );
							}
							else
							{
								cipResponseHeader = (CIPExplicitResponseHeader *)receiveDataBuffer;
								*generalStatus = cipResponseHeader->generalStatus;
								additionalStatus->wordSize = cipResponseHeader->additionalStatusSize;
								gAppHandleParam[appHandleID].handleParam.responsestatus = api_status;
								if( *generalStatus != 0 )
								{
									WORD*	readStatus;
									int i;

									readStatus = (WORD *)(cipResponseHeader + 1);

									for( i=0; i<cipResponseHeader->additionalStatusSize; i++ )
									{
										additionalStatus->status[i] = *readStatus;
										readStatus++;
									}
									*remainingPathSize = *( (BYTE *)(cipResponseHeader + 1) + cipResponseHeader->additionalStatusSize * 2 );
								}
								else
								{
									*remainingPathSize = 0;
								}
								break;
							}
						}
					}
				}
				else
				{
					*generalStatus = 0;
					additionalStatus->wordSize = 0;
					*remainingPathSize = 0;
					gAppHandleParam[appHandleID].handleParam.responsestatus = NA_SUCCESS;
				}
				break;

			default:
				/* Error */
				CHECKPOINT;
				gAppHandleParam[appHandleID].handleParam.responsestatus = AP_INVALID_PARAM;
				*generalStatus = CIP_GSC_VENDOR_SPECIFIC_ERROR;
				*remainingPathSize = ( gAppMessageParam.messageParamArray[messageParamID].messageParam.networkPath.byteSize >> 1 );
#ifdef USE_API_EXCLUSIVE
				/*----- Put Semaphore -----*/
				cipApp_unlockSemaphore( &(gAppHandleParam[appHandleID]) );
#endif
				return( FALSE );
		}

		/* Free  MessageParam */
		if( gAppMessageParam.messageParamArray[messageParamID].messageParam.networkPath.path != NULL )
		{
			free( gAppMessageParam.messageParamArray[messageParamID].messageParam.networkPath.path );
			gAppMessageParam.messageParamArray[messageParamID].messageParam.networkPath.path = NULL;

		}
		gAppMessageParam.messageParamArray[messageParamID].messageParam.connectionStatus = NA_SUCCESS;
		gAppMessageParam.messageParamArray[messageParamID].fUse = FALSE;

		/*appdbg_printf( "DeallocateMsgParamNum7 = %d\n", --AllocateMsgParamNum );*/


		if( *generalStatus != 0x00 )	/* 0x00 : Success */
		{
			/* Error */
			CHECKPOINT;
#ifdef USE_API_EXCLUSIVE
			/*----- Put Semaphore -----*/
			cipApp_unlockSemaphore( &(gAppHandleParam[appHandleID]) );
#endif
			return( FALSE );
		}
#ifdef USE_API_EXCLUSIVE
	}
	/*----- Put Semaphore -----*/
	cipApp_unlockSemaphore( &(gAppHandleParam[appHandleID]) );
#endif
	/* Suucess */
	return( TRUE );
}

/*---------------------------------------------------------------------------*/
/* CIPApp_sendRequestExplicit												 */
/*---------------------------------------------------------------------------*/
BOOL CIPApp_sendRequestExplicit(		/* Return : "TRUE"	= Success	*/
										/*			"FALSE" = Error 	*/
	CIPAppHandle			appHandleID,
	CIPAppExplicitParam 	messageParamID,
	DWORD					messageID,
	DWORD					requestDataByteSize,
	BYTE*					requestData
)
{
	NA_MessageType					na_msg;
	NA_SendMsgParamType 			sendUCMMParam = { 0 };
	NA_C3MessageParamType			sendClass3Param = { 0 };
	IOVector						vector[5];
	IOVector*						vectorPtr = vector;
	int 							vectorCount = 0;
	BOOL							returnFlag;

	/* Argument check				*/
	if( ( appHandleID < 0 ) || ( appHandleID >= CIPAPP_MAX_APP_HANDLE_NUM ) ||( gAppHandleParam[appHandleID].fUse == FALSE )
	 || ( requestData == NULL )
	 || ( messageParamID < 0 ) || ( messageParamID >= CIPAPP_MAX_MSG_PARAM_NUM ) ||( gAppMessageParam.messageParamArray[messageParamID].fUse == FALSE )
	 || ( appHandleID != gAppMessageParam.messageParamArray[messageParamID].messageParam.appHandle )
	 )
	{
		/* Error */
		if( ( appHandleID >= 0 ) && ( appHandleID < CIPAPP_MAX_APP_HANDLE_NUM ) && ( gAppHandleParam[appHandleID].fUse == TRUE ) )
		{
			gAppHandleParam[appHandleID].handleParam.responsestatus = AP_INVALID_PARAM;
		}
		return( FALSE );
	}
	switch( gAppMessageParam.messageParamArray[messageParamID].messageParam.type )
	{
		case CIPExplicitType_UCMM:
			/*-----na_msg--------------------------- */
			na_msg.iSrvcode = (UINT16)NSID_NAU_MESSAGE_SEND;

			/*-----vector[0]:NA_SendMsgParamType-----*/
			sendUCMMParam.lAppHandle = messageID;
			sendUCMMParam.lTimeout	 = gAppMessageParam.messageParamArray[messageParamID].messageParam.timeoutMilisec;

			vectorPtr->iov_len	= sizeof( sendUCMMParam );
			vectorPtr->iov_base = (void *)&sendUCMMParam;
			vectorPtr++;
			vectorCount++;

			/*-----vector[1]:TargetPath-----*/
			vectorPtr->iov_len = gAppMessageParam.messageParamArray[messageParamID].messageParam.networkPath.byteSize;
			vectorPtr->iov_base = (void *)gAppMessageParam.messageParamArray[messageParamID].messageParam.networkPath.path;
			vectorPtr++;
			vectorCount++;
			break;

		case CIPExplicitType_CLASS3:
			if( gAppMessageParam.messageParamArray[messageParamID].messageParam.connectionStatus == CM_CONNECTION_CLASS_3_TIMEOUT )
			{
				gAppHandleParam[appHandleID].handleParam.responsestatus = gAppMessageParam.messageParamArray[messageParamID].messageParam.connectionStatus;
				gAppMessageParam.messageParamArray[messageParamID].messageParam.connectionStatus = SUCCESS;
				return( FALSE );
			}
			if( requestDataByteSize > gAppMessageParam.messageParamArray[messageParamID].messageParam.explicitMessageMaxSize )
			{
				gAppHandleParam[appHandleID].handleParam.responsestatus = AP_INVALID_PARAM;
				return( FALSE );
			}
			na_msg.iSrvcode = (UINT16)NSID_CLASS3_MESSAGE_SEND;

			/*-----vector[0]:NA_C3ClientMessageParamType-----*/
			sendClass3Param.lAppHandle		  = messageID;
			sendClass3Param.iConnectionHandle = gAppMessageParam.messageParamArray[messageParamID].messageParam.connectionID;
			sendClass3Param.messageParamID	  = messageParamID;

			vectorPtr->iov_len	= sizeof( sendClass3Param );
			vectorPtr->iov_base = (void *)&sendClass3Param;
			vectorPtr++;
			vectorCount++;
			break;

		default:
			/* Error */
			gAppHandleParam[appHandleID].handleParam.responsestatus = AP_INVALID_PARAM;
			return( FALSE );
	}
	/*-----vector[x]:explicitMessage-----*/
	vectorPtr->iov_len	= requestDataByteSize;
	vectorPtr->iov_base = (void*)requestData;
	vectorPtr++;
	vectorCount++;

	returnFlag = CIPApp_sendData( appHandleID,
					CIPApp_getAppIDByName( appHandleID, "NA_TASK" ),
					&na_msg,
					vector,
					vectorCount,
					CIPAPP_EVENTID_TYPE_NORMAL,
					TRUE );

	/* Logging Explicit Message */
#ifdef DEBUG_LOG_EXPLICIT
	CIPMsgLog_put(
		"SEND_EXPLICIT_REQUEST",
		__LINE__,
		messageID,
		(BYTE *)gAppMessageParam.messageParamArray[messageParamID].messageParam.networkPath.path,
		gAppMessageParam.messageParamArray[messageParamID].messageParam.networkPath.byteSize,
		(BYTE *)requestData,
		(int)requestDataByteSize
	);
#endif
	if( returnFlag == TRUE )
	{
		gAppHandleParam[appHandleID].handleParam.responsestatus = NA_SUCCESS;
	}
	else
	{
		gAppHandleParam[appHandleID].handleParam.responsestatus = AP_REQUEST_SEND_ERROR;
	}
	return( returnFlag );
}

#if 0	// nobody calls it
/*---------------------------------------------------------------------------*/
/* CIPApp_sendResponseExplicit												 */
/*---------------------------------------------------------------------------*/
BOOL CIPApp_sendResponseExplicit(
						CIPAppHandle		appHandleID,
						DWORD				messageID,
						DWORD				responseDataSize,
						BYTE*				responseData
)
{
	NA_MessageType				na_msg;
	NA_ExplicitSrvReqParam3Type responseExpMsgParam = { 0 };
	IOVector					vector[5];
	IOVector*					vectorPtr = vector;
	int 						vectorCount = 0;
	BOOL						fSendResult = TRUE;

	/* appHandleID check */
	if( ( appHandleID < 0 ) || ( appHandleID >= CIPAPP_MAX_APP_HANDLE_NUM ) || ( gAppHandleParam[appHandleID].fUse == FALSE ) )
	{
		/* Error */
		return( FALSE );
	}

	/* Argument check */
	if( responseData == NULL )
	{
		gAppHandleParam[appHandleID].handleParam.responsestatus = AP_INVALID_PARAM;
		return( FALSE );
	}
	else
	{
		/*----- na_msg ----- */
		na_msg.iSrvcode = (UINT16)API_SID_RX_EXPLICIT3 | NA_RSP_MSG_FLG;

		/*----- vector[0]:NA_SendMsgParamType -----*/
		responseExpMsgParam.lNaHandle  = messageID;

		vectorPtr->iov_len	= sizeof( NA_ExplicitSrvReqParam3Type );
		vectorPtr->iov_base = (void *)&responseExpMsgParam;
		vectorPtr++;
		vectorCount++;

		/*----- vector[1]:Response Explicit Message -----*/
		vectorPtr->iov_len = responseDataSize;
		vectorPtr->iov_base = (void *)responseData;
		vectorPtr++;
		vectorCount++;
		fSendResult = CIPApp_sendData(
						appHandleID,
						CIPApp_getAppIDByName( appHandleID, "NA_TASK" ),
						&na_msg,
						vector,
						vectorCount,
						CIPAPP_EVENTID_TYPE_NORMAL );
		if( fSendResult != TRUE )
		{
			gAppHandleParam[appHandleID].handleParam.responsestatus = AP_REQUEST_SEND_ERROR;
		}
		else
		{
			gAppHandleParam[appHandleID].handleParam.responsestatus = NA_SUCCESS;
		}

		/* Logging Explicit Message */
#ifdef DEBUG_LOG_EXPLICIT
		CIPMsgLog_put(
			"SEND_EXPLICIT_RESPONSE",
			__LINE__,
			messageID,
			NULL,
			0,
			responseData,
			(int)responseDataSize
		);
#endif
	}
	return( fSendResult );
}
#endif

/*---------------------------------------------------------------------------*/
/* CIPApp_receiveExplicit													 */
/*---------------------------------------------------------------------------*/
int CIPApp_receiveExplicit( 	/* Return : received response data size(byte) */
	CIPAppHandle		appHandleID,
	DWORD*				messageID,
	DWORD				receiveDataBufferByteSize,
	BYTE*				receiveData,
	DWORD				timeoutMilisec, 			/* Timeout period(ms) */
	DWORD*				explicitResponseMaxSize
)
{
	NA_MessageType					 na_msg;
	DWORD							 receiveDataBuffer[ 512 ] = {0};
	int 							 receiveDataSize;
	CIPResponseSendExplicitHeader*	 responseParam;
	CIPAppMessageParam* 			 pMessageParam;
	CIPExplicitServerParam* 		 explicitServerParam;
	CIPRequestReceiveExplicitHeader* explicitReceiveheader;
	DWORD							 naParamSize;
	BYTE*							 explicitServerData;
	BYTE							 requestPathSize;
//	BYTE							 generalStatus;
	DWORD							 classID;
	DWORD							 instanceID;
	BYTE							 serviceCode;
	BYTE							 path[20];
	BYTE							 pathSize;
	BOOL							 fMsgRecvEnd = FALSE;
	BYTE							 *data;
	CIPAppExplicitParam 			 messageParamID;


	/* appHandleID check */
	if( ( appHandleID < 0 ) || ( appHandleID >= CIPAPP_MAX_APP_HANDLE_NUM ) ||( gAppHandleParam[appHandleID].fUse == FALSE ) )
	{
		/* Error */
		return( APP_DATA_NOTUSECODE );
	}
	/* Argument check */
	if( ( messageID == NULL ) || ( receiveData == NULL ) || ( explicitResponseMaxSize == NULL ) )
	{
		/* Error */
		gAppHandleParam[appHandleID].handleParam.responsestatus = AP_INVALID_PARAM;
		return( APP_DATA_NOTUSECODE );
	}

	while( fMsgRecvEnd != TRUE )
	{
		receiveDataSize = CIPApp_receiveData(
									appHandleID,
									&na_msg,
									(BYTE*)receiveDataBuffer,
									sizeof( receiveDataBuffer ),
									timeoutMilisec,
									CIPAPP_EVENTID_TYPE_EXPMSG
							);

		if( receiveDataSize <= 0 )
		{
			/* receive error */
/*			CHECKPOINT;*/
			gAppHandleParam[appHandleID].handleParam.responsestatus = AP_MESSAGE_TIMEOUT;
			fMsgRecvEnd = TRUE;
		}
		else
		{
			gAppHandleParam[appHandleID].handleParam.responsestatus = na_msg.iRespsts;

			switch( na_msg.iSrvcode )
			{
				case ( NSID_NAU_MESSAGE_SEND | NA_RSP_MSG_FLG ):
					/*-----NA_SendMsgParamType-----------*/
					*messageID				= ( (CIPResponseSendUCMMNaParam *)receiveDataBuffer )->param.lAppHandle;
					naParamSize 			= sizeof( CIPResponseSendUCMMNaParam );
					responseParam			= (CIPResponseSendExplicitHeader *)( (BYTE*)receiveDataBuffer + naParamSize );
					receiveDataSize 		-= ( naParamSize + 4 );
					*explicitResponseMaxSize = 0;

					if( receiveDataSize <= receiveDataBufferByteSize )
					{
						memcpy( receiveData, (const void*)&responseParam->header, receiveDataSize );
					}
					else
					{
						gAppHandleParam[appHandleID].handleParam.responsestatus = AP_RESOURCES_UNAVAILABLE;
					}
					fMsgRecvEnd = TRUE;
					break;

				case ( NSID_CLASS3_MESSAGE_SEND | NA_RSP_MSG_FLG ):

					/*-----NA_C3MessageParamType-----------*/
					if( na_msg.iRespsts != NA_SUCCESS )
					{
						messageParamID  = ( (CIPResponseSendClass3NaParam *)receiveDataBuffer )->param.messageParamID;
						gAppMessageParam.messageParamArray[messageParamID].messageParam.connectionStatus = CM_CONNECTION_CLASS_3_TIMEOUT;
						timeoutMilisec = 100;		/* retry receive message with timeout 100ms */
					}
					else
					{
						*messageID		  = ( (CIPResponseSendClass3NaParam *)receiveDataBuffer )->param.lAppHandle;
						naParamSize 	  = sizeof( CIPResponseSendClass3NaParam );
						responseParam		  = (CIPResponseSendExplicitHeader *)( (BYTE*)receiveDataBuffer + naParamSize );
						receiveDataSize 	 -= ( naParamSize + 4 );
						*explicitResponseMaxSize = 0;
						if( receiveDataSize <= receiveDataBufferByteSize )
						{
							memcpy( receiveData, (const void*)&responseParam->header, receiveDataSize );
						}
						else
						{
							gAppHandleParam[appHandleID].handleParam.responsestatus = AP_RESOURCES_UNAVAILABLE;
						}
						fMsgRecvEnd = TRUE;
					}
					break;

				case( NSID_CLASS3_CONNECTION_CLOSE | NA_RSP_MSG_FLG ):
					/* debug *//*printf( "Class3 Explicit Client Response Recieve\n");*/
					/*-----NA_C3ConnectionCloseParamType-----------*/

					pMessageParam	  = (CIPAppMessageParam *)( ( (CIPResponseCloseClass3NaParam *)receiveDataBuffer )->param.lAppHandle );
					if( na_msg.iRespsts == CM_CONNECTION_CLASS_3_TIMEOUT )
					{
						pMessageParam->connectionStatus = CM_CONNECTION_CLASS_3_TIMEOUT;
						timeoutMilisec = 100;		/* retry receive message with timeout 100ms */

					}
					else
					{
						naParamSize 			 = sizeof( CIPResponseCloseClass3NaParam );
						*messageID				 = 0;
						responseParam			 = (CIPResponseSendExplicitHeader *)( (BYTE*)receiveDataBuffer + naParamSize );
						receiveDataSize 		-= ( naParamSize + 4 );
					//	generalStatus			 = responseParam->header.generalStatus;
						*explicitResponseMaxSize = 0;

						if( receiveDataSize <= receiveDataBufferByteSize )
						{
							memcpy( receiveData, (const void*)&responseParam->header, receiveDataSize );
						}
						else
						{
							gAppHandleParam[appHandleID].handleParam.responsestatus = AP_RESOURCES_UNAVAILABLE;
						}
						fMsgRecvEnd = TRUE;
					}
					break;

				case API_SID_RX_EXPLICIT3:
					/*----- NA_ExplicitSrvReqParam3Type -----------*/

					explicitServerParam 		= (CIPExplicitServerParam *)receiveDataBuffer;
					*messageID					= explicitServerParam->param.lNaHandle;
					classID 					= explicitServerParam->param.iClassID;
					instanceID					= explicitServerParam->param.iInstanceID;
					*explicitResponseMaxSize	= explicitServerParam->param.iExplicitMaxSize;
					receiveDataSize 			-= sizeof( CIPExplicitServerParam );

					/*----- ExplicitMessage receiveData -----*/
					explicitReceiveheader		= ( CIPRequestReceiveExplicitHeader* )( explicitServerParam + 1 );
					serviceCode 				= explicitReceiveheader->header.serviceCode;
					requestPathSize 			= explicitReceiveheader->header.requestPathSize;
					receiveDataSize 			-= sizeof(DWORD); /* datasize(DWORD) */
					explicitServerData			= (BYTE*)explicitReceiveheader + sizeof(DWORD)+ ( sizeof(BYTE) << 1 );

					/*----- make ClassID and InstanceID path -----*/
					data = (BYTE*)(&path);
					if( ( classID >= 0 ) && ( classID <= 0xFF ) )
					{
						pathSize = 2;
						*(data++) = CIP_LOGICAL_SEGMENT_CLASS;
						*(data++) = classID;
					}
					else
					{
						pathSize = 4;
						*( data++ ) = CIP_LOGICAL_SEGMENT_CLASS | CIP_LOGICAL_FORMAT_16BIT;
						*( data++ ) = 0;
						*( data++ ) = (BYTE)classID;
						*( data++ ) = (BYTE)( (WORD)classID >> 8);
					}
					if( ( instanceID >= 0 ) && ( instanceID <= 0xFF ) )
					{
						pathSize += 2;
						*(data++) = CIP_LOGICAL_SEGMENT_INSTANCE;
						*(data++) = instanceID;
					}
					else
					{
						pathSize += 4;
						*( data++ ) = CIP_LOGICAL_SEGMENT_INSTANCE | CIP_LOGICAL_FORMAT_16BIT;
						*( data++ ) = 0;
						*( data++ ) = (BYTE)instanceID;
						*( data++ ) = (BYTE)( (WORD)instanceID >> 8 );
					}
					/*----- Check buffersize -----*/
					if( ( receiveDataSize + pathSize ) <= receiveDataBufferByteSize )
					{
						/*----- set data to buffer -----*/
						requestPathSize  = requestPathSize + ( pathSize >> 1);				/* RequestPathSize(WORD) = ClassID/InstanceID/AttributeID */
						*(receiveData++) = serviceCode; 									/* ServiceCode */
						*(receiveData++) = requestPathSize; 								/* RequestPathSize */
						memcpy( receiveData, &path, pathSize ); 							/* RequestPath(ClassID,InstanceID) */
						receiveData += pathSize;
						memcpy( receiveData, explicitServerData, ( receiveDataSize - 2 ) ); /* RequestPath(AttributeID) + RequestParameter */
						receiveDataSize += pathSize;
						gAppHandleParam[appHandleID].handleParam.responsestatus = NA_SUCCESS;

					}
					else
					{
						gAppHandleParam[appHandleID].handleParam.responsestatus = AP_RESOURCES_UNAVAILABLE;
						receiveDataSize += pathSize;
					}
					fMsgRecvEnd = TRUE;
					break;

				default:
					CHECKPOINT;
					receiveDataSize = -1;
					fMsgRecvEnd = TRUE;
					gAppHandleParam[appHandleID].handleParam.responsestatus = AP_INVALID_EXPMESSAGE_RECEIVED;
					break;
			}
		}
	}
	/* Logging Explicit Message */
#ifdef DEBUG_LOG_EXPLICIT
	CIPMsgLog_put(
		"RECEIVE_EXPLICIT",
		__LINE__,
		*messageID,
		NULL,
		0,
		receiveData,
		(int)receiveDataSize
	);
#endif
/*	appdbg_printf("CIPApp_receiveExplicit Return %d \n\n",*messageID ); */
	return( receiveDataSize );
}

#if 0	// nobody calls it
/*---------------------------------------------------------------------------*/
/* CIPUtil_enumEtherNetIPNodes												 */
/*---------------------------------------------------------------------------*/
int CIPUtil_enumEtherNetIPNodes(
							CIPAppHandle	appHandleID,
							DWORD			nodenum,
							DWORD*			nodelist
)
{
	NA_MessageType					na_msg = {0};
	IOVector						vector[5];
	int 							vectorCount = 0;
	int 							receiveDataSize = 0;
	int 							receiveNodeNum = 0;
	DWORD							receiveDataBuffer[ 512 ] = {0};
	CIPResponseNetworkWhoHeader*	resNetworkWhoHeader;
	DWORD*							pdata;
	DWORD							timeoutMilisec = 10000;
	BOOL							fSendResult = TRUE;

	/*----- appHandleID check -----*/
	if( ( appHandleID < 0 ) || ( appHandleID >= CIPAPP_MAX_APP_HANDLE_NUM ) ||( gAppHandleParam[appHandleID].fUse == FALSE ) )
	{
		/* Error */
		mFgwError_pushPoint();
		CHECKPOINT;
		return( APP_DATA_NOTUSECODE);
	}
#ifdef USE_API_EXCLUSIVE
	/*----- Get Semaphore -----*/
	cipApp_lockSemaphore( &(gAppHandleParam[appHandleID]) );
	{
#endif
		/*----- Argument check -----*/
		if( nodelist == NULL )
		{
			/* Error */
			receiveNodeNum = APP_DATA_NOTUSECODE;
			gAppHandleParam[appHandleID].handleParam.responsestatus = AP_INVALID_PARAM;
		}
		else
		{
			/*----- Send Request -----*/
			na_msg.iSrvcode = (UINT16)NSID_NETWORKWHO_REQUEST;
			na_msg.appID = gAppHandleParam[appHandleID].handleParam.thisApp->appID;

			fSendResult = CIPApp_sendData(
								appHandleID,
								CIPApp_getAppIDByName(appHandleID, "NA_TASK"),
								&na_msg,
								vector,
								vectorCount,
								CIPAPP_EVENTID_TYPE_NORMAL );

			if( fSendResult == FALSE )
			{
				/* Error */
				receiveNodeNum = -1;
				gAppHandleParam[appHandleID].handleParam.responsestatus = AP_REQUEST_SEND_ERROR;
			}
			else
			{
				/*----- Receive request response -----*/
				receiveDataSize = CIPApp_receiveData(
									appHandleID,
									&na_msg,
									(BYTE*)receiveDataBuffer,
									sizeof( receiveDataBuffer ),
									timeoutMilisec,
									CIPAPP_EVENTID_TYPE_NORMAL );

				if( receiveDataSize < 0 )
				{
					/* Error */
					receiveNodeNum = -1;
					gAppHandleParam[appHandleID].handleParam.responsestatus = AP_RESPONSE_RECEIVE_ERROR;
				}
				else
				{
					/*----- Response service code check -----*/
					if( na_msg.iSrvcode != (UINT16)( NSID_NETWORKWHO_REQUEST | NA_RSP_MSG_FLG ))
					{
						/* Error */
						receiveNodeNum = APP_DATA_NOTUSECODE;
						gAppHandleParam[appHandleID].handleParam.responsestatus = AP_INVALID_RESPONSE_RECEIVED;
					}
					else
					{
						/*----- Get NA_Status -----*/
						gAppHandleParam[appHandleID].handleParam.responsestatus  = na_msg.iRespsts;
						if( na_msg.iRespsts != NA_SUCCESS)
						{
							/* Error */
							receiveNodeNum = APP_DATA_NOTUSECODE;
						}
						else
						{
							/*----- Get NodeList Number -----*/
							resNetworkWhoHeader = (CIPResponseNetworkWhoHeader *)receiveDataBuffer;
							pdata = (DWORD*)( (BYTE*)receiveDataBuffer + sizeof(CIPResponseNetworkWhoHeader) );

							/*----- Get NodeList -----*/
							receiveNodeNum = resNetworkWhoHeader->lDeviceNodeCnt;
							if( nodenum == 0 )
							{
								gAppHandleParam[appHandleID].handleParam.responsestatus = NA_SUCCESS;
							}
							else if( receiveNodeNum <= nodenum )
							{
								memcpy( nodelist, pdata, (receiveNodeNum * sizeof(DWORD) ) );
								gAppHandleParam[appHandleID].handleParam.responsestatus = NA_SUCCESS;
							}
							else
							{
								gAppHandleParam[appHandleID].handleParam.responsestatus = AP_RESOURCES_UNAVAILABLE;
							}
						}
					}
				}
			}
		}
#ifdef USE_API_EXCLUSIVE
	}
	/*----- Put Semaphore -----*/
	cipApp_unlockSemaphore( &(gAppHandleParam[appHandleID]) );
#endif
	/*----- Return Result -----*/
	return( receiveNodeNum );
}
#endif

/*---------------------------------------------------------------------------*/
/* cipUtil_constructLogicalSegment											 */
/*---------------------------------------------------------------------------*/
DWORD cipUtil_constructLogicalSegment(
									DWORD	ID,
									BYTE	SegmentType,
									BYTE*	writeBuffer,
									WORD	bufferSize
)
{
	int 	returnSize;

	if( writeBuffer != NULL )
	{
		if( ( ID >= 0 ) && ( ID <= 0xFF ) )
		{
			returnSize = 2;

			if( ( bufferSize - returnSize ) >= 0 )
			{
				*( writeBuffer++ ) = SegmentType;
				*( writeBuffer++ ) = ( BYTE )ID;
			}
			else
			{
				/* Error */
				returnSize = 0;
			}
		}
		else if( ( ID > 0xFF ) && ( ID <= 0xFFFF ) )
		{
			returnSize = 4;
			if( ( bufferSize - returnSize ) >= 0 )
			{
				*( writeBuffer++ ) = SegmentType | CIP_LOGICAL_FORMAT_16BIT;	/* 16bit logical address */
				*( writeBuffer++ ) = 0;
				*( writeBuffer++ ) = ( BYTE )ID;
				*( writeBuffer++ ) = ( BYTE )( ( WORD )ID >> 8);
			}
			else
			{
				returnSize = 0;
			}
		}
		else
		{
			/* 32-bit logical address format reserved for future use */
			returnSize = 0;
		}
	}
	else
	{
		/* Error */
		returnSize = 0;
	}
	return( returnSize );
}

/*---------------------------------------------------------------------------*/
/* CIPUtil_constructNetworkPath 											 */
/*---------------------------------------------------------------------------*/
DWORD CIPUtil_constructNetworkPath( 			/* Return : Network Path Size(Byte) */
							CIPNetworkPathInfo* networkPathInfo,
							CIPNetworkPath* 	networkPath
)
{
	int 					i;
	CIPPortSegmentInfo	*portSegment;
	BYTE	*				writeBuffer;
	int 					restBufferSize;
	char					ipAddressBuffer[32];
	struct in_addr		ipAddress;
	int 					ipAddressLength;
	int 					iPadSize = 0;

	if( ( networkPathInfo == NULL ) || ( networkPath == NULL ) )
	{
		return( 0 );
	}

	if( ( writeBuffer = ( BYTE* )networkPath->path ) == NULL )
	{
		/* Error */
		return( 0 );
	}

	portSegment    = networkPathInfo->portSegment;
	restBufferSize = ( int )networkPath->byteSize;

	for( i = 0; i < networkPathInfo->segmentCount; i++ )
	{
		if( portSegment->nodeID <= 0xFF )
		{
			if( portSegment->portID < 0x0F )
			{
				restBufferSize -= 2;
				if( restBufferSize >= 0 )
				{
					*( writeBuffer++ ) = ( BYTE )portSegment->portID;
					*( writeBuffer++ ) = ( BYTE )portSegment->nodeID;
				}
				else
				{
					/* Error */
					return( 0 );
				}
			}
			else
			{
				restBufferSize -= 4;
				if( restBufferSize >= 0 )
				{
					*( writeBuffer++ ) = 0x0F;
					*( writeBuffer++ ) = ( BYTE )portSegment->portID;
					*( writeBuffer++ ) = ( BYTE )( portSegment->portID >> 8 );
					*( writeBuffer++ ) = ( BYTE )portSegment->nodeID;
				}
				else
				{
					/* Error */
					return( 0 );
				}
			}
		}
		else
		{
			ipAddress.s_addr = portSegment->nodeID;
			strcpy( ipAddressBuffer, inet_ntoa( ipAddress ) );
			ipAddressLength = strlen( ipAddressBuffer );

			if(ipAddressLength % 2)
			{
				iPadSize = 1;
			}

			if( portSegment->portID < 0x0F )
			{
				restBufferSize -= ( 2 + ipAddressLength + iPadSize);
				if( restBufferSize >= 0 )
				{
					*( writeBuffer++ ) = ( BYTE )portSegment->portID | 0x10;
					*( writeBuffer++ ) = ( BYTE )ipAddressLength;
					strncpy( (char*)writeBuffer, ipAddressBuffer, ipAddressLength );
					writeBuffer += ipAddressLength;
					if( ipAddressLength % 2 )
					{
						*( writeBuffer++ ) = 0; 	/* Padding */
					}
				}
				else
				{
					/* Error */
					return( 0 );
				}
			}
			else
			{
				restBufferSize -= ( 4 + ipAddressLength + iPadSize);
				if( restBufferSize >= 0 )
				{
					*( writeBuffer++ ) = 0x1F;
					*( writeBuffer++ ) = ( BYTE )portSegment->portID;
					*( writeBuffer++ ) = ( BYTE )( portSegment->portID >> 8 );
					*( writeBuffer++ ) = ( BYTE )ipAddressLength;
					strncpy( (char*)writeBuffer, ipAddressBuffer, ipAddressLength );
					writeBuffer += ipAddressLength;
					if( ipAddressLength % 2 )
					{
						*( writeBuffer++ ) = 0; 	/* Padding */
					}
				}
				else
				{
					/* Error */
					return( 0 );
				}
			}
		}
		portSegment++;
	}
	return( (DWORD)(writeBuffer - (BYTE *)networkPath->path) );
}

/*---------------------------------------------------------------------------*/
/* CIPUtil_constructRequestPathWithCIA	 # CIA : Class, Instance, Attribute  */
/*---------------------------------------------------------------------------*/
DWORD CIPUtil_constructRequestPathWithCIA(		/* Return : Request Path Size(Byte) */
												/*		  :  "0" = Error			*/
	DWORD					classID,
	DWORD					instanceID,
	DWORD					attributeID,
	CIPRequestPath* 		requestPath
)
{
	BYTE*	writeBuffer;
	DWORD	writeSize = 0;
	int 	restBufferSize;

	if(requestPath == NULL)
	{
		return( 0 );
	}
	if( ( writeBuffer = ( BYTE* )requestPath->path ) != NULL )
	{
		restBufferSize = requestPath->byteSize;
	}
	else
	{
		/* Error */
		return( 0 );
	}

	/* Set Class ID 	*/
	if( classID != 0 )
	{
		if( ( writeSize = cipUtil_constructLogicalSegment( classID, CIP_LOGICAL_SEGMENT_CLASS, writeBuffer, restBufferSize ) ) != 0 )
		{
			restBufferSize -= writeSize;
			writeBuffer += writeSize;
		}
		else
		{
			/* Error */
			return( 0 );
		}
	}
	else
	{
		/* Error */
		return( 0 );
	}

	/* Set Instance ID	*/
	if( ( writeSize = cipUtil_constructLogicalSegment( instanceID, CIP_LOGICAL_SEGMENT_INSTANCE, writeBuffer, restBufferSize ) ) != 0 )
	{
		restBufferSize -= writeSize;
		writeBuffer += writeSize;
	}
	else
	{
		/* Error */
		return( 0 );
	}

	/* Set Attribute ID */
	if( attributeID != 0 )
	{
		if( ( writeSize = cipUtil_constructLogicalSegment( attributeID, CIP_LOGICAL_SEGMENT_ATTRIBUTE, writeBuffer, restBufferSize ) ) != 0 )
		{
			restBufferSize -= writeSize;
			writeBuffer += writeSize;
		}
		else
		{
			/* Error */
			return( 0 );
		}
	}
	return( (DWORD)(writeBuffer - (BYTE *)requestPath->path) );
}

#if 0	// nobody calls it
/*---------------------------------------------------------------------------*/
/* CIPUtil_constructRequestPathWithTagName									 */
/*---------------------------------------------------------------------------*/
DWORD CIPUtil_constructRequestPathWithTagName(	/* Return : Request Path Size(Byte) */
												/*		  :  "0" = Error			*/
	CIPTagName* 		tagName,
	CIPRequestPath* 	requestPath
)
{
	int 	returnSize;
	int 	restBufferSize;
	BYTE*	writeBuffer;

	if( (tagName == NULL) || (requestPath == NULL) )
	{
		return( 0 );
	}
	if( requestPath->path == NULL )
	{
		/* Error */
		returnSize = 0;
	}
	else
	{
		writeBuffer 	= requestPath->path;
		restBufferSize	= requestPath->byteSize;

		returnSize = 2 + tagName->byteSize + (tagName->byteSize % 2);
		restBufferSize -= returnSize;
		if( restBufferSize >= 0 )
		{
			*( writeBuffer++ ) = CIP_ANSI_EXTENDED_SYMBOL_SEGMENT;
			*( writeBuffer++ ) = tagName->byteSize;
			strncpy( (char*)writeBuffer, tagName->name, tagName->byteSize );
			if( tagName->byteSize % 2 )
			{
				*( writeBuffer + tagName->byteSize) = 0x00; /* Padding */
			}
		}
		else
		{
			/* Error */
			returnSize = 0;
		}
	}
	return( returnSize );
}
#endif

