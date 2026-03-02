#include <genifa.h>
#include <gprivate.h>

/*
*
*   <histroy>:  0.00          インタフェース作成	
*				1.00			関数作成			
*
*	<summary>:	線の太さ設定
*
*	<parameter>:	(i/o) HGDRAW hDraw			: 描画ハンドル
*					(i) short nX				: X方向の太さ　
*					(i) short nY				: Y方向の太さ
*					
*	<return>:	なし
*
*	<description>:	直線や線の外周線の線の太さを設定する。
*					nXで横方向の太さ、nYで縦方向の太さとなる。
*
*	<in/out>:		in:
*						hDraw:描画ハンドル
*							NULLの場合:異常処理
*						nX:X方向の太さの設定値	
*						nY:Y方向の太さの設定値
*
*					out:
*						pgdDraw->gptPenSize:nX､nYの設定値を格納
*
*	<exception>:	hDrawがNULLの場合:
*						描画ハンドル引数異常(エラーコードGERROR_BAD_DRAW_HANDLE)
*						戻り値なし
*/
void	GDSetPenSize( HGDRAW hDraw, short nX, short nY )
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

	pgdDraw = (GDraw*)hDraw;
	pgdDraw->gptPenSize.nX = (short)max(1,nX);		/* must be +ve */
#if		(_USE_LINE_REPEAT_ == 0)
	pgdDraw->gptPenSize.nY = (short)max(1,nY);		/* must be +ve */
#else /**/
	/* ラインリピートなので、ペンサイズの縦方向を1/2に補正する	*/
	pgdDraw->gptPenSize.nY = (short)(max(1,nY) / 2);/* must be +ve */
#endif/**/
}
