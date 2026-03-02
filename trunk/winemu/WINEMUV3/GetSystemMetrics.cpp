// @(h) GetSystemMatrics.C        ver 1.0 ( '99.08.16 S.Nakata )
// @(s)
//    	Intacore for OS-9対応 Window-NT エミュレート関数群
//		本関数は、Intacore for OS-9対応 Window-NT エミュレート関数に関する
//      関数群を集めたものである。
//
#include "runv3commoninclude.h"
#include "XWrap.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

extern COMMON_DATA *wincmn;

//
//  機能     : Windowsのディスプレイ情報取得（OS9000対応）
//  
//  機能説明 : Windowsのディスプレイ要素のサイズ等を取得する
//
//  返り値   : 要求した要素
//  
//  備考     : 
//  
int	GetSystemMetrics(int nIndex)	// system metric or configuration setting to retrieve 
{
	using xw::Display;
	using xw::Window;
	
	xw::Rect winstat;
	HWND rootHwnd = wincmn->getroot_hwnd();
//	rootHwnd->win.GetRect(winstat);

	::XWindowAttributes attr;
	rootHwnd->win.GetWindowAttributes( &attr );

	switch ( nIndex )
	{
	case SM_CXSCREEN:
		return ( attr.width );
	case SM_CYSCREEN:
	return ( attr.height );
	case SM_CXFIXEDFRAME:
	return ( 2 );
	case SM_CYFIXEDFRAME:
	return ( 2 );
	case SM_CXFRAME:
		return ( 2 );
	case SM_CYFRAME:
	return ( 2 );
	case SM_CYMINIMIZED:			/*	タイトルバーの高さ	*/
		return (30);
	default:
		break;
	}

	return( 0 );
	
	
	return( 0 );
}
