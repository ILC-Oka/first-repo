/** @file	PNLLD_.h

	@brief	PNLLD.cppから移動したものに対するヘッダーファイル
	@note	2007.09.19 PNLLD.hでmes_common.hをincludeするとビルドを通らなくなるために新規作成 \n
*/
#ifndef __PNLLD____H__
#define __PNLLD____H__

// 2007.09.20 PNLLD.cppにstaticであったものをソース分割のためにヘッダに移動
// ただし他の箇所（FINSフォルダ内以外）では使用しないこと。（必要な処理はPANEL_RUN_GLOBALに関数ポインタを保持している）
#include "mes_common.h"
using namespace CprocMessage;

/// V6以前のSBSW設定取得関数
void getSbSwConfig( SB_SW_Data *sbswData, Com_Config *comData );

/// V6以降のSBSW設定取得関数
void getSbSwConfigV6( SB_SW_Data *sbswData, Com_Config *comData );

/// ホスト名の取得
BOOL GetHostName( void *pHandle, WORD wHostID, HOST *hData );

/// FINSネットワークアドレスからのホストIDの取得
short NetAddr2HostID( short sSNA, short sSA1, short sSA2 );

/// ホストIDからホスト情報の取得
BOOL GetHostFromHostID( WORD wHostID, HOST *hData );

#endif //__PNLLD____H__
