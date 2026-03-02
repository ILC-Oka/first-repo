#include <string.h>
#include <genifa.h>
#include <gprivate.h>
#include <rle.h>


/*
*
*   <histroy>:  1.00    		新規作成
*
*	<summary>:	デバイス非依存のパレットからデバイス依存パレットを作る
*
*	<parameter>:	(i) HGDRAW hDraw				: 描画ハンドル
*					(i) unsigned short usCnt		: パレットの要素数
*					(i) GColor* pData				: DIBパレット（RGB888）
*
*	<return>:	GColor*	!=0:変換成功
*						==0:変換失敗
*
*	<exception>:	hDrawがNULLの場合:
*						描画ハンドル引数異常(エラーコードGERROR_BAD_DRAW_HANDLE)
*						戻り値:NULL
*					usCntが0の場合:
*						引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値:NULL
*					pDataがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値:NULL
*	<exception>:	メモリ確保の戻り値がNULLの場合:
*						メモリ確保異常(エラーコードGERROR_NO_MEM)
*						戻り値:NULL
*/
GColor*	GDCreateDDBPal( HGDRAW hDraw, unsigned short usCnt, GColor* pData )
{
	GDraw			*pgdDraw = (GDraw*)NULL;

	GColor			*pNewPal = (GColor*)NULL;
	unsigned short	index = 0;
	GColor gcColor = 0;
	GColor gcRed = 0;
	GColor gcGreen = 0;
	GColor gcBlue = 0;

#ifdef CHECK_DRAW_HANDLE
	if (hDraw == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_DRAW_HANDLE);
		GDSetError (hDraw, GERROR_BAD_DRAW_HANDLE);
/* 		return(FALSE);	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (usCnt == 0) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetError (hDraw, GERROR_BAD_PARAMETER);
/* 		return(FALSE);	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pData == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetError (hDraw, GERROR_BAD_PARAMETER);
/* 		return(FALSE);	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	pNewPal = (GColor*)GMMemoryAlloc( GMEM_SPACE_GDRAW, 0, sizeof(GColor) * usCnt );
#ifdef CHECK_MEM
	if (pNewPal == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_NO_MEM);
		GDSetError (hDraw, GERROR_NO_MEM);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	if (pNewPal == NULL) {
		return (GColor*)NULL;
	}	

	pgdDraw = (GDraw*)hDraw;

	if( ( pgdDraw->ucColorMode == GCOLOR_DIRECT_COLOR_MODE ) &&  ( pgdDraw->ucUseColorMask == 1 ) ){
		for( index = 0; index<usCnt; index++ ){
			gcColor = pData[index];

				
			if( pgdDraw->cRedShift >= 0 ){
				gcRed = ( GetRValueRGB888( gcColor ) << pgdDraw->cRedShift );
			}else{
				gcRed = ( GetRValueRGB888( gcColor ) >> (-pgdDraw->cRedShift));
			}

			if( pgdDraw->cGreenShift >= 0 ){
				gcGreen = ( GetGValueRGB888( gcColor ) << pgdDraw->cGreenShift );
			}else{
				gcGreen = ( GetGValueRGB888( gcColor ) >> (-pgdDraw->cGreenShift));
			}

			if( pgdDraw->cBlueShift >= 0 ){
				gcBlue = ( GetBValueRGB888( gcColor ) << pgdDraw->cBlueShift );
			}else{
				gcBlue = ( GetBValueRGB888( gcColor ) >> (-pgdDraw->cBlueShift));
			}

			pNewPal[index] = 	( gcRed 	& pgdDraw->gcRedMask 	)| 
								( gcGreen 	& pgdDraw->gcGreenMask 	)| 
								( gcBlue 	& pgdDraw->gcBlueMask 	);

		}
	}else{
		for( index = 0; index<usCnt; index++ ){
			pNewPal[index] = pData[index];
		}
	}

	return pNewPal;
}
