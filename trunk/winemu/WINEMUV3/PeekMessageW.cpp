/*
// @(h) PeekMessageW.C        ver 1.0 ( '99.08.16 S.Nakata )
// @(s)
//    	Intacore for OS-9対応 Window-NT エミュレート関数群
//		本関数は、Intacore for OS-9対応 Window-NT エミュレート関数に関する
//      関数群を集めたものである。
//
// 2000.09.01 木村 peek_message msg_read()ではなくmsg_peek()を呼び出すよう修正
//
*/

#include "runv3commoninclude.h"
#include "XWrap.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif


/*
//
//  機能     : 次のメッセージを調べる
//  
//  機能説明 : メールボックスの次のメッセージを調べる
//
//  返り値   : 1 ： 成功 ／ 0：失敗
//  
//  備考     : 
//
*/  
/* XXX */ /* no use? */ /* static? */
BOOL	PeekMessageW(LPMSG lpMsg,
					 HWND hWnd,
					 UINT wMsgFilterMin,
					 UINT wMsgFilterMax,
					 UINT wRemoveMsg)
{
#ifdef _LINUX
	assert( wMsgFilterMin == WM_LBUTTONDOWN );
	assert( wMsgFilterMax == WM_LBUTTONDOWN );
	assert( wRemoveMsg == PM_NOREMOVE );
	
	using xw::Display;
	using xw::Window;
	
	Display& display = Display::GetDefault();
	// [NSV3 Porting]: Checking Button Press and button release event
	return display.HasEvent( hWnd->now_win(), (ButtonPressMask),wRemoveMsg );	
#else
	MSG_MBOX_ID msgbox;
	error_code ec;
	
	if( wMsgFilterMin != WM_LBUTTONDOWN && wMsgFilterMin != WM_LBUTTONUP) {
		return( FALSE );
	}

	if (hWnd == 0)	msgbox = wincmn->getroot_hwnd()->mbox;
	else			msgbox = hWnd->mbox;

	lpMsg->any_win.win = 0;

	ec = msg_peek(msgbox, lpMsg ,MSG_TYPE_ANY, MSG_NOBLOCK);

	switch(ec) {
	case SUCCESS :

		TRACE0(("PEEK SUCCESS !! win=%p(%p),wtype=0x%x\n",
				lpMsg->any_win.win,
				(hWnd)? hWnd->win: 0, lpMsg->any_win.wtype));
		if ( lpMsg->any_win.win != 0 &&		/* 00.10.28 K.Konomi どのWindowをタッチしても入力ありとしてリターン */
			( lpMsg->any_win.wtype == WIN_MSG_BUTTON_DOWN || lpMsg->any_win.wtype == WIN_MSG_BUTTON_UP ) ){
			TRACE0(("PEEK TRUE PEEK SUCCESS !! win=%p(%p),wtype=0x%x %p\n",
					lpMsg->any_win.win,
					(hWnd)? hWnd->win: 0,
					lpMsg->any_win.wtype, wincmn->getroot_hwnd()->win));
			if ( wRemoveMsg == PM_REMOVE )
				ec = msg_read(msgbox, lpMsg,
							MSG_TYPE_ANY/*MSG_TYPE_PTR*/, MSG_NOBLOCK);
			return ( TRUE );
		}
		return ( FALSE );
	case EOS_MAUI_SIGNAL:				/*// シグナルが受信された*/
		return( FALSE );
	default :
		return( FALSE );
	}
	return( FALSE );
#endif	//_LINUX
}

#ifndef UNICODE
BOOL	PeekMessageA(LPMSG lpMsg,
					 HWND hWnd,
					 UINT wMsgFilterMin,
					 UINT wMsgFilterMax,
					 UINT wRemoveMsg)
{
	return( PeekMessageW( lpMsg, hWnd, wMsgFilterMin, wMsgFilterMax, wRemoveMsg ) );
}
#endif /* UNICODE */
