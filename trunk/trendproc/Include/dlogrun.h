/*
 * dlogrun.h
 *
 *  Created on: 22-Aug-2018
 *      Author: ashish
 */

#ifndef INCLUDE_DLOGRUN_H_
#define INCLUDE_DLOGRUN_H_

/*
 * dlogrun.h
 *
 *  Created on: 22-Aug-2018
 *      Author: ashish
 */

/*
#ifndef COMMONV3_INCLUDE_DLOGRUN_H_
#define COMMONV3_INCLUDE_DLOGRUN_H_
*/
//	データログタスク専用構造体
//
/**
* @file DlogRun.h
* データログタスク実行に必要な共通定義
* 全体的な設定を保持するGlobal変数用構造体を含む
*/

#define NS_TASK		// for TrendProc

/*
#ifndef _PNLRUN_INC
#define _PNLRUN_INC 1
*/
//#include <rcdllh.h>
//#include <pnlcomm.h>
//#include <pnlfile.h>
//#include <maui/maui.h>
//#include <time.h>


////////////////////////////////////////////////////////////////////////////////////
// RUN / TrendProc 共通部分　その１
//#include "run_tproc.h"	// Run.hとdlogrun.hの共通部


////////////////////////////////////////////////////////////////////////////////////
//	定数定義
#define DATALOGTASK_PRIORTY	256				///< タスクプライオリティ
#define DATALOGTASK_NAME	"DlogProc"		///< タスク名（イベント名称に使用する）

#define DLOG_TIMER_SIG	260					///< タイマシシグナル番号


//	イベント関連定数定義
#define WMIN_VL 1							///< ﾌﾟﾛｾｽをｱｸﾃｨﾌﾞにする最小値
#define WMAX_VL 1000						///< 〃					最大値

// 通信関連定義
#define DLOG_COMM_INTERVAL	100				///<	データログモニタ監視周期
#define DLOG_MON_ADD_NO		100				///<	データログモニタ登録時送信フラグ番号（追加０登録時ｵﾌﾟｼｮﾝ）
#define AREACHECK_ADDR		1001			///<	FGWとの同期用監視ｱﾄﾞﾚｽ($TR1001)

#define DLOG_TIMER 			1				///<	通信用タイマーID(ロギング監視タイマ)
#define USER_TIME_INTERVAL 	500				///<	ユーザ定義部品用タイマー時間

enum tagPT_MEMORY {
	PT_MEM_L = 0,			// $Lアクセス番号＝０
	PT_MEM_TR,				// $TRアクセス番号＝１
};


////////////////////////////////////////////////////////////////////////////////////
// RUN⇔TrendProc 共通部分　その２
//#include "run_tproc2.h"	// Run.hとdlogrun.hの共通部(関数プロトタイプ部分)
////////////////////////////////////////////////////////////////////////////////////


////////////////////////////////////////////////////////////////////////////////////
// 関数プロトタイプ

//DllExport int WINAPI PNLGetOpenProject(HWND hWnd, PPANEL_RUN_GLOBAL pprgGlobal, _TCHAR *ptcProj);
// ※TrendProcでは戻り値int、Runではvoidです


DllExport WORD WINAPI PNLGetTR(PPANEL_RUN_GLOBAL pprgGlobal, long lAdrs);
DllExport void WINAPI PNLSetTR(PPANEL_RUN_GLOBAL pprgGlobal, long lAdrs, WORD wValue);
// ※TrendProcでは戻り値WORD、Runではshortで、引数は異なります

DllExport int WINAPI PNLSetData(HWND hWnd, PPANEL_DATA ppdOrg, PPANEL_RUN_GLOBAL pprgGlobal, PPANEL_RUN_WINDOW pprwGlobal);
// ※TrendProcより、Runは引数が1個多いです











/*****************************************************************************/
/*  通信関連関数呼び出し													 */
/*****************************************************************************/
// VLCM.h
BOOL ReleaseHostAllData( void );

// PnlComm.h
int	PNLLDStringFromLDStruct(void *pHandle,	PLOCAL_DEVICE pLocDev, 	_TCHAR *pszString,	WORD nType );
int	PNLLDStringFromLDStructIndex(void *pHandle,	PLOCAL_DEVICE pLocDev, _TCHAR *pszString, long sIndex,WORD nType);
int	PNLLDStructFromLDStrings(void *pHandle, _TCHAR *pszString, PLOCAL_DEVICE pLocDev, void *nPlcType);
int PNLLDStartCM(void *pHandle,short sCmNo,	short Func);

/*****************************************************************************/
/*  [NSV720]操作ログ関数呼び出し 2008.2.18											 */
/*****************************************************************************/


/*****************************************************************************/
/*  [NSV800]CJ2/タグ対応 2008.3.17											 */
/*****************************************************************************/
short WINAPI PNLCheckDataType( PADDRESS_NUM paddressV, long lPoints, long lOffset, int nDataType, bool nForcedCheck );



/*****************************************************************************/
/*	データログタスク専用関数												 */
/*****************************************************************************/
alarm_id getAlarmID();
u_int8 getTimerFlag() ;
void setTimerFlag(u_int8 flag) ;
u_int8 getExtFlag();

void *Init(int argc, char **argv, int *pRetCode );
int Monitor(void *pHandle);
int SetDevice(void *pHandle);
int DeleteDevice(void *pHandle);
int ReentryDevice(void *pHandle);
void Term(void *pHandle);

/*****************************************************************************/
/*	タグ照合時RUNとの同期処理用関数											 */
/*****************************************************************************/
void SetTrendSyncStatus(int);
int GetTrendSyncStatus();



/*****************************************************************************/
/*	FGWとの同期をとるための関数定義 					 					*/
/*****************************************************************************/




int PNLLDStringFromLDStruct(void *pHandle, PLOCAL_DEVICE pLocDev, _TCHAR *pszString );

int VLA_ExSendMsg(void *pHandle,ULONG ulCmId,ULONG ulCmd,ULONG ulFunc,ULONG ulSeqn, ULONG ulSNum,CHAR *pcSend,ULONG ulFlags,ULONG ulCmdNum);
int VLA_ExRecvMsg( void *pHandle,ULONG ulCmId,ULONG *pulRet,ULONG *pulSeqn, ULONG *pulRNum,CHAR *pcSend,ULONG ulTimeOut  );


HANDLE PTMemOpen(LPSTR	lpszMemName);
VOID WINAPI PTMemClose( HANDLE hMem );
short PTMemRead(HANDLE  hMem, DWORD ulTop, DWORD ulNum, short *psValue);
short WINAPI PTMemWrite(HANDLE  hMem,DWORD ulTop, DWORD ulNum, short *psSend);
WORD WINAPI PTMemLInfo(DWORD ulType, DWORD *ulTop, DWORD *ulMax, DWORD ulMode);




/*****************************************************************************/
/*	以降、NS Ver7.0用に追加							 					 */
/*****************************************************************************/
DllExport void WINAPI PNLReleaseVlinksBuf(PPANEL_RUN_GLOBAL pprgGlobal, int nPC);

DllExport BOOL WINAPI PNLIsCPUBigEnd( PPANEL_RUN_GLOBAL pprgGlobal, PADDRESS_NUM pAddrNum );

/*****************************************************************************/
/*	以降、NS Ver8.4用に追加							 					 */
/*****************************************************************************/
int WINAPI IPSSIsLocalAddress(unsigned short nType);




//#endif 											///<	#ifdef _PNLRUN_INC





//#endif /* COMMONV3_INCLUDE_DLOGRUN_H_ */




#endif /* INCLUDE_DLOGRUN_H_ */
