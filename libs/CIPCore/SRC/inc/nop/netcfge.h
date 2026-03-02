/****************************************************************************
**
** File Name
** ---------
**
** NetCfgE.h
**
*****************************************************************************
**
** Description
** -----------
**
** User environment definition for cip core
**
*****************************************************************************
*/
/****************************************************************************
**
** (C)	Copyright OMRON Corporation 2001 : All Rights Reserved
**
*****************************************************************************
*/
#ifndef EIPCFG_H
#define EIPCFG_H

/* #include "OsResource_ID.h" */

/* OC. Tahara */
/****************************************************************************
**
** CIP resources
**
*****************************************************************************
*/
#define	CIP_CLASS_1_CONNECTIONS		256
#define	CIP_CLASS_3_CONNECTIONS		128
#define	CIP_TOTAL_CONNECTIONS		( CIP_CLASS_1_CONNECTIONS + CIP_CLASS_3_CONNECTIONS )

#define	CIP_UCMM_SERVER_RESOURCES	32
#define	CIP_UCMM_CLIENT_RESOURCES	32
#define	CIP_UCMM_TOTAL_RESOURCES	( CIP_UCMM_SERVER_RESOURCES + CIP_UCMM_CLIENT_RESOURCES )
/* OC. Tahara */

/****************************************************************************
**
** for Sumsung Spec
**
*****************************************************************************
*/
#define	ENABLE_SAMSUNG_SPEC		/* Permit route path to CPU in Class1 Forward Open */
								/*	/ Large Forward Open / Forward Close		   */


/****************************************************************************
**
** ID (identity) section
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
**
** Default id.
**
**---------------------------------------------------------------------------
*/
#define ID_DEF_VENDOR				47
#define ID_DEF_PRODUCT_TYPE 		0
#define ID_DEF_PRODUCT_CODE 		0
#define ID_DEF_MAJOR_REVISION		0
#define ID_DEF_MINOR_REVISION		0
#define ID_DEF_SERIAL_NUMBER		0
#define ID_DEF_PRODUCT_NAME_LEN 	0
#define ID_DEF_PRODUCT_NAME 		""

#define ID_USE_GET_IDENTITY

/****************************************************************************
**
** TN (Tag name server) section
**
*****************************************************************************
*/
#define TN_USE_SERVICE

#define TN_MAX_INSTANCES				CIP_CLASS_1_CONNECTIONS		/* OC. Tahara */

#define TN_SYMBOL_SIZE_MAX_BYTE 		128
#define TN_SYMBOL_REGIST_MAX_BYTE		256

#define TN_HASH_SIZE					20
#define TN_HASH_MULTIPLIER_1ST			53
#define TN_HASH_MULTIPLIER_2ND			29

#undef	TN_USE_CF
#undef	TN_USE_ACCESS_RIGHT
#undef	TN_USE_QUERY

#define TN_NV_WORK_RAM_SIZE_BYTE		56000

/****************************************************************************
**
** SY (assembly) section
**
*****************************************************************************
*/
#define SY_USE_SERVICE

/* OC. Tahara */
#define SY_MAX_INSTANCE 				CIP_CLASS_1_CONNECTIONS
#define SY_MAX_CONNECTIONS				CIP_CLASS_1_CONNECTIONS
/* OC. Tahara */

#define SY_MAX_MEMBERS					8	/* Max 8	*/
#define SY_MAX_MEMBER_PATH_SIZE 		8	/* in Byte	*/

#define SY_MAX_REG_ERROR_CODE			32

/****************************************************************************
**
** BF (buffer fragment mapper) section
**
*****************************************************************************
*/
#define BF_USE_SERVICE

/****************************************************************************
**
** CM (connection manager) section
**
*****************************************************************************
*/
#define CM_USE_LARGE_FOPEN
#undef CM_USE_IO_BRIDGE

/* OC. Tahara */
#define	CM_CLASS_1_CONNECTIONS			CIP_CLASS_1_CONNECTIONS
#define	CM_CLASS_3_CONNECTIONS			CIP_CLASS_3_CONNECTIONS
#define	CM_MAX_CONNECTIONS				( CM_CLASS_1_CONNECTIONS + CM_CLASS_3_CONNECTIONS )

#define	CM_MAX_UCMM_SERVER_RESOURCES	CIP_UCMM_SERVER_RESOURCES
#define	CM_MAX_UCMM_CLIENT_RESOURCES	CIP_UCMM_CLIENT_RESOURCES
/* OC. Tahara */

/****************************************************************************
**
** CC (connection configuration) section
**
*****************************************************************************
*/
#define CC_USE_SERVICE

#define CC_MAX_INSTANCES				CIP_CLASS_1_CONNECTIONS		/* OC. Tahara */
#define CC_INSTANCE_REC_SIZE			510

/****************************************************************************
**
** MR (message router) section
**
*****************************************************************************
*/
#define MR_USER_OBJECTS 				20
#define MR_CORE_OBJECTS 				15

#define MR_MAX_SERVICE_TRANS_RECS		69

/****************************************************************************
**
** NA (application interface services) section
**
*****************************************************************************
*/
#define NA_USE_C3_INDICATE
#define NA_CIPCORE_PANIC_CODE			0xFFFFFFFE

/****************************************************************************
**
** CD (communication driver) configuration
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
**
** Supported Communication Device Objects.
**
**---------------------------------------------------------------------------
*/
#undef	CD_SM_OBJECTS		/* Include ControlNet Objs			*/
#define CD_PC_OBJECTS		/* Include PC21Bus Backplane Objs	*/
#define CD_EN_OBJECTS		/* Include Ethernet Objs			*/
#undef	CD_SL_OBJECTS		/* Include Serial Objs				*/
#undef	CD_GN_OBJECTS		/* Include General Objs 			*/

#define CD_INIT_START_SM			FALSE
#define CD_INIT_START_PC			TRUE
#define CD_INIT_START_EN			FALSE
#define CD_INIT_START_SL			FALSE
#define CD_INIT_START_GN			FALSE

#define CD_CONTROLNET_PORT			0
#define CD_PC21BUS_PORT 			1
#define CD_ETHERNET_PORT			2
#define CD_SERIAL_USB_PORT			0
#define CD_SERIAL_232_PORT			0
#define CD_GENERAL_PORT 			0

#define CD_LAST_PORT				CD_ETHERNET_PORT
#define CD_DEFAULT_PORT 			CD_PC21BUS_PORT
#define CD_RESET_WAIT_PORT			CD_ETHERNET_PORT

#define CD_CONTROLNET_TYPE			3
#define CD_PC21BUS_TYPE 			128
#define CD_ETHERNET_TYPE			4
#define CD_SERIAL_USB_TYPE			129
#define CD_SERIAL_232_TYPE			130
#define CD_DEVICENET_TYPE			5

#define CD_CONTROLNET_NAME			"ControlNet"
#define CD_PC21BUS_NAME 			"CS1Bus"
#define CD_ETHERNET_NAME			"Ethernet"
#define CD_SERIAL_USB_NAME			"USB"
#define CD_SERIAL_232_NAME			"Serial"
#define CD_DEVICENET_NAME			"DeviceNet"

#define CD_CONTROLNET_NAME_SIZE 	10
#define CD_PC21BUS_NAME_SIZE		6
#define CD_ETHERNET_NAME_SIZE		8
#define CD_SERIAL_USB_NAME_SIZE 	3
#define CD_SERIAL_232_NAME_SIZE 	6
#define CD_DEVICENET_NAME_SIZE		9

#define CD_CONTROLNET_CLASS 		0xF0
#define CD_PC21BUS_CLASS			0xC5
#define CD_ETHERNET_CLASS			0xF5
#define CD_SERIAL_USB_CLASS 		0xC6
#define CD_SERIAL_232_CLASS 		0xC7
#define CD_GENERAL_CLASS			0x03

#define CD_PORT_OBJ_PATH_SIZE		4

/*---------------------------------------------------------------------------
**
** Lower bound on the unconnected transmit retry timeout. (in ms)
**
**---------------------------------------------------------------------------
*/
#define CD_CONTROLNET_MIN_LINK_TIMEOUT		100L
#define CD_PC21BUS_MIN_LINK_TIMEOUT 		5000L
#define CD_ETHERNET_MIN_LINK_TIMEOUT		5000L
#define CD_SERIAL_MIN_LINK_TIMEOUT			5000L
#define CD_GENERAL_MIN_LINK_TIMEOUT 		4500L

#define CN_UCMM_RETRY_LIMIT 				3
#define PC_UCMM_RETRY_LIMIT 				1
#define EN_UCMM_RETRY_LIMIT 				1
#define SL_UCMM_RETRY_LIMIT 				1
#define GN_UCMM_RETRY_LIMIT 				1

#define CD_PC21BUS_FORWARD_REQ_TIMEOUT		5000L
#define CD_ETHERNET_FORWARD_REQ_TIMEOUT 	5000L
#define CD_SERIAL_FORWARD_REQ_TIMEOUT		5000L
#define CD_GENERAL_FORWARD_REQ_TIMEOUT		4500L

#define CD_PC21BUS_RESET_WAIT_TIMEOUT		1000L
#define CD_ETHERNET_RESET_WAIT_TIMEOUT		1000L
#define CD_SERIAL_RESET_WAIT_TIMEOUT		1000L
#define CD_GENERAL_RESET_WAIT_TIMEOUT		1000L

#define CD_MAX_UCMM_TIMEOUT 				5000L

/*---------------------------------------------------------------------------
**
** Max number of class 0,1 and class 3 connections allowed.
** These numbers are used to define the number of transports allowed
** at any given time.
**
**---------------------------------------------------------------------------
*/
#undef	CD_USE_CLASS_0
#define CD_USE_CLASS_1

#undef	CD_C0_ENDPOINT
#define CD_C1_ENDPOINT

#undef	CD_C0_BRIDGE
#undef	CD_C1_BRIDGE

/*
**	These macros define Run/Idle notification format in target mode.
**	If both of these macro is invalid, the format will be "Modeless format".
**	Do not define both of these macros.
*/
#undef	CD_USE_RUN_IDLE_HEADER
#undef	CD_USE_ZERO_LENGTH_FORMAT

/* OC. Tahara */
#define CD_NUM_CLASS_1					CIP_CLASS_1_CONNECTIONS
#define CD_NUM_CLASS_3					CIP_CLASS_3_CONNECTIONS
#define CD_NUM_CONNECTIONS				( ( CD_NUM_CLASS_1 << 1 ) + CD_NUM_CLASS_3 )
/* OC. Tahara */

#define CD_CN_GEN_TAG_MAX				127
#define CD_PC_GEN_TAG_MAX				CD_NUM_CONNECTIONS
#define CD_EN_GEN_TAG_MAX				CD_NUM_CONNECTIONS
#define CD_SL_GEN_TAG_MAX				127
#define CD_GN_GEN_TAG_MAX				0

/*---------------------------------------------------------------------------
**
** Maximum data size.
**
**---------------------------------------------------------------------------
*/
#define CD_MAC_HEADER_SIZE				8

#define CD_MAX_SCHEDULED_BAND_SIZE		476
#define CD_MAX_SCHEDULED_DATA_SIZE	   1470
#define CD_MAX_UNSCHEDULED_DATA_SIZE	502

/*---------------------------------------------------------------------------
**
** ControlNet communication driver configuration.
**
**---------------------------------------------------------------------------
*/
#define SM_USE_IFTAG
#define SM_MAX_IFTAG					2
#define SM_MAX_IF_MESSAGE_QUEUE 		25

/*---------------------------------------------------------------------------
**
** PC21BUS communication driver configuration.
**
**---------------------------------------------------------------------------
*/
#define PC_CD_MESSAGE_ID				0x00
#define PC_CD_MESSAGE_POOL				0xFFFF

/*---------------------------------------------------------------------------
**
** Serial communication driver configuration.
**
**---------------------------------------------------------------------------
*/
#define SL_CD_MESSAGE_ID				0x0002
#define SL_CD_MESSAGE_POOL				0xFFFF

#define SL_CD_MAX_PORT					2
#define SL_CD_PORT_USB					0
#define SL_CD_PORT_RS232C				1

/*---------------------------------------------------------------------------
**
** Ethernet communication driver configuration.
**
**---------------------------------------------------------------------------
*/
#define EN_TCP_MAX_HOSTNAME_LENGTH		64
#define EN_TCP_MAX_DOMAINNAME_LENGTH	48

/* OC. Tahara */
#define EN_MAX_TCP_SOCKETS				( CIP_TOTAL_CONNECTIONS + CIP_UCMM_TOTAL_RESOURCES )
#define EN_MAX_INCOMING_CONNECTIONS 	( EN_MAX_TCP_SOCKETS - 5 )
#define EN_MAX_OUTGOING_CONNECTIONS 	( EN_MAX_TCP_SOCKETS - 5 )
/* OC. Tahara */

#define EN_USE_CLASS_1
#define EN_USE_REAL_UDP

#define EN_C1DATASIZE_OFFSET_BYTE		58
#define EN_C1SEQUENCE_OFFSET_BYTE		60
#define EN_C1SEQUENCE_OFFSET_WORD		30
#define EN_TX_WAIT_CHECK_OFFSET_WORD	22
#define EN_REAL_HEADER_BYTE 			62			/* Ethernet Header		: 14 +			*/
													/* IP Header			: 20 +			*/
													/* UDP Header			:  8 +			*/
													/* ENCAP Header 		: 18 +			*/
													/* C1 Sequence count	:  2			*/

#ifdef	EN_USE_REAL_UDP
#define ER_TX_RATE_TICK_TIME			500L		/* 500us	*/
#else
#define ER_TX_RATE_TICK_TIME			1000L		/* 1ms		*/
#endif
#define	ER_TX_MAX_RATE_TIME				10000000	/* 10s 		*/

#define EI_MAX_IP_LIST					512

/****************************************************************************
**
** UM (Unconnected Message Manager UCMM) configuration
**
*****************************************************************************
*/
/* OC. Tahara */
#define UM_UCMM_MAX_CLIENT_TRANS_RECS	CIP_UCMM_CLIENT_RESOURCES
#define UM_UCMM_MAX_SERVER_TRANS_RECS	CIP_UCMM_SERVER_RESOURCES
#define UM_UCMM_MAX_TRANS_RECS			( CIP_UCMM_SERVER_RESOURCES + CIP_UCMM_CLIENT_RESOURCES )
/* OC. Tahara */

#define UM_CI_TRANS_REC_MASK		0x03ff		/* UCMM transaction rec num mask   */
#define UM_CI_SEQ_NO_INCR			0x0400		/* UCMM sequence num incr value    */

#define UM_LC_TRANS_REC_MASK		0x001f		/* UCMM transaction rec num mask   */
#define UM_LC_SEQ_NO_INCR			0x0020		/* UCMM sequence num incr value    */

/****************************************************************************
**
** Diagnostic counter configuration
**
*****************************************************************************
*/
#undef UM_USE_DIAGNOSTIC
#undef PC_USE_DIAGNOSTIC
#undef SM_USE_DIAGNOSTIC

/****************************************************************************
**
** GS (General Services) configuration
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
**
** Watch dog refresh
**
**---------------------------------------------------------------------------
*/
#define GS_WDT_USE

/*---------------------------------------------------------------------------
**
** Timer Trigger
**
**---------------------------------------------------------------------------
*/
#define	GS_USE_APP_TIMER_TRIGGER

/*---------------------------------------------------------------------------
**
** Enable plural timeout connection notifications
**
**---------------------------------------------------------------------------
*/

#define	ENABLE_PLURAL_TIMEOUT_NOTIFICATIONS

/*---------------------------------------------------------------------------
**
** Definition of General Services Heap and Fault Sizes
**
**---------------------------------------------------------------------------
*/
#define GS_TOTAL_HEAP_SIZE				681L*1024L	/* Static=117*1024L 				*/

#define GS_HEAP_MIN_BLK_SIZE			16			/* size of smallest heap block		*/
#define GS_HEAP_MAX_BLK_SIZE			1584		/* size of max block (in bytes) 	*/
#define GS_HEAP_MAX_CAPACITIES			616

#define GS_HEAP_NUM_PARTITIONS			6			/* num of memory heap partitions	*/

/* 323296 Byte */
#define GS_PARTITION_SIZES				16,   32,	64,  128,  592, 1584
#define GS_PARTITION_CAPACITIES 	   552, 1072,  552,  552,  616,   40
#define GS_PARTITION_THROTTLES			 1,    1,	 1,    1,	 1,    1

/*---------------------------------------------------------------------------
**
** Definition of debug options
**
**---------------------------------------------------------------------------
*/
#undef	GS_DEB_HEAP_ALLOC
#undef	GS_DEB_EM_WRITE_LOG
#undef	GS_DEB_HEAP_FILCHK
#undef	GS_DEB_HEAP_PRTCHK

/* #define	GS_EM_WRITE_ADDRESS		( 0xa8030000 ) */

/****************************************************************************
**
** OE (operating environment) configuration
**
*****************************************************************************
*/
/*---------------------------------------------------------------------------
**
** Timer tick source & speed (in ms).
**
**---------------------------------------------------------------------------
*/
#define CIP_OS_SYSTEM_CLOCK 			1
#define CIP_TIMER_TICK_PRIOD			10

/*---------------------------------------------------------------------------
**
** Interrupt mask level.
**
**---------------------------------------------------------------------------
*/
#define CIP_INT_MASK_LEVEL				15

/*---------------------------------------------------------------------------
**
** Task IDs
**
**---------------------------------------------------------------------------
*/
#define CIP_TID_NV						TSKID_CIP_NV		/* Non-Volatile Service 				*/
#define CIP_TID_NA_SRV					TSKID_CIP_NASRV 	/* Core server interface service		*/
#define CIP_TID_NA						TSKID_CIP_NA		/* Core application interface service	*/
#define CIP_TID_NA_API					TSKID_CIP_NAAPI 	/* Core API service 					*/

#define CIP_TID_GS_TIMER				TSKID_CIP_GSTIM 	/* Timer service						*/
#define CIP_TID_PT						TSKID_CIP_PT		/* Port Object							*/
#define CIP_TID_MR						TSKID_CIP_MR		/* Message Router Object				*/

#ifdef TN_USE_SERVICE
#define CIP_TID_TN						TSKID_CIP_TN		/* Tag name server Object				*/
#endif

#define CIP_TID_UM						TSKID_CIP_UM		/* UCMM processing						*/
#define CIP_TID_ID						TSKID_CIP_ID		/* Identity Object						*/
#define CIP_TID_CM						TSKID_CIP_CM		/* Connection Manager Object			*/

#ifdef SY_USE_SERVICE
#define CIP_TID_SY						TSKID_CIP_SY		/* Assembly Object						*/
#endif

#ifdef CC_USE_SERVICE
#define CIP_TID_CC						TSKID_CIP_CC		/* Connection Config/Scheduling Object	*/
#endif

#ifdef CD_PC_OBJECTS
#define CIP_TID_PC_CD_CONFIG			TSKID_CIP_PCCFG 	/* PC21Bus Backplane CD Configuration	*/
#define CIP_TID_PC_CD_TX_UNSCH			TSKID_CIP_PCTX		/* PC21Bus Backplane CD TX Unscheduled	*/
#define CIP_TID_PC_CD_RX_UNSCH			TSKID_CIP_PCRX		/* PC21Bus Backplane CD RX Unscheduled	*/
#endif

#ifdef CD_SL_OBJECTS
#define CIP_TID_SL_CD_CONFIG								/* Serial CD Configuration				*/
#define CIP_TID_SL_CD_TX_UNSCH								/* Serial CD TX Unscheduled 			*/
#define CIP_TID_SL_CD_RX_UNSCH								/* Serial CD RX Unscheduled 			*/
#endif

#ifdef CD_SM_OBJECTS
#define CIP_TID_SM_CD_CONFIG								/* ControlNet CD Configuration			*/
#define CIP_TID_SM_CD_TX_UNSCH								/* ControlNet CD TX Unscheduled 		*/
#define CIP_TID_KP_SEQ										/* Keeper Object Sequence Task			*/
#define CIP_TID_KP_MSG										/* Keeper Object Message Task			*/
#define CIP_TID_SM_PARSER									/* SMAC ASIC Receive Parser 			*/
#define CIP_TID_SM_STATE									/* SMAC ASIC CNet Object				*/
#define CIP_TID_SM_TX_SCH									/* SMAC ASIC Scheduled Transmission 	*/
#define CIP_TID_CN											/* ControlNet Object					*/
#define CIP_TID_SM_CD_STREAM_B								/* ControlNet CD Stream B Submit		*/
#define CIP_TID_SM_CD_STREAM_C								/* ControlNet CD Stream C Submit		*/
#ifdef SM_USE_IFTAG
#define CIP_TID_SM_IF										/* ControlNet CD Multi Protocol I/F 	*/
#endif
#endif

#ifdef CD_GN_OBJECTS
#define CIP_TID_GN_CD_CONFIG								/* General CD Configuration   			*/
#define CIP_TID_GN_CD_TX_UNSCH								/* General CD TX Unscheduled  			*/
#define CIP_TID_GN_CD_RX_UNSCH								/* General CD RX Unscheduled  			*/
#endif

#ifdef CD_EN_OBJECTS
#define CIP_TID_EN_CD_UDP_RECV			TSKID_CIP_ENRCV 	/* Ethernet CD Encap UDP Receive		*/
#define CIP_TID_EN_CD_UDP_SEND			TSKID_CIP_ENSND 	/* Ethernet CD Encap UDP Send			*/
#define CIP_TID_EN_CD_CONFIG			TSKID_CIP_ENCFG 	/* Ethernet CD Configuration			*/
#define CIP_TID_EN_CD_TX_UNSCH			TSKID_CIP_ENTXUNS	/* Ethernet CD TX Unscheduled			*/
#define CIP_TID_EN_CD_PASSIVE_WAIT		TSKID_CIP_ENPASW	/* Ethernet CD Encap Msg Passive Wait	*/
#define CIP_TID_EN_CD_OUTGOING			TSKID_CIP_ENOUTG	/* Ethernet CD Encap Msg Outgoing		*/
#define CIP_TID_TP						TSKID_CIP_TP		/* TCP/IP Interface Object				*/
#define CIP_TID_EL						TSKID_CIP_EL		/* Ethernet link Object 				*/
#define CIP_TID_EI						TSKID_CIP_EI		/* Ethernet list identity Object		*/
#define CIP_TID_EV						TSKID_CIP_EV		/* Ethernet non-volatile storage util	*/
#ifdef EN_USE_CLASS_1
#define CIP_TID_ER						TSKID_CIP_ER		/* Ethernet realtime driver Object		*/
#ifdef EN_USE_REAL_UDP
#define CIP_TID_EN_CD_CLASS1_SEND		TSKID_CIP_C1RPI 	/* Ethernet CD Class1 RPI Send			*/
#else
#define CIP_TID_EN_CD_CLASS1_RECV							/* Ethernet CD Class1 UDP Receive		*/
#define CIP_TID_EN_CD_CLASS1_SEND							/* Ethernet CD Class1 RPI Send			*/
#endif
#endif
#define CIP_TID_EN_CD_ENCAP_RECV		TSKID_CIP_ENMRCV	/* Ethernet CD Encap Msg Receive
															 ( + EN_MAX_TCP_SOCKETS )			*/
#define CIP_TID_EN_CD_ENCAP_SEND		TSKID_CIP_ENMSND	/* Ethernet CD Encap Msg Send
															 ( + EN_MAX_TCP_SOCKETS )			*/
#endif


/*---------------------------------------------------------------------------
**
** Task Stack Size ( Byte )
**
**---------------------------------------------------------------------------
*/
#define CIP_STK_NV						1536	/* Non-Volatile Service 				*/
#define CIP_STK_NA_SRV					1536	/* Core server interface service		*/
#define CIP_STK_NA						4604	/* Core application interface service	*/
#define CIP_STK_NA_API					1536	/* Core API service 					*/

#define CIP_STK_GS_TIMER				1536	/* Timer service						*/
#define CIP_STK_PT						1536	/* Port Object							*/
#define CIP_STK_MR						1536	/* Message Router Object				*/

#ifdef TN_USE_SERVICE
#define CIP_STK_TN						1536	/* Tag name server Object				*/
#endif

#define CIP_STK_UM						1536	/* UCMM processing						*/
#define CIP_STK_ID						1536	/* Identity Object						*/
#define CIP_STK_CM						4604	/* Connection Manager Object			*/

#ifdef SY_USE_SERVICE
#define CIP_STK_SY						4604	/* Assembly Object						*/
#endif

#ifdef CC_USE_SERVICE
#define CIP_STK_CC						4604	/* Connection Config/Scheduling Object	*/
#endif

#ifdef CD_PC_OBJECTS
#define CIP_STK_PC_CD_CONFIG			1536	/* PC21Bus Backplane CD Configuration	*/
#define CIP_STK_PC_CD_TX_UNSCH			1536	/* PC21Bus Backplane CD TX Unscheduled	*/
#define CIP_STK_PC_CD_RX_UNSCH			1536	/* PC21Bus Backplane CD RX Unscheduled	*/
#endif

#ifdef CD_SL_OBJECTS
#define CIP_STK_SL_CD_CONFIG					/* Serial CD Configuration				*/
#define CIP_STK_SL_CD_TX_UNSCH					/* Serial CD TX Unscheduled 			*/
#define CIP_STK_SL_CD_RX_UNSCH					/* Serial CD RX Unscheduled 			*/
#endif

#ifdef CD_SM_OBJECTS
#define CIP_STK_SM_CD_CONFIG					/* ControlNet CD Configuration			*/
#define CIP_STK_SM_CD_TX_UNSCH					/* ControlNet CD TX Unscheduled 		*/
#define CIP_STK_KP_SEQ							/* Keeper Object Sequence Task			*/
#define CIP_STK_KP_MSG							/* Keeper Object Message Task			*/
#define CIP_STK_SM_PARSER						/* SMAC ASIC Receive Parser 			*/
#define CIP_STK_SM_STATE						/* SMAC ASIC CNet Object				*/
#define CIP_STK_SM_TX_SCH						/* SMAC ASIC Scheduled Transmission 	*/
#define CIP_STK_CN								/* ControlNet Object					*/
#define CIP_STK_SM_CD_STREAM_B					/* ControlNet CD Stream B Submit		*/
#define CIP_STK_SM_CD_STREAM_C					/* ControlNet CD Stream C Submit		*/
#ifdef SM_USE_IFTAG
#define CIP_STK_SM_IF							/* ControlNet CD Multi Protocol I/F 	*/
#endif
#endif

#ifdef CD_GN_OBJECTS
#define CIP_STK_GN_CD_CONFIG		   		 	/* General CD Configuration   			*/
#define CIP_STK_GN_CD_TX_UNSCH					/* General CD TX Unscheduled  			*/
#define CIP_STK_GN_CD_RX_UNSCH					/* General CD RX Unscheduled  			*/
#endif

#ifdef CD_EN_OBJECTS
#define CIP_STK_EN_CD_UDP_RECV			1532	/* Ethernet CD Encap UDP Receive		*/
#define CIP_STK_EN_CD_UDP_SEND			1532	/* Ethernet CD Encap UDP Send			*/
#define CIP_STK_EN_CD_CONFIG			1532	/* Ethernet CD Configuration			*/
#define CIP_STK_EN_CD_TX_UNSCH			1532	/* Ethernet CD TX Unscheduled			*/
#define CIP_STK_EN_CD_PASSIVE_WAIT		1532	/* Ethernet CD Encap Msg Passive Wait	*/
#define CIP_STK_EN_CD_OUTGOING			1532	/* Ethernet CD Encap Msg Outgoing		*/
#define CIP_STK_TP						1536	/* TCP/IP Interface 					*/
#define CIP_STK_EL						1536	/* Ethernet link						*/
#define CIP_STK_EI						1536	/* Ethernet list identity				*/
#define CIP_STK_EV						1536	/* Ethernet non-volatile storage util	*/
#ifdef EN_USE_CLASS_1
#define CIP_STK_ER						1536	/* Ethernet realtime driver 			*/
#ifdef EN_USE_REAL_UDP
#define CIP_STK_EN_CD_CLASS1_SEND		1532	/* Ethernet CD Class1 RPI Send			*/
#else
#define CIP_STK_EN_CD_CLASS1_RECV				/* Ethernet CD Class1 UDP Receive		*/
#define CIP_STK_EN_CD_CLASS1_SEND				/* Ethernet CD Class1 RPI Send			*/
#endif
#endif
#define CIP_STK_EN_CD_ENCAP_RECV		1532	/* Ethernet CD Encap Msg Receive		*/
#define CIP_STK_EN_CD_ENCAP_SEND		1532	/* Ethernet CD Encap Msg Send			*/
#endif

/*---------------------------------------------------------------------------
**
** Task priorities
**
**---------------------------------------------------------------------------
*/
#define PRI_BASE_C0		TSKPRI_CIP_BASE_C0		/* Critical section 					*/
#define PRI_BASE_C1 	TSKPRI_CIP_BASE_C1		/* Driver level 						*/
#define PRI_BASE_C2 	TSKPRI_CIP_BASE_C2		/* Utility level						*/
#define PRI_BASE_C3 	TSKPRI_CIP_BASE_C3		/* Application interface level			*/
#define PRI_BASE_C4 	TSKPRI_CIP_BASE_C4		/* Local object level					*/

/*---------------------------------------------------------------------------
**
** Event IDs
**
**---------------------------------------------------------------------------
*/
/*
** Interrupt Flag
*/
#ifdef CD_SM_OBJECTS
#define CIP_EID_KP_SEQ_WAIT
#define CIP_EID_KP_MSG_WAIT
#define CIP_EID_SM_SCREENER
#define CIP_EID_SM_TONE
#define CIP_EID_SM_SELFTEST
#define CIP_EID_SM_RX_AVAIL
#define CIP_EID_SM_TX_AVAIL
#define CIP_EID_SM_TMINUS_DONE
#endif

/*
** Message queue
*/
#ifdef CD_SM_OBJECTS
#define CIP_EID_SM_CD_TX_UNSCH_QUEUE
#define CIP_EID_SM_CD_CONFIG_QUEUE
#endif

#ifdef CD_PC_OBJECTS
#define CIP_EID_PC_CD_TX_UNSCH_QUEUE		FLGID_CIP_PC_CD_TX_UNSCH_QUE
#define CIP_EID_PC_CD_CONFIG_QUEUE			FLGID_CIP_PC_CD_CFG_QUE
#endif

#ifdef CD_SL_OBJECTS
#define CIP_EID_SL_CD_TX_UNSCH_QUEUE
#define CIP_EID_SL_CD_CONFIG_QUEUE
#endif

#ifdef CD_GN_OBJECTS
#define CIP_EID_GN_CD_TX_UNSCH_QUEUE
#define CIP_EID_GN_CD_CONFIG_QUEUE
#endif

#ifdef CD_EN_OBJECTS
#define CIP_EID_EN_CD_TX_UNSCH_QUEUE		FLGID_CIP_EN_CD_TX_UNSCH_QUE
#define CIP_EID_EN_CD_CONFIG_QUEUE			FLGID_CIP_EN_CD_CFG_QUE
#ifdef EN_USE_CLASS_1
#ifdef EN_USE_REAL_UDP
#define CIP_EID_EN_CD_RPI_TX				FLGID_CIP_EN_CD_RPI_TX
#endif
#endif
#endif

#define CIP_EID_MR_QUEUE					FLGID_CIP_MR_QUE

#ifdef TN_USE_SERVICE
#define CIP_EID_TN_QUEUE					FLGID_CIP_TN_QUE
#endif

#ifdef CD_SM_OBJECTS
#define CIP_EID_CN_QUEUE
#endif

#define CIP_EID_UM_QUEUE					FLGID_CIP_UM_QUE
#define CIP_EID_ID_QUEUE					FLGID_CIP_ID_QUE
#define CIP_EID_CM_QUEUE					FLGID_CIP_CM_QUE

#ifdef SY_USE_SERVICE
#define CIP_EID_SY_QUEUE					FLGID_CIP_SY_QUE
#endif

#ifdef CC_USE_SERVICE
#define CIP_EID_CC_QUEUE					FLGID_CIP_CC_QUE
#endif

#ifdef CD_SM_OBJECTS
#define CIP_EID_KP_QUEUE
#endif

#define CIP_EID_PT_QUEUE					FLGID_CIP_PT_QUE

#ifdef CD_SM_OBJECTS
#define CIP_EID_SM_STATE_QUEUE
#define CIP_EID_SM_SCH_TX_QUEUE
#define CIP_EID_SM_STOP_TUI
#define CIP_EID_SM_WRITE_TUI
#endif

#define CIP_EID_NV_QUEUE					FLGID_CIP_NV_QUE
#define CIP_EID_NA_QUEUE					FLGID_CIP_NA_QUE

/*
** Application I/F
*/
/* application response wait  */
#define CIP_EID_IR_DV_RESET_CHECK			FLGID_CIP_IR_DV_RST_CHK
#define CIP_EID_IR_DV_CONFIG_CHECK			FLGID_CIP_IR_DV_CFG_CHK
#define CIP_EID_IR_ME_OPEN					FLGID_CIP_IR_ME_OPEN
#define CIP_EID_IR_ME_OPEN_COMPLETE 		FLGID_CIP_IR_ME_OPEN_COMP
#define CIP_EID_IR_ME_CLOSE 				FLGID_CIP_IR_ME_CLOSE
#define CIP_EID_IR_ME_DATA_ACCESS			FLGID_CIP_IR_ME_DATA_ACCESS
#define CIP_EID_IR_MS_WRITE 				FLGID_CIP_IR_MS_WRITE
#define CIP_EID_IR_MS_READ					FLGID_CIP_IR_MS_READ
#define CIP_EID_IR_MS_CLEAR 				FLGID_CIP_IR_MS_CLEAR
#define CIP_EID_IR_MS_SUM_CHECK 			FLGID_CIP_IR_MS_SUM_CHK
#define CIP_EID_IR_MS_EXIST_CHECK			FLGID_CIP_IR_MS_EXIST_CHK
#define CIP_EID_IR_MS_START_PARAMETER		FLGID_CIP_IR_MS_START_PRM
#define CIP_EID_IR_MS_START_WITH_RANGE		FLGID_CIP_IR_MS_START_RANGE
#define CIP_EID_IR_MS_END_PARAMETER 		FLGID_CIP_IR_MS_END_PRM
#define CIP_EID_IR_MS_WRITE_DATA_BLOCK		FLGID_CIP_IR_MS_WR_DATA_BLK
#define CIP_EID_IR_MS_READ_DATA_BLOCK		FLGID_CIP_IR_MS_RD_DATA_BLK
#define CIP_EID_IR_MS_ABORT 				FLGID_CIP_IR_MS_ABORT
#define CIP_EID_IR_ST_DEVICE_STS_GET		FLGID_CIP_IR_ST_DEV_STS_GET
#define CIP_EID_IR_UM_HANDLE_CHECK			FLGID_CIP_IR_UM_HDL_CHK
#define CIP_EID_IR_UM_ACCESS_CHECK			FLGID_CIP_IR_UM_ACCESS_CHK

/* core response wait  */
#define CIP_EID_CR_NA_START 				FLGID_CIP_CR_NA_START
#define CIP_EID_CR_NAM_OPEN 				FLGID_CIP_CR_NAM_OPEN
#define CIP_EID_CR_NAM_CLOSE				FLGID_CIP_CR_NAM_CLOSE
#define CIP_EID_CR_NAM_CHANGE_MAC			FLGID_CIP_CR_NAM_CHG_MAC
#define CIP_EID_CR_NAM_ADD_OBJECT			FLGID_CIP_CR_NAM_ADD_OBJ
#define CIP_EID_CR_NAM_ADD_OBJECT2			FLGID_CIP_CR_NAM_ADD_OBJ2
#define CIP_EID_CR_NAM_DEL_OBJECT			FLGID_CIP_CR_NAM_DEL_OBJ
#define CIP_EID_CR_NAM_CLEAR_PARAM			FLGID_CIP_CR_NAM_CLR_PRM
#define CIP_EID_CR_NAU_MESSAGE_SEND 		FLGID_CIP_CR_NAU_MSG_SND
#define CIP_EID_CR_NA1_START_SCAN			FLGID_CIP_CR_NA1_START_SCN
#define CIP_EID_CR_NA1_STOP_SCAN			FLGID_CIP_CR_NA1_STOP_SCN
#define CIP_EID_CR_NA1_CLOSE_CONNECT		FLGID_CIP_CR_NA1_CLOSE_CNCT
#define CIP_EID_CR_NAC_GET_MODERATOR		FLGID_CIP_CR_NAC_GET_MODERATOR
#define CIP_EID_CR_NAA_GET_ASSEMBLY_TABLE	FLGID_CIP_CR_NAA_GET_ASSEMBLY_TABLE

#ifdef CD_SM_OBJECTS
#define CIP_EID_SM_CD_STREAM_B
#define CIP_EID_SM_CD_STREAM_C
#endif

#ifdef CD_EN_OBJECTS
#define CIP_EID_TP_QUEUE					FLGID_CIP_TP_QUE
#define CIP_EID_EL_QUEUE					FLGID_CIP_EL_QUE
#define CIP_EID_EI_QUEUE					FLGID_CIP_EI_QUE
#ifdef EN_USE_CLASS_1
#define CIP_EID_ER_QUEUE					FLGID_CIP_ER_QUE
#endif
#endif

#ifdef CD_EN_OBJECTS
#define CIP_EID_EN_CD_ENCAP_RELEASE 		FLGID_CIP_EN_CD_ENCAP_RELEASE		/*	( + EN_MAX_TCP_SOCKETS )	*/
#endif

#ifdef	GS_USE_APP_TIMER_TRIGGER
#define	CIP_EID_GS_TIMER					FLGID_CIP_GS_TIMER
#endif
/*---------------------------------------------------------------------------
**
** Semaphore IDs
**
**---------------------------------------------------------------------------
*/
#define CIP_SID_NV_RESOURCE 				SEMID_CIP_NV_RESRC

#ifdef CD_EN_OBJECTS
#define CIP_SID_EN_SOCKET					SEMID_CIP_EN_SOCKET
#define CIP_SID_EV_RESOURCE 				SEMID_CIP_EV_RESRC
#define CIP_SID_ER_CURRENT_PPS				SEMID_CIP_ER_CUR_PPS
#endif

#ifdef TN_USE_SERVICE
#define CIP_SID_TN_BUFFER					SEMID_CIP_TN_BUF
#endif

#define CIP_SID_MR_ROUTING_TBL				SEMID_CIP_MR_ROT_TBL
#define CIP_SID_CD_TRANSPORT_REC			SEMID_CIP_CD_TRANS_REC

#ifdef SY_USE_SERVICE
#define CIP_SID_SY_BUFFER					SEMID_CIP_SY_BUF
#endif

#ifdef	CD_GN_OBJECTS
#define CIP_SID_CM_BRIDGE_TID
#endif

/*
** Application I/F
*/
/* core response wait  */
#define CIP_SID_CR_NAM_OPEN 				SEMID_CIP_CR_NAM_OPEN
#define CIP_SID_CR_NAM_CLOSE				SEMID_CIP_CR_NAM_CLOSE
#define CIP_SID_CR_NAM_CHANGE_MAC			SEMID_CIP_CR_NAM_CHG_MAC
#define CIP_SID_CR_NAM_ADD_OBJECT			SEMID_CIP_CR_NAM_ADD_OBJ
#define CIP_SID_CR_NAM_ADD_OBJECT2			SEMID_CIP_CR_NAM_ADD_OBJ2
#define CIP_SID_CR_NAM_DEL_OBJECT			SEMID_CIP_CR_NAM_DEL_OBJ
#define CIP_SID_CR_NAM_CLEAR_PARAM			SEMID_CIP_CR_NAM_CLR_PRM
#define CIP_SID_CR_NAU_MESSAGE_SEND 		SEMID_CIP_CR_NAU_MSG_SND
#define CIP_SID_CR_NA1_START_SCAN			SEMID_CIP_CR_NA1_START_SCN
#define CIP_SID_CR_NA1_STOP_SCAN			SEMID_CIP_CR_NA1_STOP_SCN
#define CIP_SID_CR_NA1_CLOSE_CONNECT		SEMID_CIP_CR_NA1_CLOSE_CNCT
#define CIP_SID_CR_NAC_GET_MODERATOR		SEMID_CIP_CR_NAC_GET_MODERATOR
#define CIP_SID_CR_NAA_GET_ASSEMBLY_TABLE	SEMID_CIP_CR_NAA_GET_ASSEMBLY_TABLE

/* application response wait  */
#ifdef	ID_USE_GET_IDENTITY
#define CIP_SID_IR_ST_DEVICE_STS_GET		SEMID_CIP_IR_ST_DEV_STS_GET
#endif
#define CIP_SID_IR_DV_CONFIG_CHECK			SEMID_CIP_IR_DV_CFG_CHK

/*---------------------------------------------------------------------------
**
** MailBox IDs
**
**---------------------------------------------------------------------------
*/
#define CIP_MID_NA							MBXID_CIP_NA		/* CIP core public interface service	*/
#define CIP_MID_NA_API						MBXID_CIP_NAAPI 	/* CIP API service						*/

#ifdef CD_SM_OBJECTS
#ifdef SM_USE_IFTAG
#define CIP_MID_SM_IF											/* ControlNet CD Multi Protocol I/F 	*/
#endif
#endif

#ifdef CD_PC_OBJECTS
#define CIP_MID_PC							MBXID_CIP_PC		/* PC21Bus Backplane CD Unscheduled 	*/
#endif

#ifdef CD_SL_OBJECTS
#define CIP_MID_SL												/* Serial CD Unscheduled				*/
#endif

#ifdef CD_GN_OBJECTS
#define CIP_MID_GN												/* General CD Unscheduled	  			*/
#endif

#ifdef CD_EN_OBJECTS
#define CIP_MID_EV							MBXID_CIP_EV		/* Ethernet non-volatile storage util	*/
#define CIP_MID_EN_OUT_GOING_ENCAP			MBXID_CIP_OUTEN 	/* Ethernet CD OutGoingEncap			*/
#define CIP_MID_EN_CD_UDP_SEND				MBXID_CIP_ENSND 	/* Ethernet CD UDP Send 				*/
#define CIP_MID_EN_CD_ENCAP_RECV			MBXID_CIP_ENMRCV	/* Ethernet CD Encap Msg Receive
																	( + EN_MAX_TCP_SOCKETS )			*/
#define CIP_MID_EN_CD_ENCAP_SEND			MBXID_CIP_ENMSND	/* Ethernet CD Encap Msg Send
																	( + EN_MAX_TCP_SOCKETS )			*/
#define CIP_MID_EN_CD_ENCAP_TEMP			MBXID_CIP_ENTEMP	/* Ethernet CD Encap Msg Temp
																	( + EN_MAX_TCP_SOCKETS )			*/
#endif

/*---------------------------------------------------------------------------
**
** Memory Pool IDs
**
**---------------------------------------------------------------------------
*/
#define CIP_PID_NA							MPLID_MAIL		/* CIP core public interface service	*/

#ifdef CD_SM_OBJECTS
#ifdef SM_USE_IFTAG
#define CIP_PID_SM_IF										/* ControlNet CD Multi Protocol I/F 	*/
#endif
#endif

#ifdef CD_PC_OBJECTS
#define CIP_PID_PC							MPLID_MAIL		/* PC21Bus Backplane CD Unscheduled 	*/
#endif

#ifdef CD_GN_OBJECTS
#define CIP_PID_GN											/* General CD Unscheduled	  			*/
#endif

#define CIP_MAIL_MAX_SIZE					MPLSIZE_MAIL	/* in Byte	*/

#endif


/*---------------------------------------------------------------------------
**
** Panic define
**
**---------------------------------------------------------------------------
*/
#define  PANIC_LINE __LINE__					/* Source Code Line when Panic occured */
