#include <genifa.h>
#include <gprivate.h>

/*
*
*   <histroy>:  1.00          関数作成	
*
*	<summary>:	ブラシ設定
*
*	<parameter>:	(i/o) HGDRAW hDraw		:描画ハンドル
*					(i) GBrush *pBrush		:設定ブラシへのポインタ
*
*	<return>:	なし
*
*	<description>:	塗潰し属性として使用するブラシを設定する。
*					設定したブラシは、塗潰しパターン、前景色、
*					背景色の設定として登録する。
*
*	<in/out>:		in:
*						hDraw:描画ハンドル
*							NULLの場合:異常処理
*						
*						pBrush:設定ブラシへのポインタ
*							NULLの場合:異常処理
*						pBrush->nFillPattern:塗りつぶしパターン番号
*						pBrush->gcForeColor:塗りつぶし前景色
*						pBrush->gcBackColor:塗りつぶし背景色
*						
*					out:
*						hDraw->nFillPattern:pBrush->nFillPatternを設定
*						hDraw->gcForeColor:pBrush->gcForeColorを設定
*						hDraw->gcBackColor:pBrush->gcBackColorを設定
*
*	<exception>:	hDrawがNULLの場合:
*						描画ハンドル引数異常(エラーコードGERROR_BAD_DRAW_HANDLE)
*						戻り値なし
*					pBrushがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値なし
*/
void	GDSetBrush( HGDRAW hDraw, GBrush *pBrush )
{
#ifdef CHECK_DRAW_HANDLE
	if (hDraw == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_DRAW_HANDLE);
		GDSetError (hDraw, GERROR_BAD_DRAW_HANDLE);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pBrush == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetError (hDraw, GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	GDSetFillAttribute( hDraw, pBrush->nFillPattern, 
							pBrush->gcForeColor, pBrush->gcBackColor ); 
}
