/****************************************************************************
**
** File Name
** ---------
**
** ER_OBJ.H
**
*****************************************************************************
**
** Description
** -----------
**
** This module contains the private interfaces for the Ethernet real-time driver
** Object.
**
*****************************************************************************
*/
/****************************************************************************
**
** (C)	Copyright OMRON Corporation 1999 : All Rights Reserved
**
*****************************************************************************
*/
#ifndef ER_OBJ_H
#define ER_OBJ_H

/****************************************************************************
**
** Constants
**
*****************************************************************************
*/
#define	ER_RATE_BASE_PRECISION	1000L
#define ER_RATE_BASE_TIME		( 10000L * ER_RATE_BASE_PRECISION )	/* 1000s 	*/
#define ER_RATE_BASE_TICK		100L								/* 100us	*/

/****************************************************************************
**
** Typedefs
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
**
** Union of pointers to all tribble types used by the identity object.
** Helps to eliminate those unsightly type casts.
**
**---------------------------------------------------------------------------
*/
typedef union er_upsTrrblType
{
   	GS_TrrblType			 	*Generic;
   	MR_RegistrationTrrblType	*Register;
   	CD_PacketTrrblType		 	*Packet;
}
er_upsTrrblType;

/*---------------------------------------------------------------------------
**
** Class attribute structure.
**
**---------------------------------------------------------------------------
*/
typedef struct er_LeClassAttributeType
{
   LeUINT16 iLeRevision;
   LeUINT16	iLeMaxInstance;
}
er_LeClassAttributeType;

/*---------------------------------------------------------------------------
**
** Instance attribute structure.
**
**---------------------------------------------------------------------------
*/
typedef struct er_LeInsAllAttributeType
{
   UINT8	lLeTotalPps[ 4 ];
   UINT8	lLeCurrentUdpPps[ 4 ];
}
er_LeInsAllAttributeType;


/****************************************************************************
**
** Private Services Prototype
**
*****************************************************************************
*/
UINT16	er_GetAttrAllClass		( CD_PacketTrrblType *psTrrbl );
UINT16	er_GetAttrSingleClass	( CD_PacketTrrblType *psTrrbl );
UINT16	er_GetAttrAllInstance	( CD_PacketTrrblType *psTrrbl );
void	er_ProcessRequest		( CD_PacketTrrblType *psTrrbl );

#endif

