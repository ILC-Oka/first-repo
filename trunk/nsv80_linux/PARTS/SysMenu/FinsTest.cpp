// ============================================================================
// @(h) FinsTest.cpp 		ver 01.01 ( 2000.09.05 清水　剛 )
// @(h) FinsTest.cpp 		ver 01.00 ( 2000.01.27 清水　剛 )

// @(s)
// FinsGateway通信テスト実行関数群
// 本ファイルはシステムメニュー関連画面で使用する
// 関数を集めたものである。
//
// 2000.08.31 木村 通信テストでランプが光らない件、描画時リージョン処理追加
// 2000.09.05 通信テストは複数回指定を行わず１回のみとする（仕様変更）
//
// ============================================================================

#include "runv3commoninclude.h"
//#include "nsbs.h"
//#define BOOL C_BOOL
//#define BOOLEAN C_BOOLEAN
//#include "FinsGW.h"
//#include "FgwGenlib.h"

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
//#include <ctype.h>
//#include <stdlib.h>
//#include <string.h>
//#include "Run.h"
//#include "IPSSRun.h"
#include "StructUserFunc.h"
#include "ProtUserFuncRun.h"
#include "resource.h"
#include "ComuConf.h"
#include "ProtFinsMes.h"
#include "apt2api.h"	/* 解像度取得用     2001.03.13 */
#include "ConfigData.h"
#include "nsconst.h"
#include "CodeUtility.h"

extern COMMON_DATA 	*wincmn;		/* OS-9専用共通データモジュール */


// ==========================================================================
//	関数宣言
// ==========================================================================
short SendReceiveData( short sNetAdd, short sNodeAdd, short  sUnitAdd,
					   PBYTE pbSendBuf, short sSize,
					   PBYTE pbHeadBuf, PBYTE pbGetBuf, DWORD timeout);
					   
// ==========================================================================
//	内部関数
// ==========================================================================

/// コメント表示の先頭アドレスを取得する
static inline const int GetCommentAddress()
{
	if( IsXGAResolution() ){
		if( wincmn->getnNowPage() == IPW_CIPTEST ){
			return AD_COMMNET_XGA_CIP;
		}else{
			return AD_COMMNET_XGA;
		}
	}else{
		return AD_COMMNET;
	}
}
/// 受信メッセージを文字列として表示する先頭アドレスを取得する
static inline const int GetAsciiRecvDataAddress()
{
	if( IsXGAResolution() ){
		if( wincmn->getnNowPage() == IPW_CIPTEST ){
			return AD_RCVDAT12_XGA_CIP;
		}else{
			return AD_RCVDAT12_XGA;
		}
	}else{
		return AD_RCVDAT12;
	}
}
/// 受信メッセージをダンプ表示する先頭アドレスを取得する
static inline const int GetRecvStartAddress()
{
	if( IsXGAResolution() ){
		if( wincmn->getnNowPage() == IPW_CIPTEST ){
			return AD_RCVDAT11_CIP;
		}else{
			return AD_RCVDAT11_XGA;
		}
	}else{
		return AD_RCVDAT11;
	}
}
/// 受信メッセージを文字列として表示する行の数を取得する
static inline const int GetAsciiRecvDataLineNum()
{
	if( IsXGAResolution() ){
		return 6;
	}else{
		return 5;
	}
}

// ==========================================================================
//	変数宣言
// ==========================================================================
static AGSWINDOW_SYS *agsGS	= NULL;
static char cResolution		= 0;
static short	Ts_TestLamp_enable = FALSE;

// ==========================================================================
//
// 機能		: Ｆｉｎｓアドレス取得
//
// ==========================================================================
static short Ts_GetFinsAdr( short *nNet, short *nNode, short *nUnit ){
	ASSERT(nNet != NULL);
	ASSERT(nNode != NULL);
	ASSERT(nUnit != NULL);

	char	cAdr[16];
	char	*pDat;
	char	*pPos;

	VLA_EvntRead( SMEM_OM_SYS, AD_COMMADR, 6, (short *)cAdr );

	/* ネットワークアドレス取得 */
	pDat = cAdr;
	pPos = strchr( pDat, '.' );
	if ( pPos == NULL ) return( -1 );
	*pPos = '\0';
	*nNet = atoi( pDat );

	/* ノードアドレス取得 */
	pDat = pPos + 1;
	pPos = strchr( pDat, '.' );
	if ( pPos == NULL ) return( -1 );
	*pPos = '\0';
	*nNode = atoi( pDat );

	/* ユニット番号取得 */
	pDat = pPos + 1;
	*nUnit = atoi( pDat );

	TRACE1(("FINS TEST : Ts_GetFinsAdr Addr=%d.%d.%d\n",
			*nNet, *nNode, *nUnit));
	return( 0 );
}

// ==========================================================================
//
// 機能		: Ｆｉｎｓコマンド取得
//
// ==========================================================================
const int AD_COMMMES_SIZE_FINS	= 32;
static short Ts_GetFinsCmd( BYTE *pCmd ){
	ASSERT(pCmd != NULL);

	char	cFinsCmd[AD_COMMMES_SIZE_FINS*2+2];
	char	cwk[3];
	short	i;
	short	nlen=0;
	long	lDat;

	/* コマンド文字列取得 */
	VLA_EvntRead( SMEM_OM_SYS, AD_COMMMES, AD_COMMMES_SIZE_FINS, (short *)cFinsCmd );

	/* コマンド文字列の有効長を求める */
	cFinsCmd[AD_COMMMES_SIZE_FINS*2] = 0;
	nlen = (short)strlen( cFinsCmd );

	/* APT20-244 文字数が奇数の場合は[0]を付け加えて偶数に補正する 2002.02.05 T.Shimizu */
	if ( nlen % 2 ){
		cFinsCmd[nlen] = 0x30;
		nlen++;
		cFinsCmd[nlen] = 0x00;
	}

	/* 文字列からコマンドを作成 (HEX2->BIN1変換) */
	nlen /= 2;
	cwk[2] = '\0';
	for( i=0 ; i<nlen ; i++ ){
		memcpy( cwk, &cFinsCmd[i*2], 2 );
		if ( cwk[0] == NULL ) break;
		lDat = strtol( cwk, NULL, 16 );
		pCmd[i] = (BYTE)lDat;
	}
	pCmd[i] = '\0';

	/* コマンドサイズを戻す */
	return( nlen );

}



// ==========================================================================
//
// 機能		: CIPコマンド取得
//
// ==========================================================================
static short Ts_GetCipCmd( BYTE *pCmd ){
	ASSERT(pCmd != NULL);

	const int AD_COMMMES_SIZE_CIP	= 40;
	char	cCipCmd[AD_COMMMES_SIZE_CIP*2+2];
	char	cwk[3];
	short	i;
	short	nlen=0;
	long	lDat;

	/* コマンド文字列取得 */
	VLA_EvntRead( SMEM_OM_SYS, AD_COMMMES, AD_COMMMES_SIZE_CIP, (short *)cCipCmd );

	/* コマンド文字列の有効長を求める */
	cCipCmd[AD_COMMMES_SIZE_CIP*2] = 0;
	nlen = (short)strlen( cCipCmd );

	/* HEXDEC文字列の補正 */
	if ( nlen % 2 ){
		cCipCmd[nlen] = 0x30;
		nlen++;
		cCipCmd[nlen] = 0x00;
	}

	/* 文字列からコマンドを作成 (HEX2->BIN1変換) */
	nlen /= 2;
	cwk[2] = '\0';
	for( i=0 ; i<nlen ; i++ ){
		memcpy( cwk, &cCipCmd[i*2], 2 );
		if ( cwk[0] == NULL ) break;
		lDat = strtol( cwk, NULL, 16 );
		pCmd[i] = (BYTE)lDat;
	}
	pCmd[i] = '\0';

	/* コマンドサイズを戻す */
	return( nlen );
}


//////////////////////////////////////////////////////////////////////
/**
* DispDumpDataの説明\n
* 受信結果をダンプ表示する。
* 
* @param	BYTE*	pSrc		I:元データ
* @param	short	nSize		I:データサイズ
* @param	short	nLine		I:表示最大行数
* @param	short	nHexAdr		I:ＨＥＸ表示用イベントメモリアドレス
* @param	short	nAscAdr		I:文字列表示用イベントメモリアドレス
*
* @return	short	
* @todo 1.	[NSV802] NS15対応 受信メッセージ表示欄を拡張する。
* @todo 2.	[NSV810] NS15対応 データなしの場合も考慮する
*/
static short DispDumpData(
	BYTE *pSrc,		// 元データ
	short nSize,	// データサイズ
	short nLine,	// 表示最大行数
	short nHexAdr,	// ＨＥＸ表示用イベントメモリアドレス
	short nAscAdr )	// 文字列表示用イベントメモリアドレス
{
	ASSERT(pSrc != NULL);
	ASSERT(nSize >= 0);

	// todo 1. 
	const WORD nHexDispNum = ( IsXGAResolution() ) ? OFF_RCVINFO_XGA : OFF_RCVINFO;
	const WORD nAscDispNum = ( IsXGAResolution() ) ? OFF_ASCINFO_XGA : OFF_ASCINFO;
	const WORD nHexDataSize = nHexDispNum / sizeof( WORD );
	const WORD nAscDataSize = nAscDispNum / sizeof( WORD );
	
	BYTE	cHexDisp[STRING_MAX*2] = {0};
	BYTE	cAscDisp[STRING_MAX*2] = {0};
	short	nLineCnt = 0;
	short	i,j;

	for( i=j=0 ; i<nSize ; i++,j++ ){
		/* １行分のデータを作成したらイベントメモリに書き出す */
		if ( j >= nAscDispNum ){
			//TRACE1(("HEX(%02d) : %s\n", nLineCnt+1, cHexDisp));
			//TRACE1(("ASC(%02d) : %s\n", nLineCnt+1, cAscDisp));
			VLA_EvntWrite( SMEM_OM_SYS, nHexAdr + nHexDispNum * nLineCnt, nHexDataSize, (short *)cHexDisp );
			VLA_EvntWrite( SMEM_OM_SYS, nAscAdr + nAscDispNum * nLineCnt,  nAscDataSize, (short *)cAscDisp );
			memset( cAscDisp, 0x20, nAscDispNum );
			j = 0;
			nLineCnt++;
			if( nLineCnt >= nLine ) break;
		}

		/* １バイト分を表示可能なデータに加工する */
		sprintf( (char *)&cHexDisp[j*3], "%02X ", pSrc[i] );
		if( _issjis1( pSrc[i] ) && _issjis2( pSrc[i+1] ) && j < nAscDispNum - 1 ){
			cAscDisp[j]   = pSrc[i];
			cAscDisp[j+1] = pSrc[i+1];
			j += 1;
			/* 受信メッセージのHEXデータの表示が必要 2000.11.30 */
			i += 1;
			sprintf( (char *)&cHexDisp[j*3], "%02X ", pSrc[i] );
		}
		else if ( iscntrl( pSrc[i] ) || pSrc[i] > 0x7F ){
			cAscDisp[j] = '.';
		}
		else{
			cAscDisp[j] = pSrc[i];
		}
	}

	/* 最後の行をイベントメモリに書き出す */
	if ( nLineCnt<nLine && j!=0 ){
		//TRACE1(("HEX(%02d) : %s\n", nLineCnt+1, cHexDisp));
		//TRACE1(("ASC(%02d) : %s\n", nLineCnt+1, cAscDisp));
		VLA_EvntWrite( SMEM_OM_SYS, nHexAdr+nHexDispNum*nLineCnt, nHexDataSize, (short *)cHexDisp );
		VLA_EvntWrite( SMEM_OM_SYS, nAscAdr+nAscDispNum*nLineCnt, nAscDataSize, (short *)cAscDisp );
	}

	/* 余った行はスペースでクリア */
	memset( cHexDisp, 0x20, nHexDispNum );
	memset( cAscDisp, 0x20, nAscDispNum );
	/*todo 2. [NSV810]表示データなしは最初からｸﾘｱする*/
	if (0 < nSize)	nLineCnt++;		/*表示行以降*/
	else			nLineCnt = 0;	/*最初からｸﾘｱ*/
	for ( ; nLineCnt<nLine ; nLineCnt++ ){
		VLA_EvntWrite( SMEM_OM_SYS, nHexAdr+nHexDispNum*nLineCnt, nHexDataSize, (short *)cHexDisp );
		VLA_EvntWrite( SMEM_OM_SYS, nAscAdr+nAscDispNum*nLineCnt, nAscDataSize, (short *)cAscDisp );
	}

	return( 0 );
}


// ==========================================================================
/**
* Ts_TestLampの説明\n
* 送受信中のランプを描画する \n
* NSV5:QVGAサイズの場合の描画位置設定処理を追加\n
* 送受信は別ファイルにあるモジュールで行うが、送信と受信の合間に
* ランプ表示を変化させるため、この関数を呼び出す。
* 
* @param	char	cResolution		I:画面サイズ（外部変数）\n
*
* @return	なし\n
* @todo 1.	[NSV802] NS15対応
*/
// ==========================================================================
static void Ts_TestLamp()
{
	rect	r;
	rect	rClip;
	short	nSnd;
	short	nRcv;
	short	nLamp;

	if ( agsGS == 0 ) return;

	VLA_EvntRead( SMEM_OM_SYS, AD_TESTLAMP, 1, (short *)&nLamp );

	// ランプの色設定
	if ( nLamp == 1 ){			// 送信中
		nSnd = 14;
		nRcv = 7;
	} else if ( nLamp == 2 ){	// 受信待ち
		nSnd = 7;
		nRcv = 14;
	} else {					// 終了
		nSnd = 7;
		nRcv = 7;
	}

	// 送信中
	get_clip_rect( agsGS, &rClip );
	// 解像度によりランプ表示位置変更 2001.03.13 T.Shimizu
	// NSV5:QVGAサイズの場合の座標を追加
	// todo 1. 
	if ( cResolution == 'Q' ){
		set_rect( &r, 304, 154, 316, 167 );
	} else if ( cResolution == 'V' ){
		set_rect( &r, 582, 293, 594, 306 );
	} else if( cResolution == 'S' ){
		set_rect( &r, 718, 381, 730, 394 );
	}else {
		set_rect( &r, 942, 373, 954, 386 );
	}
	clip_rect( agsGS, &r );
	// 解像度によりランプ表示位置変更 2001.03.13 T.Shimizu
	// NSV5:QVGAサイズの場合の座標を追加
//===========================================================================
// [NSV3 Porting] removed offscreen drawing for proper display of send lamp
//===========================================================================
#ifndef _LINUX
	if ( cResolution == 'Q' ){
		GsLockDctx( agsGS, 0, 304, 153, 12, 58 );
	} else if ( cResolution == 'V' ){
		GsLockDctx( agsGS, 0, 582, 293, 12, 94 );
	} else if( cResolution == 'S' ){
		GsLockDctx( agsGS, 0, 718, 381, 12, 61 );
	}else{
		GsLockDctx( agsGS, 0, 942, 373, 12, 61 );
	}
#endif /*_LINUX*/
	draw_oval( agsGS, &r, nSnd, nSnd, nSnd, 1, agsREP );
//==========================================================================
// [NSV3 Porting] removed offscreen drawing for proper display of send lamp
//==========================================================================
#ifndef _LINUX
	GsUnlockDctx( agsGS );
#endif /*_LINUX*/
	clip_rect( agsGS, &rClip );

	// 受信中
	get_clip_rect( agsGS, &rClip );
	// 解像度によりランプ表示位置変更 2001.03.13 T.Shimizu
	// NSV5:QVGAサイズの場合の座標を追加
	if ( cResolution == 'Q' ){
		set_rect( &r, 304, 179, 316, 192 );
	} else if ( cResolution == 'V' ){
		set_rect( &r, 582, 373, 594, 386 );
	} else if( cResolution == 'S' ){
		set_rect( &r, 718, 429, 730, 442 );
	}else{
		set_rect( &r, 942, 421, 954, 434 );
	}
	clip_rect( agsGS, &r );
	// 解像度によりランプ表示位置変更 2001.03.13 T.Shimizu
	// NSV5:QVGAサイズの場合の座標を追加
//=============================================================================
// [NSV3 Porting] removed offscreen drawing for proper display of receive lamp
//=============================================================================
#ifndef _LINUX
	if ( cResolution == 'Q' ){
		GsLockDctx( agsGS, 0, 304, 153, 12, 58 );
	} else if ( cResolution == 'V' ){
		GsLockDctx( agsGS, 0, 582, 293, 12, 94 );
	} else if( cResolution == 'S' ){
		GsLockDctx( agsGS, 0, 718, 381, 12, 61 );
	}else{
		GsLockDctx( agsGS, 0, 942, 373, 12, 61 );
	}
#endif /*_LINUX*/
	draw_oval( agsGS, &r, nRcv, nRcv, nRcv, 1, agsREP );
//=============================================================================
// [NSV3 Porting] removed offscreen drawing for proper display of receive lamp
//=============================================================================
#ifndef _LINUX
	GsUnlockDctx( agsGS );
#endif /*_LINUX*/
	clip_rect( agsGS, &rClip );
//===============================================
// [NSV3 Porting] added for flushing the display
//===============================================
#ifdef _LINUX
	Display* disp = agsGS->windev.get();
			XFlush( disp );
#endif /*_LINUX*/
}

// ==========================================================================
//
// 機能		: Ｆｉｎｓコマンド送受信
//
// ==========================================================================
static void  Ts_SendRcvFins( void *pvPnlHndl )
{
	short		i;
	short		nret;
	short		nSize;
	FINSHEAD	FinsHed={0,0};	//[NSV3 Porting] initialization with 0
	short		nHedSize;
	BYTE		cCmd[256];
	BYTE		cRcvData[2048]={0};
	char		cbuff[128];

	short		nNet=-1;	//[NSV3 Porting] initialization with -1
	short		nNode=-1;	//[NSV3 Porting] initialization with -1
	short		nUnit=-1;	//[NSV3 Porting] initialization with -1
	short		nTimeOut = 3000;
	short		nCnt = 1;
	short		nLamp = 0;
	long		lTime = 0;
	unsigned short		nWk = 0;
	time_t		tTime1;
	u_int32		tTick1;
	time_t		tTime2;
	u_int32		tTick2;
	
	// 送受信中ランプ表示用にGenifaハンドルを取得しておく
	IPSSGenifaGetAgs((void *)pvPnlHndl, &agsGS);

	TRACE1(("Fins Test Start !\n"));

	/* Finsアドレスとコマンドを取得 */
	Ts_GetFinsAdr( &nNet, &nNode, &nUnit );
	nSize = Ts_GetFinsCmd( cCmd );

	TRACE1(("Fins Cmd = ", cCmd));
	TRACE_LOOP1(i, 0, nSize, ("%02X ", cCmd[i]));
	TRACE1(("\n"));

	/* タイムアウト値取得 */
	VLA_EvntRead( SMEM_OM_SYS, AD_COMMTIM, 1, (short *)&nTimeOut );

	// ランプを送信中に設定

	/* Finsコマンド送受信 */
	for( i=0 ; i<nCnt ; i++ ){
		nLamp=1;
		VLA_EvntWrite( SMEM_OM_SYS, AD_TESTLAMP, 1, (short *)&nLamp );
		Ts_TestLamp();

		TRACE1(("Start SendReceiveData(Size=%d)\n", nSize));
		_os_getime( &tTime1, &tTick1 );
		tTick1 &= 0x0000FFFF;

		nret = SendReceiveData( nNet, nNode, nUnit, cCmd, nSize, (PBYTE)&FinsHed, (PBYTE)cRcvData, (DWORD)nTimeOut );

		_os_getime( &tTime2, &tTick2 );
		tTick2 &= 0x0000FFFF;

		lTime  = ( tTime2 - tTime1 ) * 1000;
		/* msec単位の表示ができない 2000.10.17 */
		lTime += ( tTick2 - tTick1 );
		TRACE1(("End   SendReceiveData [%02X %02X]\n", cRcvData[0], cRcvData[1]));
	}

	/* 受信待ちランプ消灯 */
	nLamp=0;
	VLA_EvntWrite( SMEM_OM_SYS, AD_TESTLAMP, 1, (short *)&nLamp );
	Ts_TestLamp();
	agsGS = 0;

	/* Fins_SendDataがエラーの場合は通信異常とする 2000.10.19 */
	if ( nret == 0 ){
		cRcvData[2] = 0x7F;		/* 0x7Fで通信異常のメッセージを表示する */
		cRcvData[3] = 0x00;
	}

	/* レスポンスメッセージ表示 */
	GetFinsMessage( (char *)cRcvData, cbuff );
	TRACE1(("Fins Test Mes : %s\n", cbuff));

	VLA_EvntWrite( SMEM_OM_SYS, GetCommentAddress(), 32, (short *)cbuff );
	/* エラーチェック */
	if ( nret == -1 ){	/* 通信エラー */
		// エラー表示処理

		TRACE1(("Fins Test : SendReceiveData Error( return -1 )\n", cbuff));
	}

	/* SIDを書き出し */
	if ( nret == 0 ) nWk = 0;
	else			 nWk = (unsigned short)FinsHed.finsPci.SID;
	VLA_EvntWrite( SMEM_OM_SYS, AD_COMMSID, 1, (short *)&nWk );

	/* 通信時間を書き出し */
	if ( nret == 0 ) nWk = 0;
	else			 nWk = (unsigned short)lTime;
	VLA_EvntWrite( SMEM_OM_SYS, AD_RCVAVE, 1, (short *)&nWk );

	/* ヘッダー情報書き出し */
	/* [仕様変更] FinsヘッダーはFINCPCI情報のみとする 2000.10.17 */
	if ( nret == 0 ) nHedSize = 0;
	else			 nHedSize = sizeof( FINSPCI );

	TRACE1(("Fins Test : DispDumpData ( FinsHead : %d )\n", nHedSize));
	
	DispDumpData( (BYTE *)&FinsHed.finsPci, nHedSize, 2, AD_RCVHED11, AD_RCVHED12 );

	/* 通信結果書き出し */
	TRACE1(("Fins Test : DispDumpData ( RecvData : %d )\n", nret));
	DispDumpData( (BYTE *)cRcvData, nret, GetAsciiRecvDataLineNum(), GetRecvStartAddress(), GetAsciiRecvDataAddress() );
	
}


// ==========================================================================
//
// 機能		: Ｃｉｐコマンド送受信
//
// ==========================================================================
/**
*
* @todo 1. 2008/09/22 [NSV810] NS15対応 CIP通信テスト結果はXGAでは別
*/
static void  Ts_SendRcvCip( void *pvPnlHndl )
{
	short		i;
	bool		nret;
	short		nSndSize;
	short		nRcvSize;
	BYTE		cSndData[88];
	BYTE		cRcvData[2048];
	char		cbuff[128];
	BYTE		cRoutePath[260];

	long			nSID = 0;
	short			nTimeOut = 3000;
	short			nLamp = 0;
	unsigned short	nWk = 0;

	long		lTime = 0;
	time_t		tTime1;
	u_int32		tTick1;
	time_t		tTime2;
	u_int32		tTick2;

	// 送受信中ランプ表示用にGenifaハンドルを取得しておく
	IPSSGenifaGetAgs(pvPnlHndl, &agsGS);

	TRACE1(("Cip Test Start !\n"));

	/* 送信先ルートパスを取得(NIL終端文字列のまま扱う) */
	memset( cRoutePath, 0, sizeof(cRoutePath) );
	VLA_EvntRead( SMEM_OM_SYS, AD_CIP_PATH, 40, (short *)cRoutePath );
	/* 念のためバッファ終端にNIL文字を設定しておく */
	cRoutePath[80] = 0;

	// 2008.02.26 [NSV800] 播戸 SB
	// ルートパスが空白の場合、NS内部のCIPCore宛てにする
	if ( cRoutePath[0] == 0 ){
		char	IPaddress[16];

		getIPaddress( IPaddress );
		sprintf( (char*)cRoutePath, "tcp:2\\%s\\", IPaddress );
	}

	/* 送信コマンドを取得(バイト配列[バイト長を別に持つ]に変換して扱う) */
	nSndSize = Ts_GetCipCmd( cSndData );

	TRACE1(("CipTest path= %s\n", cRoutePath));
	TRACE1(("CipTest cmnd[Len=%d][", nSndSize));
	TRACE_LOOP1(i, 0, nSndSize, ("%02X ", cSndData[i]));
	TRACE1(("\n"));

	/* タイムアウト値取得 */
	VLA_EvntRead( SMEM_OM_SYS, AD_COMMTIM, 1, (short *)&nTimeOut );

	/* SID値取得 */
	VLA_EvntRead( SMEM_OM_SYS, AD_COMMSID, 1, (short *)&nWk );
	nWk++;
	nSID = nWk % 1000;

	// ランプを送信中に設定
	nLamp=1;
	VLA_EvntWrite( SMEM_OM_SYS, AD_TESTLAMP, 1, (short *)&nLamp );
	Ts_TestLamp();

	/* 送信開始時刻取得 */
	_os_getime( &tTime1, &tTick1 );
	tTick1 &= 0x0000FFFF;

	/* Cprocにメッセージ送受信要求を行い、受信結果を待つ */
	nRcvSize = sizeof(cRcvData);
	nret = IPSSCipMsgSend( pvPnlHndl, cRoutePath, cSndData, nSndSize, cRcvData, nRcvSize, nSID, nTimeOut );

	/* 受信完了時刻取得 */
	_os_getime( &tTime2, &tTick2 );
	tTick2 &= 0x0000FFFF;

	/* 時刻差を求める */
	lTime  = ( tTime2 - tTime1 ) * 1000;
	lTime += ( tTick2 - tTick1 );
	TRACE1(("Cip Test: elapsed:lTime=%d[%d.%d]-[%d.%d]\n", lTime, tTime1, tTick1, tTime2, tTick2));

	/* 受信待ちランプ消灯 */
	nLamp=0;
	VLA_EvntWrite( SMEM_OM_SYS, AD_TESTLAMP, 1, (short *)&nLamp );
	Ts_TestLamp();
	agsGS = 0;

	if ( nret ){
		TRACE1(("CipTest@IPSSCipMsgSend=OK\n"));
		TRACE1(("CipTest@ReceiveData(Size=%d)\n", nRcvSize));
		TRACE_LOOP1(i, 0, nRcvSize, ("%02X ", cRcvData[i]));
	}else{
		TRACE1(("CipTest@IPSSCipMsgSend=NG[%d] ReceiveDataSize=%d\n", nret, nRcvSize ));
		nRcvSize = 0;
	}

	/* コメントにメッセージを表示 */
	GetCipMessage( (char *)cRcvData, nRcvSize, cbuff );
	TRACE1(("Cip Test Mes : %s\n", cbuff));

	VLA_EvntWrite( SMEM_OM_SYS, GetCommentAddress(), 32, (short *)cbuff );

	/* SIDを書き出し */
	nWk = ( nret ) ? (unsigned short)nSID : 0;
	VLA_EvntWrite( SMEM_OM_SYS, AD_COMMSID, 1, (short *)&nWk );

	/* 通信時間を書き出し */
	nWk = ( nret ) ? (unsigned short)lTime : 0;
	VLA_EvntWrite( SMEM_OM_SYS, AD_RCVAVE, 1, (short *)&nWk );

	/* 通信結果書き出し */
	TRACE1(("Cip Test : DispDumpData ( RecvData : %d )\n", nRcvSize));
	/*todo 1. [NSV810] NS15対応*/
	DispDumpData( (BYTE *)cRcvData, nRcvSize, GetAsciiRecvDataLineNum(), GetRecvStartAddress(), GetAsciiRecvDataAddress() );
}



// 以上は、このファイル内で使用するローカル関数
// 以下は外部から呼び出される関数

/**
* システムメニュー用作業領域（$TR）のクリア
* NS15の場合のCIP通信テストの受信メッセージ領域を０(ZERO)クリアする
* $TR1300～$TR1899
* 
* @param	none
*
* @return	void none
*
* @note		[NSV810] NS15対応 新規作成
*/
void Refresh_XGACommTestTRArea(){
	
	// XGAのみ対応する
	if( !IsXGAResolution() ){
		return;
	}
	
	short *pnClr = NULL;
	WORD nClearSize = AD_COMMNET_XGA_CIP_END - AD_RCVDAT11_CIP;
	pnClr = ( short* )calloc( 1, nClearSize * 2 );
	if ( pnClr == NULL ) return;
	VLA_EvntWrite( SMEM_OM_SYS, AD_RCVDAT11_CIP, nClearSize, pnClr );
	NS_MEM_FREE( pnClr );
}


// ==========================================================================
//
// 機能		: Ｆｉｎｓコマンド送受信テスト初期処理
//
// ==========================================================================
/**
*
* @todo 1. 2008/09/11 [NSV810] NS15対応 CIP通信テスト時受信バッファを初期化する
*/
void Ts_Init()
{
	char		cbuff[80];
	short		nwk;
	short		nPage = wincmn->getnNowPage();

	TRACE1(("Ts_Init: nPage=%d\n", nPage ));

	// nPageはまだ前の表示画面を示す。
	// FINS通信テスト画面以外が表示されている場合にFINS通信テスト画面に切り替わる
	if ( IPW_FINSTEST != nPage ){
		// FINS通信テスト

		/* アドレス設定 */
		memset( cbuff, 0x00, 16 );
		strcpy( cbuff, "0.0.0" );
		VLA_EvntWrite( SMEM_OM_SYS, AD_COMMADR, 8, (short *)cbuff );
		/* コマンド設定 */
		memset( cbuff, 0x00, 64 );
		strcpy( cbuff, "0501" );
		VLA_EvntWrite( SMEM_OM_SYS, AD_COMMMES, 32, (short *)cbuff );

	}else{
		// CIP通信テスト

		/* アドレス設定 */
		memset( cbuff, 0x00, 80 );
		VLA_EvntWrite( SMEM_OM_SYS, AD_CIP_PATH, (3+strlen(cbuff))/2, (short *)cbuff );
		/* コマンド設定 */
		memset( cbuff, 0x00, 80 );
		strcpy( cbuff, "010220012401" );
		VLA_EvntWrite( SMEM_OM_SYS, AD_COMMMES, 80, (short *)cbuff );
		
		/* todo 1. 受信領域初期化 */
		Refresh_XGACommTestTRArea();
			
	}

	// CIP通信テスト画面切換え許可フラグ
	extern bool getEthAvailable();
	extern bool getEtherNetIPAvailable();
	if ( getEtherNetIPAvailable() && getEthAvailable() ){
		nwk = 1;
		VLA_EvntWrite( SMEM_OM_SYS, AD_FINS_CIP, 1, (short *)&nwk );
	}

	/* タイムアウト値設定 */
	nwk = 3000;
	VLA_EvntWrite( SMEM_OM_SYS, AD_COMMTIM, 1, (short *)&nwk );

	/* 通信時間設定 */
	nwk = 0;
	VLA_EvntWrite( SMEM_OM_SYS, AD_RCVAVE, 1, (short *)&nwk );

	/* 受信メッセージのフレーム番号 */
	nwk = 0;
	VLA_EvntWrite( SMEM_OM_SYS, AD_COMMCNT, 1, (short *)&nwk );

	/* 受信メッセージのフレーム番号 */
	nwk = 0;
	VLA_EvntWrite( SMEM_OM_SYS, AD_COMMSID, 1, (short *)&nwk );
	
	/* 解像度取得 2001.03.13 T.Shimizu*/
	cResolution = getResolution();

}



// ==========================================================================
//
// 機能		: Ｆｉｎｓ／Ｃｉｐコマンド送受信
//
// ==========================================================================
/*
* @todo 1.	[NSV810] NS15対応 送信先不明などの異常時に先頭行の文字列がｸﾘｱされない
*/
void Ts_SendRcv( void *pvPnlHndl )
{
	short	nPage = wincmn->getnNowPage();
	short	clr_siz;
	short	clr_top;

	TRACE1(("Ts_SendRcv: nPage=%d\n", nPage ));
	
	/*todo 1. [NSV810]XGAでは割り付けが変わるため、ｸﾘｱ処理を分ける*/
	short*	pnClr = NULL;
	if (true == IsXGAResolution()) {
		clr_top = ( IPW_FINSTEST == nPage ) ? AD_RCVHED11 : GetRecvStartAddress();
		clr_siz = ( IPW_FINSTEST == nPage ) ? (AD_COMMNET_XGA_END - clr_top) : (AD_COMMNET_XGA_CIP_END - clr_top);
		pnClr = (short *)calloc( 1, clr_siz * 2 );
		if ( pnClr == NULL ) return;
	}
	else {
		//レスポンスバッファをクリア
		clr_top = ( IPW_FINSTEST == nPage ) ? AD_RCVHED11 : AD_RCVDAT11;
		clr_siz = AD_COMMNET_END - clr_top;
		pnClr = (short *)calloc( 1, clr_siz * 2 );
		if ( pnClr == NULL ) return;

		// CIP用はバッファが別
		clr_top = ( IPW_FINSTEST == nPage ) ? AD_RCVHED11 : GetRecvStartAddress();
	}
	VLA_EvntWrite (SMEM_OM_SYS, clr_top, clr_siz, pnClr);
	free( pnClr );

	Ts_TestLamp_enable = TRUE;

	//送受信処理を実行
	if ( IPW_FINSTEST == nPage ){
		Ts_SendRcvFins( pvPnlHndl );
	}else{
		Ts_SendRcvCip( pvPnlHndl );
	}

	Ts_TestLamp_enable = FALSE;
}



// 2008.02.18 [NSV800] 播戸:CIP通信テスト対応
// ==========================================================================
/**
* Ts_TestLamp_recvの説明\n
* 送受信中のランプを「受信待ち」表示にする \n
* 外部[SendReceiveData(), ]から呼ばれる
* AD_SYSRCV と AD_TESTLAMP は同じ(共に$TR117)
* 
* @param	なし\n
*
* @return	なし\n
*/
// ==========================================================================
/* 状態ランプを「受信待ち」表示にする */
void Ts_TestLamp_recv(short val)
{
	if ( Ts_TestLamp_enable ){
		short nWord = val;
		VLA_EvntWrite(SMEM_OM_TR, AD_TESTLAMP, 1, &nWord);
		Ts_TestLamp();
	}
}
