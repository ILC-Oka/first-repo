/*
 * $(s)
 * ファイル名
 *			gpifont.c
 *
 * 機能
 *			(GPIポーティング時にフォントがある場合は必須)
 *			GPIのフォント関連処理
 *			  実機用のフォントがある場合は、フォントデータに合わせた処理を
 *			  実装すること
 *
 * 主関数
 *			GPIInitFont()				- 初期化
 *			GPILoadFont()				- ロード（フォントハンドル取得）
 *			GPISetSize()				- サイズ設定
 *			GPIGetSize()				- サイズ取得
 *			GPISetFontAttribute()		- 属性設定（GFontAttribute構造体）
 *			GPIGetFontAttribute()		- 属性取得（GFontAttribute構造体）
 *			GPISetFontUserAttribute()	- 属性設定（GInt16配列）
 *			GPIGetFontUserAttribute()	- 属性取得（GInt16配列）
 *			GPIGetFontPattern()			- パターンデータ取得
 *			GPIReleaseFont()			- リリース（ロードしたハンドル解放）
 *			GPIQuitFont()				- 終了処理
 *			GPIGetFontCount()			- 対応フォント数取得
 *			GPIGetFontInformation()		- 指定フォントの情報取得
 *			GPIGetStringLength()		- 指定文字列の長さ取得
 *			GPIGetPrevChar()			- 文字列中の指定位置の直前の文字を取得
 *			GPIGetNextChar()			- 文字列中の指定位置の次の文字を取得
 *			GPIGetFontSizeInfo()		- フォントのサイズ情報取得
 *			GPIGetStandardCharHeight()	- 指定フォントの標準の高さを取得
 *			GPIGetStandardCharWidth()	- 指定フォントの標準の幅を取得
 *			GPISetWorkArea()			- ワーク領域確保（将来拡張用･･･現在未使用）
 *
 * 著作権
 *			Copyright(c) 2019 International Laboratory Corp. 
 *
 * 履歴
 *          version   ( 作成/修正日 作成/修正者 )
 *          ---------------------------------------
 * @(h)     ver 1.00  ( '07.08.01   ILC         )
 *
 */
#ifndef _DEBUG
#define _SECURE_SCL 0
#endif

#ifdef __cplusplus
extern "C" {
#endif				//	__cplusplus

#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "genifa.h"
#include "gprivate.h"
#include "gwin.h"
#include "gevent.h"
#include "gtchar.h"

typedef unsigned long GUInt32;
typedef unsigned short GUInt16;
typedef unsigned char GUInt8;

typedef signed long GInt32;
typedef signed short GInt16;
typedef signed char GInt8;
	
#define G_TRUE 1
#define G_FALSE 0

#pragma warning(disable:4786)
#pragma warning(disable:4996)	// 文字列操作関数のサイズ未指定warning対策


#if 0
 #include "dynafont/includes/DigiTypeApi.h"
#endif
/*---------------------------------------------------------------------------
    定数の定義
----------------------------------------------------------------------------*/
#define FONTNUM						3				/* フォント数											*/
#define SMALL_CHAR_NUM				256				/* 半角文字の総文字数(空データも含む)					*/

#define STANDARD_STRING_LENGTH		2		/* 一般的な文字高さ取得機能についての一般的な文字数 */
#define	STANDARD_CHARACTER			'A'		/* 一般的な文字高さ取得機能についての一般的な半角文字 */



//#define BPP_PAT 4	//16階調
#define BPP_PAT 8	//256階調

#define FONT_HEIGHT				40				/* フォント高さ　最大		*/
#define FONT_BYTEPERLINE		40				/* 1ラインあたりのバイト数　最大	*/
#define PATTERN_BUF_SIZE		(FONT_HEIGHT*FONT_BYTEPERLINE)


/* フォント情報	*/
typedef struct _GPILocalFont{
	GInt16			nID;							/* フォントID				*/
	GTCHAR			szFontName[MAX_FONTNAME_LEN+1];	/* フォント名				*/
	short 			nWidth;							/* 文字の幅(BMPフォントのため固定)		*/
	short 			nHeight;						/* 文字の高さ(BMPフォントのため固定)	*/
}GPILocalFont;

/* フォントシステム全体情報	*/
typedef struct _GPIFontSystemInfo{
	GInt16 nCurrentFontID;				// 現状のフォントID

	GInt16				nTotalFonts;				/* フォントの数 			*/
	GFont				pGFontTable[FONTNUM];		/* フォントテーブル 		*/
	GFontHandle			pGFontHandleTable[FONTNUM];	/* フォントハンドルテーブル	*/
	GFontAttribute		pGFAttribute[FONTNUM];		/* 文字属性構造体格納用変数	*/
	GPILocalFont		*pCurrentFont;					/* 現在使用中のフォント 	*/
}GPIFontSystemInfo;

/* フォントパターン格納用バッファ */
static GUInt8 FontPatternBuffer[PATTERN_BUF_SIZE];
/* フォントシステム情報		*/
static GPIFontSystemInfo FontSystemInfo;		
/* フォント情報テーブル	 */
static GPILocalFont localfonts[FONTNUM]={
		/* ゴシックフォント */
		{ 0, {'G','o','t','h','i','c','1','6','\0'}, 16 ,16},
		{ 1, {'G','o','t','h','i','c','2','2','\0'}, 22 ,22},
		{ 2, {'G','o','t','h','i','c','2','8','\0'}, 28 ,28},
};

#if 0
DT_Handle hDtFont;
#endif
/*
*	<summary>		:	GPIフォント処理用内部情報を変更する
*
*	<parameter>		:	-
*
*	<return>		:	-
*
*	<description>	:	指定されたフォントハンドルの情報を内部の
*						GPIFontSystemInfoに設定する
*/
void ChangeFont( HGFONT hFont )
{
	GFontHandle *pFont = (GFontHandle *)hFont;
	GInt32 i=0;

	if(pFont->nID == FontSystemInfo.nCurrentFontID){
		return;
	}

	for(i=0; i<FONTNUM; i++)
	{
		if( localfonts[i].nID == pFont->nID ){
			/*フォントテーブル決定*/
			FontSystemInfo.pCurrentFont = (GPILocalFont*)&localfonts[i];
			FontSystemInfo.nCurrentFontID = pFont->nID;
			break;
		}
	}
}

#if 0
  	  #include "dynafont/includes/DFP-UDGothic-W6_oem.h"
   #define fdldata fdldata
#endif
/*
 *	<summary>		:	フォントサービスを初期化する。
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	G_FALSE	: 初期化失敗
 *						G_TRUE	: 初期化成功
 *
 * 	<description>	:	本関数では、GENIFA2およびGENSKETCH2フォントを使用する場合
 *						に必要となる、フォントシステムを初期化する。
 *						本関数は、GENIFA2だけでなくGPI.DLLとしてGENSKETCH2からも
 *						呼び出される。
 *						サンプル版では動作しているWindows環境にあるフォント情報を
 *						取得し、ビットパターン生成用のDCを作成している。
 */
short	GPIInitFont(void)
{
	short i;	/* フォントハンドルテーブル用カウンタ */
#if 0
	DT32_int ret=DT_SUCCESS;
	DT32_int mgrmemsz, fontmemsz;
	DT_FontData fjapan, ficon;
	DT_FontMgr	hMgr=NULL;
	DT_CacheSet cache1;
	DT32_int minisuggest;
 	DT_FontData dtfdata;
#endif
	/* フォントシステム情報構造体の初期化 */
	GDMZeroClear( &FontSystemInfo, sizeof(GPIFontSystemInfo) );

	/* トータルフォント数の初期化 */
	FontSystemInfo.nTotalFonts = FONTNUM;

	// フォントパターンバッファのクリア
	GDMZeroClear( FontPatternBuffer, sizeof(PATTERN_BUF_SIZE) );

	/* フォントテーブルおよびフォントハンドルテーブルの初期化 */
	for(i = 0;i < FontSystemInfo.nTotalFonts;i ++)
	{
		/* フォントテーブルの初期化 */
		FontSystemInfo.pGFontTable[i].nID = i;							/* フォントIDの初期化 					*/
#ifndef _WINDLL
		memcpy( FontSystemInfo.pGFontTable[i].szFontName, localfonts[i].szFontName, sizeof(GTCHAR)*(MAX_FONTNAME_LEN+1));
#else
		_gtscpy( FontSystemInfo.pGFontTable[i].szFontName, localfonts[i].szFontName);	/* フォント名の設定						*/
#endif

		/* フォントハンドルテーブルの初期化 */
		FontSystemInfo.pGFontHandleTable[i].nID = i;												/* フォントIDの初期化 */
		FontSystemInfo.pGFontHandleTable[i].pgfaAttribute = &FontSystemInfo.pGFAttribute[i];			/* フォント属性格納用変数の設定 */
        GDMZeroClear( FontSystemInfo.pGFontHandleTable[i].pgfaAttribute, sizeof(GFontAttribute) );/* フォント属性格納用変数の初期化 		*/
		FontSystemInfo.pGFontHandleTable[i].nAttributeType = ATTR_TYPE_GFONTSTRUCT;				/* フォント属性種別は構造体タイプを使用 */
	}
	
#if 0
	memset(&cache1,0,sizeof(DT_CacheSet));
	cache1.cachesize= 0x100000;		/* 1M Cache*/
	cache1.cachemem = (DT32_long*)malloc(cache1.cachesize);
	memset(cache1.cachemem,0,cache1.cachesize);
	cache1.condition.max_fontsize = 48;
	cache1.max_num = 0;	/* let DigiTypeAPI calculate it for us. */

	/* You can set cache here(API_Wide). Cache will be enabled only when DT_GRAYxxBMP_MODE when DT_CreateFontxx() */
	/* Or you can set cache by DT_Handle later. Choose 1 between API_Wide and DT_Handle based.					  */
	hMgr = DT_InitDigiType(NULL/*&cache1*/,NULL);

	dtfdata.fontdata= (DT8_char*) fdldata;
	dtfdata.nfsize	= (DT32_long) sizeof(fdldata);

	hDtFont = DT_CreateFontFromMem(hMgr, &dtfdata, DT_GRAY16BMP_MODE, NULL, NULL);
	if(!hDtFont){
		// CreateFont error.
//		MessageBox(NULL,"hFont Error: DT_CreateFontFromXXX().","Error",MB_ICONSTOP|MB_OK);
		DT_unInitDigiType(hMgr);
		return -1;
	}
	
	/* If you don't set cache when DT_InitDigiType(), you can set cache here. */
	ret = DT_SetFontStyle(hDtFont,DT_FCACHE_CACHESET_ADD,(DT32_int)(DT_void*)&cache1);
	if( ret < 0 ){
	  // When you called DT_SetFontStyle(), you can check the return value to know if it works.
	  // Something Error!
	  // MessageBox(NULL, "Something Error While DT_SetFontStyle()", "TestDigiTypeAPI", MB_OK|MB_ICONERROR);
	}
	// Get the details of cache(usually, how many characters will be cache) by this way.
	ret = DT_GetFontStyle(hDtFont,DT_FCACHE_CACHESET_ADD);
	if(ret){
		DT_CacheSet *pcs = (DT_CacheSet*)(DT_void*)ret;
		//pcs->max_num will tell you how many characters can be cached by cache1.
	}
	
	/* Use these two style to know memory usage. */
	mgrmemsz = DT_GetFontStyle(hDtFont,DT_FMEMORY_FONTMANAGER);	// DT_FontMgr based. (DigiTypeAPI wide)
	fontmemsz= DT_GetFontStyle(hDtFont,DT_FMEMORY_CREATEFONT);	// DT_Handle based.

	minisuggest = DT_GetFontStyle(hDtFont,DT_FMEMORY_CREATE_MINI_SGST);
	if(gDT_Set_Fix_Memory_Size==1 && (minisuggest+mgrmemsz) > gDT_MAXMEMORY_SIZE)
	{
	  // The working memory isn't enough to draw for all conditions. (fontsize, style, text length...etc.)
	  // Something might be error!
	  // Notice: minisuggest is font handle (DT_Handle) based. 
	  // If you call DT_CreateFontFromXXX() again to create a second font, 
	  // the second font's minisuggest should be Considered.

	  //MessageBox(NULL, "Working Memory might be NOT enough. Some text won't be shown in some conditions.", "TestDigiTypeAPI", MB_OK|MB_ICONERROR);
	}	
#endif	
	return G_TRUE;
}

/*
 *	<summary>		:	指定の名称をもつフォントのロード
 *
 *	<parameter>		:	GInt8 *pszFontName;	:フォント名文字列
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
HGFONT	GPILoadFont( GTCHAR *pszFontName )
{
	GInt32 i = 0;	/*ループカウンタ用*/
	
	for(i = 0;i < FontSystemInfo.nTotalFonts;i ++)
	{
		/*全フォント分、フォント名文字列が現在のフォントと同じか比較する*/
		if( _gtscmp( pszFontName, FontSystemInfo.pGFontTable[i].szFontName ) == 0 ){
			/*フォントテーブル決定*/
			FontSystemInfo.pCurrentFont = (GPILocalFont*)&localfonts[i];
			/*フォントハンドルを返す*/
			return (HGFONT)&FontSystemInfo.pGFontHandleTable[i];
		}
	}
	/*一致するフォントがなければエラーで返す*/
	return (HGFONT)NULL;

}
/*
 *	<summary>		:	指定フォントの文字のサイズを設定する。
 *
 *	<parameter>		:	(i) HGFONT hFont		: フォントハンドル
 *						(i) GInt16 nWidth		: 文字の幅
 *						(i) GInt16 nHeight		: 文字の高さ
 *
 *	<return>		:	G_FALSE	:設定失敗
 *						G_TRUE	:設定成功
 *
 * 	<description>	:	本関数は、フォントハンドルで指定される文字の
 *						幅と高さを指定する関数である。
 */
GInt16	GPISetSize( HGFONT hFont, GInt16 nWidth, GInt16 nHeight )
{
	GFontHandle *pFont = (GFontHandle *)hFont;
	if( !pFont ){
		return G_FALSE;
	}
	pFont->pgfaAttribute->usWidth = nWidth;
	pFont->pgfaAttribute->usHeight = nHeight;

	
	return G_TRUE;
}
/*
 *	<summary>		:	指定のフォントハンドルのフォントサイズを取得する
 *
 *	<parameter>		:	(i) HGFONT hFont		: フォントハンドル
 *						(o) GInt16 *nWidth		: 文字の幅
 *						(o) GInt16 *nHeight		: 文字の高さ
 *
 *	<return>		:	G_FALSE	: 取得失敗
 *						G_TRUE	: 取得成功
 *
 * 	<description>	:	本関数は、フォントハンドルで指定される文字の
 *						幅と高さを取得する関数である。
 */
GInt16	GPIGetSize( HGFONT hFont, GInt16 *nWidth, GInt16 *nHeight )
{
	GFontHandle *pFont = (GFontHandle *)hFont;
	if( !pFont ){
		return G_FALSE;
	}

	*nWidth = pFont->pgfaAttribute->usWidth;
	*nHeight = pFont->pgfaAttribute->usHeight;
	return G_TRUE;
}

/*
 *	<summary>		:	指定のフォントハンドルの文字属性を設定する。
 *
 *	<parameter>		:	(i/o) HGFONT hFont		: フォントハンドル
 *						(i) *pgfaAttribute		: 文字属性
 *
 *	<return>		:	G_FALSE	:設定失敗
 *						G_TRUE	:設定成功
 *
 * 	<description>	:	本関数は、フォントハンドルで指定されるフォントの
 *						属性を設定する関数である。
 *						属性情報設定には、GFontAttribute構造体を使用する。
 */
GInt16	GPISetFontAttribute( HGFONT hFont, GFontAttribute *pgfaAttribute )
{
	/* フォントハンドルの取得 */
	GFontHandle *pFont = (GFontHandle *)hFont;
	if( !pFont ){
		return G_FALSE;
	}
	pFont->pgfaAttribute->usWidth = pgfaAttribute->usWidth;
	pFont->pgfaAttribute->usHeight = pgfaAttribute->usHeight;

	*pFont->pgfaAttribute = *pgfaAttribute;

	return G_TRUE;
}
/*
 *	<summary>		:	指定のフォントハンドルの現在の文字属性を取得する。
 *
 *	<parameter>		:	(i) HGFONT hFont		: フォントハンドル
 *						(o) *pgfaAttribute		: フォント属性
 *
 *	<return>		:	G_FALSE	: 取得失敗
 *						G_TRUE	: 取得成功
 *
 * 	<description>	:	本関数は、フォントハンドルで指定されるフォントの
 *						属性を取得する関数である。
 *						属性情報取得には、GFontAttribute構造体を使用する。
 */
GInt16	GPIGetFontAttribute( HGFONT hFont, GFontAttribute *pgfaAttribute )
{
	/* フォントハンドルの取得 */
	GFontHandle *pFont = (GFontHandle *)hFont;
	if( !pFont ){
		return G_FALSE;
	}

	*pgfaAttribute = *pFont->pgfaAttribute;
	
	return G_TRUE;
}
/*
 *	<summary>		:	指定のフォントハンドルの文字属性を設定する。
 *
 *	<parameter>		:	(i/o) HGFONT hFont				: フォントハンドル
 *						(i) GInt16 *pnAttributeArray		: フォント属性
 *
 *	<return>		:	G_FALSE	:設定失敗
 *						G_TRUE	:設定成功
 *
 * 	<description>	:	本関数は、フォントハンドルで指定されるフォントの
 *						属性を設定する関数である。
 *						属性情報設定には、GInt16の配列を使用する。
 *						サンプル版では未対応。
 */
GInt16	GPISetFontUserAttribute( HGFONT hFont, GInt16 *pnAttributeArray )
{
	return G_FALSE;
}
/*
 *	<summary>		:	指定のフォントハンドルの現在の文字属性を取得する。
 *
 *	<parameter>		:	(i) HGFONT hFont				: フォントハンドル
 *						(o) GInt16 *pnAttributeArray		: フォント属性配列へのポインタ
 *
 *	<return>		:	G_FALSE	: 取得失敗
 *						G_TRUE	: 取得成功
 *
 * 	<description>	:	本関数は、フォントハンドルで指定されるフォントの
 *						属性を取得する関数である。
 *						属性情報取得には、GInt16の配列を使用する。
 *						サンプル版では未対応。
 */
GInt16	GPIGetFontUserAttribute( HGFONT hFont, GInt16 *pnAttributeArray )
{
	return G_FALSE;
}

/*
 *	<summary>:	指定文字のパターンを取得する。
 *
 *	<parameter>:	(i) HGFONT hFont				: フォントハンドル
 *					(i/o) GFontPattern *pgfpPattern	: フォントパターン構造体
 *							typedef struct _GFontPattern{
 *								GInt8 *pcChar;			 (i) 文字データへのポインタ 
 *								GInt8 *pcNextChar;		 (o) 次の文字データへのポインタ
 *								GInt16 nWidth;			 (o) 幅 
 *								GInt16 nHeight;			 (o) 高さ 
 *								GInt16 nBpp;				 (o) １ピクセルあたりのドット数
 *								GInt8 *pcPattern;		 (o) パターンへのポインタ 
 *							}GFontPattern;
 *
 *							pcCharに取得したい文字へのポインタをセットする。
 *							（文字列の中のポインタをセットする）
 *							GPIはpcCharから何バイトかのデータを取り出して
 *							パターンを作成し、パターンをpcPatternに格納して、
 *							次の文字へのポインタをpcNextCharにセットする。
 *
 *	<return>:	G_FALSE	: 取得失敗
 *				G_TRUE	: 取得成功
 *
 * 	<description>	:	本関数は、指定文字のフォントパターンを取得する。
 *						フォントパターンを作成する前に、文字列が2バイト
 *						文字か、1バイト文字化を判断して文字パターンを
 *						作成する必要がある。
 */
GInt16	GPIGetFontPattern( HGFONT hFont, GFontPattern *pgfpPattern )
{
    short   nWidth;                     /* 文字幅                               */
    short   nHeight;                    /* 文字高さ                             */

    static unsigned char renderBuffer[65536];
#if 0
    DT_Handle hnd = NULL;       /* フォントハンドル */
    DT16_ushort *ucs = NULL;    /* 描画文字列ポインタ */
    DT32_int ret = 0;
    DT32_int ucslen = 0;
    DT32_int spacing = 0;
    DT_TextInfo txtinfo;
#endif
	int i = 0;
    int j = 0;
 
	/* フォントハンドルの取得 */
	GFontHandle *pFont = (GFontHandle *)hFont;
	/* 文字コードの取得 */
//	usCode = (*(pgfpPattern->pcChar)) & 0xFF;
	
	//printf("height=%d\n", pgfpPattern->nHeight);
	/*フォントデータの先頭アドレスを取得*/
//	pucFontdata			= localfonts[pFont->nID].pFontData;
	nHeight 			= localfonts[pFont->nID].nHeight;

	pgfpPattern->pcNextChar = pgfpPattern->pcChar + 1;

#if 0
    hnd = hDtFont;
    spacing = 1;
    ucslen = 1;
    ucs = (DT16_ushort *)pgfpPattern->pcChar;

    DT_SetFontStyle(hnd,DT_FSTYLE_SIZEX,nHeight);
    DT_SetFontStyle(hnd,DT_FSTYLE_SIZEY,nHeight);
	
    /* フォントスタイルの設定 */
    DT_SetFontStyle(hnd,DT_FSTYLE_F_EDGE, DT_STYLE_NORMAL);
    DT_SetFontStyle(hnd,DT_FSTYLE_W_EDGE, 0);
    DT_SetFontStyle(hnd,DT_FSTYLE_SPACING, spacing);

    /* フォント情報の取得 */
    ret = DT_GetTextRect(hnd,ucs,ucslen,NULL,NULL,&txtinfo);
    nWidth = txtinfo.bmpwidth;

    /* フォントレンダリング */
    memset(renderBuffer, 0, 65536);
    ret = DT_RasterGrayBMP(hnd,ucs,ucslen,renderBuffer,0,0,txtinfo.xbytes,txtinfo.bmpheight);
//    ret = DT_RasterGrayBMP(hnd,ucs,ucslen,renderBuffer,0,0,nWidth,txtinfo.bmpheight);
    for(i=0; i<txtinfo.bmpheight; i++) {
        for(j=0; j<txtinfo.bmpwidth; j++) {
            renderBuffer[i * txtinfo.bmpwidth + j] = renderBuffer[i * txtinfo.xbytes + j] * 16;
	}
    }
#endif

	pgfpPattern->nWidth			= nWidth;				/* 文字幅を設定 				*/
//	pgfpPattern->nWidth			= txtinfo.xbytes;				/* 文字幅を設定 				*/
	pgfpPattern->nHeight		= nHeight;				/* 文字高さを設定 				*/
	pgfpPattern->nBpp			= 8;					/* 1pixelあたりのビット数を設定 */
	pgfpPattern->pcPattern		= (char*)renderBuffer;  /* パターンへのポインタを設定	*/
	pgfpPattern->nLeftMargin = 0;		/* 左マージン	*/
	pgfpPattern->nRightMargin = 0;		/* 右マージン	*/

	/* 成功 */
	return G_TRUE;
}

/*---------------------------------------------------------------------------
    GPIGetFontSizeInfo
---------------------------------------------------------------------------*/
/*
 *	<summary>:	指定文字のサイズ情報を取得
 *
 *	<parameter>:	(i) HGFONT hFont				: フォントハンドル
 *					(i/o) GFontPattern *pgfpPattern	: フォントパターン構造体
 *
 *						typedef struct _GFontPattern{
 *							char *pcChar;			(i) 文字データへのポインタ 
 *							char *pcNextChar;		(o) 次の文字データへのポインタ
 *							short nWidth;			(o) 幅 
 *							short nHeight;			(o) 高さ 
 *							short nBpp;				(o) １ピクセルあたりのドット数
 *							char *pcPattern;		(o) パターンへのポインタ (必要なし)
 *						}GFontPattern;
 *						
 *
 *	<return>:	FALSE	: 取得失敗
 *				TRUE	: 取得成功
 *
 * 	<description>	:	本関数は、指定文字のフォントサイズ情報を取得する関数である。
 */
GInt16	GPIGetFontSizeInfo( HGFONT hFont, GFontPattern *pgfsSizeInfo )
{
	short 	nWidth;						/* 文字幅								*/
	short 	nHeight;					/* 文字高さ								*/
//	unsigned short usCode;

#if 0
    DT_Handle hnd = NULL;       /* フォントハンドル */
    DT16_ushort *ucs = NULL;    /* 描画文字列ポインタ */
    DT32_int ret = 0;
    DT32_int ucslen = 0;
    DT32_int spacing = 0;
    DT_TextInfo txtinfo;
#endif
	/* フォントハンドルの取得 */
	GFontHandle *pFont = (GFontHandle *)hFont;
	
	/* 文字コードの取得 */
//	usCode = (*(pgfsSizeInfo->pcChar)) & 0xFF;

	/* 文字高さの取得*/
	nHeight = localfonts[pFont->nID].nHeight;

#if 0
	// S-JISの全角コードか？
	if(((0x81 <= usCode) && (usCode <= 0x9f)) || ((0xe0 <= usCode) && (usCode <= 0xfc))){
		/* 全角のため次の文字へのポインタをプラス2 */
		pgfsSizeInfo->pcNextChar = pgfsSizeInfo->pcChar + 2;
		/* 全角幅 */
		nWidth  = localfonts[pFont->nID].nWidth;
	}else{
		/* 半角のため次の文字へのポインタをプラス1 */
		pgfsSizeInfo->pcNextChar = pgfsSizeInfo->pcChar + 1;
		/* 半角幅 */
		nWidth  = localfonts[pFont->nID].nWidth / 2;
	}
#endif

    pgfsSizeInfo->pcNextChar = pgfsSizeInfo->pcChar + 1;
#if 0
    hnd = hDtFont;
    spacing = 1;
    ucslen = 1;
    ucs = (DT16_ushort *)pgfsSizeInfo->pcChar;

    DT_SetFontStyle(hnd,DT_FSTYLE_SIZEX,nHeight);
    DT_SetFontStyle(hnd,DT_FSTYLE_SIZEY,nHeight);

    /* フォントスタイルの設定 */
    DT_SetFontStyle(hnd,DT_FSTYLE_F_EDGE, DT_STYLE_NORMAL);
    DT_SetFontStyle(hnd,DT_FSTYLE_W_EDGE, 0);
    DT_SetFontStyle(hnd,DT_FSTYLE_SPACING, spacing);

    /* フォント情報の取得 */
    ret = DT_GetTextRect(hnd,ucs,ucslen,NULL,NULL,&txtinfo);
    nWidth = txtinfo.bmpwidth;
#endif
	pgfsSizeInfo->nWidth		= nWidth;				/* 文字幅を設定 				*/
	pgfsSizeInfo->nHeight		= nHeight;				/* 文字高さを設定 				*/
	pgfsSizeInfo->nBpp			= 1;					/* 1pixelあたりのビット数を設定 */
	pgfsSizeInfo->pcPattern		= NULL;					/* パターンへのポインタを設定	*/
	pgfsSizeInfo->nLeftMargin	= 0;					/* 左マージン					*/
	pgfsSizeInfo->nRightMargin	= 0;					/* 右マージン					*/

 	return G_TRUE;

}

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
}

/*
 *	<summary>		:	文字パターン格納用のワークエリアを設定する。
 *
 *	<parameter>		:	(i) GInt8 *pcWorkArea		: ワークエリアへのポインタ
 *						(i) GInt32 lBytes				: ワークエリアサイズ
 *					
 *	<return>		:	なし
 *
 *	<desctiption>	:	現在未使用。I/Fのみ定義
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
GInt16	GPIGetFontCount()
{
	/* フォント数を返す */
	return FONTNUM;
}

/*
 *	<summary>		:	nIndex番目のフォントの情報を取得する。
 *
 *	<parameter>		:	(i) GInt16 nIndex;			: フォント番号
 *						(o) GFont *pgfFont;			: フォント情報
 *
 *	<return>		:	G_FALSE	: 取得失敗
 *						G_TRUE	: 取得成功
 *
 *	<desctiption>	:	動作環境でサポートされているフォント情報を取得する。
 *						本関数は、GPIGetFontCountとセットで使用され、nIndexで
 *						指定される、nIndex番号で指定されたフォントの情報を帰す。
 */
GInt16	GPIGetFontInformation( GInt16 nIndex, GFont **pgfFont )
{
	/* フォント番号がフォント数の範囲内か */
	if( nIndex < 0 || nIndex >= FontSystemInfo.nTotalFonts){
    	/* エラーで返す */
		return G_FALSE;
	}
	/* 該当フォント情報を返す */
	*pgfFont = &FontSystemInfo.pGFontTable[nIndex];

	return G_TRUE;
}

/*
 *	<summary>		:	指定文字列の文字数をカウントする。
 *
 *	<parameter>		:	(i) HGDRAW hDraw;			: 描画ハンドル
 *						(i) GInt8 *pszString;		: 文字列
 *
 *	<return>		:	文字列長
 *
 *	<desctiption>	:	指定文字の文字列長をカウントする。
 *						2バイト文字は1文字とカウントする。
 */
GUInt32 GPIGetStringLength( HGDRAW hDraw, GTCHAR *pszString )
{
	GUInt32 ulCount;
	GUInt32 ulCntMLB;
	GTCHAR	gtCode;
	
	ulCount = 0;
	ulCntMLB = 0;
	while( ( gtCode = pszString[ulCount++] ) != '\0' )
	{
		// S-JISの全角コードか？
		if(((0x81 <= gtCode) && (gtCode <= 0x9f)) || ((0xe0 <= gtCode) && (gtCode <= 0xfc))){
			/* 全角の場合は2byteで1文字とする */
			ulCntMLB++;
			ulCount++;
	
		}
	}
	ulCount -= 1 + ulCntMLB;

	return ulCount;
}

/*
 *	<summary>		:	指定文字列中の指定文字の直前の文字を取得する。
 *
 *	<parameter>		:	(i) HGDRAW hDraw;			: 描画ハンドル
 *						(i) GInt8 *pszString;		: 文字列
 *						(i) GInt8 *pszNow;			: 指定文字
 *
 *	<return>		:	直前の文字へのポインタ
 *
 *	<desctiption>	:	指定文字列中の指定文字の直前の文字を取得する。
 *						現在のフォント情報に対応する文字コードに応じて
 *						直前の文字を戻り値として返す。
 */
GTCHAR* GPIGetPrevChar( HGDRAW hDraw, GTCHAR *pszString, GTCHAR *pszNow )
{
	GInt16 fLeadByte = G_FALSE;
	GTCHAR *pChar;
	GInt32 l,lLen;
#ifndef _UNICODE
	GUInt8 byChar;
	GUInt8 byChar2;
#endif

	lLen = GPIGetStringLength( NULL, pszString );
	
	pChar = NULL;
	for( l = 0; l < lLen; l++ ){
		if( &pszString[l] == pszNow ){
			return pChar;
		}
#ifdef _UNICODE
		pChar = &pszString[l];
#else
		byChar = (GUInt8)pszString[l];
		byChar2 = (GUInt8)pszString[l+1];
		if(fLeadByte == G_FALSE && 
			(
			(((0x80<=byChar) && (byChar<=0x9f)) || ((0xe0<=byChar) && (byChar<=0xfc))) &&
			(((0x40<=byChar2) && (byChar2<=0x7e)) || ((0x80<=byChar2) && (byChar2<=0xfc)))
			)
			){
			pChar = &pszString[l];
			fLeadByte = G_TRUE;
		}else{
			if( fLeadByte == G_TRUE ){	/* 2バイト文字 */
				fLeadByte = G_FALSE;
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
 *						(i) GInt8 *pszString;		: 文字列
 *						(i) GInt8 *pszNow;			: 指定文字
 *
 *	<return>		:	直前の文字へのポインタ
 *
 *	<desctiption>	:	指定文字列中の指定文字の直後の文字を取得する。
 *						現在のフォント情報に対応する文字コードに応じて
 *						直後の文字を戻り値として返す。
 */
GTCHAR* GPIGetNextChar( HGDRAW hDraw, GTCHAR *pszString, GTCHAR *pszNow )
{
	GInt16 fFind = G_FALSE;
	GInt16 fLeadByte = G_FALSE;
	GTCHAR *pChar;
	GInt32 l,lLen;
#ifndef _UNICODE
	GUInt8 byChar;
	GUInt8 byChar2;
#endif

	lLen = GPIGetStringLength( NULL, pszString );
	
	pChar = NULL;
	for( l = 0; l < lLen; l++ ){
#ifdef _UNICODE
		pChar = &pszString[l];
		if( fFind ){
			return &pszString[l];
		}
#else
		byChar = (GUInt8)pszString[l];
		byChar2 = (GUInt8)pszString[l+1];
		if(fLeadByte == G_FALSE && 
			(
			(((0x80<=byChar) && (byChar<=0x9f)) || ((0xe0<=byChar) && (byChar<=0xfc))) &&
			(((0x40<=byChar2) && (byChar2<=0x7e)) || ((0x80<=byChar2) && (byChar2<=0xfc)))
			)
			){
			pChar = &pszString[l];
			if( fFind ){
				return &pszString[l];
			}
			fLeadByte = G_TRUE;
		}else{
			if( fLeadByte == G_TRUE ){	/* 2バイト文字 */
				fLeadByte = G_FALSE;
			}else{						/* 1バイト文字 */
				if( fFind ){
					return &pszString[l];
				}
			}
		}
#endif
		if( &pszString[l] == pszNow ){
			fFind = G_TRUE;
		}
	}
	return &pszString[l];
}

//HFONT GetFontHandle()
//{
//	return FontSystemInfo.hFont;
//}


/*
 *	<summary>		:	指定フォントにおける一般的な文字高さを取得する。
 *
 *	<parameter>		:	(i)HGFONT hFont;		:フォントハンドル
 *
 *	<return>		：	一般的な文字の高さ
 *
 *	<desctiption>	:	指定フォントにおける一般的な文字高さを取得する。
 *						高さの取得に成功した場合、フォントの文字高さを返す。
 *						高さの取得に失敗した場合、0を返す。
 *
 */
GInt16 GPIGetStandardCharHeight( HGFONT hFont )
{
	GFontPattern sizeInfo;
	GTCHAR cChar[STANDARD_STRING_LENGTH] = {0};
	
	cChar[0] = STANDARD_CHARACTER;
	sizeInfo.pcChar = cChar;
	
	if( GPIGetFontSizeInfo( hFont, &sizeInfo ) ){
		return sizeInfo.nHeight;
	}
	return 0;
}

/*
 *	<summary>		:	指定フォントの文字幅を取得する。
 *
 *	<parameter>		:	(i)HGFONT hFont;		:フォントハンドル
 *
 *	<return>		：	一般的な文字の幅
 *
 *	<desctiption>	:	指定フォントにおける一般的な文字幅を取得する。
 *						幅の取得に成功した場合、フォントの文字幅を返す。
 *						幅の取得に失敗した場合、0を返す。
 *
 */
GInt16 GPIGetStandardCharWidth( HGFONT hFont )
{
	GFontPattern sizeInfo;
	GTCHAR cChar[STANDARD_STRING_LENGTH] = {0};
	
	cChar[0] = STANDARD_CHARACTER;
	sizeInfo.pcChar = cChar;
	
	if( GPIGetFontSizeInfo( hFont, &sizeInfo ) ){
		return (GInt16)(sizeInfo.nWidth - sizeInfo.nLeftMargin - sizeInfo.nRightMargin);
	}
	return 0;
}


/*
 *	<summary>		:	文字列を結合する
 *
 *	<parameter>		:	(i/o) char *pString1;	: 文字列1
 *						(i)   char *pString2;	: 文字列2
 *
 *	<return>		:	結合後の文字列へのポインタ
 *
 *	<desctiption>	:	二つの文字列を結合する。
 *						文字列の終端は必ず'\0'でなければならない。
 *						文字列1で指定するバッファは十分な大きさを持っていなければならない。
 */
GTCHAR*	GPIstrcat( GTCHAR *pString1, const GTCHAR *pString2 )
{
	GTCHAR *	pRetValue = pString1;

	// 引数チェック
	if(pString1 == NULL || pString2 == NULL) {
		return NULL;
	}

	// 追加先のターミネート文字を検索
	for(; *pString1 != '\0'; pString1++);

	// 追加先に追加元をコピー
	while(*pString2 != '\0') {
		*pString1++ = *pString2++;
	};
	*pString1 = '\0';	// 終端コードを付加

	return pRetValue;
}

/*
 *	<summary>		:	文字列を結合する
 *
 *	<parameter>		:	(i/o) char *pString1;	: 文字列1
 *						(i)   char *pString2;	: 文字列2
 *						(i)   size_t nCount;	: 文字列の長さ
 *
 *	<return>		:	結合後の文字列へのポインタ
 *
 *	<desctiption>	:	二つの文字列を結合する。
 *						文字列の終端は必ず'\0'でなければならない。
 *						文字列1で指定するバッファは十分な大きさを持っていなければならない。
 */
GTCHAR*	GPIstrncat( GTCHAR *pString1, const GTCHAR *pString2, size_t nCount )
{
	GTCHAR *	pRetValue = pString1;

	// 引数チェック
	if(pString1 == NULL || pString2 == NULL) {
		return NULL;
	}

	// 追加先のターミネート文字を検索
	for(; *pString1 != '\0'; pString1++);

	// 追加先に追加元をコピー
	while(*pString2 != '\0') {
		if(nCount == 0) {
			break;
		}
		*pString1++ = *pString2++;
		nCount--;
	}
	*pString1 = '\0';	// 終端にヌル文字を追加

	return pRetValue;
}

/*
 *	<summary>		:	文字列を比較する
 *
 *	<parameter>		:	(i/o) char *pString1;	: 文字列1
 *						(i)   char *pString2;	: 文字列2
 *
 *	<return>		:	比較の結果を整数値として返す。
 *							負:pString1の部分文字列はpString2の部分文字列より小さい
 *							0 :pString1の部分文字列はpString2の部分文字列と等しい
 *							正:pString1の部分文字列はpString2の部分文字列より大きい
 *
 *	<desctiption>	:	pString1とpString2比較してその結果を返す。
 *
 */
int		GPIstrcmp( const GTCHAR *pString1, const GTCHAR *pString2 )
{
	int		nRetValue = 0;
	int		nNumChar = 0;

	// 引数チェック
	if(pString1 == NULL) {
		return -1;
	}
	else if(pString2 == NULL) {
		return 1;
	}

	do {
		nNumChar++;
		if(*pString1 != *pString2) {
			if(*pString1 < *pString2)	nRetValue = -nNumChar;
			else						nRetValue = +nNumChar;
			break;
		}
	} while((*pString1++ != '\0') && (*pString2++ != '\0'));

	return nRetValue;
}


/*
 *	<summary>		:	半角英数大文字を半角英数小文字に変換する
 *
 *	<parameter>		:	(i)   HGDRAW hDraw;		: 描画ハンドル
 *						(i)   GTCHAR gtChar;	: 文字
 *
 *	<return>		:
 *						変換後の文字コードが返る
 *
 *	<desctiption>	:	pString1とpString2比較してその結果を返す。
 *						但し、本関数は比較の際にstring1およびstring2内の大文字小文字を区別しない。
 *
 */
GTCHAR	gttolower(GTCHAR gtChar)
{
	if( gtChar >= 'A' && gtChar <= 'Z' ){
		gtChar = gtChar - 'A' + 'a';
	}

	return gtChar;
}

/*
 *	<summary>		:	文字列を比較する
 *
 *	<parameter>		:	(i/o) char *pString1;	: 文字列1
 *						(i)   char *pString2;	: 文字列2
 *
 *	<return>		:	比較の結果を整数値として返す。
 *							負:pString1の部分文字列はpString2の部分文字列より小さい
 *							0 :pString1の部分文字列はpString2の部分文字列と等しい
 *							正:pString1の部分文字列はpString2の部分文字列より大きい
 *
 *	<desctiption>	:	pString1とpString2比較してその結果を返す。
 *						但し、本関数は比較の際にstring1およびstring2内の大文字小文字を区別しない。
 *
 */
int		GPIstricmp( const GTCHAR *pString1, const GTCHAR *pString2 )
{
	int		nRetValue = 0;
	int		nNumChar = 0;
	GTCHAR	gtChar1;
	GTCHAR	gtChar2;

	// 引数チェック
	if(pString1 == NULL) {
		return -1;
	}
	else if(pString2 == NULL) {
		return 1;
	}

	do {
		nNumChar++;
		gtChar1 = gttolower(*pString1);
		gtChar2 = gttolower(*pString2);
		if(gtChar1 != gtChar2) {
			if(gtChar1 < gtChar2)	nRetValue = -nNumChar;
			else					nRetValue = +nNumChar;
			break;
		}
	} while((*pString1++ != '\0') && (*pString2++ != '\0'));

	return nRetValue;
}

/*
 *	<summary>		:	文字列をコピーする
 *
 *	<parameter>		:	(o)   char *pString1;	: 文字列1
 *						(i)   char *pString2;	: 文字列2
 *
 *	<return>		:	コピー後の文字列へのポインタ
 *
 *	<desctiption>	:	pString1にpString2の文字列をコピーする。
 *						文字列の終端は必ず'\0'でなければならない。
 *						文字列1で指定するバッファは十分な大きさを持っていなければならない。
 */
GTCHAR*	GPIstrcpy( GTCHAR *pString1, const GTCHAR *pString2 )
{
	GTCHAR *	pRetValue = pString1;

	// 引数チェック
	if(pString1 == NULL || pString2 == NULL) {
		return NULL;
	}

	// 追加先に追加元をコピー
	while(*pString2 != '\0') {
		*pString1++ = *pString2++;
	}
	*pString1 = '\0';	// 終端にヌル文字を追加

	return pRetValue;
}

/*
 *	<summary>		:	文字列をコピーする
 *
 *	<parameter>		:	(o)   char *pString1;	: 文字列1
 *						(i)   char *pString2;	: 文字列2
 *						(i)   size_t nCount;	: 文字列の長さ
 *
 *	<return>		:	コピー後の文字列へのポインタ
 *
 *	<desctiption>	:	pString1にpString2の文字列をコピーする。
 *						文字列の終端は必ず'\0'でなければならない。
 *						文字列1で指定するバッファは十分な大きさを持っていなければならない。
 */
GTCHAR*	GPIstrncpy( GTCHAR *pString1, const GTCHAR *pString2, size_t nCount )
{
	GTCHAR *	pRetValue = pString1;

	// 引数チェック
	if(pString1 == NULL || pString2 == NULL) {
		return NULL;
	}

	// 追加先に追加元をコピー
	while(*pString2 != '\0') {
		if(nCount == 0) {
			break;
		}
		*pString1++ = *pString2++;
		nCount--;
	}
	*pString1 = '\0';	// 終端にヌル文字を追加

	return pRetValue;
}

/*
 *	<summary>		:	文字列を比較する
 *
 *	<parameter>		:	(i/o) char *pString1;	: 文字列1
 *						(i)   char *pString2;	: 文字列2
 *						(i)   size_t nCount;	: 文字列の長さ
 *
 *	<return>		:	比較の結果を整数値として返す。
 *							負:pString1の部分文字列はpString2の部分文字列より小さい
 *							0 :pString1の部分文字列はpString2の部分文字列と等しい
 *							正:pString1の部分文字列はpString2の部分文字列より大きい
 *
 *	<desctiption>	:	pString1とpString2をnCount分比較してその結果を返す。
 *
 */
int		GPIstrncmp( const GTCHAR *pString1, const GTCHAR *pString2, size_t nCount )
{
	int		nRetValue = 0;
	int		nNumChar = 0;

	// 引数チェック
	if(pString1 == NULL) {
		return -1;
	}
	else if(pString2 == NULL) {
		return 1;
	}

	do {
		nNumChar++;
		if(*pString1 != *pString2) {
			if(*pString1 < *pString2)	nRetValue = -nNumChar;
			else						nRetValue = +nNumChar;
			break;
		}

		if(--nCount <= 0) {
			break;
		}
	} while((*pString1++ != '\0') && (*pString2++ != '\0'));

	return nRetValue;
}

/*
 *	<summary>		:	文字列を比較する
 *
 *	<parameter>		:	(i/o) char *pString1;	: 文字列1
 *						(i)   char *pString2;	: 文字列2
 *						(i)   size_t nCount;	: 文字列の長さ
 *
 *	<return>		:	比較の結果を整数値として返す。
 *							負:pString1の部分文字列はpString2の部分文字列より小さい
 *							0 :pString1の部分文字列はpString2の部分文字列と等しい
 *							正:pString1の部分文字列はpString2の部分文字列より大きい
 *
 *	<desctiption>	:	pString1とpString2をnCount分比較してその結果を返す。
 *						但し、本関数は比較の際にstring1およびstring2内の大文字小文字を区別しない。
 *
 */
int		GPIstrnicmp( const GTCHAR *pString1, const GTCHAR *pString2, size_t nCount )
{
	int		nRetValue = 0;
	int		nNumChar = 0;
	GTCHAR	gtChar1;
	GTCHAR	gtChar2;

	// 引数チェック
	if(pString1 == NULL) {
		return -1;
	}
	else if(pString2 == NULL) {
		return 1;
	}
	
	do {
		nNumChar++;
		gtChar1 = gttolower(*pString1);
		gtChar2 = gttolower(*pString2);
		if(gtChar1 != gtChar2) {
			if(gtChar1 < gtChar2)	nRetValue = -nNumChar;
			else					nRetValue = +nNumChar;
			break;
		}

		if(--nCount <= 0) {
			break;
		}
	} while((*pString1++ != '\0') && (*pString2++ != '\0'));

	return nRetValue;
}

/*
 *	<summary>		:	書式付きデータを文字列に書き込む
 *
 *	<parameter>		:	(o)   GTCHAR *pBuffer;		 :	書式化された文字列の出力先
 *						(i)   const GTCHAR *pFormat; :	書式制御文字列
 *						(i)   argument;				 :	オプション引数
 *
 *	<return>		:	pBufferのポインタを返す。
 *
 *	<desctiption>	:	本開発では実装しない
 *
 */
int		GPIsprintf( GTCHAR *pBuffer, const GTCHAR *pFormat, ... )
{
	return 0;
}

/*
 *	<summary>		:	書式化したデータを文字列から読み出す
 *
 *	<parameter>		:	(i)   GTCHAR *pBuffer;		 :	書式化された文字列のデータ
 *						(i)   const GTCHAR *pFormat; :	書式制御文字列
 *						(0)   argument;				 :	オプション引数
 *
 *	<return>		:	pBufferのポインタを返す。
 *
 *	<desctiption>	:	本開発では実装しない
 *
 */
int		GPIsscanf( const GTCHAR *pBuffer, const GTCHAR *pFormat, ... )
{
	return 0;
}

/*---------------------------------------------------------------------------
    Sjis2Seq
---------------------------------------------------------------------------*/
/*
 *	<summary>		:	指定文字コードのインデックス取得(内部関数)
 *
 *	<parameter>		:	(i) WORD wCode;			: SJIS文字コード
 *
 *	<return>		:	入力したSJIS文字コードの先頭からのインデックス数
 *
 *	<desctiption>	:	指定したSJIS文字コードがフォントデータの先頭から
 * 						何番目に格納されているかを返す。
 */
short Sjis2Seq(unsigned short wCode)
{
    unsigned char byHigh, byLow;
    unsigned short wIndex=0xFFFF;

    byHigh = (wCode & 0xff00) >> 8;
    byLow  = (wCode & 0x00ff);

    if ( (byHigh>=0x81) && (byHigh<=0x9F) )
        byHigh = byHigh-0x81;
    else if ( (byHigh>=0xE0) && (byHigh<=0xFC) )
        byHigh = byHigh-0xE0+31;
    else
        return wIndex;

    if ( (byLow>=0x40) && (byLow<=0x7E) )
        wIndex=byHigh*188+(byLow-0x40) ;
    else if ( (byLow>=0x80) && (byLow<=0xFC) )
        wIndex=byHigh*188+(byLow-0x80+63);

    return wIndex;
}

#ifdef __cplusplus
};
#endif				//	__cplusplus
