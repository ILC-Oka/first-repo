/****************************************************************************
**
** File Name
** ---------
**
** EN_ENCAP.H
**
*****************************************************************************
**
** Description
** -----------
**
** Ethernet Encapsulation Protocol Interfaces.
**
*****************************************************************************
*/
/****************************************************************************
**
** (C)	Copyright OMRON Corporation 2001 : All Rights Reserved
**
*****************************************************************************
*/
#ifndef EN_ENCAP
#define EN_ENCAP

#include <linux/in.h>

/****************************************************************************
**
** Constants
**
*****************************************************************************
*/
#define CIP_MAX_PACKET					CD_ETHERNET_PORT_SIZE

#define MAXHOSTNAMELEN					(100)

#define TCP_SOCKET_BUF_SIZE				6144L

#define ENET_UDP_HEADER_SIZE			42
#define ENET_SADDR_OFFSET_BYTE			26

/*
** Current revision for the protocol
*/
#define ENCAP_PROTOCOL_VERSION			(1)

/*
** Size of most named (ASCII) ENCAP objects in the protocol
*/
#define ENCAP_OBJ_NAME_SIZE 			64

/*
** Name of service field length
*/
#define ENCAP_SERVICE_NAME_LENGTH		16

/*
** Values for the COMMAND CODE field of the common header.
*/
#define ENCAP_CMD_NOOP					(0) 	/* No operation */
#define ENCAP_CMD_LISTTARGETS			(1) 	/* List Targets */
#define ENCAP_CMD_LISTSERVICES			(4) 	/* List Target Services Command */
#define ENCAP_CMD_LISTIDENTITY			(99)	/* List Identity Services Command */
#define ENCAP_CMD_LISTINTERFACES		(100)	/* List Communication Interfaces */
#define ENCAP_CMD_REGISTERSESSION		(101)	/* Register Session */
#define ENCAP_CMD_UNREGISTERSESSION 	(102)	/* Unregister Session */
#define ENCAP_CMD_SEND_RRDATA			(111)	/* Send Request/Reply Data */
#define ENCAP_CMD_SEND_UNITDATA 		(112)	/* Send Unit Data (no reply) */
#define ENCAP_CMD_INDICATESTATUS		(114)	/* Indicate Status */
#define ENCAP_CMD_CANCEL				(115)	/* Cancel Outstanding Request */

/*
** Type codes for the various objects in the protocol.
*/
#define ENCAP_OBJTYPE_TARGET			0x0001	/* Target type code */
#define ENCAP_OBJTYPE_INTERFACE 		0x0002	/* Interface (communications) type code */
#define ENCAP_OBJTYPE_DRIVER			0x0003	/* Driver type code */
#define ENCAP_OBJTYPE_CIP_IDENTITY		0x000C
#define ENCAP_OBJTYPE_SERVICE_COMM		0x0100	/* Service (communications) type code */

/*
** Bit flags for the capabilities provided by a communications service
*/
#define ENCAP_COMMSERVICE_CIP_DIRECT	(0x0020)			/* Supports CIP direct/default */
#define ENCAP_COMMSERVICE_IO_CONNECT	(0x0100)			/* Supports CIP Class 1 I/O connections */
#define ENCAP_COMMSERVICE_VERSION		(1) 				/* Communications service version */
#define ENCAP_COMMSERVICE_NAME			"Communications"	/* Name for this service */

#define ENCAP_INTERFACE_HANDLE_DIRECT	0		/* Handle for direct execution */

/*
** Define values for all the tag types.
*/
#define CPF_TAG_ADR_NULL				0			/* Null Address Tag */
#define CPF_TAG_ADR_LOCAL				0x81U		/* Local Address Tag */
#define CPF_TAG_ADR_OFFLINK 			0x82U		/* OffLink Address Tag */
#define CPF_TAG_PKT_PCCC				0x91U		/* PCCC Packet Tag */
#define CPF_TAG_ADR_CONNECTED			0xa1U		/* Connected (CIP) Address Tag */
#define CPF_TAG_ADR_SEQUENCED			0x8002U 	/* Connected (CIP) Sequenced Tag */
#define CPF_TAG_PKT_UCMM				0xb2U		/* Unconnected Messaging Packet Tag */
#define CPF_TAG_PKT_CONNECTED			0xb1U		/* Connected Messaging Packet Tag */
#define CPF_TAG_SOCKADDR_OT 			0x8000U 	/* Socket address, originator=>target */
#define CPF_TAG_SOCKADDR_TO 			0x8001U 	/* Socket address, target=>originator */

/*
** Error codes that may be in the encaph_status field of the fixed header structure
*/
#define ENCAP_E_SUCCESS 				(0L)
#define ENCAP_E_UNHANDLED_CMD			(1L)	/* Command not handled */
#define ENCAP_E_OUTOFMEM				(2L)	/* Memory not available for command*/
#define ENCAP_E_BADDATA 				(3L)	/* Poorly formed or incomplete data */

#define ENCAP_E_BAD_SESSIONID			(100L)	/* Invalid session ID */
#define ENCAP_E_BAD_LENGTH				(101L)	/* Invalid length in header */
#define ENCAP_E_UNSUPPORTED_REV 		(105L)	/* Requested protocol version not supported */
#define ENCAP_E_BAD_TARGET_ID			(106L)	/* Invalid target ID */

/*
** The following set of defines are for interim CIP multicast address assignment.
*/
#define ENCAP_SERVER_PORT				(0xaf12)
#define CLASS1_UDP_PORT 				(0x8ae)
#define CIP_STN_MCAST_BASE				0xefc00100	/* 239.192.1.0 */
#define STN_MCAST_MAX					32
#define STN_MCAST_BSHIFT				5			/* Shift for the above */
#define CIP_MCAST_HMASK 				0x000003ff

#define NRVEC							2		/* Number of read iovec entries */
#define NWVEC							8		/* Number of write iovec entries */

#define ECE_STATE_FREE					1		/* ECE entry is free (available for allocation) */
#define ECE_STATE_2MSL					2		/* ECE entry is waiting for 2 MSL (TCP/IP) */
#define ECE_STATE_LOOKUP				3		/* ECE entry is waiting for name looklup */
#define ECE_STATE_IDLE					3		/* ECE states greater than this value have an fd */
#define ECE_STATE_CONNECTING			4		/* ECE entry is allocated, connection pending */
#define ECE_STATE_CONNECTED 			5		/* ECE entry is connected, list services pending */
#define ECE_STATE_REGISTER				6		/* ECE entry waiting for register reply */
#define ECE_STATE_ACTIVE				7		/* ECE entry completed */

/*
** Type of connection is indicated by type field in the identifier
*/
#define ECE_TYPE_FREE					1		/* Matches ECE_STATE_FREE */
#define ECE_TYPE_INBOUND				2		/* Inbound connection  */
#define ECE_TYPE_OUTBOUND				3		/* Outbound connection */

/*
** Bits in the flags
*/
#define ECE_FLAG_NOSESSION				0x01	/* Don't allow sessions to be created */

/*
** Validity bit definitions for the ENCAP area in a PKTBUF.  The bits indicate which ENCAP fields have valid information.
*/
#define PKTBUF_ENCAPV_FLUSH 			0x1 	/* Message was truncated */
#define PKTBUF_ENCAPV_DT				0x2 	/* Data transfer field is valid */
#define PKTBUF_ENCAPV_OBJ				0x4 	/* Object list field is valid */
#define PKTBUF_ENCAPV_ADR				0x8 	/* CPF Address tag is valid */
#define PKTBUF_ENCAPV_PKT				0x10	/* CPF packet tag is valid */
#define PKTBUF_ENCAPV_ADD				0x20	/* Packet addendum present */

#define ECE_USE_FREE					0
#define ECE_USE_CONNECT 				1
#define ECE_USE_CLOSING 				2


#define	EN_SCH_TX_MAX_SIZE				4687	/* = 6250Byte(500μsで送信できる最大サイズ) * 0.75(マージン)  */
#define	EN_SCH_TX_IPG_SIZE				12		/* Interval Packet Gap size(Byte) */
#define	EN_SCH_TX_PREAMBLE_SIZE			8		/* Preamble size(Byte) 			  */

/* TCP Connect abort parameter */
#define	SIGCONNECTCANCEL				26
#define ENCAP_CONNECT_TIMEOUT_MARGIN	500		/* ms */


/****************************************************************************
**
** Typedefs
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
**
** en_EncapTaskInfoType
**
**---------------------------------------------------------------------------
*/
typedef struct en_EncapTaskInfoType
{
	LQ_DOUBLE_LINK_HEADER( en_EncapTaskInfoType );

	UINT16			iIndex;
	GS_TaskType 	xRecvTid;
	GS_MsgBoxType	xRecvMid;
	GS_TaskType 	xSendTid;
	GS_MsgBoxType	xSendMid;
	GS_MsgBoxType	xTempMid;
	GS_MsgBoxType	xStartMid;
	GS_EventType	xReleaseEid;
}
en_EncapTaskInfoType;

/*---------------------------------------------------------------------------
**
** Header common to all packets.  Defined as a 'C' structure to allow
** easy access to individual fields.
**
**---------------------------------------------------------------------------
*/
typedef struct	encaph
{
	UINT16	iEncaph_command;		/* Command code */
	UINT16	iEncaph_length; 		/* Total transaction length */
	UINT32	lEncaph_session;		/* Session identifier */
	UINT32	lEncaph_status; 		/* Status code */
	UINT32	alEncaph_context[ 2 ];	/* Context information */
	UINT32	lEncaph_opt;			/* Options flags */
}
ENCAPH;

#define ENCAP_HDR_SIZE	(sizeof(ENCAPH))

/*---------------------------------------------------------------------------
**
** General purpose typedef for the header that precedes a list
** of ENCAP objects.  This header consists of a count which specifies
** the number of objects in the list.  Each object in the list has
** a standard format consisting of a tag and the size of the object.
**
**---------------------------------------------------------------------------
*/
typedef struct encap_obj_list
{
	UINT16	iO_count;				/* Count of data structures to follow */
}
ENCAP_OBJ_LIST;

#define ENCAP_OBJ_LIST_SIZE 	2	/* Gets around alignment */

/*---------------------------------------------------------------------------
**
** Base structure for data structures.	Can be used to determine the type of
** data structure which follows.
**
**---------------------------------------------------------------------------
*/
typedef struct encap_obj_hdr
{
	UINT16	iObj_type;					/* Structure type code */
	UINT16	iObj_length;				/* Length of remaining structure */
}
ENCAP_OBJ_HDR;

#define ENCAP_OBJ_HDR_SIZE		4		/* Gets around alignment */

/*---------------------------------------------------------------------------
**
** Definition of a socket address.	Matches the old-style socket
** address still in use by older BSD-derived network implementations.
**
**---------------------------------------------------------------------------
*/
typedef struct encap_sockaddr
{
	INT16	iSin_family;
	INT16	iSin_port;
	UINT32	lSin_addr;
	UINT8	abSin_zero[ 8 ];
}
ENCAP_SOCKADDR;

#define ENCAP_SOCKADDR_SIZE 	16		/* For consistent lengths */

/*---------------------------------------------------------------------------
**
** Structure which provides information about the Target of an ENCAP command.
**
**---------------------------------------------------------------------------
*/
typedef struct encap_target
{
	UINT16			iS_version; 						/* Protocol version */
	UINT16			iS_flags;							/* Capability flags */
	ENCAP_SOCKADDR	s_sock; 							/* Socket address */
	UINT8			achS_name[ ENCAP_OBJ_NAME_SIZE ];	/* Server Name */
}
ENCAP_TARGET;

#define ENCAP_TARGET_SIZE sizeof(ENCAP_TARGET)

/*---------------------------------------------------------------------------
**
** The definition for a target structure.
**
**---------------------------------------------------------------------------
*/
typedef struct encap_obj_target
{
	ENCAP_OBJ_HDR	sH; 		/* Standard object header */
	ENCAP_TARGET	sS; 		/* Target information */
}
ENCAP_OBJ_TARGET;

#define ENCAP_OBJ_TARGET_SIZE	sizeof(ENCAP_OBJ_TARGET)

/*---------------------------------------------------------------------------
**
** Structure which provides information about the services supported by a target.
**
**---------------------------------------------------------------------------
*/
typedef struct encap_service
{
	UINT16	iS_version;
	UINT16	iS_flags;
	UINT8	achS_name[ ENCAP_SERVICE_NAME_LENGTH ];
}
ENCAP_SERVICE;

#define ENCAP_SERVICE_SIZE	sizeof( ENCAP_SERVICE )

/*---------------------------------------------------------------------------
**
** The definition for a service object.
**
**---------------------------------------------------------------------------
*/
typedef struct encap_obj_service
{
	ENCAP_OBJ_HDR	sH; 	  /* Standard object header */
	ENCAP_SERVICE	sS; 	  /* Service information */
}
ENCAP_OBJ_SERVICE;

#define ENCAP_OBJ_SERVICE_SIZE	sizeof( ENCAP_OBJ_SERVICE )

/*---------------------------------------------------------------------------
**
** Structure which provides information about the services supported by
** a list identity.
**
**---------------------------------------------------------------------------
*/
typedef struct encap_list_ident_data
{
	UINT16			iS_version;
	INT16			iSin_family;
	INT16			iSin_port;
	UINT8			lSin_addr[ 4 ];
	UINT8			abSin_zero[ 8 ];
	UINT16			iVendor;
	UINT16			iProductType;
	UINT16			iProductCode;
	UINT8			bMajorRevision;
	UINT8			bMinorRevision;
	UINT16			iStatus;
	UINT8			lSerialNumber[ 4 ];
/*	UINT8			bProductNameLength; */
/*	UINT8			abProductName[];	*/
/*	UINT8			bState; 			*/
}
ENCAP_LIST_IDENT_DATA;

#define ENCAP_LIST_IDENT_DATA_SIZE	sizeof( ENCAP_LIST_IDENT_DATA )

/*---------------------------------------------------------------------------
**
** The definition for a list identity service object.
**
**---------------------------------------------------------------------------
*/
typedef struct encap_list_ident_service
{
	ENCAP_OBJ_HDR			sH; 	  /* Standard object header */
	ENCAP_LIST_IDENT_DATA	sS; 	  /* Service information */
}
ENCAP_LIST_IDENT_SERVICE;

/*---------------------------------------------------------------------------
**
** Command specific data for the REGISTER SESSION command.	Request and response
** data have the same format.
**
**---------------------------------------------------------------------------
*/
typedef struct encap_rc_data
{
	UINT16	iRc_version;	   /* Requested/supported protocol revision */
	UINT16	iRc_flags;		   /* Requested/supported option flags */
}
ENCAP_RC_DATA;

#define ENCAP_RC_DATA_SIZE sizeof(ENCAP_RC_DATA)

/*---------------------------------------------------------------------------
**
** Command specific data for the data transfer commands (SEND_PACKET, etc).
**
**---------------------------------------------------------------------------
*/
typedef struct encap_dt_hdr
{
	UINT32	lDt_target; 	   /* Communications target identifier */
	UINT16	iDt_timeout;	   /* Requested timeout */
}
ENCAP_DT_HDR;

#define ENCAP_DT_HDR_SIZE		6  /* Gets around alignment */

/*---------------------------------------------------------------------------
**
** Definitions for Common Packet Format Encoding.  The data portion of a
** SendPacket command has a common general-purpose format used for
** encapsulation.  The format consists of a set of tagged fields
** preceeded by a two byte count field.  The count field indicates
** the number of tags in the packet.
** All tags have a common format header.
**
**---------------------------------------------------------------------------
*/
typedef struct cpf_tag
{
	UINT16	iTag_type;		/* Type of tag */
	UINT16	iTag_length;	/* Length of field (excludes tag) */
}
CPF_TAG;

#define CPF_TAG_SIZE	4	  /* Gets around alignment */

/*---------------------------------------------------------------------------
**
** Common Packet Format (CPF) header for CLASS 1 I/O packets.  This structure
** is a shorthand for creating/decoding the ENCAP protocol CPF format used by
** I/O.  It may need to be changed if ENCAP is ever changed or modified.
**
**---------------------------------------------------------------------------
*/
typedef struct cpfhdr
{
	UINT16	iS_count;		/* Structure count */
	UINT16	iAs_type;		/* Address structure type */
	UINT16	iAs_length; 	/* Address structure length */
	UINT16	aiAs_cid[ 2 ];	/* Address structure connection id */
	UINT16	aiAs_seq[ 2 ];	/* Address structure sequence number */
	UINT16	iDs_type;		/* Data structure type */
	UINT16	iDs_length; 	/* Data structure length */
}
CPFHDR;

/*---------------------------------------------------------------------------
**
** Define format for the currently defined and supported tag data.	These definitions
** DO NOT include the common header (type, length) which precedes each tag.
**
**---------------------------------------------------------------------------
*/
typedef struct cpf_adr_connected
{
	UINT32	lCid;			/* Connection identifier */
}
CPF_ADR_CONNECTED;

typedef struct cpf_adr_sequenced
{
	UINT32	lCid;			/* Connection identifier */
	UINT32	lSeq;			/* Connection sequence numbered */
}
CPF_ADR_SEQUENCED;

typedef struct	cpf_adr_tag
{
	CPF_TAG sTag;						/* Common Tag */
	union
	{
		UINT8				g[1];		/* Generic data */
		CPF_ADR_CONNECTED	sC; 		/* Connected address */
		CPF_ADR_SEQUENCED	sS; 		/* Sequenced address */
	}
	data;
	UINT8	pad[1];
}
CPF_ADR_TAG;

#define CPF_ADR_TAG_SIZE sizeof(CPF_ADR_TAG)

typedef struct cpf_pkt_tag
{
	CPF_TAG sTag;						/* Common Tag */
	union
	{
		UINT8	g[1];					/* Generic data */
	}
	data;
}
CPF_PKT_TAG;

#define CPF_PKT_TAG_SIZE sizeof(CPF_PKT_TAG)

typedef struct cpf_sockaddr_tag
{
	CPF_TAG 			sTag;			/* Common Tag */
	union
	{
		UINT8			g[1];			/* Generic data */
		ENCAP_SOCKADDR	sSo;
	}
	sock;
}
CPF_SOCKADDR_TAG;

#define CPF_SOCKADDR_TAG_SIZE (CPF_TAG_SIZE + ENCAP_SOCKADDR_SIZE)

/*---------------------------------------------------------------------------
**
** Structure containing the source socket address and decoded socket
** address tags that may be present in CIP Forward Open messages sent
** between connection managers.
**
**---------------------------------------------------------------------------
*/
typedef struct
{
	struct sockaddr_in	sEce_sin;	/* ENCAP session source address 		*/
	struct sockaddr_in	sReceive;	/* Socket address for receiving data	*/
	struct sockaddr_in	sTransmit;	/* Socket address for tranmitting data	*/
}
ECM_SOCK_ADDR;

/*---------------------------------------------------------------------------
**
** Format of multicast address allocation descriptor.  An IP multicast address
** is allocated whenever an CIP connection needs to PRODUCE data for
** a multicast CIP connection.
**
**---------------------------------------------------------------------------
*/
typedef struct MCAST
{
	struct sockaddr_in	sMc_addr;		/* Actual multicast address 			*/
	UINT16				iAllocNum;		/* Total allocate number 				*/
}
MCAST;

/*---------------------------------------------------------------------------
**
** multisocket multicast messaging.
**
**---------------------------------------------------------------------------
*/
typedef struct en_MulticastTblType
{
	UINT32	lConnections;		/* Number of open connections to the address */
	UINT32	lMcastAddr; 		/* Multicast address */
	INT32	lSockFd;			/* Multicast socket connection is using */
}
en_MulticastTblType;

/*---------------------------------------------------------------------------
**
** Internal handle used to identify ENCAP connection endpoints.  Every endpoint has
** a unique handle described by the structure defined below.  There are two types
** of endpoints:
**
**		1.) INBOUND    - Initiated by another node.  The other node establishes an
**						 ENCAP session by sending the RegisterClient command.
**						 Identified by the constant ECI_TYPE_INBOUND
**		2.) OUTBOUND  -  Initiated by local process.  Local task establishes an ENCAP session to
**						 another node by sending the RegisterClient command.
**						 Identified by the constant ECI_TYPE_OUTBOUND
**
** A session identifier is present in most encap messages.
**
** For OUTBOUND sessions the target of the RegisterClient command
** generates a session identifier that is meaningful to the target.
** An outbound session has a session identifier that is different
** from the connection endpoint identifier.
**
** For INBOUND sessions the session and connection endpoint identifiers are the same.
**
**---------------------------------------------------------------------------
*/
typedef union
{
	UINT32 l;					/* longword handle */
	struct
	{
		unsigned seq	: 16;	/* sequence count */
		unsigned type	: 8;	/* type of INBOUND or originator */
		unsigned idx	: 8;	/* table index for quick lookups */
	}
	u;
}
ECI;

typedef struct ECE
{
	LQ_DOUBLE_LINK_HEADER( ECE );

	UINT32					lUse;
	void					*pEceAddress;
	UINT16					iUniCount;
	BOOL8					fActTimerSet;
	BOOL8					fIn;
	INT32					lState; 		/* state of the entry							*/
	UINT32					lFlags; 		/* Generic Options Flags.						*/
	ECI 					sEid;			/* ENCAP connection endpoint id 				*/
	UINT32					lSid;			/* ENCAP session id 							*/
	struct sockaddr_in		sAddr;			/* IP address of the remote host				*/
	ECM_SOCK_ADDR			sSa;			/* decoded socket address tags					*/
	ENCAP_SERVICE			sServices;		/* Services supported by endpoint (outbound)	*/
	INT32					lSockFd;		/* fd associated with the connection			*/
	UINT32					lUnUseTime;
	en_EncapTaskInfoType	*pTaskRec;
	BOOL8					fConnection;
	UINT8					bPad[3];
	INT32					lUseCount;
	UINT32					lConnectTimeout;
	BOOL8					fBroadcast;
}
ECE;

/*---------------------------------------------------------------------------
**
** Note the following definition assumes that the driver will read the
** fixed size ENCAP header directly into the hdr field.  Therefore
** space is provided to read in the remaining fields and data of a typical
** CIP message (rounded to the next longword).
**
**---------------------------------------------------------------------------
*/
#define PKTBUF_MAX_DATA 		( ( ( ENCAP_DT_HDR_SIZE + ENCAP_OBJ_LIST_SIZE + \
									  CPF_ADR_TAG_SIZE + CPF_PKT_TAG_SIZE + CIP_MAX_PACKET +  \
									 ( 2 * ( ENCAP_OBJ_HDR_SIZE + ENCAP_SOCKADDR_SIZE ) ) ) \
									 + 3 ) & ~3 )

typedef struct PKTBUF
{
	LQ_DOUBLE_LINK_HEADER( PKTBUF );
	ECE 			sEce;			/* Copy of the original ECE 		*/
	struct
	{
		ENCAPH			sHdr;		/* ENCAP command header 			*/
		ENCAP_DT_HDR	sDt_hdr;	/* ENCAP Data Transfer header		*/
		ENCAP_OBJ_LIST	sObj_list;	/* ENCAP object list count			*/
		CPF_ADR_TAG 	sAdr_tag;	/* ENCAP address tag				*/
		CPF_PKT_TAG 	sPkt_tag;	/* ENCAP packet tag 				*/
		UINT32			lValid; 	/* Valid fields in encap area		*/
	}
	sEncap;
	INT32			lLength;		/* Length of data area				*/
	void			*pData; 		/* Pointer into packet data 		*/
	void			*pAdd;			/* Addendum pointer 				*/
	INT32			lAdd_len;		/* Addendum length					*/
	CB_ComBufType	*pCb;			/* Pointer to commbuffer			*/
	UINT8			abData[ PKTBUF_MAX_DATA ];	/* Packet data			*/
}
PKTBUF;

#define PKTBUF_TAG_HEADER_SIZE	( sizeof( PKTBUF ) - ( sizeof( LQ_QueueHeadNodeType ) + PKTBUF_MAX_DATA ) )

/* --------------- CIPCore.ini-file Setting ----------------------- */
/*
define PKTBUF_TBL_MAX			( EN_MAX_TCP_SOCKETS << 2 )
*/
/* --------------- CIPCore.ini-file Setting End ------------------- */

/*---------------------------------------------------------------------------
**
** Define the lowest level structures used to perform I/O to a socket.
** These structures are defined using I/O vectors to allow scatter/gather
** writing and reading of data.
**
**---------------------------------------------------------------------------
*/
typedef struct sock_wdesc
{
	INT32			lW_length;		   /* Total message length */
	struct iovec	*psW_iov;		   /* Pointer to first vector of message */
	INT32			lW_iovlen;		   /* Number of vector elements */
	struct iovec	asW_iovec[NWVEC];  /* Scatter/gather I/O */
}
SOCK_WDESC;

/*---------------------------------------------------------------------------
**
** ENCDCommandMessageType
**
**---------------------------------------------------------------------------
*/
typedef enum ENCDCommandMessageType
{
	SENDINCORPMESSAGE,
	SENDCOMMBUF,
	SENDSID,
	CLOSECONNECTION,
	CLOSECONNECTION_FROM_AP,
	ACTIVE_CHECK
}
ENCDCommandMessageType;

/*---------------------------------------------------------------------------
**
** EnCdMessageType
**
**---------------------------------------------------------------------------
*/
typedef struct	EnCdMessageType
{
	UINT32					lMsghead;
	ENCDCommandMessageType	Command;
	UINT32					Sid;				/* Session Id for encap connections */
	UINT32					lDestHost;			/* ptr to host/ip addr in ComBuf	*/
	union
	{
		PKTBUF				*PacketBuf; 		/* Pointer to buffer, or NULL		*/
		CD_DiscardTrrblType *pTrrbl;
	}
	pS;
	UINT32					lConnectTimeout;
	CD_ClientMessageType	sMessageType;
	UINT8					bRemainHops;
	UINT16					iPad;
}
EnCdMessageType;

/*---------------------------------------------------------------------------
**
** Generic Tag Table Entry
**
**---------------------------------------------------------------------------
*/
typedef enum en_GenTagStateType
{
	EN_GEN_TAG_STATE_UNUSE,
	EN_GEN_TAG_STATE_RESERVE,
	EN_GEN_TAG_STATE_START
}
en_GenTagStateType;

typedef struct en_TagEntryType
{
	en_GenTagStateType		eState;
	CD_TransportRecordType	*pTranRec;
	ECE 					sEce;
}
en_TagEntryType;

/*---------------------------------------------------------------------------
**
** Scheduled Transmission list entry
**
**---------------------------------------------------------------------------
*/
#ifdef EN_USE_CLASS_1
typedef struct en_SchTxListEntryType
{
	LQ_DOUBLE_LINK_HEADER( en_SchTxListEntryType );
	CD_TransportRecordType	*pTransport;	/* Pointer to transport record	 */
	UINT32					lTxRate;
	UINT32					lTxCount;
#ifndef EN_USE_REAL_UDP
	UINT8					*pbTxBuff;
#endif
	UINT16					iTxSize;
}
en_SchTxListEntryType;
#endif

/*---------------------------------------------------------------------------
**
** en_DataType
**
**---------------------------------------------------------------------------
*/
typedef struct en_DataType
{
	en_EncapTaskInfoType	*psFreeEncapTaskRecs;
	CD_DeviceLstTrrblType	*DevLstSave;
	GS_TimerType			xListWaitTimer;
	GS_TimerType			xConCheckTimer;
	UINT16					iConCheckIndex;
	UINT32					lConCheckCounter;
	BOOL8					fReqOnline;
	/* --------------- CIPCore.ini-file Setting ----------------------- */
	/*
	en_TagEntryType 		asGenTags[ CD_EN_GEN_TAG_MAX + 1 ];
	*/
	en_TagEntryType 		*asGenTags;
	/* --------------- CIPCore.ini-file Setting End ------------------- */
#ifdef EN_USE_CLASS_1
	en_SchTxListEntryType	*psActiveSchTxList;
	en_SchTxListEntryType	*psFreeSchTxList;
#endif
}
en_DataType;

/****************************************************************************
**
** Globals
**
*****************************************************************************
*/
/* --------------- CIPCore.ini-file Setting ----------------------- */
/*
extern	ECE sIncHostList[ EN_MAX_INCOMING_CONNECTIONS ];
extern	ECE sOutHostList[ EN_MAX_OUTGOING_CONNECTIONS ];
*/
extern	ECE 	*sIncHostList;
extern	ECE 	*sOutHostList;

extern en_DataType			en_s;

/* --------------- CIPCore.ini-file Setting End ------------------- */

extern	ECE	*psActiveIncHost;
extern	ECE	*psFreeIncHost;
extern	ECE	*psActiveOutHost;
extern	ECE	*psFreeOutHost;
extern	ECE sClass1Ece;

/****************************************************************************
**
** Services
**
*****************************************************************************
*/
EXTFUNC PKTBUF		*en_cd_PktbufAlloc				( void );
EXTFUNC void		en_cd_PktbufFree				( PKTBUF *psPktbuf );
EXTFUNC void		en_cd_SetSocketAddresses		( PKTBUF *msg, ECM_SOCK_ADDR *sa );
EXTFUNC MCAST		*en_cd_AllocMcastAddress		( void );
EXTFUNC void		en_cd_FreeMcastAddress			( MCAST *map );
EXTFUNC void		en_cd_CreateMcastTable			( UINT32 ipaddr, UINT32 netmask );
EXTFUNC void		en_cd_InitTargetData			( void );
EXTFUNC INT32		en_cd_PostListen				( void );
EXTFUNC void		en_cd_ListServicesRequest		( ECE *psEce );
EXTFUNC void		en_cd_timeoutHandler			( int signo );
EXTFUNC	BOOL8		en_cd_TcpConnect				( struct sockaddr_in *psF_Addr, INT32 *lSockfd, UINT32 lConnectTimeout );
EXTFUNC void		en_cd_EncapErrorReply			( ECE *psEce, PKTBUF *psPktBuf, UINT32 lValue, void *data, INT32 nDataLen );
EXTFUNC INT32		en_cd_CheckAndGetServices		( void *data, INT32 lLen, ENCAP_SERVICE *psServices );
EXTFUNC PKTBUF		*en_cd_RegisterRequest			( ECE *psEce );
EXTFUNC void		en_cd_ListServicesReceived		( ECE *psEce, PKTBUF *psPktBuf );
EXTFUNC void		en_cd_ListInterfacesReceived	( ECE *psEce, PKTBUF *psPktBuf );
EXTFUNC void		en_cd_ListTargetsReceived		( ECE *psEce, PKTBUF *psPktBuf );
EXTFUNC void		en_cd_ListIdentityReceived		( ECE *psEce, PKTBUF *psPktBuf );
EXTFUNC void		en_cd_RegisterReceived			( ECE *psEce, PKTBUF *psPktBuf );
EXTFUNC void		en_cd_ProcessEncapMsg			( ECE *psEce, PKTBUF *psPktBuf, BOOL8 fTcp );
EXTFUNC void		en_cd_UnRegisterReceived		( ECE *psEce, PKTBUF *psPktBuf );
EXTFUNC void		en_cd_DataTransferReceived		( ECE *psEce, PKTBUF *psPktBuf );
EXTFUNC void		en_cd_FormatIOV 				( PKTBUF *psMsg, SOCK_WDESC *psWriteDesc );
EXTFUNC BOOL8		en_cd_TCPSend					( INT32 lSockfd, SOCK_WDESC *psWriteDesc, INT32 *nErr, en_EncapTaskInfoType *pTaskRec );
EXTFUNC void		en_cd_UDPSend					( INT32 lSockfd, SOCK_WDESC *psWriteDesc, struct sockaddr_in *to );
EXTFUNC void		en_cd_GetSocketAddresses		( PKTBUF *psPktbuf, ECM_SOCK_ADDR *sa );
#ifdef EN_USE_CLASS_1
#ifndef EN_USE_REAL_UDP
EXTFUNC void		en_cd_ParseClass1Packet 		( PKTBUF *psPktbuf );
#endif
#endif
EXTFUNC UINT32		en_cd_ParseLpacket				( PKTBUF *psPktbuf, ECE *ece );
EXTFUNC INT32		en_cd_EncapSessionInput 		( PKTBUF *psPktBuf, ECE *psEce );
EXTFUNC ECE 		*en_AllocateEce 				( BOOL8 fIn, UINT32 *plTotalConnects );
EXTFUNC void		en_DeallocateEce				( ECE *psEce );
EXTFUNC BOOL8		en_cd_SendEceUseAndUniCheck 	( ECE *psEce );
EXTFUNC BOOL8		en_cd_SendEncapCommand			( ECE *psEce, PKTBUF *psPktBuf );
EXTFUNC void		en_cd_CloseEce					( ECE *psEce, BOOL8 fForceClose );
EXTFUNC void		en_cd_CloseEceCrit				( ECE *psEce, BOOL8 fForceClose );
EXTFUNC void   		en_cd_UmTxAbort					( UINT16 iTransID, UINT16 iExtStatus, BOOL8 fSocketOpen );
EXTFUNC BOOL8		en_ReleaseCompulsionOutGoing	( void );
EXTFUNC	ECE 		*en_cd_FindActiveOutEce			( struct sockaddr_in *sIP_Server, BOOL8 *fClosing, BOOL8 fConnection );

#ifdef EN_USE_CLASS_1
#ifdef EN_USE_REAL_UDP
EXTFUNC void		en_cd_Class1SendCmpFunc 		( void *pBuf );
EXTFUNC void		*en_cd_Class1RecvFunc			( void *pBuf );
#else
EXTFUNC TASKRETURN	en_cd_Class1RecvTask			( TASKPARAM );
#endif
#endif
EXTFUNC TASKRETURN	en_cd_UDPRecvTask				( TASKPARAM );
EXTFUNC TASKRETURN	en_cd_UDPSendTask				( TASKPARAM );
EXTFUNC TASKRETURN	en_cd_PassiveWaitTask			( TASKPARAM );
EXTFUNC TASKRETURN	en_cd_MngOutgoingEncapTask		( TASKPARAM );
EXTFUNC TASKRETURN	en_cd_EncapRecvTask 			( TASKPARAM );
EXTFUNC TASKRETURN	en_cd_EncapSendTask 			( TASKPARAM );

#endif

