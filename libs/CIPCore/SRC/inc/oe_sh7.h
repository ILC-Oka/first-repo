/****************************************************************************
**
** File name
** ---------
**
** OE_SH7.H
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
** (C)  Copyright OMRON Corporation 2001 : All Rights Reserved
**
*****************************************************************************
*/
#ifndef OE_SH7_H
#define OE_SH7_H

#include "os_sh7.h"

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
#define OE_OK                       E_OK

/*---------------------------------------------------------------------------
**
** OE_EventType
**
**---------------------------------------------------------------------------
*/
#define OE_EventType                ID

/*---------------------------------------------------------------------------
**
** OE_SemaphoreType
**
**---------------------------------------------------------------------------
*/
#define OE_SemaphoreType            ID

/*---------------------------------------------------------------------------
**
** OE_MsgBoxType
**
**---------------------------------------------------------------------------
*/
#define OE_MsgBoxType               ID

/*---------------------------------------------------------------------------
**
** OE_TaskSeedType
**
** Primitive data type for OE task seed structures.
** This one is just a place holder for whatever the local OS requires.
**
**---------------------------------------------------------------------------
*/
#define TASKRETURN                  TASK
#define TASKPARAM                   void
#define OE_TaskType                 ID
#define OE_pTaskFuncType            TASKP
#define OE_TaskPriorityType         TPRI
#define OE_TaskStackSizeType        W
#define OE_TaskNameType             B
#define OE_IntHandlerType           INTHDR
#define OE_StatusType               ER

#define OE_TID_NULL                 0
#define OE_EID_NULL                 0
#define OE_SID_NULL                 0
#define OE_MID_NULL                 0

typedef struct OE_TaskSeedType
{
    OE_TaskType             xTid;
    OE_pTaskFuncType        pRoutine;
    OE_TaskPriorityType     nPrio;
    OE_TaskStackSizeType    lStackSize;
    OE_TaskNameType         *pName;
}
OE_TaskSeedType;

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
#define OE_CreateTask( pPrm )               cre_tsk( (pPrm)->xTid, (pPrm)->pRoutine, (pPrm)->nPrio )
#define OE_StartTask( x, y )                sta_tsk( (ID)(x) )
#define OE_TerminateTask( x )               ter_tsk( (ID)(x) )
#define OE_TerminateSelfTask()              ext_tsk()
#define OE_RelinquishTask()                 rot_rdq( TPRI_RUN )
#define OE_TaskDelay( x )                   wai_tsk( (x) )
#define OE_IdentifyTask( x )                get_tid( (ID *)(x) )
#define OE_DisableDispatch()

/*---------------------------------------------------------------------------
**
** Event Services
**
**---------------------------------------------------------------------------
*/
#define OE_CreateEvent( x, y )              clr_flg( (ID)(x), 0 )
#define OE_ClearEvent( x )                  clr_flg( (ID)(x), 0 )
#define OE_SetEvent( x )                    set_flg( (ID)(x), (UW)0x80000000 )
#define OE_SetEventISR( x )                 iset_flg( (ID)(x), (UW)0x80000000 )
#define OE_SetEventBit( x, y )              set_flg( (ID)(x), (UW)(y) )
#define OE_SetEventBitISR( x, y )           iset_flg( (ID)(x), (UW)(y) )
#define OE_WaitEvent( x )                   OS_WaitEvent( (ID)(x) )

/*---------------------------------------------------------------------------
**
** Semaphore Services
**
**---------------------------------------------------------------------------
*/
#define OE_CreateSemaphore( x, y )
#define OE_GetSemaphore( x )                wai_sem( (ID)(x) )
#define OE_PutSemaphore( x )                sig_sem( (ID)(x) )
#define OE_PutSemaphoreIsr( x )             isig_sem( (ID)(x) )

/*---------------------------------------------------------------------------
**
** Critical Services
**
**---------------------------------------------------------------------------
*/
#define OE_EnterIMask( msk )                OS_EnterIMask( msk )
#define OE_ExitIMask( msk )                 set_imask( msk )
#define OE_EnterCritical( x )               OS_EnterCritical( (TPRI)(x) )
#define OE_ExitCritical( x )                chg_pri( TSK_SELF, (TPRI)(x) )

/*---------------------------------------------------------------------------
**
** Memory block Services
**
**---------------------------------------------------------------------------
*/
#define OE_CreatePool( x, y, z, a )
#define OE_ReleaseBlock( x, y )             rel_blk( (ID)(x), (VP)(y) )
#define OE_GetBlock( x, y )                 get_blk( (VP *)(x), (ID)(y) )

/*---------------------------------------------------------------------------
**
** Message Services
**
**---------------------------------------------------------------------------
*/
#define OE_CreateMsgBox( x, y )
#define OE_SendMessage( x, y )              snd_msg( (ID)(x), (void *)(y) )
#define OE_ReceiveMessage( x, y )           rcv_msg( (void **)(x), (ID)(y) )
#define OE_ReceiveMessagePoll( x, y )       prcv_msg( (void **)(x), (ID)(y) )
#define OE_RefQueueMessage( x, y )

#endif

