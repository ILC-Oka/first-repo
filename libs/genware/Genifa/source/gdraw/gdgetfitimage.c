#include <genifa.h>
#include <gprivate.h>


#if		(GD_USE_IMAGE_FITTING != 0)
/*
 *	<summary>	  :	イメージデータフィッティング属性を取得
 *
 *	<parameter>	  :	(i) HGDRAW hDraw;		: 描画ハンドル
 *
 *	<return>	  :	TRUE :フィッティングする
 *					FALSE:フィッティングしない
 *
 *	<description> :	描画ハンドルからフィッティング属性を取得する
 *
 *	<in/out>	  :	(i) hDraw->ucIsFitImage		: フィッティング有無フラグ
 *													(0:フィッティング無し,
 *													 1:フィッティング有り)
 *
 *	<histroy>	  :	'05.10.28	原 勝彦		新規作成
 *
 */
short GDGetFitImage(HGDRAW hDraw)
{
#ifdef CHECK_DRAW_HANDLE
	if (hDraw == NULL) {
		int		nCondition = 1;
		GABORTERROR(nCondition, GERROR_BAD_DRAW_HANDLE);
		GDSetError(hDraw, GERROR_BAD_DRAW_HANDLE);
/* 		return FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return (short)((hDraw->ucIsFitImage == 0)? FALSE: TRUE);
}
#endif/*(GD_USE_IMAGE_FITTING != 0)*/

