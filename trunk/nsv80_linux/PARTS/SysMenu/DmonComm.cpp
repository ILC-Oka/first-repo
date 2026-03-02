// ============================================================================
// @(h) DmonComm.cpp 		ver 01.00 ( 1999.11.06 上原　智良 )

// @(s)
// デバイスモニタ画面用通信関数群
// 本ファイルはデバイスモニタ画面用通信の
// ラン用関数を集めたものである。
//
// ============================================================================

#include "runv3commoninclude.h"
//#include "nsbs.h"
//#include <windows.h>
//#include <winuser.h>
//#include <tchar.h>
//#include "PnlComm.h"
//#include "Run.h"
//#include "IPSSRun.h"
#include "StructUserDef.h"


// ==========================================================================
//	関数宣言
// ==========================================================================
int Dm_Monitor();


// ==========================================================================
//	変数宣言
// ==========================================================================


// ==========================================================================
//
// 機能		:	デバイスモニタ機能On処理（OnEvent）
//
// 返り値	:	 0:正常終了
//				負:エラー
//
// 機能説明	:	指定された関数の処理を行う
//
// 備考		:	
//
// ==========================================================================
#ifndef _LINUX
extern "C" __declspec(dllexport)
#endif /*LINUX*/
short	DMONCOMMOnEvent (
		void			*pvPnlHndl)	// ユーザ部品インターフェース構造体
{
	ASSERT(pvPnlHndl != NULL);

	PPANEL_USER_DLL	pPnlData = (PPANEL_USER_DLL) pvPnlHndl;
	PUD_DMON_COMM	pudtBuf, pudtBufx;	// ユーザデータの構造体
	DWORD			lwSize;				// ユーザデータのサイズ
	short			nSts = 0;
	UINT			ulFunc;

	/// ユーザ関数のデータポインタを取得する
	pudtBuf = (PUD_DMON_COMM)IPSSGetMyExUsrData(pPnlData, &lwSize, (void**)&pudtBufx);
#ifdef _LINUX
	ulFunc = pudtBuf->unFuncID;
	IPSSChgEndian32( (long *)&ulFunc );
#endif /*LINUX*/

	TRACE1(("DMON_COMM - OnEvent : ID = %d, Type = %d\n",
			ulFunc, pPnlData->nType));
	return (nSts);

}

// ==========================================================================
//
// 機能		:	デバイスモニタ機能Timer処理（Timer）
//
// 返り値	:	 0:正常終了
//				負:エラー
//
// 機能説明	:	指定された関数の処理を行う
//
// 備考		:	
//
// ==========================================================================
#ifndef _LINUX
extern "C" __declspec(dllexport)
#endif /*LINUX*/
short	DMONCOMMTimer (
		void			*pvPnlHndl)	// ユーザ部品インターフェース構造体
{
	PPANEL_USER_DLL	pPnlData = (PPANEL_USER_DLL) pvPnlHndl;
	PUD_DMON_COMM	pudtBuf, pudtBufx;	// ユーザデータの構造体
	DWORD			lwSize;				// ユーザデータのサイズ
	short			nSts = 0;
	UINT			ulFunc;

	/// ユーザ関数のデータポインタを取得する
	pudtBuf = (PUD_DMON_COMM)IPSSGetMyExUsrData(pPnlData, &lwSize, (void**)&pudtBufx);
#ifdef _LINUX
	ulFunc = pudtBuf->unFuncID;
	IPSSChgEndian32( (long *)&ulFunc );
#endif /*LINUX*/

	Dm_Monitor();

	return (nSts);

}
