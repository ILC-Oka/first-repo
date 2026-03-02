#include <genifa.h>
#include <gprivate.h>

/*
*
*   <histroy>:  1.00    		新規作成
*
*	<summary>:	BMP描画
*
*	<parameter>:	(i) HGDRAW hDraw				: 描画ハンドル
*					(i) GRFHeader *pGHeader			: BMP情報構造体
*					(i) unsigned char *pData		: BMPデータ
*					(i) short nX					: 表示開始座標 BMPの左上
*					(i) short nY					: 表示開始座標 BMPの左上
*					(i) short nWidth				: 表示サイズ　0以下の場合は全て表示
*					(i) short nHeight				: 表示サイズ　0以下の場合は全て表示
*
*	<return>:	FALSE	:描画失敗
*				TRUE	:描画成功
*
*	<description>:	pGHeaderの情報をもつpData画像を(nX,nY)からnWidth,nHeightの
*					大きさで描画する。
*					nWidthに0を指定した場合は画像サイズで表示する。
*					nHeightに0を指定した場合は画像サイズで表示する。
*
*	<exception>:	hDrawがNULLの場合:
*						描画ハンドル引数異常(エラーコードGERROR_BAD_DRAW_HANDLE)
*						戻り値:FASLE
*					pGHeaderがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値:FASLE
*					pDataがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値:FASLE
*					画像データのデコードが異常終了した場合:
*						画像データ異常(エラーコードGERROR_BAD_IMAGE_DATA)
*						戻り値:FASLE
*/
short	GDDrawGrf( HGDRAW hDraw, GRFHeader *pGHeader, unsigned char *pData, short nX, short nY, short nWidth, short nHeight )
{
	GRect grClip;
	GRect grLogical;
	GRect grPhysical;
	GPoint gptPoint;
	GDraw *pgdDraw;
	short retValue;
	short	nOffsetX = 0;	/* クリッピング時のオフセット位置	*/
	short	nOffsetY = 0;	/* 〃								*/

#ifdef CHECK_DRAW_HANDLE
	if (hDraw == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_DRAW_HANDLE);
		GDSetError (hDraw, GERROR_BAD_DRAW_HANDLE);
/* 		return(FALSE);	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pGHeader == NULL) {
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

	if( pData == NULL ){
		return(FALSE);
	}
	pgdDraw = (GDraw*)hDraw;

	if( (nWidth > 0) && (nHeight > 0) ){
		GRSetRect( &grLogical, nX, nY, (short)(nX+nWidth-1), (short)(nY+nHeight-1) );
		/* 座標変換 */
		GRDuplicateRect( &grLogical, &grPhysical );
		GRMapToScreenRect( hDraw, &grPhysical );

#if		GD_USE_IMAGE_FITTING
		if(!GDGetFitImage(hDraw)) {
#endif/*GD_USE_IMAGE_FITTING*/
			/* BMPの方が小さければそちらに合わせる */
			if( (grPhysical.nXmax-grPhysical.nXmin+1) > pGHeader->nWidth ){
				grPhysical.nXmax = (short)(grPhysical.nXmin + pGHeader->nWidth-1);
			}
			if( (grPhysical.nYmax-grPhysical.nYmin+1) > pGHeader->nHeight ){
				grPhysical.nYmax = (short)(grPhysical.nYmin + pGHeader->nHeight-1);
			}
#if		GD_USE_IMAGE_FITTING
		}
#endif/*GD_USE_IMAGE_FITTING*/
	}else{
		/* 座標変換 */
		GPTSetPoint( &gptPoint, nX, nY );
		GPTMapToScreenPoint( hDraw, &gptPoint );

		GRSetRect( &grPhysical, gptPoint.nX, gptPoint.nY,
			(short)(gptPoint.nX+pGHeader->nWidth-1), (short)(gptPoint.nY+pGHeader->nHeight-1) );
	}

	/* クリッピングチェック */
	if (!GRInceptRect( &grPhysical,&pgdDraw->grClipRect,&grClip))
	{
		return TRUE;
	}

	/* クリッピングにかかっている場合には、イメージ内の表示位置を算出する	*/
	if(grClip.nXmin > grPhysical.nXmin) {
		nOffsetX = (short)(grClip.nXmin - grPhysical.nXmin);
	}
	if(grClip.nYmin > grPhysical.nYmin) {
		nOffsetY = (short)(grClip.nYmin - grPhysical.nYmin);
	}

	/* プラットフォーム依存部(GPI)をコールする	*/
	GDMDrawPixelmap(hDraw, pGHeader, pData,
					nOffsetX, nOffsetY,
					grClip.nXmin, grClip.nYmin, grClip.nXmax, grClip.nYmax,
					retValue);

	/* GPIが未サポートの場合はGENIFAで展開・描画を行う */
	if(retValue == GPI_E_NO_SUPPORT)
	{
		if( ( GREqualRect( &grPhysical, &grClip ) )&&
			( grClip.nXmax-grClip.nXmin+1 == pGHeader->nWidth ) &&
			( grClip.nYmax-grClip.nYmin+1 == pGHeader->nHeight ) ){
			/* クリッピングなしで画像も切れない */
			retValue = GDDrawPhysicalNoClipGrf( hDraw, pGHeader, pData,
				grPhysical.nXmin,
				grPhysical.nYmin );
		}else{
			retValue = GDDrawPhysicalGrf( hDraw, pGHeader, pData,
				grPhysical.nXmin,
				grPhysical.nYmin,
				grClip.nXmin,
				grClip.nYmin,
				grClip.nXmax,
				grClip.nYmax
				);
		}
#ifdef CHECK_IMAGE_DATA
		/* GENIFAの場合は正常時１となる */
	if (!retValue) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_IMAGE_DATA);
		GDSetError (hDraw, GERROR_BAD_IMAGE_DATA);
/* 		return(FALSE);	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	}
	else
	{
#ifdef CHECK_IMAGE_DATA
		/* GPIの場合は正常時０となる */
		if (retValue) {
			int nCondition = 1;
			GABORTERROR (nCondition, GERROR_BAD_IMAGE_DATA);
			GDSetError (hDraw, GERROR_BAD_IMAGE_DATA);
/* 			return(FALSE);	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
		}
		else
		{
			retValue = TRUE;
		}
#endif
	}

	return retValue;
}
