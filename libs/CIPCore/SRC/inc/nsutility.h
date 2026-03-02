/****************************************************************************
**
** (C)	Copyright OMRON Corporation 2007 : All Rights Reserved
**
*****************************************************************************
*/
/****************************************************************************
** Description
** -----------
** NS specific status implementation.
*****************************************************************************
*/
#ifndef  NSUTILITY_H
#define NSUTILITY_H

#include <na_srv.h>

/****************************************************************************
**
** Private Globals
**
*****************************************************************************
*/


/****************************************************************************
**
** Constants
**
*****************************************************************************
*/
/* Status bits */
#define	NS_STATUS_BIT_CONFIGURED				0x0004
#define NS_STATUS_BIT_NO_IO_CONNECTION			0x0030

/* Fault bits */
#define NS_STATUS_FAULT_MASK					0x0F00
#define NS_STATUS_MINOR_RECOVERABLE_FAULT		0x0100
#define NS_STATUS_MINOR_UNRECOVERABLE_FAULT		0x0200
#define NS_STATUS_MAJOR_RECOVERABLE_FAULT		0x0400
#define NS_STATUS_MAJOR_UNRECOVERABLE_FAULT		0x0800


/****************************************************************************/
/*																			*/
/* 						NS Status Services		 							*/
/*																			*/
/****************************************************************************/
EXTFUNC StatusType		NS_GetStatus( void* pDeviceStatus );
EXTFUNC StatusType 	   NS_Reset( void* pResetMode );
EXTFUNC StatusType		NS_CheckResetEnableMode( void* pDvResetRequest );

#endif	/* NSUTILITY_H */
