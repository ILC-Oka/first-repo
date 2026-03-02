/****************************************************************************
**
** File Name
** ---------
**
** ID.H
**
*****************************************************************************
**
** Description
** -----------
**
** This module contains the public interfaces for the Identity Object.
**
*****************************************************************************
*/
/****************************************************************************
**
** (C)	Copyright OMRON Corporation 1999 : All Rights Reserved
**
*****************************************************************************
*/
#ifndef ID_H
#define ID_H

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
#define ID_CLASS_NUMBER 					0x01
#define ID_REVISION 						1
#define ID_CLASSNAME_LENGTH					8

/*---------------------------------------------------------------------------
**
** Class and instance attribute numbers
**
**---------------------------------------------------------------------------
*/
#define ID_CA_REVISION						0x01
#define ID_CA_MAX_INSTANCE					0x02

#define ID_IA_VENDOR_ID						1
#define ID_IA_DEVICE_TYPE					2
#define ID_IA_PRODUCT_CODE					3
#define ID_IA_REVISION						4
#define ID_IA_STATUS						5
#define ID_IA_SERIAL_NUMBER					6
#define ID_IA_PRODUCT_NAME					7
#define ID_IA_SEMAPHORE						14

#define ID_PRODUCT_NAME_MAX					32

/*---------------------------------------------------------------------------
**
** Class specific service codes.
**
**---------------------------------------------------------------------------
*/
#define ID_SC_GET_REVISION					0x32

#define ID_INDEX_REVISION_COUNT				5

/*---------------------------------------------------------------------------
**
** General status bits.
**
**---------------------------------------------------------------------------
*/
#define ID_STATUS_OWNED_MASK				0x0001
#define ID_STATUS_OWNED 					0x0001
#define ID_STATUS_UNOWNED					0x0000

/*---------------------------------------------------------------------------
**
** Device status bits.
**
**---------------------------------------------------------------------------
*/
#define ID_STATUS_STATE_MASK				0x00F0
#define ID_STATUS_SELF_TESTING				0x0000
#define ID_STATUS_NVS_UPDATE				0x0010
#define ID_STATUS_COMM_FAULT				0x0020
#define ID_STATUS_AWAIT_CONN				0x0030
#define ID_STATUS_NVS_BAD_CONFIG			0x0040
#define ID_STATUS_MAJOR_FAULT				0x0050
#define ID_STATUS_CONNECTED 				0x0060
#define ID_STATUS_IDLE						0x0070
#define ID_STATUS_IP_ADDRESS				0x0080
#define ID_STATUS_IP_ADDRESS_CONFLICT		0x0090

/*---------------------------------------------------------------------------
**
** Fault bits.
**
**---------------------------------------------------------------------------
*/
#define ID_STATUS_FAULT_MASK				0x0F00
#define ID_STATUS_MINOR_RECOVERABLE_FAULT	0x0100
#define ID_STATUS_MINOR_UNRECOVERABLE_FAULT 0x0200
#define ID_STATUS_MAJOR_RECOVERABLE_FAULT	0x0400
#define ID_STATUS_MAJOR_UNRECOVERABLE_FAULT	0x0800

/*---------------------------------------------------------------------------
**
** Device state.
**
**---------------------------------------------------------------------------
*/
#define ID_STATE_NONEXISTENT				0
#define ID_STATE_DEVICE_SELFTEST			1
#define ID_STATE_STANDBY					2
#define ID_STATE_OPERATIONAL				3
#define ID_STATE_MAJOR_RECOVER_FAULT		4
#define ID_STATE_MAJOR_UNRECOVER_FAULT		5
#define ID_STATE_DEFAULT					255

/****************************************************************************
**
** Typedefs
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
**
** Class attribute structure.
**
**---------------------------------------------------------------------------
*/
typedef struct ID_LeClassAttributeType
{
   LeUINT16  iLeRevision;
   LeUINT16  iLeMaxInstance;
   LeUINT16  iLeNumberOfInstances;
   LeUINT16  iLeOptionalAttributeList;
}
ID_LeClassAttributeType;

/*---------------------------------------------------------------------------
**
** Instance attribute structure.
** achProductName is a place holder for the variable length string array.
** The start of this structure should be word aligned in the combuf to
** keep CPUs with brain dead bus units from bus faulting when accessing
** words on odd addresses. The product name and size are not included in
** the structure to keep it word size for the benefit of the aforementioned
** braindeadbusunit processors.
**
**---------------------------------------------------------------------------
*/
typedef struct ID_LeInstanceAttributeType
{
   LeUINT16 iLeVendor;
   LeUINT16 iLeProductType;
   LeUINT16 iLeProductCode;
   UINT8	bMajorRevision;
   UINT8	bMinorRevision;
   LeUINT16	iLeStatus;
   UINT8	lLeSerialNumber[ 4 ];
/* UINT8	bProductNameLength; */
/* UINT8	achProductName[]; */
}
ID_LeInstanceAttributeType;

/*---------------------------------------------------------------------------
**
** ID_InternalAttrType
**
**---------------------------------------------------------------------------
*/
typedef struct ID_InternalAttrType
{
	UINT16	iVendor;
   	UINT16	iProductType;
   	UINT16	iProductCode;
   	UINT8	bMajorRevision;
   	UINT8	bMinorRevision;
	UINT16	iReserved1;
   	UINT8	lSerialNumber[ 4 ];
   	UINT8  	bProductNameLength;
   	UINT8  	abProductName[ ID_PRODUCT_NAME_MAX ];
	UINT8	bReserved2;
}
ID_InternalAttrType;

/****************************************************************************
**
** Globals
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
**
** Message queue for issuing requests to the identity object.
**
**---------------------------------------------------------------------------
*/
extern GS_MsgQueueType ID_xQid;

/*---------------------------------------------------------------------------
**
** ID_CurrentSts
**
**---------------------------------------------------------------------------
*/
extern	ID_InternalAttrType	ID_CurrentSts;

/****************************************************************************
**
** Services
**
*****************************************************************************
*/
#ifdef	ID_USE_GET_IDENTITY
EXTFUNC UINT16		ID_GetIdentity			( UINT8 *pbSet );
#endif
EXTFUNC UINT8		ID_GetProductName		( UINT8 *pbName, UINT16 *piNameSize );
EXTFUNC UINT8		ID_GetIdentityInternal	( NA_DiGetIdentityType *pNaDiGetIdentity );
EXTFUNC BOOL8		ID_CheckResetState		( void );
EXTFUNC void 		ID_Init					( AB_ParamType nParam );
EXTFUNC TASKRETURN	ID_ObjectTask			( TASKPARAM );

#endif

