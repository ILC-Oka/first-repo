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
typedef	unsigned long		error_code;

typedef	unsigned long		u_int32;
typedef	unsigned short	u_int16;
typedef	unsigned char		u_int8;

#include <stdio.h>
#include <stdlib.h>

#include <CiComm.h>
#include <na_srv.h>

#include "gs.h"
#include "lancrst.h"		/* execute_reset() */
#include "hw_chk2.h"		/* hwchk_battery() */
#include "nsutility.h"
#include "def_ini_ext.h"	/* RESET_ENABLE */

/****************************************************************************
**
** Private Globals
**
*****************************************************************************
*/


/****************************************************************************
**
** Private Services
**
*****************************************************************************
*/
error_code	hwchk_battery( UINT32* lStatus )
{
	if ( !lStatus )
		return 	1;

	if ( 0 ){		//TODO:will implement it
		*lStatus = 1;
	}else{
		*lStatus = 0;
	}
	return		0;
}

u_int8		execute_reset(void)
{
	//TODO:will implement it
	return		0;
}

/****************************************************************************
**
** Public Services
**
*****************************************************************************
*/


/****************************************************************************/
/*																			*/
/* 						NS Services				 							*/
/*																			*/
/****************************************************************************/
/*--------------------------------------------------------------------------*/
/* NS_GetStatus()															*/
/*--------------------------------------------------------------------------*/
StatusType NS_GetStatus( void* param )
{
	ST_GetDeviceStsType* pDeviceStatus = (ST_GetDeviceStsType*)param;
	UINT32 lStatus;

	/* NS don't support I/O connection */
	pDeviceStatus->WORD = NS_STATUS_BIT_NO_IO_CONNECTION;

	/*****************************/
	/* Check Minor Unrecoverable */
	/*****************************/
	/* Check battery low status */
	if( hwchk_battery( &lStatus ) != 0 )
	{
		pDeviceStatus->WORD |= NS_STATUS_MINOR_UNRECOVERABLE_FAULT;
	}
	else
	{
		if( lStatus != 0 )
		{
			pDeviceStatus->WORD |= NS_STATUS_MINOR_UNRECOVERABLE_FAULT;
		}
	}
	return( NA_SUCCESS );
}

/*--------------------------------------------------------------------------*/
/* NS_Reset()																*/
/*--------------------------------------------------------------------------*/
StatusType NS_Reset( void* param )
{
//	DV_ResetRequestType *pResetMode = (DV_ResetRequestType *)param;

	/* NS don't support "out of box" reset, so we will excute "normal" reset */
	/* if received "ResetMode" is "1"(out of box reset).					 */

	execute_reset();	
	return( NA_SUCCESS );
}

/*--------------------------------------------------------------------------*/
/* NS_CheckResetEnableMode()												*/
/*--------------------------------------------------------------------------*/
StatusType NS_CheckResetEnableMode( void* param )
{
//	DV_ResetRequestType *pDvResetRequest = (DV_ResetRequestType *)param;

	/* Check paramer "ResetEnable" in CIPCore.ini */
	if( RESET_ENABLE )
	{
		return( NA_SUCCESS );
	}
	else
	{
		return( FAILURE );
	}
}

