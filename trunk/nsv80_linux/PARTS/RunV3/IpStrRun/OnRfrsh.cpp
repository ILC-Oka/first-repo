/*KIMURA 2000/10/17 入力時に最前面に表示するよう修正*/

#include "partscommoninclude.h"
#include "StrStruct.h"
#include "COLOR.h"
#include "ProtUserFuncRun.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

#ifdef _LINUX
//====================================================
// [NSV3 Porting] <to swap WORD>
//====================================================
#define SWAPWORD(a) ((a>>8)&0xff)|((a<<8)&0xff00)			//[NSV3 Porting]: swap macro

//====================================================
// [NSV3 Porting] <to get current page information>
//====================================================
extern PPANEL_RUN_GLOBAL    pprgGlobal;
#endif

static BOOL DrawParts(void*,int,void*,void*);
static BOOL FlickerParts(void*,int,void*,void*);
static BOOL DispParts( void*,int,void*,void* );

//Added by langxj 2006.12.31 --->
static void FlickerReverseColor(void* pHandle,AGSWINDOW_SYS *agsGS,RECT* rBounds,RECT* rIn,RECT* rectFrame,int nType);
static void FlickerSpecifyColor(void* pHandle,void* lParam,void* pResult,AGSWINDOW_SYS *agsGS,RECT* rectFrame);
static void FlickerDisplayParts(void* pHandle,void* lParam,void* pResult,AGSWINDOW_SYS *agsGS,RECT* rBounds,RECT* rIn,RECT* rectFrame,int nType);
//Added by langxj 2006.12.31 <---


#ifdef _LINUX
BOOL STR_IPPIOnRefresh(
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

	return bFlag;
}

/* STR__IsSecondRefreshの説明\n
*   文字列部品の枠優先描画の2回目に更新描画を行うかを判定\n
*   本来は、必要ないが、本来は下記アドレスが割り付けられている場合で枠優先描画の対象となるが、
*   NSV8.1の仕様により枠優先描画の対象とならない。
*   そのため、2回目の更新では変化フラグが立たないため、
*   この関数内で対象となるアドレスが存在するかを確認して変化フラグをONにする。
*
* @param PRUNPARTSSTRUCT		partsData	部品ハンドル(文字列表示部品)
* @param int				nChanged	描画更新フラグ
* @return	void
*
* @note 2009.11.6 [APT09-032]不具合対応
*/
void STR_IsSecondRefresh( void* pHandle, PRUNPARTSSTRUCT pMem, short &nChanged )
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
* STR_CanDispの説明\n
*  文字列部品の表示が可能/不可能の判定\n
*
* @param void				*pHandle	I:部品ハンドル
* @param PRUNPARTSSTRUCT		partsData	部品ハンドル(文字列表示部品)
* @param int				nChanged	描画更新フラグ
*
* @return	BOOL	TRUE:可能/FALSE:不可能
*
* @note 2009.11.6 [APT09-032]不具合対応
*/
BOOL STR_CanDisp( void* pHandle, PRUNPARTSSTRUCT pMem, short &nChanged )
{
	switch( IPSSGetDrawStatus(pHandle) ){
	case DRAWSTATUS_PREFERENCEDRAW_1ST:
		//先描き処理は描画対象にする。
		return TRUE;//描画する。
	case DRAWSTATUS_PREFERENCEDRAW_2ND:
		//枠優先描画2回目のときのみ再描画を行うか確認を行う
		STR_IsSecondRefresh( pHandle, pMem, nChanged );
		break;
	}
	
	return TRUE;//描画する
}

//////////////////////////////////////////////////////////////////////////////
/**
* DrawPartsの説明\n
*   文字列部品の描画を行なう\n
*   NSV5:入力時にカーソルを"_"では無く直線描画するように変更\n
*        制御フラグのA/B接点対応\n
*
* @param void			*pHandle	I:部品ハンドル
* @param int			wParam		I:メッセージ番号(0:変化, 1:全体, 2:重なり)
* @param void			*lParam		I:メッセージのパラメータ((IPPI_DRAW_PARTS*))
* @param void			*pResult	O:処理結果･･･変更しない
*
* @return	BOOL	TRUEのみ
*
* @see STR_IPPIOnRefresh()
*
*/
static BOOL DrawParts(
			void*	pHandle,	//(i)部品ハンドル
			int		wParam,		//(i)メッセージ番号
			void*	lParam,		//(i)メッセージのパラメータ格納エリア
			void*	pResult)	//(o)結果格納エリア
{
	int iRet = 1;
	BOOL bFlag = 0;
	short nChanged;
	RECT rBounds,rectFrame;
	AGSWINDOW_SYS *agsGS = NULL;
	BOOL bLocked = FALSE;				// NSV51:描画Lock/Unlock状態取得用
	long *plRet = (long *)pResult;		/* NSV51:重なり描画改善 */

	PRUNPARTSSTRUCT pMem = (PRUNPARTSSTRUCT)IPSSGetMyData(pHandle);
	nChanged = pMem->nChanged;			//	変化フラグ

	//	重なり時の再描画のときは変化フラグはそのまま 
	// 00.12.6 K.Konomi 全表示のとき自分の矩形がクリップと交差しているときは変化フラグは落とさない
	if ( wParam == IPPI_REFRESH_CHANGED || 
		(wParam == IPPI_REFRESH_DRAW && IPSSCheckMyRectClipped(pHandle,&((IPPI_DRAW_PARTS*)lParam)->r) < 1)){
		pMem->nChanged = 0;				//	変化フラグOFF
	}	
	//	NSV51:下側部品の重なり再描画が終了した
	if ( wParam == IPPI_REFRESH_OVERLAP && pMem->nOverlap == 2 ){
		if(plRet){ *plRet=RET_UNDER_DISP; }
		return TRUE;
	}
	//	重なり時の再描画のときは自分自身は表示しない
	if ( wParam == IPPI_REFRESH_OVERLAP && pMem->nOverlap == 1 )
		return 0;

	if( !STR_CanDisp( pHandle, pMem, nChanged ) ){
		return TRUE;
	}
	
	//  NSV5:制御フラグＢ接対応
	if ( IPSSIsNumrDisp(&pMem->numrCtrlParts) == 0 ||
		 IPSSIsCtrlFlag(&pMem->numrCtrlDisp,pMem->nIndirectDisp) == 0 ){
		// 無効 もしくは 非表示の時
		if ( wParam == IPPI_REFRESH_CHANGED && nChanged != 0 )	//	変更箇所描画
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
//			rBounds.left--;
//			rBounds.top--;
//			rBounds.right++;
//			rBounds.bottom++;
			//	重なっている部分を再描画
			pMem->nOverlap = 1;
			IPSSDispAllPageRect(pHandle,  &rBounds, &rectFrame,0);
			pMem->nOverlap = 0;

			/// todo . 2009/11/06 Lock/Unlock追加
			GsUnlockDctx( agsGS );
		}
		pMem->nNotDisped=1;						//  表示されていない 2000.12.01
		return TRUE;							//	非表示
	}

	if ( wParam == IPPI_REFRESH_CHANGED && nChanged == 0 ){	//	変更箇所描画
		return TRUE;							//	変更なし
	}
	IPSSGenifaGetAgs( pHandle, &agsGS );

	pMem->nDisp = 1;				//	表示中

	if ( wParam ==IPPI_REFRESH_CHANGED ){	//	変更箇所描画
	//	描画領域をクリップ
		// 2000.2.12
		IPSSGetMyFrame( pHandle, &rectFrame );
		IPSSDispClip(pHandle,agsGS,&rectFrame);
	}

	int iRet1 = 1;
	if(pMem->szLibName[0]){
		IPSSSetMyExUsrData( pHandle, pMem->dwUserDataSize, pMem->pvUserData );
		iRet1 = IPSSCallUserDllFunc(pHandle,IPPI_DLL_REFRESH,(LPTSTR)pMem->szLibName,wParam);
	}
	if( iRet == 1 ){
		/* NSV51:画面Lock/Unlock(OFFｽｸﾘｰﾝ使用)状態を戻り値で取得する */
		bLocked = DispParts( pHandle, wParam, lParam, pResult );
	}

	//2001/07/27 t.baba 追加  start	アドレス表示機能改善

	if(IPSSGetCaptionMode(pHandle)){			//アドレス表示モードの判定

		_TCHAR	szText[258*2]={0x00};			//アドレス表示用
		TCHAR	szWork[SZ_ADD_STRING];			//文字列格納用
		WCHAR	szWide[6];						//文字列格納用
		WORD lang = IPSSGetCurrentLanguage( pHandle );		//現在の銘板番号の取得

		szWide[wcslen(szWide) - 1] = L'\0';					//szWideを初期化
		_stprintf(szText,_T(""));							//szTextを初期化
		IPSSChangeDeviceString(pHandle,&pMem->pCaption[lang].addressData,szWork,sizeof(szWork));	//szWorkにアドレスを格納
																						//アドレス文字列のサイズ情報引数を追加 2008.01.28
		_tcscat(szText,szWork);		//szTextとszWorkを連結
		MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, (LPSTR)"(A)", 3, szWide, sizeof(szWide) );		//ユニコード文字列"(A)"をszWideに格納
		_tcscat(szText,szWide);			//szTextとszWideを連結
		IPSSGetMyRect( pHandle, &rBounds );

		IPSSDrawAddress( ((IPPI_DRAW_PARTS*)lParam)->hWnd,	//	ウィンドウハンドル
						 agsGS,								//	GENIFA描画ハンドル
						 &rBounds,						//	描画矩形
						 szText);							//	アドレス文字列

	}	//2001/07/27 t.baba 追加 end

	//Added by langxj 2006.12.31 --->
	if( iRet == 1 && pMem->nBlink && pMem->bFlickerIn == FLICKER_NORMAL ){
	//Added by langxj 2006.12.31 <---
		FlickerParts(pHandle, IPPI_REFRESH_FLICKER_ON, lParam, pResult );
	}

	/*KIMURA 2000/10/17 入力時に最前面に表示するよう修正 start*/
	if( ( !IPSSIsInputMode(pHandle) ) &&
		( wParam == IPPI_REFRESH_CHANGED ) ){
		/*KIMURA 2000/10/17 入力時に最前面に表示するよう修正 end*/
		IPSSGetMyRect( pHandle, &rBounds );
		IPSSGetMyFrame( pHandle, &rectFrame );
		pMem->nOverlap = 1;
		IPSSDispAllPageRect(pHandle,  &rBounds, &rectFrame,((IPPI_DRAW_PARTS*)lParam)->lDispIndex);
		pMem->nOverlap = 0;
	}
#ifdef _LINUX
	/* NSV51:DispPartsでOFFｽｸﾘｰﾝを使用していたら解除する */
	if(bLocked){
		GsUnlockDctx( agsGS );
	}
#endif
	// 00.12.2 K.Konomi フリッカ部品で全体を描かないときはもう一度描きなおすようにする
	if(pMem->wFlickerIndex > 0 && wParam == IPPI_REFRESH_DRAW && IPSSCheckMyRectClipped(pHandle,&((IPPI_DRAW_PARTS*)lParam)->r) == 1){
		pMem->nChanged = 1;
	}

	pMem->nDisp = 0;				//	表示中

	return bFlag;
}

//////////////////////////////////////////////////////////////////////////////
/**
* FlickerPartsの説明\n
*   文字列部品のフリッカ表示を行なう\n
*   NSV5:制御フラグのA/B接点対応
*
* @param void			*pHandle	I:部品ハンドル
* @param int			wParam		I:メッセージ番号(3:ﾌﾘｯｶON, 4:ﾌﾘｯｶOFF)
* @param void			*lParam		I:メッセージのパラメータ((IPPI_DRAW_PARTS*))
* @param void			*pResult	O:処理結果･･･変更しない
*
* @return	BOOL	TRUEのみ
*
* @see	STR_IPPIOnRefresh
* @todo 1. 2007.09.07 反転フリッカ以外は重なり描画を有効にする。 \n 
*/
static BOOL FlickerParts(
			void*	pHandle,	//(i)部品ハンドル
			int		wParam,		//(i)メッセージ番号
			void*	lParam,		//(i)メッセージのパラメータ格納エリア
			void*	pResult)	//(o)結果格納エリア
{
	BOOL bFlag = 0;
	PRUNPARTSSTRUCT pMem;
	RECT rBounds, rectFrame,rInside;
	AGSWINDOW_SYS *agsGS = NULL;
	int nType = 0;
	int nFlickerType = 0;

	pMem = (PRUNPARTSSTRUCT)IPSSGetMyData(pHandle);

	//  NSV5:制御フラグＢ接対応
	if ( IPSSIsNumrDisp(&pMem->numrCtrlParts) == 0 ||
		 IPSSIsCtrlFlag(&pMem->numrCtrlDisp,pMem->nIndirectDisp) == 0 ){
		return TRUE;
	}

	int iRet = 1;
	if(pMem->szLibName[0]){
		IPSSSetMyExUsrData( pHandle, pMem->dwUserDataSize, pMem->pvUserData );
		iRet = IPSSCallUserDllFunc(pHandle,
			(wParam==IPPI_REFRESH_FLICKER_ON)? IPPI_DLL_FLICKER_ON:IPPI_DLL_FLICKER_OFF,
			(LPTSTR)pMem->szLibName,0);
	}
	if( iRet != 1 )
		return TRUE;

	IPSSGenifaGetAgs( pHandle, &agsGS );
	IPSSGetMyRect( pHandle, &rBounds );
	IPSSGetMyFrame( pHandle, &rectFrame );
	IPSSDrawBox( pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd,
							NULL, &rBounds,
							&rInside, IPSS_RECT1, -1,	-1,
							pMem->nFrameSize, -1, -1, -pMem->nNoEdge);

	nFlickerType = IPSSGetFlickerType( pHandle, pMem->wFlickerIndex );
	pMem->nBlink = ( wParam == IPPI_REFRESH_FLICKER_ON ) ? 1 : 0;
	
	switch( nFlickerType ) {
	case FLICKER_REVERSECOLOR:    //色を反転して表示
		FlickerReverseColor(pHandle,agsGS,&rBounds, &rInside, &rectFrame, nType);
		break;
	case FLICKER_DISPLAYPARTS:		//表示/非表示でフリッカ
		FlickerDisplayParts(pHandle, lParam, pResult, agsGS, &rBounds, &rInside, &rectFrame, nType);
		break;
	case FLICKER_SPECIFYCOLOR:    // 指定色でフリッカ
		FlickerSpecifyColor(pHandle, lParam, pResult,agsGS,&rectFrame );
		break;
	default:
		break;
	}
	
		// todo 1 
	if( ( nFlickerType != FLICKER_REVERSECOLOR &&
	( IPSSGetFlickerMessageType( pHandle ) & 0x7FFFFFFF ) != IPPI_REFRESH_CHANGED ) ){
			pMem->nOverlap = 1;
			PIPPI_DRAW_PARTS pidpDraw = ( IPPI_DRAW_PARTS* )lParam;
			IPSSDispAllPageRect( pHandle,  &rBounds, &rectFrame, pidpDraw->lDispIndex );
			pMem->nOverlap = 0;
	}
	return TRUE;
}

//////////////////////////////////////////////////////////////////////////////
/**
* DrawPartsの説明\n
*   文字列部品の描画を行なう\n
*   NSV5:表示更新時のちらつきを改善するためOFFｽｸﾘｰﾝ処理を行うように変更\n
*   NSV6:テンポラリ入力設定時はモニタ値を表示するように変更\n
*
* @param void			*pHandle	I:部品ハンドル
* @param int			wParam		I:メッセージ番号(0:変化, 1:全体, 2:重なり)
* @param void			*lParam		I:メッセージのパラメータ((IPPI_DRAW_PARTS*))
* @param void			*pResult	O:処理結果･･･変更しない
*
* @return	BOOL	TRUE :OFFｽｸﾘｰﾝ中
*					FALSE:OFFｽｸﾘｰﾝ未使用
*
* @see DrawParts()
* @todo 1.	2007.05.08 [NSV700] きれいなフォント対応 フォント描画時に背景色を渡す \n
* @note .	2006.12.31 [NSV700] 新フリッカ設定対応
*/
#define ARROW_COLOR 0
#define FILL_PATTERN 1
static BOOL DispParts( 
			void*	pHandle,	//(i)部品ハンドル
			int		wParam,		//(i)メッセージ番号
			void*	lParam,		//(i)メッセージのパラメータ格納エリア
			void*	pResult)	//(o)結果格納エリア
{
	PRUNPARTSSTRUCT pMem = (PRUNPARTSSTRUCT)IPSSGetMyData(pHandle);
	AGSWINDOW_SYS *agsGS = NULL;
	IPSS_CAPTION pCaption;
	RECT rInside,rPopup,rDummy;
	RECT rInput,rDummy2;
	RECT *r;
	RECT rectFrame;
	short nMainColor, nULColor, nLRColor,nEdgeColor;
	short sInputBackColor;				/* NSV6:入力中背景色 */
	WORD wCursorPos;
	WORD lang = IPSSGetCurrentLanguage( pHandle );
	int isInputing = IPSSIsInputMode(pHandle);
	int isCaptMode = IPSSGetCaptionMode(pHandle);
	BOOL bLocked = FALSE;				// 00.10.30 K.Konomi Lock/unlock用
	int	nUnicode = PARTS_GET_CHARCODE_TYPE(pMem);

	_TCHAR szText[258*UNIT_SIZE_OF_UTF8]={0x00};	//UTF8の文字の場合、1文字が3byteの場合があるので、単位を3とする。
	_TCHAR szInput[258*UNIT_SIZE_OF_UTF8];	//UTF8の文字の場合、1文字が3byteの場合があるので、単位を3とする。

	IPSSGenifaGetAgs( pHandle, &agsGS ); 
	r = &((PIPPI_DRAW_PARTS)lParam)->r;

	if( pMem->nDraw == 0 ){			// 背景塗りつぶし無しの時
		nMainColor = -1;
		if ( wParam ==IPPI_REFRESH_CHANGED ){	//	変更箇所描画
			RECT rBounds, rectFrame;
			IPSSGetMyRect( pHandle, &rBounds );
			IPSSGetMyFrame( pHandle, &rectFrame );
			IPSSDispClip(pHandle,agsGS,&rectFrame);
#ifdef _LINUX		// 00.10.13 K.Konomi 背景無しの時はここでロックする
			GsLockDctx( agsGS, 1, ((IPPI_DRAW_PARTS*)lParam)->r.left, ((IPPI_DRAW_PARTS*)lParam)->r.top,
					((IPPI_DRAW_PARTS*)lParam)->r.right-((IPPI_DRAW_PARTS*)lParam)->r.left,
					((IPPI_DRAW_PARTS*)lParam)->r.bottom-((IPPI_DRAW_PARTS*)lParam)->r.top );
			bLocked = TRUE;
#endif
			IPSSDispBack( pHandle, &rBounds, &rectFrame);	// 背景を描く
			//	重なっている部分を再描画
			/// todo . 2009/11/06 補正はしない！！！
//			rBounds.left--;
//			rBounds.top--;
//			rBounds.right++;
//			rBounds.bottom++;
			pMem->nOverlap = 2;
			IPSSDispAllPageRect(pHandle,  &rBounds, &rectFrame,0);
			pMem->nOverlap = 0;
		}
	} else {
		/// 背景間接指定かどうか判断し、背景色をセット
		if( pMem->nIndirectColor ){
			nMainColor = (WORD)(IPSSIsNumrDouble( &pMem->numrBkColor));
		}else{
			nMainColor = pMem->nBkColor;
		}
	}

	if( pMem->nState == 1 ){
		nULColor = pMem->bLowerRightColor;
		nLRColor = pMem->bUpperLeftColor;
	}else if( pMem->nState == 0 ){
		nULColor = pMem->bUpperLeftColor;
		nLRColor = pMem->bLowerRightColor;
	}

	if( pMem->nNoEdge )
		nEdgeColor = -1;
	else
		nEdgeColor = pMem->bEdgeColor;

	/// 2006.12.31　フリッカ処理追加
	// フリッカの場合のみ
	if( pMem->wFlickerIndex > 0 ){
		if (pMem->bFlickerIn != FLICKER_PARTSCOLOR_SPECIFICATION && 
			pMem->bFlickerIn != FLICKER_BOTHCOLOR_SPECIFICATION) {
			// 2007.2.16 背景色を部品の色に戻す
			if (pMem->bFlickerIn == FLICKER_PARTS_HIDE) {
				return bLocked;
			} else {
				// フリッカ時指定色から戻すため部品の背景色を渡す。
				if( pMem->nDraw ){
					// 2007.09.15 背景間接指定の場合を考慮
					if( pMem->nIndirectColor ){
						nMainColor = (WORD)(IPSSIsNumrDouble( &pMem->numrBkColor));
					}else{
						nMainColor = pMem->nBkColor;
					}
				}else{
					nMainColor = -1;	
				}
			}
		} else { // bFlickerIn == 3 || bFlickerIn == 5 ;
			//背景色を指定色にする
			nMainColor = IPSSGetFlickerColor(pHandle, pMem->wFlickerIndex);
		}
	}

	IPSSGetMyFrame( pHandle, &rectFrame );
	if( pMem->bFlickerIn == FLICKER_LABEL_HIDE ){
		IPSSDispClip( pHandle,agsGS, &rectFrame );
	}

#ifdef _LINUX
	// lock-unlockは部品単位で行う 2000.07.05
	if(pMem->nDraw && (wParam==IPPI_REFRESH_CHANGED) && !isInputing ){
		/* DB6341:部品描画済みの場合のみIPSS_INSIDE_ONLYｵﾌﾟｼｮﾝを有効にする */
		if(pMem->nDrawInside && pMem->nNotDisped==0 ){
			IPSSDrawBox(pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd, NULL, r, &rInside, (IPSS_RECT1 | IPSS_INSIDE_ONLY),
						nMainColor, -1, pMem->nFrameSize, nULColor, nLRColor, nEdgeColor);
			GsLockDctx( agsGS, 1, rInside.left, rInside.top, rInside.right-rInside.left+1, rInside.bottom-rInside.top+1 );
		}else{
			GsLockDctx( agsGS, 1, r->left, r->top, r->right-r->left, r->bottom-r->top );
		}
		bLocked=TRUE;
	} else 
	if(pMem->nDraw || (pMem->nDraw==0 && wParam==IPPI_REFRESH_OVERLAP)){	// 00.10.30 K.Konomi条件追加
		// 00.12.5 K.Konomi 入力中はオフスクリーンメモリを使う
		GsLockDctx( agsGS, (isInputing)?1:0, ((IPPI_DRAW_PARTS*)lParam)->r.left, ((IPPI_DRAW_PARTS*)lParam)->r.top,
				((IPPI_DRAW_PARTS*)lParam)->r.right-((IPPI_DRAW_PARTS*)lParam)->r.left,
				((IPPI_DRAW_PARTS*)lParam)->r.bottom-((IPPI_DRAW_PARTS*)lParam)->r.top );
		bLocked = TRUE;
	}
#endif

	/* モニタ値変更のみの場合は枠内側のみ再描画 2000.07.07 */
	/* KIMURA 2000/10/17 入力時に最前面に表示するよう修正 */
	/* 表示済みフラグのチェックを追加 2000.12.19 T.Shimizu */
	if ( wParam ==IPPI_REFRESH_CHANGED && pMem->nDraw && pMem->nDrawInside && !isInputing && pMem->nNotDisped==0 ){
		IPSSDrawBox( pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd,
					agsGS, &((IPPI_DRAW_PARTS*)lParam)->r,
					&rInside, (short)(IPSS_RECT1 | IPSS_INSIDE_ONLY), nMainColor,	-1,
					pMem->nFrameSize, nULColor, nLRColor, nEdgeColor);
	} else {
		IPSSDrawBox( pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd,
					agsGS, &((IPPI_DRAW_PARTS*)lParam)->r,
					&rInside, IPSS_RECT1, nMainColor,	-1,
					pMem->nFrameSize, nULColor, nLRColor, nEdgeColor);
	}
	if( pMem->nPopup ){
		rPopup.left = rInside.right - pMem->wPopupWidth-1;
		rPopup.right = rInside.right + 1;

// 2006.05.13	WinRunから反映
		rPopup.top = rInside.top;

		rPopup.bottom = rInside.bottom + 1;
		IPSSDrawBox( pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd,
						agsGS, &rPopup,
						&rDummy, IPSS_RECT1, nMainColor,	-1,
						0, nULColor, nLRColor, pMem->bEdgeColor);
		
		WORD wWidth, wHeight;
		poly	xyArrow;							// 矢印描画データ
		point Pt[4];
		xyArrow.num_pts	= 4;								// 矢印の頂点数
		xyArrow.pts		= Pt;							// 縁の頂点数
		wWidth = (WORD)(rDummy.right - rDummy.left);
		wHeight = (WORD)(rDummy.bottom - rDummy.top);
		Pt[0].X = (short)(rDummy.left + wWidth / 2);
		Pt[0].Y = (short)(rDummy.bottom - wHeight / 3 + 1);
		Pt[1].X = (short)(rDummy.left + wWidth / 4);
		Pt[1].Y = (short)(rDummy.top + wHeight / 3);
		Pt[2].X = (short)(rDummy.right - wWidth / 4 + 1);
		Pt[2].Y = (short)(rDummy.top + wHeight / 3);
		Pt[3].X = (short)(rDummy.left + wWidth / 2);
		Pt[3].Y = (short)(rDummy.bottom - wHeight / 3 + 1);
		draw_poly(agsGS, &xyArrow, ARROW_COLOR, ARROW_COLOR, ARROW_COLOR, FILL_PATTERN, agsREP);

		rInside.right -= rPopup.right - rPopup.left;
	}

	rect rInp;
	pCaption.nCaptionAttrH = pMem->pCaption[lang].nCaptionAttrH;
	pCaption.nCaptionOfstH = pMem->pCaption[lang].nCaptionOfstH;
	pCaption.nCaptionAttrV = pMem->pCaption[lang].nCaptionAttrV;
	pCaption.nCaptionOfstV = pMem->pCaption[lang].nCaptionOfstV;
	memcpy( &pCaption.font, &pMem->pCaption[lang].font, sizeof(IPSS_FONT));

	if(isInputing){
		// 入力枠を表示
		short nEdgeColor;
		// todo 1.
		int nHeight = IPSSGetFontHeight( pHandle, &pCaption, pMem->pszDisp );
		rInp.Xmin = (short)rInside.left;
		rInp.Ymin = (short)(rInside.top+(rInside.bottom-rInside.top)/2 - nHeight/2-1);
		if(rInp.Ymin < 0){ rInp.Ymin = 0; }
		if(rInp.Ymin < rInside.top ){ rInp.Ymin=(short)rInside.top;}	/* APT03-021 はみ出し修正 */
		rInp.Xmax = (short)rInside.right;
		rInp.Ymax = (short)(rInside.top+(rInside.bottom-rInside.top)/2 + nHeight/2+1);
		if(rInp.Ymax > rInside.bottom){ rInp.Ymax = (short)rInside.bottom+1; } /* +1は補正考慮 */
		rInput.left = rInp.Xmin+1;
		rInput.top = rInp.Ymin;
		rInput.right = rInp.Xmax;
		rInput.bottom = rInp.Ymax;
		sInputBackColor  = IPSSGetInputBackColor(pHandle);		// 指定背景色を取得
		/* NSV6:テンポラリ入力部品有りの場合は入力領域の枠を文字色にする */
		if( pMem->nTempInput ){
			nEdgeColor = IPSSGetInputStringColor(pHandle);	// 指定文字色を取得
		}else{
			nEdgeColor = -1;
		}
		IPSSDrawBox(pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd, agsGS, &rInput, &rDummy2, IPSS_RECT1,
						sInputBackColor,
						sInputBackColor,
						0, 
						-1,
						-1,
						nEdgeColor);
	} else if(isCaptMode){
		TCHAR szWork[SZ_ADD_STRING];
#ifdef _LINUX
		WCHAR	szWide[6];
		szWide[wcslen(szWide) - 1] = L'\0';
		_stprintf(szText,_T(""));
		IPSSChangeDeviceString(pHandle,&pMem->pCaption[lang].addressData,szWork,sizeof(szWork)); //アドレス文字列のサイズ情報引数を追加 2008.01.28
		_tcscat(szText,szWork);
		MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, (LPSTR)"(A)", 3, szWide, sizeof(szWide) );
		_tcscat(szText,szWide);
#else /*  _OS9000*/
		_tcscpy(szText,_T(""));
		IPSSChangeDeviceString(pHandle,&pMem->pCaption[lang].addressData,szWork,sizeof(szWork)); //アドレス文字列のサイズ情報引数を追加 2008.01.28
		_tcscat(szText,szWork);
		_tcscat(szText,_T("(A)"));
#endif /*  _OS9000*/
		pCaption.nCaptionAttrH = 1;		//  銘板の位置 左端 
	}

	WORD wColor;
	if( pMem->nStrColor){
		if (IPSSIsNumrSet(&pMem->numrStrColor)){
			IPSSIsNumrData(&pMem->numrStrColor,&wColor);
			pCaption.font.bFontColor = (BYTE)wColor;
		}
	}
	//Added by langxj 2006.12.31 --->
	if (pMem->bFlickerIn != FLICKER_LABEL_HIDE) {
		if ( pMem->bFlickerIn == FLICKER_LABELCOLOR_SPECIFICATION ||
			 pMem->bFlickerIn == FLICKER_BOTHCOLOR_SPECIFICATION) {
			pCaption.font.bFontColor = (BYTE)IPSSGetLabelFlickerColor(pHandle, pMem->wFlickerIndex);
		}
//================================================================================
// [NSV3 Porting] SWAP required for string display input handling (read operation)
//================================================================================
#ifdef _LINUX							
		_TCHAR temp_pszDisp[258*UNIT_SIZE_OF_UTF8]={0x00};
		_tcscpy(temp_pszDisp,pMem->pszDisp);
		if(nUnicode == PARTS_CHARCODE_MULTIBYTE||nUnicode == PARTS_CHARCODE_UTF8){		//swap for ascii and utf8
			int crntPg =0;
			if (pprgGlobal != NULL && pprgGlobal->getchildrunwindow(0) != NULL )
						 crntPg = pprgGlobal->getchildrunwindow(0)->getcrntpage();
			if(!IPSSIsSystemMenu(pHandle,-1) || (crntPg == 4031 && pMem->nLen == 2))		// swap if not in system menu and for device monitor
			{
				for (int i = 0;;i+=2)
				{
					char temp = ((char *)pMem->pszDisp)[i];
					((char *)temp_pszDisp)[i] = ((char *)pMem->pszDisp)[i+1];
					((char *)temp_pszDisp)[i+1] = temp;
					if (temp == 0)
						break;
				}
			}
		}
#endif
	//Added by langxj 2006.12.31 <---
	if(isInputing){
		memset( szInput, 0, sizeof(szInput) );
		/* NSV6:テンポラリ入力部品有りの場合は指定文字色でモニタ値を描画する */
		if( pMem->nTempInput ){

			/* ﾏﾙﾁﾊﾞｲﾄとﾕﾆｺｰﾄﾞの場合でpszDispの変数型が異なるのでszInputにｾｯﾄする処理を分ける */
				switch(nUnicode)
				{
					case PARTS_CHARCODE_MULTIBYTE:	// マルチバイト
#ifdef _LINUX
						MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, (LPSTR)temp_pszDisp, -1, szInput, 258 );
#else
						MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, (LPSTR)pMem->pszDisp, -1, szInput, 258 );
#endif
						break;
					default:
					case PARTS_CHARCODE_UTF16:		// UTF16
						_tcscpy( szInput, pMem->pszDisp );
						break;
					case PARTS_CHARCODE_UTF8:		// UTF8
#ifdef _LINUX
						MultiByteToWideChar( CP_UTF8, 0, (LPSTR)temp_pszDisp, -1, szInput, 258*UNIT_SIZE_OF_UTF8 );
#else
						MultiByteToWideChar( CP_UTF8, 0, (LPSTR)pMem->pszDisp, -1, szInput, 258*UNIT_SIZE_OF_UTF8 );
#endif
						break;
				}

			pCaption.nCaptionAttrV = 0;	//  銘板の位置 縦 
			pCaption.font.bFontColor = (BYTE)IPSSGetInputStringColor(pHandle);	/* NSV6:入力中色設定 */
		}else{
			IPSSGetInputData(pHandle,szInput,&wCursorPos);
			pCaption.nCaptionAttrH = 1;	//  銘板の位置 横 
			pCaption.nCaptionAttrV = 0;	//  銘板の位置 縦 
			pCaption.font.bFontColor = (BYTE)IPSSGetInputStringColor(pHandle);	/* NSV6:入力中色設定 */

			/* NSV6:未入力時に現在値を表示する */
			if(IPSSGetNoInputFlag(pHandle,pMem->nInputClear) == 1){
					switch(nUnicode)
					{
						case PARTS_CHARCODE_MULTIBYTE:	// マルチバイト
#ifdef _LINUX
							MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, (char *)temp_pszDisp, sizeof(BYTE)*pMem->nLen, szInput, 258 );
#else
							MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, (char *)pMem->pszDisp, sizeof(BYTE)*pMem->nLen, szInput, 258 );
#endif
							break;
						default:
						case PARTS_CHARCODE_UTF16:		// UTF16
							_tcscpy(szInput,pMem->pszDisp);
							break;
						case PARTS_CHARCODE_UTF8:		// UTF8
#ifdef _LINUX
							MultiByteToWideChar( CP_UTF8, 0, (char *)temp_pszDisp, sizeof(BYTE)*pMem->nLen, szInput, 258*UNIT_SIZE_OF_UTF8 );
#else
							MultiByteToWideChar( CP_UTF8, 0, (char *)pMem->pszDisp, sizeof(BYTE)*pMem->nLen, szInput, 258*UNIT_SIZE_OF_UTF8 );
#endif
							szInput[pMem->nLen]=0;
							break;
					}
			}
		}
	}
		switch(nUnicode)
		{
			case PARTS_CHARCODE_MULTIBYTE:	// マルチバイト
				/// 表示形式がマルチバイトの場合
				if( isInputing ){
					/// 入力中の場合　2003.02.26 mod by V4.0追加機能改善
					if ( pMem->nEchoBack ) {
						/// '*'ｴｺｰﾊﾞｯｸありなので、入力文字数分'*'でｴｺｰﾊﾞｯｸする
						IPSSStrToEchoAsta(pHandle,szText,szInput,_tcslen(szInput));
					} else {
						/// '*'ｴｺｰﾊﾞｯｸなしなので、入力文字列を表示
						_tcscpy( szText, szInput );
					}
					// todo 1.
					IPSSDrawCaptionEx( pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd, agsGS, &rInside, &pCaption, szText, &pMem->nFontNum[lang], sInputBackColor );
					// NSV5:カーソル描画
					// NSV6:テンポラリ入力時はカーソル不要
					if( isInputing && !pMem->nTempInput ){
						if(IPSSGetNoInputFlag(pHandle,pMem->nInputClear) == 0){
							IPSSDrawCursor( pHandle, agsGS, szText, &pCaption, rInput, pMem->nEchoBack );
						}
					}			
				}else if(!isCaptMode){
					/// モニタ中の場合　2003.02.26 mod by V4.0追加機能改善
					/// 2004.06.01 [NSV6] 入力が確定しない限り文字列を表示しない
					if( pMem->nDispAfterKeyin ) {

//========================================================================================
//  [NSV3 Porting] : Swap changes
//========================================================================================
// NSV3 Porting: SWAP required for string display input handling (read operation)
#ifdef _LINUX
							MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, (char *)temp_pszDisp, sizeof(BYTE)*pMem->nLen, szText, sizeof(szText) );

#else
						MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED,(char *)pMem->pszDisp, sizeof(BYTE)*pMem->nLen, szText, sizeof(szText) );
#endif
						if ( pMem->nEchoBack ) {
							/// '*'ｴｺｰﾊﾞｯｸありなので、モニタ文字数分'*'でｴｺｰﾊﾞｯｸする
							IPSSStrToEchoAsta(pHandle,szText,szText,_tcslen(szText));
						}
						int stlen = _tcslen(pMem->pszDisp);
//=================================================================
//[NSV3 Porting] Added to display when there is single 0x00FF value SAP and Planio:634
//=================================================================
#ifdef _LINUX
						if((stlen == 1) && (temp_pszDisp[0] == 0x00ff) && (GetSystemLang() != 0))
						{
							_tcscpy(szText,temp_pszDisp);
						}
#endif _LINUX						
						// todo 1.
						IPSSDrawCaptionEx( pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd,	agsGS,
										&rInside, &pCaption, szText, &pMem->nFontNum[lang], nMainColor );
						// NSV5:カーソル描画
						// NSV6:テンポラリ入力字はカーソル不要
						if( isInputing && !pMem->nTempInput ){
							if(IPSSGetNoInputFlag(pHandle,pMem->nInputClear) == 0){
								IPSSDrawCursor( pHandle, agsGS, szText, &pCaption, rInput, pMem->nEchoBack );
							}
						}
					}
				}else{
					/// アドレス表示
					// todo 1.
					IPSSDrawCaptionEx( pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd, agsGS, &rInside, &pCaption, szText, &pMem->nFontNum[lang], nMainColor );
				}
				break;
			default:
			case PARTS_CHARCODE_UTF16:		// UTF16
				/// 表示形式がＵＮＩＣＯＤＥの場合
				if( isInputing ){
					/// 入力中の場合　2003.02.26 mod by V4.0追加機能改善
					if ( pMem->nEchoBack ) {
						/// '*'ｴｺｰﾊﾞｯｸありなので、入力文字数分'*'でｴｺｰﾊﾞｯｸする
						IPSSStrToEchoAsta(pHandle,szText,szInput,_tcslen(szInput));
					} else {
						/// '*'ｴｺｰﾊﾞｯｸなしなので、入力文字列を表示
						_tcscpy( szText, szInput );
					}
					// todo 1.
					IPSSDrawCaptionEx( pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd, agsGS, &rInside, &pCaption, szText, &pMem->nFontNum[lang], nMainColor );
					// NSV5:カーソル描画
					// NSV6:テンポラリ入力字はカーソル不要
					if( !pMem->nTempInput && (IPSSGetNoInputFlag(pHandle,pMem->nInputClear)==0) ){
						IPSSDrawCursor( pHandle, agsGS, szText, &pCaption, rInput, pMem->nEchoBack );
					}
				}else if(!isCaptMode){
					/// モニタ中の場合　2003.02.26 mod by V4.0追加機能改善
					/// 2004.06.01 [NSV6] 入力が確定しない限り文字列を表示しない
					if( pMem->nDispAfterKeyin ) {
						if ( pMem->nEchoBack ) {
							/// '*'ｴｺｰﾊﾞｯｸありなので、モニタ文字数分'*'でｴｺｰﾊﾞｯｸする
							IPSSStrToEchoAsta(pHandle,szText,pMem->pszDisp,_tcslen(pMem->pszDisp));
							// todo 1.
							IPSSDrawCaptionEx( pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd, agsGS, &rInside, &pCaption, szText, &pMem->nFontNum[lang], nMainColor );
						} else {
							/// '*'ｴｺｰﾊﾞｯｸなしなので、モニタ値表示する
							// todo 1.
							IPSSDrawCaptionEx( pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd, agsGS, &rInside, &pCaption, pMem->pszDisp, &pMem->nFontNum[lang], nMainColor );
						}
					}
				}else{
					/// アドレス表示
					// todo 1.
					IPSSDrawCaptionEx( pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd, agsGS, &rInside, &pCaption, szText, &pMem->nFontNum[lang], nMainColor );
				}
				break;
			case PARTS_CHARCODE_UTF8:		// UTF8
				/// 表示形式がUTF8の場合
				if( isInputing ){
					/// 入力中の場合　2003.02.26 mod by V4.0追加機能改善
					if ( pMem->nEchoBack ) {
						/// '*'ｴｺｰﾊﾞｯｸありなので、入力文字数分'*'でｴｺｰﾊﾞｯｸする
						IPSSStrToEchoAsta(pHandle,szText,szInput,_tcslen(szInput));
					} else {
						/// '*'ｴｺｰﾊﾞｯｸなしなので、入力文字列を表示
						_tcscpy( szText, szInput );
					}
					// todo 1.
					IPSSDrawCaptionEx( pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd, agsGS, &rInside, &pCaption, szText, &pMem->nFontNum[lang], sInputBackColor );
					// NSV5:カーソル描画
					// NSV6:テンポラリ入力時はカーソル不要
					if( isInputing && !pMem->nTempInput ){
						if(IPSSGetNoInputFlag(pHandle,pMem->nInputClear) == 0){
							IPSSDrawCursor( pHandle, agsGS, szText, &pCaption, rInput, pMem->nEchoBack );
						}
					}			
				}else if(!isCaptMode){
					/// モニタ中の場合　2003.02.26 mod by V4.0追加機能改善
					/// 2004.06.01 [NSV6] 入力が確定しない限り文字列を表示しない
					if( pMem->nDispAfterKeyin ) {
						// ごみデータがある場合等、不要な文字を表示しないように、変換は部品に設定された文字数分だけ行う。
// NSV3 Porting: SWAP required for string display input handling (read operation)
#ifdef _LINUX

							MultiByteToWideChar( CP_UTF8, 0, (char *)temp_pszDisp, -1 , szText, sizeof(szText) );

#else
						MultiByteToWideChar( CP_UTF8, 0, (char *)pMem->pszDisp, -1, szText, sizeof(szText) );
#endif
						szText[pMem->nLen]=0;
						if ( pMem->nEchoBack ) {
							/// '*'ｴｺｰﾊﾞｯｸありなので、モニタ文字数分'*'でｴｺｰﾊﾞｯｸする
							IPSSStrToEchoAsta(pHandle,szText,szText,_tcslen(szText));
						}
						// todo 1.
						IPSSDrawCaptionEx( pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd,	agsGS,
										&rInside, &pCaption, szText, &pMem->nFontNum[lang], nMainColor );
						// NSV5:カーソル描画
						// NSV6:テンポラリ入力字はカーソル不要
						if( isInputing && !pMem->nTempInput ){
							if(IPSSGetNoInputFlag(pHandle,pMem->nInputClear) == 0){
								IPSSDrawCursor( pHandle, agsGS, szText, &pCaption, rInput, pMem->nEchoBack );
							}
						}
					}
				}else{
					/// アドレス表示
					// todo 1.
					IPSSDrawCaptionEx( pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd, agsGS, &rInside, &pCaption, szText, &pMem->nFontNum[lang], nMainColor );
				}
				break;
		}
	}
	/* OVERLAPの場合はクリップで書いていない場合があることを考慮 2000.12.01 -> 再修正 */
	// 00.12.6 K.Konomi 自分の矩形がクリップと交差しているときは全部描きなおす
	if (wParam != IPPI_REFRESH_CHANGED && IPSSCheckMyRectClipped(pHandle,&((IPPI_DRAW_PARTS*)lParam)->r) == 1){
		pMem->nNotDisped = 1;				//  1:表示されなかった 0:表示された
	} else {
		pMem->nNotDisped = 0;				//  1:表示されなかった 0:表示された
	}

	/* NSV51:OFFｽｸﾘｰﾝ状態を返す */
	return( bLocked );
}

///////////////////////////////////////////////////////////////////////
/**
* 部品の反転色フリッカ処理を行う
* @param   void* pHandle \n
*                      I : 部品ハンドル \n
* @param   AGSWINDOW_SYS *agsGS \n
*                      I : GENIFA描画ハンドル \n
* @param   RECT* rBounds \n
*                      I : 矩形領域 \n
* @param   RECT* rIn \n
*                      I : 内部矩形エリア格納用 \n
* @param   RECT* rectFrame \n
*                      I : フレーム領域 \n
* @param   int nType \n
*                      I : 結果格納エリア \n
* @return  なし \n
* @todo1.  2007.01.24 [NSV700] 新規作成 \n
*/
void FlickerReverseColor(
	void* pHandle,	//(i)部品ハンドル	
	AGSWINDOW_SYS *agsGS,
	RECT* rBounds,
	RECT* rIn,
	RECT* rectFrame,
	int nType)
{
	PRUNPARTSSTRUCT partsData = (PRUNPARTSSTRUCT)IPSSGetMyData(pHandle);
	int nMsgType = 0;
	int nMsgTypeOrg = 0;
	nMsgTypeOrg = IPSSGetFlickerMessageType( pHandle );   
	nMsgType = nMsgTypeOrg | 0x80000000;

	// 指定したタイプの標準のフリッカ
	IPSSDispFlicker(pHandle,agsGS,rBounds, rIn, rectFrame,nType,partsData->wFlickerIndex);
}


///////////////////////////////////////////////////////////////////////
/**
* 部品や銘板を指定の色でフリッカする処理を行う
* @param   void* pHandle \n
*                      I : 部品ハンドル \n
* @param   AGSWINDOW_SYS *agsGS \n
*                      I : GENIFA描画ハンドル \n
* @param   RECT* rBounds \n
*                      I : 矩形領域 \n
* @param   RECT* rIn \n
*                      I : 内部矩形エリア格納用 \n
* @param   RECT* rectFrame \n
*                      I : フレーム領域 \n
* @return  なし \n
* @todo1.  2007.01.24 [NSV700] 新規作成 \n
*/
void FlickerSpecifyColor(
	void* pHandle,	//(i)部品ハンドル
	void* lParam,	//(i)メッセージのパラメータ格納エリア
	void* pResult,
	AGSWINDOW_SYS *agsGS,
	RECT* rectFrame)
{
	PRUNPARTSSTRUCT partsData = (PRUNPARTSSTRUCT)IPSSGetMyData(pHandle);

	if ( partsData->nBlink == 1 ) {
		if ( IPSSGetBackColorPartsFlag(pHandle, partsData->wFlickerIndex) &&
			 IPSSGetLabelColorPartsFlag( pHandle, partsData->wFlickerIndex )) {
			partsData->bFlickerIn = FLICKER_BOTHCOLOR_SPECIFICATION;
		} else if ( IPSSGetBackColorPartsFlag(pHandle, partsData->wFlickerIndex ) ) {
			partsData->bFlickerIn = FLICKER_PARTSCOLOR_SPECIFICATION;
		} else if ( IPSSGetLabelColorPartsFlag( pHandle, partsData->wFlickerIndex ) ) {
			partsData->bFlickerIn = FLICKER_LABELCOLOR_SPECIFICATION;
		} else {
			return;
 		}

		push_graphics(agsGS);
		IPSSDispClip(pHandle,agsGS,rectFrame);
		DrawParts( pHandle, IPPI_REFRESH_OVERLAP, lParam, pResult );
		partsData->bFlickerIn = FLICKER_NORMAL;
		pop_graphics( agsGS );
		return;
	}	
	
	push_graphics(agsGS);
	IPSSDispClip(pHandle,agsGS,rectFrame);
	//DrawParts( pHandle, IPPI_REFRESH_OVERLAP, lParam, pResult );
	// 2007.07.25 塗りつぶし無しの場合再描画する。
	if( partsData->nDraw ){
		DrawParts( pHandle, IPPI_REFRESH_OVERLAP, lParam, pResult );
	}else{
		partsData->nChanged = 1;
		DrawParts( pHandle, IPPI_REFRESH_CHANGED, lParam, pResult );
	}
	
	pop_graphics( agsGS );
}

///////////////////////////////////////////////////////////////////////
/**
* 部品や銘板を表示/非表示させるフリッカ処理を行う
* @param   void* pHandle \n
*                      I : 部品ハンドル \n
* @param   void* lParam \n
*                      I : メッセージのパラメータ格納エリア \n
* @param   void* pResult \n
*                      I :  \n
* @param   AGSWINDOW_SYS *agsGS \n
*                      I : GENIFA描画ハンドル \n
* @param   RECT* rBounds \n
*                      I : 矩形領域 \n
* @param   RECT* rIn \n
*                      I : 内部矩形エリア格納用 \n
* @param   RECT* rectFrame \n
*                      I : フレーム領域 \n
* @param   int nType \n
*                      I : 結果格納エリア \n
* @return	なし \n
* @note.	2007.01.24 [NSV700] 新規作成 \n
* @todo1.	2007.12.03 [NSV700E] 表示・非表示フリッカを重ねて配置した部品に設定するとロックしたように見える。\n
*/
void FlickerDisplayParts(
	void* pHandle,	//(i)部品ハンドル
	void* lParam,	//(i)メッセージのパラメータ格納エリア
	void* pResult,
	AGSWINDOW_SYS *agsGS,
	RECT* rBounds,
	RECT* rIn,
	RECT* rectFrame,
	int nType)
{
	PRUNPARTSSTRUCT partsData = (PRUNPARTSSTRUCT)IPSSGetMyData(pHandle);

	if ( partsData->nBlink == 1 ) {		
		if ( IPSSGetDispType(pHandle, partsData->wFlickerIndex) == 0) {//部品非表示
			IPSSGetMyRect( pHandle, rBounds );
			IPSSGetMyFrame( pHandle, rectFrame );
			push_graphics(agsGS);
			IPSSDispBack( pHandle, rBounds, rectFrame);
			partsData->nOverlap = 1;
			IPSSDispAllPageRect(pHandle,  rBounds, rectFrame, 0);
			partsData->nOverlap = 0;
			pop_graphics( agsGS );
			
			// todo 1. フリッカ描画は完了しているのでここでパラメータをリセットしておかないと、
			// 再帰呼び出しで無限ループに陥る。
			// 部品にフラグを追加し、非表示の場合には描画しないようにするなどの処理が必要。
			// partsData->nBlink = 0;
			
		} else {	//銘板非表示
			push_graphics(agsGS);
			partsData->bFlickerIn = FLICKER_LABEL_HIDE;
			DrawParts( pHandle, IPPI_REFRESH_OVERLAP, lParam, pResult );
			// 2007.07.25 塗りつぶし無しの場合再描画する。
			if( partsData->nDraw ){
				DrawParts( pHandle, IPPI_REFRESH_OVERLAP, lParam, pResult );
			}else{
				partsData->nChanged = 1;
				DrawParts( pHandle, IPPI_REFRESH_CHANGED, lParam, pResult );
			}
			partsData->bFlickerIn = FLICKER_NORMAL;
			pop_graphics( agsGS );
		}

		return;
	}

	partsData->bFlickerIn = FLICKER_NORMAL;  //	部品再描画フラグフラグ解除
	push_graphics(agsGS);
	IPSSDispClip(pHandle,agsGS,rectFrame);
	DrawParts( pHandle, IPPI_REFRESH_OVERLAP, lParam, pResult );
	pop_graphics( agsGS );
}
