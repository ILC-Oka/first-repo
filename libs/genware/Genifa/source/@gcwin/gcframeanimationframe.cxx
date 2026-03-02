#include <stdlib.h>
#include <string.h>
#include <gcframeanimationframe.hpp>
#include <gcscreen.hpp>
#include <gcframeanimationscreen.hpp>
#include <gcshape.hpp>
#include <gclineshape.hpp>
#include <gprivate.h>

/*
 *	<histroy>		:  	1.00	Y.Myoi	関数作成	2005/01/21
 *
 *	<summary>		:	コンストラクタ
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<description>	:	コンストラクタ
 *						オブジェクトの種類の設定を行う。
 */
GCFrameAnimationFrame::GCFrameAnimationFrame()
{
	m_pFrameAnimation=NULL;
}

/*
 *	<histroy>		:  	1.00	Y.Myoi	関数作成	2005/01/21
 *
 *	<summary>		:	デストラクタ
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<description>	:	デストラクタ
 */
GCFrameAnimationFrame::~GCFrameAnimationFrame()
{
}

#ifndef _DISABLE_POINTING_DEVICE_
/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	クライアント領域左マウスボタンプレス処理
 *
 *	<parameter>		:	(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;	:ポインティングデバイスの座標位置
 *
 *	<return>		:	FALSE:	イベント拒否
 *						TRUE:	イベント受付
 *
 *	<description>	:	オブジェクトのクライアント領域に対する左マウス
 *						ボタンプレス処理を行う。GCFrameオブジェクトでは、
 *						座標位置にあるパネルオブジェクトに対し、LButtonPress
 *						処理を行う。
 */
long GCFrameAnimationFrame::OnLButtonPress( unsigned long ulStatus, GPoint gptPoint )
{
	GCBaseWindowList *pChildList;
	GCBaseWindow* pChild;
	GRect grChild;
	GPoint gptChild;
	
	pChildList = GetChildList();

	/* リストの検索位置を初期化 */
	if( pChildList->FindLastItem() == FALSE )
		return FALSE;

	/* リストの検索処理 */
	while( pChildList->FindPrevItem( &pChild ) == TRUE ){
		grChild = pChild->GetBounds();
		if( GRPointInRect( &gptPoint, &grChild ) == FALSE ) 
			continue;

#ifndef	_DISABLE_GLAYER_
		if( GCWGetScreen()->GetLayerStatus() == TRUE ){
			long lIndex = 0;
			GCBaseWindow *pListChild = NULL;
			pChildList->Remove( pChild );

			/* リストの検索位置を初期化 */
			if( pChildList->FindFirstItem() == FALSE ){
				return FALSE;
			}

			/* リストの検索処理 */
			for( lIndex = 0; pChildList->FindNextItem( &pListChild ) == TRUE; lIndex++ ){
				if( pListChild->GetLayerID() > pChild->GetLayerID() ){
					break;
				}
			}

			pChildList->Insert( lIndex, pChild );
		}
		else{
#endif/*_DISABLE_GLAYER_*/
			// 最前面に移動(リストの最後へ移動)
			pChildList->MoveLast( pChild );
#ifndef	_DISABLE_GLAYER_
		}
#endif/*_DISABLE_GLAYER_*/
		pChild->AddRefreshRect( NULL, GW_REFRESH_BGERASE );
		if( pChild->GetEnableStatus() == TRUE ){
			/* 子オブジェクトの左上を原点として変換 */
			gptChild = gptPoint;
			GPTOffsetPoint( &gptChild, (short)(-pChild->GetXPosition()), (short)(-pChild->GetYPosition()) );

			/* プレス処理 */
			pChild->LButtonPress( ulStatus, gptChild );

			/* フォーカス設定 */
			m_pActiveChild = pChild;
				
			//GCWGetScreen()->ChangeFocus( pChild );
			if( pChild->GetFocusStatus() == 0 ){
				GCWGetScreen()->ChangeFocus( pChild );
				
			}

			/* 左マウスプレスオブジェクト */
			m_pOnLBPChild = pChild;
			return TRUE;
		}else{
			break;
		}
	}
	return FALSE;
}

#ifdef _ENABLE_MOUSEMOVE_
/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	クライアント領域左マウスボタンプレス処理
 *
 *	<parameter>		:	(i)void* pSelf;	オブジェクト
 *						(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;	:ポインティングデバイスの座標位置
 *
 *	<return>		:	FALSE:	イベント拒否
 *						TRUE:	イベント受付
 *
 *	<description>	:	オブジェクトのクライアント領域に対する左マウス
 *						ボタンプレス処理を行う。GCPanelオブジェクトでは、
 *						座標位置にある子オブジェクトに対し、LButtonPress
 *						処理を行う。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
long GCFrameAnimationFrame::OnMouseMove( long ulStatus, GPoint gptPoint )
{
	GCBaseWindow* pChild;
	GCBaseWindowList	*pChildList = NULL;
	GRect grChild;
	GPoint gptChild;

	pChildList = GetChildList();

	/* リストの検索位置を初期化 */
	if( pChildList->FindLastItem() == FALSE )
		return FALSE;

	/* リストの検索処理 */
	while( pChildList->FindPrevItem( &pChild ) ) {
		/* オブジェクトが表示中か確認 */
		if( pChild->GetVisibleStatus() == FALSE ) {
			continue;
		}
		/* ビューフレームの座標位置を取得 */
		grChild = pChild->GetBounds();
		/* 座標がオブジェクトの外周矩形内か確認 */
		if( GRPointInRect( &gptPoint, &grChild ) == FALSE ) {
			continue;
		}
		/* 子オブジェクトの左上を原点として変換 */
		gptChild = gptPoint;
		GPTOffsetPoint( &gptChild, 
						(short)( -pChild->GetXPosition() ), 
						(short)( -pChild->GetYPosition() ) ); 
		/* 子オブジェクトの左マウスボタンプレス処理実施 */
		pChild->MouseMove( ulStatus, gptChild );
		break;
	}
	return FALSE;
}
#endif /* _ENABLE_MOUSEMOVE_ */

#endif /*_DISABLE_POINTING_DEVICE_*/

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	クライアント領域再描画領域登録(内部処理関数)
 *
 *	<parameter>		:	(i)GRect *pRefreshRect;	:再描画を行う領域
 *													(クライアント座標)
 *						(i)short fErase;		:背景描画有無
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのクライアント座標での再描画領域を
 *						登録する。fEraseにより背景の再描画の有無を選択
 *						する。
 *
 *	<exception>		:	pRefreshRectがNULLの場合:(不要)
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCFrameAnimationFrame::AddDirtyRect(	GRect *pRefreshRect, 
									short fErase )
{
	GRect grRefresh;
	GPoint gptPos;
	GCBaseWindow *pParent;

	SetStyleStatus( GW_STYLE_REDRAW, TRUE );
	if( fErase != GW_REFRESH_BGNOERASE ){
		SetStyleStatus( GW_STYLE_DRAWFORCE, TRUE );
	}

	if( pRefreshRect == NULL ){
		grRefresh = GetClientRect();
	}else{
		grRefresh = *pRefreshRect;
	}

	pParent = GetParent();
	if( pParent != NULL ){
		GetPosition( &gptPos );
		GROffsetRect( &grRefresh, gptPos.nX, gptPos.nY );
		GetParent()->AddDirtyRect( &grRefresh, fErase );
	}
}

/*
 *	<summary>		:	子オブジェクトの描画処理
 *
 *	<parameter>		:	(i)void *pSelf;		:オブジェクト
 *						(i)GWDC *pDC:			;描画コンテキスト
 *
 *	<return>		:	なし
 *
 *	<description>	:	子オブジェクトの描画処理を行う。
 *						描画順番はリストの先頭から順に描画する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pDCがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 */
void GCFrameAnimationFrame::DrawChildren( GCWDC *pDC )
{
	/* プラットフォーム側ハンドル情報				*/
	HGDRAW	hDraw;
	/* アニメーション用描画バッファ側ハンドル情報	*/
	GCWDC *	pVDC = NULL;
	HGDRAW	hVDraw = NULL;
	HGVRAM	hVVram;

//	void *pvItem,*pvBackup;
	GCBaseWindow* pChild;
	GRect grBounds;
	GRect grClip;
	GRect grInceptRect;
	GCFrameAnimation* pgfaFrameAnimation;
	GBitBltSrc gbSrc;
	GBitBltDest gbDest;
	GBitBltSrc gbSrcBackup;
	GBitBltDest gbDestBackup;
	GRect grSrc;
	unsigned short usType;

	short nY,nX;
	short nXmin;
	short nYmin;
	short nXmax;
	short nYmax;
	short nWidth;
	int nPlotPosition;
	int nPlotPositionPast;
	int nScreenWidth = 0;
	int nScreenHeight = 0;
	unsigned short *pFbRGB;
	unsigned char *pFbAlpha;
	int nIsBitBlt = TRUE;
	unsigned short	usPenSize;
	unsigned char ucUseColorMask;
	GColor gcRedMask,gcGreenMask,gcBlueMask;
	short	fChangeLocale =FALSE;		/* ロケール変更あり/なし	*/

#ifdef CHECK_PARAMETER
	if (pDC == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif
	/* プラットフォーム側ハンドル情報				*/
	hDraw = pDC->GetHGDRAW();
	/* アニメーション用描画バッファ側ハンドル情報	*/
	hVVram = ((GCFrameAnimationScreen *)GCWGetScreen())->m_hVVram;

	/* アニメーション用描画バッファの幅・高さを取得	*/
	if( hVVram ){
		pVDC   = ((GCFrameAnimationScreen *)GCWGetScreen())->m_pVWDC;
		hVDraw = pVDC->GetHGDRAW();
		memcpy( ((GCFrameAnimationScreen *)GCWGetScreen())->m_pVWDC,((GCScreen *)GCWGetScreen())->m_pDC, sizeof(GCWDC) );
		((GCFrameAnimationScreen *)GCWGetScreen())->m_pVWDC->m_hDraw = hVDraw;
		nScreenWidth  = hVVram->nWidth;
		nScreenHeight = hVVram->nHeight;
	}

	/* リストの検索位置を初期化		*/
	if(!m_pChildList.FindFirstItem()) {
		return;
	}

	/* クリッピング領域を取得		*/
	GDGetClipRect(hDraw, &grClip);

	/* GPanel/GWindowからロケール変更の有り無しを取得する	*/
	usType = this->GetType();
	if(usType == GPANEL) {			/* GPanelの場合		*/
		fChangeLocale = ((GCPanel *)this)->GetLocaleChangeStatus();
	}
	else if(usType == GWINDOW) {	/* GWindowの場合	*/
		fChangeLocale = ((GCWindow *)this)->GetLocaleChangeStatus();
	}

	/* リストの検索処理				*/
	while(m_pChildList.FindNextItem(&pChild)) {

		/* 非表示ならば次のコントロール・図形へ		*/
		if(pChild->GetVisibleStatus() == FALSE) {
			continue;
		}
		pChild->GetBounds(&grBounds);

#ifndef	_DISABLE_GLAYER_
		/* コントロール・図形が存在するレイヤーが描画対象でなければ次のコントロール・図形へ	*/
		if((GCWGetScreen()->GetLayerStatus() == TRUE)  && (pDC->GetLayer() != pChild->GetLayerID())) {
			continue;		
		}
#endif/*_DISABLE_GLAYER_*/

		/* 描画領域範囲内か確認					*/
		if(GRInceptRect(&grBounds, &grClip, &grInceptRect) == FALSE) {
			continue;
		}

#ifndef	_DISABLE_GLAYER_
		if( GCWGetScreen()->GetLayerStatus() == TRUE ){
			if( GetDrawForceStatusLayer( pDC->GetLayer() ) == FALSE ){
				if( pChild->GetDrawForceStatusLayer( pDC->GetLayer() ) == FALSE &&
						pChild->GetRedrawStatusLayer( pDC->GetLayer() ) == FALSE ){
					continue;
				}
			}else{
				pChild->SetDrawForceStatusLayer( pDC->GetLayer(), TRUE );
			}
		}else{
#endif/*_DISABLE_GLAYER_*/
			if( GetStyleStatus( GW_STYLE_DRAWFORCE ) == FALSE ){
				if(pChild->GetStyleStatus( GW_STYLE_DRAWFORCE ) == FALSE &&
						pChild->GetStyleStatus( GW_STYLE_REDRAW ) == FALSE ){
					continue;
				}
			}else{
				pChild->SetStyleStatus( GW_STYLE_DRAWFORCE, TRUE );
			}
#ifndef	_DISABLE_GLAYER_
		}
#endif/*_DISABLE_GLAYER_*/

#ifdef __EVENT_DEBUG__
		GEGetSystemTime( &gsst[nWrite] );
#endif /* __EVENT_DEBUG__ */

		/* オブジェクトの左上を原点とする		*/
		pDC->OffsetOrigin((short)-pChild->GetXPosition(), (short)-pChild->GetYPosition());


		/* アニメーション情報取得			*/
		pgfaFrameAnimation = FindFrameAnimation(((GCWindow*)pChild)->GetPanel()->GetType());

		/*------------------------------------------*/
		/* 通常のコントロール・図形の場合			*/
		if(pgfaFrameAnimation == NULL) {

			/* 子オブジェクト描画	*/
			pChild->Paint(pDC);
		/*------------------------------------------*/
		/* 通常のアニメーションを使用するコントロール・図形の場合			*/
		} else if( pgfaFrameAnimation->GetAdvancedAnimationStatus() == FALSE ) {

			/* 子オブジェクト描画	*/
			pChild->Paint(pDC);
		/*------------------------------------------*/
		/* エフェクトつきコントロール･図形だが		*/
		/* サイズが描画バッファより大きい場合		*/
		} else if((pgfaFrameAnimation != NULL) &&
			((pChild->GetWidth() > nScreenWidth) || (pChild->GetHeight() > nScreenHeight))) {

			/* 子オブジェクト描画 */
			pChild->Paint(pDC);
		/*------------------------------------------*/
		/* エフェクトつきコントロール･図形の場合	*/
		} else {
			if (pVDC == NULL) {
				return;
			}
			if (hVDraw == NULL) {
				return;
			}
			/* エフェクト状態管理用変数初期化	*/
			GDMZeroClear(&gbSrc , sizeof(GBitBltSrc ));
			GDMZeroClear(&gbDest, sizeof(GBitBltDest));

			/* 外周線の幅を取得					*/
			usPenSize = 1;

			/* オブジェクト座標を取得			*/
			pChild->GetBounds(&grSrc);
			gbSrc.nX = 0;
			gbSrc.nY = 0;
			gbSrc.nWidth  = (short)(grSrc.nXmax - grSrc.nXmin + 1);
			gbSrc.nHeight = (short)(grSrc.nYmax - grSrc.nYmin + 1);

			/* 外周線の幅をパラメータに反映		*/
			ReflectPenSizeToSrcParam(&gbSrc, usPenSize);

			gbDest.geDrawMode.ucDrawingMode = GRASTER_OPERATION_COPY;
			nIsBitBlt = TRUE;

			/* 仮想VRAM内の使用する範囲を算出	*/
			nXmax = (short)min((grSrc.nXmax - grSrc.nXmin + usPenSize), (nScreenWidth  - 1));
			nYmax = (short)min((grSrc.nYmax - grSrc.nYmin + usPenSize), (nScreenHeight - 1));
			nX = nXmin = 0;
			nY = nYmin = 0;
			nWidth  = (short)(nXmax - nXmin + 1);

			/* 仮想VRAM内の使用範囲をゼロクリアする	*/
			nPlotPosition = nYmin * nScreenWidth + nXmin;
			pFbRGB   = (unsigned short *)hVVram->pcFrameBuffer;
			pFbAlpha = (unsigned char  *)hVVram->pcAlphaFrameBuffer;
			for(nY = nYmin ; nY<=nYmax; nY++) {
				GDMZeroClear(&pFbRGB  [nPlotPosition], sizeof(unsigned short) * nWidth);
				GDMZeroClear(&pFbAlpha[nPlotPosition], sizeof(unsigned char ) * nWidth);
				nPlotPosition += nScreenWidth;
			}

			/* 文字透明度有無フラグ初期化		*/
			hVDraw->ucHasTextAlpha = 0;
			hVDraw->ucHasTextShade = 0;

//#ifndef	_DISABLE_GLAYER_
//			pVDC->m_usLayer = 0xFFFF;
//#endif/*_DISABLE_GLAYER_*/

			/* プラットフォーム側のカラーマスクをアニメーション用バッファ側に反映	*/
			GDGetColorMask(hDraw , &ucUseColorMask, &gcRedMask, &gcGreenMask, &gcBlueMask);
			GDSetColorMask(hVDraw,  ucUseColorMask,  gcRedMask,  gcGreenMask,  gcBlueMask);

			/* フレームアニメーション用描画コンテキストに対して、外周線の	*/
			/* 幅分のオフセット値を設定する									*/
			pVDC->OffsetOrigin((short)-(usPenSize/2), (short)-(usPenSize/2));

			/* フレームアニメーション描画前処理 */
			if(pgfaFrameAnimation->BeforePaint(pVDC, &gbSrc, &gbDest) == FALSE) {
				nIsBitBlt = FALSE;
			}

			/* アニメーション用イメージキャッシュバッファを一旦破棄する	*/
			/* 必要があるか否かをGCFrameAnimationに問い合わせる			*/
			if(pgfaFrameAnimation->IsCacheFlush()) {
				pChild->CleanImageData();
			}

			/* 子オブジェクト描画				*/
			if(pChild->GetImageData(hVVram, gbSrc) == NULL) {	/* キャッシュチェック	*/
				GDEffectParamGet( &gbSrcBackup, &gbDestBackup );
				pChild->Paint(pVDC);							/* 描画					*/
				GDEffectParamSet( &gbSrcBackup, &gbDestBackup );
				pChild->HoldImageData(hVVram, gbSrc);			/* キャッシュトライ		*/
			}

//			pChild->GetBounds(&grDest);

			/* 論理座標系から物理座標系に変換	*/
			{
			GRect	tRect;
			tRect.nXmin = 0;
			tRect.nYmin = 0;
			tRect.nXmax = (short)(grBounds.nXmax - grBounds.nXmin);
			tRect.nYmax = (short)(grBounds.nYmax - grBounds.nYmin);
			GRMapToScreenRect(hDraw, &tRect);
			gbDest.nX      = tRect.nXmin;
			gbDest.nY      = tRect.nYmin;
			gbDest.nWidth  = (short)(tRect.nXmax-tRect.nXmin+1);
			gbDest.nHeight = (short)(tRect.nYmax-tRect.nYmin+1);
			}

			/* フレームアニメーション描画後処理	*/
			if(pgfaFrameAnimation->AfterPaint(pVDC, &gbSrc, &gbDest) == FALSE) {
				nIsBitBlt = FALSE;
			}

			/* オフセット値を元に戻す			*/
			pVDC->OffsetOrigin((short)(usPenSize/2), (short)(usPenSize/2));

			/* 文字透明度有無フラグ判定			*/
			/* 文字列描画部分のα値は最上位bitがOnになっているため、bitblt処理前にクリアしておく */
			if(hVDraw->ucHasTextAlpha != 0) {
				nPlotPosition = nPlotPositionPast = nYmin * nScreenWidth + nXmin;
				for(nY = nYmin; nY <= nYmax; nY++) {
					for(nX = nXmin; nX <= nXmax; nX++) {
						pFbAlpha[nPlotPosition] = (unsigned char)(pFbAlpha[nPlotPosition] & 0x7f);
						nPlotPosition++;
					}
					nPlotPositionPast += nScreenWidth;
					nPlotPosition = nPlotPositionPast;
				}
			}

			/* クリッピング座標値再設定			*/
			gbDest.grClip = hDraw->grClipRect;
			if((gbDest.grClip.nXmax + 1) > hDraw->hSystemVram->nWidth) {
				gbDest.grClip.nXmax = (short)(hDraw->hSystemVram->nWidth - 1);
			}
			if((gbDest.grClip.nYmax + 1) > hDraw->hSystemVram->nHeight) {
				gbDest.grClip.nYmax = (short)(hDraw->hSystemVram->nHeight - 1);
			}

			/* BitBlt処理						*/
			if(nIsBitBlt == TRUE) {
				GDBitBltTransform(hVDraw, gbSrc, hDraw, gbDest);
			}
		}

		/* オフセット原点を元に戻す				*/
		pDC->OffsetOrigin(pChild->GetXPosition(), pChild->GetYPosition());

/* 		pvBackup = pvItem; */
/* 		pvItem = pvBackup; */

#ifdef	__EVENT_DEBUG__
		GEGetSystemTime( &gest[nWrite] );
		if( ++nWrite == 500 ) nWrite = 0;
#endif/*__EVENT_DEBUG__*/
	}
}


/*
 *	<histroy>		:  	1.00	Y.Myoi	関数作成	2005/01/21
 *
 *	<summary>		:	フレームアニメーションの追加
 *
 *	<parameter>		:	(i)GCFrameAnimation *pAddFrameAnimation;	:追加するフレームアニメーション
 *
 *	<return>		:	なし
 *
 *	<description>	:	フレームアニメーションパネル内にもつフレームアニメーションリストに
 *						指定のフレームアニメーションを追加する。
 */
void GCFrameAnimationFrame::AddFrameAnimation( GCFrameAnimation* pAddFrameAnimation )
{
	GCFrameAnimation *pFrameAnimation;
	GCFrameAnimation *pNext;

#ifdef CHECK_PARAMETER
	if (pAddFrameAnimation == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif

	pFrameAnimation = GCFrameAnimationFrame::m_pFrameAnimation;
	if( pFrameAnimation == NULL ){
		GCFrameAnimationFrame::m_pFrameAnimation = pAddFrameAnimation;
		pAddFrameAnimation->SetPrevFrameAnimation( NULL );
		pAddFrameAnimation->SetNextFrameAnimation( NULL );
		return;
	}

	while( pFrameAnimation != NULL ){
		if( pFrameAnimation == pAddFrameAnimation ){
			return;
		}
		pNext = pFrameAnimation->GetNextFrameAnimation();
		if( pNext == NULL ){
			pFrameAnimation->SetNextFrameAnimation( pAddFrameAnimation );
			pAddFrameAnimation->SetPrevFrameAnimation( pFrameAnimation );
			pAddFrameAnimation->SetNextFrameAnimation( NULL );
			return;
		}
		pFrameAnimation = pNext;
	}
}

/*
 *	<histroy>		:  	1.00	Y.Myoi	関数作成	2005/01/21
 *
 *	<summary>		:	フレームアニメーションの削除
 *
 *	<parameter>		:	(i)GCFrameAnimation *pRemoveFrameAnimation;	:削除するフレームアニメーション
 *
 *	<return>		:	なし
 *
 *	<description>	:	フレームアニメーションパネル内にもつフレームアニメーションリストから
 *						指定のフレームアニメーションを削除する。
 */
void GCFrameAnimationFrame::RemoveFrameAnimation( GCFrameAnimation* pRemoveFrameAnimation )
{
	GCFrameAnimation *pFrameAnimation;
	GCFrameAnimation *pPrev,*pNext;

#ifdef CHECK_PARAMETER
	if (pRemoveFrameAnimation == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif

	pFrameAnimation = GCFrameAnimationFrame::m_pFrameAnimation;
	if( pFrameAnimation == NULL ){
		return;
	}

	if( pFrameAnimation == pRemoveFrameAnimation ){
		pNext = pFrameAnimation->GetNextFrameAnimation();
		if( pNext ){
			pNext->SetPrevFrameAnimation( NULL);
		}
		GCFrameAnimationFrame::m_pFrameAnimation = pNext;
		return;
	}

	while( pFrameAnimation != NULL ){
		pNext = pFrameAnimation->GetNextFrameAnimation();
		if( pNext == NULL ){
			return;
		}
		if( pNext == pRemoveFrameAnimation ){
			pPrev = pRemoveFrameAnimation->GetPrevFrameAnimation();
			pNext = pRemoveFrameAnimation->GetNextFrameAnimation();
			if( pNext )
			{
				pNext->SetPrevFrameAnimation( pPrev);
			}
			if( pPrev ){
				pPrev->SetNextFrameAnimation( pNext);
			}
			return;
		}
		pFrameAnimation = pNext;
	}
}

/*
 *	<histroy>		:  	1.00	Y.Myoi	関数作成	2005/01/21
 *
 *	<summary>		:	生成処理
 *
 *	<parameter>		:	(i)GBaseWindow *pParent;	:親オブジェクトへのポインタ
 *
 *	<return>		:	FALSE	:生成失敗
 *						TRUE	:生成成功
 *
 *	<description>	:	オブジェクトの生成処理を行う。
 *						GPanelオブジェクトの生成処理では、子オブジェクトの
 *						作成を行うCreateChildren()を呼び出す。
 *
 */
short GCFrameAnimationFrame::Create( GCBaseWindow *pParent )
{
	/* 親クラスのCreateを呼び出し、親クラスの処理を実施 */
	if( GCPanel::Create( pParent ) == FALSE ){
		return FALSE;
	}

	return TRUE;
}

/*
 *	<histroy>		:  	1.00	Y.Myoi	関数作成	2005/01/21
 *
 *	<summary>		:	削除処理
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトの削除処理を行う。
 *						子オブジェクトの全削除の処理を行う。
 *
 */
void GCFrameAnimationFrame::DeleteAllChildren()
{
	GCFrameAnimation *pFrameAnimation,*pNext;
	unsigned char ucType,ucPlane;

	pFrameAnimation = GCFrameAnimationFrame::m_pFrameAnimation;
	while( pFrameAnimation != NULL ){
		pNext = pFrameAnimation->GetNextFrameAnimation();
		pFrameAnimation->GetMemorySpace( &ucType, &ucPlane );
		GCWGetScreen()->SetMemorySpace( ucType, ucPlane );
		pFrameAnimation->Delete();
		GMMemoryFree( ucType, ucPlane, pFrameAnimation );
		pFrameAnimation = pNext;
	}

	GCPanel::DeleteAllChildren();
}

/*
 *	<histroy>		:  	1.00	Y.Myoi	関数作成	2005/01/21
 *
 *	<summary>		:	子オブジェクト削除処理。
 *
 *	<parameter>		:	(i)GCBaseWindow *pDeleteChild: ;削除する子オブジェクト
 *
 *	<return>		:	なし
 *
 *	<description>	:	関連付けされている子オブジェクトに対し、削除処理を
 *						実施する。子オブジェクトがなければ無処理となる。
 *
 *	<exception>		:	pDeleteChildがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCFrameAnimationFrame::DeleteChild( GCBaseWindow *pDeleteChild )
{
	unsigned short usID;
	GCFrameAnimation *pFrameAnimation;
	unsigned char ucType,ucPlane;
	GCBaseWindow *pPanel = NULL;

#ifdef CHECK_PARAMETER
	if (pDeleteChild == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif
	
	pPanel = (GCBaseWindow*)((GCWindow*)pDeleteChild)->GetPanel();
	usID = pPanel->GetType();
	pFrameAnimation = FindFrameAnimation( usID );
	if( NULL != pFrameAnimation ){
		RemoveFrameAnimation( pFrameAnimation );
		pFrameAnimation->GetMemorySpace( &ucType, &ucPlane );
		GCWGetScreen()->SetMemorySpace( ucType, ucPlane );
		pFrameAnimation->Delete();
		GMMemoryFree( ucType, ucPlane, pFrameAnimation );
	}

	GCPanel::DeleteChild( pDeleteChild );
}

/*
 *	<histroy>		:  	1.00	Y.Myoi	関数作成	2005/01/21
 *
 *	<summary>		:	タイマ処理
 *
 *	<parameter>		:	(i)unsigned short usTimerID;	:タイマID
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトに対するタイマ処理を行う。
 *
 */
void GCFrameAnimationFrame::Timer( unsigned short usTimerID )
{
#if 0
	GCFrameAnimation *pFrameAnimation;

	switch( usTimerID ){
		case GSCREEN_FA_TIMER_ID:
			pFrameAnimation = GCFrameAnimationFrame::m_pFrameAnimation;
			while( pFrameAnimation != NULL ){
				if( pFrameAnimation->GetStatus() == GFA_STATUS_RUN ){
					pFrameAnimation->Next();
				}
				pFrameAnimation = pFrameAnimation->GetNextFrameAnimation();
			}
			break;
	}
#endif
	GCPanel::Timer( usTimerID );
}

/*
 *	<histroy>		:  	1.00	Y.Myoi	関数作成	2005/01/21
 *
 *	<summary>		:	指定のIDを持つコントロール・図形のフレームアニメーションを取得
 *
 *	<parameter>		:	(i)unsigned short usID;					:再生するコントロール・図形ID
 *
 *	<return>		:	FALSE:処理失敗
 *						TRUE:処理成功
 *
 *	<description>	:	指定のIDを持つコントロール・図形のフレームアニメーションを取得する。
 *
 */
GCFrameAnimation* GCFrameAnimationFrame::FindFrameAnimation( unsigned short usID )
{
	GCFrameAnimation *pFrameAnimation;

	pFrameAnimation = GCFrameAnimationFrame::m_pFrameAnimation;
	while( pFrameAnimation != NULL ){
		if( pFrameAnimation->GetID() == usID ){
			return pFrameAnimation;
		}
		pFrameAnimation = pFrameAnimation->GetNextFrameAnimation();
	}
	return NULL;
}

