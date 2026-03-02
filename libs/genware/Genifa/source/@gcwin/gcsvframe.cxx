#include "gcsvframe.hpp"
#include "gcscreen.hpp"

/* クリッピング分割用	*/
#define _MULTI_DIRTY_RECT_

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	コンストラクタ
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<description>	:	コンストラクタ
 *						オブジェクトの種類の設定および各メンバ変数の
 * 						初期化を行う。
 */
GCSVFrame::GCSVFrame()
{
	m_usType = GSVFRAME;
	m_lPanel = -1;
	m_lTotalPanel = 0;
	m_pShowChild = NULL;

	/* 表示原点移動 >> */
	m_nViewX = 0;
	m_nViewY = 0;
	/* 表示原点移動 < */
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	デストラクタ
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<description>	:	デストラクタ
 */
GCSVFrame::~GCSVFrame()
{
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	イベントメッセージプロシージャ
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
 *						ビューフレームではGM_SHOWPANELに対応している。
 */
GCClassMP( GCSVFrame )
	GCDef_GM_SHOWPANEL()
GCInheritMP( GCFrame )

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	コールバックイベントメッセージプロシージャ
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
 *						ビューフレームでは無処理である。
 */
GCClassCBMP( GCSVFrame )
GCEndClassCBMP();

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	生成処理
 *
 *	<parameter>		:	(i)GCBaseWindow *pParent;	:親オブジェクトへのポインタ
 *
 *	<return>		:	FALSE	:生成失敗
 *						TRUE	:生成成功
 *
 *	<description>	:	オブジェクトの生成処理を行う。
 *						GCSVFrameオブジェクトの生成処理では、初期ページの表示
 *						を行う。
 *
 *	<exception>		:	pParentがNULLの場合:(不要)
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GCSVFrame::Create( GCBaseWindow *pParent )
{
//#ifdef CHECK_PARAMETER
//	if (pParent == NULL) {
//		int nCondition = 1;
//		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
//		GDSetGlobalError (GERROR_BAD_PARAMETER);
//		return FALSE;
//	}
//#endif

	/* 親クラスのCreateを呼び出し、親クラスの処理を実施 */
	if( GCFrame::Create( pParent ) == FALSE )
		return FALSE;

	/* 初期ページ表示 */
	ShowPanel( 0 );
	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	子オブジェクトの追加
 *
 *	<parameter>		:	GCBaseWindow *pChild;	:追加する子オブジェクト
 *
 *	<return>		:	FALSE	:追加失敗
 *						TRUE	:追加成功
 *
 *	<description>	:	pChildで指定する子オブジェクトをビューフレーム
 *						が管理する子オブジェクトリストへ追加する。
 *						登録するとき子オブジェクトを非表示にする。
 *
 *	<exception>		:	pChildがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GCSVFrame::AddChild( GCBaseWindow *pChild )
{
#ifdef CHECK_PARAMETER
	if (pChild == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif

	pChild->SetVisibleStatus( FALSE );
	if( GCFrame::AddChild( pChild ) == FALSE ){
		return FALSE;
	}
	m_lTotalPanel++;
	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	表示切替処理
 *
 *	<parameter>		:	(i)long lPage;	:表示するページ番号
 *
 *	<return>		:	なし
 *
 *	<description>	:	フレーム表示するパネルを切り替える。
 */
short GCSVFrame::ShowPanel( long lPage )
{
	GCBaseWindowList *pChildList;
	GCBaseWindow* pChild;
	long lCount = 0;

	if( m_lPanel != -1 && lPage == m_lPanel ){
		return TRUE;
	}

	if( lPage < 0 || lPage > m_lTotalPanel ){
		SetVisibleStatus( FALSE );
		SetEnableStatus( FALSE );
		SetConsumableStatus( FALSE );
		m_pShowChild = NULL;
		m_lPanel = -1;
		if( m_pShowChild != NULL ){
			GCWGetScreen()->RemoveTimerObject( m_pShowChild );
		}
		return FALSE;
	}

	/* <2004.10.15> 指定されたパネル番号を退避>> */
	m_lPanel = lPage;
	/* <2004.10.15> 指定されたパネル番号を退避<< */

	pChildList = GetChildList();

	/* リストの検索位置を初期化 */
	if( pChildList->FindFirstItem() == FALSE )
		return FALSE;

	/* リストの検索処理 */
	while( pChildList->FindNextItem( &pChild ) == TRUE ){
		if( lCount == lPage ){
			pChild->SetVisibleStatus( TRUE );
			m_pShowChild = pChild;
			m_pActiveChild = pChild;
			if( GetFocusStatus() == TRUE ){
				GCWGetScreen()->ChangeFocus( m_pActiveChild );
			}
			GCWGetScreen()->AddTimerObject( pChild );
			m_pActiveChild->SetActiveStatus( 0 );
			m_lPanel = lPage;
		}else{
			pChild->SetVisibleStatus( FALSE );
			GCWGetScreen()->RemoveTimerObject( pChild );
		}
		lCount++;
	}

	if( GetVisibleStatus() == FALSE ){
		SetVisibleStatus( TRUE );
		SetEnableStatus( TRUE );
	}

	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	子オブジェクトの描画処理
 *
 *	<parameter>		:	(i)GCWDC *pDC:	;描画コンテキスト
 *
 *	<return>		:	なし
 *
 *	<description>	:	子オブジェクトの描画処理を行う。
 *
 *	<exception>		:	pDCがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCSVFrame::DrawChildren( GCWDC *pDC )
{
	GRect grBounds,grOldClip;

#ifdef CHECK_PARAMETER
	if (pDC == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif

	/* 表示パネルがあるか確認する */	
	if( m_pShowChild == NULL ){
		return;
	}

	/* 表示パネルが表示状態か確認する */
	if( m_pShowChild->GetVisibleStatus() == FALSE ){
		return;
	}

#ifndef	_DISABLE_GLAYER_
		if( GCWGetScreen()->GetLayerStatus() == TRUE ){
			if( GetDrawForceStatusLayer( pDC->GetLayer() ) == FALSE ){
				if( m_pShowChild->GetDrawForceStatusLayer( pDC->GetLayer() ) == FALSE &&
						m_pShowChild->GetRedrawStatusLayer( pDC->GetLayer() ) == FALSE ){
					return;
				}
			}else{
				m_pShowChild->SetDrawForceStatusLayer( pDC->GetLayer(), TRUE );
			}
		}else{
#endif /* _DISABLE_GLAYER_ */
			if( GetStyleStatus( GW_STYLE_DRAWFORCE ) == FALSE ){
				if( m_pShowChild->GetStyleStatus( GW_STYLE_DRAWFORCE ) == FALSE &&
						m_pShowChild->GetStyleStatus( GW_STYLE_REDRAW ) == FALSE ){
					return;
				}
			}else{
				m_pShowChild->SetStyleStatus( GW_STYLE_DRAWFORCE, TRUE );
			}
#ifndef	_DISABLE_GLAYER_
		}
#endif /* _DISABLE_GLAYER_ */

	grBounds = m_pShowChild->GetBounds();
	/* パネルの領域でクリップする */
	if( pDC->InceptClipRect( &grBounds, &grOldClip ) == TRUE ){
		/* クリップ状態 */
		
		/* オブジェクトの左上を原点とする */
		pDC->OffsetOrigin( (short)(-m_pShowChild->GetXPosition()), (short)(-m_pShowChild->GetYPosition()) );

		/* 子オブジェクトの描画 */
		m_pShowChild->Paint( pDC );

		/* オブジェクトの左上を原点とする */
		pDC->OffsetOrigin( m_pShowChild->GetXPosition(), m_pShowChild->GetYPosition() );
		
		/* クリップを元に戻す */
		pDC->SetClipRect( &grOldClip );
	}
}


#ifndef _DISABLE_POINTING_DEVICE_
#ifdef _ENABLE_MOUSEMOVE_
/*		
 *
 *	<summary>		:	ポインティングデバイス移動処理
 *
 *	<parameter>		:	(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;	:ポインティングデバイスの座標位置
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトに対するポインティングデバイス移動
 *						処理を行う。クライアント領域に対するポインティング
 *						デバイス移動処理が呼ばれる。
 *
 *	<histroy>		:	作成/改定日	 担当者	改定内容
 *						2007/01/18	 孫諾	Ver.1.64.000 - 新規作成	
 */
long GCSVFrame::MouseMove( long ulStatus, GPoint gptPoint )
{
	return OnMouseMove( ulStatus, gptPoint );
}

/*	
 *
 *	<summary>		:	ポインティングデバイスクライアント領域移動処理
 *
 *	<parameter>		:	(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;	:ポインティングデバイスの座標位置
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのクライアント領域に対するポインティング
 *						デバイス移動処理を行う。
 *
 *	<histroy>		:	作成/改定日	 担当者	改定内容
 *						2007/01/18	 孫諾	Ver.1.64.000 - 新規作成	
 */
long GCSVFrame::OnMouseMove( long ulStatus, GPoint gptPoint )
{
	GPoint gptChild;

	GetViewPosition( &gptChild );
	gptPoint.nX += gptChild.nX;
	gptPoint.nY += gptChild.nY;

	return m_pShowChild->OnMouseMove( ulStatus, gptPoint );
}

/*	
 *
 *	<summary>		:	ポインティングデバイス非クライアント領域移動処理
 *
 *	<parameter>		:	(i)long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;	:ポインティングデバイスの座標位置
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトの非クライアント領域に対するポインティング
 *						デバイス移動処理を行う。
 *
 *	<histroy>		:	作成/改定日	 担当者	改定内容
 *						2007/01/18	 孫諾	Ver.1.64.000 - 新規作成	
 */
long GCSVFrame::OnNcMouseMove( long ulStatus, GPoint gptPoint )
{
	return TRUE;
}
#endif /* _ENABLE_MOUSEMOVE_ */

/*		
 *
 *	<summary>		:	左マウスボタンプレス処理
 *
 *	<parameter>		:	(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;	:ポインティングデバイスの座標位置
 *
 *	<return>		:	FALSE:	マウスイベント消費しない
 *						TRUE:	マウスイベント消費する
 *
 *	<description>	:	オブジェクトに対する左マウスボタンプレス処理を
 *						行う。クライアント領域に対する左マウスボタンプレス処
 *						理が呼ばれる。
 *						マウスイベントを消費しない場合にはFALSEを、
 *						マウスイベントを消費する場合にはTRUEを返す。
 *
 *	<histroy>		:	作成/改定日	 担当者	改定内容
 *						2007/01/18	 孫諾	Ver.1.64.000 - 新規作成	
 */
long GCSVFrame::LButtonPress(	unsigned long ulStatus, GPoint gptPoint )
{
	return OnLButtonPress( ulStatus, gptPoint );
}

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
 *						ボタンプレス処理を行う。GCSVFrameオブジェクトでは、
 *						座標位置にある子オブジェクトに対し、LButtonPress
 *						処理を行う。
 */
long GCSVFrame::OnLButtonPress( unsigned long ulStatus, GPoint gptPoint )
{
	GRect grChild;
	GPoint gptChild;

	/* 表示パネルがあるか確認 */
	if( m_pShowChild == NULL ){
		/* ない */
		return FALSE;
	}

	/* マウス座標が表示パネル内にあるか確認する */
	grChild = m_pShowChild->GetBounds();
	if( GRPointInRect( &gptPoint, &grChild ) == FALSE ){
		return FALSE;
	}

	/* オブジェクトが有効か確認する */
	if( m_pShowChild->GetEnableStatus() == TRUE ){
		/* 有効状態 */
		/* 子オブジェクトの左上を原点として変換 */
		gptChild = gptPoint;
		GPTOffsetPoint( &gptChild, 
						(short)(-m_pShowChild->GetXPosition()), 
						(short)(-m_pShowChild->GetYPosition()) ); 

		/* プレス処理 */
		if( m_pShowChild->LButtonPress( ulStatus, gptChild ) == TRUE ){
			m_pActiveChild = m_pShowChild;
			m_pOnLBPChild = m_pShowChild;
			return TRUE;
		}
	}
	return FALSE;
}

#ifdef _ENABLE_RBUTTON_
/*
 *
 *	<summary>		:	右マウスボタンプレス処理
 *
 *	<parameter>		:	(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;			:ポインティングデバイスの座標位置
 *						
 *
 *	<return>		:	FALSE:	マウスイベント消費しない
 *						TRUE:	マウスイベント消費する
 *
 *	<description>	:	オブジェクトに対する右マウスボタンプレス処理を行う。
 *						クライアント領域に対する右マウスボタンプレス処理が
 *						呼ばれる。
 *						マウスイベントを消費しない場合にはFALSEを、
 *						マウスイベントを消費する場合にはTRUEを返す。
 *
 *	<exception>		:	
 *						
 *
 *	<histroy>		:	作成/改定日	 担当者	改定内容
 *						2007/01/18	 孫諾	Ver.1.64.000 - 新規作成						
 */
long GCSVFrame::RButtonPress( unsigned long ulStatus, GPoint gptPoint )
{
	return OnRButtonPress( ulStatus, gptPoint );
}


/*
 *
 *	<summary>		:	クライアント領域右マウスボタンプレス処理
 *
 *	<parameter>		:	(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;	:ポインティングデバイスの座標位置
 *						
 *
 *	<return>		:	FALSE:	マウスイベント消費しない
 *						TRUE:	マウスイベント消費する
 *
 *	<description>	:	オブジェクトのクライアント領域に対する右マウス
 *						ボタンプレス処理を行う。
 *						マウスイベントを消費しない場合にはFALSEを、
 *						マウスイベントを消費する場合にはTRUEを返す。
 *
 *	<exception>		:	
 *						
 *
 *	<histroy>		:	作成/改定日	 担当者	改定内容
 *						2007/01/18	 孫諾	Ver.1.64.000 - 新規作成	
 */
long GCSVFrame::OnRButtonPress( unsigned long ulStatus, GPoint gptPoint )
{
	GRect grChild;
	GPoint gptChild;

	/* 表示パネルがあるか確認 */
	if( m_pShowChild == NULL ){
		/* ない */
		return FALSE;
	}

	/* マウス座標が表示パネル内にあるか確認する */
	grChild = m_pShowChild->GetBounds();
	if( GRPointInRect( &gptPoint, &grChild ) == FALSE ){
		return FALSE;
	}

	/* オブジェクトが有効か確認する */
	if( m_pShowChild->GetEnableStatus() == TRUE ){
		/* 有効状態 */
		/* 子オブジェクトの左上を原点として変換 */
		gptChild = gptPoint;
		GPTOffsetPoint( &gptChild, 
						(short)(-m_pShowChild->GetXPosition()), 
						(short)(-m_pShowChild->GetYPosition()) ); 

		/* プレス処理 */
		if( m_pShowChild->RButtonPress( ulStatus, gptChild ) == TRUE ){
			m_pOnRBPChild = m_pShowChild;
			return TRUE;
		}
	}
	return FALSE;
}
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */

/* 表示原点移動 >> */
/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	表示原点位置設定
 *
 *	<parameter>		:	(i)GPoint *pPosition;	:表示原点位置
 *
 *	<return>		:	なし
 *
 *	<description>	:	ビューフレームの表示原点位置を設定する。
 */
void GCSVFrame::SetViewPosition( GPoint *pPosition )
{
	GRect grBounds;
	GCBaseWindow* pChild;
	GCBaseWindowList *pChildList;

#ifdef CHECK_PARAMETER
	if (pPosition == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif

	// X座標の設定
	if( pPosition->nX < 0 ){
		m_nViewX = 0;	
	}else if( pPosition->nX > ( 32767 - m_nWidth + 1 )  ){
		m_nViewX = (short)(32767 - m_nWidth + 1);
	}else{
	m_nViewX = pPosition->nX;
	}

	// Y座標の設定
	if( pPosition->nY < 0 ){
		m_nViewY = 0;	
	}else if( pPosition->nY > ( 32767 - m_nHeight + 1 )  ){
		m_nViewY = (short)(32767 - m_nHeight + 1);
	}else{
	m_nViewY = pPosition->nY;
	}

	GRSetRect( &grBounds, (short)(-m_nViewX), (short)(-m_nViewY), (short)(m_nWidth - 1), (short)(m_nHeight - 1) );

	pChildList = GetChildList();

	/* リストの検索位置を初期化 */
	if( pChildList->FindFirstItem() == FALSE )
		return;

	/* リストの検索処理 */
	while( pChildList->FindNextItem( &pChild ) == TRUE ){
		pChild->SetBounds( &grBounds );
	}

	AddRefreshRect( NULL, GW_REFRESH_BGERASE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	表示原点位置取得
 *
 *	<parameter>		:	(o)GPoint *pPosition;	:表示原点位置を格納する変数へのポインタ
 *
 *	<return>		:	なし
 *
 *	<description>	:	ビューフレームの表示原点位置を取得する。
 */
void GCSVFrame::GetViewPosition( GPoint *pPosition )
{
#ifdef CHECK_PARAMETER
	if (pPosition == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif
	pPosition->nX = m_nViewX;
	pPosition->nY = m_nViewY;
}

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
void GCSVFrame::AddDirtyRect(	GRect *pRefreshRect, 
									short fErase )
{
	GRect grClient;
	GRect grRefresh;
	GPoint gptPos;
	GCBaseWindow *pParent;

	if( pRefreshRect != NULL ){
		grClient = GetClientRect();
		if( GRInceptRect( &grClient, pRefreshRect, &grRefresh ) == FALSE ){
			return;
		}
	}

	SetStyleStatus( GW_STYLE_REDRAW, TRUE );
#ifdef	_MULTI_DIRTY_RECT_
	if( pRefreshRect == NULL ){
		GetBounds( &grRefresh );
		GDRAddDirtyRect( &m_gdrRefresh, &grRefresh, fErase );
    }else{
		grRefresh = *pRefreshRect;
		GDRAddDirtyRect( &m_gdrRefresh, pRefreshRect, fErase );
    }
#else //_MULTI_DIRTY_RECT_
	if( fErase != GW_REFRESH_BGNOERASE ){
		SetStyleStatus( GW_STYLE_DRAWFORCE, TRUE );
	}

	if( pRefreshRect == NULL ){
		grRefresh = GetClientRect();
	}else{
		grClient = GetClientRect();
		GRInceptRect( &grClient, pRefreshRect, &grRefresh );
	}
#endif//_MULTI_DIRTY_RECT_

	pParent = GetParent();
	if( pParent != NULL ){
		GetPosition( &gptPos );
		GROffsetRect( &grRefresh, gptPos.nX, gptPos.nY );
		GetParent()->AddDirtyRect( &grRefresh, fErase );
	}
}

#ifndef	_DISABLE_GLAYER_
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
void GCSVFrame::AddDirtyRectLayer(	unsigned short usLayerID, 
										GRect *pRefreshRect, 
										short fErase )
{
	GRect grClient;
	GRect grRefresh;
	GPoint gptPos;
	GCBaseWindow *pParent;

	if( pRefreshRect != NULL ){
		grClient = GetClientRect();
		if( GRInceptRect( &grClient, pRefreshRect, &grRefresh ) == FALSE ){
			return;
		}
	}

	SetRedrawStatusLayer( usLayerID, TRUE );
#ifdef	_MULTI_DIRTY_RECT_
	if( pRefreshRect == NULL ){
		GetBounds( &grRefresh );
		GDRAddDirtyRect( &m_gdrRefreshLayer[usLayerID-1], &grRefresh, fErase );
    }else{
		grRefresh = *pRefreshRect;
		GDRAddDirtyRect( &m_gdrRefreshLayer[usLayerID-1], pRefreshRect, fErase );
    }
#else //_MULTI_DIRTY_RECT_
	if( fErase != GW_REFRESH_BGNOERASE ){
		SetDrawForceStatusLayer( usLayerID, TRUE );
	}

	if( pRefreshRect == NULL ){
		grRefresh = GetClientRect();
	}else{
		grClient = GetClientRect();
		GRInceptRect( &grClient, pRefreshRect, &grRefresh );
	}
#endif//_MULTI_DIRTY_RECT_

	pParent = GetParent();
	if( pParent != NULL ){
		GetPosition( &gptPos );
		GROffsetRect( &grRefresh, gptPos.nX, gptPos.nY );
		GetParent()->AddDirtyRectLayer( usLayerID, &grRefresh, fErase );
	}
}
#endif /* _DISABLE_GLAYER_ */

/* 表示原点移動 << */

/*
 *	<histroy>		:  1.00    関数作成	
 *
 *	<summary>		:	オブジェクト表示後処理
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトの表示処理後に呼び出される関数。
 *						初回表示後の呼び出しか確認し、初回表示時には
 *						OnActiveを呼出す。
 */
void GCSVFrame::Active()
{

	GCFrame::Active();

	if( m_pActiveChild ){
		m_pActiveChild->Active();
	}
}
