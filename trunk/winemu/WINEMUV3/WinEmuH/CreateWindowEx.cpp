/*
// @(h) CreateWindow.C        ver 1.0 ( '99.08.16 S.Nakata )
// @(s)
//    	Intacore for OS-9対応 Window-NT エミュレート関数群
//		本関数は、Intacore for OS-9対応 Window-NT エミュレート関数に関する
//      関数群を集めたものである。
//
*/
/*KIMURA 2000/09/09 OFFスクリーンを一つにする*/
/*KIMURA 2000/10/11 MAUIが修正されたのでGFX_CM_8BITにする*/
/*KIMURA 2000/10/14 タイトルバーにはみだす*/
/*KIMURA 2000/10/14 �^�C�g���o�[�ɂ݂͂���*/
//#include <string.h>
#include <X11/Xlib.h>
#include "runv3commoninclude.h"
//#include "utl_win.h"
//#include "winemu.h" //a__
#include "apt2api.h"
#include "XWrap.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

#define BCR_INP_NAME "/pipe/pm_01/mp_barcode"

extern COMMON_DATA *wincmn;

#ifdef _DEBUG_ON
LPVOID lpParamDebug;
HWND	hWndDebug;
#endif//_DEBUG_ON

#ifdef _CHK_MEM	/* memoryの空き容量を算出 */
int get_free_mem_all( char *memo );
#endif

void WINAPI IPSSDrawCaptionMes(void *pHandle, HWND hWnd, AGSWINDOW_SYS *agsGS, RECT *r, IPSS_CAPTION *pCaption, TCHAR *pszString );
/*******************************************************************************
* COLORS
*******************************************************************************/
/**************************************************/
/* ＲＧＢ作成マクロ                               */
/**************************************************/
#define RGB_OS9(r, g, b) ((b & 0xff) | ( (g<<8) & 0xff00) | ((r<<16) & 0xff0000))

/**************************************************/
/* モノクロ変換マクロ                             */
/**************************************************/
#define GETMCOLOR(r, g, b) (BYTE)((299 * r + 587 * g + 114 * b) / 1000)

/*===========================================================================/
/*=== NS12,10,8用のカラーパレット                                        ===*/
/*===========================================================================/
/**************************************************/
/* カラーコード（赤）                             */
/**************************************************/
static unsigned char ucColorRed[256] = {
	0x00, 0x00, 0x00, 0x00, 0x80, 0x80, 0x80, 0xc0,
	0x80, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff,
    0xC0, 0xA6, 0xFF, 0xA0, 0x20, 0x40, 0x60, 0x80,
    0xC0, 0xC0, 0xC0, 0xC0, 0xC0, 0xC0, 0xC0, 0xC0,
    0x2C, 0x56, 0x87, 0xC0, 0x00, 0x2C, 0x56, 0x87,
    0xC0, 0xFF, 0x00, 0x2C, 0x56, 0x87, 0xC0, 0xFF,
    0x00, 0x2C, 0x56, 0x87, 0xC0, 0xFF, 0x00, 0x2C,
    0x56, 0x87, 0xC0, 0xFF, 0x2C, 0x56, 0x87, 0xC0,
    0x00, 0x2C, 0x56, 0x87, 0xC0, 0xFF, 0x00, 0x2C,
    0x56, 0x87, 0xC0, 0xFF, 0x00, 0x2C, 0x56, 0x87,
    0xC0, 0xFF, 0x00, 0x2C, 0x56, 0x87, 0xC0, 0xFF,
    0x00, 0x2C, 0x56, 0x87, 0xC0, 0xFF, 0x00, 0x2C,
    0x56, 0x87, 0xC0, 0xFF, 0x00, 0x2C, 0x56, 0x87,
    0xC0, 0xFF, 0x00, 0x2C, 0x56, 0x87, 0xC0, 0xFF,
    0x00, 0x2C, 0x56, 0x87, 0xC0, 0xFF, 0x00, 0x2C,
    0x56, 0x87, 0xC0, 0xFF, 0x00, 0x2C, 0x56, 0x87,
    0xC0, 0xFF, 0x00, 0x2C, 0x56, 0x87, 0xC0, 0xFF,
    0x00, 0x2C, 0x56, 0x87, 0xC0, 0xFF, 0x00, 0x2C,
    0x56, 0x87, 0xC0, 0xFF, 0x00, 0x2C, 0x56, 0x87,
    0xC0, 0xFF, 0x00, 0x2C, 0x56, 0x87, 0xC0, 0xFF,
    0x00, 0x2C, 0x56, 0x87, 0xC0, 0xFF, 0x00, 0x2C,
    0x56, 0x87, 0xC0, 0xFF, 0x00, 0x2C, 0x56, 0x87,
    0xC0, 0xFF, 0x00, 0x2C, 0x56, 0x87, 0xC0, 0xFF,
    0x00, 0x2C, 0x56, 0x87, 0xC0, 0xFF, 0x00, 0x2C,
    0x56, 0x87, 0xC0, 0xFF, 0x00, 0x2C, 0x56, 0x87,
    0xFF, 0x00, 0x2C, 0x56, 0x87, 0xC0, 0xFF, 0x2C,
    0x56, 0x87, 0xC0, 0x00, 0x2C, 0x56, 0x87, 0xC0,
    0xFF, 0x00, 0x2C, 0x56, 0x87, 0xC0, 0xFF, 0x00,
    0x2C, 0x56, 0x87, 0xC0, 0xFF, 0x00, 0x2C, 0x56,
    0x87, 0xC0, 0xFF, 0x2C, 0x56, 0x87, 0xC0, 0x18,
    0x25, 0x34, 0x44, 0x4D, 0x5F, 0x69, 0x72, 0x7D,
    0x92, 0x9D, 0xA8, 0xB4, 0xCC, 0xD8, 0xE5, 0xF2,
};

/**************************************************/
/* カラーコード（緑）                             */
/**************************************************/
static unsigned char ucColorGreen[256] = {
	0x00, 0x00, 0x80, 0x80, 0x00, 0x00, 0x80, 0xc0,
	0x80, 0x00, 0xff, 0xff, 0x00, 0x00, 0xff, 0xff,
    0xDC, 0xCA, 0xFB, 0xA0, 0xC0, 0xC0, 0xC0, 0xC0,
    0x20, 0x40, 0x60, 0x80, 0xC0, 0xC0, 0xC0, 0xC0,
    0x00, 0x00, 0x00, 0x00, 0x2C, 0x2C, 0x2C, 0x2C,
    0x2C, 0x2C, 0x56, 0x56, 0x56, 0x56, 0x56, 0x56,
    0x87, 0x87, 0x87, 0x87, 0x87, 0x87, 0xC0, 0xC0,
    0xC0, 0xC0, 0xC0, 0xC0, 0xFF, 0xFF, 0xFF, 0xFF,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x2C, 0x2C,
    0x2C, 0x2C, 0x2C, 0x2C, 0x56, 0x56, 0x56, 0x56,
    0x56, 0x56, 0x87, 0x87, 0x87, 0x87, 0x87, 0x87,
    0xC0, 0xC0, 0xC0, 0xC0, 0xC0, 0xC0, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x2C, 0x2C, 0x2C, 0x2C, 0x2C, 0x2C,
    0x56, 0x56, 0x56, 0x56, 0x56, 0x56, 0x87, 0x87,
    0x87, 0x87, 0x87, 0x87, 0xC0, 0xC0, 0xC0, 0xC0,
    0xC0, 0xC0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x2C, 0x2C,
    0x2C, 0x2C, 0x2C, 0x2C, 0x56, 0x56, 0x56, 0x56,
    0x56, 0x56, 0x87, 0x87, 0x87, 0x87, 0x87, 0x87,
    0xC0, 0xC0, 0xC0, 0xC0, 0xC0, 0xC0, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x2C, 0x2C, 0x2C, 0x2C, 0x2C, 0x2C,
    0x56, 0x56, 0x56, 0x56, 0x56, 0x56, 0x87, 0x87,
    0x87, 0x87, 0x87, 0x87, 0xC0, 0xC0, 0xC0, 0xC0,
    0xC0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0x00,
    0x00, 0x00, 0x00, 0x2C, 0x2C, 0x2C, 0x2C, 0x2C,
    0x2C, 0x56, 0x56, 0x56, 0x56, 0x56, 0x56, 0x87,
    0x87, 0x87, 0x87, 0x87, 0x87, 0xC0, 0xC0, 0xC0,
    0xC0, 0xC0, 0xC0, 0xFF, 0xFF, 0xFF, 0xFF, 0x18,
    0x25, 0x34, 0x44, 0x4D, 0x5F, 0x69, 0x72, 0x7D,
    0x92, 0x9D, 0xA8, 0xB4, 0xCC, 0xD8, 0xE5, 0xF2,
};

/**************************************************/
/* カラーコード（青）                             */
/**************************************************/
static unsigned char ucColorBlue[256] = {
	0x00, 0x80, 0x00, 0x80, 0x00, 0x80, 0x00, 0xc0,
	0x80, 0xff, 0x00, 0xff, 0x00, 0xff, 0x00, 0xff,
    0xC0, 0xF0, 0xF0, 0xA4, 0xC0, 0xC0, 0xC0, 0xC0,
    0xC0, 0xC0, 0xC0, 0xC0, 0x20, 0x40, 0x60, 0x80,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x2C, 0x2C, 0x2C, 0x2C, 0x2C, 0x2C, 0x2C, 0x2C,
    0x2C, 0x2C, 0x2C, 0x2C, 0x2C, 0x2C, 0x2C, 0x2C,
    0x2C, 0x2C, 0x2C, 0x2C, 0x2C, 0x2C, 0x2C, 0x2C,
    0x2C, 0x2C, 0x2C, 0x2C, 0x2C, 0x2C, 0x2C, 0x2C,
    0x2C, 0x2C, 0x2C, 0x2C, 0x56, 0x56, 0x56, 0x56,
    0x56, 0x56, 0x56, 0x56, 0x56, 0x56, 0x56, 0x56,
    0x56, 0x56, 0x56, 0x56, 0x56, 0x56, 0x56, 0x56,
    0x56, 0x56, 0x56, 0x56, 0x56, 0x56, 0x56, 0x56,
    0x56, 0x56, 0x56, 0x56, 0x56, 0x56, 0x56, 0x56,
    0x87, 0x87, 0x87, 0x87, 0x87, 0x87, 0x87, 0x87,
    0x87, 0x87, 0x87, 0x87, 0x87, 0x87, 0x87, 0x87,
    0x87, 0x87, 0x87, 0x87, 0x87, 0x87, 0x87, 0x87,
    0x87, 0x87, 0x87, 0x87, 0x87, 0x87, 0x87, 0x87,
    0x87, 0x87, 0x87, 0x87, 0xC0, 0xC0, 0xC0, 0xC0,
    0xC0, 0xC0, 0xC0, 0xC0, 0xC0, 0xC0, 0xC0, 0xC0,
    0xC0, 0xC0, 0xC0, 0xC0, 0xC0, 0xC0, 0xC0, 0xC0,
    0xC0, 0xC0, 0xC0, 0xC0, 0xC0, 0xC0, 0xC0, 0xC0,
    0xC0, 0xC0, 0xC0, 0xC0, 0xC0, 0xC0, 0xC0, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0x18,
    0x25, 0x34, 0x44, 0x4D, 0x5F, 0x69, 0x72, 0x7D,
    0x92, 0x9D, 0xA8, 0xB4, 0xCC, 0xD8, 0xE5, 0xF2,
};
/*===========================================================================/


// ==========================================================================
/**
* CreateColorRGBの説明 \n
* カラーパレットをセットする\n
* @param	HWND				hWnd		I:ウィンドウハンドル \n
*
* @return	short	1のみ \n
*
* @see		CreateRootWindow \n
* @todo 1.	[NSV620] モノクロ機種の場合モノクロ色に変換する \n
*/
// ==========================================================================
static short CreateColorRGB(HWND hWnd)
{
	xw::Colormap colormap = xw::Display::GetDefault().DefColorMap();

	for(int idx=0; idx<MAIN_NUM_COLORS; ++idx)
	{
		hWnd->pix.AllocColor(
			colormap,
			idx,
#ifndef _LINUX //NSV3 Porting:: Fix for redmine 10921 and 10116
			ucColorRed_NS5[idx],
			ucColorGreen_NS5[idx],
			ucColorBlue_NS5[idx]
#else
			ucColorRed[idx],
			ucColorGreen[idx],
			ucColorBlue[idx]
#endif
			);
	}

	return(1);
}
/*KIMURA 2000/10/14 タイトルバーにはみだす start*/
/*
//
//  機能     : ウィンドウタイトル描画（OS9000対応）
//  
//  機能説明 : ウィンドウのタイトルを描画する
//
//  返り値   : なし
//  
//  備考     :
//
*/  
void ChildDrawTitle(HWND	hWnd,
					 AGSWINDOW_SYS	*agsGS,
					 GFX_POS x,
					 GFX_POS y,
					 GFX_DIMEN width,
					 GFX_DIMEN height)
{
	int cx,cy,cth,i;
	RECT rCap;
	IPSS_CAPTION Cap;
	rect rect, *r0;

	cx = GetSystemMetrics(SM_CXFRAME);			/* 2 dot */
	cy = GetSystemMetrics(SM_CYFRAME);			/* 2 dot */
	cth = GetSystemMetrics(SM_CYMINIMIZED);		/* 30 dot*/

	/* 線の太さを設定する */
	pen_size(agsGS, 1, 1 );
	pen_color( agsGS, WIN_COLOR_BLACK );

	/* titlebar background (線は後で描く) */
	set_rect(&rect, x+1, y+1, width, y+cth-1 ); //NSV3 Porting::removed width-2 to resolved redmine bug #10868 where 2-pixel draw less for title
	draw_rect( agsGS, &rect, -1, WIN_TITLE_COLOR, WIN_TITLE_COLOR, 1, agsREP );

	/* Close BOX (線は後で描く)*/
	set_rect(&rect, width-cth-1, y+1, width, y+cth-1 );//NSV3 Porting::removed width-2 to resolved redmine bug #10868 where 2-pixel draw less for title
	draw_rect( agsGS, &rect, WIN_COLOR_BLACK, WIN_BACK_COLOR, WIN_BACK_COLOR, 1, agsREP );
	
	/* 矩形が線の後に描かれる場合があるので待つ処理を入れる */
	drw_gdc_sync( agsGS->drwctx );

	/* Titlbar Line */ 
	pen_color( agsGS, WIN_COLOR_BLACK );
#ifndef _LINUX	 // [NSV3 Porting]: Complete draw of widnow title
	move_to( agsGS, x+1, y+cth );
	line_to( agsGS, x+1, y+1 );
	line_to( agsGS, width-2, y+1 );
#else
	move_to( agsGS, x+1, y+cth-1 );
	line_to( agsGS, x+1, y+1 );
	line_to( agsGS, width-2, y+1 );
	line_to( agsGS, width-2, y+cth-1);
#endif



	/* Close Box Line [×] */
//[NSV3 Porting]: added change for close button drawing	issue 10470 resolved
#ifndef _LINUX
	move_to( agsGS, width-cth-cx+1, y+cy-1 );
	line_to( agsGS, width-cx+1, y+cth );
	move_to( agsGS, width-cth-cx+1, y+cth-1 );
	line_to( agsGS, width-cx, y+cy-1 );
#else
	int Xmid = ((width-cx+1) - (width-cth-cx))/2;
	int Ymid = ((y+cth) - (y+cy-2))/2;
	move_to( agsGS, width-cth-cx, y+cy-2 );
	line_to(agsGS, ((width-cth-cx) + Xmid), ((y+cy-2)+Ymid));
	move_to( agsGS, ((width-cth-cx) + Xmid+1), ((y+cy-2)+Ymid) );
	line_to( agsGS, width-cx+1, y+cth );
	XPoints_dmy Xpt;
	Xpt.x = ((width-cth-cx) + Xmid);
	Xpt.y = ((y+cy-2)+Ymid);
	DrawPoint(agsGS,&Xpt,1);
	move_to( agsGS, width-cx+1, y+cy-2 );
	line_to( agsGS, ((width-cx+1)-Xmid), ((y+cy-2)+ Ymid));
	move_to( agsGS, ((width-cx+1)-Xmid-1), ((y+cy-2)+ Ymid));
	line_to( agsGS, width-cth-cx, y+cth );
#endif

	/* タイトルが設定されていれば、それを表示する */
    for (i=0;i<wincmn->getchild_wc_cnt();i++) {
		if ( wincmn->getChild_Dataaddr(i)->child_hwnd == hWnd &&
		     wincmn->getChild_Dataaddr(i)->lpString ) {
			/*　文字列表示設定 */
			Cap.nCaptionAttrH=CAPTION_ATTR_LEFT;
			Cap.nCaptionOfstH=0;
			Cap.nCaptionAttrV=CAPTION_ATTR_CENTER;
			Cap.nCaptionOfstV=0;
			Cap.font.wFontStyle=FONT_STYLE_BOLD;
			Cap.font.nFontPoint=(short)16/*(min(cth*0.9,width/3))*/;
			_stprintf((TCHAR*)Cap.font.szFontName,"Standard");
			/* タイトル表示 */
			Cap.font.bFontColor=(BYTE)WIN_COLOR_WHITE;
			rCap.left=10;
			rCap.right=width-cth;
			rCap.top=5;
			rCap.bottom=cth-5;
			{
/*※※※※ IPSSDrawCaptionEx を呼び出すためダミーの部品ハンドルを作成しています */
/*※※※※ ベースウィンドウが無い場合は危険です */
				extern PPANEL_RUN_GLOBAL pprgGlobalData;		//	アプリケーション共通外部変数
				PANEL_USER_DLL usrdll;
				short nFontNumber;
				nFontNumber = 0;
				usrdll.setprgGlobal(pprgGlobalData);
				usrdll.setprwGlobal(pprgGlobalData->getchildrunwindow(0));
				r0 = usrdll.getprwGlobal()->getclipframe();
				usrdll.getprwGlobal()->setclipframe(NULL);	// 00.10.13 K.Konomi Frame内の時ダイアログタイトルが表示されないので
				agsGS->nPassWord = 0;					// 00.10.27 Shimizu  PASSWORD入力時に'*'が表示され場合の対策
				IPSSDrawCaptionEx(&usrdll,hWnd,agsGS,&rCap,&Cap,(TCHAR *)wincmn->getChild_Dataaddr(i)->lpString, &nFontNumber, -1 );
				usrdll.getprwGlobal()->setclipframe(r0);
			}
    		break;
    	}
    }
	/* 周辺枠も描く */
	pen_color( agsGS, WIN_COLOR_WHITE );
	move_to( agsGS, x, y+height-1 );
	line_to( agsGS, x, y );
	line_to( agsGS, x+width-1, y );
	line_to( agsGS, x+width-1, y+height-1 );

	return ;
}
/*KIMURA 2000/10/14 タイトルバーにはみだす end*/
/*
//
//  機能     : ウィンドウ描画（OS9000対応）
//  
//  機能説明 : スタイルに合わせてウィンドウの背景を描画する
//
//  返り値   : TRUE ： 成功 ／ FALSE：失敗
//  
//  備考     :
//
*/  
BOOL ChildDrawBorder(HWND	hWnd,
					 AGSWINDOW_SYS	*agsGS,
					 DWORD dwStyle,
					 GFX_POS x,
					 GFX_POS y,
					 GFX_DIMEN width,
					 GFX_DIMEN height)
{
	DRW_CONTEXT_ID drwctx;			/* Drawing context ID */
	int			cx,cy,cth,i;
	rect rect,*r0;
	RECT	rCap,rBox,Inside;
	IPSS_CAPTION Cap;

	TRACE0(("CreateWindow Style=0x%x,ChildDrawBorder(%d,%d)-(%d,%d)\n",
			dwStyle, x, y, width, height));

	// lock-unlockは部品単位で行う 2000.06.27
	GsLockDctx( agsGS, 0, x, y, width, height );

	/* Title bar 描画 */
	if(	dwStyle & WS_SYSMENU ){

		cx = GetSystemMetrics(SM_CXFRAME);			/* 2 dot */
		cy = GetSystemMetrics(SM_CYFRAME);			/* 2 dot */
		cth = GetSystemMetrics(SM_CYMINIMIZED);		/* 30 dot*/
 
		/***************************************************************/
		//    \<-   width           ->
		//    | Title              |X| ^           outlie外 : 白
		//    |                      |             outlie中 : 黒
		//    |      Message         | height      
		//    |                      |
		//    |   |OK|  |CANCEL|     | V
		/***************************************************************/
	  	/* 白枠 outline */
		pen_size(agsGS, 1, 1 );
		set_rect(&rect, x, y, width-1, height-1 );
		draw_rect( agsGS, &rect, WIN_COLOR_WHITE, WIN_BACK_COLOR, WIN_BACK_COLOR, -1, agsREP );
	  	
	  	/* 黒枠 outline */
		set_rect(&rect, x+1, y+1, width-2, height-2 );
		draw_rect( agsGS, &rect, WIN_COLOR_BLACK, WIN_BACK_COLOR, WIN_BACK_COLOR, -1, agsREP );

		/* タイトルが設定されていれば、それを表示する */
		ChildDrawTitle( hWnd, agsGS, x, y, width, height );

		// lock-unlockは部品単位で行う 2000.06.27
		GsUnlockDctx( agsGS );
		return TRUE;
	}
	/* Title bar 無し */
	else {
		pen_size(agsGS, 1, 1 );
		set_rect(&rect, x, y, x+width-1, y+height-1 );
		draw_rect( agsGS, &rect, WIN_COLOR_BLACK, WIN_BACK_COLOR, WIN_BACK_COLOR, 1, agsREP );
/*KIMURA 2000/10/02 外枠を表示する start*/
		pen_color( agsGS, WIN_COLOR_DGREY );
		move_to( agsGS, rect.Xmin, rect.Ymax );
		line_to( agsGS, rect.Xmax, rect.Ymax );
		line_to( agsGS, rect.Xmax, rect.Ymin );
		pen_color( agsGS, WIN_COLOR_WHITE );
		line_to( agsGS, rect.Xmin, rect.Ymin ); 
		line_to( agsGS, rect.Xmin, rect.Ymax ); 
/*KIMURA 2000/10/02 外枠を表示する end*/

		// lock-unlockは部品単位で行う 2000.06.27
		GsUnlockDctx( agsGS );
		return FALSE;
	}
}
/*
//
//  機能     : 親ウィンドウ作成（OS9000対応）
//  
//  機能説明 : 親ウィンドウを作成する
//
//  返り値   : TRUE ： 成功 ／ FALSE：失敗
//  
//  備考     :
//
*/  
// ==========================================================================
/**
* CreateRootWindow(フレームウィンドウ作成処理) \n
*   全てのウィンドウの元となるフレームウィンドウを作成する\n
*   メールボックス、ウィンドウデバイス、オフスクリーンDMAPはここで作成する\n
*   Ver4:オフスクリーンDMAPを16Pixel対応とする
* 
* @param	HWND		*pvPnlHndl		I:ウィンドウハンドル
* @param	WNDCLASSW	wc				I:ウィンドウクラス
* @param	int			x				I:Ｘ座標
* @param	int			y				I:Ｙ座標
* @param	int			nWidth			I:幅
* @param	int			nHeight			I:高さ
* @param	LPVOID		lpParam			I:ウィンドウ作成用データのポインタ
*
* @return	TRUE  : ウィンドウ作成成功\n
*			FALSE : ﾒｰﾙﾎﾞｯｸｽ、ｳｨﾝﾄﾞｳ、ﾒｯｾｰｼﾞ送信用ﾊﾞｯﾌｧ、INPUTﾃﾞﾊﾞｲｽｵｰﾌﾟﾝ\n
*					DMAPの作成などの失敗
*
* @see		CreateWindowExW
* @todo 1. 2008/08/04 [NSV810] NS15 ｱﾅﾛｸﾞﾀｯﾁﾊﾟﾈﾙ対応(ﾏｳｽ移動ﾒｯｾｰｼﾞ追加)
* @todo 2. 2009/01/22 [NSV820]画面切換高速化
*/
// ==========================================================================
static BOOL CreateRootWindow(HWND hWnd,			/*// ウィンドウハンドル			   */
					  WNDCLASSW	wc,			/*// 親ウィンドウクラス定義		   */
					  int x, 				/*// horizontal position of window */
					  int y,				/*// vertical position of window   */
					  int nWidth,			/*// window width 				   */
					  int nHeight, 			/*// window height				   */
					  LPVOID lpParam)		/*// pointer to window-creation data		   */
{
	error_code	ec;							/*// OS-9ｴﾗｰｺｰﾄﾞ*/
	u_int32 	res_index = 0;
	u_int32 	cm_index = 0;
	char gfxname[CDB_MAX_DNAME];	/* Graphics device name */
	char winname[CDB_MAX_DNAME];	/* Windowing device name */
	char inpname[CDB_MAX_DNAME];	/* Input device name */
	int	i;

	WIN_DEV_STATUS		devstat;	/* ROOT WINDOW DEVICE STATUS */
	const GFX_DEV_CAP	*devcap;	/* Device capabilities */
	GFX_DEV_CM			*devcm;		/* Default device coding method */
	WIN_STATUS			winstat;

	// 00.9.26 K.Konomi PostMessageのwParam,lParam用のバッファを確保
	wincmn->setpUserBuf( (USER_DATA*)malloc(MBOX_MAX_CNT*sizeof(USER_DATA)) );
	if(wincmn->getpUserBuf() == NULL) return FALSE;
	wincmn->clearpUserBuf();

	
	using xw::Display;
	using xw::Window;
	using xw::Pixmap;

	// �f�B�X�v���C�擾(X�T�[�o�[�Ɛڑ�)
	Display& display = Display::GetDefault();
//====================================================
// [NSV3 Porting] selecting input mask for root window
//====================================================
#ifdef _LINUX
	display.QueryExtension();
#endif/*_LINUX*/
	// �E�B���h�E�v���V�[�W���ݒ�
	Window win = Display::GetDefault().DefRootWindow();
	// [NSV3 Porting]: Create root Pixmap
	Pixmap pixmap = Display::GetDefault().DefRootPixmap();   
	win.RegistWndProc( wc.lpfnWndProc );
//====================================================
// [NSV3 Porting] selecting input mask for root window
//====================================================
#ifndef _LINUX
	win.SelectInput();
#endif/*_LINUX*/	
//	hWnd->root = win;
	memcpy(&hWnd->root, &win, sizeof(Window));
//	memcpy(&hWnd->now_win, &win, sizeof(Window));
//	hWnd->now_win = hWnd->root;
	memcpy(&hWnd->win, &win, sizeof(Window));
//	hWnd->win = hWnd->root;
	hWnd->nAct = ROOT_WIN_NO;
	wincmn->setroot_hwnd(hWnd);
	CreateColorRGB(hWnd);
//[NSV3 Porting]: implementing pixmap
	memcpy(&hWnd->dmapoff, &pixmap, sizeof(Pixmap));

	return TRUE;
}
/*
//
//  機能     : 子ウィンドウ作成（OS9000対応）
//  
//  機能説明 : 子ウィンドウを作成する
//
//  返り値   : TRUE ： 成功 ／ FALSE：失敗
//  
//  備考     :
//
*/  
/**
 * @todo 1. 2008/08/04 [NSV810] NS15 ｱﾅﾛｸﾞﾀｯﾁﾊﾟﾈﾙ対応(ﾏｳｽ移動ﾒｯｾｰｼﾞ追加)
*/
static BOOL CreateChildWindow(
					   HWND hWnd,			/*// ウィンドウハンドル			   */
					   HWND hWndParent,		/*// 親ウィンドウハンドル		　　*/
					   WNDCLASSW	wc,		/*// 親ウィンドウクラス定義		   */
					   int x, 				/*// horizontal position of window */
					   int y,			    /*// vertical position of window   */
					   int nWidth,			/*// window width 				   */
					   int nHeight, 		/*// window height				   */
					   LPVOID lpParam)		/*// pointer to window-creation data		   */
{
	using xw::Display;
	using xw::Window;
	
	// �f�B�X�v���C�擾(X�T�[�o�[�Ɛڑ�)
	Display& display = Display::GetDefault();
	
	printf("�q�E�B���h�E����\n");
	// �X�N���[���擾
	int nScreen = display.DefScreen();
	
	// �s�N�Z���l�擾
	uint u_nWhite = display.WhitePix( nScreen );
	uint u_nBlack = display.BlackPix( nScreen );
	
	// �q�E�B���h�E����
//	x = 0;
//	y = 0;
//	nWidth = 800;
//	nHeight = 600;
//	nWidth = 400;
//	nHeight = 900;
	Window child = display.CreateSimpleWindow( hWndParent->win, x, y, nWidth, nHeight, 0, u_nBlack, u_nWhite );

	// �E�B���h�E�v���V�[�W���ݒ�
	child.RegistWndProc( wc.lpfnWndProc );

	
	// �E�B���h�E�\��
	child.SelectInput();
	child.MapWindow();
//====================================================
// [NSV3 Porting] selecting input mask for root window
//====================================================
#ifdef _LINUX
	if(display.IsExtensionAvail()){
		child.XISelectInput();
	}
#endif/*_LINUX*/
	hWnd->win = child;
	
	wincmn->getChild_Dataaddr(hWnd->nAct)->child_hwnd = hWnd;

	// 00.9.4 K.Konomi MsgBoxなどを開いた後にoff eventが消える件の対策
	// 00.9.8 K.Konomi 複数Msgbox対策
	if(wincmn->getuiEventChkTbl(0) == TOUCH_ON_EVENT_SET)
	{
		if(hWnd->nAct>=MSG_WIN_NO || hWnd->nAct==POP_MENU_NO || hWnd->nAct==SYS_DLG_NO)
		{

			UINT uiEventChkTbl = wincmn->getuiEventChkTbl(0)|TOUCH_ON_EVENT_POST;
			wincmn->setuiEventChkTbl(0, uiEventChkTbl);
			//wincmn->setuiEventChkTbl(0, wincmn->getuiEventChkTbl(0)|TOUCH_ON_EVENT_POST);
		}
		/* 強制OFF送信が必要な場合にはｼｽﾃﾑ画面同様の対策を行う 2003.02.17 */
// [消さないこと]Ver4ではｺﾏﾝﾄﾞﾎﾞﾀﾝの凹表示をやめたので対策を戻す2003.03.26 */
// この対策だとｺﾏﾝﾄﾞﾎﾞﾀﾝのﾌｫｰｶｽ移動によるON残りを回避できるが、ﾌｫｰｶｽ移動先でｼｽﾃﾑｷｰ
// 表示する場合にEnterｷｰ側にOFFｲﾍﾞﾝﾄが上がらなくなりｼｽﾃﾑｷｰが消えなくなってしまう
//		if( wincmn->getnPostOff() ){
//			wincmn->setuiEventChkTbl(0, wincmn->getuiEventChkTbl(0) | TOUCH_ON_EVENT_POST);
//		}
	}
	return TRUE;
}
/*
//
//  機能     : ウィンドウ作成（OS9000対応）
//  
//  機能説明 : あらかじめ定義されているクラスで作成したクラスに基づいてウィンドウを作成する
//
//  返り値   : HWND ： 成功 ／ NULL：失敗
//  
//  備考     :
//
*/  
/*
* @todo1 2003.11.19 NSV6:ON残り対策 各種ﾀｯﾁﾌﾗｸﾞ初期化
**/
HWND	CreateWindowExW(DWORD dwExStyle,
				     LPCWSTR lpClassName,	/*// pointer to registered class name 		   */
				     LPCWSTR lpWindowName,	/*// pointer to window name 				   */
				     DWORD dwStyle,			/*// window style 							   */
					 int x, 				/*// horizontal position of window 			   */
					 int y,					/*// vertical position of window			   */
					 int nWidth,			/*// window width 							   */
					 int nHeight, 			/*// window height							   */
					 HWND hWndParent,		/*// handle to parent or owner window		   */
					 HMENU hMenu, 			/*// handle to menu, or child-window identifier*/
					 HINSTANCE hInstance, 	/*// handle to application instance			   */
					 LPVOID lpParam)		/*// pointer to window-creation data		   */
{
	error_code	ec;						/*// OS-9ｴﾗｰｺｰﾄﾞ			  */
	PEMU_HANDLE	pHandle;				/*// ﾊﾝﾄﾞﾙﾃﾞｨｽｸﾘﾌﾟﾀ用		  */
//	WIN_STATUS rootstat;			/* rppt Window status */
	xw::Rect rootstat;
	char	szTextM[32+1];
	int		i;
	AGSWINDOW_SYS	*agsGS;
	BOOL bRet;

/*	/// ﾊﾝﾄﾞﾙﾃﾞｨｽｸﾘﾌﾟﾀの作成*/
	WideCharToMultiByte( CP_ACP, 0, lpClassName, -1, &szTextM[0], 32, NULL, NULL );

	TRACE3(("***** CreateWindow ClassName=%s!! *****\n",szTextM));

	pHandle = CreateNamedHandle( (char *)szTextM, WEM_HT_HWND );
	if( pHandle == (PEMU_HANDLE)NULL ) {
		return( (HWND)NULL );
	}
	// ﾊﾝﾄﾞﾙﾃﾞｨｽｸﾘﾌﾟﾀ領域の取得
	pHandle->loc.hWnd = new HWND_HANDLE;
	if( pHandle->loc.hWnd == NULL ) {						// Not enough space
		return( (HWND)NULL );
	}
	memset( pHandle->loc.hWnd, 0x00, sizeof(HWND_HANDLE) );	// zero clear.
/*	/// 親ウィンドウを作成するのか、子ウィンドウを作成するのか判断する*/
   	if( !(lstrcmpiW( wincmn->getroot_wc().lpszClassName, lpClassName )) ){
		if(	dwStyle & WS_SYSMENU ) wincmn->setStyleMsg( wincmn->getStyleMsg() | WS_SYSMENU );
		
	 	bRet = CreateRootWindow(pHandle->loc.hWnd,
	 					 wincmn->getroot_wc(),
					 	 x,y,
					 	 nWidth,nHeight,lpParam);
		if( bRet == FALSE ){
			return( (HWND)NULL );
		}
	 	wincmn->sethObject(pHandle);
		wincmn->setchild_cnt( wincmn->getchild_wc_cnt() );
	} else {
		/// 幅及び高さがデフォルト指定の場合
		/// ���y�э������f�t�H���g�w��̏ꍇ
//		win_get_win_status(&rootstat, wincmn->getroot_hwnd()->root);
		wincmn->getroot_hwnd()->root.GetRect(rootstat);//a__
		if ( nWidth ==  CW_USEDEFAULT )
			nWidth = rootstat.width;
		if ( nHeight == CW_USEDEFAULT )
			nHeight = rootstat.height;
		/// 親画面ハンドル情報をコピーしておく
 		memcpy(pHandle->loc.hWnd, wincmn->getroot_hwnd(), sizeof(HWND_HANDLE));
	    for (i=0;i<wincmn->getchild_wc_cnt();i++) {
			TRACE_W2M3(szTextM, 32,
					   wincmn->getChild_Dataaddr(i)->child_wc.lpszClassName, -1,
					   ("Comp child_wc[%d].classname=%s\n", i, szTextM));
	    	if( !(lstrcmpiW( wincmn->getChild_Dataaddr(i)->child_wc.lpszClassName, lpClassName )) ){
				TRACE_W2M3(szTextM, 32,
						   wincmn->getChild_Dataaddr(i)->child_wc.lpszClassName, -1,
						   ("CreateWindow ClassName Find "
							"child_wc[%d].classname=%s", i, szTextM));
				TRACE_W2M3(szTextM, 32, lpClassName, -1,
						   ("==ClassName =%s ?\n", szTextM));
	    		break;
	    	}
	    }
	    
		if(i>=wincmn->getchild_wc_cnt()) {

			TRACE3(("CreateWindow ClassName Not Find i=%d\n",i));
			delete pHandle->loc.hWnd;
			CloseHandle(pHandle);
			return( (HWND)NULL );
		}
	  
		/// 子画面起動
		pHandle->loc.hWnd->nAct = i;
		CreateChildWindow(pHandle->loc.hWnd,
					     hWndParent,
						  wincmn->getChild_Dataaddr(i)->child_wc,
				 		  x,y,
				 		  nWidth,nHeight,lpParam);
	 	wincmn->getChild_Dataaddr(i)->nstatus = WINDISP_ON;
	 	wincmn->getChild_Dataaddr(i)->hObject = pHandle;
//========================================
//[NSV3 Porting]
//Added for indication of window creation
//========================================
#ifdef _LINUX		
	 	wincmn->setWinCreateStatus(true);
#endif/*_LINUX*/		
/*	/// 背景を描画する */
		/* Create the drawing context and assign it to the new window */
		agsGS = begin_paint( (HWND)pHandle->loc.hWnd, 0, NULL );
		//ChildDrawBorder(pHandle->loc.hWnd, agsGS, dwStyle, x, y, nWidth, nHeight);
		ChildDrawBorder(pHandle->loc.hWnd, agsGS, dwStyle, 0, 0, nWidth, nHeight);
		SetForegroundWindow(pHandle->loc.hWnd); //[NSV3 Porting]
		end_paint(agsGS);

	}

	wincmn->setlParam((LPARAM)lpParam);

#ifdef NB_V1 //デバック用	
	TRACE3(("CreateWindow hWnd=%p, root=%p win=%p!!\n",
			pHandle->loc.hWnd, pHandle->loc.hWnd->root,
			pHandle->loc.hWnd->win));
#else			
	TRACE3(("CreateWindow hWnd=%p, root=%p win=%p, gfx=%p!!\n",
			pHandle->loc.hWnd, pHandle->loc.hWnd->root,
			pHandle->loc.hWnd->win, pHandle->loc.hWnd->gfxdev));
#endif

	PostMessageW( pHandle->loc.hWnd, WM_CREATE, 0, (LPARAM)lpParam );

	/// todo 1. 2003.11.19 NSV6: ON残り対策 各ﾀｯﾁｶｳﾝﾄを初期化しておく
	wincmn->setdrag_win(NULL);
	wincmn->setnDragOn(0);
	wincmn->setnPopTouchCnt(0);
	wincmn->setnCmdTouchCnt(0);
	wincmn->setnMenuTouchCnt(0);
	wincmn->setnMsgTouchCnt(0);
	wincmn->setnSysTouchCnt(0);

	return( (HWND)pHandle->loc.hWnd );
}

