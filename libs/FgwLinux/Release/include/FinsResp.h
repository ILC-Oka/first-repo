/*
 *	Copyright (c) 1995,96 OMRON Corporation.
 *	All rights reserved.
 */

/*	NOTICE : THIS FILE INCLUDES JAPANESE CODE */

#ifndef	_FinsResp_h_
#define	_FinsResp_h_
/************************************************************************/
/*													*/
/************************************************************************/

/*=======================================================================
 *				Main Response Code (MRES)
 *=======================================================================*/
#define MRES_BIT_RELAYERROR		(BYTE)0x80	//

/*------------------------  ------------------------*/

#define	MRES_OK					0x00	/* 						*/
#define	MRES_SELF_ERR			0x01	/* 					*/
#define	MRES_OTHER_ERR			0x02	/* 				*/
#define	MRES_CTRL_ERR			0x03	/* 				*/
#define	MRES_NO_DEF_ERR			0x04	/* 			*/
#define	MRES_ROUTE_ERR			0x05	/* 				*/
#define	MRES_FORM_ERR			0x10	/* 		*/
#define	MRES_PARA_ERR			0x11	/* 				*/
#define	MRES_DIS_READ			0x20	/* 					*/
#define	MRES_DIS_WRITE			0x21	/* 					*/
#define	MRES_NO_MATCH			0x22	/* 			*/
#define	MRES_NO_UNIT			0x23	/* 				*/
#define	MRES_DIS_EXEC			0x24	/* 			*/
#define	MRES_UNIT_ERR			0x25	/* 					*/
#define	MRES_COM_ERR			0x26	/* 				*/
#define	MRES_ACCS_ERR			0x30	/* 			*/
#define	MRES_ABORT_STOP			0x40	/* 		*/
#define	MRES_ET_ERR				0x00	/* 	*/

/*=======================================================================
 *				 Sub Response Code (SRES)
 *=======================================================================*/
#define SRES_BIT_HALT			(BYTE)0x80	//
#define SRES_BIT_CONTINUANCE	(BYTE)0x40	//

/*-------------------------  -------------------------*/

/* 0x00 : MRES_OK */
#define	SRES_OK					0x00	/* 						*/
#define	SRES_OK_STOP			0x01	/* 					*/

/* 0x01 : MRES_SELF_ERR */
#define	SRES_I_NOT_ADD			0x01	/* I have not Address */
#define	SRES_TOKEN_TOUT			0x02	/* Token Timeout */
#define	SRES_RESEND_OVER		0x03	/* Resend times is over */
#define	SRES_FRAME_OVER			0x04	/* Frame Over Error	*/
#define	SRES_NODE_ADDR_ERR		0x05	/* Node Address Error */
#define	SRES_ADDR_OVERLAP		0x06	/* Address is overlapped */

/* 0x02: MRES_OTHER_ERR */
#define	SRES_YOU_NOT_ADD		0x01	/* You have not address	*/
#define	SRES_NO_APPO_UNIT		0x02	/* No Appointment unit	*/
#define	SRES_HE_NOT_ADD			0x03	/* He has not address	*/
#define	SRES_BUF_BUSY			0x04	/* Busy */
#define	SRES_RES_TOUT			0x05	/* Response Timeout	*/
#define	SRES_ROUTE_ERR			0x06	/* Routing Error */

/* 0x03 : MRES_CTRL_ERR */
#define	SRES_COM_CTRL_ERR		0x01	/* 	*/
#define	SRES_PC_ERR				0x02	/* 	*/
#define	SRES_APPO_CTRL_ERR		0x03	/* 	*/
#define	SRES_NON_UNIT			0x08	/* 	*/

/* 0x04 : MRES_NO_DEF_ERR */
#define	SRES_NO_DEF_COM			0x01	/* Not Defined Command */
#define	SRES_NO_DEF_PORT		0x02	/* Not Defined Port */

/* 0x05 : MRES_ROUTE_ERR */
#define	SRES_RT_TBL_ERR			0x01	/* Routing Table Error	*/
#define	SRES_RT_TBL_ENTRY		0x02	/* Routing Table Entry Error */
#define	SRES_RT_TBL_BAD			0x03	/* Routing Table is Bad	*/
#define SRES_CONSUME_GCT		0x04	/* Consumed GCT	to zero */

/* 0x10 : MRES_FORM_ERR */
#define	SRES_COM_LEN_OVER		0x01	/* Command Length is Over */
#define	SRES_COM_LEN_LESS		0x02	/* Command Length is less */
#define	SRES_CNT_NO_MATCH		0x03	/* Count and data length is not matched	*/
#define	SRES_FORM_ERR			0x04	/* Foramt Error	*/
#define	SRES_HEAD_ERR			0x05	/* FinsHead Error */

/* 0x11 : MRES_PARA_ERR */
#define	SRES_ELSE_ERR			0x00	/* 	*/
#define	SRES_NO_KIND			0x01	/* 	*/
#define	SRES_SZ_ERR				0x02	/* 	*/
#define	SRES_START_ADDR_ERR		0x03	/* 	*/
#define	SRES_ADDR_RANGE_ERR		0x04	/* 	*/
#define	SRES_DIFF_ACCS_SZ		0x05	/* 	*/
#define	SRES_PROG_NO_ERR		0x06	/* 	*/
#define	SRES_NO_SELF_ADDR		0x07	/* 	*/
#define	SRES_CYC_BUF_ERR		0x08	/* 	*/
#define	SRES_RELAY_ERR			0x09	/* 	*/
#define	SRES_DATA_OVERLAP		0x0A	/* 	*/
#define	SRES_RES_LEN_OVER		0x0B	/* 	*/
#define	SRES_PARA_ERR			0x0C	/* 	*/

/* 0x20 : MRES_DIS_READ */
#define	SRES_WRITE_ONLY			0x01	/* 	*/
#define	SRES_PROTECT			0x02	/* 	*/
#define	SRES_NO_TBL				0x03	/* 	*/
#define	SRES_NO_DATA			0x04	/* 	*/
#define	SRES_NO_PROG_NO			0x05	/* 	*/
#define	SRES_NO_FILE			0x06	/* 	*/
#define	SRES_MATCH_ERR			0x07	/* 	*/

/* 0x21 : MRES_DIS_WRITE */
#define	SRES_READ_ONLY			0x01	/* 	*/
#define	SRES_PROTECT			0x02	/* 	*/
#define	SRES_DIS_ENTRY			0x03	/* 	*/
#define	SRES_NO_DATA			0x04	/* 	*/
#define	SRES_NO_PROG_NO			0x05	/* 	*/
#define	SRES_NO_FILE			0x06	/* 	*/
#define	SRES_SAME_FNAME			0x07	/* 	*/
#define	SRES_DIS_CHG			0x08	/* 	*/

/* 0x22 : MRES_NO_MATCH */
#define	SRES_FOR_EXEC			0x01	/* 	*/
#define	SRES_FOR_STOP			0x02	/* 	*/
#define	SRES_DIFF_MODE1			0x03	/* 	*/
#define	SRES_DIFF_MODE2			0x04	/* 	*/
#define	SRES_DIFF_MODE3			0x05	/* 	*/
#define	SRES_DIFF_MODE4			0x06	/* 	*/
#define	SRES_NODE_ERR			0x07	/* 	*/
#define	SRES_INACT_STATE		0x08	/* 	*/
#define	SRES_HALT_STATE			0x09	/* 	*/
#define	SRES_PAUSE_STATE		0x0A	/* 	*/
#define	SRES_EXEC_STATE			0x0B	/* 	*/
#define	SRES_SERV_BUSY			0x0F	/* Request exec in service		*/
#define	SRES_SERV_NON			0x10	/* Request exec in non service	*/

/* 0x23 : MRES_NO_UNIT */
#define	SRES_NO_FILE_UNIT		0x01	/* 	*/
#define	SRES_NO_MEM				0x02	/* 	*/
#define	SRES_NO_CLOCK			0x03	/* 	*/
#define	SRES_NO_UNIT			0x04	/* 	*/
#define	SRES_NO_PARA			0x05	/* 	*/
#define	SRES_ERR_CONF			0x07	/* 	*/

/* 0x24 : MRES_DIS_EXEC */
#define	SRES_FOR_NOT_ENTRY		0x01	/* 	*/
#define	SRES_NO_PROGRAM			0x02	/* 	*/

/* 0x25 : MRES_UNIT_ERR : ユニット異常 */
#define	SRES_NOT_INIT			0x01	/* 	*/
#define	SRES_CHK_ERR			0x02	/* 	*/
#define	SRES_IO_SET_ERR			0x03	/* 	*/
#define	SRES_IO_CNT_OVER		0x04	/* 	*/
#define	SRES_CPU_BUS_ERR		0x05	/* 	*/
#define	SRES_IO_OVERLAP_ERR		0x06	/* 	*/
#define	SRES_IO_BUS_ERR			0x07	/* 	*/
#define	SRES_SYSBUS_ERR			0x08	/* 	*/
#define	SRES_SYSBUS2_BUS_ERR	0x09	/* 	*/
#define	SRES_CPU_UNIT_ERR		0x0A	/* 	*/
#define	SRES_CPU_UNIT_IO_ERR	0x0B	/* 	*/
#define	SRES_RACK_POWER_CUT		0x0C	/* 	*/
#define	SRES_SYSBUS_OVERLAP		0x0D	/* 	*/
#define	SRES_BASE_NO_NEED		0x0E	/* 	*/
#define	SRES_MEM_ERR			0x0F	/* 	*/
#define	SRES_SYSBUS_NO_END		0x10	/* 	*/
#define	SRES_DUPLEX_ERR			0x11	/* 	*/
#define	SRES_APPO_UNIT_ERR		0x12	/* 	*/

/* 0x26 : MRES_COM_ERR */
#define	SRES_PROTECT_OFF		0x01	/* 	*/
#define	SRES_PASSWD_ERR			0x02	/* 	*/
#define	SRES_DIS_DRIVE			0x03	/* 	*/
#define	SRES_COM_PROTECT		0x04	/* 	*/
#define	SRES_SRV_EXEC			0x05	/* 	*/
#define	SRES_SRV_STOP			0x06	/* 	*/
#define	SRES_NO_RIGHT			0x07	/* 	*/
#define	SRES_NO_SET_ENV			0x08	/* 	*/
#define	SRES_NO_SET_ETC			0x09	/* 	*/
#define	SRES_NUM_DEFFINED		0x0A	/* 	*/
#define	SRES_DIS_ERR_OFF		0x0B	/* 	*/

/* 0x30 : MRES_ACCS_ERR */
#define	SRES_ACCS_ERR			0x01	/* 	*/

/* 0x40 : MRES_ABORT_STOP */
#define	SRES_ABORT_STOP			0x01	/* 	*/

#define	SRES_TIMEOUT			0x80	/* 	*/
#define	SRES_PORTCLOSE			0x81	/* 	*/
#define	SRES_DIFFCONN			0x82	/* 	*/

/*-------BACKWARD COMPATIBILITY-----------------------------
 *
 *----------------------------------------------------------*/
//#define MAKEWORD(bLow,bHigh)  ((WORD)(((BYTE)(bLow)) | ((WORD)((BYTE(b))) << 8))
#define C_FINS_RES_ROUTE_ERROR			MAKEWORD(SRES_OK,MRES_BIT_RELAYERROR)//(0x8000)

#define C_FINS_RES_SUCCESS				MAKEWORD(SRES_OK,			MRES_OK)		//(0x0000)
#define C_FINS_RES_NORMAL_OK			MAKEWORD(SRES_OK,			MRES_OK)		//(0x0000)
#define C_FINS_RES_PEER_NO_UNIT			MAKEWORD(SRES_NO_APPO_UNIT,	MRES_OTHER_ERR)	//(0x0202)
#define C_FINS_RES_ROUTE_NO_DEST		MAKEWORD(SRES_RT_TBL_ERR,	MRES_ROUTE_ERR)	//(0x0501)
#define C_FINS_RES_ROUTE_NO_SET			MAKEWORD(SRES_RT_TBL_ENTRY,	MRES_ROUTE_ERR)	//(0x0502)
#define C_FINS_RES_ROUTE_ILLOGICAL		MAKEWORD(SRES_RT_TBL_BAD,	MRES_ROUTE_ERR)	//(0x0503)
#define C_FINS_RES_CONSUME_GCT			MAKEWORD(SRES_CONSUME_GCT,	MRES_ROUTE_ERR)	//(0x0504)
#define C_FINS_RES_BUSY					MAKEWORD(SRES_BUF_BUSY,		MRES_OTHER_ERR)	//(0x0204)
#define C_FINS_RES_COMMAND_TOO_LONG		MAKEWORD(SRES_COM_LEN_OVER,	MRES_FORM_ERR)	//(0x1001)
#define C_FINS_RES_COMMAND_TOO_SHORT	MAKEWORD(SRES_COM_LEN_LESS,	MRES_FORM_ERR)	//(0x1002)
#define C_FINS_RES_NO_RESPOND_ERROR		(0xffff)/**/		//(0xffff)
/*-------BACKWARD COMPATIBILITY-----------------------------*/

/*-------quote from NT/CpuUnit.h-----------------------------*/
#define C_FINS_RES_COMMAND_FORMAT_ERROR	MAKEWORD(SRES_FORM_ERR, 	MRES_FORM_ERR)

#define C_FINS_RES_RESPONSE_TOO_LONG	MAKEWORD(SRES_RES_LEN_OVER, MRES_PARA_ERR)

#define C_FINS_RES_NOT_SUPPORT_COMMAND	MAKEWORD(SRES_NO_DEF_COM,	MRES_NO_DEF_ERR)//(0x0401)
#define C_FINS_RES_NOT_SUPPORT_AREA		MAKEWORD(SRES_NO_KIND,		MRES_PARA_ERR)	//(0x1101)
#define C_FINS_RES_PARAMETER_ERROR		MAKEWORD(SRES_PARA_ERR,		MRES_PARA_ERR)	//(0x110C)
#define C_FINS_RES_ACCESS_SIZE_ERROR	MAKEWORD(SRES_SZ_ERR,		MRES_PARA_ERR)
#define C_FINS_RES_CPU_ERROR			MAKEWORD(SRES_PC_ERR,		MRES_CTRL_ERR)	//(0x0302)
#define C_FINS_RES_MISMATCH_FACTOR		MAKEWORD(SRES_CNT_NO_MATCH, MRES_FORM_ERR)
#define C_FINS_RES_READ_FILE_NOT_FOUND	MAKEWORD(SRES_NO_FILE,		MRES_DIS_READ)
#define C_FINS_RES_WRITE_FILE_NOT_FOUND MAKEWORD(SRES_NO_FILE,		MRES_DIS_WRITE)
#define C_FINS_RES_NOT_REGIST			MAKEWORD(SRES_DIS_ENTRY,	MRES_DIS_WRITE)
#define C_FINS_RES_NOT_CHANGE			MAKEWORD(SRES_DIS_CHG,		MRES_DIS_WRITE)
#define C_FINS_RES_INVALID_OFFSET		MAKEWORD(SRES_START_ADDR_ERR, MRES_PARA_ERR)
#define C_FINS_RES_ACCESS_OUT_OF_SCOPE	MAKEWORD(SRES_ADDR_RANGE_ERR, MRES_PARA_ERR)
#define C_FINS_RES_MEMORY_ERROR			MAKEWORD(SRES_MEM_ERR, MRES_UNIT_ERR)
/*-------quote from NT/CpuUnit.h-----------------------------*/
								  
#endif	//_FinsResp_h_

