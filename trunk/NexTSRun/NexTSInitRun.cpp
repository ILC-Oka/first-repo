/*
 @file NexTSRun.cpp
 NEXトラブルシュータ 異常監視用処理(RUN用)
*/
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
#include <memory.h>
#include <types.h>

#include <dir.h>
#undef DM_COPY					/* windef.hで定義されている */
#include <sg_codes.h>
#include <srvcb.h>
#include <ctype.h>
#include "unix\stat.h"

#else /* _OS9000 */

#include <tchar.h>
#include <windows.h>
#include <windowsx.h>
#include <winuser.h>
#ifdef _WIN32_WCE
#ifdef CLIB2
#include <clib2.h>
#else
#include <clib.h>
#endif
#define _TCHAR TCHAR
#endif
#endif /* _OS9000 */

#include "dlogrun.h"
#include "Run.h"
#include <ipssrun.h>
#include <PnlTrend.h>
#include <PnlOpelog.h>
#ifndef _WIN32_WCE
#include <io.h>
#include <time.h>
#endif

#include "TagUtl.h"
#ifdef SH_4
#include "WinToOs9.h"
#endif /* SH_4 */

#include <PnlAlarm.h>
#include <PnlShare.h>
#include <DatMod.h>
#include <PnlDlog.h>
#include "CodeUtility.h"
#include "TbshootFile.h"

#endif //0
#include "TrendCommonInclude.h"
#include "WinToOs9.h"
#include "resource.h"
#ifdef	_LINUX

#include "CFfuncs.h"	// CFアクセス関数用
#define DllExport

#else //_OS9000
#define DllExport    __declspec( dllexport )
#endif //_OS9000

#define SYS_NEX_TS_USER_ERROR			4508			/* NEXトラブルシュータ ユーザ異常画面*/
#define SYS_NEX_TS_USER_LOG				4509			/* NEXトラブルシュータ ユーザログ画面*/
#define SYS_NEX_TS_CTRL_ERROR_MODULE	4510			/* NEXトラブルシュータ コントロール異常モジュール*/
#define SYS_NEX_TS_CTRL_LOG				4511			/* NEXトラブルシュータ コントローラ異常画面*/
#define SYS_NEX_TS_USER_ERROR_NODE		4512			/* NEXトラブルシュータ ユーザ異常ノード一覧画面*/

extern int NexTSObserveInfoInit( PPANEL_RUN_GLOBAL pprgGlobal );

/**
 NEXトラブルシュータの初期化を行う。
 Tbshoot.cfgの読み込みと異常監視情報のメモリ確保を行う

 @param		pHandle I:PPANEL_USER_DLLのポインタ
 @param		*nRetCode O:リターンコード
 @param		nMode I:モード（未使用）

 @return	void pointer（未使用）

 @note		2010.10.13 [NSV850] NEXトラブルシュータ 新規作成
*/
DllExport void *NexTSInitForRun(void *pHandle,int *nRetCode, int nMode)
{
	FILE *				fp				= NULL;
	CHAR			 	szFullpath[_MAX_PATH+1];
	PPANEL_RUN_GLOBAL	pprgGlobal		= NULL;
	error_code			ec				= 0;							// OS-9 error code
  	void*				pmod_exec		= NULL;							// 実行ｴﾝﾄﾘ･ｱﾄﾞﾚｽ用
	Mh_com				pmod_dloghead	= NULL;							// ﾓｼﾞｭｰﾙﾍｯﾀﾞ用
	char*				pmname			= PANEL_DLOG_RUN_DATA_NAME;		// ﾃﾞｰﾀﾛｸﾞ用ﾃﾞｰﾀﾓｼﾞｭｰﾙ名
	PPANEL_SHARE_DATA 	pShareData 		= NULL;
	u_int16				attr_rev		= mkattrevs(MA_REENT,1);		// ｱﾄﾘﾋﾞｭｰﾄ/ﾘﾋﾞｼﾞｮﾝ用
	u_int16				type_lang		= mktypelang(MT_DATA,ML_ANY);	// ﾀｲﾌﾟ/言語を指定及び格納用


	/* パラメータチェック */
	if( !pHandle || !nRetCode ){
		if( nRetCode ){
			*nRetCode = -4;
		}
		return NULL;
	}

	// tbShoot.cfgがあるかどうかをチェックします。
	// アラームやトレンドは各init処理でチェックするので、ここでチェックする必要はありません。
	strcpy( szFullpath, TBSHOOT_CFG_FILE );
	if (access(szFullpath, 00) != 0) {
		// ない場合、以降の処理は不要
		*nRetCode = 0;
		return NULL;
	}

	/* グローバル情報取得 */
	pprgGlobal = ( ( PPANEL_USER_DLL )pHandle )->getprgGlobal();

	// Tbshoot.cfgファイルを読み出す
	TBSHOOT_CONFIG* pTbShootCfg = pprgGlobal->getTbShootCfg();
	loadTbshootCfg( pTbShootCfg, sizeof( TBSHOOT_CONFIG ) );

	*nRetCode = NexTSObserveInfoInit( pprgGlobal );
	if( *nRetCode != 0 ){
		UnloadTbshootCfg( pTbShootCfg );
		return NULL;
	}

	/* データモジュール取得 */
	pShareData = ( PPANEL_SHARE_DATA )pprgGlobal->getShareData();

	/* データモジュールとリンク済み */
	if( pShareData ){
		;
	/* データモジュールとリンクしてない場合、リンクする */
	}else{
		ec = _os_link( &pmname, &pmod_dloghead, &pmod_exec, &type_lang, &attr_rev );
		if( ec != 0 ){
			*nRetCode = -3;
			UnloadTbshootCfg( pTbShootCfg );
			return NULL;
		}
		pShareData = ( PPANEL_SHARE_DATA )pmod_exec;
		/* データモジュールのポインタをセット */
		pprgGlobal->setShareData( pShareData );
	}

	/* タスク側が未初期化の場合、ここで同期をとる */
	for( int count = 0;; count++ )
	{
		if(	pShareData->nInActive  )
		{	/* 少なくとも終了状態ではない */
			if(	pShareData->nInActive == (int)DLOG_ACTIVE_WAIT_RUN )
			{	/* RUNの同期処理を待っている場合 */
				/* 待ち状態を解除しTrendProcを初期化 */
				pShareData->nInActive=(int)DLOG_ACTIVE_INIT;
			}
			break;
		}

		if( count >= TRENDPROC_INITIAL_TIMEOUT_COUNT )
		{
			*nRetCode = -3;				/* タイムアウト時間経過しても読めてないので何らかの異常が発生 */
			UnloadTbshootCfg( pTbShootCfg );
			return NULL;
		}

		Sleep( TRENDPROC_INITIAL_WAIT_INTERVAL );
	}

	return NULL;
}


/**
 NEXトラブルシュータの異常監視のモニタを行う。
 異常が発生していた場合はトラブルシュータの起動を行う。

 @param		pHandle I:PPANEL_USER_DLLのポインタ

 @return	none

 @note		2010.10.13 [NSV850] NEXトラブルシュータ 新規作成
*/
DllExport void NexTSCheckForRun( void *pHandle )
{
	TCHAR	szTit[32]	= {0};
	TCHAR	szMes[128]	= {0};
	PPANEL_RUN_GLOBAL pprgGlobal = ( ( PPANEL_USER_DLL )pHandle )->getprgGlobal();
	if( !pprgGlobal ){ return; }

	// NEX異常監視情報のポインタを取得
	unsigned long* pHostNum = ( unsigned long* )pprgGlobal->getNexErrorInfo();
	if( !pHostNum ){ return; }
	if( *pHostNum == 0 ){ return; }
	PTS_ERRORHOST_INFO	TsHostInfo = ( PTS_ERRORHOST_INFO )( ( char* )pHostNum + sizeof( long ) );

	TBSHOOT_CONFIG* pTbShootCfg = pprgGlobal->getTbShootCfg();

	// TrenProcからの異常検知をチェックする
	for( int i = 0; i < pTbShootCfg->observeFault.numOfHosts; i++ ){
		switch( TsHostInfo[i].TSStatus ){
		default:
		case NEX_TS_ERROR_NON:
			break;

		case NEX_TS_CTRL_ERROR:
			// コントローラ異常の場合
			IPSSSetConnectTSHostNo( pHandle, TsHostInfo[i].hostId );
			TsHostInfo[i].TSStatus = NEX_TS_ERROR_NON;
			if( IPSSPrepareSysPage( pHandle, (short)SYS_NEX_TS_CTRL_ERROR_MODULE, CHG_SYSMENU_CMDBTN ) < 0 ) {
				LoadString( 0, IDS_PROJECT_ERR, szMes, sizeof(szMes) );
				LoadString( 0, IDS_APPNAME, szTit, sizeof(szTit) );
				IPSSMessageBox( pHandle, szMes, szTit, MB_OK|MB_ICONEXCLAMATION );
				return;
			}
			IPSSPnlCommandButton( pHandle, 0, ( int )SYS_NEX_TS_CTRL_ERROR_MODULE );
			return;

		case NEX_TS_USER_ERROR:
			// ユーザ異常の場合
			IPSSSetConnectTSHostNo( pHandle, TsHostInfo[i].hostId );
			TsHostInfo[i].TSStatus = NEX_TS_ERROR_NON;
			if( IPSSPrepareSysPage( pHandle, ( short )SYS_NEX_TS_USER_ERROR, CHG_SYSMENU_CMDBTN ) < 0 ) {
				LoadString( 0, IDS_PROJECT_ERR, szMes, sizeof(szMes) );
				LoadString( 0, IDS_APPNAME, szTit, sizeof(szTit) );
				IPSSMessageBox( pHandle, szMes, szTit, MB_OK|MB_ICONEXCLAMATION );
				return;
			}
			IPSSPnlCommandButton( pHandle, 0, ( int )SYS_NEX_TS_USER_ERROR );
			return;
		}
	}
	return;
}


/**
 NEXトラブルシュータのモニタ登録を行う。
 ※RUNでは何もしない

 @param		pHandle I:PPANEL_USER_DLLのポインタ
 @param		nType I:タイプ（0：モニタ登録 1:デフォルト登録）

 @return	none

 @note		2010.10.13 [NSV850] NEXトラブルシュータ 新規作成
*/
DllExport void NexTSSetAddressForRun(void *pHandle,short nType)
{
	/// RUN側では何もしません。
}


/**
 NEXトラブルシュータの開放処理を行う。

 @param		pHandle I:PPANEL_USER_DLLのポインタ

 @return	none

 @note		2010.10.13 [NSV850] NEXトラブルシュータ 新規作成
*/
DllExport void NexTSQuitForRun(void *pHandle)
{
	PPANEL_RUN_GLOBAL pprgGlobal = ( ( PPANEL_USER_DLL )pHandle )->getprgGlobal();
	if( !pprgGlobal ){ return; }

	TBSHOOT_CONFIG* pTbShootCfg = pprgGlobal->getTbShootCfg();
	UnloadTbshootCfg( pTbShootCfg );

	// データモジュールの開放
	Mh_com 				pmod_head		= NULL;							// ﾓｼﾞｭｰﾙﾍｯﾀﾞ用
	void* pInfo = pprgGlobal->getNexErrorInfo();

	if( pInfo ){
		pmod_head = (Mh_com)pprgGlobal->getNexErrorInfoHead();
		if( pmod_head != NULL ){
			_os_unlink( pmod_head );
		}
	}
	pprgGlobal->setNexErrorInfo( NULL );
	pprgGlobal->setNexErrorInfoHead( ( void* )NULL );
}
