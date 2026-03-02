/****************************************************************************
**
** File Name
** ---------
**
** EV_UTIL.H
**
*****************************************************************************
**
** Description
** -----------
**
** This module contains the private interfaces for the Ethernet non-volatile
** storage utilities.
**
*****************************************************************************
*/
/****************************************************************************
**
** (C)  Copyright OMRON Corporation 1999 : All Rights Reserved
**
*****************************************************************************
*/
#ifndef EV_UTIL_H
#define EV_UTIL_H

/****************************************************************************
**
** Constants
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
**
** ev_ServiceIndexType
**
**---------------------------------------------------------------------------
*/
typedef	enum ev_ServiceIndexType
{
	EV_SRVI_SETTCPIP = 0,
	EV_SRVI_CLRTCPIP,
	EV_SRVI_SETETHER,
	EV_SRVI_CLRETHER,
	EV_SRVI_END
}
ev_ServiceIndexType;

/****************************************************************************
**
** Typedefs
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
**
** EV_ResTrrblType
**
**---------------------------------------------------------------------------
*/
typedef struct EV_ResTrrblType
{
	GS_TRRBL_HEADER;
	ev_ServiceIndexType	eServiceIndex;
	UINT16				iRespsts;
}
EV_ResTrrblType;

/*---------------------------------------------------------------------------
**
** ev_ServiceStateType
**
**---------------------------------------------------------------------------
*/
typedef	struct	ev_ServiceStateType
{
	BOOL8			fActive;
	UINT16			iSrvcode;
	GS_MsgQueueType xQueue;
}
ev_ServiceStateType;

/****************************************************************************
**
** Private services
**
*****************************************************************************
*/
void	ev_WriteResponse	( ETN_MessageType *ev_msg );

/****************************************************************************
**
** Public services
**
*****************************************************************************
*/
EXTFUNC	BOOL8		EV_WriteRequest	( ev_ServiceIndexType eIndex, void *pData, GS_MsgQueueType xQueue );
EXTFUNC	TASKRETURN	EV_Task			( TASKPARAM );
EXTFUNC	void		EV_Init			( AB_ParamType nParam );

#endif

