// @(h) AlmHist.cpp	 ver 1.01 ( '01.02.20 S.Nakata )
// @(h) AlmHist.cpp  s.nakamura 2000.10.4 SW通知でBCD変換を追加 
// @(h) AlmHist.cpp

// 修正履歴 2000.11.15 T.Shimiz 削除ｱｲｺﾝ押下時に表示最大行以上が選択されていたら削除しない
// 修正履歴 2001.02.20 S.Nakata 英語版対応(暫定)

#include "partscommoninclude.h"
#include "StructAlmHist.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

#ifdef _LINUX
static short SetAlarmMentenanceInfoForAlmHist(void* pHandle, int wParam, void* lParam,void* pResult);
static BOOL InitParts( void* pHandle, int wParam, void* lParam, void* pResult);
static BOOL QuitParts( void* pHandle, int wParam, void* lParam, void* pResult);
static BOOL SetDeviceDefault( void* pHandle, int wParam, void* lParam,	void* pResult);
static BOOL SetDeviceLocal( void* pHandle, int wParam, void* lParam, void* pResult);
static BOOL SetDeviceData(	void* pHandle, int wParam, void* lParam, void* pResult);
static BOOL ReadParts(	void* pHandle, int wParam, void* lParam, void* pResult);
#endif //_LINUX

#ifdef CPU_BIGEND
void IPSSChgEndianCap2( PANEL_CAPTION2 *Cap2 );
#endif


#ifdef _LINUX
void* ALH_IPPINewParts(
#else
void* IPPINewParts(
#endif
	void* pHandle)	//(o)部品ハンドル
{
	PPANEL_ALMHIST_RUN	pMem;
	WORD wNum = IPSSGetLanguageNum( pHandle );
		
	pMem = (PPANEL_ALMHIST_RUN)malloc(sizeof(PANEL_ALMHIST_RUN));
/*KIMURA 2000/10/26 メモリ不足対応 start*/
	if( pMem == NULL ) goto MEMORY_ERR;
	memset(pMem,0,sizeof(PANEL_ALMHIST_RUN));

	pMem->pCaption = (PANEL_CAPTION2*)calloc(wNum, sizeof(PANEL_CAPTION2));
	if( pMem->pCaption == NULL ) goto MEMORY_ERR;
	pMem->wDateFormat = (WORD*)calloc(wNum, sizeof(WORD));
	if( pMem->wDateFormat == NULL ) goto MEMORY_ERR;
	pMem->wTimeFormat = (WORD*)calloc(wNum, sizeof(WORD));
	if( pMem->wTimeFormat == NULL ) goto MEMORY_ERR;
	pMem->nFontNum = (short*)calloc( wNum,sizeof(short) );
	if( pMem->nFontNum == NULL ) goto MEMORY_ERR;

	return((LPVOID)pMem);
MEMORY_ERR:
	if( pMem ){
		if ( pMem->pCaption ) free( (LPVOID)pMem->pCaption );
		if ( pMem->wDateFormat ) free( (LPVOID)pMem->wDateFormat );
		if ( pMem->wTimeFormat ) free( (LPVOID)pMem->wTimeFormat );
		if ( pMem->nFontNum ) free( pMem->nFontNum );
		free( pMem );
	}
	return(NULL);
/*KIMURA 2000/10/26 メモリ不足対応 end*/
}

//////////////////////////////////////////////////////////////////////////////
/**
* ALH_IPPIDeletePartsの説明\n
*   画面クローズ(切替)時にONOFFボタン部品のデータを削除するために呼ばれる関数\n
*   確保した部品データエリアを解放する\n
*
* @param void			*pHandle	I:部品ハンドル
*
* @return	なし\n
*
* @see	PNLDeleteDllPartsData, PNLLoadDllPartsData(読込み失敗時)
* @todo 1.	2007.01.17 [NSV700] 拡張情報追加 \n
*/
#ifdef _LINUX
void ALH_IPPIDeleteParts(
#else
void IPPIDeleteParts(
#endif
	void* pHandle)	//(i)部品ハンドル
{
	PPANEL_ALMHIST_RUN	pMem;
	int i,j;
	pMem = (PPANEL_ALMHIST_RUN)pHandle;
	pMem = (PPANEL_ALMHIST_RUN)IPSSGetMyData( pHandle );
	if ( pMem != NULL ){
		if ( pMem->pCaption ) free( (LPVOID)pMem->pCaption );
		if ( pMem->wDateFormat ) free( (LPVOID)pMem->wDateFormat );
		if ( pMem->wTimeFormat ) free( (LPVOID)pMem->wTimeFormat );
		if ( pMem->nFontNum ) free( pMem->nFontNum );
		for(i=0;i<2;i++){
			for(j=0;j<2;j++){
				if(pMem->dMacro[i][j].pBuf && pMem->dMacro[i][j].ulByteSize > 0)	// 00.10.18 K.Konomi free失敗を避けるため
					free(pMem->dMacro[i][j].pBuf);
			}
		}
		if( pMem->pCsvAlarm)
			free(pMem->pCsvAlarm);

		/* todo 1. 拡張情報有りの場合、拡張情報を破棄する */
		if( pMem->nOption && pMem->pOption ){
			free( pMem->pOption );
			pMem->pOption = NULL;
		}

		free((LPVOID)pMem);		
	}
}

/**
 アラーム履歴部品の初期化処理

 @param	pHandle <BR>
					I: 部品ハンドルのポインタ<BR>
 @param	partsData<BR>
					I: アラーム履歴部品情報<BR>

 @return	void
 @note		

 @todo 1.	2008.01.22 [NSV700M]ﾗﾀﾞｰﾓﾆﾀ強化対応　部品初期化ﾌﾗｸﾞON
 @todo 2.	2010.05.24 [NSV823B] 初回描画時カーソルフラグを初期化
*/
static BOOL InitParts(
		void*	pHandle,	//(i)部品ハンドル
		int		wParam,		//(i)メッセージ番号
		void*	lParam,		//(i)メッセージのパラメータ格納エリア
		void*	pResult)	//(o)結果格納エリア
{
	int i,nLang;
	PPANEL_ALMHIST_RUN	pMem		= NULL;
	pMem = (PPANEL_ALMHIST_RUN)IPSSGetMyData( pHandle );

	nLang = IPSSGetLanguageNum(pHandle);
	for( i = 0; i < nLang; i++ ){
		pMem->nFontNum[i] = 0;
	}

	if( pMem->nBlink > 0 ){
		if( pMem->addrBlink.nType == TYPE_WORD)		// 2000.2.11 Bugfix
			IPSSPartsStartFlicker(pHandle, pMem->nBlink ); 
	}

	pMem->nState = 0;
	pMem->nChanged = 0;
	pMem->nOverlap = 0;
	pMem->nDisp = 0;
	pMem->nBlinkOnOff = 0;
	pMem->nHeadAlarm = -1;
	pMem->nTop = 0;
	pMem->nSelect = ALLCANCEL;
	//todo 1.
	pMem->nInitializeParts = 1;
	// todo 2.
	pMem->bCursolInitial = true;
	
	pMem->nSortOrder = pMem->nOrder;
	pMem->pCsvAlarm = NULL;
	pMem->nDispAll = 1;			//  最初は全部表示 2000.11.28

	/* NSV62:追加した変数の初期化 */
	pMem->nMessagePosX  = -1;	// ﾒｯｾｰｼﾞﾎﾞｯｸｽを表示するためのX座標
	pMem->nMessageIndex = -1;	// ﾀｯﾁ時にｾｯﾄしたﾒｯｾｰｼﾞを描画更新時に表示するﾌﾗｸﾞ
								//   (ｱﾗｰﾑﾒｯｾｰｼﾞのｲﾝﾃﾞｯｸｽをｾｯﾄする)

	return TRUE;
}

static BOOL QuitParts( 
		void* pHandle,	//(i)部品ハンドル
		int wParam,		//(i)メッセージ番号
		void* lParam,	//(i)メッセージのパラメータ格納エリア
		void* pResult)	//(o)結果格納エリア
{
	PPANEL_ALMHIST_RUN partsData;
	void* pMem;

	pMem = IPSSGetMyData(pHandle);
	partsData = (PPANEL_ALMHIST_RUN)pMem;
	IPSSCallUserDllFunc(pHandle,IPPI_DLL_QUIT,partsData->szLibName,0);
	return TRUE;
}


//////////////////////////////////////////////////////////////////////////////
/**
* ALH_IPPIOnCommandの説明\n
*   アラーム／イベントサマリ・履歴部品ｺﾏﾝﾄﾞ処理\n
*
* @param void			*pHandle	I:部品ハンドル
* @param int			wParam		I:メッセージ番号
* @param void			*lParam		I:メッセージのパラメータ格納エリア
* @param void			*pResult	O:結果格納エリア
*
* @return	FALSE\n
*
* @todo 1.	2007.10.18 [NSV700M]松下PDP対応ラダーモニター起動改善 \n
*/
#ifdef _LINUX
BOOL ALH_IPPIOnCommand(
#else
BOOL IPPIOnCommand(
#endif
		void*	pHandle,	//(i)部品ハンドル
		int		wParam,		//(i)メッセージ番号
		void*	lParam,		//(i)メッセージのパラメータ格納エリア
		void*	pResult)	//(o)結果格納エリア
{
	BOOL bFlag = 0;
	switch(wParam){
		case IPPI_COMMAND_GET_PARTS_INFO :			//部品情報取得要求
			_stprintf(((PIPPI_PARTSINFO)pResult)->pszBitMap,(""));		//(o)DLLリソースに含まれるビットマップ名を返します。
			((PIPPI_PARTSINFO)pResult)->szVersion = 200;				//(o)部品バージョン
			_stprintf(((PIPPI_PARTSINFO)pResult)->szName,(""));			//(o)部品の説明
			break;

		case IPPI_COMMAND_GET_PARTS_NAME :			//部品識別名称取得要求
			_stprintf((TCHAR*)pResult,("ALS"));
			break;
		case IPPI_COMMAND_SET_DEVICE_DEFAULT:
			SetDeviceDefault( pHandle, wParam, lParam, pResult);
			break;
		case IPPI_COMMAND_SET_DEVICE_LOCAL:
			SetDeviceLocal( pHandle, wParam, lParam, pResult);
			break;
		case IPPI_COMMAND_SET_DEVICE_DATA:
			bFlag = SetDeviceData( pHandle, wParam, lParam, pResult);
			break;
		case IPPI_COMMAND_READ_PARTS:
			*((long*)pResult) = ReadParts( pHandle, wParam, lParam, pResult); 
			break;
		case IPPI_COMMAND_INIT_PARTS:
			InitParts(  pHandle, wParam, lParam, pResult); 
			break;
		case IPPI_COMMAND_QUIT_PARTS:
			QuitParts(  pHandle, wParam, lParam, pResult); 
			break;
		//todo 1. 2007.10.18
		case IPPI_COMMAND_SET_ALMHISTINFO:
			SetAlarmMentenanceInfoForAlmHist(pHandle, wParam, lParam, pResult);
			break;
	}

	return bFlag;
}

//////////////////////////////////////////////////////////////////////////////
/**
* ReadPartsの説明\n
*   部品のデータ読出しを行なうために呼ばれる関数\n
*   部品の基本情報はNewPartsで確保された領域に読み込む\n
*   拡張情報や文字列やマクロ等の付加情報はここで確保する\n
*
* @param void			*pHandle	I:部品ハンドル
* @param int			wParam		I:メッセージ番号
* @param void*			*lParam		I:ファイルポインタ
* @param void*			*pResult	O:結果格納先
*
* @return	 0:正常終了 \n
*			-1:メモリ領域確保失敗、ユーザ関数取得異常、マクロ読み出し\n
*			-2:その他ファイル読み出し異常 \n
*
* @todo 1.	2007.01.17 [NSV700] 拡張情報追加 \n
*/
static BOOL ReadParts( 
			void*	pHandle,	//(i)部品ハンドル
			int		wParam,		//(i)メッセージ番号
			void*	lParam,		//(i)メッセージのパラメータ格納エリア
			void*	pResult)	//(o)結果格納エリア
{
	PPANEL_CAPTION2 pCapSrc;
	void *pCapSrc1, *pDateFormat, *pTimeFormat,*p1;
	WORD *wFormat;
	int lang,i,j;
	PPANEL_ALMHIST_RUN pSrc;
#ifndef _UNICODE
	TCHAR szTemp[(MAX_COMMENT+1)*2];
#endif

	pSrc = (PPANEL_ALMHIST_RUN)IPSSGetMyData( pHandle );
	lang = IPSSGetLanguageNum(pHandle);
	
	//銘板エリアのポインタを保存
	pCapSrc1 = (void*)pSrc->pCaption;
	pDateFormat = (void*)pSrc->wDateFormat;
	pTimeFormat = (void*)pSrc->wTimeFormat;
	
	//readする
#ifdef SH_4
	get_PANEL_ALMHIST(pSrc,(FILE*)lParam);
#else
	IPSSfread(pSrc,sizeof(PANEL_ALMHIST),1,(FILE*)lParam);
#endif /*SH_4*/
#ifdef CPU_BIGEND
	chg_PANEL_ALMHIST( (void *)pSrc );
#endif /* CPU_BIGEND */
	
	/* todo 1. 拡張情報有りの場合、拡張情報を読み出す */
	WORD wVersion = IPSSGetVersionInfo( pHandle );
	if( wVersion >=0x0700 && pSrc->nOption ){
		PPANEL_ALMHIST_OPTION	pOption;
		pOption = ( PPANEL_ALMHIST_OPTION )calloc( 1, sizeof( PANEL_ALMHIST_OPTION ) );
		if( pOption == NULL ){ return -1; }		
#ifdef SH_4
		if( get_PANEL_ALMHIST_OPTION( pOption, ( FILE* )lParam ) != 1 ){
#else
		WORD wStructSize = 0;
		IPSSfread( &wStructSize, sizeof( WORD ), 1, ( FILE* )lParam ) != 1 ){
			free( pOption );
			return -2;
		}
		IPSSfseek( fp, -sizeof( WORD ), SEEK_CUR );
		if( IPSSfread( pOption, wStructSize, 1, ( FILE* )lParam ) != 1 ){
#endif /*SH_4*/
			free( pOption );
			return -2;
		}
#ifdef CPU_BIGEND
		chg_PANEL_ALMHIST_OPTION( ( void* )pOption );
#endif /* CPU_BIGEND */
		pSrc->pOption = pOption;
	} else {
		pSrc->nOption = 0;
		pSrc->pOption = NULL;
	}

	lang = IPSSGetLanguageNum(pHandle);
	
	//銘板エリアをreadする(OFF表示用)
	pCapSrc = (PPANEL_CAPTION2)pCapSrc1;
	for(i = 0;i < lang;i++)
	{
		if( i < pSrc->nLang )
		{
#ifdef SH_4
			get_PANEL_CAPTION2(&pCapSrc[i],1,(FILE*)lParam);
#else
			IPSSfread(&pCapSrc[i],sizeof(PANEL_CAPTION2),1,(FILE*)lParam);
#endif /*SH_4*/
#ifdef CPU_BIGEND
			IPSSChgEndianCap2( &pCapSrc[i] );
#endif /* CPU_BIGEND */
#ifndef _UNICODE
			TCHAR szBuffer2[256+1];
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR*)pCapSrc[i].font.szFontName, -1, szBuffer2, sizeof(szBuffer2), NULL, NULL);
			_tcscpy(pCapSrc[i].font.szFontName,szBuffer2);
#endif
		}
	}
	if( i < pSrc->nLang ){
		for(;i < pSrc->nLang ;i++)
		{
			IPSSfseek((FILE*)lParam,sizeof(PANEL_CAPTION2),SEEK_CUR );
		}
	}		

	wFormat = (WORD*)pDateFormat;
	for(i = 0;i < lang;i++)
	{
		if( i < pSrc->nLang ){
			IPSSfread(&wFormat[i],sizeof(WORD),1,(FILE*)lParam);
#ifdef CPU_BIGEND
			IPSSChgEndian16( (short *)&wFormat[i] );
#endif /* CPU_BIGEND */
		}
	}
	if( i < pSrc->nLang ){
		for(;i < pSrc->nLang ;i++)
		{
			IPSSfseek((FILE*)lParam,sizeof(WORD),SEEK_CUR );
		}
	}		

	wFormat = (WORD*)pTimeFormat;
	for(i = 0;i < lang;i++)
	{
		if( i < pSrc->nLang ){
			IPSSfread(&wFormat[i],sizeof(WORD),1,(FILE*)lParam);
#ifdef CPU_BIGEND
			IPSSChgEndian16( (short *)&wFormat[i] );
#endif /* CPU_BIGEND */
		}
	}
	if( i < pSrc->nLang ){
		for(;i < pSrc->nLang ;i++)
		{
			IPSSfseek((FILE*)lParam,sizeof(WORD),SEEK_CUR );
		}
	}		
	
#ifndef _UNICODE
	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR*)pSrc->szComment,
								-1, szTemp, MAX_COMMENT+1, NULL, NULL);
	_tcscpy((LPTSTR)pSrc->szComment, szTemp);

	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR*)pSrc->szLibName,
								-1, szTemp, BUTTON_LIBNAME_LENGTH+1, NULL, NULL);
	_tcscpy((LPTSTR)pSrc->szLibName, szTemp);
#endif

	pSrc->pCaption = (PPANEL_CAPTION2)pCapSrc1;
	pSrc->wDateFormat = (WORD*)pDateFormat;
	pSrc->wTimeFormat = (WORD*)pTimeFormat;

	// Read Macro
	for(i=0;i<2;i++){
		for(j=0;j<2;j++){
			if(pSrc->dMacro[i][j].ulByteSize > 0){
				p1 = (void *)malloc(pSrc->dMacro[i][j].ulByteSize);
				if(p1 == NULL) return -1;
				pSrc->dMacro[i][j].pBuf = p1;
				if(IPSSfread(pSrc->dMacro[i][j].pBuf,pSrc->dMacro[i][j].ulByteSize,1,(FILE*)lParam) != 1) return -1;
				if(j==0){		/* text data は不要 */
					free(p1);
					pSrc->dMacro[i][j].pBuf = NULL;
				}
#ifdef CPU_BIGEND
				else{
					chg_MACRO_OBJ( (long)pSrc->dMacro[i][j].ulByteSize, p1 );
				}
#endif
			} else {
				// [SAKAUE_2000_10_11]
				// [ポインタの初期化を実行する]
				pSrc->dMacro[i][j].pBuf = NULL;
			}
		}
	}

	//2007-03-19
	if ( hasHScroll(pSrc) == 1 ) {

		memset(pSrc->nColDispFlag, 0, 10);
		pSrc->nLeftColDisp = 1;

 		pSrc->nColDispFlag[0] = pSrc->nDispOnDtTime;
 		pSrc->nColDispFlag[1] = pSrc->nDispOffDtTime;
 		pSrc->nColDispFlag[2] = pSrc->nDispConfirmTime;
 		pSrc->nColDispFlag[3] = pSrc->nDispGroupNo;
 		pSrc->nColDispFlag[4] = pSrc->nDispClass;
 		pSrc->nColDispFlag[5] = pSrc->nDispPriority;
 		pSrc->nColDispFlag[6] = pSrc->nDispCount;
 		pSrc->nColDispFlag[7] = pSrc->nDispOption1;
 		pSrc->nColDispFlag[8] = pSrc->nDispOption2;
 		pSrc->nColDispFlag[9] = pSrc->nDispOption3;

		for (i = 0; i < 10; i++) {
			if ( i == 0 || i == 1 ) {
				if ( pSrc->nColDispFlag[i] == 0 ) {
					pSrc->nColDispCnt++;
				}
			} else {
				if ( pSrc->nColDispFlag[i] == 1 ) {
					pSrc->nColDispCnt++;
				}
			}
		}
	}

	return 0;
}
	
/**
 アラーム履歴部品に設定されたNUM_NUM_RUNを初期化する
	
 @param	void*		pHandle			I:部品ハンドル
 @param	int			wParam			I:メッセージ番号
 @param	void*		lParam			I:メッセージのパラメータ格納エリア
 @param	void*		pResult			I:結果格納エリア

 @return		BOOL
	
 @todo 1.	2010.01.22 [NSV823B] アラーム・コンテンツ連動改善
*/
static BOOL SetDeviceDefault( 
			void*	pHandle,	//(i)部品ハンドル
			int		wParam,		//(i)メッセージ番号
			void*	lParam,		//(i)メッセージのパラメータ格納エリア
			void*	pResult)	//(o)結果格納エリア
{
	PPANEL_ALMHIST_RUN pMem = (PPANEL_ALMHIST_RUN)IPSSGetMyData( pHandle );
	
	IPSSDeviceAdrCopy2NumDefault(pHandle, &pMem->numrCtrlInput,&pMem->addressCtrlInput );
	IPSSDeviceAdrCopy2NumDefault(pHandle, &pMem->numrCtrlDisp,&pMem->addressCtrlDisp );
	IPSSDeviceAdrCopy2NumDefault(pHandle, &pMem->numrCtrlAll,&pMem->addrCtrlAll );
	IPSSDeviceAdrCopy2NumDefault(pHandle, &pMem->numrColor,&pMem->addrColor );
	IPSSDeviceAdrCopy2NumDefault(pHandle, &pMem->numrBlink,&pMem->addrBlink );
	IPSSDeviceAdrCopy2NumDefault(pHandle, &pMem->numrLine,&pMem->addrLine );
	IPSSDeviceAdrCopy2NumDefault(pHandle, &pMem->numrOnOff,&pMem->addrOnOff );
	IPSSDeviceAdrCopy2NumDefault(pHandle, &pMem->numrWrite,&pMem->addrWrite );
	
	// todo 1. コンテンツ情報を登録する
	PANEL_CONTENTS_IF pnlContentsInfo = {0};
	IPSSGetContentsInfo( pHandle, IPSSGetWindowPage( pHandle ), &pnlContentsInfo );
	IPSSDeviceAdrCopy2NumDefault( pHandle, &pMem->numrContents, &pnlContentsInfo.addrContents );

	return 0;
}

/**
 アラーム履歴部品に設定されたアドレスをモニタ登録する。
	
 @param	void*		pHandle			I:部品ハンドル
 @param	int			wParam			I:メッセージ番号
 @param	void*		lParam			I:メッセージのパラメータ格納エリア
 @param	void*		pResult			I:結果格納エリア

 @return		BOOL
	
 @todo 1.	2010.01.22 [NSV823B] アラーム・コンテンツ連動改善
*/
static BOOL SetDeviceLocal( 
			void*	pHandle,	//(i)部品ハンドル
			int		wParam,		//(i)メッセージ番号
			void*	lParam,		//(i)メッセージのパラメータ格納エリア
			void*	pResult)	//(o)結果格納エリア
{
	PPANEL_ALMHIST_RUN pMem = (PPANEL_ALMHIST_RUN)IPSSGetMyData( pHandle );
	
	IPSSDeviceAdr2Local(pHandle, &pMem->numrCtrlInput,&pMem->addressCtrlInput, CHECK_BOOL );
	IPSSDeviceAdr2Local(pHandle, &pMem->numrCtrlDisp,&pMem->addressCtrlDisp, CHECK_BOOL );
	IPSSDeviceAdr2Local(pHandle, &pMem->numrCtrlAll,&pMem->addrCtrlAll, CHECK_BOOL );
	IPSSDeviceAdr2Local(pHandle, &pMem->numrColor,&pMem->addrColor, CHECK_CHANNEL );
	IPSSDeviceAdr2Local(pHandle, &pMem->numrBlink,&pMem->addrBlink, CHECK_BOOL );
	IPSSDeviceAdr2Local(pHandle, &pMem->numrLine,&pMem->addrLine, CHECK_BOOL );
	IPSSDeviceAdr2Local(pHandle, &pMem->numrOnOff,&pMem->addrOnOff, CHECK_BOOL );
	IPSSDeviceAdr2Local(pHandle, &pMem->numrWrite,&pMem->addrWrite, CHECK_CHANNEL );

	// todo 1. コンテンツ情報I/F構造体を取得する
	PANEL_CONTENTS_IF pnlContentsInfo = {0};
	IPSSGetContentsInfo(pHandle, IPSSGetWindowPage( pHandle ), &pnlContentsInfo);
	IPSSDeviceAdr2Local(pHandle, &pMem->numrContents, &pnlContentsInfo.addrContents, CHECK_CHANNEL );

	/* NSV5:B接対応(間接指定ではない時はA接扱い) */
	if( pMem->addressCtrlInput.nType < TYPE_CB ){
		pMem->nIndirectInput = 0;
	}
	if( pMem->addressCtrlDisp.nType < TYPE_CB ){
		pMem->nIndirectDisp = 0;
	}

	return 0;
}
/**
* todo 1. 00.10.24 K.Konomi APTでは文字などが周辺枠へはみ出す事もあるので枠も描く
*/
static BOOL SetDeviceData( 
			void*	pHandle,	//(i)部品ハンドル
			int		wParam,		//(i)メッセージ番号
			void*	lParam,		//(i)メッセージのパラメータ格納エリア
			void*	pResult)	//(o)結果格納エリア
{
	short nRet;
	PPANEL_ALMHIST_RUN pMem;
	WORD wData1, wData2;
	short nTemp1=0,nTemp2=0,nTemp3=0;

	pMem = (PPANEL_ALMHIST_RUN)IPSSGetMyData( pHandle );
	pMem->nDrawInside = 0;

	nRet = 0;
	
	IPSSSetNumrData( pHandle, &pMem->addressCtrlInput, &pMem->numrCtrlInput, TYPE_NON );
	// NSV5:制御フラグＢ接対応
	nTemp1 = IPSSIsCtrlFlag(&pMem->numrCtrlDisp,pMem->nIndirectDisp);
	nRet |= IPSSSetNumrData( pHandle, &pMem->addressCtrlDisp, &pMem->numrCtrlDisp, TYPE_NON );
	nTemp1 += IPSSIsCtrlFlag(&pMem->numrCtrlDisp,pMem->nIndirectDisp);

	nTemp2 = (pMem->numrCtrlAll.data.wData & 1);
	nRet |= IPSSSetNumrData( pHandle, &pMem->addrCtrlAll, &pMem->numrCtrlAll, TYPE_NON );
	nTemp2 += (pMem->numrCtrlAll.data.wData & 1);
	nTemp3 = IPSSSetNumrData( pHandle, &pMem->addrColor, &pMem->numrColor, TYPE_NON );
	nRet |= nTemp3;
	IPSSSetNumrData( pHandle, &pMem->addrWrite, &pMem->numrWrite, TYPE_NON );

	if( pMem->nBlink > 0 ){
		wData1 = wData2 = 0;		// 00.10.14 K.Konomi 初期化漏れ
		IPSSIsNumrData( &pMem->numrBlink, (void*)&wData1 );	// 前回の値
		wData1 = wData1 & 1;
		// フリッカアドレス値取得
		IPSSSetNumrData( pHandle, &pMem->addrBlink, &pMem->numrBlink, TYPE_NON );

		IPSSIsNumrData( &pMem->numrBlink, (void*)&wData2 );	// 今回の値
		wData2 = wData2 & 1;
		// フリッカ登録・フリッカ解除
		if( wData1 == 0 && wData2 == 1 )		// OFF->ON
			IPSSPartsStartFlicker( pHandle,  pMem->nBlink );
		else if( wData1 == 1 && wData2 == 0 ){	// ON-> OFF
			IPSSPartsEndFlicker( pHandle );
	//	T.Sota	一旦OFFすると二度とフリッカしない
			pMem->nBlinkOnOff = 0;
			pMem->nChanged = 1;
		}
	}

	nRet |= IPSSSetNumrData( pHandle, &pMem->addrLine, &pMem->numrLine, TYPE_NON );
	if( pMem->bOnOff ){
		nRet |= IPSSSetNumrData( pHandle, &pMem->addrOnOff, &pMem->numrOnOff, TYPE_NON );
		IPSSIsNumrData( &pMem->numrOnOff, (void*)&wData1 );	// 今回の値
		pMem->nState = wData1 & 1;
	}

	if( pMem->nAlarmType != 2 ){
		PPANEL_ALARM_RUN pparData;
		pparData = (PPANEL_ALARM_RUN)IPSSGetAlarmData( pHandle );
		if(pparData){
			if( IsAlmDispOccurrence( pMem ) ){	// 発生中アラーム
				if((pparData->wFlag & ALARMS_CHANGED) != 0){		// 00.10.16 K.Konomi 2つ以上の時でないため
					pMem->nChanged = 1;
					pparData->wFlag |= ALARMS_PARTS_GET;
				}
			} else {	// 履歴
				if(pMem->nDispEvent){
					if(pparData->wFlag & EVENTH_CHANGED){
						pMem->nChanged = 1;
						pparData->wFlag |= EVENTH_PARTS_GET;
					}
				}
				if(pMem->nDispAlarmH || pMem->nDispAlarmM || pMem->nDispAlarmL){
					if(pparData->wFlag & ALARMH_CHANGED){
						pMem->nChanged = 1;
						pparData->wFlag |= ALARMH_PARTS_GET;
					}
				}
			}
		}
	}
	if( nRet != 0 && nTemp1 != 0 && nTemp2 != 0)
		pMem->nChanged = 1;

	if(nTemp1==2 && nTemp2==2 && nTemp3 !=1 && pMem->nBlink==0 && !pMem->bOnOff)
		pMem->nDrawInside = 1;		// 内側のみフラグ

	return TRUE;
}

//////////////////////////////////////////////////////////////////////////////
/**
* SetAlarmMentenanceInfoForAlmHistの説明\n
*   同一画面上のほかのアラーム部品から呼ばれる関数\n
*   現在の選択アラーム情報を保存する\n
*	部品ではわからない画面番号、自部品IDは引数(lParam)にて取得できること
*
* @param void			*pHandle	I:部品ハンドル
* @param int			wParam		I:メッセージ番号(未使用)
* @param void*			*lParam		I:
* @param void*			*pResult	O:結果格納先(未使用)
*
* @return	 0:正常終了 \n
*			-1:引数異常、メモリ領域確保失敗\n
*			-2:その他異常 \n
*
* @see		ALH_IPPIOnCommand()
* @note		[NSV700M] 新規作成
*/
static short SetAlarmMentenanceInfoForAlmHist(void* pHandle, int wParam, void* lParam,void* pResult)
{
	short				nRet		= 0;
	ALARM_MAINTE_INFO	stAlmInfo	= {0};
	PPANEL_ALARM_RUN 	pparData	= NULL;
	PPANEL_ALMHIST_RUN 	partsData	= NULL;
	PALARM_SORT 		pAlarmData	= NULL;
	PPANEL_ALARM_DATA 	ppadAlarm	= NULL;
	long				lSortSize	= MAX_ALARMSIZE;
	int 				nAlarmNum 	= 0;
	int 				nIndex		= 0;
	int					nLine		= 0;
	int 				nCurPos		= 0;
	//引数チェック
	if(!pHandle) {
		nRet = -1;
		goto END_PROC;
	}
	partsData = (PPANEL_ALMHIST_RUN)IPSSGetMyData(pHandle);
	pparData = (PPANEL_ALARM_RUN)IPSSGetAlarmData( pHandle );
	if (!partsData || !pparData || !lParam) {
		nRet = -1;
		goto END_PROC;
	}
	//引数からアラーム情報取得
	memset(&stAlmInfo, '\0', sizeof(ALARM_MAINTE_INFO));
	memcpy(&stAlmInfo, (ALARM_MAINTE_INFO*)lParam, sizeof(ALARM_MAINTE_INFO));
	stAlmInfo.nTop = -1;
	stAlmInfo.nSelect = -1;
	stAlmInfo.wItemID = 0;
	// ALARM_SORT用領域をｱﾛｹｰｼｮﾝする
	if (MAX_ALARMSIZE < pparData->lItemNum) {			// 点数以下の場合、履歴の最大とする
		lSortSize = pparData->lItemNum;
	}
	pAlarmData = (PALARM_SORT)malloc((sizeof(ALARM_SORT) * lSortSize * 4));
	if (!pAlarmData) {
		nRet = -1;
		goto END_PROC;
	}
	//表示種別取得
	if (partsData->nDispEvent) {
		nIndex = 1;		//イベント
	}
	else {
		nIndex = 0;		//アラーム
	}
	// アラーム／イベント表示データ取得
	if (partsData->nAlarmType != 2) {
		nAlarmNum = GetSummaryArray( pHandle, pAlarmData, nAlarmNum, partsData->nSortOrder ,nIndex);
	}
	else {
		nRet = -2;
		goto END_PROC;
	}
	//選択行取得
	nLine = partsData->nSelect;
	/* アラーム表示されていて、個別に選択している場合 */
	if (nAlarmNum > 0 && nLine >= 0 && nLine < nAlarmNum) {
		//まず、自身が保存していいかﾁｪｯｸ
		ALARM_MAINTE_INFO	stAlmInfoWork	= {0};
		short nReturn = PNLGetAlarmMentenanceInfo(pHandle, -1, &stAlmInfoWork);
		//自身が設定したものの場合、初期化状態、またはﾍﾟｰｼﾞが違う場合
		if ((0 == nReturn) || (-2 == nReturn) || (-3 == nReturn)) {
			/* pItemがアラーム設定の各アドレスの情報を保持している           */
			/* pparData->pDataが履歴情報を保持している [0]=alarm, [1]=event  */
			/* アラーム設定情報のテーブル番号を履歴データのwIDに保持している */
			if( IsAlmDispOccurrence( partsData ) || IsAlmHistDispSameLine( partsData ) ) {
				/* 発生中データもしくは、履歴まとめ表示 */
				stAlmInfo.nTop = partsData->nTop;
				stAlmInfo.nSelect = partsData->nSelect;
				stAlmInfo.wItemID = pAlarmData[nLine].nIndex;
			}
			else {
				/* 履歴データ */
				nCurPos = pAlarmData[nLine].nIndex;
				ppadAlarm = pparData->pData[nIndex];
				if ( IsAlmDispHistory( partsData ) && partsData->nDispEvent && 
						(partsData->nDispAlarmH || partsData->nDispAlarmM || partsData->nDispAlarmL)) {
					// 両方表示の時
					if(nCurPos >= MAX_ALARMSIZE){		// alarm
						nCurPos -= MAX_ALARMSIZE;
						ppadAlarm = pparData->pData[0];
					} 
					else {							// event
						ppadAlarm = pparData->pData[1];
					}
				}
				if (ppadAlarm) {
					stAlmInfo.nTop = partsData->nTop;
					stAlmInfo.nSelect = partsData->nSelect;
					stAlmInfo.wItemID = ppadAlarm[nCurPos].wID;
				}
			}
			//選択アラーム情報保存
			short	nCrntPage = (short)stAlmInfo.wPageNo;
			PNLSetAlarmMentenanceInfo(pHandle, nCrntPage, &stAlmInfo);
		}
	}
	
END_PROC:
	ALARM_MEM_FREE(pAlarmData);

	return(nRet);
}

static BOOL FlickerParts(
	void* pHandle,	//(i)部品ハンドル
	int wParam,		//(i)メッセージ番号
	void* lParam,	//(i)メッセージのパラメータ格納エリア
	void* pResult)	//(o)結果格納エリア
{
	void* pMem;
	PPANEL_ALMHIST_RUN partsData;
	RECT rBounds, rectFrame,rInside;
	AGSWINDOW_SYS *agsGS = NULL;
	int nType = 0;

	pMem = IPSSGetMyData(pHandle);
	partsData = (PPANEL_ALMHIST_RUN)pMem;
	//  NSV5:制御フラグＢ接対応
	if( IPSSIsNumrDisp(&partsData->numrCtrlAll) == 0 ||
		IPSSIsCtrlFlag(&partsData->numrCtrlDisp,partsData->nIndirectDisp) == 0 ){
		return TRUE;		// 非表示 2000.2.9 Bugfix
	}

	/* [NSV700] 2007.01.26 反転色フリッカ以外は無処理 */
	if( IPSSGetFlickerType( pHandle, partsData->nBlink ) != FLICKER_REVERSECOLOR ){
		return TRUE;
	}
	
	IPSSGenifaGetAgs( pHandle, &agsGS );
	IPSSGetMyRect( pHandle, &rBounds );
	IPSSGetMyFrame( pHandle, &rectFrame );
	IPSSDrawBox( pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd,
							NULL, &rBounds,
							&rInside, IPSS_RECT1, -1,	-1,
							partsData->nLineSize, -1, -1, -partsData->nNoEdge);

	if( (wParam == IPPI_REFRESH_FLICKER_ON) || ( wParam == IPPI_REFRESH_FLICKER_OFF))
		IPSSDispFlicker(pHandle,agsGS,&rBounds, &rInside, &rectFrame, nType,partsData->nBlink); // フリッカタイプ

	if( wParam == IPPI_REFRESH_FLICKER_ON )
		partsData->nBlinkOnOff = 1;
	else if( wParam == IPPI_REFRESH_FLICKER_OFF )
		partsData->nBlinkOnOff = 0;


	return TRUE;
}

	
/* DTL_IsSecondRefreshの説明\n
*   アラーム履歴部品の枠優先描画の2回目に更新描画を行うかを判定\n
*   本来は、必要ないが、本来は下記アドレスが割り付けられている場合で枠優先描画の対象となるが、
*   NSV8.1の仕様により枠優先描画の対象とならない。
*   そのため、2回目の更新では変化フラグが立たないため、
*   この関数内で対象となるアドレスが存在するかを確認して変化フラグをONにする。
*
* @param PPANEL_ALMHIST_RUN		partsData	部品ハンドル(アラーム履歴部品)
* @param int					nChanged	描画更新フラグ
* @return	void
*
* @note 2009.05.15 [NSV820]画面切換高速化
*/
void ALH_IsSecondRefresh( void* pHandle, PPANEL_ALMHIST_RUN pMem, short &nChanged )
{
	if( nChanged ){
		//更新描画をおこなう
		return;
	}

	if( !IPSSGetAtDraw(pHandle) ){
		nChanged = 1;
	}
}

//////////////////////////////////////////////////////////////////////////////
/**
* ALH_CanDispの説明\n
*  アラーム履歴部品の表示が可能/不可能の判定\n
*
* @param void					*pHandle	I:部品ハンドル
* @param PPANEL_ALMHIST_RUN		partsData	部品ハンドル(アラーム履歴部品)
* @param int					nChanged	描画更新フラグ
*
* @return	BOOL	TRUE:可能/FALSE:不可能
*
* @note 2009.05.15 [NSV820]画面切換高速化
*/
BOOL ALH_CanDisp( void* pHandle, PPANEL_ALMHIST_RUN pMem, short &nChanged )
{
	switch( IPSSGetDrawStatus(pHandle) ){
	case DRAWSTATUS_PREFERENCEDRAW_1ST:
		//先描き処理は描画対象にする。
		return TRUE;//描画する。
	case DRAWSTATUS_PREFERENCEDRAW_2ND:
		//枠優先描画2回目のときのみ再描画を行うか確認を行う
		ALH_IsSecondRefresh( pHandle, pMem, nChanged );
		break;
	}
	
	return TRUE;//描画する
}
	
//////////////////////////////////////////////////////////////////////////////
/**
 アラーム履歴部品描画処理

 @param void			*pHandle	I:部品ハンドル
 @param int				wParam		I:メッセージ番号(0:変化, 1:全体, 2:重なり)
 @param void			*lParam		I:メッセージのパラメータ((IPPI_DRAW_PARTS*))
 @param void			*pResult	O:処理結果･･･変更しない

 @return	BOOL	TRUE:可能/FALSE:不可能

 @note		
	
 @todo 1.	2010.05.21 [NSV823B] SB32での削除の場合のカーソル描画処理
*/
static BOOL DrawParts(
			void*	pHandle,	//(i)部品ハンドル
			int		wParam,		//(i)メッセージ番号
			void*	lParam,		//(i)メッセージのパラメータ格納エリア
			void*	pResult)	//(o)結果格納エリア
{
	int iRet = 1;
	RECT rBounds, rectFrame;
	short nChanged;
	PPANEL_ALMHIST_RUN pMem;
	AGSWINDOW_SYS *agsGS = NULL;
	rect rClip;
	BOOL bClipChanged = FALSE;// 2000.2.9 Bugfix
	long *plRet = (long *)pResult;	/* NSV6:重なり描画改善 */
	PIPPI_DRAW_PARTS pidpDraw; 

	pidpDraw = (IPPI_DRAW_PARTS*)lParam;
	pMem = (PPANEL_ALMHIST_RUN)IPSSGetMyData( pHandle );

	nChanged = pMem->nChanged;			//	変化フラグ

	//	重なり時の再描画のときは変化フラグはそのまま 
	// 04.08.31 K.Konomi 全表示のとき自分の矩形がクリップと交差しているときは変化フラグは落とさない
	if ( wParam == IPPI_REFRESH_CHANGED || 
		(wParam == IPPI_REFRESH_DRAW && IPSSCheckMyRectClipped(pHandle,&pidpDraw->r) < 1)){
		pMem->nChanged = 0;				//	変化フラグOFF
	}
	
	//	NSV6:下側部品の重なり再描画が終了した
	if ( wParam == IPPI_REFRESH_OVERLAP && pMem->nOverlap == 2 ){
		if(plRet){ *plRet=RET_UNDER_DISP; }
		return TRUE;
	}
	//	重なり時の再描画のときは自分自身は表示しない
	if ( wParam == IPPI_REFRESH_OVERLAP && pMem->nOverlap == 1 )
		return TRUE;

	if( !ALH_CanDisp( pHandle, pMem, nChanged ) ){
		return TRUE;
	}
	
	//  NSV5:制御フラグＢ接対応
	if( IPSSIsNumrDisp(&pMem->numrCtrlAll) == 0 ||
		IPSSIsCtrlFlag(&pMem->numrCtrlDisp,pMem->nIndirectDisp) == 0 ){
		// 無効 もしくは 非表示の時
		if ( wParam == IPPI_REFRESH_CHANGED && nChanged == 1 )	//	変更箇所描画
		{
			//	背景画を描画
			IPSSGetMyRect( pHandle, &rBounds );
			IPSSGetMyFrame( pHandle, &rectFrame );
			/// todo . 2009/11/06 Lock/Unlock追加
			rect						rLock		= { 0 };	
			///	背景描画で一旦部品の矩形部分を塗りつぶす
			IPSSGenifaGetAgs( pHandle, &agsGS );
			IPSSDispClip( pHandle, agsGS, &rectFrame );		// 部品領域でクリップをかける
			IPSSRect2GenRect( &( ( IPPI_DRAW_PARTS* )lParam )->r, &rLock );
			GsLockDctx( agsGS, 1, rLock.Xmin, rLock.Ymin, rLock.Xmax - rLock.Xmin, rLock.Ymax - rLock.Ymin );
			
			IPSSDispBack( pHandle, &rBounds, &rectFrame);
			
			/// todo . 2009/11/06 補正はしない！！！
			rBounds.left--;
			rBounds.top--;
			rBounds.right++;
			rBounds.bottom++;
			//	重なっている部分を再描画
			pMem->nOverlap = 1;
			IPSSDispAllPageRect(pHandle,  &rBounds, &rectFrame,0);
			pMem->nOverlap = 0;

			/// todo . 2009/11/06 Lock/Unlock追加
			GsUnlockDctx( agsGS );
		}
		pMem->nDispAll = 1;						//  次回は全部表示 2000.11.28
		return TRUE;							//	非表示
	}

	if ( wParam == IPPI_REFRESH_CHANGED && nChanged == 0 )	//	変更箇所描画
		return TRUE;							//	変更なし

	IPSSGenifaGetAgs( pHandle, &agsGS );

	pMem->nDisp = 1;				//	表示中

	if( iRet == 1 ){
		// 2000.2.9 Bugfix
		IPSSGetMyRect ( pHandle, &rBounds );
		IPSSGetMyFrame ( pHandle, &rectFrame );
		if ( wParam ==IPPI_REFRESH_CHANGED ){	//	変更箇所描画
			//	描画領域をクリップ
			IPSSDispClip(pHandle,agsGS,&rectFrame);		// 2000.2.9 Bugfix
			if ( pMem->nDraw == 0 ){
#ifdef _LINUX
				// OFFスクリーン設定 2000.10.13
				GsLockDctx( agsGS, 1, ((IPPI_DRAW_PARTS*)lParam)->r.left, ((IPPI_DRAW_PARTS*)lParam)->r.top,
						((IPPI_DRAW_PARTS*)lParam)->r.right-((IPPI_DRAW_PARTS*)lParam)->r.left,
						((IPPI_DRAW_PARTS*)lParam)->r.bottom-((IPPI_DRAW_PARTS*)lParam)->r.top );
#endif
				// 背景が無しの場合は背景から書き直す
				IPSSDispBack( pHandle, &rBounds, &rectFrame);
				//	重なっている部分を再描画	// 2000.2.9 Bugfix
#ifdef _LINUX	// 自分自身は後で描く
				pMem->nOverlap = 2;
#else
				pMem->nOverlap = 1;	// 00.12.11 K.Konomi 自分は描き直さない
#endif
				IPSSDispAllPageRect(pHandle, &rBounds, &rectFrame, 0);
			}
		} else {
			rClip = agsGS->agsUser.cliprect;
			bClipChanged = TRUE;
		}

		DrawAlarmParts(  pHandle, wParam, lParam, pResult );

		/* OVERLAPの場合はクリップで書いていない場合があることを考慮 2000.11.28 */
		if ( wParam != IPPI_REFRESH_OVERLAP ){
			pMem->nDispAll = 0;
		}

		if ( wParam ==IPPI_REFRESH_CHANGED ){	//	変更箇所描画
			// 2000.2.9 Bugfix
			pMem->nOverlap = 1;
			IPSSDispAllPageRect(pHandle,  &rBounds, &rectFrame,((IPPI_DRAW_PARTS*)lParam)->lDispIndex);
			pMem->nOverlap = 0;
		}			
#ifdef _LINUX
		// 00.12.2 K.Konomi フリッカ部品で全体を描かないときはもう一度描きなおすようにする
		if(pMem->nBlink > 0 && wParam == IPPI_REFRESH_DRAW && IPSSCheckMyRectClipped(pHandle,&((IPPI_DRAW_PARTS*)lParam)->r) == 1){
			pMem->nChanged = 1;
		}
#endif
		if( pMem->nBlinkOnOff ){
			FlickerParts(pHandle, IPPI_REFRESH_FLICKER_ON, lParam, pResult );
		}
#ifdef _LINUX		// 00.10.16 K.Konomi Clipをいつも戻しておく。DrawAlarmPartsでずれるので
		if(bClipChanged){
			clip_rect(agsGS,&rClip);
		}
#endif
		/* NSV62:ﾒｯｾｰｼﾞ全体表示要求がある場合はﾒｯｾｰｼﾞﾎﾞｯｸｽを表示する */
		if( pMem->nMessageIndex >= 0 ){
			DrawAlmMesBox( pHandle, pMem->nMessageIndex );
			pMem->nMessageIndex = -1;
		}
	}

	pMem->nDisp = 0;				//	表示中
		
#ifdef _LINUX
	if ( wParam == IPPI_REFRESH_CHANGED ){
		pMem->nChanged = 0;			//	変化フラグクリア
	}
#endif /*LINUX*/

	// todo 1. カーソルの再描画
	if( pMem->bCursolReDraw ){
		pMem->nChanged = 1;
		pMem->bCursolReDraw = false;
	}
	
	return 0;
}

#ifdef _LINUX
BOOL ALH_IPPIOnRefresh(
#else
BOOL IPPIOnRefresh(
#endif
			void*	pHandle,	//(i)部品ハンドル
			int		wParam,		//(i)メッセージ番号
			void*	lParam,		//(i)メッセージのパラメータ格納エリア
			void*	pResult)	//(o)結果格納エリア
{
	BOOL bFlag = 0;

	switch( wParam ){
		case IPPI_REFRESH_DRAW:
		case IPPI_REFRESH_CHANGED:
		case IPPI_REFRESH_OVERLAP:
			bFlag = DrawParts( pHandle, wParam, lParam, pResult );
			break;
		case IPPI_REFRESH_FLICKER_ON:
		case IPPI_REFRESH_FLICKER_OFF:
			bFlag = FlickerParts(pHandle, wParam, lParam, pResult );
			break;
	}

	return 0;
}
