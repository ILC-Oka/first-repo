#include "gcwdc.hpp"
#include <gprivate.h>
#include <gcscreen.hpp>
// 2004.08.17 mod by ILC GEN2ALL-43 >>
#define _MULTI_DIRTY_RECT_
// 2004.08.17 mod by ILC GEN2ALL-43 <<

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	コンストラクタ
 *
 *	<parameter>		:	(i)HGDRAW hDraw;	:描画ハンドル
 *
 *	<return>		:	なし
 *
 *	<description>	:	コンストラクタ
 *
 *	<exception>		:	hDrawがNULLの場合:
 *						描画ハンドル引数異常(エラーコードGERROR_BAD_DRAW_HANDLE)
 *						戻り値:NULL
 */
GCWDC::GCWDC( HGDRAW hDraw )
{
#ifdef CHECK_DRAW_HANDLE
	if (hDraw == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_DRAW_HANDLE);
		GDSetError (hDraw, GERROR_BAD_DRAW_HANDLE);
		return;
	}
#endif

	m_hDraw = hDraw;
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
GCWDC::~GCWDC()
{

}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	描画ハンドルの取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<description>	:	描画ハンドルを取得する。
 */
HGDRAW GCWDC::GetHGDRAW()
{
	return m_hDraw;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	原点位置の移動
 *
 *	<parameter>		:	(i)short nX; :X座標のオフセット量
 *						(i)short nY; :Y座標のオフセット量
 *
 *	<return>		:	なし
 *
 *	<description>	:	原点位置を移動する。
 */
void GCWDC::OffsetOrigin( short nX, short nY )
{
	GPoint gptOffset;
	GPTSetPoint( &gptOffset, nX, nY );
	GDOffsetLocalOrigin( m_hDraw, &gptOffset );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	描画処理の開始
 
 *	<parameter>		:	GRect *pRefreshRect;	:再描画を行う領域
 *
 *	<return>		:	なし
 *
 *	<description>	:	描画処理の開始。
 *
 *	<exception>		:	pRefreshRectがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCWDC::BeginDraw( GRect *pRefreshRect )
{
#ifdef CHECK_PARAMETER
	if (pRefreshRect == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif

	if( pRefreshRect == NULL ) return;
	GDSetClipRect( m_hDraw, pRefreshRect );
	GRDuplicateRect( pRefreshRect, &m_grClip );
	GDBeginDraw( m_hDraw );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	描画処理の終了
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<description>	:	描画処理の終了。
 */
void GCWDC::EndDraw()
{
	GDFlushScreen( m_hDraw, m_grClip.nXmin, m_grClip.nYmin, 
							(short)(m_grClip.nXmax - m_grClip.nXmin + 1), 
							(short)(m_grClip.nYmax - m_grClip.nYmin + 1) );
	GDEndDraw( m_hDraw );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	クリッピング領域定義
 *
 *	<parameter>		:	(i)GRect *pClip;	:クリッピング領域
 *
 *	<return>		:	なし
 *
 *	<description>	:	クリッピング領域をpClipとして定義する。
 *
 *	<exception>		:	pClipがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCWDC::SetClipRect( GRect *pClip )
{
#ifdef CHECK_PARAMETER
	if (pClip == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif

	GDSetClipRect( m_hDraw, pClip );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	現在のクリッピング領域の重なる部分のクリッピング定義
 *
 *	<parameter>		:	(i)GRect *pClip;	:クリッピング領域
 *						(o)GRect *pOldClip;	:直前のクリッピング領域
 *
 *	<return>		:	FALSE:	クリッピング領域なし
 *						TRUE:	クリッピング領域あり
 *
 *	<description>	:	クリッピング領域を現在のクリッピング領域とpClipとの
 *						重なり部分として定義する。
 *
 *	<exception>		:	pClipがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 *						pOldClipがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GCWDC::InceptClipRect( GRect *pClip, GRect *pOldClip )
{
#ifdef CHECK_PARAMETER
	if (pClip == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif
#ifdef CHECK_PARAMETER
	if (pOldClip == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif

	return GDInceptClipRect( m_hDraw, pClip, pOldClip );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	メモリ取得
 *
 *	<parameter>		:	size_t stAllocateBlock;	:取得メモリサイズ
 *
 *	<return>		:	NULL:取得失敗
 *						NULL以外:取得したメモリへのポインタ
 *
 *	<description>	:	オブジェクトで使用するメモリを確保する。
 *
 */
#ifdef ENABLE_EXCEPTION
void *GCWDC::operator new( size_t stAllocateBlock ) throw()
#else
void *GCWDC::operator new( size_t stAllocateBlock )
#endif
{
    return GMMemoryAlloc( GMEM_SPACE_GWIN, 0, stAllocateBlock );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	メモリ解放
 *
 *	<parameter>		:	void *pvMem;	:解放するメモリ
 *
 *	<return>		:	なし
 *
 *	<description>	:	オブジェクトで使用したメモリを解放する。
 *
 */
void GCWDC::operator delete( void *pvMem )
{
    GMMemoryFree( GMEM_SPACE_GWIN, 0, pvMem );
}


/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	クリッピング領域の取得
 *
 *	<parameter>		:	(i)GRect *pRect;	:矩形領域
 *
 *	<return>		:	なし
 *
 *	<description>	:	現在のクリッピング領域を取得する。
 */
void GCWDC::GetClipRect( GRect *pRect )
{
	*pRect = m_grClip;
}

#ifndef	_DISABLE_GLAYER_
/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	最大レイヤ数の設定
 *
 *	<parameter>		:	(i)unsigned short usMaxLayer;	:最大レイヤ数
 *
 *	<return>		:	なし
 *
 *	<description>	:	最大レイヤ数を設定する。
 */
void GCWDC::SetMaxLayer( unsigned short usMaxLayer )
{
	m_usMaxLayer = usMaxLayer;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	最大レイヤ数の取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	最大レイヤ数
 *
 *	<description>	:	最大レイヤ数を取得する。
 */
unsigned short GCWDC::GetMaxLayer()
{
	return m_usMaxLayer;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	現在レイヤの設定
 *
 *	<parameter>		:	(i)unsigned short usLayer;	:レイヤID
 *
 *	<return>		:	なし
 *
 *	<description>	:	レイヤの設定を設定する。
 */
void GCWDC::SetLayer( unsigned short usLayer )
{
	GLayer *	pLayer;

	/* 描画コンテキストにレイヤIDを設定する		*/
	m_usLayer = usLayer;
	/* リソースからレイヤー情報を取得する		*/
	pLayer = GRCLoadLayer( GCWGetScreen()->GetID(), m_usLayer );
	/* 描画ハンドルにレイヤー情報を設定する		*/
	GDSetVram( m_hDraw, pLayer->nType, NULL );
	/* パレットの使用有無に合わせて色環境を設定 >> */
	if( pLayer->ulStatus & GLAYER_USE_PALETTE ){
		/* 色環境をダイレクトカラーに設定 */
		GDSetColorMode( m_hDraw, GCOLOR_INDEX_COLOR_MODE );
	}else{
		/* 色環境をダイレクトカラーに設定 */
		GDSetColorMode( m_hDraw, GCOLOR_DIRECT_COLOR_MODE );
		/* カラーマスク情報を描画ハンドルに設定する	*/
		GDSetColorMask( m_hDraw, 1, pLayer->gcRedMask, pLayer->gcGreenMask, pLayer->gcBlueMask );
	}
	/* パレットの使用有無に合わせて色環境を設定 << */
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	現在レイヤの取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	現在のレイヤ
 *
 *	<description>	:	現在のレイヤを取得する。
 */
unsigned short GCWDC::GetLayer()
{
	return m_usLayer;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	レイヤの初期化
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	FALSE:初期化失敗
 *						TRUE:初期化成功
 *
 *	<description>	:	レイヤ環境を初期化する。
 */
short GCWDC::InitLayer()
{
	int i;
	GLayer *pLayer;
	GPaletteHeader *pPalette;

	for( i = 0; i < m_usMaxLayer; i++ ){
		/* レイヤー情報をリソースからロード取得する						*/
		pLayer = GRCLoadLayer( GCWGetScreen()->GetID(), (short)(i+1) );
		/* 描画先レイヤー(VRAMハンドル)を描画ハンドルに設定する			*/
		GDSetVram( m_hDraw, pLayer->nType, NULL );

		/* パレットの使用有無に合わせて色環境を設定 >> */
		if( pLayer->ulStatus & GLAYER_USE_PALETTE ){
			/* 色環境をダイレクトカラーに設定 */
			/* (GDSetLayerParam内でマスク情報を使用するため)				*/
			GDSetColorMode( m_hDraw, GCOLOR_INDEX_COLOR_MODE );
		}else{
			/* 色環境をダイレクトカラーに設定 */
			GDSetColorMode( m_hDraw, GCOLOR_DIRECT_COLOR_MODE );
			/* カラーマスク情報を描画ハンドルに設定する	*/
			/* (GDSetLayerParam内でマスク情報を使用するため)				*/
			GDSetColorMask( m_hDraw, 1, pLayer->gcRedMask, pLayer->gcGreenMask, pLayer->gcBlueMask );
		}
		/* パレットの使用有無に合わせて色環境を設定 << */

		/* レイヤー情報を描画ハンドルに設定する							*/
		GDSetLayerParam( m_hDraw, pLayer );
		/* インデックスカラーが選択されていればパレット情報を設定する	*/
		if( pLayer->ulStatus & GLAYER_USE_PALETTE ){
			pPalette = GRCLoadPalette( pLayer->usPaletteID );
			GDSetPalette( m_hDraw, 0, pPalette->usCnt, pPalette->pData );
		}
	}

	return TRUE;
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	描画処理の開始
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)GRect *pRefreshRect;	:再描画を行う領域
 *
 *	<return>		:	なし
 *
 *	<description>	:	描画処理の開始。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pRefreshRectがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCWDC::BeginDrawLayer( char *pRefresh, GRect *pRefreshRect )
{
#ifdef CHECK_PARAMETER
	if (pRefreshRect == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif

	memcpy( m_cRefresh, pRefresh, sizeof(char)*m_usMaxLayer );
	memcpy( m_grClipLayer, pRefreshRect, sizeof(GRect)*m_usMaxLayer );
	GDBeginDraw( m_hDraw );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	描画処理の終了
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	なし
 *
 *	<description>	:	描画処理の終了。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCWDC::EndDrawLayer()
{
	int i;
	GLayer *pLayer;

	for( i = 0; i < m_usMaxLayer; i++ ){
		if( m_cRefresh[i] == TRUE ){
			pLayer = GRCLoadLayer( GCWGetScreen()->GetID(), (short)(i+1) );
			GDSetVram( m_hDraw, pLayer->nType, NULL );
			GDFlushScreen( m_hDraw, m_grClipLayer[i].nXmin, m_grClipLayer[i].nYmin, 
									(short)(m_grClipLayer[i].nXmax - m_grClipLayer[i].nXmin + 1), 
									(short)(m_grClipLayer[i].nYmax - m_grClipLayer[i].nYmin + 1) );
		}
	}
	GDEndDraw( m_hDraw );
}
#endif /* _DISABLE_GLAYER_ */

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	描画処理の開始
 *
 *	<parameter>		:	(i)GRect *pRefreshRect;	:再描画を行う領域
 *						(i)GDirtyRect *pDirtyRect; :再描画領域管理構造体
 *
 *	<return>		:	なし
 *
 *	<description>	:	描画処理の開始。
 *
 *	<exception>		:	pRefreshRectがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCWDC::BeginDrawDirtyRect( GRect *pRefreshRect, GDirtyRect *pDirtyRect )
{
#ifdef CHECK_PARAMETER
	if (pRefreshRect == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif

	if( pRefreshRect == NULL ) return;
	GDSetClipRect( m_hDraw, pRefreshRect );
	GRDuplicateRect( pRefreshRect, &m_grClip );
	GDRDuplicateDirtyRect( pDirtyRect, &m_gdrRefresh );
	GDBeginDraw( m_hDraw );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	描画処理の終了
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<description>	:	描画処理の終了。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCWDC::EndDrawDirtyRect( void )
{
	int j;

	for( j = 0; j < GDRGetDirtyRectNum( &m_gdrRefresh ); j++ ){
		GDFlushScreen( m_hDraw,  GDRGetDirtyRect( &m_gdrRefresh )[j].nXmin, GDRGetDirtyRect( &m_gdrRefresh )[j].nYmin, 
								(short)(GDRGetDirtyRect( &m_gdrRefresh )[j].nXmax - GDRGetDirtyRect( &m_gdrRefresh )[j].nXmin + 1), 
								(short)(GDRGetDirtyRect( &m_gdrRefresh )[j].nYmax - GDRGetDirtyRect( &m_gdrRefresh )[j].nYmin + 1) );
	}

	GDEndDraw( m_hDraw );
}

#ifndef	_DISABLE_GLAYER_
/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	描画処理の開始
 *
 *	<parameter>		:	(i)GRect *pRefreshRect;	:再描画を行う領域
 *
 *	<return>		:	なし
 *
 *	<description>	:	描画処理の開始。
 *
 *	<exception>		:	pRefreshRectがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GCWDC::BeginDrawDirtyRectLayer( char *pRefresh, GRect *pRefreshRect, GDirtyRect *pDirtyRect )
{
	int i;

#ifdef CHECK_PARAMETER
	if (pRefreshRect == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif

	memcpy( m_cRefresh, pRefresh, sizeof(char)*m_usMaxLayer );
	memcpy( m_grClipLayer, pRefreshRect, sizeof(GRect)*m_usMaxLayer );
	for( i = 0; i < m_usMaxLayer; i++ ){
		GDRDuplicateDirtyRect( &pDirtyRect[i], &m_gdrRefreshLayer[i] );
	}
	GDBeginDraw( m_hDraw );
}

/*
 *	<histroy>		:  1.00          関数作成		
 *
 *	<summary>		:	描画処理の終了
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	なし
 *
 *	<description>	:	描画処理の終了。
 *
 *	<exception>		:	戻り値なし
 */
void GCWDC::EndDrawDirtyRectLayer( void )
{
	int i;
	int j;
	GLayer *pLayer;

	for( i = 0; i < m_usMaxLayer; i++ ){
		if( m_cRefresh[i] == TRUE ){
			pLayer = GRCLoadLayer( GCWGetScreen()->GetID(), (short)(i+1) );
			GDSetVram( m_hDraw, pLayer->nType, NULL );
			for( j = 0; j < GDRGetDirtyRectNum( &m_gdrRefreshLayer[i] ); j++ ){
				GDFlushScreen( m_hDraw,  GDRGetDirtyRect( &m_gdrRefreshLayer[i] )[j].nXmin, GDRGetDirtyRect( &m_gdrRefreshLayer[i] )[j].nYmin, 
										(short)(GDRGetDirtyRect( &m_gdrRefreshLayer[i] )[j].nXmax - GDRGetDirtyRect( &m_gdrRefreshLayer[i] )[j].nXmin + 1), 
										(short)(GDRGetDirtyRect( &m_gdrRefreshLayer[i] )[j].nYmax - GDRGetDirtyRect( &m_gdrRefreshLayer[i] )[j].nYmin + 1) );
			}
		}
	}
	GDEndDraw( m_hDraw );
}
#endif /* _DISABLE_GLAYER_ */
