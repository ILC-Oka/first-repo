#include <genifa.h>
#include <gprivate.h>


/*
*
*   <histroy>:  0.00          インタフェース作成日
*				1.00			関数作成			
*
*	<summary>:	リソースイメージ描画
*
*	<parameter>:	(i/o) HGDRAW hDraw;			: 描画ハンドル
*					(i) usResourceID;			: 画像リソースID
*					(i) short nX;				: X座標
*					(i) short nY;				: Y座標
*					(i) short nWidth;			: 幅
*					(i) short nHeight;			: 高さ
*
*	<return>:	なし
*
*	<description>:	usResourceIDのリソース画像を(nX,nY)からnWidth,nHeightの
*					大きさで描画する。
*
*	<exception>:	hDrawがNULLの場合:
*						描画ハンドル引数異常(エラーコードGERROR_BAD_DRAW_HANDLE)
*						戻り値なし
*/
void	GDDrawImageResource( HGDRAW hDraw, unsigned short usResourceID, short nX, short nY, short nWidth, short nHeight )
{
#ifdef CHECK_DRAW_HANDLE
	if (hDraw == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_DRAW_HANDLE);
		GDSetError (hDraw, GERROR_BAD_DRAW_HANDLE);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	GDDrawImage( hDraw, GRCLoadImage( usResourceID ), nX, nY, nWidth, nHeight, usResourceID );
}
