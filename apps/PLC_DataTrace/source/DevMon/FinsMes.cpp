// ============================================================================
// @(h) FinsMes.cpp 		ver 01.01 ( 2000.10.05 清水　剛 )
// @(h) FinsMes.cpp 		ver 01.00 ( 2000.02.21 清水　剛 )

// @(s)
// FinsGateway通信結果の文字列を返す
//
// ============================================================================

// 2000.10.05	デバイスモニタ用異常メッセージ生成関数追加
// 2000.10.18	送信サイズ-1の場合はアドレス異常でｴﾗｰｺｰﾄﾞはDEV種別クリアとした
// 2000.10.25	故障情報でエラーの場合は解除失敗のメッセージを表示する
/// [NSV800] 20080324 デバイスモニタのCJ2対応
// ============================================================================

#include "nsbs.h"
#ifdef _NS_RUN	/*以下、NS本体ﾗﾝでの使用*/
#include <windows.h>
#include <winuser.h>
#include <tchar.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Run.h"
#include "host.h"
#include "ProtFinsMes.h"
#include "Apt_CommRun.h"
#include "StructDevMon.h"
#else	/*#ifdef _NS_RUN*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define _OPT_PROTOS
#include <modes.h>

#include "genifa.h"
#include "gtchar.h"
#include "gprivate.h"
#include "gwin.h"
#include "gevent.h"
#include "StructDevMonForGen.h"
#include "apt2api.h"

#ifdef NB_V1
#include "utl_win.h"
#include "WINNLS.h"
#else
#include "winemu.h"
#endif
#ifndef NB_V1
#include "vlaevnt.h"
#else
#include "VLA_WIN.h"
#endif

#include "GResource.h"
#include "GPLC_DATATRACE_XGA_GUIStateScreen.h"
#endif	/*#ifdef _NS_RUN*/


//long GetCsvDat( char *cSrc, char *cRcv, short nNo, short nflg );

#ifdef _NS_RUN	/*以下、NS本体ﾗﾝでの使用*/
#define CNT_FINS_MAINCODE	18
#define CNT_FINS_SUBCODE	1
#endif	/*#ifdef _NS_RUN*/

// ==========================================================================
//	変数宣言
// ==========================================================================
extern char cDmonDevNam[37][8];	// DmonMain.hに定義されたデバイス種別名 */

#ifdef _NS_RUN	/*以下、NS本体ﾗﾝでの使用*/
static struct FINS_RES_MES {
	BYTE bMainCode;		// メインレスポンスコード
	BYTE bSubCode;		// サブレスポンスコード
	char cFinsMes[62];	// メッセージ
} FinsMes[CNT_FINS_MAINCODE + CNT_FINS_SUBCODE] = {
		/* メインコード　17種類 */
		{	0x00, 0x00, "正常終了"					}//0
	,	{	0x01, 0x00, "自ノード異常"				}//1
	,	{	0x02, 0x00, "相手ノード異常"			}//2,
	,	{	0x03, 0x00, "コントローラ異常"			}//3
	,	{	0x04, 0x00, "サポート外設定異常"		}//4
	,	{	0x05, 0x00, "ルーチング異常"			}//5
	,	{	0x10, 0x00, "コマンドフォーマット異常"	}//6
	,	{	0x11, 0x00, "パラメータ異常"			}//7
	,	{	0x20, 0x00, "読み出し不可"				}//8
	,	{	0x21, 0x00, "書き込み不可"				}//9
	,	{	0x22, 0x00, "動作モード不一致"			}//10
	,	{	0x23, 0x00, "該当ユニット無し"			}//11
	,	{	0x24, 0x00, "開始／停止実行不可"		}//12
	,	{	0x25, 0x00, "ユニット異常"				}//13
	,	{	0x26, 0x00, "コマンドエラー"			}//14
	,	{	0x30, 0x00, "アクセス管理エラー"		}//15
	,	{	0x40, 0x00, "アボート"					}//16
	,	{	0x7F, 0x00, "通信異常"					}//17
	/* サブコード　??種類 (メインコード昇順}を前提とする) */
	,	{	0x02, 0x05, "レスポンスタイムアウト"	}//18
};

static const struct CIP_RES_MES {
	BYTE	bAddLen;		// アディショナルステータスの判定バイト長(0,1,2)
	BYTE	bGenStat;		// ジェネラルステータス
	BYTE	bAddSta1;		// アディショナルステータス先頭バイト
	BYTE	bAddSta2;		// アディショナルステータス2ndバイト
	short	nMsg;			// メッセージ番号(FINSで使用しているメッセージへのインデックス)
} CipMsg[] = {
		{	0, 0x00, 0x00, 0x00, 0		}	// "正常終了"
	,	{	1, 0x01, 0x01, 0x00, 2		}	// "相手ノード異常"
	,	{	1, 0x01, 0x02, 0x00,18		}	// "レスポンスタイムアウト"
	,	{	1, 0x01, 0x03, 0x00, 5		}	// "ルーチング異常"
	,	{	0, 0x02, 0x00, 0x00, 4		}	// "サポート外設定異常"
	,	{	0, 0x03, 0x00, 0x00, 4		}	// "サポート外設定異常"
	,	{	0, 0x04, 0x00, 0x00, 4		}	// "サポート外設定異常"
	,	{	0, 0x05, 0x00, 0x00, 4		}	// "サポート外設定異常"
	,	{	0, 0x07, 0x00, 0x00, 2		}	// "相手ノード異常"
	,	{	0, 0x08, 0x00, 0x00, 4		}	// "サポート外設定異常"
	,	{	0, 0x09, 0x00, 0x00, 4		}	// "サポート外設定異常"
	,	{	0, 0x0A, 0x00, 0x00, 4		}	// "サポート外設定異常"
	,	{	0, 0x0B, 0x00, 0x00,14		}	// "コマンドエラー"
	,	{	0, 0x0C, 0x00, 0x00,10		}	// "動作モード不一致"
	,	{	0, 0x0D, 0x00, 0x00,14		}	// "コマンドエラー"
	,	{	0, 0x0E, 0x00, 0x00,14		}	// "コマンドエラー"
	,	{	2, 0x0F, 0x00, 0x01, 8		}	// "読み出し不可"
	,	{	2, 0x0F, 0x00, 0x02, 9		}	// "書き込み不可"
	,	{	2, 0x0F, 0x00, 0x03,15		}	// "アクセス管理エラー"
	,	{	0, 0x10, 0x00, 0x00,14		}	// "コマンドエラー"
	,	{	0, 0x11, 0x00, 0x00, 6		}	// "コマンドフォーマット異常"
	,	{	0, 0x12, 0x00, 0x00,14		}	// "コマンドエラー"
	,	{	0, 0x13, 0x00, 0x00, 6		}	// "コマンドフォーマット異常"
	,	{	0, 0x14, 0x00, 0x00,14		}	// "コマンドエラー"
	,	{	0, 0x15, 0x00, 0x00, 6		}	// "コマンドフォーマット異常"
	,	{	0, 0x16, 0x00, 0x00,13		}	// "ユニット異常"
	,	{	2, 0x18, 0x00, 0x03, 8		}	// "読み出し不可"
	,	{	2, 0x19, 0x00, 0x02, 9		}	// "書き込み不可"
	,	{	0, 0x1A, 0x00, 0x00, 6		}	// "コマンドフォーマット異常"
	,	{	0, 0x1B, 0x00, 0x00, 6		}	// "コマンドフォーマット異常"
	,	{	0, 0x1C, 0x00, 0x00, 6		}	// "コマンドフォーマット異常"
	,	{	0, 0x1D, 0x00, 0x00, 6		}	// "コマンドフォーマット異常"
	,	{	0, 0x1E, 0x00, 0x00, 4		}	// "サポート外設定異常"
	,	{	2, 0x1F, 0x00, 0x17, 8		}	// "読み出し不可"
	,	{	2, 0x1F, 0x00, 0x27, 9		}	// "書き込み不可"
	,	{	2, 0x1F, 0x00, 0x28, 9		}	// "書き込み不可"
	,	{	2, 0x1F, 0x00, 0x32,13		}	// "ユニット異常"
	,	{	2, 0x1F, 0x00, 0x3F,13		}	// "ユニット異常"
	,	{	0, 0x1F, 0x00, 0x00, 7		}	// "パラメータ異常"
	,	{	2, 0x20, 0x00, 0x21, 9		}	// "書き込み不可"
	,	{	0, 0x20, 0x00, 0x00, 7		}	// "パラメータ異常"
	,	{	0, 0xD0, 0x00, 0x00,13		}	// "ユニット異常"
	,	{	0, 0xD1, 0x00, 0x00,13		}	// "ユニット異常"
	,	{	0, 0xD2, 0x00, 0x00,13		}	// "ユニット異常"
	,	{	0, 0xD3, 0x00, 0x00,13		}	// "ユニット異常"
	,	{	1, 0xFF, 0x0C, 0x00, 5		}	// "ルーチング異常"			: Message Router( CIPCORE_LOCALERROR )
	,	{	2, 0xFF, 0x0D, 0x01,18		}	// "レスポンスタイムアウト" : UCMM : Retry timeout( CIPCORE_LOCALERROR )
	,	{	2, 0xFF, 0x0D, 0x02,18		}	// "レスポンスタイムアウト" : UCMM : Client request timeout( CIPCORE_LOCALERROR )
	,	{	2, 0xFF, 0x0D, 0x05, 5		}	// "ルーチング異常"			: UCMM : Not the responding server( CIPCORE_LOCALERROR )
	,	{	2, 0xFF, 0x50, 0x07, 5		}	// "ルーチング異常"			: Routing Failure on Request( CIPCORE_LOCALERROR )
	,	{	2, 0xFF, 0x50, 0x12, 5		}	// "ルーチング異常"			: Invalid Connection Path( CIPCORE_LOCALERROR )
	,	{0xFF, 0xFF, 0x00, 0x00,17		}	// "通信異常"	[0xFF==門番]：その他のエラー
};
#endif	/*#ifdef _NS_RUN*/

// ==========================================================================
//
// 機能		: デバイスモニタ用ＦＩＮＳ通信エラーコメント取得
//
// ==========================================================================
short GetFinsMessageDm(
	PUF_DMON_INFO	pDmInf,
	char*			pRcvData,
	TCHAR*			pFinsMes,
	short			nBytes,
	short			nSize,
	short			nErrCancel )
{
	BYTE	MainCode;				// メインレスポンスコード
	BYTE	SubCode;				// サブレスポンスコード
	BYTE	MbCode = 0;				// メールボックスコード
	BYTE	TypeCheck;				// 種別チェック
	TCHAR	szBuff[STRING_MAX_CHAR];// 文字列取得バッファ
	char	cHost[32];
	char	cAddr[32];
	char	cCode[32];
	char	cBuff[STRING_MAX_CHAR];	// ワークバッファ
	char	cMsg[STRING_MAX_CHAR*2] = {0};

	/* パラメータチェック */
	if ( pDmInf   == NULL ) return( -1 );
	if ( pRcvData == NULL ) return( -1 );
	if ( pFinsMes == NULL ) return( -1 );

	/* レスポンスコード取得 */
	MainCode = (BYTE)pRcvData[2] & 0x7F;
	SubCode  = (BYTE)pRcvData[3] & 0x3F;

	/* 3225コマンドチェック 2000.09.30 */
	if ( pRcvData[0] == 0x32 && pRcvData[1] == 0x25 && MainCode == 0x00 ){
		TypeCheck = pRcvData[28] & 0x0F;
		/* Finsコマンドをパックしているかチェック */
		if ( TypeCheck == 0x0E ){
			/* 3225にパックされたレスポンスコード取出し */
			MainCode = (BYTE)pRcvData[28+3+10+2] & 0x7F; /* 3225+NT+FinsHead&Cmd */
			SubCode  = (BYTE)pRcvData[28+3+10+3] & 0x3F;
		}
		/* MBコマンドをパックしているかチェック */
		else if ( TypeCheck == 0x0F ){
			/* 3225にパックされたMBレスポンスコード取出し */
			MainCode = 0x00;
			SubCode  = 0x00;
			MbCode   = (BYTE)pRcvData[28+2+3]; /* 3225+NT+MBRes */
		}
	}

	/* 共通情報取得 2000.10.05 ***********************************************/
	/* ホスト名称 */
	LoadString( 0, IDS_DMON_ERRMES1, szBuff, sizeof(szBuff) );
	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szBuff, -1, (LPSTR)cBuff, STRING_MAX_CHAR, NULL, NULL);
	sprintf( cHost, cBuff, pDmInf->uf_Adr.cHostName );
	/* アドレス */
	if ( pDmInf->nDevType != LDEV_NON ){
		LoadString( 0, IDS_DMON_ERRMES2, szBuff, sizeof(szBuff));
		WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szBuff, -1, (LPSTR)cBuff, STRING_MAX_CHAR, NULL, NULL);
		sprintf( cAddr, cBuff, cDmonDevNam[pDmInf->nDevType], pDmInf->wMonAdr );
	} else {
		cAddr[0] = 0x00;
	}
	/* コード */
	if ( MbCode == 0 ){
		LoadString( 0, IDS_DMON_ERRMES3, szBuff, sizeof(szBuff));
		WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szBuff, -1, (LPSTR)cBuff, STRING_MAX_CHAR, NULL, NULL);
		sprintf( cCode, cBuff, MainCode, SubCode );
	} else {
		cCode[0] = 0x00;
	}

	/* メッセージ文字列種別確認 **********************************************/
	/* コマンド未作成 */
	if ( nSize < 0 ){
		LoadString( 0, IDS_DMON_FINS_0, pFinsMes, nBytes );
		MainCode = DMERR_DEVCLR;	/* CHクリア */
	}
	/* 送信異常 */
	else if ( nSize == 0 ){
		LoadString( 0, IDS_DMON_FINS_0, pFinsMes, nBytes );
		MainCode = DMERR_HOSTCLR;	/* ホストクリア */
	}
	/* 設定異常 */
	else if ( MainCode == 0x11 && SubCode == 0x01 ||
			  MainCode == 0x11 && SubCode == 0x03 ||
			  MainCode == 0x11 && SubCode == 0x04 ||
			  MbCode   == 0x01 ){
		if ( pDmInf->nSwBoxMes ){	/* SwitchBoxで設定異常の場合 2002.10.11 */
			LoadString( 0, IDS_DMON_FINS_8, szBuff, sizeof(szBuff) );
			MainCode = DMERR_DEVCLR;	/* CHクリア */
		} else if ( nErrCancel == 2 ){	/* 故障解除処理の場合 2000.10.25 */
			LoadString( 0, IDS_DMON_FINS_7, szBuff, sizeof(szBuff) );
			if ( MbCode ) MainCode = MbCode;	/* MBの場合エラーコードを返す */
		} else {
			LoadString( 0, IDS_DMON_FINS_1, szBuff, sizeof(szBuff) );
			MainCode = DMERR_DEVCLR;	/* CHクリア */
		}
		WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szBuff, -1, (LPSTR)cBuff, STRING_MAX_CHAR, NULL, NULL);
		sprintf( cMsg, cBuff, cHost, cAddr, cCode );
		MultiByteToWideChar(0, 0, cMsg, -1, pFinsMes, nBytes/sizeof(pFinsMes[0]));
	}
	/* タイムアウト */
	else if ( MainCode == 0x02 && SubCode == 0x05 ){
		LoadString( 0, IDS_DMON_FINS_2, szBuff, sizeof(szBuff) );
		WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szBuff, -1, (LPSTR)cBuff, STRING_MAX_CHAR, NULL, NULL);
		sprintf( cMsg, cBuff, cCode );
		MultiByteToWideChar(0, 0, cMsg, -1, pFinsMes, nBytes/sizeof(pFinsMes[0]));
		MainCode = DMERR_RETRY;		/* リトライ */
	}
	/* 書き込み不可 */
	else if ( MainCode == 0x21 && SubCode == 0x01 ||
			  MainCode == 0x21 && SubCode == 0x02 ||
			  MainCode == 0x21 && SubCode == 0x03 ||
			  MbCode   == 0xA1 ){
		if ( nErrCancel == 2 ){	/* 故障解除処理の場合 2000.10.25 */
			LoadString( 0, IDS_DMON_FINS_7, szBuff, sizeof(szBuff) );
		} else {
			LoadString( 0, IDS_DMON_FINS_3, szBuff, sizeof(szBuff) );
		}
		WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szBuff, -1, (LPSTR)cBuff, STRING_MAX_CHAR, NULL, NULL);
		sprintf( cMsg, cBuff, cHost, cAddr, cCode );
		MultiByteToWideChar(0, 0, cMsg, -1, pFinsMes, nBytes/sizeof(pFinsMes[0]));
		if ( MbCode ) MainCode = MbCode;	/* MBの場合エラーコードを返す */
	}
	/* アクセス不可 */
	else if ( MainCode == 0x30 && SubCode == 0x01 ||
			  MbCode   == 0xB0  ){
		LoadString( 0, IDS_DMON_FINS_4, szBuff, sizeof(szBuff) );
		WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szBuff, -1, (LPSTR)cBuff, STRING_MAX_CHAR, NULL, NULL);
		sprintf( cMsg, cBuff, cHost, cAddr, cCode );
		MultiByteToWideChar(0, 0, cMsg, -1, pFinsMes, nBytes/sizeof(pFinsMes[0]));
		if ( MbCode ) MainCode = MbCode;	/* MBの場合エラーコードを返す */
	}
	/* その他のエラー */
	else if ( MainCode != 0x00 && SubCode != 0x00 ||
			  MbCode   != 0x00 ){
		if ( nErrCancel == 2 ){	/* 故障解除処理の場合 2000.10.25 */
			LoadString( 0, IDS_DMON_FINS_7, szBuff, sizeof(szBuff));
			if ( MbCode ) MainCode = MbCode;	/* MBの場合エラーコードを返す */
		} else {
			LoadString( 0, IDS_DMON_FINS_5, szBuff, sizeof(szBuff) );
			MainCode = DMERR_RETRY;		/* リトライ */
		}
		WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szBuff, -1, (LPSTR)cBuff, STRING_MAX_CHAR, NULL, NULL);
		sprintf( cMsg, cBuff, cCode );
		MultiByteToWideChar(0, 0, cMsg, -1, pFinsMes, nBytes/sizeof(pFinsMes[0]));
	}

	/* 終了 *****************/
	return( (short)MainCode );
}

#ifdef _NS_RUN	/*以下、NS本体ﾗﾝでの使用関数*/
// ==========================================================================
//
// 機能		: 通信テスト用ＦＩＮＳ通信エラーコメント取得
//
// ==========================================================================
short GetFinsMessage( char *pRcvData, char *pFinsMes )
{
	BYTE	MainCode;	// メインレスポンスコード
	BYTE	SubCode;	// サブレスポンスコード
	short	nMainTbl;	// メインコードメッセージ番号
	short	nMesNo=0;	// サブコードレスポンス番号
	short	nAllCnt;	// 全メッセージ数
	short	i;			// カウンタ
	TCHAR	szTemp[32];
	char	cCode[32];

	/* パラメータチェック */
	if ( pRcvData == NULL ) return( -1 );
	if ( pFinsMes == NULL ) return( -1 );

	/* レスポンスコード取得 */
	MainCode = (BYTE)pRcvData[2] & 0x7F;
	SubCode  = (BYTE)pRcvData[3] & 0x3F;

	/* 3225コマンドチェック 2000.09.30 */
	if ( pRcvData[0] == 0x32 && pRcvData[1] == 0x25 && MainCode == 0x00 ){
		/* Finsコマンドをパックしているかチェック */
		if ( pRcvData[28] == 0x4E ){
			/* 3225にパックされたレスポンスコード取出し */
			MainCode = (BYTE)pRcvData[28+3+10+2] & 0x7F; /* 3225+NT+FinsHead&Cmd */
			SubCode  = (BYTE)pRcvData[28+3+10+3] & 0x3F;
		}
	}

	/* メインレスポンスコード検索 */
	for( i=0 ; i<CNT_FINS_MAINCODE ; i++ ){
		if ( MainCode == FinsMes[i].bMainCode ){
			nMainTbl = i;
			break;
		}
	}
	if ( i == CNT_FINS_MAINCODE ){
		nMainTbl = CNT_FINS_MAINCODE;
	}

	/* メインレスポンスコード不明 */
	if ( i == CNT_FINS_MAINCODE ){
		pFinsMes[0] = '\0';
		return( -1 );
	}

	/* サブレスポンスコード検索 */
	nAllCnt = CNT_FINS_MAINCODE + CNT_FINS_SUBCODE;
	for ( i=CNT_FINS_MAINCODE ; i<nAllCnt ; i++ ){
		if ( MainCode == FinsMes[i].bMainCode ){
			if ( SubCode == FinsMes[i].bSubCode ){
				nMesNo = i;
				break;
			}
		}
		/* 別のメインコードなら終了 */
		if ( MainCode < FinsMes[i].bMainCode ) break;
	}

	/* サブコードが無ければメインコードを使用 */
	if ( nMesNo == 0 ){
		nMesNo  = nMainTbl;
		SubCode = 0;
	}

	/* メッセージ文字列設定 */
	if ( nMesNo == CNT_FINS_MAINCODE && SubCode == 0 ){
		LoadString( NULL, IDS_FINS_MESNONE, szTemp, 32 );
		WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szTemp,
							-1, (LPSTR)cCode, 32, NULL, NULL);
		sprintf( pFinsMes, " %s [%02X %02X]", cCode, MainCode, SubCode );
	} else {
		strcpy( pFinsMes, FinsMes[nMesNo].cFinsMes );
	}

	return( (short)MainCode );
}

// ==========================================================================
//
// 機能		: 通信テスト用ＣＩＰ通信エラーコメント取得
//
// ==========================================================================
short GetCipMessage( char *pRcvData, short rcvSize, char *pCipDspMsg )
{
	BYTE	genStat;	// General Status
	BYTE	addWord;	// Additional Statusのワード長
	BYTE	addSta1;	// Additional Statusの先頭１バイト
	BYTE	addSta2;	// Additional Statusの先頭１ワード
	short	nMesNo;		// メッセージ番号
	short	i;			// カウンタ

	/* パラメータチェック */
	if ( pRcvData == NULL ) return( -1 );
	if ( pCipDspMsg == NULL ) return( -1 );

	/* レスポンスコード取得 */
	genStat = (BYTE)pRcvData[2];	// general Status
	addWord = (BYTE)pRcvData[3];	// Word Length of Additional Status
	addSta1 = (BYTE)pRcvData[4];	// 1st byte of Additional Status : addWord >= 1の場合のみ有効
	addSta2 = (BYTE)pRcvData[5];	// 2nd byte of Additional Status : addWord >= 1の場合のみ有効

	if ( rcvSize < 4 + (short)addWord ){
		strcpy( pCipDspMsg, FinsMes[17].cFinsMes );
		return	0xFF;
	}

	/* レスポンスコード検索 */
	nMesNo = 17;	// 検索にヒットしない場合、その他のエラーとして「通信異常」を表示
	for( i = 0 ; CipMsg[i].bAddLen != 0xFF ; i++ ){
		if ( genStat == CipMsg[i].bGenStat ){
			// General Statusが一致
			if ( 0 == CipMsg[i].bAddLen ){
				// General Statusのみでの判定条件ならOK
				nMesNo = CipMsg[i].nMsg;
				TRACE4(("GetCipMessage#[i=%d]:Len=0:Gen=%02X:Msg=%d\n",i, genStat, nMesNo ));
				break;
			}else if ( addWord >= 1){
				// Additional Statusが1ワード以上存在している
				if ( addSta1 != CipMsg[i].bAddSta1 ){
					// Additional Statusの先頭バイトが不一致ならNG
					continue;
				}
				if ( 1 == CipMsg[i].bAddLen ){				// 1バイト目だけでよければOK
					nMesNo = CipMsg[i].nMsg;
					TRACE4(("GetCipMessage#[i=%d]:Len=1:Gen=%02X:Add=%02X:Msg=%d\n",i, genStat, addSta1, nMesNo ));
					break;
				}else if (addSta2 != CipMsg[i].bAddSta2 ){	// 2バイト目も一致してればOK
					nMesNo = CipMsg[i].nMsg;
					TRACE4(("GetCipMessage#[i=%d]:Len=2:Gen=%02X:Add=%02X:%02X:Msg=%d\n",i, genStat, addSta1, addSta2, nMesNo ));
					break;
				}
			}
		}
	}

	strcpy( pCipDspMsg, FinsMes[nMesNo].cFinsMes );

	return	(short)genStat;
}

// ==========================================================================
//
// 機能		: Ｆｉｎｓエラー名称初期化
//
//	指定ファイルより内部メモリにメッセージ情報を取り込む
//
//　サブレスポンスコード[00]のメッセージが先頭から昇順に準備されること（17種類）
//	サブレスポンスメッセージは「Main-Sub」の順で昇順で準備されること
//
// ==========================================================================
void InitFinsMessage()
{
	TCHAR	szTemp[64];
	short	i;			// カウンタ

	/* メインコード別のメッセージ初期化 */
	for( i=0 ; i<CNT_FINS_MAINCODE ; i++ ){
		LoadString( NULL, IDS_FINS_MES0000+i, szTemp, 62 );
		WideCharToMultiByte( CP_ACP, WC_COMPOSITECHECK, szTemp, -1, (LPSTR)FinsMes[i].cFinsMes, 62, NULL, NULL);
	}

	/* メインコード別のメッセージ初期化 */
	for( i=0 ; i<CNT_FINS_SUBCODE ; i++ ){
		LoadString( NULL, IDS_FINS_MES0205+i, szTemp, 62 );
		WideCharToMultiByte( CP_ACP, WC_COMPOSITECHECK, szTemp, -1, (LPSTR)FinsMes[CNT_FINS_MAINCODE+i].cFinsMes, 62, NULL, NULL);
	}
}
#endif	/*#ifdef _NS_RUN*/
