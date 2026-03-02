// ==========================================================================
// @(h) ProtFinsMes.h 			ver 01.00 ( 2000.02.21 清水 剛 )

// @(s)
// ユーザ関数Run用ヘッダー
// 本ファイルはユーザ関数部品の関数の
// プロトタイプに関するヘッダーファイルである。
//
// ==========================================================================

#ifndef _FINSMESSAGE_H_INC
#define _FINSMESSAGE_H_INC 1

#include "StructDevMon.h"

// ==========================================================================
//	プロトタイプ宣言
// ==========================================================================
short GetFinsMessage( char *pRcvData, char *pFinsMes );
short GetCipMessage( char *pRcvData, short rcvSize, char *pCipDspMsg );
/* デバイスモニタ用メッセージ作成処理 2000.10.05 */
short GetFinsMessageDm( PUF_DMON_INFO pDmon, char *pRcvData, TCHAR *pFinsMes, short nSize, short nErrCancel );
void  InitFinsMessage();
// short InitFinsMessageFromFile( char *pFileName );

#endif								// _FINSMESSAGE_H_INC
