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
#include <PnlAlarm.h>
#include <PnlTrend.h>
#include <PnlShare.h>
#include "pnlld.h"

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

#include "TagUtl.h"

#ifdef SH_4
#include "WinToOs9.h"
#endif /* SH_4 */
#endif //0
#include "TrendCommonInclude.h"
#include "WinToOs9.h"
#ifdef	_LINUX
int AlmMemorySave(void *pHandle,int nIndex,int nOffset,int bHeaderSave);
void AlmClear(void *pHandle,short nType);
#define DllExport
#else //_LINUX
#define DllExport    __declspec( dllexport )
#endif //_LINUX

PPANEL_ALARM_ITEM_RUN AlmInitV5(void *pHandle,FILE *file, PPANEL_ALARM_RUN pAlarm, int *nRetCode);
extern short PNLGetScreenChgMode(void* pData);
BOOL GetAlarmStatus(void *pHandle,ULONG ulVal,PPANEL_ALARM_RUN pAlarm, int nPos );

/****************************************************************************/
/*	ﾃﾞﾊﾞｯｸﾞ用ｽｲｯﾁ															*/
/****************************************************************************/

/****************************************************************************/
/*	以下、処理部															*/
/****************************************************************************/

#ifdef	_LINUX
extern COMMON_DATA 		*wincmn;				// 00/09/23 add OS-9専用共通データモジュール
static long CompareTime( SYSTEMTIME *st1, SYSTEMTIME *st2 )
#else //_LINUX
long CompareTime( SYSTEMTIME *st1, SYSTEMTIME *st2 )
#endif //_LINUX
{
	short nComp = 0;
	long lDiff;
	
	ASSERT((st1 != NULL) && (st2 != NULL));
	
	if( st1->wYear > st2->wYear ){
		nComp = -1;
		goto DIFF;
	}else if( st1->wYear < st2->wYear ){
		nComp = 1;
		goto DIFF;
	}
	
	if( st1->wMonth > st2->wMonth ){
		nComp = -1;
		goto DIFF;
	}else if( st1->wMonth < st2->wMonth ){
		nComp = 1;
		goto DIFF;
	}
	
	if( st1->wDay > st2->wDay ){
		nComp = -1;
		goto DIFF;
	}else if( st1->wDay < st2->wDay ){
		nComp = 1;
		goto DIFF;
	}
	
	if( st1->wHour > st2->wHour ){
		nComp = -1;
		goto DIFF;
	}else if( st1->wHour < st2->wHour ){
		nComp = 1;
		goto DIFF;
	}
	
	if( st1->wMinute > st2->wMinute ){
		nComp = -1;
		goto DIFF;
	}else if( st1->wMinute < st2->wMinute ){
		nComp = 1;
		goto DIFF;
	}
	
	if( st1->wSecond > st2->wSecond ){
		nComp = -1;
		goto DIFF;
	}else if( st1->wSecond < st2->wSecond ){
		nComp = 1;
		goto DIFF;
	}
	
DIFF:
	if( nComp == 0 ) return 0;
	
	lDiff = (st1->wSecond - st2->wSecond);
	lDiff += (st1->wMinute - st2->wMinute)*60;
	lDiff += (st1->wHour - st2->wHour)*3600;
	lDiff += (st1->wDay - st2->wDay)*21600;
	lDiff += (st1->wMonth - st2->wMonth)*21600;
	lDiff += (st1->wMonth - st2->wMonth)*12960000;
	lDiff += ( st1->wYear - st2->wYear )*777600000;
	return lDiff;
}

static short CompareSystemTime(SYSTEMTIME *st1, SYSTEMTIME *st2)
{
	short	nComp = 0;
	//年比較
	if( st1->wYear > st2->wYear ){
		nComp = -1;
		goto DIFF;
	}else if( st1->wYear < st2->wYear ){
		nComp = 1;
		goto DIFF;
	}
	//月比較
	if( st1->wMonth > st2->wMonth ){
		nComp = -1;
		goto DIFF;
	}else if( st1->wMonth < st2->wMonth ){
		nComp = 1;
		goto DIFF;
	}
	//日比較
	if( st1->wDay > st2->wDay ){
		nComp = -1;
		goto DIFF;
	}else if( st1->wDay < st2->wDay ){
		nComp = 1;
		goto DIFF;
	}
	//時比較
	if( st1->wHour > st2->wHour ){
		nComp = -1;
		goto DIFF;
	}else if( st1->wHour < st2->wHour ){
		nComp = 1;
		goto DIFF;
	}
	//分比較
	if( st1->wMinute > st2->wMinute ){
		nComp = -1;
		goto DIFF;
	}else if( st1->wMinute < st2->wMinute ){
		nComp = 1;
		goto DIFF;
	}
	//秒比較
	if( st1->wSecond > st2->wSecond ){
		nComp = -1;
		goto DIFF;
	}else if( st1->wSecond < st2->wSecond ){
		nComp = 1;
		goto DIFF;
	}
	
DIFF:
	return(nComp);
}


/////////////////////////////////////////////////////////////////////////////
// MODULE   : AlmSetAddress
// ABSTRACT : アラームデータの登録
// FUNCTION : none
// NOTE     : nType =	0:ローカルデバイスの登録
//						1:デフォルト値設定
// RETURN   : none
//	          
// CREATE   : 99-09-07    K.Konomi
// UPDATE   : none
DllExport void AlmSetAddress(void *pHandle,short nType, short nMode)
{
	PPANEL_ALARM_RUN pAlarm = (PPANEL_ALARM_RUN)IPSSGetAlarmData(pHandle);
	PPANEL_ALARM_ITEM_RUN pItem;	
	PPANEL_USER_DLL pudData = NULL;
	PPANEL_RUN_GLOBAL pprgGlobal = NULL;
	int i = 0;
	
	/* todo 1.[NSV670]画面切換高速化対応  */
	/*				　画面切換高速モードか確認する  */
	short nChgMode;
	void* pDataBuf;
	
	pudData = (PPANEL_USER_DLL)pHandle;
	pprgGlobal = pudData->getprgGlobal();
	pDataBuf = (void*)pprgGlobal;
	nChgMode = PNLGetScreenChgMode( pDataBuf );
	
	/* 高速切換モードの場合タスク側でモニタ処理を行うため，ラン側では無処理とする*/
	if( nChgMode == SCREEN_CHANGE_HIGH ){
		if( nMode == 1 ){
			return;
		}
		/* 通常モードの場合ラン側でモニタ処理を行うため，タスク側では無処理とする*/
	}else{
		if( nMode == 0 ){
			return;
		}
	}
	
	if(!pAlarm) return;
//==============================================================================
//NSV3 porting : changes made for alaram monitor registration method planio 453
//==============================================================================
#ifdef _LINUX
	pItem=((PPANEL_ALARM_ITEM_RUN )GETPTR_ADDR(pAlarm,offset_pItem));
	
#else
	pItem = pAlarm->pItem;
#endif
	if(!pAlarm->pItem) return;
	for(i=0;i<3;i++){
		if(nType == 0){
			IPSSDeviceAdr2Local(pHandle,&pAlarm->numrOpt[i],&pAlarm->addrOpt[i], CHECK_BOOL_CHANNEL );			
		} else if(nType == 1){
			if(pItem->nFirst){		/* ファイルからロードしたときのみ */
				IPSSDeviceAdrCopy2NumDefault(pHandle,&pAlarm->numrOpt[i],&pAlarm->addrOpt[i]);
			} else {				
				IPSSCountLocalDev(pHandle,&pAlarm->addrOpt[i]);
			}
		}
	}
	
	for(i=0;i<pAlarm->lItemNum;i++,pItem++){
		if(nType == 0){
			IPSSDeviceAdr2Local(pHandle,&pItem->numrAlarm,&pItem->addressAlarm, CHECK_BOOL );			
		} else if(nType == 1){
			if(pItem->nFirst){		/* ファイルからロードしたときのみ */
				IPSSDeviceAdrCopy2NumDefault(pHandle,&pItem->numrAlarm,&pItem->addressAlarm);
			} else {
				IPSSCountLocalDev(pHandle,&pItem->addressAlarm);
			}
		}
	}
#ifndef _LINUX
	/// 2003.03.17 del APT02-132不具合修正 NSでは使用しなため削除
	if(nType == 0){
		IPSSDeviceAdr2Local(pHandle,&pAlarm->numrSaveCtrl,&pAlarm->addressSaveCtrl, CHECK_CHANNEL );
	} else if(nType == 1){
		if(pItem->nFirst){		/* ファイルからロードしたときのみ */
			IPSSDeviceAdrCopy2NumDefault(pHandle,&pAlarm->numrSaveCtrl,&pAlarm->addressSaveCtrl);
		} else {
			IPSSCountLocalDev(pHandle,&pAlarm->addressSaveCtrl);
		}
	}
#endif
}

/////////////////////////////////////////////////////////////////////////////
/**
* アラームが発生・解除したかの状態を返す関数です。\n
* @param void  *pHandle \n
*         I: 部品ハンドルのポインタ\n
* @param ULONG ulVal \n
*         I: モニタ値(0/1)\n
* @param PPANEL_ALARM_RUN pAlarm\n
*         I: ｱﾗｰﾑﾗﾝ専用構造体のポインタ\n
* @param int nPos\n
*         I: 調べるItem配列番号\n
* @return BOOL 1:発生／0:解除 \n
* @see AlmCheck()\n
* @note 2003.05.29 NSV5より、新規追加。\n
*/
BOOL GetAlarmStatus(void *pHandle,ULONG ulVal,PPANEL_ALARM_RUN pAlarm, int nPos )
{
	// Ver5(=0x500)以下のバージョンは、常に立上がりで確認
	if( pAlarm == NULL ) {
		return 0;
	}
	if ( IPSSGetVersionInfo(pHandle) < ALARM_VERSION_5 ) {
		/// V4データは、立上りのみ、値１=発生／値0=解除
		if( ulVal ) { return 1; }
		else 		{ return 0; }
	}
	
	// V5ﾃﾞｰﾀの場合は、pItemV5がNULL
	if ( !pAlarm->pItemV5 ) {
		return 0;
	}
	PPANEL_ALARM_ITEM_RUN_V5 pItemV5 = &pAlarm->pItemV5[nPos];
	
	/// 検知パターンでそれぞれ発生／解除状態を返す。
	if ( pItemV5->nMode == 0 ) {
		/// 立上りの場合、値１=発生／値0=解除
		if( ulVal ) { return 1; }
		else 		{ return 0; }
	} else {
		/// 立下がの場合、0=発生／値1=解除
		if( ulVal ) { return 0; }
		else 		{ return 1; }
	}
}


/****************************************************************************/
/*	AlmChek用static関数														*/
/****************************************************************************/
/// V5以下のアラーム発生時自動画面切り替え判別
//=========================================
//[NSV3 Porting]: adding return type
//=========================================
static inline BOOL IsAlmUnderV5AutoPageChange( WORD wVersion, PPANEL_ALARM_ITEM_RUN pItem )			//[NSV3 Porting]: adding return type
{
	if( pItem->nAutoChg && wVersion < ALARM_VERSION_5 ){
		return true;
	}else{
		return false;
	}
}

/// アラーム発生時自動画面切り替え判別
//=========================================
//[NSV3 Porting]: adding return type
//=========================================
static inline BOOL IsAlmV5AutoPageChange( WORD wVersion, PPANEL_ALARM_ITEM_RUN pItem )
{
	if( pItem->nAutoChg && wVersion >= ALARM_VERSION_5 ){
		return true;
	}else{
		return false;
	}
}
/// アラーム発生時コンテンツ自動切換え判別
//=========================================
//[NSV3 Porting]: adding return type
//=========================================
static inline BOOL IsAlmV7AutoContentsChange( WORD wVersion, PPANEL_ALARM_RUN pAlarm, int i )			//[NSV3 Porting]: adding return type
{
	if( wVersion >= ALARM_VERSION_700 && ( pAlarm->pItemV700 && pAlarm->pItemV700[i].nAutoContents ) ){
		return true;
	}else{
		return false;
	}
}
/// アラーム変化検知
//=========================================
//[NSV3 Porting]: adding return type
//=========================================
static inline BOOL IsAlmCheckChanged( void* pHandle, PPANEL_ALARM_ITEM_RUN pItem, PPANEL_ALARM_RUN pAlarm, int i )			//[NSV3 Porting]: adding return type
{
	if( !pHandle || !pItem || !pAlarm ){ return false; }
	
	if( pItem->numrAlarm.nValid ){						// 2003.10.10 DB5657 自動切換えも検知ﾊﾟﾀｰﾝで実施
		ULONG ulVal = ( pItem->numrAlarm.data.wData & 1 );
		if( GetAlarmStatus( pHandle, ulVal, pAlarm, i ) == 1 ) {	/* アラーム発生 */
			return true;
		}
	}
	return false;
}

/////////////////////////////////////////////////////////////////////////////
/**
* CheckAlmAutoChangePageの説明<BR>
* アラーム発生時に自動切換えするかどうかをチェックし、切り替え先の画面番号と<BR>
* 優先度をチェックし、変更しても良い場合は画面番号と優先度を更新する。<BR>
*
* @param void  *pHandle <BR>
*         I: 部品ハンドルのポインタ<BR>
* @param PPANEL_ALARM_ITEM_RUN pItem <BR>
*         I: アラームの個々の情報<BR>
* @param PPANEL_ALARM_RUN pAlarm <BR>
*         I: アラーム情報<BR>
* @param PANEL_ALARM_PARAMETER* uPara <BR>
*         I: アラームの各種情報<BR>
* @param int i<BR>
*         I: 現在処理中のアラーム情報位置<BR>
* @param BOOL fChanged<BR>
*         I: 値変化したかどうかのフラグ<BR>
* @param WORD wCrntPage<BR>
*         I: 現在表示中の画面番号（０～３９９９）<BR>
* @param int& nPriority<BR>
*         O: 発生中アラームで最も高い優先度<BR>
* @param int& nChangePage<BR>
*         O: 切り替える画面番号<BR>
* @param int nPriority0<BR>
*         I: 基準となる最も低い優先度<BR>
* @return int  0：無処理 1：一番高い優先度更新 2:画面用優先度更新 3:両方更新<BR>
*
* @see		AlmCheck()<BR>
* @note		2008.06.02 [NSV800] 共通処理のため関数化 <BR>
* @todo 1.  2008/07/23 [NSV8001] 画面切換用優先比較は、ｱﾗｰﾑ発生時に行うように変更
* @todo 2.  2017/04/18 [APT16-006]アラームビットのONとOFFが同時に発生したときに画面切り換えされない。
*/
// todo 2. 2017/04/18 [APT16-006] アラームビットのONとOFFが同時に発生したときに画面切り換えされない。
static void CheckAlmAutoChangePage( void* pHandle, PPANEL_ALARM_ITEM_RUN pItem, PPANEL_ALARM_RUN pAlarm, 
								  PANEL_ALARM_PARAMETER* uPara, int i, BOOL fChanged, 
								  int& nPriority, int& nChangePage ){
	// 画面自動切換え
	if( IsAlmCheckChanged( pHandle, pItem, pAlarm, i ) ){
		/* ONしているアラームの最も優先度の高い画面切り換えを実施 */
		if(pItem->wPriority < nPriority){	/* 高い優先度の方を優先 */
			if(uPara->nPageChangeType==1 && !fChanged){
				;	/*  uPara.nPageChangeTypeは常に０なので意味なし！！！ */
			}else{
				nPriority = pItem->wPriority;
				nChangePage = pItem->wPage;
			}
		}
	}
}

/////////////////////////////////////////////////////////////////////////////
/**
* ChangeAlmSyncContentsの説明<BR>
* 優先度および画面番号から切り替えアドレスにコンテンツの切り替え番号をセットし、
* アラームに連動した対象のコンテンツを切り替える。<BR>
* 画面を切り替える場合、切り替え先の画面のコンテンツ番号を取得する。
*
* @param void  *pHandle <BR>
*         I: 部品ハンドルのポインタ<BR>
* @param int nChangeContents <BR>
*         I: 変更するコンテンツ番号<BR>
* @param int nPriority<BR>
*         I: 発生中アラームで最も高い優先度<BR>
* @param int nPriorityC<BR>
*         I: コンテンツ連動のあるアラームの最も高い優先度<BR>
* @param int nPryContents<BR>
*         I: 現在コンテンツ番号<BR>
* @param int nContChgPage<BR>
*         I: コンテンツ用の現在表示画面番号<BR>
* @param int nPryChgPage<BR>
*         I: アラーム用の現在表示画面番号<BR>
* @param WORD wCrntPage<BR>
*         I: 現在表示中の画面番号（０～３９９９）<BR>
* @return void <BR>
*
* @see		AlmCheck()<BR>
* @note		2008.06.02 [NSV800] 関数化 <BR>
*/
static void	ChangeAlmSyncContents( void* pHandle, int nChangeContents, int nPriority, int nPriorityC, 
								  int nPryContents, int nContChgPage, int nPryChgPage, WORD& wCrntPage )
{
	ADDRESS_NUM addrContents	= {0};
	BOOL bRet					= FALSE;
	WORD wAlarmContents			= 0;
	WORD wChgPage				= ( WORD )nContChgPage;
	
	// アラームの優先度がコンテンツのアラームより高い場合
	if( nPriority < nPriorityC ){
		if( nChangeContents == -2 ){
			//優先順位が高いものが解除された場合、発生中アラームチェック
			if( nPryContents != -1 ){
				//発生中アラームのコンテンツ表示
				nChangeContents = nPryContents;
				nContChgPage = nPryChgPage;
			}
		}
		
		bRet = IPSSGetContentsInfo4Alarm(pHandle, nContChgPage >= 0 ? &wChgPage : &wCrntPage, 
			&wAlarmContents, &addrContents);
		
		if( bRet ){
			WORD	wChgContents = (WORD)nChangeContents;
			IPSSSetMemData(pHandle, &addrContents, nChangeContents == -2 ? &wAlarmContents : &wChgContents, 
				1, 0, CHECK_CHANNEL, false );
		}
		// コンテンツのアラームの優先度が高い場合
	}else{
		bRet = IPSSGetContentsInfo4Alarm(pHandle, nContChgPage >= 0 ? &wChgPage : &wCrntPage, 
			&wAlarmContents, &addrContents);
		
		if( bRet ){
			WORD	wChgContents = (WORD)nPryContents;
			IPSSSetMemData(pHandle, &addrContents, nPryContents == -1 ? &wAlarmContents : &wChgContents, 
				1, 0, CHECK_CHANNEL, false );
		}
	}
}

/////////////////////////////////////////////////////////////////////////////
/**
 ①高速化設定時
 高速化設定かを確認し、高速化設定の場合はTrenProcによるモニタ値の取得を行う。
 RUN側は付属情報のモニタが受信できるまで、Validフラグを見てチェックを行う。
 ValidフラグがONするまではRUN側の監視処理は行わない。

 ②高速化設定でない場合
 RUNはモニタ値の取得を行い、 RUN側は付属情報のモニタが受信できるまで、Validフラグを見てチェックを行う。
 Validフラグのチェック完了後、モニタフラグをONする。
 TrendProc側は何もしない。
						
 @param pHandle
         I: 部品ハンドルのポインタ\n
 @param pAlarm
         I: アラーム情報へのポインタ\n
 @param nChgMode
         I: 高速化設定モード
 @param nMode
         I: アクセスしているプロセス（0：TrendProc 1：RUN）
 @param bMonitor
         O: モニタするかどうかのフラグ

 @return bool true/false AlmCheck終了/AlmCheck継続

 @note	2012.01.20 新規作成 高速化設定時に付属情報のCSV保存の値がおかしくなることがある。
*/
static bool CheckAlarmHighSpeedMode( void* pHandle, PPANEL_ALARM_RUN pAlarm, short nChgMode, short nMode, BOOL& bMonitor )
{
	int i = 0;
	PPANEL_ALARM_ITEM_RUN pItem = NULL;
	
	/* 画面切換えモードを確認します。 */
	if( nChgMode == SCREEN_CHANGE_HIGH )
	{	/* 高速切換モードの場合（アラームをTrendで登録）	*/
		/*  Trend側：モニタ値反映	*/
		/*  ラン側：通常監視のみ	*/
		if( nMode == 0 )
		{	/* Trend側 */
			/* アラームモニタ登録 */
//==============================================================================
//NSV3 porting : changes made for alaram monitor registration method planio 453
//==============================================================================
#ifdef _LINUX
	pItem=((PPANEL_ALARM_ITEM_RUN )GETPTR_ADDR(pAlarm,offset_pItem));
#else
	pItem = &pAlarm->pItem[0];
#endif/* _LINUX */

			for( i = 0; i < pAlarm->lItemNum; i++, pItem++ ){
				if( pItem->addressAlarm.nType == 0 ){
					continue;									//	設定なし
				}
				IPSSSetNumrData( pHandle, &pItem->addressAlarm, &pItem->numrAlarm, 0 );
			}
			
			/* 付属情報モニタ */
			for( i = 0; i < 3; i++ ){
				if( pAlarm->addrOpt[i].nType == 0 ){
					continue;
				}
				IPSSSetNumrData( pHandle, &pAlarm->addrOpt[i], &pAlarm->numrOpt[i], 0 );				
			}
			
			/* この関数を抜けた後の処理はRUNの処理なので処理不要 */
			return true;
			
		}else
		{	/* ラン側 */
			// TrendProcでモニタしているアドレスが受信完了しているかCheck
			/* 付属情報 */
			for( i = 0; i < 3; i++ ){
				if( pAlarm->addrOpt[i].nType == 0 ){
					continue;
				}
				if( !IPSSIsNumrValid( &pAlarm->numrOpt[i] ) )
				{	/* Validフラグがまだ立っていなかった場合 */
					/* この関数を抜けた後の処理を中断し登録を行わない→タイマでリトライ */
					return true;
				}
			}
			
			/* 監視を行うフラグを立てない（参照型引数で呼び出し元に値を返す） */
			bMonitor = FALSE;
			/* Validフラグが立っていれば、この関数以降の処理を継続し、アラームモニタ登録を行う。 */
			return false;
		}
		
	}else
	{	/* 通常モードの場合（アラームをRUNで登録）	*/
		/*  Trend側：無処理→Trendは終了	*/
		/*  ラン側　：モニタ値反映＆監視	*/

		if( nMode == 0 )
		{	/* Trend側 */
			/* この関数以降の処理はRUNの処理のため、中断する。 */
			return true;
		}else
		{	/* ラン側 */
			/* 監視を行うフラグを立てる（参照型引数で呼び出し元に値を返す） */
			// モニタしているアドレスが受信完了しているかCheck
			/* 付属情報 */
			for( i = 0; i < 3; i++ ){
				if( pAlarm->addrOpt[i].nType == 0 ){
					continue;
				}

				IPSSSetNumrData( pHandle, &pAlarm->addrOpt[i], &pAlarm->numrOpt[i], 0 );

				if( !IPSSIsNumrValid( &pAlarm->numrOpt[i] ) ){
					return true;
				}
			}
			
			bMonitor = TRUE;
			/* この関数以降の処理を継続しアラームモニタを行う */
			return false;
		}
	}
	return false;
}

/////////////////////////////////////////////////////////////////////////////
/**
* AlmCheckの説明
* アラームデータの確認を行う関数です。\n
* @param void  *pHandle \n
*         I: 部品ハンドルのポインタ\n
* @param time_t *fTime \n
*         I: 現在の時間\n
* @param WORD wCrntPage\n
*         I: 現在表示中の画面番号（０～３９９９）\n
* @return void \n
*
* @see PNLUserTimerProc()\n
* @note NSV50:立上がり／立下り検知パターンに対応する。\n
* @note NSV70:[NSJ]トラブルシュータ画面への切り換えに対応\n
* @todo 1. 2004.05.24 [APT03-089] ﾚﾍﾞﾙ検知が立ち上がりﾄﾘｶﾞになる不具合対応する。\n
* @todo 2. 2008.03.14 [NSV800] バージョン7以下でアラームのトリガが同時に立つと自動画面切り替えが実行されない。
* @todo 3.	2008.06.02 [NSV800] V7のプロジェクトででﾄﾘｶﾞが同時に立つと自動画面切り替えが実行されない。
* @todo 4.	2008.07.23 [NSV8001] アラーム発生時、2回目以降のコンテンツが切り換わらない。
* @todo 5.	2008.08.07 [NSV8002]$SW40でのｱﾗｰﾑｸﾘｱｵﾌﾟｼｮﾝ追加で削除されたﾃﾞｰﾀで、発生時に削除ﾌﾗｸﾞOFFする
* @todo 6.	2012.01.20 [APT11-054]画面切換高速化モード時、アラームの履歴csv保存で期待していない値が保存される
* @todo 7.	2017.03.27 [APT16-006]アラームビットのONとOFFが同時に発生したときに画面切り換えされない。
* @todo 8.	2017.04.18 [APT16-006]アラームビットのONとOFFが同時に発生したときに画面切り換えされない。
* @todo 9.	2017.06.04 [APT16-006]アラームビットのONとOFFが同時に発生したときに画面切り換えされない。
*/
#ifdef FILETIME_VERSTION
DllExport void AlmCheck(void *pHandle,FILETIME *fTime,WORD wCrntPage, short nMode)
#else
DllExport void AlmCheck(void *pHandle,time_t *fTime,WORD wCrntPage, short nMode)
#endif
{
	PPANEL_ALARM_RUN pAlarm = (PPANEL_ALARM_RUN)IPSSGetAlarmData(pHandle);
	PPANEL_ALARM_ITEM_RUN pItem = NULL;
	PPANEL_ALARM_DATA pData = NULL;
	/* todo 8.[APT16-006]アラームビットのONとOFFが同時に発生したときに画面切り換えされない。*/
	int i,j,nChangePage,nPriority,nContPriority,nIndex,nChangeContents;
	int nContChgPage = 0,  nPryChgPage = 0;
	int nPriorityC = 10000, nPryContents = -1;
	SYSTEMTIME stComp = {0}, stAlmTime = {0};
#ifdef FILETIME_VERSTION
	FILETIME ftLocal;
#endif
	BOOL fChanged,bAddHistory;
#ifdef _LINUX
	WORD ulVal = 0;
#else /*LINUX*/
	ULONG ulVal = 0;
#endif /*LINUX*/
	long lAdrCB = 0, lAdrCW = 0;
	int nPC = 0;
	PANEL_ALARM_PARAMETER uPara = {0};
	BOOL bSomeChanged,bSome4AlmHistChanged,bSome4EvHistChanged,bFound;
	WORD wCheckFlag = 0;
	short	sRet = 0;				/* 関数戻り値	*/
	WORD	wNum = 0;				/* WORDバッファ	*/
	
	PPANEL_USER_DLL pudData = (PPANEL_USER_DLL)pHandle;	/* 部品情報ポインタ		*/
	PPANEL_RUN_GLOBAL pprgGlobal = pudData->getprgGlobal();	/* ラングローバル構造体	*/
	
	// 画面切換高速化モードのチェック
	void* pDataBuf = ( void* )pprgGlobal;
	short nChgMode = PNLGetScreenChgMode( pDataBuf );
	
	//最前面の画面情報取得
	PPANEL_RUN_WINDOW	pprwGlobal = NULL;
	HWND				hWnd = NULL;
#ifdef _LINUX
	
	// バージョン情報の取得
	const WORD wVersion = IPSSGetVersionInfo( pHandle );
	
	pprwGlobal = pprgGlobal->getrunwindow();
#else
	pprwGlobal = pprgGlobal->pprwGlobal;
#endif
	if (!pprwGlobal) {
		return;
	}
	/// 最前面のｳｨﾝﾄﾞｳﾊﾝﾄﾞﾙ取得
#ifdef _LINUX
	// 2007.07.18 画面切換高速化モードの場合にはウインドウの確認は必要ない。
	// ランがアラームを監視する場合のみ必要。
	if( nMode == 1 ){
//================================================================
// [NSv3 Porting] Resolved Plano-401
//================================================================
#ifndef _LINUX
		hWnd = GetWindow(pprwGlobal->getwnd(), GW_CHILD);
#else
		hWnd = GetForegroundWindow();
#endif/*_LINUX*/

		if (!hWnd) {
			return;
		}
		
		for(i = 0; i < pprgGlobal->getmaxopen(); i++){
			if( pprgGlobal->getchildrunwindow(i) && 
				pprgGlobal->getchildrunwindow(i)->getwnd()->win == hWnd->win) {
				pprwGlobal = pprgGlobal->getchildrunwindow(i);		// 該当PPRWGLOBAL構造体のﾎﾟｲﾝﾀを取得
				break;
			}
		}
	}
#else
	/// TEST-RUNは、ﾎﾟｯﾌﾟｱｯﾌﾟｳｨﾝﾄﾞｳとしてCreateしているためGetWindow関数使えない...
	hWnd = GetForegroundWindow();		// 最前面のｳｨﾝﾄﾞｳﾊﾝﾄﾞﾙ取得
	if (hWnd) {
		BOOL	bFind = FALSE;
		for (i = pprgGlobal->nMaxOpen - 1; i >= 0; i--) {
			if (pprgGlobal->pprwGlobalTb[i] && 
				pprgGlobal->pprwGlobalTb[i]->hWnd == hWnd) {
				bFind=TRUE;
				break;
			}
		}
		if(!bFind) {
			hWnd = NULL;
		}
	}
	if (!hWnd) {
		/// 見つからない場合は、ﾃｰﾌﾞﾙ最後のもので存在する画面のﾊﾝﾄﾞﾙを返す
		for (i = pprgGlobal->nMaxOpen - 1; i >= 0; i--) {
			if (pprgGlobal->pprwGlobalTb[i]) {
				hWnd = pprgGlobal->pprwGlobalTb[i]->hWnd;
				break;
			}
		}
		if (!hWnd) {
			return;				// それでも見つからない
		}
	}
	for(i = 0; i < pprgGlobal->nMaxOpen; i++){
		if( pprgGlobal->pprwGlobalTb[i] && 
			pprgGlobal->pprwGlobalTb[i]->hWnd == hWnd) {
			pprwGlobal = pprgGlobal->pprwGlobalTb[i];
			break;
		}
	}
#endif
	
	if(pAlarm == NULL) return;
	if(pAlarm->lItemNum <= 0) return;
	if(!pAlarm->pItem) return;
	IPSSGetSystemAddress(pHandle,&lAdrCB,&lAdrCW);
	
	/* todo 2.[NSV670]画面切換高速化対応  */
	/*				　画面切換高速モードか確認する  */
	short nRefresh;
	BOOL bMonitor = TRUE;
	
	// todo 6. TrendProcとRUNの処理を関数化し、付属情報のValidチェックを追加
	if( CheckAlarmHighSpeedMode( pHandle, pAlarm, nChgMode, nMode, bMonitor ) ){
		return;
	}
	
	/* 2000.10.13 s.nakamura 
	アラーム・イベント自動画面切替え条件 は、NS-D パラメータ設定での
	設定を有効にする。	*/
	uPara.nPageChangeType = pprgGlobal->getprojectdata()->cSystemCB[PANEL_SYSCB_ALARM_PAGE];
	
	nChangePage = -1;
	nChangeContents = -1;
	nContChgPage = -1;
	nPryChgPage = -1;
	nPriority = 10000;
	/* todo 8.[APT16-006]アラームビットのONとOFFが同時に発生したときに画面切り換えされない。*/
	nContPriority = 10000;
	nPriorityC = 10000;
	nPryContents = -1;
	//比較する日付に最も古い日時設定
	stComp.wYear = 1900;
	stComp.wMonth = 1;
	stComp.wDay = 1;
//==============================================================================
//NSV3 porting : changes made for alaram monitor registration method planio 453
//==============================================================================
#ifdef _LINUX
	pItem=((PPANEL_ALARM_ITEM_RUN )GETPTR_ADDR(pAlarm,offset_pItem));
#else
	pItem = &pAlarm->pItem[0];
#endif

	bSomeChanged = FALSE;
	bSome4AlmHistChanged = FALSE;
	bSome4EvHistChanged = FALSE;
	for(i=0;i<pAlarm->lItemNum;i++,pItem++){
		if ( pItem->addressAlarm.nType == 0 ){
			continue;									//	設定なし
		}
		
		fChanged = FALSE;
		/* todo 2.[NSV670]画面切換高速化対応								*/
		/*		  ラン側でモニタする場合は，ここでモニタ値反映＆監視を実施	*/
		if( bMonitor ){
			nRefresh = IPSSSetNumrData(pHandle,&pItem->addressAlarm,&pItem->numrAlarm, 0);
		}else{
			nRefresh = 1;
		}
		if( nRefresh ){
			/* data changed */
			ulVal = 0;
			if( IPSSIsNumrData(&pItem->numrAlarm, &ulVal) <= 0 ) {	/* get current data */
				continue;									//	設定なし
			}
			ulVal &= 1;
			if(pItem->nFirst){	/* ロード後初めて */
				pItem->nFirst = 0;
				// APT01-168 履歴データロード時に初期化するため以下の処理を削除 2002.10.22 T.Shimizu */
				// 2004-04-27	$SWのBCD／バイナリ対応
				wNum = pAlarm->nAlarmCnt[0]+pAlarm->nAlarmCnt[1];
				PNLCnvSWBcdBin(pprgGlobal, TYPE_ALARM, CNVTYPE_BIN2BCD, &wNum);
				IPSSVsmSetCWWord(pHandle,lAdrCW+PANEL_SYSCW_ALARM_CNT, wNum,nPC);
			}
			if(pItem->nLast != ulVal){		/* 前と違う */
				fChanged = TRUE;
				bSomeChanged = TRUE;			/* 何か変化した */
				/* ON/OFF alarm macro */
				/* 2003.05.29 NSV5.0 検知ﾊﾟﾀｰﾝでｱﾗｰﾑ発生／解除時のﾏｸﾛを実行させる */
				if(GetAlarmStatus(pHandle,ulVal,pAlarm,i)==1){
					// 2004-04-27	$SWのBCD／バイナリ対応
					wNum = i + 1;
					PNLCnvSWBcdBin(pprgGlobal, TYPE_ALARM, CNVTYPE_BIN2BCD, &wNum);
					IPSSVsmSetCWWord(pHandle, lAdrCW + PANEL_SYSCW_ALARM_ON, wNum,nPC);
					IPSSCallMacroProgram(pHandle,NULL,-1,-1,IPSS_MACRO_PROJECT_ALARMON,NULL);
				} else {
					// 2004-04-27	$SWのBCD／バイナリ対応
					wNum = i + 1;
					PNLCnvSWBcdBin(pprgGlobal, TYPE_ALARM, CNVTYPE_BIN2BCD, &wNum);
					IPSSVsmSetCWWord(pHandle, lAdrCW + PANEL_SYSCW_ALARM_OFF, wNum,nPC);
					IPSSCallMacroProgram(pHandle,NULL,-1,-1,IPSS_MACRO_PROJECT_ALARMOFF,NULL);
				}
				pItem->nLast = (unsigned short)ulVal;
				nIndex = (pItem->nClass==EVENT_CLASS_NO)? 1:0;
				wCheckFlag = (pItem->nClass==EVENT_CLASS_NO)? EVENT_DATA_RINGED:ALARM_DATA_RINGED;
				/* 2004.07.13 NSV6 保存領域がNULL(履歴保存数0)の時は保存処理しない */
				if(pItem->nSave && (pAlarm->pData[nIndex] != NULL)){
					if(nIndex)
						bSome4EvHistChanged = TRUE;			/* 何か変化した */
					else
						bSome4AlmHistChanged = TRUE;			/* 何か変化した */
					/* Alarm history buffer へデータを登録する */
					/* 2003.05.29 NSV5 検知ﾊﾟﾀｰﾝにより解除の時は発生のデータへ解除時間をセットする */
					if(GetAlarmStatus(pHandle,ulVal,pAlarm,i)==0){
						/* OFF の時はONのデータへOFF時間をセットする */
						bFound = FALSE;
						for(j=pAlarm->nHeadAlarm[nIndex];j>=0;j--){
							if(pAlarm->pData[nIndex][j].wID == i){
								
								/* APT20CB-079 リング無しでOFF時間が既に入っていたら保存しない 2002.04.12 T.Shimizu */
#ifdef FILETIME_VERSTION
								if( (pAlarm->pData[nIndex][j].fTimeOff.dwHighDateTime!=0) &&
#else
									if( (pAlarm->pData[nIndex][j].fTimeOff!=0) &&
#endif
										((pAlarm->wFlag & ALARM_RING) == 0)    ){
										break;
									} 
									
									bFound = TRUE;
#ifdef FILETIME_VERSTION
									memcpy(&pAlarm->pData[nIndex][j].fTimeOff,fTime,sizeof(FILETIME));	/* 解除時刻 */
#else
									memcpy(&pAlarm->pData[nIndex][j].fTimeOff,fTime,sizeof(time_t));	/* 解除時刻 */
#endif
									pAlarm->pData[nIndex][j].nOnOff = 0;
									/* 履歴に残す場合にも自動削除を行なう→削除フラグをセット 2002.10.23 T.Shimizu */
									if(pItem->nAutoDel){
										pAlarm->pData[nIndex][j].nDelItem = 1;
									}
#ifdef _LINUX
									AlmMemorySave(pHandle,nIndex,j,FALSE);		// SRAM($L)へsave
#endif
									break;
							}
						}
						if(!bFound && (pAlarm->wFlag & wCheckFlag)){
							for(j=pAlarm->nMaxAlarm[nIndex]-1;j>pAlarm->nHeadAlarm[nIndex];j--){
								if(pAlarm->pData[nIndex][j].wID == i){
									bFound = TRUE;
#ifdef FILETIME_VERSTION
									memcpy(&pAlarm->pData[nIndex][j].fTimeOff,fTime,sizeof(FILETIME));	/* 解除時刻 */
#else
									memcpy(&pAlarm->pData[nIndex][j].fTimeOff,fTime,sizeof(time_t));	/* 解除時刻 */
#endif
									pAlarm->pData[nIndex][j].nOnOff = 0;
									/* 履歴に残す場合にも自動削除を行なう→削除フラグをセット 2002.10.23 T.Shimizu */
									/* Ver5.01D Nikon対応 : ﾘﾝｸﾞしている場合に自動削除が保存できない件対策 */
									if(pItem->nAutoDel){
										pAlarm->pData[nIndex][j].nDelItem = 1;
									}
#ifdef _LINUX
									AlmMemorySave(pHandle,nIndex,j,FALSE);		// SRAM($L)へsave
#endif
									break;
								}
							}
						}
					} else {
						pAlarm->nHeadAlarm[nIndex]++;
						bAddHistory = TRUE;
						if(pAlarm->nHeadAlarm[nIndex] >= pAlarm->nMaxAlarm[nIndex]){	/* データ折り返し */
							if(pAlarm->wFlag & ALARM_RING){
								pAlarm->nHeadAlarm[nIndex] = 0;
								pAlarm->wFlag |= wCheckFlag;
							} else {
								bAddHistory = FALSE;
								pAlarm->nHeadAlarm[nIndex] = pAlarm->nMaxAlarm[nIndex]-1;
							}
						}
						if(bAddHistory){
							pData = &pAlarm->pData[nIndex][pAlarm->nHeadAlarm[nIndex]];
							memset(pData,0,sizeof(PANEL_ALARM_DATA));
							pData->wID = i;		/* i番目のアラーム */
#ifdef FILETIME_VERSTION
							memcpy(&pData->fTimeOn,fTime,sizeof(FILETIME));	/* 発生時刻 */
#else
							memcpy(&pData->fTimeOn,fTime,sizeof(time_t));	/* 発生時刻 */
#endif
							pData->nOnOff = 1;
							pData->ulOnCnt = pItem->ulOnCnt+1;
							
							for(j=0;j<3;j++){
								if(pAlarm->addrOpt[j].nType == 0){
									continue;
								}
								if( nChgMode != SCREEN_CHANGE_HIGH && nMode == 1 ){									
									IPSSSetNumrData(pHandle,&pAlarm->addrOpt[j],&pAlarm->numrOpt[j], 0);
								}
								memcpy(&pData->dOpt[j],&pAlarm->numrOpt[j],sizeof(NUM_NUM));								
								// 2004-04-27	$SWのBCD／バイナリ対応
								PNLCnvIndirectBcdBin(pprgGlobal, TYPE_ALARMOPT, CNVTYPE_BCD2BIN, &pData->dOpt[j]);								
							}
#ifdef _LINUX
							AlmMemorySave(pHandle,nIndex,pAlarm->nHeadAlarm[nIndex],TRUE);		// SRAM($L)へsave
#endif
						}
					}
				}
				/// 2003.05.29 NSV5 検知ﾊﾟﾀｰﾝでｱﾗｰﾑ発生・解除ﾃﾞｰﾀをｾｯﾄする
				if(GetAlarmStatus(pHandle,ulVal,pAlarm,i)==1){	/* アラーム発生 */
					
					pItem->ulOnCnt++;
					pItem->nConfirmed = 0;
					pItem->nDeleted = 0;
					/*todo 5. [NSV8002]追加ｸﾘｱｵﾌﾟｼｮﾝで削除されたﾃﾞｰﾀの削除ﾌﾗｸﾞOFF*/
					pItem->nClear = 0;
					pAlarm->nAlarmCnt[nIndex]++;

#ifdef FILETIME_VERSTION
					memcpy(&pItem->fTimeOn,fTime,sizeof(FILETIME));
					memset(&pItem->fTimeOff,0,sizeof(FILETIME));
					memset(&pItem->fTimeConfirm,0,sizeof(FILETIME));
#else
					memcpy(&pItem->fTimeOn,fTime,sizeof(time_t));
					memset(&pItem->fTimeOff,0,sizeof(time_t));
					memset(&pItem->fTimeConfirm,0,sizeof(time_t));
#endif
					for(j=0;j<3;j++){
						if(pAlarm->addrOpt[j].nType == 0){
							continue;
						}
						if( nChgMode != SCREEN_CHANGE_HIGH && nMode == 1 ){
							IPSSSetNumrData(pHandle,&pAlarm->addrOpt[j],&pAlarm->numrOpt[j], 0);
						}
						memcpy(&pItem->dOpt[j],&pAlarm->numrOpt[j],sizeof(NUM_NUM));						
						PNLCnvIndirectBcdBin(pprgGlobal, TYPE_ALARMOPT, CNVTYPE_BCD2BIN, &pItem->dOpt[j]);						
					}
					// 2006.05.10	画面切換が立ち上がりでない件修正
					// todo 2. プロジェクトバージョン7以上で無いとpItemV8の領域が無い
					// todo 3. V5以上の画面自動切換えとアラーム優先度のチェック
					// 画面自動切換え
					int nUpdateFlag = 0;	/* todo 8.[APT16-006]アラームビットのONとOFFが同時に発生したときに画面切り換えされない。*/
					if( IsAlmV5AutoPageChange( wVersion, pItem ) ){
						CheckAlmAutoChangePage( pHandle, pItem, pAlarm, &uPara, i, fChanged, 
							nPriority, nChangePage );
						
					}
					
					// todo 3. コンテンツ自動切り替え
					if( IsAlmV7AutoContentsChange( wVersion, pAlarm, i ) ){
						if( IsAlmCheckChanged( pHandle, pItem, pAlarm, i ) ){
							/* ONしているアラームの最も優先度の高い画面切り換えを実施 */
							// todo 4. 発生中ｱﾗｰﾑのｺﾝﾃﾝﾂに切り換えられるようにnPriorityと比較するように修正
							/* todo 8.[APT16-006]アラームビットのONとOFFが同時に発生したときに画面切り換えされない。*/
							if( pItem->wPriority < nContPriority )	/* 高い優先度の方を優先 */
							{
								if( uPara.nPageChangeType==1 && !fChanged ){
										;	/*  uPara.nPageChangeTypeは常に０なので意味なし！！！ */
								}else{
									nContPriority = pItem->wPriority;
									nChangeContents = pAlarm->pItemV700[i].wContents;
									if( nChangePage >= 0 )
									{
										nContChgPage = (int)pItem->wPage;
									}
								}
							}
						}
						
					}
					
				} else {	/* アラーム解除 */
					pAlarm->nAlarmCnt[nIndex]--;
#ifdef FILETIME_VERSTION
					memcpy(&pItem->fTimeOff,fTime,sizeof(FILETIME));
					if(pItem->nAutoDel){		/* 自動削除 */
						memset(&pItem->fTimeOn,0,sizeof(FILETIME));
					}
#else
					/* 解除時間セット */
					memcpy(&pItem->fTimeOff,fTime,sizeof(time_t));
					/* 自動削除 */
					if(pItem->nAutoDel){
						/* 自動削除時は削除フラグをONする 2002.10.23 T.Shimizu */
						pItem->nDeleted = 1;
						pItem->nConfirmed = 0;
						
					}
#endif
					/* todo 8.[APT16-006]アラームビットのONとOFFが同時に発生したときに画面切り換えされない。*/
					if(pItem->wPriority < nContPriority){	/* 高い優先度の方を優先 */
						if(uPara.nPageChangeType==1 && !fChanged)
							;	/* 変化したときのみ有効 */
						else {
							/* todo 9.[APT16-006]アラームビットのONとOFFが同時に発生したときに画面切り換えされない。*/
							if( IsAlmV7AutoContentsChange( wVersion, pAlarm, i ) ){
								nChangeContents = -2;
								nContChgPage = (int)pprwGlobal->getcrntpage();
							}
						}
					}
				}
				/* 現在の発生件数を書く */
				/* SW18にアラームとイベントの合計を書くように修正 2000.10.3 s.nakamura	*/
				// 2004-04-27	$SWのBCD／バイナリ対応
				wNum = pAlarm->nAlarmCnt[0]+pAlarm->nAlarmCnt[1];
				PNLCnvSWBcdBin(pprgGlobal, TYPE_ALARM, CNVTYPE_BIN2BCD, &wNum);
				IPSSVsmSetCWWord(pHandle,lAdrCW+PANEL_SYSCW_ALARM_CNT, wNum,nPC);
			}
		}
		
		
		// todo 3. V5以下の画面自動切換えとアラーム優先度のチェック
		if( IsAlmUnderV5AutoPageChange( wVersion, pItem ) ){
			/* todo 8.[APT16-006]アラームビットのONとOFFが同時に発生したときに画面切り換えされない。*/
			CheckAlmAutoChangePage( pHandle, pItem, pAlarm, &uPara, i, fChanged, 
				nPriority, nChangePage );
		}
		
		// todo 3. 発生中アラーム・イベントの優先順位を比較
		if( IsAlmV7AutoContentsChange( wVersion, pAlarm, i ) ) {
			if(IsAlmCheckChanged( pHandle, pItem, pAlarm, i ) ){
				/* ONしているアラームの最も優先度の高いコンテンツ切り換えを実施 */
				if (pItem->wPriority < nPriorityC) {	/* 高い優先度の方を優先 */
					nPriorityC = pItem->wPriority;
					nPryContents = pAlarm->pItemV700[i].wContents;
					nPryChgPage = (int)pprwGlobal->getcrntpage();
					
					// ループでアラームをチェックしているため時間をここで保持しておく
					// 優先度の最も高いアラームの時間の保持
#ifdef FILETIME_VERSTION
					FileTimeToLocalFileTime(&pItem->fTimeOn, &ftLocal);
					FileTimeToSystemTime(&ftLocal, &stComp); 
#else
					IPSSTimeToSystemTime(&pItem->fTimeOn, &stComp);
#endif
				}else {
					if (pItem->wPriority == nPriorityC) {
						//アラーム発生日時取得
#ifdef FILETIME_VERSTION
						FileTimeToLocalFileTime(&pItem->fTimeOn, &ftLocal);
						FileTimeToSystemTime(&ftLocal, &stAlmTime); 
#else
						IPSSTimeToSystemTime(&pItem->fTimeOn, &stAlmTime);
#endif
						// 優先度の最も高いアラームの発生時間との日時比較
						if (CompareSystemTime(&stComp, &stAlmTime) > 0) {
							nPryContents = pAlarm->pItemV700[i].wContents;
							nPryChgPage = (int)pprwGlobal->getcrntpage();
							memcpy(&stComp, &stAlmTime, sizeof(SYSTEMTIME)); 
						}
					}
				}
			}
		}
		}
		if(bSomeChanged){
			pAlarm->wFlag |= ALARMS_CHANGED;			/* 何か変化した */
		} else if(pAlarm->wFlag & ALARMS_PARTS_GET){
			pAlarm->wFlag &= ~(ALARMS_CHANGED+ALARMS_PARTS_GET);	/* 何も変化せず */
		}
		if(bSome4AlmHistChanged){
			pAlarm->wFlag |= ALARMH_CHANGED;			/* 何か変化した */
		} else if(pAlarm->wFlag & ALARMH_PARTS_GET){
			pAlarm->wFlag &= ~(ALARMH_CHANGED+ALARMH_PARTS_GET);	/* 何も変化せず */
		}
		if(bSome4EvHistChanged){
			pAlarm->wFlag |= EVENTH_CHANGED;			/* 何か変化した */
		} else if(pAlarm->wFlag & EVENTH_PARTS_GET){
			pAlarm->wFlag &= ~(EVENTH_CHANGED+EVENTH_PARTS_GET);	/* 何も変化せず */
		}
		
		// todo 2. コンテンツ切り替え処理関数化
		if( nChangeContents != -1 ){
			/* todo 8.[APT16-006]アラームビットのONとOFFが同時に発生したときに画面切り換えされない。*/
			ChangeAlmSyncContents( pHandle, nChangeContents, nContPriority, nPriorityC, nPryContents, 
				nContChgPage, nPryChgPage, wCrntPage );
		}
		/* todo 8.[APT16-006]アラームビットのONとOFFが同時に発生したときに画面切り換えされない。*/
		if( nChangePage >= 0 && wCrntPage != nChangePage ){		/* 現在と違うページ */
			if( IPSSIsSystemMenu(pHandle, nChangePage) ){
				IPSSPnlCommandButton(pHandle,0,nChangePage);	// [NSV7]ｼｽﾃﾑ画面への切り換えは必ずﾍﾞｰｽ画面
			}else{
				IPSSPnlCommandButton(pHandle,8,nChangePage);	// 00.7.29 popup が開いていれば何もしない
			}
		}
}

/////////////////////////////////////////////////////////////////////////////
#ifdef _LINUX
/*
// MODULE   : AlmMemorySave
// ABSTRACT : 内部メモリーへ履歴をとる
// FUNCTION :
// NOTE     : 
// RETURN   : 0:OK -1:NG
//	          
// CREATE   : 00-09-28    K.Konomi
// UPDATE   : none
*/
int AlmMemorySave(void *pHandle,				/* (i) handle */
				  int nIndex,				/* (i) 0:alarm 1:event */
				  int nOffset,				/* (i) >=0 指定recordのみ -1:headerのみ -2:全部 */
				  int bHeaderSave)			/* (i) 0:header saveしない 1:header saveする */
{
	PANEL_ALARM_LOGHEADER head;
	int i,j,cnt;
	WORD wCheckFlag;
	PPANEL_ALARM_RUN pAlarm = (PPANEL_ALARM_RUN)IPSSGetAlarmData(pHandle);
	/* $L書込み情報更新 */
	ULONG ulTop, ulMax;
	
	if(pAlarm == NULL) return(-1);
	
	ASSERT(0);
	PNLInfoSRAM_L(pHandle, LALARM_LOG_NO, &ulTop, &ulMax, 0);
	
	memset(&head,0,sizeof(head));
	head.lOneRecordSize = sizeof(PANEL_ALARM_DATA);
	for(j=2;j>=0;j--){		/* 付属情報が設定されてないときはｾｰﾌﾞしない */
		if(pAlarm->addrOpt[j].nType != 0) break;
		head.lOneRecordSize -= sizeof(NUM_NUM);
	}
	if(nIndex == 1){	// event dataの時
		if(pAlarm->nMaxAlarm[0] > 0){
			ulTop += (sizeof(PANEL_ALARM_LOGHEADER)+pAlarm->nMaxAlarm[0]*head.lOneRecordSize)/sizeof(short);
		}
	}
	wCheckFlag = (nIndex==0)? ALARM_DATA_RINGED:EVENT_DATA_RINGED;
	if(bHeaderSave){
		/* Alarm header をセーブする */
		head.wVersion = pAlarm->wVersion;
		if(pAlarm->wFlag & wCheckFlag){
			head.lSize[0] = pAlarm->nMaxAlarm[nIndex];		// アラーム履歴総数
			head.wFlag = 1;
		} else {
			head.lSize[0] = pAlarm->nHeadAlarm[nIndex]+1;	// アラーム履歴総数（折り返してないので最新位置＋１）
			head.wFlag = 0;
		}
		head.lSize[1] = pAlarm->nHeadAlarm[nIndex];		// もっとも新しいアラームの位置
		ASSERT(0);
		if( !VLA_EvntWrite(SMEM_OM_L,ulTop, sizeof(head)/sizeof(short),(PSHORT)&head) ) {
			return -1;
		}
	}
	if(nOffset ==-1) return 0;		// save header only
	
	ulTop += (sizeof(head)/sizeof(short));
	
	if(nOffset == -2){		// save all record
		if(pAlarm->wFlag & wCheckFlag){
			cnt = pAlarm->nMaxAlarm[nIndex];		// アラーム履歴総数
		} else {
			cnt = pAlarm->nHeadAlarm[nIndex]+1;		// アラーム履歴総数（折り返してないので最新位置＋１）
		}
		for(i=0;i<cnt;i++){
			ASSERT(0);
			if( !VLA_EvntWrite(SMEM_OM_L,ulTop, head.lOneRecordSize/sizeof(short),(PSHORT)&pAlarm->pData[nIndex][i]) )
				return -1;
			ulTop += (head.lOneRecordSize/sizeof(short));
		}
		return 0;
	}
	
	ulTop += (nOffset*head.lOneRecordSize)/sizeof(short);
	
	ASSERT(0);
	if( !VLA_EvntWrite(SMEM_OM_L,ulTop, head.lOneRecordSize/sizeof(short),(PSHORT)&pAlarm->pData[nIndex][nOffset]) )
		return -1;
	return(0);
}
#endif /* _LINUX */
