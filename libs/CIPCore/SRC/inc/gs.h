/****************************************************************************
**
** File name
** ---------
**
** GS.H
**
*****************************************************************************
**
** Description
** -----------
**
** General Services definitions.
**
** This component supports utility features that allow operations which are
** "general" in scope across multiple components.  This basically includes
** memory management, timers, intertask communication (via message queues
** and tribbles) and fault handling.
**
*****************************************************************************
*/
#ifndef GS_H
#define GS_H

/****************************************************************************
**
** Nested Includes - Includes all of the food chain to this point.
**
*****************************************************************************
*/
#include "ab.h" 		/* basic services API public interfaces 		  */
#include "bu.h" 		/* bit utilities collection public interfaces */
#include "uc.h" 		/* utility collection public interfaces 		  */
#include "lq.h" 		/* linked queues public interfaces			  */

#ifdef _OS_HI7700_4_
#include "oe_hi7700.h"	/* operating environment public interfaces(HI7700) */
#endif
#ifdef SH7
#include "oe_sh7.h" 		/* operating environment public interfaces(SH7)	   */
#endif
#ifdef ELX
#include "oe_elx.h" 		/* operating environment public interfaces(ELX-ITRON) */
#endif
#ifdef OS9000
#include "oe_os9.h" 		/* operating environment public interfaces(OS-9) */
#endif
#ifdef LINUX
#include "oe_linux.h" 	/* operating environment public interfaces(linux) */
#endif

#if 0
#include <stdio.h>
#include <stdlib.h>
#endif

/****************************************************************************
**
** Public internal object interface - Constants
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
**
** Task priorities
**
**---------------------------------------------------------------------------
*/
#define CIP_PRI_CRITICAL				PRI_BASE_C0
#define CIP_PRI_SM_TX_SCH				PRI_BASE_C0 		/* SMAC ASIC Scheduled Transmission 	*/
#define CIP_PRI_SM_PARSER				PRI_BASE_C1 		/* SMAC ASIC Receive Parser 			*/
#define CIP_PRI_SM_STATE				PRI_BASE_C2 		/* SMAC ASIC CNet Object				*/

/* --------------- CIPCore.ini-file Setting ----------------------- */
/*#define CIP_PRI_GS_TIMER				PRI_BASE_C1	*/	/* Timer service						*/
/*#define CIP_PRI_NA_SRV				PRI_BASE_C3	*/	/* Core server interface service		*/
/*#define CIP_PRI_NA					PRI_BASE_C3	*/	/* Core application interface service	*/
/*#define CIP_PRI_NA_API				PRI_BASE_C3	*/	/* Core API service 					*/
/* --------------- CIPCore.ini-file Setting End ------------------- */

#define CIP_PRI_SM_CD_STREAM_B		PRI_BASE_C2 		/* ControlNet CD Stream B Submit		*/
#define CIP_PRI_SM_CD_STREAM_C		PRI_BASE_C2 		/* ControlNet CD Stream C Submit		*/
#define CIP_PRI_SM_CD_CONFIG			PRI_BASE_C2 		/* ControlNet CD Configuration			*/
#define CIP_PRI_SM_CD_TX_UNSCH		PRI_BASE_C2 		/* ControlNet CD TX Unscheduled 		*/
#define CIP_PRI_SM_IF					PRI_BASE_C2 		/* ControlNet CD Multi Protocol I/F 	*/
#define CIP_PRI_PC_CD_CONFIG			PRI_BASE_C2 		/* PC21Bus Backplane CD Configuration	*/
#define CIP_PRI_PC_CD_TX_UNSCH		PRI_BASE_C2 		/* PC21Bus Backplane CD TX Unscheduled	*/
#define CIP_PRI_PC_CD_RX_UNSCH		PRI_BASE_C2 		/* PC21Bus Backplane CD RX Unscheduled	*/
#define CIP_PRI_SL_CD_CONFIG			PRI_BASE_C2 		/* Serial CD Configuration				*/
#define CIP_PRI_SL_CD_TX_UNSCH		PRI_BASE_C2 		/* Serial CD TX Unscheduled 			*/
#define CIP_PRI_SL_CD_RX_UNSCH		PRI_BASE_C2 		/* Serial CD RX Unscheduled 			*/
#define CIP_PRI_GN_CD_CONFIG			PRI_BASE_C2 		/* General CD Configuration 			*/
#define CIP_PRI_GN_CD_TX_UNSCH		PRI_BASE_C2 		/* General CD TX Unscheduled			*/
#define CIP_PRI_GN_CD_RX_UNSCH		PRI_BASE_C2 		/* General CD RX Unscheduled			*/

/* --------------- CIPCore.ini-file Setting ----------------------- */
/*#define CIP_PRI_EN_CD_CONFIG		PRI_BASE_C2 	*/	/* Ethernet CD Configuration			*/
/*#define CIP_PRI_EN_CD_TX_UNSCH		PRI_BASE_C2 	*/	/* Ethernet CD TX Unscheduled			*/
/*#define CIP_PRI_EN_CD_PASSIVE_WAIT PRI_BASE_C2 	*/	/* Ethernet CD Encap Msg Passive Wait	*/
/*#define CIP_PRI_EN_CD_OUTGOING		PRI_BASE_C2 	*/	/* Ethernet CD Encap Msg Outgoing		*/
/*#define CIP_PRI_EN_CD_ENCAP_RECV	PRI_BASE_C2 	*/	/* Ethernet CD Encap Msg Receive		*/
/*#define CIP_PRI_EN_CD_ENCAP_SEND	PRI_BASE_C2 	*/	/* Ethernet CD Encap Msg Send			*/
/*#define CIP_PRI_EN_CD_UDP_RECV		PRI_BASE_C2 	*/	/* Ethernet CD Encap UDP Receive		*/
/*#define CIP_PRI_EN_CD_UDP_SEND		PRI_BASE_C2 	*/	/* Ethernet CD Encap UDP Send			*/
/*#define CIP_PRI_EN_CD_CLASS1_RECV	PRI_BASE_C0 	*/	/* Ethernet CD Class1 UDP Receive		*/
/*#define CIP_PRI_EN_CD_CLASS1_SEND	PRI_BASE_C0 	*/	/* Ethernet CD Class1 RPI Send			*/
/*#define CIP_PRI_MR					PRI_BASE_C3 	*/	/* Message Router						*/
/*#define CIP_PRI_NV					PRI_BASE_C3 	*/	/* Non-Volatile Object					*/
/*#define CIP_PRI_UM					PRI_BASE_C4 	*/	/* UCMM processing						*/
/*#define CIP_PRI_ID					PRI_BASE_C4 	*/	/* Identity Object						*/
/*#define CIP_PRI_CM					PRI_BASE_C4 	*/	/* Connection Manager					*/
/*#define CIP_PRI_PT					PRI_BASE_C4 	*/	/* Port Object							*/
/*#define CIP_PRI_EL					PRI_BASE_C4 	*/	/* Ethernet link						*/
/*#define CIP_PRI_EI					PRI_BASE_C2 	*/	/* Ethernet list identity				*/
/*#define CIP_PRI_TP					PRI_BASE_C4 	*/	/* TCP/IP Interface 					*/

/* --------------- CIPCore.ini-file Setting End ------------------- */

#define CIP_PRI_TN						PRI_BASE_C4 		/* Tag name server						*/
#define CIP_PRI_SY						PRI_BASE_C4 		/* Assembly Object Server				*/
#define CIP_PRI_CN						PRI_BASE_C4 		/* ControlNet Object					*/
#define CIP_PRI_CC						PRI_BASE_C4 		/* CNet Connection/Scheduling Object	*/
#define CIP_PRI_KP_MSG					PRI_BASE_C4 		/* Keeper Message Object				*/
#define CIP_PRI_KP_SEQ					PRI_BASE_C4 		/* Keeper Sequence Object				*/
#define CIP_PRI_ER						PRI_BASE_C4 		/* Ethernet realtime driver 			*/
#define CIP_PRI_EV						PRI_BASE_C3 		/* Ethernet non-volatile storage util	*/

/*---------------------------------------------------------------------------
**
** Panic module codes
**
**---------------------------------------------------------------------------
*/
#if 0
	#define GS_PANIC_CODE						1
	#define CB_PANIC_CODE						2

	#ifdef CD_PC_OBJECTS
		#define PC_CD_RX_UNSCH_PANIC_CODE		3
	#endif

	#ifdef CD_SL_OBJECTS
		#define SL_CD_RX_UNSCH_PANIC_CODE		4
	#endif

	#define NA_PANIC_CODE						5
	#define OS_PANIC_CODE						6
#endif

/****************************************************************************
**
** OS Data Types
**
*****************************************************************************
*/
typedef OE_TaskType 						GS_TaskType;
typedef OE_SemaphoreType				GS_SemaphoreType;
typedef OE_EventType						GS_EventType;
typedef OE_MsgBoxType					GS_MsgBoxType;
typedef OE_IntHandlerType				GS_IntHandlerType;
typedef OE_pTaskFuncType				GS_TaskFuncType;
typedef OE_TaskPriorityType 			GS_TaskPriorityType;
typedef unsigned long					GS_IntMaskType;
typedef OE_StatusType					GS_StatusType;

#define GS_TID_NULL 						OE_TID_NULL
#define GS_EID_NULL 						OE_EID_NULL
#define GS_SID_NULL 						OE_SID_NULL
#define GS_MID_NULL 						OE_MID_NULL

typedef OE_TaskSeedType 			GS_TaskSeedType;

typedef struct	GS_EventSeedType
{
	GS_EventType		xEid;
#ifdef OS9000
	UINT8				*pName;
#else
	char*				pName;
#endif
}
GS_EventSeedType;

typedef struct	GS_SemaphoreSeedType
{
	GS_SemaphoreType	xSid;
#ifdef OS9000
	UINT8				*pName;
#else
	char*				pName;
#endif
}
GS_SemaphoreSeedType;

typedef struct	GS_MsgBoxSeedType
{
	GS_MsgBoxType		xMid;
#ifdef OS9000
	UINT8				*pName;
#else
	char*				pName;
#endif
}
GS_MsgBoxSeedType;

/****************************************************************************
**
** Symbols
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
**
** Status constants
**
**---------------------------------------------------------------------------
*/
#define GS_OK							OE_OK

/*---------------------------------------------------------------------------
**
** Interrupt mask level.
**
**---------------------------------------------------------------------------
*/
/*#define GS_ALL_INT_MASK_LEVEL			( PRI_BASE_C0 + 512 )*/
#define GS_ALL_INT_MASK_LEVEL			0xFFFF

/* #define GS_CIP_INT_MASK_LEVEL		CIP_INT_MASK_LEVEL */

/*---------------------------------------------------------------------------
**
** Invalid event, message queue and task ids used by GS.
** (Remapped from their OE equivalents.)
** Special event ID that indicates no change in which event to use.
** (As opposed to using no event at all.)
**
**---------------------------------------------------------------------------
*/
#define GS_NO_QUEUE 					( (GS_MsgQueueType)NULL )

/*---------------------------------------------------------------------------
**
** This is the millisecond value used by GS for the maximum timeout time.
**
** The timer service algorithm used by the GS may momentarily set timers
** negative during processing, so signed long is used to represent timers.
** In addition, the timer algorithm encodes current time values relative
** to a positive timer reference value so the raw value stored in the
** timer may actually be as large as twice the original value.	For these
** reasons, the maximum representable timer value is 1/2 positive span
** (or 1/4 of the total span).
**
**---------------------------------------------------------------------------
*/
#define GS_MAX_TIMEOUT					0x3FFFFFFFL

/*---------------------------------------------------------------------------
**
** GS Timebase in Milliseconds
**
**---------------------------------------------------------------------------
*/
#define GS_TICKPERIOD					CIP_TIMER_TICK_PRIOD

/****************************************************************************
**
** Data Types
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
**
** GS timer time values (in milliseconds).	Signed arithmetic is needed by
** the timer algorithm to correctly handle timing out timers with timeouts
** that are not multiples of the clock tick.  At the final tick before the
** timer times out, it will be less than one clock tick and subtraction
** will produce a negative number.	At the next traversal of the active
** timers list, the "delta" value will be bigger than the smallest timer
** and this will also produce a negative time when updating the minimum
** value timer.
**
**---------------------------------------------------------------------------
*/
typedef INT32	GS_MSecType;

/*---------------------------------------------------------------------------
**
** Intertask message queue ids.
**
**---------------------------------------------------------------------------
*/
typedef struct gs_MsgQueueHeadNodeType	*GS_MsgQueueType;

/*---------------------------------------------------------------------------
**
** GS timer operating mode types.
** The supported timer modes are differentiated by their retrigger actions.
**
**---------------------------------------------------------------------------
*/
typedef enum GS_TimerModeType
{
	TIMER_DUMMY,		/* used to mark the timers dummy head node	  */
	TIMER_ONE_SHOT	/* start timer, after 1st expiration wait	  */
}
GS_TimerModeType;

/*---------------------------------------------------------------------------
**
** GS timer expiration notification mode types.
** The supported timer notification modes are differentiated by how they
** signal the timer expiration.
**
**---------------------------------------------------------------------------
*/
typedef enum GS_TimerNotifyType
{
	TIMER_NOP,					/*	  No-op 								  */
	TIMER_PUT_BIT_MSG,		/*	  Putting a bit msg into a msg queue	  */
	TIMER_PUT_LINKED_MSG		/*	  Putting a linked msg into a msg queue   */
}
GS_TimerNotifyType;

/*---------------------------------------------------------------------------
**
** A timer ID is just a pointer to timer block.
**
**---------------------------------------------------------------------------
*/
typedef struct gs_TimerBlkType	*GS_TimerType;

/*---------------------------------------------------------------------------
**
** Typedefs of all the possible variations of timer notification parameters.
**
**---------------------------------------------------------------------------
*/
typedef struct GS_TimerBitMsgParams
{
	GS_MsgQueueType	xMsgQ;			/* notify msg queue id			   */
	UINT16				iBitMsg;		/* the bit message to queue 	   */
}
GS_TimerBitMsgParams;

typedef struct GS_TimerLinkedMsgParams
{
	GS_MsgQueueType	xMsgQ;			/* notify msg queue id			   */
	void*				pNotifyData;	/* ptr to message to queue		   */
}
GS_TimerLinkedMsgParams;

/*---------------------------------------------------------------------------
**
** Union of all the possible variations of timer notification parameters.
**
**---------------------------------------------------------------------------
*/
typedef union GS_TimerParams
{
	GS_TimerBitMsgParams			sBitMsg;
	GS_TimerLinkedMsgParams		sLinkedMsg;
}
GS_TimerParams;

/*---------------------------------------------------------------------------
**
** A timer block is the internal control structure used to manage timers.
** It contains forward and back links, the current time, the retrigger time,
** the timer retrigger mode (continuous, one-shot, or one-use), the timer
** notification mode, and, finally, the notification parameters, which vary
** with the type of timer block.
**
**---------------------------------------------------------------------------
*/
typedef struct gs_TimerBlkType
{
	LQ_DOUBLE_LINK_HEADER( gs_TimerBlkType );
	GS_TimerModeType		eTmode; 	   /* timer retrigger mode			*/
	GS_TimerNotifyType	eNotify;	   /* timer notify mode 			*/
	GS_MSecType 			nMSec;		   /* current delay time			*/
	GS_MSecType 			nRetrigger;    /* timer retrigger time			*/
	GS_TimerParams		usParams;	   /* union of parameter structures */
}
gs_TimerBlkType;

/****************************************************************************
**
** Tribble Data Types
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
**
** A macro which lays down the "invariant" part of all tribble structures,
** which is the header.  The parameter areas of tribbles are specific to the
** individual tribble types.
**
**---------------------------------------------------------------------------
*/
#define GS_TRRBL_HEADER 					\
	LQ_SINGLE_LINK_HEADER( GS_TrrblType );	\
	TrrblRequestType	  eRequest; 		\
	StatusType			  eStatus;			\
	GS_MsgQueueType 	  xReturnQueue

/*---------------------------------------------------------------------------
**
** This tribble type is the "fundamental" tribble type.  It consists of
** the standard header with no additional parameters.  Quite a number of
** simple tribble operations require only the request/response code and for
** these, this type is sufficient.
**
**---------------------------------------------------------------------------
*/
typedef struct GS_TrrblType
{
	GS_TRRBL_HEADER;
}
GS_TrrblType;

/*---------------------------------------------------------------------------
**
** This tribble type is used to deliver high priority "bit" messages that
** bypass all other linked messages in a message queue.  Tribbles of this
** type are resident ONLY inside of message queue dummy head nodes.
**
**---------------------------------------------------------------------------
*/
typedef struct GS_BitMsgTrrblType
{
	GS_TRRBL_HEADER;
	UINT16	iBitMsg;
	UINT16	iActiveTimer;
}
GS_BitMsgTrrblType;

/****************************************************************************
**
** Private Data Types (made public for interface reasons)
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
**
** A message queue head node is the internal control structure used to manage
** message queues.	It contains a forward link to the first msg in the queue
** and a back link to the last msg in the queue.  The first two fields can
** be overlaid by the structure type LQ_SingleLinkQueueHeadType.
**
** It also contains the event id of the event which is used to synchronize
** puts and takes from the queue.  It also contains is the task id of the
** one (and only) task which is permitted to block and wait for messages in
** the queue (this task is known as the task which "owns" the queue).
**
** In addition, the message queue head node contains a statically allocated
** tribble of type GS_BitMsgTrrblType resident in the head node.  This
** tribble what is returned for high priority "bit" messages that bypass all
** the linked messages.  In order to properly deal with synchronization
** issues, the head node also contains a private copy of a 16-bit word that
** holds all bits that have been set since the last "Take" from the queue.
** "Taking" from the queue copies all bits that are set into the tribble
** and clears all the bits in the private copy.
**
** In addition to the normal fields of the queue head node, there are two
** optional debug fields: iDepth and iMaxDepth.  These counters are used
** for monitoring depth (number of entries) in the queue.  The current depth
** and maximum depth since startup are recorded in these variables.  This
** optional feature may be enabled and disabled by the debugging switch
** DEBUG_TRACK_QUEUE_DEPTH.
**
** Although it is a GS private datatype, this typedef had to be made public
** for certain macro expansions and debugging services.  This is why the
** datatype GS_MsgQueueType defined above allows the structure to be "hidden".
**
**---------------------------------------------------------------------------
*/
typedef struct gs_MsgQueueHeadNodeType
{
	GS_TrrblType*			pNext; 			/* ptr to next message in queue 	*/
	GS_TrrblType*			pLast; 			/* ptr to last message in queue 	*/
	GS_EventType			xEv;				/* event associated with queue		*/
	GS_TaskType 			xTid;				/* task id that blocks on queue 	*/
	GS_BitMsgTrrblType	sBitMsgTrrbl;		/* bit message tribble				*/
	UINT16					iMsgQueueCount;
}
gs_MsgQueueHeadNodeType;


/****************************************************************************
**
** Public Service Definitions
**
*****************************************************************************
*/
#ifdef	GS_USE_APP_TIMER_TRIGGER
extern GS_MsgQueueType GS_xQid;
#endif
/*
** timer
*/
EXTFUNC TASKRETURN	GS_TimerTask					( TASKPARAM );
EXTFUNC BOOL8			GS_DelLinkedMsgTimerCriti	( GS_TimerType pTmr );
EXTFUNC GS_TimerType	GS_NewTimer 					( GS_MSecType nDelay, GS_MSecType nRetrigger );
EXTFUNC GS_TimerType	GS_NewTimerCriti				( GS_MSecType nDelay, GS_MSecType nRetrigger );
EXTFUNC GS_TimerType	GS_NewBitMsgTimer			( GS_MSecType nDelay, GS_MSecType nRetrigger, GS_MsgQueueType xQid, UINT16 iBitMsg );
EXTFUNC GS_TimerType	GS_NewLinkedMsgTimer			( GS_MSecType nDelay, GS_MSecType nRetrigger, GS_MsgQueueType xQid, void *pData );
EXTFUNC GS_TimerType	GS_NewLinkedMsgTimerCriti	( GS_MSecType nDelay, GS_MSecType nRetrigger, GS_MsgQueueType xQid, void *pData );
EXTFUNC void			GS_StartLinkedMsgTimer		( GS_TimerType pTmr );
EXTFUNC void			GS_StartLinkedMsgTimerCriti ( GS_TimerType pTmr );
EXTFUNC void			GS_StopBitMsgTimer			( GS_TimerType pTmr );
EXTFUNC BOOL8			GS_StopLinkedMsgTimer		( GS_TimerType pTmr );
EXTFUNC void			GS_RetriggerTimer			( GS_TimerType pTmr );
EXTFUNC BOOL8			GS_RetriggerTimerCriti		( GS_TimerType pTmr );
EXTFUNC void			GS_RestartBitMsgTimer		( GS_TimerType pTmr );
EXTFUNC void			GS_ReloadBitMsgTimer			( GS_TimerType pTmr, GS_MSecType nRetrigger );
EXTFUNC void			GS_ReloadBitMsgTimerCriti	( GS_TimerType pTmr, GS_MSecType nRetrigger );
EXTFUNC void			GS_ReloadLinkedMsgTimer 	( GS_TimerType pTmr, GS_MSecType nRetrigger, void *pData );
EXTFUNC UINT32		GS_GetSystemCount			( void );
/*
** message
*/
EXTFUNC GS_MsgQueueType GS_NewMsgQueue			( GS_EventType xEv );
EXTFUNC void			GS_NewMsgQueueStatic			( GS_EventType xEv, gs_MsgQueueHeadNodeType *pQ );
EXTFUNC void			GS_PutMsgQueue				( GS_MsgQueueType xQueue, void *pMsg );

#define GS_PutMsgQueueCriti( pQ, pMsg ) 							\
{																	\
	LQ_PutSingleLinkQueue( (pQ), (pMsg) );							\
	(pQ)->iMsgQueueCount++; 										\
	GS_SetEvent( (pQ)->xEv );										\
}

EXTFUNC void*			GS_TakeMsgQueue			( GS_MsgQueueType xQueue );
EXTFUNC void*			GS_TakeMsgQueueCriti		( GS_MsgQueueType xQueue );
EXTFUNC void*			GS_TakeMsgQueuePair		( GS_MsgQueueType pQHi, GS_MsgQueueType pQLo );

#define GS_GetMsgQueueCount( pQ )				( (pQ)->iMsgQueueCount )

EXTFUNC void*			GS_AllocateTrrbl			( UINT16 iSize );
EXTFUNC void*			GS_AllocateTrrblCriti	( UINT16 iSize );

#define GS_NewTrrbl( TrrblType )					(TrrblType *)GS_AllocateTrrbl( sizeof( TrrblType ) )
#define GS_NewTrrblCriti( TrrblType )				(TrrblType *)GS_AllocateTrrblCriti( sizeof( TrrblType ) )
#define GS_PutMsgQueueBits( pQ, iBits ) 			GS_SetEventBit( (pQ)->xEv, iBits )
#define GS_PutMsgQueueBitsIsr( pQ, iBits )		GS_SetEventBitIsr( (pQ)->xEv, iBits )

#define GS_DeleteTrrbl( pTrrbl )									\
{																	\
	if( ( (GS_TrrblType*)(pTrrbl) )->eRequest != TREQ_BIT_MSG ) 	\
	{																\
		GS_Free( pTrrbl );											\
	}																\
}

#define GS_DeleteTrrblCriti( pTrrbl )								\
{																	\
	if( ( (GS_TrrblType*)(pTrrbl) )->eRequest != TREQ_BIT_MSG ) 	\
	{																\
		GS_FreeCriti( pTrrbl ); 									\
	}																\
}

#define GS_ReturnTrrbl( pTrrbl )									\
{																	\
	if( (pTrrbl)->xReturnQueue != GS_NO_QUEUE ) 					\
	{																\
		GS_PutMsgQueue( (pTrrbl)->xReturnQueue, (pTrrbl) ); 		\
	}																\
	else															\
	{																\
		GS_DeleteTrrbl( (pTrrbl) ); 								\
	}																\
}

#define GS_ReturnTrrblCombuf( pTrrbl )								\
{																	\
	if( (pTrrbl)->xReturnQueue != GS_NO_QUEUE ) 					\
	{																\
		GS_PutMsgQueue( (pTrrbl)->xReturnQueue, (pTrrbl) ); 		\
	}																\
	else															\
	{																\
		if( (pTrrbl)->pComBuf ) 									\
		{															\
			CB_DeleteComBuf( (pTrrbl)->pComBuf );					\
		}															\
		GS_DeleteTrrbl( (pTrrbl) ); 								\
	}																\
}

#define GS_DeleteTrrblAndComBuf( pTrrbl )							\
{																	\
	if( (pTrrbl)->pComBuf ) 										\
	{																\
		CB_DeleteComBuf( (pTrrbl)->pComBuf );						\
	}																\
	GS_Free( (pTrrbl) );											\
}

/*
** heap
*/
EXTFUNC void			GS_Free 					( void *pBlock );
EXTFUNC void			GS_FreeCriti				( void *pBlock );
EXTFUNC void*			GS_Malloc					( UINT16 iSize );
EXTFUNC void*			GS_MallocCriti 			( UINT16 iSize );
EXTFUNC void*			GS_MallocStatic			( UINT16 iSize );
EXTFUNC void			GS_GetHeapBlocks			( NA_DgGetHeapBlocksType *pNaDgGetHeapBlocks );
/*
** task
*/
EXTFUNC GS_MsgQueueType GS_NewTskMsg				( GS_TaskType xTid, GS_EventType xEv );

#define GS_NewTskMsgStatic( xTd, xEv, pH )							\
{																	\
	GS_NewMsgQueueStatic( (xEv), (gs_MsgQueueHeadNodeType *)(pH) ); \
	(pH)->xTid = xTd;												\
}

#define GS_CreateTask( x )							OE_CreateTask( (x) )
#define GS_StartTask( x, y )						OE_StartTask( (x), (y) )
#define GS_StartTaskIsr( x, y )					OE_StartTaskISR( (x), (y) )
#define GS_TerminateTask( x )						OE_TerminateTask( (x) )
#define GS_TerminateSelfTask()						OE_TerminateSelfTask()
#define GS_RelinquishTask() 						OE_RelinquishTask()
#define GS_DelayTask( x )							OE_TaskDelay( ( (UINT32)(x) / CIP_OS_SYSTEM_CLOCK ) + 1  )
#define GS_IdentifyTask( x )						OE_IdentifyTask( (x) )
#define GS_DisableDispatch()						(UINT32)OE_EnterCritical( GS_ALL_INT_MASK_LEVEL )
/*
** event
*/
#define GS_CreateEvent( x, y )						OE_CreateEvent( (x), (y) )
#define GS_ClearEvent( x )							OE_ClearEvent( (x) )
#define GS_ClearEventIsr( x )						OE_ClearEventISR( (x) )
#define GS_SetEvent( x )							OE_SetEvent( (x) )
#define GS_SetEventIsr( x ) 						OE_SetEventISR( (x) )
#define GS_SetEventBit( x, y )						OE_SetEventBit( (x), (y) )
#define GS_SetEventBitIsr( x, y )					OE_SetEventBitISR( (x), (y) )
#define GS_WaitEvent( x )							( UINT32 )OE_WaitEvent( (x) )

/*
** semaphore
*/
#define GS_CreateSemaphore( x, y )					OE_CreateSemaphore( (x), (y) )
#define GS_GetSemaphore( x )						OE_GetSemaphore( (x) )
#define GS_GetSemaphorePoll( x )					OE_GetSemaphorePoll( (x) )
#define GS_PutSemaphore( x )						OE_PutSemaphore( (x) )
#define GS_PutSemaphoreIsr( x ) 					OE_PutSemaphoreIsr( (x) )
/*
** memory block
*/
#define GS_CreatePool( x, y, z, a ) 				OE_CreatePool( (x), (y), (z), (a) )
#define GS_GetBlock( x, y ) 						OE_GetBlock( (x), (y) )
#define GS_ReleaseBlock( x, y ) 					OE_ReleaseBlock( (x), (y) )

/*
** message
*/
#define GS_CreateMsgBox( x, y ) 					OE_CreateMsgBox( (x), (y) )
#define GS_SendMessage( x, y )						OE_SendMessage( (x), (y) )
#define GS_SendMessageIsr( x, y )					OE_SendMessageISR( (x), (y) )
#define GS_ReceiveMessage( x, y )					OE_ReceiveMessage( (x), (y) )
#define GS_ReceiveMessagePoll( x, y )				OE_ReceiveMessagePoll( (x), (y) )
#define GS_RefQueueMessage( x, y )				OE_RefQueueMessage( (x), (y) )

/*
** critical
*/
#define GS_EnterIMask( x )							( GS_IntMaskType )OE_EnterIMask( (GS_IntMaskType)(x) )
#define GS_ExitIMask( x )							OE_ExitIMask( (GS_IntMaskType)(x) )

#if	defined ( LINUX )
	#define GS_EnterCritical()						(UINT32)OE_EnterCritical( GS_ALL_INT_MASK_LEVEL )
	#define GS_ExitCritical( x )					OE_ExitCritical( x )
#elif	defined ( OS9000 )
	#define GS_EnterCritical()						(UINT32)OE_EnterCritical( GS_ALL_INT_MASK_LEVEL )
	#define GS_ExitCritical( x )					OE_ExitCritical( x )
#elif defined ( SH7 )
	#define GS_EnterCritical()						(UINT32)GS_EnterIMask( GS_CIP_INT_MASK_LEVEL )
	#define GS_ExitCritical( x )					GS_ExitIMask( x )
#else
	#define GS_EnterCritical()						(UINT32)GS_EnterIMask( GS_ALL_INT_MASK_LEVEL )
	#define GS_ExitCritical( x )					GS_ExitIMask( x )
#endif

/*
** measure
*/
#ifdef BUILD_MES
	#define GS_MeasurePoint( x, y )
	#define GS_RotReqPoint( x, y )						SetMeasurePoint( ( int )(x), ( int )(y) )
#else
	#define GS_MeasurePoint( x, y )					/*printf( "%d, %x\n", x, y );*/ /* debug */
	#define GS_RotReqPoint( x, y )
#endif

/*
** signal
*/
#define GS_Signal( x, y )							OE_Signal( x, y )

/*
** alarm
*/
#define GS_SetAlarm( x, y )							OE_SetAlarm( x, y )
#define GS_SetCycleAlarm( x, y )					OE_SetCycleAlarm( x, y )
#define GS_DeleteAlarm( x )							OE_DeleteAlarm( x )

/*
** initialize
*/
EXTFUNC void			GS_Init 					( AB_ParamType nParam );
#endif

