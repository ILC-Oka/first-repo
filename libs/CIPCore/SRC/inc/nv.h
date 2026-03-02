/****************************************************************************
**
** File Name
** ---------
**
** NV.H
**
*****************************************************************************
**
** Description
** -----------
**
** Public definitions for the Non-Volatile Storage Object.
** This object also include support for non-volatile storage needs
** internal to the device.
**
*****************************************************************************
*/
/****************************************************************************
**
** (C)  Copyright OMRON Corporation 2001 : All Rights Reserved
**
*****************************************************************************
*/
#ifndef NV_H
#define NV_H

#include "na_srv.h"

/****************************************************************************
**
** Public object interface - Structures
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
**
** NV_ReqTrrblType
**
**---------------------------------------------------------------------------
*/
typedef struct NV_ReqTrrblType
{
	GS_TRRBL_HEADER;
	NvParamIdType	nArea;
	UINT32			lSize;
	UINT32			lOffset;
	UINT16			*piBuffer;
	void            *xUserHandle;
}
NV_ReqTrrblType;

/****************************************************************************
**
** Public data
**
*****************************************************************************
*/
extern	GS_MsgQueueType	NV_xQid;

/****************************************************************************
**
** Public internal object interface - Services
**
*****************************************************************************
*/
EXTFUNC	BOOL8		NV_FlashDirectRead			( UINT16 *pDes, NvParamIdType nArea, UINT32 lReadSize );
EXTFUNC	BOOL8		NV_FlashDirectReadIdCheck	( UINT16 *pDes, NvParamIdType nArea );
EXTFUNC	TASKRETURN	NV_ObjectTask				( TASKPARAM );
EXTFUNC	void		NV_Init						( AB_ParamType nParam );

#endif

