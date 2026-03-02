// ============================================================================
// @(h) DATALOG.cpp 00.10.14 s.nakamura fcloseでエラーを検知するよう修正 
// @(h) DATALOG.cpp 00.10.14 s.nakamura fprintfエラー時にfcloseを追加 
// @(h) DATALOG.cpp 00.10.14 s.nakamura 履歴操作中エラーを$SB47に通知
// @(h) DATALOG.cpp		    ( '00.10.07 T.Shimizu )
// @(h) DATALOG.cpp

// @(s)
//	操作ログ・マクロエラーログ
//
//

// 2000.10.07	[APT]マクロエラー履歴は常にリング形式とする
// 00.10.28 s.nakamura logディレクトリが無ければ作成するよう修正

/* XXX */

#define _OPT_PROTOS
#include "IPSSCommonInclude.h"
#include <PnlDlog.h>
#include <PnlOpelog.h>		/*[NSV720]2008.3.18*/
#include "TagUtl.h"
#include "CFfuncs.h"	// SAKAUE_2002.04.03 T.Shimizu
#include "StructOpeLog.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif
//===============================================================
//[NSV3 Porting]::  USB Support
//===============================================================
#ifdef _LINUX				// NSV3 Porting: USB support
extern int IsUSBDestination(char* str);
#endif
static int DataLogMemorySave(PPANEL_RUN_GLOBAL pprgGlobal,short nType);

#ifdef	_LINUX
extern COMMON_DATA *wincmn;
#endif

#ifdef	 _LINUX
extern int	PNLLDStringFromLDStruct(void *pHandle,	PLOCAL_DEVICE pLocDev, 	_TCHAR *pszString,	WORD nType );
#endif /*_LINUX*/

typedef struct{
	short	nPage;
	short	nID;
	short	nIndex;
}OPE_MES;

typedef struct{
	short	nID;
	int		nSeek;
}OPE_SEEK;

typedef struct{
	char	cMessage[70];
	char	cAddress[30];
}OPE_STRING;

/*[NSV720] 2008.2.15 <<*/
///////////////////////////////////////////////////////////////////////////////////////////////
/**
 * IsSheetPage()
 * シート画面チェック処理を行う関数です。シート画面の場合、画面番号を0～に変更して返す
 * @param int nSrcPage \n
 *         I: 画面番号(0以上:指定画面で検査)
 * @param int nDispPage \n
 *         O: 画面番号(シート画面の場合、0～15/0～31に変更して返す)
 *
 * @return short  0(ﾕｰｻﾞ画面)	  :0～3999\n
 * @return short  1(ｼｰﾄ)		  :4086～4095/4096～4127\n
 * @return short  2(ｼｽﾃﾑ画面)     :4000～4045\n
 * @return short  3(新ｼｽﾃﾑ画面)   :4400～4699\n
 * @return short  4(ﾀｸﾞ照合画面)  :4505\n
 * @return short -1               :異常
 *
 * @note. 2016.03.10 [APT15-021] 操作ログ機能改善対応（シート上部品を区別する）
*/
int WINAPI PNLIsSheetPage ( int nSrcPage, int *pnDispPage )
{
	*pnDispPage=nSrcPage;
	// 既存ｼｽﾃﾑ画面86枚:4000～4085
	if( (nSrcPage>= PAGE_SYSMENU_MIN) && (nSrcPage <= PAGE_SYSMENU_MAX) ){
		/// 既存ｼｽﾃﾑ画面
		return OPE_PAGE_SYSTEM;
#ifndef _LINUX
	// タグ照合用画面
	} else if( nSrcPage == PAGE_FOR_TAG_CHECK ) {
		return OPE_PAGE_TAGCHECK;
#endif //_LINUX
	} else if( (nSrcPage >= PAGE_EXTSYSMENU_MIN) && (nSrcPage <= PAGE_EXTSYSMENU_MAX) ) {
		/// 拡張ｼｽﾃﾑﾒﾆｭｰ画面
		return OPE_PAGE_SYSMENU;
		
	} else if( (nSrcPage >= 0) && (nSrcPage <= PAGE_USER_MAX) ) {
		/// ﾕｰｻﾞ画面(0～3999)
		return OPE_PAGE_NORMAL;
		
	} else if( (nSrcPage >= PAGE_SHEET_MIN) && (nSrcPage <= PAGE_SHEET_MAX) ) {
		/// Ver6.6以下のｼｰﾄ画面(4086～4095)
		*pnDispPage=(PAGE_SHEET_MAX-nSrcPage);
		return OPE_PAGE_SHEET;
		
	} else if( (nSrcPage >= PAGE_EXTSHEET_MIN) && (nSrcPage <= PAGE_EXTSHEET_MAX) ) {
		/// 拡張シート(4096～4127)
		*pnDispPage=(nSrcPage-PAGE_EXTSHEET_MIN);
		return OPE_PAGE_SHEET;
		
	} else {
		return OPE_PAGE_ERROR;
	}
}
/**
 * PNLGetSheetPage()
 * シートNoからシート画面番号を取得する(※メッセージ取得専用)
 * @param int nSheetNo \n
 *         O: 画面番号(1～32)
 *
 * @return short  1(ｼｰﾄ)		  :4096～4127\n
 * @return short -1               :異常
 *
 * @note. 2016.04.08 [APT15-021] 操作ログ機能改善対応（ページとシート両方出力する仕様に変更）
*/
int WINAPI PNLGetSheetPage( int nSheetNo ) 
{	
	if( (nSheetNo > 0) && (nSheetNo <= 32 ) ) {
		/// 拡張シート(4096～4127)
		return (nSheetNo - 1 + PAGE_EXTSHEET_MIN);
	} 
	return -1;
}
///////////////////////////////////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////////
// 機能   : ページ＋IDを比較
// 
// 返り値 :  0 - ページ＋IDが同じ
//           1 - データ１よりデータ２の方がページ＋IDが小さい
//          -1 - データ１よりデータ２の方がページ＋IDが大きい
// 
extern "C" {
static int CompOpeMes(const void *arg1,const void *arg2)
{
#ifdef _LINUX
	ASSERT(arg1 != NULL);
	ASSERT(arg2 != NULL);
#endif
	OPE_MES *s1;
	OPE_MES *s2;
	s1 = (OPE_MES *)arg1;
	s2 = (OPE_MES *)arg2;
	if((ULONG)(s2->nPage * 10000 + s2->nID)  < (ULONG)(s1->nPage * 10000 + s1->nID)) return 1;
	if((ULONG)(s2->nPage * 10000 + s2->nID)  > (ULONG)(s1->nPage * 10000 + s1->nID)) return -1;
	return 0;
}
}

/////////////////////////////////////////////////////////////////////
// 機能   : IDを比較
// 
// 返り値 :  0 - IDが同じ
//           1 - データ１よりデータ２の方がIDが小さい
//          -1 - データ１よりデータ２の方がIDが大きい
// 
extern "C" {
static int CompOpeSeek(const void *arg1,const void *arg2)
{
#ifdef _LINUX
	ASSERT(arg1 != NULL);
	ASSERT(arg2 != NULL);
#endif
	OPE_SEEK *s1;
	OPE_SEEK *s2;
	s1 = (OPE_SEEK *)arg1;
	s2 = (OPE_SEEK *)arg2;
	if((ULONG)(s2->nID)  < (ULONG)(s1->nID)) return 1;
	if((ULONG)(s2->nID)  > (ULONG)(s1->nID)) return -1;
	return 0;
}
}

// MODULE   : PNLInitDataLog
// ABSTRACT : データログ環境の初期化
// FUNCTION : none
// NOTE     : 
// RETURN   : 0:成功
//	          <>0:失敗
// CREATE   : 99-09-25    K.Konomi
// UPDATE   : none
int WINAPI PNLInitDatalog(PPANEL_RUN_GLOBAL pprgGlobal)
{
	PPANEL_OPELOG_DATA pOpelog;
	PPANEL_MERROR_DATA pMerror;
#ifdef _LINUX /* ＄Ｌからデータを取得する 2000.09.10 */
	/* $L書込み情報更新 */
	ULONG					ulTop;
	ULONG					ulMax;
	PANEL_OPELOG_DATA		Opelog;
	PANEL_MERROR_DATA		Merror;
	PANEL_OPELOG_LOGHEADER	Lhead;
	PANEL_MERROR_LOGHEADER	Mhead;

#endif
	PANEL_USER_DLL	pudData;/*2008.2.8*/
	WORD			wVersion;/*2008.2.8*/

	error_code			ec				= 0;							// OS-9ｴﾗｰｺｰﾄﾞ
  	void*				pmod_exec		= NULL;							// 実行ｴﾝﾄﾘ･ｱﾄﾞﾚｽ用
	Mh_com				pmod_head		= NULL;							// ﾓｼﾞｭｰﾙﾍｯﾀﾞ用
    u_int16				attr_rev		= mkattrevs( MA_REENT, 1 );		// ｱﾄﾘﾋﾞｭｰﾄ/ﾘﾋﾞｼﾞｮﾝ用
    u_int16				type_lang		= mktypelang( MT_DATA, ML_ANY );// ﾀｲﾌﾟ/言語を指定及び格納用
	char*				pmname			= PANEL_OPELOG_COMMON_DATA_NAME;// ﾕｰｻﾞ操作ﾛｸﾞ用ﾃﾞｰﾀﾓｼﾞｭｰﾙ名
	PPANEL_OPELOG_DATA	pData			= NULL;
	short			nMax;

	ASSERT(pprgGlobal != NULL);

	/*[NSV720]データモジュール作成・取得*/
	nMax = pprgGlobal->getprojectdata()->pnlSystem.wOpeLogRecord;
	
	if( ( ec = _os_datmod( pmname,
							sizeof( PANEL_OPELOG_DATA ) + sizeof(PANEL_OPELOG_ITEM)*nMax,
							&attr_rev, 
							&type_lang, 
     						( MP_OWNER_READ | MP_OWNER_WRITE ), 
     						( void** )&pmod_exec, 
     						( Mh_data* )&pmod_head ) ) != SUCCESS ){

		/// ｴﾗｰの時は、既にﾃﾞｰﾀ･ﾓｼﾞｭｰﾙがあるので、リンクを行なう
		ec = _os_link(&pmname, &pmod_head, &pmod_exec, &type_lang, &attr_rev);
		if( ec != SUCCESS ) {
			return 1;		/* error */
		}
		pData = ( PPANEL_OPELOG_DATA )pmod_exec;
		pprgGlobal->setOpeLogHead((void*)pmod_head);
	}else{
		/* 作成されたデータモジュールを初期化しておく */		
		pData = ( PPANEL_OPELOG_DATA )pmod_exec;
		memset( pData, 0, sizeof( PANEL_OPELOG_DATA ) + sizeof(PANEL_OPELOG_ITEM)*nMax );
		pprgGlobal->setOpeLogHead((void*)pmod_head);
//		pData->head = pmod_head;
	}

	//プロジェクトバージョン取得 2008.2.8
	memset(&pudData,0,sizeof(pudData));
	pudData.setprgGlobal( pprgGlobal );

//	wVersion = IPSSGetVersionInfo( &pudData );
	wVersion = IPSSGetProjectVersion( &pudData );/*2008.5.19*/

	pprgGlobal->setoperationlog(NULL);
	pprgGlobal->setmacroerrorlog(NULL);
	if( nMax > 0){
		pOpelog = (PPANEL_OPELOG_DATA)pData;
		if(pOpelog){
			pOpelog->nHead = -1;
			pOpelog->nMax = nMax;
			pOpelog->wFlag = (pprgGlobal->getprojectdata()->pnlSystem.wOpeLogFiles)? LOG_RING:0;
			pOpelog->nLock = 0;
			pOpelog->nLog = 0;
			pOpelog->wVersion = wVersion;
			pOpelog->pItem = (PPANEL_OPELOG_ITEM)((char*)pData + sizeof( PANEL_OPELOG_DATA ));
			if(pOpelog->pItem == NULL){
				free(pOpelog);
				return 1;		/* error */
			}
		} else {
			return 1;		/* error */
		}
		pprgGlobal->setoperationlog(pOpelog);
	}
	TRACE0(("wErrLogRec=%d, wErrLogFile=%d",
			pprgGlobal->getprojectdata()->pnlSystem.wErrLogRecord,
			pprgGlobal->getprojectdata()->pnlSystem.wErrLogFiles));
	if(pprgGlobal->getprojectdata()->pnlSystem.wErrLogRecord > 0){
		pMerror = (PPANEL_MERROR_DATA)calloc(1,sizeof(PANEL_MERROR_DATA));
		if(pMerror){
			pMerror->nHead = -1;
			pMerror->nMax = pprgGlobal->getprojectdata()->pnlSystem.wErrLogRecord;
#ifdef _LINUX /* APTでは常にマクロエラーログをリング形式とする */
			pMerror->wFlag = LOG_RING;
#else
			pMerror->wFlag = (pprgGlobal->getprojectdata()->pnlSystem.wErrLogFiles)? LOG_RING:0;
#endif
			pMerror->pItem = (PPANEL_MERROR_ITEM)calloc(1,sizeof(PANEL_MERROR_ITEM)*pMerror->nMax);
			if(pMerror->pItem == NULL){
				free(pMerror);
				if(pOpelog){
					if(pOpelog->pItem) free(pOpelog->pItem);
					free(pOpelog);
				}
				return 1;		/* error */
			}
		} else {
//KIMURA 2000/07/26 pOpelogメモリを開放する start
			if(pOpelog){
				if(pOpelog->pItem) free(pOpelog->pItem);
				free(pOpelog);
			}
//KIMURA 2000/07/26 pOpelogメモリを開放する end
			return 1;		/* error */
		}
		pprgGlobal->setmacroerrorlog(pMerror);
	}

#ifdef _LINUX	// 00.9.28 K.Konomi trend init の前にセットしておく
	/* 画面／操作の位置及びサイズ保管 */
	/* 書き込み時のサイズ計算はバイト単位にて行う */
	ASSERT(0);
	PNLInfoSRAM_L(NULL,LOPRE_LOG_NO, &ulTop, &ulMax, 0);

	ASSERT(0);
	if( VLA_EvntRead(SMEM_OM_L,ulTop,(sizeof(PANEL_OPELOG_LOGHEADER)/2),(PSHORT)&Lhead) ) {
		TRACE0(("OPERATION  LOG : ulTop=%ldch, ulMax=%ldByte, Ver=%d\n",
				ulTop, ulMax, Lhead.wVersion));
		if ( Lhead.wVersion == 0 ){	/* 何も保存されていないので初期化する */
			if( wVersion >= OPELOG_VERSION_V72 ){/*2008.2.8*/
				Lhead.wVersion = OPELOG_VERSION_V72;
			}else{
				Lhead.wVersion = OPELOG_VERSION;
			}
			Lhead.lSize[0] = (pOpelog->wFlag & LOG_DATA_RINGED)? pOpelog->nMax:(pOpelog->nHead+1);
			Lhead.lSize[1] = pOpelog->nHead;
			Lhead.wFlag    = pOpelog->wFlag;
			Lhead.lOneRecordSize = sizeof(PANEL_OPELOG_ITEM);
		} else {					/* ＄Ｌの情報を取得する */
			pOpelog->nHead = Lhead.lSize[1];
			pOpelog->wFlag = Lhead.wFlag;
			ASSERT(0);
			VLA_EvntRead(SMEM_OM_L,ulTop+(sizeof(PANEL_OPELOG_LOGHEADER)/2),
			             (sizeof(PANEL_OPELOG_ITEM)/2*pOpelog->nMax),(PSHORT)pOpelog->pItem);
		}
	}

	/* エラーログの位置及びサイズ保管 */
	/* 書き込み時のサイズ計算はバイト単位にて行う */
	ASSERT(0);
	PNLInfoSRAM_L(NULL,LERROR_LOG_NO, &ulTop, &ulMax, 0);

	ASSERT(0);
	if( VLA_EvntRead(SMEM_OM_L,ulTop,(sizeof(PANEL_MERROR_LOGHEADER)/2),(PSHORT)&Mhead) ) {
		TRACE0(("ERROR LOG : ulTop=%ldch, ulMax=%ldByte, Ver=%d\n",
				ulTop, ulMax, Mhead.wVersion));
		if ( Mhead.wVersion == 0 ){	/* 何も保存されていないので初期化する */
			Mhead.wVersion = MERRORLOG_VERSION;
			Mhead.lSize[0] = 0;
			Mhead.lSize[1] = pMerror->nHead;
			Mhead.wFlag    = pMerror->wFlag;
			Mhead.lOneRecordSize = sizeof(PANEL_MERROR_ITEM);
		} else {					/* ＄Ｌの情報を取得する */
//=====================================================================
// [NSV3 Porting]: Changes for ErrorLog garbage log on recovery [redmine #13703]
//=====================================================================
#ifdef _LINUX
			if( Mhead.wVersion > 3000  ){
				pMerror->nHead = -1;
			}
			else
#endif		
				pMerror->nHead = Mhead.lSize[1];
			pMerror->wFlag = Mhead.wFlag;
			ASSERT(0);
			VLA_EvntRead(SMEM_OM_L,ulTop+(sizeof(PANEL_MERROR_LOGHEADER)/2),
			             (sizeof(PANEL_MERROR_ITEM)/2*pMerror->nMax),(PSHORT)pMerror->pItem);
		}
	}
#endif /* _LINUX */

	// Trend file load
	if(pprgGlobal->istrendinit()){
		PANEL_USER_DLL pudData;// = {0};/* MMM *//* delete */
		int nRet;
		pudData.setprgGlobal(pprgGlobal);
		pprgGlobal->settrenddata(pprgGlobal->trendinit(&pudData, &nRet,1));
		if(nRet){
			//	trend file読みだしエラー
//KIMURA 2000/07/26 pOpelog pMerror メモリを開放する start
			if(pOpelog){
				if(pOpelog->pItem) free(pOpelog->pItem);
				free(pOpelog);
			}
			if(pMerror){
				if(pMerror->pItem) free(pMerror->pItem);
				free(pMerror);
			}
//KIMURA 2000/07/26 pOpelog pMerror メモリを開放する end
			return(1);
		}
	}


	return 0;
}
// MODULE   : PNLEndDataLog
// ABSTRACT : データログの終了
// FUNCTION : none
// NOTE     : 
// RETURN   : 0:成功
//	          <>0:失敗
// CREATE   : 99-09-25    K.Konomi
// UPDATE   : none
/**
 * データログ終了処理を行う関数です。\n
 *
 * @param PPANEL_RUN_GLOBAL pprgGlobal \n
 *         I: RUNGLOBAL領域のポインタ\n
 *
 * @return void \n
 * 
 * @see PNLCloseProjConfirm()\n
 * @note 2003.10.27 NSV6:終了時ﾛｸﾞ情報は、保存しない
 */
void WINAPI PNLEndDatalog(PPANEL_RUN_GLOBAL pprgGlobal)
{
#if 0
	error_code			ec				= 0;							// OS-9ｴﾗｰｺｰﾄﾞ
  	void*				pmod_exec		= NULL;							// 実行ｴﾝﾄﾘ･ｱﾄﾞﾚｽ用
    u_int16				attr_rev		= mkattrevs( MA_REENT, 1 );		// ｱﾄﾘﾋﾞｭｰﾄ/ﾘﾋﾞｼﾞｮﾝ用
    u_int16				type_lang		= mktypelang( MT_DATA, ML_ANY );// ﾀｲﾌﾟ/言語を指定及び格納用
	char*				pmname			= PANEL_OPELOG_COMMON_DATA_NAME;// ﾕｰｻﾞ操作ﾛｸﾞ用ﾃﾞｰﾀﾓｼﾞｭｰﾙ名
#endif
	Mh_com 				pmod_head		= NULL;							// ﾓｼﾞｭｰﾙﾍｯﾀﾞ用
	PPANEL_OPELOG_DATA pOpelog;
	PPANEL_MERROR_DATA pMerror;

	ASSERT(pprgGlobal != NULL);

	pOpelog = (PPANEL_OPELOG_DATA)pprgGlobal->getoperationlog();
	pMerror = (PPANEL_MERROR_DATA)pprgGlobal->getmacroerrorlog();
	if(pOpelog){
		// NSは、終了時保存しない
		if (pprgGlobal->getoemmode() != OEM_MODE_NSD) {
			PNLSaveDatalog(pprgGlobal,OPERATION_LOG_TYPE);
		}
#if 0
		if( pOpelog->head != NULL ){
			_os_unlink( pOpelog->head );
			//pOpelog->head = NULL;/*2008.4.10 不具合指摘*/
		}
		/*消されたか確認 2008.4.11*/
		ec = _os_link(&pmname, &pmod_head, &pmod_exec, &type_lang, &attr_rev);
		if( ec != SUCCESS ) {
			/*実体はない*/
			pprgGlobal->setoperationlog( NULL );
		}else{
			/*実体がいる*/
			_os_unlink( pOpelog->head );
		}
#endif
		pmod_head = (Mh_com)pprgGlobal->getOpeLogHead();
		if( pmod_head != NULL ){
			_os_unlink( pmod_head );
			pprgGlobal->setoperationlog( NULL );
			pprgGlobal->setOpeLogHead((void*)NULL);
		}
	}
	if(pMerror){
		// NSは、終了時保存しない
		if (pprgGlobal->getoemmode() != OEM_MODE_NSD) {
			PNLSaveDatalog(pprgGlobal,MACROERROR_LOG_TYPE);
		}
		if(pMerror->pItem) free(pMerror->pItem);
		free(pMerror);
		pprgGlobal->setmacroerrorlog(NULL);
	}
	// Trend dataの開放
	if(pprgGlobal->istrendquit()){
		PANEL_USER_DLL pudData;// = {0};/* MMM *//* delete */
		pudData.setprgGlobal(pprgGlobal);
		pprgGlobal->trendquit(&pudData);
		pprgGlobal->settrenddata(NULL);
	}
}

//////////////////////////////////////////////////////////////////////////////////////////////
/**
 * 各種操作・エラーログをロギングする関数です。
 *
 * @param PPANEL_RUN_GLOBAL pprgGlobal \n
 *         I: RUN専用Global構造体  \n
 * @param short nType\n
 *         I: ログ種別（0:操作、1:画面切替、2:マクロ実行、3:アドレス、4:デバイスデータ転送）
 * @param short nPara0 \n
 *         I: 各種ログ保存用パラメータ０
 * @param short nPara1 \n
 *         I: 各種ログ保存用パラメータ１
 * @param short nPara2 \n
 *         I: 各種ログ保存用パラメータ２
 * @param short nPara3 \n
 *         I: 各種ログ保存用パラメータ３
 * @param short nPara4 \n
 *         I: 各種ログ保存用パラメータ４　※[APT15-021]シート番号保存用に追加。
 *
 * @return NONE
 *
 * @see IPSSCallMacroProgram(),IPSSMacroError(),PNLEvent(),PNLSetHistory()
 * @todo 1. 2008/12/25 [NSV820] デバイスデータ転送用種別追加
 * @todo 2. 2016.03.10 [APT15-021] 操作ログ機能改善対応（シート上部品を区別する）
 * @todo 3. 2016.04.08 [APT15-021] 操作ログ機能改善対応（シート番号指定の場合、カレント画面番号とシート番号を格納する）
 * @todo 4. 2016.04.18 [APT15-021] 操作ログ機能改善対応（nPara4追加（シート番号））
 *
 */
void WINAPI PNLAddDatalog(PPANEL_RUN_GLOBAL pprgGlobal,short nType,short nPara0,short nPara1,short nPara2,short nPara3,short nPara4)
{
	PPANEL_OPELOG_DATA pOpelog;
	PPANEL_MERROR_DATA pMerror;
	BOOL bAddHistory;
#ifdef FILETIME_VERSION
	SYSTEMTIME stNow;
	FILETIME fTime;
#else
	time_t fTime;
#endif

#ifdef _LINUX /* ＄Ｌ直接書き込み用 2000.09.10 */
	PANEL_OPELOG_LOGHEADER	Lhead;
	PANEL_MERROR_LOGHEADER	Mhead;
	PANEL_OPELOG_ITEM		LItem;
	PANEL_MERROR_ITEM		MItem;
	ULONG					ulTop;
	ULONG					ulMax;
	ULONG					ulHead;
#endif /*LINUX*/

	PANEL_USER_DLL	pudData;/*2008.2.8*/
	WORD			wVersion;/*2008.2.8*/

	// todo 3. 2016.04.08 [APT15-021] 操作ログ機能改善対応（シート番号指定の場合、カレント画面番号とシート番号を格納する）
	int nBasePage 					= 0;
	int nSheetPage 					= 0;
	PPANEL_RUN_WINDOW pprwGlobal 	= NULL;
	ASSERT(pprgGlobal != NULL);

	//プロジェクトバージョン取得 2008.2.8
	memset(&pudData,0,sizeof(pudData));
	pudData.setprgGlobal( pprgGlobal );

	/// IPPのプロジェクトバージョン取得
	wVersion = IPSSGetProjectVersion( &pudData );/*2008.5.19*/

	/// エラーログとそれ以外のログに処理分岐
	if(nType == MACROERROR_LOG_TYPE){
		pMerror = (PPANEL_MERROR_DATA)pprgGlobal->getmacroerrorlog();
		if(!pMerror) return;
		// Macro error history buffer へデータを登録する
		pMerror->nHead++;
		bAddHistory = TRUE;
		if(pMerror->nHead >= pMerror->nMax){	// データ折り返し
			if(pMerror->wFlag & LOG_RING){
				pMerror->nHead = 0;
				pMerror->wFlag |= LOG_DATA_RINGED;
			} else {
				bAddHistory = FALSE;
				pMerror->nHead--;		// 00.7.29 bugfix
			}
		}
#ifdef _LINUX /* ＄Ｌに直接書き込みを実施 2000.09.10 */
		/* マクロエラーの$Lアドレス情報取得 */
		ASSERT(0);
		PNLInfoSRAM_L(NULL,LERROR_LOG_NO, &ulTop, &ulMax, 0);
		ulHead = ulTop;
		/* ヘッダー情報を取得する */
		ASSERT(0);
		if( !VLA_EvntRead(SMEM_OM_L, ulTop, (sizeof(PANEL_MERROR_LOGHEADER)/2),(PSHORT)&Mhead) ) {
			return;
		}
		/* ヘッダー情報を更新する */
		Mhead.wVersion = MERRORLOG_VERSION;
//============================================================================================
// [NSV3 Porting] < Macro-error log display problem for $L memory>
// Reverting back the change for Planio 454 in build ver06.75 : delete if not required further
//============================================================================================
#ifdef _LINUX
		Mhead.lSize[0] = (pMerror->wFlag & LOG_DATA_RINGED)? pMerror->nMax:(pMerror->nHead+1);
#else
		//[NSV3 Porting] this change to can be removed
		Mhead.lSize[0] =pMerror->nHead+1;
#endif/*_LINUX*/
		Mhead.lSize[1] = pMerror->nHead;
		Mhead.wFlag    = pMerror->wFlag;
#endif /*LINUX*/
		if(bAddHistory){
			PPANEL_MERROR_ITEM pItem;
#ifdef FILETIME_VERSION
			GetSystemTime(&stNow);
			SystemTimeToFileTime(&stNow, &fTime);
#else
			time(&fTime);
#endif
			pItem = &pMerror->pItem[pMerror->nHead];
			memset(pItem,0,sizeof(PANEL_MERROR_ITEM));
#ifdef FILETIME_VERSION
			memcpy(&pItem->fTime,&fTime,sizeof(FILETIME));
#else
			memcpy(&pItem->fTime,&fTime,sizeof(time_t));
#endif
			pItem->nPage = nPara0;
			// todo 3. 2016.04.08 [APT15-021] 操作ログ機能改善対応（シート番号指定の場合、カレント画面番号とシート番号を格納する）
			// todo 4. 2016.04.18 [APT15-021] 操作ログ機能改善対応（シート番号指定の場合、nPara4にシートNoが渡される）
			if( PNLIsSheetPage ( nPara4, &nSheetPage )==OPE_PAGE_SHEET) {
				// パラメータの番号は、シートなのでベース用にカレント画面番号取得する。
				pItem->nSheetNo = nSheetPage+1;				// 格納時＋１しておく
			} else {
				// シートでの操作ではない場合（ベース、ポップアップ画面上）
				pItem->nSheetNo = 0;
			}
			pItem->nID = nPara1;
			pItem->nEventNo = nPara2;
			pItem->nErrorNo = nPara3;
#ifdef _LINUX /* ＄Ｌに直接書き込みを実施 2000.09.10 */
			/* データセット */
			memset(&MItem,0,sizeof(PANEL_MERROR_ITEM));
			memcpy(&MItem.fTime,&fTime,sizeof(time_t));
			// todo 4. 2016.04.08 [APT15-021] 操作ログ機能改善対応（シート番号指定の場合、カレント画面番号とシート番号を格納する）
			MItem.nPage    = pItem->nPage;
			MItem.nSheetNo = pItem->nSheetNo;
			MItem.nID      = nPara1;
			MItem.nEventNo = nPara2;
			MItem.nErrorNo = nPara3;
			/* データ書き出し */
			ulTop = ulTop + (sizeof(PANEL_MERROR_LOGHEADER)/2) + (sizeof(PANEL_MERROR_ITEM)/2*Mhead.lSize[1]);
			ASSERT(0);
			if( !VLA_EvntWrite(SMEM_OM_L, ulTop, (sizeof(PANEL_MERROR_ITEM)/2),(PSHORT)&MItem ) ){
				return;
			}
			/* ヘッダー書き出し */
			ASSERT(0);
			if( !VLA_EvntWrite(SMEM_OM_L,ulHead,(sizeof(PANEL_MERROR_LOGHEADER)/2),(PSHORT)&Mhead) ) {
				return;
			}
#endif /*LINUX*/
		}
	} else {
		pOpelog = (PPANEL_OPELOG_DATA)pprgGlobal->getoperationlog();
		if(!pOpelog) return;
		long lAdrCB=pprgGlobal->getprojectdata()->pnlSystem.lCB;
		
		/// 各ログのシステムメモリアドレス取得
		/// todo 1. デバイスデータ転送用追加
		switch(nType){
			case OPERATION_LOG_TYPE:
			case ADDRESS_LOG_TYPE:	//[NSV720]2008.2.8
			case DEVTRANS_LOG_TYPE:	//[NSV820]デバイスデータ転送用は操作ログの仲間にする
				lAdrCB += PANEL_SYSCB_OPELOG0;
				break;
			case PAGECHANGE_LOG_TYPE:
				lAdrCB += PANEL_SYSCB_OPELOG1;
				break;
			case MACROEXEC_LOG_TYPE:
				lAdrCB += PANEL_SYSCB_OPELOG2;
				break;
			default:
				return;
		}
		/* LogするかどうかをSystem CBにてチェック */
		if(!PNLGetCB(pprgGlobal, lAdrCB, 0)) return;
		if(nType == MACROEXEC_LOG_TYPE && (nPara2==IPSS_MACRO_PROJECT_CYCLIC ||
			nPara2==IPSS_MACRO_PROJECT_TIMEEVENT || nPara2==IPSS_MACRO_PAGE_CYCLIC)){
			long lAdrCW=pprgGlobal->getprojectdata()->pnlSystem.lCW;
			/* Cyclic をLogするかどうか */
			if(PNLGetCWWord(pprgGlobal,lAdrCW+PANEL_SYSCW_OPELOG2,0) != 1) return;
		}
#ifdef _LINUX	// 00.10.24 K.Konomi System 画面の操作はログしない
		if(nType == OPERATION_LOG_TYPE || nType == MACROEXEC_LOG_TYPE){
			// ページがシステムメニューの場合は、何もしない。
			if(nPara0 >= IDOL_PANEL_NO){
				return;
			}
		}
#endif
		// Operation log history buffer へデータを登録する
		pOpelog->nHead++;
		bAddHistory = TRUE;
		if(pOpelog->nHead >= pOpelog->nMax){	// データ折り返し
			if(pOpelog->wFlag & LOG_RING){
				pOpelog->nHead = 0;
				pOpelog->wFlag |= LOG_DATA_RINGED;
			} else {
				bAddHistory = FALSE;
				pOpelog->nHead--;		// 00.7.29 bugfix
			}
		}
#ifdef _LINUX /* ＄Ｌに直接書き込みを実施 2000.09.10 */
		/* 操作ログの$Lアドレス情報取得 */
		ASSERT(0);
		PNLInfoSRAM_L(NULL,LOPRE_LOG_NO, &ulTop, &ulMax, 0);
		ulHead = ulTop;
		/* ヘッダー情報を取得する */
		ASSERT(0);
		if( !VLA_EvntRead(SMEM_OM_L, ulTop, (sizeof(Lhead)/2),(PSHORT)&Lhead) ) {
			return;
		}
		/* ヘッダー情報を更新する */
		if( wVersion >= OPELOG_VERSION_V72 ){/*[NSV720]2008.2.8*/
			Lhead.wVersion = OPELOG_VERSION_V72;
		}else{
			Lhead.wVersion = OPELOG_VERSION;
		}
		Lhead.lSize[0] = (pOpelog->wFlag & LOG_DATA_RINGED)? pOpelog->nMax:(pOpelog->nHead+1);
		Lhead.lSize[1] = pOpelog->nHead;
		Lhead.wFlag    = pOpelog->wFlag;
		Lhead.lOneRecordSize = sizeof(PANEL_OPELOG_DATA)/2;
#endif /*LINUX*/
		if(bAddHistory){
			PPANEL_OPELOG_ITEM pItem;
#ifdef FILETIME_VERSION
			GetSystemTime(&stNow);
			SystemTimeToFileTime(&stNow, &fTime);
#else
			time(&fTime);
#endif
			pItem = &pOpelog->pItem[pOpelog->nHead];
			memset(pItem,0,sizeof(PANEL_OPELOG_ITEM));
#ifdef FILETIME_VERSION
			memcpy(&pItem->fTime,&fTime,sizeof(FILETIME));
#else
			memcpy(&pItem->fTime,&fTime,sizeof(time_t));
#endif
			// todo 3. 2016.04.08 [APT15-021] 操作ログ機能改善対応（シート番号指定の場合、カレント画面番号とシート番号を格納する）
			// todo 4. 2016.04.18 [APT15-021] 操作ログ機能改善対応（シート番号指定の場合、nPara4にシートNoが渡される）
			nBasePage = nPara0;
			if( nType == OPERATION_LOG_TYPE || nType == MACROEXEC_LOG_TYPE){
				if( PNLIsSheetPage ( nPara4, &nSheetPage )==OPE_PAGE_SHEET) {
					// カレント画面番号取得する。
					nSheetPage+=1;						// 格納時＋１しておく
				} else {
					// シートでの操作ではない場合（ベース、ポップアップ画面上）
					nSheetPage = 0;
				}
			}
			/// 各ログの種類毎にパラメータをログデータにセットする
			/// todo 1. デバイスデータ転送用追加
			pItem->nType = nType;
			switch(nType){
			case OPERATION_LOG_TYPE:
				// todo 3. 2016.04.08 [APT15-021] 操作ログ機能改善対応（シート番号指定の場合、カレント画面番号とシート番号を格納する）
				pItem->data.operation.nPage = nBasePage/*nPara0*/;
				pItem->data.operation.nSheetNo = nSheetPage;
				pItem->data.operation.nID = nPara1;
				pItem->data.operation.nEventNo = nPara2;
				break;
			case PAGECHANGE_LOG_TYPE:
				pItem->data.page.nOldPage = nPara0;
				pItem->data.page.nNewPage = nPara1;
				break;
			case MACROEXEC_LOG_TYPE:
				// todo 3. 2016.04.08 [APT15-021] 操作ログ機能改善対応（シート番号指定の場合、カレント画面番号とシート番号を格納する）
				pItem->data.macro.nPage = nBasePage/*nPara0*/;
				pItem->data.macro.nSheetNo = nSheetPage;
				pItem->data.macro.nID = nPara1;
				pItem->data.macro.nEventNo = nPara2;
				break;
			case ADDRESS_LOG_TYPE:		/*[NSV720]2008.2.8*/
				pItem->data.address.nID = nPara0;
				pItem->data.address.nEventNo = nPara1;
				break;
			case DEVTRANS_LOG_TYPE:		//todo 1. [NSV820] デバイスデータ転送用
				pItem->data.transfer.nGroupNo = nPara0;		// グループ番号
				pItem->data.transfer.nItemNo = nPara1;		// アイテム番号
				pItem->data.transfer.nCommErrorNo = nPara2;	// エラー番号
				break;
			default:
				return;
			}
#ifdef _LINUX /* 各ログの種類毎に＄Ｌに直接書き込みを実施する 2000.09.10 */
			/* データセット */
			memset(&LItem,0,sizeof(PANEL_OPELOG_ITEM));
			memcpy(&LItem.fTime,&fTime,sizeof(time_t));
			LItem.nType = nType;
			/// 各ログの種類毎にパラメータをログデータにセットする
			/// todo 1. デバイスデータ転送用追加
			switch(nType){
			case OPERATION_LOG_TYPE:
				// todo 3. 2016.04.08 [APT15-021] 操作ログ機能改善対応（シート番号指定の場合、カレント画面番号とシート番号を格納する）
				LItem.data.operation.nPage = nBasePage/*nPara0*/;
				LItem.data.operation.nSheetNo = nSheetPage;
				LItem.data.operation.nID = nPara1;
				LItem.data.operation.nEventNo = nPara2;
				break;
			case PAGECHANGE_LOG_TYPE:
				LItem.data.page.nOldPage = nPara0;
				LItem.data.page.nNewPage = nPara1;
				break;
			case MACROEXEC_LOG_TYPE:
				// todo 4. 2016.04.08 [APT15-021] 操作ログ機能改善対応（シート番号指定の場合、カレント画面番号とシート番号を格納する）
				LItem.data.macro.nPage = nBasePage/*nPara0*/;
				LItem.data.macro.nSheetNo = nSheetPage;
				LItem.data.macro.nID = nPara1;
				LItem.data.macro.nEventNo = nPara2;
				break;
			case ADDRESS_LOG_TYPE:		/*[NSV720]2008.2.8*/
				LItem.data.address.nID = nPara0;
				LItem.data.address.nEventNo = nPara1;
				break;
			case DEVTRANS_LOG_TYPE:		//todo 1. [NSV820] デバイスデータ転送用
				LItem.data.transfer.nGroupNo = nPara0;		// グループ番号
				LItem.data.transfer.nItemNo = nPara1;		// アイテム番号
				LItem.data.transfer.nCommErrorNo = nPara2;	// エラー番号
				break;
			default:
				return;
			}
			/* データ書き出し */
			ulTop = ulTop + (sizeof(PANEL_OPELOG_LOGHEADER)/2) + (sizeof(PANEL_OPELOG_ITEM)/2*Lhead.lSize[1]);
			ASSERT(0);
			if( !VLA_EvntWrite(SMEM_OM_L, ulTop, (sizeof(PANEL_OPELOG_ITEM)/2),(PSHORT)&LItem) ) {
				return;
			}
			/* ヘッダー書き出し */
			ASSERT(0);
			if( !VLA_EvntWrite(SMEM_OM_L,ulHead,(sizeof(PANEL_OPELOG_LOGHEADER)/2),(PSHORT)&Lhead) ) {
				return;
			}
#endif /*LINUX*/
		}
	}
#ifdef _LINUX
	/* $Lに履歴をとる */
	TRACE0(("DataLogMemorySave --- 履歴保存 [%d] ---\n", nType));
#endif  /* _LINUX */
}

// MODULE   : ReadOpeLogFileAll
// ABSTRACT : ユーザ操作ログファイルの読込処理
// FUNCTION : I : pprgGlobal	RUN共通情報のポインタ
//          : I : pOpemes		ソート済みページNo、部品ID
//          : I : nOpemesMax	読み出し対象最大個数
//          : I : nLang			言語種別
//          : I : nMode         モード(0:発生順 1:頻度順)
//          : O : *pOpestring	メッセージ文字列/アドレス文字列
// NOTE     : 
// RETURN   : none
// CREATE   : 08-03-03
// UPDATE   : none
static int ReadOpeLogFileAll(PPANEL_RUN_GLOBAL pprgGlobal, OPE_MES * pOpemes, short nOpemesMax, u_int32 nLang, int nMode, OPE_STRING * pOpestring )
{
	char * pProject;
	FILE * fp = NULL;
	int nSize = 0;
	int nMaxSize = 0;

	pProject = NULL;
	
	char szFileName[MAX_PATH];
	TCHAR szDevice[128];
	int		i;
	int		j;
	WORD	nMax;
	WORD	nSwitch;
	int		nFindFlag = 0;

//	PANEL_OPELOG_HEAD *		pOpelogHead;
//	PANEL_OPELOG_MESSAGE *	pOpelogMessage;
//	char *	pOpelogMessageStr;

	PANEL_USER_DLL pudData;
	WORD	nType = 1;

	PANEL_OPELOG_HEAD	   OpelogHead;
	PANEL_OPELOG_MESSAGE   OpelogMessage;
	TCHAR				   szOpelogStringU[128];
	char				   szOpelogString[128];
	ADDRESS_NUM				anWork;

	short					nStringLength;
	short					nStringSum;

	short 					nPageOld;
	short 					nPage;
	short 					nIDOld;
	short					nID;
	short					nIndex;

	OPE_MES					*pOpemesWork;
	short					nOpeseekMax = 0;
	OPE_SEEK				Opeseek[1024];
	OPE_SEEK				OpeseekWork;
	char					szMessage[128];
	char					szAddress[128];

	short					nStringCut = 0;

	void *					pSearchPoint;

	short					nSeekPoint;

#ifdef	_LINUX
	if( nMode == 0 ){
		/*発生順*/
		if( wincmn->getcResolution() == 'Q' ){
			/*NS5*/
			nStringCut = 19;
		}else
		if( wincmn->getcResolution() == 'V' ){
			/*NS8/10*/
			nStringCut = 47;
		}else{
			/*NS12*/
			nStringCut = 31;
		}
	}else
	if( nMode == 1 ){
		/*頻度順*/
		if( wincmn->getcResolution() == 'Q' ){
			/*NS5*/
			nStringCut = 21;
		}else
		if( wincmn->getcResolution() == 'V' ){
			/*NS8/10*/
			nStringCut = 61;
		}else{
			/*NS12*/
			nStringCut = 32;
		}
	}else{
 		nStringCut = 128;
	}
#else
	nStringCut = 128;
#endif
	pudData.setprwGlobal(pprgGlobal->getrunwindow());
	pudData.setprgGlobal(pprgGlobal);
	
	pOpemesWork = pOpemes;

	i = 0;
	fp = NULL;
	
	nPageOld = -2;
	nIDOld = -1;

	while( i < nOpemesMax ){

		nPage = pOpemesWork->nPage;
		nID = pOpemesWork->nID;
		nIndex = pOpemesWork->nIndex;

		if( nPage != nPageOld ){
			if( fp != NULL ){
				fclose(fp);
			}

			nOpeseekMax = 0;

			if( nPage == -1 ){
				strcpy(szFileName, OPELOGCFG_PROJECT_PATH );
			}else{
				if( nPage >= 0x1000 ){
					sprintf(szFileName, OPELOGCFG_SHEET_PATH, nPage );
				}else{
					sprintf(szFileName, OPELOGCFG_SCREEN_PATH, nPage );
				}
			}
			fp = fopen(szFileName, "rb");
			if( fp == NULL ){
//printf("fp = NULL\n");
				strcpy( szMessage, "" );
				strcpy( szAddress, "" );
				strcpy( pOpestring[nIndex].cMessage, szMessage );
				strcpy( pOpestring[nIndex].cAddress, szAddress );
				nPageOld = pOpemesWork->nPage;
				nIDOld = pOpemesWork->nID;
				i++;
				pOpemesWork++;
				continue;
			}
			fseek( fp, 0, SEEK_END);
			nMaxSize = (int)ftell( fp );

			/*サイズチェック2008.3.17*/
			if( nMaxSize < OPELOG_HEAD_STRUCT_LEN + OPELOG_MESSAGE_STRUCT_LEN + OPELOG_MESSAGE_LEN ){
//printf("SKIP nMaxSize = %d\n", nMaxSize);
				strcpy( szMessage, "" );
				strcpy( szAddress, "" );
				strcpy( pOpestring[nIndex].cMessage, szMessage );
				strcpy( pOpestring[nIndex].cAddress, szAddress );
				nPageOld = pOpemesWork->nPage;
				nIDOld = pOpemesWork->nID;
				i++;
				pOpemesWork++;
				continue;
			}
			/*シーク情報蓄積（１ファイル単位で使い捨て）*/
			fseek( fp, 0, SEEK_SET);
			fread( &OpelogHead, OPELOG_HEAD_STRUCT_LEN, 1, fp);

#ifdef CPU_BIGEND
			chg_PANEL_OPELOG_HEAD(&OpelogHead);
#endif /*CPU_BIGEND*/
//			nSize = (int)ftell( fp );
			nMax = OpelogHead.wRegistNum;
			nSwitch = OpelogHead.wSwitchCount;

			/*0件チェック 2008.3.17*/
			if( nMax != 0 ){
				for( j = 0; j < nMax; j++ ){
					Opeseek[nOpeseekMax].nSeek = ftell( fp );

					fread( &OpelogMessage, OPELOG_MESSAGE_STRUCT_LEN, 1, fp);
#ifdef CPU_BIGEND
					chg_PANEL_OPELOG_MESSAGE( &OpelogMessage );
#endif /*CPU_BIGEND*/
					Opeseek[nOpeseekMax].nID = OpelogMessage.wMessageId;

					fseek( fp, OPELOG_MESSAGE_LEN * OpelogHead.wSwitchCount, SEEK_CUR);
					nOpeseekMax++;
				}

				qsort(Opeseek,nOpeseekMax,sizeof(OPE_SEEK),CompOpeSeek);
			}

//printf("nOpeseekMax = %d\n", nOpeseekMax);
		}

		/*前回と同じ場合は検索しない、前回値も同じなのでセットしない*/
		if( nPageOld == pOpemesWork->nPage && nIDOld == pOpemesWork->nID ){
			strcpy( pOpestring[nIndex].cMessage, szMessage );
			strcpy( pOpestring[nIndex].cAddress, szAddress );
			i++;
			pOpemesWork++;
			continue;
		}

		/*シーク情報なし？*/
		if( nOpeseekMax == 0 ){
//printf("SKIP nOpeseekMax = 0\n");
			strcpy( szMessage, "" );
			strcpy( szAddress, "" );
			strcpy( pOpestring[nIndex].cMessage, szMessage );
			strcpy( pOpestring[nIndex].cAddress, szAddress );
			nPageOld = pOpemesWork->nPage;
			nIDOld = pOpemesWork->nID;
			i++;
			pOpemesWork++;
			continue;
		}

		/*シーク情報検索*/
		OpeseekWork.nID = pOpemesWork->nID;
		OpeseekWork.nSeek = 0;		 

		pSearchPoint = bsearch((const void *)&OpeseekWork, Opeseek, nOpeseekMax, sizeof(OPE_SEEK), CompOpeSeek);

		/*見つからない場合は次へ*/

		if( pSearchPoint == NULL ){
//printf("SKIP pSearchPoint = NULL\n");
			strcpy( szMessage, "" );
			strcpy( szAddress, "" );
			strcpy( pOpestring[nIndex].cMessage, szMessage );
			strcpy( pOpestring[nIndex].cAddress, szAddress );
			nPageOld = pOpemesWork->nPage;
			nIDOld = pOpemesWork->nID;
			i++;
			pOpemesWork++;
			continue;
		}

		nSeekPoint = ((BYTE*)pSearchPoint - (BYTE*)&Opeseek[0].nID)/sizeof(OPE_SEEK);

		/*シーク情報より直接シーク*/
		fseek( fp, Opeseek[nSeekPoint].nSeek, SEEK_SET);


		/*ファイル読み出し*/
		fread( &OpelogMessage, OPELOG_MESSAGE_STRUCT_LEN, 1, fp);
//		nSize = (int)ftell( fp );
#ifdef CPU_BIGEND
		chg_PANEL_OPELOG_MESSAGE( &OpelogMessage );
#endif /*CPU_BIGEND*/

		fseek( fp, OPELOG_MESSAGE_LEN * nLang, SEEK_CUR);
		fread( szOpelogStringU, OPELOG_MESSAGE_LEN, 1, fp);
		szOpelogStringU[OPELOG_MESSAGE_LEN/2] = NULL;

//		nSize = (int)ftell( fp );
#ifdef CPU_BIGEND
		chg_PANEL_OPELOG_STRING( &szOpelogStringU );
#endif /*CPU_BIGEND*/

		nStringSum = 0;
				
		for( j = 0; j < OPELOG_MESSAGE_LEN/2; j++ ){
			if( szOpelogStringU[j] != NULL ){
				nStringLength = GetTcharCntW(&szOpelogStringU[j]);
				if( nStringSum + nStringLength <= nStringCut ){
					nStringSum+=nStringLength;
				}else{
					szOpelogStringU[j] = NULL;
					break;
				}
			}
		}
		WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szOpelogStringU,
							-1, (LPSTR)szOpelogString, 128, NULL, NULL);
		//Message				
		strcpy( szMessage, szOpelogString );
		if( nPage == -1 ){
//			if( pOpelogMessage->wType == 1 ){
			if( OpelogMessage.wType == 1 ){

				memset( &anWork, 0x00, sizeof(anWork));
				cpy_ADDRESS_NUM(&anWork, (char*)&OpelogMessage + 6);
#ifdef _LINUX
				IPSSChgEndianAdr( (ADDRESS_NUM*)&anWork );
#endif
				if( IPSSIsLocalDevice( NULL, &anWork ) ){
					PNLLDStringFromLDStruct((void*)&pudData, &anWork.data.localdevDev, szDevice, nType );
				}else{
//					IPSSChangeDeviceString((void*)&pudData,&anWork, szDevice);
					IPSSChangeDeviceString((void*)&pudData,&anWork, szDevice,sizeof(szDevice));
				}
//				WideCharToMultiByte( CP_ACP, WC_COMPOSITECHECK, szDevice, -1, szAddress, 17, NULL, NULL );
				WideCharToMultiByte( CP_ACP, WC_COMPOSITECHECK, szDevice, -1, szAddress, 128, NULL, NULL );/*CB70 2008.4.21*/
			}else{
				strcpy( szAddress, "" );
			}

		}else{
			//Host+Address
			strcpy( szAddress, "" );
		}
		strcpy( pOpestring[nIndex].cMessage, szMessage );
		strcpy( pOpestring[nIndex].cAddress, szAddress );
		nPageOld = pOpemesWork->nPage;
		nIDOld = pOpemesWork->nID;
		i++;
		pOpemesWork++;
//printf("Normal end\n");
	}
	if( fp != NULL ){
		fclose(fp);
	}
	return 0;
}

#if 0

// MODULE   : ReadOpeLogFile
// ABSTRACT : ユーザ操作ログファイルの読込処理
// FUNCTION : I : pprgGlobal	PANEL_RUN_GLOBALのポインタ
//          : I : nPage			ページNo（-1:プロジェクト、-1以外:画面）
//          : I : nID			部品ID
//          : I : nLang			言語種別
//          : O : *szMessage	メッセージ文字列
//          : O : *szAddress	アドレス文字列
// NOTE     : 
// RETURN   : none
// CREATE   : 08-03-03
// UPDATE   : none
static int ReadOpeLogFile(PPANEL_RUN_GLOBAL pprgGlobal, int nPage, int nID, u_int32 nLang, char * szMessage, short nMessageMax, char * szAddress )
{
	char * pProject;
	FILE * fp = NULL;
	int nSize = 0;
	int nMaxSize = 0;

	pProject = NULL;
	
	char szFileName[MAX_PATH];
	TCHAR szDevice[MAX_PATH];
	int		i;
	int		j;
	WORD	nMax;
	WORD	nSwitch;
	int		nFindFlag = 0;

	PANEL_OPELOG_HEAD *		pOpelogHead;
	PANEL_OPELOG_MESSAGE *	pOpelogMessage;
	char *	pOpelogMessageStr;

	PANEL_USER_DLL pudData;
	WORD	nType = 1;

	PANEL_OPELOG_HEAD	   OpelogHead;
	PANEL_OPELOG_MESSAGE   OpelogMessage;
	TCHAR				   szOpelogStringU[128];
	char				   szOpelogString[128];
	ADDRESS_NUM				anWork;

	short					nStringLength;
	short					nStringSum;

	pudData.setprwGlobal(pprgGlobal->getrunwindow());
	pudData.setprgGlobal(pprgGlobal);
	
	if( nPage == -1 ){
		strcpy(szFileName, OPELOGCFG_PROJECT_PATH );

		fp = fopen(szFileName, "rb");

		if( fp != NULL ){
			fseek( fp, 0, SEEK_END);
			nMaxSize = (int)ftell( fp );

			/*サイズチェック2008.3.17*/
			if( nMaxSize < OPELOG_HEAD_STRUCT_LEN + OPELOG_MESSAGE_STRUCT_LEN + OPELOG_MESSAGE_LEN ){
				strcpy( szMessage, "" );
				strcpy( szAddress, "" );
				return 0;
			}

			pProject = (char*)malloc(nMaxSize);
			
			if( pProject != NULL ){
				fseek( fp, 0, SEEK_SET);
				 
				fread( pProject, nMaxSize, 1, fp);

				fclose(fp);

				pOpelogHead = (PANEL_OPELOG_HEAD *)pProject;
			
#ifdef CPU_BIGEND
				chg_PANEL_OPELOG_HEAD(pOpelogHead);
#endif /*CPU_BIGEND*/

				nMax = pOpelogHead->wRegistNum;
				nSwitch = pOpelogHead->wSwitchCount;

				nFindFlag = 0;

				/*0件チェック 2008.3.17*/
				if( nMax != 0 ){
					/*サイズチェック2008.3.17*/
					if( nMaxSize != OPELOG_HEAD_STRUCT_LEN + (OPELOG_MESSAGE_STRUCT_LEN + OPELOG_MESSAGE_LEN * nSwitch) * nMax ){
						strcpy( szMessage, "" );
						strcpy( szAddress, "" );
						return 0;
					}

					for( i = 0; i < nMax; i++ ){
						pOpelogMessage = 	(PANEL_OPELOG_MESSAGE*)(pProject + 
											sizeof(PANEL_OPELOG_HEAD) + 
											(OPELOG_MESSAGE_STRUCT_LEN + OPELOG_MESSAGE_LEN * pOpelogHead->wSwitchCount ) * i);
					
#ifdef CPU_BIGEND
						chg_PANEL_OPELOG_MESSAGE( pOpelogMessage );
#endif /*CPU_BIGEND*/

						pOpelogMessageStr = (char*)pOpelogMessage + OPELOG_MESSAGE_STRUCT_LEN +
											OPELOG_MESSAGE_LEN * nLang;
						if( nID == pOpelogMessage->wMessageId ){
#ifdef CPU_BIGEND
							chg_PANEL_OPELOG_STRING( pOpelogMessageStr );
#endif /*CPU_BIGEND*/
							memcpy(szOpelogStringU, pOpelogMessageStr, OPELOG_MESSAGE_LEN);
							szOpelogStringU[OPELOG_MESSAGE_LEN/2] = NULL;
							
							nStringSum = 0;
							
							for( j = 0; j < OPELOG_MESSAGE_LEN/2; j++ ){
								if( szOpelogStringU[j] != NULL ){
									nStringLength = GetTcharCntW(&szOpelogStringU[j]);
									if( nStringSum + nStringLength <= nMessageMax ){ 
										nStringSum+=nStringLength;
									}else{
										szOpelogStringU[j] = NULL;
										break;
									}
								}
							}

							//Message
							WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szOpelogStringU,
												-1, (LPSTR)szOpelogString, 128, NULL, NULL);
							strcpy( szMessage, szOpelogString );
							//Host+Address
							//Address True/False?	
							if( pOpelogMessage->wType == 1 ){
								memset( &anWork, 0x00, sizeof(anWork));
								cpy_ADDRESS_NUM(&anWork, (char*)pOpelogMessage + 6);
								IPSSChgEndianAdr( (ADDRESS_NUM*)&anWork );
								if( IPSSIsLocalDevice( NULL, &anWork ) ){
									PNLLDStringFromLDStruct((void*)&pudData, &anWork.data.localdevDev, szDevice, nType );
								}else{
									IPSSChangeDeviceString((void*)&pudData,&anWork, szDevice,sizeof(szDevice));
								}
								WideCharToMultiByte( CP_ACP, WC_COMPOSITECHECK, szDevice, -1, szAddress, 17, NULL, NULL );
							}else{
								strcpy( szAddress, "" );
							}
							nFindFlag = 1;
							break;
						}
					}
				}
			}
			free( pProject );
		}
		if( nFindFlag == 0 ){
			strcpy( szMessage, "" );
			strcpy( szAddress, "" );
		}
	}else{
		if( nPage >= 0x1000 ){
			sprintf(szFileName, OPELOGCFG_SHEET_PATH, nPage );
		}else{
			sprintf(szFileName, OPELOGCFG_SCREEN_PATH, nPage );
		}
		fp = fopen(szFileName, "rb");

		if( fp != NULL ){
			fseek( fp, 0, SEEK_END);
			nMaxSize = (int)ftell( fp );

			/*サイズチェック2008.3.17*/
			if( nMaxSize < OPELOG_HEAD_STRUCT_LEN + OPELOG_MESSAGE_STRUCT_LEN + OPELOG_MESSAGE_LEN ){
				strcpy( szMessage, "" );
				strcpy( szAddress, "" );
				return 0;
			}

			fseek( fp, 0, SEEK_SET);

			fread( &OpelogHead, sizeof(PANEL_OPELOG_HEAD), 1, fp);

			nSize = (int)ftell( fp );

#ifdef CPU_BIGEND
			chg_PANEL_OPELOG_HEAD(&OpelogHead);
#endif /*CPU_BIGEND*/

			nMax = OpelogHead.wRegistNum;
			nSwitch = OpelogHead.wSwitchCount;
//			memcpy( &nMax, (char*)&OpelogHead, sizeof(WORD));
//			memcpy( &nSwitch, (char*)&OpelogHead + 4, sizeof(WORD));

			nFindFlag = 0;

			/*0件チェック 2008.3.17*/
			if( nMax != 0 ){
				/*サイズチェック2008.3.17*/
				if( nMaxSize != OPELOG_HEAD_STRUCT_LEN + (OPELOG_MESSAGE_STRUCT_LEN + OPELOG_MESSAGE_LEN * nSwitch) * nMax ){
					strcpy( szMessage, "" );
					strcpy( szAddress, "" );
					return 0;
				}
				for( i = 0; i < nMax; i++ ){
					fread( &OpelogMessage, OPELOG_MESSAGE_STRUCT_LEN, 1, fp);
					nSize = (int)ftell( fp );
#ifdef CPU_BIGEND
					chg_PANEL_OPELOG_MESSAGE( &OpelogMessage );
#endif /*CPU_BIGEND*/
					if( nID == OpelogMessage.wMessageId ){
						fseek( fp, OPELOG_MESSAGE_LEN * nLang, SEEK_CUR);
						fread( szOpelogStringU, OPELOG_MESSAGE_LEN, 1, fp);
						szOpelogStringU[OPELOG_MESSAGE_LEN/2] = NULL;

						nSize = (int)ftell( fp );

#ifdef CPU_BIGEND
						chg_PANEL_OPELOG_STRING( &szOpelogStringU );
#endif /*CPU_BIGEND*/
						nStringSum = 0;
						
						for( j = 0; j < OPELOG_MESSAGE_LEN/2; j++ ){
							if( szOpelogStringU[j] != NULL ){
								nStringLength = GetTcharCntW(&szOpelogStringU[j]);
								if( nStringSum + nStringLength <= nMessageMax ){
									nStringSum+=nStringLength;
								}else{
									szOpelogStringU[j] = NULL;
									break;
								}
							}
						}

						WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szOpelogStringU,
											-1, (LPSTR)szOpelogString, 128, NULL, NULL);
						//Message				
						strcpy( szMessage, szOpelogString );
						//Host+Address
						strcpy( szAddress, "" );
						nFindFlag = 1;
						break;
					}else{
						fseek( fp, OPELOG_MESSAGE_LEN * OpelogHead.wSwitchCount, SEEK_CUR);
						nSize = (int)ftell( fp );
					}
				}
			}
			fclose(fp);
		}
		if( nFindFlag == 0 ){
			strcpy( szMessage, "" );
			strcpy( szAddress, "" );
		}
	}
	return 0;
}

#endif

//////////////////////////////////////////////////////////////////////////////////////////////
/**
 * 履歴データをファイルにセーブする。 \n
 * @param PPANEL_RUN_GLOBAL pprgGlobal　\n
 *      	I: ラン外部変数構造体 \n
 * @param short nType \n
 * 			I: 保存するファイルのログ種別(0:操作ﾛｸﾞ,1:画面切替,2:ﾏｸﾛ実行,3:ｱﾄﾞﾚｽ,4:ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送ﾛｸﾞ
 *
 * @return int 0：正常完了 -1：異常完了 \n
 *              
 * @see IPSSSaveDataLog(),PNLCommTimerProc(),PNLEndDatalog()
 * @note 現状ログの保存は、操作ログ／ﾏｸﾛ実行のログ保存のみ対応
 * @todo 1. 2008/12/25 [NSV820] デバイスデータ転送用種別追加
 * @todo 2. 2016.03.10 [APT15-021] 操作ログ機能改善対応（シート上部品を区別する）
 *
 */
int WINAPI PNLSaveDatalog(PPANEL_RUN_GLOBAL pprgGlobal,short nType)
{
	TCHAR szFname[MAX_PATH+1];
	FILE *fp = NULL;
	PPANEL_OPELOG_DATA pOpelog;
	PPANEL_MERROR_DATA pMerror;
	PANEL_OPELOG_LOGHEADER Lhead;
	PANEL_MERROR_LOGHEADER Mhead;
	int i;
	long lAdrCB,lAdrCW;
	PROJECT_FILE *pprjfileData;				//	プロジェクトデータ
	int nPC = 0;
	short nResult = 0;
	int nRet;

	/*2008.2.8 Start >>*/
	PANEL_USER_DLL	pudData;
	WORD			wVersion;
	char			szCSVName[MAX_PATH+1];
	error_code	nErr;
	time_t 		nTime;
	u_int32  	nTicks;
	struct tm	*ptm;
	char			cMessage[256];
	char			cAddress[256];
	u_int32			nLang=0;			// システム言語

	int						nOpemesMax = 0;
	OPE_MES					Opemes[1024];

	OPE_STRING				cStringAll[1024];
	/*2008.2.8 End <<*/

	/*2008.4.28 CB118 Start >>*/
	char * 			pTemp;
	char			cAddress2[256];
	char			cAddress3[256];
	/*2008.4.28 CB118 End <<*/

	ASSERT(pprgGlobal != NULL);

	//[NSV720]プロジェクトバージョン取得 2008.2.8
	memset(&pudData,0,sizeof(pudData));
	pudData.setprgGlobal( pprgGlobal );

//	wVersion = IPSSGetVersionInfo( &pudData );
	wVersion = IPSSGetProjectVersion( &pudData );/*2008.5.19*/

	/*2008.2.15*/
//	nLang = (u_int32)wincmn->getnSysLangType();

	/*CB84 2008.4.21*/
	nLang = (u_int32)pprgGlobal->getlanguage();

	//Ver4 多言語対応 2002.12.12 >>
	int nCode = pprgGlobal->getprojectdata()->pnlSystem.bCCode;	//文字コード
	WCHAR wBuffer[256];
	char cBuffer[256];
	char cRetCode[3] = { 0x0D, 0x0A, 0x00 };		//改行コード
	WCHAR wRetCode[3] = { 0x000D, 0x000A, 0x0000 };	//改行コード
#ifdef CPU_BIGEND
	int nChgCnt = 0;
#endif /*CPU_BIGEND*/
	//Ver4 多言語対応 2002.12.12 <<

	/* 2000.10.14 s.nakamura システムメモリアクセス準備	*/
	pprjfileData = pprgGlobal->getprojectdata() ;
	lAdrCB = pprjfileData->pnlSystem.lCB;
	lAdrCW = pprjfileData->pnlSystem.lCW;

	if(nType == MACROERROR_LOG_TYPE){
		/// マクロエラーログ用
		pMerror = (PPANEL_MERROR_DATA)pprgGlobal->getmacroerrorlog();
		if(!pMerror) return 0;
		memset(&Mhead,0,sizeof(Mhead));
		Mhead.wVersion = MERRORLOG_VERSION;
		
#ifdef _LINUX
		Mhead.lSize[0] = (pMerror->wFlag & LOG_DATA_RINGED)? pMerror->nMax:(pMerror->nHead+1);
		Mhead.lSize[1] = pMerror->nHead;
#else /*LINUX*/
		Mhead.lSize = (pMerror->wFlag & LOG_DATA_RINGED)? pMerror->nMax:(pMerror->nHead+1);
#endif /*LINUX*/
		
#ifndef	NB_V1//NB_V1:暫定対応NS-V2と動作を一致させるため削除
		if(Mhead.lSize <=0) return 0;
#endif
		Mhead.lOneRecordSize = sizeof(PANEL_MERROR_DATA);
	} else {
		/// 操作、画面切替、マクロ実行、アドレス、デバイスデータ転送ログ用
		pOpelog = (PPANEL_OPELOG_DATA)pprgGlobal->getoperationlog();
		if(!pOpelog) return 0;
		memset(&Lhead,0,sizeof(Lhead));
		if( wVersion >= OPELOG_VERSION_V72 ){/*[NSV720]2008.2.8*/
			Lhead.wVersion = OPELOG_VERSION_V72;
		}else{
			Lhead.wVersion = OPELOG_VERSION;
		}

#ifdef _LINUX
		Lhead.lSize[0] = (pOpelog->wFlag & LOG_DATA_RINGED)? pOpelog->nMax:(pOpelog->nHead+1);
		Lhead.lSize[1] = pOpelog->nHead;
#else /*LINUX*/
		Lhead.lSize = (pOpelog->wFlag & LOG_DATA_RINGED)? pOpelog->nMax:(pOpelog->nHead+1);
#endif /*LINUX*/
		
#ifndef	NB_V1//NB_V1:暫定対応NS-V2と動作を一致させるため削除
		if(Lhead.lSize <=0) return 0;
#endif
		Lhead.lOneRecordSize = sizeof(PANEL_OPELOG_DATA);
	}
	
#ifndef _LINUX
	CHAR szMC[STRING_MAX_CHAR];
	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, pprgGlobal->getprojectdatapath(),
						-1, (LPSTR)szMC, STRING_MAX_CHAR + 1, NULL, NULL);
	_stprintf(szFname, _T("%s\\%s"), pprgGlobal->getprojectdatapath(),DATALOG_FDIR);
#ifdef _WIN32_WCE
	if(waccess(szFname,0)){		// no directory
#else
	if(_taccess(szFname,0)){		// no directory
#endif
		CreateDirectory(szFname,NULL);	
	}
#endif /* _LINUX*/

/* =========================================================================== */
#ifndef _LINUX /* <<<<< APTではBINデータのファイル保存は不要 >>>>> 2000.10.03 */
	// ログファイルのオープン(BIN)  
#ifdef _LINUX

	// logディレクトリが無ければ作成するよう修正 (00.10.28 s.nakamura）
	if (access(MAKE_CSVLOG_PATH, 0)) {		/* no directory		*/
		_os_makdir(MAKE_CSVLOG_PATH, 0, 0);
	}

	if( wVersion >= OPELOG_VERSION_V72 ){/*[NSV720]2008.2.8*/
		if (access(MAKE_CSVLOG_PATH_V72, 0)) {		/* no directory		*/
			_os_makdir(MAKE_CSVLOG_PATH_V72, 0, 0);

		}
	}

	if(nType == MACROERROR_LOG_TYPE){
		fp = fopen(MAKE_MERRORLOG_PATH_FNAME, "wb");
	} else {
		if( wVersion >= OPELOG_VERSION_V72 ){/*[NSV720]2008.2.8*/

			nErr = _os_getime(&nTime, &nTicks);

			ptm = gmtime(&nTime);

			sprintf(szCSVName, MAKE_OPELOG_PATH_FNAME_V72, ptm->tm_year % 100,
														   ptm->tm_mon + 1,
														   ptm->tm_mday,
														   ptm->tm_hour,
														   ptm->tm_min,
														   ptm->tm_sec );

		}else{
			strcpy( szCSVName, MAKE_OPELOG_PATH_FNAME );
		}
		fp = fopen(szCSVName, "wb");
	}
#else /* _LINUX*/
	if(nType == MACROERROR_LOG_TYPE){
		_stprintf(szFname, MAKE_MERRORLOG_PATH_FNAME, pprgGlobal->getprojectdatapath(),DATALOG_FDIR);
	} else {
		_stprintf(szFname, MAKE_OPELOG_PATH_FNAME, pprgGlobal->getprojectdatapath(),DATALOG_FDIR);
	}
#ifdef _WIN32_WCE
	fp = wfopen(szFname, _T("wb"));
#else
	fp = _tfopen(szFname, _T("wb"));
#endif
#endif /* _LINUX*/
	if (fp == NULL) {
		PNLSetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_LOG_ERR_OM + 100, 1, nPC);	/* 履歴操作中エラーを通知 00.10.14 s.nakamura	*/
		return -1;
	}
	if(nType == MACROERROR_LOG_TYPE){
		if(fwrite(&Mhead,sizeof(Mhead),1,fp) != 1) {
			fclose(fp);
			PNLSetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_LOG_ERR_OM + 100, 1, nPC);	/* 履歴操作中エラーを通知 00.10.14 s.nakamura	*/
			return -1;
		}
		// 古い順番にセーブ
		if(pMerror->wFlag & LOG_DATA_RINGED){
			for(i=pMerror->nHead+1;i<pMerror->nMax;i++){
				if(fwrite(&pMerror->pItem[i],sizeof(PANEL_MERROR_DATA),1,fp) != 1) {
					fclose(fp);
					PNLSetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_LOG_ERR_OM + 100, 1, nPC);	/* 履歴操作中エラーを通知 00.10.14 s.nakamura	*/
					return -1;
				}
			}
		}
		if(pMerror->nHead+1 > 0){
			if(fwrite(pMerror->pItem,sizeof(PANEL_MERROR_DATA)*(pMerror->nHead+1),1,fp) != 1) {
				fclose(fp);
				PNLSetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_LOG_ERR_OM + 100, 1, nPC);	/* 履歴操作中エラーを通知 00.10.14 s.nakamura	*/
				return -1;
			}
		}
	} else {
		if(fwrite(&Lhead,sizeof(Lhead),1,fp) != 1) {
			fclose(fp);
			PNLSetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_LOG_ERR_OM + 100, 1, nPC);	/* 履歴操作中エラーを通知 00.10.14 s.nakamura	*/
			return -1;
		}
		// 古い順番にセーブ
		if(pOpelog->wFlag & LOG_DATA_RINGED){
			for(i=pOpelog->nHead+1;i<pOpelog->nMax;i++){
				if(fwrite(&pOpelog->pItem[i],sizeof(PANEL_OPELOG_DATA),1,fp) != 1) {
					fclose(fp);
					PNLSetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_LOG_ERR_OM + 100, 1, nPC);	/* 履歴操作中エラーを通知 00.10.14 s.nakamura	*/
					return -1;
				}
			}
		}
		if(pOpelog->nHead+1 > 0){
			if(fwrite(pOpelog->pItem,sizeof(PANEL_OPELOG_DATA)*(pOpelog->nHead+1),1,fp) != 1) {
				fclose(fp);
				PNLSetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_LOG_ERR_OM + 100, 1, nPC);	/* 履歴操作中エラーを通知 00.10.14 s.nakamura	*/
				return -1;
			}
		}
	}
	fclose(fp);
		
	// ログファイルのオープン(CSV)  
	long lAdrCB=pprgGlobal->getprojectdata()->pnlSystem.lCB;
	if(!PNLGetCB(pprgGlobal, lAdrCB+PANEL_SYSCB_SAVE_CSVFILE, 0)) return 0;
		
#endif /* LINUX <<<<< APTではBINデータのファイル保存は不要 >>>>> 2000.10.03   */
/* =========================================================================== */

#ifdef FILETIME_VERSION
	FILETIME ftLocal;
#endif
	SYSTEMTIME stTime;

#ifdef _LINUX
	fp = NULL;	/* accessでCFが無い場合にﾌｧｲﾙﾎﾟｲﾝﾀに不定値が入ったままになるのでｸﾘｱする */
	// logディレクトリが無ければ作成するよう修正 (00.10.28 s.nakamura）
//===========================================================================
// NSV3 Porting: USB support,if USB selected then make directory for usb only
//===========================================================================

//[NSV3 Porting] creating directory for Error Log
#ifdef _LINUX
	if(nType == MACROERROR_LOG_TYPE){
		if(IsUSBDestination("ErrorLog")){
			//TODO(NB_V1):SDカード対応する
			if (!access("/uat0", 0)){
				mkdir("/uat0/log",0700);
			}
		}else{
			if (access(MAKE_CSVLOG_PATH, 0)) {
				CF_makdir(MAKE_CSVLOG_PATH, 0, 0);
			}
		}
	}

	//[NSV3 Porting] creating directory for Operation Log
	else if( wVersion >= OPELOG_VERSION_V72 ){/*[NSV720]2008.2.8*/
#else
	if( wVersion >= OPELOG_VERSION_V72 ){/*[NSV720]2008.2.8*/
#endif

		//===============================================================
		//[NSV3 Porting]:: USB support
		//===============================================================
#ifdef _LINUX
// [NSV3 Porting] if USB selected
		if(IsUSBDestination("OperationLog")){
			//TODO(NB_V1):SDカード対応する
			if (!access("/uat0", 0)){
				if (access(MAKE_CSVLOG_PATH_V72_USB, 0)){
					mkdir("/uat0/log",0700);
					mkdir(MAKE_CSVLOG_PATH_V72_USB,0700);
				}
		}
	}
#endif
		//===============================================================
		//[NSV3 Porting]:: Directory changes
		//===============================================================

#ifndef _LINUX
// [NSV3 Porting] if  no directory then access directory
		if (access(MAKE_CSVLOG_PATH_V72, S_IFDIR)) {
#else
		else if (access(MAKE_CSVLOG_PATH_V72, 0)) {
#endif
#ifndef _LINUX
			if( CF_makdir(MAKE_CSVLOG_PATH_V72, 0, 0) != 0 ){
				nResult = -2;
				goto FILE_ERR;
			}
#else
			CF_makdir(MAKE_CSVLOG_PATH, 0, 0);
			CF_makdir(MAKE_CSVLOG_PATH_V72, 0, 0);
#endif
		}
	}

	if(nType == MACROERROR_LOG_TYPE){
		if(nCode){
//====================================================
// [NSV3 Porting]:USB support and error log was not working for memory card
//====================================================
#ifdef _LINUX
#ifndef _LINUX
			if (!access(MAKE_CSVLOG_PATH_USB, 0))
#else
			if (IsUSBDestination("ErrorLog") && !access(MAKE_CSVLOG_PATH_USB, 0))
#endif //_LINUX
				//TODO(NB_V1):SDカード対応する：仕様の確認も必要そう
				fp = CF_open(MAKE_MERRORLOG_PATH_TFNAME_USB, "wb");
			else
#endif
			fp = CF_open(MAKE_MERRORLOG_PATH_TFNAME, "wb");
		}else{
//====================================================
// [NSV3 Porting]:USB support
//====================================================
#ifdef _LINUX

#ifndef _LINUX
			if (!access(MAKE_CSVLOG_PATH_USB, 0))
#else
			if (IsUSBDestination("ErrorLog") && !access(MAKE_CSVLOG_PATH_USB, 0))
#endif
				//TODO(NB_V1):SDカード対応する：仕様の確認も必要そう
				fp = CF_open(MAKE_MERRORLOG_PATH_TFNAME_USB, "w");
			else
#endif
				fp = CF_open(MAKE_MERRORLOG_PATH_TFNAME, "w");
		}
	} else {
		if( wVersion >= OPELOG_VERSION_V72 ){/*[NSV720]2008.2.8*/

			nErr = _os_getime(&nTime, &nTicks);

			ptm = gmtime(&nTime);
//====================================================
// [NSV3 Porting]:USB support
//====================================================
#ifdef _LINUX
#ifndef _LINUX
			if (!access(MAKE_CSVLOG_PATH_USB, 0))
#else
//[NSV3 Porting]: condition for operation log
			if (IsUSBDestination("OperationLog") && !access(MAKE_CSVLOG_PATH_USB, 0))
#endif
				//TODO(NB_V1):SDカード対応する：仕様の確認も必要そう
				sprintf(szCSVName, MAKE_OPELOG_PATH_TFNAME_V72_USB, ptm->tm_year % 100,
																		   ptm->tm_mon + 1,
																		   ptm->tm_mday,
																		   ptm->tm_hour,
																		   ptm->tm_min,
																		   ptm->tm_sec );
			else
#endif
			sprintf(szCSVName, MAKE_OPELOG_PATH_TFNAME_V72, ptm->tm_year % 100,
														   ptm->tm_mon + 1,
														   ptm->tm_mday,
														   ptm->tm_hour,
														   ptm->tm_min,
														   ptm->tm_sec );
		}else{
//====================================================
// [NSV3 Porting]:USB support
//====================================================
#ifdef _LINUX
#ifndef _LINUX
			if (!access(MAKE_CSVLOG_PATH_USB, 0))
#else
//[NSV3 Porting]: condition for operation log
			if (IsUSBDestination("OperationLog") && !access(MAKE_CSVLOG_PATH_USB, 0))
#endif
				//TODO(NB_V1):SDカード対応する：仕様の確認も必要そう
				strcpy( szCSVName, MAKE_OPELOG_PATH_TFNAME_USB );
			else
#endif
			strcpy( szCSVName, MAKE_OPELOG_PATH_TFNAME );
		}
		if(nCode){
//====================================================
// [NSV3 Porting] DO not save data for operation log if card is locked/not present
//====================================================
#ifndef _LINUX			
			fp = fopen(szCSVName, "wb");
#else
			fp = CF_open(szCSVName, "wb");
#endif			
		}else{
#ifndef _LINUX			
			fp = fopen(szCSVName, "w");
#else			
			fp = CF_open(szCSVName, "w");
#endif	
		}
	}
#else /* _LINUX*/
	if(nType == MACROERROR_LOG_TYPE){
		_stprintf(szFname, MAKE_MERRORLOG_PATH_TFNAME, pprgGlobal->getprojectdatapath(),DATALOG_FDIR);
	} else {
		_stprintf(szFname, MAKE_OPELOG_PATH_TFNAME, pprgGlobal->getprojectdatapath(),DATALOG_FDIR);
	}
#ifdef _WIN32_WCE
	fp = wfopen(szFname, _T("w"));
#else
	fp = _tfopen(szFname, _T("w"));
#endif
#endif /* _LINUX*/
	if (fp == NULL) {
		nResult = -2;
		goto FILE_ERR;
	}

	//Ver4 多言語対応 2002.12.12 >>
	//ユニコードヘッダ書き込み
	if(nCode){	//ユニコード
		WORD wHeader = 0xfeff;
#ifdef CPU_BIGEND
		IPSSChgEndian16((short*)&wHeader);
#endif /*CPU_BIGEND*/

		if(fwrite(&wHeader,sizeof(WORD),1,fp) !=1){
			nResult = -2;
			goto FILE_ERR;
		}
	}
	//Ver4 多言語対応 2002.12.12 <<

	/// ログ種別毎にフォーマットを変えて保存する
	if(nType == MACROERROR_LOG_TYPE){
		/// マクロエラーログ用
		// 古い順番にセーブ
		if(nCode){
			sprintf(cBuffer,"Date&Time,Page,ID,Event,Error");
			MultiByteToWideChar(CP_ACP,MB_PRECOMPOSED,cBuffer,-1,wBuffer,sizeof(wBuffer)/sizeof(WCHAR));
			if((nRet = fputws((const wchar_t *)wBuffer,fp)) >= 0){
				nRet = fputws((const wchar_t *)wRetCode,fp);
			}
		}else{
			nRet = fprintf(fp,"Date&Time,Page,ID,Event,Error");
			if(nRet >= 0){
				nRet = fputs(cRetCode,fp);
			}
		}
		if(nRet < 0){
			nResult = -2;
			goto FILE_ERR;
		}

		if(pMerror->wFlag & LOG_DATA_RINGED){
			for(i=pMerror->nHead+1;i<pMerror->nMax;i++){
#ifdef FILETIME_VERSION
				FileTimeToLocalFileTime( &pMerror->pItem[i].fTime, &ftLocal );
				FileTimeToSystemTime( &ftLocal, &stTime ); 
#else
				IPSSTimeToSystemTime(&pMerror->pItem[i].fTime, &stTime ); 
#endif
				if(nCode){
					// todo 7. [APT15-021]シート上の部品操作ログを区別させるため、シートNoを部品で保持する。
					if( pMerror->pItem[i].nSheetNo > 0 ) {
						sprintf(cBuffer,"%d/%02d/%02d %02d:%02d:%02d,S%d:%d,%d,%d,%d",
									stTime.wYear,stTime.wMonth,stTime.wDay,stTime.wHour,stTime.wMinute,stTime.wSecond,
									pMerror->pItem[i].nPage,pMerror->pItem[i].nSheetNo-1,pMerror->pItem[i].nID,pMerror->pItem[i].nEventNo,pMerror->pItem[i].nErrorNo);
					} else {
						sprintf(cBuffer,"%d/%02d/%02d %02d:%02d:%02d,%d,%d,%d,%d",
									stTime.wYear,stTime.wMonth,stTime.wDay,stTime.wHour,stTime.wMinute,stTime.wSecond,
									pMerror->pItem[i].nPage,pMerror->pItem[i].nID,pMerror->pItem[i].nEventNo,pMerror->pItem[i].nErrorNo);
					}
					MultiByteToWideChar(CP_ACP,MB_PRECOMPOSED,cBuffer,-1,wBuffer,sizeof(wBuffer)/sizeof(WCHAR));
					if((nRet = fputws((const wchar_t *)wBuffer,fp)) >= 0){
						nRet = fputws((const wchar_t *)wRetCode,fp);
					}
				}else{
					// todo 7. [APT15-021]シート上の部品操作ログを区別させるため、シートNoを部品で保持する。
					if( pMerror->pItem[i].nSheetNo > 0 ) {
						nRet = fprintf(fp,"%d/%02d/%02d %02d:%02d:%02d,S%d:%d,%d,%d,%d",
						stTime.wYear,stTime.wMonth,stTime.wDay,stTime.wHour,stTime.wMinute,stTime.wSecond,
									pMerror->pItem[i].nPage,pMerror->pItem[i].nSheetNo-1,pMerror->pItem[i].nID,pMerror->pItem[i].nEventNo,pMerror->pItem[i].nErrorNo);
					} else {
						nRet = fprintf(fp,"%d/%02d/%02d %02d:%02d:%02d,%d,%d,%d,%d",
						stTime.wYear,stTime.wMonth,stTime.wDay,stTime.wHour,stTime.wMinute,stTime.wSecond,
									pMerror->pItem[i].nPage,pMerror->pItem[i].nID,pMerror->pItem[i].nEventNo,pMerror->pItem[i].nErrorNo);
					}
					if(nRet >= 0){
						nRet = fputs(cRetCode,fp);
					}
				}				
				if(nRet < 0){
					nResult = -2;
					goto FILE_ERR;
				}
			}
		}
		if(pMerror->nHead+1 > 0){
			for(i=0;i<pMerror->nHead+1;i++){
#ifdef FILETIME_VERSION
				FileTimeToLocalFileTime( &pMerror->pItem[i].fTime, &ftLocal );
				FileTimeToSystemTime( &ftLocal, &stTime ); 
#else
				IPSSTimeToSystemTime(&pMerror->pItem[i].fTime, &stTime ); 
#endif
				if(nCode){
					// todo 7. [APT15-021]シート上の部品操作ログを区別させるため、シートNoを部品で保持する。
					if( pMerror->pItem[i].nSheetNo > 0 ) {
						sprintf(cBuffer,"%d/%02d/%02d %02d:%02d:%02d,S%d:%d,%d,%d,%d",
								stTime.wYear,stTime.wMonth,stTime.wDay,stTime.wHour,stTime.wMinute,stTime.wSecond,
									pMerror->pItem[i].nPage,pMerror->pItem[i].nSheetNo-1,pMerror->pItem[i].nID,pMerror->pItem[i].nEventNo,pMerror->pItem[i].nErrorNo);
					} else {
						sprintf(cBuffer,"%d/%02d/%02d %02d:%02d:%02d,%d,%d,%d,%d",
								stTime.wYear,stTime.wMonth,stTime.wDay,stTime.wHour,stTime.wMinute,stTime.wSecond,
									pMerror->pItem[i].nPage,pMerror->pItem[i].nID,pMerror->pItem[i].nEventNo,pMerror->pItem[i].nErrorNo);
					}
					MultiByteToWideChar(CP_ACP,MB_PRECOMPOSED,cBuffer,-1,wBuffer,sizeof(wBuffer)/sizeof(WCHAR));
					if((nRet = fputws((const wchar_t *)wBuffer,fp)) >= 0){
						nRet = fputws((const wchar_t *)wRetCode,fp);
					}
				}else{
					// todo 7. [APT15-021]シート上の部品操作ログを区別させるため、シートNoを部品で保持する。
					if( pMerror->pItem[i].nSheetNo > 0 ) {
						nRet = fprintf(fp,"%d/%02d/%02d %02d:%02d:%02d,S%d:%d,%d,%d,%d",
									stTime.wYear,stTime.wMonth,stTime.wDay,stTime.wHour,stTime.wMinute,stTime.wSecond,
									pMerror->pItem[i].nPage,pMerror->pItem[i].nSheetNo-1,pMerror->pItem[i].nID,pMerror->pItem[i].nEventNo,pMerror->pItem[i].nErrorNo);
					} else {
						nRet = fprintf(fp,"%d/%02d/%02d %02d:%02d:%02d,%d,%d,%d,%d",
									stTime.wYear,stTime.wMonth,stTime.wDay,stTime.wHour,stTime.wMinute,stTime.wSecond,
									pMerror->pItem[i].nPage,pMerror->pItem[i].nID,pMerror->pItem[i].nEventNo,pMerror->pItem[i].nErrorNo);
					}
					if(nRet >= 0){
						nRet = fputs(cRetCode,fp);
					}
				}
				if(nRet < 0){
					nResult = -2;
					goto FILE_ERR;
				}
			}
		}
	} else {
		/// 操作、画面切替、マクロ実行、アドレス、デバイスデータ転送ログ用
		/*[NSV720]2008.2.22*/
		memset( cMessage, 0x00, sizeof(cMessage));
		memset( cAddress, 0x00, sizeof(cAddress));
		// 古い順番にセーブ
		if(nCode){
			if( wVersion >= OPELOG_VERSION_V72 ){/*[NSV720]2008.2.8*/
				sprintf(cBuffer,"Date&Time,O,Message,Page,ID,Event");
			}else{
				sprintf(cBuffer,"Date&Time,O,Page,ID,Event");
			}
			MultiByteToWideChar(CP_ACP,MB_PRECOMPOSED,cBuffer,-1,wBuffer,sizeof(wBuffer)/sizeof(WCHAR));
			if((nRet = fputws((const wchar_t *)wBuffer,fp)) >= 0){
				nRet = fputws((const wchar_t *)wRetCode,fp);
			}
		}else{
			if( wVersion >= OPELOG_VERSION_V72 ){/*[NSV720]2008.2.8*/
				nRet = fprintf(fp,"Date&Time,O,Message,Page,ID,Event");
			}else{
				nRet = fprintf(fp,"Date&Time,O,Page,ID,Event");
			}
			if(nRet >= 0){
				nRet = fputs(cRetCode,fp);
			}
		}
		if(nRet < 0){
#if 0
// CFアクセス関数変更対応 2002.04.03 T.Shimizu */
//			fclose(fp);
			if(nType == MACROERROR_LOG_TYPE){
						CF_close(fp, MAKE_MERRORLOG_PATH_TFNAME, "w");// CFアクセス関数変更対応 2002.04.03 T.Shimizu
						CF_delete(MAKE_MERRORLOG_PATH_TFNAME,S_IWRITE);
			} else {
						CF_close(fp, MAKE_OPELOG_PATH_TFNAME, "w");
						CF_delete(MAKE_OPELOG_PATH_TFNAME,S_IWRITE);
			}
			PNLSetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_LOG_ERR_OM + 100, 1, nPC);	/* 履歴操作中エラーを通知 00.10.14 s.nakamura	*/
			return -2;
#else
			nResult = -2;
			goto FILE_ERR;
#endif
		}
		if(nCode){
			if( wVersion >= OPELOG_VERSION_V72 ){/*[NSV720]2008.2.8*/
				sprintf(cBuffer,"Date&Time,P,Message,OldPage,NewPage");
			}else{
				sprintf(cBuffer,"Date&Time,P,OldPage,NewPage");
			}
			MultiByteToWideChar(CP_ACP,MB_PRECOMPOSED,cBuffer,-1,wBuffer,sizeof(wBuffer)/sizeof(WCHAR));
			if((nRet = fputws((const wchar_t *)wBuffer,fp)) >= 0){
				nRet = fputws((const wchar_t *)wRetCode,fp);
			}
		}else{
			if( wVersion >= OPELOG_VERSION_V72 ){/*[NSV720]2008.2.8*/
				nRet = fprintf(fp,"Date&Time,P,Message,OldPage,NewPage");
			}else{
				nRet = fprintf(fp,"Date&Time,P,OldPage,NewPage");
			}
			if(nRet >= 0){
				nRet = fputs(cRetCode,fp);
			}
		}
		if(nRet < 0){
			nResult = -2;
			goto FILE_ERR;
		}
		if(nCode){
			if( wVersion >= OPELOG_VERSION_V72 ){/*[NSV720]2008.2.8*/
				sprintf(cBuffer,"Date&Time,M,Message,Page,ID,Event");
			}else{
				sprintf(cBuffer,"Date&Time,M,Page,ID,Event");
			}
			MultiByteToWideChar(CP_ACP,MB_PRECOMPOSED,cBuffer,-1,wBuffer,sizeof(wBuffer)/sizeof(WCHAR));
			if((nRet = fputws((const wchar_t *)wBuffer,fp)) >= 0){
				nRet = fputws((const wchar_t *)wRetCode,fp);
			}
		}else{
			if( wVersion >= OPELOG_VERSION_V72 ){/*[NSV720]2008.2.8*/
				nRet = fprintf(fp,"Date&Time,M,Message,Page,ID,Event");
			}else{
				nRet = fprintf(fp,"Date&Time,M,Page,ID,Event");
			}
			if(nRet >= 0){
				nRet = fputs(cRetCode,fp);
			}
		}
		if(nRet < 0){	
			nResult = -2;
			goto FILE_ERR;
		}
		/*2008.2.22*/
		if( wVersion >= OPELOG_VERSION_V72 ){/*[NSV720]2008.2.8*/
			if(nCode){
//				sprintf(cBuffer,"Date&Time,A,Message,Host&Address,ID,Event");/*2008.4.28 CB118*/
				sprintf(cBuffer,"Date&Time,A,Message,Host,Address,Event");
				MultiByteToWideChar(CP_ACP,MB_PRECOMPOSED,cBuffer,-1,wBuffer,sizeof(wBuffer)/sizeof(WCHAR));
				if((nRet = fputws((const wchar_t *)wBuffer,fp)) >= 0){
					nRet = fputws((const wchar_t *)wRetCode,fp);
				}
			}else{
//				nRet = fprintf(fp,"Date&Time,A,Message,Host&Address,ID,Event");/*2008.4.28 CB118*/
				nRet = fprintf(fp,"Date&Time,A,Message,Host,Address,Event");
				if(nRet >= 0){
					nRet = fputs(cRetCode,fp);
				}
			}
			if(nRet < 0){	
				nResult = -2;
				goto FILE_ERR;
			}
		}
		/// todo 1. [NSV820] デバイスデータ転送用ヘッダ情報出力
		if( wVersion >= OPELOG_VERSION_V82 ){	// デバイスデータ転送出力は、V820以上のデータのみ
			if(nCode){
				sprintf(cBuffer,"Date&Time,D,Message,Group,Item,Error");
				MultiByteToWideChar(CP_ACP,MB_PRECOMPOSED,cBuffer,-1,wBuffer,sizeof(wBuffer)/sizeof(WCHAR));
				if((nRet = fputws((const wchar_t *)wBuffer,fp)) >= 0){
					nRet = fputws((const wchar_t *)wRetCode,fp);
				}
			}else{
				nRet = fprintf(fp,"Date&Time,D,Message,Group,Item,Error");
				if(nRet >= 0){
					nRet = fputs(cRetCode,fp);
				}
			}
			if(nRet < 0){	
				nResult = -2;
				goto FILE_ERR;
			}
		}
		if(pOpelog->wFlag & LOG_DATA_RINGED){
			/*ファイル読み込み対象を蓄積*/
			nOpemesMax = 0;
			for(i=pOpelog->nHead+1;i<pOpelog->nMax;i++){
				if ( pOpelog->pItem[i].nType == OPERATION_LOG_TYPE ){
					// todo 2. [APT15-021]ページとシート併用出力するように仕様変更
					if( pOpelog->pItem[i].data.operation.nSheetNo > 0 ) {
						Opemes[nOpemesMax].nPage = PNLGetSheetPage(pOpelog->pItem[i].data.operation.nSheetNo);
					} else {
						Opemes[nOpemesMax].nPage = pOpelog->pItem[i].data.operation.nPage;
					}
					Opemes[nOpemesMax].nID = pOpelog->pItem[i].data.operation.nID;
					Opemes[nOpemesMax].nIndex = i;
					nOpemesMax++;
				}else
				if ( pOpelog->pItem[i].nType == ADDRESS_LOG_TYPE ){
					Opemes[nOpemesMax].nPage = -1;
					Opemes[nOpemesMax].nID = pOpelog->pItem[i].data.address.nID;
					Opemes[nOpemesMax].nIndex = i;
					nOpemesMax++;
				}
				/// todo 1. [NSV820] デバイスデータ転送は、メッセージ設定できないため何もしない
			}
			qsort(Opemes,nOpemesMax,sizeof(OPE_MES),CompOpeMes);

			memset( cStringAll, 0x00, sizeof(cStringAll));
			ReadOpeLogFileAll(pprgGlobal, Opemes, nOpemesMax, nLang, 2, cStringAll );

			for(i=pOpelog->nHead+1;i<pOpelog->nMax;i++){
#ifdef FILETIME_VERSION
				FileTimeToLocalFileTime( &pOpelog->pItem[i].fTime, &ftLocal );
				FileTimeToSystemTime( &ftLocal, &stTime );
#else
				IPSSTimeToSystemTime( &pOpelog->pItem[i].fTime, &stTime );
#endif
				switch(pOpelog->pItem[i].nType){
					case OPERATION_LOG_TYPE:
						if(nCode){
							if( wVersion >= OPELOG_VERSION_V72 ){/*[NSV720]2008.2.8*/
								/*メッセージ取得関数呼出 2008.2.15*/
//								ReadOpeLogFile(	pprgGlobal,
//												pOpelog->pItem[i].data.operation.nPage,
//												pOpelog->pItem[i].data.operation.nID,
//												nLang, cMessage, 255, cAddress );

								strcpy( cMessage, cStringAll[i].cMessage);
								strcpy( cAddress, cStringAll[i].cAddress);

								// todo 7. [APT15-021]シート上の部品操作ログを区別させるため、シートNoを部品で保持する。
								if( pOpelog->pItem[i].data.operation.nSheetNo > 0 ) {
									sprintf(cBuffer,"%d/%02d/%02d %02d:%02d:%02d,O,%s,S%d:%d,ID%d,EV%d",
												stTime.wYear,stTime.wMonth,stTime.wDay,stTime.wHour,stTime.wMinute,stTime.wSecond,
												cMessage,
												pOpelog->pItem[i].data.operation.nPage,pOpelog->pItem[i].data.operation.nSheetNo-1,
												pOpelog->pItem[i].data.operation.nID,pOpelog->pItem[i].data.operation.nEventNo);
								} else {
									sprintf(cBuffer,"%d/%02d/%02d %02d:%02d:%02d,O,%s,P%d,ID%d,EV%d",
												stTime.wYear,stTime.wMonth,stTime.wDay,stTime.wHour,stTime.wMinute,stTime.wSecond,
												cMessage,
												pOpelog->pItem[i].data.operation.nPage,pOpelog->pItem[i].data.operation.nID,pOpelog->pItem[i].data.operation.nEventNo);
								}
							}else{
								// todo 7. [APT15-021]シート上の部品操作ログを区別させるため、シートNoを部品で保持する。
								if( pOpelog->pItem[i].data.operation.nSheetNo > 0 ) {
									sprintf(cBuffer,"%d/%02d/%02d %02d:%02d:%02d,O,S%d:%d,ID%d,EV%d",
												stTime.wYear,stTime.wMonth,stTime.wDay,stTime.wHour,stTime.wMinute,stTime.wSecond,
												pOpelog->pItem[i].data.operation.nPage,pOpelog->pItem[i].data.operation.nSheetNo-1,
												pOpelog->pItem[i].data.operation.nID,pOpelog->pItem[i].data.operation.nEventNo);
								} else {
									sprintf(cBuffer,"%d/%02d/%02d %02d:%02d:%02d,O,P%d,ID%d,EV%d",
												stTime.wYear,stTime.wMonth,stTime.wDay,stTime.wHour,stTime.wMinute,stTime.wSecond,
												pOpelog->pItem[i].data.operation.nPage,pOpelog->pItem[i].data.operation.nID,pOpelog->pItem[i].data.operation.nEventNo);
								}
							}
							MultiByteToWideChar(CP_ACP,MB_PRECOMPOSED,cBuffer,-1,wBuffer,sizeof(wBuffer)/sizeof(WCHAR));
							if((nRet = fputws((const wchar_t *)wBuffer,fp)) >= 0){
								nRet = fputws((const wchar_t *)wRetCode,fp);
							}
						}else{
							if( wVersion >= OPELOG_VERSION_V72 ){/*[NSV720]2008.2.8*/
								/*メッセージ取得関数呼出 2008.2.15*/
//								ReadOpeLogFile(	pprgGlobal,
//												pOpelog->pItem[i].data.operation.nPage,
//												pOpelog->pItem[i].data.operation.nID,
//												nLang, cMessage, 255, cAddress );

								strcpy( cMessage, cStringAll[i].cMessage);
								strcpy( cAddress, cStringAll[i].cAddress);

								// todo 7. [APT15-021]シート上の部品操作ログを区別させるため、シートNoを部品で保持する。
								if( pOpelog->pItem[i].data.operation.nSheetNo > 0 ) {
									nRet = fprintf(fp,"%d/%02d/%02d %02d:%02d:%02d,O,%s,S%d:%d,ID%d,EV%d",
												stTime.wYear,stTime.wMonth,stTime.wDay,stTime.wHour,stTime.wMinute,stTime.wSecond,
												cMessage,
												pOpelog->pItem[i].data.operation.nPage,pOpelog->pItem[i].data.operation.nSheetNo-1,
												pOpelog->pItem[i].data.operation.nID,pOpelog->pItem[i].data.operation.nEventNo);
								} else {
									nRet = fprintf(fp,"%d/%02d/%02d %02d:%02d:%02d,O,%s,P%d,ID%d,EV%d",
												stTime.wYear,stTime.wMonth,stTime.wDay,stTime.wHour,stTime.wMinute,stTime.wSecond,
												cMessage,
												pOpelog->pItem[i].data.operation.nPage,pOpelog->pItem[i].data.operation.nID,pOpelog->pItem[i].data.operation.nEventNo);
								}
							}else{
								// todo 7. [APT15-021]シート上の部品操作ログを区別させるため、シートNoを部品で保持する。
								if( pOpelog->pItem[i].data.operation.nSheetNo > 0 ) {
									nRet = fprintf(fp,"%d/%02d/%02d %02d:%02d:%02d,O,S%d:%d,ID%d,EV%d",
												stTime.wYear,stTime.wMonth,stTime.wDay,stTime.wHour,stTime.wMinute,stTime.wSecond,
												pOpelog->pItem[i].data.operation.nPage,pOpelog->pItem[i].data.operation.nSheetNo-1,
												pOpelog->pItem[i].data.operation.nID,pOpelog->pItem[i].data.operation.nEventNo);
								} else {
									nRet = fprintf(fp,"%d/%02d/%02d %02d:%02d:%02d,O,P%d,ID%d,EV%d",
												stTime.wYear,stTime.wMonth,stTime.wDay,stTime.wHour,stTime.wMinute,stTime.wSecond,
												pOpelog->pItem[i].data.operation.nPage,pOpelog->pItem[i].data.operation.nID,pOpelog->pItem[i].data.operation.nEventNo);
								}
							}
							if(nRet >= 0){
								nRet = fputs(cRetCode,fp);
							}
						}
						if(nRet < 0){
							nResult = -2;
							goto FILE_ERR;
						}
						break;
					case PAGECHANGE_LOG_TYPE:
						if(nCode){
							if( wVersion >= OPELOG_VERSION_V72 ){/*[NSV720]2008.2.8*/
								memset(cMessage,0x00, sizeof(cMessage));
								sprintf(cBuffer,"%d/%02d/%02d %02d:%02d:%02d,P,%s,%d,%d",
											stTime.wYear,stTime.wMonth,stTime.wDay,stTime.wHour,stTime.wMinute,stTime.wSecond,
											cMessage,
											pOpelog->pItem[i].data.page.nOldPage,pOpelog->pItem[i].data.page.nNewPage);
							}else{
								sprintf(cBuffer,"%d/%02d/%02d %02d:%02d:%02d,P,%d,%d",
											stTime.wYear,stTime.wMonth,stTime.wDay,stTime.wHour,stTime.wMinute,stTime.wSecond,
											pOpelog->pItem[i].data.page.nOldPage,pOpelog->pItem[i].data.page.nNewPage);
							}
							MultiByteToWideChar(CP_ACP,MB_PRECOMPOSED,cBuffer,-1,wBuffer,sizeof(wBuffer)/sizeof(WCHAR));
							nRet = fputws((const wchar_t *)wBuffer,fp);
						}else{
							if( wVersion >= OPELOG_VERSION_V72 ){/*[NSV720]2008.2.8*/
								memset(cMessage,0x00, sizeof(cMessage));
								nRet = fprintf(fp,"%d/%02d/%02d %02d:%02d:%02d,P,%s,%d,%d\n",
											stTime.wYear,stTime.wMonth,stTime.wDay,stTime.wHour,stTime.wMinute,stTime.wSecond,
											cMessage,
											pOpelog->pItem[i].data.page.nOldPage,pOpelog->pItem[i].data.page.nNewPage);
							}else{
								nRet = fprintf(fp,"%d/%02d/%02d %02d:%02d:%02d,P,%d,%d\n",
											stTime.wYear,stTime.wMonth,stTime.wDay,stTime.wHour,stTime.wMinute,stTime.wSecond,
											cMessage,
											pOpelog->pItem[i].data.page.nOldPage,pOpelog->pItem[i].data.page.nNewPage);
							}
						}
						if(nRet < 0){
							nResult = -2;
							goto FILE_ERR;
						}
						break;
					case MACROEXEC_LOG_TYPE:
						if(nCode){
							if( wVersion >= OPELOG_VERSION_V72 ){/*[NSV720]2008.2.8*/
								memset(cMessage,0x00, sizeof(cMessage));
								// todo 7. [APT15-021]シート上の部品操作ログを区別させるため、シートNoを部品で保持する。
								if( pOpelog->pItem[i].data.macro.nSheetNo > 0 ) {
									sprintf(cBuffer,"%d/%02d/%02d %02d:%02d:%02d,M,%s,S%d:%d,ID%d,EV%d",
												stTime.wYear,stTime.wMonth,stTime.wDay,stTime.wHour,stTime.wMinute,stTime.wSecond,
												cMessage,
												pOpelog->pItem[i].data.macro.nPage,pOpelog->pItem[i].data.macro.nSheetNo-1,
												pOpelog->pItem[i].data.macro.nID,pOpelog->pItem[i].data.macro.nEventNo);
								} else {
									sprintf(cBuffer,"%d/%02d/%02d %02d:%02d:%02d,M,%s,P%d,ID%d,EV%d",
												stTime.wYear,stTime.wMonth,stTime.wDay,stTime.wHour,stTime.wMinute,stTime.wSecond,
												cMessage,
												pOpelog->pItem[i].data.macro.nPage,pOpelog->pItem[i].data.macro.nID,pOpelog->pItem[i].data.macro.nEventNo);
								}
							}else{
								// todo 7. [APT15-021]シート上の部品操作ログを区別させるため、シートNoを部品で保持する。
								if( pOpelog->pItem[i].data.macro.nSheetNo > 0 ) {
									sprintf(cBuffer,"%d/%02d/%02d %02d:%02d:%02d,M,S%d:%d,ID%d,EV%d",
												stTime.wYear,stTime.wMonth,stTime.wDay,stTime.wHour,stTime.wMinute,stTime.wSecond,
												pOpelog->pItem[i].data.macro.nPage, pOpelog->pItem[i].data.macro.nSheetNo-1,
												pOpelog->pItem[i].data.macro.nID,pOpelog->pItem[i].data.macro.nEventNo);
								} else {
									sprintf(cBuffer,"%d/%02d/%02d %02d:%02d:%02d,M,P%d,ID%d,EV%d",
												stTime.wYear,stTime.wMonth,stTime.wDay,stTime.wHour,stTime.wMinute,stTime.wSecond,
												pOpelog->pItem[i].data.macro.nPage, pOpelog->pItem[i].data.macro.nID,pOpelog->pItem[i].data.macro.nEventNo);
								}
							}
							MultiByteToWideChar(CP_ACP,MB_PRECOMPOSED,cBuffer,-1,wBuffer,sizeof(wBuffer)/sizeof(WCHAR));
							if((nRet = fputws((const wchar_t *)wBuffer,fp)) >= 0){
								nRet = fputws((const wchar_t *)wRetCode,fp);
							}
						}else{
							if( wVersion >= OPELOG_VERSION_V72 ){/*[NSV720]2008.2.8*/
								memset(cMessage,0x00, sizeof(cMessage));
								// todo 7. [APT15-021]シート上の部品操作ログを区別させるため、シートNoを部品で保持する。
								if( pOpelog->pItem[i].data.macro.nSheetNo > 0 ) {
									nRet = fprintf(fp,"%d/%02d/%02d %02d:%02d:%02d,M,%s,S%d:%d,ID%d,EV%d",
												stTime.wYear,stTime.wMonth,stTime.wDay,stTime.wHour,stTime.wMinute,stTime.wSecond,
												cMessage,
												pOpelog->pItem[i].data.macro.nPage,pOpelog->pItem[i].data.macro.nSheetNo-1,
												pOpelog->pItem[i].data.macro.nID,pOpelog->pItem[i].data.macro.nEventNo);
								} else {
									nRet = fprintf(fp,"%d/%02d/%02d %02d:%02d:%02d,M,%s,P%d,ID%d,EV%d",
												stTime.wYear,stTime.wMonth,stTime.wDay,stTime.wHour,stTime.wMinute,stTime.wSecond,
												cMessage,
												pOpelog->pItem[i].data.macro.nPage,pOpelog->pItem[i].data.macro.nID,pOpelog->pItem[i].data.macro.nEventNo);
								}
							}else{
								// todo 7. [APT15-021]シート上の部品操作ログを区別させるため、シートNoを部品で保持する。
								if( pOpelog->pItem[i].data.macro.nSheetNo > 0 ) {
									nRet = fprintf(fp,"%d/%02d/%02d %02d:%02d:%02d,M,S%d:%d,ID%d,EV%d",
												stTime.wYear,stTime.wMonth,stTime.wDay,stTime.wHour,stTime.wMinute,stTime.wSecond,
												pOpelog->pItem[i].data.macro.nPage,pOpelog->pItem[i].data.macro.nSheetNo-1,
												pOpelog->pItem[i].data.macro.nID,pOpelog->pItem[i].data.macro.nEventNo);
								} else {
									nRet = fprintf(fp,"%d/%02d/%02d %02d:%02d:%02d,M,P%d,ID%d,EV%d",
												stTime.wYear,stTime.wMonth,stTime.wDay,stTime.wHour,stTime.wMinute,stTime.wSecond,
												pOpelog->pItem[i].data.macro.nPage,pOpelog->pItem[i].data.macro.nID,pOpelog->pItem[i].data.macro.nEventNo);
								}
							}
							if(nRet >= 0){
								nRet = fputs(cRetCode,fp);
							}
						}
						if(nRet < 0){
							nResult = -2;
							goto FILE_ERR;
						}
						break;
					case ADDRESS_LOG_TYPE:/*[NSV720]2008.2.8*/
						if( wVersion >= OPELOG_VERSION_V72 ){/*[NSV720]2008.2.8*/
							if(nCode){
								/*[NSV720]メッセージ取得関数呼出 2008.2.15*/
//								ReadOpeLogFile(	pprgGlobal,
//												-1,
//												pOpelog->pItem[i].data.address.nID,
//												nLang, cMessage, 255, cAddress );

								strcpy( cMessage, cStringAll[i].cMessage);
								strcpy( cAddress, cStringAll[i].cAddress);

								/*2008.4.28 CB118*/
								pTemp = strtok(cAddress, ":\n" );
								if( pTemp != NULL ){
									strcpy(cAddress2, pTemp);
									pTemp = strtok(NULL, ":\n" );
									if( pTemp != NULL ){
										strcpy(cAddress3, pTemp);
									}else{
										strcpy(cAddress3, "");
									}
								}else{
									strcpy(cAddress2, "");
									strcpy(cAddress3, "");
								}

//								sprintf(cBuffer,"%d/%02d/%02d %02d:%02d:%02d,A,%s,%s,ID%d,EV%d",
//											stTime.wYear,stTime.wMonth,stTime.wDay,stTime.wHour,stTime.wMinute,stTime.wSecond,
//											cMessage,
//											cAddress,pOpelog->pItem[i].data.address.nID,pOpelog->pItem[i].data.address.nEventNo);
								sprintf(cBuffer,"%d/%02d/%02d %02d:%02d:%02d,A,%s,%s,%s,EV%d",
											stTime.wYear,stTime.wMonth,stTime.wDay,stTime.wHour,stTime.wMinute,stTime.wSecond,
											cMessage,
											cAddress2,cAddress3,pOpelog->pItem[i].data.address.nEventNo);
								/*2008.4.28 CB118*/
								MultiByteToWideChar(CP_ACP,MB_PRECOMPOSED,cBuffer,-1,wBuffer,sizeof(wBuffer)/sizeof(WCHAR));
								if((nRet = fputws((const wchar_t *)wBuffer,fp)) >= 0){
									nRet = fputws((const wchar_t *)wRetCode,fp);
								}
							}else{
								/*[NSV720]メッセージ取得関数呼出 2008.2.15*/
//								ReadOpeLogFile(	pprgGlobal,
//												-1,
//												pOpelog->pItem[i].data.address.nID,
//												nLang, cMessage, 255, cAddress );

								strcpy( cMessage, cStringAll[i].cMessage);
								strcpy( cAddress, cStringAll[i].cAddress);

								/*2008.4.28 CB118*/
								pTemp = strtok(cAddress, ":\n" );
								if( pTemp != NULL ){
									strcpy(cAddress2, pTemp);
									pTemp = strtok(NULL, ":\n" );
									if( pTemp != NULL ){
										strcpy(cAddress3, pTemp);
									}else{
										strcpy(cAddress3, "");
									}
								}else{
									strcpy(cAddress2, "");
									strcpy(cAddress3, "");
								}

//								nRet = fprintf(fp,"%d/%02d/%02d %02d:%02d:%02d,A,%s,%s,ID%d,EV%d",
//											stTime.wYear,stTime.wMonth,stTime.wDay,stTime.wHour,stTime.wMinute,stTime.wSecond,
//											cMessage,
//											cAddress,pOpelog->pItem[i].data.address.nID,pOpelog->pItem[i].data.address.nEventNo);
								nRet = fprintf(fp,"%d/%02d/%02d %02d:%02d:%02d,A,%s,%s,%s,EV%d",
											stTime.wYear,stTime.wMonth,stTime.wDay,stTime.wHour,stTime.wMinute,stTime.wSecond,
											cMessage,
											cAddress2,cAddress3,pOpelog->pItem[i].data.address.nEventNo);
								/*2008.4.28 CB118*/
								if(nRet >= 0){
									nRet = fputs(cRetCode,fp);
								}
							}
							if(nRet < 0){
								nResult = -2;
								goto FILE_ERR;
							}
						}
						break;
					/// todo 1. [NSV820] デバイスデータ転送用処理追加
					case DEVTRANS_LOG_TYPE:
						memset(cMessage,0x00, sizeof(cMessage));
						if( wVersion >= OPELOG_VERSION_V82 ){
							if(nCode){
								/// UNICODE出力フォーマット作成
								sprintf(cBuffer,"%d/%02d/%02d %02d:%02d:%02d,D,%s,G%d,I%d,ERR%d",
											stTime.wYear,stTime.wMonth,stTime.wDay,stTime.wHour,stTime.wMinute,stTime.wSecond,
											cMessage,
											pOpelog->pItem[i].data.transfer.nGroupNo,pOpelog->pItem[i].data.transfer.nItemNo,pOpelog->pItem[i].data.transfer.nCommErrorNo);
								MultiByteToWideChar(CP_ACP,MB_PRECOMPOSED,cBuffer,-1,wBuffer,sizeof(wBuffer)/sizeof(WCHAR));
								if((nRet = fputws((const wchar_t *)wBuffer,fp)) >= 0){
									nRet = fputws((const wchar_t *)wRetCode,fp);
								}
							}else{
								/// マルチバイト出力フォーマット作成
								nRet = fprintf(fp,"%d/%02d/%02d %02d:%02d:%02d,D,%s,G%d,I%d,ERR%d",
											stTime.wYear,stTime.wMonth,stTime.wDay,stTime.wHour,stTime.wMinute,stTime.wSecond,
											cMessage,
											pOpelog->pItem[i].data.transfer.nGroupNo,pOpelog->pItem[i].data.transfer.nItemNo,pOpelog->pItem[i].data.transfer.nCommErrorNo);
								if(nRet >= 0){
									nRet = fputs(cRetCode,fp);
								}
							}
							if(nRet < 0){
								nResult = -2;
								goto FILE_ERR;
							}
						}
						break;
				default:
						break;
				}
			}
		}
		if(pOpelog->nHead+1 > 0){
			/*ファイル読み込み対象を蓄積*/
			nOpemesMax = 0;
			for(i=0;i<pOpelog->nHead+1;i++){
				if ( pOpelog->pItem[i].nType == OPERATION_LOG_TYPE ){
					// todo 2. [APT15-021]ページとシート併用出力するように仕様変更
					if( pOpelog->pItem[i].data.operation.nSheetNo > 0 ) {
						Opemes[nOpemesMax].nPage = PNLGetSheetPage(pOpelog->pItem[i].data.operation.nSheetNo);
					} else {
						Opemes[nOpemesMax].nPage = pOpelog->pItem[i].data.operation.nPage;
					}
					Opemes[nOpemesMax].nID = pOpelog->pItem[i].data.operation.nID;
					Opemes[nOpemesMax].nIndex = i;
					nOpemesMax++;
				}else
				if ( pOpelog->pItem[i].nType == ADDRESS_LOG_TYPE ){
					Opemes[nOpemesMax].nPage = -1;
					Opemes[nOpemesMax].nID = pOpelog->pItem[i].data.address.nID;
					Opemes[nOpemesMax].nIndex = i;
					nOpemesMax++;
				}
				/// todo 1. [NSV820] デバイスデータ転送は、メッセージ設定できないため何もしない
			}
			qsort(Opemes,nOpemesMax,sizeof(OPE_MES),CompOpeMes);

			memset( cStringAll, 0x00, sizeof(cStringAll));
			ReadOpeLogFileAll(pprgGlobal, Opemes, nOpemesMax, nLang, 2, cStringAll );

			for(i=0;i<pOpelog->nHead+1;i++){
#ifdef FILETIME_VERSION
				FileTimeToLocalFileTime( &pOpelog->pItem[i].fTime, &ftLocal );
				FileTimeToSystemTime( &ftLocal, &stTime ); 
#else
				IPSSTimeToSystemTime( &pOpelog->pItem[i].fTime, &stTime );
#endif
				switch(pOpelog->pItem[i].nType){
					case OPERATION_LOG_TYPE:
						if(nCode){
							if( wVersion >= OPELOG_VERSION_V72 ){/*[NSV720]2008.2.8*/
								/*[NSV720]メッセージ取得関数呼出 2008.2.15*/
//								ReadOpeLogFile(	pprgGlobal,
//												pOpelog->pItem[i].data.operation.nPage,
//												pOpelog->pItem[i].data.operation.nID,
//												nLang, cMessage, 255, cAddress );

								strcpy( cMessage, cStringAll[i].cMessage);
								strcpy( cAddress, cStringAll[i].cAddress);

								// todo 7. [APT15-021]シート上の部品操作ログを区別させるため、シートNoを部品で保持する。
								if( pOpelog->pItem[i].data.operation.nSheetNo > 0 ) {
									sprintf(cBuffer,"%d/%02d/%02d %02d:%02d:%02d,O,%s,S%d:%d,ID%d,EV%d",
												stTime.wYear,stTime.wMonth,stTime.wDay,stTime.wHour,stTime.wMinute,stTime.wSecond,
												cMessage,
												pOpelog->pItem[i].data.operation.nPage,pOpelog->pItem[i].data.operation.nSheetNo-1,
												pOpelog->pItem[i].data.operation.nID,pOpelog->pItem[i].data.operation.nEventNo);
								} else {
									sprintf(cBuffer,"%d/%02d/%02d %02d:%02d:%02d,O,%s,P%d,ID%d,EV%d",
												stTime.wYear,stTime.wMonth,stTime.wDay,stTime.wHour,stTime.wMinute,stTime.wSecond,
												cMessage,
												pOpelog->pItem[i].data.operation.nPage,pOpelog->pItem[i].data.operation.nID,pOpelog->pItem[i].data.operation.nEventNo);
								}
							}else{
								// todo 7. [APT15-021]シート上の部品操作ログを区別させるため、シートNoを部品で保持する。
								if( pOpelog->pItem[i].data.operation.nSheetNo > 0 ) {
									sprintf(cBuffer,"%d/%02d/%02d %02d:%02d:%02d,O,S%d:%d,ID%d,EV%d",
												stTime.wYear,stTime.wMonth,stTime.wDay,stTime.wHour,stTime.wMinute,stTime.wSecond,
												pOpelog->pItem[i].data.operation.nPage,pOpelog->pItem[i].data.operation.nSheetNo-1,
												pOpelog->pItem[i].data.operation.nID,pOpelog->pItem[i].data.operation.nEventNo);
								} else {
									sprintf(cBuffer,"%d/%02d/%02d %02d:%02d:%02d,O,P%d,ID%d,EV%d",
												stTime.wYear,stTime.wMonth,stTime.wDay,stTime.wHour,stTime.wMinute,stTime.wSecond,
												pOpelog->pItem[i].data.operation.nPage,pOpelog->pItem[i].data.operation.nID,pOpelog->pItem[i].data.operation.nEventNo);
								}
							}
							MultiByteToWideChar(CP_ACP,MB_PRECOMPOSED,cBuffer,-1,wBuffer,sizeof(wBuffer)/sizeof(WCHAR));
							if((nRet = fputws((const wchar_t *)wBuffer,fp)) >= 0){
								nRet = fputws((const wchar_t *)wRetCode,fp);
							}
						}else{
							if( wVersion >= OPELOG_VERSION_V72 ){/*[NSV720]2008.2.8*/
								/*[NSV720]メッセージ取得関数呼出 2008.2.15*/
//								ReadOpeLogFile(	pprgGlobal,
//												pOpelog->pItem[i].data.operation.nPage,
//												pOpelog->pItem[i].data.operation.nID,
//												nLang, cMessage, 255, cAddress );

								strcpy( cMessage, cStringAll[i].cMessage);
								strcpy( cAddress, cStringAll[i].cAddress);

								// todo 7. [APT15-021]シート上の部品操作ログを区別させるため、シートNoを部品で保持する。
								if( pOpelog->pItem[i].data.operation.nSheetNo > 0 ) {
									nRet = fprintf(fp,"%d/%02d/%02d %02d:%02d:%02d,O,%s,S%d:%d,ID%d,EV%d",
												stTime.wYear,stTime.wMonth,stTime.wDay,stTime.wHour,stTime.wMinute,stTime.wSecond,
												cMessage,
												pOpelog->pItem[i].data.operation.nPage,pOpelog->pItem[i].data.operation.nSheetNo-1,
												pOpelog->pItem[i].data.operation.nID,pOpelog->pItem[i].data.operation.nEventNo);
								} else {
									nRet = fprintf(fp,"%d/%02d/%02d %02d:%02d:%02d,O,%s,P%d,ID%d,EV%d",
												stTime.wYear,stTime.wMonth,stTime.wDay,stTime.wHour,stTime.wMinute,stTime.wSecond,
												cMessage,
												pOpelog->pItem[i].data.operation.nPage,pOpelog->pItem[i].data.operation.nID,pOpelog->pItem[i].data.operation.nEventNo);
								}
							}else{
								// todo 7. [APT15-021]シート上の部品操作ログを区別させるため、シートNoを部品で保持する。
								if( pOpelog->pItem[i].data.operation.nSheetNo > 0 ) {
									nRet = fprintf(fp,"%d/%02d/%02d %02d:%02d:%02d,O,S%d:%d,ID%d,EV%d",
												stTime.wYear,stTime.wMonth,stTime.wDay,stTime.wHour,stTime.wMinute,stTime.wSecond,
												pOpelog->pItem[i].data.operation.nPage,pOpelog->pItem[i].data.operation.nSheetNo-1,
												pOpelog->pItem[i].data.operation.nID,pOpelog->pItem[i].data.operation.nEventNo);
								} else {
									nRet = fprintf(fp,"%d/%02d/%02d %02d:%02d:%02d,O,P%d,ID%d,EV%d",
												stTime.wYear,stTime.wMonth,stTime.wDay,stTime.wHour,stTime.wMinute,stTime.wSecond,
												pOpelog->pItem[i].data.operation.nPage,pOpelog->pItem[i].data.operation.nID,pOpelog->pItem[i].data.operation.nEventNo);
								}
							}
							if(nRet >= 0){
								nRet = fputs(cRetCode,fp);
							}
						}
						if(nRet < 0){
							nResult = -2;
							goto FILE_ERR;
						}
						break;
					case PAGECHANGE_LOG_TYPE:
						if(nCode){
							if( wVersion >= OPELOG_VERSION_V72 ){/*[NSV720]2008.2.8*/
								memset(cMessage,0x00, sizeof(cMessage));
								sprintf(cBuffer,"%d/%02d/%02d %02d:%02d:%02d,P,%s,%d,%d",
											stTime.wYear,stTime.wMonth,stTime.wDay,stTime.wHour,stTime.wMinute,stTime.wSecond,
											cMessage,
											pOpelog->pItem[i].data.page.nOldPage,pOpelog->pItem[i].data.page.nNewPage);
							}else{
								sprintf(cBuffer,"%d/%02d/%02d %02d:%02d:%02d,P,%d,%d",
											stTime.wYear,stTime.wMonth,stTime.wDay,stTime.wHour,stTime.wMinute,stTime.wSecond,
											pOpelog->pItem[i].data.page.nOldPage,pOpelog->pItem[i].data.page.nNewPage);
							}
							MultiByteToWideChar(CP_ACP,MB_PRECOMPOSED,cBuffer,-1,wBuffer,sizeof(wBuffer)/sizeof(WCHAR));
							if((nRet = fputws((const wchar_t *)wBuffer,fp)) >= 0){
								nRet = fputws((const wchar_t *)wRetCode,fp);
							}
						}else{
							if( wVersion >= OPELOG_VERSION_V72 ){/*[NSV720]2008.2.8*/
								memset(cMessage,0x00, sizeof(cMessage));
								nRet = fprintf(fp,"%d/%02d/%02d %02d:%02d:%02d,P,%s,%d,%d",
											stTime.wYear,stTime.wMonth,stTime.wDay,stTime.wHour,stTime.wMinute,stTime.wSecond,
											cMessage,
											pOpelog->pItem[i].data.page.nOldPage,pOpelog->pItem[i].data.page.nNewPage);
							}else{
								nRet = fprintf(fp,"%d/%02d/%02d %02d:%02d:%02d,P,%d,%d",
											stTime.wYear,stTime.wMonth,stTime.wDay,stTime.wHour,stTime.wMinute,stTime.wSecond,
											pOpelog->pItem[i].data.page.nOldPage,pOpelog->pItem[i].data.page.nNewPage);
							}
							if(nRet >= 0){
								nRet = fputs(cRetCode,fp);
							}
						}
						if(nRet < 0){
							nResult = -2;
							goto FILE_ERR;
						}
						break;
					case MACROEXEC_LOG_TYPE:
						if(nCode){
							if( wVersion >= OPELOG_VERSION_V72 ){/*[NSV720]2008.2.8*/
								memset(cMessage,0x00, sizeof(cMessage));
								// todo 7. [APT15-021]シート上の部品操作ログを区別させるため、シートNoを部品で保持する。
								if( pOpelog->pItem[i].data.macro.nSheetNo > 0 ) {
									sprintf(cBuffer,"%d/%02d/%02d %02d:%02d:%02d,M,%s,S%d,ID%d,EV%d",
												stTime.wYear,stTime.wMonth,stTime.wDay,stTime.wHour,stTime.wMinute,stTime.wSecond,
												cMessage,
												pOpelog->pItem[i].data.macro.nPage,pOpelog->pItem[i].data.macro.nSheetNo-1,
												pOpelog->pItem[i].data.macro.nID,pOpelog->pItem[i].data.macro.nEventNo);
								} else {
									sprintf(cBuffer,"%d/%02d/%02d %02d:%02d:%02d,M,%s,P%d,ID%d,EV%d",
												stTime.wYear,stTime.wMonth,stTime.wDay,stTime.wHour,stTime.wMinute,stTime.wSecond,
												cMessage,
												pOpelog->pItem[i].data.macro.nPage,pOpelog->pItem[i].data.macro.nID,pOpelog->pItem[i].data.macro.nEventNo);
								}
							}else{
								// todo 7. [APT15-021]シート上の部品操作ログを区別させるため、シートNoを部品で保持する。
								if( pOpelog->pItem[i].data.macro.nSheetNo > 0 ) {
									sprintf(cBuffer,"%d/%02d/%02d %02d:%02d:%02d,M,S%d:%d,ID%d,EV%d",
												stTime.wYear,stTime.wMonth,stTime.wDay,stTime.wHour,stTime.wMinute,stTime.wSecond,
												pOpelog->pItem[i].data.macro.nPage,pOpelog->pItem[i].data.macro.nSheetNo-1,
												pOpelog->pItem[i].data.macro.nID,pOpelog->pItem[i].data.macro.nEventNo);
								} else {
									sprintf(cBuffer,"%d/%02d/%02d %02d:%02d:%02d,M,P%d,ID%d,EV%d",
												stTime.wYear,stTime.wMonth,stTime.wDay,stTime.wHour,stTime.wMinute,stTime.wSecond,
												pOpelog->pItem[i].data.macro.nPage,pOpelog->pItem[i].data.macro.nID,pOpelog->pItem[i].data.macro.nEventNo);
								}
							}
							MultiByteToWideChar(CP_ACP,MB_PRECOMPOSED,cBuffer,-1,wBuffer,sizeof(wBuffer)/sizeof(WCHAR));
							if((nRet = fputws((const wchar_t *)wBuffer,fp)) >= 0){
								nRet = fputws((const wchar_t *)wRetCode,fp);
							}
						}else{
							if( wVersion >= OPELOG_VERSION_V72 ){/*[NSV720]2008.2.8*/
								memset(cMessage,0x00, sizeof(cMessage));
								// todo 7. [APT15-021]シート上の部品操作ログを区別させるため、シートNoを部品で保持する。
								if( pOpelog->pItem[i].data.macro.nSheetNo > 0 ) {
									nRet = fprintf(fp,"%d/%02d/%02d %02d:%02d:%02d,M,%s,S%d:%d,ID%d,EV%d",
												stTime.wYear,stTime.wMonth,stTime.wDay,stTime.wHour,stTime.wMinute,stTime.wSecond,
												cMessage,
												pOpelog->pItem[i].data.macro.nPage,pOpelog->pItem[i].data.macro.nSheetNo-1,
												pOpelog->pItem[i].data.macro.nID,pOpelog->pItem[i].data.macro.nEventNo);
								} else {
									nRet = fprintf(fp,"%d/%02d/%02d %02d:%02d:%02d,M,%s,P%d,ID%d,EV%d",
												stTime.wYear,stTime.wMonth,stTime.wDay,stTime.wHour,stTime.wMinute,stTime.wSecond,
												cMessage,
												pOpelog->pItem[i].data.macro.nPage,pOpelog->pItem[i].data.macro.nID,pOpelog->pItem[i].data.macro.nEventNo);
								}
							}else{
								// todo 7. [APT15-021]シート上の部品操作ログを区別させるため、シートNoを部品で保持する。
								if( pOpelog->pItem[i].data.macro.nSheetNo > 0 ) {
									nRet = fprintf(fp,"%d/%02d/%02d %02d:%02d:%02d,M,S%d:%d,ID%d,EV%d",
												stTime.wYear,stTime.wMonth,stTime.wDay,stTime.wHour,stTime.wMinute,stTime.wSecond,
												pOpelog->pItem[i].data.macro.nPage,pOpelog->pItem[i].data.macro.nSheetNo-1,
												pOpelog->pItem[i].data.macro.nID,pOpelog->pItem[i].data.macro.nEventNo);
								} else {
									nRet = fprintf(fp,"%d/%02d/%02d %02d:%02d:%02d,M,P%d,ID%d,EV%d",
												stTime.wYear,stTime.wMonth,stTime.wDay,stTime.wHour,stTime.wMinute,stTime.wSecond,
												pOpelog->pItem[i].data.macro.nPage,pOpelog->pItem[i].data.macro.nID,pOpelog->pItem[i].data.macro.nEventNo);
								}
							}
							if(nRet >= 0){
								nRet = fputs(cRetCode,fp);
							}
						}
						if(nRet < 0){
							nResult = -2;
							goto FILE_ERR;							
						}
						break;
					case ADDRESS_LOG_TYPE:/*[NSV720]2008.2.8*/
						if( wVersion >= OPELOG_VERSION_V72 ){/*[NSV720]2008.2.8*/
							if(nCode){
								/*[NSV720]メッセージ取得関数呼出 2008.2.15*/
//								ReadOpeLogFile(	pprgGlobal,
//												-1,
//												pOpelog->pItem[i].data.address.nID,
//												nLang, cMessage, 255, cAddress );

								strcpy( cMessage, cStringAll[i].cMessage);
								strcpy( cAddress, cStringAll[i].cAddress);

								/*2008.4.28 CB118*/
								pTemp = strtok(cAddress, ":\n" );
								if( pTemp != NULL ){
									strcpy(cAddress2, pTemp);
									pTemp = strtok(NULL, ":\n" );
									if( pTemp != NULL ){
										strcpy(cAddress3, pTemp);
									}else{
										strcpy(cAddress3, "");
									}
								}else{
									strcpy(cAddress2, "");
									strcpy(cAddress3, "");
								}
//								sprintf(cBuffer,"%d/%02d/%02d %02d:%02d:%02d,A,%s,%s,ID%d,EV%d",
//											stTime.wYear,stTime.wMonth,stTime.wDay,stTime.wHour,stTime.wMinute,stTime.wSecond,
//											cMessage,
//											cAddress,pOpelog->pItem[i].data.address.nID,pOpelog->pItem[i].data.address.nEventNo);
								sprintf(cBuffer,"%d/%02d/%02d %02d:%02d:%02d,A,%s,%s,%s,EV%d",
											stTime.wYear,stTime.wMonth,stTime.wDay,stTime.wHour,stTime.wMinute,stTime.wSecond,
											cMessage,
											cAddress2,cAddress3,pOpelog->pItem[i].data.address.nEventNo);
								/*2008.4.28 CB118*/
								MultiByteToWideChar(CP_ACP,MB_PRECOMPOSED,cBuffer,-1,wBuffer,sizeof(wBuffer)/sizeof(WCHAR));
								if((nRet = fputws((const wchar_t *)wBuffer,fp)) >= 0){
									nRet = fputws((const wchar_t *)wRetCode,fp);
								}
							}else{
								/*メッセージ取得関数呼出 2008.2.15*/
//								ReadOpeLogFile(	pprgGlobal,
//												-1,
//												pOpelog->pItem[i].data.address.nID,
//												nLang, cMessage, 255, cAddress );

								strcpy( cMessage, cStringAll[i].cMessage);
								strcpy( cAddress, cStringAll[i].cAddress);

								/*2008.4.28 CB118*/
								pTemp = strtok(cAddress, ":\n" );
								if( pTemp != NULL ){
									strcpy(cAddress2, pTemp);
									pTemp = strtok(NULL, ":\n" );
									if( pTemp != NULL ){
										strcpy(cAddress3, pTemp);
									}else{
										strcpy(cAddress3, "");
									}
								}else{
									strcpy(cAddress2, "");
									strcpy(cAddress3, "");
								}
//								nRet = fprintf(fp,"%d/%02d/%02d %02d:%02d:%02d,A,%s,%s,ID%d,EV%d",
//											stTime.wYear,stTime.wMonth,stTime.wDay,stTime.wHour,stTime.wMinute,stTime.wSecond,
//											cMessage,
//											cAddress,pOpelog->pItem[i].data.address.nID,pOpelog->pItem[i].data.address.nEventNo);
								nRet = fprintf(fp,"%d/%02d/%02d %02d:%02d:%02d,A,%s,%s,%s,EV%d",
											stTime.wYear,stTime.wMonth,stTime.wDay,stTime.wHour,stTime.wMinute,stTime.wSecond,
											cMessage,
											cAddress2,cAddress3,pOpelog->pItem[i].data.address.nEventNo);
								/*2008.4.28 CB118*/
								if(nRet >= 0){
									nRet = fputs(cRetCode,fp);
								}
							}
							if(nRet < 0){
								nResult = -2;
								goto FILE_ERR;
							}
						}
						break;
					/// todo 1. [NSV820] デバイスデータ転送用処理追加
					case DEVTRANS_LOG_TYPE:
						if( wVersion >= OPELOG_VERSION_V82 ){
							if(nCode){
								/// UNICODE出力フォーマット作成
								memset(cMessage,0x00, sizeof(cMessage));
								sprintf(cBuffer,"%d/%02d/%02d %02d:%02d:%02d,D,%s,G%d,I%d,ERR%d",
											stTime.wYear,stTime.wMonth,stTime.wDay,stTime.wHour,stTime.wMinute,stTime.wSecond,
											cMessage,
											pOpelog->pItem[i].data.transfer.nGroupNo,pOpelog->pItem[i].data.transfer.nItemNo,pOpelog->pItem[i].data.transfer.nCommErrorNo);
								MultiByteToWideChar(CP_ACP,MB_PRECOMPOSED,cBuffer,-1,wBuffer,sizeof(wBuffer)/sizeof(WCHAR));
								if((nRet = fputws((const wchar_t *)wBuffer,fp)) >= 0){
									nRet = fputws((const wchar_t *)wRetCode,fp);
								}
							}else{
								/// マルチバイト出力フォーマット作成
								memset(cMessage,0x00, sizeof(cMessage));
								nRet = fprintf(fp,"%d/%02d/%02d %02d:%02d:%02d,D,%s,G%d,I%d,ERR%d",
											stTime.wYear,stTime.wMonth,stTime.wDay,stTime.wHour,stTime.wMinute,stTime.wSecond,
											cMessage,
											pOpelog->pItem[i].data.transfer.nGroupNo,pOpelog->pItem[i].data.transfer.nItemNo,pOpelog->pItem[i].data.transfer.nCommErrorNo);
								if(nRet >= 0){
									nRet = fputs(cRetCode,fp);
								}
							}
							if(nRet < 0){
								nResult = -2;
								goto FILE_ERR;
							}
						}
						break;
					
					default:
						break;
				}
			}
		}
	}
	if(nType == MACROERROR_LOG_TYPE){
		if(nCode){
			CF_close(fp, MAKE_MERRORLOG_PATH_TFNAME, "wb");
		}else{
		CF_close(fp, MAKE_MERRORLOG_PATH_TFNAME, "w");
		}
	} else {
		if(nCode){
//			CF_close(fp, MAKE_OPELOG_PATH_TFNAME, "wb");
			CF_close(fp, szCSVName, "wb");/*CB77 2008.4.21*/
		} else {
//			CF_close(fp, MAKE_OPELOG_PATH_TFNAME, "w");
			CF_close(fp, szCSVName, "w");/*CB77 2008.4.21*/
		}
	}
	if (nRet == EOF) {
		PNLSetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_LOG_ERR_OM + 100, 1, nPC);	/* 履歴操作中エラーを通知 00.10.14 s.nakamura	*/
		if(nType == MACROERROR_LOG_TYPE){
//			TODO:: To be checked. S_IWRITE not found in OS9 code
//			CF_delete(MAKE_MERRORLOG_PATH_TFNAME,S_IWRITE);
		} else {
//			CF_delete(MAKE_OPELOG_PATH_TFNAME,S_IWRITE);
//			TODO:: To be checked. S_IWRITE not found in OS9 code
//			CF_delete(szCSVName,S_IWRITE);/*CB77 2008.4.21*/
		}
	}
	PNLCheckCFRemain( pprgGlobal );	//NSV6 ﾒﾓﾘｶｰﾄﾞ残容量ﾁｪｯｸ
	return nResult;

FILE_ERR:
	if( fp ){
		if(nType == MACROERROR_LOG_TYPE){
			if(nCode){
				CF_close(fp, MAKE_MERRORLOG_PATH_TFNAME, "wb");
			}else{
				CF_close(fp, MAKE_MERRORLOG_PATH_TFNAME, "w");
			}
//			TODO:: To be checked. S_IWRITE not found in OS9 code
//			CF_delete(MAKE_MERRORLOG_PATH_TFNAME,S_IWRITE);
		} else {
			if(nCode){
//				CF_close(fp, MAKE_OPELOG_PATH_TFNAME, "wb");
				CF_close(fp, szCSVName, "wb");/*CB77 2008.4.21*/
			}else{
//				CF_close(fp, MAKE_OPELOG_PATH_TFNAME, "w");
				CF_close(fp, szCSVName, "w");/*CB77 2008.4.21*/
			}
//			CF_delete(MAKE_OPELOG_PATH_TFNAME,S_IWRITE);
//			TODO:: To be checked. S_IWRITE not found in OS9 code
//			CF_delete(szCSVName,S_IWRITE);/*CB77 2008.4.21*/
		}
	}
	PNLSetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_LOG_ERR_OM + 100, 1, nPC);	/* 履歴操作中エラーを通知 00.10.14 s.nakamura	*/
	PNLCheckCFRemain( pprgGlobal );	//NSV6 ﾒﾓﾘｶｰﾄﾞ残容量ﾁｪｯｸ
	return nResult;
}

#ifdef _LINUX
/*
// MODULE   : DataLogMemorySave
// ABSTRACT : 内部メモリーへ履歴をとる
// FUNCTION : 
// NOTE     : 
// RETURN   : none
//	          
// CREATE   : 99-10-07    S.Nakata
// UPDATE   : none
*/
static int DataLogMemorySave(PPANEL_RUN_GLOBAL pprgGlobal,short nType)
{
	PPANEL_OPELOG_DATA pOpelog;
	PPANEL_MERROR_DATA pMerror;
	PANEL_OPELOG_LOGHEADER Lhead;
	PANEL_MERROR_LOGHEADER Mhead;
	int i;
	/* $L書込み情報更新 */
	ULONG ulTop, ulMax;

	PANEL_USER_DLL	pudData;/*[NSV720]2008.2.8*/
	WORD			wVersion;/*[NSV720]2008.2.8*/

	ASSERT(pprgGlobal != NULL);

	//[NSV720]プロジェクトバージョン取得 2008.2.8
	memset(&pudData,0,sizeof(pudData));
	pudData.setprgGlobal( pprgGlobal );

//	wVersion = IPSSGetVersionInfo( &pudData );
	wVersion = IPSSGetProjectVersion( &pudData );/*2008.5.19*/

	if(nType == MACROERROR_LOG_TYPE){
		pMerror = (PPANEL_MERROR_DATA)pprgGlobal->getmacroerrorlog();
		if(!pMerror) return 0;
		memset(&Mhead,0,sizeof(Mhead));
		Mhead.wVersion = MERRORLOG_VERSION;
		Mhead.lSize[0] = (pMerror->wFlag & LOG_DATA_RINGED)? pMerror->nMax:(pMerror->nHead+1);
		Mhead.lSize[1] = pMerror->nHead;
#ifdef	NB_V1
		if(Mhead.lSize[0] <=0) return 0;
#else
		if(Mhead.lSize <=0) return 0;
#endif
		Mhead.lOneRecordSize = sizeof(PANEL_MERROR_DATA)/2;
	} else {
		pOpelog = (PPANEL_OPELOG_DATA)pprgGlobal->getoperationlog();
		if(!pOpelog) return 0;
		memset(&Lhead,0,sizeof(Lhead));
		if( wVersion >= OPELOG_VERSION_V72 ){/*2008.2.8*/
			Lhead.wVersion = OPELOG_VERSION_V72;
		}else{
			Lhead.wVersion = OPELOG_VERSION;
		}
		Lhead.lSize[0] = (pOpelog->wFlag & LOG_DATA_RINGED)? pOpelog->nMax:(pOpelog->nHead+1);
		Lhead.lSize[1] = pOpelog->nHead;
#ifdef	NB_V1
		if(Lhead.lSize[0] <=0) return 0;
#else
		if(Lhead.lSize <=0) return 0;
#endif
		Lhead.lOneRecordSize = sizeof(PANEL_OPELOG_DATA)/2;
	}
	
	if(nType == MACROERROR_LOG_TYPE){
		ASSERT(0);
		PNLInfoSRAM_L(NULL,LERROR_LOG_NO, &ulTop, &ulMax, 0);
		ASSERT(0);
		if( !VLA_EvntWrite(SMEM_OM_L,ulTop, (sizeof(Mhead)/2),(PSHORT)&Mhead) ) {
			return -1;
		}
		ulTop += (sizeof(Mhead)/2);
		// 古い順番にセーブ
		if(pMerror->wFlag & LOG_DATA_RINGED){
			for(i=pMerror->nHead+1;i<pMerror->nMax;i++){
				ASSERT(0);
				if( !VLA_EvntWrite(SMEM_OM_L, ulTop, (sizeof(PANEL_MERROR_ITEM)/2),(PSHORT)&pMerror->pItem[i]) ) {
					return -1;
				}
				ulTop += (sizeof(PANEL_MERROR_ITEM) / 2);
			}
		}
		if(pMerror->nHead+1 > 0){
			ASSERT(0);
			if( !VLA_EvntWrite(SMEM_OM_L, ulTop, 
								(sizeof(PANEL_MERROR_ITEM)/2)*(pMerror->nHead+1),(PSHORT)pMerror->pItem) ) {
				return -1;
			}
			ulTop += (sizeof(PANEL_MERROR_ITEM)/2)*(pMerror->nHead+1);
		}
	} else {
		ASSERT(0);
		PNLInfoSRAM_L(NULL,LOPRE_LOG_NO, &ulTop, &ulMax, 0);
		if( !VLA_EvntWrite(SMEM_OM_L,ulTop, sizeof(Lhead)/2,(PSHORT)&Lhead) ) {
			return -1;
		}
		ulTop += ( sizeof(Lhead) / 2 );
		// 古い順番にセーブ
		if(pOpelog->wFlag & LOG_DATA_RINGED){
			for(i=pOpelog->nHead+1;i<pOpelog->nMax;i++){
				ASSERT(0);
				if( !VLA_EvntWrite(SMEM_OM_L, ulTop, (sizeof(PANEL_OPELOG_ITEM)/2),(PSHORT)&pOpelog->pItem[i] ) ) {
					return -1;
				}
				ulTop += ( sizeof(PANEL_OPELOG_ITEM) / 2 );
			}
		}
		if(pOpelog->nHead+1 > 0){
			ASSERT(0);
			if( !VLA_EvntWrite(SMEM_OM_L, ulTop, 
								(sizeof(PANEL_OPELOG_ITEM)/2)*(pOpelog->nHead+1),(PSHORT)pOpelog->pItem) ) {
				return -1;
			}
		}
	}

	return(0);
}
#endif /* _LINUX */
/**
 * 表示中データログのEntryフラグをセットする\n
 * @param void *pHandle \n
 *         I: 部品ハンドル
 * @param int nGroupNo \n
 *         I: グループ番号（0-99)
 * @param int nType \n
 *         I: 処理タイプ(0:ﾃﾞﾌｫﾙﾄ設定/1:登録/2:解除)
 * @return NONE
 * @see SetDeviceDefault
 * @note 2004.12.08 [NSV620]ﾎﾟｯﾌﾟｱｯﾌﾟに表示中のﾃﾞｰﾀﾛｸﾞがあった場合正常にﾓﾆﾀ登録できない\n
 *       不具合修正対応用に追加
 *
*/
void WINAPI IPSSSetDispDatalogEntry(void *pHandle,int nGroupNo,int nType)
{

	PPANEL_DLOG_RUN pData = (PPANEL_DLOG_RUN)IPSSGetTrendData(pHandle);
	if(pData==NULL) return ;
	//==============================================================
	//  [NSV3 Porting] : Offset for shared memory access
	//==============================================================
	if(((char *)pData+(pData->offSetItem))==NULL) return ;//[NSV3 Porting]: pData pointer access for shared memory
	if(((char *)pData+(pData->offSetItemR))==NULL) return ;//[NSV3 Porting]:
	if(nGroupNo >= pData->head.lItemNum) return ;

	PPANEL_DLOG_ITEM pItem;	
	PPANEL_DLOG_ITEM_RUN pItemR;	
	PPANEL_USER_DLL ppudData;
	PPANEL_RUN_WINDOW pprwGlobal;
	ppudData = (PPANEL_USER_DLL)pHandle;
	if(!ppudData) return ;
#ifdef _LINUX
	pprwGlobal = ppudData->getprwGlobal();
#else
	pprwGlobal = (PPANEL_RUN_WINDOW)ppudData->pprwGlobal;
#endif
	if(!pprwGlobal) return ;

	//===============================================================
	//[NSV3 Porting]:: Datalog pItem offset for shared memory access
	//===============================================================
	//pItem = &pData->pItem[nGroupNo];
	pItem = (PPANEL_DLOG_ITEM)GETPTR_ADDR(pData,offSetItem)+nGroupNo ;//[NSV3 Porting]
	//pItemR = &pData->pItemR[nGroupNo];
	pItemR = (PPANEL_DLOG_ITEM_RUN)GETPTR_ADDR(pData,offSetItemR)+nGroupNo ;//[NSV3 Porting]
	if(pItem->nSave > 0){		// 表示中のみ
		if( nType == 0 ) {
			pItemR->nEntry = 1;
			pItemR->nFirst = 1;
#ifdef _LINUX
			pItemR->nWinId = pprwGlobal->getwindowid();
#else
			pItemR->nWinId = pprwGlobal->nWindowID;
#endif
		} else if ( nType== 1){
			pItemR->nFirst = 1;
#ifdef _LINUX
			pItemR->nWinId = pprwGlobal->getwindowid();
#else
			pItemR->nWinId = pprwGlobal->nWindowID;
#endif
		} else {
			pItemR->nEntry = 0;
			pItemR->nWinId = 0;
		}
	}
}

