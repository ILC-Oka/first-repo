#include "gcpanel.hpp"
#include "gcscreen.hpp"
#include "gcshape.hpp"
#include "gclineshape.hpp"
#include <gprivate.h>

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
GCPanel::GCPanel()
{
	m_usType = GPANEL;

	m_pOnLBPChild = NULL;
	m_pOnRBPChild = NULL;
	m_pActiveChild = NULL;
	m_pBlinkControl = NULL;
	m_pScrollControl = NULL;
	m_ucBlinkStatus = 0;

	GDMZeroClear( &m_gdBackGroundDesign, sizeof(GDesign) );

#ifdef	_MULTI_DIRTY_RECT_
	/* クリッピング分割用	*/
	GDRClearDirtyRect( &m_gdrRefresh );
#ifndef	_DISABLE_GLAYER_
	for(int i = 0;i < MAX_LAYER_NUM; i++ ){
		GDRClearDirtyRect( &m_gdrRefreshLayer[i] );
	}
#endif /* _DISABLE_GLAYER_ */
#endif//_MULTI_DIRTY_RECT_

	/* 背景用ピクチャデータ初期化 */
	m_pPictureData = NULL;

	m_fChangeLocale = FALSE;

	/* 不感領域ベース値初期化 */
	m_usNoResponseBaseUp = 0;
	m_usNoResponseBaseDown = 0;
	m_usNoResponseBaseLeft = 0;
	m_usNoResponseBaseRight = 0;

	m_ucReleaseType = GSCREEN_RELEASE_TYPE_NORMAL;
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
GCPanel::~GCPanel()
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
 *						パネルでは無処理である。
 */
GCClassMP( GCPanel )
GCInheritMP( GCBaseWindow )

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	コールバックイベントメッセージプロシージャ
 *
 *	<parameter>			(i)unsigned short usMessage;	イベントメッセージ
 *						(i)unsigned short usID;	子オブジェクトのID
 *						(i)long lLParam;		付加情報下位
 *						(i)long lUParam;		付加情報上位
 *
 *	<return>		:	-1:		対応するイベントが存在しない。
 *						0以上:	イベントに依存
 *
 *	<description>	:	外部からのコールバックメッセージの振り分けを行い、
 *						対応関数の呼び出しを行っている。
 *						パネルでは無処理である。
 */
GCClassCBMP( GCPanel )
GCEndClassCBMP();

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	背景デザイン設定
 *
 *	<parameter>		:	(i)GDesign* pDesign;	:背景デザインへのポインタ
 *
 *	<return>		:	なし
 *
 *	<description>	:	背景デザインを設定する。
 *						設定後、パネルの領域を再描画領域として登録する。
 *
 *	<exception>		:	pDesignがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCPanel::SetBackGroundDesign( GDesign* pDesign )
{
#ifdef CHECK_PARAMETER
	if (pDesign == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	// 2004.08.04 mod by ILC GEN2ALL-37 >>
	// 引数のアドレスが内部変数のアドレスと一致するか確認
	if( &m_gdBackGroundDesign != pDesign ){
	// 2004.08.04 mod by ILC GEN2ALL-37 <<
	if( ( m_gdBackGroundDesign.gbBrush.nFillPattern == pDesign->gbBrush.nFillPattern) &&
		( m_gdBackGroundDesign.gbBrush.gcForeColor == pDesign->gbBrush.gcForeColor) &&
		( m_gdBackGroundDesign.gbBrush.gcBackColor == pDesign->gbBrush.gcBackColor) &&
		( m_gdBackGroundDesign.usImageID == pDesign->usImageID) ){
		return;
	}
	// 2004.08.04 mod by ILC GEN2ALL-37 >>
	}
	// 2004.08.04 mod by ILC GEN2ALL-37 <<
#endif
	m_gdBackGroundDesign = *pDesign;
	
	/* 再描画領域登録(背景再描画あり) */
	AddRefreshRect( NULL, GW_REFRESH_BGERASE );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	背景デザイン取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	背景デザインへのポインタ
 *
 *	<description>	:	背景デザインへのポインタを取得する。
 */
GDesign* GCPanel::GetBackGroundDesign()
{
	return &m_gdBackGroundDesign;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	プロパティ設定の取り込み
 *
 *	<parameter>		:	(i)const GBaseWindowProperty *pImport;
 *											:プロパティ構造体へのポインタ
 *											 GPanelProperty*をキャストして
 *											 渡すこと。
 *
 *	<return>		:	FALSE:	取込失敗
 *						TRUE:	取込成功
 *
 *	<description>	:	プロパティ設定をGCPanelオブジェクトの設定として取り込む。
 *						インタフェースとしては、GBaseWindowProperty*だが、
 *						関数内でGPanelProperty*にキャストしている。
 *						引数にはGPanelProperty*をGBaseWindowProperty*に
 *						変更して渡すこと。
 *
 *	<exception>		:	pImportがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GCPanel::ImportProperty( const GBaseWindowProperty *pImport )
{
	GPanelProperty *pProperty;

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

	/* GPanelPropertyにキャスト */
	pProperty = (GPanelProperty*)pImport;

	memcpy( &m_gdBackGroundDesign, &pProperty->gdBackGroundDesign, 
													sizeof(GDesign));
													/* 背景デザイン */
	m_lBlinkOffInterval = pProperty->lBlinkOffInterval;
	m_lBlinkOnInterval = pProperty->lBlinkOnInterval;

	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	プロパティ設定の排出(使用禁止)
 *
 *	<parameter>		:	(o)GBaseWindowProperty *pExport;
 *											:プロパティ構造体へのポインタ
 *											 GPanelProperty*をキャストして
 *											 渡すこと。
 *
 *	<return>		:	なし
 *
 *	<description>	:	GCPanelオブジェクトの設定をプロパティ構造体に
 *						排出する。
 *						インタフェースとしては、GBaseWindowProperty*だが、
 *						関数内でGPanelProperty*にキャストしている。
 *						引数にはGPanelProperty*をGBaseWindowProperty*に
 *						変更して渡すこと。
 *
 *	<exception>		:	pExportがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCPanel::ExportProperty( GBaseWindowProperty *pExport )
{	
	GPanelProperty *pProperty;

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

	/* GPanelPropertyにキャスト */
	pProperty = (GPanelProperty*)pExport;

	memcpy( &pProperty->gdBackGroundDesign, &m_gdBackGroundDesign, 
													sizeof(GDesign));
													/* 背景デザイン */
	pProperty->lBlinkOffInterval = m_lBlinkOffInterval;
	pProperty->lBlinkOnInterval = m_lBlinkOnInterval;
}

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
 *						GCPanelオブジェクトの生成処理では、子オブジェクトの
 *						作成を行うCreateChildren()を呼び出す。
 *
 *	<exception>		:	pParentがNULLの場合:(不要)
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GCPanel::Create( GCBaseWindow *pParent )
{
	unsigned char ucType = GSCREEN_RELEASE_TYPE_NORMAL;
//#ifdef CHECK_PARAMETER
//	if (pParent == NULL) {
//		int nCondition = 1;
//		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
//		GDSetGlobalError (GERROR_BAD_PARAMETER);
//		return FALSE;
//	}
//#endif

	/* 親クラスのCreateを呼び出し、親クラスの処理を実施 */
	if( GCBaseWindow::Create( pParent ) == FALSE ){
		return FALSE;
	}

	GCWGetScreen()->GetReleaseType( &ucType );
	SetReleaseType( ucType );

	/* 子オブジェクトの生成登録処理 */
	if( CreateChildren() == FALSE ){
		return FALSE;
	}
	
	/* アクティブオブジェクトの確認 */
	if( m_pActiveChild == NULL ){
		/* 子オブジェクトの先頭オブジェクトをアクティブオブジェクトとする */
		SetActiveChild( GWINDOW_SEARCH_FROM_FIRST, NULL );
	}


	GCWGetScreen()->AddTimerObject( this );
	GEGetSystemTime( &m_stPrevBlinkTime );

	return TRUE;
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
 *						子オブジェクトの全削除の処理を行う。
 */
void GCPanel::Delete()
{
	
	m_pOnLBPChild = NULL;
	
	/* 管理する子オブジェクトを全削除 */
	DeleteAllChildren();

	GCWGetScreen()->RemoveTimerObject( this );
	GCBaseWindow::Delete();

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
 *	<description>	:	pChildで指定する子オブジェクトをパネルが管理する
 *						子オブジェクトリストへ追加する。
 *
 *	<exception>		:	pChildがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GCPanel::AddChild( GCBaseWindow *pChild )
{
#ifdef CHECK_PARAMETER
	if (pChild == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif

	/* 子オブジェクトを管理するリストへ追加 */
	return GetChildList()->Add( pChild );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	子オブジェクトの全削除
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<description>	:	子オブジェクトの全削除を行う。
 */
void GCPanel::DeleteAllChildren()
{
	GCBaseWindowList *pChildList;	/* リストへのポインタ 	*/
	GCBaseWindow* pChild;			/* 子オブジェクト		*/
	unsigned char ucType,ucPlane;

	if( m_pActiveChild && GCWGetScreen()->GetFocus() == m_pActiveChild ){
		GCWGetScreen()->ChangeFocus( NULL );
	}

	/* 子オブジェクトリスト取得 */
	pChildList = GetChildList();

	/* リストの検索位置を初期化 */
	if( pChildList->FindFirstItem() == FALSE ){
		return;
	}

	/* リストの検索処理 */
	while( pChildList->FindNextItem( &pChild ) == TRUE ){
		/* 子オブジェクトの削除 */
		pChild->GetMemorySpace( &ucType, &ucPlane );
		GCWGetScreen()->SetMemorySpace( ucType, ucPlane );
		pChild->PreDelete();
		pChild->Delete();
		delete pChild;
	}
	
	/* リストの全削除 */
	pChildList->Clear();
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	子オブジェクトの検索
 *
 *	<parameter>		:	(i)unsigned short usID;	:検索する子オブジェクトのID
 *
 *	<return>		:	NULL:指定のIDを持つ子オブジェクトが見つからなかった。
 *						NULL以外:指定のIDをもつ子オブジェクトへのポインタ
 *
 *	<description>	:	指定のIDを持つGCPanelの子オブジェクトを検索する。
 */
GCBaseWindow *GCPanel::GetChild( unsigned short usID )
{
	GCBaseWindow *pChild = NULL;
	GCBaseWindowList *pChildList;

	/* 子オブジェクトリスト取得 */
	pChildList = GetChildList();

	/* リストの検索位置を初期化 */
	if( pChildList->FindFirstItem() == FALSE ){
		return NULL;
	}

	/* リストの検索処理 */
	while( pChildList->FindNextItem(&pChild) == TRUE ){
		/* 指定の子オブジェクトか確認 */
		if( usID == pChild->GetID() ){
			return pChild;
		}
	}
	return NULL;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	子オブジェクトの生成処理
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	FALSE	:生成失敗
 *						TRUE	:生成成功
 *
 *	<description>	:	GCPanelオブジェクトで管理する子オブジェクトを
 *						生成する。GCPanelでは無処理。
 * 						実際の処理は、GCPanelを派生したクラスに作成する。
 */
short GCPanel::CreateChildren()
{
	return TRUE;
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
 *						GCPanelでは、
 *						クリッピングの実施
 *						クライアント領域の描画呼び出し
 *						を行う。
 *
 *	<exception>		:	pDCがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCPanel::Paint( GCWDC *pDC )
{
#ifdef	_MULTI_DIRTY_RECT_
	int i;
	GRect grDummyClip;
#endif//_MULTI_DIRTY_RECT_
	GRect grClient,grOldClip;

#ifdef CHECK_PARAMETER
	if (pDC == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif

//	OnNcDraw( pDC );

	/* クライアント領域に対しクリッピングを実施 */
	GetClientRect( &grClient );

#ifdef	_MULTI_DIRTY_RECT_
#ifndef	_DISABLE_GLAYER_
	if( GCWGetScreen()->GetLayerStatus() == TRUE ){
		if(	GetDrawForceStatusLayer( pDC->GetLayer() ) == TRUE ){
			/* 
			 * 現在のクリッピング領域に対し、クライアント領域で
			 * 交わる矩形領域でクリッピングを実施する。
			 */
			if( pDC->InceptClipRect( &grClient, &grOldClip ) == TRUE ){
				/* クリッピング領域あり */
				/* クライアント領域描画処理 */
				OnDraw( pDC );
				/* クリッピングを元に戻す */
				pDC->SetClipRect( &grOldClip );
			}
		}else{
			GDRRefreshDirtyRect( &m_gdrRefreshLayer[pDC->GetLayer()-1] );
			for( i = 0; i < GDRGetDirtyRectNum( &m_gdrRefreshLayer[pDC->GetLayer()-1] ); i++ ){
				if( GDRGetDrawForce( &m_gdrRefreshLayer[pDC->GetLayer()-1] )[i] == TRUE ){
					SetDrawForceStatusLayer( pDC->GetLayer(), TRUE );
				}else{
					SetDrawForceStatusLayer( pDC->GetLayer(), FALSE );
				}
				if( pDC->InceptClipRect( &grClient, &grOldClip ) == TRUE ){
					if( pDC->InceptClipRect( &GDRGetDirtyRect( &m_gdrRefreshLayer[pDC->GetLayer()-1] )[i] , &grDummyClip ) == TRUE ){
						/* クリッピング領域あり */
						/* クライアント領域描画処理 */
						OnDraw( pDC );
						/* クリッピングを元に戻す */
					}
					pDC->SetClipRect( &grOldClip );
				}
			}
			SetDrawForceStatusLayer( pDC->GetLayer(), FALSE );
		}
	}else{
#endif /* _DISABLE_GLAYER_ */
		if(	GetStyleStatus( GW_STYLE_DRAWFORCE ) == TRUE ){
			/* 
			 * 現在のクリッピング領域に対し、クライアント領域で
			 * 交わる矩形領域でクリッピングを実施する。
			 */
			if( pDC->InceptClipRect( &grClient, &grOldClip ) == TRUE ){
				/* クリッピング領域あり */
				/* クライアント領域描画処理 */
				OnDraw( pDC );
				/* クリッピングを元に戻す */
				pDC->SetClipRect( &grOldClip );
			}
		}else{
			GDRRefreshDirtyRect( &m_gdrRefresh );
			for( i = 0; i < GDRGetDirtyRectNum( &m_gdrRefresh ); i++ ){
				if( GDRGetDrawForce( &m_gdrRefresh )[i] == TRUE ){
					SetStyleStatus( GW_STYLE_DRAWFORCE, TRUE );
				}else{
					SetStyleStatus( GW_STYLE_DRAWFORCE, FALSE );
				}
				if( pDC->InceptClipRect( &grClient, &grOldClip ) == TRUE ){
					if( pDC->InceptClipRect( &GDRGetDirtyRect( &m_gdrRefresh )[i] ,&grDummyClip ) == TRUE ){
						/* クリッピング領域あり */
						/* クライアント領域描画処理 */
						OnDraw( pDC );
						/* クリッピングを元に戻す */
					}
					pDC->SetClipRect( &grOldClip );
				}
			}
			SetDrawForceStatus( FALSE );
		}
#ifndef	_DISABLE_GLAYER_
	}
#endif /* _DISABLE_GLAYER_ */
#else //_MULTI_DIRTY_RECT_
	/* 
	 * 現在のクリッピング領域に対し、クライアント領域で
	 * 交わる矩形領域でクリッピングを実施する。
	 */
	if( pDC->InceptClipRect( &grClient,&grOldClip ) == TRUE ){
		/* クリッピング領域あり */
		/* クライアント領域描画処理 */
		OnDraw ( pDC );

		/* クリッピングを元に戻す */
		pDC->SetClipRect( &grOldClip );
	}
#endif//_MULTI_DIRTY_RECT_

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
 *						GCPanelでは、
 *						背景の描画
 *						管理する子オブジェクトの描画の呼び出し
 *						を行う。
 *
 *	<exception>		:	pDCがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *
 *	<histroy>		:	作成/改定日	 担当者	改定内容
 *						2007/01/17	 孫諾	Ver.1.64.000 - 改造
 */
void GCPanel::OnDraw( GCWDC *pDC )
{
#if		(_USE_OUTPUT_SELECT_ != 0)
	HGDRAW			hDraw		= NULL;		/* 描画ハンドル				*/
	GCScreen *		pScreen		= NULL;		/* スクリーンオブジェクト	*/
	short			nOutput		= 0L;		/* ループカウンタ			*/
	unsigned short	usBit		= 0;		/* ビット操作用ワーク		*/
	short			nOutputBak	= 0;	
#endif/*(_USE_OUTPUT_SELECT_ != 0)*/

#ifdef CHECK_PARAMETER
	if ( pDC == NULL ) {
		int nCondition = 1;
		GABORTERROR ( nCondition, GERROR_BAD_PARAMETER );
		GDSetGlobalError ( GERROR_BAD_PARAMETER );
		return;
	}
#endif

#if		(_USE_OUTPUT_SELECT_ == 0)
	DrawBackGround( pDC );
	DrawChildren( pDC );
#else /*(_USE_OUTPUT_SELECT_ == 0)*/
	/* スクリーンオブジェクトを取得	*/
	pScreen = GCWGetScreen();

	/* 描画ハンドルを取得			*/
	hDraw = pDC->GetHGDRAW();

	usBit = 0x0001;
	for( nOutput = 0; nOutput< 16; nOutput++ ) {
		if( pScreen->usUniqueOutput & usBit ) {
			/* 描画先フレームバッファを変更する	*/
			nOutputBak = GDGetCurrentFrameBuffer( hDraw );
			GDSelectFrameBuffer( hDraw, nOutput );
			/* 描画実行							*/
			DrawBackGround( pDC );

			/* 描画先フレームバッファを元に戻す	*/
			GDSelectFrameBuffer(hDraw, nOutputBak);
		}
		usBit <<= 1;
	}
	DrawChildren( pDC );
#endif/*(_USE_OUTPUT_SELECT_ == 0)*/
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	背景描画処理
 *
 *	<parameter>		:	(i)GCWDC *pDC:	;描画コンテキスト
 *
 *	<return>		:	なし
 *
 *	<description>	:	GCPanelの背景の描画を行う。
 *
 *	<exception>		:	pDCがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *
 *	<histroy>		:	作成/改定日	 担当者	改定内容
 *						2007/01/17	 孫諾	Ver.1.64.000 - 関数改造
 */
void GCPanel::DrawBackGround(  GCWDC *pDC )
{
	GRect grClient;	/* クライアント領域 */
	HGDRAW hDraw;
/* イメージのサイズがコントロール以上の場合は描画しない 2004/9/4 >> */
	short fDrawBG;
	GImage *pResImage;
/* イメージのサイズがコントロール以上の場合は描画しない 2004/9/4 << */

#ifdef __EVENT_DEBUG__
	GSystemTime stS,stE;
#endif /* __EVENT_DEBUG__ */

#ifdef CHECK_PARAMETER
	if (pDC == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif

	/* レイヤが異なる場合の処理 */
#ifndef	_DISABLE_GLAYER_
	if( GCWGetScreen()->GetLayerStatus() == TRUE && pDC->GetLayer() != m_usLayerID ){
		GLayer glParam;

		//if( GetDrawForceStatus() == FALSE ){
		//	return;
		//}
		if( GCWGetScreen()->GetLayerStatus() == TRUE ){
			if( GetDrawForceStatusLayer( pDC->GetLayer() ) == FALSE ){
				return;
			}
		}else{
			if( GetStyleStatus( GW_STYLE_DRAWFORCE ) == FALSE ){
				return;
			}
		}

		hDraw = pDC->GetHGDRAW();

		GDGetLayerParam( hDraw, &glParam );

		/* クライアント領域取得 */
		grClient = GetClientRect();

		/* 背景描画	*/
		/* 背景が透過かどうかを確認する */
		if( m_gdBackGroundDesign.gbBrush.nFillPattern != NO_DRAW ){
			GDSetPenColor( hDraw, NO_DRAW_COLOR );
			GDSetFillAttribute( hDraw,FILL_BACK_COLOR, glParam.gcTransparentColor, glParam.gcTransparentColor );
			GDDrawRect( hDraw, &grClient );
		}
		
		(void)GTTaskPreempt();

		return;
	}
#endif /* _DISABLE_GLAYER_ */

	//if( GetDrawForceStatus() == FALSE ){
	//	return;
	//}
#ifndef	_DISABLE_GLAYER_
	if( GCWGetScreen()->GetLayerStatus() == TRUE ){
		if( GetDrawForceStatusLayer( pDC->GetLayer() ) == FALSE ){
			return;
		}
	}else{
#endif /* _DISABLE_GLAYER_ */
		if( GetStyleStatus( GW_STYLE_DRAWFORCE ) == FALSE ){
			return;
		}
#ifndef	_DISABLE_GLAYER_
	}
#endif /* _DISABLE_GLAYER_ */

	/* 描画ハンドル取得 */
	hDraw = pDC->GetHGDRAW();

	/* クライアント領域取得 */
	grClient = GetClientRect();

	/* 背景デザインがNO_DRAWならば背景描画しない	*/
	if(m_gdBackGroundDesign.gbBrush.nFillPattern != NO_DRAW) {
		fDrawBG = 1;

		/* 背景イメージの確認(0の場合は設定無し) */
		if( m_gdBackGroundDesign.usImageID > 0 ){

			/* 背景イメージ実体を取得 */
			pResImage = m_pPictureData;

			if( pResImage == NULL ){
				pResImage = GRCLoadImage(m_gdBackGroundDesign.usImageID);
			}

			if( pResImage ){

#if		(GD_USE_IMAGE_TRANS == 0)
				/* ピクチャデータのイメージサイズとコントロールサイズを	*/
				/* 比較し、イメージサイズの方が大きい場合には、イメージ	*/
				/* でコントロール背景が隠れてしまうので、背景色での描画	*/
				/* は必要なしと判断する									*/
				int nWidth;
				int nHeight;
				nWidth = grClient.nXmax - grClient.nXmin + 1;
				nHeight = grClient.nYmax - grClient.nYmin + 1;

				if( (pResImage->pImage->nWidth >= nWidth) &&
					(pResImage->pImage->nHeight >= nHeight) ){
					/* イメージサイズが大きいため背景描画なし */
					fDrawBG = 0;
				}
#endif/*(GD_USE_IMAGE_TRANS == 0)*/
			}
		}

		if( fDrawBG ){
			/* 背景描画	*/

#ifdef __EVENT_DEBUG__
			GEGetSystemTime( &stS );
#endif /* __EVENT_DEBUG__ */

			GDSetPenColor( hDraw, NO_DRAW_COLOR );
			GDSetBrush( hDraw, &m_gdBackGroundDesign.gbBrush );
			GDDrawRect( hDraw, &grClient );

#ifdef __EVENT_DEBUG__
			GEGetSystemTime( &stE );
#endif /* __EVENT_DEBUG__ */

		}
	}

	/* 背景イメージ表示 */
	if( m_pPictureData != NULL ){
		/* 背景用ピクチャ表示 */
		GDDrawImage( hDraw, 
					 m_pPictureData, 
					 0, 
					 0, 
					 GetWidth(), 
					 GetHeight(), 
					 0 );
	}else{
		/* 通常表示 */
		if( m_gdBackGroundDesign.usImageID > 0 )
			GDDrawImageResource( hDraw, 
								 m_gdBackGroundDesign.usImageID, 
								 0, 
								 0, 
								 GetWidth(), 
								 GetHeight() );
	}
	(void)GTTaskPreempt();
	return;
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
 *						描画順番はリストの先頭から順に描画する。
 *
 *	<exception>		:	pDCがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *
 *	<histroy>		:	作成/改定日	 担当者	改定内容
 *						2007/01/17	 孫諾	Ver.1.64.000 - 関数改造
 */
void GCPanel::DrawChildren( GCWDC *pDC )
{
	GCBaseWindowList *pChildList	= NULL;
	void* pPastItemPos				= NULL;
	GCBaseWindow* pChild			= NULL;
	GCBaseWindow* pOverlapChild		= NULL;
	void *pvItem					= NULL;
	GRect grBounds					= { 0 };
	GRect grOverlapBounds			= { 0 };
	GRect grClip					= { 0 };
	GRect grInceptRect				= { 0 };
	unsigned short usPenSize		= 0;
	HGDRAW hDraw;

#ifdef CHECK_PARAMETER
	if (pDC == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif

	/* 描画ハンドル取得 */
	hDraw = pDC->GetHGDRAW();

	/* 子オブジェクトのリスト取得 */
	pChildList = GetChildList();

	/* リストの検索位置を初期化 */
	if( pChildList->FindFirstItem() == FALSE ){
		return;
	}

	/* クリッピング領域を取得 */
	GDGetClipRect( hDraw, &grClip );

	/* リストの検索処理 */
	while( pChildList->FindNextItem( &pChild ) == TRUE ){
		/* 非表示の場合は処理しない */
		if( pChild->GetVisibleStatus() == FALSE ){
			continue;
		}
		
#ifndef	_DISABLE_GLAYER_
		if( GCWGetScreen()->GetLayerStatus() == TRUE  
			&& pDC->GetLayer() < pChild->GetLayerID() ){
			continue;		
		}
#endif /* _DISABLE_GLAYER_ */

		grBounds = pChild->GetBounds();

		// 枠線付き図形と直線描画で再描画されない不具合対応>>
		switch( pChild->GetType() & 0xF000 )
		{
			case GSHAPE_BASE:
			case GLINESHAPE_BASE:
				if( ((pChild->GetType()) & 0xF000) == GSHAPE_BASE ){
					usPenSize = ((GCShape *)pChild)->GetPenSize();
				}else{
					usPenSize = ((GCLineShape *)pChild)->GetPenSize();
				}
				grBounds.nXmin -= usPenSize / 2;
				grBounds.nXmax += usPenSize / 2;
				grBounds.nYmin -= usPenSize / 2;
				grBounds.nYmax += usPenSize / 2;
				// 角丸矩形の場合
				if( pChild->GetType() == GSRRECT )
				{
					// 奇数幅の線の場合、下に1pix分サイズ補正
					grBounds.nYmax += usPenSize % 2;
				}

				break;
		}	
		// 枠線付き図形と直線描画で再描画されない不具合対応<<

		/* 描画領域範囲内か確認 */
		if( GRInceptRect( &grBounds, &grClip, &grInceptRect ) == FALSE ){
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
#endif /* _DISABLE_GLAYER_ */
			if( GetStyleStatus( GW_STYLE_DRAWFORCE ) == FALSE ){
				if( pChild->GetStyleStatus( GW_STYLE_DRAWFORCE ) == FALSE &&
						pChild->GetStyleStatus( GW_STYLE_REDRAW ) == FALSE ){
					continue;
				}
			}else{
				pChild->SetStyleStatus( GW_STYLE_DRAWFORCE, TRUE );
			}
#ifndef	_DISABLE_GLAYER_
		}
#endif /* _DISABLE_GLAYER_ */

		/* オブジェクトの左上を原点とする */
		pDC->OffsetOrigin( (short)(-pChild->GetXPosition()), (short)(-pChild->GetYPosition()) );

// 2005.2.18 y.nakano >>
		/* リストの位置を取得 */
		pPastItemPos = pChildList->GetItemPosition();
// 2005.2.18 y.nakano <<		

		/* 子オブジェクト描画 */
		pChild->Paint( pDC );

// 2005.2.18 y.nakano >>		
		/* 記憶していたリストの位置を設定 */
		pChildList->SetItemPosition( pPastItemPos );
// 2005.2.18 y.nakano <<	

		/* オブジェクトの左上を原点とする */
		pDC->OffsetOrigin( pChild->GetXPosition(), pChild->GetYPosition() );

		(void)GTTaskPreempt();

		pvItem = pChildList->GetItemPosition();
		while( pChildList->FindNextItem( &pOverlapChild ) == TRUE ){
			grOverlapBounds = pOverlapChild->GetBounds();
			if( GRInceptRect( &grBounds, &grOverlapBounds, &grInceptRect ) ){
#ifndef	_DISABLE_GLAYER_
				if( GCWGetScreen()->GetLayerStatus() == TRUE ){
					pOverlapChild->SetDrawForceStatusLayer( pDC->GetLayer(), TRUE );
				}else{
#endif /* _DISABLE_GLAYER_ */
					pOverlapChild->SetStyleStatus( GW_STYLE_DRAWFORCE, TRUE );
#ifndef	_DISABLE_GLAYER_
				}
#endif /* _DISABLE_GLAYER_ */
			}
		}
		pChildList->SetItemPosition( pvItem );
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
long GCPanel::MouseMove( long ulStatus, GPoint gptPoint )
{
	void				*pvItem		= NULL;
	GCBaseWindowList	*pChildList = NULL;
	GCBaseWindow		*pChild		= NULL;
	GRect grChild;
	GPoint gptChild;
	long lReturnValue	= TRUE;
	unsigned char ucType = 0;

	if( OnMouseMove( ulStatus, gptPoint ) == FALSE) {
		return FALSE;
	}
	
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
long GCPanel::OnMouseMove( long ulStatus, GPoint gptPoint )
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
long GCPanel::OnNcMouseMove( long ulStatus, GPoint gptPoint )
{
	return TRUE;
}
#endif /* _ENABLE_MOUSEMOVE_ */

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
 *						ボタンプレス処理を行う。GCPanelでは、座標位置に
 * 						ある子オブジェクトに対し、LButtonPress
 *						処理を行う。
 */
long GCPanel::OnLButtonPress( unsigned long ulStatus, GPoint gptPoint )
{
	GCBaseWindowList *pChildList;
	GCBaseWindow* pChild;
	GRect grChild;
	GPoint gptChild;
	long lReturnValue = TRUE;

	pChildList = GetChildList();

	/* リストの検索位置を初期化 */
	if( pChildList->FindLastItem() == FALSE )
		return FALSE;

	/* リストの検索処理 */
	while( pChildList->FindPrevItem( &pChild ) == TRUE ){
		grChild = pChild->GetBounds();
		/* 座標がオブジェクトの外周矩形内か確認 */
		if( GRPointInRect( &gptPoint, &grChild ) == FALSE ){
			continue;
		}
		if( GCWGetScreen()->GetPrevLButtonPressObject()  
			&& GCWGetScreen()->GetPrevLButtonPressObject() != pChild ){
			continue;
		}

		/* オブジェクトが有効化確認 */
		if( pChild->GetEnableStatus() == TRUE ){
			/* 子オブジェクトの左上を原点として変換 */
			gptChild = gptPoint;
			GPTOffsetPoint( &gptChild, 	(short)(-pChild->GetXPosition()), 
										(short)(-pChild->GetYPosition()) );
			/* 子オブジェクトの左マウスボタンプレス処理実施 */
			if( pChild->PrePress( ulStatus, gptChild, &lReturnValue ) == TRUE ){
				if( pChild->LButtonPress( ulStatus, gptChild ) == TRUE ){
					/* 子オブジェクトがイベントを受付 */
					/* 左マウスプレスオブジェクトとして管理 */
					m_pOnLBPChild = pChild;
					/* アクティブコントロールとしフォーカスを設定する */
					m_pActiveChild = pChild;
					GCWGetScreen()->ChangeFocus( pChild );
					return TRUE;
				}
			}else{
				if( lReturnValue == TRUE ){
					/* 子オブジェクトがイベントを受付 */
					/* 左マウスプレスオブジェクトとして管理 */
					m_pOnLBPChild = pChild;
					/* アクティブコントロールとしフォーカスを設定する */
					m_pActiveChild = pChild;
					GCWGetScreen()->ChangeFocus( pChild );
					return TRUE;
				}else if( lReturnValue == PREPRESS_NORESPONSE ){
					/* 不感領域 */
					return TRUE;
				}
			}
		}
		/* コントロールは無効だがイベントを消費するか確認 */
		if( pChild->GetConsumableStatus() == TRUE ){
			/* 消費する */
			return TRUE;
		}
	}
	return FALSE;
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
 *	<description>	:	オブジェクトのクライアント領域に対する左マウス
 *						ボタンリリース処理を行う。GCPanelオブジェクトで
 *						は、LButtonPressを行った子オブジェクトに対し、
 *						LButtonReleaseの処理を行う。
 */
void GCPanel::OnLButtonRelease( unsigned long ulStatus, GPoint gptPoint )
{
	if( m_pOnLBPChild == NULL ){
		/* 該当オブジェクト無し */
		return;
	}

	/* 子オブジェクトの左上を原点として変換 */
	GPTOffsetPoint( &gptPoint, 	(short)(-m_pOnLBPChild->GetXPosition()), 
								(short)(-m_pOnLBPChild->GetYPosition()) ); 
	/* 子オブジェクトの左マウスボタンリリース処理実施 */
	if( m_pOnLBPChild->PreRelease( ulStatus, gptPoint ) == TRUE ){
		m_pOnLBPChild->LButtonRelease( ulStatus, gptPoint );
	}

	m_pOnLBPChild = NULL;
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
long GCPanel::RButtonPress( unsigned long ulStatus, GPoint gptPoint )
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
long GCPanel::OnRButtonPress( unsigned long ulStatus, GPoint gptPoint )
{
	GCBaseWindowList *pChildList = NULL;
	GBaseWindow		 *pChild	 = NULL;
	GRect grChild;
	GPoint gptChild;
	long lReturnValue = TRUE;

	pChildList = GetChildList();

	/* リストの検索位置を初期化 */
	if( pChildList->FindLastItem() == FALSE )
		return FALSE;

	/* リストの検索処理 */
	while( pChildList->FindPrevItem( &pChild ) ) {
		 grChild = pChild->GetBounds();
		/* 座標がオブジェクトの外周矩形内か確認 */
		if( GRPointInRect( &gptPoint, &grChild ) == FALSE ) {
			continue;
		}
		/* オブジェクトが有効化確認 */
		if( pChild->GetEnableStatus() ) {
			/* 子オブジェクトの左上を原点として変換 */
			gptChild = gptPoint;
			GPTOffsetPoint( &gptChild, 
							(short)( -pChild->GetXPosition() ), 
							(short)( -pChild->GetYPosition() ) ); 

			/* 子オブジェクトの左マウスボタンプレス処理実施 */
			if( pChild->PrePress( ulStatus, gptChild, &lReturnValue ) ) {
				if( pChild->RButtonPress( ulStatus, gptChild ) ) {
					/* 子オブジェクトがイベントを受付 */
					/* 左マウスプレスオブジェクトとして管理 */
					m_pOnRBPChild = pChild;
					return TRUE;
				}
			} else {
				if( lReturnValue ) {
					/* 子オブジェクトがイベントを受付 */
					/* 左マウスプレスオブジェクトとして管理 */
					m_pOnRBPChild = pChild;
					return TRUE;
				}
			}
		}
		/* コントロールは無効だがイベントを消費するか確認 */
		if( pChild->GetConsumableStatus() ) {
			/* 消費する */
			return TRUE;
		}
	}
	return FALSE;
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
void GCPanel::RButtonRelease( unsigned long ulStatus, GPoint gptPoint )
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
void GCPanel::OnRButtonRelease( unsigned long ulStatus, GPoint gptPoint )
{
	if( m_pOnRBPChild == NULL ){
		/* 該当オブジェクト無し */
		return;
	}

	/* 子オブジェクトの左上を原点として変換 */
	GPTOffsetPoint( &gptPoint, 
					(short)( -m_pOnRBPChild->GetXPosition() ), 
					(short)( -m_pOnRBPChild->GetYPosition() ) ); 
	/* 子オブジェクトの左マウスボタンリリース処理実施 */
	if( m_pOnRBPChild->PreRelease( ulStatus, gptPoint ) ) {
		m_pOnRBPChild->RButtonRelease( ulStatus, gptPoint );
	}

	m_pOnRBPChild = NULL;
 }
#endif /* _ENABLE_RBUTTON_ */
#endif /* _DISABLE_POINTING_DEVICE_ */


/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	子オブジェクトのリスト取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	子オブジェクトのリストへのポインタ
 *
 *	<description>	:	子オブジェクトのリストへのポインタを取得する。
 */
GCBaseWindowList* GCPanel::GetChildList()
{
	return &m_pChildList;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	キープレス処理
 *
 *	<parameter>		:	(i)unsigned short usKeyCode;	:仮想キーコード
 *						(i)unsigned long ulStatus;		:キー状態
 *
 *	<return>		:	FALSE:	キーイベント消費しない
 *						TRUE:	キーイベント消費する
 *
 *	<description>	:	オブジェクトに対するキープレス処理を行う。
 *						管理する子オブジェクトがキーイベントを消費
 *						しない場合にはFALSEを、消費する場合にはTRUEを返す。
 */
long GCPanel::KeyPress( unsigned short usKeyCode, unsigned long ulStatus )
{
	unsigned short n;
	GCBaseWindow *pFocus;
	GFocusInformation *pFocusInfo;
	GCBaseWindow *pChild;

	if( m_pActiveChild == NULL ) 
		return FALSE;

	/* 子オブジェクトの中でフォーカスがあたっているオブジェクトを取得 */
	pFocus = m_pActiveChild;

	/* フォーカス処理に対応しているか確認 */
	pFocusInfo = pFocus->GetFocusInformation();
	if( pFocusInfo == NULL ){
		return FALSE;
	}
	
	/* フォーカスの設定を確認する */
	for( n = 0; n < pFocusInfo->usCount; n++ ){
		/* 該当の仮想キーコードを検索 */
		if( pFocusInfo->pFocusArray[n].usKeyCode == usKeyCode ){
			/* フォーカスの移動方法が親オブジェクトに依存する場合 */
			if( pFocusInfo->pFocusArray[n].usType == GFOCUS_TYPE_PARENT ){
				return FALSE;
			}
			
			/* フォーカスの移動方法がIDによる移動の場合 */
			pChild = GetChild( pFocusInfo->pFocusArray[n].usID );
			if( pChild != NULL ){
				/* フォーカス移動処理実施 */
				m_pActiveChild = pChild;
				GCWGetScreen()->ChangeFocus( pChild );
				return TRUE;
			}
		}
	}

	/* キーイベントを受け付けない */
	return FALSE;
}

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
 *						管理する子オブジェクトの中でアクティブになって
 *						いるコントロールに対しフォーカスを当てる処理を
 *						行う。
 */
void GCPanel::SetFocus()
{
	GCBaseWindow *pParent;
	
	SetStyleStatus( GW_STYLE_FOCUS, TRUE );
	
	/* 親オブジェクトに子オブジェクトがフォーカスを持っていることを通知する */
	pParent = GetParent();
	while( pParent != NULL ){
		// 2004.08.05 mod by ILC GEN2ALL-40 >>
		//pParent->SetStyleStatus( GW_STYLE_FOCUS, TRUE );
		pParent->SetFocusStatus( TRUE );
		// 2004.08.05 mod by ILC GEN2ALL-40 <<
		pParent = pParent->GetParent();
	}

	if( m_pActiveChild != NULL ){
		GCWGetScreen()->ChangeFocus( m_pActiveChild );
	}
}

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
 *						管理する子オブジェクトの中でアクティブになって
 *						いるコントロールに対しフォーカスを当てる処理を
 *						行う。
 */
void GCPanel::KillFocus()
{
	GCBaseWindow *pParent;
	
	SetStyleStatus( GW_STYLE_FOCUS, FALSE );
	
	/* 親オブジェクトに子オブジェクトがフォーカスを持っていることを通知する */
	pParent = GetParent();
	while( pParent != NULL ){
		// 2004.08.05 mod by ILC GEN2ALL-40 >>
		//pParent->SetStyleStatus( GW_STYLE_FOCUS, FALSE );
		pParent->SetFocusStatus( FALSE );
		// 2004.08.05 mod by ILC GEN2ALL-40 <<
		pParent = pParent->GetParent();
	}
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
void GCPanel::DeleteChild( GCBaseWindow *pDeleteChild )
{
	GCBaseWindowList *pChildList;	/* リストへのポインタ 	*/
	GCBaseWindow* pChild;			/* 子オブジェクト		*/
	unsigned char ucType,ucPlane;

#ifdef CHECK_PARAMETER
	if (pDeleteChild == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif

	/* リストからの削除処理 */
	/* 子オブジェクトのリスト取得 */
	pChildList = GetChildList();

	/* リストの検索位置を初期化 */
	if( pChildList->FindFirstItem() == FALSE ){
		return;
	}

	/* リストの検索処理 */
	while( pChildList->FindNextItem( &pChild ) == TRUE ){
		if( pChild == pDeleteChild ){
			if( m_pOnLBPChild == pDeleteChild ){
				m_pOnLBPChild = NULL;
			}
			if( m_pActiveChild && GCWGetScreen()->GetFocus() == m_pActiveChild ){
				GCWGetScreen()->ChangeFocus( NULL );
			}
			pChild->AddRefreshRect( NULL, GW_REFRESH_BGERASE );
			pChild->GetMemorySpace( &ucType, &ucPlane );
			GCWGetScreen()->SetMemorySpace( ucType, ucPlane );
			pChild->PreDelete();
			pChild->Delete();
			m_pChildList.Remove( pChild );
			delete pChild;
			return;
		}
	}
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	アクティブオブジェクトの設定
 *
 *	<parameter>		:	(i)short nSearch;			:オブジェクト指定方法
 *						(i)GCBaseWindow *pChild:	;アクティブ子オブジェクト
 *
 *	<return>		:	FALSE:	設定失敗
 *						TRUE:	設定成功
 *
 *	<description>	:	パネルがアクティブ状態になった場合にフォーカスを受け取る
 *						子オブジェクトを設定する。
 *						設定方法はオブジェクトを直接指定する方法と子オブジェクト
 *						リストの先頭および最後から検索する方法がある。
 *						nSearchには以下の値を指定する。
 *							GWINDOW_SEARCH_NON:	
 *							GWINDOW_SEARCH_FROM_FIRST:
 *							GWINDOW_SEARCH_FROM_LAST:
 *
 *	<exception>		:	pActiveChildがNULLの場合:(不要)
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GCPanel::SetActiveChild( short nSearch, GCBaseWindow *pActiveChild )
{
	GCBaseWindowList *pChildList;
	GCBaseWindow* pChild;

//#ifdef CHECK_PARAMETER
//	if (pActiveChild == NULL) {
//		int nCondition = 1;
//		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
//		GDSetGlobalError (GERROR_BAD_PARAMETER);
//		return FALSE;
//	}
//#endif

	pChildList = GetChildList();

	switch( nSearch ){
		case GWINDOW_SEARCH_NON:
			if( pChildList->FindListItem( pActiveChild ) == FALSE ){
				return FALSE;
			}
			m_pActiveChild = pActiveChild;
			break;
		case GWINDOW_SEARCH_FROM_FIRST:	/* 先頭から検索 */
			/* リストの検索位置を初期化 */
			if( pChildList->FindFirstItem() == FALSE )
				return FALSE;

			/* リストの検索処理 */
			while( pChildList->FindNextItem( &pChild ) == TRUE ){
				if( pChild->GetEnableStatus() == TRUE ){
					m_pActiveChild = pChild;
					return TRUE;
				}
			}
			break;
		case GWINDOW_SEARCH_FROM_LAST:	/* 最後から検索 */
			/* リストの検索位置を初期化 */
			if( pChildList->FindLastItem() == FALSE )
				return FALSE;

			/* リストの検索処理 */
			while( pChildList->FindPrevItem( &pChild ) == TRUE ){
				if( pChild->GetEnableStatus() == TRUE ){
					m_pActiveChild = pChild;
					return TRUE;
				}
			}
			break;
		default:
			return FALSE;
	}
	
	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	アクティブオブジェクトの取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	NULL:設定無し
 *						NULL以外:アクティブオブジェクトの取得
 *
 *	<description>	:	パネルがアクティブ状態になった場合にフォーカスを受け取る
 *						子オブジェクトを取得する。
 */
GCBaseWindow* GCPanel::GetActiveChild()
{
	return m_pActiveChild;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	モーダルウィンドウ終了処理
 *
 *	<parameter>		:	(i)short nRetValue;	:モーダルウィンドウの戻り値
 *
 *	<return>		:	なし
 *
 *	<description>	:	パネルがモーダルウィンドウとして表示されている場合、
 *						そのモーダルウィンドウの終了処理を実施します。
 *						モーダルウィンドウとして表示されていない場合は、
 *						無処理となります。
 */
void GCPanel::EndModal( short nRetValue )
{
	GCWindow *pWindow;
	pWindow = (GCWindow*)GetParent();

	if( pWindow->GetType() == GWINDOW ){
		pWindow->EndModal( nRetValue );
	}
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
void GCPanel::ClearDrawStatus()
{
	GCBaseWindowList *pChildList;	/* リストへのポインタ 	*/
	GCBaseWindow* pChild;			/* 子オブジェクト		*/
	GCBaseWindow::ClearDrawStatus();

#ifdef	_MULTI_DIRTY_RECT_
	GDRClearDirtyRect( &m_gdrRefresh );
#ifndef	_DISABLE_GLAYER_
	for( int i = 0; i < MAX_LAYER_NUM; i++ ){
		GDRClearDirtyRect( &m_gdrRefreshLayer[i] );
	}
#endif /* _DISABLE_GLAYER_ */
#endif//_MULTI_DIRTY_RECT_

	/* リストからの削除処理 */
	/* 子オブジェクトのリスト取得 */
	pChildList = GetChildList();

	/* リストの検索位置を初期化 */
	if( pChildList->FindFirstItem() == FALSE ){
		return;
	}

	/* リストの検索処理 */
	while( pChildList->FindNextItem( &pChild ) == TRUE ){
		pChild->ClearDrawStatus();
	}
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	キャプションブリンクコントロールの追加
 *
 *	<parameter>		:	(i)GCControl *pControl;	:追加するコントロール
 *
 *	<return>		:	なし
 *
 *	<description>	:	パネル内に属するコントロールでキャプション
 *						ブリンクを行うコントロールをリストに追加する。
 */
void GCPanel::AddBlinkControl( GCControl *pControl )
{
	GCControl *pBlink;
	GCControl *pNext;

	pBlink = m_pBlinkControl;
	if( pBlink == NULL ){
		m_pBlinkControl = pControl;
		pControl->SetPrevBlinkControl( NULL );
		pControl->SetNextBlinkControl( NULL );
		GCWGetScreen()->AddBaseTimerControl();
		return;
	}

	while( pBlink != NULL ){
		if( pBlink == pControl ){
			return;
		}
		pNext = pBlink->GetNextBlinkControl();
		if( pNext == NULL ){
			pBlink->SetNextBlinkControl( pControl );
			pControl->SetPrevBlinkControl( pBlink );
			pControl->SetNextBlinkControl( NULL );
			GCWGetScreen()->AddBaseTimerControl();
			return;
		}
		pBlink = pNext;
	}
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	キャプションブリンクコントロールの削除
 *
 *	<parameter>		:	(i)GCControl *pControl;	:削除するコントロール
 *
 *	<return>		:	なし
 *
 *	<description>	:	パネル内に属するコントロールでキャプション
 *						ブリンクを停止するコントロールをリストから
 *						削除する。
 */
void GCPanel::RemoveBlinkControl( GCControl *pControl )
{
	GCControl *pBlink;
	GCControl *pPrev,*pNext;

	pBlink = m_pBlinkControl;
	if( pBlink == NULL ){
		return;
	}

	if( pBlink == pControl ){
		pNext = pBlink->GetNextBlinkControl();
		if( pNext ){
			pNext->SetPrevBlinkControl( NULL );
		}
		m_pBlinkControl = pNext;
		GCWGetScreen()->RemoveBaseTimerControl();
		return;
	}

	while( pBlink != NULL ){
		pNext = pBlink->GetNextBlinkControl();
		if( pNext == NULL ){
			return;
		}
		if( pNext == pControl ){
			pPrev = pControl->GetPrevBlinkControl();
			pNext = pControl->GetNextBlinkControl();
			if( pNext )
			{
				pNext->SetPrevBlinkControl( pPrev );
			}
			if( pPrev ){
				pPrev->SetNextBlinkControl( pNext );
			}
			GCWGetScreen()->RemoveBaseTimerControl();
			return;
		}
		pBlink = pNext;
	}
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	キャプションスクロールコントロールの追加
 *
 *	<parameter>		:	(i)GCControl *pControl;	:追加するコントロール
 *
 *	<return>		:	なし
 *
 *	<description>	:	パネル内に属するコントロールでキャプション
 *						スクロールを行うコントロールをリストに追加する。
 */
void GCPanel::AddScrollControl( GCControl *pControl )
{
	GCControl *pScroll;
	GCControl *pNext;

	pScroll = m_pScrollControl;
	if( pScroll == NULL ){
		m_pScrollControl = pControl;
		pControl->SetPrevScrollControl( NULL );
		pControl->SetNextScrollControl( NULL );
		GCWGetScreen()->AddBaseTimerControl();
		return;
	}

	while( pScroll != NULL ){
		if( pScroll == pControl ){
			return;
		}
		pNext = pScroll->GetNextScrollControl();
		if( pNext == NULL ){
			pScroll->SetNextScrollControl( pControl );
			pControl->SetPrevScrollControl( pScroll );
			pControl->SetNextScrollControl( NULL );
			GCWGetScreen()->AddBaseTimerControl();
			return;
		}
		pScroll = pNext;
	}
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	キャプションスクロールコントロールの削除
 *
 *	<parameter>		:	(i)GCControl *pControl;	:削除するコントロール
 *
 *	<return>		:	なし
 *
 *	<description>	:	パネル内に属するコントロールでキャプション
 *						スクロールを停止するコントロールをリストから
 *						削除する。
 */
void GCPanel::RemoveScrollControl( GCControl *pControl )
{
	GCControl *pScroll;
	GCControl *pPrev,*pNext;

	pScroll = m_pScrollControl;
	if( pScroll == NULL ){
		return;
	}

	if( pScroll == pControl ){
		pNext = pScroll->GetNextScrollControl();
		if( pNext )
		{
			pNext->SetPrevScrollControl( NULL );
		}
		m_pScrollControl = pNext;
		GCWGetScreen()->RemoveBaseTimerControl();
		return;
	}

	while( pScroll != NULL ){
		pNext = pScroll->GetNextScrollControl();
		if( pNext == NULL ){
			return;
		}
		if( pNext == pControl ){
			pPrev = pControl->GetPrevScrollControl();
			pNext = pControl->GetNextScrollControl();
			if( pNext )
			{
				pNext->SetPrevScrollControl( pPrev );
			}
			if( pPrev ){
				pPrev->SetNextScrollControl( pNext );
			}
			GCWGetScreen()->RemoveBaseTimerControl();
			return;
		}
		pScroll = pNext;
	}
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	タイマ処理
 *
 *	<parameter>		:	(i)unsigned short usTimerID;	:タイマイベントID
 *
 *	<return>		:	なし
 *
 *	<description>	:	パネルオブジェクトのタイマ処理
 *						usTimerIDがGSCREEN_BASE_TIMER_IDの場合、キャプション
 *						ブリンクとキャプションスクロールを行う。本関数を
 *						派生パネルクラスでオーバーライドした場合は親クラスの
 *						Timer関数をコールする必要がある。
 */
void GCPanel::Timer(unsigned short usTimerID )
{
	short nTurn = FALSE;
	GCControl *pControl;
	GSystemTime pNowTime;

	/* 非表示のパネル（ビューフレーム）は何もしない 2005.01.24 >> */
	if(!(m_ulStyle & GW_STYLE_VISIBLE))
	{
		return;
	}
	/* 非表示のパネル（ビューフレーム）は何もしない 2005.01.24 << */

	switch( usTimerID ){
		case GSCREEN_BASE_TIMER_ID:
			// 現在時刻取得
			GEGetSystemTime( &pNowTime );

			if( m_ucBlinkStatus == GCBLINK_BLINK_OFF ){
				// ブリンクOFF状態
				if( m_lBlinkOffInterval <= GECompareSystemTime( &m_stPrevBlinkTime, &pNowTime ) )
				{
					m_ucBlinkStatus = GCBLINK_BLINK_ON;
					nTurn = TRUE;
				}
			}else if( m_ucBlinkStatus == GCBLINK_BLINK_ON ){
				// ブリンクON状態
				if( m_lBlinkOnInterval <= GECompareSystemTime( &m_stPrevBlinkTime, &pNowTime ) )
				{
					m_ucBlinkStatus = GCBLINK_BLINK_OFF;
					nTurn = TRUE;
				}
			}
			if( nTurn == TRUE ){
				// ブリンク処理
				m_stPrevBlinkTime = pNowTime;
				pControl = m_pBlinkControl;
				while( pControl != NULL ){
					/* 表示中のコントロールのみ 2005.01.24 >> */
					if(pControl->GetVisibleStatus())
					{
					/* 表示中のコントロールのみ 2005.01.24 << */
					pControl->SetBlinkStatus( m_ucBlinkStatus );
					/* 表示中のコントロールのみ 2005.01.24 >> */
					}
					/* 表示中のコントロールのみ 2005.01.24 << */
					pControl = pControl->GetNextBlinkControl();
				}
			}
			pControl = m_pScrollControl;
			while( pControl != NULL ){
				/* 表示中のコントロールのみ 2005.01.24 >> */
				if(pControl->GetVisibleStatus())
				{
				/* 表示中のコントロールのみ 2005.01.24 << */
				pControl->Timer( usTimerID );
				/* 表示中のコントロールのみ 2005.01.24 >> */
				}
				/* 表示中のコントロールのみ 2005.01.24 << */
				pControl = pControl->GetNextScrollControl();
			}
			break;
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
void GCPanel::SetFocusStatus( short fStatus )
{
#ifndef SUPPRESS_CONFIRM_SAME_VALUE
	if( GetFocusStatus() == fStatus ){
		return;
	}
#endif
	SetStyleStatus( GW_STYLE_FOCUS, fStatus );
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
void GCPanel::AddDirtyRect( GRect *pRefreshRect, short fErase )
{
	GRect grRefresh;
	GPoint gptPos;
	GCBaseWindow *pParent;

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
		GetClientRect( &grRefresh );
	}else{
		grRefresh = *pRefreshRect;
	}
#endif//_MULTI_DIRTY_RECT_

	pParent = GetParent();
	if( pParent != NULL ){
		GetPosition( &gptPos );
		GROffsetRect( &grRefresh, gptPos.nX, gptPos.nY );
		if( m_gdBackGroundDesign.gbBrush.nFillPattern == NO_DRAW ){
			pParent->AddDirtyRect( &grRefresh, fErase );
		}else{
			pParent->AddDirtyRect( &grRefresh, GW_REFRESH_BGNOERASE );
		}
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
void GCPanel::AddDirtyRectLayer( unsigned short usLayerID,
											GRect *pRefreshRect, short fErase )
{
	GRect grRefresh;
	GPoint gptPos;
	GCBaseWindow *pParent;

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
		GetClientRect( &grRefresh );
	}else{
		grRefresh = *pRefreshRect;
	}
#endif//_MULTI_DIRTY_RECT_

	pParent = GetParent();
	if( pParent != NULL ){
		GetPosition( &gptPos );
		GROffsetRect( &grRefresh, gptPos.nX, gptPos.nY );
		if( m_gdBackGroundDesign.gbBrush.nFillPattern == NO_DRAW ){
			pParent->AddDirtyRectLayer( usLayerID, &grRefresh, fErase );
		}else{
			pParent->AddDirtyRectLayer( usLayerID, &grRefresh, GW_REFRESH_BGNOERASE );
		}
	}
}
#endif /* _DISABLE_GLAYER_ */

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	ピクチャデータの設定
 *
 *	<parameter>		:	(i)void *pSelf;				
 *									:オブジェクト
 *						(i)unsigned char ucType;	
 *									:ピクチャデータを設定する状態
 *						(i)GImage *pPicutreData;	
 *									:ピクチャデータへのポインタ
 *
 *	<return>		:	前回使用していたピクチャデータへのポインタ
 *
 *	<description>	:	動的にピクチャデータを設定する。
 */
GImage *GCPanel::SetPictureData( GImage *pPictureData )
{
	GImage *pPrevPictureData;	/* 直前のピクチャデータ		*/
	int fRefresh = 1;

	/* 直前のピクチャデータを保持 */
	pPrevPictureData = m_pPictureData;

	/* ピクチャデータを設定 */
	m_pPictureData = pPictureData;

	/* 再描画要求を発行する/しないの確認処理 */

	/* 現在表示状態でない場合、再描画要求を出さずに終了 */
	if( fRefresh ){ 
		if( GetVisibleStatus() == FALSE ){
			fRefresh = 0;
		}
	}

	/* 設定する前と後の両方ともがNULLのとき再描画要求を発行しない */
	if( fRefresh ){
		if( pPrevPictureData == NULL && pPictureData == NULL ){
			fRefresh = 0;
		}
	}

	/* 再描画要求を発行しない場合直前のピクチャデータを返し終了 */
	if( fRefresh ){
		/* 再描画要求の発行 */
		AddRefreshRect(	NULL, GW_REFRESH_BGERASE );
	}


	/* 直前のピクチャデータを返す */
	return pPrevPictureData;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	ピクチャデータの取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	現在のピクチャデータへのポインタ
 *
 *	<description>	:	現在設定されているピクチャデータを返す。
 */
GImage *GCPanel::GetPictureData()
{
	/* ピクチャデータを返す */
	return m_pPictureData;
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
void GCPanel::Active()
{
	GCBaseWindowList *pChildList;
	void *pvItemPosition;
	GCBaseWindow *pChild = NULL;

	GCBaseWindow::Active();

	/* 子オブジェクトのリスト取得 */
	pChildList = GetChildList();

	/* リストの検索位置を初期化 */
	if( pChildList->FindFirstItem() == FALSE ){
		return;
	}

	/* リストの検索処理 */
	while( pChildList->FindNextItem( &pChild ) == TRUE ){
		pvItemPosition = pChildList->GetItemPosition();
		pChild->Active();
		pChildList->SetItemPosition( pvItemPosition );
	}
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
short GCPanel::GetLocaleChangeStatus(void)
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
 *				:	ロケール変更があったことをGPanelオブジェクト内
 *					のメンバ変数m_fChangeLocaleに記録する
 *
 *	<history>	:	'05.07.25	K. Hara		新規作成
 *
 */
void GCPanel::SetLocaleChangeStatus(void)
{
	m_fChangeLocale = TRUE;
}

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
short GCPanel::SetActiveCoordinate(short nActive)
{
	GCBaseWindowList *	pChildList	= NULL;
	GCBaseWindow *		pChild		= NULL;

#ifdef	CHECK_PARAMETER
	if(nActive < 0 || nActive > MAX_NUM_COORDINATE) {
		int	nCondition = 1;
		GABORTERROR(nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError(GERROR_BAD_PARAMETER);
		/* 異常終了		*/
		return FALSE;
	}
#endif/*CHECK_PARAMETER*/

	/* パネルの座標値を変更する		*/
	GCBaseWindow::SetActiveCoordinate(nActive);

	/* 子オブジェクトを検索			*/
	pChildList = GetChildList();
	if(pChildList->FindFirstItem()) {
		while(pChildList->FindNextItem(&pChild)) {
			/* 子オブジェクト(コントロール・図形)の座標値を変更する	*/
			((GCBaseWindow *)pChild)->SetActiveCoordinate(nActive);
		}
	}

	/* 正常終了		*/
	return TRUE;
}
#endif/*(_USE_MULTI_COORDINATE_ != 0)*/


/*
 *
 *	<summary>		:	座標位置のオブジェクト取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)GPoint gptPoint;	:ポインティングデバイスの座標位置
 *
 *	<return>		:	座標位置のオブジェクト
 *
 *	<description>	:	指定された座標位置の子オブジェクトを取得する。
 *
 *	<histroy>		:	作成/改定日	 担当者	改定内容
 *						2007/01/17	 孫諾	Ver.1.64.000 - 新規作成
 */
GCBaseWindow* GCPanel::GetPositionChild( GPoint gptPoint )
{
	GCBaseWindowList	*pChildList = NULL;
	GCBaseWindow		*pChild		= NULL;
	GRect				grChild		= { 0 };

	pChildList = GetChildList();
	/* リストの検索位置を初期化 */
	if( pChildList->FindLastItem() == FALSE )
		return NULL;

	/* リストの検索処理 */
	while( pChildList->FindPrevItem( &pChild ) ) {
		grChild = pChild->GetBounds();

		/* 座標がオブジェクトの外周矩形内か確認 */
		if( GRPointInRect( &gptPoint, &grChild ) ) {
			return pChild;
		}
	}
	return NULL;
}

/*
 *
 *	<summary>		:	不感領域を設定
 *
 *	<parameter>		:	(i)unsigned short usArea;	:不感領域の指定
 *						(i)unsigned long ulLength;	:不感領域の幅指定
 *
 *	<return>		:	なし
 *
 *	<description>	:	不感領域を設定する。
 *
 *	<histroy>		:	作成/改定日	 担当者	改定内容
 *						2007/09/15	 ILC	新規作成
 */
void GCPanel::SetNoResponseBaseArea(unsigned short usArea, long lLength )
{
	lLength = max( 0, lLength );
	lLength = min( 65535, lLength );

	switch( usArea ){
		case GBTN_NORESAREA_ROUND:
			m_usNoResponseBaseUp = (unsigned short)lLength;
			m_usNoResponseBaseDown = (unsigned short)lLength;
			m_usNoResponseBaseLeft = (unsigned short)lLength;
			m_usNoResponseBaseRight = (unsigned short)lLength;
			break;
		case GBTN_NORESAREA_UP:
			m_usNoResponseBaseUp = (unsigned short)lLength;
			break;
		case GBTN_NORESAREA_DOWN:
			m_usNoResponseBaseDown = (unsigned short)lLength;
			break;
		case GBTN_NORESAREA_LEFT:
			m_usNoResponseBaseLeft = (unsigned short)lLength;
			break;
		case GBTN_NORESAREA_RIGHT:
			m_usNoResponseBaseRight = (unsigned short)lLength;
			break;
		default:
			break;
	}
}

/*
 *
 *	<summary>		:	不感領域を取得
 *
 *	<parameter>		:	(i)unsigned short usArea;	:不感領域の指定
 *						(o)unsigned long *ulLength;	:不感領域の幅指定
 *
 *	<return>		:	なし
 *
 *	<description>	:	不感領域を取得する。
 *
 *	<histroy>		:	作成/改定日	 担当者	改定内容
 *						2007/09/15	 ILC	新規作成
 */
void GCPanel::GetNoResponseBaseArea(unsigned short usArea, long *lLength )
{
	switch( usArea ){
		case GBTN_NORESAREA_ROUND:
			if( m_usNoResponseBaseUp == m_usNoResponseBaseDown 
				&& m_usNoResponseBaseUp == m_usNoResponseBaseLeft
				&& m_usNoResponseBaseUp == m_usNoResponseBaseRight ){
				/* すべて同じ */
				*lLength = m_usNoResponseBaseUp;
			}else{
				/* どこか違う */
				*lLength = -1;
			}
			break;
		case GBTN_NORESAREA_UP:
			*lLength = m_usNoResponseBaseUp;
			break;
		case GBTN_NORESAREA_DOWN:
			*lLength = m_usNoResponseBaseDown;
			break;
		case GBTN_NORESAREA_LEFT:
			*lLength = m_usNoResponseBaseLeft;
			break;
		case GBTN_NORESAREA_RIGHT:
			*lLength = m_usNoResponseBaseRight;
			break;
		default:
			break;
	}
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	リリース動作種別設定処理
 *
 *	<parameter>		:	(i)unsigned char ucType;	:リリース動作種別
 *							GSCREEN_RELEASE_TYPE_NORMAL		通常動作
 *							GSCREEN_RELEASE_TYPE_OUTOFROUND	コントロール範囲外の時、特別処理	
 *
 *	<return>		:	なし
 *
 *	<description>	:	パネルのマウスリリース動作種別の設定を行う。
 *						GSCREEN_RELEASE_TYPE_NORMALの場合、マウスを離したタイミングで
 *						リリース動作を行う。
 *						GSCREEN_RELEASE_TYPE_OUTOFROUNDの場合、マウスが移動してコント
 *						ロールの範囲外に移動した時、リリース動作を行う。
 */
void GCPanel::SetReleaseType (unsigned char ucType)
{
	m_ucReleaseType = ucType;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	リリース動作種別取得処理
 *
 *	<parameter>		:	(o)unsigned char* ucType;	:リリース動作種別
 *
 *	<return>		:	なし
 *
 *	<description>	:	パネルのマウスリリース動作種別の取得を行う。
 *						GSCREEN_RELEASE_TYPE_NORMALの場合、マウスを離したタイミングで
 *						リリース動作を行う。
 *						GSCREEN_RELEASE_TYPE_OUTOFROUNDの場合、マウスが移動してコント
 *						ロールの範囲外に移動した時、リリース動作を行う。
 */
void GCPanel::GetReleaseType (unsigned char *ucType )
{
	*ucType = m_ucReleaseType;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	子オブジェクトの検索
 *
 *	<parameter>		:	(i)unsigned short usIdx;	:検索する子オブジェクトのインデックス
 *
 *	<return>		:	NULL固定
 *
 *	<description>	:	指定のインデックス値を持つGCPanelの子オブジェクトを返す。
 *						Panelクラスの継承クラス(GPanel00000など)でオーバライドして使用する。
 */
GCBaseWindow* GCPanel::GetChildAt( unsigned short usIdx )
{
	return (GCBaseWindow*)NULL;
}


