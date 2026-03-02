#include <genifa.h>
#include <gprivate.h>

extern GPIFunctionTable gftFunctionTable;

/*
*
*   <histroy>:  0.00          インタフェース作成	
*
*	<summary>:	パレットの色コード取得
*
*	<parameter>:	(i) HGDRAW　hDraw			: 描画ハンドル
*					(i)	short nStart			: 取得開始番号
*					(i) short nCount			: 取得色数
*					(o) GColor *pgcColorArray	: 色コードを格納する配列へのポインタ	 	
*
*	<return>:	なし
*
*	<description>:	カラーパレットからnStartからnCount分色コードをpgcColorArrayに
*					取得する。
*
*	<exception>:	hDrawがNULLの場合:
*						描画ハンドル引数異常(エラーコードGERROR_BAD_DRAW_HANDLE)
*						戻り値なし
*					pgcColorArrayがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値なし
*/
void	GDGetPalette( HGDRAW hDraw, short nStart, short nCount, GColor *pgcColorArray )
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
	if (pgcColorArray == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetError (hDraw, GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_GPI_FUNCTION
	if( hDraw->hDrawVram->tFunctionTable.fpGPIGetPalette == NULL ){
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_GPI_FUNCTION );
		GDSetError (hDraw, GERROR_BAD_GPI_FUNCTION );
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	hDraw->hDrawVram->tFunctionTable.fpGPIGetPalette( hDraw, nStart, nCount, pgcColorArray );
}
