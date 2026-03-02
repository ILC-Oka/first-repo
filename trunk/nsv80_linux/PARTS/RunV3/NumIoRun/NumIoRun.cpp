// @(h) NumIoRun.cpp
// @(s) 
//		数値表示＆入力部品のメンバ関数群
//		本ファイルはINTAPANEL RUNの
//		メンバ部品に関する関数群を集めたものである。
//

// 修正履歴: 02/07/29 Ishihara 圧縮画面ﾌｧｲﾙ展開処理改良(Comp_Fread.hを追加)


#include "partscommoninclude.h"
#include "_NumIo.h"
#include "NumIoRun.h"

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
void* NUM_IPPINewParts(void* pHandle)	//(o)部品ハンドル
#else
void* IPPINewParts(void* pHandle)	//(o)部品ハンドル
#endif
{
	void* pMem;
	PPANEL_NUM_RUN pDat;

	pMem = vNewParts(pHandle);	//部品データエリア確保
	if( pMem == NULL ) goto MEMORY_ERR;
	pDat = (PPANEL_NUM_RUN)pMem;
	pDat->nFontNum = (short *)calloc(IPSSGetLanguageNum(pHandle),sizeof(short));
	if( pDat->nFontNum == NULL ) goto MEMORY_ERR;

	return(pMem);
MEMORY_ERR:
	if( pMem ){
		if ( ((PPANEL_NUM_RUN)pMem)->pCaption ) free( ((PPANEL_NUM_RUN)pMem)->pCaption );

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
void NUM_IPPIDeleteParts(void* pHandle)	//(i)部品ハンドル
#else
void IPPIDeleteParts(void* pHandle)	//(i)部品ハンドル
#endif
{
	void* pMem;
	PPANEL_NUM_RUN pDat;

	pMem = IPSSGetMyData(pHandle);

	if(pMem != NULL)
	{
		pDat = (PPANEL_NUM_RUN)pMem;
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
		for(i=0;i<4;i++){
			for(j=0;j<2;j++){
				if(pDat->dMacro[i][j].pBuf)
					free(pDat->dMacro[i][j].pBuf);
			}
		}
		// todo 1. NSV6.1: 拡張情報開放
		if( pDat->nOption && pDat->pOption){
			for(i=0;i<3;i++){
				for(j=0;j<2;j++){
					if(pDat->pOption->dOptMacro[i][j].pBuf)
						free(pDat->pOption->dOptMacro[i][j].pBuf);
				}
			}
			free(pDat->pOption);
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
///////////////////////////////////////////////////////////////////////////
/**
* 部品に対する処理コマンドを実行する\n
*
* @param	void	*pHandle	I : 部品ハンドル
* @param	int		wParam		I : IPPIメッセージ番号
* @param	void	*lParam		I : メッセージのパラメータ格納エリア
* @param	void	*pResult	O : 結果格納エリア\n
*								[wParam=IPPI_COMMAND_GET_INPUTNO]\n
*								  入力フォーカス移動順序の番号\n
*
* @return	BOOL  	TRUE :処理した\n
*					FALSE:処理してない\n
*						  IPPI_COMMAND_GET_PARTS_INFOとIPPI_COMMAND_GET_PARTS_NAMEは
*						  常にFALSE
*
* @see	PB_IPPIOnEvent
*/
#ifdef _LINUX
BOOL NUM_IPPIOnCommand(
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
		((PIPPI_PARTSINFO)pResult)->szVersion = 200;		//(o)部品バージョン
		_stprintf(((PIPPI_PARTSINFO)pResult)->szName,("数値表示＆入力"));	//(o)部品の説明
#else /* _LINUX */
		_tcscpy(((PIPPI_PARTSINFO)pResult)->pszBitMap,_T("bitmap2.bmp"));	//(o)DLLリソースに含まれるビットマップ名を返します。
																			//   (ビットマップは、32*32ドットのものとしてください)
		((PIPPI_PARTSINFO)pResult)->szVersion = 200;						//(o)部品バージョン
		_tcscpy(((PIPPI_PARTSINFO)pResult)->szName,_T("数値表示＆入力"));			//(o)部品の説明
#endif /* _LINUX */
		break;
	case IPPI_COMMAND_GET_PARTS_NAME :			//部品識別名称取得要求
#ifdef _LINUX
		_stprintf((TCHAR*)pResult,("NUM"));
#else /* _LINUX */
		_tcscpy((TCHAR*)pResult,_T("NUM"));
#endif /* _LINUX */
		break;
	case IPPI_COMMAND_READ_PARTS :				//部品データのファイル読込み要求
		{
		
		PPANEL_NUM_RUN pDat;
		pDat = (PPANEL_NUM_RUN)IPSSGetMyData(pHandle);
		
		*((long*)pResult) = vFread(pHandle,(FILE*)lParam,pDat);	//部品データロード
		}
		break;
	case IPPI_COMMAND_INIT_PARTS :				//部品初期化要求
		bFlag = NUM_InitParts( pHandle, wParam, lParam, pResult);
		break;
	case IPPI_COMMAND_QUIT_PARTS :				//部品終了処理要求
		bFlag = NUM_QuitParts( pHandle, wParam, lParam, pResult);
		break;
	case IPPI_COMMAND_SET_DEVICE_DEFAULT :		//部品使用デバイス初期化処理要求
		bFlag = NUM_SetDeviceDefault( pHandle, wParam, lParam, pResult);
		break;
	case IPPI_COMMAND_SET_DEVICE_LOCAL :		//部品使用ローカルデバイス初期化処理要求
		bFlag = NUM_SetDeviceLocal( pHandle, wParam, lParam, pResult);
		break;
	case IPPI_COMMAND_SET_DEVICE_DATA :			//部品使用デバイスモニタ値取得処理
		bFlag = NUM_SetDeviceData( pHandle, wParam, lParam, pResult);
		break;
	case IPPI_COMMAND_GET_INPUTNO :				//NSV5:部品の入力順序取得
		{
		PPANEL_NUM_RUN pDat;
		pDat = (PPANEL_NUM_RUN)IPSSGetMyData(pHandle);
		/* 無効・入力禁止・非表示の場合はフォーカス移動対象としない */
		if ( IPSSIsNumrDisp(&pDat->numrCtrlValid) == 0 || 
			 IPSSIsCtrlFlag(&pDat->numrCtrlInput,pDat->nIndirectInput) == 0 ||
			 IPSSIsCtrlFlag(&pDat->numrCtrlDisp, pDat->nIndirectDispAll) == 0 ){
			break;
		}
		*((short*)pResult) = (short)pDat->wInputNo;
		}
		break;
	case IPPI_COMMNAD_CHECK_INPUTTYPE :			//[APT05-048] 入力方法チェック 2005.10.25
		int WINAPI IPSSGetInputMode(void *);
		PPANEL_NUM_RUN pDat;
		short nTempInput;
		
		pDat = (PPANEL_NUM_RUN)IPSSGetMyData(pHandle);		
		nTempInput = ( pDat->nOpenPopup == 0 )		&&	/// ﾎﾟｯﾌﾟｱｯﾌﾟ入力でない
					 ( IPSSGetInputMode( pHandle ) == 1 )	&&	/// ｼｽﾃﾑﾃﾝｷｰでない
					 ( pDat->nTempInput == 1 );			/// ﾃﾝﾎﾟﾗﾘ入力あり
		*( ( WORD* )pResult ) = 0x0000 | ( 0x0001 * nTempInput );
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

	pMem = malloc(sizeof(PANEL_NUM_RUN));
/*KIMURA 2000/10/26 メモリ不足対応 start*/
	if( pMem == NULL ) goto MEMORY_ERR;
	memset(pMem,0,sizeof(PANEL_NUM_RUN));
	
	//
	//(注)ビルダの言語数を正としてエリアを確保すること
	//
	
	//銘板エリアを言語数分確保する
	lang = IPSSGetLanguageNum(pHandle);
	pCap = malloc(sizeof(PANEL_CAPTION2) * lang);
	if( pCap == NULL ) goto MEMORY_ERR;
	memset(pCap,0,sizeof(PANEL_CAPTION2) * lang);
	((PPANEL_NUM_RUN)pMem)->pCaption = (PPANEL_CAPTION2)pCap;

	((PPANEL_NUM_RUN)pMem)->nLang = lang;

	return(pMem);
MEMORY_ERR:
	if( pMem ){
		if ( pCap ) free( pCap );
		free( pMem );
	}
	return(NULL);
/*KIMURA 2000/10/26 メモリ不足対応 end*/
}

//////////////////////////////////////////////////////////////////////////////
/**
* vFreadの説明\n
*   画面読出し時に数値部品のデータ読出しを行なうために呼ばれる関数\n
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
* @see	NUM_IPPIOnCommand
* @todo 1. [NSV6.1]拡張情報が設定されている場合、拡張情報を読み出す
* @todo 2. 2006.02.23 [APT05-092] 折れ線ｸﾞﾗﾌの横展開
*/
static long vFread(void* pHandle,FILE* fp,void* pSrc)	//部品データロード
{
	void *pCapSrc1,*pFontNum,*p1;
	int lang, i,j;
	PPANEL_NUM pBuf;
	PPANEL_NUM_RUN pBufD;
	char *s,*d;
	
	ASSERT(pSrc != NULL);

	//銘板エリアのポインタを保存
	pCapSrc1 = (void*)((PPANEL_NUM_RUN)pSrc)->pCaption;
	pFontNum = (void*)((PPANEL_NUM_RUN)pSrc)->nFontNum;
	
	memset(pSrc,0,sizeof(PANEL_NUM_RUN));
	
	LONG l=sizeof( PANEL_NUM );

	//ワークへロードする
	pBuf = (PPANEL_NUM)malloc(sizeof(PANEL_NUM));
	if(pBuf == NULL) return(-1);	// error
	// todo 1. NSV6.1 OPTION情報ﾎﾟｲﾝﾀ分読出しｻｲｽﾞから引いておく
#ifdef SH_4
	if(get_PANEL_NUM(pBuf,fp) != 1){
#else
#ifdef _OLD_FILE
	if(fread(pBuf,sizeof(PANEL_NUM)- sizeof(PPANEL_NUM_OPTION),1,fp) != 1){
#else
	if(IPSSfread(pBuf,sizeof(PANEL_NUM)- sizeof(PPANEL_NUM_OPTION),1,fp) != 1){
#endif
#endif /*SH_4*/
		free(pBuf);
		return -2;
	}
#ifdef CPU_BIGEND
	chg_PANEL_NUM( (void *)pBuf );
#endif /* CPU_BIGEND */

	// BLD data -> RUN data
	pBufD = (PPANEL_NUM_RUN)pSrc;
	s = (char *)pBuf;
	d = (char *)pBufD;
	for(;d < (char *)(&pBufD->numrData);)
		*d++ = *s++;
	s = (char *)(&pBuf->addressFlicker);
	d = (char *)(&pBufD->addressFlicker);
	for(;d < (char *)(&pBufD->numrFlicker);)
		*d++ = *s++;
	free(pBuf);
	
	/// todo 1. NSV6.1: 拡張情報読出し
	/// todo 2. ﾊﾞｰｼﾞｮﾝが610以降のみ対応する
	WORD wVersion = IPSSGetVersionInfo( pHandle );
	if( wVersion>=0x610 && pBufD->nOption ){
		PPANEL_NUM_OPTION	pOption;
		pOption = (PPANEL_NUM_OPTION)malloc(sizeof(PANEL_NUM_OPTION));
		if(pOption == NULL) { return(-1); }
		memset(pOption,0,sizeof(PANEL_NUM_OPTION));
#ifdef SH_4
		if(get_PANEL_NUM_OPTION(pOption,fp) != 1){
#else
		if(IPSSfread(pOption,sizeof(PANEL_NUM_OPTION),1,fp) != 1){
#endif /*SH_4*/
			free(pOption);
			return -2;
		}
#ifdef CPU_BIGEND
		chg_PANEL_NUM_OPTION( (void *)pOption );
#endif /* CPU_BIGEND */
		pBufD->pOption=pOption;
	}else{
		pBufD->nOption = 0;
		pBufD->pOption=NULL;
	}
	
	lang = IPSSGetLanguageNum(pHandle);
	//銘板エリアをreadする
#ifdef SH_4
	/* 言語数チェック追加 2001.11.21 T.Shimizu */
	if( lang > pBufD->nLang ){
		if( get_PANEL_CAPTION2(pCapSrc1,pBufD->nLang,fp) != 1) return -2;
	} else {
		if( get_PANEL_CAPTION2(pCapSrc1,lang,fp) != 1) return -2;
	}
#else
#ifdef _OLD_FILE
	if( fread(pCapSrc1,sizeof(PANEL_CAPTION2) * lang,1,fp) != 1) return -2;
#else
	if( IPSSfread(pCapSrc1,sizeof(PANEL_CAPTION2) * lang,1,fp) != 1) return -2;
#endif
#endif /*SH_4*/
#ifdef CPU_BIGEND
{
	PANEL_CAPTION2 *pCap = (PANEL_CAPTION2 *)pCapSrc1;
	for( i=0 ; i < lang ; i++ ){
		IPSSChgEndianCap2( (PANEL_CAPTION2 *)&pCap[i] );
	}
}
#endif /* CPU_BIGEND */

	((PPANEL_NUM_RUN)pSrc)->pCaption = (PPANEL_CAPTION2)pCapSrc1;
	((PPANEL_NUM_RUN)pSrc)->nFontNum = (short *)pFontNum;
	if(((PPANEL_NUM_RUN)pSrc)->szLibName[0] ){	// 拡張ＤＬＬが設定されている
		// read
		if(((PPANEL_NUM_RUN)pSrc)->dwUserDataSize > 0){
			((PPANEL_NUM_RUN)pSrc)->pvUserData = malloc(((PPANEL_NUM_RUN)pSrc)->dwUserDataSize);
			if(((PPANEL_NUM_RUN)pSrc)->pvUserData == NULL) return -2;	// no memory
#ifdef _OLD_FILE
			if(fread(((PPANEL_NUM_RUN)pSrc)->pvUserData,((PPANEL_NUM_RUN)pSrc)->dwUserDataSize,1,fp) != 1) return -1;
#else
			if(IPSSfread(((PPANEL_NUM_RUN)pSrc)->pvUserData,((PPANEL_NUM_RUN)pSrc)->dwUserDataSize,1,fp) != 1) return -1;
#endif
		}
	} else {
		((PPANEL_NUM_RUN)pSrc)->dwUserDataSize = 0;
	}

	// Read Macro
	pBufD = (PPANEL_NUM_RUN)pSrc;
	for(i=0;i<4;i++){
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
	// todo 1. NSV6.1: 拡張情報用マクロ読出し
	if( pBufD->nOption && pBufD->pOption ){
		PPANEL_NUM_OPTION	pOption=pBufD->pOption;
		for(i=0;i<3;i++){
			for(j=0;j<2;j++){
				pOption->dOptMacro[i][j].pBuf = NULL;
				if(pOption->dOptMacro[i][j].ulByteSize > 0){
					if( j== 0 ) {
						if( fseek(fp,pOption->dOptMacro[i][j].ulByteSize,SEEK_CUR) != 0 ) { return -1; }
					} else {
						p1 = (void *)malloc(pOption->dOptMacro[i][j].ulByteSize);
						if(p1 == NULL) return -1;
						pOption->dOptMacro[i][j].pBuf = p1;
						if(IPSSfread(pOption->dOptMacro[i][j].pBuf,pOption->dOptMacro[i][j].ulByteSize,1,fp) != 1) { return -1;}
#ifdef CPU_BIGEND
						chg_MACRO_OBJ( (long)pOption->dOptMacro[i][j].ulByteSize, pOption->dOptMacro[i][j].pBuf );
#endif
					}
				}
			}
		}
	}		

	return 0;
}
