// ============================================================================
// @(h) TrendDatMod.CPP 	2004.07.13 S.Nakata

// @(s)
//    	データログ専用データモジュール作成関数

// 修正履歴: 2004/07/13 新規

#include "TrendCommonInclude.h"

/*
#include "nsbs.h"
#define	_OPT_PROTOS
#include <modes.h>
#include <windows.h>
#include <tchar.h>
#include <stdlib.h>
#include <string.h>
#include <winemu.h>
#include <memory.h>
#include <types.h>

#include <run.h>
#include <ipssrun.h>
#include <PnlTrend.h>
*/

#ifdef SH_4
#include "WinToOs9.h"
#endif /* SH_4 */

/**
 * 指定ファイルにが/fr1,/fr2にあるか検査し、存在するパスを付加して返す関数です。\n
 * 
 * @return char* (FROMパスを付加したファイル名 ）
 * @see 
 * @note 
*/
static char *FromPathCheck(const char *fname)
{
	char	szFullPath[256];

	sprintf(szFullPath,"/fr1/%s",fname);

	if (access(szFullPath, 00) != 0) {
		sprintf(szFullPath,"/fr2/%s",fname);
	}
	return (szFullPath);
}

/**
 * データログ用データモジュールを作成する関数です。\n
 * 
 * @return int ( =1:作成成功／=0：設定なし／=-1：読出失敗／=-2：ﾃﾞｰﾀﾓｼﾞｭｰﾙ作成失敗 ）
 * @see 
 * @note 
*/
int MakeTrendDatMod( void )
{
	FILE *file;
	char	txtbuf[256];
	error_code	ec;									// OS-9ｴﾗｰｺｰﾄﾞ
  	void *pmod_exec = NULL;							// 実行ｴﾝﾄﾘ･ｱﾄﾞﾚｽ用
	Mh_com pmod_dloghead = NULL;					// ﾓｼﾞｭｰﾙﾍｯﾀﾞ用
    u_int16 attr_rev = mkattrevs(MA_REENT,1);		// ｱﾄﾘﾋﾞｭｰﾄ/ﾘﾋﾞｼﾞｮﾝ用
    u_int16 type_lang = mktypelang(MT_DATA,ML_ANY);	// ﾀｲﾌﾟ/言語を指定及び格納用
	char *pmname = PANEL_DLOG_RUN_DATA_NAME;		// ﾃﾞｰﾀﾛｸﾞ用ﾃﾞｰﾀﾓｼﾞｭｰﾙ名
    
	PANEL_DLOG		Dlog={0};
	PPANEL_DLOG_RUN pData=NULL;

	// データログ設定ファイルの有無を調べる
	sprintf(txtbuf, "%s", FromPathCheck(MAKE_TREND_PATH_FNAME));
	if (access(txtbuf, 00) != 0) {
		return(0);
	}
	file = fopen(txtbuf, _T("rb"));
	if (file == NULL) {
		return(0);
	}
	fclose(file);

	/// データログ用データモジュールを作成する
	///											--- データモジュール部
	/// PANEL_DLOG				head			 ↑
	/// PPANEL_DLOG_ITEM		pItem		
	/// PPANEL_DLOG_ITEM_RUN 	pItemR			 管理情報（PANEL_DLOG_RUN）
	/// short					nInActive	
	/// Mh_com 					pmod_dloghead	 ↓
	///											---
    if ( (ec = _os_datmod(pmname, 
    				sizeof(PANEL_DLOG_RUN),
    				&attr_rev, 
    				&type_lang, 
         			(MP_OWNER_READ | MP_OWNER_WRITE), 
         			(void **)&pmod_exec, 
         			(Mh_data *)&pmod_dloghead)) != SUCCESS ) {
		return(-2);
    }
	/// 作成されたデータモジュールを初期化しておく
	pData = (PPANEL_DLOG_RUN)pmod_exec;
	memset(pData,0,sizeof(PANEL_DLOG_RUN));

	return(1) ;
}

