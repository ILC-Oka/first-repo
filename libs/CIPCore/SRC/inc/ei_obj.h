/****************************************************************************
**
** File Name
** ---------
**
** EI_OBJ.H
**
*****************************************************************************
**
** Description
** -----------
**
** This module contains the private interfaces for the Ethernet list identity
** object.
**
*****************************************************************************
*/
/****************************************************************************
**
** (C)	Copyright OMRON Corporation 1999 : All Rights Reserved
**
*****************************************************************************
*/
#ifndef EI_OBJ_H
#define EI_OBJ_H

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
typedef union ei_upsTrrblType
{
	GS_TrrblType					*Generic;
	MR_RegistrationTrrblType   	 	*Register;
	CD_PacketTrrblType		   		*Packet;
	CD_DeviceLstTrrblType			*DevLst;
	CD_GetNodeListReqTrrblType		*GetEIPNodeList;
}
ei_upsTrrblType;

/*---------------------------------------------------------------------------
**
** ei_GetFragmentReqType
**
**---------------------------------------------------------------------------
*/
typedef struct ei_GetFragmentReqType
{
	LeUINT16	iLeSizeWord;
	LeUINT16	iLeOffsetWord;
}
ei_GetFragmentReqType;

/*---------------------------------------------------------------------------
**
** Class attribute structure.
**
**---------------------------------------------------------------------------
*/
typedef struct ei_LeClassAttributeType
{
	LeUINT16	iLeRevision;
	LeUINT16	iLeMaxInstance;
}
ei_LeClassAttributeType;

/*---------------------------------------------------------------------------
**
** ei_ReqSaveType
**
**---------------------------------------------------------------------------
*/
typedef struct	ei_ReqSaveType
{
	/* CD_PacketTrrblType  *psTrrbl; */
	void			*psTrrbl;
	UINT8			bService;
	UINT8			bPad[3];
}
ei_ReqSaveType;

/*---------------------------------------------------------------------------
**
** ei_DataType
**
**---------------------------------------------------------------------------
*/
typedef  struct ei_DataType
{
	UINT32			iIpList[ EI_MAX_IP_LIST ];
	UINT32			iIpListWork[ EI_MAX_IP_LIST ];
	UINT16			iIpListCount;
	UINT16			iPad;
	ei_ReqSaveType	xReqSave;
}
ei_DataType;

/****************************************************************************
**
** Private Services Prototype
**
*****************************************************************************
*/
UINT16	ei_GetDeviceListRequest 	( void );
void	ei_GetSummaryResponse		( CD_DeviceLstTrrblType *pTrrbl );
UINT16	ei_GetAttrAllClass			( CD_PacketTrrblType *psTrrbl );
UINT16	ei_GetAttrSingleClass		( CD_PacketTrrblType *psTrrbl );
UINT16	ei_GetAttrSingleInstance	( CD_PacketTrrblType *psTrrbl );
UINT16	ei_GetAttrFragmentInstance	( CD_PacketTrrblType *psTrrbl );
void	ei_ProcessRequest			( CD_PacketTrrblType *psTrrbl );

#endif

