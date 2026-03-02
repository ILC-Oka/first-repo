/****************************************************************************
**
** File name
** ---------
**
** AB_TRBL.H
**
*****************************************************************************
**
** Description
** -----------
**
** This interface file contains an enumeration that defines the all of the
** standard tribble request codes used in the example code.
** The user defined tribble request codes are contained in the file
** ABU_TRBL.H (which is included by this file...)
**
*****************************************************************************
*/
/****************************************************************************
**
** (C)	Copyright OMRON Corporation 1999 : All Rights Reserved
**
*****************************************************************************
*/
#ifndef AB_TRBL_H
#define AB_TRBL_H

/****************************************************************************
**
** Tribble Request Codes Enumeration.
**
*****************************************************************************
*/
typedef enum TrrblRequestType
{
	TREQ_NOP = 0,									/* 0x00 */
	TREQ_BIT_MSG,									/* 0x01	*/
	TREQ_TIMER_EXPIRED, 					   	/* 0x02	*/
	TREQ_TIMER_EXPIRED_GN,					   	/* 0x03	*/
	TREQ_RESET_AND_GO_ONLINE,				   	/* 0x04	*/
	TREQ_GO_ONLINE, 						   		/* 0x05	*/
	TREQ_GO_OFFLINE,						   		/* 0x06	*/
	TREQ_CHANGE_MAC_ID, 					   	/* 0x07	*/
	TREQ_GET_DEVICE_LIST,					   	/* 0x08	*/
	TREQ_FORCED_LISTEN_ONLY,				   	/* 0x09	*/
	TREQ_UPDATE_ERROR_LOG,					   	/* 0x0A	*/
	TREQ_CHECK_4_CABLE, 					   	/* 0x0B	*/
	TREQ_SHUT_DOWN, 						   		/* 0x0C	*/
	TREQ_GET_MODERATOR, 					   	/* 0x0D	*/
	TREQ_NUT_SYNC_RESP, 					   	/* 0x0E	*/
	TREQ_RX_FIXED_TAG_PACKET,				   	/* 0x0F	*/
	TREQ_RX_IM_ALIVE,						   	/* 0x10	*/
	TREQ_RX_TUI,							   		/* 0x11	*/
	TREQ_RX_UNSCHEDULED_PACKET, 			   	/* 0x12	*/
	TREQ_RX_DISCARD_PACKET, 				   	/* 0x13	*/
	TREQ_RX_DISCARD_SOCKET, 				   	/* 0x14	*/
	TREQ_TX_ABORT_PACKET,					   	/* 0x15	*/
	TREQ_WAMI,								   	/* 0x16	*/
	TREQ_RX_WAMI,							   		/* 0x17	*/
	TREQ_TX_FIXED_TAG,						   	/* 0x18	*/
	TREQ_TX_FIXED_TAG_OVERFLOW, 			   	/* 0x19	*/
	TREQ_WRITE_TUI, 						   		/* 0x1A	*/
	TREQ_STOP_TUI,							   	/* 0x1B	*/
	TREQ_TX_SUBMIT_CIP_FIX, 				   	/* 0x1C	*/
	TREQ_TX_SUBMIT_CIP_GEN, 				   	/* 0x1D	*/
	TREQ_TX_SUBMIT_IOC, 					   	/* 0x1E	*/
	TREQ_TMINUS_NOTIFY, 					   	/* 0x1F	*/
	TREQ_NUT_COUNTDOWN, 					   	/* 0x20	*/
	TREQ_OFFLINE_CHG,						   	/* 0x21	*/
	TREQ_UCMM_CLIENT_REQUEST,				   	/* 0x22	*/
	TREQ_UCMM_BRIDGE_REQUEST,				   	/* 0x23	*/
	TREQ_UCMM_CLIENT_TIMER_EXPIRED, 		   	/* 0x24	*/
	TREQ_UCMM_SERVER_TIMER_EXPIRED, 		   	/* 0x25	*/
	TREQ_REGISTER_OBJECT,					   	/* 0x26	*/
	TREQ_REGISTER_LARGE_OBJECT,				/* 0x27	*/
	TREQ_DEREGISTER_OBJECT, 				   	/* 0x28	*/
	TREQ_MR_UNSCHEDULED_PACKET, 			   	/* 0x29	*/
	TREQ_APP_OPEN,							   	/* 0x2A	*/
	TREQ_APP_OPEN_COMPLETE, 				   	/* 0x2B	*/
	TREQ_APP_CLOSE, 						   		/* 0x2C	*/
	TREQ_NEW_TRANSPORT, 					   	/* 0x2D	*/
	TREQ_DELETE_TRANSPORT,					   	/* 0x2E	*/
	TREQ_HOLD_TRANSPORT,					   	/* 0x2F	*/
	TREQ_REMOVE_ORG_FWD_TRANSPORT,			/* 0x30	*/
	TREQ_REMOVE_TRG_FWD_TRANSPORT,			/* 0x31	*/
	TREQ_RESERVE_TRANSPORTS,				   	/* 0x32	*/
	TREQ_START_TRANSPORTS,					   	/* 0x33	*/
	TREQ_BRIDGE_TRANSPORTS, 				   	/* 0x34	*/
	TREQ_IO_BRIDGE_TRANSPORTS,				   	/* 0x35	*/
	TREQ_REMOVE_TRANSPORT,					   	/* 0x36	*/
	TREQ_ORIG_OPEN_CONNECTION,				   	/* 0x37	*/
	TREQ_ORIG_CLOSE_CONNECTION, 			   	/* 0x38	*/
	TREQ_BRIDGE_OPEN_CONNECTION,			   	/* 0x39	*/
	TREQ_C1_CONNECT_CLOSE,					   	/* 0x3A	*/
	TREQ_C1_CONNECT_ENABLE, 				   	/* 0x3B	*/
	TREQ_C1_CONNECT_DISABLE,				   	/* 0x3C	*/
	TREQ_RX_CLASS3_PACKET,					   	/* 0x3D	*/
	TREQ_TX_CLASS3_BRIDGE,					   	/* 0x3E	*/
	TREQ_ADD_ENTRY, 						   		/* 0x3F	*/
	TREQ_DELETE_ENTRY,						   	/* 0x40	*/
	TREQ_ACTIVATE_ENTRY,					   	/* 0x41	*/
	TREQ_DEACTIVATE_ENTRY,					   	/* 0x42	*/
	TREQ_ENABLE_CONNECTIONS,				   	/* 0x43	*/
	TREQ_DISABLE_CONNECTIONS,				   	/* 0x44	*/
	TREQ_SY_CLOSE,							   	/* 0x45	*/
	TREQ_NV_FIND_DATA,						   	/* 0x46	*/
	TREQ_NV_READ_CHECK_ID,					   	/* 0x47	*/
	TREQ_NV_READ_DATA,						   	/* 0x48	*/
	TREQ_NV_WRITE_OPEN, 					   	/* 0x49	*/
	TREQ_NV_WRITE_OPEN_WITH_RANGE,			/* 0x4A	*/
	TREQ_NV_WRITE_CHECK_ID, 				   	/* 0x4B	*/
	TREQ_NV_WRITE_DATA, 					   	/* 0x4C	*/
	TREQ_NV_WRITE_CLOSE,					   	/* 0x4D	*/
	TREQ_NV_CLEAR,							   	/* 0x4E	*/
	TREQ_NV_MAC_DOWNLOAD,					   	/* 0x4F	*/
	TREQ_NV_DIRECT_CHECKID_WRITE,			   	/* 0x50	*/
	TREQ_NV_DIRECT_WRITE,					   	/* 0x51	*/
	TREQ_TN_HANDLE_RELEASE, 				   	/* 0x52	*/
	TREQ_TN_PARAM_BACKUP,					   	/* 0x53	*/
	TREQ_EV_RESPONSE,						   	/* 0x54 */
	TREQ_EN_PARAM_CLEAR,					   	/* 0x55 */
	TREQ_NA_START_COMPLETE, 					/* 0x56 */
	TREQ_TX_CLASS3_PACKET,						/* 0x57 */
	TREQ_NETWORK_WHO_REQUEST,					/* 0x58	*/
	TREQ_NETWORK_WHO_RESPONSE					/* 0x59 */
}
TrrblRequestType;

#endif

