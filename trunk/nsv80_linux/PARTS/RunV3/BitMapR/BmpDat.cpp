// @(h) BmpDat.cpp

// @(s) 
//		INTAPANEL_RUNのビットマップ表示部品処理
//		ランからのデータ関連要求の内部処理
//

// 作成     1999.02.11 (清水剛)

// 修正履歴: 99/02/11 新規
// 修正履歴: 00/10/17 KIMURA 黒い枠が付く
// 修正履歴: 00/12/01 NAKATA ﾘｽﾄのﾌｧｲﾙ名の最後の行に改行が入っていないとき表示できない不具合修正
// 修正履歴: 02/07/29 ISHIHARA 圧縮画面ﾌｧｲﾙ展開処理改良(Comp_Fread.hを追加)

#include "partscommoninclude.h"
#include "StructBmp.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

void GetFilePath( void *pHandle, WORD wData );
//////////////////////////////////////////////////////////////////////////////
//
// 分類		:	ラン（ビットマップ表示）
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
long BMP_PartsInfoSet( 
	LPVOID pHandle,			// 部品ハンドル
	FILE *fp )				// ファイルハンドル
{
	PPANEL_BMP_RUN		pData;
	PANEL_BMP			BldDat;
	long				lret;
	long				lSize;

#ifndef _UNICODE
	TCHAR szTemp[(MAX_COMMENT+1)*2];// Y.Tsuji 95対応
#endif

	// ファイルからビルダ設定情報取得
#ifdef SH_4
	lret = get_PANEL_BMP( &BldDat, fp );
#else
	lret = IPSSfread( &BldDat, sizeof(PANEL_BMP), 1, fp );
#endif
	if ( lret != 1 ) return( 1 );
#ifdef CPU_BIGEND
	chg_PANEL_BMP( (void *)&BldDat );
#endif /*CPU_BIGEND*/

	// ラン用領域を取得
	pData = (PPANEL_BMP_RUN)IPSSGetMyData( pHandle );

	// Ver1のビルダデータ部コピー
	long lSize1,lSize2;
	lSize1 = (long)((PCHAR)BldDat.szComment - (PCHAR)&BldDat);
	memcpy( pData, &BldDat, lSize1 );

	// Ver2以降のビルダデータ部コピー
#ifdef SH_4 /* 構造体パックのズレの補正が必要 */
	lSize = (PCHAR)&BldDat.addrBlink - (PCHAR)BldDat.szComment;
	memcpy( pData->szComment, BldDat.szComment, lSize );
	lSize = (PCHAR)BldDat.szFileName - (PCHAR)&BldDat.addrBlink;
	memcpy( &pData->addrBlink, &BldDat.addrBlink, lSize );
	// Ver3以降のビルダデータ部コピー
	lSize =  (PCHAR)&BldDat.addressFile - (PCHAR)BldDat.szFileName;
	memcpy( pData->szFileName, BldDat.szFileName, lSize );
	lSize = (long)sizeof(PANEL_BMP) - ((long)&BldDat.addressFile-(long)&BldDat);
	memcpy( &pData->addressFile, &BldDat.addressFile, lSize );
#else
	lSize2 = (PCHAR)BldDat.szFileName - (PCHAR)BldDat.szComment;
	memcpy( pData->szComment, BldDat.szComment, lSize2 );

	// Ver2以降のビルダデータ部コピー
	lSize = (long)sizeof(PANEL_BMP) - lSize1 - lSize2;
	memcpy( pData->szFileName, BldDat.szFileName, lSize );
#endif /*SH_4*/

// Y.Tsuji 95対応 >>
#ifndef _UNICODE
	// コメントの変換
	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR*)pData->szComment,
								-1, szTemp, MAX_COMMENT+1, NULL, NULL);
	_tcscpy((LPTSTR)pData->szComment, szTemp);
	// ビットマップ間接指定の変換
	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR*)pData->szFileName,
								-1, szTemp, 13+1, NULL, NULL);
	_tcscpy((LPTSTR)pData->szFileName, szTemp);
	// ユーザ拡張DLL名の変換
	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR*)pData->szLibName,
								-1, szTemp, BUTTON_LIBNAME_LENGTH+1, NULL, NULL);
	_tcscpy((LPTSTR)pData->szLibName, szTemp);
#endif
// << Y.Tsuji 95対応

	return( 0 );
}

//////////////////////////////////////////////////////////////////////////////
//
// 分類		:	ラン（ビットマップ表示）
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
long BMP_PartsDataInit( 
	LPVOID pHandle )			// 部品ハンドル
{
	int i,nLang;
	PPANEL_BMP_RUN		pData;

	pData = (PPANEL_BMP_RUN)IPSSGetMyData( pHandle );

	nLang = IPSSGetLanguageNum(pHandle);
	for( i = 0; i < nLang; i++ ){
		pData->nFontNum[i] = 0;
	}

	IPSSSetMyExUsrData( pHandle, pData->dwUserDataSize, pData->pvUserData );
	IPSSCallUserDllFunc(pHandle, IPPI_DLL_INIT, (TCHAR *)pData->szLibName, 0 );

	// フリッカ登録
	if ( pData->nBlink > 0 ){
		if(pData->addrBlink.nType<=TYPE_WORD)		// 00.10.21 K.Konomi 追加
			IPSSPartsStartFlicker( pHandle, pData->nBlink );
	}

	pData->bReDraw = 0;            //  再描画フラグ
    pData->bDelete = 0;            //  消去フラグ
    pData->bDisp = 0;            //  表示中フラグ
    pData->bOverlap	= 0;            //  自部品以外の重なり再描画
    pData->bBlinkOn	= 0;            //  再描画フラグ
	pData->pszDispFile = NULL;

	return( 0 );
}

//////////////////////////////////////////////////////////////////////////////
//
// 分類		:	ラン（ビットマップ表示）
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
long BMP_PartsDataQuit( 
	LPVOID pHandle )			// 部品ハンドル
{
	PPANEL_BMP_RUN		pData;

	pData = (PPANEL_BMP_RUN)IPSSGetMyData( pHandle );
	IPSSSetMyExUsrData( pHandle, pData->dwUserDataSize, pData->pvUserData );
	IPSSCallUserDllFunc(pHandle, IPPI_DLL_QUIT, (TCHAR *)pData->szLibName, 0 );

	// フリッカ登録解除
	if ( pData->nBlink > 0 ){
		IPSSPartsEndFlicker( pHandle );
	}
	if(	pData->pszDispFile ){
		free( pData->pszDispFile );
		pData->pszDispFile = NULL;
	}

	return( 0 );
}

//////////////////////////////////////////////////////////////////////////////
//
// 分類		:	ラン（ビットマップ表示）
//
// 機能		:	デバイス初期化処理
//
// 返り値	:	なし
//
// 機能説明	:	部品内の全デバイスの初期化処理
//				通信アドレス構造体(ADDRESS_NUMM)とモニタ値格納構造体
//				(NUM_NUM_RUN) の初期化を行う
//
void BMP_PartsDeviceInit( 
	LPVOID pHandle )			// 部品ハンドル
{
	PPANEL_BMP_RUN		pData;

	pData = (PPANEL_BMP_RUN)IPSSGetMyData( pHandle );

	// フリッカータイミング
	IPSSDeviceAdrCopy2NumDefault( pHandle,
								  &pData->numrBlink, &pData->addrBlink );

	// 制御：表示用
	IPSSDeviceAdrCopy2NumDefault( pHandle,
								  &pData->numrCtrlDisp, &pData->addressCtrlDisp );

	// アドレス値で凹凸する
	if(pData->bOnOff){		// 2000.2.18
		IPSSDeviceAdrCopy2NumDefault( pHandle,
								  &pData->numrOnOff, &pData->addrOnOff );
	}
	// ファイル参照用
	IPSSDeviceAdrCopy2NumDefault( pHandle,
								  &pData->numrFile, &pData->addressFile );
}

//////////////////////////////////////////////////////////////////////////////
//
// 分類		:	ラン（ビットマップ表示）
//
// 機能		:	ローカルデバイス登録
//
// 返り値	:	なし
//
// 機能説明	:	部品内の全デバイスのローカル登録処理
//				通信アドレス構造体(ADDRESS_NUMM)とモニタ値格納構造体
//				(NUM_NUM_RUN) の初期化を行う
//
void BMP_PartsLocalInit( 
	LPVOID pHandle )			// 部品ハンドル
{
	PPANEL_BMP_RUN		pData;

	pData = (PPANEL_BMP_RUN)IPSSGetMyData( pHandle );

	// フリッカータイミング
	IPSSDeviceAdr2Local( pHandle,
						 &pData->numrBlink, &pData->addrBlink, CHECK_BOOL );

	// 制御：表示用
	IPSSDeviceAdr2Local( pHandle,
						 &pData->numrCtrlDisp, &pData->addressCtrlDisp, CHECK_BOOL );

	// アドレス値で凹凸する
	if(pData->bOnOff){		// 2000.2.18
		IPSSDeviceAdr2Local( pHandle,
						 &pData->numrOnOff, &pData->addrOnOff, CHECK_BOOL );
	}
	// ファイル参照用
	IPSSDeviceAdr2Local( pHandle,
						 &pData->numrFile, &pData->addressFile, CHECK_CHANNEL );

	/* NSV5:B接対応(間接指定ではない時はA接扱い) */
	if( pData->addressCtrlDisp.nType < TYPE_LOCAL ){
		pData->nIndirectDisp = 0;
	}

}

//////////////////////////////////////////////////////////////////////////////
//
// 分類		:	ラン（ビットマップ表示）
//
// 機能		:	デバイスモニタ値取得
//
// 返り値	:	正常   : 0
//				異常   : その他
//
// 機能説明	:	通信アドレス構造体が指定するアドレスのモニタ値を
//				取得する
//
/**
* 通信アドレス構造体が指定するアドレスのモニタ値を取得する関数である。 \n
* @param	void *pHandle \n
*			I: 部品ハンドル\n
* @return	long 0:正常／その他:異常 \n
* @see		NONE \n
* @note		2004-04-26 NSV6 BCD／BIN対応 \n
*/
long BMP_PartsDataGet( 
	LPVOID pHandle )			// 部品ハンドル
{
	PPANEL_BMP_RUN		pData;
	long				nret = 0;
	long				nret2 = 0;
	short nTemp1=0;
	WORD wData;
	short				nBlink=0;

	pData = (PPANEL_BMP_RUN)IPSSGetMyData( pHandle );
	pData->nDrawInside = 0;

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
		}
	}

	// 制御：表示用
	// NSV5:制御フラグＢ接対応
	nTemp1 = IPSSIsCtrlFlag(&pData->numrCtrlDisp,pData->nIndirectDisp);
	nret |= IPSSSetNumrData( pHandle, &pData->addressCtrlDisp,
							 &pData->numrCtrlDisp, TYPE_NON );
	nTemp1 += IPSSIsCtrlFlag(&pData->numrCtrlDisp,pData->nIndirectDisp);

	// アドレス値で凹凸する
	if(pData->bOnOff){		// 2000.2.18
		nret |= IPSSSetNumrData( pHandle,  &pData->addrOnOff,
							 &pData->numrOnOff, TYPE_NON );
	}
	if(pData->szLibName[0]){
		IPSSSetMyExUsrData( pHandle, pData->dwUserDataSize, pData->pvUserData );
		nret |= IPSSCallUserDllFunc(pHandle,IPPI_DLL_SETDATA,(TCHAR *)pData->szLibName,0);
	}

	if( pData->nIndirectFile ){
		nret2 = IPSSSetNumrData( pHandle,  &pData->addressFile,
								 &pData->numrFile, TYPE_NON );
		nret |= nret2;
		if( nret2 ){
			IPSSIsNumrData( &pData->numrFile, (void*)&wData);

// 2004-04-27	$SWのBCD／バイナリ対応
			short sRet = IPSSCnvIndirectBcdBin(pHandle, TYPE_FILELINE, CNVTYPE_BCD2BIN, &wData);
			if(sRet != 0){

				GetFilePath( pHandle, wData );
			}
		}
	}

	// 変化有無の設定
	if( nret != 0 && nTemp1 != 0 )
		pData->bReDraw = (BOOL)nret;
/* かならず周辺枠も描画するよう修正 */
/* 裏に描いて表に転送するので枠も必要 */
	return( 0 );
}

/**
* 画像ファイルのパスを取得し、ファイル名を取得する関数です。
* @param	void *pHandle \n
*			I: 部品ハンドル\n
* @param	WORD wData \n
*			I: 部品ハンドル\n
*
* @return	long 0:正常／その他:異常 \n
*
* @see		NONE \n
* @note		
*/
void GetFilePath( void *pHandle, WORD wData )
{
	TCHAR szLine[1025] = {0};
	char szFilePath[_MAX_PATH+1] = {0};
	FILE *fp = NULL;
	PPANEL_BMP_RUN pData = ( PPANEL_BMP_RUN )IPSSGetMyData( pHandle );
	WORD wHeader = 0;

	if( wData == 0 ){
		if( pData->nClear ){
			if( pData->pszDispFile ){
				free( pData->pszDispFile );
				pData->pszDispFile = NULL;
			}
		}
		return;
	}

#ifdef _LINUX
	{
		char szTemp[_MAX_PATH] = {0};
	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR*)pData->szFileName,
						-1, szTemp, FONT_NAME_LENGTH+1, NULL, NULL);
		sprintf( szFilePath, "%s", FromPathCheck( szTemp, -1 ) );
	}
#else
	_stprintf( szFilePath,TEXT("%s\\%s"),IPSSGetProjectPath( pHandle ),pData->szFileName );
#endif
	
#ifdef _WIN32_WCE
	fp = wfopen( szFilePath, TEXT("rb") );
#else
#ifdef _LINUX
		fp = fopen( szFilePath, "rb" );
#else /* _LINUX */
	fp = _tfopen( szFilePath, TEXT("rb") );
#endif /* _LINUX */
#endif
	if(fp == NULL){
		if( pData->pszDispFile ){
			free( pData->pszDispFile );
			pData->pszDispFile = NULL;
		}
		return;
	}
	if( fread( &wHeader,sizeof(WORD),1,fp ) != 1 ){
		fclose(fp);
		if( pData->pszDispFile ){
			free( pData->pszDispFile );
			pData->pszDispFile = NULL;
		}
		return;
	}
	fclose(fp);
#ifdef _WIN32_WCE
	fp = wfopen( szFilePath, TEXT("rt") );
#else
#ifdef _LINUX
		fp = fopen( szFilePath, "r" );
#else /*_LINUX*/
	fp = _tfopen( szFilePath, TEXT("rt") );
#endif /*_LINUX*/
#endif
	if( fp == NULL ){
		if( pData->pszDispFile ){
			free( pData->pszDispFile );
			pData->pszDispFile = NULL;
		}
		return;
	}
#ifndef _LINUX /* OS-9ではUnicodeファイル読み込みgets現状未対応 */
	if(wHeader == 0xfeff){	// unicode file
#ifndef _UNICODE
		// not supported
		if( pData->pszDispFile ){
			free( pData->pszDispFile );
			pData->pszDispFile = NULL;
		}
		return;
#endif
#ifdef _UNICODE
		while( fgetws( szLine, 1024, fp ) != NULL ){
			wData--;
			szLine[_tcslen(szLine)-2] = 0;
			if( wData == 0 ) break;
		}
		fclose(fp);
		if( wData != 0 ) return;
#endif
	} else {
#else  /*!_LINUX*/
	{
#endif /*!_LINUX*/

		char szLinec[1025] = {0};
		while( fgets( szLinec, 1024, fp ) != NULL ){
			wData--;
#ifdef _LINUX
/* 0x0Dの次の0x0Aが先頭に入る場合があるのでその時は補正 2002.04.08 T.Shimizu */
			szLinec[1024] = 0;
			if ( szLinec[0]==0x0A ){
				memmove( &szLinec[0], &szLinec[1], strlen(szLinec) );
			}
			szLinec[strlen(szLinec)] = 0;
			if ( szLinec[(strlen(szLinec)-1)] < 0x20 )
#endif
			szLinec[strlen(szLinec)-1] = 0;
			if( wData == 0 ) break;
		}
		fclose(fp);
		if( wData != 0 ) return;
#ifdef _UNICODE
		MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, (char*)szLinec,-1,(WCHAR*) szLine, 1024);
#else
		_tcscpy(szLine,szLinec);
#endif
	}
	if( pData->pszDispFile ){
		free( pData->pszDispFile );
		pData->pszDispFile = NULL;
	}
	pData->pszDispFile = (TCHAR*)calloc( _tcslen(szLine)+1, sizeof(TCHAR));
	if( pData->pszDispFile == NULL ) return;
	_tcscpy( pData->pszDispFile, szLine );
}
