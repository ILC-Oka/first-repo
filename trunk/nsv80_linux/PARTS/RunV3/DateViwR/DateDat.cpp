// @(h) DateDat.cpp
// @(s) 
//		INTAPANEL_RUNの日付表示部品処理
//		ランからのデータ関連要求の内部処理
//
// 作成     1999.02.11 (清水剛)

// 修正履歴: 02/07/29 ISHIHARA 圧縮画面ﾌｧｲﾙ展開処理改良(Comp_Fread.hを追加)
#include "partscommoninclude.h"
#include "StructDate.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

#ifdef CPU_BIGEND
void IPSSChgEndianCap3( PANEL_CAPTION3 *Cap3 );
#endif 

//////////////////////////////////////////////////////////////////////////////
//
// 分類		:	ラン（日付表示）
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
long DAT_PartsInfoSet( 
	LPVOID pHandle,			// 部品ハンドル
	FILE *fp )				// ファイルハンドル
{
	PPANEL_DATE_RUN		pData;
	PANEL_DATE_USER		BldDat;
	PPANEL_CAPTION3		pCap;
	long				lret;
	long				lSize;
	int					lang;
	int					lang_file;

#ifndef _UNICODE
	TCHAR szTemp[(MAX_COMMENT+1)*2];// Y.Tsuji 95対応
#endif

	// ラン用領域を取得
	pData = (PPANEL_DATE_RUN)IPSSGetMyData( pHandle );
	pCap  = pData->pCaption;

	// ファイルからデータを読み込む
#ifdef SH_4
	lret = get_PANEL_DATE( &BldDat, fp );
#else /* SH_4 */
	lret = IPSSfread( &BldDat, sizeof(PANEL_DATE_USER), 1, fp );
#endif /* SH_4 */

	if ( lret != 1 ) return( 1 );
#ifdef CPU_BIGEND
	chg_PANEL_DATE( (void *)&BldDat );
#endif /*CPU_BIG_END*/

	// Ver1のビルダデータ部コピー
	lSize = (long)((PCHAR)&BldDat.wConfID - (PCHAR)&BldDat);
	memcpy( pData, &BldDat, lSize );
	pData->pCaption = pCap;

	// Caption情報読み込み
	lang = IPSSGetLanguageNum(pHandle);
	lang_file = pData->nLang;
	if ( lang > lang_file ) lang = lang_file;
	if ( lang > 0 ){

#ifdef SH_4
		lret = get_PANEL_CAPTION3( pData->pCaption, lang, fp );
#else
		lret = IPSSfread( pData->pCaption, sizeof(PANEL_CAPTION3), lang, fp );
#endif 

		if ( lret != (long)lang ) return( 1 );
	}
#ifdef CPU_BIGEND
	for( short i=0 ; i<lang ; i++ ){
		IPSSChgEndianCap3( &pData->pCaption[i] );
	}
#endif /* CPU_BIGEND */

// Y.Tsuji 95対応 >>
#ifndef _UNICODE
	int i;
	for(i = 0;i < lang;i++){
		WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR*)pData->pCaption[i].font.szFontName, -1, szTemp, sizeof(szTemp), NULL, NULL);
		_tcscpy(pData->pCaption[i].font.szFontName,szTemp);
	}
	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR*)pData->szLibName,
								-1, szTemp, BUTTON_LIBNAME_LENGTH+1, NULL, NULL);
	_tcscpy((LPTSTR)pData->szLibName, szTemp);
#endif
// << Y.Tsuji 95対応

	// ユーザー拡張情報をロードする
	if ( _tcslen((LPTSTR)pData->szLibName) > 0        &&
		 pData->dwUserDataSize != 0 ){
		pData->pvUserData = malloc( pData->dwUserDataSize );
		if ( pData->pvUserData ){
			IPSSfread( pData->pvUserData, pData->dwUserDataSize, 1, fp );
		}
		else{
			pData->szLibName[0]   = ('\0');
			pData->dwUserDataSize = 0;
		}
	}else
		pData->pvUserData = NULL;

	// Ver2以降のビルダデータ部コピー
#ifdef SH_4
	lSize = (PCHAR)&BldDat.addrColor - (PCHAR)&BldDat.wConfID;
	memcpy( &pData->wConfID, &BldDat.wConfID, lSize );
	lSize = (PCHAR)&BldDat.addrColor - (PCHAR)&BldDat;
	lSize = (long)sizeof(PANEL_DATE_USER) - lSize;
	memcpy( &pData->addrColor, &BldDat.addrColor, lSize );
#else
	lSize = (long)sizeof(PANEL_DATE_USER) - lSize;
	memcpy( &pData->wConfID, &BldDat.wConfID, lSize );
#endif /*SH_4*/

// Y.Tsuji 95対応 >>
#ifndef _UNICODE
	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR*)pData->szComment,
								-1, szTemp, MAX_COMMENT+1, NULL, NULL);
	_tcscpy((LPTSTR)pData->szComment, szTemp);
#endif
// << Y.Tsuji 95対応

	return( 0 );
}

//////////////////////////////////////////////////////////////////////////////
//
// 分類		:	ラン（日付表示）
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
long DAT_PartsDataInit( 
	LPVOID pHandle )			// 部品ハンドル
{
	int i,nLang;
	PPANEL_DATE_RUN		pData;

	pData = (PPANEL_DATE_RUN)IPSSGetMyData( pHandle );

	nLang = IPSSGetLanguageNum(pHandle);
	for( i = 0; i < nLang; i++ ){
		pData->nFontNum[i] = 0;
	}

	IPSSSetMyExUsrData( pHandle, pData->dwUserDataSize, pData->pvUserData );// Y.Tsuji 95対応
	IPSSCallUserDllFunc( pHandle, IPPI_DLL_INIT, (LPTSTR)pData->szLibName, 0 );// Y.Tsuji 95対応

	// システム日時取得
	GetLocalTime(&pData->systemtimeDisp);
	GetLocalTime(&pData->systemtimeInput);

	// フリッカ登録
	if ( pData->nBlink > 0 ){	// 2000.2.11
		if(pData->addrBlink.nType==TYPE_WORD)
			IPSSPartsStartFlicker( pHandle, pData->nBlink );
	}

    pData->bReDraw = 0;            //  再描画フラグ
    pData->bDelete = 0;            //  消去フラグ
    pData->bDisp = 0;            //  表示中フラグ
    pData->bOverlap = 0;            //  自部品以外の重なり再描画
    pData->bBlinkOn = 0;            //  再描画フラグ
    pData->bDrawInside = 0;         //  内側のみの描画フラグ
    pData->bDrawInside2	= 0;        //  内側のみの描画フラグ（DRAW_ALLで失敗した時１）

	pData->nLangNo = IPSSGetCurrentLanguage( pHandle );

	return( 0 );
}

//////////////////////////////////////////////////////////////////////////////
//
// 分類		:	ラン（日付表示）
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
long DAT_PartsDataQuit( 
	LPVOID pHandle )			// 部品ハンドル
{
	PPANEL_DATE_RUN		pData;

	pData = (PPANEL_DATE_RUN)IPSSGetMyData( pHandle );
	IPSSSetMyExUsrData( pHandle, pData->dwUserDataSize, pData->pvUserData );// Y.Tsuji 95対応
	IPSSCallUserDllFunc( pHandle, IPPI_DLL_QUIT, (LPTSTR)pData->szLibName, 0 );// Y.Tsuji 95対応

	return( 0 );
}

//////////////////////////////////////////////////////////////////////////////
//
// 分類		:	ラン（日付表示）
//
// 機能		:	デバイス初期化処理
//
// 返り値	:	なし
//
// 機能説明	:	部品内の全デバイスの初期化処理
//				通信アドレス構造体(ADDRESS_NUMM)とモニタ値格納構造体
//				(NUM_NUM_RUN) の初期化を行う
//
void DAT_PartsDeviceInit( 
	LPVOID pHandle )			// 部品ハンドル
{
	PPANEL_DATE_RUN		pData;

	pData = (PPANEL_DATE_RUN)IPSSGetMyData( pHandle );

	// 背景色指定アドレス
	IPSSDeviceAdrCopy2NumDefault( pHandle,
								  &pData->numrColor, &pData->addrColor );

	// フリッカータイミング
	IPSSDeviceAdrCopy2NumDefault( pHandle,
								  &pData->numrBlink, &pData->addrBlink );

	// 制御：入力用
	IPSSDeviceAdrCopy2NumDefault( pHandle,
								  &pData->numrCtrlInput, &pData->addressCtrlInput );

	// 制御：表示用
	IPSSDeviceAdrCopy2NumDefault( pHandle,
								  &pData->numrCtrlDisp, &pData->addressCtrlDisp );

	// 制御：入力／表示全体
	IPSSDeviceAdrCopy2NumDefault( pHandle,
								  &pData->numrCtrlAll, &pData->addrCtrlAll );

	// アドレス値で凹凸する
	if(pData->bOnOff){	// 2000.2.21
		IPSSDeviceAdrCopy2NumDefault( pHandle,
								  &pData->numrOnOff, &pData->addrOnOff );
	}
}

//////////////////////////////////////////////////////////////////////////////
//
// 分類		:	ラン（日付表示）
//
// 機能		:	ローカルデバイス登録
//
// 返り値	:	なし
//
// 機能説明	:	部品内の全デバイスのローカル登録処理
//				通信アドレス構造体(ADDRESS_NUMM)とモニタ値格納構造体
//				(NUM_NUM_RUN) の初期化を行う
//
void DAT_PartsLocalInit( 
	LPVOID pHandle )			// 部品ハンドル
{
	PPANEL_DATE_RUN		pData;

	pData = (PPANEL_DATE_RUN)IPSSGetMyData( pHandle );

	// 背景色指定アドレス
	IPSSDeviceAdr2Local( pHandle,
						 &pData->numrColor, &pData->addrColor, CHECK_CHANNEL );

	// フリッカータイミング
	IPSSDeviceAdr2Local( pHandle,
						 &pData->numrBlink, &pData->addrBlink, CHECK_BOOL );

	// 制御：入力用
	IPSSDeviceAdr2Local( pHandle,
						 &pData->numrCtrlInput, &pData->addressCtrlInput, CHECK_BOOL );

	// 制御：表示用
	IPSSDeviceAdr2Local( pHandle,
						 &pData->numrCtrlDisp, &pData->addressCtrlDisp, CHECK_BOOL );

	// 制御：入力／表示全体
	IPSSDeviceAdr2Local( pHandle,
						 &pData->numrCtrlAll, &pData->addrCtrlAll, CHECK_BOOL );

	// アドレス値で凹凸する
	if(pData->bOnOff){	// 2000.2.21
		IPSSDeviceAdr2Local( pHandle,
						 &pData->numrOnOff, &pData->addrOnOff, CHECK_BOOL );
	}

	/* NSV5:B接対応(間接指定ではない時はA接扱い) */
	if( pData->addressCtrlInput.nType < TYPE_LOCAL ){
		pData->nIndirectInput = 0;
	}
	if( pData->addressCtrlDisp.nType < TYPE_LOCAL ){
		pData->nIndirectDisp = 0;
	}

}

//////////////////////////////////////////////////////////////////////////////
//
// 分類		:	ラン（日付表示）
//
// 機能		:	デバイスモニタ値取得
//
// 返り値	:	正常   : 0
//				異常   : その他
//
// 機能説明	:	通信アドレス構造体が指定するアドレスのモニタ値を
//				取得する
//
long DAT_PartsDataGet( 
	LPVOID pHandle )			// 部品ハンドル
{
	PPANEL_DATE_RUN		pData;
	long				nret = 0;
	short nBlink,nTemp1,nTemp2,nTemp3,nTemp4;
	SYSTEMTIME stNow;


	pData = (PPANEL_DATE_RUN)IPSSGetMyData( pHandle );
	pData->bDrawInside = 0;

	pData->nLangNo = IPSSGetCurrentLanguage( pHandle );
	// 背景色指定アドレス
	nret = IPSSSetNumrData( pHandle, &pData->addrColor,
							&pData->numrColor, TYPE_NON );

	nTemp4 = (nret)? 1:0;
	if(pData->nBlink > 0){		// 2000.2.11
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
			nTemp4 = 1;
		}
	}

	// 制御：入力用
	nret |= IPSSSetNumrData( pHandle,  &pData->addressCtrlInput,
							 &pData->numrCtrlInput, TYPE_NON );

	// 制御：表示用
	// NSV5:制御フラグＢ接対応
	nTemp1 = IPSSIsCtrlFlag(&pData->numrCtrlDisp,pData->nIndirectDisp);
	nret |= IPSSSetNumrData( pHandle, &pData->addressCtrlDisp,
							 &pData->numrCtrlDisp, TYPE_NON );
	nTemp1 += IPSSIsCtrlFlag(&pData->numrCtrlDisp,pData->nIndirectDisp);

	// 制御：入力／表示全体
	nTemp2 = (pData->numrCtrlAll.data.wData & 0x1);
	nret |= IPSSSetNumrData( pHandle,  &pData->addrCtrlAll,
							 &pData->numrCtrlAll, TYPE_NON );
	nTemp2 += (pData->numrCtrlAll.data.wData & 0x1);

	// アドレス値で凹凸する
	if(pData->bOnOff){	// 2000.2.21
		nTemp3 = (pData->numrOnOff.data.wData & 0x1);
		nret |= IPSSSetNumrData( pHandle,  &pData->addrOnOff,
							 &pData->numrOnOff, TYPE_NON );
		nTemp3 += (pData->numrOnOff.data.wData & 0x1);
	} else {
		nTemp3 = 0;
	}
// Y.Tsuji 95対応 >>
	if(pData->szLibName[0]){
		IPSSSetMyExUsrData( pHandle, pData->dwUserDataSize, pData->pvUserData );
		nret |= IPSSCallUserDllFunc(pHandle,IPPI_DLL_SETDATA,(LPTSTR)pData->szLibName,0);
    }
// << Y.Tsuji 95対応
    
	// 時刻変更ﾁｪｯｸ
	GetLocalTime( &stNow );
	if( pData->stDisp.wYear != stNow.wYear || pData->stDisp.wMonth != stNow.wMonth || pData->stDisp.wDay != stNow.wDay )
		nret |= 1;

	// 変化有無の設定
	if( nret != 0 && nTemp1 != 0 && nTemp2 != 0 )
		pData->bReDraw = (BOOL)nret;

	if( nTemp1 == 2 && nTemp2 ==2 && nTemp3 != 1 && nTemp4 != 1 && !pData->bOnOff)	// 2000.2.11
		pData->bDrawInside = 1;

	return( 0 );
}

