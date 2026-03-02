/****************************************************************************
**
** File Name
** ---------
**
** TP.H
**
*****************************************************************************
**
** Description
** -----------
**
** This module contains the public interfaces for the TCP/IP interface object.
**
*****************************************************************************
*/
/****************************************************************************
**
** (C)	Copyright OMRON Corporation 1999 : All Rights Reserved
**
*****************************************************************************
*/
#ifndef TP_H
#define TP_H

/****************************************************************************
**
** Constants
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
**
** Class, revision numbers and ClassName
**
**---------------------------------------------------------------------------
*/
#define TP_CLASS_NUMBER 		0xf5
//[NSV3 Porting] : Revision change after implementing attribute 13
//#define TP_REVISION 			1
#define TP_REVISION 			0x04		
#define TP_CLASSNAME_LENGTH		16

/*---------------------------------------------------------------------------
**
** Class and instance attribute numbers
**
**---------------------------------------------------------------------------
*/
#define TP_CA_REVISION			0x01
#define TP_CA_MAX_INSTANCE		0x02

#define	TP_IA_STATUS			0x01
#define	TP_IA_CONF_CAPA			0x02
#define	TP_IA_CONF_CTRL			0x03
#define	TP_IA_PHY_LNK_OBJ		0x04
#define	TP_IA_IF_CONF			0x05
#define	TP_IA_HOST_NAME			0x06
#define TP_IA_ENCAP_INACT_TIME	0x0D		//[ NSV3 Porting ] : Attribute 13

/* Physical link Object Path Size(Byte) */
#define	TP_PHY_LNK_OBJ_PATH_SIZE	4

/****************************************************************************
**
** Typedefs
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
**
** TP_ReqSaveType
**
**---------------------------------------------------------------------------
*/
typedef	struct	TP_ReqSaveType
{
	CD_PacketTrrblType	*psTrrbl;
   	UINT8		   		bService;
}
TP_ReqSaveType;

/*---------------------------------------------------------------------------
**
** TP_DataType
**
**---------------------------------------------------------------------------
*/
typedef  struct TP_DataType
{
	T_ETN_TPCONFIGSTATUS	sEtnTpConfigStatus;
	T_ETN_INTERFACECONFIG	sEtnInterfaceConfig;
	T_ETN_HOSTNAME			sEtnHostName;
	T_ETN_ENCAPINAC			sEtnEncaptime;					//[ NSV3 Porting] : Attribute 13
#ifdef	EN_USE_EV_SERVICE
	TP_ReqSaveType			xEvReqSave;
	EN_ClearTrrblType		*pSaveParamClear;
#endif
}
TP_DataType;

/****************************************************************************
**
** Globals
**
*****************************************************************************
*/
extern GS_MsgQueueType	TP_xQid;
extern TP_DataType		Tp_s;

/****************************************************************************
**
** Services
**
*****************************************************************************
*/
#define TP_GetIpAddress( )		( Tp_s.sEtnInterfaceConfig.lIpAddr )
#define TP_GetSubnetMask( )		( Tp_s.sEtnInterfaceConfig.lSubnetMask )
#define TP_GetHostNameSize( )	( Tp_s.sEtnHostName.iHostNameLength )
#define TP_GetHostName( )		( &Tp_s.sEtnHostName.abHostName[0] )

void		TP_InitConfig	( void );
TASKRETURN	TP_ObjectTask	( TASKPARAM );
void		TP_Init			( AB_ParamType nParam );

#endif

