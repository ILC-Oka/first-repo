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

#include "CiComm.h"
#include "os_os9.h"

#include <FgwError.h>

/* --------------- CIPCore.ini-file Setting ----------------------- */
#include "def_ini_ext.h"
/* --------------- CIPCore.ini-file Setting End ------------------- */

/****************************************************************************
**
** Private Globals
**
*****************************************************************************
*/
typedef struct  _OS_SemaphoreSeedType
{
    pthread_mutex_t xMutex;
    char            *pName;
}_OS_SemaphoreSeedType;

/* --------------- CIPCore.ini-file Setting ----------------------- */
_OS_ThreadSeedType      *_ThreadSeed;
_OS_EventSeedType       *_EventSeed;
_OS_MsgBoxSeedType      *_MsgBoxSeed;
/* --------------- CIPCore.ini-file Setting End ------------------- */

_OS_SemaphoreSeedType   _SemaphoreSeed[ CIP_NUM_OF_SID ] = 0;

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

/****************************************************************************/
/*                                                                          */
/*                      Thread Management Services                          */
/*                                                                          */
/****************************************************************************/
/*---------------------------------------------------------------------------
** OS_CreateThread()
**---------------------------------------------------------------------------
*/
error_code OS_CreateThread( OS_ThreadSeedType *pThr, void *pArg )
{
    error_code      error;

/*  printf( "%d, 0x%x, %d, %d\n", pThr->xTid, pThr->pFunc, pThr->nPrio, pThr->lStackSize ); */

    if( ( error = pthread_attr_init( &_ThreadSeed[ pThr->xTid ].xAttr ) ) != 0 )
    {
        error_abort( error, pThr->xTid );
    }

    if( ( error = _pthread_attr_setpriority( &_ThreadSeed[ pThr->xTid ].xAttr, pThr->nPrio ) ) != 0 )
    {
        error_abort( error, pThr->xTid );
    }

    if( ( error = pthread_attr_setstacksize( &_ThreadSeed[ pThr->xTid ].xAttr, pThr->lStackSize ) ) != 0 )
    {
        error_abort( error, pThr->xTid );
    }
    if( ( error = pthread_attr_setdetachstate( &_ThreadSeed[ pThr->xTid ].xAttr, PTHREAD_CREATE_DETACHED ) ) != 0 )
    {
        error_abort( error, pThr->xTid );
    }
    _ThreadSeed[ pThr->xTid ].pName = pThr->pName;

    if( ( error = pthread_create( &_ThreadSeed[ pThr->xTid ].xThread, &_ThreadSeed[ pThr->xTid ].xAttr, pThr->pFunc, pArg ) ) != 0 )
    {
        error_abort( error, pThr->xTid );
    }
/*	printf(" Create Thread : %s, %d, %d\n", _ThreadSeed[ pThr->xTid ].pName, pThr->xTid,_ThreadSeed[ pThr->xTid ].xThread );*/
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
    _pthread_status_t   status;
    error_code          error;

    if( ( error = _pthread_getstatus( pthread_self(), &status ) ) != 0 )
    {
        error_abort( error, 0 );
    }
    *pTid = status.tid;
    return( error );
}

/*---------------------------------------------------------------------------
** OS_DelayThread()
**---------------------------------------------------------------------------
*/
void OS_DelayThread( unsigned long lWaitTime )
{
    u_int32 ticks = lWaitTime * CLOCKS_PER_SEC / 1000;
    signal_code sigCode;

    _os_sleep(&ticks, &sigCode);
}

/*---------------------------------------------------------------------------
** OS_RotateThread()
**---------------------------------------------------------------------------
*/
void OS_RotateThread( void )
{
    u_int32 ticks = 1;
    signal_code sigCode;

    _os_sleep(&ticks, &sigCode);
}

/*---------------------------------------------------------------------------
** OS_Join()
**---------------------------------------------------------------------------
*/
error_code OS_Join( ID iTid, void ** pValue )
{
    error_code  error;

    if( ( error = pthread_join( _ThreadSeed[ iTid ].xThread, pValue ) ) != 0 )
    {
        error_abort( error, iTid );
    }
    return( error );
}

/****************************************************************************/
/*                                                                          */
/*                        Semaphore Services                                */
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
    /* printf(" Create Semaphore : %s\n", _SemaphoreSeed[ iSid ].pName ); */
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
/*                          Event Services                                  */
/*                                                                          */
/****************************************************************************/
/*---------------------------------------------------------------------------
** OS_CreateEvent()
**---------------------------------------------------------------------------
*/
error_code OS_CreateEvent( ID iEid, char *pName )
{
    error_code  error;

    if( ( error = pthread_mutex_init( &_EventSeed[ iEid ].xMutex, NULL ) ) != 0 )
    {
        error_abort( error, iEid );
    }

    if( ( error = _os_ev_creat( -1, 1, ( S_IREAD | S_IWRITE ), &_EventSeed[ iEid ].xEid, pName, 0, 0 ) ) != 0 )
    {
        error_abort( error, iEid );
    }
    else
    {
        _EventSeed[ iEid ].pName = pName;
        /*printf( " Create Event : %s\n", _EventSeed[ iEid ].pName );*/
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

    /* printf( " Delete Event : %s\n", _EventSeed[ iEid ].pName ); */
    if( ( error = _os_ev_unlink( _EventSeed[ iEid ].xEid ) ) != 0 )
    {
        error_abort( error, iEid );
    }
    if( ( error = _os_ev_delete( _EventSeed[ iEid ].pName ) ) != 0 )
    {
        error_abort( error, iEid );
    }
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
    error_code      error;
    int32           value;

    if( ( error = pthread_mutex_lock( &_EventSeed[ iEid ].xMutex ) ) != 0 )
    {
        error_abort( error, iEid );
    }

    _EventSeed[ iEid ].lBit |= lBit;

    if( ( error = pthread_mutex_unlock( &_EventSeed[ iEid ].xMutex ) ) != 0 )
    {
        error_abort( error, iEid );
    }

    if( ( error = _os_ev_signal( _EventSeed[ iEid ].xEid, &value, 1 ) ) != 0 )
    {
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
    signal_code     sig_code;
    int32               value;

    if( ( error = _os_ev_wait( _EventSeed[ iEid ].xEid, &value, &sig_code, 1, 1000 ) ) != 0 )
    {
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
/*                          Message Box Services                            */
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

    if( ( error = pthread_mutex_init( &_MsgBoxSeed[ iMid ].xMutex, NULL ) ) != 0 )
    {
        error_abort( error, iMid );
    }

    _MsgBoxSeed[ iMid ].readQueueIndex  = 0;
    _MsgBoxSeed[ iMid ].writeQueueIndex = 0;

    for( i = 0; i < MAX_MSG_QUEUE; i++ )
    {
        _MsgBoxSeed[ iMid ].queueTable[ i ] = NULL;
    }

    if( ( error = _os_ev_creat( -1, 1, ( S_IREAD | S_IWRITE), &_MsgBoxSeed[ iMid ].xEid, pName, 0, 0 ) ) != 0 )
    {
        error_abort( error, iMid );
    }
    else
    {
        _MsgBoxSeed[ iMid ].pName = pName;
        /* printf( " Create Message Box : %s\n", _MsgBoxSeed[ iMid ].pName ); */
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

    /* printf( " Delete MsgBox : %s\n", _MsgBoxSeed[ iMid ].pName ); */
    if( ( error = _os_ev_unlink( _MsgBoxSeed[ iMid ].xEid ) ) != 0 )
    {
        error_abort( error, iMid );
    }
    if( ( error = _os_ev_delete( _MsgBoxSeed[ iMid ].pName ) ) != 0 )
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
error_code OS_SendMessage( ID iMid, void *pMsg )
{
    error_code      error;
    int32           lValue;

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

    if( ( error = _os_ev_signal( _MsgBoxSeed[ iMid ].xEid, &lValue, 1 ) ) != 0 )
    {
        error_abort( error, iMid );
    }
    return( error );
}
/*---------------------------------------------------------------------------
** OS_ReceiveMessage()
**---------------------------------------------------------------------------
*/
error_code  OS_ReceiveMessage( ID iMid, void **pMsg )
{
    error_code      error;
    signal_code     sig_code;
    int32               lValue;

    if( ( error = _os_ev_wait( _MsgBoxSeed[ iMid ].xEid, &lValue, &sig_code, 1, 1000 ) ) != 0 )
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
    error_code              error;
    signal_code             sig_code;
    int32                   lValue;

    if( ( error = _os_ev_read( _MsgBoxSeed[ iMid ].xEid, &lValue ) ) != 0 )
    {
        error_abort( error, iMid );
    }
    else if( lValue == 0 )
    {
        return( -1 );
    }

    if( ( error = _os_ev_wait( _MsgBoxSeed[ iMid ].xEid, &lValue, &sig_code, 1, 1000 ) ) != 0 )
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


#if 0
/****************************************************************************/
/*                                                                          */
/*                          Memory Block Services                           */
/*                                                                          */
/****************************************************************************/
/*---------------------------------------------------------------------------
** OS_CreatePool()
**---------------------------------------------------------------------------
*/
void OS_CreatePool( unsigned long count, unsigned long size )
{
    void                *mem_blk;
    mem_block_list_t    *free_mem;
/*  mem_block_list_t    *tmp_mem; */
    int                 i;
    int                 error;

    if( ( error = pthread_mutex_lock( &mem_blk_mutex ) ) != 0 )
    {
        error_abort( error );
    }

    if( (mem_blk = calloc( count, size ) ) == NULL )
    {
        printf( "Memory Resource Unavailable\n" );
        abort();
    }
    for( i=0; i<count; i++ )
    {
        /* printf( "0x%x\n", (char *)mem_blk + size * i );  */

        free_mem = (mem_block_list_t *)( (char *)mem_blk + size * i );
        free_mem->pNext = Free_mem_list;
        Free_mem_list = free_mem;
    }

    if( ( error = pthread_mutex_unlock( &mem_blk_mutex ) ) != 0 )
    {
        error_abort( error );
    }

#if 0
    printf("\n");

    tmp_mem = Free_mem_list;
    while( tmp_mem != NULL )
    {
        printf( "0x%x\n", tmp_mem );
        tmp_mem = tmp_mem->pNext;
    }
    printf("\n");
#endif
}

/*---------------------------------------------------------------------------
** OS_GetBlock()
**---------------------------------------------------------------------------
*/
void OS_GetBlock( void **p_mem_blk )
{
    mem_block_list_t    *p_free_mem;
    int                 error;

    if( ( error = pthread_mutex_lock( &mem_blk_mutex ) ) != 0 )
    {
        error_abort( error );
    }
/*  printf("0x%x\n", Free_mem_list ); */

    if( Free_mem_list != NULL )
    {
        p_free_mem = Free_mem_list;
        Free_mem_list = p_free_mem->pNext;
        *p_mem_blk = (void *)p_free_mem;
    }
    else
    {
        printf( "Memory Resource Unavailable\n" );
        abort();
    }

    if( ( error = pthread_mutex_unlock( &mem_blk_mutex ) ) != 0 )
    {
        error_abort( error );
    }
}

/*---------------------------------------------------------------------------
** OS_ReleaseBlock()
**---------------------------------------------------------------------------
*/
void OS_ReleaseBlock( void *p_mem_blk )
{
    mem_block_list_t    *p_free_mem;
    int                 error;

    /* メモリブロックチェックを実施する必要有り */

    if( ( error = pthread_mutex_lock( &mem_blk_mutex ) ) != 0 )
    {
        error_abort( error );
    }

    p_free_mem = (mem_block_list_t *)p_mem_blk;
    p_free_mem->pNext = Free_mem_list;
    Free_mem_list = p_free_mem;

/*  printf( "0x%x\n", Free_mem_list ); */

    if( ( error = pthread_mutex_unlock( &mem_blk_mutex ) ) != 0 )
    {
        error_abort( error );
    }
}
#endif

/****************************************************************************/
/*                                                                          */
/*                          Critical Services                               */
/*                                                                          */
/****************************************************************************/
/*---------------------------------------------------------------------------
** OS_EnterCritical()
**---------------------------------------------------------------------------
*/
unsigned long   OS_EnterCritical( prior_level xPri )
{
    _pthread_status_t   status;
    prior_level         thread_pri;
    error_code          error;

    if( ( error = _pthread_getstatus( pthread_self(), &status ) ) != 0 )
    {
        error_abort( error, 0 );
    }

    if( ( error = _pthread_setpr( pthread_self(), xPri ) ) != 0 )
    {
        error_abort( error, 0 );
    }

    return( (unsigned long)status.priority );
}

/****************************************************************************/
/*                                                                          */
/*                  Stack Overflow Callback Function                        */
/*                                                                          */
/****************************************************************************/

#if 0
/* Default stack handler function */
/* typedef to the 1 byte unit so pointer arithmetic is easy */
typedef unsigned char byte;
extern unsigned long _maxstack; /* max stack used so far */
extern byte *_sttop,            /* stack pointer at start */
            *_stbot,            /* deepest stack depth so far*/
            *_mtop,             /* overflow point of stack */
        *__asm_stack_ptr();     /* current stack pointer */
extern int _stklimit;           /* space between stack_ptr and worst (_stbot) */

/*---------------------------------------------------------------------------
** _stkhandler()
**---------------------------------------------------------------------------
*/
/*
_stkHandler()
Check for stack overflow. _stklimit will be set with the negative value of the
number of bytes that the function needs. This function does not take too much
advantage of old information in the globals because old stack checking code
does not update it.
*/
void _stkhandler()
{
byte *sp; /* stack pointer */

/* Figure out what stack limit should really be. This is necessary because we may
have gotten here after an arbitary number of calls to the old stack checking code
which only modifies _stbot.
*/
    fprintf( stderr, "*** Stack Size Expand ***\n"              \
                         " FILE : \"%s \"\n"                \
                         " LINE : %d\n",                    \
                    __FILE__, __LINE__ );
    if ((_stklimit = (sp = __asm_stack_ptr()) - _stbot) < 0)
    {
        _stbot = sp;
        _stklimit = 0;
    }
    if (_stbot <= _mtop)        /* overflow? */
    {
        _stkoverflow();
    }
    _maxstack = _sttop - _stbot; /* reset maximum so far */
}

#if defined(_OSK) || (defined(_OS9000) && defined(_MPF68K))
_asm("__asm_stack_ptr: move.l sp,d0");
_asm(" rts");
#endif
#if defined(_OS9000) && defined(_MPF386)
_asm("__asm_stack_ptr: mov.l %esp,%eax");
_asm(" ret");
#endif

void _stkoverflow( void )
{
    fprintf( stderr, "*** Stack Overflow ***\n"             \
                         " FILE : \"%s \"\n"                \
                         " LINE : %d\n",                    \
                    __FILE__, __LINE__ );
}
#else
/* APT11-033:dummy function for OS9 defect. */
void _stkhandler()
{
}
#endif
