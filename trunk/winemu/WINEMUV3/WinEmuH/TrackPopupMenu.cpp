// @(h) TrackPopupMenu.c
//
//		K.Konomi 00.10.19 Touch 音サポート
//      KIMURA 2000/09/04 ポップアップ項目のバッファサイズ32->64
//      KIMURA 2000/09/04 ポップアップ項目の文字列に漢字が入っていると幅が異常
//
//===========================================================================
// Intacore for OS-9
// Windows-NT emulate function module.
// Auther: K. Hara (Aug.12.'99)
//===========================================================================
// TrackPopupMenu 
//	The function displays a shortcut menu at the specified location and 
//	tracks the selection of items on the menu. 
//	The shortcut menu can appear anywhere on the screen. 
//===========================================================================
/*KIMURA 2000/10/02 HMLアイコン（チェック付きリスト）が機能しない*/
#include "runv3commoninclude.h"
#include <sys/stat.h>
#ifdef DMALLOC
#include "dmalloc.h"
#endif

// 2004-06-01	データログの読み出しのポップアップ高速化

#define POP_MEMU_HEIGHT
#define POP_MENU_CLASSNAME	"PopMenuClass"
#define POP_MEMU_CAP_H		24
#define POP_MEMU_CAP_W		8
#define POP_MENU_TOP_OFF	8
// 2004-05-28	少ないので増やす32→1024
#define MAX_POPUP_MENU		1024						//	ポップアップ項目最大数

// SRC:スクロールボタン追加 2001.08.01 ↓
#define CNT_DISP_MENU		10
#define SZ_SCROLL_BUTTON	30

#define	BORDER_COLOR		7			// 外形枠の色（全般）
#define	POPMENU_COLOR		7			// ポップアップメニュー色
#define	LT_COLOR			15			// 立体枠左上色
#define	RB_COLOR			0			// 立体枠右下色
#define	FILL_PATTERN		0			// 塗込みパーターン（全般）
#define	ARROW_COLOR			0			// 矢印の表示色
#define	SCR_UP				0			// スクロールアップ
#define	SCR_DOWN			1			// スクロールダウン

// 2004-06-01	データログの読み出しのポップアップ高速化
#define	SCR_UP5P			2			// 5ページスクロールアップ
#define	SCR_DOWN5P			3			// 5ページスクロールダウン

enum {
	UPARROW,
	DOWNARROW,
	DOUBLEUPARROW,
	DOUBLEDOWNARROW,
// 2004-06-01	データログの読み出しのポップアップ高速化
	DOUBLEUPARROW5P,
	DOUBLEDOWNARROW5P,
};
// SRC:スクロールボタン追加 2001.08.01 ↑

// ==========================================================================
//	関数宣言
// ==========================================================================
extern void WINAPI IPSSDrawCaptionMes(void *pHandle, HWND hWnd, AGSWINDOW_SYS *agsGS, RECT *r, IPSS_CAPTION *pCaption, TCHAR *pszString );

// ==========================================================================
//	変数宣言
// ==========================================================================
extern COMMON_DATA 		*wincmn;			// OS-9専用共通データモジュール
extern PPANEL_RUN_GLOBAL    pprgGlobalData;		//	アプリケーション共通外部変数

/** ……
@Todo 1. ピリピリ暫定対策 2000.11.24
*/
// todo 1
static short nDownPosX;
static short nDownPosY;
// todo 1

/****************************************************************************/
/* メニュー表示用構造体	NSV5												*/
/****************************************************************************/
typedef struct _POPUP_MENU_HANDLE		///< Ver5新規定義
{
	short nPopMenuColor;				///< ポップアップメニュー文字色(0-255)
	short nPopMenuSize ;				///< ポップアップメニューフォントサイ(0x8101,0x8102,0x8201,0x8202,0x8303,0x8404,0x8808)
	short nPopMenuBack ;				///< ポップアップメニュー背景色(0-255)
	short nPopupMenuSeparate ;			///< ポップアップメニュー区切り線表示(0:表示しない/1:表示する)
	
	short nMaxDispMenu ;				///< ポップアップ項目最大数(1～10)
	short nStrHeight ;					///< ポップアップ文字高さ(1=24,2=48,3=72,4=96,8=192)
	short nStrWidth ;					///< ポップアップ文字幅(1=8,2=16,3=24,4=32,8=64)
	
} POPUP_MENU_HANDLE, *PPOPUP_MENU_HANDLE;
static POPUP_MENU_HANDLE	hMenuInfo;	///< メニュー表示情報定義

short GetPopMenuColor() { return hMenuInfo.nPopMenuColor; }
short GetPopMenuSize() { return hMenuInfo.nPopMenuSize; }
short GetPopMenuBack() { return hMenuInfo.nPopMenuBack; }
short GetPopMenuSeparate() { return hMenuInfo.nPopupMenuSeparate; }

short GetMaxDispMenu() { return hMenuInfo.nMaxDispMenu; }
void  SetMaxDispMenu(short nMaxDispMenu) { hMenuInfo.nMaxDispMenu=nMaxDispMenu; }
short GetStrHeight() { return hMenuInfo.nStrHeight; }
void  SetStrHeight(short nStrHeight) { hMenuInfo.nStrHeight=nStrHeight; }
short GetStrWidth() { return hMenuInfo.nStrWidth; }

/****************************************************************************/
/* メニューアイテム用構造体													*/
/****************************************************************************/
typedef struct _POPUP_MENU_ITEM       /* rcl */
{
	UINT 	uIDItem;
/*KIMURA 2000/10/02 HMLアイコン（チェック付きリスト）が機能しない start*/
	UINT uPopupFlags;
/*KIMURA 2000/10/02 HMLアイコン（チェック付きリスト）が機能しない end*/
//KIMURA 2000/09/04 ポップアップ項目のバッファサイズ32->64 start
	WCHAR	Item[64+1];
//KIMURA 2000/09/04 ポップアップ項目のバッファサイズ32->64 end

// 2004-06-01	データログの読み出しのポップアップ高速化
	int nExtFlag;	// 追加機能用フラグ

} POPUP_MENU_ITEM, *PPOPUP_MENU_ITEM;

static HWND				hWndChild;
static int 				nWidth, nHeight;
static UINT 			uItemCount=0;
static UINT 			uMaxLen=0;
static SHORT 			nSelectFlag=0;
static BOOL 			uItemSelect=0;
static PPOPUP_MENU_ITEM lpItem=NULL;
static AGSWINDOW_SYS	*agsGS;
/*KIMURA 2000/10/02 HMLアイコン（チェック付きリスト）が機能しない start*/
static BOOL 			bSelectFlag=0;/* true:選択チェック有 */
/*KIMURA 2000/10/02 HMLアイコン（チェック付きリスト）が機能しない end*/
// SRC:スクロールボタン追加 2001.08.01 ↓
static BOOL 			bScroll;	/* 1:スクロールボタン有り */
static UINT				ulScrTop;	/* 現在の先頭アイテム番号 */
static UINT				ulDrawCnt;	/* 現在表示するアイテム数 */
// SRC:スクロールボタン追加 2001.08.01 ↑

// 2004-06-01	データログの読み出しのポップアップ高速化
static int nExtFunc = 0;		// 拡張機能フラグ
static void *pExtFunc = NULL;	// 拡張機能用ポインタ

//---------------------------------------------------------------------------
//Parameters
//	This function has no parameters. 
//Return Values
//	If the function succeeds, the return value is the handle to the newly
//	created menu. If the function fails, the return value is NULL. 
//---------------------------------------------------------------------------
HMENU	CreatePopupMenu(VOID)
{
	uItemCount=0;
	uMaxLen=0;
/*KIMURA 2000/10/02 HMLアイコン（チェック付きリスト）が機能しない start*/
	bSelectFlag = FALSE;/* true:選択チェック有 */
/*KIMURA 2000/10/02 HMLアイコン（チェック付きリスト）が機能しない end*/
	lpItem = (PPOPUP_MENU_ITEM)calloc((sizeof(POPUP_MENU_ITEM)*MAX_POPUP_MENU),1);
	return( (HMENU)lpItem );
}


/**
 * ポップアップメニュー表示用設定をセットする関数です。
 * 
 * @param HMENU hMenu  \n
 *         I: メニューハンドル \n
 * @param short nPopMenuColor \n
 *         I: ポップアップメニュー文字色(0-255) \n
 * @param short nPopMenuSize \n
 *         I: ポップアップメニューフォントサイズ(0x8101,0x8102,0x8201,0x8202,0x8303,0x8404,0x8808) \n
 * @param short nPopMenuBack \n
 *         I: ポップアップメニュー背景色(0-255) \n
 * @param short nPopupMenuSeparate \n
 *         I: ポップアップメニュー区切り線表示(0:表示しない/1:表示する) \n
 *
 * @return void \n
 *
 * @see IPSSPopUpMenu()
 * @note Ver5.0で追加。設定値は、本関数内のSTATIC変数にセットすることとし、hMenuは、将来項目の \n
 *       見直しを行った場合に設定できるようにパラメータとして定義しておく。\n
 */
void SetPopupMenuStatus(HMENU hMenu, 
						short nPopMenuColor, short nPopMenuSize, short nPopMenuBack, short nPopupMenuSeparate )
{
	if(nPopMenuColor<0 || nPopMenuColor>255) {
		hMenuInfo.nPopMenuColor	= 0;				// 無効ﾃﾞｰﾀ時ﾃﾞﾌｫﾙﾄ色
	} else {
		hMenuInfo.nPopMenuColor	= nPopMenuColor;	// ポップアップメニュー文字色(0-255)
	}
	switch((nPopMenuSize&0x7FFF)){
	case 0x0101:
	case 0x0102:
	case 0x0201:
	case 0x0202:
	case 0x0303:
	case 0x0404:
	case 0x0808:
		hMenuInfo.nPopMenuSize 	= nPopMenuSize;		// ポップアップメニューフォントサイズ(0x8101,0x8102,0x8201,0x8202,0x8303,0x8404,0x8808)
		break;
	default:
		hMenuInfo.nPopMenuSize 	= 0x0101;			// 無効ﾃﾞｰﾀ時ﾃﾞﾌｫﾙﾄﾌｫﾝﾄ
		break;
	}
	if(nPopMenuBack<0 || nPopMenuBack>255) {
		hMenuInfo.nPopMenuBack	= 7;				// 無効ﾃﾞｰﾀ時ﾃﾞﾌｫﾙﾄ色
	} else {
		hMenuInfo.nPopMenuBack 	= nPopMenuBack;		// ポップアップメニュー背景色(0-255)
	}
	if( nPopupMenuSeparate<0 || nPopupMenuSeparate>1 ) {
		hMenuInfo.nPopupMenuSeparate = 0;			//  無効ﾃﾞｰﾀ時ﾃﾞﾌｫﾙﾄなし
	} else {
		hMenuInfo.nPopupMenuSeparate = nPopupMenuSeparate;	// ポップアップメニュー区切り線表示(0:表示しない/1:表示する)
	}

}

/**
 * ポップアップメニュー表示表示サイズを取得する関数です。
 * 
 * @param HMENU hMenu  \n
 *         I: メニューハンドル \n
 * @param int nMaxStrCount  \n
 *         I: 項目文字列最大数 \n
 * @param int *nPopMenuWidth \n
 *         O: ポップアップメニュー表示幅(18～600) \n
 * @param int *nPopMenuHeight \n
 *         O: ポップアップメニュー表示高さ(48～240) \n
 * @param bool *bPopMenuScroll \n
 *         O: ポップアップメニュースクロール表示フラグ(0:なし／１:あり) \n
 *
 * @return void \n
 *
 * @see TrackPopupMenu()
 * @note Ver5.0で追加。 \n
 *
 */
void GetPopupMenuSize(HMENU hMenu, int nMaxStrCount,
						int *nPopMenuWidth, int *nPopMenuHeight, BOOL *bPopMenuScroll)
{
	long width,height;

	// ポップアップメニュー表示幅(18～600)を求める
	height = (hMenuInfo.nPopMenuSize&0x00ff);
	width  = ((hMenuInfo.nPopMenuSize&0x7f00) >> 8);

	// 文字列高さおよび幅サイズを保持	
//	hMenuInfo.nStrHeight = height*POP_MEMU_CAP_H;		// ﾌｫﾝﾄ高番号×24
	hMenuInfo.nStrHeight = (height*16)+POP_MENU_TOP_OFF;// ﾌｫﾝﾄ高番号×16+OFFSET(=8)
	hMenuInfo.nStrWidth = width*POP_MEMU_CAP_W;			// ﾌｫﾝﾄ幅番号×8

	if( bSelectFlag ){
		/* 選択チェック有ならチェック表示分(1文字) 幅を増やす */
		*nPopMenuWidth	= (GetStrWidth()*(nMaxStrCount+1))+10;
	}else{
		*nPopMenuWidth	= (GetStrWidth()*nMaxStrCount)+10;
	}

	// アイテム数を確認して画面に入らない個数以上あればスクロールバー表示する
	// 幅と高さを調整し、スクロールボタン有無フラグをONする
	// 表示個数 = 画面サイズ/(ﾌｫﾝﾄｻｲｽﾞ番号×24) : 24の内訳(16(STANDARDﾌｫﾝﾄｻｲｽﾞ) + 8(文字間))
	int  nMaxMenu = 0;
	int  nScreenY = GetSystemMetrics(SM_CYSCREEN);

	// DB5650不具合対応:文字列書き出しOFFSET分考慮するように修正
	nMaxMenu = (nScreenY-POP_MENU_TOP_OFF)/(GetStrHeight());
	if (nMaxMenu>CNT_DISP_MENU) {
		nMaxMenu = CNT_DISP_MENU;		// 最大10行とする
	}

	if ( uItemCount > nMaxMenu ){
		// スクロール表示を行う
		*nPopMenuWidth += SZ_SCROLL_BUTTON + 2;
		*nPopMenuHeight	= (nMaxMenu*GetStrHeight())+(POP_MENU_TOP_OFF*2);
		*bPopMenuScroll = 1;
		hMenuInfo.nMaxDispMenu = nMaxMenu;
	} else {
		// スクロール表示なし
		*nPopMenuHeight	= (uItemCount*GetStrHeight())+(POP_MENU_TOP_OFF*2);
		*bPopMenuScroll = 0;
		hMenuInfo.nMaxDispMenu = uItemCount;
	}
}

//---------------------------------------------------------------------------
//Parameters
//	hMenu			handle to menu to be changed 
//	uFlags			menu-item flags 
//	uIDNewItem		menu-item identifier or handle of drop-down menu or submenu 
//	lpNewItem		menu-item content 
//Return Values
//	If the function succeeds, the return value is nonzero. 
//	If the function fails, the return value is zero. 
//	To get extended error information, call GetLastError. 
//---------------------------------------------------------------------------
BOOL	AppendMenuW(HMENU hMenu, UINT uFlags, UINT uIDNewItem, LPCWSTR lpNewItem)
{
	PPOPUP_MENU_ITEM p=lpItem;
	short				len;

	TRACE_W2M3(szTextM, 32, lpNewItem, -1,
			   ("AppendMenuW itemCount=%d, ItemID=%d, NewItem=%s\n",
				uItemCount, uIDNewItem, szTextM));

	p += uItemCount;
	p->uIDItem = uIDNewItem;
	_tcscpy(p->Item,lpNewItem);
	len = lstrlen(lpNewItem);
	if(uMaxLen < len) uMaxLen=len;
/*KIMURA 2000/10/02 HMLアイコン（チェック付きリスト）が機能しない start*/
	p->uPopupFlags = uFlags;
	if( uFlags & MF_CHECKED ){
		bSelectFlag = TRUE;/* true:選択チェック有 */
	}
/*KIMURA 2000/10/02 HMLアイコン（チェック付きリスト）が機能しない end*/

// 2004-06-01	データログの読み出しのポップアップ高速化
	if(nExtFunc == 1){
		if(uIDNewItem == 41000){
			p->nExtFlag = 1;
		}else{
			p->nExtFlag = 0;
		}
	}

	uItemCount++;
	return( TRUE );
}

///////////////////////////////////////////////////////////////////////////////
//スクロールボタン１つ描画 2001.08.01
static void DrawArrowBox( AGSWINDOW_SYS *agsGS, rect *box, short isUp )
{
	point	xyPoints[8];						// 矢印頂点座標
	poly	xyArrow;							// 矢印描画データ
	WORD wHeight = box->Ymax - box->Ymin + 1;	//矩形の高さ
	WORD wWidth = box->Xmax - box->Xmin + 1;	//矩形の幅

	// ボタンの各色を設定
	short nFillColor = POPMENU_COLOR;
	short nLTColor   = LT_COLOR;
	short nRBColor   = RB_COLOR;

	// ベースと立体枠（左上:白、右下:黒）を描画
	draw_rect( agsGS, box, -1, nFillColor, nFillColor, 1, agsREP );
	pen_color( agsGS, nLTColor );
	move_to( agsGS, box->Xmin, box->Ymax );
	line_to( agsGS, box->Xmin, box->Ymin );
	line_to( agsGS, box->Xmax, box->Ymin );
	pen_color( agsGS, nRBColor );
	line_to( agsGS, box->Xmax, box->Ymax );
	line_to( agsGS, box->Xmin, box->Ymax );

	// 矢印の座標設定
	xyArrow.num_pts	= 4;								// 矢印の頂点数
	xyArrow.pts		= xyPoints;							// 縁の頂点数
	xyArrow.bounds	= *box;								// 矢印の輪郭

// 2004-06-01	データログの読み出しのポップアップ高速化
	int x1, x2;
	int y1, y2, y3;

	// 多角形で矢印を描画
	switch(isUp){
	case UPARROW:
		xyPoints[0].X = box->Xmin + wWidth / 2;
		xyPoints[0].Y = box->Ymin + wHeight / 3-1;
		xyPoints[1].X = box->Xmin + wWidth / 4;
		xyPoints[1].Y = box->Ymax - wHeight / 3;
		xyPoints[2].X = box->Xmax - wWidth / 4;
		xyPoints[2].Y = box->Ymax - wHeight / 3;
		xyPoints[3].X = box->Xmin + wWidth / 2;
		xyPoints[3].Y = box->Ymin + wHeight / 3-1;
		draw_poly(agsGS, &xyArrow, ARROW_COLOR, ARROW_COLOR, ARROW_COLOR, FILL_PATTERN, agsREP);
		break;
	case DOWNARROW:
		xyPoints[0].X = box->Xmin + wWidth / 2;
		xyPoints[0].Y = box->Ymax - wHeight / 3;
		xyPoints[1].X = box->Xmin + wWidth / 4;
		xyPoints[1].Y = box->Ymin + wHeight / 3-1;
		xyPoints[2].X = box->Xmax - wWidth / 4;
		xyPoints[2].Y = box->Ymin + wHeight / 3-1;
		xyPoints[3].X = box->Xmin + wWidth / 2;
		xyPoints[3].Y = box->Ymax - wHeight / 3;
		draw_poly(agsGS, &xyArrow, ARROW_COLOR, ARROW_COLOR, ARROW_COLOR, FILL_PATTERN, agsREP);
		break;
	case DOUBLEUPARROW:
		xyPoints[0].X = box->Xmin + wWidth / 2;
		xyPoints[0].Y = box->Ymin + wHeight / 4-1;
		xyPoints[1].X = box->Xmin + wWidth / 4;
		xyPoints[1].Y = box->Ymin + wHeight / 2-1;
		xyPoints[2].X = box->Xmax - wWidth / 4;
		xyPoints[2].Y = box->Ymin + wHeight / 2-1;
		xyPoints[3].X = box->Xmin + wWidth / 2;
		xyPoints[3].Y = box->Ymin + wHeight / 4-1;
		draw_poly(agsGS, &xyArrow, ARROW_COLOR, ARROW_COLOR, ARROW_COLOR, FILL_PATTERN, agsREP);
		xyPoints[0].X = box->Xmin + wWidth / 2;
		xyPoints[0].Y = box->Ymin + wHeight / 2-1;
		xyPoints[1].X = box->Xmin + wWidth / 4;
		xyPoints[1].Y = box->Ymax - wHeight / 4;
		xyPoints[2].X = box->Xmax - wWidth / 4;
		xyPoints[2].Y = box->Ymax - wHeight / 4;
		xyPoints[3].X = box->Xmin + wWidth / 2;
		xyPoints[3].Y = box->Ymin + wHeight / 2-1;
		draw_poly(agsGS, &xyArrow, ARROW_COLOR, ARROW_COLOR, ARROW_COLOR, FILL_PATTERN, agsREP);
		break;
// 2004-06-01	データログの読み出しのポップアップ高速化
	case DOUBLEUPARROW5P:
		xyPoints[0].X = box->Xmin + wWidth / 2;
		xyPoints[0].Y = box->Ymin + wHeight / 4-3;
		xyPoints[1].X = box->Xmin + wWidth / 4;
		xyPoints[1].Y = box->Ymin + wHeight / 2-3;
		xyPoints[2].X = box->Xmax - wWidth / 4;
		xyPoints[2].Y = box->Ymin + wHeight / 2-3;
		xyPoints[3].X = box->Xmin + wWidth / 2;
		xyPoints[3].Y = box->Ymin + wHeight / 4-3;
		draw_poly(agsGS, &xyArrow, ARROW_COLOR, ARROW_COLOR, ARROW_COLOR, FILL_PATTERN, agsREP);
		xyPoints[0].X = box->Xmin + wWidth / 2;
		xyPoints[0].Y = box->Ymin + wHeight / 2 - 5;
		xyPoints[1].X = box->Xmin + wWidth / 4;
		xyPoints[1].Y = box->Ymax - wHeight / 4 - 5;
		xyPoints[2].X = box->Xmax - wWidth / 4;
		xyPoints[2].Y = box->Ymax - wHeight / 4 - 5;
		xyPoints[3].X = box->Xmin + wWidth / 2;
		xyPoints[3].Y = box->Ymin + wHeight / 2 - 5;
		draw_poly(agsGS, &xyArrow, ARROW_COLOR, ARROW_COLOR, ARROW_COLOR, FILL_PATTERN, agsREP);
		xyPoints[0].X = box->Xmin + wWidth / 2;
		xyPoints[0].Y = box->Ymin + wHeight / 2 + 1;
		xyPoints[1].X = box->Xmin + wWidth / 4;
		xyPoints[1].Y = box->Ymax - wHeight / 4 + 1;
		xyPoints[2].X = box->Xmax - wWidth / 4;
		xyPoints[2].Y = box->Ymax - wHeight / 4 + 1;
		xyPoints[3].X = box->Xmin + wWidth / 2;
		xyPoints[3].Y = box->Ymin + wHeight / 2 + 1;
		draw_poly(agsGS, &xyArrow, ARROW_COLOR, ARROW_COLOR, ARROW_COLOR, FILL_PATTERN, agsREP);
		break;
	case DOUBLEDOWNARROW:
		xyPoints[0].X = box->Xmin + wWidth / 2;
		xyPoints[0].Y = box->Ymax - wHeight / 4;
		xyPoints[1].X = box->Xmin + wWidth / 4;
		xyPoints[1].Y = box->Ymin + wHeight / 2-1;
		xyPoints[2].X = box->Xmax - wWidth / 4;
		xyPoints[2].Y = box->Ymin + wHeight / 2-1;
		xyPoints[3].X = box->Xmin + wWidth / 2;
		xyPoints[3].Y = box->Ymax - wHeight / 4;
		draw_poly(agsGS, &xyArrow, ARROW_COLOR, ARROW_COLOR, ARROW_COLOR, FILL_PATTERN, agsREP);
		xyPoints[0].X = box->Xmin + wWidth / 2;
		xyPoints[0].Y = box->Ymin + wHeight / 2-1;
		xyPoints[1].X = box->Xmin + wWidth / 4;
		xyPoints[1].Y = box->Ymin + wHeight / 4-1;
		xyPoints[2].X = box->Xmax - wWidth / 4;
		xyPoints[2].Y = box->Ymin + wHeight / 4-1;
		xyPoints[3].X = box->Xmin + wWidth / 2;
		xyPoints[3].Y = box->Ymin + wHeight / 2-1;
		draw_poly(agsGS, &xyArrow, ARROW_COLOR, ARROW_COLOR, ARROW_COLOR, FILL_PATTERN, agsREP);
		break;
// 2004-06-01	データログの読み出しのポップアップ高速化
	case DOUBLEDOWNARROW5P:
		xyPoints[0].X = box->Xmin + wWidth / 2;
		xyPoints[0].Y = box->Ymax - wHeight / 4 + 3;
		xyPoints[1].X = box->Xmin + wWidth / 4;
		xyPoints[1].Y = box->Ymin + wHeight / 2 + 3;
		xyPoints[2].X = box->Xmax - wWidth / 4;
		xyPoints[2].Y = box->Ymin + wHeight / 2 + 3;
		xyPoints[3].X = box->Xmin + wWidth / 2;
		xyPoints[3].Y = box->Ymax - wHeight / 4 + 3;
		draw_poly(agsGS, &xyArrow, ARROW_COLOR, ARROW_COLOR, ARROW_COLOR, FILL_PATTERN, agsREP);

		xyPoints[0].X = box->Xmin + wWidth / 2;
		xyPoints[0].Y = box->Ymin + wHeight / 2 + 5;
		xyPoints[1].X = box->Xmin + wWidth / 4;
		xyPoints[1].Y = box->Ymin + wHeight / 4 + 5;
		xyPoints[2].X = box->Xmax - wWidth / 4;
		xyPoints[2].Y = box->Ymin + wHeight / 4 + 5;
		xyPoints[3].X = box->Xmin + wWidth / 2;
		xyPoints[3].Y = box->Ymin + wHeight / 2 + 5;
		draw_poly(agsGS, &xyArrow, ARROW_COLOR, ARROW_COLOR, ARROW_COLOR, FILL_PATTERN, agsREP);

		xyPoints[0].X = box->Xmin + wWidth / 2;
		xyPoints[0].Y = box->Ymin + wHeight / 2 - 1;
		xyPoints[1].X = box->Xmin + wWidth / 4;
		xyPoints[1].Y = box->Ymin + wHeight / 4 - 1;
		xyPoints[2].X = box->Xmax - wWidth / 4;
		xyPoints[2].Y = box->Ymin + wHeight / 4 - 1;
		xyPoints[3].X = box->Xmin + wWidth / 2;
		xyPoints[3].Y = box->Ymin + wHeight / 2 - 1;
		draw_poly(agsGS, &xyArrow, ARROW_COLOR, ARROW_COLOR, ARROW_COLOR, FILL_PATTERN, agsREP);
		break;
	}

	return;
}

///////////////////////////////////////////////////////////////////////////////
//スクロールボタン描画 2001.08.01
static void DrawPopUpItemScroll(
	AGSWINDOW_SYS *agsGS )
{
	rect	rScrBox;

	// 上向き矢印描画
	// ポップアップウィンドウの幅からスクロールバーの幅を引いたものが
	// スクロールボタンの左端となる（-2は見た目向上の補正）
	rScrBox.Xmin = nWidth - SZ_SCROLL_BUTTON - 2;
	rScrBox.Xmax = nWidth - 2;
	rScrBox.Ymin = 2;
	rScrBox.Ymax = SZ_SCROLL_BUTTON + 2;
	DrawArrowBox( agsGS, &rScrBox, DOUBLEUPARROW );

// 2004-06-01	データログの読み出しのポップアップ高速化
	// 上向き5ページ飛ばし描画
	rScrBox.Ymin = 2 + SZ_SCROLL_BUTTON + 2;
	rScrBox.Ymax = 2 + SZ_SCROLL_BUTTON + 2 + SZ_SCROLL_BUTTON;
	DrawArrowBox( agsGS, &rScrBox, DOUBLEUPARROW5P );

	// 下向き矢印描画
	// left-rightは上向き矢印と同じ
	// ポップアップウィンドウの高さからスクロールバーの高さを引いたものが
	// スクロールボタンの上端となる（-2は見た目向上の補正）
	rScrBox.Ymin = nHeight - SZ_SCROLL_BUTTON - 2;
	rScrBox.Ymax = nHeight - 2;
	DrawArrowBox( agsGS, &rScrBox, DOUBLEDOWNARROW );

// 2004-06-01	データログの読み出しのポップアップ高速化
	// 下向き5ページ飛ばし描画
	rScrBox.Ymin = nHeight - 2 - SZ_SCROLL_BUTTON - 2 - SZ_SCROLL_BUTTON;
	rScrBox.Ymax = nHeight - 2 - SZ_SCROLL_BUTTON - 2;
	DrawArrowBox( agsGS, &rScrBox, DOUBLEDOWNARROW5P );

}

/**
 * ポップアップメニュー描画を行う関数です。\n
 * メニュー文字列および、スクロールバーを表示する。
 * @param HWND hwnd  \n
 *         I: ウィンドウハンドル \n
 * @param int nSelectItem  \n
 *         I: 選択中アイテム番号(-1:未選択,0～:選択あり) \n
 *
 * @return BOOL TRUE:成功 \n
 *
 * @see PopupMenuWndProc()
 * @note Ver5.0より、背景および区切り線を描画する。 \n
 *
 */
/*-----------------------------------------------------------------------------
//  機能     : 文字描画
-------------------------------------------------------------------------------*/  
static BOOL DrawPopUpItem(HWND  hwnd, int nSelectItem)
{
	RECT	rCap,rBox,Inside;
/*KIMURA 2000/10/02 HMLアイコン（チェック付きリスト）が機能しない start*/
	RECT	rCheck;
	TCHAR   ChkOnStr[3],ChkOffStr[3];
/*KIMURA 2000/10/02 HMLアイコン（チェック付きリスト）が機能しない end*/
	IPSS_CAPTION Cap;
	PPOPUP_MENU_ITEM p=lpItem;
	int		i,j,top;
	rect	rbox;
	short	nXorNo = 0xFF;
	int 	nXmin,nYmin,nXmax,nYmax;

// 2004-06-01	データログの読み出しのポップアップ高速化
	char	cExtFuncBuf[MAX_PATH];
	char	cExtFuncBuf2[MAX_PATH];
	char	cExtFuncBufW[MAX_PATH];
	struct	stat statFile;
	int nLen, nLenW;
	int nRet;
	SYSTEMTIME	stTime;

// SCR:アイテム表示数設定して表示 2001.08.01↓
//     現在表示するアイテム数を決定する
//	   表示するアイテム情報のポインタを設定する
//     ページ変更に対応したループとする
	if ( ulScrTop+GetMaxDispMenu() < uItemCount ){
		ulDrawCnt = GetMaxDispMenu();
	} else {
		ulDrawCnt = uItemCount - ulScrTop;
	}
	if ( ulScrTop ){
		p += ulScrTop;
	}


// 2004-06-01	データログの読み出しのポップアップ高速化
	PPOPUP_MENU_ITEM p2 = p;
	for(i=ulScrTop,top=POP_MENU_TOP_OFF; i<ulScrTop+ulDrawCnt; i++,top+=GetStrHeight()){
		if(nExtFunc == 1){
			if(p2->nExtFlag == 0){
				p2->nExtFlag = 1;
#ifdef UNICODE
				WideCharToMultiByte(0, 0, p2->Item, -1, cExtFuncBuf2, sizeof(cExtFuncBuf2), NULL, NULL);
#else
				strcpy(cExtFuncBuf2, p2->Item);
#endif
				/* DB6122:日時用空白領域削除 */
				for( j=strlen(cExtFuncBuf2)-1 ; j>0 ; j-- ){
					if( cExtFuncBuf2[j]==0x20 ){ cExtFuncBuf2[j] = 0x00; }
					else					   { break; }
				}
				sprintf(cExtFuncBuf, "%s%s", pExtFunc, cExtFuncBuf2);
				nRet = stat( cExtFuncBuf, &statFile );
				if(nRet >= 0){
					IPSSTimeToSystemTime( &statFile.st_mtime, &stTime );
					sprintf(cExtFuncBuf, "%s %02d/%02d/%02d %02d:%02d", cExtFuncBuf2,
							stTime.wYear%100, stTime.wMonth, stTime.wDay,
							stTime.wHour, stTime.wMinute );
					nLen = strlen(cExtFuncBuf) + 1;
				}
#ifdef UNICODE
				MultiByteToWideChar(0, 0, cExtFuncBuf, -1, (WCHAR*)p2->Item, nLen);
#else
				strcpy(p2->Item, cExtFuncBuf );
#endif
			}
		}
		p2 += 1;
	}

	// NSV5 ﾎﾞﾀﾝ･ﾗﾝﾌﾟ改善 : 背景を塗潰す(ｽｸﾛｰﾙ以外の領域)
	if( nSelectItem < 0 ) {
		if ( bScroll ){
			set_rect( &rbox, 2, 2, nWidth-SZ_SCROLL_BUTTON-3, nHeight-3 );
		} else {
			set_rect( &rbox, 2, 2, nWidth-3, nHeight-3 );
		}
		draw_rect( agsGS, &rbox, -1, GetPopMenuBack(), GetPopMenuBack(), 1, agsREP );
	}

	/* 文字列表示設定 */
	Cap.nCaptionAttrH=CAPTION_ATTR_LEFT;
	Cap.nCaptionOfstH=0;
	Cap.nCaptionAttrV=CAPTION_ATTR_CENTER;
	Cap.nCaptionOfstV=0;
	Cap.font.bFontColor=(BYTE)GetPopMenuColor();	// NSV5 ﾎﾞﾀﾝ･ﾗﾝﾌﾟ改善(ﾌｫﾝﾄ色を指定色にする)
	Cap.font.wFontStyle=FONT_STYLE_BOLD;
	Cap.font.nFontPoint=(short)GetPopMenuSize();	// NSV5 ﾎﾞﾀﾝ･ﾗﾝﾌﾟ改善(ﾌｫﾝﾄｻｲｽﾞをｾｯﾄする)
	_stprintf((TCHAR*)Cap.font.szFontName,"Standard");

	/* タイトル表示 */
	if( bSelectFlag ){
		/* 選択チェック有なら１文字（８ドット）分右に移動 */
		// ※NSV5 ﾌｫﾝﾄ幅を使用するように変更
		rCap.left = 5 + GetStrWidth();
		rCap.right= nWidth + GetStrWidth();

		rCheck.left = 5;
		rCheck.right= nWidth + GetStrWidth();

		MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, (LPSTR)"*", 1, ChkOnStr, 2 );
		MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, (LPSTR)" ", 1, ChkOffStr, 2 );
	}else{
		rCap.left  = 5;
		rCap.right = nWidth;
	}
/*KIMURA 2000/10/02 HMLアイコン（チェック付きリスト）が機能しない end*/
	rCap.top=0;
	rCap.bottom=GetStrHeight()*uItemCount;

	for(i=ulScrTop,top=POP_MENU_TOP_OFF; i<ulScrTop+ulDrawCnt; i++,top+=GetStrHeight()){
// SCR:アイテム表示数設定して表示 2001.08.01 ↑

		rCap.top=top;
		rCap.bottom=top+GetStrHeight();

		// NSV5 ﾎﾞﾀﾝ･ﾗﾝﾌﾟ改善 : 選択中は、反転色で矩形を描画する
		if( nSelectItem >= 0 ) {
			if( lpItem[i].uIDItem == nSelectItem ) {	// 一致した項目の矩形領域をXORする
				if( bSelectFlag ){
					nXmin = (rCap.left-2)-GetStrWidth();
					nYmin = (rCap.top);
					nXmax = (rCap.right-GetStrWidth()-3);
					nYmax = (rCap.bottom);
				} else {
					nXmin = (rCap.left-2);
					nYmin = (rCap.top);
					nXmax = (rCap.right-4);
					nYmax = (rCap.bottom);
				}
				if( bScroll ){
					set_rect( &rbox, nXmin, nYmin, nXmax-SZ_SCROLL_BUTTON, nYmax );
				} else {
					set_rect( &rbox, nXmin, nYmin, nXmax, nYmax );
				}
				draw_rect( agsGS, &rbox, nXorNo, nXorNo, nXorNo, 1, agsXOR );
			}
			continue;
		}
		// メニュー表示
		IPSSDrawCaptionMes(NULL,hwnd,agsGS,&rCap,&Cap,(TCHAR *)p->Item);

/*KIMURA 2000/10/02 HMLアイコン（チェック付きリスト）が機能しない start*/
		if( bSelectFlag ){
			rCheck.top=top;
			rCheck.bottom=top+GetStrHeight();
			/* 文字属性はcaptionと同じ */
			if( p->uPopupFlags & MF_CHECKED ){
				IPSSDrawCaptionMes(NULL,hwnd,agsGS,&rCheck,&Cap,ChkOnStr);
			}else{
				IPSSDrawCaptionMes(NULL,hwnd,agsGS,&rCheck,&Cap,ChkOffStr);
			}
		}
/*KIMURA 2000/10/02 HMLアイコン（チェック付きリスト）が機能しない end*/

		// NSV5 ﾎﾞﾀﾝ･ﾗﾝﾌﾟ改善 : 区切り線付きの場合、文字の下に線を引く（色は文字色）
		if ( GetPopMenuSeparate() ) {
			if( i<(ulScrTop+ulDrawCnt-1) ) {
				if( bSelectFlag ){
					nXmin = (rCap.left-1)-GetStrWidth();
					nYmin = (rCap.bottom);
					nXmax = (rCap.right-GetStrWidth()-3);
					nYmax = (rCap.bottom);
				} else {
					nXmin = (rCap.left-1);
					nYmin = (rCap.bottom);
					nXmax = (rCap.right-4);
					nYmax = (rCap.bottom);
				}
				pen_color( agsGS, GetPopMenuColor() );
				move_to( agsGS, nXmin, nYmin );
				if( bScroll ){
					line_to( agsGS, (nXmax-SZ_SCROLL_BUTTON), nYmax );
				} else {
					line_to( agsGS, nXmax, nYmax );
				}
			}
		}

		p += 1;
	}

// SCR:スクロールボタン表示 2001.08.01 ↓
//	   スクロール有りの場合はスクロールボタン表示処理呼び出し
	if ( bScroll ){
		DrawPopUpItemScroll( agsGS );
	}
// SCR:スクロールボタン表示 2001.08.01↑

	return TRUE;

}

/**
 * ポップアップメニューのスクロール矢印描画およびスクロール処理を行う関数です。\n
 * \n
 * @param short nScrDir  \n
 *         I: スクロール方向（０：アップ／１：ダウン) \n
 *
 * @return void \n
 *
 * @see PopupMenuWndProc()
 * @note Ver5.0より、スクロール部とメニュー部の境界線を引く。 \n
 *
 */
///////////////////////////////////////////////////////////////////////////////
//スクロール実施 2001.08.01
static void DragPopUpItemScroll(
	short nScrDir )
{
	short	nChanged = 0;
	rect	rbox;
// 2004-06-01	データログの読み出しのポップアップ高速化
	short nWork;

	// スクロール方向を確認
	//　次ページがあれば先頭レコード位置変更
	if ( nScrDir == SCR_UP ){
		if ( ulScrTop >= GetMaxDispMenu() ){
			ulScrTop -= GetMaxDispMenu();
			nChanged = 1;
		}
// 2004-06-01	データログの読み出しのポップアップ高速化
//	} else {
	} else if(nScrDir == SCR_DOWN){
		if ( (ulScrTop+GetMaxDispMenu()) < uItemCount ){
			ulScrTop += GetMaxDispMenu();
			nChanged = 1;
		}

// 2004-06-01	データログの読み出しのポップアップ高速化
	}else if(nScrDir == SCR_UP5P){
		if(ulScrTop >= (GetMaxDispMenu() * 5)){
			ulScrTop -= (GetMaxDispMenu() * 5);
			nChanged = 1;
		}else{
			if(ulScrTop != 0){
				ulScrTop = 0;
				nChanged = 1;
			}
		}
	}else if(nScrDir == SCR_DOWN5P){
		if((ulScrTop + (GetMaxDispMenu() * 5)) < uItemCount){
			ulScrTop += (GetMaxDispMenu() * 5);
			nChanged = 1;
		}else{
			nWork = uItemCount / GetMaxDispMenu();
			if(uItemCount % GetMaxDispMenu() == 0){
				if(nWork > 0){
					nWork--;
				}
			}
			ulScrTop = nWork * GetMaxDispMenu();
			nChanged = 1;
		}
	}

	// 変化があった場合は再描画
	// スクロール時は背景を塗りつぶす
	if ( nChanged ){
		agsGS = begin_paint( (HWND)hWndChild, 0, NULL );	/* プロシージャ内へ 2001.11.07 T.Shimizu */

// 2004-06-01	データログの読み出しのポップアップ高速化
#if 0		// 削除してもいい？
		set_rect( &rbox, 2, 2, nWidth-SZ_SCROLL_BUTTON-2, nHeight-2 );
		draw_rect( agsGS, &rbox, -1, GetPopMenuBack(), GetPopMenuBack(), 1, agsREP );
#endif

/* V200_107: ブザーを鳴らす条件を追加する  2002.01.11 木村　(S) */
		if( wincmn->getfTouchSound()){
			MessageBeep(MB_ICONASTERISK);
		}
/* V200_107: ブザーを鳴らす条件を追加する  2002.01.11 木村　(E) */
		DrawPopUpItem(hWndChild,-1);
		end_paint(agsGS);									/* プロシージャ内へ 2001.11.07 T.Shimizu */
	}
}

/**
 * ポップアップメニューを押下したか検査する関数です。\n
 * メニューおよび、スクロールバーを選択されたかどうか検査する \n
 * @param HWND hwnd  \n
 *         I: ウィンドウハンドル \n
 *
 * @return BOOL 0:選択なし／1:選択あり \n
 *
 * @see PopupMenuWndProc()
 * @note Ver5.0より、フォントサイズを考慮する。 \n
 *
 */
/*-----------------------------------------------------------------------------
//  機能     : ドラッグウィンドウ処理
-------------------------------------------------------------------------------*/  
static BOOL PNLDragChildWindow(MSG_WIN_BUTTON button)
{
	int	left,top;
	int	i;

// SCR:スクロールボタン押下チェック 2001.08.01↓
//     スクロールボタンが押下されたかチェックする
//     押された場合はスクロール処理を実施する
//     上下スクロールボタンの間を押された場合は無処理とする
	int j;
	if ( bScroll ){
		if ( button.position.x > (nWidth - SZ_SCROLL_BUTTON -2) ){
			if ( (button.position.y>=2) && (button.position.y<=SZ_SCROLL_BUTTON+2) ){
				DragPopUpItemScroll( SCR_UP );
			} else if ( (button.position.y>=nHeight-SZ_SCROLL_BUTTON-2) &&
			            (button.position.y<=nHeight-2) ){
				DragPopUpItemScroll( SCR_DOWN );

// 2004-06-01	データログの読み出しのポップアップ高速化
			}else if((button.position.y >= 2 + SZ_SCROLL_BUTTON + 2) && (button.position.y<= 2 + SZ_SCROLL_BUTTON + 2 + SZ_SCROLL_BUTTON)){
				DragPopUpItemScroll( SCR_UP5P );
			} else if ( (button.position.y >= nHeight - 2 - SZ_SCROLL_BUTTON - 2 - SZ_SCROLL_BUTTON) && (button.position.y <= nHeight - 2 - SZ_SCROLL_BUTTON - 2) ){
				DragPopUpItemScroll( SCR_DOWN5P );

			} else {
				;	// 処理無し
			}
			// 2003.06.19 NSV5 フラグ落とさない
//			nSelectFlag=0;
			return (0);
		}
	}

// 2004-06-01	データログの読み出しのポップアップ高速化
// リスト側が過敏なので、無反応エリア設定
	if(bScroll){
		if(nWidth - 2 > 24){
			if ( button.position.x > (nWidth - SZ_SCROLL_BUTTON - 2 - 8) ){
				return 0;
			}
		}
	}

	// 表示ページの先頭からアイテムのチェックを行う
	// 現在表示中のアイテム数以上のチェックは行わない
	for(i=ulScrTop,j=0;i<ulScrTop+ulDrawCnt;i++,j++){
// SCR:スクロールボタン押下チェック 2001.08.01↑
		if(button.position.y >= (j*GetStrHeight())+POP_MENU_TOP_OFF &&
		   button.position.y <= (j*GetStrHeight()) + GetStrHeight()+POP_MENU_TOP_OFF ) {
		   // 2003.06.19 NSV5 先に選択されたほうが有効（2点押し対策）
		    if ( nSelectFlag ) { return (0); }
			uItemSelect=lpItem[i].uIDItem;
			nSelectFlag=1;
			// 00.10.19 K.Konomi タッチオン時にﾌﾞｻﾞｰを鳴らす
			if( wincmn->getfTouchSound()) {
				wincmn->setwParam(1);
				MessageBeep(MB_ICONASTERISK);
			}
			// 2003.06.17 NSV5 ﾎﾞﾀﾝﾗﾝﾌﾟ改善 選択項目を反転させる
			agsGS = begin_paint( (HWND)hWndChild, 0, NULL );
			DrawPopUpItem(hWndChild,uItemSelect);
			end_paint(agsGS);
			TRACE0(("$$$$$$$$$$$$$$$$$popup select item = %d,%d,%d\n",
					i, uItemSelect, button.position.y));
			return (1);
		}
	}
	// 2003.06.19 NSV5 フラグ落とさない
//	nSelectFlag=0;
	return (0);
}
/*-----------------------------------------------------------------------------
//  機能     : ウィンドウプロシジャ処理
-------------------------------------------------------------------------------*/  
/**
 * ポップアップメニュー専用ウィンドウプロシジャ処理を行う関数です。
 * 
 * @param const WIN_MSG *message \n
 *         I: ＭＡＵＩからのメッセージ \n
 * @param void *user_data \n
 *         I: ＭＡＵＩからのパラメータデータ \n
 *
 * @return void \n
 *
 * @see TrackPopupMenu()
 * @todo 2. ピリピリ暫定対策 2000.11.24
 * @todo 3. ピリピリ暫定対策 2000.11.24
 * @todo 4. 2003.11.19 NSV6:ON残り改善として、WM_CREATEﾒｯｾｰｼﾞ処理に自分以外のｳｨﾝﾄﾞｳに対して
 *       強制OFF通知処理を行う。
 * @note 
 */
void PopupMenuWndProc(const WIN_MSG *message, void *user_data)
{
	WPARAM	uParam ;
	LPARAM	lParam ;
	WIN_STATUS dragstat;				/* drag Window status */

	point 	ptMouse;

	ASSERT(message!=NULL);

/* 既に選択済みの状態の場合はメッセージ処理しない 2001.11.08 T.Shimizu↓ */
	if ( nSelectFlag == 2 ){
		return;
	}
/* 既に選択済みの状態の場合はメッセージ処理しない 2001.11.08 T.Shimizu↑ */

	/// メッセージごとの処理を行なう
	switch (message->any_win.wtype) {
	case WIN_MSG_BUTTON_DOWN:
		//todo 2
		if ( nDownPosX == message->button.position.x &&
			 nDownPosY == message->button.position.y ){
			break;
		} else {
			nDownPosX = message->button.position.x;
			nDownPosY = message->button.position.y;
		}
		//todo 2
		switch (message->button.button){
		case 1:		/* 左マウスボタン押下	*/
			if ( PNLDragChildWindow(message->button) ) {
			}
			break;
		}
		break;
	case WIN_MSG_BUTTON_UP:
		//todo 3
		nDownPosX = -1;
		nDownPosY = -1;

		/* 2001.06.12 2点押し対策(S) : NS_V11_32不具合修正 */
		ptMouse.X = (short)message->button.position.x;
		ptMouse.Y = (short)message->button.position.y;
		PNLClearSelectSysMenu( POP_MENU_NO,hWndChild, ptMouse );
		/* 2001.06.12 2点押し対策(E) : NS_V11_32不具合修正 */

		//todo 3
		switch (message->button.button){
		case 1:		/* 左マウスボタン放した	*/
			if(nSelectFlag==1){
				nSelectFlag=2;
				/// [NSV660] ﾛｸﾞｱｳﾄ監視用開始時刻再ｾｯﾄ
				pprgGlobalData->SettsLogoutLastTime();
				/* DestroyWindowはプロシージャ内で実施 2001.11.07 T.Shimizu */
				/* nSelectFlagを2に設定した場合のみDestoroyWindowする       */
				DestroyWindow(hWndChild);
				hWndChild=NULL;
			}
			break;
		}
		break;
	case WIN_MSG_EXPOSE:
		/*	描画*/
		/*	枠とかボタンとか描画する */
		/* Create the drawing context and assign it to the new window */
		agsGS = begin_paint( (HWND)hWndChild, 0, NULL );	/* プロシージャ内へ 2001.11.07 T.Shimizu */
		DrawPopUpItem(hWndChild,-1);
		end_paint(agsGS);									/* プロシージャ内へ 2001.11.07 T.Shimizu */
	    break;
	case WIN_MSG_DESTROY:
		break;
	}/* end switch */
/************************************************************************************/
/*  ユーザーメッセージ処理															*/
/************************************************************************************/
	if((message->any.type&0xff000000)) {
// 00/08/13 mod by naka (S) : パラメータ全てキューイングするように変更
		WinEmuReadParam( hWndChild, message->any.type, &uParam, &lParam);
// 00/08/13 mod by naka (E)
	} else {
		return;
	}
	switch ((message->any.type&0xff000000))
	{
	case WM_CREATE:
		/// todo 4.ﾓｰﾀﾞﾙﾎﾟｯﾌﾟｱｯﾌﾟ画面表示時、すべての画面に対して強制OFF通知処理実施
		PNLEventClearCheck(hWndChild, pprgGlobalData, pprgGlobalData->getchildrunwindow(0), 1 );
		wincmn->setnMenuTouchCnt(0);				// ﾀｯﾁｶｳﾝﾄ初期化
		break;
	case WM_CLOSE:		// 00.9.20 K.Konomi menu以外を押した時にpostされる。これにて終了
		uItemSelect = 0;
		nSelectFlag=2;
		/// [NSV660] ﾛｸﾞｱｳﾄ監視用開始時刻再ｾｯﾄ
		pprgGlobalData->SettsLogoutLastTime();
		/* DestroyWindowはプロシージャ内で実施 20001.11.07 T.Shimizu */
		DestroyWindow(hWndChild);
		hWndChild=NULL;
		break;
	default:
		break;
	}

}

/*
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
*/
/**
 * メッセージ文字列の桁数計算する関数です。
 * 
 * @param int   *len \n
 *         O: 文字列桁数を返す領域のポインタ \n
 * @param LPCWSTR   lpText \n
 *         I: メッセージ文字列のポインタ \n
 *
 * @return void \n
 *
 * @see TrackPopupMenu()
 * @note 指定文字列から最大桁数を求める(APT20-121不具合修正時追加)。 \n
 *       桁数は、バイト数で返すため半角／全角の判断を行う。
 */
static void StringLength(	int *len, 
							LPCWSTR lpText)
{
	/* 行数のカウント */
	*len  = 0;
	for( ; *lpText != '\0'; lpText++ ){
		/// 全角／半角ｺｰﾄﾞか判断しﾊﾞｲﾄ数をそれぞれｲﾝｸﾘﾒﾝﾄする
		if ( wincmn->getnSysLangType() == 0 ){
			/// システム言語が日本語：SJISコードで確認
			if ( (*lpText <  0x00A0) || (*lpText == 0xF8F0)  ||	/* 半角バイト数カウントアップ   */
#ifdef __FONT_CHECK__ /* NSV4では修正しないが将来対応するかもしれない */
				 (*lpText == 0x00B4) || (*lpText == 0x00A8)  ||	/* [´],[¨] */
				 (*lpText == 0x00B1) || (*lpText == 0x00D7)  ||	/* [±],[×] */
				 (*lpText == 0x00F7) || (*lpText == 0x00B0)  ||	/* [÷],[°] */
				 (*lpText == 0x00A7) ||							/* [§] */
#endif
			    ((*lpText >= 0xFF61) && (*lpText <= 0xFF9F)) ){
				(*len) += 1;	/* 半角 */
			} else {
				(*len) += 2;	/* 全角 */
			}
		} else {
			/// システム言語が英語：Latin1と全角コード範囲で確認
			if ( *lpText <= 0x00FF ||	/* Latin1は半角 */
				 *lpText == 0xF8F0 ||	/* 半角バイト数カウントアップ   */
				(*lpText >= 0xFF61 && *lpText <= 0xFF9F) ){
				(*len) += 1;	/* 半角 */
			} else {
				(*len) += 2;	/* 全角 */
			}
		}
	}
}

// 00/07/29 del by naka (E)
//---------------------------------------------------------------------------
//Parameters
//	hMenu		handle of shortcut menu 
//	uFlags		screen-position and mouse-button flags 
//	x			horizontal position, in screen coordinates 
//	y			vertical position, in screen coordinates 
//	nReserved	reserved, must be zero 
//	hWnd		handle of owner window 
//	prcRect		points to RECT that specifies no-dismissal area 
//Return Values
//	If the function succeeds, the return value is nonzero. 
//	If the function fails, the return value is zero. 
//	To get extended error information, call GetLastError. 
//---------------------------------------------------------------------------
/**
 * @note	2005.12.02 [NSV660] ログアウト監視用開始時刻の再設定を組み込む。
 */
BOOL	TrackPopupMenu(HMENU hMenu, UINT uFlags, int x, int y, int nReserved, 
						HWND hWnd, CONST RECT *prcRect)
{
static int	nMesBoxCnt=0;

#ifdef _LINUX
	xw::Rect winstat;
#else
	WIN_STATUS 	winstat;
#endif
	MSG 		msg;
	int		len;
	TCHAR	szTextW[36];
	static BOOL		ffst=TRUE;
	int		PopUpCnt=0;

    int i;
	USER_DATA	user_data;
	HWND		hWndTemp = hWnd;	/* 2001.11.07 */

	if( PopUpCnt>0 ) return (-1);

/* 2001.11.03 APT01-183不具合修正時影響 Add by S.Nakata(S) */
/* 既に親のｳｨﾝﾄﾞｳのCLOSE要求がﾒｯｾｰｼﾞQに入っていた場合、処理しない */
	for(i=0;i<wincmn->getnParaCount();i++){
		memcpy(&user_data,wincmn->getpUserBuf(i),sizeof(USER_DATA));
		if(user_data.hWnd == hWnd &&
			user_data.message == WM_CLOSE) {
			return(-1);
		}
	}
/* 2001.11.03 APT01-183不具合修正影響 Add by S.Nakata(E) */

	PopUpCnt++;

// 00/07/29 mod by naka (S)
	//[NSV3 Porting]
	LoadString((HINSTANCE)pprgGlobalData->getresourceinstance(), POPMENU_ID_NO, szTextW, sizeof(szTextW));
// 00/07/29 mod by naka (E)
	//[NSV3 Porting]
#ifdef _LINUX
	hWnd->win.GetRect(winstat);
#else
	win_get_win_status(&winstat, hWnd->win);
#endif

	int maxlen=len=0;
	// 表示する項目の文字列数を取得する
	for(i=0;i<uItemCount;i++) {
		/// 2003.02.14 APT02-121 中国語・韓国語だと全角・半角の判断がうまくいかないため以下で処理する
		StringLength( &len, lpItem[i].Item);
		if( maxlen < len ){
			maxlen = len ;
		}
	}

	// 2003.06.17 NSV5 ﾎﾞﾀﾝ･ﾗﾝﾌﾟ改善
	// 表示設定によりﾎﾟｯﾌﾟｱｯﾌﾟﾒﾆｭｰｻｲｽﾞを変える(V4はﾃﾞﾌｫﾙﾄ)
	GetPopupMenuSize(hMenu, maxlen, &nWidth, &nHeight, &bScroll );
	ulScrTop = 0;

/*KIMURA 2000/10/03 ポップアップメニューが画面からはみだす start*/
/* 上方向の場合は上座標－リストの高さ、下方向は下座標そのまま */
/* はみ出しはこの下のコードで調整する */
	if ( uFlags&TPM_BOTTOMALIGN ) {/* 上方向 */
		y -= nHeight;
	}
/*KIMURA 2000/10/03 ポップアップメニューが画面からはみだす end*/

	len = strlen(POP_MENU_CLASSNAME);
/*KIMURA 2000/10/03 ポップアップメニューが画面からはみだす start*/
	{
		rect frame,r;

		/* 2002.01.18 ポップアップ画面上にポップアップメニューが正常に表示されない不具合対策 */
//[NSV3 Porting]
#ifdef _LINUX
		xw::Rect rootstat;
		wincmn->getroot_hwnd()->root.GetRect(rootstat);
#else
		WIN_STATUS 	rootstat;
		win_get_win_status(&rootstat, wincmn->getroot_hwnd()->root);
#endif
		/* ٰĳ���޳�̽ð�����擾���A�e�̍��W����̑��Έʒu���v�Z���� */
		set_rect( &frame, rootstat.x, rootstat.y, rootstat.width-1, rootstat.height-1 );
		x += winstat.x;
		y += winstat.y;
		set_rect( &r, x, y, x+nWidth-1, y+nHeight-1 );
		/* ベースに入るよう座標調整 */
		attach_rect_in_rect( frame, &r );
		x = r.Xmin;
		y = r.Ymin;
	}
/*KIMURA 2000/10/03 ポップアップメニューが画面からはみだす end*/
//================================================================
// [NSV3 Porting] <Passing current window instead of root window>
//================================================================
#ifndef _LINUX
	hWndChild = CreateWindow(szTextW, NULL,
                         WS_VISIBLE | WS_CHILD,
/*                         WS_VISIBLE | WS_CHILD | WS_SYSMENU,*/
	                     x,y,
						 nWidth,nHeight,
/* 2002.01.18 mod by S.Nakata : 親をベースウィンドウにする*/
						 hWnd, NULL, NULL, NULL);
#else
	hWndChild = CreateWindow(szTextW, NULL,
			WS_VISIBLE | WS_CHILD,
			/*                         WS_VISIBLE | WS_CHILD | WS_SYSMENU,*/
			x,y,
			nWidth,nHeight,
			/* 2002.01.18 mod by S.Nakata : �e���x�[�X�E�B���h�E�ɂ��� */
			wincmn->getroot_hwnd(), NULL, NULL, NULL);
#endif
	nSelectFlag = 0;
	uItemSelect = 0;
	/* Create the drawing context and assign it to the new window */
	/* begin_paintはWM_EXPOSEで行う 2001.11.07 T.Shimizu */
	//	メッセージループ
    while (GetMessage(&msg,
    				   hWndChild,
    				   0, 0) == TRUE)
	{
		DispatchMessage(&msg);
		if(nSelectFlag>=2){
			break;
		}
	}
	/* end_paintはWM_EXPOSEで行う 2001.11.07 T.Shimizu */
	/* DestroyWindowはプロシージャ内で実施 2001.11.07 T.Shimizu */
	PopUpCnt=0;

	/* hWndが壊れる件、調査中のため暫定 2001.11.07 T.Shimizu */
	hWndTemp->win.SetFocus();		// 00.11.1 K.Konomi Keyboard focusを元のWindowにセットする

// 2004-06-01	データログの読み出しのポップアップ高速化
	nExtFunc = 0;
	pExtFunc = NULL;

	/* スクリーンセーバー時間リセット 2002.05.26 S.Nakata */
	/// fScreenSaverは、ｽｸﾘｰﾝｾｰﾊﾞ制御ﾌﾗｸﾞ。ｽｸﾘｰﾝｾｰﾊﾞを制御実行しているのは、SB/SWﾀｲﾏｰ処理(PNLCommTimerProc)
	/// でfScreenSaverﾌﾗｸﾞの状態とStartTimeからの経過時間により実行される。
	/// fScreenSaverフラグの取りうる値
	/// ０：スクリーンセーバを使用しない
	/// １：スクリーンセーバを使用する。監視状態(StartTimeからの経過時間を監視）
	/// ２：スクリーンセーバを使用する。スクリーンセーバ中（画面ﾀｯﾁ操作で監視状態にする）
	if ( wincmn->getfScreenSaver() ) {
		/// 監視状態かｽｸﾘｰﾝｾｰﾊﾞ中なので、再度MSGBOXを閉じた時点からｽｸﾘｰﾝｾｰﾊﾞ中を監視状態にし
		/// 開始時間をﾘｾｯﾄする。
		wincmn->setfScreenSaver(1);
		time(wincmn->getpStartTime());
	}
	/// [NSV660] ﾛｸﾞｱｳﾄ監視用開始時刻再ｾｯﾄ
	pprgGlobalData->SettsLogoutLastTime();

	return( uItemSelect );
}


// 2004-06-01	データログの読み出しのポップアップ高速化
void InitPopupMenu(int nExt, void *pExt)
{
	nExtFunc = nExt;
	pExtFunc = pExt;
}
