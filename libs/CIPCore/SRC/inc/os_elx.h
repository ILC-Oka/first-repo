/****************************************************************************
**
** File name
** ---------
**
** OS_ELX.h
**
*****************************************************************************
**
** Description
** -----------
**
** ELX-TRON specific interface.
**
*****************************************************************************
*/
/****************************************************************************
**
** (C)  Copyright OMRON Corporation 2001 : All Rights Reserved
**
*****************************************************************************
*/
#ifndef OS_ELX_H
#define OS_ELX_H

/****************************************************************************
**
** Data Types
**
*****************************************************************************
*/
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
   	PRI	nPrio;
	INT	lStackSize;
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
EXTFUNC void			OS_CreateMsgBox		( ID xMid, B *pName );
EXTFUNC void			OS_CreatePool		( ID xPid, INT iCount, INT iSize, B *pName );
EXTFUNC UINT			OS_WaitEvent		( ID xEid );
EXTFUNC unsigned long	OS_EnterIMask		( unsigned long newmsk );

#endif

