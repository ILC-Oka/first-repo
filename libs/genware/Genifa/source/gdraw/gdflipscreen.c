#include "genifa.h"
#include "gprivate.h"

#if  (_USE_FLIP_SCREEN_ != 0)
/*
 *	<summary>	:	GPIに対してフリップ方式による画面リフレッシュを指示する
 *
 *	<parameter>	:	(i) HGDRAW　hDraw			: 描画ハンドル
 *		
 *	<return>	:	なし
 *
 *	<description>
 *				:	GPIFlipScreen関数を呼出してGPIに対して画面リフレッシュを指示する
 *
 *	<histroy>	:	2005.12.26	Ver.1.62.000	原
 *					  - 新規作成
 *
 */
void	GDFlipScreen(HGDRAW hDraw)
{
#ifdef	CHECK_DRAW_HANDLE
	if(hDraw == NULL) {
		int	nCondition = 1;
		GABORTERROR(nCondition, GERROR_BAD_DRAW_HANDLE);
		GDSetError(hDraw, GERROR_BAD_DRAW_HANDLE);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif/*CHECK_DRAW_HANDLE*/

	GPIFlipScreen(hDraw);

	return;
}
#endif/*_USE_FLIP_SCREEN_*/
