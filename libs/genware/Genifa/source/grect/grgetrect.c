#include <genifa.h>
#include <gprivate.h>

/*
*
*	<histroy>:  0.00          インタフェース作成	
*				1.00			関数作成			
*
*	<summary>:	矩形エリア取得
*
*	<parameter>:	(i) GRect *pgrRect				: 矩形エリア
*					(o) short *nX1					: 左上角のX座標
*					(o) short *nY1					: 左上角のY座標
*					(o) short *nX2					: 右下角のX座標
*					(o) short *nY2					: 右下角のY座標
*
*	<return>:	なし
*
*	<description>:	矩形の左上角の座標が(nX1,nY1)、右下角の座標が
*					(nX2,nY2)として取得する。
*	<in/out>:		in
*						pgrRect:取得元の矩形エリア
*						 NULLの場合:異常処理
*					Out
*						nX1:左上角のX座標
*						 pgrRect->nXminを格納。
*						 NULLの場合:異常処理
*
*						nY1:左上角のY座標
*						 pgrRect->nYminを格納。
*						 NULLの場合:異常処理
*
*						nX2:右下角のX座標
*						 pgrRect->nXmaxを格納。
*						 NULLの場合:異常処理
*
*						nY2:右下角のY座標
*						 pgrRect->nYmaxを格納。
*						 NULLの場合:異常処理
*
*	<exception>:	pgrRectがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値なし
*					nX1がNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値なし
*					nY1がNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値なし
*					nX2がNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値なし
*					nY2がNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値なし
*/
void	GRGetRect( GRect *pgrRect, short *nX1, short *nY1, 
									short *nX2, short *nY2 )
{
#ifdef CHECK_PARAMETER
	if (pgrRect == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (nX1 == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (nY1 == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (nX2 == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (nY2 == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	*nX1 = pgrRect->nXmin;
	*nY2 = pgrRect->nYmax;
	*nY1 = pgrRect->nYmin;
	*nX2 = pgrRect->nXmax;
}
