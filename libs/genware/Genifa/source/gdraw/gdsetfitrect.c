#include <genifa.h>
#include <gprivate.h>


#if		(GD_USE_IMAGE_FITTING != 0)
/*
 *	<summary>	  :	イメージデータフィッティング範囲矩形を設定
 *
 *	<parameter>	  :	(i) HGDRAW hDraw;		: 描画ハンドル
 *					(i) GRect *pgrFitRect;	: フィッティング範囲矩形[物理座標系]
 *
 *	<return>	  :	設定前の範囲矩形が返る
 *
 *	<description> :	描画ハンドルに対して、フィッティング範囲矩形を設定する
 *					設定内容は描画ハンドル内の要素 gFitRect に格納される
 *
 *					本関数はイメージのフィッティング機能を要するボタンコントロール(GCButton::DrawControl)
 *					およびピクチャコントロール(GCPicture::DrawControl)から呼出される
 *
 *					本設定結果は、GPI関数 GPIDrawPixelmap 内で使用される
 *
 *	<in/out>	  :	(o) hDraw->gFitRect			: フィッティング範囲矩形
 *
 *	<histroy>	  :	'05.10.28	原 勝彦		新規作成
 *
 */
GRect GDSetFitRect(HGDRAW hDraw, const GRect *pgrFitRect)
{
	GRect	grOldRect = {0, 0, 0, 0};

#ifdef CHECK_DRAW_HANDLE
	if(hDraw == NULL) {
		int		nCondition = 1;
		GABORTERROR(nCondition, GERROR_BAD_DRAW_HANDLE);
		GDSetError(hDraw, GERROR_BAD_DRAW_HANDLE);
/* 		return grOldRect;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if(pgrFitRect == NULL) {
		int		nCondition = 1;
		GABORTERROR(nCondition, GERROR_BAD_PARAMETER);
		GDSetError(hDraw, GERROR_BAD_PARAMETER);
/* 		return grOldRect;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	/* 旧設定値を保持		*/
	grOldRect = hDraw->gFitRect;

	/* 新設定値を設定		*/
	hDraw->gFitRect = *pgrFitRect;

	/* 旧設定値を返す		*/
	return grOldRect;
}
#endif/*(GD_USE_IMAGE_FITTING != 0)*/
