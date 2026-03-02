/****************************************************************************
**
** File Name
** ---------
**
** EL_OBJ.H
**
*****************************************************************************
**
** Description
** -----------
**
** This module contains the private interfaces for the Ethernet link Object.
**
*****************************************************************************
*/
/****************************************************************************
**
** (C)	Copyright OMRON Corporation 1999 : All Rights Reserved
**
*****************************************************************************
*/
#ifndef EL_OBJ_H
#define EL_OBJ_H

/****************************************************************************
**
** Typedefs
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
**
** EL_ReqSaveType
**
**---------------------------------------------------------------------------
*/
typedef	struct	EL_ReqSaveType
{
	CD_PacketTrrblType	*psTrrbl;
   	UINT8		   		bService;
}
EL_ReqSaveType;

/*---------------------------------------------------------------------------
**
** Union of pointers to all tribble types used by the identity object.
** Helps to eliminate those unsightly type casts.
**
**---------------------------------------------------------------------------
*/
typedef union el_upsTrrblType
{
   	GS_TrrblType			 	*Generic;
   	MR_RegistrationTrrblType	*Register;
   	CD_PacketTrrblType		 	*Packet;
#ifdef EN_USE_EV_SERVICE
	EV_ResTrrblType				*EvRes;
#endif
	EN_ClearTrrblType			*ParamClear;
}
el_upsTrrblType;

/*---------------------------------------------------------------------------
**
** el_DataType
**
**---------------------------------------------------------------------------
*/
typedef  struct  el_DataType
{
	T_ETN_ETHERCONFIG	sEtnEtherConfig;
	T_ETN_IFCOUNTER		sEtnIfCounter;
	T_ETN_MEDIACOUNTER	sEtnMediaCounter;
	T_ETN_ETHIFCONTROL	sEtnEthIfControl;
#ifdef EN_USE_EV_SERVICE
	EL_ReqSaveType		xEvReqSave;
	EN_ClearTrrblType	*pSaveParamClear;
#endif
}
el_DataType;

/*---------------------------------------------------------------------------
**
** Class attribute structure.
**
**---------------------------------------------------------------------------
*/
typedef struct el_LeClassAttributeType
{
   LeUINT16  iLeRevision;
   LeUINT16  iLeMaxInstance;
}
el_LeClassAttributeType;

/*---------------------------------------------------------------------------
**
** el_LeInsIfContAttributeType
**
**---------------------------------------------------------------------------
*/
typedef struct el_LeInsIfContAttributeType
{
   LeUINT16  iLeControlBits;
   LeUINT16  iLeSpeed;
}
el_LeInsIfContAttributeType;

/*---------------------------------------------------------------------------
**
** el_NvWorkDataType
**
**---------------------------------------------------------------------------
*/
typedef  struct el_NvWorkDataType
{
	T_ETN_ETHIFCONTROL	sEtnEthIfControl;
}
el_NvWorkDataType;

/****************************************************************************
**
** Private Services Prototype
**
*****************************************************************************
*/
//[NSV3_Porting] : structure for attribute 11
#pragma pack(1)
typedef struct
{
	UINT16 speed;              /* Interface Speed  */
	unsigned char dup_mode;   /*  Interface Duplex Mode */
}PAIR;

typedef union
{
	unsigned int	DWORD;
	struct
	{
		unsigned short		reset		 :1;   /* Manual setting Requires Reset   */
		unsigned short		autoNegotiate:1;   /* Auto-Negotiate   */
		unsigned short 		mdix		 :1;   /* Auto-Mdix   */
		unsigned short		speed		 :1;   /* Manual Speed/Duplex   */
		unsigned long 		reserve		 :28;  /* Reserved   */
	} BIT;
} T_ETN_ETHIFCAPABIT;

typedef struct T_ETN_ETHIFCAPA
{
	T_ETN_ETHIFCAPABIT capability;  /* capability Bits   */
	struct
	{
		unsigned char count;  /* Speed/Duplex array Count   */
		PAIR speed_duplex[1]; /* Speed/Duplex Pair   */
	}ETH_CAPA_OPTIONS;
}T_ETN_ETHIFCAPA;


UINT16	el_GetAttrAllClass			( CD_PacketTrrblType *psTrrbl );
UINT16	el_GetAttrSingleClass		( CD_PacketTrrblType *psTrrbl );
UINT16	el_GetAttrSingleInstance	( CD_PacketTrrblType *psTrrbl );
UINT16	el_SetAttrSingleInstance	( CD_PacketTrrblType *psTrrbl );
void	el_ProcessRequest			( CD_PacketTrrblType *psTrrbl );
void	el_ProcessParamClear		( EN_ClearTrrblType *psTrrbl );

#ifdef EN_USE_EV_SERVICE
void	el_ProcessEvWriteResponse	( EV_ResTrrblType *psTrrbl );
void	el_ProcessEvClearResponse	( EV_ResTrrblType *psTrrbl );
#endif

#endif

