#include <genifa.h>
#include <gprivate.h>


#if		(GD_USE_IMAGE_FITTING != 0)
/*
 *	<summary>	  :	イメージデータフィッティング属性を設定
 *
 *	<parameter>	  :	(i) HGDRAW hDraw;		: 描画ハンドル
 *					(i) short fFit;			: フィッティング属性
 *												TRUE :フィッティングする
 *												FALSE:フィッティングしない
 *
 *	<return>	  :	設定前の値が返る
 *
 *	<description> :	描画ハンドルに対して、フィッティング属性を設定する
 *					設定内容は描画ハンドル内の要素 ucIsFitImage に格納される
 *
 *					本関数はイメージのフィッティング機能を要するボタンコントロール(GCButton::DrawControl)
 *					およびピクチャコントロール(GCPicture::DrawControl)から呼出される
 *
 *					本設定結果は、GPI関数 GPIDrawPixelmap 内で使用される
 *
 *	<in/out>	  :	(o) hDraw->ucIsFitImage		: フィッティング有無フラグ
 *													(0:フィッティング無し,
 *													 1:フィッティング有り)
 *
 *	<histroy>	  :	'05.10.28	原 勝彦		新規作成
 *
 */
short GDSetFitImage(HGDRAW hDraw, short fFit)
{
	int		fOldFit;

#ifdef CHECK_DRAW_HANDLE
	if (hDraw == NULL) {
		int		nCondition = 1;
		GABORTERROR(nCondition, GERROR_BAD_DRAW_HANDLE);
		GDSetError(hDraw, GERROR_BAD_DRAW_HANDLE);
/* 		return (short)FALSE;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	/* 旧属性を保持		*/
	fOldFit = ((hDraw->ucIsFitImage == 0)? FALSE: TRUE);

	/* 新属性を設定		*/
	hDraw->ucIsFitImage = ((fFit)? 1: 0);

	/* 旧属性を返す		*/
	return fOldFit;
}
#endif/*(GD_USE_IMAGE_FITTING != 0)*/
