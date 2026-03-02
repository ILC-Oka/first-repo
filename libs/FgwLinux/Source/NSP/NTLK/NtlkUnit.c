/*--------------------------------------------------------------------*/
/* (c) Copyright OMRON Corporation 1999-2002                          */
/* All Rights Reserved.                                               */
/*--------------------------------------------------------------------*/
#ifdef __USAGE
% C % C is The NTLK_UNIT of FGW - APT
#endif
/*----------------------------------------------------
 * module version : 1
 *----------------------------------------------------*/
#ifndef NB_V1
_asm("_sysedit: equ 1");
#endif

#include <stdlib.h>
#include <string.h>
#ifndef NB_V1
#include <types.h>
#endif
#include <signal.h>
#ifndef NB_V1
#include <UNIX/os9def.h>
#endif

#include <FgwSyncObj.h>

#include <FgwConfig.h>
#include <FgwGenlib.h>
#include <finsgw.h>
#include <finspdu.h>
#include <FinsResp.h>
#include <FgwLog.h>
#include <FgwMsgLog.h>

#include "NtlkUnit.h"
#include "NspCommon.h"
#include "NtlkCommon.h"
#include "NtlkProfile.h"
#include "NtlkTrans.h"
#include "errmsg.h"

#ifndef NB_V1
int getopt(int argc, char **argv, char *optstring);
#endif

/*------------------------------------------------------------------------
 * global data
 *------------------------------------------------------------------------*/
tUnitLocalInfo gUnitLocalData;	/* ユニット情報格納用バッファ */
pUnitLocalInfo gUnitLocalInfo = &gUnitLocalData;
#ifdef READ_CVTTBL_FROM_FILE	//NB_V1
pFinsNtlVarConvertTable gConvertTable;
#else
extern tFinsNtlVarConvertTable	gCvtTbl;
pFinsNtlVarConvertTable 		gConvertTable = & gCvtTbl;
#endif
/*************************************************************
 *  シグナルハンドラ(SIGINT, SIGTERM発生時)
 *------------------------------------------------------------
 *  戻り値 : なし
 **************************************************************/
static void ExitProc(int sig)
{
	pUnitLocalInfo ld = gUnitLocalInfo;
	pUnitSharedInfo sd = ld->pSharedUnitInfo;

#ifdef __FGW_LOG_REPORT__
	FgwLog_report(ld->hLog, LOG_WARNING, WarnRecvSignal, gLogForms, NULL,
				  0, ld->cUnitProcName);
#endif
	sd->signalOccurred = TRUE;
	return;
}

/*************************************************************
 *  終了ハンドラ(exit呼び出し時)
 *------------------------------------------------------------
 *  戻り値 : なし
 **************************************************************/
static void ExitUnit(void)
{
	pUnitLocalInfo ld = gUnitLocalInfo;
	pUnitSharedInfo sd = ld->pSharedUnitInfo;

	/* Finsログの削除 */
#ifdef __FGW_LOG_REPORT__
	if (ld->hLog) {
		FgwLog_report(ld->hLog, LOG_INFO, InfoStopReceiver, gLogForms,
					  NULL, 0, ld->cUnitProcName);
		FgwLog_close(ld->hLog);
		ld->hLog = NULL;
	}
#endif

	/* Finsポートの削除 */
	if (sd->hFinsReceiver) {
		Fins_delete(sd->hFinsReceiver);
		sd->hFinsReceiver = NULL;
	}

	/* message log */
	if (sd->messageLog) {
		FgwMsgLog_delete();
	}

	/* 共有メモリの解放 */
	if (ld->hSharedUnitData) {
		FgwShmem_delete(ld->hSharedUnitData);
		ld->hSharedUnitData = NULL;
	}

#ifdef READ_CVTTBL_FROM_FILE	//NB_V1
	/* 変換テーブル領域の解放 */
	if (gConvertTable) {
		free(gConvertTable);
		gConvertTable = NULL;
	}
#endif
}

/************************************************************************
 * ユニットで使用する領域の確保
 ************************************************************************/
static BOOL InitialMemory(void)
{
	char sharedMemoryName[cFGWSHAREDMEM_MEMORYNAME_LENGTH];
	pUnitLocalInfo ld = gUnitLocalInfo;
	int nIndex;

	sprintf(sharedMemoryName, "%s%s", cNTLK_SHMEM_NAME, ld->cUnitProcName);
	ld->hSharedUnitData =
		FgwShmem_new(sharedMemoryName, sizeof(tUnitSharedInfo),
#ifdef NB_V1
					 eFgwSyncObj_Type_monitor, NULL);//Linux
#else
					 eFgwSyncObj_Type_monitor, NULL, NULL);
#endif
	if (ld->hSharedUnitData == NULL) {
#ifdef __FGW_LOG_REPORT__
		FgwLog_report(ld->hLog, LOG_ERR, ErrLogFgwShmem_new, gLogForms,
					  NULL, 0, ld->cUnitProcName);
#endif
		return FALSE;
	}
	ld->pSharedUnitInfo =
		(pUnitSharedInfo) (ld->hSharedUnitData)->baseAddr->data;

	/* 送受信領域の初期化 */
	memset(&(ld->pSharedUnitInfo->ComResBuf), 0, sizeof(tConvertBuffer));
	ld->pSharedUnitInfo->ComResBuf.nodep =
		&(ld->pSharedUnitInfo->NodeInfo[0]);

	for (nIndex = 0; nIndex < cTIMEOUT_STOCK_MAX; nIndex++) {
		ld->pSharedUnitInfo->exTimeOut[nIndex].bUnitNo = 255;
	}

	return TRUE;
}

/************************************************************************
 * ユニット起動時の初期処理
 ************************************************************************/
void StartUnit(void)
{
	BYTE byFinsPortName[20];
	char cLogName[128];
	int nRet;
	BOOL bRet;
	pUnitLocalInfo ld = gUnitLocalInfo;
	pUnitSharedInfo sd;

	DBG_LOGP(("Ntlk: StartUnit 1\n"));
	/* ユニット名の作成 */
	strcpy(cLogName, "FGW-");
	strcat(cLogName, ld->cUnitProcName);

	/* FgwLogのオープン(ユニット名) */
#ifdef __FGW_LOG_REPORT__
	ld->hLog = FgwLog_open(NULL, cLogName);
	if (ld->hLog == NULL) {
		exit(EXIT_FAILURE);
	}
#endif

	/* ユニットで使用する領域の確保 */
	DBG_LOGP(("Ntlk: StartUnit 2 InitialMemory\n"));
	bRet = InitialMemory();
	if (bRet == FALSE) {
		exit(EXIT_FAILURE);
	}
	sd = ld->pSharedUnitInfo;

	DBG_LOGP(("Ntlk: StartUnit 3 sd=%p\n", sd));
	/* 自ユニット番号取得 */
	if ((nRet = GetMyUnitNumber(ld)) < 0) {
		exit(EXIT_FAILURE);
	}
	sd->MyAddr.byUnitAddr = (BYTE) nRet;

	/* 自ノード番号取得 */
	if ((nRet = GetMyNodeNumber(ld)) < 0) {
		exit(EXIT_FAILURE);
	}
	sd->MyAddr.byNodeAddr = (BYTE) nRet;

	/* Finsポートのオープン(ユニットID) */
	strcpy((char *) byFinsPortName, ld->cUnitProcName);
	sd->hFinsReceiver =
		Fins_new(sd->MyAddr.byUnitAddr, (LPCSTR) byFinsPortName);
	if (sd->hFinsReceiver == NULL) {
#ifdef __FGW_LOG_REPORT__
		FgwLog_report(ld->hLog, LOG_ERR, ErrFinsNew, gLogForms, NULL, 0,
					  ld->cUnitProcName, byFinsPortName);
#endif
		exit(EXIT_FAILURE);
	}

	/* NSPとしての登録 */
	nRet =
		Fins_changeNetworkProvider(sd->hFinsReceiver,
								   sd->MyAddr.byNodeAddr, 2048);
	if (nRet) {
#ifdef __FGW_LOG_REPORT__
		FgwLog_report(ld->hLog, LOG_ERR, ErrFinsNet, gLogForms, NULL, 0,
					  ld->cUnitProcName, byFinsPortName);
#endif
		exit(EXIT_FAILURE);
	}

// #ifdef NB_V1 //TODO:
// 	// bPLCtypeを機種読み出しのレスポンスから取得して設定する
// 	// ただ NS-V2ではファイルから読み出した結果を正としているようなので
// 	// NB_V1でも同様にするか要検討
// 	sd->bPLCtype = 0x30;
// #endif
	DBG_LOGP(("Ntlk: StartUnit 4p\n"));
	/* ユニット情報の取得 */
	bRet = ReadProfile(ld);
	if (bRet == FALSE)
		exit(EXIT_FAILURE);

#ifndef NB_V1	//プライオリティは特定スレッドに対して別の仕組みで設定する
	/* プライオリティの設定 */
	bRet =
		FgwProfile_setPriorityEx(cFGWPROFILE_FILENAME, ld->cUnitProcName);
	if (bRet == FALSE) {
#ifdef __FGW_LOG_REPORT__
		FgwLog_report(ld->hLog, LOG_ERR, ErrSetPriority, gLogForms, NULL,
					  0, ld->cUnitProcName, byFinsPortName);
#endif
		exit(EXIT_SUCCESS);
	}
#endif
	DBG_LOGP(("Ntlk: StartUnit done\n"));
}

/***********************************************************************
* メイン処理
************************************************************************/
void main(int argc, char *argv[])
{
	char *pDeviceNo;
	int nDeviceNo = -1;
	int opt;
	extern char *optarg;
	pUnitLocalInfo ld = gUnitLocalInfo;
#ifdef __FGW_LOG_REPORT__
	HANDLE hLog = NULL;
#endif

	/* 終了処理の登録 */
	atexit(ExitUnit);

	/* シグナル登録 */
	signal(SIGINT, ExitProc);	/* (3) keyboard interrupt */
	signal(SIGTERM, ExitProc);	/* (36)termination request */

	/* オプションの確認 */
	while ((opt = getopt(argc, argv, "n:")) != -1) {
		switch (opt) {
		case 'n':
			pDeviceNo = optarg;
			sscanf(pDeviceNo, "%d", &nDeviceNo);
			sprintf(ld->cUnitProcName, cNTLKUNIT_PROCNAME, nDeviceNo);
#ifdef NB_V1 //暫定
			ld->nPortNo = nDeviceNo;
#endif
			break;
		default:				/* 無効なオプション指定 */
#ifdef __FGW_LOG_REPORT__
			hLog = FgwLog_open(NULL, cNTLKUNIT_LOGNAME);
			if (hLog) {
				FgwLog_report(hLog, LOG_ERR, ErrArgment, gLogForms, NULL,
							  0, cNTLKUNIT_NAME, argc, argv[0]);
				FgwLog_close(hLog);
			}
#endif
			exit(EXIT_FAILURE);
			break;
		}
	}
	if (nDeviceNo == -1) {
#ifdef __FGW_LOG_REPORT__
		hLog = FgwLog_open(NULL, cNTLKUNIT_LOGNAME);
		if (hLog) {
			FgwLog_report(hLog, LOG_ERR, ErrArgment, gLogForms, NULL, 0,
						  cNTLKUNIT_NAME, argc, argv[0]);
			FgwLog_close(hLog);
		}
#endif
		exit(EXIT_FAILURE);
	}

	/* トランザクションセンタ */
	NtlkTransaction();

	/* ユニット終了(ExitUnitが呼ばれる)処理 */
	exit(EXIT_SUCCESS);
}
