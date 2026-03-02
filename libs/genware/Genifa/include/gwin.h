#ifndef _GWIN_H_
#define _GWIN_H_

#ifdef __cplusplus
extern "C" {
#endif

#include <genifa.h>
#include <gevent.h>

/* オブジェクト */
#define GOBJECT					0x0000				/* C言語版のみ */
#define GBASEWINDOW				0x0001
/* GUIデータベース対応 >> */
#define GDATABASE				0x0010				/* GUI データベース */
#define GDB_CHGMGR				0x0011				/* GUI DB Change Manager */
/* GUIデータベース対応 << */

/* 管理オブジェクト 0x0100-0x5FFF */
#define GWINDOW_BASE			0x0100
#define GPANEL					GWINDOW_BASE
#define GSCREEN					GWINDOW_BASE+1
#define GFRAME					GWINDOW_BASE+2
#define GSVFRAME				GWINDOW_BASE+3
#define GWINDOW					GWINDOW_BASE+4

/* エフェクト種類 */
#define GFRAMEANIMATION_BASE			0x2000
#define GFRAMEANIMATION					GFRAMEANIMATION_BASE
#define GEFFECT_TYPE_MOVE				GFRAMEANIMATION_BASE + 1	/* 移動							*/
#define GEFFECT_TYPE_RESIZE				GFRAMEANIMATION_BASE + 2	/* サイズ変更					*/
#define GEFFECT_TYPE_CHANGE				GFRAMEANIMATION_BASE + 3	/* ピクチャ状態					*/
#define GEFFECT_TYPE_VISIBLE			GFRAMEANIMATION_BASE + 4	/* 表示・非表示					*/
#define GEFFECT_TYPE_STRETCH			GFRAMEANIMATION_BASE + 5	/* 拡大/縮小					*/
#define GEFFECT_TYPE_VIEWCHANGE			GFRAMEANIMATION_BASE + 6	/* ビューチェンジ				*/
#define GEFFECT_TYPE_ROTATE				GFRAMEANIMATION_BASE + 7	/* 回転							*/
#define GEFFECT_TYPE_SLANT				GFRAMEANIMATION_BASE + 8	/* 傾斜							*/
#define GEFFECT_TYPE_ALPHA				GFRAMEANIMATION_BASE + 9	/* 透明度						*/
#define GEFFECT_TYPE_TEXTALPHA			GFRAMEANIMATION_BASE + 10	/* 文字透明度					*/
#define GEFFECT_TYPE_EDGESHADE			GFRAMEANIMATION_BASE + 11	/* フチぼかし					*/
#define GEFFECT_TYPE_FOCUSSHADE			GFRAMEANIMATION_BASE + 12	/* ピントぼかし					*/
#define GEFFECT_TYPE_TEXTSHADE			GFRAMEANIMATION_BASE + 13	/* 文字ぼかし					*/
#define GEFFECT_TYPE_DRAWINGMODE		GFRAMEANIMATION_BASE + 14	/* 描画モード					*/
#define GEFFECT_TYPE_COLORMODE			GFRAMEANIMATION_BASE + 15	/* カラーモード					*/
#define GEFFECT_TYPE_ALPHAGRADATION		GFRAMEANIMATION_BASE + 16	/* 透明グラデーション			*/
#define GEFFECT_TYPE_BLENDMASK			GFRAMEANIMATION_BASE + 17	/* ブレンドマスク				*/
#define GEFFECT_TYPE_TRANSPARENTCOLOR	GFRAMEANIMATION_BASE + 18	/* 表示/非表示					*/
#define GEFFECT_TYPE_DUMMY				0xFFFF						/* ダミー						*/

/* 管理オブジェクトユーザ使用 0x6000-0x7FFF */
#define GUSERWINDOW_BASE		0x6000

/* コントロールオブジェクト 0x8000-0xBFFF */
#define GCONTROL_BASE			0x8000
#define GCONTROL				GCONTROL_BASE
#define GBASICCONTROL			GCONTROL_BASE+1
#define GBUTTON					GCONTROL_BASE+2
#define GPICTURE				GCONTROL_BASE+3
#define GLABEL					GCONTROL_BASE+4
#define GTEXTBOX				GCONTROL_BASE+5
#define GLIST					GCONTROL_BASE+6
#define GCHECKBOX				GCONTROL_BASE+7
#define GRADIOBUTTON			GCONTROL_BASE+8
#define GSCROLLBAR				GCONTROL_BASE+9
#define GPROGRESSBAR			GCONTROL_BASE+10
#define GACTIVEANIMATION		GCONTROL_BASE+11
#define GANIMATION				GCONTROL_BASE+12
#define GHTMLBROWSER			GCONTROL_BASE+13
#define GSCROLLBAREX			GCONTROL_BASE+14
#define GGRID					GCONTROL_BASE+15
#define GSTATICTEXT				GCONTROL_BASE+16
#define GTEXTBOXEX				GCONTROL_BASE+17
#define GCACHETEXT				GCONTROL_BASE+18
#define GNUMBMP					GCONTROL_BASE+19

/* 図形オブジェクト 0xC000-0xCFFF */
#define GSHAPE_BASE				0xC000
#define GSHAPE					GSHAPE_BASE
#define GSRECT					GSHAPE_BASE+1
#define GSOVAL					GSHAPE_BASE+2
#define GSPIE					GSHAPE_BASE+3
#define GSPOLY					GSHAPE_BASE+4
#define GSRRECT					GSHAPE_BASE+5

/* 線図形オブジェクト 0xD000-0xDFFF */
#define GLINESHAPE_BASE			0xD000
#define GLINESHAPE				GLINESHAPE_BASE
#define GSLINE					GLINESHAPE_BASE+1
#define GSLINES					GLINESHAPE_BASE+2
#define GSARC					GLINESHAPE_BASE+3

/* コントロール・図形オブジェクトユーザ使用 0xE000-0xFFFF */
#define GUSERCONTROL_BASE		0xE000

/* ウィンドウ形状 */
#define GW_STYLE_VISIBLE			0x00000001		/* 表示 			*/
#define GW_STYLE_ENABLE				0x00000002		/* 制御				*/
#define GW_STYLE_CONSUMABLE			0x00000004		/* イベント消費 	*/
#define GW_STYLE_CAPTION			0x00000008		/* キャプション表示	*/
#define GW_STYLE_FOCUS				0x00000010		/* フォーカス		*/
#define GW_STYLE_USERDRAW			0x00000020		/* ユーザ描画		*/
#define	GW_STYLE_FIT_IMAGE			0x00000040		/* イメージフィット	*/
#define GW_STYLE_ADVANCEDANIMATION	0x00000080		/* 高度なアニメーション */

/*  高速描画版処理追加 2003/07/15 >> */
#define GW_STYLE_REDRAW			0x00001000		/* 再描画			*/
#define GW_STYLE_DRAWFORCE		0x00002000		/* 強制再描画		*/
/*  高速描画版処理追加 2003/07/15 << */

#define GW_STYLE_GPIC_IMAGE_POS_LEFT      0x00000000
#define GW_STYLE_GPIC_IMAGE_POS_CENTER_H  0x00010000
#define GW_STYLE_GPIC_IMAGE_POS_RIGHT     0x00020000
#define GW_STYLE_GPIC_IMAGE_POS_TOP       0x00000000
#define GW_STYLE_GPIC_IMAGE_POS_CENTER_V  0x00040000
#define GW_STYLE_GPIC_IMAGE_POS_BOTTOM    0x00080000

#define GW_HPOS_OFFSET 0x00030000
#define GW_VPOS_OFFSET 0x000C0000

#define GSCREEN_USE_PALETTE		0x00010000		/* パレット使用		*/
#define GSCREEN_USE_LAYER		0x00020000		/* レイヤ使用		*/

/* GWINDOWスタイル */
#define GWINDOW_STYLE_TITLEBAR		0x00010000	/* タイトルバー		*/
#define GWINDOW_STYLE_CLOSEBUTTON	0x00020000	/* 終了ボタン		*/
#define GWINDOW_STYLE_EDGE			0x00040000	/* 枠				*/
#define GWINDOW_STYLE_MODAL			0x00080000	/* モーダル			*/

/* 再描画要求	*/
#define GW_REFRESH_BGERASE		1
#define GW_REFRESH_BGNOERASE	2


#define GWINDOW_TITLEBAR_HEIGHT		0x0010
#define GWINDOW_CLOSEBUTTON_WIDTH	0x000E
#define GWINDOW_CLOSEBUTTON_HEIGHT	0x000E
#define GWINDOW_EDGE_SIZE			0x0001

#define GSCREEN_SYSTEM_EXIT			0x0001

/* マウスイベントメッセージ */
#define GM_ONMOUSEMOVE			0x0180
#define GM_ONNCMOUSEMOVE		0x0181
#define GM_ONLBUTTONPRESS		0x0182
#define GM_ONNCLBUTTONPRESS		0x0183
#define GM_ONLBUTTONRELEASE		0x0184
#define GM_ONNCLBUTTONRELEASE	0x0185

/* キーイベントメッセージ */

/* ウィンドウシステムメッセージ */
#define GM_CREATE				0x1000
#define GM_DELETE				0x1001
#define GM_PAINT				0x1002
#define GM_ONDRAW				0x1003
#define GM_ONNCDRAW				0x1004
#define GM_USER					0x1006
#define GM_SETFOCUS				0x1007
#define GM_KILLFOCUS			0x1008
#define GM_IMPORTPROPERTY		0x1009
#define GM_EXPORTPROPERTY		0x100A
#define GM_SETVISIBLE			0x100B
#define GM_GETVISIBLE			0x100C
#define GM_SETENABLE			0x100D
#define GM_GETENABLE			0x100E
#define GM_SETCONSUMABLE		0x100F
#define GM_GETCONSUMABLE		0x1010
#define GM_ADDREFRESHRECT		0x1011
#define GM_GETCLIENTRECT		0x1014
#define GM_CLIENTTOSCREEN		0x1015

#define GM_SHOWPANEL			0x1100
#define GM_SETSTATUS			0x1101
#define GM_ADDCHILD				0x1102
#define GM_DELETECHILD			0x1103
#define GM_DELETEALLCHILDREN	0x1104
#define GM_DRAWCHILDREN			0x1105
#define GM_CREATEINSTANCE		0x1106
#define GM_CREATECHILDREN		0x1107
#define GM_DISPATCHMESSAGE		0x1108
#define GM_ATTACHPANEL			0x1109
#define	GM_DRAWBACKGROUND		0x110A
#define	GM_GETSTATUS			0x110B
#define	GM_CHECKBORDER			0x110C
#define	GM_CHECKSTYLE			0x110D

#define GM_SETTRANSFORMBOUNDS		0x1300
#define GM_GETTRANSFORMBOUNDS		0x1301
#define GM_GETTRANSFORMCLIENTRECT	0x1302

/* コールバックイベントメッセージ */
#define GM_CB_ONCREATE		0x1800
#define GM_CB_ONDELETE		0x1801
#define GM_CB_ONDRAW		0x1802
#define GM_CB_ONMOUSEMOVE	0x1803
#define GM_CB_ONPRESS		0x1804
#define GM_CB_ONRELEASE		0x1805
#define GM_CB_ONCLICK		0x1806
#define GM_CB_ONKEYPRESS	0x1807
#define GM_CB_ONKEYRELEASE	0x1808
#define GM_CB_ONSETFOCUS	0x1809
#define GM_CB_ONKILLFOCUS	0x180A
#define GM_CB_ONTIMER		0x180B
#define GM_CB_ONUSER		0x180C
#define GM_CB_ONSELECTCHANGE		0x180D
#define GM_CB_ONSCROLLFINISH		0x180E
#define GM_CB_ONNEXTFRAME	0x180F
#define GM_CB_ONSTOPFRAME	0x1810
#define GM_CB_ONPRESSINTERVAL	0x1811
#define GM_CB_DUMMY			0x18FF
#define GM_CB_ONABORTCACHE			0x1812
/* GUIデータベース対応 >> */
/* GUIデータベース関連メッセージ */
#define GM_DB_REQUEST_UPDATE	0x1900	/* GUIデータベース更新要求 */
#define GM_DB_NOTIFY_UPDATE		0x1901	/* GUIデータベース更新通知 */
/* GUIデータベース対応 << */

/* GUIシナリオ >> */
#define GM_SCENARIO_EXEC		0x1950	/* GUIシナリオ(非同期)実行要求 */
										/*	lLParam:パネルポインタ(パネル依存しないGUIシナリオでは未使用)	*/
										/*	lUParam:GUIシナリオID(GScript_def.hで定義)						*/
/* GUIシナリオ << */

#define GWINDOW_SEARCH_NON			0
#define GWINDOW_SEARCH_FROM_FIRST	1
#define GWINDOW_SEARCH_FROM_LAST	2

#define GSCREEN_BASE_TIMER_ID		65535
#define GSCREEN_FA_TIMER_ID			65534
#define GBTN_PRESS_INTERBAL_TIMER_ID	65533
#define GBTN_PRESS_INTERVAL_TIMER_ID	65533
#define GSCREEN_BASE_TIMER_INTERVAL	80

/* スクロールバーコールバックイベント */
#define GM_CB_ONSCROLL		0x2000

/* グリッドコントロールコールバックイベント */
#define GM_CB_ONCHANGEACTIVECELL	0x2100
#define GM_CB_ONDRAWCELL			0x2101

/* マウスリリース処理 */
#define GSCREEN_RELEASE_TYPE_NORMAL		0x0000
#define GSCREEN_RELEASE_TYPE_OUTOFROUND	0x0001

/* GBUTTON >> */
/* 状態 */
#define GBTN_STATE_OFF			0x00				/* OFF状態			*/
#define GBTN_STATE_ON			0x01				/* ON状態			*/
#define GBTN_STATE_OFFSELECT	0x04				/* OFF選択状態		*/
#define GBTN_STATE_ONSELECT		0x05				/* ON選択状態		*/

/* 動作 */
#define GBTN_MAX_ACTION			3
#define GBTN_ACT_NOACTION		0x00				/* 動作無し			*/
#define GBTN_ACT_MOMENTARY		0x01				/* モーメンタリ		*/
#define GBTN_ACT_ALTERNATE		0x02				/* オルタネート		*/

/* 表示 */
#define GBTN_MAX_DISPLAY		4
#define	GBTN_DISP_NORMAL		0x00				/* 通常(未使用)		*/
#define	GBTN_DISP_RECT			GBTN_DISP_NORMAL	/* 矩形				*/
#define	GBTN_DISP_IMAGE			0x01				/* 画像				*/
#define GBTN_DISP_VECTOR		0x02				/* ベクタ(未使用)	*/
#define	GBTN_DISP_OVAL			0x03				/* 丸形				*/

/* ボタン意匠切換モード */
#define	GBTN_MODE_NOMAL			0x00		/* 通常						*/
#define	GBTN_MODE_OMIT			0x01		/* ボタン意匠切換省略モード */

#define GBTN_MAX_PICTUREDATA		4
#define GBTN_PICTUREDATA_OFF		0x00			/* OFF状態用		*/
#define GBTN_PICTUREDATA_ON			0x01			/* ON状態用			*/
#define GBTN_PICTUREDATA_FOCUS		0x02			/* FOCUS状態用		*/
#define GBTN_PICTUREDATA_DISABLE	0x03			/* DISABLE状態用	*/

#define GW_STYLE_GBTN_PRESS			0x00010000		/* Press中かどうか */
#define GW_STYLE_GBTN_PRESSINTERVAL	0x00020000		/* 周期コールバック発行状態 */
#define GBTN_NORESAREA_ROUND			0x0000
#define GBTN_NORESAREA_UP				0x0001
#define GBTN_NORESAREA_DOWN				0x0002
#define GBTN_NORESAREA_LEFT				0x0004
#define GBTN_NORESAREA_RIGHT			0x0008

#define PREPRESS_NORESPONSE				0x0002
/* GBUTTON << */

/* GPICTURE >> */
#define GPCTR_MAX_DISPLAY		4
#define GPCTR_DISP_RECT			0x00
#define	GPCTR_DISP_OVAL			0x01
#define	GPCTR_DISP_IMAGE		0x02
#define	GPCTR_DISP_VECTOR		0x03

#define GPCTR_MAX_PICTUREDATA	32

/* GPICTURE << */

/* GTEXTBOX >> */
/* 種類 */
#define GTEXT_MAX_TYPE			6
#define GTEXT_TYPE_STRING		0x00
#define GTEXT_TYPE_SHORT		0x01
#define	GTEXT_TYPE_USHORT		0x02
#define	GTEXT_TYPE_LONG			0x03
#define GTEXT_TYPE_ULONG		0x04
#define GTEXT_TYPE_FLOAT		0x05

/* スタイル */
#define GTEXT_STYLE_COMMA				0x00010000
#define GTEXT_STYLE_REFUSE_NUM			0x00020000
#define GTEXT_STYLE_REFUSE_SML			0x00040000
#define GTEXT_STYLE_REFUSE_CPT			0x00080000
#define GTEXT_STYLE_REFUSE_SYM			0x00100000
#define GTEXT_STYLE_REFUSE_FULL			0x00200000
#define GTEXT_STYLE_CHK_MAX				0x00400000
#define GTEXT_STYLE_CHK_MIN				0x00800000
#define GTEXT_STYLE_PASSWORD			0x01000000

#define GTEXT_ERROR_INVALID_VALUE	0x01
#define GTEXT_ERROR_UNDER_MIN_LIMIT	0x02
#define GTEXT_ERROR_OVER_MAX_LIMIT	0x03
/* GTEXTBOX << */

/* GLIST >> */
#define GLIST_PART_NOTHING		0x00
#define GLIST_PART_LISTSTRING	0x01
#define GLIST_PART_SCROLL		0x02
/* GLIST >> */

/* GSCROLLBAR >> */
#define GSBAR_PART_NOTHING		0x00
#define GSBAR_PART_PREV			0x01
#define GSBAR_PART_NEXT			0x02
#define GSBAR_PART_BAR			0x03
#define GSBAR_PART_P_UP			0x04
#define GSBAR_PART_P_DOWN		0x05
#define GSBAR_ABSPOSITION		0x06
#define GSBAR_TOP				0x07
#define GSBAR_BOTTOM			0x08

#define GSBAR_ARROW_UP			0x00
#define GSBAR_ARROW_DOWN		0x01
#define GSBAR_ARROW_LEFT		0x02
#define GSBAR_ARROW_RIGHT		0x03

/* 表示 */
#define GSBAR_MAX_DISPLAY		2
#define	GSBAR_DISP_NORMAL		0x00				/* 通常	*/
#define	GSBAR_DISP_IMAGE		0x01				/* 画像	*/

/* スクロールバーの方向 */
#define	GSBAR_VERTICAL			0x00				/* 縦スクロールバー	*/
#define	GSBAR_HORIZONTAL		0x01				/* 縦スクロールバー	*/
/* GSCROLLBAR << */

/* GCHECKBOX >> */
#define GCHK_STATE_OFF			0x00
#define GCHK_STATE_ON			0x01
#define GCHK_STATE_OFFSELECT	0x04
#define GCHK_STATE_ONSELECT		0x05

#define GCHK_BOX_SIZE_SMALL		0x00
#define GCHK_BOX_SIZE_LARGE		0x01
/* GCHECKBOX << */

/* GRADIOBUTTON >> */
#define GRADIO_STATE_OFF		0x00
#define GRADIO_STATE_ON			0x01
#define GRADIO_STATE_OFFSELECT	0x04
#define GRADIO_STATE_ONSELECT	0x05

#define GRADIO_BOX_SIZE_SMALL	0x00
#define GRADIO_BOX_SIZE_LARGE	0x01
/* GRADIOBUTTON << */

/* GPROGRESSBAR >> */
/* 最大値/最小値 */
#define GPROG_DEFAULT_MIN		0		/* デフォルト最小値 */
#define GPROG_DEFAULT_MAX		100		/* デフォルト最大値 */

/* 塗潰し方向 */
#define GPROG_DIR_LEFT2RIGHT	0x00	/* 左->右 */
#define GPROG_DIR_RIGHT2LEFT	0x01	/* 右->左 */
#define GPROG_DIR_TOP2BOTTOM	0x02	/* 上->下 */
#define GPROG_DIR_BOTTOM2TOP	0x03	/* 下->上 */

#define GANIMATION_STYLE_AUTOPLAY			0x00010000
#define GANIMATION_STYLE_REPEATPLAY			0x00020000

#define GACTIVEANIMATION_STYLE_AUTOPLAY		0x00010000
#define GACTIVEANIMATION_STYLE_REPEATPLAY	0x00020000
/* GPROGRESSBAR << */

/* GGRID >>*/
#define GGRID_MAX_ROW_NUM		256		/* 最大行数 */
#define GGRID_MAX_COLUMN_NUM	256		/* 最大列数 */
/*  グリッドコントロール機能追加対応 2004.12.17 by Sugaya >> */
#define GGRID_MAX_ROW_HEIGHT	1920	/* 最大行高 */
#define GGRID_MAX_COLUMN_WIDTH	2560	/* 最大列幅 */
/*  グリッドコントロール機能追加対応 2004.12.17 by Sugaya << */
/* GGRID <<*/

/* フォーカス時効果	*/
#define GFOCUS_EFFECT_CHG_COLOR	0x00	/* デザイン変更 		*/
#define GFOCUS_EFFECT_NON		0x01	/* 効果なし 			*/

#define GFOCUS_EFFECT_CURSOR	0x02	/* カーソルあり			*/
#define GFOCUS_EFFECT_TEXT_COLOR	0x03	/* 文字色を変える	*/
#define GFOCUS_EFFECT_BOTH_CHG_COLOR	0x04/* 文字色、背景の両方を変える	*/
/* フォーカス移動方法	*/
#define GFOCUS_TYPE_ID			0x00	/* 指定のIDを持つオブジェクトへ移動	*/
#define GFOCUS_TYPE_PARENT		0x01	/* 管理する親オブジェクトへ移動		*/

#define GSCREEN_EVENT_SEARCH_ACTIVE	0x01
#define GSCREEN_EVENT_SEARCH_ALL	0x02

/* デザイン構造体 */
typedef struct GDesign{
	GBrush gbBrush;						/* 塗潰しブラシ			*/
	unsigned short usImageID;			/* イメージリソースID	*/
}GDesign;

/* デザイン構造体(GDesign)の比較マクロ	*/
#define	GDESIGNCMP(design1, design2) \
	(GBRUSHCMP((design1).gbBrush, (design2).gbBrush) && /* ブラシ	  */\
	 ((design1).usImageID == (design2).usImageID))		/* イメージID */

/* フォーカス移動構造体 */
typedef struct GFocusObject{
	unsigned short usKeyCode;		/* 仮想キーコード			*/
	unsigned short usType;			/* フォーカス移動方法		*/
	unsigned short usID;			/* 移動するオブジェクトのID	*/
}GFocusObject;

/* フォーカス移動構造体 */
typedef struct GFocusInformation{
	unsigned short usCount;
	GFocusObject *pFocusArray;
}GFocusInformation;

/* スクロール */
#define GCSCROLL_SCROLL_DISABLE			0
#define GCSCROLL_SCROLL_ENABLE			1
#define GCSCROLL_SCROLL_OUTOFBOUNDS		2

/* スクロール回数 */
#define GCSCROLL_ONE_SCROLL				0
#define GCSCROLL_REPEAT_SCROLL			1

/* キャプションスクロール構造体 */
typedef struct _GCaptionScrollProperty{
	unsigned char ucScroll;
	unsigned char ucScrollTimes;
	unsigned long ulDelayTime;
	unsigned long ulInterval;
	unsigned short usMovementValue;
	unsigned char ucStartPosition;
}GCaptionScrollProperty;

/* ブリンク */
#define GCBLINK_BLINK_DISABLE			0
#define GCBLINK_BLINK_ENABLE			1

#define GCBLINK_CHANGE_VISIBLE_STRING	0
#define GCBLINK_CHANGE_STRING_COLOR		1
#define GCBLINK_CHANGE_WHOLE_COLOR		2

/* キャプションブリンク構造体 */
typedef struct _GCaptionBlinkProperty{
	unsigned char ucBlink;
	unsigned char ucBlinkType;
	GColor gcBlinkColor;
}GCaptionBlinkProperty;

/* アクティブアニメーション構造体 */
typedef struct GActiveFrame{
	short nFrameNo;
	short nX;
	short nY;
	short nWidth;
	short nHeight;
}GActiveFrame;

/* アニメーション構造体 */
typedef struct GAnimationFrame{
	short nFrameNo;
	short nAnimationFrame;
}GAnimationFrame;

/* グリッド-アクティブセル構造体 */
typedef struct _GGridActiveCellInformation{
	short nPrevRow;
	short nPrevColumn;
	short nCurRow;
	short nCurColumn;
	short nNextRow;
	short nNextColumn;
}GGridActiveCellInformation;

/* #define __GDELETE_PROP_CAPTION__ */
/* #define __GDELETE_PROP_BORDER__ */
/* #define __GDELETE_PROP_SCROLL__ */
/* #define __GDELETE_PROP_BLINK__ */
/* #define __GDELETE_PROP_FOCUS__ */
/* #define __GDELETE_PROP_ENABLE__ */
/* #define __GDELETE_PROP_RANGE__ */
/* #define __GDELETE_PROP_DESIGN__ */

/*プロパティ構造体属性マクロ */
#define GDefPropertyClass( GClassName, GSuperClass )\
typedef struct GClassName GClassName;\
struct GClassName {\
	GSuperClass gscBase;\

#define GDefPropertyEnd\
	};

/* GBaseWindow Export/Import用構造体 */
typedef struct GBaseWindowProperty{
	unsigned short 		usType;			/* オブジェクトの種類 		*/
	unsigned short 		usID;			/* オブジェクトのID			*/
#if		(_USE_MULTI_COORDINATE_ == 0)
	short		 		nX;				/* X座標 					*/
	short  				nY;				/* Y座標 					*/
	short	  			nWidth;			/* 幅 						*/
	short  				nHeight;		/* 高さ 					*/
#else /*(_USE_MULTI_COORDINATE_ == 0)*/
	const GBound		*pgbCoords;		/* 表示位置・サイズ(複数座標)*/
#endif/*(_USE_MULTI_COORDINATE_ == 0)*/
	unsigned long		ulStyle;		/* オブジェクトの形状		*/
	GFocusInformation	*pFocusInfo;	/* フォーカスオブジェクト	*/
#ifndef _DISABLE_GLAYER_
	unsigned short		usLayerID;		/* レイヤ					*/
#endif	/*	_DISABLE_GLAYER_	*/
}GBaseWindowProperty;

/* GPanel Export/Import用構造体 */
GDefPropertyClass( GPanelProperty, GBaseWindowProperty )
	GDesign gdBackGroundDesign;
	long lBlinkOffInterval;
	long lBlinkOnInterval;
GDefPropertyEnd

/* GFrame Export/Import用構造体 */
GDefPropertyClass( GFrameProperty, GPanelProperty )
GDefPropertyEnd

/* GSVFrame Export/Import用構造体 */
GDefPropertyClass( GSVFrameProperty, GFrameProperty )
GDefPropertyEnd

/* GScreen Export/Import用構造体 */
GDefPropertyClass( GScreenProperty, GBaseWindowProperty )
	GDesign gdBackGroundDesign;
	unsigned short usSystemFontID;
	unsigned short usSystemBorderID;
	GColor gcSystemForeColor;
	GColor gcSystemBackColor;
	GColor gcSystemActiveColor;
	GColor gcSystemInactiveColor;
	unsigned short usPaletteColors;
	unsigned short usSystemPaletteID;
#if		(_USE_MULTI_COORDINATE_ != 0)
	short nNumCoordinate;				/* 座標値数(複数座標)		*/
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
#ifndef	_DISABLE_GLAYER_
	unsigned short usMaxLayer;
#endif	/*	_DISABLE_GLAYER_	*/
	unsigned long ulBaseTimerInterval;
	unsigned char ucCursorType;			/*カーソル方向*/
GDefPropertyEnd

/* GFrameAnimationScreen Export/Import用構造体 */
GDefPropertyClass( GFrameAnimationScreenProperty, GScreenProperty )
	unsigned char ucFPS;		/* フレームアニメーション更新		*/
	unsigned char ucReserved1;
	unsigned char ucReserved2;
	unsigned char ucReserved3;
GDefPropertyEnd

/* GWindow Export/Import用構造体 */
GDefPropertyClass( GWindowProperty, GBaseWindowProperty )
	unsigned short usStringID;				/* 文字列					*/
GDefPropertyEnd

/* GControl Export/Import用構造体 */
GDefPropertyClass( GControlProperty, GBaseWindowProperty )
#if		(_USE_OUTPUT_SELECT_ != 0)
	unsigned short usOutputSelect;	/* 出力先選択				*/
									/*	0x0001:出力①			*/
									/*	0x0002:出力②			*/
									/*	0x0004:出力③			*/
									/*	:						*/
#endif/*((_USE_OUTPUT_SELECT_ != 0)*/
GDefPropertyEnd

/* GControl Export/Import用構造体 */
GDefPropertyClass( GBasicControlProperty, GControlProperty )
GDefPropertyEnd

/* GButton Export/Import用構造体 */
GDefPropertyClass( GButtonProperty, GControlProperty )
#ifndef __GDELETE_PROP_CAPTION__
	unsigned short usStringID;		/* 文字列リソースID			*/
	GCaption gcCaption;				/* キャプション				*/
	unsigned short usFontID;		/* フォントリソースID		*/
#endif/*  __GDELETE_PROP_CAPTION__ */
#ifndef __GDELETE_PROP_BORDER__
	unsigned short usBorderID;		/* 立体枠リソースID			*/
#endif/*  __GDELETE_PROP_BORDER__ */
	GDesign gdOnDesign;				/* ON表示デザイン			*/
	GDesign gdOffDesign;			/* OFF表示デザイン			*/
#ifndef __GDELETE_PROP_FOCUS__
	GDesign gdFocusDesign;			/* フォーカス表示デザイン	*/
#endif/*  __GDELETE_PROP_FOCUS__ */
#ifndef __GDELETE_PROP_ENABLE__
	GDesign gdDisableDesign;		/* 無効表示デザイン			*/
#endif/*  __GDELETE_PROP_ENABLE__ */
	unsigned char ucAction;			/* 動作						*/
	unsigned char ucDisplay;		/* 表示						*/
#ifndef __GDELETE_PROP_FOCUS__
	unsigned char ucFocusEffect;	/* フォーカス効果			*/
#endif/*  __GDELETE_PROP_FOCUS__ */
#ifndef __GDELETE_PROP_SCROLL__
	GCaptionScrollProperty gcspProperty;
#endif/*  __GDELETE_PROP_SCROLL__ */
#ifndef __GDELETE_PROP_BLINK__
	GCaptionBlinkProperty gcbpProperty;
#endif/*  __GDELETE_PROP_BLINK__ */
GDefPropertyEnd

/* GPicture Export/Import用構造体 */
GDefPropertyClass( GPictureProperty, GControlProperty )
#ifndef __GDELETE_PROP_CAPTION__
	unsigned short usStringID;		/* 文字列リソースID			*/
	GCaption gcCaption;				/* キャプション				*/
	unsigned short usFontID;		/* フォントリソースID		*/
#endif/*  __GDELETE_PROP_CAPTION__ */
#ifndef __GDELETE_PROP_BORDER__
	unsigned short usBorderID;		/* 立体枠リソースID			*/
#endif/*  __GDELETE_PROP_BORDER__ */
	unsigned char ucDisplay;		/* 表示						*/
	unsigned char ucMaxStatus;		/* 最大状態数				*/
	GDesign *pStatusDesign;			/* 状態表示デザイン			*/
#ifndef __GDELETE_PROP_SCROLL__
	GCaptionScrollProperty gcspProperty;
#endif/*  __GDELETE_PROP_SCROLL__ */
#ifndef __GDELETE_PROP_BLINK__
	GCaptionBlinkProperty gcbpProperty;
#endif/*  __GDELETE_PROP_BLINK__ */
GDefPropertyEnd

typedef union GValue{
	long lValue;
	unsigned long ulValue;
	short nValue;
	unsigned short usValue;
#ifndef PROHIBIT_FLOATING_DECIMAL
	float fValue;
#endif
}GValue;

/* GTextBox Export/Import用構造体 */
GDefPropertyClass( GTextBoxProperty, GControlProperty )
	unsigned short usFormatID;		/* 表示フォーマット			*/
	GCaption gcCaption;				/* キャプション状態			*/
	unsigned short usFontID;		/* フォント					*/
	unsigned short usInputStringID;	/*入力可能文字列ID			*/
#ifndef __GDELETE_PROP_BORDER__
	unsigned short usBorderID;		/* 立体枠					*/
#endif/*  __GDELETE_PROP_BORDER__ */
	GColor gcNormalColor;			/* 通常時塗潰し色			*/
#ifndef __GDELETE_PROP_FOCUS__
	GColor gcFocusColor;			/* フォーカス時塗潰し色		*/
#endif/*  __GDELETE_PROP_FOCUS__ */
#ifndef __GDELETE_PROP_ENABLE__
	GColor gcDisableColor;			/* 無効時塗潰し色			*/
#endif/*  __GDELETE_PROP_ENABLE__ */
	unsigned char ucType;			/* 種類						*/
	unsigned long ulLimitLength;	/* 最大文字数				*/
#ifndef __GDELETE_PROP_RANGE__
/*  2005.02.03 Import時の不具合対応 >> */
	unsigned long ulMaxValue;		/* 最大値					*/
	unsigned long ulMinValue;		/* 最小値					*/
/*  2005.02.03 Import時の不具合対応 << */
#endif/*  __GDELETE_PROP_RANGE__ */
	short nBackGroundPattern;		/* 背景塗り潰し				*/
#ifndef __GDELETE_PROP_FOCUS__
	unsigned char ucFocusEffect;	/* フォーカス効果			*/
#endif/*  __GDELETE_PROP_FOCUS__ */
#ifndef __GDELETE_PROP_SCROLL__
	GCaptionScrollProperty gcspProperty;
#endif/*  __GDELETE_PROP_SCROLL__ */
#ifndef __GDELETE_PROP_BLINK__
	GCaptionBlinkProperty gcbpProperty;
#endif/*  __GDELETE_PROP_BLINK__ */
GDefPropertyEnd

/* GTextBoxEx Export/Import用構造体 */
GDefPropertyClass( GTextBoxExProperty, GTextBoxProperty )
	GColor	gcRomModeColor;		/* ローマ字カーソル色	*/
GDefPropertyEnd

/* GLabel Export/Import用構造体 */
GDefPropertyClass( GLabelProperty, GControlProperty )
	unsigned short usStringID;		/* 文字列リソースID			*/
	GCaption gcCaption;				/* キャプション				*/
	unsigned short usFontID;		/* フォントリソースID		*/
#ifndef __GDELETE_PROP_SCROLL__
	GCaptionScrollProperty gcspProperty;
#endif/*  __GDELETE_PROP_SCROLL__ */
#ifndef __GDELETE_PROP_BLINK__
	GCaptionBlinkProperty gcbpProperty;
#endif/*  __GDELETE_PROP_BLINK__ */
GDefPropertyEnd

/* GList Export/Import用構造体 */
GDefPropertyClass( GListProperty, GControlProperty )
	GCaption gcCaption;				/* キャプション				*/
	unsigned short usFontID;		/* フォントリソースID		*/
#ifndef __GDELETE_PROP_BORDER__
	unsigned short usBorderID;		/* 立体枠リソースID			*/
#endif/*  __GDELETE_PROP_BORDER__ */
	GColor gcNormalColor;			/* 通常背景色				*/
#ifndef __GDELETE_PROP_FOCUS__
	GColor gcFocusColor;			/* フォーカス背景色			*/
#endif/*  __GDELETE_PROP_FOCUS__ */
#ifndef __GDELETE_PROP_ENABLE__
	GColor gcDisableColor;			/* 無効背景色				*/
#endif/*  __GDELETE_PROP_ENABLE__ */
	GColor gcScrollBarColor;		/* スクロールバー色			*/
	GColor gcScrollButtonColor;		/* スクロールボタン色		*/
	GColor gcScrollArrowColor;		/* ボタン矢印色				*/
	unsigned char ucScrollBarWidth;	/* スクロールバー幅			*/
	GColor gcSelectBarColor;		/* 選択バー色				*/
	unsigned short usMaxListLines;	/* 最大行数					*/
GDefPropertyEnd

/* GCheckBox Export/Import用構造体 */
GDefPropertyClass( GCheckBoxProperty, GControlProperty )
#ifndef __GDELETE_PROP_CAPTION__
	unsigned short usStringID;		/* 文字列リソースID			*/
	GCaption gcCaption;				/* キャプション				*/
	unsigned short usFontID;		/* フォントリソースID		*/
#endif/*  __GDELETE_PROP_CAPTION__ */
#ifndef __GDELETE_PROP_FOCUS__
	unsigned char ucFocusEffect;	/* フォーカス効果			*/
	GColor gcFocusColor;			/* フォーカス背景色			*/
#endif/*  __GDELETE_PROP_FOCUS__ */
#ifndef __GDELETE_PROP_ENABLE__
	GColor gcDisableBoxColor;		/* 無効ボックス色			*/
	GColor gcDisableCaptionColor;	/* 無効キャプション文字色	*/
#endif/*  __GDELETE_PROP_ENABLE__ */
	unsigned short usBoxSize;		/* ボックスの大きさ			*/
	unsigned short usBorderID;		/* 立体枠リソースID			*/
	GColor gcBoxColor;				/* ボックス色				*/
#ifndef __GDELETE_PROP_SCROLL__
	GCaptionScrollProperty gcspProperty;
#endif/*  __GDELETE_PROP_SCROLL__ */
#ifndef __GDELETE_PROP_BLINK__
	GCaptionBlinkProperty gcbpProperty;
#endif/*  __GDELETE_PROP_BLINK__ */
GDefPropertyEnd

/* GRadioButton Export/Import用構造体 */
GDefPropertyClass( GRadioButtonProperty, GControlProperty )
#ifndef __GDELETE_PROP_CAPTION__
	unsigned short usStringID;		/* 文字列リソースID			*/
	GCaption gcCaption;				/* キャプション				*/
	unsigned short usFontID;		/* フォントリソースID		*/
#endif/*  __GDELETE_PROP_CAPTION__ */
#ifndef __GDELETE_PROP_FOCUS__
	unsigned char ucFocusEffect;	/* フォーカス効果			*/
	GColor gcFocusColor;			/* フォーカス背景色			*/
#endif/*  __GDELETE_PROP_FOCUS__ */
#ifndef __GDELETE_PROP_ENABLE__
	GColor gcDisableBoxColor;		/* 無効ボックス色			*/
	GColor gcDisableCaptionColor;	/* 無効キャプション文字色	*/
#endif/*  __GDELETE_PROP_ENABLE__ */
	unsigned short usRadioGroup;	/* ラジオグループ番号		*/	
	unsigned short usBoxSize;		/* ボックスの大きさ			*/
	unsigned short usBorderID;		/* 立体枠リソースID			*/
	GColor gcBoxColor;				/* ボックス色				*/
#ifndef __GDELETE_PROP_SCROLL__
	GCaptionScrollProperty gcspProperty;
#endif/*  __GDELETE_PROP_SCROLL__ */
#ifndef __GDELETE_PROP_BLINK__
	GCaptionBlinkProperty gcbpProperty;
#endif/*  __GDELETE_PROP_BLINK__ */
GDefPropertyEnd

/* GScrollBar Export/Import用構造体 */
GDefPropertyClass( GScrollBarProperty, GControlProperty )
#ifndef __GDELETE_PROP_BORDER__
	unsigned short usBorderID;		/* 立体枠リソースID			*/
#endif/*  __GDELETE_PROP_BORDER__ */
	GColor gcScrollButtonColor;		/* スクロールボタン色		*/
	GColor gcScrollBarColor;		/* スクロールバー色			*/
	long lMin;						/* 最小値					*/
	long lMax;						/* 最大値					*/
GDefPropertyEnd

GDefPropertyClass( GProgressBarProperty, GControlProperty )
	GDesign gdBackGroundDesign;		/* 背景デザイン				*/
	GDesign gdBarDesign;			/* バーデザイン				*/
	unsigned char ucDirection;		/* 塗潰し方向				*/
	short nMin;						/* 最小値					*/
	short nMax;						/* 最大値					*/
GDefPropertyEnd

GDefPropertyClass( GActiveAnimationProperty, GControlProperty )
	unsigned short usImageID;
	short nTotalFrame;
	GActiveFrame *pActiveFrame;
GDefPropertyEnd

GDefPropertyClass( GAnimationProperty, GControlProperty )
	unsigned short usAnimationID;
	short nTotalFrame;
	GAnimationFrame *pAnimationFrame;
GDefPropertyEnd

/* GScrollBarEx Export/Import用構造体 */
GDefPropertyClass( GScrollBarExProperty, GScrollBarProperty )
	unsigned char ucDirection;			/* スクロールバーの方向 */
#ifndef __GDELETE_PROP_DESIGN__
	unsigned char ucDispType;			/* 表示タイプ			*/
#endif/*  __GDELETE_PROP_DESIGN__ */
	GColor gcScrollArrowColor;			/* ボタン矢印色			*/
#ifndef __GDELETE_PROP_DESIGN__
	unsigned short usPrevBtnONImgID;	/* ボタン１ON時意匠ID	*/
	unsigned short usPrevBtnOFFImgID;	/* ボタン１OFF時意匠ID	*/
	unsigned short usNextBtnONImgID;	/* ボタン２ON時意匠ID	*/
	unsigned short usNextBtnOFFImgID;	/* ボタン２OFF時意匠ID	*/
#endif/*  __GDELETE_PROP_DESIGN__ */
	GColor gcBackColor;					/* 背景色				*/
	unsigned long ulPageSize;			/* 1ページサイズ		*/
	GColor gcOutLineColor;				/* 外周線の色			*/
GDefPropertyEnd

/* GCGrid Export/Import用構造体 */
GDefPropertyClass( GGridProperty, GControlProperty )
	short nColumn;				/* 列数 */
	short nRow;					/* 行数 */
	short nColumnWidth;			/* 列幅 */
	short nRowHeight;			/* 行高 */
	GBrush gbBrush;				/* 通常時ブラシ */
	GCaption gcCaption;			/* キャプション */
	GBrush gbFocus;				/* フォーカス時ブラシ */
	GColor gcFocusTextColor;	/* フォーカス時文字色 */
	unsigned char ucFocusEffect;/* フォーカス時エフェクト */
	GColor gcPenColor;			/* 枠線色(NO_DRAWで枠線無し) */
	unsigned short usPenSize;	/* 枠線幅 */
	unsigned short usPenDash;	/* 枠線線種 */
	unsigned short usFontID;	/* フォント */
#ifndef __GDELETE_PROP_BORDER__
	unsigned short usBorderID;	/* 周辺枠 */
#endif/* __GDELETE_PROP_BORDER__ */
GDefPropertyEnd

/* GStaticText Export/Import用構造体 */
GDefPropertyClass( GStaticTextProperty, GControlProperty )
	unsigned short usStringID;				/* 文字列リソースID		*/
	GCaption gcCaption;						/* キャプション			*/
	unsigned short usFontID;				/* フォントリソースID	*/
#ifndef __GDELETE_PROP_BORDER__
	unsigned short usBorderID;				/* 立体枠リソースID		*/
#endif/*  __GDELETE_PROP_BORDER__ */
	short nBackGroundPattern;				/* 背景塗り潰し			*/
	GColor gcBackColor;						/* 塗潰し色				*/
	unsigned char ucLineDisplayMode;		/* 折返しフラグ			*/
	unsigned short usLeading;				/* 行間ピッチ			*/
	unsigned char ucReserved1;				/* 予約領域1			*/
	unsigned char ucReserved2;				/* 予約領域2			*/
#ifndef __GDELETE_PROP_SCROLL__
	GCaptionScrollProperty gcspProperty;	/* スクロール			*/
#endif/*  __GDELETE_PROP_SCROLL__ */
#ifndef __GDELETE_PROP_BLINK__
	GCaptionBlinkProperty gcbpProperty;		/* ブリンク				*/
#endif/*  __GDELETE_PROP_BLINK__ */
GDefPropertyEnd

/* GNumbmp Export/Import用構造体 */
GDefPropertyClass( GNumBmpProperty, GControlProperty )
unsigned short usNumBitmapID;	/* ビットマップテキストリソースID	*/
unsigned short usDigit;			/* 桁数							*/
GDefPropertyEnd

/*****************************************************************************
* Cache Text structure and defines.
*****************************************************************************/
/* GCacheText Export/Import 用構造体 */
GDefPropertyClass(GCacheTextProperty, GControlProperty )
unsigned long ulCacheType; /* キャッシュ方式 */
unsigned long ulLimitLength; /*最大文字数 */
unsigned short usStringID; /* 文字列リソースID */
GColor gcColor; /* 文字色 */
unsigned short usFontID; /* フォントリソースID */
#ifndef __GDELETE_PROP_SCROLL__
GCaptionScrollProperty gcspProperty; /* スクロール */
#endif// __GDELETE_PROP_SCROLL__
#ifndef __GDELETE_PROP_BLINK__
GCaptionBlinkProperty gcbpProperty; /* ブリンク */
#endif// __GDELETE_PROP_BLINK__
GDefPropertyEnd

/* GLineShape Export/Import用構造体 */
GDefPropertyClass( GLineShapeProperty, GBaseWindowProperty )
#if		(_USE_OUTPUT_SELECT_ != 0)
	unsigned short usOutputSelect;	/* 出力先選択			*/
									/*	0x0001:出力①		*/
									/*	0x0002:出力②		*/
									/*	0x0004:出力③		*/
									/*	:					*/
#endif/*((_USE_OUTPUT_SELECT_ != 0)*/
	GColor gcPenColor;				/* 線色					*/
	unsigned short usPenSize;		/* 線幅					*/
	unsigned short usPenDash;		/* 線種					*/
GDefPropertyEnd

/* GSLine Export/Import用構造体 */
GDefPropertyClass( GSLineProperty, GLineShapeProperty )
	GLine glLine;					/* 直線座標				*/
GDefPropertyEnd

/* GSLines Export/Import用構造体 */
GDefPropertyClass( GSLinesProperty, GLineShapeProperty )
	GPoly gpPoly;					/* 連続直線の座標		*/
GDefPropertyEnd

/* GSArc Export/Import用構造体 */
GDefPropertyClass( GSArcProperty, GLineShapeProperty )
	short nStartAngle;				/* 始点角度				*/
	short nEndAngle;				/* 終点角度				*/
GDefPropertyEnd

/* GShape Export/Import用構造体 */
GDefPropertyClass( GShapeProperty, GBaseWindowProperty )
#if		(_USE_OUTPUT_SELECT_ != 0)
	unsigned short usOutputSelect;	/* 出力先選択			*/
									/*	0x0001:出力①		*/
									/*	0x0002:出力②		*/
									/*	0x0004:出力③		*/
									/*	:					*/
#endif/*((_USE_OUTPUT_SELECT_ != 0)*/
	GColor gcPenColor;				/* 線色					*/
	unsigned short usPenSize;		/* 線幅					*/
	unsigned short usPenDash;		/* 線種					*/
	GBrush gbFillBrush;				/* 塗潰しブラシ			*/
GDefPropertyEnd

/* GSRect Export/Import用構造体 */
GDefPropertyClass( GSRectProperty, GShapeProperty )
GDefPropertyEnd

/* GSOval Export/Import用構造体 */
GDefPropertyClass( GSOvalProperty, GShapeProperty )
GDefPropertyEnd

/* GSPoly Export/Import用構造体 */
GDefPropertyClass( GSPolyProperty, GShapeProperty )
	GPoly gpPoly;					/* 多角形				*/
GDefPropertyEnd

/* GSPie Export/Import用構造体 */
GDefPropertyClass( GSPieProperty, GShapeProperty )
	short nStartAngle;				/* 始点角度				*/
	short nEndAngle;				/* 終点角度				*/
GDefPropertyEnd

/* GSRect Export/Import用構造体 */
GDefPropertyClass( GSRRectProperty, GShapeProperty )
	short nRoundX;
	short nRoundY;
GDefPropertyEnd

/*
 *	短縮した定義の説明
 *	FRAMEANIMATION -> FA
 */

/* 移動エフェクト情報 */
typedef struct _GEffectMoveProperty{	
	short nX;					/* 移動エフェクトのX座標			*/
	short nY;					/* 移動エフェクトのY座標			*/
}GEffectMoveProperty;

/* サイズエフェクト情報 */
typedef struct _GEffectResizeProperty{	
	short nW;					/* サイズエフェクトの幅				*/
	short nH;					/* サイズエフェクトの高さ			*/
}GEffectResizeProperty;

/* ピクチャ状態エフェクト情報 */
typedef struct _GEffectChangeProperty{	
	unsigned char ucStatus;		/* ピクチャ状態						*/
	unsigned char ucReserve1;	/* 予約領域1						*/
	unsigned char ucReserve2;	/* 予約領域2						*/
	unsigned char ucReserve3;	/* 予約領域3						*/
}GEffectChangeProperty;

/* エフェクトのタイプ*/
#define EFFECT_TYPE_FRONT -1
#define EFFECT_TYPE_STRETCH 0
#define EFFECT_TYPE_RESIZE 1

/* 拡大縮小エフェクト情報 */
typedef struct _GEffectStretchProperty{
	short nWidth;	/* 拡大縮小エフェクトの幅			*/
	short nHeight;	/* 拡大縮小エフェクトの高さ			*/
}GEffectStretchProperty;

/* ビューチェンジエフェクト情報 */
typedef struct _GEffectViewChangeProperty{
	short nX;					/* ビューチェンジ対象矩形X座標		*/
	short nY;					/* ビューチェンジ対象矩形Y座標		*/
	short nWidth;				/* ビューチェンジ対象矩形幅			*/
	short nHeight;				/* ビューチェンジ対象矩形高さ		*/
}GEffectViewChangeProperty;

/* 原点位置 */
#define GEFFECT_ROTATE_CENTER_CENTER		0				/* 中央原点		*/
#define GEFFECT_ROTATE_CENTER_LEFTTOP		1				/* 左上原点		*/
#define GEFFECT_ROTATE_CENTER_RIGHTTOP		2				/* 右上原点		*/
#define GEFFECT_ROTATE_CENTER_LEFTBOTTOM	3				/* 左下原点		*/
#define GEFFECT_ROTATE_CENTER_RIGHTBOTTOM	4				/* 右下原点		*/

/* 回転エフェクト情報 */
typedef struct _GEffectRotateProperty{
	short nAngle;						/* 回転エフェクトの角度				*/
	unsigned char ucCenter;				/* 回転エフェクトの中心				*/
	unsigned char ucReserve1;			/* 予約領域							*/
}GEffectRotateProperty;

/* 傾斜エフェクト情報 */
typedef struct _GEffectSlantProperty{
	short nHorizontalAngle;				/* 傾斜エフェクトの水平角度			*/
	short nVerticalAngle;				/* 傾斜エフェクトの垂直角度			*/
}GEffectSlantProperty;

/* 透明度エフェクト情報 */
typedef struct _GEffectAlphaProperty{
	unsigned char ucAlpha;				/* 透明度エフェクトの透明度			*/
	unsigned char ucReserve1;			/* 予約領域1						*/
	unsigned char ucReserve2;			/* 予約領域2						*/
	unsigned char ucReserve3;			/* 予約領域3						*/
}GEffectAlphaProperty;

/* 文字透明度エフェクト情報 */
typedef struct _GEffectTextAlphaProperty{
	unsigned char ucAlpha;				/* 透明度エフェクトの文字またはバーの透明度	*/
	unsigned char ucReserve1;			/* 予約領域1								*/
	unsigned char ucReserve2;			/* 予約領域2								*/
	unsigned char ucReserve3;			/* 予約領域3								*/
}GEffectTextAlphaProperty;

/* ぼかす方向 */
#define GEFFECT_SHADE_DIRECTION_ALL					0	/* 四方				*/
#define GEFFECT_SHADE_DIRECTION_UP_AND_DOWN			1	/* 横				*/
#define GEFFECT_SHADE_DIRECTION_LEFT_AND_RIGHT		2	/* 横				*/

/* フチぼかしエフェクト情報 */
typedef struct _GEffectEdgeShadeProperty{
	unsigned char ucWidth;				/* フチぼかしエフェクトの幅			*/
	unsigned char ucDirection;			/* フチぼかしエフェクトの適用方向	*/
	unsigned char ucReserve1;			/* 予約領域1						*/
	unsigned char ucReserve2;			/* 予約領域2						*/
}GEffectEdgeShadeProperty;

/* ピントぼかしエフェクト情報 */
typedef struct _GEffectFocusShadeProperty{
	unsigned char ucWidth;				/* ピントぼかしエフェクトの幅		*/
	unsigned char ucReserve1;			/* 予約領域1						*/
	unsigned char ucReserve2;			/* 予約領域2						*/
	unsigned char ucReserve3;			/* 予約領域3						*/
}GEffectFocusShadeProperty;

/* 文字ぼかしエフェクト情報 */
typedef struct _GEffectTextShadeProperty{
	unsigned char ucWidth;				/* 文字ぼかしエフェクトの幅			*/
	unsigned char ucDirection;			/* 文字ぼかしエフェクトの方向		*/
	unsigned char ucReserve1;			/* 予約領域1						*/
	unsigned char ucReserve2;			/* 予約領域2						*/
	GColor gcShadeColor;				/* 文字ぼかしエフェクトのぼかし色	*/
}GEffectTextShadeProperty;

/* 描画モードエフェクト情報 */
typedef struct _GEffectDrawingModeProperty{
	unsigned char ucDrawingMode;		/* 描画モードエフェクトの種別		*/
	unsigned char ucReserve1;			/* 予約領域1						*/
	unsigned char ucReserve2;			/* 予約領域2						*/
	unsigned char ucReserve3;			/* 予約領域3						*/
}GEffectDrawingModeProperty;

/* カラーモード */
#define GEFFECT_COLORMODE_NORMAL		0	/* 通常							*/
#define GEFFECT_COLORMODE_GRAYSCALE		1	/* グレースケール				*/
#define GEFFECT_COLORMODE_PARAM			2	/* パラメータ指定				*/

/* カラーモードエフェクト情報 */
typedef struct _GEffectColorModeProperty{
	unsigned char ucColorMode;			/* カラーモードエフェクトの種別 	*/
	unsigned char ucRParam;				/* 赤用パラメータ					*/
	unsigned char ucGParam;				/* 緑用パラメータ					*/
	unsigned char ucBParam;				/* 青用パラメータ					*/
}GEffectColorModeProperty;

/* グラデーション種類 */
#define GEFFECT_GRADATION_T_TO_B		0	/* 上から下						*/
#define GEFFECT_GRADATION_B_TO_T		1	/* 下から上						*/
#define GEFFECT_GRADATION_TAB_TO_C		2	/* 上と下から中央				*/
#define GEFFECT_GRADATION_C_TO_TAB		3	/* 中央から上と下				*/
#define GEFFECT_GRADATION_L_TO_R		4	/* 左から右						*/
#define GEFFECT_GRADATION_R_TO_L		5	/* 右から左						*/
#define GEFFECT_GRADATION_LAR_TO_C		6	/* 左と右から中央				*/
#define GEFFECT_GRADATION_C_TO_LAR		7	/* 中央から左と右				*/
#define GEFFECT_GRADATION_LT_TO_RB		8	/* 左上から右下					*/
#define GEFFECT_GRADATION_RB_TO_LT		9	/* 右下から左上					*/
#define GEFFECT_GRADATION_LTARB_TO_C	10	/* 左上と右下から中央			*/
#define GEFFECT_GRADATION_C_TO_LTARB	11	/* 中央から左上と右下			*/
#define GEFFECT_GRADATION_RT_TO_LB		12	/* 右上から左下					*/
#define GEFFECT_GRADATION_LB_TO_RT		13	/* 左下から右上					*/
#define GEFFECT_GRADATION_RTALB_TO_C	14	/* 右上と左下から中央			*/
#define GEFFECT_GRADATION_C_TO_RTALB	15	/* 中央から右上と左下			*/
#define GEFFECT_GRADATION_LT_TO_ALL		16	/* 左上から四方へ				*/
#define GEFFECT_GRADATION_RT_TO_ALL		17	/* 右上から四方へ				*/
#define GEFFECT_GRADATION_LB_TO_ALL		18	/* 左下から四方へ				*/
#define GEFFECT_GRADATION_RB_TO_ALL		19	/* 右下から四方へ				*/
#define GEFFECT_GRADATION_C_TO_ALL		20	/* 右下から四方へ				*/
#define GEFFECT_GRADATION_ALL_TO_C		21	/* 右下から四方へ				*/

/* 透明グラデーションエフェクト情報 */
typedef struct _GEffectAlphaGradationProperty{
	unsigned char ucType;				/* 透明グラデーションエフェクトの種類		*/
	unsigned char ucStartAlpha;			/* 透明グラデーションエフェクトの始点α値	*/
	unsigned char ucEndAlpha;			/* 透明グラデーションエフェクトの終点α値	*/
	unsigned char ucReserve1;			/* 予約領域1								*/
}GEffectAlphaGradationProperty;

/* ブレンドマスクエフェクト情報 */
typedef struct _GEffectBlendMaskProperty{
	unsigned short usMaskID;			/* ブレンドマスクID					*/
	short nOffsetX;						/* X座標オフセット					*/
	short nOffsetY;						/* Y座標オフセット					*/
	short nWidth;						/* マスクの表示幅					*/
	short nHeight;						/* マスクの表示高さ					*/
	unsigned char ucOutOfBoundsEffect;	/* マスク領域外の表示状態			*/
	unsigned char ucReserve1;			/* 予約領域1						*/
}GEffectBlendMaskProperty;

/* 表示/非表示エフェクト情報 */
typedef struct _GEffectVisibleProperty{
	unsigned char ucVisible;			/* 表示/非表示						*/
	unsigned char ucReserve1;			/* 予約領域1						*/
	unsigned char ucReserve2;			/* 予約領域2						*/
	unsigned char ucReserve3;			/* 予約領域3						*/
}GEffectVisibleProperty;

/* 透過色エフェクト情報 */
typedef struct _GEffectTransparentColorProperty{
	GColor gcTransparentColor;			/* 透過色							*/
}GEffectTransparentColorProperty;

/* エフェクトビット */
#define GEFFECT_STYLE_MOVE				0x00000001				/* 移動エフェクトビット						*/
#define GEFFECT_STYLE_RESIZE			0x00000002				/* サイズ変更ビット							*/
#define GEFFECT_STYLE_CHANGE			0x00000004				/* ピクチャ状態ビット						*/
#define GEFFECT_STYLE_VISIBLE			0x00000008				/* 表示・非表示ビット						*/
#define GEFFECT_STYLE_STRETCH			0x00000010				/* 拡大縮小エフェクトビット					*/
#define GEFFECT_STYLE_VIEWCHANGE		0x00000020				/* ビューチェンジエフェクトビット			*/
#define GEFFECT_STYLE_ROTATE			0x00000040				/* 回転エフェクトビット						*/
#define GEFFECT_STYLE_SLANT				0x00000080				/* 傾斜エフェクトビット						*/
#define GEFFECT_STYLE_ALPHA				0x00000100				/* 透明度エフェクトビット					*/
#define GEFFECT_STYLE_TEXTALPHA			0x00000200				/* 文字透明度エフェクトビット				*/
#define GEFFECT_STYLE_EDGESHADE			0x00000400				/* フチぼかしエフェクトビット				*/
#define GEFFECT_STYLE_FOCUSSHADE		0x00000800				/* ピントぼかしエフェクトビット				*/
#define GEFFECT_STYLE_TEXTSHADE			0x00001000				/* 文字ぼかしエフェクトビット				*/
#define GEFFECT_STYLE_DRAWINGMODE		0x00002000				/* 描画モードエフェクトビット				*/
#define GEFFECT_STYLE_COLORMODE			0x00008000				/* カラーモードエフェクトビット				*/
#define GEFFECT_STYLE_ALPHAGRADATION	0x00010000				/* 透明グラデーションエフェクトビット		*/
#define GEFFECT_STYLE_BLENDMASK			0x00020000				/* ブレンドマスクエフェクトビット			*/
#define GEFFECT_STYLE_TRANSPARENTCOLOR	0x00040000				/* 透過色エフェクトビット					*/

/* キーフレームプロパティ */
typedef struct _GKeyFrameProperty{
	unsigned long ulFrameNo;			/* フレーム番号						*/
	unsigned char ucFrameType;			/* フレーム種類						*/
	unsigned char ucStyle;				/* スタイル(補間有無)				*/
	unsigned short usInterpolationID;	/* 補間リソースID					*/
	unsigned long ulEnableEffect;		/* フレームでのエフェクト有効状態	*/
	unsigned long ulExistenceEffect;	/* エフェクト情報有無フラグ			*/
	unsigned long ulInterpolationEffect;	/* 透明度補間有無フラグ*/
}GKeyFrameProperty;

/* エフェクト情報管理プロパティ	*/
typedef struct _GEffectProperty{								
	unsigned short usType;				/* エフェクト種類					*/
	unsigned char ucReserve1;			/* 予約領域1						*/
	unsigned char ucReserve2;			/* 予約領域2						*/
	unsigned long ulArrayNum;			/* 配列数							*/
	const void* pvEffect;				/* エフェクト配列実体				*/
}GEffectProperty;

/* フレームアニメーション 形状 */
#define GFA_STYLE_AUTOPLAY				0x01	/* 自動再生						*/
#define GFA_STYLE_INTERPOLATION			0x02	/* 補間							*/
#define GFA_STYLE_ADVANCED_ANIMATION	0x04	/* 高度なアニメーション			*/

/* フレームアニメーション 繰り返し方法 */
#define GFA_REPEAT_TYPE_ONETIME			0x00	/* 1回のみ再生					*/
#define GFA_REPEAT_TYPE_TIMES			0x01	/* 回数指定						*/
#define GFA_REPEAT_TYPE_ENDLESS			0x02	/* 繰り返し						*/

/* フレーム種類	*/
#define GFA_FRAME_TYPE_KEYFRAME			0	/* キーフレーム					*/
#define GFA_FRAME_TYPE_INITIAL			1	/* 初期フレーム					*/
#define GFA_FRAME_TYPE_LAST				2	/* 最終フレーム					*/
#define GFA_FRAME_TYPE_STOP				3	/* 動作停止フレーム				*/

/* フレームアニメーション動作状態 */
#define GFA_STATUS_STOP					0	/* 停止							*/
#define GFA_STATUS_RUN					1	/* 再生							*/
#define GFA_STATUS_PAUSE				2	/* 一時停止状態					*/
#define GFA_STATUS_END					3	/* 再生終了状態 */

/* フレームアニメーションAPI戻り値定義 */
#define GFA_RESULT_INIT					2	/* 初期状態 */
#define GFA_RESULT_PLAY					3	/* 再生状態 */
#define GFA_RESULT_STOP					4	/* 停止状態 */
#define GFA_RESULT_END					5	/* 終了状態 */
#define GFA_RESULT_SYNC					6	/* 同期状態 */
#define GFA_RESULT_ASYNC				7	/* 非同期状態 */

/* フレームアニメーション対象識別 */
#define GFA_OBJECT_TYPE_CONTROL			1	/* コントロール					*/
#define GFA_OBJECT_TYPE_WINDOW			2	/* ウィンドウ					*/

/* フレームアニメーション処理優先度識別 */
#define GFA_PRIORITY_FRAME				1	/* コマ数優先					*/
#define GFA_PRIORITY_TIME				2	/* 時間優先						*/

/* フレーム更新結果 */
#define GFA_UPDATE_NORMAL				1	/* 通常 */
#define GFA_UPDATE_REPEAT				2	/* 繰り返しあり */
#define GFA_UPDATE_KEYFRAME				4	/* キーフレーム */
#define GFA_UPDATE_END					8	/* 再生終了 */

/* フレームアニメーションプロパティ */
typedef struct _GFrameAnimationProperty{
	unsigned short usID;				/* コントロール・図形ID				*/
	unsigned char ucStyle;				/* スタイル(自動再生・補間有無)		*/
	unsigned char ucRepeatType;			/* 繰り返し方法						*/
	unsigned char ucRepeatTimes;		/* フレームアニメーション再生回数	*/
	unsigned char ucEffectNum;			/* エフェクト個数					*/
	unsigned char ucObjectType;			/* アニメーション対象識別			*/
	unsigned char ucReserve2;			/* 予約領域2						*/
	unsigned long ulKeyFrameNum;		/* キーフレーム個数					*/
	const GKeyFrameProperty *pKeyFrame;	/* キーフレーム情報					*/
	unsigned long ulEnableEffect;		/* 有効エフェクト					*/
	const GEffectProperty *pvEffect;	/* エフェクト情報					*/
}GFrameAnimationProperty;

/* フレームアニメーションセットプロパティ */
typedef struct _GFrameAnimationSetProperty{
	unsigned short usID;					/* フレームアニメーションID			*/
	unsigned char ucPriority;				/* 処理時間優先／コマ数優先			*/
	unsigned char ucReserve1;				/* 予約領域1						*/
    const GFrameAnimationProperty *pgfaProperty;    /* フレームアニメーションプロパティ */
}GFrameAnimationSetProperty;

/*  誤記対策 */
#define CalcClinetRect			CalcClientRect
#define IsCaptionOutOuBounds	IsCaptionOutOfBounds	/*  ILC修正 */

#ifdef __cplusplus
};
#endif

#endif /* _GWIN_H_ */
