//	@(h) OnOffRun.cpp

// @(s) 
//		ON/OFFﾎﾞﾀﾝ部品のﾒﾝﾊﾞ関数群
//		本ファイルはINTAPANEL RUNの
//		ON/OFFﾎﾞﾀﾝ部品に関する関数群を集めたものである。
//

// 修正履歴: 02/07/29 Ishihara 圧縮画面ﾌｧｲﾙ展開処理改良(Comp_Fread.hを追加)
//#define _FUNCNORM

#include "partscommoninclude.h"
#include "StructOnOffBtn.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

/*
#ifdef _PARTSRUNDEF_H_
#include "onoffrun.h"
#endif //_PARTSRUNDEF_H_
*/
//////////////////////////////////////////////////////////////////////////////////
//	●ラン全般に関する関数	
#ifdef _LINUX
BOOL InitParts( void* pHandle, int wParam, void* lParam, void* pResult);
BOOL QuitParts( void* pHandle, int wParam, void* lParam, void* pResult);
BOOL SetDeviceDefault( void* pHandle, int wParam, void* lParam,	void* pResult);
BOOL SetDeviceLocal( void* pHandle, int wParam, void* lParam, void* pResult);
BOOL SetDeviceData(	void* pHandle, int wParam, void* lParam, void* pResult);
#endif //_LINUX
//////////////////////////////////////////////////////////////////////////////////
static long vFread(void* pHandle,FILE* fp,void* pSrc);	//部品データロード
static void* vNewParts(void* pHandle);	//部品データエリア確保
static BOOL SetCaption1Str(PPANEL_CAPTION1 pnlcaption1,TCHAR *pString);	//文字列をPANEL_CAPTION1構造体へセット(文字列長も)
#ifdef CPU_BIGEND
void IPSSChgEndianCap1( PANEL_CAPTION1 *Cap1 );
#endif

//
// 分類		:	ラン全般
//
// 機能		:	ランからの部品生成要求
//
// 返り値	:	確保したメモリのポインタアドレス
//				確保に失敗した場合NULLを返す
//
// 機能説明	:	ランでデータ作成の目的で呼ばれる関数
//				部品データを格納するためのメモリエリアを確保する。
//				確保したメモリエリアのポインタは、ランにリターン値として通知する。
//
// 作成日	:	'99.02.01
//
// 作成者	:	有吉 健一
//				曽田 智敬（RUN用へ変更）			
//
#ifdef _LINUX
void* PB_IPPINewParts(
#else
void* IPPINewParts(
#endif
			void* pHandle)	//(o)部品ハンドル
{
	void* pMem;
	PPANEL_BUTTON1_RUN pDat;

	pMem = vNewParts(pHandle);	//部品データエリア確保
/*KIMURA 2000/10/26 メモリ不足対応 start*/
	if( pMem == NULL ) goto MEMORY_ERR;
	pDat = (PPANEL_BUTTON1_RUN)pMem;
	pDat->nFontNum = (short *)calloc(IPSSGetLanguageNum(pHandle)*2,sizeof(short));	// 2000.2.26 On/Off銘板用
	if( pDat->nFontNum == NULL ) goto MEMORY_ERR;

	return(pMem);
MEMORY_ERR:
	if( pMem ){
		if ( ((PPANEL_BUTTON1_RUN)pMem)->pCaption ) free( ((PPANEL_BUTTON1_RUN)pMem)->pCaption );
		if ( ((PPANEL_BUTTON1_RUN)pMem)->pCaptionOn ) free( ((PPANEL_BUTTON1_RUN)pMem)->pCaptionOn );
		if ( ((PPANEL_BUTTON1_RUN)pMem)->pImageFile ) free( ((PPANEL_BUTTON1_RUN)pMem)->pImageFile );

		if ( pDat->nFontNum ) free( pDat->nFontNum );
		free( pMem );
	}
	return(NULL);
/*KIMURA 2000/10/26 メモリ不足対応 end*/
}

//////////////////////////////////////////////////////////////////////////////
/**
* PB_IPPIDeletePartsの説明\n
*   画面クローズ(切替)時にONOFFボタン部品のデータを削除するために呼ばれる関数\n
*   確保した部品データエリアを解放する\n
*   NSV5：Windowsﾌｫﾝﾄ用BMPﾃﾞｰﾀの解放処理を追加
*
* @param void			*pHandle	I:部品ハンドル
*
* @return	なし\n
*
* @see	PNLDeleteDllPartsData, PNLLoadDllPartsData(読込み失敗時)
* @todo 1.	2007.01.17 [NSV700] 拡張情報追加 \n
*/
#ifdef _LINUX
void PB_IPPIDeleteParts(
#else
void IPPIDeleteParts(
#endif
			void* pHandle)	//(i)部品ハンドル
{
	void* pMem;
	int lang,i,j;
	PPANEL_BUTTON1_RUN pDat;

	pMem = IPSSGetMyData(pHandle);
	if(pMem != NULL)
	{
		lang = IPSSGetLanguageNum(pHandle);
		pDat = (PPANEL_BUTTON1_RUN)pMem;

		//銘板エリアを言語数分開放する(OFF表示用)
		if(pDat->pCaption != NULL)
		{
			for(i = 0;i < lang;i++)
			{
				if(pDat->pCaption[i].nStrlen > 0 && pDat->pCaption[i].pszCaption != NULL)
					free(pDat->pCaption[i].pszCaption);
			}
			free(pDat->pCaption);
		}
		
		//銘板エリアを言語数分開放する(ON表示用)
		if(pDat->pCaptionOn != NULL)
		{
			for(i = 0;i < lang;i++)
			{
				if(pDat->pCaptionOn[i].nStrlen > 0 && pDat->pCaptionOn[i].pszCaption != NULL)
					free(pDat->pCaptionOn[i].pszCaption);
			}
			free(pDat->pCaptionOn);
		}
		if(pDat->szLibName[0] ){	// 拡張ＤＬＬが設定されている
			if(pDat->dwUserDataSize > 0 && pDat->pvUserData){
				free(pDat->pvUserData);
			}
		}
		if(pDat->nFontNum) free(pDat->nFontNum);
		for(i=0;i<2;i++){
			for(j=0;j<2;j++){
				if(pDat->dMacro[i][j].pBuf)
					free(pDat->dMacro[i][j].pBuf);
			}
		}
		if( pDat->pImageFile != NULL ){
			for( i = 0; i < pDat->wFileCount; i++ ){
				if( pDat->pImageFile[i].pszFileName != NULL )
					free( pDat->pImageFile[i].pszFileName );
			}
			free(pDat->pImageFile);
		}

#ifdef _LINUX /* NSV5:NS本体はここでBMPデータを解放する */
		if( pDat->pTTBitmap != NULL ){
			/* ループ数をalloc数に合わせる */
			for( i=0 ; i < pDat->nLang*(1+pDat->bCapChange) ; i++ ){
				IPSSFreeStrBmp( pDat->pTTBitmap[i] );
			}
			free( pDat->pTTBitmap );
		}
#endif /*_LINUX*/

		/* todo 1. 拡張情報有りの場合、拡張情報を破棄する */
		if( pDat->nOption && pDat->pOption ){
			free( pDat->pOption );
			pDat->pOption = NULL;
		}

		free(pMem);
	}
}

#ifdef _LINUX
BOOL PB_IPPIOnCommand(
#else
BOOL IPPIOnCommand(
#endif
	void* pHandle,	//(i)部品ハンドル
	int wParam,		//(i)メッセージ番号
	void* lParam,	//(i)メッセージのパラメータ格納エリア
	void* pResult)	//(o)結果格納エリア
{
	BOOL bFlag = 0;

	switch(wParam)
	{
	case IPPI_COMMAND_GET_PARTS_INFO :			//部品情報取得要求
#ifdef _LINUX
		_stprintf(((PIPPI_PARTSINFO)pResult)->pszBitMap,("ONOFF.BMP"));	//(o)DLLリソースに含まれるビットマップ名を返します。
																		//   (ビットマップは、32*32ドットのものとしてください)
		((PIPPI_PARTSINFO)pResult)->szVersion = 200;					//(o)部品バージョン
		_stprintf(((PIPPI_PARTSINFO)pResult)->szName,("ON/OFFﾎﾞﾀﾝ"));	//(o)部品の説明
#else /* _LINUX */
		_tcscpy(((PIPPI_PARTSINFO)pResult)->pszBitMap,_T("ONOFF.BMP"));	//(o)DLLリソースに含まれるビットマップ名を返します。
																		//   (ビットマップは、32*32ドットのものとしてください)
		((PIPPI_PARTSINFO)pResult)->szVersion = 200;					//(o)部品バージョン
		_tcscpy(((PIPPI_PARTSINFO)pResult)->szName,_T("ON/OFFﾎﾞﾀﾝ"));	//(o)部品の説明
#endif /* _LINUX */
		break;
	case IPPI_COMMAND_GET_PARTS_NAME :			//部品識別名称取得要求
#ifdef _LINUX
		_stprintf((TCHAR*)pResult,("PB"));
#else /* _LINUX */
		_tcscpy((TCHAR*)pResult,_T("PB"));
#endif /* _LINUX */
		break;
	case IPPI_COMMAND_READ_PARTS :				//部品データのファイル読込み要求
		{
		PPANEL_BUTTON1 pDat;
		pDat = (PPANEL_BUTTON1)IPSSGetMyData(pHandle);
		*((long*)pResult) = vFread(pHandle,(FILE*)lParam,pDat);	//部品データロード
		}
		break;
	case IPPI_COMMAND_INIT_PARTS :				//部品初期化要求
		bFlag = InitParts( pHandle, wParam, lParam, pResult);
		break;
	case IPPI_COMMAND_QUIT_PARTS :				//部品終了処理要求
		bFlag = QuitParts( pHandle, wParam, lParam, pResult);
		break;
	case IPPI_COMMAND_SET_DEVICE_DEFAULT :		//部品使用デバイス初期化処理要求
		bFlag = SetDeviceDefault( pHandle, wParam, lParam, pResult);
		break;
	case IPPI_COMMAND_SET_DEVICE_LOCAL :			//部品使用ローカルデバイス初期化処理要求
		bFlag = SetDeviceLocal( pHandle, wParam, lParam, pResult);
		break;
	case IPPI_COMMAND_SET_DEVICE_DATA :			//部品使用デバイスモニタ値取得処理
		bFlag = SetDeviceData( pHandle, wParam, lParam, pResult);
		break;
	case IPPI_COMMAND_GET_CAPTION :			//現在表示されている銘板文字列取得要求
		{
			PPANEL_BUTTON1_RUN pDat;
			PPANEL_CAPTION1 pCap,pCapw;
			WORD OnOff;
			pDat = (PPANEL_BUTTON1_RUN)IPSSGetMyData(pHandle);
			if(pDat->bCapChange){		// ON/OFF銘板切換あり
				if(pDat->addressCapSel.nType > TYPE_WORD){	// 銘板切り換え間接指定あり
					if (IPSSIsNumrSet(&pDat->numrCapSel))
						IPSSIsNumrData(&pDat->numrCapSel,&OnOff);
				} else {
					IPSSIsNumrData(&pDat->numrWrite,&OnOff);
				}
				pCap = (OnOff==0)? pDat->pCaption:pDat->pCaptionOn;
			} else {
				pCap = pDat->pCaption;		//OFFの銘板情報
			}
			pCapw = &pCap[IPSSGetCurrentLanguage(pHandle)];
			if(pCapw->nStrlen > 0)
				_tcscpy((TCHAR*)pResult,(TCHAR *)pCapw->pszCaption);
			else
#ifdef _LINUX
				_stprintf((TCHAR*)pResult,(""));
#else  /* _LINUX*/
				_tcscpy((TCHAR*)pResult,_T(""));
#endif  /* _LINUX*/
		}
		break;
	case IPPI_COMMAND_CHECK_MOMENTARY :	//[松下PDP対応] モーメンタリチェック要求 2005.04.26
		{
			PPANEL_BUTTON1_RUN pDat;			
			pDat = (PPANEL_BUTTON1_RUN)IPSSGetMyData(pHandle);
			if( pDat->nAction == BUTTON_ACTION_MOMENTARY ){				
				*((long*)pResult) = 1;
			}
		}
		break;
	default:
		bFlag = 1;
		break;
	}
	return(bFlag);
}

static void* vNewParts(void* pHandle)	//部品データエリア確保
{
	void* pMem;
	void* pCap;
	void* pCap2;
	int lang;
	
	pMem = malloc(sizeof(PANEL_BUTTON1_RUN));
/*KIMURA 2000/10/26 メモリ不足対応 start*/
	if( pMem == NULL ) goto MEMORY_ERR;
	memset(pMem,0,sizeof(PANEL_BUTTON1_RUN));
	
	//
	//(注)ビルダの言語数を正としてエリアを確保すること
	//
	lang = IPSSGetLanguageNum(pHandle);

	//銘板エリアを言語数分確保する(OFF表示用)
	pCap = malloc(sizeof(PANEL_CAPTION1) * lang);
	if( pCap == NULL ) goto MEMORY_ERR;
	memset(pCap,0,sizeof(PANEL_CAPTION1) * lang);
	((PPANEL_BUTTON1_RUN)pMem)->pCaption = (PPANEL_CAPTION1)pCap;

	//銘板エリアを言語数分確保する(ON表示用)
	pCap2 = malloc(sizeof(PANEL_CAPTION1) * lang);
	if( pCap2 == NULL ) goto MEMORY_ERR;
	memset(pCap2,0,sizeof(PANEL_CAPTION1) * lang);
	((PPANEL_BUTTON1_RUN)pMem)->pCaptionOn = (PPANEL_CAPTION1)pCap2;

	//言語数を格納
	((PPANEL_BUTTON1_RUN)pMem)->nLang = lang;
	((PPANEL_BUTTON1_RUN)pMem)->wFileCount = BUTTON_COLORS;
	((PPANEL_BUTTON1_RUN)pMem)->pImageFile = (PPANEL_FILE)calloc(BUTTON_COLORS,sizeof(PANEL_FILE));
	if( ((PPANEL_BUTTON1_RUN)pMem)->pImageFile == NULL ) goto MEMORY_ERR;

	return(pMem);
MEMORY_ERR:
	if( pMem ){
		if ( pCap ) free( pCap );
		if ( pCap2 ) free( pCap2 );
		if ( ((PPANEL_BUTTON1_RUN)pMem)->pImageFile ) free( ((PPANEL_BUTTON1_RUN)pMem)->pImageFile );
		free( pMem );
	}
	return(NULL);
/*KIMURA 2000/10/26 メモリ不足対応 end*/
}

//////////////////////////////////////////////////////////////////////////////
/**
* vFreadの説明\n
*   画面読出し時にONOFFボタン部品のデータ読出しを行なうために呼ばれる関数\n
*   部品の基本情報はNewPartsで確保された領域に読み込む\n
*   文字列やマクロ等の付加情報はここで確保する\n
*   NSV5:Windowsﾌｫﾝﾄ指定時にBMPﾃﾞｰﾀ領域を確保して読出しを行なう\n
*
* @param void			*pHandle	I:部品ハンドル
* @param FILE			*fp			I:ファイルポインタ
* @param void			*pSrc		O:データ読込み先
*
* @return	-1:メモリ領域確保失敗、ユーザ関数取得異常、マクロ読み出し\n
*			-2:その他ファイル読み出し異常
*
* @see	PB_IPPIOnCommand
* @todo 1.	2007.01.17 [NSV700] 拡張情報追加 \n
*/
static long vFread(void* pHandle,FILE* fp,void* pSrc)	//部品データロード
{
	PPANEL_CAPTION1 pCapSrc;
	void *pCapSrc1, *pCapSrc2,*pFontNum,*pImgSrc;
	PPANEL_BUTTON1 pBuf;
	PPANEL_BUTTON1_RUN pBufD;
	int lang,i;
	TCHAR szBuffer[(STRING_MAX_CHAR+1)*2];
	char *s,*d;
#ifndef _UNICODE
	TCHAR szBuf[(STRING_MAX_CHAR+1)*2];
#endif
	short nBmpCnt;
	long lSize;

	ASSERT(pSrc != NULL);
	//銘板エリアのポインタを保存
	pCapSrc1 = (void*)((PPANEL_BUTTON1_RUN)pSrc)->pCaption;
	pCapSrc2 = (void*)((PPANEL_BUTTON1_RUN)pSrc)->pCaptionOn;
	pFontNum = (void*)((PPANEL_BUTTON1_RUN)pSrc)->nFontNum;
	pImgSrc = (void*)((PPANEL_BUTTON1_RUN)pSrc)->pImageFile;
	
	memset(pSrc,0,sizeof(PANEL_BUTTON1_RUN));
	//ワークへロードする
	pBuf = (PPANEL_BUTTON1)malloc(sizeof(PANEL_BUTTON1));
	if(pBuf == NULL) return(-1);	// error
#ifdef SH_4
	if(get_PANEL_BUTTON1(pBuf,fp) != 1){
#else
	if(IPSSfread(pBuf,sizeof(PANEL_BUTTON1),1,fp) != 1){
#endif
		free(pBuf);
		return -2;
	}
#ifdef CPU_BIGEND
	chg_PANEL_BUTTON1(pBuf);
#endif /* CPU_BIGEND */

	// BLD data -> RUN data
	pBufD = (PPANEL_BUTTON1_RUN)pSrc;
	s = (char *)pBuf;
	d = (char *)pBufD;
	for(;d < (char *)(&pBufD->numrWrite);)
		*d++ = *s++;
	s = (char *)(&pBuf->pCaptionOn);
	d = (char *)(&pBufD->pCaptionOn);
	for(;d < (char *)(&pBufD->numrCtrlParts);)
		*d++ = *s++;
	free(pBuf);

	/* todo 1. 拡張情報有りの場合、拡張情報を読み出す */
	WORD wVersion = IPSSGetVersionInfo( pHandle );
	if( wVersion >=0x0700 && ( ( PPANEL_BUTTON1_RUN )pSrc )->nOption ){
		PPANEL_BUTTON1_OPTION	pOption;
		pOption = ( PPANEL_BUTTON1_OPTION )calloc( 1, sizeof( PANEL_BUTTON1_OPTION ) );
		if( pOption == NULL ){ return -1; }		
#ifdef SH_4
		if( get_PANEL_BUTTON1_OPTION( pOption, fp ) != 1 ){
#else
		WORD wStructSize = 0;
		IPSSfread( &wStructSize, sizeof( WORD ), 1, fp ) != 1){
			free( pOption );
			return -2;
		}
		IPSSfseek( fp, -sizeof( WORD ), SEEK_CUR );
		if( IPSSfread( pOption, wStructSize, 1, fp ) != 1 ){
#endif /*SH_4*/
			free( pOption );
			return -2;
		}
#ifdef CPU_BIGEND
		chg_PANEL_BUTTON1_OPTION( ( void* )pOption );
#endif /* CPU_BIGEND */
		( ( PPANEL_BUTTON1_RUN )pSrc )->pOption = pOption;
	} else {
		( ( PPANEL_BUTTON1_RUN )pSrc )->nOption = 0;
		( ( PPANEL_BUTTON1_RUN )pSrc )->pOption = NULL;
	}

	lang = IPSSGetLanguageNum(pHandle);
	
	//銘板エリアをreadする(OFF表示用)
	pCapSrc = (PPANEL_CAPTION1)pCapSrc1;
	for(i = 0;i < lang;i++)
	{
		/* 言語数チェック追加 2001.11.21 T.Shimizu */
		if( i >= pBufD->nLang ){
			break;
		}
#ifdef SH_4
		if(get_PANEL_CAPTION1(&pCapSrc[i],fp) != 1) return -2;
#else /* SH_4 */
		if(IPSSfread(&pCapSrc[i],sizeof(PANEL_CAPTION1),1,fp) != 1) return -2;
#endif /* SH_4 */
#ifdef CPU_BIGEND
		IPSSChgEndianCap1( &pCapSrc[i] );
#endif /* CPU_BIGEND */
#ifndef _UNICODE
		TCHAR szBuffer2[STRING_MAX_CHAR+1];
		WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR*)pCapSrc[i].font.szFontName, -1, szBuffer2, sizeof(szBuffer2), NULL, NULL);
		_tcscpy(pCapSrc[i].font.szFontName,szBuffer2);
#endif
		if(pCapSrc[i].nStrlen > 0)
		{
			if(IPSSfread(szBuffer,(pCapSrc[i].nStrlen+1)*sizeof(WCHAR),1,fp) != 1) return -2;
#ifdef CPU_BIGEND
			for( short j=0 ; j<pCapSrc[i].nStrlen ; j++ ){
				IPSSChgEndian16( (short *)&szBuffer[j] );
			}
#endif /* CPU_BIGEND */
			
#ifndef _UNICODE
				WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR*)szBuffer,
										-1, szBuf, STRING_MAX_CHAR+1, NULL, NULL);
				_tcscpy( szBuffer, szBuf );
#endif
			pCapSrc[i].nStrlen = 0;
			pCapSrc[i].pszCaption = NULL;
			SetCaption1Str(&pCapSrc[i],szBuffer);	//文字列をPANEL_CAPTION1構造体へセット(文字列長も)
		}
	}
	if(((PPANEL_BUTTON1_RUN)pSrc)->bCapChange){
		//銘板エリアをreadする(ON表示用)
		pCapSrc = (PPANEL_CAPTION1)pCapSrc2;
		for(i = 0;i < lang;i++)
		{
			/* 言語数チェック追加 2001.11.21 T.Shimizu */
			if( i >= pBufD->nLang ){
				break;
			}
#ifdef SH_4
			if(get_PANEL_CAPTION1(&pCapSrc[i],fp) != 1) return -2;
#else /* SH_4 */
			if(IPSSfread(&pCapSrc[i],sizeof(PANEL_CAPTION1),1,fp) != 1) return -2;
#endif /* SH_4 */
#ifdef CPU_BIGEND
			IPSSChgEndianCap1( &pCapSrc[i] );
#endif /* CPU_BIGEND */
#ifndef _UNICODE
			TCHAR szBuffer2[STRING_MAX_CHAR+1];
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR*)pCapSrc[i].font.szFontName, -1, szBuffer2, sizeof(szBuffer2), NULL, NULL);
			_tcscpy(pCapSrc[i].font.szFontName,szBuffer2);
#endif
			if(pCapSrc[i].nStrlen > 0)
			{
				if(IPSSfread(szBuffer,(pCapSrc[i].nStrlen+1)*sizeof(WCHAR),1,fp) != 1) return -2;
#ifdef CPU_BIGEND
				for( short j=0 ; j<pCapSrc[i].nStrlen ; j++ ){
					IPSSChgEndian16( (short *)&szBuffer[j] );
				}
#endif /* CPU_BIGEND */
			
#ifndef _UNICODE
				WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR*)szBuffer,
										-1, szBuf, STRING_MAX_CHAR+1, NULL, NULL);
				_tcscpy( szBuffer, szBuf );
#endif
				pCapSrc[i].nStrlen = 0;
				pCapSrc[i].pszCaption = NULL;
				SetCaption1Str(&pCapSrc[i],szBuffer);	//文字列をPANEL_CAPTION1構造体へセット(文字列長も)
			}
		}
	}
	
	((PPANEL_BUTTON1_RUN)pSrc)->pCaption = (PPANEL_CAPTION1)pCapSrc1;
	((PPANEL_BUTTON1_RUN)pSrc)->pCaptionOn = (PPANEL_CAPTION1)pCapSrc2;
	((PPANEL_BUTTON1_RUN)pSrc)->nFontNum = (short *)pFontNum;
	((PPANEL_BUTTON1_RUN)pSrc)->pImageFile = (PPANEL_FILE)pImgSrc;
#ifndef _UNICODE
	WideCharToMultiByte(CP_ACP,WC_COMPOSITECHECK,(WCHAR*)((PPANEL_BUTTON1_RUN)pSrc)->szLibName,
						-1,szBuf,STRING_MAX_CHAR+1,NULL,NULL);
	_tcscpy(((PPANEL_BUTTON1_RUN)pSrc)->szLibName,szBuf);
#endif
	if(((PPANEL_BUTTON1_RUN)pSrc)->szLibName[0] ){	// 拡張ＤＬＬが設定されている
		// いくらメモリがいるのかを問い合わせる
		// alloc してread
		if(((PPANEL_BUTTON1_RUN)pSrc)->dwUserDataSize > 0){
			((PPANEL_BUTTON1_RUN)pSrc)->pvUserData = malloc(((PPANEL_BUTTON1_RUN)pSrc)->dwUserDataSize);
			if(((PPANEL_BUTTON1_RUN)pSrc)->pvUserData == NULL) return -2;	// no memory
			if(IPSSfread(((PPANEL_BUTTON1_RUN)pSrc)->pvUserData,((PPANEL_BUTTON1_RUN)pSrc)->dwUserDataSize,1,fp) != 1) return -1;
		}
	} else {
		((PPANEL_BUTTON1_RUN)pSrc)->dwUserDataSize = 0;
	}
	// Macro read
	int j;
	void *pMem;
	for(i=0;i<2;i++){
		for(j=0;j<2;j++){
			pMem = NULL;
			if(pBufD->dMacro[i][j].ulByteSize > 0){
				pMem = (void *)malloc(pBufD->dMacro[i][j].ulByteSize);
				if(pMem){
					if(IPSSfread(pMem,pBufD->dMacro[i][j].ulByteSize,1,fp) != 1) return -1;
					if(j==0){		// Text dataは不要
						free(pMem);
						pMem = NULL;
					}
#ifdef CPU_BIGEND
					else{
						chg_MACRO_OBJ( (long)pBufD->dMacro[i][j].ulByteSize, pMem );
					}
#endif
				} else {
					return -2;
				}
			}
			pBufD->dMacro[i][j].pBuf = pMem;
		}
	}

#ifndef _UNICODE
		WCHAR szSrc[(_MAX_PATH+1)*2];
		CHAR szDest[(_MAX_PATH+1)*2];
#endif
	// 画像ファイル読み出し
	for( i = 0; i < ((PPANEL_BUTTON1_RUN)pSrc)->wFileCount; i++ ){
#ifdef SH_4
		fread( &((PPANEL_BUTTON1_RUN)pSrc)->pImageFile[i],SZ_PANEL_FILE,1,fp );
#else /*SH_4*/
		fread( &((PPANEL_BUTTON1_RUN)pSrc)->pImageFile[i],sizeof(PANEL_FILE),1,fp );
#endif /*SH_4*/
#ifdef CPU_BIGEND
		IPSSChgEndian16( (short *)&((PPANEL_BUTTON1_RUN)pSrc)->pImageFile[i].nStrlen );
#endif /*CPU_BIGEND*/
		if( ((PPANEL_BUTTON1_RUN)pSrc)->pImageFile[i].nStrlen != 0 ){
#ifdef _UNICODE
			((PPANEL_BUTTON1_RUN)pSrc)->pImageFile[i].pszFileName = (WCHAR*)calloc( ((PPANEL_BUTTON1_RUN)pSrc)->pImageFile[i].nStrlen+1,sizeof(WCHAR));
			fread( ((PPANEL_BUTTON1_RUN)pSrc)->pImageFile[i].pszFileName,sizeof(WCHAR)*(((PPANEL_BUTTON1_RUN)pSrc)->pImageFile[i].nStrlen+1),1,fp );
#ifdef CPU_BIGEND
			for( j=0 ; j<((PPANEL_BUTTON1_RUN)pSrc)->pImageFile[i].nStrlen ; j++ ){
				IPSSChgEndian16( (short *)&((PPANEL_BUTTON1_RUN)pSrc)->pImageFile[i].pszFileName[j] );
			}
#endif /*CPU_BIGEND*/
#else
			fread( szSrc,sizeof(WCHAR)*(((PPANEL_BUTTON1_RUN)pSrc)->pImageFile[i].nStrlen+1),1,fp );
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR*)szSrc, -1, szDest, sizeof(szDest), NULL, NULL);
			((PPANEL_BUTTON1_RUN)pSrc)->pImageFile[i].nStrlen = _tcslen( szDest );
			((PPANEL_BUTTON1_RUN)pSrc)->pImageFile[i].pszFileName = (TCHAR*)calloc( ((PPANEL_BUTTON1_RUN)pSrc)->pImageFile[i].nStrlen+1,sizeof(TCHAR));
			_tcscpy( ((PPANEL_BUTTON1_RUN)pSrc)->pImageFile[i].pszFileName,szDest );
#endif
		}
	}

	/* NSV5:BMPデータ読出し */
	if( pBufD->nBmpData ){
#ifdef _LINUX /* 銘板数分ビットマップ保持ポインタを確保 */
		pBufD->pTTBitmap = (void **)malloc( pBufD->nLang * sizeof(void *) * (1+pBufD->bCapChange) );
		if( pBufD->pTTBitmap == NULL ){
			return( -1 );
		}
		memset( pBufD->pTTBitmap, 0x00, pBufD->nLang * sizeof(void *) * (1+pBufD->bCapChange) );
		/* ビットマップサイズ取得(各銘板共通) */
		IPSSfread( &lSize,sizeof(long),1,fp );
		IPSSChgEndian32( (long *)&lSize );
		pBufD->lSize = lSize;
#else /*_LINUX*/
		IPSSfread( &lSize,sizeof(long),1,fp );
#endif /*_LINUX*/
		if( lSize != 0 ){
			for( i = 0; i < pBufD->nLang; i++) {
				pCapSrc = (PPANEL_CAPTION1)pCapSrc1;
				if( !(pCapSrc[i].font.nFontPoint & 0x8000) &&
					 (pCapSrc[i].nStrlen > 0)              ){
					/* NS本体はBMPデータを読み出して保持する、テストランはSEEKする */
#ifdef _LINUX
					if( IPSSReadStrBmp( &pBufD->pTTBitmap[i*(1+pBufD->bCapChange)], lSize, fp, 1 ) <= 0 ){return(-2);}
#else /*_LINUX*/
					IPSSfseek( fp, lSize, SEEK_CUR );
#endif
				}
				if( pBufD->bCapChange ){	/* ON時銘版を別で指定した場合 */
					pCapSrc = (PPANEL_CAPTION1)pCapSrc2;
					if( !(pCapSrc[i].font.nFontPoint & 0x8000) &&
						 (pCapSrc[i].nStrlen > 0)              ){
						/* NS本体はBMPデータを読み出して保持する、テストランはSEEKする */
#ifdef _LINUX
						if( IPSSReadStrBmp( &pBufD->pTTBitmap[(i*2)+1], lSize, fp, 1 ) <= 0 ){return(-2);}
#else /*_LINUX*/
						IPSSfseek( fp, lSize, SEEK_CUR );
#endif
					}
				}
			}
		}
	}

	return 0;
}

static BOOL SetCaption1Str(PPANEL_CAPTION1 pnlcaption1,TCHAR *pString)	//文字列をPANEL_CAPTION1構造体へセット(文字列長も)
{
	_TCHAR *p;
	WORD wLen;

	wLen = (WORD)_tcslen(pString);
	if(wLen <= 0)
	{
		wLen = 0;
		p = NULL;
	}
	else
	{
		p = (_TCHAR *)malloc((wLen + 1) * sizeof(_TCHAR));
		if(p == NULL)
		{
			return(FALSE);
		}
		_tcscpy(p,pString);
	}

	ASSERT(pnlcaption1 != NULL);
	if(pnlcaption1->pszCaption != NULL)
		free(pnlcaption1->pszCaption);

	pnlcaption1->nStrlen = wLen;
	pnlcaption1->pszCaption = p;
	return(TRUE);
}
