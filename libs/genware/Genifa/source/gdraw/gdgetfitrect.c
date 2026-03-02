#include <genifa.h>
#include <gprivate.h>


#if		(GD_USE_IMAGE_FITTING != 0)
/*
 *	<summary>	  :	イメージデータフィッティング範囲矩形を取得
 *
 *	<parameter>	  :	(i) HGDRAW hDraw;		: 描画ハンドル
 *
 *	<return>	  :	イメージデータフィッティング範囲矩形
 *
 *	<description> :	描画ハンドルからフィッティング範囲矩形を取得する
 *
 *	<in/out>	  :	(i) hDraw->gFitRect			: フィッティング範囲矩形
 *
 *	<histroy>	  :	'05.10.28	原 勝彦		新規作成
 *
 */
GRect GDGetFitRect(HGDRAW hDraw)
{
#ifdef CHECK_DRAW_HANDLE
	if (hDraw == NULL) {
		int		nCondition = 1;
		GRect grNullRect = {0, 0, 0, 0};

		GABORTERROR(nCondition, GERROR_BAD_DRAW_HANDLE);
		GDSetError(hDraw, GERROR_BAD_DRAW_HANDLE);
/* 		return grNullRect;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	return hDraw->gFitRect;
}
#endif/*(GD_USE_IMAGE_FITTING != 0)*/

