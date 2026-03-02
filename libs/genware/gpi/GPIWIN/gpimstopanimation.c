/*
* $(s)
* ファイル名
*			gpimstopanimation.c
*
* 機能
*			アニメーション停止ダイアログ
*
* 主関数
*			GPIMStopAnimationDlg()	- アニメーション停止ダイアログ
*			InitDialog()			- ダイアログ初期化
*			OnOK()					- OKボタン押下処理
*
* 著作権
*			Copyright(c) 2004-2007 International Laboratory Corp. 
*
* 履歴
*          version   ( 作成/修正日 作成/修正者 )
*          ---------------------------------------
* @(h)     ver 1.00  ( '07.05.16   曽田          )
*				- アニメーション停止処理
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
 *	<summary>		:	アニメーション停止ダイアログメッセージプロシージャ
 *
 *	<parameter>		:	-
 *
 *	<return>		:	-
 *
 *	<description>	:	ウィンドウメッセージに対応した各関数の呼び出し
 *						
 */
LRESULT CALLBACK GPIMStopAnimationDlg( HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam )
{
	int wmId, wmEvent;

	switch( message )
	{
	case WM_INITDIALOG:
		return InitDialog( hDlg,message,wParam,lParam );
		
	case WM_COMMAND:
		wmId    = LOWORD(wParam); 
		wmEvent = HIWORD(wParam); 
		// メニュー選択の解析:
		switch( wmId ) 
		{
			case IDCANCEL:
				if( OnOK( hDlg, message, wParam, lParam ) == FALSE ){
					return FALSE;
				}	
				EndDialog(hDlg, LOWORD(wParam));
				return TRUE;
			case IDOK:
				EndDialog(hDlg, LOWORD(wParam));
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
 *	<description>	:	コンボボックスのリストに表示中のパネル/ウィンドウIDを追加
 *						リストの先頭行を選択
 *						
 */
static BOOL InitDialog( HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam )
{
	HWND hSelectPageCombo = NULL;
	
	/* コンボボックス取得 */
	hSelectPageCombo = GetDlgItem( hDlg, IDC_SELECT_PAGE_COMBO );
	if( hSelectPageCombo == NULL ){
		return FALSE;
	}

	/* 表示中のパネル/ウィンドウの登録 */
	GPIMAddPanelID( hSelectPageCombo, TRUE );
	GPIMAddWindowID( hSelectPageCombo, TRUE );
	
	/* 先頭行を選択 */
	SendMessage( hSelectPageCombo , CB_SETCURSEL , 0, 0 );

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
 *	<description>	:	パネル/ウィンドウIDを取得し、アニメーションの停止
 *						処理を行う。
 *						パネル/ウィンドウIDコンボボックに直値が入っている
 *						場合がある。
 *						この場合、それぞれパネル/ウィンドウ番号として処理
 *						を行う。
 *						
 */
static BOOL OnOK( HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam )
{
	/* 変数の宣言 */
	LRESULT lCurSel = 0;
	LRESULT lItemData = 0;
	unsigned short usPageNo = 0;
	HWND hSelectPageCombo = NULL;
	TCHAR szSelectPage[MAX_ID_LENGTH+1];
	TCHAR szSection[MAX_SECTION_LENGTH+1];
	
	/* 変数の初期化 */
	memset( szSelectPage, 0, sizeof(szSelectPage) );
	memset( szSection, 0, sizeof(szSection) );
	
	/* コンボボックス取得 */
	hSelectPageCombo = GetDlgItem( hDlg, IDC_SELECT_PAGE_COMBO );
	if( hSelectPageCombo == NULL ){
		return TRUE;
	}
	
	lCurSel = SendMessage( hSelectPageCombo , CB_GETCURSEL , 0, 0 );
	if( CB_ERR == lCurSel ){
		/* コンボボックスに入力された文字列の取得 */
		GetDlgItemText( hDlg, IDC_SELECT_PAGE_COMBO, szSelectPage, MAX_ID_LENGTH );
		
		/* 入力された文字列が10進数値か確認 */
		if( GPIMIsDigitString( szSelectPage ) == FALSE ){
			GPIMMessageBox( hDlg, IDS_ERR_INVALID_PAGE, MB_OK | MB_ICONEXCLAMATION );
			SetFocus( hSelectPageCombo );
			return FALSE;
		}
		
		/* 直接入力の場合は画面番号として取得 */
		usPageNo = GetDlgItemInt( hDlg, IDC_SELECT_PAGE_COMBO, NULL, FALSE );
	}else{
		lItemData = SendMessage( hSelectPageCombo , CB_GETITEMDATA , (WPARAM)lCurSel , 0 );

		/* 画面番号を取得 */
		if( ISWINDOW( lItemData ) == 0 ){
			/* パネル */
			_stprintf( szSection, SECTION_GPANEL, GPIMGetActiveScreenIndex(), GETINDEX(lItemData) );
		}else{
			/* ウィンドウ */
			_stprintf( szSection, SECTION_GWINDOW, GPIMGetActiveScreenIndex(), GETINDEX(lItemData) );
		}
		usPageNo = GetPrivateProfileInt( szSection, KEY_NO, 0, GPIMGetConfigPath() );
	}

	/* アニメーション停止処理 */	
	GPIMSStopAnimation( usPageNo );
	return TRUE;
}
