#include <genifa.h>
#include <gprivate.h>

/*
*
*   <histroy>:  0.00          インタフェース作成日
*
*	<summary>:	ローカル（物理）座標系有効　
*
*	<parameter>:	(i/o) HGDRAW hDraw			: 描画ハンドル 
*					
*	<return>:	なし
*
*	<description>:	座標系をローカル（物理）座標系にする。
*					実行後、GENIFAのすべての関数はローカル（物理）座標系
*					で実行される。
*
*	<in/out>:		in:
*						hDraw:描画ハンドル
*							NULLの場合:異常処理
*						pgdDraw->nDrawCondition:実行前の描画条件
*
*					out:
*						pgdDraw->nDrawCondition:描画条件は物理座標系有効
*
*	<exception>:	hDrawがNULLの場合:
*						描画ハンドル引数異常(エラーコードGERROR_BAD_DRAW_HANDLE)
*						戻り値なし
*/
void	GDSetLocalMode( HGDRAW hDraw )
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
	pgdDraw->nDrawCondition &= ~DRAW_CONDITION_VIRTUAL_MODE;
}
