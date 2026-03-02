/****************************************************************************
**
** File name
** ---------
**
** OE_HI7700.H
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
** (C)	Copyright OMRON Corporation 2001 : All Rights Reserved
**
*****************************************************************************
*/
#ifndef OE_HI7700_H
#define OE_HI7700_H

#include "os_hi7700.h"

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
#define OE_OK						E_OK

/*---------------------------------------------------------------------------
**
** OE_EventType
**
**---------------------------------------------------------------------------
*/
#define OE_EventType				ID

/*---------------------------------------------------------------------------
**
** OE_SemaphoreType
**
**---------------------------------------------------------------------------
*/
#define OE_SemaphoreType			ID

/*---------------------------------------------------------------------------
**
** OE_MsgBoxType
**
**---------------------------------------------------------------------------
*/
#define OE_MsgBoxType				ID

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
#define TASKPARAM					INT lTask_input
#define OE_TaskType 				ID
#define OE_pTaskFuncType			FP
#define OE_TaskPriorityType 		PRI
#define OE_TaskStackSizeType		W
#define OE_TaskNameType 			B
#define OE_IntHandlerType			void
#define OE_StatusType				ER

#define OE_TID_NULL 				0
#define OE_EID_NULL 				0
#define OE_SID_NULL 				0
#define OE_MID_NULL 				0

typedef struct OE_TaskSeedType
{
	OE_TaskType 			xTid;
	OE_pTaskFuncType		pRoutine;
	OE_TaskPriorityType 	nPrio;
	OE_TaskStackSizeType	lStackSize;
	OE_TaskNameType 		*pName;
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
#define OE_CreateTask( x )					OS_CreateTask( (OS_TaskSeedType *)(x) )
#define OE_StartTask( x, y )				OS_Start_Task( (ID)(x), (INT)(y) )
#define OE_StartTaskISR( x, y ) 			OS_Interrrupt_Start_Task( (ID)(x), (INT)(y) )
#define OE_TerminateTask( x )				OS_Terminate_Task( (ID)(x) )
#define OE_TerminateSelfTask()				OS_Exit_Task()
#define OE_RelinquishTask() 				OS_Task_Rotate( TPRI_SELF )
#define OE_TaskDelay( x )					OS_Wait_Task( (x) )
#define OE_IdentifyTask( x )				OS_Get_Task_Identifier( (ID *)(x) )
#define OE_DisableDispatch()				OS_Disable_Dispatch()

/*---------------------------------------------------------------------------
**
** Event Services
**
**---------------------------------------------------------------------------
*/
#define OE_CreateEvent( x, y )				OS_CreateEvent( (ID)(x), 0 )
#define OE_ClearEvent( x )					OS_Clear_Event_Flag( (ID)(x), 0 )
#define OE_ClearEventISR( x )				OS_Interrupt_Clear_Event_Flag( (ID)(x), 0 )
#define OE_SetEvent( x )					OS_Set_Event_Flag( (ID)(x), (UW)0x80000000 )
#define OE_SetEventISR( x ) 				OS_Interrupt_Set_Event_Flag( (ID)(x), (UW)0x80000000 )
#define OE_SetEventBit( x, y )				OS_Set_Event_Flag( (ID)(x), (UW)(y) )
#define OE_SetEventBitISR( x, y )			OS_Interrupt_Set_Event_Flag( (ID)(x), (UW)(y) )
#define OE_WaitEvent( x )					OS_WaitEvent( (ID)(x) )

/*---------------------------------------------------------------------------
**
** Semaphore Services
**
**---------------------------------------------------------------------------
*/
#define OE_CreateSemaphore( x, y )			OS_CreateSemaphore( (ID)(x), (B *)(y) )
#define OE_GetSemaphore( x )				OS_Wait_Semaphore( (ID)(x) )
#define OE_GetSemaphorePoll( x )			OS_Polland_Request_Semaphore( (ID)(x) )
#define OE_PutSemaphore( x )				OS_Signal_Semaphore( (ID)(x) )
#define OE_PutSemaphoreIsr( x ) 			OS_Interrupt_Signal_Semaphore( (ID)(x) )

/*---------------------------------------------------------------------------
**
** Critical Services
**
**---------------------------------------------------------------------------
*/
#define OE_EnterIMask( msk )				OS_EnterIMask( msk )
#define OE_ExitIMask( msk ) 				set_imask( msk )
#define OE_EnterCritical( x )				OS_EnterCritical( (TPRI)(x) )
#define OE_ExitCritical( x )				OS_Interrrupt_Change_Priority( TSK_SELF, (TPRI)(x) )

/*---------------------------------------------------------------------------
**
** Memory block Services
**
**---------------------------------------------------------------------------
*/
#define OE_CreatePool( x, y, z, a )
#define OE_ReleaseBlock( x, y ) 			OS_Release_Memory_Block( (ID)(x), (VP)(y) )
#define OE_GetBlock( x, y ) 				OS_Get_Memory_Wait( (VP *)(x), (ID)(y) )

/*---------------------------------------------------------------------------
**
** Message Services
**
**---------------------------------------------------------------------------
*/
#define OE_CreateMsgBox( x, y ) 			OS_CreateMsgBox( (ID)(x), (B *)(y) )
#define OE_SendMessage( x, y )				OS_Send_Message( (ID)(x), (T_MSG *)(y) )
#define OE_SendMessageISR( x, y )			OS_Interrupt_Send_Message( (ID)(x), (T_MSG *)(y) )
#define OE_ReceiveMessage( x, y )			OS_Receive_Message_Wait( (T_MSG **)(x), (ID)(y) )
#define OE_ReceiveMessagePoll( x, y )		OS_Receive_Message( (T_MSG **)(x), (ID)(y) )
#define OE_RefQueueMessage( x, y )

#endif

