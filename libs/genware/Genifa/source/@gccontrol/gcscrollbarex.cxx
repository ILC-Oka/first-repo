#include "gcscrollbarex.hpp"
#include "gcscreen.hpp"

/*
 *	<summary>		:	コンストラクタ。
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<description>	:	コンストラクタ
 *						オブジェクトの種類の設定およびスクロールバー
 *						コントロールの各メンバ変数の初期化を行う。
 *
 *	<histroy>		:	1.00					関数作成
 *						'05.07.22	K. Hara		メンバ変数m_gcOutLineColorを NO_DRAW_COLOR で初期化
 *
 */
GCScrollBarEx::GCScrollBarEx()
{
	m_ucDirection = GSBAR_VERTICAL;
#ifndef __GDELETE_PROP_DESIGN__
	m_ucDisplay = GSBAR_DISP_NORMAL;

	m_usPrevBtnOnImgID = 0;
	m_usPrevBtnOffImgID = 0;
	m_usNextBtnOnImgID = 0;
	m_usNextBtnOffImgID = 0;
#endif//__GDELETE_PROP_DESIGN__

	m_ulPageSize = 1;

	m_gcBackGroundColor = 0;
	m_gcScrollArrowColor = 0;
	m_gcOutLineColor = NO_DRAW_COLOR;

}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	デストラクタ。
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<description>	:	デストラクタ
 */
GCScrollBarEx::~GCScrollBarEx()
{

}

#ifndef _DISABLE_POINTING_DEVICE_
/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	クライアント領域左マウスボタンプレス処理
 *
 *	<parameter>		:	(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;	
 *									:ポインティングデバイスの座標位置
 *
 *	<return>		:	FALSE:	イベント拒否
 *						TRUE:	イベント受付
 *
 *	<description>	:	GCScrollBarExオブジェクトのクライアント領域に対する
 *						左マウスボタンプレス処理を行う。
 *						プレス位置に応じて親部品に対してコールバック処理
 *						を要求する。
 */
long GCScrollBarEx::OnLButtonPress(	unsigned long ulStatus, 
								GPoint gptPoint )
{
	m_ucPressParts = GetPart( &gptPoint );
	switch( m_ucPressParts ){
		case GSBAR_PART_PREV:	/* ボタン1押下 */
			if( m_lPos > m_lMin ){
				m_lPos--;
			}
			CallBackMessage( GM_CB_ONSCROLL, m_ucPressParts, m_lPos );
			break;
		case GSBAR_PART_NEXT:	/* ボタン2押下 */

			if( m_lPos < (long)( m_lMax - m_ulPageSize + 1) ){
				m_lPos++;
			}
			CallBackMessage( GM_CB_ONSCROLL, m_ucPressParts, m_lPos );
			break;
		case GSBAR_PART_P_UP:	/* 1ページUP */
			if( m_lPos > m_lMin ){
				m_lPos -= m_ulPageSize;
				if( m_lPos < m_lMin ){
					m_lPos = m_lMin;
				}
			}
			CallBackMessage( GM_CB_ONSCROLL, m_ucPressParts, m_lPos );
			break;
		case GSBAR_PART_P_DOWN:	/* 1ページDOWN */
			if( m_lPos < (long)( m_lMax - m_ulPageSize + 1) ){
				m_lPos += m_ulPageSize;
				if( m_lPos > (long)( m_lMax - m_ulPageSize + 1) ){
					m_lPos = (long)( m_lMax - m_ulPageSize + 1);
				}
			}
			CallBackMessage( GM_CB_ONSCROLL, m_ucPressParts, m_lPos );
			break;
		case GSBAR_PART_BAR:	/* バー */
			break;
		case GSBAR_PART_NOTHING:
			break;
		default:
			CallBackMessage( GM_CB_ONSCROLL, m_ucPressParts, m_lPos );
			break;
	}
	

	if( m_ucPressParts != GSBAR_PART_NOTHING ){
		AddRefreshRect( NULL, GW_REFRESH_BGNOERASE );
	}

	GCControl::OnLButtonPress( ulStatus, gptPoint );
	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	クライアント領域左マウスボタンリリース処理
 *
 *	<parameter>		:	(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;	:ポインティングデバイスの座標位置
 *
 *	<return>		:	なし
 *
 *	<description>	:	GCScrollBarExオブジェクトのクライアント領域に対する
 *						左マウスボタンリリース処理を行う。
 */
void GCScrollBarEx::OnLButtonRelease(	unsigned long ulStatus, 
									GPoint gptPoint )
{
	/* バーをドラッグ中か確認 */
	if( m_ucPressParts == GSBAR_PART_BAR ){
		/* ドラッグ中 */

		/* スクロールバーの方向を確認 */
		if( m_ucDirection == GSBAR_HORIZONTAL ){
			/* 水平方向 */
			DragMoveScrollBar( gptPoint.nX );
		}else{
			/* 垂直方向（不正な値の場合は垂直として描画） */
			DragMoveScrollBar( gptPoint.nY );
		}
	}

	if( m_ucPressParts != GSBAR_PART_NOTHING ){
		AddRefreshRect( NULL, GW_REFRESH_BGNOERASE );
	}

	m_ucPressParts = GSBAR_PART_NOTHING;

	GCControl::OnLButtonRelease( ulStatus, gptPoint );
}
#endif /*_DISABLE_POINTING_DEVICE_*/

/*
 *	<summary>		:	クライアント領域描画処理
 *
 *	<parameter>		:	(i)GCWDC *pDC:	;描画コンテキスト
 *
 *	<return>		:	なし
 *
 *	<description>	:	GCScrollBarExオブジェクトのクライアント領域の描画処理
 *						を行う。
 *
 *	<exception>		:	pDCがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *
 *	<histroy>		:	1.00					関数作成
 *						'05.07.22	K. Hara		スクロールバーの外周線色にm_gcOutLineColor
 *												を使用するように修正
 *
 */
void GCScrollBarEx::DrawControl( GCWDC *pDC )
{
	GRect grClient;				/* 描画ハンドル取出 	*/
	GRect grInside;				/* 立体枠を除いた矩形	*/
	GRect grPrevButton;			/* 前行ボタン			*/
	GRect grNextButton;			/* 次行ボタン			*/
	GRect grBar;				/* バー					*/
#ifndef __GDELETE_PROP_BORDER__
	GBorder gbScroll;			/* 立体枠情報			*/
#endif//__GDELETE_PROP_BORDER__
	short fStatus;				/* 状態					*/
	unsigned short usImageID;	/* イメージリソースID	*/
	unsigned char ucMarkType;	/* 矢印のタイプ			*/
	HGDRAW hDraw;				/* 描画ハンドル			*/

#ifdef CHECK_PARAMETER
	if (pDC == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif

	/* 描画ハンドル取出 */
	hDraw = pDC->GetHGDRAW();

	/* クライアント領域取得 */
	grClient = GetClientRect();

	/* スクロールボタン、バーのエリア取得 */
	GetScrollPartsRect( &grClient, &grPrevButton, &grNextButton, &grBar );

#ifndef __GDELETE_PROP_BORDER__
	/* 立体枠作成 */
/* 色空間 */
#ifndef	_DISABLE_GLAYER_
	gbScroll = *GRCLoadBorder( GCWGetScreen()->GetID(), GCBaseWindow::m_usLayerID, m_usBorderID );
#else
	gbScroll = *GRCLoadBorder( 1, 1, m_usBorderID );
#endif/*_DISABLE_GLAYER_*/
/* 色空間 */
	// 2004.08.03 mod by ILC GEN2ALL-34 >>
	// 立体枠の幅を固定しないよう修正
	// gbScroll.nSize = 3;
	// 2004.08.03 mod by ILC GEN2ALL-34 <<
#endif//__GDELETE_PROP_BORDER__

	/* 背景描画 */
	GDSetPenSize( hDraw, 1, 1 );
	GDSetPenColor( hDraw, m_gcOutLineColor );
	GDSetPenDash( hDraw, 0 );
	GDSetFillAttribute( hDraw, FILL_BACK_COLOR, NO_DRAW_COLOR, m_gcBackGroundColor );
	GDDrawRect( hDraw, &grClient );


	/* スクロールボタン描画 */
	/* 前行ボタン */
	fStatus = ( m_ucPressParts == GSBAR_PART_PREV ) ? (short)TRUE: (short)FALSE;
#ifndef __GDELETE_PROP_BORDER__
	GDDrawRectBorder( hDraw, &grPrevButton, &grInside, &gbScroll, fStatus );
#else//__GDELETE_PROP_BORDER__
	grInside = grPrevButton;
#endif//__GDELETE_PROP_BORDER__
	GDSetPenColor( hDraw, NO_DRAW_COLOR );
	GDSetFillAttribute( hDraw, FILL_BACK_COLOR, NO_DRAW_COLOR, m_gcScrollButtonColor );
	GDDrawRect( hDraw, &grInside );
	/* 画像表示 */
#ifndef __GDELETE_PROP_DESIGN__
	if( m_ucDisplay == GSBAR_DISP_IMAGE ){
		usImageID = ( fStatus == (short)TRUE ) ? m_usPrevBtnOnImgID: m_usPrevBtnOffImgID;
		
		GDDrawImageResource( hDraw, usImageID, 
								grInside.nXmin, grInside.nYmin, 
								(short)(grInside.nXmax - grInside.nXmin + 1), 
								(short)(grInside.nYmax - grInside.nYmin + 1));
	}else{
#endif//__GDELETE_PROP_DESIGN__
		/* 矢印描画 */
		ucMarkType = (unsigned char)(( m_ucDirection == GSBAR_HORIZONTAL ) ? GSBAR_ARROW_LEFT : GSBAR_ARROW_UP);
		DrawArrowMark( pDC, ucMarkType, &grInside );
#ifndef __GDELETE_PROP_DESIGN__
	}
#endif//__GDELETE_PROP_DESIGN__


	/* 次行ボタン */
	fStatus = ( m_ucPressParts == GSBAR_PART_NEXT ) ? (short)TRUE: (short)FALSE;
#ifndef __GDELETE_PROP_BORDER__
	GDDrawRectBorder( hDraw, &grNextButton, &grInside, &gbScroll, fStatus );
#else//__GDELETE_PROP_BORDER__
	grInside = grNextButton;
#endif//__GDELETE_PROP_BORDER__
	GDSetPenColor( hDraw, NO_DRAW_COLOR );
	GDSetFillAttribute( hDraw, FILL_BACK_COLOR, NO_DRAW_COLOR, m_gcScrollButtonColor );
	GDDrawRect( hDraw, &grInside );
#ifndef __GDELETE_PROP_DESIGN__
	if( m_ucDisplay == GSBAR_DISP_IMAGE ){
		/* 画像表示 */
		usImageID = ( fStatus == (short)TRUE ) ? m_usNextBtnOnImgID: m_usNextBtnOffImgID;
		
		GDDrawImageResource( hDraw, usImageID, 
								grInside.nXmin, grInside.nYmin, 
								(short)(grInside.nXmax - grInside.nXmin + 1), 
								(short)(grInside.nYmax - grInside.nYmin + 1));
	}else{
#endif//__GDELETE_PROP_DESIGN__
		/* 矢印描画 */
		ucMarkType = (unsigned char)(( m_ucDirection == GSBAR_HORIZONTAL ) ? GSBAR_ARROW_RIGHT : GSBAR_ARROW_DOWN);
		DrawArrowMark( pDC, ucMarkType, &grInside );
#ifndef __GDELETE_PROP_DESIGN__
	}
#endif//__GDELETE_PROP_DESIGN__

	/* スクロールバー描画 */
#ifndef __GDELETE_PROP_BORDER__
	GDDrawRectBorder( hDraw, &grBar, &grInside, &gbScroll, FALSE );
#else//__GDELETE_PROP_BORDER__
	grInside = grBar;
#endif//__GDELETE_PROP_BORDER__
	GDSetPenColor( hDraw, NO_DRAW_COLOR );
	GDSetFillAttribute( hDraw, FILL_BACK_COLOR, NO_DRAW_COLOR, m_gcScrollBarColor );
	GDDrawRect( hDraw, &grInside );

}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	背景色設定
 *
 *	<parameter>		:	(i)GColor gcColor;	:背景色の色コード
 *
 *	<return>		:	なし
 *
 *	<description>	:	背景色を設定する。
 *						設定後、コントロールの領域を再描画領域として登
 *						録する。
 */
void GCScrollBarEx::SetBackGroundColor( GColor gcColor )
{
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( m_gcBackGroundColor == gcColor ){
		return;
	}
#endif
	m_gcBackGroundColor = gcColor;

	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, GW_REFRESH_BGNOERASE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	背景色取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	色コード
 *
 *	<description>	:	背景色を取得する。
 */
GColor GCScrollBarEx::GetBackGroundColor()
{
	return m_gcBackGroundColor;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロール矢印色設定
 *
 *	<parameter>		:	(i)GColor gcColor;	:スクロール矢印色の色コード
 *
 *	<return>		:	なし
 *
 *	<description>	:	スクロール矢印色を設定する。
 *						設定後、コントロールの領域を再描画領域として登
 *						録する。
 */
void GCScrollBarEx::SetScrollArrowColor( GColor gcColor )
{
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( m_gcScrollArrowColor == gcColor ){
		return;
	}
#endif
	m_gcScrollArrowColor = gcColor;

	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, GW_REFRESH_BGNOERASE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロール矢印色取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	色コード
 *
 *	<description>	:	スクロール矢印色を取得する。
 */
GColor GCScrollBarEx::GetScrollArrowColor()
{
	return m_gcScrollArrowColor;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	ページサイズ設定
 *
 *	<parameter>		:	(i)unsigned long ulPageSize	:ページサイズ
 *
 *	<return>		:	なし
 *
 *	<description>	:	ページサイズを設定する。
 *						設定後、コントロールの領域を再描画領域として登
 *						録する。
 */
void GCScrollBarEx::SetPageSize( unsigned long ulPageSize )
{
// 2005.02.07 Pageサイズ設定で絶えずリフレッシュされる不具合対応 >>
//	unsigned long ulRange = m_lMax - m_lMin + 1;
// 2005.02.07 Pageサイズ設定で絶えずリフレッシュされる不具合対応 <<
	
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( m_ulPageSize == ulPageSize ){
		return;
	}
#endif

// 2005.02.07 Pageサイズ設定で絶えずリフレッシュされる不具合対応 >>
//	m_ulPageSize = min( ulPageSize, ulRange );
	m_ulPageSize = ulPageSize;
// 2005.02.07 Pageサイズ設定で絶えずリフレッシュされる不具合対応 <<

	SetScrollPosition( m_lPos );

	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, GW_REFRESH_BGNOERASE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	ページサイズ取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	ページサイズ
 *
 *	<description>	:	ページサイズを取得する。
 */
unsigned long GCScrollBarEx::GetPageSize()
{
	return m_ulPageSize;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	指定座標のパート取得
 *
 *	<parameter>		:	(i)GPoint *pPoint;			:座標
 *
 *	<return>		:	GSBAR_PART_PREV		:前ボタン位置
 *						GSBAR_PART_NEXT		:次ボタン位置
 *						GSBAR_PART_BAR		:バー位置
 *						GSBAR_PART_P_UP		:バー前の背景位置
 *						GSBAR_PART_P_DOWN	:バー後の背景位置
 *						GSBAR_PART_NOTHING	:該当なし
 *
 *	<description>	:	指定座標にあるスクロールバーの構成要素を返す。
 *
 *	<exception>		:	pPointがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:0
 */
unsigned char GCScrollBarEx::GetPart( GPoint *pPoint )
{
	GRect grClient;
	GRect grPrevButton;
	GRect grNextButton;
	GRect grBar;

#ifdef CHECK_PARAMETER
	if (pPoint == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return 0;
	}
#endif

	/* クライアント領域取得 */
	GetClientRect( &grClient );

	/* 構成要素の矩形領域取得 */
	GetScrollPartsRect( &grClient, &grPrevButton, &grNextButton, &grBar );

	/* 前ボタン位置か確認 */
	if( GRPointInRect( pPoint, &grPrevButton ) == TRUE ){
		return GSBAR_PART_PREV;
	}
	/* 次ボタン位置か確認 */
	if( GRPointInRect( pPoint, &grNextButton ) == TRUE ){
		return GSBAR_PART_NEXT;
	}
	/* バー位置か確認 */
	if( GRPointInRect( pPoint, &grBar ) == TRUE ){
		return GSBAR_PART_BAR;
	}
	/* コントロール領域内か確認 */
	if( GRPointInRect( pPoint, &grClient ) == TRUE ){
		/* スクロールバーの方向を確認 */
		if( m_ucDirection == GSBAR_HORIZONTAL ){
			/* 水平方向 */

			/* バーより左の位置か確認 */
			if( pPoint->nX < grBar.nXmin ){
				/* バーより左の位置 */
				return GSBAR_PART_P_UP;
			}else{
				/* バーより右の位置 */
				return GSBAR_PART_P_DOWN;
			}
		}else{
			/* 垂直方向（不正な値の場合は垂直として描画） */

			/* バーより上の位置か確認 */
			if( pPoint->nY < grBar.nYmin ){
				/* バーより上の位置 */
				return GSBAR_PART_P_UP;
			}else{
				/* バーより下の位置 */
				return GSBAR_PART_P_DOWN;
			}
		}
	}

	/* 該当無し */
	return GSBAR_PART_NOTHING;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロールバーのパート矩形取得
 *
 *	<parameter>		:	(i)GRect *pInside;			:矩形領域
 *						(o)GRect *pPrevButton;		:前ボタン領域
 *						(o)GRect *pNextButton;		:次ボタン領域
 *						(o)GRect *pBar;				:バー領域
 *
 *	<return>		:	なし
 *
 *	<description>	:	スクロールバーの構成要素の各エリアを取得する。
 *
 *	<exception>		:	pInsideがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pPrevButtonがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pNextButtonがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pBarがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCScrollBarEx::GetScrollPartsRect( GRect *pInside, GRect *pPrevButton, 
											GRect *pNextButton, GRect *pBar )
{
	GRect grClient;
	unsigned short nBtnLen;	/* ボタンの長さ */
	unsigned short nBarLen;	/* バーの長さ */
	unsigned short nScrLen;	/* スクロール領域の長さ */
	unsigned short nPos;	/* スクロール位置 */
	unsigned long ulLength;	/* 範囲の長さ */
	GPoint gpPrev, gpNext;

#ifdef CHECK_PARAMETER
	if (pInside == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif
#ifdef CHECK_PARAMETER
	if (pPrevButton == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif
#ifdef CHECK_PARAMETER
	if (pNextButton == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif
#ifdef CHECK_PARAMETER
	if (pBar == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif
	/* クライアント領域取得 */
	GetClientRect( &grClient );

	/* クライアント領域を格納 */
	memcpy( pInside, &grClient, sizeof(GRect));

	/* ボタンの高さ算出 */
	/* 
	 * ボタンの高さ(幅)×3がスクロールバーの高さを超える場合は、
	 * スクロールバーの高さを3等分する。
	 */
	/* スクロールバーの方向を確認 */
	if( m_ucDirection == GSBAR_HORIZONTAL ){
		/* 水平方向 */
		nBtnLen = GetHeight();
		if(nBtnLen * 3 > GetWidth() ){ 
			nBtnLen = (unsigned short)(GetWidth() / 3);
		}
		/* 前ボタン末尾位置算出 */
		gpPrev.nX = (short)(grClient.nXmin  + nBtnLen - 1);
		gpPrev.nY = grClient.nYmax;

		/* 次ボタン先頭位置算出 */
		gpNext.nX = (short)(grClient.nXmax - nBtnLen + 1);
		gpNext.nY = grClient.nYmin;

		/*	スクロール領域の長さ */
		//	GENSK V150-007	バーの幅が不正	04/05/08	y.takahashi	>>
		//nScrLen = (unsigned short)(( gpNext.nX - 1 ) - ( gpPrev.nX + 1 ) + 1);
		nScrLen = (unsigned short)(( gpNext.nX ) - ( gpPrev.nX + 1 ) + 1);
		//	GENSK V150-007	バーの幅が不正	04/05/08	y.takahashi	>>

	}else{
		/* 垂直方向（不正な値の場合は垂直として描画） */
		nBtnLen = GetWidth();
		if(nBtnLen * 3 > GetHeight() ){
			nBtnLen = (unsigned short)(GetHeight() / 3);
		}

		/* 前ボタン末尾位置算出 */
		gpPrev.nX = grClient.nXmax;
		gpPrev.nY = (short)(grClient.nYmin  + nBtnLen - 1);

		/* 次ボタン先頭位置算出 */
		gpNext.nX = grClient.nXmin;
		gpNext.nY = (short)(grClient.nYmax - nBtnLen + 1);

		/*	スクロール領域の長さ */
		//	GENSK V150-007	バーの幅が不正	04/05/08	y.takahashi	>>
		//nScrLen = (unsigned short)(( gpNext.nY - 1 ) - ( gpPrev.nY + 1 ) + 1);
		nScrLen = (unsigned short)(( gpNext.nY ) - ( gpPrev.nY + 1 ) + 1);
		//	GENSK V150-007	バーの幅が不正	04/05/08	y.takahashi	<<
	}

	/* 前ボタン矩形領域作成 */
	GRSetRect(pPrevButton, 	grClient.nXmin, 
							grClient.nYmin, 
							gpPrev.nX, 
							gpPrev.nY);
	/* 次ボタン矩形領域作成 */
	GRSetRect(pNextButton, 	gpNext.nX, 
							gpNext.nY, 
							grClient.nXmax, 
							grClient.nYmax);

	/* バー矩形領域作成 */
	ulLength = m_lMax - m_lMin + 1;

	/* バーの高さを取得 */
	nBarLen = (unsigned short)( nScrLen * m_ulPageSize / ulLength );

	if( nBarLen < 8 ){
		/* バーの高さが8以下 */
		nBarLen = 8;
	}

	if( nBarLen > nScrLen ){
		nBarLen = nScrLen;
	}

	/* バーの現在位置 */
	nPos = (unsigned short)( nScrLen * ( m_lPos - m_lMin ) / ulLength );

	/* 座標計算 */
	/* スクロールバーの方向を確認 */
	if( m_ucDirection == GSBAR_HORIZONTAL ){
		/* 水平方向 */
		short nXmin,nXmax;

		nXmin = (short)(( gpPrev.nX + 1 ) + nPos);
		//	GENSK V150-007	バーの幅が不正	04/05/08	y.takahashi	>>
		//nXmax = (short)(nXmin + nBarLen);
		nXmax = (short)(nXmin + nBarLen - 1);
		//	GENSK V150-007	バーの幅が不正	04/05/08	y.takahashi	<<

		if( nXmax >= gpNext.nX ){
			/* 下ボタンより下の位置にバーが来る */
			nXmax = (short)(gpNext.nX - 1);
			//	GENSK V150-007	バーの幅が不正	04/05/08	y.takahashi	>>
			//nXmin = (short)(nXmax - nBarLen);
			nXmin = (short)( nXmax - nBarLen + 1);
			//	GENSK V150-007	バーの幅が不正	04/05/08	y.takahashi	<<

			if( nXmin <= gpPrev.nX ){
				/* 上ボタンより上の位置にバーが来る */
				nXmin = (short)(gpPrev.nX + 1);
			}
		}

		GRSetRect(pBar, nXmin, grClient.nYmin, 
						nXmax, grClient.nYmax);
	}else{
		/* 垂直方向（不正な値の場合は垂直として描画） */
		short nYmin,nYmax;

		nYmin = (short)(( gpPrev.nY + 1 ) + nPos);
		//	GENSK V150-007	バーの幅が不正	04/05/08	y.takahashi	>>
		//nYmax = (short)(nYmin + nBarLen);
		nYmax = (short)( nYmin + nBarLen - 1);
		//	GENSK V150-007	バーの幅が不正	04/05/08	y.takahashi	<<

		if( nYmax >= gpNext.nY ){
			/* 下ボタンより下の位置にバーが来る */
			nYmax = (short)(gpNext.nY - 1);
			//	GENSK V150-007	バーの幅が不正	04/05/08	y.takahashi	>>
			//nYmin = (short)(nYmax - nBarLen);
			nYmin = (short)( nYmax - nBarLen + 1 );
			//	GENSK V150-007	バーの幅が不正	04/05/08	y.takahashi	<<

			if( nYmin <= gpPrev.nY ){
				/* 上ボタンより上の位置にバーが来る */
				nYmin = (short)(gpPrev.nY + 1);
			}
		}

		GRSetRect(pBar, grClient.nXmin, nYmin, 
						grClient.nXmax, nYmax);
	}
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロールボタン内のマーク描画
 *
 *	<parameter>		:	(i)GCWDC *pDC;			:描画コンテキスト
 *						(i)unsigned char usMarkType;
 *											:描画マーク
 *						(i)GRect *pRect;		:描画矩形へのポインタ
 *
 *	<return>		:	なし
 *
 *	<description>	:	チェックボックスのボックス内にチェックを描画する。
 *
 *	<exception>		:	pDCがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pRectがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCScrollBarEx::DrawArrowMark( GCWDC *pDC, unsigned char usMarkType, 
															GRect *pRect )
{
	GPoint ptPoints[4];			/* 矢印頂点座標			*/
	GPoly plArrow;				/* 矢印多角形			*/
	short nHeight;				/* 高さ 				*/
	short nWidth;				/* 幅					*/
	unsigned short nBaseLineLen;/* 三角形の底辺の長さ	*/
	unsigned short nDX, nDY;	/* X、Y方向の差分		*/
	HGDRAW hDraw;				/* 描画ハンドル			*/

#ifdef CHECK_PARAMETER
	if (pDC == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif
#ifdef CHECK_PARAMETER
	if (pRect == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif

	/* 描画ハンドル取出 */
	hDraw = pDC->GetHGDRAW();

	/* 幅と高さ取得 */
	nWidth = (short)(pRect->nXmax - pRect->nXmin + 1);
	nHeight = (short)(pRect->nYmax - pRect->nYmin + 1);

	/* 三角形の底辺を算出 */
	/* 矢印の方向を確認 */
	if( usMarkType == GSBAR_ARROW_LEFT 
		|| usMarkType == GSBAR_ARROW_RIGHT ){
		/* 水平方向 */
		nBaseLineLen = (unsigned short)(nHeight / 2);

		nDX = (unsigned short)(nWidth / 3);
		nDY = (unsigned short)(nHeight / 4);
			
		if( nDX < 2 ){
			nDX = 2;
		}

	}else{
		/* 垂直方向（不正な値の場合は垂直として描画） */
		nBaseLineLen = (unsigned short)(nWidth / 2);

		nDX = (unsigned short)(nWidth / 4);
		nDY = (unsigned short)(nHeight / 3);

		if( nDY < 2 ){
			nDY = 2;
		}
			
	}

	
	/* 三角形の底辺の長さを奇数にする */
	nBaseLineLen |= 0x01;
	/* 多角形情報設定 */
	plArrow.nNumPoints = 4;
	plArrow.pgptPoints = ptPoints;
	GRDuplicateRect(pRect, &plArrow.grBounds );



	switch(usMarkType) {
		case GSBAR_ARROW_UP:	/* 前行 */
			ptPoints[0].nX = (short)(pRect->nXmin + nBaseLineLen - 1);
			ptPoints[0].nY = (short)(pRect->nYmin + nDY - 2);
			ptPoints[1].nX = (short)(pRect->nXmin + nDX);
			ptPoints[1].nY = (short)(pRect->nYmax - nDY + 2);
			ptPoints[2].nX = (short)(ptPoints[1].nX + nBaseLineLen - 1);
			ptPoints[2].nY = ptPoints[1].nY;
			ptPoints[3].nX = ptPoints[0].nX;
			ptPoints[3].nY = ptPoints[0].nY;
			break;

		case GSBAR_ARROW_DOWN:	/* 次行 */
			ptPoints[0].nX = (short)(pRect->nXmin + nBaseLineLen - 1);
			ptPoints[0].nY = (short)(pRect->nYmax - nDY + 2);
			ptPoints[1].nX = (short)(pRect->nXmin + nDX);
			ptPoints[1].nY = (short)(pRect->nYmin + nDY - 2);
			ptPoints[2].nX = (short)(ptPoints[1].nX + nBaseLineLen - 1);
			ptPoints[2].nY = ptPoints[1].nY;
			ptPoints[3].nX = ptPoints[0].nX;
			ptPoints[3].nY = ptPoints[0].nY;
			break;

		case GSBAR_ARROW_LEFT:	/* 前行 */
			ptPoints[0].nY = (short)(pRect->nYmin + nBaseLineLen - 1);
			ptPoints[0].nX = (short)(pRect->nXmin + nDX - 2);
			ptPoints[1].nY = (short)(pRect->nYmin + nDY);
			ptPoints[1].nX = (short)(pRect->nXmax - nDX + 2);
			ptPoints[2].nY = (short)(ptPoints[1].nY + nBaseLineLen - 1);
			ptPoints[2].nX = ptPoints[1].nX;
			ptPoints[3].nY = ptPoints[0].nY;
			ptPoints[3].nX = ptPoints[0].nX;
			break;

		case GSBAR_ARROW_RIGHT:	/* 前行 */
			ptPoints[0].nY = (short)(pRect->nYmin + nBaseLineLen - 1);
			ptPoints[0].nX = (short)(pRect->nXmax - nDX + 2);
			ptPoints[1].nY = (short)(pRect->nYmin + nDY);
			ptPoints[1].nX = (short)(pRect->nXmin + nDX - 2);
			ptPoints[2].nY = (short)(ptPoints[1].nY + nBaseLineLen -1);
			ptPoints[2].nX = ptPoints[1].nX;
			ptPoints[3].nY = ptPoints[0].nY;
			ptPoints[3].nX = ptPoints[0].nX;
			break;

		default:
			break;
	}

	/* 描画 */
	GDSetPenColor( hDraw, m_gcScrollArrowColor );
	GDSetPenSize( hDraw, 1, 1 );
	GDSetFillAttribute( hDraw, FILL_BACK_COLOR, NO_DRAW_COLOR, m_gcScrollArrowColor );
	GDDrawPoly( hDraw, &plArrow );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	プロパティ設定の取り込み。
 *
 *	<parameter>		:	(i)const GBaseWindowProperty *pImport;
 *											:プロパティ構造体へのポインタ
 *											 GScrollBarExProperty*をキャストして
 *											 渡すこと。
 *
 *	<return>		:	FALSE:	取込失敗
 *						TRUE:	取込成功
 *
 *	<description>	:	プロパティ設定をGCScrollBarオブジェクトの設定とし
 *						て取り込む。
 *						インタフェースとしては、GBaseWindowProperty*だが、
 *						関数内でGScrollBarExProperty*にキャストしている。
 *						引数にはGScrollBarExProperty*をGBaseWindowProperty*に
 *						変更して渡すこと。
 *
 *	<exception>		:	pImportがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GCScrollBarEx::ImportProperty( const GBaseWindowProperty *pImport )
{
	GScrollBarExProperty *pProperty;

#ifdef CHECK_PARAMETER
	if (pImport == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif

	/* 親クラスのImportPropertyを呼び出し、親クラスのメンバを設定 */
	if( GCScrollBar::ImportProperty( pImport ) == FALSE ){
		return FALSE;
	}

	/* GScrollBarExPropertyにキャスト */
	pProperty = (GScrollBarExProperty*)pImport;

	m_ucDirection = pProperty->ucDirection;
#ifndef __GDELETE_PROP_DESIGN__
	m_ucDisplay = pProperty->ucDispType;
#endif//__GDELETE_PROP_DESIGN__

#ifndef __GDELETE_PROP_DESIGN__
	m_usPrevBtnOnImgID = pProperty->usPrevBtnONImgID;
	m_usPrevBtnOffImgID = pProperty->usPrevBtnOFFImgID;
	m_usNextBtnOnImgID = pProperty->usNextBtnONImgID;
	m_usNextBtnOffImgID = pProperty->usNextBtnOFFImgID;
#endif//__GDELETE_PROP_DESIGN__

	SetPageSize( pProperty->ulPageSize );

	m_gcBackGroundColor = pProperty->gcBackColor;
	m_gcOutLineColor = pProperty->gcOutLineColor;
	m_gcScrollArrowColor = pProperty->gcScrollArrowColor;

	GCScrollBar::SetScrollPosition( m_lPos );

	return TRUE;
}


/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	プロパティ設定の排出。(使用禁止)
 *
 *	<parameter>		:	(o)GBaseWindowProperty *pExport;
 *											:プロパティ構造体へのポインタ
 *											 GScrollBarExProperty*をキャストして
 *											 渡すこと。
 *
 *	<return>		:	なし
 *
 *	<description>	:	GCScrollBarオブジェクトの設定をプロパティ構造体に
 *						排出する。
 *						インタフェースとしては、GBaseWindowProperty*だが、
 *						関数内でGScrollBarExProperty*にキャストしている。
 *						引数にはGScrollBarExProperty*をGBaseWindowProperty*に
 *						変更して渡すこと。
 *
 *	<exception>		:	pExportがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCScrollBarEx::ExportProperty( GBaseWindowProperty *pExport )
{	
	GScrollBarExProperty *pProperty;

#ifdef CHECK_PARAMETER
	if (pExport == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif

	/* 親クラスのExportPropertyを呼び出し、親クラスのメンバを取得 */
	GCScrollBar::ExportProperty( pExport );

	/* GScrollBarExPropertyにキャスト */
	pProperty = (GScrollBarExProperty*)pExport;

	pProperty->ucDirection = m_ucDirection;
#ifndef __GDELETE_PROP_DESIGN__
	pProperty->ucDispType = m_ucDisplay;
#endif//__GDELETE_PROP_DESIGN__
	
	pProperty->gcBackColor = m_gcBackGroundColor;
	pProperty->gcOutLineColor = m_gcOutLineColor;
	pProperty->gcScrollArrowColor = m_gcScrollArrowColor;

#ifndef __GDELETE_PROP_DESIGN__
	pProperty->usPrevBtnONImgID = m_usPrevBtnOnImgID;
	pProperty->usPrevBtnOFFImgID = m_usPrevBtnOffImgID;
	pProperty->usNextBtnONImgID = m_usNextBtnOnImgID;
	pProperty->usNextBtnOFFImgID = m_usNextBtnOffImgID;
#endif//__GDELETE_PROP_DESIGN__
	
	pProperty->ulPageSize = m_ulPageSize;

}

#ifndef __GDELETE_PROP_DESIGN__
/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	ボタンON時意匠（上）リソースID設定
 *
 *	<parameter>		:	(i)unsigned short usID;	:ボタンON時意匠（上）リソースID
 *
 *	<return>		:	なし
 *
 *	<description>	:	ボタン意匠（上）リソースIDを設定する。
 *						設定後、コントロールの領域を再描画領域として登
 *						録する。
 */
void GCScrollBarEx::SetPrevBtnOnImgID( unsigned short usID )
{
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( m_usPrevBtnOnImgID == usID ){
		return;
	}
#endif
	m_usPrevBtnOnImgID = usID;

	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, GW_REFRESH_BGNOERASE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	ボタンON時意匠（上）リソースID取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	ボタンON時意匠（上）リソースID
 *
 *	<description>	:	ボタンON時意匠（上）リソースID設定を取得する。
 */
unsigned short GCScrollBarEx::GetPrevBtnOnImgID()
{
	return m_usPrevBtnOnImgID;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	ボタンOFF時意匠（上）リソースID設定
 *
 *	<parameter>		:	(i)unsigned short usID;	:ボタンOFF時意匠（上）リソースID
 *
 *	<return>		:	なし
 *
 *	<description>	:	ボタンOFF時意匠（上）リソースIDを設定する。
 *						設定後、コントロールの領域を再描画領域として登
 *						録する。
 */
void GCScrollBarEx::SetPrevBtnOffImgID( unsigned short usID )
{
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( m_usPrevBtnOffImgID == usID ){
		return;
	}
#endif
	m_usPrevBtnOffImgID = usID;

	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, GW_REFRESH_BGNOERASE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	ボタンOFF時意匠（上）リソースID取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	ボタンOFF時意匠（上）リソースID
 *
 *	<description>	:	ボタンOFF時意匠（上）リソースID設定を取得する。
 */
unsigned short GCScrollBarEx::GetPrevBtnOffImgID()
{
	return m_usPrevBtnOffImgID;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	ボタンON時意匠（下）リソースID設定
 *
 *	<parameter>		:	(i)unsigned short usID;	:ボタンON時意匠（下）リソースID
 *
 *	<return>		:	なし
 *
 *	<description>	:	ボタンON時意匠（下）リソースIDを設定する。
 *						設定後、コントロールの領域を再描画領域として登
 *						録する。
 */
void GCScrollBarEx::SetNextBtnOnImgID( unsigned short usID )
{
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( m_usNextBtnOnImgID == usID ){
		return;
	}
#endif
	m_usNextBtnOnImgID = usID;

	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, GW_REFRESH_BGNOERASE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	ボタンON時意匠（下）リソースID取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	ボタンON時意匠（下）リソースID
 *
 *	<description>	:	ボタンON時意匠（下）リソースID設定を取得する。
 */
unsigned short GCScrollBarEx::GetNextBtnOnImgID()
{
	return m_usNextBtnOnImgID;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	ボタンOFF時意匠（下）リソースID設定
 *
 *	<parameter>		:	(i)unsigned short usID;	:ボタンOFF時意匠（下）リソースID
 *
 *	<return>		:	なし
 *
 *	<description>	:	ボタンOFF時意匠（下）リソースIDを設定する。
 *						設定後、コントロールの領域を再描画領域として登
 *						録する。
 */
void GCScrollBarEx::SetNextBtnOffImgID( unsigned short usID )
{
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( m_usNextBtnOffImgID == usID ){
		return;
	}
#endif
	m_usNextBtnOffImgID = usID;

	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, GW_REFRESH_BGNOERASE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	ボタンOFF時意匠（下）リソースID取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	ボタンOFF時意匠（下）リソースID
 *
 *	<description>	:	ボタンOFF時意匠（下）リソースID設定を取得する。
 */
unsigned short GCScrollBarEx::GetNextBtnOffImgID()
{
	return m_usNextBtnOffImgID;
}
#endif//__GDELETE_PROP_DESIGN__


/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロールバー現在位置設定
 *
 *	<parameter>		:	(i)long lPosition;	:現在位置
 *
 *	<return>		:	なし
 *
 *	<description>	:	スクロールバーの現在位置を設定する。
 *						最大値および最小値の範囲を超える値を設定した場合、
 *						最大値および最小値に設定される。
 */
void GCScrollBarEx::SetScrollPosition( long lPosition )
{
	/* スクロール処理修正 04/04/07> Y.Kumano */
	lPosition = min(lPosition, (long)(m_lMax - m_ulPageSize + 1));
	/* スクロール処理修正 04/04/07< Y.Kumano */

#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( GCScrollBar::GetScrollPosition() == lPosition ){
		return;
	}
#endif

	GCScrollBar::SetScrollPosition( lPosition );

	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, GW_REFRESH_BGNOERASE );

	CallBackMessage( GM_CB_ONSCROLL, GSBAR_ABSPOSITION, m_lPos );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロールバーのドラッグ＆ドロップによる移動
 *
 *	<parameter>		:	(i)GPoint *pgpReleacePnt;	:ドロップした座標
 *
 *	<return>		:	なし
 *
 *	<description>	:	ドラッグ＆ドロップによって、
 *						スクロールバーの現在位置を設定する。
 *						ドロップした点にスクロールバーの現在位置を移動する。
 *						ドロップした点がスクロール範囲を超える場合は、
 *						最大値あるいは最小値に移動する。
 *						ページサイズがページサイズが最大値と最小値の差分より
 *						大きい場合は無処理となる 
 */
void GCScrollBarEx::DragMoveScrollBar( short sDrop )
{
	GRect grPrev, grNext, grBar;	/* 各ボタン、バーの矩形 */
	GRect grClient;
	short sMax, sMin;	/* スクロール最大位置、最小位置 */
	unsigned short usBarLen;	/* バーの長さ */
	long lPos;
	unsigned long ulLength;
	ulLength = m_lMax - m_lMin + 1;

	/* ページサイズが最大値と最小値の差分より大きい場合は無処理 */
	if( m_ulPageSize >= ulLength ) return;

	grClient = GetClientRect();

	GetScrollPartsRect( &grClient, &grPrev, &grNext, &grBar );

	/* スクロールバーの方向を確認 */
	if( m_ucDirection == GSBAR_HORIZONTAL ){
		/* 水平方向 */
		usBarLen = (unsigned short)(grBar.nXmax - grBar.nXmin + 1);

		sMin = (short)(grPrev.nXmax + usBarLen / 2 - 1);

		sMax = (short)(grNext.nXmin - usBarLen / 2 + 1);
	}else{
		/* 垂直方向（不正な値の場合は垂直として描画） */

		usBarLen = (unsigned short)(grBar.nYmax - grBar.nYmin + 1);

		sMin = (short)(grPrev.nYmax + usBarLen / 2 - 1);

		sMax = (short)(grNext.nYmin - usBarLen / 2 + 1);
	}

	/* スクロール領域の範囲内か確認 */
	if( sDrop <= sMin ){
		/* スクロール領域より上（左） */
		lPos = m_lMin;
	}else if( sDrop >= sMax ){
		/* スクロール領域より下（右） */
		lPos = m_lMax;
	}else{
		/* スクロール領域範囲内 */
		lPos = ( m_lMax - m_ulPageSize + 1 - m_lMin) * ( sDrop - sMin ) / ( sMax - sMin ) + m_lMin;
	}

	SetScrollPosition( lPos );

}

#ifndef __GDELETE_PROP_DESIGN__
/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	表示タイプ設定
 *
 *	<parameter>		:	(i)unsigned char ucDisplay;	:表示タイプ
 *
 *	<return>		:	なし
 *
 *	<description>	:	表示タイプを設定する。
 *						ucDisplayは以下の値のいずれかを設定する。
 *							GSBAR_DISP_NORMAL:		通常表示
 *							GSBAR_DISP_IMAGE:		画像表示
 *						範囲外の値を設定した場合は、設定値の強制変更はしない。
 *						設定後、コントロールの領域を再描画領域として登録する。
 *
 */
void GCScrollBarEx::SetDisplay( unsigned char ucDisplay )
{
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( m_ucDisplay == ucDisplay ){
		return;
	}
#endif
	/* 表示設定 */
	m_ucDisplay = ucDisplay;

	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, GW_REFRESH_BGNOERASE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	表示タイプ取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	GSBAR_DISP_NORMAL:		通常表示
 *						GSBAR_DISP_IMAGE:		画像表示
 *						上記以外: 不正な表示設定
 *
 *
 *	<description>	:	表示タイプ設定を取得する。
 *						範囲外の設定が行われていた場合は、その設定値を返す。
 */
unsigned char GCScrollBarEx::GetDisplay()
{
	return m_ucDisplay;
}
#endif//__GDELETE_PROP_DESIGN__

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロールバーの方向設定
 *
 *	<parameter>		:	(i)unsigned char ucDirection;	:スクロールバーの方向
 *
 *	<return>		:	なし
 *
 *	<description>	:	スクロールバーの方向を設定する。
 *						ucDisplayは以下の値のいずれかを設定する。
 *							GSBAR_VERTICAL:			垂直方向
 *							GSBAR_HORIZONTAL:		水平方向
 *						範囲外の値を設定した場合は、設定値の強制変更はしない。
 *						設定後、コントロールの領域を再描画領域として登録する。
 *
 */
void GCScrollBarEx::SetDirection( unsigned char ucDirection )
{
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( m_ucDirection == ucDirection ){
		return;
	}
#endif
	/* スクロールバーの方向設定 */
	m_ucDirection = ucDirection;

	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, GW_REFRESH_BGNOERASE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロールバーの方向取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	GSBAR_VERTICAL:			垂直方向
 *						GSBAR_HORIZONTAL:		水平方向
 *						上記以外: 不正な表示設定
 *
 *
 *	<description>	:	スクロールバーの方向設定を取得する。
 *						範囲外の設定が行われていた場合は、その設定値を返す。
 */
unsigned char GCScrollBarEx::GetDirection()
{
	return m_ucDirection;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	コールバックメッセージ実行処理
 *
 *	<parameter>		:	(i)unsigned short usMessage;	:コールバックイベント種類
 *						(i)long lLParam;	;付随情報(下位)
 *						(i)long lUParam;	;付随情報(上位)
 *
 *	<return>		:	任意
 *
 *	<description>	:	オブジェクトを管理する親クラスに対し、オブジェクトID
 *						に対して準備してあるコールバック処理を実施する。
 */
long GCScrollBarEx::CallBackMessage( unsigned short usMessage, long lLParam, long lUParam )
{

	/* GM_CB_ONSCROLLでないか確認 */
	if( usMessage == GM_CB_ONSCROLL ){

		/* 先頭、末尾でないか確認 */
		if( m_lPos <= m_lMin ){
			/* 先頭 */
			lLParam = GSBAR_TOP;
		//	GENIFA V150-006	末尾にスクロールしたときの引数が不正	04/05/08	y.takahashi	>>
		//}else if( m_lPos >= m_lMax ){
		}else if( m_lPos >= (long)(m_lMax - m_ulPageSize + 1) ){
		//	GENIFA V150-006	末尾にスクロールしたときの引数が不正	04/05/08	y.takahashi	<<
			/* 末尾 */
			lLParam = GSBAR_BOTTOM;
		}
	}

	return GCScrollBar::CallBackMessage( usMessage, lLParam, lUParam );
}
