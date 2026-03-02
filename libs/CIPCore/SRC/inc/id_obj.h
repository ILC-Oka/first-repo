/****************************************************************************
**
** File Name
** ---------
**
** ID_OBJ.H
**
*****************************************************************************
**
** Description
** -----------
**
** This module contains the private interfaces for the Identity Object.
**
*****************************************************************************
*/
/****************************************************************************
**
** (C)	Copyright OMRON Corporation 1999 : All Rights Reserved
**
*****************************************************************************
*/
#ifndef ID_OBJ_H
#define ID_OBJ_H

/****************************************************************************
**
** Constants
**
*****************************************************************************
*/
#define ID_ORIGINAL_INS_NUM		0x28

#ifdef UM_USE_DIAGNOSTIC
#define UM_DIAGNOSTIC_INS_NUM	0x30
#endif
#ifdef PC_USE_DIAGNOSTIC
#define PC_DIAGNOSTIC_INS_NUM	0x31
#endif
#ifdef SM_USE_DIAGNOSTIC
#define SM_DIAGNOSTIC_INS_NUM	0x32
#endif

#ifdef ID_USE_SEMAPHORE
#define ID_SEMAPHORE_MIN_TIME	100L
#define ID_SEMAPHORE_MAX_TIME	32767L
#define ID_SEMAPHORE_DEF_TIME	( ID_SEMAPHORE_MAX_TIME )
#endif

/*---------------------------------------------------------------------------
**
** Bit message bit assignments.
**
**---------------------------------------------------------------------------
*/
#ifdef ID_USE_SEMAPHORE
#define ID_SEMAPHORE_BIT   				0x0001
#endif

#define	ID_ATTR_STATUS_BIT_CONFIGURED			0x0004
#define ID_ATTR_STATUS_BIT_NO_IO_CONNECTION		0x0030

/****************************************************************************
**
** Typedefs
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
**
** id_StateType
**
**---------------------------------------------------------------------------
*/
typedef enum  id_StateType
{
	ID_INITIAL,
	ID_SETUP_PARAM,
	ID_RUN,
	ID_RESET
}
id_StateType;

/*---------------------------------------------------------------------------
**
** Union of pointers to all tribble types used by the identity object.
** Helps to eliminate those unsightly type casts.
**
**---------------------------------------------------------------------------
*/
typedef union id_upsTrrblType
{
   	GS_TrrblType			 	*Generic;
   	GS_BitMsgTrrblType			*BitMsg;
   	CD_PacketTrrblType		 	*Packet;
   	MR_RegistrationTrrblType	*Register;
	NV_ReqTrrblType				*NvMsg;
}
id_upsTrrblType;

typedef  struct  id_ReqSaveType
{
	CD_PacketTrrblType	*psTrrbl;
	CB_ComBufType  		*pComBuf;
   	UINT8		   		bService;
}
id_ReqSaveType;

/*---------------------------------------------------------------------------
**
** id_SemaphoreType
**
**---------------------------------------------------------------------------
*/
#ifdef ID_USE_SEMAPHORE
typedef  struct  id_ClientKeyType
{
	UINT16	iLeVendorNumber;
	UINT8	lLeClientNumber[ 4 ];
}
id_ClientKeyType;

typedef  struct  id_SemaphoreType
{
	id_ClientKeyType	sClientKey;
	UINT16				iTime;
}
id_SemaphoreType;
#endif

/****************************************************************************
**
** Services
**
*****************************************************************************
*/
void	id_ProcessNvRet					( NV_ReqTrrblType * );
UINT16	id_ProcessClassGetAttrAll		( CD_PacketTrrblType *pTrrbl );
UINT16	id_ProcessClassGetAttrSingle	( CD_PacketTrrblType *pTrrbl );
void	id_ProcessClassRequest			( CD_PacketTrrblType *pTrrbl );
UINT16	id_ProcessClassGetRevision		( CD_PacketTrrblType *pTrrbl );
#ifdef ID_USE_SEMAPHORE
void	id_SemaphoreGetAttr				( CB_ComBufType *pComBuf );
#endif
UINT16	id_ProcessInstanceGetAttrAll	( CD_PacketTrrblType *pTrrbl );
UINT16	id_ProcessInstanceGetAttrSingle	( CD_PacketTrrblType *pTrrbl );
UINT16	id_ProcessInstanceSetAttrSingle	( CD_PacketTrrblType *pTrrbl );
BOOL8	id_ProcessInstanceRequest		( CD_PacketTrrblType *pTrrbl );
#ifdef ID_USE_SET_SERVICE
void	id_OriginalInstanceRequest		( CD_PacketTrrblType *pTrrbl );
#endif
#ifdef UM_USE_DIAGNOSTIC
void	id_UmDiagnosticRequest			( CD_PacketTrrblType *pTrrbl );
#endif
#ifdef PC_USE_DIAGNOSTIC
void	id_PcDiagnosticRequest			( CD_PacketTrrblType *pTrrbl );
#endif
#ifdef SM_USE_DIAGNOSTIC
void	id_SmDiagnosticRequest			( CD_PacketTrrblType *pTrrbl );
#endif
#ifdef ID_USE_SEMAPHORE
void	id_SemaphoreTimeOut				( void );
#endif
void	id_InitComplete					( void );
void	id_NVDefaultParamSet			( void );

#endif

