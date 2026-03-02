/*
 *@file OpelogRun.cpp
 *ユーザ操作ログに関する制御を行う関数群
*/
// @(h) OpelogRun.cpp 
/*
//
//
//
*/
//#include "nsbs.h"
#include "runv3commoninclude.h"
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
#ifdef _WIN32_WCE
#ifdef CLIB2
#include <clib2.h>
#else
#include <clib.h>
#endif
#define _TCHAR TCHAR
#endif
#endif /* _OS9000 */
/*
#include "dlogrun.h"
#include <run.h>
#include <ipssrun.h>
#include <PnlTrend.h>
#include <PnlOpelog.h>
*/
#ifndef _WIN32_WCE
/*
#include <io.h>
#include <time.h>
*/
#endif

//#include "TagUtl.h"
#ifdef SH_4
#include "WinToOs9.h"
#endif /* SH_4 */

/*
#include <PnlAlarm.h>
#include <PnlShare.h>
#include <DatMod.h>
*/

/*[NSV720]操作ログ強化 2008.2.19 >>*/
/*
#include <PnlDlog.h>
#include <StructOpelog.h>
*/
//#include <VLA_WIN.h>
/*[NSV720]操作ログ強化 2008.2.19 <<*/
#ifdef	_LINUX
#include "host.h"
#include "CFfuncs.h"	// CFアクセス関数用
#define DllExport

#else //_OS9000
#define DllExport    __declspec( dllexport )
#endif //_OS9000

// MODULE   : OpelogInitForRun
// ABSTRACT : ユーザ操作ログ初期化処理(RUN用)
// FUNCTION : I : pHandle	PPANEL_USER_DLLのポインタ
//          : O : *nRetCode	リターンコード
//          : I : nMode		モード（未使用）
// NOTE     : 
// RETURN   : void pointer（未使用）
// CREATE   : 08-06-02
// UPDATE   : none
DllExport void *OpelogInitForRun(void *pHandle,int *nRetCode, int nMode)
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

	// 操作ログ設定ファイルがあるかどうかをチェックします。
	// アラームやトレンドは各init処理でチェックするので、ここでチェックする必要はありません。
	sprintf(szFullpath, "%s", FromPathCheck(MAKE_USEROPELOG_PATH_FNAME,0));
	if (access(szFullpath, 00) != 0) {
		// 0を返すことで、正常終了します。
		*nRetCode = 0;
		return NULL;
	}

	/* パラメータチェック */
	if( !pHandle || !nRetCode ){
		*nRetCode = -4;
		return NULL;
	}
	/* グローバル情報取得 */
	pprgGlobal = ( ( PPANEL_USER_DLL )pHandle )->getprgGlobal();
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
			return NULL;
		}
		
		Sleep( TRENDPROC_INITIAL_WAIT_INTERVAL );
	}
	return NULL;
}

// MODULE   : OpelogCheckForRun
// ABSTRACT : ユーザ操作ログ開放処理
// FUNCTION : I : pHandle	PPANEL_USER_DLLのポインタ
// NOTE     : 
// RETURN   : none
// CREATE   : 08-06-02
// UPDATE   : none
DllExport void OpelogCheckForRun(void *pHandle)
{
	/// RUN側では何もしません。
}

// MODULE   : OpelogSetAddressForRun
// ABSTRACT : ユーザ操作ログモニタ処理
// FUNCTION : I : pHandle	PPANEL_USER_DLLのポインタ
//          : I : nType	    処理タイプ（0：モニタ登録　1:モニタ初期化)
// NOTE     : 
// RETURN   : none
// CREATE   : 08-03-03
// UPDATE   : none
DllExport void OpelogSetAddressForRun(void *pHandle,short nType)
{
	/// RUN側では何もしません。
}
// MODULE   : OpelogQuitForRun
// ABSTRACT : ユーザ操作ログ開放処理
// FUNCTION : I : pHandle	PPANEL_USER_DLLのポインタ
// NOTE     : 
// RETURN   : none
// CREATE   : 08-03-11
// UPDATE   : none
DllExport void OpelogQuitForRun(void *pHandle)
{
	PPANEL_RUN_GLOBAL pprgGlobal = NULL;
	Mh_com 				pmod_head		= NULL;							// ﾓｼﾞｭｰﾙﾍｯﾀﾞ用

	// Initでlinkしたので、quitでunlinkします。
	pprgGlobal = ( ( PPANEL_USER_DLL )pHandle )->getprgGlobal();

	pmod_head = (Mh_com)pprgGlobal->getOpeLogHead();
	if(NULL != pmod_head)
	{
		_os_unlink( pmod_head );
	}

}
