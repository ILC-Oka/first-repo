/*----------------------------------------------------
 *
 * (c) Copyright OMRON Corporation 1999
 *     All Rights Reserved
 *
 *----------------------------------------------------*/

#ifndef _RUTMETHODDEFS_H_
#define _RUTMETHODDEFS_H_

#include <Fgw/finspdu.h>

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */


/*-----------------------------------------------------
 * FINS Message Method UUID
 *-----------------------------------------------------*/
/*
{0x03,0x7F,0xAD,0x20,0xD0,0x86,0x11,0xD2,0x99,0x36,0x00,0x20,0x18,0x2C,0x7E,0x2D,}
*/

/*-----------------------------------------------------
 * FINS Message Method DispId
 *-----------------------------------------------------*/
#define	cRUT_DISPID_SIZE			4
#define	cRUT_DISPID_OPEN			0x00000001
#define	cRUT_DISPID_CLOSE			0x00000002
#define	cRUT_DISPID_WRITE			0x00000004
#define	cRUT_DISPID_IOCTL			0x00000005
#define	cRUT_DISPID_CONNECT			0x00000006
#define	cRUT_DISPID_DISCONNECT		0x00000007
#define	cRUT_DISPID_SETCOMSTAT		0x00000008
#define	cRUT_DISPID_GETCOMSTAT		0x00000009
#define	cRUT_DISPID_GETCOMERROR		0x0000000A
#define	cRUT_DISPID_CLRCOMERROR		0x0000000B
#define	cRUT_DISPID_APPNOTIFY		0x0000000C
#define	cRUT_DISPID_SENDBREAK		0x0000000D
#define	cRUT_DISPID_GETRUTSTAT		0x00000010
#define	cRUT_DISPID_SETNTLKSTAT		0x00000011
#define	cRUT_DISPID_GETNTLKSTAT		0x00000012
#define	cRUT_DISPID_SENDPASS		0x00000013
#define	cRUT_DISPID_NTLKWRITE		0x00000014

/*-----------------------------------------------------
 * FINS Message Method --- IOCTL
 *-----------------------------------------------------*/
/* code */
typedef enum {
	eIoctlCode_GetLineStatus,
	eIoctlCode_SetLineON,
	eIoctlCode_SetLineOFF,
	eIoctlCode_NotifyLineON,
	eIoctlCode_NotifyLineOFF,
	eIoctlCode_NotifyBreak,
	eIoctlCode_IgnoreLineON,
	eIoctlCode_IgnoreLineOFF,
	eIoctlCode_IgnoreBreak,
	eIoctlCode_SetFlowMode,
	eIoctlCode_GetFlowMode
} tRutIoctlCode;

/* line type */
#define	cRUT_ER_LINE		0x0001
#define	cRUT_DR_LINE		0x0002
#define	cRUT_RS_LINE		0x0004
#define	cRUT_CS_LINE		0x0008
#define	cRUT_CD_LINE		0x0010

/* line status */
typedef enum {
	eLineStatus_ON,
	eLineStatus_OFF,
	eLineStatus_NC
} tRutLineStatus;

/* flow control type */
typedef enum {
	eFLowControl_None,
	eFlowControl_Hardware,
	eFlowControl_Software,
	eFlowControl_Modem
} tRutFlowControlType;

/* command parameter */
typedef struct {
	tBigEndian	code;
	tBigEndian	param;
} tRutIoctlCommandParameter, *pRutIoctlCommandParamter;


/*-----------------------------------------------------
 * FINS Message Method --- CONNECT
 *-----------------------------------------------------*/
#define	cRUT_CONNECT_FORCED		0xFF


/*-----------------------------------------------------
 * FINS Message Method --- DISCONNECT
 *-----------------------------------------------------*/
#define	cRUT_DISCONNECT_FORCED	cRUT_CONNECT_FORCED


/*-----------------------------------------------------
 * FINS Message Method --- SETCOMSTAT
 *-----------------------------------------------------*/
/* parity */
#define	cRUT_PARITY_NONE	'N'
#define	cRUT_PARITY_ODD		'O'
#define	cRUT_PARITY_EVEN	'E'
#define	cRUT_PARITY_MARK	'M'
#define	cRUT_PARITY_SPACE	'S'

/* command parameter */
typedef struct {
	tBigEndian	baudRate1;
	tBigEndian	baudRate2;
	BYTE		byteSize;
	BYTE		stopBits;
	BYTE		parity;
} tRutSetCOMStatCommandParameter, *pRutSetCOMStatCommandParameter;


/*-----------------------------------------------------
 * FINS Message Method --- GETSTAT
 *-----------------------------------------------------*/
/* response parameter */
typedef tRutSetCOMStatCommandParameter	tRutGetCOMStatResponseParameter;
typedef pRutSetCOMStatCommandParameter	pRutGetCOMStatResponseParameter;


/*-----------------------------------------------------
 * FINS Message Method --- GETCOMERROR
 *-----------------------------------------------------*/
/* COM error */
typedef enum {
	eCOMError_None,
	eCOMError_Framing,
	eCOMError_IO,
	eCOMError_OverRun,
	eCOMError_ReceiveBufferFull,
	eCOMError_SendBufferFull,
	eCOMError_Parity,
	eCOMError_Unknown
} tRutCOMError, *pRutCOMError;

/* response parameter */
typedef struct {
	BYTE	errorCode;
} tRutGetCOMErrorResponseParameter, *pRutGetCOMErrorResponseParameter;


/*-----------------------------------------------------
 * FINS Message Method --- APPNOTIFY
 *-----------------------------------------------------*/
/* code */
#define	cRUT_NOTIFY_CONNECTED		0x0001
#define	cRUT_NOTIFY_DISCONNECTED	0x0002
#define	cRUT_NOTIFY_LINESTAT		0x0003
#define	cRUT_NOTIFY_BREAK			0x0004
#define	cRUT_NOTIFY_NTLKERROR		0x0005

/* NTLK error */
#define cNTLKERROR_NONE				0x0000
#define cNTLKERROR_PARITY			0x0001
#define	cNTLKERROR_FRAMING			0x0002
#define	cNTLKERROR_OVERRUN			0x0004
#define	cNTLKERROR_WRITEERROR		0x0008

/* parameter */
typedef struct {
	tBigEndian	param1;
	tBigEndian	param2;
	tBigEndian	param3;
} tRutAppNotifyParameter, *pRutAppNotifyParameter;

/*-----------------------------------------------------
 * FINS Message Method --- GETRUTSTAT
 *-----------------------------------------------------*/
/* status mode */
typedef enum {
	eStatusMode_Transfer,
	eStatusMode_Command,
	eStatusMode_EscapeEntered,
	eStatusMode_EscapeContinue,
	eStatusMode_EscapeFinished
} tStatusMode;
/* connect status */
typedef enum {
	eConnectStatus_Initial,
	eConnectStatus_NotConnected,
	eConnectStatus_Connected,
	eConnectStatus_ConnectForced
} tConnectStatus;
/* response parameter */
typedef struct {
	BYTE		connectMode;
	FINSADDR	connectedNode;
	BYTE		statusMode;
	BYTE		dummy;
} tRutGetRUTStatResponseParameter, *pRutGetRUTStatResponseParameter;

/*-----------------------------------------------------
 * FINS Message Method --- GETNTLKSTAT
 *-----------------------------------------------------*/
#define cRUTNTLKMODESET_ERRORHANDLINGON		0x01	/* Don't Send */
#define cRUTNTLKMODESET_ERRORHANDLINGOFF	0x00	/* Send */
#define	cRUTNTLKMODESET_RSAUTOCTRL			'A'		/* Auto */
#define	cRUTNTLKMODESET_RSMANCTRL			'M'		/* Manual */

typedef struct {
	tRutSetCOMStatCommandParameter RutSetCOMStatCommandParameter;	/* ComStat Struct */
	BYTE byIsSendErrorHandling;	/* cRUTNTLKMODESET_ERRORHANDLINGON or cRUTNTLKMODESET_ERRORHANDLINGOFF */
	BYTE byRSControlMode;		/* cRUTNTLKMODESET_RSAUTOCTRL or cRUTNTLKMODESET_RSMANCTRL */
} tGetNtlkStatParameter, *pGetNtlkStatParameter;

/*-----------------------------------------------------
 * FINS Message Method --- SETNTLKSTAT
 *-----------------------------------------------------*/
typedef struct {
	tRutSetCOMStatCommandParameter RutSetCOMStatCommandParameter;	/* ComStat Struct */
	BYTE byIsSendErrorHandling;	/* cRUTNTLKMODESET_ERRORHANDLINGON or cRUTNTLKMODESET_ERRORHANDLINGOFF */
	BYTE byRSControlMode;		/* cRUTNTLKMODESET_RSAUTOCTRL or cRUTNTLKMODESET_RSMANCTRL */
	BYTE byUnitNo;				/* 0x00〜0x07 */
} tSetNtlkStatParameter, *pSetNtlkStatParameter;

/*-----------------------------------------------------
 * Serial Message I/F
 *-----------------------------------------------------*/
#define	cSERIALMSG_CMD_DELIMITER		"*"
#define	cSERIALMSG_CMD_DELIMITER_CODE	'*'
#define cSERIALMSG_CMD_TERMINATER_CODE	0x0D

#define	cSERIALMSG_CMD_DELIMITER_LNG	1
#define cSERIALMSG_CMD_TERMINATER_LNG	1


/*-----------------------------------------------------
 * Serial Message I/F Method --- CONNECTFORCED
 *-----------------------------------------------------*/
#define cSERIALMSG_CMD_CONNECTFORCED	"CH"


/*-----------------------------------------------------
 * Serial Message I/F Method --- DISCONNECTFORCED
 *-----------------------------------------------------*/
#define cSERIALMSG_CMD_DISCONNECTFORCED	"RS"


/*-----------------------------------------------------
 * Serial Message I/F Method --- ECHOBACK
 *-----------------------------------------------------*/
#define cSERIALMSG_CMD_ECHOBACK			"TS"


/*-----------------------------------------------------
 * Serial Message I/F Method --- INFO
 *-----------------------------------------------------*/
#define cSERIALMSG_CMD_INFO				"MM"


/*-----------------------------------------------------
 * Serial Message I/F Method --- EXIT COMMAND MODE
 *-----------------------------------------------------*/
#define cSERIALMSG_CMD_EXIT         	"EX"


#ifdef __cplusplus
};
#endif /* __cplusplus */

#endif /* _RUTMETHODDEFS_H_ */
