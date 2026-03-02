/****************************************************************************
**
** File name
** ---------
**
** os_hi7700.h
**
*****************************************************************************
**
** Description
** -----------
**
** HI7700/4 specific interface.
**
*****************************************************************************
*/
/****************************************************************************
**
** (C)	Copyright OMRON Corporation 2001 : All Rights Reserved
**
*****************************************************************************
*/
#ifndef OS_HI7700_H
#define OS_HI7700_H

/****************************************************************************
**
** Data Types
**
*****************************************************************************
*/

typedef void   TASK;
typedef TASK   (*TASKP)();		/* pointer to task /

/*---------------------------------------------------------------------------
**
** OS_TaskSeedType
**
**---------------------------------------------------------------------------
*/

typedef struct OS_TaskSeedType
{
	ID	xTid;
	FP	pRoutine;
	PRI nPrio;
	INT lStackSize;
	B	*pName;
}
OS_TaskSeedType;

/****************************************************************************
**
** Services
**
*****************************************************************************
*/
EXTFUNC void			OS_CreateTask		( OS_TaskSeedType *pPrm );
EXTFUNC void			OS_CreateEvent		( ID xEid, B *pName );
EXTFUNC void			OS_CreateSemaphore	( ID xSid, B *pName );
EXTFUNC void			OS_CreateMsgBox 	( ID xMid, B *pName );
EXTFUNC UW				OS_WaitEvent		( ID xEid );
EXTFUNC unsigned long	OS_EnterIMask		( unsigned long newmsk );
EXTFUNC unsigned long	OS_EnterCritical	( PRI xPri );

#endif
