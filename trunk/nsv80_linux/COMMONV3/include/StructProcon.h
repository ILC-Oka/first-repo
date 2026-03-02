// ==========================================================================
// @(h) StructProcon.h 			ver 01.00 ( 2000.02.08 清水　剛 )

// @(s)
// プログラミングコンソール機能用ヘッダー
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

// ==========================================================================
//	構造体定義
// ==========================================================================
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
	long			lMsecTime;					// タイムアウト監視用時間（msec）
	short			nResType;					// レスポンス待ちのコマンド種別
	short			nResOK;						// レスポンス受信フラグ
	BYTE			bRetryBuff[32];				// リトライ用コマンドバッファ
	short			nRetrySize;					// リトライコマンドサイズ
	short			nRetryCnt;					// リトライカウンタ
} UF_PRCN_CONF, *PUF_PRCN_CONF;

#endif								// _STRUCTPRCNCOMM_H_INC
