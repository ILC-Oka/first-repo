// ============================================================================
// @(h) LCDCheck.cpp 		ver 01.00 ( 1999.11.24 上原　智良 )

// @(s)
// LCDチェック画面用通信関数群
// 本ファイルはLCDチェック画面用の
// ラン用関数を集めたものである。
//
// ============================================================================

#include "runv3commoninclude.h"
//#include <windows.h>
//#include <winuser.h>
//#include <tchar.h>
//#include "PnlComm.h"
//#include "Run.h"
//#include "IPSSRun.h"
#include "Apt_CommRun.h"
#include "StructUserDef.h"
#include "ProtUserFuncRun.h"
//#include "EmuIPSS.h"
//#include "Resource.h"


// ==========================================================================
//	関数宣言
// ==========================================================================


// ==========================================================================
//	変数宣言
// ==========================================================================

#define LCD_COL_ADDR	1024
int		mnLCDCount;
short	mnLCDTestCol[] = { 9, 12, 13, 10, 11, 14, 15, 0, -1 };
BOOL	mbFirstTm;


// ==========================================================================
//
// 機能		:	LCDチェック機能初期化処理（Init）
//
// 返り値	:	 0:正常終了
//				負:エラー
//
// 機能説明	:	LCDチェックに必要な初期化処理を行う
//
// 備考		:	
//
// ==========================================================================
#ifndef _LINUX
extern "C" __declspec(dllexport)
#endif /*LINUX*/
short	LCDCHECKInit (
		void			*pvPnlHndl)	// ユーザ部品インターフェース構造体
{
	PPANEL_USER_DLL	pPnlData = (PPANEL_USER_DLL) pvPnlHndl;
	PUD_LCD_CHECK	pudtBuf;//, pudtBufx;	// ユーザデータの構造体
//	DWORD			lwSize;				// ユーザデータのサイズ
	short			nSts = 0;

	/// ユーザ関数のデータポインタを取得する
	// pudtBuf = (PUF_DMON_FUNC)emuIPSSGetMyExUsrData(pPnlData, &lwSize, (void**)&pudtBufx);
	pudtBuf = (PUD_LCD_CHECK)pPnlData->ppdData->pnlContents.ppnlUserRun->pvUserData;

	/// 各種データを初期化する
	mnLCDCount = 0;
	mbFirstTm = TRUE;
#ifdef _LINUX
	VLA_EvntWrite(SMEM_OM_SYS, LCD_COL_ADDR, 1, &mnLCDTestCol[mnLCDCount] );
#else /*LINUX*/
	IPSSVsmSetCWShort( pvPnlHndl, LCD_COL_ADDR, mnLCDTestCol[mnLCDCount], 0 );
#endif /*LINUX*/

	return (nSts);

}

// ==========================================================================
//
// 機能		:	LCDチェック機能再描画処理（Refresh）
//
// 返り値	:	 0:正常終了
//				負:エラー
//
// 機能説明	:	LCDの表示色を切り替える
//
// 備考		:	
//
// ==========================================================================
#ifndef _LINUX
extern "C" __declspec(dllexport)
#endif /*_LINUX*/
short	LCDCHECKRefresh (
		void			*pvPnlHndl)	// ユーザ部品インターフェース構造体
{
	PPANEL_USER_DLL	pPnlData = (PPANEL_USER_DLL) pvPnlHndl;
	PUD_LCD_CHECK	pudtBuf;//, pudtBufx;	// ユーザデータの構造体
//	DWORD			lwSize;				// ユーザデータのサイズ
	short			nSts = 0;
	AGSWINDOW_SYS	*agsGS;
	RECT			MyRect, InSide;
	short			nCol;

	/// ユーザ関数のデータポインタを取得する
	// pudtBuf = (PUF_DMON_FUNC)emuIPSSGetMyExUsrData(pPnlData, &lwSize, (void**)&pudtBufx);
	pudtBuf = (PUD_LCD_CHECK)pPnlData->ppdData->pnlContents.ppnlUserRun->pvUserData;

	/// 値変化の時のみ描画する
	if ( pPnlData->wDrawType == 0 ) {
		/// GENIFA 描画ハンドルを取得する
		IPSSGenifaGetAgs((void *)pvPnlHndl, &agsGS);

		/// 自部品の矩形エリアを取得する
		IPSSGetMyRect((void *)pvPnlHndl, &MyRect);

		/// 表示色を取得する
#ifdef _LINUX
		VLA_EvntRead(SMEM_OM_SYS, LCD_COL_ADDR, 1, &nCol );
#else /*LINUX*/
		nCol = IPSSVsmGetCWShort( pvPnlHndl, LCD_COL_ADDR, 0 );
#endif /*LINUX*/

		/// Boxを描画する。
		IPSSDrawBox(pvPnlHndl,			// 部品ハンドル
					pPnlData->hWnd,		// Window handle
					agsGS,				// GENIFA 描画ハンドル
					&MyRect,			// 描画矩形領域
					&InSide,			// 内部矩形領域格納用
					IPSS_RECT1,			// 描画タイプ
					nCol,				// メインカラー
					nCol,				// サブカラー
					0,					// 枠の幅
					nCol,				// 左上描画色
					nCol,				// 右下描画色
					nCol);				// 縁描画色
	}

	return (nSts);

}

// ==========================================================================
//
// 機能		:	LCDチェック機能Click処理（OnEvent）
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
short	LCDCHECKOnEvent (
		void			*pvPnlHndl)	// ユーザ部品インターフェース構造体
{
	PPANEL_USER_DLL	pPnlData = (PPANEL_USER_DLL) pvPnlHndl;
	PUD_LCD_CHECK	pudtBuf;//, pudtBufx;	// ユーザデータの構造体
//	DWORD			lwSize;				// ユーザデータのサイズ
	short			nSts = 0;
	short			nCol = 0;
	long			lXMesh, lYMesh;

	/// ユーザ関数のデータポインタを取得する
	// pudtBuf = (PUF_DMON_FUNC)emuIPSSGetMyExUsrData(pPnlData, &lwSize, (void**)&pudtBufx);
	pudtBuf = (PUD_LCD_CHECK)pPnlData->ppdData->pnlContents.ppnlUserRun->pvUserData;

	/// 右隅クリックならば画面終了する
	lXMesh = pPnlData->x / TSW_MESH_X;
	lYMesh = pPnlData->y / TSW_MESH_Y;
	if (lXMesh >= (SCRN_SIZE_X / TSW_MESH_X - 3) && lYMesh <= 2 ) {
#ifdef _LINUX
		VLA_EvntWrite(SMEM_OM_SYS, LCD_COL_ADDR, 1, &nCol );
#else /*LINUX*/
		IPSSVsmSetCWShort( pvPnlHndl, LCD_COL_ADDR, 0, 0 );
#endif /*LINUX*/
		IPSSPnlCommandButton( pvPnlHndl, 3, 0 );
	}

	return (nSts);

}

// ==========================================================================
//
// 機能		:	LCDチェック機能Timer処理（Timer）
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
short	LCDCHECKTimer (
		void			*pvPnlHndl)	// ユーザ部品インターフェース構造体
{
	PPANEL_USER_DLL	pPnlData = (PPANEL_USER_DLL) pvPnlHndl;
	PUD_LCD_CHECK	pudtBuf;//, pudtBufx;	// ユーザデータの構造体
//	DWORD			lwSize;				// ユーザデータのサイズ
	short			nSts = 0;

	/// ユーザ関数のデータポインタを取得する
	// pudtBuf = (PUF_DMON_FUNC)emuIPSSGetMyExUsrData(pPnlData, &lwSize, (void**)&pudtBufx);
	pudtBuf = (PUD_LCD_CHECK)pPnlData->ppdData->pnlContents.ppnlUserRun->pvUserData;

	if ( mbFirstTm == FALSE ) {
		mnLCDCount ++;
		if ( mnLCDTestCol[mnLCDCount] < 0 )
			IPSSPnlCommandButton( pvPnlHndl, 3, 0 );
		else
#ifdef _LINUX
			VLA_EvntWrite(SMEM_OM_SYS, LCD_COL_ADDR, 1, &mnLCDTestCol[mnLCDCount] );
#else /*LINUX*/
			IPSSVsmSetCWShort( pvPnlHndl, LCD_COL_ADDR, mnLCDTestCol[mnLCDCount], 0 );
#endif /*LINUX*/
	}
	else
		mbFirstTm = FALSE;

	return (nSts);

}
