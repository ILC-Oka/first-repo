#ifndef __FINSGATEWAY_DUMMY_H___
#define __FINSGATEWAY_DUMMY_H___
#include "Fgw/finshead.h"
#include "Fgw/fins.h"
#ifdef __cplusplus
extern "C" {
#endif

//typedef BYTE FGWBOOL;
typedef BOOL FGWBOOL;

//EmErrorId.h
#define IDS_InvalidEventPortName        1
#define IDS_NoMoreEventPort             2
#define IDS_InvalidEventHandle          3
#define IDS_NoSetExecuteVersion         4
#define IDS_OutbreakOfException         5
#define IDS_FailInDetachBaseObject      6
#define IDS_OutOfEventRangeOnSend       7
#define IDS_NoEventPortToSend           8
#define IDS_FailInSendBaseObject        9
#define IDS_illegalBaseObject           10
#define IDS_OutbreakOfTimeoutForEvent   11
#define IDS_FailInReceiveEvent          12
#define IDS_ExecuteVersionAlreadylocked 13
#define IDS_NotSupportedVersion         14
#define IDS_InvalidMemoryPortName       15
#define IDS_AlreadyOpenedMemoryPort     16
#define IDS_illegalMemorySize           17
#define IDS_FailInOpenFile              18
#define IDS_NoMoreMemoryPort            19
#define IDS_FailInAttachMemory          20
#define IDS_AlreadyExistedMemory        21
#define IDS_InvalidMemoryHandle         22
#define IDS_FailInReleaseMemoryRecord   23
#define IDS_FailInDetachMemory          24
#define IDS_InvalidEmAddress            25
#define IDS_FirstOffsetOutOfMemoryRange 26
#define IDS_InsufficientReadBuffer      27
#define IDS_FailInGetMutex              28
#define IDS_InsufficientWriteData       29
#define IDS_BitNeitherOneNorZero        30
#define IDS_FailInSendEventOnWrite      31
#define IDS_NotWordTypeOfFactor         32
#define IDS_NoMoreWideConditionPool     33
#define IDS_InvalidEmAddressForData     34
#define IDS_OutOfEventRangeOnCondition  35
#define IDS_NotSetConditionID           36
#define IDS_FailInAttachConditionToFree 37
#define IDS_NotOneNumberOfFactor        38
#define IDS_BitTypeOnCondition          39
#define IDS_OddOffsetOnDwordCondition   40
#define IDS_FailInAttachConditionToMemory 41
#define IDS_NoMoreNormalConditionPool   42
#define IDS_LastOffsetOutOfMemoryRange  43
#define IDS_NotWindowHandle             44
#define IDS_AlreadySetToPostThread      45
#define IDS_AlreadySetToPostWindow      46
#define IDS_FailInPostThreadMessage     47
#define IDS_FailInPostWindowMessage     48
#define IDS_InvalidConstant1            49
#define IDS_InvalidConstant2            50
#define IDS_ProcessEventInfoOutOfOrder  51
#define IDS_FailInAllocMemory           52
#define IDS_TooLongFilePath             53
#define IDS_NotExistConditionFile       54
#define IDS_AlreadyOpenedEventPort      55
#define IDS_NoMoreEventPool             56
#define IDS_InsufficientReceiveBuffer   57
#define IDS_DisableSetEventCond         58
#define IDS_NotExistAccessMethod        59
#define IDS_FailOpenMethod              60
#define IDS_FailCloseMethod             61
#define IDS_FailReadMethod              62
#define IDS_FailWriteMethod             63
#define IDS_FailReadExMethod            64
#define IDS_FailWriteExMethod           65
#define IDS_FailJudgeMethod             66
#define	IDS_InvalidMethodParameter		67

//FinsResp.h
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

#define	SRES_OK					0x00	/* 						*/
#define	SRES_OK_STOP			0x01	/* 					*/
#define	SRES_YOU_NOT_ADD		0x01	/* 	*/
#define	SRES_NO_APPO_UNIT		0x02	/* 				*/
#define	SRES_HE_NOT_ADD			0x03	/* 	*/
#define	SRES_BUF_BUSY			0x04	/* 				*/
#define	SRES_RES_TOUT			0x05	/* 		*/
#define	SRES_ROUTE_ERR			0x06	/* 					*/

#define	SRES_COM_CTRL_ERR		0x01	/* 			*/
#define	SRES_PC_ERR				0x02	/* 					*/
#define	SRES_APPO_CTRL_ERR		0x03	/* 			*/
#define	SRES_NON_UNIT			0x08	/* 			*/

typedef HANDLE	HNET;

/*for compatibility*/
typedef FINSADDR FINSADR, *PFINSADR, *LPFINSADR;

//evtmem.h
#define EM_CURRENT_MAJOR_VERSION	1
#define EM_CURRENT_MINOR_VERSION	0

//FgwError.h
void FgwError_new();
HANDLE FgwMsgLog_new();
FGWBOOL FgwMsgLog_addCaptureUnit(UNITID unitId);
FGWBOOL WINAPI Fins_requestVersion( BYTE	byMajor, BYTE byMinor );
HNET WINAPI	Fins_new( BYTE byUnitAddr, LPCSTR lpszUnitName );
HNET WINAPI Fins_newReservedUnit( LPCSTR	lpszUnitName );
HNET WINAPI	Fins_duplicateHandleForSender( UNITID unitId, LPCSTR nameStr );
int	WINAPI Fins_delete(	HNET hNet );
int	WINAPI Fins_sendData( HNET hNet, LPFINSHEAD	lpHead, LPVOID lpvMessage, DWORD dwMesLen );
int	WINAPI Fins_receiveData( HNET hNet, LPFINSHEAD lpHead, LPVOID lpvMessage, DWORD	dwMesLen, DWORD	dwTimeLimit	);
event_id WINAPI Fins_getEventHandle( HNET argHNet );

int	WINAPI FinsHead_compose( LPFINSHEAD	lpHead, BYTE icfBits, LPFINSADDR lpAddr, int nSid );
void FgwError_clear();
int Fins_getAndRemoveReceivedDataWithNoWait( HNET argHNet,LPFINSHEAD head,LPVOID message,DWORD messageLength);
//FGWBOOL WINAPI Em_getBytesBuffer(pEM_ADDRESS psAddress,	PDWORD pdwNumberOfBytesBuf);
//FGWBOOL WINAPI Em_writeMemory( HANDLE hMem, pEM_ADDRESS	psAddr,	PVOID pvData, DWORD	 dwNumberOfBytesData);
//FGWBOOL WINAPI Em_requestVersion( BYTE byMajor, BYTE byMinor);
DWORD FgwError_getLastError();
//HANDLE WINAPI Em_openMemory( LPSTR lpszMemName, PVOID pvBaseAddr);
//FGWBOOL WINAPI Em_closeMemory( HANDLE hMem);
//FGWBOOL WINAPI Em_readMemory(HANDLE	hMem, pEM_ADDRESS psAddr, PVOID pvBuf, DWORD dwNumberOfBytesBuf);

//int GetPrivateProfileString(const char*,const char*,const char*,char *,	int,const char*	);
//FGWBOOL WritePrivateProfileString( const char* section, char* entry, char* value,const char* fileName);

#ifdef __cplusplus
}
#endif

#endif //__FINSGATEWAY_DUMMY_H___
