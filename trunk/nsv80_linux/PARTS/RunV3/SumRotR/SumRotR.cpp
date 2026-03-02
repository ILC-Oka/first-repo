// @(h) SumRotR.cpp

// @(s) 
//		数値表示＆入力部品のメンバ関数群
//		本ファイルはINTAPANEL RUNの
//		メンバ部品に関する関数群を集めたものである。
//

// 修正履歴: 02/07/29 Ishihara 圧縮画面ﾌｧｲﾙ展開処理改良(Comp_Fread.hを追加)

#include "partscommoninclude.h"
#include "StructSumRot.h"
#include "SumRotR.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

//////////////////////////////////////////////////////////////////////////////////
//	●ラン全般に関する関数													//
//////////////////////////////////////////////////////////////////////////////////
static long vFread(void* pHandle,FILE* fp,void* pSrc);	//部品データロード
static void* vNewParts(void* pHandle);	//部品データエリア確保
#ifdef CPU_BIGEND
void IPSSChgEndianCap2( PANEL_CAPTION2 *Cap2 );
#endif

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
#ifdef _LINUX
void* SUM_IPPINewParts(void* pHandle)	//(o)部品ハンドル
#else
void* IPPINewParts(void* pHandle)	//(o)部品ハンドル
#endif
{
	void* pMem;
	PPARTS_STRUCT_RUN pDat;

	pMem = vNewParts(pHandle);	//部品データエリア確保
/*KIMURA 2000/10/26 メモリ不足対応 start*/
	/* XXX */
	if( pMem == NULL ) goto MEMORY_ERR;
	pDat = (PPARTS_STRUCT_RUN)pMem;
	pDat->nFontNum = (short *)calloc(IPSSGetLanguageNum(pHandle),sizeof(short));
	if( pDat->nFontNum == NULL ) goto MEMORY_ERR;

	return(pMem);
MEMORY_ERR:
	if( pMem ){
		if ( ((PPARTS_STRUCT_RUN)pMem)->pCaption ) free( ((PPARTS_STRUCT_RUN)pMem)->pCaption );

		if ( pDat->nFontNum ) free( pDat->nFontNum );
		free( pMem );
	}
	return(NULL);
/*KIMURA 2000/10/26 メモリ不足対応 end*/
}

//
// 分類		:	ラン全般
//
// 機能		:	ランからの部品削除要求
//
// 返り値	:	なし
//
// 機能説明	:	ランで部品を削除した際にデータ削除の目的で呼ばれる関数
//				確保した部品データエリアを開放する。
//
// 作成日	:	'99.02.01
//
// 作成者	:	有吉 健一
//				曽田 智敬（RUN用へ変更）			
//
#ifdef _LINUX
void SUM_IPPIDeleteParts(void* pHandle)	//(i)部品ハンドル
#else
void IPPIDeleteParts(void* pHandle)	//(i)部品ハンドル
#endif
{
	void* pMem;
	PPARTS_STRUCT_RUN pDat;

	pMem = IPSSGetMyData(pHandle);

	if(pMem != NULL)
	{
		pDat = (PPARTS_STRUCT_RUN)pMem;
		//銘板エリアフリー
		if(pDat->pCaption != NULL)
			free(pDat->pCaption);
		if(pDat->szLibName[0] ){	// 拡張ＤＬＬが設定されている
			if(pDat->dwUserDataSize > 0 && pDat->pvUserData){
				free(pDat->pvUserData);
			}
		}
		if(pDat->nFontNum) free(pDat->nFontNum);
		int i,j;
		for(i=0;i<3;i++){
			for(j=0;j<2;j++){
				if(pDat->dMacro[i][j].pBuf)
					free(pDat->dMacro[i][j].pBuf);
			}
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
#ifdef _LINUX
BOOL SUM_IPPIOnCommand(
#else
BOOL IPPIOnCommand(
#endif
	void* pHandle,	//(i)部品ハンドル
	int wParam,		//(i)メッセージ番号
	void* lParam,	//(i)メッセージのパラメータ格納エリア
	void* pResult)	//(o)結果格納エリア
{
	BOOL bFlag = 0;

	/* XXX */
	switch(wParam)
	{
	case IPPI_COMMAND_GET_PARTS_INFO :			//部品情報取得要求
#ifdef _LINUX
		_stprintf(((PIPPI_PARTSINFO)pResult)->pszBitMap,(""));	//(o)DLLリソースに含まれるビットマップ名を返します。
		((PIPPI_PARTSINFO)pResult)->szVersion = 300;		//(o)部品バージョン
		_stprintf(((PIPPI_PARTSINFO)pResult)->szName,(""));	//(o)部品の説明
#else /* _LINUX */
		_tcscpy(((PIPPI_PARTSINFO)pResult)->pszBitMap,_T(""));	//(o)DLLリソースに含まれるビットマップ名を返します。
																			//   (ビットマップは、32*32ドットのものとしてください)
		((PIPPI_PARTSINFO)pResult)->szVersion = 300;						//(o)部品バージョン
		_tcscpy(((PIPPI_PARTSINFO)pResult)->szName,_T(""));			//(o)部品の説明
#endif /* _LINUX */
		break;
	case IPPI_COMMAND_GET_PARTS_NAME :			//部品識別名称取得要求
#ifdef _LINUX
		_stprintf((TCHAR*)pResult,("THW"));
#else /* _LINUX */
		_tcscpy((TCHAR*)pResult,_T("THW"));
#endif /* _LINUX */
		break;
	case IPPI_COMMAND_READ_PARTS :				//部品データのファイル読込み要求
		{
		
		PPARTS_STRUCT_RUN pDat;
		pDat = (PPARTS_STRUCT_RUN)IPSSGetMyData(pHandle);
		
		*((long*)pResult) = vFread(pHandle,(FILE*)lParam,pDat);	//部品データロード
		}
		break;
	case IPPI_COMMAND_INIT_PARTS :				//部品初期化要求
		bFlag = SUM_InitParts( pHandle, wParam, lParam, pResult);
		break;
	case IPPI_COMMAND_QUIT_PARTS :				//部品終了処理要求
		bFlag = SUM_QuitParts( pHandle, wParam, lParam, pResult);
		break;
	case IPPI_COMMAND_SET_DEVICE_DEFAULT :		//部品使用デバイス初期化処理要求
		bFlag = SUM_SetDeviceDefault( pHandle, wParam, lParam, pResult);
		break;
	case IPPI_COMMAND_SET_DEVICE_LOCAL :		//部品使用ローカルデバイス初期化処理要求
		bFlag = SUM_SetDeviceLocal( pHandle, wParam, lParam, pResult);
		break;
	case IPPI_COMMAND_SET_DEVICE_DATA :			//部品使用デバイスモニタ値取得処理
		bFlag = SUM_SetDeviceData( pHandle, wParam, lParam, pResult);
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

	pMem = malloc(sizeof(PARTS_STRUCT_RUN));
/*KIMURA 2000/10/26 メモリ不足対応 start*/
	if( pMem == NULL ) goto MEMORY_ERR;
	memset(pMem,0,sizeof(PARTS_STRUCT_RUN));
	
	//
	//(注)ビルダの言語数を正としてエリアを確保すること
	//
	
	//銘板エリアを言語数分確保する
	lang = IPSSGetLanguageNum(pHandle);
	pCap = malloc(sizeof(PANEL_CAPTION2) * lang);
	if( pCap == NULL ) goto MEMORY_ERR;
	memset(pCap,0,sizeof(PANEL_CAPTION2) * lang);
	((PPARTS_STRUCT_RUN)pMem)->pCaption = (PPANEL_CAPTION2)pCap;

	((PPARTS_STRUCT_RUN)pMem)->nLang = lang;

	return(pMem);
MEMORY_ERR:
	if( pMem ){
		if ( pCap ) free( pCap );
		free( pMem );
	}
	return(NULL);
/*KIMURA 2000/10/26 メモリ不足対応 end*/
}

/* XXX */
static long vFread(void* pHandle,FILE* fp,void* pSrc)	//部品データロード
{
	void *pCapSrc1,*pFontNum,*p1;
	int lang, i,j;
	PPARTS_STRUCT_RUN pBufD = (PPARTS_STRUCT_RUN)pSrc;
#ifndef _UNICODE
	TCHAR szTemp[(MAX_COMMENT+1)*2];
#endif
	
	//銘板エリアのポインタを保存
	pCapSrc1 = (void*)((PPARTS_STRUCT_RUN)pSrc)->pCaption;
	pFontNum = (void*)((PPARTS_STRUCT_RUN)pSrc)->nFontNum;
	
	memset(pSrc,0,sizeof(PARTS_STRUCT_RUN));
	
	LONG l=sizeof( PARTS_STRUCT );

	//ワークへロードする
#ifdef SH_4
	if(get_PANEL_SUMROT(pSrc,fp) != 1){
#else
	if(IPSSfread(pSrc,sizeof(PARTS_STRUCT),1,fp) != 1){
#endif /*SH_4*/
		return -2;
	}
#ifdef CPU_BIGEND
	chg_PANEL_SUMROT( (void *)pSrc );
#endif /* CPU_BIGEND */
	
	lang = IPSSGetLanguageNum(pHandle);
	
	//銘板エリアをreadする
#ifdef SH_4
	/* 言語数チェック追加 2001.12.15 T.Shimizu */
	if( lang > pBufD->nLang ){
		if( get_PANEL_CAPTION2(pCapSrc1,pBufD->nLang,fp) != 1) return -2;
	} else {
		if( get_PANEL_CAPTION2(pCapSrc1,lang,fp) != 1) return -2;
	}
#else
	if( IPSSfread(pCapSrc1,sizeof(PANEL_CAPTION2) * lang,1,fp) != 1) return -2;
#endif /*SH_4*/
#ifdef CPU_BIGEND
{
	PANEL_CAPTION2 *pCap = (PANEL_CAPTION2 *)pCapSrc1;
	for( i=0 ; i < lang ; i++ ){
		IPSSChgEndianCap2( (PANEL_CAPTION2 *)&pCap[i] );
	}
}
#endif /* CPU_BIGEND */

#ifndef _UNICODE
	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR*)((PPARTS_STRUCT_RUN)pSrc)->szComment,
								-1, szTemp, MAX_COMMENT+1, NULL, NULL);
	_tcscpy((LPTSTR)((PPARTS_STRUCT_RUN)pSrc)->szComment, szTemp);

	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR*)((PPARTS_STRUCT_RUN)pSrc)->szLibName,
								-1, szTemp, BUTTON_LIBNAME_LENGTH+1, NULL, NULL);
	_tcscpy((LPTSTR)((PPARTS_STRUCT_RUN)pSrc)->szLibName, szTemp);

	for(i = 0; i < lang; i++) {
		WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR*)((PPANEL_CAPTION2)pCapSrc1)[i].font.szFontName,
											-1, szTemp, FONT_NAME_LENGTH+1, NULL, NULL);
		_tcscpy(((PPANEL_CAPTION2)pCapSrc1)[i].font.szFontName, szTemp);
	}
#endif

	((PPARTS_STRUCT_RUN)pSrc)->pCaption = (PPANEL_CAPTION2)pCapSrc1;
	((PPARTS_STRUCT_RUN)pSrc)->nFontNum = (short *)pFontNum;
	if(((PPARTS_STRUCT_RUN)pSrc)->szLibName[0] ){	// 拡張ＤＬＬが設定されている
		// read
		if(((PPARTS_STRUCT_RUN)pSrc)->dwUserDataSize > 0){
			((PPARTS_STRUCT_RUN)pSrc)->pvUserData = malloc(((PPARTS_STRUCT_RUN)pSrc)->dwUserDataSize);
			if(((PPARTS_STRUCT_RUN)pSrc)->pvUserData == NULL) return -2;	// no memory
#ifdef _OLD_FILE
			if(fread(((PPARTS_STRUCT_RUN)pSrc)->pvUserData,((PPARTS_STRUCT_RUN)pSrc)->dwUserDataSize,1,fp) != 1) return -1;
#else
			if(IPSSfread(((PPARTS_STRUCT_RUN)pSrc)->pvUserData,((PPARTS_STRUCT_RUN)pSrc)->dwUserDataSize,1,fp) != 1) return -1;
#endif
		}
	} else {
		((PPARTS_STRUCT_RUN)pSrc)->dwUserDataSize = 0;
	}
	// Read Macro
	pBufD = (PPARTS_STRUCT_RUN)pSrc;
	for(i=0;i<3;i++){
		for(j=0;j<2;j++){
			if(pBufD->dMacro[i][j].ulByteSize > 0){
				p1 = (void *)malloc(pBufD->dMacro[i][j].ulByteSize);
				if(p1 == NULL) return -1;
				pBufD->dMacro[i][j].pBuf = p1;
#ifdef _OLD_FILE
				if(fread(pBufD->dMacro[i][j].pBuf,pBufD->dMacro[i][j].ulByteSize,1,fp) != 1) return -1;
#else
				if(IPSSfread(pBufD->dMacro[i][j].pBuf,pBufD->dMacro[i][j].ulByteSize,1,fp) != 1) return -1;
#endif
				if(j==0){		/* text data は不要 */
					free(p1);
					pBufD->dMacro[i][j].pBuf = NULL;
				}
#ifdef CPU_BIGEND
				else{
					chg_MACRO_OBJ( (long)pBufD->dMacro[i][j].ulByteSize, pBufD->dMacro[i][j].pBuf );
				}
#endif
			}
		}
	}
	return 0;
}
