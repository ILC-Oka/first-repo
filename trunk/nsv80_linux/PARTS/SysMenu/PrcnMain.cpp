// ============================================================================
// @(h) PrcnMain.cpp		ver 01.00 ( 2000.02.08 清水　剛 )

// @(s)
// プロコン画面用関数群
// 本ファイルはプロコン画面用の
// ラン用関数を集めたものである。
//
// ============================================================================
/// [NSV800] 20080324 デバイスモニタのCJ2対応：定数リネーム、不要変数削除
#include "runv3commoninclude.h"
#define DPRN
//#include "nsbs.h"
//#include <windows.h>
//#include <winuser.h>
//#include <tchar.h>
//#include <stdio.h>
//#include <stdlib.h>
//#include <string.h>
//#include <winemu.h>
//#include "Genifa.h"
//#include "GService.h"
//#include "Run.h"
//#include "IPSSRun.h"
// Host情報関連
#include "host.h"

#include "Apt_CommRun.h"
#include "StructUserFunc.h"
#include "ProtUserFuncRun.h"
#include "StructPrcnComm.h"
#include "StructDevMon.h"
#include "ComuConf.h"		
#include "resource.h"

#include "apthwchk.h"

// ==========================================================================
//	関数宣言
// ==========================================================================
short NotSendReceiveData( PBYTE pbGetBuf );
BOOL ExtGetHostName( WORD, HOST * ); /* from "c200com.cpp" */

short SetPlcTypePr( PUF_PRCN_INFO pPrcnINFO, char *pPlcNam, short nPort );

// ==========================================================================
//	変数宣言
// ==========================================================================
UF_PRCN_CONF	*pPrcnConf;
extern COMMON_DATA 		*wincmn;			// OS-9専用共通データモジュール

// ==========================================================================
//
// 機能		:	プロコン情報領域取得
//
// 返り値	:	成功：０、失敗：－１、プロコン接続ＰＬＣ無し
//
// 機能説明	:	デバイスモニタ用の共通領域を確保する
//
// ==========================================================================
int		Pr_Init()
{
	char	cData[256];		// ワーク領域
	char	*pBuf;			// ＩＮＩ読み込み領域
	short	nNtlk = 0;		// NTLink情報
	short	nret;			// 戻り値

	// デバイスモニタ領域取得
	if ( pPrcnConf == NULL ){
		pPrcnConf = (UF_PRCN_CONF *)malloc( sizeof(UF_PRCN_CONF) );
		if ( pPrcnConf == NULL ) return( -1 );
	}
	memset( pPrcnConf, 0x00, sizeof(UF_PRCN_CONF) );

	/* FgwAPT.iniからFinsGateway通信サービス情報を取得する */
	pBuf = (char *)malloc(1024);
	if ( pBuf == NULL ) return(-1);
	GetIniData( CmuIni[0], pBuf );
	TRACE1(("PRCN : ComuInf GetIniData\n"));
	pPrcnConf->nSerialA = GetSerialA( pBuf );
	pPrcnConf->nSerialB = GetSerialB( pBuf );

	/* シリアルポートＡの通信種別取得 */
	if ( pPrcnConf->nSerialA == PRT_NTLK1 ){		/*A*/
		pPrcnConf->nPort = 0;
		VLA_EvntWrite( SMEM_OM_SYS, AD_PRCNPORT, 1, &pPrcnConf->nPort );
		nret = 0;
		pPrcnConf->uf_PrcnInf[0].nNet  = 116;	/* 固定 */
		pPrcnConf->uf_PrcnInf[0].nNode = 4;		/* 固定 */
		pPrcnConf->uf_PrcnInf[0].nUnit = 21;	/* 固定 */
		GetIniData( CmuIni[3], pBuf );
		GetCsvDat( pBuf, cData, 3, 0 );		/* NT Link形式取出し */
		if ( cData[2] == 'N' || cData[2] == 'n' ){
			pPrcnConf->nSerialA = PRT_NTLKN;	/* 1:nなら３に設定 *//*A*/
			GetCsvDat( pBuf, cData, 4, 0 );		/* 号機番号 */
			if ( cData[0] != '0' ) nret = -1;
		}
		if ( nret == 0 ){
			GetCsvDat( pBuf, cData, 5, 0 );		/* PLCタイプ取出し */
			pPrcnConf->uf_PrcnInf[0].nPrtType = pPrcnConf->nSerialA;
			nNtlk = SetPlcTypePr( &pPrcnConf->uf_PrcnInf[0], cData, 0 );
		}
	}

	/* シリアルポートＢの通信種別取得 */
	if ( pPrcnConf->nSerialB == PRT_NTLK1 ){		/*A*/
		/* シリアルＢが接続されていて、シリアルＡは未接続の場合 */
		if ((pPrcnConf->nSerialA != PRT_NTLK1) &&	/*A*/
			(pPrcnConf->nSerialA != PRT_NTLKN)) {	/*A*/
			pPrcnConf->nPort = 1;
			VLA_EvntWrite( SMEM_OM_SYS, AD_PRCNPORT, 1, &pPrcnConf->nPort );
		}
		nret = 0;
		pPrcnConf->uf_PrcnInf[1].nNet  = 117;	/* 固定 */
		pPrcnConf->uf_PrcnInf[1].nNode = 5;		/* 固定 */
		pPrcnConf->uf_PrcnInf[1].nUnit = 25;	/* 固定 */
		GetIniData( CmuIni[7], pBuf );
		GetCsvDat( pBuf, cData, 3, 0 );
		if ( cData[2] == 'N' || cData[2] == 'n' ){
			pPrcnConf->nSerialB = PRT_NTLKN;	/* 1:nなら３に設定 *//*A*/
			GetCsvDat( pBuf, cData, 4, 0 );		/* 号機番号 */
			if ( cData[0] != '0' ) nret = -1;
		}
		if ( nret == 0 ){
			GetCsvDat( pBuf, cData, 5, 0 );		/* PLCタイプ取出し */
			pPrcnConf->uf_PrcnInf[1].nPrtType = pPrcnConf->nSerialB;
			nNtlk += SetPlcTypePr( &pPrcnConf->uf_PrcnInf[1], cData, 1 );
		}
	}

	TRACE1(("PRCN NetInfo A=%d, B=%d\n",
			pPrcnConf->nSerialA, pPrcnConf->nSerialB));
	if ( nNtlk == 0 ){		/* 接続可能なNT Link形式がなければ領域解放 */
		free( pPrcnConf );
		pPrcnConf = NULL;
		TRACE1(("プロコン機能対応機器の接続設定無し\n"));
		return( 0 );
	}

	return( 1 );
}

// ==========================================================================
//
// 機能		:	プロコン初期処理
//
// 返り値	:	プロコン可能：１、プロコン不可：０
//
// 機能説明	:	プロコン接続可能ＰＬＣチェック選択
//
// ==========================================================================
short SetPlcTypePr(
	PUF_PRCN_INFO pPrcnInfo,		// プロコン情報構造体
	char *pPlcNam,                  // ＰＬＣ名称
	short nPort )                   // 通信ポート種別
{
	ASSERT(pPrcnInfo != NULL);

//	BYTE		cData[64];
	short		nPLC;
	short		nNtlk = 0;
	int			nret;

	nret = strncmp( pPlcNam, PLCTYPE_CS1, 2 );
	if ( nret == 0 ) nPLC = OMPLC_CS1;         /* CS1 */
	else{
		nret = strncmp( pPlcNam, PLCTYPE_CV, 2 );
		if ( nret == 0 ) nPLC = OMPLC_CV;      /* CV  */
		else{
			nPLC = OMPLC_C;                    /* C   */
		}
	}
	pPrcnInfo->nPlcType = nPLC;

	/* ===== CS1ｼﾘｰｽﾞ =================================== */
	if ( nPLC == OMPLC_CS1 ){
		/* NTLink 1:1 */
		if ( pPrcnInfo->nPrtType == PRT_NTLK1 ){
			pPrcnInfo->nPrtType = PLC_FINS_NT11;
		}
		else{
			pPrcnInfo->nPrtType = PLC_FINS_NT1N;
		}
		pPrcnInfo->nFlg = 1;
		nNtlk = 1;
	}
	/* ===== CVｼﾘｰｽﾞ （未対応）========================== */
	/* ===== Cｼﾘｰｽﾞ ===================================== */
	else if ( nPLC >= OMPLC_C ){
		/* NTLink 1:1 */
		if ( pPrcnInfo->nPrtType == PRT_NTLK1 ){
			pPrcnInfo->nPrtType = PLC_MBOX_NT11;
		}
		nNtlk = 1;
		pPrcnInfo->nFlg = 1;
	}

	return( nNtlk );
}

// ==========================================================================
//
// 機能		:	プロコン起動処理
//
// 返り値	:	設定完了：０
//
// 機能説明	:	プロコンバスに返納するための初期通信を行う
//
// ==========================================================================
int		Pr_ChgPrcnBus()
{
	char			cFinsCmd[256];
	char			cRcvData[256];
	short			nSize;
	short			nret;
	PUF_PRCN_INFO	pPrcnInf = &pPrcnConf->uf_PrcnInf[pPrcnConf->nPort];
	
	short nChk = 1;

	/* ===== ポートをＲｅｍｏｔｅＵＡＲＴへ変更 ===== */
	if ( pPrcnConf->nPort == 0 ){
		pPrcnInf->nNet  = 116;	/* 固定 */
		pPrcnInf->nNode = 4;	/* 固定 */
		pPrcnInf->nUnit = 21;	/* 固定 */
	}
	else{
		pPrcnInf->nNet  = 117;	/* 固定 */
		pPrcnInf->nNode = 5;	/* 固定 */
		pPrcnInf->nUnit = 25;	/* 固定 */
	}

	/* 1-1) RemoteUARTへ強制接続する */
	TRACE1(("Fs_RUT_ConnectF\n"));
	nSize = Fs_RUT_ConnectF( cFinsCmd, 0, 0, 51 );
if ( nChk ){
short j;
printf( "Snd = " );
for( j=0 ; j<nSize ; j++ ) printf( "%02X ", (BYTE)cFinsCmd[j] );
printf( "\n" );
}
	nret = FinsSndRcvPr( pPrcnInf, cFinsCmd, nSize, cRcvData );
if ( nChk ){
short j;
printf( "Rcv = " );
for( j=0 ; j<nSize+10 ; j++ ) printf( "%02X ", (BYTE)cRcvData[j] );
printf( "\n" );
}
	if ( nret != 0 ) return( -1 );
	nret = Fr_3225Stat( cRcvData );
	if ( nret > 2 ){
		return( -2 );
	}

	/* 1-2) RemoteUARTの通信条件をプロコンモードへ変換する */
	TRACE1(("Fs_RUT_ChgPrcnbusF\n"));
	nSize = Fs_RUT_ChgPrcnbus( cFinsCmd, pPrcnInf->nPrtType );
if ( nChk ){
short j;
printf( "Snd = " );
for( j=0 ; j<nSize ; j++ ) printf( "%02X ", (BYTE)cFinsCmd[j] );
printf( "\n" );
}
	nret = FinsSndRcvPr( pPrcnInf, cFinsCmd, nSize, cRcvData );
if ( nChk ){
short j;
printf( "Rcv = " );
for( j=0 ; j<nSize+10 ; j++ ) printf( "%02X ", (BYTE)cRcvData[j] );
printf( "\n" );
}
	if ( nret != 0 ) return( -1 );
	nret = Fr_3225Stat( cRcvData );
	if ( nret > 2 ){
		return( -2 );
	}

	/* 1-3) プロコン終了コマンドをPLCへ発行する */
	TRACE1(("Fs_EndPrcnbus\n"));
	nSize = Fs_EndPrcnbus( cFinsCmd );
	pPrcnInf->nTimeOut = 1;
if ( nChk ){
short j;
printf( "Snd = " );
for( j=0 ; j<nSize ; j++ ) printf( "%02X ", (BYTE)cFinsCmd[j] );
printf( "\n" );
}
	nret = FinsSndRcvPr( pPrcnInf, cFinsCmd, nSize, cRcvData );
if ( nChk ){
short j;
printf( "Rcv = " );
for( j=0 ; j<nSize+10 ; j++ ) printf( "%02X ", (BYTE)cRcvData[j] );
printf( "\n" );
}
	if ( nret != 0 ) return( -1 );
	if ( pPrcnInf->nTimeOut == 1 ){
		nret = Fr_3225Stat( cRcvData );
		if ( nret > 2 ){
			return( -2 );
		}
	}
	pPrcnInf->nTimeOut = 0;

	/* 1-5) RemoteUARTへ強制接続解除する */
	TRACE1(("Fs_RUT_DisconnectF\n"));
	nSize = Fs_RUT_DisconnectF( cFinsCmd );
if ( nChk ){
short j;
printf( "Snd = " );
for( j=0 ; j<nSize ; j++ ) printf( "%02X ", (BYTE)cFinsCmd[j] );
printf( "\n" );
}
	nret = FinsSndRcvPr( pPrcnInf, cFinsCmd, nSize, cRcvData );
if ( nChk ){
short j;
printf( "Rcv = " );
for( j=0 ; j<nSize+10 ; j++ ) printf( "%02X ", (BYTE)cRcvData[j] );
printf( "\n" );
}
	if ( nret != 0 ) return( -1 );
	nret = Fr_3225Stat( cRcvData );
	if ( nret > 2 ){
		return( -2 );
	}

	/* ===== ここで一度Ｓｌｅｅｐ   ===== */
	Sleep( 100 );

	/* ===== ポートをＮＴＬＫに変更 ===== */
	if ( pPrcnConf->nPort == 0 ){
		pPrcnInf->nNet  = 111;	/* 固定 */
		pPrcnInf->nNode = 1;	/* 固定 */
		pPrcnInf->nUnit = 0;	/* 固定 */
	}
	else{
		pPrcnInf->nNet  = 112;	/* 固定 */
		pPrcnInf->nNode = 1;	/* 固定 */
		pPrcnInf->nUnit = 0;	/* 固定 */
	}

	/* 2) ﾎﾟｰﾄをNT Link に変更 */
	/*    ステータス読み出し (1:1のみ)  */
	if ( pPrcnInf->nPrtType == PLC_MBOX_NT11 ||
		 pPrcnInf->nPrtType == PLC_FINS_NT11 ){
		TRACE1(("Fs_StatRead NTlink 1:1(FinsAdr=%d.%d.%d)\n",
				pPrcnInf->nNet,pPrcnInf->nNode,pPrcnInf->nUnit));
		nSize = Fs_StatRead( cFinsCmd, pPrcnInf->nPrtType );
		if ( nChk ){
			short j;
			printf( "Snd = " );
			for( j=0 ; j<nSize ; j++ ) printf( "%02X ", (BYTE)cFinsCmd[j] );
			printf( "\n" );
		}
		nret = FinsSndRcvPr( pPrcnInf, cFinsCmd, nSize, cRcvData );
		if ( nChk ){
			short j;
			printf( "Rcv = " );
			for( j=0 ; j<nSize+10 ; j++ ) printf( "%02X ", (BYTE)cRcvData[j] );
			printf( "\n" );
		}
		if ( nret != 0 ) return( nret );
		nret = Fr_3225Stat( cRcvData );
		if ( nret > 2 ){
			return( -2 );
		}

	/* 3) ステータス読み出し結果処理 */
		TRACE1(("Fr_StatRead\n"));
		Fr_StatRead( cRcvData, &pPrcnInf->nPlcMode, pPrcnInf->nPrtType );
	}

	/* ===== ここで一度Ｓｌｅｅｐ   ===== */
	Sleep( 100 );

	/* 4) プロコンバス切換コマンド送信 */
	TRACE1(("Fs_ChgPrcnbus\n"));
	nSize = Fs_ChgPrcnbus( cFinsCmd );
	{
		short j;
		printf( "Snd = " );
		for( j=0 ; j<nSize ; j++ ) printf( "%02X ", (BYTE)cFinsCmd[j] );
		printf( "\n" );
	}
	nret = FinsSndRcvPr( pPrcnInf, cFinsCmd, nSize, cRcvData );
	{
		short j;
		printf( "Rcv = " );
		for( j=0 ; j<nSize+10 ; j++ ) printf( "%02X ", (BYTE)cRcvData[j] );
		printf( "\n" );
	}
	if ( nret != 0 ) return( -1 );

	/* 5) レスポンスでプロコンバスモードへ移ったことを確認 */
	/*    1:Nの場合はモード設定							   */
	TRACE1(("Fr_ChgPrcnbus\n"));
	nret = Fr_ChgPrcnbus( cRcvData, pPrcnInf->nPrtType );
	if ( nret < 0 ) return( -1 );
	if ( nret > 0 ) pPrcnInf->nPlcMode = nret;

	/* ===== ここで一度Ｓｌｅｅｐ   ===== */
	Sleep( 100 );

	/* ===== ポートをＲｅｍｏｔｅＵＡＲＴへ変更 ===== */
	if ( pPrcnConf->nPort == 0 ){
		pPrcnInf->nNet  = 116;	/* 固定 */
		pPrcnInf->nNode = 4;	/* 固定 */
		pPrcnInf->nUnit = 21;	/* 固定 */
	}
	else{
		pPrcnInf->nNet  = 117;	/* 固定 */
		pPrcnInf->nNode = 5;	/* 固定 */
		pPrcnInf->nUnit = 25;	/* 固定 */
	}

	/* 6) RemoteUARTを接続 */
	TRACE1(("Fs_RUT_Connect\n"));
	nSize = Fs_RUT_ConnectF( cFinsCmd, 0, 0, 51 );
	{
		short j;
		printf( "Snd = " );
		for( j=0 ; j<nSize ; j++ ) printf( "%02X ", (BYTE)cFinsCmd[j] );
		printf( "\n" );
	}
	nret = FinsSndRcvPr( pPrcnInf, cFinsCmd, nSize, cRcvData );
	{
		short j;
		printf( "Rcv = " );
		for( j=0 ; j<nSize+10 ; j++ ) printf( "%02X ", (BYTE)cRcvData[j] );
		printf( "\n" );
	}
	if ( nret != 0 ) return( -1 );
	nret = Fr_3225Stat( cRcvData );
	if ( nret > 2 ){
		return( -1 );
	}

	/* 7) RemoteUARTの通信条件をプロコンモードへ変更する 1-2)と同じ */
	TRACE1(("Fs_RUT_ChgPrcnbusF\n"));
	nSize = Fs_RUT_ChgPrcnbus( cFinsCmd, pPrcnInf->nPrtType );
	{
		short j;
		printf( "Snd = " );
		for( j=0 ; j<nSize ; j++ ) printf( "%02X ", (BYTE)cFinsCmd[j] );
		printf( "\n" );
	}
	nret = FinsSndRcvPr( pPrcnInf, cFinsCmd, nSize, cRcvData );
	{
		short j;
		printf( "Rcv = " );
		for( j=0 ; j<nSize+10 ; j++ ) printf( "%02X ", (BYTE)cRcvData[j] );
		printf( "\n" );
	}
	if ( nret != 0 ) return( -1 );
	nret = Fr_3225Stat( cRcvData );
	if ( nret > 2 ){
		return( -1 );
	}

	/* 8) 取得済みのモードでモード変更をPLCへ発行 */
	TRACE1(("Fs_RUT_SendModeChg\n"));
	nSize = Fs_RUT_SendModeChg( cFinsCmd, pPrcnInf->nPlcMode );
	{
		short j;
		printf( "Snd = " );
		for( j=0 ; j<nSize ; j++ ) printf( "%02X ", (BYTE)cFinsCmd[j] );
		printf( "\n" );
	}
	wincmn->setnCommFlag1(1);		/* プロコンバスフラグON */
	nret = FinsSndPr( pPrcnInf, cFinsCmd, nSize );
	if ( nret > 0 ){
		memcpy( pPrcnConf->bRetryBuff, cFinsCmd, nSize );
		pPrcnConf->nRetrySize = nSize;
		pPrcnConf->nRetryCnt  = 0;
		Pr_SetResTime();
	}

	/* =====  プロコンバスへの移行完了 ===== */
	return( 0 );
}

/****************************************************************************/

// ==========================================================================
//
// 機能		:	送信時間の設定（タイムアウト監視用）
//
// 返り値	:	なし
//
// ==========================================================================
void Pr_SetResTime()
{
	time_t			tTime;
	u_int32			tTick;

	_os_getime( &tTime, &tTick );
	tTick &= 0x0000FFFF;
	pPrcnConf->lSendTime = tTime % 1000;
	pPrcnConf->lSendTime *= 1000;
	pPrcnConf->lSendTime += tTick;
}

// ==========================================================================
//
// 機能		:	現在の待ち時間取得（タイムアウト監視用）
//
// 返り値	:	現在の待ち時間
//
// ==========================================================================
long Pr_GetWaitTime()
{
	time_t			tTime;			// sec時間
	u_int32			tTick;			// msec時間
	long			lNow;			// 待ち時間算出用現在時間
	long			lWait;			// 待ち時間

	// 現在時間取得
	_os_getime( &tTime, &tTick );	// 現在時間取得
	tTick &= 0x0000FFFF;
	lNow = tTime % 1000;
	lNow *= 1000;
	lNow += tTick;

	// Wait時間算出不要であれば
	printf( "Now=%ld, Send=%ld\n", lNow, pPrcnConf->lSendTime );
	if ( pPrcnConf->lSendTime == 0 ) return( 0 );

	// 待ち時間算出
	lWait = lNow - pPrcnConf->lSendTime;
	return( lWait );
}

// ==========================================================================
//
// 機能		:	プロコンでのモード変更
//
// 返り値	:	設定完了：０
//
// ==========================================================================
short Pr_ModeChange( short nMode )
{
	PUF_PRCN_INFO	pPrcn;
	BYTE			bCmd;
	char			cCmd[32];
//	char			cRcvData[256];
	short			nSize;
	short			nret;
	short			nLock;

	/* キー状態確認 */
	VLA_EvntRead ( SMEM_OM_SYS, AD_PRCNKEY, 1, &nLock );
	if ( nLock == 0 ) return( 0 );

	/* ポートによる設定取得 */
	if ( pPrcnConf->nPort == 0 ){
		pPrcn = &pPrcnConf->uf_PrcnInf[0];
	} else {
		pPrcn = &pPrcnConf->uf_PrcnInf[1];
	}

	/* モード設定 */
	if ( nMode == 0 )      bCmd = 0x06;
	else if ( nMode == 1 ) bCmd = 0x05;
	else				   bCmd = 0x03;

	nSize = Fs_PrcnCmd( cCmd, 0x90, (char *)&bCmd, 1 );

	/* コマンド送信 */
    /* レスポンスは別受信処理で受ける */
	nret = FinsSndPr( pPrcn, cCmd, nSize );
	if ( nret > 0 ){
		memcpy( pPrcnConf->bRetryBuff, cCmd, nSize );
		pPrcnConf->nRetrySize = nSize;
		pPrcnConf->nRetryCnt  = 0;
		Pr_SetResTime();
		return( 1 );
	}

	return( 0 );
}

// ==========================================================================
//
// 機能		:	プロコン処理
//
// 返り値	:	設定完了：０
//
// 機能説明	:	プロコンバスのキーコマンドを処理
//
// ==========================================================================
int Pr_PrcnKey(
	BYTE bCmd )			// キーコマンド（キーＩＤ）
{
	PUF_PRCN_INFO	pPrcn;
	char			cCmd[256];
	short			nSize;
	
	if ( pPrcnConf->nPort == 0 ) pPrcn = &pPrcnConf->uf_PrcnInf[0];
	else						 pPrcn = &pPrcnConf->uf_PrcnInf[1];

	/* コマンド作成 */
	if ( bCmd != 0 ){
		nSize = Fs_PrcnCmd( cCmd, 0x91, (char *)&bCmd, 1 );
	}
	else{
		nSize = Fs_PrcnCmd( cCmd, 0x92, (char *)&bCmd, 0 );
	}

	/* キーコマンド送信 */
	FinsSndPr( pPrcn, cCmd, nSize );

	return( 1 );
}


// ==========================================================================
//
// 機能		:	プロコン処理終了
//
// 返り値	:	設定完了：０
//
// 機能説明	:	プロコンバス
//
// ==========================================================================
int Pr_EndPrcnbus( BYTE bCmd )
{
	PUF_PRCN_INFO	pPrcn;
	char			cFinsCmd[256];
//	char			cRcvData[256];
	short			nSize;
	short			nret;
//	short			i;

	if ( pPrcnConf->nPort == 0 ) pPrcn = &pPrcnConf->uf_PrcnInf[0];
	else						 pPrcn = &pPrcnConf->uf_PrcnInf[1];

	/* プロコン終了コマンド発行 */
	nSize = Fs_EndPrcnbus( cFinsCmd );
	nret = FinsSndPr( pPrcn, cFinsCmd, nSize );
	if ( nret > 0 ){
		memcpy( pPrcnConf->bRetryBuff, cFinsCmd, nSize );
		pPrcnConf->nRetrySize = nSize;
		pPrcnConf->nRetryCnt  = 0;
		Pr_SetResTime();
		return( 1 );
	}

	return( 0 );
}

// ==========================================================================
//
// 機能		:	プロコンバスコマンド受信
//
// 返り値	:	なし
//
// ==========================================================================
void Pr_RcvCommand()
{
	BYTE			cRcvBuf[512];
	short			nSize = 0;
	short			nMakeCmd = 0;
	short			nMakeCmd2 = 0;

printf( "Rcv FinsData " );
//	nSize = NotSendReceiveData( cRcvBuf );
printf( "( Size=%d )\n", nSize );
	if ( nSize > 0 ){
		nMakeCmd = Pr_MakeCommand( cRcvBuf, nSize );
		if ( nMakeCmd >= 0 ){
{
short j;
printf( "PrcnRcv = " );
for( j=0 ; j<36 ; j++ ) printf( "%02X ", (BYTE)pPrcnConf->bCmdBuff[nMakeCmd][j] );
printf( "\n" );
}
			// 一つ前のコマンドが生成されていれば実行
			if ( nMakeCmd == 0 ) { nMakeCmd2 = 1; }
			else                 { nMakeCmd2 = 0; }
			if ( pPrcnConf->nMakeFlg[nMakeCmd2] == 1 ){
				Pr_DoCommand( pPrcnConf->bCmdBuff[nMakeCmd2] );
				pPrcnConf->nMakeFlg[nMakeCmd2] = 0;
			}

			// 作成されたコマンドを実行
			Pr_DoCommand( pPrcnConf->bCmdBuff[nMakeCmd] );
			pPrcnConf->nMakeFlg[nMakeCmd] = 0;
		}
	}
}

// ==========================================================================
//
// 機能		:	プロコンバスコマンド生成
//
// 返り値	:	0  - プロコンバスコマンドバッファNo0に生成完了
//				1  - プロコンバスコマンドバッファNo1に生成完了
//				-1 - プロコンバスコマンド生成未完了
//
// ==========================================================================
short Pr_MakeCommand(
	BYTE		*pCmd,			// Finsコマンドデータのポインタ
	short		nSize )			// Finsコマンド受信サイズ
{
	ASSERT(pCmd != NULL);
	
	short	i;
	short	nCmdCnt;
	short	nRet = -1;
	short	nBccChk;
	short	nPos;
	short	nBufNo;
	BYTE	bData;

	// Finsコマンド受信サイズチェック
	if ( nSize < 23 ) return( -1 );

	nCmdCnt = nSize - 22;
	for( i=0 ; i<nCmdCnt ; i++ ){
		bData = pCmd[22+i];

/* XXX */
		// コマンド種別未確定の場合はヘッダー情報として処理
		if ( pPrcnConf->nCmdSize == 0 ){
			switch( bData ){
				case 0x90 :		// モード変更
					printf( "モード変更取得開始\n" );
					pPrcnConf->nCmdSize = 3;
					break;
				case 0x93 :		// ブザー出力
					printf( "ブザー出力開始\n" );
					pPrcnConf->nCmdSize = 3;
					break;
				case 0x94 :		// ＬＣＤ表示
					printf( "ＬＣＤ表示開始\n" );
					pPrcnConf->nCmdSize = 36;
					break;
				case 0x06 :		// プロコンバス終了レスポンス
					printf( "プロコンバス終了\n" );
					pPrcnConf->nCmdSize = 1;
					break;
				default :
					break;
			}
			if ( pPrcnConf->nCmdSize == 0 ) continue;
			pPrcnConf->nCmdPos = 0;
		}

		// コマンドバッファにデータ設定
		if ( pPrcnConf->nCmdSize != 0 ){
			nBufNo = pPrcnConf->nCmdNo;
			nPos   = pPrcnConf->nCmdPos;
			pPrcnConf->bCmdBuff[nBufNo][nPos] = bData;
			pPrcnConf->nCmdPos += 1;
		}

		// コマンド数が異常の場合のリカバリー
		if ( pPrcnConf->nCmdPos > 36 ){
			pPrcnConf->nCmdSize = 0;
			pPrcnConf->nCmdPos  = 0;
			pPrcnConf->nCmdNo   = 0;
			pPrcnConf->nMakeFlg[0] = 0;
			pPrcnConf->nMakeFlg[1] = 0;
		}

		// コマンドが生成完了したか確認
		if ( pPrcnConf->nCmdSize == pPrcnConf->nCmdPos ){
			nBccChk = CheckBccData( pPrcnConf->bCmdBuff[nBufNo], pPrcnConf->nCmdSize );
			if ( nBccChk == 0 ){
				pPrcnConf->nMakeFlg[nBufNo] = 1;
				nRet = nBufNo;
			}
			else{
			}
			pPrcnConf->nCmdSize = 0;
			if ( nBufNo == 0 ){	pPrcnConf->nCmdNo = 1; }
			else			  {	pPrcnConf->nCmdNo = 0; }

			// ２つコマンド生成したらとりあえず終了
			if ( pPrcnConf->nMakeFlg[0]	== 1 &&
			     pPrcnConf->nMakeFlg[1]	== 1 ){
				break;
			}
		}
	}

	// コマンドデータ受信結果を返す
	return( nRet );
}

// ==========================================================================
//
// 機能		:	プロコン処理（ＬＣＤ表示、ブザー出力）
//
// 返り値	:	設定完了：０
//
// 機能説明	:	プロコンバスコマンドを受けて処理を実施する
//
// ==========================================================================
int Pr_DoCommand(
	BYTE		*pCmd )		// プロコンバスコマンドのポインタ
{
//	short			nCurPos;
//	short			nCurOnOff;
	short			i;	
	PUF_PRCN_INFO	pPrcn;
	char			cFinsCmd[256];
	char			cRcvData[256];
	short			nSize;
//	short			nret;

	long lwk;

	if ( pCmd == NULL ) return( 0 );

	if ( pCmd[0] == 0x90 || pCmd[0] == 0x06 ){
lwk=Pr_GetWaitTime();
		/* モード変更 またはプロコンバス終了*/
		/* リトライ情報クリア */
		pPrcnConf->nRetrySize = -1;
		pPrcnConf->nRetryCnt  = 0;
		pPrcnConf->lSendTime  = 0;
		if ( pCmd[0] == 0x06 ){
			/* プロコン接続解除 */
			wincmn->setnCommFlag1(0);		/* プロコンバスフラグOFF */
			if ( pPrcnConf->nPort == 0 ) pPrcn = &pPrcnConf->uf_PrcnInf[0];
			else						 pPrcn = &pPrcnConf->uf_PrcnInf[1];
			nSize = Fs_RUT_DisconnectF( cFinsCmd );
			FinsSndRcvPr( pPrcn, cFinsCmd, nSize, cRcvData );
			Fr_3225Stat( cRcvData );
		}
	}
	else if ( pCmd[0] == 0x93 ){
		/* ブザー出力 */
		if ( pCmd[1] == 1 ){
//			hw_ch_buzzer( ZHW_BUZ_ON );
//			hw_ch_buzzer( ZHW_BUZ_OFF );
		} else if ( pCmd[1] == 2 ){
			for( i=0 ; i<3 ; i++ ){
//				hw_ch_buzzer( ZHW_BUZ_ON );
//				hw_ch_buzzer( ZHW_BUZ_OFF );
				Sleep(1);
			}
		} else {
//			hw_ch_buzzer( ZHW_BUZ_ON );
			Sleep( 200 );
//			hw_ch_buzzer( ZHW_BUZ_OFF );
		}
	}
	else if ( pCmd[0] == 0x94 ){
lwk=Pr_GetWaitTime();
		/* LCD表示 */
		VLA_EvntWrite(SMEM_OM_SYS,AD_DISPLAY,16,(short *)&pCmd[1] );

	//	nCurPos   = (short)pCmd[33];
	//	nCurOnOff = (short)pCmd[34];
	}

	return( 0 );
}

// ==========================================================================
//
// 機能		:	プロコンバスコマンドリトライ処理
//
// 返り値	:	なし
//
// 機能説明	:	プロコン情報に保持されたリトライコマンド発行
//
// ==========================================================================
short Pr_RetryCommand()
{
	PUF_PRCN_INFO	pPrcn;

	// リトライデータ有無チェック
	if ( pPrcnConf->nRetrySize < 0 ) return( 0 );

	// リトライカウンタカウントアップ
	pPrcnConf->nRetryCnt += 1;

	// リトライオーバーチェック
	if ( pPrcnConf->nRetryCnt > 5 ){
		pPrcnConf->nRetrySize = -1;
		pPrcnConf->nRetryCnt  = 0;
		pPrcnConf->lSendTime  = 0;
		Sys_MesBox( MBT_PRCN | MBM_TIMEOUT, NULL );
		return( -1 );
	}

	// リトライ用コマンド発行
	if ( pPrcnConf->nPort == 0 ) pPrcn = &pPrcnConf->uf_PrcnInf[0];
	else						 pPrcn = &pPrcnConf->uf_PrcnInf[1];
	FinsSndPr( pPrcn, (char *)pPrcnConf->bRetryBuff, pPrcnConf->nRetrySize );
	Pr_SetResTime();
	return( 0 );
}
