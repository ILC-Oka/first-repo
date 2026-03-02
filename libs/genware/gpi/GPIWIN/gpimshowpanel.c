/*
* $(s)
* ファイル名
*			gpimshowanimation.c
*
* 機能
*			パネル切換ダイアログ
*
* 主関数
*			GPIMShowPanelDlg()	- パネル切換ダイアログ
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
*				- アニメーション開始処理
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
 *	<summary>		:	パネル切換ダイアログメッセージプロシージャ
 *
 *	<parameter>		:	-
 *
 *	<return>		:	-
 *
 *	<description>	:	ウィンドウメッセージに対応した各関数の呼び出し
 *						
 */
LRESULT CALLBACK GPIMShowPanelDlg( HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam )
{
	switch( message )
	{
	case WM_INITDIALOG:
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
 *	<description>	:	コンボボックスのリストにパネルIDを追加
 *						リストの先頭行を選択
 *						
 */
static BOOL InitDialog( HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam )
{
	/* 変数の宣言 */
	HWND hSelectPanelCombo = NULL;
	
	/* コンボボックス取得 */
	hSelectPanelCombo = GetDlgItem( hDlg, IDC_SELECT_PANEL_COMBO );
	if( hSelectPanelCombo == NULL ){
		return FALSE;
	}

	/* 入力部分の最大文字数を設定 */
	SendMessage( hSelectPanelCombo, CB_LIMITTEXT, (WPARAM)MAX_ID_LENGTH, 0 );

	/* コンボボックスのリストにパネルIDを登録 */
	GPIMAddPanelID( hSelectPanelCombo, FALSE );

	/* 先頭行を選択 */
	SendMessage( hSelectPanelCombo , CB_SETCURSEL , 0, 0 );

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
 *	<description>	:	パネルを取得し、パネル切換処理を行う。
 *						パネルコンボボックスに直値が入っている場合がある。
 *						この場合、パネル番号として処理を行う。
 *						
 */
static BOOL OnOK( HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam )
{
	/* 変数の宣言 */
	size_t uiLength = 0;
	LRESULT lCurSel = 0;
	unsigned long ulPageInfo = 0;
	unsigned short usPanelNo = 0;
	unsigned long ulNo = 0;
	HWND hSelectPanelCombo = NULL;
	TCHAR szSelectPanel[MAX_ID_LENGTH+1];
	TCHAR szMaxPageNo[MAX_ID_LENGTH+1];

	/* 変数の初期化 */
	memset( szSelectPanel, 0, sizeof(szSelectPanel) );
	memset( szMaxPageNo, 0, sizeof(szMaxPageNo) );

	/* コンボボックス取得 */
	hSelectPanelCombo = GetDlgItem( hDlg, IDC_SELECT_PANEL_COMBO );
	if( hSelectPanelCombo == NULL ){
		return TRUE;
	}

	/* 現在選択中の行を取得 */
	lCurSel = SendMessage( hSelectPanelCombo , CB_GETCURSEL , 0, 0 );
	if( CB_ERR == lCurSel ){
		/* 選択中の行がなかったため、入力された文字列を確認する */
#if 0
		/* コンボボックスに入力された文字列の取得 */
		GetDlgItemText( hDlg, IDC_SELECT_PANEL_COMBO, szSelectPanel, MAX_ID_LENGTH );

		if( GPIMCheckValue( szSelectPanel, MIN_PAGE_NO, MAX_PAGE_NO ) != GPIM_NO_ERROR ){
			/* 表示するパネルを選択するか画面番号を入力してください */
			GPIMMessageBox( hDlg, IDS_ERR_INVALID_SHOWPANEL, MB_OK | MB_ICONEXCLAMATION );
			SetFocus( hSelectPanelCombo );
			return FALSE;
		}

		/* 直接入力の場合はパネル番号として取得 */
		usPanelNo = GetDlgItemInt( hDlg, IDC_SELECT_PANEL_COMBO, NULL, FALSE );
#else
		GPIMMessageBox( hDlg, IDS_ERR_INVALID_SHOWPANEL, MB_OK | MB_ICONEXCLAMATION );
		SetFocus( hSelectPanelCombo );
		return FALSE;
#endif
	}else{
		/* リストの文字列の取得 */
		 SendMessage( hSelectPanelCombo , CB_GETLBTEXT , (WPARAM)lCurSel , (LPARAM) (LPCSTR)szSelectPanel );
		
		if( _tcslen(szSelectPanel) == 0 ){
			/* メッセージを表示せずに無処理とする */
			return TRUE;
		}
		/* 選択行に設定しているインデックスを取得 */
		ulPageInfo = SendMessage( hSelectPanelCombo , CB_GETITEMDATA , (WPARAM)lCurSel , 0 );

		/* パネル番号を取得 */
		usPanelNo = GPIMGetPageNo( ulPageInfo );
	}
	
	/* パネル切換イベントの送信 */
	if( GPIMSShowPanel( usPanelNo ) == FALSE ){
		GPIMMessageBox( hDlg, IDS_ERR_FAILURE_SHOWPANEL, MB_OK | MB_ICONEXCLAMATION );
	}

	return TRUE;
}

