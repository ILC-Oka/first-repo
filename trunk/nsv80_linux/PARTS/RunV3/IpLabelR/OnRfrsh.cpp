// @(h) OnRefresh.cpp
/*KIMURA 2000/09/10 ベクタフォント透過処理追加 */


#include "partscommoninclude.h"
#include "StructContents.h" // todo1. 2007.02.27 [NSV700]コンテンツ機能
#include "LblStruct.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif


static BOOL DrawParts(void*,int,void*,void*);
static BOOL FlickerParts(void*,int,void*,void*);
static void DispParts( void*,int,void*,void* );

#ifdef _LINUX
/* V110_3-21 周辺枠、縁有無情報パラメータ追加 2001.06.15 */
short LBL_DispBitmap( void *pHandle, AGSWINDOW_SYS *agsGS, RECT *prBounds, void *pBmpFile, long lBmpSize, short nFrame );

//Added by langxj 2006.12.30 --->
static void FlickerReverseColor(void* pHandle,AGSWINDOW_SYS *agsGS,RECT* rBounds,RECT* rIn,RECT* rectFrame,int nType);
static void FlickerSpecifyColor(void* pHandle,void* lParam,void* pResult,AGSWINDOW_SYS *agsGS,RECT* rectFrame);
static void FlickerDisplayParts(void* pHandle,void* lParam,void* pResult,AGSWINDOW_SYS *agsGS,RECT* rBounds,RECT* rIn,RECT* rectFrame,int nType);
//Added by langxj 2006.12.30 <---

BOOL LBL_IPPIOnRefresh(
#else
BOOL IPPIOnRefresh(
#endif
			void*	pHandle,	//(i)部品ハンドル
			int		wParam,		//(i)メッセージ番号
			void*	lParam,		//(i)メッセージのパラメータ格納エリア
			void*	pResult)	//(o)結果格納エリア
{
	BOOL bFlag = 0;

	TRACE19(("LBL_IPPIOnRefresh_start:wParam=%d\n", wParam));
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

//////////////////////////////////////////////////////////////////////////////
/**
* DrawPartsの説明\n
*   ラベル部品の描画を行なう\n
*   NSV5:制御フラグのA/B接点対応\n
*
* @param void			*pHandle	I:部品ハンドル
* @param int			wParam		I:メッセージ番号(0:変化, 1:全体, 2:重なり)
* @param void			*lParam		I:メッセージのパラメータ((IPPI_DRAW_PARTS*))
* @param void			*pResult	O:処理結果･･･変更しない
*
* @return	BOOL	TRUEのみ
*
* @see LBL_IPPIOnRefresh()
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
	rect rClip;
	AGSWINDOW_SYS *agsGS = NULL;
	long *plRet = (long *)pResult;	/* NSV6:重なり描画改善 */
	PIPPI_DRAW_PARTS pidpDraw; 

	pidpDraw = (IPPI_DRAW_PARTS*)lParam;
	PRUNPARTSSTRUCT pMem = (PRUNPARTSSTRUCT)IPSSGetMyData(pHandle);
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
		return 0;

	//  NSV5:制御フラグＢ接対応
	if ( IPSSIsCtrlFlag(&pMem->numrCtrlDisp,pMem->nIndirectDisp) == 0 ){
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
		pMem->nDispAll = 1;						//  次回は全部表示 2000.11.28
		return TRUE;							//	非表示
	}

	if ( wParam == IPPI_REFRESH_CHANGED && nChanged == 0 )	//	変更箇所描画
		return TRUE;							//	変更なし
	IPSSGenifaGetAgs( pHandle, &agsGS );

	pMem->nDisp = 1;				//	表示中

	if ( wParam ==IPPI_REFRESH_CHANGED ){	//	変更箇所描画
		//	描画領域をクリップ
		rClip.Xmin = (short)((IPPI_DRAW_PARTS*)lParam)->r.left;
		rClip.Ymin = (short)((IPPI_DRAW_PARTS*)lParam)->r.top;
		rClip.Xmax = (short)((IPPI_DRAW_PARTS*)lParam)->r.right;
		rClip.Ymax = (short)((IPPI_DRAW_PARTS*)lParam)->r.bottom;
		clip_rect(agsGS, &rClip );
	}

	iRet = 1;
	if(pMem->szLibName[0]){
		IPSSSetMyExUsrData( pHandle, pMem->dwUserDataSize, pMem->pvUserData );
		iRet = IPSSCallUserDllFunc(pHandle,IPPI_DLL_REFRESH,(LPTSTR)pMem->szLibName,wParam);// Y.Tsuji 95対
	}
	if( iRet == 1 ){
		DispParts( pHandle, wParam, lParam, pResult );
	}

	pMem->nDisp = 0;				//	表示中

	/* OVERLAPの場合はクリップで書いていない場合があることを考慮 2000.11.28 */
	if ( wParam != IPPI_REFRESH_OVERLAP ){
		pMem->nDispAll = 0;
	}
#ifdef _LINUX
	// 00.12.2 K.Konomi フリッカ部品で全体を描かないときはもう一度描きなおすようにする
	if(pMem->wFlickerIndex > 0 && wParam == IPPI_REFRESH_DRAW && IPSSCheckMyRectClipped(pHandle,&((IPPI_DRAW_PARTS*)lParam)->r) == 1){
		pMem->nChanged = 1;
		pMem->nDispAll = 1;
	}
	if( agsGS != NULL ){
		//printf("AGSWINDOW FLUSH\n");
		Display* disp = agsGS->windev.get();
		//XFlush( disp );
	}
#endif
	return bFlag;
}

//////////////////////////////////////////////////////////////////////////////
/**
* FlickerPartsの説明\n
*   ラベル部品のフリッカ表示を行なう\n
*   NSV5:制御フラグのA/B接点対応
*
* @param void			*pHandle	I:部品ハンドル
* @param int			wParam		I:メッセージ番号(3:ﾌﾘｯｶON, 4:ﾌﾘｯｶOFF)
* @param void			*lParam		I:メッセージのパラメータ((IPPI_DRAW_PARTS*))
* @param void			*pResult	O:処理結果･･･変更しない
*
* @return	BOOL	TRUEのみ
*
* @see	LBL_IPPIOnRefresh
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
	RECT rBounds, rectFrame, rInside;
	AGSWINDOW_SYS *agsGS = NULL;
	int nType = 0;
	int nFlickerType = 0;

	pMem = (PRUNPARTSSTRUCT)IPSSGetMyData(pHandle);

	//  NSV5:制御フラグＢ接対応
	if ( IPSSIsCtrlFlag(&pMem->numrCtrlDisp,pMem->nIndirectDisp) == 0 ){
		return TRUE;
	}
	int iRet = 1;
	if(pMem->szLibName[0]){
		IPSSSetMyExUsrData( pHandle, pMem->dwUserDataSize, pMem->pvUserData );
		// Y.Tsuji 95対応 >>
		iRet = IPSSCallUserDllFunc(pHandle,
			(wParam==IPPI_REFRESH_FLICKER_ON)? IPPI_DLL_FLICKER_ON:IPPI_DLL_FLICKER_OFF,
			(LPTSTR)pMem->szLibName,0);
		// << Y.Tsuji 95対応
	}
	if( iRet != 1 ){
		return TRUE; 
	}
	
	IPSSGenifaGetAgs( pHandle, &agsGS );
	IPSSGetMyRect( pHandle, &rBounds );
	IPSSGetMyFrame( pHandle, &rectFrame );
	IPSSDrawBox( pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd,
							NULL, &rBounds,
							&rInside, IPSS_RECT1, -1,	-1,
							pMem->nFrameSize, -1, -1, pMem->nEdge - 1);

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
		FlickerSpecifyColor(pHandle, lParam, pResult,agsGS,&rectFrame);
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
* DispPartsの説明\n
*   ラベル部品の描画処理\n
*   NSV6:表示更新時のちらつきを改善するためOFFｽｸﾘｰﾝ処理を行うように変更\n
*
* @param void			*pHandle	I:部品ハンドル
* @param int			wParam		I:メッセージ番号(0:変化, 1:全体, 2:重なり)
* @param void			*lParam		I:メッセージのパラメータ((IPPI_DRAW_PARTS*))
* @param void			*pResult	O:処理結果･･･変更しない
*
* @return	BOOL	TRUEのみ
*
* @see DrawParts()
* @todo 1.	2007.03.30 [NSV700]コンテンツ機能
* @todo 2.	2007.05.08 [NSV700] きれいなフォント対応 フォント描画時に背景色を渡す \n
* @todo 3.	2007.12.06 [NSV701] APT07_040 ﾒｯｾｰｼﾞ表示器でﾌﾘｯｶさせると背景色が灰色になる件対応 \n
* @todo 4.  2008.09.11 [APT07-034]枠優先描画の場合前の値が一瞬表示される不具合対策(APT08-029もこの修正でOK)
* @todo 5.  2009/01/07 [NSV820] APT08-076:重なり描画処理のときは、フリッカ反転処理不要とする
* @todo 6.  2013.09.25 [APT12-008] メッセージ表示器の表示が遅い件の修正
* @todo 7.  2014.03.11 [APT13-027] メッセージ表示器に空文字が入っていると空文字の表示が行われない件の修正
*/
static void DispParts( 
			void*	pHandle,	//(i)部品ハンドル
			int		wParam,		//(i)メッセージ番号
			void*	lParam,		//(i)メッセージのパラメータ格納エリア
			void*	pResult)	//(o)結果格納エリア
{
	PRUNPARTSSTRUCT pMem = (PRUNPARTSSTRUCT)IPSSGetMyData(pHandle);

	AGSWINDOW_SYS *agsGS = NULL;
	IPSS_CAPTION pCaption;
	IPSSGenifaGetAgs( pHandle, &agsGS ); 
	short nMainColor = 0, nULColor = 0, nLRColor = 0,nEdgeColor = 0;
	RECT rInside, rectFrame;
	WORD lang = IPSSGetCurrentLanguage( pHandle );
	BOOL bLocked = FALSE;				// 00.10.30 K.Konomi Lock/unlock用
	short nBackColor = 0;				// 2001.06.11 T.Shimizu BMP背景色透明用
	short nFrame = 0;					// 2001.06.15 T.Shimizu BMP要周辺枠、縁有無情報
	RECT *pr = NULL;
	pr = &((PIPPI_DRAW_PARTS)lParam)->r;


//===========================================================================
// [NSV3 Porting] <common changes regarding border issues>
//===========================================================================
#ifndef _LINUX
	pr->right += 2;		//NSV3 porting: 10855
	pr->bottom += 2;
#endif/*_LINUX*/
	if( pMem->nDraw == 0 ){
		nMainColor = -1;
		if ( wParam ==IPPI_REFRESH_CHANGED ){	//	変更箇所描画
			RECT rBounds, rectFrame;
			IPSSGetMyRect( pHandle, &rBounds );
			IPSSGetMyFrame( pHandle, &rectFrame );
			IPSSDispClip(pHandle,agsGS,&rectFrame);
			// 00.10.13 K.Konomi 背景無しの時はここでロックする
			GsLockDctx( agsGS, 1, (short)(((IPPI_DRAW_PARTS*)lParam)->r.left), (short)(((IPPI_DRAW_PARTS*)lParam)->r.top),
					(short)(((IPPI_DRAW_PARTS*)lParam)->r.right-((IPPI_DRAW_PARTS*)lParam)->r.left),
					(short)(((IPPI_DRAW_PARTS*)lParam)->r.bottom-((IPPI_DRAW_PARTS*)lParam)->r.top) );
			bLocked = TRUE;

			IPSSDispBack( pHandle, &rBounds, &rectFrame);	// 背景を描く
			//	重なっている部分を再描画
			/// todo . 2009/11/06 補正は行わない!!!
//			rBounds.left--;
//			rBounds.top--;
//			rBounds.right++;
//			rBounds.bottom++;
			pMem->nOverlap = 2;
			IPSSDispAllPageRect(pHandle,  &rBounds, &rectFrame,0);
			pMem->nOverlap = 0;

			/// 2009/06/03 Unlockしておく
			GsUnlockDctx( agsGS );
			bLocked = FALSE;
		}
	} else {
		if( pMem->nIndirectColor )
			nMainColor = (WORD)(IPSSIsNumrDouble( &pMem->numrBkColor));
		else
			nMainColor = pMem->nBkColor;
	}

	if( pMem->nState == 1 ){
		nULColor = pMem->bLowerRightColor;
		nLRColor = pMem->bUpperLeftColor;
	}else if( pMem->nState == 0 ){
		nULColor = pMem->bUpperLeftColor;
		nLRColor = pMem->bLowerRightColor;
	}
	if( !pMem->nEdge ){
		nEdgeColor = -1;
	}else{
		nEdgeColor = pMem->bEdgeColor;
	}

	// todo 2. 2007.03.30 [NSV700] コンテンツ機能
	if (pMem->pOption) {
		int i = 0;
		WORD wData = 0;
		BOOL contentsFound = FALSE;		// APT13-027:メッセージ表示器で空文字が入っていると文字列が切り替わらない問題への対応

		//////////////////////////////////////////////////////
		// メッセージ表示機能
		if ( pMem->pOption->nMessageCompatible ) {
			// 文字列テーブル使用有（プロジェクトの文字列テーブルTxtTable.cfg参照）
			if ( pMem->pOption->nTxtTable ) {
				/// 文字列テーブル参照：状態切換アドレスから状態切換値取得
				/// todo 4. [APT07-034]データ有効フラグを確認するように修正
				if( IPSSIsNumrValid(&pMem->numrTxtState) == 0 ){
					/// 2009/06/03 Lock/UnLock漏れ
					goto END_DispParts ;	//  表示データ用 が無効のとき
				}
				IPSSIsNumrData(&pMem->numrTxtState, (void*)&wData);

				if (pMem->pOption->wTxtState) {		// 状態数あり？
					/// 状態数(wTxtState)が設定されていれば、該当する文字列番号を表示
					IPSSIsNumrData(&pMem->numrTxtState, (void*)&wData);
					if ( wData >= 0 && wData < pMem->pOption->wTxtState ) {
						// コンテンツ切換アドレスの値（コンテンツ番号）をBCD/BIN変換する
						if ( IPSSCnvIndirectBcdBin(pHandle, TYPE_CONTENTS, CNVTYPE_BCD2BIN, &wData) ) {
							// コンテンツ関連付け情報を確認する	
							for ( i=0; i < pMem->pOption->wRelationNum; i++ ) {
								// コンテンツを取得する
								// todo 6. [APT12-008] メッセージ表示器の表示が遅い件の修正
								if (pMem->pOption->ppnlRelation[i].wContents == wData) {
									contentsFound=TRUE;		// コンテンツが見つかったので、フラグを立てる。
									if(		pMem->sContentsID != pMem->pOption->ppnlRelation[i].wIndex
										||	pMem->sContentsLang != lang )
									{
										// コンテンツが異なる場合は読込みを行う。
										IPSSReleaseContents(pHandle, (void**)&pMem->pContents);
										pMem->pContents = IPSSGetContents(pHandle, PANEL_CONTENTS_STRING, PANEL_CONTENTS_PROJECT,
											pMem->pOption->ppnlRelation[i].wIndex, 0/*番号(未使用)*/, lang, pMem->pOption->wPage);

										// 新しく読み込んだコンテンツID等を保存する。
										pMem->sContentsID = pMem->pOption->ppnlRelation[i].wIndex;
										pMem->sContentsLang = lang;
									}
//									else{}	// 同じコンテンツの場合は再読み込みしない
									break;
								}
							}
						}		
					}
				} 
			// 文字列ﾃｰﾌﾞﾙ参照なし（銘板の直接指定、画面のコンテンツを参照する。）
			} else {
				// コンテンツの番号を取得
				/// todo 4. [APT07-034]データ有効フラグを確認するように修正
				if( IPSSIsNumrValid(&pMem->numrTxtState) == 0 ){
					/// 2009/06/03 Lock/UnLock漏れ
					goto END_DispParts ;	//  表示データ用 が無効のとき
				}
				IPSSIsNumrData(&pMem->numrTxtState, (void*)&wData);
				if ( wData >= 0 && wData < pMem->pOption->wTxtState ) {
					// コンテンツ切換アドレスの値（コンテンツ番号）をBCD/BIN変換する
					if ( IPSSCnvIndirectBcdBin(pHandle, TYPE_CONTENTS, CNVTYPE_BCD2BIN, &wData) ) {
						// コンテンツ関連付け情報を確認する	
						for ( i=0; i < pMem->pOption->wRelationNum; i++ ) {
							// todo 6. [APT12-008] メッセージ表示器の表示が遅い件の修正
							// コンテンツを取得する
							if (pMem->pOption->ppnlRelation[i].wContents == wData) {
								contentsFound=TRUE;		// コンテンツが見つかったので、フラグを立てる。
								if(		pMem->sContentsID != pMem->pOption->ppnlRelation[i].wIndex
									||	pMem->sContentsLang != lang )
								{
									// コンテンツが異なる場合は読込みを行う。
									IPSSReleaseContents(pHandle, (void**)&pMem->pContents);
									pMem->pContents = IPSSGetContents(pHandle, PANEL_CONTENTS_STRING, PANEL_CONTENTS_SCREEN,
										pMem->pOption->ppnlRelation[i].wIndex, 0/*番号(未使用)*/, lang, pMem->pOption->wPage);

									// 新しく読み込んだコンテンツID等を保存する。
									pMem->sContentsID = pMem->pOption->ppnlRelation[i].wIndex;
									pMem->sContentsLang = lang;
								}
//								else{}	// 同じコンテンツの場合は再読み込みしない
								break;
							}
						}
					}		
				}
			}

			// todo 6. [APT12-008] メッセージ表示器の表示が遅い件の修正
			// 状態数を超えていた場合はコンテンツ情報を初期化
			// todo 7.  [APT13-027] メッセージ表示器に空文字が入っていると空文字の表示が行われない件の修正
			// 空文字の場合もコンテンツ情報を初期化
			if( (wData < 0) || (wData >= pMem->pOption->wTxtState) || (contentsFound == FALSE)){
				IPSSReleaseContents( pHandle, ( void** )&pMem->pContents );
				pMem->sContentsID = -1;
				pMem->sContentsLang = -1;
			}

			// 背景色の取得
			for ( i=0; i<pMem->pOption->wBackColorNum; i++ ) {
				if ( wData == pMem->pOption->ppnlBackColor[i].wContents ) {
					nMainColor = pMem->pOption->ppnlBackColor[i].wBackColor;
					break;
				}
			}

			// フォント情報の取得
			for ( i=0; i<pMem->pOption->wFontNum; i++ ) {
				// 不具合21修正 2007.05.17 -->
				if ( wData == pMem->pOption->ppnlCaption[i].wContents &&
					 lang ==  pMem->pOption->ppnlCaption[i].wLang ) {
				// 不具合21修正 2007.05.17 <--
					pMem->pCaption[lang].nCaptionAttrH = pMem->pOption->ppnlCaption[i].nCaptionAttrH;
					pMem->pCaption[lang].nCaptionAttrV = pMem->pOption->ppnlCaption[i].nCaptionAttrV;
					pMem->pCaption[lang].nCaptionOfstH = pMem->pOption->ppnlCaption[i].nCaptionOfstH;
					pMem->pCaption[lang].nCaptionOfstV = pMem->pOption->ppnlCaption[i].nCaptionOfstV;
					pMem->pCaption[lang].font.bFontColor = pMem->pOption->ppnlCaption[i].font.bFontColor;
					pMem->pCaption[lang].font.nFontPoint = pMem->pOption->ppnlCaption[i].font.nFontPoint;
					pMem->pCaption[lang].font.wFontStyle = pMem->pOption->ppnlCaption[i].font.wFontStyle;

					 if (pMem->pOption->ppnlCaption[i].font.wIndex >= sizeof( font_index ) / sizeof( font_index[0] ) ){
						_stprintf(pMem->pCaption[lang].font.szFontName, ("Standard"));
					} else {
						_stprintf(pMem->pCaption[lang].font.szFontName, font_index[pMem->pOption->ppnlCaption[i].font.wIndex].szFontName );
					}				
					break;

				}else{
					// 2007.06.25 見つからなかった場合にフォント情報(Default)をセットしておく
					pMem->pCaption[lang].nCaptionAttrH = 1;
					pMem->pCaption[lang].nCaptionAttrV = 0;
					pMem->pCaption[lang].nCaptionOfstH = 0;
					pMem->pCaption[lang].nCaptionOfstV = 0;
					pMem->pCaption[lang].font.bFontColor = 0;
					pMem->pCaption[lang].font.nFontPoint = static_cast<short>( 0x8101 );
					pMem->pCaption[lang].font.wFontStyle = 0;
					_stprintf(pMem->pCaption[lang].font.szFontName, ("Standard"));
				}
			}
		} else {
			// 不具合46修正 2007.05.12 -->
			if ( pMem->pOption->nTxtTable ) {
				//テキスト切換間接指定アドレスを間接指定する
				
				if ( IPSSIsWordAddressNum( &pMem->pOption->addrTxtChange ) ) {
					IPSSIsNumrData(&pMem->numrTxtChange, &pMem->pOption->wTxtIndex);
					IPSSReleaseContents(pHandle, (void**)&pMem->pContents);
					pMem->pContents = IPSSGetContents(pHandle, PANEL_CONTENTS_STRING, PANEL_CONTENTS_PROJECT, 
						pMem->pOption->wTxtIndex, 0/*番号(未使用)*/, lang, pMem->pOption->wPage );
				} else if ( pMem->pOption->nSetTxtTable ) {
					IPSSReleaseContents(pHandle, (void**)&pMem->pContents);
					pMem->pContents = IPSSGetContents(pHandle, PANEL_CONTENTS_STRING, PANEL_CONTENTS_PROJECT, 
						pMem->pOption->wTxtIndex, 0/*番号(未使用)*/, lang, pMem->pOption->wPage );
				} else {
					IPSSReleaseContents(pHandle, (void**)&pMem->pContents);
					pMem->pContents = IPSSGetContents(pHandle, PANEL_CONTENTS_STRING, PANEL_CONTENTS_PROJECT, 
						pMem->pOption->wTxtIndex, 0/*番号(未使用)*/, lang, pMem->pOption->wPage );
			}
		}
			// 不具合46修正 2007.05.12 <--
		}

		if (  pMem->pOption->nTxtTable || pMem->pOption->nMessageCompatible ) {
			free(pMem->pCaption[lang].pszCaption);
			pMem->pCaption[lang].pszCaption = NULL;

			int nSize = 1;
			if ( pMem->pContents ) {
				nSize += (int)_tcslen(pMem->pContents);
			}

			pMem->pCaption[lang].pszCaption = (_TCHAR*)malloc(nSize*sizeof(TCHAR));
			if ( pMem->pCaption[lang].pszCaption == NULL ) {
				/// 2009/06/03 Lock/UnLock漏れ
				goto END_DispParts ;
			}

			memset(pMem->pCaption[lang].pszCaption, 0x00, nSize*sizeof(TCHAR));

			if ( pMem->pContents ) {
				_tcscpy(pMem->pCaption[lang].pszCaption, pMem->pContents);
				pMem->pCaption[lang].nStrlen = (int)_tcslen(pMem->pContents);
			} else {
				_stprintf(pMem->pCaption[lang].pszCaption, (""));
				pMem->pCaption[lang].nStrlen = 0;
			}
		}
	}

	// フリッカ時背景色の設定
	if( pMem->wFlickerIndex > 0 ){
		if (pMem->bFlickerIn != FLICKER_PARTSCOLOR_SPECIFICATION &&
			pMem->bFlickerIn != FLICKER_BOTHCOLOR_SPECIFICATION) {
			if (pMem->bFlickerIn == FLICKER_PARTS_HIDE) {
				/// 2009/06/03 Lock/UnLock漏れ
				goto END_DispParts ;
			}else{
				// フリッカ時指定色から戻すため部品の背景色を渡す。
				if( pMem->nDraw ){
					// 2007.09.15 背景間接指定の場合を考慮
					if( pMem->nIndirectColor ){
						nMainColor = (WORD)(IPSSIsNumrDouble( &pMem->numrBkColor));
					}else{
						/*todo 3. APT07-040不具合対応 色設定済みでない場合にのみ設定する*/
						if (-1 == nMainColor) {
							nMainColor = pMem->nBkColor;
						}
					}
				}else{
					nMainColor = -1;	
				}
			}
		} else { // bFlickerIn == FLICKER_PARTSCOLOR_SPECIFICATION || bFlickerIn == FLICKER_BOTHCOLOR_SPECIFICATION ;
			//背景色を指定色にする
			nMainColor = IPSSGetFlickerColor(pHandle, pMem->wFlickerIndex);
		}
	}

	if( pMem->bFlickerIn == FLICKER_LABEL_HIDE ){
		IPSSGetMyFrame( pHandle, &rectFrame );
		IPSSDispClip( pHandle,agsGS, &rectFrame );
	}

#ifdef _LINUX
	// lock-unlockは部品単位で行う 2000.07.05
	/* NSV6:表示更新時はOFFｽｸﾘｰﾝ処理を行う */
	if(pMem->nDraw && (wParam==IPPI_REFRESH_CHANGED) ){
		if( pMem->nDrawInside && (pMem->nDispAll==0) ){
			IPSSDrawBox( pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd,
						NULL, pr, &rInside, (short)(IPSS_RECT1 | IPSS_INSIDE_ONLY),
						nMainColor, -1, pMem->nFrameSize, nULColor, nLRColor, nEdgeColor);
			GsLockDctx( agsGS, 1, (short)rInside.left, (short)rInside.top, (short)(rInside.right-rInside.left+1), (short)(rInside.bottom-rInside.top+1) );
		}else{
			GsLockDctx( agsGS, 1, (short)pr->left, (short)pr->top, (short)(pr->right-pr->left), (short)(pr->bottom-pr->top) );
		}
		bLocked = TRUE;
	}
	else if(pMem->nDraw || (pMem->nDraw==0 && wParam==IPPI_REFRESH_OVERLAP)){	// 00.10.30 K.Konomi条件追加
		GsLockDctx( agsGS, 0, (short)pr->left, (short)pr->top, (short)(pr->right-pr->left), (short)(pr->bottom-pr->top) );
		bLocked = TRUE;
	}
#endif

	/* モニタ値変更のみの場合は枠内側のみ再描画 2000.07.07 */
	if ( wParam ==IPPI_REFRESH_CHANGED && pMem->nDraw && pMem->nDrawInside &&
		 pMem->nDispAll==0 ){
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

	// 銘板文字列の描画処理
	if (pMem->bFlickerIn != FLICKER_LABEL_HIDE) {
		if( pMem->wFileType[lang] != 2 ){
			if( pMem->wExtType[lang] == 0 ){
				pCaption.nCaptionAttrH = pMem->pCaption[lang].nCaptionAttrH;
				pCaption.nCaptionOfstH = pMem->pCaption[lang].nCaptionOfstH;
				pCaption.nCaptionAttrV = pMem->pCaption[lang].nCaptionAttrV;
				pCaption.nCaptionOfstV = pMem->pCaption[lang].nCaptionOfstV;
				memcpy( &pCaption.font, &pMem->pCaption[lang].font, sizeof(IPSS_FONT));
				
				// 文字色間接指定
				if( pMem->nIndirectStrColor ){
					pCaption.font.bFontColor = (BYTE)(IPSSIsNumrDouble( &pMem->numrStrColor));
				}
				// フリッカ時の文字色
				if ( pMem->bFlickerIn == FLICKER_LABELCOLOR_SPECIFICATION ||
					pMem->bFlickerIn == FLICKER_BOTHCOLOR_SPECIFICATION) {
					pCaption.font.bFontColor = (BYTE)IPSSGetLabelFlickerColor(pHandle, pMem->wFlickerIndex);
				}
				// ラスタフォントの場合
				if( pMem->nIndirectString && (pMem->pCaption[lang].font.nFontPoint & 0x8000)) {	// 00.11.28 K.Konomi 間接指定はラスタのみ
					if ( pMem->bFlickerIn == FLICKER_LABELCOLOR_SPECIFICATION ||
						pMem->bFlickerIn == FLICKER_BOTHCOLOR_SPECIFICATION) {
						pCaption.font.bFontColor = (BYTE)IPSSGetLabelFlickerColor(pHandle, pMem->wFlickerIndex);
					}
					// todo 2.
					IPSSDrawCaptionEx( pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd,	agsGS,
						&rInside, &pCaption, pMem->pszDisp[lang], &pMem->nFontNum[lang], nMainColor );
					// 2005.03.26 [WinRun] Windowsフォント ビットマップ表示
				} else{
					if ( pMem->nBmpData && !(pMem->pCaption[lang].font.nFontPoint & 0x8000) ){
						TRACE0(("<<<<< BitMap Disp >>>>>\n"));
						
						/* Ver4 Windowsフォント表示時の文字／背景色表示 2003.01.21 */
						Set2Color( agsGS, pCaption.font.bFontColor, nMainColor );
						
						/* Windowsフォント透過処理 */
						if( (pMem->nDraw == 0) || (nMainColor == -1) ){
							nBackColor = pMem->nBkColor;
							Set2Color( agsGS, pCaption.font.bFontColor, nBackColor );
							if ( (short)nBackColor == (short)pCaption.font.bFontColor ){
								if ( nBackColor >= 253 ) nBackColor = 0;
								else					 nBackColor += 1;
							}
							SetTrans(agsGS, nBackColor);/*BMP転送の透過処理を有効にする*/
						}
						/* V110_3-21 周辺枠、縁の有無情報追加 2001.06.15 T.Shimizu↓ */
						if ( pMem->nFrameSize ) nFrame |= 0x0001;
						if ( pMem->nEdge )      nFrame |= 0x0002;
						LBL_DispBitmap( pHandle, agsGS, &rInside, pMem->pTTBitmap[lang], pMem->lSize, nFrame );
						/* Windowsフォント透過処理 */
						if( (pMem->nDraw == 0) || (nMainColor == -1) ){
							ResetTrans(agsGS);/*BMP転送の透過処理を無効にする*/
						}
					}else{
						// todo 2.
						IPSSDrawCaptionEx( pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd,	agsGS,
							&rInside, &pCaption, pMem->pCaption[lang].pszCaption ,&pMem->nFontNum[lang], nMainColor );
					}
				}
			}else{
				rect r;
				char szDispFile[257];
				
				r.Xmin = (short)rInside.left;
				r.Ymin = (short)rInside.top;
				r.Xmax = (short)rInside.right;
				r.Ymax = (short)rInside.bottom;
				if ( pMem->pszDisp[lang] != NULL ){
#ifdef _WIN32_WCE
					RECT RClip;
					GetClipBox( agsGS->hGenifaDC, &RClip );
					clip_rect(agsGS, &r);
#endif
#ifdef _UNICODE
					if( pMem->nTransparent ){
						WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, pMem->pszDisp[lang],
							-1, szDispFile, 256, NULL, NULL);
						GetBitMapFileVir2Transparent( agsGS,szDispFile,&r,RGB(pMem->byRGB[0],pMem->byRGB[1],pMem->byRGB[2] ));
					}else{
						GetBitMapFileVir2_unicode( agsGS, pMem->pszDisp[lang], &r );
					}
#else
					if( pMem->nTransparent ){
						GetBitMapFileVir2Transparent( agsGS,pMem->pszDisp[lang],&r,RGB(pMem->byRGB[0],pMem->byRGB[1],pMem->byRGB[2] ));
					}else{
						GetBitMapFileVir2( agsGS, pMem->pszDisp[lang], &r );
					}
#endif
#ifdef _WIN32_WCE
					r.Xmin = (short)RClip.left;
					r.Ymin = (short)RClip.top;
					r.Xmax = (short)RClip.right;
					r.Ymax = (short)RClip.bottom;
					clip_rect(agsGS, &r);
#endif
				}
			}
		}
#ifndef _WIN32_WCE
#ifndef _LINUX
		else{
			if( wParam == IPPI_REFRESH_CHANGED )
				ShellExecute( ((IPPI_DRAW_PARTS*)lParam)->hWnd, TEXT("open"),pMem->pszDisp[lang], NULL, NULL, SW_SHOW ); 
		}
#endif /* _LINUX */
#endif /* _WIN32_WCE */
	}

	/// todo 5. APT08-076対策 重なり描画処理のときは、フリッカ処理実施させない
	if( wParam != IPPI_REFRESH_OVERLAP ) {
		if( (pMem->bFlickerIn == FLICKER_NORMAL) && (pMem->nBlink == 1)){
			FlickerParts(pHandle, IPPI_REFRESH_FLICKER_ON, lParam, pResult );
		}
	}
	
	/* NSV6:上側に重なった部品の描画が表示更新時にちらつかないように処理位置移動 */
	if( wParam == IPPI_REFRESH_CHANGED ){
		RECT rBounds, rectFrame;
		IPSSGetMyRect( pHandle, &rBounds );
		IPSSGetMyFrame( pHandle, &rectFrame );
		pMem->nOverlap = 1;
		IPSSDispAllPageRect(pHandle,  &rBounds,&rectFrame,((IPPI_DRAW_PARTS*)lParam)->lDispIndex);
		pMem->nOverlap = 0;
	}
	
/// 2009/06/03 Lock/UnLock漏れ
END_DispParts :
#ifdef _LINUX
	// lock-unlockは部品単位で行う 2000.07.05
	if(bLocked){
		GsUnlockDctx( agsGS );
	}
#endif
	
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
	
	/// フリッカ実行時描画処理（部品非表示にする）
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
			// 2007.09.07 塗りつぶし無しの場合再描画する。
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
	/// 表示用描画処理
	partsData->bFlickerIn = FLICKER_NORMAL;  //	部品再描画フラグフラグ解除
	push_graphics(agsGS);
	IPSSDispClip(pHandle,agsGS,rectFrame);
	DrawParts( pHandle, IPPI_REFRESH_OVERLAP, lParam, pResult );
	pop_graphics( agsGS );
}
