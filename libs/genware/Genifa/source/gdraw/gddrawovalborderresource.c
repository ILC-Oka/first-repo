#include <genifa.h>
#include <gprivate.h>


/*
*
*   <histroy>:  0.00         インタフェース作成日
*				1.00			関数作成			
*
*	<summary>:	(楕)円リソース立体枠描画
*
*	<parameter>:	(i/o) HGDRAW hDraw;				: 描画ハンドル
*					(i) GRect *pBounds;				:	矩形エリア	
*					(i) GRect *pInside;				:	内接の矩形
*					(i) unsigned short usResourceID;:	立体枠
*					(i) short nStatus;				:	状態
*														FALSE:	凸状態
*														TRUE:	凹状態
*
*	<return>:	なし
*
*	<description>:	pBoundsの矩形領域に内接する矩形大きさでusResourceIDの
*					立体枠を(楕)円の形で描画する。このとき、nStatus
*					がFALSEの場合は左上、右下の枠の塗潰しは設定色の
*					色で塗潰すが、TRUEの場合は、左上と右下の枠の塗潰し
*					は色を入れ替える。
*
*	<exception>:	hDrawがNULLの場合:
*						描画ハンドル引数異常(エラーコードGERROR_BAD_DRAW_HANDLE)
*						戻り値なし
*					pBoundsがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値なし
*					pInsideがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値なし
*/
void	GDDrawOvalBorderResource( HGDRAW hDraw, GRect *pBounds, GRect *pInside, short nScreen, unsigned short usLayerID, unsigned short usResourceID, short nStatus )
{
/* #ifdef CHECK_DRAW_HANDLE */
/* 	if (hDraw == NULL) { */
/* 		int nCondition = 1; */
/* 		GABORTERROR (nCondition, GERROR_BAD_DRAW_HANDLE); */
/* 		GDSetError (hDraw, GERROR_BAD_DRAW_HANDLE); */
/* 		return; */
/* 	} */
/* #endif */
#ifdef CHECK_PARAMETER
	if (pBounds == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetError (hDraw, GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
/* #ifdef CHECK_PARAMETER */
/* 	if (pInside == NULL) { */
/* 		int nCondition = 1; */
/* 		GABORTERROR (nCondition, GERROR_BAD_PARAMETER); */
/* 		GDSetError (hDraw, GERROR_BAD_PARAMETER); */
/* 		return; */
/* 	} */
/* #endif */

	GDDrawOvalBorder( hDraw, pBounds, pInside, GRCLoadBorder( nScreen, usLayerID, usResourceID ), nStatus );
}
