// @(h) LevDat.cpp

// @(s) 
//		INTAPANEL_RUNのレベル表示部品処理
//		ランからのデータ関連要求の内部処理
//

// 作成     1999.02.23 (清水剛)

#include "partscommoninclude.h"
#include "StructLev.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

//////////////////////////////////////////////////////////////////////////////
//
// 分類		:	LEV_ChgDataType（レベル表示）
//
// 機能		:	レベル部品のデータ型の値からデータ型比較用の値に変換する
//
// 返り値	:	変換後のデータ型の値 -1:変換対象が存在しない
//
//
int LEV_ChgDataType( int nDataFormate )
{
	switch( nDataFormate ){
		case 0: // short
			return IPSS_NUM_SEL_INT;	//0
		case 1: // word
			return IPSS_NUM_SEL_UINT;	//1
		case 2: // long
			return IPSS_NUM_SEL_DINT;	//2
		case 3:	// ulong
			return IPSS_NUM_SEL_UDINT;	//3
		case 4:	// BCD2
			return IPSS_NUM_SEL_BCD2;	//5
		case 5:	// BCD2L
			return IPSS_NUM_SEL_BCD2L;	//6
		case 6:	// BCD1
			return IPSS_NUM_SEL_BCD1S;	//7
		case 7:	// BCD1L
			return IPSS_NUM_SEL_BCD1SL;	//8
		case 8:	// BCD2S
			return IPSS_NUM_SEL_BCD2S;	//9
		case 9:	// BCD2SL
			return IPSS_NUM_SEL_BCD2SL;	//10
		case 10:
			return IPSS_NUM_SEL_REAL;	//4
		default:
			return -1;
	}
}

//////////////////////////////////////////////////////////////////////////////
//
// 分類		:	ラン（レベル表示）
//
// 機能		:	ビルダデータを読み込みラン用データに変換
//
// 返り値	:	正常   : 0
//				異常   : その他
//
// 機能説明	:	ビルダ設定情報をファイルから読み込み
//				ラン用の情報領域に設定
//				（Ver1→Ver2のデータ変換を行う）
//
long LEV_PartsInfoSet( 
	LPVOID pHandle,			// 部品ハンドル
	FILE *fp )				// ファイルハンドル
{
	PPANEL_LEVEL_RUN	pData;
	long				lret;
#ifndef _UNICODE
	TCHAR szTemp[(MAX_COMMENT+1)*2];
#endif

	// ラン用領域を取得
	pData = (PPANEL_LEVEL_RUN)IPSSGetMyData( pHandle );

	PANEL_LEVEL BldData;
	char *s,*d;
	// ファイルからデータを読み込む
#if SH_4
	lret = get_PANEL_LEVEL( &BldData, fp );
#else
	lret = IPSSfread( &BldData, sizeof(PANEL_LEVEL), 1, fp );
#endif /*SH_4*/
	if ( lret != 1 ) return( 1 );
#ifdef CPU_BIGEND
	chg_PANEL_LEVEL( (void *)&BldData );
#endif /*CPU_BIGEND*/

	long lSize;
	lSize = (long)((PCHAR)&BldData.addrBackCol1 - (PCHAR)&BldData - sizeof(unsigned short));
	memcpy( pData, &BldData, lSize );

	// Ver2以降のビルダデータ部コピー
	lSize = (long)sizeof(PANEL_LEVEL) - lSize;
#ifdef SH_4
	d = (char*)&pData->nFontNum;
	s = (char*)&BldData.nRngCol3;
	d+=4;				/* nFontNum ･･･ Pointer */
	s+=sizeof(short);
	memcpy( d, s, sizeof(short) );
	memcpy( &pData->addrBackCol1, &BldData.addrBackCol1, lSize-(sizeof(short)) );
#else
	d = (char*)&pData->addrBackCol1;
	s = (char*)&BldData.addrBackCol1;
	d-=sizeof(short);
	s-=sizeof(short);
	memcpy( d, s, lSize );
#endif /*SH_4*/

#ifndef _UNICODE
	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR*)((PPANEL_LEVEL)pData)->szComment,
								-1, szTemp, MAX_COMMENT+1, NULL, NULL);
	_tcscpy((LPTSTR)((PPANEL_LEVEL)pData)->szComment, szTemp);

	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR*)((PPANEL_LEVEL)pData)->szLibName,
								-1, szTemp, BUTTON_LIBNAME_LENGTH+1, NULL, NULL);
	_tcscpy((LPTSTR)((PPANEL_LEVEL)pData)->szLibName, szTemp);
#endif

	/* ２ワード指定なのにTYPE_LOCALのことがあるのでTYPE_LOCALLに補正 2000.12.13 */
	if ( pData->nDataFormate==2 || pData->nDataFormate==3 ||
		 pData->nDataFormate==5 || pData->nDataFormate==7 || pData->nDataFormate==9 ){
		if ( pData->addrMonita.nType == TYPE_LOCAL ) pData->addrMonita.nType = TYPE_LOCALL;
	}

	// 終了
	return( 0 );
}

//////////////////////////////////////////////////////////////////////////////
//
// 分類		:	ラン（レベル表示）
//
// 機能		:	部品データ初期化
//
// 返り値	:	正常   : 0
//				異常   : その他
//
// 機能説明	:	部品の初期化処理を行う
//				ユーザー拡張部品がある場合は初期化関数呼び出し
//				（XXXXInit関数）
//
long LEV_PartsDataInit( 
	LPVOID pHandle )			// 部品ハンドル
{
	int i,nLang;
	PPANEL_LEVEL_RUN		pData;

	pData = (PPANEL_LEVEL_RUN)IPSSGetMyData( pHandle );

	nLang = IPSSGetLanguageNum(pHandle);
	for( i = 0; i < nLang; i++ ){
		pData->nFontNum[i] = 0;
	}

	IPSSCallUserDllFunc( pHandle, IPPI_DLL_INIT, (LPTSTR)pData->szLibName, 0 );

	// フリッカ登録
	if ( pData->nBlink > 0 ){
		if(pData->addrBlink.nType==TYPE_WORD)
			IPSSPartsStartFlicker( pHandle, pData->nBlink );
	}

	pData->bReDraw = 0;            //  再描画フラグ
    pData->bDelete = 0;            //  消去フラグ
    pData->bDisp = 0;            //  表示中フラグ
    pData->bOverlap	= 0;            //  自部品以外の重なり再描画
    pData->bBlinkOn	= 0;            //  再描画フラグ

	return( 0 );
}

//////////////////////////////////////////////////////////////////////////////
//
// 分類		:	ラン（レベル表示）
//
// 機能		:	部品データ終了処理
//
// 返り値	:	正常   : 0
//				異常   : その他
//
// 機能説明	:	部品の終了処理を行う
//				ユーザー拡張部品がある場合は終了関数呼び出し
//				（XXXXQuit関数）
//
long LEV_PartsDataQuit( 
	LPVOID pHandle )			// 部品ハンドル
{
	PPANEL_LEVEL_RUN		pData;

	pData = (PPANEL_LEVEL_RUN)IPSSGetMyData( pHandle );
	IPSSCallUserDllFunc( pHandle, IPPI_DLL_QUIT, (LPTSTR)pData->szLibName, 0 );

	return( 0 );
}

//////////////////////////////////////////////////////////////////////////////
//
// 分類		:	ラン（レベル表示）
//
// 機能		:	デバイス初期化処理
//
// 返り値	:	なし
//
// 機能説明	:	部品内の全デバイスの初期化処理
//				通信アドレス構造体(ADDRESS_NUMM)とモニタ値格納構造体
//				(NUM_NUM_RUN) の初期化を行う
//
void LEV_PartsDeviceInit( 
	LPVOID pHandle )			// 部品ハンドル
{
	PPANEL_LEVEL_RUN		pData;

	pData = (PPANEL_LEVEL_RUN)IPSSGetMyData( pHandle );

	//モニタ値設定アドレス
	IPSSDeviceAdrCopy2NumDefault( pHandle,
								  &pData->numrMonita, &pData->addrMonita );

	//最大値指定アドレス
	IPSSDeviceAdrCopy2NumDefault( pHandle,
								  &pData->numrRngMax, &pData->addrRngMax );

	//境界値１指定アドレス
	IPSSDeviceAdrCopy2NumDefault( pHandle,
								  &pData->numrRngBrd1, &pData->addrRngBrd1 );

	//境界値２指定アドレス
	IPSSDeviceAdrCopy2NumDefault( pHandle,
								  &pData->numrRngBrd2, &pData->addrRngBrd2 );

	//最小値指定アドレス
	IPSSDeviceAdrCopy2NumDefault( pHandle,
								  &pData->numrRngMin, &pData->addrRngMin );

	//レンジ色１指定アドレス
	IPSSDeviceAdrCopy2NumDefault( pHandle,
								  &pData->numrRngCol1, &pData->addrRngCol1 );

	//レンジ色２指定アドレス
	IPSSDeviceAdrCopy2NumDefault( pHandle,
								  &pData->numrRngCol2, &pData->addrRngCol2 );

	//レンジ色３指定アドレス
	IPSSDeviceAdrCopy2NumDefault( pHandle,
								  &pData->numrRngCol3, &pData->addrRngCol3 );

	// 背景色指定アドレス
	IPSSDeviceAdrCopy2NumDefault( pHandle,
								  &pData->numrBackCol, &pData->addrBackCol );

	IPSSDeviceAdrCopy2NumDefault( pHandle,
								  &pData->numrBackCol1, &pData->addrBackCol1 );

	IPSSDeviceAdrCopy2NumDefault( pHandle,
								  &pData->numrBackCol2, &pData->addrBackCol2 );

	IPSSDeviceAdrCopy2NumDefault( pHandle,
								  &pData->numrBackCol3, &pData->addrBackCol3 );

	// フリッカータイミング
	IPSSDeviceAdrCopy2NumDefault( pHandle,
								  &pData->numrBlink, &pData->addrBlink );

	// 制御：表示用
	IPSSDeviceAdrCopy2NumDefault( pHandle,
								  &pData->numrCtrlDisp, &pData->addressCtrlDisp );

	// アドレス値で凹凸する
	IPSSDeviceAdrCopy2NumDefault( pHandle,
								  &pData->numrOnOff, &pData->addrOnOff );
}

//////////////////////////////////////////////////////////////////////////////
//
// 分類		:	ラン（レベル表示）
//
// 機能		:	ローカルデバイス登録
//
// 返り値	:	なし
//
// 機能説明	:	部品内の全デバイスのローカル登録処理
//				通信アドレス構造体(ADDRESS_NUMM)とモニタ値格納構造体
//				(NUM_NUM_RUN) の初期化を行う
//
void LEV_PartsLocalInit( 
	LPVOID pHandle )			// 部品ハンドル
{
	PPANEL_LEVEL_RUN		pData;

	pData = (PPANEL_LEVEL_RUN)IPSSGetMyData( pHandle );

	// モニタ値設定アドレス
	IPSSDeviceAdr2Local( pHandle,
						 &pData->numrMonita, &pData->addrMonita, LEV_ChgDataType(pData->nDataFormate) );

	// 最大値指定アドレス
	IPSSDeviceAdr2Local( pHandle,
						 &pData->numrRngMax, &pData->addrRngMax, LEV_ChgDataType(pData->nDataFormate) );

	// 境界値１指定アドレス
	IPSSDeviceAdr2Local( pHandle,
						 &pData->numrRngBrd1, &pData->addrRngBrd1, LEV_ChgDataType(pData->nDataFormate) );

	// 境界値２指定アドレス
	IPSSDeviceAdr2Local( pHandle,
						 &pData->numrRngBrd2, &pData->addrRngBrd2, LEV_ChgDataType(pData->nDataFormate) );

	// 最小値指定アドレス
	IPSSDeviceAdr2Local( pHandle,
						 &pData->numrRngMin, &pData->addrRngMin, LEV_ChgDataType(pData->nDataFormate) );

	// レンジ色１アドレス
	IPSSDeviceAdr2Local( pHandle,
						 &pData->numrRngCol1, &pData->addrRngCol1, CHECK_CHANNEL );

	// レンジ色２指定アドレス
	IPSSDeviceAdr2Local( pHandle,
						 &pData->numrRngCol2, &pData->addrRngCol2, CHECK_CHANNEL );

	// レンジ色３指定アドレス
	IPSSDeviceAdr2Local( pHandle,
						 &pData->numrRngCol3, &pData->addrRngCol3, CHECK_CHANNEL );

	// 背景色指定アドレス
	IPSSDeviceAdr2Local( pHandle,
						 &pData->numrBackCol, &pData->addrBackCol, CHECK_CHANNEL );

	// 背景色指定アドレス
	IPSSDeviceAdr2Local( pHandle,
						 &pData->numrBackCol1, &pData->addrBackCol1, CHECK_CHANNEL );

	// 背景色指定アドレス
	IPSSDeviceAdr2Local( pHandle,
						 &pData->numrBackCol2, &pData->addrBackCol2, CHECK_CHANNEL );

		// 背景色指定アドレス
	IPSSDeviceAdr2Local( pHandle,
						 &pData->numrBackCol3, &pData->addrBackCol3, CHECK_CHANNEL );

	// フリッカータイミング
	IPSSDeviceAdr2Local( pHandle,
						 &pData->numrBlink, &pData->addrBlink, CHECK_BOOL );

	// 制御：表示用
	IPSSDeviceAdr2Local( pHandle,
						 &pData->numrCtrlDisp, &pData->addressCtrlDisp, CHECK_BOOL );

	// アドレス値で凹凸する
	IPSSDeviceAdr2Local( pHandle,
						 &pData->numrOnOff, &pData->addrOnOff, CHECK_BOOL );

	/* NSV5:B接対応(間接指定ではない時はA接扱い) */
	if( pData->addressCtrlDisp.nType < TYPE_LOCAL ){
		pData->nIndirectDisp = 0;
	}

}

//////////////////////////////////////////////////////////////////////////////
//
// 分類		:	ラン（レベル表示）
//
// 機能		:	デバイスモニタ値取得
//
// 返り値	:	正常   : 0
//				異常   : その他
//
// 機能説明	:	通信アドレス構造体が指定するアドレスのモニタ値を
//				取得する
//
long LEV_PartsDataGet( 
	LPVOID pHandle )			// 部品ハンドル
{
	PPANEL_LEVEL_RUN	pData;
	short				nBlink=0;
	long				nret = 0;
	WORD wType;
	short nTemp1,nTemp2,nTemp3;

	pData = (PPANEL_LEVEL_RUN)IPSSGetMyData( pHandle );

	switch( pData->nDataFormate ){
		case 0:
			wType = TYPE_SHORT;
			break;		
		case 1:
			wType = TYPE_WORD;
			break;		
		case 2:
			wType = TYPE_LONG;
			break;		
		case 3:
			wType = TYPE_ULONG;
			break;		
		case 4:
			wType = TYPE_WORD;
			break;		
		case 5:
			wType = TYPE_ULONG;
			break;		
		case 6:
			wType = TYPE_WORD;
			break;		
		case 7:
			wType = TYPE_ULONG;
			break;		
		case 8:
			wType = TYPE_WORD;
			break;		
		case 9:
			wType = TYPE_ULONG;
			break;		
		case 10:
			wType = TYPE_FLOAT;
			break;		
	}


	// モニタ値設定アドレス
	nret = IPSSSetNumrData( pHandle, &pData->addrMonita,
							&pData->numrMonita, wType );

	// 最大値指定アドレス
	nret |= IPSSSetNumrData( pHandle, &pData->addrRngMax,
							&pData->numrRngMax, wType );

	// 境界値１指定アドレス
	nret |= IPSSSetNumrData( pHandle, &pData->addrRngBrd1,
							&pData->numrRngBrd1, wType );

	// 境界値２指定アドレス
	nret |= IPSSSetNumrData( pHandle, &pData->addrRngBrd2,
							&pData->numrRngBrd2, wType );

	// 最小値指定アドレス
	nret |= IPSSSetNumrData( pHandle, &pData->addrRngMin,
							&pData->numrRngMin, wType );

	// レンジ色１指定アドレス
	nret |= IPSSSetNumrData( pHandle, &pData->addrRngCol1,
							&pData->numrRngCol1, TYPE_NON );

	// レンジ色２指定アドレス
	nret |= IPSSSetNumrData( pHandle, &pData->addrRngCol2,
							&pData->numrRngCol2, TYPE_NON );

	// レンジ色３指定アドレス
	nret |= IPSSSetNumrData( pHandle, &pData->addrRngCol3,
							&pData->numrRngCol3, TYPE_NON );

	nTemp3 = 0;
	// 背景色指定アドレス
	nTemp2 = IPSSSetNumrData( pHandle, &pData->addrBackCol,
							&pData->numrBackCol, TYPE_NON );
	nret |= nTemp2;
	nTemp3 |= nTemp2;
	// 背景色指定アドレス
	nTemp2 = IPSSSetNumrData( pHandle, &pData->addrBackCol1,
							&pData->numrBackCol1, TYPE_NON );
	nret |= nTemp2;
	nTemp3 |= nTemp2;
	// 背景色指定アドレス
	nTemp2 = IPSSSetNumrData( pHandle, &pData->addrBackCol2,
							&pData->numrBackCol2, TYPE_NON );
	nret |= nTemp2;
	nTemp3 |= nTemp2;
	// 背景色指定アドレス
	nTemp2 = IPSSSetNumrData( pHandle, &pData->addrBackCol3,
							&pData->numrBackCol3, TYPE_NON );
	nret |= nTemp2;
	nTemp3 |= nTemp2;

	if(pData->nBlink > 0){
		// フリッカアドレス値取得
		if(IPSSSetNumrData( pHandle, &pData->addrBlink,	&pData->numrBlink, TYPE_NON )){
			IPSSIsNumrData( &pData->numrBlink, (void*)&nBlink );
			nBlink = nBlink & 1;
			// フリッカ登録・フリッカ解除
			if( nBlink == 1 ){
				IPSSPartsStartFlicker( pHandle,  pData->nBlink );
			} else {
				IPSSPartsEndFlicker( pHandle );
				pData->bBlinkOn = 0;
				nret |= 1;
			}
		}
	}

	// 制御：表示用
	// NSV5:制御フラグＢ接対応
	nTemp1 = IPSSIsCtrlFlag(&pData->numrCtrlDisp,pData->nIndirectDisp);
	nret |= IPSSSetNumrData( pHandle, &pData->addressCtrlDisp,
							 &pData->numrCtrlDisp, TYPE_NON );
	nTemp1 += IPSSIsCtrlFlag(&pData->numrCtrlDisp,pData->nIndirectDisp);

	// アドレス値で凹凸する
	nret |= IPSSSetNumrData( pHandle,  &pData->addrOnOff,
							 &pData->numrOnOff, TYPE_NON );

	if(pData->szLibName[0]){
		nret |= IPSSCallUserDllFunc(pHandle,IPPI_DLL_SETDATA,(LPTSTR)pData->szLibName,0);
	}

	// 変化有無の設定
	if( nret != 0 && nTemp1 != 0 )
		pData->bReDraw = (BOOL)nret;

	pData->nDrawInside = 0;
	if(nTemp1 == 2 && pData->nBlink==0 && !pData->bOnOff && nTemp3==0)
		pData->nDrawInside = 1;		// 内側のみ描画

	// 終了
	return( 0 );
}

