/****************************************************************************
**
** File name
** ---------
**
** os_os9.h
**
*****************************************************************************
**
** Description
** -----------
**
** OS9 specific interface.
**
*****************************************************************************
*/
/****************************************************************************
**
** (C)	Copyright OMRON Corporation 2007 : All Rights Reserved
**
*****************************************************************************
*/



#ifndef OS_OS9_H
#define OS_OS9_H

//linux
#include <pthread.h>
typedef	int				prior_level;
typedef	unsigned long	u_int32;
typedef	unsigned long	error_code;
typedef	pthread_t		thread_t;

#include <stdio.h>
#include <errno.h>

#if 0	//linux
#include <events.h>
#endif

#include <sys/types.h>
#include <pthread.h>

#if 0	//linux
#include <modes.h>
#include <const.h>
#include <alarm.h>
#endif

#include <signal.h>


/****************************************************************************
**
** Data Types
**
*****************************************************************************
*/
typedef void	(*FP)();		/* program start address			*/
typedef	short	ID;

#define	error_abort( code, param1 )							\
		fprintf( stderr, "Panic Occured!\n"					\
						 " FILE   : \"%s \"\n"				\
						 " LINE   : %d\n"					\
						 " CODE   : %s\n"					\
						 " PARAM1 : %d\n",					\
				 __FILE__, __LINE__, strerror( code ), param1 );	\
		OS_DeleteAllEvent();								\
		OS_DeleteAllMsgBox();								\
		abort();

/*---------------------------------------------------------------------------
**
** OS_ThreadSeedType
**
**---------------------------------------------------------------------------
*/

typedef struct OS_ThreadSeedType
{
	ID				xTid;			/* Thread ID			   */
/*	pthread_attr_t	xAttr;		*/	/* Not Use				   */
	FP				pFunc;			/* Thread Function pointer */
	prior_level		nPrio;			/* Thread Prioriry		   */
	u_int32			lStackSize;		/* Thread Stack Size	   */
	char			*pName;			/* Thread Name 			   */
}
OS_ThreadSeedType;

/* --------------- CIPCore.ini-file Setting ----------------------- */
typedef struct	_OS_ThreadSeedType
{
	pthread_t		xThread;
	pthread_attr_t	xAttr;
	char 			*pName;
}_OS_ThreadSeedType;

typedef struct _OS_EventSeedType
{
	event_id			xEid;			/* Event ID	   */
	pthread_mutex_t		xMutex;			/* Mutex 	   */
	unsigned long		lBit;			/* Event Bit   */
	char				*pName;			/* Event Name  */
}
_OS_EventSeedType;

#define	MAX_MSG_QUEUE	32

typedef	struct _OS_MsgBoxSeedType
{
	event_id				xEid;
	pthread_mutex_t			xMutex;
#if 0
	_OS_MsgQueueType		xQueue;
	_OS_MsgQueueType		*pFreeQueue;
	_OS_MsgQueueType		xFreeQueue[ MAX_MSG_QUEUE ];
#else
	UINT32					readQueueIndex;
	UINT32					writeQueueIndex;
	void*					queueTable[ MAX_MSG_QUEUE ];
#endif
	char					*pName;
}_OS_MsgBoxSeedType;
/* --------------- CIPCore.ini-file Setting End ------------------- */

/****************************************************************************
**
** Services
**
*****************************************************************************
*/
EXTFUNC error_code		OS_CreateThread	( OS_ThreadSeedType *pPrm, void *pArg );
EXTFUNC void			OS_TerminateSelfTask( void *pArg );
EXTFUNC error_code		OS_IdentityThread	( thread_t *pTid );
EXTFUNC void 			OS_DelayThread	( unsigned long lTime );
EXTFUNC	void 			OS_RotateThread( void );
EXTFUNC error_code		OS_Join			( ID iTid, void ** pValue );
EXTFUNC	error_code		OS_CreateSemaphore( ID iSid, char *pName );
EXTFUNC	error_code		OS_LockSemaphore( ID iSid );
EXTFUNC	error_code		OS_TryLockSemaphore( ID iSid );
EXTFUNC	error_code		OS_UnlockSemaphore( ID iSid );
EXTFUNC error_code		OS_CreateEvent	( ID ev_id, char *pName );
EXTFUNC error_code		OS_DeleteEvent	( ID iEid );
EXTFUNC void			OS_DeleteAllEvent( void );
EXTFUNC error_code		OS_SetEvent		( ID iEid, unsigned long lBit );
EXTFUNC unsigned long 	OS_WaitEvent	( ID iEid );
EXTFUNC error_code		OS_CreateMsgBox ( ID iMid, char *pName );
EXTFUNC	error_code		OS_DeleteMsgBox	( ID iMid );
EXTFUNC void			OS_DeleteAllMsgBox( void );
EXTFUNC error_code		OS_SendMessage	( ID iMid, void *pMsg );
EXTFUNC error_code		OS_ReceiveMessage( ID iMid, char **pMsg );
EXTFUNC error_code		OS_ReceiveMessagePoll( ID iMid, char **pMsg );
#if 0
EXTFUNC	void			OS_CreatePool	( unsigned long count, unsigned long size );
EXTFUNC	void 			OS_GetBlock		( void** mem_blk );
#endif
EXTFUNC	unsigned long	OS_EnterCritical( prior_level xPri );


EXTFUNC void			_stkoverflow( void );
#endif

