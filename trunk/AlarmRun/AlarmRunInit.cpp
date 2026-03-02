// @(h) AlarmRun.cpp 00.11.02 s.nakamura fcloseの返値でエラーを判定
// @(h) AlarmRun.cpp 00.10.14 s.nakamura fprintfエラー時にfcloseを追加
// @(h) AlarmRun.cpp 00.10.14 s.nakamura 履歴操作中エラーを$SB47に通知
// @(h) AlarmRun.cpp 2000.10.13 s.nakamura PNLSetCB()呼び出し環境を整備
// @(h) AlarmRun.cpp 2000.10.13 s.nakamura アラーム・イベント自動画面切替え条件 は、NS-D パラメータ設定での設定を有効にするよう変更
// @(h) AlarmRun.cpp 2000.10.4 s.nakamura SW BCDモードを追加
// @(h) AlarmRun.cpp

//
//	アラームマネージャ
//
//
#if 0
#include "nsbs.h"
#ifdef	_OS9000
#define	_OPT_PROTOS
#include <modes.h>
#include <windows.h>
#include <tchar.h>
#include <stdlib.h>
#include <string.h>
#include <winemu.h>
#else //_OS9000
#include <tchar.h>
#include <windows.h>
#include <windowsx.h>
#include <winuser.h>
#ifdef _WIN32_WCE	// SAKAUE_2000_07_29 Ver.3
#ifdef CLIB2
#include <clib2.h>
#else
#include <clib.h>
#endif
#define _TCHAR TCHAR
#endif
#endif //_OS9000

#include <run.h>
#include <ipssrun.h>
#include <PnlTrend.h>
#include <PnlAlarm.h>
#include <PnlShare.h>
#include <DatMod.h>

#ifndef _WIN32_WCE
#include <io.h>
#endif

#ifdef	_OS9000
#include "CFfuncs.h"	// CFアクセス関数用 2002.04.03 T.Shimizu
#ifndef	 UNICODE
#define	_OPT_PROTOS
#include <modes.h>
#define	_waccess(n,p)	access(n,p)
#define	_wfopen(n,m)	fopen(n,m)
#endif//!UNICODE
#endif//_OS9000

#ifdef SH_4
#include "WinToOs9.h"
#endif /* SH_4 */
#endif //0
#include "TrendCommonInclude.h"
#include "WinToOs9.h"
#include "DatMod.h"
#ifdef	_LINUX
#define DllExport
#else //_LINUX
#define DllExport    __declspec( dllexport )
#endif //_LINUX

//
// 前回終了時のログファイルに基づいてデータをセットする
//
/**
 * @todo 1. 2006.04.12 [NSV660] APT05-151 東京ｴﾚｸﾄﾛﾝFE様指摘不具合（ｱﾗｰﾑ立下り設定不具合）
 */
extern BOOL GetAlarmStatus(void *pHandle,ULONG ulVal,PPANEL_ALARM_RUN pAlarm, int nPos );

static void LoadAlarmLog(void *pHandle,PPANEL_ALARM_RUN pAlarm)
{
/* XXX */
#ifdef _LINUX
	CHAR szFname[MAX_PATH+1];
#else /* _LINUX*/
	TCHAR szFname[MAX_PATH+1];
#endif /* _LINUX*/
	FILE *fp;
	PANEL_ALARM_LOGHEADER head;
	int i,nIndex;
	WORD wID;

#ifdef _LINUX
	ULONG ulTop,ulMax,ulTop0,lOneRecordSize;
	int nMaxData;

	ASSERT(0);
	PNLInfoSRAM_L(pHandle, LALARM_LOG_NO, &ulTop, &ulMax, 0);
	if(ulMax == 0) return;	// no log data

	ulTop0 = ulTop;

	// 2003.10.29 初期化しておく
	memset(&head,0,sizeof(head));
	lOneRecordSize = sizeof(PANEL_ALARM_DATA);
	for(i=2;i>=0;i--){		/* 付属情報が設定されてないときはｾｰﾌﾞしない */
		if(pAlarm->addrOpt[i].nType != 0) break;
		lOneRecordSize -= sizeof(NUM_NUM);
	}
	
	for(nIndex=0;nIndex<2;nIndex++){
	
		if(pAlarm->pData[nIndex] == NULL) { continue; }		// アラームが無い時は読まない

		ulTop = (nIndex==0)? ulTop0:(ulTop0+(sizeof(head)+pAlarm->nMaxAlarm[0]*head.lOneRecordSize)/sizeof(short));

		if( !PNLGetSRAM_L(pHandle,ulTop, sizeof(head)/sizeof(short),(PSHORT)&head) )
			return;
			
		if(head.wVersion != pAlarm->wVersion) {				// ﾊﾞｰｼﾞｮﾝが違う
		
			// 2003.10.29 ｲﾍﾞﾝﾄのみ保存されていることがあるので次の準備対策
			memset(&head,0,sizeof(head));
			head.lOneRecordSize = lOneRecordSize;
			if(pAlarm->nMaxAlarm[0] > 0){
				ulTop += (sizeof(PANEL_ALARM_LOGHEADER)+pAlarm->nMaxAlarm[0]*head.lOneRecordSize)/sizeof(short);
			}
			continue;			// ｲﾍﾞﾝﾄ側も確認
		}
		
		
		if(head.lOneRecordSize > sizeof(PANEL_ALARM_DATA)) return;	/* bad data */
		ulTop += sizeof(head)/sizeof(short);
		for(i=0;i<head.lSize[0];i++){
			ASSERT(0);
			if( !PNLGetSRAM_L(pHandle,ulTop, head.lOneRecordSize/sizeof(short),(PSHORT)&pAlarm->pData[nIndex][i]) ){
				pAlarm->nHeadAlarm[nIndex] = -1;
				return;
			}
			ulTop += (head.lOneRecordSize/sizeof(short));
		}
		pAlarm->nHeadAlarm[nIndex] = head.lSize[1];
		if(head.lSize[0]<=0) pAlarm->nHeadAlarm[nIndex] = -1;	// no data
		if(head.wFlag & 1){
			if(pAlarm->wFlag & ALARM_RING){
				pAlarm->wFlag |= (nIndex==0)? ALARM_DATA_RINGED:EVENT_DATA_RINGED;
			}
		}
		/* 発生回数をセットする */
		if ( head.wFlag & 1 ){	/* リングしている */
			nMaxData = pAlarm->nMaxAlarm[nIndex]-1;
		} else {				/* リングしていない */
			nMaxData = pAlarm->nHeadAlarm[nIndex];
		}
		for(i=nMaxData;i>=0;i--){
			wID = pAlarm->pData[nIndex][i].wID;
			if(wID < pAlarm->lItemNum){
				/* APT01-168 履歴情報のロード条件を変更	2002.10.22 T.Shimizu */
				if(pAlarm->pItem[wID].ulOnCnt < pAlarm->pData[nIndex][i].ulOnCnt){
					pAlarm->pItem[wID].ulOnCnt = pAlarm->pData[nIndex][i].ulOnCnt;

					/* APT01-163 電源OFF時のアラーム発生状態をロードする 2002.10.22 */
					// todo 1. 2006.04.12 APT05-XXX 東京ｴﾚｸﾄﾛﾝFE様 NS12-V1 ｱﾗｰﾑ異常残り不具合修正
					if( GetAlarmStatus(pHandle,pAlarm->pData[nIndex][i].nOnOff, pAlarm, wID ) ) {
						pAlarm->pItem[wID].nLast = 1;
					} else {
						pAlarm->pItem[wID].nLast = 0;
					}
					/* V40DB_5226 アラームロード時のON回数カウントする 2003.02.26 T.Shimizu */
					if( pAlarm->pData[nIndex][i].nOnOff ){
						pAlarm->nAlarmCnt[nIndex] += 1;
					}

					/* APT01-153  ｱﾗｰﾑ履歴で起動時に保存した解除と確認時刻が無い 2001.10.16 T.Shimizu */
					/* 2001.06.28 ｼｽﾃﾑﾒﾆｭｰのｱﾗｰﾑ履歴で初期起動時発生頻度順でｱﾗｰﾑが表示されない S.Nakata (S) */
#ifdef FILETIME_VERSION
					pAlarm->pItem[wID].fTimeOn.dwLowDateTime = pAlarm->pData[nIndex][i].fTimeOn.dwLowDateTime;
					pAlarm->pItem[wID].fTimeOff.dwLowDateTime = pAlarm->pData[nIndex][i].fTimeOff.dwLowDateTime;
					pAlarm->pItem[wID].fTimeConfirm.dwLowDateTime = pAlarm->pData[nIndex][i].fTimeConfirm.dwLowDateTime;
#else
					pAlarm->pItem[wID].fTimeOn = pAlarm->pData[nIndex][i].fTimeOn;
					pAlarm->pItem[wID].fTimeOff = pAlarm->pData[nIndex][i].fTimeOff;
					pAlarm->pItem[wID].fTimeConfirm = pAlarm->pData[nIndex][i].fTimeConfirm;
#endif
					/* 2001.06.28 ｼｽﾃﾑﾒﾆｭｰのｱﾗｰﾑ履歴で初期起動時発生頻度順でｱﾗｰﾑが表示されない S.Nakata (E) */
					pAlarm->pItem[wID].nConfirmed = pAlarm->pData[nIndex][i].nConfirmed;

					/* APT02-080 削除済み情報は発生中アラーム削除済み情報より取得する 2002.10.23 T.Shimizu */
					pAlarm->pItem[wID].nDeleted   = pAlarm->pData[nIndex][i].nDelItem;
				}
			}
		}
	}
#else
	for(nIndex=0;nIndex<2;nIndex++){
		if(pAlarm->pData[nIndex] == NULL) continue;		// 00.7.28 アラームが無い時は読まない
		// アラームファイルのオープン
		_stprintf(szFname, (nIndex==0)? MAKE_ALOG_PATH_FNAME:MAKE_ELOG_PATH_FNAME, IPSSGetProjectPath(pHandle),ALARM_FDIR);
#ifdef _WIN32_WCE
		fp = wfopen(szFname, _T("rb"));
#else
		fp = _tfopen(szFname, _T("rb"));
#endif
		if (fp == NULL) {
			continue;
		}
		if(fread(&head,sizeof(head),1,fp) != 1) continue;
		if(head.wVersion != pAlarm->wVersion) continue;
		if(head.lOneRecordSize > sizeof(PANEL_ALARM_DATA)) continue;	/* bad data */
		pAlarm->nHeadAlarm[nIndex] = head.lSize-1;
		if(pAlarm->nHeadAlarm[nIndex]+1 > 0){
			for(i=0;i<pAlarm->nHeadAlarm[nIndex]+1;i++){
				if(fread(&pAlarm->pData[nIndex][i],head.lOneRecordSize,1,fp) != 1){
					pAlarm->nHeadAlarm[nIndex] = -1;		/* データは無効にする */
					break;
				}
			}
		}
		fclose(fp);
		/* 発生回数をセットする */
		for(i=pAlarm->nHeadAlarm[nIndex];i>=0;i--){
			wID = pAlarm->pData[nIndex][i].wID;
			if(wID < pAlarm->lItemNum){
				if(pAlarm->pItem[wID].ulOnCnt == 0)
					pAlarm->pItem[wID].ulOnCnt = pAlarm->pData[nIndex][i].ulOnCnt;
			}
		}
	}
#endif /* _LINUX */
}

/**
 * アラーム設定ファイルの読出しを行い、ラン専用構造体に展開する関数です。\n
 *
 * @param void  *pHandle \n
 *         I: 部品ハンドルのポインタ\n
 * @param WORD wRingFiles\n
 *         I: 0:リングなし/1:リングあり\n
 * @param int *nRecordSize\n
 *         I: アラーム履歴格納エリアの最大サイズ\n
 * @param int *nRetCode\n
 *         O: 0:正常終了/-3:メモリ不足/-4:ファイル読出し異常\n
 *
 * @return void PPANEL_ALARM_RUN / NULL ： 異常発生（異常内容は、nRetCodeに返す）\n
 * 
 * @see PnlGetOpenProjet()\n
 * @note バージョン0x500以上のデータ読出時は、AlmInitV5関数を呼び出す。\n
 */
DllExport void *AlmInit(void *pHandle,WORD wRingFiles,int *nRecordSize,int *nRetCode, short nMode )
{
/* XXX */
#ifdef _LINUX
	CHAR szFullpath[_MAX_PATH+1];
#else /* _LINUX */
	_TCHAR szFullpath[_MAX_PATH+1];
#endif /* _LINUX */
	FILE		*file = NULL;
	_TCHAR		txtbuf[1024];
	int nRet=0;
	int i,j;
	PPANEL_ALARM_RUN pAlarm=NULL;
	ASSERT(nRetCode != NULL);
	*nRetCode = 0;

	//	ファイル選択後、szPathにはプロジェクト名を含むパスが入っている
	//	それを分解
#ifdef _LINUX
	/* アラームファイルのオープン ("%s\\PnlAlarm.alm":	アラームファイルフルパス生成用 */
	sprintf(szFullpath, "%s",FromPathCheck(MAKE_ALARM_PATH_FNAME,0));
	if (access(szFullpath, 00) != 0) {
		return(NULL);		// なくても構わない
	}
	file = fopen(szFullpath, "rb");
	if (file == NULL) {
		return(NULL);		// なくても構わない
	}
#else /* _LINUX */
	
	lstrcpy(szFullpath, IPSSGetProjectPath(pHandle));

	// アラームファイルのオープン
	_stprintf(txtbuf, MAKE_ALARM_PATH_FNAME, szFullpath);
#ifdef _WIN32_WCE
	if (waccess(txtbuf, 00) != 0) {
		return(NULL);				// なくても構わない
	}
	file = wfopen(txtbuf, _T("rb"));
	if (file == NULL) {
		return(NULL);
	}

#else
	if (_taccess(txtbuf, 00) != 0) {
		return(NULL);		// なくても構わない
	}
	file = _tfopen(txtbuf, _T("rb"));
	if (file == NULL) {
		return(NULL);		// なくても構わない
	}
#endif
#endif /* _LINUX */

	/* todo 1.[NSV670]画面切換高速化対応 アラーム設定ファイルはデータモジュールに保持する */
	pAlarm = ( PPANEL_ALARM_RUN )DMLinkData2Alarm( pHandle, file, &nRet, wRingFiles, nRecordSize, nMode );
	if( pAlarm == NULL ){		
		if( nRet < 0 ){
			nRet = -3;
		}
		goto EXIT;		
	}
//==============================================================================
//NSV3 porting : changes made for alaram monitor registration method planio 453
//==============================================================================
#ifdef _LINUX
	pAlarm->offset_pItem=(char*)pAlarm->pItem-(char*)pAlarm;
#endif/* _LINUX */

	/* リンクの場合戻り値を変更 */
	if( nRet == 1 ){
		nRet = 0;
	}

	/* $Lの操作はラン側でのみ行う */
	if( nMode ){

#ifdef _LINUX
		/* $L書込み情報更新 */
		ULONG ulTop=0;
		ULONG ulMax=0;
		int nSize;
		// 00.9.28 K.Konomi Alarm log file 用のエリアｻｲｽﾞを計算
		nSize = sizeof(PANEL_ALARM_DATA);
		for(i=2;i>=0;i--){		/* 付属情報が設定されてないときはｾｰﾌﾞしない */
			if(pAlarm->addrOpt[i].nType != 0) break;
			nSize -= sizeof(NUM_NUM);
		}
		if(pAlarm->nMaxAlarm[0] > 0){
			ulMax = sizeof(PANEL_ALARM_LOGHEADER)+pAlarm->nMaxAlarm[0]*nSize;
		}
		if(pAlarm->nMaxAlarm[1] > 0){
			ulMax += sizeof(PANEL_ALARM_LOGHEADER)+pAlarm->nMaxAlarm[1]*nSize;
		}
		ASSERT(0);
		PNLInfoSRAM_L(pHandle, LALARM_LOG_NO, &ulTop, &ulMax, 1);
//printf("###### alarm init nSize:%d ulTop:%d, ulMax:%d#########\n",nSize,ulTop,ulMax);
#endif /* _LINUX */

		/* 以前にｾｰﾌﾞしたファイルが有れば読み出して履歴エリアへｾｯﾄする */
		LoadAlarmLog(pHandle,pAlarm);
	}

EXIT:
	// 画面ファイルのクローズ
	if (file != NULL) {
		fclose(file);
	}
	*nRetCode = nRet;
	if(nRet){
		return NULL;
	}
	return pAlarm;
}

/**
 * アラームラン構造体データの開放を行う関数です。\n
 *
 * @param void  *pHandle \n
 *         I: 部品ハンドルのポインタ\n
 *
 * @return void \n
 * 
 * @see \n
 * @note 2003.04.14 バージョン0x500以上のデータ用領域開放追加\n
 *       2003.10.27 NSV6:終了時ｱﾗｰﾑは、保存しない
 */
DllExport void AlmQuit(void *pHandle)
{
	PPANEL_ALARM_RUN pAlarm = (PPANEL_ALARM_RUN)IPSSGetAlarmData(pHandle);

	if(pAlarm){
		// NSは、終了時ｱﾗｰﾑを保存しない
#ifndef _LINUX
		PPANEL_USER_DLL pudData = (PPANEL_USER_DLL)pHandle;	/* 部品情報ポインタ		*/
		PPANEL_RUN_GLOBAL pprgGlobal = pudData->getprgGlobal();	/* ラングローバル構造体	*/
		if (pprgGlobal->getoemmode() != OEM_MODE_NSD) {
			AlmSave(pHandle,-1);
		}
#endif		
	}

	/* todo 1.[NSV670]画面切換高速化対応 データモジュール破棄 */
	DMTermDatMod( pHandle );

}
