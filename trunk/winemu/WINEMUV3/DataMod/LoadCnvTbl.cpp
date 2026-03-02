// @(h) LoadCnvTbl.CPP
//	
//	データモジュール処理
//	

/*
#if 0
#include "nsbs.h"
#include <errno.h>
#include <ctype.h>
#include <stdlib.h>

#include "windows.h"
#include <winemu.h>
#else
#include "nsbs.h"
#include <errno.h>
#include <ctype.h>
#include <stdlib.h>
#include <modes.h>

#define BOOL C_BOOL
#define BOOLEAN C_BOOLEAN
#include "FinsGW.h"
#undef BOOLEAN
#undef BOOL

#include "windows.h"
#include "winemu.h"
#endif
*/
#include "runv3commoninclude.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif
extern COMMON_DATA 		*wincmn;				// OS-9専用共通データモジュール

#define S_IREAD		0x0001	 	/* owner read mode/permission */

static void MultiToWideChar(  LPCSTR   lpMultiByteStr,
					    	LPWSTR   lpWideCharStr)
{
	BYTE 	*lpMB = (BYTE *)lpMultiByteStr;
	LPWSTR	lpWC = lpWideCharStr;
	wchar_t	wctTemp;
	for( ; *lpMB != '\0'; lpMB++ ) {
		// 半角・英数コードのみ対応
		(void)mbtowc( &wctTemp, (char *)lpMB, 1 );
		*lpWC = (WCHAR)wctTemp;
		lpWC++;
	}
	*lpWC = NULL;;
}

/* ======================================================================== */
/**
 * マルチバイト／ユニコード変換テーブル用データモジュールロード
 * @param COMMON_DATA *wincmn \n
 *         I: Windows共通構造体
 * @param int nLangType \n
 *         I: 言語番号(0=日本語/1=英語/2=中国語)
 *
 * @return			NONE
 *
 * @see				main()
 *
 * @note	2004-04-26 NSV6 BCD／BIN対応 \n
 * 			2005.12.02 [NSV660] ログアウト監視用開始時刻の再設定を組み込む。
*/
void LoadConvM_to_W( COMMON_DATA *wincmn, int nLangType ) {

	/// [NSV670] ﾏﾙﾁﾊﾞｲﾄ／ﾕﾆｺｰﾄﾞ変換用ﾊﾝﾄﾞﾙ開放
	TCHAR szDatamod[MAX_PATH];
	char cLoadPath[MAX_PATH];
	HINSTANCE hInstanceDatamod = 0;
	memset(szDatamod,0,sizeof(szDatamod));

//	/// ﾏﾙﾁﾊﾞｲﾄｺｰﾄﾞからﾕﾆｺｰﾄﾞ変換用   					// [NSV3 Porting]: TBD
//	sprintf(cLoadPath,LD_M_TO_W_FILE_NAME,NS_M_TO_W_ASC_FN);
//	MultiToWideChar( cLoadPath,   szDatamod);
//	hInstanceDatamod=LoadLibrary((LPCWSTR)szDatamod);
//	wincmn->set_hInstanceMtoW(0, hInstanceDatamod);
//
//	sprintf(cLoadPath,LD_M_TO_W_FILE_NAME,NS_M_TO_W_Latin1_FN);
//	MultiToWideChar( cLoadPath,   szDatamod);
//	hInstanceDatamod=LoadLibrary((LPCWSTR)szDatamod);
//	wincmn->set_hInstanceMtoW(1, hInstanceDatamod);

	if( nLangType== LANG_CHN ) {
		sprintf(cLoadPath,LD_M_TO_W_FILE_NAME,NS_M_TO_W_CH_FN);
		MultiToWideChar( cLoadPath,   szDatamod);
		hInstanceDatamod=LoadLibrary((LPCWSTR)szDatamod);
		wincmn->set_hInstanceMtoW(2, hInstanceDatamod);
	} else if( nLangType == LANG_TAW ) {
		sprintf(cLoadPath,LD_M_TO_W_FILE_NAME,NS_M_TO_W_TW_FN);
		MultiToWideChar( cLoadPath,   szDatamod);
		hInstanceDatamod=LoadLibrary((LPCWSTR)szDatamod);
		wincmn->set_hInstanceMtoW(2, hInstanceDatamod);
	} else {
		sprintf(cLoadPath,LD_M_TO_W_FILE_NAME,NS_M_TO_W_FN);
		MultiToWideChar( cLoadPath,   szDatamod);
		hInstanceDatamod=LoadLibrary((LPCWSTR)szDatamod);
		wincmn->set_hInstanceMtoW(2, hInstanceDatamod);
	}

	/// ﾕﾆｺｰﾄﾞからﾏﾙﾁﾊﾞｲﾄｺｰﾄﾞ変換用
	wincmn->set_hInstanceWtoM(0, (HINSTANCE)NULL);

//	if( nLangType == LANG_CHN ) {				// [NSV3 Porting]: TBD
//		sprintf(cLoadPath,LD_M_TO_W_FILE_NAME,NS_W_TO_M_CH_Latin1_FN);
//		MultiToWideChar( cLoadPath,   szDatamod);
//		hInstanceDatamod=LoadLibrary((LPCWSTR)szDatamod);
//		wincmn->set_hInstanceWtoM(1, hInstanceDatamod);
//	} else {
//		sprintf(cLoadPath,LD_M_TO_W_FILE_NAME,NS_W_TO_M_Latin1_FN);
//		MultiToWideChar( cLoadPath,   szDatamod);
//		hInstanceDatamod=LoadLibrary((LPCWSTR)szDatamod);
//		wincmn->set_hInstanceWtoM(1, hInstanceDatamod);
//	}

	if( nLangType == LANG_CHN ) {
		sprintf(cLoadPath,LD_M_TO_W_FILE_NAME,NS_W_TO_M_CH_FN);
		MultiToWideChar( cLoadPath,   szDatamod);
		hInstanceDatamod=LoadLibrary((LPCWSTR)szDatamod);
		wincmn->set_hInstanceWtoM(2, hInstanceDatamod);
	} else if( nLangType == LANG_TAW ) {
		sprintf(cLoadPath,LD_M_TO_W_FILE_NAME,NS_W_TO_M_TW_FN);
		MultiToWideChar( cLoadPath,   szDatamod);
		hInstanceDatamod=LoadLibrary((LPCWSTR)szDatamod);
		wincmn->set_hInstanceWtoM(2, hInstanceDatamod);
	} else {
		sprintf(cLoadPath,LD_M_TO_W_FILE_NAME,NS_W_TO_M_FN);
		MultiToWideChar( cLoadPath,   szDatamod);
		hInstanceDatamod=LoadLibrary((LPCWSTR)szDatamod);
		wincmn->set_hInstanceWtoM(2, hInstanceDatamod);
	}

//printf("hInstanceWtoM(%p,%p,%p)\n",	wincmn->get_hInstanceWtoM(0, 0),wincmn->get_hInstanceWtoM(0, 1),wincmn->get_hInstanceWtoM(0, 2));
}

/* ======================================================================== */
/**
 * マルチバイト／ユニコード変換テーブル用データモジュールアンロード
 * @param COMMON_DATA *wincmn \n
 *         I: Windows共通構造体
 *
 * @return			NONE
 *
 * @see				main()
 *
 * @note	2004-04-26 NSV6 BCD／BIN対応 \n
 * 			2005.12.02 [NSV660] ログアウト監視用開始時刻の再設定を組み込む。
*/
void UnLoadConvM_to_W( COMMON_DATA *wincmn ) {

	if( wincmn->get_hInstanceMtoW(0) )
		FreeLibrary(wincmn->get_hInstanceMtoW(0));
	if( wincmn->get_hInstanceMtoW(1) )
		FreeLibrary(wincmn->get_hInstanceMtoW(1));
	if( wincmn->get_hInstanceMtoW(2) )
		FreeLibrary(wincmn->get_hInstanceMtoW(2));
	if( wincmn->get_hInstanceMtoW(0) )
		FreeLibrary(wincmn->get_hInstanceWtoM(0));
	if( wincmn->get_hInstanceMtoW(1) )
		FreeLibrary(wincmn->get_hInstanceWtoM(1));
	if( wincmn->get_hInstanceMtoW(2) )
		FreeLibrary(wincmn->get_hInstanceWtoM(2));

}

/* ========================================================================= */
/**
* ラダーモニタ起動処理 \n
* ラダーモニタ関連モジュール(winmgr,plcmon,procon)の起動する。
*
* @param	 PLAUNCH_HANDLE pHandle	:ランチャー用ハンドル構造体のポインタ
* @param	 int            nParam	:関数パラメータ(言語番号)
* @param	 int            nFunc	:関数ファンクション(起動ID 2,3,6,7)
*
* @return	  0   : 正常終了\n
* @return	114   : winmgrロード失敗\n
* @return	115   : plcmonロード失敗\n
* @return	 -1   : ﾊﾟﾗﾒｰﾀ異常
* @note	2006.02.07 [NSV660] ﾗﾀﾞｰﾓﾆﾀ内蔵化
*
*/
static int LoadResourceData( mh_com *mh_rc, char *pLoadResourceName )
{
	error_code	ec          = 0;			/* 戻り値 */
	void 		*mod_exec	= NULL;			/* モジュールロード用 */
	u_int32 	color=0;
	u_int16 	type_lang=0, attr_rev=0;
	char		szLoadPath[255];


	sprintf(szLoadPath,"/fr0/Font/%s",pLoadResourceName);
	ec = _os_load(szLoadPath, &mh_rc, &mod_exec,
								(S_IREAD), &type_lang, &attr_rev, color);
//printf("LoadResourceData ec=%d,pLoadResourceName[%s],mh_rc=%p\n",ec,szLoadPath,mh_rc);
	return ec;
}

/* ======================================================================== */
/**
 * 指定されたリソース用データモジュールロード
 * @param COMMON_DATA *wincmn \n
 *         I: Windows共通構造体
 * @param int nLangType \n
 *         I: 言語番号(0=日本語/1=英語/2=中国語)
 *
 * @return	HINSTANCE	リソースハンドル(LoadLibraryからのレスポンス)
 *
 * @see
 *
 * @note	2007.07.08 [NSV670] 多言語化対応で新規作成
*/
//static	mh_com *mh_rc;
HINSTANCE LoadMultLangResource( int nLangType ) {
	TCHAR szRcName[MAX_PATH];
	char cmdprog[NAME_MAX]="";
#if 1
	char cRcName[MAX_PATH];
	/// リソース名をリソース番号から(RC_%01d.dat)作成する。
	sprintf(cRcName, LD_RESOUCE_FILE_NAME, NS_RC_PATH,nLangType);
	strcpy(cmdprog,"gzload ");
	strcat(cmdprog,cRcName);
	system (cmdprog);
//printf("LoadMultLangResource system cmdprog[%s] \n",cmdprog);
//	if ( LoadResourceData( mh_rc, cRcName ) != 0 ) {
//		return (HINSTANCE)NULL;
//	}
	sprintf(cRcName, RESOUCE_FILE_NAME, nLangType);
	return CreateNamedHandle(cRcName,WEM_HT_RC);
//	return (HINSTANCE)LoadLibrary( szRcName );
#else
	switch (nLangType) 	{
	case LANG_JPN:
		MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, RESOUCE_FILE_JPN, -1, szRcName, MAX_PATH );
		break;
	case LANG_ENG:
		MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, RESOUCE_FILE_ENG, -1, szRcName, MAX_PATH );
		break;
	case LANG_CHN:
		MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, RESOUCE_FILE_CHN, -1, szRcName, MAX_PATH );
		break;
	default :	// 現在未サポートのため、英語にしておく
		MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, RESOUCE_FILE_ENG, -1, szRcName, MAX_PATH );
		break;
	}
	return (HINSTANCE)LoadLibrary( szRcName );
#endif
}

/* ======================================================================== */
/**
 * 指定されたリソース用データモジュールアンロード
 * @param HINSTANCE	リソースハンドル(LoadLibraryからのレスポンス)
 * @return	void
 * @see
 * @note	2007.07.08 [NSV670] 多言語化対応で新規作成
*/
void UnLoadMultLangResource( HINSTANCE hInstance ) {
//	error_code	ec          = 0;			/* 戻り値 */
	FreeLibrary( hInstance );
//	ec=_os_unlink(mh_rc);
//printf("UnLoadMultLangResource ec=%d\n",ec);
//	mh_rc=NULL;
}


#if 0
static void MultiToWideChar(  LPCSTR   lpMultiByteStr,
					    	LPWSTR   lpWideCharStr)
{
}

/* ======================================================================== */
/**
 * マルチバイト／ユニコード変換テーブル用データモジュールロード
 * @param COMMON_DATA *wincmn \n
 *         I: Windows共通構造体
 * @param int nLangType \n
 *         I: 言語番号(0=日本語/1=英語/2=中国語)
 *
 * @return			NONE
 *
 * @see				main()
 *
 * @note	2004-04-26 NSV6 BCD／BIN対応 \n
 * 			2005.12.02 [NSV660] ログアウト監視用開始時刻の再設定を組み込む。
*/
void LoadConvM_to_W( COMMON_DATA *wincmn, int nLangType ) 
{
}

/* ======================================================================== */
/**
 * マルチバイト／ユニコード変換テーブル用データモジュールアンロード
 * @param COMMON_DATA *wincmn \n
 *         I: Windows共通構造体
 *
 * @return			NONE
 *
 * @see				main()
 *
 * @note	2004-04-26 NSV6 BCD／BIN対応 \n
 * 			2005.12.02 [NSV660] ログアウト監視用開始時刻の再設定を組み込む。
*/
void UnLoadConvM_to_W( COMMON_DATA *wincmn ) 
{
}

/* ========================================================================= */
/**
* ラダーモニタ起動処理 \n
* ラダーモニタ関連モジュール(winmgr,plcmon,procon)の起動する。
* 
* @param	 PLAUNCH_HANDLE pHandle	:ランチャー用ハンドル構造体のポインタ
* @param	 int            nParam	:関数パラメータ(言語番号)
* @param	 int            nFunc	:関数ファンクション(起動ID 2,3,6,7)
*
* @return	  0   : 正常終了\n
* @return	114   : winmgrロード失敗\n
* @return	115   : plcmonロード失敗\n
* @return	 -1   : ﾊﾟﾗﾒｰﾀ異常
* @note	2006.02.07 [NSV660] ﾗﾀﾞｰﾓﾆﾀ内蔵化
*
*/
static int LoadResourceData( mh_com *mh_rc, char *pLoadResourceName )
{
	return 0;
}

/* ======================================================================== */
/**
 * 指定されたリソース用データモジュールロード
 * @param COMMON_DATA *wincmn \n
 *         I: Windows共通構造体
 * @param int nLangType \n
 *         I: 言語番号(0=日本語/1=英語/2=中国語)
 *
 * @return	HINSTANCE	リソースハンドル(LoadLibraryからのレスポンス)
 *
 * @see			
 *
 * @note	2007.07.08 [NSV670] 多言語化対応で新規作成
*/
//static	mh_com *mh_rc;
HINSTANCE LoadMultLangResource( int nLangType ) {
	TCHAR szRcName[MAX_PATH];
	char cmdprog[NAME_MAX]="";
#if 1
	char cRcName[MAX_PATH];
	/// リソース名をリソース番号から(RC_%01d.dat)作成する。
//	sprintf(cRcName, LD_RESOUCE_FILE_NAME, NS_RC_PATH,nLangType);		//[NSV3 Porting]: no need to load .gz file
//	strcpy(cmdprog,"gzload ");
//	strcat(cmdprog,cRcName);
//	system (cmdprog);													///
//printf("LoadMultLangResource system cmdprog[%s] \n",cmdprog);
//	if ( LoadResourceData( mh_rc, cRcName ) != 0 ) {
//		return (HINSTANCE)NULL;
//	}
	sprintf(cRcName, RESOUCE_FILE_NAME, nLangType);
	return CreateNamedHandle(cRcName,WEM_HT_RC);
//	return (HINSTANCE)LoadLibrary( szRcName );
#else
	switch (nLangType) 	{
	case LANG_JPN:
		MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, RESOUCE_FILE_JPN, -1, szRcName, MAX_PATH );
		break;
	case LANG_ENG:
		MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, RESOUCE_FILE_ENG, -1, szRcName, MAX_PATH );
		break;
	case LANG_CHN:
		MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, RESOUCE_FILE_CHN, -1, szRcName, MAX_PATH );
		break;
	default :	// 現在未サポートのため、英語にしておく
		MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, RESOUCE_FILE_ENG, -1, szRcName, MAX_PATH );
		break;
	}
	return (HINSTANCE)LoadLibrary( szRcName );
#endif
}

/* ======================================================================== */
/**
 * 指定されたリソース用データモジュールアンロード
 * @param HINSTANCE	リソースハンドル(LoadLibraryからのレスポンス)
 * @return	void
 * @see			
 * @note	2007.07.08 [NSV670] 多言語化対応で新規作成
*/
void UnLoadMultLangResource( HINSTANCE hInstance )
{
}
#endif
