//************************************************************************
/**
 * @file	LPRstart.h
 * このファイルではRunがプリンタを起動するのに必要な関数が提供されている。
*/
//****************************************************************************
//*ﾊﾞｰｼﾞｮﾝ* 符号 *  変更日  *       変更内容                       *  変更者 *
//****************************************************************************
//* Vx.xx * <xx> * 02/xx/xx * ｲﾝﾀﾌｪｰｽ新規作成                      * HMI石原 *
//****************************************************************************
//* Vx.xx * B    * 02/xx/xx * 動作ｽﾃｰﾀｽ構造体を追加                * HMI石原 *
//****************************************************************************
//* Vx.xx * C    * 04/03/31 * ﾌｧｲﾙへの画面印刷対応                 * HMI石原 *
//****************************************************************************
//* Vx.xx * D    * 04/05/19 * ﾌｧｲﾙへの画面印刷時出力先ﾊﾟｽ切替対応  * HMI石原 *
//****************************************************************************
#ifndef __LPR_START_HEADER_INCLUDED__
#define __LPR_START_HEADER_INCLUDED__

#ifdef _OS9000
#include <MAUI/mauidemo.h>	// for GFX_DEV_ID
#include <MAUI/maui.h>
#endif


//************************************************************************
/// 印刷機能起動要求設定値
#define		LPR_START_UP			0xFF	///< ﾌﾟﾘﾝﾀ機能実行要求あり(該当$SBに立ち上りあり)
#define		LPR_START_DOWN			0x00	///< ﾌﾟﾘﾝﾀ機能実行要求なし(該当$SBに立ち上りなし)

/// 印刷機能実行処理実行結果
#define		LPRTSK_START_SUCCESS	0		///< 印刷機能実行処理正常終了
#define		LPRTSK_START_FALSE		1		///< 印刷機能実行処理異常終了

/// ﾌﾟﾘﾝﾀ稼動状況ﾁｪｯｸ結果
#define		LPRTSK_INACTIVE			0		///< ﾌﾟﾘﾝﾀ非稼動中(印刷機能停止中)
#define		LPRTSK_ACTIVE			1		///< ﾌﾟﾘﾝﾀ稼動中(印刷機能実行中)

#define		LPR_NORMAL				0		// ﾌﾟﾘﾝﾀ正常
#define		LPR_ABNORMAL			1		// ﾌﾟﾘﾝﾀ異常

/// 画面印刷出力先設定値 <C>
#define		LPR_SW_PRINTER			0		///< ﾌﾟﾘﾝﾀ
#define		LPR_SW_FILE				1		///< ﾌｧｲﾙ(CF)

/// 画面ﾌｧｲﾙ出力時出力場所切替指定値 <D>
#define		LPR_SW_LOG				0		///< /at0/log
#define		LPR_SW_CAPTURE			1		///< /at0/log/capture
//************************************************************************
#pragma pack(1)

/// 印刷機能起動要求構造体
typedef struct LPRSTFLGS_STRUCT
{
	unsigned char	start_HardCopy;			///< 画面印刷開始
	unsigned char	stop_HardCopy;			///< 画面印刷停止
	unsigned char	start_TestPrint;		///< ﾌﾟﾘﾝﾀﾃｽﾄﾊﾟﾀｰﾝ印刷
	unsigned char	start_HeadClean;		///< ﾌﾟﾘﾝﾀﾍｯﾄﾞｸﾘｰﾆﾝｸﾞ
	unsigned char	start_StatRead;			///< ﾌﾟﾘﾝﾀｽﾃｰﾀｽ確認
	unsigned char	sw_Copy2File;			///< 画面印刷出力先確認 <C>
	unsigned char	sw_FileSavePath;		///< 画面ﾌｧｲﾙ出力先場所切替 <D>
} LPRSTFLGS, *PLPRSTFLGS;

/// 印刷機能動作ｽﾃｰﾀｽ構造体 <B>
typedef struct LPRSTATUS_STRUCT
{
	unsigned char	busy_PrintOut;			///< ﾌﾟﾘﾝﾀ稼動中
	unsigned char	error_Printer;			///< ｴﾗｰが発生した
} LPRSTATUS, *PLPRSTATUS;

#pragma pack()



//************************************************************************
// 関数プロトタイプ宣言
#ifdef __cplusplus
extern "C" {
#endif

int startLPR_TSK (LPRSTFLGS, GFX_DEV_ID);
int checkLPR_BSY (LPRSTATUS *);

int isLPR_BSY ();
int isLPR_ERR ();

#ifdef __cplusplus
};
#endif

#endif // __LPR_START_HEADER_INCLUDED__
