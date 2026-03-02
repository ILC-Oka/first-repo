/**
* @file SbxString.cpp
* デバイスモニタのスイッチボックス機能の文字列関連関数群 \n
* アドレス文字列からデバイスタイプ、アドレス番号、ビット番号を取得する \n
*
*/

// ============================================================================

#include "nsbs.h"
#if 0
#include <windows.h>
#include <winuser.h>
#include <tchar.h>
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
// Host情報関連
#include "host.h"

#include "Apt_CommRun.h"
#include "StructUserFunc.h"
#include "ProtUserFuncRun.h"
#include "StructDevMon.h"
#include "ComuConf.h"
#include "resource.h"
#endif	/*#if 0*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define _OPT_PROTOS
// #include <modes.h>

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

#define MAXLEN_ADDR		16

// ==========================================================================
//	関数宣言
// ==========================================================================

// ==========================================================================
//	変数宣言
// ==========================================================================
extern char	cDmonDevNam[37][8];

// **************************************************************************
/**
* GetCsvStrの説明 \n
* CSVの文字列情報から指定した番号の文字列を「,」を除いて返す \n
* 
* @param	short			nDataNo			I:取得するCSV文字列番号 \n
* @param	char			*pCsvBuff		I:CSV文字列 \n
* @param	char			*pRetBuff		O:取り出した文字列 \n
*
* @return	BOOL\n
*			 FALSE:	指定番号のデータ無し\n
*			 TRUE:	指定番号のデータ取得\n
*
* @see SBX_StrToAddr
*/
// **************************************************************************
BOOL GetCsvStr( 
	short		nDataNo,
	char		*pCsvBuff,
	char		*pRetBuff
){
	short	i,j;
	short	nSerchNo;
	short	nStrFlg;

	if( (nDataNo < 1) ||
		(pCsvBuff == NULL) ||
		(pRetBuff == NULL) ){
		return( FALSE );
	}

	/* 読込み中データ番号、["]フラグを初期化 */
	nSerchNo = 1;
	nStrFlg  = 0;

	/* CSV文字列から欲しい文字列を取り出す */
	for( i=j=0 ; pCsvBuff[i] != 0x00 ; i++ ){
		/* [,]だったらデータの区切り */
		if( pCsvBuff[i] == ',' ){
			/* ["]内の時は区切りとしない */
			if( nStrFlg == 0 ){
				if( nSerchNo == nDataNo ){
					break;
				} else {
					nSerchNo += 1;
					continue;
				}
			}
		} else if ( pCsvBuff[i] == '"' ){
			/* ["]フラグ変更 */
			if( nStrFlg == 0 ){ nStrFlg = 1; }
			else              { nStrFlg = 0; }
		}
		
		/* 取り出しすべきデータならコピーする */
		if( nSerchNo == nDataNo ){
			pRetBuff[j] = pCsvBuff[i];
			j++;
		}
	}

	/* 取り出せていたら最後にNULLを付けて終了 */
	if( nSerchNo == nDataNo ){
		pRetBuff[j] = 0x00;
		return( TRUE );
	} else {
		pRetBuff[0] = 0x00;
		return( FALSE );
	}
}

// **************************************************************************
/**
* AddrStrToNumの説明 \n
* アドレス文字列を数値に変更して返す \n
* 対象はアドレス番号とビット番号とし、デバイス種別は見ないので \n
* 文字+数字の組み合わせであれば基本的に数字部を数値に変換してアドレス番号とする
* 
* @param	char			*pBuff		I:CSV文字列 \n
* @param	WORD			*pwAddr		O:アドレス番号 \n
* @param	short			*pnBit		O:ビット番号 \n
*
* @return	BOOL\n
*			 FALSE:	アドレス異常\n
*			 TRUE:	アドレス正常取得\n
*
* @see SBX_StrToAddr
*/
// **************************************************************************
BOOL AddrStrToNum( 
	char		*pBuff,
	WORD		*pwAddr,
	short		*pnBit
){
	short	i;
	short	j;
	char	*pCheck;
	char	*pTemp;
	char	cAddr[MAXLEN_ADDR];

	/* パラメータチェック */
	if( (pBuff==NULL) || (pwAddr == NULL) || (pnBit == NULL) ){
		return( FALSE );
	}
	TRACE1(("<< AddrStrToNum [%s] >>\n", pBuff));

	/* EM用に[_]があるか確認し、EMバンク指定の数字を避ける */
	pCheck = strchr( pBuff, '_' );
	if ( pCheck != NULL ){
		pTemp = pCheck;
	} else {
		pTemp = pBuff;
	}

	/* 数字がある位置まで移動 */
	for( i=0 ; pTemp[i]!=NULL ; i++ ){
		if ( (pTemp[i] >= '0') && (pTemp[i] <= '9') ){
			break;
		}
	}

	/* 数字が無い場合は異常 */
	if( pTemp[i] == NULL ){
		return( FALSE );
	}

	/* [.]か[NULL]までをアドレス番号とする */
	/* [.]があったらビット番号を取得する   */
	*pnBit  = 0;
	*pwAddr = 0;
	for( j=0 ; pTemp[i]!=NULL ; i++,j++ ){
		/* ビット番号を取得する */
		if ( pTemp[i] == '.' ){
			*pnBit = atoi( &pTemp[i+1] );
			break;
		}
		if ( j<MAXLEN_ADDR ){
			cAddr[j] = pTemp[i];
		}
	}

	/* アドレス番号を取得する */
	if ( j<MAXLEN_ADDR ){
		cAddr[j] = 0x00;
		*pwAddr = (WORD)atoi( cAddr );
		TRACE1(("<< TRUE  Addr=%d, Bit=%d >>\n", *pwAddr, *pnBit));
		return( TRUE );
	} else {
		TRACE1(("<< FALSE Addr=%d, Bit=%d >>\n", *pwAddr, *pnBit));
		return( FALSE );
	}
}


// **************************************************************************
/**
* SBX_StrToAddrの説明 \n
* 読み出したアドレス文字列からデバイスタイプ、アドレス番号、ビット番号を \n
* 取得して返す
* 
* @param	char			*pReadBuff		I:読み込んだ文字列 \n
* @param	WORD			*pwDevType		O:デバイスタイプ \n
*											(タイプは構造設計書参照のこと)
* @param	WORD			*pwAddr			O:アドレス番号 \n
* @param	short			*pnBitNo		O:ビット番号 \n
*
* @return	BOOL\n
*			 FALSE:	不明なアドレス\n
*			 TRUE :アドレス取得成功\n
*
* @see		SBX_SetCH_Addr, SBX_SetCH_BitInfo
* @see		SBX_SetWatch_Bit, SBX_SetWatch_CH
*/
// **************************************************************************
BOOL	SBX_StrToAddr(
	char	*pReadBuff,
	WORD	*pwDevType,
	WORD	*pwAddr,
	short	*pnBitNo
){
	BOOL	bRet;
	char	cAddr[MAXLEN_ADDR];
	char	cEMtype;

	/* パラメータチェック */
	if ( (pReadBuff==NULL) ||
		 (pwDevType==NULL) ||
		 (pwAddr   ==NULL) ||
		 (pnBitNo  ==NULL) ){
		return( FALSE );
	}

	TRACE1(("< SBX_StrToAddr Buf=[%s] >\n", pReadBuff));
	/* CSVの２つ目のデータをアドレス文字列として取り出す */
	bRet = GetCsvStr( 2, pReadBuff, cAddr );
	if ( bRet == FALSE ){
		return( FALSE );
	}

	/* デバイス文字列からデバイス種別を決定する */
	switch( cAddr[0] ){
	case 'D':		// DM
		if( cAddr[1] == 'R' ){
			/* DRは不明なデバイスとする */
			*pwDevType = LDEV_NON;
		} else {
			/* DR以外はDMとして扱う */
			*pwDevType = LDEV_DM;
		}
		break;
	case 'A':		// AR
		*pwDevType = LDEV_AR;
		break;
	case 'T':		// TIM
		*pwDevType = LDEV_TIM;
		break;
	case 'C':		// CNT
		*pwDevType = LDEV_CNT;
		break;
	case 'H':		// HR
		*pwDevType = LDEV_HR;
		break;
	case 'W':		// WR
		*pwDevType = LDEV_WR;
		break;
	case 'L':		// LR
		*pwDevType = LDEV_LR;
		break;
	case 'E':		// EM
		/// [NSV800] CB/16 スイッチボックスでE10以上が識別できない
		if( (cAddr[2] == '_') ){
			// バンク指定有り:バンク数１桁
			cEMtype = cAddr[1];
			if ( (cEMtype>='0') && (cEMtype<='9') ){
				*pwDevType = LDEV_EM0+cEMtype-'0';
			} else if ( (cEMtype>='A') && (cEMtype<='F') ){
				*pwDevType = LDEV_EMA+cEMtype-'A';
			} else {
				*pwDevType = LDEV_NON;
			}
		}else if( cAddr[3] == '_' ){
			// バンク指定有り:バンク数２桁
			char	bankH;
			char	bankL;
			//上位桁
			bankH = cAddr[1];
			if ( ('0'<=bankH) && (bankH<='9') ){
				bankH &= 0xF;
			} else if ( ('A'<=bankH) && (bankH<='F') ){
				bankH &= 0xF;
				bankH += 9;
			} else {
				bankH = -1;
			}
			//下位桁
			bankL = cAddr[2];
			if ( ('0'<=bankL) && (bankL<='9') ){
				bankL &= 0xF;
			} else if ( ('A'<=bankL) && (bankL<='F') ){
				bankL &= 0xF;
				bankL += 9;
			} else {
				bankL = -1;
			}
			//２桁を集約
			bankH <<= 4;
			bankH |= bankL;
			if ( (0 <= bankH) && (bankH <= 0x18) ){
				*pwDevType = LDEV_EM0 + bankH;
			}else{
				*pwDevType = LDEV_NON;
			}
		} else {
			/* カレントバンク */
			*pwDevType = LDEV_EM;
		}
		break;
	default:
		// CIO
		if ( (cAddr[0] >= '0') && (cAddr[0] <= '9') ){
			*pwDevType = LDEV_CH;
		} else {	// 不明なデバイス
			*pwDevType = LDEV_NON;
		}
		break;
	}

	bRet = AddrStrToNum( cAddr, pwAddr, pnBitNo );
	TRACE1(("< SBX_StrToAddr Dev=%d, Addr=%d, Bit=%d >\n",
			*pwDevType, *pwAddr, *pnBitNo));
	return( bRet );
}


// **************************************************************************
/**
* SBX_AddrToStrの説明 \n
* デバイスタイプ、アドレス番号、ビット番号から表示用の文字列を作成する。
* ビット番号がマイナスの場合はビット番号を表示しない
* 
* @param	char			*pAddrStr	O:作成したアドレス文字列 \n
* @param	WORD			wDev		I:デバイスタイプ \n
*										(タイプは構造設計書参照のこと)
* @param	WORD			wAddr		I:アドレス番号 \n
* @param	short			nBitNo		I:ビット番号 \n
*
* @return	None\n
*
*/
// **************************************************************************
void SBX_AddrToStr(
	char	*pAddrStr,
	WORD	wDev,
	WORD	wAddr,
	short	nBit
){
	ASSERT(wDev >= 0);

	/* パラメータチェック */
	if(pAddrStr==NULL ){
		return;
	}

	/* デバイス範囲チェック */
	if( (wDev == 0) || (wDev > LDEV_CU) ){
		pAddrStr[0] = 0x00;
		return;
	}

	/* ビット付き表示 */
	if( nBit != -1 ){
		char* fmt = "%4s%05d.%02d ";
		sprintf( pAddrStr, fmt, cDmonDevNam[wDev], wAddr, nBit );
	}
	/* ビット無し表示 */
	else {
		char* fmt = "%4s%05d    ";
		sprintf( pAddrStr, fmt, cDmonDevNam[wDev], wAddr );
	}

	/// [NSV800] CB/16 スイッチボックスでE10以上が識別できない
	if( (LDEV_EM0 <= wDev) && (wDev <= LDEV_EMF) ){
		/* EM_xをEMx_に変更する (例：EM_0 => EM0_) */
		pAddrStr[2] = pAddrStr[3];
		pAddrStr[3] = '_';
	}else if( (LDEV_EM10 <= wDev) && (wDev <= LDEV_EM18) ){
		/* EMxyをExy_に変更する (例：EM14 => E14_) */
		pAddrStr[1] = pAddrStr[2];
		pAddrStr[2] = pAddrStr[3];
		pAddrStr[3] = '_';
	}
	TRACE1(("< SBX_AddrToStr (%s) >\n", pAddrStr));
}
