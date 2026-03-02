// @(h) WinCap.C        ver 1.0 ( '99.08.16 S.Nakata )
/*
//===========================================================================
// Intacore for OS-9
// Windows-NT emulate function module.
// Auther: K. Hara (Aug.12.'99)
//===========================================================================
//  IPSSDrawCaptionMes
//===========================================================================
*/
#include "runv3commoninclude.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

/* XXX */
extern COMMON_DATA *wincom;


//	機能	: 文字列描画
//	
//	返り値	: なし
//
//	機能説明: 指定矩形領域内に文字列を描画します。
//
void WINAPI IPSSDrawCaptionMes(
			void *pHandle, // 部品ハンドル
			HWND hWnd, // ウィンドウハンドル
			AGSWINDOW_SYS *agsGS, // GENIFA描画ハンドル
			RECT *r,// 描画矩形
			IPSS_CAPTION *pCaption, // 文字属性
			TCHAR *pszString ) // 文字列
{
	TEXTATTRIBUTE ta;
	rect rBounds;

	_tcscpy( ta.szFontName,pCaption->font.szFontName );
	// << K.Onishi 95版対応
			// T.Sota	英語環境対応 <<
	ta.nFontPoint = pCaption->font.nFontPoint;
	ta.wFontStyle = pCaption->font.wFontStyle;
	ta.bFontColor = pCaption->font.bFontColor;
	ta.bBackColor = -1;
	ta.wUnderline = 0;
	ta.wStrikeOut = 0;
	ta.nHPosition = pCaption->nCaptionAttrH;
	ta.nHOffset = pCaption->nCaptionOfstH;
	ta.nVPosition = pCaption->nCaptionAttrV;
	ta.nVOffset = pCaption->nCaptionOfstV;

/* XXX */
	rBounds.Xmin = (short)r->left;
	rBounds.Ymin = (short)r->top;
	rBounds.Xmax = (short)r->right-1;
	rBounds.Ymax = (short)r->bottom-1;

	draw_caption_unicode( agsGS, &rBounds, &ta, pszString );
	
	return ;
}
