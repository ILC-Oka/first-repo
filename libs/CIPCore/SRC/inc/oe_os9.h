/****************************************************************************
**
** File name
** ---------
**
** OE_OS9.H
**
*****************************************************************************
**
** Description
** -----------
**
** Generic Operating Environment (OE) public interfaces.
**
*****************************************************************************
*/
/****************************************************************************
**
** (C)	Copyright OMRON Corporation 2007 : All Rights Reserved
**
*****************************************************************************
*/
#ifndef OE_OS9_H
#define OE_OS9_H

#include <sys/types.h>

#include "os_os9.h"


/****************************************************************************
**
** Data Types
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
**
** Status constants
**
**---------------------------------------------------------------------------
*/
/* #define OE_OK					E_OK 	*/
#define OE_OK						0	//SUCCESS

/*---------------------------------------------------------------------------
**
** OE_ThreadSeedType
**
**---------------------------------------------------------------------------
*/
#define	 OE_TaskSeedType 			OS_ThreadSeedType

/*---------------------------------------------------------------------------
**
** OE_EventType
**
**---------------------------------------------------------------------------
*/
#define	 OE_EventType				event_id

/*---------------------------------------------------------------------------
**
** OE_SemaphoreType
**
**---------------------------------------------------------------------------
*/
#define  OE_SemaphoreType			ID

/*---------------------------------------------------------------------------
**
** OE_MsgBoxType
**
**---------------------------------------------------------------------------
*/
#define	 OE_MsgBoxType				ID

/*---------------------------------------------------------------------------
**
** OE_TaskSeedType
**
** Primitive data type for OE task seed structures.
** This one is just a place holder for whatever the local OS requires.
**
**---------------------------------------------------------------------------
*/

#define TASKRETURN					void
#define TASKPARAM					int lTask_input
#define OE_TaskType 				ID
#define OE_pTaskFuncType			FP
#define OE_TaskPriorityType 		prior_level
#define OE_TaskStackSizeType		u_int32
#define OE_TaskNameType 			char
#define OE_IntHandlerType			void
#define OE_StatusType				int

#if 1
#define OE_TID_NULL 				-1
#define OE_EID_NULL 				-1
#define OE_SID_NULL 				-1
#define OE_MID_NULL 				-1
#else
#define OE_TID_NULL 				0
#define OE_EID_NULL 				0
#define OE_SID_NULL 				0
#define OE_MID_NULL 				0
#endif

/****************************************************************************
**
** Service prototypes local overrides include
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
**
** Task Management Services
**
**---------------------------------------------------------------------------
*/
#define OE_CreateTask( x )
#define OE_StartTask( x, y )				OS_CreateThread( (OS_ThreadSeedType *)( x ), (void *)( y ) )
#define OE_StartTaskISR( x, y )				OS_CreateThread( (OS_ThreadSeedType *)( x ), (void *)( y ) )
#define OE_TerminateTask( x )
#define OE_TerminateSelfTask()				pthread_exit( (void *)NULL )
#define OE_RelinquishTask()					OS_RotateThread()
#define OE_TaskDelay( x )					OS_DelayThread( (unsigned long)( x ) )
#define OE_IdentifyTask( x )				OS_IdentityThread( (thread_t *)( x ) )
#define OE_DisableDispatch()

/*---------------------------------------------------------------------------
**
** Event Services
**
**---------------------------------------------------------------------------
*/
#define OE_CreateEvent( x, y )				OS_CreateEvent( (ID)( x ), (char *)( y ) )
#define OE_ClearEvent( x )
#define OE_ClearEventISR( x )
#define OE_SetEvent( x )					OS_SetEvent( (ID)( x ), 0 )
#define OE_SetEventISR( x )
#define OE_SetEventBit( x, y )				OS_SetEvent( (ID)( x ), (unsigned long)( y ) )
#define OE_SetEventBitISR( x, y )
#define OE_WaitEvent( x )					OS_WaitEvent( (ID)( x ) )

/*---------------------------------------------------------------------------
**
** Semaphore Services
**
**---------------------------------------------------------------------------
*/
#define OE_CreateSemaphore( x, y )			OS_CreateSemaphore( (ID)( x ), (char *)( y ) );
#define OE_GetSemaphore( x )				OS_LockSemaphore( (ID)( x ) )
#define OE_GetSemaphorePoll( x )			OS_TryLockSemaphore( (ID)( x ) )
#define OE_PutSemaphore( x )				OS_UnlockSemaphore( (ID)( x ) )
#define OE_PutSemaphoreIsr( x )

/*---------------------------------------------------------------------------
**
** Critical Services
**
**---------------------------------------------------------------------------
*/
#define OE_EnterIMask( msk )
#define OE_ExitIMask( msk )
#define OE_EnterCritical( x )				OS_EnterCritical( (prior_level)( x ) )
#define OE_ExitCritical( x )				_pthread_setpr( pthread_self(), (prior_level)( x ) )

/*---------------------------------------------------------------------------
**
** Memory block Services
**
**---------------------------------------------------------------------------
*/
#define OE_CreatePool( x, y, z, a )			/* OS_CreatePool( (unsigned long)( y ), (unsigned long)( z ) ) */
#define OE_GetBlock( x, y ) 				/* OS_GetBlock( (void **)( x ) ) */
#define OE_ReleaseBlock( x, y ) 			/* OS_ReleaseBlock( (void *)( y ) ) */

/*---------------------------------------------------------------------------
**
** Message Services
**
**---------------------------------------------------------------------------
*/
#define OE_CreateMsgBox( x, y ) 			OS_CreateMsgBox( (ID)( x ), (char *)( y ) )
#define OE_SendMessage( x, y )				OS_SendMessage( (ID)( x ), (char *)( y ) )
#define OE_SendMessageISR( x, y )			OS_SendMessage( (ID)( x ), (char *)( y ) )
#define OE_ReceiveMessage( x, y )			OS_ReceiveMessage( (ID)( y ), (char **)( x ) )
#define OE_ReceiveMessagePoll( x, y )		OS_ReceiveMessagePoll( (ID)( y ), (char **)( x ) )
#define OE_RefQueueMessage( x, y )			mq_getattr( (mqd_t)( x ), (struct mqd_attr *)( y ) )

/*---------------------------------------------------------------------------
**
** Signal Services
**
**---------------------------------------------------------------------------
*/
#define OE_Signal( x, y )					signal( (int)x, (void *)y )

/*---------------------------------------------------------------------------
**
** Alarm Services
**
**---------------------------------------------------------------------------
*/
#define OE_SetAlarm( x, y )					alm_set( (int)x, (int)y );
#define OE_SetCycleAlarm( x, y )			alm_cycle( (int)x, (int)y );
#define OE_DeleteAlarm( x )					alm_delete( (int)x );

#endif	/* OE_OS9_H */

