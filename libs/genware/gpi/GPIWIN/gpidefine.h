/*
 * $(s)
 * ファイル名
 *			gpidefine.h
 *
 * 機能
 *			GPI関連の共通宣言/定義用ヘッダファイル
 *
 * 主関数
 *
 * 著作権
 *			Copyright(c) 2004-2005 International Laboratory Corp. 
 *
 * 履歴
 *          version   ( 作成/修正日 作成/修正者 )
 *          ---------------------------------------
 * @(h)     ver 1.60  ( '05.06.05   原          )
 *				- 各ソースファイルからGPI共通だと思われる宣言/定義をgpidefine.hに分割
 * 		    ver 1.60  ( '06.05.10   仲野        )
 *				- GET_FB_TO_COLORマクロでRGB888だと正常にデータ取得できない不具合を修正
 */
#ifndef	_GPIDEFINE_H
#define	_GPIDEFINE_H

//-------------------------------------
// タイトル文字(ウィンドウズ用)
#define MAINFRAME	TEXT("G3MainFrame")
#define NAME		TEXT("GENWARE3")
#define TITLE		TEXT("GENWARE3")

#ifdef _UNICODE
#define MAX_TITLE_LENGTH  64
#else
#define MAX_TITLE_LENGTH 128
#endif

#define MAX_SCREEN_NUM		1

//-------------------------------------
// CONFIG.INI 初期値
#define SECTION_SCREEN		_TEXT("SCREEN")
#define SECTION_WINDOW		_TEXT("WINDOW")
#define SECTION_COLOR		_TEXT("COLOR")
#define	SECTION_ENDIAN		_TEXT("ENDIAN")

#define KEY_WIDTH			_TEXT("WIDTH")
#define KEY_HEIGHT			_TEXT("HEIGHT")
#define KEY_SCALE			_TEXT("SCALE")

#define KEY_TITLEBAR		_TEXT("TITLEBAR")
#define KEY_TITLE			_TEXT("TITLE")

#define KEY_RGBCOLOR		_TEXT("RGBCOLOR")
#define KEY_PALETTEUSE		_TEXT("PALETTEUSE")

#define	KEY_BIGENDIAN		_TEXT("BIGENDIAN")

#define DEFAULT_WIDTH		800
#define DEFAULT_HEIGHT		600
#define DEFAULT_BPP			 16
#define DEFAULT_SCALE		100
#define DEFAULT_TITLEBAR	1
#define DEFAULT_TITLE		_TEXT("GENWARE3")
#define DEFAULT_RGBCOLOR	_TEXT("RGB555")
#define DEFAULT_PALETTEUSE	0
#define	DEFAULT_BIGENDIAN	0

//-------------------------------------
// GPIMenu.INI 初期値
#define SECTION_CAPTURE     _TEXT("CAPTURE")
#define SECTION_VPANEL      _TEXT("VPANEL")
#define SECTION_ZOOM        _TEXT("ZOOM")

#define KEY_FILEPREFIX      _TEXT("FILEPREFIX")
#define KEY_FILENUMBER      _TEXT("FILENUMBER")
#define KEY_SAVEFOLDER      _TEXT("SAVEFOLDER")
#define KEY_PROJECT_FILE    _TEXT("PROJECT_FILE")
#define KEY_ZOOM			_TEXT("ZOOM")
#define KEY_CHANGE_VALUE    _TEXT("CHANGE_VALUE")
#define KEY_SPECIFY_ZOOM    _TEXT("SPECIFY_ZOOM")

#define DEFAULT_CAPTURE     _TEXT("CAPTURE")
#define DEFAULT_FILENUMBER   0
#define DEFAULT_ZOOM         100
#define DEFAULT_CHANGE_VALUE 5

//-------------------------------------
#define VPANELSTARTUP       _TEXT("VPANELSTARTUP")


//-------------------------------------
// スケールの最大/最小値
#define SCALE_MIN			25
#define SCALE_MAX			800

//-------------------------------------
// 対応最大画素数
#define	MAX_RES_WIDTH		2560

//-------------------------------------
// 回転最大角度
#define MAX_ROTATE_ANGLE	5760

//-------------------------------------
// α値がとり得る値の範囲
#define	ALPHA_RANGE_LOW		  0			// 透過
#define	ALPHA_RANGE_HIGH	100			// 非透過
#define CHAR_ALPHA_RANGE_HIGH 3

//-------------------------------------
// VRAMユーザ情報
typedef struct _GPIUserData {
	GColor			color;				// 描画色
	unsigned char*	pBuf;				// 次回描画位置
	short			nDrawingMode;		// 描画モード
	short			nActiveLayer;		// レイヤ状態(0:未使用, 0以外:使用)
	GLayer			glLayerParam;		// レイヤー情報
	GColor			gcTransparentColor;	// 透過色
} GPIUserData;

//-------------------------------------
// 簡単なマクロ
#define MIN(x,y) (((x) < (y))? (x): (y))
#define MAX(x,y) (((x) > (y))? (x): (y))
#define	SWAP(x, y) {\
	int		z;\
	z = x;\
	x = y;\
	y = z;\
}\


/*
 *	<summary>	:	フレームバッファ上のポインタを算出する
 *
 *	<parameter>	:	pBuff	:フレームバッファの先頭アドレス
 *					nX, nY	:フレームバッファ上の座標位置
 *					nBPP	:１ピクセルのバイト数
 *					nBPL	:１ラスタのバイト数
 *
 *	<return>	:	
 *
 *	<description>
 *				:	nX, nYで指定された座標のポインタが算出される
 *
 */
#define	GET_FB_POINTER(pBuff, nX, nY, nBPP, nBPL)\
	((unsigned char *)(pBuff)) + ((nY) * (nBPL)) + ((nX) * (nBPP))

/*
 *	<summary>	:	フレームバッファから色を取得する
 *
 *	<parameter>	:	pcBuff			:フレームバッファ上のポインタ
 *					nBitsPerPixel	:１ピクセルのビット数
 *
 *	<return>	:	gcColor			:取得色の格納場所
 *
 *	<description>
 *				:
 *
 */
#define	GET_FB_TO_COLOR(pcBuff, nBitsPerPixel, gcColor)\
	/* フレームバッファから背景色を取得 */\
	switch(nBitsPerPixel) {\
		case  8:	/*  8BPP */\
			(gcColor) = (GColor)*((unsigned char *)(pcBuff));\
			break;\
		case 16:	/* 16BPP */\
			(gcColor) = (GColor)*((unsigned short *)(pcBuff));\
			break;\
		case 24:	/* 24BPP */\
			((unsigned char *)&(gcColor))[0] = ((unsigned char *)(pcBuff))[0];	/*R*/\
			((unsigned char *)&(gcColor))[1] = ((unsigned char *)(pcBuff))[1];	/*G*/\
			((unsigned char *)&(gcColor))[2] = ((unsigned char *)(pcBuff))[2];	/*B*/\
			((unsigned char *)&(gcColor))[3] = 0;\
			break;\
		default:	/* それ以外 */\
			/* no operate. */\
			break;\
	}\

/*
 *	<summary>	:	フレームバッファに色を設定する
 *
 *	<parameter>	:	pcBuff			:フレームバッファ上のポインタ
 *					nBitsPerPixel	:１ピクセルのビット数
 *					gcColor			:カラー
 *
 *	<return>	:	なし
 *
 *	<description>
 *				:
 *
 */
#define	SET_COLOR_TO_FB(pcBuff, nBitsPerPixel, gcColor)\
	/* フレームバッファに描画色を反映 */\
	switch(nBitsPerPixel) {\
		case  8:	/*  8BPP */\
			*((unsigned char *)(pcBuff)) = (unsigned char)(gcColor);\
			break;\
		case 16:	/* 16BPP */\
			*((unsigned short *)(pcBuff)) = (unsigned short)(gcColor);\
			break;\
		case 24:	/* 24BPP */\
			((unsigned char *)(pcBuff))[2] = ((unsigned char *)&(gcColor))[2];	/*R*/\
			((unsigned char *)(pcBuff))[1] = ((unsigned char *)&(gcColor))[1];	/*G*/\
			((unsigned char *)(pcBuff))[0] = ((unsigned char *)&(gcColor))[0];	/*B*/\
			break;\
		default:	/* それ以外 */\
			/* no operate. */\
			break;\
	}\

/*
 *	<summary>	:	フレームバッファの内容と色をAND演算する
 *
 *	<parameter>	:	pcBuff			:フレームバッファ上のポインタ
 *					nBitsPerPixel	:１ピクセルのビット数
 *					gcColor			:カラー
 *
 *	<return>	:	なし
 *
 *	<description>
 *				:
 *
 */
#define	COMP_FB_AND_COLOR(pcBuff, nBitsPerPixel, gcColor)\
	/* フレームバッファに描画色を反映 */\
	switch(nBitsPerPixel) {\
		case  8:	/*  8BPP */\
			*((unsigned char *)(pcBuff)) &= (unsigned char)(gcColor);\
			break;\
		case 16:	/* 16BPP */\
			*((unsigned short *)(pcBuff)) &= (unsigned short)(gcColor);\
			break;\
		case 24:	/* 24BPP */\
			((unsigned char *)(pcBuff))[2] &= ((unsigned char *)&(gcColor))[2];	/*R*/\
			((unsigned char *)(pcBuff))[1] &= ((unsigned char *)&(gcColor))[1];	/*G*/\
			((unsigned char *)(pcBuff))[0] &= ((unsigned char *)&(gcColor))[0];	/*B*/\
			break;\
		default:	/* それ以外 */\
			/* no operate. */\
			break;\
	}\

/*
 *	<summary>	:	フレームバッファの内容とOR色をAND演算する
 *
 *	<parameter>	:	pcBuff			:フレームバッファ上のポインタ
 *					nBitsPerPixel	:１ピクセルのビット数
 *					gcColor			:カラー
 *
 *	<return>	:	なし
 *
 *	<description>
 *				:
 *
 */
#define	COMP_FB_OR_COLOR(pcBuff, nBitsPerPixel, gcColor)\
	/* フレームバッファに描画色を反映 */\
	switch(nBitsPerPixel) {\
		case  8:	/*  8BPP */\
			*((unsigned char *)(pcBuff)) |= (unsigned char)(gcColor);\
			break;\
		case 16:	/* 16BPP */\
			*((unsigned short *)(pcBuff)) |= (unsigned short)(gcColor);\
			break;\
		case 24:	/* 24BPP */\
			((unsigned char *)(pcBuff))[2] |= ((unsigned char *)&(gcColor))[2];	/*R*/\
			((unsigned char *)(pcBuff))[1] |= ((unsigned char *)&(gcColor))[1];	/*G*/\
			((unsigned char *)(pcBuff))[0] |= ((unsigned char *)&(gcColor))[0];	/*B*/\
			break;\
		default:	/* それ以外 */\
			/* no operate. */\
			break;\
	}\

/*
 *	<summary>	:	フレームバッファの内容とXOR色をAND演算する
 *
 *	<parameter>	:	pcBuff			:フレームバッファ上のポインタ
 *					nBitsPerPixel	:１ピクセルのビット数
 *					gcColor			:カラー
 *
 *	<return>	:	なし
 *
 *	<description>
 *				:
 *
 */
#define	COMP_FB_XOR_COLOR(pcBuff, nBitsPerPixel, gcColor)\
	/* フレームバッファに描画色を反映 */\
	switch(nBitsPerPixel) {\
		case  8:	/*  8BPP */\
			*((unsigned char *)(pcBuff)) ^= (unsigned char)(gcColor);\
			break;\
		case 16:	/* 16BPP */\
			*((unsigned short *)(pcBuff)) ^= (unsigned short)(gcColor);\
			break;\
		case 24:	/* 24BPP */\
			((unsigned char *)(pcBuff))[2] ^= ((unsigned char *)&(gcColor))[2];	/*R*/\
			((unsigned char *)(pcBuff))[1] ^= ((unsigned char *)&(gcColor))[1];	/*G*/\
			((unsigned char *)(pcBuff))[0] ^= ((unsigned char *)&(gcColor))[0];	/*B*/\
			break;\
		default:	/* それ以外 */\
			/* no operate. */\
			break;\
	}\


/*
	外部変数
 */
extern GPICaretInfo	tGPICaretInfo[];

//-----------------------------------------------
// プロトタイプ宣言(gpiwin.c)
int		GPILocalGetPaletteInfo(GVram *pgVram, GColor **pgcPalette);
void	GPIMakeColorParam(GColor gcMask, char *pShift, GColor *pMLB, GColor *pFill);
GColor	GPISetColorValue(GColor gcColor, GColor gcMask, char cShift);
GColor	GPIGetColorValue(GColor gcColor, GColor gcMask, char cShift, GColor gcMLB, GColor gcFill) ;
void GPIYUV2RGB(GColor *pgcColor);
void GPIRGB2YUV(GColor *pgcColor);
void YUV2RGB_ConvArea( short nX, short nY, short nWidth, short nHeight );


#endif//_GPIDEFINE_H

