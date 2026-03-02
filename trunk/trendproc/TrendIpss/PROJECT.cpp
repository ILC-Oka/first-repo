// ============================================================================
// @(h) VSMEM.cpp  	2004.01.26 S.Nakata

//	
// @(s) データログタスク専用 共有メモリアクセス関数群
//	

// 修正履歴: 2004/01/26 新規

//	
//	プロジェクト
//	
/*
#include "nsbs.h"
#include <events.h>
#include <dexec.h>
#include <types.h>
#include <windows.h>
#include <tchar.h>
#include <stdlib.h>
#include <string.h>
#include <modes.h>
#include <winemu.h>

#include <dlogrun.h>
#include <ipssrun.h>
#include <memory.h>
#include <types.h>
*/
#include "TrendCommonInclude.h"

// ==========================================================================
/**
* PNLGetOpenProjectの説明 \n
* プロジェクトファイル(～.IPP) を検索して読み込む\n
* プロジェクトデータよりSB/SWの初期設定を行なう\n
* 起動時画面番号より画面データを読み出す\n
* 起動時銘板をセットする\n
* 
* @param	HWND				hWnd		I:ウィンドウハンドル
* @param	PPANEL_RUN_GLOBAL	pprgGlobal	I:ラン共通外部変数
* @param	_TCHAR				*ptcProj	I:プロジェクトファイル名\n
*											  起動時パラメータとして使用\n
*											  (NSでは未使用)\n
*
* @return	int	 1 : プロジェクトデータ読み込み成功\n
*				 0 : プロジェクトデータ読み込み失敗
*
* @see		Init
*/
// ==========================================================================
int WINAPI PNLGetOpenProject(HWND hWnd,PPANEL_RUN_GLOBAL pprgGlobal, _TCHAR *ptcProj)
{
	CHAR szWorkPath[MAX_PATH+1];
	CHAR *lpWorkFile;
	int iRet;
	WORD wNum;

	/* 新旧ファイル検索(IPP/ prj(XML)) */
	lpWorkFile = SearchPrjFile( szWorkPath );
	/* IPPが無ければ異常処理を行う */
	if( lpWorkFile == NULL ){
		return(0);
	}


	/* HOSTﾃﾞｰﾀﾌｧｲﾙの有無ﾁｪｯｸ追加 00/10/11 add nakata  */
	/*****	HOSTデータ取得	*****/
	///2006.10.12 getHostalldata引数用
	PANEL_USER_DLL	pudData;
	pudData.setprgGlobal( pprgGlobal );

	ASSERT(0);
	GetHostAllData( &pudData );

	ASSERT(pprgGlobal != NULL);
	/* プロジェクトパス、プロジェクトファイル名を保存 */


//	_stprintf(pprgGlobal->getprojectdatapath(), "%s", szWorkPath);
//	_stprintf(pprgGlobal->getprojectpath(), "%s", szWorkPath );
//	_stprintf(pprgGlobal->getprojectname(), "%s", lpWorkFile );
	//======================================================
	// [NSV3 Porting]:  Redmine 117,118,145,156
	//=====================================================
	swprintf((WCHAR *)pprgGlobal->getprojectdatapath(), "%s", szWorkPath);
	swprintf((WCHAR*)pprgGlobal->getprojectpath(), "%s", szWorkPath );
	swprintf((WCHAR*)pprgGlobal->getprojectname(), "%s", lpWorkFile );
	//	選択されたのでプロジェクトロード
	if ( PNLLoadProject(hWnd, pprgGlobal) == 1 ){
		///読出し成功
		return(1);
	}
	return (0);
}

//////////////////////////////////////////////////////////////////////////////
/**
 * PNLGetProjectVersionの説明\n
 * IPPファイルのOMRON_OEM情報にあるプロジェクトバージョンを取得する
 *
 * @param	PPANEL_RUN_GLOBAL	pprgGlobal	I:ラン共通外部変数のポインタ
 *
 * @return WORD : バージョン番号\n
 *
 * @see \n
 */
static WORD PNLGetProjectVersion(
	PPANEL_RUN_GLOBAL	pprgGlobal)			// 部品ハンドル
{
	WORD				wNSDVer=0;
	/* パラメータチェック */
	if( pprgGlobal == NULL ){
		return( 0 );
	}
	/* IPPのデータバージョン取得 */
	if( pprgGlobal->getprojectdata() ){
		memcpy( &wNSDVer, &pprgGlobal->getprojectdata()->cOemPara[2806], sizeof(WORD) );
		IPSSChgEndian16( (short *)&wNSDVer );
	}
	return( wNSDVer );
}


/**
  PNLLoadProject(プロジェクトファイル読み出し)\n
   IPPファイルを読み出してグローバル領域にポインタをセットする

 @param	HWND				hWnd		I:ｳｨﾝﾄﾞｳﾊﾝﾄﾞﾙ
 @param	PPANEL_RUN_GLOBAL	pprgGlobal	I:ラン共通外部変数

 @return	 int	1 : ﾌﾟﾛｼﾞｪｸﾄﾃﾞｰﾀ読み出し成功
					0 : ﾌﾟﾛｼﾞｪｸﾄﾃﾞｰﾀ読み出し異常

 @todo 1. 2005.02.15 APT04-165不具合修正(常時ﾛｸﾞが0件のときは、接続要求を出さない)
 @todo 2. 2008.06.06 [NSV800]CB/310不具合修正。プロジェクトデータ読出し後、バージョンを保持するように修正
 @todo 3. 2010.10.07 [NSV850] NEXトラブルシュータ 設定ファイルの読み出し

 @see PNLGetOpenProject
*/
int WINAPI PNLLoadProject(HWND hWnd, PPANEL_RUN_GLOBAL pprgGlobal)
{
	int iRet;
	int nPC = 0;
	int nCM = 0;
#ifdef	_LINUX
	TIMESTAMP	tsNow;
	TCHAR		szMesTitle[64];
#else //_LINUX
	FILETIME ftNow;
	SYSTEMTIME stNow;
#endif//_LINUX
	_TCHAR szFullpath[_MAX_PATH+1];
	PROJECT_FILE *pprjfileData;				//	プロジェクトデータ
	long lRet;
	
	// OMRON版OS9では、IPPファイルを検索
	CHAR szWorkPath[MAX_PATH+1];
	CHAR *lpWorkFile;

	ASSERT(pprgGlobal != NULL);

	lpWorkFile = SearchPrjFile( szWorkPath );
//	_stprintf(pprgGlobal->getprojectdatapath(), "%s", szWorkPath);
//	_stprintf(pprgGlobal->getprojectpath(), "%s", szWorkPath );
//	_stprintf(pprgGlobal->getprojectname(), "%s", lpWorkFile );
	//===================================================
	// [NSV3 Porting]: 117,118,145,156
	//===================================================
	swprintf((WCHAR*)pprgGlobal->getprojectdatapath(), "%s", szWorkPath);
	swprintf((WCHAR*)pprgGlobal->getprojectpath(), "%s", szWorkPath );
	swprintf((WCHAR*)pprgGlobal->getprojectname(), "%s", lpWorkFile );


	//	プロジェクトロード(共通関数)
	lRet = LoadPanelProjectDataRun(pprgGlobal->getprojectpath(), pprgGlobal->getprojectname(), &pprjfileData, 0);
	if ( lRet != 0 )
	{
		return(0);
	}
	iRet = 0;
	pprgGlobal->setprojectdata(pprjfileData);

	// todo 2. [NSV800] プロジェクトバージョン設定
	pprgGlobal->setProjectVersion(PNLGetProjectVersion(pprgGlobal));
  
	/// データログ設定読出し
	if(pprgGlobal->istrendinit()){
		PANEL_USER_DLL pudData;
		int nRet;
		pudData.setprgGlobal(pprgGlobal);
		pprgGlobal->settrenddata(pprgGlobal->trendinit(&pudData, &nRet,0));
		if( nRet < 0 ){	// ﾃﾞｰﾀﾛｸﾞ初期化結果
			return(0);
		}
	}

	/// アラーム設定読出し
	if(pprgGlobal->isalarminit()){
		PANEL_USER_DLL pudData;
 		int nRet,nSize[2];
		pudData.setprgGlobal(pprgGlobal);
		nSize[0] = pprgGlobal->getprojectdata()->pnlSystem.wAlarmRecord;
		nSize[1] = pprgGlobal->getprojectdata()->pnlSystem.wEventRecord;
		pprgGlobal->setalarmdata(pprgGlobal->alarminit(&pudData,
			pprgGlobal->getprojectdata()->pnlSystem.wAlarmFiles,nSize,&nRet, 0));
		if( nRet < 0 ){	// ｱﾗｰﾑ初期化結果
			return(0);
		}		
	}
	/// [NSV720]操作ログ設定読出し 2008.2.18
	if(pprgGlobal->isopeloginit()){
		PANEL_USER_DLL pudData;
		int nRet;

		pudData.setprgGlobal(pprgGlobal);
		pprgGlobal->opeloginit(&pudData, &nRet,0);
		if( nRet < 0 ){	// 操作ログ初期化結果
			return(0);
		}
	}
	
	/// todo 3. NEXトラブルシュータ設定読み出し
	if(pprgGlobal->isnextsinit()){
		PANEL_USER_DLL pudData;
		int nRet;

		pudData.setprgGlobal(pprgGlobal);
		pprgGlobal->nextsinit(&pudData, &nRet,0);
		if( nRet < 0 ){	// NEXトラブルシュータ初期化結果
			return 0;
		}
	}
	return(1);
}


// MODULE   : PNLReleaseProject
// ABSTRACT : プロジェクトの開放
// FUNCTION : none
// NOTE     : 
// RETURN   : 
// CREATE   : 98-09-22    普家浩文
// UPDATE   : none
/**
 * @todo 1. 2008.06.06:[NSV800]CB/310不具合修正。プロジェクトデータ解放後初期化するように修正。
*/
void WINAPI PNLReleaseProject(HWND hWnd, PPANEL_RUN_GLOBAL pprgGlobal)
{
	ASSERT(pprgGlobal != NULL);
	//	プロジェクトデータの開放
	FreePanelProjectHeader(pprgGlobal->getprojectdata());
	pprgGlobal->setprojectdata(NULL);
}


