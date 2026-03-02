// @(h) GetWindow.c
//===========================================================================
// Intacore for OS-9
// Windows-NT emulate function module.
// Auther: K. Hara (Aug.12.'99)
//===========================================================================
// FindClose
//	The function closes the specified search handle. The FindFirstFile and 
//	FindNextFile functions use the search handle to locate files with names 
//	that match a given name. 
//===========================================================================
#include "runv3commoninclude.h"
#include "XWrap.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

extern COMMON_DATA *wincmn;

//---------------------------------------------------------------------------
//Parameters
//	hFindFile			file search handle 
//Return Values
//	If the function succeeds, the return value is nonzero. 
//	If the function fails, the return value is zero.
//	To get extended error information, call GetLastError. 
//---------------------------------------------------------------------------
/**
 * 指定されたウィンドウと指定された関係（Zオーダー またはオーナー）にあるウィンドウのハンドルを返す関数です \n
 * @param HWND hWnd  \n
 * 			I: このウィンドウを元に、uCmd パラメータの値に基づいてウィンドウを検索する \n
 * @param UINT uCmd  \n
 * 			I: 指定したウィンドウとハンドルを取得するウィンドウとの関係を指定する \n
 *				GW_CHILD 		: Z ｵｰﾀﾞｰが一番上の子ｳｨﾝﾄﾞｳのﾊﾝﾄﾞﾙを取得する。それ以外の場合は、NULL を返す\n
 *				GW_ENABLEDPOPUP : 指定したｳｨﾝﾄﾞｳをｵｰﾅ-とする有効なﾎﾟｯﾌﾟｱｯﾌﾟｳｨﾝﾄﾞｳのﾊﾝﾄﾞﾙを取得する(NSv6未対応)\n
 *				GW_HWNDFIRST 	: 指定したｳｨﾝﾄﾞｳで最も高い Z ｵｰﾀﾞｰを持つｳｨﾝﾄﾞｳのﾊﾝﾄﾞﾙを取得する。(NSv6未対応)\n
 *				GW_HWNDLAST 	: 指定したｳｨﾝﾄﾞｳで最も低い Z ｵｰﾀﾞｰを持つｳｨﾝﾄﾞｳのﾊﾝﾄﾞﾙを取得する。(NSv6未対応)\n
 *				GW_HWNDPREV 	: 指定したｳｨﾝﾄﾞｳより Z ｵｰﾀﾞｰが 1 つ下のｳｨﾝﾄﾞｳのﾊﾝﾄﾞﾙを取得します。\n
 *				GW_HWNDNEXT 	: 指定したｳｨﾝﾄﾞｳより Z ｵｰﾀﾞｰが 1 つ上のｳｨﾝﾄﾞｳのﾊﾝﾄﾞﾙを取得します。\n
 *				GW_OWNER 		: 指定したｳｨﾝﾄﾞｳのｵｰﾅｰｳｨﾝﾄﾞｳのﾊﾝﾄﾞﾙを取得する。
 *
 * @return HWND : 見つかった　: 見つかったｳｨﾝﾄﾞｳのﾊﾝﾄﾞﾙを返す\n
 *				  見つからない: NULL を返す
 *
 * @see IPSSSerchTempInput()
 * @todo 
 * @note 2004.04.12 NSV6:ﾃﾝﾎﾟﾗﾘ入力部品用でｳｨﾝﾄﾞｳ検索処理必要なため、内部処理実装する。
 *
 */
HWND GetWindow(HWND hWnd,UINT uCmd)
{
	if( !hWnd ) return (NULL);

	using xw::Display;
	using xw::Window;
	
	Window parent;
	std::vector<Window> child;
	
	// 親ウィンドウを取得
	if( !(hWnd->win).QueryTree( &parent, NULL ) ) return NULL;

	// 子ウィンドウを取得
	if( !parent.QueryTree( NULL, &child ) ) return NULL;
	

	// 最前面のｳｨﾝﾄﾞｳﾊﾝﾄﾞﾙ取得
	if( uCmd == GW_CHILD )
	{	
		return( GetForegroundWindow() );
	}
	// 一つ下のｳｨﾝﾄﾞｳﾊﾝﾄﾞﾙ取得
	else if( uCmd == GW_HWNDPREV )
	{
		// 中の実装は後々します
		return((HWND)NULL);		
	}
	// 一つ上のｳｨﾝﾄﾞｳﾊﾝﾄﾞﾙ取得
	else if( uCmd == GW_HWNDNEXT )
	{
		// 中の実装は後々します
		return((HWND)NULL);
		
	}
	// 親ｳｨﾝﾄﾞｳﾊﾝﾄﾞﾙ取得
	else if( uCmd == GW_OWNER )
	{
		return((HWND)NULL);		
	}
	// その他未対応
	else
	{
		return((HWND)NULL);
	}
	
	
	return((HWND)NULL);
}
