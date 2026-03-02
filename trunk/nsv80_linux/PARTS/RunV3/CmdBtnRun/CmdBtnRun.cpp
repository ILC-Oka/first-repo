//	@(h) CmdBtnRun.cpp

// @(s) 
//		Commandﾎﾞﾀﾝ部品のﾒﾝﾊﾞ関数群
//		本ファイルはINTAPANEL RUNの
//		Commandﾎﾞﾀﾝ部品に関する関数群を集めたものである。
//

// 修正履歴
// 2001.07.30 T.Shimizu ビデオ制御機能追加
// 2002.07.29 Ishihara 圧縮画面ﾌｧｲﾙ展開処理改良(Comp_Fread.hを追加)
//

#include "partscommoninclude.h"
#include "StructCmdBtn.h"
#include "CmdBtnRun.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

//////////////////////////////////////////////////////////////////////////////////
//	●ラン全般に関する関数													//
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
void* PBC_IPPINewParts(
#else
void* IPPINewParts(
#endif
			void* pHandle)	//(o)部品ハンドル
{
	void* pMem;
	PPANEL_BUTTON3_RUN pDat;

	pMem = vNewParts(pHandle);	//部品データエリア確保
/*KIMURA 2000/10/26 メモリ不足対応 start*/
	if( pMem == NULL ) goto MEMORY_ERR;
	pDat = (PPANEL_BUTTON3_RUN)pMem;
	pDat->nFontNum = (short *)calloc(IPSSGetLanguageNum(pHandle),sizeof(short));
	if( pDat->nFontNum == NULL ) goto MEMORY_ERR;

	return(pMem);
MEMORY_ERR:
	if( pMem ){
		if ( ((PPANEL_BUTTON3_RUN)pMem)->pCaption ) free( ((PPANEL_BUTTON3_RUN)pMem)->pCaption );
		if ( ((PPANEL_BUTTON3_RUN)pMem)->pImageFile ) free( ((PPANEL_BUTTON3_RUN)pMem)->pImageFile );

		if ( pDat->nFontNum ) free( pDat->nFontNum );
		free( pMem );
	}
	return(NULL);
/*KIMURA 2000/10/26 メモリ不足対応 end*/
}

//////////////////////////////////////////////////////////////////////////////
/**
* PBC_IPPIDeletePartsの説明\n
*   画面クローズ(切替)によりコマンドボタン部品のデータ削除のために呼ばれる関数\n
*   確保した部品データエリアを解放する\n
*   NSV5：Windowsﾌｫﾝﾄ用BMPﾃﾞｰﾀの解放処理を追加
*
* @param void			*pHandle	I:部品ハンドル
*
* @return	なし\n
*
* @see	PNLDeleteDllPartsData, PNLLoadDllPartsData(読込み失敗時)
*/
#ifdef _LINUX
void PBC_IPPIDeleteParts(
#else
void IPPIDeleteParts(
#endif
			void* pHandle)	//(i)部品ハンドル
{
	void* pMem;
	int lang,i,j;
	PPANEL_BUTTON3_RUN pDat;

	pMem = IPSSGetMyData(pHandle);
	if(pMem != NULL)
	{
		lang = IPSSGetLanguageNum(pHandle);
		pDat = (PPANEL_BUTTON3_RUN)pMem;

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
		if(pDat->pPopMenu != NULL)
			free(pDat->pPopMenu);
		if(pDat->pHcopy != NULL)
			free(pDat->pHcopy);
		if(pDat->nAction == SPBUTTON_ACTION_KEYBUTTON && pDat->func.KeyBtn.nType == 2 &&
			pDat->func.KeyBtn.wStrLen > 0 && pDat->func.KeyBtn.szSendStr){
			free(pDat->func.KeyBtn.szSendStr);		// 00.11.25 K.Konomi free忘れ
		}

		// ビデオキャプチャファイル名
		if(pDat->nAction == SPBUTTON_ACTION_VIDEO_CAPTURE ){
			TRACE1(("CAP FLAG FREE (%lX,%lX,%lX,%lX)\n",
					pDat->func.VideoCtrl.pszFileLT,
					pDat->func.VideoCtrl.pszFileLB,
					pDat->func.VideoCtrl.pszFileRT,
					pDat->func.VideoCtrl.pszFileRB));
			if(pDat->func.VideoCtrl.pszFileLT){
				free( pDat->func.VideoCtrl.pszFileLT );
			}
			if(pDat->func.VideoCtrl.pszFileLB){
				free( pDat->func.VideoCtrl.pszFileLB );
			}
			if(pDat->func.VideoCtrl.pszFileRT){
				free( pDat->func.VideoCtrl.pszFileRT );
			}
			if(pDat->func.VideoCtrl.pszFileRB){
				free( pDat->func.VideoCtrl.pszFileRB );
			}
		}

		/* NSV62:データブロック操作用情報解放 */
		if ( pDat->nAction2 == SPBUTTON_ACTION_DBLK_DIRECT ){
			if( pDat->func.DblkDirect.pAddress ){ free(pDat->func.DblkDirect.pAddress); }
		} else if ( pDat->nAction2 == SPBUTTON_ACTION_DBLK_INDIRECT ){
			if( pDat->func.DblkInDirect.pAddress ){ free(pDat->func.DblkInDirect.pAddress); }
		} else if ( pDat->nAction2 == SPBUTTON_ACTION_DBLK_COMMENT ){
			if( pDat->func.RecComment.pAddress ){ free(pDat->func.RecComment.pAddress); }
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
			for( i=0 ; i < pDat->nLang ; i++ ){
				IPSSFreeStrBmp( pDat->pTTBitmap[i] );
			}
			free( pDat->pTTBitmap );
		}
#endif /*_LINUX*/

		if( pDat->pOption ){
			free( pDat->pOption );
			pDat->pOption = NULL;
		}

		free(pMem);
	}
}

#ifdef _LINUX
BOOL PBC_IPPIOnCommand(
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
		_stprintf(((PIPPI_PARTSINFO)pResult)->pszBitMap,("Command.BMP"));	//(o)DLLリソースに含まれるビットマップ名を返します。
		((PIPPI_PARTSINFO)pResult)->szVersion = 200;					//(o)部品バージョン
		_stprintf(((PIPPI_PARTSINFO)pResult)->szName,"ｺﾏﾝﾄﾞﾎﾞﾀﾝ");	//(o)部品の説明
#else /* _LINUX*/
		_tcscpy(((PIPPI_PARTSINFO)pResult)->pszBitMap,_T("Command.BMP"));	//(o)DLLリソースに含まれるビットマップ名を返します。
																		//   (ビットマップは、32*32ドットのものとしてください)
		((PIPPI_PARTSINFO)pResult)->szVersion = 200;					//(o)部品バージョン
		_tcscpy(((PIPPI_PARTSINFO)pResult)->szName,_T("ｺﾏﾝﾄﾞﾎﾞﾀﾝ"));	//(o)部品の説明
#endif /* _LINUX*/
		break;
	case IPPI_COMMAND_GET_PARTS_NAME :			//部品識別名称取得要求
#ifdef _LINUX
		_stprintf((TCHAR*)pResult,("PBC"));
#else /* _LINUX*/
		_tcscpy((TCHAR*)pResult,_T("PBC"));
#endif /* _LINUX*/
		break;
	case IPPI_COMMAND_READ_PARTS :				//部品データのファイル読込み要求
		{
		PPANEL_BUTTON3 pDat;
		pDat = (PPANEL_BUTTON3)IPSSGetMyData(pHandle);
		*((long*)pResult) = vFread(pHandle,(FILE*)lParam,pDat);	//部品データロード
		}
		break;
	case IPPI_COMMAND_INIT_PARTS :				//部品初期化要求
		bFlag = PBC_InitParts( pHandle, wParam, lParam, pResult);
		break;
	case IPPI_COMMAND_QUIT_PARTS :				//部品終了処理要求
		bFlag = PBC_QuitParts( pHandle, wParam, lParam, pResult);
		break;
	case IPPI_COMMAND_SET_DEVICE_DEFAULT :		//部品使用デバイス初期化処理要求
		bFlag = PBC_SetDeviceDefault( pHandle, wParam, lParam, pResult);
		break;
	case IPPI_COMMAND_SET_DEVICE_LOCAL :			//部品使用ローカルデバイス初期化処理要求
		bFlag = PBC_SetDeviceLocal( pHandle, wParam, lParam, pResult);
		break;
	case IPPI_COMMAND_SET_DEVICE_DATA :			//部品使用デバイスモニタ値取得処理
		bFlag = PBC_SetDeviceData( pHandle, wParam, lParam, pResult);
		break;
	case IPPI_COMMAND_GET_CAPTION :			//現在表示されている銘板文字列取得要求
		{
			PPANEL_BUTTON3_RUN pDat;
			PPANEL_CAPTION1 pCap,pCapw;
			pDat = (PPANEL_BUTTON3_RUN)IPSSGetMyData(pHandle);
			pCap = pDat->pCaption;		//OFFの銘板情報
			pCapw = &pCap[IPSSGetCurrentLanguage(pHandle)];
			if(pCapw->nStrlen > 0)
				_tcscpy((TCHAR*)pResult,(TCHAR *)pCapw->pszCaption);
			else
#ifdef _LINUX
				*((short *)pResult) = '\0';
#else  /* _LINUX */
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

static void* vNewParts(void* pHandle)	//部品データエリア確保
{
	void* pMem;
	void* pCap;
	int lang;
	
	pMem = malloc(sizeof(PANEL_BUTTON3_RUN));
/*KIMURA 2000/10/26 メモリ不足対応 start*/
	if( pMem == NULL ) goto MEMORY_ERR;
	memset(pMem,0,sizeof(PANEL_BUTTON3_RUN));
	
	//(注)ビルダの言語数を正としてエリアを確保すること

	lang = IPSSGetLanguageNum(pHandle);

	//銘板エリアを言語数分確保する(OFF表示用)
	pCap = malloc(sizeof(PANEL_CAPTION1) * lang);
	if( pCap == NULL ) goto MEMORY_ERR;
	memset(pCap,0,sizeof(PANEL_CAPTION1) * lang);
	((PPANEL_BUTTON3_RUN)pMem)->pCaption = (PPANEL_CAPTION1)pCap;


	//言語数を格納
	((PPANEL_BUTTON3_RUN)pMem)->nLang = lang;
	((PPANEL_BUTTON3_RUN)pMem)->wFileCount = BUTTON_COLORS;
	((PPANEL_BUTTON3_RUN)pMem)->pImageFile = (PPANEL_FILE)calloc(BUTTON_COLORS,sizeof(PANEL_FILE));
	if( ((PPANEL_BUTTON3_RUN)pMem)->pImageFile == NULL ) goto MEMORY_ERR;

	return(pMem);
MEMORY_ERR:
	if( pMem ){
		if ( pCap ) free( pCap );
		if ( ((PPANEL_BUTTON3_RUN)pMem)->pImageFile ) free( ((PPANEL_BUTTON3_RUN)pMem)->pImageFile );
		free( pMem );
	}
	return(NULL);
/*KIMURA 2000/10/26 メモリ不足対応 end*/
}

//////////////////////////////////////////////////////////////////////////////
/**
* vFreadの説明\n
*   画面読出し時にコマンドボタン部品のデータ読出しを行なうために呼ばれる関数\n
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
* @see	PBC_IPPIOnCommand
*/
static long vFread(void* pHandle,FILE* fp,void* pSrc)	//部品データロード
{
	ASSERT(pSrc != NULL);
	
	PPANEL_CAPTION1 pCapSrc;
	void *pCapSrc1,*pCapSrc2,*pCapSrc3,*pFontNum,*pImgSrc;
	PPANEL_BUTTON3 pBuf;
	PPANEL_BUTTON3_RUN pBufD;
	int lang,i;
	int j;						// Macro処理から移動 2001.08.24
	void *pMem;					// Macro処理から移動 2001.08.24
	TCHAR szBuffer[(STRING_MAX_CHAR+1)*2];// Y.Tsuji 95対応
#ifndef _UNICODE
	TCHAR szBuf[(STRING_MAX_CHAR+1)*2];
	TCHAR szTemp[(MAX_COMMENT+1)*2];
#endif
	char *s,*d;
	short nSize;
	long lSize;

	//銘板エリアのポインタを保存
	pCapSrc1 = (void*)((PPANEL_BUTTON3_RUN)pSrc)->pCaption;
	//HCOPYエリアのポインタを保存
	pCapSrc2 = (void*)((PPANEL_BUTTON3_RUN)pSrc)->pHcopy;
	//Popup menuエリアのポインタを保存
	pCapSrc3 = (void*)((PPANEL_BUTTON3_RUN)pSrc)->pPopMenu;
	pFontNum = (short *)((PPANEL_BUTTON3_RUN)pSrc)->nFontNum;
	pImgSrc = (void*)((PPANEL_BUTTON3_RUN)pSrc)->pImageFile;

	memset(pSrc,0,sizeof(PANEL_BUTTON3_RUN));
	//ワークへロードする
	pBuf = (PPANEL_BUTTON3)malloc(sizeof(PANEL_BUTTON3));
	if(pBuf == NULL) return(-1);	// error
#ifdef SH_4
	if(get_PANEL_BUTTON3(pBuf,fp) != 1){
#else
	if(IPSSfread(pBuf,sizeof(PANEL_BUTTON3),1,fp) != 1){
#endif /*SH_4*/
		free(pBuf);
		return -2;
	}
#ifdef CPU_BIGEND
	chg_PANEL_BUTTON3( (void *)pBuf );
#endif /* CPU_BIGEND */

	// BLD data -> RUN data
	pBufD = (PPANEL_BUTTON3_RUN)pSrc;
	s = (char *)pBuf;
	d = (char *)pBufD;
	for(;d < (char *)(&pBufD->numrCtrlInput);)
		*d++ = *s++;
	s = (char *)(&pBuf->addressCtrlParts);
	d = (char *)(&pBufD->addressCtrlParts);
	for(;d < (char *)(&pBufD->numrCtrlParts);)
		*d++ = *s++;
	s = (char *)(&pBuf->func);
	d = (char *)(&pBufD->func);
	for(;d < (char *)(&pBufD->numrCol2);)
		*d++ = *s++;
	free(pBuf);

	WORD wVersion = IPSSGetVersionInfo( pHandle );
	if( wVersion >=0x0700 && ( ( PPANEL_BUTTON3_RUN )pSrc )->nOption ){
		PPANEL_BUTTON3_OPTION	pOption;
		pOption = ( PPANEL_BUTTON3_OPTION )calloc( 1, sizeof( PANEL_BUTTON3_OPTION ) );
		if( pOption == NULL ){ return -1; }		
#ifdef SH_4
		if( get_PANEL_BUTTON3_OPTION( pOption, fp ) != 1 ){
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
		chg_PANEL_BUTTON3_OPTION( ( void* )pOption );
#endif /* CPU_BIGEND */
		( ( PPANEL_BUTTON3_RUN )pSrc )->pOption = pOption;
	}else{
		( ( PPANEL_BUTTON3_RUN )pSrc )->nOption = 0;
		( ( PPANEL_BUTTON3_RUN )pSrc )->pOption = NULL;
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
#else
		if(IPSSfread(&pCapSrc[i],sizeof(PANEL_CAPTION1),1,fp) != 1) return -2;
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
			if(IPSSfread(szBuffer,(pCapSrc[i].nStrlen+1)*sizeof(WCHAR),1,fp) != 1) return -2;// Y.Tsuji 95対応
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
	
	((PPANEL_BUTTON3_RUN)pSrc)->pCaption = (PPANEL_CAPTION1)pCapSrc1;
	((PPANEL_BUTTON3_RUN)pSrc)->pHcopy = (PPANEL_HCOPY)pCapSrc2;
	((PPANEL_BUTTON3_RUN)pSrc)->pPopMenu = (PPANEL_POPUP_MENU)pCapSrc3;
	((PPANEL_BUTTON3_RUN)pSrc)->nFontNum = (short *)pFontNum;
	((PPANEL_BUTTON3_RUN)pSrc)->pImageFile = (PPANEL_FILE)pImgSrc;

/* ビルダでポインタ設定される項目をクリアしておく 2001.08.24 T.Shimizu↓ */
	if(pBufD->nAction == SPBUTTON_ACTION_VIDEO_CAPTURE ){
		pBufD->func.VideoCtrl.pszFileLT = NULL;
		pBufD->func.VideoCtrl.pszFileLB = NULL;
		pBufD->func.VideoCtrl.pszFileRT = NULL;
		pBufD->func.VideoCtrl.pszFileRB = NULL;
	}
	pBufD->pvUserData = NULL;
	for(i=0;i<2;i++){
		for(j=0;j<2;j++){
			pBufD->dMacro[i][j].pBuf = NULL;
		}
	}
	for( i = 0; i < pBufD->wFileCount; i++ ){
		pBufD->pImageFile[i].pszFileName = NULL;
	}
/* ビルダでポインタ設定される項目をクリアしておく 2001.08.24 T.Shimizu↑ */

	if(((PPANEL_BUTTON3_RUN)pSrc)->nAction == SPBUTTON_ACTION_HCOPY){//	ハードコピー
		if(pCapSrc2 == NULL){
			// ハードコピー用バッファを確保する
			pCapSrc2 = malloc(sizeof(PANEL_HCOPY));
			if(pCapSrc2 == NULL) return -3;
			((PPANEL_BUTTON3_RUN)pSrc)->pHcopy = (PPANEL_HCOPY)pCapSrc2;
		}
		IPSSfread(((PPANEL_BUTTON3_RUN)pSrc)->pHcopy,sizeof(PANEL_HCOPY),1,fp);
#ifdef CPU_BIGEND
		/* OS-9版(OMRON)はハードコピー無し	*/
#endif /* CPU_BIGEND */

// Y.Tsuji 95対応 >>
#ifndef _UNICODE
		TCHAR szItem[(PAGE_COMMENT_SIZE+1) * 2];  //  ライブラリ名 
		WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR*)((PPANEL_BUTTON3_RUN)pSrc)->pHcopy->szItem,
								-1, szItem, BUTTON_LIBNAME_LENGTH+1, NULL, NULL);
		_tcscpy((LPTSTR)((PPANEL_BUTTON3_RUN)pSrc)->pHcopy->szItem, szItem);
#endif
// << Y.Tsuji 95対応

	}
	if(((PPANEL_BUTTON3_RUN)pSrc)->nAction == SPBUTTON_ACTION_PAGE_LIST){//	Popup menu
		nSize = ((PPANEL_BUTTON3_RUN)pSrc)->nPopUpListNum;
		if(nSize > 0){
			if(pCapSrc3 == NULL){
				// Popup menu用バッファを確保する
				pCapSrc3 = malloc(sizeof(PANEL_POPUP_MENU) * lang * nSize);
				if(pCapSrc3 == NULL) return -3;
				((PPANEL_BUTTON3_RUN)pSrc)->pPopMenu = (PPANEL_POPUP_MENU)pCapSrc3;
			}
#ifdef SH_4
			get_PBC_POPMENU( ((PPANEL_BUTTON3_RUN)pSrc)->pPopMenu, lang*nSize, fp );
#else /*SH_4*/
			IPSSfread(((PPANEL_BUTTON3_RUN)pSrc)->pPopMenu,sizeof(PANEL_POPUP_MENU)*lang*nSize,1,fp);
#endif /*SH_4*/
#ifdef CPU_BIGEND
			for( short j=0 ; j<lang ; j++ ){
				for( short k=0 ; k<nSize ; k++ ){
					for( short l=0 ; l<PAGE_COMMENT_SIZE ; l++ ){
						IPSSChgEndian16( (short *)&((PPANEL_BUTTON3_RUN)pSrc)->pPopMenu[j*nSize+k].szItem[l] );
					}
					IPSSChgEndian16( &((PPANEL_BUTTON3_RUN)pSrc)->pPopMenu[j*nSize+k].nPage );
				}
			}
#endif /* CPU_BIGEND */
// Y.Tsuji 95対応 >>
#ifndef _UNICODE
			TCHAR szItem[(PAGE_COMMENT_SIZE+1) * 2];  //  ライブラリ名 
			for(i = 0; i < lang * nSize ; i++) {
				WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR*)((PPANEL_BUTTON3_RUN)pSrc)->pPopMenu[i].szItem,
									-1, szItem, BUTTON_LIBNAME_LENGTH+1, NULL, NULL);
				_tcscpy((LPTSTR)((PPANEL_BUTTON3_RUN)pSrc)->pPopMenu[i].szItem, szItem);
			}
#endif
// << Y.Tsuji 95対応
		}
	}

// Y.Tsuji 95対応 >>
#ifndef _UNICODE
	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR*)((PPANEL_BUTTON3_RUN)pSrc)->szComment,
								-1, szTemp, MAX_COMMENT+1, NULL, NULL);
	_tcscpy((LPTSTR)((PPANEL_BUTTON3_RUN)pSrc)->szComment, szTemp);

	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR*)((PPANEL_BUTTON3_RUN)pSrc)->szLibName,
								-1, szTemp, BUTTON_LIBNAME_LENGTH+1, NULL, NULL);
	_tcscpy((LPTSTR)((PPANEL_BUTTON3_RUN)pSrc)->szLibName, szTemp);
#endif
// << Y.Tsuji 95対応

// 99/10/06 Add by Y.Tsuji - キーボタン送信用文字列の読込
	if(((PPANEL_BUTTON3_RUN)pSrc)->nAction == SPBUTTON_ACTION_KEYBUTTON &&
		((PPANEL_BUTTON3_RUN)pSrc)->func.KeyBtn.nType == 2) {
		if(((PPANEL_BUTTON3_RUN)pSrc)->func.KeyBtn.wStrLen > 0) {
			((PPANEL_BUTTON3_RUN)pSrc)->func.KeyBtn.szSendStr = (TCHAR *)malloc((((PPANEL_BUTTON3_RUN)pSrc)->func.KeyBtn.wStrLen + 1) * sizeof(WCHAR));
			if(((PPANEL_BUTTON3_RUN)pSrc)->func.KeyBtn.szSendStr == NULL) return -2; // no memory
			if(IPSSfread(((PPANEL_BUTTON3_RUN)pSrc)->func.KeyBtn.szSendStr, (((PPANEL_BUTTON3_RUN)pSrc)->func.KeyBtn.wStrLen + 1) * sizeof(WCHAR), 1, fp) != 1) return -1;
#ifdef CPU_BIGEND
			for( short j=0 ; j<((PPANEL_BUTTON3_RUN)pSrc)->func.KeyBtn.wStrLen ; j++ ){
				IPSSChgEndian16( (short *)&(((PPANEL_BUTTON3_RUN)pSrc)->func.KeyBtn.szSendStr[j]) );
			}
#endif /* CPU_BIGEND */
#ifndef _UNICODE
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR*)((PPANEL_BUTTON3_RUN)pSrc)->func.KeyBtn.szSendStr, -1, szBuffer, sizeof(szBuffer), NULL, NULL);
			_tcscpy((TCHAR*)((PPANEL_BUTTON3_RUN)pSrc)->func.KeyBtn.szSendStr, szBuffer);
#endif
		}
	}
// 99/10/06 End;

// ビデオ制御情報（キャプチャファイル名取得）2001.07.30 T.Shimizu↓
	if(((PPANEL_BUTTON3_RUN)pSrc)->nAction == SPBUTTON_ACTION_VIDEO_CAPTURE ){
		TRACE1(("<<VIDEO_CAPTURE READ>>\n"));
		TRACE1(("CAP FLAG FREE (%d,%d,%d,%d)\n",
				((PPANEL_BUTTON3_RUN)pSrc)->func.VideoCtrl.nPosLT,
				((PPANEL_BUTTON3_RUN)pSrc)->func.VideoCtrl.nPosLB,
				((PPANEL_BUTTON3_RUN)pSrc)->func.VideoCtrl.nPosRT,
				((PPANEL_BUTTON3_RUN)pSrc)->func.VideoCtrl.nPosRB));
		short j;
		// 左上 or 分割無しの場合のファイル名
		if(pBufD->func.VideoCtrl.nPosLT == 1) {
			((PPANEL_BUTTON3_RUN)pSrc)->func.VideoCtrl.pszFileLT = (TCHAR *)malloc((MAX_CAPFILE_NAME+1) * sizeof(WCHAR));
			if(pBufD->func.VideoCtrl.pszFileLT == NULL){
				return -2; // no memory
			}
			if(IPSSfread(pBufD->func.VideoCtrl.pszFileLT, ((MAX_CAPFILE_NAME+1)*sizeof(WCHAR)), 1, fp) != 1){
				return -1;
			}
#ifdef CPU_BIGEND
			for( j=0 ; j<MAX_CAPFILE_NAME ; j++ ){
				IPSSChgEndian16( (short *)&(pBufD->func.VideoCtrl.pszFileLT[j]) );
			}
#endif /* CPU_BIGEND */
			TRACE_W2M1(cbuff, 64, (WCHAR*)pBufD->func.VideoCtrl.pszFileLT, -1,
					   ("CapFileNameLT=[%s]\n", cbuff));
#ifndef _UNICODE
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR*)pBufD->func.VideoCtrl.pszFileLT, -1, szBuffer, sizeof(szBuffer), NULL, NULL);
			_tcscpy((TCHAR*)pBufD->func.VideoCtrl.pszFileLT, szBuffer);
#endif
		}
		// 左下の場合のファイル名
		if(pBufD->func.VideoCtrl.nPosLB == 1) {
			pBufD->func.VideoCtrl.pszFileLB = (TCHAR *)malloc((MAX_CAPFILE_NAME+1) * sizeof(WCHAR));
			if(pBufD->func.VideoCtrl.pszFileLB == NULL){
				return -2; // no memory
			}
			if(IPSSfread(pBufD->func.VideoCtrl.pszFileLB, ((MAX_CAPFILE_NAME+1)*sizeof(WCHAR)), 1, fp) != 1){
				return -1;
			}
#ifdef CPU_BIGEND
			for( j=0 ; j<MAX_CAPFILE_NAME ; j++ ){
				IPSSChgEndian16( (short *)&(pBufD->func.VideoCtrl.pszFileLB[j]) );
			}
#endif /* CPU_BIGEND */
			TRACE_W2M1(cbuff, 64, (WCHAR*)pBufD->func.VideoCtrl.pszFileLB, -1,
					   ("CapFileNameLB=[%s]\n", cbuff));
#ifndef _UNICODE
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR*)pBufD->func.VideoCtrl.pszFileLB, -1, szBuffer, sizeof(szBuffer), NULL, NULL);
			_tcscpy((TCHAR*)pBufD->func.VideoCtrl.pszFileLB, szBuffer);
#endif
		}
		// 右上の場合のファイル名
		if(pBufD->func.VideoCtrl.nPosRT == 1) {
			pBufD->func.VideoCtrl.pszFileRT = (TCHAR *)malloc((MAX_CAPFILE_NAME+1) * sizeof(WCHAR));
			if(pBufD->func.VideoCtrl.pszFileRT == NULL){
				return -2; // no memory
			}
			if(IPSSfread(pBufD->func.VideoCtrl.pszFileRT, ((MAX_CAPFILE_NAME+1)*sizeof(WCHAR)), 1, fp) != 1){
				return -1;
			}
#ifdef CPU_BIGEND
			for( j=0 ; j<MAX_CAPFILE_NAME ; j++ ){
				IPSSChgEndian16( (short *)&(pBufD->func.VideoCtrl.pszFileRT[j]) );
			}
#endif /* CPU_BIGEND */
#ifndef _UNICODE
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR*)pBufD->func.VideoCtrl.pszFileRT, -1, szBuffer, sizeof(szBuffer), NULL, NULL);
			_tcscpy((TCHAR*)pBufD->func.VideoCtrl.pszFileRT, szBuffer);
#endif
		}
		// 右上の場合のファイル名
		if(pBufD->func.VideoCtrl.nPosRB == 1) {
			pBufD->func.VideoCtrl.pszFileRB = (TCHAR *)malloc((MAX_CAPFILE_NAME+1) * sizeof(WCHAR));
			if(pBufD->func.VideoCtrl.pszFileRB == NULL){
				return -2; // no memory
			}
			if(IPSSfread(pBufD->func.VideoCtrl.pszFileRB, ((MAX_CAPFILE_NAME+1)*sizeof(WCHAR)), 1, fp) != 1){
				return -1;
			}
#ifdef CPU_BIGEND
			for( j=0 ; j<MAX_CAPFILE_NAME ; j++ ){
				IPSSChgEndian16( (short *)&(pBufD->func.VideoCtrl.pszFileRB[j]) );
			}
#endif /* CPU_BIGEND */
#ifndef _UNICODE
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR*)pBufD->func.VideoCtrl.pszFileRB, -1, szBuffer, sizeof(szBuffer), NULL, NULL);
			_tcscpy((TCHAR*)pBufD->func.VideoCtrl.pszFileRB, szBuffer);
#endif
		}
	}
// ビデオ制御情報（キャプチャファイル名取得）2001.07.30 T.Shimizu↑

// 視覚センサーコンソールの場合、ビデオライブラリに合わせる 2001.08.27 T.Shimizu↓
	if ( pBufD->nAction == SPBUTTON_ACTION_VIDEO_OUTPUT ){
		switch( pBufD->func.VideoCtrl.nOption1 ){
		case 0:	pBufD->func.VideoCtrl.nOption1 = VIDEO_CNS_ESC;
			    break;
		case 2:	pBufD->func.VideoCtrl.nOption1 = VIDEO_CNS_ENT;
			    break;
		case 3:	pBufD->func.VideoCtrl.nOption1 = VIDEO_CNS_UP;
			    break;
		case 4:	pBufD->func.VideoCtrl.nOption1 = VIDEO_CNS_DOWN;
			    break;
		case 5:	pBufD->func.VideoCtrl.nOption1 = VIDEO_CNS_LEFT;
			    break;
		case 6:	pBufD->func.VideoCtrl.nOption1 = VIDEO_CNS_RIGHT;
			    break;
		default: break;
		}
	}
// 視覚センサーコンソールの場合、ビデオライブラリに合わせる 2001.08.27 T.Shimizu↑

	/* NSV62:データブロック操作用情報取り出し */
	if ( pBufD->nAction2 == SPBUTTON_ACTION_DBLK_DIRECT ){
		pBufD->func.DblkDirect.pAddress = (PPANEL_DBLK_DIRECT_ADDRESS)malloc( sizeof(PANEL_DBLK_DIRECT_ADDRESS) );
		if(pBufD->func.DblkDirect.pAddress == NULL){ return -2; }
		get_ADDRESS_INFO( pBufD->func.DblkDirect.pAddress, 5, fp );
	} else if ( pBufD->nAction2 == SPBUTTON_ACTION_DBLK_INDIRECT ){
		pBufD->func.DblkInDirect.pAddress = (PPANEL_DBLK_INDIRECT_ADDRESS)malloc( sizeof(PANEL_DBLK_INDIRECT_ADDRESS) );
		if(pBufD->func.DblkInDirect.pAddress == NULL){ return -2; }
		get_ADDRESS_INFO( pBufD->func.DblkInDirect.pAddress, 6, fp );
	} else if ( pBufD->nAction2 == SPBUTTON_ACTION_DBLK_COMMENT ){
		pBufD->func.RecComment.pAddress = (PPANEL_DBLK_RECORDCOMMENT_ADDRESS)malloc( sizeof(PANEL_DBLK_RECORDCOMMENT_ADDRESS) );
		if(pBufD->func.RecComment.pAddress == NULL){ return -2; }
		get_ADDRESS_INFO( pBufD->func.RecComment.pAddress, 6, fp );
	}

	if(_tcslen((LPTSTR)((PPANEL_BUTTON3_RUN)pSrc)->szLibName) > 0 ){	// 拡張ＤＬＬが設定されている
		// いくらメモリがいるのかを問い合わせる
		// alloc してread
		if(((PPANEL_BUTTON3_RUN)pSrc)->dwUserDataSize > 0){
			((PPANEL_BUTTON3_RUN)pSrc)->pvUserData = malloc(((PPANEL_BUTTON3_RUN)pSrc)->dwUserDataSize);
			if(((PPANEL_BUTTON3_RUN)pSrc)->pvUserData == NULL) return -2;	// no memory
			if(IPSSfread(((PPANEL_BUTTON3_RUN)pSrc)->pvUserData,((PPANEL_BUTTON3_RUN)pSrc)->dwUserDataSize,1,fp) != 1) return -1;
		}
	} else {
		((PPANEL_BUTTON3_RUN)pSrc)->dwUserDataSize = 0;
	}

	// Macro read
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
	// 画像ファイル読み出し
#ifndef _UNICODE
		WCHAR szSrc[(_MAX_PATH+1)*2];
		CHAR szDest[(_MAX_PATH+1)*2];
#endif
	// 画像ファイル読み出し
	for( i = 0; i < ((PPANEL_BUTTON3_RUN)pSrc)->wFileCount; i++ ){
#ifdef SH_4
		fread( &((PPANEL_BUTTON3_RUN)pSrc)->pImageFile[i],SZ_PANEL_FILE,1,fp );
#else /*SH_4*/
		fread( &((PPANEL_BUTTON3_RUN)pSrc)->pImageFile[i],sizeof(PANEL_FILE),1,fp );
#endif /*SH_4*/
#ifdef CPU_BIGEND
		IPSSChgEndian16( (short *)&((PPANEL_BUTTON3_RUN)pSrc)->pImageFile[i].nStrlen );
#endif /*CPU_BIGEND*/
		if( ((PPANEL_BUTTON3_RUN)pSrc)->pImageFile[i].nStrlen != 0 ){
#ifdef _UNICODE
			((PPANEL_BUTTON3_RUN)pSrc)->pImageFile[i].pszFileName = (WCHAR*)calloc( ((PPANEL_BUTTON3_RUN)pSrc)->pImageFile[i].nStrlen+1,sizeof(WCHAR));
			fread( ((PPANEL_BUTTON3_RUN)pSrc)->pImageFile[i].pszFileName,sizeof(WCHAR)*(((PPANEL_BUTTON3_RUN)pSrc)->pImageFile[i].nStrlen+1),1,fp );
#ifdef CPU_BIGEND
			for( j=0 ; j<((PPANEL_BUTTON3_RUN)pSrc)->pImageFile[i].nStrlen ; j++ ){
				IPSSChgEndian16( (short *)&((PPANEL_BUTTON3_RUN)pSrc)->pImageFile[i].pszFileName[j] );
			}
#endif /*CPU_BIGEND*/
#else
			fread( szSrc,sizeof(WCHAR)*(((PPANEL_BUTTON3_RUN)pSrc)->pImageFile[i].nStrlen+1),1,fp );
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR*)szSrc, -1, szDest, sizeof(szDest), NULL, NULL);
			((PPANEL_BUTTON3_RUN)pSrc)->pImageFile[i].nStrlen = _tcslen( szDest );
			((PPANEL_BUTTON3_RUN)pSrc)->pImageFile[i].pszFileName = (TCHAR*)calloc( ((PPANEL_BUTTON3_RUN)pSrc)->pImageFile[i].nStrlen+1,sizeof(TCHAR));
			_tcscpy( ((PPANEL_BUTTON3_RUN)pSrc)->pImageFile[i].pszFileName,szDest );
#endif
		} else {
			((PPANEL_BUTTON3_RUN)pSrc)->pImageFile[i].pszFileName = NULL;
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
