// @(h) WordLampRun.cpp

// @(s) 
//		ワードランプ部品のメンバ関数群
//		本ファイルはINTAPANEL RUNの
//		メンバ部品に関する関数群を集めたものである。
//

// 修正履歴: 02/07/29 Ishihara 圧縮画面ﾌｧｲﾙ展開処理改良(Comp_Fread.hを追加)

#include "partscommoninclude.h"
#include "_WordLamp.h"
#include "WordLampRun.h"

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
	
	ASSERT(pnlcaption1 != NULL);
	if(pnlcaption1->pszCaption != NULL)
		free(pnlcaption1->pszCaption);

	pnlcaption1->nStrlen = wLen;
	pnlcaption1->pszCaption = p;
	return(TRUE);
}

//////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////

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
/* XXX */
#ifdef _LINUX
void* PLW_IPPINewParts(void* pHandle)	//(o)部品ハンドル
#else
void* IPPINewParts(void* pHandle)	//(o)部品ハンドル
#endif
{
	void* pMem;
	PPANEL_LAMP_WORD_RUN pDat;
	short lang;
	lang = IPSSGetLanguageNum(pHandle);

	pMem = vNewParts(pHandle);	//部品データエリア確保
/*KIMURA 2000/10/26 メモリ不足対応 start*/
	if( pMem == NULL ) goto MEMORY_ERR;
	pDat = (PPANEL_LAMP_WORD_RUN)pMem;
	pDat->nFontNum = (short *)calloc(IPSSGetLanguageNum(pHandle),sizeof(short));
	if( pDat->nFontNum == NULL ) goto MEMORY_ERR;
	/* NSV5:銘板保存ﾌｧｲﾙから取得した文字列保持用ポインタテーブル確保 */
	pDat->pszDisp = (_TCHAR**)calloc( lang,sizeof( _TCHAR*) );
	if( pDat->pszDisp == NULL ){ goto MEMORY_ERR; }
	return(pMem);
MEMORY_ERR:
	if( pMem ){
		if ( ((PPANEL_LAMP_WORD_RUN)pMem)->pCaption ) free( ((PPANEL_LAMP_WORD_RUN)pMem)->pCaption );
		if ( ((PPANEL_LAMP_WORD_RUN)pMem)->pImageFile ) free( ((PPANEL_LAMP_WORD_RUN)pMem)->pImageFile );

		if ( pDat->nFontNum ) free( pDat->nFontNum );
		free( pMem );
	}
	return(NULL);
/*KIMURA 2000/10/26 メモリ不足対応 end*/
}

//////////////////////////////////////////////////////////////////////////////
/**
* PLW_IPPIDeletePartsの説明\n
*   画面クローズ(切替)によりワードランプ部品のデータ削除のために呼ばれる関数\n
*   確保した部品データエリアを解放する\n
*   NSV5：Windowsﾌｫﾝﾄ用BMPﾃﾞｰﾀと表示文字列切替え用ﾃﾞｰﾀの解放処理を追加
*
* @param void			*pHandle	I:部品ハンドル
*
* @return	なし\n
*
* @see	PNLDeleteDllPartsData, PNLLoadDllPartsData(読込み失敗時)
* @todo 1.	2007.01.17 [NSV700] 拡張情報追加 \n
*/
#ifdef _LINUX
void PLW_IPPIDeleteParts(void* pHandle)	//(i)部品ハンドル
#else
void IPPIDeleteParts(void* pHandle)	//(i)部品ハンドル
#endif
{
	void* pMem;
	INT i,j;
	PPANEL_LAMP_WORD_RUN pDat;
	pMem = IPSSGetMyData(pHandle);

	if(pMem != NULL)
	{
		
		WORD lang = IPSSGetLanguageNum(pHandle);
		pDat = (PPANEL_LAMP_WORD_RUN)pMem;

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

		/* NSV5:銘板保存ﾌｧｲﾙから取得した文字列を解放する */
		if( pDat->pszDisp != NULL ){
			for( i = 0; i < lang ; i ++ ){
				if( pDat->pszDisp[i] != NULL ){
					free( pDat->pszDisp[i] );
				}
			}
			free( pDat->pszDisp );
		}

#ifdef _LINUX /* NSV5:NS本体はここでBMPデータを解放する */
		if( pDat->pTTBitmap != NULL ){
			/* ループ数をalloc数に合わせる */
			for( i=0 ; i < pDat->nLang ; i++ ){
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

//
// 分類		:	ラン全般
//
// 機能		:	ランからの各種要求
//
// 返り値	:	0:要求を処理した
//				1:要求を処理できない
//
// 機能説明	:	ランからの各種要求を受ける関数
//				要求の種類は、wParamにメッセージ番号として格納され、
//				lParamにその詳細データを格納したポインタが格納される。
//				aParamは、要求に対する結果を格納するエリアのポインタである。
//
// 作成日	:	'99.02.01
//
// 作成者	:	有吉 健一
//				大西 敬吾（RUN用へ変更）			
//
/* XXX */
#ifdef _LINUX
BOOL PLW_IPPIOnCommand(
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
																			//   (ビットマップは、32*32ドットのものとしてください)
		((PIPPI_PARTSINFO)pResult)->szVersion = 200;						//(o)部品バージョン
		_stprintf(((PIPPI_PARTSINFO)pResult)->szName,("ﾜｰﾄﾞﾗﾝﾌﾟ"));			//(o)部品の説明
#else /* _LINUX*/
		_tcscpy(((PIPPI_PARTSINFO)pResult)->pszBitMap,_T("bitmap2.bmp"));	//(o)DLLリソースに含まれるビットマップ名を返します。
																			//   (ビットマップは、32*32ドットのものとしてください)
		((PIPPI_PARTSINFO)pResult)->szVersion = 200;						//(o)部品バージョン
		_tcscpy(((PIPPI_PARTSINFO)pResult)->szName,_T("ﾜｰﾄﾞﾗﾝﾌﾟ"));			//(o)部品の説明
#endif /* _LINUX*/
		break;
	case IPPI_COMMAND_GET_PARTS_NAME :			//部品識別名称取得要求
#ifdef _LINUX
		_stprintf((TCHAR*)pResult,("PLW"));
#else /* _LINUX*/
		_tcscpy((TCHAR*)pResult,_T("PLW"));
#endif /* _LINUX*/
		break;
	case IPPI_COMMAND_READ_PARTS :				//部品データのファイル読込み要求
		{
		
		PPANEL_LAMP_WORD_RUN pDat;
		pDat = (PPANEL_LAMP_WORD_RUN)IPSSGetMyData(pHandle);
		
		*((long*)pResult) = vFread(pHandle,(FILE*)lParam,pDat);	//部品データロード
		}
		break;
	case IPPI_COMMAND_INIT_PARTS :				//部品初期化要求
		bFlag = PLW_InitParts( pHandle, wParam, lParam, pResult);
		break;
	case IPPI_COMMAND_QUIT_PARTS :				//部品終了処理要求
		bFlag = PLW_QuitParts( pHandle, wParam, lParam, pResult);
		break;
	case IPPI_COMMAND_SET_DEVICE_DEFAULT :		//部品使用デバイス初期化処理要求
		bFlag = PLW_SetDeviceDefault( pHandle, wParam, lParam, pResult);
		break;
	case IPPI_COMMAND_SET_DEVICE_LOCAL :		//部品使用ローカルデバイス初期化処理要求
		bFlag = PLW_SetDeviceLocal( pHandle, wParam, lParam, pResult);
		break;
	case IPPI_COMMAND_SET_DEVICE_DATA :			//部品使用デバイスモニタ値取得処理
		bFlag = PLW_SetDeviceData( pHandle, wParam, lParam, pResult);
		break;
	case IPPI_COMMAND_GET_CAPTION :			//現在表示されている銘板文字列取得要求
		{
			PPANEL_LAMP_WORD_RUN pDat;
			PPANEL_CAPTION1 pCap,pCapw;
			pDat = (PPANEL_LAMP_WORD_RUN)IPSSGetMyData(pHandle);
			pCap = pDat->pCaption;		//OFFの銘板情報
			pCapw = &pCap[IPSSGetCurrentLanguage(pHandle)];
			if(pCapw->nStrlen > 0)
				_tcscpy((TCHAR*)pResult,(TCHAR *)pCapw->pszCaption);
			else
#ifdef _LINUX
				_stprintf((TCHAR*)pResult,(""));
#else /*_LINUX*/
				_tcscpy((TCHAR*)pResult,_T(""));
#endif /*_LINUX*/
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
	int lang;

	pMem = malloc(sizeof(PANEL_LAMP_WORD_RUN));
/*KIMURA 2000/10/26 メモリ不足対応 start*/
	if( pMem == NULL ) goto MEMORY_ERR;
	memset(pMem,0,sizeof(PANEL_LAMP_WORD_RUN));
	
	//
	//(注)ビルダの言語数を正としてエリアを確保すること
	//
	
	//銘板エリアを言語数分確保する
	lang = IPSSGetLanguageNum(pHandle);
	pCap = malloc(sizeof(PANEL_CAPTION1) * lang);
	if( pCap == NULL ) goto MEMORY_ERR;
	memset(pCap,0,sizeof(PANEL_CAPTION1) * lang);
	((PPANEL_LAMP_WORD_RUN)pMem)->pCaption = (PPANEL_CAPTION1)pCap;

	((PPANEL_LAMP_WORD_RUN)pMem)->nLang = lang;
	((PPANEL_LAMP_WORD_RUN)pMem)->wFileCount = LAMP_COLORS;
	((PPANEL_LAMP_WORD_RUN)pMem)->pImageFile = (PPANEL_FILE)calloc(LAMP_COLORS,sizeof(PANEL_FILE));
	if( ((PPANEL_LAMP_WORD_RUN)pMem)->pImageFile == NULL ) goto MEMORY_ERR;

	return(pMem);
MEMORY_ERR:
	if( pMem ){
		if ( pCap ) free( pCap );
		if ( ((PPANEL_LAMP_WORD_RUN)pMem)->pImageFile ) free( ((PPANEL_LAMP_WORD_RUN)pMem)->pImageFile );
		free( pMem );
	}
	return(NULL);
/*KIMURA 2000/10/26 メモリ不足対応 end*/
}

/* XXX */
//////////////////////////////////////////////////////////////////////////////
/**
* vFreadの説明\n
*   画面読出し時にワードランプ部品のデータ読出しを行なうために呼ばれる関数\n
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
* @see	PLW_IPPIOnCommand
* @todo 1.	2007.01.17 [NSV700] 拡張情報追加 \n
*/
static long vFread(void* pHandle,FILE* fp,void* pSrc)	//部品データロード
{
	PPANEL_CAPTION1 pCapSrc;
	void *pCapSrc1,*pFontNum,*pImgSrc,*pDisp;
	int lang,i,j;
	TCHAR szBuffer[(STRING_MAX_CHAR+1)*2];
	PPANEL_LAMP_WORD pBuf;
	PPANEL_LAMP_WORD_RUN pBufD;
	char *s,*d;
#ifndef _UNICODE
	/* XXX */
	TCHAR szTemp[(MAX_COMMENT+1)*2];
	TCHAR szBuf[(STRING_MAX_CHAR+1)*2];
#endif
	long lSize;

	ASSERT(pSrc != NULL);

	//銘板エリアのポインタを保存
	pCapSrc1 = (void*)((PPANEL_LAMP_WORD_RUN)pSrc)->pCaption;
	pFontNum = (void*)((PPANEL_LAMP_WORD_RUN)pSrc)->nFontNum;
	pImgSrc = (void*)((PPANEL_LAMP_WORD_RUN)pSrc)->pImageFile;
	pDisp = (void*)((PPANEL_LAMP_WORD_RUN)pSrc)->pszDisp;		// NSV5
	
	memset(pSrc,0,sizeof(PANEL_LAMP_WORD_RUN));
	
	LONG l=sizeof( PANEL_LAMP_WORD );

	//ワークへロードする
	pBuf = (PPANEL_LAMP_WORD)malloc(sizeof(PANEL_LAMP_WORD));
	if(pBuf == NULL) return(-1);	// error
#ifdef SH_4
	if(get_PANEL_LAMP_WORD(pBuf,fp) != 1){
#else
	if(IPSSfread(pBuf,sizeof(PANEL_LAMP_WORD),1,fp) != 1){
#endif /*SH_4*/
		free(pBuf);
		return -2;
	}
#ifdef CPU_BIGEND
	chg_PANEL_LAMP_WORD( (void *)pBuf );
#endif /* CPU_BIGEND */

	// BLD data -> RUN data
	pBufD = (PPANEL_LAMP_WORD_RUN)pSrc;
	s = (char *)pBuf;
	d = (char *)pBufD;
	for(;d < (char *)(&pBufD->numrDisp);)
		*d++ = *s++;
	s = (char *)(&pBuf->addressColor[0]);
	d = (char *)(&pBufD->addressColor[0]);
	for(;d < (char *)(&pBufD->numrColor[0]);)
		*d++ = *s++;
	s = (char *)(&pBuf->dMacro[0][0]);
	d = (char *)(&pBufD->dMacro[0][0]);
	for(;d < (char *)(&pBufD->nSpare1);)
		*d++ = *s++;
	free(pBuf);

	/* todo 1. 拡張情報有りの場合、拡張情報を読み出す */
	WORD wVersion = IPSSGetVersionInfo( pHandle );
	if( wVersion >=0x0700 && ( ( PPANEL_LAMP_WORD_RUN )pSrc )->nOption ){
		PPANEL_LAMP_WORD_OPTION	pOption;
		pOption = ( PPANEL_LAMP_WORD_OPTION )calloc( 1, sizeof( PANEL_LAMP_WORD_OPTION ) );
		if( pOption == NULL ){ return -1; }		
#ifdef SH_4
		if( get_PANEL_LAMP_WORD_OPTION( pOption, fp ) != 1 ){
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
		chg_PANEL_LAMP_WORD_OPTION( ( void* )pOption );
#endif /* CPU_BIGEND */
		( ( PPANEL_LAMP_WORD_RUN )pSrc )->pOption = pOption;
	} else {
		( ( PPANEL_LAMP_WORD_RUN )pSrc )->nOption = 0;
		( ( PPANEL_LAMP_WORD_RUN )pSrc )->pOption = NULL;
	}
	
	lang = IPSSGetLanguageNum(pHandle);
	
	//銘板エリアをコピーする
	pCapSrc = (PPANEL_CAPTION1)pCapSrc1;
	for(i = 0;i < lang;i++)
	{
		/* Caption情報を読み出す */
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
		/* 銘板文字列を読み出す */
		pCapSrc[i].pszCaption = NULL;
		if(pCapSrc[i].nStrlen > 0)
		{
			if( IPSSfread(szBuffer,(pCapSrc[i].nStrlen+1)*sizeof(WCHAR),1,fp) != 1) return -2;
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
			SetCaption1Str(&pCapSrc[i],szBuffer);	//文字列をPANEL_CAPTION1構造体へセット(文字列長も)
		}
		/* NSV5:銘板をファイルから取得する時はファイル名を取り出す */
		if(pBufD->nStringFile){
			/* ファイル名の長さを取得する */
			if( IPSSfread(&pBufD->wFileLen[i], sizeof(WORD), 1, fp) != 1 ){ return(-2); }
#ifdef CPU_BIGEND
			IPSSChgEndian16( (short *)&pBufD->wFileLen[i] );
#endif /* CPU_BIGEND */
			if( pBufD->wFileLen[i] > 0 ){
				if( pCapSrc[i].pszCaption ){ free(pCapSrc[i].pszCaption); }
				pCapSrc[i].pszCaption = (_TCHAR*)malloc((pBufD->wFileLen[i]+1) * sizeof(WCHAR));
				if( IPSSfread(pCapSrc[i].pszCaption, (pBufD->wFileLen[i]+1) * sizeof(WCHAR),1,fp) != 1 ){ return(-2); }
#ifdef CPU_BIGEND
				for( short j=0 ; j<pBufD->wFileLen[i] ; j++ ){
					IPSSChgEndian16( (short *)&pCapSrc[i].pszCaption[j] );
				}
#endif /* CPU_BIGEND */
				/// todo . 2005.06.27 [NSV624] この設定をした時ﾒﾓﾘｰﾘｰｸするため、ﾌｧｲﾙ名ｻｲｽﾞをｾｯﾄしておく
				pCapSrc[i].nStrlen = ((pBufD->wFileLen[i]+1) * sizeof(WCHAR));
			}
		}
	}

#ifndef _UNICODE
	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR*)((PPANEL_LAMP_WORD_RUN)pSrc)->szComment,
								-1, szTemp, MAX_COMMENT+1, NULL, NULL);
	_tcscpy((LPTSTR)((PPANEL_LAMP_WORD_RUN)pSrc)->szComment, szTemp);

	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR*)((PPANEL_LAMP_WORD_RUN)pSrc)->szLibName,
								-1, szTemp, BUTTON_LIBNAME_LENGTH+1, NULL, NULL);
	_tcscpy((LPTSTR)((PPANEL_LAMP_WORD_RUN)pSrc)->szLibName, szTemp);
#endif

	((PPANEL_LAMP_WORD_RUN)pSrc)->pCaption = (PPANEL_CAPTION1)pCapSrc1;
	((PPANEL_LAMP_WORD_RUN)pSrc)->nFontNum = (short *)pFontNum;
	((PPANEL_LAMP_WORD_RUN)pSrc)->pImageFile = (PPANEL_FILE)pImgSrc;
	((PPANEL_LAMP_WORD_RUN)pSrc)->pszDisp = (_TCHAR **)pDisp;			// NSV5
	if(_tcslen((LPTSTR)((PPANEL_LAMP_WORD_RUN)pSrc)->szLibName) > 0 ){	// 拡張ＤＬＬが設定されている
		// alloc してread
		if(((PPANEL_LAMP_WORD_RUN)pSrc)->dwUserDataSize > 0){
			((PPANEL_LAMP_WORD_RUN)pSrc)->pvUserData = malloc(((PPANEL_LAMP_WORD_RUN)pSrc)->dwUserDataSize);
			if(((PPANEL_LAMP_WORD_RUN)pSrc)->pvUserData == NULL) return -2;	// no memory
			if(IPSSfread(((PPANEL_LAMP_WORD_RUN)pSrc)->pvUserData,((PPANEL_LAMP_WORD_RUN)pSrc)->dwUserDataSize,1,fp) != 1) return -1;
		}
	} else {
		((PPANEL_LAMP_WORD_RUN)pSrc)->dwUserDataSize = 0;
	}
	// Macro read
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
#endif
				} else {
					return -2;
				}
			}
			pBufD->dMacro[i][j].pBuf = pMem;
		}
	}
	// 画像ファイル読み出し
#ifndef _UNICODE
		WCHAR szSrc[(_MAX_PATH+1)*2];
		CHAR szDest[(_MAX_PATH+1)*2];
#endif
	for( i = 0; i < ((PPANEL_LAMP_WORD_RUN)pSrc)->wFileCount; i++ ){
#ifdef SH_4
		fread( &((PPANEL_LAMP_WORD_RUN)pSrc)->pImageFile[i],SZ_PANEL_FILE,1,fp );
#else /*SH_4*/
		fread( &((PPANEL_LAMP_WORD_RUN)pSrc)->pImageFile[i],sizeof(PANEL_FILE),1,fp );
#endif /*SH_4*/
#ifdef CPU_BIGEND
		IPSSChgEndian16( (short *)&((PPANEL_LAMP_WORD_RUN)pSrc)->pImageFile[i].nStrlen );
#endif /*CPU_BIGEND*/
		if( ((PPANEL_LAMP_WORD_RUN)pSrc)->pImageFile[i].nStrlen != 0 ){
#ifdef _UNICODE
			((PPANEL_LAMP_WORD_RUN)pSrc)->pImageFile[i].pszFileName = (WCHAR*)calloc( ((PPANEL_LAMP_WORD_RUN)pSrc)->pImageFile[i].nStrlen+1,sizeof(WCHAR));
			fread( ((PPANEL_LAMP_WORD_RUN)pSrc)->pImageFile[i].pszFileName,sizeof(WCHAR)*(((PPANEL_LAMP_WORD_RUN)pSrc)->pImageFile[i].nStrlen+1),1,fp );
#ifdef CPU_BIGEND
			for( j=0 ; j<((PPANEL_LAMP_WORD_RUN)pSrc)->pImageFile[i].nStrlen ; j++ ){
				IPSSChgEndian16( (short *)&((PPANEL_LAMP_WORD_RUN)pSrc)->pImageFile[i].pszFileName[j] );
			}
#endif /*CPU_BIGEND*/
#else
			fread( szSrc,sizeof(WCHAR)*(((PPANEL_LAMP_WORD_RUN)pSrc)->pImageFile[i].nStrlen+1),1,fp );
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR*)szSrc, -1, szDest, sizeof(szDest), NULL, NULL);
			((PPANEL_LAMP_WORD_RUN)pSrc)->pImageFile[i].nStrlen = _tcslen( szDest );
			((PPANEL_LAMP_WORD_RUN)pSrc)->pImageFile[i].pszFileName = (TCHAR*)calloc( ((PPANEL_LAMP_WORD_RUN)pSrc)->pImageFile[i].nStrlen+1,sizeof(TCHAR));
			_tcscpy( ((PPANEL_LAMP_WORD_RUN)pSrc)->pImageFile[i].pszFileName,szDest );
#endif
		}
	}

	/* NSV5:BMPデータ読出し */
	if( pBufD->nBmpData ){
		lSize = IPSSGetStrBmp( &pBufD->pTTBitmap, fp, pCapSrc, pBufD->nLang, 1 );
		if( lSize < 0 ){
			return( -2 );
		} else {
			pBufD->lSize = lSize;
		}
	}

	return 0;
}
