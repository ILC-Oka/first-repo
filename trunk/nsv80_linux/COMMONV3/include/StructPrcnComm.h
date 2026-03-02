// ==========================================================================
// @(h) StructPrcnComm.h 			ver 01.00 ( 1999.11.30 上原　智良 )

// @(s)
// プロコン機能用ヘッダー
// 本ファイルはプロコン画面で使用する
// 構造体に関するヘッダーファイルである。
//
// ==========================================================================

#ifndef _STRUCTPRCNCOMM_H_INC
#define _STRUCTPRCNCOMM_H_INC 1

#include	<tchar.h>

#include	"pnlcomm.h"					// INTACORE 共通インクルードヘッダ


// ==========================================================================
//	ユーザー定数定義
// ==========================================================================

#define PCN_CMD_MODE		0x90		// モード変更コマンド
#define PCN_CMD_KON			0x91		// キーONコマンド
#define PCN_CMD_KOFF		0x92		// キーOFFコマンド
#define PCN_CMD_BZR			0x93		// ブザー出力コマンド
#define PCN_CMD_LCD			0x94		// LCD表示コマンド

#define PCN_MDDT_RUN		0x06		// モード切替キー（RUN）
#define PCN_MDDT_MON		0x05		// モード切替キー（MONITOR）
#define PCN_MDDT_PRG		0x03		// モード切替キー（PROGRAM）
#define PCN_KYDT_FUN		0x3d		// FUN キー
#define PCN_KYDT_SFT		0x3c		// SFT キー
#define PCN_KYDT_NOT		0x3b		// NOT キー
#define PCN_KYDT_SP1		0x38		// スペアキー
#define PCN_KYDT_SP2		0x39		// スペアキー
#define PCN_KYDT_SHIFT		0x3a		// シフトキー
#define PCN_KYDT_AND		0x35		// AND キー
#define PCN_KYDT_OR			0x34		// OR キー
#define PCN_KYDT_CNT		0x33		// CNT キー
#define PCN_KYDT_TR			0x30		// TR キー
#define PCN_KYDT_LR			0x31		// LR キー
#define PCN_KYDT_HR			0x32		// HR キー
#define PCN_KYDT_LD			0x2d		// LD キー
#define PCN_KYDT_OUT		0x2c		// OUT キー
#define PCN_KYDT_TIM		0x2b		// TIM キー
#define PCN_KYDT_DM			0x28		// DM キー
#define PCN_KYDT_CH			0x29		// CH キー
#define PCN_KYDT_COIL		0x2a		// 接点キー
#define PCN_KYDT_EXT		0x20		// EXT キー
#define PCN_KYDT_PLAY		0x18		// 再生セットキー
#define PCN_KYDT_REC		0x10		// 録音リセットキー
#define PCN_KYDT_COMP		0x08		// 照合キー
#define PCN_KYDT_CHG		0x21		// 変更キー
#define PCN_KYDT_DEL		0x19		// 削除キー
#define PCN_KYDT_ADD		0x11		// 挿入キー
#define PCN_KYDT_WRT		0x09		// 書込キー
#define PCN_KYDT_SERCH		0x22		// 検索キー
#define PCN_KYDT_MON		0x1a		// モニタキー
#define PCN_KYDT_UP			0x12		// ↑キー
#define PCN_KYDT_DOWN		0x0a		// ↓キー
#define PCN_KYDT_NUM0		0x0d		// 0 キー
#define PCN_KYDT_NUM1		0x15		// 1 キー
#define PCN_KYDT_NUM2		0x14		// 2 キー
#define PCN_KYDT_NUM3		0x13		// 3 キー
#define PCN_KYDT_NUM4		0x1d		// 4 キー
#define PCN_KYDT_NUM5		0x1c		// 5 キー
#define PCN_KYDT_NUM6		0x1b		// 6 キー
#define PCN_KYDT_NUM7		0x25		// 7 キー
#define PCN_KYDT_NUM8		0x24		// 8 キー
#define PCN_KYDT_NUM9		0x23		// 9 キー
#define PCN_KYDT_SP3		0x0c		// スペアキー
#define PCN_KYDT_CLR		0x0b		// クリアキー


// ==========================================================================
//	構造体定義
// ==========================================================================
#pragma pack(2)

typedef struct _UF_PRCN_INFO {		// モニタ表示用情報
	short			nFlg;			// プロコンバス使用可能フラグ
	short			nPlcType;		// PLC種別 ( OMPLC_XXX )
	short			nPlcMode;		// PLCステータスモード ( PLCMODE_XXX )
	short			nNet;			// ネットワーク番号
	short			nNode;          // ノード番号
	short			nUnit;          // ユニット番号
	short			nComu;			// プロトコル種別 ( PRT_XXX )
	short			nPrtType;		// PLC + プロトコル種別 ( PLC_X_YYY )
	short			nRetry;			// リトライカウンタ
	short			nErr;			// エラー発生中フラグ
	short			nTimeOut;		// タイムアウトでも次へ
} UF_PRCN_INFO, *PUF_PRCN_INFO;

typedef struct _UF_PRCN_CONF {		// デバイスモニタ共通情報
	UF_PRCN_INFO	uf_PrcnInf[2];              // ポート別情報
	UF_PRCN_INFO	*uf_wk;                     // 選択中ポート
	short			nKeyFlg;					// １の時は入力不可
	short			nPort;						// プロコンモードのポート（0:A, 1:B）
	short			nPrcnMode;					// プロコンバスモードフラグ
	short			nChgMode;					// キーＯＮ中フラグ（ON:次のｷｰinは受けない）
	short			nSerialA;					// シリアルＡ使用情報
	short			nSerialB;					// シリアルＢ使用情報

	// プロコンバスコマンド分割取得対応 2000/07/28
	BYTE			bCmdBuff[2][36];			// プロコンバスコマンドバッファ
	short			nCmdType;					// 生成中コマンド種別
	short			nCmdSize;					// 生成中コマンドサイズ
	short			nCmdPos;					// 生成中コマンドバッファ位置
	short			nCmdNo;						// 使用中の生成用バッファ番号
	short			nMakeFlg[2];				// コマンド生成完了フラグ
	long			lSendTime;					// タイムアウト監視用時間
	short			nResType;					// レスポンス待ちのコマンド種別
	short			nResOK;						// レスポンス受信フラグ
	BYTE			bRetryBuff[32];				// リトライ用コマンドバッファ
	short			nRetrySize;					// リトライコマンドサイズ
	short			nRetryCnt;					// リトライカウンタ
} UF_PRCN_CONF, *PUF_PRCN_CONF;

#pragma pack()

#endif								// _STRUCTPRCNCOMM_H_INC
