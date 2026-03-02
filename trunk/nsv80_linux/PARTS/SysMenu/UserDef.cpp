// ============================================================================
// @(h) UserDef.cpp 		ver 01.00 ( 1999.11.06 上原　智良 )

// @(s)
// ユーザ定義ラン用共通関数群
// 本ファイルはINTACORE用ユーザー定義の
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
#include "pnlcomm.h"
#include "run.h"
#include "StructUserDef.h"
#include "ProtUserDefRun.h"
#include "resource.h"


/// ==========================================================================
//	関数宣言
// ==========================================================================


// ==========================================================================
//	変数宣言
// ==========================================================================

// ユーザ関数内の部品情報
#ifdef _LINUX
USR_PARTS_INFO	def_udtPatInf[2];
#else /*LINUX*/
USR_PARTS_INFO	defudtPatInf[] = {
	{ TEXT("DMONCOMM"), sizeof(UD_DMON_COMM) },
	{ TEXT("PRCNCOMM"), sizeof(UD_PRCN_COMM) },
	{ TEXT("LCDCHECK"), sizeof(UD_LCD_CHECK) }
};
#endif /*LINUX*/


// ==========================================================================
//
// 機能		:	本DLLの情報を返す
//
// 返り値	:	Return Status (0:正常終了,-1:エラー)
//
// 機能説明	:	INTAPANELからの要求に対して本DLLの情報を返す
//
// 備考		:	ユーザ部品の共通関数
//				INTAPANEL起動時に呼ばれる
//
// ==========================================================================
#ifdef _LINUX
short DEF_GetDllInfo(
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
	//========================================================================================
	//  [NSV3 Porting] :Assertion
	//========================================================================================
	MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, "DMONCOMM", 					//[NSV3 Porting]: to resolve assertion
						 -1, def_udtPatInf[0].szPatName, DLLPARTS_NAME_MAX);
	def_udtPatInf[0].dwPatSize = sizeof(UD_DMON_COMM);
	MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, "PRCNCOMM", 					//[NSV3 Porting]: to resolve assertion
						 -1, def_udtPatInf[1].szPatName, DLLPARTS_NAME_MAX);
	def_udtPatInf[1].dwPatSize = sizeof(UD_PRCN_COMM);

	/// DLLの情報をセットする
	*pVersion = DLL_VERSION;				// DLL Versionをセット
	*pType = DLL_TYPE;						// DLLの種類をセット
	*pPartsNumber = 2			;			// DLL内の部品数をセット

	return (0);								// 正常終了
}


// ==========================================================================
//
// 機能		:	部品情報の通知
//
// 返り値	:	Return Status (0:正常終了,-1:エラー)
//
// 機能説明	:	INTAPANELからの要求に対して本DLL内のユーザー部品情報を返す
//
// 備考		:	ユーザ部品の共通関数
//				INTAPANEL起動時に呼ばれる
//
// ==========================================================================
#ifdef _LINUX
short DEF_GetPartsInfo(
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
	int		nLen;
/* XXX */
#ifdef _UNICODE
	TCHAR		szBuf[USER_PARTS_COMMENT_MAX+1];
#else
	TCHAR		szBuf[(USER_PARTS_COMMENT_MAX+1)*2];
#endif

	/// 要求された部品番号の妥当性を判定する
	if (nPartsNumber >= 0 && nPartsNumber < 2 ) {
		ASSERT(pszName != NULL);
		ASSERT(pszComment != NULL);
		ASSERT(pDataSize != NULL);

		//// 要求された部品番号は正常なので、各部品情報をセットして終了する
		_tcscpy(pszName, def_udtPatInf[nPartsNumber].szPatName);
		nLen = LoadString( 0, IDS_FUNC_NAME1+nPartsNumber+1, szBuf, sizeof(szBuf) );
		_tcscpy(pszComment, szBuf);
		*pDataSize = def_udtPatInf[nPartsNumber].dwPatSize;
		return (0);
	} else {
		//// 要求された部品番号は異常なのでエラーリターン
		return (-1);
	}
}

#ifndef _LINUX
// ==========================================================================
//
// 機能		:	ユーザ定義Init処理
//
// 返り値	:	 0:正常終了
//				負:エラー
//
// 機能説明	:	指定された関数の処理を行う
//
// 備考		:	
//
// ==========================================================================
extern "C" __declspec(dllexport)
short	USERDEFInit (
		void			*pvPnlHndl)	// ユーザ部品インターフェース構造体
{
	ASSERT(pvPnlHndl != NULL);

	PPANEL_USER_DLL	pPnlData = (PPANEL_USER_DLL) pvPnlHndl;
	short			nSts = 0;
	UINT			*punDefID;


	/// ユーザ関数のデータポインタを取得する
	punDefID = (UINT *)pPnlData->ppdData->pnlContents.ppnlUserRun->pvUserData;

	/// 指定された機能を実行する。

	return (nSts);

}

// ==========================================================================
//
// 機能		:	ユーザ定義Quit処理
//
// 返り値	:	 0:正常終了
//				負:エラー
//
// 機能説明	:	指定された関数の処理を行う
//
// 備考		:	
//
// ==========================================================================
extern "C" __declspec(dllexport)
short	USERDEFQuit (
		void			*pvPnlHndl)	// ユーザ部品インターフェース構造体
{
	ASSERT(pvPnlHndl != NULL);

	PPANEL_USER_DLL	pPnlData = (PPANEL_USER_DLL) pvPnlHndl;
	short			nSts = 0;
	UINT			*punDefID;

	/// ユーザ関数のデータポインタを取得する
	punDefID = (UINT *)pPnlData->ppdData->pnlContents.ppnlUserRun->pvUserData;

	/// 指定された機能を実行する。

	return (nSts);

}

// ==========================================================================
//
// 機能		:	ユーザ定義Refresh処理
//
// 返り値	:	 0:正常終了
//				負:エラー
//
// 機能説明	:	指定された関数の処理を行う
//
// 備考		:	
//
// ==========================================================================
extern "C" __declspec(dllexport)
short	USERDEFRefresh (
		void			*pvPnlHndl)	// ユーザ部品インターフェース構造体
{
	ASSERT(pvPnlHndl != NULL);

	PPANEL_USER_DLL	pPnlData = (PPANEL_USER_DLL) pvPnlHndl;
	short			nSts = 0;
	UINT			*punDefID;

	/// ユーザ関数のデータポインタを取得する
	punDefID = (UINT *)pPnlData->ppdData->pnlContents.ppnlUserRun->pvUserData;

	/// 指定された機能を実行する。

	return (nSts);

}

// ==========================================================================
//
// 機能		:	ユーザ定義OnEvent処理
//
// 返り値	:	 0:正常終了
//				負:エラー
//
// 機能説明	:	指定された関数の処理を行う
//
// 備考		:	
//
// ==========================================================================
extern "C" __declspec(dllexport)
short	USERDEFOnEvent (
		void			*pvPnlHndl)	// ユーザ部品インターフェース構造体
{
	ASSERT(pvPnlHndl != NULL);

	PPANEL_USER_DLL	pPnlData = (PPANEL_USER_DLL) pvPnlHndl;
	short			nSts = 0;
	UINT			*punDefID;

	/// ユーザ関数のデータポインタを取得する
	punDefID = (UINT *)pPnlData->ppdData->pnlContents.ppnlUserRun->pvUserData;

	/// 指定された機能を実行する。
	switch (*punDefID) {
	case PCCM_DEF_ID:
		nSts = PRCNCOMMOnEvent(pPnlData);
		break;
	case DMCM_DEF_ID:
		nSts = DMONCOMMOnEvent(pPnlData);
		break;
	case LCDC_DEF_ID:
		break;
	}

	return (nSts);

}

// ==========================================================================
//
// 機能		:	ユーザ定義OffEvent処理
//
// 返り値	:	 0:正常終了
//				負:エラー
//
// 機能説明	:	指定された関数の処理を行う
//
// 備考		:	
//
// ==========================================================================
extern "C" __declspec(dllexport)
short	USERDEFOffEvent (
		void			*pvPnlHndl)	// ユーザ部品インターフェース構造体
{
	ASSERT(pvPnlHndl != NULL);

	PPANEL_USER_DLL	pPnlData = (PPANEL_USER_DLL) pvPnlHndl;
	short			nSts = 0;
	UINT			*punDefID;

	/// ユーザ関数のデータポインタを取得する
	punDefID = (UINT *)pPnlData->ppdData->pnlContents.ppnlUserRun->pvUserData;

	/// 指定された機能を実行する。

	return (nSts);

}

// ==========================================================================
//
// 機能		:	ユーザ定義FlickerOn処理
//
// 返り値	:	 0:正常終了
//				負:エラー
//
// 機能説明	:	指定された関数の処理を行う
//
// 備考		:	
//
// ==========================================================================
extern "C" __declspec(dllexport)
short	USERDEFFlickerOn (
		void			*pvPnlHndl)	// ユーザ部品インターフェース構造体
{
	ASSERT(pvPnlHndl != NULL);

	PPANEL_USER_DLL	pPnlData = (PPANEL_USER_DLL) pvPnlHndl;
	short			nSts = 0;
	UINT			*punDefID;

	/// ユーザ関数のデータポインタを取得する
	punDefID = (UINT *)pPnlData->ppdData->pnlContents.ppnlUserRun->pvUserData;

	/// 指定された機能を実行する。

	return (nSts);

}

// ==========================================================================
//
// 機能		:	ユーザ定義FlickerOff処理
//
// 返り値	:	 0:正常終了
//				負:エラー
//
// 機能説明	:	指定された関数の処理を行う
//
// 備考		:	
//
// ==========================================================================
extern "C" __declspec(dllexport)
short	USERDEFFlickerOff (
		void			*pvPnlHndl)	// ユーザ部品インターフェース構造体
{
	ASSERT(pvPnlHndl != NULL);

	PPANEL_USER_DLL	pPnlData = (PPANEL_USER_DLL) pvPnlHndl;
	short			nSts = 0;
	UINT			*punDefID;

	/// ユーザ関数のデータポインタを取得する
	punDefID = (UINT *)pPnlData->ppdData->pnlContents.ppnlUserRun->pvUserData;

	/// 指定された機能を実行する。

	return (nSts);

}

// ==========================================================================
//
// 機能		:	ユーザ定義Timer処理
//
// 返り値	:	 0:正常終了
//				負:エラー
//
// 機能説明	:	指定された関数の処理を行う
//
// 備考		:	
//
// ==========================================================================
extern "C" __declspec(dllexport)
short	USERDEFTimer (
		void			*pvPnlHndl)	// ユーザ部品インターフェース構造体
{
	ASSERT(pvPnlHndl != NULL);

	PPANEL_USER_DLL	pPnlData = (PPANEL_USER_DLL) pvPnlHndl;
	short			nSts = 0;
	UINT			*punDefID;

	/// ユーザ関数のデータポインタを取得する
	punDefID = (UINT *)pPnlData->ppdData->pnlContents.ppnlUserRun->pvUserData;

	/// 指定された機能を実行する。
	switch (*punDefID) {
	case PCCM_DEF_ID:
		nSts = PRCNCOMMTimer(pPnlData);
		break;
	case DMCM_DEF_ID:
		nSts = DMONCOMMTimer(pPnlData);
		break;
	case LCDC_DEF_ID:
		break;
	}

	return (nSts);

}
#endif /*!LINUX*/
