/////////////////////////////////////////////////////////

#define LGRAPH_RUN
#include "LGraph.h"

#ifndef NS_TASK		// for RUN
#include "SetTime.h"
#endif

#include "run_global.h"

#include "run_window.h"

#include "run_dll.h"

/////////////////////////////////////////////////////////

DllExport ULONG WINAPI PNLOpenVlinks(PPANEL_RUN_GLOBAL pprgGlobal, int nMode, int nPC, int nPlace);
DllExport void WINAPI PNLCloseVlinks(PPANEL_RUN_GLOBAL pprgGlobal, int nPC);

DllExport short WINAPI PNLGetIndex(PPANEL_RUN_GLOBAL pprgGlobal, long lAdrs, int nPC);

#ifndef	_LINUX
DllExport short WINAPI PNLGetIndexDirect(PPANEL_RUN_GLOBAL pprgGlobal, long lAdrs, int nPC);
#endif

DllExport void WINAPI PNLReleaseProject(HWND hWnd, PPANEL_RUN_GLOBAL pprgGlobal);
DllExport int WINAPI PNLLoadProject(HWND hWnd, PPANEL_RUN_GLOBAL pprgGlobal);

#ifdef	_LINUX
DllExport unsigned long WINAPI PNLTimeMinus(TIMESTAMP *ptsOne1, TIMESTAMP *ptsOne2);
#else //_LINUX
DllExport unsigned __int64 WINAPI PNLTimeMinus(FILETIME *pftOne1, FILETIME *pftOne2);
#endif//_LINUX
DllExport int WINAPI PNLVLA_SendMsgN(PPANEL_RUN_WINDOW pprwGlobal, ULONG ulCM, ULONG ulCg, 
		ULONG ulFunc, ULONG ulSeq, ULONG ulSize, PCHAR pcData,
		ULONG ulTime, HANDLE hVlk, int nPlace, int nPC, ULONG ulCmdNum);
DllExport int WINAPI PNLVLA_RecvMsgN(PPANEL_RUN_WINDOW pprwGlobal, ULONG ulCM, ULONG *pulRet, 
		ULONG *pulSeq, ULONG *pulSize, PCHAR pcData, ULONG ulTime, 
		HANDLE hVlk, int nPlace, int nPC);
DllExport int WINAPI PNLEntmon(PPANEL_RUN_WINDOW pprwGlobal, int nCM, int nPC);
DllExport int WINAPI PNLDisentmon(PPANEL_RUN_WINDOW pprwGlobal, int nCM, int nPC);
DllExport int WINAPI PNLConnectCM(PPANEL_RUN_WINDOW pprwGlobal, int nCM, int nPC);
DllExport int WINAPI PNLDisconnectCM(PPANEL_RUN_WINDOW pprwGlobal, int nCM, int nPC);
DllExport int WINAPI PNLStartMonitor(PPANEL_RUN_WINDOW pprwGlobal, int nPC,int nMode);
DllExport int WINAPI PNLStopMonitor(PPANEL_RUN_WINDOW pprwGlobal, int nPC);
DllExport int WINAPI PNLRequestMon(PPANEL_RUN_WINDOW pprwGlobal, int nPC);
DllExport int WINAPI PNLReceiveMon(PPANEL_RUN_WINDOW pprwGlobal, int nPC);

DllExport int WINAPI PNLPageStart(PPANEL_RUN_WINDOW pprwGlobal,BOOL bProjFirst);
DllExport WORD WINAPI PNLIsNumValid(PNUM_NUM pnumV);
DllExport short WINAPI PNLGetLocalWord(PPANEL_RUN_WINDOW pprwGlobal, int nPC, int nCM, WORD wNum, WORD *pwData );
DllExport short WINAPI PNLGetLocalLong(PPANEL_RUN_WINDOW pprwGlobal, int nPC, int nCM, WORD wNum, long *plData );
#ifndef	_LINUX
DllExport short WINAPI PNLGetLocalFloat(PPANEL_RUN_WINDOW pprwGlobal, int nPC, int nCM, WORD wNum, float *pfData);
#endif

DllExport WORD WINAPI PNLIsNumValid(PNUM_NUM_RUN pnumrV);
DllExport WORD WINAPI PNLIsNumDisp(PNUM_NUM_RUN pnumrV);
DllExport short WINAPI PNLIsNumData(PNUM_NUM pnumV, void *pvData);
DllExport short WINAPI PNLIsNumrData(PNUM_NUM_RUN pnumrV, void *pvData);
DllExport short WINAPI PNLSetNumData(PADDRESS_NUM paddressV, PNUM_NUM_RUN pnumrV, PPANEL_RUN_WINDOW pprwGlobal, WORD wType );
DllExport int WINAPI PNLSetDataAllPage(HWND hWnd, PPANEL_RUN_WINDOW pprwGlobal);
DllExport int WINAPI PNLSetDataAllProj(HWND hWnd, PPANEL_RUN_GLOBAL pprgGlobal);

DllExport void WINAPI PNLAdrCopy2NumDefault(PNUM_NUM_RUN pnumrV, PADDRESS_NUM paddressV, WORD *pwNum,short nDataValid);
DllExport void WINAPI PNLAdrCopy2NumDefaultLocal(PNUM_NUM_RUN pnumrV, PADDRESS_NUM paddressV, WORD *pwNum,short nDataValid);
DllExport void WINAPI PNLAdrCopy2NumDefaultTagDevice(PNUM_NUM_RUN pnumrV, PADDRESS_NUM paddressV, WORD *pwNum,short nDataValid);
DllExport void WINAPI PNLSetDataAllPageDefault(HWND hWnd, PPANEL_RUN_GLOBAL pprgGlobal, PPANEL_RUN_WINDOW pprwGlobal);
void WINAPI PNLRecalcLocalDev(HWND hWnd, PPANEL_RUN_GLOBAL pprgGlobal,PPANEL_RUN_WINDOW pprwGlobal);

DllExport void WINAPI PNLAdr2Local(WORD *pwLocalNum, PADDRESS_NUM paddressV, int nCM,
				ULONG *pulCount, ULONG *pulSize, PPANEL_RUN_GLOBAL pprgGlobal, 
				PRECV_MON prmVal, PENT_MON_HOST pemhLocal, int nDataType );
DllExport void WINAPI PNLAdr2LocalAddress(WORD *pwLocalNum, PADDRESS_NUM paddressV, int nCM,
				ULONG *pulCount, ULONG *pulSize, PPANEL_RUN_GLOBAL pprgGlobal, 
				PRECV_MON prmVal, PENT_MON_HOST pemhLocal);
DllExport void WINAPI PNLAdr2TagDevice(WORD *pwLocalNum, PADDRESS_NUM paddressV, int nCM,
				ULONG *pulCount, ULONG *pulSize, PPANEL_RUN_GLOBAL pprgGlobal, 
				PRECV_MON prmVal, PENT_MON_HOST pemhLocal,long lOffset);
				
DllExport int WINAPI PNLSetLocalDeviceAll(PPANEL_RUN_WINDOW pprwGlobal, int nPC, int nCM, PRECV_MON prmVal, ULONG *pulSize, PENT_MON_HOST pemhLocal,int nMode);
DllExport short WINAPI PNLSetLocalWord(PPANEL_RUN_WINDOW pprwGlobal, int nPC, int nCM, PADDRESS_NUM paddressV, WORD wNum, WORD *pwData);
DllExport short WINAPI PNLSetLocalLong(PPANEL_RUN_WINDOW pprwGlobal, int nPC, int nCM, PADDRESS_NUM paddressV, WORD wNum, long *plData);
DllExport short WINAPI PNLSetLocalFloat(PPANEL_RUN_WINDOW pprwGlobal, int nPC, int nCM, PADDRESS_NUM paddressV, WORD wNum, float *pfData);
DllExport int WINAPI PNLReadSend(PPANEL_RUN_WINDOW pprwGlobal, PPANEL_RUN_GLOBAL pprgGlobal, int nPC, PPANEL_VLK_MSG ppvmMsg);
DllExport int WINAPI PNLReadReceive(HWND hWnd, PPANEL_RUN_WINDOW pprwGlobal, PPANEL_RUN_GLOBAL pprgGlobal, int nPC, PPANEL_VLK_MSG ppvmMsg);
DllExport void WINAPI PNLSetDataDefault(HWND hWnd, PPANEL_DATA ppdOrg, PPANEL_RUN_GLOBAL pprgGlobal, PPANEL_RUN_WINDOW pprwGlobal, short nDataValid);

BOOL GetHostAllData( void* );


/*****************************************************************************/
/*  アラーム関数呼び出し													 */
/*****************************************************************************/
void *AlmInit(void*,WORD,int *,int *, short);
void  AlmQuit(void*);
#ifdef FILETIME_VERSION
void  AlmCheck(void*,FILETIME *,WORD,short);
#else
void  AlmCheck(void*,time_t *,WORD,short);
#endif
int   AlmSave(void*,short nType);
void  AlmSetAddress(void*,short,short);
int   AlmGetMessage(void*,WORD,WORD,TCHAR*);
void  AlmClear(void*,short);

/*****************************************************************************/
/*  トレンド関数呼び出し													 */
/*****************************************************************************/
void *TrendInit(void*,int *, int);
void  TrendQuit(void*);
#ifdef FILETIME_VERSION
void  TrendCheck(void*,FILETIME *);
#else
void  TrendCheck(void *pHandle,TIMESTAMP *fTime, int nType);
#endif
void  TrendSetAddress(void*,short);
int   TrendDataAccess(void*,short,short);


/*****************************************************************************/
/*  [NSV720]操作ログ関数呼び出し 2008.2.18									 */
/*****************************************************************************/
void *OpelogInit(void*,int *, int);
void  OpelogCheck(void*);
void  OpelogSetAddress(void*,short);
void  OpelogQuit(void*);

/*****************************************************************************/
/*  [NSV850]NEXトラブルシュータ関数呼び出し 2010.10.15						 */
/*****************************************************************************/
void *NexTSInit( void*, int*, int );
void  NexTSCheck( void* );
void  NexTSSetAddress( void*, short );
void  NexTSQuit( void* );

/*****************************************************************************/
/*	以降、NS Ver6.00用に追加							 					 */
/*****************************************************************************/
SHORT WINAPI PNLGetSRAM_L(void *pHandle,ULONG ulTop, ULONG ulNum,PSHORT psValue);
SHORT WINAPI PNLSetSRAM_L(void *pHandle,ULONG ulTop, ULONG ulNum,PSHORT psSend);
SHORT WINAPI PNLInfoSRAM_L(void *pHandle,ULONG ulType, ULONG *pulTop, ULONG *pulMax, ULONG ulMode);
void PNLCheckCFRemain( PPANEL_RUN_GLOBAL pprgGlobal );		///< ﾒﾓﾘｶｰﾄﾞ残容量ﾁｪｯｸ
#ifdef _LINUX
//=========================================================
// [NSV3 Porting] Declaration of PNLCheckUSBRemain function
//=========================================================
void PNLCheckUSBRemain( PPANEL_RUN_GLOBAL pprgGlobal );
#endif/*_LINUX*/
/*****************************************************************************/
/*	以降、NS Ver6.10用に追加							 					 */
/*****************************************************************************/
long WINAPI PNLGetDatalogInterval(PPANEL_RUN_GLOBAL pprgGlobal);	// [NSV620]通信性能改善用

/*****************************************************************************/
/*	以降、NS Ver6.5用に追加							 					 */
/*****************************************************************************/
BOOL PNLAllocPlcAreaList (PPANEL_RUN_GLOBAL pprgGlobal);
void PNLFreePlcAreaList(PPANEL_RUN_GLOBAL pprgGlobal);

