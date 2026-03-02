/*
 *	Copyright (c) 1995,96 OMRON Corporation.
 *	All rights reserved.
 */

/*	NOTICE : THIS FILE INCLUDES JAPANESE CODE */

#ifndef _FINSGW_H_
#define _FINSGW_H_

#include <Fgw/FgwGenericType.h>
#include <Fgw/finshead.h>
#include <Fgw/FgwTimer.h>
#include <stdlib.h>		//pid_t
//#include <FinsLog.h>

#ifdef __cplusplus
extern "C" {
#endif /*__cplusplus*/

/*
=====================================================================
 C P U  &  N E T W O R K   P R O V I D E R S   N A M  E 
=====================================================================
*/
#define FG_UNITNAME_CPU				"CpuUnit"

#define FG_UNITNAME_SYSMACLINK		"SysmacLink"
#define FG_UNITNAME_ETHERNET		"EtnUnit"
#define	FG_UNITNAME_SERIAL			"SerialUnit"
#define	FG_UNITNAME_CONTROLLERLINK	"Controller Link"
#define	FG_UNITNAME_SYSNET			"Sysnet Unit"
#define FG_UNITNAME_SYSMACALPHA		"SysmacBoard"

/*
=====================================================================
 B A S I C   C O N S T A N T   D E F I N I T I O N S
=====================================================================
*/
/*
 * Function return value (Prefix "Fins_")
 */
#define C_RETURN_CODE_SUCCESS					0
#define C_RETURN_CODE_FAILED					-1

/*
 * icfBits values for FinsHead_compose()
 */
#define C_NEED_RESPONSE					C_FINS_PCI_ICF_NEED_RESPONSE
#define C_NO_ACK_RESPONSE				C_FINS_PCI_ICF_NO_ACK_RESPONSE

/*
 * Version control 
 */
#define FGW_STARTUP()	Fins_requestVersion(FGW_CURRENT_MAJOR_VERSION, FGW_CURRENT_MINOR_VERSION)

/*
=====================================================================
 B A S I C   T Y P E   D E F I N I T I O N S
=====================================================================
*/
typedef HANDLE	HNET;


//Information for connected units
typedef struct _Connect_Info_Struc {
	BYTE		byUnitAddr;	//Unit Address
	char		szUnitName[MAX_COMMENT_SIZE]; //Unit Name
} CONNECTINFO, *PCONNECTINFO;

typedef struct _Network_Info_Struc {
	char		szName[MAX_COMMENT_SIZE];	//Network Name
	FINSADDR	transport; // FINS Address
	DWORD		dwMessageSize; //message size without header
} NETINFO, *PNETINFO;

#if 0
/* 
 * call back proc on discard a message
 *		nErrCode:	error code （same as error log）
 *		pFinsPci:	FINS header	(ICF～SID)
 *		lpvMessage:	FINS data	(MRC|SRC|MRES|SRES to end）
 *		dwSize:		FINS data size
 */
typedef VOID (* ERR_PROC)(ERRLOG	nErrCode, \
						PFINSPCI	pFinsPci, \
						LPVOID		lpvMessage, \
						DWORD		dwSize);
#endif //0

/*
******************************************************************************
 	P R O T O T Y P E S
******************************************************************************
*/

#ifdef	_EXPORT_FINS_API_
#define _EXPORT	__declspec(dllexport)
#define _EXTERN
#else
#define _EXPORT	__declspec(dllimport)
#define _EXTERN	extern
#endif 

#if 0
/*
;-----------------------------------------------------------------------------
; Fins_getVersion()
;
; DESCRIPTION:	get the release version of DLL
;
; ENTRY:		non
;=============================================================================
*/
_EXPORT FGW_VERSION WINAPI Fins_getVersion(VOID);
#endif //0
/*
;-----------------------------------------------------------------------------
; Fins_requestVersion()
;=============================================================================
*/
EXPORT BOOL WINAPI Fins_requestVersion(
						BYTE		byMajor, 
						BYTE		byMinor
					);
/*
;-----------------------------------------------------------------------------
; Fins_new()
;=============================================================================
*/
EXPORT HNET WINAPI	Fins_new(
						BYTE		byUnitAddr, 
						LPCSTR		lpszUnitName
					);
/*
;-----------------------------------------------------------------------------
; Fins_newReservedUnit()
;=============================================================================
*/
EXPORT HNET WINAPI Fins_newReservedUnit(
						LPCSTR		lpszUnitName
					);
EXPORT HNET WINAPI	Fins_duplicateHandleForSender(
	UNITID		unitId, 
	LPCSTR		nameStr
	);
/*
;-----------------------------------------------------------------------------
; Fins_delete()
;=============================================================================
*/
EXPORT int	WINAPI Fins_delete(
						HNET 		hNet
					);
/*
;-----------------------------------------------------------------------------
; Fins_sendData()
;=============================================================================
*/
EXPORT int Fins_sendDataEx(
	HNET argHNet,
	LPFINSHEAD head,
	LPVOID message,
	DWORD messageLength,
	DWORD timeout					/*QNX: milisecond */
	);
EXPORT int	WINAPI Fins_sendData(
						HNET		hNet, 
						LPFINSHEAD	lpHead, 
						LPVOID		lpvMessage, 
						DWORD		dwMesLen
					);
/*
;-----------------------------------------------------------------------------
; Fins_receiveData()
;=============================================================================
*/
EXPORT	int	WINAPI Fins_receiveData(
						HNET		hNet, 
						LPFINSHEAD	lpHead, 
						LPVOID		lpvMessage, 
						DWORD		dwMesLen, 
						DWORD		dwTimeLimit
					);
//==========================================================
//==========================================================
EXPORT int Fins_changeNetworkProvider(
	HNET hNet,
	BYTE nodeId,
	DWORD messageSize
	);
#if 0
/*
;-----------------------------------------------------------------------------
; Fins_requestRoutingChangeEvent()
;=============================================================================
*/
_EXPORT int	WINAPI Fins_requestRoutingChangeEvent(
						HNET 		hNet 
					);
/*
;-----------------------------------------------------------------------------
; Fins_getTaddress()
;=============================================================================
*/
_EXPORT	int	WINAPI Fins_getTaddress(
						HNET		hNet, 
						LPFINSADDR	lpFinsTaddress 
					);
#endif //0
/*
;-----------------------------------------------------------------------------
; FinsHead_compose()
;=============================================================================
*/
EXPORT int	WINAPI FinsHead_compose(
						LPFINSHEAD	lpHead, 
						BYTE		icfBits, 
						LPFINSADDR	lpAddr, 
						int			nSid
					);
//==========================================================
// FinsHead_composeLocalMessage
//==========================================================
EXPORT int WINAPI FinsHead_composeLocalMessage(
	HNET		argHNet,
	BYTE		byLocalDU, 
	LPFINSHEAD	lpHead, 
	BYTE		icfBits, 
	LPFINSADDR	lpAddr, 
	int		nSid
	);
/*
;-----------------------------------------------------------------------------
; FinsHead_composeResponse()
;=============================================================================
*/
EXPORT	int	WINAPI FinsHead_composeResponse(
						LPFINSHEAD	lpResHead,
						LPFINSHEAD	lpComHead
					);
/*
;-----------------------------------------------------------------------------
; Fins_IsOwnMessage()
;=============================================================================
*/
EXPORT BOOL WINAPI Fins_IsOwnMessage(
						HNET		hNet,
						LPFINSHEAD	lpHead
					);
/*
;-----------------------------------------------------------------------------
; Fins_getNetworkInfo()
;=============================================================================
*/
EXPORT int WINAPI Fins_getNetworkInfo(
	HNET		hNet, 
	PNETINFO	pNetInfo, 
	DWORD		cbNetworks
	);
/*
;-----------------------------------------------------------------------------
; Fins_getConnectUnits()
;=============================================================================
*/
EXPORT int WINAPI Fins_getConnectUnits(
						HNET			hNet, 
						PCONNECTINFO	pConnectInfo, 
						DWORD			cbUnits
					);

#if defined(cFgwPlatform_QNX)
//==========================================================
// Fins_queryLocalDestinationSystemId (FinsGateway QNX only)
//==========================================================
EXPORT BOOL Fins_queryLocalDestinationSystemId(	//QNX only
	HNET argHNet,			//in:
	LPFINSHEAD head,	//in/out:caution! function changes this var.
	pid_t* destProcess,	//out: peer receiver process
	char** const destName	//out: peer unit name(static area on this function)
	);
#endif //defined(cFgwPlatform_QNX)
//-----------------------------------------------------------------------------
// Fins_sendEventData()
//-----------------------------------------------------------------------------
EXPORT int WINAPI Fins_sendEventDataEx(
	HNET		argHNet,
	USHORT		usEventType,
	BYTE		byLocalDU,
	LPVOID		lpvMessage,
	DWORD		dwMesLen,
	DWORD		timeout			/*QNX: milisecond */
	);
EXPORT int WINAPI Fins_sendEventData(
	HNET		argHNet,
	USHORT		usEventType,
	BYTE		byLocalDU,
	LPVOID		lpvMessage,
	DWORD		dwMesLen
	);
//-----------------------------------------------------------------------------
// Fins_sendIoctlData()
//-----------------------------------------------------------------------------
EXPORT int WINAPI Fins_sendIoctlDataEx(
	HNET argHNet,
	USHORT		usIoctlType,
	BYTE		byLocalDU,
	LPVOID		lpvMessage,
	DWORD		dwMesLen,
	DWORD		timeout			/*QNX: milisecond*/
	);
EXPORT int WINAPI Fins_sendIoctlData(
	HNET argHNet,
	USHORT		usIoctlType,
	BYTE		byLocalDU,
	LPVOID		lpvMessage,
	DWORD		dwMesLen
	);
#if 0
/*
;-----------------------------------------------------------------------------
; Fins_queryRelayAddress()
;=============================================================================
*/
_EXPORT	ERRLOG	WINAPI Fins_queryRelayAddress(
						HNET		hNet,
						LPFINSHEAD	lpHead
					);

/*
;-----------------------------------------------------------------------------
; Fins_getMessageSize()
;=============================================================================
*/
_EXPORT	int	WINAPI Fins_getMessageSize(
						HNET		hNet
					);
/*
;-----------------------------------------------------------------------------
; Fins_BroadcastEventToNetworkProviders()
;=============================================================================
*/
_EXPORT int WINAPI Fins_BroadcastEventToNetworkProviders(
						HNET		hNet, 
						LPVOID		lpvMessage,
						DWORD		dwMesLen,
						BYTE		byExceptUnit
					);
/*
;-----------------------------------------------------------------------------
; Fins_getEventHandle()
;=============================================================================
*/
_EXPORT HANDLE	WINAPI Fins_getEventHandle(
						HNET		hNet
					);
/*
;-----------------------------------------------------------------------------
; Fins_setMessageOnArrival()
;=============================================================================
*/
_EXPORT BOOL WINAPI Fins_setMessageOnArrival(
						HNET		hNet, 
						HWND		hWnd,
						UINT		uMsg
					);
/*
;-----------------------------------------------------------------------------
; Fins_setThreadMessageOnArrival()
;=============================================================================
*/
_EXPORT BOOL WINAPI Fins_setThreadMessageOnArrival(
						HNET		hNet, 
						DWORD		dwThreadId, 
						UINT		uMsg
					);
/*
;-----------------------------------------------------------------------------
; Fins_clearMessageOnArrival()
;=============================================================================
*/
_EXPORT BOOL WINAPI Fins_clearMessageOnArrival(
						HNET		hNet
					);
#endif //0

/*------------------------------------------
 * QNX timeout feature on signal
 *------------------------------------------*/
#if 0
EXPORT void Fins_defaultSigalrmHandler();
EXPORT BOOL Fins_setTimer(
	HNET argHNet,
	DWORD milisecond
	);
EXPORT BOOL Fins_resetTimer(
	HNET argHNet
	);
#endif //0
EXPORT BOOL Fins_getMyUnitId(
	HNET argHNet,
	UNITID* unitId
	);
#if defined(cFgwPlatform_QNX)
EXPORT pFgwTimerObj Fins_getTimerObject(
	HNET argHNet
	);
EXPORT BOOL Fins_setTimerObject(
	HNET argHNet,
	pFgwTimerObj timerObj
	);
#endif //defined(cFgwPlatform_QNX)

//==================================================
//	FgwString_convertStringToFinsaddress
// convert string FINS address to FINSADDR
// e.g. "0.0.0" -> net 0, node 0, unit 0
//==================================================
BOOL FgwString_convertStringToFinsaddress( 
	char *string,
	LPFINSADDR addr,
	BOOL* useLocalUnit,
	UNITID* localUnitId
	);

//-----------------------------------------------------------
//-----------------------------------------------------------
int FgwMsgManip_makeResponse(
	BYTE* command,
	BYTE* response,
	BYTE mres,
	BYTE sres
	);
//-----------------------------------------------------------
//-----------------------------------------------------------
int FgwMsgManip_makeResponse2(
	BYTE* command,
	BYTE* response,
	USHORT responseCode
	);

//-----------------------------------------------------------
//-----------------------------------------------------------
typedef enum { 
	eRouteClear_Local, 
	eRouteClear_Relay, 
	eRouteClear_Both 
} tRouteClearDirection;

#undef _EXTERN
#undef _EXPORT

#ifdef __cplusplus
}
#endif /*__cplusplus*/

#endif	/*_FINSGW_H_*/
