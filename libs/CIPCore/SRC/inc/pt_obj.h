/****************************************************************************
**
** File Name
** ---------
**
** PT_OBJ.H
**
*****************************************************************************
**
** Description
** -----------
**
** This module contains the private interfaces for the Port Object.
**
*****************************************************************************
*/
/****************************************************************************
**
** (C)  Copyright OMRON Corporation 2001 : All Rights Reserved
**
*****************************************************************************
*/
#ifndef PT_OBJ_H
#define PT_OBJ_H

/****************************************************************************
**
** Typedefs
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
**
** pt_upsTrrblType
**
** Union of pointers to all tribble types used by the Tcp/Ip Interface object.
** Helps to eliminate those unsightly type casts.
**
**---------------------------------------------------------------------------
*/
typedef union pt_upsTrrblType
{
   	GS_TrrblType             	*Generic;
   	CD_PacketTrrblType       	*Packet;
	MR_RegistrationTrrblType	*Register;
   	CM_AppOpenCloseTrrblType 	*AppOpenClose;
}
pt_upsTrrblType;

/****************************************************************************
**
** Services
**
*****************************************************************************
*/
UINT16  	pt_PortToInstanceNum			( UINT16 iPortNum );
UINT16		pt_GetPortPath					( UINT16 iPortNum, UINT8 *aPortSeg );
void		pt_RxUnscheduledPacket			( CD_PacketTrrblType *Packet );
void		pt_ProcessClassRequest			( CD_PacketTrrblType *pTrrbl );
UINT16		pt_ProcessGetAttrSingleClass	( CD_PacketTrrblType *pTrrbl );
void		pt_ProcessInstanceRequest		( CD_PacketTrrblType *pTrrbl );
UINT16		pt_ProcessGetAttrAllInstance	( CD_PacketTrrblType *pTrrbl );
UINT16		pt_ProcessGetAttrSingleInstance	( CD_PacketTrrblType *pTrrbl );
UINT16	    pt_ProcessSetAttrSingleInstance ( CD_PacketTrrblType *pTrrbl );
UINT16      pt_ProcessGetAttrAllClass       (CD_PacketTrrblType *pTrrbl);

#endif

