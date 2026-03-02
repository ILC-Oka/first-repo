// @(h) BitLampRun.cpp

// @(s) 
//		ビットランプ部品のメンバ関数群
//		本ファイルはINTAPANEL RUNの
//		メンバ部品に関する関数群を集めたものである。
//

// 修正履歴: 02/07/29 ISHIHARA 圧縮画面ﾌｧｲﾙ展開処理改良(Comp_Fread.hを追加)

#include "partscommoninclude.h"
#include "_BitLamp.h"
#include "BitLampRun.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

//////////////////////////////////////////////////////////////////////////////////
//	●ラン全般に関する関数													//
//////////////////////////////////////////////////////////////////////////////////
static long vFread(void* pHandle,FILE* fp,void* pSrc);	//部品データロード
static void* vNewParts(void* pHandle);	//部品データエリア確保
static BOOL SetCaption1Str(PPANEL_CAPTION1 pnlcaption1,TCHAR *pString);
#ifdef CPU_BIGEND
void IPSSChgEndianCap1( PANEL_CAPTION1 *Cap1 );
#endif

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
	
	if(pnlcaption1->pszCaption != NULL)
		free(pnlcaption1->pszCaption);

	pnlcaption1->nStrlen = wLen;
	pnlcaption1->pszCaption = p;
	return(TRUE);
}

//////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////
/**
* PL_IPPINewPartsの説明\n
*   ランでデータ作成の目的で呼ばれる関数\n
*   部品データを格納するためのメモリエリアを確保する\n
*   確保したメモリエリアのポインタは、ランにリターン値として通知する\n
*
* @param void			*pHandle	I:部品ハンドル
*
* @return	なし\n
*
*/
#ifdef _LINUX
void* PL_IPPINewParts(void* pHandle)	//(o)部品ハンドル
#else
void* IPPINewParts(void* pHandle)	//(o)部品ハンドル
#endif
{
	void* pMem;
	PPANEL_LAMP_BIT_RUN pDat;

	pMem = vNewParts(pHandle);	//部品データエリア確保
/*KIMURA 2000/10/26 メモリ不足対応 start*/
	if( pMem == NULL ) goto MEMORY_ERR;
	pDat = (PPANEL_LAMP_BIT_RUN)pMem;
	pDat->nFontNum = (short *)calloc(IPSSGetLanguageNum(pHandle),sizeof(short));
	if( pDat->nFontNum == NULL ) goto MEMORY_ERR;
	return(pMem);
MEMORY_ERR:
	if( pMem ){
		if ( ((PPANEL_LAMP_BIT_RUN)pMem)->pCaption ){ free( ((PPANEL_LAMP_BIT_RUN)pMem)->pCaption ); }
		if ( ((PPANEL_LAMP_BIT_RUN)pMem)->pCaptionOn ){ free( ((PPANEL_LAMP_BIT_RUN)pMem)->pCaptionOn ); }
		if ( ((PPANEL_LAMP_BIT_RUN)pMem)->pImageFile ){ free( ((PPANEL_LAMP_BIT_RUN)pMem)->pImageFile ); }
		if ( pDat->nFontNum ){ free( pDat->nFontNum ); }
		free( pMem );
	}
	return(NULL);
/*KIMURA 2000/10/26 メモリ不足対応 end*/
}

//////////////////////////////////////////////////////////////////////////////
/**
* PL_IPPIDeletePartsの説明\n
*   画面クローズ(切替)によりビットランプ部品のデータ削除のために呼ばれる関数\n
*   確保した部品データエリアを解放する\n
*
* @param void			*pHandle	I:部品ハンドル
*
* @return	なし\n
*
* @see	PNLDeleteDllPartsData, PNLLoadDllPartsData(読込み失敗時)
*
* @note NSV50:Windowsﾌｫﾝﾄ用BMPﾃﾞｰﾀの解放処理を追加
* @note NSV62:ON時銘板の解放処理追加
* @todo 1. NSV6.1: YKK対応拡張情報開放処理追加
*/
#ifdef _LINUX
void PL_IPPIDeleteParts(void* pHandle)	//(i)部品ハンドル
#else
void IPPIDeleteParts(void* pHandle)	//(i)部品ハンドル
#endif
{
	void* pMem;
	INT i,j;
	short nCnt;
	PPANEL_LAMP_BIT_RUN pDat;

	pMem = IPSSGetMyData(pHandle);

	if(pMem != NULL)
	{
		
		WORD lang = IPSSGetLanguageNum(pHandle);
		pDat = (PPANEL_LAMP_BIT_RUN)pMem;

		//銘板エリアフリー
		if(pDat->pCaption != NULL)
		{
			for( i=0;i<lang;i++ ) 
			{
				if(pDat->pCaption[i].nStrlen > 0 && pDat->pCaption[i].pszCaption != NULL)
				{
					free(pDat->pCaption[i].pszCaption);
				}
			}
			free(pDat->pCaption);
		}

		/* NSV62:ON時銘板エリアフリー */
		if(pDat->pCaptionOn != NULL){
			for( i=0;i<lang;i++ ){
				if( (pDat->pCaptionOn[i].nStrlen > 0) &&
					(pDat->pCaptionOn[i].pszCaption != NULL) ){
					free(pDat->pCaptionOn[i].pszCaption);
				}
			}
			free(pDat->pCaptionOn);
		}

		if(pDat->szLibName[0] ){	// 拡張ＤＬＬが設定されている
			if(pDat->dwUserDataSize > 0 && pDat->pvUserData){
				free(pDat->pvUserData);
			}
		}
		if(pDat->nFontNum) free(pDat->nFontNum);

		for(i=0;i<1;i++){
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
		/* NSV62:ON時銘板のBMP領域も考慮して解放する */
		if( pDat->nOption && pDat->pOption->nCapChange){ nCnt = 2; }
		else										   { nCnt = 1; }
		if( pDat->pTTBitmap != NULL ){
			/* ループ数をalloc数に合わせる */
			for( i=0 ; i < pDat->nLang*nCnt ; i++ ){
				IPSSFreeStrBmp( pDat->pTTBitmap[i] );
			}
			free( pDat->pTTBitmap );
		}
#endif /*OS9000*/
		// todo 1. NSV6.1: 拡張情報開放
		if( pDat->nOption && pDat->pOption){
			free(pDat->pOption);
		}

		free(pMem);
	}
}

//////////////////////////////////////////////////////////////////////////////////
/**
* PL_IPPIOnCommandの説明\n
*   ランからの各種要求を受ける関数数\n
*   要求の種類は、wParamにメッセージ番号として格納され、\n
*   lParamにその詳細データを格納したポインタが格納される\n
*   aParamは、要求に対する結果を格納するエリアのポインタである\n
*
* @param void			*pHandle	I:部品ハンドル\n
* @param int			wParam		I:メッセージ番号\n
* @param void			*lParam		I:メッセージのパラメータ格納エリア\n
* @param void			*pResult	I:結果格納エリア\n
*
* @return		0:要求を処理した
*				1:要求を処理できない
*/
#ifdef _LINUX
BOOL PL_IPPIOnCommand(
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
		_stprintf(((PIPPI_PARTSINFO)pResult)->pszBitMap,("bitmap2.bmp"));	//(o)DLLリソースに含まれるビットマップ名を返します。
		((PIPPI_PARTSINFO)pResult)->szVersion = 200;						//(o)部品バージョン
		_stprintf(((PIPPI_PARTSINFO)pResult)->szName,("ﾋﾞｯﾄﾗﾝﾌﾟ"));			//(o)部品の説明
#else /* _LINUX*/
		_tcscpy(((PIPPI_PARTSINFO)pResult)->pszBitMap,_T("bitmap2.bmp"));	//(o)DLLリソースに含まれるビットマップ名を返します。
		((PIPPI_PARTSINFO)pResult)->szVersion = 200;						//(o)部品バージョン
		_tcscpy(((PIPPI_PARTSINFO)pResult)->szName,_T("ﾋﾞｯﾄﾗﾝﾌﾟ"));			//(o)部品の説明
#endif /* _LINUX*/
																			//   (ビットマップは、32*32ドットのものとしてください)
		break;
	case IPPI_COMMAND_GET_PARTS_NAME :			//部品識別名称取得要求
#ifdef _LINUX
		_stprintf((TCHAR*)pResult,("PL"));
#else /* _LINUX*/
		_tcscpy((TCHAR*)pResult,_T("PL"));
#endif /* _LINUX*/
		break;
	case IPPI_COMMAND_READ_PARTS :				//部品データのファイル読込み要求
		{
		
		PPANEL_LAMP_BIT_RUN pDat;
		pDat = (PPANEL_LAMP_BIT_RUN)IPSSGetMyData(pHandle);
		
		*((long*)pResult) = vFread(pHandle,(FILE*)lParam,pDat);	//部品データロード
		}
		break;
	case IPPI_COMMAND_INIT_PARTS :				//部品初期化要求
		bFlag = PL_InitParts( pHandle, wParam, lParam, pResult);
		break;
	case IPPI_COMMAND_QUIT_PARTS :				//部品終了処理要求
		bFlag = PL_QuitParts( pHandle, wParam, lParam, pResult);
		break;
	case IPPI_COMMAND_SET_DEVICE_DEFAULT :		//部品使用デバイス初期化処理要求
		bFlag = PL_SetDeviceDefault( pHandle, wParam, lParam, pResult);
		break;
	case IPPI_COMMAND_SET_DEVICE_LOCAL :		//部品使用ローカルデバイス初期化処理要求
		bFlag = PL_SetDeviceLocal( pHandle, wParam, lParam, pResult);
		break;
	case IPPI_COMMAND_SET_DEVICE_DATA :			//部品使用デバイスモニタ値取得処理
		bFlag = PL_SetDeviceData( pHandle, wParam, lParam, pResult);
		break;

	case IPPI_COMMAND_GET_CAPTION :			//現在表示されている銘板文字列取得要求
		{
			PPANEL_LAMP_BIT_RUN pDat;
			PPANEL_CAPTION1 pCap,pCapw;
			pDat = (PPANEL_LAMP_BIT_RUN)IPSSGetMyData(pHandle);
			pCap = pDat->pCaption;		//OFFの銘板情報
			pCapw = &pCap[IPSSGetCurrentLanguage(pHandle)];
			if(pCapw->nStrlen > 0)
				_tcscpy((TCHAR*)pResult,(TCHAR *)pCapw->pszCaption);
			else
#ifdef _LINUX
				_stprintf((TCHAR*)pResult,(""));
#else /* _LINUX */
				_tcscpy((TCHAR*)pResult,_T(""));
#endif /* _LINUX */
		}
		break;
	default:
		bFlag = 1;
		break;
	}

	return(bFlag);
}

//////////////////////////////////////////////////////////////////////////////
/**
* vNewPartsの説明\n
*   画面読出し時にビットランプ部品のデータ領域を確保する関数\n
*
* @param void			*pHandle	I:部品ハンドル
*
* @return	void*	!=NULL : 部品データのポインタ\n
*					==NULL : メモリ確保失敗
*
* @see	PL_IPPIOnCommand
*
* @note NSV62:ON時銘板の設定領域を追加
*/
static void* vNewParts(void* pHandle)	//部品データエリア確保
{
	void* pMem;
	void* pCap;
	void* pCap2;	/* NSV62:ON時銘板用 */
	int lang;

	pMem = malloc(sizeof(PANEL_LAMP_BIT_RUN));
/*KIMURA 2000/10/26 メモリ不足対応 start*/
	if( pMem == NULL ) goto MEMORY_ERR;
	memset(pMem,0,sizeof(PANEL_LAMP_BIT_RUN));
	
	//(注)ビルダの言語数を正としてエリアを確保すること
	
	//銘板エリアを言語数分確保する
	lang = IPSSGetLanguageNum(pHandle);
	pCap = malloc(sizeof(PANEL_CAPTION1) * lang);
	if( pCap == NULL ){ goto MEMORY_ERR; }
	memset(pCap,0,sizeof(PANEL_CAPTION1) * lang);
	((PPANEL_LAMP_BIT_RUN)pMem)->pCaption = (PPANEL_CAPTION1)pCap;

	// NSV62:銘板エリアを言語数分確保する(ON表示用)
	pCap2 = malloc(sizeof(PANEL_CAPTION1) * lang);
	if( pCap2 == NULL ){ goto MEMORY_ERR; }
	memset(pCap2,0,sizeof(PANEL_CAPTION1) * lang);
	((PPANEL_LAMP_BIT_RUN)pMem)->pCaptionOn = (PPANEL_CAPTION1)pCap2;

	((PPANEL_LAMP_BIT_RUN)pMem)->nLang = lang;
	((PPANEL_LAMP_BIT_RUN)pMem)->wFileCount = LAMP_COLORS;
	((PPANEL_LAMP_BIT_RUN)pMem)->pImageFile = (PPANEL_FILE)calloc(LAMP_COLORS,sizeof(PANEL_FILE));
	if( ((PPANEL_LAMP_BIT_RUN)pMem)->pImageFile == NULL ) goto MEMORY_ERR;

	return(pMem);
MEMORY_ERR:
	if( pMem ){
		if ( pCap ){ free( pCap ); }
		if ( pCap2 ){ free( pCap2 ); }
		if ( ((PPANEL_LAMP_BIT_RUN)pMem)->pImageFile ){ free( ((PPANEL_LAMP_BIT_RUN)pMem)->pImageFile ); }
		free( pMem );
	}
	return(NULL);
/*KIMURA 2000/10/26 メモリ不足対応 end*/
}

//////////////////////////////////////////////////////////////////////////////
/**
* vFreadの説明\n
*   画面読出し時にビットランプ部品のデータ読出しを行なうために呼ばれる関数\n
*   部品の基本情報はNewPartsで確保された領域に読み込む\n
*   文字列やマクロ等の付加情報はここで確保する\n
*
* @param void			*pHandle	I:部品ハンドル
* @param FILE			*fp			I:ファイルポインタ
* @param void			*pSrc		O:データ読込み先
*
* @return	-1:メモリ領域確保失敗、ユーザ関数取得異常、マクロ読み出し\n
*			-2:その他ファイル読み出し異常
*
* @see	PL_IPPIOnCommand
*
* @note NSV50:Windowsﾌｫﾝﾄ指定時にBMPﾃﾞｰﾀ領域を確保して読出しを行なう
* @note NSV62:ON時銘板の読み出し処理追加
* @todo 1. [NSV6.1]拡張情報が設定されている場合、拡張情報を読み出す
* @todo 2. 2006.02.23 [APT05-092] ｵﾌﾟｼｮﾝﾌﾗｸﾞがONでも領域がNULLの場合があるため対策する
*/
static long vFread(void* pHandle,FILE* fp,void* pSrc)	//部品データロード
{
	PPANEL_CAPTION1 pCapSrc;
	void *pCapSrc1,*pFontNum,*pImgSrc;
	void *pCapSrc2;							/* NSV62:ON時銘板 */
	short nCaptionOn;
	int lang,i;
	TCHAR szBuffer[(STRING_MAX_CHAR+1)*2];// K.Onishi 95対応
	PPANEL_LAMP_BIT pBuf;
	PPANEL_LAMP_BIT_RUN pBufD;
	char *s,*d;
// K.Onishi 95対応 >>
#ifndef _UNICODE
	TCHAR szBuf[(STRING_MAX_CHAR+1)*2];
	TCHAR szTemp[(MAX_COMMENT+1)*2];
#endif
// << K.Onishi 95対応
	long lSize;
	
	//銘板エリアのポインタを保存
	pCapSrc1 = (void*)((PPANEL_LAMP_BIT_RUN)pSrc)->pCaption;
	pCapSrc2 = (void*)((PPANEL_LAMP_BIT_RUN)pSrc)->pCaptionOn;	/* NSV62:ON時銘板 */
	pFontNum = (short*)((PPANEL_LAMP_BIT_RUN)pSrc)->nFontNum;
	pImgSrc = (void*)((PPANEL_LAMP_BIT_RUN)pSrc)->pImageFile;
	
	memset(pSrc,0,sizeof(PANEL_LAMP_BIT_RUN));
	
	LONG l=sizeof( PANEL_LAMP_BIT );

	//ワークへロードする
	pBuf = (PPANEL_LAMP_BIT)malloc(sizeof(PANEL_LAMP_BIT));
	if(pBuf == NULL) return(-1);	// error
	// todo 1. NSV6.1 OPTION情報ﾎﾟｲﾝﾀ分読出しｻｲｽﾞから引いておく
#ifdef SH_4
	if(get_PANEL_LAMP_BIT(pBuf,fp) != 1){
#else
        if(IPSSfread(pBuf,sizeof(PANEL_LAMP_BIT)-sizeof(PPANEL_LAMP_BIT_OPTION),1,fp) != 1){
#endif /*SH_4*/
		free(pBuf);
		return -2;
	}
#ifdef CPU_BIGEND
	chg_PANEL_LAMP_BIT( (void *)pBuf );
#endif /* CPU_BIGEND */

	// BLD data -> RUN data
	pBufD = (PPANEL_LAMP_BIT_RUN)pSrc;
	s = (char *)pBuf;
	d = (char *)pBufD;
	for(;d < (char *)(&pBufD->numrDisp);)
		*d++ = *s++;
	s = (char *)(&pBuf->addressColorOn);
	d = (char *)(&pBufD->addressColorOn);
	for(;d < (char *)(&pBufD->numrColorOn);)
		*d++ = *s++;
	s = (char *)(&pBuf->dMacro[0][0]);
	d = (char *)(&pBufD->dMacro[0][0]);
	for(;d < (char *)(&pBufD->nSpare1);)
		*d++ = *s++;


	free(pBuf);
	
	/// todo 1. NSV6.1: 拡張情報読出し
	/// todo 2. ﾊﾞｰｼﾞｮﾝが610以降のみ対応する
	WORD wVersion = IPSSGetVersionInfo( pHandle );
	if( wVersion>=0x610 && pBufD->nOption ){
		PPANEL_LAMP_BIT_OPTION	pOption;
		pOption = (PPANEL_LAMP_BIT_OPTION)malloc(sizeof(PANEL_LAMP_BIT_OPTION));
		if(pOption == NULL) { return(-1); }
		memset(pOption,0,sizeof(PANEL_LAMP_BIT_OPTION));
#ifdef SH_4
		if(get_PANEL_LAMP_BIT_OPTION(pOption,fp) != 1){
#else
		if(IPSSfread(pOption,sizeof(PANEL_LAMP_BIT_OPTION),1,fp) != 1){
#endif /*SH_4*/
			free(pOption);
			return -2;
		}
#ifdef CPU_BIGEND
		chg_PANEL_LAMP_BIT_OPTION( (void *)pOption );
#endif /* CPU_BIGEND */
		pBufD->pOption=pOption;
	} else {
		pBufD->nOption=0;
		pBufD->pOption=NULL;
	}
	
	lang = IPSSGetLanguageNum(pHandle);
	
	//銘板エリアをコピーする
	pCapSrc = (PPANEL_CAPTION1)pCapSrc1;
	for(i = 0;i < lang;i++)
	{
#ifdef SH_4
		if( get_PANEL_CAPTION1(&pCapSrc[i],fp) != 1) return -2;
#else
		if( IPSSfread(&pCapSrc[i],sizeof(PANEL_CAPTION1),1,fp) != 1) return -2;
#endif /*SH_4*/
#ifdef CPU_BIGEND
		IPSSChgEndianCap1( &pCapSrc[i] );
#endif /* CPU_BIGEND */
#ifndef _UNICODE
		WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR*)pCapSrc[i].font.szFontName, -1, szBuffer, sizeof(szBuffer), NULL, NULL);
		_tcscpy(pCapSrc[i].font.szFontName,szBuffer);
#endif
		if(pCapSrc[i].nStrlen > 0)
		{
//			if( IPSSfread(szBuffer,(pCapSrc[i].nStrlen+1)*sizeof(TCHAR),1,fp) != 1) return -2;
			if( IPSSfread(szBuffer,(pCapSrc[i].nStrlen+1)*sizeof(WCHAR),1,fp) != 1) return -2;
#ifdef CPU_BIGEND
			for( short j=0 ; j<pCapSrc[i].nStrlen ; j++ ){
				IPSSChgEndian16( (short *)&szBuffer[j] );
			}
#endif /* CPU_BIGEND */
// K.Onishi 95対応 >>
#ifndef _UNICODE
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR*)szBuffer,
									-1, szBuf, STRING_MAX_CHAR+1, NULL, NULL);
			_tcscpy( szBuffer, szBuf );
#endif
// << K.Onishi 95対応

			pCapSrc[i].nStrlen = 0;
			pCapSrc[i].pszCaption = NULL;
			SetCaption1Str(&pCapSrc[i],szBuffer);	//文字列をPANEL_CAPTION1構造体へセット(文字列長も)
		}
	}

	/* NSV62:ON時銘板設定情報を読み出す */
	if( pBufD->nOption && pBufD->pOption->nCapChange){
		nCaptionOn = 1;
		pCapSrc = (PPANEL_CAPTION1)pCapSrc2;
		for(i = 0;i < lang;i++){
			if( i >= pBufD->nLang ){	/* 言語数チェック */
				break;
			}
#ifdef SH_4
			if(get_PANEL_CAPTION1(&pCapSrc[i],fp) != 1){ return -2; }
#else /* SH_4 */
			if(IPSSfread(&pCapSrc[i],sizeof(PANEL_CAPTION1),1,fp) != 1){ return -2; }
#endif /* SH_4 */
#ifdef CPU_BIGEND
			IPSSChgEndianCap1( &pCapSrc[i] );
#endif /* CPU_BIGEND */
#ifndef _UNICODE
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR*)pCapSrc[i].font.szFontName, -1, szBuffer, sizeof(szBuffer), NULL, NULL);
			_tcscpy(pCapSrc[i].font.szFontName,szBuffer);
#endif
			if(pCapSrc[i].nStrlen > 0){
				if(IPSSfread(szBuffer,(pCapSrc[i].nStrlen+1)*sizeof(WCHAR),1,fp) != 1){ return -2; }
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
	}else{
		nCaptionOn = 0;
	}

// Y.Tsuji 95対応 >>
#ifndef _UNICODE
	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR*)((PPANEL_LAMP_BIT_RUN)pSrc)->szComment,
								-1, szTemp, MAX_COMMENT+1, NULL, NULL);
	_tcscpy((LPTSTR)((PPANEL_LAMP_BIT_RUN)pSrc)->szComment, szTemp);

	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR*)((PPANEL_LAMP_BIT_RUN)pSrc)->szLibName,
								-1, szTemp, BUTTON_LIBNAME_LENGTH+1, NULL, NULL);
	_tcscpy((LPTSTR)((PPANEL_LAMP_BIT_RUN)pSrc)->szLibName, szTemp);
#endif
// << Y.Tsuji 95対応

	((PPANEL_LAMP_BIT_RUN)pSrc)->pCaption = (PPANEL_CAPTION1)pCapSrc1;
	((PPANEL_LAMP_BIT_RUN)pSrc)->pCaptionOn = (PPANEL_CAPTION1)pCapSrc2;	/* NSV62:ON時銘板 */
	((PPANEL_LAMP_BIT_RUN)pSrc)->nFontNum = (short *)pFontNum;
	((PPANEL_LAMP_BIT_RUN)pSrc)->pImageFile = (PPANEL_FILE)pImgSrc;
	if(_tcslen((LPTSTR)((PPANEL_LAMP_BIT_RUN)pSrc)->szLibName) > 0 ){	// 拡張ＤＬＬが設定されている// Y.Tsuji 95対応
		if(((PPANEL_LAMP_BIT_RUN)pSrc)->dwUserDataSize > 0){
			((PPANEL_LAMP_BIT_RUN)pSrc)->pvUserData = malloc(((PPANEL_LAMP_BIT_RUN)pSrc)->dwUserDataSize);
			if(((PPANEL_LAMP_BIT_RUN)pSrc)->pvUserData == NULL) return -2;	// no memory
			if(IPSSfread(((PPANEL_LAMP_BIT_RUN)pSrc)->pvUserData,((PPANEL_LAMP_BIT_RUN)pSrc)->dwUserDataSize,1,fp) != 1) return -1;
		}
	} else {
		((PPANEL_LAMP_BIT_RUN)pSrc)->dwUserDataSize = 0;
	}

	// Macro read
	int j;
	void *pMem;
	for(i=0;i<1;i++){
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
#endif /* CPU_BIGEND */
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
#endif /* _UNICODE */
	for( i = 0; i < ((PPANEL_LAMP_BIT_RUN)pSrc)->wFileCount; i++ ){
#ifdef SH_4
		fread( &((PPANEL_LAMP_BIT_RUN)pSrc)->pImageFile[i],SZ_PANEL_FILE,1,fp );
#else /*SH_4*/
		fread( &((PPANEL_LAMP_BIT_RUN)pSrc)->pImageFile[i],sizeof(PANEL_FILE),1,fp );
#endif /*SH_4*/
#ifdef CPU_BIGEND
		IPSSChgEndian16( (short *)&((PPANEL_LAMP_BIT_RUN)pSrc)->pImageFile[i].nStrlen );
#endif /*CPU_BIGEND*/
		if( ((PPANEL_LAMP_BIT_RUN)pSrc)->pImageFile[i].nStrlen != 0 ){
#ifdef _UNICODE
			((PPANEL_LAMP_BIT_RUN)pSrc)->pImageFile[i].pszFileName = (WCHAR*)calloc( ((PPANEL_LAMP_BIT_RUN)pSrc)->pImageFile[i].nStrlen+1,sizeof(WCHAR));
			fread( ((PPANEL_LAMP_BIT_RUN)pSrc)->pImageFile[i].pszFileName,sizeof(WCHAR)*(((PPANEL_LAMP_BIT_RUN)pSrc)->pImageFile[i].nStrlen+1),1,fp );
#ifdef CPU_BIGEND
			for( j=0 ; j<((PPANEL_LAMP_BIT_RUN)pSrc)->pImageFile[i].nStrlen ; j++ ){
				IPSSChgEndian16( (short *)&((PPANEL_LAMP_BIT_RUN)pSrc)->pImageFile[i].pszFileName[j] );
			}
#endif /*CPU_BIGEND*/
#else /* _UNICODE */
			fread( szSrc,sizeof(WCHAR)*(((PPANEL_LAMP_BIT_RUN)pSrc)->pImageFile[i].nStrlen+1),1,fp );
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR*)szSrc, -1, szDest, sizeof(szDest), NULL, NULL);
			((PPANEL_LAMP_BIT_RUN)pSrc)->pImageFile[i].nStrlen = _tcslen( szDest );
			((PPANEL_LAMP_BIT_RUN)pSrc)->pImageFile[i].pszFileName = (TCHAR*)calloc( ((PPANEL_LAMP_BIT_RUN)pSrc)->pImageFile[i].nStrlen+1,sizeof(TCHAR));
			_tcscpy( ((PPANEL_LAMP_BIT_RUN)pSrc)->pImageFile[i].pszFileName,szDest );
#endif /* _UNICODE */
		}
	}

	/* NSV5 :BMPデータ読出し */
	/* NSV62:ON時/OFF時両方共読み出し */
	if( pBufD->nBmpData ){
		lSize = IPSSGetStrBmp( &pBufD->pTTBitmap, fp, pCapSrc1, pBufD->nLang, 1,
								nCaptionOn, pCapSrc2 );
		if( lSize < 0 ){
			return( -2 );
		} else {
			pBufD->lSize = lSize;
		}
	}

	return 0;
}

