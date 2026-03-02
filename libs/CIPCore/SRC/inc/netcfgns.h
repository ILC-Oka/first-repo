/****************************************************************************
**
** File Name
** ---------
**
** NetCfgNS.h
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
** (C)	Copyright OMRON Corporation 2007 : All Rights Reserved
**
*****************************************************************************
*/
#ifndef NSCFG_H
#define NSCFG_H

/****************************************************************************
**
** CIP resources
**
*****************************************************************************
*/
/* --------------- CIPCore.ini-file Setting ----------------------- */
/*
#define	CIP_CLASS_1_CONNECTIONS		0
#define	CIP_CLASS_3_CONNECTIONS		12
#define	CIP_TOTAL_CONNECTIONS		( CIP_CLASS_1_CONNECTIONS + CIP_CLASS_3_CONNECTIONS )

#define	CIP_UCMM_SERVER_RESOURCES	8
#define	CIP_UCMM_CLIENT_RESOURCES	4
#define	CIP_UCMM_TOTAL_RESOURCES	( CIP_UCMM_SERVER_RESOURCES + CIP_UCMM_CLIENT_RESOURCES )
*/
/* --------------- CIPCore.ini-file Setting End ------------------- */

/****************************************************************************
**
** for Sumsung Spec
**
*****************************************************************************
*/
#undef	ENABLE_SAMSUNG_SPEC		/* Permit route path to CPU in Class1 Forward Open */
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
/* --------------- CIPCore.ini-file Setting ----------------------- */
/*
#define ID_DEF_VENDOR				47
#define ID_DEF_PRODUCT_TYPE 		24
#define ID_DEF_PRODUCT_CODE 		0
#define ID_DEF_MAJOR_REVISION		0
#define ID_DEF_MINOR_REVISION		1
#define ID_DEF_SERIAL_NUMBER		0
#define ID_DEF_PRODUCT_NAME_LEN 	14
#define ID_DEF_PRODUCT_NAME 		"NS8-TV01B-V2-C"
*/
/* --------------- CIPCore.ini-file Setting End ------------------- */

#define ID_USE_GET_IDENTITY
#undef	ID_USE_SET_SERVICE
#undef	ID_USE_SEMAPHORE

/****************************************************************************
**
** TN (Tag name server) section
**
*****************************************************************************
*/
#undef	TN_USE_SERVICE

#define TN_MAX_INSTANCES				CIP_CLASS_1_CONNECTIONS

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
#undef	SY_USE_SERVICE

#define SY_MAX_INSTANCE 				CIP_CLASS_1_CONNECTIONS
#define SY_MAX_CONNECTIONS				CIP_CLASS_1_CONNECTIONS

#define SY_MAX_MEMBERS					8	/* Max 8	*/
#define SY_MAX_MEMBER_PATH_SIZE 		8	/* in Byte	*/

#define SY_MAX_REG_ERROR_CODE			32

/****************************************************************************
**
** BF (buffer fragment mapper) section
**
*****************************************************************************
*/
#undef BF_USE_SERVICE

/****************************************************************************
**
** CM (connection manager) section
**
*****************************************************************************
*/
#define CM_USE_LARGE_FOPEN
#undef	CM_USE_IO_BRIDGE

/* --------------- CIPCore.ini-file Setting ----------------------- */
/*
#define	CM_CLASS_1_CONNECTIONS			CIP_CLASS_1_CONNECTIONS
#define	CM_CLASS_3_CONNECTIONS			CIP_CLASS_3_CONNECTIONS
#define	CM_MAX_CONNECTIONS				( CM_CLASS_1_CONNECTIONS + CM_CLASS_3_CONNECTIONS )

#define	CM_MAX_UCMM_SERVER_RESOURCES	CIP_UCMM_SERVER_RESOURCES
#define	CM_MAX_UCMM_CLIENT_RESOURCES	CIP_UCMM_CLIENT_RESOURCES
*/
/* --------------- CIPCore.ini-file Setting End ------------------- */

/****************************************************************************
**
** CC (connection configuration) section
**
*****************************************************************************
*/
#undef CC_USE_SERVICE

#define CC_MAX_INSTANCES				CIP_CLASS_1_CONNECTIONS
#define CC_INSTANCE_REC_SIZE			510

/****************************************************************************
**
** CS (ControlNet Scheduling) section
**
*****************************************************************************
*/
#undef CS_USE_SERVICE

/****************************************************************************
**
** MR (message router) section
**
*****************************************************************************
*/
/* --------------- CIPCore.ini-file Setting ----------------------- */
/*
#define MR_USER_OBJECTS 				20
*/
/* --------------- CIPCore.ini-file Setting End ------------------- */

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
#undef	CD_PC_OBJECTS		/* Include PC21Bus Backplane Objs	*/
#define	CD_EN_OBJECTS		/* Include Ethernet Objs			*/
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
#define CD_DEFAULT_PORT 			CD_ETHERNET_PORT
#define CD_RESET_WAIT_PORT			CD_ETHERNET_PORT

#define CD_CONTROLNET_TYPE			3
#define CD_PC21BUS_TYPE 			128
#define CD_ETHERNET_TYPE			4
#define CD_SERIAL_USB_TYPE			129
#define CD_SERIAL_232_TYPE			130
#define CD_DEVICENET_TYPE			5

#define	CD_CONTROLNET_PORT_SIZE		0	/* ? */
#define	CD_PC21BUS_PORT_SIZE			0
#define	CD_ETHERNET_PORT_SIZE		1996
#define	CD_SERIAL_USB_PORT_SIZE		0
#define	CD_SERIAL_232_PORT_SIZE		0
#define	CD_DEVICENET_PORT_SIZE		0	/* ? */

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
#define CD_CONTROLNET_MIN_LINK_TIMEOUT	100L
#define CD_PC21BUS_MIN_LINK_TIMEOUT 		5000L
#define CD_ETHERNET_MIN_LINK_TIMEOUT		5000L
#define CD_SERIAL_MIN_LINK_TIMEOUT		5000L
#define CD_GENERAL_MIN_LINK_TIMEOUT 		4500L

#define CN_UCMM_RETRY_LIMIT 				3
#define PC_UCMM_RETRY_LIMIT 				1
#define EN_UCMM_RETRY_LIMIT 				1
#define SL_UCMM_RETRY_LIMIT 				1
#define GN_UCMM_RETRY_LIMIT 				1

#define CD_PC21BUS_FORWARD_REQ_TIMEOUT	5000L
#define CD_ETHERNET_FORWARD_REQ_TIMEOUT 	5000L
#define CD_SERIAL_FORWARD_REQ_TIMEOUT		5000L
#define CD_GENERAL_FORWARD_REQ_TIMEOUT	4500L

#define CD_PC21BUS_RESET_WAIT_TIMEOUT		1000L
#define CD_ETHERNET_RESET_WAIT_TIMEOUT	1000L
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
#undef	CD_USE_CLASS_1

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

/* --------------- CIPCore.ini-file Setting ----------------------- */
/*
#define CD_NUM_CLASS_1					CIP_CLASS_1_CONNECTIONS
#define CD_NUM_CLASS_3					CIP_CLASS_3_CONNECTIONS
#define CD_NUM_CONNECTIONS				( ( CD_NUM_CLASS_1 << 1 ) + CD_NUM_CLASS_3 )
#define CD_EN_GEN_TAG_MAX				CD_NUM_CONNECTIONS
*/
/* --------------- CIPCore.ini-file Setting End ------------------- */

#define CD_CN_GEN_TAG_MAX				0
#define CD_PC_GEN_TAG_MAX				0
#define CD_SL_GEN_TAG_MAX				0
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
#define EN_TCP_MAX_HOSTNAME_LENGTH	64
#define EN_TCP_MAX_DOMAINNAME_LENGTH	48

/* --------------- CIPCore.ini-file Setting ----------------------- */
/*
#define EN_MAX_INCOMING_CONNECTIONS 	4
#define EN_MAX_OUTGOING_CONNECTIONS 	8
#define EN_MAX_TCP_SOCKETS				( EN_MAX_INCOMING_CONNECTIONS + EN_MAX_OUTGOING_CONNECTIONS )
*/
/* --------------- CIPCore.ini-file Setting End ------------------- */

#undef	EN_USE_CLASS_1
#undef	EN_USE_REAL_UDP

#define EN_C1DATASIZE_OFFSET_BYTE		58
#define EN_C1SEQUENCE_OFFSET_BYTE		60
#define EN_C1SEQUENCE_OFFSET_WORD		30
#define EN_TX_WAIT_CHECK_OFFSET_WORD	22
#define EN_REAL_HEADER_BYTE 			62		/* Ethernet Header		: 14 +			*/
													/* IP Header				: 20 +			*/
													/* UDP Header				:  8 +			*/
													/* ENCAP Header 			: 18 +			*/
													/* C1 Sequence count		:  2			*/

#ifdef	EN_USE_REAL_UDP
#define ER_TX_RATE_TICK_TIME			500L		/* 500us	*/
#else
#define ER_TX_RATE_TICK_TIME			1000L		/* 1ms		*/
#endif
#define	ER_TX_MAX_RATE_TIME			10000000	/* 10s 		*/

#define EI_MAX_IP_LIST					512

#undef	EN_USE_EV_SERVICE

/****************************************************************************
**
** UM (Unconnected Message Manager UCMM) configuration
**
*****************************************************************************
*/
/* --------------- CIPCore.ini-file Setting ----------------------- */
/*
#define UM_UCMM_MAX_CLIENT_TRANS_RECS	CIP_UCMM_CLIENT_RESOURCES
#define UM_UCMM_MAX_SERVER_TRANS_RECS	CIP_UCMM_SERVER_RESOURCES
#define UM_UCMM_MAX_TRANS_RECS			( CIP_UCMM_SERVER_RESOURCES + CIP_UCMM_CLIENT_RESOURCES )
*/
/* --------------- CIPCore.ini-file Setting End ------------------- */

#define UM_CI_TRANS_REC_MASK		0x03ff		/* UCMM transaction rec num mask   */
#define UM_CI_SEQ_NO_INCR			0x0400		/* UCMM sequence num incr value    */

/* --------------- CIPCore.ini-file Setting ----------------------- */
#if 0
#define UM_LC_TRANS_REC_MASK		0x000f		/* UCMM transaction rec num mask   */
#define UM_LC_SEQ_NO_INCR			0x0010		/* UCMM sequence num incr value    */
#endif
/* --------------- CIPCore.ini-file Setting End ------------------- */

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
#undef GS_WDT_USE

/*---------------------------------------------------------------------------
**
** Timer Trigger
**
**---------------------------------------------------------------------------
*/
#undef	GS_USE_APP_TIMER_TRIGGER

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
/* --------------- CIPCore.ini-file Setting ----------------------- */
#if 0
#define GS_TOTAL_HEAP_SIZE				136L*1024L	/* Static=1*1024L 				*/

#define GS_HEAP_MIN_BLK_SIZE			32			/* size of smallest heap block	*/
#define GS_HEAP_MAX_BLK_SIZE			2032		/* size of max block (in bytes) */
#define GS_HEAP_MAX_CAPACITIES			256

#define GS_HEAP_NUM_PARTITIONS			5			/* num of memory heap partitions*/

/* 139008 Byte */
#define GS_PARTITION_SIZES				32,   64,  128,  576,  2032
#define GS_PARTITION_CAPACITIES 	   256,  128,  128,  128,	 16
#define GS_PARTITION_THROTTLES			 1,    1,	 1,    1,	  1
#endif
/* --------------- CIPCore.ini-file Setting End ------------------- */

#undef GS_DEBUG_HEAP_CHECK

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
enum
{
	CIP_TID_NV,							/* Non-Volatile Service 				*/
	CIP_TID_NA_SRV,						/* Core server interface service		*/
	CIP_TID_NA,							/* Core application interface service	*/
/*	CIP_TID_NA_API,	*/					/* Core API service 					*/

	CIP_TID_GS_TIMER,					/* Timer service						*/
	CIP_TID_PT,							/* Port Object							*/
	CIP_TID_MR,							/* Message Router Object				*/

#ifdef TN_USE_SERVICE
	CIP_TID_TN,							/* Tag name server Object				*/
#endif

	CIP_TID_UM,							/* UCMM processing						*/
	CIP_TID_ID,							/* Identity Object						*/
	CIP_TID_CM,							/* Connection Manager Object			*/

#ifdef SY_USE_SERVICE
	CIP_TID_SY,							/* Assembly Object						*/
#endif

#ifdef CC_USE_SERVICE
	CIP_TID_CC,							/* Connection Config/Scheduling Object	*/
#endif

#ifdef CD_PC_OBJECTS
	CIP_TID_PC_CD_CONFIG,				/* PC21Bus Backplane CD Configuration	*/
	CIP_TID_PC_CD_TX_UNSCH,				/* PC21Bus Backplane CD TX Unscheduled	*/
	CIP_TID_PC_CD_RX_UNSCH,				/* PC21Bus Backplane CD RX Unscheduled	*/
#endif

#ifdef CD_SL_OBJECTS
	CIP_TID_SL_CD_CONFIG,				/* Serial CD Configuration				*/
 	CIP_TID_SL_CD_TX_UNSCH,				/* Serial CD TX Unscheduled 			*/
 	CIP_TID_SL_CD_RX_UNSCH,				/* Serial CD RX Unscheduled 			*/
#endif

#ifdef CD_SM_OBJECTS
	CIP_TID_SM_CD_CONFIG,				/* ControlNet CD Configuration			*/
	CIP_TID_SM_CD_TX_UNSCH,				/* ControlNet CD TX Unscheduled 		*/
	CIP_TID_KP_SEQ,						/* Keeper Object Sequence Task			*/
	CIP_TID_KP_MSG,						/* Keeper Object Message Task			*/
	CIP_TID_SM_PARSER,					/* SMAC ASIC Receive Parser 			*/
	CIP_TID_SM_STATE,					/* SMAC ASIC CNet Object				*/
	CIP_TID_SM_TX_SCH,					/* SMAC ASIC Scheduled Transmission 	*/
	CIP_TID_CN,							/* ControlNet Object					*/
	CIP_TID_SM_CD_STREAM_B,				/* ControlNet CD Stream B Submit		*/
	CIP_TID_SM_CD_STREAM_C,				/* ControlNet CD Stream C Submit		*/
#ifdef SM_USE_IFTAG
	CIP_TID_SM_IF,						/* ControlNet CD Multi Protocol I/F 	*/
#endif
#endif

#ifdef CD_GN_OBJECTS
	CIP_TID_GN_CD_CONFIG,				/* General CD Configuration   			*/
	CIP_TID_GN_CD_TX_UNSCH,				/* General CD TX Unscheduled  			*/
	CIP_TID_GN_CD_RX_UNSCH,				/* General CD RX Unscheduled  			*/
#endif

#ifdef CD_EN_OBJECTS
	CIP_TID_EN_CD_UDP_RECV,				/* Ethernet CD Encap UDP Receive		*/
	CIP_TID_EN_CD_UDP_SEND,				/* Ethernet CD Encap UDP Send			*/
	CIP_TID_EN_CD_CONFIG,				/* Ethernet CD Configuration			*/
	CIP_TID_EN_CD_TX_UNSCH,				/* Ethernet CD TX Unscheduled			*/
	CIP_TID_EN_CD_PASSIVE_WAIT,			/* Ethernet CD Encap Msg Passive Wait	*/
	CIP_TID_EN_CD_OUTGOING,				/* Ethernet CD Encap Msg Outgoing		*/
	CIP_TID_TP,							/* TCP/IP Interface Object				*/
	CIP_TID_EL,							/* Ethernet link Object 				*/
	CIP_TID_EI,							/* Ethernet list identity Object		*/
#ifdef	EN_USE_EV_SERVICE
	CIP_TID_EV,							/* Ethernet non-volatile storage util	*/
#endif
#ifdef EN_USE_CLASS_1
	CIP_TID_ER,							/* Ethernet realtime driver Object		*/
#ifdef EN_USE_REAL_UDP
	CIP_TID_EN_CD_CLASS1_SEND,			/* Ethernet CD Class1 RPI Send			*/
#else
	CIP_TID_EN_CD_CLASS1_RECV,			/* Ethernet CD Class1 UDP Receive		*/
	CIP_TID_EN_CD_CLASS1_SEND,			/* Ethernet CD Class1 RPI Send			*/
#endif
#endif
	CIP_TID_EN_CD_ENCAP_RECV			/* Ethernet CD Encap Msg Receive		*/
#endif
};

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
#define CIP_STK_EN_CD_CONFIG			4604	/* Ethernet CD Configuration			*/
#define CIP_STK_EN_CD_TX_UNSCH			1532	/* Ethernet CD TX Unscheduled			*/
#define CIP_STK_EN_CD_PASSIVE_WAIT		1532	/* Ethernet CD Encap Msg Passive Wait	*/
#define CIP_STK_EN_CD_OUTGOING			1532	/* Ethernet CD Encap Msg Outgoing		*/
#define CIP_STK_TP						6144	/* TCP/IP Interface 					*/
#define CIP_STK_EL						6144	/* Ethernet link						*/
#define CIP_STK_EI						1536	/* Ethernet list identity				*/
#define CIP_STK_EV						1536	/* Ethernet non-volatile storage util	*/
#ifdef EN_USE_CLASS_1
#define CIP_STK_ER						1536	/* Ethernet realtime driver 			*/
#ifdef EN_USE_REAL_UDP
#define CIP_STK_EN_CD_CLASS1_SEND				/* Ethernet CD Class1 RPI Send			*/
#else
#define CIP_STK_EN_CD_CLASS1_RECV		1532	/* Ethernet CD Class1 UDP Receive		*/
#define CIP_STK_EN_CD_CLASS1_SEND		1532	/* Ethernet CD Class1 RPI Send			*/
#endif
#endif
#define CIP_STK_EN_CD_ENCAP_RECV		1532	/* Ethernet CD Encap Msg Receive		*/
#define CIP_STK_EN_CD_ENCAP_SEND		2048	/* Ethernet CD Encap Msg Send			*/
#endif

/*---------------------------------------------------------------------------
**
** Task priorities
**
**---------------------------------------------------------------------------
*/
/* --------------- CIPCore.ini-file Setting ----------------------- */
/*#define PRI_BASE_C0		128					*/	/* Critical section 					*/

#if 0
#define PRI_BASE_C1 	( PRI_BASE_C0 - 10 )	/* Driver level 						*/
#define PRI_BASE_C2 	( PRI_BASE_C1 - 10 )	/* Utility level						*/
#define PRI_BASE_C3 	( PRI_BASE_C2 - 10 )	/* Application interface level			*/
#define PRI_BASE_C4 	( PRI_BASE_C3 - 10 )	/* Local object level					*/
#else
/*#define PRI_BASE_C1 	( PRI_BASE_C0 )		*/	/* Timer level	 						*/
/*#define PRI_BASE_C2 	( PRI_BASE_C0 )		*/	/* Driver level							*/
/*#define PRI_BASE_C3 	( PRI_BASE_C0 )		*/	/* Application interface level			*/
/*#define PRI_BASE_C4 	( PRI_BASE_C0 )		*/	/* CIP objects level					*/
#endif/* 0 */
/* --------------- CIPCore.ini-file Setting End ------------------- */



/*---------------------------------------------------------------------------
**
** Event IDs
**
**---------------------------------------------------------------------------
*/
/*
** Interrupt Flag
*/
enum
{
#ifdef CD_SM_OBJECTS
	CIP_EID_KP_SEQ_WAIT,
	CIP_EID_KP_MSG_WAIT,
	CIP_EID_SM_SCREENER,
	CIP_EID_SM_TONE,
	CIP_EID_SM_SELFTEST,
	CIP_EID_SM_RX_AVAIL,
	CIP_EID_SM_TX_AVAIL,
	CIP_EID_SM_TMINUS_DONE,
#endif

/*
** Message queue
*/
#ifdef CD_SM_OBJECTS
	CIP_EID_SM_CD_TX_UNSCH_QUEUE,
	CIP_EID_SM_CD_CONFIG_QUEUE,
#endif

#ifdef CD_PC_OBJECTS
	CIP_EID_PC_CD_TX_UNSCH_QUEUE,
	CIP_EID_PC_CD_CONFIG_QUEUE,
#endif

#ifdef CD_SL_OBJECTS
	CIP_EID_SL_CD_TX_UNSCH_QUEUE,
	CIP_EID_SL_CD_CONFIG_QUEUE,
#endif

#ifdef CD_GN_OBJECTS
	CIP_EID_GN_CD_TX_UNSCH_QUEUE,
	CIP_EID_GN_CD_CONFIG_QUEUE,
#endif

#ifdef CD_EN_OBJECTS
	CIP_EID_EN_CD_TX_UNSCH_QUEUE,
	CIP_EID_EN_CD_CONFIG_QUEUE,
#ifdef EN_USE_CLASS_1
#ifdef EN_USE_REAL_UDP
	CIP_EID_EN_CD_RPI_TX,
#endif
#endif
#endif

	CIP_EID_MR_QUEUE,

#ifdef TN_USE_SERVICE
	CIP_EID_TN_QUEUE,
#endif

#ifdef CD_SM_OBJECTS
	CIP_EID_CN_QUEUE,
#endif

	CIP_EID_UM_QUEUE,
	CIP_EID_ID_QUEUE,
	CIP_EID_CM_QUEUE,

#ifdef SY_USE_SERVICE
	CIP_EID_SY_QUEUE,
#endif

#ifdef CC_USE_SERVICE
	CIP_EID_CC_QUEUE,
#endif

#ifdef CD_SM_OBJECTS
	CIP_EID_KP_QUEUE,
#endif

	CIP_EID_PT_QUEUE,

#ifdef CD_SM_OBJECTS
	CIP_EID_SM_STATE_QUEUE,
	CIP_EID_SM_SCH_TX_QUEUE,
	CIP_EID_SM_STOP_TUI,
	CIP_EID_SM_WRITE_TUI,
#endif

	CIP_EID_NV_QUEUE,
	CIP_EID_NA_QUEUE,

/*
** Application I/F
*/
/* application response wait  */
	CIP_EID_IR_DV_RESET_CHECK,
	CIP_EID_IR_DV_CONFIG_CHECK,
	CIP_EID_IR_ME_OPEN,
	CIP_EID_IR_ME_OPEN_COMPLETE,
	CIP_EID_IR_ME_CLOSE,
	CIP_EID_IR_ME_DATA_ACCESS,
	CIP_EID_IR_MS_WRITE,
	CIP_EID_IR_MS_READ,
	CIP_EID_IR_MS_CLEAR,
	CIP_EID_IR_MS_SUM_CHECK,
	CIP_EID_IR_MS_EXIST_CHECK,
	CIP_EID_IR_MS_START_PARAMETER,
	CIP_EID_IR_MS_START_WITH_RANGE,
	CIP_EID_IR_MS_END_PARAMETER,
	CIP_EID_IR_MS_WRITE_DATA_BLOCK,
	CIP_EID_IR_MS_READ_DATA_BLOCK,
	CIP_EID_IR_MS_ABORT,
	CIP_EID_IR_ST_DEVICE_STS_GET,
	CIP_EID_IR_UM_HANDLE_CHECK,
	CIP_EID_IR_UM_ACCESS_CHECK,

/* core response wait  */
	CIP_EID_CR_NA_START,
#if 0
	CIP_EID_CR_NAM_OPEN,
	CIP_EID_CR_NAM_CLOSE,
	CIP_EID_CR_NAM_CHANGE_MAC,
	CIP_EID_CR_NAM_ADD_OBJECT,
	CIP_EID_CR_NAM_ADD_OBJECT2,
	CIP_EID_CR_NAM_DEL_OBJECT,
	CIP_EID_CR_NAM_CLEAR_PARAM,
	CIP_EID_CR_NAU_MESSAGE_SEND,
	CIP_EID_CR_NA1_START_SCAN,
	CIP_EID_CR_NA1_STOP_SCAN,
	CIP_EID_CR_NA1_CLOSE_CONNECT,
	CIP_EID_CR_NAC_GET_MODERATOR,
	CIP_EID_CR_NAA_GET_ASSEMBLY_TABLE,
#endif
#ifdef CD_SM_OBJECTS
	CIP_EID_SM_CD_STREAM_B,
	CIP_EID_SM_CD_STREAM_C,
#endif

#ifdef CD_EN_OBJECTS
	CIP_EID_TP_QUEUE,
	CIP_EID_EL_QUEUE,
	CIP_EID_EI_QUEUE,
#ifdef EN_USE_CLASS_1
	CIP_EID_ER_QUEUE,
#endif
#endif

#ifdef	GS_USE_APP_TIMER_TRIGGER
	CIP_EID_GS_TIMER,
#endif

#ifdef CD_EN_OBJECTS
	CIP_EID_EN_CD_ENCAP_RELEASE		/*	( + EN_MAX_TCP_SOCKETS )	*/
#endif
};

/*---------------------------------------------------------------------------
**
** Semaphore IDs
**
**---------------------------------------------------------------------------
*/
enum
{
	CIP_SID_NV_RESOURCE,

#ifdef CD_EN_OBJECTS
	CIP_SID_EN_SOCKET,
	CIP_SID_EV_RESOURCE,
#ifdef EN_USE_CLASS_1
	CIP_SID_ER_CURRENT_PPS,
#endif
#endif

#ifdef TN_USE_SERVICE
	CIP_SID_TN_BUFFER,
#endif

	CIP_SID_MR_ROUTING_TBL,
	CIP_SID_CD_TRANSPORT_REC,

#ifdef SY_USE_SERVICE
	CIP_SID_SY_BUFFER,
#endif

#ifdef	CD_GN_OBJECTS
	CIP_SID_CM_BRIDGE_TID,
#endif

/*
** Application I/F
*/
/* core response wait  */
#if 0
	CIP_SID_CR_NAM_OPEN,
	CIP_SID_CR_NAM_CLOSE,
	CIP_SID_CR_NAM_CHANGE_MAC,
	CIP_SID_CR_NAM_ADD_OBJECT,
	CIP_SID_CR_NAM_ADD_OBJECT2,
	CIP_SID_CR_NAM_DEL_OBJECT,
	CIP_SID_CR_NAM_CLEAR_PARAM,
	CIP_SID_CR_NAU_MESSAGE_SEND,
	CIP_SID_CR_NA1_START_SCAN,
	CIP_SID_CR_NA1_STOP_SCAN,
	CIP_SID_CR_NA1_CLOSE_CONNECT,
	CIP_SID_CR_NAC_GET_MODERATOR,
	CIP_SID_CR_NAA_GET_ASSEMBLY_TABLE,
#endif
/* application response wait  */
#ifdef	ID_USE_GET_IDENTITY
	CIP_SID_IR_ST_DEVICE_STS_GET,
#endif
	CIP_SID_IR_DV_CONFIG_CHECK,

	CIP_SID_CM_CONNECTION_RECORD,
	CIP_SID_EN_USE_TCP_COUNT,

	CIP_SID_MG_ACTIVE_MESSAGE_RECORD_LIST,
	CIP_SID_MG_FREE_MESSAGE_RECORD_LIST,
	CIP_SID_MG_EXPMSGSERVER_TBL,

	CIP_NUM_OF_SID
};

/*---------------------------------------------------------------------------
**
** MailBox IDs
**
**---------------------------------------------------------------------------
*/
enum
{
	CIP_MID_NA,							/* CIP core public interface service	*/
	CIP_MID_NA_API,						/* CIP API service						*/

#ifdef CD_SM_OBJECTS
#ifdef SM_USE_IFTAG
	CIP_MID_SM_IF,						/* ControlNet CD Multi Protocol I/F 	*/
#endif
#endif

#ifdef CD_PC_OBJECTS
	CIP_MID_PC,							/* PC21Bus Backplane CD Unscheduled 	*/
#endif

#ifdef CD_SL_OBJECTS
	CIP_MID_SL,							/* Serial CD Unscheduled				*/
#endif

#ifdef CD_GN_OBJECTS
	CIP_MID_GN,							/* General CD Unscheduled	  			*/
#endif

#ifdef CD_EN_OBJECTS
	CIP_MID_EV,							/* Ethernet non-volatile storage util	*/
	CIP_MID_EN_OUT_GOING_ENCAP,			/* Ethernet CD OutGoingEncap			*/
	CIP_MID_EN_CD_UDP_SEND,				/* Ethernet CD UDP Send 				*/
	CIP_MID_EN_CD_ENCAP_RECV			/* Ethernet CD Encap Msg Receive
											( + EN_MAX_TCP_SOCKETS )			*/
#endif
};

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

/*---------------------------------------------------------------------------
**
** Panic define
**
**---------------------------------------------------------------------------
*/
#define  PANIC_LINE __LINE__					/* Source Code Line when Panic occured */

#endif

