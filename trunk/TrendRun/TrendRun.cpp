/*
 *@file TrendRun.cpp
 *ﾃﾞｰﾀﾛｸﾞに関する制御を行う関数群
*/
// @(h) TrendRun.cpp 00.11.03 s.nakamura fcloseの返値でエラー判定
// @(h) TrendRun.cpp 00.10.14 s.nakamura 履歴操作中エラーを$SB47に通知
// @(h) TrendRun.cpp 
/*
//
//	Trend data Manager
//
//
*/
/*KIMURA  2000/09/30 画面に何も表示されない トレンドデータが無いのにファイルが存在する*/
/*SHIMIZU 2000/10/07 CSVファイル保存時ホストの番号ではなく名称で保存する */
/*t.baba  2001/08/21 CSV作成時削除するグループ番号を検索する関数追加 */
/*t.baba  2001/08/21 CSV作成時空き番号を検索する関数を追加 */
//#include "nsbs.h"
#include "TrendCommonInclude.h"
#include "nsconst.h"
#include "CFfuncs.h"
#include "DatMod.h"
#ifdef	_OS9000
#define	_OPT_PROTOS
#include <modes.h>
#include <windows.h>
#include <tchar.h>
#include <stdlib.h>
#include <string.h>
#include <winemu.h>
#include <memory.h>
#include <types.h>

#include <dir.h>
#undef DM_COPY					/* windef.hで定義されている */
#include <sg_codes.h>
#include <srvcb.h>	 
#include <ctype.h>	 
#include "unix\stat.h"

#else /* _OS9000 */
/*
#include <tchar.h>
#include <windows.h>
#include <windowsx.h>
#include <winuser.h>
*/
#ifdef _WIN32_WCE	// SAKAUE_2000_07_29 Ver.3
#ifdef CLIB2
#include <clib2.h>
#else
#include <clib.h>
#endif
#define _TCHAR TCHAR
#endif
#endif /* _OS9000 */
//#include <run.h>
//#include <dlogrun.h>
//#include <ipssrun.h>
//#include <PnlTrend.h>
#ifndef _WIN32_WCE	// SAKAUE_2000_07_29 Ver.3
//#include <io.h>
//#include <time.h>
#endif

#ifdef SH_4
#include "WinToOs9.h"
#endif /* SH_4 */
#include <sys/statvfs.h>
/*
#include <PnlAlarm.h>
#include <PnlShare.h>
#include <DatMod.h>
*/

#ifdef	_LINUX
//#include "host.h"
//#include "CFfuncs.h"	// CFアクセス関数用 2002.04.03 T.Shimizu
#define DllExport
// 00/08/17 add by naka (S)
#define FROM_PATHR0	"/fr0/run"
// 00/08/17 add by naka (E)
#else //_OS9000
#define DllExport    __declspec( dllexport )
#endif //_OS9000

//#include "TagUtl.h"

#ifdef	_LINUX
#define TREND_NO_DAT	"/at0/log/TrendNo.dat"
#define SZ_TREND_DAT	(DLOG_GROUP_MAX+2)		/* TrendNo.datのサイズ */

int TrendSaveCsvForm(void *pHandle,CHAR *pszFname, short nGroup, PPANEL_DLOG_RUN pData,int nAddMode);
int GetTrendFileNameNo(void *pHandle,int nGroup, char *pUserFile);
short GetDeleteGroupNo( short nOldNo);
BOOL CheckFileNo( short nNewNo);
int GetFileNowOld( void *pHandle,short nGroupOrg, int *nNowNo, int *nOldNo, char *pUserFile );
int GetFileNo( void *pHandle,short nGroupOrg );
int SetFileNo( void *pHandle,short nGroupOrg, short nNo );
int MakeTrendPath(void *pHandle,short nGroupOrg,short nFileNo,char *pUserFile,char *pCsvFile, short nOption );
void MakeTrendPath_V820(char *pCsvFile);
int DTL_ChgDataType( int nDataFormate );


static short MAX_DATA_NO;
static WORD  PRJ_VERSION;

#else //_OS9000
int TrendSaveCsvForm(void *pHandle,TCHAR *pszFname, short nGroup, PPANEL_DLOG_RUN pData,int nAddMode);
#endif //_OS9000

extern int TrendSpuControl(  void *pHandle, PPANEL_DLOG_ITEM pItem, WORD wData );
//========================================================================================
//  [NSV3 Porting] : USB support
//========================================================================================
#ifdef _LINUX						// NSV3 Porting: USB support
extern int IsUSBDestination(char* str);
#endif

/* [NSV6606] リトライ中に同期読み書きを行うと、ロック状態になる件対策 2006.11.25  */
//#include "nsconst.h"
int WINAPI PNLStartMonitorControl(void *pHandle, int nMonFlag );
int WINAPI PNLStopMonitorControl(void *pHandle, int nMonFlag );

/**
 * データログデータをファイルにセーブします。\n
 * @param void *pHandle \n
 *      	I:ハンドル \n
 * @param short nGroup \n
 * 			I:グループ番号(-1:全保存/-2:共有ﾒﾓﾘ指定(NS未使用)/-3:ｼｽﾃﾑﾒﾓﾘ要求(NSは-1にして処理)/0以上:指定ｸﾞﾙｰﾌﾟ) \n
 							(ｸﾞﾙｰﾌﾟ1=0、ｸﾞﾙｰﾌﾟ2=1･･･ｸﾞﾙｰﾌﾟ100=99のように指定される)\n
 * @param int nSaveMode \n
 * 			I:CSV保存方式(0:一括保存/1:定期保存) \n
 * @return int 0：正常完了 -1：異常完了 \n
 *              
 * @see TrendQuit() \n
 *		TrendCheck() \n
 *		TrendDataAccess() \n
 * @todo 1.            NSV6:時刻形式変更
 * @todo 2. 2004.04.06 NSV6:定期保存処理用にOPENするCSVﾌｧｲﾙの追い番検索処理追加
 * @todo 3. 2007.06.11 NSV700:ﾃﾞｰﾀﾛｸﾞ保存で削除されたｸﾞﾙｰﾌﾟの保存をすると保存ｴﾗｰが発生する
 * @todo 4. 2008.11.03 [NSV820]日圧向け個別対応(アラム履歴、データログ)
 * @note [NSV5]CSV保存形式にあわせて保存するように改造
 * @note [NSV6]CSV保存フォルダをグループ毎に分割するように変更
 *
 */
//DllExport void TrendSave(void *pHandle)
int TrendSave(void *pHandle,short nGroup, int nSaveMode)
{
#ifdef _LINUX
	CHAR szFname[MAX_PATH+1];
	int		no;
#else /* _OS9000*/
	TCHAR szFname[MAX_PATH+1];
#endif /* _OS9000*/
	FILE *fp;
	int i,j,k;
	long lCnt;
	PPANEL_DLOG_RUN pData = (PPANEL_DLOG_RUN)IPSSGetTrendData(pHandle);
	PPANEL_DLOG_ITEM pItem;	
	PPANEL_DLOG_ITEM_RUN pItemR = NULL;	
	short nGroupOrg;
	WORD wSaveData[18];
	WORD wWrite;
	long lAdrCB,lAdrCW;

	ASSERT(pHandle != NULL);

	//========================================================================================
	//  [NSV3 Porting] : All GETPTR_ADDR for accessing address from shared memory
	//========================================================================================

	PPANEL_USER_DLL pudData = (PPANEL_USER_DLL)pHandle;	/* 部品情報ポインタ		*/
	PPANEL_RUN_GLOBAL pprgGlobal = pudData->getprgGlobal();	/* ラングローバル構造体	*/
	int nPC = 0;
	int nRet;
	char szUserFile[MAX_PATH];
	int nAddMode=0;

	//Ver4 多言語対応 2002.12.12 >>
	int nCode = pprgGlobal->getprojectdata()->pnlSystem.bCCode;	//文字コード
	//Ver4 多言語対応 2002.12.12 <<

	/* 2000.10.14 s.nakamura システムメモリアクセス準備	*/
	IPSSGetSystemAddress(pHandle,&lAdrCB,&lAdrCW);

	nGroupOrg = nGroup;
	// Trendファイル(CSV)のオープン  
#ifdef _LINUX
	/* todo 4.[NSV820]日圧向け個別対応 */
//=====================================================
// [NSV3 Porting] USB support
//=====================================================
	if(IsUSBDestination("DataLog")){						//if USB selected
//====================================================
// [NSV3 Porting] Check condition for USB memory remain
//====================================================
//		long 	lAdrCB = PANEL_SYSMEM_OM_OFFSET;
//		int		nPC = 0; 											// to be removed: TBD
//		PNLCheckUSBRemain( pprgGlobal );
//		WORD USB_Full_flag= PNLGetCB( pprgGlobal, lAdrCB + PANEL_SYSCB_USB_REMAIN, nPC );
//		if(USB_Full_flag==1)
//			return 2;
		//TODO(NB_V1):SDカード対応する
		if (!access("/uat0", 0)){
			sprintf(szFname, TEXT("%s/%s"), MAKE_TREND_PATH_USB,TREND_FDIR);
			if(access(szFname,0)){		// NSv3 porting : to check directory
				if( mkdir(szFname,0700) != 0 ){
					PNLSetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_LOG_ERR_OM, 1, nPC);
					return -2;
				}
			}
		}
		else						// usb is not connected
			return -1;
	}else{							//memory card selected
//====================================================
// [NSV3 Porting] Check condition for CF memory remain
//====================================================
//		long 	lAdrCB = PANEL_SYSMEM_OM_OFFSET;					// to be removed: TBD
//		int		nPC = 0;
//		PNLCheckCFRemain( pprgGlobal );
//		WORD CF_Full_flag= PNLGetCB( pprgGlobal, lAdrCB + PANEL_SYSCB_CF_REMAIN, nPC );
//		if(CF_Full_flag==1)
//			return 2;
#endif
		if (pprgGlobal->getDataLoggerFileSaveMode()) {
			sprintf(szFname, TEXT("%s/%s"), MAKE_TREND_PATH_V820, TREND_FDIR_V820);
		}else {
			/* [/at0/Log]の有無チェック→無ければ作成する */
			sprintf(szFname, TEXT("%s/%s"), MAKE_TREND_PATH_SH4W,TREND_FDIR);
		}
#ifndef _LINUX
		if(access(szFname,S_IFDIR)){		// no directory
#else
		if(access(szFname,0)){		// NSv3 porting : to check directory
#endif
			// CFアクセス関数変更対応 2002.04.03 T.Shimizu */
			if( CF_makdir(szFname,0,0) != 0 ){
//=======================================================
// [NSV3 Porting] set error condition for $SB47 log error
//=======================================================	
#ifndef _LINUX	
				PNLSetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_LOG_ERR_OM, 1, nPC);
#else		
				PNLSetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_LOG_ERR_OM + 100, 1, nPC);	// 履歴操作中エラーを通知 00.10.14 s.nakamura
#endif
				return -2;
			} 
		}
	}

	/* todo 4.[NSV820]日圧向け個別対応 */
	if (pprgGlobal->getDataLoggerFileSaveMode()) {
		MakeTrendPath_V820(szFname);
	}else{
		if(nGroupOrg == -1) {
			/* 全体用のTrend999.csvファイル作成(システムメモリーでの保存) */
			/*-2001.07.31-------------------------------------------------------
			/// GetTrendFileName()
			/// /At0/Log/のフォルダを検索し、Trend999.csvを検索し999の番号を
			/// とりだしファイル番号＋１として返す。
			/// 異常処理（９９９以上の場合は、０から）
			-------------------------------------------------------------------*/
			no = GetTrendFileNameNo(pHandle,nGroupOrg, NULL);
			if ( no < 0 ) return -2;
#ifdef NB_V1//暫定対応:エラー対応
			no = MakeTrendPath( pHandle, -1, no, NULL, szFname, 1 );	/* NSV6:CSVのパス作成 */
			if ( no < 0 ) return -2;
#else
			MakeTrendPath( pHandle, -1, no, NULL, szFname, 1 );	/* NSV6:CSVのパス作成 */
#endif
		} else if(nGroupOrg == -2){
			/* *.LDTファイル作成(A-PTなし) */
			CHAR szBuffer[18];
			strcpy( szBuffer, (char *)&wSaveData[2] );
#ifdef _LINUX						// NSV3 Porting: USB support
			if(IsUSBDestination("DataLog")){						//if USB selected
			//====================================================
			// [NSV3 Porting] Check condition for USB memory remain
			//====================================================
//				long 	lAdrCB = PANEL_SYSMEM_OM_OFFSET;
//				int		nPC = 0;
//				PNLCheckUSBRemain( pprgGlobal );												// to be removed: TBD
//				WORD USB_Full_flag= PNLGetCB( pprgGlobal, lAdrCB + PANEL_SYSCB_USB_REMAIN, nPC );
//				if(USB_Full_flag==1)
//					return 2;
				//TODO(NB_V1):SDカード対応する
				if (!access("/uat0", 0))							//if usb is connected
					sprintf(szFname, MAKE_TRENDCSV_PATH_FNAME2, MAKE_TREND_PATH_USB,TREND_FDIR,szBuffer );
				else
					return -1;
			}else{
			//=====================================================
			// [NSV3 Porting] Check condition for CF memory remain
			//=====================================================
//				long 	lAdrCB = PANEL_SYSMEM_OM_OFFSET;
//				int		nPC = 0;																			// to be removed: TBD
//				PNLCheckCFRemain( pprgGlobal );
//				WORD CF_Full_flag= PNLGetCB( pprgGlobal, lAdrCB + PANEL_SYSCB_CF_REMAIN, nPC );
//				if(CF_Full_flag==1)
//					return 2;
				sprintf(szFname, MAKE_TRENDCSV_PATH_FNAME2, MAKE_TREND_PATH_SH4W,TREND_FDIR,szBuffer );
			}
		} else {
			/* ｸﾞﾙｰﾌﾟ設定数以上のｸﾞﾙｰﾌﾟ番号の場合は処理しない */
			if( (nGroupOrg < 0) || (nGroupOrg >= pData->head.lItemNum ) ){
				return 0;
			}

			/* ﾕｰｻﾞ指定のcsvファイル作成(Group別) (部品からの保存 or ｸﾞﾙｰﾌﾟ指定のSBでの保存)*/
			/*-2001.07.31-------------------------------------------------------
			/// GetTrendFileName()
			/// /At0/Log/のフォルダを検索し、xxxxx999.csvを検索し999の番号を
			/// とりだしファイル番号＋１として返す。
			/// 異常処理（９９９以上の場合は、０から）
			-------------------------------------------------------------------*/
			//pItem = &pData->pItem[nGroupOrg];
			//pItemR = &pData->pItemR[nGroupOrg];
			pItem = (PPANEL_DLOG_ITEM)GETPTR_ADDR(pData,offSetItem)+nGroupOrg ;//[NSV3 Porting]
			pItemR = (PPANEL_DLOG_ITEM_RUN)GETPTR_ADDR(pData,offSetItemR)+ nGroupOrg;//[NSV3 Porting]
			if( pItem == NULL || pItemR == NULL ){
				return -1;
			}

			/// todo 3. 2007.06.11 : 登録数がない場合は、無処理とする
			if(pItem->nNum == 0) {
				return 0;
			}

			if ( pItem->pFileName!=NULL ){
				WideCharToMultiByte(0, 0, (WCHAR*)pItem->pFileName, -1, szUserFile, pItem->nFileNameSize+1, NULL, NULL);
			}else{
				memset( szUserFile, 0x00, sizeof(szUserFile) );
			}
			// todo 2.[NSV6]定期保存対応処理追加
			if( nSaveMode ) {
				if( !pItemR->nCsvAdd ) {				// 追加ﾌﾗｸﾞOFFなら新規に作成
					no = GetTrendFileNameNo(pHandle,nGroupOrg, szUserFile);
					if ( no < 0 ) return -2;			// 追い番取得できなかったのでｴﾗｰで返す
					pItemR->nCsvNo = no;				// 新規連番保持
					nAddMode = 1;						// 新規作成ﾓｰﾄﾞ
				} else {
					no = pItemR->nCsvNo;				// 追記用連番取得
					nAddMode = 2;						// 追加作成ﾓｰﾄﾞ
				}
			} else {
				no = GetTrendFileNameNo(pHandle,nGroupOrg, szUserFile);
				if ( no < 0 ) return -2;				// 追い番取得できなかったのでｴﾗｰで返す
				nAddMode = 0;							// 新規ﾓｰﾄﾞ
			}
MAKE_FILE:
#ifdef NB_V1//暫定対応：エラー対応
			no = MakeTrendPath( pHandle, nGroup, no, szUserFile, szFname, 1 );
			if ( no < 0 ) return -2;
#else
			/* NSV6:CSVのパス作成 */
			MakeTrendPath( pHandle, nGroup, no, szUserFile, szFname, 1 );
#endif
			// todo 2.[NSV6]定期保存対応処理追加
			if( nAddMode==2 ) {
				if ((access(szFname, 00) != 0) && pItemR->nCsvAdd ) {
					// 2004-06-02	CFを抜いた状態でリングしたとき対応
					if(pItemR->lHead + 1 >= pItem->lDispCnt){	// CFを抜いている間にリングした
						pItemR->nCsvRinged = 1;					// CSVリングフラグON
						if(pItemR->nCsvNoWrite == 1){			// ファイルが見つからないのが初回ではない
							pItemR->nForceCsvWrite = 2;			// 強制書き込みモードを2に
							pItemR->nCsvAdd = 0;				// 追加する先がないので、追加フラグOFF
							pItemR->nCsvNo = 0;					// 2004.08.04 次回次のファイルから書き出すためCSV保存用連番初期化
						}
					}
					pItemR->nCsvNoWrite = 1;					// CSV未書き込みﾌﾗｸﾞON

					// 追加書き込み中にCFが差し替えられたなら次のﾌｧｲﾙ名作成する
					no = GetTrendFileNameNo(pHandle,nGroupOrg, szUserFile);
					if ( no < 0 ) return -2;			// 追い番取得できなかったのでｴﾗｰで返す
					pItemR->nCsvNo = no;				// 新規連番保持
					nAddMode = 1;						// 新規作成ﾓｰﾄﾞに変更
					goto MAKE_FILE;
				}
			}
		}
	}
#else /* _OS9000 */
	if (pprgGlobal->getDataLoggerFileSaveMode()) {
		SYSTEMTIME 	stNow;
		GetSystemTime(&stNow);				// 現在時間取得
		sprintf(szFname,"h0/DTLGR/Trdlg%04d/%02d/%02d_%02d.csv",
			stNow.wYear,stNow.wMonth,stNow.wDay,stNow.wHour);
	}else {
		if(nGroupOrg == -1){
			/* todo 4.[NSV820]日圧向け個別対応 */
			_stprintf(szFname, MAKE_TRENDCSV_PATH_FNAME, IPSSGetProjectPath(pHandle),TREND_FDIR);
		}else if(nGroupOrg == -2){
			TCHAR szBuffer[18];
#ifdef _UNICODE
			mbstowcs( szBuffer, (char*)&wSaveData[2], 8 );
#else
			_tcscpy( szBuffer, (char *)&wSaveData[2] );
#endif
			_stprintf(szFname, MAKE_TRENDCSV_PATH_FNAME2, IPSSGetProjectPath(pHandle),TREND_FDIR,szBuffer );
		}else{
			_stprintf(szFname, MAKE_TRENDCSVN_PATH_FNAME, IPSSGetProjectPath(pHandle),TREND_FDIR,nGroup);
		}
	}
#endif /* _OS9000 */

	// [NSV5]CSV保存形式にあわせて保存するため、関数化
	nRet =TrendSaveCsvForm(pHandle, szFname, nGroupOrg, pData, nAddMode);
	if( nRet==0 ) {
		SetFileNo( pHandle, nGroupOrg, no );
		if (nGroupOrg < 0) {
			pData->head.nAllCsvNo = no;		// 全保存の場合
		}else {
			pData->head.nGroupCsvNo[nGroupOrg] = no;	// [NSV6.1]2004.07.08 head更新のCSV番号
		}
	}else{
		if (pItemR != NULL) {
			pItemR->nCsvNoWrite = 1;					// CSV未書き込みﾌﾗｸﾞON
		}
	}
	return nRet;
}

/**
 * データログファイルのロードを行います \n
 * @param void *pHandle \n
 *         I: RUN用ﾃﾞｰﾀﾛｸﾞ情報ﾊﾝﾄﾞﾙ \ns
 * @param int *nRetCode \n
 *         O: ｴﾗｰｺｰﾄﾞ \n
 * @param int nMode \n
 *         1: 作成モード(0:ﾃﾞｰﾀﾓｼﾞｭｰﾙ作成,1:ﾃﾞｰﾀﾓｼﾞｭｰﾙにLINK)
 *
 * @return NONE \n
 * @todo 1. 2004.01.29 NSV6対応:PPANEL_DLOG_RUNを共有ﾒﾓﾘ化する
 * @see PNLInitDatalog() \n
 * @note ﾛｷﾞﾝｸﾞする実ﾒﾓﾘ領域は、VRAMに作成する
 *
 */
DllExport void *TrendInit(void *pHandle,int *nRetCode, int nMode)
{
	CHAR szFullpath[_MAX_PATH+1];
	FILE		*file = NULL;
	CHAR		txtbuf[1024];
	int nRet=0;
	int i;
	PPANEL_DLOG_RUN pData=NULL;
	PPANEL_DLOG_ITEM pItem=NULL;
	PPANEL_DLOG_ITEM_RUN pItemR=NULL;

	u_int32	mem_color = LOG_MEM_COLOR;

	ULONG ulTrendTop,ulTop;
	ULONG ulMax;
	PANEL_DLOG dHead;
	int rc;

	ASSERT(nRetCode != NULL);

	*nRetCode = 0;
	//	ファイル選択後、szPathにはプロジェクト名を含むパスが入っている
	//	それを分解
	// トレンドファイルのオープン  
	sprintf(txtbuf, "%s", FromPathCheck(MAKE_TREND_PATH_FNAME,0));
	TRACE1(("TRD : File=%s\n", txtbuf));
	if (access(txtbuf, 00) != 0) {
		return(NULL);
	}

	file = fopen(txtbuf, _T("rb"));
	if (file == NULL) {
		return(NULL);
	}

	/// todo 1. NSV6対応
	/// 共有メモリ領域を作成する（既に作成済みの場合は、そのポインタを取得する）
	/* NSV6:ユーザ指定アイコン読み出し用にパラメータ変更 */
	pData = (PPANEL_DLOG_RUN)DMLinkData2DataLog( pHandle, file, &nRet, nMode );
	if(!pData) {
		ulTrendTop = ulMax = 0;
		ASSERT(0);
		PNLInfoSRAM_L(pHandle, LDATA_LOG_NO, &ulTrendTop, &ulMax, 1);
		goto EXIT;
	}

	/* NSV6:CSV保存時の追い番数を設定 */
	if( pData->head.wVersion < 0x600 ){
		MAX_DATA_NO = MAX_TREND_NO_V5;
		PRJ_VERSION = pData->head.wVersion;
	}else{
		MAX_DATA_NO = MAX_TREND_NO;
		PRJ_VERSION = pData->head.wVersion;
	}

	//pItem = pData->pItem;
	//pItemR = pData->pItemR;
	pItem = (PPANEL_DLOG_ITEM)GETPTR_ADDR(pData,offSetItem) ;//[NSV3 Porting]
	pItemR = (PPANEL_DLOG_ITEM_RUN)GETPTR_ADDR(pData,offSetItemR);//[NSV3 Porting]

	/* $L書込み情報更新 */
	ulTrendTop = ulTop = ulMax = 0;
	if( pItem == NULL ){
		ASSERT(0);
		PNLInfoSRAM_L(pHandle, LDATA_LOG_NO, &ulTrendTop, &ulMax, 1);
	}else{
		ASSERT(0);
		/// todo 1. NSV6対応
		/// ﾃﾞｰﾀﾛｸﾞは、ｱﾗｰﾑ/ｲﾍﾞﾝﾄ履歴の次に保存するのでｱﾗｰﾑ/ｲﾍﾞﾝﾄ履歴情報を取得する
		PNLInfoSRAM_L(pHandle, LALARM_LOG_NO, &ulTop, &ulMax, 0);
		ulTrendTop = (ulTop + ulMax)*sizeof(short);

		ulMax = sizeof(PANEL_DLOG);
		for(i=0;i<pData->head.lItemNum;i++){
			//pItem = &pData->pItem[i];
			//pItemR = &pData->pItemR[i];
			pItem = (PPANEL_DLOG_ITEM)GETPTR_ADDR(pData,offSetItem)+i;//[NSV3 Porting]
			pItemR = (PPANEL_DLOG_ITEM_RUN)GETPTR_ADDR(pData,offSetItemR)+i;//[NSV3 Porting]
			if(pItem->nNum == 0 || pItem->nSave != 0) continue;
			ulMax += sizeof(PANEL_DLOG_SUB_HEAD4L);
			ulMax += (sizeof(time_t) + sizeof(NUM_NUM)*pItem->nNum)*pItem->lDispCnt;
			TRACE1(("trend %d num=%d cnt=%d\n",
					i, pItem->nNum, pItem->lDispCnt));
		}
		TRACE1(("Trend SRAM size top=%d max=%d\n", ulTrendTop, ulMax));
		ASSERT(0);
		PNLInfoSRAM_L(pHandle, LDATA_LOG_NO, &ulTrendTop, &ulMax, 1);
		ASSERT(0);
		if( nRet == 0 ) {							// 新規ﾃﾞｰﾀﾓｼﾞｭｰﾙ作成時$Lの内容更新する
			if( PNLGetSRAM_L(pHandle,ulTrendTop/sizeof(short),(sizeof(PANEL_DLOG)/sizeof(short)),(PSHORT)&dHead) ) {
				if(dHead.wVersion != pData->head.wVersion || dHead.lItemNum != pData->head.lItemNum){
					TrendMemorySave(pHandle,-1,-1,3,pData);
				} else {
					// SRAMに格納されているログデータを読み出す
					rc = TrendMemoryLoad(pHandle,pData);
					TRACE1(("##trend load ret=%d\n", rc));
				}
			}
		} else if( nRet==1 ) {						// ﾃﾞｰﾀﾓｼﾞｭｰﾙにﾘﾝｸOK
			nRet=0;
		}
	}
EXIT:
	// 画面ファイルのクローズ  
	if (file != NULL) {
		fclose(file);
	}
	*nRetCode = nRet;
	return pData;
}

// MODULE   : TrendQuit
// ABSTRACT : Trend データの開放
// FUNCTION : none
// NOTE     : 
// RETURN   : none
//	          
// CREATE   : 99-10-14    K.Konomi
// UPDATE   : none
/**
 * データログの開放を行います \n
 * @param void *pHandle \n
 *         I: RUN用ﾃﾞｰﾀﾛｸﾞ情報ﾊﾝﾄﾞﾙ \n
 * @return NONE \n
 * @todo 1. 2003.10.27 NSV6:終了時保存しない
 * @todo 2. 2004.01.29 NSV6対応:PPANEL_DLOG_RUNを共有ﾒﾓﾘ化する
 * @see PNLEndDatalog() \n
 * @note 
 *
 */
DllExport void TrendQuit(void *pHandle)
{
	PPANEL_DLOG_RUN pData = (PPANEL_DLOG_RUN)IPSSGetTrendData(pHandle);
	if(pData == NULL) return;
	// todo 2. NSV6対応
	DMTermDatMod( pHandle );	
}

/**
 * データログ設定のデバイス登録処理です \n
 * @param void *pHandle \n
 *         I: RUN用ﾃﾞｰﾀﾛｸﾞ情報ﾊﾝﾄﾞﾙ
 * @param short nType \n
 *         I: 処理ﾀｲﾌﾟ \n
 *            nType =	0:ローカルデバイスの登録(nSave=0のみ:常時ﾛｸﾞ) \n
 *						1:デフォルト値設定(nSave=0のみ:常時ﾛｸﾞ) \n
 *						2:ローカルデバイスの登録(nSave=1のみ：部品表示中) \n
 *						3:デフォルト値設定(nSave=1のみ：部品表示中) \n
 * @return NONE
 * @todo 1. NSV6:nType=3追加,ﾀｲﾐﾝｸﾞ入力追加
 * @todo 2. 2004.11.30 NSV620: ｻﾝﾌﾟﾘﾝｸﾞ周期間接指定対応
 * @see PNLSetDataAllPageDefault(), PNLRecalcLocalDev(), PNLSetLocalDeviceAll()
 * @note  2006.05.26 [NSV660]NSV6.260Eで実装したＳＰＵ対応を隠しとして実装しておく。
 *
 */
DllExport void TrendSetAddress(void *pHandle,short nType)
{
	PPANEL_DLOG_RUN pData = (PPANEL_DLOG_RUN)IPSSGetTrendData(pHandle);
	PPANEL_DLOG_ITEM pItem;			/// ﾃﾞｰﾀﾛｸﾞ設定情報（ﾌｧｲﾙ設定情報）
	PPANEL_DLOG_ITEM_RUN pItemR;	/// RUN専用ﾃﾞｰﾀﾛｸﾞ情報(ﾒﾓﾘ)
	PPANEL_USER_DLL pudData = (PPANEL_USER_DLL)pHandle;	/* 部品情報ポインタ		*/
	PPANEL_RUN_WINDOW pprwGlobal;
	int i,j;

	/// RUN用ﾃﾞｰﾀﾛｸﾞ情報ｴﾘｱおよびﾃﾞｰﾀﾛｸﾞ設定があるか確認する。設定がなければ処理を抜ける
	if(!pudData || !pudData->getprwGlobal() ) return;
	if(!pData) return;
	if(!((char *)pData+pData->offSetItem)) return;	//[NSV3 Porting]
	if(!((char *)pData+pData->offSetItemR)) return;	//[NSV3 Porting]
	pprwGlobal = pudData->getprwGlobal();
	/// ﾃﾞｰﾀﾛｸﾞｸﾞﾙｰﾌﾟのｸﾞﾙｰﾌﾟ登録数分ﾙｰﾌﾟする
	for(i=0;i<pData->head.lItemNum;i++){
		///ﾃﾞｰﾀﾛｸﾞｱﾄﾞﾚｽ設定の配列i番目のﾃﾞﾀ取得
		//pItem = &pData->pItem[i];
		//pItemR = &pData->pItemR[i];
		pItem = (PPANEL_DLOG_ITEM)GETPTR_ADDR(pData,offSetItem)+i;//[NSV3 Porting]
		pItemR = (PPANEL_DLOG_ITEM_RUN)GETPTR_ADDR(pData,offSetItemR)+i;//[NSV3 Porting]
		//ﾃﾞｰﾀﾛｸﾞ設定登録数が０の場合は、次のﾃﾞｰﾀﾘｸﾞｸﾞﾙｰﾌﾟの確認へ
		if(pItem->nNum == 0) continue;

#ifdef _LINUX
		/* NSV6:表示中ﾛｸﾞが画面上（表示中のﾌﾚｰﾑ上）に表示されているか確認する */
		if( nType==3 ){
			/// 2004.21.02 APT04-139不具合修正(ﾎﾟｯﾌﾟｱｯﾌﾟ画面表示時は、再登録が必要ならめﾌﾗｸﾞ再ｾｯﾄ)
			if(pprwGlobal && (pprwGlobal->getwindowid() > 0 && pItemR->nDevAdr)){
				pItemR->nDevAdr = 1;
			} else {
			        if( pItemR->nFirst && (pItem->nSave!=0) && pItemR->nEntry ){
				        pItemR->nDevAdr = 1;
			        }else{
				        pItemR->nDevAdr = 0;
			        }
		        }
		}
#endif

		if(nType == 0){
			/// 0:「常時ﾛｸﾞ」でのローカルデバイスの登録要求では、常時ﾛｸﾞの設定のみ登録する
			if(pItem->nSave == 0 && pItem->nType == 1 ) {// 00.11.15 K.Konomi Trigger Logのとき
				/// ｲﾍﾞﾝﾄ毎のｱﾄﾞﾚｽが登録されていれば、ﾃﾞﾊﾞｲｽ登録する（ﾓﾆﾀ登録用ﾃｰﾌﾞﾙに追加）
				IPSSDeviceAdr2Local(pHandle,&pItemR->numrTrigger,&pItem->addressTrigger, CHECK_BOOL );
			}
		} else if(nType == 1 || nType == 3){
			/// todo 1. NSV6対応
			/// 1:デフォルト値設定要求(常時)
			/// 3:デフォルト値設定要求(表示中)
			if( nType == 1) {					// 常時のみ
				/// ｲﾍﾞﾝﾄ毎のｱﾄﾞﾚｽ分ﾃﾞﾊﾞｲｽ登録数をｶｳﾝﾄする（現状$Bがﾃﾞﾌｫﾙﾄ値として入っているため常に登録される）
				/// NS-Dのｲﾍﾞﾝﾄ毎のｱﾄﾞﾚｽ登録を修正する必要あり（ADDRESS_NUMのtypeをTYPE_LOCALかTYPE_LOCALL以外にする）
				if(pItem->nType == 1){	// 00.11.15 K.Konomi Trigger Logのとき
					if( pItemR->nFirst && (pItem->nSave==0) ){
						/// ファイルからロードするのは、タスクで処理するので初回「常時ﾛｸﾞ」のみ初期化する
						/// ﾃﾞｰﾀﾛｸﾞ部品が表示されている場合、ｲﾍﾞﾝﾄ毎のﾓﾆﾀﾃﾞｰﾀﾃｰﾌﾞﾙの初期化する
						IPSSDeviceAdrCopy2NumDefault(pHandle,&pItemR->numrTrigger,&pItem->addressTrigger);
					} else if (pItem->nSave==0 ) {
						/// ｲﾍﾞﾝﾄ毎のｱﾄﾞﾚｽ分ﾃﾞﾊﾞｲｽ登録数をｶｳﾝﾄする（現状$Bがﾃﾞﾌｫﾙﾄ値として入っているため常に登録される）
						/// NS-Dのｲﾍﾞﾝﾄ毎のｱﾄﾞﾚｽ登録を修正する必要あり（ADDRESS_NUMのtypeをTYPE_LOCALかTYPE_LOCALL以外にする）
						IPSSCountLocalDev(pHandle,&pItem->addressTrigger);
					}
				}
			} else {							// 表示中
				if(pItem->nType == 1){	// 00.11.15 K.Konomi Trigger Logのとき
					if( pItemR->nFirst && ( (pItem->nSave!=0 && pItemR->nEntry) )){
						/// todo [NSV620] 不具合修正:ﾃﾞｰﾀﾛｸﾞが表示されているWindowに対して登録する
						if( pItemR->nWinId == pprwGlobal->getwindowid() ) {
							/// [ﾃﾞｰﾀﾛｸﾞ部品表示中のみのﾛｷﾞﾝｸﾞ」の設定がある場合の初回
							/// ﾃﾞｰﾀﾛｸﾞ部品が表示されている場合、ｲﾍﾞﾝﾄ毎のﾓﾆﾀﾃﾞｰﾀﾃｰﾌﾞﾙの初期化する
							IPSSDeviceAdrCopy2NumDefault(pHandle,&pItemR->numrTrigger,&pItem->addressTrigger);
						}
					}
				} else {
					/// todo 2. [NSV620] ｻﾝﾌﾟﾘﾝｸﾞ周期間接指定の場合 周期を取得する
					if( pItem->nIndirectInterval ) {	// 周期毎で間接指定あり
						if( pItemR->nFirst && ( (pItem->nSave!=0 && pItemR->nEntry) )){
							/// todo [NSV620] 不具合修正:ﾃﾞｰﾀﾛｸﾞが表示されているWindowに対して登録する
							if( pItemR->nWinId == pprwGlobal->getwindowid() ) {
								/// ﾃﾞｰﾀﾛｸﾞ部品が表示されている場合、ｻﾝﾌﾟﾘﾝｸﾞ周期間接指定のﾓﾆﾀﾃｰﾌﾞﾙの初期化する
								IPSSDeviceAdrCopy2NumDefault(pHandle,&pItemR->numrTrigger,&pItem->addressTrigger);
							}
						}
					}
				}
				// 2004.04.07 No5858不具合修正
				if(pItemR->nFirst && (pItem->nSave==0 || pItem->nSave!=0 && pItemR->nEntry)){
					/// todo [NSV620] 不具合修正:ﾃﾞｰﾀﾛｸﾞが表示されているWindowに対して登録する
					if( pItemR->nWinId == pprwGlobal->getwindowid() ) {
						if(pItem->nClear){
							/// 「ﾃﾞｰﾀﾛｸﾞ部品表示中のみのﾛｷﾞﾝｸﾞ」で「画面切替時ｸﾘｱｰする」の設定時、今までのデータは不要とする
							pItemR->lHead = -1;
							pItemR->nRinged = 0;
						}
					}
				}
			}	
		} else if(nType == 2){
			/// 2:「ﾃﾞｰﾀﾛｸﾞ部品表示中のみのﾛｷﾞﾝｸﾞ」でのローカルデバイスの登録要求
			if(pItem->nType == 1){	// 00.11.15 K.Konomi Trigger Logのとき
#ifdef _LINUX
				/* NSV6:NS本体はﾌﾚｰﾑ切り替えで非表示になった時はﾃﾞﾊﾞｲｽ登録しない */
				if(pItemR->nDevAdr && (pItem->nSave!=0) && pItemR->nEntry){
#else
				if((pItem->nSave!=0) && pItemR->nEntry){
#endif
				/// todo [NSV620] 不具合修正:ﾃﾞｰﾀﾛｸﾞが表示されているWindowに対して登録する
				if( pItemR->nWinId == pprwGlobal->getwindowid() ) {
						/// 「常時ﾛｸﾞ」の設定ではなくﾃﾞｰﾀﾛｸﾞ部品表示中の場合、ｲﾍﾞﾝﾄ毎のﾃﾞﾊﾞｲｽ登録を行う（ﾓﾆﾀ登録用ﾃｰﾌﾞﾙに追加）
						IPSSDeviceAdr2Local(pHandle,&pItemR->numrTrigger,&pItem->addressTrigger, CHECK_BOOL );
					}
				}
			} else {
				/// todo 2. [NSV620] ｻﾝﾌﾟﾘﾝｸﾞ周期間接指定の場合 周期を取得する
				if( pItem->nIndirectInterval ) {	// 周期毎で間接指定あり
#ifdef _LINUX
					/* NSV6:NS本体はﾌﾚｰﾑ切り替えで非表示になった時はﾃﾞﾊﾞｲｽ登録しない */
					if(pItemR->nDevAdr && (pItem->nSave!=0) && pItemR->nEntry){
#else
					if((pItem->nSave!=0) && pItemR->nEntry){
#endif
						/// todo [NSV620] 不具合修正:ﾃﾞｰﾀﾛｸﾞが表示されているWindowに対して登録する
						if( pItemR->nWinId == pprwGlobal->getwindowid() ) {
							/// 「常時ﾛｸﾞ」の設定ではなくﾃﾞｰﾀﾛｸﾞ部品表示中の場合、ｲﾍﾞﾝﾄ毎のﾃﾞﾊﾞｲｽ登録を行う（ﾓﾆﾀ登録用ﾃｰﾌﾞﾙに追加）
							IPSSDeviceAdr2Local(pHandle,&pItemR->numrTrigger,&pItem->addressTrigger, CHECK_CHANNEL );
						}
					}
				}
			}
		}
		///ﾃﾞｰﾀﾛｸﾞｱﾄﾞﾚｽ設定数分ﾙｰﾌﾟ
		for(j=0;j<pItem->nNum;j++){
			if(nType == 0){
				/// 0:「常時ﾛｸﾞ」でのローカルデバイスの登録要求
				if(pItem->nSave == 0){
					///常時ﾛｸﾞ設定の場合、ﾃﾞｰﾀﾛｸﾞｱﾄﾞﾚｽ、最大（間接指定ｱﾄﾞﾚｽ）、最小（間接指定ｱﾄﾞﾚｽ）のﾃﾞﾊﾞｲｽ登録を実施
					/// [NSV6260E] SPU対応：SPU収集情報を取得する。
					if( !pData->bSpuFlag ) {	// SPUの時はﾛｷﾞﾝｸﾞｱﾄﾞﾚｽのﾓﾆﾀは行わない
						IPSSDeviceAdr2Local(pHandle,&pItemR->numrLog[j],&pItem->data[j].addressLog, DTL_ChgDataType( pItem->data[j].nDataFormat ) );
					}
					IPSSDeviceAdr2Local(pHandle,&pItemR->numrMax[j],&pItem->data[j].addressMax, DTL_ChgDataType( pItem->data[j].nDataFormat ) );
					IPSSDeviceAdr2Local(pHandle,&pItemR->numrMin[j],&pItem->data[j].addressMin, DTL_ChgDataType( pItem->data[j].nDataFormat ) );
				}
			} else if(nType == 1 || nType == 3){
				/// todo 1. NSV6対応
				/// 1:デフォルト値設定要求(常時)
				/// 3:デフォルト値設定要求(表示中)
				if( nType == 1) {					// 常時のみ
					/// pItem->nSave==0: 「常時ﾛｸﾞ」 or 
					/// pItem->nSave!=0: 「ﾃﾞｰﾀﾛｸﾞ部品表示中のみのﾛｷﾞﾝｸﾞ」の設定があり
					/// pItemR->nEntry==1:ﾃﾞｰﾀﾛｸﾞ部品が表示されている場合、(ﾃﾞｰﾀﾛｸﾞ部品で表示時ｾｯﾄされる)
					if(pItemR->nFirst && (pItem->nSave==0) ){
						/// ファイルからロードしたときで 「常時ﾛｸﾞ」 or 「ﾃﾞｰﾀﾛｸﾞ部品表示中のみのﾛｷﾞﾝｸﾞ」の設定があり
						/// ﾃﾞｰﾀﾛｸﾞ部品が表示されている場合、ﾃﾞｰﾀﾛｸﾞｱﾄﾞﾚｽ、最大（間接指定ｱﾄﾞﾚｽ）、最小（間接指定ｱﾄﾞﾚｽ）
						/// ﾓﾆﾀﾃﾞｰﾀﾃｰﾌﾞﾙの初期化を行う（設定ありの場合のみ）
						/// [NSV6260E] SPU対応：SPU収集情報を取得する。
						if( !pData->bSpuFlag ) {	// SPUの時はﾛｷﾞﾝｸﾞｱﾄﾞﾚｽのﾓﾆﾀは行わない
							IPSSDeviceAdrCopy2NumDefault(pHandle,&pItemR->numrLog[j],&pItem->data[j].addressLog);
						}
						IPSSDeviceAdrCopy2NumDefault(pHandle,&pItemR->numrMax[j],&pItem->data[j].addressMax);
						IPSSDeviceAdrCopy2NumDefault(pHandle,&pItemR->numrMin[j],&pItem->data[j].addressMin);
					} else if ( pItem->nSave==0 ) {
						/// ﾃﾞﾊﾞｲｽ登録数をｶｳﾝﾄする（ｱﾄﾞﾚｽ、最大、最小：最大最小は、間接指定ｱﾄﾞﾚｽが登録されている場合
						/// のみｶｳﾝﾄする）
						/// [NSV6260E] SPU対応：SPU収集情報を取得する。
						if( !pData->bSpuFlag ) {	// SPUの時はﾛｷﾞﾝｸﾞｱﾄﾞﾚｽのﾓﾆﾀは行わない
							IPSSCountLocalDev(pHandle,&pItem->data[j].addressLog);
						}
						IPSSCountLocalDev(pHandle,&pItem->data[j].addressMax);
						IPSSCountLocalDev(pHandle,&pItem->data[j].addressMin);
					}
				} else {							// 表示中のみ
					if( pItemR->nFirst && ( (pItem->nSave!=0 && pItemR->nEntry) )){
						/// todo [NSV620] 不具合修正:ﾃﾞｰﾀﾛｸﾞが表示されているWindowに対して登録する
						if( pItemR->nWinId == pprwGlobal->getwindowid() ) {
							/// [ﾃﾞｰﾀﾛｸﾞ部品表示中のみのﾛｷﾞﾝｸﾞ」の設定がある場合の初回
							/// [NSV6260E] SPU対応：SPU収集情報を取得する。
							if( !pData->bSpuFlag ) {	// SPUの時はﾛｷﾞﾝｸﾞｱﾄﾞﾚｽのﾓﾆﾀは行わない
								IPSSDeviceAdrCopy2NumDefault(pHandle,&pItemR->numrLog[j],&pItem->data[j].addressLog);
							}
							IPSSDeviceAdrCopy2NumDefault(pHandle,&pItemR->numrMax[j],&pItem->data[j].addressMax);
							IPSSDeviceAdrCopy2NumDefault(pHandle,&pItemR->numrMin[j],&pItem->data[j].addressMin);
						}
					}
				}
			} else if(nType == 2){
				/// 2:「ﾃﾞｰﾀﾛｸﾞ部品表示中のみのﾛｷﾞﾝｸﾞ」でのローカルデバイスの登録要求
#ifdef _LINUX
				/* NSV6:NS本体はﾌﾚｰﾑ切り替えで非表示になった時はﾃﾞﾊﾞｲｽ登録しない */
				if(pItemR->nDevAdr && (pItem->nSave!=0) && pItemR->nEntry){
#else
				if((pItem->nSave!=0) && pItemR->nEntry){
#endif
					/// todo [NSV620] 不具合修正:ﾃﾞｰﾀﾛｸﾞが表示されているWindowに対して登録する
					if( pItemR->nWinId == pprwGlobal->getwindowid() ) {
						/// 「ﾃﾞｰﾀﾛｸﾞ部品表示中のみのﾛｷﾞﾝｸﾞ」の設定がありﾃﾞｰﾀﾛｸﾞ部品が表示されている場合
						/// ﾃﾞｰﾀﾛｸﾞｱﾄﾞﾚｽ、最大（間接指定ｱﾄﾞﾚｽ）、最小（間接指定ｱﾄﾞﾚｽ）のﾃﾞﾊﾞｲｽ登録を実施
						/// [NSV6260E] SPU対応：SPU収集情報を取得する。
						if( !pData->bSpuFlag ) {	// SPUの時はﾛｷﾞﾝｸﾞｱﾄﾞﾚｽのﾓﾆﾀは行わない
							IPSSDeviceAdr2Local(pHandle,&pItemR->numrLog[j],&pItem->data[j].addressLog, DTL_ChgDataType( pItem->data[j].nDataFormat ) );
						}
						IPSSDeviceAdr2Local(pHandle,&pItemR->numrMax[j],&pItem->data[j].addressMax, DTL_ChgDataType( pItem->data[j].nDataFormat ) );
						IPSSDeviceAdr2Local(pHandle,&pItemR->numrMin[j],&pItem->data[j].addressMin, DTL_ChgDataType( pItem->data[j].nDataFormat ) );
					}
				}
			}
		}
		/// todo 1. NSV6:ﾀｲﾐﾝｸﾞ入力用登録処理追加(常時登録時に登録しておく)
		if( pData->head.wVersion >= PANEL_DLOG_RUN_VERSION_6 ){
			if( pItem->nTimingInput ) {					// ﾀｲﾐﾝｸﾞ入力監視する場合
				if (nType==0){							// 0:ﾛｰｶﾙﾃﾞﾊﾞｲｽの登録(nSave=0のみ:常時ﾛｸﾞ)
					if( !pItem->nSave ){				// 常時のみ対象
						IPSSDeviceAdr2Local(pHandle,&pItemR->numrTiming,&pItem->addressTiming, CHECK_BOOL );
					}
				} else if (nType==1) {					// 1:ﾃﾞﾌｫﾙﾄ値設定(nSave=0のみ:常時ﾛｸﾞ)
					if( pItemR->nFirst && !pItem->nSave ) {
						IPSSDeviceAdrCopy2NumDefault(pHandle,&pItemR->numrTiming,&pItem->addressTiming);
					} else if ( !pItem->nSave ) {
						IPSSCountLocalDev(pHandle,&pItem->addressTiming);
					}
				} else if(nType == 2){					// 2:ﾛｰｶﾙﾃﾞﾊﾞｲｽの登録(nSave=1のみ：部品表示中)
#ifdef _LINUX
					/* NSV6:NS本体はﾌﾚｰﾑ切り替えで非表示になった時はﾃﾞﾊﾞｲｽ登録しない */
					if(pItemR->nDevAdr && (pItem->nSave!=0) && pItemR->nEntry){
#else
					if((pItem->nSave!=0) && pItemR->nEntry){
#endif
						/// todo [NSV620] 不具合修正:ﾃﾞｰﾀﾛｸﾞが表示されているWindowに対して登録する
						if( pItemR->nWinId == pprwGlobal->getwindowid() ) {
							IPSSDeviceAdr2Local(pHandle,&pItemR->numrTiming,&pItem->addressTiming, CHECK_BOOL);
						}
					}
				} else if(nType == 3){					// 3:ﾃﾞﾌｫﾙﾄ値設定(nSave=1のみ：部品表示中)
					if( (pItemR->nFirst) && ( pItem->nSave && pItemR->nEntry ) ){
						/// todo [NSV620] 不具合修正:ﾃﾞｰﾀﾛｸﾞが表示されているWindowに対して登録する
						if( pItemR->nWinId == pprwGlobal->getwindowid() ) {
							IPSSDeviceAdrCopy2NumDefault(pHandle,&pItemR->numrTiming,&pItem->addressTiming);
						}
					}
				}
			}
		}
#ifdef _LINUX
		/// 0:「常時ﾛｸﾞ」でのローカルデバイスの登録要求時、ﾛｸﾞ有りﾌﾗｸﾞをﾘｾｯﾄする
		if(nType == 0 && pItem->nSave==0)	// 00.10.23 K.Konomi データログの登録順変更に伴ない修正
			pItemR->nEntry = 0;
#else
		if(nType == 0)
			pItemR->nEntry = 0;
#endif
	}

#ifndef _LINUX
	/// 2003.03.17 del APT02-132不具合修正 NSでは使用しなため削除
	if(nType == 0){
		/// 0:「常時ﾛｸﾞ」でのﾛｰｶﾙﾃﾞﾊﾞｲｽの登録要求時、ﾃﾞｰﾀﾛｸﾞ保存制御用ｱﾄﾞﾚｽのｱﾄﾞﾚｽ登録（NSでは設定なし）
		IPSSDeviceAdr2Local(pHandle,&pData->numrSaveCtrl,&pData->addressSaveCtrl);
	} else if(nType == 1){
		/// 1:デフォルト値設定要求
		if(pItemR->nFirst){		
			/// ファイルからロードしたときのみ,ﾃﾞｰﾀﾛｸﾞ保存制御用ｱﾄﾞﾚｽのﾃﾞﾌｫﾙﾄの登録（NSでは設定なし）
			IPSSDeviceAdrCopy2NumDefault(pHandle,&pData->numrSaveCtrl,&pData->addressSaveCtrl);
		} else {
			/// ﾃﾞｰﾀﾛｸﾞ保存制御用ｱﾄﾞﾚｽのﾃﾞﾌｫﾙﾄの登録数のｶｳﾝﾄ（NSでは設定なし）
			IPSSCountLocalDev(pHandle,&pData->addressSaveCtrl);
		}
	}
#endif
}
#ifdef FILETIME_VERSION
static long CheckFtime(FILETIME *nowt,FILETIME *lastt,long lInterval)
{
	FILETIME ft;

	ASSERT(lastt != NULL);

	ft = *lastt;
/* XXX */
	lInterval *= (1000*1000*10);
	if(ft.dwLowDateTime+lInterval < ft.dwLowDateTime){	/* overflow */
		ft.dwLowDateTime += lInterval;
		ft.dwHighDateTime++;
	} else {
		ft.dwLowDateTime += lInterval;
	}
	return CompareFileTime(nowt,&ft);
}
#else
/**
 * @todo 1. 2004.01.30 NSV6:周期が500msec秒単位であればTICK秒まで確認する
 * @todo 2.	2007.07.27 市場不具合 0.5msのときにデータログが止まる。（最上位ビットの半転により、負になって計算が合わないため。）
 * @note    2006.05.26 [NSV660]NSV6.260Eで実装したＳＰＵ対応を隠しとして実装しておく。
*/
static long CheckFtime(TIMESTAMP *nowt,TIMESTAMP *lastt,long lInterval,long lVersion, BOOL bSpu)
{
	long	lOne1 = 0;
	long	lOne2 = 0;
//====================================================
// [NSV3 Porting] hanges for datalog .5sec log
//====================================================


	/// Ver6以下か、周期が500msec単位の場合のみTickまで確認
	if( lVersion >= PANEL_DLOG_RUN_VERSION_6 && ( ( lInterval % 10 ) || bSpu ) ) {
		// todo 2. 最上位ビットを無視する。
		//lOne1 = nowt->time*1000+ ((nowt->tick&0x0000ffff)*CLOCKS_PER_SEC/1000);
		//lOne2 = lastt->time*1000+((lastt->tick&0x0000ffff)*CLOCKS_PER_SEC/1000);
#ifndef _LINUX
		nowt->tick = ( ( nowt->tick & 0x0000ffff ) * CLOCKS_PER_SEC / 1000 );
		lastt->tick= ( ( lastt->tick & 0x0000ffff ) * CLOCKS_PER_SEC / 1000 );
		lOne1 = PNLTimeMillisecond(lastt, nowt);
#endif		
		lOne2 = lInterval*100;	

		// �����́A10�{�����l�Ŋi�[����Ă���
//====================================================
		// [NSV3 Porting] hanges for datalog .5sec log
//====================================================

#ifdef _LINUX

	if(nowt->time==lastt->time)
		lOne1=(nowt->tick-lastt->tick);

		else if(nowt->time>lastt->time)
			lOne1=500+(nowt->tick);

		if(lOne1<0)
			lOne1=abs(lOne1);
#endif			
	

	
		} else {
		lOne1 = nowt->time;
		lOne2 = lastt->time;
		if( lVersion >= PANEL_DLOG_RUN_VERSION_6 ) {
			lOne2 += lInterval/10;		// 周期は、10倍した値で格納されている
		} else {
			lOne2 += lInterval;
		}
	}
	if ( lOne1 >= lOne2 ) {
		return (1);
	} else {
		return (-1);
	}
}
#endif
static int ConvBcd2Bin(ULONG s, short *d)
{
	int i;
	WORD val0,val1,n[4];
	val0 = (WORD)s;
	for(i=0;i<4;i++){
		n[i] = val0 % 16;
		if(n[i] >= 10) return 1;	/* BCD error */
		val0 /= 16;
	}
	val1 = 0;
	for(i=0;i<4;i++){
		val1 *= 10;
		val1 += n[3-i];
	}

	ASSERT(d != NULL);

	*d = (short)val1;
	return 0;

}
static int ConvDBcd2Bin(ULONG s,long *d)
{
	int i;
	unsigned long val0,val1,n[8];
	val0 = s;
	for(i=0;i<8;i++){
		n[i] = val0 % 16;
		if(n[i] >= 10) return 1;	/* BCD error */
		val0 /= 16;
	}
	val1 = 0;
	for(i=0;i<8;i++){
		val1 *= 10;
		val1 += n[7-i];
	}

	ASSERT(d != NULL);

	*d = (long)val1;
	return 0;
}
// MODULE   : TrendDataConversion
// ABSTRACT : Trend データ値の変換
// FUNCTION : none
// NOTE     : 
// RETURN   : 
// CREATE   : 99-10-27    K.Konomi
// UPDATE   : none
/**
 * @todo 1. 2004.02.18 NSV6: 常時ﾛｸﾞ点数拡張に伴い実数はFLOATで保持する。その他も常にLONGとしない。
*/
void TrendDataConversion(short nType,NUM_NUM *num)
{
	ULONG ulData;
#ifdef _LINUX
	float f;
	TCHAR szStr[257];
	CHAR	szMulti[128+1];
#endif

	ASSERT(num != NULL);

	if(!num->nValid) return;		/* 値が有効でない */
	/* 表示処理を簡単にするため short->long 変換を行う */
	switch(nType){
	case 0:		/* INT(符号付き1word) */
		num->data.sData = num->data.sData;
		num->nType = DLOG_TYPE_SHORT;
		break;
	case 1:		/* UINT(符号無し1word) */
		num->data.wData = num->data.wData;
		num->nType = DLOG_TYPE_WORD;
		break;
	case 2:		/* DINT(符号付き2word) */
		num->data.lData = num->data.lData;
		num->nType = DLOG_TYPE_LONG;
		break;
	case 3:		/* UDINT(符号付き2word) */
		num->data.ulData = num->data.ulData;
		num->nType = DLOG_TYPE_ULONG;
		break;
	case 4:		/* real(float) */
		/// todo 1.NSV6:floatのまま保存するように変更
#ifdef _LINUX	// 00.10.18 K.Konomi floatについてハングする件を修正
		// [SAKAUE_2000_10_05]
		// [実数データとしてOKかどうかの判定を追加する]
		// [実数データとして認められない場合は0となり処理を続行する]
		memmove(&f, &num->data.fData, sizeof(float));
		_isnan_os9( &f );
		num->data.fData = f;
#endif
		num->nType = DLOG_TYPE_FLOAT;
		break;
	case 5:		/* BCD(符号無し1word) */
		ulData = (unsigned long)num->data.wData;
		if(ConvBcd2Bin(ulData,&num->data.sData))
			num->nValid = 0;		/* BCD error */
		num->nType = DLOG_TYPE_SHORT;
		break;
	case 6:		/* BCD(符号無し2word) */
		ulData = num->data.ulData;
		if(ConvDBcd2Bin(ulData,&num->data.lData))
			num->nValid = 0;		/* BCD error */
		num->nType = DLOG_TYPE_LONG;
		break;
	case 7:		/* BCD1(符号付き1word) 最上位桁 Fが符号 */
		ulData = (unsigned long)num->data.wData;
		if((ulData & 0xf000)==0xf000){	// 負の時
			if(ConvBcd2Bin(ulData & 0xfff,&num->data.sData))
				num->nValid = 0;		/* BCD error */
			else
				num->data.sData *= (-1);
		} else {
			if(ConvBcd2Bin(ulData,&num->data.sData)){
				num->nValid = 0;		/* BCD error */
			} else {
				if((ulData & 0xf000) > 0x9000)
					num->nValid = 0;		/* BCD error */
			}
		}
		num->nType = DLOG_TYPE_SHORT;
		break;
	case 8:		/* BCD1(符号付き2word) 最上位桁 Fが符号 */
		ulData = num->data.ulData;
		if((ulData & 0xf0000000)==0xf0000000){	// 負の時
			if(ConvDBcd2Bin(ulData & 0xfffffff,&num->data.lData))
				num->nValid = 0;		/* BCD error */
			else
				num->data.lData *= (-1);
		} else {
			if(ConvDBcd2Bin(ulData,&num->data.lData)){
				num->nValid = 0;		/* BCD error */
			} else {
				if((ulData & 0xf0000000) > 0x90000000)
					num->nValid = 0;		/* BCD error */
			}
		}
		num->nType = DLOG_TYPE_LONG;
		break;
	case 9:		/* BCD2(符号付き1word) 最上位1bitが符号 */
		ulData = (unsigned long)num->data.wData;
		if(ConvBcd2Bin((ulData & 0x7fff),&num->data.sData))
			num->nValid = 0;		/* BCD error */
		else {
			if(ulData & 0x8000)
				num->data.sData *= (-1);
		}
		num->nType = DLOG_TYPE_SHORT;
		break;
	case 10:	/* BCD2(符号付き2word) 最上位1bitが符号 */
		ulData = num->data.ulData;
		if(ConvDBcd2Bin(ulData & 0x7fffffff,&num->data.lData))
			num->nValid = 0;		/* BCD error */
		else {
			if(ulData & 0x80000000)
				num->data.lData *= (-1);
		}
		num->nType = DLOG_TYPE_LONG;
		break;
	}
}
// MODULE   : TrendCheck
// ABSTRACT : Trend dataの確認
// FUNCTION : none
// NOTE     : 
// RETURN   : 
// CREATE   : 99-10-14    K.Konomi
// UPDATE   : none
/**
 * データロギング処理を行う関数です。\n
 * @param	void *pHandle		I:ハンドル
 * @param	TIMESTAMP *fTime	I:現在時刻
 * @param	int nType \n
 *         I: =0 常時監視のみ =1 表示中のみ 
 * @return	short	0 - データ種別が無効\n
 *					1 - 保存・取得成功\n
 * @todo 1. 2004.01.29 NSV6対応 時刻をTIMESTAMPに変更
 *                     ｱｸｾｽ中ﾌﾗｸﾞ制御追加
 * @todo 2. 2004.02.18 NSV6: ﾛｷﾞﾝｸﾞ種類追加(ﾀｲﾐﾝｸﾞ入力制御追加)
 * @todo 3. 2004.11.30 NSV620: ｻﾝﾌﾟﾘﾝｸﾞ周期間接指定対応
 * @todo 4. 2005.12.07 NSV660: APT05-080 市場不具合対応
 * @see PNLEndDatalog() \n
 * @note ﾃﾞｰﾀﾛｸﾞﾀｽｸ処理 nType=0 / 本体 nType=1 でCallする
 *         2006.05.26 [NSV660]NSV6.260Eで実装したＳＰＵ対応を隠しとして実装しておく。
*/
#ifdef FILETIME_VERSION
DllExport void TrendCheck(void *pHandle,FILETIME *fTime)
#else
DllExport void TrendCheck(void *pHandle,TIMESTAMP *fTime, int nType)
#endif
{
	PPANEL_DLOG_RUN pData = (PPANEL_DLOG_RUN)IPSSGetTrendData(pHandle);
	PPANEL_DLOG_ITEM pItem;	
	PPANEL_DLOG_ITEM_RUN pItemR;	
	int 	i,j,ret;
	long	lHead;
#ifdef _LINUX
	WORD wVal;
	ULONG ulVal;
#else
	ULONG ulVal;
#endif
	BOOL bLog,bInvalid;
#ifdef FILETIME_VERSION
	FILETIME *ftLast;
#else
	TIMESTAMP ftLast;
	static TIMESTAMP ftSpuLast;
#endif
	PPANEL_USER_DLL pudData = (PPANEL_USER_DLL)pHandle;	// 部品情報ポインタ
	PPANEL_RUN_GLOBAL pprgGlobal = pudData->getprgGlobal();	// ラングローバル構造体	
	long lAddr=PANEL_SYSMEM_OM_OFFSET;					// システムメモリアクセス用OFFSET
	long lSaveCount=CSV_PERIODICAL_SAVE_LCOUNT;			// 秒周期は、3000点単位

	if(!pData) return;
	if(!((char *)pData+pData->offSetItem)) return; // [NSV3 Porting]
	if(!((char *)pData+pData->offSetItemR)) return; // [NSV3 Porting]
	
	////////////////////////////////////////////////////////////////////////////////////////////////
	// データログ設定グループ分監視する
	for(i=0;i<pData->head.lItemNum;i++){
		//pItem = &pData->pItem[i];
		//pItemR = &pData->pItemR[i];
		pItem = (PPANEL_DLOG_ITEM)GETPTR_ADDR(pData,offSetItem)+i ;//[NSV3 Porting]
		pItemR = (PPANEL_DLOG_ITEM_RUN)GETPTR_ADDR(pData,offSetItemR)+i;//[NSV3 Porting]
		if(pItem->nNum == 0) {continue;}
		/// todo 1. NSV6:処理ﾀｲﾌﾟ=0は、常時のみ／=1は、表示中のみﾛｷﾞﾝｸﾞする
		if( nType == 0 ) {							// 常時(ﾀｽｸ側で処理)
			if(pItem->nSave > 0) {
				continue;							// 常時のみなので画面表示は、飛ばす
			}
			/// ﾗﾝ側でCSV出力が完了したので、VRAM上のﾛｷﾞﾝｸﾞﾃﾞｰﾀを$Lに格納する
			if(pItemR->nCsvOut==CSV_COMPLETE){
				/// CSV出力が完了したらVRAMにﾛｷﾞﾝｸﾞされている分の内容を$Lに反映する
				pItemR->nCsvOut=CSV_NO_REQ;
//printf("CSV出力が完了 TrendMemorySave Call!!! Group=%d,lHead=%d,lock=%d,nCsvAdd=%d,nCsvNo=%d:%d",i,pItemR->lHead,pItemR->nCsvLock,pItemR->nCsvAdd,pData->head.nGroupCsvNo[i],pItemR->nCsvNo);
				/// [NSV6.1]ﾛｸﾞ停止時に残りのﾛｸﾞを追加する。次回新規CSVﾌｧｲﾙに保存
				if( pItem->nTimingInput && !pItemR->nLastTiming) {
					pItemR->nCsvAdd = 0;			// 次回次のファイルから書き出すため、追加フラグOFF				}
					pItemR->nCsvNo = 0;				// 2004.08.04 次回次のファイルから書き出すためCSV保存用連番初期化
				}
				TrendMemorySave(pHandle,i,pItemR->lHead,5,pData);
//printf("->nCsvAdd=%d,nCsvNo=%d:%d\n",pItemR->nCsvAdd,pData->head.nGroupCsvNo[i],pItemR->nCsvNo);
			}
		} else {									// 表示中のみ(RUN側で処理)
			if( pItem->nLogMarkClear ) {			// 定期保存の実態は、ラン
				lSaveCount=CSV_PERIODICAL_SAVE_LCOUNT;	// 秒周期は、3000点単位
				if( ((pItem->lInterval%10)||pData->bSpuFlag) && ((pItemR->offsetwTick)) ) {	// SPU対応
					lSaveCount=CSV_PERIODICAL_SAVE_COUNT;// 0.5秒周期は、1000点単位
				}
				if( pItemR->nCsvErrCnt ) {				// CSV未書き込みﾌﾗｸﾞON？
					lSaveCount*=(pItemR->nCsvErrCnt+1);		// 前回CSV出力失敗しているので失敗回数分考慮
				}
				if( (pItemR->lHead-pItemR->lCsvHead+1) >= (lSaveCount/pItem->nNum)-1 ||
					(pItemR->lHead+1 >= pItem->lDispCnt) ){
					// 定期保存開始１サイクル前に$SB51（定期保存中ﾌﾗｸﾞ）をONする(ラン側で処理）
					PNLSetCB(pprgGlobal, lAddr + PANEL_SYSCB_SAVE_DLOGSTATE, 1, 0);
				}
				/// ﾀｽｸからのCSV出力要求があった場合、ﾗﾝ側で行う
				if( pItemR->nCsvOut==CSV_WRITE_REQ ) {		// CSV出力要求
					ret=TrendDataAccess(pHandle,0x84,i);	// CSV出力
					if( !ret ) {
						pItemR->nCsvErrCnt=0;				// CSV未書き込み回数をリセット
					}else{
						if(pItemR->lHead + 1 >= pItem->lDispCnt){	// CFを抜いている間にリングした
							pItemR->nCsvErrCnt=1;			// CSV未書き込み回数をリセット
						} else {
							pItemR->nCsvErrCnt++;			// CSV未書き込み回数ｲﾝｸﾘﾒﾝﾄ
						}
					} 
//printf("TrendDataAccess ret=%d,pItemR->lHead + 1[%d] pItem->lDispCnt[%d] nCsvErrCnt=%d nCsvAdd=%d nCsvNo=%d\n",ret,(pItemR->lHead+1),pItem->lDispCnt,pItemR->nCsvErrCnt,pItemR->nCsvAdd,pItemR->nCsvNo );
					// 定期保存終了後$SB51（定期保存中ﾌﾗｸﾞ）をOFFする
					PNLSetCB(pprgGlobal, lAddr + PANEL_SYSCB_SAVE_DLOGSTATE, 0, 0);
					pItemR->nCsvOut=CSV_COMPLETE;		// CSV出力完了
				}
			}
			if(!pItem->nSave || pItem->nSave > 0 && pItemR->nEntry == 0) {	
				continue;							// 画面表示中のものでないので飛ばす
			}
		}
		if(pItemR->nStop){
			if(pItemR->nPartsAck){
				pItemR->nPartsAck = 0;
				pItemR->nChanged = 0;
			}

// 2004-06-16	6195修正	ログしなくても上下限値はモニタしたい
			for(j=0;j<pItem->nNum;j++){
				IPSSSetNumrData(pHandle,&pItem->data[j].addressMax,&pItemR->numrMax[j], 0);
				IPSSSetNumrData(pHandle,&pItem->data[j].addressMin,&pItemR->numrMin[j], 0);
				// todo 4. APT05-080対応 BCD/BIN対応がされていないため追加
				if(pItem->data[j].nIndirectMax == 1)
					TrendDataConversion(pItem->data[j].nDataFormat,(NUM_NUM*)&pItemR->numrMax[j]);
				if(pItem->data[j].nIndirectMin == 1)
					TrendDataConversion(pItem->data[j].nDataFormat,(NUM_NUM*)&pItemR->numrMin[j]);
			}

			continue;		/* 停止中 */
		}
		bLog = FALSE;
		if(pItemR->nFirst){	/* ロード後初めて */
			pItemR->nFirst = 0;
			pItemR->nLastEvent = 0;
			pItemR->nLastTiming = 0;		// todo 2. NSV6:ﾀｲﾐﾝｸﾞ入力停止ﾌﾗｸﾞﾘｾｯﾄ
			pItemR->nCsvOut=0;				// todo 2. NSV6:CSV出力ﾌﾗｸﾞﾘｾｯﾄ
			pItemR->nCsvLock=0;				// NSV6:CSV出力禁止
		}
		/// todo 1. NSV6:ﾗﾝ側でｱｸｾｽ中の場合は、次のﾓﾆﾀ監視で処理するようにする
		if(pItemR->nAccess) { continue; }	// ｱｸｾｽ中なので更新できない(ﾗﾝで処理中)

		/// todo 2. NSV6:ﾀｲﾐﾝｸﾞ入力監視処理追加
		if( pItem->nTimingInput ) {					// ﾀｲﾐﾝｸﾞ入力監視する場合
			// 2004.04.22 [NSV6]通信別ﾀｽｸ化した影響によりこの関数で変化したかがとれない
			IPSSSetNumrData(pHandle,&pItem->addressTiming,&pItemR->numrTiming, 0);
			/// ﾀｲﾐﾝｸﾞ入力ｱﾄﾞﾚｽの値を確認
#ifdef _LINUX
			if( IPSSIsNumrData(&pItemR->numrTiming, &wVal) != 0 ) {	/* get current data */
				wVal &=1;
				if( wVal != pItemR->nLastTiming ) {
					bLog = TRUE;
				}
				pItemR->nLastTiming = (wVal)? 1:0;	// ﾀｲﾐﾝｸﾞﾌﾗｸﾞをON/OFFする
			}
#else
 			if( IPSSIsNumrData(&pItemR->numrTiming, &ulVal) != 0 ) { 	/* get current data */
				ulVal &= 1;
				if( ulVal != pItemR->nLastTiming ){
					bLog = TRUE;
				}
				pItemR->nLastTiming = (ulVal)? 1:0;	// ﾀｲﾐﾝｸﾞﾌﾗｸﾞをON/OFFする
			}
#endif
			if( bLog && pItemR->nLastTiming ) {	// ﾀｲﾐﾝｸﾞ入力開始時間をﾛｸﾞする
				if( pItem->nTimingInputClear ||pData->bSpuFlag) {// ﾀｲﾐﾝｸﾞ入力開始時ﾛｸﾞｸﾘｱする？
					if( nType == 0 ) {			// 常時(ﾀｽｸ側で処理)
						TrendDataAccess(pHandle,1,i);	// ｸﾘｱ
						/// ｲﾍﾞﾝﾄのときは、初回ログにSTARTをﾛｷﾞﾝｸﾞする。
						if( (pItem->nType==1) || (pItemR->lHead >= 0) ){
							TrendDataAccess(pHandle,5,i);// 開始ﾏｰｸﾛｷﾞﾝｸﾞ(START)
						}
					} else {
						TrendDataAccess(pHandle,1,i);	// ｸﾘｱ
						/// ｲﾍﾞﾝﾄのときは、初回ログにSTARTをﾛｷﾞﾝｸﾞする。
						if( (pItem->nType==1) || (pItemR->lHead >= 0) ){
							TrendDataAccess(pHandle,5,i);// 開始ﾏｰｸﾛｷﾞﾝｸﾞ(START)
						}
					}
				} else {
					/// ｲﾍﾞﾝﾄのときは、初回ログにSTARTをﾛｷﾞﾝｸﾞする。
					if( (pItem->nType==1) || (pItemR->lHead >= 0) ) {
						TrendDataAccess(pHandle,5,i);// 開始ﾏｰｸﾛｷﾞﾝｸﾞ(START)
					}
				}
				/// 2006.04.04 SPUの時ログ時刻を保持しておく
				if ( pData->bSpuFlag ) {
					ftSpuLast.time=fTime->time;
					ftSpuLast.tick=fTime->tick;
				}
			} else if (bLog && !pItemR->nLastTiming) {// ﾀｲﾐﾝｸﾞ入力停止時間をﾛｸﾞする
				TrendDataAccess(pHandle,6,i);		// 停止ﾏｰｸﾛｷﾞﾝｸﾞ(END)
				/// [NSV6.1]ﾘﾝｸﾞしないｵﾌﾟｼｮﾝ設定時ﾘﾝｸﾞしたﾃﾞｰﾀは、ﾛｷﾞﾝｸﾞしない
				if( pItem->nNoRing ) {
					if( pItemR->lHead+1 >= pItem->lDispCnt ){
						pItemR->nCsvLock=1;					// NSV6:CSV出力禁止
						continue;
					}
				}
				// [NSV6.1]停止時、定期保存の場合は保存する場合以下処理するようにする(2004.07.07時点無効)
				if( pItem->nLogMarkClear ) {		// 定期保存
					// 未書き込み状態でリングした場合は残りを書こうとする
					if(pItemR->lCsvHead != 0 && pItemR->nCsvRinged == 1){
	
						if(pItemR->nForceCsvWrite != 2){
							pItemR->nForceCsvWrite = 1;
						}
						PNLSetCB(pprgGlobal, lAddr + PANEL_SYSCB_SAVE_DLOGSTATE, 1, 0);
						pItemR->nCsvOut=CSV_WRITE_REQ;	// 保存要求ｾｯﾄ
					}else{
						pItemR->nForceCsvWrite = 0;
						if( nType == 0 ) {					// 常時(ﾀｽｸ側で処理)
							/// 本体で$Lからﾛｸﾞﾃﾞｰﾀを読出してCSV出力処理を行う
							/// 出力中は、$Lへの更新は行わない
							if( !pItemR->nCsvOut || pItemR->nCsvOut==CSV_COMPLETE ) {
								PNLSetCB(pprgGlobal, lAddr + PANEL_SYSCB_SAVE_DLOGSTATE, 1, 0);
								pItemR->nCsvOut=CSV_WRITE_REQ;	// 保存要求ｾｯﾄ
							}
						} else {							// 表示中(ﾗﾝ側で処理)
							PNLSetCB(pprgGlobal, lAddr + PANEL_SYSCB_SAVE_DLOGSTATE, 1, 0);
							/// 表示中は、本体で監視しているのでここで保存処理を行う
							ret=TrendDataAccess(pHandle,0x84,i);	// 保存
							if( !ret ) {
								pItemR->nCsvErrCnt=0;		// CSV未書き込み回数をリセット
								pItemR->nCsvAdd = 0;		// [NSV6.1]次回次のファイルから書き出すため、追加フラグOFF				}
								pItemR->nCsvNo = 0;			// 2004.08.04 次回次のファイルから書き出すためCSV保存用連番初期化
							}else{
								if(pItemR->lHead + 1 >= pItem->lDispCnt){	// CFを抜いている間にリングした
									pItemR->nCsvErrCnt=1;				// CSV未書き込み回数をリセット
								} else {
									pItemR->nCsvErrCnt++;				// CSV未書き込み回数ｲﾝｸﾘﾒﾝﾄ
								}
							} 
							PNLSetCB(pprgGlobal, lAddr + PANEL_SYSCB_SAVE_DLOGSTATE, 0, 0);
						}
					}
				}
			}
			/// ﾀｲﾐﾝｸﾞ入力ｱﾄﾞﾚｽがOFFの場合は、ﾛｷﾞﾝｸﾞ処理を行わない
			if( !pItemR->nLastTiming ) {

// 2004-06-16	6195修正	ログしなくても上下限値はモニタしたい
				for(j=0;j<pItem->nNum;j++){
					IPSSSetNumrData(pHandle,&pItem->data[j].addressMax,&pItemR->numrMax[j], 0);
					IPSSSetNumrData(pHandle,&pItem->data[j].addressMin,&pItemR->numrMin[j], 0);
					// todo 4. APT05-080対応 BCD/BIN対応がされていないため追加
					if(pItem->data[j].nIndirectMax == 1)
						TrendDataConversion(pItem->data[j].nDataFormat,(NUM_NUM*)&pItemR->numrMax[j]);
					if(pItem->data[j].nIndirectMin == 1)
						TrendDataConversion(pItem->data[j].nDataFormat,(NUM_NUM*)&pItemR->numrMin[j]);
				}

				continue;							// 次のｸﾞﾙｰﾌﾟへ
			}
		}
		bLog = FALSE;
		if(pItem->nType == 0){		/* 定周期 */
			if(pItemR->lHead < 0 && !pData->bSpuFlag){
				bLog = TRUE;
			} else {
				/// todo 3. [NSV620] ｻﾝﾌﾟﾘﾝｸﾞ周期間接指定の場合 周期を取得する
				if( pItem->nIndirectInterval ) {
					IPSSSetNumrData(pHandle,&pItem->addressTrigger,&pItemR->numrTrigger, 0);
#ifdef _LINUX
					WORD wInterval=0;
					if( IPSSIsNumrData(&pItemR->numrTrigger, &wInterval) ) {
						if(pItem->nClear && pItemR->wInterval!=wInterval) {		// ｸﾘｱｵﾌﾟｼｮﾝあり時変化があればﾛｸﾞｸﾘｱ
							TrendDataAccess(pHandle,1,i);
							pItemR->wInterval=wInterval;
						}
						if( wInterval && IPSSCnvIndirectBcdBin( pHandle, TYPE_DATALOGCUR, CNVTYPE_BCD2BIN/*CNVTYPE_BIN2BCD*/, &wInterval ) ) {
							if( wInterval <= MAX_INDIRECT_INTERVAL ) { 
								ftLast.time=((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[pItemR->lHead];	//[NSV3 Porting]
//printf("Time Now[%d.%d]:Last[%d.%d]\n",fTime->time,fTime->tick,ftLast.time,ftLast.tick);
								/// 10倍せずに渡すため、ﾊﾞｰｼﾞｮﾝなしにしておく
								if(CheckFtime(fTime,&ftLast,(long)wInterval,0,FALSE ) > 0) {
									bLog = TRUE;
								}
							}
						}
					}
#else	// _OS9000
					long lIntervalOld=0,lInterval=0;
					IPSSIsNumrData(&pItemR->numrTrigger, &lIntervalOld);
					if( IPSSIsNumrData(&pItemR->numrTrigger, &lInterval) ) {
						if(pItem->nClear && lIntervalOld!=lInterval) {		// ｸﾘｱｵﾌﾟｼｮﾝあり時変化があればﾛｸﾞｸﾘｱ
							TrendDataAccess(pHandle,1,i);
						}
						if( lInterval && IPSSCnvIndirectBcdBin( pHandle, TYPE_DATALOGCUR, CNVTYPE_BCD2BIN/*CNVTYPE_BIN2BCD*/, &lInterval ) ) {
							if( lInterval <= MAX_INDIRECT_INTERVAL ) { 
#ifdef FILETIME_VERSION
								ftLast = &((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[pItemR->lHead];	//[NSV3 Porting]
								if(CheckFtime(fTime,ftLast,lInterval) > 0)
									bLog = TRUE;
#else
								tmTime.time=*fTime;
								tmTime.tick=0;
								tmLast.time=((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[pItemR->lHead];	//[NSV3 Porting]
								tmLast.tick=0;
								/// 10倍せずに渡すため、ﾊﾞｰｼﾞｮﾝなしにしておく
								if(CheckFtime(&tmTime,&tmLast,lInterval,0,FALSE) > 0) {
									bLog = TRUE;
								}
							}
						}
					}
#endif // FILETIME_VERSION
#endif // _OS9000
				} else {
#ifdef FILETIME_VERSION
					ftLast = &((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[pItemR->lHead];	//[NSV3 Porting]
					if(CheckFtime(fTime,ftLast,pItem->lInterval) > 0)
						bLog = TRUE;
#else
					// todo 1. NSV6対応
					if( !pData->bSpuFlag ) {
						ftLast.time=((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[pItemR->lHead];	//[NSV3 Porting]
						if(((pItem->lInterval%10)) && ((pItemR->offsetwTick)) ) {		// 0.5秒周期時Tick保存
							ftLast.tick=((WORD *)GETPTR_ADDR(pItemR,offsetwTick))[pItemR->lHead];	//[NSV3 Porting]
						}
					} else {
						ftLast.time = ftSpuLast.time;
						ftLast.tick = ftSpuLast.tick;
					}
	//printf("Time Now[%d.%d]:Last[%d.%d]\n",fTime->time,fTime->tick,ftLast.time,ftLast.tick);
					if(CheckFtime(fTime,&ftLast,pItem->lInterval,pData->head.wVersion,pData->bSpuFlag ) > 0) {
//printf("Time Now[%ld.%ld]:Last[%ld.%ld]\n",fTime->time,fTime->tick,ftLast.time,ftLast.tick);
						bLog = TRUE;
						if( pData->bSpuFlag ) {
							ftSpuLast.time=fTime->time;
							ftSpuLast.tick=fTime->tick;
						}
					}
#endif
				}
			}
		} else {					/* ｲﾍﾞﾝﾄ毎 */
			// 2004.04.22 [NSV6]通信別ﾀｽｸ化した影響によりこの関数で変化したかがとれない
			IPSSSetNumrData(pHandle,&pItem->addressTrigger,&pItemR->numrTrigger, 0);
#ifdef _LINUX
			if( IPSSIsNumrData(&pItemR->numrTrigger, &wVal) != 0 ) {/* get current data */
				wVal &=1;
				if(wVal && (wVal != pItemR->nLastEvent)){
					bLog = TRUE;
				}
				pItemR->nLastEvent = (wVal)? 1:0;
			}
#else
			if(	IPSSIsNumrData(&pItemR->numrTrigger, &ulVal) != 0 ) {	/* get current data */
				ulVal &= 1;
				if(ulVal && (ulVal != pItemR->nLastEvent)){
					bLog = TRUE;
				}
				pItemR->nLastEvent = (ulVal)? 1:0;
			}
#endif
		}
		if(!bLog){
			if(pItemR->nPartsAck){
				pItemR->nPartsAck = 0;
				pItemR->nChanged = 0;
			}
			continue;
		}

		/// [NSV626B] SPU対応
		if( pData->bSpuFlag ) {
			bInvalid = FALSE;		/// SPU対応時後で一括でデータを取得する
		} else {
			// local addressで正しくCMからデータを読み取っているかを調べる 00/6/24
			bInvalid = FALSE;
			for(j=0;j<pItem->nNum;j++){
				if(IPSSIsLocalDevice(pHandle,&pItem->data[j].addressLog)){
					pItemR->numrLog[j].nValid = 0;
					IPSSSetNumrData(pHandle,&pItem->data[j].addressLog,&pItemR->numrLog[j], 0);
					if(pItemR->numrLog[j].nValid == 0){
						// invalid data
						bInvalid = TRUE;
//printf("invalid data [%d]\n",j);
						break;
					}
				}
			}
		}
	
		/// 値が無効な場合、次のグループへ
		if(bInvalid) { continue; }
	
		////////////////////////////////////////////////////////////////////////////////////////////////
		/// todo 2.NSV6:点数に達したら保存するｵﾌﾟｼｮﾝ追加[定期保存処理]
		if( pItem->nLogMarkClear ) {
//printf("Group[%d]nCsvLock=%d,lHead=%d,lCsvHead=%d,lDispCnt=%d, nCsvNoWrite=%d,nCsvErrCnt=%d\n",i,pItemR->nCsvLock,pItemR->lHead,pItemR->lCsvHead,pItem->lDispCnt,pItemR->nCsvNoWrite,pItemR->nCsvErrCnt);
			if( !pItemR->nCsvLock ) {				// NSV6:CSV出力禁止

				// 2004-06-02	CFを抜いた状態でリングしたとき対応
				// 未書き込み状態でリングした場合は残りを書こうとする
				if(pItemR->lCsvHead != 0 && pItemR->nCsvRinged == 1){

					if(pItemR->nForceCsvWrite != 2){
						pItemR->nForceCsvWrite = 1;
					}
					pItemR->nCsvOut=CSV_WRITE_REQ;	// 保存要求ｾｯﾄ
					
				}else{
					pItemR->nForceCsvWrite = 0;

					// 2004-06-03	1回に書くアドレス数を1000近くにするために、1000をアドレス数で割った数を越えたら保存する
					lSaveCount=CSV_PERIODICAL_SAVE_LCOUNT;	// 秒周期は、3000点単位
					if(((pItem->lInterval%10)||pData->bSpuFlag) && ((pItemR->offsetwTick)) ) {  //[NSV3 Porting] changes related to DataLog
						lSaveCount=CSV_PERIODICAL_SAVE_COUNT;// 0.5秒周期は、1000点単位
					}
					if( pItemR->nCsvErrCnt ) {				// CSV未書き込みﾌﾗｸﾞON？
						lSaveCount*=(pItemR->nCsvErrCnt+1);	// 前回CSV出力失敗しているので失敗回数分考慮
					}
					if( (pItemR->lHead-pItemR->lCsvHead+1) >= (lSaveCount/pItem->nNum) ||
						(pItemR->lHead+1 >= pItem->lDispCnt) ){
						if( nType == 0 ) {					// 常時(ﾀｽｸ側で処理)
							/// 本体で$Lからﾛｸﾞﾃﾞｰﾀを読出してCSV出力処理を行う
							/// 出力中は、$Lへの更新は行わない
							/// 表示中は、本体で監視しているのでここで保存処理を行う
							if( !pItemR->nCsvOut || pItemR->nCsvOut==CSV_COMPLETE ) {
//printf("CSV 出力要求！！！lSaveCount=%d\n",lSaveCount);
								pItemR->nCsvOut=CSV_WRITE_REQ;	// 保存要求ｾｯﾄ
							}
						} else {							// 表示中(ﾗﾝ側で処理)
							/// 表示中は、本体で監視しているのでここで保存処理を行う
							ret=TrendDataAccess(pHandle,0x84,i);	// 保存
							if( !ret ) {
								pItemR->nCsvErrCnt=0;					// CSV未書き込み回数をリセット
							}else{
								if(pItemR->lHead + 1 >= pItem->lDispCnt){	// CFを抜いている間にリングした
									pItemR->nCsvErrCnt=1;				// CSV未書き込み回数をリセット
								} else {
									pItemR->nCsvErrCnt++;				// CSV未書き込み回数ｲﾝｸﾘﾒﾝﾄ
								}
							} 
//printf("TrendDataAccess ret=%d,pItemR->lHead + 1[%d] pItem->lDispCnt[%d] nCsvErrCnt=%d\n",ret,(pItemR->lHead+1),pItem->lDispCnt,pItemR->nCsvErrCnt);
							PNLSetCB(pprgGlobal, lAddr + PANEL_SYSCB_SAVE_DLOGSTATE, 0, 0);
						}
					}		// 2004-06-02	
				}
			}
		}

		/// todo 2. ﾘﾝｸﾞしないｵﾌﾟｼｮﾝ設定時ﾘﾝｸﾞしたﾃﾞｰﾀは、ﾛｷﾞﾝｸﾞしない
		if( pItem->nNoRing ) {
			if( pItemR->lHead+1 >= pItem->lDispCnt ){
				pItemR->nCsvLock=1;					// NSV6:CSV出力禁止
				continue;
			}
		}

		/// todo 1. NSV6:ｱｸｾｽ中にする
		pItemR->nAccess = 1;						// ｱｸｾｽ中なので参照してはいけない(ﾀｽｸで処理中)

		////////////////////////////////////////////////////////////////////////////////////////////////
		/// データロギング
		/// [NSV626B] SPU対応
		if( pData->bSpuFlag ) {
			/// SPUから一括読出したデータをログデータに格納する「現在未使用」
			if(	pItem->nNoRing && pItemR->nRinged ) {
				pItemR->nCsvLock=1;					// NSV6:CSV出力禁止
				continue;
			} else {
				TrendSPUBatchReading( pHandle, pData, pItem, pItemR );
				pItemR->nChanged = 1;
			}
		} else {

			pItemR->lHead++;
			if(pItemR->lHead >= pItem->lDispCnt){
				pItemR->lHead = 0;
				pItemR->nRinged = 1;
//printf("TrendCheck Ring !!! lHead=%d,lCsvHead=%d,fStartTime[%d]\n",pItemR->lHead,pItemR->lCsvHead,pItemR->fTime[pItemR->lHead]);
			}
			
			lHead = pItemR->lHead;
#ifdef FILETIME_VERSION
			memcpy(&((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[lHead],fTime,sizeof(FILETIME));	//[NSV3 Porting]
#else
//==============================================================================================================
// NSV3 Porting : Changes for 0.5 second datalog tick value and timing.
//==============================================================================================================
#ifdef _LINUX	
	
	// todo 1. NSV6対応
			((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[lHead]=fTime->time;	//[NSV3 Porting]
			if((pItem->lInterval%10) && ((pItemR->offsetwTick)) ) {		// 0.5�b������Tick�ۑ�	//[NSV3 Porting] changes related to DataLog
				if( (fTime->tick)<500 ) {fTime->tick=0;}
				
				else {fTime->tick=500;}
				((WORD *)GETPTR_ADDR(pItemR,offsetwTick))[lHead]=(WORD)(fTime->tick);	//[NSV3 Porting]
			}


#else
		((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[lHead]=fTime->time;	//[NSV3 Porting]
			if((pItem->lInterval%10) && ((pItemR->offsetwTick)) ) {		// 0.5秒周期時Tick保存
				if( (fTime->tick&0x0000ffff)<500 ) {fTime->tick=0;}
				else 								{fTime->tick=500;}
				((WORD *)GETPTR_ADDR(pItemR,offsetwTick))[lHead]=(WORD)(fTime->tick&0x0000ffff);	//[NSV3 Porting]
			}	

#endif
#endif
			
			for(j=0;j<pItem->nNum;j++){
				IPSSSetNumrData(pHandle,&pItem->data[j].addressLog,&pItemR->numrLog[j], 0);
				IPSSSetNumrData(pHandle,&pItem->data[j].addressMax,&pItemR->numrMax[j], 0);
				IPSSSetNumrData(pHandle,&pItem->data[j].addressMin,&pItemR->numrMin[j], 0);
				memcpy(&((NUM_NUM *)GETPTR_ADDR(pItemR,offsetNumrLogData))[pItem->nNum*lHead+j],&pItemR->numrLog[j],sizeof(NUM_NUM));	//[NSV3 Porting]
				TrendDataConversion(pItem->data[j].nDataFormat,&((NUM_NUM *)GETPTR_ADDR(pItemR,offsetNumrLogData))[pItem->nNum*lHead+j]);	//[NSV3 Porting]
				//実数の場合でもlong型と認識してしまうため､型を一致させる ariyoshi
				if(pItem->data[j].nIndirectMax == 1)
					TrendDataConversion(pItem->data[j].nDataFormat,(NUM_NUM*)&pItemR->numrMax[j]);
				if(pItem->data[j].nIndirectMin == 1)
					TrendDataConversion(pItem->data[j].nDataFormat,(NUM_NUM*)&pItemR->numrMin[j]);
			}
			pItemR->nChanged = 1;
#ifdef _LINUX	// save log data
			TrendMemorySave(pHandle,i,lHead,1,pData);
#endif
		}
		
		/// todo 1. NSV6:非ｱｸｾｽ中にする
		pItemR->nAccess = 0;						// 参照してもよい
	}	// データログ設定グループ分監視する

}
			
/**
 * データログの監視状態を変更する関数です。\n
 * ランとデータログタスクとの共有メモリのステータスを変更する（ラン側専用）
 * @param	PPANEL_RUN_GLOBAL	 pprgGlobal		I:ランGLOBAL構造体のポインタ
 * @param	int 				nStatus         I:変更するステータス
 * @return	short	0 - 正常に更新ができた。
 *				   -1 - 更新できなかった
 * @see PNLEndDatalog() \n
 * @note  2008.08.06 [NSV802]ｼｽﾃﾑﾒﾆｭｰ表示中ﾛｷﾞﾝｸﾞ停止
*/
static int UpdateInActiveStatus(PPANEL_RUN_GLOBAL pprgGlobal,short nStatus )
{
	PPANEL_SHARE_DATA pShareData = NULL;
	int	i;

	pShareData = ( PPANEL_SHARE_DATA )pprgGlobal->getShareData();
	if(!pShareData) {
		return (-1);
	}

//printf("UpdateInActiveStatus nStatus[%d],pShareData->nInActive [%d]\n",nStatus,pShareData->nInActive );
	/// ステータスが同じなら何もしない
	if( pShareData->nInActive == nStatus ) {
		return 0;
	}
	
	/// データログタスク側がロギング処理中の場合、少し待つ。
	/// 自分で停止した場合は、データロギングタスク側何もしていないのでそのまま変更
	switch(pShareData->nInActive){
	case DLOG_ACTIVE_MONITOR:						// モニタ監視 2:ﾓﾆﾀ中(無処理)
//	case DLOG_ACTIVE_ACCESS:						// モニタ監視 4:ﾃﾞｰﾀ参照中(本体ﾗﾝ操作中)本体で操作中なのでこのケースない
	case DLOG_ACTIVE_STOP_MON:						// モニタ監視 8:システムメニュー表示中 todo 3. [NSV802]ﾌﾟﾛﾄ版
		break;
	case DLOG_ACTIVE_PROC		:					// モニタ監視 3:ﾃﾞｰﾀ更新中（タスク側でロギング中）
//printf("-");
		for(i=0;i<100;i++) {
			Sleep(5);
			/// モニタ状態になれば、ランから状態変更可能とする
			if( pShareData->nInActive == DLOG_ACTIVE_MONITOR ) { break; }
		}
		if( i>100 ) {		// 500msecたっても反応ない場合は、ﾀｽｸに異常が発生している
//printf("UpdateInActiveStatus 500msec over error nInActive[%d],nStatus[%d]\n",pShareData->nInActive,nStatus);
			return (-1);
		}
		break;
	case DLOG_ACTIVE_END		:					// ﾃﾞｰﾀﾛｸﾞﾀｽｸ状態 0:停止/終了要求(ﾓﾆﾀ登録できなかったので異常終了)
	case DLOG_ACTIVE_INIT		:					// ﾃﾞｰﾀﾛｸﾞﾀｽｸ状態 1:初期化中(起動中：$TR0が０にならない間)
	case DLOG_ACTIVE_DELETE_MON	:					// ﾃﾞｰﾀﾛｸﾞﾀｽｸ状態 5:モニタ一時停止中(モニタ登録削除)
	case DLOG_ACTIVE_REENT_MON	:					// ﾃﾞｰﾀﾛｸﾞﾀｽｸ状態 6:モニタ一時停止解除(モニタ再登録)
//	case DLOG_ACTIVE_WAIT_RUN	:					// ﾃﾞｰﾀﾛｸﾞﾀｽｸ状態 7:RUNの初期化待ち/本体で操作中なのでこのケースない
	default :										// 
		return 0;									// データログタスク側で処理中なので、状態変更しない
	}
	pShareData->nInActive = nStatus;		// 全体に対してﾗﾝでｱｸｾｽ中にする

//printf("->[%d]\n",nStatus);
	return 0;
}
	
// MODULE   : TrendDataAccess
// ABSTRACT : Trendデータやフラグを変更する
// FUNCTION : nType 0:nParaのｸﾞﾙｰﾌﾟのTrend登録フラグをON
//                  1:nParaのｸﾞﾙｰﾌﾟのTrendデータをクリア
//					2:nParaのｸﾞﾙｰﾌﾟのTrendを停止
//					3:nParaのｸﾞﾙｰﾌﾟのTrendを再開
//					4:nParaのｸﾞﾙｰﾌﾟのTrendをSave
//					5:nParaのｸﾞﾙｰﾌﾟのTrendﾀｲﾐﾝｸﾞ入力開始(NSV6)
//					6:nParaのｸﾞﾙｰﾌﾟのTrendﾀｲﾐﾝｸﾞ入力停止(NSV6)
//					7:nParaのｸﾞﾙｰﾌﾟのTrendﾀｲﾐﾝｸﾞ入力ｱﾄﾞﾚｽON(NSV6)
//					8:nParaのｸﾞﾙｰﾌﾟのTrendﾀｲﾐﾝｸﾞ入力ｱﾄﾞﾚｽOFF(NSV6)
//					9:ﾃﾞｰﾀﾛｷﾞﾝｸﾞを停止させる[NSV802]nPara=0とする
//				　 10:ﾃﾞｰﾀﾛｷﾞﾝｸﾞを開始させる[NSV802]nPara=0とする
//				  x84:nParaのｸﾞﾙｰﾌﾟのTrendを定期的にSave(NSV6)
// NOTE     : 
// RETURN   : 0:OK <>0:NG
//	          
// CREATE   : 99-10-07    K.Konomi
// UPDATE   : none
/**
 * @todo 1. 2004.02.03 NSV6: 周期0.5秒単位考慮(停止時Tick時間を保存する)
 *                     ﾀｽｸとの排他制御処理追加
 * @todo 2. 2004.02.18 NSV6: ﾀｲﾐﾝｸﾞ入力制御追加(IPSSSetMemDataで通知する)
 * @todo 3. 2004.03.03 NSV6:ﾘﾝｸﾞしないｵﾌﾟｼｮﾝ対応
 * @todo 4. 2008.08.06 [NSV802]システムメニュー画面表示中ロギングさせない機能追加。
 * @todo 5. 2009.03.03 [APT08-079]定期保存不具合修正[再修正]
 * @todo 6. 2009.03.03 [APT08-089]OFFSET形式での定期保存不具合修正
 *  @note    2006.05.26 [NSV660]NSV6.260Eで実装したＳＰＵ対応を隠しとして実装しておく。
 */
DllExport int TrendDataAccess(void *pHandle,short nType,short nPara)
{
	PPANEL_SHARE_DATA pShareData = NULL;
	PPANEL_RUN_GLOBAL pprgGlobal = NULL;
	PPANEL_DLOG_RUN pData = (PPANEL_DLOG_RUN)IPSSGetTrendData(pHandle);
	PPANEL_DLOG_ITEM pItem;	
	PPANEL_DLOG_ITEM_RUN pItemR;	
	int	rc=0;
	int	i;
	
	if(pData==NULL) return -1;		// no Trend
	if(((char *)pData+pData->offSetItem)==NULL) return -1;		// no Trend	//[NSV3 Porting]
	if(((char *)pData+pData->offSetItemR)==NULL) return -1;		// no Trend	//[NSV3 Porting]

	/* ｸﾞﾙｰﾌﾟ設定数以上のｸﾞﾙｰﾌﾟ番号の場合は処理しない */
	if( nPara >= pData->head.lItemNum ){
		return -1;
	}

	pprgGlobal = ( ( PPANEL_USER_DLL )pHandle )->getprgGlobal();
	pShareData = ( PPANEL_SHARE_DATA )pprgGlobal->getShareData();

	////////////////////////////////////////////////////////////////////////////////////////////////
	///todo 1. NSV6対応:ﾀｽｸが処理中のときは、待つ
	if(nType == 4 && nPara < 0 ){					// 一括で処理している場合、すべて対象
		if( pShareData->nInActive == DLOG_ACTIVE_PROC ) {
			for(i=0;i<100;i++) {
				Sleep(5);
				if( pShareData->nInActive != DLOG_ACTIVE_PROC ) { break; }
			}
			if( i>100 ) {		// 500msecたっても反応ない場合は、ﾀｽｸに異常が発生している
				return (-2);
			}
		}
		pShareData->nInActive = DLOG_ACTIVE_ACCESS;		// 全体に対してﾗﾝでｱｸｾｽ中にする
	////////////////////////////////////////////////////////////////////////////////////////////////
	} else if ( nType == 9 ) {
		/// todo 4. [NSV802] ﾛｷﾞﾝｸﾞを停止させる
		return UpdateInActiveStatus(pprgGlobal,DLOG_ACTIVE_STOP_MON );
	////////////////////////////////////////////////////////////////////////////////////////////////
	} else if ( nType == 10 ) {
		/// todo 4. [NSV802] ﾛｷﾞﾝｸﾞを再開させる
		return UpdateInActiveStatus(pprgGlobal,DLOG_ACTIVE_MONITOR );
	////////////////////////////////////////////////////////////////////////////////////////////////
	} else {
		if(nPara < pData->head.lItemNum)  {			// ｸﾞﾙｰﾌﾟ指定されているのでそのｸﾞﾙｰﾌﾟのみ対象
			//pItemR = &pData->pItemR[nPara];
			pItemR = (PPANEL_DLOG_ITEM_RUN)GETPTR_ADDR(pData,offSetItemR)+nPara;//[NSV3 Porting]
			if( pItemR->nAccess ) {
				for(i=0;i<100;i++) {
					Sleep(5);
					if( !pItemR->nAccess ) { break; }
				}
				if( i>100 ) {		// 500msecたっても反応ない場合は、ﾀｽｸで保存処理実施している
					return (-2);
				}
			}
			pItemR->nAccess =1;						// ｸﾞﾙｰﾌﾟに対してﾗﾝでｱｸｾｽ中にする
		}
	}

	////////////////////////////////////////////////////////////////////////////////////////////////
	if(nType == 0){		// trend start flag ON
		if(nPara >= pData->head.lItemNum)  {goto EXIT_PROC; }
		//pItem = &pData->pItem[nPara];
		//pItemR = &pData->pItemR[nPara];
		pItem = (PPANEL_DLOG_ITEM)GETPTR_ADDR(pData,offSetItem)+nPara ;//[NSV3 Porting]
		pItemR = (PPANEL_DLOG_ITEM_RUN)GETPTR_ADDR(pData,offSetItemR)+nPara;//[NSV3 Porting]
		if(pItem->nSave > 0){
			pItemR->nEntry = 1;
			pItemR->nFirst = 1;
		}
	}
	////////////////////////////////////////////////////////////////////////////////////////////////
	else if(nType == 1){		// trend data clear
		if((nPara >= pData->head.lItemNum) || (nPara<0))  {goto EXIT_PROC; }
		//pItemR = &pData->pItemR[nPara];
		pItemR = (PPANEL_DLOG_ITEM_RUN)GETPTR_ADDR(pData,offSetItemR)+nPara;//[NSV3 Porting]
		pItemR->lHead = -1;
		pItemR->nRinged = 0;
		pItemR->nChanged = 1;
		pItemR->nCsvLock=0;				// NSV6:CSV出力禁止
		pItemR->nCsvNo=-1;				// NSV6:CSV定期保存連番初期化
		pItemR->lCsvHead=0;				// NSV6:CSV定期保存開始位置初期化
		pItemR->nCsvAdd=0;				// NSV6:CSV定期保存追加ﾌﾗｸﾞ初期化
		pItemR->nCsvOut=0;				// [NSV820]CSV出力要求リセット（クリア漏れていたので追加）
		
		pData->lSpuHead = 0;			// NSV626B:SPUﾛｸﾞ格納位置

// 2004-06-02	CFを抜いた状態でリングしたとき対応
		pItemR->nForceCsvWrite = 0;
		pItemR->nCsvNoWrite = 0;
		pItemR->nCsvRinged = 0;
		pItemR->nCsvErrCnt = 0;

#ifdef _LINUX	// save log data
		TrendMemorySave(pHandle,nPara,-1,1,pData);
#endif
	}
	////////////////////////////////////////////////////////////////////////////////////////////////
	else if(nType == 2){		// trend stop
		if(nPara >= pData->head.lItemNum)  {goto EXIT_PROC; }
		//pItem = &pData->pItem[nPara];
		//pItemR = &pData->pItemR[nPara];
		pItem = (PPANEL_DLOG_ITEM)GETPTR_ADDR(pData,offSetItem)+nPara ;//[NSV3 Porting]
		pItemR = (PPANEL_DLOG_ITEM_RUN)GETPTR_ADDR(pData,offSetItemR)+nPara;//[NSV3 Porting]
		pItemR->nStop = 1;
		/// todo3. NSV6:ﾘﾝｸﾞしない場合は、ﾛｸﾞできない
		if( pItem->nNoRing ) {
			if(pItemR->lHead+1 >= pItem->lDispCnt){
				goto END_PROC;
			}
		}
		/// SPUの場合、開始停止時刻は入れられない。SPUから時刻を取得できるようになってから考える必要がある。
		if( pData->bSpuFlag ) {
			pItemR->nChanged = 1;
			/// 2006.03.15 todo SPU接続ならSPUのｻﾝﾌﾟﾘﾝｸﾞを停止させる
			TrendSpuControl( pHandle, (PPANEL_DLOG_ITEM)GETPTR_ADDR(pData,offSetItem)+0, 2 );//LINUX_PORTIN
			goto END_PROC;
		}
		/// stop mark を挿入
		pItemR->lHead++;
		if(pItemR->lHead >= pItem->lDispCnt){
			pItemR->lHead = 0;
			pItemR->nRinged = 1;
		}
		long lHead = pItemR->lHead;
#ifdef FILETIME_VERSION
		SYSTEMTIME stNow;
		FILETIME fTime;
		GetSystemTime(&stNow);
		SystemTimeToFileTime(&stNow, &ftNow);
		memcpy(&((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[lHead],&fTime,sizeof(FILETIME));	//[NSV3 Porting]
#else
		/// todo 1. NSV6:Tick対応
		time_t 	fTime;
		u_int32	tTick;
		(void)_os_getime( &fTime, &tTick );
		((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[lHead]=fTime;	//[NSV3 Porting]
		if(((pItem->lInterval%10)||pData->bSpuFlag) && ((pItemR->offsetwTick))  ) {		// 0.5秒周期時Tick保存
			if( !pData->bSpuFlag ) {
				if( (tTick&0x0000ffff)<500 ) {tTick=0;}
				else 						{tTick=500;}
			}
			((WORD *)GETPTR_ADDR(pItemR,offsetwTick))[lHead]=(WORD)(tTick&0x0000ffff);	//[NSV3 Porting]
		}
#endif
		int j;
		for(j=0;j<pItem->nNum;j++){
			((NUM_NUM *)GETPTR_ADDR(pItemR,offsetNumrLogData))[pItem->nNum*lHead+j].nType = DLOG_STOP_MARK;	//[NSV3 Porting]
			((NUM_NUM *)GETPTR_ADDR(pItemR,offsetNumrLogData))[pItem->nNum*lHead+j].nValid = 1;	//[NSV3 Porting]
		}
		pItemR->nChanged = 1;
#ifdef _LINUX	// save log data
		TrendMemorySave(pHandle,nPara,lHead,1,pData);
#endif
		// [NSV6.1]STOP時、定期保存の場合以下処理するようにする(2004.07.22)
		if( pItem->nLogMarkClear ) {		// 定期保存
			PPANEL_USER_DLL pudData = (PPANEL_USER_DLL)pHandle;	// 部品情報ポインタ
			PPANEL_RUN_GLOBAL pprgGlobal = pudData->getprgGlobal();	// ラングローバル構造体	
			long lAddr=PANEL_SYSMEM_OM_OFFSET;					// システムメモリアクセス用OFFSET
			pItemR->nForceCsvWrite = 0;
			PNLSetCB(pprgGlobal, lAddr + PANEL_SYSCB_SAVE_DLOGSTATE, 1, 0);
			/// 表示中は、本体で監視しているのでここで保存処理を行う
			int ret=TrendDataAccess(pHandle,0x84,nPara);	// 保存
			if( !ret ) {
				pItemR->nCsvErrCnt=0;			// CSV未書き込み回数をリセット
				pItemR->nCsvAdd = 0;			// [NSV6.1]次回次のファイルから書き出すため、追加フラグOFF				}
				pItemR->nCsvNo = 0;				// 2004.08.04 次回次のファイルから書き出すためCSV保存用連番初期化
			} else {
				if(pItemR->lHead + 1 >= pItem->lDispCnt){	// CFを抜いている間にリングした
					pItemR->nCsvErrCnt=1;		// CSV未書き込み回数をリセット
				} else {
					pItemR->nCsvErrCnt++;		// CSV未書き込み回数ｲﾝｸﾘﾒﾝﾄ
				}
			} 
			PNLSetCB(pprgGlobal, lAddr + PANEL_SYSCB_SAVE_DLOGSTATE, 0, 0);
			TrendMemorySave(pHandle,nPara,lHead,5,pData);
		}
	}
	////////////////////////////////////////////////////////////////////////////////////////////////
	else if(nType == 3){		// trend start
		if(nPara >= pData->head.lItemNum) {goto EXIT_PROC; }
	//	pItemR = &pData->pItemR[nPara];
		pItemR = (PPANEL_DLOG_ITEM_RUN)GETPTR_ADDR(pData,offSetItemR)+nPara; //[NSV3 Porting]
		pItemR->nStop = 0;
		pItemR->nChanged = 1;
		/// 2006.03.15 todo SPU接続ならSPUのｻﾝﾌﾟﾘﾝｸﾞを開始させる
		if( pData->bSpuFlag ) {
			TrendSpuControl( pHandle,(PPANEL_DLOG_ITEM)GETPTR_ADDR(pData,offSetItem)+0, 1 );	//[NSV3 Porting]
		}
	}
	////////////////////////////////////////////////////////////////////////////////////////////////
	else if(nType == 4 || nType == 0x84 ){		// trend save
		/// todo 1. CSV保存時ｲﾝﾀﾛｰｯｸかけない
		if(nType == 4 && nPara < 0 ){			// 一括で処理している場合、すべて対象
			pShareData->nInActive = DLOG_ACTIVE_MONITOR;
		} else {
			pItemR->nAccess =0;
		}
		if( nType == 4 ) {
			rc = TrendSave(pHandle,nPara,0);	// 一括保存
		} else {
			rc = TrendSave(pHandle,nPara,1);	// 定期的保存（同じCSVﾌｧｲﾙに追加する）
		}
	}
	////////////////////////////////////////////////////////////////////////////////////////////////
	/// todo 2. NSV6:ﾀｲﾐﾝｸﾞ入力処理追加
	else if((nType == 5) || (nType == 6)){			// ﾀｲﾐﾝｸﾞ入力開始/停止
		if((nPara >= pData->head.lItemNum) || (nPara<0))  {goto EXIT_PROC; }
		WORD wWrite=0;
		WORD wVal;
		//pItem = &pData->pItem[nPara];
		//pItemR = &pData->pItemR[nPara];
		pItem = (PPANEL_DLOG_ITEM)GETPTR_ADDR(pData,offSetItem)+nPara ;//[NSV3 Porting]
		pItemR = (PPANEL_DLOG_ITEM_RUN)GETPTR_ADDR(pData,offSetItemR)+nPara;//[NSV3 Porting]
		if(nType == 5 && !pItemR->nLastTiming ){
			/// ｽﾃｰﾀｽｱｲｺﾝによる制御時に処理される(INC3)
			pItemR->nLastTiming = 1;				// ﾀｲﾐﾝｸﾞ入力開始ﾌﾗｸﾞON
			if(IPSSIsLocalDevice(pHandle,&pItem->addressTiming)){
#ifdef _LINUX
				if(pItem->nSave > 0){
					IPSSSetNumrData(pHandle,&pItem->addressTiming,&pItemR->numrTiming, 0);
				}
#else
				IPSSSetNumrData(pHandle,&pItem->addressTiming,&pItemR->numrTiming, 0);
#endif
				IPSSIsNumrData(&pItemR->numrTiming, &wVal);	/* get current data */
				if(wVal == 0){
					wWrite = 1;							// ﾀｲﾐﾝｸﾞｱﾄﾞﾚｽがOFFならONにする
					/// 2006.03.15 todo SPU接続ならSPUのｻﾝﾌﾟﾘﾝｸﾞを開始させる
					if( pData->bSpuFlag ) {
						TrendSpuControl( pHandle, (PPANEL_DLOG_ITEM)GETPTR_ADDR(pData,offSetItem)+0, 1 );//[NSV3 Porting]
					}
					/// ﾗﾝでのｽﾃｰﾀｽｾｯﾄ時のみ有効（ﾀｽｸ側はﾀﾞﾐｰで実装）
					/* [NSV6606] リトライ中に同期読み書きを行うと、ロック状態になる件対策 2006.11.25  */
					PNLStopMonitorControl( pHandle, ( MONITOR_MASK | SBSW_MASK ) );

					IPSSSetMemData( pHandle, &pItem->addressTiming, &wWrite, 1, 0, CHECK_BOOL, false  );

					/* [NSV6606] リトライ中に同期読み書きを行うと、ロック状態になる件対策 2006.11.25  */
					PNLStartMonitorControl( pHandle, ( MONITOR_MASK | SBSW_MASK ) );
				}
			}
		}else if ( nType == 6 && pItemR->nLastTiming ){
			/// ｽﾃｰﾀｽｱｲｺﾝによる制御時に処理される(INC3)
			pItemR->nLastTiming = 0;				// ﾀｲﾐﾝｸﾞ入力開始ﾌﾗｸﾞOFF
			if(IPSSIsLocalDevice(pHandle,&pItem->addressTiming)){
#ifdef _LINUX
				if(pItem->nSave > 0){
					IPSSSetNumrData(pHandle,&pItem->addressTiming,&pItemR->numrTiming, 0);
				}
#else
				IPSSSetNumrData(pHandle,&pItem->addressTiming,&pItemR->numrTiming, 0);
#endif
				IPSSIsNumrData(&pItemR->numrTiming, &wVal);	/* get current data */
				if(wVal == 1){
					wWrite = 0;							// ﾀｲﾐﾝｸﾞｱﾄﾞﾚｽがONならOFFにする
					/// ﾗﾝでのｽﾃｰﾀｽｾｯﾄ時のみ有効（ﾀｽｸ側はﾀﾞﾐｰで実装）
					/* [NSV6606] リトライ中に同期読み書きを行うと、ロック状態になる件対策 2006.11.25  */
					PNLStopMonitorControl( pHandle, ( MONITOR_MASK | SBSW_MASK ) );

					IPSSSetMemData( pHandle, &pItem->addressTiming, &wWrite, 1, 0, CHECK_BOOL, false );
					//IPSSSetMemData( pHandle, &pItem->addressTiming, &wWrite, 1, 0, CHECK_BOOL);
					/* [NSV6606] リトライ中に同期読み書きを行うと、ロック状態になる件対策 2006.11.25  */
					PNLStartMonitorControl( pHandle, ( MONITOR_MASK | SBSW_MASK ) );

					/// 2006.03.15 todo SPU接続ならSPUのｻﾝﾌﾟﾘﾝｸﾞを停止させる
					if( pData->bSpuFlag ) {
						TrendSpuControl( pHandle, (PPANEL_DLOG_ITEM)GETPTR_ADDR(pData,offSetItem)+0, 2 );	//[NSV3 Porting]
					}
				}
			}
		}
		/// todo3. NSV6:ﾘﾝｸﾞしない場合は、ﾛｸﾞできない
		if( pItem->nNoRing ) {
			if(pItemR->lHead+1 >= pItem->lDispCnt){
				goto END_PROC;
			}
		}

		/// SPUの場合、開始停止時刻は入れられない。SPUから時刻を取得できるようになってから考える必要がある。
		if( pData->bSpuFlag ) {
			pItemR->nChanged = 1;
			goto END_PROC;
		}
		/* START/END mark を挿入 */
		pItemR->lHead++;
//		printf("[%d]TrendDataAccess START/END lHead[%d],nRinged[%d]\n",__LINE__,pItemR->lHead,pItemR->nRinged);
		if(pItemR->lHead >= pItem->lDispCnt){
			pItemR->lHead = 0;
			pItemR->nRinged = 1;
			/// todo 5. [APT08-079] 定期保存中、STOPマークが入ることでリングしてしまう場合
			/// todo 6. [APT08-089] 定期保存中、OFFSET形式での079と同じ原因
			/// STOPマークが入る前に保存処理を実行させる！！！
			if( pItem->nLogMarkClear ) {		// 定期保存
				/// 本体で$Lからﾛｸﾞﾃﾞｰﾀを読出してCSV出力処理を行う
				/// 出力中は、$Lへの更新は行わない
				/// 表示中は、本体で監視しているのでここで保存処理を行う
				if( !pItemR->nCsvOut || pItemR->nCsvOut==CSV_COMPLETE ) {
					pItemR->nCsvOut=CSV_WRITE_REQ;	// 保存要求ｾｯﾄ
				}
			}
		}
		long lHead = pItemR->lHead;
#ifdef FILETIME_VERSION
		SYSTEMTIME stNow;
		FILETIME fTime;
		GetSystemTime(&stNow);
		SystemTimeToFileTime(&stNow, &ftNow);
		memcpy(&((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[lHead],&fTime,sizeof(FILETIME));	//[NSV3 Porting]
#else
		time_t 	fTime;
		u_int32	tTick;
		(void)_os_getime( &fTime, &tTick );
		((time_t *)GETPTR_ADDR(pItemR,offsetfTime))[lHead]=fTime;	//[NSV3 Porting]
		if(((pItem->lInterval%10)||pData->bSpuFlag) && ((pItemR->offsetwTick))  ) {		// 0.5秒周期時Tick保存
			if( !pData->bSpuFlag ) {
				if( (tTick&0x0000ffff)<500 ) {tTick=0;}
				else 						{tTick=500;}
			}
			((WORD *)GETPTR_ADDR(pItemR,offsetwTick))[lHead]=(WORD)(tTick&0x0000ffff);	//[NSV3 Porting]
		}
#endif
		int j;
		for(j=0;j<pItem->nNum;j++){
			if( pItemR->nLastTiming ) {				// ﾀｲﾐﾝｸﾞ入力開始ﾌﾗｸﾞON
				((NUM_NUM *)GETPTR_ADDR(pItemR,offsetNumrLogData))[pItem->nNum*lHead+j].nType = DLOG_START_MARK;	//[NSV3 Porting]
			} else {								// ﾀｲﾐﾝｸﾞ入力開始ﾌﾗｸﾞOFF
				((NUM_NUM *)GETPTR_ADDR(pItemR,offsetNumrLogData))[pItem->nNum*lHead+j].nType = DLOG_END_MARK;	//[NSV3 Porting]
			}
			((NUM_NUM *)GETPTR_ADDR(pItemR,offsetNumrLogData))[pItem->nNum*lHead+j].nValid = 1;	//[NSV3 Porting]
		}
		pItemR->nChanged = 1;
#ifdef _LINUX	// save log data
		TrendMemorySave(pHandle,nPara,lHead,1,pData);
#endif
	}

	////////////////////////////////////////////////////////////////////////////////////////////////
	// 2004-07-02	タイミング入力設定時のアイコン操作での動作がおかしい件修正
	// 7:タイミングアドレスをONする　8:OFFする
	else if((nType == 7) || (nType == 8)){
		if((nPara >= pData->head.lItemNum) || (nPara<0))  {goto EXIT_PROC; }
		WORD wWrite=0;
		WORD wVal;
		//pItem = &pData->pItem[nPara];
		//pItemR = &pData->pItemR[nPara];
		pItem = (PPANEL_DLOG_ITEM)GETPTR_ADDR(pData,offSetItem)+nPara ;//[NSV3 Porting]
		pItemR = (PPANEL_DLOG_ITEM_RUN)GETPTR_ADDR(pData,offSetItemR)+nPara;//[NSV3 Porting]
		if(nType == 7 && !pItemR->nLastTiming ){
			/// ｽﾃｰﾀｽｱｲｺﾝによる制御時に処理される(INC3)
			if(IPSSIsLocalDevice(pHandle,&pItem->addressTiming)){
#ifdef _LINUX
				if(pItem->nSave > 0){
					IPSSSetNumrData(pHandle,&pItem->addressTiming,&pItemR->numrTiming, 0);
				}
#else
				IPSSSetNumrData(pHandle,&pItem->addressTiming,&pItemR->numrTiming, 0);
#endif
				IPSSIsNumrData(&pItemR->numrTiming, &wVal);	/* get current data */
				wVal &= 1;
				if(wVal == 0){
					wWrite = 1;							// ﾀｲﾐﾝｸﾞｱﾄﾞﾚｽがOFFならONにする
					/// ﾗﾝでのｽﾃｰﾀｽｾｯﾄ時のみ有効（ﾀｽｸ側はﾀﾞﾐｰで実装）
					/* [NSV6606] リトライ中に同期読み書きを行うと、ロック状態になる件対策 2006.11.25  */
					PNLStopMonitorControl( pHandle, ( MONITOR_MASK | SBSW_MASK ) );

					IPSSSetMemData( pHandle, &pItem->addressTiming, &wWrite, 1, 0, CHECK_BOOL, false );

					/* [NSV6606] リトライ中に同期読み書きを行うと、ロック状態になる件対策 2006.11.25  */
					PNLStartMonitorControl( pHandle, ( MONITOR_MASK | SBSW_MASK ) );

					/// 2006.03.15 todo SPU接続ならSPUのｻﾝﾌﾟﾘﾝｸﾞを開始させる
					if( pData->bSpuFlag ) {
						TrendSpuControl( pHandle, (PPANEL_DLOG_ITEM)GETPTR_ADDR(pData,offSetItem)+0, 1 );//[NSV3 Porting]
					}
				}
			}
		}else if ( nType == 8 && pItemR->nLastTiming ){
			/// ｽﾃｰﾀｽｱｲｺﾝによる制御時に処理される(INC3)
			if(IPSSIsLocalDevice(pHandle,&pItem->addressTiming)){
#ifdef _LINUX
				if(pItem->nSave > 0){
					IPSSSetNumrData(pHandle,&pItem->addressTiming,&pItemR->numrTiming, 0);
				}
#else
				IPSSSetNumrData(pHandle,&pItem->addressTiming,&pItemR->numrTiming, 0);
#endif
				IPSSIsNumrData(&pItemR->numrTiming, &wVal);	/* get current data */
				wVal &= 1;
				if(wVal == 1){
					wWrite = 0;							// ﾀｲﾐﾝｸﾞｱﾄﾞﾚｽがONならOFFにする
					/// ﾗﾝでのｽﾃｰﾀｽｾｯﾄ時のみ有効（ﾀｽｸ側はﾀﾞﾐｰで実装）
					/* [NSV6606] リトライ中に同期読み書きを行うと、ロック状態になる件対策 2006.11.25  */
					PNLStopMonitorControl( pHandle, ( MONITOR_MASK | SBSW_MASK ) );

					IPSSSetMemData( pHandle, &pItem->addressTiming, &wWrite, 1, 0, CHECK_BOOL, false );

					/* [NSV6606] リトライ中に同期読み書きを行うと、ロック状態になる件対策 2006.11.25  */
					PNLStartMonitorControl( pHandle, ( MONITOR_MASK | SBSW_MASK ) );

					/// 2006.03.15 todo SPU接続ならSPUのｻﾝﾌﾟﾘﾝｸﾞを停止させる
					if( pData->bSpuFlag ) {
						TrendSpuControl( pHandle, (PPANEL_DLOG_ITEM)GETPTR_ADDR(pData,offSetItem)+0, 2 );//[NSV3 Porting]
					}
				}
			}
		}
	}

END_PROC:
	/// todo 1. NSV6対応
	if(nType == 4 && nPara < 0 ){					// 一括で処理している場合、すべて対象
		pShareData->nInActive = DLOG_ACTIVE_MONITOR;		// 全体に対してﾗﾝでｱｸｾｽ中にする
	} else {
		if(nPara < pData->head.lItemNum)  {			// ｸﾞﾙｰﾌﾟ指定されているのでそのｸﾞﾙｰﾌﾟのみ対象
			//pItemR = &pData->pItemR[nPara];
			pItemR = (PPANEL_DLOG_ITEM_RUN)GETPTR_ADDR(pData,offSetItemR)+nPara;//[NSV3 Porting]
			pItemR->nAccess =0;						// ｸﾞﾙｰﾌﾟに対してﾗﾝでｱｸｾｽ中にする
		}
	}
	return rc;
EXIT_PROC:
	if(nType == 4 && nPara < 0 ){					// 一括で処理している場合、すべて対象
		pShareData->nInActive = DLOG_ACTIVE_MONITOR;		// 全体に対してﾗﾝでｱｸｾｽ中にする
	} else {
		if(nPara < pData->head.lItemNum)  {			// ｸﾞﾙｰﾌﾟ指定されているのでそのｸﾞﾙｰﾌﾟのみ対象
			//pItemR = &pData->pItemR[nPara];
			pItemR = (PPANEL_DLOG_ITEM_RUN)GETPTR_ADDR(pData,offSetItemR)+nPara;//[NSV3 Porting]
			pItemR->nAccess =0;						// ｸﾞﾙｰﾌﾟに対してﾗﾝでｱｸｾｽ中にする
		}
	}
	return -1;

}

//#ifdef _LINUX
/* ========================================================================= */
/* ========================================================================= */
/* ========================================================================= */

/**
 * 最新のCSVファイルを検索し、次の保存するファイル番号を返す。\n
 * @param void *pHandle \n
 *      	I:ハンドル \n
 * @param short nGroupOrg \n
 * 			I:グループ番号 \n
 * @param char *pUserFile \n
 * 			I:ユーザ指定ファイル名(NULL：ﾃﾞﾌｫﾙﾄ) \n
 *
 * @return int	-1 ：グループ番号異常 \n
 *				1～: 次に保存するファイルの番号\n
 *              
 * @see TrendSave() \n
 *
 * @todo 1. 2004.04.20 NSV6:追い番最大999のときCFに空きがなければｴﾗｰで返すように変更する \n
 * @note [NSV6]保存時のファイル名を指定できるように変更
 * @note [NSV6]CSV保存フォルダをグループ毎に分割するように変更
*/
int GetTrendFileNameNo(
	void    *pHandle,
	int		nGroupOrg,
	char	*pUserFile )
{
int		nStartNo;				/* 検索番号 		*/
int		nOldNo,nNewNo;			/* 退避番号 		*/
time_t 	tTime;      			/* タイムスタンプ 	*/
time_t 	tOldTime;   			/* タイムスタンプ 	*/
LONG 	lSize;      			/* ファイルサイズ 	*/
LONG 	lNewSize;   			/* ファイルサイズ 	*/
int 	nHitNo;					/* 検索該当番号 	*/
char 	szFname[MAX_PATH+1];	/* ファイル名 */
path_id			path;			/* パスID */
gs_diskfree_pb  freestat;		/* パラメータブロック */
int		ec;						/* エラーコード */
int		i, k;					/* カウンタ */
short	nGroup;					/* グループ番号取得用 */
char	szUserFile[MAX_PATH];

	struct stat buf;
	int fh;
	int nNowNo;
	int	nMaxFlg;
	int nCnt;
	short nFirst=1;
	short nMaxNo;		/* NSV6:追い番最大値 */

	/*--------------------------------------------------------------------- 
	/// グループ番号チェック
	------------------------------------------------------------------------*/
	//Ver4 データログ点数拡張 2002.12.19 >>
	if ( nGroupOrg < -1 || nGroupOrg > DLOG_GROUP_MAX-1 ){
	//Ver4 データログ点数拡張 2002.12.19 <<
		return( -1 );
	}

	/*--------------------------------------------------------------------- 
	/// 最大Noファイルの有無(nMaxFlg)と現在の最新、最古Noを取得する
	------------------------------------------------------------------------*/
	nMaxFlg = GetFileNowOld( pHandle,nGroupOrg, &nNowNo, &nOldNo, pUserFile );
	TRACE1(("GetFileNowOld Grp=%d, nNow=%d, nOld=%d\n",	nGroupOrg, nNowNo, nOldNo));
	
	/* 現在、未保存の場合は[1]（先頭）を返す */
	if ( nNowNo == 0 ){
		return( 1 );
	} else {
		nNewNo = nNowNo + 1;		/* 次の番号は現在の最新+1 */
	}

	/* NSV6:検索するファイルの追い番最大値を設定する */
	nMaxNo = MAX_DATA_NO;
	if( (PRJ_VERSION >= 0x600) && (pUserFile!=NULL) ){
		if( strlen( pUserFile ) > 5 ){
			nMaxNo = MAX_TREND_NO_V5;	/* NSV6:ﾛﾝｸﾞﾌｧｲﾙ名の場合の最大はV5と同じ(99) */
		}
	}
	if ( nNewNo > nMaxNo ){	/* 次の番号が最大番号を超えていたら1をｾｯﾄ */
		nNewNo = 1;
	}

	/*--------------------------------------------------------------------- 
	/// ＣＦ容量確認
	------------------------------------------------------------------------*/
	nGroup = nGroupOrg;
#ifndef _LINUX // [NSV3 Porting]: Timebeing commented out
	if( _os_open(MAKE_TREND_PATH_SH4W, FAM_DIR, &path) != 0 ) {// /At0オープン
		// オープンエラー処理
		_os_close( path );                    		// /At0クローズ
		return( -1 );
	}else{
		_os_getstat(path,SS_DISKFREE,&freestat);	// /At0のステータスを求める
		_os_close( path );                      	// /At0クローズ

		if( nGroup == -1){		/*グループファイルでない場合*/
			/* NSV6:CSVのパス作成 */
			MakeTrendPath( pHandle, -1, nNowNo, NULL, szFname, 0 );
		} else if( nGroup >= 0) {	/*グループファイルの場合*/
			/* NSV6:CSVのパス作成 */
			MakeTrendPath( pHandle, nGroup, nNowNo, pUserFile, szFname, 0 );
		}
		/* 最新ファイル番号の情報取得 */
		if( (fh = open( szFname, S_IREAD )) != -1 ) {
			ec = fstat( fh, &buf );
			if ( ec == 0 ) {
				/* 正常時ファイル情報を返す */
				lSize = buf.st_size;		//ファイルサイズ
			} else {
				/* 異常時(なんらかしらファイルが壊れている？) */
				lSize = 0;
			}
			close( fh );
		} else {
			/* 異常時(ファイルが無い=外部から手を入れられた可能性あり) */
			lSize = 0;
		}

		/* 必要と予想される空き容量を確保するまで古いファイルを削除する 2001.10.09 T.Shimizu */
		for( i=nOldNo ; (i!=nNewNo) || nFirst ; i++ ){
			nFirst = 0;
			if ( i > MAX_TREND_NO ){
				i = 0;					/* Noは1～99なので[0]にしてcontinueする */
				continue;				/* (2004.04.22 for Ver5.10)             */
			}

			/* freestat.bavailは残ﾌﾞﾛｯｸ数で1ﾌﾞﾛｯｸのByte数はfreestat.bsize
				残容量が最新ファイルサイズ以下なら古いファイル削除しておく */
			if ( freestat.bavail <= (lSize/freestat.bsize) ){	/* Block数もfreestatから取得する */
				// todo 1. [NSV6]最大番号がない場合は、折り返していないため削除せずにｴﾗｰにする
				if( PRJ_VERSION >= 0x600 ) {
					if( !nMaxFlg ) {return( -1 );}			// 最大番号無しで空きがない
					else if( i > nOldNo ) {return( -1 );}	// 古いの1個消しても空きがない
				}
				if( nGroup == -1){		/*グループファイルでない場合*/
					/* NSV6:CSVのパス作成 */
					MakeTrendPath( pHandle, -1, i, NULL, szFname, 0 );
					// CFアクセス関数変更対応 2002.04.03 T.Shimizu */
					CF_delete(szFname,S_IWRITE);
				} else if( nGroup >= 0) {	/*グループファイルの場合*/
					/* NSV6:CSVのパス作成 */
					MakeTrendPath( pHandle, nGroup, i, pUserFile, szFname, 0 );
					// CFアクセス関数変更対応 2002.04.03 T.Shimizu */
					CF_delete(szFname,S_IWRITE);
				} else {
					return( -1 );
				}

				/* 空き容量を求め直す */
				_os_open(MAKE_TREND_PATH_SH4W, FAM_DIR, &path);
				_os_getstat(path,SS_DISKFREE,&freestat);
				_os_close( path );

			} else {
				break;
			}
		}
	}
#endif // _LINUX
	return( nNewNo );
}
//#endif /* _OS9000 */


//#ifdef _LINUX
/////////////////////////////////////////////////////////////////////////////
/**
 * 指定グループの最も古いファイルNoを検索する\n
 * 指定された最新のファイルNoの次から順にファイル名をチェックし最初に\n
 * 見つかったファイルを最も古いファイルNoとする\n
 *
 * @param short nGroupOrg \n
 * 			I:グループ番号 \n
 * @param int	*nStartNo \n
 *			O:最新のファイル番号
 * @param char *pUserFile \n
 * 			I:ユーザ指定ファイル名(NULL：ﾃﾞﾌｫﾙﾄ) \n
 *
 * @return int	1～99=ファイル番号 \n
 *				0    =検索対象フォルダ無し
 *
 * @see GetFileNowOld() \n
 *
 * @note [NSV6]保存時のファイル名を指定できるように変更
 * @note [NSV6]指定ﾌｧｲﾙ名が6文字以上の場合は追い番最大値を99にするように変更
*/
int CheckOldFileNo(
	short nGroupOrg,
	short nStartNo,
	char  *pUserFile )
{
	char szPath[32], szfilename[32], szWork[32];
	static DIR *dirp;
//	struct direct *d;
	struct dirent *d;
	int i;
	int len = 0;	/* ファイル名長さ取得用*/
	long lNo = 0;		/* ファイル番号取得用 */

	short	nGroup;					/* グループ番号取得用 */
	char	cNo[MAX_TREND_NO+1];	/* 空き番号チェック用バッファ */
	char	cUserFile[MAX_PATH];	/* NSV6:ﾕｰｻﾞ指定ﾌｧｲﾙの大文字用 */
	short	nMaxNo;					/* NSV6:追い番最大値 */

	/* 空き番号チェックフラグをクリア */
	memset( cNo, 0x00, sizeof(cNo) );

	/* NSV6:保存するフォルダ有無チェック(バージョンで保存先が異なる) */
#ifdef _LINUX						// NSV3 Porting: USB support
	if(IsUSBDestination("DataLog")){						//if USB selected
		//TODO(NB_V1):SDカード対応する
		if (!access("/uat0", 0)){							//if USB is connected
			if( PRJ_VERSION < 0x600 ){
					sprintf(szPath, TEXT("%s/%s"), MAKE_TREND_PATH_USB, TREND_FDIR);
				}else{
					if( nGroupOrg == -1 ){
						sprintf(szPath, TEXT("%s/%s"),    MAKE_TREND_PATH_USB, TREND_FDIR_V6);
					}else{
						sprintf(szPath, TEXT("%s/%s/%s"), MAKE_TREND_PATH_USB, TREND_FDIR_V6, pUserFile);
					}
				}
			}
		}
	else{										//if memory card selected
		if( PRJ_VERSION < 0x600 ){
#endif
		sprintf(szPath, TEXT("%s/%s"), MAKE_TREND_PATH_SH4W, TREND_FDIR);
	}else{
		if( nGroupOrg == -1 ){
			sprintf(szPath, TEXT("%s/%s"),    MAKE_TREND_PATH_SH4W, TREND_FDIR_V6);
		}else{
			sprintf(szPath, TEXT("%s/%s/%s"), MAKE_TREND_PATH_SH4W, TREND_FDIR_V6, pUserFile);
			}
		}
	}
	dirp = opendir(szPath);				/* 保存先フォルダをopen */
	if (dirp == NULL) {
		/* フォルダがないので、最初の番号から */
		return(0);
	}

	/* NSV6:検索するファイルの追い番最大値を設定する */
	nMaxNo = MAX_DATA_NO;
	if( (PRJ_VERSION >= 0x600) && (pUserFile!=NULL) ){
		if( strlen( pUserFile ) > 5 ){
			nMaxNo = MAX_TREND_NO_V5;	/* NSV6:ﾛﾝｸﾞﾌｧｲﾙ名の場合の最大はV5と同じ(99) */
		}
	}

	/* NSV6:ﾕｰｻﾞ指定ﾌｧｲﾙ名を比較用に大文字にする */
	if( pUserFile ){
		len = strlen(pUserFile);
		for( i=0 ; i<len ; i++ ){
			cUserFile[i] = toupper(pUserFile[i]);	/* 大文字に変換 */
		}
		cUserFile[i] = '\0';
	}

	while (d = readdir(dirp)){			/* ファイルを読み込む*/
		len = strlen(d->d_name);

		for( i=0 ; i<len ; i++ ){
			szfilename[i] = toupper(d->d_name[i]);	/* 大文字に変換 */
		}
		szfilename[i] = '\0';

		/* ファイル名からグループと追い番を判断する処理を修正   2003.05.21 */
		strcpy(szWork, szfilename);				/*ワークにファイル名をコピー*/
		len = strlen(szWork);					/*ファイル名の長さを取得*/
		if( len <= 7 ){
			continue;							/* 7文字以下ならﾃﾞｰﾀﾛｸﾞと無関係 2003.05.23 */
		}
		szWork[len - 4]='\0';					/*ファイル名の後ろから4番目をNULLにする*/
												/*  拡張子切り離し */
		/* 全体 */
		lNo = 0;								/* Noを初期化する 2003.05.23 */
		/* ファイル名の先頭5文字がTREND(全グループ保存ファイル名) */
		if( (pUserFile==NULL) && (!memcmp(&szfilename[0], "TREND", 5)) &&
			((len==11) || (len==12)) ){
			lNo = strtol(&szWork[5], NULL, 10);		/*ファイル名からNoを取得*/
			/* グループをチェック */
			if ( nGroupOrg != -1 ){
				continue;
			}
		}
		/* ｸﾞﾙｰﾌﾟ(Ver5まで) */
		else if( pUserFile==NULL ){
			if( !memcmp(&szfilename[0], "TRND", 4) ){	/*ファイル名の先頭4文字がTRNDか?*/
				lNo = strtol(&szWork[6], NULL, 10);		/*ファイル名からNoを取得*/
				/* グループをチェック */
				szWork[6]='\0';
				nGroup = strtol(&szWork[4], NULL, 10);
				if ( nGroup != nGroupOrg ){
					continue;
				}
			}
		}
		/* ｸﾞﾙｰﾌﾟ(Ver6以降) */
		else if ( pUserFile!=NULL ){
			if( !memcmp(&szfilename[0], cUserFile, len-7) ){
				lNo = strtol(&szWork[len - 7], NULL, 10);		/*ファイル名からNoを取得*/
			}else{
				continue;
			}
		}else{
			continue;
		}
		if ( (lNo>0) && (lNo<=nMaxNo) ){		/* No取得した時のみcNoをセットする 2003.05.23 */
			cNo[lNo] = 1;
		}
	}

	/* 最古の番号を検索 */
	for( i=nStartNo+1 ; i != nStartNo ; i++ ){
		if ( i > nMaxNo ){
			/* nStartNoが1でﾌｧｲﾙが無い時に無限ﾙｰﾌﾟになる件対策(1→0) 2003.05.21 T.Shimizu*/
			/* ［cNoは追い番のIndexなので1～999(or99)がチェック対象］*/
			i = 0;
		}
		if ( cNo[i] == 1 ){
			break;
		}
	}

	closedir(dirp);		/* 保存先フォルダをclose */
	return( i );

}

/////////////////////////////////////////////////////////////////////////////
/**
 * 最新と最古のファイル番号を返す\n
 * 最古の番号はNo999が無ければ1、No999が有ればリング状態として最新No+1\n
 *
 * @param void *pHandle \n
 *      	I:ハンドル \n
 * @param short nGroupOrg \n
 * 			I:グループ番号 \n
 * @param int	*nNowNo \n
 *			O:最新のファイル番号
 * @param int	*nOldNo \n
 *			O:最古のファイル番号
 * @param char *pUserFile \n
 * 			I:ユーザ指定ファイル名(NULL：ﾃﾞﾌｫﾙﾄ) \n
 *
 * @return int	1=最大番号(No99 or No999)有り \n
 *				0=最大番号無し
 *
 * @see GetFileNowOld() \n
 *
 * @note [NSV6]保存時のファイル名を指定できるように変更
 * @note [NSV6]CSV保存フォルダをグループ毎に分割するように変更
*/
int GetFileNowOld(
	void  *pHandle,
	short nGroupOrg,
	int   *nNowNo,
	int   *nOldNo,
	char  *pUserFile )
{
	int		nRet;
	short	nNo;
	char	szFname[_MAX_PATH];
	char	cDat[33];
	size_t  nRead;
	FILE	*fp;
	short	nMaxNo;					/* NSV6:追い番最大値 */

	ASSERT(nNowNo != NULL);
	ASSERT(nOldNo != NULL);

	//========================================================================================
	//  [NSV3 Porting] : All GETPTR_ADDR for accessing address from shared memory
	//========================================================================================

	/* 現在の最新の番号を取得 */
	*nNowNo = GetFileNo( pHandle, nGroupOrg );
	if ( *nNowNo == 0 ){				// 初回0となる
		*nOldNo = 0;
		return( 0 );
	}

	/* NSV6:検索するファイルの追い番最大値を設定する */
	nMaxNo = MAX_DATA_NO;
	if( (PRJ_VERSION >= 0x600) && (pUserFile!=NULL) ){
		if( strlen( pUserFile ) > 5 ){
			nMaxNo = MAX_TREND_NO_V5;	/* NSV6:ﾛﾝｸﾞﾌｧｲﾙ名の場合の最大はV5と同じ(99) */
		}
	}

	/* 最大番号のファイル名作成 */
	MakeTrendPath( pHandle, nGroupOrg, nMaxNo, pUserFile, szFname, 0 );
	/* 最大番号(V6-:99 or 999 ／ -V5:99)のファイル有無確認 */
	if (access(szFname, 00) != 0) {			/* なし */
		nRet = 0;
		/* 最大番号が無い時は最古は[1]とする */
		*nOldNo = 1;
	} else {								/* あり */
		nRet = 1;
		/* 最大番号がある場合の最古のNoを取得(普通はリング状態のため最新+1番が最古) */
		*nOldNo = *nNowNo + 1;
		if ( *nOldNo > nMaxNo ){
			*nOldNo = 1;
		}
	}

	/* 最古の番号が無い場合は最新番号より検索を行い取得する */
	/* NSV6:CSVのパス作成 */
	MakeTrendPath( pHandle, nGroupOrg, *nOldNo, pUserFile, szFname, 0 );
	if (access(szFname, 00) != 0) {			/* なし */
		*nOldNo = CheckOldFileNo( nGroupOrg, *nNowNo, pUserFile );
	}

	return( nRet );
}

/////////////////////////////////////////////////////////////////////////////
/**
 * 現在の最新ファイル番号を取得します\n
 * @param void *pHandle \n
 *      	I:ハンドル \n
 * @param short nGroupOrg \n
 * 			I:グループ番号 \n
 *
 * @return int ファイル番号 \n
 *              
 * @see GetFileNowOld() \n
 * @todo 1. 2004.04.20 NSV6:追い番最大999のとき追い番を$Lから取得するように変更する \n
 *
*/
int GetFileNo( void *pHandle, short nGroupOrg )
{
	FILE	*fp;
	size_t	tRet;
	char	cDat[SZ_TREND_DAT];		/* 旧データ用 */
	short	nDatNo;
	int		nNowNo;
	PANEL_DLOG dHead;
	ULONG ulTop, ulMax;
	
	//========================================================================================
	//  [NSV3 Porting] : All GETPTR_ADDR for accessing address from shared memory
	//========================================================================================

	/* 初期化処理 */
	memset( cDat, 0x00, sizeof(cDat) );
	if ( nGroupOrg == -1 ){
		//Ver4 データログ点数拡張 2002.12.19 >>
		nDatNo = DLOG_GROUP_MAX;
	} else if ( nGroupOrg >= 0 && nGroupOrg <= DLOG_GROUP_MAX-1 ){
		//Ver4 データログ点数拡張 2002.12.19 <<
		nDatNo = nGroupOrg;
	} else {
		return( -1 );
	}

	// todo 1. [NSV6]Ver6以降のﾌﾟﾛｼﾞｪｸﾄは、$Lから取得
	if ( MAX_DATA_NO == MAX_TREND_NO ){			/* 最大999はVer6以降のプロジェクト */
		// データログ用の$L先頭位置取り出し
		PNLInfoSRAM_L(pHandle,LDATA_LOG_NO, &ulTop, &ulMax, 0);
		// データログヘッダ取り出し
		if( !PNLGetSRAM_L(pHandle,ulTop, sizeof(PANEL_DLOG)/sizeof(short),(PSHORT)&dHead) ) {
			return (-1);
		}
//printf("GetFileNo[%d] %d\n",nGroupOrg,dHead.nGroupCsvNo[nGroupOrg] );
		if ( nGroupOrg == -1 ){					// 全保存の場合
			return( (int)dHead.nAllCsvNo );
		} else {								// ｸﾞﾙｰﾌﾟ毎の場合
			return( (int)dHead.nGroupCsvNo[nGroupOrg] );
		}
	}


	/* 管理ファイル読出し */
	// CFアクセス関数変更対応 2002.04.03 T.Shimizu */
	fp = CF_open( TREND_NO_DAT, "rb" );
	if ( fp != NULL ){
	    tRet = fread( cDat, SZ_TREND_DAT, 1, fp );
		nNowNo = (short)cDat[nDatNo];
		// CFアクセス関数変更対応 2002.04.03 T.Shimizu */
		CF_close( fp, TREND_NO_DAT, "rb" );
	} else {
		tRet = 0;	/* エラー値設定 */
	}

	/* 番号チェック */
	if ( nNowNo < 0 || nNowNo > MAX_DATA_NO ){
		return( 0 );
	}

	/* 戻り値チェック */
	if ( tRet == 0 ){
		return( 0 );
	} else {
		return( nNowNo );
	}
}

/////////////////////////////////////////////////////////////////////////////
/**
 * ファイル管理テーブルを更新 \n
 * 指定グループの最新ファイル番号を指定された番号に書き換える\n
 * NSV6:管理ファイルをファイル番号999まで対応できるように変更
 *
 * @param void *pHandle \n
 *      	I:ハンドル \n
 * @param short nGroupOrg \n
 * 			I:グループ番号 \n
 * @param short nNewNo \n
 *			I:ファイル番号 \n
 *
 * @return int 0:成功 -1:失敗 \n
 *              
 * @see TrendSave() \n
 * @todo 1. 2004.04.20 NSV6:追い番最大999のとき追い番管理を$Lに変更する \n
 *
 */
int SetFileNo( void *pHandle, short nGroupOrg, short nNewNo )
{
	FILE	*fp;
	size_t	tRet;
	char	cDat[SZ_TREND_DAT];		/* 旧データ用 */
	short	nDatNo;

	PANEL_DLOG dHead;
	ULONG ulTop, ulMax;
	PPANEL_USER_DLL pudData = (PPANEL_USER_DLL)pHandle;
	PPANEL_RUN_GLOBAL pprgGlobal = pudData->getprgGlobal();
	
	//========================================================================================
	//  [NSV3 Porting] : All GETPTR_ADDR for accessing address from shared memory
	//========================================================================================

	/* 初期化処理 */
	memset( cDat, 0x00, SZ_TREND_DAT );
	if ( nGroupOrg == -1 ){
		//Ver4 データログ点数拡張 2002.12.19 >>
		nDatNo = DLOG_GROUP_MAX;
	} else if ( nGroupOrg >= 0 && nGroupOrg <= DLOG_GROUP_MAX-1 ){
		//Ver4 データログ点数拡張 2002.12.19 <<
		nDatNo = nGroupOrg;
	} else {
		return( -1 );
	}
	if ( nNewNo < 1 || nNewNo > MAX_DATA_NO ){
		return( -1 );
	}

	// todo 1. [NSV6]Ver6以降のﾌﾟﾛｼﾞｪｸﾄは、$Lから取得
	if ( MAX_DATA_NO == MAX_TREND_NO ){			/* 最大999はVer6以降のプロジェクト */
		// データログ用の$L先頭位置取り出し
		PNLInfoSRAM_L(pHandle,LDATA_LOG_NO, &ulTop, &ulMax, 0);
		// データログヘッダ取り出し
		if( !PNLGetSRAM_L(pHandle,ulTop, sizeof(PANEL_DLOG)/sizeof(short),(PSHORT)&dHead) ) {
			return (-1);
		}
		if ( nGroupOrg == -1 ){					// 全保存の場合
			dHead.nAllCsvNo = (short)nNewNo;
		} else {								// ｸﾞﾙｰﾌﾟ毎の場合
			dHead.nGroupCsvNo[nGroupOrg] = (short)nNewNo;
		}
//printf("SetFileNo[%d] %d\n",nGroupOrg,nNewNo);
		if( !PNLSetSRAM_L(pHandle,ulTop, sizeof(PANEL_DLOG)/sizeof(short),(PSHORT)&dHead) ) {
			return (-1);
		}
		return( 0 );
	}

	/* 管理ファイル更新 */
	// CFアクセス関数変更対応 2002.04.03 T.Shimizu */
	fp = CF_open( TREND_NO_DAT, "rb+" );
	if ( fp != NULL ){
        tRet = fread( cDat, SZ_TREND_DAT, 1, fp );
        if ( tRet == 1 ){
	       cDat[nDatNo] = (char)nNewNo;
        }
        fseek( fp, 0, SEEK_SET );
        tRet = fwrite( cDat, SZ_TREND_DAT, 1, fp );
        TRACE1(("SetFileDat nDatNo=%d, nNewNo=%d\n", nDatNo, nNewNo));
        // CFアクセス関数変更対応 2002.04.03 T.Shimizu */
		CF_close( fp, TREND_NO_DAT, "rb+" );
	} else {
		fp = fopen( TREND_NO_DAT, "wb" );
		if ( fp != NULL ){
	        cDat[nDatNo] = (char)nNewNo;
	        tRet = fwrite( cDat, SZ_TREND_DAT, 1, fp );
            // CFアクセス関数変更対応 2002.04.03 T.Shimizu */
			CF_close( fp, TREND_NO_DAT, "wb" );
		} else {
			tRet = 0;	/* エラー値設定 */
		}
	}

	/* 書き込み戻り値チェック */
	if ( tRet != 1 ){
		return( -1 );
	} else {
		return( 0 );
	}
}

/**
 * バージョン、グループ番号、ファイル名からCSVファイルのパスを作成する\n
 * (NSV6で新規作成)\n
 *
 * @param void *pHandle \n
 *      	I:ハンドル \n
 * @param short nGroupOrg \n
 * 			I:グループ番号（-1の場合は全体） \n
 * @param short nFileNo \n
 * 			I:ファイル番号 \n
 * @param char *pUserFile (V5ﾃﾞｰﾀ 又は 全体 の場合はNULLの場合あり)\n
 * 			I:ユーザ指定ファイル名(NULL：ﾃﾞﾌｫﾙﾄ) \n
 * @param char *pCsvFile \n
 * 			I:ユーザ指定ファイル名(NULL：ﾃﾞﾌｫﾙﾄ) \n
 * @param short nOption\n
 * 			I:ｵﾌﾟｼｮﾝ(0=無し、1=パスが無ければ作成する) \n
 *
 * @return int	-1 ：パラメータ異常 \n
 *				1  ：正常\n
 *              
 * @see \n
 *
*/
int MakeTrendPath(
	void	*pHandle,
	short	nGroupOrg,
	short	nFileNo,
	char	*pUserFile,
	char	*pCsvFile,
	short	nOption )
{
	PPANEL_USER_DLL pudData = (PPANEL_USER_DLL)pHandle;	/* ���i���|�C���^		*/
	PPANEL_RUN_GLOBAL pprgGlobal = pudData->getprgGlobal();
	char	szPath[MAX_PATH];

	//========================================================================================
	//  [NSV3 Porting] : All GETPTR_ADDR for accessing address from shared memory
	//========================================================================================

	if( (pHandle==NULL) || (pCsvFile==NULL) ){ return -1; }
#ifdef _LINUX						// NSV3 Porting: USB support
	if(IsUSBDestination("DataLog")){						//if USB selected
		//======================================================
		// [NSV3 Porting] Check condition for USB memory remain
		//======================================================
		//TODO(NB_V1):SDカード対応する
		long 	lAdrCB = PANEL_SYSMEM_OM_OFFSET;
		int		nPC = 0;
		PNLCheckUSBRemain( pprgGlobal );
		WORD USB_Full_flag= PNLGetCB( pprgGlobal, lAdrCB + PANEL_SYSCB_USB_REMAIN, nPC );
		if(USB_Full_flag==1)
			return 2;
		if (!access("/uat0", 0)){							//if USB is connected
			if( PRJ_VERSION < 0x600 ){
				if( nGroupOrg == -1 ){	/* [/at0/Log/Trend999.csv] */
					sprintf(pCsvFile, MAKE_TRENDCSVN_PATH_FNAME_V5, MAKE_TREND_PATH_USB,TREND_FDIR,nFileNo);
				}else{					/* [/at0/Log/Trndxx99.csv] */
					sprintf(pCsvFile, MAKE_TRENDCSVGN_PATH_FNAME, MAKE_TREND_PATH_USB,TREND_FDIR,nGroupOrg,nFileNo);
				}
			}else{						
				if( nOption == 1 ){
					sprintf(szPath, TEXT("%s/%s"), MAKE_TREND_PATH_USB,TREND_FDIR_V6);
					if(access(szPath,0)){		// NSv3 porting: to check directory
						if( mkdir(szPath,0700) != 0 ){
							return -1;
						}
					}
				}
				if( nGroupOrg == -1 ){	/* [/at0/Log/Trend/Trend999.csv] */
					sprintf(pCsvFile, MAKE_TRENDCSVN_PATH_FNAME,
							MAKE_TREND_PATH_USB,TREND_FDIR_V6,nFileNo);
				}else{					/* [/at0/Log/Trend/(FileName)/(FileName).csv ] */
					if( pUserFile == NULL ){ return -1; }
					if( nOption == 1 ){
						sprintf(szPath, TEXT("%s/%s/%s"), MAKE_TREND_PATH_USB,TREND_FDIR_V6,pUserFile);
						if(access(szPath,0)){		//NSv3 porting : to check directory
							if( mkdir(szPath,0700) != 0 ){
								return -1;
							}
						}
					}
					sprintf(pCsvFile, MAKE_TRENDCSVGN_PATH_FUSER,
							MAKE_TREND_PATH_USB,TREND_FDIR_V6,pUserFile,pUserFile,nFileNo);
				}
			}
		}
	}
	else{									//memory card is selected
		//====================================================
		// [NSV3 Porting] Check condition for CF memory remain
		//====================================================
//		long 	lAdrCB = PANEL_SYSMEM_OM_OFFSET;
//		int		nPC = 0;
//		PNLCheckCFRemain( pprgGlobal );
//		WORD CF_Full_flag= PNLGetCB( pprgGlobal, lAdrCB + PANEL_SYSCB_CF_REMAIN, nPC );
//		if(CF_Full_flag==1)
//			return 2;
#endif/*_LINUX*/
		if( PRJ_VERSION < 0x600 ){	/* Ver6.0���O */
			if( nGroupOrg == -1 ){	/* [/at0/Log/Trend999.csv] */
				sprintf(pCsvFile, MAKE_TRENDCSVN_PATH_FNAME_V5, MAKE_TREND_PATH_SH4W,TREND_FDIR,nFileNo);
			}else{					/* [/at0/Log/Trndxx99.csv] */
				sprintf(pCsvFile, MAKE_TRENDCSVGN_PATH_FNAME, MAKE_TREND_PATH_SH4W,TREND_FDIR,nGroupOrg,nFileNo);
			}
		}else{						/* Ver6.0以降 */
			/* [/at0/Log/Trend]有無チェック→無ければ作成 */
			if( nOption == 1 ){
				sprintf(szPath, TEXT("%s/%s"), MAKE_TREND_PATH_SH4W,TREND_FDIR_V6);
#ifndef _LINUX
				if(access(szPath,S_IFDIR)){		// no directory
#else
				if(access(szPath,0)){		// NSv3 porting: to check directory
#endif
					if( CF_makdir(szPath,0,0) != 0 ){
						return -1;
					}
				}
			}
			/* CSVファイル名作成 */
			if( nGroupOrg == -1 ){	/* [/at0/Log/Trend/Trend999.csv] */
				sprintf(pCsvFile, MAKE_TRENDCSVN_PATH_FNAME,
						MAKE_TREND_PATH_SH4W,TREND_FDIR_V6,nFileNo);
			}else{					/* [/at0/Log/Trend/(FileName)/(FileName).csv ] */
				if( pUserFile == NULL ){ return -1; }
				/* [/at0/Log/Trend/(ﾌｧｲﾙ名)]有無チェック→無ければ作成 */
				if( nOption == 1 ){
					sprintf(szPath, TEXT("%s/%s/%s"), MAKE_TREND_PATH_SH4W,TREND_FDIR_V6,pUserFile);
#ifndef _LINUX
					if(access(szPath,S_IFDIR)){		// no directory
#else
					if(access(szPath,0)){		//NSv3 porting : to check directory
#endif
						if( CF_makdir(szPath,0,0) != 0 ){
							return -1;
						}
					}
				}
				sprintf(pCsvFile, MAKE_TRENDCSVGN_PATH_FUSER,
						MAKE_TREND_PATH_SH4W,TREND_FDIR_V6,pUserFile,pUserFile,nFileNo);
			}
		}
	}
	return 1;
}


/**
 * CSVファイルのパスを作成する\n
 * MakeTrendPath_V820\n
 *
 * @param char *pCsvFile \n
 * 			I:ユーザ指定ファイル名(NULL：ﾃﾞﾌｫﾙﾄ) \n
 *
 * @return void \n
 * 2008.11.05 [NSV820]日圧向け個別対応
 * @see \n
*/
void MakeTrendPath_V820(char *pCsvFile)
{
	SYSTEMTIME 	stNow;

	// 現在時間取得
	GetSystemTime(&stNow);
	/* CSVファイル名作成 */
	sprintf(pCsvFile, MAKE_TRENDCSVN_PATH_FNAME_V820, MAKE_TREND_PATH_V820,TREND_FDIR_V820, 
			stNow.wYear, stNow.wMonth, stNow.wDay, stNow.wHour);
}



//#endif /*_OS9000*/

/**
 * データログサンプリング周期の最小値を取得する\n
 * @param PPANEL_RUN_GLOBAL pprgGlobal \n
 *         I: RUNGLOBAL領域のポインタ
 * @return long 50-864000	：サンプリング周期 \n
 *				0			：設定なし
 * @see PNLConnectCM
 * @note 2004.11.30 [NSV620]通信性能改善対応時に追加
 *
*/
long WINAPI PNLGetDatalogInterval(PPANEL_RUN_GLOBAL pprgGlobal)
{
	PPANEL_DLOG_RUN pData;
	PPANEL_DLOG_ITEM pItem;	
	int 	i;
	long	lInterval=999999;

	if(!pprgGlobal) return 0;
	pData=(PPANEL_DLOG_RUN)pprgGlobal->gettrenddata();
	if(!pData) return 0;
	if(!pData->pItem) return 0;
	if(!pData->head.lItemNum ) return 0;
	
	for(i=0;i<pData->head.lItemNum;i++){
		//pItem = &pData->pItem[i];
		pItem = (PPANEL_DLOG_ITEM)GETPTR_ADDR(pData,offSetItem)+i;//[NSV3 Porting]
		if(pItem->nNum == 0) {continue;}
		if(pItem->nSave > 0) {
			continue;					// 常時のみなので画面表示は、飛ばす
		}
		if( lInterval > pItem->lInterval ) {
			lInterval = pItem->lInterval;
		}
	}
	if( lInterval==999999 ) return 0;
	if( pData->head.wVersion < PANEL_DLOG_RUN_VERSION_6 ) {
		lInterval *=10;		// Ver5までの周期は、10倍していない値で格納されている
	}
	usleep(100000);  //[NSV3 Porting]
	return lInterval;
}
		
//////////////////////////////////////////////////////////////////////////////
//
// 分類		:	DTL_ChgDataType
//
// 機能		:	データ型の値からデータ型比較用の値に変換する
//
// 返り値	:	変換後のデータ型の値 -1:変換対象が存在しない
//
//
int DTL_ChgDataType( int nDataFormate )
{
	switch( nDataFormate ){
	case IPSS_NUM_SEL_INT:
	case IPSS_NUM_SEL_UINT:
	case IPSS_NUM_SEL_BCD2:
	case IPSS_NUM_SEL_BCD1S:
	case IPSS_NUM_SEL_BCD2S:
		return CHECK_BOOL_CHANNEL;
	case IPSS_NUM_SEL_DINT:
	case IPSS_NUM_SEL_UDINT:
	case IPSS_NUM_SEL_REAL:
	case IPSS_NUM_SEL_BCD2L:
	case IPSS_NUM_SEL_BCD1SL:
	case IPSS_NUM_SEL_BCD2SL:
		return CHECK_BOOL_DCHANNEL;
	default:
		return -1;
	}
}

