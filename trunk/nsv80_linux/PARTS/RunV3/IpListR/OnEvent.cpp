// @(h) OnEvent.cpp

#include "partscommoninclude.h"
#include "ListStruct.h"
#include "RCDLLH.h"
#include "TagUtl.h"
#ifdef DMALLOC
#include "dmalloc.h"
#endif

static BOOL EventParts(void*,int,void*,void*);
static int PartsListEvent( void*, WORD*);
#ifdef _LINUX	/* 00/11/17 mod by nakata */
int List_SetListSelString(void *pHandle, ULONG ulSelNum);
#else /* _OS9000 */
static int SetListSelString(void *pHandle, ULONG ulSelNum);
#endif /* _OS9000 */

/* [NSV6606] リトライ中に同期読み書きを行うと、ロック状態になる件対策 2006.11.25  */
#include "nsconst.h"
//================================
// [NSV3 Porting] <swap macro>
//================================
#ifdef _LINUX
#define SWAPWORD(a)		((a>>8)&0xff)|((a<<8)&0xff00)
#endif/*_LINUX*/
int WINAPI PNLStartMonitorControl(void *pHandle, int nMonFlag );
int WINAPI PNLStopMonitorControl(void *pHandle, int nMonFlag );
static	int ListSelectGetUTF8StringMonitorSize(void* pHandle, void* addrStart, int stringLength);
static	int	ListSelectCheckTagSize( void* pHandle, void* addrStart, int& lLen, int nullAddSizeByte, int lineMax, int nUnicode, WORD* pc );	// protectedなメンバ関数
static	int	ListSelectCheckAdditionalNullNecessity(int nUnicode, int stringSizeByte, int nullAddSizeByte, int lLen, int tagByteSize, int tagType, WORD* pTempWord);	// protectedなメンバ関数

#ifdef _LINUX
BOOL LST_IPPIOnEvent(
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
		case IPPI_EVENT_SENDCMD:
			bFlag = EventParts( pHandle, wParam, lParam, pResult );
			break;
		default:
			bFlag = 1;
			break;
	}

	return bFlag;
}

//////////////////////////////////////////////////////////////////////////////
/**
* リスト部品で必要なイベント処理実施\n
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
*								  0:正常終了\n
*								 -1:パスワードNG\n
*
* @return	BOOL : 常にTRUE
*
* @see	LST_IPPIOnEvent
* @note	2004-04-26 NSV6 BCD／BIN対応 \n
* @todo 1. 2006.02.24 [APT05-122] ﾌｧｲﾙ行指定ｱﾄﾞﾚｽのﾃﾞｰﾀ形式をBCDにしたときｽｸﾛｰﾙが正常に動作しない件対策
*/
static BOOL EventParts( 
	void* pHandle,	//(i)部品ハンドル
	int wParam,		//(i)メッセージ番号
	void* lParam,	//(i)メッセージのパラメータ格納エリア
	void* pResult)	//(o)結果格納エリア
{
	long *lRet;
	short nPassword;
	RECT rBounds,rectFrame;
	int iEvent;
	AGSWINDOW_SYS *agsGS = NULL;
	int iRet;
#ifdef _LINUX
	static void *pHandle1;		// 00.10.9 K.Konomi Password入力後に値がずれるので記憶しておく
	static int wParam1;			// 00.10.9 K.Konomi Password入力後に値がずれるので記憶しておく
#endif
	short sRet;
	PIPPI_SCROLL_INFO	pScrollInfo = NULL;
	BOOL				bFromParts = FALSE;

	PRUNPARTSSTRUCT pMem = (PRUNPARTSSTRUCT)IPSSGetMyData( pHandle );

	ASSERT(pResult != NULL);

	lRet = (long *)pResult;
	*lRet = 0;

	if ( IPSSIsNumrDisp(&pMem->numrCtrlParts) == 0)
		return TRUE;									//	無効時

	//  NSV5:制御フラグＢ接対応
	if ( IPSSIsCtrlFlag(&pMem->numrCtrlInput,pMem->nIndirectInput) == 0 ){
		return TRUE;									//	入力禁止中
	}

	if(wParam == IPPI_EVENT_PRECHECK){
		*lRet = 1;
		return TRUE;		// 入力は受け付ける時
	}

	//	パスワード確認
	if ( wParam == IPPI_EVENT_MOUSE_ON || wParam == IPPI_EVENT_HOT_KEY  || wParam == IPPI_EVENT_SENDCMD)
	{
		nPassword = pMem->nPassword;
		if( IPSSPasswordStringCheck( pHandle, nPassword ) == 1 ){
			//	パスワードも登録がある
			IPSSGetMyRect( pHandle, &rBounds );
			IPSSGetMyFrame( pHandle, &rectFrame );
#ifdef _LINUX		// 00.10.9 K.Konomi Password入力後に値がずれるので記憶しておく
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
#ifdef _LINUX		// 00.10.9 K.Konomi Password入力後に値がずれるのでset
			pHandle = pHandle1;
			wParam = wParam1;
#endif
		}
	}

	if(pMem->szLibName[0]){
		iRet = 1;
		IPSSSetMyExUsrData( pHandle, pMem->dwUserDataSize, pMem->pvUserData );
		switch(wParam){
		case IPPI_EVENT_MOUSE_ON:
			iRet = IPSSCallUserDllFunc(pHandle,IPPI_DLL_ON_EVENT,(LPTSTR)pMem->szLibName,0);// Y.Tsuji 95対応
			break;
		}
		if(iRet != 1){
			return TRUE;
		}
	}

	short sTemp;
	WORD wLine;

	//	書き込み実施
	switch(wParam)
	{
		case IPPI_EVENT_MOUSE_ON:
		case IPPI_EVENT_SENDCMD:
			if(wParam == IPPI_EVENT_SENDCMD){
				ASSERT(lParam != NULL);

				short nCmd = *(short*)lParam;
				switch(nCmd){
				case IPPI_EVENT_SENDCMD_PAGEUP:			// SENDCMDによる命令送信(PageUp)
					iEvent = 5;
					break;
				case IPPI_EVENT_SENDCMD_PAGEDN:			// SENDCMDによる命令送信(PageDown)
					iEvent = 6;
					break;
				case IPPI_EVENT_SENDCMD_LINEUP:			// SENDCMDによる命令送信(LineUp)
					iEvent = 1;
					break;
				case IPPI_EVENT_SENDCMD_LINEDN:			// SENDCMDによる命令送信(LineDown)
					iEvent = 2;
					break;
				// todo 2.
				// マルチファンクション部品からのスクロール操作に対応
				case IPPI_EVENT_SENDCMD_SCROLL_UP:
					iEvent = 5;
					bFromParts = TRUE;
					break;
				case IPPI_EVENT_SENDCMD_SCROLL_DOWN:
					iEvent = 6;
					bFromParts = TRUE;
					break;
				case IPPI_EVENT_SENDCMD_SCROLL_LEFT:
					*lRet = 1;
					return TRUE;
					break;
				case IPPI_EVENT_SENDCMD_SCROLL_RIGHT:
					*lRet = 1;
					return TRUE;
				default:
					return FALSE;		// not supported
					break;
				}
				PartsListEvent( pHandle, &wLine);	// wLineをｾｯﾄ
			} else {
				iEvent = PartsListEvent( pHandle, &wLine );
			}
			switch(iEvent){
				case 1:		// 1 line up
					IPSSIsNumrData(&pMem->numrTop, &sTemp);

// 2004-04-27	$SWのBCD／バイナリ対応
					sRet = IPSSCnvIndirectBcdBin(pHandle, TYPE_FILELINE, CNVTYPE_BCD2BIN, &sTemp);
					if(sRet == 0){
						break;
					}

					if ( 0 >= sTemp )
						break;					//	これ以上上へは表示できない
					sTemp--;
// todo 1. [APT05-122] 必ずBCD/BIN変換するように修正 
// 2004-05-12	NSV6 $SWのBCD／バイナリ対応
					IPSSCnvIndirectBcdBin(pHandle, TYPE_FILELINE, CNVTYPE_BIN2BCD, &sTemp);

					if( pMem->nListTop ){

						IPSSDeviceWriteAddress(pHandle, &pMem->addressTop, (ULONG)sTemp,
																		pMem->numrTop.wLocalNum);
						IPSSReadAndDraw(pHandle);
					}else{
						pMem->nChanged = 1;
						pMem->numrTop.data.sData = sTemp;
/* NS_V11-116 無駄な描画を削除（透明の時に裏DMAPが表示される）2001.06.13 T.Shimizu */
					}
					break;
				case 2:		// 1 line down
					IPSSIsNumrData(&pMem->numrTop, &sTemp);

// 2004-04-27	$SWのBCD／バイナリ対応
					sRet = IPSSCnvIndirectBcdBin(pHandle, TYPE_FILELINE, CNVTYPE_BCD2BIN, &sTemp);
					if(sRet == 0){
						break;
					}

					if ( (short)pMem->wMaxLines <= (sTemp + pMem->nListDispLines) )
						break;					//	これ以上下へは表示できない
					//	書き込み実施
					sTemp++;
// todo 1. [APT05-122] 必ずBCD/BIN変換するように修正 
// 2004-05-12	NSV6 $SWのBCD／バイナリ対応
					IPSSCnvIndirectBcdBin(pHandle, TYPE_FILELINE, CNVTYPE_BIN2BCD, &sTemp);
					if( pMem->nListTop ){

						IPSSDeviceWriteAddress(pHandle, &pMem->addressTop, (ULONG)sTemp,
																	pMem->numrTop.wLocalNum);
						//	書き込んだ結果を読みだす
						IPSSReadAndDraw(pHandle);
					}else{
						pMem->nChanged = 1;
						pMem->numrTop.data.sData = sTemp;
/* NS_V11-116 無駄な描画を削除（透明の時に裏DMAPが表示される）2001.06.13 T.Shimizu */
					}
					break;
				case 3:		// select
					short sOld;
					IPSSIsNumrData(&pMem->numrTop, &sTemp);

// 2004-04-27	$SWのBCD／バイナリ対応
					sRet = IPSSCnvIndirectBcdBin(pHandle, TYPE_FILELINE, CNVTYPE_BCD2BIN, &sTemp);
					if(sRet == 0){
						break;
					}

					IPSSIsNumrData(&pMem->numrSel, &sOld );

// 2004-04-27	$SWのBCD／バイナリ対応
					sRet = IPSSCnvIndirectBcdBin(pHandle, TYPE_FILELINE, CNVTYPE_BCD2BIN, &sOld);
					if(sRet == 0){
						break;
					}

					sTemp = wLine + sTemp;
					if ( (short)pMem->wMaxLines <= sTemp )
						break;					//	範囲外
					
					if(pMem->szLibName[0]){
						iRet = 1;
						IPSSSetBarPosition( pHandle, sOld, sTemp );
						IPSSSetMyExUsrData( pHandle, pMem->dwUserDataSize, pMem->pvUserData );
						iRet = IPSSCallUserDllFunc(pHandle,IPPI_DLL_LISTBAR,(LPTSTR)pMem->szLibName,0);// Y.Tsuji 95対応
						if(iRet != 1){
							return TRUE;
						}
					}
					if(pMem->nMacroSelect && pMem->dMacro[0][1].ulByteSize > 0){
						iRet = IPSSCallMacroProgram(pHandle,&pMem->dMacro[0][1],0,0,IPSS_MACRO_LIST_SELECT,NULL);
						if(iRet != 0)
							return TRUE;
					}

					//	書き込み実施
					if( pMem->nWriteString ){
#ifdef _LINUX	/* 00/11/17 mod by nakata */
						List_SetListSelString(pHandle, (ULONG)sTemp);
#else /* _OS9000 */
						SetListSelString(pHandle, (ULONG)sTemp);
#endif /* _OS9000 */
						//	書き込んだ結果を読みだす
					}
// todo 1. [APT05-122] 必ずBCD/BIN変換するように修正 
// 2004-05-12	NSV6 $SWのBCD／バイナリ対応
					IPSSCnvIndirectBcdBin(pHandle, TYPE_FILELINE, CNVTYPE_BIN2BCD, &sTemp);
					if( pMem->nWriteLine ){

						if ( IPSSDeviceWriteAddress(pHandle, &pMem->addressSel, 
											(ULONG)sTemp, pMem->numrSel.wLocalNum) == -1 )
							break;
					}else{
						pMem->nChanged = 1;
						pMem->numrSel.data.sData = sTemp;
						break;
					}
					if( pMem->nWriteString || pMem->nWriteLine )
						IPSSReadAndDraw(pHandle);
					break;
				case 4:
					break;
				case 5:		// multi line scroll up
					// todo 2.
					// マルチファンクション部品からのスクロール操作に対応
					if( bFromParts ){
						pScrollInfo = ( PIPPI_SCROLL_INFO )lParam;
						/* 1ページ */
						if( pScrollInfo->wType == 0 ){
							;
						/* 半ページ */
						}else if( pScrollInfo->wType == 1 ){
							wLine /= 2;
						/* 指定行 */
						}else{
							wLine = pScrollInfo->wValue;
						}						
					}else{
					if( pMem->nScrollType == 1 )
						wLine /= 2;
					else if( pMem->nScrollType == 2 )
						wLine = pMem->wScrollSize;
					}

					IPSSIsNumrData(&pMem->numrTop, &sTemp);

// 2004-04-27	$SWのBCD／バイナリ対応
					sRet = IPSSCnvIndirectBcdBin(pHandle, TYPE_FILELINE, CNVTYPE_BCD2BIN, &sTemp);
					if(sRet == 0){
						break;
					}

					if ( 0 > sTemp - wLine){
						if( sTemp == 0 ) break;
						sTemp = 0;
					}else
						sTemp -= wLine;
// todo 1. [APT05-122] 必ずBCD/BIN変換するように修正 
// 2004-05-12	NSV6 $SWのBCD／バイナリ対応
					IPSSCnvIndirectBcdBin(pHandle, TYPE_FILELINE, CNVTYPE_BIN2BCD, &sTemp);
					if( pMem->nListTop ){

						IPSSDeviceWriteAddress(pHandle, &pMem->addressTop, (ULONG)sTemp,
																	pMem->numrTop.wLocalNum);
						//	書き込んだ結果を読みだす
						IPSSReadAndDraw(pHandle);
					}else{
						pMem->nChanged = 1;
						pMem->numrTop.data.sData = sTemp;
/* NS_V11-116 無駄な描画を削除（透明の時に裏DMAPが表示される）2001.06.13 T.Shimizu */
					}
					break;
				case 6:				// multi line scroll down
					// todo 2.
					// マルチファンクション部品からのスクロール操作に対応
					if( bFromParts ){
						pScrollInfo = ( PIPPI_SCROLL_INFO )lParam;
						/* 1ページ */
						if( pScrollInfo->wType == 0 ){
							;
						/* 半ページ */
						}else if( pScrollInfo->wType == 1 ){
							wLine /= 2;
						/* 指定行 */
						}else{
							wLine = pScrollInfo->wValue;							
						}						
					}else{
					if( pMem->nScrollType == 1 )
						wLine /= 2;
					else if( pMem->nScrollType == 2 )
						wLine = pMem->wScrollSize;
					}
					IPSSIsNumrData(&pMem->numrTop, &sTemp);

// 2004-04-27	$SWのBCD／バイナリ対応
					sRet = IPSSCnvIndirectBcdBin(pHandle, TYPE_FILELINE, CNVTYPE_BCD2BIN, &sTemp);
					if(sRet == 0){
						break;
					}

					if ( (short)pMem->wMaxLines <= (sTemp + wLine + pMem->nListDispLines) ){
						sTemp = pMem->wMaxLines-pMem->nListDispLines;
						if(sTemp < 0) sTemp = 0;
					}else{
						//	書き込み実施
						sTemp += wLine;
					}
// todo 1. [APT05-122] 必ずBCD/BIN変換するように修正 
// 2004-05-12	NSV6 $SWのBCD／バイナリ対応
					IPSSCnvIndirectBcdBin(pHandle, TYPE_FILELINE, CNVTYPE_BIN2BCD, &sTemp);
					if( pMem->nListTop ){

						IPSSDeviceWriteAddress(pHandle, &pMem->addressTop, (ULONG)sTemp,
																	pMem->numrTop.wLocalNum);
						//	書き込んだ結果を読みだす
						IPSSReadAndDraw(pHandle);
					}else{
						pMem->nChanged = 1;
						pMem->numrTop.data.sData = sTemp;
/* NS_V11-116 無駄な描画を削除（透明の時に裏DMAPが表示される）2001.06.13 T.Shimizu */
					}
					break;
			}
			break;
		case IPPI_EVENT_MOUSE_OFF:					//	マウスOFF
			break;
		case IPPI_EVENT_HOT_KEY:
			break;
	}

	if( bFromParts && *lRet == 0 ){
		*lRet = 1;
	}

	return TRUE;	// CB/47/53 不具合修正　ビットセットが動作しない
}

static int PartsListEvent(
			void* pHandle,	//(i)部品ハンドル
			WORD *wLine)
{
	short nEdgeSize;
	rect rInside,rLine;
	WORD wX,wY;
	RECT rBounds,rectFrame;
	PRUNPARTSSTRUCT pMem = (PRUNPARTSSTRUCT)IPSSGetMyData( pHandle );
	point pt;
	short lang,nLines,i,nLineHeight;
	IPSS_CAPTION pCaption;

	ASSERT(wLine != NULL);

	IPSSGetMyRect( pHandle, &rBounds );
	IPSSGetMyFrame( pHandle, &rectFrame );
	IPSSGetMousePosition( pHandle,&wX,&wY);
	
	pt.X = wX;
	pt.Y = wY;

	nEdgeSize = (pMem->nFrameSize + pMem->nEdge) + pMem->nEdge;
	rInside.Xmin = (short)(rBounds.left + rectFrame.left + nEdgeSize);
	rInside.Ymin = (short)(rBounds.top + rectFrame.top + nEdgeSize);
	rInside.Xmax = (short)(rBounds.right + rectFrame.left - nEdgeSize);
	rInside.Ymax = (short)(rBounds.bottom + rectFrame.top - nEdgeSize);

	lang = IPSSGetCurrentLanguage( pHandle );
	memcpy( &pCaption.font, &pMem->pCaption[lang].font, sizeof(IPSS_FONT));
	// 2007.05.09 描画文字列を渡す
	TCHAR szString[10] = { 0x20 };
	nLineHeight = (short)(IPSSGetFontHeight( pHandle, &pCaption, szString )*1.2);
	nLines = (rInside.Ymax - rInside.Ymin)/nLineHeight;
	*wLine = max(nLines,pMem->nListDispLines);	// 00.12.5 K.Konomi 最下行が押せないときがある
	nLines = *wLine;

	if( pMem->nDispScroll ){
		rect rBar,rBox;
		rBar.Xmin = rInside.Xmax - pMem->nBarWidth;
		rBar.Xmax = rInside.Xmax;
		rBar.Ymin = rInside.Ymin;
		rBar.Ymax = rInside.Ymax;
		if( pMem->nOneLineScroll && pMem->nMultiLineScroll ){
			GetButtonRect( pHandle, rBox, rBar, UPARROW );
			if( point_in_rect(&pt, &rBox) )
				return 1;
			GetButtonRect( pHandle, rBox, rBar, DOWNARROW );
			if( point_in_rect(&pt, &rBox) )
				return 2;
			GetButtonRect( pHandle, rBox, rBar, DOUBLEUPARROW );
			if( point_in_rect(&pt, &rBox) ){
				*wLine = nLines;
				return 5;
			}
			GetButtonRect( pHandle, rBox, rBar, DOUBLEDOWNARROW );
			if( point_in_rect(&pt, &rBox) ){
				*wLine = nLines;
				return 6;
			}
		}else if( pMem->nOneLineScroll ){
			GetButtonRect( pHandle, rBox, rBar, UPARROW );
			if( point_in_rect(&pt, &rBox) )
				return 1;
			GetButtonRect( pHandle, rBox, rBar, DOWNARROW );
			if( point_in_rect(&pt, &rBox) )
				return 2;
		}else if( pMem->nMultiLineScroll ){ 
			GetButtonRect( pHandle, rBox, rBar, DOUBLEUPARROW );
			if( point_in_rect(&pt, &rBox) ){
				*wLine = nLines;
				return 5;
			}
			GetButtonRect( pHandle, rBox, rBar, DOUBLEDOWNARROW );
			if( point_in_rect(&pt, &rBox) ){
				*wLine = nLines;
				return 6;
			}
		}
	}

	if( point_in_rect(&pt, &rInside) ){
		for( i = 0; i < nLines; i++ ){
			rLine.Xmin = rInside.Xmin;
			rLine.Xmax = rInside.Xmax - pMem->nBarWidth*pMem->nDispScroll;
			rLine.Ymin = rInside.Ymin + i * nLineHeight;
			rLine.Ymax = rInside.Ymin + (i + 1) * nLineHeight - 1;
			if( point_in_rect(&pt, &rLine) ){
				*wLine = i;
				return 3;
			}
		}
	}
	return 4;
}

//////////////////////////////////////////////////////////////////////////////
/**
 * SetListSelStringの説明\n
 *   リストの選択行文字列書き込みを行う関数です。
 * @param	void* pHandle 		I : ハンドル \n
 * @param	ULONG ulSelNum 		I : 検査対象となるアドレス
 * @return	 int \n
 *				TRUE  : DF1且つｱﾄﾞﾚｽ種別がSTの場合
 *				FALSE : 上記以外
 * @see	EventParts
 * @note. 98-11-09    普家浩文
 * @todo 1. 2007.11.06 [NSV700E] DF1且つSTｱﾄﾞﾚｽの場合ﾓﾆﾀの先頭は文字列長が入るため考慮する
 */
#ifdef _LINUX		/* 00/11/17 mod by nakata */
int List_SetListSelString(void *pHandle, ULONG ulSelNum)
#else /* _OS9000 */
static int SetListSelString(void *pHandle, ULONG ulSelNum)
#endif /* _OS9000 */
{
	ULONG ulSize = 0;
	ULONG ulTop=0;
	WORD nType=0;
	int iRet = 0;
	BYTE *pb=NULL;
	_TCHAR szBuf[1024+10] = {0};
	BOOL bMultiFlg=0;					// NS_V11-087 2001.06.09
	BYTE cMultiWk=0;					// NS_V11-087 2001.06.09
	BYTE* pMultiWk = NULL;			// マルチバイトの場合に一時的にNULLをセットしておく位置のポインタ
	BYTE *pbWriteData=NULL;

// 2006.05.15	[NSV660]FX対応
	_TCHAR szBuf2[1024+10] = {0};
	char 	szStBuf[(STRING_MAX_CHAR+2)*UNIT_SIZE_OF_UTF8] = {0};	// todo 1. DF1対応(ﾕﾆｺｰﾄﾞ/ﾏﾙﾁﾊﾞｲﾄ共用)

	PRUNPARTSSTRUCT pMem = (PRUNPARTSSTRUCT)IPSSGetMyData( pHandle );

// 2006.05.15	[NSV660]FX対応
	PPANEL_CAPTION4 pCaption = NULL;
	short lang = IPSSGetCurrentLanguage( pHandle );
	if ( pMem->nLang <= lang ){
		return -1;									//	言語番号が範囲外 00.12.6 K.Konomi エラーリターンにする
	}
	pCaption = &pMem->pCaption[lang];

	//	リスト
	nType = pMem->addressSelString.nType;
	ulSize = pMem->wMaxLen;
	ulTop = pMem->wMaxLen * ulSelNum;
	if ( (short)pMem->wMaxLines <= (short)ulSelNum ||
				(short)ulSelNum < 0 )		//	範囲外か？
	{
		ulTop = 0;
		pb = (BYTE *)szBuf;
	}
	else
	{
		pb = pMem->pbListBuf;
	}

	int	sizeLenChannel=0;
	int	nullAddSizeByte=0;
	int	tempLen=0;
	int	nUnicode=PARTS_GET_CHARCODE_TYPE(pMem);
	// 文字数にあわせて書き込むデータサイズを計算します。
	//========================================================================================
	//  [NSV3 Porting] :List handling
	//========================================================================================
	// NSV3 Porting: list handling for entry selection
#ifdef _LINUX
	WORD *pbWriteData_temp = NULL;
#endif
	switch(nUnicode)
	{
		case PARTS_CHARCODE_MULTIBYTE:	// マルチバイト
//	Ver.1.00A	[マルチバイトで奇数文字数のとき最後がかけない。]
//				[ただし奇数のときは1byte余分に書く]
			//	マルチバイトで奇数のときは、1byets足してやる
			// NS_V11-085 1Byte足したデータを保持し、書き出す分はNULLにする 2001.06.09 T.Shimizu
			if ( ( ulSize & 1 ) != 0 ){
				// NULLをセットし文字列として認識させるために、情報をワークに保持
				cMultiWk = pb[ulTop+ulSize];		// 文字
				pMultiWk = &pb[ulTop+ulSize];		// 文字のポインタ位置
				bMultiFlg = 1;
				pb[ulTop+ulSize] = 0x00;
				ulSize++;
			}
	
	// 2006.05.15	[NSV660]FX対応
			// エンディアン変換
			memcpy(szBuf2, &pb[ulTop], pMem->wMaxLen);
			if(IPSSIsCpuLittleEnd(pHandle, (ADDRESS_NUM*)&pMem->addressSelString)){
				_TCHAR cWork;
				for(int i = 0; i < (ulSize+1)/2; i++){
					cWork = ((szBuf2[i] & 0xFF00) >> 8) | ((szBuf2[i] & 0xFF) << 8);
					szBuf2[i] = cWork;
				}
			}
			/// 書き込み用事前処理
			/// マルチバイト設定時のデータセット
			pbWriteData = (PBYTE)szBuf2;
//===================================================
// [NSV3 Porting] <SWAP required for list handling>
//===================================================
#ifdef _LINUX
			pbWriteData_temp = (WORD *)pbWriteData;
			for (int i = 0;pbWriteData_temp[i] != 0;i++)
				pbWriteData_temp[i] = SWAPWORD(pbWriteData_temp[i]);
#endif/*_LINUX*/
			nullAddSizeByte=ulSize-strlen((const char*)pbWriteData);
			break;
		default:
		case PARTS_CHARCODE_UTF16:		// UTF16
			ulSize = ulSize * sizeof(WCHAR);
			ulTop = ulTop * sizeof(WCHAR);
			/// 書き込み用事前処理
			/// UNICODE設定時のデータセット
			pbWriteData = (PBYTE)&pb[ulTop];
			nullAddSizeByte=ulSize-(wcslen((const WCHAR*)pbWriteData)*sizeof(WCHAR));
			break;
		case PARTS_CHARCODE_UTF8:		// UTF8
			ulSize = ListSelectGetUTF8StringMonitorSize(pHandle, (void*)&pMem->addressSelString, ulSize);
			/// 書き込み用事前処理
			ulTop = ulTop * UNIT_SIZE_OF_UTF8;
			/// UNICODE設定時のデータセット
			pbWriteData = (PBYTE)&pb[ulTop];
			// pbWriteDataに入っているデータはファイルや$Wから読み出したデータそのままです。
			// そのため、部品に指定されている文字数より長いデータが入っている場合があります。
			// 文字列を変換することで、指定文字数にまで、制限をかけます。
			memset(szBuf2,0,sizeof(szBuf2));
			MultiByteToWideChar( CP_UTF8, 0, (char*)pbWriteData,-1,(WCHAR*)szBuf2, (1024+10));
			// 文字数で制限をかけます。
			szBuf2[pMem->wMaxLen]=(WCHAR)NULL;
			// UTF8に書き戻します。
			memset((char*)szStBuf,0,sizeof(szStBuf));
			WideCharToMultiByte( CP_UTF8, 0, (WCHAR*)szBuf2, -1, szStBuf, sizeof(szStBuf), NULL, NULL);
			pbWriteData=(PBYTE)szStBuf;
//===================================================
// [NSV3 Porting] <SWAP required for list handling>
//===================================================
#ifdef _LINUX
			pbWriteData_temp = (WORD *)pbWriteData;
			for (int i = 0;pbWriteData_temp[i] != 0;i++)
				pbWriteData_temp[i] = SWAPWORD(pbWriteData_temp[i]);
#endif
			// 文字列が書き込み可能かをチェックします。
			tempLen=strlen((const char*)pbWriteData);
			if(tempLen<=ulSize)
			{	// 文字列長が書き込み先サイズより小さい場合（書き込み可能な場合）
				// ulSizeで書き込みに行きます。
				// ただし、ulSizeが奇数なら偶数チャンネルに丸めます。
				if(( ulSize & 1 ) != 0)
				{
					ulSize++;
				}
				//NULLを付加した個数を明確にしておきます。
				nullAddSizeByte=ulSize-tempLen;
			}
			else
			{	// 文字列長が書き込み先サイズより大きい場合（書き込み不可能な場合）
				// 文字列長を書き込みサイズとし、後のサイズチェックで引っかかるようにする。
				ulSize=tempLen;
			}
			break;
	}
	// 書き込みサイズを求める。(チャネル単位での書き込みにする)+1は切り上げを意味する。
	// ただし、これ以前に切り上げは実施されているはずなので、ここでの+1には意味はない。
	sizeLenChannel=(ulSize+1)/2;

	/// todo 1. DF1且つSTｱﾄﾞﾚｽかどうか判定
	if( IPSSCheckExistenceSTAdreess( pHandle, &pMem->addressSelString ) ) {
		/// SF1且つSTｱﾄﾞﾚｽの場合は、先頭にﾊﾞｲﾄ数を格納する
		WORD	nByte = 0;
		switch(nUnicode)
		{
			case PARTS_CHARCODE_MULTIBYTE:	// マルチバイト
			case PARTS_CHARCODE_UTF8:		// UTF8
				nByte = strlen((char*)pbWriteData);		// 文字列長さ算出
				break;
			default:
			case PARTS_CHARCODE_UTF16:		// UTF16
				nByte = (wcslen((WCHAR*)pbWriteData)*sizeof(WCHAR));// 文字列長さ算出
				break;
		}
		if( nByte > ( sizeLenChannel * 2 ) ) { nByte = ( WORD )( sizeLenChannel * 2 );}
		memcpy(szStBuf,&nByte,sizeof(WORD));		// ｻｲｽﾞ(ﾊﾞｲﾄ数格納)
		memcpy(&szStBuf[2],pbWriteData,nByte);		// 文字列格納
		pbWriteData = (PBYTE)szStBuf;
		sizeLenChannel += 1;								// ｻｲｽﾞ保存分加算
	}
	else
	{	//DF1で無い場合
		int	tagByteSize=0;
		// タグを使用している場合、lLen分、データを書き込むことが出来るかどうか確認する。
		int	result = ListSelectCheckTagSize(pHandle,&pMem->addressSelString,sizeLenChannel,nullAddSizeByte, pMem->wMaxLen, nUnicode, (WORD*)pbWriteData);
		if(FALSE != result)
		{	// タグで、かつ、タグサイズが書き込むデータより小さい場合
			// 書き込みを行わずに返ります。
			return FALSE;
		}
		else
		{	// タグでない、もしくはタグであっても、タグサイズが書き込むデータより大きい場合
			// ここでは何もせず、必要なデータのみを書き込む。
			// ホスト上に、ごみデータが残る場合があるが、モニタ後、文字コード変換時に捨てられるため、表示はされない。（データとして読み出しは行う。）
		}
	}
	/* [NSV6606] リトライ中に同期読み書きを行うと、ロック状態になる件対策 2006.11.25  */
	PNLStopMonitorControl( pHandle, ( MONITOR_MASK | SBSW_MASK ) );

	/// todo 1. DF1且つSTｱﾄﾞﾚｽの考慮
	// 2006.05.15	[NSV660]FX対応
	//	指定アドレスに書き込む
	iRet = IPSSSetMemData(pHandle,&pMem->addressSelString, pbWriteData, sizeLenChannel, 0, CHECK_BYTE_CHANNEL, false );

	/* [NSV6606] リトライ中に同期読み書きを行うと、ロック状態になる件対策 2006.11.25  */
	PNLStartMonitorControl( pHandle, ( MONITOR_MASK | SBSW_MASK ) );
	
	// NS_V11-085 保持していたデータを戻す 2001.06.09 T.Shimizu
	if ( bMultiFlg ){
		*pMultiWk = cMultiWk;
	}

	return iRet;
}


/////////////////////////////////////////////////////////////////////////////
/**
* ListSelectGetUTF8StringMonitorSizeの説明。\n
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
*
*/
static	int ListSelectGetUTF8StringMonitorSize(void* pHandle, void* addrStart, int stringLength)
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
	}
	return stringMaxByteSize;
}


/**
 * ListSelectCheckTagSizeの説明 \n
 * 書き込み先がタグかどうかを確認し、タグならばサイズをチェックする。\n
 * また、Stringタグだった場合はNULLを付加できるか確認し、付加できる余裕があるなら付加します。\n
 * MB、UTF16の場合、行の最大文字数分を必ず書き込むが、UTF8の場合のみ、文字数分だけを書き込む。\n
 * これはUTF8が可変長の文字列のためである。例えば、ASCII文字で8文字だったら8byteでいいところ、日本語も考慮すると8*3=24byteもメモリを確保しなければならない。\n
 * このような仕様は、欧米圏の人からしたら、無駄以外の何者でもないため。\n
 * ただし、タグへの書き込みではなく、アドレスへの書き込みの場合は、文字数*3byteのメモリを書き込むこととする。\n
 * @param	void*	pHandle	\n
 *				I : 部品ハンドル \n
 * 			void*	addrStart \n
 *				I : ADDRESS_NUM情報へのポインタ \n
 * 			long&	lLen \n
 *				IO : 書き込むデータのサイズ（チャネル） \n
 *					NULLを外せば書き込みできる場合、NULLを外したチャネルサイズを返す。\n
 * 			int		nullAddSizeByte \n
 *				I : 追加されたNULLのバイト数 \n
 * 			int		lineMax \n
 *				I : 1行あたり書込み可能な文字数（タグでない場合でUTF8の場合はこの文字数×3byteを書き込む必要がある） \n
 * 			int		nUnicode \n
 *				I : 文字コードID（MB, UTF16, UTF8） \n
 * 			WORD*	pTempWord \n
 *				IO : 書込みデータの先頭アドレス \n
 *					バッファサイズのチェックは行っていないため、要注意。\n
 * @return	int	タグでない場合、もしくはタグでも問題なく書き込める場合、0を返す。 \n
 *						タグの場合で、かつ、タグサイズが書き込むデータのサイズより小さい場合、\n
 *						TRUEを返す。\n
 */
static	int	ListSelectCheckTagSize( void* pHandle, void* addrStart, int& lLen, int nullAddSizeByte, int lineMax, int nUnicode, WORD* pTempWord )
{
	// タグを使用している場合、lLen分、データを書き込むことが出来るかどうか確認する。
	char	tagName[MAX_CONTENTS_BYTE_SIZE]={0};		// タグ名用テンポラリバッファ
	int		tagUnitSize=0;								// タグのデータサイズ
	int		tagType=0;									// タグのデータ型
	DWORD	dwArrayElementNum=0;						// タグが配列の場合の要素数
	int		tagByteSize=0;								// タグのサイズ（byte）
	int		lLenByte=lLen*sizeof(WORD);					// 文字列（NULL含む）のサイズ（byte）
	int		stringSizeByte=lLenByte-nullAddSizeByte;	// 文字列（NULL含まない）のサイズ（byte）

	// まず、タグの情報を取得します。
	if(FALSE == IPSSGetTagType(pHandle, (ADDRESS_NUM*)addrStart,tagType,dwArrayElementNum))
	{	// タグ情報が取得できなかったとき
		// タグではないので、そのまま次の処理に行きます。
	}
	else
	{	// タグ情報が取得できたとき
		// 要素数を確認します。STRINGでない場合でも、その型のサイズのバッファとして扱います。
		tagUnitSize=IPSSChangeDataTypeToDataSize( pHandle, tagType );
		// データを書き込むことが可能かどうか、確認します。
		tagByteSize=tagUnitSize*dwArrayElementNum;
		if(lLenByte>tagByteSize)
		{	// 書き込み先のサイズより、書き込むデータが大きい場合
			// 付加したNULLを抜いたら書き込みできるかどうかを確認します。
			lLenByte-=nullAddSizeByte;
			// 引いた結果が奇数バイトなら、結局、丸められるので、丸めたサイズで確認を行う。
			if(lLenByte&1)
			{	// 書き込みバイト数が奇数の場合
				// +1して偶数バイトに丸める。
				lLenByte++;
			}
			else if(lLenByte==0)
			{	// 書き込み文字列がない場合（全てNULLの場合）
				// そのままのサイズで書き込みに行き、エラーになるようにする。
				lLenByte=lLen*sizeof(WORD);
			}
			if(lLenByte>tagByteSize)
			{	// 付加したNULLを引いても書き込みできない場合は、そのままエラーを表示します。
				// 変換用バッファをクリアします。
				WCHAR	numBuff=0;
				WCHAR	tagNameWide[TGCHK_TAGNAMESIZE+1]={0};	// +1はNULL分
				
				IPSSGetTagName(pHandle, (ADDRESS_NUM*)addrStart,tagName,MAX_CONTENTS_BYTE_SIZE);
				// ここに来たときはタグ確定なので、返り値は見ません。
				// エラーメッセージ用にタグ名を変換します。タグ名は他のタグエラーにあわせて20文字に制限します。
				MultiByteToWideChar( CP_UTF8, 0, (char*)tagName,-1,(WCHAR*)tagNameWide, (TGCHK_TAGNAMESIZE+1));
				// タグ名は他のタグエラーにあわせて20文字に制限します。
				tagNameWide[TGCHK_TAGNAMESIZE]=0;

				// エラーメッセージを表示し、戻ります。
				IPSSMsbContinueID2String(pHandle, IDS_STRING_TAG_IS_SMALL,(_TCHAR*)tagNameWide, (_TCHAR*)&numBuff);
				return TRUE;
			}
			else
			{	// 付加したNULLを引いたら書き込める場合は、タグのサイズ（チャネル）を上に返します。
				// 奇数byteの場合は切り捨てます。
				// リスト部品はリスト部品に指定された文字数分、必ず書き込む仕様なので、文字列のみを書き込むのではなく、タグのサイズ分、最大限に書き込みます。
				lLen=tagByteSize/2;
			}
		}
		else
		{	// 書き込み先のサイズより、書き込むデータが同じか小さい場合。（書き込み可能な場合）
			// StringタグでNULLを付加できるなら付加します。
			lLen=ListSelectCheckAdditionalNullNecessity(nUnicode,stringSizeByte,nullAddSizeByte,lLen,tagByteSize,tagType,pTempWord);
		}
	}
	return 0;
}


/**
 * ListSelectCheckAdditionalNullNecessityの説明 \n
 * 書き込み先がStringタグかどうかを確認し、StringタグならばNULLを付加します。\n
 * ただし、まだNULLがついていない場合で、かつ、バッファにNULLを書き込む余裕がある場合に限ります。\n
 * @param	int		nUnicode	\n
 *				I : 文字コード \n
 * 			int		stringSizeByte \n
 *				I : 書き込むデータサイズ（NULL含まず）（byte） \n
 * 			int		nullAddSizeByte \n
 *				I : 書き込むデータのうちNULLサイズ（byte） \n
 * 			int		lLen \n
 *				I : 書き込むデータサイズ（NULL含む）（チャネル） \n
 * 			int		tagByteSize \n
 *				I : 書き込み先エリアのサイズ（byte） \n
 * 			int		tagType \n
 *				I : 書き込み先エリアのタグ型 \n
 * 			WORD*	pTempWord \n
 *				I : 書込みデータのバッファアドレス \n
 * @return	int		書き込みデータのサイズ（チャネル） \n
 */
static	int	ListSelectCheckAdditionalNullNecessity(int nUnicode, int stringSizeByte, int nullAddSizeByte, int lLen, int tagByteSize, int tagType, WORD* pTempWord)
{
	// Stringタグかどうかを確認します。
	if(IsStringType(tagType))
	{	// Stringタグだった場合
		// NULLが既に付加されていないか確認します。
		if(0 == nullAddSizeByte)
		{	// NULLが付加されていない場合
			switch(nUnicode)
			{
				default:
				case PARTS_CHARCODE_UTF16:
					// NULLを付加してもバッファオーバーしないか確認。
					if((stringSizeByte+sizeof(WCHAR)) <= tagByteSize)
					{	// 2byte以上余裕がある場合
						// NULLを付加してデータを書き込みます。書き込みはチャネル単位で行います。
						lLen=stringSizeByte/2;
						pTempWord[lLen]=(WORD)0;
						lLen++;
						// 部品の文字制限より長いデータを書き込むこともありえますが、そういう仕様とします。
					}
					break;
				case PARTS_CHARCODE_MULTIBYTE:	// マルチバイト
				case PARTS_CHARCODE_UTF8:		// UTF8
					// NULLを付加してもバッファオーバーしないか確認します。
					if((stringSizeByte+1) <= tagByteSize)
					{	// オーバーしない場合
						// NULLを付加して奇数バイトになったか確認します。
						if(0 != ((stringSizeByte+1)&1))
						{	// 奇数バイトの場合
							// チャネルに丸めてもオーバーしないか確認します。
							if((stringSizeByte+2) <= tagByteSize)
							{	// オーバーしない場合
								lLen=stringSizeByte/2;
								pTempWord[lLen]=(WORD)0;
								lLen++;
								// 部品の文字制限より長いデータを書き込むこともありえますが、そういう仕様とします。
							}
							else
							{	// オーバーする場合
								// NULLは付加できないということなので、なにもしません。
							}
						}
						else
						{	// 偶数バイトの場合
							// NULLを付加します。
							stringSizeByte++;
							// 上位に返すためにチャネルサイズに丸めてセットします。
							lLen=stringSizeByte/2;
							// 部品の文字制限より長いデータを書き込むこともありえますが、そういう仕様とします。
						}
					}
					else
					{	// オーバーする場合
						// NULLは付加しません。
					}
					break;
			}
		}
		else
		{	// NULLが付加されている場合
			// 何もしません。
		}
	}
	else
	{	// Stringタグでない場合
		// 何もせず、必要なデータのみ書き込む。
		// ホスト上に、ごみデータが残る場合があるが、モニタ後、文字コード変換時に捨てられるため、表示はされない。（データとして読み出しは行う。）
	}
	return lLen;
}
