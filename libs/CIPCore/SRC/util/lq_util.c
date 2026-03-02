/****************************************************************************
**
** File Name
** ---------
**
** LQ_UTIL.C
**
*****************************************************************************
**
** Description
** -----------
**
** This source file contains services for implementing linked queues.
**
** Services are defined for managing both singly and doubly linked queues.
** In both cases, a dummy head node containing a forward and a backward link
** is used to avoid special cases of empty queues and other boundary
** conditions.
**
*****************************************************************************
*/
/****************************************************************************
**
** (C)  Copyright OMRON Corporation 1999 : All Rights Reserved
**
*****************************************************************************
*/
#include "CiComm.h"

#include "ab.h"         /* basic services API public interfaces            */
#include "lq.h"         /* linked queues public interfaces                 */

/****************************************************************************
**
** Public Services
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
** LQ_PutDoubleLinkQueue()
**---------------------------------------------------------------------------
*/
void	LQ_PutDoubleLinkQueue( void *pHead, void *pNew )
{
   	/*
   	** We're inserting the new node at the tail of the list
   	** between the tail node (predecessor of the head node) and the head node.
   	*/
   	/*
   	** Successor of the new node is the head node.
   	** Predecessor of the new node is the predecessor of the head node.
   	*/
   	( (lq_DoubleLinkQueueType *)pNew )->pNext  = pHead;
   	( (lq_DoubleLinkQueueType *)pNew )->pPrev = ( (lq_DoubleLinkQueueType *)pHead )->pPrev;
   	/*
   	** Successor of the tail node is the new node.
   	** Predecessor of the head node is the new node.
   	*/
   	( (LQ_QueueHeadNodeType *)( (LQ_QueueHeadNodeType *)pHead )->pPrev )->pNext = pNew;
   	( (LQ_QueueHeadNodeType *)pHead )->pPrev = pNew;
}

/*---------------------------------------------------------------------------
** LQ_PutSingleLinkQueue()
**---------------------------------------------------------------------------
*/
void	LQ_PutSingleLinkQueue( void *pHead, void *pNew )
{
   	/*
   	** Successor of the new node is the head node.
   	*/
   	( (lq_SingleLinkQueueType *)pNew )->pNext = pHead;
   	/*
   	** Successor of the old tail element is the new node.
   	*/
   	( (lq_SingleLinkQueueType *)( (LQ_QueueHeadNodeType *)pHead )->pPrev )->pNext = pNew;
   	/*
   	** New node is now tail node, update tail pointer of head node.
   	*/
   	( (LQ_QueueHeadNodeType *)pHead)->pPrev = pNew;
}

/*---------------------------------------------------------------------------
** LQ_RemoveDoubleLinkQueue()
**---------------------------------------------------------------------------
*/
void	LQ_RemoveDoubleLinkQueue( void *pNode )
{
	/*
   	** Set the predecessor of the successor of the node to be removed to the
   	** predecessor of the node to be removed.
   	*/
   	( (lq_DoubleLinkQueueType *)( (lq_DoubleLinkQueueType *)pNode )->pNext )->pPrev = ( (lq_DoubleLinkQueueType *)pNode )->pPrev;
   	/*
   	** Set the successor of the predecessor of the node to be removed to the
   	** successor of the node to be removed.
   	*/
   	( (lq_DoubleLinkQueueType *)( (lq_DoubleLinkQueueType *)pNode)->pPrev)->pNext = ( (lq_DoubleLinkQueueType *)pNode )->pNext;
}

/*---------------------------------------------------------------------------
** LQ_TakeSingleLinkQueue()
**---------------------------------------------------------------------------
*/
void	*LQ_TakeSingleLinkQueue( void *pHead )
{
	lq_SingleLinkQueueType	*pTemp;

   	/*
   	** Grab the first entry in the list.
   	*/
	pTemp = (lq_SingleLinkQueueType *)( ( (LQ_QueueHeadNodeType *)pHead )->pNext );
   	/*
   	** Successor of head node is next node in the list.
   	*/
	( (LQ_QueueHeadNodeType *)pHead )->pNext = (void *)(pTemp->pNext);
   	/*
   	** Special case if we've just taken the last node off the list:
   	** adjust predecessor of head to point at head, i.e. indicate empty.
   	*/
   	if( ( (LQ_QueueHeadNodeType *)pHead )->pNext == pHead )
   	{
      	( (LQ_QueueHeadNodeType *)pHead )->pPrev = pHead;
   	}
   	/*
   	** Return the entry removed from the list.
   	*/
   	return( (void *)pTemp );
}

