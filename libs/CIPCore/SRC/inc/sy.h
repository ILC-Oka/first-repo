/****************************************************************************
**
** File Name
** ---------
**
** SY.H
**
*****************************************************************************
**
** Description
** -----------
**
** Assembly Object Messaging Component Public Interfaces
**
** This source file contains the public data types and global variables
** for the Assembly Object component.
**
*****************************************************************************
*/
/****************************************************************************
**
** (C)	Copyright OMRON Corporation 1999 : All Rights Reserved
**
*****************************************************************************
*/
#ifndef SY_H
#define SY_H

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
#define SY_CLASS_NUMBER 					0x04
#define SY_REVISION 						2

/*---------------------------------------------------------------------------
**
** Class and instance attribute numbers
**
**---------------------------------------------------------------------------
*/
#define SY_CA_REVISION						0x01
#define SY_CA_MAX_INSTANCE					0x02
#define SY_CA_NUM_INSTANCE					0x03

#define SY_IA_NUM_MEM_LIST					0x01
#define SY_IA_MEM_LIST						0x02
#define SY_IA_DATA							0x03

/*---------------------------------------------------------------------------
**
** Special instance numbers.
**
**---------------------------------------------------------------------------
*/
#define SY_HEARTBEAT_INSTANCE				1
#define SY_USER_INSTANCE_START_0			0x64
#define SY_USER_INSTANCE_START_1			0x300
#define SY_USER_INSTANCE_SIZE_0 			100
#define SY_USER_INSTANCE_SIZE_1 			512

/*---------------------------------------------------------------------------
**
** Class specific service codes.
**
**---------------------------------------------------------------------------
*/
#define SY_SC_CREATE_INSTANCE				0x32
#define SY_SC_SEND_TRIGGER					0x33
#define SY_SC_GET_CLASS_ALL					0x34
#define SY_SC_SAVE_INSTANCE					0x35
#define SY_SC_GET_ATTR_FRAGMENT_SERVICE 	0x3a
#define SY_SC_SET_ATTR_FRAGMENT_SERVICE 	0x3b

/*---------------------------------------------------------------------------
**
** Quantity of Vendor Specific Assemblies.
**
**---------------------------------------------------------------------------
*/
#define SY_QUANTITY_INSTANCE	( 100 + 512 )		/* Instance No.100Å`199ÅA768Å`1280 */


/****************************************************************************
**
** Public object interface - Structures
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
**
** SY_CloseTrrblType
**
**---------------------------------------------------------------------------
*/
typedef struct SY_CloseTrrblType
{
	GS_TRRBL_HEADER;				/* the standard tribble header		   */

	UINT32	lTid;
	void	*xUserHandle;
}
SY_CloseTrrblType;

/****************************************************************************
**
** Globals
**
*****************************************************************************
*/
extern	GS_MsgQueueType SY_xQid;
extern	BOOL8			SY_fTxRun;

/****************************************************************************
**
** Services
**
*****************************************************************************
*/
#ifdef	BF_USE_SERVICE
EXTFUNC StatusType	SY_RxGetBf			( UINT32 lTid, UINT16 **piRxData );
EXTFUNC StatusType	SY_TxGetBf			( UINT32 lTid, UINT16 **piTxData );
EXTFUNC StatusType	SY_RxReleaseBf		( UINT32 lTid );
EXTFUNC StatusType	SY_TxReleaseBf		( UINT32 lTid );
#endif
EXTFUNC BOOL8		SY_TxTransportFree	( UINT16 iConnPointProducer, UINT16 iTxTransportId );
EXTFUNC StatusType	SY_RegInsService	( NA_C1RegInsType *pNaC1RegIns );
EXTFUNC StatusType	SY_RegErrorCode 	( NA_C1RegErrorCodeType *pNaC1RegErrorCode );
EXTFUNC void 		SY_CheckRegistMode	( BOOL8 *fCheckMode );
EXTFUNC TASKRETURN	SY_ObjectTask		( TASKPARAM );
EXTFUNC void		SY_Init 			( AB_ParamType nParam );

#define SY_RunIdleSet( fTxRun ) 		( SY_fTxRun = ( fTxRun ) )

#endif

