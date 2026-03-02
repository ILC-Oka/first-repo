#include <genifa.h>
#include <gprivate.h>


/*
*
*   <histroy>:  0.00         インタフェース作成	
*
*	<summary>:	文字列の垂直整列位置を指定。
*
*	<parameter>:	(i) HGDRAW　hDraw			:描画ハンドル
*					(i) short	nTextAlign		:  0:左下 1:左上 2:ベースライン
*
*	<return>:	なし
*
*	<description>:	ペン位置に文字のどの場所を合わせて表示するのか指定する。
*
*	<exception>:	hDrawがNULLの場合:
*						描画ハンドル引数異常(エラーコードGERROR_BAD_DRAW_HANDLE)
*						戻り値なし
*/
void	GDSetTextAlign( HGDRAW hDraw, short nTextAlign )
{
#ifdef CHECK_DRAW_HANDLE
	if (hDraw == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_DRAW_HANDLE);
		GDSetError (hDraw, GERROR_BAD_DRAW_HANDLE);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
}
