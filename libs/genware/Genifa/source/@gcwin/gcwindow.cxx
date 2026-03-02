#include "gcwindow.hpp"
#include "gcscreen.hpp"
#include "gprivate.h"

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
GCWindow::GCWindow()
{
	m_usType = GWINDOW;
	
	m_pPanel = NULL;
	m_pOnLBPPanel = NULL;
	m_pOnRBPPanel = NULL;
	m_nRetValue = 0;

	m_fChangeLocale = FALSE;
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
GCWindow::~GCWindow()
{
	GCWGetScreen()->SetWindowPlane( m_ucMemorySpacePlane, 0 );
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
 *						ウィンドウでは無処理である。
 */
GCClassMP( GCWindow )
//イベントサーチ機能 ILC >>
//GCInheritMP( GCBaseWindow )
		default:
			{
				int nRet;
				GCPanel *pPanel;
				// 親オブジェクトの処理を実施
				nRet = GCBaseWindow::MessageProcedure( usMessage, lLParam, lUParam );
				if( nRet != -1 ){
					// 戻り値が-1でない場合は処理を実行済みのためリターン
					return nRet;
				}

				pPanel = GetPanel();
				/* パネルのイベントサーチ */
				if( pPanel ){
					nRet = pPanel->MessageProcedure( usMessage, lLParam, lUParam ); 
					if( nRet != -1 ){
						// 戻り値が-1でない場合は処理を実行済みのためリターン
						return nRet;
					}
				}
			}
			break;
	}
	return -1;
}
//イベントサーチ機能 ILC  <<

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
 *						ウィンドウでは無処理である。
 */
GCClassCBMP( GCWindow )
GCEndClassCBMP();

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	タイトルバー有無の状態設定
 *
 *	<parameter>		:	(i)short fStatus;	:タイトルバー有無の状態
 *												FALSE:	なし
 *												TRUE:	あり
 *
 *	<return>		:	なし
 *
 *	<description>	:	ウィンドウのタイトルバー有無を設定する。
 *						有無を切替えた場合、そのオブジェクトの領域を
 *						再描画領域として登録する。
 */
void GCWindow::SetTitleBarStatus( short fStatus )
{
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( GetStyleStatus( GWINDOW_STYLE_TITLEBAR) == fStatus ){
		return;
	}
#endif
	SetStyleStatus( GWINDOW_STYLE_TITLEBAR, fStatus );

	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, GW_REFRESH_BGERASE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	タイトルバー有無の状態取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	FALSE:	なし
 *						TRUE:	あり
 *
 *	<description>	:	タイトルバーの有無状態を取得する。
 */
short GCWindow::GetTitleBarStatus()
{
	return GetStyleStatus( GWINDOW_STYLE_TITLEBAR );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	クローズボタン有無の状態設定
 *
 *	<parameter>		:	(i)short fStatus;	:クローズボタン有無の状態
 *												FALSE:	なし
 *												TRUE:	あり
 *
 *	<return>		:	なし
 *
 *	<description>	:	ウィンドウのクローズボタン有無を設定する。
 *						有無を切替えた場合、そのオブジェクトの領域を
 *						再描画領域として登録する。
 */
void GCWindow::SetCloseButtonStatus( short fStatus )
{
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( GetStyleStatus( GWINDOW_STYLE_CLOSEBUTTON) == fStatus ){
		return;
	}
#endif
	SetStyleStatus( GWINDOW_STYLE_CLOSEBUTTON, fStatus );

	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, GW_REFRESH_BGERASE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	クローズボタン有無の状態取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	FALSE:	なし
 *						TRUE:	あり
 *
 *	<description>	:	クローズボタンの有無状態を取得する。
 */
short GCWindow::GetCloseButtonStatus()
{
	return GetStyleStatus( GWINDOW_STYLE_CLOSEBUTTON );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	ウィンドウ枠有無の状態設定
 *
 *	<parameter>		:	(i)short fStatus;	:ウィンドウ枠有無の状態
 *												FALSE:	なし
 *												TRUE:	あり
 *
 *	<return>		:	なし
 *
 *	<description>	:	ウィンドウ枠有無を設定する。
 *						有無を切替えた場合、そのオブジェクトの領域を
 *						再描画領域として登録する。
 */
void GCWindow::SetEdgeStatus( short fStatus )
{
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( GetStyleStatus( GWINDOW_STYLE_EDGE) == fStatus ){
		return;
	}
#endif
	SetStyleStatus( GWINDOW_STYLE_EDGE, fStatus );

	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, GW_REFRESH_BGERASE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	ウィンドウ枠有無の状態取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	FALSE:	なし
 *						TRUE:	あり
 *
 *	<description>	:	ウィンドウ枠の有無状態を取得する。
 */
short GCWindow::GetEdgeStatus()
{
	return GetStyleStatus( GWINDOW_STYLE_EDGE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	プロパティ設定の取り込み
 *
 *	<parameter>		:	(i)const GBaseWindowProperty *pImport;
 *											:プロパティ構造体へのポインタ
 *											 GWindowProperty*をキャストして
 *											 渡すこと。
 *
 *	<return>		:	FALSE:	取込失敗
 *						TRUE:	取込成功
 *
 *	<description>	:	プロパティ設定をGCWindowオブジェクトの設定とし
 *						て取り込む。
 *						インタフェースとしては、GBaseWindowProperty*だが、
 *						関数内でGWindowProperty*にキャストしている。
 *						引数にはGWindowProperty*をGBaseWindowProperty*に
 *						変更して渡すこと。
 *
 *	<exception>		:	pImportがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GCWindow::ImportProperty( const GBaseWindowProperty *pImport )
{
	GWindowProperty *pProperty;

#ifdef CHECK_PARAMETER
	if (pImport == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif

	/* 親クラスのImportPropertyを呼び出し、親クラスのメンバを設定 */
	if( GCBaseWindow::ImportProperty( pImport ) == FALSE ){
		return FALSE;
	}
	
	/* GWindowPropertyにキャスト */
	pProperty = (GWindowProperty*)pImport;

	m_usStringID = pProperty->usStringID;	/* タイトル文字列 */

	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	プロパティ設定の排出(使用禁止)
 *
 *	<parameter>		:	(o)GBaseWindowProperty *pExport;
 *											:プロパティ構造体へのポインタ
 *											 GWindowProperty*をキャストして
 *											 渡すこと。
 *
 *	<return>		:	なし
 *
 *	<description>	:	GCWindowオブジェクトの設定をプロパティ構造体に
 *						排出する。
 *						インタフェースとしては、GBaseWindowProperty*だが、
 *						関数内でGWindowProperty*にキャストしている。
 *						引数にはGWindowProperty*をGBaseWindowProperty*に
 *						変更して渡すこと。
 *
 *	<exception>		:	pExportがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCWindow::ExportProperty( GBaseWindowProperty *pExport )
{	
	GWindowProperty *pProperty;
	
#ifdef CHECK_PARAMETER
	if (pExport == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif

	/* 親クラスのExportPropertyを呼び出し、親クラスのメンバを取得 */
	GCBaseWindow::ExportProperty( pExport );

	/* GWindowPropertyにキャスト */
	pProperty = (GWindowProperty*)pExport;

	pProperty->usStringID = m_usStringID;	/* タイトル文字列 */
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	GCPanelの関連付け
 *
 *	<parameter>		:	GCPanel *pPanel;	:関連付けするGCPanelクラスへのポインタ
 *
 *	<return>		:	関連付けされていたGCPanelオブジェクトへのポインタ。
 *
 *	<description>	:	ウィンドウとして表示するGCPanelオブジェクトを
 *						ウィンドウに関連付けする。
 *
 *	<exception>		:	pNewPanelがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:NULL
 */
GCPanel *GCWindow::AttachPanel( GCPanel *pNewPanel )
{
	GCPanel *pOldPanel;

#ifdef CHECK_PARAMETER
	if (pNewPanel == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return NULL;
	}
#endif

	/* パネル入れ替え */
	pOldPanel = m_pPanel;
	m_pPanel = pNewPanel;
	
	/* 左マウスプレスオブジェクトが削除されるオブジェクトならば、NULLに */
	if( m_pOnLBPPanel == pOldPanel ){
		 m_pOnLBPPanel = NULL;
	}

	return pOldPanel;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	関連付けされたGCPanelオブジェクトの取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<description>	:	ウィンドウに関連付けされたGCPanelオブジェクトの
 *						取得を行う。
 */
GCPanel *GCWindow::GetPanel()
{
	return m_pPanel;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	描画処理
 *
 *	<parameter>		:	(i)GCWDC *pDC:	;描画コンテキスト
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのGM_PAINTメッセージに対する描画処理を
 *						行う。
 *						GCWindowでは、
 *						クライアント領域の描画呼び出し
 *						を行う。
 *
 *	<exception>		:	pDCがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCWindow::Paint( GCWDC *pDC )
{
#ifdef CHECK_PARAMETER
	if (pDC == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif

	OnDraw( pDC );

	if( m_nActive == 0 ){
		m_nActive = 1;
	}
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
 *	<description>	:	オブジェクトのクライアント領域の描画処理を行う。
 *						GCWindowオブジェクトでは、関連付けされている
 *						GCPanelオブジェクトを描画処理を呼び出している。
 *
 *	<exception>		:	pDCがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *
 *	<histroy>		:	作成/改定日	 担当者	改定内容
 *						2007/01/17	 孫諾	Ver.1.64.000 - 関数改造
 */
void GCWindow::OnDraw( GCWDC *pDC )
{
	GRect		grEdge;					/* 立体枠領域格納変数へのポインタ		*/
	GRect		grTitleBar;				/* タイトルバー領域格納変数へのポインタ	*/
	GRect		grCloseButton;			/* 終了ボタン領域格納変数へのポインタ	*/
	GRect		grPanel;				/* パネル領域格納変数へのポインタ		*/

#if		(_USE_OUTPUT_SELECT_ != 0)
	HGDRAW			hDraw;				/* 描画ハンドル				*/
	GCScreen		*pScreen = NULL;	/* スクリーンオブジェクト	*/
	short			nOutput  = 0;		/* ループカウンタ			*/
	unsigned short	usBit	 = 0;		/* ビット操作用ワーク		*/
#endif/*(_USE_OUTPUT_SELECT_ != 0)*/

#ifdef CHECK_PARAMETER
	if (pDC == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif

#if		(_USE_OUTPUT_SELECT_ == 0)
	/* ウィンドウフレーム(矩形枠,タイトルバー,etc.)描画	*/
	DrawWindowFrame( pDC );
#else /*(_USE_OUTPUT_SELECT_ == 0)*/

/* スクリーンオブジェクトを取得	*/
	pScreen = GCWGetScreen();

	/* 描画ハンドルを取得			*/
	hDraw = pDC->GetHGDRAW();

	usBit = 0x0001;
	for( nOutput = 0; nOutput < 16; nOutput++ ) {
		if( pScreen->usUniqueOutput & usBit ) {
			/* 描画先フレームバッファを変更する	*/
			GDSelectFrameBuffer( hDraw, nOutput );
			/* ウィンドウフレーム(矩形枠,タイトルバー,etc.)描画	*/
			DrawWindowFrame( pDC );
		}
		usBit <<= 1;
	}
#endif/*(_USE_OUTPUT_SELECT_ == 0)*/
	
	/* クライアント領域の矩形座標を取得		*/
	GetPartRect( &grEdge, &grTitleBar, &grCloseButton, &grPanel );

	/* 管理するパネル描画 */
	GetPanel()->SetBounds( &grPanel );
	DrawPanel( pDC );
}


/*
 *	<summary>		:	ウィンドウ枠描画処理
 *
 *	<parameter>		:	(i)GWDC *pDC;		:描画コンテキスト
 *						
 *
 *	<return>		:	なし
 *
 *	<description>	:	従来GWindow_OnDraw内で実行していたウィンドウ枠(矩形枠・
 *						タイトルバー)描画処理を本関数に独立させる。
 *
 *	<histroy>		:	作成/改定日	 担当者	改定内容
 *						2007/01/17	 孫諾	Ver.1.64.000 - 新規作成
 *
 */
 void GCWindow::DrawWindowFrame( GCWDC *pDC )
 {
	HGDRAW		hDraw;			/* 描画ハンドル							*/
	HGFONT		hFont;			/* フォントハンドル						*/
	GRect		grInside;		/*										*/
	GRect		grEdge;			/* 立体枠領域格納変数へのポインタ			*/
	GRect		grTitleBar;		/* タイトルバー領域格納変数へのポインタ	*/
	GRect		grCloseButton;	/* 終了ボタン領域格納変数へのポインタ		*/
	GRect		grPanel;		/* パネル領域格納変数へのポインタ			*/
	GBorder		gbBorder;		/*										*/
	GCaption	gcCaption = {0, GCAPTION_POS_LEFT, GCAPTION_POS_CENTER, 1, 0, 0, 0};
								/*										*/

	/* 描画ハンドル取得	*/
	hDraw = pDC->GetHGDRAW();

	GetPartRect( &grEdge, &grTitleBar, &grCloseButton, &grPanel );

#ifndef	_DISABLE_GLAYER_
	if( ( GCWGetScreen()->GetLayerStatus() == FALSE && GetStyleStatus( GW_STYLE_DRAWFORCE ) == TRUE ) 
		  || ( GCWGetScreen()->GetLayerStatus() == TRUE  && GetDrawForceStatusLayer( pDC->GetLayer() ) == TRUE ) ) {
#else /*_DISABLE_GLAYER_*/
	if( GetStyleStatus( GW_STYLE_DRAWFORCE ) == TRUE ){ 
#endif/*_DISABLE_GLAYER_*/

		/* ウィンドウ枠表示 */
		if( GetEdgeStatus() == TRUE ){
#ifndef	_DISABLE_GLAYER_
			if( GCWGetScreen()->GetLayerStatus() == TRUE 
				&& pDC->GetLayer() != GCBaseWindow::m_usLayerID ){
				GLayer glParam;
				GDGetLayerParam( hDraw, &glParam );
				GDSetPenColor( hDraw, glParam.gcTransparentColor );
				GDSetFillAttribute( hDraw, NO_DRAW, NO_DRAW_COLOR, NO_DRAW_COLOR );
				GDDrawRect( hDraw, &grEdge );
			}else{
#endif/*_DISABLE_GLAYER_*/
/* 色空間 */
#ifndef	_DISABLE_GLAYER_
				gbBorder = *GRCLoadBorder( GCWGetScreen()->GetID(), GCBaseWindow::m_usLayerID, GCWGetScreen()->GetSystemBorderID( GCBaseWindow::m_usLayerID ) );
#else
				gbBorder = *GRCLoadBorder( 1, 1, GCWGetScreen()->GetSystemBorderID( 1 ) );
#endif/*_DISABLE_GLAYER_*/
/* 色空間 */
				gbBorder.gcLineColor = NO_DRAW_COLOR;
				gbBorder.nSize = 1;
				GDDrawRectBorder( hDraw, &grEdge, NULL, &gbBorder, FALSE );
#ifndef	_DISABLE_GLAYER_
			}
#endif/*_DISABLE_GLAYER_*/
		}

		/* タイトルバー表示 */
		if( GetTitleBarStatus() == TRUE ){
#ifndef	_DISABLE_GLAYER_
			if( GCWGetScreen()->GetLayerStatus() == TRUE 
				&& pDC->GetLayer() != GCBaseWindow::m_usLayerID ){
				GLayer glParam;
				GDGetLayerParam( hDraw, &glParam );
				GDSetPenColor( hDraw, NO_DRAW_COLOR );
				GDSetFillColor( hDraw, 
								glParam.gcTransparentColor, 
								glParam.gcTransparentColor );
				/* 描画 */
				GDDrawRect( hDraw, &grTitleBar );
			}else{
#endif/*_DISABLE_GLAYER_*/
				GDSetPenSize( hDraw, 1, 1 );
/* 色環境 2007/06/14 >> */
#ifndef	_DISABLE_GLAYER_
				GDSetPenColor( hDraw, GCWGetScreen()->GetSystemBackColor( GetLayerID() ) );
#else
				GDSetPenColor( hDraw, GCWGetScreen()->GetSystemBackColor( 0 ) );
#endif
/* 色環境 2007/06/14 << */
				GDSetFillColor( hDraw, 
/* 色環境 2007/06/14 >> */
#ifndef	_DISABLE_GLAYER_
								GCWGetScreen()->GetSystemActiveColor( GetLayerID() ), 
								GCWGetScreen()->GetSystemInactiveColor( GetLayerID() ) );
#else
								GCWGetScreen()->GetSystemActiveColor( 0 ), 
								GCWGetScreen()->GetSystemInactiveColor( 0 ) );
#endif
/* 色環境 2007/06/14 << */
				if( GetFocusStatus() == TRUE ) {
					GDSetFillPattern( hDraw, FILL_FORE_COLOR );
				}else{
					GDSetFillPattern( hDraw, FILL_BACK_COLOR );
				}
				/* 描画 */
				GDDrawRect( hDraw, &grTitleBar );

				/* システム前景色設定 */
/* 色環境 2007/06/14 >> */
#ifndef	_DISABLE_GLAYER_
				GDSetPenColor( hDraw, 
							   GCWGetScreen()->GetSystemForeColor( GetLayerID() ) );
#else
				GDSetPenColor( hDraw, 
							   GCWGetScreen()->GetSystemForeColor( 0 ) );
#endif
/* 色環境 2007/06/14 << */

				/* タイトル文字列描画 */
				/* システムフォント設定 */
				hFont = GDSetSimpleFontResource( hDraw, GCWGetScreen()->GetSystemFontID() );
				if(hFont != NULL) {
/* 色環境 2007/06/14 >> */
#ifndef	_DISABLE_GLAYER_
					gcCaption.gcColor = GCWGetScreen()->GetSystemForeColor( GetLayerID() );
#else
					gcCaption.gcColor = GCWGetScreen()->GetSystemForeColor( 0 );
#endif
/* 色環境 2007/06/14 << */
					/* 文字列描画 */
					GDSetTextMode( hDraw, GTEXTMODE_TYPE_TRANS );
					GDDrawCaptionStringResource( hDraw, &grTitleBar, &gcCaption, m_usStringID );
				}

				/* 終了ボタン表示 */
				GDSetPenSize( hDraw, 1, 1 );
				if( GetCloseButtonStatus() == TRUE ) {
					/* 終了ボタン枠描画 */
					GDDrawRectBorder( hDraw, &grCloseButton, &grInside, &gbBorder, FALSE );
					GDSetPenColor( hDraw, NO_DRAW_COLOR );
/* 色環境 2007/06/14 >> */
#ifndef	_DISABLE_GLAYER_
					GDSetFillAttribute( hDraw, 
										FILL_BACK_COLOR, 
										GCWGetScreen()->GetSystemForeColor( GetLayerID() ), 
										GCWGetScreen()->GetSystemBackColor( GetLayerID() ) );
#else
					GDSetFillAttribute( hDraw, 
										FILL_BACK_COLOR, 
										GCWGetScreen()->GetSystemForeColor( 0 ), 
										GCWGetScreen()->GetSystemBackColor( 0 ) );
#endif
/* 色環境 2007/06/14 << */
					GDDrawRect( hDraw, &grInside );

					/* ×描画 */
/* 色環境 2007/06/14 >> */
#ifndef	_DISABLE_GLAYER_
					GDSetPenColor( hDraw, GCWGetScreen()->GetSystemForeColor( GetLayerID() ) );
#else
					GDSetPenColor( hDraw, GCWGetScreen()->GetSystemForeColor( 0 ) );
#endif
/* 色環境 2007/06/14 << */
					GDMoveTo( hDraw, (short)(grInside.nXmin + 1),(short)(grInside.nYmin + 1 ));
					GDLineTo( hDraw, (short)(grInside.nXmax - 1),(short)(grInside.nYmax - 1 ));
					GDMoveTo( hDraw, (short)(grInside.nXmin + 1),(short)(grInside.nYmax - 1 ));
					GDLineTo( hDraw, (short)(grInside.nXmax - 1),(short)(grInside.nYmin + 1 ));
				}

				if(hFont != NULL) {
					GFReleaseFont( hFont );								  /* 開放 */
				}
#ifndef	_DISABLE_GLAYER_
			}
#endif/*_DISABLE_GLAYER_*/
		}
	}

	return;
 }


/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	関連付けしているGCPanelオブジェクト描画処理
 *
 *	<parameter>		:	(i)GCWDC *pDC:	;描画コンテキスト
 *
 *	<return>		:	なし
 *
 *	<description>	:	GCWindowオブジェクトに関連付けしているGCPanel
 *						オブジェクトの描画処理を行う。
 *
 *	<exception>		:	pDCがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCWindow::DrawPanel( GCWDC *pDC )
{
	GCPanel *pPanel = NULL;
//	GRect grBounds;

#ifdef CHECK_PARAMETER
	if (pDC == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif

	/* 関連付けされているパネルオブジェクト取得 */
	pPanel = GetPanel();
	if( NULL == pPanel ){
		return;
	}
	
	//if( GetDrawForceStatus() == TRUE ){
	//	pPanel->SetDrawForceStatus(TRUE);
	//}
#ifndef	_DISABLE_GLAYER_
	if( GCWGetScreen()->GetLayerStatus() == TRUE ){
		if( GetDrawForceStatusLayer( pDC->GetLayer() ) == TRUE ){
			pPanel->SetDrawForceStatusLayer( pDC->GetLayer(), TRUE );
		}
	}else{
#endif /* _DISABLE_GLAYER_ */
		if( GetStyleStatus( GW_STYLE_DRAWFORCE ) == TRUE ){
			pPanel->SetDrawForceStatus(TRUE);
		}
#ifndef	_DISABLE_GLAYER_
	}
#endif /* _DISABLE_GLAYER_ */

	/* パネルが表示上対価確認 */
	if( pPanel != NULL &&  pPanel->GetVisibleStatus() == TRUE ){
//		grBounds = pPanel->GetBounds();
		/* オブジェクトの左上を原点とする */
		pDC->OffsetOrigin( (short)(-pPanel->GetXPosition()), (short)(-pPanel->GetYPosition()) );
		pPanel->Paint( pDC );
		/* オブジェクトの左上を原点とする */
		pDC->OffsetOrigin( pPanel->GetXPosition(), pPanel->GetYPosition() );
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
long GCWindow::MouseMove( long ulStatus, GPoint gptPoint )
{
	GPoint	gptChild;
	GRect	grPanel;

	if( m_pPanel != NULL ){
		grPanel = m_pPanel->GetBounds();
		if( GRPointInRect( &gptPoint, &grPanel ) ){
			if( m_pPanel->GetEnableStatus() ){
				/* オブジェクトの左上を原点とする */
				gptChild = gptPoint;
				GPTOffsetPoint( &gptChild, 
								(short)(-m_pPanel->GetXPosition()), 
								(short)(-m_pPanel->GetYPosition()) );

				m_pPanel->MouseMove( ulStatus, gptChild );
				return TRUE;
			}
		}
		if( m_pPanel->GetConsumableStatus() ){
			return TRUE;
		}
	}
	return FALSE;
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
long GCWindow::OnMouseMove( long ulStatus, GPoint gptPoint )
{
	return TRUE;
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
long GCWindow::OnNcMouseMove( long ulStatus, GPoint gptPoint )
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
long GCWindow::LButtonPress( unsigned long ulStatus, GPoint gptPoint )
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
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのクライアント領域に対する左マウス
 *						ボタンプレス処理を行う。GCWindowオブジェクトでは
 *						関連付けされたGCPanelオブジェクトに対する処理
 *						を呼び出している。
 */
long GCWindow::OnLButtonPress( unsigned long ulStatus, GPoint gptPoint )
{
	GRect grEdge,grTitleBar,grCloseButton,grPanel;
	GetPartRect( &grEdge, &grTitleBar, &grCloseButton, &grPanel );

	if( GetTitleBarStatus() == TRUE && GetCloseButtonStatus() == TRUE ){
		if( GRPointInRect( &gptPoint, &grCloseButton ) ){
			if( GetModalStatus() == FALSE ){
				Close();
			}else{
				EndModal( 0 );
			}
			return TRUE;
		}
	}

	if( GetPanel() != NULL ){
		GetPanel()->SetBounds( &grPanel );
		LButtonPressPanel( ulStatus, gptPoint );
	}
	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	関連付けされたGCPanelオブジェクト左マウスボタンプレス処理
 *
 *	<parameter>		:	(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;	:ポインティングデバイスの座標位置
 *
 *	<return>		:	なし
 *
 *	<description>	:	関連付けされたGCPanelオブジェクトに対するLButtonPress
 *						の処理を行う。
 */
long GCWindow::LButtonPressPanel( unsigned long ulStatus, GPoint gptPoint )
{
	GCPanel *pPanel;
	GPoint gptChild;
	GRect grPanel;
	long lReturnValue = TRUE;

	pPanel = GetPanel();
	if( pPanel != NULL ){
		grPanel = pPanel->GetBounds();
		if( GRPointInRect( &gptPoint, &grPanel ) ){
			if( pPanel->GetEnableStatus() == TRUE ){
				/* オブジェクトの左上を原点とする */
				gptChild = gptPoint;
				GPTOffsetPoint( &gptChild, (short)(-pPanel->GetXPosition()), (short)(-pPanel->GetYPosition()) );

				if( pPanel->PrePress( ulStatus, gptChild, &lReturnValue ) == TRUE ){
					pPanel->LButtonPress( ulStatus, gptChild );
				}

				m_pOnLBPPanel = pPanel;
			}
			return TRUE;
		}
		if( pPanel->GetConsumableStatus() == TRUE ){
			return TRUE;
		}
	}
	return FALSE;
}

/*	
 *
 *	<summary>		:	左マウスボタンリリース処理
 *
 *	<parameter>		:	(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;	:ポインティングデバイスの座標位置
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトに対する左マウスボタンリリース処理を行う。
 *						クライアント領域に対する左マウスボタンリリース処理が
 *						呼ばれる。
 *
 *	<histroy>		:	作成/改定日	 担当者	改定内容
 *						2007/01/18	 孫諾	Ver.1.64.000 - 新規作成	
 */
void GCWindow::LButtonRelease( unsigned long ulStatus, GPoint gptPoint )
{
	OnLButtonRelease( ulStatus, gptPoint );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	クライアント領域左マウス左ボタンリリース処理
 *
 *	<parameter>		:	(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;	:ポインティングデバイスの座標位置
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのクライアント領域に対する左マウス
 *						ボタンリリース処理を行う。GCScreenオブジェクト
 *						では関連付けされたGCPanelオブジェクトに対する
 *						処理を呼び出している。
 */
void GCWindow::OnLButtonRelease( unsigned long ulStatus, GPoint gptPoint )
{
	/* オブジェクトの左上を原点とする */
	if( m_pOnLBPPanel != NULL ){
		/* オブジェクトの左上を原点とする */
		GPTOffsetPoint( &gptPoint, (short)(-m_pOnLBPPanel->GetXPosition()), (short)(-m_pOnLBPPanel->GetYPosition()) );

		m_pOnLBPPanel->LButtonRelease( ulStatus, gptPoint );

		m_pOnLBPPanel = NULL;
	}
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
long GCWindow::RButtonPress( unsigned long ulStatus, GPoint gptPoint )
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
long GCWindow::OnRButtonPress( unsigned long ulStatus, GPoint gptPoint )
{
	RButtonPressPanel( ulStatus, gptPoint );
	return TRUE;
}


 /*
 *
 *	<summary>		:	右マウスボタンリリース処理
 *
 *	<parameter>		:	(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;	:ポインティングデバイスの座標位置
 *						
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトに対する右マウスボタンリリース処理を行う。
 *						クライアント領域に対する右マウスボタンリリース処理が
 *						呼ばれる。
 *
 *	<exception>		:	
 *						
 *						
 *	<histroy>		:	作成/改定日	 担当者	改定内容
 *						2007/01/18	 孫諾	Ver.1.64.000 - 新規作成	
 */
void GCWindow::RButtonRelease( unsigned long ulStatus, GPoint gptPoint )
{
	OnRButtonRelease( ulStatus, gptPoint );
}


 /*
 *
 *	<summary>		:	クライアント領域右マウスボタンリリース処理
 *
 *	<parameter>		:	(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;	:ポインティングデバイスの座標位置
 *						
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのクライアント領域に対する右マウス
 *						ボタンリリース処理を行う。
 *
 *	<exception>		:	
 *						
 *						
 *	<histroy>		:	作成/改定日	 担当者	改定内容
 *						2007/01/18	 孫諾	Ver.1.64.000 - 新規作成	
 */
void GCWindow::OnRButtonRelease( unsigned long ulStatus, GPoint gptPoint )
{
	if( m_pOnRBPPanel != NULL ){
		/* オブジェクトの左上を原点とする */
		GPTOffsetPoint( &gptPoint, 
						(short)( -m_pOnRBPPanel->GetXPosition() ), 
						(short)( -m_pOnRBPPanel->GetYPosition() ) );

		m_pOnRBPPanel->RButtonRelease( ulStatus, gptPoint );

		m_pOnRBPPanel = NULL;
	}
}


 /*
 *
 *	<summary>		:	関連付けされたGPanelオブジェクト左マウスボタンプレス処理
 *
 *	<parameter>		:	(i)unsigned long ulStatus;	:ボタンの押下状態
 *						(i)GPoint gptPoint;	:ポインティングデバイスの座標位置
 *						
 *
 *	<return>		:	FALSE:	処理失敗
 *						TRUE:	処理成功
 *
 *	<description>	:	関連付けされたGPanelオブジェクトに対するLButtonPressの
 *						処理を行う。
 *
 *	<exception>		:	
 *						
 *						
 *	<histroy>		:	作成/改定日	 担当者	改定内容
 *						2007/01/18	 孫諾	Ver.1.64.000 - 新規作成
 */
long GCWindow::RButtonPressPanel( unsigned long ulStatus, GPoint gptPoint )
{
	GPoint gptChild;
	GRect  grPanel;
	long lReturnValue = TRUE;

	if( m_pPanel != NULL ){
		grPanel = m_pPanel->GetBounds();
		if( GRPointInRect( &gptPoint, &grPanel ) ){
			if( m_pPanel->GetEnableStatus() ){
				/* オブジェクトの左上を原点とする */
				gptChild = gptPoint;
				GPTOffsetPoint( &gptChild, 
								(short)( -m_pPanel->GetXPosition() ), 
								(short)( -m_pPanel->GetYPosition() ) );

				if( m_pPanel->PrePress( ulStatus, gptChild, &lReturnValue ) ){
					m_pPanel->RButtonPress( ulStatus, gptChild );
				}

				m_pOnRBPPanel = m_pPanel;
				return TRUE;
			}
		}
		if( m_pPanel->GetConsumableStatus() ){
			return TRUE;
		}
	}
	return FALSE;
}
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	フォーカス設定処理
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトに対するフォーカス設定処理を行う。
 *						管理するパネルに対しフォーカスを当てる処理を行う。						
 */
void GCWindow::SetFocus()
{
	if( m_pPanel != NULL )
		GCWGetScreen()->ChangeFocus( m_pPanel );
	SetFocusStatus( TRUE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	ウィンドウ構成要素位置取得
 *
 *	<parameter>		:	(o)GRect *pEdge;		:立体枠領域格納変数へのポインタ
 *						(o)GRect *pTitleBar;	:タイトルバー領域格納変数へのポインタ
 *						(o)GRect *pCloseButton;:終了ボタン領域格納変数へのポインタ
 *						(o)GRect *pPanel;		:パネル領域格納変数へのポインタ
 *
 *	<return>		:	なし
 *
 *	<description>	:	ウィンドウを構成する要素の位置を取得する。
 *						ウィンドウ構成要素は、
 *							立体枠(pEdgeに格納)
 *							タイトルバー(pTitleBarに格納)
 *							終了ボタン(pCloseButtonに格納)
 *							パネル(pPanelに格納)
 *						である。
 *
 *	<exception>		:	pEdgeがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pTitleBarがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pCloseButtonがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pPanelがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCWindow::GetPartRect( GRect *pEdge, GRect *pTitleBar, GRect *pCloseButton, GRect *pPanel )
{
	short nTitleBarHeight;
	GRect grClient;
	GSimpleFont gsfFont;

#ifdef CHECK_PARAMETER
	if (pEdge == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif
#ifdef CHECK_PARAMETER
	if (pTitleBar == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif
#ifdef CHECK_PARAMETER
	if (pCloseButton == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif
#ifdef CHECK_PARAMETER
	if (pPanel == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif

	GetClientRect( &grClient );

	if( GetEdgeStatus() == TRUE ){
		*pEdge = grClient;
		GRResizeRect( &grClient, -GWINDOW_EDGE_SIZE, -GWINDOW_EDGE_SIZE );
	}

	if( GetTitleBarStatus() == TRUE ){
		*pTitleBar = grClient;
		gsfFont = *GRCLoadFont( GCWGetScreen()->GetSystemFontID() );
		nTitleBarHeight = GWINDOW_CLOSEBUTTON_HEIGHT;

		if( gsfFont.ucSize > GWINDOW_CLOSEBUTTON_HEIGHT ){
			nTitleBarHeight = (short)(gsfFont.ucSize + 4);
		}

		pTitleBar->nYmax = (short)min( pTitleBar->nYmin + nTitleBarHeight - 1, grClient.nYmax );
		grClient.nYmin = (short)min( grClient.nYmin + nTitleBarHeight, grClient.nYmax );

		if( GetCloseButtonStatus() == TRUE ){
			*pCloseButton = *pTitleBar;
			pCloseButton->nXmax = (short)max( pTitleBar->nXmax - 2, pTitleBar->nXmin );
			pCloseButton->nXmin = (short)max( pCloseButton->nXmax - GWINDOW_CLOSEBUTTON_WIDTH, pTitleBar->nXmin );
			pCloseButton->nYmin = (short)min( pTitleBar->nYmin + (nTitleBarHeight/2 - GWINDOW_CLOSEBUTTON_HEIGHT/2), pTitleBar->nYmax );
			pCloseButton->nYmax = (short)min( pCloseButton->nYmin + GWINDOW_CLOSEBUTTON_HEIGHT, pTitleBar->nYmax );
		}
	}

	*pPanel = grClient;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	子オブジェクト削除処理
 *
 *	<parameter>		:	(i)GCBaseWindow *pChild:	;削除する子オブジェクト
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
void GCWindow::DeleteChild( GCBaseWindow *pDeleteChild )
{
#ifdef CHECK_PARAMETER
	if (pDeleteChild == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif

	if( m_pPanel != NULL && m_pPanel == pDeleteChild ){
		Close();
	}
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	削除処理
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトの削除処理を行う。
 */
void GCWindow::Delete()
{

	/* フォーカスを持っていた場合、フォーカスを消滅させる */
	if( m_pPanel != NULL ){
		m_pPanel->Delete();
		delete m_pPanel;
	}

	GCBaseWindow::Delete();

}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	モーダルの状態設定
 *
 *	<parameter>		:	(i)short fStatus;	:ウィンドウのモーダル状態
 *												FALSE:	なし
 *												TRUE:	あり
 *
 *	<return>		:	なし
 *
 *	<description>	:	モーダルウィンドウの状態を設定する。
 */
void GCWindow::SetModalStatus( short fStatus )
{
	SetStyleStatus( GWINDOW_STYLE_MODAL, fStatus );
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	モーダルウィンドウの状態取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	FALSE:	なし
 *						TRUE:	あり
 *
 *	<description>	:	モーダルウィンドウの状態を取得する。
 */
short GCWindow::GetModalStatus()
{
	return GetStyleStatus( GWINDOW_STYLE_MODAL);
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	モーダルウィンドウの開始処理
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<description>	:	ウィンドウに対しモーダル開始を通知する。
 */
void GCWindow::BeginModal()
{
	SetModalStatus( TRUE );
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	モーダルウィンドウの終了処理
 *
 *	<parameter>		:	(i)short nRetValue;	:モーダルウィンドウ終了時の戻り値
 *
 *	<return>		:	なし
 *
 *	<description>	:	ウィンドウに対しモーダル終了を通知する。
 */
void GCWindow::EndModal( short nRetValue )
{
	m_nRetValue = nRetValue;
	SetModalStatus( FALSE );
}

/*
 *	<histroy>		:  1.00    T.Sota      関数作成		（2002/07/27)
 *
 *	<summary>		:	モーダルウィンドウの戻り値取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	モーダルウィンドウの戻り値
 *
 *	<description>	:	モーダルウィンドウ終了時に返す戻り値を取得する。
 */
short GCWindow::GetRetValue()
{
	return m_nRetValue;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	描画状態クリア
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトの描画状態をクリアする。
 */
void GCWindow::ClearDrawStatus()
{
	GCPanel *pPanel;

	GCBaseWindow::ClearDrawStatus();
	if( (pPanel = GetPanel()) != NULL ){
		pPanel->ClearDrawStatus();
	}
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	フォーカス状態設定
 *
 *	<parameter>		:	(i)short fStatus;	:フォーカスあり/なしの状態
 *												FALSE:	フォーカスなし
 *												TRUE:	フォーカスあり
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのフォーカス状態を設定する。
 */
void GCWindow::SetFocusStatus( short fStatus )
{
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( GetFocusStatus() == fStatus ){
		return;
	}
#endif
	SetStyleStatus( GW_STYLE_FOCUS, fStatus );

	if( GetTitleBarStatus() == TRUE ){
		GRect grEdge, grTitleBar, grCloseButton, grPanel;
		GetPartRect( &grEdge, &grTitleBar, &grCloseButton, &grPanel );
		/* 再描画領域登録(背景再描画あり) */
		AddRefreshRect( &grTitleBar, GW_REFRESH_BGERASE );
	}
}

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
void GCWindow::Active()
{
	GCBaseWindow::Active();

	/* パネルのActive呼び出し */
	if( m_pPanel ){
		m_pPanel->Active();
	}
}

/*
 *	<histroy>		:  1.00    関数作成	
 *
 *	<summary>		:	オブジェクトのDelete処理の最初に呼び出されるコールバック関数。
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトのDelete処理の最初に呼び出されるコールバック関数。
 */
void GCWindow::PreDelete()
{
	if( m_pPanel ){
		m_pPanel->PreDelete();
	}
}

/*
 *	<histroy>		:  1.00    関数作成	
 *
 *	<summary>		:	オブジェクトのKeyPress処理の最初に呼び出されるコールバック関数。
 *
 *	<parameter>		:	(i)unsigned short usKeyCode;	:仮想キーコード
 *						(i)unsigned long ulStatus;		:キー状態
 *						(o)long * pReturnValue;		:KeyPressの戻り値を格納する変数のポインタ
 *
 *	<return>		:	FALSE:	通常処理停止
 *						TRUE:	通常処理継続
 *
 *	<description>	:	オブジェクトのKeyPress処理の最初に呼び出されるコールバック処理。
 *						無処理としTRUEを返して終了。
 */
short GCWindow::PreKeyPress ( unsigned short usKeyCode, unsigned long ulStatus, long *pReturnValue)
{
	if( m_pPanel ){
		return m_pPanel->PreKeyPress( usKeyCode,ulStatus,pReturnValue );
	}

	return TRUE;
}

/*
 *	<histroy>		:  1.00    関数作成	
 *
 *	<summary>		:	オブジェクトのKeyRelease処理の最初に呼び出されるコールバック関数。
 *
 *	<parameter>		:	(i)unsigned short usKeyCode;	:仮想キーコード
 *						(i)unsigned long ulStatus;		:キー状態
 *
 *	<return>		:	FALSE:	通常処理停止
 *						TRUE:	通常処理継続
 *
 *	<description>	:	オブジェクトのKeyRelease処理の最初に呼び出されるコールバック処理。
 *						無処理としTRUEを返して終了。
 */
short GCWindow::PreKeyRelease( unsigned short usKeyCode, unsigned long ulStatus )
{
	if( m_pPanel ){
		return m_pPanel->PreKeyRelease( usKeyCode,ulStatus );
	}

	return TRUE;
}

/*
 *	<histroy>		:  1.00    関数作成	
 *
 *	<summary>		:	オブジェクトのLButtonPress処理の最初に呼び出されるコールバック関数。
 *
 *	<parameter>		:	(i)unsigned long ulStatus;	:状態
 *						(i)GPoint gptPoint;			:座標
 *						(o)long * pReturnValue;		:LButtonPressの戻り値を格納する変数のポインタ
 *
 *	<return>		:	FALSE:	通常処理停止
 *						TRUE:	通常処理継続
 *
 *	<description>	:	オブジェクトのLButtonPress処理の最初に呼び出されるコールバック処理。
 *						無処理としTRUEを返して終了。
 */
short GCWindow::PrePress( unsigned long ulStatus, GPoint gptPoint, long *pReturnValue)
{
	if( m_pPanel ){
		return m_pPanel->PrePress( ulStatus,gptPoint,pReturnValue );
	}
	return TRUE;
}

/*
 *	<histroy>		:  1.00    関数作成	
 *
 *	<summary>		:	オブジェクトのLButtonRelease処理の最初に呼び出されるコールバック関数。
 *
 *	<parameter>		:	(i)unsigned long ulStatus;	:状態
 *						(i)GPoint gptPoint;			:座標
 *
 *	<return>		:	FALSE:	通常処理停止
 *						TRUE:	通常処理継続
 *
 *	<description>	:	オブジェクトのLButtonRelease処理の最初に呼び出されるコールバック処理。
 *						無処理としTRUEを返して終了。
 */
short GCWindow::PreRelease( unsigned long ulStatus, GPoint gptPoint)
{
	if( m_pPanel ){
		return m_pPanel->PreRelease( ulStatus,gptPoint );
	}
	return TRUE;
}

/*
 *	<histroy>		:  1.00    関数作成	
 *
 *	<summary>		:	オブジェクトのPaint処理の最初に呼び出されるコールバック関数。
 *
 *	<parameter>		:	(i)GWDC *pDC;				:描画デバイスコンテキスト
 *
 *	<return>		:	FALSE:	通常処理停止
 *						TRUE:	通常処理継続
 *
 *	<description>	:	オブジェクトのPaint処理の最初に呼び出されるコールバック処理。
 *						無処理としTRUEを返して終了。
 */
short GCWindow::PrePaint( GCWDC *pDC )
{
	if( m_pPanel ){
		return m_pPanel->PrePaint( pDC );
	}
	return TRUE;
}

/*
 *	<summary>	:	ロケール変更があったことを通知する
 *
 *	<parameter>	:	なし
 *
 *	<return>	:	TRUE :ロケール変更あり
 *					FALSE:ロケール変更なし
 *
 *	<description>
 *				:	ロケール変更があったことを通知する関数
 *
 *					GFrameAnimationPanel_DrawChildlenから呼出され
 *					アニメーション用イメージキャッシュバッファを
 *					フラッシュするトリガーに使用される
 *
 *	<history>	:	'05.07.25	K. Hara		新規作成
 *
 */
short GCWindow::GetLocaleChangeStatus(void)
{
	if(m_fChangeLocale) {
		m_fChangeLocale = FALSE;
		return TRUE;
	}

	return FALSE;
}

/*
 *	<summary>	:	ロケール変更があったことを記録する
 *
 *	<parameter>	:	なし
 *
 *	<return>	:	なし
 *
 *	<description>
 *				:	ロケール変更があったことをGWindowオブジェクト内
 *					のメンバ変数m_fChangeLocaleに記録する
 *
 *	<history>	:	'05.07.25	K. Hara		新規作成
 *
 */
void GCWindow::SetLocaleChangeStatus(void)
{
	m_fChangeLocale = TRUE;
}

// GUIデータベース対応 >>
/*
 *	<histroy>		:  1.00    関数作成	
 *
 *	<summary>		:	GUIデータベース更新通知時に呼び出されるコールバック関数。
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<description>	:	パネルの更新通知のコールバックを呼び出す
 */
void GCWindow::OnUpdateDB( void* pParam )
{
	GetPanel()->OnUpdateDB( pParam );
}
// GUIデータベース対応 <<

#if		(_USE_MULTI_COORDINATE_ != 0)
/*
 *	<summary>		:	表示に使用する座標値の変更
 *
 *	<parameter>		:	(i)short nActive;		:使用する座標値番号(0～255)
 *
 *	<return>		:	TRUE :正常終了
 *						FALSE:異常終了(引数不正)
 *
 *	<description>	:	
 *
 *	<histroy>		:	作成/改定日	 担当者	改定内容
 *						2007/01/17	 孫諾	Ver.1.64.000 - 新規作成
 *
 */
short GCWindow::SetActiveCoordinate(short nActive)
{
#ifdef	CHECK_PARAMETER
	if( nActive < 0 || nActive > MAX_NUM_COORDINATE ) {
		int	nCondition = 1;
		GABORTERROR( nCondition, GERROR_BAD_PARAMETER );
		GDSetGlobalError( GERROR_BAD_PARAMETER );
		/* 異常終了		*/
		return FALSE;
	}
#endif/*CHECK_PARAMETER*/

	/* ウィンドウの座標値を変更する		*/
	GCBaseWindow::SetActiveCoordinate( nActive );

	/* パネルの座標値を変更する			*/
	m_pPanel->SetActiveCoordinate( nActive );

	/* 正常終了		*/
	return TRUE;
}
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/
