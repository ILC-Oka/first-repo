/****************************************************************************
**
** File Name
** ---------
**
** TP_OBJ.H
**
*****************************************************************************
**
** Description
** -----------
**
** This module contains the private interfaces for the TCP/IP interface Object.
**
*****************************************************************************
*/
/****************************************************************************
**
** (C)	Copyright OMRON Corporation 1999 : All Rights Reserved
**
*****************************************************************************
*/
#ifndef TP_OBJ_H
#define TP_OBJ_H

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
typedef union tp_upsTrrblType
{
   	GS_TrrblType			 	*Generic;
   	MR_RegistrationTrrblType	*Register;
   	CD_PacketTrrblType		 	*Packet;
#ifdef	EN_USE_EV_SERVICE
	EV_ResTrrblType				*EvRes;
	EN_ClearTrrblType			*ParamClear;
#endif
}
tp_upsTrrblType;

/*---------------------------------------------------------------------------
**
** Class attribute structure.
**
**---------------------------------------------------------------------------
*/
typedef struct tp_LeClassAttributeType
{
   LeUINT16  iLeRevision;
   LeUINT16  iLeMaxInstance;
}
tp_LeClassAttributeType;

/*---------------------------------------------------------------------------
**
** tp_NvWorkDataType
**
**---------------------------------------------------------------------------
*/
typedef  struct tp_NvWorkDataType
{
	T_ETN_TPCONFIGSTATUS	sEtnTpConfigStatus;
	T_ETN_INTERFACECONFIG	sEtnInterfaceConfig;
	T_ETN_HOSTNAME			sEtnHostName;
	T_ETN_ENCAPINAC			sEtnEncaptime;				// [NSV3 Porting] : Attribute 13
}
tp_NvWorkDataType;

/****************************************************************************
**
** Private Services Prototype
**
*****************************************************************************
*/
UINT16	tp_GetAttrAllClass			( CD_PacketTrrblType *psTrrbl );
UINT16	tp_GetAttrSingleClass		( CD_PacketTrrblType *psTrrbl );
UINT16	tp_GetAttrSingleInstance	( CD_PacketTrrblType *psTrrbl );
UINT16	tp_SetAttrSingleInstance	( CD_PacketTrrblType *psTrrbl );
void	tp_ProcessRequest			( CD_PacketTrrblType *psTrrbl );
void	tp_ProcessParamClear		( EN_ClearTrrblType *psTrrbl );
#ifdef	EN_USE_EV_SERVICE
void	tp_ProcessEvWriteResponse	( EV_ResTrrblType *psTrrbl );
void	tp_ProcessEvClearResponse	( EV_ResTrrblType *psTrrbl );
#endif

#endif	/* TP_OBJ_H */

