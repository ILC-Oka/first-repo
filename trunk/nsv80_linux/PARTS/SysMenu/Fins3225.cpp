// ============================================================================
// @(h) Fins3225.cpp		ver 03.00 ( 2002.08.01 清水　剛 )
// @(h) Fins3225.cpp		ver 01.01 ( 2000.09.21 清水　剛 )
// @(h) Fins3225.cpp		ver 01.00 ( 2000.01.27 清水　剛 )

// @(s)
// Fins3225コマンド作成関数群
// 本ファイルはシステムメニュー関連画面で使用する
// 関数を集めたものである。
//
// ============================================================================

/**
* @file Fins3225.cpp
* システムメニュー用通信コマンド作成用関数群
*/

// 2000.09.21	CS1ｼﾘｱﾙでの3225コマンドにFINSヘッダー追加
// 2000.09.23	Cｼﾘｰｽﾞ用ﾃﾞﾊﾞｲｽ範囲取得コマンド追加
// 2000.09.27	CS1ｼﾘｱﾙで強制ｾｯﾄ／ﾘｾｯﾄの場合はFinsｺﾏﾝﾄﾞをNTLinkｺﾏﾝﾄﾞでﾊﾟｯｸするよう変更
// 2000.09.28	CS1ｼﾘｱﾙでFinsｺﾏﾝﾄﾞをNTLinkｺﾏﾝﾄﾞでﾊﾟｯｸする場合はFinsHeadは固定値とした
// 2000.10.20	αで故障解除がエラーになる件修正
// 2000.10.24	CｼﾘｰｽﾞのEMバンク指定アクセス対応用関数追加
// 2000.11.02	Cｼﾘｰｽﾞの機種読み出しでEMサイズが0の場合はEMが存在しないよう設定
// 2002.08.01	CS1シリーズ用0104コマンド作成関数追加
/// [NSV800] 20080324 デバイスモニタのCJ2対応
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
//#include <stdio.h>
//#include <stdlib.h>
//#include <string.h>
//#include "Run.h"
//#include "IPSSRun.h"
#include "Apt_CommRun.h"
#include "StructUserFunc.h"
#include "StructDevMon.h"
#include "ProtUserFuncRun.h"
#include "resource.h"
#include "ComuConf.h"
//=============================
// [NSV3 Porting] <swap macro>
//=============================
#ifdef _LINUX
#define SWAPWORD(a) ((a>>8)&0xff)|((a<<8)&0xff00)
#endif/*_LINUX*/

// ==========================================================================
//	関数宣言
// ==========================================================================

// ==========================================================================
//	変数宣言
// ==========================================================================
// FINSメッセージのFINSヘッダ部分(FinsGatewayのFINSPCI部分)
const char	cHEAD[10] = { 0x80, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
const int		sz3225Head= 22;	// sz3225HEAD + szDispId
// NTLKユニットからRUTを通してそのまま指定文字列を送信するFINS3225コマンドのDispatch_ID
const short		nNTLK_RUT_CAPSULE = 6;
extern bool VLA_isEipHost( int );

// ==========================================================================
/// コピー元の後端とコピー先の頭部が重なっている場合、
// memcpy()だと正しくコピーできないので、後方からバイト単位にコピーする処理
// ==========================================================================
static void memslide( char* dst, char* src, short len ){
	dst += len;
	src += len;
	while( len-- > 0 ){
		*--dst = *--src;
	}
}

// ==========================================================================
//
// 機能		: Fins 3225ヘッダー作成
//
//			  タイプ： 1～10：NTLink	 & DispatchID
//
//					  11～20：RemortUART & DispatchID ( nType-10 )
//
// ==========================================================================
static short Fs_3225Hed( char *pcBuff, short nType ){
	ASSERT(pcBuff != NULL);

	const int	sz3225UUID = 18;
	const int	szDispId = 4;
	const char cNTLK3225[sz3225UUID] = { 0x32, 0x25,
		0x24, 0x27, 0x86, 0x40, 0x9B, 0x1A, 0x11, 0xD3,
		0x83, 0x1F, 0x00, 0x00, 0xF4, 0x90, 0x31, 0x26 };
	const char cRUT_3225[sz3225UUID] = { 0x32, 0x25,
		0x03, 0x7F, 0xAD, 0x20, 0xD0, 0x86, 0x11, 0xD2,
		0x99, 0x36, 0x00, 0x20, 0x18, 0x2C, 0x7E, 0x2D };

	char*	c3225head;
	char	nDispatchId;
	char	cDispID[szDispId] = { 0x00, 0x00, 0x00, 0x00 };

	if ( nType < 10 ){
		// NTLKユニット宛て（デバイスモニタ、プロコン機能）
		nDispatchId = (char)nType;
		c3225head = (char*)cNTLK3225;
	}else{
		// RemoteUARTユニット宛て（プロコン機能用）
		nDispatchId = (char)( nType - 10 );
		c3225head = (char*)cRUT_3225;
	}

	cDispID[3] = nDispatchId;
	memcpy( pcBuff, c3225head, sz3225UUID );
	memcpy( &pcBuff[sz3225UUID], cDispID, szDispId );
	return( 0 );
}


// ==========================================================================
//
// 機能		: NT Link コマンドからSUM値を加えたコマンドの生成
//
// ==========================================================================
static short Fs_NTLinkSum( char *pcBuff, short nSize ){
	ASSERT(pcBuff != NULL);
	ASSERT(nSize >= 0);

	short			i;
	unsigned long	ulSum = 0;
	unsigned short	unSum;

	for( i=0 ; i<nSize ; i++ ){
		ulSum += (BYTE)pcBuff[i];
	}
	unSum = (unsigned short)( ulSum & 0x0000FFFF );
//=========================================================
// [NSV3 Porting] : swap required for force on, force off functionality of device monitor through NTLink
//=========================================================
#ifdef _LINUX
			unSum = SWAPWORD(unSum);
#endif /*_LINUX*/
	memcpy( (void *)&pcBuff[i], (void *)&unSum, 2 );

	return( nSize+2 );
}

const int		szNTLKCmd_Len = 3;			// $CE_pktLen (CS mode)
const int		szFINSPCI = sizeof(cHEAD);	// FINSPCI
const int		szNTLK_SUM = 2;				// SUM

// ==========================================================================
// FINSコマンドをNTLK_FINSカプセルに組み込み、それをさらに
// NTLK_RUTカプセルに組み込んだ、NTLK向けFINSコマンドを生成
//
//									NTLK_RUTカプセルコマンド：dispatchID以降をRUTにリダイレクトする
//		3225			 2Bytes		Fs_3225Hed(*,nNTLK_RUT_CAPSULE)関数で生成
//		UUID			16Bytes
//		dispatchID		 4Bytes
//									NTリンク_FINSカプセルコマンド
//		CE				 1Byte		本関数で生成
//		packetLength	 2Bytes
//		raw_FINS_cmd	<nSize>		呼出元で準備
//		NTLK_SUM		 2Bytes
//
// 	入力：	char*		pcBuff	FINSコマンドデータ(raw_FINScmd)
//			short		nSize	FINSコマンドデータのバイト長
// 	出力：	char*		pcBuff	FINSコマンドデータ()
//	戻り値	short				FINSコマンドデータのバイト長
// ==========================================================================
static short Fs_NTLK_FINS_encapsule( char* pcBuff, short nSize ){
	// NTLKパケットサイズ : FINSPCI(10) + FinsCmd(nSize) + Sum(2)
	WORD	nNTLKpacketLen = szFINSPCI + nSize + szNTLK_SUM;
	char*	pNTLKpacket;
	char*	ptr;

	if ( NULL == pcBuff ){
		return	0;
	}

	// FINSコマンドをNT_Link FINS Capsuleの中に埋め込む
	// 3225_UUID_dispatchID=6 [ CE pktLen [FINS] sum ]
	memslide( &pcBuff[sz3225Head + szNTLKCmd_Len + szFINSPCI], pcBuff, nSize );

	// NTLK_FINSカプセル部分を構築し、NTLKコマンドにまとめる
	ptr = pNTLKpacket = pcBuff + sz3225Head;
	*ptr++ = 0xCE;								// NT_Link FINS Capsule(CSモード)
	*ptr++ = (BYTE)(nNTLKpacketLen >> 8);		// NT_Link packetLen (H)
	*ptr++ = (BYTE)(nNTLKpacketLen & 0xFF);		// NT_Link packetLen (L)
	memcpy( ptr, cHEAD, 10 );					// FINSPCI
	nSize += (szNTLKCmd_Len + szFINSPCI);		// NTLKサム値計算部分: [ CE + NtlkLen + FinsPci + raw_FINS ]
	Fs_NTLinkSum( pNTLKpacket, nSize );			// NTLKのサム値

	// NTLK_RUTカプセル部分を構築
	Fs_3225Hed( (char*)pcBuff, nNTLK_RUT_CAPSULE );	// NTLK_RUT_Capsule(3225_UUID_dispathID=6)
	nSize += (sz3225Head + szNTLK_SUM);			// 3225HED + CE + NtlkLen + FinsHead + [FinsCmd] + NTSum */
	return	nSize;
}



// ==========================================================================
//
// 機能		: Finsｱﾄﾞﾚｽ作成 [ 種別(2) + Ch(4) + Bit(2) ]
// 			  デバイスモニタ内デバイスID(enum値)をFINS変数種別に変換
//
// ==========================================================================
unsigned long Fs_FinsAddr( short nPROT, short nDevType, WORD wAddr, BYTE bBit ){
	BYTE	bCode;
	unsigned long	ulRet;

	
	// デバイスモニタでは、ＣＳ／ＣＪしかFINSデバイスアドレスを使用しない
	// ただし、NTLK接続時は、NTLKのFINSデバイスアドレス→NTLK_IOMアドレス変換があるので注意
	
	/************************************************************************/
	/* デバイス指定からＩ／Ｏメモリー種別を返す								*/
	/************************************************************************/
	switch ( nDevType ){
	case LDEV_LR:	/* 'L' リンクリレー */
		wAddr += 1000;				// 1000CH分下駄をはかせる
	case LDEV_CH:	/* CIO 入出力リレー	 */
		if ( bBit ) bCode = 0x30;
		else		bCode = 0xB0;
		break;
	case LDEV_WR:	/*'R' 内部補助リレー */
		if ( bBit ) bCode = 0x31;
		else		bCode = 0xB1;
		break;
	case LDEV_HR:	/* 'H' 保持リレー */
		if ( bBit ) bCode = 0x32;
		else		bCode = 0xB2;
		break;
	case LDEV_AR:	/* 'A' 補助記憶リレー */
		if ( isPLC_C_series( nPROT ) ){
			// SYSMAC-Cの場合
			wAddr += 2816;
			if ( bBit ) bCode = 0x00;
			else		bCode = 0x80;
		}else{
			if ( bBit ) bCode = 0x33;
			else		bCode = 0xB3;
		}
		break;
	case LDEV_DM:	/* 'D' データメモリ(読み書きＯＫ) */
		if ( bBit ) bCode = 0x02;
		else		bCode = 0x82;
		break;

	case LDEV_TIM:	/* 'TIM' タイマ		*/
	case LDEV_CNT:	/* 'CNT' カウンタ	*/
		if ( bBit ) bCode = 0x09;
		else		bCode = 0x89;
		if ( nDevType == LDEV_CNT ) wAddr |= 0x8000;
		break;
	case LDEV_TU:	/* 'TU' タイマ	 */
	case LDEV_CU:	/* 'CU' カウンタ */
		bCode = 0x09;
		if ( nDevType == LDEV_CU ) wAddr |= 0x8000;
		break;

	case LDEV_EM:	/* 'E' 拡張ﾃﾞｰﾀﾒﾓﾘ */
		if ( bBit ) bCode = 0x0A;
		else		bCode = 0x98;
		break;

	default:
		if ( (LDEV_EM0 <= nDevType) && (nDevType <= LDEV_EMF) ){			/* EM_0 ～ EM_F */
			if ( bBit ) bCode = 0x20;
			else		bCode = 0xA0;	// 0x90
			bCode |= nDevType - LDEV_EM0;
		}else if ( (LDEV_EM10 <= nDevType) && (nDevType <= LDEV_EM18) ){	/* EM10 ～ EM18 */
			if ( bBit ) bCode = 0xE0;
			else		bCode = 0x60;
			bCode |= nDevType - LDEV_EM10;
		}else{
			bCode = 0x80;
		}
		break;
	}

	if ( bBit != 0 ){//★
		bBit -= 1;	/* 0Bit目に対応するためにBit位置が１から設定されている */
	}

	ulRet = 0;
#ifndef _LINUX
	ulRet += (unsigned long)( (bCode<<24) & 0xFF000000 );
	ulRet += (unsigned long)( (wAddr<<8)  & 0x00FFFF00 );
	ulRet += (unsigned long)( (bBit)	  & 0x000000FF );
#else
	ulRet += (unsigned long)( (bCode) & 0x000000FF );				//[NSV3 Porting]: swap not required: Device monitor
#ifdef _LINUX
	wAddr = SWAPWORD(wAddr);										//[NSV3 Porting]: swap for WORD type : Device Monitor
#endif
	ulRet += (unsigned long)( (wAddr<<8)  & 0x00FFFF00 );
	ulRet += (unsigned long)( (bBit<<24)  & 0xFF000000 );
#endif

	return	ulRet;
}



// ==========================================================================
///
/// 表示用のデバイスアドレスをMailBox通信用デバイスアドレスに変換する
///
/// 表示用のデバイスアドレスはFINSデバイスアドレスのオフセット番号を意味する
///
// ==========================================================================
WORD Fs_MboxAddr( short nPrtType, short nDevType, short nDevAdr ){
	WORD	nIOMAddr;

	// FINSデバイスアドレスをMailBoxデバイスアドレスに変換する
	if( isPLC_C_series( nPrtType) ){
		// MailBoxの場合
		// 表示用アドレスと通信用アドレスが異なる

		// CシリーズPLCのデバイスへアクセスする場合のアドレスオフセット情報
		const WORD Channel[LDEV_EM0+1] = {
			//	NON,	DM,	CH,		TIM,	CNT,	HR,		AR,		LR,		WR,	EM,		EM0～
				0,		0,	0x0100,	0x0400,	0x0400,	0x0300, 0x03C8,	0x0000,	0,	0x4000,	0x4001
		};
		WORD	devOffset = nDevType;
		WORD	wMonAddr  = nDevAdr;
		if ( devOffset > LDEV_EM0 ){
			devOffset = LDEV_EM0;
		}

		if( (nDevType==LDEV_DM) || (nDevType>=LDEV_EM) ){
			wMonAddr += 0x0600;
		}

		wMonAddr <<= 1;
		/* IOMのベースアドレスとWOR演算していたものを加算に変更 2000.10.12 */
		nIOMAddr = wMonAddr + Channel[devOffset];

		/* CIOが256以上の場合はアドレス0x4100からとなる */
		if( nDevType == LDEV_CH && nDevAdr > 0xFF){
			nIOMAddr += 0x4000;
			/* CIOのIOM256以上 = ﾁｬﾈﾙ番号-(256*2)で計算 2000.10.18 */
			nIOMAddr -= 0x200;
		}
	}else{
		// FINSの場合
		// 表示用アドレスと通信用アドレスは同一
		nIOMAddr = nDevAdr;
	}

	return	nIOMAddr;
}






//*=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=
//* デバイスモニタ
//*=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=

// ==========================================================================
//
// 機能		: Ｃシリーズ機種読出：コマンド生成
// 備考		：MailBoxｺﾏﾝﾄﾞで機種読み出しを行いデバイスの最大値を取得する
//
// ==========================================================================
short Fs_GetPlcInfo( BYTE *pcBuff, short nPROT ){
	ASSERT(pcBuff != NULL);
	short	nSize;

	if ( !isPLC_C_series( nPROT ) ){
		return	0;
	}

	// MailBox
	BYTE	cCMD[8] = { 0xCF, 0x06,					// NTLK MailBoxコマンド
						0x2D, 0x04, 0x00, 0x01,		// NTLK MailBoxカプセル：MailBoxコマンド部分
						0x01, 0x07 };				// NTLK Sum
	Fs_NTLinkSum( (char *)cCMD, 6 );
	Fs_3225Hed( (char *)pcBuff, nNTLK_RUT_CAPSULE );
	memcpy( &pcBuff[sz3225Head], cCMD, 8 );
	nSize = sz3225Head + 8;					// 3225HED + CFｺﾏﾝﾄﾞ + MBｺﾏﾝﾄﾞ */

	return( nSize );
}

// ==========================================================================
//
// 機能		: Ｃシリーズ機種読出：受信編集
// 備考		：MailBoxｺﾏﾝﾄﾞで機種読み出しを行いデバイスの最大値を取得する
//
// ==========================================================================
void Fr_GetPlcInfo( BYTE *pcBuff, WORD *pwDevMax, WORD* pwDevMaxEmBankCnt, short nPROT ){
	ASSERT(pcBuff != NULL);
	ASSERT(pwDevMax != NULL);

	if ( !isPLC_C_series( nPROT ) ){
		return;
	}

	short	nOffset=28+2;	/* NTLKｺﾏﾝﾄﾞの戻り２バイトを考慮 */

	/* デバイス別マックス値を設定 */
	pwDevMax[0] = 0;
	pwDevMax[LDEV_CH] = (WORD)pcBuff[nOffset+5];
	pwDevMax[LDEV_LR] = (WORD)pcBuff[nOffset+6];
	pwDevMax[LDEV_HR] = (WORD)pcBuff[nOffset+7];
	pwDevMax[LDEV_AR] = (WORD)pcBuff[nOffset+8];
	memcpy( &pwDevMax[LDEV_TIM], &pcBuff[nOffset+9], 2 );
	memcpy( &pwDevMax[LDEV_CNT], &pcBuff[nOffset+9], 2 );
	memcpy( &pwDevMax[LDEV_DM], &pcBuff[nOffset+11], 2 );
	memcpy( &pwDevMax[LDEV_EM], &pcBuff[nOffset+13], 2 );

	/* PLC種別を見分ける */
	if ( pcBuff[nOffset+4] == 0x02 ){		/* C200Hｼﾘｰｽﾞ	*/
		if ( pcBuff[nOffset+1] & 0x80 ){	/* ﾃﾞｰﾀ領域有り */
			memcpy( &pwDevMax[LDEV_CH], &pcBuff[nOffset+45], 2 );
		}
	}

	/* ＥＭバンク数設定 */
	if ( pcBuff[nOffset+2] >= 56 ){			/* EMバンク指定有り */
		memcpy( &pwDevMax[LDEV_EM], &pcBuff[nOffset+69], 2 );
		memcpy(  pwDevMaxEmBankCnt, &pcBuff[nOffset+67], 2 );	// [NSV800] 2008/03/28 [FB/51]
		/* EMサイズが0の場合はEMは存在しない 2000.11.02 */
		if ( pwDevMax[LDEV_EM] != 0 ){
			(*pwDevMaxEmBankCnt) += 1;
		}
	} else {
		(*pwDevMaxEmBankCnt) = 0;
	}
}

// ==========================================================================
//
// 機能		: ＰＬＣ運転モード読出(RUN/MONITOR/PROGRAM)：コマンド作成
// 備考		：各デバイスモニタ画面において、ＰＬＣが選択済みなら、定周期呼出
//
// ==========================================================================
short Fs_StatRead( char *pcBuff, short nPROT ){
	ASSERT(pcBuff != NULL);

	short	nSize = 0;

	if ( isPLC_C_series( nPROT ) ){
		// MailBox
		if ( nPROT == PLC_MBOX_NT11 || nPROT == PLC_MBOX_NT1N ){
			// SYSMAC-C : C200H-α以外
			const char	cCMD[7]	   = { 0xCF, 0x05, 0x1A, 0x03, 0x00, 0x00, 0xF1 };
			Fs_3225Hed( pcBuff, nNTLK_RUT_CAPSULE );
			memcpy( &pcBuff[sz3225Head], cCMD, 7 );
			nSize = 29;
		}else{
			// SYSMAC-C : C200H-α
			const char	cCMD[8]	   = { 0xCF, 0x06, 0x1A, 0x04, 0x00, 0x01, 0x00, 0xF4 };
			Fs_3225Hed( pcBuff, nNTLK_RUT_CAPSULE );
			memcpy( &pcBuff[sz3225Head], cCMD, 8 );
			nSize = 30;
		}
	}else{
		// FINS (NTLKではNTLKユニット内でFINS変換する)
		const char	cCMD[2]	   = { 0x06, 0x01 };
		memcpy( &pcBuff[0], cCMD, 2 );
		nSize = 2;
	}

	return( nSize );
}

// ==========================================================================
//
// 機能:	ＰＬＣ運転モード読出(RUN/MONITOR/PROGRAM)：受信編集
// 備考:	プロコン機能時のみ実行し、デバイスモニタでは Dm_ModeName()
//			を用いて同じ箇所を受信編集していたが、この関数を利用する様に変更
//
// ==========================================================================
short Fr_StatRead( char *pcBuff, short *pStat, short nPROT ){
	ASSERT(pStat != NULL);
	BYTE	MainCode;	// メインレスポンスコード
	BYTE	Mode;		// モード

	/* パラメータチェック */
	if ( pcBuff == NULL ) return( -1 );

	/* レスポンスコード取得 */
	MainCode = (BYTE)pcBuff[2];

	if ( isPLC_C_series( nPROT ) ){
		// MailBox
		Mode = (BYTE)pcBuff[34];
	} else{
		// FINS
		Mode = (BYTE)pcBuff[5];
	}

	*pStat = 0;
	if ( MainCode == 0 ){
		if ( Mode <= 0x01 ){		// PROGRAM
			*pStat = 0x03;
		}
		else if ( Mode == 0x02 ){	// MONITOR
			*pStat = 0x05;
		}
		else if ( Mode == 0x04 ){	// RUN
			*pStat = 0x06;
		}
	}

	return	( *pStat == 0 ) ? -1 : 0;
}

// ==========================================================================
//
// 機能		: ＰＬＣ故障情報読出：受信編集：運転停止異常情報・運転継続異常情報
// 備考		：故障情報モニタ画面において、ＰＬＣが選択済みなら、定周期呼出
//
// ==========================================================================
void Fr_ErrData( char *pcBuff, WORD *pwErr1, WORD *pwErr2, short nPROT ){
	ASSERT(pcBuff != NULL);
	ASSERT(pwErr1 != NULL);
	ASSERT(pwErr2 != NULL);

	short	nOffset;

	if ( isPLC_C_series( nPROT ) ){
		// MailBox
		*pwErr1 = (WORD)pcBuff[40];
		*pwErr2 = (WORD)pcBuff[41];
	}else{
		// FINS
		/// [NSV8] FB/45 : FINS0601コマンドはNTLK内で変換処理するので、ETH/FINS共通
		nOffset = 6;
		memcpy( pwErr1, &pcBuff[nOffset  ], 2 );
		memcpy( pwErr2, &pcBuff[nOffset+2], 2 );
	}

}


// ==========================================================================
//
// 機能		: 故障解除
//
// ==========================================================================
short Fs_ErrCancel( char *pcBuff, short nPROT ){
	ASSERT(pcBuff != NULL);

	short	nSize = 0;

	if ( isPLC_C_series( nPROT ) ){
		// MailBox
		char	cCMD[8]	   = { 0xCF, 0x06, 0x05, 0x04, 0x00, 0x00, 0x00, 0x00 };
		Fs_NTLinkSum( cCMD, 6 );
		Fs_3225Hed( pcBuff, nNTLK_RUT_CAPSULE );
		memcpy( &pcBuff[sz3225Head], cCMD, 8 );
		nSize = 30;
	}else{
		// FINS
		const char	cCMD[4]	   = { 0x21, 0x01, 0xFF, 0xFE };
		memcpy( &pcBuff[0], cCMD, 4 );
		nSize = 4;
	}

	return( nSize );
}


// ==========================================================================
//
// 機能		:	ＰＬＣ運転モード変更
// 備考		:	ＰＬＣ運転モード選択時に呼出
//
// ==========================================================================
short Fs_StatChange( char *pcBuff, short nPROT, short nMode ){
	ASSERT(pcBuff != NULL);

	short	nSize = 0;

	/* PLC種別とプロトコルによりコマンドが異なる */
	if ( isPLC_C_series( nPROT ) ){
		// MailBox
		char	cCMD[8]	   = { 0xCF, 0x06, 0x04, 0x04, 0x00 }; // + nMode + sumH/sumLs
		cCMD[5] = (BYTE)nMode;
		Fs_NTLinkSum( cCMD, 6 );
		Fs_3225Hed( pcBuff, nNTLK_RUT_CAPSULE );
		memcpy( &pcBuff[sz3225Head], cCMD, 8 );
		nSize = 30;
	}else{
		// FINS (NTLKではNTLKユニット内でFINS変換する)
		if ( nMode == PLCMODE_PRG ){
			pcBuff[0] = 0x04;
			pcBuff[1] = 0x02;
			nSize = 2;
		} else {
			const char	cCMD[4]	   = { 0x04, 0x01, 0xFF, 0xFF }; // + nMode
			memcpy( &pcBuff[0], cCMD, 4 );
			pcBuff[4] = (char)nMode;
			nSize = 5;
		}
	}

	return( nSize );
}


// ==========================================================================
//
// 機能		: 強制セット／リセット実行
//
// ==========================================================================
short Fs_SetReset( char *pcBuff, PUF_DMON_INFO pDmInf, BYTE* bitPat, BYTE bForce ){
	ASSERT(pcBuff != NULL);

	if ( NULL == pDmInf ){
		return	0;
	}

	short nPROT = pDmInf->nPrtType;

	short		nSize  = 0;
	short		bno;
	short		i;

	TRACE4(("Fs_SetReset\n"));
	/* PLC種別とプロトコルによりコマンドが異なる */
	if ( isPLC_C_series( nPROT ) ){ // TypeB
		// MailBox
		// 対象チャネルアドレス ＋ 16接点×[強制フラグ]

		WORD	wDevAdr = Fs_MboxAddr( nPROT, pDmInf->nDevType, pDmInf->wMonAdr );
		memcpy( &pcBuff[0], &wDevAdr, 2 );
		memset( &pcBuff[2], 0x00, 8);

		if ( bForce == bBitForceCancel ){
			const char	bBitForceCancel2bits = ((bBitForceCancel<<4) | bBitForceCancel);
			// 強制解除コマンド作成 : 16ビット全部を強制解除する
			memset( &pcBuff[2], bBitForceCancel2bits, 8);
		}else{
			// 強制SET/強制RESET
			BYTE	bChkChar = ( bForce == bBitForceSet ) ? 'S' : 'R';

			/* 1Byteに2Bit分のSet情報を設定する */
			for( i=0,bno=15 ; i<16 ; i++,bno-- ){
				if ( bitPat[i*2] == bChkChar ){
					pcBuff[(bno/2)+2] |= bForce;
				}
				if ( bno%2 ) pcBuff[(bno/2)+2] <<= 4;
			}

			/* 4bit単位のＬ／Ｈが逆になっていた 2000.09.25 */
			for( i=0 ; i<8 ; i++ ){
				pcBuff[2+i] = ( (pcBuff[2+i]&0xF0)>>4 | (pcBuff[2+i]&0x0F)<<4 );
			}
		}

		bno = 10;
		if ( wDevAdr & 0x0001 ){
			pcBuff[bno] = pDmInf->nDevType - LDEV_EM0;
			bno += 1;
		}

		char	pTemp[16];
		memcpy( pTemp, pcBuff, 16 );
		Fs_3225Hed( pcBuff, nNTLK_RUT_CAPSULE );
		if ( nPROT == PLC_MBOX_NT11 || nPROT == PLC_MBOX_NT1N ){
			// SYSMAC-C : C200H-α以外
			char	cCMD[20] = { 0xCF, 0x0F, 0x2E, 0x0D, 0x00 };
			memcpy( &cCMD[5], pTemp, bno );
			Fs_NTLinkSum( cCMD, bno+5 );
			memcpy( &pcBuff[sz3225Head], cCMD, bno+5+2 );
			nSize = sz3225Head + bno + 7;					// 3225HED + CFｺﾏﾝﾄﾞ + MBｺﾏﾝﾄﾞ */
		}else{
			// SYSMAC-C : C200H-α
			char	cCMD[20] = { 0xCF, 0x10, 0x2E, 0x0E, 0x00 };
			memcpy( &cCMD[5], pTemp, 11 );
			Fs_NTLinkSum( cCMD, 16 );
			memcpy( &pcBuff[sz3225Head], cCMD, 16+2 );
			nSize = sz3225Head + 18;						// 3225HED + CFｺﾏﾝﾄﾞ + MBｺﾏﾝﾄﾞ */
		}
	}else{
		// FINS

		// 2301 + <操作ビット個数> + [ 強制フラグ＋対象チャネルアドレス ]×操作ビット個数

		WORD	wForce;
		char	cFins2301[2] = { 0x23, 0x01 };
		memcpy( pcBuff, cFins2301, 2 );
		if ( bForce == bBitForceCancel ){
			// 強制解除→指定チャネル内の全16ビットについて強制解除を行う
			wForce = 0xFFFF;
			for( i=bno=0 ; i<16 ; i++ ){
				unsigned long	ulAddr;		/* デバイスアドレス    */
				ulAddr = Fs_FinsAddr( nPROT, pDmInf->nDevType, pDmInf->wMonAdr, i+1 );
				TRACE4(("Fs_SetReset#FINS Cancel:%02X:%04X\n",pDmInf->nDevType,ulAddr));
				pcBuff[4+bno*6  ] = 0xFF;
				pcBuff[4+bno*6+1] = 0xFF;
				memcpy( &pcBuff[4+bno*6+2], &ulAddr, 4 );
				bno++;
			}
		}else{
			// 強制SET/RESET
			// 強制SET時は「S」、強制RESET時は「R」が指定されたビットのみ行う
			BYTE	bChkChar;
			if ( bForce == bBitForceSet ){
				wForce = 0x0001;	// 強制SET
				bChkChar = 'S';
			}else{
				wForce = 0x0000;	// 強制RESET
				bChkChar = 'R';
			}
			for( i=bno=0 ; i<16 ; i++ ){
				if ( bitPat[i*2] == bChkChar ){
					TRACE4(("Fs_SetReset#FINS Set/Rst:%02X:%04X\n",pDmInf->nDevType,pDmInf->wMonAdr));
					unsigned long	ulAddr;		/* デバイスアドレス    */
					ulAddr = Fs_FinsAddr( nPROT, pDmInf->nDevType, pDmInf->wMonAdr, i+1 );
//=============================================
// [NSV3 Porting] <swap required for 'S'/'R'>
//=============================================
#ifdef _LINUX
					WORD wForce_dmy = SWAPWORD(wForce);
					memcpy( &pcBuff[4+bno*6  ], &wForce_dmy, 2 );	/* 強制モード */
#else
					memcpy( &pcBuff[4+bno*6  ], &wForce, 2 );	/* 強制モード */
#endif/*_LINUX*/
					memcpy( &pcBuff[4+bno*6+2], &ulAddr, 4 );
					bno++;
				}
			}
		}
		pcBuff[2] = 0;
		pcBuff[3] = bno;

		nSize = 4 + (6*bno);	// [FinsCmd]

		if ( nPROT == PLC_FINS_NT1N ){
			// NTLK1:N

			// NTLK-FINSカプセル化
			nSize = Fs_NTLK_FINS_encapsule( pcBuff, nSize );
		}
	}

	return	nSize;
}

// ==========================================================================
//
// 機能		: TU/CUのセット／リセットコマンド作成
//
// 備考		：2000.09.27作成
//
// ==========================================================================
short Fs_TUCUSetReset( BYTE *pcBuff, short nPROT, short wDevType, WORD wAddr, BYTE bSetReset ){
	ASSERT(pcBuff != NULL);

	short	nSize	= 0;

	if ( NULL == pcBuff ){
		return	0;
	}

	if ( isPLC_C_series( nPROT ) ){
		// MailBox

		// モニタアドレスからＩＯＭアドレスを求める
		wAddr = Fs_MboxAddr( nPROT, wDevType, wAddr );

		// Ｃシリーズでは、TUとCUは同一エリアを指す
		char	cCMD[11]	= { 0xCF, 0x08, 0x2E, 0x06, 0x00 };
		memcpy( &cCMD[5], &wAddr, 2 );
		cCMD[7] = bSetReset;
		Fs_NTLinkSum( cCMD, 8 );
		Fs_3225Hed( (char *)pcBuff, nNTLK_RUT_CAPSULE );
		memcpy( &pcBuff[sz3225Head], cCMD, 10 );
		nSize = 32;
	}else{
		// FINS
		BYTE	cFins[10] = { 0x23, 0x01, 0x00, 0x01  };
		const WORD	wSet	= 0x0001;
		const WORD	wReset	= 0x0000;
		const WORD	wCancel = 0xFFFF;
		WORD			wForce;
		unsigned long	ulAddr;

		switch( bSetReset ){
		case 0x05: wForce = wSet;		break;
		case 0x04: wForce = wReset;		break;
		default:
		case 0x08: wForce = wCancel;	break;
		}

		// 第4引数はBitアクセス指定を意味するので、TIM/CNTもTU/CUに振替される
		ulAddr = Fs_FinsAddr( nPROT, wDevType, wAddr, 1 );
//====================================================================================
// [NSV3 Porting] Swap required for TIM memory change write : DM
//====================================================================================
#ifdef _LINUX
		WORD wForce_dmy = SWAPWORD(wForce);
		memcpy( &cFins[4], &wForce_dmy, 2 );
#else
		memcpy( &cFins[4], &wForce, 2 );
#endif/*_LINUX*/
		memcpy( &cFins[6], &ulAddr, 4 );
		cFins[9] = 0x00;
		memcpy( pcBuff, cFins, 10 );
		nSize = 10;

		if ( nPROT == PLC_FINS_NT1N ){
			// NTLK1:N

			// NTLK-FINSカプセル化
			nSize = Fs_NTLK_FINS_encapsule( (char*)pcBuff, nSize );
		}
	}

	return( nSize );
}


// ==========================================================================
//
// 機能		: TU/CU情報の取得
//
// 備考		：2000.09.27作成
//
// <MaiBox>
//	 Cmd : 3225 + CF 09 30 83 04 0800 0400 + SUM
//						↑		 ↑	  ↑
//					   [CMD]	 TUCU TIM/CNT [ｱﾄﾞﾚｽ]
//
//	 Rcv : 3225 + 4F 0E 00 84 08 00 6000 6000 0000 6000 + SUM
//									↑	 ↑	  ↑   ↑
//									TUCU Stat 値   Stat
//
// <Fins(NTCmdPack)>
//	 Cmd : 3225 + CE 00 16 + FinsHead + 01 04 09 000000 89 000000
//												 ↑		   ↑
//												 ｱﾄﾞﾚｽ	   ｱﾄﾞﾚｽ
//
//	 Rcv : 3225 + 4E 00 15 + FinsHead + 01 04 0000 09 00 89 0100
//						↑						   ↑	 ↑
//						ﾚｽﾎﾟﾝｽｺｰﾄﾞ				   TU/CU TIM/CNT
//
// ==========================================================================
short Fs_TUCUMonitor( BYTE *pcBuff, short nPROT, short wDevType, WORD wAddr ){
	ASSERT(pcBuff != NULL);

	short	nSize = 0;
	if ( NULL == pcBuff ){
		return	0;
	}

	/* PLC種別とプロトコルによりコマンドが異なる */
	if ( isPLC_C_series( nPROT ) ){
		// MailBox

		// モニタアドレスからＩＯＭアドレスを求める
		wAddr = Fs_MboxAddr( nPROT, wDevType, wAddr );

		/* 511以上ならエラー 2000.09.29 */
		/* IOMｱﾄﾞﾚｽ(Byte単位)なので２で割って計算する 2000.10.11 */
		if ( ((wAddr-0x0400)/2) > 511 ){
			return	0;
		}

		// SYSMAC-Cシリーズは、TIM/CNT共に同じ領域
		char	cCMD[11]	= { 0xCF, 0x09, 0x30, 0x83, 0x04 };
		memcpy( &cCMD[7], &wAddr, 2 );
		wAddr += 0x0400;
		memcpy( &cCMD[5], &wAddr, 2 );
		Fs_NTLinkSum( cCMD, 9 );
		Fs_3225Hed( (char *)pcBuff, nNTLK_RUT_CAPSULE );
		memcpy( &pcBuff[sz3225Head], cCMD, 11 );
		nSize = 33;
	}else{
		// FINS
									//    TU/CU                   TIM/CNT
									//    ↓    addH, adrL        ↓    adrH, adrL
		BYTE	c0104[10] = { 0x01, 0x04, 0x09, 0x00, 0x00, 0x00, 0x89, 0x00, 0x00, 0x00 };
		char	cTemp[4];
		unsigned long	ulAddr;

		// CS/CJシリーズは、TIM/CNTで別の領域(wDevTypeを用いて切分け)
		ulAddr = Fs_FinsAddr( nPROT, wDevType, wAddr, 0 );
		memcpy( cTemp, &ulAddr, 4 );

		// FINSコマンドを直接発行
		memcpy( pcBuff, c0104, 10 );
		pcBuff[7] = pcBuff[3] = cTemp[1];	// アドレスオフセットH
		pcBuff[8] = pcBuff[4] = cTemp[2];	// アドレスオフセットL
		nSize = 10;

		if ( nPROT == PLC_FINS_NT1N ){
			// NTLK1:N

			// NTLK-FINSカプセル化
			nSize = Fs_NTLK_FINS_encapsule( (char*)pcBuff, nSize );
		}
	}

	return	nSize;
}

// ==========================================================================
//
// 機能		: TU/CU取得結果取出し
//
// 備考		：2000.09.27作成
//
// ==========================================================================
short Fr_TUCUMonitor( BYTE *pcRcvBuf, short nPROT, WORD *pwData, BYTE *pbFlg ){
	ASSERT(pcRcvBuf != NULL);

	WORD	wStat;
	BYTE	bStat;

	/* PLC種別とプロトコルによりコマンドが異なる */
	if ( isPLC_C_series( nPROT ) ){
		// MailBox
		memcpy( pwData, &pcRcvBuf[28+10], 2 );	/* 現在値取得 */
		memcpy( &wStat, &pcRcvBuf[28+12], 2 );	/* ステータス情報取得 */
		wStat &= 0x8000;						/* 最上位ビットをON/OFF */
	}else{
		// FINS
		if ( nPROT == PLC_FINS_NT1N ){
			/* CS1 NTLink Fins */
			memcpy( pwData, &pcRcvBuf[28+20], 2 );	/* 現在値取得 */
			wStat = (WORD)pcRcvBuf[28+18];			/* ステータス情報取得 */
		}else{
			/* CS1 Ethernet Fins */
			memcpy( pwData, &pcRcvBuf[7], 2 );		/* 現在値取得 */
			wStat = (WORD)pcRcvBuf[5];				/* ステータス情報取得 */
//==============================================================
// [NSV3 Porting] swap required for TIM and CNT values display
//==============================================================
#ifdef _LINUX
			*pwData = SWAPWORD(*pwData);
#endif/*_LINUX*/
		}
	}
	if		( *pbFlg == 'S' && wStat == 0 ) *pbFlg = 'R';
	else if ( *pbFlg == 'R' && wStat != 0 ) *pbFlg = 'S';
	else if ( *pbFlg != 'S' && wStat != 0 ) *pbFlg = 'o';
	else if ( *pbFlg != 'R' && wStat == 0 ) *pbFlg = ' ';

	return( 0 );
}

// ============================================================================
//
// 機能		: EMバンク指定情報の取得
//
// 備考		：2000.10.24作成
//
// <MaiBox>
//	 Cmd : 3225 + CF CmdSize 4D 86 00 02 00 01 <0000 ･･･ 0000> + 4C00･･･ + SUM
//							 ↑	   ↑			↑				 ↑
//							[CMD]  DatSize		[EM BankNo(50)]	 [ｱﾄﾞﾚｽ]
//
//	 Rcv : 3225 + 4F 08 00 84 00 00 0000･･･ + SUM
//							  ↑	↑
//							  Size	値
//
// ============================================================================
short Fs_EmMonitor( BYTE *pcBuff, short nPROT, short nDev, WORD wAddr, WORD nCnt ){
	ASSERT(pcBuff != NULL);
	ASSERT(nCnt >= 0);

	short	nSize = 0;

	if ( isPLC_C_series( nPROT ) ){
		// MailBox

		// モニタアドレスからＩＯＭアドレスを求める
		wAddr = Fs_MboxAddr( nPROT, nDev, wAddr );

		char	cCMD[256]	 = { 0xCF, 0x00, 0x4D, 0x86, 0x00, 0x02, 0x00, 0x01 };
		WORD	i;
		BYTE	bCmdSize  = (BYTE)(58 + nCnt * 2);
		BYTE	bDataSize = (BYTE)(50 + nCnt * 2);
		BYTE	bBankNo	  = (BYTE)(nDev - LDEV_EM0);

		/* Fins3225コマンドヘッダー作成 */
		Fs_3225Hed( (char *)pcBuff, nNTLK_RUT_CAPSULE );
		/* バンクNo指定 */
		bBankNo = ((bBankNo<<4)&0xF0) | (bBankNo&0x0F);
		/* MBコマンド作成 */
		cCMD[1] = bCmdSize;
		cCMD[4] = bDataSize;
		memset( &cCMD[8], bBankNo, 50 );
		for( i=0 ; i<nCnt ; i++ ){
			memcpy( &cCMD[58+(i*2)], &wAddr, 2 );
			wAddr += 2;
		}
		Fs_NTLinkSum( cCMD, (short)bCmdSize );
		memcpy( &pcBuff[sz3225Head], cCMD, bCmdSize+2 );
		nSize = sz3225Head + (short)bCmdSize + 2;
	}
	else {
		nSize = 8;
	}

	return( nSize );
}

// ==========================================================================
//
// 機能		: ＣシリーズMailBox： EMバンク指定取得結果取出し：コマンド生成
//
// 備考		：2000.10.24作成
//
// ==========================================================================
short Fr_EmMonitor( BYTE *pcRcvBuf, short nPROT, WORD *pwData, WORD nCnt ){
	ASSERT(pcRcvBuf != NULL);
	ASSERT(nCnt >= 0);

	/* Cｼﾘｰｽﾞの場合のみMBにて取り出す */
	if ( isPLC_C_series( nPROT ) ){
		memcpy( pwData, &pcRcvBuf[28+6], (2*nCnt) );	/* EMの値 */
	}

	return( 0 );
}

// ==========================================================================
//
// 機能		: ＣシリーズMailBox： EMバンク指定書き出し：コマンド生成
//
// 備考		：2000.10.24作成
//
// ==========================================================================
short Fs_EmWrite( BYTE *pcBuff, short nPROT, short nDev, WORD wAddr, WORD wData ){
	ASSERT(pcBuff != NULL);

	short	nSize = 0;
	BYTE	bBankNo = (BYTE)(nDev - LDEV_EM0);

	/* Cｼﾘｰｽﾞの場合のみMailBoxにて書き込む*/
	if ( isPLC_C_series( nPROT ) ){
		// MailBox

		// モニタアドレスからＩＯＭアドレスを求める
		wAddr = Fs_MboxAddr( nPROT, nDev, wAddr );

		char	cCMD[14]	= { 0xCF, 0x0C, 0x0E, 0x88, 0x02, 0x00 };
		Fs_3225Hed( (char *)pcBuff, nNTLK_RUT_CAPSULE );	/* Fins3225コマンドヘッダー作成 */
		memcpy( &cCMD[6], &wAddr, 2 );		/* EMのｱﾄﾞﾚｽ		*/
		cCMD[8] = 1;						/* 読み出しch数		*/
		cCMD[9] = bBankNo;					/* EMバンク番号		*/
		memcpy( &cCMD[10], &wData, 2 );		/* 書き込みデータ	*/
		Fs_NTLinkSum( cCMD, 12 );
		memcpy( &pcBuff[sz3225Head], cCMD, 14 );
		nSize = sz3225Head + 14;
	} else {
		nSize = 10;
	}

	return( nSize );
}


// ==========================================================================
/**
* Fs_0104Monitorの説明 \n
* Finsの複合読出しコマンド（コマンドコード0104）を作成する \n
* シリアル通信（NTLink1:N）の場合はNTリンクコマンドを作成する \n
* Ethernetの場合はFinsコマンドをそのまま使用可能 \n
* CS1系以外のPLC種別の場合はコマンド作成しない \n
* パラメータのデバイスタイプとアドレス番号のテーブル数は一致していることを \n
* 前提とする。 \n
*  <Fins(NTCmdPack)>\n
*	 Cmd : 3225 + UUID + DISPID + CE 00 16 + FinsHead + 01 04 ･･･\n
*		   [22Byte			  ]\n
*
* @param	BYTE*	pcBuff			I/O:Finsコマンドバッファ
* @param	short	nPROT			I  :PLC通信種別
* @param	short*	pDevType		I  :デバイスタイプテーブル
* @param	WORD*	pAddr			I  :アドレス番号テーブル
* @param	short	nCnt			I  :デバイスタイプテーブル数
*
* @return	short	0	 :PLC種別が対象外\n
*					1以上:コマンドサイズ
*
* @see		Dm_SwtichBox
*/
// ==========================================================================
short Fs_0104Monitor(
	BYTE		*pcBuff,					// Finsコマンドバッファ
	short		nPROT,						// PLC通信種別
	WORD		*pDevType,					// デバイスタイプテーブル
	WORD		*pAddr,						// アドレス番号テーブル
	short		nCnt						// デバイスタイプテーブル数
){
	short	nSize = 0;
	short	nFinsCmdCnt;
	short	i,j;
	ULONG	ulFinsAddr;

	BYTE	cFins[130] = { 0x01, 0x04 };	/* デバイス種別(1Byte), アドレス(2Bye), ビット(1Byte) */

	/* パラメータチェック */
	if( (pcBuff==NULL) || (pDevType==NULL) || (pAddr==NULL) ){
		return( 0 );
	}
	if( (nCnt<0) || (nCnt>16) ){
		return( 0 );
	}

	if ( isPLC_C_series( nPROT ) ){
		// SYSMAC-Cの場合はこの関数を呼び出さないので来ないはず
		nSize=0;
	}else{
		/* Finsコマンドを作成する */
		for( i=j=0 ; i<nCnt ; i++ ){
			if( pDevType[i] == LDEV_NON ){
				continue;
			}

			ulFinsAddr = Fs_FinsAddr( nPROT, pDevType[i], pAddr[i], 0 );
			memcpy( &cFins[2+(j*4)], (BYTE *)&ulFinsAddr, 4 );
			j++;
		}
		/* コマンドが無い場合はサイズ0とする */
		if( j == 0 ){
			return	0;
		}
		memcpy( pcBuff, cFins, 2+(j*4) );
		nSize = 2+(j*4);

		if ( nPROT == PLC_FINS_NT1N ){
			// NTLK1:N

			// NTLK-FINSカプセル化
			nSize = Fs_NTLK_FINS_encapsule( (char*)pcBuff, nSize );
		}
	}

	return	nSize;
}

// ==========================================================================
/**
* Fr_0104Monitorの説明 \n
* Fs_0104Monitorにより送信されたコマンドの受信結果を取得する。\n
* 受信した結果は受信結果テーブルに格納する \n
*	 Rcv : 3225 + RES + UUID + DISPID + STATUS + 4E 00 15 + \n
*		   [24Byte					]	[4Byte]\n
*		   FinsHead + 01 04 0000 09 XX 00 0000 ･･･\n
*
*
* @param	BYTE	*pcRcvBuff		I  :Finsコマンドバッファ
* @param	short	nPROT			I  :PLC＆通信タイプ
* @param	WORD	*pwData			O  :受信結果テーブル
* @param	short	nCnt			I  :受信結果テーブル数
*
* @return	short	1:常に1\n
*
* @see		Dm_SwtichBox
*/
// ==========================================================================
short Fr_0104Monitor(
	BYTE*		pcRcvBuff,					// 受信データ
	short		nPROT,						// PLC＆通信タイプ
	WORD*		pDevType,					// デバイスタイプテーブル
	WORD*		pwData,						// 受信結果テーブル
	short		nCnt						// 受信結果テーブル数
){
	BYTE	bType;
	short	i;
	short	nPos;

	/* パラメータチェック */
	if( (pcRcvBuff==NULL) || (pDevType==NULL) || (pwData==NULL) ){
		return( 1 );
	}
	if( (nCnt<0) || (nCnt>16) ){
		return( 1 );
	}

	/* PLC種別確認(CS/CJ/CP1L/CJ2シリーズのみ) */
	if ( nPROT == PLC_FINS_NT1N ){
		nPos = 28 + 17;		/* 3225 + (NTLink + FinsHed + Res) */
	} else if ( nPROT == PLC_FINS_ETN ){
		nPos = 4;			/* Res = 0104 + MRES + SRES */
	} else {
		return( 1 );
	}

	/* 受信バッファから受信データを取得する */
	for( i=0 ; i<nCnt ; i++ ){
		if( pDevType[i] == LDEV_NON ){ continue; }
		bType = (BYTE)pcRcvBuff[nPos];
		nPos++;
		if( bType == 0x09 ){	/* TU or CU */
			pwData[i] = (WORD)pcRcvBuff[nPos];
			nPos += 1;
		} else {				/* TU,CU以外 */
			memcpy( &pwData[i], &pcRcvBuff[nPos], 2 );	/* 現在値取得 */
			nPos += 2;
		}
	}

	return( 1 );
}






//*=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=
//* NT LINK 1:N
//*=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=

// ==========================================================================
//
// 機能		: NTLKのＣＳモードインのコマンド生成
//		CS/CJ/CJ2/CP1LシリーズのNTリンクでは、起動時は、既存NTリンク接続機種
//		への互換性維持用のCVモードで起動する。しかし、CS/CJ/CJ2/CP1Lで拡張され
//		たデバイス範囲にアクセスするには、CSモードに切り換える必要がある。
//		この切換はサポートプログラムAreaCheckにより、運転開始前に1回だけ実施される。
//		もし運転開始以降に、PLC側だけ電断すると、PLCはCVモードに戻ってしまう。
//		そこに、CSモードのコマンドを発行すると、エラーが発生する。
//
//		この障害の普及には、PLCをCSモードに切換え直す必要がある。
//		そのためにAreaCheckを再実行することは仕組み上できないため、RUNが切換コ
//		マンドを発行する。
//
// ==========================================================================
short Fs_CS1Reset( char *pcBuff, short nPROT ){
	// CS1/CJ1/CJ2/CP1LシリーズのNTLK1:N接続でなければ、送信しない
	if ( nPROT != PLC_FINS_NT1N ){
		return	0;
	}

	// NTLK1:Nの３バイト機種読出コマンド(CSモードin)
	const char cNTLKC2_03[5] = { 0xC2, 0x03, 0x00, 0x00, 0xC5 };

	Fs_3225Hed( pcBuff, nNTLK_RUT_CAPSULE );
	memcpy( &pcBuff[sz3225Head], cNTLKC2_03, 55 );
	return	sz3225Head + 5;
}

// ==========================================================================
//
// 機能		: 優先登録　NTLink 1:N
// 備考		: システムメモリにて、優先登録ビットがＯＮになった時に実行する
//			  現在の仕様では、優先登録は実行しない
//
// ==========================================================================
short Fs_PlcEntry( char *pcBuff, short isCSmode ){
	ASSERT(pcBuff != NULL);

	short	nSize = 0;

	/* 優先登録コマンドヘッダー作成 */
	Fs_3225Hed( pcBuff, nNTLK_RUT_CAPSULE );

	if ( isCSmode == 0 ){
		// 非CSモード	(NTリンクのパケットサイズ=1BYTE幅)
		const char	cCMD[5]	   = { 0xC9, 0x03, 0x00, 0x00, 0xCC };
		memcpy( &pcBuff[sz3225Head], cCMD, 5 );
		nSize = sz3225Head + 5;
	}
	else{
		// CSモード		(NTリンクのパケットサイズ=2BYTE幅)
		const char	cCMD[6]	   = { 0xC9, 0x00, 0x03, 0x00, 0x00, 0xCC };
		memcpy( &pcBuff[sz3225Head], cCMD, 6 );
		nSize = sz3225Head + 6;
	}

	return( nSize );
}

// ==========================================================================
//
// 機能		: 優先登録解除　NTLink 1:N
// 備考		: システムメモリにて、優先登録ビットがＯＦＦになった時に実行する
//			  現在の仕様では、優先登録解除は起動時以外は実行しない
//
// ==========================================================================
short Fs_PlcRelease( char *pcBuff, short isCSmode ){
	ASSERT(pcBuff != NULL);

	short	nSize = 0;

	/* 優先登録コマンドヘッダー作成 */
	Fs_3225Hed( pcBuff, nNTLK_RUT_CAPSULE );

	if ( isCSmode == 0 ){
		// 非CSモード	(NTリンクのパケットサイズ=1BYTE幅)
		const char	cCMD[5]	   = { 0xC9, 0x03, 0x01, 0x00, 0xCD };
		memcpy( &pcBuff[sz3225Head], cCMD, 5 );
		nSize = sz3225Head + 5;
	}else{
		// CSモード		(NTリンクのパケットサイズ=2BYTE幅)
		const char	cCMD[6]	   = { 0xC9, 0x00, 0x03, 0x01, 0x00, 0xCD };
		memcpy( &pcBuff[sz3225Head], cCMD, 6 );
		nSize = sz3225Head + 6;
	}

	return( nSize );
}






//*=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=
// プロコン
//*=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=

// ==========================================================================
//
// 機能		: プロコンバスのＢＣＣを加えたコマンド作成
//
// ==========================================================================
short Prbus_AddBcc( char *pcBuff, short nSize ){
	ASSERT(pcBuff != NULL);
	ASSERT(nSize >= 0);

	short			i;
	unsigned char	ucBcc = 0;

	for( i=0 ; i<nSize ; i++ ){
		ucBcc ^= pcBuff[i];
	}
	memcpy( (void *)&pcBuff[i], (void *)&ucBcc, 1 );

	return( nSize+1 );
}

// ==========================================================================
//
// 機能		: 3225コマンドステータスチェック
//
// ==========================================================================
short Fr_3225Stat( char *pcBuff ){
	ASSERT(pcBuff != NULL);

	BYTE	bStat = pcBuff[24];

	bStat >>= 6;
	bStat &= 0x03;
	return( bStat );

}

// ==========================================================================
// 1-1)
// 機能		: RemorteUARTへの強制接続（レスポンス無し）
//
// ==========================================================================
short Fs_RUT_ConnectF( char *pcBuff, short nNet, short nNode, short nUnit ){
	ASSERT(pcBuff != NULL);
							  /* Net   Node	 Unit */
	char	cCMD[4] = { 0xFF, 0x00, 0x00, 0x00 };
	short	nSize	= 0;

	/* Fins3225コマンドヘッダー作成 */
	Fs_3225Hed( pcBuff, 16 );
	nSize += sz3225Head;

	/* パラメータ設定 */
	cCMD[1] = (BYTE)nNet;
	cCMD[2] = (BYTE)nNode;
	cCMD[3] = (BYTE)nUnit;
	/* アプリのアドレスは省略しないと正常動作しない 2000.06.23 */
	memcpy( &pcBuff[sz3225Head], cCMD, 1 );
	nSize += 1;

	return( nSize );
}

// ==========================================================================
// 1-5)
// 機能		: RemorteUARTへの強制解除（ﾚｽﾎﾟﾝｽﾃﾞｰﾀ無し）
//
// ==========================================================================
short Fs_RUT_DisconnectF( char *pcBuff ){
	ASSERT(pcBuff != NULL);

	char	cCMD = 0xFF;
	short	nSize;

	/* Fins3225コマンドヘッダー作成 */
	Fs_3225Hed( pcBuff, 17 );
	pcBuff[sz3225Head] = cCMD;
	nSize = sz3225Head + 1;

	return( nSize );
}

// ==========================================================================
// 1-2)
// 機能		: RemorteUARTの通信条件をプロコンバスモードへ変更（ﾚｽﾎﾟﾝｽﾃﾞｰﾀ無し）
//
// ==========================================================================
short Fs_RUT_ChgPrcnbus( char *pcBuff, short nPlc ){
	ASSERT(pcBuff != NULL);
						// Comm. Speed[4 bytes]		DatSz	StpSz	Parity
	char	cCMD[7] = { 0x00, 0x00, 0x00, 0x00,		0x08,	0x01,	'N' };
	short	nSize;
	ULONG	lrate;

	/* Fins3225コマンドヘッダー作成 */
	Fs_3225Hed( pcBuff, 18 );

	/* パラメータ設定 */
	if ( nPlc == OMPLC_C )	lrate = 19200;
	else					lrate = 38400;
	memcpy( (void *)cCMD, (void *)&lrate, 4 );
	memcpy( &pcBuff[sz3225Head], cCMD, 7 );
	nSize = sz3225Head + 7;

	return( nSize );
}

// ==========================================================================
// 1-3)
// 機能		: プロコンバス終了
//
// ==========================================================================
short Fs_EndPrcnbus( char *pcBuff ){
	ASSERT(pcBuff != NULL);
	char	cCMD[2] = { 0x95, 0x95 };
	short	nSize;

	/* Fins3225コマンドヘッダー作成 */
	Fs_3225Hed( pcBuff, 14 );

	/* パラメータ設定 */
	memcpy( &pcBuff[sz3225Head], cCMD, 2 );
	nSize = sz3225Head + 2;

	return( nSize );
}

// ==========================================================================
// 4),5)
// 機能		: プロコンバスへ変更
//
// ==========================================================================
short Fs_ChgPrcnbus( char *pcBuff ){
	ASSERT(pcBuff != NULL);

	char	cCMD[4] = { 0xCA, 0x02, 0x00, 0xCC };
	short	nSize;

	/* Fins3225コマンドヘッダー作成 */
	Fs_3225Hed( pcBuff, nNTLK_RUT_CAPSULE );

	/* パラメータ設定 */
	memcpy( &pcBuff[sz3225Head], cCMD, 4 );
	nSize = sz3225Head + 4;

	return( nSize );
}

short Fr_ChgPrcnbus( char *pcBuff, short nPrt ){
	ASSERT(pcBuff != NULL);

	short	nret;
	nret = Fr_3225Stat( pcBuff );
	if ( nret >= 3 ) return( -1 );

	if ( nPrt == PLC_MBOX_NT11 || nPrt == PLC_FINS_NT11 ){
		if ( pcBuff[28] != 0x06 ) return( -1 );
	}
	else if ( nPrt == PLC_FINS_NT1N ){
		if ( pcBuff[28] == 0x08 )	   return( PLCMODE_RUN );
		else if ( pcBuff[28] == 0x04 ) return( PLCMODE_MON );
		else						   return( PLCMODE_PRG );
	}

	return( 0 );
}

// ==========================================================================
// 6)
// 機能		: RemorteUARTへの接続
//
// ==========================================================================
short Fs_RUT_Connect( char *pcBuff ){
	short	nSize;

	/* Fins3225コマンドヘッダー作成 */
	Fs_3225Hed( pcBuff, 16 );
	nSize = sz3225Head;

	return( nSize );
}

// ==========================================================================
// 8)
// 機能		: モード変更コマンドを送信
//
// ==========================================================================
short Fs_RUT_SendModeChg( char *pcBuff, short nMode ){
	ASSERT(pcBuff != NULL);

	char	cCMD[3] = { 0x90, 0x00, 0x00 };
	short	nSize;

	/* Fins3225コマンドヘッダー作成 */
	Fs_3225Hed( pcBuff, 14 );

	/* パラメータ設定 */
	cCMD[1] = (BYTE)nMode;	/* 変更モード */
	Prbus_AddBcc( cCMD, 2 );
	memcpy( &pcBuff[nSize], cCMD, 3 );
	nSize = sz3225Head + 3;

	return( nSize );
}

/// 呼出箇所が存在しない
#if 0
short Fr_RUT_SendModeChg( char *pcBuff, short nMode ){
	ASSERT(pcBuff != NULL);

	if ( (BYTE)nMode == (BYTE)pcBuff[29] ) return( 0 );
	else								   return( -1 );
}
#endif

// ==========================================================================
// B)
// 機能		: プロコンコマンド発行
//
// ==========================================================================
short Fs_PrcnCmd( char *pcBuff, BYTE bHed, char *cBus, short nData ){
	ASSERT(pcBuff != NULL);

	short	nSize = 0;
	short	nCmd  = 0;

	/* Fins3225コマンドヘッダー作成 */
	Fs_3225Hed( pcBuff, 14 );
	nSize += sz3225Head;

	/* コマンドヘッダ */
	pcBuff[nSize] = bHed;
	nCmd = 1;

	/* データ作成 */
	if ( nData != 0 ){
		memcpy( &pcBuff[nSize+nCmd], cBus, nData );
		nCmd += nData;
	}

	/* BCC付加 */
	Prbus_AddBcc( &pcBuff[nSize], nCmd );
	nSize += nCmd;	/* コマンド */
	nSize += 1;		/* BCC		*/

	return( nSize );
}

// ==========================================================================
// C-4)
// 機能		: RemorteUARTへの強制解除（ﾚｽﾎﾟﾝｽﾃﾞｰﾀ無し）
//
// ==========================================================================
short Fs_RUT_Disconnect( char *pcBuff ){
	short	nSize;

	/* Fins3225コマンドヘッダー作成 */
	Fs_3225Hed( pcBuff, 17 );
	nSize = sz3225Head;

	return( nSize );
}
