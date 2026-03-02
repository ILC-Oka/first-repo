/****************************************************************************
**
** File Name
** ---------
**
** GS_UTIL.C
**
*****************************************************************************
**
** Description
** -----------
**
** General Services utilities module.
**
** This source file contains an implementation of the general services
** utilities.  This includes support for heap memory management,
** timers, message queues, tribbles, and fault handling.
**
*****************************************************************************
*/
#include "CiComm.h"

#include "ab.h" 		/* basic services API public interfaces 		   */
#include "gs.h" 		/* general services public interfaces			   */
#include "na.h" 		/* CIP application public interface 			   */

#include "gs_util.h"	/* this module's own private interfaces 		   */

 /* --------------- CIPCore.ini-file Setting ----------------------- */
#include "def_ini_ext.h"
/* --------------- CIPCore.ini-file Setting End ------------------- */


/****************************************************************************
**
** Public Globals
**
*****************************************************************************
*/
/* --------------- CIPCore.ini-file Setting ----------------------- */
/*
extern	UINT8	abGsHeapArea[ GS_TOTAL_HEAP_SIZE ];
*/
extern	UINT8	*abGsHeapArea;
/* --------------- CIPCore.ini-file Setting End ------------------- */

/****************************************************************************
**
** Private Globals
**
*****************************************************************************
*/
gs_TimerSubSystemType			gs_sTimers;

#ifdef BUILD_DEB
#ifndef GS_DEB_EM_WRITE_LOG
UINT32							gs_HeapDebugLogCounter;
gs_HeapDebugLogType 			gs_HeapDebugLogRecs[ 128 ];
#else
/* --------------- CIPCore.ini-file Setting ----------------------- */
/*
UINT16							*gs_paiHeapPopulation[ GS_HEAP_NUM_PARTITIONS ];
*/
UINT16							**gs_paiHeapPopulation;
/* --------------- CIPCore.ini-file Setting End ------------------- */

#endif
UINT32							*gs_pHeapDebugLogCounter;
gs_HeapDebugLogType 			*gs_pHeapDebugLogRecs;
UINT32							gs_fHeapDebugLog;
UINT32							gs_fInitComp = 0xA5A5A5A5;

#endif
/* --------------- CIPCore.ini-file Setting ----------------------- */

#ifdef GS_DEB_HEAP_ALLOC
#ifdef BUILD_DEB
/*
gs_HeapMallocLogType			gs_HeapMallocLog[ GS_HEAP_NUM_PARTITIONS ][ GS_HEAP_MAX_CAPACITIES ];
*/
gs_HeapMallocLogType			**gs_HeapMallocLog;
#endif
#endif
/*
gs_HeapSubSystemType			gs_sHeap =
{
	{ GS_PARTITION_SIZES		},
	{ GS_PARTITION_CAPACITIES	},
	{ GS_PARTITION_THROTTLES	}
};
*/
gs_HeapSubSystemType			gs_sHeap;

/*
const	GS_TaskSeedType 		gs_TaskSeed[] =
{
	{ CIP_TID_GS_TIMER, (GS_TaskFuncType)GS_TimerTask,	CIP_PRI_GS_TIMER,	CIP_STK_GS_TIMER,	"CIP_GS_TIMER_TASK" },
	{ GS_TID_NULL,	NULL, 0, 0, ""	}
};
*/
GS_TaskSeedType 		gs_TaskSeed[] =
{
	{ CIP_TID_GS_TIMER, (GS_TaskFuncType)GS_TimerTask,	0,					CIP_STK_GS_TIMER,	"CIP_GS_TIMER_TASK" },
	{ GS_TID_NULL,	NULL, 0, 0, ""	}
};
/* --------------- CIPCore.ini-file Setting End ------------------- */

#ifdef	GS_USE_APP_TIMER_TRIGGER
const	GS_EventSeedType		gs_EventSeed[] =
{
	{ CIP_EID_GS_TIMER, 		"CIP_GS_Timer_Event"		},
	{ GS_EID_NULL,	""	}
};
#endif

/****************************************************************************
**
** Private Services
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
** gs_AdjustTimer()
**---------------------------------------------------------------------------
*/

long long current_timestamp() {
	struct timeval te;
	gettimeofday(&te, 0); // get current time
	long long milliseconds = te.tv_sec*1000LL + te.tv_usec/1000; // calculate milliseconds
	// printf("milliseconds: %lld\n", milliseconds);
	return milliseconds;
}
void	gs_AdjustTimer( gs_TimerBlkType *pTmr )
{
	GS_MSecType nDelta;

	/*
	** Now finagle the counter and reference as required and add the current
	** delta to the timer block.
	*/
	
	if( LQ_EmptyDoubleLinkQueue( gs_sTimers.pActiveTimersQueue ) )
	{
		/*
		** If there are currently no active timers, so just reset both timer
		** countdown globals.
		*/
	
		gs_sTimers.nTimerRef = gs_sTimers.nTimerCtr = pTmr->nMSec;

	}
	else
	{
		/*
		** If counting down at least one timer, then compute current delta.
		*/
		nDelta = gs_sTimers.nTimerRef - gs_sTimers.nTimerCtr;
		/*
		** If the new timer being added to the active timers list has an
		** earlier timeout than the current minimum timer being counted down,
		** then update both timer countdown globals "counter" and "reference".
		*/
		if( pTmr->nMSec < gs_sTimers.nTimerCtr )
		{
			gs_sTimers.nTimerCtr = pTmr->nMSec;

			gs_sTimers.nTimerRef = gs_sTimers.nTimerCtr + nDelta;
		}
		/*
		** In either case, adjust the delay time of the new timer to
		** account for the existing delta in the timer countdown globals.
		*/
		pTmr->nMSec += nDelta;
	}
}

/*---------------------------------------------------------------------------
** gs_TimerProc()
**---------------------------------------------------------------------------
*/
void	gs_TimerProc( void )
{
	gs_TimerBlkType *pL;			   /* "last" timer block pointer	   */
	gs_TimerBlkType *pN;			   /* "next" timer block pointer	   */
	gs_TimerBlkType *pT;			   /* "this" timer block pointer	   */
FILE *fp;
long long tmp1,tmp2;
	int dummy_var = 0;
#ifndef	ENABLE_PLURAL_TIMEOUT_NOTIFICATIONS
	BOOL8			xLinkedMsg;
#endif
	/*
	** Don't need to access active timers list pointers in a critical
	** section because the list linkage WILL NOT be changed by any other
	** task or any ISR while the timer service task is executing.
	*/
	pT = gs_sTimers.pActiveTimersQueue;
	pN = pT->pNext;
	pL = pT->pPrev;
	/*
	** Loop to process each active timer.  Enforce a critical section
	** around the processing for each timer.  Open up for preemption
	** between timers.	The reason for this is to protect access to each
	** timer's delay time data against a Retrigger which could occur from
	** inside an ISR.  For each timer, if the timer has timed out, then
	** remove it from the active timers list and process it.  Otherwise,
	** just decrement its current time value by the delta in the timer
	** countdown globals.  Finally, determine which timer in the active
	** timers list now contains the minimum delay time.  Use this to reset
	** the timer counting globals.
	*/
#ifndef	ENABLE_PLURAL_TIMEOUT_NOTIFICATIONS
	xLinkedMsg = FALSE;
#endif
	while( pT != pL )
	{
		/*
		** Find the next (successor) timer block in the active timers list.
		*/
		pT = pN;
		pN = pN->pNext;
#ifndef	ENABLE_PLURAL_TIMEOUT_NOTIFICATIONS
		if( ( pT->eNotify == TIMER_PUT_LINKED_MSG )&&( xLinkedMsg ) )
		{
			if( pT->nMSec > gs_sTimers.nTimerRef )
			{
				pT->nMSec -= gs_sTimers.nTimerRef;
			}
			if( pT->nMSec < gs_sTimers.pNewMinTimer->nMSec )
			{
				/*
				** If the timer block just decremented is now the minimum
				** delay timer block in active timers list, capture this.
				*/
				gs_sTimers.pNewMinTimer = pT;
			}
		}
		else
		{
#endif
			/*
			** Decrement the delay time in the current active timer block.
			*/
			pT->nMSec -= gs_sTimers.nTimerRef;
			/*
			** Check if this timer has timed out.
			*/
			if( pT->nMSec > 0 )
			{
				/*
				** If the timer has not yet timed out, then check for new minimum delay timer.
				*/
				if( pT->nMSec < gs_sTimers.pNewMinTimer->nMSec )
				{
					/*
					** If the timer block just decremented is now the minimum
					** delay timer block in active timers list, capture this.
					*/
					gs_sTimers.pNewMinTimer = pT;
				}
			}
			else
			{
				/*
				** The timer has timed out.  Remove it from the active timers
				** list.  Clear the forward link to indicate a timeout
				** state.  Also zero the time remaining to indicate a timeout.
				** Then service the timeout condition.	A timeout is declared
				** even if there is a partial tick remaining.  This is why
				** there is a "+ GS_TICKPERIOD" adjustment whenever the timer
				** current time value is reset.
				*/
				LQ_RemoveDoubleLinkQueue( pT );
				pT->pNext = NULL;
				pT->nMSec = 0L;
				/*
				** Now that the timer has been made inactive (from the
				** standpoint of the active timers list), it is safe to
				** parse and apply the timeout notification actions from
				** outside of a critical section.
				*/
				switch( pT->eNotify )
				{
					case TIMER_NOP:
						/*
						** Do nothing.
						*/
						break;

					case TIMER_PUT_BIT_MSG:
						/*
						** Put the bit msg into the MsgQ.
						*/

						pT->usParams.sBitMsg.xMsgQ->sBitMsgTrrbl.iActiveTimer |= pT->usParams.sBitMsg.iBitMsg;

						GS_PutMsgQueueBits( pT->usParams.sBitMsg.xMsgQ, pT->usParams.sBitMsg.iBitMsg );
						
						
						break;

					case TIMER_PUT_LINKED_MSG:
						/*
						** Queue the data to the MsgQ.
						**
						** After queuing the data, null out the pNotifyData
						** pointer of the timer to indicate that the notification
						** data is no longer associated with the timer block (i.e.
						** avoid doubly queuing the same data).
						*/

#ifndef	ENABLE_PLURAL_TIMEOUT_NOTIFICATIONS
						GS_PutMsgQueueCriti( pT->usParams.sLinkedMsg.xMsgQ, pT->usParams.sLinkedMsg.pNotifyData );
						xLinkedMsg = TRUE;
#else
						LQ_PutSingleLinkQueue( pT->usParams.sLinkedMsg.xMsgQ, pT->usParams.sLinkedMsg.pNotifyData );
						pT->usParams.sLinkedMsg.xMsgQ->iMsgQueueCount++;
						if( pT->usParams.sLinkedMsg.xMsgQ->iMsgQueueCount == 1 )
						{
							GS_SetEvent( pT->usParams.sLinkedMsg.xMsgQ->xEv );
						}
#endif
						pT->usParams.sLinkedMsg.pNotifyData = NULL;
						break;
				}
			}
#ifndef	ENABLE_PLURAL_TIMEOUT_NOTIFICATIONS
		}
#endif
	}
	/*
	** Adjust timer countdown globals to match new minimum delay timer
	** block in the active timers list.  If the list is empty, then
	** gs_NewMinTimer will be left pointing to the dummy head node.
	** In this case set both timer counting globals to zero.  Also,
	** when finished, reset gs_pNewMinTimer to NULL so that the active
	** timers list scan is "officially" ended.
	*/
	if(gs_sTimers.pNewMinTimer->eTmode == TIMER_DUMMY)
	{

		gs_sTimers.nTimerCtr = gs_sTimers.nTimerRef = 0L;
		
	}
	else
	{

		gs_sTimers.nTimerCtr = gs_sTimers.nTimerRef = gs_sTimers.pNewMinTimer->nMSec;
	}
	gs_sTimers.pNewMinTimer = NULL;
}

/*---------------------------------------------------------------------------
** gs_InitHeap()
**---------------------------------------------------------------------------
*/
void	gs_InitHeap(void)
{
	UINT8	*pBlk;		/* walking partition block pointer		  */
	UINT16	iBlkSize;	/* size in bytes of the partition		  */
	UINT16	iPart;		/* partition index 0..n-1 (for n)		  */
	UINT16	i;			/* temp working integer 				  */
	UINT16	n;			/* temp working integer 				  */

	/*
	** Heap memory initialization is performed BEFORE task switching is
	** enabled, so it doesn't need to be done inside of a critical section.
	*/
	pBlk = &abGsHeapArea[ 0 ];
	/*
	** Next compute the top address of the static heap area.
	** Round down to the next paragraph if segmented addressing is used,
	** round down to the next longword if linear addressing is used.
	*/
	gs_sHeap.pHeapStaticStart = (UINT8*)((UINT32)( pBlk + ( GS_TOTAL_HEAP_SIZE ) ) & 0xFFFFFFFCL );
	/*
	** Next, initialize the partition lookup table which is used to translate
	** from bucket number to partition index.  "i" below is used as a "bucket"
	** index.  Both of these items are used for dynamic heap support.
	*/
	i = 0;
	for( iPart = 0; iPart < GS_HEAP_NUM_PARTITIONS; iPart++ )
	{
		n = ( gs_sHeap.aiHeapPartitionSize[ iPart ] / GS_HEAP_MIN_BLK_SIZE );
		while( i < n )
		{
			gs_sHeap.aiHeapPartitionLookup[ i++ ] = iPart;
		}
	}
	/*
	** Now perform the initialization of the individual dynamic heap
	** partitions.	Start with the "walking" heap partition pointer.  NOTE:
	** pBlk is the walking address pointer for mapping blocks into partitions.
	**
	**	"n" contains the capacity in blocks of each partition.	The array
	** gs_asHeapPartitionInitPtr[] array is needed to save the base address
	** of each partition's allocation so that the "GS_Free() service can
	** determine which partition an arbitrary pointer came from.  The
	** outermost loop walks through the partitions.
	*/
	for( iPart = 0; iPart < GS_HEAP_NUM_PARTITIONS; iPart++ )
	{
		/*
		** First, lookup the partition block size and capacity.  Verify that
		** the partition capacity is non-zero.	Also verify that the partition
		** size is a multiple of the base size.
		*/
		n = gs_sHeap.aiHeapPartitionCapacity[ iPart ];
		iBlkSize = gs_sHeap.aiHeapPartitionSize[ iPart ];
		/*
		** Initialize the population and low water mark arrays.
		*/
		gs_sHeap.aiHeapPopulation[ iPart ] = n;
#ifdef BUILD_DEB
#ifdef GS_DEB_EM_WRITE_LOG
		if( gs_fHeapDebugLog )
		{
			*( gs_paiHeapPopulation[ iPart ] ) = gs_sHeap.aiHeapPopulation[ iPart ];
		}
#endif
#endif
		/*
		** Initialize the partition head pointers array.
		*/
		gs_sHeap.apHeapPartitionHeadPtr[ iPart ] = pBlk;
		gs_sHeap.apHeapPartitionInitPtr[ iPart ] = pBlk;
		/*
		** The inner loop on "i" walks through the block count for each
		** partition, stringing a linked list through the (unused) first
		** few bytes of storage space of each heap block in the partition.
		*/
		for( i = 0; i < ( n - 1 ); i++ )
		{
			/*
			** Thread the next block into the partition's linked list.
			*/
#ifdef GS_DEB_HEAP_FILCHK
#ifdef BUILD_DEB
			if( !( i & 1 ) )
			{
				*((void**)pBlk) = (void**)( pBlk + ( iBlkSize * 2 ) );
			}
			else
			{
				UC_SetMem( (UINT8 *)pBlk, 0x55, iBlkSize );
			}
			pBlk += iBlkSize;
#else
			*((void**)pBlk) = (void**)(pBlk + iBlkSize );
			pBlk += iBlkSize;
#endif
#else
			*((void**)pBlk) = (void**)(pBlk + iBlkSize );
			pBlk += iBlkSize;
#endif
		}
#ifdef GS_DEB_HEAP_FILCHK
#ifdef BUILD_DEB
		UC_SetMem( (UINT8 *)pBlk, 0x55, iBlkSize );
#else
		*((void**)pBlk) = NULL;
#endif
#else
		*((void**)pBlk) = NULL;
#endif
		pBlk += iBlkSize;
	}
	/*
	** For upper address bound checking of the GS_Free() operation, save
	** a pointer to the byte following the last block of the last partition.
	*/
	gs_sHeap.apHeapPartitionInitPtr[ GS_HEAP_NUM_PARTITIONS ] = pBlk;
}

/*---------------------------------------------------------------------------
** gs_HeapDebugLog()
**---------------------------------------------------------------------------
*/
#ifdef BUILD_DEB
void	gs_HeapDebugLog( UINT32 lType, UINT16 iIndex, void *pBlk )
{
	gs_HeapDebugLogType *pHeapDebugLog;
	UINT32				lTid;

	if( gs_fHeapDebugLog )
	{
		GS_IdentifyTask( &lTid );
		pHeapDebugLog = gs_pHeapDebugLogRecs + ( *gs_pHeapDebugLogCounter );
		pHeapDebugLog->lType	= lType;
		pHeapDebugLog->lTid 	= lTid;
		pHeapDebugLog->lIndex	= (UINT32)iIndex;
		pHeapDebugLog->lAddress = (UINT32)pBlk;
		( *gs_pHeapDebugLogCounter )++;
		if( *gs_pHeapDebugLogCounter >= 128 )
		{
			*gs_pHeapDebugLogCounter = 0;
		}
	}
}
#endif

/*---------------------------------------------------------------------------
** gs_HeadPtrCheck()
**---------------------------------------------------------------------------
*/
#ifdef GS_DEB_HEAP_PRTCHK
#ifdef BUILD_DEB
BOOL8	gs_HeadPtrCheck( void )
{
	UINT16	i, j;
	void	*pBlk, *pBQueue;

	for( i = 0 ; i < GS_HEAP_NUM_PARTITIONS ; i++ )
	{
		pBlk = (void *)gs_sHeap.apHeapPartitionHeadPtr[ i ];
		for( j = 0 ; j < 10 ; j++)
		{
			if( ( (UINT32)pBlk < (UINT32)&abGsHeapArea[ 0 ] )||
				( (UINT32)pBlk > (UINT32)&abGsHeapArea[ GS_TOTAL_HEAP_SIZE - 1 ] ) )
			{
				NA_Panic( GS_PANIC_CODE, 0x50 );
				return( FALSE );
			}
			if( ( (UINT32)pBlk - (UINT32)&abGsHeapArea[ 0 ] ) % GS_HEAP_MIN_BLK_SIZE )
			{
				NA_Panic( GS_PANIC_CODE, 0x51 );
				return( FALSE );
			}
			if( (UINT32)pBlk & 0x03 )
			{
				NA_Panic( GS_PANIC_CODE, 0x52 );
				return( FALSE );
			}
			pBQueue = *((void**)pBlk);
			pBlk = pBQueue;
		}
	}
	return( TRUE );
}
#endif
#endif

/****************************************************************************
**
** Public Services
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
** GS_TimerTask()
**---------------------------------------------------------------------------
*/

TASKRETURN	GS_TimerTask( TASKPARAM )
{
	UINT32	fCritSts;
	/*
	** Task loop for timer task.
	*/

 
FILE *fp;
	while( 1 )
	{
		/*
		** Wait for the minimum delay value timer to expire.  The timer task
		** event will be set in the ISR when this happens.
		*/

		GS_MeasurePoint( CIP_TID_GS_TIMER, 0xFF );
#ifdef	GS_USE_APP_TIMER_TRIGGER
		GS_WaitEvent( CIP_EID_GS_TIMER );
#else

		GS_DelayTask( GS_TICKPERIOD );

#endif
		GS_MeasurePoint( CIP_TID_GS_TIMER, 0x00 );

		fCritSts = GS_EnterCritical();

#ifdef GS_WDT_USE
		( NA_pFuncWdt )();
#endif
#ifdef GS_DEB_HEAP_PRTCHK
#ifdef BUILD_DEB
		gs_HeadPtrCheck();
#endif
#endif
		gs_sTimers.lSystemCount += GS_TICKPERIOD;

		/*
		** Check to see if there are any timers to service.
		*/

		if( gs_sTimers.nTimerCtr )
		{
			
			/*
			** The global timer counter is non-zero, so we're still counting
			** down at least one timer.  If the "counter" is less than one
			** tick it will go negative momentarily.
			*/
			gs_sTimers.nTimerCtr -= GS_TICKPERIOD;
			/*
			** Now check for timeout of the minimum value timer.
			*/
			if( gs_sTimers.nTimerCtr < GS_TICKPERIOD )
			{

				/*
				** A timer timed out.  Accumulate the entire timer "delta"
				** into "reference" and then clear the "counter".  Note that
				** if "counter" went negative, "reference" will increase!
				*/
				gs_sTimers.nTimerRef -= gs_sTimers.nTimerCtr;

				gs_sTimers.nTimerCtr = 0L;
				/*
				** Initially assume the dummy head node in the unordered
				** timer list is the new "minimum delay time" timer block.
				*/
				gs_sTimers.pNewMinTimer = gs_sTimers.pActiveTimersQueue;
				/*
				** OK, kick the event to run the timer task to scan the active timers list.
				*/

				gs_TimerProc();
			}
		}
		GS_ExitCritical( fCritSts );
	}
}

/*---------------------------------------------------------------------------
** GS_NewTimer()
**---------------------------------------------------------------------------
*/
GS_TimerType	GS_NewTimer( GS_MSecType nDelay, GS_MSecType nRetrigger )
{
	gs_TimerBlkType *pTmr;

	/*
	** Allocate a heap block for the timer.  Fill in its fields from the parameters passed in.
	*/
	pTmr = GS_Malloc( sizeof( gs_TimerBlkType ) );
	pTmr->eTmode		= TIMER_ONE_SHOT;
	pTmr->eNotify		= TIMER_NOP;
	pTmr->nRetrigger	= ( nRetrigger >= GS_TICKPERIOD ) ? nRetrigger : nRetrigger + GS_TICKPERIOD;
	pTmr->pNext 		= NULL;
	if( nDelay > GS_MAX_TIMEOUT - GS_TICKPERIOD )
	{
		pTmr->nMSec = GS_MAX_TIMEOUT;
	}
	else
	{
		pTmr->nMSec = nDelay + GS_TICKPERIOD;
	}
	return( pTmr );
}

/*---------------------------------------------------------------------------
** GS_NewTimerCriti()
**---------------------------------------------------------------------------
*/
GS_TimerType	GS_NewTimerCriti( GS_MSecType nDelay, GS_MSecType nRetrigger )
{
	gs_TimerBlkType *pTmr;

	/*
	** Allocate a heap block for the timer.  Fill in its fields from the parameters passed in.
	*/
	pTmr = GS_MallocCriti( sizeof( gs_TimerBlkType ) );
	pTmr->eTmode		= TIMER_ONE_SHOT;
	pTmr->eNotify		= TIMER_NOP;
	pTmr->nRetrigger	= ( nRetrigger >= GS_TICKPERIOD ) ? nRetrigger : nRetrigger + GS_TICKPERIOD;
	pTmr->pNext 		= NULL;
	if( nDelay > GS_MAX_TIMEOUT - GS_TICKPERIOD )
	{
		pTmr->nMSec = GS_MAX_TIMEOUT;
	}
	else
	{
		pTmr->nMSec = nDelay + GS_TICKPERIOD;
	}
	return( pTmr );
}

/*---------------------------------------------------------------------------
** GS_NewBitMsgTimer()
**---------------------------------------------------------------------------
*/
GS_TimerType	GS_NewBitMsgTimer( GS_MSecType nDelay, GS_MSecType nRetrigger, GS_MsgQueueType xQid, UINT16 iBitMsg )
{
	gs_TimerBlkType *pTmr;
	UINT32			fCritSts;

	/*
	** Perform basic timer setup.
	*/
	pTmr = GS_NewTimer( nDelay, nRetrigger );
	/*
	** Complete the notification parameters setup.
	*/
	pTmr->eNotify					= TIMER_PUT_BIT_MSG;
	pTmr->usParams.sBitMsg.xMsgQ	= xQid;
	pTmr->usParams.sBitMsg.iBitMsg	= iBitMsg;
	fCritSts = GS_EnterCritical();
	{
		xQid->sBitMsgTrrbl.iActiveTimer &= ( ~iBitMsg );
	}
	GS_ExitCritical( fCritSts );
	return( pTmr );
}

/*---------------------------------------------------------------------------
** GS_NewLinkedMsgTimer()
**---------------------------------------------------------------------------
*/
GS_TimerType	GS_NewLinkedMsgTimer( GS_MSecType nDelay, GS_MSecType nRetrigger, GS_MsgQueueType xQid, void *pNotifyData )
{
	gs_TimerBlkType *pTmr;

	/*
	** Perform basic timer setup.
	*/
	pTmr = GS_NewTimer( nDelay, nRetrigger );
	/*
	** Complete the notification parameters setup.
	*/
	pTmr->eNotify						  = TIMER_PUT_LINKED_MSG;
	pTmr->usParams.sLinkedMsg.xMsgQ 	  = xQid;
	pTmr->usParams.sLinkedMsg.pNotifyData = pNotifyData;
	return( pTmr );
}

/*---------------------------------------------------------------------------
** GS_NewLinkedMsgTimerCriti()
**---------------------------------------------------------------------------
*/
GS_TimerType	GS_NewLinkedMsgTimerCriti( GS_MSecType nDelay, GS_MSecType nRetrigger, GS_MsgQueueType xQid, void *pNotifyData )
{
	gs_TimerBlkType *pTmr;

	/*
	** Perform basic timer setup.
	*/
	pTmr = GS_NewTimerCriti( nDelay, nRetrigger );
	/*
	** Complete the notification parameters setup.
	*/
	pTmr->eNotify						  = TIMER_PUT_LINKED_MSG;
	pTmr->usParams.sLinkedMsg.xMsgQ 	  = xQid;
	pTmr->usParams.sLinkedMsg.pNotifyData = pNotifyData;
	return( pTmr );
}

/*---------------------------------------------------------------------------
** GS_DelLinkedMsgTimerCriti()
**---------------------------------------------------------------------------
*/
BOOL8	GS_DelLinkedMsgTimerCriti( GS_TimerType pTmr )
{
	if( pTmr->pNext )
	{
		LQ_RemoveDoubleLinkQueue( pTmr );
		GS_FreeCriti( pTmr );
		return( TRUE );
	}
	GS_FreeCriti( pTmr );
	return( FALSE );
}

/*---------------------------------------------------------------------------
** GS_StartLinkedMsgTimer()
**---------------------------------------------------------------------------
*/
void	GS_StartLinkedMsgTimer( GS_TimerType pTmr )
{
	UINT32	fCritSts;

	fCritSts = GS_EnterCritical();
	{
		gs_AdjustTimer( pTmr );
		LQ_PutDoubleLinkQueue( gs_sTimers.pActiveTimersQueue, pTmr );
	}
	GS_ExitCritical( fCritSts );
}

/*---------------------------------------------------------------------------
** GS_StartLinkedMsgTimerCriti()
**---------------------------------------------------------------------------
*/
void	GS_StartLinkedMsgTimerCriti( GS_TimerType pTmr )
{
	gs_AdjustTimer( pTmr );
	LQ_PutDoubleLinkQueue( gs_sTimers.pActiveTimersQueue, pTmr );
}

/*---------------------------------------------------------------------------
** GS_StopBitMsgTimer()
**---------------------------------------------------------------------------
*/
void	GS_StopBitMsgTimer( GS_TimerType pTmr )
{
	UINT32	fCritSts;

	/*
	** All messing with timers must be done in a critical section.
	*/
	fCritSts = GS_EnterCritical();
	{
		pTmr->usParams.sBitMsg.xMsgQ->sBitMsgTrrbl.iActiveTimer &= ( ~pTmr->usParams.sBitMsg.iBitMsg );
		if( pTmr->pNext )
		{
			LQ_RemoveDoubleLinkQueue( pTmr );
			pTmr->pNext = NULL;
			GS_ExitCritical( fCritSts );
		}
	}
	GS_ExitCritical( fCritSts );
}

/*---------------------------------------------------------------------------
** GS_StopLinkedMsgTimer()
**---------------------------------------------------------------------------
*/
BOOL8	GS_StopLinkedMsgTimer( GS_TimerType pTmr )
{
	UINT32	fCritSts;

	/*
	** All messing with timers must be done in a critical section.
	*/
	fCritSts = GS_EnterCritical();
	{
		if( pTmr->pNext )
		{
			LQ_RemoveDoubleLinkQueue( pTmr );
			pTmr->pNext = NULL;
			GS_ExitCritical( fCritSts );
			return( TRUE );
		}
	}
	GS_ExitCritical( fCritSts );
	return( FALSE );
}

/*---------------------------------------------------------------------------
** GS_RetriggerTimer()
**---------------------------------------------------------------------------
*/
void	GS_RetriggerTimer( GS_TimerType pTmr )
{
	UINT32	fCritSts;

	/*
	** Inside a critical section, capture current time in the timer.  If the
	** timer has not yet timed out, then retrigger the timer.  If the timer
	** has already timed out, then leave the timer alone and just return
	** zero time remaining.
	*/
	fCritSts = GS_EnterCritical();
	{
		if( pTmr->pNext )
		{
			/*
			** Then reload the time delay in the timer block with the retrigger
			** time plus one tick (so always get at LEAST as long as the
			** specified timeout - works around partial tick).
			*/
			if( pTmr->nRetrigger > GS_MAX_TIMEOUT - GS_TICKPERIOD )
			{
				pTmr->nMSec = GS_MAX_TIMEOUT;
			}
			else
			{
				pTmr->nMSec = pTmr->nRetrigger + GS_TICKPERIOD;
			}
			/*
			** Now do the computations to make the new delay time in the timer
			** mesh with what's already in the active timers list.
			*/
			gs_AdjustTimer( pTmr );
		}
	}
	GS_ExitCritical( fCritSts );
}

/*---------------------------------------------------------------------------
** GS_RetriggerTimerCriti()
**---------------------------------------------------------------------------
*/
BOOL8	GS_RetriggerTimerCriti( GS_TimerType pTmr )
{
	/*
	** Inside a critical section, capture current time in the timer.  If the
	** timer has not yet timed out, then retrigger the timer.  If the timer
	** has already timed out, then leave the timer alone and just return
	** zero time remaining.
	*/
	if( pTmr->pNext )
	{
		/*
		** Then reload the time delay in the timer block with the retrigger
		** time plus one tick (so always get at LEAST as long as the
		** specified timeout - works around partial tick).
		*/
		if( pTmr->nRetrigger > GS_MAX_TIMEOUT - GS_TICKPERIOD )
		{
			pTmr->nMSec = GS_MAX_TIMEOUT;
		}
		else
		{
			pTmr->nMSec = pTmr->nRetrigger + GS_TICKPERIOD;
		}
		/*
		** Now do the computations to make the new delay time in the timer
		** mesh with what's already in the active timers list.
		*/
		gs_AdjustTimer( pTmr );
		return( TRUE );
	}
	return( FALSE );
}

/*---------------------------------------------------------------------------
** GS_RestartBitMsgTimer()
**---------------------------------------------------------------------------
*/
void	GS_RestartBitMsgTimer( GS_TimerType pTmr )
{
	UINT32	fCritSts;

	fCritSts = GS_EnterCritical();
	{
		pTmr->usParams.sBitMsg.xMsgQ->sBitMsgTrrbl.iActiveTimer &= ( ~pTmr->usParams.sBitMsg.iBitMsg );
		if( pTmr->nRetrigger > GS_MAX_TIMEOUT - GS_TICKPERIOD )
		{

			pTmr->nMSec = GS_MAX_TIMEOUT;
		}
		else
		{
			
			pTmr->nMSec = pTmr->nRetrigger + GS_TICKPERIOD;

		}
		
		gs_AdjustTimer( pTmr );
		if( !pTmr->pNext )
		{
			LQ_PutDoubleLinkQueue( gs_sTimers.pActiveTimersQueue, pTmr );
		}
	}
	GS_ExitCritical( fCritSts );
}

/*---------------------------------------------------------------------------
** GS_ReloadBitMsgTimer()
**---------------------------------------------------------------------------
*/
void	GS_ReloadBitMsgTimer( GS_TimerType pTmr, GS_MSecType nRetrigger )
{
	UINT32	fCritSts;

	fCritSts = GS_EnterCritical();
	{
		pTmr->usParams.sBitMsg.xMsgQ->sBitMsgTrrbl.iActiveTimer &= ( ~pTmr->usParams.sBitMsg.iBitMsg );
		pTmr->nRetrigger = ( nRetrigger >= GS_TICKPERIOD ) ? nRetrigger : nRetrigger + GS_TICKPERIOD;
		if( pTmr->nRetrigger > GS_MAX_TIMEOUT - GS_TICKPERIOD )
		{
			pTmr->nMSec = GS_MAX_TIMEOUT;
		}
		else
		{
			pTmr->nMSec = pTmr->nRetrigger + GS_TICKPERIOD;
		}
		gs_AdjustTimer( pTmr );
		if( !pTmr->pNext )
		{
			LQ_PutDoubleLinkQueue( gs_sTimers.pActiveTimersQueue, pTmr );
		}
	}
	GS_ExitCritical( fCritSts );
}

/*---------------------------------------------------------------------------
** GS_ReloadBitMsgTimerCriti()
**---------------------------------------------------------------------------
*/
void	GS_ReloadBitMsgTimerCriti( GS_TimerType pTmr, GS_MSecType nRetrigger )
{
	pTmr->usParams.sBitMsg.xMsgQ->sBitMsgTrrbl.iActiveTimer &= ( ~pTmr->usParams.sBitMsg.iBitMsg );
	pTmr->nRetrigger = ( nRetrigger >= GS_TICKPERIOD ) ? nRetrigger : nRetrigger + GS_TICKPERIOD;
	if( pTmr->nRetrigger > GS_MAX_TIMEOUT - GS_TICKPERIOD )
	{
		pTmr->nMSec = GS_MAX_TIMEOUT;
	}
	else
	{
		pTmr->nMSec = pTmr->nRetrigger + GS_TICKPERIOD;
	}
	gs_AdjustTimer( pTmr );
	if( !pTmr->pNext )
	{
		LQ_PutDoubleLinkQueue( gs_sTimers.pActiveTimersQueue, pTmr );
	}
}

/*---------------------------------------------------------------------------
** GS_ReloadLinkedMsgTimer()
**---------------------------------------------------------------------------
*/
void	GS_ReloadLinkedMsgTimer( GS_TimerType pTmr, GS_MSecType nRetrigger, void *pNotifyData )
{
	UINT32	fCritSts;

	fCritSts = GS_EnterCritical();
	{
		pTmr->usParams.sLinkedMsg.pNotifyData = pNotifyData;
		pTmr->nRetrigger = ( nRetrigger >= GS_TICKPERIOD ) ? nRetrigger : nRetrigger + GS_TICKPERIOD;
		if( pTmr->nRetrigger > GS_MAX_TIMEOUT - GS_TICKPERIOD )
		{
			pTmr->nMSec = GS_MAX_TIMEOUT;
		}
		else
		{
			pTmr->nMSec = pTmr->nRetrigger + GS_TICKPERIOD;
		}
		gs_AdjustTimer( pTmr );
		if( !pTmr->pNext )
		{
			LQ_PutDoubleLinkQueue( gs_sTimers.pActiveTimersQueue, pTmr );
		}
	}
	GS_ExitCritical( fCritSts );
}

/*---------------------------------------------------------------------------
** GS_GetSystemCount()
**---------------------------------------------------------------------------
*/
UINT32	GS_GetSystemCount( void )
{
	UINT32	fCritSts;

	UINT32	lCount;

	fCritSts = GS_EnterCritical();
	{
		lCount = gs_sTimers.lSystemCount;
	}
	GS_ExitCritical( fCritSts );

	return( lCount );
}

/*---------------------------------------------------------------------------
** GS_NewTskMsg()
**---------------------------------------------------------------------------
*/
GS_MsgQueueType GS_NewTskMsg( GS_TaskType xTid, GS_EventType xEv )
{
	gs_MsgQueueHeadNodeType *pH;

	/*
	** Create new message queue.  Create new task (with delay timer).  Set
	** the task ID field of the queue equal to that of the created task (i.e.
	** link the task to the queue).  Then, return the queue id.
	*/
	pH = (gs_MsgQueueHeadNodeType *)GS_NewMsgQueue( xEv );
	pH->xTid = xTid;
	return( (GS_MsgQueueType)pH );
}

/*---------------------------------------------------------------------------
** GS_NewMsgQueue()
**---------------------------------------------------------------------------
*/
GS_MsgQueueType GS_NewMsgQueue( GS_EventType xEv )
{
	gs_MsgQueueHeadNodeType *pQ;
	GS_BitMsgTrrblType		*pTrrbl;

	/*
	** Create a new queue head node using GS_MallocStatic().  Then init its
	** data queue to indicate empty.  Then allocate and attach a new event.
	** Next, indicate that there is no particular waiting task yet
	** associated with this queue.
	*/
	pQ = GS_MallocStatic( sizeof( gs_MsgQueueHeadNodeType ) );
	LQ_InitSingleLinkQueue( pQ );
	pQ->iMsgQueueCount = 0;
	pQ->xEv = xEv;

	GS_ClearEvent( pQ->xEv );
	pQ->xTid = (GS_TaskType)NULL;
	/*
	** Then, initialize the bit message tribble that is resident in the
	** message queue head node, and the private copy of the bit message.
	*/

	pTrrbl = &( pQ->sBitMsgTrrbl );
	pTrrbl->eRequest		= TREQ_BIT_MSG;
	pTrrbl->xReturnQueue	= GS_NO_QUEUE;
	pTrrbl->eStatus 		= NA_SUCCESS;
	pTrrbl->iBitMsg 		= 0;
	pTrrbl->iActiveTimer	= 0;
	return( (GS_MsgQueueType)pQ );
}

/*---------------------------------------------------------------------------
** GS_NewMsgQueueStatic()
**---------------------------------------------------------------------------
*/
void	GS_NewMsgQueueStatic( GS_EventType xEv, gs_MsgQueueHeadNodeType *pQ )
{
	GS_BitMsgTrrblType		*pTrrbl;

	LQ_InitSingleLinkQueue( pQ );
	pQ->iMsgQueueCount = 0;

	GS_ClearEvent( pQ->xEv = xEv );
	pQ->xTid = (GS_TaskType)NULL;
	/*
	** Then, initialize the bit message tribble that is resident in the
	** message queue head node, and the private copy of the bit message.
	*/
	pTrrbl = &(pQ->sBitMsgTrrbl);
	pTrrbl->eRequest		= TREQ_BIT_MSG;
	pTrrbl->xReturnQueue	= GS_NO_QUEUE;
	pTrrbl->eStatus 		= NA_SUCCESS;
	pTrrbl->iBitMsg 		= 0;
	pTrrbl->iActiveTimer	= 0;
}

/*---------------------------------------------------------------------------
** GS_PutMsgQueue()
**---------------------------------------------------------------------------
*/
void	GS_PutMsgQueue( GS_MsgQueueType pQ, void *pMsg )
{
	UINT32	fCritSts;

	/*
	** Enter a critical section and put the message in the specified queue.
	** Adjust the depth value if this debugging feature has been enabled.
	** Then exit the critical section and set the queue's corresponding event.
	** It IS possible that in a preemptive environment a Take from the queue
	** may occur between the completion of the Put and the Set Event.  This
	** will result in a subsequent "false trigger" if the Taking task
	** empties the queue before the Set Event of this function is executed.
	** The "Take" service has been designed to deal with such an occurrence.
	**
	** Actually, a little more detail is useful for understanding how "false
	** triggers" may occur.  Between GS_ExitCritical() and GS_SetEvent() below
	** an interrupt may occur (in a preemptive environment) which suspends the
	** current task and wakes up a higher priority task which then empties the
	** queue being "Put" to.  When the suspended task resumes, the queue is
	** empty but GS_SetEvent() will be called anyway.  This results in a queue
	** event being set while the queue is empty.  That is the reason for the
	** empty queue checks in GS_TakeMsgQueue() after waiting for the event.
	** The event alone IS NOT enough.
	**
	** The reason the code was designed this way was to shorten the critical
	** sections as much as possible even if this meant a little bit longer
	** execution time for certain services.  In all cases, calls to either
	** GS_WaitEvent() or GS_SetEvent() are ALWAYS performed OUTSIDE of
	** critical sections.
	*/
	fCritSts = GS_EnterCritical();
	{
		LQ_PutSingleLinkQueue( pQ, pMsg );
		pQ->iMsgQueueCount++;
	}
	GS_ExitCritical( fCritSts );
	GS_SetEvent( pQ->xEv );
}

/*---------------------------------------------------------------------------
** GS_TakeMsgQueue()
**---------------------------------------------------------------------------
*/
void	*GS_TakeMsgQueue( GS_MsgQueueType pQ )
{
	void	*pMsg;
	UINT32	lEvFlag;
	UINT32	fCritSts;

	/*
	** Wait for the Queue event to be set due to either a bit message present
	** OR the linked messages queue not empty (false triggers are
	** possible because Set Queue event in GS_PutMsgQueue() is outside of a
	** critical section).  Then (once we're sure something is in the queue),
	** from inside a critical section take the next available message from the
	** queue.  Always give bit messages priority over any linked messages.
	** Exit the critical section and make sure the event is still set
	** if the MsgQueue is not yet empty.  The enforcement of critical sections
	** used here presumes that ONLY ONE task may Take from any MsgQueue.
	**
	** The logic of this function is a little convoluted because multiple
	** messages may have been "put" into the queue, but only one "set" event
	** will have been recorded (set events after the first are lost).  This
	** is why it is necessary to "prime the pump" after doing the "take" to
	** reset the event if the queue is still not empty.
	**
	*/
	while( 1 )
	{
		lEvFlag = GS_WaitEvent( pQ->xEv ) & 0x0000ffff;

		fCritSts = GS_EnterCritical();
		{
			/*
			** First case is a bit message.
			*/
			if( lEvFlag )
			{
				pQ->sBitMsgTrrbl.iBitMsg = ( UINT16 )lEvFlag;

				if( !LQ_EmptySingleLinkQueue( pQ ) )
				{
					GS_ExitCritical( fCritSts );
					GS_SetEvent( pQ->xEv );
				}
				else
				{
					GS_ExitCritical( fCritSts );
				}
				return( &( pQ->sBitMsgTrrbl ) );
			}
			/*
			** Second case is a linked message.
			*/
			if( !LQ_EmptySingleLinkQueue( pQ ) )
			{
				pMsg = LQ_TakeSingleLinkQueue( pQ );
				pQ->iMsgQueueCount--;
				if( !LQ_EmptySingleLinkQueue( pQ ) )
				{
					GS_ExitCritical( fCritSts );
					GS_SetEvent( pQ->xEv );
				}
				else
				{
					GS_ExitCritical( fCritSts );
				}
				return( pMsg );
			}
		}
		GS_ExitCritical( fCritSts );
	}
}

/*---------------------------------------------------------------------------
** GS_TakeMsgQueueCriti()
**---------------------------------------------------------------------------
*/
void	*GS_TakeMsgQueueCriti( GS_MsgQueueType pQ )
{
	void	*pMsg;
	UINT32	lEvFlag;

	/*
	** Wait for the Queue event to be set due to either a bit message present
	** OR the linked messages queue not empty (false triggers are
	** possible because Set Queue event in GS_PutMsgQueue() is outside of a
	** critical section).  Then (once we're sure something is in the queue),
	** from inside a critical section take the next available message from the
	** queue.  Always give bit messages priority over any linked messages.
	** Exit the critical section and make sure the event is still set
	** if the MsgQueue is not yet empty.  The enforcement of critical sections
	** used here presumes that ONLY ONE task may Take from any MsgQueue.
	**
	** The logic of this function is a little convoluted because multiple
	** messages may have been "put" into the queue, but only one "set" event
	** will have been recorded (set events after the first are lost).  This
	** is why it is necessary to "prime the pump" after doing the "take" to
	** reset the event if the queue is still not empty.
	**
	*/
	while( 1 )
	{
		/*
		** First case is a bit message.
		*/
		if( lEvFlag = ( GS_WaitEvent( pQ->xEv ) & 0x0000ffff ) )
		{
			pQ->sBitMsgTrrbl.iBitMsg = ( UINT16 )lEvFlag;

			if( !LQ_EmptySingleLinkQueue( pQ ) )
			{
				GS_SetEvent( pQ->xEv );
			}
			return( &(pQ->sBitMsgTrrbl) );
		}
		/*
		** Second case is a linked message.
		*/
		if( !LQ_EmptySingleLinkQueue( pQ ) )
		{
			pMsg = LQ_TakeSingleLinkQueue( pQ );
			pQ->iMsgQueueCount--;
			if( !LQ_EmptySingleLinkQueue( pQ ) )
			{
				GS_SetEvent( pQ->xEv );
			}
			return( pMsg );
		}
	}
}

/*---------------------------------------------------------------------------
** GS_TakeMsgQueuePair()
**---------------------------------------------------------------------------
*/
void	*GS_TakeMsgQueuePair( GS_MsgQueueType pQHi, GS_MsgQueueType pQLo )
{
	void	*pMsg;
	UINT32	fCritSts;

	/*
	** NOTE:  Bit messages MAY NOT be sent to paired message queues.
	**
	** Wait for the Queue event set with either Queue not empty (false
	** triggers are possible because Set Queue event in GS_PutMsgQueue() is
	** outside of a critical section).	Then (once we're sure something is in
	** either queue), from inside a critical section take the next available
	** message from the highest priority non-empty queue.  Exit the critical
	** section and make sure the event is still set if the MsgQueue is not yet
	** empty.  The enforcement of critical sections used here presumes that
	** ONLY ONE task may Take from any MsgQueue.
	**
	** The logic of this function is a little convoluted because multiple
	** messages may have been "put" into the either queue, but only one "set"
	** event will have been recorded (set events after the first are lost).
	** This is why it is necessary to "prime the pump" after doing the "take"
	** to reset the event if either of the queues is not empty after "taking".
	**
	*/
	while( 1 )
	{
		GS_WaitEvent( pQHi->xEv );

		fCritSts = GS_EnterCritical();
		{
			/*
			** First case is a message in the high priority linked queue.
			*/
			if( !LQ_EmptySingleLinkQueue( pQHi ) )
			{
				pMsg = LQ_TakeSingleLinkQueue( pQHi );
				pQHi->iMsgQueueCount--;
				if( !LQ_EmptySingleLinkQueue( pQHi ) || !LQ_EmptySingleLinkQueue( pQLo ) )
				{
					GS_ExitCritical( fCritSts );
					GS_SetEvent( pQHi->xEv );
				}
				else
				{
					GS_ExitCritical( fCritSts );
				}
				return( pMsg );
			}
			/*
			** Second case is a message in the low priority linked queue.
			*/
			if( !LQ_EmptySingleLinkQueue( pQLo ) )
			{
				pMsg = LQ_TakeSingleLinkQueue( pQLo );
				pQLo->iMsgQueueCount--;
				if( !LQ_EmptySingleLinkQueue( pQHi ) || !LQ_EmptySingleLinkQueue( pQLo ) )
				{
					GS_ExitCritical( fCritSts );
					GS_SetEvent( pQHi->xEv );
				}
				else
				{
					GS_ExitCritical( fCritSts );
				}
				return( pMsg );
			}
			/*
			** Third case is just a false trigger.
			** Continue waiting on the queue event.
			*/
		}
		GS_ExitCritical( fCritSts );
	}
}

/*---------------------------------------------------------------------------
** GS_Free()
**---------------------------------------------------------------------------
*/
void	GS_Free( void *pBlk )
{
	UINT16	i;
	UINT32	fCritSts;
#ifdef GS_DEB_HEAP_ALLOC
#ifdef BUILD_DEB
	UINT16	j;
#endif
#endif
#ifdef GS_DEB_HEAP_FILCHK
#ifdef BUILD_DEB
	UINT16	k;
#endif
#endif

#ifdef BUILD_DEB
	if( !gs_fInitComp )
	{
		NA_Panic( GS_PANIC_CODE, 0x64 );
	}
#endif
#ifdef BUILD_DEB
	if( ( (UINT32)pBlk < (UINT32)&abGsHeapArea[ 0 ] )||
		( (UINT32)pBlk > (UINT32)&abGsHeapArea[ GS_TOTAL_HEAP_SIZE - 1 ] ) )
	{
		gs_HeapDebugLog( 0xaaaaaaaa, 9, pBlk );
		NA_Panic( GS_PANIC_CODE, 0x31 );
		return;
	}
	if( ( (UINT32)pBlk - (UINT32)&abGsHeapArea[ 0 ] ) % GS_HEAP_MIN_BLK_SIZE )
	{
		gs_HeapDebugLog( 0xaaaaaaaa, 9, pBlk );
		NA_Panic( GS_PANIC_CODE, 0x32 );
		return;
	}
#endif
	/*
	** Search the initial partition addresses for the correct partition
	** to "free" into.	A match is guaranteed to be found due to the initial
	** bounds checks that were done above.	For this reason, no limits
	** checking on "i" are required.
	*/
	i = 0;
	while( 1 )
	{
		if( UC_PtrLT( pBlk, gs_sHeap.apHeapPartitionInitPtr[ i + 1 ] ) )
		{
			break;
		}
		i++;
#ifdef BUILD_DEB
		if( i >= GS_HEAP_NUM_PARTITIONS )
		{
			gs_HeapDebugLog( 0xaaaaaaaa, 9, pBlk );
			NA_Panic( GS_PANIC_CODE, 0x33 );
			return;
		}
#endif
	}
#ifdef GS_DEB_HEAP_FILCHK
#ifdef BUILD_DEB
	for( k = 0 ; k < 16 ; k++ )
	{
		if( *( (UINT8 *)pBlk + gs_sHeap.aiHeapPartitionSize[ i ] + k ) != 0x55 )
		{
			gs_HeapDebugLog( 0xaaaaaaaa, i, pBlk );
			NA_Panic( GS_PANIC_CODE, 0x38 );
			return;
		}
	}
#endif
#endif
	/*
	** Inside of a critical section, link the block to be freed back into the
	** identified heap partition and adjust the partition head pointer.
	*/
	fCritSts = GS_EnterCritical();
	{
#ifdef BUILD_DEB
		gs_HeapDebugLog( 0xaaaaaaaa, i, pBlk );
#endif
#ifdef GS_DEB_HEAP_ALLOC
#ifdef BUILD_DEB
		for( j = 0 ; j < GS_HEAP_MAX_CAPACITIES ; j++ )
		{
			if( gs_HeapMallocLog[ i ][ j ].fUse )
			{
				if( gs_HeapMallocLog[ i ][ j ].pBlk == (UINT8 *)pBlk )
				{
					gs_HeapMallocLog[ i ][ j ].fUse = FALSE;
					break;
				}
			}
		}
		if( j >= GS_HEAP_MAX_CAPACITIES )
		{
			NA_Panic( GS_PANIC_CODE, 0x37 );
			return;
		}
#endif
#endif
#ifdef BUILD_DEB
		if( ( (UINT32)gs_sHeap.apHeapPartitionHeadPtr[ i ] < (UINT32)&abGsHeapArea[ 0 ] )||
			( (UINT32)gs_sHeap.apHeapPartitionHeadPtr[ i ] > (UINT32)&abGsHeapArea[ GS_TOTAL_HEAP_SIZE - 1 ] ) )
		{
			NA_Panic( GS_PANIC_CODE, 0x34 );
			return;
		}
		if( ( (UINT32)gs_sHeap.apHeapPartitionHeadPtr[ i ] - (UINT32)&abGsHeapArea[ 0 ] ) % GS_HEAP_MIN_BLK_SIZE )
		{
			NA_Panic( GS_PANIC_CODE, 0x35 );
			return;
		}
#endif
		*((void**)pBlk) = gs_sHeap.apHeapPartitionHeadPtr[ i ];
		gs_sHeap.apHeapPartitionHeadPtr[ i ] = pBlk;
		gs_sHeap.aiHeapPopulation[ i ]++;
#ifdef BUILD_DEB
#ifdef GS_DEB_EM_WRITE_LOG
		if( gs_fHeapDebugLog )
		{
			*( gs_paiHeapPopulation[ i ] ) = gs_sHeap.aiHeapPopulation[ i ];
		}
#endif
#endif
#ifdef BUILD_DEB
		if( gs_sHeap.aiHeapPopulation[ i ] > gs_sHeap.aiHeapPartitionCapacity[ i ] )
		{
			NA_Panic( GS_PANIC_CODE, 0x36 );
			return;
		}
#endif
#ifdef GS_DEB_HEAP_PRTCHK
#ifdef BUILD_DEB
		if( !gs_HeadPtrCheck() )
		{
			return;
		}
#endif
#endif
	}
	GS_ExitCritical( fCritSts );
}

/*---------------------------------------------------------------------------
** GS_FreeCriti()
**---------------------------------------------------------------------------
*/
void	GS_FreeCriti( void *pBlk )
{
	UINT16	i;
#ifdef GS_DEB_HEAP_ALLOC
#ifdef BUILD_DEB
	UINT16	j;
#endif
#endif
#ifdef GS_DEB_HEAP_FILCHK
#ifdef BUILD_DEB
	UINT16	k;
#endif
#endif

#ifdef BUILD_DEB
	if( !gs_fInitComp )
	{
		NA_Panic( GS_PANIC_CODE, 0x63 );
	}
#endif
#ifdef BUILD_DEB
	if( ( (UINT32)pBlk < (UINT32)&abGsHeapArea[ 0 ] )||
		( (UINT32)pBlk > (UINT32)&abGsHeapArea[ GS_TOTAL_HEAP_SIZE - 1 ] ) )
	{
		gs_HeapDebugLog( 0xaaaaaaaa, 9, pBlk );
		NA_Panic( GS_PANIC_CODE, 0x11 );
		return;
	}
	if( ( (UINT32)pBlk - (UINT32)&abGsHeapArea[ 0 ] ) % GS_HEAP_MIN_BLK_SIZE )
	{
		gs_HeapDebugLog( 0xaaaaaaaa, 9, pBlk );
		NA_Panic( GS_PANIC_CODE, 0x12 );
		return;
	}
#endif
	/*
	** Search the initial partition addresses for the correct partition
	** to "free" into.	A match is guaranteed to be found due to the initial
	** bounds checks that were done above.	For this reason, no limits
	** checking on "i" are required.
	*/

	i = 0;
	while( 1 )
	{
		if( UC_PtrLT( pBlk, gs_sHeap.apHeapPartitionInitPtr[ i + 1 ] ) )
		{
			break;
		}
		i++;
#ifdef BUILD_DEB
		if( i >= GS_HEAP_NUM_PARTITIONS )
		{
			gs_HeapDebugLog( 0xaaaaaaaa, 9, pBlk );
			NA_Panic( GS_PANIC_CODE, 0x13 );
			return;
		}
#endif
	}
#ifdef GS_DEB_HEAP_FILCHK
#ifdef BUILD_DEB
	for( k = 0 ; k < 16 ; k++ )
	{
		if( *( (UINT8 *)pBlk + gs_sHeap.aiHeapPartitionSize[ i ] + k ) != 0x55 )
		{
			gs_HeapDebugLog( 0xaaaaaaaa, i, pBlk );
			NA_Panic( GS_PANIC_CODE, 0x18 );
			return;
		}
	}
#endif
#endif
#ifdef BUILD_DEB
	gs_HeapDebugLog( 0xaaaaaaaa, i, pBlk );
#endif
#ifdef GS_DEB_HEAP_ALLOC
#ifdef BUILD_DEB
	for( j = 0 ; j < GS_HEAP_MAX_CAPACITIES ; j++ )
	{
		if( gs_HeapMallocLog[ i ][ j ].fUse )
		{
			if( gs_HeapMallocLog[ i ][ j ].pBlk == (UINT8 *)pBlk )
			{
				gs_HeapMallocLog[ i ][ j ].fUse = FALSE;
				break;
			}
		}
	}
	if( j >= GS_HEAP_MAX_CAPACITIES )
	{
		NA_Panic( GS_PANIC_CODE, 0x17 );
		return;
	}
#endif
#endif
	/*
	** Inside of a critical section, link the block to be freed back into the
	** identified heap partition and adjust the partition head pointer.
	*/
#ifdef BUILD_DEB
	if( ( (UINT32)gs_sHeap.apHeapPartitionHeadPtr[ i ] < (UINT32)&abGsHeapArea[ 0 ] )||
		( (UINT32)gs_sHeap.apHeapPartitionHeadPtr[ i ] > (UINT32)&abGsHeapArea[ GS_TOTAL_HEAP_SIZE - 1 ] ) )
	{
		NA_Panic( GS_PANIC_CODE, 0x14 );
		return;
	}
	if( ( (UINT32)gs_sHeap.apHeapPartitionHeadPtr[ i ] - (UINT32)&abGsHeapArea[ 0 ] ) % GS_HEAP_MIN_BLK_SIZE )
	{
		NA_Panic( GS_PANIC_CODE, 0x15 );
		return;
	}
#endif
	*((void**)pBlk) = gs_sHeap.apHeapPartitionHeadPtr[ i ];
	gs_sHeap.apHeapPartitionHeadPtr[ i ] = pBlk;
	gs_sHeap.aiHeapPopulation[ i ]++;
#ifdef BUILD_DEB
#ifdef GS_DEB_EM_WRITE_LOG
		if( gs_fHeapDebugLog )
		{
			*( gs_paiHeapPopulation[ i ] ) = gs_sHeap.aiHeapPopulation[ i ];
		}
#endif
#endif
#ifdef BUILD_DEB
	if( gs_sHeap.aiHeapPopulation[ i ] > gs_sHeap.aiHeapPartitionCapacity[ i ] )
	{
		NA_Panic( GS_PANIC_CODE, 0x16 );
		return;
	}
#endif
#ifdef GS_DEB_HEAP_PRTCHK
#ifdef BUILD_DEB
	if( !gs_HeadPtrCheck() )
	{
		return;
	}
#endif
#endif
}
/*---------------------------------------------------------------------------
** GS_Malloc()
**---------------------------------------------------------------------------
*/
void	*GS_Malloc( UINT16 iSize )
{
	UINT16	i;
	UINT8	*pBlk;
	UINT32	fCritSts;
#ifdef GS_DEB_HEAP_ALLOC
#ifdef BUILD_DEB
	UINT16	j;
#endif
#endif

#ifdef BUILD_DEB
	if( !gs_fInitComp )
	{
		NA_Panic( GS_PANIC_CODE, 0x62 );
	}
#endif
	/*
	** If size is OK then compute the partition index.
	*/
	if( ( iSize > GS_HEAP_MAX_BLK_SIZE )||( iSize == 0 ) )
	{
#ifdef BUILD_DEB
		gs_HeapDebugLog( 0x55555555, 9, (void *)iSize );
		NA_Panic( GS_PANIC_CODE, 0x01 );
#endif
		return( NULL );
	}
	i = gs_ComputePartitionIndex( iSize );
#ifdef BUILD_DEB
	if( i >= GS_HEAP_NUM_PARTITIONS )
	{
		gs_HeapDebugLog( 0x55555555, 9, (void *)iSize );
		NA_Panic( GS_PANIC_CODE, 0x02 );
		return( NULL );
	}
	if( gs_sHeap.aiHeapPopulation[ i ] <= gs_sHeap.aiHeapPartitionThrottle[ i ] )
	{
		gs_HeapDebugLog( 0x55555555, i, (void *)iSize );
		NA_Panic( GS_PANIC_CODE, 0x03 );
		return( NULL );
	}
#endif
	/*
	** Inside of a critical section, delink a block from the requested heap
	** partition, adjust linkage, and return null if the allocation fails.
	** Also, adjust the heap population to reflect the change and (if enabled)
	** also check and adjust the HeapLowWater mark.
	*/
	fCritSts = GS_EnterCritical();
	{
		/*
		** if the partition is empty, then return the null pointer.
		*/
		if( ( pBlk = gs_sHeap.apHeapPartitionHeadPtr[ i ] ) )
		{
#ifdef BUILD_DEB
			if( ( (UINT32)pBlk < (UINT32)&abGsHeapArea[ 0 ] )||
				( (UINT32)pBlk > (UINT32)&abGsHeapArea[ GS_TOTAL_HEAP_SIZE - 1 ] ) )
			{
				gs_HeapDebugLog( 0x55555555, i, pBlk );
				NA_Panic( GS_PANIC_CODE, 0x04 );
				return( NULL );
			}
			if( ( (UINT32)pBlk - (UINT32)&abGsHeapArea[ 0 ] ) % GS_HEAP_MIN_BLK_SIZE )
			{
				gs_HeapDebugLog( 0x55555555, i, pBlk );
				NA_Panic( GS_PANIC_CODE, 0x05 );
				return( NULL );
			}
#endif
			/*
			** Delink the front heap block from the partition list and store
			** the actual heap block size in the first word of the block
			** (overwriting the linkage).  Then decrement the heap partition
			** population.
			*/
			gs_sHeap.apHeapPartitionHeadPtr[ i ] = *((void**)pBlk);
#ifdef BUILD_DEB
			if( ( (UINT32)gs_sHeap.apHeapPartitionHeadPtr[ i ] < (UINT32)&abGsHeapArea[ 0 ] )||
				( (UINT32)gs_sHeap.apHeapPartitionHeadPtr[ i ] > (UINT32)&abGsHeapArea[ GS_TOTAL_HEAP_SIZE - 1 ] ) )
			{
				gs_HeapDebugLog( 0x55555555, i, pBlk );
				NA_Panic( GS_PANIC_CODE, 0x06 );
				return( NULL );
			}
			if( ( (UINT32)gs_sHeap.apHeapPartitionHeadPtr[ i ] - (UINT32)&abGsHeapArea[ 0 ] ) % GS_HEAP_MIN_BLK_SIZE )
			{
				gs_HeapDebugLog( 0x55555555, i, pBlk );
				NA_Panic( GS_PANIC_CODE, 0x07 );
				return( NULL );
			}
#endif
			*((UINT16*)pBlk) = gs_sHeap.aiHeapPartitionSize[ i ];
			gs_sHeap.aiHeapPopulation[ i ]--;
#ifdef BUILD_DEB
#ifdef GS_DEB_EM_WRITE_LOG
			if( gs_fHeapDebugLog )
			{
				*( gs_paiHeapPopulation[ i ] ) = gs_sHeap.aiHeapPopulation[ i ];
			}
#endif
#endif
		}
		else
		{
#ifdef BUILD_DEB
			gs_HeapDebugLog( 0x55555555, i, pBlk );
			NA_Panic( GS_PANIC_CODE, 0x08 );
			return( NULL );
#else
			pBlk = NULL;
#endif
		}
#ifdef GS_DEB_HEAP_ALLOC
#ifdef BUILD_DEB
		for( j = 0 ; j < GS_HEAP_MAX_CAPACITIES ; j++ )
		{
			if( !gs_HeapMallocLog[ i ][ j ].fUse )
			{
				gs_HeapMallocLog[ i ][ j ].fUse = TRUE;
				gs_HeapMallocLog[ i ][ j ].pBlk = pBlk;
				break;
			}
		}
#endif
#endif
#ifdef GS_DEB_HEAP_PRTCHK
#ifdef BUILD_DEB
		if( !gs_HeadPtrCheck() )
		{
			return( NULL );
		}
#endif
#endif
#ifdef BUILD_DEB
		gs_HeapDebugLog( 0x55555555, i, pBlk );
#endif
	}
	GS_ExitCritical( fCritSts );
	return( pBlk );
}

/*---------------------------------------------------------------------------
** GS_MallocCriti()
**---------------------------------------------------------------------------
*/
void	*GS_MallocCriti( UINT16 iSize )
{
	UINT16	i;
	UINT8	*pBlk;
#ifdef GS_DEB_HEAP_ALLOC
#ifdef BUILD_DEB
	UINT16	j;
#endif
#endif

#ifdef BUILD_DEB
	if( !gs_fInitComp )
	{
		NA_Panic( GS_PANIC_CODE, 0x61 );
	}
#endif
	/*
	** If size is OK then compute the partition index.
	*/
	if( ( iSize > GS_HEAP_MAX_BLK_SIZE )||( iSize == 0 ) )
	{
#ifdef BUILD_DEB
		gs_HeapDebugLog( 0x55555555, 9, (void *)iSize );
		NA_Panic( GS_PANIC_CODE, 0x01 );
#endif
		return( NULL );
	}
	i = gs_ComputePartitionIndex( iSize );
#ifdef BUILD_DEB
	if( i >= GS_HEAP_NUM_PARTITIONS )
	{
		gs_HeapDebugLog( 0x55555555, 9, (void *)iSize );
		NA_Panic( GS_PANIC_CODE, 0x02 );
		return( NULL );
	}
	if( gs_sHeap.aiHeapPopulation[ i ] <= gs_sHeap.aiHeapPartitionThrottle[ i ] )
	{
		gs_HeapDebugLog( 0x55555555, i, (void *)iSize );
		NA_Panic( GS_PANIC_CODE, 0x03 );
		return( NULL );
	}
#endif
	/*
	** if the partition is empty, then return the null pointer.
	*/
	if( ( pBlk = gs_sHeap.apHeapPartitionHeadPtr[ i ] ) )
	{
#ifdef BUILD_DEB
		if( ( (UINT32)pBlk < (UINT32)&abGsHeapArea[ 0 ] )||
			( (UINT32)pBlk > (UINT32)&abGsHeapArea[ GS_TOTAL_HEAP_SIZE - 1 ] ) )
		{
			gs_HeapDebugLog( 0x55555555, i, pBlk );
			NA_Panic( GS_PANIC_CODE, 0x04 );
			return( NULL );
		}
		if( ( (UINT32)pBlk - (UINT32)&abGsHeapArea[ 0 ] ) % GS_HEAP_MIN_BLK_SIZE )
		{
			gs_HeapDebugLog( 0x55555555, i, pBlk );
			NA_Panic( GS_PANIC_CODE, 0x05 );
			return( NULL );
		}
#endif
		/*
		** Delink the front heap block from the partition list and store
		** the actual heap block size in the first word of the block
		** (overwriting the linkage).  Then decrement the heap partition
		** population.
		*/
		gs_sHeap.apHeapPartitionHeadPtr[ i ] = *((void**)pBlk);
#ifdef BUILD_DEB
		if( ( (UINT32)gs_sHeap.apHeapPartitionHeadPtr[ i ] < (UINT32)&abGsHeapArea[ 0 ] )||
			( (UINT32)gs_sHeap.apHeapPartitionHeadPtr[ i ] > (UINT32)&abGsHeapArea[ GS_TOTAL_HEAP_SIZE - 1 ] ) )
		{
			gs_HeapDebugLog( 0x55555555, i, pBlk );
			NA_Panic( GS_PANIC_CODE, 0x06 );
			return( NULL );
		}
		if( ( (UINT32)gs_sHeap.apHeapPartitionHeadPtr[ i ] - (UINT32)&abGsHeapArea[ 0 ] ) % GS_HEAP_MIN_BLK_SIZE )
		{
			gs_HeapDebugLog( 0x55555555, i, pBlk );
			NA_Panic( GS_PANIC_CODE, 0x07 );
			return( NULL );
		}
#endif
		*((UINT16*)pBlk) = gs_sHeap.aiHeapPartitionSize[ i ];
		gs_sHeap.aiHeapPopulation[ i ]--;
#ifdef BUILD_DEB
#ifdef GS_DEB_EM_WRITE_LOG
		if( gs_fHeapDebugLog )
		{
			*( gs_paiHeapPopulation[ i ] ) = gs_sHeap.aiHeapPopulation[ i ];
		}
#endif
#endif
	}
	else
	{
#ifdef BUILD_DEB
		gs_HeapDebugLog( 0x55555555, i, pBlk );
		NA_Panic( GS_PANIC_CODE, 0x08 );
		return( NULL );
#else
		pBlk = NULL;
#endif
	}
#ifdef GS_DEB_HEAP_ALLOC
#ifdef BUILD_DEB
	for( j = 0 ; j < GS_HEAP_MAX_CAPACITIES ; j++ )
	{
		if( !gs_HeapMallocLog[ i ][ j ].fUse )
		{
			gs_HeapMallocLog[ i ][ j ].fUse = TRUE;
			gs_HeapMallocLog[ i ][ j ].pBlk = pBlk;
			break;
		}
	}
#endif
#endif
#ifdef GS_DEB_HEAP_PRTCHK
#ifdef BUILD_DEB
	if( !gs_HeadPtrCheck() )
	{
		return( NULL );
	}
#endif
#endif
#ifdef BUILD_DEB
	gs_HeapDebugLog( 0x55555555, i, pBlk );
#endif
	return( pBlk );
}

/*---------------------------------------------------------------------------
** GS_MallocStatic()
**---------------------------------------------------------------------------
*/
void	*GS_MallocStatic( UINT16 iSize )
{
	UINT8	*pRet;
	UINT32	fCritSts;

#ifdef BUILD_DEB
	if( gs_fInitComp != 0x5A5A5A5A )
	{
		if( gs_fInitComp == 0xA5A5A5A5 )
		{
			NA_Panic( GS_PANIC_CODE, 0x60 );
		}
		else
		{
#ifdef GS_DEB_EM_WRITE_LOG
			*( (UINT32 *)( GS_EM_WRITE_ADDRESS + 4 ) ) = gs_fInitComp;
#endif
			NA_Panic( GS_PANIC_CODE, 0x66 );
		}
	}
	if( ( iSize > GS_HEAP_MAX_BLK_SIZE )||( iSize == 0 ) )
	{
		NA_Panic( GS_PANIC_CODE, 0x21 );
		return( NULL );
	}
#endif
	/*
	** In flat address land, keep the addresses on longword boundaries.
	** This improves performance on most 32 bit machines.
	*/
	fCritSts = GS_EnterCritical();
	{
		iSize = ( iSize + 3 ) & 0xFFFC;
		gs_sHeap.pHeapStaticStart -= iSize;
		pRet = gs_sHeap.pHeapStaticStart;
	}
	GS_ExitCritical( fCritSts );

	return( pRet );
}

/*---------------------------------------------------------------------------
** GS_GetHeapBlocks()
**---------------------------------------------------------------------------
*/
void	GS_GetHeapBlocks( NA_DgGetHeapBlocksType *pNaDgGetHeapBlocks )
{
	NA_DgGetHeapMemberType	*pMember;
	UINT16					i;
	UINT16					iSetCount;

	pNaDgGetHeapBlocks->iMaxPartitions = GS_HEAP_NUM_PARTITIONS;
	iSetCount = ( pNaDgGetHeapBlocks->iGetPartitions < GS_HEAP_NUM_PARTITIONS ) ? pNaDgGetHeapBlocks->iGetPartitions : GS_HEAP_NUM_PARTITIONS;
	pMember = (NA_DgGetHeapMemberType *)( (UINT8 *)pNaDgGetHeapBlocks + sizeof( NA_DgGetHeapBlocksType ) );
	for( i = 0 ; i < iSetCount ; i++ )
	{
		pMember->lSize			= ( UINT32 )gs_sHeap.aiHeapPartitionSize[ i ];
		pMember->lCapacities	= ( UINT32 )gs_sHeap.aiHeapPartitionCapacity[ i ];
		pMember->lPopulations	= ( UINT32 )gs_sHeap.aiHeapPopulation[ i ];
		pMember++;
	}
}

/*---------------------------------------------------------------------------
** GS_AllocateTrrbl()
**---------------------------------------------------------------------------
*/
void	*GS_AllocateTrrbl( UINT16 iSize )
{
	GS_TrrblType *pTrrbl;

	pTrrbl				 = GS_Malloc( iSize );
	pTrrbl->xReturnQueue = GS_NO_QUEUE;
	pTrrbl->eStatus 	 = NA_SUCCESS;
	return( (void*)pTrrbl );
}

/*---------------------------------------------------------------------------
** GS_AllocateTrrblCriti()
**---------------------------------------------------------------------------
*/
void	*GS_AllocateTrrblCriti( UINT16 iSize )
{
	GS_TrrblType *pTrrbl;

	pTrrbl				 = GS_MallocCriti( iSize );
	pTrrbl->xReturnQueue = GS_NO_QUEUE;
	pTrrbl->eStatus 	 = NA_SUCCESS;
	return( (void*)pTrrbl );
}

/*---------------------------------------------------------------------------
** GS_Init()
**---------------------------------------------------------------------------
*/
void	GS_Init( AB_ParamType nParam )
{
	UINT16	i;
#ifdef GS_DEB_HEAP_ALLOC
#ifdef BUILD_DEB
	UINT16	j;
#endif
#endif
#ifdef BUILD_DEB
#ifdef GS_DEB_EM_WRITE_LOG
	UINT8	*pB;
#endif
#endif
FILE *fp;
	switch( nParam )
	{
		case AB_CREATE_RESOURCE:
			/*
			** Create the task.
			*/
			for( i = 0 ; gs_TaskSeed[ i ].xTid != GS_TID_NULL ; i++ )
			{
				GS_CreateTask( &gs_TaskSeed[ i ] );
				AB_Wdt();
			}
#ifdef	GS_USE_APP_TIMER_TRIGGER
			/*
			** Create the event.
			*/
			for( i = 0 ; gs_EventSeed[ i ].xEid != GS_EID_NULL ; i++ )
			{
				GS_CreateEvent( gs_EventSeed[ i ].xEid, gs_EventSeed[ i ].pName );
				AB_Wdt();
			}
#endif
			break;

		case AB_INIT_RESOURCE:
#ifdef BUILD_DEB
#ifdef GS_DEB_EM_WRITE_LOG
			pB = (UINT8 *)GS_EM_WRITE_ADDRESS;
			gs_fHeapDebugLog = ( *( (UINT32 *)pB ) == 0 ) ? TRUE : FALSE;
			pB += sizeof( UINT32 );
			for( i = 0 ; i < GS_HEAP_NUM_PARTITIONS ; i++ )
			{
				gs_paiHeapPopulation[ i ] = (UINT16 *)pB;
				pB += sizeof( UINT16 );
			}
			gs_pHeapDebugLogCounter = (UINT32 *)pB;
			pB += sizeof( UINT32 );
			gs_pHeapDebugLogRecs	= (gs_HeapDebugLogType *)pB;
#else
			gs_fHeapDebugLog		= TRUE;
			gs_pHeapDebugLogCounter = &gs_HeapDebugLogCounter;
			gs_pHeapDebugLogRecs	= &gs_HeapDebugLogRecs[ 0 ];
#endif
			if( gs_fHeapDebugLog )
			{
				*gs_pHeapDebugLogCounter = 0;
			}
#endif
			/*
			** Initialize the static and dynamic heap areas.
			*/
			gs_InitHeap();
#ifdef GS_DEB_HEAP_ALLOC
#ifdef BUILD_DEB
			for( i = 0 ; i < GS_HEAP_NUM_PARTITIONS ; i++ )
			{
				for( j = 0 ; j < GS_HEAP_MAX_CAPACITIES ; j++ )
				{
					gs_HeapMallocLog[ i ][ j ].fUse = FALSE;
				}
			}
#endif
#endif
#ifdef BUILD_DEB
			gs_fInitComp = 0x5A5A5A5A;
#endif
			/*
			** Init the active timers queue.  Malloc a timer block as a dummy head node and init it.
			*/
			gs_sTimers.pActiveTimersQueue = GS_MallocStatic( sizeof( gs_TimerBlkType ) );
			LQ_InitDoubleLinkQueue( gs_sTimers.pActiveTimersQueue );

			gs_sTimers.pActiveTimersQueue->eTmode	   = TIMER_DUMMY;
			gs_sTimers.pActiveTimersQueue->nMSec	   = GS_MAX_TIMEOUT;
			gs_sTimers.pActiveTimersQueue->nRetrigger  = GS_MAX_TIMEOUT;
			/*
			** Init the timer counting globals to zero.
			*/

			gs_sTimers.nTimerRef = gs_sTimers.nTimerCtr = 0L;
			/*
			** Indicate that the active timers list is NOT currently being scanned.
			*/
			gs_sTimers.pNewMinTimer = NULL;
			break;

		case AB_START_TASK:
			for( i = 0 ; gs_TaskSeed[ i ].xTid != GS_TID_NULL ; i++ )
			{
				GS_StartTask( &gs_TaskSeed[ i ], NULL );
			}
			break;
	}
}

