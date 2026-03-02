#include <genifa.h>
#include <gprivate.h>


/*
*
*   <histroy>:  0.00         インタフェース作成日
*				1.00			関数作成			
*
*	<summary>:	リソース文字列描画
*
*	<parameter>:	(i) HGDRAW　hDraw				:描画ハンドル
*					(i) unsigned short usResourceID;:描画リソース文字列
*
*	<return>:	なし
*
*	<description>:	usResourceIDのリソース文字列を現在のペン位置から描画する。
*					描画属性は、ペン色、背景色、テキストモードが有効になる。
*
*	<exception>:	hDrawがNULLの場合:
*						描画ハンドル引数異常(エラーコードGERROR_BAD_DRAW_HANDLE)
*						戻り値なし
*/
void	GDDrawResourceStringID( HGDRAW hDraw, unsigned short usResourceID )
{
#ifdef CHECK_DRAW_HANDLE
	if (hDraw == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_DRAW_HANDLE);
		GDSetError (hDraw, GERROR_BAD_DRAW_HANDLE);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	if( GRCLoadString( usResourceID ) == NULL ) return;
	GDDrawString( hDraw, GRCLoadString( usResourceID ) );
}
