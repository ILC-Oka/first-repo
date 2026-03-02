#include <string.h>
#include <genifa.h>
#include <gprivate.h>
#include <rle.h>
/*
*
*   <histroy>:  1.00    		新規作成
*
*	<summary>:	BMPを指定座標に描画する クリッピングなしで画像も切れない
*
*	<parameter>:	(i) HGDRAW hDraw				: 描画ハンドル
*					(i) GRFHeader *pGHeader			: BMP情報構造体
*					(i) unsigned char *pData		: BMPデータ
*					(i) short nX					: 表示開始座標 BMPの左上
*					(i) short nY					: 表示開始座標 BMPの左上
*
*	<return>:	FALSE	:描画失敗
*				TRUE	:描画成功
*
*	<descrioption>:	
*				圧縮なし＆インデックスカラーで描画を行う。
*/

short	GDDrawPhysicalGrfNoClipDIBNoCompress( HGDRAW hDraw,  GRFHeaderDIB *pGHeader, unsigned char *pData, short nX, short nY)
{
	short x,y;			/* イメージ画像のX,Y座標 */
	long cnt;	/* ループ用 */
	short nDataSize;
	unsigned char *pNowData;
	GColor gcColor=0;
	unsigned short index;/* パレットのインデックス */
/* 	GRFHeaderDIB *pGHeaderdib; */
	GDraw *pgdDraw;
	GColor			*pPal = (GColor *)NULL;
#if		(GD_USE_IMAGE_TRANS != 0)
	unsigned char	gcTransColorIdx;
#endif/*(GD_USE_IMAGE_TRANS != 0)*/

	if (hDraw == NULL) {
#ifdef CHECK_DRAW_HANDLE
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_DRAW_HANDLE);
		GDSetError (hDraw, GERROR_BAD_DRAW_HANDLE);
#endif
		return(FALSE);
	}
	if (pGHeader == NULL) {
#ifdef CHECK_PARAMETER
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetError (hDraw, GERROR_BAD_PARAMETER);
#endif
		return(FALSE);
	}
	if (pData == NULL) {
#ifdef CHECK_PARAMETER
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetError (hDraw, GERROR_BAD_PARAMETER);
#endif
		return(FALSE);
	}

	x=nX;
	y=nY;
	pNowData = pData;
	nDataSize = (short)((pGHeader->nBpp+7)/8);
	pgdDraw = (GDraw*)hDraw;

	/* システムがインデックス／ダイレクトカラーで描画を変える。 */
	if( pgdDraw->ucColorMode == GCOLOR_INDEX_COLOR_MODE ){/* インデックスカラーなら */
		return GDDrawPhysicalGrfDDBNoCompress( hDraw, (GRFHeader*)pGHeader, pData, 0, 0, nX, nY,(short)((pGHeader->nWidth+nX)-1), (short)(nY+pGHeader->nHeight-1));
	}
	
	/* nBppが8未満には対応しない。 */
	if(pGHeader->nBpp<8){
		return FALSE;
	}

	pPal = GDCreateDDBPal( hDraw, ((GPaletteHeader*)pGHeader->pPalette)->usCnt, ((GPaletteHeader*)pGHeader->pPalette)->pData );
#ifdef CHECK_MEM
	if (pPal == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_NO_MEM);
		GDSetError (hDraw, GERROR_NO_MEM);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	if( pPal == NULL ){
		return FALSE;	/*メモリを取得できない*/
	}
#if		(GD_USE_IMAGE_TRANS != 0)
	if( pGHeader->nType == GRF_TYPE_DIB_TRANS )
	{
		gcTransColorIdx = (unsigned char)( ((GRFHeaderDIBTrans*)pGHeader)->gcTransColor & 0x000000ff );
		/* ***************************************************************************** */
		for(cnt=0;cnt<(pGHeader->nHeight*pGHeader->nWidth);cnt++){
			/* クリッピング領域内で、点描画をする。 */
			index = *(unsigned char *)pNowData;
//			gcColor = ((GPaletteHeader*)pGHeader->pPalette)->pData[index];
			gcColor = pPal[index];

			if( index != gcTransColorIdx ){
				GDMPlotPixel( hDraw, pgdDraw->hDrawVram, 
				x, y, 
				gcColor, pgdDraw->nDrawingMode );
			}

			pNowData+=nDataSize;		/* 次のデータへ */
			x++;
			if( x >(pGHeader->nWidth+nX-1)){
				/* 次のラインへ */
				y++;
				x = nX;
			}
		}
		/* ***************************************************************************** */

		GMMemoryFree( GMEM_SPACE_GDRAW, 0, pPal );

		return TRUE;
	}
#endif/*(GD_USE_IMAGE_TRANS != 0)*/

	for(cnt=0;cnt<(pGHeader->nHeight*pGHeader->nWidth);cnt++){
		/* クリッピング領域内で、点描画をする。 */
		index = *(unsigned char *)pNowData;
//		gcColor = ((GPaletteHeader*)pGHeader->pPalette)->pData[index];
		gcColor = pPal[index];

		GDMPlotPixel( hDraw, pgdDraw->hDrawVram, 
		x, y, 
		gcColor, pgdDraw->nDrawingMode );

		pNowData+=nDataSize;		/* 次のデータへ */
		x++;
		if( x >(pGHeader->nWidth+nX-1)){
			/* 次のラインへ */
			y++;
			x = nX;
		}
	}

	GMMemoryFree( GMEM_SPACE_GDRAW, 0, pPal );

	return TRUE;
}
