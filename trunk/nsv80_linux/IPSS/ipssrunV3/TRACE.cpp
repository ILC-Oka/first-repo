// ============================================================================
// @(h) TRACE.cpp

//	
//	デバッグ設定
//	

#include "IPSSCommonInclude.h"
#include "RCDLLH.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif



// MODULE   : PNLTraceSettingDlgProc
// ABSTRACT : トレース設定ダイアログ
// FUNCTION : none
// NOTE     : 
// RETURN   : 
// CREATE   : 98-10-29    普家浩文
// UPDATE   : none
LRESULT CALLBACK PNLTraceSettingDlgProc(HWND hwnd, UINT msg, 
													WPARAM mp1, LPARAM mp2)
{
	static PPANEL_RUN_GLOBAL pprgGlobal = NULL;
	PPANEL_DATETIME ppdData;
	HWND hItem;
	RECT rErea;
	_TCHAR szPass[STRING_MAX+1];
	int iTemp;
	
#ifndef _LINUX	
	switch (msg)
	{
		case WM_USER_KEY:					//	ダイアログ経由キー入力処理
			PNLPaswordDialogKey(hwnd, mp1, mp2, pprgGlobal, IDC_EDIT_PASSWORD);
			return(0);
			
      	case WM_INITDIALOG:
			pprgGlobal = (PPANEL_RUN_GLOBAL)mp2;
			
			//	入力長セット 
			SendDlgItemMessage(hwnd, IDC_EDIT_PASSWORD, EM_LIMITTEXT, 5, 0L);
			
			//	現在バッファ数セット
			_stprintf(szPass, TEXT("%d"), pprgGlobal->getbufferlines());
			SendDlgItemMessage(hwnd, IDC_EDIT_PASSWORD, 
										WM_SETTEXT, 0, (LPARAM)szPass);
			/* XXX */
			//	各チェックボックスセット
			SendDlgItemMessage(hwnd, IDC_CHECK1, BM_SETCHECK, 
							   pprgGlobal->getdebuggetdllinfo(), 0);
			SendDlgItemMessage(hwnd, IDC_CHECK2, BM_SETCHECK, 
							   pprgGlobal->getdebuggetpartsinfo(), 0);
			SendDlgItemMessage(hwnd, IDC_CHECK3, BM_SETCHECK, 
							   pprgGlobal->getdebuginit(), 0);
			SendDlgItemMessage(hwnd, IDC_CHECK4, BM_SETCHECK, 
							   pprgGlobal->getdebugquit(), 0);
			SendDlgItemMessage(hwnd, IDC_CHECK5, BM_SETCHECK, 
							   pprgGlobal->getdebugrefresh(), 0);
			SendDlgItemMessage(hwnd, IDC_CHECK6, BM_SETCHECK, 
							   pprgGlobal->getdebugonevent(), 0);
			SendDlgItemMessage(hwnd, IDC_CHECK7, BM_SETCHECK, 
							   pprgGlobal->getdebugoffevent(), 0);
			SendDlgItemMessage(hwnd, IDC_CHECK8, BM_SETCHECK, 
							   pprgGlobal->getdebugflickeron(), 0);
			SendDlgItemMessage(hwnd, IDC_CHECK9, BM_SETCHECK, 
							   pprgGlobal->getdebugflickeroff(), 0);
			SendDlgItemMessage(hwnd, IDC_CHECK10, BM_SETCHECK, 
							   pprgGlobal->getdebugconfirm(), 0);
			SendDlgItemMessage(hwnd, IDC_CHECK11, BM_SETCHECK, 
							   pprgGlobal->getdebuglistbar(), 0);
			SendDlgItemMessage(hwnd, IDC_CHECK12, BM_SETCHECK, 
							   pprgGlobal->getdebugnextcell(), 0);
			SendDlgItemMessage(hwnd, IDC_CHECK13, BM_SETCHECK, 
							   pprgGlobal->getdebugtimer(), 0);
			SendDlgItemMessage(hwnd, IDC_CHECK14, BM_SETCHECK, 
							   pprgGlobal->getdebugpostquery(), 0);
			
			break;
			
		case WM_COMMAND:
			ppdData = pprgGlobal->getdatedata();
        	switch(LOWORD(mp1))
			{
				case IDOK:							//	終了
					//	バッファサイズチェック
					GetDlgItemText(hwnd, IDC_EDIT_PASSWORD, szPass, 
														STRING_MAX);
#ifdef _LINUX
					CHAR	szMulti[128+1];
					WideCharToMultiByte( CP_ACP, 0, szPass, -1, &szMulti[0], 128 );
					sscanf(szMulti, "%d", &iTemp);
#else /* LINUX */
					_stscanf(szPass, TEXT("%d"), &iTemp);
#endif /* LINUX */
					if ( iTemp <= 0 || iTemp > PNL_DEBUG_LINES_MAX )
					{
						//	範囲外
						PNLFrameContinIDUlong(pprgGlobal, 
								IDS_BUFFER_SIZE_ERR, PNL_DEBUG_LINES_MAX);
						hItem = GetDlgItem(hwnd, IDC_EDIT_PASSWORD);
						SetFocus(hItem);
						return(0);
					}
					pprgGlobal->setbufferlines(iTemp);
					
					/* XXX */
					//	各チェックボックス確認
					pprgGlobal->setdebuggetdllinfo(
							(WORD)SendDlgItemMessage(hwnd, IDC_CHECK1, 
								(ULONG)BM_GETCHECK, (WPARAM)0, (LPARAM)0));
					pprgGlobal->setdebuggetpartsinfo(
							(WORD)SendDlgItemMessage(hwnd, IDC_CHECK2, 
								(ULONG)BM_GETCHECK, (WPARAM)0, (LPARAM)0));
					pprgGlobal->setdebuginit(
							(WORD)SendDlgItemMessage(hwnd, IDC_CHECK3, 
								(ULONG)BM_GETCHECK, (WPARAM)0, (LPARAM)0));
					pprgGlobal->setdebugquit(
							(WORD)SendDlgItemMessage(hwnd, IDC_CHECK4, 
								(ULONG)BM_GETCHECK, (WPARAM)0, (LPARAM)0));
					pprgGlobal->setdebugrefresh(
							(WORD)SendDlgItemMessage(hwnd, IDC_CHECK5, 
								(ULONG)BM_GETCHECK, (WPARAM)0, (LPARAM)0));
					pprgGlobal->setdebugonevent(
							(WORD)SendDlgItemMessage(hwnd, IDC_CHECK6, 
								(ULONG)BM_GETCHECK, (WPARAM)0, (LPARAM)0));
					pprgGlobal->setdebugoffevent(
							(WORD)SendDlgItemMessage(hwnd, IDC_CHECK7, 
								(ULONG)BM_GETCHECK, (WPARAM)0, (LPARAM)0));
					pprgGlobal->setdebugflickeron(
							(WORD)SendDlgItemMessage(hwnd, IDC_CHECK8, 
								(ULONG)BM_GETCHECK, (WPARAM)0, (LPARAM)0));
					pprgGlobal->setdebugflickeroff(
							(WORD)SendDlgItemMessage(hwnd, IDC_CHECK9, 
								(ULONG)BM_GETCHECK, (WPARAM)0, (LPARAM)0));
					pprgGlobal->setdebugconfirm(
							(WORD)SendDlgItemMessage(hwnd, IDC_CHECK10, 
								(ULONG)BM_GETCHECK, (WPARAM)0, (LPARAM)0));
					pprgGlobal->setdebuglistbar(
							(WORD)SendDlgItemMessage(hwnd, IDC_CHECK11, 
								(ULONG)BM_GETCHECK, (WPARAM)0, (LPARAM)0));
					pprgGlobal->setdebugnextcell(
							(WORD)SendDlgItemMessage(hwnd, IDC_CHECK12, 
								(ULONG)BM_GETCHECK, (WPARAM)0, (LPARAM)0));
					pprgGlobal->setdebugtimer(
							(WORD)SendDlgItemMessage(hwnd, IDC_CHECK13, 
								(ULONG)BM_GETCHECK, (WPARAM)0, (LPARAM)0));
					pprgGlobal->setdebugpostquery(
							(WORD)SendDlgItemMessage(hwnd, IDC_CHECK14, 
								(ULONG)BM_GETCHECK, (WPARAM)0, (LPARAM)0));
					
					EndDialog(hwnd, IDOK);
					break;
				
				case IDCANCEL:						//	キャンセル
					EndDialog(hwnd, IDCANCEL);
					break;
				
				case IDC_KEYBOARD:					//	キーボード
					hItem = GetDlgItem(hwnd, IDC_EDIT_PASSWORD);
					GetWindowRect(hItem, &rErea);
					PNLPasswordKeyboard(hwnd, pprgGlobal, 
						STRING_KEY_TENKEY1_DEC, &rErea, IDC_EDIT_PASSWORD);
					break;
				
				case IDC_CLEAR:						//	バッファクリア
					PostMessage(pprgGlobal->getdebughandler(), WM_USER, 2, (LPARAM)0);
					break;
			}
			break;
			
		default:
			return(FALSE);
	}
#endif /*_LINUX*/
	return(TRUE);
}

// MODULE   : PNLTraceSetting
// ABSTRACT : トレース設定
// FUNCTION : none
// NOTE     : 
// RETURN   : 
// CREATE   : 98-10-29    普家浩文
// UPDATE   : none
int WINAPI PNLTraceSetting(HWND hWnd, PPANEL_RUN_GLOBAL pprgGlobal)
{
	ASSERT(pprgGlobal != NULL);
	DialogBoxParam(pprgGlobal->getresourceinstance(), 
				   MAKEINTRESOURCE(IDD_TRACE_SET), pprgGlobal->getmessagewindow(), 
					(DLGPROC)PNLTraceSettingDlgProc, (long)pprgGlobal);
	
	return(1);
}
