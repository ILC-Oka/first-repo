// ============================================================================
// @(h) Projmacro.cpp		NSV6.1	( 2004.07.14 S.Nakata )

// ============================================================================
// @(s) プロジェクトトリガマクロの関連の関数群
//  

// ============================================================================
/**
 * @file Projmacro.cpp
 * プロジェクトトリガマクロの関連の関数群\n
 *
*/

// ============================================================================

#include "IPSSCommonInclude.h"
/*
#include <windows.h>
#include <tchar.h>

#include "nsbs.h"

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <io.h>
*/
#include <run.h>
#include <ipssrun.h>
#include "RCDLLH.h"

#include "Omron_OEM.h"

#include "TagUtl.h"

#include "EndChg.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

#define _PRJ_CMB_SEL_INT			0			// 符号付きﾜｰﾄﾞ
#define _PRJ_CMB_SEL_UINT			1			// 符号なしﾜｰﾄﾞ
#define _PRJ_CMB_SEL_DINT			2			// 符号付き2ﾜｰﾄﾞ
#define _PRJ_CMB_SEL_UDINT			3			// 符号なし2ﾜｰﾄﾞ
#define _PRJ_CMB_SEL_BCD1			4			// BCD
#define _PRJ_CMB_SEL_BCD2			5			// BCD2ﾜｰﾄﾞ
#define _PRJ_CMB_SEL_BCD1S1			6			// 符号付きBCD(F)
#define _PRJ_CMB_SEL_BCD2S1			7			// 符号付きBCD2ﾜｰﾄﾞ(F)
#define _PRJ_CMB_SEL_BCD1S2			8			// 符号付きBCD(1)
#define _PRJ_CMB_SEL_BCD2S2			9			// 符号付きBCD2ﾜｰﾄﾞ(1)
#define _PRJ_CMB_SEL_reserve10		10			// (予約)
#define _PRJ_CMB_SEL_SINT			11			// 符号付き1バイトワード
#define _PRJ_CMB_SEL_USINT			12			// 符号なし1バイトワード
#define _PRJ_CMB_SEL_LINT			13			// 符号付き8バイトワード
#define _PRJ_CMB_SEL_ULINT			14			// 符号なし8バイトワード


//////////////////////////////////////////////////////////////////////////////
//
// 分類		:	ProjMacro_ChgDataType
//
// 機能		:	値変化時マクロのデータ型の値からデータ型比較用の値に変換する
//
// 返り値	:	変換後のデータ型の値 -1:変換対象が存在しない
//
//
int ProjMacro_ChgDataType( int nDataFormate )
{
	switch( nDataFormate ){
		case _PRJ_CMB_SEL_INT:		return IPSS_NUM_SEL_INT;	// short	#0
		case _PRJ_CMB_SEL_UINT: 	return IPSS_NUM_SEL_UINT;	// word		#1
		case _PRJ_CMB_SEL_DINT: 	return IPSS_NUM_SEL_DINT;	// long		#2
		case _PRJ_CMB_SEL_UDINT:	return IPSS_NUM_SEL_UDINT;	// ulong	#3
																// -----	#4
		case _PRJ_CMB_SEL_BCD1:		return IPSS_NUM_SEL_BCD2;	// BCD2		#5
		case _PRJ_CMB_SEL_BCD2:		return IPSS_NUM_SEL_BCD2L;	// BCD2L	#6
		case _PRJ_CMB_SEL_BCD1S1:	return IPSS_NUM_SEL_BCD1S;	// BCD1		#7
		case _PRJ_CMB_SEL_BCD2S1:	return IPSS_NUM_SEL_BCD1SL;	// BCD1L	#8
		case _PRJ_CMB_SEL_BCD1S2:	return IPSS_NUM_SEL_BCD2S;	// BCD2S	#9
		case _PRJ_CMB_SEL_BCD2S2:	return IPSS_NUM_SEL_BCD2SL;	// BCD2SL	#10
		case _PRJ_CMB_SEL_SINT:		return IPSS_NUM_SEL_SINT;	// SINT		#11
		case _PRJ_CMB_SEL_USINT:	return IPSS_NUM_SEL_USINT;	// USINT	#12
		default:					return -1;
	}
}

//////////////////////////////////////////////////////////////////////////////
/**
 * PNLInitProjectMacroの説明\n
 * 本関数は、プロジェクトトリガマクロ情報を読み出す関数である。
 * @param	FILE		*file			I:IPPファイルポインタ
 * @param	PROJECT_FILE *pProjHead		O:ﾌﾟﾛｼﾞｪｸﾄﾍｯﾀﾞ情報
 * @return int : 0=正常終了 -21=ファイル読込でエラー (Macro data)
 * @see LoadPanelProjectDataRun() 
 * @todo 1. [NSV611]2004.10.26:ﾄﾘｶﾞ/値変化5→10個に変更
 * @todo 2. [NSV662]2007.02.26:[APT06-078]:時間軸ｶｰｿﾙの値を通知するｱﾄﾞﾚｽTYPEを強制的にTYPE_LOCALにする。
 */
int PNLInitProjectMacro(
	FILE		*file,
	PROJECT_FILE *pProjHead)
{
	int lRetThis=0;
	int i,j,k;
	ULONG ulByteSize;
	char *pMem;
	PPROJECT_TRIGER_INFO	pProjTrigerInfo,pProjTrigerInfo2;
	unsigned short nOn;
	WORD	wNSDVer;
	int nDataType =0;
/*
	unsigned short	nTriggerMacro	// [NSV6.1]トリガマクロ設定有無
	unsigned short	nValueChange;	// [NSV6.1]値変化時マクロ1-5の有無
	unsigned short	nValueSame;		// [NSV6.1]値 = 設定致マクロ1-5の有無
	unsigned short	nValueUp;		// [NSV6.1]値 > 設定致マクロ1-5の有無
	unsigned short	nValueDown;		// [NSV6.1]値 < 設定致マクロ1-5の有無
*/

	/// todo 1. [NSV611] 設定10個対応
	/// No  ：1 2 3 4 5 6 7 8 9 10- - - - - -
	/// Bit ：0 1 2 3 4 5 6 7 8 9 A B C D E F
	if( !pProjHead ){ return -21; }
	pProjTrigerInfo = ( PPROJECT_TRIGER_INFO)pProjHead->pProjTriggerInfo;
	pProjTrigerInfo2 = pProjTrigerInfo+1;
#ifndef CPU_BIGEND
	memcpy( pProjTrigerInfo, &pProjHead->cOemPara[3068], sizeof( PROJECT_TRIGER_INFO ) );
	/// todo 1. [NSV611]5個以上は、pProjTrigerInfo2側参照
	memcpy( pProjTrigerInfo2, &pProjHead->ProjTrigerInfo2, sizeof( PROJECT_TRIGER_INFO ) );
#endif
	memcpy( &wNSDVer, &pProjHead->cOemPara[2806], sizeof(WORD) );

	IPSSChgEndian16( (short *)&wNSDVer );

	if( wNSDVer < 0x610 ) {
		return(0);
	}

/*
	unsigned short	nTriggerMacro	// [NSV6.1]トリガマクロ設定有無
	unsigned short	nValueChange;	// [NSV6.1]値変化時マクロ1-5の有無
	unsigned short	nValueSame;		// [NSV6.1]値 = 設定致マクロ1-5の有無
	unsigned short	nValueUp;		// [NSV6.1]値 > 設定致マクロ1-5の有無
	unsigned short	nValueDown;		// [NSV6.1]値 < 設定致マクロ1-5の有無
	PANEL_MACRO	dataTrigger[5][2];		// トリガマクロマクロ[][0]:Text、[][1]:Object
	PANEL_MACRO	dataValueChange[5][2];	// 値変化時1-5,値=設定値マクロ1-5,値>設定値マクロ1-5,値<設定値マクロ1-5
	PANEL_MACRO	dataValueSame[5][2];	// 値=設定値マクロ1-5,値=設定値マクロ1-5,値>設定値マクロ1-5,値<設定値マクロ1-5
	PANEL_MACRO	dataValueUp[5][2];		// 値>設定値マクロ1-5,値=設定値マクロ1-5,値>設定値マクロ1-5,値<設定値マクロ1-5
	PANEL_MACRO	dataValueDown[5][2];	// 値<設定値マクロ1-5,値=設定値マクロ1-5,値>設定値マクロ1-5,値<設定値マクロ1-5
*/
	for(i=0;i<5;i++){
		for(j=0;j<2;j++){
			pProjTrigerInfo->dataTrigger[i][j].pBuf = NULL;
			pProjTrigerInfo->dataValueChange[i][j].pBuf = NULL;
			pProjTrigerInfo->dataValueSame[i][j].pBuf = NULL;
			pProjTrigerInfo->dataValueUp[i][j].pBuf = NULL;
			pProjTrigerInfo->dataValueDown[i][j].pBuf = NULL;
		}
	}
	/// todo 1. [NSV611]5個以上は、pProjTrigerInfo2側参照
	for(i=0;i<5;i++){
		for(j=0;j<2;j++){
			pProjTrigerInfo2->dataTrigger[i][j].pBuf = NULL;
			pProjTrigerInfo2->dataValueChange[i][j].pBuf = NULL;
			pProjTrigerInfo2->dataValueSame[i][j].pBuf = NULL;
			pProjTrigerInfo2->dataValueUp[i][j].pBuf = NULL;
			pProjTrigerInfo2->dataValueDown[i][j].pBuf = NULL;
		}
	}

	/// todo 2.CX-Dがﾄﾘｶﾞｱﾄﾞﾚｽ全てTYPE_LOCALになっているため、
	/// 格納形式みてTYPE_LOCAL/TYPE_LOCALLに強制的に変える。
	for(i=0;i<MAX_TRIGGER_NUM;i++) {
		if( pProjHead->dMacro.nValueMacro & (1 << i) ) {
			if( i<5 ) {
				/* マクロ1-5共通部 */
				nDataType=pProjTrigerInfo->nDataType[i];
				switch(nDataType){
				case _PRJ_CMB_SEL_INT:		// 符号付きﾜｰﾄﾞ
				case _PRJ_CMB_SEL_UINT:		// 符号なしﾜｰﾄﾞ
				case _PRJ_CMB_SEL_BCD1:		// BCD2
				case _PRJ_CMB_SEL_BCD1S1:	// BCD1(符号F付)
				case _PRJ_CMB_SEL_BCD1S2:	// BCD2(符号1ﾋﾞｯﾄ)
				case _PRJ_CMB_SEL_SINT:		// 符号付き1バイト
				case _PRJ_CMB_SEL_USINT:	// 符号なし1バイトﾞ
					if( pProjTrigerInfo->addrValueChage[i].nType == TYPE_LOCAL 
					 || pProjTrigerInfo->addrValueChage[i].nType == TYPE_LOCALLL ){
						pProjTrigerInfo->addrValueChage[i].nType =  TYPE_LOCAL;
					}
					break;
				case _PRJ_CMB_SEL_DINT:		// 符号付き2ﾜｰﾄﾞ
				case _PRJ_CMB_SEL_UDINT:	// 符号なし2ﾜｰﾄﾞ
				case _PRJ_CMB_SEL_BCD2:		// BCD22ﾜｰﾄﾞ
				case _PRJ_CMB_SEL_BCD2S1:	// BCD1(符号F付)2ﾜｰﾄﾞ
				case _PRJ_CMB_SEL_BCD2S2:	// BCD2(符号1ﾋﾞｯﾄ)2ﾜｰﾄﾞ
				default:
					if( pProjTrigerInfo->addrValueChage[i].nType == TYPE_LOCAL 
					 || pProjTrigerInfo->addrValueChage[i].nType == TYPE_LOCALLL ){
						pProjTrigerInfo->addrValueChage[i].nType =  TYPE_LOCALL;
					 }
					break;
				}
			} else {
				/* マクロ6-10拡張部 */
				nDataType=pProjTrigerInfo2->nDataType[i-5];
				switch(nDataType){
				case _PRJ_CMB_SEL_INT:		// 符号付きﾜｰﾄﾞ
				case _PRJ_CMB_SEL_UINT:		// 符号なしﾜｰﾄﾞ
				case _PRJ_CMB_SEL_BCD1:		// BCD2
				case _PRJ_CMB_SEL_BCD1S1:	// BCD1(符号F付)
				case _PRJ_CMB_SEL_BCD1S2:	// BCD2(符号1ﾋﾞｯﾄ)
				case _PRJ_CMB_SEL_SINT:		// 符号付き1バイト
				case _PRJ_CMB_SEL_USINT:	// 符号なし1バイトﾞ
					if( pProjTrigerInfo2->addrValueChage[i-5].nType == TYPE_LOCALL
					 || pProjTrigerInfo2->addrValueChage[i-5].nType == TYPE_LOCALLL ){
						pProjTrigerInfo2->addrValueChage[i-5].nType =  TYPE_LOCAL;
					 }
					break;
				case _PRJ_CMB_SEL_DINT:		// 符号付き2ﾜｰﾄﾞ
				case _PRJ_CMB_SEL_UDINT:	// 符号なし2ﾜｰﾄﾞ
				case _PRJ_CMB_SEL_BCD2:		// BCD22ﾜｰﾄﾞ
				case _PRJ_CMB_SEL_BCD2S1:	// BCD1(符号F付)2ﾜｰﾄﾞ
				case _PRJ_CMB_SEL_BCD2S2:	// BCD2(符号1ﾋﾞｯﾄ)2ﾜｰﾄﾞ
				default:
					if( pProjTrigerInfo2->addrValueChage[i-5].nType == TYPE_LOCAL
					 || pProjTrigerInfo2->addrValueChage[i-5].nType == TYPE_LOCALLL ){
						pProjTrigerInfo2->addrValueChage[i-5].nType =  TYPE_LOCALL;
					 }
					break;
				}
			}
		}
	}

	/// 1-5までの設定取得
	for(k=0;k<5;k++) {
		nOn=0;
		if( k==0 ) 		{ nOn=pProjHead->dMacro.nTriggerMacro;}
		else if( k==1 ) { nOn=pProjHead->dMacro.nValueChange;}
		else if( k==2 ) { nOn=pProjHead->dMacro.nValueSame;}
		else if( k==3 ) { nOn=pProjHead->dMacro.nValueUp;}
		else			{ nOn=pProjHead->dMacro.nValueDown;}
			
		for(i=0;i<5;i++){
			if ( nOn & (1 << i) ) {		// ﾏｸﾛ設定あり？
				for(j=0;j<2;j++){
					if( k==0 ) {
						ulByteSize = pProjTrigerInfo->dataTrigger[i][j].ulByteSize;
					} else if( k==1 ) {
						ulByteSize = pProjTrigerInfo->dataValueChange[i][j].ulByteSize;
					} else if( k==2 ) {
						ulByteSize = pProjTrigerInfo->dataValueSame[i][j].ulByteSize;
					} else if( k==3 ) {
						ulByteSize = pProjTrigerInfo->dataValueUp[i][j].ulByteSize;
					} else {
						ulByteSize = pProjTrigerInfo->dataValueDown[i][j].ulByteSize;
					}
					if(ulByteSize > 0){
						if ( j==0 ) {	// text data部は必要ないので読み飛ばす
							if( fseek(file,ulByteSize,SEEK_CUR) != 0 ) {
								lRetThis = -21;
								goto EXIT;
							}
						} else {
							pMem = (char *)malloc(ulByteSize);
							if(pMem == NULL){
								lRetThis = -11;
								goto EXIT;
							}
							if( fread(pMem,ulByteSize, 1, file) != 1 ) {
								lRetThis = -21;
								goto EXIT;
							}
#ifdef CPU_BIGEND
							if(pMem != NULL) {
			  					chg_MACRO_OBJ( ulByteSize, pMem );
			  				}
#endif
							if( k==0 ) {
								pProjTrigerInfo->dataTrigger[i][j].pBuf = pMem;
							} else if( k==1 ) {
								pProjTrigerInfo->dataValueChange[i][j].pBuf = pMem;
							} else if( k==2 ) {
								pProjTrigerInfo->dataValueSame[i][j].pBuf = pMem;
							} else if( k==3 ) {
								pProjTrigerInfo->dataValueUp[i][j].pBuf = pMem;
							} else {
								pProjTrigerInfo->dataValueDown[i][j].pBuf = pMem;
							}
						}
					}
				}
			}
		}
	}

	/// todo 1. [NSV611]追加5個分展開(6-10までの設定)
	if( (wNSDVer < 0x611) ) { return (0); }		// ﾌﾟﾛｼﾞｪｸﾄVer6.11以下は5個
	for(k=0;k<5;k++) {
		nOn=0;
		if( k==0 ) 		{ nOn=pProjHead->dMacro.nTriggerMacro;}
		else if( k==1 ) { nOn=pProjHead->dMacro.nValueChange;}
		else if( k==2 ) { nOn=pProjHead->dMacro.nValueSame;}
		else if( k==3 ) { nOn=pProjHead->dMacro.nValueUp;}
		else			{ nOn=pProjHead->dMacro.nValueDown;}
		
		nOn = nOn>>5;					// 5-9Bit(6-10)まで調べる
		for(i=0;i<5;i++){
			if ( nOn & (1 << i) ) {		// ﾏｸﾛ設定あり？
				for(j=0;j<2;j++){
					if( k==0 ) {
						ulByteSize = pProjTrigerInfo2->dataTrigger[i][j].ulByteSize;
					} else if( k==1 ) {
						ulByteSize = pProjTrigerInfo2->dataValueChange[i][j].ulByteSize;
					} else if( k==2 ) {
						ulByteSize = pProjTrigerInfo2->dataValueSame[i][j].ulByteSize;
					} else if( k==3 ) {
						ulByteSize = pProjTrigerInfo2->dataValueUp[i][j].ulByteSize;
					} else {
						ulByteSize = pProjTrigerInfo2->dataValueDown[i][j].ulByteSize;
					}
					if(ulByteSize > 0){
						if ( j==0 ) {	// text data部は必要ないので読み飛ばす
							if( fseek(file,ulByteSize,SEEK_CUR) != 0 ) {
								lRetThis = -21;
								goto EXIT;
							}
						} else {
							pMem = (char *)malloc(ulByteSize);
							if(pMem == NULL){
								lRetThis = -11;
								goto EXIT;
							}
							if( fread(pMem,ulByteSize, 1, file) != 1 ) {
								lRetThis = -21;
								goto EXIT;
							}
#ifdef CPU_BIGEND
							if(pMem != NULL) {
			  					chg_MACRO_OBJ( ulByteSize, pMem );
			  				}
#endif
							if( k==0 ) {
								pProjTrigerInfo2->dataTrigger[i][j].pBuf = pMem;
							} else if( k==1 ) {
								pProjTrigerInfo2->dataValueChange[i][j].pBuf = pMem;
							} else if( k==2 ) {
								pProjTrigerInfo2->dataValueSame[i][j].pBuf = pMem;
							} else if( k==3 ) {
								pProjTrigerInfo2->dataValueUp[i][j].pBuf = pMem;
							} else {
								pProjTrigerInfo2->dataValueDown[i][j].pBuf = pMem;
							}
						}
					}
				}
			}
		}
	}

	return(0);
EXIT:
	for(i=0;i<5;i++){
		for(j=0;j<2;j++){
			if( pProjTrigerInfo->dataTrigger[i][j].pBuf ) {
				free(pProjTrigerInfo->dataTrigger[i][j].pBuf);
				pProjTrigerInfo->dataTrigger[i][j].ulByteSize=0;
				pProjTrigerInfo->dataTrigger[i][j].pBuf = NULL;
			}
			if( pProjTrigerInfo->dataValueChange[i][j].pBuf ) {
				free(pProjTrigerInfo->dataValueChange[i][j].pBuf);
				pProjTrigerInfo->dataValueChange[i][j].ulByteSize=0;
				pProjTrigerInfo->dataValueChange[i][j].pBuf = NULL;
			}
			if( pProjTrigerInfo->dataValueSame[i][j].pBuf ) {
				free(pProjTrigerInfo->dataValueSame[i][j].pBuf);
				pProjTrigerInfo->dataValueSame[i][j].ulByteSize=0;
				pProjTrigerInfo->dataValueSame[i][j].pBuf = NULL;
			}
			if( pProjTrigerInfo->dataValueUp[i][j].pBuf ) {
				free(pProjTrigerInfo->dataValueUp[i][j].pBuf);
				pProjTrigerInfo->dataValueUp[i][j].ulByteSize=0;
				pProjTrigerInfo->dataValueUp[i][j].pBuf = NULL;
			}
			if( pProjTrigerInfo->dataValueDown[i][j].pBuf ) {
				free( pProjTrigerInfo->dataValueDown[i][j].pBuf );
				pProjTrigerInfo->dataValueDown[i][j].ulByteSize=0;
				pProjTrigerInfo->dataValueDown[i][j].pBuf = NULL;
			}
		}
	}
	/// todo 1. [NSV611]追加5個分開放
	for(i=0;i<5;i++){
		for(j=0;j<2;j++){
			if( pProjTrigerInfo2->dataTrigger[i][j].pBuf ) {
				free(pProjTrigerInfo2->dataTrigger[i][j].pBuf);
				pProjTrigerInfo2->dataTrigger[i][j].ulByteSize=0;
				pProjTrigerInfo2->dataTrigger[i][j].pBuf = NULL;
			}
			if( pProjTrigerInfo2->dataValueChange[i][j].pBuf ) {
				free(pProjTrigerInfo2->dataValueChange[i][j].pBuf);
				pProjTrigerInfo2->dataValueChange[i][j].ulByteSize=0;
				pProjTrigerInfo2->dataValueChange[i][j].pBuf = NULL;
			}
			if( pProjTrigerInfo2->dataValueSame[i][j].pBuf ) {
				free(pProjTrigerInfo2->dataValueSame[i][j].pBuf);
				pProjTrigerInfo2->dataValueSame[i][j].ulByteSize=0;
				pProjTrigerInfo2->dataValueSame[i][j].pBuf = NULL;
			}
			if( pProjTrigerInfo2->dataValueUp[i][j].pBuf ) {
				free(pProjTrigerInfo2->dataValueUp[i][j].pBuf);
				pProjTrigerInfo2->dataValueUp[i][j].ulByteSize=0;
				pProjTrigerInfo2->dataValueUp[i][j].pBuf = NULL;
			}
			if( pProjTrigerInfo2->dataValueDown[i][j].pBuf ) {
				free( pProjTrigerInfo2->dataValueDown[i][j].pBuf );
				pProjTrigerInfo2->dataValueDown[i][j].ulByteSize=0;
				pProjTrigerInfo2->dataValueDown[i][j].pBuf = NULL;
			}
		}
	}
	return(lRetThis);
}

//////////////////////////////////////////////////////////////////////////////
/**
 * PNLTermProjectMacroの説明\n
 * 本関数は、プロジェクトトリガマクロ領域を開放する関数である。
 * @param PPANEL_RUN_GLOBAL pprgGlobal 	I:ラン共通外部変数
 * @return none
 * @see PNLReleaseProject()
 * @todo 1. [NSV611]2004.10.26:ﾄﾘｶﾞ/値変化5→10個に変更
*/
void PNLTermProjectMacro(
	PROJECT_FILE *pProjHead)
{
	if( !pProjHead ) {
		return;
	}
	int i,j;
	PPROJECT_TRIGER_INFO	pProjTrigerInfo,pProjTrigerInfo2;

	pProjTrigerInfo = ( PPROJECT_TRIGER_INFO )pProjHead->pProjTriggerInfo;
	if( pProjTrigerInfo == NULL ){
		return;
	}

	for(i=0;i<5;i++){
		for(j=0;j<2;j++){
			if( pProjTrigerInfo->dataTrigger[i][j].pBuf ) {
				free(pProjTrigerInfo->dataTrigger[i][j].pBuf);
				pProjTrigerInfo->dataTrigger[i][j].ulByteSize=0;
				pProjTrigerInfo->dataTrigger[i][j].pBuf = NULL;
			}
			if( pProjTrigerInfo->dataValueChange[i][j].pBuf ) {
				free(pProjTrigerInfo->dataValueChange[i][j].pBuf);
				pProjTrigerInfo->dataValueChange[i][j].ulByteSize=0;
				pProjTrigerInfo->dataValueChange[i][j].pBuf = NULL;
			}
			if( pProjTrigerInfo->dataValueSame[i][j].pBuf ) {
				free(pProjTrigerInfo->dataValueSame[i][j].pBuf);
				pProjTrigerInfo->dataValueSame[i][j].ulByteSize=0;
				pProjTrigerInfo->dataValueSame[i][j].pBuf = NULL;
			}
			if( pProjTrigerInfo->dataValueUp[i][j].pBuf ) {
				free(pProjTrigerInfo->dataValueUp[i][j].pBuf);
				pProjTrigerInfo->dataValueUp[i][j].ulByteSize=0;
				pProjTrigerInfo->dataValueUp[i][j].pBuf = NULL;
			}
			if( pProjTrigerInfo->dataValueDown[i][j].pBuf ) {
				free( pProjTrigerInfo->dataValueDown[i][j].pBuf );
				pProjTrigerInfo->dataValueDown[i][j].ulByteSize=0;
				pProjTrigerInfo->dataValueDown[i][j].pBuf = NULL;
			}
		}
	}
	/// todo 1. [NSV611]追加5個分開放
	pProjTrigerInfo2 = pProjTrigerInfo+1;
	for(i=0;i<5;i++){
		for(j=0;j<2;j++){
			if( pProjTrigerInfo2->dataTrigger[i][j].pBuf ) {
				free(pProjTrigerInfo2->dataTrigger[i][j].pBuf);
				pProjTrigerInfo2->dataTrigger[i][j].ulByteSize=0;
				pProjTrigerInfo2->dataTrigger[i][j].pBuf = NULL;
			}
			if( pProjTrigerInfo2->dataValueChange[i][j].pBuf ) {
				free(pProjTrigerInfo2->dataValueChange[i][j].pBuf);
				pProjTrigerInfo2->dataValueChange[i][j].ulByteSize=0;
				pProjTrigerInfo2->dataValueChange[i][j].pBuf = NULL;
			}
			if( pProjTrigerInfo2->dataValueSame[i][j].pBuf ) {
				free(pProjTrigerInfo2->dataValueSame[i][j].pBuf);
				pProjTrigerInfo2->dataValueSame[i][j].ulByteSize=0;
				pProjTrigerInfo2->dataValueSame[i][j].pBuf = NULL;
			}
			if( pProjTrigerInfo2->dataValueUp[i][j].pBuf ) {
				free(pProjTrigerInfo2->dataValueUp[i][j].pBuf);
				pProjTrigerInfo2->dataValueUp[i][j].ulByteSize=0;
				pProjTrigerInfo2->dataValueUp[i][j].pBuf = NULL;
			}
			if( pProjTrigerInfo2->dataValueDown[i][j].pBuf ) {
				free( pProjTrigerInfo2->dataValueDown[i][j].pBuf );
				pProjTrigerInfo2->dataValueDown[i][j].ulByteSize=0;
				pProjTrigerInfo2->dataValueDown[i][j].pBuf = NULL;
			}
		}
	}
	free( pProjHead->pProjTriggerInfo );
	pProjHead->pProjTriggerInfo = NULL;

	return;
}

//////////////////////////////////////////////////////////////////////////////
/**
 * PNLSetProjectMacroの説明\n
 * 本関数は、プロジェクトトリガマクロ用デバイス登録を行う関数である。
 * @param void* pHandle		I:ハンドル
 * @param short nType		I:処理ﾀｲﾌﾟ \n
 *            	nType =	0:ローカルデバイスの登録\n
 *						1:デフォルト値設定
 * @return none
 * @see PNLSetDataAllPageDefault(),PNLSetLocalDeviceAll()
 * @todo 1. [NSV611]2004.10.26:ﾄﾘｶﾞ/値変化5→10個に変更
 * @todo 2. [NSV612]2004.11.09:ﾄﾘｶﾞ/値変化に関して、画面切替中の変化でも動作させるように変更
*/
void PNLSetProjectMacro(
		void* pHandle, short nType )
{
	PPANEL_RUN_GLOBAL pprgGlobal;

	pprgGlobal 	= ((PANEL_USER_DLL*)pHandle)->getprgGlobal();

	if( !pprgGlobal ) {
		return;
	}

	if( PNLGetNsdVersion(pprgGlobal) < 0x610 ){
		return;
	}

	PROJECT_FILE *pProjHead=pprgGlobal->getprojectdata();

	if( !pProjHead ) {
		return;
	}
	if( !pProjHead->dMacro.nTriggerMacro &&
		!pProjHead->dMacro.nValueChange &&
		!pProjHead->dMacro.nValueSame &&
		!pProjHead->dMacro.nValueUp &&
		!pProjHead->dMacro.nValueDown ) {
		return;
	}
	
	int i;
	unsigned short	nTriggerOn,nValueOn;
	unsigned short	nMask;
	NUM_NUM_RUN *pnumrTriger;
	NUM_NUM_RUN *pnumrValueChange;
	PPROJECT_TRIGER_INFO	pProjTrigerInfo,pProjTrigerInfo2;

	/// todo 1. [NSV611]5個以上は、pProjTrigerInfo2側参照
	pProjTrigerInfo = ( PPROJECT_TRIGER_INFO )pProjHead->pProjTriggerInfo;
	pProjTrigerInfo2 = pProjTrigerInfo+1;

	pnumrTriger=pprgGlobal->getnumrTriger();
	pnumrValueChange=pprgGlobal->getnumrValueChange();

	/// todo 2. [NSV612]NUM_NUM_RUN初期化削除
	nTriggerOn=pProjHead->dMacro.nTriggerMacro;
	for(i=0;i<MAX_TRIGGER_NUM;i++){
		nMask = (1<<i);
		if( nType == 1 ) {
			if( nTriggerOn & nMask ) {
				/// todo 1. [NSV611]5個以上は、pProjTrigerInfo2側参照
				if( PNLGetNsdVersion(pprgGlobal) > 0x610 && i>=5 ) {
					IPSSDeviceAdrCopy2NumDefault(pHandle,&pnumrTriger[i],&pProjTrigerInfo2->addrTrigger[i-5]);
				} else {
					IPSSDeviceAdrCopy2NumDefault(pHandle,&pnumrTriger[i],&pProjTrigerInfo->addrTrigger[i]);
				}
			}
		} else {
			if( nTriggerOn & nMask ) {
				/// todo 1. [NSV611]5個以上は、pProjTrigerInfo2側参照
				if( PNLGetNsdVersion(pprgGlobal) > 0x610 && i>=5 ) {
					IPSSDeviceAdr2Local(pHandle,&pnumrTriger[i],&pProjTrigerInfo2->addrTrigger[i-5], CHECK_BOOL );
				} else {
					IPSSDeviceAdr2Local(pHandle,&pnumrTriger[i],&pProjTrigerInfo->addrTrigger[i], CHECK_BOOL );
				}
			}
		}
	}
	nValueOn=pProjHead->dMacro.nValueMacro;
	for(i=0;i<MAX_VALUE_NUM;i++){
		nMask = (1<<i);
		if( nType == 1 ) {
			if( nValueOn & nMask ) {
				/// todo 1. [NSV611]5個以上は、pProjTrigerInfo2側参照
				if( PNLGetNsdVersion(pprgGlobal) > 0x610 && i>=5 ) {
					IPSSDeviceAdrCopy2NumDefault(pHandle,&pnumrValueChange[i],&pProjTrigerInfo2->addrValueChage[i-5]);
				} else {
					IPSSDeviceAdrCopy2NumDefault(pHandle,&pnumrValueChange[i],&pProjTrigerInfo->addrValueChage[i]);
				}
			}
		} else {
			if( nValueOn & nMask ) {
				/// todo 1. [NSV611]5個以上は、pProjTrigerInfo2側参照
				if( PNLGetNsdVersion(pprgGlobal) > 0x610 && i>=5 ) {
					IPSSDeviceAdr2Local(pHandle,&pnumrValueChange[i],&pProjTrigerInfo2->addrValueChage[i-5], ProjMacro_ChgDataType( pProjTrigerInfo2->nDataType[i-5] ) );
				} else {
					IPSSDeviceAdr2Local(pHandle,&pnumrValueChange[i],&pProjTrigerInfo->addrValueChage[i], ProjMacro_ChgDataType( pProjTrigerInfo->nDataType[i] ) );
				}
			}
		}
	}
	return;
}

//////////////////////////////////////////////////////////////////////////////
/**
 * PNLCheckProjectMacroの説明\n
 * 本関数は、プロジェクトトリガマクロ実行監視を行う関数である。\n
 * トリガ１～５、値変化１～５のいずれかのモニタ値が変化した場合にマクロを実行する。
 * @param PPANEL_RUN_GLOBAL pprgGlobal I:ラン共通外部変数
 * @exception なし
 * @return int : 1:マクロ実行／0:マクロ未実行/実行異常\n
 * @see PNLUserTimerProc()
 * @todo 1. [NSV611]2004.10.26:ﾄﾘｶﾞ/値変化5→10個に変更
*/
int PNLCheckProjectMacro(
		PPANEL_RUN_GLOBAL pprgGlobal)
{
	if( !pprgGlobal ) {
		return(0);
	}
	if( PNLGetNsdVersion(pprgGlobal) < 0x610 ){
		return(0);
	}

	PROJECT_FILE *pProjHead=pprgGlobal->getprojectdata();

	if( !pProjHead ) {
		return(0);
	}
	if( !pProjHead->dMacro.nTriggerMacro &&
		!pProjHead->dMacro.nValueChange &&
		!pProjHead->dMacro.nValueSame &&
		!pProjHead->dMacro.nValueUp &&
		!pProjHead->dMacro.nValueDown ) {
		return(0);
	}

	int i;
	int	j;
	int	iRet;
	int nRet;
	int	nValid=0;
	int	nTempOn;
	int	nTempOff;
	unsigned short	nTriggerOn;
	unsigned short	nMask;
	WORD wData;
	unsigned long	nTiming;
	PNUM_NUM_RUN			pnumrTriger;
	PNUM_NUM_RUN			pnumrValueChange;
	PANEL_USER_DLL			pudData;
	PPANEL_RUN_WINDOW		pprwGlobal;
	PPROJECT_TRIGER_INFO	pProjTrigerInfo;
	PPROJECT_TRIGER_INFO	pProjTrigerInfo2;

	memset(&pudData,0,sizeof(pudData));
	/// todo 1. [NSV611]5個以上は、pProjTrigerInfo2側参照
	pProjTrigerInfo = ( PPROJECT_TRIGER_INFO )pProjHead->pProjTriggerInfo;
	pProjTrigerInfo2 = pProjTrigerInfo+1;
#ifdef _LINUX
	pprwGlobal = pprgGlobal->getchildrunwindow(0);
	pudData.setprwGlobal(pprwGlobal);
	pudData.setprgGlobal(pprgGlobal);
	pudData.setpppdPage(pprwGlobal->getpdpage());
	pnumrTriger=pprgGlobal->getnumrTriger();
	pnumrValueChange=pprgGlobal->getnumrValueChange();
#else
	pprwGlobal = pprgGlobal->pprwGlobalTb[0];
	pudData.pprwGlobal = pprwGlobal;
	pudData.pprgGlobal = pprgGlobal;
	pudData.pppdPage = pprwGlobal->pppdPage;
	pnumrTriger=pprgGlobal->numrTriger;
	pnumrValueChange=pprgGlobal->numrValueChange;
#endif


	/// todo 1. [NSV611]登録数5->10個
/*
//	画面プロジェクト・プロパティ変数の説明
//	PANEL_MACRO	dataTrigger[5][2];		// トリガマクロマクロ[][0]:Text、[][1]:Object
//	unsigned short	nTriggerMacro		// トリガマクロ設定有無
*/
	nTriggerOn=pProjHead->dMacro.nTriggerMacro;
	/// todo 1. [NSV611]5個以上は、pProjTrigerInfo2側参照
	nTiming = pProjTrigerInfo->nTiming;			// ﾄﾘｶﾞON/OFF設定1-5
	nTiming |= (pProjTrigerInfo2->nTiming<<10);	// ﾄﾘｶﾞON/OFF設定6-10
	iRet=0;
	for(i=0,j=0;i<MAX_TRIGGER_NUM;i++,j+=2){
		nTempOn=nTempOff=0;
		nMask = (1<<i);
		if( (nTriggerOn & nMask) ) {
			nTempOn = nTempOff = 0;
			nValid = pnumrTriger[i].nValid;		// 起動時最初はnValid=0であるがその時は変化時のマクロは走らせない
			IPSSIsNumrData( &pnumrTriger[i], (void*)&wData );
			if( nValid && wData & 1 ) {
#ifdef _LINUX
				pprgGlobal->setnTrigerExec((pprgGlobal->getnTrigerExec()|nMask));
#else
				pprgGlobal->nTrigerExec |= nMask;
#endif
			} else if ( nValid ) {
#ifdef _LINUX
				if( (pprgGlobal->getnTrigerExec()&nMask) ) {
					pprgGlobal->setnTrigerExec((pprgGlobal->getnTrigerExec()&~nMask));
				}
#else
				if( (pprgGlobal->nTrigerExec&nMask) ) {
					pprgGlobal->nTrigerExec &=~nMask;
				}
#endif
			}
			/// todo 1. [NSV611]5個以上は、pProjTrigerInfo2側参照
			if( PNLGetNsdVersion(pprgGlobal) > 0x610 && i>=5 ){
				nRet = IPSSSetNumrData(&pudData, &pProjTrigerInfo2->addrTrigger[i-5],&pnumrTriger[i], TYPE_NON );
			} else {
				nRet = IPSSSetNumrData(&pudData, &pProjTrigerInfo->addrTrigger[i],&pnumrTriger[i], TYPE_NON );
			}
			if( nValid && nTiming & (1 << j) ) {	// ON時で実行する？
				if( IPSSIsCtrlFlag(&pnumrTriger[i],0) ) {
#ifdef _LINUX
					if( !(pprgGlobal->getnTrigerExec()&nMask) ) {
						nTempOn=1;			// 0->1でマクロ実行させる
					}
#else
					if( !(pprgGlobal->nTrigerExec&nMask) ) {
						nTempOn=1;			// 0->1でマクロ実行させる
					}
#endif
				}
			} 

			if( nValid && nTiming & (1 << (j+1)) ) {	// OFF時で実行する？
				if( IPSSIsCtrlFlag(&pnumrTriger[i],1) ) {
#ifdef _LINUX
					if( (pprgGlobal->getnTrigerExec()&nMask) ) {
						nTempOff=1;			// 1->0でマクロ実行させる
					}
#else
					if( (pprgGlobal->nTrigerExec&nMask) ) {
						nTempOff=1;			// 1->0でマクロ実行させる
					}
#endif
				}
			}
			if( nRet && (nTempOn||nTempOff) ) {
				/// todo 1. [NSV611]5個以上は、pProjTrigerInfo2側参照
				if( PNLGetNsdVersion(pprgGlobal) > 0x610 && i>=5 ){
					if(pProjTrigerInfo2->dataTrigger[i-5][1].ulByteSize > 0){
						iRet += IPSSCallMacroProgram(&pudData,&pProjTrigerInfo2->dataTrigger[i-5][1],0,0,IPSS_MACRO_VALUE_CHANGE,NULL);
					}
				} else {
					if(pProjTrigerInfo->dataTrigger[i][1].ulByteSize > 0){
						iRet += IPSSCallMacroProgram(&pudData,&pProjTrigerInfo->dataTrigger[i][1],0,0,IPSS_MACRO_VALUE_CHANGE,NULL);
					}
				}
			}
		}
	}

/*
	PANEL_MACRO	dataValueChange[5][2];	// 値変化時1-5,値=設定値マクロ1-5,値>設定値マクロ1-5,値<設定値マクロ1-5
	PANEL_MACRO	dataValueSame[5][2];	// 値=設定値マクロ1-5,値=設定値マクロ1-5,値>設定値マクロ1-5,値<設定値マクロ1-5
	PANEL_MACRO	dataValueUp[5][2];		// 値>設定値マクロ1-5,値=設定値マクロ1-5,値>設定値マクロ1-5,値<設定値マクロ1-5
	PANEL_MACRO	dataValueDown[5][2];	// 値<設定値マクロ1-5,値=設定値マクロ1-5,値>設定値マクロ1-5,値<設定値マクロ1-5
	unsigned short	nValueChange;		// 値変化時マクロ1-5の有無
	unsigned short	nValueSame;			// 値 = 設定致マクロ1-5の有無
	unsigned short	nValueUp;			// 値 > 設定致マクロ1-5の有無
	unsigned short	nValueDown;			// 値 < 設定致マクロ1-5の有無
*/
	NUM_NUM	aNum;
	NUM_NUM bNum;
	double	d1=0.0;	// 読出値
	double	d2=0.0;	// 比較値
	TCHAR 	szConvert[(STRING_MAX_CHAR+1)*2];
	short	fErr=0;
	WORD	wBCD;
	WORD	wType;
	unsigned short	nValueChange=pProjHead->dMacro.nValueChange;
	unsigned short	nValueSame  =pProjHead->dMacro.nValueSame;
	unsigned short	nValueUp    =pProjHead->dMacro.nValueUp;
	unsigned short	nValueDown  =pProjHead->dMacro.nValueDown;
	unsigned short	nValueALL;
	bool	isBYTE;
	ULONG	ulBCD;
	int nDataType ;

	nValueALL = nValueChange | nValueSame | nValueUp | nValueDown;
	for(i=0;i<MAX_VALUE_NUM;i++){
		nRet=0;
		nValid = pnumrValueChange[i].nValid;	// 起動時最初はnValid=0であるがその時は変化時のマクロは走らせない
		nMask = (1<<i);
		if( 0 == (nValueALL & nMask) ) {
			continue;
		}
		
		/// todo 1. [NSV611]5個以上は、pProjTrigerInfo2側参照
		if( PNLGetNsdVersion(pprgGlobal) > 0x610 && i>=5 ){
			nDataType=pProjTrigerInfo2->nDataType[i-5];
		} else {
			nDataType=pProjTrigerInfo->nDataType[i];
		}
		isBYTE = false;
		switch(nDataType){
		case _PRJ_CMB_SEL_SINT:		wType = TYPE_SHORT;		isBYTE = true;	break;	// 符号付き1バイト
		case _PRJ_CMB_SEL_USINT:	wType = TYPE_WORD;		isBYTE = true;	break;	// 符号付き1バイト
		case _PRJ_CMB_SEL_INT:		wType = TYPE_SHORT;		break;	// 符号付きﾜｰﾄﾞ
		case _PRJ_CMB_SEL_UINT:		wType = TYPE_WORD;		break;	// 符号なしﾜｰﾄﾞ
		case _PRJ_CMB_SEL_DINT:		wType = TYPE_LONG;		break;	// 符号付き2ﾜｰﾄﾞ
		case _PRJ_CMB_SEL_UDINT:	wType = TYPE_ULONG;		break;	// 符号なし2ﾜｰﾄﾞ
			
		case _PRJ_CMB_SEL_BCD1:		// BCD2
		case _PRJ_CMB_SEL_BCD1S1:	// BCD1(符号F付)
		case _PRJ_CMB_SEL_BCD1S2:	// BCD2(符号1ﾋﾞｯﾄ)
			wType = TYPE_WORD;
			break;
		case _PRJ_CMB_SEL_BCD2:		// BCD22ﾜｰﾄﾞ
		case _PRJ_CMB_SEL_BCD2S1:	// BCD1(符号F付)2ﾜｰﾄﾞ
		case _PRJ_CMB_SEL_BCD2S2:	// BCD2(符号1ﾋﾞｯﾄ)2ﾜｰﾄﾞ
			wType = TYPE_ULONG;
			break;
		default:
			wType = TYPE_NON;
			break;
		}

		//SINT/USINTの場合でも、IPSSSetNumrData()は上位バイトのみの変化も変化ありとするため
		NUM_NUM_RUN		before = pnumrValueChange[i];

		/// todo 1. [NSV611]5個以上は、pProjTrigerInfo2側参照
		if( PNLGetNsdVersion(pprgGlobal) > 0x610 && i>=5 ){
			nRet = IPSSSetNumrData(&pudData, &pProjTrigerInfo2->addrValueChage[i-5],&pnumrValueChange[i], wType );
		} else {
			nRet = IPSSSetNumrData(&pudData, &pProjTrigerInfo->addrValueChage[i],&pnumrValueChange[i], wType );
		}

		if ( isBYTE && nRet ){
			WORD	xored = before.data.wData ^ pnumrValueChange[i].data.wData;
			if ( 0 == (xored & 0x00FF) ){
				// 有効な下位バイトの値変化なし(上位バイトのみの値変化は無視)
				nRet = 0;
			}
		}

		if( !nValid || !nRet ) {
			// 値が有効で変化がある場合のみ以降処理する
#ifdef _LINUX
			if( (pprgGlobal->getnValueSameExec()&nMask) ) {
				pprgGlobal->setnValueSameExec((pprgGlobal->getnValueSameExec()&~nMask));
			}
			if( (pprgGlobal->getnValueUpExec()&nMask) ) {
				pprgGlobal->setnValueUpExec((pprgGlobal->getnValueUpExec()&~nMask));
			}
			if( (pprgGlobal->getnValueDownExec()&nMask) ) {
				pprgGlobal->setnValueDownExec((pprgGlobal->getnValueDownExec()&~nMask));
			}
#else
			if( (pprgGlobal->nValueSameExec&nMask) ) {
				pprgGlobal->nValueSameExec &=~nMask;
			}
			if( (pprgGlobal->nValueUpExec&nMask) ) {
				pprgGlobal->nValueUpExec &=~nMask;
			}
			if( (pprgGlobal->nValueDownExec&nMask) ) {
				pprgGlobal->nValueDownExec &=~nMask;
			}
#endif
			continue;
		}

		if( nValueChange&nMask  ) {			// 値変化
			/// todo 1. [NSV611]5個以上は、pProjTrigerInfo2側参照
			if( PNLGetNsdVersion(pprgGlobal) > 0x610 && i>=5 ){
				if(pProjTrigerInfo2->dataValueChange[i-5][1].ulByteSize > 0){
					iRet += IPSSCallMacroProgram(&pudData,&pProjTrigerInfo2->dataValueChange[i-5][1],0,0,IPSS_MACRO_VALUE_CHANGE,NULL);
				}
			} else {
				if(pProjTrigerInfo->dataValueChange[i][1].ulByteSize > 0){
					iRet += IPSSCallMacroProgram(&pudData,&pProjTrigerInfo->dataValueChange[i][1],0,0,IPSS_MACRO_VALUE_CHANGE,NULL);
				}
			}
		}
		memcpy(&aNum,&pnumrValueChange[i],sizeof(aNum));			// ﾓﾆﾀ値
		/// todo 1. [NSV611]5個以上は、pProjTrigerInfo2側参照
		if( PNLGetNsdVersion(pprgGlobal) > 0x610 && i>=5 ){
			memcpy(&bNum,&pProjTrigerInfo2->addrCompValue[i-5],sizeof(bNum));// 設定値
		} else {
			memcpy(&bNum,&pProjTrigerInfo->addrCompValue[i],sizeof(bNum));// 設定値
		}
		aNum.nValid=bNum.nValid=1;
		/// todo 1. [NSV611]5個以上は、pProjTrigerInfo2側参照
		if( PNLGetNsdVersion(pprgGlobal) > 0x610 && i>=5 ){
			nDataType=pProjTrigerInfo2->nDataType[i-5];
		} else {
			nDataType=pProjTrigerInfo->nDataType[i];
		}
		switch(nDataType){
		case _PRJ_CMB_SEL_BCD1:		// BCD2 1ﾜｰﾄﾞ
			IPSSIsNumData( &aNum, (void*)&wBCD );
			d1 = (double)IPSSConvBcd2Bin(wBCD,0,0,&fErr,4);
			IPSSIsNumData( &bNum, (void*)&d2 );
			break;
		case _PRJ_CMB_SEL_BCD1S1:	// BCD1(符号F付) 1ﾜｰﾄﾞ
			IPSSIsNumData( &aNum, (void*)&wBCD );
			d1 = (double)IPSSConvBcd2Bin(wBCD,1,0,&fErr,4);
			IPSSIsNumData( &bNum, (void*)&d2 );
			break;
		case _PRJ_CMB_SEL_BCD1S2:	// BCD2(符号1ﾋﾞｯﾄ) 1ﾜｰﾄﾞ
			IPSSIsNumData( &aNum, (void*)&wBCD );
			d1 = (double)IPSSConvBcd2Bin(wBCD,1,1,&fErr,4);
			IPSSIsNumData( &bNum, (void*)&d2 );
			break;
		case _PRJ_CMB_SEL_BCD2:		// BCD2 2ﾜｰﾄﾞ
			IPSSIsNumData( &aNum, (void*)&ulBCD );	
			d1 = (double)IPSSConvDBcd2Bin(ulBCD,0,0,&fErr,8);
			IPSSIsNumData( &bNum, (void*)&d2 );
			break;
		case _PRJ_CMB_SEL_BCD2S1:	// BCD1(符号F付) 2ﾜｰﾄﾞ
			IPSSIsNumData( &aNum, (void*)&ulBCD );	
			d1 = (double)IPSSConvDBcd2Bin(ulBCD,1,0,&fErr,8);
			IPSSIsNumData( &bNum, (void*)&d2 );
			break;
		case _PRJ_CMB_SEL_BCD2S2:	// BCD2(符号1ﾋﾞｯﾄ) 2ﾜｰﾄﾞ
			IPSSIsNumData( &aNum, (void*)&ulBCD );	
			d1 = (double)IPSSConvDBcd2Bin(ulBCD,1,1,&fErr,8);
			IPSSIsNumData( &bNum, (void*)&d2 );
			break;
		case _PRJ_CMB_SEL_SINT:		// 符号付き1バイト
			IPSSIsNumData( &aNum, (void*)&wBCD );
			d1 = (double)(char)wBCD;
			d2 = IPSSIsNumDouble(&bNum);
#ifdef _LINUX
			_stprintf(szConvert,"%lf",d2);
			_stscanf(szConvert,"%lf",&d2);
#else /* _LINUX */
			_stprintf(szConvert,TEXT("%lf"),d2);
			_stscanf(szConvert,TEXT("%lf"),&d2);
#endif /* _LINUX */
			break;
		case _PRJ_CMB_SEL_USINT:	// 符号付き1バイト
			IPSSIsNumData( &aNum, (void*)&wBCD );
			d1 = (double)(BYTE)wBCD;
			d2 = IPSSIsNumDouble(&bNum);
#ifdef _LINUX
			_stprintf(szConvert,"%lf",d2);
			_stscanf(szConvert,"%lf",&d2);
#else /* _LINUX */
			_stprintf(szConvert,TEXT("%lf"),d2);
			_stscanf(szConvert,TEXT("%lf"),&d2);
#endif /* _LINUX */
			break;
		default:					// BCD以外
			d1=IPSSIsNumDouble(&aNum);
			d2=IPSSIsNumDouble(&bNum);
#ifdef _LINUX
			_stprintf(szConvert,"%lf",d1);
			_stscanf(szConvert,"%lf",&d1);
			_stprintf(szConvert,"%lf",d2);
			_stscanf(szConvert,"%lf",&d2);
#else /* _LINUX */
			_stprintf(szConvert,TEXT("%lf"),d1);
			_stscanf(szConvert,TEXT("%lf"),&d1);
			_stprintf(szConvert,TEXT("%lf"),d2);
			_stscanf(szConvert,TEXT("%lf"),&d2);
#endif /* _LINUX */
			break;
		}

		if( fErr ) {
			continue;
		}

		if(d1 == d2){									// 数値 = 設定値
#ifdef _LINUX
			if( !(pprgGlobal->getnValueSameExec()&nMask) && (nValueSame&nMask) ) {
				pprgGlobal->setnValueSameExec(nValueUp&nMask);
				/// todo 1. [NSV611]5個以上は、pProjTrigerInfo2側参照
				if( PNLGetNsdVersion(pprgGlobal) > 0x610 && i>=5 ){
					if(pProjTrigerInfo2->dataValueSame[i-5][1].ulByteSize > 0){
						iRet += IPSSCallMacroProgram(&pudData,&pProjTrigerInfo2->dataValueSame[i-5][1],0,0,IPSS_MACRO_VALUE_CHANGE,NULL);
					}
				} else {
					if(pProjTrigerInfo->dataValueSame[i][1].ulByteSize > 0){
						iRet += IPSSCallMacroProgram(&pudData,&pProjTrigerInfo->dataValueSame[i][1],0,0,IPSS_MACRO_VALUE_CHANGE,NULL);
					}
				}
			}
			pprgGlobal->setnValueUpExec((pprgGlobal->getnValueUpExec()&~nMask));
			pprgGlobal->setnValueDownExec((pprgGlobal->getnValueDownExec()&~nMask));
#else
			if(  !(pprgGlobal->nValueSameExec&nMask && nValueSame&nMask ) {
				pprgGlobal->nValueSameExec = nValueSame&nMask;
				/// todo 1. [NSV611]5個以上は、pProjTrigerInfo2側参照
				if( PNLGetNsdVersion(pprgGlobal) > 0x610 && i>=5 ){
					if(pProjTrigerInfo2->dataValueSame[i-5][1].ulByteSize > 0){
						iRet += IPSSCallMacroProgram(&pudData,&pProjTrigerInfo2->dataValueSame[i-5][1],0,0,IPSS_MACRO_VALUE_CHANGE,NULL);
					}
				} else {
					if(pProjTrigerInfo->dataValueSame[i][1].ulByteSize > 0){
						iRet += IPSSCallMacroProgram(&pudData,&pProjTrigerInfo->dataValueSame[i][1],0,0,IPSS_MACRO_VALUE_CHANGE,NULL);
					}
				}
			}

			pprgGlobal->nValueUpExec &=~nMask;
			pprgGlobal->nValueDownExec &=~nMask;
#endif
		} else if ( d1 > d2 ) {							// 数値 > 設定値
#ifdef _LINUX
			if(  !(pprgGlobal->getnValueUpExec()&nMask) && (nValueUp&nMask) ) {
				pprgGlobal->setnValueUpExec(nValueUp&nMask);
				/// todo 1. [NSV611]5個以上は、pProjTrigerInfo2側参照
				if( PNLGetNsdVersion(pprgGlobal) > 0x610 && i>=5 ){
					if(pProjTrigerInfo2->dataValueUp[i-5][1].ulByteSize > 0){
						iRet += IPSSCallMacroProgram(&pudData,&pProjTrigerInfo2->dataValueUp[i-5][1],0,0,IPSS_MACRO_VALUE_CHANGE,NULL);
					}
				} else {
					if(pProjTrigerInfo->dataValueUp[i][1].ulByteSize > 0){
						iRet += IPSSCallMacroProgram(&pudData,&pProjTrigerInfo->dataValueUp[i][1],0,0,IPSS_MACRO_VALUE_CHANGE,NULL);
					}
				}
			}

			pprgGlobal->setnValueSameExec((pprgGlobal->getnValueSameExec()&~nMask));
			pprgGlobal->setnValueDownExec((pprgGlobal->getnValueDownExec()&~nMask));
#else
			if(  !(pprgGlobal->nValueUpExec&nMask) && (nValueUp&nMask) ) {
				pprgGlobal->nValueUpExec = nValueUp&nMask;
				/// todo 1. [NSV611]5個以上は、pProjTrigerInfo2側参照
				if( PNLGetNsdVersion(pprgGlobal) > 0x610 && i>=5 ){
					if(pProjTrigerInfo2->dataValueUp[i-5][1].ulByteSize > 0){
						iRet += IPSSCallMacroProgram(&pudData,&pProjTrigerInfo2->dataValueUp[i-5][1],0,0,IPSS_MACRO_VALUE_CHANGE,NULL);
					}
				} else {
					if(pProjTrigerInfo->dataValueUp[i][1].ulByteSize > 0){
						iRet += IPSSCallMacroProgram(&pudData,&pProjTrigerInfo->dataValueUp[i][1],0,0,IPSS_MACRO_VALUE_CHANGE,NULL);
					}
				}
			}
			pprgGlobal->nValueSameExec &=~nMask;
			pprgGlobal->nValueDownExec &=~nMask;
#endif
		} else {								// 数値 < 設定値
#ifdef _LINUX
			if(  !(pprgGlobal->getnValueDownExec()&nMask) && (nValueDown&nMask) ) {
				pprgGlobal->setnValueDownExec(nValueDown&nMask);
				/// todo 1. [NSV611]5個以上は、pProjTrigerInfo2側参照
				if( PNLGetNsdVersion(pprgGlobal) > 0x610 && i>=5 ){
					if(pProjTrigerInfo2->dataValueDown[i-5][1].ulByteSize > 0){
						iRet += IPSSCallMacroProgram(&pudData,&pProjTrigerInfo2->dataValueDown[i-5][1],0,0,IPSS_MACRO_VALUE_CHANGE,NULL);
					}
				} else {
					if(pProjTrigerInfo->dataValueDown[i][1].ulByteSize > 0){
						iRet += IPSSCallMacroProgram(&pudData,&pProjTrigerInfo->dataValueDown[i][1],0,0,IPSS_MACRO_VALUE_CHANGE,NULL);
					}
				}
			}
			pprgGlobal->setnValueSameExec((pprgGlobal->getnValueSameExec()&~nMask));
			pprgGlobal->setnValueUpExec((pprgGlobal->getnValueUpExec()&~nMask));
#else
			if(  !(pprgGlobal->nValueDownExec&nMask) && (nValueDown&nMask) ) {
				pprgGlobal->nValueDownExec=nValueDown&nMask;
				/// todo 1. [NSV611]5個以上は、pProjTrigerInfo2側参照
				if( PNLGetNsdVersion(pprgGlobal) > 0x610 && i>=5 ){
					if(pProjTrigerInfo2->dataValueDown[i-5][1].ulByteSize > 0){
						iRet += IPSSCallMacroProgram(&pudData,&pProjTrigerInfo2->dataValueDown[i-5][1],0,0,IPSS_MACRO_VALUE_CHANGE,NULL);
					}
				} else {
					if(pProjTrigerInfo->dataValueDown[i][1].ulByteSize > 0){
						iRet += IPSSCallMacroProgram(&pudData,&pProjTrigerInfo->dataValueDown[i][1],0,0,IPSS_MACRO_VALUE_CHANGE,NULL);
					}
				}
			}

			pprgGlobal->nValueSameExec &=~nMask;
			pprgGlobal->nValueUpExec &=~nMask;
#endif
		}
	}

	return(iRet);
}
