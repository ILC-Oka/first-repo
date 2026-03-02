// ==========================================================================
// @(h) StructUserDef.h 			ver 01.00 ( 1999.11.05 上原　智良 )

// @(s)
// ユーザー定義部品用ヘッダー
// 本ファイルはユーザー定義部品で使用する
// 構造体に関するヘッダーファイルである。
//
// ==========================================================================

#ifndef _STRUCTUSERDEF_H_INC
#define _STRUCTUSERDEF_H_INC 1

#include	<tchar.h>

#include	"pnlcomm.h"					// INTACORE 共通インクルードヘッダ

// ==========================================================================
//	DLL Information
// ==========================================================================

#define DLL_VERSION			(1)			// 本DLLのバージョン
#define DLL_TYPE			(2)			// 本DLLのユーザー部品タイプ
#define PARTS_NUMBER 		(3)			// 本DLL内のユーザー部品数


// ==========================================================================
//	ユーザー定数定義
// ==========================================================================

#define PCCM_DEF_ID			(1)			// プロコン画面用通信機能ID
#define DMCM_DEF_ID			(2)			// デバイスモニタ画面用通信機能ID
#define LCDC_DEF_ID			(3)			// LCDチェック画面用通信機能ID

// ==========================================================================
//	構造体定義
// ==========================================================================

#pragma pack(2)

typedef struct _UD_PRCN_COMM {		// プロコン画面用の構造体
	UINT	unFuncID;									// ユーザ関数機能ID
	//	以下にランで使用するメンバを追加する
	char	cForFuture[60];								// 将来用(構造体のサイズ調整に使用)
} UD_PRCN_COMM, *PUD_PRCN_COMM;

typedef struct _UD_DMON_COMM {		// デバイスモニタ画面の構造体
	UINT	unFuncID;									// ユーザ関数機能ID
	//	以下にランで使用するメンバを追加する
	char	cForFuture[60];								// 将来用(構造体のサイズ調整に使用)
} UD_DMON_COMM, *PUD_DMON_COMM;

typedef struct _UD_LCD_CHECK {		// LCDチェック画面の構造体
	UINT	unFuncID;									// ユーザ関数機能ID
	//	以下にランで使用するメンバを追加する
	char	cForFuture[60];								// 将来用(構造体のサイズ調整に使用)
} UD_LCD_CHECK, *PUD_LCD_CHECK;


typedef struct _USR_PARTS_INF	{				// 部品情報用構造体
#ifdef _UNICODE
	TCHAR	szPatName[DLLPARTS_NAME_MAX+1];				// 部品名称 for UNICODE
#else	// _UNICODE
	TCHAR	szPatName[(DLLPARTS_NAME_MAX+1)*2];			// 部品名称 for MBCS
#endif	// _UNICODE
	DWORD	dwPatSize;									// 部品の設定データサイズ
} USR_PARTS_INFO;


#pragma pack()

#endif								// _STRUCTUSERDEF_H_INC
