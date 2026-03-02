#include <stdlib.h>
#include <string.h>
#include <gwdc.h>
#include <gprivate.h>
#include <gscreen.h>

/*  2004.08.17 mod by ILC GEN2ALL-43 >> */
#define _MULTI_DIRTY_RECT_
/*  2004.08.17 mod by ILC GEN2ALL-43 << */

/*
 *	<summary>		:	GWDC用関数テーブル
 *
 *	<description>	:	GWDCおよびその親クラスで定義している関数
 *						テーブル構造体である。GWDCおよびその親ク
 *						ラスに関数を追加した場合、本テーブル構造体に追加
 *						する必要がある。
 */
static const GWDC_VMT vmt=
{
	GWDC_MessageProcedure,
	GWDC_CallBackMessageProcedure,

	GWDC_GetHGDRAW,
	GWDC_OffsetOrigin,
	GWDC_SetClipRect,
	GWDC_InceptClipRect,
	GWDC_BeginDraw,
	GWDC_EndDraw,
	GWDC_GetClipRect,
#ifndef	_DISABLE_GLAYER_
	GWDC_SetMaxLayer,
	GWDC_GetMaxLayer,
	GWDC_SetLayer,
	GWDC_GetLayer,
	GWDC_InitLayer,
	GWDC_BeginDrawLayer,
	GWDC_EndDrawLayer,
#endif /* _DISABLE_GLAYER_ */
	GWDC_BeginDrawDirtyRect,
	GWDC_EndDrawDirtyRect,
#ifndef	_DISABLE_GLAYER_
	GWDC_BeginDrawDirtyRectLayer,
	GWDC_EndDrawDirtyRectLayer,
#endif /* _DISABLE_GLAYER_ */
};

/*
 *	<histroy>		:  1.00    T.Sota	   関数作成		（2002/07/27)
 *
 *	<summary>		:	GWDC関数構造体取得
 *
 *	<parameter>		:	なし
 *
 *	<return>		:	関数構造体へのポインタ
 *
 *	<description>	:	GWDCオブジェクトの関数構造体へのポインタを
 *						取得する。本関数は、派生クラス内で親クラスの処理
 *						を呼び出す必要がある場合などに関数テーブルを取得
 *						するために使用する。
 */
const GWDC_VMT *GWGetGWDCVMT( void )	/*  ILC 引数がない場合の宣言修正 */
{
	return &vmt;
}

/*
 *	<histroy>		:  1.00    T.Sota	   関数作成		（2002/07/27)
 *
 *	<summary>		:	オブジェクト生成
 *
 *	<parameter>		:	(i)HGDRAW hDraw;	:描画ハンドル
 *
 *	<return>		:	NULL:		生成失敗
 *						NULL以外:	オブジェクトへのポインタ
 *
 *	<description>	:	GWDCオブジェクトのメモリを確保し、初期化を実施する。
 *
 *	<exception>		:	hDrawがNULLの場合:
 *						描画ハンドル引数異常(エラーコードGERROR_BAD_DRAW_HANDLE)
 *						戻り値:NULL
 */
GWDC* GWNewGWDC( HGDRAW hDraw )
{
	GWDC *pNewObject;

#ifdef CHECK_DRAW_HANDLE
	if (hDraw == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_DRAW_HANDLE);
		GDSetError (hDraw, GERROR_BAD_DRAW_HANDLE);
/* 		return NULL;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

/* 	pNewObject = (GWDC*)malloc(sizeof(GWDC)); */
	pNewObject = (GWDC*)GMMemoryAlloc( GMEM_SPACE_GWIN, 0, sizeof(GWDC));
	if( pNewObject == NULL )
		return NULL;

	GDMZeroClear( pNewObject, sizeof(GWDC) );
	GWInitGWDC( pNewObject,hDraw );
	
	return pNewObject;
}

/*
 *	<histroy>		:  1.00    T.Sota	   関数作成		（2002/07/27)
 *
 *	<summary>		:	初期化処理
 *
 *	<parameter>		:	(i)GWDC* pSelf;		:初期化を行うオブジェクト
 *						(i)HGDRAW hDraw;	:描画ハンドル
 *
 *	<return>		:	FALSE:	初期化失敗
 *						TRUE:	初期化成功
 *
 *	<description>	:	GWDCオブジェクトの初期化処理を行う。
 *						関数構造体(VMT)オブジェクトに関連付ける。
 *
 *	<exception>		:	hDrawがNULLの場合:
 *						描画ハンドル引数異常(エラーコードGERROR_BAD_DRAW_HANDLE)
 *						戻り値:FALSE
 *						pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GWInitGWDC( GWDC* pSelf, HGDRAW hDraw )
{
#ifdef CHECK_DRAW_HANDLE
	if (hDraw == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_DRAW_HANDLE);
		GDSetError (hDraw, GERROR_BAD_DRAW_HANDLE);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetError (hDraw, GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	GWInitGObject( (GObject*)pSelf );
	((GObject*)pSelf)->vmt = (const GObject_VMT*)&vmt;

	pSelf->hDraw = hDraw;

	return TRUE;
}

/*
 *	<histroy>		:  1.00 		 関数作成		
 *
 *	<summary>		:	描画ハンドルの取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	なし
 *
 *	<description>	:	描画ハンドルを取得する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:NULL
 */
HGDRAW GWDC_GetHGDRAW( void *pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return NULL;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return ((GWDC*)pSelf)->hDraw;
}

/*
 *	<histroy>		:  1.00 		 関数作成		
 *
 *	<summary>		:	原点位置の移動
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)short nX; :X座標のオフセット量
 *						(i)short nY; :Y座標のオフセット量
 *
 *	<return>		:	なし
 *
 *	<description>	:	原点位置を移動する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GWDC_OffsetOrigin( void* pSelf, short nX, short nY )
{
	GPoint gptOffset;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	GPTSetPoint( &gptOffset, nX, nY );
	GDOffsetLocalOrigin( ((GWDC*)pSelf)->hDraw, &gptOffset );
}

/*
 *	<histroy>		:  1.00 		 関数作成		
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
void GWDC_BeginDraw( void* pSelf, GRect *pRefreshRect )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pRefreshRect == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	if( pRefreshRect == NULL ) return;
	GDSetClipRect( ((GWDC*)pSelf)->hDraw, pRefreshRect );
	GRDuplicateRect( pRefreshRect, &((GWDC*)pSelf)->grClip );
	GDBeginDraw( ((GWDC*)pSelf)->hDraw );
}

/*
 *	<histroy>		:  1.00 		 関数作成		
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
void GWDC_EndDraw( void* pSelf )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif


	GDFlushScreen( ((GWDC*)pSelf)->hDraw, ((GWDC*)pSelf)->grClip.nXmin, ((GWDC*)pSelf)->grClip.nYmin, 
							(short)(((GWDC*)pSelf)->grClip.nXmax - ((GWDC*)pSelf)->grClip.nXmin + 1), 
							(short)(((GWDC*)pSelf)->grClip.nYmax - ((GWDC*)pSelf)->grClip.nYmin + 1) );

	GDEndDraw( ((GWDC*)pSelf)->hDraw );
}

/*
 *	<histroy>		:  1.00 		 関数作成		
 *
 *	<summary>		:	クリッピング領域定義
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)GRect *pClip;	:クリッピング領域
 *
 *	<return>		:	なし
 *
 *	<description>	:	クリッピング領域をpClipとして定義する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 *						pClipがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値なし
 */
void GWDC_SetClipRect( void* pSelf, GRect *pClip )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pClip == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	GDSetClipRect( ((GWDC*)pSelf)->hDraw, pClip );
}

/*
 *	<histroy>		:  1.00 		 関数作成		
 *
 *	<summary>		:	現在のクリッピング領域の重なる部分のクリッピング定義
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)GRect *pClip;	:クリッピング領域
 *						(o)GRect *pOldClip;	:直前のクリッピング領域
 *
 *	<return>		:	FALSE:	クリッピング領域なし
 *						TRUE:	クリッピング領域あり
 *
 *	<description>	:	クリッピング領域を現在のクリッピング領域とpClipとの
 *						重なり部分として定義する。
 *
 *	<exception>		:	pSelfがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 *						pClipがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 *						pOldClipがNULLの場合:
 *						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
 *						戻り値:FALSE
 */
short GWDC_InceptClipRect( void* pSelf, GRect *pClip, GRect *pOldClip )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pClip == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pOldClip == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return GDInceptClipRect( ((GWDC*)pSelf)->hDraw, pClip, pOldClip );
}

/*
 *	<histroy>		:  1.00 		 関数作成		
 *
 *	<summary>		:	クリッピング領域の取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)GRect *pRect;	:矩形領域
 *
 *	<return>		:	なし
 *
 *	<description>	:	現在のクリッピング領域を取得する。
 */
void GWDC_GetClipRect( void *pSelf, GRect *pRect )
{
	*pRect = ((GWDC*)pSelf)->grClip;
}

#ifndef	_DISABLE_GLAYER_
/*
 *	<histroy>		:  1.00 		 関数作成		
 *
 *	<summary>		:	最大レイヤ数の設定
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)unsigned short usMaxLayer;	:最大レイヤ数
 *
 *	<return>		:	なし
 *
 *	<description>	:	最大レイヤ数を設定する。
 */
void GWDC_SetMaxLayer( void *pSelf, unsigned short usMaxLayer )
{
	((GWDC*)pSelf)->usMaxLayer = usMaxLayer;
}

/*
 *	<histroy>		:  1.00 		 関数作成		
 *
 *	<summary>		:	最大レイヤ数の取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	最大レイヤ数
 *
 *	<description>	:	最大レイヤ数を取得する。
 */
unsigned short GWDC_GetMaxLayer( void *pSelf )
{
	return ((GWDC*)pSelf)->usMaxLayer;
}

/*
 *	<histroy>		:  1.00 		 関数作成		
 *
 *	<summary>		:	現在レイヤの設定
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)unsigned short usLayer;	:レイヤID
 *
 *	<return>		:	なし
 *
 *	<description>	:	レイヤの設定を設定する。
 */
void GWDC_SetLayer( void *pSelf, unsigned short usLayer )
{
	GLayer *	pLayer;

	/* 描画コンテキストにレイヤIDを設定する		*/
	((GWDC*)pSelf)->usLayer = usLayer;
	/* リソースからレイヤー情報を取得する		*/
	pLayer = GRCLoadLayer( GWGetVmt( GScreen_VMT, GWGetScreen() )->GetID( GWGetScreen() ), ((GWDC*)pSelf)->usLayer );
	/* 描画ハンドルにレイヤー情報を設定する		*/
	GDSetVram( ((GWDC*)pSelf)->hDraw, pLayer->nType, NULL );

	/* パレットの使用有無に合わせて色環境を設定 >> */
	if( pLayer->ulStatus & GLAYER_USE_PALETTE ){
		/* 色環境をダイレクトカラーに設定 */
		GDSetColorMode( ((GWDC*)pSelf)->hDraw, GCOLOR_INDEX_COLOR_MODE );
	}else{
		/* 色環境をダイレクトカラーに設定 */
		GDSetColorMode( ((GWDC*)pSelf)->hDraw, GCOLOR_DIRECT_COLOR_MODE );
		/* カラーマスク情報を描画ハンドルに設定する	*/
		GDSetColorMask( ((GWDC*)pSelf)->hDraw, 1, pLayer->gcRedMask, pLayer->gcGreenMask, pLayer->gcBlueMask );
	}
	/* パレットの使用有無に合わせて色環境を設定 << */
}

/*
 *	<histroy>		:  1.00 		 関数作成		
 *
 *	<summary>		:	現在レイヤの取得
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	現在のレイヤ
 *
 *	<description>	:	現在のレイヤを取得する。
 */
unsigned short GWDC_GetLayer( void *pSelf )
{
	return ((GWDC*)pSelf)->usLayer;
}

/*
 *	<histroy>		:  1.00 		 関数作成		
 *
 *	<summary>		:	レイヤの初期化
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *
 *	<return>		:	FALSE:初期化失敗
 *						TRUE:初期化成功
 *
 *	<description>	:	レイヤ環境を初期化する。
 */
short GWDC_InitLayer( void *pSelf )
{
	int i;
	GLayer *pLayer;
	GPaletteHeader *pPalette;

	for( i = 0; i < ((GWDC*)pSelf)->usMaxLayer; i++ ){
		/* レイヤー情報をリソースからロード取得する						*/
		pLayer = GRCLoadLayer( GWGetVmt( GScreen_VMT, GWGetScreen() )->GetID( GWGetScreen() ), (short)(i+1) );
		/* 描画先レイヤー(VRAMハンドル)を描画ハンドルに設定する			*/
		GDSetVram( ((GWDC*)pSelf)->hDraw, pLayer->nType, NULL );

		/* パレットの使用有無に合わせて色環境を設定 >> */
		if( pLayer->ulStatus & GLAYER_USE_PALETTE ){
			/* 色環境をダイレクトカラーに設定 */
			/* (GDSetLayerParam内でマスク情報を使用するため)				*/
			GDSetColorMode( ((GWDC*)pSelf)->hDraw, GCOLOR_INDEX_COLOR_MODE );
		}else{
			/* 色環境をダイレクトカラーに設定 */
			GDSetColorMode( ((GWDC*)pSelf)->hDraw, GCOLOR_DIRECT_COLOR_MODE );
			/* カラーマスク情報を描画ハンドルに設定する	*/
			/* (GDSetLayerParam内でマスク情報を使用するため)				*/
			GDSetColorMask( ((GWDC*)pSelf)->hDraw, 1, pLayer->gcRedMask, pLayer->gcGreenMask, pLayer->gcBlueMask );
		}
		/* パレットの使用有無に合わせて色環境を設定 << */

		/* レイヤー情報を描画ハンドルに設定する							*/
		GDSetLayerParam( ((GWDC*)pSelf)->hDraw, pLayer );
		/* インデックスカラーが選択されていればパレット情報を設定する	*/
		if( pLayer->ulStatus & GLAYER_USE_PALETTE ){
			pPalette = GRCLoadPalette( pLayer->usPaletteID );
			GDSetPalette( ((GWDC*)pSelf)->hDraw, 0, pPalette->usCnt, pPalette->pData );
		}
	}

	return TRUE;
}

/*
 *	<histroy>		:  1.00 		 関数作成		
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
void GWDC_BeginDrawLayer( void* pSelf, char *pRefresh, GRect *pRefreshRect )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pRefreshRect == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	memcpy( ((GWDC*)pSelf)->cRefresh, pRefresh, sizeof(char)*((GWDC*)pSelf)->usMaxLayer );
	memcpy( ((GWDC*)pSelf)->grClipLayer, pRefreshRect, sizeof(GRect)*((GWDC*)pSelf)->usMaxLayer );
	GDBeginDraw( ((GWDC*)pSelf)->hDraw );
}

/*
 *	<histroy>		:  1.00 		 関数作成		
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
void GWDC_EndDrawLayer( void* pSelf )
{
	int i;
	GLayer *pLayer;
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	for( i = 0; i < ((GWDC*)pSelf)->usMaxLayer; i++ ){
		if( ((GWDC*)pSelf)->cRefresh[i] == TRUE ){
			pLayer = GRCLoadLayer( GWGetVmt( GScreen_VMT, GWGetScreen() )->GetID( GWGetScreen() ), (short)(i+1) );
			GDSetVram( ((GWDC*)pSelf)->hDraw, pLayer->nType, NULL );
			GDFlushScreen( ((GWDC*)pSelf)->hDraw, ((GWDC*)pSelf)->grClipLayer[i].nXmin, ((GWDC*)pSelf)->grClipLayer[i].nYmin, 
									(short)(((GWDC*)pSelf)->grClipLayer[i].nXmax - ((GWDC*)pSelf)->grClipLayer[i].nXmin + 1), 
									(short)(((GWDC*)pSelf)->grClipLayer[i].nYmax - ((GWDC*)pSelf)->grClipLayer[i].nYmin + 1) );
		}
	}
	GDEndDraw( ((GWDC*)pSelf)->hDraw );
}
#endif /* _DISABLE_GLAYER_ */

/*  2004.08.17 mod by ILC GEN2ALL-43 >> */
/*
 *	<histroy>		:  1.00 		 関数作成		
 *
 *	<summary>		:	描画処理の開始
 *
 *	<parameter>		:	(i)void *pSelf;	:オブジェクト
 *						(i)GRect *pRefreshRect;	:再描画を行う領域
 *						(i)GDirtyRect *pDirtyRect; :再描画領域管理構造体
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
void GWDC_BeginDrawDirtyRect( void* pSelf, GRect *pRefreshRect, GDirtyRect *pDirtyRect )
{
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pRefreshRect == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	if( pRefreshRect == NULL ) return;
	GDSetClipRect( ((GWDC*)pSelf)->hDraw, pRefreshRect );
	GRDuplicateRect( pRefreshRect, &((GWDC*)pSelf)->grClip );
	GDRDuplicateDirtyRect( pDirtyRect, &((GWDC*)pSelf)->gdrRefresh );
	GDBeginDraw( ((GWDC*)pSelf)->hDraw );
}

/*
 *	<histroy>		:  1.00 		 関数作成		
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
void GWDC_EndDrawDirtyRect( void* pSelf )
{
	int j;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

#if  (_USE_FLIP_SCREEN_ != 0)
	GDFlipScreen( ((GWDC*)pSelf)->hDraw );
#endif/*_USE_FLIP_SCREEN_*/

	for( j = 0; j < GDRGetDirtyRectNum( &((GWDC*)pSelf)->gdrRefresh ); j++ ){
		GDFlushScreen( ((GWDC*)pSelf)->hDraw,  GDRGetDirtyRect( &((GWDC*)pSelf)->gdrRefresh )[j].nXmin, GDRGetDirtyRect( &((GWDC*)pSelf)->gdrRefresh )[j].nYmin, 
								(short)(GDRGetDirtyRect( &((GWDC*)pSelf)->gdrRefresh )[j].nXmax - GDRGetDirtyRect( &((GWDC*)pSelf)->gdrRefresh )[j].nXmin + 1), 
								(short)(GDRGetDirtyRect( &((GWDC*)pSelf)->gdrRefresh )[j].nYmax - GDRGetDirtyRect( &((GWDC*)pSelf)->gdrRefresh )[j].nYmin + 1) );
	}

	GDEndDraw( ((GWDC*)pSelf)->hDraw );
}

#ifndef	_DISABLE_GLAYER_
/*
 *	<histroy>		:  1.00 		 関数作成		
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
void GWDC_BeginDrawDirtyRectLayer( void* pSelf, char *pRefresh, GRect *pRefreshRect, GDirtyRect *pDirtyRect )
{
	int i;
#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pRefreshRect == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	memcpy( ((GWDC*)pSelf)->cRefresh, pRefresh, sizeof(char)*((GWDC*)pSelf)->usMaxLayer );
	memcpy( ((GWDC*)pSelf)->grClipLayer, pRefreshRect, sizeof(GRect)*((GWDC*)pSelf)->usMaxLayer );
	for( i = 0; i < ((GWDC*)pSelf)->usMaxLayer; i++ ){
		GDRDuplicateDirtyRect( &pDirtyRect[i], &((GWDC*)pSelf)->gdrRefreshLayer[i] );
	}
	GDBeginDraw( ((GWDC*)pSelf)->hDraw );
}

/*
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
 *
 *	<histroy>		:	1.00		  関数作成
 *						2005.11.30	Ver.1.62.000	原
 *						  - フリップ方式の画面切換に対応するコードを追加
 *
 */
void GWDC_EndDrawDirtyRectLayer( void* pSelf )
{
	int		i;
	int		j;
	GLayer *pLayer;

#ifdef CHECK_PARAMETER
	if (pSelf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

#if  (_USE_FLIP_SCREEN_ != 0)
	for( i = 0; i < ((GWDC*)pSelf)->usMaxLayer; i++ ){
		if( ((GWDC*)pSelf)->cRefresh[i] == TRUE ){
			pLayer = GRCLoadLayer( GWGetVmt( GScreen_VMT, GWGetScreen() )->GetID( GWGetScreen() ), (short)(i+1) );
			GDSetVram( ((GWDC*)pSelf)->hDraw, pLayer->nType, NULL );
			GDFlipScreen( ((GWDC*)pSelf)->hDraw );
		}
	}
#endif/*_USE_FLIP_SCREEN_*/

	for( i = 0; i < ((GWDC*)pSelf)->usMaxLayer; i++ ){
		if( ((GWDC*)pSelf)->cRefresh[i] == TRUE ){
			pLayer = GRCLoadLayer( GWGetVmt( GScreen_VMT, GWGetScreen() )->GetID( GWGetScreen() ), (short)(i+1) );
			GDSetVram( ((GWDC*)pSelf)->hDraw, pLayer->nType, NULL );
			for( j = 0; j < GDRGetDirtyRectNum( &((GWDC*)pSelf)->gdrRefreshLayer[i] ); j++ ){
				GDFlushScreen( ((GWDC*)pSelf)->hDraw,  GDRGetDirtyRect( &((GWDC*)pSelf)->gdrRefreshLayer[i] )[j].nXmin, GDRGetDirtyRect( &((GWDC*)pSelf)->gdrRefreshLayer[i] )[j].nYmin, 
										(short)(GDRGetDirtyRect( &((GWDC*)pSelf)->gdrRefreshLayer[i] )[j].nXmax - GDRGetDirtyRect( &((GWDC*)pSelf)->gdrRefreshLayer[i] )[j].nXmin + 1), 
										(short)(GDRGetDirtyRect( &((GWDC*)pSelf)->gdrRefreshLayer[i] )[j].nYmax - GDRGetDirtyRect( &((GWDC*)pSelf)->gdrRefreshLayer[i] )[j].nYmin + 1) );
			}
		}
	}
	GDEndDraw( ((GWDC*)pSelf)->hDraw );
}
#endif /* _DISABLE_GLAYER_ */
/*  2004.08.17 mod by ILC GEN2ALL-43 << */
