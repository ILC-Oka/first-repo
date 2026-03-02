/****************************************************************************
**
** File Name
** ---------
**
** LQ_UTIL.H
**
*****************************************************************************
**
** Description
** -----------
**
** This source file defines the private interfaces for linked queue services.
** Both single and double linked queues are supported.
**
*****************************************************************************
*/
#ifndef LQ_UTIL_H
#define LQ_UTIL_H

/****************************************************************************
**
** Data Types
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
**
** This typedef defines the fundamental datatype for double linked queues.
** This definition is to be used for internal queue operations only.
** Each application defined object that uses a double linked queue should
** include an element of this type as the first element in its structure,
** but should do so by using the LQ_DOUBLE_LINK_HEADER macro in lq.h.
**
** The head node of a double linked queue does not have a different structure
** from the remainder of the nodes (as with single linked queues).  Every
** node, including the dummy head node, has both a successor pointer and a
** predecessor pointer.  This makes both forward and backward linkages fully
** circular and allows nearly all operations without a traversal of the list.
**
**---------------------------------------------------------------------------
*/
typedef struct lq_DoubleLinkQueueType
{
   struct lq_DoubleLinkQueueType *pNext;
   struct lq_DoubleLinkQueueType *pPrev;
}
lq_DoubleLinkQueueType;

/*---------------------------------------------------------------------------
**
** This typedef defines the fundamental datatype for single linked queues.
** This definition is to be used for internal queue operations only.
** Each application defined object that uses a single linked queue should
** include an element of this type as the first element in its structure,
** but should do so by using the LQ_SINGLE_LINK_HEADER macro in lq.h.
**
**---------------------------------------------------------------------------
*/
typedef struct lq_SingleLinkQueueType
{
   struct lq_SingleLinkQueueType *pNext;
}
lq_SingleLinkQueueType;

#endif
