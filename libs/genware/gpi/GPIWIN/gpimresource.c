/*
* $(s)
* ファイル名
*			gpimstartanimation.c
*
* 機能
*			GPIメニュー用リソース処理関数群
*
* 主関数
*			GPIMLoadResourceModule()- リソースDLLのロード
*			GPIMFreeResourceModule()- リソースDLLの解放
*			GPIMGetResourceHandle()	- リソースハンドルの取得
*
* 著作権
*			Copyright(c) 2004-2007 International Laboratory Corp. 
*
* 履歴
*          version   ( 作成/修正日 作成/修正者 )
*          ---------------------------------------
* @(h)     ver 1.00  ( '07.05.16   曽田          )
*				- GPIメニュー用リソース処理
*
*/
#include <windows.h>
#include <stdio.h>
#include <tchar.h>
#include "gpimenu.h"

static HINSTANCE hRCInstance = NULL;

/*
 *	<summary>		:	GPIメニュー用リソースDLLのロード
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	FALSE	:ロード失敗	
 *						TRUE	:ロード成功
 *
 *	<description>	:	GPIメニュー用リソースDLLをロード
 *						DLLはEXEが存在するフォルダに存在
 */
BOOL GPIMLoadResourceModule( void )
{
	TCHAR szPath[_MAX_PATH];
	
	/* 変数の初期化 */
	memset( szPath, 0, sizeof(szPath));

	/* リソースDLL */
	_stprintf( szPath, TEXT("%sGPIRC.DLL"), GPIMGetWorkFolder() );

	/* モジュールのロード */
	hRCInstance = LoadLibrary( szPath );

	if( hRCInstance ){
		return TRUE;
	}else{
		return FALSE;
	}
}

/*
 *	<summary>		:	GPIメニュー用リソースDLLの解放
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<description>	:	GPIメニュー用リソースDLLを解放
 */
void GPIMFreeResourceModule( void )
{
	if( hRCInstance != NULL ){
		FreeLibrary( hRCInstance );
		hRCInstance = NULL;
	}
}

/*
 *	<summary>		:	GPIメニュー用リソースDLLのハンドル取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	リソースDLLのハンドル
 *
 *	<description>	:	リソースDLLのハンドル取得
 */
HINSTANCE GPIMGetResourceHandle( void )
{
	return hRCInstance;
}
