/****************************************************************************
**
** File Name
** ---------
**
** CD.H
**
*****************************************************************************
**
** Description
** -----------
**
** Communications Device Public Interfaces.
**
** Public interface definitions for the Communications Device, a "virtual"
** hardware device that is a device independent abstraction of any
** general communications device.
**
** The device independent CD interface shields the upper level software
** from any device specific details.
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
#include <gs.h>
#include <ab.h>

#ifndef CD_H
#define CD_H

/****************************************************************************
**
** Symbols
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
**
** Size of DLL header.
** Add to user packet size for client packet combuf allocations.
**
**---------------------------------------------------------------------------
*/
#define PC_CM_PACKET_HEADER_SIZE	( 2 + 6 + 10 )	/* Sequence Count + Tag Header + G/W Information	*/
#define SM_CM_PACKET_HEADER_SIZE	( 2 + 4 )		/* Sequence Count + Tag Header						*/
#define SL_CM_PACKET_HEADER_SIZE	( 2 + 8 )		/* UCMM Header + Tag Header 						*/
#define GN_CM_PACKET_HEADER_SIZE	( 2 + 8 )		/* Sequence Count + Tag Header						*/

#define PC_UM_PACKET_HEADER_SIZE	( 4 + 4 + 10 )	/* UCMM Header + Tag Header + G/W Information		*/
#define SM_UM_PACKET_HEADER_SIZE	( 4 + 4 )		/* UCMM Header + Tag Header 						*/
#define SL_UM_PACKET_HEADER_SIZE	( 4 + 6 )		/* UCMM Header + Tag Header 						*/
#define GN_UM_PACKET_HEADER_SIZE	( 4 + 8 )		/* UCMM Header + Tag Header							*/

#ifdef CD_PC_OBJECTS
#define DL_PACKET_HEADER_SIZE	PC_UM_PACKET_HEADER_SIZE
#else
#ifdef CD_GN_OBJECTS
#define DL_PACKET_HEADER_SIZE	GN_UM_PACKET_HEADER_SIZE
#else
#ifdef CD_SL_OBJECTS
#define DL_PACKET_HEADER_SIZE	SL_UM_PACKET_HEADER_SIZE
#else
#define DL_PACKET_HEADER_SIZE	SM_UM_PACKET_HEADER_SIZE
#endif
#endif
#endif

/*---------------------------------------------------------------------------
**
** LED bit masks and state definitions.
** States apply to both LEDs.
** Shift LED B value right 4 bits to convert to state.
** Phase indicates which half of a flash cycle the LEDs are in.
**
**---------------------------------------------------------------------------
*/
#define CD_LED_CHAN_A_MASK				0x07
#define CD_LED_CHAN_B_MASK				0x70
#define CD_LED_PHASE_MASK				0x08

#define CD_LED_OFF						0x00
#define CD_LED_RESET					0x00

#define CD_LED_GREEN					0x01
#define CD_LED_NETWORK_OK				0x01

#define CD_LED_FLASH_GREEN				0x02
#define CD_LED_TEMP_NETWORK_ERROR		0x02

#define CD_LED_FLASH_RED				0x03
#define CD_LED_LONELY					0x03

#define CD_LED_FLASH_RED_GREEN			0x04
#define CD_LED_BAD_CHANNEL				0x04

#define CD_LED_RR_RED					0x05
#define CD_LED_ROGUE					0x05

#define CD_LED_RR_RED_GREEN 			0x06
#define CD_LED_SELF_TEST				0x06

#define CD_LED_RED						0x07
#define CD_LED_FAULT					0x07

/*---------------------------------------------------------------------------
**
** CurrentMAC Status
**
**---------------------------------------------------------------------------
*/
#define  MATCH_DEFAULT					0x00
#define  MISMATCH_DEFAULT				0x01
#define  PARAMETERS_NOT_VALID			0x02

/*---------------------------------------------------------------------------
**
** Interesting points within the transport record lookup table.
** Transport lookup table is broken into 3 portions:
**	  Class 1 Consumer
**	  Class 1 Producer
**	  Class 3
**
**---------------------------------------------------------------------------
*/
#define CD_FIRST_C1C_TRANSPORT			1
/* --------------- CIPCore.ini-file Setting ----------------------- */
/*
#define CD_LAST_C1C_TRANSPORT			( CD_NUM_CLASS_1 )
#define CD_FIRST_C1P_TRANSPORT			( ( CD_LAST_C1C_TRANSPORT ) + 1 )
#define CD_LAST_C1P_TRANSPORT			( ( CD_FIRST_C1P_TRANSPORT ) + ( CD_NUM_CLASS_1 ) - 1 )
#define CD_FIRST_C3_TRANSPORT			( ( CD_LAST_C1P_TRANSPORT ) + 1 )
#define CD_LAST_C3_TRANSPORT			( ( CD_FIRST_C3_TRANSPORT ) + ( CD_NUM_CLASS_3 ) - 1 )
#define CD_LAST_TRANSPORTS				( CD_LAST_C3_TRANSPORT )
*/
/* --------------- CIPCore.ini-file Setting End ------------------- */

/*---------------------------------------------------------------------------
**
** Connection holding time ( ms )
**
**---------------------------------------------------------------------------
*/
#define CD_CONNECTION_HOLD_TIME 		10000L

/*---------------------------------------------------------------------------
**
** MessageType
**
**---------------------------------------------------------------------------
*/
#define	CD_MSG_CS_REQUEST				1
#define	CD_MSG_CS_RESPONSE				0
#define	CD_MSG_CS_DATAGRAM				1

#define	CD_MSG_TP_GENERAL				0
#define	CD_MSG_TP_UNCONNECTEDSEND		1
#define	CD_MSG_TP_FORWARD_OPEN			2
#define	CD_MSG_TP_FORWARD_CLOSE			3
#define	CD_MSG_TP_FORWARD_CLOSE_PASSES	4

/****************************************************************************
**
** Data Types
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
**
** CD_CidAddressingType
**
**---------------------------------------------------------------------------
*/
#ifdef EN_USE_CLASS_1
typedef enum CD_CidAddressingType
{
	CD_ADM_SELF_UNICAST = 0,
	CD_ADM_SELF_MULTICAST,
	CD_ADM_OTHER
}
CD_CidAddressingType;
#endif

/*---------------------------------------------------------------------------
**
** All public global data associated with a communications device.
** There is a separate structure to hold the private globals.
**
** The following elements MUST be filled in by the device initialization
** code prior to starting up the ASIC.	All other elements will be filled
** in as the communications support code initializes.
**
**---------------------------------------------------------------------------
*/
typedef struct CD_PortDataType
{
	UINT32				lMacId;
	UINT16				iIncarnationId;
   	UINT16				iPortType;
	UINT16				iPortSize;
	GS_MSecType 		nUCMMTimeout;
	GS_MSecType 		nUCMMTimeoutPer2;
	GS_MSecType 		nLinkTimeout;
	GS_MSecType 		nForwardReqTime;
	GS_MSecType 		nResetWaitTime;
	UINT8				bRetryLimit;
	UINT8				bFixedTag;
	UINT8				bUcmmCodeOverRide;
	GS_MsgQueueType 	xConfigQid;
	GS_MsgQueueType 	xTxUnschedHiQid;
	GS_MsgQueueType 	xTxUnschedLoQid;
	UINT32				lCipAbortRx;
	UINT32				lCipAbortTx;
	UINT32				lIpAbortRx;
	UINT32				lIpAbortTx;
}
CD_PortDataType;

/*---------------------------------------------------------------------------
**
** CD_ClientMessageType
**
**---------------------------------------------------------------------------
*/
typedef union CD_ClientMessageType
{
	UINT8	BYTE;
	struct {
		UINT8	bRequest	:1;
		UINT8	bType		:3;
		UINT8	bClass		:4;
	} BIT;
}
CD_ClientMessageType;

/*---------------------------------------------------------------------------
**
** General use tribble for handling fixed tag packets and class 3 packets.
** Destination objects are not required to make a distinction to
** successfully process the packet, but object that care can determine
** what kind of packet it is bu the following:
**
**---------------------------------------------------------------------------
*/
typedef struct CD_PacketTrrblType
{
	GS_TRRBL_HEADER;

	CB_ComBufType			*pComBuf;
	UINT16					iClass;
	UINT16					iInstance;
	UINT16					iPort;
	UINT16					iTransport;
	UINT32					lMacId;
	union {
		struct {
			UINT8			bTag;
			UINT8			bPad;
		} Fixed;
		struct {
			UINT16			iLeSeqCount;
		} Generic;
	} discern;
	BOOL8					fFixed;
	void					*pConnRecord;
	CD_ClientMessageType	sMessageType;
	UINT8					bRemainHops;
	UINT16					iExplicitMaxSize;			/* Connection data size 			   */
	void					*pTransRec;
	void					*xCdHandle;
#ifdef CD_EN_OBJECTS
	void					*pInboundEce;
	UINT16					iEceUniCount;
	BOOL8					fOpenCIPConnection;
	BOOL8					fCloseCIPConnection;
#ifdef EN_USE_CLASS_1
	UINT16					iOTPort;
	UINT16					iTOPort;
	UINT32					lOTAddr;
	UINT32					lTOAddr;
#endif
	UINT32					lConnectTimeout;
#endif
}
CD_PacketTrrblType;

/*---------------------------------------------------------------------------
**
** CD_DiscardTrrblType
**
**---------------------------------------------------------------------------
*/
typedef struct CD_DiscardTrrblType
{
	GS_TRRBL_HEADER;							/* the standard tribble header		   */

	UINT32					lMacId; 			/* destination MAC ID of packet (Tx)   */
	void					*pConnRecord;
	CD_ClientMessageType	sMessageType;
	UINT8					bRemainHops;
	UINT16					iCrTransRecNo;
}
CD_DiscardTrrblType;

/*---------------------------------------------------------------------------
**
** Tribble for notification when a transport timer times out.
**
**---------------------------------------------------------------------------
*/
typedef struct CD_TimeoutTrrblType
{
	GS_TRRBL_HEADER;				/* the standard tribble header		*/

	UINT16	iId;					/* Conn or tran that timed out		*/
	UINT16	iCdTranportId;
#ifdef CM_USE_IO_BRIDGE
	void	*pTag;
#endif
}
CD_TimeoutTrrblType;

/*---------------------------------------------------------------------------
**
** CD_C1CloseTrrblType
**
**---------------------------------------------------------------------------
*/
typedef struct CD_C1CloseTrrblType
{
	GS_TRRBL_HEADER;				/* the standard tribble header		*/

	UINT16	iId;					/* Conn or tran that timed out		*/
}
CD_C1CloseTrrblType;

/*---------------------------------------------------------------------------
**
** CD_DeviceLstTrrblType
**
**---------------------------------------------------------------------------
*/
typedef struct CD_DeviceLstTrrblType
{
	GS_TRRBL_HEADER;
	UINT16	iMaxList;
	UINT16	iSetList;
	UINT32	*plList;
}
CD_DeviceLstTrrblType;

/*---------------------------------------------------------------------------
**
** CD_GetNodeListReqTrrblType
**
**---------------------------------------------------------------------------
*/
typedef struct CD_GetNodeListReqTrrblType
{
	GS_TRRBL_HEADER;
	void				*xUserHandle;
	CB_ComBufType		*pComBuf;
}CD_GetNodeListReqTrrblType;

/*---------------------------------------------------------------------------
**
** Tribble used to create and delete a single transport.
** Deletion only requires the transport ID, but it seemed silly to create
** a separate unique tribble species for just that...
**
**---------------------------------------------------------------------------
*/
typedef struct CD_TransportTrrblType
{
	GS_TRRBL_HEADER;							/* The standard tribble header				*/
	/*
	** Connection and transport identifiers.
	*/
	UINT32					lMacId;
#ifdef CD_GN_OBJECTS
	UINT16					iObjStatus;
#endif
#ifdef CM_USE_IO_BRIDGE
	UINT16					iSTxId;
	UINT16					iSRxId;
	UINT16					iATxId;
	UINT16					iARxId;
#endif
	UINT16					iPortId;
	UINT16					iRecordId;
	UINT16					iTransportId;
	UINT8					bClassTrigger;		/* Connection class and trigger type		*/
	UINT16					iOTConnParams;		/* O->T connection parameters				*/
	UINT16					iTOConnParams;		/* T->O connection parameters				*/
	UINT32					lConnTimeout;		/* Connection timeout (in ms)				*/
	void					*pConnRecord;
	UINT32					lRpi;
#ifdef CD_SM_OBJECTS
	UINT8					bTxRate;			/* Transmit rate (nuts) 					*/
	UINT8					bTxStartNut;		/* Transmit nut number						*/
#endif
	BOOL8					fOriginator;		/* Transmit or receive side of class 1		*/
	BOOL8					fTx;				/* Transmit or receive side of class 1		*/
	UINT16					iRxDataSize;		/* Data buffer sizes (bytes)				*/
	UINT16					iTxDataSize;		/* Does not include transport seq # 		*/
#ifdef EN_USE_REAL_UDP
	RxCopyFunction 			pRxCopyFunction;	/* App data copy function for class 1 RX	*/
	TxCopyFunction			pTxCopyFunction;	/* App data copy function for class 1 TX	*/
	GetBufferFunction		pTxGetBuffFunction;
#else
	RxCopyFunction 			pRxCopyFunction;	/* App data copy function for class 1 RX	*/
	TxCopyFunction			pTxCopyFunction;	/* App data copy function for class 1 TX	*/
#endif
#ifdef EN_USE_CLASS_1
	CD_CidAddressingType	eAddressing;
	UINT8					bTxHeaderFormat;	/* Real time transfer format(transmit)		*/
	UINT8					bRxHeaderFormat;	/* Real time transfer format(recieve)		*/
	UINT16					iSocPort;
	UINT32					lSocAddr;
#endif
	void					*xRxAppSpecific;
	void					*xTxAppSpecific;
	UINT16					iTxUniCode;
	UINT16					iRxUniCode;
	GS_MsgQueueType 		xQid;				/* Queue to send class 3 data to			*/
	void					*xCdHandle;
	BOOL8					fBridge;
	UINT16					iBridgeTid;
	union {
		struct {
			UINT8			abRx[ 3 ];			/* Tags for the channel data packets		*/
			UINT8			bPad1;
			UINT8			abTx[ 3 ];
			UINT8			bPad2;
		} BYTE;
		struct {
			UINT32			lRx;
			UINT32			lTx;
		} DWORD;
	} Tag;
}
CD_TransportTrrblType;

/*---------------------------------------------------------------------------
**
** CD_OnlineTrrblType
**
**---------------------------------------------------------------------------
*/
typedef struct CD_OnlineTrrblType
{
	GS_TRRBL_HEADER;

	void	*xUserHandle;
	UINT8	bPort;
	UINT8	FixAd;
	struct
	{
		UINT8	AdSize;
		UINT8	Ad[ EN_TCP_MAX_HOSTNAME_LENGTH + 1 ];
	}
	FlexAd;
} CD_OnlineTrrblType;

/*---------------------------------------------------------------------------
**
** CD_RecordIdsType
**
**---------------------------------------------------------------------------
*/
#if defined( CD_USE_CLASS_0 ) || defined( CD_USE_CLASS_1 )
typedef struct CD_RecordIdsType
{
	LQ_DOUBLE_LINK_HEADER( CD_RecordIdsType );
	UINT16	iRecordId;
}
CD_RecordIdsType;
#endif

/*---------------------------------------------------------------------------
**
** Transport record structure.
** Everything needed for the proper care and feeding of one transport.
**
** Class 1 connections use 2 transports (1 producer, 1 consumer).
** Class 1 connections use dedicated buffers to pass data.
** Class 3 connections use 1 transport.
** Class 3 connections use conbuf/tribble sets to pass data.
**
** Additional ASIC specific data may be appended to this record via the
** union of structures method.
**
**---------------------------------------------------------------------------
*/
typedef struct CD_TransportRecordType
{
	/*
	** General use data.
	*/
	UINT32					lMacId;
	UINT16					iPortId;
	UINT16					iTransportId;		/* Transport number 				   */
	UINT32					lCdLayerId;
	UINT8					bClass; 			/* Transport class					   */
	BOOL8					fServerConsumer;	/* Server (class 3)/consumer (class 1) */
	BOOL8					fOriginator;
	GS_TimerType			xRxTimer;			/* Transport receive watchdog timer    */
	CD_TimeoutTrrblType 	*pRxTot;			/* Timeout tribble for above timer	   */
	LeUINT16				iLeSeqCount;		/* Most recent sequence count		   */
	union {
		struct {
			UINT8			abRx[ 3 ];			/* Tags for the channel data packets	*/
			UINT8			bPad1;
			UINT8			abTx[ 3 ];
			UINT8			bPad2;
		} BYTE;
		struct {
			UINT32			lRx;
			UINT32			lTx;
		} DWORD;
	} Tag;
	/*
	** Class 1 connection specific data
	*/
	UINT16					iDataSize;			/* Connection data size 			   */
	UINT16					aiLpacketHed[ 3 ];
#ifdef CD_SM_OBJECTS
	UINT8					bTxStartNut;		/* Starting nut for transmission	   */
	UINT8					bTxRate;			/* How often						   */
#endif
#ifdef EN_USE_REAL_UDP
	RxCopyFunction 			pRxCopyFunction;	/* Rx class 1 data copy func in app    */
	TxCopyFunction			pTxCopyFunction;	/* Tx class 1 data copy func in app    */
	GetBufferFunction		pTxGetBuffFunction;
#else
	RxCopyFunction 			pRxCopyFunction;	/* Rx class 1 data copy func in app    */
	TxCopyFunction			pTxCopyFunction;	/* Tx class 1 data copy func in app    */
#endif
	void					*xRxAppSpecific;	/* Paramaeter to call above with RX    */
	void					*xTxAppSpecific;	/* Paramaeter to call above with TX    */
	UINT16					iTxUniCode;
	UINT16					iRxUniCode;
	BOOL8					fRxMulticast;
	BOOL8					fRxTimeout;
#if defined( CD_USE_CLASS_0 ) || defined( CD_USE_CLASS_1 )
	CD_RecordIdsType		*psActiveRecordIds;
#endif
#ifdef CD_EN_OBJECTS
#ifdef EN_USE_CLASS_1
	UINT32					lRxEncapSeqCount;	/* Common Packet sequence count 			*/
	UINT32					lTxEncapSeqCount;	/* Common Packet sequence count 			*/
	void					*pMulticastAp;
	UINT16					iLeRxC1DataSize;
	UINT16					iLeRxC1SeqCount;
	BOOL8					fEncapFirstMsgRec;	/* Flag that indicates the first message	*/
	BOOL8					fC1FirstMsgRec;
	UINT16					iOptSetPort;
	UINT32					lOptSetAddr;
	UINT8					bTxHeaderFormat;	/* Real time transfer format(transmit)		*/
	UINT8					bRxHeaderFormat;	/* Real time transfer format(recieve)		*/
#endif
#endif
	/*
	** Class 3 connection specific data
	*/
	GS_MsgQueueType 		xQid;				/* Queue to send Rx class 3 data to    */
	BOOL8					fBridge;
	BOOL8					fFirstSeq;
	UINT16					iBridgeTid;
#ifdef CM_USE_IO_BRIDGE
	UINT16					iBridgeTxTid;
	UINT16					iBridgeRxTid;
#endif
}
CD_TransportRecordType;

/*---------------------------------------------------------------------------
**
** CD_TransRecBuffType
**
**---------------------------------------------------------------------------
*/
typedef struct CD_TransRecBuffType
{
	LQ_DOUBLE_LINK_HEADER( CD_TransRecBuffType );
	CD_TransportRecordType	rec;
}
CD_TransRecBuffType;

/*---------------------------------------------------------------------------
**
** Various masks used to eliminate the radioactive connections problem.
** mask used to isolate transport index, radioactive bits.
**
**---------------------------------------------------------------------------
*/
typedef struct CD_RadioactiveMaskType
{
	UINT16	iBitCount;			/* number of bits of index */
	UINT16	iRadioactiveMask;	/* Masks off the radioactive bits of the connection id */
	UINT16	iTransportMask; 	/* masks off the transport index in the Connection ID */
}
CD_RadioactiveMaskType;

/*---------------------------------------------------------------------------
**
** CD_TransRecInfoType
**
**---------------------------------------------------------------------------
*/
typedef struct CD_TransRecInfoType
{
	CD_TransportRecordType	*apTransportRecords;
	UINT16					iRadioActiveBits;
}
CD_TransRecInfoType;

/*---------------------------------------------------------------------------
**
** CD_DataType
**
**---------------------------------------------------------------------------
*/
typedef struct CD_DataType
{
	CD_TransRecBuffType 	*psActiveTransRecs;
	CD_TransRecBuffType 	*psFreeTransRecs;
#if defined( CD_USE_CLASS_0 ) || defined( CD_USE_CLASS_1 )
	CD_RecordIdsType		*psFreeRecordIds;
#endif
	CD_RadioactiveMaskType	sRadioactive;
	/* --------------- CIPCore.ini-file Setting ----------------------- */
	/*
	CD_TransRecInfoType 	sTransRecInfo[ CD_LAST_TRANSPORTS ];
	*/
	CD_TransRecInfoType 	*sTransRecInfo;
	/* --------------- CIPCore.ini-file Setting End ------------------- */

}
CD_DataType;

/*---------------------------------------------------------------------------
**
** Union of pointers to all tribble types used by CD.
**
**---------------------------------------------------------------------------
*/
typedef union cd_upsTrrblType
{
	GS_TrrblType			*Generic;
	CD_OnlineTrrblType		*Online;
	CD_PacketTrrblType		*Packet;
	CD_TimeoutTrrblType 	*Timeout;
	CD_TransportTrrblType	*Tran;
	GS_BitMsgTrrblType		*Bit;
	CD_DiscardTrrblType 	*Disc;
	CD_DeviceLstTrrblType	*DevLst;
}
cd_upsTrrblType;

/****************************************************************************
**
** Globals
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
**
** Public global communucations device data.
**
**---------------------------------------------------------------------------
*/
extern CD_PortDataType	CD_p[ CD_LAST_PORT + 1 ];
extern CD_DataType		CD_s;

/****************************************************************************
**
** Public Services
**
*****************************************************************************
*/
EXTFUNC NaStatusType			CD_ConvFlexAddress			( UINT32 *pAddr, UINT16 iPort, INT8 *pStr );
#if defined( CD_USE_CLASS_0 ) || defined( CD_USE_CLASS_1 )
EXTFUNC BOOL8					CD_SetRxRecordId			( UINT16 iRecordId, CD_RecordIdsType *psActiveRecordIds );
EXTFUNC void					CD_DelRxRecordId			( UINT16 iRecordId, CD_RecordIdsType *psActiveRecordIds );
EXTFUNC BOOL8					CD_GetRxRecordId			( UINT16 *piRecordId, CD_RecordIdsType *psActiveRecordIds );
#endif
EXTFUNC CD_TransportRecordType	*CD_TransportRecAlloc		( UINT8 bClass, CD_TransportTrrblType *pTrrbl, UINT16 iPort, BOOL8 fRxMulticast );
EXTFUNC void					CD_TransportRecFree 		( CD_TransportRecordType *pTr );
EXTFUNC void					CD_TransportTimerRelease	( CD_TransportRecordType *pTr );
EXTFUNC BOOL8					CD_TransportTimerTimeout	( CD_TimeoutTrrblType *pTrrbl );
#ifdef CM_USE_IO_BRIDGE
EXTFUNC void					CD_ChangeBridgeTxTid		( UINT16 iSearchTid, UINT16 iNewTid );
#endif
EXTFUNC CD_TransportRecordType	*CD_TransportRxTagCheck 	( UINT8 *pRxTag, UINT16 iPort );
EXTFUNC void					CD_RouteClass3Packet		( CD_PacketTrrblType *pTrrbl, CD_TransportRecordType *pTr );
EXTFUNC void					CD_AbortCountUp 			( UINT32 *plCount );
EXTFUNC void					CD_CipAbortCountGet 		( NA_DgAbortPacketsType *pNaDgAbortPackets );
EXTFUNC void					CD_IpAbortCountGet			( NA_DgAbortPacketsType *pNaDgAbortPackets );
EXTFUNC void					CD_Init 					( AB_ParamType nParam );

#define CD_LookupTransportRecord( iTransport )	( ( ( iTransport & CD_s.sRadioactive.iTransportMask ) - 1 ) > CD_LAST_TRANSPORTS ) ? NULL : CD_s.sTransRecInfo[ ( ( iTransport ) & CD_s.sRadioactive.iTransportMask ) - 1 ].apTransportRecords

#endif

