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
StatusType NS_GetStatus( ST_GetDeviceStsType* pDeviceStatus )
{
	UINT32 lStatus;

	/* NS don't support I/O connection */
	pDeviceStatus->WORD = NS_STATUS_BIT_NO_IO_CONNECTION;

	/*****************************/
	/* Check Minor Unrecoverable */
	/*****************************/
	/* Check battery low status */
	if( hwchk_battery( &lStatus ) != SUCCESS )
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
void NS_Reset( DV_ResetRequestType *pResetMode )
{
	/* NS don't support "out of box" reset, so we will excute "normal" reset */
	/* if received "ResetMode" is "1"(out of box reset).					 */
	execute_reset();
}

/*--------------------------------------------------------------------------*/
/* NS_CheckResetEnableMode()												*/
/*--------------------------------------------------------------------------*/
StatusType NS_CheckResetEnableMode( DV_ResetRequestType *pDvResetRequest )
{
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
