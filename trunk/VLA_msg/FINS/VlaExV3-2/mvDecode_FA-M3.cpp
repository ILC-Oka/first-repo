/****************************************************************************/
/*			(C) Copyright OMRON COPORATION 2008								*/
/*					All Rights Reserved 									*/
/*--------------------------------------------------------------------------*/
/*					ＮＳシリーズ											*/
/****************************************************************************/
/* ファイル 名: mvDecode_FA_M3.cpp											*/
/* 処 理 概 要: 横河FA-M3機器用アドレス文字列のデコード						*/
/****************************************************************************/

/****************************************/
/*	インクルードファイル				*/
/****************************************/
#ifdef _OS9000
#include "nsbs.h"
#define BOOL C_BOOL
#define BOOLEAN C_BOOLEAN
#include "FinsGW.h"
#include "FgwGenlib.h"
#undef BOOLEAN
#undef BOOL
#undef MAX_PATH

#define _OPT_PROTOS
#include <modes.h>
#include <process.h>

#include "os2.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <io.h>

#include "apt_commRun.h"
#endif
#include "runv3commoninclude.h"
#include "stdafx.h"
//#include "windows.h"
//#include <limits.h>
#include "tchar.h"
#include "pnlcomm.h"
#include "ipssrun.h"
#include "PNLLD.h"
#include "PNLLD_.h"
#include "host.h"
#include "C200com.h"

#include "multivendor.h"

/****************************************/
/*	デファイン定義						*/
/****************************************/

/****************************************/
/*	関数プロトタイプ宣言				*/
/****************************************/

/****************************************/
/*	外	部	宣	言						*/
/****************************************/


/****************************************/
/*	Private関数							*/
/****************************************/
///////////////////////////////////////////////////////////////////////////////
/**
* PNLLDCalcFA_M3DispString\
* 表示用アドレスの計算処理 - 横河FA-M3専用関数\
*
* @param POMRON_DEVICE	pOmDev \
*         I: デバイス構造体 \
* @param HOST			*pHost \
*		   I:ホスト情報\
* @param long&			*pHost \
*		   I:ホスト情報\
* @param long&			*pHost \
*		   I:ホスト情報\
*
* @return int TRUE:OK/FALSE:NG \
* @see PNLLDStringFromLDStruct_FA_M3() \
*
* @note 	2008.04.17 [NSV700] 横河FA-M3対応 新規作成 \
*/

static int PNLLDCalcFA_M3DispString( POMRON_DEVICE pOmDev, HOST* pHost, long& lAddress, long& nBitPos )
{
	FILE * fp;

	switch( pOmDev->nDev ){
		case 40:	/*I*/
		case 41:	/*E*/
		case 42:	/*M*/
		case 43:	/*TU*/
		case 44:	/*CU*/
			lAddress = (0x000FFFFF & pOmDev->lAddress) * 16 + pOmDev->nBitPos + 1;
			break;
		case 45:	/*TP*/
		case 46:	/*TI*/
		case 47:	/*TS*/
		case 48:	/*CP*/
		case 49:	/*CI*/
		case 50:	/*CS*/
			lAddress = (0x000FFFFF & pOmDev->lAddress) + 1;
			break;
		case 51:	/*D*/
		case 52:	/*B*/
		case 53:	/*R*/
		case 54:	/*Z*/
			lAddress = (0x000FFFFF & pOmDev->lAddress) + 1;
			nBitPos = pOmDev->nBitPos;
			break;
		case 58:	/*W*/
			lAddress = ((0x01E00000 & pOmDev->lAddress) >> 21) * 10000;/*リンク番号*/
			lAddress = lAddress + (0x000FFFFF & pOmDev->lAddress) + 1;
			nBitPos = pOmDev->nBitPos;
			break;
		case 59:	/*L*/
			lAddress = ((0x01E00000 & pOmDev->lAddress) >> 21) * 10000;/*リンク番号*/
			lAddress = lAddress + (0x000FFFFF & pOmDev->lAddress) * 16 + pOmDev->nBitPos + 1;
			break;
		case 60:	/*X*/
		case 61:	/*Y*/
			lAddress = ((0x01E00000 & pOmDev->lAddress) >> 21) * 10000;							/*モジュールユニット番号*/
			lAddress = lAddress + ((0x0000003C & pOmDev->lAddress) >> 2) * 100;					/*モジュールスロット番号*/
			lAddress = lAddress + (0x00000003 & pOmDev->lAddress) * 16 + pOmDev->nBitPos + 1;	/*端子番号*/
			break;
	}

	return 0;
}

/****************************************/
/*	public関数							*/
/****************************************/
///////////////////////////////////////////////////////////////////////////////
/**
* PNLLDStringFromLDStruct_FA_M3\
* アドレス構造体→アドレス文字列変換 - 横河FA-M3専用関数\
* 内部がオムロンデバイスであり、アドレスが特殊でない（アドレスオフセットとビット位置のみ）
* の場合の変換処理。それ以外の場合、この関数をテンプレートとしてアドレスの表示フォーマット等に変更が必要。
*
* @param void *pHandle \
*         I: 部品ハンドルのポインタ \
* @param HOST			*pHost \
*		   I:ホスト情報\
* @param PLOCAL_DEVICE	pLocDev \
*         I: デバイス構造体 \
* @param _TCHAR		*pszString \
*         O: 変換デバイス文字列 \
* @param WORD nType \
*         I: 変換形式	PNLLD_TYPE_COMM		:0	通信I/F形式/ \
*						PNLLD_USER_IMAGE	:1	ユーザ入力イメージ形式/ \
* 						PNLLD_DEVICE_KIND	:2	デバイス種別のみ \
*
* @return int TRUE:OK/FALSE:NG \
* @see PNLLDStringFromLDStruct() \
*
* @note 	2008.04.17 [NSV700] 横河FA-M3対応 新規作成 \
*/
int PNLLDStringFromLDStruct_FA_M3(
	 void 			*pHandle,	// (i)部品ハンドル
	 HOST			*pHost,		// (i)ホスト情報ハンドル
	 POMRON_DEVICE	pOmDev,		// (i)デバイス文字列
	 _TCHAR			*pszString,	// (o)変換文字列
	 WORD			nType)		// (i)変換フラグ
{
	WCHAR wStringWork[STRING_MAX_CHAR+1]	= {0};	// アドレス文字列作成用バッファ
	CHAR  cStringWork[STRING_MAX_CHAR+1]	= {0};	// アドレス文字列作成用バッファ
	PAREA_LIST_FILE_DATA pAreaList = NULL;			// エリアリスト構造体へのポインタ

	// 対象のアドレスのエリアリスト位置を取得する
	pAreaList = IPSSGetAreaListPosition( pHandle, pOmDev );
	if( !pAreaList ){
		return FALSE;
	}

	// ビットデバイスでは表示アドレスが異なる
//	ULONG addr = pOmDev->lAddress;
	ULONG addr = ((pOmDev->lAddress & 0x01E00000) >> 21) * 10000 + (pOmDev->lAddress & 0x000FFFFF);	// 不具合修正 2008.6.4
	UINT figure = 0;
	UINT uiMax = pAreaList->wMax;
	int nDeviceType = 0;

	// 各種デバイス情報をセット、
	if( PNLLDPrepareDevice( pAreaList, nType, pszString, nDeviceType ) == 1 ){
		return TRUE;
	}

	char szAddrFormat[STRING_MAX_CHAR + 1] = {0};		// アドレス表示用フォーマット

	// アドレスに応じた表示用フォーマット文字列の指定
	if( nType == PNLLD_USER_IMAGE ){
		if( pOmDev->bBit ){
			WideCharToMultiByte( CP_ACP, 0, pAreaList->szBitFormat, -1, szAddrFormat, sizeof( szAddrFormat ), NULL, NULL );
		}else{
			WideCharToMultiByte( CP_ACP, 0, pAreaList->szWordFormat, -1, szAddrFormat, sizeof( szAddrFormat ), NULL, NULL );
		}
	}

	// 基数およびデバイスに応じたアドレス文字列作成処理
	while (0 < uiMax) {
		uiMax /= 10, figure++;
	}

	// アドレス表示用：フォーマットに応じてそれぞれのパラメータをセットする。
	if( nType == PNLLD_USER_IMAGE ){
		// マルチバイトのフォーマットにあわせるため、一度全てマルチバイトにする。
		char szAreaType[STRING_MAX_CHAR + 1] = {0};			// デバイス名
		char szHostName[STRING_MAX_CHAR + 1] = {0};			// ホスト名
		char szAddrString[STRING_MAX_CHAR + 1] = {0};		// アドレス表示用
		WideCharToMultiByte( CP_ACP, 0, pAreaList->szAreaType, -1, szAreaType, sizeof( szAreaType ), NULL, NULL );
		WideCharToMultiByte( CP_ACP, 0, pHost->szHostName, -1, szHostName, sizeof( szAreaType ), NULL, NULL );

		// 表示用アドレスの計算
		long lAddress = 0;
		long nBitPos = 0;
		PNLLDCalcFA_M3DispString( pOmDev, pHost, lAddress, nBitPos );

		if( pOmDev->bBit ){
			sprintf( szAddrString, szAddrFormat, szHostName, szAreaType, lAddress, nBitPos );
		}else{
			sprintf( szAddrString, szAddrFormat, szHostName, szAreaType, lAddress );
		}

		MultiByteToWideChar( 0, 1, ( LPSTR )szAddrString, -1, pszString, strlen( szAddrString ) + 1 );

		// モニタ登録用：全て10進で送信する
	}else if( nType == PNLLD_TYPE_COMM ){
		sprintf( cStringWork,"%d:",pHost->wHostID );
		MultiByteToWideChar( 0, 1, ( LPSTR )cStringWork, -1, wStringWork, sizeof( wStringWork )/sizeof( WCHAR ) );
		// [ホストID]:[デバイス種別]
		wcscat( pszString, wStringWork );

		// [ホストID]:[デバイス種別]
		wcscat( pszString, pAreaList->szDataPoint );

		// [ホストID]:[デバイス種別][アドレスのオフセット]
		sprintf(cStringWork,"%0*d",figure, addr);

		MultiByteToWideChar( 0, 1, ( LPSTR )cStringWork, -1, wStringWork, sizeof( wStringWork )/sizeof( WCHAR ) );
		wcscat(pszString, wStringWork);

		// ビットデバイスをワードデバイスとして使用 （最後にWをつける）
//		if( !pOmDev->nBitPos ){
		if( !pOmDev->bBit ){
			if( pOmDev->nDev == 40 || pOmDev->nDev == 41 || pOmDev->nDev == 42 || pOmDev->nDev == 59 || pOmDev->nDev == 60 || pOmDev->nDev == 61 ){
				strcpy(cStringWork,"W");

				MultiByteToWideChar( 0, 1, ( LPSTR )cStringWork, -1, wStringWork, sizeof( wStringWork )/sizeof( WCHAR ) );
				wcscat(pszString, wStringWork);
			}
		}

	}else{
//		return FALSE;
		wcscpy(pszString, pAreaList->szDataPoint);
		return TRUE;
	}


// ビット位置、インデックスがあった場合に文字列を作成
	if( PNLLDSetAdditionString( pAreaList, pOmDev, nType, pOmDev->nBitPos, pszString ) ){
		return FALSE;
	}

//Debug
#if 0
FILE* fp = fopen("/h0/run.log", "a");
WideCharToMultiByte(CP_ACP, 0, pszString, -1, cStringWork, sizeof(cStringWork), NULL, NULL);
fprintf(fp, "[PNLLDStringFromLDStruct_FA_M3]str=%s\n", cStringWork);
fclose(fp);
#endif
//

	// インデックスの指定の場合、記号追加(RUNは事前にアドレスにOFFSET足すため処理通らない)
//	if( pOmDev->bBit ){
//		sprintf(cStringWork,".%02d", pOmDev->nBitPos);

//		MultiByteToWideChar( 0, 1, ( LPSTR )cStringWork, -1, wStringWork, sizeof( wStringWork )/sizeof( WCHAR ) );
//		wcscat(pszString, wStringWork);
//	}
	// インデックスの指定の場合、記号追加(RUNは事前にアドレスにOFFSET足すため処理通らない)
//	if( pOmDev->bIndex ){
//		sprintf(cStringWork,"i%1d", pOmDev->nIndexNo);

//		MultiByteToWideChar( 0, 1, ( LPSTR )cStringWork, -1, wStringWork, sizeof( wStringWork )/sizeof( WCHAR ) );
//		wcscat(pszString, wStringWork);
//	}

	return TRUE;
}

