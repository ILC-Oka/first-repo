/*
// @(h) TimeDraw.cpp
// @(s) 
//		時間表示部品のﾒﾝﾊﾞ関数群
//		本ファイルはINTAPANEL RUNの
//		時間表示部品に関する描画関数群を集めたものである。
//
// 作成     1999.02.11 (清水剛)
*/
#include "partscommoninclude.h"
#include "StructTime.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

//////////////////////////////////////////////////////////////////////////////
// 関数型宣言
void GenifaDrawTime( LPVOID pHandle, LPVOID pGenifa, _rect *pRect, PPANEL_CAPTION3 pCaption, short nBkColor );
//Added by langxj 2007.1.4 --->
static void FlickerReverseColor(void* pHandle,AGSWINDOW_SYS *agsGS,RECT* rBounds,RECT* rIn,RECT* rectFrame,int nType);
static void FlickerSpecifyColor(void* pHandle,void* lParam,void* pResult,AGSWINDOW_SYS *agsGS,RECT* rectFrame);
static void FlickerDisplayParts(void* pHandle,void* lParam,void* pResult,AGSWINDOW_SYS *agsGS,RECT* rBounds,RECT* rIn,RECT* rectFrame,int nType);
//Added by langxj 2007.1.4 <---
#ifdef _LINUX
static BOOL DrawNormal ( void* pHandle, int wParam, void* lParam, void* pResult);
static BOOL DrawChange ( void* pHandle, int wParam, void* lParam, void* pResult);
static BOOL DrawOverlap( void* pHandle, int wParam, void* lParam, void* pResult);
static BOOL DrawParts( void* pHandle, int wParam, void* lParam, PPANEL_TIME_RUN pData);
#endif //_LINUX

/**
* FlickerPartsの説明\n
*   部品のフリッカ表示を行なう\n
*   NSV5:制御フラグのA/B接点対応
*
* @param void			*pHandle	I:部品ハンドル
* @param int			wParam		I:メッセージ番号(3:ﾌﾘｯｶON, 4:ﾌﾘｯｶOFF)
* @param void			*lParam		I:メッセージのパラメータ((IPPI_DRAW_PARTS*))
* @param void			*pResult	O:処理結果･･･変更しない
*
* @return	BOOL	TRUEのみ
*
* @see	IPPIOnRefresh
* @todo 1. 2007.09.07 反転フリッカ以外は重なり描画を有効にする。 \n
*/
static BOOL FlickerParts(
	void* pHandle,	//(i)部品ハンドル
	WORD  wParam,	//(i)メッセージ番号
	void* lParam,	//(i)メッセージのパラメータ格納エリア
	void* pResult)	//(o)結果格納エリア
{
	AGSWINDOW_SYS		*agsGS;
	PPANEL_TIME_RUN		pData;
	short				nBlink=0;
	RECT				rBounds, rFrame, rInside;
	int					nType = 0;
	int					nFlickerType = 0;

	pData = (PPANEL_TIME_RUN)IPSSGetMyData( pHandle );

	//  NSV5:制御フラグＢ接対応
	if ( IPSSIsNumrDisp(&pData->numrCtrlAll) == 0 ||
		 IPSSIsCtrlFlag(&pData->numrCtrlDisp,pData->nIndirectDisp) == 0 ){
		return TRUE;
	}
	// フリッカータイミング指定の場合のチェック
	IPSSIsNumrData( &pData->numrBlink, (LPVOID)&nBlink );
	if ( nBlink == 0 ){
		pData->bBlinkOn = FALSE;
		pData->bReDraw = 1;
		return TRUE;
	}

	int iRet = 1;
	if(pData->szLibName[0]){
		IPSSSetMyExUsrData( pHandle, pData->dwUserDataSize, pData->pvUserData );
		iRet = IPSSCallUserDllFunc(pHandle,
			(wParam==IPPI_REFRESH_FLICKER_ON)? IPPI_DLL_FLICKER_ON:IPPI_DLL_FLICKER_OFF,
			(LPTSTR)pData->szLibName,0);
	}
	if( iRet != 1 ){
		return TRUE;
	}
	
	// フリッカ処理
	IPSSGenifaGetAgs( pHandle, &agsGS );
	IPSSGetMyFrame( pHandle, &rFrame );
	IPSSGetMyRect ( pHandle, &rBounds );
	IPSSDrawBox( pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd, NULL, &rBounds, &rInside, IPSS_RECT1,
						 -1, -1, pData->nLineSize, -1, -1, pData->bLineOut-1 );
	// Added by langxj 2007.1.4  --->
	nFlickerType = IPSSGetFlickerType( pHandle, pData->nBlink );
	pData->bBlinkOn = ( wParam == IPPI_REFRESH_FLICKER_ON ) ? TRUE : FALSE;
	switch( nFlickerType ){
	case FLICKER_REVERSECOLOR:    //色を反転して表示
		FlickerReverseColor(pHandle,agsGS,&rBounds, &rInside, &rFrame, nType);
		break;
	case FLICKER_DISPLAYPARTS:		//表示/非表示でフリッカ
		FlickerDisplayParts(pHandle, lParam, pResult, agsGS, &rBounds, &rInside, &rFrame, nType);
		break;
	case FLICKER_SPECIFYCOLOR:    // 指定色でフリッカ
		FlickerSpecifyColor(pHandle, lParam, pResult,agsGS,&rFrame );
		break;
	default:
		break;
	}
	// todo 1 
	if( ( nFlickerType != FLICKER_REVERSECOLOR &&
	( IPSSGetFlickerMessageType( pHandle ) & 0x7FFFFFFF ) != IPPI_REFRESH_CHANGED ) ){
			pData->bOverlap = 1;
			PIPPI_DRAW_PARTS pidpDraw = ( IPPI_DRAW_PARTS* )lParam;
			IPSSDispAllPageRect( pHandle,  &rBounds, &rFrame, pidpDraw->lDispIndex );
			pData->bOverlap = 0;
	}

	return TRUE;
}


//////////////////////////////////////////////////////////////////////////////
/**
* TIM_IPPIOnRefreshの説明\n
*   時刻表示部品の描画処理\n
*   NSV5:制御フラグのA/B接点対応
*
* @param void			*pHandle	I:部品ハンドル
* @param int			wParam		I:メッセージ番号(0:変化, 1:全体, 2:重なり)
* @param void			*lParam		I:メッセージのパラメータ((IPPI_DRAW_PARTS*))
* @param void			*pResult	O:処理結果･･･変更しない
*
* @return	BOOL	表示処理実行   : FALSE\n
*					表示処理未実行 : TURE
*/
#ifdef _LINUX
BOOL TIM_IPPIOnRefresh(
#else
BOOL IPPIOnRefresh(
#endif
	void* pHandle,	//(i)部品ハンドル
	int	  wParam,	//(i)メッセージ番号
	void* lParam,	//(i)メッセージのパラメータ格納エリア
	void* pResult)	//(o)結果格納エリア
{
	BOOL bFlag = FALSE;

	switch( wParam ){
		// 通常
		case IPPI_REFRESH_DRAW:
			bFlag = DrawNormal( pHandle, wParam, lParam, pResult );
			break;

		// 変更
		case IPPI_REFRESH_CHANGED:
			bFlag = DrawChange( pHandle, wParam, lParam, pResult );
			break;

		// 重なり
		case IPPI_REFRESH_OVERLAP:
			bFlag = DrawOverlap( pHandle, wParam, lParam, pResult );
			break;

		// フリッカ
		case IPPI_REFRESH_FLICKER_ON:
		case IPPI_REFRESH_FLICKER_OFF:
			bFlag =	FlickerParts( pHandle, wParam, lParam, pResult );
					break;
		}
		return bFlag;
}

//////////////////////////////////////////////////////////////////////////////
//
// 分類		:	ラン（時間表示：描画）
//
// 機能		:	描画データチェック
//
// 返り値	:	表示   : FALSE
//				非表示 : TRUE
//
// 機能説明	:	描画用アドレスの有効／無効をチェックする
//
static BOOL DrawCheck(
	PPANEL_TIME_RUN	pData )		//(i)部品情報
{
	// IPSSIsNumrValid･･･戻り値０ならデータ値無効で非表示

	if ( IPSSIsNumrValid(&pData->numrColor) == 0 ) return TRUE;
	// 2000.2.11
	if ( pData->nBlink>0 && IPSSIsNumrValid(&pData->numrBlink) == 0 )	return TRUE;
	// 2000.2.21
	if ( pData->bOnOff && IPSSIsNumrValid(&pData->numrOnOff) == 0 )	return TRUE;

	return( FALSE );
}

//////////////////////////////////////////////////////////////////////////////
/**
* DrawPartsの説明\n
*   実際に部品の描画処理を行う\n
*   再描画処理
*
* @param void				*pHandle	I:部品ハンドル
* @param int				wParam		I:メッセージ番号(0:変化, 1:全体, 2:重なり)
* @param void				*lParam		I:メッセージのパラメータ((IPPI_DRAW_PARTS*))
* @param PPANEL_TIME_RUN	pData		O:処理結果･･･結果格納エリア
*
* @return	BOOL	表示処理実行   : FALSE\n
*					表示処理未実行 : TURE
* @todo 1.	2007.05.11 [NSV700]きれいなフォント対応 7セグの場合には背景色を渡す \n
*/
static BOOL DrawParts(
	void*			pHandle,	//(i)部品ハンドル
	int				wParam,
	void*			lParam,	//(i)メッセージのパラメータ格納エリア
	PPANEL_TIME_RUN pData)	//(o)結果格納エリア
{
	AGSWINDOW_SYS		*agsGS = NULL;
	PIPPI_DRAW_PARTS	pIppDraw; 
	HWND				hWnd;
	RECT				r;
	_rect				gr;
	short				nOnOff = 0;
#ifdef _LINUX
	BOOL bInsideLock = FALSE;
	BOOL bLocked = FALSE;
#endif
	// IPSS関数用
	RECT	ri, rectFrame;
	short	nBack,nLT,nRB,nLine;
	PANEL_CAPTION3 pCaption;

	pIppDraw = (IPPI_DRAW_PARTS*)lParam;
	
	// データ設定
	hWnd  = pIppDraw->hWnd;
	memcpy( &r, &pIppDraw->r, sizeof(RECT) );
//=============================================================
// [NSV3 Porting] :common border issue solution is implemented
//=============================================================
#ifndef _LINUX
	r.right++;
	r.bottom++;
#endif	
	int iRet = 1;
	if(pData->szLibName[0]){
		IPSSSetMyExUsrData( pHandle, pData->dwUserDataSize, pData->pvUserData );
		iRet = IPSSCallUserDllFunc(pHandle,IPPI_DLL_REFRESH,(LPTSTR)pData->szLibName,wParam);
	}
	// デフォルトの処理
	if( iRet == 1 ){
		// Genifa 描画情報取得、一時保存
		IPSSGenifaGetAgs( pHandle, &agsGS );
		// 描画設定（枠）
		if(pData->bOnOff)		// 2000.2.21
			IPSSIsNumrData( &pData->numrOnOff, (LPVOID)&nOnOff );
		else
			nOnOff = 0;
		if ( nOnOff ){
			nLT   = pData->nLineRBCol;
			nRB   = pData->nLineLTCol;
		}
		else{
			nLT   = pData->nLineLTCol;
			nRB   = pData->nLineRBCol;
		}
		// 描画設定（縁）
		nLine = pData->nLineOutCol;
		// 描画設定（背景）
		if ( pData->nDraw == FALSE ) nBack = NOFILL;
		else						 IPSSIsNumrData( &pData->numrColor, (LPVOID)&nBack );
		if ( pData->nLineSize == 0 )    nLT = nRB = NOLINE;
		if ( pData->bLineOut == FALSE ) nLine = NOLINE;

		// Added by langxj 2007.1.4  --->
		memcpy( &pCaption, &pData->pCaption[pData->nLangNo], sizeof(PANEL_CAPTION3));

		if (pData->bFlickerIn != FLICKER_PARTSCOLOR_SPECIFICATION && 
			pData->bFlickerIn != FLICKER_BOTHCOLOR_SPECIFICATION) {
			if (pData->bFlickerIn == FLICKER_PARTS_HIDE) {
				return TRUE;
#if 0		/// 2007.05.21 見直しが必要
			// 2007.02.21 フリッカ時指定色から戻すため部品の背景色を渡す。
			}else{
				if( pData->nDraw ){
					nBack = pData->nBkColor;
				}else{
					nBack = IPSSGetScreenBackColor( pHandle );
				}
#endif
			}
		} else { // bFlickerIn == 3 || bFlickerIn == 5 ;
			//背景色を指定色にする
			nBack = IPSSGetFlickerColor(pHandle, pData->nBlink);
		}
		// Added by langxj 2007.1.4  <---

		IPSSGetMyFrame( pHandle, &rectFrame );
		if( pData->bFlickerIn == FLICKER_LABEL_HIDE ){
			IPSSDispClip( pHandle,agsGS, &rectFrame );
		}

#ifdef _LINUX
		// lock-unlockは部品単位で行う 2000.07.05
		if(pData->nDraw || (pData->nDraw==0 && wParam==IPPI_REFRESH_OVERLAP)){
			if( wParam == IPPI_REFRESH_CHANGED && pData->bDrawInside && pData->nDraw && 
				(pData->nBlink==0 || (pData->numrBlink.data.wData & 1) == 0) && !IPSSPopupOpened(pHandle) &&
				pData->bDisp ){
				IPSSDrawBox( pHandle, hWnd, NULL, &r, &ri, IPSS_RECT1,
							 nBack, -1, pData->nLineSize, nLT, nRB, nLine );
				GsLockDctx( agsGS, 1, ri.left, ri.top, ri.right-ri.left, ri.bottom-ri.top );	// 00.11.4 K.Konomi off-memoryを使用するよう修正
				bInsideLock = TRUE;
			} else {
				GsLockDctx( agsGS, 1, r.left, r.top, r.right-r.left, r.bottom-r.top );		// 00.11.2 K.Konomi off-memoryを使用するよう修正
			}
			bLocked = TRUE;
		}
		/* DrawChange関数内で以下条件でロックしている */
		if ( pData->nDraw == FALSE && wParam == IPPI_REFRESH_CHANGED ){
			bLocked = TRUE;
		}
#endif
		//	描画実行
#ifdef _LINUX
		if( wParam == IPPI_REFRESH_CHANGED && pData->bDrawInside && pData->nDraw && 
			(pData->nBlink==0 || (pData->numrBlink.data.wData & 1) == 0) &&
			!IPSSPopupOpened(pHandle) && pData->bDisp ){
#else
		if( wParam == IPPI_REFRESH_CHANGED && pData->bDrawInside && pData->nDraw && 
			(pData->nBlink==0 || (pData->numrBlink.data.wData & 1) == 0)){
#endif
			IPSSDrawBox( pHandle, hWnd, agsGS, &r, &ri, (bInsideLock)? (IPSS_RECT1 | IPSS_INSIDE_ONLY):IPSS_RECT1,
						 nBack, -1, pData->nLineSize, nLT, nRB, nLine );
			set_rect( &gr, (short)ri.left, (short)ri.top, (short)ri.right-1, (short)ri.bottom-1 );
			if (pData->bFlickerIn != FLICKER_LABEL_HIDE) {
				if ( pData->bFlickerIn == FLICKER_LABELCOLOR_SPECIFICATION ||
						 pData->bFlickerIn == FLICKER_BOTHCOLOR_SPECIFICATION) {
					pCaption.font.bFontColor = (BYTE)IPSSGetLabelFlickerColor(pHandle, pData->nBlink);
				}
				GenifaDrawTime( pHandle, agsGS, &gr, &pCaption,nBack );
			}
		}else{
			IPSSDrawBox( pHandle, hWnd, agsGS, &r, &ri, IPSS_RECT1,
						 nBack, -1, pData->nLineSize, nLT, nRB, nLine );
			set_rect( &gr, (short)ri.left, (short)ri.top, (short)ri.right-1, (short)ri.bottom-1 );
			if (pData->bFlickerIn != FLICKER_LABEL_HIDE) {
				if ( pData->bFlickerIn == FLICKER_LABELCOLOR_SPECIFICATION ||
						 pData->bFlickerIn == FLICKER_BOTHCOLOR_SPECIFICATION) {
					pCaption.font.bFontColor = (BYTE)IPSSGetLabelFlickerColor(pHandle, pData->nBlink);
				}			
				// todo 1. 7セグの場合、背景色を渡す
#ifdef _LINUX
				UNIFONT font = IPSSGetFontHandle( pData->pCaption[pData->nLangNo].font.szFontName );
			
				if( EXT_TXT_GUT_7SEG == ext_txt_get_unifont_type( font ) ){
					GenifaDrawTime( pHandle, agsGS, &gr, &pCaption, nBack );
				}else{
					GenifaDrawTime( pHandle, agsGS, &gr, &pCaption, -1 );
				}
#else  //_LINUX
				GenifaDrawTime( pHandle, agsGS, &gr, &pCaption, -1 );
#endif // _LINUX
			}
			
		}
#ifdef _LINUX
		// lock-unlockは部品単位で行う 2000.07.05
		if(bLocked){
			GsUnlockDctx( agsGS );
		}
#endif
	}

	if( iRet == 1 ){
		RECT	rFrame,rInside;
		IPSSGetMyFrame( pHandle, &rFrame );
		IPSSGetMyRect( pHandle, &r );

		//	フリッカ中ならフリッカ描画
		// Added by langxj 2007.1.17  --->
		if ( pData->bBlinkOn && pData->nBlink > 0 && pData->bFlickerIn == FLICKER_NORMAL ){	//  フリッカフラグと番号	
#ifdef _LINUX
			TIM_IPPIOnRefresh(
#else
			IPPIOnRefresh(
#endif
				pHandle, IPPI_REFRESH_FLICKER_ON, lParam, NULL);
		}
		// Added by langxj 2007.1.17  <---

		// 重なっている部分を再描画(自分より上層にいる部品のみ描画)
		if( wParam == IPPI_REFRESH_CHANGED){	// 2000.2.11
			pData->bOverlap = 1;				// 2000.2.11
			IPSSDispAllPageRect(pHandle, &r, &rFrame, pIppDraw->lDispIndex );
			pData->bOverlap = 0;				// 2000.2.11
		}
#ifdef _LINUX
		// lock-unlockは部品単位で行う 2000.07.05
		if(bLocked){
			GsUnlockDctx( agsGS );
		}

		// 00.12.2 K.Konomi フリッカ部品で全体を描かないときはもう一度描きなおすようにする
		if(pData->nBlink > 0 && wParam == IPPI_REFRESH_DRAW && IPSSCheckMyRectClipped(pHandle,&pIppDraw->r) == 1){
			pData->bReDraw = 1;
			pData->bDisp = TRUE;
		}
#endif
	}

	// 描画情報を戻す
	/* OVERLAPの場合はクリップで書いていない場合があることを考慮 2000.11.28 */
	if ( wParam != IPPI_REFRESH_OVERLAP ){
		pData->bDisp = TRUE;
	}
	return( FALSE );
}

//////////////////////////////////////////////////////////////////////////////
/**
* DrawNormalの説明\n
*   時刻表示部品の全描画を行なう\n
*   NSV5:制御フラグのA/B接点対応
*
* @param void			*pHandle	I:部品ハンドル
* @param int			wParam		I:メッセージ番号(0:変化, 1:全体, 2:重なり)
* @param void			*lParam		I:メッセージのパラメータ((IPPI_DRAW_PARTS*))
* @param void			*pResult	O:処理結果･･･変更しない
*
* @return	BOOL	表示処理実行   : FALSE\n
*					表示処理未実行 : TURE
*
* @see	TIM_IPPIOnRefresh
*/
static BOOL DrawNormal(
	void* pHandle,	//(i)部品ハンドル
	int wParam,		//(i)メッセージ番号
	void* lParam,	//(i)メッセージのパラメータ格納エリア
	void* pResult)	//(o)結果格納エリア
{
	PPANEL_TIME_RUN		pData;
	PIPPI_DRAW_PARTS pidpDraw; 

	pidpDraw = (IPPI_DRAW_PARTS*)lParam;
	pData = (PPANEL_TIME_RUN)IPSSGetMyData( pHandle );

	// 再描画フラグクリア
	// 04.08.31 K.Konomi 全表示のとき自分の矩形がクリップと交差しているときは変化フラグは落とさない
	if(IPSSCheckMyRectClipped(pHandle,&pidpDraw->r) < 1){
		pData->bReDraw = FALSE;
	}

	// 描画許可チェック
	if ( DrawCheck( pData ) ){
		pData->bDrawInside2 = 1;		// 00.10.30 K.Konomi 全部描き直す必要あり
		return( TRUE );
	}
	//  NSV5:制御フラグＢ接対応
	if ( IPSSIsNumrDisp(&pData->numrCtrlAll) == 0 ||
		 IPSSIsCtrlFlag(&pData->numrCtrlDisp,pData->nIndirectDisp) == 0 ){
		pData->bDisp = FALSE;
		return( TRUE );
	}

	// 再描画処理
	DrawParts( pHandle,  wParam, lParam, pData );
	pData->bDrawInside2 = 0;		// 00.10.30 K.Konomi 全部描き直す必要なし

	return( FALSE );
}

//////////////////////////////////////////////////////////////////////////////
/**
* DrawChangeの説明\n
*   時刻表示部品の変化時描画を行なう\n
*   NSV5:制御フラグのA/B接点対応
*
* @param void			*pHandle	I:部品ハンドル
* @param int			wParam		I:メッセージ番号(0:変化, 1:全体, 2:重なり)
* @param void			*lParam		I:メッセージのパラメータ((IPPI_DRAW_PARTS*))
* @param void			*pResult	O:処理結果･･･変更しない
*
* @return	BOOL	表示処理実行   : FALSE\n
*					表示処理未実行 : TURE
*
* @see	TIM_IPPIOnRefresh
*/
static BOOL DrawChange(
	void* pHandle,	//(i)部品ハンドル
	int wParam,		//(i)メッセージ番号
	void* lParam,	//(i)メッセージのパラメータ格納エリア
	void* pResult)	//(o)結果格納エリア
{
	PPANEL_TIME_RUN		pData;
	RECT				rBounds, rectFrame;
	short				nChanged;
	SYSTEMTIME			stNow;
	AGSWINDOW_SYS		*agsGS;

	pData = (PPANEL_TIME_RUN)IPSSGetMyData( pHandle );

	// 再描画フラグクリア
	nChanged = pData->bReDraw;
	pData->bReDraw = FALSE;

	// 描画許可チェック
	if ( DrawCheck( pData ) ) return( TRUE );

	// 変化有りで非表示指定の場合は重なる他部品に描画要求
	//  NSV5:制御フラグＢ接対応
	if ( IPSSIsNumrDisp(&pData->numrCtrlAll) == 0 ||
		 IPSSIsCtrlFlag(&pData->numrCtrlDisp,pData->nIndirectDisp) == 0 ){
		if ( nChanged ){
			//	背景画を描画
			IPSSGetMyFrame( pHandle, &rectFrame );
			IPSSGetMyRect ( pHandle, &rBounds );
	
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
			//	自部品以外で自部品と重なっている部分を再描画
			//	（内部的にIPPI_REFRESH_OVERLAP発行）
			pData->bOverlap = 1;
			IPSSDispAllPageRect(pHandle, &rBounds, &rectFrame, 0);
			pData->bOverlap = 0;
			
			/// todo . 2009/11/06 Lock/Unlock追加
			GsUnlockDctx( agsGS );
		}
		pData->bDisp = FALSE;
		return( TRUE );
	}
	if(pData->bDrawInside2){
		// 00.10.30 K.Konomi 全部描き直す必要あり
		pData->bDrawInside2 = 0;
		nChanged = TRUE;
		pData->bDrawInside = 0;
	}
	// 時間が違えば再描画
	GetLocalTime( &stNow );
	if ( stNow.wSecond != pData->systemtimeDisp.wSecond ){
		pData->systemtimeDisp = stNow;
	}
	// 変化が無ければ再描画しない
	else if ( nChanged == FALSE ) return( TRUE );

	// クリップする
	IPSSGenifaGetAgs( pHandle, &agsGS );
	IPSSGetMyFrame( pHandle, &rectFrame );
	IPSSDispClip(pHandle,agsGS,&rectFrame);

	// 背景が無しの場合は背景から書き直す
	if ( pData->nDraw == FALSE ){
		PIPPI_DRAW_PARTS	pIppDraw; 
		pIppDraw = (IPPI_DRAW_PARTS*)lParam;
		IPSSGetMyRect ( pHandle, &rBounds );
#ifdef _LINUX		// 00.10.13 K.Konomi 背景無しの時はここでロックする
		GsLockDctx( agsGS, 1, ((IPPI_DRAW_PARTS*)lParam)->r.left, ((IPPI_DRAW_PARTS*)lParam)->r.top,
					((IPPI_DRAW_PARTS*)lParam)->r.right-((IPPI_DRAW_PARTS*)lParam)->r.left,
					((IPPI_DRAW_PARTS*)lParam)->r.bottom-((IPPI_DRAW_PARTS*)lParam)->r.top );
#endif
		IPSSDispBack( pHandle, &rBounds, &rectFrame);
		pData->bOverlap = 2;
		IPSSDispAllPageRect(pHandle, &rBounds, &rectFrame, 0);
		pData->bOverlap = 0;
		if(rectFrame.left || rectFrame.right || rectFrame.top || rectFrame.bottom){
			IPSSDispClip(pHandle,agsGS,&rectFrame);		// 00.10.28 K.Konomi Frame内では再度クリップ
		}
	}

	// 再描画処理
	DrawParts( pHandle, wParam, lParam, pData );

	return( FALSE );
}

//////////////////////////////////////////////////////////////////////////////
/**
* DrawOverlapの説明\n
*   時刻表示部品の重なり時描画を行なう\n
*   NSV5:制御フラグのA/B接点対応
*
* @param void			*pHandle	I:部品ハンドル
* @param int			wParam		I:メッセージ番号(0:変化, 1:全体, 2:重なり)
* @param void			*lParam		I:メッセージのパラメータ((IPPI_DRAW_PARTS*))
* @param void			*pResult	O:処理結果･･･変更しない
*
* @return	BOOL	表示処理実行   : FALSE\n
*					表示処理未実行 : TURE
*
* @see	TIM_IPPIOnRefresh
*/
static BOOL DrawOverlap(
	void* pHandle,	//(i)部品ハンドル
	int wParam,		//(i)メッセージ番号
	void* lParam,	//(i)メッセージのパラメータ格納エリア
	void* pResult)	//(o)結果格納エリア
{
	PPANEL_TIME_RUN		pData;
	long				*plRet = (long *)pResult;	/* NSV6:重なり描画改善 */

	pData = (PPANEL_TIME_RUN)IPSSGetMyData( pHandle );

	//	NSV6:下側部品の重なり再描画が終了した
	if ( wParam == IPPI_REFRESH_OVERLAP && pData->bOverlap == 2 ){
		if(plRet){ *plRet=RET_UNDER_DISP; }
		return TRUE;
	}
	if ( pData->bOverlap == 1 ){ return( TRUE ); }

	// 描画許可チェック
	if ( DrawCheck( pData ) ) return( TRUE );

	//  NSV5:制御フラグＢ接対応
	if ( IPSSIsNumrDisp(&pData->numrCtrlAll) == 0 ||
		 IPSSIsCtrlFlag(&pData->numrCtrlDisp,pData->nIndirectDisp) == 0 ){
		pData->bDisp = FALSE;
		return( TRUE );
	}

	// 再描画処理
	DrawParts( pHandle, wParam, lParam, pData );

	return( FALSE );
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
	PPANEL_TIME_RUN partsData = (PPANEL_TIME_RUN)IPSSGetMyData(pHandle);
	int nMsgType = 0;
	int nMsgTypeOrg = 0;
	nMsgTypeOrg = IPSSGetFlickerMessageType( pHandle );   
	nMsgType = nMsgTypeOrg | 0x80000000;

	// 指定したタイプの標準のフリッカ
	IPSSDispFlicker(pHandle,agsGS,rBounds, rIn, rectFrame,nType,partsData->nBlink);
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
	PPANEL_TIME_RUN partsData = (PPANEL_TIME_RUN)IPSSGetMyData(pHandle);

	if ( partsData->bBlinkOn == 1 ) {
		if ( IPSSGetBackColorPartsFlag(pHandle, partsData->nBlink) &&
			IPSSGetLabelColorPartsFlag( pHandle, partsData->nBlink )) {
				partsData->bFlickerIn = FLICKER_BOTHCOLOR_SPECIFICATION;
			} else if ( IPSSGetBackColorPartsFlag(pHandle, partsData->nBlink ) ) {
				partsData->bFlickerIn = FLICKER_PARTSCOLOR_SPECIFICATION;
			} else if ( IPSSGetLabelColorPartsFlag( pHandle, partsData->nBlink ) ) {
				partsData->bFlickerIn = FLICKER_LABELCOLOR_SPECIFICATION;
			} else {
				return;
			}

			push_graphics(agsGS);
			IPSSDispClip(pHandle,agsGS,rectFrame);
			DrawParts( pHandle, IPPI_REFRESH_OVERLAP, lParam, partsData );
			pop_graphics( agsGS );
			return;
	}	
	partsData->bFlickerIn = FLICKER_NORMAL;	
	push_graphics(agsGS);
	IPSSDispClip(pHandle,agsGS,rectFrame);
	DrawParts( pHandle, IPPI_REFRESH_OVERLAP, lParam, partsData );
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
	PPANEL_TIME_RUN partsData = (PPANEL_TIME_RUN)IPSSGetMyData(pHandle);

	if ( partsData->bBlinkOn == 1 ) {		
		if ( IPSSGetDispType(pHandle, partsData->nBlink) == 0) {//部品非表示
			IPSSGetMyRect( pHandle, rBounds );
			IPSSGetMyFrame( pHandle, rectFrame );
			push_graphics(agsGS);
			IPSSDispBack( pHandle, rBounds, rectFrame);
			partsData->bOverlap = 1;
			IPSSDispAllPageRect(pHandle,  rBounds, rectFrame, 0);
			partsData->bOverlap = 0;
			pop_graphics( agsGS );
			
			// todo 1. フリッカ描画は完了しているのでここでパラメータをリセットしておかないと、
			// 再帰呼び出しで無限ループに陥る。
			// 部品にフラグを追加し、非表示の場合には描画しないようにするなどの処理が必要。
			// partsData->bBlinkOn = 0;
			
		} else {	//銘板非表示
			push_graphics(agsGS);
			partsData->bFlickerIn = FLICKER_LABEL_HIDE;
			DrawParts( pHandle, IPPI_REFRESH_OVERLAP, lParam, partsData );
			partsData->bFlickerIn = FLICKER_NORMAL;
			
			pop_graphics( agsGS );
		}

		return;
	}

	partsData->bFlickerIn = FLICKER_NORMAL;  //	部品再描画フラグフラグ解除
	push_graphics(agsGS);
	IPSSDispClip(pHandle,agsGS,rectFrame);
	DrawParts( pHandle, IPPI_REFRESH_OVERLAP, lParam, partsData );
	pop_graphics( agsGS );
}

