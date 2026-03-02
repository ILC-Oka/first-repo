// @(h) InvalidateRect.c
//===========================================================================
// Intacore for OS-9
// Windows-NT emulate function module.
// Auther: K. Hara (Aug.12.'99)
//===========================================================================
// InvalidateRect 
//	The function adds a rectangle to the specified window's update region. 
//	The update region represents the portion of the window's client area that 
//	must be redrawn. 
//===========================================================================
#include "runv3commoninclude.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

extern COMMON_DATA *wincmn;
//---------------------------------------------------------------------------
//Parameters
//	hWnd		handle of window with changed update region 
//	lpRect		address of rectangle coordinates 
//	bErase		erase-background flag 
//Return Values
//	If the function succeeds, the return value is nonzero. 
//	If the function fails, the return value is zero. 
//---------------------------------------------------------------------------
BOOL	InvalidateRect(HWND hWnd, CONST RECT *lpRect, BOOL bErase)
{
	uint i;
	WIN_MSG winmsg;

	memset( &winmsg, 0x00, sizeof(WIN_MSG));
	for( i=0; i < (wincmn->getchild_wc_cnt()); i++){
		if( wincmn->getChild_Dataaddr(i)->child_hwnd != NULL ){
			if(	wincmn->getChild_Dataaddr(i)->child_hwnd->win == hWnd->win ){
				if(lpRect){
					if(wincmn->getinvalidateRectFlag()){	// まだPAINTされていない
						if(wincmn->getinvalidateRectFlag() == 2){	// 00.10.13 K.Konomi 2つ以上溜まっている時は矩形を合成
//if ( lpRect > wincmn->invalidateRect2 ) { wincmn->invalidateRect2(lpRect); } /* MMM */
							if(lpRect->left < wincmn->getinvalidateRectaddr2()->left)
								wincmn->getinvalidateRectaddr2()->left = lpRect->left;
							if(lpRect->right > wincmn->getinvalidateRectaddr2()->right)
								wincmn->getinvalidateRectaddr2()->right = lpRect->right;
							if(lpRect->top < wincmn->getinvalidateRectaddr2()->top)
								wincmn->getinvalidateRectaddr2()->top = lpRect->top;
							if(lpRect->bottom > wincmn->getinvalidateRectaddr2()->bottom)
								wincmn->getinvalidateRectaddr2()->bottom = lpRect->bottom;
							PostMessage(hWnd,WM_PAINT,1,0);
							return(TRUE);
						}
						wincmn->copyinvalidateRect2pointer(lpRect);
						wincmn->setinvalidateRectFlag(2);
					} else {
						wincmn->copyinvalidateRectpointer(lpRect);
						wincmn->setinvalidateRectFlag(1);
					}
				}
				PostMessage(hWnd,WM_PAINT,(lpRect)? 1:0,0);
				return(TRUE);
			}
		}
	}
	return(FALSE);
}
 
