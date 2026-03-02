/****************************************************************************
**
** (C)  Copyright OMRON Corporation 2007 : All Rights Reserved
**
*****************************************************************************
*/
/****************************************************************************
** Description
** -----------
** OS9 specific OE implementation.
*****************************************************************************
*/
enum {eDebug = 0};

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/msg.h>
//#include <linux/ipc.h>
//#include <linux/msg.h>

#include "CiComm.h"
#include "os_linux.h"

#include <FgwError.h>
extern int iiid;
/* --------------- CIPCore.ini-file Setting ----------------------- */
#include "def_ini_ext.h"
/* --------------- CIPCore.ini-file Setting End ------------------- */

/* for debug */
//#define PRINT_EXECUTE		444

/****************************************************************************
**
** Private Globals
**
*****************************************************************************
*/
typedef struct  _OS_SemaphoreSeedType
{
    pthread_mutex_t			xMutex;
    char*						pName;
}_OS_SemaphoreSeedType;

/* --------------- CIPCore.ini-file Setting ----------------------- */
_OS_ThreadSeedType*		_ThreadSeed;
_OS_EventSeedType *		_EventSeed;
_OS_MsgBoxSeedType*		_MsgBoxSeed;
/* --------------- CIPCore.ini-file Setting End ------------------- */

_OS_SemaphoreSeedType	_SemaphoreSeed[ CIP_NUM_OF_SID ] = {0};


/* for linux porting */
typedef struct {
    long mtype;       /* message type, must be > 0 */
} mess_t;
#define			mess_t_length			0

/****************************************************************************
**
** Private Services
**
*****************************************************************************
*/

/****************************************************************************
**
** Public Services
**
*****************************************************************************
*/

typedef	signed long		int32;
typedef	signed short		int16;

void wait_ms(u_int32 msec){
	struct timeval	tv;

	tv.tv_sec = 0;
	tv.tv_usec = msec * 1000;


	select( 0, NULL, NULL, NULL, &tv );
}

/****************************************************************************/
/*                                                                          */
/*                      Thread Management Services            */
/*                                                                          */
/****************************************************************************/
/*---------------------------------------------------------------------------
** OS_CreateThread()
**---------------------------------------------------------------------------
*/
error_code OS_CreateThread( OS_ThreadSeedType *pThr, void *pArg )
{
	error_code      error;

#if PRINT_EXECUTE
	printf( "CIPCore: OS_CreateThread: %d, 0x%x, %d, %lu\n", pThr->xTid, (unsigned int)pThr->pFunc, pThr->nPrio, pThr->lStackSize );
#endif

    if( ( error = pthread_attr_init( &_ThreadSeed[ pThr->xTid ].xAttr ) ) != 0 )
    {
        error_abort( error, pThr->xTid );
    }

#ifdef LINUX
	if ( pThr->lStackSize >= 16384 )
#endif
	{
		if( ( error = pthread_attr_setstacksize( &_ThreadSeed[ pThr->xTid ].xAttr, pThr->lStackSize ) ) != 0 )
		{
			error_abort( error, pThr->xTid );
		}
	}

#if PRINT_EXECUTE
	printf(" setdetachstate : %s, %d, %d\n", _ThreadSeed[ pThr->xTid ].pName, pThr->xTid, (int)&_ThreadSeed[ pThr->xTid ].xAttr );
#endif

	if( ( error = pthread_attr_setdetachstate( &_ThreadSeed[ pThr->xTid ].xAttr, PTHREAD_CREATE_DETACHED ) ) != 0 )
	{
		error_abort( error, pThr->xTid );
	}
	_ThreadSeed[ pThr->xTid ].pName = pThr->pName;

	if( ( error = pthread_create( &_ThreadSeed[ pThr->xTid ].xThread, &_ThreadSeed[ pThr->xTid ].xAttr, (void*)pThr->pFunc, pArg ) ) != 0 )
	{
		error_abort( error, pThr->xTid );
	}

#if PRINT_EXECUTE
	printf(" Create Thread : %s, %d, %lu\n", _ThreadSeed[ pThr->xTid ].pName, pThr->xTid, _ThreadSeed[ pThr->xTid ].xThread );
#endif

	return( error );
}

/*---------------------------------------------------------------------------
** OS_TerminateSelfTask()
**---------------------------------------------------------------------------
*/
void OS_TerminateSelfTask( void* param )
{
    pthread_exit( param );
}

/*---------------------------------------------------------------------------
** OS_IdentifyThread()
**---------------------------------------------------------------------------
*/
error_code OS_IdentityThread( thread_t *pTid )
{
	if ( pTid )
		*pTid = pthread_self();
	return		0;
}

/*---------------------------------------------------------------------------
** OS_DelayThread()
**---------------------------------------------------------------------------
*/
void OS_DelayThread( unsigned long lWaitTime )
{
	wait_ms( lWaitTime );
}

/*---------------------------------------------------------------------------
** OS_RotateThread()
**---------------------------------------------------------------------------
*/
void OS_RotateThread( void )
{
	wait_ms( 1 );
}

/*---------------------------------------------------------------------------
** OS_Join()
**---------------------------------------------------------------------------
*/
error_code OS_Join( ID iTid, void ** pValue )
{
	error_code  error;

	error = pthread_join( _ThreadSeed[ iTid ].xThread, pValue );
	if( error != 0 )
	{
		error_abort( error, iTid );
	}
	return( error );
}

/****************************************************************************/
/*                                                                          */
/*                        Semaphore Services                  */
/*                                                                          */
/****************************************************************************/
error_code OS_CreateSemaphore( ID iSid, char *pName )
{
	error_code  error;

	if( ( error = pthread_mutex_init( &_SemaphoreSeed[ iSid ].xMutex, NULL ) != 0 ) )
	{
		error_abort( error, iSid );
	}
	_SemaphoreSeed[ iSid ].pName = pName;

#if PRINT_EXECUTE
	printf(" Create Semaphore : %s\n", pName );
#endif

	return( error );
}

/*---------------------------------------------------------------------------
** OS_LockSemaphore()
**---------------------------------------------------------------------------
*/
error_code OS_LockSemaphore( ID iSid )
{
	error_code error;

	if( ( error = pthread_mutex_lock( &_SemaphoreSeed[ iSid ].xMutex ) != 0 ) )
	{
		error_abort( error, iSid );
	}
	return( error );
}

/*---------------------------------------------------------------------------
** OS_TryLockSemaphore()
**---------------------------------------------------------------------------
*/
error_code OS_TryLockSemaphore( ID iSid )
{
	error_code error;

	if( ( error = pthread_mutex_trylock( &_SemaphoreSeed[ iSid ].xMutex ) != 0 ) )
	{
		if( error != EBUSY )
		{
			error_abort( error, iSid );
		}
	}
	return( error );
}

/*---------------------------------------------------------------------------
** OS_UnlockSemaphore()
**---------------------------------------------------------------------------
*/
error_code OS_UnlockSemaphore( ID iSid )
{
	error_code  error;

	if( ( error = pthread_mutex_unlock( &_SemaphoreSeed[ iSid ].xMutex ) != 0 ) )
	{
		error_abort( error, iSid );
	}
	return( error );
}

/****************************************************************************/
/*                                                                          */
/*                          Event Services                    */
/*                                                                          */
/****************************************************************************/
/*---------------------------------------------------------------------------
** OS_CreateEvent()
**---------------------------------------------------------------------------
*/
error_code OS_CreateEvent( ID iEid, char *pName )
{
	int				id;
	error_code  error;

	if( ( error = pthread_mutex_init( &_EventSeed[ iEid ].xMutex, NULL ) ) != 0 )
	{
		error_abort( error, iEid );
	}

	id = msgget( IPC_PRIVATE, ( 0666 | IPC_CREAT ) );
	if( id < 0 )
	{
		error = id;
		error_abort( error, iEid );
	}
	else
	{
		error = 0;
		_EventSeed[ iEid ].xEid = id;
		_EventSeed[ iEid ].pName = pName;
#if PRINT_EXECUTE
		printf( " Create Event:%s(h=%d)\n", _EventSeed[ iEid ].pName, id );
#endif
	}
	return( error );
}

/*---------------------------------------------------------------------------
** OS_DeleteEvent()
**---------------------------------------------------------------------------
*/
error_code OS_DeleteEvent( ID iEid )
{
	error_code  error;

#if PRINT_EXECUTE
	printf( " Delete Event : %s\n", _EventSeed[ iEid ].pName );
#endif

	error = msgctl( _EventSeed[ iEid ].xEid, IPC_RMID, 0 );
	if( error != 0 )
	{
		error_abort( error, iEid );
	}
	_EventSeed[ iEid ].pName = 0;
	return( error );
}

/*---------------------------------------------------------------------------
** OS_DeleteAllEvent()
**---------------------------------------------------------------------------
*/
void OS_DeleteAllEvent( void )
{
	int i;

	for( i=0; i<CIP_NUM_OF_EID; i++ )
	{
		if( _EventSeed[ i ].pName != NULL )
		{
			OS_DeleteEvent( i );
		}
	}
}

/*---------------------------------------------------------------------------
** OS_SetEvent()
**---------------------------------------------------------------------------
*/
error_code OS_SetEvent( ID iEid, unsigned long lBit )
{
	error_code	error;
	mess_t			msg = { 1 };
	size_t			length = mess_t_length;
	int i;
	FILE *fp;
	if( ( error = pthread_mutex_lock( &_EventSeed[ iEid ].xMutex ) ) != 0 )
	{
		error_abort( error, iEid );
	}

	_EventSeed[ iEid ].lBit |= lBit;

	if( ( error = pthread_mutex_unlock( &_EventSeed[ iEid ].xMutex ) ) != 0 )
	{
		error_abort( error, iEid );
	}

	error = msgsnd( _EventSeed[ iEid ].xEid, &msg, length, 0 );
	if( error != 0 )
	{
#if PRINT_EXECUTE
		printf( " OS_SetEvent[%d]%s(%d):err@msgsnd\n", iEid, _EventSeed[ iEid ].pName, _EventSeed[ iEid ].xEid );
#endif
		error_abort( error, iEid );
	}
	return( error );
}

/*---------------------------------------------------------------------------
** OS_WaitEvent()
**---------------------------------------------------------------------------
*/
unsigned long   OS_WaitEvent( ID iEid )
{
	error_code      error;
	unsigned long   lBit;
	mess_t				msg;
	size_t				length = mess_t_length;
FILE *fp;
#if PRINT_EXECUTE
	printf( " OS_WaitEvent[%d] %s(%d)\n", iEid, _EventSeed[ iEid ].pName, _EventSeed[ iEid ].xEid );
#endif


	error = msgrcv( _EventSeed[ iEid ].xEid, &msg, length, 0, 0 );
	if( (int)error < 0 )
	{
#if PRINT_EXECUTE
		printf( " OS_WaitEvent: %s: err@msgrcv\n", _MsgBoxSeed[ iEid ].pName );
#endif
		error_abort( error, iEid );
	}

	if( ( error = pthread_mutex_lock( &_EventSeed[ iEid ].xMutex ) ) != 0 )
	{
		error_abort( error, iEid );
	}

	lBit = _EventSeed[ iEid ].lBit;
	_EventSeed[ iEid ].lBit = 0;

	if( ( error = pthread_mutex_unlock( &_EventSeed[ iEid ].xMutex ) ) != 0 )
	{
		error_abort( error, iEid );
	}
	return( lBit );
}

/****************************************************************************/
/*                                                                          */
/*                          Message Box Services              */
/*                                                                          */
/****************************************************************************/
/*---------------------------------------------------------------------------
** OS_CreateMsgBox()
**---------------------------------------------------------------------------
*/
error_code OS_CreateMsgBox( ID iMid, char *pName )
{
	error_code  error;
	int         i;

	error = pthread_mutex_init( &_MsgBoxSeed[ iMid ].xMutex, NULL );
	if( error != 0 )
	{
		error_abort( error, iMid );
	}

	_MsgBoxSeed[ iMid ].readQueueIndex  = 0;
	_MsgBoxSeed[ iMid ].writeQueueIndex = 0;

	for( i = 0; i < MAX_MSG_QUEUE; i++ )
	{
		_MsgBoxSeed[ iMid ].queueTable[ i ] = NULL;
	}

	i = msgget( IPC_PRIVATE, ( 0666 | IPC_CREAT ) );
	if( i < 0 )
	{
		error = i;
		error_abort( error, iMid );
	}
	else
	{
		error = 0;
		_MsgBoxSeed[ iMid ].xEid = i;
		_MsgBoxSeed[ iMid ].pName = pName;
#if PRINT_EXECUTE
		printf( " Create Message Box : %s\n", _MsgBoxSeed[ iMid ].pName );
#endif
	}
	return( error );
}

/*---------------------------------------------------------------------------
** OS_DeleteMsgBox()
**---------------------------------------------------------------------------
*/
error_code OS_DeleteMsgBox( ID iMid )
{
	error_code  error;

#if PRINT_EXECUTE
	printf( " Delete MsgBox : %s\n", _MsgBoxSeed[ iMid ].pName );
#endif

	error = msgctl( _MsgBoxSeed[ iMid ].xEid, IPC_RMID, 0 );
	_MsgBoxSeed[ iMid ].pName = 0;
	if( error != 0 )
	{
		error_abort( error, iMid );
	}
	return( error );
}

/*---------------------------------------------------------------------------
** OS_DeleteAllMsgBox()
**---------------------------------------------------------------------------
*/
void OS_DeleteAllMsgBox( void )
{
	int i;

	for( i=0; i<CIP_NUM_OF_MID; i++ )
	{
		if( _MsgBoxSeed[ i ].pName != NULL )
		{
			OS_DeleteMsgBox( i );
		}
	}
}


/*---------------------------------------------------------------------------
** OS_SendMessage()
**---------------------------------------------------------------------------
*/
error_code OS_SendMessage( ID iMid, char *pMsg )
{
	error_code      error;
	mess_t				msg = { 1 };
	size_t				length = mess_t_length;

	if( ( error = pthread_mutex_lock( &_MsgBoxSeed[ iMid ].xMutex ) ) != 0 )
	{
		error_abort( error, iMid );
	}

	/* Put message queue */
	{
		UINT32 nextQueueIndex;

		nextQueueIndex = ( _MsgBoxSeed[ iMid ].writeQueueIndex + 1 ) % MAX_MSG_QUEUE;
		if( nextQueueIndex == _MsgBoxSeed[ iMid ].readQueueIndex )
		{
			printf( "Message queue is full!\n" );
			error_abort( error, iMid );
		}
		_MsgBoxSeed[ iMid ].queueTable[ _MsgBoxSeed[ iMid ].writeQueueIndex ] = pMsg;
		_MsgBoxSeed[ iMid ].writeQueueIndex = nextQueueIndex;
	}

	if( ( error = pthread_mutex_unlock( &_MsgBoxSeed[ iMid ].xMutex ) ) != 0 )
	{
		error_abort( error, iMid );
	}

	error = msgsnd( _MsgBoxSeed[ iMid ].xEid, &msg, length, 0 );
	if( error != 0 )
	{
		error_abort( error, iMid );
	}
	return( error );
}
/*---------------------------------------------------------------------------
** OS_ReceiveMessage()
**---------------------------------------------------------------------------
*/
error_code  OS_ReceiveMessage( ID iMid, char **pMsg )
{
	error_code		error;
	mess_t				msg;
	size_t				length = mess_t_length;

	error = msgrcv( _MsgBoxSeed[ iMid ].xEid, &msg, length, 0, 0 );
	if( (int)error < 0 )
	{
		error_abort( error, iMid );
	}

	if( ( error = pthread_mutex_lock( &_MsgBoxSeed[ iMid ].xMutex ) ) != 0 )
	{
		error_abort( error, iMid );
	}

	/* Get message queue */
	if( _MsgBoxSeed[ iMid ].readQueueIndex != _MsgBoxSeed[ iMid ].writeQueueIndex )
	{
		*pMsg = _MsgBoxSeed[ iMid ].queueTable[ _MsgBoxSeed[ iMid ].readQueueIndex ];
		_MsgBoxSeed[ iMid ].readQueueIndex = ( _MsgBoxSeed[ iMid ].readQueueIndex + 1 ) % MAX_MSG_QUEUE;
	}
	else
	{
		printf("Message queue is empty!\n");
		error_abort( error, iMid );
	}

	if( ( error = pthread_mutex_unlock( &_MsgBoxSeed[ iMid ].xMutex ) ) != 0 )
	{
		error_abort( error, iMid );
	}
	return( error );
}
/*---------------------------------------------------------------------------
** OS_ReceiveMessagePoll()
**---------------------------------------------------------------------------
*/
error_code  OS_ReceiveMessagePoll( ID iMid, char **pMsg )
{
	error_code			error;
	mess_t				msg;
	size_t				length = mess_t_length;

	error = msgrcv( _MsgBoxSeed[ iMid ].xEid, &msg, length, 0, IPC_NOWAIT );
	if( (int)error < 0 )
	{
		if (errno == ENOMSG)
		{
			return (-1);
		}

		error_abort( error, iMid );
	}

	if( ( error = pthread_mutex_lock( &_MsgBoxSeed[ iMid ].xMutex ) ) != 0 )
	{
		error_abort( error, iMid );
	}

	/* Get message queue */
	if( _MsgBoxSeed[ iMid ].readQueueIndex != _MsgBoxSeed[ iMid ].writeQueueIndex )
	{
		*pMsg = _MsgBoxSeed[ iMid ].queueTable[ _MsgBoxSeed[ iMid ].readQueueIndex ];
		_MsgBoxSeed[ iMid ].readQueueIndex = ( _MsgBoxSeed[ iMid ].readQueueIndex + 1 ) % MAX_MSG_QUEUE;
	}
	else
	{
		printf("Message queue is empty!\n");
		error_abort( error, iMid );
	}

	if( ( error = pthread_mutex_unlock( &_MsgBoxSeed[ iMid ].xMutex ) ) != 0 )
	{
		error_abort( error, iMid );
	}
	return( error );
}

/****************************************************************************/
/*                                                                          */
/*                          Critical Services                 */
/*                                                                          */
/****************************************************************************/
/*---------------------------------------------------------------------------
** OS_EnterCritical()
**---------------------------------------------------------------------------
*/
unsigned long   OS_EnterCritical( prior_level xPri )
{
	struct sched_param		status;
	pthread_t				tid;
	int						policy;
	int						pri_max;
	int						before;
	error_code				error;

	tid = pthread_self();

	if( ( error = pthread_getschedparam( tid, &policy, &status ) ) != 0 )
	{
		error_abort( error, 0 );
	}

	pri_max = sched_get_priority_max( policy );
	before = status.sched_priority;
	status.sched_priority = pri_max;
		
#if PRINT_EXECUTE
	printf( "OS_EnterCritical: tid=%lu(%d->%d)\n", tid, before, pri_max );
#endif

	if( ( error = pthread_setschedparam( tid, policy, &status ) ) != 0 )
	{
		error_abort( error, 0 );
	}

	return		before;
}

/****************************************************************************/
/*                                                                          */
/*		Stack Overflow Callback Function                        */
/*                                                                          */
/****************************************************************************/

/* APT11-033:dummy function for OS9 defect. */
void _stkhandler() { }

