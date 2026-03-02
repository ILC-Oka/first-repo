// @(h) AlmDisp.cpp  s.nakamura 2000.11.9 流れ文字速度を4段階に拡張 
// @(h) AlmDisp.cpp  s.nakamura 2000.10.4 SW通知でBCD変換を追加 
// @(h) AlmDisp.cpp	 [SAKAUE_2000_09_19 アラーム表示間隔の設定値を0から4までとして修正]
// @(h) AlmDisp.cpp
/*KIMURA 2000/10/26 メモリ不足対応*/

#include "partscommoninclude.h"
#include "StructAlmDisp.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

static int IsRestration( PPANEL_ALARM_RUN pparAlarm, PPANEL_ALARM_DATA ppadData, WORD wID, int i );
#ifdef CPU_BIGEND
void IPSSChgEndianCap2( PANEL_CAPTION2 *Cap2 );
#endif


#ifndef _LINUX
static BOOL Zoom( void* pHandle );
#endif
#ifdef _LINUX
static BOOL InitParts( void* pHandle, int wParam, void* lParam, void* pResult);
static BOOL SetDeviceDefault( void* pHandle, int wParam, void* lParam,	void* pResult);
static BOOL SetDeviceLocal( void* pHandle, int wParam, void* lParam, void* pResult);
static BOOL SetDeviceData(	void* pHandle, int wParam, void* lParam, void* pResult);
static BOOL ReadParts(	void* pHandle, int wParam, void* lParam, void* pResult);
#endif //_LINUX

/**
 * アラームが発生・解除したかの状態を返す関数です。\n
 * @param void  *pHandle \n
 *         I: 部品ハンドルのポインタ\n
 * @param ULONG ulVal \n
 *         I: モニタ値(0/1)\n
 * @param PPANEL_ALARM_RUN pAlarm\n
 *         I: ｱﾗｰﾑﾗﾝ専用構造体のポインタ\n
 * @param int nPos\n
 *         I: 調べるItem配列番号\n
 * @return BOOL 1:発生／0:解除 \n
 * @see SetDeviceData(),GetNextMessageID() \n
 * @note 2003.09.26 DB5616対応不具合対応で追加 \n
 *       AlarmRun.cppに同じ関数がある。将来改造がある場合IPSS3に移動し共通関数化する。
 */
BOOL ALM_GetAlarmStatus(void *pHandle,int nVal,PPANEL_ALARM_RUN pAlarm, int nPos )
{
	// Ver5(=0x500)以下のバージョンは、常に立上がりで確認
	if( pAlarm == NULL ) {
		return 0;
	}
	if ( IPSSGetVersionInfo(pHandle) < ALARM_VERSION_5 ) {
		/// V4データは、立上りのみ、値1=発生／値0=解除
		if( nVal )	{ return 1; }
		else 		{ return 0; }
	}

	// V5ﾃﾞｰﾀの場合は、pItemV5がNULL
	if ( !pAlarm->pItemV5 ) {
		return 0;
	}
	PPANEL_ALARM_ITEM_RUN_V5 pItemV5 = &pAlarm->pItemV5[nPos];
	
	/// 検知パターンでそれぞれ発生／解除状態を返す。
	if ( pItemV5->nMode == 0 ) {
		/// 立上りの場合、値1=発生／値0=解除
		if( nVal )	{ return 1; }
		else		{ return 0; }
	} else {
		/// 立下がの場合、値0=発生／値1=解除
		if( nVal )	{ return 0; }
		else 		{ return 1; }
	}
}


#ifdef _LINUX
void* ALM_IPPINewParts(
#else
void* IPPINewParts(
#endif
	void* pHandle)	//(o)部品ハンドル
{
	PPANEL_ALMDISP_USER_RUN	pMem;
	WORD wNum;
/*KIMURA 2000/10/26 メモリ不足対応 start*/
	pMem = (PPANEL_ALMDISP_USER_RUN)malloc(sizeof(PANEL_ALMDISP_USER_RUN));
	/* メモリが無いときはそこで終わる */
	if( pMem == NULL ) goto MEMORY_ERR;
	memset(pMem,0,sizeof(PANEL_ALMDISP_USER_RUN));

	wNum = IPSSGetLanguageNum( pHandle );
		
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

#ifdef _LINUX
void ALM_IPPIDeleteParts(
#else
void IPPIDeleteParts(
#endif
	void* pHandle)	//(i)部品ハンドル
{
	PPANEL_ALMDISP_USER_RUN	pMem;
	int i,j;
	pMem = (PPANEL_ALMDISP_USER_RUN)pHandle;
	pMem = (PPANEL_ALMDISP_USER_RUN)IPSSGetMyData( pHandle );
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
		if(pMem->bpFlowStrTb) free(pMem->bpFlowStrTb);
		free((LPVOID)pMem);
	}
}

static BOOL InitParts(
		void*	pHandle,	//(i)部品ハンドル
		int		wParam,		//(i)メッセージ番号
		void*	lParam,		//(i)メッセージのパラメータ格納エリア
		void*	pResult)	//(o)結果格納エリア
{
	int i,nLang;
	PPANEL_ALMDISP_USER_RUN	pMem;
	pMem = (PPANEL_ALMDISP_USER_RUN)IPSSGetMyData( pHandle );

	nLang = IPSSGetLanguageNum(pHandle);
	for( i = 0; i < nLang; i++ ){
		pMem->nFontNum[i] = 0;
	}

	if( pMem->nBlink > 0 ){
		if( pMem->addrBlink.nType == TYPE_WORD)	// 2000.2.11 Bugfix
			IPSSPartsStartFlicker(pHandle, pMem->nBlink ); 
	}

	pMem->nState = 0;
	pMem->nChanged = 0;
	pMem->nOverlap = 0;
	pMem->nDisp = 0;
	pMem->nBlinkOnOff = 0;
	memset(&pMem->paiItem,0,sizeof(PANEL_ALARM_ITEM));
	memset(&pMem->padData,0,sizeof(PANEL_ALARM_DATA));
	pMem->wPosition = 0;
	pMem->wID = 0;
	pMem->nFlowStrOn = 0;
	pMem->nFlowStrCnt = 0;		/* 流れ文字表示カウンタを０ */
	pMem->nFlowStrPosCnt = 0;	/* 流れ文字表示位置カウンタを０ */
	RECT rBox;
	IPSSGetMyRect ( pHandle, &rBox );

	/* NSV6:アラーム流れ文字補正 */
	RECT rInside;
	short lang = IPSSGetCurrentLanguage(pHandle);
	// 2007.05.08 とりあえず文字を渡してサイズを取得する
	TCHAR szString[10] = {0};
	szString[0] = 0x64;
	int nFontSize = IPSSGetFontWidthForFlowString( pHandle, ( IPSS_CAPTION * )&pMem->pCaption[lang], szString );
	
	IPSSDrawBox( pHandle, NULL, NULL, &rBox, &rInside,
				 IPSS_RECT1, 0,	-1, pMem->nLineSize, 0, 0, 0 );
	/* 内側矩形ｻｲｽﾞから左端ﾋﾟｯﾀﾘとなる右側開始位置を算出する */
	pMem->nFlowOffset = (rInside.right - rInside.left)%nFontSize;
	pMem->nFlowStart = (short)(rInside.right - pMem->nFlowOffset);
	if( IPSSGetVersionInfo( pHandle ) < 0x600 ){
		pMem->nFlowFlg = 0;
	}else{
		pMem->nFlowFlg = 1;
	}

	pMem->nFlowPosShift = SHIFT_CLEAR;	/* NSV621:流れ文字ずらしﾌﾗｸﾞ初期化 */

	pMem->nDispAll = 1;			//  最初は全部表示 2000.11.28
	return TRUE;
}

#ifdef _LINUX
BOOL ALM_IPPIOnCommand(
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
			_stprintf(((PIPPI_PARTSINFO)pResult)->pszBitMap,(""));	//(o)DLLリソースに含まれるビットマップ名を返します。
			((PIPPI_PARTSINFO)pResult)->szVersion = 200;				//(o)部品バージョン
			_stprintf(((PIPPI_PARTSINFO)pResult)->szName,("ｱﾗｰﾑ/ｲﾍﾞﾝﾄ表示"));			//(o)部品の説明
			break;

		case IPPI_COMMAND_GET_PARTS_NAME :			//部品識別名称取得要求
			_stprintf((TCHAR*)pResult,("ALM"));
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
			break;
#ifndef _LINUX
		case IPPI_COMMAND_ZOOM :
			bFlag = Zoom( pHandle );
			break;
#endif
	}

	return bFlag;
}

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
	PPANEL_ALMDISP_USER_RUN pSrc;
// Y.Tsuji 95対応 >>
#ifndef _UNICODE
	TCHAR szTemp[(MAX_COMMENT+1)*2];
#endif
// << Y.Tsuji 95対応

	pSrc = (PPANEL_ALMDISP_USER_RUN)IPSSGetMyData( pHandle );
	lang = IPSSGetLanguageNum(pHandle);
	
	//銘板エリアのポインタを保存
	pCapSrc1 = (void*)pSrc->pCaption;
	pDateFormat = (void*)pSrc->wDateFormat;
	pTimeFormat = (void*)pSrc->wTimeFormat;
	
	//コピーする
#ifdef SH_4
	get_PANEL_ALMDISP(pSrc,(FILE*)lParam);
#else
	IPSSfread(pSrc,sizeof(PANEL_ALMDISP_USER),1,(FILE*)lParam);
#endif /*SH_4*/
#ifdef CPU_BIGEND
	chg_PANEL_ALMDISP( (void *)pSrc );
#endif /* CPU_BIGEND */
	
	lang = IPSSGetLanguageNum(pHandle);
	
	//銘板エリアをコピーする(OFF表示用)
	pCapSrc = (PPANEL_CAPTION2)pCapSrc1;
	for(i = 0;i < lang;i++)
	{
		if( i < pSrc->nLang )
		{
#if SH_4
			get_PANEL_CAPTION2(&pCapSrc[i],1,(FILE*)lParam);
#else
			IPSSfread(&pCapSrc[i],sizeof(PANEL_CAPTION2),1,(FILE*)lParam);
#endif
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
			} else {	// 00.10.18 K.Konomi free失敗を避けるため
				pSrc->dMacro[i][j].pBuf = NULL;
			}
		}
	}
	if(pSrc->nFlowStr && pSrc->nFlowAllMessage){
		PPANEL_ALARM_RUN pparAlarm = (PPANEL_ALARM_RUN)IPSSGetAlarmData( pHandle );
		if(pparAlarm){
			/// todo 1. 2004.12.10 APT04-095不具合修正
			if( pparAlarm->lItemNum > 0 ) {
				pSrc->bpFlowStrTb = (BYTE*)malloc(pparAlarm->lItemNum);
				if(pSrc->bpFlowStrTb == NULL) { return -1; }
				memset(pSrc->bpFlowStrTb,0,pparAlarm->lItemNum);
			} else {
				pSrc->bpFlowStrTb = NULL;
			}
		} else {
			pSrc->bpFlowStrTb = NULL;
		}
	}

	return 0;
}
static BOOL SetDeviceDefault( 
			void*	pHandle,	//(i)部品ハンドル
			int		wParam,		//(i)メッセージ番号
			void*	lParam,		//(i)メッセージのパラメータ格納エリア
			void*	pResult)	//(o)結果格納エリア
{
	PPANEL_ALMDISP_USER_RUN pMem;

	pMem = (PPANEL_ALMDISP_USER_RUN)IPSSGetMyData( pHandle );
	IPSSDeviceAdrCopy2NumDefault(pHandle, &pMem->numrCtrlInput,&pMem->addressCtrlInput );
	IPSSDeviceAdrCopy2NumDefault(pHandle, &pMem->numrCtrlDisp,&pMem->addressCtrlDisp );
	IPSSDeviceAdrCopy2NumDefault(pHandle, &pMem->numrCtrlAll,&pMem->addrCtrlAll );
	IPSSDeviceAdrCopy2NumDefault(pHandle, &pMem->numrColor,&pMem->addrColor );
	IPSSDeviceAdrCopy2NumDefault(pHandle, &pMem->numrBlink,&pMem->addrBlink );
	IPSSDeviceAdrCopy2NumDefault(pHandle, &pMem->numrLine,&pMem->addrLine );
	IPSSDeviceAdrCopy2NumDefault(pHandle, &pMem->numrOnOff,&pMem->addrOnOff );
	IPSSDeviceAdrCopy2NumDefault(pHandle, &pMem->numrFlowOn,&pMem->addrFlowOn );
	return 0;
}

static BOOL SetDeviceLocal( 
			void*	pHandle,	//(i)部品ハンドル
			int		wParam,		//(i)メッセージ番号
			void*	lParam,		//(i)メッセージのパラメータ格納エリア
			void*	pResult)	//(o)結果格納エリア
{
	PPANEL_ALMDISP_USER_RUN pMem;

	pMem = (PPANEL_ALMDISP_USER_RUN)IPSSGetMyData( pHandle );
	IPSSDeviceAdr2Local(pHandle, &pMem->numrCtrlInput,&pMem->addressCtrlInput , CHECK_BOOL );
	IPSSDeviceAdr2Local(pHandle, &pMem->numrCtrlDisp,&pMem->addressCtrlDisp , CHECK_BOOL  );
	IPSSDeviceAdr2Local(pHandle, &pMem->numrCtrlAll,&pMem->addrCtrlAll , CHECK_BOOL  );
	IPSSDeviceAdr2Local(pHandle, &pMem->numrColor,&pMem->addrColor , CHECK_CHANNEL  );
	IPSSDeviceAdr2Local(pHandle, &pMem->numrBlink,&pMem->addrBlink , CHECK_BOOL  );
	IPSSDeviceAdr2Local(pHandle, &pMem->numrLine,&pMem->addrLine , CHECK_BOOL  );
	IPSSDeviceAdr2Local(pHandle, &pMem->numrOnOff,&pMem->addrOnOff , CHECK_BOOL  );
	IPSSDeviceAdr2Local(pHandle, &pMem->numrFlowOn,&pMem->addrFlowOn , CHECK_BOOL  );

	/* NSV5:B接対応(間接指定ではない時はA接扱い) */
	if( pMem->addressCtrlInput.nType < TYPE_LOCAL ){
		pMem->nIndirectInput = 0;
	}
	if( pMem->addressCtrlDisp.nType < TYPE_LOCAL ){
		pMem->nIndirectDisp = 0;
	}

	return 0;
}

BOOL ALM_CheckAlarmType(PPANEL_ALMDISP_USER_RUN pMem,PPANEL_ALARM_ITEM_RUN pItem)
{
	if(pMem->nGroup && pMem->wGroupSelect != pItem->nGroup) return FALSE;
	if(pMem->nDispAlarmH && pItem->nClass == 0) return TRUE;
	if(pMem->nDispAlarmM && pItem->nClass == 1) return TRUE;
	if(pMem->nDispAlarmL && pItem->nClass == 2) return TRUE;
	if(pMem->nDispEvent && pItem->nClass == 3) return TRUE;
	return FALSE;
}

/* @todo 1. 2017/02/15 [APT16-017]アラーム発生中にアラーム履歴を初期化すると、$SW18の値が初期化されず、0に戻らなくなる*/
static BOOL SetDeviceData( 
			void*	pHandle,	//(i)部品ハンドル
			int		wParam,		//(i)メッセージ番号
			void*	lParam,		//(i)メッセージのパラメータ格納エリア
			void*	pResult)	//(o)結果格納エリア
{
	short nRet;
	PPANEL_ALMDISP_USER_RUN pMem;
	WORD wData1, wData2;
	short nTemp1=0,nTemp2=0,nTemp3=0;
	short nSpeedSetting;					/* 00.11.09 流れ文字スピードを４段階にする		*/

	pMem = (PPANEL_ALMDISP_USER_RUN)IPSSGetMyData( pHandle );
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

	if( pMem->nBlink > 0 ){
		wData1 = wData2 = 0;		// 00.10.14 K.Konomi 初期化漏れ
		IPSSIsNumrData( &pMem->numrBlink, (void*)&wData1 );	// 前回の値
		wData1 = wData1 & 1;
		// フリッカアドレス値取得
		nRet |= IPSSSetNumrData( pHandle, &pMem->addrBlink, &pMem->numrBlink, TYPE_NON );

		IPSSIsNumrData( &pMem->numrBlink, (void*)&wData2 );	// 今回の値
		wData2 = wData2 & 1;
		// フリッカ登録・フリッカ解除
		if( wData1 == 0 && wData2 == 1 )		// OFF->ON
			IPSSPartsStartFlicker( pHandle,  pMem->nBlink );
		else if( wData1 == 1 && wData2 == 0 ){	// ON-> OFF
			IPSSPartsEndFlicker( pHandle );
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

	PPANEL_ALARM_RUN pparAlarm;
	pparAlarm = (PPANEL_ALARM_RUN)IPSSGetAlarmData( pHandle );
	PPANEL_ALARM_ITEM_RUN pItem;
	BOOL bFirst = TRUE;
#ifdef FILETIME_VERSTION
	FILETIME fTime;
#else
	time_t fTime;
#endif
	WORD wPriority;
	int nIndex=-1;
	int i;
	if(pparAlarm){
		pItem = &pparAlarm->pItem[0];
		/* ONしているAlarmで最も新しく優先度の高いものを探す */
		for(i=0;i<pparAlarm->lItemNum;i++,pItem++){
			if(!ALM_CheckAlarmType(pMem,pItem)) continue;	/* 表示対象外 */
			if(pMem->bpFlowStrTb && pMem->bpFlowStrTb[i]) continue;	/* 表示済み */
			//todo 1. [APT16-017]修正した後、初期化する時にnLastをクリアしないので、「ON回数!=0」の判断処理を追加する。
			if( ALM_GetAlarmStatus(pHandle,pItem->nLast,pparAlarm, i) && // [NSV5]2003.09.26 DB5616対応
				!pItem->nConfirmed &&
				pItem->ulOnCnt != 0){		/* ON している && 未確認 && ON 回数!=0 */
				if(bFirst){
					bFirst = FALSE;
#ifdef FILETIME_VERSTION
					memcpy(&fTime,&pItem->fTimeOn,sizeof(FILETIME));
#else
					memcpy(&fTime,&pItem->fTimeOn,sizeof(time_t));
#endif
					wPriority = pItem->wPriority;
					nIndex = i;
				} else {
#ifdef FILETIME_VERSTION
					if(CompareFileTime(&pItem->fTimeOn,&fTime) > 0 && pItem->wPriority>=wPriority){
						memcpy(&fTime,&pItem->fTimeOn,sizeof(FILETIME));
#else
					// 2000.2.9
//					if((ULONG)pItem->fTimeOn > (ULONG)fTime && pItem->wPriority>=wPriority){
//					if(pItem->wPriority>wPriority || ((ULONG)pItem->fTimeOn > (ULONG)fTime && pItem->wPriority==wPriority)){
					if(pItem->wPriority < wPriority || ((ULONG)pItem->fTimeOn > (ULONG)fTime && pItem->wPriority==wPriority)){	// 00.12.12 K.Konomi 優先度が逆
						memcpy(&fTime,&pItem->fTimeOn,sizeof(time_t));
#endif
						wPriority = pItem->wPriority;
						nIndex = i;
					}
				}
			}
		}
		if(nIndex < 0){		/* not found */
			if(pMem->wID != 0){
				pMem->nChanged = 1;
				pMem->wID = 0;
			}
			if(pMem->bpFlowStrTb) memset(pMem->bpFlowStrTb,0,pparAlarm->lItemNum);
		} else {
			if(pMem->nFlowStr){
#ifndef _LINUX
				WORD wMode = IPSSRcDllGetMode(pHandle);		// 01.1.9 K.Konomi NS-Designer flag
#endif
				if(pMem->nFlowIndirect){
					WORD wFlow;
					short nRetw;
					nRetw = IPSSSetNumrData( pHandle, &pMem->addrFlowOn, &pMem->numrFlowOn, TYPE_NON );
					IPSSIsNumrData( &pMem->numrFlowOn, (void*)&wFlow );	/* 今回の値 */
					pMem->nFlowStrOn = wFlow;
					if(nRetw != 0){		/* 間接指定値が変化 */
						pMem->nChanged = 1;
						if(wFlow){
							pMem->nFlowStrCnt = 0;		/* 流れ文字表示カウンタを０ */
							pMem->nFlowStrPosCnt = 0;	/* 流れ文字表示位置カウンタを０ */
						}
					} else if(wFlow){
						pMem->nFlowStrCnt++;

						/* 00.11.09 流れ文字スピードを４段階にする	s.nakamura	*/
						if ((pMem->nFlowFast) && (!pMem->nFlowFast2)) {		/* 100ms	*/
#ifdef _LINUX
							nSpeedSetting = 1;
#else
							nSpeedSetting = (wMode==7)? 1:0;	// 01.1.9 K.Konomi 従来の互換性
#endif
						} 
						else if ((pMem->nFlowFast) && (pMem->nFlowFast2)) {	/* 1000ms	*/
							nSpeedSetting = FLOW_SPEED_SLOW * 2;
						}
						else if ((!pMem->nFlowFast) && (pMem->nFlowFast2)) {	/* 1500ms	*/
							nSpeedSetting = FLOW_SPEED_SLOW * 3;
						}
						else {												/* 500ms	*/
							nSpeedSetting = FLOW_SPEED_SLOW;
						}						
						if (pMem->nFlowStrCnt > nSpeedSetting){
							pMem->nFlowStrPosCnt++;
							pMem->nChanged = 1;
							pMem->nFlowStrCnt = 0;
							if( pMem->nFlowFlg ){
								/* NSV621:全角文字をずらさないで描画していたら、次の流れ表示でずらす */
								if( pMem->nFlowPosShift == SHIFT_SET ){
									pMem->nFlowPosShift = SHIFT_NEXT;
								}
								/* NSV621:半角分ずらして描画していたら、次の流れ表示で位置を戻す */
								else if( pMem->nFlowPosShift == SHIFT_END ){
									pMem->nFlowPosShift = SHIFT_CLEAR;
#ifndef _UNICODE /* ﾏﾙﾁﾊﾞｲﾄの場合は次の文字へ先頭を移動する */
									pMem->nFlowStrPosCnt++;
#endif
								}
							}
						}
					}
				} else {
					pMem->nFlowStrOn = 1;
					pMem->nFlowStrCnt++;

					/* 00.11.09 流れ文字スピードを４段階にする	s.nakamura	*/
					if ((pMem->nFlowFast) && (!pMem->nFlowFast2)) {		/* 100ms	*/
#ifdef _LINUX
						nSpeedSetting = 1;
#else
						nSpeedSetting = (wMode==7)? 1:0;	// 01.1.9 K.Konomi 従来の互換性
#endif
					} 
					else if ((pMem->nFlowFast) && (pMem->nFlowFast2)) {	/* 1000ms	*/
						nSpeedSetting = FLOW_SPEED_SLOW * 2;
					}
					else if ((!pMem->nFlowFast) && (pMem->nFlowFast2)) {	/* 1500ms	*/
						nSpeedSetting = FLOW_SPEED_SLOW * 3;
					}
					else {												/* 500ms	*/
						nSpeedSetting = FLOW_SPEED_SLOW;
					}
					if (pMem->nFlowStrCnt > nSpeedSetting){
						pMem->nFlowStrPosCnt++;
						pMem->nChanged = 1;
						pMem->nFlowStrCnt = 0;
						if( pMem->nFlowFlg ){
							/* NSV621:全角文字をずらさないで描画していたら、次の流れ表示でずらす */
							if( pMem->nFlowPosShift == SHIFT_SET ){
								pMem->nFlowPosShift = SHIFT_NEXT;
							}
							/* NSV621:半角分ずらして描画していたら、次の流れ表示で位置を戻す */
							else if( pMem->nFlowPosShift == SHIFT_END ){
								pMem->nFlowPosShift = SHIFT_CLEAR;
#ifndef _UNICODE /* ﾏﾙﾁﾊﾞｲﾄの場合は次の文字へ先頭を移動する */
								pMem->nFlowStrPosCnt++;
#endif
							}
						}
					}
				}
			} else {
				pMem->nFlowStrOn = 0;
			}
			if(pMem->wID != nIndex+1){
				pMem->nChanged = 1;
				pMem->wID = nIndex+1;
				pMem->nFlowStrCnt = 0;
			}
		}
	}
	if( nRet != 0 && nTemp1 != 0 && nTemp2 != 0)
		pMem->nChanged = 1;

	if(nTemp1==2 && nTemp2==2 && nTemp3 !=1 && pMem->nBlink==0 && !pMem->bOnOff)
		pMem->nDrawInside = 1;		// 内側のみフラグ
	return TRUE;
}
#ifndef PANEL_VER3
int IsRestration( PPANEL_ALARM_RUN pparAlarm, PPANEL_ALARM_DATA ppadData, WORD wID, int i )
{
	int j;
	int nHeadAlarm = pparAlarm->nHeadAlarm;
	FILETIME ft1,ft2;

	if( wID != pparAlarm->pData[i].wID )
		return 1;
	
	memcpy(&ft1,&pparAlarm->pData[i].fTime,sizeof(FILETIME));
	memcpy(&ft2,&ppadData->fTime,sizeof(FILETIME));
	if( CompareFileTime(&ft1, &ft2) != 0 )
		return 1;
	
	if( pparAlarm->pData[i].nConfirmed )
		return 1;

	if( i <= nHeadAlarm ){
		for(j = i + 1; j <= nHeadAlarm; j++ ){
			if( (pparAlarm->pData[i].wID == pparAlarm->pData[j].wID) && !pparAlarm->pData[j].nOnOff )
				return 1;
		}
	}else{
		for(j = i + 1; j < pparAlarm->nMaxAlarm; j++ ){
			if( (pparAlarm->pData[i].wID == pparAlarm->pData[j].wID) && !pparAlarm->pData[j].nOnOff )
				return 1;
		}
		for(j = 0; j <= nHeadAlarm; j++ ){
			if( (pparAlarm->pData[i].wID == pparAlarm->pData[j].wID) && !pparAlarm->pData[j].nOnOff )
				return 1;
		}
	}
	return 0;
}
#endif

//////////////////////////////////////////////////////////////////////////////
/**
* アラーム・イベント表示部品で必要なイベント処理実施\n
*   NSV5:制御フラグのA/B接点対応\n
*
* @param	void	*pHandle	I : 部品ハンドル
* @param	int		wParam		I : IPPIメッセージ番号
* @param	void	*lParam		I : メッセージのパラメータ格納エリア
* @param	void	*pResult	O : 結果格納エリア\n
*								[wParam=IPPI_EVENT_PRECHECK]\n
*								  0:イベント処理しない\n
*								  1:イベント処理する\n
*								[wParam=IPPI_EVENT_PRECHECK以外]\n
*								  0:正常終了
*
* @return	BOOL : 常にTRUE
*
* @see	IPPIOnEvent
*/
static BOOL EventParts( 
	void* pHandle,	//(i)部品ハンドル
	int wParam,		//(i)メッセージ番号
	void* lParam,	//(i)メッセージのパラメータ格納エリア
	void* pResult)	//(o)結果格納エリア
{
	PPANEL_ALMDISP_USER_RUN partsData;
	void* pMem;
	pMem = IPSSGetMyData(pHandle);
	partsData = (PPANEL_ALMDISP_USER_RUN)pMem;
	short nPassword;
	RECT rBounds, rectFrame;
	ULONG ulTemp = 0;
	WORD wOffNoWrite=0;
	long *lRet;
	int iRet;
#ifdef _LINUX
	static void *pHandle1;		// 00.10.20 K.Konomi Password入力後に値がずれるので記憶しておく
	static int wParam1;			// 00.10.20 K.Konomi Password入力後に値がずれるので記憶しておく
#endif

	lRet = (long *)pResult;
	*lRet = 0;
	//	入力許可を確認
	if ( IPSSIsNumrDisp(&partsData->numrCtrlAll) == 0)
		return TRUE;									//	無効時
	//  NSV5:制御フラグＢ接対応
	if ( IPSSIsCtrlFlag(&partsData->numrCtrlInput,partsData->nIndirectInput) == 0 ){
		return TRUE;									//	入力禁止中
	}
	if(wParam == IPPI_EVENT_PRECHECK){
		*lRet = 1;
		return TRUE;		// 入力は受け付ける時
	}

	//	パスワード確認
	if ( wParam == IPPI_EVENT_MOUSE_ON || wParam == IPPI_EVENT_HOT_KEY )
	{
		nPassword = partsData->nPassWord;
		if( IPSSPasswordStringCheck( pHandle, nPassword ) == 1 ){
			//	パスワードも登録がある
			IPSSGetMyRect( pHandle, &rBounds );
			IPSSGetMyFrame( pHandle, &rectFrame );
#ifdef _LINUX		// 00.10.20 K.Konomi Password入力後に値がずれるので記憶しておく
			pHandle1 = pHandle;
			wParam1 = wParam;
#endif
			if ( IPSSInputPassword(pHandle,	nPassword,
									&rBounds, &rectFrame) != 1 )
			{
				lRet = (long *)pResult;
				*lRet = -1;
				return TRUE;						//	パスワード間違え
			}
#ifdef _LINUX		// 00.10.20 K.Konomi Password入力後に値がずれるのでset
			pHandle = pHandle1;
			wParam = wParam1;
#endif
		}
	}

	PPANEL_ALARM_RUN pparData;
	pparData = (PPANEL_ALARM_RUN)IPSSGetAlarmData( pHandle );
	//	書き込み実施
	switch(wParam)
	{
		case IPPI_EVENT_MOUSE_OFF:					//	マウスOFF
			break;
		case IPPI_EVENT_MOUSE_ON:
			if( partsData->wID != 0 ){
				if( partsData->nMacroClick && partsData->dMacro[0][1].ulByteSize > 0 &&
					partsData->dMacro[0][1].pBuf){
					/* ｱﾗｰﾑ押下時のﾏｸﾛ */
					long lAdrCB,lAdrCW;
					WORD wNum;

					IPSSGetSystemAddress(pHandle,&lAdrCB,&lAdrCW);
// 2004-04-27	$SWのBCD／バイナリ対応
					wNum = partsData->wID;
					IPSSCnvSWBcdBin(pHandle, TYPE_ALARM, CNVTYPE_BIN2BCD, &wNum);
					IPSSVsmSetCWWord(pHandle, lAdrCW + PANEL_SYSCW_ALARM_ID,wNum, 0);

					iRet = IPSSCallMacroProgram(pHandle,&partsData->dMacro[0][1],0,0,IPSS_MACRO_ALARM_CLICK,NULL);
					if(iRet != 0){
						*lRet = -1;
						return TRUE;
					}
				}
				if( partsData->nDelMsg ){
					pparData = (PPANEL_ALARM_RUN)IPSSGetAlarmData( pHandle );
#ifdef FILETIME_VERSTION
					FILETIME ftNow;
					SYSTEMTIME stNow;
#else
					time_t ftNow;
#endif
					pparData->pItem[partsData->wID-1].nConfirmed = 1;
					pparData->wFlag |= ALARMS_CHANGED;		/* 変化有り */
#ifdef FILETIME_VERSTION
					GetSystemTime(&stNow);
					SystemTimeToFileTime(&stNow, &ftNow);
					memcpy(&pparData->pItem[partsData->wID-1].fTimeConfirm,&ftNow,sizeof(FILETIME));
#else
					time(&ftNow);
					memcpy(&pparData->pItem[partsData->wID-1].fTimeConfirm,&ftNow,sizeof(time_t));
#endif
					if(pparData->pItem[partsData->wID-1].nSave){
						if(pparData->pItem[partsData->wID-1].nClass == EVENT_CLASS_NO)
							pparData->wFlag |= EVENTH_CHANGED;		/* 変化有り */
						else
							pparData->wFlag |= ALARMH_CHANGED;		/* 変化有り */
					}
					partsData->nFlowStrPosCnt = 0;
				}
				/* 2007.03.28 */
				// todo 2.
				/* コンテンツ切換有無 */
				if( partsData->nUseContents ){
					ADDRESS_NUM addrContents	= {0};
					BOOL bRet = FALSE;
					/* アラーム連動情報取得 */
					bRet = IPSSGetContentsInfo4Alarm(pHandle, partsData->nPageJump ? &pparData->pItem[partsData->wID-1].wPage : NULL, NULL, &addrContents);
					/* コンテンツ切換実施 */
					if (bRet)
					{
						IPSSSetMemData(pHandle, &addrContents, &pparData->pItemV700[partsData->wID-1].wContents, 1, 0, CHECK_CHANNEL, false );
					}
				}
				if( partsData->nPageJump ){
					IPSSPnlCommandButton(pHandle, 0, (int)pparData->pItem[partsData->wID-1].wPage);
					if(IPSSIsPopupPage(pHandle,pparData->pItem[partsData->wID-1].wPage)>0){
						IPSSReadAndDraw( pHandle );		/* popup なら描画する */
					}
				} else if(partsData->nDelMsg){
					IPSSReadAndDraw( pHandle );
				}
			}
			break;
		case IPPI_EVENT_HOT_KEY:
			break;
	}
	
	return TRUE;
}

#ifdef _LINUX
BOOL ALM_IPPIOnEvent(
#else
BOOL IPPIOnEvent(
#endif
	void* pHandle,	//(i)部品ハンドル
	int wParam,		//(i)メッセージ番号
	void* lParam,	//(i)メッセージのパラメータ格納エリア
	void* pResult)	//(o)結果格納エリア
{
	BOOL bFlag = 0;

	switch( wParam ){
		case IPPI_EVENT_MOUSE_ON:
		case IPPI_EVENT_MOUSE_OFF:
		case IPPI_EVENT_HOT_KEY:
		case IPPI_EVENT_PRECHECK:
			bFlag = EventParts( pHandle, wParam, lParam, pResult );
			break;
		default:
			bFlag = TRUE;
			break;
	}

	return bFlag;
}

#ifndef _LINUX
static BOOL Zoom( void* pHandle )
{
	PPANEL_ALMDISP_USER_RUN pOrgData = NULL;							/* オリジナルデータのポインタ */
	PPANEL_ALMDISP_USER_RUN pData 	= NULL;								/* 変換後データのポインタ */
	short nZoom 		= 0;										/* 倍率 */

	pData 	= (PPANEL_ALMDISP_USER_RUN)IPSSGetMyData( pHandle );		/* オリジナルデータ取得*/
	pOrgData = (PPANEL_ALMDISP_USER_RUN)IPSSGetMyOrgData( pHandle );	/* 変換後データ取得 */
	nZoom = IPSSGetZoomScreen( pHandle );									/* 倍率取得 */

	pData->nLineSize = ZOOM( nZoom, pOrgData->nLineSize );		/* 倍率変換 */

	pData->nChanged = 1;												/* 更新フラグON */
	
	return TRUE;
}
#endif
