//gservice_dummy.hのダミー関数
#include "runv3commoninclude.h"

//eliminate stupid macros
#ifdef min
#undef min
#endif
#ifdef max
#undef max
#endif
#ifdef DrawText
#undef DrawText
#endif

#include <string>
#include <algorithm>
#include "BZRCOIF.h"
#include "font.h"
using std::min;
using std::max;

static FILE *vect_file = NULL;
static const char* FROM_PATHR1 =	"/fr1";
static const char* RAMD_PATH	 =	"/r0/";
#define	WEM_EXT_FONT		".FNT"
#define MAX_POINTS_STACK_CAN_BE_USED  (9)
#define segments 64
#define POLY_INC 25
#include "CodeUtility.h"
#include "profs.h"
#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <X11/Xresource.h>
#ifdef DMALLOC
#include "dmalloc.h"
#endif
// [NSV3 Porting]: checking for 7seg font
#define IS_7SEGFONT( font )	( ext_txt_get_unifont_type( font ) == EXT_TXT_GUT_7SEG )
long long current_timestamp()
{
    struct timeval te;
    gettimeofday(&te, 0); // get current time
    long long milliseconds = te.tv_sec*1000LL + te.tv_usec/1000; // calculate milliseconds
    // printf("milliseconds: %lld\n", milliseconds);
    return milliseconds;
}
#if defined(_DEBUG) && 0
#define DEBUG_ONLY(a) a
#else
#define DEBUG_ONLY(a)
#endif

/* XXX */
#define _IFE_WIN_VER
#ifdef	_IFE_WIN_VER	//----- ***  by K. Hara (Feb.05.'98) -----
       disp_item *vect_list; /* temp MSL for showing vector object */
#else //_IFE_WIN_VER
static disp_item *vect_list; /* temp MSL for showing vector object */
#endif	_IFE_WIN_VER	//----- ***  by K. Hara (Feb.05.'98) -----

short nTestFlg = 0;
//#define _WINGENSK

#ifndef _LINUX
#ifdef _WINGENSK
#define Thread	__declspec( thread )

#ifdef _WIN32_WCE
// Not created yet
//rect group_offset;
// KIMURA 98/07/08 group_offset double definition start
//Thread rect group_offset;
#define group_offset agsSys->group_offset
// KIMURA 98/07/08 group_offset double definition end
#else
Thread rect group_offset;
#endif

#endif	/* _WINGENSK */
#else  /*!_LINUX*/
rect group_offset;
#endif /*!_LINUX*/

#ifdef	_IFE_WIN_VER	//----- ***  by K. Hara (Feb.05.'98) -----
static rect	orig_rect;
#endif	_IFE_WIN_VER	//----- ***  by K. Hara (Feb.05.'98) -----
//====================================================
// [NSV3 Porting] <Width of border line>
//====================================================
#ifdef _LINUX
int w_line;
#endif//_LINUX
//***************** [NSV3 Porting] LINE ATTRIBUTES For Dash list and list length *****************//
/*Maintain the order of the line patterns*/

/* DashList Length */
static int dash_list_length[] = {
	SOLID_LIST_LENGTH,
	BROKEN_LIST_LENGTH,
	DOTTED_LIST_LENGTH,
	SINGLE_DOT_DASHED_LIST_LENGTH,
	DOUBLE_DOT__DASHED_LIST_LENGTH,
};

//Dash_List
//==========================================================================================================================
//[NSV3 Porting] : As per testing for 600pixel width line
//there are 25 broken, single_dot_dashed and double_dot_dashed pattern groups so total length for each pattern in line is 24
//according to that dash length is adjusted
//for dotted pattern each dotted pattern consists of 3pixels.
//===========================================================================================================================
static unsigned char solid[] = {1};
static unsigned char broken[] = { 24,8 };//{ 20,8 };
static unsigned char dotted[] = {2,2 };//{2,2 };
static unsigned char single_dot_dashed[] = /*{ 10, 5, 4, 5 };*/{ 10, 9, 4, 9 };
static unsigned char double_dot_dashed[] = /*{9,3,3,3,3,3}*/{12,4,4,4,4,4};

/*Corresponding values for 'n' for different lines : n=0 SOLID, n=1 BROKEN, n=2 DOTTED, n=3 1DOT-CHAIN, n=4 2DOT-CHAIN  */
static unsigned  char const* const dash_list[] = { solid, broken, dotted, single_dot_dashed, double_dot_dashed, };

//
//*****************END of [NSV3 Porting] LINE ATTRIBUTES
//NSV3 Porting: Used for Background color for 7Seg draw
unsigned long Trans_Color;
bool Trans_Flag;

extern COMMON_DATA *wincmn;

static void offset_rpoly (rpoly *ph,short dx,short dy);
void map_items(AGSWINDOW_SYS *agsSys, disp_item *item, rect sR, rect dR, int nDepth);
static WORD jistojms(WORD c);
unsigned long GetForeground(void* agswin);

/* XXX */
#ifdef	_IFE_WIN_VER	//----- ***  by K. Hara (Feb.05.'98) -----
static disp_item *read_sub_vect(AGSWINDOW_SYS *agsGS, disp_item **ppItem, short version);

static int read_vect(AGSWINDOW_SYS *agsGS, FILE *fp,disp_item **nxt,short version);

#else //_IFE_WIN_VER
static disp_item *read_sub_vect(disp_item **ppItem);
static disp_item *read_sub_vect(AGSWINDOW_SYS *agsGS, disp_item **ppItem);
static int read_vect(AGSWINDOW_SYS *agsGS,FILE *fp,disp_item **nxt);
#endif	_IFE_WIN_VER	//----- ***  by K. Hara (Feb.05.'98) -----

static int GetFontID( TCHAR* szFontName )
{
	char	szFontNameOrg[256] = {0};
#ifdef _UNICODE
	WideCharToMultiByte( CP_ACP, WC_COMPOSITECHECK, (WCHAR*)szFontName, -1, szFontNameOrg, 256, NULL, NULL );
#else
	strcpy( szFontNameOrg, szFontName );
#endif

	int i = 0;
// Return ID according to font
	for( i = 0; i < sizeof( font_index ) / sizeof( FONT_INDEX ); i++ ){
		if( strcmp( szFontNameOrg, font_index[i].szFontName ) == 0 ){
			return font_index[i].cIndex;
		}
	}
	return NS_FONT_STANDARD;
}


short draw_caption_unicode(AGSWINDOW_SYS *agsGS, rect *r, TEXTATTRIBUTE *ta, LPTSTR szTextW)
{
	PEMU_HANDLE	pFont;
	char		szName[NAME_MAX+1];
	int			nID = 0;				// フォント対応したID

	if(agsGS == NULL)
		return 0;
	if( r == NULL )
		return 0;
	if( ta == NULL )
		return 0;
	if( szTextW == NULL )
		return 0;

	// ﾌｫﾝﾄﾌｪｲｽ名を確認
	// ̫��̪�������m�F
	if( ta->szFontName[0] == '\0' ) {
		return( 0 );
	}

	// ﾊﾝﾄﾞﾙ名に拡張子を付加
	WideCharToMultiByte( CP_ACP, 0, ta->szFontName, -1, &szName[0], LF_FACESIZE, NULL, NULL );
	szName[LF_FACESIZE] = '\0';
	strncat( &szName[0], WEM_EXT_FONT            , NAME_MAX    );	// add extention

	// ﾊﾝﾄﾞﾙﾃﾞｨｽｸﾘﾌﾟﾀの作成
	pFont = (PEMU_HANDLE)CreateNamedHandle( &szName[0], WEM_HT_FONT );
	if( pFont == NULL ) {
		return( 0 );
	}

	// ﾌｫﾝﾄｵﾌﾞｼﾞｪｸﾄの作成
	/*  0:８×８\n    1:低品位\n    2:高品位*/
	// todo 1.	2007.04.04 フォントハンドルの取得方法変更
	//nsize=em_get_ucm_font_mode(ta->szFontName);
	nID = GetFontID( ta->szFontName );
	pFont->loc.font = create_unicode_font( nID );
	

	// 2000/11/05 メモリが足らなくなったときに落ちる
	if( pFont->loc.font == NULL ){
		CloseHandle( (HANDLE)pFont );
		return( 0 );
	}

	// Ver4 関数パラメータ変更
	if ( !draw_caption_unicode_font( agsGS, r, ta, pFont->loc.font, szTextW ) ){
		CloseHandle( (HANDLE)pFont );
		return( 0 );
	}

	CloseHandle( (HANDLE)pFont );
	return (1);
}


//	機能		：ポイントの矩形内有無確認
//	機能説明	：ポイントが矩形に含まれるか検査
//	返り値		：１ : 含まれる
//				  ０ : 含まれない

short point_in_rect(point *p, rect *r)
{
	ASSERT((p != NULL) && (r != NULL));

	return( p->X >= r->Xmin && p->X <= r->Xmax
		&& p->Y >= r->Ymin && p->Y <= r->Ymax);
}
	
void set_rect(struct _rect *r, short x0, short y0, short x1, short y1)
{
	ASSERT(r != NULL);

	r->Xmin = min(x0,x1);
	r->Ymin = min(y0,y1);
	r->Xmax = max(x0,x1);
	r->Ymax = max(y0,y1);
	return;
}

void clip_rect(AGSWINDOW_SYS *agsGS,rect *prClip)
{
	xw::Rect rectClip, rectWin;
	short w,h;
	
	assert(agsGS != NULL);

	agsGS->agsUser.cliprect = (prClip != NULL) ? (*prClip) :
		(agsGS->agsUser.virtmode ? agsGS->agsUser.virtrect : agsGS->agsUser.localrect);

//	rectClip.SetLeft	( agsGS->agsUser.cliprect.Xmin );
//	rectClip.SetRight	( agsGS->agsUser.cliprect.Xmax + 1 );
//	rectClip.SetTop	( agsGS->agsUser.cliprect.Ymin );
//	rectClip.SetBottom	( agsGS->agsUser.cliprect.Ymax + 1 );

	rectClip.x   = agsGS->agsUser.cliprect.Xmin;
	rectClip.width  = (agsGS->agsUser.cliprect.Xmax - agsGS->agsUser.cliprect.Xmin)+ 1;  //[NSV3 Porting]
	rectClip.y    = agsGS->agsUser.cliprect.Ymin;
	rectClip.height = (agsGS->agsUser.cliprect.Ymax - agsGS->agsUser.cliprect.Ymin) + 1; //[NSV3 Porting]
	
	//rectClip.CopyTo( agsGS->agsUser.rectClip );
	
/* クリップサイズをウィンドウサイズ内とする 2001.06.13 T.Shimizu */
#if 1
	w = rectClip.width;   //[NSV3 Porting]
	h = rectClip.height; //[NSV3 Porting]
	agsGS->win.GetRect( rectWin );
	if ( (long)(rectClip.width) > (long)rectWin.width  ) w = rectWin.width  - rectClip.x;//[NSV3 Porting]
	if ( (long)(rectClip.height) > (long)rectWin.height ) h = rectWin.height - rectClip.y;//[NSV3 Porting]
	if ( w < 0 ) w = 0;
	if ( h < 0 ) h = 0;
	rectClip.width = w;
	rectClip.height = h;
//	agsGS->win.GetRect( rectWin );
//	rectClip = rectClip.Intersect( rectWin );
//===========================================================================
// [NSV3 Porting]: copying modified clip rect resolved planio issues 130, 112
//===========================================================================
	agsGS->agsUser.rectClip.left = rectClip.x;
	agsGS->agsUser.rectClip.top = rectClip.y;
	agsGS->agsUser.rectClip.right = rectClip.x + rectClip.width;
	agsGS->agsUser.rectClip.bottom = rectClip.y + rectClip.height;

	agsGS->drwctxoff.SetClipRectangle( rectClip );  
	xw::Rect r;
	r.x = rectClip.x;
	r.y = rectClip.y;
	r.width = rectClip.width;
	r.height = rectClip.height;
	agsGS->drwctxoff.SetClipRect(r);
//============================================================
//[NSV3 Porting] : resolved issue 9844,10422,10318,10639,10670
//============================================================
#ifndef _LINUX
	if(!(agsGS->do_offscreen && agsGS->nOffScr))
	{
#endif	
		agsGS->_drwctx.SetClipRectangle(rectClip);
#ifndef _LINUX
	}
#endif	
		agsGS->_drwctx.SetClipRectangle(rectClip);
		agsGS->_drwctx.SetClipRect(r);
#else
	w = rectClip.right -rectClip.left;
	h = rectClip.bottom-rectClip.top;
	if ( (long)(rectClip.left + w) > (long)agsGS->winstat.width  )
		w = agsGS->winstat.width  - rectClip.left;
	if ( (long)(rectClip.top  + h) > (long)agsGS->winstat.height )
		h = agsGS->winstat.height - rectClip.top;
	if ( w < 0 ) w = 0;
	if ( h < 0 ) h = 0;
	win_set_drw_area( agsGS->win, rectClip.left, rectClip.top, w, h );
	if( w!=0 && h!=0 ){
		drw_set_context_draw( agsGS->drwctxoff, rectClip.left, rectClip.top, w, h );
	}
#endif

/*	クリッピングの仮想座標デバッグ [Plus '97.07.11]	start */
	if ( agsGS->agsUser.virtmode )
		vir2phy_rect(agsGS, &agsGS->agsUser.cliprect);
/*	クリッピングの仮想座標デバッグ [Plus '97.07.11]	end */
}

void clip_rect2(AGSWINDOW_SYS *agsGS, RECT *prectClip)
{
	ASSERT(agsGS != NULL);
	xw::Rect rect;
	rect.x = prectClip->left;
	rect.y = prectClip->top;
	rect.width = prectClip->right - prectClip->left;
	rect.height = prectClip->bottom - prectClip->top;

	//agsGS->_drwctx.SetClipRectangle( rect );
	agsGS->drwctxoff.SetClipRectangle( rect );
}

void draw_rect2(AGSWINDOW_SYS *agsGS, rect *sRect,short lnecol,short fcol,short bcol,short pat_num,short mode)
{
	GFX_POS		Pos_x;
	GFX_POS		Pos_y;
	GFX_DIMEN	Dim_x;
	GFX_DIMEN	Dim_y;
	
	//	現在の状態を保存する
	PushPopEl(agsGS, 0);
	
	//	描画モードのセット
	drawing_mode(agsGS, mode);
	
	// (左上位置算出)
	/*KIMURA 2000/10/19 データロググラフを表示すると止まる start*/
	/* min max が逆転している場合があるので調整 */
	if( sRect->Xmin > sRect->Xmax ){
		Pos_x = sRect->Xmax;
		Dim_x = ( sRect->Xmin - sRect->Xmax + 1 );
	}else{
		Pos_x = sRect->Xmin;
		Dim_x = ( sRect->Xmax - sRect->Xmin + 1 );
	}
	if( sRect->Ymin > sRect->Ymax ){
		Pos_y = sRect->Ymax;
		Dim_y = ( sRect->Ymin - sRect->Ymax + 1 );
	}else{
		Pos_y = sRect->Ymin;
		Dim_y = ( sRect->Ymax - sRect->Ymin + 1 );
	}
	/*KIMURA 2000/10/19 データロググラフを表示すると止まる end*/
	
	//	パターンのセット
	//	まず枠を描かず塗り潰し
	if ( pat_num < 0 )
	{
		//	塗り潰さないモード
		agsGS->agsUser.pattern_mode = 1;
		HatchPatternSet(agsGS, fcol, bcol, -1);
	}
	else
	{
		//	塗り潰すモード
		HatchPatternSet(agsGS, fcol, bcol, pat_num);
		//[NSV3 Porting] color incorrect patterned line
//		agsGS->drwctx().SetForeground( agsGS->pix[fcol] );	//drw_set_context_fm( agsGS->drwctx, DRW_FM_SOLID );の置き換え
//		agsGS->drwctx().SetBackground( agsGS->pix[bcol] );	//drw_set_context_fm( agsGS->drwctx, DRW_FM_SOLID );の置き換え
		agsGS->drwctx().FillRect( Pos_x, Pos_y, Dim_x, Dim_y );
		
		agsGS->agsUser.pattern_mode = 1;
		HatchPatternSet(agsGS, fcol, bcol, -1);
	}
	
	//矩形を描画(必ず周りを描く)
	//	色のセット
	PenColorSet(agsGS, ColorChange(agsGS, lnecol));
	agsGS->drwctx().DrawRect( Pos_x, Pos_y, Dim_x, Dim_y );	//drw_set_context_fm( agsGS->drwctx, DRW_FM_OUTLINE );の置き換え
	
	//	現在ペン位置を取得
	GenifaGetCurentPosition(agsGS);
	
	//	色・パターン・描画モード等を元に戻す
	PushPopEl(agsGS, 1);
	
	return;
}

void	draw_rect(AGSWINDOW_SYS *agsGS, struct _rect *r,short lnecol,short fcol,short bcol,short pat_num,short mode)
{
	GFX_POS		Pos_x;
	GFX_POS		Pos_y;
	GFX_DIMEN	Dim_x;
	GFX_DIMEN	Dim_y;

	/* XXX */
	// todo 1. 
	rect sRect = *r;
	xw::Rect WindowSize;
	
	ASSERT(agsGS != NULL);
	ASSERT(r != NULL)
//====================================================
// [NSV3 Porting] <reason for porting>
//====================================================
#ifdef _LINUX
	agsGS->drwctx().GetLineWidth(&w_line);
#endif/*_LINUX*/
	agsGS->win.GetRect( WindowSize );
	
	/* サイズ調整 */
	if( WindowSize.width < sRect.Xmin &&
		 WindowSize.width < sRect.Xmax ||
		 WindowSize.height < sRect.Ymin &&
		 WindowSize.height < sRect.Ymax ){
		return;
	}
	if( WindowSize.width < sRect.Xmax ){
		sRect.Xmax = WindowSize.width+1;
	}
	if( WindowSize.height < sRect.Ymax ){
		sRect.Ymax = WindowSize.height+1;
	}

	// 画面範囲外の領域を描画するとMAUIが落ちる件の対策 2001.05.10 36行目から47行目

	if ( lnecol >= 0 )
	{
		if ( agsGS->agsUser.pendash != 0 )
		{
			draw_rect2(agsGS, &sRect, lnecol, fcol, bcol, pat_num, mode);
			return;
		}
	}

	//	現在の状態を保存する
	PushPopEl(agsGS, 0);
	
	//	描画モードのセット
	drawing_mode(agsGS, mode);
	
	/* min max が逆転している場合があるので調整 */
	if( sRect.Xmin > sRect.Xmax ){
		Pos_x = sRect.Xmax;
		Dim_x = ( sRect.Xmin - sRect.Xmax); //[NSV3 Porting]::Corrected Rect size
	}else{
		Pos_x = sRect.Xmin;
		Dim_x = ( sRect.Xmax - sRect.Xmin); //[NSV3 Porting]::Corrected Rect size
	}
	if( sRect.Ymin > sRect.Ymax ){
		Pos_y = sRect.Ymax;
		Dim_y = ( sRect.Ymin - sRect.Ymax); //[NSV3 Porting]::Corrected Rect size
	}else{
		Pos_y = sRect.Ymin;
		Dim_y = ( sRect.Ymax - sRect.Ymin); //[NSV3 Porting]::Corrected Rect size
	}
	
	if ( lnecol < 0 ){
		//	枠を描かない
		agsGS->agsUser.dash_mode = 1;
	}
	
	//	パターンのセット、矩形（内部）描画
	if( pat_num < 0 ){
		//	塗り潰さないモード
		agsGS->agsUser.pattern_mode = 1;
		HatchPatternSet(agsGS, fcol, bcol, -1);
	}else{	
		HatchPatternSet(agsGS, fcol, bcol, pat_num);
		
		/* [NSV3 Porting]: Colour incorrect
	//	agsGS->drwctx().SetForeground( agsGS->pix[fcol] );	//drw_set_context_fm( agsGS->drwctx, DRW_FM_SOLID );の置き換え
	//	agsGS->drwctx().SetBackground( agsGS->pix[bcol] );	//drw_set_context_fm( agsGS->drwctx, DRW_FM_SOLID );の置き換え
		*/
//===========================================================================
// [NSV3 Porting] <common changes regarding border issues>
//===========================================================================
		#ifdef _LINUX
				agsGS->drwctx().FillRect( Pos_x, Pos_y, Dim_x+1, Dim_y+1 );
		#else
				agsGS->drwctx().FillRect( Pos_x, Pos_y, Dim_x, Dim_y );
		#endif/*_LINUX*/
	}
	
	//矩形（枠）描画
	if( lnecol >= 0 ){
		PenColorSet(agsGS, ColorChange(agsGS, lnecol));
//===========================================================================
// [NSV3 Porting] <Changes regarding Border line width for rectangle object>
//===========================================================================
#ifdef _LINUX
		if(w_line>1)
		{
			agsGS->drwctx().DrawRect( Pos_x+w_line/2, Pos_y+w_line/2, Dim_x-(w_line-1), Dim_y-(w_line-1) );	//drw_set_context_fm( agsGS->drwctx, DRW_FM_OUTLINE );の置き換え
		}
		else
#endif/*_LINUX*/
			agsGS->drwctx().DrawRect( Pos_x, Pos_y, Dim_x, Dim_y );
	}

	//	現在ペン位置を取得
	GenifaGetCurentPosition(agsGS);
	
	//	色・パターン・描画モード等を元に戻す
	PushPopEl(agsGS, 1);
	
	return ;
}

short push_graphics(AGSWINDOW_SYS *agsGS)
{
	agswindowLIST *p;

	ASSERT(agsGS != NULL);

	p = (agswindowLIST *)malloc(sizeof(agswindowLIST));
	if ( p == NULL ){
		ags_error(agsGS, NO_MEM);
		return(FALSE);
	}
	
	p->agsX = agsGS->agsUser;
	p->agsLast = agsGS->pagsList;
	agsGS->pagsList = p;
	return(TRUE);
}

//このまま空の実装で対応
short GsLockDctx(AGSWINDOW_SYS *agsGS, short nOffScr, short x, short y, short w, short h)
{
	xw::Rect rectClip;
	error_code ec;
	u_int32	   	count;
	WIN_STATUS		winstat;
	WIN_DEV_STATUS	devstat;		/* ROOT WINDOW DEVICE STATUS */
	GFX_CM			devcm;			/* ROOT WINDOW CODING METHOD */

	ASSERT(agsGS != NULL);

/* Region lock (count up if already locked) */
	if ( agsGS->nRgn <= 0 ){
/* KIMURA 2000/10/06 Restore lock unlock */
		agsGS->nRgn = 1;
	} else {
		agsGS->nRgn += 1;
return (0); // 00.10.18 K. Konomi At the time of superposition processing: already locked so OK
	}

/* KIMURA 2001/12/29 Screen change for the first time eliminate off screen start */
if (agsGS-> do_offscreen == 0) {/* 0: do not perform offscreen processing 1: offscreen */
		return( 0 );
	}
/* KIMURA 2001/12/29 Switch screen switching for the first time eliminate offscreen end */
	if ( nOffScr == 0 ) return( 0 );

	agsGS->nOffScr = 1;
	agsGS->x = x;
	agsGS->y = y;
	agsGS->w = w;
	agsGS->h = h;

	rectClip.SetLeft(x);
	rectClip.SetTop(y);
	rectClip.SetBottom(h + y);
	rectClip.SetRight(w + x);
//============================================================
//[NSV3 Porting] : resolved issue 9844,10422,10318,10639,10670
//=============================================================
#ifndef _LINUX
	agsGS->_drwctx.SetClipRectangle(rectClip);	 // [NSV3 Porting]: to avoid consecutive line issue redmine 10270
#endif

	get_clip_rect( agsGS, &agsGS->clip_r );
	return 0;
}

//このまま空の実装で対応
short GsUnlockDctx(AGSWINDOW_SYS *agsGS)
{
	ASSERT(agsGS != NULL);
/* If two or more locks are done, decrease the counter and return if * 2 or more */
	if ( agsGS->nRgn > 1 ){
		agsGS->nRgn -= 1;
		return( 0 );
	}

if (agsGS-> nRgn <1) {// 00.10.30 K. Konomi no need to transfer
		agsGS->nRgn = 0;
		agsGS->nOffScr = 0;
		return( 0 );
	}
/* OFF If there is no screen indication, release region lock and return */
	if ( agsGS->nOffScr == 0 ){
/* KIMURA 2000/10/06 Restore lock unlock */
		agsGS->nRgn = 0;
		return( 0 );
	}
	agsGS->nRgn    = 0;
	agsGS->nOffScr = 0;
	XCopyArea(agsGS->_drwctx.getDrawable().GetDisplay(),
			agsGS->drwctxoff.getDrawable().get(),//agsGS->dmapoff.get(),
			agsGS->_drwctx.getDrawable().get(),//agsGS->drwctxoff.getDrawable().get(),
			agsGS->_drwctx.get(),
			agsGS->x,agsGS->y,
			agsGS->w,agsGS->h,
			agsGS->x,agsGS->y);
	return( 0 );
}

//このまま空の実装で対応
short GetBitMapFileVir2_unicode(AGSWINDOW_SYS *agsGS, LPTSTR fname, rect *r)
{
	return 0;
}

void draw_oval2(AGSWINDOW_SYS *agsGS, struct _rect *sRect,short lnecol,short fcol,short bcol,short pat_num,short mode)
{
	GFX_POS		Pos_x;
	GFX_POS		Pos_y;
	GFX_DIMEN	Dim_x;
	GFX_DIMEN	Dim_y;

	ASSERT(agsGS != NULL);
	ASSERT(sRect != NULL);

/*KIMURA 2000/10/19 min max 逆転対策 start*/
	if( sRect->Xmin > sRect->Xmax ){
		Pos_x = sRect->Xmax;
		Dim_x = ( sRect->Xmin - sRect->Xmax );
	}else{
		Pos_x = sRect->Xmin;
		Dim_x = ( sRect->Xmax - sRect->Xmin );
	}
	if( sRect->Ymin > sRect->Ymax ){
		Pos_y = sRect->Ymax;
		Dim_y = ( sRect->Ymin - sRect->Ymax );
	}else{
		Pos_y = sRect->Ymin;
		Dim_y = ( sRect->Ymax - sRect->Ymin );
	}
/*KIMURA 2000/10/19 min max 逆転対策 end*/
	if( (Dim_x==0) || (Dim_y==0) ){
		return;
	}

	//	現在の状態を保存する
	PushPopEl(agsGS, 0);
	
	//	描画モードのセット
	drawing_mode(agsGS, mode);

	//	パターンのセット
	if ( pat_num < 0 )
	{
		//	塗り潰さないモード
		agsGS->agsUser.pattern_mode = 1;
		HatchPatternSet(agsGS, fcol, bcol, -1);
	}
	else
	{
		//	塗り潰すモード
		HatchPatternSet(agsGS, fcol, bcol, pat_num);

		// 円（内部）描画
		//[NSV3 Porting] color incorrect pattern line
//		agsGS->drwctx().SetForeground( agsGS->pix[fcol] );	//drw_set_context_fm( agsGS->drwctx, DRW_FM_SOLID );の置き換え
//		agsGS->drwctx().SetBackground( agsGS->pix[bcol] );	//drw_set_context_fm( agsGS->drwctx, DRW_FM_SOLID );の置き換え
		agsGS->drwctx().FillArc( Pos_x, Pos_y, Dim_x, Dim_y, 0, 360*64 );

		agsGS->agsUser.pattern_mode = 1;
		HatchPatternSet(agsGS, fcol, bcol, -1);
	}
	
	//	色のセット
	PenColorSet(agsGS, ColorChange(agsGS, lnecol));
	
	// 円（枠）描画
	
	//以下のXlib関数はdrw_set_context_fm( agsGS->drwctx, DRW_FM_OUTLINE );の機能も含んでいる
	agsGS->drwctx().DrawArc( Pos_x, Pos_y, Dim_x, Dim_y, 0, 360*64 );
	
	//	現在ペン位置を取得
	GenifaGetCurentPosition(agsGS);
	
	//	色・パターン・描画モード等を元に戻す
	PushPopEl(agsGS, 1);
	
	return;
}

void	draw_oval(AGSWINDOW_SYS *agsGS, struct _rect *r,short lnecol,short fcol, short bcol,short pat_num,short mode)
{
	GFX_POS		Pos_x;
	GFX_POS		Pos_y;
	GFX_DIMEN	Dim_x;
	GFX_DIMEN	Dim_y;

	ASSERT(agsGS != NULL);
	ASSERT(sRect != NULL);
//====================================================
// [NSV3 Porting] <Function call to get line width>
//====================================================
#ifdef _LINUX
	agsGS->drwctx().GetLineWidth(&w_line);
#endif/*_LINUX*/
	rect *sRect = r;

	if ( lnecol >= 0 )
	{
		if ( agsGS->agsUser.pendash != 0 )
		{
			draw_oval2(agsGS, sRect, lnecol, fcol, bcol, pat_num, mode);
			return;
		}
	}

/*KIMURA 2000/10/19 min max 逆転対策 start*/
	if( sRect->Xmin > sRect->Xmax ){
		Pos_x = sRect->Xmax;
		Dim_x = ( sRect->Xmin - sRect->Xmax );
	}else{
		Pos_x = sRect->Xmin;
		Dim_x = ( sRect->Xmax - sRect->Xmin );
	}
	if( sRect->Ymin > sRect->Ymax ){
		Pos_y = sRect->Ymax;
		Dim_y = ( sRect->Ymin - sRect->Ymax );
	}else{
		Pos_y = sRect->Ymin;
		Dim_y = ( sRect->Ymax - sRect->Ymin );
	}
/*KIMURA 2000/10/19 min max 逆転対策 end*/
	if( (Dim_x==0) || (Dim_y==0) ){
		return;
	}

	//	現在の状態を保存する
	PushPopEl(agsGS, 0);
	
	//	描画モードのセット
	drawing_mode(agsGS, mode);
	
	//	色のセット
	if( lnecol < 0 ){
		//	枠を描かない
		agsGS->agsUser.dash_mode = 1;
	}
	else{
		PenColorSet(agsGS, ColorChange(agsGS, lnecol));
	}
	
	//	パターンのセット、円（内部）描画
	if( pat_num < 0 ){
		//	塗り潰さないモード
		agsGS->agsUser.pattern_mode = 1;
		HatchPatternSet(agsGS, fcol, bcol, -1);
	}else{
		HatchPatternSet(agsGS, fcol, bcol, pat_num);

		//	円を描画
		/* [NSV3 Porting]: Colour incorrect
		agsGS->drwctx().SetForeground( agsGS->pix[fcol] );	//drw_set_context_fm( agsGS->drwctx, DRW_FM_SOLID );の置き換え
		agsGS->drwctx().SetBackground( agsGS->pix[bcol] );	//drw_set_context_fm( agsGS->drwctx, DRW_FM_SOLID );の置き換え
		*/
	
		agsGS->drwctx().FillArc( Pos_x, Pos_y, Dim_x, Dim_y, 0, 360*64 );
	}
	
	//	円（枠）を描画
	if ( agsGS->agsUser.dash_mode != 1){
		PenColorSet(agsGS, ColorChange(agsGS, lnecol));
		
		//以下のXlib関数はdrw_set_context_fm( agsGS->drwctx, DRW_FM_OUTLINE );の機能も含んでいる
//===========================================================================
// [NSV3 Porting] <Changes regarding Border line width for Oval object>
//===========================================================================
#ifdef _LINUX
		if(w_line>1)
			agsGS->drwctx().DrawArc( Pos_x+w_line/2, Pos_y+w_line/2, Dim_x-(w_line), Dim_y-(w_line), 0, 360*64 );
		else
#endif/*_LINUX*/
			agsGS->drwctx().DrawArc( Pos_x, Pos_y, Dim_x, Dim_y, 0, 360*64 );
	}
	
	//	現在ペン位置を取得
	GenifaGetCurentPosition(agsGS);
	
	//	色・パターン・描画モード等を元に戻す
	PushPopEl(agsGS, 1);
	
	return;
}

//	機能		：線のパターン設定
//	機能説明	：
void pen_dash(AGSWINDOW_SYS *agsGS, short n)
{
	/* Windowsモード用のペン指定 */
	pen_dash_win(agsGS, n);
	return;
}


void	pen_size(AGSWINDOW_SYS *agsGS, short x, short y)
{
	/* パラメータチェック */
	if( agsGS == NULL ){ return; }
	if( x < 1 ){ x = 1; }
	if( x > 8 ){ x = 8; }

	/* Y方向の太さ設定は無視する */
	agsGS->agsUser.pensize.X = x;
	agsGS->agsUser.pensize.Y = x;
//	drw_set_context_bold( agsGS->drwctx, (u_int8)x );
	agsGS->drwctx().SetLineWidth( x ); //[NSV3 Porting] Line_width
	
	return;
}

//	描画開始位置設定
void	move_to(AGSWINDOW_SYS *agsGS,short nX,short nY)
{
	ASSERT(agsGS != NULL);

	agsGS->agsUser.penloc.X = nX;
	agsGS->agsUser.penloc.Y = nY;
	
	return ;
}

void	line_to(AGSWINDOW_SYS *agsGS,short nX,short nY)
{
	GFX_POINT		points[2];

	ASSERT(agsGS != NULL);

	points[0].x = agsGS->agsUser.penloc.X;
	points[0].y = agsGS->agsUser.penloc.Y;
	points[1].x = nX;
	points[1].y = nY;
	
//	drw_line( agsGS->drwctx, points[0].x, points[0].y, points[1].x, points[1].y );
	agsGS->drwctx().DrawLine( points[0].x, points[0].y, points[1].x, points[1].y );

	agsGS->agsUser.penloc.X = nX;
	agsGS->agsUser.penloc.Y = nY;

	return ;
}

void	pen_color(AGSWINDOW_SYS *agsGS, short color)
{
	/* 範囲外の色 */
	/* ２５６色対応 '98.01.19 清水 15->255 */
	/* OS-9でMAUIのWindows使用時は253色（２色未使用でもﾏｳｽで予約） */
	/* [SAKAUE_2000_09_10 253→255変更] */

	if( color > 255 || color < 0 ){
		color = 15; 	/* 範囲外の色は全て白に統一 */
	}

#if 0
	/*	トラップ [Plus '97.08.26]	start */
	if ( agsGS->ulGetDCCount == 0 )
	{
		ags_error(agsGS, NO_BEGINPAINT);
		return;
	}
	/*	トラップ [Plus '97.08.26]	end */
#endif

	agsGS->agsUser.fcol = color;

//	drw_set_context_pix( agsGS->drwctx, agsGS->pix[color] );
	agsGS->drwctx().SetForeground( agsGS->pix[color] );

	return;
}


void pen_join(AGSWINDOW_SYS *agsGS, short mode)
{
	ASSERT(agsGS != NULL);

	agsGS->agsUser.penjoin = mode;
}

//	機能		：線のパターン設定
//	機能説明	：Ｗｉｎｄｏｗｓタイプの線パターン設定
void pen_dash_win(AGSWINDOW_SYS *agsGS, short n)
{
		short	size = agsGS->agsUser.pensize.X;

	/* Change to solid line when receiving invalid specification in Windows 1998/03 / 4 */
	    if ( n > 9 ) n = 0;

	/* Line number setting */
		agsGS->agsUser.pendash = n;
		if ( n == 0 ){
			//drw_set_context_ls( agsGS->drwctx, DRW_LS_SOLID );

			agsGS->drwctx().SetLineStyle(LineSolid);//[NSV3 Porting] for Line Style only
//			agsGS->drwctx().SetLineAttributes(line_width,LineSolid, 0, 0);// for Line Attributes
//			 *USE Get function to get the values from XGCValues
		}
		else
		{
			//drw_set_context_ls( agsGS->drwctx, DRW_LS_DASHED );
			agsGS->drwctx().SetLineStyle(LineOnOffDash);//[NSV3 Porting] Line Style only //Please check for LineDoubleDash
//			agsGS->drwctx().SetLineAttributes(line_width, LineOnOffDash, 0, 0); // [NSV3 Porting]: Line Attributes (width, line, cap and join style) Please check for LineDoubleDash
			agsGS->drwctx().SetDashes(0, dash_list[n], dash_list_length[n]);//[NSV3 Porting] dash pattern Sets the dash pattern based on
		}
		return;
}

//	機能		：ポリゴンの平行移動
//	機能説明	：ポリゴンを指定量縦横に移動する
void 	offset_poly(poly *pl, int dx, int dy)
{
	point *p;

	ASSERT(pl != NULL);

	for ( p = pl->pts ; p < pl->pts + pl->num_pts ; p++ )
	{
		p->X += dx;
		p->Y += dy;
	}
	offset_rect(&pl->bounds, dx, dy);
}

void 	draw_polyline(AGSWINDOW_SYS *agsGS, struct _poly *pl, short lnecol, short mode)
{
	short	nPoints;
	short 	i;
	GFX_POINT*	lppointPolyPoint;
	
	
	/* VECの連続直線の場合は閉じないように表示する 2002.03.08 T.Shimizu */
	short nClose=1;
	if( lnecol > 255 ){
		lnecol -= 256;
		nClose=0;
	}
	
	ASSERT(agsGS != NULL);
	ASSERT(agsGS != NULL);
	
	//	色のセット
	PenColorSet(agsGS, ColorChange(agsGS, lnecol));
	
	//	描画モードのセット
	drawing_mode(agsGS, mode);
	
	//	描画メモリ確保
	nPoints = pl->num_pts;
	// todo 1. 
	GFX_POINT _tmp_ppointPolyPoint[MAX_POINTS_STACK_CAN_BE_USED+1];
	
	if (nPoints > MAX_POINTS_STACK_CAN_BE_USED){
		lppointPolyPoint = ( GFX_POINT* )calloc( 1, sizeof( GFX_POINT )*( nPoints + 1 ) );
		
		if ( lppointPolyPoint == NULL ){
			ags_error(agsGS, NO_MEM);
			return;
		}
	}else{
		lppointPolyPoint = &_tmp_ppointPolyPoint[0];
	}
	
	for( i = 0 ; i < nPoints ; i++ ){
		lppointPolyPoint[i].x = pl->pts[i].X;
		lppointPolyPoint[i].y = pl->pts[i].Y;
	}
	lppointPolyPoint[i].x = pl->pts[0].X;
	lppointPolyPoint[i].y = pl->pts[0].Y;
	
	//	ポリゴンを描画する

	/* VECの連続直線の場合は閉じないように表示する 2002.03.08 T.Shimizu */
	if( nClose==0 ){
		nPoints-=1;
	}
	/* <drw_polylineは(0,0)-(0,68)-(36,0)の逆三角形の下側をクリップして> */
	/* <再描画すると関数から戻らないので使用しないよう変更 2000.12.09  > */
	/* NSV5:daw_polylineを使用する */
		//agsGS->drwctx().SetForeground( agsGS->pix[lnecol] );
			//agsGS->drwctx().SetForeground( agsGS->pix[lnecol] );
	if (agsGS->agsUser.pensize.X > 2)									// [NSV3 Porting] 9686
		agsGS->drwctx().SetLineAttributes(agsGS->agsUser.pensize.X, NULL,CapNotLast, JoinBevel);

	agsGS->drwctx().DrawLines( lppointPolyPoint, nPoints+1, CoordModeOrigin );

	//	メモリを開放する
	if (nPoints > MAX_POINTS_STACK_CAN_BE_USED){
		NS_MEM_FREE(lppointPolyPoint);	
	}
	
	//	現在ペン位置を取得
	GenifaGetCurentPosition(agsGS);
	
	return;
}

void	draw_poly(AGSWINDOW_SYS *agsGS, struct _poly *pl, short lnecol,short fcol,short bcol,short pat_num,short mode)
{
	short	nPoints;
	short 	i;
	GFX_POINT*	lppointPolyPoint;
	
	//	塗り潰さないとき
	if ( pat_num < 0 ){
		if ( lnecol >= 0 ){
			draw_polyline(agsGS, pl, lnecol, mode);
		}
		return;
	}
	
	PenColorSet(agsGS, ColorChange(agsGS, lnecol));
	
	//	描画モードのセット
	drawing_mode(agsGS, mode);
	
	//	パターンのセット
	HatchPatternSet(agsGS, fcol, bcol, pat_num);
	
	//	描画メモリ確保
	nPoints = pl->num_pts;
	// todo 1. 
	GFX_POINT _tmp_ppointPolyPoint[MAX_POINTS_STACK_CAN_BE_USED + 1];

	if (nPoints > MAX_POINTS_STACK_CAN_BE_USED) {
		lppointPolyPoint = ( GFX_POINT* )calloc( 1, sizeof( GFX_POINT )*( nPoints + 1 ) );
		if ( lppointPolyPoint == NULL ){
			ags_error(agsGS, NO_MEM);
			return;
		}
	}else{
		lppointPolyPoint = &_tmp_ppointPolyPoint[0];
	}
	
	/* 多角形の各頂点をセットする */
	for ( i = 0 ; i < nPoints ; i++ ){
		lppointPolyPoint[i].x = pl->pts[i].X;
		lppointPolyPoint[i].y = pl->pts[i].Y;
		TRACE1(("poly[%d] = (%03d,%03d)\n",
			i, lppointPolyPoint[i].x, lppointPolyPoint[i].y ));
	}
	lppointPolyPoint[i].x = pl->pts[0].X;
	lppointPolyPoint[i].y = pl->pts[0].Y;
	
	//	ポリゴンを描画する
//	[NSV3 Porting] Incorrect color fill
//	agsGS->drwctx().SetForeground( agsGS->pix[fcol] );	//drw_set_context_fm( agsGS->drwctx, DRW_FM_SOLID );
//	agsGS->drwctx().SetBackground( agsGS->pix[bcol] );	//drw_set_context_fm( agsGS->drwctx, DRW_FM_SOLID );
	
	agsGS->drwctx().FillPolygon( lppointPolyPoint, nPoints+1, Complex, CoordModeOrigin );
	/* NS-V1では右下が描画されないため縁取り線無しの場合は補う */
	/* このため、必ず縁取り線描画を実行する                    */
	if ( lnecol >= 0 ){
		PenColorSet(agsGS, ColorChange(agsGS, lnecol));
	} else {
		/* 縁取り線を塗りつぶし色で描く場合は必ず実線にする */
		pen_dash_win(agsGS, 0);
	}
	/* NSV5:daw_polylineを使用する */
	/* NSV5:NS5の時(CM=RGB565)は書かないようにする */
#ifdef _LINUX
	if( (lnecol >= 0) ){ //|| ((agsGS->now_cm & 0x3FF) != GFX_CM_RGB565) ){
		agsGS->drwctx().DrawLines( lppointPolyPoint, nPoints+1, CoordModeOrigin );
	}
#endif //_LINUX
	//	メモリを開放する
	if (nPoints > MAX_POINTS_STACK_CAN_BE_USED) {
		NS_MEM_FREE(lppointPolyPoint);
	}
	
	//	現在ペン位置を取得
	GenifaGetCurentPosition(agsGS);
	
	return ;
}

void get_clip_rect(AGSWINDOW_SYS *agsGS, rect *prClip)
{
	ASSERT(agsGS != NULL);
	/* APT02-056 clip_rect時にright,bottomに+1しているので補正して返す  */
	/* ｸﾘｯﾌﾟｻｲｽﾞがどんどん大きくなってしまう件対策 2003.03.07 T.Shimizu */
	set_rect( prClip, agsGS->agsUser.rectClip.left,  agsGS->agsUser.rectClip.top,
					  agsGS->agsUser.rectClip.right-1, agsGS->agsUser.rectClip.bottom-1 );
}

short incept_rect(rect *s1, rect *s2, rect *d)
{
	ASSERT((s1 != NULL) && (s2 != NULL) && (d != NULL));

	if ( s1->Xmax < s2->Xmin || s1->Xmin > s2->Xmax ||
		 s1->Ymax < s2->Ymin || s1->Ymin > s2->Ymax )
		return(FALSE);			/*	重なっていない		*/
	d->Xmin = max(s1->Xmin,s2->Xmin);
	d->Ymin = max(s1->Ymin,s2->Ymin);
	d->Xmax = min(s1->Xmax,s2->Xmax);
	d->Ymax = min(s1->Ymax,s2->Ymax);
	return(TRUE);				/*	重なっている		*/
}

//	機能		：ペンのパターンを擬似DOSモードまたはWINモードの指定
//	機能説明	：モードは・・・0:F疑似DOSモード／1:WINモード
//								OS-9では特に使用しない
void SetPenDashMode(AGSWINDOW_SYS *agsGS, short sMode)
{
	ASSERT(agsGS != NULL);
/* XXX */
	agsGS->agsUser.dash_mode = ( sMode == 1 ) ? 0 : 0;
}

BOOL SetRect(RECT *r, int x0, int y0, int x1, int y1)
{
	ASSERT(r != NULL);

	r->left   = min(x0,x1);
	r->top    = min(y0,y1);
	r->right  = max(x0,x1);
	r->bottom = max(y0,y1);
	return(TRUE);
}

//このまま空の実装で対応
short GetBitMapFileVir2Transparent(AGSWINDOW_SYS *agsGS, char *fname, rect *r, COLORREF colorTransparent)
{
	return 0;
}

/**
* Set2Color(Windowsフォントのビットマップ表示用色指定)\n
*   Windowsフォント表示時の文字色と背景色を指定する
*/
void Set2Color(AGSWINDOW_SYS *agsGS, short nFont, short nBack)
{
	if( nFont <= 255 )	{agsGS->font_color_idx  = nFont;}
	else 				{agsGS->font_color_idx  = 15;}
	if( nBack <= 255 )	{agsGS->trans_color_idx	= nBack;}
	else 				{agsGS->trans_color_idx = 15;}
}

//	機能		：ビットマップ表示時の透過指定をやめる
//	機能説明	：ビットマップ表示時に全色を表示する
//	返り値		：無し
//	備考		：ビットマップが使用されていないので、空の実装で対応
void ResetTrans(AGSWINDOW_SYS *agsGS)
{
	agsGS->do_trans = 0;
}

//	機能		：ビットマップ表示時の透過色指定
//	機能説明	：ビットマップ表示時に指定色を透過（表示しない）する
//	返り値		：無し
//	備考		：ビットマップが使用されていないので、空の実装で対応
void SetTrans(AGSWINDOW_SYS *agsGS, short color)
{
	agsGS->do_trans = 1;
	agsGS->trans_color_idx = color;
}

void draw_pie2(AGSWINDOW_SYS *agsGS, struct _rect *sRect, short start_angle, short end_angle, short lnecol, short fcol, short bcol, short pat_num,short mode)
{
	short nTopXPos;
	short nTopYPos;
	short nBottomXPos;
	short nBottomYPos;
// 2000.5.27
///*
	short nStartXPos;
	short nStartYPos;
	short nEndXPos;
	short nEndYPos;
	double dCos,dSin;
//*/
//	2000.5.27

	GFX_DIMEN	Dim_x;
	GFX_DIMEN	Dim_y;
	GFX_ANGLE	Ang_str;
	GFX_ANGLE	Ang_end;

	GFX_POINT	pt_list[3];			/* NSV5:円弧と中心を結ぶ線の座標       */

	ASSERT(sRect != NULL);
	ASSERT(agsGS != NULL);

/*KIMURA 2000/10/19 min max 逆転対策 start*/
	if( sRect->Xmin > sRect->Xmax ){
		nTopXPos = sRect->Xmax;
		nBottomXPos = sRect->Xmin;
	}else{
		nTopXPos = sRect->Xmin;
		nBottomXPos = sRect->Xmax;
	}
	if( sRect->Ymin > sRect->Ymax ){
		nTopYPos = sRect->Ymax;
		nBottomYPos = sRect->Ymin;
	}else{
		nTopYPos = sRect->Ymin;
		nBottomYPos = sRect->Ymax;
	}
/*KIMURA 2000/10/19 min max 逆転対策 end*/

//	2000.5.27	
///* OS-9では不要な計算
/*KIMURA 2000/10/26 直線がずれる start*/
	dCos = ((nBottomXPos - nTopXPos) / 2) * cos(TWO_PI*start_angle/3600);
	dSin = ((nBottomYPos - nTopYPos-1) / 2) * sin(TWO_PI*start_angle/3600);
	
	nStartXPos = nTopXPos + ((nBottomXPos - nTopXPos) / 2) + (short)dCos;
	nStartYPos = nTopYPos + ((nBottomYPos - nTopYPos-1) / 2) - (short)dSin;
	
	dCos = ((nBottomXPos - nTopXPos) / 2) * cos(TWO_PI*end_angle/3600);
	dSin = ((nBottomYPos - nTopYPos-1) / 2) * sin(TWO_PI*end_angle/3600);
	
	nEndXPos = nTopXPos + ((nBottomXPos - nTopXPos) / 2) + (short)dCos;
	nEndYPos = nTopYPos + ((nBottomYPos - nTopYPos-1) / 2) - (short)dSin;
/*KIMURA 2000/10/26 直線がずれる end*/
//	円弧表示ポイントを追加	[Plus '97.08.29 GEN] start
	//	円弧の開始位置
	agsGS->agsUser.ags_pie_start.X = (short)nStartXPos;
	agsGS->agsUser.ags_pie_start.Y = (short)nStartYPos;
	//	円弧の終了位置
	agsGS->agsUser.ags_pie_end.X = (short)nEndXPos;
	agsGS->agsUser.ags_pie_end.Y = (short)nEndYPos;
//	円弧表示ポイントを追加	[Plus '97.08.29 GEN] end
//*/
//	2000.5.27
	// (幅と高さ算出)
	Dim_x = ( nBottomXPos - nTopXPos );
	Dim_y = ( nBottomYPos - nTopYPos );
	if( (Dim_x==0) || (Dim_y==0) ){
		return;
	}

	// (描画角算出)
	if(start_angle > end_angle){
		Ang_str = (start_angle * 64) / 10;
		Ang_end = ((3600 - start_angle + end_angle) * 64) / 10;
	}
	else{
		Ang_str = (start_angle * 64) / 10;
		Ang_end = ((end_angle - start_angle) * 64) / 10;
	}
	
	/*Ang_str = (start_angle * 64) / 10;
	Ang_end = (end_angle   * 64) / 10;*/
/*KIMURA 2000/10/05 アナログメータの表示がおかしくなる start*/
	/* 角度が同じならそのまま円を描画する */
	if( start_angle != end_angle ){
		/* MAUIでは角度が近いと円になってしまうので、明確に１°以上ずらす */
		/* MAUIでは1/64で角度を指定する */
		/* １°以上はなれているならそのまま */
		/* 絶対値で１度以上離れていることを確認するように変更 2003.03.19 */
		if( abs(Ang_str-Ang_end) < 64 ){
			if( Ang_str < Ang_end ){
				Ang_str -= 64;
			}else{
				Ang_end -= 64;
			}
		}
	}
/*KIMURA 2000/10/05 アナログメータの表示がおかしくなる end*/

	//	現在の状態を保存する
	PushPopEl(agsGS, 0);
	
	//	描画モードのセット
	drawing_mode(agsGS, mode);
	
	//	パターンのセット
	if ( pat_num < 0 )
	{
		//	塗り潰さないモード
		agsGS->agsUser.pattern_mode = 1;
		HatchPatternSet(agsGS, fcol, bcol, -1);
	}
	else
	{
		//	塗り潰すモード
		HatchPatternSet(agsGS, fcol, bcol, pat_num);
		//	枠を描かない
		agsGS->agsUser.dash_mode = 1;

		// 扇型（内部）描画
		//[NSV3 Porting] Incorrect
//		agsGS->drwctx().SetForeground( agsGS->pix[fcol] );	//drw_set_context_fm( agsGS->drwctx, DRW_FM_SOLID );の機能
//		agsGS->drwctx().SetBackground( agsGS->pix[bcol] );	//drw_set_context_fm( agsGS->drwctx, DRW_FM_SOLID );の機能	
		agsGS->drwctx().FillArc( nTopXPos, nTopYPos, Dim_x, Dim_y, Ang_str, Ang_end );

		//	色・パターン・描画モード等を元に戻す
		PushPopEl(agsGS, 1);
		//	現在の状態を保存する
		PushPopEl(agsGS, 0);
		//	描画モードのセット
		drawing_mode(agsGS, mode);
		agsGS->agsUser.pattern_mode = 1;
		HatchPatternSet(agsGS, fcol, bcol, -1);
	}
	
	//	色のセット
	PenColorSet(agsGS, ColorChange(agsGS, lnecol));
	
	// 扇型（枠）描画

/*KIMURA 2000/09/20 開始終了が同じ場合表示がおかしい start*/
	if( Ang_str == Ang_end ){
		/* 角度が同じ場合円にする*/
		agsGS->drwctx().DrawArc( nTopXPos, nTopYPos, Dim_x, Dim_y, 0, 360*64 );
		
	}else{
		
		agsGS->drwctx().DrawArc( nTopXPos, nTopYPos, Dim_x, Dim_y, Ang_str, Ang_end );
		
	}
/*KIMURA 2000/09/20 開始終了が同じ場合表示がおかしい end*/

	/* NSV5:draw_polyline描画に変更 */
	pt_list[0].x = agsGS->agsUser.ags_pie_start.X;	// 開始角の座標
	pt_list[0].y = agsGS->agsUser.ags_pie_start.Y;
	pt_list[1].x = nTopXPos+Dim_x/2;				// 中心の座標
	pt_list[1].y = nTopYPos+(Dim_y-1)/2;
	pt_list[2].x = agsGS->agsUser.ags_pie_end.X;	// 終了角の座標
	pt_list[2].y = agsGS->agsUser.ags_pie_end.Y;
	
	agsGS->drwctx().DrawLines( pt_list, 3, CoordModeOrigin );

	//	現在ペン位置を取得
	GenifaGetCurentPosition(agsGS);
	
	//	色・パターン・描画モード等を元に戻す
	PushPopEl(agsGS, 1);
	
	return;
}

void draw_pie(AGSWINDOW_SYS *agsGS, struct _rect *sRect, short start_angle, short end_angle, short lnecol, short fcol, short bcol,short pat_num,short mode)
{
	short nTopXPos;
	short nTopYPos;
	short nBottomXPos;
	short nBottomYPos;
//	2000.5.27
///*
	short nStartXPos;
	short nStartYPos;
	short nEndXPos;
	short nEndYPos;
	double dCos,dSin;
//*/
//	2000.5.27
	GFX_DIMEN	Dim_x;
	GFX_DIMEN	Dim_y;
	GFX_ANGLE	Ang_str;
	GFX_ANGLE	Ang_end;

	GFX_POINT	pt_list[3];			/* NSV5:円弧と中心を結ぶ線の座標       */

	ASSERT(agsGS != NULL);
	ASSERT(sRect != NULL);
//====================================================
// [NSV3 Porting] <Function call to get line width>
//====================================================
#ifdef _LINUX
	agsGS->drwctx().GetLineWidth(&w_line);
#endif/*_LINUX*/
/* ↓ */
// todo 1

//	トラップ [Plus '97.08.26]	start
	if ( start_angle < 0 || end_angle < 0 )
	{
		ags_error(agsGS, BAD_ARC_ANGLE);
		return;
	}
//	トラップ [Plus '97.08.26]	end
	
if ( lnecol >= 0 )
{
	if ( agsGS->agsUser.pendash != 0 )
	{
		draw_pie2(agsGS, sRect, start_angle, end_angle, lnecol,
											fcol, bcol, pat_num, mode);
		return;
	}
}
	
	// 座標設定
/*KIMURA 2000/10/19 min max 逆転対策 start*/
	if( sRect->Xmin > sRect->Xmax ){
		nTopXPos = sRect->Xmax;
		nBottomXPos = sRect->Xmin;
	}else{
		nTopXPos = sRect->Xmin;
		nBottomXPos = sRect->Xmax;
	}
	if( sRect->Ymin > sRect->Ymax ){
		nTopYPos = sRect->Ymax;
		nBottomYPos = sRect->Ymin;
	}else{
		nTopYPos = sRect->Ymin;
		nBottomYPos = sRect->Ymax;
	}
/*KIMURA 2000/10/19 min max 逆転対策 end*/
	
//	2000.5.27
///*
	dCos = ((nBottomXPos - nTopXPos) / 2) * cos(TWO_PI*start_angle/3600);
	dSin = ((nBottomYPos - nTopYPos-1) / 2) * sin(TWO_PI*start_angle/3600);
	
	nStartXPos = nTopXPos + ((nBottomXPos - nTopXPos) / 2) + (short)dCos;
	nStartYPos = nTopYPos + ((nBottomYPos - nTopYPos-1) / 2) - (short)dSin;
	
	dCos = ((nBottomXPos - nTopXPos) / 2) * cos(TWO_PI*end_angle/3600);
	dSin = ((nBottomYPos - nTopYPos-1) / 2) * sin(TWO_PI*end_angle/3600);
	
	nEndXPos = nTopXPos + ((nBottomXPos - nTopXPos) / 2) + (short)dCos;
	nEndYPos = nTopYPos + ((nBottomYPos - nTopYPos-1) / 2) - (short)dSin;
	
	//	円弧の開始位置
	agsGS->agsUser.ags_pie_start.X = (short)nStartXPos;
	agsGS->agsUser.ags_pie_start.Y = (short)nStartYPos;
	//	円弧の終了位置
	agsGS->agsUser.ags_pie_end.X = (short)nEndXPos;
	agsGS->agsUser.ags_pie_end.Y = (short)nEndYPos;
//*/
//	2000.5.27
	
	// (幅と高さ算出)
	Dim_x = ( nBottomXPos - nTopXPos );
	Dim_y = ( nBottomYPos - nTopYPos );
	if( (Dim_x==0) || (Dim_y==0) ){
		return;
	}

	// (描画角算出)
	if(start_angle > end_angle){
		Ang_str = (start_angle * 64) / 10;
		Ang_end = ((3600 - start_angle + end_angle) * 64) / 10;
	}
//=======================================================================================
// [NSV3 Porting] <circular arc filling condition is inserted at appropriate place>
//=======================================================================================
#ifdef _LINUX
	else if(start_angle == end_angle){
		Ang_str = 0;
		Ang_end = 360*64;
	}
#endif/*_LINUX*/
	else{
		Ang_str = (start_angle * 64) / 10;
		Ang_end = ((end_angle - start_angle) * 64) / 10;
	}
	/*
	Ang_str = (start_angle * 64) / 10;
	Ang_end = (end_angle   * 64) / 10;*/
	
	/* 角度が同じならそのまま円を描画する */   // linux _porting for 85% defect in analogmeter : this part of code was specific for maui
#ifndef _LINUX
	if( start_angle != end_angle ){
		/* MAUIでは角度が近いと円になってしまうので、明確に１°以上ずらす */
		/* MAUIでは1/64で角度を指定する */
		/* １°以上はなれているならそのまま */
		/* 絶対値で１度以上離れていることを確認するように変更 2003.03.19 */
		if( abs(Ang_str-Ang_end) < 64 ){
			if( Ang_str < Ang_end ){
				Ang_str -= 64;
			}else{
				Ang_end -= 64;
			}
//			if(Ang_str==1728){
//				Ang_str += 50;
//			}
		}
	}
#endif
	//	現在の状態を保存する
	PushPopEl(agsGS, 0);
	
	//	描画モードのセット
	drawing_mode(agsGS, mode);
	
	//	色のセット
	if ( lnecol < 0 ){
		//	枠を描かない
		agsGS->agsUser.dash_mode = 1;
	}
	
	//	パターンのセット
	if ( pat_num < 0 )
	{
		//	塗り潰さないモード
		agsGS->agsUser.pattern_mode = 1;
		HatchPatternSet(agsGS, fcol, bcol, -1);
	}
	else
	{
		HatchPatternSet(agsGS, fcol, bcol, pat_num);

		// 扇型（内部）描画
		//[NSV3 Porting] incorrect color
//		agsGS->drwctx().SetForeground( agsGS->pix[fcol] );	//drw_set_context_fm( agsGS->drwctx, DRW_FM_SOLID );の機能
//		agsGS->drwctx().SetBackground( agsGS->pix[bcol] );	//drw_set_context_fm( agsGS->drwctx, DRW_FM_SOLID );の機能	

		if( Ang_str == Ang_end){
			/* 角度が同じ場合円にする*/
			
			Ang_str-=32;
			Ang_end+=32;
#ifdef _LINUX
			agsGS->drwctx().FillArc( nTopXPos, nTopYPos, Dim_x, Dim_y, Ang_str, Ang_end );// NSV3 porting : defect 11189 @85
#else
			agsGS->drwctx().FillArc( nTopXPos, nTopYPos, Dim_x, Dim_y, 0, 360*64 );
#endif

		}else{

			agsGS->drwctx().FillArc( nTopXPos, nTopYPos, Dim_x, Dim_y, Ang_str, Ang_end );

		}
	}
	
	//	扇型（枠）を描画
	if ( lnecol >= 0 ){
		PenColorSet(agsGS, ColorChange(agsGS, lnecol));

		if( Ang_str == Ang_end ){
			/* 角度が同じ場合円にする*/
//===========================================================================
// [NSV3 Porting] <Changes regarding Border line width for Pie object>
//===========================================================================
#ifdef _LINUX
			if(w_line>1)
				agsGS->drwctx().DrawArc( nTopXPos+w_line/2, nTopYPos+w_line/2, Dim_x-w_line, Dim_y-w_line, Ang_str, Ang_end );
			else
#endif/*_LINUX*/
				agsGS->drwctx().DrawArc( nTopXPos, nTopYPos, Dim_x, Dim_y, 0, 360*64 );

		}else{
#ifdef _LINUX
			if(w_line>1)
				agsGS->drwctx().DrawArc( nTopXPos+w_line/2, nTopYPos+w_line/2, Dim_x-w_line, Dim_y-w_line, Ang_str, Ang_end );
			else
#endif/*_LINUX*/
				agsGS->drwctx().DrawArc( nTopXPos, nTopYPos, Dim_x, Dim_y, Ang_str, Ang_end );
		}

		
//====================================================
// [NSV3 Porting] Planio 222 : changed line join line join of thick sector
//====================================================
#ifdef _LINUX
		
		agsGS->drwctx().SetLineAttributes(agsGS->agsUser.pensize.X,NULL,NULL,JoinBevel);


		/* NSV5:draw_polyline描画に変更 */
		pt_list[0].x = agsGS->agsUser.ags_pie_start.X;	// 開始角の座標
		pt_list[0].y = agsGS->agsUser.ags_pie_start.Y;
		pt_list[1].x = nTopXPos+Dim_x/2;				// 中心の座標
		pt_list[1].y = nTopYPos+(Dim_y-1)/2;
		pt_list[2].x = agsGS->agsUser.ags_pie_end.X;	// 終了角の座標
		pt_list[2].y = agsGS->agsUser.ags_pie_end.Y;
		agsGS->drwctx().DrawLines( pt_list, 3, CoordModeOrigin );		

	}
	agsGS->drwctx().SetLineAttributes(agsGS->agsUser.pensize.X,NULL,NULL,NULL);
	
#endif

#ifndef _LINUX
		
		/* NSV5:draw_polyline�`��ɕύX */
		pt_list[0].x = agsGS->agsUser.ags_pie_start.X;	// �J�n�p�̍��W
		pt_list[0].y = agsGS->agsUser.ags_pie_start.Y;
		pt_list[1].x = nTopXPos+Dim_x/2;				// ���S�̍��W
		pt_list[1].y = nTopYPos+(Dim_y-1)/2;
		pt_list[2].x = agsGS->agsUser.ags_pie_end.X;	// �I���p�̍��W
		pt_list[2].y = agsGS->agsUser.ags_pie_end.Y;
		agsGS->drwctx().DrawLines( pt_list, 3, CoordModeOrigin );

#endif
	//	現在ペン位置を取得
	GenifaGetCurentPosition(agsGS);
	
	//	色・パターン・描画モード等を元に戻す
	PushPopEl(agsGS, 1);
	
	return;
}

void	draw_arc(AGSWINDOW_SYS *agsGS, struct _rect *sRect,short start_angle,short end_angle,short line_color,short mode)
{	
	short	nTopXPos;
	short	nTopYPos;
	short	nBottomXPos;
	short	nBottomYPos;

	GFX_POS		Pos_x;
	GFX_POS		Pos_y;
	GFX_DIMEN	Dim_x;
	GFX_DIMEN	Dim_y;
	GFX_ANGLE	Ang_str;
	GFX_ANGLE	Ang_end;

// todo 1
#if 0
/*	トラップ [Plus '97.08.26]	start */
	if ( start_angle < 0 || end_angle < 0 ){
		ags_error(agsGS, BAD_ARC_ANGLE);
		return;
	}
/*	トラップ [Plus '97.08.26]	end */
#endif //0
//====================================================
// [NSV3 Porting] <Function call to get line width>
//====================================================
#ifdef _LINUX
	agsGS->drwctx().GetLineWidth(&w_line);
#endif/*_LINUX*/
/*KIMURA 2000/10/19 min max 逆転対策 start*/
	if( sRect->Xmin > sRect->Xmax ){
		nTopXPos = sRect->Xmax;
		nBottomXPos = sRect->Xmin;
	}else{
		nTopXPos = sRect->Xmin;
		nBottomXPos = sRect->Xmax;
	}
	if( sRect->Ymin > sRect->Ymax ){
		nTopYPos = sRect->Ymax;
		nBottomYPos = sRect->Ymin;
	}else{
		nTopYPos = sRect->Ymin;
		nBottomYPos = sRect->Ymax;
	}
/*KIMURA 2000/10/19 min max 逆転対策 end*/
	
	/* 円弧描画   */
	/* (幅と高さ算出) draw_pieと同じ方式で描画するため追加 1999/12/06 */
	Dim_x = ( nBottomXPos - nTopXPos );
	Dim_y = ( nBottomYPos - nTopYPos );
	if( (Dim_x==0) || (Dim_y==0) ){
		return;
	}

	/* (描画角算出) */
	if(start_angle > end_angle){
		Ang_str = (start_angle * 64) / 10;
		Ang_end = ((3600 - start_angle + end_angle) * 64) / 10;
	}
	else{
		Ang_str = (start_angle * 64) / 10;
		Ang_end = ((end_angle - start_angle) * 64) / 10;
	}
	
	/*Ang_str = (start_angle * 64)/10;
	Ang_end = (end_angle   * 64)/10;*/

	/*	現在の状態を保存する */
	PushPopEl(agsGS, 0);
	
	/*	色のセット */
	PenColorSet(agsGS, ColorChange(agsGS, line_color));
	
	/*	描画モードのセット */
	drawing_mode(agsGS, mode);
	
	if( Ang_str == Ang_end ){
		/* 角度が同じ場合円にする*/
		//以下のXlib関数はdrw_set_context_fm( agsGS->drwctx, DRW_FM_OUTLINE );の機能も含む
//===========================================================================
// [NSV3 Porting] <Changes regarding Border line width for Arc object>
//===========================================================================
#ifdef _LINUX
		if(w_line>1)
			agsGS->drwctx().DrawArc( nTopXPos+w_line/2-1, nTopYPos+w_line/2-1, Dim_x-w_line+1, Dim_y-w_line+1, Ang_str, Ang_end );
//=====================================================================================================
// [NSV3 Porting] <Changes regarding planio defect 582 : Arc drawing was reverse, because of end angle
//=====================================================================================================
		else
			agsGS->drwctx().DrawArc( nTopXPos, nTopYPos, Dim_x, Dim_y, Ang_str, Ang_end);		//[NSV3 Porting]: change for Downword Arc (inverted Arc)
#else
		agsGS->drwctx().DrawArc( nTopXPos, nTopYPos, Dim_x, Dim_y,0, -180*64 );
#endif/*_LINUX*/

	}
	else if(start_angle == end_angle){	// [NSV3 Porting] for 11189
			if(w_line>1)
				agsGS->drwctx().DrawArc( nTopXPos+w_line/2-1, nTopYPos+w_line/2-1, Dim_x-w_line+1, Dim_y-w_line+1, 0, 360*64 );
			else
				agsGS->drwctx().DrawArc( nTopXPos, nTopYPos, Dim_x, Dim_y, 0, 360*64 );
}
	else{
		//以下のXlib関数はdrw_set_context_fm( agsGS->drwctx, DRW_FM_OUTLINE );の機能も含む
#ifdef _LINUX
		if(w_line>1)
			agsGS->drwctx().DrawArc( nTopXPos+w_line/2-1, nTopYPos+w_line/2-1, Dim_x-w_line+1, Dim_y-w_line+1, Ang_str, Ang_end );
		else
#endif/*_LINUX*/
			agsGS->drwctx().DrawArc( nTopXPos, nTopYPos, Dim_x, Dim_y, Ang_str, Ang_end );
	}

	/* 色・パターン・描画モード等を元に戻す */
	PushPopEl(agsGS, 1);

	return ;
}

AGSWINDOW_SYS * begin_paint( HWND hMDIwnd, HINSTANCE /*hInst*/, LPSTR /*strName*/)
{
	AGSWINDOW_SYS *agsGS;
	short ulTime;
	
	ulTime = 1;

	/* ===== AGSWINDOW_SYS領域アロケートしているのはここだけ ===== */
	agsGS = new AGSWINDOW_SYS;
	if ( agsGS == NULL )	{
		/* メモリ不足 */
		ags_error(agsGS, NO_MEM);
		return NULL;
	}

	agsGS->do_offscreen = 1;
	agsGS->root	= hMDIwnd->root;
	agsGS->win	= hMDIwnd->win;
	agsGS->pix 	= hMDIwnd->pix;			//HWND.pixはCreateRootWindowで設定

	agsGS->drwctxoff = hMDIwnd->drwctxoff;	
	agsGS->dmapoff   = hMDIwnd->dmapoff;

//	SetTextInfo( agsGS );			// テキストコンテキストオブジェクトを作成する。Xlibでは不要。
//	InitAgs(agsGS, hMDIwnd, ulTime);	// AGSWINDOW_SYS構造体を初期化する。コンストラクタに移動。

	//GenifaGetDC～GenifaReleaseDCを入れ子にしたとき、最後にだけReleaseするように管理する
	agsGS->ulGetDCCount++;

	/* デバイスコンテキスト取得 */
	agsGS->_drwctx = agsGS->win.CreateGC();

	/* パレット作成 */
//	SetColorRGB(agsGS);

	/* ペンの種類指定（白実線）*/
//	drw_set_context_pix( agsGS->drwctx, agsGS->pix[15] );
	agsGS->drwctx().SetForeground(agsGS->pix[15]);
//	drw_set_context_dash( agsGS->drwctx, 0xFFFFFFFF, 1 );
//	agsGS->drwctx().SetLineAttributes( 1, LineSolid );//[NSV3 Porting] Line attributes
	agsGS->drwctx().SetLineStyle( LineSolid );//[NSV3 Porting] Line Style

	/* 塗り潰しパターン（塗りつぶし）*/
//	drw_set_context_fm( agsGS->drwctx, DRW_FM_SOLID );
	agsGS->drwctx().SetFillStyle( FillSolid );
	// [NSV3 Porting]: creating offscreen drawing context
	agsGS->drwctxoff = agsGS->dmapoff.CreateGC_pixmap(agsGS->win);
	/* クリップ領域設定 */
	xw::Rect rect;
	agsGS->win.GetRect(rect);
	set_rect( &agsGS->agsUser.cliprect,  0, 0, rect.width, rect.height );
	SetRect ( &agsGS->agsUser.rectClip,  0, 0, rect.width, rect.height );
	
	/* 仮想ウィンドウサイズ設定 */
	memcpy( &agsGS->agsUser.virtrect, &agsGS->agsUser.cliprect, sizeof(rect));

	/* 物理座標設定 */
	/* locslrectとvirtrectのズレを修正[右下座標は先頭＋幅(高さ)-1]で求める */
	set_rect( &agsGS->agsUser.localrect,
			  rect.x, rect.y,
			  (rect.x + rect.width  - 1),
	          (rect.y + rect.height - 1) );
	
	/* 現在のクライアント領域 */
	set_rect( &agsGS->rectClient,	0, 0, rect.width, rect.height );
	
	/* 現在のヴュー領域 */
	set_rect( &agsGS->rectView,		0, 0, rect.width, rect.height );


	if ( agsGS->sFirstFg )			/*	初回フラグ					*/
	{
		agsGS->agsUser.bcol = 15;	/*	背景は白					*/

		push_graphics(agsGS);

		agsGS->sFirstFg = 0;		/*	初回フラグクリア			*/
	}
	/* NSV3 Porting: String rendering Mixing mode initialization */
	agsGS->str_blt_mix = agsREP;
	pop_graphics2(agsGS);

	return( agsGS );

}

void drawing_mode(AGSWINDOW_SYS *agsGS, short sMode)
{
	//[NSV3 Porting]: Flicker
	BLT_MIX sNewMode;

	ASSERT(((sMode < agsREP) || (sMode > agsXOR)) || (agsGS != NULL));
	/* 新しいパターン保存 */
	agsGS->agsUser.penmode = sMode;
	switch(sMode)
	{
		case agsREP:
		case agsAND:
		case agsOR:
		case agsXOR:
			/* [SAKAUE_2000_09_10 モードをBLT_MIX_SXDに変更] */
			//[NSV3 Porting]: Flicker	[library call replaced for drw_set_context_mix()]
			agsGS->drwctx().SetFunction(sMode);
			break;
		default:
			return;
	}
}

static void map_rpoly(rpoly *ph, rect *src, rect *dest)
{
	point pt;
	rpoly_pt *rp;

	ASSERT(ph != NULL);

        for(rp = ph->pts; rp < ph->pts+ph->num_pts; rp++)
        {
			pt.X = rp->pt.X;
			pt.Y = rp->pt.Y;
			map_pt(&pt, src, dest);
			rp->pt.X = pt.X;
			rp->pt.Y = pt.Y;

			pt.X = rp->cpt1.X;
			pt.Y = rp->cpt1.Y;
			map_pt(&pt, src, dest);
			rp->cpt1.X = pt.X;
			rp->cpt1.Y = pt.Y;

			pt.X = rp->cpt2.X;
			pt.Y = rp->cpt2.Y;
			map_pt(&pt, src, dest);
			rp->cpt2.X = pt.X;
			rp->cpt2.Y = pt.Y;
		}
	map_rect(&ph->bounds, src, dest);
}


//ポリゴンの同率変換
void map_poly(poly *pl, rect *src, rect *dest)
{
	point *p;

	ASSERT(pl != NULL);

	for ( p = pl->pts; p < pl->pts + pl->num_pts ; p++ )
		map_pt(p, src, dest);
	map_rect(&pl->bounds, src, dest);
}


//====================================================
// [NSV3 Porting] <Round rect defination implememted>
//=====================================================
void draw_rrect(AGSWINDOW_SYS *agsGS, rect *sRect, short nRCutSize, short nRCut, short lnecol,short fcol,short bcol,short pat_num,short mode)
{
#ifdef _LINUX
// [NSV3 Porting] <size of border line>
       agsGS->drwctx().GetLineWidth(&w_line);


	#ifndef _LINUX
		if(nRCut==1) //filling round cornered rect
	#endif/*_LINUX*/
		{
			if(pat_num==0){
					drawing_mode(agsGS, mode);
					HatchPatternSet(agsGS,fcol,bcol,pat_num);
					agsGS->drwctx().FillArc(sRect->Xmax-2*nRCutSize,sRect->Ymax-2*nRCutSize,nRCutSize*2,nRCutSize*2,0 * 64,-90* 64);
					agsGS->drwctx().FillArc(sRect->Xmax-2*nRCutSize,sRect->Ymin,nRCutSize*2,nRCutSize*2,90 * 64,-90* 64);
					agsGS->drwctx().FillArc(sRect->Xmin,sRect->Ymin,nRCutSize*2,nRCutSize*2,180 * 64,-90* 64);
					agsGS->drwctx().FillArc(sRect->Xmin,sRect->Ymax-2*nRCutSize,nRCutSize*2,nRCutSize*2,270 * 64,-90* 64);

					agsGS->drwctx().FillRect(sRect->Xmin+nRCutSize,sRect->Ymin,sRect->Xmax-sRect->Xmin-2*nRCutSize, sRect->Ymax-sRect->Ymin);
					agsGS->drwctx().FillRect(sRect->Xmin,sRect->Ymin+nRCutSize,nRCutSize, sRect->Ymax-sRect->Ymin-2*nRCutSize);
					agsGS->drwctx().FillRect(sRect->Xmax-nRCutSize,sRect->Ymin+nRCutSize,nRCutSize, sRect->Ymax-sRect->Ymin-2*nRCutSize);
//=============================================================
// [NSV3 Porting] for drawing  boundary of round cornered rect
//=============================================================
#ifndef _LINUX
					if(nRCut==1)
#else
						if(lnecol >= 0)
#endif/*_LINUX*/
					{
						drawing_mode(agsGS, mode);
						HatchPatternSet(agsGS,fcol, lnecol, pat_num);
					 if(w_line>1)
					 {
						 sRect->Xmin-=1;
						 sRect->Xmax+=1;
						 sRect->Ymin-=1;
						 sRect->Ymax+=1;
						 if(w_line%2)
						 {
							 agsGS->drwctx().DrawArc(sRect->Xmax-2*nRCutSize+w_line/2,sRect->Ymax-2*nRCutSize+w_line/2,	nRCutSize*2-w_line,nRCutSize*2-w_line	,0 * 64,-90* 64);
							 agsGS->drwctx().DrawArc(sRect->Xmax-2*nRCutSize+w_line/2,sRect->Ymin+w_line/2,		nRCutSize*2-w_line,nRCutSize*2-w_line,	90 * 64,-90* 64);
							 agsGS->drwctx().DrawArc(sRect->Xmin+w_line/2,sRect->Ymin+w_line/2,	    		nRCutSize*2-w_line,nRCutSize*2-w_line,	180 * 64,-90* 64);
							 agsGS->drwctx().DrawArc(sRect->Xmin+w_line/2,sRect->Ymax-2*nRCutSize+w_line/2,		nRCutSize*2-w_line,nRCutSize*2-w_line,	270 * 64,-90* 64);

							 agsGS->drwctx().DrawLine(sRect->Xmin+nRCutSize, sRect->Ymin+w_line/2, sRect->Xmax-nRCutSize+2,sRect->Ymin+w_line/2);
							 agsGS->drwctx().DrawLine(sRect->Xmax-w_line/2,sRect->Ymin+nRCutSize,sRect->Xmax-w_line/2,sRect->Ymax-nRCutSize);
							 agsGS->drwctx().DrawLine(sRect->Xmin+nRCutSize, sRect->Ymax-w_line/2,sRect->Xmax-nRCutSize,sRect->Ymax-w_line/2);
							 agsGS->drwctx().DrawLine(sRect->Xmin+w_line/2,sRect->Ymin+nRCutSize,sRect->Xmin+w_line/2,sRect->Ymax-nRCutSize);
						 }
						 else
						 {

							 agsGS->drwctx().DrawArc(sRect->Xmax-2*nRCutSize+w_line/2,sRect->Ymax-2*nRCutSize+w_line/2,	nRCutSize*2-w_line,nRCutSize*2-w_line	,0 * 64,-90* 64);
							 agsGS->drwctx().DrawArc(sRect->Xmax-2*nRCutSize+w_line/2,sRect->Ymin+w_line/2,		nRCutSize*2-w_line,nRCutSize*2-w_line,	90 * 64,-90* 64);
							 agsGS->drwctx().DrawArc(sRect->Xmin+w_line/2-1,sRect->Ymin+w_line/2,	    		nRCutSize*2-w_line-1,nRCutSize*2-w_line,	180 * 64,-90* 64);
							 agsGS->drwctx().DrawArc(sRect->Xmin+w_line/2,sRect->Ymax-2*nRCutSize+w_line/2,		nRCutSize*2-w_line,nRCutSize*2-w_line,	270 * 64,-90* 64);

							 agsGS->drwctx().DrawLine(sRect->Xmin+nRCutSize-1, sRect->Ymin+w_line/2, sRect->Xmax-nRCutSize,sRect->Ymin+w_line/2);
							 agsGS->drwctx().DrawLine(sRect->Xmax-w_line/2+1,sRect->Ymin+nRCutSize-1,sRect->Xmax-w_line/2,sRect->Ymax-nRCutSize);
							 agsGS->drwctx().DrawLine(sRect->Xmin+nRCutSize-1, sRect->Ymax-w_line/2+1,sRect->Xmax-nRCutSize,sRect->Ymax-w_line/2);
							 agsGS->drwctx().DrawLine(sRect->Xmin+w_line/2,sRect->Ymin+nRCutSize-1,sRect->Xmin+w_line/2,sRect->Ymax-nRCutSize);
						 	 }
					 }
					 else
					 {
						agsGS->drwctx().DrawArc(sRect->Xmax-2*nRCutSize,sRect->Ymax-2*nRCutSize,	nRCutSize*2,nRCutSize*2	,0 * 64,-90* 64);
						agsGS->drwctx().DrawArc(sRect->Xmax-2*nRCutSize,sRect->Ymin,		nRCutSize*2,nRCutSize*2,	90 * 64,-90* 64);
						agsGS->drwctx().DrawArc(sRect->Xmin,sRect->Ymin,	    		nRCutSize*2,nRCutSize*2,	180 * 64,-90* 64);
						agsGS->drwctx().DrawArc(sRect->Xmin,sRect->Ymax-2*nRCutSize,		nRCutSize*2,nRCutSize*2,	270 * 64,-90* 64);

						agsGS->drwctx().DrawLine(sRect->Xmin+nRCutSize, sRect->Ymin, sRect->Xmax-nRCutSize,sRect->Ymin);
						agsGS->drwctx().DrawLine(sRect->Xmax,sRect->Ymin+nRCutSize,sRect->Xmax,sRect->Ymax-nRCutSize);
						agsGS->drwctx().DrawLine(sRect->Xmin+nRCutSize, sRect->Ymax,sRect->Xmax-nRCutSize,sRect->Ymax);
						agsGS->drwctx().DrawLine(sRect->Xmin,sRect->Ymin+nRCutSize,sRect->Xmin,sRect->Ymax-nRCutSize);
					 }

								}
			         }
			else{
					drawing_mode(agsGS, mode);
					HatchPatternSet(agsGS,lnecol,bcol,pat_num);
					if(w_line>1)
						 {

						 if(w_line%2)
							{
							 agsGS->drwctx().DrawArc(sRect->Xmax-2*nRCutSize+w_line/2,sRect->Ymax-2*nRCutSize+w_line/2,	nRCutSize*2-w_line,nRCutSize*2-w_line	,0 * 64,-90* 64);
							 agsGS->drwctx().DrawArc(sRect->Xmax-2*nRCutSize+w_line/2,sRect->Ymin+w_line/2,		nRCutSize*2-w_line,nRCutSize*2-w_line,	90 * 64,-90* 64);
							 agsGS->drwctx().DrawArc(sRect->Xmin+w_line/2,sRect->Ymin+w_line/2,	    		nRCutSize*2-w_line,nRCutSize*2-w_line,	180 * 64,-90* 64);
							 agsGS->drwctx().DrawArc(sRect->Xmin+w_line/2,sRect->Ymax-2*nRCutSize+w_line/2,		nRCutSize*2-w_line,nRCutSize*2-w_line,	270 * 64,-90* 64);

							 agsGS->drwctx().DrawLine(sRect->Xmin+nRCutSize, sRect->Ymin+w_line/2, sRect->Xmax-nRCutSize,sRect->Ymin+w_line/2);
							 agsGS->drwctx().DrawLine(sRect->Xmax-w_line/2,sRect->Ymin+nRCutSize,sRect->Xmax-w_line/2,sRect->Ymax-nRCutSize);
							 agsGS->drwctx().DrawLine(sRect->Xmin+nRCutSize, sRect->Ymax-w_line/2,sRect->Xmax-nRCutSize,sRect->Ymax-w_line/2);
							 agsGS->drwctx().DrawLine(sRect->Xmin+w_line/2,sRect->Ymin+nRCutSize,sRect->Xmin+w_line/2,sRect->Ymax-nRCutSize);
							}
						else
							{

							 agsGS->drwctx().DrawArc(sRect->Xmax-2*nRCutSize+w_line/2,sRect->Ymax-2*nRCutSize+w_line/2,	nRCutSize*2-w_line,nRCutSize*2-w_line	,0 * 64,-90* 64);
							 agsGS->drwctx().DrawArc(sRect->Xmax-2*nRCutSize+w_line/2,sRect->Ymin+w_line/2,		nRCutSize*2-w_line,nRCutSize*2-w_line,	90 * 64,-90* 64);
							 agsGS->drwctx().DrawArc(sRect->Xmin+w_line/2-1,sRect->Ymin+w_line/2,	    		nRCutSize*2-w_line-1,nRCutSize*2-w_line,	180 * 64,-90* 64);
							 agsGS->drwctx().DrawArc(sRect->Xmin+w_line/2,sRect->Ymax-2*nRCutSize+w_line/2,		nRCutSize*2-w_line,nRCutSize*2-w_line,	270 * 64,-90* 64);

							 agsGS->drwctx().DrawLine(sRect->Xmin+nRCutSize-1, sRect->Ymin+w_line/2, sRect->Xmax-nRCutSize,sRect->Ymin+w_line/2);
							 agsGS->drwctx().DrawLine(sRect->Xmax-w_line/2+1,sRect->Ymin+nRCutSize-1,sRect->Xmax-w_line/2,sRect->Ymax-nRCutSize);
							 agsGS->drwctx().DrawLine(sRect->Xmin+nRCutSize-1, sRect->Ymax-w_line/2+1,sRect->Xmax-nRCutSize,sRect->Ymax-w_line/2);
							 agsGS->drwctx().DrawLine(sRect->Xmin+w_line/2,sRect->Ymin+nRCutSize-1,sRect->Xmin+w_line/2,sRect->Ymax-nRCutSize);
							}
						 }
					else
					{
						agsGS->drwctx().DrawArc(sRect->Xmax-2*nRCutSize,sRect->Ymax-2*nRCutSize,	nRCutSize*2,nRCutSize*2,	0 * 64,-90* 64);
						agsGS->drwctx().DrawArc(sRect->Xmax-2*nRCutSize,sRect->Ymin,		nRCutSize*2,nRCutSize*2,	90 * 64,-90* 64);
						agsGS->drwctx().DrawArc(sRect->Xmin,sRect->Ymin,	    		nRCutSize*2,nRCutSize*2,	180 * 64,-90* 64);
						agsGS->drwctx().DrawArc(sRect->Xmin,sRect->Ymax-2*nRCutSize,		nRCutSize*2,nRCutSize*2,	270 * 64,-90* 64);

						agsGS->drwctx().DrawLine(sRect->Xmin+nRCutSize, sRect->Ymin, sRect->Xmax-nRCutSize,sRect->Ymin);
						agsGS->drwctx().DrawLine(sRect->Xmax,sRect->Ymin+nRCutSize,sRect->Xmax,sRect->Ymax-nRCutSize);
						agsGS->drwctx().DrawLine(sRect->Xmin+nRCutSize, sRect->Ymax,sRect->Xmax-nRCutSize,sRect->Ymax);
						agsGS->drwctx().DrawLine(sRect->Xmin,sRect->Ymin+nRCutSize,sRect->Xmin,sRect->Ymax-nRCutSize);

						}

		}

////	else if(nRCut==2)//for drawing cut cornered rect
////		{
////			 GFX_POINT points[] = { {sRect->Xmin+nRCutSize,sRect-> Ymin},{sRect->Xmax-nRCutSize,sRect->Ymin},{sRect->Xmax,sRect->Ymin+nRCutSize},{sRect->Xmax,sRect->Ymax-nRCutSize},{sRect->Xmax-nRCutSize,sRect->Ymax},{sRect->Xmin+nRCutSize, sRect->Ymax},{ sRect->Xmin,sRect->Ymax-nRCutSize},{sRect->Xmin,sRect->Ymin+nRCutSize},{sRect->Xmin+nRCutSize, sRect->Ymin}};
////		     int npoints=sizeof(points)/sizeof(GFX_POINT);
////		     agsGS->drwctx().DrawLines(points,npoints,CoordModeOrigin);
////		     if(bcol)//filling cut cornered rect
////		     {
////		    	 GFX_POINT points[] = { {sRect->Xmin+nRCutSize,sRect-> Ymin},{sRect->Xmax-nRCutSize,sRect->Ymin},{sRect->Xmax,sRect->Ymin+nRCutSize},{sRect->Xmax,sRect->Ymax-nRCutSize},{sRect->Xmax-nRCutSize,sRect->Ymax},{sRect->Xmin+nRCutSize, sRect->Ymax},{ sRect->Xmin,sRect->Ymax-nRCutSize},{sRect->Xmin,sRect->Ymin+nRCutSize},{sRect->Xmin+nRCutSize, sRect->Ymin}};
////		    	 int npoints=sizeof(points)/sizeof(GFX_POINT);
////		    	 agsGS->drwctx().FillPolygon(points,npoints,Convex,CoordModeOrigin);
////		     }
////
////		}
////	else
////		{
////			draw_rect(agsGS, sRect, lnecol, fcol, fcol, pat_num, mode);
////		}
#endif/*_LINUX*/
	//�v���g�^�C�v�����͈͊O�̂��߁A�ꎞ�I��draw_rrect�̒���draw_rect���Ă�
	//draw_rect(agsGS, sRect, lnecol, fcol, fcol, pat_num, mode);
	//return ;
}
}
//	機能		：描画用ﾄﾞﾛｰｺﾝﾃｷｽﾄ切り換え（ロック解除）
//	機能説明	：通常表示用ﾄﾞﾛｰｺﾝﾃｷｽﾄに描画先を切り換える
//				  機能部品用にリージョンをロックを解除する
//				  背景専用としてAPT本体の表示は実行しない
//	返り値		：0 - 正常終了
//	備考		：2000.07.05作成
short GsUnlockDctxBack(AGSWINDOW_SYS *agsGS)
{
	// [NSV3 Porting]: Merged GsUnlockDctxBack
	ASSERT(agsGS != NULL);
/* If two or more locks are done, decrease the counter and return if * 2 or more */
	if ( agsGS->nRgn > 1 ){
		agsGS->nRgn -= 1;
		return( 0 );
	}

if (agsGS-> nRgn <1) {// 00.10.30 K. Konomi no need to transfer
		agsGS->nRgn = 0;
		agsGS->nOffScr = 0;
		return( 0 );
	}
/* OFF If there is no screen indication, release region lock and return */
	if ( agsGS->nOffScr == 0 ){
/* KIMURA 2000/10/06 Restore lock unlock */
		agsGS->nRgn = 0;
		return( 0 );
	}
	agsGS->nRgn    = 0;
	agsGS->nOffScr = 0;
#if 0
	/* 複数ロックされている場合は２以上ならカウンタを減らしてリターン */
	if ( agsGS->nRgn > 1 ){
		agsGS->nRgn -= 1;
		return( 0 );
	}
	if(agsGS->nRgn < 1){		// 00.10.30 K.Konomi 転送する必要なし
		agsGS->nRgn = 0;
		agsGS->nOffScr = 0;
		return( 0 );
	}
	/* OFFスクリーン表示がなければリージョンロックを解除してリターン */
	if ( agsGS->nOffScr == 0 ){
		agsGS->nRgn = 0;
		return( 0 );
	}

	/* 描画設定切り換え */
	agsGS->drwctx = agsGS->drwctxtmp;
	drw_set_context_src(agsGS->drwctx, agsGS->dmap);
	win_set_drw_context(agsGS->win, agsGS->drwctx);
	agsGS->nRgn    = 0;
	agsGS->nOffScr = 0;

	/* 描画設定を戻す */
	agsGS->drwctx = agsGS->drwctxtmp;
	agsGS->dmap   = agsGS->dmaptmp;

	/* 終了処理 */
#endif //0
	return( 0 );
}

static short dup_sub_level = 0;
static short dup_ok;

// 機能		:	ベクトルデータコピー
//
// 返り値	:	コピーしたベクトルデータのポインタ
//				コピーに失敗したらNULLを返す
// 機能説明	:	ベクトルデータをコピーして新たなポインタを作る
disp_item *dup_item( AGSWINDOW_SYS *agsSys, disp_item *item, disp_item *list, short offset_x, short offset_y )
{
/* XXX */
	disp_item  *tmp;
	char *s;
	short sz;

	dup_ok = TRUE;
	tmp = (disp_item  *) malloc( sizeof (disp_item));
	if (tmp == NULL){
		return(NULL);
	}
	memcpy( tmp, item, sizeof(disp_item) );
	switch(item->type){
	case DTEXT:
		//文字列(NULL含む)をコピーする
		sz = item->data.is_str.num_chars;
		s = (char *)malloc(sz + 1 );
		if(!s){
			free(tmp);
			return(NULL);
		}
		tmp->data.is_str = item->data.is_str;
		memcpy( s, item->data.is_str.text, sz+1 );
		tmp->data.is_str.text = s;
		break;
	case LINES:// NSV5:連続直線対応
	case POLY:
		//ポリゴンベースをコピーする
		tmp->data.is_poly = (poly *)malloc(sizeof (poly));
		if(tmp->data.is_poly == NULL){
			dup_ok = FALSE;
			free(tmp);
			return(NULL);
		}
		*tmp->data.is_poly = *item->data.is_poly;

		//ポリゴン頂点をコピーする
		sz = sizeof(point) * item->data.is_poly->num_pts;
		tmp->data.is_poly->pts = (point *)malloc(sz);
		if( tmp->data.is_poly->pts == NULL ){
			free(tmp->data.is_poly);
			free(tmp);
			return(NULL);
		}
		memcpy( tmp->data.is_poly->pts, item->data.is_poly->pts, sz );
		break;
	case RPOLY:
		//ポリゴンベースをコピーする
		tmp->data.is_rpoly = (rpoly *)malloc(sizeof (rpoly));
		if(tmp->data.is_rpoly == NULL){
			dup_ok = FALSE;
			free(tmp);
			return(NULL);
		}
		*tmp->data.is_rpoly = *item->data.is_rpoly;

		//ポリゴン頂点をコピーする
		sz = sizeof(rpoly_pt) * item->data.is_rpoly->num_pts;
		tmp->data.is_rpoly->pts = (rpoly_pt *)malloc(sz);
		if(tmp->data.is_rpoly->pts == NULL){
			free(tmp->data.is_rpoly);
			free(tmp);
			return(NULL);
		}
		memcpy( tmp->data.is_rpoly->pts, item->data.is_rpoly->pts, sz );
		break;
    }
/* now, if any offset, apply it */
	if( offset_x || offset_y ){
		offset_disp( tmp, offset_x, offset_y );
	}
/* now place this in list after (ie on top) of given item (list) */    
	insert( tmp, list );

	/////////////////////////////////////
	//グループ
	if( item->sub_item ){
		dup_sub_level++;
		//再帰呼び出しする
		tmp->sub_item = dup_item( agsSys, item->sub_item, (disp_item  *)NULL, 0, 0 );
		dup_sub_level--;
		if( tmp->sub_item ==  NULL )
			dup_ok = FALSE; /* stop further duplication in this item chain */
    }
	/////////////////////////////////////
	//次の部品
	if( dup_sub_level > 0 ){
		if( dup_ok && item->nxt_item ){
			if( dup_item( agsSys, item->nxt_item, tmp, 0, 0 ) == NULL ){
				tmp->nxt_item = NULL;
				dup_ok = FALSE; /* stop further duplication in this item chain */
			}
		}
	}else{/* clean up if necessary */
		if( !dup_ok ){
			del_item( agsSys, tmp );
			tmp = NULL;
		}
	}
	return( tmp );
}

void ged_free_disp_item(AGSWINDOW_SYS *agsSys,disp_item *list)
{
	del_all(agsSys, list );
}

/* del_all deletes this one and ALL that follow 
						     LINK MUST BE NULL TERMINATED !!!!!!!!!*/
void del_all(AGSWINDOW_SYS *agsSys,disp_item  *x)
{
	disp_item  *tmp;

    while(x)
    {
        tmp = x->nxt_item;      /* save address of next */
        del_item(agsSys, x);
        x = tmp;
    }
}

/* del_item.... removes ONE item (and all its sub items) 
     x points to item to be deleted */
void del_item(AGSWINDOW_SYS *agsSys, disp_item  *x)
{
#ifndef __PANEL__
	AGSWINDOW_SYS *agsSys;
	
	agsSys = GetCurrentAgsSysData();
#endif	// __PANEL__

	ASSERT(x != NULL);

    de_link(x);         /* remove this one from linked list */
    switch (x->type){
        case DTEXT:
	            free(x->data.is_str.text);
	            break;
//KIMURA 98/01/28 BMP対応 start
		case BMP_IMG:
	            free(x->data.is_bmp.fname );
				break;
//KIMURA 98/01/28 BMP対応 end
		case LINES:// NSV5:連続直線対応
        case POLY:
    	        free(x->data.is_poly->pts );
        	    free(x->data.is_poly );
	            break;
        case RPOLY:
	            free(x->data.is_rpoly->pts );
	            free(x->data.is_rpoly );
	            break;
	    case IMAGE:
		        *(agsSys->icon_slot + x->data.is_img - 1) = 0;
		        break;
    }
    if( x->sub_item )
        del_all( agsSys,x->sub_item);
    free(x);            /* and free it */        
}

void de_link(disp_item  *_this)
{
	ASSERT(_this != NULL);

    if(_this->last_item)
        _this->last_item->nxt_item = _this->nxt_item;     /* remove this one from linked list */
    if(_this->nxt_item)
        _this->nxt_item->last_item = _this->last_item;
    _this->last_item = _this->nxt_item = (disp_item  *)NULL;
}

vect_fd *open_vect_file(char *fname,short write_mode)
{
    short mode = R_OK;
    char m[4];
    static vect_fd *vfd;
    struct vect_head *vh;
	char cRamDrv[64];

	TRACE1(("open_vect_file fopen(%s)\n", fname));
    vect_file = fopen( fname, "rb" );        /* open file */

    if(vect_file == NULL) {
/* [性能改善]/ro_fr1でオープンエラーの場合は/ro_fr2でリトライする 2001.05.18 T.SHimizu↓ */
			/* NSV61:V6.11以降/fr1に無ければ/r0でﾄﾗｲする */
			if ( !strncmp( fname, FROM_PATHR1, 7 ) ){
				strcpy( cRamDrv, RAMD_PATH );
				strcat( cRamDrv, &fname[8] );
		        vect_file = fopen( cRamDrv, "rb" );        /* open file */
		        if(vect_file == NULL) {
	                return( NULL );
				}
			} else {
                return( NULL );
			}
/* [性能改善]/ro_fr1でオープンエラーの場合は/ro_fr2でリトライする 2001.05.18 T.SHimizu↑ */
    }

/* file now open, so read header blocks */

    vfd = (vect_fd *)malloc(sizeof(vect_fd));
    if(vfd == NULL)
    {
            fclose(vect_file);
            return( NULL );
    }

    vfd->fd = vect_file;
    vh = &(vfd->vh);          /* set pointer to header block */
	TRACE1(("read vect file header (size=%d, vh=%p)\n",
			sizeof(struct vect_head), vh));
    fread(&vfd->vh,sizeof(struct vect_head),1,vect_file);
	TRACE1(("read vect file header end\n"));
#ifdef CPU_BIGEND
	chg_vect_head( (void *)vh );
	TRACE1(("end change vect file header (size=%d)\n",
		   sizeof(struct vect_head)));
#endif /*CPU_BIGEND*/
#ifdef	_IFE_WIN_VER	//----- ***  by K. Hara (Feb.05.'98) -----
    if(vh->id != VECTOR_FILE_ID && vh->id != VECTOR_FILE_ID2 )
#else //_IFE_WIN_VER
    if(vh->id != VECTOR_FILE_ID2)
#endif//_IFE_WIN_VER	//----- ***  by K. Hara (Feb.05.'98) -----
    {
            fclose(vect_file);
            free(vfd);
            return( NULL );
    }

    vfd->offsets = (long *)malloc(vh->max_index * sizeof(long));
    if(vfd->offsets == NULL)
    {
            fclose(vect_file);
            free(vfd);
            return( NULL );
    }
    fseek ( vect_file, 12, SEEK_SET );
    
    fread(vfd->offsets,sizeof( long ),vh->max_index,vect_file);
#ifdef CPU_BIGEND
	for( short i=0 ; i<vh->max_index ; i++ ){
		IPSSChgEndian32( &vfd->offsets[i] );
	}
#endif /*CPU_BIGEND*/
	TRACE1(("read vect file info (offsets=%d)\n", vfd->offsets[0]));

    return(vfd);
}


vect_fd *ged_open_vect(char *fname, short write_mode)
{
	return( open_vect_file( fname, (write_mode==READ_ONLY)? FALSE: TRUE ) );
}

int	ged_get_disp_item2(AGSWINDOW_SYS *agsSys, disp_item *list, vect_fd *vfd, unsigned short index, rect *oR, rect *nR)
{
	TRACE1(("Go get_vect_file_info\n"));
	if( !get_vect_file_info (agsSys,  vfd, index, oR ) ) {
		return( FALSE );
	}

	TRACE1(("Go get_vect_file (list=%p)\n", list));
	if( !get_vect_file(agsSys,  list, vfd, index, nR ) ) {
		return FALSE;
	}
	TRACE1(("OK get_vect_file\n"));

	return( TRUE );
}

short get_vect_file_info(AGSWINDOW_SYS *agsGS, vect_fd *vfd,unsigned short index,rect *oR)
{
	long    fpos,vect_size = 0L;
	struct  vect_head *vh;
	unsigned short  slot;
	rect    lR;

        if(vfd == NULL)
        {
            ags_error(agsGS, FILE_NOT_OPEN);
            return(FALSE);
        }
    /* get a pointer to in-memory copy of file header */
        vh = &vfd->vh;
        if(index <= 0 || index > vh->max_index)
        {
            ags_error(agsGS, BAD_IMAGE_INDEX);
            return(FALSE);
        }
        slot = index - 1;

    /* ok, read vect from file */

        fpos = vfd->offsets[slot];
        if(fpos == 0l)
        {
#if !defined(_WIN32_WCE) && !defined(_LINUX)
			{
				FILE *fp;
				fp = fopen("temp","a");
				fprintf(fp,"\nFILE_READ_ERROR-Err2 pos:%d slot:%d",fpos,slot);
				fclose(fp);
			}
#endif /*!_LINUX && !_WIN32_WCE */
            ags_error(agsGS, NO_IMAGE);
            return(FALSE);
        }
        vect_file = vfd->fd;
        if(fseek(vect_file,fpos,SEEK_SET))              /* start of this buffer space */
        {
            ags_error(agsGS, FILE_READ_ERROR);
            return(FALSE);
        }
        fread(&vect_size,sizeof( long),1,vect_file);
    fread(&lR,sizeof(rect),1,vect_file);  /* Enclosed rectangle */
#ifdef CPU_BIGEND
	IPSSChgEndian32( &vect_size );
	chg_rect( &lR );
#endif /*CPU_BIGEND*/
    dup_rect(&lR,oR);
    return(TRUE);
}

/* ================================================================== */
/**
*
*    Name: read_vect()
*
*/
#ifdef	_IFE_WIN_VER	//----- ***  by K. Hara (Feb.05.'98) -----
static int read_vect(AGSWINDOW_SYS *agsGS, FILE *fp,disp_item **nxt, short version )
#else //_IFE_WIN_VER
static int read_vect(AGSWINDOW_SYS *agsGS,FILE *fp,disp_item **nxt)
#endif	_IFE_WIN_VER	//----- ***  by K. Hara (Feb.05.'98) -----
{
	short sz;
	char *tmp;
	point *pts;
	rpoly_pt *rpts;
	disp_item *item;
	disp_item_old item_v1;
#ifdef _WIN32_WCE
	size_t readret;
#endif

    ASSERT(fp != NULL);

    item = (disp_item *)malloc(sizeof( disp_item ) );
    if(!item)
    {
        ags_error(agsGS, NO_MEM);
        return( EOF );
    }

#ifdef	_IFE_WIN_VER	//----- ***  by K. Hara (Feb.05.'98) -----
    if ( version == VECTOR_FILE_ID ){
#ifdef _WIN32_WCE
		readret = fread( (void *)&item_v1,sizeof(disp_item_old),1,fp );
#else
#ifdef SH_4
        if ( get_disp_item( (void *)&item_v1,fp ) != 1 ){
			free( item );
			return( EOF );
		}
#else /*SH_4*/
        fread( (void *)&item_v1,sizeof(disp_item_old),1,fp );
#endif /*SH_4*/
#ifdef CPU_BIGEND
#if DEBUGMASK & DEBUG1
		if ( item_v1.pen_width == 6 ){
			 printf( "chg_disp_item (Itemtype=%d)\n",item_v1.pen_width );
		}
#endif /* DEBUGMASK & DEBUG1 */

		chg_disp_item( (void *)&item_v1 );
#endif /*CPU_BIGEND*/
#endif
        memcpy( (void *)item, (void *)&item_v1, sizeof(disp_item) );
        item->fg_color  = item_v1.fg_color;
        item->bg_color  = item_v1.bg_color;
        item->selected  = item_v1.selected;
        item->work      = item_v1.work;
        item->spare     = item_v1.spare;
    }
    else{
#ifdef _WIN32_WCE
		readret = fread( (void *)item,sizeof( disp_item ),1,fp );
#else
#ifdef SH_4
        if ( get_disp_item( (void *)&item_v1,fp ) != 1 ){
			free( item );
			return( EOF );
		}
// KIMURA 2000/05/09 no new parts start
		memcpy( (void *)item, (void *)&item_v1, sizeof(disp_item) );
// KIMURA 2000/05/09 No new parts available end


#else /*SH_4*/
		fread( (void *)item,sizeof( disp_item ),1,fp );
#endif /*SH_4*/
#ifdef CPU_BIGEND
		chg_disp_item( (void *)item );
#endif /*CPU_BIGEND*/
#endif
     }
#else //_IFE_WIN_VER
	fread( (void *)item,sizeof( disp_item ),1,fp );
#endif	_IFE_WIN_VER	//----- ***  by K. Hara (Feb.05.'98) -----

/* Check for an end of file or error */

#ifdef _WIN32_WCE
    if( readret == 0 )
    {
         free( item );
         return( EOF );
    }
#else
    if( feof( fp ) != 0 || ferror( fp ) != 0 )
    {
        free( item );
        return( EOF );
    }
#endif

	*nxt = item;
    switch(item->type)
    {
        case DTEXT:
#ifdef SH_4
                get_item_data( (void *)&item->data,fp );
#else /*SH_4*/
                fread((void *)&item->data,sizeof( union item_data ),1,fp );
#endif /*SH_4*/
#ifdef CPU_BIGEND
                chg_item_data( (void *)&item->data, DTEXT );
#endif /*CPU_BIGEND*/
                sz = item->data.is_str.num_chars;
#ifdef	_IFE_WIN_VER	//----- ***  by T.Shimizu (98/03/17) -----
// Processing when character size is 0
                if ( item->data.is_str.point == 0 ){
                    short size;
                    size = item->bounds.Ymax - item->bounds.Ymin;
                    if ( size <= 0 ) size = 16;
                    item->data.is_str.point = size;
                }
#endif	_IFE_WIN_VER	//----- ***  by T.Shimizu (98/03/17) -----

                tmp = (char *)malloc(sz + 1);
                if (tmp == NULL)
                {
                    free(item);
            ags_error(agsGS, NO_MEM);
            return( EOF );
                }
                fread( (void *)tmp,sz,1,fp );
                item->data.is_str.text = tmp;
                tmp += sz;
                *tmp = (char)NULL;
                break;

case LINES: // NSV 5: Continuous straight line correspondence
        case POLY:
                item->data.is_poly = (poly *)malloc(sizeof(poly));
                if(item->data.is_poly == NULL)
                {
                    free(item);
            ags_error(agsGS, NO_MEM);
            return( EOF );
                }
#ifdef SH_4
                get_poly( (void *)item->data.is_poly,fp );
#else
                fread( (void *)item->data.is_poly,sizeof(poly),1,fp );
#endif /*SH_4*/
#ifdef CPU_BIGEND
                chg_poly( (void *)item->data.is_poly );
#endif /*CPU_BIGEND*/
                sz = sizeof(point) * (item->data.is_poly->num_pts);
                pts = (point *)malloc(sz);
                if(pts == NULL)
                {
                    free(item->data.is_poly);
                    free(item);
                    return( EOF );
                }
                fread( (void *)pts,sz,1,fp );
                item->data.is_poly->pts = pts;
#ifdef CPU_BIGEND
				for( short i=0 ; i<(item->data.is_poly->num_pts) ; i++ ){
					IPSSChgEndian16( &item->data.is_poly->pts[i].X );
					IPSSChgEndian16( &item->data.is_poly->pts[i].Y );
				}
#endif /*CPU_BIGEND*/
                break;
        case RPOLY:
                item->data.is_rpoly = (rpoly *)malloc(sizeof(rpoly));
                if(item->data.is_rpoly == NULL)
                {
                    free(item);
		            return( EOF );
                }
#ifdef SH_4 /* poly and rpoly are structurally the same */
                get_poly( (void *)item->data.is_rpoly,fp );
#else
                fread( (void *)item->data.is_rpoly,sizeof(rpoly),1,fp );
#endif
#ifdef CPU_BIGEND
                chg_rpoly( (void *)item->data.is_rpoly );
#endif /*CPU_BIGEND*/
                sz = sizeof(rpoly_pt) * (item->data.is_rpoly->num_pts);
                rpts = (rpoly_pt *)malloc(sz);
                if(rpts == NULL)
                {
                    free(item->data.is_rpoly);
                    free(item);
            return( EOF );
                }
                fread( (void *)rpts,sz,1,fp );

                item->data.is_rpoly->pts = rpts;
#ifdef CPU_BIGEND
				for( short i=0 ; i<(item->data.is_rpoly->num_pts) ; i++ ){
					chg_rpoly_pt( &item->data.is_rpoly->pts[i] );
				}
#endif /*CPU_BIGEND*/
                break;
    }
    return( 1 );
}

/* ================================================================== */

#ifdef	_IFE_WIN_VER	//----- ***  by K. Hara (Feb.05.'98) -----
static disp_item *read_sub_vect(AGSWINDOW_SYS *agsGS, disp_item **ppItem, short version)
#else //_IFE_WIN_VER
static disp_item *read_sub_vect(AGSWINDOW_SYS *agsGS, disp_item **ppItem)
#endif	_IFE_WIN_VER	//----- ***  by K. Hara (Feb.05.'98) -----
{
/* Read in all items from disk and create linear list */
	disp_item *s_ptr;


#ifdef	_IFE_WIN_VER	//----- ***  by K. Hara (Feb.05.'98) -----
    if( read_vect( agsGS, vect_file ,ppItem, version ) == EOF )
#else //_IFE_WIN_VER
    if( read_vect( agsGS, vect_file ,ppItem ) == EOF )
#endif	_IFE_WIN_VER	//----- ***  by K. Hara (Feb.05.'98) -----
    {
                *ppItem = NULL;
            return(NULL);
    }
    s_ptr = *ppItem;
    if( s_ptr->sub_item)
#ifdef	_IFE_WIN_VER	//----- ***  by K. Hara (Feb.05.'98) -----
        read_sub_vect(agsGS, &s_ptr->sub_item, version);
#else //_IFE_WIN_VER
        read_sub_vect(agsGS, &s_ptr->sub_item);
#endif	_IFE_WIN_VER	//----- ***  by K. Hara (Feb.05.'98) -----
    if( s_ptr->nxt_item)
#ifdef	_IFE_WIN_VER	//----- ***  by K. Hara (Feb.05.'98) -----
        read_sub_vect(agsGS, &s_ptr->nxt_item, version);
#else //_IFE_WIN_VER
        read_sub_vect(agsGS, &s_ptr->nxt_item);
#endif	_IFE_WIN_VER	//----- ***  by K. Hara (Feb.05.'98) -----
    return(s_ptr);
}

short get_vect_file(AGSWINDOW_SYS *agsGS, disp_item *list,vect_fd *vfd,unsigned short index,rect *oR)
{
//#if 0
	disp_item *ptr;                 /* Ptr currently full item */
	disp_item *nxt;                 /* Ptr to item being read */

	long    fpos;
	long    vect_size = 0L;
	struct  vect_head *vh;
	short   slot;
	rect    lR,mR;
	point pt;

    if(vfd == NULL)
    {
        ags_error(agsGS, FILE_NOT_OPEN);
        return(0);
    }

    /* get a pointer to in-memory copy of file header */
    vh = &vfd->vh;
    if(index <= 0 || index > vh->max_index)
    {
        ags_error(agsGS, BAD_IMAGE_INDEX);
        return(0);
    }

    slot = index - 1;

    /* ok, read vect from file */

    fpos = vfd->offsets[slot];
    if(fpos == 0l)
    {
        ags_error(agsGS, NO_IMAGE);
        return(0);
    }

    vect_file = vfd->fd;
    if(fseek(vect_file,fpos,SEEK_SET))   /* start of this buffer space */
    {
#if !defined(_WIN32_WCE) && !defined(_LINUX)
		{
			FILE *fp;
			fp = fopen("temp","a");
			fprintf(fp,"\nFILE_READ_ERROR-Err1 pos:%d slot:%d",fpos,slot);
			fclose(fp);
		}
#endif
        ags_error(agsGS, FILE_READ_ERROR);
        return(0);
    }

    fread(&vect_size,sizeof( long),1,vect_file);
    fread(&lR,sizeof(rect),1,vect_file);  /* Enclosed rectangle */
#ifdef CPU_BIGEND
	IPSSChgEndian32( &vect_size );
	chg_rect( &lR );
#endif /*CPU_BIGEND*/
#ifdef	_IFE_WIN_VER	//----- ***  by K. Hara (Feb.05.'98) -----
	// ｵﾘｼﾞﾅﾙ矩形ｻｲｽﾞを保存する.
	orig_rect = lR;
#endif	_IFE_WIN_VER	//----- ***  by K. Hara (Feb.05.'98) -----

    mR = lR;
    set_pt(&pt,oR->Xmin - lR.Xmin , oR->Ymin - lR.Ymin);
    ptr = list;
#ifdef	_IFE_WIN_VER	//----- ***  by K. Hara (Feb.05.'98) -----
	while( read_vect( agsGS, vect_file, &nxt, vfd->vh.id ) != EOF  && nxt->nxt_item != 0)
#else //_IFE_WIN_VER
	while( read_vect( agsGS, vect_file, &nxt ) != EOF  && nxt->nxt_item != 0)
#endif	_IFE_WIN_VER	//----- ***  by K. Hara (Feb.05.'98) -----
    {
        if( nxt->sub_item)
#ifdef	_IFE_WIN_VER	//----- ***  by K. Hara (Feb.05.'98) -----
            read_sub_vect(agsGS, &nxt->sub_item, vfd->vh.id);
#else //_IFE_WIN_VER
  //とりあえず保留
	       	read_sub_vect(agsGS, &nxt->sub_item);
#endif	_IFE_WIN_VER	//----- ***  by K. Hara (Feb.05.'98) -----
                offset_disp(nxt,pt.X,pt.Y);
        insert(nxt,ptr);        /* make sure item is complete....
                                ..... BEFORE linking it in */
        ptr = nxt;              /* Make current current!! */

    }

    free(nxt);  /* this must be ok by now!!!*/
    return(TRUE);   /* good return */
//#endif //0
}

void close_vect_file(vect_fd *vfd)
{
    fclose(vfd->fd);
    free(vfd->offsets);
    free(vfd);
    vfd = NULL;
}

int ged_close_vect(vect_fd *vfd)
{
	close_vect_file( vfd );
	return( TRUE );
}

//仮想座標矩形の設定
void virtual_rect(AGSWINDOW_SYS *agsGS, rect *r)
{
	ASSERT(agsGS != NULL);

	dup_rect(r, &agsGS->agsUser.virtrect);

	//	現在が仮想座標系ならビューポートを再セットする
	if ( agsGS->agsUser.virtmode == 1 )
		set_virtual(agsGS);
}

//物理座標へ
void set_virtual(AGSWINDOW_SYS *agsGS)
{
	ASSERT(agsGS != NULL);

	agsGS->agsUser.virtmode = 1;

	// OS-9　仮想座標問い合わせ<99/08/05>→仮想座標の考え方は無い
	//	座標系を指定のサイズにする
//	矩形の扱いをWindowsシステムに統一 [Plus '97.07.12]	end

	set_rect(&agsGS->rectView,
			agsGS->agsUser.virtrect.Xmin,
			agsGS->agsUser.virtrect.Ymin,
			agsGS->agsUser.virtrect.Xmax,
			agsGS->agsUser.virtrect.Ymax);
}

int ged_map_disp_item(AGSWINDOW_SYS *agsSys, disp_item *list, rect sR, rect dR)
{
	disp_item *ptr;

    ptr = list->nxt_item;
	sR.Xmax -= sR.Xmin;
	sR.Ymax -= sR.Ymin;
	sR.Xmin = 0;
	sR.Ymin = 0;

	dR.Xmax -= dR.Xmin;
	dR.Ymax -= dR.Ymin;
	dR.Xmin = 0;
	dR.Ymin = 0;
	TRACE1(("Go map_items\n"));
/*KIMURA 2001/12/20 ベクトルデータをメモリ上に保持する start */
//nxt_itemがNULLの場合に対応
    while( (ptr != list)&& ptr )
/*KIMURA 2001/12/20 ベクトルデータをメモリ上に保持する end */
    {
//#ifndef _LINUX
		map_items(agsSys, ptr, sR, dR, 0 );
//#endif
        ptr = ptr->nxt_item;
		TRACE1(("ptr=%p, list=%p\n", ptr, list));
    }
	TRACE1(("OK map_items\n"));

	return( TRUE );
}

void map_disp(disp_item *item,rect src,rect dest)
{
	point pt;
        switch(item->type)
        {
case LINES: // NSV 5: Continuous straight line correspondence
        case POLY:      map_poly ( item->data.is_poly, &src, &dest);
                        break;

        case RPOLY:     map_rpoly ( item->data.is_rpoly, &src, &dest);
                        break;

        case LINE:		pt.X = item->data.is_line.X1;
						pt.Y = item->data.is_line.Y1;
						map_pt( &pt, &src, &dest );
						item->data.is_line.X1 = pt.X;
						item->data.is_line.Y1 = pt.Y;
						pt.X = item->data.is_line.X2;
						pt.Y = item->data.is_line.Y2;
						map_pt( &pt, &src, &dest );
						item->data.is_line.X2 = pt.X;
						item->data.is_line.Y2 = pt.Y;
                        break;
        case OVAL:
        case RECT_:     map_rect(&item->data.is_rect, &src, &dest);
                        break;
        case RRECT:     map_rect(&item->data.is_rrect.r, &src, &dest);
                        break;
        case ARC:       map_rect(&item->data.is_arc.box, &src, &dest);
                        break;
        }
        map_rect(&item->bounds, &src, &dest);
}

void map_items(AGSWINDOW_SYS *agsSys, disp_item *item, rect sR, rect dR, int nDepth)
{
//#if 0
    do{
/* XXX */
    	switch (item->type)
		{
		case ARC:
			map_disp(item,sR,dR);
		    break;
		case RECT_:
			map_disp(item,sR,dR);
	       break;
		case RRECT:
			map_disp(item,sR,dR);
			break;
		case DTEXT:
			map_disp(item,sR,dR);
			break;
		case BMP_IMG:
			map_disp(item,sR,dR);
			break;
		case LINE:
			map_disp(item,sR,dR);
			break;
		case OVAL:
			map_disp(item,sR,dR);
			break;
		case RPOLY:	/* list of bezier curves */
			map_disp(item,sR,dR);
			break;
		case LINES:// NSV5:連続直線対応
		case POLY:
			map_disp(item,sR,dR);
			break;
		case IMAGE:
			map_disp(item,sR,dR);
			break;
		case GRP_HEAD:
			{
				agsSys->in_sub++;
				if( nDepth == 0 ){
					offset_rect( &sR,item->bounds.Xmin,item->bounds.Ymin);
					offset_rect( &dR,item->bounds.Xmin,item->bounds.Ymin);
					map_rect(&item->bounds,&sR,&dR);
					offset_rect( &sR,-item->bounds.Xmin,-item->bounds.Ymin);
					offset_rect( &dR,-item->bounds.Xmin,-item->bounds.Ymin);
				}else{
					map_rect(&item->bounds,&sR,&dR);
				}
				map_items (agsSys, item->sub_item, sR, dR, nDepth+1 );
				agsSys->in_sub--;
			}
			break;
		default:
				break;
		}
		item = item->nxt_item;
    }while(agsSys->in_sub && item != NULL);
//#endif //0
}

/*/////////////////////////////////////////////////////////////////////////////
//
// function: point translation
//
// Function description: Move points horizontally and vertically
//
*/
void offset_pt(point *pt,short dx,short dy)
{
	ASSERT(pt != NULL);
	pt->X += dx;
	pt->Y += dy;
}

/*====================================================================*/
void clear_poly_pts(AGSWINDOW_SYS *agsSys)
{
#ifndef __PANEL__
	AGSWINDOW_SYS *agsSys;

	agsSys = GetCurrentAgsSysData();
#endif	// __PANEL__
    if(agsSys->poly_pts)
        free(agsSys->poly_pts);
    agsSys->poly_pts = NULL;
    agsSys->num_pts = 0;
    agsSys->poly_space = 0;
}

/*====================================================================*/
short add_poly_point(AGSWINDOW_SYS *agsSys, short x,short y)
{
point *pt,*npts;
short i;
#ifndef __PANEL__
	AGSWINDOW_SYS *agsSys;

	agsSys = GetCurrentAgsSysData();
#endif	// __PANEL__

    if(agsSys->poly_space == 0)
    {
		i = agsSys->num_pts + POLY_INC;

		npts = (point *)realloc(agsSys->poly_pts,i * sizeof(point));
	    if(npts == NULL)
		{
		    return(FALSE);
		}
		agsSys->poly_pts = npts;
		agsSys->poly_space = POLY_INC;
    }
    pt = agsSys->poly_pts + agsSys->num_pts;
    pt->X = x;
    pt->Y = y;
    agsSys->num_pts++;
    agsSys->poly_space--;
    return(TRUE);
}

/*====================================================================*/
short add_bezier_pts(AGSWINDOW_SYS *agsSys,poly *ph)
{
point *p,*first;
short i,j,num_points;
short oldx,oldy,px,py;
long x,y;

    num_points = 4;			/* pre condition */
    first = ph->pts;
    oldx = first->X;
    oldy = first->Y;
    add_poly_point(agsSys, oldx,oldy);
    for(i = 1; i < segments; i++)
    {
	x = y = 0x8000L;	/* .5 for rounding at end */
	for(j = 0,p = first; j < num_points; j++,p++)
	{
	    x += (long)p->X * c[i][j];
	    y += (long)p->Y * c[i][j];
	}
	px = (short) (x >> 16);
	py = (short) (y >> 16);

	if(px == oldx && py == oldy)
	    continue;		/* same point */
	if( !add_poly_point(agsSys, px,py))
	    return(FALSE);
	oldx = px;
	oldy = py;
    }
    return(TRUE);
}

/*====================================================================*/
poly * rpoly2poly (AGSWINDOW_SYS *agsSys, rpoly *rp)
{
unsigned short i;
	rpoly_pt *rpp = rp->pts;  /* XXX */
static poly pl;
point pts[4];
#ifndef __PANEL__
	AGSWINDOW_SYS *agsSys;

	agsSys = GetCurrentAgsSysData();
#endif	//__PANEL__

    clear_poly_pts(agsSys);
    pl.pts = pts;
    for(i = 1;  i < rp->num_pts; i++)
    {
	pts[0] = rpp->pt;
	pts[1] = rpp->cpt2;
	rpp++;
	pts[2] = rpp->cpt1;
	pts[3] = rpp->pt;
	if( !add_bezier_pts(agsSys,&pl))
	{
	    clear_poly_pts(agsSys);
	    return(NULL);
	}
    }
    if(rp->closed)
    {
	pts[0] = rpp->pt;	/* last point */
	pts[1] = rpp->cpt2;
	pts[2] = rp->pts->cpt1;	/* first point */
	pts[3] = rp->pts->pt;
	if( !add_bezier_pts(agsSys,&pl))
	{
	    clear_poly_pts(agsSys);
	    return(NULL);
	}
    }
    pl.pts = agsSys->poly_pts;
    pl.num_pts = agsSys->num_pts;
    return(&pl);
}

/*====================================================================*/
/////////////////////////////////////////////////////////////////////////////
/**
* Explanation of draw_items (rendering process of each figure element in VEC file) \ n
* NSV 5: Corresponding to chamfer rectangle \ n
*
* @ param AGSWINDOW_SYS * agsSys I: Genifa handle
* @ param disp_item * item I: figure data structure
*
* @ return nothing \ n
*/
void draw_items(AGSWINDOW_SYS *agsSys, disp_item *item)
{
rect local_virt;
short i;
rect clip_rr;
// KIMURA 98/01/28 New DWG support start
struct g_font *g_font_wk;
short font_number;
rect wk_r;
// KIMURA 98/01/28 New DWG compatible end
#ifndef __PANEL__
	AGSWINDOW_SYS *agsSys;
	agsSys = GetCurrentAgsSysData();
#endif	// __PANEL__

	ASSERT(item != NULL);

	agswindow *window;
    //get_window(agsSys, &window);
	window = &agsSys->agsUser;

    do{
if ( nTestFlg == 1 ){
}
		pen_dash(agsSys, item->pen_pattern);
		pen_join(agsSys, item->pen_join);
		pen_size(agsSys, item->pen_width,item->pen_width);

		switch (item->type)
		{
		case ARC:
		        {
				extern point ags_pie_start;
				extern point ags_pie_end;

//#ifdef _WINGENSK
#ifndef _WINGENSK
/* KIMURA 2000/10/18 min max Reverse rotation prevention start */
				set_rect( &wk_r,
					item->data.is_arc.box.Xmin,
					item->data.is_arc.box.Ymin,
					item->data.is_arc.box.Xmax,
					item->data.is_arc.box.Ymax );
/* KIMURA 2000/10/18 min max Reverse rotation prevention end */
				offset_rect( &wk_r, group_offset.Xmin, group_offset.Ymin );
#endif	/* _WINGENSK */

				    pen_color(agsSys, item->color);
					if(item->data.is_arc.no_pie == TRUE)		/* UE */
					{
/* Wait because arc is SW drawing 2003.03.05 T.Shimizu */
						drw_gdc_sync( agsSys->drwctx );
//#ifdef _WINGENSK
#ifndef _WINGENSK

#ifndef _WIN32_WCE
// Not created yet
						draw_arc(agsSys, &wk_r,
								 item->data.is_arc.bgn,item->data.is_arc.end,
						  item->color,agsREP);
#endif

#else
					    draw_arc(agsSys,&item->data.is_arc.box,
						  item->data.is_arc.bgn,item->data.is_arc.end,
						  item->color,agsREP);
#endif
					}											/* UE */
					else
					{
//#ifdef _WINGENSK
#ifndef _WINGENSK

#ifndef _WIN32_WCE
// Not created yet
					    draw_pie(agsSys, &wk_r,
						  item->data.is_arc.bgn,item->data.is_arc.end,
						  item->color,item->fg_color,item->bg_color,item->fill,
						  agsREP);
#endif

#else
					    draw_pie(agsSys,&item->data.is_arc.box,
						  item->data.is_arc.bgn,item->data.is_arc.end,
						  item->color,item->fg_color,item->bg_color,item->fill,
						  agsREP);
#endif
					}
		    break;
		}
		case RECT_:
//#ifdef _WINGENSK
#ifndef _WINGENSK
/* KIMURA 2000/10/18 min max Reverse rotation prevention start */
				set_rect( &wk_r,
					item->data.is_rect.Xmin,
					item->data.is_rect.Ymin,
					item->data.is_rect.Xmax,
					item->data.is_rect.Ymax );
/* KIMURA 2000/10/18 min max Reverse rotation prevention end */
				offset_rect( &wk_r, group_offset.Xmin, group_offset.Ymin );

                draw_rect(agsSys, &wk_r,item->color,
				    item->fg_color,item->bg_color,item->fill,agsREP);
#else
                draw_rect(agsSys,&item->data.is_rect,item->color,
				    item->fg_color,item->bg_color,item->fill,agsREP);
#endif	/* _WINGENSK */
	    	   break;
		case RRECT:
//#ifdef _WINGENSK
#ifndef _WINGENSK
/* KIMURA 2000/10/18 min max Reverse rotation prevention start */
				set_rect( &wk_r,
					item->data.is_rrect.r.Xmin,
					item->data.is_rrect.r.Ymin,
					item->data.is_rrect.r.Xmax,
					item->data.is_rrect.r.Ymax );
/* KIMURA 2000/10/18 min max Reverse rotation prevention end */
				offset_rect( &wk_r, group_offset.Xmin, group_offset.Ymin );
#endif	/* _WINGENSK */
//#ifdef _WINGENSK
#ifndef _WINGENSK
#ifndef _LINUX
                draw_rrect(agsSys, &wk_r,
						    item->data.is_rrect.x,
						    item->data.is_rrect.y,
						    item->color,
						    item->fg_color,
						    item->bg_color,
						    item->fill,
						    agsREP);
#else /*! OS 9000 Chamfering from NSV 5 */
                draw_rrect(agsSys, &wk_r,
						    item->data.is_rrect.x,item->data.is_rrect.nType,
						    item->color,item->fg_color,item->bg_color,
						    item->fill,agsREP);
#endif /*!_LINUX*/
#else
                draw_rrect(agsSys,&item->data.is_rrect.r,
						    item->data.is_rrect.x,
						    item->data.is_rrect.y,
						    item->color,
						    item->fg_color,
						    item->bg_color,
						    item->fill,
						    agsREP);
#endif
			break;
		case DTEXT:
#ifndef _LINUX/* Consider character display processing */
// KIMURA 98/01/28 New DWG support start
#ifdef _WINGENSK
/* KIMURA 2000/10/18 min max Reverse rotation prevention start */
				set_rect( &wk_r,
					item->bounds.Xmin,
					item->bounds.Ymin,
					item->bounds.Xmax,
					item->bounds.Ymax );
/* KIMURA 2000/10/18 min max Reverse rotation prevention end */
				offset_rect( &wk_r, group_offset.Xmin, group_offset.Ymin );
#endif	/* _WINGENSK */
                pen_color(agsSys, item->color);
                back_color(agsSys, item->bg_color);
#ifdef _WINGENSK
                move_to(agsSys, wk_r.Xmin,wk_r.Ymax);
#else
                move_to(agsSys,item->bounds.Xmin,item->bounds.Ymax);
#endif	/* _WINGENSK */
				textalign(agsSys, ALIGN_BOTTOM);
				textmode(agsSys, item->data.is_str.tmode);/* Uemura */
/*** Search from the list by font number ***/
/*** Load the font and release it if it is found ***/
				g_font_wk  = gfl_search_number( agsSys, item->data.is_str.font_num );
				if( g_font_wk ){
					font_number = load_font(agsSys,  g_font_wk->name );
					set_font( agsSys, font_number );
				}
				draw_jszstring(agsSys, item->data.is_str.text,item->data.is_str.point );
				if( g_font_wk ){
					release_font(agsSys,  font_number );
				}
                set_font(agsSys, 0);    /* Uemura */
// KIMURA 98/01/28 New DWG compatible end
#endif /*!_LINUX*/
				break;

// KIMURA 98/01/28 New DWG support start
		case BMP_IMG:
#ifndef _LINUX /* Image display should not be in .vec file */
// Not created >> 98.09.30 Created by T.Sota for WindowsCE

#ifdef _WINGENSK
/* KIMURA 2000/10/18 min max Reverse rotation prevention start */
				set_rect( &wk_r,
					item->bounds.Xmin,
					item->bounds.Ymin,
					item->bounds.Xmax,
					item->bounds.Ymax );
/* KIMURA 2000/10/18 min max Reverse rotation prevention end */
				offset_rect( &wk_r, group_offset.Xmin, group_offset.Ymin );
#endif	/* _WINGENSK */
//KIMURA
// Cut out only the file name here, current, environment variable, full path
// I have to find the file in order.
// Display symbols if they do not exist
				{
					char drive[_MAX_DRIVE];
					char dir[_MAX_DIR];
					char fname[_MAX_FNAME];
					char ext[_MAX_EXT];

					char pathbuffer[_MAX_PATH];
					char searchfile[_MAX_PATH];
					char envvar[] = "IFE";

#ifndef _WIN32_WCE
//_splitpath (item-> data.is_bmp.fname, drive, dir, fname, ext); // Retrieve file name
//					_makepath( searchfile, "", "", fname, ext );
/* Search the file using the value of the IFE environment variable. */
//					_searchenv( searchfile, envvar, pathbuffer );
#else
					strcpy( pathbuffer, item->data.is_bmp.fname );
					for( i=strlen(pathbuffer)-1; i>0; i-- ){
						if( pathbuffer[i] == '\\' ){
							pathbuffer[i] = 0;
								strcpy(searchfile,&pathbuffer[i+1]);
							break;
						}
					}
					*pathbuffer = '\0';
#endif
					if( *pathbuffer == '\0' ){
/*** Search for current ***/
						strcpy( pathbuffer, item->data.is_bmp.fname );
						try_cur_path( pathbuffer );
/* Existence check */
						if( (access( pathbuffer, 0 )) == -1 ){
/*** Specified full path check ***/
							if( (_access( item->data.is_bmp.fname, 0 )) != -1 ){
								strcpy( pathbuffer, item->data.is_bmp.fname );
							}else{
								*pathbuffer = 0;
							}
						}
					}
if (* pathbuffer! = '\ 0') {/* file exists */
						GetBitMapFileVir(agsSys,  pathbuffer, &wk_r );
} else {/* no file */
		                draw_rect(agsSys, &item->bounds,15, 0, 0, NOFILL,agsREP);
					}
				}
#endif /*!_LINUX*/
				break;
// KIMURA 98/01/28 New DWG compatible end
		case LINE:
                pen_color(agsSys, item->color);
/* Wait because the line is SW drawing */
				drw_gdc_sync( agsSys->drwctx );
//#ifdef _WINGENSK
#ifndef _WINGENSK
                move_to(agsSys, item->data.is_line.X1+group_offset.Xmin,item->data.is_line.Y1+group_offset.Ymin);
                line_to(agsSys, item->data.is_line.X2+group_offset.Xmin,item->data.is_line.Y2+group_offset.Ymin);
#else
                move_to(agsSys,item->data.is_line.X1,item->data.is_line.Y1);
                line_to(agsSys,item->data.is_line.X2,item->data.is_line.Y2);
#endif	/* _WINGENSK */
				break;
		case OVAL:
//#ifdef _WINGENSK
#ifndef _WINGENSK
/* KIMURA 2000/10/18 min max Reverse rotation prevention start */
				set_rect( &wk_r,
					item->data.is_rect.Xmin,
					item->data.is_rect.Ymin,
					item->data.is_rect.Xmax,
					item->data.is_rect.Ymax );
/* KIMURA 2000/10/18 min max Reverse rotation prevention end */
				offset_rect( &wk_r, group_offset.Xmin, group_offset.Ymin );

                draw_oval(agsSys, &wk_r,item->color,
				    item->fg_color,item->bg_color,item->fill,agsREP);
#else
                draw_oval(agsSys,&item->data.is_rect,item->color,
				    item->fg_color,item->bg_color,item->fill,agsREP);
#endif	/* _WINGENSK */
				break;
		case RPOLY:	/* list of bezier curves */
				{
				rpoly *rp = item->data.is_rpoly;
				rpoly_pt *rpp = rp->pts;
				poly pl;
				point pts[4];
				unsigned i;
				poly *plp;
				poly * rpoly2poly (AGSWINDOW_SYS *agsSys, rpoly *rp);

                pen_color(agsSys, item->color);/* UE */

				    pl.pts = pts;
				    if(rp->closed && item->fill != NOFILL)
				    {
						plp = rpoly2poly(agsSys,rp);
						if(plp)
						{
//#ifdef _WINGENSK
#ifndef _WINGENSK
							offset_poly( plp,  group_offset.Xmin, group_offset.Ymin );
						    draw_poly(agsSys, plp,item->color,item->fg_color,item->bg_color,item->fill,agsREP);
#else
						    draw_poly(agsSys,plp,item->color,item->fg_color,item->bg_color,item->fill,agsREP);
#endif	/* _WINGENSK */
						    clear_poly_pts(agsSys);
						}
						break;
				    }
				    for(i = 1;  i < rp->num_pts; i++)
				    {
#ifdef _LINUX /* No Pégier curves: Linear correspondence */
						pts[0] = rpp[i-1].pt;
						pts[1] = rpp[i].pt;
// KIMURA 2000/05/09 start falling on certain parts start
// I will offset it for the time being
						offset_pt(&pts[0], group_offset.Xmin, group_offset.Ymin);
						offset_pt(&pts[1], group_offset.Xmin, group_offset.Ymin);
// KIMURA 2000/05/09 falling on specific parts end
		                move_to(agsSys, pts[0].X, pts[0].Y);
		                line_to(agsSys, pts[1].X, pts[1].Y);
#else /*_LINUX*/
						pts[0] = rpp->pt;
						pts[1] = rpp->cpt2;
						rpp++;
						pts[2] = rpp->cpt1;
						pts[3] = rpp->pt;
#ifdef _WINGENSK
						pl.num_pts = 4;
						offset_poly( &pl,  group_offset.Xmin, group_offset.Ymin );
#endif	/* _WINGENSK */
#ifndef _WIN32_WCE
// Not created yet
						ags_bezier(agsSys, &pl);
#endif
#endif /*_LINUX*/
					}
				    if(rp->closed)
				    {
#ifdef _LINUX /* No Pégier curves: Linear correspondence */
						pts[0] = rpp[i].pt;
						pts[1] = rp->pts[0].pt;
// KIMURA 2000/05/09 start falling on certain parts start
// I will offset it for the time being
						offset_pt(&pts[0], group_offset.Xmin, group_offset.Ymin);
						offset_pt(&pts[1], group_offset.Xmin, group_offset.Ymin);
// KIMURA 2000/05/09 falling on specific parts end
		                move_to(agsSys, pts[0].X, pts[0].Y);
		                line_to(agsSys, pts[1].X, pts[1].Y);
#else /*_LINUX*/
						pts[0] = rpp->pt;
						pts[1] = rpp->cpt2;
						pts[2] = rp->pts->cpt1;
						pts[3] = rp->pts->pt;
#ifdef _WINGENSK
						pl.num_pts = 4;
						offset_poly( &pl,  group_offset.Xmin, group_offset.Ymin );
#endif	/* _WINGENSK */
#ifndef _WIN32_WCE
// Not created yet
						ags_bezier(agsSys, &pl);
#endif
#endif /*_LINUX*/
					}
				}
				nTestFlg = 1;
				break;
		case POLY:
				{		/* make temporary copy of poly */
				poly ph2;
				poly *ph = item->data.is_poly;

				    ph2 = *ph;	/* copy all info about poly */
				    i = ph->num_pts * sizeof(point);
				    ph2.pts = (point *)malloc(i);
				    if(ph2.pts == NULL)
						break;			/* insufficient memory */
				    memcpy(ph2.pts,ph->pts,i);
//#ifdef _WINGENSK
#ifndef _WINGENSK
					offset_poly( &ph2,  group_offset.Xmin, group_offset.Ymin );
#endif	/* _WINGENSK */
/* If it is a continuous straight line of VEC, it is displayed not to close. 2002.03.08 T.Shimizu */
					if( item->fill < 0 ){
					    draw_poly(agsSys, &ph2,(item->color+256),
					                item->fg_color,item->bg_color,item->fill,agsREP);
					}else{
					    draw_poly(agsSys, &ph2,item->color,
							item->fg_color,item->bg_color,item->fill,agsREP);
					}
				    free(ph2.pts);			/* release memory */
				}
		break;
// NSV 5: Continuous linear correspondence
		case LINES:
				{		/* make temporary copy of poly */
				poly ph2;
				poly *ph = item->data.is_poly;

				    ph2 = *ph;	/* copy all info about poly */
				    i = ph->num_pts * sizeof(point);
				    ph2.pts = (point *)malloc(i);
				    if(ph2.pts == NULL)
						break;			/* insufficient memory */
				    memcpy(ph2.pts,ph->pts,i);
//#ifdef _WINGENSK
#ifndef _WINGENSK
					offset_poly( &ph2, group_offset.Xmin, group_offset.Ymin );
#endif	/* _WINGENSK */
				    draw_polyline(agsSys, &ph2, item->color+256, agsREP);
				    free(ph2.pts);			/* release memory */
				}
		break;
		case IMAGE:
#ifndef _LINUX /* Image display should not be in .vec file */
#ifdef _WINGENSK
				wk_r = item->bounds;
				offset_rect( &wk_r, group_offset.Xmin, group_offset.Ymin );
#endif	/* _WINGENSK */
#ifdef _WINGENSK
				get_image_file(agsSys, &wk_r,agsSys->tmp_img,item->data.is_img);
#else
				get_image_file(agsSys,&item->bounds,agsSys->tmp_img,item->data.is_img);
#endif	/* _WINGENSK */
#endif /*!_LINUX*/
				break;
		case GRP_HEAD:
			{
//#ifndef _WINGENSK
#ifdef _WINGENSK
				push_graphics(agsSys);
				local_virt = window->virtrect;	/* current port position */
				offset_rect(&local_virt, -item->bounds.Xmin, -item->bounds.Ymin);
				virtual_rect(agsSys,&local_virt);	/* reset origin */

				clip_rr = agsSys->phy_clip_r;
				phy2vir_rect(agsSys,&clip_rr);
				clip_rect (agsSys,&clip_rr);
				agsSys->in_sub++;
				draw_items (agsSys,item->sub_item );
				agsSys->in_sub--;
				pop_graphics(agsSys);
#else
				push_graphics(agsSys);
				local_virt = group_offset;	/* current port position */

				offset_rect(&group_offset, item->bounds.Xmin, item->bounds.Ymin);

				clip_rr = agsSys->phy_clip_r;
				phy2vir_rect(agsSys, &clip_rr);
				clip_rect (agsSys, &clip_rr);

				agsSys->in_sub++;
				draw_items (agsSys,  item->sub_item );
				agsSys->in_sub--;

				group_offset = local_virt;
				pop_graphics(agsSys);
#endif	/* _WINGENSK */
			}
				break;
		default:
				break;
		}
		item = item->nxt_item;
    }while(agsSys->in_sub && item != NULL);
}



//���̂܂܋�̎����őΉ�
int ged_draw_disp_item(AGSWINDOW_SYS *agsSys, disp_item *list, rect *oR)
{
	extern disp_item	*vect_list;

		vect_list = list;
		disp_vect( agsSys,oR );

		return( TRUE );
}

/*/////////////////////////////////////////////////////////////////////////////
//
// Function: Convert physical rectangle to virtual rectangle
//
// Function description: Convert a physical rectangle to a virtual rectangle
//
*/
void phy2vir_rect(AGSWINDOW_SYS *agsGS, rect *r)
{

	ASSERT((agsGS != NULL) && (r != NULL));

	map_rect(r, &agsGS->agsUser.localrect,
						&agsGS->agsUser.virtrect);
}

/////////////////////////////////////////////////////////////////////////////
/**
* Description of disp_vect (VEC file data drawing process) \ n
* Draw VEC file from disp_item structure \ n
*
* @ param AGSWINDOW_SYS * agsSys I: Genifa handle
* @ param rect * r I: circumscribed rectangle of VEC data
*
* @ return nothing \ n
*/
void disp_vect(AGSWINDOW_SYS *agsSys, rect *r)
{
	disp_item *ptr;
#ifndef	_IFE_WIN_VER	//----- ***  by K. Hara (Feb.05.'98) -----
	rect vr ;
#endif	_IFE_WIN_VER	//----- ***  by K. Hara (Feb.05.'98) -----
#ifndef __PANEL__
	AGSWINDOW_SYS *agsSys;
#endif	// __PANEL__

	agswindow *window;

#ifndef __PANEL__
	agsSys = GetCurrentAgsSysData();
#endif	// __PANEL__
/* XXX */
#ifndef _LINUX
    get_window(agsSys, &window);	/* get window address for all to use */
#else /*!_LINUX*/
	window = &agsSys->agsUser;
#endif /*!_LINUX*/

#ifndef	_IFE_WIN_VER	//----- ***  by K. Hara (Feb.05.'98) -----
	set_rect(&vr,0,0,639,479);
	push_graphics(agsSys);
	virtual_rect(agsSys,&vr);
	set_virtual(agsSys);
#endif	_IFE_WIN_VER	//----- ***  by K. Hara (Feb.05.'98) -----
    agsSys->clip_r = agsSys->phy_clip_r = window->cliprect;
    phy2vir_rect(agsSys, &agsSys->clip_r);
    ptr = vect_list->nxt_item;
    while(ptr != vect_list)
    {
            draw_items(agsSys, ptr);
                ptr = ptr->nxt_item;
    }
#ifndef	_IFE_WIN_VER	//----- ***  by K. Hara (Feb.05.'98) -----
    pop_graphics(agsSys);
#endif	_IFE_WIN_VER	//----- ***  by K. Hara (Feb.05.'98) -----
} /* End of function disp_vect */


//ローカル座標系へ
void set_local(AGSWINDOW_SYS *agsGS)
{
	ASSERT(agsGS != NULL);

	agsGS->agsUser.virtmode = 0;
	set_rect(&agsGS->rectView,
			agsGS->agsUser.localorigin.X,
			agsGS->agsUser.localorigin.Y,
			agsGS->agsUser.localorigin.X + agsGS->rectClient.Xmax-1,
			agsGS->agsUser.localorigin.Y + agsGS->rectClient.Ymax-1);
}


void dup_rect(rect *sr, rect *dr)
{
	*dr = *sr;
}


u_int32 get_uc_font_size( ULONG nFontPoint, WORD wFontStyle, UNIFONT Font, u_int32& attrib )
{
	u_int32 nWidthPre = 0;
	u_int32 nHeightPre = 0;
	u_int32 nWidthBack = 0;
	u_int32 nHeightBack = 0;
	// ビット計算ワーク用
	u_int32	work = 0;
	u_int32	work1 = 0;
	u_int32	work2 = 0;
//=================================================
	//[NSV3 Porting]: temp change for FONT
//==============================================
#ifdef _LINUX
  	switch( ext_txt_get_unifont_type( Font ) ){
		// ラスタフォント
	case EXT_TXT_GUT_RASTER:
		/*  フォントサイズ取得 */
		switch((nFontPoint&0x7f00)>>8)
		{
		case 1:
			attrib = EXT_TXT_M1_WIDTH;	/* 0x00000000 */
			break;
		case 2:
			attrib = EXT_TXT_M2_WIDTH;	/* 0x00010000 */
			break;
		case 3:
			attrib = EXT_TXT_M3_WIDTH;	/* 0x00020000 */
			break;
		case 4:
			attrib = EXT_TXT_M4_WIDTH;	/* 0x00040000 */
			break;
		case 8:
		    attrib = EXT_TXT_M8_WIDTH;	/* 0x00080000 */
			break;
		}
		switch(nFontPoint&0x00ff)
		{
		case 1:
			attrib |=	EXT_TXT_M1_HEIGHT; /* 0x00000000 */
			break;
		case 2:
			attrib |= EXT_TXT_M2_HEIGHT; /* 0x00000001 */
			break;
		case 3:
			attrib |= EXT_TXT_M3_HEIGHT; /* 0x00000002 */
			break;
		case 4:
			attrib |= EXT_TXT_M4_HEIGHT; /* 0x00000004 */
			break;
		case 8:
			attrib |= EXT_TXT_M8_HEIGHT; /* 0x00000008 */
			break;
		}
		break;

  		// 不明なフォントもしくはフォントハンドルがNULL(この処理にしておく。)
	default:
	// 7セグフォントおよびスケーラブルフォント
	case EXT_TXT_GUT_ARPHIC_MOBILE:
	case EXT_TXT_GUT_7SEG:
  	// 2007.07.03 ゴシック数字
  	case EXT_TXT_GUT_NUM_RASTER:
#endif
  		nWidthPre = ( nFontPoint & 0x7f00 ) >> 8;
		nHeightPre = ( nFontPoint & 0x00ff );
		
		nWidthBack = ( wFontStyle & 0xE000 ) >> 13;
		nHeightBack = ( wFontStyle & 0x1C00 ) >> 10;
		
		work = ( nHeightPre ) | ( nHeightBack << 7 );
  		work1 = ( ( nWidthPre << 16 ) | ( nWidthBack << 23 ) );
  		attrib = ( work | work1 );
//=================================================
//[NSV3 Porting]: temp change for FONT
//==============================================
#ifdef _LINUX				//[NSV3 Porting]: temp change for FONT
		break;
  	}
#endif
	return attrib;
}
static void resize_rect_unicode_ext( HDC /*dc*/, RECT *r, PSTR_LINEINFO pStrLineInfo,
 LPTSTR szText, TEXTATTRIBUTE *ta, UNIFONT font )
{
	short count		= 0;
	short pos		= 0;
	short lines		= 0;
	short i			= 0;
	short len		= 0;
	short nflg		= 0;
	long width		= 0;
	long height		= 0;
	long strheight	= 0;
	long char_width = 0;
	
	LPTSTR	szOrgTextPtr = szText;
	// [NSV3 Porting]: 9425 to calculate correct number of lines
//	for(int i = 0; szOrgTextPtr[i] != '\0'; i++){
//		if(szOrgTextPtr[i] == '\r'){
//			szOrgTextPtr[i] = '\n';	// [NSV3 Porting]: 154 value of number of characters to be displayed corrected
//		}
//	}
	u_int32	attrib = 0;
	error_code ErrorCode = 0;

	// フォントの拡大率を取得
	get_uc_font_size( ta->nFontPoint, ta->wFontStyle, font, attrib );
  
  	// 1文字描画して高さと幅を取得
	size_t nstrsize = 1;

	// todo 3. 文字列コピー処理を削除
	GFX_DIMEN str_width = 0;
	GFX_DIMEN str_height = 0;
//=================================================
//[NSV3 Porting]: temp change (for EXTFONT lib)
//=================================================
#ifndef _LINUX
	ErrorCode = ext_txt_get_string_boundingbox( szOrgTextPtr, &nstrsize, (UNIFONT)font,
														&str_width, &str_height );
#else
	ErrorCode = ext_txt_get_string_boundingbox( szOrgTextPtr, &nstrsize, NULL, attrib, (UNIFONT)font,
														&str_width, &str_height, NULL );
#endif
	pStrLineInfo->nStrWidth =str_width;
	pStrLineInfo->nStrHeight = str_height;

	/* 行数のカウントと各行の文字数のカウント */
	count = lines = 0;
	pStrLineInfo->line[0].nLen=0;					/* NULLの場合文字数０               */
	for( i=0; *szText != '\0'; szText++ ){
		/* 改行コード確認 */
//======================================================================
// NSV3 Porting: for linux, line feed and carriage return are different
//======================================================================
#ifdef _LINUX
		if( *szText == '\n' || *szText == '\r'){
#else
				if( *szText == '\n'){
#endif
			/* 最大行を超えたら処理しない			*/
			pStrLineInfo->line[lines].nCount=count;	/* 半角で計算した場合のバイト数保持 */
			pStrLineInfo->line[lines].nLen=i;		/* 文字数を保持                     */
			if(lines>=(MAX_STR_LINE-1)) continue;	/* 00.11.28 add by nakata			*/
			lines ++;								/* 行数をカウントアップ             */
			i=0;									/* 文字数カウンタクリア             */
			count = 0;								/* 半角の場合のバイト数クリア       */
			*szText = '\0';
			if ( *(szText+1) == 0x000A ){			/* 0x0A飛ばし                       */
				szText++;
			}
			continue;
		} else {
			i++;									/* 文字数カウントアップ             */
		}
		/* Latin1コードを考慮する 2002.01.20 T.Shimizu */
		/* 8ﾎﾟｲﾝﾄﾌｫﾝﾄ(nflg=1)は全て半角とする          */
		if ( (*szText == 0xF8F0) ||
				((*szText >= 0xFF61) && (*szText <= 0xFF9F)) ||
				 (nflg == 1)                                 ){
				count++;	/* 半角 */
		}
		/* システム言語により範囲が異なる */
		else{
			if ( wincmn->getpnSysLangType() == 0 ){	/*** 日本語 ***/
				/* FontDataに半角しか無いものは半角とする */
				if ((*szText <  0x00A0) ){							/* 半角データ*/
#ifdef __FONT_CHECK__ /* NSV4では修正しないが将来対応するかもしれない */
					(*szText == 0x00B4) || (*szText == 0x00A8)  ||	/* [´],[¨] */
			 		(*szText == 0x00B1) || (*szText == 0x00D7)  ||	/* [±],[×] */
			 		(*szText == 0x00F7) || (*szText == 0x00B0)  ||	/* [÷],[°] */
		 			(*szText == 0x00A7) ){							/* [§] */
#endif
					count++;	/* 半角 */
				} else {
					count+=2;	/* 全角 */
				}
			} else {								/*** 英語 ***/
				/* APT20-289 システム言語が英語でSJISコードがあるとずれる 2002.02.05 T.Shimizu */
				if ( *szText <= 0x00FF ){	/* Latin1は半角 */
					count++;
				} else {
					count+=2;		/* 全角文字 */
				}
			}
		}
		
	}
	/* 最終行の情報（１行の場合はその行）を設定する */
	if( count != 0 ){
		pStrLineInfo->line[lines].nCount=count;	/* 半角で計算した場合のバイト数保持 */
		pStrLineInfo->line[lines].nLen=i;		/* 文字数を保持 */
		lines++;
	}
	pStrLineInfo->lines=lines;					/* 行数を保存 */

	/* 文字列描画矩形の幅と高さ算出 */
	width = r->right - r->left;		/* 描画範囲の幅   */
	height = r->bottom - r->top;	/* 描画範囲の高さ */

	/* 文字列の高さを確認 (行数分の高さ) */
	strheight = pStrLineInfo->nStrHeight * lines;

	/* 描画用位置の補正（縦方向） */
	if(ta->nVPosition == GS_TEXT_POSITION_CENTER){
		/* 既存データ位置が変化する可能性があるのでそのままにしておく 2002.03.28 */
		/* 修正時はDrawCaptionExのクリップ補正と合わせて考慮必要 */
		r->bottom = r->bottom - ((height - strheight) / 2);
	}else if (ta->nVPosition == GS_TEXT_POSITION_TOP){
		r->bottom = r->bottom - (height - strheight);
	}

	/* 行単位描画用位置の補正 */
	for(i=0;i<lines;i++){
		pStrLineInfo->line[i].r.right = r->right;
		pStrLineInfo->line[i].r.bottom = r->bottom - (lines-i-1)*pStrLineInfo->nStrHeight;
				
		/* APT20-303 オフセットを考慮する 2002.02.08 T.Shimizu(S) */
		if ( ta->nHOffset > width ){
			ta->nHOffset = 0;
		}

		// ベクタフォントの描画サイズ計算
	   	size_t nLen = ( size_t )pStrLineInfo->line[i].nLen;
		GFX_DIMEN string_width = 0;
		GFX_DIMEN string_height = 0;
		
		// todo 1.	2007.07.12 [APT06-083]
		switch( ext_txt_get_unifont_type( font ) ){ 
		case EXT_TXT_GUT_RASTER:
//=================================================
//[NSV3 Porting]: temp change (for EXTFONT lib)
//=================================================
#ifndef _LINUX				//[NSV3 Porting]: temp change (for EXTFONT lib)
			ErrorCode = ext_txt_get_string_boundingbox( szOrgTextPtr, &nLen, (UNIFONT)font,
														&string_width, &string_height );
#else
			ErrorCode = ext_txt_get_string_boundingbox( szOrgTextPtr, &nLen, NULL, attrib, (UNIFONT)font,
														&string_width, &string_height, NULL );
#endif
			nLen = ( size_t )pStrLineInfo->line[i].nLen;
			break;
		default:
		case EXT_TXT_GUT_ARPHIC_MOBILE:
		case EXT_TXT_GUT_7SEG:
		case EXT_TXT_GUT_NUM_RASTER:
//=================================================
//[NSV3 Porting]: temp change (for EXTFONT lib)
//=================================================
#ifndef _LINUX				//[NSV3 Porting]: temp change (for EXTFONT lib)
			ErrorCode = ext_txt_get_string_boundingbox( szOrgTextPtr, &nLen, (UNIFONT)font,
														&string_width, &string_height );
#else
			ErrorCode = ext_txt_get_string_boundingbox( szOrgTextPtr, &nLen, NULL, attrib, (UNIFONT)font,
														&string_width, &string_height, /*&( pStrLineInfo->line[i].pre_rasterized_id )*/ NULL );
#endif
			nLen = ( size_t )pStrLineInfo->line[i].nLen;
			break;
		}

		if(ta->nHPosition == GS_TEXT_POSITION_CENTER){
		/* APT20-218 中央寄せ時のまるめ誤差補正 2002.03.05 T.Shimizu */
			pStrLineInfo->line[i].r.left = r->left + ( ( ( width + 1 ) - ( long )string_width ) / 2 );
			pStrLineInfo->line[i].r.left += ta->nHOffset;
		} else if(ta->nHPosition == GS_TEXT_POSITION_RIGHT)	{
		/* 右寄せの時に空きが２ﾄﾞｯﾄある→１ﾄﾞｯﾄ補正する 2000.12.15 */
			pStrLineInfo->line[i].r.left = r->left + (width - ( long )string_width) + 1;
			pStrLineInfo->line[i].r.left += ta->nHOffset;
		} else {
		/* 左寄せの時に縁取り線に重なる→１ﾄﾞｯﾄ補正する 2000.12.15 */
			pStrLineInfo->line[i].r.left = r->left + 1;
			pStrLineInfo->line[i].r.left += ta->nHOffset;
		}
		
		// todo 2. 次の描画する文字までポインタを進める。
		// 最終行は進める必要がないのでポインタを進めない。
		if( i < lines - 1 ){
			szOrgTextPtr +=( nLen + 1 );		/* 長さ＋0x0D */
			if ( *( szOrgTextPtr ) == 0x000A ){
				szOrgTextPtr += 1;	/* あれば0x0A分進める */
			}
		}
	}
}


short draw_caption_unicode_font(AGSWINDOW_SYS *agsGS, rect *r, TEXTATTRIBUTE *ta, UNIFONT font, LPTSTR szTextWprm)
{
	error_code ec = 0;
	
	if(agsGS == NULL || r == NULL || ta == NULL || szTextWprm == NULL)
	{
		assert(0);
		return 0;
	}
	
	// 改行コードをNULL変換するためワーク領域を使用 2000.04.08
	TCHAR		szTextW[1024+1] = {0};
	_tcscpy( szTextW, szTextWprm );

	///NSV6_DB5916 描画領域の高さ,幅が0以下の場合ｸﾘｯﾌﾟがかからない(描画する必要がないため抜ける)
	if( ( r->Xmax - r->Xmin <= 0 ) || ( r->Ymax - r->Ymin <= 0 ) ){
		return 0;
	}

	/* APT20-303 ここではオフセット処理しない 2002.02.08 T.Shimizu(S) */
	/* resize_rect_unicodeでオフセット処理する                        */
	rect rClip;
	set_rect( &rClip, r->Xmin, r->Ymin,	r->Xmax, r->Ymax );
	
	/* 左側が縁取り線の重なる場合があるのでクリップ範囲を補正する 2000.12.15 */
	rClip.Xmin += 1;

	RECT rBox;
	rBox.left   = rClip.Xmin;
	rBox.top    = rClip.Ymin;
	rBox.right  = rClip.Xmax;
	rBox.bottom = rClip.Ymax;
	
	/* 既存クリップと合せた領域をクリッピングする */
	/* 重なっていなければなにも描かない */
	rect rorg;
	rect rnew;
	get_clip_rect( agsGS, &rorg );

	// 下の補正を行うと文字描画時に外接矩形の右側１ドットが表示されなくなる
	// 現在、NS-Dでは右側１ドット表示されていないが本体ランはVer1から表示さ
	// れていたため、現在は補正なし 2002.03.05 T.Shimizu
	//	rClip.Xmax -= 1;
	
	/* クリップ範囲を設定する (現在のクリップ範囲外なら描かない) */
	if( incept_rect( &rorg, &rClip, &rnew ) == 0 ){
		return 0;
	}
	clip_rect(agsGS, &rnew);
	
	/* APT20-303 パラメータにオフセットを追加 2002.02.08 T.Shimizu */
	// todo 3.	2007.07.12 [APT06-083] 全てライブラリからの計算に変更
	HDC hDC;							//これは使われていない
	STR_LINEINFO	StrLineInfo ;//= {0}; [NSV3 Porting]: Build error
	resize_rect_unicode_ext( hDC, &rBox, &StrLineInfo, szTextW, ta, font );

	GFX_PIXEL 	exptbl[2] = {0,15};	/* Pixel expansion table */
	short		nTrans = 7;			/* 文字表示ライブラリ修正まで 1999/12/28～ */
	Trans_Flag = false;
#ifdef _LINUX
	if ( ta->bBackColor >= 0  ){			/* 背景色有り */
		if ( ta->bBackColor == nTrans ) nTrans = 0;
		if ( ta->bFontColor == nTrans ) nTrans = 15;
		/* 256以上なら15（白）にする */
		if( ta->bBackColor <= 255 ){
			exptbl[0] = agsGS->pix[ta->bBackColor];
		}else{
			exptbl[0] = agsGS->pix[15];
		}
		exptbl[1] = agsGS->pix[ta->bFontColor];
		// NSV3 Porting: 7 The seg font sets the background color to transparent.
		if( !IS_7SEGFONT( font ) ){
			Trans_Color = agsGS->pix[nTrans];
		}else{
			Trans_Color =  agsGS->pix[ta->bBackColor];
		}

		/* NSV3 Porting: Set the mixing mode to BLT_MIX_SXD when inverted color is specified */
		if( agsGS->str_blt_mix == agsXOR ){
#ifndef _LINUX


			if( !IS_7SEGFONT( font ) ){
				ec = drw_set_context_expmix( agsGS->drwctx, BLT_MIX_SXD );
			}else{
				ec = drw_set_context_cpymix( agsGS->drwctx, BLT_MIX_SXD );
			}

drw_gdc_sync (agsGS-> drwctx); /* wait for XOR when displaying characters */
#endif
		}else{
#ifndef _LINUX
			
			if( !IS_7SEGFONT( font ) ){
				ec = drw_set_context_expmix( agsGS->drwctx, BLT_MIX_REPLACE );
			}else{
				ec = drw_set_context_cpymix( agsGS->drwctx, BLT_MIX_RWT );
			}
#endif
			
			agsGS->drwctx().SetBackground(Trans_Color);
			if( !IS_7SEGFONT( font ) ){

			}else{
				Trans_Flag = true;
			}
		}
	} else {
		if ( ta->bFontColor == nTrans ) nTrans = 15;
		exptbl[0] = agsGS->pix[nTrans];
		exptbl[1] = agsGS->pix[ta->bFontColor];
		//NSV3 Porting :Taken background color when there is no back color set
		agsGS->drwctx().SetBackground(exptbl[0]);
		Trans_Color = exptbl[0];
		Trans_Flag = true;
	}
#ifndef _LINUX
	agsGS->drwctx().SetBackground(exptbl[0]);
#endif
	agsGS->drwctx().SetForeground(exptbl[1]);
#else
	/* 背景色の透明化処理 */
	/* TXT_FONTのハンドルを特定する方法がないので固定 */
	if ( ta->bBackColor >= 0  ){			/* 背景色有り */
		if ( ta->bBackColor == nTrans ) nTrans = 0;
		if ( ta->bFontColor == nTrans ) nTrans = 15;
		/* 256以上なら15（白）にする */
		if( ta->bBackColor <= 255 ){
			exptbl[0] = agsGS->pix[ta->bBackColor];
		}else{
			exptbl[0] = agsGS->pix[15];
		}
		exptbl[1] = agsGS->pix[ta->bFontColor];
		ec=drw_set_context_exptbl( agsGS->drwctx, 2, exptbl);
	
		// todo 4. 7セグフォントは背景色を透明色とする。
		if( !IS_7SEGFONT( font ) ){
			ec = drw_set_context_trans( agsGS->drwctx, agsGS->pix[nTrans] );
		}else{
			ec = drw_set_context_trans( agsGS->drwctx, agsGS->pix[ta->bBackColor] );
		}
		/* NSV51:反転色指定時はﾐｷｼﾝｸﾞﾓｰﾄﾞをBLT_MIX_SXDにする */
#ifdef _LINUX
		if( false ) {
#else
		if( agsGS->str_blt_mix == agsXOR ){
#endif
			// todo 4.
			if( !IS_7SEGFONT( font ) ){
				ec = drw_set_context_expmix( agsGS->drwctx, BLT_MIX_SXD );
			}else{
				ec = drw_set_context_cpymix( agsGS->drwctx, BLT_MIX_SXD );
			}
			drw_gdc_sync( agsGS->drwctx );	/* XORで文字表示時は待ち合わせする */
		}else{
			// todo 4.
			if( !IS_7SEGFONT( font ) ){
				ec = drw_set_context_expmix( agsGS->drwctx, BLT_MIX_REPLACE );
			}else{
				ec = drw_set_context_cpymix( agsGS->drwctx, BLT_MIX_RWT );
			}
		}
	}else{		/* 背景色透明 */
		if ( ta->bFontColor == nTrans ) nTrans = 15;
		exptbl[0] = agsGS->pix[nTrans];
		exptbl[1] = agsGS->pix[ta->bFontColor];
		ec=drw_set_context_exptbl( agsGS->drwctx, 2, exptbl);
		ec=drw_set_context_trans(agsGS->drwctx,exptbl[0]);
		
		if( !IS_7SEGFONT( font ) ){
			ec = drw_set_context_expmix( agsGS->drwctx, BLT_MIX_RWT );
		}else{
			ec = drw_set_context_cpymix( agsGS->drwctx, BLT_MIX_RWT );
		}
	}
#endif

	/* 行数分の文字列表示 */
	short npos=0;
	// todo 1.	2007.04.04 フォントの倍率を取得
	u_int32 attrib = 0; 
	get_uc_font_size( ta->nFontPoint, ta->wFontStyle, font, attrib );
	
	for (short ny=0;ny<StrLineInfo.lines;ny++) {
		/* １行分の文字列長取得 */
		size_t txtlen = StrLineInfo.line[ny].nLen/*ULONG_MAX*/;

		/* リージョンのロック */
//		win_lock_region(agsGS->win, rBox.left, rBox.top,
//			 				rBox.right-rBox.left, rBox.bottom-rBox.top);

		TCHAR	szPassWord[32];
		const TCHAR* szTmp;
		if ( agsGS->nPassWord == 0 ){
			/* 通常表示 */
			szTmp = &szTextW[npos];
		}
		else{
			/* ﾊﾟｽﾜｰﾄﾞ用[*]表示（入力中は最後がｱﾝﾀﾞｽｺｱ） 2000.05.16 */
			short	i;
			for ( i=0 ; szTextW[npos+i] ; i++ ){
				/* V5DB_5474:ｶｰｿﾙ改善対策したので'_'描画は不要となった */
				szPassWord[i] = '*';
			}
			szPassWord[i] = '\0';
			szTmp = szPassWord;
		}
//=================================================
//[NSV3 Porting]: temp change (for EXTFONT lib)
//=================================================
#ifndef _LINUX			//[NSV3 Porting]: temp change for EXTFONT
		ec=ext_txt_draw_wcs( agsGS->drwctx(), szTmp,  &txtlen,
							(size_t)StrLineInfo.line[ny].r.left, (size_t)StrLineInfo.line[ny].r.bottom, /*2, exptbl,*/
							(UNIFONT)font, agsGS->win );
#else
		GFX_DIMEN   gWidth = 0;
		ec=ext_txt_draw_wcs(&gWidth, agsGS, szTmp,  &txtlen,				//[NSV3 Porting]
							(size_t)StrLineInfo.line[ny].r.left, (size_t)StrLineInfo.line[ny].r.bottom, NULL, /*2, exptbl,*/
							attrib, // <-幅と高さの倍数を指定（１倍：０）
							//(7セグ、スケーラブルはビット0～9=フォントの高さ, ビット16～25=フォントの幅)
							(UNIFONT)font, /*agsGS->win*/ NULL, StrLineInfo.line[ny].pre_rasterized_id );		//[NSV3 Porting]: TBD
#endif
		/* リージョンのロック解除 */
//		win_unlock_region(agsGS->win);

		/* 改行位置(0x0D:0x0A分進める)を求める */
		npos += (StrLineInfo.line[ny].nLen+1);		/* 長さ＋0x0D */
		if ( szTextW[npos] == 0x000A ) npos += 1;	/* あれば0x0A */
	}

#if 0
	// ミキシングモードを元に戻す
	if( !IS_7SEGFONT( font ) ){
		ec = drw_set_context_expmix( agsGS->drwctx, BLT_MIX_REPLACE );
	}else{
		// 7セグフォント
		ec = drw_set_context_cpymix( agsGS->drwctx, BLT_MIX_REPLACE );
	}
#endif
	agsGS->nPassWord = 0;

	/* 元のクリップ状態に戻す */
	clip_rect( agsGS, &rorg );
	return 1;
}

////このまま空の実装で対応
/*short GetMemBitMapVir2(AGSWINDOW_SYS *agsGS, void *pData, rect *r) //Moved to run_dummy.cpp
{
	return 0;
}*/

void end_paint(AGSWINDOW_SYS *agsGS)
{
	if(agsGS == NULL)
	{
		return;
	}

    if ( agsGS->ulGetDCCount > 1 )
	{
    	agsGS->ulGetDCCount--;
        return;
    }

	push_graphics( agsGS );						//	現在の情報を保存

   	agsGS->ulGetDCCount--;
   	assert(agsGS->ulGetDCCount == 0);

	/* push_graphicsしたメモリを開放 */
	agswindowLIST *p;
	for ( ; ; )
	{
		if ( agsGS->pagsList == NULL )
			break;
		p = agsGS->pagsList;
		agsGS->pagsList = p->agsLast;
		free(p);
	}
//====================================================
// [NSV3 Porting]
// deleted the GC values while ending the paint
//====================================================
#ifdef _LINUX
	using xw::Display;
	using xw::Window;

	Display& display = Display::GetDefault();
	Window win = Display::GetDefault().DefRootWindow();

	display.FreeDrawGC(agsGS->_drwctx.getDrawable().GetDisplay(),agsGS->_drwctx.get());
	display.FreeDrawGC(agsGS->drwctxoff.getDrawable().GetDisplay(),agsGS->drwctxoff.get());
#endif		
	delete agsGS;

}

//	機能		：矩形の平行移動
//	機能説明	：矩形を指定量縦横に移動する
void offset_rect(rect *r,short dx,short dy)
{
	ASSERT(r != NULL);

	r->Xmin += dx;
	r->Xmax += dx;
	r->Ymin += dy;
	r->Ymax += dy;
}

void map_rect(rect *r, rect *src, rect *dest)
{
	point ptt;

	ASSERT(r != NULL);

	set_pt(&ptt, r->Xmin, r->Ymin);
	map_pt(&ptt, src, dest);
	r->Xmin = ptt.X;
	r->Ymin = ptt.Y;
	set_pt(&ptt, r->Xmax , r->Ymax);
	map_pt(&ptt, src, dest);
	r->Xmax = ptt.X;
	r->Ymax = ptt.Y;
}

short shift_rect(rect *dstR,short dx,short dy,rect *oR,rect *pR)
{
	return 0;
}


//	色・パターンのpush,pop																														
//	１スタックのみ															
void PushPopEl(AGSWINDOW_SYS *agsGS, short sMode)
{
	static short sDrawing;
	static short sPen;
	static short sPat;
	static short sPenDash;

	ASSERT(agsGS != NULL);
	
	if ( sMode == 0 )		/*	PUSH		*/
	{
		sPen     = agsGS->agsUser.dash_mode;
		sPenDash = agsGS->agsUser.pendash;
		sDrawing = agsGS->agsUser.penmode;
		sPat     = agsGS->agsUser.pattern_mode;
	}
	else					/*	POP			*/
	{
		agsGS->agsUser.pattern_mode = sPat;
		agsGS->agsUser.dash_mode    = sPen;
		agsGS->agsUser.pendash      = sPenDash;
		pen_color(agsGS, agsGS->agsUser.fcol);
		back_color(agsGS, agsGS->agsUser.bcol);
		drawing_mode(agsGS, sDrawing);
	}
}

//	機能		：外部変数に現在のポジションをセットする
//	機能説明	：現在未使用
void GenifaGetCurentPosition(AGSWINDOW_SYS *agsGS)
{

}

//	機能		：ハッチパターン設定
void HatchPatternSet(AGSWINDOW_SYS *agsGS, WORD wColor, WORD wBack, short nPattern)
{
	if ( nPattern )
		pen_color(agsGS, wColor);
	else
		pen_color(agsGS, wBack);
	return;
}

//	機能		：ペンの背景色設定
//	機能説明	：OS-9ではパターンができないので設定不要
void back_color(AGSWINDOW_SYS *agsGS, short color)
{
	/* OS-9では描画パターンの設定ができないので背景色設定無し<99/08/05> */
	return;
}


void ags_error(AGSWINDOW_SYS *agsGS, DWORD wErrNum)
{
#if 0
	if ( agsGS != NULL ){
		agsGS->wLastErr = wErrNum;
	}
#endif
}

void vir2phy_rect(AGSWINDOW_SYS *agsGS, rect *r)
{
	ASSERT((agsGS != NULL) && (r != NULL));

	map_rect(r, &agsGS->agsUser.virtrect,
						&agsGS->agsUser.localrect);
}

void map_pt(point *p,rect *from, rect *to)
{
	using std::max;
	long sdx,sdy,ddx,ddy;
	long tox,toy,fox,foy;

	ASSERT(to != NULL);
	ASSERT(from != NULL);
	ASSERT(p != NULL);

	tox = to->Xmax - to->Xmin;
	toy = to->Ymax - to->Ymin;
	fox = from->Xmax - from->Xmin;
	foy = from->Ymax - from->Ymin;
	if ( toy > 0 )
	{
		if ( foy > 0 )
		{
			sdy = foy;
			ddy = toy;
			p->Y = (short)(((long)(p->Y - from->Ymin) * ddy + (sdy>>1) ) 
										/ sdy + to->Ymin);
		}
		else
		{
			sdy = max( (long)1, -(foy) );
			ddy = toy;
			p->Y = (short)(to->Ymin - (((long)(p->Y - from->Ymin) * ddy - (sdy>>1) ) 
										/ sdy));
		}
	}
	else
	{
		if ( foy > 0 )
		{
			sdy = foy;
			ddy = max( (long)1, toy );
			p->Y = (short)(((long)(p->Y - from->Ymin) * ddy - (sdy>>1) ) 
										/ sdy + to->Ymin);
		}
		else
		{
			sdy = max( (long)1, -(foy) );
			ddy = max( (long)1, toy );
			p->Y = (short)(to->Ymin - (((long)(p->Y - from->Ymin) * ddy + (sdy>>1) ) 
										/ sdy));
		}
	}
	if ( tox > 0 )
	{
		if ( fox > 0 )
		{
			sdx = fox;
			ddx = tox;
			p->X = (short)(((long)(p->X - from->Xmin) * ddx + (sdx>>1) ) 
										/ sdx + to->Xmin);
		}
		else
		{
			sdx = max( (long)1, -(fox) );
			ddx = tox;
			p->X = (short)(to->Xmin - (((long)(p->X - from->Xmin) * ddx - (sdx>>1) ) 
										/ sdx));
		}
	}
	else
	{
		if ( fox > 0 )
		{
			sdx = fox;
			ddx = max( (long)1, tox );
			p->X = (short)(((long)(p->X - from->Xmin) * ddx - (sdx>>1) ) 
										/ sdx + to->Xmin);
		}
		else
		{
			sdx = max( (long)1, -(fox) );
			ddx = max( (long)1, tox );
			p->X = (short)(to->Xmin - (((long)(p->X - from->Xmin) * ddx + (sdx>>1) ) 
										/ sdx));
		}
	}
}

void set_pt(point *pt, short x, short y)
{
	ASSERT(pt != NULL);
	pt->X = x;
	pt->Y = y;
}


//	機能		：ペンの色設定
//	機能説明	：
void PenColorSet(AGSWINDOW_SYS *agsGS, DWORD wColor)
{
	DWORD 			wNewColor;
	short			color = (short)wColor;
	//unsigned long			color = (unsigned long)wColor;
	
	ASSERT(agsGS != NULL);

	/* 範囲外の色 */
    /*  ２５６色対応 '98.01.19 清水 15->255 */
	/* [SAKAUE_2000_09_10 253→255変更] */
	if ( color > 255 || color < 0 ){
		color = 15;		/* 範囲外の色は全て白に統一 */
	}

/* トラップ [Plus '97.08.26]	start */
	if ( agsGS->ulGetDCCount == 0 )
	{
		//ags_error(agsGS, NO_BEGINPAINT);
		//return;
	}
/*	トラップ [Plus '97.08.26]	end */
	
	wNewColor = ColorChange(agsGS, wColor);
	agsGS->agsUser.fcol = color;
	
	/* NSV5:色の値を取り直す */
	//drw_set_context_pix( agsGS->drwctx, agsGS->pix[color] );
	agsGS->drwctx().SetForeground( agsGS->pix[color] );

	return;
}

//	機能		：色番号取得
//	機能説明	：元は色番号よりＲＧＢを取得する処理
//				  OS9では色番号を返す
//	返り値		：色番号
DWORD ColorChange(AGSWINDOW_SYS *agsGS, WORD nColor)
{
	/* OS-9版ではそのまま番号を返す */
	return((DWORD)nColor);
}

void offset_disp(disp_item *item,short dx,short dy)
{
	ASSERT(item != NULL);

        switch(item->type)
        {
		case LINES:// NSV5:連続直線対応
        case POLY:      offset_poly ( item->data.is_poly, dx, dy);
                        break;

        case RPOLY:     offset_rpoly ( item->data.is_rpoly, dx, dy);
                        break;

        case LINE:      item->data.is_line.X1 += dx;
                        item->data.is_line.Y1 += dy;
                        item->data.is_line.X2 += dx;
                        item->data.is_line.Y2 += dy;
                        break;
        case OVAL:
        case RECT_:      offset_rect(&item->data.is_rect, dx, dy);
                        break;
        case RRECT:     offset_rect(&item->data.is_rrect.r, dx, dy);
                        break;
        case ARC:       offset_rect(&item->data.is_arc.box, dx, dy);
                        break;

        }
        offset_rect(&item->bounds,dx,dy);
}

/* inserts this 'this' in list on top of 'here' */
void insert(disp_item  *_this,disp_item  *here)
{

	ASSERT(_this != NULL);

    if (here)
    {
        _this->nxt_item = here->nxt_item;
        here->nxt_item = _this;
        _this->last_item = here;
        if(_this->nxt_item)
            _this->nxt_item->last_item = _this;
    }
    else
    {
        _this->nxt_item = NULL;
        _this->last_item = NULL;
    }   
	TRACE1(("insert  this(nxt=%p, last=%p)  here(nxt=%p, last=%p)\n",
			_this->nxt_item, _this->last_item,
			here->nxt_item, here->last_item));
}

static void offset_rpoly (rpoly *ph,short dx,short dy)
{
rpoly_pt *rp;

        for(rp = ph->pts; rp < ph->pts+ph->num_pts; rp++)
        {
            rp->pt.X += dx; rp->pt.Y += dy;
            rp->cpt1.X += dx; rp->cpt1.Y += dy;
            rp->cpt2.X += dx; rp->cpt2.Y += dy;
        }
        offset_rect(&ph->bounds,dx,dy);
}

// MODULE   : jistojms
// ABSTRACT : JISからシフトJISへ変換
// FUNCTION : none
// NOTE     : 
// RETURN   : シフトJIS
// CREATE   : 98-09-28    普家浩文
// UPDATE   : none
static WORD jistojms(WORD c)
{
		unsigned short h, l;

        h = (c >> 8) & 0xff;
        l = c & 0xff;
        if (h < 0x21 || h > 0x7e || l < 0x21 || l > 0x7e)
                return 0;
        if (h & 0x01)    /* first byte is odd */
                if (l <= 0x5f)
                        l += 0x1f;
                else
                        l += 0x20;
        else
                l += 0x7e;
        h = ((h - 0x21) >> 1) + 0x81;
        if (h > 0x9f)
                h += 0x40;
        return (h << 8) | l;
}

//	機能		：２つの矩形が交わる部分の矩形情報設定
//	機能説明	：指定した２つの矩形が交わる部分に相当する座標を矩形構造体に設定する
//	返り値		：TRUE  - ２つの矩形は交わる
//				  FALSE - ２つの矩形は交わらない
//	備考		：
BOOL IntersectRect(
	RECT	*d,		// 結果の矩形情報
	RECT	*s1,	// 矩形１の情報
	RECT	*s2		// 矩形２の情報
){
	if ( s1->right  < s2->left || s1->left > s2->right ||
		 s1->bottom < s2->top  || s1->top  > s2->bottom )
		return(FALSE);			// 重なっていない
	d->left   = max(s1->left,s2->left);
	d->top    = max(s1->top,s2->top);
	d->right  = min(s1->right,s2->right);
	d->bottom = min(s1->bottom,s2->bottom);
	return(TRUE);				// 重なっている
}

//このまま空の実装で対応
int DispPixel16Dmap(AGSWINDOW_SYS *agsGS, GFX_DMAP *dmap, rect *r)
{
	return 0;
}

//パラメータで渡されるRGB色を透過色として保持する\n
//DispPixel16Dmap関数でDMAP描画時に指定された透過色を非表示にする\n
//ビットマップが使用されていないので、空の実装で対応
void SetTransRGB(AGSWINDOW_SYS *agsGS, GFX_RGB rgbTrans)
{
	return;
}

//RGB色指定の透過色設定を解除する\n
//DispPixel16Dmap関数でDMAP描画時に指定された透過色を非表示にしないようにする\n
//ビットマップが使用されていないので、空の実装で対応
void ResetTransRGB(AGSWINDOW_SYS *agsGS)
{
	return;
}

void attach_rect_in_rect(rect frame,rect *r)
{
	int type;
	int i;
	rect d;
	short width,height;
	/* 0 左上 Xmin Ymin */
	/* 1 右上 Xmax Ymin */
	/* 2 左下 Xmin Ymax */
	/* 3 右下 Xmax Ymax */
	union_rect( &frame, r, &d );
	if( ( frame.Xmin == d.Xmin ) &&
		( frame.Ymin == d.Ymin ) &&
		( frame.Xmax == d.Xmax ) &&
		( frame.Ymax == d.Ymax ) ){
		return; /* 元々矩形の中なので調整必要なし */
	}
	width = r->Xmax - r->Xmin + 1;
	height = r->Ymax - r->Ymin + 1;

	if( d.Xmin < frame.Xmin ){
		r->Xmin = frame.Xmin;
		r->Xmax = frame.Xmin + width - 1;
	}
	if( d.Xmax > frame.Xmax ){
		r->Xmin = frame.Xmax - width + 1;
		r->Xmax = frame.Xmax;
	}
	if( d.Ymin < frame.Ymin ){
		r->Ymin = frame.Ymin;
		r->Ymax = frame.Ymin + height - 1;
	}
	if( d.Ymax > frame.Ymax ){
		r->Ymin = frame.Ymax - height + 1;
		r->Ymax = frame.Ymax;
	}
}

//	機能		：２つの矩形の外接矩形取得
//	機能説明	：２つの矩形を含む最小矩形を求める
void union_rect(rect *s1,rect *s2, rect *d)
{

	ASSERT((s1 != NULL) && (s2 != NULL) && (d != NULL));

	d->Xmin = min(s1->Xmin,s2->Xmin);
	d->Ymin = min(s1->Ymin,s2->Ymin);
	d->Xmax = max(s1->Xmax,s2->Xmax);
	d->Ymax = max(s1->Ymax,s2->Ymax);
}


/**	文字列の描画に必要な矩形のサイズを取得します
	@param	drwstring		[in]	描画するUnicode文字列
	@param	char_len		[in]	文字列の長さ
	@param	unifont			[in]	描画に使用するフォントのハンドル
	@param	string_width	[out]	矩形の幅をここに得ます。
	@param	string_height	[out]	矩形の高さをここに得ます。
*/
//error_code ext_txt_get_string_boundingbox(
//	const WCHAR* _drwstring,
//	size_t* char_len,
//	UNIFONT unifont,
//	GFX_DIMEN* string_width,
//	GFX_DIMEN* string_height
//	)
//{
//	//8ビット文字に変換（プロトタイプなのでASCII文字のみ出力）
//	std::basic_string<char> drwstring;
//	drwstring.resize( *char_len );
//	std::copy( _drwstring, (_drwstring + *char_len), drwstring.begin() );
//
//	//文字列に外接する矩形のサイズを取得
//	unifont.TextExtents( drwstring.c_str(), drwstring.size(), (int*)string_width, (int*)string_height );
//	*string_height = 15;	//[NSV3 Porting]: TBD:: To be removed once EXT_TXT font library is supported
//	return 0;
//}


/**	文字列を描画します
	@param	ret_width		[out]	描画された幅がここに返ります
	@param	drwctx			[in]	描画の対象とする描画コンテキスト
	@param	drwstring		[in]	描画するUnicode文字列
	@param	char_len		[in]	文字列の長さ
	@param	dstx			[in]	描画開始位置の左下隅のx座標
		（※ MAUIの txt_draw_mbs 関数ではベースラインの左端のy座標だが、<!--
		-->拡張テキストAPIにはベースラインの概念がないため、<!--
		-->左下隅の座標のx座標として扱う）
	@param	dsty			[in]	描画開始位置の左下隅のy座標（※ dstxの注を参照）
	@param	pad_array		[in]	パディング情報
	@param	attrib			[in]	フォント拡大率。詳細はparse_zoom_attribute関数の記述を参照
	@param	unifont			[in]	描画に使用するフォントのハンドル
	@param	win				[in]	描画対象のウィンドウ
	@param	prerasterize_id	[in]	ext_txt_get_string_boundingbox で得た情報も<!--
								-->利用して高速にラスタライズする場合、<!--
								-->ext_txt_get_string_boundingbox が<!--
								-->pre_rasterized_id に返した値を渡す。<!--
								-->渡すべき値がないときには0を渡す。
*/
//error_code ext_txt_draw_wcs(			//[NSV3 Porting]: temp change for EXTFONT
//	xw::GC& drwctx,
//	const WCHAR *_drwstring,
//	size_t *char_len,
//	GFX_POS dstx,
//	GFX_POS dsty,
//	UNIFONT unifont,
//	xw::Window win
//	)
//{
//	//8ビット文字に変換（プロトタイプなのでASCII文字のみ出力）
//	std::basic_string<char> drwstring;
//	drwstring.resize( *char_len );
//	std::copy( _drwstring, (_drwstring + *char_len), drwstring.begin() );
//
//	assert(drwctx.getDrawable() == win);
//	DEBUG_ONLY(printf("ext_txt_draw_wcs: %s\n", drwstring.c_str()));
////	DEBUG_ONLY(drwctx.getDrawable().Dump());
////	DEBUG_ONLY(drwctx.Dump());
//
//	//�������`��
//	drwctx.DrawText16( dstx, dsty, unifont, _drwstring, drwstring.size() );
//}


//[NSV3 Porting]: to swap
void _SWAP_(void *src, int n)
{
	char *src_ = (char*)src;

	for(int i=0;i<n/2;i++){
		char *temp = src_[n-i-1];
		src_[n-i-1] = src_[i];
		src_[i] = temp;
	}
}

//=======================================
//[NSV3 Porting]: to draw point on screen
//=======================================
void DrawPointWithColor(void* agswin, int x, int y, unsigned long color){
	AGSWINDOW_SYS* agsWin = (AGSWINDOW_SYS*)agswin;
	agsWin->drwctx().DrawPointWithColor(x, y, color);
}

#define COLOR_SHIFT(color) (((color&0xFF0000)>>19)<<10) | (((color&0xFF00)>>11)<<5) | ((color&0xFF)>>3)
//==================================================================
// [NSV3 Porting] <reshifting for a particular condition is added>
//==================================================================
#ifdef _LINUX
inline unsigned int COLOR_RESHIFT(unsigned int color) {
	if (color == 0x7FFF)
		{ return 0xFFFFFF;}
	else
		{return ((color&0x7C00)<<9) | ((color&0x3E0)<<6) | ((color&0x1F)<<3);}
}
#else
#define COLOR_RESHIFT(color) (((color&0x7C00)<<9) | ((color&0x3E0)<<6) | ((color&0x1F)<<<3))
#endif/*_LINUX*/
// [NSV3 Porting]: Draw 7-segment font using pixmap

void DrawPixmap(void* agswin, int x, int y, u_int32 **color, unsigned int X_WIDTH, unsigned int Y_HEIGHT){
	//FILE *fp = fopen("pixmap_logs.txt","a");

	unsigned long star_time,stop;
	star_time = current_timestamp();
	unsigned long foreground=GetForeground(agswin);
	AGSWINDOW_SYS* agsWin = (AGSWINDOW_SYS*)agswin;
	xw::Drawable& drawable = agsWin->drwctx().getDrawable();
	GC gc = agsWin->drwctx().get();
	int xx = 0;
	int Xtemp=x; 
	int Ytemp = y;
	int scrn = DefaultScreen(drawable.GetDisplay());
//=======================================================================
//NSV3 porting : changes for 7 seg display buffer 
//=======================================================================
//	int width = DisplayWidth(drawable.GetDisplay(),scrn);
    int width =2500;
	int height = DisplayHeight(drawable.GetDisplay(),scrn);
	//printf("width = %d, height = %d \n",width, height);

	int temp_width = X_WIDTH;
	int temp_height = Y_HEIGHT;
	unsigned long clr1, clr2;
	unsigned long TransClr1,TransClr2;
//	XImage *xImg = XGetImage(drawable.GetDisplay(),drawable.get(),
//			                 0,0,width,width,0xffffffff,ZPixmap);
//    int ii = 0;
//    int jj_temp = 0;
    if (x < 0) {
    	//temp_width = X_WIDTH - abs(x);
    	x = 0;
    }
   // else if (x >= width) return;
    if (y < 0) {
    	//temp_height = Y_HEIGHT - abs(y);
    	y = 0;
    }
    //else if (y >= height) return;

    /* data linked to image, 4 bytes per pixel */
    char *data = calloc(width*height, 4);
    /* image itself */
    XImage *xImg = XCreateImage(drawable.GetDisplay(),
    							DefaultVisual(drawable.GetDisplay(), scrn),
								DefaultDepth(drawable.GetDisplay(), scrn),
								ZPixmap, 0, data,
								width,
								height, 32, 0);

	if(Trans_Flag)
	{
		XSetFunction(drawable.GetDisplay(),gc,GXand);
	    TransClr1 = (COLOR_RESHIFT(Trans_Color&0x0000FFFF));
	    TransClr2 = (COLOR_RESHIFT((Trans_Color&0xFFFF0000) >> 16)) ;
	for (int ii = 0; ii<temp_height; ii++) {
		xx = x;
		if(y+ii < height)
		{
			for (int jj = 0; jj<temp_width; jj+=1) {
				if(xx < width)
				{
						clr1 = (COLOR_RESHIFT(color[ii][jj]&0x0000FFFF));
						clr2 = (COLOR_RESHIFT((color[ii][jj]&0xFFFF0000) >> 16)) ;
#ifdef _LINUX
						if(clr1 != TransClr1)
							XPutPixel(xImg, xx++, y+ii, 0);
						else
							XPutPixel(xImg, xx++, y+ii, 0xffffffff);

						if(clr2 != TransClr2)
							XPutPixel(xImg, xx++, y+ii, 0);
						else
							XPutPixel(xImg, xx++, y+ii, 0xffffffff);
#else
						if(color[ii][jj] == Trans_Color)
						{
							XPutPixel(xImg, xx++, y+ii, 0xffffffff);
							XPutPixel(xImg, xx++, y+ii, 0xffffffff);
						}
						else
						{
							XPutPixel(xImg, xx++, y+ii, 0);
							XPutPixel(xImg, xx++, y+ii, 0);
						}
#endif
					}
				}
			}
		}
		XPutImage(drawable.GetDisplay(),drawable.get(),gc,xImg,x,y,Xtemp,Ytemp,2*(temp_width),temp_height);


		for (int ii = 0; ii<temp_height; ii++) {
			xx = x;
			if(y+ii < height)
			{
				for (int jj = 0; jj<temp_width; jj+=1) {
					if(xx < width)
					{
						clr1 = (COLOR_RESHIFT(color[ii][jj]&0x0000FFFF));
						clr2 = (COLOR_RESHIFT((color[ii][jj]&0xFFFF0000) >> 16)) ;
#ifdef _LINUX
						if(clr1 != TransClr1)
							XPutPixel(xImg, xx++, y+ii, clr1);
						else
							XPutPixel(xImg, xx++, y+ii, 0);

						if(clr2 != TransClr2)
							XPutPixel(xImg, xx++, y+ii, clr2);
						else
							XPutPixel(xImg, xx++, y+ii, 0);
#else
						if(color[ii][jj] == Trans_Color)
						{
							XPutPixel(xImg, xx++, y+ii, 0);
							XPutPixel(xImg, xx++, y+ii, 0);
						}
						else
						{
							XPutPixel(xImg, xx++, y+ii, clr1);
							XPutPixel(xImg, xx++, y+ii, clr2);
						}
#endif
					}
				}
			}
		}
		XSetFunction(drawable.GetDisplay(),gc,GXor);
		XPutImage(drawable.GetDisplay(),drawable.get(),gc,xImg,x,y,Xtemp,Ytemp,2*(temp_width),temp_height);
		XSetFunction(drawable.GetDisplay(),gc,GXcopy);
	}
	else{
		for (int ii = 0; ii<temp_height; ii++) {
			xx = x;
			if(y+ii < height)
			{
				for (int jj = 0; jj<temp_width; jj+=1) {
					if(xx < width)
					{
					//printf("X = %d, Y = %d \n",Xtemp, y+ii);
					XPutPixel(xImg, xx++, y+ii, COLOR_RESHIFT(color[ii][jj]&0x0000FFFF));

					//printf("X = %d, Y = %d \n",Xtemp, y+ii);
					XPutPixel(xImg, xx++, y+ii, COLOR_RESHIFT((color[ii][jj]&0xFFFF0000) >> 16));
					}
				}
			}
		}
		XPutImage(drawable.GetDisplay(),drawable.get(),gc,xImg,x,y,Xtemp,Ytemp,2*temp_width,temp_height);
	}
#ifndef _LINUX
	XPutImage(drawable.GetDisplay(),drawable.get(),gc,xImg,x,y,Xtemp,Ytemp,2*temp_width,temp_height);
	if((agsWin->nOffScr == 1) && (agsWin->do_offscreen == 1))
		XCopyArea(drawable.GetDisplay(),drawable.get(),agsWin->win.get(),gc,x,y,2*X_WIDTH,Y_HEIGHT,x,y);
#endif;
	XDestroyImage(xImg);
	//fprintf(fp,"%u\n",current_timestamp() - star_time);

//	fclose(fp);

}
void DrawPoint(void* agswin, void* XPoints_dmy, int npoint){
	AGSWINDOW_SYS* agsWin = (AGSWINDOW_SYS*)agswin;
	agsWin->drwctx().DrawPoint(XPoints_dmy, npoint);
}

unsigned long GetForeground(void* agswin)
{
	AGSWINDOW_SYS* agsWin = (AGSWINDOW_SYS*)agswin;
	unsigned long foreground = 0;
	agsWin->drwctx().GetForeground(&foreground);
	return foreground;
}

unsigned long GetBackground(void* agswin)
{
	AGSWINDOW_SYS* agsWin = (AGSWINDOW_SYS*)agswin;
	unsigned long background = 0;
	agsWin->drwctx().GetBackground(&background);
	return background;
}

#ifdef _LINUX
/****************************************************/
/* FlushDisplay()				  		    	*/
/* Added for flushing the display*/
/* @Parameters :									*/
/* @note Date(2019.10.16) [NSV3]					*/
/****************************************************/
void FlushDisplay(void)
{
	using xw::Display;
	Display& display = Display::GetDefault();
	XFlush(display.get());
}
/****************************************************/
/* DefineCursor(bool IsCursor)				  		    	*/
/* Depends upon USB Mouse connection status the mouse*/
/* Mouse cursor pointer is changed					*/
/* @Parameters :									*/
/*  IsCursor -> true  (Mouse is connected)			*/
/*   			false (Mouse disconnected)			*/
/* @note Date(2019.07.10) [NSV3]					*/
/****************************************************/
void DefineCursor(bool IsCursor)
{
	using xw::Display;
	using xw::Window;

	Display& display = Display::GetDefault();
	Window win = Display::GetDefault().DefRootWindow();

	if(!IsCursor){
		display.CreatePixmapCursor();
		display.DefineCursor();
		display.FreeCursorPixmap();
	}
	else{
		display.CreateFontCursor();
		display.DefineCursor();
	}
	display.DestroyFontCursor();
}
#endif /* _LINUX */

#ifdef _LINUX
/****************************************************/
/* GetWinDimension				  		    	*/
/* Function gets the window dimension			*/
/* @Parameters :									*/
/*  	win -> window							*/
/* @Return 											*/	
/*      rect -> Window Dimension					*/		
/* @note Date(2019.07.10) [NSV3]					*/
/****************************************************/
rect GetWinDimension(xw::Window win)
{
	xw::Rect rectR;
	rect r;
	win.GetRect(rectR);
	r.Xmin = rectR.x;
	r.Xmax = rectR.x + rectR.width;
	r.Ymin = rectR.y;
	r.Ymax = rectR.y + rectR.height;
	return r;
}
#endif /* _LINUX */

