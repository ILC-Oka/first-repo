// ============================================================================
// @(h) KeyTen.cpp
//	
//	仮想キーボードDLL
//	

#include "IPSSCommonInclude.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

#define IDC_KBUTTON1                    31100
#define WM_USER_KEY (WM_USER+100)		//	ダイアログ経由キー入力処理

static _TCHAR cTenKey[] = 
						{'0', '1', '2', '3', '4', '5', '6', '7', '8', '9',
						 'A', 'B', 'C', 'D', 'E', 'F', '.', ' ', '+', '-',
						 '*', '/' };

/*
// MODULE   : GetKeyCaption
// ABSTRACT : チェックが変更されたので表示キー番号を変更
// FUNCTION : none
// NOTE     : 
// RETURN   : 
// CREATE   : 99-10-12    清水剛 ( for OS-9 )
// UPDATE   : none
*/
BOOL TK_GetKeyCaption( TCHAR *szBuf, WORD wKeyID )
{
	szBuf[1] = '\0';
	szBuf[0] = cTenKey[wKeyID - IDC_KBUTTON1];
	if ( szBuf[0] == '\0' ){
		szBuf[0] = ' ';
		return( FALSE );
	}
	return( TRUE );
}

/*
// MODULE   : SetAndSendKey
// ABSTRACT : キーコードのセットと親ウィンドウへの通知
// FUNCTION : none
// NOTE     : 
// RETURN   : 
// CREATE   : 98-09-28    普家浩文
// UPDATE   : 99-10-12    清水剛 ( for OS-9 )
*/
void TK_SetAndSendKey(HWND hParent, WPARAM wParam, WORD wType)
{
	ULONG ulLparam = 0;
	
	if ( wType == 1 ){
		ulLparam = 1;//	仮想キー
	}

	if(wType == 1)
		PostMessage(hParent, WM_USER_KEY, wParam, (LPARAM)ulLparam);
	else
		SendMessage(hParent, WM_USER_KEY, wParam, (LPARAM)ulLparam);
}
