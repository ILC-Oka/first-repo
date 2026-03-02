// ============================================================================
// @(h) PrcnFunc.cpp 		ver 01.00 ( 1999.09.27 上原　智良 )

// @(s)
// プロコン画面用関数群
// 本ファイルはプロコン画面用の
// ラン用関数を集めたものである。
//
// ============================================================================

#include "runv3commoninclude.h"
//#include "nsbs.h"
//#include <windows.h>
//#include <winuser.h>
//#include <tchar.h>
//#include "Run.h"
//#include "IPSSRun.h"
#include "StructUserFunc.h"
#include "ProtUserFuncRun.h"
#ifndef _LINUX
#include "EmuIPSS.h"
#endif /*_LINUX*/

// ==========================================================================
//	関数宣言
// ==========================================================================


// ==========================================================================
//	変数宣言
// ==========================================================================


// ==========================================================================
//
// 機能		:	プロコン機能初期処理(Init)
//
// 返り値	:	 0 - 正常終了
//				負 - エラー
//
// 機能説明	:	指定された関数の処理を行う
//
// 備考		:	
//
// ==========================================================================
#ifndef _LINUX
extern "C" __declspec(dllexport)
#endif /*!LINUX*/
short	PRCNFUNCInit (
		void			*pvPnlHndl)	// ユーザ部品インターフェース構造体
{
	PUF_PRCN_FUNC	pudtBuf, pudtBufx;	// ユーザデータの構造体
	DWORD			lwSize;				// ユーザデータのサイズ
	short			nSts = 0;			// 本関数のリターンステータス
	UINT			ulFunc;
	int				nret;

	/// ユーザ関数のデータポインタを取得する
	pudtBuf = (PUF_PRCN_FUNC)IPSSGetMyExUsrData(pvPnlHndl, &lwSize, (void**)&pudtBufx);

/* XXX */
	/// 指定された機能を処理する
#ifdef _LINUX
	ulFunc = pudtBuf->unPrcnFunc;
	IPSSChgEndian32( (long *)&ulFunc );

	switch (ulFunc) {
#else /*LINUX*/
	switch (pudtBuf->unPrcnFunc) {
#endif /*LINUX*/
	case PCN_NOM:						// (機能選択なし)
		break;
	case PCN_PORT_CHANGE:				// ポート切替キー
		break;
	case PCN_MODE_RUN:					// モード切替キー（RUN）
		break;
	case PCN_MODE_MON:					// モード切替キー（MONITOR）
		break;
	case PCN_MODE_PRG:					// モード切替キー（PROGRAM）
		break;
	case PCN_MODE_LOCK:					// モードロックキー
		break;
	case PCN_DISP_END:					// 終了ボタン
		printf( "プロコンバスへ変更開始\n" );
		nret = Pr_ChgPrcnBus();
		if ( nret != 0 ){
			printf( "プロコン切り換え異常[Ret=%ld]\n", nret );
		}
		break;
	case PCN_KYSH_FUN:					// FUN キー
		break;
	case PCN_KYSH_SFT:					// SFT キー
		break;
	case PCN_KYSH_NOT:					// NOT キー
		break;
	case PCN_KYSH_SP1:					// スペアキー
		break;
	case PCN_KYSH_SP2:					// スペアキー
		break;
	case PCN_KYSH_SHIFT:				// シフトキー
		break;
	case PCN_KYSH_AND:					// AND キー
		break;
	case PCN_KYSH_OR:					// OR キー
		break;
	case PCN_KYSH_CNT:					// CNT キー
		break;
	case PCN_KYSH_TR:					// TR キー
		break;
	case PCN_KYSH_LR:					// LR キー
		break;
	case PCN_KYSH_HR:					// HR キー
		break;
	case PCN_KYSH_LD:					// LD キー
		break;
	case PCN_KYSH_OUT:					// OUT キー
		break;
	case PCN_KYSH_TIM:					// TIM キー
		break;
	case PCN_KYSH_DM:					// DM キー
		break;
	case PCN_KYSH_CH:					// CH キー
		break;
	case PCN_KYSH_COIL:					// 接点キー
		break;
	case PCN_KYSH_EXT:					// EXT キー
		break;
	case PCN_KYSH_PLAY:					// 再生セットキー
		break;
	case PCN_KYSH_REC:					// 録音リセットキー
		break;
	case PCN_KYSH_COMP:					// 照合キー
		break;
	case PCN_KYSH_CHG:					// 変更キー
		break;
	case PCN_KYSH_DEL:					// 削除キー
		break;
	case PCN_KYSH_ADD:					// 挿入キー
		break;
	case PCN_KYSH_WRT:					// 書込キー
		break;
	case PCN_KYSH_SERCH:				// 検索キー
		break;
	case PCN_KYSH_MON:					// モニタキー
		break;
	case PCN_KYSH_UP:					// ↑キー
		break;
	case PCN_KYSH_DOWN:					// ↓キー
		break;
	case PCN_KYSH_NUM0:					// 0 キー
		break;
	case PCN_KYSH_NUM1:					// 1 キー
		break;
	case PCN_KYSH_NUM2:					// 2 キー
		break;
	case PCN_KYSH_NUM3:					// 3 キー
		break;
	case PCN_KYSH_NUM4:					// 4 キー
		break;
	case PCN_KYSH_NUM5:					// 5 キー
		break;
	case PCN_KYSH_NUM6:					// 6 キー
		break;
	case PCN_KYSH_NUM7:					// 7 キー
		break;
	case PCN_KYSH_NUM8:					// 8 キー
		break;
	case PCN_KYSH_NUM9:					// 9 キー
		break;
	case PCN_KYSH_SP3:					// スペアキー
		break;
	case PCN_KYSH_CLR:					// クリアキー
		break;
	}

	return (nSts);

}

// ==========================================================================
//
// 機能		:	プロコン機能On処理（OnEvent）
//
// 返り値	:	 1 - 基本処理を実行します（標準のクリック処理を行います）
//				 0 - 正常終了（書き込み処理などを行いません）
//				負 - エラー
//
// 機能説明	:	指定された関数の処理を行う
//
// 備考		:	
//
// ==========================================================================
#ifndef _LINUX
extern "C" __declspec(dllexport)
#endif /*!LINUX*/
short	PRCNFUNCOnEvent (
		void			*pvPnlHndl)	// ユーザ部品インターフェース構造体
{
	PUF_PRCN_FUNC	pudtBuf, pudtBufx;	// ユーザデータの構造体
	DWORD			lwSize;				// ユーザデータのサイズ
	short			nSts = 1;			// 本関数のリターンステータス
	UINT			ulFunc;
	int				nret;

	/// ユーザ関数のデータポインタを取得する
	pudtBuf = (PUF_PRCN_FUNC)IPSSGetMyExUsrData(pvPnlHndl, &lwSize, (void**)&pudtBufx);

	/// 指定された機能を処理する
/* XXX */
#ifdef _LINUX
	ulFunc = pudtBuf->unPrcnFunc;
	IPSSChgEndian32( (long *)&ulFunc );

	/* シートの場合 */
	if ( ulFunc >= 0x08 && ulFunc <= 0x3F ){
printf("PRCN : KEYCODE=%08X\n", ulFunc);
		Pr_PrcnKey( (BYTE)ulFunc );
		return( nSts );
	}

	switch (ulFunc) {
#else /*LINUX*/
	switch (pudtBuf->unPrcnFunc) {
#endif /*LINUX*/
	case PCN_NOM:						// (機能選択なし)
		break;
	case PCN_PORT_CHANGE:				// ポート切替キー
		break;
	case PCN_MODE_RUN:					// モード切替キー（RUN）
		nSts = Pr_ModeChange( 0 );
		break;
	case PCN_MODE_MON:					// モード切替キー（MONITOR）
		nSts = Pr_ModeChange( 1 );
		break;
	case PCN_MODE_PRG:					// モード切替キー（PROGRAM）
		nSts = Pr_ModeChange( 2 );
		break;
	case PCN_MODE_LOCK:					// モードロックキー
		break;
	case PCN_DISP_END:					// 終了ボタン
		nret = Pr_EndPrcnbus(0);
		if ( nret != 0 ){
			printf( "プロコン終了異常\n" );
		}
		break;
	default :
		break;
	}

	return (nSts);

}

// ==========================================================================
//
// 機能		:	プロコン機能Off処理（OffEvent）
//
// 返り値	:	 1 - 基本処理を実行します（標準のリリース処理を行います）
//				 0 - 正常終了（書き込み処理などを行いません）
//				負 - エラー
//
// 機能説明	:	指定された関数の処理を行う
//
// 備考		:	
//
// ==========================================================================
#ifndef _LINUX
extern "C" __declspec(dllexport)
#endif /*!LINUX*/
short	PRCNFUNCOffEvent (
		void			*pvPnlHndl)	// ユーザ部品インターフェース構造体
{
	PUF_PRCN_FUNC	pudtBuf, pudtBufx;	// ユーザデータの構造体
	DWORD			lwSize;				// ユーザデータのサイズ
	short			nSts = 1;			// 本関数のリターンステータス
	UINT			ulFunc;

	/// ユーザ関数のデータポインタを取得する
	pudtBuf = (PUF_PRCN_FUNC)IPSSGetMyExUsrData(pvPnlHndl, &lwSize, (void**)&pudtBufx);

/* XXX */
	/// 指定された機能を処理する
#ifdef _LINUX
	ulFunc = pudtBuf->unPrcnFunc;
	IPSSChgEndian32( (long *)&ulFunc );

	/* シートの場合 */
	if ( ulFunc >= 0x08 && ulFunc <= 0x3F ){
		Pr_PrcnKey( (BYTE)0 );
		return( nSts );
	}

	switch (ulFunc) {
#else /*LINUX*/
	switch (pudtBuf->unPrcnFunc) {
#endif /*LINUX*/
	case PCN_NOM:						// (機能選択なし)
		break;
	case PCN_PORT_CHANGE:				// ポート切替キー
		break;
	case PCN_MODE_RUN:					// モード切替キー（RUN）
		break;
	case PCN_MODE_MON:					// モード切替キー（MONITOR）
		break;
	case PCN_MODE_PRG:					// モード切替キー（PROGRAM）
		break;
	case PCN_MODE_LOCK:					// モードロックキー
		break;
	case PCN_DISP_END:					// 終了ボタン
		break;
	default :
		break;
	}

	return (nSts);

}
