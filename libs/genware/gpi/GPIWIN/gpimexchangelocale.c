/*
* $(s)
* ファイル名
*			gpimexchangelocale.c
*
* 機能
*			ロケールの切り換えダイアログ
*
* 主関数
*			GPIMExchangeLocaleDlg()	- ロケールの切り換えダイアログ
*			InitDialog()		- ダイアログ初期化
*			OnOK()				- OKボタン押下処理
*
* 著作権
*			Copyright(c) 2004-2007 International Laboratory Corp. 
*
* 履歴
*          version   ( 作成/修正日 作成/修正者 )
*          ---------------------------------------
* @(h)     ver 1.00  ( '07.10.22   hanbo          )
*				- 
*
*/
#include <windows.h>
#include <stdio.h>
#include "resource.h"
#include <genifa.h>
#include <gevent.h>
#include "tchar.h"
#include "gpidefine.h"
#include "gpimenu.h"

static BOOL InitDialog( HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam );
static BOOL OnOK( HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam );

/*
 *	<summary>		:	ウィンドウオープンダイアログメッセージプロシージャ
 *
 *	<parameter>		:	-
 *
 *	<return>		:	-
 *
 *	<description>	:	ウィンドウメッセージに対応した各関数の呼び出し
 *						
 */
LRESULT CALLBACK GPIMExchangeLocaleDlg( HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam )
{
	switch( message )
	{
	case WM_INITDIALOG:
		/* タイマイベントでイベントキューがあふれるためダイアログ表示中はタイマを停止 */
		GPIMSetTimerStatus( FALSE );
		return InitDialog( hDlg,message,wParam,lParam );
		
	case WM_COMMAND:
		if( LOWORD(wParam) == IDOK ){
			if( OnOK( hDlg, message, wParam, lParam ) == FALSE ){
				EndDialog(hDlg, LOWORD(wParam));
				/* ダイアログ終了時タイマを再開 */
				GPIMSetTimerStatus( TRUE );
				return FALSE;
			}	
			EndDialog(hDlg, LOWORD(wParam));
		}
		if( LOWORD(wParam) == IDOK || LOWORD(wParam) == IDCANCEL ) 
		{
			EndDialog(hDlg, LOWORD(wParam));
			/* ダイアログ終了時タイマを再開 */
			GPIMSetTimerStatus( TRUE );
			return TRUE;
		}
		break;
	default:
		break;
	}
    return FALSE;
}

/*
 *	<summary>		:	ダイアログ初期化
 *
 *	<parameter>		:	-
 *
 *	<return>		:	FALSE:	初期化失敗
 *						TRUE:	初期化成功
 *
 *	<description>	:	コンボボックスのリストにロケールを追加
 *						リストの先頭行を選択
 *						
 */
static BOOL InitDialog( HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam )
{
	/* 変数の宣言 */
	HWND hSelectWindowCombo = NULL;

	if( !hDlg ){
		return FALSE;
	}
	
	/* コンボボックス取得 */
	hSelectWindowCombo = GetDlgItem( hDlg, IDC_SELECT_LOCALE_COMBO );
	if( hSelectWindowCombo == NULL ){
		return FALSE;
	}

	/* 入力部分の最大文字数を設定 */
	SendMessage( hSelectWindowCombo, CB_LIMITTEXT, (WPARAM)MAX_ID_LENGTH, 0 );
	
	/* コンボボックスのリストにロケールIDを登録 */
	GPIMAddLocaleID( hSelectWindowCombo );

	/* 先頭行を選択 */
	//SendMessage( hSelectWindowCombo, CB_SETCURSEL, 0, 0 );
	SendMessage( hSelectWindowCombo, CB_SETCURSEL, GPIMGetCurrentLocale(), 0 );
	return TRUE;
}

/*
 *	<summary>		:	OKボタン押下処理
 *
 *	<parameter>		:	-
 *
 *	<return>		:	FALSE:	エラーあり
 *						TRUE:	エラーなし
 *
 *	<description>	:	
 */
static BOOL OnOK( HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam )
{
	/* 変数の宣言 */
	size_t uiLength = 0;
	unsigned char ucCurSel = 0;
	HWND hSelectLocaleCombo = NULL;
	TCHAR szSelectLocale[MAX_ID_LENGTH+1];

	/* 変数の初期化 */
	memset( szSelectLocale, 0, sizeof(szSelectLocale) );

	if( !hDlg ){
		return FALSE;
	}

	/* コンボボックス取得 */
	hSelectLocaleCombo = GetDlgItem( hDlg, IDC_SELECT_LOCALE_COMBO );
	if( hSelectLocaleCombo == NULL ){
		return FALSE;
	}
	
	/* セルの位置を取得する */
	ucCurSel = (unsigned char)SendMessage( hSelectLocaleCombo , CB_GETCURSEL , 0, 0 );
	if( CB_ERR == ucCurSel ){
		SetFocus( hSelectLocaleCombo );
		return FALSE;
	}else{

		/* リストの文字列の取得 */
		 SendMessage( hSelectLocaleCombo , CB_GETLBTEXT , (WPARAM)ucCurSel , (LPARAM) (LPCSTR)szSelectLocale );
		
		if( _tcslen(szSelectLocale) == 0 ){
			/* メッセージを表示せずに無処理とする */
			return TRUE;
		}
		/* 選択行に設定しているインデックスを取得 */
		SendMessage( hSelectLocaleCombo , CB_GETITEMDATA , (WPARAM)ucCurSel , 0 );
	}

	if( GPIMUpdate(ucCurSel) ){
		return TRUE;
	}else{
		return FALSE;
	}
}