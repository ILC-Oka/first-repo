/****************************************************************************
** (C)	Copyright OMRON Corporation 2001 : All Rights Reserved
*****************************************************************************
*/
/****************************************************************************
** Description
** -----------
** Common status codes for the CIP core interface service.
*****************************************************************************
*/

/*****************************************************************************
** NA response status type
******************************************************************************
*/
/*
** Define the status definition macros to extract the information needed
** to build the status enum.
*/
#undef	STATUS_S
#undef	STATUS_N
#define STATUS_S( name, code, string )	name = code,
#define STATUS_N( name, string )		name,

/*
** Now build the enum from the common and user specified status codes.
** Add a final code to mark the end of the list.
*/
typedef enum NaStatusType
{
/*
** General use status codes.
*/
STATUS_S( NA_SUCCESS,					  0x0000,  "Success"							  )
STATUS_N( FAILURE,								   "Unspecified general failure"		  )
STATUS_N( UNKNOWN_TRRBL_REQUEST,				   "Unsupported tribble request code"	  )
STATUS_N( BAD_TRIBBLE_MUTATION, 				   "Bad tribble mutation"				  )

/*
** Operating System status codes.
*/
STATUS_S( OS_FAULT_TYPE,				  0x0100,  "OS-General fault"					  )
STATUS_N( OS_RESCHEDULE_VECTOR_UNAVAIL, 		   "OS-Reschedule vector unavailable"	  )
STATUS_N( OS_NULL_TASK_CREATION_FAILED, 		   "OS-Null task creation failed"		  )
STATUS_N( OS_INSUFFICIENT_STACK_MARGIN, 		   "OS-Insufficient stack margin left"	  )
STATUS_N( OS_MULTI_WAIT_ATTEMPTED,				   "OS-Multiple tasks waiting on event"   )

/*
** General Services status codes.
*/
STATUS_S( GS_FAULT_TYPE,				  0x0400,  "GS-General fault"					  )
STATUS_N( GS_BAD_HEAP_BLK,						   "GS-Bad heap block"					  )
STATUS_N( GS_BAD_HEAP_PARTITION_SIZE,			   "GS-Bad heap partition size" 		  )
STATUS_N( GS_END_OF_FAULT_TABLE,				   "GS-End of fault table reached"		  )
STATUS_N( GS_EXCESSIVE_TASK_LATENCY,			   "GS_Excessive timer task latency"	  )
STATUS_N( GS_FAULT_TABLE_FULL,					   "GS-Fault table full"				  )
STATUS_N( GS_HEAP_MEM_DEALLOC_FAIL, 			   "GS-Heap memory deallocation failed"   )
STATUS_N( GS_HEAP_PARTITION_EMPTY,				   "GS-Heap partition empty"			  )
STATUS_N( GS_HEAP_PARTITION_LOW,				   "GS-Heap partition getting low"		  )
STATUS_N( GS_HEAP_POPULATION_MISMATCH,			   "GS_Heap population != list length"	  )
STATUS_N( GS_HOLE_IN_FAULT_TABLE,				   "GS-Fault table overwritten" 		  )
STATUS_N( GS_OUT_OF_EVENTS, 					   "GS-Ran out of events"				  )
STATUS_N( GS_STATIC_HEAP_OVERFLOW,				   "GS-Static heap overflowed"			  )
STATUS_N( GS_SYS_MEMORY_UNAVAIL,				   "GS-System memory unavailable"		  )
STATUS_N( GS_SYS_RESOURCES_UNAVAIL, 			   "GS-System resources unavailable"	  )
STATUS_N( GS_TASK_CREATE_FAIL,					   "GS-Task creation failed"			  )
STATUS_N( GS_UNSUPPORTED_TRIBBLE_REQUEST,		   "GS-Unsupported tribble request code"  )
STATUS_N( GS_ZERO_CAP_HEAP_PARTITION,			   "GS-0 capacity heap partition defined" )
STATUS_N( GS_DELAY_TIMER_NOT_AVAILABLE, 		   "GS-Task delay timer not available"	  )

/*
** ComBuf status codes.
*/
STATUS_S( CB_FAULT_TYPE,				  0x0500,  "CB-General fault"					  )
STATUS_N( CB_DELETE_WITH_ZERO_USECOUNT, 		   "CB-Delete ComBuf with zero UseCount"  )

/*
** ControlNet Object status codes.
*/
STATUS_S( CN_FAULT_TYPE,				  0x0600,  "CN-General fault"					  )
STATUS_N( CN_MALFORMED_PACKET,					   "CN-Malformed packet"				  )
STATUS_N( CN_REQUEST_TIMED_OUT, 				   "CN-Request timed out"				  )
STATUS_N( CN_RESOURCES_UNAVAILABLE, 			   "CN-Resources unavailable"			  )
STATUS_N( CN_UNSUPPORTED_REQUEST,				   "CN-Unsupported request" 			  )

/*
** Communications Device status codes.
*/
STATUS_S( CD_FAULT_TYPE,				  0x0700,  "CD-General fault"					  ) /* 0700 */
STATUS_N( CD_BAD_MODE_AFTER_RESET,				   "CD-Bad net mode after reset"		  ) /* 0701 */
STATUS_N( CD_BAD_TX_TRIBBLE_REQUEST,			   "CD-Unsupported Tx tribble request"	  ) /* 0702 */
STATUS_N( CD_COMM_DEV_INIT_FAIL,				   "CD-Initialization failed"			  ) /* 0703 */
STATUS_N( CD_COMM_PROC_SELFTEST_FAIL,			   "CD-Comm processor selftest failed"	  ) /* 0704 */
STATUS_N( CD_COMM_CHECK_4_CABLE,				   "CD-Check for cable" 				  ) /* 0705 */
STATUS_N( CD_COMM_WAITING_2_ROGUE,				   "CD-Waiting to rogue"				  ) /* 0706 */
STATUS_N( CD_COMM_CHECK_4_MODERATOR,			   "CD-Check for moderator" 			  ) /* 0707 */
STATUS_N( CD_COMM_IM_ALIVE, 					   "CD-Im Alive!"						  ) /* 0708 */
STATUS_N( CD_COMM_DUP_NODE, 					   "CD-Dup node detected"				  ) /* 0709 */
STATUS_N( CD_COMM_FORCED_LISTEN_ONLY,			   "CD-Forced listen only entered"		  ) /* 070A */
STATUS_N( CD_COMM_SHUTDOWN_COMPLETE,			   "CD-Shutdown complete"				  ) /* 070B */
STATUS_N( CD_COMM_NET_PARAM_CHANGE, 			   "CD-Net parameter change"			  ) /* 070C */
STATUS_N( CD_DEVICE_FAULTED,					   "CD-Device faulted"					  ) /* 070D */
STATUS_N( CD_DEVICE_HEALTHY,					   "CD-ASIC alive and healthy"			  ) /* 070E */
STATUS_N( CD_INCOMPATIBLE_ASIC_FIRMWARE,		   "CD-Incompatible version of firmware"  ) /* 070F */
STATUS_N( CD_MAC_PROC_SELFTEST_FAIL,			   "CD-Mac processor self test failed"	  ) /* 0710 */
STATUS_N( CD_ONLINE_FAIL,						   "CD-Going online failed" 			  ) /* 0711 */
STATUS_N( CD_ONLINE_SUCCEEDED,					   "CD-Going online succeeded"			  ) /* 0712 */
STATUS_N( CD_TRANSPORT_NOT_FOUND, 				   "CD-Transport not found"				  ) /* 0713 */
STATUS_N( CD_TRANSPORT_ALLOC_FAIL,				   "CD-Transport allocation failed" 	  ) /* 0714 */
STATUS_N( CD_TX_BUF_OVERRUN,					   "CD-Transmit buffer overflow"		  ) /* 0715 */
STATUS_N( CD_RX_OVERFLOW,						   "CD-Receive overflow"				  ) /* 0716 */
STATUS_N( CD_RX_UNDERFLOW,						   "CD-Receive underflow"				  ) /* 0717 */
STATUS_N( CD_TX_OVERFLOW,						   "CD-Transmit overflow"				  ) /* 0718 */
STATUS_N( CD_TX_UNDERFLOW,						   "CD-Transmit underflow"				  ) /* 0719 */
STATUS_N( CD_TX_BLOCKED,						   "CD-Transmission blocked"			  ) /* 071A */
STATUS_N( CD_RX_ON_DEAD_TRANSPORT,				   "CD-Rx on dead transport"			  ) /* 071B */
STATUS_N( CD_TX_ON_DEAD_TRANSPORT,				   "CD-Tx on dead transport"			  ) /* 071C */
STATUS_N( CD_BAD_TAG_INDEX, 					   "CD-Bad tag index"					  ) /* 071D */
STATUS_N( CD_FLUSH_FAILED,						   "CD-Flush failed"					  ) /* 071E */
STATUS_N( CD_BUFFER_NOT_AVAILABLE,				   "CD-Buffer not available"			  ) /* 071F */
STATUS_N( CD_BUFFER_NOT_HELD,					   "CD-Buffer not held" 				  ) /* 0720 */
STATUS_N( CD_RESOURCE_UNAVAILABLE,				   "CD-Resource unavailable"			  ) /* 0721 */
STATUS_N( CD_UNSUPPORTED_BANDWIDTH, 			   "CD-Unsupported transmission rate"	  ) /* 0722 */
STATUS_N( CD_UNSUPPORTED_CONFIG_REQUEST,		   "CD-Unsupported configuration request" ) /* 0723 */
STATUS_N( CD_UNSUPPORTED_FIXED_TAG, 			   "CD-Unsupported fixed tag received"	  ) /* 0724 */
STATUS_N( CD_UNSUPPORTED_INT_NUMBER,			   "CD-Unsupported interrupt number"	  ) /* 0725 */
STATUS_N( CD_UNSUPPORTED_TRANSPORT, 			   "CD-Unsupported transport type"		  ) /* 0726 */
STATUS_N( CD_UNSUPPORTED_CONNECTON_PARAM,		   "CD-Unsupported connection parameter"  ) /* 0727 */
STATUS_N( CD_UNSUPPORTED_TRIGGER,				   "CD-Unsupported trigger mode"		  ) /* 0728 */
STATUS_N( CD_INVALID_REQUEST,					   "CD-Invalid request" 				  ) /* 0729 */
STATUS_N( CD_OUT_OF_CONNECTIONS,				   "CD-Out of Connections"			  	  ) /* 072A */
STATUS_N( CD_MACID_INVALID,				   		   "CD-Invalid MacID"			  	  	  ) /* 072B */
STATUS_N( CD_PORTID_INVALID,				   	   "CD-Invalid PortID"			  	  	  ) /* 073C */

/*
** SMAC ASIC status codes.
*/
STATUS_S( SM_FAULT_TYPE,				  0x0B00,  "SM-General fault"					  )
STATUS_N( SM_BAD_SERVICE,						   "SM-Unimplemented service code"		  )

/*
** Message Router status codes.
*/
STATUS_S( MR_FAULT_TYPE,				  0x0C00,  "MR-General fault"					  ) /* 0C00 */
STATUS_N( MR_ROUTING_TABLE_OVERFLOW,			   "MR-Routing table overflow"			  ) /* 0C01 */
STATUS_N( MR_UNSUPPORTED_REQUEST,				   "MR-Unsupported tribble request" 	  ) /* 0C02 */
STATUS_N( MR_OBJECT_PREVIOUSLY_REGISTERED,		   "MR-Object / instance already in table") /* 0C03 */
STATUS_N( MR_UNROUTABLE_PACKET, 				   "MR-Unroutable packet"				  ) /* 0C04 */
STATUS_N( MR_BAD_CLASSNAME_LENGTH, 				   "MR-Invalid ClassName Length"		  ) /* 0C05 */
STATUS_N( MR_OBJECT_UNREGISTERD, 				   "MR-Object don't exist in table"		  ) /* 0C06 */
STATUS_N( MR_RESOURCE_UNAVAILABLE,				   "MR-Resource unavailable"			  ) /* 0C07 */

/*
** UCMM status codes.
*/
STATUS_S( UM_FAULT_TYPE,				  0x0D00,  "UM-General fault"					  )
STATUS_N( UM_CLIENT_RETRY_TIMEOUT,				   "UM-Retry timeout"					  )
STATUS_N( UM_CLIENT_RESPONSE_TIMEOUT,			   "UM-Client request timeout"			  )
STATUS_N( UM_CLIENT_ABORT_PACKET,			   	   "UM-Client abort packet" 			  )
STATUS_N( UM_CLIENT_ABORT_PACKET_NO_SOCKET,	   	   "UM-Client abort packet(No Socket)"	  )
STATUS_N( UM_NO_RESPONSE,						   "UM-Not the responding server"		  )

/*
** Identity Object status codes.
*/
STATUS_S( ID_FAULT_TYPE,				  0x0E00,  "ID-General fault"					  )
STATUS_N( ID_RESET_REQUESTED,					   "ID-Reset requested" 				  )

/*
** TNS Interface status codes.
*/
STATUS_S( TN_FAULT_TYPE,				  0x0F00,  "TN-General fault"					  )
STATUS_N( TN_BAD_CLASS_INSTANCE,				   "TN-Class/instance unknown"			  )
STATUS_N( TN_BAD_OBJ_MODE,						   "TN-Obj not in proper mode"			  )
STATUS_N( TN_BAD_NAME_SIZE, 					   "TN-Invalid name size"				  )

/*
** Keeper Object status codes.
*/
STATUS_S( KP_FAULT_TYPE,				  0x1000,  "KP-General fault"					  )
STATUS_N( KP_FOREVER_TERMINATED,				   "KP-Forever terminated"				  )
STATUS_N( KP_INVALID_STATE, 					   "KP-Invalid state"					  )

/*
** ControlNet Connection Object status codes.
*/
STATUS_S( CC_FAULT_TYPE,				  0x1100,  "CC-General fault"					  )
STATUS_N( CC_INVALID_RECORD,					   "CC-Invalid record"					  )
STATUS_N( CC_NV_DATA_GOOD,						   "CC-NV copy of connection data good"   )
STATUS_N( CC_NV_DATA_BAD,						   "CC-NV copy of connection data bad"	  )

/*
** Connection Manager status codes.
*/
STATUS_S( CM_FAULT_TYPE,				  0x2100,  "CM-General fault"					  ) /* 2100 */
STATUS_N( CM_INCONSISTENT_STATE,				   "CM-Inconsistent internal state" 	  ) /* 2101 */
STATUS_N( CM_CONNECTION_CLASS_1_CLOSING,		   "CM-Class 1 connection closing"		  ) /* 2102 */
STATUS_N( CM_CONNECTION_CLASS_3_CLOSING,		   "CM-Class 3 connection closing"		  ) /* 2103 */
STATUS_N( CM_CONNECTION_CLASS_1_TIMEOUT,		   "CM-Class 1 connection timed out"	  ) /* 2104 */
STATUS_N( CM_CONNECTION_CLASS_3_TIMEOUT,		   "CM-Class 3 connection timed out"	  ) /* 2105 */
STATUS_N( CM_UNCONNECTABLE_OBJECT,				   "CM-Unconnectable object"			  ) /* 2106 */
STATUS_N( CM_CONNECTION_CLASS_1_OPEN,			   "CM-Class 1 connection opening"		  ) /* 2107 */
STATUS_N( CM_CONNECTION_CLASS_3_OPEN,			   "CM-Class 3 connection opening"		  ) /* 2108 */
STATUS_N( CM_ALLOC_FAILED,						   "CM-Resource allocation failed"		  ) /* 2109 */
STATUS_N( CM_CLASS1_DISABLE,					   "CM-Class 1 disable" 				  ) /* 210A */
STATUS_N( CM_BAD_CONN_TYPE, 					   "CM-Unsupported connection type" 	  ) /* 210B */
STATUS_N( CM_INVALID_CONNECTION_ID,				   "CM-Invalid Connection id"			  ) /* 210C */

/*
** Assembly Object status codes.
*/
STATUS_S( SY_FAULT_TYPE,				  0x2400,  "SY-General fault"					  )
STATUS_N( SY_BAD_OBJ_MODE,						   "SY-Obj not in proper mode"			  )

/*
** Non-Volatile Storage Object status codes.
*/
STATUS_S( NV_FAULT_TYPE,				  0x2600,  "NV-Invalid" 						  )
STATUS_N( NV_INVALID_SUM_VALUE, 				   "NV-Invalid sum value"				  )
STATUS_N( NV_FLASH_RW_FAILED,					   "NV-Flash read/write failed" 		  )

/*
** Ethernet Realtime Object status codes.
*/
STATUS_S( ER_FAULT_TYPE,				  0x2700,  "ER-General fault"					  )
STATUS_N( ER_SMALLER_RPI,				 		   "ER-Smaller RPI than Support RPI"   	  )
STATUS_N( ER_BIGGER_RPI,						   "ER-Bigger RPI than Support RPI" 	  )

/*
** Ethernet List Identity Object status codes.
*/
STATUS_S( EI_FAULT_TYPE,				  0x2800,  "EI-General fault"					  )
STATUS_N( EI_NO_RESOUCE,				 		   "EI-Resources unavailable"		  	  )
STATUS_N( EI_BAD_OBJ_MODE,						   "EI-Obj not in proper Mode" 	  		  )
STATUS_N( EI_GET_DEVICELIST_FAULT,				   "EI-Get DeviceList Faulted"			  )
STATUS_N( EI_RESOURCES_UNAVAILABLE,				   "EI-Resource unavailable"			  )

/*
** Pc21Bus communication driver status codes.
*/
STATUS_S( PC_FAULT_TYPE,				  0x3000,  "PC-General fault"					  )
STATUS_N( PC_BAD_SERVICE,						   "PC-Unimplemented service code"		  )
STATUS_N( PC_OFF_LINE,							   "PC-Offline" 						  )
STATUS_N( PC_INVALID_PACKET,					   "PC-Invalid packet"					  )

/*
** Serial communication driver status codes.
*/
STATUS_S( SL_FAULT_TYPE,				  0x3100,  "SL-General fault"					  )
STATUS_N( SL_BAD_SERVICE,						   "SL-Unimplemented service code"		  )
STATUS_N( SL_OFF_LINE,							   "SL-Offline" 						  )
STATUS_N( SL_INVALID_PACKET,					   "SL-Invalid packet"					  )

/*
** Ethernet communication driver status codes.
*/
STATUS_S( EN_FAULT_TYPE,				  0x3200,  "EN-General fault"					  )
STATUS_N( EN_BAD_SERVICE,						   "EN-Unimplemented service code"		  )
STATUS_N( EN_OFF_LINE,							   "EN-Offline" 						  )
STATUS_N( EN_MACID_INVALID, 					   "EN-Invalid MacID"					  )
STATUS_N( EN_RESOURCES_UNAVAILABLE,			   	   "EN-Resource unavailable"			  )
STATUS_N( EN_TRANSPORT_NOT_EXIST,				   "EN-TransportRecord Not Found"		  )

/*
** General communication driver status codes.
*/
STATUS_S( GN_FAULT_TYPE,				  0x3300,  "GN-General fault"					  )
STATUS_N( GN_BAD_TRANSPORT_SERVICE, 			   "GN-Bad transport service"		 	  )
STATUS_N( GN_BAD_SERVICE,						   "GN-Unimplemented service code"		  )
STATUS_N( GN_OFF_LINE,							   "GN-Offline" 						  )
STATUS_N( GN_INVALID_PACKET,					   "GN-Invalid packet"					  )
STATUS_N( GN_RESOURCE_UNAVAILABLE,				   "GN-Resource unavailable"			  )

/*
** Host Interface status codes.
*/
STATUS_S( HT_FAULT_TYPE,				  0x4000,  "HT-General fault"					  )
STATUS_N( HT_BUFF_FULL, 						   " ﬁØÃßÃŸ"							  )
STATUS_N( HT_MESSAGE_SIZE_FAIL, 				   "“Øæ∞ºﬁª≤Ωﬁ¥◊∞"						  )
STATUS_N( HT_MSGS_NO_RESOURCE,					   "ìoò^IDêîµ∞ ﬁ∞/0"					  )
STATUS_N( HT_MACID_NO_CONFIG,					   "MAC-IDñ¢ê›íË"						  )
STATUS_N( HT_MACID_INVALID, 					   "MAC-IDílïsê≥"						  )
STATUS_N( HT_REQ_TIME_ERROR,					   "ÿ∏¥Ωƒ¿≤—¥◊∞"						  )
STATUS_N( HT_NETWORK_OFFLINE,					   "»Øƒ‹∞∏µÃ◊≤›ÇÃà◊ÅAèàóùïsâ¬"			  )

/*
** CIP Interface services Module status codes.
*/
STATUS_S( NA_FAULT_TYPE,				  0x5000,  "NA-General fault"					  ) /* 5000 */
STATUS_N( NA_UNSUPPORTED_REQUEST,				   "NA-Unsupported application server"	  ) /* 5001 */
STATUS_N( NA_INVALID_SID,						   "NA-Invalid sid value"				  ) /* 5002 */
STATUS_N( NA_RESOURCES_UNAVAILABLE, 			   "NA-Resources unavailable"			  ) /* 5003 */
STATUS_N( NA_APP_SERVER_OVERFLOW,				   "NA-Application service overflow"	  ) /* 5004 */
STATUS_N( NA_BAD_SERVICE,						   "NA-Unimplemented service code"		  ) /* 5005 */
STATUS_N( NA_BAD_PATH,							   "NA-Path segment hosed"				  ) /* 5006 */
STATUS_N( NA_REQUEST_TOO_LARGE, 				   "NA-Routing failure on request"		  ) /* 5007 */
STATUS_N( NA_UNREGISTED_CLASS_ID,				   "NA-Unregisted class id" 			  ) /* 5008 */
STATUS_N( NA_BAD_PARAM_SIZE,					   "NA-Invalid parameter size"			  ) /* 5009 */
STATUS_N( NA_MACID_INVALID, 					   "NA-Invalid MacID"					  ) /* 500A */
STATUS_N( NA_BAD_SERVICE_MODE,					   "NA-Service not in proper mode"		  ) /* 500B */
STATUS_N( NA_BAD_PARAM_VALUE,					   "NA-Invalid parameter value" 		  ) /* 500C */
STATUS_N( NA_OBJ_ALREADY_EXISTS,				   "NA-Object already created"			  ) /* 500D */
STATUS_N( NA_INVALID_MEMBER_ID, 				   "NA-Object Invalid member id"		  ) /* 500E */
STATUS_N( NA_INVALID_DATA,						   "NA-Object Invalid data" 			  ) /* 500F */
STATUS_N( NA_INVALID_RESPONSE_DATA_SIZE,		   "NA-Invalid response data size"		  ) /* 5010 */
STATUS_N( NA_INVALID_TRANSPORT_ID,				   "NA-Invalid transport id"			  ) /* 5011 */
STATUS_N( NA_INVALID_CONNECTION_PATH,			   "NA-Invalid Connection Path"			  ) /* 5012 */
STATUS_N( NA_INVALID_EXPLICIT_DATA_SIZE,		   "NA-Invalid ExplicitMessage Size"	  ) /* 5013 */
STATUS_N( NA_INVALID_OBJECT_CLASSNAME,	   		   "NA-Invalid AppObjectClassName"		  ) /* 5014 */
STATUS_N( NA_INVALID_SERVICE_RESPONSE,	   		   "NA-Invalid ResponseServiceCode"		  ) /* 5015 */
STATUS_N( NA_UNSUPPORTED_CIPCORE_VERSION,		   "NA-Unsupported CIPCore Version"		  ) /* 5016 */
STATUS_N( NA_INVALID_EXPMSG_SERVERPARAM,		   "NA-Invalid ExpMsgServer Parameter"	  ) /* 5017 */

/*
** CIP Interface application server Module status codes.
*/
STATUS_S( AP_FAULT_TYPE,				  0x6000,  "AP-General fault"					  ) /* 6000 */
STATUS_N( AP_BAD_CLASS_INSTANCE,				   "AP-Class/instance unknown"			  ) /* 6001 */
STATUS_N( AP_INVALID_PARAM, 					   "AP-Invalid parameter"				  ) /* 6002 */
STATUS_N( AP_SERVICE_ALREADY_USED,				   "AP-Service already in use"			  ) /* 6003 */
STATUS_N( AP_RESOURCES_UNAVAILABLE, 			   "AP-Resources unavailable"			  ) /* 6004 */
STATUS_N( AP_MESSAGE_TIMEOUT, 			   		   "AP-Messsage wait timeout"			  ) /* 6005 */
STATUS_N( AP_INVALID_EXPMESSAGE_RECEIVED,		   "AP-invalid ExplicitMessage Received"  ) /* 6006 */
STATUS_N( AP_RESPONSE_RECEIVE_ERROR,			   "AP-Response Receive Error occurred"	  ) /* 6007 */
STATUS_N( AP_REQUEST_SEND_ERROR,				   "AP-Request Data Send Error occurred"  ) /* 6008 */
STATUS_N( AP_INVALID_RESPONSE_RECEIVED,			   "AP-Invalid ServiceResponse Received"  ) /* 6009 */
STATUS_N( AP_GET_ERROR_STATUS_FAILED,			   "AP-Get ErrorStatus Failed"			  ) /* 600A */
STATUS_N( AP_FREE_RESOURCES_ERROR,				   "AP-Free Resources Error occurred"     ) /* 600B */
NA_LAST_STATUS_CODE = 0x7FFF
} NaStatusType;

