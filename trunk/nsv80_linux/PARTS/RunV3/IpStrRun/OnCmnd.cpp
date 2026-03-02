// @(h) OnCmnd.cpp	[SAKAUE_2000_10_13  読み出した値がValidでない場合は変化なしとして抜ける]
// @(h) OnCmnd.cpp

#include "partscommoninclude.h"
#include "StrStruct.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

static BOOL ReadParts(void*,int,void*,void*); 
static BOOL SetDeviceDefault(void*,int,void*,void*); 
static BOOL SetDeviceLocal(void*,int,void*,void*); 
static BOOL SetDeviceData(void*,int,void*,void*); 
static BOOL InitParts(void*,int,void*,void*);
static BOOL QuitParts(void*,int,void*,void*);
static int PartsLoadString( void *pHandle );
int StringDispGetUTF8StringMonitorSize(void* pHandle, void* addrStart, int stringLength);	// 本来はprotectedであるべきだが、C言語なので、ファイルにまたがって使用する場合、externalにしなければならない。
int StringDispGetUTF16StringMonitorSize(void* pHandle, void* addrStart, int stringLength);	// 本来はprotectedであるべきだが、C言語なので、ファイルにまたがって使用する場合、externalにしなければならない。
int StringDispGetMultiByteStringMonitorSize(void* pHandle, void* addrStart, int stringLength);	// 本来はprotectedであるべきだが、C言語なので、ファイルにまたがって使用する場合、externalにしなければならない。

#ifdef CPU_BIGEND
void IPSSChgEndianCap5( PANEL_CAPTION5 *Cap5 );
#endif

#ifdef _LINUX
void* STR_IPPINewParts(
#else
void* IPPINewParts(
#endif
	void* pHandle)	//(o)部品ハンドル
{
	short lang;
	lang = IPSSGetLanguageNum(pHandle);
	PRUNPARTSSTRUCT pMem = (PRUNPARTSSTRUCT)malloc(sizeof(RUNPARTSSTRUCT));
/*KIMURA 2000/10/26 メモリ不足対応 start*/
	if( pMem == NULL ) goto MEMORY_ERR;
	memset(pMem,0,sizeof(RUNPARTSSTRUCT));
	pMem->pCaption = (PPANEL_CAPTION5)malloc(lang*sizeof( PANEL_CAPTION5) );
	if( pMem->pCaption == NULL ) goto MEMORY_ERR;
	memset(pMem->pCaption, 0, lang*sizeof( PANEL_CAPTION5) );
	pMem->paddressStrColor = (PADDRESS_NUM)malloc(lang*sizeof( ADDRESS_NUM ));
	if( pMem->paddressStrColor == NULL ) goto MEMORY_ERR;
	memset(pMem->paddressStrColor, 0, lang*sizeof( ADDRESS_NUM ) );
	pMem->pnumrStrColor = NULL;			// 00.7.1 使わない
	pMem->pPopupNum = (WORD*)malloc(lang*sizeof(WORD));
	if( pMem->pPopupNum == NULL ) goto MEMORY_ERR;
	memset(pMem->pPopupNum, 0, lang*sizeof( WORD ) );
	pMem->nFontNum = (short*)calloc(lang,sizeof(short));
	if( pMem->nFontNum == NULL ) goto MEMORY_ERR;
	return (void*)pMem;
MEMORY_ERR:
	if( pMem ){
		if ( pMem->pCaption ) free( (LPVOID)pMem->pCaption );
		if ( pMem->paddressStrColor ) free( pMem->paddressStrColor );
		if ( pMem->pPopupNum ) free( pMem->pPopupNum );
		if ( pMem->nFontNum ) free( pMem->nFontNum );
		free( pMem );
	}
	return(NULL);
/*KIMURA 2000/10/26 メモリ不足対応 end*/
}

#ifdef _LINUX
void STR_IPPIDeleteParts(
#else
void IPPIDeleteParts(
#endif
	void* pHandle)	//(i)部品ハンドル
{
	int i,j;
	PRUNPARTSSTRUCT pMem = (PRUNPARTSSTRUCT)IPSSGetMyData( pHandle );
	if ( pMem != NULL ){
		if( pMem->pCaption != NULL ) free(pMem->pCaption );
		if( pMem->pvUserData != NULL ) free(pMem->pvUserData );
		if( pMem->nFontNum != NULL ) free( pMem->nFontNum );
		if( pMem->pPopupNum != NULL ) free( pMem->pPopupNum );
		if( pMem->pppmMenu != NULL ) free( pMem->pppmMenu );
		if( pMem->paddressStrColor != NULL ) free( pMem->paddressStrColor );
		if( pMem->pnumrStrColor != NULL ) free( pMem->pnumrStrColor );
		if( pMem->pszInput != NULL ) free( pMem->pszInput );
		if( pMem->pszDisp != NULL ) free( pMem->pszDisp );
		for(i=0;i<4;i++){
			for(j=0;j<2;j++){
				if(pMem->dMacro[i][j].pBuf)
					free(pMem->dMacro[i][j].pBuf);
			}
		}
		free((LPVOID)pMem);
	}
}

#ifdef _LINUX
BOOL STR_IPPIOnCommand( void *pHandle, int wParam, void *lParam, void *pResult )
#else
BOOL IPPIOnCommand( void *pHandle, int wParam, void *lParam, void *pResult )
#endif
{
	BOOL bFlag = 0;

	switch( wParam ){
		case IPPI_COMMAND_GET_PARTS_INFO :			//部品情報取得要求
#ifdef _LINUX
			_stprintf(((PIPPI_PARTSINFO)pResult)->pszBitMap,(""));	//(o)DLLリソースに含まれるビットマップ名を返します。
																			//   (ビットマップは、32*32ドットのものとしてください)
			((PIPPI_PARTSINFO)pResult)->szVersion = 4;					//(o)部品バージョン
			_stprintf(((PIPPI_PARTSINFO)pResult)->szName,(""));	//(o)部品の説明
#else /* _LINUX */
			_tcscpy(((PIPPI_PARTSINFO)pResult)->pszBitMap,_T(""));	//(o)DLLリソースに含まれるビットマップ名を返します。
																			//   (ビットマップは、32*32ドットのものとしてください)
			((PIPPI_PARTSINFO)pResult)->szVersion = 4;					//(o)部品バージョン
			_tcscpy(((PIPPI_PARTSINFO)pResult)->szName,_T(""));	//(o)部品の説明
#endif /* _LINUX */
			break;
		case IPPI_COMMAND_GET_PARTS_NAME :			//部品識別名称取得要求
#ifdef _LINUX
			_stprintf((TCHAR*)pResult,("STR"));
#else /* _LINUX */
			_tcscpy((TCHAR*)pResult,_T("STR"));
#endif /* _LINUX */
			break;
		case IPPI_COMMAND_SET_DEVICE_DEFAULT:
			bFlag = SetDeviceDefault( pHandle, wParam, lParam, pResult);
			break;
		case IPPI_COMMAND_SET_DEVICE_LOCAL:
		bFlag = SetDeviceLocal( pHandle, wParam, lParam, pResult);
			break;
		case IPPI_COMMAND_SET_DEVICE_DATA:
			bFlag = SetDeviceData( pHandle, wParam, lParam, pResult);
			break;
		case IPPI_COMMAND_READ_PARTS:
			*((long*)pResult) = ReadParts( pHandle, wParam, lParam, pResult); 
			break;
		case IPPI_COMMAND_INIT_PARTS:
			bFlag = InitParts(  pHandle, wParam, lParam, pResult); 
			break;
		case IPPI_COMMAND_QUIT_PARTS:
			bFlag = QuitParts(  pHandle, wParam, lParam, pResult); 
			break;
		case IPPI_COMMAND_GET_CAPTION :			//現在表示されている銘板文字列取得要求
			{
				PPANEL_STRING3_RUN pDat;
				pDat = (PPANEL_STRING3_RUN)IPSSGetMyData(pHandle);
				_tcscpy((TCHAR*)pResult,(TCHAR *)pDat->pszDisp);
			}
			break;
		case IPPI_COMMAND_GET_INPUTNO :			//NSV5:部品の入力順序取得
			{
			PPANEL_STRING3_RUN pDat;
			pDat = (PPANEL_STRING3_RUN)IPSSGetMyData(pHandle);
			/* 無効・入力禁止・非表示の場合はフォーカス移動対象としない */
			if ( IPSSIsNumrDisp(&pDat->numrCtrlParts) == 0 ||
				 IPSSIsCtrlFlag(&pDat->numrCtrlInput,pDat->nIndirectInput) == 0 ||
				 IPSSIsCtrlFlag(&pDat->numrCtrlDisp, pDat->nIndirectDisp) == 0  ){
				break;
			}
				*((short*)pResult) = (short)pDat->wInputNo;
			}
			break;

		case IPPI_COMMNAD_CHECK_INPUTTYPE :			//[APT05-048] 入力方法チェック 2005.10.25
			int WINAPI IPSSGetInputMode(void *);
			PPANEL_STRING3_RUN pDat;
			short nTempInput;

			pDat = (PPANEL_STRING3_RUN)IPSSGetMyData(pHandle);			
			nTempInput = ( pDat->nInputType != 2 )	&&	/// ﾎﾟｯﾌﾟｱｯﾌﾟ入力でない
						 ( IPSSGetInputMode( pHandle ) == 1 )&&	/// ｼｽﾃﾑﾃﾝｷｰでない
						 ( pDat->nTempInput == 1 );		/// ﾃﾝﾎﾟﾗﾘ入力あり
			*( ( WORD* )pResult ) = 0x0100 | ( 0x0001 * nTempInput );
			break;
		default:
			bFlag = 1;
			break;
	}
return bFlag;
}

static BOOL ReadParts( 
			void*	pHandle,	//(i)部品ハンドル
			int		wParam,		//(i)メッセージ番号
			void*	lParam,		//(i)メッセージのパラメータ格納エリア
			void*	pResult)	//(o)結果格納エリア
{
	int i,j;
	short lang;
	void *pCapSrc1,*pUsrSrc,*pPopup,*pStrColor,*pPopMenu;
	void *pBufD;
	PPANEL_CAPTION5 pCapSrc;
	WORD *wPopup,wTotal = 0;
	PADDRESS_NUM pAddressNum;
	PPANEL_POPUP_MENU pppMenu;
	WORD wData;
	char *s,*d;
#ifndef _UNICODE
	TCHAR szTemp[(MAX_COMMENT+1)*2];
#endif

	PRUNPARTSSTRUCT pMem = (PRUNPARTSSTRUCT)IPSSGetMyData( pHandle );
	lang = IPSSGetLanguageNum(pHandle);

	pCapSrc1 = (void*)pMem->pCaption;
	pUsrSrc = (void*)pMem->pvUserData;
	pPopup = (void*)pMem->pPopupNum;
	pStrColor = (void*)pMem->paddressStrColor;

	// BLD data -> RUN data
	PBLDPARTSSTRUCT pBuf;

	pBuf = (PBLDPARTSSTRUCT)malloc(sizeof(BLDPARTSSTRUCT));
	if(pBuf == NULL) return(-1);	// error
#ifdef SH_4
	if(	get_PANEL_STRING3(pBuf, (FILE*)lParam) != 1 ){
#else
	if(	IPSSfread(pBuf, sizeof(BLDPARTSSTRUCT), 1, (FILE*)lParam) != 1 ){
#endif /*SH_4*/
		free(pBuf);
		return -2;
	}
#ifdef CPU_BIGEND
	chg_PANEL_STRING3( (void *)pBuf );
#endif /* CPU_BIGEND */

	s = (char *)pBuf;
	d = (char *)pMem;
	for(;d < (char *)(&pMem->numrCtrlInput);)
		*d++ = *s++;
	s = (char *)(&pBuf->szComment);
	d = (char *)(&pMem->szComment);
	for(;d < (char *)(&pMem->numrCtrlParts);)
		*d++ = *s++;
	s = (char *)(&pBuf->dMacro[0][0]);
	d = (char *)(&pMem->dMacro[0][0]);
#ifdef _LINUX
	for(;d < (char *)(&pMem->addressRefresh);)
		*d++ = *s++;
	s = (char *)(&pBuf->addressRefresh);
	d = (char *)(&pMem->addressRefresh);
#endif
	for(;d < (char *)(&pMem->nSpare2);)
		*d++ = *s++;
	free(pBuf);

#ifndef _UNICODE
	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR*)pMem->szComment,
								-1, szTemp, MAX_COMMENT+1, NULL, NULL);
	_tcscpy((LPTSTR)pMem->szComment, szTemp);

	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR*)pMem->szLibName,
								-1, szTemp, BUTTON_LIBNAME_LENGTH+1, NULL, NULL);
	_tcscpy((LPTSTR)pMem->szLibName, szTemp);
#endif

	pCapSrc = (PPANEL_CAPTION5)pCapSrc1;
	wPopup = (WORD*)pPopup;
	pAddressNum = (PADDRESS_NUM)pStrColor;
	for(i = 0;i < lang;i++)
	{
		if( i < pMem->nLang ){
#ifdef SH_4
			get_PANEL_CAPTION5(&pCapSrc[i],(FILE*)lParam);
			IPSSfread(&pAddressNum[i],SZ_ADDRESS_NUM,1,(FILE*)lParam);			
#else
			IPSSfread(&pCapSrc[i],sizeof(PANEL_CAPTION5),1,(FILE*)lParam);
			IPSSfread(&pAddressNum[i],sizeof(ADDRESS_NUM),1,(FILE*)lParam);			
#endif /*SH_4*/
			IPSSfread(&wPopup[i],sizeof(WORD),1,(FILE*)lParam);
#ifdef CPU_BIGEND
			IPSSChgEndianCap5( &pCapSrc[i] );
			IPSSChgEndianAdr( &pAddressNum[i] );
			IPSSChgEndian16( (short *)&wPopup[i] );
#endif /* CPU_BIGEND */
#ifndef _UNICODE
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR*)pCapSrc[i].font.szFontName,
										-1, szTemp, FONT_NAME_LENGTH+1, NULL, NULL);
			_tcscpy(pCapSrc[i].font.szFontName, szTemp);
#endif
			wTotal += wPopup[i];
			if( i == 0 && wPopup[i] != 0){
				pMem->pppmMenu = (PPANEL_POPUP_MENU)calloc(wPopup[i],sizeof(PANEL_POPUP_MENU)); 
				pPopMenu = (void*)pMem->pppmMenu;
				pppMenu = (PPANEL_POPUP_MENU)pPopMenu;
			}else if( wPopup[i] != 0 ){
				pMem->pppmMenu = (PPANEL_POPUP_MENU)realloc(pMem->pppmMenu,wTotal*sizeof(PANEL_POPUP_MENU)); 
				pPopMenu = (void*)pMem->pppmMenu;
				pppMenu = (PPANEL_POPUP_MENU)pPopMenu;
			}
			for( j = 0; j < wPopup[i]; j++ ) {
				IPSSfread(&pppMenu[(wTotal-wPopup[i])+j],sizeof(PANEL_POPUP_MENU),1,(FILE*)lParam);
#ifdef CPU_BIGEND
				for( short k=0 ; k<MAX_COMMENT ; k++ ){
					IPSSChgEndian16( (short *)&pppMenu[(wTotal-wPopup[i])+j].szItem[k] );
				}
#endif /* CPU_BIGEND */
#ifndef _UNICODE
				WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR*)pppMenu[(wTotal-wPopup[i])+j].szItem,
											-1, szTemp, MAX_COMMENT+1, NULL, NULL);
				_tcscpy((LPTSTR)pppMenu[(wTotal-wPopup[i])+j].szItem, szTemp);
#endif
			}
		}
	}
	if( i < pMem->nLang ){
		for(;i < pMem->nLang ;i++)
		{
			IPSSfseek((FILE*)lParam,sizeof(PANEL_CAPTION5)+sizeof(ADDRESS_NUM),SEEK_CUR );
			IPSSfread(&wData,sizeof(WORD),1,(FILE*)lParam);
#ifdef CPU_BIGEND
			IPSSChgEndian16( (short *)&wData );
#endif /* CPU_BIGEND */
			IPSSfseek((FILE*)lParam,wData*sizeof(PANEL_POPUP_MENU),SEEK_CUR );
		}
	}	

	if (pMem->dwUserDataSize > 0) {
		pUsrSrc = (void*)malloc( pMem->dwUserDataSize );
		IPSSfread(pUsrSrc, pMem->dwUserDataSize, 1, (FILE*)lParam);
	}else
		pUsrSrc = NULL;

	// Macro read
	for(i=0;i<4;i++){
		for(j=0;j<2;j++){
			pBufD = NULL;
			if(pMem->dMacro[i][j].ulByteSize > 0){
				pBufD = (void *)malloc(pMem->dMacro[i][j].ulByteSize);
				if(pBufD){
					if(IPSSfread(pBufD,pMem->dMacro[i][j].ulByteSize,1,(FILE*)lParam) != 1) return -1;
					if(j==0){		// Text dataは不要
						free(pBufD);
						pBufD = NULL;
					}
#ifdef CPU_BIGEND
					else{
						chg_MACRO_OBJ( (long)pMem->dMacro[i][j].ulByteSize, pBufD );
					}
#endif
				} else {
					return -2;
				}
			}
			pMem->dMacro[i][j].pBuf = pBufD;
		}
	}
	

	pMem->pCaption = pCapSrc;
	pMem->pvUserData = pUsrSrc;
	pMem->pPopupNum = wPopup;
	pMem->paddressStrColor = pAddressNum;
	if( wTotal != 0 )
		pMem->pppmMenu = pppMenu;
	else
		pMem->pppmMenu = NULL;

	pMem->pszDisp = (_TCHAR*)calloc(((pMem->nLen+2)*2),UNIT_SIZE_OF_UTF8);	// UTF8は1文字3byteの場合があるので、ワーストケースで考えて、単位を3とする。
	pMem->pszInput = (_TCHAR*)calloc(((pMem->nLen+2)*2),UNIT_SIZE_OF_UTF8);	// UTF8は1文字3byteの場合があるので、ワーストケースで考えて、単位を3とする。
		
	//	フリッカインデックス修正
	if( pMem->nFlicker )
		pMem->wFlickerIndex++;

	return 0;
}

//////////////////////////////////////////////////////////////////////////////
/**
 * SetDeviceDefaultの説明\n
 *   モニタ登録する領域の初期化を行う
 * @param	void* 	pHandle 	I : ハンドル \n
 * @param	int		wParam 		I : メッセージ番号（未使用）
 * @param	void*	lParam 		I : メッセージのパラメータ格納エリア（未使用）
 * @param	void*	pResult		O : 結果格納エリア（未使用）
 * @return	 BOOL FALSE : 固定
 * @todo 1. 2007.11.06 [NSV700E] DF1且つSTｱﾄﾞﾚｽの場合ｱﾄﾞﾚｽ＋１する
 * @todo 2. 2013.05.06 [APT13-004] 設定通知用アドレスをモニタ登録する
 */
static BOOL SetDeviceDefault( 
			void*	pHandle,	//(i)部品ハンドル
			int		wParam,		//(i)メッセージ番号
			void*	lParam,		//(i)メッセージのパラメータ格納エリア
			void*	pResult)	//(o)結果格納エリア
{
	int lLen;
	PRUNPARTSSTRUCT pMem = (PRUNPARTSSTRUCT)IPSSGetMyData( pHandle );
	PPANEL_CAPTION5 pCaption;

	IPSSDeviceAdrCopy2NumDefault(pHandle, &pMem->numrCtrlInput,&pMem->addressCtrlInput );
	IPSSDeviceAdrCopy2NumDefault(pHandle, &pMem->numrCtrlDisp,&pMem->addressCtrlDisp );
	IPSSDeviceAdrCopy2NumDefault(pHandle, &pMem->numrCtrlParts,&pMem->addressCtrlParts );

	if( pMem->nBlinkAddress )
		IPSSDeviceAdrCopy2NumDefault(pHandle, &pMem->numrFlicker, &pMem->addressFlicker );
	if( pMem->nIndirectFrame )
		IPSSDeviceAdrCopy2NumDefault(pHandle, &pMem->numrFrame, &pMem->addressFrame );
	if( pMem->nDraw && pMem->nIndirectColor )
		IPSSDeviceAdrCopy2NumDefault(pHandle, &pMem->numrBkColor, &pMem->addressBkColor );
	// 2000.2.12
	if( pMem->nStrColor )
		IPSSDeviceAdrCopy2NumDefault(pHandle, &pMem->numrStrColor, &pMem->addressStrColor );
	
	//  todo 2. [APT13-004] 設定通知用登録
	IPSSDeviceAdrCopy2NumDefault(pHandle, &pMem->numrWrite, &pMem->addressWrite );

	// 00.7.1 文字列データのアドレス個数分をカウントする
	pCaption = &pMem->pCaption[IPSSGetCurrentLanguage(pHandle)];
	
	switch(PARTS_GET_CHARCODE_TYPE(pMem))
	{
		case PARTS_CHARCODE_MULTIBYTE:	// マルチバイト
			if( IPSSIsSystemMenu( pHandle, -1 ) ) {//システムメニュー画面
				lLen = ((pMem->nLen+1)/2);
			}else{
				lLen = StringDispGetMultiByteStringMonitorSize(pHandle,(void*)&pCaption->addressData,pMem->nLen);
				lLen = (lLen+1)/2;	// +1は切り上げ分です。/2はチャネル個数への変換です。
			}
			break;
		default:
		case PARTS_CHARCODE_UTF16:		// UTF16
			if( IPSSIsSystemMenu( pHandle, -1 ) ) {//システムメニュー画面
				lLen = pMem->nLen;
			}else{
				// タグサイズをチェックして最適なチャネル数を計算します。
				lLen = StringDispGetUTF16StringMonitorSize(pHandle,(void*)&pCaption->addressData,pMem->nLen);
			}
			break;
		case PARTS_CHARCODE_UTF8:		// UTF8
			// タグサイズをチェックして最適なバイト数を計算します。
			lLen = StringDispGetUTF8StringMonitorSize(pHandle,(void*)&pCaption->addressData,pMem->nLen);
			lLen = (lLen+1)/2;	// +1は切り上げ分です。/2はチャネル個数への変換です。
			break;
	}
	/// todo 1. DF1且つSTｱﾄﾞﾚｽかどうか判定
	if( IPSSCheckExistenceSTAdreess( pHandle, &pCaption->addressData ) ) {
		/// 特別処理(DF1でSTｱﾄﾞﾚｽなので＋１ﾜｰﾄﾞ分ﾓﾆﾀする)
		lLen += 1;
	}
	
	IPSSDeviceAdrCopy2NumDefaultEx(pHandle, &pMem->numrStrTop, &pCaption->addressData,lLen);

	return 0;
}

//////////////////////////////////////////////////////////////////////////////
/**
 * SetDeviceLocalの説明\n
 *   モニタ登録を行う
 * @param	void* 	pHandle 	I : ハンドル \n
 * @param	int		wParam 		I : メッセージ番号（未使用）
 * @param	void*	lParam 		I : メッセージのパラメータ格納エリア（未使用）
 * @param	void*	pResult		O : 結果格納エリア（未使用）
 * @return	 BOOL FALSE : 固定
 * @see	IPPIOnCommand
 * @todo 1. 2007.11.06 [NSV700E] DF1且つSTｱﾄﾞﾚｽの場合ｱﾄﾞﾚｽ＋１する
 * @todo 2. 2013.05.06 [APT13-004] 設定通知用アドレスをモニタ登録する
 */
static BOOL SetDeviceLocal( 
			void*	pHandle,	//(i)部品ハンドル
			int		wParam,		//(i)メッセージ番号
			void*	lParam,		//(i)メッセージのパラメータ格納エリア
			void*	pResult)	//(o)結果格納エリア
{
	int i,lLen;
	PRUNPARTSSTRUCT pMem = (PRUNPARTSSTRUCT)IPSSGetMyData( pHandle );
	PPANEL_CAPTION5 pCaption;

	IPSSDeviceAdr2Local(pHandle, &pMem->numrCtrlInput,&pMem->addressCtrlInput, CHECK_BOOL );
	IPSSDeviceAdr2Local(pHandle, &pMem->numrCtrlDisp,&pMem->addressCtrlDisp, CHECK_BOOL );
	IPSSDeviceAdr2Local(pHandle, &pMem->numrCtrlParts,&pMem->addressCtrlParts, CHECK_BOOL );

	if( pMem->nBlinkAddress )
		IPSSDeviceAdr2Local(pHandle, &pMem->numrFlicker,&pMem->addressFlicker, CHECK_BOOL );
	if( pMem->nIndirectFrame )
		IPSSDeviceAdr2Local(pHandle, &pMem->numrFrame,&pMem->addressFrame, CHECK_BOOL );
	if( pMem->nDraw && pMem->nIndirectColor )
		IPSSDeviceAdr2Local(pHandle, &pMem->numrBkColor,&pMem->addressBkColor, CHECK_CHANNEL );
	// 2000.2.12
	if( pMem->nStrColor )
		IPSSDeviceAdr2Local(pHandle, &pMem->numrStrColor, &pMem->addressStrColor, CHECK_CHANNEL );
	
	//  todo 2. [APT13-004] 設定通知用登録
	IPSSDeviceAdr2Local(pHandle, &pMem->numrWrite, &pMem->addressWrite, CHECK_BOOL );

	// 00.7.1 文字列データのアドレス個数分を登録する
	pCaption = &pMem->pCaption[IPSSGetCurrentLanguage(pHandle)];

	/* DB5620:文字数が0の時にも登録してしまう件の対策･･･文字数が0の時は登録しない */
	switch(PARTS_GET_CHARCODE_TYPE(pMem))
	{
		case PARTS_CHARCODE_MULTIBYTE:	// マルチバイト
			if( IPSSIsSystemMenu( pHandle, -1 ) ) {//システムメニュー画面
				lLen = ((pMem->nLen+1)/2);
			}else{
				lLen = StringDispGetMultiByteStringMonitorSize(pHandle,(void*)&pCaption->addressData,pMem->nLen);
				lLen = (lLen+1)/2;	// +1は切り上げ分です。/2はチャネル個数への変換です。
			}
			break;
		default:
		case PARTS_CHARCODE_UTF16:		// UTF16
			if( IPSSIsSystemMenu( pHandle, -1 ) ) {//システムメニュー画面
				lLen = pMem->nLen;
			}else{
				// タグサイズをチェックして最適なチャネル数を計算します。
				lLen = StringDispGetUTF16StringMonitorSize(pHandle,(void*)&pCaption->addressData,pMem->nLen);
			}
			break;
		case PARTS_CHARCODE_UTF8:		// UTF8
			// タグサイズをチェックして最適なバイト数を計算します。
			lLen = StringDispGetUTF8StringMonitorSize(pHandle,(void*)&pCaption->addressData,pMem->nLen);
			lLen = (lLen+1)/2;	// +1は切り上げ分です。/2はチャネル個数への変換です。
			break;
	}
	if( lLen > 0 ){
		/// todo 1. DF1且つSTｱﾄﾞﾚｽかどうか判定
		if( IPSSCheckExistenceSTAdreess( pHandle, &pCaption->addressData ) ) {
			/// 特別処理(DF1でSTｱﾄﾞﾚｽなので＋１ﾜｰﾄﾞ分ﾓﾆﾀする)
			lLen += 1;
		}
		/* 文字列の先頭を登録 */
		IPSSDeviceAdr2Local(pHandle, &pMem->numrStrTop, &pCaption->addressData, CHECK_BYTE_CHANNEL );
		/* 2CH以上使用する場合は残りの部分を登録 */
		for( i = 1; i < lLen; i++ ){
			IPSSDeviceAdr2LocalEx(pHandle, NULL,&pCaption->addressData,i, CHECK_BYTE_CHANNEL );
		}
	}

	/* NSV5:B接対応(間接指定ではない時はA接扱い) */
	if( pMem->addressCtrlInput.nType < TYPE_LOCAL ){
		pMem->nIndirectInput = 0;
	}
	if( pMem->addressCtrlDisp.nType < TYPE_LOCAL ){
		pMem->nIndirectDisp = 0;
	}

	return 0;
}

//////////////////////////////////////////////////////////////////////////////
/**
 * SetDeviceDataの説明\n
 *   モニタした結果を取り込む
 * @param	void* 	pHandle 	I : ハンドル \n
 * @param	int		wParam 		I : メッセージ番号（未使用）
 * @param	void*	lParam 		I : メッセージのパラメータ格納エリア（未使用）
 * @param	void*	pResult		O : 結果格納エリア（未使用）
 * @see	IPPIOnCommand
 * @return	 BOOL FALSE : 固定
 */
static BOOL SetDeviceData( 
			void*	pHandle,	//(i)部品ハンドル
			int		wParam,		//(i)メッセージ番号
			void*	lParam,		//(i)メッセージのパラメータ格納エリア
			void*	pResult)	//(o)結果格納エリア
{
	WORD wData1, wData2;
	short nRet = 0,nRet2 = 0,nTemp1,nTemp2,nTemp3,nTemp4;
	short nValid;

	PRUNPARTSSTRUCT pMem = (PRUNPARTSSTRUCT)IPSSGetMyData( pHandle );

	pMem->nDrawInside = 0;

	nValid = pMem->nStringsOK;	// 00.10.20 K.Konomi 画面切換後最初はnStringsOK=0であるがその時は変化時のマクロは走らせない
	nRet |= (short)PartsLoadString( pHandle );
	if(nRet && nValid && pMem->nMacroChange && pMem->dMacro[3][1].ulByteSize > 0){	// 00.10.20 K.Konomi 画面切換後最初はnValid=0であるがその時は変化時のマクロは走らせない
		IPSSCallMacroProgram(pHandle,&pMem->dMacro[3][1],0,0,IPSS_MACRO_VALUE_CHANGE,NULL);
	}

	//	入力制御
	IPSSSetNumrData( pHandle, &pMem->addressCtrlInput, &pMem->numrCtrlInput, TYPE_NON );

	//	表示制御
	// NSV5:制御フラグＢ接対応
	nTemp1 = IPSSIsCtrlFlag(&pMem->numrCtrlDisp,pMem->nIndirectDisp);
	nRet2 |= IPSSSetNumrData( pHandle, &pMem->addressCtrlDisp, &pMem->numrCtrlDisp, TYPE_NON );
	nRet |= nRet2;
	nTemp1 += IPSSIsCtrlFlag(&pMem->numrCtrlDisp,pMem->nIndirectDisp);


	//	部品制御
	nTemp2 = ( pMem->numrCtrlParts.data.wData & 0x1 );
	nRet2 |= IPSSSetNumrData( pHandle, &pMem->addressCtrlParts, &pMem->numrCtrlParts, TYPE_NON );
	nRet |= nRet2;
	nTemp2 += ( pMem->numrCtrlParts.data.wData & 0x1 );

	//	フリッカ制御
	nTemp3 = 0;
	if( pMem->wFlickerIndex > 0 && pMem->nBlinkAddress ){
		wData1 = wData2 = 0;		// 00.10.14 K.Konomi 初期化漏れ
		IPSSIsNumrData( &pMem->numrFlicker, (void*)&wData1 );	// 前回の値
		wData1 = wData1 & 1;
		// フリッカアドレス値取得
		if(IPSSSetNumrData( pHandle, &pMem->addressFlicker, &pMem->numrFlicker, TYPE_NON )){
			IPSSIsNumrData( &pMem->numrFlicker, (void*)&wData2 );	// 今回の値
			wData2 = wData2 & 1;
			// フリッカ登録・フリッカ解除
			if( wData1 == 0 && wData2 == 1 )		// OFF->ON
				IPSSPartsStartFlicker( pHandle,  pMem->wFlickerIndex );
			else if( wData1 == 1 && wData2 == 0 ){	// ON-> OFF
				IPSSPartsEndFlicker( pHandle );
				pMem->nBlink = 0;
				pMem->nChanged = 1;
			}
		}
		nTemp3 = 1;
	}


	//	枠凹凸制御
	if( pMem->nIndirectFrame ){
		nRet |= IPSSSetNumrData( pHandle, &pMem->addressFrame, &pMem->numrFrame, TYPE_NON );
		IPSSIsNumrData( &pMem->numrFrame, (void*)&wData2 );	// 今回の値
		pMem->nState = wData2&1;
	}

	//	背景色制御
	nTemp4 = 0;
	if( pMem->nDraw && pMem->nIndirectColor ){
		nTemp4 = IPSSSetNumrData( pHandle, &pMem->addressBkColor, &pMem->numrBkColor, TYPE_NON );
		nRet |= nTemp4;
	}
	// 2000.2.12  文字色間接
	if( pMem->nStrColor )
		nRet |= IPSSSetNumrData( pHandle, &pMem->addressStrColor, &pMem->numrStrColor, TYPE_NON );

	if(pMem->nInputChanged){
		nRet |= 1;
		pMem->nInputChanged = 0;
	}
	if(pMem->szLibName[0]){
		IPSSSetMyExUsrData( pHandle, pMem->dwUserDataSize, pMem->pvUserData );
		nRet |= IPSSCallUserDllFunc(pHandle,IPPI_DLL_SETDATA,(LPTSTR)pMem->szLibName,wParam);
	}

	if( nRet != 0 && nTemp1 != 0 && nTemp2 != 0 )
		pMem->nChanged = 1;
	if( nRet2 != 0 && nTemp1 != 0 && nTemp2 != 0 )
		pMem->nChanged = 2;

	if(nTemp1==2 && nTemp2==2 && nTemp3 !=1 && nTemp4 != 1 && !pMem->nIndirectFrame)
		pMem->nDrawInside = 1;		// 内側のみフラグ

	return 0;
}

static BOOL InitParts(
			void*	pHandle,	//(i)部品ハンドル
			int		wParam,		//(i)メッセージ番号
			void*	lParam,		//(i)メッセージのパラメータ格納エリア
			void*	pResult)	//(o)結果格納エリア
{
	int i,nLang;
	PRUNPARTSSTRUCT pMem = (PRUNPARTSSTRUCT)IPSSGetMyData( pHandle );

	nLang = IPSSGetLanguageNum(pHandle);
	for( i = 0; i < nLang; i++ ){
		pMem->nFontNum[i] = 0;
	}

	if( pMem->wFlickerIndex > 0 && pMem->addressFlicker.nType <= TYPE_WORD )
		IPSSPartsStartFlicker(pHandle, pMem->wFlickerIndex ); 
	
	IPSSSetMyExUsrData( pHandle, pMem->dwUserDataSize, pMem->pvUserData );
	IPSSCallUserDllFunc( pHandle, IPPI_DLL_INIT, (LPTSTR)pMem->szLibName, 0 );

	pMem->nBlink = 0;					//	フリッカ状態 0:OFF 1:ON
	pMem->nChanged = 0;					//	表示関係変化 0:なし 1:あり
	pMem->nOverlap = 0;					//	重なり描画	 0:他部品 1:自部品
	pMem->nDisp = 0;						//	表示中
	pMem->nState = 0;					//	状態 0:OFF 1:ON
	pMem->nInputChanged = 0;			//  文字入力ありフラグ
#ifdef _LINUX /* 初期表示チェック用 2000.08.21 */
	pMem->nNotDisped = 1;				//  1:表示されなかった 0:表示された
	pMem->nValidStrings = 0;			// 00.10.2 K.Konomi
	pMem->nStringsOK = 0;				// 00.10.20 K.Konomi
	pMem->nDispAfterKeyin=1;			// NSV6.02:04.08.06 Key入力後の描画許可ﾌﾗｸﾞ
#endif /*_LINUX*/
	return 0;
}

static BOOL QuitParts(
			void*	pHandle,	//(i)部品ハンドル
			int		wParam,		//(i)メッセージ番号
			void*	lParam,		//(i)メッセージのパラメータ格納エリア
			void*	pResult)	//(o)結果格納エリア
{

	PRUNPARTSSTRUCT pMem = (PRUNPARTSSTRUCT)IPSSGetMyData( pHandle );
	IPSSSetMyExUsrData( pHandle, pMem->dwUserDataSize, pMem->pvUserData );
	IPSSCallUserDllFunc( pHandle, IPPI_DLL_QUIT, (LPTSTR)pMem->szLibName, 0 );
	return 0;
}

/////////////////////////////////////////////////////////////////////////////
/**
* 文字列部品の文字データの取得し変化有無を返す\n
*
* @param	void		*pHandle	I:部品ハンドル
*
* @return	0 = 変化無し\n
* @return	1 = 変化有り\n
*
* @see	SetDeviceData
 * @todo 1. 2007.11.06 [NSV700E] DF1且つSTｱﾄﾞﾚｽの場合ﾓﾆﾀの先頭は文字列長が入るため考慮する
*
*/
static int PartsLoadString( void *pHandle )
{
	_TCHAR szBuf[(STRING_MAX_CHAR+1)*UNIT_SIZE_OF_UTF8] = {0};	// UTF8の場合、1文字3byteの場合があるので、単位を3とする。
	PPANEL_CAPTION5 pCaption=NULL;
	size_t 	size	= 0;
	char 	*pc 	= NULL;
	char 	*pcBuf 	= NULL;
	int 	i		= 0;
	int 	iRet	= 0;
	int stringLength = 0;

	PRUNPARTSSTRUCT pMem = (PRUNPARTSSTRUCT)IPSSGetMyData( pHandle );
	int		nUnicode=PARTS_GET_CHARCODE_TYPE(pMem);	// ユニコード設定
	pCaption = &pMem->pCaption[IPSSGetCurrentLanguage(pHandle)];
	
	switch(nUnicode)
	{
		case PARTS_CHARCODE_MULTIBYTE:	// マルチバイト
			if( IPSSIsSystemMenu( pHandle, -1 ) ) {//システムメニュー画面
				size = (pMem->nLen+1)/2;
			}else{
				stringLength = StringDispGetMultiByteStringMonitorSize(pHandle,(void*)&pCaption->addressData,pMem->nLen);
				size = (stringLength+1)/2;
			}
			break;
		default:
		case PARTS_CHARCODE_UTF16:		// UTF16
			if( IPSSIsSystemMenu( pHandle, -1 ) ) {//システムメニュー画面
				size = pMem->nLen;
			}else{
				// タグサイズをチェックして最適なチャネル数を計算します。
				size = StringDispGetUTF16StringMonitorSize(pHandle,(void*)&pCaption->addressData,pMem->nLen);
			}
			break;
		case PARTS_CHARCODE_UTF8:		// UTF8
			// タグサイズをチェックして最適なバイト数を計算します。
			stringLength = StringDispGetUTF8StringMonitorSize(pHandle,(void*)&pCaption->addressData,pMem->nLen);
			size = (stringLength+1)/2;	// +1は切り上げ分です。/2はチャネル個数への変換です。
			break;
	}
	pc = (char *)pMem->pszDisp;
	pcBuf = (char *)szBuf;
	
	//	共有メモリからデータロード
	memset(szBuf, 0, sizeof(szBuf));
	pMem->nValidStrings = 1;			// 00.10.2 K.Konomi

	if(IPSSIsLocalDevice(pHandle,&pCaption->addressData)){	// 00.7.1 ローカルアドレスはモニタ登録されている
		NUM_NUM_RUN numr = {0};
		int			nAddrPos=0;
		WORD		nByte=0, nLen=0;
		/// todo 1. DF1且つSTｱﾄﾞﾚｽかどうか判定
		if( IPSSCheckExistenceSTAdreess( pHandle, &pCaption->addressData ) ) {
			/// 特別処理(DF1でSTｱﾄﾞﾚｽなので１ﾜｰﾄﾞ目からｻｲｽﾞを取得する)
			memcpy(&numr,&pMem->numrStrTop,sizeof(numr));
			numr.nValid = 0;
			IPSSSetNumrData( pHandle, &pCaption->addressData, &numr, TYPE_NON );
			if(numr.nValid == 0){
#ifdef _LINUX
				pMem->nValidStrings = 0;			// まだデータが確定してない時は入力させない
#endif
				memset(&pcBuf[i*sizeof(WORD)],0,sizeof(WORD));
				return(0);									//	変化なし
			}
			nByte = numr.data.wData;						// ワード位置０から文字列の長さ（ﾊﾞｲﾄ）を取得する
			/// ﾜｰﾄﾞ位置０と部品の文字列長さを比較し文字列最大長さを求める
			/// ※ﾜｰﾄﾞ位置０は、ﾊﾞｲﾄ数なので最終的にはﾜｰﾄﾞｻｲｽﾞにする必要がある
			switch(nUnicode)
			{
				case PARTS_CHARCODE_MULTIBYTE:	// マルチバイト
					nLen = pMem->nLen;
					break;
				default:
				case PARTS_CHARCODE_UTF16:		// UTF16
					nLen = (pMem->nLen)*2;
					break;
				case PARTS_CHARCODE_UTF8:		// UTF8
					// タグサイズをチェックして最適なバイト数を計算します。
					nLen = stringLength;
					break;
			}
			if( nByte < nLen ) {
				// 文字列バイト数が設定されている最大バイト数を超えていた場合、最大バイト数をチャネルサイズに変換します。UTF8は奇数バイトで終わる可能性があるため、MultiByteと同じ扱いとします。
				switch(nUnicode)
				{
					case PARTS_CHARCODE_MULTIBYTE:	// マルチバイト
					case PARTS_CHARCODE_UTF8:		// UTF8
						size = ((nByte+1)/2);
						break;
					default:
					case PARTS_CHARCODE_UTF16:		// UTF16
						size = (nByte/2);
						break;
				}
			} else {
				nByte = nLen;
			}
			nAddrPos = 1;					// 文字列格納開始ｱﾄﾞﾚｽは、１ﾜｰﾄﾞ目から
		} else {
			nAddrPos = 0;					// 文字列格納開始ｱﾄﾞﾚｽは、0ﾜｰﾄﾞ目から
		}

		for(i=0;i<(int)size;i++,nAddrPos++){	// 文字列点数分モニタ結果を読み出す
			memcpy(&numr,&pMem->numrStrTop,sizeof(numr));
			numr.wLocalNum += nAddrPos;
			numr.nValid = 0;
			IPSSSetNumrData( pHandle, &pCaption->addressData, &numr, TYPE_NON );
			if(numr.nValid == 0){
#ifdef _LINUX
				pMem->nValidStrings = 0;			// 00.10.2 K.Konomi まだデータが確定してない時は入力させない
#endif
				memset(&pcBuf[i*sizeof(WORD)],0,sizeof(WORD));
			} else {

				// 2006.05.15	FX対応（ｴﾝﾃﾞｨｱﾝ変換必要なら上位/下位入れ替える）
				WORD nWork;
				switch(nUnicode)
				{
					default:
					case PARTS_CHARCODE_UTF16:		// UTF16
					case PARTS_CHARCODE_UTF8:		// UTF8
						nWork = numr.data.wData;
						break;
					case PARTS_CHARCODE_MULTIBYTE:	// マルチバイト
						if(IPSSIsCpuLittleEnd(pHandle, &pCaption->addressData)){
							nWork = ((numr.data.wData & 0xFF00) >> 8) | ((numr.data.wData & 0xFF) << 8);
						}else{
							nWork = numr.data.wData;
						}
						break;
				}
				memcpy(&pcBuf[i*sizeof(WORD)],&nWork,sizeof(WORD));

			}
		}
		/// todo 1. DF1且つSTｱﾄﾞﾚｽかどうか判定
		switch(nUnicode)
		{
			case PARTS_CHARCODE_MULTIBYTE:	// マルチバイト
			case PARTS_CHARCODE_UTF8:		// UTF8
				if((nAddrPos) && (nByte%2))
				{
					/// ﾏﾙﾁﾊﾞｲﾄもしくはUTF8で奇数ﾊﾞｲﾄの場合、最後にNULLｾｯﾄしておく
					pcBuf[nByte] = NULL;
				}
				break;
			default:
			case PARTS_CHARCODE_UTF16:		// UTF16
				break;
		}
	} else {
		IPSSGetMemData(pHandle,&pCaption->addressData, pcBuf,(long)size,0, CHECK_BYTE_CHANNEL, false );
	}

#ifdef _LINUX
	// [SAKAUE_2000_10_13]
	// [読み出した値がValidでない場合は変化なしとして抜ける]
	// [Start]
	if(pMem->nValidStrings == 0)
		return(0);									//	変化なし
	// [End]
	pMem->nStringsOK = 1;				// 00.10.20 K.Konomi 値が確定した事を記憶
#endif

	/* NSV6.02:nValidStringが[1]の場合は文字描画してもOK */
	pMem->nDispAfterKeyin=1;
	
	//	変化があるか？
	iRet = 0;
	switch(nUnicode)
	{
		case PARTS_CHARCODE_MULTIBYTE:	// マルチバイト
			//========================================================================================
			//  [NSV3 Porting] :String character handling
			//========================================================================================
			for ( i = 0 ; i < pMem->nLen ; i++ )
			{
#ifdef _LINUX								//NSV3 porting : one char issue for StringI/P
				if ( pc[i] != pcBuf[i] || pc[i+1] != pcBuf[i+1])
#else
				if ( pc[i] != pcBuf[i] )
#endif
				{
					iRet = 1;							//	変化あり
					break;
				}
				if ( pc[i] == '\0' )
				{
					if ( pcBuf[i] == '\0')
						iRet = 0;						//	変化なし
					else
						iRet = 1;						//	変化あり
					break;
				}
				if ( pcBuf[i] == '\0' )
				{
					iRet = 1;							//	変化あり
					break;
				}
			}
			break;
		default:
		case PARTS_CHARCODE_UTF16:		// UTF16
			for ( i = 0 ; i < pMem->nLen ; i++ )
			{
				if ( ((WCHAR*)pMem->pszDisp)[i] != ((WCHAR*)szBuf)[i] )
				{
					iRet = 1;							//	変化あり
					break;
				}
				if ( ((WCHAR*)pMem->pszDisp)[i] == '\0' )
				{
					if ( ((WCHAR*)szBuf)[i] == '\0' )
						iRet = 0;						//	変化なし
					else
						iRet = 1;						//	変化あり
					break;
				}
				if ( ((WCHAR*)szBuf)[i] == '\0' )
				{
					iRet = 1;							//	変化あり
					break;
				}
			}
			break;
		case PARTS_CHARCODE_UTF8:		// UTF8
			//========================================================================================
			//  [NSV3 Porting] :String character handling
			//========================================================================================
			for ( i = 0 ; i < stringLength ; i++ )
			{
#ifdef _LINUX								//NSV3 porting : one char issue for StringI/P
				if ( pc[i] != pcBuf[i] || pc[i+1] != pcBuf[i+1])
#else
				if ( pc[i] != pcBuf[i] )
#endif
				{
					iRet = 1;							//	変化あり
					break;
				}
				if ( pc[i] == '\0' )
				{
					if ( pcBuf[i] == '\0')
						iRet = 0;						//	変化なし
					else
						iRet = 1;						//	変化あり
					break;
				}
				if ( pcBuf[i] == '\0' )
				{
					iRet = 1;							//	変化あり
					break;
				}
			}
			break;
	}

	if ( iRet == 0 )
		return(0);									//	変化なし
	
CHG_END:
	switch(nUnicode)
	{
		case PARTS_CHARCODE_MULTIBYTE:	// マルチバイト
			size = sizeof(char) * (pMem->nLen + 1);
			break;
		default:
		case PARTS_CHARCODE_UTF16:		// UTF16
			size = sizeof(WCHAR) * (pMem->nLen + 1);
			break;
		case PARTS_CHARCODE_UTF8:		// UTF8
			// タグサイズをチェックして最適なバイト数を計算します。+1はNULL分？
			size = stringLength + 1;
			break;
	}
	memcpy(pc, pcBuf, size);
	return(1);										//	変化あり
}


/////////////////////////////////////////////////////////////////////////////
/**
* StringDispGetUTF8StringMonitorSizeの説明。\n
* 文字列部品でモニタするサイズ(Byte)を返す\n
*
* @param	void		*pHandle		I:部品ハンドル
*			void*		addrStart		I:アドレス情報
*			int			stringLength	I:部品に設定されている最大文字数
*
* @return	int		モニタ可能な最大バイト数 \n
*					タグ以外なら文字数×UNIT_SIZE_OF_UTF8（byte）を返す。\n
*					タグかつタグサイズが文字数以上で、文字数×UNIT_SIZE_OF_UTF8より小さい場合、タグサイズ（byte）を返す。\n
*					タグかつタグサイズが文字数×UNIT_SIZE_OF_UTF8より大きい場合、文字数×UNIT_SIZE_OF_UTF8（byte）を返す。\n
*					タグかつタグサイズが文字数以下だった場合、エラーなのだが、ここでは何もせず、文字数×UNIT_SIZE_OF_UTF8（byte）を返す。（エラーは別の場所でチェックされます） \n
*
* @see	SetDeviceData, SetDeviceLocal, SetDeviceDefault
*
*/
int StringDispGetUTF8StringMonitorSize(void* pHandle, void* addrStart, int stringLength)
{
	DWORD	dwArrayElementNum=0;								// タグが配列の要素数を入れるためのバッファ
	int		nDataType=0;										// タグのデータ型を入れるためのバッファ
	int		stringMaxByteSize=stringLength*UNIT_SIZE_OF_UTF8;	// 必要なデータサイズ（byte）
	int		tagByteSize=0;										// タグサイズ（byte）

	// タグを使用している場合、タグサイズを確認する。
	// まず、タグの情報を取得します。
	if(FALSE == IPSSGetTagType(pHandle,(ADDRESS_NUM*)addrStart,nDataType,dwArrayElementNum))
	{	// タグ情報が取得できなかったとき
		// タグではないので、文字数×3byteがモニタ登録するバイト数になります。
		// stringMaxByteSizeの初期値で文字数×UNIT_SIZE_OF_UTF8を入れているので、ここでは何もしません。
	}
	else
	{	// タグ情報が取得できたとき
		// 要素数を確認します。STRINGでない場合でも、その型のサイズのバッファとして扱います。
		nDataType=IPSSChangeDataTypeToDataSize( pHandle, nDataType );
		tagByteSize=(nDataType*dwArrayElementNum);
		// タグサイズがどの範囲にあるか確認します。
		if((stringLength<=tagByteSize)
		&& (tagByteSize<=stringMaxByteSize))
		{	// 文字数(個) <= タグサイズ(byte) <= 文字数×UNIT_SIZE_OF_UTF8(byte) 
			// タグサイズが文字数以上で、かつ、文字数×UNIT_SIZE_OF_UTF8より小さい場合、タグサイズがモニタ可能サイズとなる。
			stringMaxByteSize=tagByteSize;
		}
		else
		{	// タグサイズ(byte) > 文字数(個)×UNIT_SIZE_OF_UTF8(byte)の場合
			// タグサイズによって制限がかかることはないので、文字数×UNIT_SIZE_OF_UTF8がそのままモニタ可能サイズとなる。
			// stringMaxByteSizeの初期値で文字数×UNIT_SIZE_OF_UTF8を入れているので、ここでは何もしません。

			// 文字数（個）よりタグサイズ（byte）が小さかった場合
			// そもそもエラーの設定なので、後でその数値を元にチェックをかけることでエラーになるようにします。
			// 本来は文字数（stringLength）を返すべきですが、どうせエラーになるので、文字数×UNIT_SIZE_OF_UTF8を入れておきます。
			// stringMaxByteSizeの初期値で文字数×UNIT_SIZE_OF_UTF8を入れているので、ここでは何もしません。
		}
//		TODO:: To be checked later
//		if( (tagByteSize == stringMaxByteSize)
//		 && (0 != (stringMaxByteSize&1))
//		 && (IPSSCheckNexHost((WORD)(((ADDRESS_NUM*)addrStart)->data.localdevDev.wStation))) )
//		{	// タグサイズが文字サイズと同じで、かつ、奇数バイトの場合
//			// 偶数に丸めます。
//			stringMaxByteSize&=0xFFFFFFFE;
//		}
	}
	return stringMaxByteSize;
}
	
/////////////////////////////////////////////////////////////////////////////
/**
* StringDispGetUTF16StringMonitorSizeの説明。\n
* 文字列部品でモニタするサイズ(Word)を返す\n
*
* @param	void		*pHandle		I:部品ハンドル
*			void*		addrStart		I:アドレス情報
*			int			stringLength	I:部品に設定されている文字数
*
* @return	int		モニタ可能な最大ワード数 \n
*					タグ以外なら文字数を返す。\n
*					タグかつタグサイズが文字数×2以上の場合、文字数を返す。\n
*					タグかつタグサイズが文字数以下だった場合、エラーなのだが、ここでは何もせず、文字数×2（byte）を返す。（エラーは別の場所でチェックされます） \n
*
* @see	SetDeviceData, SetDeviceLocal, SetDeviceDefault
*
*/
int StringDispGetUTF16StringMonitorSize(void* pHandle, void* addrStart, int stringLength)
{
	DWORD	dwArrayElementNum=0;								// タグが配列の要素数を入れるためのバッファ
	int		nDataType=0;										// タグのデータ型を入れるためのバッファ
	int		stringMaxByteSize=stringLength * sizeof(WCHAR);		// 必要なデータサイズ（byte）
	int		tagByteSize=0;										// タグサイズ（byte）

	// タグを使用している場合、タグサイズを確認する。
	// まず、タグの情報を取得します。
	if(FALSE == IPSSGetTagType(pHandle,(ADDRESS_NUM*)addrStart,nDataType,dwArrayElementNum))
	{	// タグ情報が取得できなかったとき
		// タグではないので、文字数がモニタ登録するワード数になります。
		stringMaxByteSize=stringLength;
	}
	else
	{	// タグ情報が取得できたとき
		// 要素数を確認します。STRINGでない場合でも、その型のサイズのバッファとして扱います。
		nDataType=IPSSChangeDataTypeToDataSize( pHandle, nDataType );
		tagByteSize=(nDataType*dwArrayElementNum);
		// タグサイズを確認します。
		if( tagByteSize>=stringMaxByteSize)
		{	// タグサイズ(byte) >= 文字数(個)*2(byte) 
			// タグサイズが文字数以上の場合、文字数がモニタ登録するワード数になります。
			stringMaxByteSize = stringLength;
		}
		else
		{	
			// 文字数（個）*2(byte)よりタグサイズ（byte）が小さかった場合
			// そもそもエラーの設定なので、後でその数値を元にチェックをかけることでエラーになるようにします。
			// 本来は文字数（stringLength）を返すべきですが、どうせエラーになるので、文字数×2を入れておきます。
			// stringMaxByteSizeの初期値で文字数×2を入れているので、ここでは何もしません。
		}
	}
	return stringMaxByteSize;
}

/////////////////////////////////////////////////////////////////////////////
/**
* StringDispGetMultiByteStringMonitorSizeの説明。\n
* 文字列部品でモニタするサイズ(Byte)を返す\n
*
* @param	void		*pHandle		I:部品ハンドル
*			void*		addrStart		I:アドレス情報
*			int			stringLength	I:部品に設定されている最大文字数
*
* @return	int		モニタ可能な最大バイト数 \n
*					タグ以外なら文字数を返す。\n
*					タグかつタグサイズが文字数より大きい場合、文字数を返す。\n
*					タグかつタグサイズが文字数以下だった場合、エラーなのだが、ここでは何もせず、文字数×2（byte）を返す。（エラーは別の場所でチェックされます） \n
*
* @see	SetDeviceData, SetDeviceLocal, SetDeviceDefault
*
*/
int StringDispGetMultiByteStringMonitorSize(void* pHandle, void* addrStart, int stringLength)
{
	DWORD	dwArrayElementNum=0;								// タグが配列の要素数を入れるためのバッファ
	int		nDataType=0;										// タグのデータ型を入れるためのバッファ
	int		stringMaxByteSize=stringLength;						// 必要なデータサイズ（byte）
	int		tagByteSize=0;										// タグサイズ（byte）

	// タグを使用している場合、タグサイズを確認する。
	// まず、タグの情報を取得します。
	if(FALSE == IPSSGetTagType(pHandle,(ADDRESS_NUM*)addrStart,nDataType,dwArrayElementNum))
	{	// タグ情報が取得できなかったとき
		// タグではないので、文字数がモニタ登録するbyte数になります。
		// stringMaxByteSizeの初期値で文字数を入れているので、ここでは何もしません。
	}
	else
	{	// タグ情報が取得できたとき
		// 要素数を確認します。STRINGでない場合でも、その型のサイズのバッファとして扱います。
		nDataType=IPSSChangeDataTypeToDataSize( pHandle, nDataType );
		tagByteSize=(nDataType*dwArrayElementNum);
		// タグサイズを確認します。
		if( tagByteSize>stringMaxByteSize)
		{	// タグサイズ(byte) >= 文字数(個)(byte) 
			// タグサイズが文字数以上の場合、文字数がモニタ登録するbyte数になります。
			// stringMaxByteSizeの初期値で文字数を入れているので、ここでは何もしません。
		}
		else if( tagByteSize==stringMaxByteSize)
		{	// タグサイズ(byte)==文字数(個)(byte)
//			TODO:: To be checked later
//			if((0 != (stringMaxByteSize&1))
//			&& (IPSSCheckNexHost((WORD)(((ADDRESS_NUM*)addrStart)->data.localdevDev.wStation))))
//			{	// サイズが奇数バイトの場合でFull読出しの場合
//				// 偶数に丸めます。
//				stringMaxByteSize&=0xFFFFFFFE;
//			}
			// 偶数バイトなら何もしません。
		}
		else
		{	
			// 文字数（個）(byte)よりタグサイズ（byte）が小さかった場合
			// そもそもエラーの設定なので、後でその数値を元にチェックをかけることでエラーになるようにします。
			stringMaxByteSize=stringLength * sizeof(WCHAR);
		}
	}
	return stringMaxByteSize;
}
