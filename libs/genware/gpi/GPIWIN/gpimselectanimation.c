/*
* $(s)
* ファイル名
*			gpimselectanimation.c
*
* 機能
*			アニメーション選択ダイアログ
*
* 主関数
*			GPIMSelectAnimationDlg()- アニメーション選択ダイアログ
*			InitDialog()			- ダイアログ初期化
*			OnSelectChange()		- パネル/ウィンドウコンボボックスの変更処理
*			OnOK()					- OKボタン押下処理
*
* 著作権
*			Copyright(c) 2004-2007 International Laboratory Corp. 
*
* 履歴
*          version   ( 作成/修正日 作成/修正者 )
*          ---------------------------------------
* @(h)     ver 1.00  ( '07.05.16   曽田          )
*				- アニメーション選択処理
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
static void OnSelectChange( HWND hDlg, HWND hSelectPageCombo );
static BOOL OnOK( HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam );

/*
 *	<summary>		:	アニメーション選択ダイアログメッセージプロシージャ
 *
 *	<parameter>		:	-
 *
 *	<return>		:	-
 *
 *	<description>	:	ウィンドウメッセージに対応した各関数の呼び出し
 *						
 */
LRESULT CALLBACK GPIMSelectAnimationDlg( HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam )
{
	int wmId, wmEvent;

	switch( message )
	{
	case WM_INITDIALOG:
		/* タイマイベントでイベントキューがあふれるためダイアログ表示中はタイマを停止 */
		GPIMSetTimerStatus( FALSE );
		return InitDialog( hDlg,message,wParam,lParam );
		
	case WM_COMMAND:
		wmId    = LOWORD(wParam); 
		wmEvent = HIWORD(wParam); 
		// メニュー選択の解析:
		switch( wmId ) 
		{
			case IDC_SELECT_PAGE_COMBO:
				if( HIWORD(wParam) == CBN_SELCHANGE){
					OnSelectChange( hDlg, (HWND)lParam );
				}
				return TRUE;				
			case IDOK:
				if( OnOK( hDlg, message, wParam, lParam ) == FALSE ){
					return FALSE;
				}	
				EndDialog(hDlg, LOWORD(wParam));
				/* ダイアログ終了時タイマを再開 */
				GPIMSetTimerStatus( TRUE );
				return TRUE;
			case IDCANCEL:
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
 *	<description>	:	コンボボックスのリストに表示中のパネル/ウィンドウIDを追加
 *						リストの先頭行を選択
 *						
 */
static BOOL InitDialog( HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam )
{
	/* 変数の宣言 */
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
	OnSelectChange( hDlg, hSelectPageCombo );

	return TRUE;
}

/*
 *	<summary>		:	パネル/ウィンドウコンボボックス選択行変更処理
 *
 *	<parameter>		:	-
 *
 *	<return>		:	-
 *
 *	<description>	:	変更されたパネル/ウィンドウIDを取得し、アニメーションID
 *						コンボボックスのリストを変更する。
 *						
 */
static void OnSelectChange( HWND hDlg, HWND hSelectPageCombo )
{
	/* 変数の宣言 */
	LRESULT lListIndex = 0;
	unsigned long ulPageInfo = 0;
	HWND hSelectAnimationCombo = NULL;

	/* コンボボックス取得 */
	hSelectAnimationCombo = GetDlgItem( hDlg, IDC_SELECT_ANIMATION_COMBO );
	if( hSelectAnimationCombo == NULL ){
		return;
	}

	/* 選択行の情報を取得 */
	lListIndex = SendMessage( hSelectPageCombo , CB_GETCURSEL , 0, 0 );
	ulPageInfo = SendMessage( hSelectPageCombo , CB_GETITEMDATA , lListIndex, 0 );

	/* アニメーションIDの再登録 */
	GPIMResetAnimationID( hSelectAnimationCombo, ISWINDOW(ulPageInfo), GETINDEX(ulPageInfo) );

	/* 先頭行を選択 */
	SendMessage( hSelectAnimationCombo , CB_SETCURSEL , 0, 0 );
}

/*
 *	<summary>		:	OKボタン押下処理
 *
 *	<parameter>		:	-
 *
 *	<return>		:	FALSE:	エラーあり
 *						TRUE:	エラーなし
 *
 *	<description>	:	パネル/ウィンドウIDとアニメーションIDを取得し、アニ
 *						メーションの開始処理を行う。
 *						パネル/ウィンドウIDコンボボックス、アニメーションID
 *						コンボボックスに直値が入っている場合がある。
 *						この場合、それぞれパネル/ウィンドウ番号とアニメーシ
 *						ョン番号として処理を行う。
 *						
 */
static BOOL OnOK( HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam )
{
	/* 変数の宣言 */
	LRESULT lCurSel = 0;
	unsigned long ulPageInfo = 0;
	unsigned short usPageNo = 0;	
	unsigned short usAnimationNo = 0;
	HWND hSelectPageCombo = NULL;
	HWND hSelectAnimationCombo = NULL;
	TCHAR szSelectPage[MAX_ID_LENGTH+1];
	TCHAR szSelectAnimation[MAX_ID_LENGTH+1];
	TCHAR szSection[MAX_SECTION_LENGTH+1];
	
	/* 変数の初期化 */
	memset( szSelectPage, 0, sizeof(szSelectPage) );
	memset( szSelectAnimation, 0, sizeof(szSelectAnimation) );
	memset( szSection, 0, sizeof(szSection) );
	
	/* コンボボックス取得 */
	hSelectPageCombo = GetDlgItem( hDlg, IDC_SELECT_PAGE_COMBO );
	hSelectAnimationCombo = GetDlgItem( hDlg, IDC_SELECT_ANIMATION_COMBO );
	if( hSelectPageCombo == NULL ){
		return TRUE;
	}
	if( hSelectAnimationCombo == NULL ){
		return TRUE;
	}

	/* 画面の取得 */
	lCurSel = SendMessage( hSelectPageCombo , CB_GETCURSEL , 0, 0 );
	if( CB_ERR == lCurSel ){
#if 0
		/* コンボボックスに入力された文字列の取得 */
		GetDlgItemText( hDlg, IDC_SELECT_PAGE_COMBO, szSelectPage, MAX_ID_LENGTH );
		
		if( GPIMCheckValue( szSelectPage, MIN_PAGE_NO, MAX_PAGE_NO ) != GPIM_NO_ERROR ){
			/* 表示するパネルを選択するか画面番号を入力してください */
			GPIMMessageBox( hDlg, IDS_ERR_INVALID_PAGE, MB_OK | MB_ICONEXCLAMATION );
			SetFocus( hSelectPageCombo );
			return FALSE;
		}
		
		/* 直接入力の場合は画面番号として取得 */
		usPageNo = GetDlgItemInt( hDlg, IDC_SELECT_PAGE_COMBO, NULL, FALSE );
#else
		GPIMMessageBox( hDlg, IDS_ERR_INVALID_PAGE, MB_OK | MB_ICONEXCLAMATION );
		SetFocus( hSelectPageCombo );
		return FALSE;
#endif
	}else{
		/* リストの文字列の取得 */
		 SendMessage( hSelectPageCombo , CB_GETLBTEXT , (WPARAM)lCurSel , (LPARAM) (LPCSTR)szSelectPage );
		
		if( _tcslen(szSelectPage) == 0 ){
			/* メッセージを表示せずに無処理とする */
			return TRUE;
		}
		ulPageInfo = SendMessage( hSelectPageCombo , CB_GETITEMDATA , (WPARAM)lCurSel , 0 );

		/* 画面番号を取得 */
		usPageNo = GPIMGetPageNo( ulPageInfo );
	}


	lCurSel = SendMessage( hSelectAnimationCombo , CB_GETCURSEL , 0, 0 );
	if( CB_ERR == lCurSel ){
// RD-078 数値入力禁止 >>
#if 0
		/* コンボボックスに入力された文字列の取得 */
		GetDlgItemText( hDlg, IDC_SELECT_ANIMATION_COMBO, szSelectAnimation, MAX_ID_LENGTH );
		
		if( GPIMCheckValue( szSelectAnimation, MIN_ANIMATION_NO, MAX_ANIMATION_NO ) != GPIM_NO_ERROR ){
			/* 表示するパネルを選択するか画面番号を入力してください */
			GPIMMessageBox( hDlg, IDS_ERR_INVALID_ANIMATION, MB_OK | MB_ICONEXCLAMATION );
			SetFocus( hSelectAnimationCombo );
			return FALSE;
		}
		
		/* 直接入力の場合は画面番号として取得 */
		usAnimationNo = GetDlgItemInt( hDlg, IDC_SELECT_ANIMATION_COMBO, NULL, FALSE );
#else
		GPIMMessageBox( hDlg, IDS_ERR_INVALID_ANIMATION, MB_OK | MB_ICONEXCLAMATION );
		SetFocus( hSelectAnimationCombo );
		return FALSE;
#endif
// RD-078 数値入力禁止 <<
	}else{
		/* リストの文字列の取得 */
		 SendMessage( hSelectAnimationCombo , CB_GETLBTEXT , (WPARAM)lCurSel , (LPARAM) (LPCSTR)szSelectAnimation );
		
		if( _tcslen(szSelectAnimation) == 0 ){
			/* メッセージを表示せずに無処理とする */
			return TRUE;
		}
		usAnimationNo = (unsigned short)SendMessage( hSelectAnimationCombo , CB_GETITEMDATA , (WPARAM)lCurSel , 0 );
	}

	/* アニメーション選択処理 */
	if( ISWINDOW(ulPageInfo) ){
		GPIMSSelectWindowAnimation( usPageNo, usAnimationNo );
	}else{
		/* パネル */
		TCHAR szSection[MAX_SECTION_LENGTH+1];
		unsigned short uiPageID = 0;
		_stprintf( szSection, SECTION_GPANEL, GPIMGetActiveScreenIndex(), GETINDEX(ulPageInfo) );
		uiPageID = GetPrivateProfileInt( szSection, KEY_IDVALUE, 0, GPIMGetConfigPath() );
		GPIMSSelectPanelAnimation( uiPageID, usAnimationNo );
	}
	
	return TRUE;
}

