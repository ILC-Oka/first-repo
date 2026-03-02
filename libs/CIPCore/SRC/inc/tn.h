/****************************************************************************
**
** File Name
** ---------
**
** TN.H
**
*****************************************************************************
**
** Description
** -----------
**
** Tag name server task public definitions.
**
*****************************************************************************
*/
/****************************************************************************
**
** (C)  Copyright OMRON Corporation 1999 : All Rights Reserved
**
*****************************************************************************
*/
#ifndef TN_H
#define TN_H

/****************************************************************************
**
** Constants
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
**
** Class and revision numbers
**
**---------------------------------------------------------------------------
*/
#define TN_CLASS_NUMBER				0x6A
#define TN_REVISION         		2

/*---------------------------------------------------------------------------
**
** Class and instance attribute numbers
**
**---------------------------------------------------------------------------
*/
#define TN_CA_REVISION      		0x01
#define TN_CA_MAX_INSTANCE  		0x02
#define TN_CA_NUM_INSTANCE			0x03
#define TN_CA_AVAILABLE_INSTANCE	100
#define TN_CA_PARAM_ID				101

#define TN_IA_CLASS_ID      		100
#define TN_IA_INSTANCE_ID	  		101
#define TN_IA_CHARACTER_CODE		102
#define TN_IA_NAME					103

/*---------------------------------------------------------------------------
**
** Class specific service codes.
**
**---------------------------------------------------------------------------
*/
#define TN_SC_NONBLOCKING_SAVE		0x38
#define TN_SC_ABORT					0x39
#define TN_SC_QUERY					0x4B
#define TN_SC_QUERY_EX				0x4C
#define TN_SC_GET_INSTANCE_LIST		0x54
#define TN_SC_CREATE_LIST			0x56
#define TN_SC_SET_ID_NUMBER			0x58
#define TN_SC_CHANGE_START          0x59
#define TN_SC_CHANGE_COMPLETE       0x5A
#define TN_SC_KICK_TIMER			0x5B
#define TN_SC_ADD_START		        0x5C
#define TN_SC_ADD_COMPLETE	        0x5D

/****************************************************************************
**
** Typedefs
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
**
** TN_HandleRelTrrblType
**
**---------------------------------------------------------------------------
*/
typedef struct TN_HandleRelTrrblType
{
   	GS_TRRBL_HEADER;

   	void    *xUserHandle;
	UINT16	iHandle;
}
TN_HandleRelTrrblType;

/****************************************************************************
**
** Globals
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
**
** TN_xQid
**
**---------------------------------------------------------------------------
*/
extern	GS_MsgQueueType	TN_xQid;

/****************************************************************************
**
** Services
**
*****************************************************************************
*/
EXTFUNC UINT8		TN_IoiGetByName		( UINT16 iSize, UINT8 *pString, UINT16 *piClass, UINT16 *piInstance, UINT16 *piTnInstance );
#ifdef	TN_USE_QUERY
EXTFUNC UINT8		TN_NameGetByTnIns	( UINT8 *pString, UINT16 *piSize, UINT16 *piClass, UINT16 *piInstance, UINT16 iTnInstance );
#endif
EXTFUNC TASKRETURN	TN_ObjectTask		( TASKPARAM );
EXTFUNC void		TN_Init				( AB_ParamType nParam );

#endif

