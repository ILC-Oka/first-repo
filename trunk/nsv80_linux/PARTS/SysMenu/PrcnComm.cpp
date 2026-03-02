// ============================================================================
// @(h) PrcnComm.cpp 		ver 01.00 ( 1999.11.06 上原　智良 )

// @(s)
// プロコン画面用通信関数群
// 本ファイルはプロコン画面用通信の
// ラン用関数を集めたものである。
//
// ============================================================================

#include "runv3commoninclude.h"
//#include "nsbs.h"
//#include <windows.h>
//#include <winuser.h>
//#include <tchar.h>
//#include <stdlib.h>
//#include "PnlComm.h"
//#include "Run.h"
//#include "IPSSRun.h"
#include "Apt_CommRun.h"
#include "StructUserDef.h"
#include "ProtUserDefRun.h"
#include "ProtUserFuncRun.h"


// ==========================================================================
//	関数宣言
// ==========================================================================
short NotSendReceiveData( PBYTE pbGetBuf );

// ==========================================================================
//	変数宣言
// ==========================================================================



// ==========================================================================
//
// 機能		:	プロコン機能On処理（OnEvent）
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
short	PRCNCOMMOnEvent (
		void			*pvPnlHndl)		// ユーザ部品インターフェース構造体
{
	PPANEL_USER_DLL	pPnlData = (PPANEL_USER_DLL) pvPnlHndl;
	PUD_PRCN_COMM	pudtBuf, pudtBufx;	// ユーザデータの構造体
	DWORD			lwSize;				// ユーザデータのサイズ
	short			nSts = 0;
	UINT			ulFunc;

	/// ユーザ関数のデータポインタを取得する
	pudtBuf = (PUD_PRCN_COMM)IPSSGetMyExUsrData(pPnlData, &lwSize, (void**)&pudtBufx);
#ifdef _LINUX
	ulFunc = pudtBuf->unFuncID;
	IPSSChgEndian32( (long *)&ulFunc );
#endif /*LINUX*/

	TRACE1(("ID = %d\n", pudtBuf->unFuncID));

	return (nSts);

}

// ==========================================================================
//
// 機能		:	プロコン機能Timer処理（Timer）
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
short	PRCNCOMMTimer (
		void			*pvPnlHndl)		// ユーザ部品インターフェース構造体
{
	PPANEL_USER_DLL	pPnlData = (PPANEL_USER_DLL) pvPnlHndl;
	PUD_PRCN_COMM	pudtBuf, pudtBufx;	// ユーザデータの構造体
	DWORD			lwSize;				// ユーザデータのサイズ
	short			nSts = 0;
	UINT			ulFunc;
	BYTE			cRcvBuf[256];
	short			nSize = 0;
	long			lWaitTime;

	/// ユーザ関数のデータポインタを取得する
	pudtBuf = (PUD_PRCN_COMM)IPSSGetMyExUsrData(pPnlData, &lwSize, (void**)&pudtBufx);
#ifdef _LINUX
	ulFunc = pudtBuf->unFuncID;
	IPSSChgEndian32( (long *)&ulFunc );
#endif /*LINUX*/

	// ここでレスポンスタイムアウトチェックと処理を行う
	lWaitTime = Pr_GetWaitTime();
	if ( lWaitTime >= 1000 ){
		TRACE1(("\n\n ----- Pr_RetryCommand (Time=%ld) -----\n\n\n",
				lWaitTime));
		Pr_RetryCommand();
	}	

	return (nSts);

}

// ==========================================================================
//
// 機能		:	コマンドテキスト送信
//
// 返り値	:	 0:正常終了
//				負:エラー
//
// 機能説明	:	PLCへコマンドテキストを送信する
//
// 備考		:	
//
// ==========================================================================
int		SendCommandText (
		BYTE			*pcCmd,			// 送信コマンド
		int				nSndSize)		// コマンドサイズ（バイト数）
{
	return (0);
}

// ==========================================================================
//
// 機能		:	コマンドテキスト受信
//
// 返り値	:	 0:正常終了
//				負:エラー
//
// 機能説明	:	PLCからのコマンドテキストを受信する
//
// 備考		:	
//
// ==========================================================================
int		ReceiveCommandText (
		)
{
	return (0);
}

// ==========================================================================
//
// 機能		:	送信テキスト生成
//
// 返り値	:	 0:正常終了
//				負:エラー
//
// 機能説明	:	PLCへの送信テキストを生成する
//
// 備考		:	
//
// ==========================================================================
#ifndef _LINUX
extern "C" __declspec(dllexport)
#endif /*LINUX*/
int		MakeCommandText (
		BYTE			*pcCmd,			// 送信コマンド
		int				nCmdSize)		// コマンドサイズ（バイト数）
{
	ASSERT(pcCmd != NULL);
	ASSERT(nCmdSize >= 0);

	BYTE			*pcSndFmt;			// 送信データ
	BYTE			cBcc = 0;			// BCCデータ
	int				nSndSize;			// 送信データサイズ
	int				nRsts = 0;			// リターンステータス

	/// 送信用テキストフォーマットを生成する
	pcSndFmt = (BYTE *)calloc( nCmdSize+1, sizeof(BYTE) );
	for ( nSndSize=0 ; nSndSize<nCmdSize ; nSndSize++ ) {
		cBcc ^= *(pcCmd+nSndSize);
		*(pcSndFmt+nSndSize) = *(pcCmd+nSndSize);
	}
	*(pcSndFmt+nSndSize) = cBcc;

	/// 生成した送信テキストを送信する
	SendCommandText( pcSndFmt, nSndSize);

	free( pcSndFmt );

	return ( nRsts );

}

// ==========================================================================
//
// 機能		:	BCCチェック
//
// 返り値	:	 0:正常終了
//				負:エラー
//
// 機能説明	:	受信したテキストのBCCをチェックする
//
// 備考		:	
//
// ==========================================================================
int		CheckBccData (
		BYTE			*pcRcv,			// 受信データ
		short			nRcvSize)		// コマンドサイズ（バイト数）
{
	ASSERT(pcRcv != NULL);
	ASSERT(nRcvSize >= 0);

	BYTE			cBcc = 0;			// BCCデータ
	int				nNum;				// 

	/// 受信テキストからBCCを生成する
	for ( nNum=0 ; nNum<nRcvSize-1 ; nNum++ ) {
		cBcc ^= *(pcRcv+nNum);
	}

	TRACE1(("BCC Check ! (Buf[0]=%02X, cBcc=%02X)\n\n", *pcRcv, cBcc));
	/// 生成したBCCと受信したBCCを比較する
	if ( *(pcRcv+nNum) == cBcc )
		return (0);			// BCC OK!
	else
		return (-1);		// BCC NG!!!

}
