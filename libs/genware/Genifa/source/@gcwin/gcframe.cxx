#include "gcframe.hpp"
#include "gcscreen.hpp"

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
GCFrame::GCFrame()
{
	m_usType = GFRAME;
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
GCFrame::~GCFrame()
{
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	メッセージ処理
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
 *						フレームでは無処理である。
 */
GCClassMP( GCFrame )
GCInheritMP( GCPanel )

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	コールバックイベントメッセージプロシージ
 *
 *	<parameter>			(i)unsigned short usMessage;	イベントメッセージ
 *						(i)unsigned short usID;	子オブジェクトのID
 *						(i)long lLParam;		付加情報下位
 *						(i)long lUParam;		付加情報上位
 *
 *	<return>		:	-1:		対応するイベントが存在しない。
 *						0以上:	イベントに依存
 *
 *	<description>	:	外部からのコールバックメッセージの振り分けを行
 *						い、対応関数の呼び出しを行っている。
 *						フレームでは無処理である。
 */
GCClassCBMP( GCFrame )
GCEndClassCBMP();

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
long GCFrame::OnLButtonPress( unsigned long ulStatus, GPoint gptPoint )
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

		// 2004.08.05 mod by ILC GEN2ALL-40 >>
		pChild->AddRefreshRect( NULL, GW_REFRESH_BGERASE );
		// 2004.08.05 mod by ILC GEN2ALL-40 <<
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
long GCFrame::OnMouseMove( long ulStatus, GPoint gptPoint )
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
void GCFrame::AddDirtyRect(	GRect *pRefreshRect, 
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

