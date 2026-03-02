// @(h) DBlockR.cpp
// @(s)
//		Data block table部品のメンバ関数群
//		本ファイルはINTAPANEL RUNの
//		メンバ部品に関する関数群を集めたものである。
//
// 修正履歴: 02/07/29 ISHIHARA 圧縮画面ﾌｧｲﾙ展開処理改良(Comp_Fread.hを追加)

#include "partscommoninclude.h"

#define PANEL_RUN
#include "DBlock.h"
#include "DBlkRun.h"
#include "StructDBlock.h"
#include "DBlockR.h"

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
void* DBT_IPPINewParts(void* pHandle)	//(o)部品ハンドル
#else
void* IPPINewParts(void* pHandle)	//(o)部品ハンドル
#endif
{
	void* pMem;
	PPARTS_STRUCT_RUN pDat;

	pMem = vNewParts(pHandle);	//部品データエリア確保
	/* NULLチェック 2001.08.09 */
	if ( pMem == NULL ){
		return( NULL );
	}
	pDat = (PPARTS_STRUCT_RUN)pMem;
	pDat->nFontNum = (short *)calloc(IPSSGetLanguageNum(pHandle)*2,sizeof(short));		// On,Off用
	if ( pDat->nFontNum == NULL ){
		if ( pDat->pCaption ) free( pDat->pCaption );
		if ( pDat->ppFieldAttributes ) free( pDat->ppFieldAttributes );
		free( pDat );
		return( NULL );
	}

	return(pMem);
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
void DBT_IPPIDeleteParts(void* pHandle)	//(i)部品ハンドル
#else
void IPPIDeleteParts(void* pHandle)	//(i)部品ハンドル
#endif
{
	void* pMem;
	PPARTS_STRUCT_RUN pDat;
	int i,lang;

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
		lang = IPSSGetLanguageNum(pHandle);
		if(pDat->ppFieldAttributes){		// 2000.2.7 Bugfix
			for(i = 0; i < lang; i++) {
				if(pDat->ppFieldAttributes[i] != NULL)
					free(pDat->ppFieldAttributes[i]);
				if(pDat->ppFieldAttributes3d[i] != NULL)
					free(pDat->ppFieldAttributes3d[i]);
			}
			free(pDat->ppFieldAttributes);
		}
		if(pDat->nFontNum) free(pDat->nFontNum);
		int i,j;
		for(i=0;i<MAC_NUM;i++){
			for(j=0;j<2;j++){
				if(pDat->dMacro[i][j].pBuf)
					free(pDat->dMacro[i][j].pBuf);
			}
		}
		if(pDat->pnumrUnit) free(pDat->pnumrUnit);

#ifdef _LINUX
		/* データ領域を開放する */
		IPSSAccessDBlock(pHandle,99,pDat->nBlockNo);
#endif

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
BOOL DBT_IPPIOnCommand(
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
		_stprintf(((PIPPI_PARTSINFO)pResult)->pszBitMap,(""));	//(o)DLLリソースに含まれるビットマップ名を返します。
		((PIPPI_PARTSINFO)pResult)->szVersion = MY_PARTS_VERSION;		//(o)部品バージョン
		_stprintf(((PIPPI_PARTSINFO)pResult)->szName,("ﾃﾞｰﾀﾌﾞﾛｯｸﾃｰﾌﾞﾙ"));	//(o)部品の説明
#else /* _LINUX*/
		_tcscpy(((PIPPI_PARTSINFO)pResult)->pszBitMap,_T(""));	//(o)DLLリソースに含まれるビットマップ名を返します。
																			//   (ビットマップは、32*32ドットのものとしてください)
		((PIPPI_PARTSINFO)pResult)->szVersion = MY_PARTS_VERSION;			//(o)部品バージョン
		_tcscpy(((PIPPI_PARTSINFO)pResult)->szName,_T("ﾃﾞｰﾀﾌﾞﾛｯｸﾃｰﾌﾞﾙ"));			//(o)部品の説明
#endif /* _LINUX*/
		break;
	case IPPI_COMMAND_GET_PARTS_NAME :			//部品識別名称取得要求
#ifdef _LINUX
		_stprintf((TCHAR*)pResult,("DTBL"));
#else /* _LINUX*/
		_tcscpy((TCHAR*)pResult,_T("DTBL"));
#endif /* _LINUX*/
		break;
	case IPPI_COMMAND_READ_PARTS :				//部品データのファイル読込み要求
		{

		PPARTS_STRUCT_RUN pDat;
		pDat = (PPARTS_STRUCT_RUN)IPSSGetMyData(pHandle);

		*((long*)pResult) = vFread(pHandle,(FILE*)lParam,pDat);	//部品データロード
		}
		break;
	case IPPI_COMMAND_INIT_PARTS :				//部品初期化要求
		bFlag = DBT_InitParts( pHandle, wParam, lParam, pResult);
		break;
	case IPPI_COMMAND_QUIT_PARTS :				//部品終了処理要求
		bFlag = DBT_QuitParts( pHandle, wParam, lParam, pResult);
		break;
	case IPPI_COMMAND_SET_DEVICE_DEFAULT :		//部品使用デバイス初期化処理要求
		bFlag = DBT_SetDeviceDefault( pHandle, wParam, lParam, pResult);
		break;
	case IPPI_COMMAND_SET_DEVICE_LOCAL :		//部品使用ローカルデバイス初期化処理要求
		bFlag = DBT_SetDeviceLocal( pHandle, wParam, lParam, pResult);
		break;
	case IPPI_COMMAND_SET_DEVICE_DATA :			//部品使用デバイスモニタ値取得処理
		bFlag = DBT_SetDeviceData( pHandle, wParam, lParam, pResult);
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
	if ( pMem == NULL ){
		return( NULL );
	}
	memset(pMem,0,sizeof(PARTS_STRUCT_RUN));

	//(注)ビルダの言語数を正としてエリアを確保すること

	//銘板エリアを言語数分確保する
	lang = IPSSGetLanguageNum(pHandle);
	pCap = malloc(sizeof(PANEL_CAPTION2) * lang);
	if ( pCap == NULL ){
		free( pMem );
		return( NULL );
	}
	memset(pCap,0,sizeof(PANEL_CAPTION2) * lang);
	((PPARTS_STRUCT_RUN)pMem)->pCaption = (PPANEL_CAPTION2)pCap;

	pCap = malloc(sizeof(PPANEL_CAPTION_FIELD) * lang * 2);
	if ( pCap == NULL ){
		free( ((PPARTS_STRUCT_RUN)pMem)->pCaption );
		free( pMem );
		return( NULL );
	}
	memset(pCap, 0, sizeof(PPANEL_CAPTION_FIELD) * lang * 2);
	((PPARTS_STRUCT_RUN)pMem)->ppFieldAttributes = (PPANEL_CAPTION_FIELD *)pCap;
	((PPARTS_STRUCT_RUN)pMem)->ppFieldAttributes3d = ((PPARTS_STRUCT_RUN)pMem)->ppFieldAttributes + lang;

	((PPARTS_STRUCT_RUN)pMem)->nLang = lang;

	return(pMem);
}

static long vFread(void* pHandle,FILE* fp,void* pSrc)	//部品データロード
{
	ASSERT(pSrc != NULL);
	void *pCapSrc1,*pFontNum,*p1;
	int lang, i,j;
	PPARTS_STRUCT_RUN pBufD;
	PPANEL_CAPTION_FIELD pFieldCaption;
	PPANEL_CAPTION_FIELD *ppField;
	PPANEL_CAPTION_FIELD *ppField3d;

#ifndef _UNICODE
	TCHAR szTemp[(MAX_COMMENT+1)*2];// Y.Tsuji 95対応
#endif

	TRACE1(("Read DBLOCK TABLE\n"));
	pBufD = (PPARTS_STRUCT_RUN)pSrc;
	//銘板エリアのポインタを保存
	pCapSrc1 = (void*)pBufD->pCaption;
	pFontNum = (void*)pBufD->nFontNum;
	ppField = pBufD->ppFieldAttributes;
	ppField3d = pBufD->ppFieldAttributes3d;

	memset(pSrc,0,sizeof(PARTS_STRUCT_RUN));

#ifdef SH_4
	if(get_PANEL_DBLOCKT(pBufD,fp) != 1){
#else  /*SH_4*/
	if(IPSSfread(pBufD,sizeof(PARTS_STRUCT),1,fp) != 1){
#endif /*SH_4*/
		return -2;
	}
#ifdef CPU_BIGEND
	chg_PANEL_DBLOCKT( (void *)pBufD );
#endif /* CPU_BIGEND */

	lang = IPSSGetLanguageNum(pHandle);

	//銘板エリアをreadする
#ifdef SH_4
	get_PANEL_CAPTION2(pCapSrc1,lang,fp);
#else  /*SH_4*/
	if( IPSSfread(pCapSrc1,sizeof(PANEL_CAPTION2) * lang,1,fp) != 1) return -2;
#endif /*SH_4*/

#ifdef CPU_BIGEND /* 文字設定情報 */
{
	PANEL_CAPTION2	*pCapWk = (PANEL_CAPTION2 *)pCapSrc1;
	for( i=0 ; i<lang ; i++ ){
		IPSSChgEndianCap2( &pCapWk[i] );
	}
}
#endif /* CPU_BIGEND */

// Y.Tsuji 95対応 >>
#ifndef _UNICODE
	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR*)pBufD->szComment,
								-1, szTemp, MAX_COMMENT+1, NULL, NULL);
	_tcscpy((LPTSTR)pBufD->szComment, szTemp);

	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR*)pBufD->szLibName,
								-1, szTemp, BUTTON_LIBNAME_LENGTH+1, NULL, NULL);
	_tcscpy((LPTSTR)pBufD->szLibName, szTemp);

	for(i = 0; i < lang; i++) {
		WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR*)((PPANEL_CAPTION2)pCapSrc1)[i].font.szFontName,
											-1, szTemp, FONT_NAME_LENGTH+1, NULL, NULL);
		_tcscpy(((PPANEL_CAPTION2)pCapSrc1)[i].font.szFontName, szTemp);
	}
#endif
// << Y.Tsuji 95対応

	pBufD->pCaption = (PPANEL_CAPTION2)pCapSrc1;
	pBufD->nFontNum = (short *)pFontNum;
	if(pBufD->szLibName[0] ){	// 拡張ＤＬＬが設定されている
		// read
		if(pBufD->dwUserDataSize > 0){
			pBufD->pvUserData = malloc(pBufD->dwUserDataSize);
			if(pBufD->pvUserData == NULL) return -2;	// no memory
			if(IPSSfread(pBufD->pvUserData,pBufD->dwUserDataSize,1,fp) != 1) return -1;
		}
	} else {
		pBufD->dwUserDataSize = 0;
	}
	// Read Macro
	for(i=0;i<MAC_NUM;i++){
		for(j=0;j<2;j++){
			if(pBufD->dMacro[i][j].ulByteSize > 0){
				p1 = (void *)malloc(pBufD->dMacro[i][j].ulByteSize);
				if(p1 == NULL) return -1;
				pBufD->dMacro[i][j].pBuf = p1;
				if(IPSSfread(pBufD->dMacro[i][j].pBuf,pBufD->dMacro[i][j].ulByteSize,1,fp) != 1) return -1;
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
	// フィールド情報
	TRACE1(("DBT : Filed Cnt = %d\n", pBufD->nField));
	if(pBufD->nField > 0) {
		for(i = 0; i < lang; i++) {
/* XXX */
			pFieldCaption = (PPANEL_CAPTION_FIELD)malloc(sizeof(PANEL_CAPTION_FIELD) * (pBufD->nField+1));
#ifdef SH_4
			if(get_PANEL_CAPTION_FIELD(pFieldCaption,(pBufD->nField+1),fp) != 1) {
#else
			if(IPSSfread(pFieldCaption, sizeof(PANEL_CAPTION_FIELD) * (pBufD->nField+1),1, fp) != 1) {
#endif /*SH_4*/
				free(pFieldCaption);
				return -1;
			}
#ifdef CPU_BIGEND /* フィールドタイトル情報 */
{
			short n;
			for( n=0 ; n<(pBufD->nField+1) ; n++ ){
				chg_PANEL_CAPTION_FIELD( &pFieldCaption[n] );
			}
}
#endif /* CPU_BIGEND */
			ppField[i] = pFieldCaption;
		}
		for(i = 0; i < lang; i++) {
/* XXX */
			pFieldCaption = (PPANEL_CAPTION_FIELD)malloc(sizeof(PANEL_CAPTION_FIELD) * pBufD->nDispRec);
#ifdef SH_4
			if(get_PANEL_CAPTION_FIELD(pFieldCaption,pBufD->nDispRec,fp) != 1) {
#else
			if(IPSSfread(pFieldCaption, sizeof(PANEL_CAPTION_FIELD) * pBufD->nDispRec,1, fp) != 1) {
#endif /*SH_4*/
				free(pFieldCaption);
				return -1;
			}
#ifdef CPU_BIGEND /* フィールドタイトル情報（NS未使用）*/
{
			short n;
			for( n=0 ; n<pBufD->nDispRec ; n++ ){
				chg_PANEL_CAPTION_FIELD( &pFieldCaption[n] );
			}
}
#endif /* CPU_BIGEND */
			ppField3d[i] = pFieldCaption;
		}

		pBufD->ppFieldAttributes = ppField;
		pBufD->ppFieldAttributes3d = ppField3d;
	} else {
		pBufD->ppFieldAttributes = NULL;
		pBufD->ppFieldAttributes3d = NULL;
	}


	PPANEL_DBLOCK_RUN pData = (PPANEL_DBLOCK_RUN)IPSSGetDBlockData(pHandle);
	PPANEL_DBLOCK_FILE pFile = NULL;
	pBufD->pFile = NULL;
	pBufD->pField = NULL;
	pBufD->pRun = NULL;
	TRACE1(("DBT : pData = %p\n", pData));
	if(pData && pData->pFile && pBufD->nBlockNo < pData->head.lItemNum){
		pFile = &pData->pFile[pBufD->nBlockNo];
		TRACE1(("DBT : pFile = %p\n", pFile));
		pBufD->pFile = pFile;
		TRACE1(("DBT : pField = %p\n", pFile->pField));
#if DEBUGMASK & DEBUG1
		if ( pFile ){
			printf("DBT : item.nFieldSize = %d\n", pFile->item.nFieldSize);
		}
#endif
		pBufD->pField = pFile->pField;
		pBufD->pRun = pFile->pRun;
		if(pFile->item.nFieldSize > 0){
			NUM_NUM_RUN *pn;
			pn = (NUM_NUM_RUN*)malloc(sizeof(NUM_NUM_RUN)*3*pFile->item.nFieldSize);
			if(pn == NULL) return -1;
			memset(pn,0,sizeof(NUM_NUM_RUN)*3*pFile->item.nFieldSize);
			pBufD->pnumrUnit = pn;
			pBufD->pnumrUVal = &pn[pFile->item.nFieldSize];
			pBufD->pnumrLVal = &pn[pFile->item.nFieldSize*2];
		}
	}
	TRACE1(("DBT : Data Read OK!\n"));

	return( 0 );
}
