/****************************************************************************
**
** File Name
** ---------
**
** GS_UTIL.H
**
*****************************************************************************
**
** Description
** -----------
**
** GS Global Services component - private interfaces.
**
** This source file contains private interfaces for the GS_UTIL.C module,
** which contains the implementation of Global Services Utilities.
**
*****************************************************************************
*/
#ifndef GS_UTIL_H
#define GS_UTIL_H

/****************************************************************************
**
**    Constants
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
**
** The GS Dynamic Heap manager included in the GS component manages the heap
** as a collection of partitions, each of which is a singly linked list of
** uniform sized blocks.
**
**---------------------------------------------------------------------------
*/
/* --------------- CIPCore.ini-file Setting ----------------------- */
/*
#define GS_HEAP_NUM_BUCKETS   ( GS_HEAP_MAX_BLK_SIZE / GS_HEAP_MIN_BLK_SIZE )
*/
/* --------------- CIPCore.ini-file Setting End ------------------- */
/****************************************************************************
**
** Data Types
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
**
** gs_HeapSubSystemType
**
** Contains all global data associated with the heap subsystem.  All separate
** data items have been collected up into one structure for easy reference,
** especially while debugging.  There is, actually, only one instance of this
** data structure created in the example code.  A good compiler will generate
** code with no extra overhead for dereferencing the structure because it
** is referenced directly by name and not indirectly via pointer.
**
** A few of the fields in this structure need additional explanation:
**
**
** aiHeapPartitionSize[]:
**
** This array contains the partition block size in bytes for each of the
** defined heap partitions.  Every block size MUST be a multiple of the base
** size (which is defaulted to 16 bytes).  A partition is a linked list of
** uniform sized blocks.  This array is initialized at compile-time from user
** supplied options.
**
**
** aiHeapPartitionCapacity[]:
**
** This array contains the number of blocks (capacity) for each of the
** defined heap partitions.  A partition is a linked list of uniform sized
** blocks.  This array is initialized at compile-time from user supplied
** options.
**
**
** aiHeapPartitionThrottle[]:
**
** This array contains the lower limits of heap partition populations that
** are acceptable for "normal" mode operation.  When the throttle limits have
** been reached or exceeded, recovery actions (such as discarding incoming
** message traffic) will begin to occur.   This array is initialized at
** compile-time from user supplied options.
**
**
** aiHeapPopulation[]:
**
** This array contains the current number of blocks resident in each of the
** defined heap partitions.  A partition is a linked list of uniform sized
** blocks.
**
** apHeapPartitionHeadPtr[]:
**
** This array contains the head pointer of each heap partition.  Allocations
** and deallocations are made from the head of each list (LIFO order).
**
**
** apHeapPartitionInitPtr[]:
**
** This array contains the original head pointer of each heap partition that
** was assigned at initialization time.  These addresses are saved so that
** deallocation can be performed rapidly.  The original allocation of blocks
** for a given partition are contiguous, so by comparing an arbitrary block
** pointer to these initial heap pointers, the partition index can be deduced
** from the pointer alone.  This fact is central to the implementation of
** GS_Free().
**
**
** pHeapStaticStart;
**
** This pointer variable contains the current starting address of the
** contiguous area allocated for static heap memory management (i.e. for
** GS_MallocStatic() ).  This boundary address decreases (moves downward
** to lower addresses) each time a static allocation is made.  Crossover
** into the dynamic heap area is not allowed.  It is detected and results
** in a fatal fault being logged.
**
**
** aiHeapPartitionLookup[]:
**
** This array contains the memory partition indices used to translate from
** allocation request size to a partition index.  Arithmetic is performed
** upon the request size to generate a "bucket number" which is then used
** as an index into this array.  The value looked up is the partition index
** corresponding to that "bucket number".
**
**---------------------------------------------------------------------------
*/
/* --------------- CIPCore.ini-file Setting ----------------------- */
typedef struct gs_HeapSubSystemType
{
/*
   	UINT16  aiHeapPartitionSize[ GS_HEAP_NUM_PARTITIONS ];
   	UINT16  aiHeapPartitionCapacity[ GS_HEAP_NUM_PARTITIONS ];
   	UINT16  aiHeapPartitionThrottle[ GS_HEAP_NUM_PARTITIONS ];
   	UINT16  aiHeapPopulation[ GS_HEAP_NUM_PARTITIONS ];
   	void	*apHeapPartitionHeadPtr[ GS_HEAP_NUM_PARTITIONS ];
   	void 	*apHeapPartitionInitPtr[ GS_HEAP_NUM_PARTITIONS + 1 ];
   	UINT8 	*pHeapStaticStart;
	UINT16  aiHeapPartitionLookup[ GS_HEAP_NUM_BUCKETS ];
*/
   	UINT16  *aiHeapPartitionSize;
   	UINT16  *aiHeapPartitionCapacity;
   	UINT16  *aiHeapPartitionThrottle;
   	UINT16  *aiHeapPopulation;
   	void	**apHeapPartitionHeadPtr;
   	void 	**apHeapPartitionInitPtr;
   	UINT8 	*pHeapStaticStart;
	UINT16  *aiHeapPartitionLookup;
}
gs_HeapSubSystemType;

/* --------------- CIPCore.ini-file Setting End ------------------- */

/*---------------------------------------------------------------------------
**
** gs_HeapDebugLogType
**
**---------------------------------------------------------------------------
*/
#ifdef BUILD_DEB
typedef struct gs_HeapDebugLogType
{
	UINT32	lType;
	UINT32	lTid;
	UINT32	lIndex;
	UINT32	lAddress;
}
gs_HeapDebugLogType;
#endif

/*---------------------------------------------------------------------------
**
** gs_TimerSubSystemType
**
**---------------------------------------------------------------------------
*/
typedef struct gs_TimerSubSystemType
{
   	gs_TimerBlkType *pActiveTimersQueue;	/* queue of active timers        */
   	gs_TimerBlkType	*pNewMinTimer;         	/* new minimum value timer       */
   	GS_MSecType     nTimerCtr;            	/* active timers down counter    */
   	GS_MSecType     nTimerRef;            	/* active timers reference value */
	UINT32			lSystemCount;
}
gs_TimerSubSystemType;

/*---------------------------------------------------------------------------
**
** gs_HeapMallocLogType
**
**---------------------------------------------------------------------------
*/
#ifdef GS_DEB_HEAP_ALLOC
#ifdef BUILD_DEB
typedef struct gs_HeapMallocLogType
{
   	BOOL8	fUse;
	UINT8	*pBlk;
}
gs_HeapMallocLogType;
#endif
#endif

/****************************************************************************
**
** Globals
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
**
** heap, and timer subsystem data structures.
**
**---------------------------------------------------------------------------
*/
extern	gs_HeapSubSystemType  gs_sHeap;
extern	gs_TimerSubSystemType gs_sTimers;

/****************************************************************************
**
** Services
**
*****************************************************************************
*/
void 	gs_AdjustTimer	( gs_TimerBlkType *pTmr );
void	gs_TimerProc	( void );
void 	gs_InitHeap		( void );
#ifdef BUILD_DEB
void	gs_HeapDebugLog	( UINT32 lType, UINT16 iIndex, void *pBlk );
#endif
#ifdef GS_DEB_HEAP_PRTCHK
BOOL8	gs_HeadPtrCheck	( void );
#endif

#define gs_ComputePartitionIndex( iSize )	( gs_sHeap.aiHeapPartitionLookup[ ( (iSize) - 1 ) / GS_HEAP_MIN_BLK_SIZE ] )

#endif

