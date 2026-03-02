/*
 * $(s)
 * ファイル名
 *			gpiex.h
 *
 * 機能
 *			OMSC社専用GPI関数定義
 *
 * 主関数
 *
 * 著作権
 *			Copyright(c) 2006-2007 International Laboratory Corp.
 *
 * 履歴
 *          version   ( 作成/修正日 作成/修正者 )
 *          ---------------------------------------
 *          ver 1.64  ( '07.01.19   原          )
 *				- 新規作成
 *
 */
#ifndef	_GPIEX_H
#define	_GPIEX_H

#include "genifa.h"

/*		ターゲット用追加エラーコード	異常番号		異常内容				*/
#define GERROR_BAD_STOP_TIMER			2004			/* タイマタスク停止異常 */

#define GERROR_BAD_STOP_CYCLE			2013			/* 周期ハンドラ停止異常 */

#define GERROR_BAD_GET_HISR_STACK		6000			/* HISR用スタック領域取得異常 */
#define GERROR_BAD_DELETE_HISR_STACK	6001			/* HISR用スタック領域破棄異常 */
#define GERROR_BAD_CREATE_HISR			6002			/* HISR生成異常 */
#define GERROR_BAD_DELETE_HISR			6003			/* HISR破棄異常 */
#define GERROR_BAD_ACTIVE_HISR			6004			/* HISRアクティブ化異常 */
#define GERROR_BAD_INT_VECTOR_REGIST	6005			/* 割り込みベクタ登録異常 */

/*
	アローポインタ情報
*/
typedef struct tagGPIArrowPointer {
	short	nVisibleSt;			// 表示状態(SD/HD共通)
	short	nArrowSt;			// アローポインタ意匠状態(SD/HD共通)
	GRect	grDispArea_SD;		// 表示領域(SD)
	short	nArwPosX_SD;		// 表示位置X座標(SD)
	short	nArwPosY_SD;		// 表示位置Y座標(SD)
	GRect	grDispArea_HD;		// 表示領域(HD)
	short	nArwPosX_HD;		// 表示位置X座標(HD)
	short	nArwPosY_HD;		// 表示位置Y座標(HD)
} GPIArrowPointer;

/*
	Display Size
 */
#define SD_WIDTH	 800
#define SD_HEIGHT	 600
#define HD_WIDTH	1920
#define HD_HEIGHT	1080

/*
	GPIConvRomaToKana用定義
 */
#define	GPI_R2K_NONE	0	//マッチせず
#define	GPI_R2K_FIRST	1	//1文字マッチ
#define	GPI_R2K_SECOND	2	//2文字マッチ
#define	GPI_R2K_MATCH	3	//マッチ!!

/*
	アローポインタ用表示定義
 */
/* 表示・非表示 */
#define	GPI_ARROW_DISABLE		0	//アローポインタ非表示状態
#define	GPI_ARROW_ENABLE		1	//アローポインタ表示状態

/* アローポインタ意匠番号 */
#define	GPI_ARROW_DIR_LU		0	//左上向きアローポインタ意匠番号
#define	GPI_ARROW_DIR_LB		1	//左下向きアローポインタ意匠番号
#define	GPI_ARROW_DIR_RU		2	//右上向きアローポインタ意匠番号
#define	GPI_ARROW_DIR_RB		3	//右下向きアローポインタ意匠番号

/* アローポインタ移動方向 */
#define	GPI_ARROW_MOVE_LEFT		0	//アローポインタ左移動
#define	GPI_ARROW_MOVE_RIGHT	1	//アローポインタ右移動
#define	GPI_ARROW_MOVE_UP		2	//アローポインタ上移動
#define	GPI_ARROW_MOVE_DOWN		3	//アローポインタ下移動

/* アローポインタ移動量 */
#define	GPI_ARROW_MOVE_SPEED1	0	//アローポインタ移動スピード1
#define	GPI_ARROW_MOVE_SPEED2	1	//アローポインタ移動スピード2
#define	GPI_ARROW_MOVE_SPEED3	2	//アローポインタ移動スピード3
#define	GPI_ARROW_MOVE_SPEED4	3	//アローポインタ移動スピード4

/* インデックスカラー */
#define	GPI_IDX_COLOR_TRANS0	0x0000	//インデックスカラー透過色0
#define	GPI_IDX_COLOR_TRANS1	0x0001	//インデックスカラー透過色1
#define	GPI_IDX_COLOR_WHITE		0x0002	//インデックスカラー白

#ifdef __cplusplus
extern "C" {
#endif

/*
	外部変数
 */
extern GPICaretInfo	tGPICaretInfo[];

/*
	プロトタイプ宣言
 */
short GPISetTurboMode(short nLogicalTaskID, short nMode);
short GPISetSignalPriority(short nLogicalTaskID, short nPriorityData[]);
short GPISetOSDPriority(short nLogicalTaskID, short nPriorityData[]);
short GPISetColorPalette(short nLogicalTaskID, short nPaletteNo, short nColor);
short GPISetSignalOSDPriority(short nScreenID, short nPriorityData[]);
short GPIConvRomaToKana(GTCHAR *pAlphaChar, GTCHAR **pKanaChar);
short GPISetArrowDispField(short nScreenID, GRect grDispArea);
void  GPIGetArrowDispField(short nScreenID, GRect *pgrDispArea);
short GPISetArrowVisibleStatus(short nStatus);
short GPIGetArrowVisibleStatus(void);
short GPISetArrowStatus(short nStatus);
short GPIGetArrowStatus(void);
short GPIMoveArrowPointer(short nDirection, short nMoveSpeed);
void GPIVisibleCaret(void);
void GPIInVisibleCaret(void);

#ifdef __cplusplus
};
#endif

#endif/* _GPIEX_H */

