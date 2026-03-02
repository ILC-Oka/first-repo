// ============================================================================
// @(h) FinsComu.cpp		ver 01.01 ( 2000.10.05 清水　剛 )
// @(h) FinsComu.cpp		ver 01.00 ( 2000.02.11 清水　剛 )

// @(s)
// Ｆｉｎｓコマンド用関数群
// 本ファイルはFinsGatewayとの通信用の
// ラン用関数を集めたものである。
//
// リトライ／タイムアウト監視を行う
//
// ============================================================================

// 2000.10.06	エラー時のメッセージ表示、リトライ設定処理追加
// 2000.10.18	通信コマンド未生成の場合メッセージ表示関数にサイズ-1を渡すよう変更
/// [NSV800] 20080324 FINSもCPROC経由通信
// ============================================================================

#include "runv3commoninclude.h"
//#include "nsbs.h"
//#define BOOL C_BOOL
//#define BOOLEAN C_BOOLEAN

//Finsgateway
#include "finsgateway_dummy.h"
#include <Fgw/finsgw.h>
#include <Fgw/FgwGenlib.h>
//#undef BOOLEAN
//#undef BOOL
#undef MAX_PATH
#undef MAKELONG

#define FGW_H
//#include <windows.h>
//#include <winuser.h>
//#include <tchar.h>
//#include <stdlib.h>
//#include <string.h>
// Host情報関連
//#include "Run.h"
#include "host.h"

#include "Apt_CommRun.h"
#include "StructUserFunc.h"
#include "ProtUserFuncRun.h"
#include "StructDevMon.h"
#include "StructPrcnComm.h"
#include "resource.h"
#include "ComuConf.h"
#include "ProtFinsMes.h"
//================================
// [NSV3 Porting] swap macro
//================================
#ifdef _LINUX
#define SWAPWORD(a) ((a>>8)&0xff)|((a<<8)&0xff00)
#endif/*_LINUX*/

//	デバイスモニタの通信内容のデバッグを行う場合は、DEVMON_COMMU_DEBUGを0以外に変更すればよい
#define DEVMON_COMMU_DEBUG	0
#if DEVMON_COMMU_DEBUG
	#undef		TRACE15
	#define		TRACE15(x)		printf	x
	#define		DBG_DUMP_ENABLED
#endif

// ==========================================================================
//	関数宣言
// ==========================================================================
short HostSendReceiveData(	short sNetAdd, short sNodeAdd, short  sUnitAdd,
							PBYTE pbSendBuf, short sSize,
							PBYTE pbHeadBuf, PBYTE pbGetBuf,
							DWORD timeout, short hostNo);
short SendReceiveData(		short sNetAdd, short sNodeAdd, short  sUnitAdd,
							PBYTE pbSendBuf, short sSize,
							PBYTE pbHeadBuf, PBYTE pbGetBuf, DWORD timeout);
short SendNotReceiveData(	short sNetAdd, short sNodeAdd, short  sUnitAdd,
							PBYTE pbSendBuf, short sSize);
short GetComParam( short *nTimeOut, short *nRetry, short *nRecover );

// ==========================================================================
//	変数宣言
// ==========================================================================
short		gTimeout;
short		gRetry;
short		gAutoRecover;

extern HWND	hWndSys;

// ==========================================================================
//
// 機能		:	通信用パラメータ取得
//
// 返り値	:	なし
//
// 機能説明	:	
//
// ==========================================================================
void SetComParam(){
	GetComParam( &gTimeout, &gRetry, &gAutoRecover );
	gAutoRecover=0;
}

// ==========================================================================
//
// 機能		:	Ｆｉｎｓコマンドの送受信(デバイスモニタ機能用)
//
// 返り値	:	FINSコマンドメイン終了コード(0:正常終了)
//
// 機能説明	:	
//
// ==========================================================================
short FinsSndRcv( PUF_DMON_INFO pDmInf, BYTE* pFinsCmd, short nSize, BYTE* pRcvData ){
	ASSERT(pDmInf != NULL);
	FINSHEAD		FinsHed;
	short			nret;
	short			nSnd;
	short			nCS1Size;
	short			nErrCancel = 1;
	TCHAR			szTit[32]  = { 0x00 };
	TCHAR			szMes[256] = { 0x00 };
	DWORD			lTimeout;
	short			nHostNo;
	short			nN,nn,nu;

	extern bool VLA_isEipHost( int );

	// ホスト番号はConfigData.hostTable[]で指定するホスト番号を用いる
	nHostNo = pDmInf->wHostTblID;
	if ( VLA_isEipHost( nHostNo ) ){
		// EIPホストの場合、CPU宛てにする (FINSアドレスが不正な場合の対策)
		nN = nn = nu = 0;
		TRACE15(("FinsSndRcv[wHostTblID=%d] EIP  host\n",  nHostNo ));
	}else{
		nN = pDmInf->uf_Adr.nNet;
		nn = pDmInf->uf_Adr.nNode;
		nu = pDmInf->uf_Adr.nUnit;
		TRACE15(("FinsSndRcv[wHostTblID=%d] FINS host (%d,%d,%d)\n", nHostNo, nN, nn, nu ));
	}
	TRACE15(("FinsSndRcv[PlcType=%d:PrtType=%d]\n", pDmInf->nPlcType, pDmInf->nPrtType ));

	/* タイムアウト値設定 */
	lTimeout = gTimeout;

	/* 故障情報解除かチェックする */

	/* Finsコマンド送受信 */
	nErrCancel = pDmInf->nFlg;
	if ( nSize > 0 ){
		TRACE15(("FinsSndRcv#send FINS command to Host%d\n", nHostNo ));
		#if defined(DBG_DUMP_ENABLED)
		{
			int	iq;
			TRACE15(("FinsSndRcv#send[len=%d][",nSize));
			for(iq=0; iq < nSize; iq++ ){
				TRACE15(("%02X ", pFinsCmd[iq] ));
			}
			TRACE15(("]\n"));
		}
		#endif
		nSnd = HostSendReceiveData( nN, nn, nu, pFinsCmd, nSize, (PBYTE)&FinsHed, pRcvData, lTimeout, nHostNo );
//===============================================
// [NSV3 Porting] swap required for 'S'/'R', 0x3225(through NTLink)
//===============================================
#ifdef _LINUX
		WORD *pRcvData_dmy = (WCHAR*)pRcvData;
		if((pRcvData_dmy[0] == 0x2301) || (pRcvData_dmy[0] == 0x3225)){
			for(int i=0;i<nSnd;i++){
				pRcvData_dmy[i] = SWAPWORD(pRcvData_dmy[i]);
			}
		}
#endif/*_LINUX*/

		TRACE15(("FinsSndRcv#HostSendReceiveData#ret=%d\n", nSnd));
		/* レスポンスコマンドは最低４バイトとし、それより少なければエラー 2002.09.11 */
		if( nSnd < 4 ){
			BYTE cDmyErr[4] = { 0x00, 0x00, 0x10, 0x04 };
			memcpy( pRcvData, cDmyErr, 4 );
			nSnd = 4;
		}
		#if defined(DBG_DUMP_ENABLED)
		{
			int	iq;
			TRACE15(("FinsSndRcv#recv[len=%d][",nSnd));
			for(iq=0; iq < nSnd; iq++ ){
				TRACE15(("%02X ", pRcvData[iq] ));
			}
			TRACE15(("]\n"));
		}
		#endif
	} else {
		/* サイズ０ならリトライさせるためタイムアウトとする 2000.09.29 */
		BYTE cDmyErr[4] = { 0x00, 0x00, 0x02, 0x05 };
		memcpy( pRcvData, cDmyErr, 4 );
		nSnd = -1;
	}
	TRACE15(("FinsSndRcv#HostSendReceiveData#%d\n", nSnd));

	nret = GetFinsMessageDm( pDmInf, (char *)pRcvData, szMes, nSnd, nErrCancel );
	TRACE15(("GetFinsMessageDm nret =%d\n", nret));
	/* エラーチェック */
	if ( nret != 0 ){
		pDmInf->nErr = 1;
		pDmInf->nRetry += 1;
		// リトライ以上でリトライオーバー  [ 固定値３回からgRetryに変更 2000.12.18 ]
		if ( pDmInf->nRetry > gRetry && nret == DMERR_RETRY ){
			// メッセージ表示
			LoadString( 0, IDS_DMON_TITLE, szTit, sizeof(szTit) );
			MessageBox( hWndSys, szMes, szTit, MB_OK | MB_ICONERROR );

			// ポートの初期化(NTLK 1:NのCSモード切換)
			if( pRcvData[2]==0x02 && pRcvData[3]==0x05 ){
				char	cReset[64];
				char	cRcv[64];

				nCS1Size = Fs_CS1Reset( cReset, pDmInf->nPrtType );
				if ( nCS1Size != 0 ){
					TRACE15(("FinsSndRcv#Fs_CS1Reset\n"));
					nret = SendReceiveData( nN, nn, nu, (PBYTE)cReset, nCS1Size, (PBYTE)&FinsHed, (PBYTE)cRcv, lTimeout );
				}
			}
			nret = DMERR_HOSTCLR;	/* リトライオーバー時はホスト情報クリア */
			pDmInf->nRetry = 0;
		}
		// リトライ以外ならすぐにエラーメッセージを表示する
		else if ( nret != DMERR_RETRY ){
			// １回目のエラーでメッセージ表示
			LoadString( 0, IDS_DMON_TITLE, szTit, sizeof(szTit) );
			MessageBox( hWndSys, szMes, szTit, MB_OK | MB_ICONERROR );
			pDmInf->nRetry = 0;
		}
	}
	else{
		pDmInf->nRetry = 0;
		pDmInf->nErr   = 0;
	}

	return	nret;

}

// ==========================================================================
//
// 機能		:	Ｆｉｎｓコマンドの送受信（プロコン用）
//
// 返り値	:	無し
//
// 機能説明	:	
//
// ==========================================================================
short FinsSndRcvPr( void *pInfo, char *pFinsCmd, short nSize, char *pRcvData ){
	ASSERT(pInfo != NULL);

	UF_PRCN_INFO	*pPrcnInfo = (PUF_PRCN_INFO)pInfo;
	FINSHEAD		FinsHed;
	int				nret;
	long		lTimeout;

	/* リトライカウンタ設定 */
	lTimeout = 100;	/* 100msのタイムアウト値とする */

	/* 受信バッファがNULLならレスポンス無し */
	if ( pRcvData == NULL ){

	}
	/* Finsコマンド送受信 */
	else{
		nret = SendReceiveData( pPrcnInfo->nNet,
								pPrcnInfo->nNode,
								pPrcnInfo->nUnit,
								(PBYTE)pFinsCmd, nSize, (PBYTE)&FinsHed,
								(PBYTE)pRcvData, (DWORD)lTimeout );
	}

	/* エラーチェック */
	if ( pRcvData[2] != 0x00 ){
		/* タイムアウトチェック */
		if ( pPrcnInfo->nTimeOut == 1 ){
			pPrcnInfo->nTimeOut = 2;
			if( pRcvData[2] == 0x02 && pRcvData[3] == 0x05 ) return( 0 );
		}
		pPrcnInfo->nErr = 1;
		pPrcnInfo->nRetry += 1;
		if ( pPrcnInfo->nRetry > gRetry ){
			// リトライオーバー
			if ( gAutoRecover == 1 ){
				// ポートの初期化
			}
			else{
				// メッセージ表示
				// ポートの初期化
			}
			pPrcnInfo->nRetry = 0;
		}
	}
	else{
		pPrcnInfo->nErr = 0;
		nret = 0;
	}

	return( nret );

}

// ==========================================================================
//
// 機能		:	Ｆｉｎｓコマンドの送信（プロコン用）
//
// 返り値	:	送信サイズ
//
// 機能説明	:	
//
// ==========================================================================
short FinsSndPr( void *pInfo, char *pFinsCmd, short nSize ){
	ASSERT(pInfo != NULL);

	UF_PRCN_INFO	*pPrcnInfo = (PUF_PRCN_INFO)pInfo;
	int				nret;

//	nret = SendNotReceiveData( pPrcnInfo->nNet,
//							   pPrcnInfo->nNode,
//							   pPrcnInfo->nUnit,
//							   (PBYTE)pFinsCmd, nSize );

	return( nret );

}

// ==========================================================================
//
// 機能		:	Ｆｉｎｓコマンドの受信（プロコン用）
//
// 返り値	:	受信サイズ
//
// 機能説明	:	
//
// ==========================================================================
short FinsRcvPr( void *pInfo, char *pRcvData ){
	return	0;
}
