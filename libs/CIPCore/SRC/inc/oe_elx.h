/****************************************************************************
**
** File name
** ---------
**
** OE_ELX.H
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
#ifndef OE_ELX_H
#define OE_ELX_H

#include "os_elx.h"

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
#define TASKRETURN                  void
#define TASKPARAM                   INT lTask_input
#define OE_TaskType                 ID
#define OE_pTaskFuncType            FP
#define OE_TaskPriorityType         PRI
#define OE_TaskStackSizeType        INT
#define OE_IntHandlerType           void
#define OE_StatusType               ER

#define OE_TID_NULL                 0
#define OE_EID_NULL                 0
#define OE_SID_NULL                 0
#define OE_MID_NULL                 0

typedef OS_TaskSeedType             OE_TaskSeedType;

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
#define OE_CreateTask( x )                  OS_CreateTask( (OS_TaskSeedType *)(x) )
#define OE_StartTask( x, y )                sta_tsk( (ID)(x), (INT)(y) )
#define OE_TerminateTask( x )               ter_tsk( (ID)(x) )
#define OE_TerminateSelfTask()              ext_tsk()
#define OE_RelinquishTask()                 rot_rdq( TPRI_RUN )
#define OE_TaskDelay( x )                   tslp_tsk( (TMO)(x) )
#define OE_IdentifyTask( x )                get_tid( (ID *)(x) )
#define OE_DisableDispatch()                dis_dsp()

/*---------------------------------------------------------------------------
**
** Event Services
**
**---------------------------------------------------------------------------
*/
#define OE_CreateEvent( x, y )              OS_CreateEvent( (ID)(x), (B *)(y) )
#define OE_ClearEvent( x )                  clr_flg( (ID)(x), (UINT)0 )
#define OE_SetEvent( x )                    set_flg( (ID)(x), (UINT)0x80000000 )
#define OE_SetEventISR( x )                 iset_flg( (ID)(x), (UINT)0x80000000 )
#define OE_SetEventBit( x, y )              set_flg( (ID)(x), (UINT)(y) )
#define OE_SetEventBitISR( x, y )           iset_flg( (ID)(x), (UINT)(y) )
#define OE_WaitEvent( x )                   OS_WaitEvent( (ID)(x) )

/*---------------------------------------------------------------------------
**
** Semaphore Services
**
**---------------------------------------------------------------------------
*/
#define OE_CreateSemaphore( x, y )          OS_CreateSemaphore( (ID)(x), (B *)(y) )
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
#define OE_EnterCritical( x )               dis_dsp()
#define OE_ExitCritical( x )                ena_dsp()

/*---------------------------------------------------------------------------
**
** Memory block Services
**
**---------------------------------------------------------------------------
*/
#define OE_CreatePool( x, y, z, a )         OS_CreatePool( (ID)(x), (INT)(y), (INT)(z), (B *)(a) )
#define OE_ReleaseBlock( x, y )             rel_blf( (ID)(x), (VP)(y) )
#define OE_GetBlock( x, y )                 get_blf( (VP *)(x), (ID)(y) )

/*---------------------------------------------------------------------------
**
** Message Services
**
**---------------------------------------------------------------------------
*/
#define OE_CreateMsgBox( x, y )             OS_CreateMsgBox( (ID)(x), (B *)(y) )
#define OE_SendMessage( x, y )              snd_msg( (ID)(x), (T_MSG *)(y) )
#define OE_ReceiveMessage( x, y )           rcv_msg( (T_MSG **)(x), (ID)(y) )
#define OE_ReceiveMessagePoll( x, y )       prcv_msg( (T_MSG **)(x), (ID)(y) )
#define OE_RefQueueMessage( x, y )          vref_mbc( (INT *)(x), (ID)(y) )

#endif

