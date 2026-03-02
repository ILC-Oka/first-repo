/****************************************************************************
**
** File Name
** ---------
**
** PT.H
**
*****************************************************************************
**
** Description
** -----------
**
** This module contains the public interfaces for the Port Object.
**
*****************************************************************************
*/
/****************************************************************************
**
** (C)  Copyright OMRON Corporation 2001 : All Rights Reserved
**
*****************************************************************************
*/
#ifndef PT_H
#define PT_H

/****************************************************************************
**
** Constants
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
**
** Class and revision numbers.
**
**---------------------------------------------------------------------------
*/
#define PT_CLASS_NUMBER					0xF4
//===========================================================================
//[NSV3 Porting] : change in revision number
//===========================================================================
//#define PT_REVISION                 	1
#define PT_REVISION                 	2
#define PT_CLASSNAME_LENGTH				4

/*---------------------------------------------------------------------------
**
** Class, revision numbers and ClassName
**
**---------------------------------------------------------------------------
*/
#define PT_CA_REVISION					1
#define PT_CA_MAX_INSTANCE          	2
#define PT_CA_NUM_INSTANCE          	3
#define PT_CA_ENTRY_PORT	          	8
#define PT_CA_ALL_PORTS		          	9

#define PT_IA_PORT_TYPE					1
#define PT_IA_PORT_NUM					2
#define PT_IA_PORT_OBJECT				3
#define PT_IA_PORT_NAME					4
#define PT_IA_PORT_TYPE_NAME			5
#define PT_IA_PORT_DESCRIPTION			6
#define PT_IA_NODE_ADDRESS				7
#define PT_IA_PORT_NODE_RANGE			8
#define PT_IA_NODE_PORT_KEY				9
#define PT_IA_PORT_ROUT                 10

/****************************************************************************
**
** Network object interface - Packets
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
**
** PT_LeAllPortsAttributeType
**
**---------------------------------------------------------------------------
*/
typedef struct PT_LeAllPortsAttributeType
{
   	UINT16  iLePortType;
   	UINT16  iLePortNum;
}
PT_LeAllPortsAttributeType;

/*---------------------------------------------------------------------------
**
** PT_LeInstanceAttributeType
**
**---------------------------------------------------------------------------
*/
typedef struct PT_LeInstanceAttributeType
{
   	UINT16  iLePortType;
   	UINT16  iLePortNum;
	UINT16	iLePathSize;
	UINT8	iPath[ CD_PORT_OBJ_PATH_SIZE ];
}
PT_LeInstanceAttributeType;

/*---------------------------------------------------------------------------
**
** PT_PortDefType
**
**---------------------------------------------------------------------------
*/
typedef struct PT_PortDefType
{
   	UINT16  iPortType;
   	UINT16  iPortNum;
	UINT8	bNameSize;
	UINT8	*pbName;
	UINT8	iPath[ CD_PORT_OBJ_PATH_SIZE ];
	UINT32  port_rout;
}
PT_PortDefType;

/****************************************************************************
**
** Globals
**
*****************************************************************************
*/
extern GS_MsgQueueType	PT_xQid;
extern PT_PortDefType	PtPortDef[ CD_LAST_PORT ];

/****************************************************************************
**
** Services
**
*****************************************************************************
*/
EXTFUNC TASKRETURN	PT_ObjectTask	( TASKPARAM );
EXTFUNC void		PT_Init			( AB_ParamType nParam );

#endif

