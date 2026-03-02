// ============================================================================
// @(h) UserFunc.cpp 		ver 01.00 ( 1999.09.27 上原　智良 )

// @(s)
// ユーザ部品ラン用共通関数群
// 本ファイルはINTACORE用ユーザー部品の
// ラン用共通関数を集めたものである。
//
// ============================================================================
//	Date: 2018.07.28
//	ver 1.1
//	[NSV3 Porting]: Agiliad
// ============================================================================

#include "runv3commoninclude.h"
//#include "nsbs.h"
//#include <windows.h>
//#include <winuser.h>
//#include <tchar.h>
#include "run.h"
#include "StructUserFunc.h"
#include "ProtUserFuncRun.h"
#include "resource.h"
#ifndef _LINUX
#include "EmuIPSS.h"
#endif

// ==========================================================================
//	関数宣言
// ==========================================================================


// ==========================================================================
//	変数宣言
// ==========================================================================

HWND		hWndSys  = 0;

// ユーザ関数内の部品情報
#ifdef _LINUX
USR_PARTS_INFO	udtPatInf[PARTS_NUMBER];
#else /*LINUX*/
USR_PARTS_INFO	udtPatInf[] = {
	{ TEXT("SYSTMENU"), sizeof(UF_SYS_MENU) },
	{ TEXT("PRCNFUNC"), sizeof(UF_PRCN_FUNC) },
	{ TEXT("DMONFUNC"), sizeof(UF_DMON_FUNC) }
};
#endif /*LINUX*/

// ==========================================================================
//
// 機能		:	本DLLの情報を返す
//
// 返り値	:	 0 - 正常終了
//				-1 - エラー
//
// 機能説明	:	INTAPANELからの要求に対して本DLLの情報を返す
//
// 備考		:	ユーザ部品の共通関数
//				INTAPANEL起動時に呼ばれる
//
// ==========================================================================
#ifdef _LINUX
short FNC_GetDllInfo(
#else /*LINUX*/
extern "C" __declspec(dllexport)
short GetDllInfo(
#endif /*LINUX*/
					HWND hWnd,					// INTAPANELのフレームウィンドウハンドル
					HINSTANCE hInst,			// INTAPANELが当該DLLをロードしたインスタンスハンドル
					short *pVersion,			// 本DLLのバージョン
					short *pType,				// 本DLLの部品タイプ(1:部品,2:定義)
					short *pPartsNumber)		// 本DLL内の部品数
{
	ASSERT(pVersion != NULL);
	ASSERT(pType != NULL);
	ASSERT(pPartsNumber != NULL);

	/* 拡張機能設定 */
	MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, "SYSTMENU", 					//[NSV3 Porting]: to resolve assertion
							 -1, udtPatInf[0].szPatName, DLLPARTS_NAME_MAX );
	udtPatInf[0].dwPatSize = sizeof(UF_SYS_MENU);
	MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, "PRCNFUNC", 					//[NSV3 Porting]: to resolve assertion
						 -1, udtPatInf[2].szPatName, DLLPARTS_NAME_MAX );
	udtPatInf[1].dwPatSize = sizeof(UF_PRCN_FUNC);
	MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, "DMONFUNC", 					//[NSV3 Porting]: to resolve assertion
						 -1, udtPatInf[1].szPatName, DLLPARTS_NAME_MAX );
	udtPatInf[2].dwPatSize = sizeof(UF_DMON_FUNC);

	/// DLLの情報をセットする
	*pVersion = DLL_VERSION;				// DLL Versionをセット
	*pType = DLL_TYPE;						// DLLの種類をセット
	*pPartsNumber = PARTS_NUMBER;			// DLL内の部品数をセット

	hWndSys = hWnd;
	return (0);								// 正常終了
}


// ==========================================================================
//
// 機能		:	部品情報の通知
//
// 返り値	:	 0 - 正常終了
//				-1 - エラー
//
// 機能説明	:	INTAPANELからの要求に対して本DLL内のユーザー部品情報を返す
//
// 備考		:	ユーザ部品の共通関数
//				INTAPANEL起動時に呼ばれる
//
// ==========================================================================
#ifdef _LINUX
short FNC_GetPartsInfo(
#else /*LINUX*/
extern "C" __declspec(dllexport)
short GetPartsInfo(
#endif /*LINUX*/
					HWND hWnd,					// INTAPANELのフレームウィンドウハンドル
					HINSTANCE hInst,			// INTAPANELが当該DLLをロードしたインスタンスハンドル
					short nPartsNumber,			// INTAPANELが要求した部品番号
					_TCHAR *pszName,			// 要求された部品番号の部品名（8文字＋NULL）
					_TCHAR *pszComment,			// 要求された部品番号の部品の説明（64文字＋NULL）
					DWORD *pDataSize)			// 要求された部品番号の設定データサイズ
{
	int		nLen, nBufSize;
/* XXX */
#ifdef _UNICODE
	TCHAR		szBuf[USER_PARTS_COMMENT_MAX+1];
#else
	TCHAR		szBuf[(USER_PARTS_COMMENT_MAX+1)*2];
#endif

	/// 要求された部品番号の妥当性を判定する
	if (nPartsNumber >= 0 && nPartsNumber < PARTS_NUMBER) {
		ASSERT(pszName != NULL);
		ASSERT(pszComment != NULL);
		ASSERT(pDataSize != NULL);
		//// 要求された部品番号は正常なので、各部品情報をセットして終了する
		_tcscpy(pszName, udtPatInf[nPartsNumber].szPatName);
		nBufSize = sizeof( szBuf );
		nLen = LoadString( 0, IDS_FUNC_NAME1+nPartsNumber, szBuf, nBufSize );
		_tcscpy(pszComment, szBuf);
		*pDataSize = udtPatInf[nPartsNumber].dwPatSize;
		return (0);
	} else {
		//// 要求された部品番号は異常なのでエラーリターン
		return (-1);
	}
}

#ifndef _LINUX
// ==========================================================================
//
// 機能		:	ユーザ関数Init処理
//
// 返り値	:	 0 - 正常終了
//				負 - エラー
//
// 機能説明	:	指定された関数の処理を行う
//
// 備考		:	
//
// ==========================================================================
extern "C" __declspec(dllexport)
short	USERFUNCInit (
		void			*pvPnlHndl)	// ユーザ関数インターフェース構造体
{
	PPANEL_USER_DLL	ppudData = (PPANEL_USER_DLL) pvPnlHndl;
	short			nSts = 0;
	UINT			*punFuncID;
	void			*pvBufx;
	DWORD			lwSize;

	/// ユーザ関数のデータポインタを取得する
	punFuncID = (UINT *)emuIPSSGetMyExUsrData(ppudData, &lwSize, (void**)&pvBufx);

	/// 指定された機能を実行する。

	return (nSts);

}

// ==========================================================================
//
// 機能		:	ユーザ関数Quit処理
//
// 返り値	:	 0 - 正常終了
//				負 - エラー
//
// 機能説明	:	指定された関数の処理を行う
//
// 備考		:	
//
// ==========================================================================
extern "C" __declspec(dllexport)
short	USERFUNCQuit (
		void			*pvPnlHndl)	// ユーザ関数インターフェース構造体
{
	PPANEL_USER_DLL	ppudData = (PPANEL_USER_DLL) pvPnlHndl;
	short			nSts = 0;
	UINT			*punFuncID;
	void			*pvBufx;
	DWORD			lwSize;

	/// ユーザ関数のデータポインタを取得する
	punFuncID = (UINT *)emuIPSSGetMyExUsrData(ppudData, &lwSize, (void**)&pvBufx);

	/// 指定された機能を実行する。

	return (nSts);

}

// ==========================================================================
//
// 機能		:	ユーザ関数Refresh処理
//
// 返り値	:	 1 - 正常（機能部品側の描画処理を実行指示）
//				 0 - 正常（機能部品側の描画処理を非実行指示）
//				負 - エラー
//
// 機能説明	:	指定された関数の処理を行う
//
// 備考		:	
//
// ==========================================================================
extern "C" __declspec(dllexport)
short	USERFUNCRefresh (
		void			*pvPnlHndl)	// ユーザ関数インターフェース構造体
{
	PPANEL_USER_DLL	ppudData = (PPANEL_USER_DLL) pvPnlHndl;
	short			nSts = 1;
	UINT			*punFuncID;
	void			*pvBufx;
	DWORD			lwSize;

	/// ユーザ関数のデータポインタを取得する
	punFuncID = (UINT *)emuIPSSGetMyExUsrData(ppudData, &lwSize, (void**)&pvBufx);

	/// 指定された機能を実行する。

	return (nSts);

}

// ==========================================================================
//
// 機能		:	ユーザ関数OnEvent処理
//
// 返り値	:	 1 - 正常（機能部品側のクリック処理を実行指示）
//				 0 - 正常（機能部品側のクリック処理を非実行指示）
//				負 - エラー
//
// 機能説明	:	指定された関数の処理を行う
//
// 備考		:	
//
// ==========================================================================
extern "C" __declspec(dllexport)
short	USERFUNCOnEvent (
		void			*pvPnlHndl)	// ユーザ関数インターフェース構造体
{
	PPANEL_USER_DLL	ppudData = (PPANEL_USER_DLL) pvPnlHndl;
	short			nSts = 1;
	UINT			*punFuncID;
	void			*pvBufx;
	DWORD			lwSize;

	/// ユーザ関数のデータポインタを取得する
	punFuncID = (UINT *)emuIPSSGetMyExUsrData(ppudData, &lwSize, (void**)&pvBufx);

	/// 指定された機能を実行する。

	return (nSts);

}

// ==========================================================================
//
// 機能		:	ユーザ関数OffEvent処理
//
// 返り値	:	 1 - 正常（機能部品側のリリース処理を実行指示）
//				 0 - 正常（機能部品側のリリース処理を非実行指示）
//				負 - エラー
//
// 機能説明	:	指定された関数の処理を行う
//
// 備考		:	
//
// ==========================================================================
extern "C" __declspec(dllexport)
short	USERFUNCOffEvent (
		void			*pvPnlHndl)	// ユーザ関数インターフェース構造体
{
	PPANEL_USER_DLL	ppudData = (PPANEL_USER_DLL) pvPnlHndl;
	short			nSts = 1;
	UINT			*punFuncID;
	void			*pvBufx;
	DWORD			lwSize;

	/// ユーザ関数のデータポインタを取得する
	punFuncID = (UINT *)emuIPSSGetMyExUsrData(ppudData, &lwSize, (void**)&pvBufx);

	/// 指定された機能を実行する。

	return (nSts);

}

// ==========================================================================
//
// 機能		:	ユーザ関数FlickerOn処理
//
// 返り値	:	 1 - 正常（機能部品側のフリッカON処理を実行指示）
//				 0 - 正常（機能部品側のフリッカON処理を非実行指示）
//				負 - エラー
//
// 機能説明	:	指定された関数の処理を行う
//
// 備考		:	
//
// ==========================================================================
extern "C" __declspec(dllexport)
short	USERFUNCFlickerOn (
		void			*pvPnlHndl)	// ユーザ関数インターフェース構造体
{
	PPANEL_USER_DLL	ppudData = (PPANEL_USER_DLL) pvPnlHndl;
	short			nSts = 1;
	UINT			*punFuncID;
	void			*pvBufx;
	DWORD			lwSize;

	/// ユーザ関数のデータポインタを取得する
	punFuncID = (UINT *)emuIPSSGetMyExUsrData(ppudData, &lwSize, (void**)&pvBufx);

	/// 指定された機能を実行する。

	return (nSts);

}

// ==========================================================================
//
// 機能		:	ユーザ関数FlickerOff処理
//
// 返り値	:	 1 - 正常（機能部品側のフリッカOFF処理を実行指示）
//				 0 - 正常（機能部品側のフリッカOFF処理を非実行指示）
//				負 - エラー
//
// 機能説明	:	指定された関数の処理を行う
//
// 備考		:	
//
// ==========================================================================
extern "C" __declspec(dllexport)
short	USERFUNCFlickerOff (
		void			*pvPnlHndl)	// ユーザ関数インターフェース構造体
{
	PPANEL_USER_DLL	ppudData = (PPANEL_USER_DLL) pvPnlHndl;
	short			nSts = 1;
	UINT			*punFuncID;
	void			*pvBufx;
	DWORD			lwSize;

	/// ユーザ関数のデータポインタを取得する
	punFuncID = (UINT *)emuIPSSGetMyExUsrData(ppudData, &lwSize, (void**)&pvBufx);

	/// 指定された機能を実行する。

	return (nSts);

}
#endif /*!LINUX*/
