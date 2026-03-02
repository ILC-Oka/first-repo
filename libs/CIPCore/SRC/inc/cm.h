/****************************************************************************
**
** File Name
** ---------
**
** CM.H
**
*****************************************************************************
**
** Description
** -----------
**
** Public interface definitions for the Connection Manager.
**
*****************************************************************************
*/
/****************************************************************************
**
** (C)	Copyright OMRON Corporation 1999 : All Rights Reserved
**
*****************************************************************************
*/
#include <cb.h> 		/* ComBuf support								   */
#include <ci.h> 		/* General ControlNet definitions				   */
#include <cd.h> 		/* Communications Device public interfaces		   */

#ifndef CM_H
#define CM_H

/****************************************************************************
**
** Constants
**
*****************************************************************************
*/
//==========================================================================
// NSV3 porting : FWD Close Privilege Voilation
//==========================================================================

#define CM_ERC_PRIV_VOIL 				0X0F

/*---------------------------------------------------------------------------
**
** Class, revision numbers and ClassName
**
**---------------------------------------------------------------------------
*/
#define CM_CLASS_NUMBER 			0x06
#define CM_REVISION 				1
#define CM_CLASSNAME_LENGTH			18

/*---------------------------------------------------------------------------
**
** Connection Manager specific service codes
**
**---------------------------------------------------------------------------
*/
#define CM_SC_FWD_CLOSE 			0x4E
#define CM_SC_UNCONNECTED_SEND		0x52
#define CM_SC_FWD_OPEN				0x54
#define CM_SC_C1_TARGET_CLOSE		0x33
#define CM_SC_C1_TARGET_OPEN		0x34
#ifdef CM_USE_LARGE_FOPEN
#define CM_SC_LARGE_FWD_OPEN		0x5B
#endif

/*---------------------------------------------------------------------------
**
** General processing state.
**
**---------------------------------------------------------------------------
*/
#define CM_PS_OPENING			0x0001
#define CM_PS_OPEN				0x0002
#define CM_PS_CLOSING			0x0004
#define CM_PS_CLOSE 			0x0008

#define CM_PS_ORIGINATOR		0x0010

/*---------------------------------------------------------------------------
**
** Extended Response Codes
**
**---------------------------------------------------------------------------
*/
#define CM_ERC_ALREADY_USED 		0x0100 /* Connection already in use 	*/
#define CM_ERC_BAD_TRANSPORT		0x0103 /* Transport type not supported	*/
#define CM_ERC_OWNER_CONFLICT		0x0106 /* More than one guy configuring */
#define CM_ERC_BAD_CONNECTION		0x0107 /* Trying to close inactive conn */
#define CM_ERC_BAD_CONN_TYPE		0x0108 /* Unsupported connection type	*/
#define CM_ERC_BAD_CONN_SIZE		0x0109 /* Connection size mismatch		*/

#define CM_ERC_CONN_UNCONFIGURED	0x0110 /* Device not configured			*/
#define CM_ERC_BAD_RPI				0x0111 /* Unsupportable RPI 			*/
#define CM_ERC_NO_CM_RESOURCES		0x0113 /* Conn Mgr out of connections	*/
#define CM_ERC_BAD_VENDOR_PRODUCT	0x0114 /* Mismatch in electronic key	*/
#define CM_ERC_BAD_DEVICE_TYPE		0x0115 /* Mismatch in electronic key	*/
#define CM_ERC_BAD_REVISION 		0x0116 /* Mismatch in electronic key	*/
#define CM_ERC_BAD_CONN_POINT		0x0117 /* Nonexistant instance number	*/
#define CM_ERC_BAD_CONFIGURATION	0x0118 /* Bad config instance number	*/
#define CM_ERC_CONN_REQ_FAILS		0x0119 /* No controlling connection opn */
#define CM_ERC_NO_APP_RESOURCES 	0x011A /* App out of connections		*/
#define CM_ERC_RPI_SMALLER		 	0x011B /* Smaller RPI than support RPI 	*/

#define CM_ERC_CONN_TIMED_OUT		0x0203 /* Using a timed out connection	*/
#define CM_ERC_UCSEND_TIMED_OUT 	0x0204 /* Unconnected Send timed out	*/
#define CM_ERC_UCSEND_PARAM_ERR 	0x0205 /* Unconnected Send param error	*/

#define CM_ERC_NO_BUFFER			0x0301 /* No buffer memory available	*/
#define CM_ERC_NO_BANDWIDTH 		0x0302 /* Insufficient bandwidth left	*/
#define CM_ERC_NO_SCREENER			0x0303 /* Out of gen screeners			*/
#define CM_ERC_NOT_CONF_FOR_RT		0x0304 /* Not configured to send RT data*/

#define CM_ERC_BAD_PORT 			0x0311 /* Nonexistant port				*/
#define CM_ERC_BAD_LINK_ADDRESS 	0x0312 /* Invalid link address in path	*/
#define CM_ERC_BAD_SEGMENT			0x0315 /* Invalid segment in path		*/
#define CM_ERC_BAD_CLOSE			0x0316 /* Path & conn not equal in close*/
#define CM_ERC_BAD_NET_SEGMENT		0x0317 /* Net seg not present or bad	*/
#define CM_ERC_BAD_LINK_AD_TO_SELF	0x0318 /* Link address to self invalid	*/
#define CM_ERC_NO_SEC_RESRCE		0x0319 /* Resources in secondary unavail*/
#define CM_ERC_ALREADY_ESTABLISHED	0x031A /* Connection already established*/
#define CM_ERC_MISCELLANEOUS		0x031C /* Connection error by originator*/
#define CM_ERC_NO_CID_RESOURCES 	0x031F /* Out of connection ids			*/

#define CM_ERC_APP_REQ_FAILS		0x0501

/*---------------------------------------------------------------------------
**
** Special transport ID markers.  Some are compared for equality, others
** are limits and are compared for relative value.
**
**---------------------------------------------------------------------------
*/
#define CM_TRAN_ID_UNSTARTED		0xFFFF
#define CM_TRAN_ID_STARTING 		0xFFFC
#define CM_TRAN_ID_STOPPING 		0xFFF0
#define CM_TRAN_ID_POSTPONED		0xFF00
#define CM_TRAN_ID_UNUSED			0x8000
#define CM_TRAN_ID_REAL 			0x7FFF

/*---------------------------------------------------------------------------
**
** Defined in the order they appear in a forward open packet.
**
**---------------------------------------------------------------------------
*/
/*
** Priority/Tick Time masks & values.
** (bPriorityTickTime)
**
** Priority is for traffic related to connection opening (ignored).
** Time tick is for connection opening as well.
** Tick time duration is ( 1 << TICKTIME ) ms.
*/
#define CM_PTT_PRIORITY_MASK		0x10
#define CM_PTT_TICKTIME_MASK		0x0f

#define CM_PTT_HIGH_PRIORITY		0x10

/*
** Timeout multiplier mask.
** (bTimeoutMultiplier)
**
** Timeout multiplier is ( 4 << bTimeoutMultiplier ).
*/
#define CM_TM_MASK					0x07
#define CM_TM_CLASS3CLIENT_DEFAULT	0
#define CM_SEQUENCE_COUNT_SIZE		2

/*
** Connection parameters masks and values.
** (iOTConnParams & iTOConnParams)
*/
#define CM_CP_TYPE_MASK 			0x6000
#define CM_CP_TYPE_NULL 			0x0000
#define CM_CP_TYPE_MULTICAST		0x2000
#define CM_CP_TYPE_POINT			0x4000

#define CM_CP_PRIORITY_MASK 		0x0C00
#define CM_CP_PRIORITY_LOW			0x0000
#define CM_CP_PRIORITY_HIGH 		0x0400
#define CM_CP_PRIORITY_SCHEDULED	0x0800

#define CM_CP_FIXED_VAR_MASK		0x0200
#define CM_CP_VARIABLE_SIZE 		0x0200
#define CM_CP_FIXED_SIZE			0x0000

#define CM_CP_SIZE_MASK 			0x01FF

#ifdef	CM_USE_LARGE_FOPEN
#define CM_CP_LE_TYPE_MASK			0x60000000
#define CM_CP_LE_TYPE_NULL			0x00000000
#define CM_CP_LE_TYPE_MULTICAST 	0x20000000
#define CM_CP_LE_TYPE_POINT 		0x40000000

#define CM_CP_LE_PRIORITY_MASK		0x0C000000
#define CM_CP_LE_PRIORITY_LOW		0x00000000
#define CM_CP_LE_PRIORITY_HIGH		0x04000000
#define CM_CP_LE_PRIORITY_SCHEDULED 0x08000000

#define CM_CP_LE_FIXED_VAR_MASK 	0x02000000
#define CM_CP_LE_VARIABLE_SIZE		0x02000000
#define CM_CP_LE_FIXED_SIZE 		0x00000000

#define CM_CP_LE_SIZE_MASK			0x0000FFFF
#endif

/*
** Transport class & trigger.
** ( bClassTrigger )
*/
#define CM_TCT_CLIENTSERVER_MASK	0x80
#define CM_TCT_CLIENT				0x00
#define CM_TCT_SERVER				0x80

#define CM_TCT_TRIGGER_MASK 		0x70
#define CM_TCT_TRIGGER_CYCLIC		0x00
#define CM_TCT_TRIGGER_CHANGE		0x10
#define CM_TCT_TRIGGER_APP			0x20

#define CM_TCT_CLASS_MASK			0x0F
#define CM_TCT_CLASS_0				0x00
#define CM_TCT_CLASS_1				0x01
#define CM_TCT_CLASS_2				0x02
#define CM_TCT_CLASS_3				0x03
#define CM_TCT_CLASS_4				0x04
#define CM_TCT_CLASS_5				0x05
#define CM_TCT_CLASS_6				0x06

/*
** Run/Idle Notification format
*/
#define CM_RI_32BIT_HEADER	  		0x00
#define CM_RI_ZERO_LENGTH	  		0x02
#define CM_RI_PURE_DATA				0x04
#define CM_RI_HEART_BEAT			0x06

/*
* Connection Timeout Multiplier mask.
*/
#define	CM_TMO_MULTI_MASK			0x07

/*
* unit of allow Inplicit connection
*/
#define	CM_ALLOW_NO_ONE				0x00
#define	CM_ALLOW_ORIGINATOR			0x01
#define	CM_ALLOW_TARGET				0x02
#define	CM_ALLOW_ALL_CONNECTION		0x03
#define	CM_ALLOW_MASK				0x03

#define	CM_FO_MAX_CONNECTION_SIZE	0x01FF
#define	CM_LFO_MAX_CONNECTION_SIZE	0xFFFF

/*---------------------------------------------------------------------------
**
** CM_ForwardStsType
**
**---------------------------------------------------------------------------
*/
typedef enum CM_ForwardStsType
{
	CM_FWD_INIT = 0,
	CM_FWD_SUCCESS,
	CM_FWD_ERR_RESP,
	CM_FWD_INVALID_RESP,
	CM_FWD_REQ_TIMEOUT
}
CM_ForwardStsType;

/*---------------------------------------------------------------------------
**
** CM_CauseCloseType
**
**---------------------------------------------------------------------------
*/
typedef enum CM_CauseCloseType
{
	CM_CLOSE_NOCAUSE = 0,
	CM_CLOSE_FORWARD,
	CM_CLOSE_TIMEOUT,
	CM_CLOSE_APP_FAILURE,
	CM_CLOSE_APP_REQUEST,
	CM_CLOSE_TRANSPORT_FAILURE
}
CM_CauseCloseType;

/****************************************************************************
**
** Typedefs
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
**
** Connection ID (within forward open and other packets) structure.
** Little-endian and native versions.
**
**---------------------------------------------------------------------------
*/
typedef union CM_LeConnIdType
{
	UINT8			aT32[ 4 ];
	struct {
		LeUINT16	iLeConnNumber;	 /* Second and third gen tag bytes	 */
		UINT8		bMacId; 		 /* First gen tag byte				 */
		UINT8		bAbandoned; 	 /* Connection Type Identifier		 */
	} T24;
}
CM_LeConnIdType;

typedef union CM_ConnIdType
{
	UINT32			lT32;
	struct {
		UINT16		iConnNumber;	 /* Second and third gen tag bytes	 */
		UINT8		bMacId; 		 /* First gen tag byte				 */
		UINT8		bAbandoned; 	 /* Connection Type Identifier		 */
	} T24;
}
CM_ConnIdType;

/*---------------------------------------------------------------------------
**
** Forward close packet. (The portion between the IOI and the path).
**
**---------------------------------------------------------------------------
*/
typedef struct CM_LeFwdCloseType
{
	UINT8		bOpenPriorityTickTime;
	UINT8		bOpenTimeoutTicks;

	LeUINT16	iLeOConnectionSn;
	LeUINT16	iLeOVendorId;
	UINT8		lLeODeviceSn[ 4 ];

	UINT8		bClosePathSize;
	UINT8		bReserved;
/* Close Pash... */
}
CM_LeFwdCloseType;

/*---------------------------------------------------------------------------
**
** Forward open reply error packet
** Forward close reply and reply error packet.
** (the portion between the reply header and the reply data).
**
**---------------------------------------------------------------------------
*/
typedef struct CM_LeFwdCloseReplyType
{
	LeUINT16	iLeOConnectionSn;
	LeUINT16	iLeOVendorId;
	UINT8		lLeODeviceSn[ 4 ];
}
CM_LeFwdCloseReplyType;

#define CM_LeFwdOpenErrorReplyType CM_LeFwdCloseReplyType

/*---------------------------------------------------------------------------
**
** Forward open packet (the portion up to the connection path).
**
**---------------------------------------------------------------------------
*/
typedef struct CM_LeFwdOpenType
{
	UINT8			bOpenPriorityTickTime;
	UINT8			bOpenTimeoutTicks;

	CM_LeConnIdType sLeOTConnId;
	CM_LeConnIdType sLeTOConnId;

	LeUINT16		iLeOConnectionSn;
	LeUINT16		iLeOVendorId;
	UINT8			lLeODeviceSn[ 4 ];

	UINT8			bTimeoutMult;

	UINT8			bReserved; /* Must be 0 */
	UINT16			iReserved; /* Must be 0 */

	UINT8			lLeOTRpi[ 4 ];
	LeUINT16		iLeOTConnParams;

	UINT8			lLeTORpi[ 4 ];
	LeUINT16		iLeTOConnParams;

	UINT8			bClassTrigger;
	UINT8			bConnPathSize;
/* Connection Path... */
}
CM_LeFwdOpenType;

/*---------------------------------------------------------------------------
**
** Large Forward open packet (the portion up to the connection path).
**
**---------------------------------------------------------------------------
*/
#ifdef	CM_USE_LARGE_FOPEN
typedef struct CM_LeLargeFwdOpenType
{
	UINT8			bOpenPriorityTickTime;
	UINT8			bOpenTimeoutTicks;

	CM_LeConnIdType sLeOTConnId;
	CM_LeConnIdType sLeTOConnId;

	LeUINT16		iLeOConnectionSn;
	LeUINT16		iLeOVendorId;
	UINT8			lLeODeviceSn[ 4 ];

	UINT8			bTimeoutMult;

	UINT8			bReserved; /* Must be 0 */
	UINT16			iReserved; /* Must be 0 */

	UINT8			lLeOTRpi[ 4 ];
	UINT8			lLeOTConnParams[ 4 ];

	UINT8			lLeTORpi[ 4 ];
	UINT8			lLeTOConnParams[ 4 ];

	UINT8			bClassTrigger;
	UINT8			bConnPathSize;
/* Connection Path... */
}
CM_LeLargeFwdOpenType;
#endif

/*---------------------------------------------------------------------------
**
** Forward open reply packet.
** (The portion between the reply header and the reply data.)
** (Reply data portion shown here only for reference.)
**
**---------------------------------------------------------------------------
*/
typedef struct CM_LeFwdOpenReplyType
{
	CM_LeConnIdType sLeOTConnId;
	CM_LeConnIdType sLeTOConnId;

	LeUINT16		iLeOConnectionSn;
	LeUINT16		iLeOVendorId;
	UINT8			lLeODeviceSn[ 4 ];

	UINT8			lLeOTApi[ 4 ];
	UINT8			lLeTOApi[ 4 ];

/*	UINT8			bReplyDataSize; */
/*	UINT8			bReserved;		*/
/*	UINT16			aiReplyData[];	*/
}
CM_LeFwdOpenReplyType;

/*---------------------------------------------------------------------------
**
** Tribble used for the app open, app open complete, and app close
** notifications between the CM and the app.
** The forward open & close combufs are cleared when sent to the app.
** They are only used if the app needs to send app specific data with
** the fwd open or close replies.
**
** Note that in the case of an app close initiated by a transport timeout,
** there will not be a forward close combuf (pointer will be NULL).
**
** The first block of parameters make up the minimum routable tribble.
**
**---------------------------------------------------------------------------
*/
typedef struct CM_AppOpenCloseTrrblType
{
	GS_TRRBL_HEADER;

	CB_ComBufType	*pComBuf;						/* Pointer to fwd open/close combuf    */
	UINT16			iClass; 						/* Destination object class number	   */
	UINT16			iInstance;						/* Destination object instance number  */
	UINT16			iState;
	struct CM_ConnectionRecordType *psConnRecord;	/* Pointer to connection record 	   */
}
CM_AppOpenCloseTrrblType;

/*---------------------------------------------------------------------------
**
** Tribble used to originate a connection open or close.
**
**---------------------------------------------------------------------------
*/
typedef struct CM_OriginateTrrblType
{
	GS_TRRBL_HEADER;

	void		*xUserHandle;
	UINT8		bGenStatus;
	UINT8		bPad;
	UINT16		iExtStatus;
	UINT16		iRecordId;
	UINT16		iTransportId;
	BOOL8		fTargetResp;
	BOOL8		fOpenError;
	UINT16		iPortId;
	UINT32		lMacId;
	CI_KeyType	sKey;
	/*
	** Connection parameters.
	*/
	UINT8		bTimeoutMult;
	UINT8		bClassTrigger;
	UINT8		lLeOTRpi[ 4 ];
	LeUINT16	iLeOTParams;
	UINT8		lLeTORpi[ 4 ];
	LeUINT16	iLeTOParams;
	UINT8		bOTSchedule;
	UINT8		bTOSchedule;
	UINT16		iPad;
#ifdef	CM_USE_LARGE_FOPEN
	UINT16		iConnectSizeOT;
	UINT16		iConnectSizeTO;
#endif
	CM_CauseCloseType 	eCauseClose;
	UINT8		bOpenPathSizeWord;
	UINT8		bClosePathSizeWord;
	BOOL8		fLargeForwardOpen;
	/*
	** Connection path & module configuration.
	*/
	UINT8		bPathSize;
	UINT8		bConfigSize1;
	UINT8		bConfigSize2;
	LeUINT16	*paiLePath;
	LeUINT16	*paiLeConfig1;
	LeUINT16	*paiLeConfig2;
	/*
	** Data mapping information on our side.
	*/
	UINT16		iClass;
	UINT16		iInstanceConsumer;
	UINT16		iInstanceProducer;
	UINT8		bOTHeaderFormat;
	UINT8		bTOHeaderFormat;
	UINT8		bHeaderConsumer;
	UINT8		bHeaderProducer;
	UINT32		lForwardOpenCloseTimeout;
	UINT32		lUserTimeout;
	BOOL8		fIssueForwardClose;
	UINT8		bExtStatusSizeWord;
	UINT16		iTConnMaxSize;
}
CM_OriginateTrrblType;

/*---------------------------------------------------------------------------
**
** CM_C1AllowTrrblType
**
**---------------------------------------------------------------------------
*/
typedef struct CM_C1AllowTrrblType
{
	GS_TRRBL_HEADER;

	void	*xUserHandle;
	UINT8	bConnUnit;
}
CM_C1AllowTrrblType;

/*---------------------------------------------------------------------------
**
** cm_AppIfRecordType
**
**---------------------------------------------------------------------------
*/
#ifdef CM_USE_IO_BRIDGE
typedef struct cm_AppIfRecordType
{
	LQ_DOUBLE_LINK_HEADER( cm_AppIfRecordType );

	BOOL8				fMulticast;
	UINT16				iSocPort;
	UINT16				iUserCount;
	UINT16				iTargetPort;
	UINT16				iOriginatorPort;
	UINT32				lTargetMacId;
	UINT32				lOriginatorMacId;
	UINT32				lTargetConnId;
	UINT32				lOriginatorConnId;
	UINT32				lTargetTransportId;
	UINT32				lOriginatorTransportId;
	UINT32				lSocAddr;
#ifdef	BF_USE_SERVICE
	BF_InstanceType 	*pBfInstance;
#endif
}
cm_AppIfRecordType;
#endif

/*---------------------------------------------------------------------------
**
** cm_ForwardRetryStsType
**
**---------------------------------------------------------------------------
*/
#ifdef CD_GN_OBJECTS
typedef enum cm_ForwardRetryStsType
{
	CM_FRTSTS_INIT = 0,
	CM_FRTSTS_READY,
	CM_FRTSTS_ON
}
cm_ForwardRetryStsType;
#endif

/*---------------------------------------------------------------------------
**
** Public portion of the connection record. The application may snoop
** in here for information regarding the connection is is being asked
** to accept.
**
**---------------------------------------------------------------------------
*/
typedef struct CM_ConnectionRecordType
{
	LQ_DOUBLE_LINK_HEADER( CM_ConnectionRecordType );
#ifdef	CD_GN_OBJECTS
	UINT16					*pFoPacket;
	UINT16					*pFoReplyPacket;
	UINT8					*pbLeFoElxKeySeg;
	UINT8					*pbLeFoAppPathSeg;
	UINT8					*pbLeFoSafetySeg;
	UINT16					*pFcPacket;
	UINT8					*pbLeFcElxKeySeg;
	UINT8					*pbLeFcAppPathSeg;
	UINT8					*pbLeFcSafetySeg;
	CM_ConnIdType			sLeOTConnIdSave;
	CM_ConnIdType			sLeTOConnIdSave;
	UINT16					pFoReplyPacketWordSize;
	UINT16					iRemainHops;
	cm_ForwardRetryStsType	eForwardRetrySts;
	BOOL8					fSetFcPacket;
#endif
	UINT16					iRecordId;
	UINT8					bGenStatus;
	UINT8					bTimeoutMult;
	UINT16					iObjStatus;
	UINT16					iPortId;
	UINT32					lMacId; 				/* Mac Id of other node in connection			*/
	UINT8					bOpenPriorityTickTime;	/* Connection open prio and time tick			*/
	UINT8					bOpenTimeoutTicks;		/* Connection open timeout						*/
	UINT8					bClosePriorityTickTime; /* Connection close prio and time tick			*/
	UINT8					bCloseTimeoutTicks; 	/* Connection close timeout 					*/
	CM_ConnIdType			sOTConnId;				/* O->T connection id (tag) 					*/
	CM_ConnIdType			sTOConnId;				/* T->O connection id (tag) 					*/
	UINT16					iOConnectionSn; 		/* Originator conn serial number				*/
	UINT16					iOVendorId; 			/* Originator device vendor ID					*/
	UINT32					lODeviceSn; 			/* Originator device serial number				*/
	UINT32					lOTApi; 				/* O->T Actual packet interval					*/
	UINT32					lTOApi; 				/* T->O Actual packet interval					*/
	UINT32					lTxRpi;
	UINT32					lRxRpi;
	UINT16					iOTConnParams;			/* O->T connection parameters					*/
	UINT16					iTOConnParams;			/* T->O connection parameters					*/
	UINT32					lTimeout;				/* Connection timeout in milliseconds			*/
#ifdef	CM_USE_LARGE_FOPEN
	BOOL8					fLargeOpen;
#endif
	UINT8					bClassTrigger;			/* Connection class & trigger					*/
	UINT16					iClass; 				/* Class and instance to connect to 			*/
	UINT16					iInstance;
	UINT16					iConnPointConsumer; 	/* Connection point 							*/
													/* Class1 Consumer / Class3 ClassID 			*/
	UINT16					iConnPointProducer; 	/* Connection point 							*/
													/* Class1 Producer / Class3 InstanceID			*/
	UINT8					bOTHeaderFormat;		/* O->T Real time transfer format 				*/
	UINT8					bTOHeaderFormat;		/* T->O Real time transfer format 				*/
	UINT8					bHeaderConsumer;		/* O->T Run/Idle notification header size		*/
	UINT8					bHeaderProducer;		/* T->O Run/Idle notification header size		*/
#ifdef CD_SM_OBJECTS
	UINT8					bTxStartNut;			/* Scheduled tx starting nut					*/
	UINT8					bTxRate;				/* Scheduled tx rate (in nuts)					*/
#endif
	CI_KeyType				sKey;					/* Electronic key segment						*/
	UINT16					iRxDataSize;			/* Size of the connection data					*/
	UINT16					iTxDataSize;			/* Size of the connection data					*/
#ifdef EN_USE_REAL_UDP
	RxCopyFunction 			pRxCopyFunction;		/* Data copy function for class 1 data RX		*/
	TxCopyFunction			pTxCopyFunction;		/* Data copy function for class 1 data TX		*/
	GetBufferFunction		pTxGetBuffFunction;
#else
	RxCopyFunction 			pRxCopyFunction;		/* Data copy function for class 1 data RX		*/
	TxCopyFunction			pTxCopyFunction;		/* Data copy function for class 1 data TX		*/
#endif
	void					*xRxAppSpecific;
	void					*xTxAppSpecific;
	UINT16					iTxUniCode;
	UINT16					iRxUniCode;
	GS_MsgQueueType 		xQid;					/* Queue to send class 3 data to				*/
	BOOL8					fTransportSet;
	BOOL8					fClosePasses;
	UINT16					iRxTransportId; 		/* Transports for this connection				*/
	UINT16					iTxTransportId;
	UINT16					iState;
	UINT32					lSteps;
#ifdef EN_USE_CLASS_1
	CD_CidAddressingType	eRxAddressing;
	CD_CidAddressingType	eTxAddressing;
	UINT16					iRxSocPort;
	UINT16					iTxSocPort;
	UINT32					lRxSocAddr;
	UINT32					lTxSocAddr;
#endif
	CD_PacketTrrblType		*pTrrblFO;
	CD_PacketTrrblType		*pTrrblFC;
	CM_OriginateTrrblType	*pTrrblOrig;
	void					*xUserHandle;
	GS_MsgQueueType 		xQidOrig;
	UINT16					iLeSeqCount;
	BOOL8					fSequenceCountWrapped;
	union
	{
		UINT32				DWORD;
		UINT8				BYTE[ 4 ];
	} LeRxTag;
	union
	{
		UINT32				DWORD;
		UINT8				BYTE[ 4 ];
	} LeTxTag;
	BOOL8					fBridge;
	UINT8					bOpenPathSizeWord;
	UINT8					bClosePathSizeWord;
	CM_CauseCloseType		eCauseClose;
	CM_ForwardStsType		eFwdOpenSts;
	CM_ForwardStsType		eFwdCloseSts;
	CB_ComBufType			*pFwdOpenReplyData;
	CB_ComBufType			*pFwdCloseReplyData;
	CB_ComBufType			*pFoBridgePathComBuf;
	CB_ComBufType			*pFcBridgePathComBuf;
	void					*pLinkPri;
#ifdef CD_EN_OBJECTS
	void					*pInboundEce;
	UINT16					iEceUniCount;
#endif
	/*
	** Reserved.
	*/
	UINT32					lReserved;
	NaStatusType			eStatus;
	UINT32					lUserTimeout;
	UINT16					iTConnMaxSize;
	UINT8					bObjStatusSizeWord;
	UINT8					bPad;
}
CM_ConnectionRecordType;

/*---------------------------------------------------------------------------
**
** CM_BridgeTidRecType
**
**---------------------------------------------------------------------------
*/
#ifdef	CD_GN_OBJECTS
typedef struct CM_BridgeTidRecType
{
	LQ_DOUBLE_LINK_HEADER( CM_BridgeTidRecType );
	union {
		UINT16	WORD;
		struct {
			UINT8	bSequenceId;
			UINT8	bRecId;
		} BYTE;
	} Id;
}
CM_BridgeTidRecType;
#endif

/****************************************************************************
**
** Globals
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
**
** Connection Manager object request queue id.
**
**---------------------------------------------------------------------------
*/
extern GS_MsgQueueType CM_xQid;

/****************************************************************************
**
** Services
**
*****************************************************************************
*/
#ifdef	CD_GN_OBJECTS
EXTFUNC CM_BridgeTidRecType	*CM_AllocBridgeTid				( void );
EXTFUNC void				CM_FreeBridgeTid				( CM_BridgeTidRecType *pBridgeTidRec );
#endif
EXTFUNC void				CM_EncodeTimePerTickAndTicks	( GS_MSecType nTimeout, UINT8 *pbTimePerTick , UINT8 *pbNumTicks );
EXTFUNC BOOL8				CM_ServerConnection 			( void );
EXTFUNC void				CM_MacReset 					( void );
EXTFUNC TASKRETURN			CM_ObjectTask					( TASKPARAM );
EXTFUNC void				CM_Init 						( AB_ParamType nParam );
/* EXTFUNC CM_ConnectionRecordType *CM_FindRecordId( UINT16 iRecordId ); */
EXTFUNC BOOL8				CM_ValidateKey					( CI_KeyType *psKey, UINT16 *piObjStatus );

#define CM_DecodeTimePerTickAndTicks( bTimePerTick, bNumTicks ) 					\
	( GS_MSecType )( ( ( (UINT32)1 << ( (UINT32)( bTimePerTick ) & CM_PTT_TICKTIME_MASK ) ) * (UINT32)( bNumTicks ) ) )

#endif	/* CM_H */

