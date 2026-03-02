/****************************************************************************
**
** File Name
** ---------
**
** MR.H
**
*****************************************************************************
**
** Description
** -----------
**
** This source file contains the public interface definitions for the
** Message Router.
**
*****************************************************************************
*/
/****************************************************************************
**
** (C)	Copyright OMRON Corporation 1999 : All Rights Reserved
**
*****************************************************************************
*/

#include <cd.h> 		/* Communications Device public interfaces		   */

#ifndef MR_H
#define MR_H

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
#define MR_CLASS_NUMBER 		 	0x02
#define MR_REVISION 				1
#define MR_CLASSNAME_LENGTH			14

/*---------------------------------------------------------------------------
**
** Class specific service codes.
**
**---------------------------------------------------------------------------
*/
#define MR_SC_COMPLEX_SERVICE		0x32

/*---------------------------------------------------------------------------
**
** Max size of the message routing table.
**
**---------------------------------------------------------------------------
*/
/* --------------- CIPCore.ini-file Setting ----------------------- */
/*
#define MR_MAX_OBJECTS				( MR_USER_OBJECTS + MR_CORE_OBJECTS )
*/
/* --------------- CIPCore.ini-file Setting End ------------------- */

/****************************************************************************
**
** Globals
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
**
** Message router object task requeste queue ID.
**
**---------------------------------------------------------------------------
*/
extern GS_MsgQueueType	MR_xQid;

/****************************************************************************
**
** Data Types
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
**
** MR_pFuncRoutingType
**
**---------------------------------------------------------------------------
*/
typedef void	(*MR_pFuncRoutingType)	( void *, GS_TrrblType * );

/*---------------------------------------------------------------------------
**
** MR_RegistrationTrrblType
**
**---------------------------------------------------------------------------
*/
typedef struct MR_RegistrationTrrblType
{
   	GS_TRRBL_HEADER;		  		  	/* The standard tribble header		   */
	void				*xUserHandle;	/* Handle for use by task		 	   */
   	UINT16				iClass; 	   	/* the class to register			   */
	MR_pFuncRoutingType	pFunc;
   	void				*pParam;
	UINT16				iMessageSize;	/* the message size to register 	   */
	UINT16				iClassNameLength;
	const UINT8			*pClassName;
}
MR_RegistrationTrrblType;

/****************************************************************************
**
** Public Services
**
*****************************************************************************
*/
EXTFUNC void		*MR_GetMsgQueueByClass	( UINT16 iClass, MR_pFuncRoutingType *ppFunc );
EXTFUNC void		*MR_GetMsgQueueByCombuf	( CD_PacketTrrblType *pTrrbl, MR_pFuncRoutingType *ppFunc );
EXTFUNC TASKRETURN	MR_ObjectTask			( TASKPARAM );
EXTFUNC void 		MR_Init					( AB_ParamType nParam );
EXTFUNC  StatusType MR_GetCIPObjectClassIDService( NA_ClassInfoParamType* psNA_ClassInfoParam );

#endif

