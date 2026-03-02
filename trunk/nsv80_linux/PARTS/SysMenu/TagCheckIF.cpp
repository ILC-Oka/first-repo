// ============================================================================
// @(h) TagCheckIF.cpp 		ver 00.00 ( 2008.02.07 Nobuhiro Ii )

// @(s)
// Ethernet IP通信のタグ通信機能で、PLC側のTag ListとNS側のTag Listが異なったとき
// System Menuから解決に行きます。
// 本ファイルはそのシステムメニュー関連画面で使用する関数を集めたものです。
//
// 2008.02.07 作成
//
// ============================================================================
#include "TagCheck.h"


/**
 * TgChkStartTagCheck \n
 * 前回のタグ照合結果ファイルを削除し、タグ照合を開始します。
 * CPROCにタグ照合サービスをリクエストします。
 * @in		void*	dllHandle 	DLLハンドル \n
 * @return	void \n
 * @see		 \n
 * @todo
 */
void	TgChkStartTagCheck(void* dllHandle)
{
	int	retValue=0;

	/// タグ解決結果ファイルを削除します。
	PNLTgChkDeleteTagCheckResult();

	/// 解決が必要なホストがあるか確認し、あるならタグ解決を開始します。
	PNLTgChkGetHostAndSendTagCheckCommand(dllHandle);
}


/**
 * TgChkRefreshTagCheck \n
 * タグ照合中にプログレスバーを更新します。
 * @in		void*	dllHandle 	DLLハンドル \n
 * @return	void \n
 * @see		 \n
 * @todo
 */
void	TgChkRefreshTagCheck(void* dllHandle)
{
	PNLTgChkCheckProgressAndUpdatePanel(dllHandle);
}

