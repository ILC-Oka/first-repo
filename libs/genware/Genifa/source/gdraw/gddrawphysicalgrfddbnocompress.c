#include <string.h>
#include <genifa.h>
#include <gprivate.h>
#include <rle.h>

/*
*
*   <histroy>:  1.50    	新規作成
*
*	<summary>:	BMPを指定座標に描画する
*
*	<parameter>:	(i) HGDRAW hDraw				: 描画ハンドル
*					(i) GRFHeader *pGHeader			: BMP情報構造体
*					(i) unsigned char *pData		: BMPデータ
*					(i) short nX					: 表示開始座標 BMPの左上
*					(i) short nY					: 表示開始座標 BMPの左上
*					(i) short nXmin					: 表示エリア
*					(i) short nYmin					: 表示エリア
*					(i) short nXmax					: 表示エリア
*					(i) short nYmax					: 表示エリア
*
*	<return>:	FALSE	:描画失敗
*				TRUE	:描画成功
*
*	<descrioption>:	
*				圧縮なし＆ダイレクトカラー描画を行う。
*
*	<exception>:	hDrawがNULLの場合:
*						描画ハンドル引数異常(エラーコードGERROR_BAD_DRAW_HANDLE)
*						戻り値:FALSE
*					pGHeaderがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値:FALSE
*					pDataがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値:FALSE
*/

short	GDDrawPhysicalGrfDDBNoCompress( HGDRAW hDraw,  GRFHeader *pGHeader, unsigned char *pData, short nX, short nY, short nXmin, short nYmin, short nXmax, short nYmax )
{
	short x,y;			/* イメージ画像のX,Y座標 */
	short nXoffset,nYoffset;	/* pNowDataのオフセット値 */
	long cnt;	/* ループ用 */
	short nHeight;	/* ループの高さ */
	short nWidth;	/* ループの幅 */
	short nDataSize;
	unsigned char *pNowData;
	GColor gcColor=0;
	GDraw *pgdDraw;
#if		(GD_USE_IMAGE_TRANS != 0)
	GColor			gcTransColor = 0;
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
	nDataSize = (short)((pGHeader->nBpp+7)/8);
	pgdDraw = (GDraw*)hDraw;
	
	/*nBppが8ビット未満は、対応しない*/
	if(pGHeader->nBpp<8){
		return FALSE;
	}

	/* 開始位置を決定 */
	if(nXmin>nX){
		x=nXmin;
		nXoffset=(short)(nXmin-nX);
		if(nXmax>(pGHeader->nWidth+nX)){
			nWidth=(short)(pGHeader->nWidth-nXoffset-1);
		}else{
			nWidth=(short)(nXmax-nXmin+1);
		}
	}else{
		x=nX;
		nXoffset=0;
		if(nXmax>(pGHeader->nWidth+nX)){
			nWidth=pGHeader->nWidth;
		}else{
			nWidth=(short)(nXmax-nX+1);
		}
	}
	if(nYmin>nY){
		y=nYmin;
		nYoffset=(short)(nYmin-nY);
		if(nYmax>(pGHeader->nHeight+nY)){
			nHeight=(short)(pGHeader->nHeight-nYoffset-1);
		}else{
			nHeight=(short)(nYmax-nYmin+1);
		}
	}else{
		y=nY;
		nYoffset=0;
		if(nYmax>(pGHeader->nHeight+nY)){
			nHeight=pGHeader->nHeight;
		}else{
			nHeight=(short)(nYmax-nY+1);
		}
	}
	/*先頭ポインタのオフセット値を考慮*/
	pNowData = pData+nXoffset*nDataSize+nYoffset*pGHeader->nWidth*nDataSize;

#if		(GD_USE_IMAGE_TRANS != 0)
	if( pGHeader->nType == GRF_TYPE_DDB_TRANS )
	{
		if(hDraw->ucColorMode == GCOLOR_DIRECT_COLOR_MODE) {
			gcTransColor =  GDGetPlatformColor(hDraw, ((GRFHeaderTrans*)pGHeader)->gcTransColor );
		} else {
			gcTransColor = ((GRFHeaderTrans*)pGHeader)->gcTransColor;
		}
	
		for(cnt=0;cnt<nHeight*nWidth;cnt++){
#ifdef	WIN32
			if(gdfEndianBig) {
				GET_IMAGE_TO_COLOR_BIG_WIN(gcColor, nDataSize, pNowData);	/* ビッグエンディアン＆Windowsの場合	*/
			} else {
				GET_IMAGE_TO_COLOR        (gcColor, nDataSize, pNowData);	/* リトルエンディアンの場合				*/
			}
#else /*WIN32*/
#ifdef	ENDIAN_BIG
			GET_IMAGE_TO_COLOR_BIG    (gcColor, nDataSize, pNowData);	/* ビッグエンディアンの場合				*/
#else /*ENDIAN_BIG*/
			GET_IMAGE_TO_COLOR        (gcColor, nDataSize, pNowData);	/* リトルエンディアンの場合				*/
#endif/*ENDIAN_BIG*/
#endif/*WIN32*/

			/* クリッピング領域内で、点描画をする。 */
			if( (x >= nXmin && x <= nXmax)&&(y >= nYmin && y <= nYmax ) ){
				if( gcTransColor != gcColor ){
					GDMPlotPixel( hDraw, pgdDraw->hDrawVram, 
					x, y, 
					gcColor, pgdDraw->nDrawingMode );
				}
			}
			pNowData+=nDataSize;		/* 次のデータへ */
			x++;

			if( x >nXmax){
			/* 次のラインへ */
				y++;
				x=(short)((nXmin>nX)?nXmin:nX);
				pNowData=pNowData+nXoffset*nDataSize+(pGHeader->nWidth+nX-nXmax-1)*nDataSize;
			}
		}
		
		/* ***************************************************************************** */
		return TRUE;
	}
#endif/*(GD_USE_IMAGE_TRANS != 0)*/

	for(cnt=0;cnt<nHeight*nWidth;cnt++){
#ifdef	WIN32
		if(gdfEndianBig) {
			GET_IMAGE_TO_COLOR_BIG_WIN(gcColor, nDataSize, pNowData);	/* ビッグエンディアン＆Windowsの場合	*/
		} else {
			GET_IMAGE_TO_COLOR        (gcColor, nDataSize, pNowData);	/* リトルエンディアンの場合				*/
		}
#else /*WIN32*/
#ifdef	ENDIAN_BIG
		GET_IMAGE_TO_COLOR_BIG    (gcColor, nDataSize, pNowData);	/* ビッグエンディアンの場合				*/
#else /*ENDIAN_BIG*/
		GET_IMAGE_TO_COLOR        (gcColor, nDataSize, pNowData);	/* リトルエンディアンの場合				*/
#endif/*ENDIAN_BIG*/
#endif/*WIN32*/

		/* クリッピング領域内で、点描画をする。 */
		if( (x >= nXmin && x <= nXmax)&&(y >= nYmin && y <= nYmax ) ){
			GDMPlotPixel( hDraw, pgdDraw->hDrawVram, 
			x, y, 
			gcColor, pgdDraw->nDrawingMode );
		}
		pNowData+=nDataSize;		/* 次のデータへ */
		x++;

		if( x >nXmax){
		/* 次のラインへ */
			y++;
			x=(short)((nXmin>nX)?nXmin:nX);
			pNowData=pNowData+nXoffset*nDataSize+(pGHeader->nWidth+nX-nXmax-1)*nDataSize;
		}
	}

	return TRUE;
}
