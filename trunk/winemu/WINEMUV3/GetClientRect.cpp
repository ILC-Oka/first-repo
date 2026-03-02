// @(h) GetClientRect.C        ver 1.0 ( '99.08.16 S.Nakata )
// @(s)
//    	Intacore for OS-9対応 Window-NT エミュレート関数群
//		本関数は、Intacore for OS-9対応 Window-NT エミュレート関数に関する
//      関数群を集めたものである。
//
//  00.9.6 K.Konomi 左上座標は(0,0)を返すように修正
//
#include "runv3commoninclude.h"
#include "XWrap.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

//
//  機能     : クライアント矩形を取得する
//  
//  機能説明 : 指定のウィンドウのクライアント矩形を取得する
//
//  返り値   : TRUE:成功／FALSE:失敗
//  
//  備考     : 
//  
BOOL GetClientRect(HWND hWnd,
				   LPRECT lprc )
{
	xw::Rect winstat;
	hWnd->win.GetRect(winstat);
	lprc->left  = 0;
	lprc->right = winstat.width;
	lprc->top   = 0;
	lprc->bottom= winstat.height;
	return( TRUE );
#if 0
	ASSERT((hWnd != NULL) && (lprc != NULL));
	
	using xw::Display;
	using xw::Window;
	
	// �ȉ��A�q�E�B���h�E�𐶐����邽�߂̎b�菈��

	Display& display = Display::GetDefault();
	Window win = display.DefRootWindow();
	
	// �X�e�[�^�X�擾
	// "win"��"hWnd->now_win"�ɂ���\��
printf("BEFORE\n\n");
	XWindowAttributes attr;
//
	if(! win.GetWindowAttributes( &attr ) )
	{
		return FALSE;
	}
printf("AFTER\n");
	lprc->left  = 0;
	lprc->right = 800;//attr.width;
	lprc->top   = 0;
	lprc->bottom= 600;//attr.height;
	
	return( TRUE );
#endif
}
