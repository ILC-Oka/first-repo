/*
* $(s)
* ファイル名
*			gpimshowanimation.c
*
* 機能
*			ウィンドウクローズダイアログ
*
* 主関数
*			GPIOpenWindowDlg()	- ウィンドウクローズダイアログ
*			InitDialog()		- ダイアログ初期化
*			OnOK()				- OKボタン押下処理
*
* 著作権
*			Copyright(c) 2004-2007 International Laboratory Corp. 
*
* 履歴
*          version   ( 作成/修正日 作成/修正者 )
*          ---------------------------------------
* @(h)     ver 1.00  ( '07.05.16   曽田          )
*				- ウィンドウクローズ処理
*
*/
#include <windows.h>
#include <stdio.h>
#include "resource.h"
#include <genifa.h>
#include <gevent.h>
#include <gwin.h>
#include "tchar.h"
#include "gpidefine.h"
#include "gpimenu.h"

static BOOL InitDialog( HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam );
static BOOL OnOK( HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam );

/*
 *	<summary>		:	ウィンドウクローズダイアログメッセージプロシージャ
 *
 *	<parameter>		:	-
 *
 *	<return>		:	-
 *
 *	<description>	:	ウィンドウメッセージに対応した各関数の呼び出し
 *						
 */
LRESULT CALLBACK GPIMCloseWindowDlg( HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam )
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
				return FALSE;
			}	
		}
		if( LOWORD(wParam) == IDOK || LOWORD(wParam) == IDCANCEL ) 
		{
			EndDialog(hDlg, LOWORD(wParam));
			/* ダイアログ終了時タイマを再開 */
			GPIMSetTimerStatus( TRUE );
			return TRUE;
		}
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
 *	<description>	:	コンボボックスのリストに表示中のウィンドウIDを追加
 *						リストの先頭行を選択
 *						
 */
static BOOL InitDialog( HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam )
{
	/* 変数の宣言 */
	HWND hSelectWindowCombo = NULL;
	
	/* コンボボックス取得 */
	hSelectWindowCombo = GetDlgItem( hDlg, IDC_SELECT_WINDOW_COMBO );
	if( hSelectWindowCombo == NULL ){
		return FALSE;
	}

	/* 入力部分の最大文字数を設定 */
	SendMessage( hSelectWindowCombo, CB_LIMITTEXT, (WPARAM)MAX_ID_LENGTH, 0 );
	
	/* コンボボックスのリストに表示中のウィンドウIDを登録 */
	GPIMAddWindowID( hSelectWindowCombo, TRUE );

	/* 先頭行を選択 */
	SendMessage( hSelectWindowCombo , CB_SETCURSEL , 0, 0 );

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
 *	<description>	:	ウィンドウIDを取得し、ウィンドウを閉じる処理を行う。
 *						ウィンドウIDコンボボックス直値が入っている場合がある。
 *						この場合、ウィンドウ番号として処理を行う。
 */
static BOOL OnOK( HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam )
{
	/* 変数の宣言 */
	size_t uiLength = 0;
	LRESULT lCurSel = 0;
	unsigned long ulPageInfo = 0;
	unsigned short usWindowNo = 0;
	HWND hSelectWindowCombo = NULL;
	TCHAR szSelectWindow[MAX_ID_LENGTH+1];

	/* 変数の初期化 */
	memset( szSelectWindow, 0, sizeof(szSelectWindow) );

	/* コンボボックス取得 */
	hSelectWindowCombo = GetDlgItem( hDlg, IDC_SELECT_WINDOW_COMBO );
	if( hSelectWindowCombo == NULL ){
		return FALSE;
	}

	lCurSel = SendMessage( hSelectWindowCombo , CB_GETCURSEL , 0, 0 );
	if( CB_ERR == lCurSel ){
// RD-030 数値入力禁止 >>
#if 0
		/* コンボボックスに入力された文字列の取得 */
		GetDlgItemText( hDlg, IDC_SELECT_WINDOW_COMBO, szSelectWindow, MAX_ID_LENGTH );

		/* 入力された文字列が10進数値か確認 */
		if( GPIMCheckValue( szSelectWindow, MIN_PAGE_NO, MAX_PAGE_NO ) != GPIM_NO_ERROR ){
			/* 表示するパネルを選択するか画面番号を入力してください */
			GPIMMessageBox( hDlg, IDS_ERR_INVALID_CLOSEWINDOW, MB_OK | MB_ICONEXCLAMATION );
			SetFocus( hSelectWindowCombo );
			return FALSE;
		}

		/* 直接入力の場合はウィンドウ番号として取得 */
		usWindowNo = GetDlgItemInt( hDlg, IDC_SELECT_WINDOW_COMBO, NULL, FALSE );
#else
		GPIMMessageBox( hDlg, IDS_ERR_INVALID_CLOSEWINDOW, MB_OK | MB_ICONEXCLAMATION );
		SetFocus( hSelectWindowCombo );
		return FALSE;
#endif
// RD-030 数値入力禁止 <<
	}else{
		/* リストの文字列の取得 */
		 SendMessage( hSelectWindowCombo , CB_GETLBTEXT , (WPARAM)lCurSel , (LPARAM) (LPCSTR)szSelectWindow );
		
		if( _tcslen(szSelectWindow) == 0 ){
			/* メッセージを表示せずに無処理とする */
			return TRUE;
		}

		/* 選択行に設定しているインデックスを取得 */
		ulPageInfo = SendMessage( hSelectWindowCombo , CB_GETITEMDATA , (WPARAM)lCurSel , 0 );

		/* 画面番号を取得 */
		usWindowNo = GPIMGetPageNo( ulPageInfo );
	}

	/* ウィンドウの終了処理 */
	if( GPIMSCloseGWindow( usWindowNo ) == FALSE ){
		GPIMMessageBox( hDlg, IDS_ERR_FAILURE_CLOSEWINDOW, MB_OK | MB_ICONEXCLAMATION );
	}	

	return TRUE;
}