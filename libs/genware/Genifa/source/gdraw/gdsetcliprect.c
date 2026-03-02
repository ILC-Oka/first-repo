#include <genifa.h>
#include <gprivate.h>

/*
*
*   <histroy>:  0.00          インタフェース作成日
*
*	<summary>:	クリッピングエリア定義
*
*	<parameter>:	(i/o) HGDRAW hDraw				: 描画ハンドル
*					(i) GRect *pgrClip				: 矩形エリア
*
*	<return>:	なし
*
*	<description>:	画面上に文字やグラフィックを表示する矩形エリアをpgrClipと
*					して定義する。クリップエリアは物理／仮想座標どちらに対して
*					も使うことができ、設定はこの関数を呼んだ時点での座標系に対
*					して適用される。
*
*	<in/out>:		in:
*						hDraw:描画ハンドル
*							NULLの場合:異常処理
*						pgrClip:矩形エリア
*							NULLの場合:異常処理
*
*					out:
*						pgdDraw->grClipRect:
*							pgrClipが物理座標範囲内時のクリップ領域						
*
*	<exception>:	hDrawがNULLの場合:
*						描画ハンドル引数異常(エラーコードGERROR_BAD_DRAW_HANDLE)
*						戻り値なし
*					pgrClipがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値なし
*					クリップ領域が物理座標範囲外の場合:
*						クリップ領域異常(エラーコードGERROR_BAD_CLIP_RECT)
*						戻り値なし
*/
void	GDSetClipRect( HGDRAW hDraw, GRect *pgrClip )
{
	GDraw *pgdDraw;
	GRect grRect;
	short retValue;

#ifdef CHECK_DRAW_HANDLE
	if (hDraw == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_DRAW_HANDLE);
		GDSetError (hDraw, GERROR_BAD_DRAW_HANDLE);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pgrClip == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetError (hDraw, GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	pgdDraw = (GDraw*)hDraw;

	if(pgrClip == NULL)
	{
		GRDuplicateRect( &pgdDraw->grLocalRect, &pgdDraw->grClipRect );
		return;
	}

	GRDuplicateRect( pgrClip, &grRect );

	GRMapToScreenRect( hDraw, &grRect );
	retValue = GRInceptRect(&grRect,&pgdDraw->grLocalRect,&grRect);
#ifdef CHECK_CLIP_RECT
	if (!retValue) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_CLIP_RECT);
		GDSetError (hDraw, GERROR_BAD_CLIP_RECT);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	if(retValue) {
		GRDuplicateRect(&grRect,&pgdDraw->grClipRect);
	}
}

/*
*
*   <histroy>:  0.00          インタフェース作成日
*
*	<summary>:	クリッピングエリア取得
*
*	<parameter>:	(i/o) HGDRAW hDraw				: 描画ハンドル
*					(i) GRect *pgrClip				: 矩形エリア
*
*	<return>:	なし
*
*	<description>:	画面上に文字やグラフィックを表示する矩形エリアをpgrClipと
*					して取得する。クリップエリアは物理／仮想座標どちらに対して
*					も使うことができ、設定はこの関数を呼んだ時点での座標系で取
*					得する。
*
*	<in/out>:		in:
*						hDraw:描画ハンドル
*							NULLの場合:異常処理
*
*					out:
*						pgrClip:矩形エリア
*							NULLの場合:異常処理
*
*	<exception>:	hDrawがNULLの場合:
*						描画ハンドル引数異常(エラーコードGERROR_BAD_DRAW_HANDLE)
*						戻り値なし
*					pgrClipがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値なし
*/
void	GDGetClipRect( HGDRAW hDraw, GRect *pgrClip )
{
	GDraw *pgdDraw;

#ifdef CHECK_DRAW_HANDLE
	if (hDraw == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_DRAW_HANDLE);
		GDSetError (hDraw, GERROR_BAD_DRAW_HANDLE);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pgrClip == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetError (hDraw, GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	pgdDraw = (GDraw*)hDraw;

	GRDuplicateRect(&pgdDraw->grClipRect,pgrClip);
	GRMapToVirtualRect( hDraw, pgrClip );
}
