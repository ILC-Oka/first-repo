#include <genifa.h>
#include <gprivate.h>


/*
*
*   <histroy>:  0.00          インタフェース作成日
*
*	<summary>:	指定矩形と現在のクリップ領域との重なり部分へのクリップ
*				*
*	<parameter>:	(i/o) HGDRAW hDraw;				: 描画ハンドル
*					(i) GRect *pgrClip;				: 矩形エリア
*					(o) GRect *pOldClip;			: 変更前のクリップエリア
*
*	<return>:	FALSE:	クリップ失敗
*				TRUE:	クリップ成功
*
*	<description>:	画面上に文字やグラフィックを表示する矩形エリアをpgrClipと
*					現在のクリップエリアとの重なり部分に対して定義する。
*					それまでのクリップ領域はpOldClipに格納する。
*					クリップエリアは物理／仮想座標どちらに対しても使うことが
*					でき、設定はこの関数を呼んだ時点での座標系に対して適用される。
*
*	<exception>:	hDrawがNULLの場合:
*						描画ハンドル引数異常(エラーコードGERROR_BAD_DRAW_HANDLE)
*						戻り値:FALSE
*					pgrClipがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値:FALSE
*					pOldClipがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値:FALSE
*/
short	GDInceptClipRect( HGDRAW hDraw, GRect *pgrClip, GRect *pOldClip )
{
	GDraw *pgdDraw;
	GRect grRect;

#ifdef CHECK_DRAW_HANDLE
	if (hDraw == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_DRAW_HANDLE);
		GDSetError (hDraw, GERROR_BAD_DRAW_HANDLE);
/* 		return(FALSE);	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pgrClip == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetError (hDraw, GERROR_BAD_PARAMETER);
/* 		return(FALSE);	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pOldClip == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetError (hDraw, GERROR_BAD_PARAMETER);
/* 		return(FALSE);	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	pgdDraw = (GDraw*)hDraw;

	if(pgrClip == NULL)
	{
		return FALSE;
	}

	GRDuplicateRect( pgrClip, &grRect );

	GRMapToScreenRect( hDraw, &grRect );
	if(!GRInceptRect(&grRect,&pgdDraw->grLocalRect,&grRect))
		return FALSE;
	if(!GRInceptRect(&grRect,&pgdDraw->grClipRect,&grRect))
		return FALSE;
	if( pOldClip != NULL ){
		GRDuplicateRect(&pgdDraw->grClipRect,pOldClip);
		GRMapToVirtualRect( hDraw, pOldClip );
	}
	GRDuplicateRect(&grRect,&pgdDraw->grClipRect);
	return TRUE;
}
