#ifndef _GENIFA_H_
#define _GENIFA_H_

#ifdef __cplusplus
extern "C" {
#endif
#include "gutility.h"
#include "gtchar.h"
#include "genvironment.h"

#define PI	3.14159265

/*****************************************************************************
 * Color variable.
 *****************************************************************************/
#define GColor		unsigned long	

/* for 24bpp */
#define RGB888(r,g,b) ((GColor)( ((r<<16) & 0x00FF0000) | ((g<<8) & 0x0000FF00) | ((b) & 0x000000FF) ) )
#define RBG888(r,g,b) ((GColor)( ((r<<16) & 0x00FF0000) | ((b<<8) & 0x0000FF00) | ((g) & 0x000000FF) ) )
#define GBR888(r,g,b) ((GColor)( ((g<<16) & 0x00FF0000) | ((b<<8) & 0x0000FF00) | ((r) & 0x000000FF) ) )
#define GRB888(r,g,b) ((GColor)( ((g<<16) & 0x00FF0000) | ((r<<8) & 0x0000FF00) | ((b) & 0x000000FF) ) )
#define BRG888(r,g,b) ((GColor)( ((b<<16) & 0x00FF0000) | ((r<<8) & 0x0000FF00) | ((g) & 0x000000FF) ) )
#define BGR888(r,g,b) ((GColor)( ((b<<16) & 0x00FF0000) | ((g<<8) & 0x0000FF00) | ((r) & 0x000000FF) ) )

/* for 16bpp */
#define RGB655(r,g,b) ((GColor)( ((r>>2)<<10&0x0000FC00) | ((g>>3)<<5&0x000002E0) | ((b>>3)&0x0000001F) ))
#define RBG655(r,g,b) ((GColor)( ((r>>2)<<10&0x0000FC00) | ((b>>3)<<5&0x000002E0) | ((g>>3)&0x0000001F) ))
#define GBR655(r,g,b) ((GColor)( ((g>>2)<<10&0x0000FC00) | ((b>>3)<<5&0x000002E0) | ((r>>3)&0x0000001F) ))
#define GRB655(r,g,b) ((GColor)( ((g>>2)<<10&0x0000FC00) | ((r>>3)<<5&0x000002E0) | ((b>>3)&0x0000001F) ))
#define BRG655(r,g,b) ((GColor)( ((b>>2)<<10&0x0000FC00) | ((r>>3)<<5&0x000002E0) | ((g>>3)&0x0000001F) ))
#define BGR655(r,g,b) ((GColor)( ((b>>2)<<10&0x0000FC00) | ((g>>3)<<5&0x000002E0) | ((r>>3)&0x0000001F) ))

#define RGB565(r,g,b) ((GColor)( ((r>>3)<<11&0x0000F800) | ((g>>2)<<5&0x000007E0) | ((b>>3)&0x0000001F) ))
#define RBG565(r,g,b) ((GColor)( ((r>>3)<<11&0x0000F800) | ((b>>2)<<5&0x000007E0) | ((g>>3)&0x0000001F) ))
#define GBR565(r,g,b) ((GColor)( ((g>>3)<<11&0x0000F800) | ((b>>2)<<5&0x000007E0) | ((r>>3)&0x0000001F) ))
#define GRB565(r,g,b) ((GColor)( ((g>>3)<<11&0x0000F800) | ((r>>2)<<5&0x000007E0) | ((b>>3)&0x0000001F) ))
#define BRG565(r,g,b) ((GColor)( ((b>>3)<<11&0x0000F800) | ((r>>2)<<5&0x000007E0) | ((g>>3)&0x0000001F) ))
#define BGR565(r,g,b) ((GColor)( ((b>>3)<<11&0x0000F800) | ((g>>2)<<5&0x000007E0) | ((r>>3)&0x0000001F) ))

#define RGB556(r,g,b) ((GColor)( ((r>>3)<<11&0x0000F800) | ((g>>2)<<6&0x000007C0) | ((b>>3)&0x0000003F) ))
#define RBG556(r,g,b) ((GColor)( ((r>>3)<<11&0x0000F800) | ((b>>2)<<6&0x000007C0) | ((g>>3)&0x0000003F) ))
#define GBR556(r,g,b) ((GColor)( ((g>>3)<<11&0x0000F800) | ((b>>2)<<6&0x000007C0) | ((r>>3)&0x0000003F) ))
#define GRB556(r,g,b) ((GColor)( ((g>>3)<<11&0x0000F800) | ((r>>2)<<6&0x000007C0) | ((b>>3)&0x0000003F) ))
#define BRG556(r,g,b) ((GColor)( ((b>>3)<<11&0x0000F800) | ((r>>2)<<6&0x000007C0) | ((g>>3)&0x0000003F) ))
#define BGR556(r,g,b) ((GColor)( ((b>>3)<<11&0x0000F800) | ((g>>2)<<6&0x000007C0) | ((r>>3)&0x0000003F) ))

/* for 15bpp */
#define RGB555(r,g,b) ((GColor)( ((r>>3)<<10&0x00007C00) | ((g>>3)<<5&0x000003E0) | ((b>>3)&0x0000001F) ))
#define RBG555(r,g,b) ((GColor)( ((r>>3)<<10&0x00007C00) | ((b>>3)<<5&0x000003E0) | ((g>>3)&0x0000001F) ))
#define GBR555(r,g,b) ((GColor)( ((g>>3)<<10&0x00007C00) | ((b>>3)<<5&0x000003E0) | ((r>>3)&0x0000001F) ))
#define GRB555(r,g,b) ((GColor)( ((g>>3)<<10&0x00007C00) | ((r>>3)<<5&0x000003E0) | ((b>>3)&0x0000001F) ))
#define BRG555(r,g,b) ((GColor)( ((b>>3)<<10&0x00007C00) | ((r>>3)<<5&0x000003E0) | ((g>>3)&0x0000001F) ))
#define BGR555(r,g,b) ((GColor)( ((b>>3)<<10&0x00007C00) | ((g>>3)<<5&0x000003E0) | ((r>>3)&0x0000001F) ))

/* for 3bpp */
#define RGB111(r,g,b) ((GColor)( ((r>>7)<<2&0x00000004) | ((g>>7)<<1&0x00000002) | ((b>>7)&0x00000001) ))
#define RBR111(r,g,b) ((GColor)( ((r>>7)<<2&0x00000004) | ((b>>7)<<1&0x00000002) | ((g>>7)&0x00000001) ))
#define GBR111(r,g,b) ((GColor)( ((g>>7)<<2&0x00000004) | ((b>>7)<<1&0x00000002) | ((r>>7)&0x00000001) ))
#define GRB111(r,g,b) ((GColor)( ((g>>7)<<2&0x00000004) | ((r>>7)<<1&0x00000002) | ((b>>7)&0x00000001) ))
#define BRG111(r,g,b) ((GColor)( ((b>>7)<<2&0x00000004) | ((r>>7)<<1&0x00000002) | ((g>>7)&0x00000001) ))
#define BGR111(r,g,b) ((GColor)( ((b>>7)<<2&0x00000004) | ((g>>7)<<1&0x00000002) | ((r>>7)&0x00000001) ))

#define GetRValueRGB888(clr) (GColor)( (clr>>16)&0x000000FF )
#define GetGValueRGB888(clr) (GColor)( (clr>>8)&0x000000FF )
#define GetBValueRGB888(clr) (GColor)( (clr>>0)&0x000000FF )

/* YUV for 24bpp */
#define YUV888(y,u,v) ((GColor)( (((y)<<16) & 0x00FF0000) | (((u)<<8) & 0x0000FF00) | ((v) & 0x000000FF) ) )

#define	RGB16	RGB888
#define YUV32	YUV888

/*****************************************************************************
 * Draw environment structures and defines.
 *****************************************************************************/
/* Function Table */
#define DRAW_FUNCTION_TABLE_GPI		0

/* Screen type. */
#define MEMORY_SCREEN_WINDOW	-2
#define MEMORY_SCREEN			-1
#define DEFAULT_SCREEN			0

/* Number of precreate panel.	*/
#define	GS_NUM_PRECREATEPANEL	10

/* General Drawing. (colors and patterns.) */
#define NO_DRAW_COLOR				0xFFFFFFFF
#define REPLACE_AFTER_NO_DRAW				-100

/* Fill pattern types */
#define NO_DRAW				-1
#define FILL_BACK_COLOR		-2
#define FILL_FORE_COLOR		-3

/* Draw condition */
#define DRAW_CONDITION_VIRTUAL_MODE			0x0001

/* Line join types */
#define GLINEJOIN_TYPE_NONE		0
#define GLINEJOIN_TYPE_BEVEL	1
#define GLINEJOIN_TYPE_ROUND	2

/* txmode types */
#define GTEXTMODE_TYPE_NORMAL	0
#define GTEXTMODE_TYPE_FEINT	0x01
#define GTEXTMODE_TYPE_TRANS	0x02

/* drawing mode types */
#define GRASTER_OPERATION_REPLACE	0
#define GRASTER_OPERATION_AND	0x01
#define GRASTER_OPERATION_OR	0x02
#define GRASTER_OPERATION_XOR	0x03

/* Effect用描画モード */
#define GRASTER_OPERATION_COPY				0x10
#define GRASTER_OPERATION_BG_TRANSPARENT	0x11
#define GRASTER_OPERATION_TRANSPARENT		0x12
#define GRASTER_OPERATION_REVERSE			0x13
#define GRASTER_OPERATION_NOT_COPY			0x14
#define GRASTER_OPERATION_NOT_TRANSPARENT	0x15
#define GRASTER_OPERATION_NOT_REVERSE		0x16
#define GRASTER_OPERATION_NOT_GHOST			0x17
#define GRASTER_OPERATION_DARKEST			0x18
#define GRASTER_OPERATION_LIGHTEST			0x19
#define GRASTER_OPERATION_ADD				0x1a
#define GRASTER_OPERATION_ADD_PIN			0x1b
#define GRASTER_OPERATION_SUBTRACT			0x1c
#define GRASTER_OPERATION_SUBTRACT_PIN		0x1d
#define GRASTER_OPERATION_GHOST				0x1e

/* Sizes */
#define NUM_DASH_PATS 8
#define DASH_PAT_SIZE 8
#define NUM_FILL_PATS 38
#define FILL_PAT_SIZE 8

/* 色環境設定 */
#define GCOLOR_NOMAL_MODE			0	/* 従来ソース互換 	*/
#define GCOLOR_NORMAL_MODE			0	/* 従来ソース互換 	*/
#define GCOLOR_DIRECT_COLOR_MODE	1	/* ダイレクトカラー設定	*/
#define GCOLOR_INDEX_COLOR_MODE		2	/* インデックスカラー設定	*/

/* 仮想VRAM関係 */
#define GVRAM_MAX_WIDTH		2560
#define GVRAM_MAX_HEIGHT	2560


/*****************************************************************************
 * Resource関連
 *****************************************************************************/
#define GRESOURCE_USER_IMAGE_BASE		0x8000	/* ユーザリソースIDの開始値 */
#define GRESOURCE_USER_BLENDMASK_BASE	0x8000	/* ユーザリソースIDの開始値 */

/*****************************************************************************
 * GMemory種類
 *****************************************************************************/
#define GMEM_SPACE_GDRAW		1	/*GDraw用メモリ領域を示す定義			*/
#define GMEM_SPACE_GEVENT		2	/*GEvent用メモリ領域を示す定義			*/
#define GMEM_SPACE_GRESOURCE	3	/*GResource用メモリ領域を示す定義		*/
#define GMEM_SPACE_GPI			4	/*GPI用メモリ領域を示す定義				*/
#define GMEM_SPACE_GWIN			5	/*GWin用メモリ領域を示す定義			*/
#define GMEM_SPACE_GWIN_PANEL	6	/*GDWinパネル用メモリ領域を示す定義		*/
#define GMEM_SPACE_GWIN_WINDOW	7	/*GDWinウィンドウ用メモリ領域を示す定義	*/
#define GMEM_SPACE_USER			8	/*ユーザ用メモリ領域を示す定義			*/

/*****************************************************************************
 * GMemoryプレーン数
 *****************************************************************************/
#define GMEM_SPACE_GDRAW_PLANE_NUM			1
#define GMEM_SPACE_GEVENT_PLANE_NUM			1
#define GMEM_SPACE_GRESOURCE_PLANE_NUM		1
#define GMEM_SPACE_GPI_PLANE_NUM			1
#define GMEM_SPACE_GWIN_PLANE_NUM			1
#define GMEM_SPACE_GWIN_PANEL_PLANE_NUM		2
#define GMEM_SPACE_GWIN_WINDOW_PLANE_NUM	10
#define GMEM_SPACE_USER_PLANE_NUM			1

#define GMEMORY_BOUNDARY		32
#define GMEMORY_BOUNDARY_MASK	0xFFFFFFE0

typedef struct _GMemory{
	unsigned char fUseSpace;	/* メモリ領域の使用/未使用状態を表す。0:未使用領域1:使用領域 	*/
	unsigned char cReserve[3];	/* 予約領域(4バイト境界調整用)									*/
	unsigned long ulSize;		/* メモリ領域サイズ												*/
	struct _GMemory* pvPrevMemorySpace;	/* 	直前のメモリ領域のGMemoryへのポインタ						*/
	struct _GMemory* pvSmallMemorySpace;/* 	メモリ領域サイズが小さいメモリ領域のGMemroyへのポインタ		*/
	struct _GMemory* pvLargeMemorySpace;/* 	メモリ領域サイズが大きいメモリ領域のGMemroyへのポインタ		*/
}GMemory;

typedef struct _GMemorySpaceInformation{
	unsigned char ucType;				/* メモリ領域種類
											GMEM_SPACE_GDRAW(1):Gdrawで使用するメモリ領域
											GMEM_SPACE_GEVENT(2):GEventで使用するメモリ領域
											GMEM_SPACE_GRESOURCE(3):Gresourceで使用するメモリ領域
											GMEM_SPACE_GPI(4):GPIで使用するメモリ領域
											GMEM_SPACE_GWIN(5):GWinで使用するメモリ領域
											GMEM_SPACE_GWIN_PANEL(6):GWinのベースで使用するメモリ領域
											GMEM_SPACE_GWIN_WINDOW(7):GWinのウィンドウで使用するメモリ領域
											GMEM_SPACE_USER(8):ユーザで使用するメモリ領域
										*/	
	unsigned char ucPlane;				/* 	メモリ領域プレーン番号メモリ領域種類がGMEM_SPACE_GWIN_PANELか
											GMEM_SPACE_GWIN_WINDOWの場合に指定するプレーン番号				*/
	unsigned char cReserve[2];			/*	予約領域(4バイト境界調整用)				*/
	char* pvMemorySpace;				/*	ユーザが確保したメモリ領域へのポインタ	*/
	unsigned long ulMemorySpaceSize;	/*	ユーザが確保したメモリ領域のサイズ。メモリ境界が32バイトのため32の倍数で指定する必要がある。*/
	GMemory *pgmNoUseMemoryTree;		/* 	未使用メモリ管理2分木へのポインタ */
}GMemorySpaceInformation;

/*****************************************************************************
 * Error code summary.
 *****************************************************************************/
#define GERROR_NO_ERROR			0x0000
/*
#define GERROR_BAD_PATTERN_NUM	0x0019
#define GERROR_BAD_ARC_ANGLE	0x001B
*/
/*		エラーコード					異常番号		異常内容				*/
#define	GERROR_BAD_DRAW_HANDLE			1				/* 描画ハンドル引数異常 */
#define	GERROR_BAD_PARAMETER			2				/* ポインタ引数異常 */
#define	GERROR_BAD_PATTERN_NUM			3				/* 塗潰しパターン番号異常 */
#define	GERROR_BAD_DASH_NUM				4				/* 線パターン番号異常 */
#define	GERROR_BAD_ARC_ANGLE			5				/* 円弧／扇形角度異常 */
#define	GERROR_BAD_CLIP_RECT			6				/* クリップ領域異常 */
#define	GERROR_NO_MEM					1000			/* メモリ確保異常 */
#define	GERROR_BAD_IMAGE_FORMAT			1001			/* 画像フォーマット異常 */
#define	GERROR_BAD_IMAGE_DATA			1002			/* 画像データ異常 */
#define	GERROR_FONT_NOT_LOADED			1003			/* ロードフォント異常 */
#define	GERROR_BAD_INITPLATFORM			1004			/* GPIInitPlatform異常 */
#define	GERROR_BAD_INITFONT				1005			/* GPIInitFont異常 */
#define GERROR_BAD_GPI_FUNCTION			1006			/* GPI関数が存在しない */

#define GERROR_BAD_CREATE_TIMER			2000			/* タイマタスク生成異常 */
#define GERROR_BAD_START_TIMER			2001			/* タイマタスク起動異常 */
#define GERROR_BAD_DELETE_TIMER			2002			/* タイマタスク削除異常 */
#define GERROR_BAD_WAKEUP_TIMER			2003			/* タイマタスク起床異常 */

#define GERROR_BAD_CREATE_CYCLE			2010			/* 周期ハンドラ生成異常 */
#define GERROR_BAD_START_CYCLE			2011			/* 周期ハンドラ起動異常 */
#define GERROR_BAD_DELETE_CYCLE			2012			/* 周期ハンドラ削除異常 */

#define GERROR_BAD_CREATE_EVENT_SEM		3000			/* イベント用セマフォ生成異常 */
#define GERROR_BAD_DELETE_EVENT_SEM		3001			/* イベント用セマフォ削除異常 */
#define GERROR_BAD_WAIT_EVENT_SEM		3002			/* イベント用セマフォ待ち異常 */
#define GERROR_BAD_SIG_EVENT_SEM		3003			/* イベント用セマフォシグナル異常 */

#define GERROR_BAD_CREATE_TIMER_SEM		3010			/* タイマ用セマフォ生成異常 */
#define GERROR_BAD_DELETE_TIMER_SEM		3011			/* タイマ用セマフォ削除異常 */
#define GERROR_BAD_WAIT_TIMER_SEM		3012			/* タイマ用セマフォ待ち異常 */
#define GERROR_BAD_SIG_TIMER_SEM		3013			/* タイマ用セマフォシグナル異常*/

#define GERROR_BAD_CREATE_GUIDB_SEM		3015			/* GUIDB用セマフォ生成異常 */
#define GERROR_BAD_DELETE_GUIDB_SEM		3016			/* GUIDB用セマフォ削除異常 */
#define GERROR_BAD_WAIT_GUIDB_SEM		3017			/* GUIDB用セマフォ待ち異常 */
#define GERROR_BAD_SIG_GUIDB_SEM		3018			/* GUIDB用セマフォシグナル異常*/

#define GERROR_BAD_EVENT_FLAG			3020			/* イベントフラグ生成異常 */
#define GERROR_BAD_DELETE_EVENT_FLAG	3021			/* イベントフラグ削除異常 */
#define GERROR_BAD_SET_EVENT_FLAG		3022			/* イベントフラグセット異常 */
#define GERROR_BAD_CLR_EVENT_FLAG		3023			/* イベントフラグクリア異常 */
#define GERROR_BAD_WAIT_EVENT_FLAG		3024			/* イベントフラグ待ち異常 */

#define GERROR_BAD_ALLOC_MEMORY			4000			/* ヒープメモリ取得異常 */
#define GERROR_BAD_FREE_MEMORY			4001			/* ヒープメモリ解放異常 */

#define GERROR_BAD_FONT_HANDLE			5000			/* フォントハンドル異常 */
#define GERROR_BAD_FONT_ATTRIBUTE		5001			/* フォント属性異常 */
#define GERROR_BAD_FONT_PATTERN			5002			/* フォントパターン */

#define GERROR_BAD_SCREEN_WIDTH			9000			/* 画面幅異常 */
#define GERROR_BAD_SCREEN_HEIGHT		9001			/* 画面高さ異常 */
#define GERROR_BAD_COLOR_BPP			9002			/* １pixelあたりのBit数異常 */
#define GERROR_BAD_FB_ADDRESS			9003			/* フレームバッファアドレス異常 */
#define GERROR_BAD_VRAM_ADDRESS			9004			/* 表示VRAMアドレス異常 */
#define GERROR_BAD_TIMER_PRIORITY		9005			/* タイマタスクプライオリティ異常 */
#define GERROR_BAD_TIMER_INTERVAL		9006			/* タイマタスクの周期異常 */
#define GERROR_BAD_TIMER_RESOLUTION		9007			/* システムタイマの分解能異常 */
#define GERROR_BAD_FONT_SYSTEM_MEM		9010			/* フォントシステム領域取得異常 */
#define GERROR_BAD_FONT_PATTERN_MEM		9011			/* フォントパターン格納領域取得異常 */
#define GERROR_BAD_FONT_WIDTH			9012			/* 文字幅異常 */
#define GERROR_BAD_FONT_HEIGHT			9013			/* 文字高さ異常 */
#define GERROR_BAD_FONT_BPP				9014			/* フォントパターン１pixelあたりのbit数異常 */

/* GPI エラーコード */
#define GPI_E_SUCCESS					0				/* 正常			*/
#define GPI_E_INVALID_PARAM				1				/* 引数不正		*/
#define GPI_E_NO_SUPPORT				2				/* 未サポート	*/
#define GPI_E_NO_MEMORY					3				/* メモリ不足	*/
#define GPI_E_DEV_FAILED				4				/* デバイス異常	*/

/*****************************************************************************
 * Rectangle structure
 *****************************************************************************/
typedef struct _GRect{
	short nXmin;	/* Upper Left X coordinates. */
	short nYmin;	/* Upper Left Y coordinates. */
	short nXmax;	/* Lower Right X coordinates. */
	short nYmax;	/* Lower Right Y coordinates. */
}GRect;

/*****************************************************************************
 * Point structure
 *****************************************************************************/
typedef struct _GPoint{
	short nX;		/* X coordinate. */
	short nY;		/* Y coordinate. */
}GPoint;

/*****************************************************************************
 * Line structure
 *****************************************************************************/
typedef struct _GLine{
	short nX1;		/* Starting point X coordinates. */
	short nY1;		/* Starting point Y coordinates. */
	short nX2;		/* Terminal point X coordinates. */
	short nY2;		/* Terminal point Y coordinates. */
}GLine;

/*****************************************************************************
 * Polygon structure
 *****************************************************************************/
typedef struct _GPoly{
	short	nNumPoints;		/* The number of points. */
	GPoint	*pgptPoints;	/* The pointer to points. */
	GRect	grBounds;		/* Circumscription rectangle. */
}GPoly;

/*****************************************************************************
 * Bound rectangle area structure
 *****************************************************************************/
typedef struct _GBound {
	short nX;				/* 左上原点座標		*/
	short nY;				/* 〃				*/
	short nWidth;			/* 幅				*/
	short nHeight;			/* 高さ				*/
} GBound;

/*****************************************************************************
 * Brush structure
 *****************************************************************************/
typedef struct _GBrush{
	short nFillPattern;
	GColor gcForeColor;
	GColor gcBackColor;
}GBrush;

/* GBrush構造体の比較マクロ	*/
#define	GBRUSHCMP(brush1, brush2) \
	(((brush1).nFillPattern == (brush2).nFillPattern) && /* パターン   */\
	 ((brush1).gcForeColor	== (brush2).gcForeColor ) && /* 前景色	   */\
	 ((brush1).gcBackColor	== (brush2).gcBackColor ))	 /* 背景色	   */

/*****************************************************************************
 * Border structure
 *****************************************************************************/
typedef struct _GBorder{
	unsigned char fBorder;	/* */
	GColor gcULColor;		/* Upperleft color.		*/
	GColor gcLRColor;		/* Lowerright color. 	*/
	GColor gcLineColor;		/* Edge color.			*/
	short nSize;			/* size					*/
}GBorder;

/*****************************************************************************
 * Shadow structure and defines.
 *****************************************************************************/
/* Shadow directions. */
#define GSHADOW_DIR_UPPERLEFT	0
#define GSHADOW_DIR_UPPERRIGHT	1
#define GSHADOW_DIR_LOWERLEFT	2
#define GSHADOW_DIR_LOWERRIGHT	3

/* Shadow types. */
#define GSHADOW_TYPE_CHANGE_SCALE		0
#define GSHADOW_TYPE_SHIFT_POSITION		1

typedef struct GShadow{
	GColor gcColor;				/* Shadow color.	*/
	short nDepth;				/* Shadow depth.	*/
	unsigned char ucDirection;	/* Shadow direction.*/
	unsigned char ucType;		/* Shadow type.		*/
}GShadow;


/*****************************************************************************
 * Caption structure and defines.
 *****************************************************************************/
#define GCAPTION_POS_LEFT		0
#define GCAPTION_POS_TOP		0
#define GCAPTION_POS_CENTER		1
#define GCAPTION_POS_RIGHT		2
#define GCAPTION_POS_BOTTOM		2

typedef struct _GCaption{
	GColor gcColor;				/* Caption color.				*/
	GColor gcOutlineColor;		/* Caption OutlineOption color.	*/
	GColor gcOptionColor;		/* Caption Option color.		*/
	unsigned char ucHPosition;	/* Horizontal position.			*/
	unsigned char ucVPosition;	/* Vertical position.			*/
	short nLeftMargin;			/* Margin pixels of left side.	*/
	short nRightMargin;			/* Margin pixels of right side.	*/
	short nTopMargin;			/* Margin pixels of top side.	*/
	short nBottomMargin;		/* Margin pixels of bottom side.*/
}GCaption;

/* スクロール開始位置 */
#define GCSCROLL_START_NOW				0
#define GCSCROLL_START_RIGHT			1

/* 折り返し有り無し */
#define LINE_DISPLAY_MODE_USE			0
#define LINE_DISPLAY_MODE_NOUSE			1

/*****************************************************************************
 * Cursor structure and defines.
 *****************************************************************************/

typedef struct _GCursor{
	unsigned char ucType;
	GColor gcColor;
}GCursor;
/*****************************************************************************
 * Font structures and defines.
 *****************************************************************************/
typedef struct _GFontSize{
	short nAscent;					/* ベースラインからトップラインまでの高さ */
	short nDscent;					/* ベースラインからボトムラインまでの高さ */
	unsigned short usWidth;			/* 基本的な文字の幅 */
	unsigned short usHeight;		/* 文字の高さ */
	unsigned short usMaxWidth;		/* 文字の最大幅 */
}GFontSize;

#define SUPPORT_FONT_STYLE_WEIGHT		1	/* サポートしている形状 太さ */
#define SUPPORT_FONT_STYLE_ITALIC		2	/* サポートしている形状 イタリック */
#define SUPPORT_FONT_STYLE_UNDERLINE	4	/* サポートしている形状 下線 */
#define SUPPORT_FONT_STYLE_OUTLINE		8	/* サポートしている形状	色縁取り */

#define MAX_FONTNAME_LEN 32

#define GFONT_WEIGHT_THIN				0
#define GFONT_WEIGHT_NORMAL				1
#define GFONT_WEIGHT_BOLD				2

#define GFONT_STYLE_ITALIC				1
#define GFONT_STYLE_OUTLINE				2

#define	GFONTATTR_RDIRECTION_L_TO_R		0	/* LEFT to RIGHT */
#define	GFONTATTR_RDIRECTION_R_TO_L		1	/* RIGHT to LEFT */

/* Simple font structure */
typedef struct _GSimpleFont{
	GTCHAR szFontName[MAX_FONTNAME_LEN+1];
	unsigned char ucSize;
	unsigned char gptXScale;
	unsigned char gptYScale;
	unsigned char ucWeight;
	unsigned char ucStyle;
	unsigned char ucExStyle;	/* 拡張スタイル */
	unsigned char ucDirection;
}GSimpleFont;

typedef struct _GFont{
	short nID;								/* フォントID */
	GTCHAR szFontName[MAX_FONTNAME_LEN+1];	/* フォント名 */
	unsigned short usCharacterSet;			/* 文字コード */
	short nFontSizeCount;					/* フォントサイズの数 */
	GFontSize *gfsSize;						/* フォントサイズの配列へのポインタ */
	short nFixedWidth;						/* 固定幅フォント情報 */
	long lFontSupport;						/* フォントがサポートしている形状 斜体/太字/その他 */
}GFont;

typedef struct _GFontAttribute{
	unsigned short usWidth;			/* 文字の幅 */
	unsigned short usHeight;		/* 文字の高さ */
	unsigned short usWeight;		/* 文字の太さ */
	unsigned short usItalic;		/* 文字の斜体 */
	unsigned short usOutline;		/* 文字の縁取り */
	unsigned short usExStyle;		/* 拡張スタイル */
	void* pData;					/* 付加情報 */
	unsigned char ucXScale;			/* 横倍率	*/
	unsigned char ucYScale;			/* 縦倍率	*/
	unsigned char ucShadeBPP;		/* 階調表現で使用するbit数 */
	unsigned char ucShadeLevel;		/* 階調の段階数 */
	unsigned char ucDirection;		/* 文字の読み方向 */
}GFontAttribute;

typedef struct _GFontPattern{
	GTCHAR *pcChar;					/* (i) 文字データへのポインタ */
	GTCHAR *pcNextChar;				/* (o) 次の文字データへのポインタ */
	short nWidth;					/* (o) 幅 */
	short nHeight;					/* (o) 高さ */
	short nBpp;						/* (o) １ピクセルあたりのドット数 */
	char *pcPattern;				/* (o) パターンへのポインタ */
	short nLeftMargin;				/* (o) パターンの左マージン ドット数 */
	short nRightMargin;				/* (o) パターンの右マージン ドット数 */
}GFontPattern;

#define ATTR_TYPE_GFONTSTRUCT	0
#define ATTR_TYPE_ARRAY			1

typedef struct _GFontHandle{
	short nID;
	short nAttributeType;			/* 属性としてpgfaAttributeかpnAttributeArrayのどちらを使うか */
	GFontAttribute *pgfaAttribute;
	short *pnAttributeArray;
}GFontHandle;

typedef GFontHandle* HGFONT;

/*****************************************************************************
 * Image structures and defines.
 *****************************************************************************/
#define GRF_TYPE_DDBRLE 1	/* デバイス依存 ランレングス圧縮あり */
#define GRF_TYPE_DIBRLE 2	/* デバイス非依存 ランレングス圧縮あり */
#define GRF_TYPE_DDB 3		/* デバイス依存 ランレングス圧縮なし */
#define GRF_TYPE_DIB 4		/* デバイス非依存 ランレングス圧縮なし */

#define GRF_TYPE_DDBRLE_USER 5	/* ユーザフォーマット展開型デバイス依存 ランレングス圧縮あり */
#define GRF_TYPE_DIBRLE_USER 6	/* ユーザフォーマット展開型デバイス非依存 ランレングス圧縮あり */
#define GRF_TYPE_DDB_USER 7		/* ユーザフォーマット展開型デバイス依存 ランレングス圧縮なし */
#define GRF_TYPE_DIB_USER 8		/* ユーザフォーマット展開型デバイス非依存 ランレングス圧縮なし */
#define GRF_TYPE_DDBALPHA_USER 9/* ユーザフォーマット展開型デバイス依存 ランレングス圧縮なし αプレーン付き */

#define GRF_TYPE_DDBRLE_TRANS	10	/* デバイス依存 ランレングス圧縮あり 透過あり*/
#define GRF_TYPE_DIBRLE_TRANS	11	/* デバイス非依存 ランレングス圧縮あり　透過あり*/
#define GRF_TYPE_DDB_TRANS		12	/* デバイス依存 ランレングス圧縮なし　透過あり*/
#define GRF_TYPE_DIB_TRANS		13	/* デバイス非依存 ランレングス圧縮なし　透過あり*/


#define GRF_TYPE_USER		1000			/* ユーザフォーマット定義オフセット */
#define GRF_TYPE_EX_JPEG	GRF_TYPE_USER	/* ユーザフォーマットJPEG			*/
#define GRF_TYPE_EX_PNG		GRF_TYPE_USER+1	/* ユーザフォーマットPNG			*/

/* イメージデータに関するステータスフラグ */
#define GRF_STATUS_LONG_INDEX	0x0000		/* 圧縮時のインデックスにlong型を使用 */
#define GRF_STATUS_SHORT_INDEX	0x0001		/* 圧縮時のインデックスにshort型を使用 */
#define GRF_STATUS_BLANK		0x0002		/* 圧縮イメージにブランクデータあり */

/* GRF(Genifa Raster Format) structure */
typedef struct _GRFHeader{
	short nType;			/* Image type.		*/
	short nWidth;			/* Width pixels.	*/
	short nHeight;			/* Height pixels.	*/
	short nBpp;				/* Bitsperpixel.	*/
	short nStatus;			/* Image Status.	*/
	long lSize;				/* Size. 			*/
	unsigned char *pData;	/* Pointer to data. */
}GRFHeader;
typedef struct _GRFHeaderDIB{
	short nType;			/* Image type.		*/
	short nWidth;			/* Width pixels.	*/
	short nHeight;			/* Height pixels.	*/
	short nBpp;				/* Bitsperpixel.	*/
	short nStatus;			/* Image Status.	*/
	long lSize;				/* Size. 			*/
	unsigned char *pData;	/* Pointer to data. */
	unsigned char *pPalette;	/* Pointer to palette. */
}GRFHeaderDIB;
typedef struct _GRFHeaderDIBPAL{
	short nType;			/* Image type.		*/
	short nWidth;			/* Width pixels.	*/
	short nHeight;			/* Height pixels.	*/
	short nBpp;				/* Bitsperpixel.	*/
	short nStatus;			/* Image Status.	*/
	long lSize;				/* Size. 			*/
	unsigned char *pData;	/* Pointer to data. */
	unsigned char *pPalette;	/* Pointer to palette. */
}GRFHeaderDIBPAL;
typedef struct _GRFHeaderAlpha{
	short nType;			/* Image type.		*/
	short nWidth;			/* Width pixels.	*/
	short nHeight;			/* Height pixels.	*/
	short nBpp;				/* Bitsperpixel.	*/
	short nStatus;			/* Image Status.	*/
	long lSize;				/* Size. 			*/
	unsigned char *pData;	/* Pointer to data. */

	unsigned char *pAlpha;	/* αプレーン  */
							/* NULLの場合はαプレーンなし */
							/* 縦横サイズはイメージと同じ */
							/* 1要素1byte 0-100 */
}GRFHeaderAlpha;

typedef struct _GRFHeaderTrans{
	short nType;			/* Image type.		*/
	short nWidth;			/* Width pixels.	*/
	short nHeight;			/* Height pixels.	*/
	short nBpp;				/* Bitsperpixel.	*/
	short nStatus;			/* Image Status.	*/
	long lSize;				/* Size. 			*/
	unsigned char *pData;	/* Pointer to data. */
	GColor gcTransColor;	/* Transparent color */
}GRFHeaderTrans;
typedef struct _GRFHeaderDIBTrans{
	short nType;			/* Image type.		*/
	short nWidth;			/* Width pixels.	*/
	short nHeight;			/* Height pixels.	*/
	short nBpp;				/* Bitsperpixel.	*/
	short nStatus;			/* Image Status.	*/
	long lSize;				/* Size. 			*/
	unsigned char *pData;	/* Pointer to data. */
	unsigned char *pPalette;	/* Pointer to palette. */
	GColor gcTransColor;	/* Transparent color */
}GRFHeaderDIBTrans;
typedef struct _GRFHeaderDIBPALTrans{
	short nType;			/* Image type.		*/
	short nWidth;			/* Width pixels.	*/
	short nHeight;			/* Height pixels.	*/
	short nBpp;				/* Bitsperpixel.	*/
	short nStatus;			/* Image Status.	*/
	long lSize;				/* Size. 			*/
	unsigned char *pData;	/* Pointer to data. */
	unsigned char *pPalette;	/* Pointer to palette. */
	GColor gcTransColor;	/* Transparent color */
}GRFHeaderDIBPALTrans;

/* Image */
typedef struct _GImage{
	GRFHeader *pImage;
}GImage;

typedef struct _GPaletteHeade{
	unsigned short usCnt;	/* 色数 */
	GColor *pData;			/* パレットデータへのポインタ */
}GPaletteHeader;

typedef struct _GRFAnimation{
	short nWidth;
	short nHeight;
	short nFrame;
	GRFHeader **pFrame;
}GRFAnimation;

/*****************************************************************************
* BitmapFont structures and defines.
*****************************************************************************/
#define GNUMBITMAP_ITEM_NUM	256	/* 文字コード/イメージ対応テーブルサイズ */

/* ビットマップテキストリソース項目構造体 */
typedef struct _GNumBitmapItem {
	GTCHAR gtCharCode;								/* 文字/文字コード */
	unsigned short usImageID;						/* ビットマップテキストイメージID */
} GNumBitmapItem;

/* ビットマップテキストリソース構造体 */
typedef struct _GNumBitmapData{
	GNumBitmapItem gnbmpItems[GNUMBITMAP_ITEM_NUM];	/* 項目データ */
} GNumBitmapData;

/*****************************************************************************
 * Increase Table structures.
 *****************************************************************************/
typedef struct _GIncreaseTable{
	short nArrayNum;
	short nTotalValue;
	const short *pArray;
}GIncreaseTable;

/*****************************************************************************
 * Layer structures.
 *****************************************************************************/
#define MAX_LAYER_NUM	16
#define GLAYER_ENABLE				0x00000001
#define GLAYER_USE_PALETTE			0x00000002
#define GLAYER_USE_ALPHABLENDING	0x00000004
#define GLAYER_USE_TRANSPARENT		0x00000008


typedef struct _GLayer{
	short nType;					/* VRAMタイプ	*/
	unsigned long ulStatus;			/* 状態フラグ	*/
	unsigned short usPaletteID;		/* パレットID	*/
	unsigned char ucAlphaValue;		/* α値			*/
	GColor gcTransparentColor;		/* 透過色		*/
	GColor gcRedMask;				/* 色マスクR値	*/
	GColor gcGreenMask;				/* 色マスクG値	*/
	GColor gcBlueMask;				/* 色マスクB値	*/
	unsigned short usResolutionX;	/* 解像度X方向	*/
	unsigned short usResolutionY;	/* 解像度Y方向	*/
	unsigned short usPaletteCount;	/* パレット数	*/
/* 色環境 07/06/14 >> */
	unsigned short usSystemBorderID;/* システム立体枠 */
	GColor gcSystemForeColor;		/* システム前景色 */
	GColor gcSystemBackColor;		/* システム背景色 */
	GColor gcSystemActiveColor;		/* アクティブ色 */
	GColor gcSystemInactiveColor;	/* 非アクティブ色 */
/* 色環境 07/06/14 << */
}GLayer;


/*****************************************************************************
 *	描画系GPI関数テーブル構造体
 *****************************************************************************/
typedef struct tagGUIFunctionTable {
	/* 基本描画系				*/
	void 	(*fpGPIPlotPixel)	(void *hDraw, void *hVram, short nX, short nY, GColor gcColor, short nDrawingMode);
	void 	(*fpGPIPlotPixels)	(void *hDraw, void *hVram, short nX, short nY, GColor gcColor, short nDrawingMode, short nCnt);
	void	(*fpGPIFlushScreen)	(void *hDraw, short nX, short nY, short nWidth, short nHeight);
	/* 拡張描画系				*/
	void 	(*fpGPIMoveBlock)	(void *hDraw, void *hSrc, short nSrcX, short nSrcY, short nWidth, short nHeight, void *hDest, short nDestX, short nDestY, short nDrawingMode);
	short	(*fpGPIFillRect)	(void *hDraw, void *hVram, short nX, short nY, short nWidth, short nHeight, GColor gcColor, short nDrawingMode);
	short	(*fpGPIPlotLine)	(void *hDraw, void *hVram, short nX1, short nY1, short nX2, short nY2, GColor gcColor, short nDrawingMode);
	short	(*fpGPIFillPolygon)	(void *hDraw, void *hVram, GPoly *pgpPolygon, GColor gcColor, short nDrawingMode, GRect pgrClip);
	void	(*fpGPIDrawChar)	(void *hDraw, GFontPattern *pgfpPattern, short x0,short y0, short startcol, short ncols, short startrow, short nrows);
	void	(*fpGPIDrawString)	(void *hDraw, GTCHAR *pszString, short nX, short nY, GRect *pgrBounds);
	short	(*fpGPIDrawPixelmap)(void *hDraw, GRFHeader *pGHeader, unsigned char *pData, short nXoffset, short nYoffset ,short nXmin, short nYmin, short nXmax, short nYmax);
	void 	(*fpGPIPlotPixelAlpha)(void *hDraw, void *hVram, short nX, short nY, GColor gcColor, short nDrawingMode, unsigned char ucAlpha);
	GColor 	(*fpGPIGetPixel)	(void *hDraw, void *hVram, short nX, short nY );
	/* インデックスカラー関連	*/
	void	(*fpGPISetPalette)	(void *hDraw, short nStart, short nCount, GColor *pgcColorArray);
	void	(*fpGPIGetPalette)	(void *hDraw, short nStart, short nCount, GColor *pgcColorArray);
	/* レイヤ系					*/
	short	(*fpGPISetLayerParam)(void *hDraw, void *hVram, GLayer *pLayer);
	short	(*fpGPIGetLayerParam)(void *hDraw, void *hVram, GLayer *pLayer);
} GUIFunctionTable;


/*****************************************************************************
* Cache Text structure and defines.
*****************************************************************************/
/* キャッシュモード定数定義 */
#define GCACHETEXT_MODE_NONE    1
#define GCACHETEXT_MODE_DISP    2
#define GCACHETEXT_MODE_ALL     3

#define GCACHETEXT_CACHE_MAX 65535

/* キャッシュデータリスト用構造体定義 */
typedef struct GFontCacheList{
    short nWidth;               /* フォント幅 */
    unsigned short usOffset;    /* キャッシュ先頭からのオフセット値 */
	short nLeftMargin;
	short nRightMargin;
}GFontCacheList;

typedef struct GCacheTextManager{
    char *pCache;               /* CacheData本体のポインタ*/
    GFontCacheList *pFontCacheList; /* Cacheリストの先頭ポインタ */
	unsigned short usCacheType; /* キャッシュ種別 */
    short nHeight;              /* 高さ */
    short nBpp;                 /* bits per pixel */
    unsigned short usCacheSize; /* Cache確保領域サイズ[byte] */
    unsigned short nCacheWidth; /* Cache確保領域幅[pixel] */
	unsigned short usCacheUsed; /* キャッシュ使用量 */
    short nListNum;             /* 文字リストの最大数 */
    short nStartList;           /* 文字リストの先頭の番号 */
    short nCacheCharNum;        /* キャッシュ文字数 */
    short nOffsetWidth;         /* 文字列の先頭までの幅のOffset */
	//    short nOffsetCharNum;       /* 文字列の先頭までの文字のOffset */
    GTCHAR *pChkPos;            /* 元文字列のどこを調査しているか */
}GCacheTextManager;

/*****************************************************************************
 * VRam structures.
 *****************************************************************************/
typedef struct _GVram{
 short nType;    /* VRAMタイプ       */
 short nWidth;    /* 幅         */
 short nHeight;    /* 高さ         */
 short nBitsPerPixel;  /* 1ピクセルあたりのビット数   */
 char *pcFrameBuffer;  /* フレームバッファ      */
 void *pvData;    /* ユーザ拡張領域      */
 GLayer glLayer;    /* レイヤ情報       */

 short nAlphaBytesPerLine; /* 1ラインあたりのバイト数    */
 short nAlphaBitsPerPixel; /* 1ピクセルあたりのα値ビット数(1～8) */
 char *pcAlphaFrameBuffer; /* α値用フレームバッファ    */

 GUIFunctionTable tFunctionTable;
        /* GUIタスク毎のGPIファンクションテーブル*/

 short nBytesPerLine;  /* 1ラインあたりのバイト数    */
 char ucColorMode;   /* 色環境設定(追加)      */
 GColor gcRedMask;   /* ダイレクトカラー時のR使用ビット(追加)*/
 GColor gcGreenMask;   /* ダイレクトカラー時のG使用ビット(追加)*/
 GColor gcBlueMask;   /* ダイレクトカラー時のB使用ビット(追加)*/

#if  (_USE_OUTPUT_SELECT_ != 0)
 short nCurrFrameBuffer;  /* 現在使用しているフレーム    */
        /* バッファの番号      */
 char **ppcFrameBuffer;  /* フレームバッファ(複数画面対応)  */
 char **ppcAlphaFrameBuffer; /* α値用フレームバッファ    */
        /*     (複数画面対応)   */
#endif/*((_USE_OUTPUT_SELECT_ == 0)*/
}GVram;

/* handle */
typedef GVram* HGVRAM;

/*****************************************************************************
 * System time structures.
 *****************************************************************************/
typedef struct _GSystemTime{
	unsigned long ulLTime;		/* システム時刻下位32ビット */
	unsigned long ulUTime;		/* システム時刻上位32ビット	*/
}GSystemTime;

/*****************************************************************************
 * Draw environment structures.
 *****************************************************************************/
#define POLY_CURVE_LIST -32768	/* flag for poly pixel curve list */

/*	poly_edge_table */
typedef struct _GPolyEdgeTable {		/*	poly_edge_table */
	short ymin;
	short dy;
	long x;
	union {
		long slope;
		short *list;
	}sl;
	unsigned curve : 1;	/* edge is array x points */
	unsigned inverse : 1;	/* list is max y first */	
	struct _GPolyEdgeTable *next;
}GPolyEdgeTable;


/* ポリゴン描画パラメータ */
typedef struct _GDrawParamPoly{
	/* ポリゴン描画 */
	GPolyEdgeTable *gpeET;
	GPolyEdgeTable *gpeActiveEdgeTable;
	GPolyEdgeTable *gpeEdgeTable;
	short nPolyPatnum;
	short nPolyMode;
	GColor gcPolyForeColor;
	GColor gcPolyBackColor;
	char *pcPolyPat;
}GDrawParamPoly;

/* 太線描画パラメータ */
typedef struct _GDrawParamWideLine{
	GPoint gptData[6];	/* stack for points for bevel line join */
	GPoint gptLastEnd;	/* 太線終端 */
}GDrawParamWideLine;

/* 円、円弧、扇型 描画パラメータ */
typedef struct _GDrawParamOval{
	short nDispMode;
	GColor gcLineColor,gcForeColor,gcBackColor;
	short nXmax,nXmin,nYmax,nYmin,nStartQ,nEndQ,nStartX,nStartY,nEndX,nEndY;
	long lXl,lXr,lYt,lYb;
	short *pOmap,*pImap,*pOvals,*pIvals;
	short nOmna,nOmja,nImna,nImja;
	short nStartPix,nEndPix,nPixNum,nInnerPixNum,nInnerY,nInnerX;
	short nIhalf,nOhalf;
	long lInnerInc;

	/* filloval */
	char *pcPattern;

	/* arc */
	GPoint PieStart;
	GPoint PieEnd;
	long lStartInc;
	long lEndInc;
	long lAngInc;
}GDrawParamOval;

/* GDraw構造体 */
typedef struct _GDraw {
 short nScreenID;   /* スクリーンID */
 unsigned short usErrorCode; /* 直前のエラーコード  */
 GRect  grLocalRect;  /* 物理座標領域 */
 GPoint gptLocalOrigin;  /* 物理座標原点位置 */
 GRect grVirtualRect;  /* 仮想座標領域 */
 GRect grClipRect;   /* クリッピング矩形 */
 GPoint gptPenPosition;  /* 現在位置 */
 GColor gcPenColor;   /* 線色 */
 GPoint gptPenSize;   /* 線太さ */
 short nPenCap;   /* 線端形状 */
 short nPenJoin;   /* 線接形状 */
 short nPenDash;   /* 線種番号 */
 short nDashOffset;  /* 線パターンオフセット */
 short nTextMode;   /* テキストモード */
 short nFillPattern;  /* 塗りつぶしパターン番号 */
 GColor gcForeColor;  /* 塗りつぶし前景色 */
 GColor gcBackColor;  /* 塗りつぶし背景色 */
 short nDrawCondition;  /* 描画条件 */ 
 short nDrawingMode;  /* ラスタオペレーション */
 HGVRAM  hSystemVram;  /* 表示先VRAM */
 HGVRAM  hDrawVram;   /* 描画先VRAM */
 HGFONT hFont;    /* フォント */
 void *vgdftDraw;   /* 描画用ファンクションテーブル */
 char cDashPatterns[NUM_DASH_PATS][DASH_PAT_SIZE];/* 線パターン */
 char cFillPatterns[NUM_FILL_PATS][FILL_PAT_SIZE];/* 塗りつぶしパターン */
 GDrawParamPoly gpPoly;/* ポリゴン描画パラメータ */
 GDrawParamWideLine gpwWideLine;/* 太線描画パラメータ */
 GDrawParamOval gpwOval;/* 円、円弧、扇型 描画パラメータ */
 GColor gcRedMask;
 GColor gcGreenMask;
 GColor gcBlueMask;
 GColor gcPenColorOriginal;
 GColor gcForeColorOriginal;
 GColor gcBackColorOriginal;
 GColor gcOutlineColor;		/* 縁取り色 */
 GColor gcOptionColor;		/* オプション色 */
 unsigned char ucColorMode; /* 実VRAM色環境情報    */
 unsigned char ucUseColorMask;
 signed char cRedShift;
 signed char cGreenShift;
 signed char cBlueShift;
 unsigned char ucHasTextAlpha; /* 文字透明度有無(1:あり、0:なし) */
 unsigned char ucTextAlpha;  /* 文字透明度(0～100) */
 unsigned char ucHasTextShade; /* 文字ぼかし(1:あり、0:なし) */
 GRect gFitRect;     /* フィッティング矩形領域  */
 unsigned short usTextLeading; /* 行間ピッチ */
 unsigned char ucIsFitImage;  /* フィッティング有無  */
 unsigned char ucCursorType;
}GDraw;

#define GEFFECT_BLENDMASK_DISP_FORE 0
#define GEFFECT_BLENDMASK_DISP_BACK 1


/* 回転エフェクト情報 */
typedef struct _GEffectRotateParam{
	short nAngle;	   			/* 回転角度 */
	unsigned char ucCenter;    	/* 回転中心位置 */
}GEffectRotateParam;

/* 傾斜エフェクト情報 */
typedef struct _GEffectSlantParam{
	short nHorizontalAngle;    	/* 水平角度 */
	short nVerticalAngle;		/* 垂直角度 */
}GEffectSlantParam;

typedef struct _GEffectDrawingModeParam{
	unsigned char ucDrawingMode;/* 描画モード */
}GEffectDrawingModeParam;
 
/* 透過色情報 */
typedef struct _GEffectTransparentColorParam{
	unsigned char ucEnable;		/* 透過色有無 */
	GColor	gcColor;			/* 透過色 */
} GEffectTransparentColorParam;

/* GBitBlt転送元パラメータ格納構造体 */
typedef struct _GBitBltSrc{
	short	nX;					/* 描画矩形領域ｘ座標 */
	short	nY;					/* 描画矩形領域ｙ座標 */
	short	nWidth;				/* 描画矩形領域幅 */
	short	nHeight;			/* 描画矩形領域高さ */
	short	nOriginX;			/* 描画原点ｘ座標 */
	short	nOriginY;			/* 描画原点ｙ座標 */
	short	nDrawWidth;			/* 描画領域幅 */
	short	nDrawHeight;		/* 描画領域高さ */
	GEffectTransparentColorParam geTrnsColor;	/* 透過色情報 */
}GBitBltSrc;

/* GBitBlt転送先パラメータ格納構造体 */
typedef struct _GBitBltDest{
	short	nX;					/* 描画矩形領域ｘ座標 */
	short	nY;					/* 描画矩形領域ｙ座標 */
	short	nWidth;				/* 描画矩形領域幅 */
	short	nHeight;			/* 描画矩形領域高さ */
	GRect	grClip;				/* クリッピング領域矩形 */
	unsigned char ucIsRotate;	/* 回転有無フラグ */
	unsigned char ucIsSlant; 	/* 傾斜有無フラグ */
	unsigned char ucIsUseAlpha;	/* α値有無フラグ */
	GEffectRotateParam geRotate;		/* 画像回転プロパティ */
	GEffectSlantParam geSlant;		/* 画像傾斜プロパティ */
	GEffectDrawingModeParam geDrawMode;	/* 描画モード */
}GBitBltDest;

/* handle */
typedef GDraw* HGDRAW;

/* GPI関数種類定義 */
/* #define GPI_FUNC_INITPLATFORM				 1 */
/* #define GPI_FUNC_QUITPLATFORM				 2 */
/* #define GPI_FUNC_GETVRAMHANDLE			 3 */
/* #define GPI_FUNC_RELEASEVRAMHANDLE		 4 */
/* #define GPI_FUNC_PLOTPIXEL				 5 */
/* #define GPI_FUNC_PLOTPIXELS				 6 */
/* #define GPI_FUNC_PLOTNEXTPIXEL			 7 */
/* #define GPI_FUNC_MOVEBLOCK				 8 */
/* #define GPI_FUNC_FLUSHSCREEN				 9 */
/* #define GPI_FUNC_SETPALETTE				10 */
/* #define GPI_FUNC_GETPALETTE				11 */
#define GPI_FUNC_INITFONT					12
#define GPI_FUNC_LOADFONT					13
#define GPI_FUNC_SETSIZE					14
#define GPI_FUNC_GETSIZE					15
#define GPI_FUNC_SETFONTATTRIBUTE			16
#define GPI_FUNC_GETFONTATTRIBUTE			17
#define GPI_FUNC_SETFONTUSERATTRIBUTE		18
#define GPI_FUNC_GETFONTUSERATTRIBUTE		19
#define GPI_FUNC_GETFONTPATTERN				20
#define GPI_FUNC_RELEASEFONT				21
#define GPI_FUNC_QUITFONT					22
#define GPI_FUNC_SETWORKAREA				23
#define GPI_FUNC_GETFONTCOUNT				24
#define GPI_FUNC_GETFONTINFORMATION			25
/* #define GPI_FUNC_INITTIMER				26 */
/* #define GPI_FUNC_SETSYSTEMTIME			27 */
/* #define GPI_FUNC_GETSYSTEMTIME			28 */
#define GPI_FUNC_INITEVENT					29
#define GPI_FUNC_QUITEVENT					30
#define GPI_FUNC_ONSETEVENT					31
#define GPI_FUNC_ONGETEVENT					32
#define GPI_FUNC_WAITEVENT					33
#define GPI_FUNC_GETEVENTSEMAPHORE			34
#define GPI_FUNC_RELEASEEVENTSEMAPHORE		35
#define GPI_FUNC_GETSTRINGLENGTH			36
#define GPI_FUNC_GETPREVCHAR				37
#define GPI_FUNC_GETNEXTCHAR				38
#define GPI_FUNC_SETMEMORYSPACE				39
#define GPI_FUNC_DELETEMEMORYSPACE			40
#define GPI_FUNC_MEMORYALLOC				41
#define GPI_FUNC_MEMORYFREE					42
#define GPI_FUNC_PLOTPIXELALPHA				43
/*[NSV800]PLCDataTrace 2008.04.28 >>*/
#define GPI_FUNC_DRAWSTRING				44
#define GPI_FUNC_DRAWPIXELMAP				45
/*[NSV800]PLCDataTrace 2008.04.28 <<*/
/* #define GPI_FUNC_SETLAYERPARAM			46 */
/* #define GPI_FUNC_GETLAYERPARAM			47 */
#define GPI_FUNC_BITBLTTRANSFORM			48
#define GPI_FUNC_GETTRANSFORMRECT			49
#define GPI_FUNC_LOADIMAGE					50
#define GPI_FUNC_RELEASEIMAGE				51
#define GPI_FUNC_GETFONTSIZEINFO			52
/*[NSV800]PLCDataTrace 2008.04.28 >>*/
#define GPI_FUNC_FILLRECT					60
#define GPI_FUNC_PLOTLINE					61
#define GPI_FUNC_FILLPOLYGON				62
#define GPI_FUNC_DRAWCHAR					63
/*[NSV800]PLCDataTrace 2008.04.28 <<*/
/* #define	GPI_FUNC_SELECTFRAMEBUFFER		64 */
/* #define	GPI_FUNC_GETCURRENTFRAMEBUFFER	65 */
/* #define	GPI_FUNC_SETOUTPUTSELECT		66 */

#define GPI_FUNC_MT_INITEVENT				100
#define GPI_FUNC_MT_QUITEVENT				101
#define GPI_FUNC_MT_ONSETEVENT				102
#define GPI_FUNC_MT_ONGETEVENT				103
#define GPI_FUNC_MT_WAITEVENT				104
#define GPI_FUNC_MT_GETEVENTSEMAPHORE		105
#define GPI_FUNC_MT_RELEASEEVENTSEMAPHORE	106
#define GPI_FUNC_MT_GETEVENT_QUEUE			107

#define GPI_FUNC_MT_SETMEMORYSPACE			110
#define GPI_FUNC_MT_DELETEMEMORYSPACE		111
#define GPI_FUNC_MT_MEMORYALLOC				112
#define GPI_FUNC_MT_MEMORYFREE				113

#define GPI_FUNC_INITCONTROLTASK			120
#define GPI_FUNC_QUITCONTROLTASK			121
#define GPI_FUNC_CREATETASK					122
#define GPI_FUNC_DELETETASK					123
#define GPI_FUNC_TASKPREEMPT				124
#define GPI_FUNC_GETALLTASKID				125
#define GPI_FUNC_GETCURRENTTASKID			126
/*カーソル方向*/
#define GSCREEN_CURSOR_TYPE_V2	0x00 /* 縦2dot */
#define GSCREEN_CURSOR_TYPE_V1	0x01 /* 縦1dot */
#define GSCREEN_CURSOR_TYPE_H2	0x02 /* 横2dot */
#define GSCREEN_CURSOR_TYPE_H1	0x03 /* 横1dot */


/*
	GTextBoxEx
 */
#define GPI_FUNC_SHOWCARET					127
#define	GPI_FUNC_CONVROMATOKANA				132

/* GUIデータベース対応 >> */
#define	GPI_FUNC_INITDBSEMAPHORE			128
#define	GPI_FUNC_QUITDBSEMAPHORE			129
#define	GPI_FUNC_GETDBSEMAPHORE				130
#define	GPI_FUNC_RELEASEDBSEMAPHORE			131
/* GUIデータベース対応 << */

/* GPI関数テーブル構造体 */
typedef struct _GPIFunctionTable{
	/* プラットフォーム関連	*/
/* 	short 	(*fpGPIInitPlatform)( void* pvParameter ); */
/* 	short 	(*fpGPIQuitPlatform)( void ); */
/* 	HGVRAM (*fpGPIGetVramHandle) ( HGDRAW hDraw, short nType ); */
/* 	void 	(*fpGPIReleaseVramHandle) ( HGDRAW hDraw, HGVRAM hVram ); */

	/* 基本描画				*/
/* 	void 	(*fpGPIPlotPixel) ( HGDRAW hDraw, HGVRAM hVram, short nX, short nY, GColor gcColor, short nDrawingMode ); */
/* 	void 	(*fpGPIPlotPixels) ( HGDRAW hDraw, HGVRAM hVram, short nX, short nY, GColor gcColor, short nDrawingMode, short nCnt ); */
/* 	void 	(*fpGPIPlotNextPixel) ( HGDRAW hDraw, HGVRAM hVram ); */
/* 	void 	(*fpGPIMoveBlock) ( HGDRAW hDraw, HGVRAM hSrc, short nSrcX, short nSrcY, short nWidth, short nHeight, HGVRAM hDest, short nDestX, short nDestY, short nDrawingMode ); */
/* 	void	(*fpGPIFlushScreen) ( HGDRAW hDraw, short nX, short nY, short nWidth, short nHeight ); */

	/* インデックスカラー	*/
/* 	void	(*fpGPISetPalette) ( HGDRAW hDraw, short nStart, short nCount, GColor *pgcColorArray ); */
/* 	void	(*fpGPIGetPalette) ( HGDRAW hDraw, short nStart, short nCount, GColor *pgcColorArray ); */

	/* タイマー				*/
/* 	short	(*fpGPIInitTimer) ( void ); */
/* 	short	(*fpGPISetSystemTime) ( GSystemTime *pSystemTime ); */
/* 	short	(*fpGPIGetSystemTime) ( GSystemTime *pSystemTime ); */

	/* イベント				*/
	short	(*fpGPIInitEvent   )(void);
	short	(*fpGPIMTInitEvent)(short nLogicalTaskID);
	short	(*fpGPIQuitEvent   )(void);
	short	(*fpGPIMTQuitEvent)(short nLogicalTaskID);
	short	(*fpGPIOnSetEvent	)(void);
	short	(*fpGPIMTOnSetEvent)(short nLogicalTaskID);
	short	(*fpGPIOnGetEvent	)(void);
	short	(*fpGPIMTOnGetEvent)(short nLogicalTaskID);
	short	(*fpGPIWaitEvent   )(long lTimeOut);
	short	(*fpGPIMTWaitEvent)(short nLogicalTaskID, long lTimeOut);
	short 	(*fpGPIGetEventSemaphore   )(					   long lTimeOut);
	short 	(*fpGPIMTGetEventSemaphore)(short nLogicalTaskID, long lTimeOut);
	short 	(*fpGPIReleaseEventSemaphore   )(void);
	short 	(*fpGPIMTReleaseEventSemaphore)(short nLogicalTaskID );
	void *	(*fpGPIMTGetEventQueue)(short nLogicalTaskID);

	/* メモリ管理関連		*/
	short	(*fpGPISetMemorySpace	)(						unsigned char ucMemorySpaceCount, GMemorySpaceInformation *paMemorySpace);
	short	(*fpGPIMTSetMemorySpace)(short nLogicalTaskID, unsigned char ucMemorySpaceCount, GMemorySpaceInformation *paMemorySpace);
	short	(*fpGPIDeleteMemorySpace   )(					   unsigned char ucType, unsigned char ucPlane);
	short	(*fpGPIMTDeleteMemorySpace)(short nLogicalTaskID, unsigned char ucType, unsigned char ucPlane);
	void *	(*fpGPIMemoryAlloc	 )( 					 unsigned char ucType, unsigned char ucPlane, unsigned long ulMemorySpaceSize);
	void *	(*fpGPIMTMemoryAlloc)(short nLogicalTaskID, unsigned char ucType, unsigned char ucPlane, unsigned long ulMemorySpaceSize);
	short	(*fpGPIMemoryFree	)(						unsigned char ucType, unsigned char ucPlane, void* pvFreeMemory);
	short	(*fpGPIMTMemoryFree)(short nLogicalTaskID, unsigned char ucType, unsigned char ucPlane, void *pvFreeMemory);

	/* フォント関連			*/
	short	(*fpGPIInitFont) ( void );
	HGFONT	(*fpGPILoadFont) ( GTCHAR *pszFontName );
	short	(*fpGPISetSize) ( HGFONT hFont, short nWidth, short nHeight );
	short	(*fpGPIGetSize) ( HGFONT hFont, short *nWidth, short *nHeight );
	short	(*fpGPISetFontAttribute) ( HGFONT hFont, GFontAttribute *pgfaAttribute );
	short	(*fpGPIGetFontAttribute) ( HGFONT hFont, GFontAttribute *pgfaAttribute );
	short	(*fpGPISetFontUserAttribute) ( HGFONT hFont, short *pnAttributeArray );
	short	(*fpGPIGetFontUserAttribute) ( HGFONT hFont, short *pnAttributeArray );
	short	(*fpGPIGetFontPattern) ( HGFONT hFont, GFontPattern *pgfpPattern );
	short	(*fpGPIGetFontSizeInfo) ( HGFONT hFont, GFontPattern *pgfsSizeInfo );
	void	(*fpGPIReleaseFont) ( HGFONT hFont );
	void	(*fpGPIQuitFont) ( void );
	void	(*fpGPISetWorkArea) ( char *pcWorkArea, long lBytes);
	short	(*fpGPIGetFontCount) ( void );
	short	(*fpGPIGetFontInformation) ( short nIndex, GFont **pgfFont );
	unsigned long (*fpGPIGetStringLength)( HGDRAW hDraw, GTCHAR *pszString );
	GTCHAR* (*fpGPIGetPrevChar)( HGDRAW hDraw, GTCHAR *pszString, GTCHAR *pszNow );
	GTCHAR* (*fpGPIGetNextChar)( HGDRAW hDraw, GTCHAR *pszString, GTCHAR *pszNow );
	void	(*fpGPIPlotPixelAlpha)( HGDRAW hDraw, HGVRAM hVram, short nX, short nY, GColor gcColor, short nDrawingMode, unsigned char ucAlpha );

	/* カスタマイズ描画関連	*/
/*[NSV800]PLCDataTrace 2008.04.28 >>*/
 	short	(*fpGPIFillRect)(HGDRAW hDraw, HGVRAM hVram, short nX, short nY, short nWidth, short nHeight, GColor gcColor, short nDrawingMode );
 	short	(*fpGPIPlotLine)(HGDRAW hDraw, HGVRAM hVram, short nX1, short nY1, short nX2, short nY2, GColor gcColor, short nDrawingMode );
 	short	(*fpGPIFillPolygon)(HGDRAW hDraw, HGVRAM hVram, GPoly *pgpPolygon, GColor gcColor, short nDrawingMode, GRect pgrClip);
	void	(*fpGPIDrawChar)(HGDRAW hDraw, GFontPattern *pgfpPattern, short x0,short y0, short startcol, short ncols, short startrow, short nrows);
	void	(*fpGPIDrawString)( HGDRAW hDraw, GTCHAR *pszString, short nX, short nY, GRect *pgrBounds );
/*[NSV800]PLCDataTrace 2008.04.28 <<*/
/* 	short	(*fpGPIDrawPixelmap)(HGDRAW hDraw,GRFHeader *pGHeader,unsigned char *pData,short nXoffset, short nYoffset ,short nXmin, short nYmin, short nXmax, short nYmax ); */

	short	(*fpGPILoadImage)( GRFHeader *pGHeaderSrc, GRFHeader **pGHeaderDst, unsigned short usResourceID );
	short	(*fpGPIReleaseImage)( GRFHeader *pGHeader, unsigned short usResourceID );

	/* レイヤ関連			*/
/* 	short	(*fpGPISetLayerParam)(HGDRAW hDraw, HGVRAM hVram, GLayer *pLayer ); */
/* 	short	(*fpGPIGetLayerParam)(HGDRAW hDraw, HGVRAM hVram, GLayer *pLayer ); */

	/* アニメーション関連	*/
	void 	(*fpGPIBitBltTransform) ( HGDRAW hDrawSrc, GBitBltSrc gbSrc, HGDRAW hDrawDest, GBitBltDest gbDest );
	void 	(*fpGPIGetTransformRect) ( GBitBltSrc gbSrc, GBitBltDest gbDest, GRect *ptResultRect );

	/* 複数出力関連			*/
/* 	short	(*fpGPISelectFrameBuffer)( HGDRAW hDraw, HGVRAM hVram, short nBufferNo); */
/* 	short	(*fpGPIGetCurrentFrameBuffer)( HGDRAW hDraw, HGVRAM hVram); */
/* 	short	(*fpGPISetOutputSelect)( HGDRAW hDraw, HGVRAM hVram, short nBaseOutput, unsigned short usUniqueOutput); */

	/* タスク管理			*/
	short	(*fpGPIInitControlTask)(void);
	short	(*fpGPIQuitControlTask)(void);
	short	(*fpGPICreateTask)(short nLogicalTaskID, void *pTaskHandler, void *pArgument);
	short	(*fpGPIDeleteTask)(short nLogicalTaskID);
	short	(*fpGPITaskPreempt)(void);
	int		(*fpGPIGetAllTaskID)(short **pTaskIdTbl);
	short	(*fpGPIGetCurrentTaskID)(void);

	/* 拡張テキストボックス関連	*/
	short	(*fpGPIShowCaret)(HGDRAW hDraw, short nStatus, GColor gcColor, short nX, short nY, short nWidth, short nHeight);
	short	(*fpGPIConvRomaToKana)(GTCHAR *pAlphaChar, GTCHAR **pKanaChar);

	/* GUIデータベース対応 >> */
	/* GUIデータベース関連 */
	short 	(*fpGPIInitDBSemaphore)( void );
	short 	(*fpGPIQuitDBSemaphore)( void );
	short 	(*fpGPIGetDBSemaphore)( long lTimeOut );
	short 	(*fpGPIReleaseDBSemaphore)( void );
	/* GUIデータベース対応 << */
} GPIFunctionTable;

/*****************************************************************************
 * Init and quit process.
 *****************************************************************************/
short	GDInitPlatform( void* pvParameter );
short	GDQuitPlatform( void );	/*  ILC 引数がない場合の宣言修正; */

/*****************************************************************************
 * Function structures.
 *****************************************************************************/
typedef	int	(*funcptr)(void);

/*****************************************************************************
 * Draw environment setting.
 *****************************************************************************/
HGDRAW	GDOpenDrawHandle( short nScreenID, short nType, void *pvParameter );
void	GDCloseDrawHandle( HGDRAW hDraw );
void	GDBeginDraw( HGDRAW hDraw );
void	GDEndDraw( HGDRAW hDraw );
#if  (_USE_FLIP_SCREEN_ != 0)
void	GDFlipScreen( HGDRAW hDraw );
#endif/*_USE_FLIP_SCREEN_*/
void	GDFlushScreen( HGDRAW hDraw, short nX, short nY, short nWidth, short nHeight );
short	GDSetDisplay( HGDRAW hDraw, short nType );
void	GDSetClipRect( HGDRAW hDraw, GRect *pgrClip );
void	GDGetClipRect( HGDRAW hDraw, GRect *pgrClip );
short	GDInceptClipRect( HGDRAW hDraw, GRect *pgrClip, GRect *pgrOld );
void	GDSetDrawingMode( HGDRAW hDraw, short nMode );

void	GDSetLocalMode( HGDRAW hDraw );
void	GDSetVirtualMode( HGDRAW hDraw );
void	GDSetVirtualRect( HGDRAW hDraw, GRect *pgrVirtual );
void	GDOffsetLocalOrigin( HGDRAW hDraw, GPoint *pgptPoint );

void	GDSetPenColor( HGDRAW hDraw, GColor gcPenColor );
void	GDSetPenSize( HGDRAW hDraw, short nX, short nY );
void	GDSetPenDash( HGDRAW hDraw, short nDash );
void	GDSetPenJoin( HGDRAW hDraw, short nJoin );
void	GDDefinePenDash( HGDRAW hDraw, short nPenDash, char *pcDash );
void	GDMoveTo( HGDRAW hDraw, short nX, short nY );

void	GDSetForeColor( HGDRAW hDraw, GColor gcForeColor );
void	GDSetBackColor( HGDRAW hDraw, GColor gcBackColor );
void	GDSetFillColor( HGDRAW hDraw, GColor gcForeColor, GColor gcBackColor );
void	GDSetFillPattern( HGDRAW hDraw, short nFillPattern );
void	GDSetFillAttribute( HGDRAW hDraw, short nFillPattern, GColor gcForeColor, GColor gcBackColor );
void	GDSetBrush( HGDRAW hDraw, GBrush *pBrush );
void	GDDefineFillPattern( HGDRAW hDraw, short nFillPattern, char *pcPattern );

void	GDSetPalette( HGDRAW hDraw, short nStart, short nCount, GColor *pgcColorArray );
void	GDGetPalette( HGDRAW hDraw, short nStart, short nCount, GColor *pgcColorArray );

/*[NSV800]PLCDataTrace 2008.04.28 >>*/
/*void	GDSetGlobalError(unsigned short usErrorCode );*/
/*[NSV800]PLCDataTrace 2008.04.28 <<*/
unsigned short	GDQueryGlobalError( void );	/*  ILC 引数がない場合の宣言修正 */
void GDGetCursorType( HGDRAW hDraw, unsigned char* ucCursorType );  
void GDSetCursorType( HGDRAW hDraw, unsigned char ucCursorType );

/*****************************************************************************
 * Drawing.
 *****************************************************************************/
void	GDSetPixel( HGDRAW hDraw, short nX, short nY );
GColor	GDGetPixel( HGDRAW hDraw, short nX, short nY );

void	GDLineTo( HGDRAW hDraw, short nX, short nY );
void	GDDrawArc( HGDRAW hDraw, GRect *pgrRect, short nStartAngle, short nEndAngle );
void	GDDrawBezier( HGDRAW hDraw, GPoly *pgpPoly );
void	GDDrawSpline( HGDRAW hDraw, GPoly *pgpPoly );

void	GDDrawRect( HGDRAW hDraw, GRect *pgrRect );
void	GDDrawOval( HGDRAW hDraw, GRect *pgrRect );
void	GDDrawPie( HGDRAW hDraw, GRect *pgrRect, short nStartAngle, short nEndAngle );
void 	GDDrawPoly( HGDRAW hDraw, GPoly *pgpPoly );
void	GDDrawRRect( HGDRAW hDraw, GRect *pgrRect, short nX, short nY );
void	GDFill( HGDRAW hDraw, short nX, short nY );

/*****************************************************************************
 * Draw string.
 *****************************************************************************/
short	GDSetFont( HGDRAW hDraw, HGFONT hFont );
HGFONT	GDSetSimpleFont( HGDRAW hDraw, GSimpleFont *pFont );
void	GDDrawString( HGDRAW hDraw, GTCHAR *pszString );
void	GDDrawCaptionString( HGDRAW hDraw, GRect *pBounds, GCaption *pCaption, GTCHAR *pString );
void	GDDrawCaptionStringLineDispMode( HGDRAW hDraw, GRect *pBounds, GCaption *pCaption, GTCHAR *pString );
void	GDDrawCaptionCursorString( HGDRAW hDraw, GRect *pBounds, GCaption *pCaption, GCursor *pCursor, long lCursorPos, GTCHAR *pString );
void	GDDrawCaptionScrollString( HGDRAW hDraw, GRect *pBounds, GCaption *pCaption, GTCHAR *pString, short nStartPos, long lScrollPos );
short	GDGetCharWidth( HGDRAW hDraw, short nCharCode );
short	GDGetCharHeight( HGDRAW hDraw, short nCharCode );
short	GDGetStringWidth( HGDRAW hDraw, GTCHAR *pszString );
GPoint 	GDGetStringSize( HGDRAW hDraw, GTCHAR *pszString );
void	GDSetTextAlign( HGDRAW hDraw, short nTextAlign );
void	GDSetTextMode( HGDRAW hDraw, short nTextMode );
void	GDSetTextLeading( HGDRAW hDraw, unsigned short usLeading );
unsigned short GDGetTextLeading( HGDRAW hDraw ); 
unsigned long GDGetStringLength( HGDRAW hDraw, GTCHAR *pszString );
GTCHAR* GDGetPrevChar( HGDRAW hDraw, GTCHAR *pszString, GTCHAR *pszNow );
GTCHAR* GDGetNextChar( HGDRAW hDraw, GTCHAR *pszString, GTCHAR *pszNow );

short GDSetLayerParam( HGDRAW hDraw, GLayer *pLayer );
short GDGetLayerParam( HGDRAW hDraw, GLayer *pLayer );

void	GDSetOutlineColor( HGDRAW hDraw, GColor gcOutlineColor );
void	GDSetOptionColor( HGDRAW hDraw, GColor gcOptionColor );

/*****************************************************************************
* Cache Text.
*****************************************************************************/
short	GDCreateCacheString( HGDRAW hDraw, GTCHAR *pString, short nDispWidth, GCacheTextManager *gcCacheMng, unsigned short usIsAlloc );
void	GDDrawCacheCaptionScrollString( HGDRAW hDraw, GRect *pBounds, GCaption *pCaption, GTCHAR *pString, short nStartPos, long lScrollPos,GCacheTextManager *gcCacheMng );
void	GDReleaseCacheString( GCacheTextManager *gcCacheMng );
void    GMTDDrawCacheCaptionScrollString( HGDRAW hDraw, GRect *pBounds, GCaption *pCaption, GTCHAR *pString, short nStartPos, long lScrollPoss, GCacheTextManager *gcCacheMng );

/*****************************************************************************
 * Font setting.
 *****************************************************************************/
/* HGFONT	GFLoadFont( char *pszFontName ); */
HGFONT	GFLoadFont( GTCHAR *pszFontName );
short	GFSetSize( HGFONT hFont, short nWidth, short nHeight );
short	GFGetSize( HGFONT hFont, short *nWidth, short *nHeight );
short	GFSetFontAttribute( HGFONT hFont, GFontAttribute *pgfaAttribute );
short	GFGetFontAttribute( HGFONT hFont, GFontAttribute *pgfaAttribute );
short	GFSetFontUserAttribute( HGFONT hFont, short *pnAttributeArray );
short	GFGetFontUserAttribute( HGFONT hFont, short *pnAttributeArray );
void	GFReleaseFont( HGFONT hFont );
short	GFGetFontCount( void );	/*  ILC 引数がない場合の宣言修正 */
short	GFGetFontInformation( short nIndex, GFont **pgfFont );

/*****************************************************************************
 * Shape operations.
 *****************************************************************************/
/* GRect */
void	GRSetRect( GRect *pgrRect, short nX1, short nY1, short nX2, short nY2 );
void	GRGetRect( GRect *pgrRect, short *nX1, short *nY1, short *nX2, short *nY2 );
void	GRDuplicateRect( GRect *pgrSrc, GRect *pgrDest );
void	GRMapRect( GRect *pgrRect, GRect *pgrFrom, GRect *pgrTo );
void	GROffsetRect( GRect *pgrRect, short nDx, short nDy);
short	GRShiftRect( GRect *pgrRect, short nDx, short nDy, GRect *pgrRect1, GRect *pgrRect2);
void	GRResizeRect( GRect *pgrRect, short nDx, short nDy ); 
void	GRUnionRect( GRect *pgrSrc1, GRect *pgrSrc2, GRect *pgrDest );
short	GRInceptRect( GRect *pgrSrc1, GRect *pgrSrc2, GRect *pgrDest );
short	GREqualRect( GRect *pgrSrc1, GRect *pgrSrc2 );
short	GRPointInRect( GPoint *pptPoint, GRect *pgrRect );
void	GRPhysicalToVirtualRect( HGDRAW hDraw, GRect *pgrRect );
void	GRVirtualToPhysicalRect( HGDRAW hDraw, GRect *pgrRect );
short	GRRestRect( GRect *pMain, GRect *pSub, GRect pRest[] );
short	GRCheckRect( GRect *pgrRect );
void	GRMapToScreenRect( HGDRAW hDraw, GRect *pgrRect );
void	GRMapToVirtualRect( HGDRAW hDraw, GRect *pgrRect );
void	GBGetBound( GBound *pgBound, short *pnX, short *pnY, short *pnWidth, short *pnHeight );
void	GBGetRect( GBound *pgBound, short *pnX1, short *pnY1, short *pnX2, short *pnY2 );
void	GBSetBound( GBound *pgBound, short nX, short nY, short nWidth, short nHeight );
void	GBSetRect( GBound *pgBound, short nX1, short nY1, short nX2, short nY2 );

/* GPoint */
void	GPTSetPoint( GPoint *pgptPoint, short nX, short nY );
void	GPTGetPoint( GPoint *pgptPoint, short *nX, short *nY );
void	GPTDuplicatePoint( GPoint *pgptSrc, GPoint *pgptDest );
void	GPTMapPoint( GPoint *pgptPoint, GRect *pgrFrom, GRect *pgrTo );
void	GPTOffsetPoint( GPoint *pgptPoint, short nDx, short nDy);
void	GPTPhysicalToVirtualPoint( HGDRAW hDraw, GPoint *pgptPoint );
void	GPTVirtualToPhysicalPoint( HGDRAW hDraw, GPoint *pgptPoint );
void	GPTMapToScreenPoint( HGDRAW hDraw, GPoint *pgptPoint );
void	GPTMapToVirtualPoint( HGDRAW hDraw, GPoint *pgptPoint );

/* GLine */
void	GLSetLine( GLine *pglLine, short nX1, short nY1, short nX2, short nY2 );
void	GLGetLine( GLine *pglLine, short *nX1, short *nY1, short *nX2, short *nY2 );
void	GLDuplicateLine( GLine *pgptSrc, GLine *pgptDest );
void	GLMapLine( GLine *pgrLine, GRect *pgrFrom, GRect *pgrTo );
void	GLOffsetLine( GLine *pglLine, short nDx, short nDy );
void	GLPhysicalToVirtualLine( HGDRAW hDraw, GLine *pgrLine );
void	GLVirtualToPhysicalLine( HGDRAW hDraw, GLine *pgrLine );

/* GPoly */
void	GPSetPoly( GPoly *pgpPolygon,  short nNumPoints, GPoint *pgptPoints, GRect *pgrBounds );
void	GPGetPoly( GPoly *pgpPolygon,  short *nNumPoints, GPoint **pgptPoints, GRect *pgrBounds );
void	GPDuplicateLine( GPoly *pgpSrc, GPoly *pgpDest );
void	GPMapPoly( GPoly *pgpPolygon, GRect *pgrFrom, GRect *pgrTo );
void	GPOffsetPoly( GPoly *pgpPolygon, short nDx, short nDy );
void	GPPhysicalToVirtualPoly( HGDRAW hDraw, GPoly *pgpPolygon );
void	GPVirtualToPhysicalPoly( HGDRAW hDraw, GPoly *pgpPolygon );

/*****************************************************************************
 * Image operations.
 *****************************************************************************/
short	GDDrawGrf( HGDRAW hDraw, GRFHeader *pGHeader, unsigned char *pData, short nX, short nY, short nWidth, short nHeight );
short	GDDrawGrfZoom( HGDRAW hDraw, GRFHeader *pGHeader, unsigned char *pData, short nX, short nY, short nWidth, short nHeight );
void	GDDrawImage( HGDRAW hDraw, GImage *pImage, short nX, short nY, short nWidth, short nHeight, unsigned short usResourceID );
void	GDDrawImageZoom( HGDRAW hDraw, GImage *pImage, short nX, short nY, short nWidth, short nHeight );

/*****************************************************************************
 * Vram operations.
 *****************************************************************************/
HGVRAM	GDCreateVVram( short nWidth, short nHeight, short nBitPerPixel );
HGVRAM	GDCreateVram( GVram *pVram );
short	GDSetVram( HGDRAW hDraw, short nType, HGVRAM hVVram );
HGVRAM	GDGetVram ( HGDRAW hDraw );
void	GDSetColorMode( HGDRAW hDraw, unsigned char ucColorMode);
unsigned char GDGetColorMode( HGDRAW hDraw );
void	GDSetColorMask( HGDRAW hDraw, unsigned char ucUseColorMask, GColor gcRedMask, GColor gcGreenMask, GColor gcBlueMask );
void	GDGetColorMask( HGDRAW hDraw, unsigned char *pUseColorMask, GColor *pRedMask, GColor *pGreenMask, GColor *pBlueMask );
void 	GDBitBlt( HGDRAW hDraw, HGVRAM hSrc, short nSrcX, short nSrcY, short nWidth, short nHeight, HGVRAM hDest, short nDestX, short nDestY, short nDrawingMode );
void	GDBitBltTransform(	HGDRAW hDrawSrc, GBitBltSrc gbSrc, HGDRAW hDrawDest, GBitBltDest gbDest );
char 	GDGetShift( GColor gcColorMask );
void	GDDeleteVram( HGVRAM hVram );
void	GDReleaseVramHandle ( HGDRAW hDraw, HGVRAM hVram );

/*****************************************************************************
 * Resource operations.
 *****************************************************************************/
GSimpleFont *GRCLoadFont( unsigned short nResourceID );
GImage 		*GRCLoadImage( unsigned short nResourceID );
GTCHAR		*GRCLoadString( unsigned short nResourceID );
/*GBorder 	*GRCLoadBorder( unsigned short nResourceID );*/
GBorder 	*GRCLoadBorder( short nScreen, unsigned short usLayerID, unsigned short nResourceID );
GPaletteHeader *GRCLoadPalette( unsigned short usResourceID );

GSimpleFont *GRCLoadLocaleFont( unsigned char ucLocale, unsigned short nResourceID );
GTCHAR		*GRCLoadLocaleString( unsigned char ucLocale, unsigned short nResourceID );
short			GRCSetLocale( unsigned char ucNewLocale );
unsigned char	GRCGetLocale( void );
GLayer *GRCLoadLayer(short nScreenID, unsigned short usResourceID );
GImage 		*GRCLoadBlendMask( unsigned short nResourceID );
short GRCSetUserBlendMaskCallback(GImage* (*pCallback)(unsigned short nResourceID));
GIncreaseTable *GRCLoadIncreaseTable( unsigned short usResourceID );

HGFONT	GDSetSimpleFontResource( HGDRAW hDraw, unsigned short usResourceID );
void	GDDrawImageResource( HGDRAW hDraw, unsigned short usResourceID, short nX, short nY, short nWidth, short nHeight );
void	GDDrawImageZoomResource( HGDRAW hDraw, unsigned short usResourceID, short nX, short nY, short nWidth, short nHeight );
void	GDDrawStringResource( HGDRAW hDraw, unsigned short usResourceID );
void	GDDrawCaptionStringResource( HGDRAW hDraw, GRect *pBounds, GCaption *pCaption, unsigned short usResourceID );
void	GDDrawRectBorderResource( HGDRAW hDraw, GRect *pBounds, GRect *pInside, short nScreen, unsigned short usLayerID, unsigned short usResourceID, short nStatus );
void	GDDrawOvalBorderResource( HGDRAW hDraw, GRect *pBounds, GRect *pInside, short nScreen, unsigned short usLayerID, unsigned short usResourceID, short nStatus );
void	GDDrawResourceStringID( HGDRAW hDraw, unsigned short usResourceID );

/* ビットマップテキストリソースアクセス関数定義の追加 */
const GNumBitmapData *GRCLoadNumBitmapData( unsigned short usResourceID );
unsigned short GRCLoadNumBitmapImageID( unsigned short usResourceID, GTCHAR gtCharCode );

/*****************************************************************************
 * 3D Effects.
 *****************************************************************************/
void	GDCalcBorderRect( GRect *pBounds, GRect *pInside, GRect *pBorderRect, GBorder *pBorder );
void	GDDrawRectBorder( HGDRAW hDraw, GRect *pBounds, GRect *pInside, GBorder *pBorder, short nStatus );
void	GDDrawOvalBorder( HGDRAW hDraw, GRect *pBounds, GRect *pInside, GBorder *pBorder, short nStatus );

/*****************************************************************************
 * Graphic Effects.
 *****************************************************************************/
void	GDEffectAlpha( HGDRAW hDraw, GRect *pgrRect, unsigned char ucAlpha);
unsigned char *GDEffectBlendMask( HGDRAW hDraw, GRect *pgrRect, unsigned short usMaskID, unsigned char *pucMaskPattern, short nOffsetX, short nOffsetY, short nWidth, short nHeight, unsigned char ucOutOfBoundsEffect );
void GDEffectBlendMaskNoBuffer(HGDRAW hDraw, GRect *pgrRect, unsigned short usMaskID, short nOffsetX, short nOffsetY, short nMaskWidth, short nMaskHeight, unsigned char ucOutOfBoundsEffect);
void GDEffectAlphaGradation( HGDRAW hDraw, GRect *pgrRect, unsigned char ucType, unsigned char ucBgnAlpha, unsigned char ucEndAlpha);
void GDEffectEdgeShade( HGDRAW hDraw, GRect *pgrRect, unsigned short nW, unsigned char ucDirection);
void GDEffectFocusShade( HGDRAW hDraw, GRect *pgrRect, short nW);
void GDEffectTextShade( HGDRAW hDraw, GRect *pgrRect, unsigned char ucPhase, short nW, unsigned char ucDirection, GColor gcShadeColor);
void GDEffectParamInit(GBitBltSrc *gbSrc);
void GDEffectParamSetMove(short nX, short nY, short nWidth, short nHeight);
void GDEffectParamSetStretch(short nWidth, short nHeight);
void GDEffectParamViewChange(short nX, short nY, short nWidth, short nHeight);
void GDEffectParamSetRotate(short nAngle, unsigned char ucCenter);
void GDEffectParamSetSlant(short nHorizonAngle, short nVerticalAngle);
void GDEffectParamSetAlpha(unsigned char ucStatus);
void GDEffectSetAlpha( HGDRAW hDraw, HGVRAM hVram, short nX, short nY, unsigned char ucAlpha );
unsigned char GDEffectGetAlpha( HGDRAW hDraw, HGVRAM hVram, short nX, short nY );
void GDEffectSetBlendAlpha( HGDRAW hDraw, HGVRAM hVram, short nX, short nY, unsigned char ucAlpha );
void GDEffectParamSet(GBitBltSrc *gbSrc, GBitBltDest *gbDest);
void GDEffectParamGet(GBitBltSrc *gbSrc, GBitBltDest *gbDest);
void GDEffectColorMode( HGDRAW hDraw, GRect *pgrRect, unsigned char ucColorMode,
													  unsigned char ucRParam,
													  unsigned char ucGParam,
													  unsigned char ucBParam);

void GDEffectParamSetResize(short nWidth, short nHeight);
void GDGetTransformRect( GBitBltSrc gbSrcParam, GBitBltDest gbDestParam, GRect *ptResultRect );

/*****************************************************************************
 * Multi display output.
 *****************************************************************************/
short GDSelectFrameBuffer(HGDRAW hDraw, short nBufferNo);
short GDGetCurrentFrameBuffer(HGDRAW hDraw);
short GDSetOutputSelect(HGDRAW hDraw,
						short nBaseOutput,
						unsigned short usUniqueOutput);

/*****************************************************************************
 * Memory Management
 *****************************************************************************/
#ifndef GMULTITASK
short	GMSetMemorySpace  (					  unsigned char ucMemorySpaceCount, GMemorySpaceInformation *paMemorySpace);
short	GMDeleteMemorySpace  ( 					 unsigned char ucType, unsigned char ucPlane);
#else /* GMULTITASK */
short	GMMTSetMemorySpace(short nLogicalTaskID, unsigned char ucMemorySpaceCount, GMemorySpaceInformation *paMemorySpace);
short	GMMTDeleteMemorySpace(short nLogicalTaskID, unsigned char ucType, unsigned char ucPlane);
void *	GMMTMemoryAlloc(short nLogicalTaskID, unsigned char ucType, unsigned char ucPlane, unsigned long ulMemorySpaceSize);
short	GMMTMemoryFree(short nLogicalTaskID, unsigned char ucType, unsigned char ucPlane, void *pvFreeMemory);
#endif /* GMULTITASK */
void *	GMMemoryAlloc  (					   unsigned char ucType, unsigned char ucPlane, unsigned long ulMemorySpaceSize);
short	GMMemoryFree  (					  unsigned char ucType, unsigned char ucPlane, void *pvFreeMemory);

/*****************************************************************************
 * Others.
 *****************************************************************************/
unsigned short	GDQueryError( HGDRAW hDraw );

/*****************************************************************************
 * Genifa Platform Interface.
 *****************************************************************************/
void*	GPIGetFunctionAddress( int nType );

short 	GPIInitPlatform( void* pvParameter );
short 	GPIQuitPlatform( void );
HGVRAM 	GPIGetVramHandle( HGDRAW hDraw, short nType );
void 	GPIReleaseVramHandle( HGDRAW hDraw, HGVRAM hVram );
/* void 	GPIPlotPixel( HGDRAW hDraw, HGVRAM hVram, short nX, short nY, GColor gcColor, short nDrawingMode ); */
/*[NSV800]PLCDataTrace 2008.04.28 >>*/
void 	GPIPlotPixelAlpha( HGDRAW hDraw, HGVRAM hVram, short nX, short nY, GColor gcColor, short nDrawingMode, unsigned char ucAlpha );
/*[NSV800]PLCDataTrace 2008.04.28 <<*/
/* void 	GPIPlotPixels( HGDRAW hDraw, HGVRAM hVram, short nX, short nY, GColor gcColor, short nDrawingMode, short nCnt ); */
/* void 	GPIPlotNextPixel( HGDRAW hDraw, HGVRAM hVram ); */
/* void 	GPIMoveBlock( HGDRAW hDraw, HGVRAM hSrc, short nSrcX, short nSrcY, short nWidth, short nHeight, HGVRAM hDest, short nDestX, short nDestY, short nDrawingMode ); */
#if  (_USE_FLIP_SCREEN_ != 0)
/* void	GPIFlipScreen( HGDRAW hDraw ); */
#endif/*_USE_FLIP_SCREEN_*/
/* void	GPIFlushScreen( HGDRAW hDraw, short nX, short nY, short nWidth, short nHeight ); */

/* void	GPISetPalette( HGDRAW hDraw, short nStart, short nCount, GColor *pgcColorArray ); */
/* void	GPIGetPalette( HGDRAW hDraw, short nStart, short nCount, GColor *pgcColorArray ); */

short	GPIInitFont( void );
HGFONT	GPILoadFont( GTCHAR *pszFontName );
short	GPISetSize( HGFONT hFont, short nWidth, short nHeight );
short	GPIGetSize( HGFONT hFont, short *nWidth, short *nHeight );
short	GPISetFontAttribute( HGFONT hFont, GFontAttribute *pgfaAttribute );
short	GPIGetFontAttribute( HGFONT hFont, GFontAttribute *pgfaAttribute );
short	GPISetFontUserAttribute( HGFONT hFont, short *pnAttributeArray );
short	GPIGetFontUserAttribute( HGFONT hFont, short *pnAttributeArray );
short	GPIGetFontPattern( HGFONT hFont, GFontPattern *pgfpPattern );
short	GPIGetFontSizeInfo( HGFONT hFont, GFontPattern *pgspSizeInfo );
void	GPIReleaseFont( HGFONT hFont );
void	GPIQuitFont( void );
void	GPISetWorkArea( char *pcWorkArea, long lBytes);
short	GPIGetFontCount( void );
short	GPIGetFontInformation( short nIndex, GFont **pgfFont );

/* Timer sys.	*/
short	GPIInitTimer( void );
short	GPIQuitTimer( void );
short	GPISetSystemTime( GSystemTime *pSystemTime );
short	GPIGetSystemTime( GSystemTime *pSystemTime );
short	GPIGetTimerSemaphore(long lTimeout);
short	GPIReleaseTimerSemaphore(void);

/* Event sys.	*/
#ifndef GMULTITASK
short	GPIInitEvent(void);
short	GPIQuitEvent(void);
#endif /* GMULTITASK */
void *	GPIGetEventQueue(void);
short	GPIOnSetEvent(void);
short	GPIOnGetEvent(void);
short	GPIWaitEvent(long lTimeout);
short 	GPIGetEventSemaphore(long lTimeout);
short 	GPIReleaseEventSemaphore(void);

/* Event sys. (Multi screen)	*/
#ifdef GMULTITASK
short	GPIMTInitEvent(short nLogicalTaskID);
short	GPIMTQuitEvent(short nLogicalTaskID);
void *	GPIMTGetEventQueue(short nLogicalTaskID);
short	GPIMTOnSetEvent(short nLogicalTaskID);
short	GPIMTOnGetEvent(short nLogicalTaskID);
short	GPIMTWaitEvent(short nLogicalTaskID, long lTimeout);
short 	GPIMTGetEventSemaphore(short nLogicalTaskID, long lTimeout);
short 	GPIMTReleaseEventSemaphore(short nLogicalTaskID);
#endif /* GMULTITASK */

unsigned long GPIGetStringLength( HGDRAW hDraw, GTCHAR *pszString );
GTCHAR* GPIGetPrevChar( HGDRAW hDraw, GTCHAR *pszString, GTCHAR *pszNow );
GTCHAR* GPIGetNextChar( HGDRAW hDraw, GTCHAR *pszString, GTCHAR *pszNow );

/* Memory manage sys.	*/
short	GPISetMemorySpace(unsigned char ucMemorySpaceCount, GMemorySpaceInformation *paMemorySpace);
short	GPIDeleteMemorySpace(unsigned char ucType, unsigned char ucPlane);
void *	GPIMemoryAlloc(unsigned char ucType, unsigned char ucPlane, unsigned long ulMemorySpaceSize);
short	GPIMemoryFree (unsigned char ucType, unsigned char ucPlane, void* pvFreeMemory);

short	GPIMTSetMemorySpace(short nLogicalTaskID, unsigned char ucMemorySpaceCount, GMemorySpaceInformation *paMemorySpace);
short	GPIMTDeleteMemorySpace(short nLogicalTaskID, unsigned char ucType, unsigned char ucPlane);
void *	GPIMTMemoryAlloc(short nLogicalTaskID, unsigned char ucType, unsigned char ucPlane, unsigned long ulMemorySpaceSize);
short	GPIMTMemoryFree(short nLogicalTaskID, unsigned char ucType, unsigned char ucPlane, void* pvFreeMemory);

/* short GPISetLayerParam(HGDRAW hDraw, HGVRAM hVram, GLayer *pLayer ); */
/* short GPIGetLayerParam(HGDRAW hDraw, HGVRAM hVram, GLayer *pLayer ); */

void GPIBitBltTransform( HGDRAW hDrawSrc, GBitBltSrc gbSrc, HGDRAW hDrawDest, GBitBltDest gbDest );
void GPIGetTransformRect( GBitBltSrc gbSrc, GBitBltDest gbDest, GRect *ptResultRect );

short GPILoadImage( GRFHeader *pGHeaderSrc, GRFHeader **pGHeaderDst, unsigned short usResourceID );
short GPIReleaseImage( GRFHeader *pGHeader, unsigned short usResourceID );

/* Ex. drawing sys.	*/
/*[NSV800]PLCDataTrace 2008.04.28 >>*/
short GPIFillRect(HGDRAW hDraw, HGVRAM hVram, short nX, short nY, short nWidth, short nHeight, GColor gcColor, short nDrawingMode );
short GPIPlotLine(HGDRAW hDraw, HGVRAM hVram, short nX1, short nY1, short nX2, short nY2, GColor gcColor, short nDrawingMode );
short GPIFillPolygon(HGDRAW hDraw, HGVRAM hVram, GPoly *pgpPolygon, GColor gcColor, short nDrawingMode, GRect pgrClip);
void	GPIDrawChar( HGDRAW hDraw, GFontPattern *pgfpPattern, short x0,short y0, short startcol, short ncols, short startrow, short nrows);
void	GPIDrawString( HGDRAW hDraw, GTCHAR *pszString, short nX, short nY, GRect *pgrBounds );
short	GPIDrawPixelmap(HGDRAW hDraw,GRFHeader *pGHeader,unsigned char *pData,short nXoffset, short nYoffset ,short nXmin, short nYmin, short nXmax, short nYmax );
/*[NSV800]PLCDataTrace 2008.04.28 <<*/

/* Task manage sys.	*/
short	GPIInitControlTask(void);
short	GPIQuitControlTask(void);
short	GPICreateTask(short nLogicalTaskID, void *pTaskHandler, void *pArgument);
short	GPIDeleteTask(short nLogicalTaskID);
short	GPITaskPreempt(void);
int		GPIGetAllTaskID(short **pTaskIdTbl);
short	GPIGetCurrentTaskID(void);

short GPISelectFrameBuffer(HGDRAW hDraw, HGVRAM hVram, short nBufferNo);
short GPIGetCurrentFrameBuffer(HGDRAW hDraw, HGVRAM hVram);
short GPISetOutputSelect(HGDRAW hDraw, HGVRAM hVram, short nBaseOutput, unsigned short usUniqueOutput);

/* GUIデータベース対応 >> */
short	GPIInitDBSemaphore( void );
short	GPIQuitDBSemaphore( void );
short 	GPIGetDBSemaphore( long lTimeOut );
short 	GPIReleaseDBSemaphore( void );
/* GUIデータベース対応 << */

short	GPIShowCaret(HGDRAW hDraw, short nStatus, GColor gcColor, short nX, short nY, short nWidth, short nHeight);
short	GPIConvRomaToKana(GTCHAR *pAlphaChar, GTCHAR **pKanaChar);

/*
	カレット状態
*/
typedef struct tagGPICaretInfo {
	short	sStatus;	/*  カレットステータス */
	short	sPX;		/*   */
	short	sPY;		/*   */
	short	sDX;		/*   */
	short	sDY;		/*   */
	GColor	gcColor;	/*  */
} GPICaretInfo;

/*
	GPIShowCaret用定義
 */
#define	GPI_CARET_HIDE				0x0000
#define	GPI_CARET_SHOW				0x0001
#define	GPI_CARET_CAPSLOCK_DISABLE	0x0000
#define	GPI_CARET_CAPSLOCK_ENABLE	0x0002
#define	GPI_CARET_INSERT_MODE		0x0000
#define	GPI_CARET_OVERWRITE_MODE	0x0004
#define	GPI_CARET_BLINK_DISABLE		0x0000
#define	GPI_CARET_BLINK_ENABLE		0x0008
#define	GPI_CARET_INP_NORMAL		0x0000
#define	GPI_CARET_INP_ROMA			0x0010

/*
	プロトタイプ宣言
 */
short GDShowCaret(HGDRAW hDraw, short nStatus, GColor gcColor, short nX, short nY, short nWidth, short nHeight);

/* GABORTERROR マクロ */
#ifdef _DEBUG		/* デバッグ版 */
void	GPIAbortError( unsigned short usErrorCode, char *pszFileName, unsigned long ulLine);
	#define GABORTERROR( bFlag, usErrorCode)					\
	if (bFlag) {												\
			GPIAbortError(usErrorCode, __FILE__, __LINE__ );	\
	}
#else				/* リリース版 */
	#define GABORTERROR( bFlag, usErrorCode)	{}
#endif

#define	GMSetMemorySpace_MS(a,b,c)	GMMTSetMemorySpace
#define	GMDeleteMemorySpace_MS		GMMTDeleteMemorySpace
#define	GMMemoryAlloc_MS			GMMTMemoryAlloc
#define	GMMemoryFree_MS				GMMTMemoryFree

#ifdef __cplusplus
};
#endif

/*[NSV800]PLCDataTrace 2008.04.28 >>*/
void	GDSetGlobalError(unsigned short usErrorCode );
/*[NSV800]PLCDataTrace 2008.04.28 <<*/

#endif /* _GENIFA_H_ */

