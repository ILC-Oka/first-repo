#ifndef _DEBUG
#define _SECURE_SCL 0
#endif

#include <windows.h>
#include <genifa.h>
#include <io.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <gwin.h>
#include <gevent.h>
#include <tchar.h>
#include <gtchar.h>
#include "arabicconverter.h"
// 注意
// 本ファイルの関数内ではSTLを使用しています。

#pragma warning(disable:4786)

#include <list>
#include <vector>
#include <set>
#include <map>
#include <string>
#include <iostream>
#include <strstream>

#include "gpiwinfont_resJ.h"

/* Ver.2.00 階調フォント対応 >> */
//#define __FONT_4BPP__
/* Ver.2.00 階調フォント対応 >> */

// デフォルトのフォントサイズ
#define FONTSIZE_X 16
#define FONTSIZE_Y 16

// ワークエリア関係
/* Ver.2.00 階調フォント対応 >> */
#ifndef __FONT_4BPP__
#define PATTERNWORK_SIZE ((100+7)/8*100)	/* パターン用バッファサイズ 100*100PIXEL 1BIT per PIXEL */
#else
#define SIZE_PATX 128
#define SIZE_PATY 100
#define BPP_PAT 4
#define PATTERNWORK_SIZE ((SIZE_PATX*BPP_PAT+7)/8*SIZE_PATY)	/* パターン用バッファサイズ 100*100PIXEL 1BIT per PIXEL */
#endif
/* Ver.2.00 階調フォント対応 >> */
#define WORK_SIZE (16 * 1024)	/* ワークメモリサイズ */

//GPI内部で使用している構造体(Windows版専用)
typedef struct _GPIFontSystemInfo{
	std::list<GFont*> FontList;			// フォントリスト

	short nCurrentFontID;				// 現状のフォントID
	short nCurrentFontWidth;			// 現状のフォントの幅
	short nCurrentFontHeight;			// 現状のフォントの高さ
	//unsigned char nCurrentFontName[256];// 現状のフォント名
	TCHAR nCurrentFontName[256];// 現状のフォント名
	short nCurrentFontItalic;			// 現状のフォントの斜体スタイル
	short nCurrentFontWeight;			// 現状のフォントの太さ
	
	void *pFontWork;		// 	ワークメモリ
	void *pFontPattern;		// 	パターンメモリ
	HDC hMemDC;				//	メモリデバイスコンテキストハンドル
	HBITMAP hBitmap;		//	ビットマップハンドル
	HBITMAP hBitmapOrg;		//	ビットマップハンドル
	void* pFrameBuffer;		//	フレームバッファ
	BITMAPINFO *pbm;		//	描画用ビットマップ情報

	HFONT hFont, hOldFont;	// フォントハンドル
}GPIFontSystemInfo;

#ifdef __cplusplus
extern "C" {
#endif				//	__cplusplus

	
/*===========================================================================*/
/*===========================================================================*/
/*===========================================================================*/
/* フォント */
/*===========================================================================*/
/*===========================================================================*/
/*===========================================================================*/
static GPIFontSystemInfo FontSystemInfo;


void ChangeFont( HGFONT hFont )
{
	LOGFONT lf;
	GFontHandle *pFont = (GFontHandle *)hFont;

	lf.lfHeight = pFont->pgfaAttribute->usHeight;
	lf.lfWidth = 0;
	lf.lfEscapement     = 0;
	lf.lfOrientation    = 0;
	switch( pFont->pgfaAttribute->usWeight ){
		case GFONT_WEIGHT_THIN:
			lf.lfWeight = FW_THIN;
			break;
		case GFONT_WEIGHT_NORMAL:
			lf.lfWeight = FW_NORMAL;
			break;
		case GFONT_WEIGHT_BOLD:
			lf.lfWeight = FW_BOLD;
			break;
		default:
			lf.lfWeight = FW_NORMAL;
			break;
	}
	if( pFont->pgfaAttribute->usItalic )
		lf.lfItalic = TRUE;
	else
		lf.lfItalic = FALSE;
	lf.lfUnderline = FALSE;
	lf.lfStrikeOut = FALSE;
	lf.lfCharSet			= DEFAULT_CHARSET;
	lf.lfOutPrecision   = OUT_DEFAULT_PRECIS;
	lf.lfClipPrecision  = CLIP_DEFAULT_PRECIS;
	lf.lfQuality        = DEFAULT_QUALITY;
	lf.lfPitchAndFamily = DEFAULT_PITCH;

	//strcpy(lf.lfFaceName, (char*)FontSystemInfo.nCurrentFontName );
	_gtscpy(lf.lfFaceName, FontSystemInfo.nCurrentFontName );

	if( FontSystemInfo.hFont != 0 ){
		SelectObject(FontSystemInfo.hMemDC, FontSystemInfo.hOldFont);
		DeleteObject(FontSystemInfo.hFont);
	}
	FontSystemInfo.hFont = CreateFontIndirect( &lf );
	FontSystemInfo.hOldFont = (HFONT)SelectObject(FontSystemInfo.hMemDC, FontSystemInfo.hFont);


	FontSystemInfo.nCurrentFontID = pFont->nID;
	FontSystemInfo.nCurrentFontWidth = pFont->pgfaAttribute->usWidth;
	FontSystemInfo.nCurrentFontHeight = pFont->pgfaAttribute->usHeight;
	FontSystemInfo.nCurrentFontItalic = pFont->pgfaAttribute->usItalic;
	FontSystemInfo.nCurrentFontWeight = pFont->pgfaAttribute->usWeight;
}

/*
*	<summary>		:	フォント情報を設定する
*
*	<parameter>		:	-
*
*	<return>		:	-
*
*	<description>	:	Windows環境に登録されているフォントを取得し
*						GFont構造体を生成
*/
static int CALLBACK EnumFontFamExProc(
	ENUMLOGFONTEX *lpelfe,	 // pointer to logical-font data
	NEWTEXTMETRICEX *lpntme, // pointer to physical-font data
	int FontType,			 // type of font
	LPARAM lParam			 // application-defined data
)
{
	static int fontID = 0;

	//同じファイル名が既に存在する場合は追加しない
	GFont *font;
	std::list<GFont*>::iterator fi;

	for( fi = FontSystemInfo.FontList.begin(); fi != FontSystemInfo.FontList.end(); fi++ ){
		font = *fi;
		//if( strcmp( (const char*)font->szFontName, (char *)lpelfe->elfFullName ) == 0 ){
		if( _tcscmp( (const TCHAR*)font->szFontName, (TCHAR*)lpelfe->elfFullName ) == 0 ){
			FontSystemInfo.FontList.splice(FontSystemInfo.FontList.begin(),
				FontSystemInfo.FontList, fi);
			return 1;
		}
	}

	if (*lpelfe->elfFullName != '@') {

		GFont *font = new GFont;
		if( font ){
		
			memset( font, 0 , sizeof(GFont) );
			/* フォントID */
			font->nID = fontID++;

			/* フォント名 */
			//strncpy( font->szFontName, (char *)lpelfe->elfFullName, MAX_FONTNAME_LEN );
			_tcsncpy( font->szFontName, (TCHAR *)lpelfe->elfFullName, MAX_FONTNAME_LEN );

			/* 文字コード */
			font->usCharacterSet = 0;
			/* フォントサイズはとくに持っていないのでの数は0としておく */
			font->nFontSizeCount = 0;
			font->gfsSize = 0;
			font->nFixedWidth = 0;
			/* フォントがサポートしている形状 */
			font->lFontSupport =
				SUPPORT_FONT_STYLE_WEIGHT|SUPPORT_FONT_STYLE_ITALIC|SUPPORT_FONT_STYLE_UNDERLINE;

			FontSystemInfo.FontList.push_back(font);
		}
	}
	return 1;
}
 	
/*
 *	<summary>		:	フォントサービスを初期化する。
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	FALSE	: 初期化失敗
 *						TRUE	: 初期化成功
 *
 * 	<description>	:	本関数では、GENIFA2およびGENSKETCH2フォントを使用する場合
 *						に必要となる、フォントシステムを初期化する。
 *						本関数は、GENIFA2だけでなくGPI.DLLとしてGENSKETCH2からも
 *						呼び出される。
 *						サンプル版では動作しているWindows環境にあるフォント情報を
 *						取得し、ビットパターン生成用のDCを作成している。
 */
short	GPIInitFont()
{
	int SIZEX = 128;
	int SIZEY = 100;
	int MAX_PAL = 2;

	/* 初期化 */
	FontSystemInfo.FontList.clear();

	/* フォント情報初期化 */
	HDC hDesktop = GetDC(0);
	LOGFONT logFont;

	memset(&logFont, 0, sizeof(LOGFONT));
	logFont.lfCharSet = DEFAULT_CHARSET;

	EnumFontFamiliesEx(hDesktop, &logFont, (FONTENUMPROC)EnumFontFamExProc,
						   0, 0);
	ReleaseDC(0, hDesktop);
	
	
	GFont *font;
	std::list<GFont*>::iterator fi;

	/* ＭＳ　ゴシックを先頭にする */
	for( fi = FontSystemInfo.FontList.begin(); fi != FontSystemInfo.FontList.end(); fi++ ){
		font = *fi;
		//if( strcmp( (const char*)font->szFontName, "ＭＳ 明朝" ) == 0 ){
		//if( _tcscmp( (const TCHAR*)font->szFontName, TEXT("ＭＳ 明朝") ) == 0 ){
		if( _tcscmp( (const TCHAR*)font->szFontName,IDSTR_GPIWINFONT000 ) == 0 ){
			FontSystemInfo.FontList.splice(FontSystemInfo.FontList.begin(),
				FontSystemInfo.FontList, fi);
			break;
		}
	}
	for( fi = FontSystemInfo.FontList.begin(); fi != FontSystemInfo.FontList.end(); fi++ ){
		font = *fi;
		//if( strcmp( (const char*)font->szFontName, "ＭＳ ゴシック" ) == 0 ){
		//if( _tcscmp( (const TCHAR*)font->szFontName, TEXT("ＭＳ ゴシック") ) == 0 ){
		if( _tcscmp( (const TCHAR*)font->szFontName, IDSTR_GPIWINFONT000 ) == 0 ){
			FontSystemInfo.FontList.splice(FontSystemInfo.FontList.begin(),
				FontSystemInfo.FontList, fi);
			break;
		}
	}
	
	/* ワークメモリを確保する */
	FontSystemInfo.pFontWork = malloc(WORK_SIZE);
	if( FontSystemInfo.pFontWork == NULL ){
		return FALSE;
	}
	/* パターンメモリを確保する 100*100PIXEL 1BIT per PIXEL */
	FontSystemInfo.pFontPattern = malloc(PATTERNWORK_SIZE);
	if( FontSystemInfo.pFontPattern == NULL ){
		free(FontSystemInfo.pFontWork);
		return FALSE;
	}
	FontSystemInfo.nCurrentFontID = -1;
	FontSystemInfo.nCurrentFontWidth = -1;
	FontSystemInfo.nCurrentFontHeight = -1;
	FontSystemInfo.hFont = 0;

	/* 描画用ビットマップ作成 */
	hDesktop = GetDC(0);

	//	メモリデバイスコンテキストを作成する
	FontSystemInfo.hMemDC = CreateCompatibleDC( hDesktop );

	//////////////////////////////////////////////////////////////////////
	//  フォント表示用仮想VRAMを作成する
	RGBQUAD paldata[2];
	paldata[1].rgbRed = 0;
	paldata[1].rgbGreen = 0;
	paldata[1].rgbBlue = 0;
	paldata[1].rgbReserved = 0;
	paldata[0].rgbRed = 0xff;
	paldata[0].rgbGreen = 0xff;
	paldata[0].rgbBlue = 0xff;
	paldata[0].rgbReserved = 0;

	FontSystemInfo.pbm = (BITMAPINFO*)new char[sizeof(BITMAPINFOHEADER)+sizeof(RGBQUAD)*MAX_PAL];

	/*	BITMAP情報構造体にデータをセット		*/
	FontSystemInfo.pbm->bmiHeader.biSize = sizeof(BITMAPINFOHEADER);	//	構造体のサイズ
	FontSystemInfo.pbm->bmiHeader.biWidth = SIZEX;		//	Xのピクセル数
	FontSystemInfo.pbm->bmiHeader.biHeight = -SIZEY;		//	Yのピクセル数 縦反転
	FontSystemInfo.pbm->bmiHeader.biPlanes = 1;	//	カラープレーン数
	FontSystemInfo.pbm->bmiHeader.biBitCount	= 1;//	1ピクセルのビット数
	FontSystemInfo.pbm->bmiHeader.biCompression = BI_RGB;//通常
	FontSystemInfo.pbm->bmiHeader.biSizeImage = ( (SIZEX +7 ) / 8 ) * SIZEY;
	FontSystemInfo.pbm->bmiHeader.biXPelsPerMeter = 0;
	FontSystemInfo.pbm->bmiHeader.biYPelsPerMeter = 0;
	FontSystemInfo.pbm->bmiHeader.biClrUsed       = 0;
	FontSystemInfo.pbm->bmiHeader.biClrImportant  = 0;

	//パレットデータコピー
	memcpy( FontSystemInfo.pbm->bmiColors, paldata, sizeof(RGBQUAD)*MAX_PAL );

	FontSystemInfo.hBitmap = CreateDIBSection(
		hDesktop,/* デバイス コンテキストのハンドル */
		FontSystemInfo.pbm,/*ビットマップのサイズ､ 形式､ およびカラー データを含む構造体のアドレス */
		DIB_RGB_COLORS,/* カラー データの種類 (RGB値またはパレットのインデックス) を示す値 */
		(void**)&FontSystemInfo.pFrameBuffer,/* ビットマップのビット値へのポインタを受け取る変数へのポインタ */
		NULL,/* ファイル マッピング オブジェクトのハンドル (省略可能) */
		0);/* ファイル マッピング オブジェクト内のビットマップのビット値へのオフセット */
	//	ビットマップを選択する

	FontSystemInfo.hBitmapOrg = (HBITMAP)SelectObject(FontSystemInfo.hMemDC, FontSystemInfo.hBitmap);

	ReleaseDC(0, hDesktop);
	return TRUE;
}

/*
 *	<summary>		:	指定の名称をもつフォントのロード
 *
 *	<parameter>		:	char *pszFontName;	:フォント名文字列
 *
 *	<return>		:	NULL	: 取得失敗
 *						NULL以外: フォントハンドル
 *
 * 	<description>	:	本関数は、フォントを使用する前に必ず呼び出される関数で、
 *						指定のフォント名のフォントデータを(必要であれば)メモリに
 *						展開し、そのフォントハンドルを返す。
 *						サンプルでは、フォントリストから目的のフォントを探し出し、
 *						フォントハンドルを作成する。
 */
//HGFONT	GPILoadFont( char *pszFontName )
HGFONT	GPILoadFont( GTCHAR *pszFontName )
{
	GFontHandle *pFont;
	GFontAttribute *pAttr;
	short nID = -1;
	/* フォント名からフォントIDを探す */
	GFont *font;
	std::list<GFont*>::iterator fi;
	for( fi = FontSystemInfo.FontList.begin(); fi != FontSystemInfo.FontList.end(); fi++ ){
		font = *fi;
		//if( strcmp( (const char*)font->szFontName, pszFontName ) == 0 ){
		if( _tcscmp( (const TCHAR*)font->szFontName, pszFontName ) == 0 ){
			nID = font->nID;
			break;
		}
	}

	if( nID == -1 ){
		return (HGFONT)0;/* 見つからなかった */
	}
	pFont = (GFontHandle *)malloc( sizeof(GFontHandle) );
	if( !pFont ){
		return (HGFONT)0;
	}
	pAttr = (GFontAttribute *)malloc( sizeof(GFontAttribute) );
	if( !pAttr ){
		free( pFont );
		return (HGFONT)0;
	}
	memset( pAttr, 0, sizeof(GFontAttribute) );
	/* 一応デフォルト値をセットしておく */
	pAttr->usHeight = FONTSIZE_X;
	pAttr->usWidth = FONTSIZE_Y;

	pFont->pgfaAttribute = pAttr;
	pFont->nAttributeType = ATTR_TYPE_GFONTSTRUCT;

	pAttr->ucXScale = 1;
	pAttr->ucYScale = 1;
	pFont->nID = nID;

	//strcpy( (char*)FontSystemInfo.nCurrentFontName, pszFontName );
	_tcscpy( (TCHAR*)FontSystemInfo.nCurrentFontName, pszFontName );
	return (HGFONT)pFont;
}
/*
 *	<summary>		:	指定フォントの文字のサイズを設定する。
 *
 *	<parameter>		:	(i) HGFONT hFont		: フォントハンドル
 *						(i) short nWidth		: 文字の幅
 *						(i) short nHeight		: 文字の高さ
 *
 *	<return>		:	FALSE	:設定失敗
 *						TRUE	:設定成功
 *
 * 	<description>	:	本関数は、フォントハンドルで指定される文字の
 *						幅と高さを指定する関数である。
 */
short	GPISetSize( HGFONT hFont, short nWidth, short nHeight )
{
	GFontHandle *pFont = (GFontHandle *)hFont;
	if( !pFont ){
		return FALSE;
	}
	pFont->pgfaAttribute->usWidth = nWidth;
	pFont->pgfaAttribute->usHeight = nHeight;

	
	return TRUE;
}
/*
 *	<summary>		:	指定のフォントハンドルのフォントサイズを取得する
 *
 *	<parameter>		:	(i) HGFONT hFont		: フォントハンドル
 *						(o) short *nWidth		: 文字の幅
 *						(o) short *nHeight		: 文字の高さ
 *
 *	<return>		:	FALSE	: 取得失敗
 *						TRUE	: 取得成功
 *
 * 	<description>	:	本関数は、フォントハンドルで指定される文字の
 *						幅と高さを取得する関数である。
 */
short	GPIGetSize( HGFONT hFont, short *nWidth, short *nHeight )
{
	GFontHandle *pFont = (GFontHandle *)hFont;
	if( !pFont ){
		return FALSE;
	}

	*nWidth = pFont->pgfaAttribute->usWidth;
	*nHeight = pFont->pgfaAttribute->usHeight;
	return TRUE;
}

/*
 *	<summary>		:	指定のフォントハンドルの文字属性を設定する。
 *
 *	<parameter>		:	(i/o) HGFONT hFont		: フォントハンドル
 *						(i) *pgfaAttribute		: 文字属性
 *
 *	<return>		:	FALSE	:設定失敗
 *						TRUE	:設定成功
 *
 * 	<description>	:	本関数は、フォントハンドルで指定されるフォントの
 *						属性を設定する関数である。
 *						属性情報設定には、GFontAttribute構造体を使用する。
 */
short	GPISetFontAttribute( HGFONT hFont, GFontAttribute *pgfaAttribute )
{
	GFontHandle *pFont = (GFontHandle *)hFont;
	if( !pFont ){
		return FALSE;
	}

	*pFont->pgfaAttribute = *pgfaAttribute;

	pFont->pgfaAttribute->usWidth = pgfaAttribute->usWidth;
	pFont->pgfaAttribute->usHeight = pgfaAttribute->usHeight;
	pFont->pgfaAttribute->usWidth = pgfaAttribute->usWidth;

	pFont->pgfaAttribute->pData = pgfaAttribute->pData;
	pFont->pgfaAttribute->usItalic = pgfaAttribute->usItalic;
	pFont->pgfaAttribute->usOutline = pgfaAttribute->usOutline;
	pFont->pgfaAttribute->usWeight = pgfaAttribute->usWeight;
	pFont->pgfaAttribute->ucXScale = pgfaAttribute->ucXScale;
	pFont->pgfaAttribute->ucYScale = pgfaAttribute->ucYScale;
	// mengxk add 2007/10/16 >>
	pFont->pgfaAttribute->ucDirection = pgfaAttribute->ucDirection;
	// mengxk add 2007/10/16 <<

	return TRUE;
}
/*
 *	<summary>		:	指定のフォントハンドルの現在の文字属性を取得する。
 *
 *	<parameter>		:	(i) HGFONT hFont		: フォントハンドル
 *						(o) *pgfaAttribute		: フォント属性
 *
 *	<return>		:	FALSE	: 取得失敗
 *						TRUE	: 取得成功
 *
 * 	<description>	:	本関数は、フォントハンドルで指定されるフォントの
 *						属性を取得する関数である。
 *						属性情報取得には、GFontAttribute構造体を使用する。
 */
short	GPIGetFontAttribute( HGFONT hFont, GFontAttribute *pgfaAttribute )
{
	GFontHandle *pFont = (GFontHandle *)hFont;
	if( !pFont ){
		return FALSE;
	}

	*pgfaAttribute = *pFont->pgfaAttribute;
	return TRUE;
}
/*
 *	<summary>		:	指定のフォントハンドルの文字属性を設定する。
 *
 *	<parameter>		:	(i/o) HGFONT hFont				: フォントハンドル
 *						(i) short *pnAttributeArray		: フォント属性
 *
 *	<return>		:	FALSE	:設定失敗
 *						TRUE	:設定成功
 *
 * 	<description>	:	本関数は、フォントハンドルで指定されるフォントの
 *						属性を設定する関数である。
 *						属性情報設定には、shortの配列を使用する。
 *						サンプル版では未対応。
 */
short	GPISetFontUserAttribute( HGFONT hFont, short *pnAttributeArray )
{
	return FALSE;
}
/*
 *	<summary>		:	指定のフォントハンドルの現在の文字属性を取得する。
 *
 *	<parameter>		:	(i) HGFONT hFont				: フォントハンドル
 *						(o) short *pnAttributeArray		: フォント属性配列へのポインタ
 *
 *	<return>		:	FALSE	: 取得失敗
 *						TRUE	: 取得成功
 *
 * 	<description>	:	本関数は、フォントハンドルで指定されるフォントの
 *						属性を取得する関数である。
 *						属性情報取得には、shortの配列を使用する。
 *						サンプル版では未対応。
 */
short	GPIGetFontUserAttribute( HGFONT hFont, short *pnAttributeArray )
{
	return FALSE;
}

/*
 *	<summary>:	指定文字のパターンを取得する。
 *
 *	<parameter>:	(i) HGFONT hFont				: フォントハンドル
 *					(i/o) GFontPattern *pgfpPattern	: フォントパターン構造体
typedef struct _GFontPattern{
	char *pcChar;					 (i) 文字データへのポインタ 
	char *pcNextChar;				 (o) 次の文字データへのポインタ
	short nWidth;					 (o) 幅 
	short nHeight;					 (o) 高さ 
	short nBpp;						 (o) １ピクセルあたりのドット数
	char *pcPattern;				 (o) パターンへのポインタ 
}GFontPattern;

pcCharに取得したい文字へのポインタをセットする。
（文字列の中のポインタをセットする）
GPIはpcCharから何バイトかのデータを取り出してパターンを作成し、
パターンをpcPatternに格納して、次の文字へのポインタをpcNextCharに
セットする
 *
 *	<return>:	FALSE	: 取得失敗
 *				TRUE	: 取得成功
 *
 * 	<description>	:	本関数は、指定文字のフォントパターンを取得する。
 *						フォントパターンを作成する前に、文字列が2バイト
 *						文字か、1バイト文字化を判断して文字パターンを
 *						作成する必要がある。
 */
/* Ver.2.00 階調フォント対応 >> */
#ifndef __FONT_4BPP__
short	GPIGetFontPattern( HGFONT hFont, GFontPattern *pgfpPattern )
{
	short x,y;
	short xlen;
	unsigned char *pData;
	
	GFontHandle *pFont = (GFontHandle *)hFont;
	if( !pFont ){
		return FALSE;
	}
	/* 使用するフォントファイルがカレントフォントと違うなら */

	if( (pFont->nID != FontSystemInfo.nCurrentFontID)||
		(pFont->pgfaAttribute->usWidth != FontSystemInfo.nCurrentFontWidth)||
		(pFont->pgfaAttribute->usHeight != FontSystemInfo.nCurrentFontHeight)||
		(pFont->pgfaAttribute->usItalic != FontSystemInfo.nCurrentFontItalic)||
		(pFont->pgfaAttribute->usWeight != FontSystemInfo.nCurrentFontWeight) ){

		ChangeFont( hFont );
	}
	
	//unsigned char wk[3];
	TCHAR wk[10];
	int strl;
#ifdef _UNICODE
	wk[0] = *pgfpPattern->pcChar;
	wk[1] = 0;
	pgfpPattern->pcNextChar = pgfpPattern->pcChar + 1;
	strl = 1;
#else
	BYTE cCode;
	BYTE cCode2;
	cCode = (BYTE)*pgfpPattern->pcChar;
	cCode2 = ((BYTE*)pgfpPattern->pcChar)[1];
	//////////////////////////////////////////////
	//2バイト文字なら
//	if(((0x80<=cCode) && (cCode<=0x9f)) || ((0xe0<=cCode) && (cCode<=0xfc))){
	if(
		(((0x80<=cCode) && (cCode<=0x9f)) || ((0xe0<=cCode) && (cCode<=0xfc)))&&
		(((0x40<=cCode2) && (cCode2<=0x7e)) || ((0x80<=cCode2) && (cCode2<=0xfc)))
		){
		//現在シフトJISのみ対応
		memcpy( wk, pgfpPattern->pcChar, sizeof(WORD) );
		wk[2] = 0;
		pgfpPattern->pcNextChar = pgfpPattern->pcChar+sizeof(WORD);
		strl = sizeof(WORD);
	}else{
		wk[0] = *pgfpPattern->pcChar;
		wk[1] = 0;
		pgfpPattern->pcNextChar = pgfpPattern->pcChar+sizeof(char);
		strl = sizeof(char);
	}
#endif

	//////////////////////////////////////////////
	//仮想VRAMに描画
	RECT rBox;
	rBox.left = 0;
	rBox.right = 128;
	rBox.top = 0;
	rBox.bottom = 100;
	memset( FontSystemInfo.pFrameBuffer, 0, ( (128+7 ) / 8 ) * 100 );
	//DrawText( FontSystemInfo.hMemDC, (const char*)wk, -1, &rBox, 0 );
	//	GENSK V150-005	「&」（半角アンパサンド）が描画されない		04/05/08	y.takahashi	>>
	//DrawText( FontSystemInfo.hMemDC, (const TCHAR*)wk, -1, &rBox, 0 );
	DrawText( FontSystemInfo.hMemDC, (const TCHAR*)wk, -1, &rBox, DT_NOPREFIX );
	//	GENSK V150-005	「&」（半角アンパサンド）が描画されない		04/05/08	y.takahashi	<<

	SIZE patsize;

	//////////////////////////////////////////////
	//本当のパターンサイズを取得
	GetTextExtentPoint32(
		FontSystemInfo.hMemDC,         // デバイスコンテキストのハンドル
		  //(char*)wk,  // 文字列
		  (TCHAR*)wk,  // 文字列
		  strl,      // 文字列内の文字数
		  &patsize      // 文字列のサイズ
	);


	//////////////////////////////////////////////
	//パターンを取り込む
	xlen = (short)((patsize.cx)+7)/8;
	pData = (unsigned char *)FontSystemInfo.pFontPattern;
	for( y=0; y<patsize.cy; y++ ){
		for( x=0; x<xlen; x++ ){
			*pData++ = ((unsigned char *)FontSystemInfo.pFrameBuffer)[y*(128/8) + x];
		}
	}

	pgfpPattern->nHeight = (short)patsize.cy;
	pgfpPattern->nWidth = (short)patsize.cx;
	pgfpPattern->nBpp = 1;
	pgfpPattern->pcPattern = (char*)FontSystemInfo.pFontPattern;

	pgfpPattern->nLeftMargin = 0;		/* 左マージン	*/
	pgfpPattern->nRightMargin = 0;		/* 右マージン	*/

	/* 成功 */
	return TRUE;
}
#else



short	GPIGetFontPattern( HGFONT hFont, GFontPattern *pgfpPattern )
{
//	short x,y;
	short xlen;
	unsigned char *pData;
	unsigned char *pPastData;
	
	GFontHandle *pFont = (GFontHandle *)hFont;
	if( !pFont ){
		return FALSE;
	}
	/* 使用するフォントファイルがカレントフォントと違うなら */

	if( (pFont->nID != FontSystemInfo.nCurrentFontID)||
		(pFont->pgfaAttribute->usWidth != FontSystemInfo.nCurrentFontWidth)||
		(pFont->pgfaAttribute->usHeight != FontSystemInfo.nCurrentFontHeight)||
		(pFont->pgfaAttribute->usItalic != FontSystemInfo.nCurrentFontItalic)||
		(pFont->pgfaAttribute->usWeight != FontSystemInfo.nCurrentFontWeight) ){

		ChangeFont( hFont );
	}
	
	//unsigned char wk[3];
	TCHAR wk[3];
	int strl;
#ifdef _UNICODE
	wk[0] = *pgfpPattern->pcChar;
	wk[1] = 0;
	pgfpPattern->pcNextChar = pgfpPattern->pcChar + 1;
	strl = 1;
#else
	BYTE cCode;
	BYTE cCode2;
	cCode = (BYTE)*pgfpPattern->pcChar;
	cCode2 = ((BYTE*)pgfpPattern->pcChar)[1];
	//////////////////////////////////////////////
	//2バイト文字なら
//	if(((0x80<=cCode) && (cCode<=0x9f)) || ((0xe0<=cCode) && (cCode<=0xfc))){
	if(
		(((0x80<=cCode) && (cCode<=0x9f)) || ((0xe0<=cCode) && (cCode<=0xfc)))&&
		(((0x40<=cCode2) && (cCode2<=0x7e)) || ((0x80<=cCode2) && (cCode2<=0xfc)))
		){
		//現在シフトJISのみ対応
		memcpy( wk, pgfpPattern->pcChar, sizeof(WORD) );
		wk[2] = 0;
		pgfpPattern->pcNextChar = pgfpPattern->pcChar+sizeof(WORD);
		strl = sizeof(WORD);
	}else{
		wk[0] = *pgfpPattern->pcChar;
		wk[1] = 0;
		pgfpPattern->pcNextChar = pgfpPattern->pcChar+sizeof(char);
		strl = sizeof(char);
	}
#endif

#if 0
	SIZE patsize;
	//////////////////////////////////////////////
	//本当のパターンサイズを取得
	GetTextExtentPoint32(
		FontSystemInfo.hMemDC,         // デバイスコンテキストのハンドル
		  //(char*)wk,  // 文字列
		  (TCHAR*)wk,  // 文字列
		  strl,      // 文字列内の文字数
		  &patsize      // 文字列のサイズ
	);
#endif

	//////////////////////////////////////////////
	//パターンを取り込む

	//http://marupeke296.com/WINT_GetGlyphOutline.html


	TEXTMETRIC tm;
	GetTextMetrics(FontSystemInfo.hMemDC, &tm);

	int          xStart = 0;
	int          yStart = 0;
	
	int          i, j;
	int          x, y;
	int          nWidth, nHeight;
	int          nLine;
	BYTE         alpha;
	DWORD        dwBufferSize;
	LPBYTE       lp, lpBuffer;
	GLYPHMETRICS gm;
	MAT2 mat2 = {
		{0, 1}, {0, 0}, {0, 0}, {0, 1}
	};

	dwBufferSize = GetGlyphOutline(FontSystemInfo.hMemDC, *pgfpPattern->pcChar, GGO_GRAY8_BITMAP, &gm, 0, NULL, &mat2);
	lpBuffer = (LPBYTE)HeapAlloc(GetProcessHeap(), HEAP_ZERO_MEMORY, dwBufferSize);
	GetGlyphOutline(FontSystemInfo.hMemDC, *pgfpPattern->pcChar, GGO_GRAY8_BITMAP, &gm, dwBufferSize, lpBuffer, &mat2);

	nLine   = ((gm.gmBlackBoxX + 3) / 4) * 4;
	nWidth  = gm.gmBlackBoxX;
	nHeight = gm.gmBlackBoxY;

	x = xStart + gm.gmptGlyphOrigin.x;
	y = yStart - gm.gmptGlyphOrigin.y;
		

	//パターン	
	int          nPatWidth, nPatHeight;

	nPatWidth  = gm.gmCellIncX;
	nPatHeight  = tm.tmHeight;
	xlen = (short)((nPatWidth*BPP_PAT)+7)/8;
	pData = (unsigned char *)FontSystemInfo.pFontPattern;
	memset( pData, 0, PATTERNWORK_SIZE );

	unsigned char cParam = 0;
	
	//パターン開始まで飛ばす
	pData = pData + (xlen * (tm.tmHeight-tm.tmDescent-gm.gmptGlyphOrigin.y) ) + gm.gmptGlyphOrigin.x/2;
	pPastData = pData;

	for (i = 0; i < nHeight; i++) {
		//パターン開始まで飛ばす


		for (j = 0; j < nWidth; j++) {

			alpha = *(lpBuffer + (i * nLine) + j);

			if( alpha == 0 ){
				cParam = 0;
			}else{
				cParam = (short)alpha*15/64;
			}
			if( !((j+gm.gmptGlyphOrigin.x%2) % 2) ){
				//偶数
				*pData = cParam<<BPP_PAT;
			}else{
				//奇数
				*pData |= cParam & 0x0f;
				*pData++;
			}

		}

		//パターン
		pData = pPastData + xlen;
		pPastData = pData;

	}
	xStart += gm.gmCellIncX;

	HeapFree(GetProcessHeap(), 0, lpBuffer);
	
	//////////////////////////////////////////////////////////
	
	pgfpPattern->nHeight = nPatHeight;
	pgfpPattern->nWidth = nPatWidth;
	pgfpPattern->nBpp = BPP_PAT;
	pgfpPattern->pcPattern = (char*)FontSystemInfo.pFontPattern;

	pgfpPattern->nLeftMargin = 0;		/* 左マージン	*/
	pgfpPattern->nRightMargin = 0;		/* 右マージン	*/

	/* 成功 */
	return TRUE;
}
#endif
/* Ver.2.00 階調フォント対応 >> */

/*
 *	<summary>		:	フォントハンドルを解放する。
 *
 *	<parameter>		:	(i) HGFONT hFont				: フォントハンドル
 *					
 *	<return>		:	なし
 *
 * 	<description>	:	本関数は、GPILoadFontでロードされたフォントハンドル
 *						を解放する。
 */
void	GPIReleaseFont( HGFONT hFont )
{
	GFontHandle *pFont = (GFontHandle *)hFont;
	if( !pFont ){
		return;
	}
	if( pFont->nAttributeType == ATTR_TYPE_GFONTSTRUCT && (pFont->pgfaAttribute) ){
		free( pFont->pgfaAttribute );
	}
	if( pFont->nAttributeType == ATTR_TYPE_ARRAY && (pFont->pnAttributeArray) ){
		free( pFont->pnAttributeArray );
	}
	free( pFont );
}
/*
 *
 *   <histroy>		:  1.00    T.Kimura      新規作成（2002/07/17)
 *
 *	<summary>		:	フォントサービスを終了する。
 *
 *	<parameter>		:	なし
 *					
 *	<return>		:	なし
 *
 * 	<description>	:	本関数は、GENIFA2のフォントシステムの
 *						終了処理を行う。本関数では、フォントを使用する
 *						際に確保したメモリなどを解放します。
 */
void	GPIQuitFont()
{
	/* ワークメモリを開放する */
	if( FontSystemInfo.pFontWork ){
		free( FontSystemInfo.pFontWork );
	}
	if( FontSystemInfo.pFontPattern ){
		free( FontSystemInfo.pFontPattern );
	}


	GFont *font;
	std::list<GFont*>::iterator fi;
	for( fi = FontSystemInfo.FontList.begin(); fi != FontSystemInfo.FontList.end(); fi++ ){
		font = *fi;
		delete font;
	}
	FontSystemInfo.FontList.clear();


	(HBITMAP)SelectObject(FontSystemInfo.hMemDC, FontSystemInfo.hBitmapOrg);
	DeleteObject( FontSystemInfo.hBitmap );
	DeleteDC(FontSystemInfo.hMemDC);
}
/*
 *	<summary>		:	文字パターン格納用のワークエリアを設定する。
 *
 *	<parameter>		:	(i) char *pcWorkArea		: ワークエリアへのポインタ
 *						(i) long lBytes				: ワークエリアサイズ
 *					
 *	<return>		:	なし
 *
 *	<desctiption>	:未使用。I/Fのみ定義
 */
void	GPISetWorkArea( char *pcWorkArea, long lBytes)
{
}

/*
 *	<summary>		:	サポートするフォントの数を取得する
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	サポートするフォント数
 *
 *	<desctiption>	:	動作環境でサポートされているフォントの数を取得する。
 *						本関数は、GPIGetFontInformationとセットで使用され、
 *						ここで返したフォント数分GPIGetFontInformationが呼び出
 *						される。
 */
short	GPIGetFontCount()
{
	return FontSystemInfo.FontList.size();
}

/*
 *	<summary>		:	nIndex番目のフォントの情報を取得する。
 *
 *	<parameter>		:	(i) short nIndex;			: フォント番号
 *						(o) GFont *pgfFont;			: フォント情報
 *
 *	<return>		:	FALSE	: 取得失敗
 *						TRUE	: 取得成功
 *
 *	<desctiption>	:	動作環境でサポートされているフォント情報を取得する。
 *						本関数は、GPIGetFontCountとセットで使用され、nIndexで
 *						指定される、nIndex番号で指定されたフォントの情報を帰す。
 */
short	GPIGetFontInformation( short nIndex, GFont **pgfFont )
{
	short i;
	if( FontSystemInfo.FontList.size() <= (unsigned short)nIndex ){
		return FALSE;
	}
//	*pgfFont = &FontSystemInfo.pGFontTable[nIndex];
	GFont *font;
	std::list<GFont*>::iterator fi;
	for( i=0,fi = FontSystemInfo.FontList.begin(); fi != FontSystemInfo.FontList.end(); fi++,i++ ){
		font = *fi;
		if( i == nIndex ){
			*pgfFont = font;
			break;
		}
	}
	return TRUE;
}

/*
 *	<summary>		:	指定文字列の文字数をカウントする。
 *
 *	<parameter>		:	(i) HGDRAW hDraw;			: 描画ハンドル
 *						(i) char *pszString;		: 文字列
 *
 *	<return>		:	文字列長
 *
 *	<desctiption>	:	指定文字の文字列長をカウントする。
 *						2バイト文字は1文字とカウントする。
 */
//unsigned long GPIGetStringLength( HGDRAW hDraw, char *pszString )
unsigned long GPIGetStringLength( HGDRAW hDraw, GTCHAR *pszString )
{
	unsigned long ulCount;
#ifndef _UNICODE
	long l,lLen;
	BYTE byChar;
	BYTE byChar2;
#endif
	
#ifdef _UNICODE
	ulCount = _tcslen( pszString );
#else
	lLen = strlen( pszString );
	for( ulCount = 0, l = 0; l < lLen; ulCount++ ){
		byChar = (BYTE)pszString[l];
		byChar2 = (BYTE)pszString[l+1];
//		if(((0x80<=byChar) && (byChar<=0x9f)) 
//			|| ((0xe0<=byChar) && (byChar<=0xfc))){
		if(
			(((0x80<=byChar) && (byChar<=0x9f)) || ((0xe0<=byChar) && (byChar<=0xfc)))&&
			(((0x40<=byChar2) && (byChar2<=0x7e)) || ((0x80<=byChar2) && (byChar2<=0xfc)))
			){
			l+=2;
		}else{
			l++;
		}
	}
#endif
	return ulCount;
}

/*
 *	<summary>		:	指定文字列中の指定文字の直前の文字を取得する。
 *
 *	<parameter>		:	(i) HGDRAW hDraw;			: 描画ハンドル
 *						(i) char *pszString;		: 文字列
 *						(i) char *pszNow;			: 指定文字
 *
 *	<return>		:	直前の文字へのポインタ
 *
 *	<desctiption>	:	指定文字列中の指定文字の直前の文字を取得する。
 *						現在のフォント情報に対応する文字コードに応じて
 *						直前の文字を戻り値として返す。
 */
//char* GPIGetPrevChar( HGDRAW hDraw, char *pszString, char *pszNow )
GTCHAR* GPIGetPrevChar( HGDRAW hDraw, GTCHAR *pszString, GTCHAR *pszNow )
{
	short fLeadByte = FALSE;
	//char *pChar;
	GTCHAR *pChar;
	long l,lLen;
#ifndef _UNICODE
	BYTE byChar;
	BYTE byChar2;
#endif

	//lLen = strlen( pszString );
	lLen = _tcslen( pszString );
	pChar = NULL;
	for( l = 0; l < lLen; l++ ){
		if( &pszString[l] == pszNow ){
			return pChar;
		}
#ifdef _UNICODE
		pChar = &pszString[l];
#else
		byChar = (BYTE)pszString[l];
		byChar2 = (BYTE)pszString[l+1];
//		if(fLeadByte == FALSE && (((0x80<=byChar) && (byChar<=0x9f)) 
//					|| ((0xe0<=byChar) && (byChar<=0xfc)))){
		if(fLeadByte == FALSE && 
			(
			(((0x80<=byChar) && (byChar<=0x9f)) || ((0xe0<=byChar) && (byChar<=0xfc))) &&
			(((0x40<=byChar2) && (byChar2<=0x7e)) || ((0x80<=byChar2) && (byChar2<=0xfc)))
			)
			){
			pChar = &pszString[l];
			fLeadByte = TRUE;
		}else{
			if( fLeadByte == TRUE ){	/* 2バイト文字 */
				fLeadByte = FALSE;
			}else{						/* 1バイト文字 */
				pChar = &pszString[l];
			}
		}
#endif
	}
	return pChar;
}

/*
 *	<summary>		:	指定文字列中の指定文字の直後の文字を取得する。
 *
 *	<parameter>		:	(i) HGDRAW hDraw;			: 描画ハンドル
 *						(i) char *pszString;		: 文字列
 *						(i) char *pszNow;			: 指定文字
 *
 *	<return>		:	直前の文字へのポインタ
 *
 *	<desctiption>	:	指定文字列中の指定文字の直後の文字を取得する。
 *						現在のフォント情報に対応する文字コードに応じて
 *						直後の文字を戻り値として返す。
 */
//char* GPIGetNextChar( HGDRAW hDraw, char *pszString, char *pszNow )
GTCHAR* GPIGetNextChar( HGDRAW hDraw, GTCHAR *pszString, GTCHAR *pszNow )
{
	short fFind = FALSE;
	short fLeadByte = FALSE;
	//char *pChar;
	GTCHAR *pChar;
	long l,lLen;
#ifndef _UNICODE
	BYTE byChar;
	BYTE byChar2;
#endif

	//lLen = strlen( pszString );
	lLen = _tcslen( pszString );
	pChar = NULL;
	for( l = 0; l < lLen; l++ ){
#ifdef _UNICODE
		pChar = &pszString[l];
		if( fFind ){
			return &pszString[l];
		}
#else
		byChar = (BYTE)pszString[l];
		byChar2 = (BYTE)pszString[l+1];
//		if(fLeadByte == FALSE && (((0x80<=byChar) && (byChar<=0x9f)) 
//					|| ((0xe0<=byChar) && (byChar<=0xfc)))){
		if(fLeadByte == FALSE && 
			(
			(((0x80<=byChar) && (byChar<=0x9f)) || ((0xe0<=byChar) && (byChar<=0xfc))) &&
			(((0x40<=byChar2) && (byChar2<=0x7e)) || ((0x80<=byChar2) && (byChar2<=0xfc)))
			)
			){
			pChar = &pszString[l];
			if( fFind ){
				return &pszString[l];
			}
			fLeadByte = TRUE;
		}else{
			if( fLeadByte == TRUE ){	/* 2バイト文字 */
				fLeadByte = FALSE;
			}else{						/* 1バイト文字 */
				if( fFind ){
					return &pszString[l];
				}
			}
		}
#endif
		if( &pszString[l] == pszNow ){
			fFind = TRUE;
		}
	}
	return &pszString[l];
}

HFONT GetFontHandle()
{
	return FontSystemInfo.hFont;
}

short	GPIGetFontSizeInfo( HGFONT hFont, GFontPattern *pgspSizeInfo )
{
	GFontHandle *pFont = (GFontHandle *)hFont;
	if( !pFont ){
		return FALSE;
	}
	/* 使用するフォントファイルがカレントフォントと違うなら */

	if( (pFont->nID != FontSystemInfo.nCurrentFontID)||
		(pFont->pgfaAttribute->usWidth != FontSystemInfo.nCurrentFontWidth)||
		(pFont->pgfaAttribute->usHeight != FontSystemInfo.nCurrentFontHeight)||
		(pFont->pgfaAttribute->usItalic != FontSystemInfo.nCurrentFontItalic)||
		(pFont->pgfaAttribute->usWeight != FontSystemInfo.nCurrentFontWeight) ){

		ChangeFont( hFont );
	}
	
	//unsigned char wk[3];
	TCHAR wk[3];
	int strl;
#ifdef _UNICODE
	wk[0] = *pgspSizeInfo->pcChar;
	wk[1] = 0;
	pgspSizeInfo->pcNextChar = pgspSizeInfo->pcChar + 1;
	strl = 1;
#else
	BYTE cCode;
	BYTE cCode2;
	cCode = (BYTE)*pgspSizeInfo->pcChar;
	cCode2 = ((BYTE*)pgspSizeInfo->pcChar)[1];
	//////////////////////////////////////////////
	//2バイト文字なら
//	if(((0x80<=cCode) && (cCode<=0x9f)) || ((0xe0<=cCode) && (cCode<=0xfc))){
	if(
		(((0x80<=cCode) && (cCode<=0x9f)) || ((0xe0<=cCode) && (cCode<=0xfc)))&&
		(((0x40<=cCode2) && (cCode2<=0x7e)) || ((0x80<=cCode2) && (cCode2<=0xfc)))
		){
		//現在シフトJISのみ対応
		memcpy( wk, pgspSizeInfo->pcChar, sizeof(WORD) );
		wk[2] = 0;
		pgspSizeInfo->pcNextChar = pgspSizeInfo->pcChar+sizeof(WORD);
		strl = sizeof(WORD);
	}else{
		wk[0] = *pgspSizeInfo->pcChar;
		wk[1] = 0;
		pgspSizeInfo->pcNextChar = pgspSizeInfo->pcChar+sizeof(char);
		strl = sizeof(char);
	}
#endif

	SIZE patsize;

	//////////////////////////////////////////////
	//本当のパターンサイズを取得
	GetTextExtentPoint32(
		FontSystemInfo.hMemDC,         // デバイスコンテキストのハンドル
		  //(char*)wk,  // 文字列
		  (TCHAR*)wk,  // 文字列
		  strl,      // 文字列内の文字数
		  &patsize      // 文字列のサイズ
	);


	pgspSizeInfo->nHeight = (short)patsize.cy;	/* 文字幅		*/
	pgspSizeInfo->nWidth = (short)patsize.cx;	/* 文字高さ		*/
	pgspSizeInfo->nBpp = 0;				/* Bit/Pixel	*/
	pgspSizeInfo->pcPattern = NULL;		/* データ		*/
	pgspSizeInfo->nLeftMargin = 0;		/* 左マージン	*/
	pgspSizeInfo->nRightMargin = 0;		/* 右マージン	*/

	/* 成功 */
	return TRUE;
}

#ifdef __cplusplus
};
#endif				//	__cplusplus
