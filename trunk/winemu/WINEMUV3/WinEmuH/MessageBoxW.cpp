// @(h) MessageBoxW.C	ver 02.00 ( 2001.08.16 清水　剛 )
// @(h) MessageBoxW.C	ver 01.10 ( 2001.03.14 清水　剛 )
// @(h) MessageBoxW.C	β52      ( 2000.11.25 S.Nakata  )
// @(h) MessageBoxW.C	00.10.18 K.Konomi touch 音サポート
// @(h) MessageBoxW.C	[SAKAUE_2000_10_17  メッセージボックス幅を100から120に変更]
// @(h) MessageBoxW.C	ver 01.01 ( 2000.10.10 s.nakamura )
// @(h) MessageBoxW.C	ver 01.01 ( 2000.09.01 清水　剛 )
// @(h) MessageBoxW.C

// @(s) Windows-NT emulate function module. (MessageBox)

// 修正履歴:xx/xx/xx 新規
// 01.08.16 データブロック用の[本体/CF/ｷｬﾝｾﾙ]タイプを追加 T.Shimizu
// 01.05.18 ブザー消音時に情報保持フラグをクリア T.Shimizu
// 00.12.14 文字列をLoadString関数のものを使用するように修正 S.Nakata
// 00.11.28 画面枠を超えたら、TOP座標を０から表示するように修正 S.Nakata
// 00.11.25 ﾌﾞｻﾞｰ音のﾌﾗｸﾞ確認をANDして確認するように修正 S.Nakata
// 00.11.18 外枠、ボタンの立体化処理 T.Shimizu
// 00.10.24 nNowMsgBox MessageBoxW表示中フラグ追加 s.nakamura
// 00.10.24 MessageBoxW表示したらスクリーンセーバ解除する処理を追加 s.nakamura
// 00.10.10 エラービープ中にSWによるビープが走らないよう制御 s.nakamura 
// 2000.09.01 デフォルトボタン用のボタン内側矩形描画削除
// 2000.09.08 ERRONでエラーアイコン時のブザー鳴動追加
// 2000.9.10  MsgBoxの多重起動(最大10まで)に対応
/* 2000/09/29 KIMURA 再試行が英語になっている */
/* 2000_09_30 SAKAUEメッセージがない場合のデフォルトの高さを20→22に変更 */
/*
//===========================================================================
// Intacore for OS-9
// Windows-NT emulate function module.
// Auther: K. Hara (Aug.12.'99)
//===========================================================================
// MessageBox 
//	The function creates, displays, and operates a message box. 
//	The message box contains an application-defined message and title, 
//	plus any combination of predefined icons and push buttons. 
//===========================================================================
*/
// ============================================================================
// [NSV3 Porting]	Date: 2019.07.18	Ver 02.01	Agiliad Technologies
// ============================================================================
#include "runv3commoninclude.h"

#include "RCDLLH.h"			//included
#define MB_ICONMASK                 0x000000F0L			//need to define from WINUSER.H

#include "apthwchk.h"		/* エラーアイコン時のブザー鳴動用	2000.09.08 */
#include "t_buzzer.h"		/* ブザーAPI追加       				2001.05.14 */

#ifdef DMALLOC
#include "dmalloc.h"
#endif

#define MES_BOX_WIDTH_Q	318
#define MES_BOX_WIDTH	400
#define MES_BTN_WIDTH	60
#define MES_BTN_WIDTH_L	96
#ifndef _LINUX// [NSV3 Porting]: USB storage Implementation
#define MES_BTN_HEIGHT	30
#else
#define MES_BTN_HEIGHT	34
#endif
#define MES_BTN_OFF		10
#define MES_BOX_CLASSNAME	"MessageBox"
#define MAKE_ICON_PATH       "/fr0/run"

// ==========================================================================
//	変数宣言
// ==========================================================================
extern COMMON_DATA 			*wincmn;
extern PPANEL_RUN_GLOBAL    pprgGlobalData;		//	アプリケーション共通外部変数

// ==========================================================================
//	関数宣言
// ==========================================================================
extern BOOL PNLClearSelectSysMenu( int  nDialogNo, HWND	hwnd,point 	ptMouse);

//==================================================================================
// [NSV3 Porting] Done to resolve the dot issue at edge of message box,11196 scr-24
//==================================================================================
#ifdef _LINUX
extern void DrawPointWithColor(void* agswin, int x, int y, unsigned long foreground);
#endif/*_LINUX*/
#ifdef _LINUX						// NSV3 Porting: USB support
extern int IsUSBDestination(char* str);
#endif
/**
 ......
 @Todo 1.	ピリピリ暫定対策 2000.11.24
*/

//todo 1
static short nDownPosX;
static short nDownPosY;
//todo 1


typedef struct _BTNSEL {
	rect rect;
} BTNSEL;

static BTNSEL MesBtnSel[MAX_MSG_WIN][3]={0};

/*
//---------------------------------------------------------------------------
//Parameters
//	hWnd		handle of owner window
//	lpText		address of text in message box
//	lpCaption	address of title of message box
//	uType		style of message box
//Return Values
//	The return value is zero if there is not enough memory to create the message box.
//	If the function succeeds, the return value is one of the following menu-item
//	values returned by the dialog box:
//	 Value		Meaning
//	 IDABORT 	Abort button was selected.
//	 IDCANCEL 	Cancel button was selected.
//	 IDIGNORE	Ignore button was selected.
//	 IDNO		No button was selected.
//	 IDOK		OK button was selected.
//	 IDRETRY 	Retry button was selected.
//	 IDYES 		Yes button was selected.
//
//	If a message box has a Cancel button, the function returns the IDCANCEL
//	value if either the ESC key is pressed or the Cancel button is selected.
//	If the message box has no Cancel button, pressing ESC has no effect.
//---------------------------------------------------------------------------
*/
static int		nMesBoxCnt=0;
static HWND		hWndChild[MAX_MSG_WIN];
static LPCWSTR lpWkText[MAX_MSG_WIN];
static LPCWSTR lpWkCaption[MAX_MSG_WIN];
static UINT 	uWkType[MAX_MSG_WIN];
static int nID[MAX_MSG_WIN];
static int nID0;
static int x[MAX_MSG_WIN],y[MAX_MSG_WIN];
static int nWidth[MAX_MSG_WIN], nHeight[MAX_MSG_WIN];

static int nIDKeep[MAX_MSG_WIN];

void WINAPI IPSSDrawCaptionMes(void *pHandle, HWND hWnd, AGSWINDOW_SYS *agsGS, RECT *r, IPSS_CAPTION *pCaption, TCHAR *pszString );

/*
//
//  機能     : アイコン描画
//
//  機能説明 : ＶＥＣ形式ファイルをアイコン表示する
//
//  返り値   : TRUE ： 成功 ／ FALSE：失敗
//
*/
static void DrawVecIcon( AGSWINDOW_SYS *agsGS,
						 char *pcVecFile,
						 rect *pr )
{
	rect rBounds;
	rect rectView;
	rect rView;
	disp_item *pItemList;
	vect_fd	*pfd = ged_open_vect( pcVecFile, READ_ONLY );
#if DEBUGMASK & DEBUG0
if ( pfd==0 )
	printf( "Vec File Open Error!!!\n" );
#endif /* DEBUGMASK & DEBUG0 */

ASSERT(agsGS != NULL);
ASSERT(pr != NULL);

	if( pfd == 0 ) return;

	// ルートの領域確保
	if( (pItemList = (disp_item *)calloc( 1, sizeof(disp_item) )) == NULL ) {
		(void)ged_close_vect( pfd );
		return;
	}
	// ターミネータの設定.
	pItemList->nxt_item  = pItemList;
	pItemList->last_item = pItemList;

	// データのロード
	push_graphics(agsGS);
	set_rect( &rBounds, pr->Xmin, pr->Ymin, pr->Xmax, pr->Ymax );
	if( !ged_get_disp_item2( agsGS, pItemList, pfd, 1, &rectView, &rBounds ) ) {
		(void)ged_close_vect( pfd );
		free( pItemList );	pItemList = NULL;
	TRACE0(("Vec File Data Load Error!!!\n"));
		return;
	}
	(void)ged_close_vect( pfd );

	//	T.Sota	形状指定クリップ対策
	rView.Xmin = 0;
	rView.Ymin = 0;
	rView.Xmax = agsGS->rectView.Xmax - agsGS->rectView.Xmin;
	rView.Ymax = agsGS->rectView.Ymax - agsGS->rectView.Ymin;

	virtual_rect( agsGS, &rView );
	set_virtual(agsGS );
	ged_map_disp_item( agsGS, pItemList, rectView, rBounds );
	(void)ged_draw_disp_item( agsGS, pItemList, &rBounds );

	set_local( agsGS );

	pItemList->last_item->nxt_item = NULL;
	ged_free_disp_item( agsGS, pItemList->nxt_item  );
	free( pItemList );
	pItemList = NULL;
	pop_graphics(agsGS);
}
/*
//
//  機能     : ボタン描画
//
//  機能説明 : ボタンを描画する
//
//  返り値   : TRUE ： 成功 ／ FALSE：失敗
//
//  備考     :
//
*/
/**
 * メッセージダイアログの描画を行う関数である。 \n
 * @param	HWND hWnd \n
 * 			I: 対象ウィンドウ・ハンドル \n
 * @param	UINT dwStyle \n
 * 			I: ボタン表示タイプ(MB_OK/MB_RETRYCANCEL/MB_YESNO/MB_OKCANCEL/MB_YESNOCANCEL/MB_ABORTRETRYIGNORE/MB_FROMCFCANCEL)
 * @param	AGSWINDOW_SYS *agsGS \n
 * 			I: Genifaハンドル \n
 * @param	int nWndNo \n
 * 			I: 対象ウィンドウ番号\n
 * @return	BOOL \n
 *			TRUE :正常終了 \n
 *			FALSE:異常終了 \n
 * @see		MessageBoxWndProc() \n
 * @todo 1.	2006.02.28	[NSV660]APT05-050対応 \n
 * @todo 2.	2007.11.29	[NSV700M]松下PDP対応ｱﾗｰﾑﾗﾀﾞｰﾓﾆﾀ連動対応
 */
static BOOL DrawButton(	HWND  hwnd,
						DWORD dwStyle,
						AGSWINDOW_SYS *agsGS,
						int nWndNo)
{
	int		i,cnt;
	int 	left,top,right,bottom, left_org,top_org;
	int		w,h,ww;
	int		len;
	RECT	rCap;
	IPSS_CAPTION Cap;
	TCHAR	szTextW[STRING_MAX];
	short	cth,cx,cy;
	rect	r;
	/*todo 2. 2008.01.19 [NSV700M]*/
	PANEL_USER_DLL	pudData;
	IPSS_CAPTION	pCaption;
	/*共通情報設定*/
	pudData.setprwGlobal(pprgGlobalData->getchildrunwindow(0));
	pudData.setprgGlobal(pprgGlobalData);
	/*ﾌｫﾝﾄ情報設定*/
//#ifdef _OS9000
	_stprintf(pCaption.font.szFontName, "Standard");		// 00.9.27 K.Konomi ﾌｫﾝﾄ名修正
//#else
//	_tcscpy(pCaption.font.szFontName, TEXT("ＭＳ ゴシック"));
//#endif /*OS9000*/
	pCaption.font.nFontPoint = 8;
	pCaption.font.wFontStyle = 0;

	// 00.9.20 K.Konomi Button captionの位置計算を修正
	/* ボタン表示により表示位置計算 */
	switch(uWkType[nWndNo]&0x0000000fL){
	case MB_OK 			:
		cnt = 1;
		left_org = left = (nWidth[nWndNo]/2)-(MES_BTN_WIDTH/2);
		top_org = top = nHeight[nWndNo] - 60;
		break;
	case MB_RETRYCANCEL :
	case MB_YESNO      	:
	case MB_OKCANCEL  	:
		cnt = 2;
		left_org = left = (nWidth[nWndNo]/2)-(MES_BTN_OFF/2)-MES_BTN_WIDTH;
		top_org = top = nHeight[nWndNo] - 60;
		ww = MES_BTN_WIDTH+MES_BTN_OFF;
		break;
	case MB_YESNOCANCEL	:
	case MB_ABORTRETRYIGNORE :
		cnt = 3;
		left_org = left = (nWidth[nWndNo]/2)-(MES_BTN_WIDTH/2)-MES_BTN_OFF-MES_BTN_WIDTH;
		top_org = top = nHeight[nWndNo] - 60;
		ww = MES_BTN_WIDTH+MES_BTN_OFF;
		break;
	case MB_FROMCFCANCEL:		/* DataBlock用 2001.08.16 T.Shimizu */
		cnt = 3;
		left_org = left = (nWidth[nWndNo]/2)-(MES_BTN_WIDTH_L/2)-MES_BTN_OFF-MES_BTN_WIDTH_L;
		top_org = top = nHeight[nWndNo] - 60;
		ww = MES_BTN_WIDTH_L+MES_BTN_OFF;
		break;
	case MB_LDRSCRCANCEL:		/* todo 2. [NSV700M]ｱﾗｰﾑﾗﾀﾞｰﾓﾆﾀ連動用 ｱﾗｰﾑﾗﾀﾞｰﾓﾆﾀ/画面切換/ｷｬﾝｾﾙ */
		cnt = 3;
		/*最長の表示文字列を取得*/
		len = LoadString((HINSTANCE)pprgGlobalData->getresourceinstance(), IDS_SCRCHG_BTN_LDR, szTextW, sizeof(szTextW));
		/*取得した文字列の長さ取得*/
		len = IPSSGetStringWidth((void*)&pudData, &pCaption, szTextW);
		if (MES_BTN_WIDTH_L > len) {
			len = MES_BTN_WIDTH_L;
		}
		/*立体枠の大きさ分加算*/
		len += 4;
		ww = len + MES_BTN_OFF;
		left_org = left = (nWidth[nWndNo]/2)-(len/2)-MES_BTN_OFF-len;
		top_org = top = nHeight[nWndNo] - 60;
		break;
	default :
		TRACE0(("MessageBox Not ID=%d\n", uWkType[nWndNo]));
		return FALSE;
	}

	w = MES_BTN_WIDTH;
	h = MES_BTN_HEIGHT;
	/* DataBlock用 2001.12.18 T.Shimizu */
	if( (uWkType[nWndNo]&0x0000000fL)==MB_FROMCFCANCEL ){
		w = MES_BTN_WIDTH_L;
	}
	/* todo 2. [NSV700M] */
	else if( (uWkType[nWndNo]&0x0000000fL)==MB_LDRSCRCANCEL ){
		w = len;
	}

	// lock-unlockは部品単位で行う 2000.06.27
	GsLockDctx( agsGS, 0, x[nWndNo], y[nWndNo], nWidth[nWndNo], nHeight[nWndNo] );

	// 背景描画
	cth = GetSystemMetrics(SM_CYMINIMIZED);		/* 30 dot*/
	set_rect( &r, 2, cth, nWidth[nWndNo]-3, nHeight[nWndNo]-3 );
	draw_rect( agsGS, &r, -1, 7, 7, 1, agsREP );

	/* ボタン表示 */
	pen_size(agsGS, 1, 1 );
	for(i=0;i<cnt;i++){

		set_rect(&MesBtnSel[nWndNo][i].rect, left, top, left+w, top+h );
		draw_rect( agsGS, &MesBtnSel[nWndNo][i].rect, 0, 7, 7, 1, agsREP );
		/* 立体枠にする */
		pen_color( agsGS, 15 );
		move_to( agsGS, left+1,   top+h-1 );
		line_to( agsGS, left+1,   top+1 );
		line_to( agsGS, left+w-1, top+1 );
		pen_color( agsGS, 8 );
		move_to( agsGS, left+w-1, top+2 );
		line_to( agsGS, left+w-1, top+h-1 );
		line_to( agsGS, left+2,   top+h-1 );

		left += ww;

	}
	cx = GetSystemMetrics(SM_CXFRAME);			/* 2 dot */
	cy = GetSystemMetrics(SM_CYFRAME);			/* 2 dot */
	/* タイトルバー表示 */
	set_rect(&r, 1, 1, nWidth[nWndNo]-2, cth-1 );
	draw_rect( agsGS, &r, WIN_COLOR_BLACK, WIN_TITLE_COLOR, WIN_TITLE_COLOR, 1, agsREP );
	/* 右上隅のClose button表示 */
	set_rect(&r, nWidth[nWndNo]-cth-1, 1, nWidth[nWndNo]-2, cth-1 );
	draw_rect( agsGS, &r, WIN_COLOR_BLACK, WIN_BACK_COLOR, WIN_BACK_COLOR, 1, agsREP );

	/* 矩形が×の後に描かれる場合があるので待つ処理を入れる 2003.02.20 */
	drw_gdc_sync( agsGS->drwctx );
//[NSV3 Porting]: added change for close button drawing	issue 10470 resolved
#ifndef _LINUX
	move_to( agsGS, nWidth[nWndNo]-cth-cx+1, cy-1 );
	line_to( agsGS, nWidth[nWndNo]-cx+1, cth );
	move_to( agsGS, nWidth[nWndNo]-cth-cx+1, cth-1 );
	line_to( agsGS, nWidth[nWndNo]-cx, cy-1 );
#else
	int Xmid = ((nWidth[nWndNo]-cx+1) - (nWidth[nWndNo]-cth-cx))/2;
	int Ymid = ((cth) - (cy-2))/2;
	move_to( agsGS, nWidth[nWndNo]-cth-cx, cy-2 );
	line_to(agsGS, ((nWidth[nWndNo]-cth-cx) + Xmid), ((cy-2)+Ymid));
	move_to( agsGS, ((nWidth[nWndNo]-cth-cx) + Xmid+1), ((cy-2)+Ymid) );
	line_to( agsGS, nWidth[nWndNo]-cx+1, cth );
	XPoints_dmy Xpt;
	Xpt.x = ((nWidth[nWndNo]-cth-cx) + Xmid);
	Xpt.y = ((cy-2)+Ymid);
	DrawPoint(agsGS,&Xpt,1);
	move_to( agsGS, nWidth[nWndNo]-cx+1, cy-2 );
	line_to( agsGS, ((nWidth[nWndNo]-cx+1)-Xmid), ((cy-2)+ Ymid));
	move_to( agsGS, ((nWidth[nWndNo]-cx+1)-Xmid-1), ((cy-2)+ Ymid));
	line_to( agsGS, nWidth[nWndNo]-cth-cx+1, cth-1 );
#endif

	/* 立体枠にする */
	pen_color( agsGS, 7 );
	move_to( agsGS, 0, nHeight[nWndNo]-1 );
	line_to( agsGS, 0, 0 );
	line_to( agsGS, nWidth[nWndNo]-1, 0 );
	pen_color( agsGS, 0 );
	move_to( agsGS, nWidth[nWndNo]-1, 0 );
	line_to( agsGS, nWidth[nWndNo]-1, nHeight[nWndNo]-1 );
	line_to( agsGS, 1, nHeight[nWndNo]-1 );

	pen_color( agsGS, 15 );
	move_to( agsGS, 1, nHeight[nWndNo]-2 );
	line_to( agsGS, 1, 1 );
	line_to( agsGS, nWidth[nWndNo]-2, 1 );
	pen_color( agsGS, 8 );
	move_to( agsGS, nWidth[nWndNo]-2, 1 );
	line_to( agsGS, nWidth[nWndNo]-2, nHeight[nWndNo]-2 );
	line_to( agsGS, 2, nHeight[nWndNo]-2 );

//==================================================================================
// [NSV3 Porting] Done to resolve the dot issue at edge of message box,11196 scr-24
//==================================================================================
#ifdef _LINUX
	xw::Rect rectWin;
	agsGS->win.GetRect(rectWin);
	DrawPointWithColor(agsGS, rectWin.width-1, rectWin.height-1,agsGS->pix[0]);
	DrawPointWithColor(agsGS, 0, rectWin.height-1,agsGS->pix[7]);
#endif/*_LINUX*/
	/*　文字列表示設定 */
	Cap.nCaptionAttrH=CAPTION_ATTR_LEFT;
	Cap.nCaptionOfstH=0;
	Cap.nCaptionAttrV=CAPTION_ATTR_CENTER;
	Cap.nCaptionOfstV=0;
	Cap.font.wFontStyle=FONT_STYLE_BOLD;
	Cap.font.nFontPoint=(short)(min(h*0.9,w/3));
	_stprintf((TCHAR*)Cap.font.szFontName,"Standard");

	/* タイトル表示 */
	Cap.font.bFontColor=(BYTE)WIN_COLOR_WHITE;
	rCap.left=10;
	rCap.right=nWidth[nWndNo]-(cth+1);			// DB5652不具合対応:ﾀｲﾄﾙが×のところまではみ出すためその分差し引く
	rCap.top=7;
	rCap.bottom=25;
	IPSSDrawCaptionMes(NULL,hwnd,agsGS,&rCap,&Cap,(TCHAR *)lpWkCaption[nWndNo]);

	/* メッセージ表示 */
	Cap.font.bFontColor=(BYTE)WIN_COLOR_BLACK;
	Cap.nCaptionAttrH=CAPTION_ATTR_LEFT;		// 00.9.20 K.Konomi 左詰め

	/* NSV5:QVGAの場合は小さいMsgBoxを表示する */
	if ( wincmn->getcResolution() == 'Q' ){
		rCap.left=48;
		rCap.right=nWidth[nWndNo]-8;
		rCap.top=10;
		rCap.bottom=top_org+20;
	} else {
		rCap.left=70;
		rCap.right=nWidth[nWndNo]-40;
		rCap.top=10;
		rCap.bottom=top_org+20;
	}

	/* 高さがﾍﾞｰｽ画面の最大高さを超えた場合、文字の各位置を上寄せで表示する */
	if( rCap.bottom > GetSystemMetrics(SM_CYSCREEN) ) {
		rCap.top=50;								// 00.11.28 S.Nakata 銘板の位置 縦上座標
	    Cap.nCaptionAttrV=CAPTION_ATTR_TOP;         // 00.11.28 S.Nakata 銘板の位置 縦上寄せ
		TRACE0(("Message top=%d,bottom=%d\n", rCap.top, rCap.bottom));
	}

	TRACE0(("Message ags=%p,lpWktext=%04X,top=%d,bottom=%d,len=%d\n",
			agsGS, lpWkText[nWndNo][0], rCap.top, rCap.bottom,
			lstrlen((TCHAR *)lpWkText[nWndNo])));
	IPSSDrawCaptionMes(NULL,hwnd,agsGS,&rCap,&Cap,(TCHAR *)lpWkText[nWndNo]);

	TRACE0(("uWkType 0x%x\n", uWkType[nWndNo]));

	rCap.left=left_org;
	rCap.right=left_org+w;
	rCap.top=top_org;
	rCap.bottom=top_org+h;
	Cap.nCaptionAttrH=CAPTION_ATTR_CENTER;		// 00.9.20 K.Konomi 中央
	for(i=0;i<cnt;i++){

		/* 00.12.14 mod by Nakata:static文字列からLoadStringより取得するように変更
		/// ﾀｲﾌﾟ毎にﾎﾞﾀﾝ表示文字列取得
		*/
		switch(uWkType[nWndNo]&0x0000000fL){
		case MB_RETRYCANCEL :
			if( i== 0 )
				len = LoadString((HINSTANCE)pprgGlobalData->getresourceinstance(), RETRY_ID_NO, szTextW, sizeof(szTextW));
			else
				len = LoadString((HINSTANCE)pprgGlobalData->getresourceinstance(), CANCEL_ID_NO, szTextW, sizeof(szTextW));
			break;
		case MB_YESNO :
			if( i== 0 ){
				len = LoadString((HINSTANCE)pprgGlobalData->getresourceinstance(), YES_ID_NO, szTextW, sizeof(szTextW)); // For Testing: affecting calling stack
				//len = 19;
			}
			else
			{
				len = LoadString((HINSTANCE)pprgGlobalData->getresourceinstance(), NO_ID_NO, szTextW, sizeof(szTextW)); // For Testing: affecting calling stack
				//len = 19;
			}
			break;
		case MB_OKCANCEL :
			if( i== 0 )
				len = LoadString((HINSTANCE)pprgGlobalData->getresourceinstance(), OK_ID_NO, szTextW, sizeof(szTextW));
			else
				len = LoadString((HINSTANCE)pprgGlobalData->getresourceinstance(), CANCEL_ID_NO, szTextW, sizeof(szTextW));
			break;
		case MB_OK :
			len = LoadString((HINSTANCE)pprgGlobalData->getresourceinstance(), OK_ID_NO, szTextW, sizeof(szTextW));
			break;
		case MB_YESNOCANCEL :
			switch (i) {
			case 0:				/* はい 	*/
				len = LoadString((HINSTANCE)pprgGlobalData->getresourceinstance(), YES_ID_NO, szTextW, sizeof(szTextW));
				break;
			case 1:				/* いいえ 	*/
				len = LoadString((HINSTANCE)pprgGlobalData->getresourceinstance(), NO_ID_NO, szTextW, sizeof(szTextW));
				break;
			default:			/* ｷｬﾝｾﾙ */
				len = LoadString((HINSTANCE)pprgGlobalData->getresourceinstance(), CANCEL_ID_NO, szTextW, sizeof(szTextW));
				break;
			}
			break;
		case MB_ABORTRETRYIGNORE :
			switch (i) {
			case 0:				/* 中止 	*/
				len = LoadString((HINSTANCE)pprgGlobalData->getresourceinstance(), ABORT_ID_NO, szTextW, sizeof(szTextW));
				break;
			case 1:				/* 再試行 	*/
//todo 1.	2006.02.28	[NSV660]APT05-050対応 \n
				len = LoadString((HINSTANCE)pprgGlobalData->getresourceinstance(), RETRY_ID_NO, szTextW, sizeof(szTextW));
				break;
			default:			/* 無視 	*/
//todo 1.	2006.02.28	[NSV660]APT05-050対応 \n
				len = LoadString((HINSTANCE)pprgGlobalData->getresourceinstance(), IGNORE_ID_NO, szTextW, sizeof(szTextW));
				break;
			}
			break;
		case MB_FROMCFCANCEL :	/* DataBlock用 2001.08.16 T.Shimizu */
			switch (i) {
			case 0:				/* 本体 (FROM) */
				len = LoadString((HINSTANCE)pprgGlobalData->getresourceinstance(), FROM_ID_NO, szTextW, sizeof(szTextW));
				break;
			case 1:				/* CF */
#ifndef _LINUX					// NSV3 Porting: Label displaying External Storage instead of Memory Card
				len = LoadString((HINSTANCE)pprgGlobalData->getresourceinstance(), CF_ID_NO, szTextW, sizeof(szTextW));
#else
				if(IsUSBDestination("DataBlock"))
					//TODO(NB_V1):SDカード対応する
					len = LoadString((HINSTANCE)pprgGlobalData->getresourceinstance(), USB_ID_NO, szTextW, sizeof(szTextW));
				else
#ifdef NB_V1//暫定対応：ボタンの表記変更
					len = LoadString((HINSTANCE)pprgGlobalData->getresourceinstance(), USB_ID_NO, szTextW, sizeof(szTextW));
#else
					len = LoadString((HINSTANCE)pprgGlobalData->getresourceinstance(), CF_ID_NO, szTextW, sizeof(szTextW));
#endif//NB_V1:暫定対応

					
#endif
				break;
			default:			/* ｷｬﾝｾﾙ */
				len = LoadString((HINSTANCE)pprgGlobalData->getresourceinstance(), CANCEL_ID_NO, szTextW, sizeof(szTextW));
				break;
			}
			break;
		case MB_LDRSCRCANCEL :	/* todo 2. [NSV700M]ｱﾗｰﾑ連動ﾗﾀﾞｰﾓﾆﾀ起動用 */
			switch (i) {
			case 0:				/* ﾗﾀﾞｰﾓﾆﾀ起動 */
				len = LoadString((HINSTANCE)pprgGlobalData->getresourceinstance(), IDS_SCRCHG_BTN_LDR, szTextW, sizeof(szTextW));
				break;
			case 1:				/* 画面切換 */
				len = LoadString((HINSTANCE)pprgGlobalData->getresourceinstance(), IDS_SCRCHG_BTN_SCR, szTextW, sizeof(szTextW));
				break;
			default:			/* ｷｬﾝｾﾙ */
				len = LoadString((HINSTANCE)pprgGlobalData->getresourceinstance(), IDS_SCRCHG_BTN_CANCEL, szTextW, sizeof(szTextW));
				break;
			}
			break;
		}

		TRACE0(("Message ags=%p, szkTextW=%04X, len=%d\n",
				agsGS, szTextW[0], len));
		IPSSDrawCaptionMes(NULL,hwnd,agsGS,&rCap,&Cap,szTextW);
		TRACE0(("Message IPSSDrawCaption End\n"));

		rCap.left += ww;
		rCap.right=rCap.left+w;

	}

	// アイコン表示
	if ( uWkType[nWndNo] & MB_ICONMASK ){
		char	szIconFile[50];
		rect	r;

		/* 00.11.28 高さがｳｨﾝﾄﾞｳ高さを超えていたら、個定位置に表示 */
		if( nHeight[nWndNo] > GetSystemMetrics(SM_CYSCREEN) ) {
			top    = 100;
			bottom = 133;
			TRACE0(("Message Height=%d,top=%d\n", nHeight[nWndNo], top));
		} else {
			top    = ( nHeight[nWndNo] / 2 ) - 33;
			bottom = ( nHeight[nWndNo] / 2 );
		}

		/* NSV5:QVGAの場合は小さいMsgBoxを表示する */
		if ( wincmn->getcResolution() == 'Q' ){
			left   = 8;
			right  = 41;
		} else {
			left   = 20;
			right  = 53;
		}

		set_rect( &r, (short)left, (short)top, (short)right, (short)bottom );
		switch(uWkType[nWndNo] & MB_ICONMASK){
		case MB_ICONASTERISK :		// i
			sprintf( szIconFile, "%s/MESICO_I.VEC", MAKE_ICON_PATH );
			break;
		case MB_ICONEXCLAMATION :	// !
			sprintf( szIconFile, "%s/MESICO_E.VEC", MAKE_ICON_PATH );
			break;
		case MB_ICONHAND :			// STOP
			sprintf( szIconFile, "%s/MESICO_S.VEC", MAKE_ICON_PATH );
			break;
		case MB_ICONQUESTION :		// ?
			sprintf( szIconFile, "%s/MESICO_Q.VEC", MAKE_ICON_PATH );
			break;
		default:
			szIconFile[0] = 0;
			break;
		}
		if ( szIconFile[0] != 0 ){
			TRACE0(("ICON NAME = %s\n", szIconFile));
			DrawVecIcon( agsGS, szIconFile, &r );
		
		}
	}

	// lock-unlockは部品単位で行う 2000.06.27
	////XFlush( agsGS->windev.get() ); For Testing
	GsUnlockDctx( agsGS );

	return TRUE;
}


/*
//
//  機能     : ドラッグウィンドウ処理
//
//  機能説明 : 子画面がドラッグされたか調べる
//
//  返り値   : TRUE ： 成功 ／ FALSE：失敗
//
//  備考     :
//
*/
static WIN_ID	drag_win = NULL;
static short	nDragOn = 0;
static short	nSelected = 0;
static BOOL PNLDragChildWindow(HWND  hwnd ,
							   WIN_MSG_TYPE wtype,
							   MSG_WIN_BUTTON button)
{
	//WIN_STATUS 	winstat;
	xw::Rect winstat;
	int			cy;


	TRACE0(("PNLDragChildWindow MOVE (%d,%d) root(%d,%d)\n",
			button.position.x, button.position.y,
			button.root_pos.x, button.root_pos.y));

	switch (wtype){
		case WIN_MSG_BUTTON_DOWN:
			/* 最初にタイトルバータッチされた */
			if (drag_win==NULL){

				/* APT01-206 メッセージボックスが最前面にならなかった時の対策 2002.04.08 T.Shimizu */
				SetForegroundWindow(hwnd);

				cy = GetSystemMetrics(SM_CYMINIMIZED);
//				win_get_win_status(&winstat, hwnd->win);		//TBD [NSV3 Porting]
				hwnd->win.GetRect(winstat);
				if(button.position.x >= 0 &&
				   button.position.x <= winstat.width &&
				   button.position.y >= 0 &&
				   button.position.y <= 0+cy ) {

					if(button.position.x >= winstat.width-cy &&
					   button.position.x <= winstat.width &&
					   button.position.y >= 0 &&
					   button.position.y <= cy ) {		// 00.9.9 右上の×をタッチした
						nDragOn = 11;
						wincmn->sethWnd4MoveMsgBox(NULL);		// 00.10.2 K.Konomi MsgBoxの移動
						// 00.10.18 K.Konomi タッチオン時にﾌﾞｻﾞｰを鳴らす
						if( wincmn->getfTouchSound() && !wincmn->getnNowErrorBeep()) {
							wincmn->setwParam(1);
							MessageBeep(MB_ICONASTERISK);
						}
		      			return (TRUE);
					}
					/* 画面データ確認で画面無しメッセージの場合は移動禁止 2000.11.03 */
					if ( wincmn->getnSysMenuFlag() == SYS_MENU_SAMPLE ){
						wincmn->sethWnd4MoveMsgBox(NULL);
						return(FALSE);
					}
					/* 移動禁止中 2000.12.06 */
					if ( wincmn->getnNoMoveMsgBox()){
						wincmn->sethWnd4MoveMsgBox(NULL);
						return(FALSE);
					}
					if(wincmn->getChild_Dataaddr(0)->child_hwnd == NULL)	// 00.10.18 K.Konomi Baseが無い時は(Proj error)移動しない
						return(FALSE);
					if(nMesBoxCnt > 1)		// 00.11.30 K.Konomi 複数のMsgBox表示時は移動しない
						return(FALSE);
					/*todo 1. [NSV810]CB120,121対応 ﾍﾞｰｽ画面が読みだされているかﾁｪｯｸし、移動できないようにする*/
					PPANEL_RUN_WINDOW	pprwGlobal	= pprgGlobalData->getchildrunwindow(0);		/*ﾍﾞｰｽ画面の情報取得*/
				   	if (NULL == pprwGlobal) {
						return(FALSE);			/*NULLなら読み出しされていないと判断*/
				   	}
				   	else {
				   		if (NULL == pprwGlobal->getpfgpage()) {
							return(FALSE);		/*NULLなら読み出しされていないと判断*/
				   		}
				   	}
					nDragOn = 1;
					drag_win = button.win;
					nSelected = 1;
					wincmn->sethWnd4MoveMsgBox(hwnd);		// 00.10.2 K.Konomi MsgBoxの移動
					// 00.10.18 K.Konomi タッチオン時にﾌﾞｻﾞｰを鳴らす
					if( wincmn->getfTouchSound() && !wincmn->getnNowErrorBeep()) {
						wincmn->setwParam(1);
						MessageBeep(MB_ICONASTERISK);
					}
					return (TRUE);
			    }
			} else {
				if(wincmn->gethWnd4MoveMsgBox()==NULL){	// 00.10.2 K.Konomi MsgBox以外をタッチしたので変数をクリア
					drag_win = NULL;
					nDragOn = 0;
					nSelected =0;
					return(FALSE);
				}
				/* 最初にタイトルバーをタッチされた場合のタッチメッセージカウント : 1 */
				/* 移動位置をタッチされた場合のタッチメッセージカウント :2 */
				if (nDragOn == 1 || nDragOn==2 || nDragOn == 11) {
					nSelected ++;
	      			return (TRUE);
				}
				wincmn->sethWnd4MoveMsgBox(NULL);		// 00.10.2 K.Konomi MsgBoxの移動
	      		return (FALSE);
			}
		    break;
		case WIN_MSG_BUTTON_UP:
			/* 最初にタイトルバーをタッチされた場合のタッチメッセージ減算 */
			if(nDragOn==1 || nDragOn==11) {
				if( (--nSelected) <= 0 ) {
					if(nDragOn==11){			// 00.9.10 右上の×をタッチしたのでClose
						nID[nMesBoxCnt-1] = IDCANCEL;
						nID0 = IDCANCEL;
						/// [NSV660] ﾛｸﾞｱｳﾄ監視用開始時刻再ｾｯﾄ
						pprgGlobalData->SettsLogoutLastTime();
						DestroyWindow(hWndChild[nMesBoxCnt-1]);
						hWndChild[nMesBoxCnt-1] = NULL;
						nDragOn = 0;
					} else {
						nDragOn = 2;
					}
					nSelected = 0;
				}
				return (TRUE);
			} else if ( nDragOn==2 ) {
				if(wincmn->gethWnd4MoveMsgBox() == NULL || nSelected<=0){	// 00.10.2 K.Konomi MsgBox以外をタッチしたので変数をクリア
					drag_win = NULL;
					nDragOn = 0;
					nSelected =0;
					return(FALSE);
				}
				if ((--nSelected) <= 0) {
					// 00.10.18 K.Konomi タッチオン時にﾌﾞｻﾞｰを鳴らす
					if( wincmn->getfTouchSound() && !wincmn->getnNowErrorBeep()) {
						wincmn->setwParam(1);
						MessageBeep(MB_ICONASTERISK);
					}
				    // 00.10.2 K.Konomi MsgBoxの移動
//					win_get_win_status(&winstat, hwnd->win);		// TBD LINUX-POC
					hwnd->win.GetRect(winstat);
					int X,Y;
					X = winstat.x+button.position.x;
					Y = winstat.y+button.position.y;
//					X = winstat.position.x+button.position.x;
//					Y = winstat.position.y+button.position.y;

					/* 2001.07.02 座標は、すべて正の値で計算 */
					if ( X >= 0 ) {
						if( (X+winstat.width) > GetSystemMetrics(SM_CXSCREEN) ) {
							X = (GFX_POS)(GetSystemMetrics(SM_CXSCREEN)-winstat.width);
							if ( X < 0 ) X=0;
						}
					} else{
						/* 2001.07.02 座標がﾏｲﾅｽになった場合、0原点にする */
						X = 0;
					}
					if ( Y >= 0 ) {
						if( (Y+winstat.height) > GetSystemMetrics(SM_CYSCREEN) ) {
							Y = (GFX_POS)(GetSystemMetrics(SM_CYSCREEN)-winstat.height);
							if ( Y< 0 ) Y=0;
						}
					} else {
						/* 2001.07.02 座標がﾏｲﾅｽになった場合、0原点にする */
						Y = 0;
					}
					win_move_win(drag_win, X, Y);
					drag_win = NULL;
					nDragOn = 0;
					nSelected =0;
					wincmn->sethWnd4MoveMsgBox(NULL);		// 00.10.2 K.Konomi MsgBoxの移動
				}
      			return (TRUE);
			}
			break;
	}
	wincmn->sethWnd4MoveMsgBox(NULL);		// 00.10.2 K.Konomi MsgBoxの移動
	return ( FALSE );
}

static int DragButton(DWORD dwStyle,
					   MSG_WIN_BUTTON button)
{
	int	i,cnt;
	point ptMouse;

	ptMouse.X = button.position.x;
	ptMouse.Y = button.position.y;

	switch(dwStyle&0x0000000fL){
	case MB_OK 				:
		cnt = 1;
		break;
	case MB_RETRYCANCEL		:
	case MB_YESNO 			:
	case MB_OKCANCEL 		:
		cnt = 2;
		break;
	case MB_YESNOCANCEL		:
	case MB_ABORTRETRYIGNORE:
	case MB_FROMCFCANCEL	:	/* DataBlock用 2001.08.16 T.Shimizu */
	case MB_LDRSCRCANCEL:		/* todo 2. [NSV700M]ｱﾗｰﾑﾗﾀﾞｰﾓﾆﾀ連動用 ｱﾗｰﾑﾗﾀﾞｰﾓﾆﾀ/画面切換/ｷｬﾝｾﾙ */
		cnt = 3;
		break;
	default :
		cnt = 0;
		break;
	}

	for(i=0;i<cnt;i++){
		TRACE0(("Drag Button i=%d x:%d<=%d<=%d, y:%d<=%d<=%d\n",
				i,
				MesBtnSel[nMesBoxCnt-1][i].rect.Xmin, ptMouse.X,
				MesBtnSel[nMesBoxCnt-1][i].rect.Xmax,
				MesBtnSel[nMesBoxCnt-1][i].rect.Ymin, ptMouse.Y,
				MesBtnSel[nMesBoxCnt-1][i].rect.Ymax));

		if ( point_in_rect(&ptMouse, &MesBtnSel[nMesBoxCnt-1][i].rect) != 1 )
			continue;								//	違う
		else {
			switch(dwStyle&0x0000000fL){
			case MB_RETRYCANCEL		:
				if ( i==0 ) return (IDRETRY);
				else 		return (IDCANCEL);
			case MB_YESNO 			:
				if ( i==0 ) return (IDYES);
				else 		return (IDNO);
			case MB_OKCANCEL 		:
				if ( i==0 ) return (IDOK);
				else 		return (IDCANCEL);
			case MB_OK 				:
				return (IDOK);
			case MB_YESNOCANCEL		:
			case MB_FROMCFCANCEL	:	/* DataBlock用 2001.08.16 T.Shimizu */
				if ( i==0 ) 	return (IDYES);
				else if(i==1)	return (IDNO);
				else 			return (IDCANCEL);
			case MB_ABORTRETRYIGNORE:
				if ( i==0 ) 	return (IDABORT);
				else if(i==1)	return (IDRETRY);
				else 			return (IDIGNORE);
			case MB_LDRSCRCANCEL:		/* todo 2. [NSV700M]ｱﾗｰﾑﾗﾀﾞｰﾓﾆﾀ連動用 ﾗﾀﾞｰﾓﾆﾀ起動/画面切換/ｷｬﾝｾﾙ */
				if ( i==0 ) 	return (IDLDRMON);
				else if(i==1)	return (IDSCREEN);
				else 			return (IDCANCEL);
			default:
				break;
			}

		}
	}

	return (0);
}
/*
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
*/
/**
 * メッセージボックス専用ウィンドウプロシジャ処理を行う関数です。
 *
 * @param const WIN_MSG *message \n
 *         I: ＭＡＵＩからのメッセージ \n
 * @param void *user_data \n
 *         I: ＭＡＵＩからのパラメータデータ \n
 *
 * @return void \n
 *
 * @see TrackPopupMenu()
 * @todo 1. ピリピリ暫定対策 2000.11.24
 * @todo 2. ピリピリ暫定対策 2000.11.24
 * @todo 3. 2003.11.13 NSV6:ON残り改善として、WM_CREATEﾒｯｾｰｼﾞ処理に自分以外のｳｨﾝﾄﾞｳに対して
 *       強制OFF通知処理を行う。
 * @note
 */
void MessageBoxWndProc(	const WIN_MSG *message, void *user_data)
{
	WPARAM	uParam ;
	LPARAM	lParam ;
	AGSWINDOW_SYS	*agsGS;
	rect r;
	int i;

	point 	ptMouse;
	int		nIDCheck;	/* APT02-096 2002.11.11 T.Shimizu */

#ifdef _NEW_SRC		/* 本来、ｳｨﾝﾄﾞｳ毎の処理を行う必要があるが、次回いれる 	*/
	int	nWinNo;							/* 00.12.14 自ｳｨﾝﾄﾞｳ番号			*/

	ASSERT(message!=NULL);

	/* 00.12.14 add by Nakata[本関数以下全て修正]
	/// 処理するｳｨﾝﾄﾞｳを検索し、該当ｳｨﾝﾄﾞｳ処理を行う
	*/
	for(i=0;i<MAX_MSG_WIN;i++) {
		if( hWndChild[i] && hWndChild[i]->win == message->any_win.win ) break;
	}
	if(i>=MAX_MSG_WIN) {
		return;	/* ありえない						*/
	}
	nWinNo = i;					/* 処理するWindow番号				*/
	/* nMesBoxCnt -> nWinNo に変更する必要あり */
#endif

	ASSERT(message != NULL);

	TRACE0(("MessageBoxWndProc(%d) : message type=%08lX,%X %X\n",
				nMesBoxCnt, message->any_win.wtype, message->any.type,
				hWndChild[nMesBoxCnt-1]));

	if(nMesBoxCnt <= 0) return;

	if(hWndChild[nMesBoxCnt-1]==NULL)
	{
		if(nMesBoxCnt > 1 && hWndChild[nMesBoxCnt-2] && message->any_win.wtype==WIN_MSG_EXPOSE)
		{
			/*	destroy時に下のdialogboxの枠とかボタンとか描画する */
			/* Create the drawing context and assign it to the new window */
			agsGS = begin_paint( (HWND)hWndChild[nMesBoxCnt-2], 0, NULL );
			DrawButton(hWndChild[nMesBoxCnt-2] ,uWkType[nMesBoxCnt-2] ,agsGS,nMesBoxCnt-2);
			end_paint(agsGS);
		}
		return;
	}

	TRACE0(("MessageBoxWndProc WIN_MSG_BUTTON_DOWN START\n"));
	/// メッセージごとの処理を行なう
	switch (message->any_win.wtype)
	{

	case WIN_MSG_BUTTON_DOWN:

		if ( nDownPosX == message->button.position.x && nDownPosY == message->button.position.y )
		{
			break;
		}
		else
		{
			nDownPosX = message->button.position.x;
			nDownPosY = message->button.position.y;
		}

		switch (message->button.button)
		{
			/* ���}�E�X�{�^������	*/
			case 1:
				if ( PNLDragChildWindow(hWndChild[nMesBoxCnt-1], message->any_win.wtype, message->button) )
				{
					break;
				}

				/* APT20CB-007 ボタンON-OFFの整合性が取れたときに処理する 2002.03.07 T.Shimizu */
				/* APT02-096   ボタン以外押下時は保存位置を更新しない     2002.11.11 T.Shimizu */
				nIDCheck = DragButton(uWkType[nMesBoxCnt-1], message->button);
				if( nIDCheck != 0 )
				{
					nIDKeep[nMesBoxCnt-1] = nIDCheck;
				}
				break;

			/* �E�}�E�X�{�^������	*/
			case 2:
				break;
		}
		break;

	case WIN_MSG_BUTTON_UP:

		nDownPosX = -1;
		nDownPosY = -1;


		/* 2001.06.12 2点押し対策(S) : NS_V11_32不具合修正 */
		ptMouse.X = (short)message->button.position.x;
		ptMouse.Y = (short)message->button.position.y;
		PNLClearSelectSysMenu( MSG_WIN_NO,hWndChild[nMesBoxCnt-1], ptMouse );
		/* 2001.06.12 2点押し対策(E) : NS_V11_32不具合修正 */

		TRACE0(("MessageBoxWndProc WIN_MSG_BUTTON_UP START\n"));
		switch (message->button.button)
		{
			/* ���}�E�X�{�^����	*/
			case 1:
				if ( PNLDragChildWindow(hWndChild[nMesBoxCnt-1] , message->any_win.wtype, message->button) )
				{
					break;
				}

				// 00.9.6 K.Konomi Touch offにて選択されるように修正 (戻ったところでｲﾍﾞﾝﾄが入ってしまう)
				/// ボタンが押されたか検査
				if ( (nID[nMesBoxCnt-1] = DragButton(uWkType[nMesBoxCnt-1], message->button)) != 0)
				{
					/* APT20CB-007 ボタンON-OFFの整合性が取れたときに処理する 2002.03.07 T.Shimizu */
					if( nIDKeep[nMesBoxCnt-1]==0 || nIDKeep[nMesBoxCnt-1] != nID[nMesBoxCnt-1] )
					{
						break;
					}
					nIDKeep[nMesBoxCnt-1] = 0;

					// 00.10.18 K.Konomi タッチオン時にﾌﾞｻﾞｰを鳴らす
					if( wincmn->getfTouchSound() && !wincmn->getnNowErrorBeep())
					{
						wincmn->setwParam(1);
						MessageBeep(MB_ICONASTERISK);
					}

					/// [NSV660] ﾛｸﾞｱｳﾄ監視用開始時刻再ｾｯﾄ
					pprgGlobalData->SettsLogoutLastTime();
					nID0 = nID[nMesBoxCnt-1];
					DestroyWindow(hWndChild[nMesBoxCnt-1]);
					hWndChild[nMesBoxCnt-1] = NULL;
					return;
				}
				break;

			/* �E�}�E�X�{�^���� */
			case 2:
				break;
		}
		break;

	case WIN_MSG_EXPOSE:
#if 0
		// find the window using message->expose.
		for(i=0;i<nMesBoxCnt;i++)
		{
			xw::Window 	win;
			win.Attach(message->expose.win);
			if( win == (hWndChild[i]->win))
			{
//				set_rect( &r, x[i],y[i],nWidth[i], nHeight[i]);
				r.Xmin = x[i];
				r.Ymin = y[i];
				r.Xmax = nWidth[i];
				r.Ymax = nHeight[i];
				break;
			}
		}
#endif
		/*	描画*/
		/*	枠とかボタンとか描画する */
		/* Create the drawing context and assign it to the new window */
		set_rect( &r, message->expose.exposed.x,message->expose.exposed.y,
							message->expose.exposed.width+message->expose.exposed.x,
							message->expose.exposed.height+message->expose.exposed.y);
//				set_rect( &r, 0, 0, 400, 136);
//		set_rect( &r, 0, 0, 400, 136);
//		set_rect( &r, 0, 0, 600, 800);

#if 0
		for(i=0;i<nMesBoxCnt;i++)
		{

			if(message->expose.win == hWndChild[i]->win)		// TBD  [NSV3 Porting]
			{
				break;
			}
		}
		if(i>=nMesBoxCnt) break;	// ありえない
#endif
		// find the window using message->expose.
		for(i=0;i<nMesBoxCnt;i++)
		{
			xw::Window 	win;
			win.Attach(message->expose.win);
			if( win == (hWndChild[i]->win))
			{
				break;
			}
		}
		if(i>=nMesBoxCnt) break;
		//i = 0; //added for testing
		agsGS = begin_paint( (HWND)hWndChild[i], 0, NULL );
		clip_rect(agsGS,&r);
		TRACE0(("[%d]message=%p,i=%d,nMesBoxCnt=%d\n", __LINE__,message,i,nMesBoxCnt));
		DrawButton(hWndChild[i] ,uWkType[i] ,agsGS,i);
		TRACE0(("[%d]message=%p\n", __LINE__,message));
		end_paint(agsGS);
		TRACE0(("WIN_MSG_EXPOSE END %d,message=%p\n", nMesBoxCnt,message));
	    break;

	case WIN_MSG_DESTROY:
		TRACE0(("MessageBox WIN_MSG_DESTROY\n"));
		break;

	case WIN_MSG_KEY_DOWN:
		// todo 4. [NSV811] ダブルクリックメッセージが上がった場合、システムメニューに切り替える
		uParam = message->winkey.keysym;
		if(uParam & 0xff00) {
		//NSv3 :[NSV3 Porting]
		//added for two point touch system menu start
		#ifdef _LINUX
					/* 2点押しでｼｽﾃﾑﾒﾆｭｰ切り替え中に設定する */
					/// ダブルクリックメッセージか確認する
					if( PNLStartSysMenu( message ,pprgGlobalData) ) {
						/// システムメニュー画面切換え実行
						return;
					}
		#else
					//[NSV3 Porting] remove if not used
					if(SysMenuStartTwoPntTouch((::WIN_MSG)*message,pprgGlobalData))
						return;
		#endif
		}
		break;
	default:
		break;

	}/* end switch */

/************************************************************************************/
/*  ユーザーメッセージ処理															*/
/************************************************************************************/

	TRACE0(("UserMessage message=%p\n", message));
	TRACE0(("UserMessage any_type=0x%x\n", message->any.type));
	if((message->any.type&0xff000000))
	{
		// 00/08/13 mod by naka (S) : パラメータ全てキューイングするように変更
		if(!WinEmuReadParam( hWndChild[nMesBoxCnt-1], message->any.type, &uParam, &lParam))
		{
			return;
		}
	}
	else
	{
		return;
	}

	switch ((message->any.type&0xff000000))
	{
	case WM_CREATE:

		/* APT01-206 メッセージボックスが最前面にならなかった時の対策 2002.04.08 T.Shimizu */
		SetForegroundWindow(hWndChild[nMesBoxCnt-1]);
		/// todo 3.ﾓｰﾀﾞﾙﾎﾟｯﾌﾟｱｯﾌﾟ画面表示時、すべての画面に対して強制OFF通知処理実施
	PNLEventClearCheck(hWndChild[nMesBoxCnt-1], pprgGlobalData, pprgGlobalData->getchildrunwindow(0), 1 );
		wincmn->setnMsgTouchCnt( 0 );			// ﾀｯﾁｶｳﾝﾄ初期化
		break;

	// 00.9.27 K.Konomi 他Windowからの終了用に追加
	case WM_CLOSE:

		TRACE0(("--------------------------------------------"
				"MsgBox Close(WM_CLOSE)\n"));
		/// [NSV660] ﾛｸﾞｱｳﾄ監視用開始時刻再ｾｯﾄ
		pprgGlobalData->SettsLogoutLastTime();
		nID[nMesBoxCnt-1] = IDCANCEL;
		nID0 = IDCANCEL;
		DestroyWindow(hWndChild[nMesBoxCnt-1]);
		hWndChild[nMesBoxCnt-1] = NULL;
		break;

	case WM_PAINT:
		break;
	default:
		break;
	}
	TRACE0(("MessageBoxWndProc end!!!!\n"));

	return ;
}


/**
 * メッセージ文字列行数及び最大桁数計算する関数です。
 *
 * @param int   *len \n
 *         O: 文字列最大桁数を返す領域のポインタ \n
 * @param int   *lines \n
 *         O: 文字列行数を返す領域のポインタ \n
 * @param LPCWSTR   lpText \n
 *         I: メッセージ文字列のポインタ \n
 *
 * @return void \n
 *
 * @see xxxxxx()
 * @指定文字列から行数及び最大桁数を求める。改行は、0x0Dで判断し \n
 *  最大桁数は、バイト数で返すため半角／全角の判断を行う。
 */
static void MessageCount( 	int *len,
							int *lines,
							LPCWSTR lpText)
{
	int i, count, line, size;

	/* 行数のカウント */

	count = line = size= *len = *lines = 0;
	for( i=0; *lpText != '\0'; lpText++ ){
		/* 改行コード確認 */
		if( *lpText == 0x0d){
			if( size < count ) size = count;
			line++;
			i=0; count = 0;
			continue;
		} else {
			i++;
		}
		/// 全角／半角ｺｰﾄﾞか判断しﾊﾞｲﾄ数をそれぞれｲﾝｸﾘﾒﾝﾄする
		/// APT02-121 影響範囲としてシステム言語が英語を考慮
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
				count += 1;	/* 半角 */
			} else {
				count += 2;	/* 全角 */
			}
		} else {
			/// システム言語が英語：Latin1と全角コード範囲で確認
			if ( *lpText <= 0x00FF ||	/* Latin1は半角 */
					*lpText == 0xF8F0 ||	/* 半角バイト数カウントアップ   */
					(*lpText >= 0xFF61 && *lpText <= 0xFF9F) ){
				count += 1;	/* 半角 */
			} else {
				count += 2;	/* 全角 */
			}
		}
	}

	/// 2002.12.19 mod by S.Nakata
	/// JCCE不具合：lpText[i-1]となっておりﾎﾟｲﾝﾀが進んだところから参照して
	/// いたため、不正アクセスを起こしていた。現在の位置から確認するように修正
	if( (i>0) && (*(lpText-1)!=0x0d) ){
		// 最後が0dでない時は行数を増やす
		line++;
	}
	if( size < count ) {	// 00.9.21 K.Konomi 最大文字数のセット忘れ
		size = count;
	}

	*lines = line;
	*len = size;
}

/*---------------------------------------------------------------------------
//
//  機能     : メッセージダイアログ表示
//
//  機能説明 : 指定されたテキストをダイアログ表示する
//
//  返り値   : 選択値
//
//  備考     : MessageBoxエミュレート関数
//
----------------------------------------------------------------------------*/
/**
 * メッセージダイアログを表示する関数です
 *
 * @param HWND hWnd \n
 * 			I: 対象ウィンドウ・ハンドル
 * @param LPCWSTR lpText \n
 * 			I: メッセージ文字列のポインタ
 * @param LPCWSTR lpCaption \n
 * 			I: タイトル表示用メッセージ文字列のポインタ
 * @param UINT uType \n
 * 			I: ボタン表示タイプ(MB_OK/MB_RETRYCANCEL/MB_YESNO/MB_OKCANCEL/MB_YESNOCANCEL/MB_ABORTRETRYIGNORE/MB_FROMCFCANCEL)
 *
 * @return int  1:IDOK/2:IDCANCEL/3:IDABORT/4:IDRETRY/5:IDIGNORE/6:IDYES/7:IDNO/8:IDCLOSE/9:IDHELP
 *
 * @see
 *
 * @todo 1. 2003.11.19 NSV6:ON残り対策 (OPEN時、強制OFF通知要求を各部品に発行する処理を組み込む)
 * @todo 2. 2008.01.10 [NSV700M]ｱﾗｰﾑﾗﾀﾞｰﾓﾆﾀ連動用 ｱﾗｰﾑﾗﾀﾞｰﾓﾆﾀ/画面切換/ｷｬﾝｾﾙ
 *
 * @note	2005.12.02 [NSV660] ログアウト監視用開始時刻の再設定を組み込む。
 *
 */
int	MessageBoxW(HWND hWnd,				/* ｳｨﾝﾄﾞｳﾊﾝﾄﾞﾙ						*/
				LPCWSTR lpText, 		/* ﾒｯｾｰｼﾞ文字列のﾎﾟｲﾝﾀｰ				*/
				LPCWSTR lpCaption, 		/* ﾀｲﾄﾙ文字列のﾎﾟｲﾝﾀｰ				*/
				UINT uType)				/* ﾎﾞﾀﾝﾀｲﾌﾟ							*/
{
	TCHAR	szTextW[36]={0};
//	WIN_STATUS 	rootstat;
	xw::Rect rootstat;

	MSG 		msg;
	int		    len,lines;
	int			nRet=IDCANCEL;
	TCHAR		szWk[10];
	HWND		hWndTemp;		/* NSV6:現在ﾌｫｰｶｽを持つウィンドウ */

	switch(uType&0x0000000fL){
	case MB_OK 			:
	case MB_RETRYCANCEL :
	case MB_YESNO      	:
	case MB_OKCANCEL  	:
	case MB_YESNOCANCEL	:
	case MB_ABORTRETRYIGNORE :
	case MB_FROMCFCANCEL :		/* DataBlock用 2001.08.17 T.Shimizu */
	case MB_LDRSCRCANCEL:		/* todo 2. [NSV700M]ｱﾗｰﾑﾗﾀﾞｰﾓﾆﾀ連動用 ｱﾗｰﾑﾗﾀﾞｰﾓﾆﾀ/画面切換/ｷｬﾝｾﾙ */
		break;
	default :
		return IDOK;
	}

	if( nMesBoxCnt>= MAX_MSG_WIN) {		// 00.9.8 K.Konomi MsgBoxの同時表示最大数を超えているのでNG
		return (IDCANCEL);
	}

	nMesBoxCnt++;

	/* 「&&」条件だとnID0はタッチしていない状態で「0」のためreturnしない 2001.11.03 T.Shimizu↓ */
	if(nMesBoxCnt > 1 ){
		nMesBoxCnt--;
		return (IDCANCEL);
	}
	if(nID0 != 0){	// 00.10.28 K.Konomi 1つめのダイアログが閉じようとしている時のバッティングをやめる
		return (IDCANCEL);
	}
	/* 「&&」条件だとnID0はタッチしていない状態で「0」のためreturnしない 2001.11.03 T.Shimizu↑ */
	/// パラメータ保管
	printf("Text = %s, Caption = %s", lpText, lpCaption);
	lpWkText[nMesBoxCnt-1] 		= lpText;
	lpWkCaption[nMesBoxCnt-1]	= lpCaption;
	uWkType[nMesBoxCnt-1]		= uType;

	/* レジスター登録は、初回のみ */
	/// [NSV670] 多言語化：ﾘｿｰｽIDを使用するように変更
	LoadString((HINSTANCE)pprgGlobalData->getresourceinstance(), MSGBOX_ID_NO, szTextW, sizeof(szTextW));
	// 00.9.8 K.Konomi 複数MsgBox対応
	swprintf(szWk,"%d",nMesBoxCnt-1);
	wcscat(szTextW,szWk);

	/* NSV6:現在ﾌｫｰｶｽを持つｳｨﾝﾄﾞｳのハンドルを取得 */
	hWnd->win.SetFocus();
	hWndTemp = GetForegroundWindow();

//	win_get_win_status(&rootstat, hWnd->root);			// TBD  [NSV3 Porting]
	hWnd->win.GetRect(rootstat);

	/* メッセージ文字列長を計る */
	MessageCount( &len, &lines, lpText);

	TRACE0(("MessageCount Len=%d,lines=%d\n", len, lines));

	// [SAKAUE_2000_10_17]
	// [メッセージボックス幅を100から120に変更]
	/* NSV5:QVGAの場合は小さいMsgBoxを表示する */
	if ( wincmn->getcResolution() == 'Q' ){
		//		nWidth[nMesBoxCnt-1]	= (len*8 + 56);
		//		if (nWidth[nMesBoxCnt-1] < MES_BOX_WIDTH_Q ) nWidth[nMesBoxCnt-1] = MES_BOX_WIDTH_Q;
		nWidth[nMesBoxCnt-1] = MES_BOX_WIDTH_Q;
	} else {
		nWidth[nMesBoxCnt-1]	= (len*8 + 120);
		if (nWidth[nMesBoxCnt-1] < MES_BOX_WIDTH ) nWidth[nMesBoxCnt-1] = MES_BOX_WIDTH;
	}

	// [SAKAUE_2000_09_30]
	// [メッセージがない場合アイコンがタイトルに重なってしまう]
	// [メッセージがない場合のデフォルトの高さを20→22に変更]
	if(lines == 0){
		nHeight[nMesBoxCnt-1]	= ((lines+6)*22);
	} else {
		//		nHeight[nMesBoxCnt-1]	= ((lines+6)*20);
		nHeight[nMesBoxCnt-1]	= ( (lines*16) + 120 );
	}

	/* 表示位置を求める */
	x[nMesBoxCnt-1]		= (rootstat.width/2) - (nWidth[nMesBoxCnt-1]/2);
	y[nMesBoxCnt-1]		= (rootstat.height/2) - (nHeight[nMesBoxCnt-1]/2);
//	x[nMesBoxCnt-1]		= (640/2) - (nWidth[nMesBoxCnt-1]/2);
//	y[nMesBoxCnt-1]		= (480/2) - (nHeight[nMesBoxCnt-1]/2);
	/* Top座標が0以下の場合は、0にしておく */
	if(y[nMesBoxCnt-1]<0) y[nMesBoxCnt-1]=0;	/* 00/11/28 add by S.Nakata */
//====================================================
// [NSV3 Porting] <Negative was truncated to 0>
//====================================================
#ifndef _LINUX
 	if(x[nMesBoxCnt-1]<0) x[nMesBoxCnt-1]=0;
#endif/*_LINUX*/
	//a__ Testing
	int onTopLeftflag = 0;
	if(onTopLeftflag)
	{
		x[nMesBoxCnt-1] = 0;
		y[nMesBoxCnt-1] = 0;
	}
//	x[nMesBoxCnt-1] = 0;
//	y[nMesBoxCnt-1] = 0;
//	nWidth[nMesBoxCnt-1] = 400;
//	nHeight[nMesBoxCnt-1] = 500;

	hWndChild[nMesBoxCnt-1] = CreateWindow(szTextW, NULL,
			WS_VISIBLE | WS_CHILD | WS_SYSMENU,
//			0,0,400,136,
			x[nMesBoxCnt-1],y[nMesBoxCnt-1],
			nWidth[nMesBoxCnt-1],
			nHeight[nMesBoxCnt-1],
			hWnd, NULL,
			NULL,
			NULL);
	nIDKeep[nMesBoxCnt-1] = 0;
	nID[nMesBoxCnt-1] = 0;
	nID0 = 0;

	TRACE0(("\nMessageBox GetMessage hWnd=%p hWndChild=%p,cnt=%d\n",
			hWnd, hWndChild[nMesBoxCnt-1], nMesBoxCnt));

	if ( hWndChild[nMesBoxCnt-1] == NULL ){
		nMesBoxCnt--;	// 00.9.8 K.Konomi 複数MsgBox対応
		return( IDCANCEL );
	}

	/* 00.10.24 s.nakamura MessageBoxW表示中フラグ追加 */
	wincmn->setnNowMsgBox(1);

	/* スクリーンセーバー解除 2000.10.24 */
	if ( wincmn->getfScreenSaver() == 2 ) {
		wincmn->setfScreenSaver(1);
		time(wincmn->getpStartTime());
	}
	/// [NSV660] ﾛｸﾞｱｳﾄ監視用開始時刻再ｾｯﾄ
	pprgGlobalData->SettsLogoutLastTime();

	/* ERROR ON　でアイコンがエラーの場合はメッセージ表示中ブザーを鳴らし続ける */
	if ( wincmn->getnBuzzer() &&
			( (uType&MB_ICONERROR)		  == MB_ICONERROR ||		/* 00/11/25 mod by Nakata */
					(uType&MB_ICONEXCLAMATION) == MB_ICONEXCLAMATION) ){	/* 00/11/25 mod by Nakata */
		wincmn->setnNowErrorBeep(1);	/* 00.10.10 エラービープ中にSWによるビープが走らないよう制御	*/
		buz_OFF();
		buz_ON();
	}

	/* 2001.09.28 add by S.Nakata : SONY向け不具合現象No.10対応
	/// 移動フラグが残る可能性があり、移動フラグをクリアーする
	 */
	drag_win = NULL;
	nDragOn = 0;
	nSelected = 0;

	// 2004.05.12 No5941不具合修正 ﾌﾚｰﾑ上の部品からMSGBOX表示時に描画されない不具合対策
	PANEL_USER_DLL usrdll;
	rect *r0=NULL;
	if(pprgGlobalData && pprgGlobalData->getchildrunwindow(0) ){
		usrdll.setprgGlobal(pprgGlobalData);
		usrdll.setprwGlobal(pprgGlobalData->getchildrunwindow(0));
		r0 = usrdll.getprwGlobal()->getclipframe();
		usrdll.getprwGlobal()->setclipframe(NULL);
	}

	//	メッセージループ
	while (hWndChild[nMesBoxCnt-1] && GetMessage(&msg, hWndChild[nMesBoxCnt-1],0, 0) == TRUE)
	{
		DispatchMessage(&msg);
		if( nID0 != 0){
			nRet = nID0;
			nID0 = 0;
			break;
		}
	}


	if( r0 ) {
		usrdll.getprwGlobal()->setclipframe(r0);		// // ﾌﾚｰﾑ用ｸﾘｯﾌﾟ戻す
	}

	/* ERROR ON　でアイコンがエラーの場合はメッセージ表示中ブザーを鳴らし続ける */
	if ( wincmn->getnBuzzer() &&
			( (uType&MB_ICONERROR)		  == MB_ICONERROR ||		/* 00/11/25 mod by Nakata */
					(uType&MB_ICONEXCLAMATION) == MB_ICONEXCLAMATION) ){	/* 00/11/25 mod by Nakata */
		buz_OFF();
		wincmn->setwSB_12(0);			/* ブザー保持情報をクリアしSBのON状態に合わせて鳴らす 2001.05.20 T.Shimizu */
		wincmn->setwSB_13(0);
		wincmn->setwSB_14(0);
		wincmn->setnNowErrorBeep(0);	/* 00.10.10 エラービープ中にSWによるビープが走らないよう制御	*/
	}

	/* 00.10.24 s.nakamura MessageBoxW表示中フラグ追加 */
	wincmn->setnNowMsgBox(0);

	/* スクリーンセーバー時間リセット 2002.05.15 T.Shimizu */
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

	nMesBoxCnt--;	// 00.9.8 K.Konomi 複数MsgBox対応
	//GetForegroundWindow();
	if(nMesBoxCnt == 0){
		/* NSV6:ﾌｫｰｶｽを元のｳｨﾝﾄﾞｳにｾｯﾄする */
		if( hWndTemp ){
			SetForegroundWindow(hWndTemp);
			hWndTemp->win.XFlushDisp();

//			win_set_focus(hWndTemp->win);		// TBD  [NSV3 Porting]
		}
#if 0	/// 2003.12.05 この処理を通すとﾏｸﾛ内でMSGBOX表示時に2点押しでｼｽﾃﾑﾒﾆｭｰに以降するとON残りが発生する。
		/// todo 1. IPSSAPI.CPPで関数毎で処理していたものをここで行うように修正
		/// ※無くてもよいかも。。。（削除しておいても動作上問題なかったが、何かのﾊﾟﾀｰﾝで必要かも）
		PNLClearAllWinSelectFlag(pprgGlobalData,(HWND)wincmn->getuiEventChkTbl(3));
#endif
	}

	return( nRet );
}


#ifndef UNICODE
int	MessageBoxA(HWND hWnd, LPCSTR lpText, LPCSTR lpCaption, UINT uType)
{
	return( IDOK );
}
#endif /* UNICODE */


/*---------------------------------------------------------------------------
//
//  機能     : ファイル指定メッセージボックス表示
//
//  機能説明 : 指定したファイル内容をMessageBox関数にて表示する
//
//  返り値   : 選択値
//
//  備考     : 2001.03.14
//
----------------------------------------------------------------------------*/
int	DispMessageFile(HWND hWnd,				/* ｳｨﾝﾄﾞｳﾊﾝﾄﾞﾙ						*/
					LPCSTR lpFile, 			/* ﾒｯｾｰｼﾞ文字列のﾎﾟｲﾝﾀｰ				*/
					UINT uType)				/* ﾎﾞﾀﾝﾀｲﾌﾟ							*/
{
	FILE		*fp;
	TCHAR		szBuf[512];
	TCHAR		szTit[128];
	char		cbuff[128];
	char		cMes[512];
	char		*pCheck;
	short		i;
	int			nlen;
	int			nret;

	cMes[0] = 0x00;

	// ファイルオープン
	fp = fopen( lpFile, "r" );
	if ( fp != NULL ){
		// 最大５行
		for( i=0 ; i<5 ; i++ ){
			// １行取り出し
			memset( cbuff, 0x00, 128 );
			pCheck = fgets( cbuff, 101, fp );
			if ( pCheck == NULL ) break;
			// 改行コード処理
			nlen = strlen( cbuff );
			if ( cbuff[nlen-1] != '\n' ){
				strcat( cMes, "\n" );
			}
			// メッセージバッファへコピー
			strcat( cMes, cbuff );
		}
		fclose( fp );
	}

	// メッセージが無ければメッセージ表示を実行しない
	if ( fp==NULL || i==0 ){
		return( -1 );
	}
	// メッセージがあればユニコード変換
	else {
		swprintf( szBuf, cMes );
	}

	LoadString( 0, IDS_APPNAME, szTit, sizeof(szTit) );
	nret = MessageBox( hWnd, szBuf, szTit, uType );
	return( nret );
}
