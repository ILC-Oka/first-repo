#include <string.h>
#include <genifa.h>
#include <gprivate.h>
#include <rle.h>


/*
*
*   <histroy>:  1.00    		新規作成
*
*	<summary>:	デバイス非依存BMPを指定座標に描画する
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
*	<exception>:	メモリ確保の戻り値がNULLの場合:
*						メモリ確保異常(エラーコードGERROR_NO_MEM)
*						戻り値:NULL
*/
short	GDDrawPhysicalGrfDIB( HGDRAW hDraw, GRFHeaderDIB *pGHeader, unsigned char *pData, short nX, short nY, short nXmin, short nYmin, short nXmax, short nYmax )
{
	static const unsigned short usMaskPattern[16]={0x0001,0x0003,0x0007,0x000F,0x001F,0x003F,0x007F,0x00FF,0x01FF,0x03FF,0x07FF,0x0FFF,0x1FFF,0x3FFF,0x7FFF,0xFFFF};

	GDraw			*pgdDraw;
	GColor			gcColor;
	unsigned char	*pSrcData;
	short			nXCnt, nYCnt;
	unsigned long	nOffset;
	short			nDataSize;
	unsigned char	cSectionSize;
	unsigned char	cSectionType;
	unsigned short	usMask;
	unsigned short	usShift;
	unsigned char	cnt;
	unsigned short	index;
	GColor			*pPal = (GColor *)NULL;
#if		(GD_USE_IMAGE_TRANS != 0)
	unsigned char	gcTransColorIdx;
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

	pgdDraw = (GDraw*)hDraw;

	nDataSize = (short)((pGHeader->nBpp+7)/8);

#if		(GD_USE_IMAGE_TRANS != 0)
	if( pGHeader->nType == GRF_TYPE_DIBRLE_TRANS )
	{
		gcTransColorIdx = (unsigned char)( ((GRFHeaderDIBTrans*)pGHeader)->gcTransColor & 0x000000ff );
		/* ***************************************************************************** */

		for(nYCnt = nYmin ; nYCnt <= nYmax ; nYCnt++) {
			if((pGHeader->nStatus & GRF_STATUS_SHORT_INDEX) != 0x0000) {
				/* インデックスがshort型 */
#ifdef	WIN32
				if(gdfEndianBig) {	/* ビッグエンディアン */
					pSrcData = pData + ((sizeof(unsigned short) * (nYCnt - nY)));
					nOffset = ((((unsigned long)(pSrcData[0])) << 8) |
							   ( (unsigned long)(pSrcData[1])      ));
				}
				else {				/* リトルエンディアン */
					nOffset = *(unsigned short *)(pData + (sizeof(unsigned short) * (nYCnt - nY)));
				}
#else /*WIN32*/
#ifdef	ENDIAN_BIG
				pSrcData = pData + ((sizeof(unsigned short) * (nYCnt - nY)));
				nOffset = ((((unsigned long)(pSrcData[0])) << 8) |
						   ( (unsigned long)(pSrcData[1])      ));
#else /*ENDIAN_BIG*/
				nOffset = *(unsigned short *)(pData + (sizeof(unsigned short) * (nYCnt - nY)));
#endif/*ENDIAN_BIG*/
#endif/*WIN32*/
			} else {
				/* インデックスがlong型 */
#ifdef	WIN32
				if(gdfEndianBig) {	/* ビッグエンディアン */
					pSrcData = pData + ((sizeof(unsigned long) * (nYCnt - nY)));
					nOffset = ((((unsigned long)(pSrcData[0])) << 24) |
							   (((unsigned long)(pSrcData[1])) << 16) |
							   (((unsigned long)(pSrcData[2])) <<  8) |
							   ( (unsigned long)(pSrcData[3])       ));
				}
				else {				/* リトルエンディアン */
					nOffset = *(unsigned long *)(pData + (sizeof(unsigned long) * (nYCnt - nY)));
				}
#else /*WIN32*/
#ifdef	ENDIAN_BIG
				pSrcData = pData + ((sizeof(unsigned long) * (nYCnt - nY)));
				nOffset = ((((unsigned long)(pSrcData[0])) << 24) |
						   (((unsigned long)(pSrcData[1])) << 16) |
						   (((unsigned long)(pSrcData[2])) <<  8) |
						   ( (unsigned long)(pSrcData[3])       ));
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
				case RLE_CODE_COMPRESS:		/* 圧縮ありデータ */
					for(cnt = 0 ; cnt<cSectionSize ; cnt++) {
						usMask  = (unsigned short)(usMaskPattern[pGHeader->nBpp - 1] << ((nDataSize * 8) - pGHeader->nBpp));
						usShift = (unsigned short)((nDataSize * 8) - pGHeader->nBpp);

						while(usMask != 0) {
							index = (unsigned short)((*pSrcData & usMask) >> usShift);
//							gcColor = ((GPaletteHeader*)pGHeader->pPalette)->pData[index];
							gcColor = pPal[index];

							usMask >>= pGHeader->nBpp;
							usShift = (short)(usShift - pGHeader->nBpp);

							if((nXmin <= nXCnt) && (nXCnt <= nXmax) && (gcTransColorIdx != index)) {
								GDMPlotPixel(hDraw, pgdDraw->hDrawVram, nXCnt, nYCnt, gcColor, pgdDraw->nDrawingMode);
							}
							nXCnt++;
						}

						/* 圧縮なしの場合のみ、元データのポインタを更新 */
						if(cSectionType == RLE_CODE_NORMAL)
						{
							pSrcData++;
						}
					}
					/* 圧縮ありの場合のみ、元データのポインタを更新 */
					if(cSectionType == RLE_CODE_COMPRESS) {
						pSrcData++;
					}
					break;

				default:
					break;
				}
			}
		}

		/* ***************************************************************************** */

		GMMemoryFree( GMEM_SPACE_GDRAW, 0, pPal );

		return TRUE;
	}
#endif/*(GD_USE_IMAGE_TRANS != 0)*/

	for(nYCnt = nYmin ; nYCnt <= nYmax ; nYCnt++) {
		if((pGHeader->nStatus & GRF_STATUS_SHORT_INDEX) != 0x0000) {
			/* インデックスがshort型 */
#ifdef	WIN32
			if(gdfEndianBig) {	/* ビッグエンディアン */
				pSrcData = pData + ((sizeof(unsigned short) * (nYCnt - nY)));
				nOffset = ((((unsigned long)(pSrcData[0])) << 8) |
						   ( (unsigned long)(pSrcData[1])      ));
			}
			else {				/* リトルエンディアン */
				nOffset = *(unsigned short *)(pData + (sizeof(unsigned short) * (nYCnt - nY)));
			}
#else /*WIN32*/
#ifdef	ENDIAN_BIG
			pSrcData = pData + ((sizeof(unsigned short) * (nYCnt - nY)));
			nOffset = ((((unsigned long)(pSrcData[0])) << 8) |
					   ( (unsigned long)(pSrcData[1])      ));
#else /*ENDIAN_BIG*/
			nOffset = *(unsigned short *)(pData + (sizeof(unsigned short) * (nYCnt - nY)));
#endif/*ENDIAN_BIG*/
#endif/*WIN32*/
		} else {
			/* インデックスがlong型 */
#ifdef	WIN32
			if(gdfEndianBig) {	/* ビッグエンディアン */
				pSrcData = pData + ((sizeof(unsigned long) * (nYCnt - nY)));
				nOffset = ((((unsigned long)(pSrcData[0])) << 24) |
						   (((unsigned long)(pSrcData[1])) << 16) |
						   (((unsigned long)(pSrcData[2])) <<  8) |
						   ( (unsigned long)(pSrcData[3])       ));
			}
			else {				/* リトルエンディアン */
				nOffset = *(unsigned long *)(pData + (sizeof(unsigned long) * (nYCnt - nY)));
			}
#else /*WIN32*/
#ifdef	ENDIAN_BIG
			pSrcData = pData + ((sizeof(unsigned long) * (nYCnt - nY)));
			nOffset = ((((unsigned long)(pSrcData[0])) << 24) |
					   (((unsigned long)(pSrcData[1])) << 16) |
					   (((unsigned long)(pSrcData[2])) <<  8) |
					   ( (unsigned long)(pSrcData[3])       ));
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
			case RLE_CODE_COMPRESS:		/* 圧縮ありデータ */
				for(cnt = 0 ; cnt<cSectionSize ; cnt++) {
					usMask  = (unsigned short)(usMaskPattern[pGHeader->nBpp - 1] << ((nDataSize * 8) - pGHeader->nBpp));
					usShift = (unsigned short)((nDataSize * 8) - pGHeader->nBpp);

					while(usMask != 0) {
						index = (unsigned short)((*pSrcData & usMask) >> usShift);
//						gcColor = ((GPaletteHeader*)pGHeader->pPalette)->pData[index];
						gcColor = pPal[index];

						usMask >>= pGHeader->nBpp;
						usShift = (short)(usShift - pGHeader->nBpp);

						if((nXmin <= nXCnt) && (nXCnt <= nXmax)) {
							GDMPlotPixel(hDraw, pgdDraw->hDrawVram, nXCnt, nYCnt, gcColor, pgdDraw->nDrawingMode);
						}
						nXCnt++;
					}

					/* 圧縮なしの場合のみ、元データのポインタを更新 */
					if(cSectionType == RLE_CODE_NORMAL)
					{
						pSrcData++;
					}
				}
				/* 圧縮ありの場合のみ、元データのポインタを更新 */
				if(cSectionType == RLE_CODE_COMPRESS) {
					pSrcData++;
				}
				break;

			default:
				break;
			}
		}
	}

	GMMemoryFree( GMEM_SPACE_GDRAW, 0, pPal );

	return TRUE;
}
