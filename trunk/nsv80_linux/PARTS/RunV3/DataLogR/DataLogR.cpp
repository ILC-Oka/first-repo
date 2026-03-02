// @(h) DataLogR.cpp
//		データログ部品のコマンド処理

/*
	データログ（トレンドグラフ）部品（RUN用）
*/

#include "partscommoninclude.h"
#include "StructDataLog.h"
//=================================================================
//  [NSV3 Porting] : offset calculation for datalog shared memory
//================================================================
#define GETPTR_ADDR(bptr,offset) ((char *)bptr + bptr->offset)				//[NSV3 Porting]: for datalog
#ifdef DMALLOC
#include "dmalloc.h"
#endif

#ifdef _LINUX
static int ReadParts( void* pHandle, int wParam, void* lParam, void* pResult );
static BOOL InitParts( void* pHandle, int wParam, void* lParam, void* pResult);
static BOOL QuitParts( void* pHandle, int wParam, void* lParam, void* pResult);
static BOOL SetDeviceDefault( void* pHandle, int wParam, void* lParam,	void* pResult);
static BOOL SetDeviceLocal( void* pHandle, int wParam, void* lParam, void* pResult);
static BOOL SetDeviceData(	void* pHandle, int wParam, void* lParam, void* pResult);
#endif //_LINUX

#ifdef CPU_BIGEND
void IPSSChgEndianCap2( PANEL_CAPTION2 *Cap2 );
#endif

long long last_timestamp = 0;
static long long current_timestamp() {
	struct timeval te;
	gettimeofday(&te, 0); // get current time
	long long milliseconds = te.tv_sec*1000LL + te.tv_usec/1000; // calculate milliseconds
	// printf("milliseconds: %lld\n", milliseconds);
	return milliseconds;
}
//////////////////////////////////////////////////////////////////////////////
/**
* データログ部品の部品生成要求\n
*   ランでデータ作成の目的で呼ばれる関数\n
*   部品データを格納するためのメモリエリアを確保する\n
*   確保したメモリエリアのポインタは、ランにリターン値として通知する\n
*
* @param	void	*pHandle	I : 部品ハンドル
*
* @return	void * \n
*			確保したメモリのポインタアドレス\n
*			確保に失敗した場合NULLを返す\n
*/
#ifdef _LINUX
void* DTL_IPPINewParts(
#else
void* IPPINewParts(
#endif
	void* pHandle)	//(o)部品ハンドル
{
	PPARTS_STRUCT_RUN pMem;
	WORD wNum;
	pMem = (PPARTS_STRUCT_RUN)malloc(sizeof(PARTS_STRUCT_RUN));
/*KIMURA 2000/10/26 メモリ不足対応 start*/
	if( pMem == NULL ) goto MEMORY_ERR;
	memset(pMem,0,sizeof(PARTS_STRUCT_RUN));

	wNum = IPSSGetLanguageNum( pHandle );
		
	pMem->pCaption = (PANEL_CAPTION2*)calloc(wNum, sizeof(PANEL_CAPTION2));
	if( pMem->pCaption == NULL ) goto MEMORY_ERR;
	pMem->pDateFormat = (WORD*)calloc(wNum, sizeof(WORD));
	if( pMem->pDateFormat == NULL ) goto MEMORY_ERR;
	pMem->pTimeFormat = (WORD*)calloc(wNum, sizeof(WORD));
	if( pMem->pTimeFormat == NULL ) goto MEMORY_ERR;
#ifdef _LINUX		// 00.10.5 K.Konomi Icon の文字表示用
	pMem->nFontNum = (short*)calloc( wNum+1,sizeof(short) );
	if( pMem->nFontNum == NULL ) goto MEMORY_ERR;
#else
	pMem->nFontNum = (short*)calloc( wNum,sizeof(short) );
	if( pMem->nFontNum == NULL ) goto MEMORY_ERR;
#endif
	return((LPVOID)pMem);
MEMORY_ERR:
	if( pMem ){
		if ( pMem->pCaption ) free( (LPVOID)pMem->pCaption );
		if ( pMem->pDateFormat ) free( (LPVOID)pMem->pDateFormat );
		if ( pMem->pTimeFormat ) free( (LPVOID)pMem->pTimeFormat );
		if ( pMem->nFontNum ) free( pMem->nFontNum );
		free( pMem );
	}
	return(NULL);
/*KIMURA 2000/10/26 メモリ不足対応 end*/
}

//////////////////////////////////////////////////////////////////////////////
/**
* データログ部品のメモリ開放処理\n
*   NSV6:オプション設定の開放処理を追加\n
*
* @param	void	*pHandle	I:部品ハンドル
*
* @return	なし
*/
#ifdef _LINUX
void DTL_IPPIDeleteParts(
#else
void IPPIDeleteParts(
#endif
	void* pHandle)	//(i)部品ハンドル
{
	PPARTS_STRUCT_RUN pMem;
	pMem = (PPARTS_STRUCT_RUN)IPSSGetMyData( pHandle );
	if ( pMem != NULL ){
		/* NSV6:オプション設定があれば開放する */
		if ( pMem->pOption ){
			if( pMem->pOption->pCaptionNum ){
				free( (LPVOID)pMem->pOption->pCaptionNum );
			}
			if( pMem->pnFontNum ){
				free( (LPVOID)pMem->pnFontNum );
			}
			free( pMem->pOption );
		}
		/* NSV6:CSV読出しデータの解放 */
		int i;
		if ( pMem->DlogCsv.pcType ){
				free( (LPVOID)pMem->DlogCsv.pcType );
		}		 
		if ( pMem->DlogCsv.pSaveTime ){
				free( (LPVOID)pMem->DlogCsv.pSaveTime );
		}		 
		if ( pMem->DlogCsv.pSaveTick ){
				free( (LPVOID)pMem->DlogCsv.pSaveTick );
		}		 
		for( i=0 ; i<DLOG_ADDRESS_MAX ; i++ ){
			if ( pMem->DlogCsv.pData[i] ){
					free( (LPVOID)pMem->DlogCsv.pData[i] );
			}		 
		}

		if ( pMem->pCaption ) free( (LPVOID)pMem->pCaption );
		if ( pMem->pDateFormat ) free( (LPVOID)pMem->pDateFormat );
		if ( pMem->pTimeFormat ) free( (LPVOID)pMem->pTimeFormat );
		if ( pMem->nFontNum ) free( pMem->nFontNum );
		free((LPVOID)pMem);
	}
}

//////////////////////////////////////////////////////////////////////////////
/**
* InitParts（初期化処理）\n
* データログ部品の情報を初期化する
*
* @param	 void*		pHandle		部品ハンドル
*
* @return	 BOOL	TRUE : 初期設定完了
* @todo 1.	[NSV800] 値比較用テーブルを部品のメンバとしたため、初期化処理を追加
*/
static BOOL InitParts(
		void*	pHandle,	//(i)部品ハンドル
		int		wParam,		//(i)メッセージ番号
		void*	lParam,		//(i)メッセージのパラメータ格納エリア
		void*	pResult)	//(o)結果格納エリア
{
	int i,nLang;
	PPARTS_STRUCT_RUN pMem;
	pMem = (PPARTS_STRUCT_RUN)IPSSGetMyData( pHandle );

	nLang = IPSSGetLanguageNum(pHandle);
#ifdef _LINUX		// 00.10.5 K.Konomi Icon の文字表示用
	for( i = 0; i < nLang+1; i++ ){
#else
	for( i = 0; i < nLang; i++ ){
#endif
		pMem->nFontNum[i] = 0;
	}

	if( pMem->wFlickerIndex > 0 ){
		if( pMem->addressFlicker.nType <= TYPE_WORD){	// 2000.2.11 Bugfix  00.7.27 Bugfix
			IPSSPartsStartFlicker(pHandle, pMem->wFlickerIndex ); 
		}
	}
	pMem->nChanged = 0;
	pMem->nOverlap = 0;
	pMem->nDisp = 0;
	pMem->nBlink = 0;
	pMem->nPaused = 0;
	pMem->pSaveData.lHead = -1;
	pMem->nOrgStop = 0;		
	pMem->nDispAll = 1;		// 全体描画要求フラグ
	pMem->tmCursorOld = 0;
	pMem->wtkCursorOld = 0;

// 2004-04-08	ステータスアイコン対応
	pMem->nTimingAddressData = -1;

	/* NSV6 CSV再読み込み対策 2004.06.17 */
	pMem->nCSVstate = CSV_LOAD_NONE;	// CSVﾛｰﾄﾞ状態(0:確認要,1:ﾛｰﾄﾞ未実施,2:ﾛｰﾄﾞ完了)
	pMem->nLoadFont = 0;				// ﾛｰﾄﾞ中表示用ﾌｫﾝﾄ番号初期化

	/* NSV6 CSV再読み込み対策 2004.06.17 */
	/* CSVﾌｧｲﾙをﾛｰﾄﾞする必要があるか確認する */
	if( ( pMem->nOption ) && ( pMem->nCSVstate == CSV_LOAD_NONE ) && ( !IPSSGetPartsInMaster( pHandle ) ) ){
		///CSVﾌｧｲﾙがあればCSVﾌｧｲﾙﾛｰﾄﾞ未完了状態にする
		if( IPSSGetCSVInfo( pHandle, IPSSGetMyID( pHandle ), NULL ) ){
			pMem->nCSVstate = CSV_LOAD_UNCOMPLETE;
		///CSVﾌｧｲﾙが無ければ以後確認しないようにする
		}else{
			pMem->nCSVstate = CSV_LOAD_COMPLETE;
		}
	}

	// todo 1. 初回描画時にﾁｪｯｸ領域初期化
	for( int m=0;m<DLOG_ADDRESS_MAX;m++) pMem->CheckTb[m].nValid = -1;

	return TRUE;
}
//////////////////////////////////////////////////////////////////////////////
/**
* QuitParts(終了処理)\n
*   部品の終了処理を行う
*
* @param	 void*		pHandle		部品ハンドル
*
* @return	 BOOL	TRUE : 終了処理完了
*/
static BOOL QuitParts( 
		void* pHandle,	//(i)部品ハンドル
		int wParam,		//(i)メッセージ番号
		void* lParam,	//(i)メッセージのパラメータ格納エリア
		void* pResult)	//(o)結果格納エリア
{
	PPARTS_STRUCT_RUN partsData;
	void* pMem;

	pMem = IPSSGetMyData(pHandle);
	partsData = (PPARTS_STRUCT_RUN)pMem;
	IPSSCallUserDllFunc(pHandle,IPPI_DLL_QUIT,partsData->szLibName,0);
	PPANEL_DLOG_RUN pDlog = (PPANEL_DLOG_RUN)IPSSGetTrendData(pHandle);
	PPANEL_DLOG_ITEM pItem;
	PPANEL_DLOG_ITEM_RUN pItemR;
	if(pDlog){
		if(partsData->bGroupNo < pDlog->head.lItemNum){	// 2000.2.17
			//pItem = &pDlog->pItem[partsData->bGroupNo];
			//pItemR = &pDlog->pItemR[partsData->bGroupNo];
			//=================================================================
			//  [NSV3 Porting] : offset calculation for datalog shared memory
			//================================================================
			pItem = (PPANEL_DLOG_ITEM)GETPTR_ADDR(pDlog,offSetItem)+(partsData->bGroupNo);//[NSV3 Porting]
			pItemR = (PPANEL_DLOG_ITEM_RUN)GETPTR_ADDR(pDlog,offSetItemR)+(partsData->bGroupNo);//[NSV3 Porting]
			if(pItem && pItem->nSave){
				pItemR->nEntry = 0;
				/// todo 2004.12.08 どのWindowsで登録したか解除
				IPSSSetDispDatalogEntry(pHandle,partsData->bGroupNo,2);
			}
		}
	}
	return TRUE;
}

//////////////////////////////////////////////////////////////////////////////
/**
* ランから送られた各種要求の処理を行う
* @param	void	*pHandle	I : 部品ハンドル
* @param	int		wParam		I : IPPIイベント種別
* @param	void	*lParam		I : IPPIイベントパラメータ
* @param	void	*pResult	O : 結果格納エリア
* @return	BOOL \n
*			TRUE  : 未処理\n
*			FALSE : 処理実施
*/
#ifdef _LINUX
BOOL DTL_IPPIOnCommand(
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
																			//   (ビットマップは、32*32ドットのものとしてください)
			((PIPPI_PARTSINFO)pResult)->szVersion = MY_PARTS_VERSION;		//(o)部品バージョン
			_stprintf(((PIPPI_PARTSINFO)pResult)->szName,("ﾃﾞｰﾀﾛｸﾞ表示"));//(o)部品の説明
			break;
		case IPPI_COMMAND_GET_PARTS_NAME :			//部品識別名称取得要求
			_stprintf((TCHAR*)pResult,("DLOG"));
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
	}

	return bFlag;
}

//////////////////////////////////////////////////////////////////////////////
/**
* データログ部品読出し処理\n
*   NSV6:オプション設定の読出し処理を追加\n
*
* @param	void	*pHandle	I:部品ハンドル
* @param	int		wParam		I:（未使用）
* @param	void	*lParam		I:ファイルポインタ
* @param	void	*pResult	O:（未使用）
*
* @return	long :	0  = 読出し完了\n
*					-1 = 読出し失敗
* @todo 1. 2006.02.23 [APT05-092] ｵﾌﾟｼｮﾝﾌﾗｸﾞがONでも領域がNULLの場合があるため対策する
* @todo 2. [NSV662] 2007.02.26 [APT06-078] 時間軸ｶｰｿﾙの値を通知するｱﾄﾞﾚｽTYPEを強制的にTYPE_LOCALにする。
*/
static int ReadParts( 
			void*	pHandle,	//(i)部品ハンドル
			int		wParam,		//(i)メッセージ番号
			void*	lParam,		//(i)メッセージのパラメータ格納エリア
			void*	pResult)	//(o)結果格納エリア
{
	PPANEL_CAPTION2 pCapSrc;
	void *pCapSrc1, *pDateFormat, *pTimeFormat;
#ifdef _WIN32_WCE	// SAKAUE_2000_07_29 Ver.3
	void *pFontNum;
#endif
	WORD *wFormat;
	int lang,i;
	PPARTS_STRUCT_RUN pSrc;
#ifndef _UNICODE
	TCHAR szTemp[(MAX_COMMENT+1)*2];// Y.Tsuji 95対応
#endif
	pSrc = (PPARTS_STRUCT_RUN)IPSSGetMyData( pHandle );
	lang = IPSSGetLanguageNum(pHandle);
	
	//銘板エリアのポインタを保存
	pCapSrc1 = (void*)pSrc->pCaption;
	pDateFormat = (void*)pSrc->pDateFormat;
	pTimeFormat = (void*)pSrc->pTimeFormat;
#ifdef _WIN32_WCE	// SAKAUE_2000_07_29 Ver.3
	//[SAKAUE_2000_07_29 Ver.3]
	//[CEソースには以下の1行があったがNTソースにはなかった]
	//[Begin]
	pFontNum = (void*)pSrc->nFontNum;
	//[End]
#endif

	//コピーする
#ifdef SH_4
	get_PANEL_DATALOG(pSrc,(FILE*)lParam);
#else
	IPSSfread(pSrc,sizeof(PARTS_STRUCT)-sizeof(PDLOG_OPTION),1,(FILE*)lParam);
#ifdef _WIN32_WCE	// SAKAUE_2000_07_29 Ver.3
	PPARTS_STRUCT_RUN pBuf;
	char *p1,*p2;
	pBuf = (PPARTS_STRUCT_RUN)malloc(sizeof(PARTS_STRUCT_RUN));
	memcpy(pBuf,pSrc,sizeof(PARTS_STRUCT_RUN));
	for(p1=(char*)&(pSrc->bDummy1),p2=(char*)&(pBuf->bDummy1)+1;p1<(char*)&(pSrc->bDummy2)-1;p1++,p2++){
		*p2 = *p1;
	}
	for(p1=(char*)&(pSrc->bDummy2)-1,p2=(char*)&(pBuf->bDummy2)+1;p1<(char*)&(pSrc->pSaveData)+sizeof(PANEL_DLOG_ITEM_RUN)-2;p1++,p2++){
		*p2 = *p1;
	}
	memcpy(pSrc,pBuf,sizeof(PARTS_STRUCT_RUN));
	free(pBuf);
#endif
#endif /*SH_4*/
#ifdef CPU_BIGEND
	chg_PANEL_DATALOG( (void *)pSrc );
#endif /* CPU_BIGEND */
	
	/* NSV6:オプション設定があれば読み出す */
	/// todo 1. ﾊﾞｰｼﾞｮﾝが600以降のみ対応する
	WORD wVersion = IPSSGetVersionInfo( pHandle );
	if( wVersion>=0x600 && pSrc->nOption ){
		pSrc->pOption = (PDLOG_OPTION)malloc( sizeof(DLOG_OPTION) );
		if( pSrc->pOption == NULL ){ return -1; }
#ifdef SH_4
		get_DLOG_OPTION(pSrc->pOption,(FILE*)lParam);
#else
		IPSSfread(pSrc->pOption,sizeof(DLOG_OPTION),1,(FILE*)lParam);
#endif /*SH_4*/
#ifdef CPU_BIGEND
		chg_DLOG_OPTION( (void *)pSrc->pOption );
#endif /* CPU_BIGEND */
	} else {
		pSrc->nOption=0;
		pSrc->pOption = NULL;
	}

	lang = IPSSGetLanguageNum(pHandle);
	
	//銘板エリアをコピーする(OFF表示用)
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
	
	/* NSV6:オプション設定があれば数値軸銘板設定を読み出す */
	if( pSrc->nOption ){
		pSrc->pOption->pCaptionNum = (PPANEL_CAPTION2)malloc( sizeof(PANEL_CAPTION2)*lang );
		if( pSrc->pOption->pCaptionNum == NULL ){ return -1; }
		pCapSrc = (PPANEL_CAPTION2)pSrc->pOption->pCaptionNum;
		for( i=0 ; i<lang ; i++ ){
			if( i < pSrc->nLang ){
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
			for(;i < pSrc->nLang ;i++){
				IPSSfseek((FILE*)lParam,sizeof(PANEL_CAPTION2),SEEK_CUR );
			}
		}		
		/* フォント番号領域確保 */
		pSrc->pnFontNum = (short*)calloc(lang, sizeof(short));
		if( pSrc->pnFontNum == NULL ){
			return -1;
		}
	}

// Y.Tsuji 95対応 >>
#ifndef _UNICODE
	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR*)pSrc->szComment,
								-1, szTemp, MAX_COMMENT+1, NULL, NULL);
	_tcscpy((LPTSTR)pSrc->szComment, szTemp);

	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR*)pSrc->szLibName,
								-1, szTemp, BUTTON_LIBNAME_LENGTH+1, NULL, NULL);
	_tcscpy((LPTSTR)pSrc->szLibName, szTemp);
#endif
// << Y.Tsuji 95対応

	pSrc->pCaption = (PPANEL_CAPTION2)pCapSrc1;
	pSrc->pDateFormat = (WORD*)pDateFormat;
	pSrc->pTimeFormat = (WORD*)pTimeFormat;
#ifdef _WIN32_WCE	// SAKAUE_2000_07_29 Ver.3
	//[SAKAUE_2000_07_29 Ver.3]
	//[CEソースには以下の1行があったがNTソースにはなかった]
	//[Begin]
	pSrc->nFontNum = (short*)pFontNum;
	//[End]
#endif

	/// todo 2.CX-DがｱﾄﾞﾚｽTYPEを間違ってTYPE_LOCALLになっているため、TYPE_LOCALに強制的に変える。
	if( !IsTagDevice( pSrc->addressTranDev.nType ) ){
		pSrc->addressTranDev.nType = TYPE_LOCAL;
	}
	
	return 0;
}

//////////////////////////////////////////////////////////////////////////////
/**
* 部品データのADDRESS_NUMをラン用データのNUM_NUM_RUNに設定する\n
*   NSV6:数値軸スケール用の間接指定（最大値、最小値、しきい値）追加\n
*
* @param	void	*pHandle	I:部品ハンドル
* @param	int		wParam		I:（未使用）
* @param	void	*lParam		I:（未使用）
* @param	void	*pResult	O:（未使用）
*
* @return	BOOL	0 : 常に0\n
*
* @todo 1. 2005.10.12 [WinRun] 表示更新用アドレスが有効でない場合はスクロール時間指定アドレスも登録しない \n
*/
static BOOL SetDeviceDefault( 
			void*	pHandle,	//(i)部品ハンドル
			int		wParam,		//(i)メッセージ番号
			void*	lParam,		//(i)メッセージのパラメータ格納エリア
			void*	pResult)	//(o)結果格納エリア
{
	PPARTS_STRUCT_RUN pMem;

	pMem = (PPARTS_STRUCT_RUN)IPSSGetMyData( pHandle );
	// todo 1. [WinRun]
	if(pMem->nRefresh){
		IPSSDeviceAdrCopy2NumDefault(pHandle, &pMem->numrRefresh,&pMem->addressRefresh );
		IPSSDeviceAdrCopy2NumDefault(pHandle, &pMem->numrDispPos,&pMem->addressDispPos );
	}
	IPSSDeviceAdrCopy2NumDefault(pHandle, &pMem->numrTranDev,&pMem->addressTranDev );
	IPSSDeviceAdrCopy2NumDefault(pHandle, &pMem->numrBitDev,&pMem->addressBitDev );
	IPSSDeviceAdrCopy2NumDefault(pHandle, &pMem->numrDispTime,&pMem->addressDispTime );
	IPSSDeviceAdrCopy2NumDefault(pHandle, &pMem->numrBackCol,&pMem->addressBackCol );
	IPSSDeviceAdrCopy2NumDefault(pHandle, &pMem->numrFlicker,&pMem->addressFlicker );
	IPSSDeviceAdrCopy2NumDefault(pHandle, &pMem->numrCtrlInput,&pMem->addressCtrlInput );
	IPSSDeviceAdrCopy2NumDefault(pHandle, &pMem->numrCtrlDisp,&pMem->addressCtrlDisp );
	IPSSDeviceAdrCopy2NumDefault(pHandle, &pMem->numrCtrlValid,&pMem->addressCtrlValid );
	PPANEL_DLOG_RUN pDlog = (PPANEL_DLOG_RUN)IPSSGetTrendData(pHandle);
	PPANEL_DLOG_ITEM pItem;
	PPANEL_DLOG_ITEM_RUN pItemR;
	if(pDlog){
		if(pMem->bGroupNo < pDlog->head.lItemNum){	// 2000.2.17
			//pItem = &pDlog->pItem[pMem->bGroupNo];
			//pItemR = &pDlog->pItemR[pMem->bGroupNo];
			//=================================================================
			//  [NSV3 Porting] : offset calculation for datalog shared memory
			//================================================================
			pItem = (PPANEL_DLOG_ITEM)GETPTR_ADDR(pDlog,offSetItem)+(pMem->bGroupNo);//[NSV3 Porting]
			pItemR = (PPANEL_DLOG_ITEM_RUN)GETPTR_ADDR(pDlog,offSetItemR)+(pMem->bGroupNo);//[NSV3 Porting]
			if(pItem && pItem->nSave){
				pItemR->nEntry = 1;
				pItemR->nFirst = 1;
				/// todo 2004.12.08 どのWindowsで登録したか設定
				IPSSSetDispDatalogEntry(pHandle,pMem->bGroupNo,0);
			}
		}
	}

	/* NSV6:数値軸スケール設定がある場合に最大値・最小値・しきい値を設定 */
	if( pMem->pOption ){
		if( pMem->pOption->nNumAxisUseScale ){
			IPSSDeviceAdrCopy2NumDefault(pHandle, &pMem->numrAxisDispMax,&pMem->pOption->addressNumAxisDispMax );
			IPSSDeviceAdrCopy2NumDefault(pHandle, &pMem->numrAxisDispMin,&pMem->pOption->addressNumAxisDispMin );
			if( pMem->pOption->nDispHHLLOption ){
				IPSSDeviceAdrCopy2NumDefault(pHandle, &pMem->numrAxisLevelHH,&pMem->pOption->addressNumAxisLevelHH );
				IPSSDeviceAdrCopy2NumDefault(pHandle, &pMem->numrAxisLevelLL,&pMem->pOption->addressNumAxisLevelLL );
			}
		}
		if( pMem->pOption->nTimeDataSend ){
			IPSSDeviceAdrCopy2NumDefault(pHandle, &pMem->numrTranTime,&pMem->pOption->addressTranTime );
		}
	}

	return 0;
}

//////////////////////////////////////////////////////////////////////////////
/**
* 部品データのモニタを行うアドレスを登録する\n
*   NSV6:数値軸スケール用の間接指定（最大値、最小値、しきい値）追加\n
*
* @param	void	*pHandle	I:部品ハンドル
* @param	int		wParam		I:（未使用）
* @param	void	*lParam		I:（未使用）
* @param	void	*pResult	O:（未使用）
*
* @return	BOOL	0 : 常に0\n
*
* @todo 1. 2005.10.12 [WinRun] 表示更新用アドレスが有効でない場合はスクロール時間指定アドレスも登録しない \n
*/
static BOOL SetDeviceLocal( 
			void*	pHandle,	//(i)部品ハンドル
			int		wParam,		//(i)メッセージ番号
			void*	lParam,		//(i)メッセージのパラメータ格納エリア
			void*	pResult)	//(o)結果格納エリア
{
	PPARTS_STRUCT_RUN pMem;

	pMem = (PPARTS_STRUCT_RUN)IPSSGetMyData( pHandle );
	// todo 1. [WinRun]

	if(pMem->nRefresh){
		//  表示更新ビット
		IPSSDeviceAdr2Local(pHandle, &pMem->numrRefresh,&pMem->addressRefresh, CHECK_BOOL );
		//  表示位置
		IPSSDeviceAdr2Local(pHandle, &pMem->numrDispPos,&pMem->addressDispPos, CHECK_CHANNEL );
	}
	//	転送先
	IPSSDeviceAdr2Local(pHandle, &pMem->numrTranDev,&pMem->addressTranDev, ERROR_DATATYPE );
	//	有効/無効ﾋﾞｰﾄ
	IPSSDeviceAdr2Local(pHandle, &pMem->numrBitDev,&pMem->addressBitDev, CHECK_BOOL );
	//  表示時間	
	IPSSDeviceAdr2Local(pHandle, &pMem->numrDispTime,&pMem->addressDispTime, CHECK_CHANNEL );
	IPSSDeviceAdr2Local(pHandle, &pMem->numrBackCol,&pMem->addressBackCol, CHECK_CHANNEL );
	//  フリッカ開始ﾀｲﾐﾝｸﾞ(未設定:常にﾌﾘｯｶ)
	IPSSDeviceAdr2Local(pHandle, &pMem->numrFlicker,&pMem->addressFlicker, CHECK_BOOL );
	//  制御フラグ：入力可/不可(0:不可 1:可 その他:ｱﾄﾞﾚｽ)
	IPSSDeviceAdr2Local(pHandle, &pMem->numrCtrlInput,&pMem->addressCtrlInput, CHECK_BOOL );
	//  制御フラグ：表示/非表示(0:非表示 1:表示 その他:ｱﾄﾞﾚｽ)
	IPSSDeviceAdr2Local(pHandle, &pMem->numrCtrlDisp,&pMem->addressCtrlDisp, CHECK_BOOL );
	IPSSDeviceAdr2Local(pHandle, &pMem->numrCtrlValid,&pMem->addressCtrlValid, CHECK_BOOL );
	PPANEL_DLOG_RUN pDlog = (PPANEL_DLOG_RUN)IPSSGetTrendData(pHandle);
	PPANEL_DLOG_ITEM pItem;
	PPANEL_DLOG_ITEM_RUN pItemR;
	if(pDlog){
		if(pMem->bGroupNo < pDlog->head.lItemNum){	// 2000.2.17
			//pItem = &pDlog->pItem[pMem->bGroupNo];
			//pItemR = &pDlog->pItemR[pMem->bGroupNo];
			//=================================================================
			//  [NSV3 Porting] : offset calculation for datalog shared memory
			//================================================================
			pItem = (PPANEL_DLOG_ITEM)GETPTR_ADDR(pDlog,offSetItem)+(pMem->bGroupNo);//[NSV3 Porting]
			pItemR = (PPANEL_DLOG_ITEM_RUN)GETPTR_ADDR(pDlog,offSetItemR)+(pMem->bGroupNo);//[NSV3 Porting]
			if(pItem && pItem->nSave){
				pItemR->nEntry = 1;
				/// todo 2004.12.08 どのWindowsで登録したか設定
				IPSSSetDispDatalogEntry(pHandle,pMem->bGroupNo,1);
			}
		}
	}

	/* NSV5:B接対応(間接指定ではない時はA接扱い) */
	if( pMem->addressCtrlInput.nType < TYPE_LOCAL ){
		pMem->nIndirectInput = 0;
	}
	if( pMem->addressCtrlDisp.nType < TYPE_LOCAL ){
		pMem->nIndirectDisp = 0;
	}

	/* NSV6:数値軸スケール設定がある場合に最大値・最小値・しきい値を登録 */
	if( pMem->pOption ){
		if( pMem->pOption->nNumAxisUseScale ){
			IPSSDeviceAdr2Local(pHandle, &pMem->numrAxisDispMax,&pMem->pOption->addressNumAxisDispMax, pMem->pOption->nDataType );
			IPSSDeviceAdr2Local(pHandle, &pMem->numrAxisDispMin,&pMem->pOption->addressNumAxisDispMin, pMem->pOption->nDataType );
			if( pMem->pOption->nDispHHLLOption ){
				IPSSDeviceAdr2Local(pHandle, &pMem->numrAxisLevelHH,&pMem->pOption->addressNumAxisLevelHH, pMem->pOption->nDataType );
				IPSSDeviceAdr2Local(pHandle, &pMem->numrAxisLevelLL,&pMem->pOption->addressNumAxisLevelLL, pMem->pOption->nDataType );
			}
		}
		if( pMem->pOption->nTimeDataSend ){
			IPSSDeviceAdr2Local(pHandle, &pMem->numrTranTime,&pMem->pOption->addressTranTime, CHECK_CHANNEL );
		}
	}

	return 0;
}

//////////////////////////////////////////////////////////////////////////////
/**
* モニタ結果を部品に反映し、表示更新が必要な場合は変更フラグをONする\n
*   NSV6:数値軸スケール用の間接指定（最大値、最小値、しきい値）追加\n
*
* @param	void	*pHandle	I:部品ハンドル
* @param	int		wParam		I:（未使用）
* @param	void	*lParam		I:（未使用）
* @param	void	*pResult	O:（未使用）
*
* @return	BOOL	TRUE : 常にTRUE\n
*
* @todo 1. 2005.10.12 [WinRun] 表示更新用アドレスが有効でない場合はスクロール時間指定アドレスも登録しない
* @todo 2. 2009.01.29 [NSRV120]FB#42:一時停止中アイコンが変化しない不具合修正
*/
static BOOL SetDeviceData( 
			void*	pHandle,	//(i)部品ハンドル
			int		wParam,		//(i)メッセージ番号
			void*	lParam,		//(i)メッセージのパラメータ格納エリア
			void*	pResult)	//(o)結果格納エリア
{
	short nRet;
	PPARTS_STRUCT_RUN pMem;
	WORD wData1;
	short nTemp1=0,nTemp2=0,nTemp3;
	PPANEL_DLOG_RUN pDlog = (PPANEL_DLOG_RUN)IPSSGetTrendData(pHandle);
	PPANEL_DLOG_ITEM pItem;
	PPANEL_DLOG_ITEM_RUN pItemR;
	WORD wType;
	WCHAR szFilePath[MAX_PATH];

	pMem = (PPARTS_STRUCT_RUN)IPSSGetMyData( pHandle );

	nRet = 0;
	
	IPSSSetNumrData( pHandle, &pMem->addressCtrlInput, &pMem->numrCtrlInput, TYPE_NON );
	// NSV5:制御フラグＢ接対応
	nTemp1 = IPSSIsCtrlFlag(&pMem->numrCtrlDisp,pMem->nIndirectDisp);
	nRet |= IPSSSetNumrData( pHandle, &pMem->addressCtrlDisp, &pMem->numrCtrlDisp, TYPE_NON );
	if(nTemp1==0 && (pMem->numrCtrlDisp.data.wData & 1))
		pMem->nDrawAll = 1;			// 00.11.28 K.Konomi 非表示から表示時に全部描きなおしが必要
	nTemp1 += IPSSIsCtrlFlag(&pMem->numrCtrlDisp,pMem->nIndirectDisp);

	nTemp2 = (pMem->numrCtrlValid.data.wData & 1);
	nRet |= IPSSSetNumrData( pHandle, &pMem->addressCtrlValid, &pMem->numrCtrlValid, TYPE_NON );
	nTemp2 += (pMem->numrCtrlValid.data.wData & 1);

	nTemp3 = IPSSSetNumrData( pHandle, &pMem->addressBackCol, &pMem->numrBackCol, TYPE_NON );
	nRet |= nTemp3;
	// todo 1. [WinRun]
	if(pMem->nRefresh){
		nRet |= IPSSSetNumrData( pHandle, &pMem->addressRefresh, &pMem->numrRefresh, TYPE_NON );
		IPSSSetNumrData( pHandle, &pMem->addressDispPos, &pMem->numrDispPos, TYPE_NON );
	}
	nRet |= IPSSSetNumrData( pHandle, &pMem->addressDispTime, &pMem->numrDispTime, TYPE_NON );

	if( pMem->wFlickerIndex > 0 && pMem->addressFlicker.nType > TYPE_WORD){		// 00.10.11 K.Konomi ﾌﾘｯｶのトリガが間接指定の時

		if(IPSSSetNumrData( pHandle, &pMem->addressFlicker,	&pMem->numrFlicker, TYPE_NON )){
			IPSSIsNumrData( &pMem->numrFlicker, (void*)&wData1 );	// 前回の値
			wData1 = wData1 & 1;
			// フリッカ登録・フリッカ解除
			if( wData1 == 1 ){
				IPSSPartsStartFlicker( pHandle,  pMem->wFlickerIndex );
			} else {
				IPSSPartsEndFlicker( pHandle );
				pMem->nBlink = 0;
				nRet |= 1;
			}
		}
	}
	if(pDlog && pMem->bGroupNo < pDlog->head.lItemNum){	// 2000.2.17
		//pItem = &pDlog->pItem[pMem->bGroupNo];
		//pItemR = &pDlog->pItemR[pMem->bGroupNo];
		//=================================================================
		//  [NSV3 Porting] : offset calculation for datalog shared memory
		//================================================================
		pItem = (PPANEL_DLOG_ITEM)GETPTR_ADDR(pDlog,offSetItem)+(pMem->bGroupNo);//[NSV3 Porting]
		pItemR = (PPANEL_DLOG_ITEM_RUN)GETPTR_ADDR(pDlog,offSetItemR)+(pMem->bGroupNo);//[NSV3 Porting]
		if(pItem && pItemR){
			/// todo 2. [NSRV120] FB#42????i????~???????j
			if(pItemR->nChanged){
				nRet |= 1;
				pItemR->nPartsAck = 1;
			}
			if(pItemR->nStop != pMem->nOrgStop){	// 00.11.16 K.Konomi Run/Stop changed
				nRet |= 1;
				pMem->nOrgStop = pItemR->nStop;
				pMem->nDrawAll = 1;
			}
		}
	}

	/* NSV6:数値軸スケール設定がある場合に最大値・最小値・しきい値を取得 */
	if( pMem->pOption ){
		if( pMem->pOption->nNumAxisUseScale ){
			wType = TYPE_SHORT + pMem->pOption->nDataType;
			nRet |= IPSSSetNumrData( pHandle, &pMem->pOption->addressNumAxisDispMax, &pMem->numrAxisDispMax, wType );
			nRet |= IPSSSetNumrData( pHandle, &pMem->pOption->addressNumAxisDispMin, &pMem->numrAxisDispMin, wType );
			if( pMem->pOption->nDispHHLLOption ){
				nRet |= IPSSSetNumrData( pHandle, &pMem->pOption->addressNumAxisLevelHH, &pMem->numrAxisLevelHH, wType );
				nRet |= IPSSSetNumrData( pHandle, &pMem->pOption->addressNumAxisLevelLL, &pMem->numrAxisLevelLL, wType );
			}
		}
	}


// 2004-06-16	外部でリセットされたとき対応
	if(pMem->DlogCsv.nDataRead == CSV_MODE_SYNC){			// 外部でリセットされた
		if(pItemR->lHead == -1){
			if( pMem->DlogCsv.lLogCnt > 0 ){
				if((pItem->nTimingInput == 1 && pItemR->nLastTiming == 0) || pItemR->nStop == 1){	// 2004-04-19	条件追加
					// 補正された時間を元に戻す		2004-04-19
					time_t tmTop = pMem->DlogCsv.pSaveTime[0];
					for(int i=0 ; i<pMem->DlogCsv.lLogCnt ; i++ ){
						pMem->DlogCsv.pSaveTime[i] = pMem->tmCsvOldTime + (pMem->DlogCsv.pSaveTime[i] - tmTop);
					}
					pMem->tmDispNew = pMem->DlogCsv.pSaveTime[0];
					pMem->tmPaused  = pMem->DlogCsv.pSaveTime[pMem->DlogCsv.lLogCnt-1];
					pMem->DlogCsv.nDataRead = CSV_MODE_NOTIME;
				}
			}
		}
	}else if(pMem->DlogCsv.nDataRead == CSV_MODE_NOTIME){	// 外部で開始された
		if(pItemR->lHead != -1){
			if( pMem->DlogCsv.lLogCnt > 0 ){
				pMem->DlogCsv.nDataRead = CSV_MODE_SYNC;
			}
		}
	}

	/* CSVﾌｧｲﾙのﾛｰﾄﾞ実施 */
	/* ﾛｰﾄﾞ完了後,部品の再描画を行う */
	if( ( pMem->nCSVstate == CSV_LOAD_UNCOMPLETE ) && ( pMem->nDispAll == 0 ) ){
		IPSSGetCSVInfo( pHandle, IPSSGetMyID( pHandle ), szFilePath );
		if( IPSSTrendLoad( pHandle, pMem->bGroupNo, pMem->pOption->nInputDataOnGraph, szFilePath, ( void* )&pMem->DlogCsv ) > 0 ){
			// 2004-04-08	Ver6　読み出したCSVのみ表示対応
			/* CSVのみ表示する場合は表示位置を最新の位置に移動させる */
			if(pMem->DlogCsv.nDataRead == CSV_MODE_NOTIME || pMem->DlogCsv.nDataRead == CSV_MODE_TIME){
				pMem->tmDispNew = pMem->DlogCsv.pSaveTime[pMem->DlogCsv.lLogCnt-1];
			}

			pMem->tmCsvOldTime = pMem->DlogCsv.pSaveTime[0];		// 読み出した時の先頭時間を保持する	2004-04-19
			/* ファイルが選されて読み出し状態とする */
			/* ログしていない場合は表示時刻をセットする */
			if( pMem->DlogCsv.nDataRead == CSV_MODE_NOTIME ){
				if( pMem->DlogCsv.lLogCnt > 0 ){
					// 重ね表示で読み出したときにログデータが存在しないとき
// 2004-04-08	Ver6　読み出したCSVのみ表示対応		以下2行は必要なさげ・・・。とりあえず上を削除
//					pMem->tmDispNew = pMem->DlogCsv.pSaveTime[0];
					pMem->tmPaused  = pMem->DlogCsv.pSaveTime[pMem->DlogCsv.lLogCnt-1];

// 2004-06-16	処理が足りない
					if((pItem->nTimingInput == 1 && pItemR->nLastTiming == 0) || pItemR->nStop == 1){	// 2004-04-19	条件追加
						// 補正された時間を元に戻す		2004-04-19
						time_t tmTop = pMem->DlogCsv.pSaveTime[0];
						for(int i=0 ; i<pMem->DlogCsv.lLogCnt ; i++ ){
							pMem->DlogCsv.pSaveTime[i] = pMem->tmCsvOldTime + (pMem->DlogCsv.pSaveTime[i] - tmTop);
						}
						pMem->tmDispNew = pMem->DlogCsv.pSaveTime[0];
						pMem->tmPaused  = pMem->DlogCsv.pSaveTime[pMem->DlogCsv.lLogCnt-1];
						pMem->tmDispOld = pMem->DlogCsv.pSaveTime[0];
					}

//@@@
///printf( "Set New=%ld, Pause=%ld\n", pMem->tmDispNew, pMem->tmPaused );
				}
			}
			/* 重ね合わせ表示の場合 */
			else if( pMem->DlogCsv.nDataRead == CSV_MODE_SYNC ){
				;
			}
		}
		pMem->nCSVstate = CSV_LOAD_COMPLETE;
		pMem->nChanged = 1;
		pMem->nDispAll = 1;
	}

	/* 変化があったら変化フラグをONする */
	if( nRet != 0 && nTemp1 != 0 && nTemp2 != 0){
		pMem->nChanged = 1;
	}

	pMem->nDrawInside = 0;
	if(nTemp1==2 && nTemp2==2 && pMem->wFlickerIndex==0 && nTemp3 != 1 && !pMem->nDrawAll){
		pMem->nDrawInside = 1;		// 内側のみ描く
	}

	return TRUE;
}
