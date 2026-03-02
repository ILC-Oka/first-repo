#include <string.h>
#include <genifa.h>
#include <gprivate.h>
#include <rle.h>


/*
*
*   <histroy>:  1.00    		新規作成
*
*	<summary>:	デバイス依存BMPを指定座標に描画する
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
short	GDDrawPhysicalGrfDDB( HGDRAW hDraw, GRFHeader *pGHeader, unsigned char *pData, short nX, short nY, short nXmin, short nYmin, short	 nXmax, short nYmax )
{
	GDraw			*pgdDraw;
	GColor			gcColor = 0;
	unsigned char	*pSrcData;
	short			nXCnt, nYCnt;
	unsigned long	nOffset;
	short			nDataSize;
	unsigned char	cSectionSize;
	unsigned char	cSectionType;
	unsigned char	cnt;
	short			nX1, nX2;
#if		(GD_USE_IMAGE_TRANS != 0)
	GColor			gcTransColor = 0;
#endif/*(GD_USE_IMAGE_TRANS != 0)*/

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

	pgdDraw = (GDraw*)hDraw;

	nDataSize = (short)((pGHeader->nBpp+7)/8);
	
#if		(GD_USE_IMAGE_TRANS != 0)
	if( pGHeader->nType == GRF_TYPE_DDBRLE_TRANS )
	{
		if(hDraw->ucColorMode == GCOLOR_DIRECT_COLOR_MODE) {
			gcTransColor =  GDGetPlatformColor(hDraw, ((GRFHeaderTrans*)pGHeader)->gcTransColor );
		} else {
			gcTransColor = ((GRFHeaderTrans*)pGHeader)->gcTransColor;
		}

		for(nYCnt = nYmin ; nYCnt <= nYmax ; nYCnt++) {
			if((pGHeader->nStatus & GRF_STATUS_SHORT_INDEX) != 0x0000) {
				/* インデックスがshort型 */
#ifdef	WIN32
				if(gdfEndianBig) {	/* ビッグエンディアン */
					pSrcData = pData + ((sizeof(unsigned short) * (nYCnt - nY)));
					nOffset = ((((unsigned long)(pSrcData[0])) << 8) |	/* 上位バイト */
							   ( (unsigned long)(pSrcData[1])      ));	/* 下位バイト */
				}
				else {				/* リトルエンディアン */
					nOffset = *(unsigned short *)(pData + (sizeof(unsigned short) * (nYCnt - nY)));
				}
#else /*WIN32*/
#ifdef	ENDIAN_BIG
				pSrcData = pData + ((sizeof(unsigned short) * (nYCnt - nY)));
				nOffset = ((((unsigned long)(pSrcData[0])) << 8) |	/* 上位バイト */
						   ( (unsigned long)(pSrcData[1])      ));	/* 下位バイト */
#else /*ENDIAN_BIG*/
				nOffset = *(unsigned short *)(pData + (sizeof(unsigned short) * (nYCnt - nY)));
#endif/*ENDIAN_BIG*/
#endif/*WIN32*/
			} else {
				/* インデックスがlong型 */
#ifdef	WIN32
				if(gdfEndianBig) {	/* ビッグエンディアン */
					pSrcData = pData + ((sizeof(unsigned long) * (nYCnt - nY)));
					nOffset = ((((unsigned long)(pSrcData[0])) << 24) |	/* 最上位バイト */
							   (((unsigned long)(pSrcData[1])) << 16) |
							   (((unsigned long)(pSrcData[2])) <<  8) |
							   ( (unsigned long)(pSrcData[3])       ));	/* 最下位バイト */
				}
				else {				/* リトルエンディアン */
					nOffset = *(unsigned long *)(pData + (sizeof(unsigned long) * (nYCnt - nY)));
				}
#else /*WIN32*/
#ifdef	ENDIAN_BIG
				pSrcData = pData + ((sizeof(unsigned long) * (nYCnt - nY)));
				nOffset = ((((unsigned long)(pSrcData[0])) << 24) |	/* 最上位バイト */
						   (((unsigned long)(pSrcData[1])) << 16) |
						   (((unsigned long)(pSrcData[2])) <<  8) |
						   ( (unsigned long)(pSrcData[3])       ));	/* 最下位バイト */
#else /*ENDIAN_BIG*/
				nOffset = *(unsigned long *)(pData + (sizeof(unsigned long) * (nYCnt - nY)));
#endif/*ENDIAN_BIG*/
#endif/*WIN32*/
			}

			nXCnt = nX;
			pSrcData = (unsigned char *)(pData + nOffset);
			while((nXCnt <= nXmax) && (*pSrcData != 0)) {
				cSectionSize = (unsigned char)(*pSrcData & ~RLE_CODE_MASKBIT);
				cSectionType = (unsigned char)(*pSrcData &  RLE_CODE_MASKBIT);
				pSrcData++;

				switch(cSectionType) {
				case RLE_CODE_NORMAL:		/* 圧縮なしデータ */
					for(cnt = 0; cnt < cSectionSize; cnt++) {
						if((nXmin <= nXCnt) && (nXCnt <= nXmax)) {
#ifdef	WIN32
							if(gdfEndianBig) {
								GET_IMAGE_TO_COLOR_BIG_WIN(gcColor, nDataSize, pSrcData);	/* ビッグエンディアン＆Windowsの場合	*/
							} else {
								GET_IMAGE_TO_COLOR        (gcColor, nDataSize, pSrcData);	/* リトルエンディアンの場合				*/
							}
#else /*WIN32*/
#ifdef	ENDIAN_BIG
							GET_IMAGE_TO_COLOR_BIG    (gcColor, nDataSize, pSrcData);	/* ビッグエンディアンの場合				*/
#else /*ENDIAN_BIG*/
							GET_IMAGE_TO_COLOR        (gcColor, nDataSize, pSrcData);	/* リトルエンディアンの場合				*/
#endif/*ENDIAN_BIG*/
#endif/*WIN32*/
							if( gcTransColor != gcColor ){
								GDMPlotPixel(hDraw, pgdDraw->hDrawVram, nXCnt, nYCnt, gcColor, pgdDraw->nDrawingMode);
							}
						}
						pSrcData += nDataSize;
						nXCnt++;
					}
					break;

				case RLE_CODE_COMPRESS:		/* 圧縮ありデータ */
#ifdef	WIN32
					if(gdfEndianBig) {
						GET_IMAGE_TO_COLOR_BIG_WIN(gcColor, nDataSize, pSrcData);	/* ビッグエンディアン＆Windowsの場合	*/
					} else {
						GET_IMAGE_TO_COLOR        (gcColor, nDataSize, pSrcData);	/* リトルエンディアンの場合				*/
					}
#else /*WIN32*/
#ifdef	ENDIAN_BIG
					GET_IMAGE_TO_COLOR_BIG    (gcColor, nDataSize, pSrcData);	/* ビッグエンディアンの場合				*/
#else /*ENDIAN_BIG*/
					GET_IMAGE_TO_COLOR        (gcColor, nDataSize, pSrcData);	/* リトルエンディアンの場合				*/
#endif/*ENDIAN_BIG*/
#endif/*WIN32*/
					nX1 = nXCnt;
					nX2 = nXCnt + cSectionSize - 1;
					
					/*  クリッピング処理 */
					if(nX1 > nXmax || nX2 < nXmin){
						/*  クリッピング外なので描画しない */
					}else {
						nX1 = max(nXmin, nX1);
						nX2 = min(nXmax, nX2);
						if( gcTransColor != gcColor ){
							GDMPlotPixels(hDraw, pgdDraw->hDrawVram, nX1, nYCnt, gcColor, pgdDraw->nDrawingMode, (short)(nX2 - nX1 + 1));
						}
					}
					pSrcData += nDataSize;
					nXCnt += cSectionSize;
					break;

				default:
					break;
				}
			}
		}
		/* ***************************************************************************** */
		return TRUE;
	}
#endif/*(GD_USE_IMAGE_TRANS != 0)*/

	for(nYCnt = nYmin ; nYCnt <= nYmax ; nYCnt++) {
		if((pGHeader->nStatus & GRF_STATUS_SHORT_INDEX) != 0x0000) {
			/* インデックスがshort型 */
#ifdef	WIN32
			if(gdfEndianBig) {	/* ビッグエンディアン */
				pSrcData = pData + ((sizeof(unsigned short) * (nYCnt - nY)));
				nOffset = ((((unsigned long)(pSrcData[0])) << 8) |	/* 上位バイト */
						   ( (unsigned long)(pSrcData[1])      ));	/* 下位バイト */
			}
			else {				/* リトルエンディアン */
				nOffset = *(unsigned short *)(pData + (sizeof(unsigned short) * (nYCnt - nY)));
			}
#else /*WIN32*/
#ifdef	ENDIAN_BIG
			pSrcData = pData + ((sizeof(unsigned short) * (nYCnt - nY)));
			nOffset = ((((unsigned long)(pSrcData[0])) << 8) |	/* 上位バイト */
					   ( (unsigned long)(pSrcData[1])      ));	/* 下位バイト */
#else /*ENDIAN_BIG*/
			nOffset = *(unsigned short *)(pData + (sizeof(unsigned short) * (nYCnt - nY)));
#endif/*ENDIAN_BIG*/
#endif/*WIN32*/
		} else {
			/* インデックスがlong型 */
#ifdef	WIN32
			if(gdfEndianBig) {	/* ビッグエンディアン */
				pSrcData = pData + ((sizeof(unsigned long) * (nYCnt - nY)));
				nOffset = ((((unsigned long)(pSrcData[0])) << 24) |	/* 最上位バイト */
						   (((unsigned long)(pSrcData[1])) << 16) |
						   (((unsigned long)(pSrcData[2])) <<  8) |
						   ( (unsigned long)(pSrcData[3])       ));	/* 最下位バイト */
			}
			else {				/* リトルエンディアン */
				nOffset = *(unsigned long *)(pData + (sizeof(unsigned long) * (nYCnt - nY)));
			}
#else /*WIN32*/
#ifdef	ENDIAN_BIG
			pSrcData = pData + ((sizeof(unsigned long) * (nYCnt - nY)));
			nOffset = ((((unsigned long)(pSrcData[0])) << 24) |	/* 最上位バイト */
					   (((unsigned long)(pSrcData[1])) << 16) |
					   (((unsigned long)(pSrcData[2])) <<  8) |
					   ( (unsigned long)(pSrcData[3])       ));	/* 最下位バイト */
#else /*ENDIAN_BIG*/
			nOffset = *(unsigned long *)(pData + (sizeof(unsigned long) * (nYCnt - nY)));
#endif/*ENDIAN_BIG*/
#endif/*WIN32*/
		}

		nXCnt = nX;
		pSrcData = (unsigned char *)(pData + nOffset);
		while((nXCnt <= nXmax) && (*pSrcData != 0)) {
			cSectionSize = (unsigned char)(*pSrcData & ~RLE_CODE_MASKBIT);
			cSectionType = (unsigned char)(*pSrcData &  RLE_CODE_MASKBIT);
			pSrcData++;

			switch(cSectionType) {
			case RLE_CODE_NORMAL:		/* 圧縮なしデータ */
				for(cnt = 0; cnt < cSectionSize; cnt++) {
					if((nXmin <= nXCnt) && (nXCnt <= nXmax)) {
#ifdef	WIN32
						if(gdfEndianBig) {
							GET_IMAGE_TO_COLOR_BIG_WIN(gcColor, nDataSize, pSrcData);	/* ビッグエンディアン＆Windowsの場合	*/
						} else {
							GET_IMAGE_TO_COLOR        (gcColor, nDataSize, pSrcData);	/* リトルエンディアンの場合				*/
						}
#else /*WIN32*/
#ifdef	ENDIAN_BIG
						GET_IMAGE_TO_COLOR_BIG    (gcColor, nDataSize, pSrcData);	/* ビッグエンディアンの場合				*/
#else /*ENDIAN_BIG*/
						GET_IMAGE_TO_COLOR        (gcColor, nDataSize, pSrcData);	/* リトルエンディアンの場合				*/
#endif/*ENDIAN_BIG*/
#endif/*WIN32*/
						GDMPlotPixel(hDraw, pgdDraw->hDrawVram, nXCnt, nYCnt, gcColor, pgdDraw->nDrawingMode);
					}
					pSrcData += nDataSize;
					nXCnt++;
				}
				break;

			case RLE_CODE_COMPRESS:		/* 圧縮ありデータ */
#ifdef	WIN32
				if(gdfEndianBig) {
					GET_IMAGE_TO_COLOR_BIG_WIN(gcColor, nDataSize, pSrcData);	/* ビッグエンディアン＆Windowsの場合	*/
				} else {
					GET_IMAGE_TO_COLOR        (gcColor, nDataSize, pSrcData);	/* リトルエンディアンの場合				*/
				}
#else /*WIN32*/
#ifdef	ENDIAN_BIG
				GET_IMAGE_TO_COLOR_BIG    (gcColor, nDataSize, pSrcData);	/* ビッグエンディアンの場合				*/
#else /*ENDIAN_BIG*/
				GET_IMAGE_TO_COLOR        (gcColor, nDataSize, pSrcData);	/* リトルエンディアンの場合				*/
#endif/*ENDIAN_BIG*/
#endif/*WIN32*/
				nX1 = nXCnt;
				nX2 = nXCnt + cSectionSize - 1;
				
				/*  クリッピング処理 */
				if(nX1 > nXmax || nX2 < nXmin){
					/*  クリッピング外なので描画しない */
				}else {
					nX1 = max(nXmin, nX1);
					nX2 = min(nXmax, nX2);
				GDMPlotPixels(hDraw, pgdDraw->hDrawVram, nX1, nYCnt, gcColor, pgdDraw->nDrawingMode, (short)(nX2 - nX1 + 1));
				}
				pSrcData += nDataSize;
				nXCnt += cSectionSize;
				break;

			default:
				break;
			}
		}
	}

	return TRUE;
}
