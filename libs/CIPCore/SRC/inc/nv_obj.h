/****************************************************************************
**
** File name
** ---------
**
** NV_OBJ.H
**
*****************************************************************************
**
** Description
** -----------
**
** Private definitions for the Non-Volatile Storage Object.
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
#ifndef NV_OBJ_H
#define NV_OBJ_H

/****************************************************************************
**
** Typedefs
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
** nv_DataType
**---------------------------------------------------------------------------
*/
typedef struct nv_DataType
{
   	UINT32  lWriteSize;
   	UINT32  lWriteOffset;
   	UINT32  lReadOffset;
}
nv_DataType;

/*---------------------------------------------------------------------------
** nv_TrrblType
**---------------------------------------------------------------------------
*/
typedef union nv_TrrblType
{
	GS_TrrblType        *Generic;
	NV_ReqTrrblType		*ReqTrrbl;
}
nv_TrrblType;

/****************************************************************************
**
** Private Services Prototype
**
*****************************************************************************
*/
void	nv_FindData				( NV_ReqTrrblType *psTrrbl );
void	nv_ReadCheckId			( NV_ReqTrrblType *psTrrbl );
void	nv_ReadData				( NV_ReqTrrblType *psTrrbl );
void	nv_WriteClose			( NV_ReqTrrblType *psTrrbl );
void	nv_WriteData			( NV_ReqTrrblType *psTrrbl );
void	nv_WriteCheckId			( NV_ReqTrrblType *psTrrbl );
void	nv_WriteOpen			( NV_ReqTrrblType *psTrrbl );
void	nv_WriteOpenWithRange	( NV_ReqTrrblType *psTrrbl );
void	nv_Clear				( NV_ReqTrrblType *psTrrbl );
void	nv_DirectWrite			( NV_ReqTrrblType *psTrrbl );
void	nv_DirectCheckIdWrite	( NV_ReqTrrblType *psTrrbl );

#endif

