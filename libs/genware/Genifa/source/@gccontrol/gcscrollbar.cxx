#include "gcscrollbar.hpp"
#include "gcscreen.hpp"

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	コンストラクタ。
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<description>	:	コンストラクタ
 *						オブジェクトの種類の設定およびスクロールバー
 *						コントロールの各メンバ変数の初期化を行う。
 */
GCScrollBar::GCScrollBar()
{
	m_usType = GSCROLLBAR;
	m_gcScrollButtonColor = 0;
	m_gcScrollBarColor = 0;
	m_lMin = 0;
	m_lMax = 0;
	m_lPos = 0;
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
GCScrollBar::~GCScrollBar()
{
}


/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	イベントメッセージプロシージャ。
 *
 *	<parameter>		:	(i)unsigned short usMessage;	イベントメッセージ
 *						(i)long lLParam;		付加情報下位
 *						(i)long lUParam;		付加情報上位
 *
 *	<return>		:	-1:		対応するイベントが存在しない。
 *						0以上:	イベントに依存
 *
 *	<description>	:	外部からのイベントメッセージの振り分けを行い、
 *						対応関数の呼び出しを行っている。
 *						GCScrollBarでは無処理である。
 *						
 *						汎用イベントの振分処理は、
 *						GCDefMsg( message, method )
 *							message:メッセージ種類
 *							method:呼び出す関数
 *						で追加できる
 */
GCClassMP( GCScrollBar )
GCInheritMP( GCControl )

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	コールバックイベントメッセージプロシージャ。
 *
 *	<parameter>		:	(i)unsigned short usMessage;	イベントメッセージ
 *						(i)unsigned short usID;	子オブジェクトのID
 *						(i)long lLParam;		付加情報下位
 *						(i)long lUParam;		付加情報上位
 *
 *	<return>		:	-1:		対応するイベントが存在しない。
 *						0以上:	イベントに依存
 *
 *	<description>	:	外部からのコールバックメッセージの振り分けを行
 *						い、対応関数の呼び出しを行っている。
 *						GCScrollBarでは無処理である。
 *
 *						汎用コールバックイベントの振分処理は、
 *						GDefCBMsg( message, id, method )
 *							message:メッセージ種類
 *							id:コールバック処理を呼び出したオブジェクトのID
 *							method:呼び出す関数
 *						で追加できる
 */
GCClassCBMP( GCScrollBar )
GCEndClassCBMP();

#ifndef __GDELETE_PROP_BORDER__
/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	立体枠リソースID設定
 *
 *	<parameter>		:	(i)unsigned short usID;	:立体枠リソースID
 *
 *	<return>		:	なし
 *
 *	<description>	:	立体枠のリソースIDを設定する。
 *						設定後、コントロールの領域を再描画領域として登
 *						録する。
 */
void GCScrollBar::SetBorderID( unsigned short usID )
{
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( m_usBorderID == usID ){
		return;
	}
#endif
	m_usBorderID = usID;

	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, GW_REFRESH_BGNOERASE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	立体枠リソースID取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	立体枠リソースID
 *
 *	<description>	:	立体枠のリソースID設定を取得する。
 */
unsigned short GCScrollBar::GetBorderID()
{
	return m_usBorderID;
}
#endif//__GDELETE_PROP_BORDER__

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロールボタン色設定
 *
 *	<parameter>		:	(i)GColor gcColor;	:スクロールボタン色の色コード
 *
 *	<return>		:	なし
 *
 *	<description>	:	スクロールボタン色を設定する。
 *						設定後、コントロールの領域を再描画領域として登
 *						録する。
 */
void GCScrollBar::SetScrollButtonColor( GColor gcColor )
{
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( m_gcScrollButtonColor == gcColor ){
		return;
	}
#endif
	m_gcScrollButtonColor = gcColor;

	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, GW_REFRESH_BGNOERASE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロールボタン色取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	色コード
 *
 *	<description>	:	スクロールボタン色を取得する。
 */
GColor GCScrollBar::GetScrollButtonColor()
{
	return m_gcScrollButtonColor;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロールバー色設定
 *
 *	<parameter>		:	(i)GColor gcColor;	:スクロールバー色の色コード
 *
 *	<return>		:	なし
 *
 *	<description>	:	スクロールバー色を設定する。
 *						設定後、コントロールの領域を再描画領域として登
 *						録する。
 */
void GCScrollBar::SetScrollBarColor( GColor gcColor )
{
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( m_gcScrollBarColor == gcColor ){
		return;
	}
#endif
	m_gcScrollBarColor = gcColor;

	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, GW_REFRESH_BGNOERASE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロールバー色取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	色コード
 *
 *	<description>	:	スクロールバー色を取得する。
 */
GColor GCScrollBar::GetScrollBarColor()
{
	return m_gcScrollBarColor;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロールバー範囲設定
 *
 *	<parameter>		:	(i)long lMin;	:最小値
 *						(i)long lMax;	:最大値
 *
 *	<return>		:	なし
 *
 *	<description>	:	スクロールバーの範囲を設定する。
 *						最小値と最大値の設定が逆転している場合は、
 *						入れ替える。
 */
void GCScrollBar::SetRange( long lMin, long lMax )
{
	m_lMin = min( lMin, lMax);	/* 最小値 */
	m_lMax = max( lMin, lMax);	/* 最大値 */
	
	/* 現在位置設定 */
	SetScrollPosition( m_lPos );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロールバー範囲取得
 *
 *	<parameter>		:	(i)long *pMin;	:最小値格納変数へのポインタ
 *						(i)long *pMax;	:最大値格納変数へのポインタ
 *
 *	<return>		:	なし
 *
 *	<description>	:	スクロールバーの範囲を取得する。
 *
 *	<exception>		:	pMinがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pMaxがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCScrollBar::GetRange( long *pMin, long *pMax )
{
#ifdef CHECK_PARAMETER
	if (pMin == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif
#ifdef CHECK_PARAMETER
	if (pMax == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif

	*pMin = m_lMin;	/* 最小値	*/
	*pMax = m_lMax;	/* 最大値	*/
}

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
void GCScrollBar::SetScrollPosition( long lPosition )
{
	m_lPos = max( m_lMin,lPosition );
	m_lPos = min( m_lMax,m_lPos );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	スクロールバー現在位置取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	現在位置
 *
 *	<description>	:	スクロールバーの現在位置を取得する。
 */
long GCScrollBar::GetScrollPosition()
{
	return m_lPos;
}

/*
 *	<summary>		:	プロパティ設定の取り込み。
 *
 *	<parameter>		:	(i)const GBaseWindowProperty *pImport;
 *											:プロパティ構造体へのポインタ
 *											 GScrollBarProperty*をキャストして
 *											 渡すこと。
 *
 *	<return>		:	FALSE:	取込失敗
 *						TRUE:	取込成功
 *
 *	<description>	:	プロパティ設定をGCScrollBarオブジェクトの設定とし
 *						て取り込む。
 *						インタフェースとしては、GBaseWindowProperty*だが、
 *						関数内でGScrollBarProperty*にキャストしている。
 *						引数にはGScrollBarProperty*をGBaseWindowProperty*に
 *						変更して渡すこと。
 *
 *	<exception>		:	pImportがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 *
 *	<histroy>		:  1.00          関数作成		
 *
 *						1.64('07.06.16)	K. Hara
 *							- スクロールバー位置(m_lPos)が最大値(m_lMax)/最小値(m_lMin)
 *							  の範囲外になってしまう条件があるので、必ず最小値(m_lMin)
 *							  で初期化するようにした
 *
 */
short GCScrollBar::ImportProperty( const GBaseWindowProperty *pImport )
{
	GScrollBarProperty *pProperty;

#ifdef CHECK_PARAMETER
	if (pImport == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif

	/* 親クラスのImportPropertyを呼び出し、親クラスのメンバを設定 */
	if( GCControl::ImportProperty( pImport ) == FALSE ){
		return FALSE;
	}

	/* GScrollBarPropertyにキャスト */
	pProperty = (GScrollBarProperty*)pImport;

#ifndef __GDELETE_PROP_BORDER__
	m_usBorderID = pProperty->usBorderID;	/* 立体枠リソース		*/
#endif//__GDELETE_PROP_BORDER__
	m_gcScrollButtonColor = pProperty->gcScrollButtonColor;
											/* スクロールボタン色	*/
	m_gcScrollBarColor = pProperty->gcScrollBarColor;
											/* スクロールバー色		*/
	m_lMin = min( pProperty->lMin,pProperty->lMax );
											/* 最小値				*/
	m_lMax = max( pProperty->lMin,pProperty->lMax );
											/* 最大値				*/
	m_lPos = m_lMin;						/* スクロール位置を最小値で初期化 */

	return TRUE;
}


/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	プロパティ設定の排出。(使用禁止)
 *
 *	<parameter>		:	(o)GBaseWindowProperty *pExport;
 *											:プロパティ構造体へのポインタ
 *											 GScrollBarProperty*をキャストして
 *											 渡すこと。
 *
 *	<return>		:	なし
 *
 *	<description>	:	GCScrollBarオブジェクトの設定をプロパティ構造体に
 *						排出する。
 *						インタフェースとしては、GBaseWindowProperty*だが、
 *						関数内でGScrollBarProperty*にキャストしている。
 *						引数にはGScrollBarProperty*をGBaseWindowProperty*に
 *						変更して渡すこと。
 *
 *	<exception>		:	pExportがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCScrollBar::ExportProperty( GBaseWindowProperty *pExport )
{	
	GScrollBarProperty *pProperty;

#ifdef CHECK_PARAMETER
	if (pExport == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif

	/* 親クラスのExportPropertyを呼び出し、親クラスのメンバを取得 */
	GCControl::ExportProperty( pExport );

	/* GProgressBarPropertyにキャスト */
	pProperty = (GScrollBarProperty*)pExport;

#ifndef __GDELETE_PROP_BORDER__
	pProperty->usBorderID = m_usBorderID;	/* 立体枠リソース		*/
#endif//__GDELETE_PROP_BORDER__
	pProperty->gcScrollButtonColor = m_gcScrollButtonColor;
											/* スクロールボタン色	*/
	pProperty->gcScrollBarColor = m_gcScrollBarColor;
											/* スクロールバー色		*/
	pProperty->lMin = m_lMin;				/* 最小値				*/
	pProperty->lMax = m_lMax;				/* 最大値				*/
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	クライアント領域描画処理
 *
 *	<parameter>		:	(i)GCWDC *pDC:	;描画コンテキスト
 *
 *	<return>		:	なし
 *
 *	<description>	:	GCScrollBarオブジェクトのクライアント領域の描画処理
 *						を行う。
 *
 *	<exception>		:	pDCがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCScrollBar::DrawControl( GCWDC *pDC )
{
	GRect grClient;			/* 描画ハンドル取出 	*/
	GRect grInside;			/* 立体枠を除いた矩形	*/
	GRect grPrevButton;		/* 前行ボタン			*/
	GRect grNextButton;		/* 次行ボタン			*/
	GRect grBar;			/* バー					*/
#ifndef __GDELETE_PROP_BORDER__
	GBorder gbScroll;		/* 立体枠情報			*/
#endif//__GDELETE_PROP_BORDER__
	short fStatus;			/* 状態					*/

#ifdef CHECK_PARAMETER
	if (pDC == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif

	/* 描画ハンドル取出 */
	HGDRAW hDraw = pDC->GetHGDRAW();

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
	gbScroll.nSize = 3;
#endif//__GDELETE_PROP_BORDER__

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
	DrawArrowMark( pDC, GSBAR_ARROW_UP, &grInside );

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
	DrawArrowMark( pDC, GSBAR_ARROW_DOWN, &grInside );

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
void GCScrollBar::DrawArrowMark( GCWDC *pDC, unsigned char usMarkType, 
															GRect *pRect )
{
	GPoint ptPoints[4];		/* 矢印頂点座標 */
	GPoly plArrow;			/* 矢印多角形	*/
	short nHeight;			/* 高さ 		*/
	short nWidth;			/* 幅			*/
	HGDRAW hDraw;			/* 描画ハンドル	*/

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
	nWidth = (short)(pRect->nXmax - pRect->nXmin - 1);
	nHeight = (short)(pRect->nYmax - pRect->nYmin - 1);

	/* 多角形情報設定 */
	plArrow.nNumPoints = 4;
	plArrow.pgptPoints = ptPoints;
	GRDuplicateRect(pRect, &plArrow.grBounds );

	switch(usMarkType) {
		case GSBAR_ARROW_UP:	/* 前行 */
			ptPoints[0].nX = (short)(pRect->nXmin + nWidth / 2);
			ptPoints[0].nY = (short)(pRect->nYmin + nHeight / 3);
			ptPoints[1].nX = (short)(pRect->nXmin + nWidth / 4);
			ptPoints[1].nY = (short)(pRect->nYmax - nHeight / 3 + 1);
			ptPoints[2].nX = (short)(pRect->nXmax - nWidth / 4 + 1);
			ptPoints[2].nY = (short)(pRect->nYmax - nHeight / 3 + 1);
			ptPoints[3].nX = (short)(pRect->nXmin + nWidth / 2);
			ptPoints[3].nY = (short)(pRect->nYmin + nHeight / 3);
			break;

		case GSBAR_ARROW_DOWN:	/* 次行 */
			ptPoints[0].nX = (short)(pRect->nXmin + nWidth / 2);
			ptPoints[0].nY = (short)(pRect->nYmax - nHeight / 3 + 1);
			ptPoints[1].nX = (short)(pRect->nXmin + nWidth / 4);
			ptPoints[1].nY = (short)(pRect->nYmin + nHeight / 3);
			ptPoints[2].nX = (short)(pRect->nXmax - nWidth / 4 + 1);
			ptPoints[2].nY = (short)(pRect->nYmin + nHeight / 3);
			ptPoints[3].nX = (short)(pRect->nXmin + nWidth / 2);
			ptPoints[3].nY = (short)(pRect->nYmax - nHeight / 3 + 1);
			break;
		default:
			break;
	}

	/* 描画 */
	GDSetPenColor( hDraw, NO_DRAW_COLOR );
	GDSetFillAttribute( hDraw, FILL_BACK_COLOR, NO_DRAW_COLOR, ARROW_COLOR );
	GDDrawPoly( hDraw, &plArrow );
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
 *	<description>	:	GCScrollBarオブジェクトのクライアント領域に対する
 *						左マウスボタンプレス処理を行う。
 *						プレス位置に応じて親部品に対してコールバック処理
 *						を要求する。
 */
long GCScrollBar::OnLButtonPress(	unsigned long ulStatus, 
								GPoint gptPoint )
{
	m_ucPressParts = GetPart( &gptPoint );
	switch( m_ucPressParts ){
		case GSBAR_PART_NOTHING:
			break;
		default:
			CallBackMessage( GM_CB_ONSCROLL, m_ucPressParts, 0 );
			break;
	}
	
	if( m_ucPressParts != GSBAR_PART_NOTHING )
		AddRefreshRect( NULL, GW_REFRESH_BGNOERASE );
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
 *	<description>	:	GCScrollBarオブジェクトのクライアント領域に対する
 *						左マウスボタンリリース処理を行う。
 */
void GCScrollBar::OnLButtonRelease(	unsigned long ulStatus, 
									GPoint gptPoint )
{
	if( m_ucPressParts != GSBAR_PART_NOTHING )
		AddRefreshRect( NULL, GW_REFRESH_BGNOERASE );

	m_ucPressParts = GSBAR_PART_NOTHING;
}
#endif /*_DISABLE_POINTING_DEVICE_*/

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
void GCScrollBar::GetScrollPartsRect( GRect *pInside, GRect *pPrevButton, 
											GRect *pNextButton, GRect *pBar )
{
	GRect grClient;
	short nBtnHeight;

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

	/* ボタンの高さ算出 */
	/* 
	 * ボタンの高さ(幅)×3がスクロールバーの高さを超える場合は、
	 * スクロールバーの高さを3等分する。
	 */
	nBtnHeight = GetWidth();
	if(nBtnHeight * 3 > GetHeight() ) 
		nBtnHeight = (short)(GetHeight() / 3);

	/* 前ボタン矩形領域作成 */
	GRSetRect(pPrevButton, 	grClient.nXmin, 
							grClient.nYmin, 
							grClient.nXmax, 
							(short)(grClient.nYmin + nBtnHeight - 1));
	/* 次ボタン矩形領域作成 */
	GRSetRect(pNextButton, 	grClient.nXmin, 
							(short)(grClient.nYmax - nBtnHeight + 1), 
							grClient.nXmax, 
							grClient.nYmax);
	/* バー矩形領域作成 */
	GRSetRect(pBar, grClient.nXmin, (short)(pPrevButton->nYmax+1), 
					grClient.nXmax, (short)(pNextButton->nYmin-1));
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
 *						GSBAR_PART_NOTHING	:上記以外
 *
 *	<description>	:	指定座標にあるスクロールバーの構成要素を返す。
 *
 *	<exception>		:	pPointがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:0
 */
unsigned char GCScrollBar::GetPart( GPoint *pPoint )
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
	/* 該当無し */
	return GSBAR_PART_NOTHING;
}
