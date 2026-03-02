// @(h) GetParent.C        ver 1.0 ( '99.10.13 S.Nakata )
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

extern COMMON_DATA 			*wincmn;

//
//  機能     : 親のWindowsハンドルを返す（OS9000対応）
//  
//  機能説明 : 親のWindowsのハンドルを取得する
//
//  返り値   : ＨＷＮＤ
//  
//  備考     : 
//  
HWND GetParent(HWND hWnd)
{
	using xw::Display;
	using xw::Window;
	
	Window parent;

	// "win"を"hWnd->win"へ変更予定	
	Window win = Display::GetDefault().DefRootWindow();			
	//win.QueryTree( &parent, NULL );
	hWnd->win.QueryTree( &parent, NULL );						// [NSV3 Porting]: Using hWnd window handle
	
	if (wincmn->getroot_hwnd()->win == parent )	
		return(wincmn->getroot_hwnd());
	for ( int i=0; i < wincmn->getchild_wc_cnt(); i++){
		if (wincmn->getChild_Dataaddr(i)->child_hwnd != NULL ){
			if (wincmn->getChild_Dataaddr(i)->child_hwnd->win == parent )
				return(wincmn->getChild_Dataaddr(i)->child_hwnd);
		}
	}
	return( NULL );
}

