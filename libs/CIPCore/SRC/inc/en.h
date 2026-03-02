/****************************************************************************
**
** File Name
** ---------
**
** EN.H
**
*****************************************************************************
**
** Description
** -----------
**
** Ethernet Communications Device Public Interfaces.
**
** Public interface definitions for the Communications Device, a "virtual"
** hardware device that is a device independent abstraction of any
** general communications device.
**
** The device independent CD interface shields the upper level software
** from any device specific details.
**
*****************************************************************************
*/
/****************************************************************************
**
** (C)	Copyright OMRON Corporation 2001 : All Rights Reserved
**
*****************************************************************************
*/
#ifndef EN_H
#define EN_H

/****************************************************************************
**
** Constants
**
*****************************************************************************
*/
/*
** Defined fixed tags.
** First group are ASIC configuration and status tags.
** Second group are higher level software defined tags.
*/
#define EN_UCMM_FTAG			 0x83  /* UCMM							   */

/****************************************************************************
**
** Typedefs
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
**
** EN_ClearTrrblType
**
**---------------------------------------------------------------------------
*/
typedef struct EN_ClearTrrblType
{
	GS_TRRBL_HEADER;
	void	*xUserHandle;
	UINT16	iAreaIndex;
}
EN_ClearTrrblType;

/*---------------------------------------------------------------------------
**
** Internal state
**
**---------------------------------------------------------------------------
*/
typedef enum EN_StateType
{
	EN_STATE_INIT,
	EN_STATE_OFFLINE,
	EN_STATE_ONLINE
}
EN_StateType;

/****************************************************************************
**
** Globals
**
*****************************************************************************
*/
extern	EN_StateType	EN_eEnState;
extern	BOOL8			EN_fTxRun;

/****************************************************************************
**
** Public Services
**
*****************************************************************************
*/
EXTFUNC void		EN_CD_ListIdentityResponse	( UINT32 lSrcHost );
EXTFUNC TASKRETURN	EN_CD_ConfigTask			( TASKPARAM );
EXTFUNC TASKRETURN	EN_CD_TxUnscheduledTask 	( TASKPARAM );
#ifdef EN_USE_CLASS_1
#ifdef	EN_USE_REAL_UDP
EXTFUNC void		EN_CD_RealRPITxExtCount 	( void );
EXTFUNC TASKRETURN	EN_CD_RealRPITxTask 		( TASKPARAM );
#else
EXTFUNC TASKRETURN	EN_CD_SockAPITxTask 		( TASKPARAM );
#endif

EXTFUNC	void		EN_RefreshClass1Recv		( void );
#define EN_RunIdleSet( fTxRun ) 				( EN_fTxRun = ( fTxRun ) )

#endif
#ifdef CM_USE_IO_BRIDGE
BOOL8				EN_C1RefreshSend			( UINT16 iTid );
#endif
EXTFUNC void		EN_CD_Init					( AB_ParamType nParam );

#endif

