/****************************************************************************
**
** File Name
** ---------
**
** LQ.H
**
*****************************************************************************
**
** Description
** -----------
**
** This source file defines the public interfaces for linked queue services.
** Both single and double linked queues are supported.
**
** Linked queues are FIFO lists implemented by stringing the list linkage
** through the first few bytes of each entry.  Both single and double linked
** queues are supported.
**
** The single linked queue structures are appropriate for any queuing
** application where the FIFO order of the queue will not be violated.  In
** this case, deletions are never made from the middle of the queue. The head
** pointer for this type of queue contains TWO pointers: one to the head
** element and another to the tail element.  All other elements contain only
** one pointer (to the successor).
**
** The double linked queue structures are appropriate for applications that
** will make deletions at random points in the queue, without having to
** search the queue.  This can be accomplished by keeping two pointers in
** each queue element: a successor pointer ("next") and a predecessor
** pointer ("prev").
**
** In handling linked queues, it is important to be able to delete ANY queue
** element without having to deal with deletion from the head as a special
** case.  This is accomplished by reserving the first element of each queue
** (pointed to by "head") as a "dummy" element.  This element is essentially
** just a queue head pointer.  The condition for an empty queue is:
**
**      next( head ) = pointer to head itself
**
** If a given queue is empty, deletion from it becomes a no-op.  These linked
** queue implementations are universal and can be used to create queues whose
** elements are all different types and different sizes.  Of course, this
** implementation applies equally well to queues of uniform type.  The first
** few bytes of each queue element must be dedicated to the queue pointers.
**
** Types for linked queue elements should include as their first structure
** component the type "LQ_SingleLinkQueueType" or "LQ_DoubleLinkQueueType"
** defined below.
**
** All of the simpler queue services are implemented as macros (init, empty,
** not_empty, etc.), but the basic put, take, and remove routines are
** implemented as functions.
**
*****************************************************************************
*/
#ifndef LQ_H
#define LQ_H

#include "lq_util.h"

/****************************************************************************
**
** Data Types
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
**
** This typedef defines the datatype used for the head node of a both
** singly and doubly linked queues.
**
** For doubly linked queues, the tail pointer is the previous pointer
** (it really points to the tail entry in the queue in either case...)
**
**---------------------------------------------------------------------------
*/
typedef struct LQ_QueueHeadNodeType
{
   	void	*pNext;
	void	*pPrev;
}
LQ_QueueHeadNodeType;

/*---------------------------------------------------------------------------
**
** The common portion of any user defined structure that is to be
** managed in singly or doubly linked queues.  This macro is to be included
** as the first part of any queued user structure.
**
**---------------------------------------------------------------------------
*/
#define LQ_SINGLE_LINK_HEADER( UserType ) \
   struct UserType *pNext

#define LQ_DOUBLE_LINK_HEADER( UserType ) \
   struct UserType *pNext;                \
   struct UserType *pPrev

/****************************************************************************
**
** Services
**
*****************************************************************************
*/
#define LQ_EmptyDoubleLinkQueue( pH )	( ( (LQ_QueueHeadNodeType *)(pH) )->pNext == (void*)( pH ) )
#define LQ_EmptySingleLinkQueue( pH )	LQ_EmptyDoubleLinkQueue( pH )

#define LQ_InitDoubleLinkQueue( pH )  							 \
{                                     							 \
   ( (LQ_QueueHeadNodeType *)(pH) )->pNext = (void*)( pH );      \
   ( (LQ_QueueHeadNodeType *)(pH) )->pPrev = (void*)( pH );      \
}

#define LQ_InitSingleLinkQueue( pH )	LQ_InitDoubleLinkQueue( pH )

EXTFUNC void	LQ_PutDoubleLinkQueue		( void *pH, void *pX );
EXTFUNC void 	LQ_PutSingleLinkQueue		( void *pH, void *pX );
EXTFUNC void 	LQ_RemoveDoubleLinkQueue	( void *pX );
EXTFUNC void 	*LQ_TakeSingleLinkQueue		( void *pH );

#endif

