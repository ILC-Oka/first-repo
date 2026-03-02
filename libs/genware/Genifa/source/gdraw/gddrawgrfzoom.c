#include <genifa.h>
#include <gprivate.h>
#include <rle.h>

static short	GDDrawPhysicalGrfZoom( HGDRAW hDraw, GRFHeader *pGHeader, unsigned char *pData, short nX, short nY, short nXmin, short nYmin, short nXmax, short nYmax, short bClip );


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
*/
short	GDDrawGrfZoom( HGDRAW hDraw, GRFHeader *pGHeader, unsigned char *pData, short nX, short nY, short nWidth, short nHeight )
{
	GRect grClip;
	GRect grLogical;
	GRect grPhysical;
	GPoint gptPoint;
	GDraw *pgdDraw;
	int zoom;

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

	zoom = 0;
	if( (nWidth > 0) && (nHeight > 0) ){
		GRSetRect( &grLogical, nX, nY, (short)(nX+nWidth-1), (short)(nY+nHeight-1) );
		/* 座標変換 */
		GRDuplicateRect( &grLogical, &grPhysical );
		GRMapToScreenRect( hDraw, &grPhysical );
		zoom = 1;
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
/* とりあえずクリッピング無しのみ */
if( zoom ){
	if( (grPhysical.nXmin == grClip.nXmin)&&
		(grPhysical.nYmin == grClip.nYmin)&&
		(grPhysical.nXmax == grClip.nXmax)&&
		(grPhysical.nYmax == grClip.nYmax) ){
		return GDDrawPhysicalGrfZoom( hDraw, pGHeader, pData,
			grPhysical.nXmin,
			grPhysical.nYmin,
			grPhysical.nXmin,
			grPhysical.nYmin,
			grPhysical.nXmax,
			grPhysical.nYmax,
			0
			);
	}else{
		return GDDrawPhysicalGrfZoom( hDraw, pGHeader, pData,
			grPhysical.nXmin,
			grPhysical.nYmin,
			grPhysical.nXmin,
			grPhysical.nYmin,
			grPhysical.nXmax,
			grPhysical.nYmax,
			1
			);
	}
}else{
	if( ( GREqualRect( &grPhysical, &grClip ) )&&
		( grClip.nXmax-grClip.nXmin+1 == pGHeader->nWidth ) &&
		( grClip.nYmax-grClip.nYmin+1 == pGHeader->nHeight ) ){
		/* クリッピングなしで画像も切れない */
		return GDDrawPhysicalNoClipGrf( hDraw, pGHeader, pData,
			grPhysical.nXmin,
			grPhysical.nYmin );
	}else{
		return GDDrawPhysicalGrf( hDraw, pGHeader, pData,
			grPhysical.nXmin,
			grPhysical.nYmin,
			grClip.nXmin,
			grClip.nYmin,
			grClip.nXmax,
			grClip.nYmax
			);
	}
}
}


typedef struct _LineInfo{
	unsigned char *pStartData; /* GRF元データへのポインタ */

	unsigned char *pNowData; /* GRF元データへのポインタ */
	unsigned char cSectionSize;
	unsigned char cSectionType;

	unsigned char cSectionPixels;

	short nBytesPerPixel;/* 1ピクセルのバイト数 */
	GColor gcColor;
	unsigned char cDonePixels;/* 処理完了したサイズ セクションオフセット 0:セクションの先頭 */
						/* 0以外ならおりかえしデータとする */
	short nStartSrcX;
	short nNowSrcX;
	short nPastSrcX;

} LineInfo;


static void Line_InitInfo( LineInfo* Info, GRFHeader *pGHeader )
{
#ifdef CHECK_PARAMETER
	if (Info == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pGHeader == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	Info->nBytesPerPixel = 1;

	/*===== GRF関係 =====*/
	Info->pStartData = pGHeader->pData;
	Info->pNowData = Info->pStartData;
	Info->cSectionSize = (unsigned char)(*Info->pNowData & ~RLE_CODE_MASKBIT);
	Info->cSectionType = (unsigned char)(*Info->pNowData & RLE_CODE_MASKBIT);
	Info->pNowData++;/* ヘッダはとばしておく */

	/* 連続データなら色情報も取っておく */
	if( Info->cSectionType == RLE_CODE_COMPRESS ){
		Info->gcColor = *Info->pNowData;
		Info->gcColor &= 0x0007;
	}
	Info->cDonePixels = 0;
	Info->nStartSrcX = 0;
	Info->nNowSrcX = 0;
	Info->nPastSrcX = 0;

	Info->cSectionPixels = Info->cSectionSize;
}

#define __GS_INLINE_FUNC__

#ifdef __GS_INLINE_FUNC__

#define Line_NextSection( Info, pGHeader )\
{\
	Info.nNowSrcX = (short)(Info.nStartSrcX + Info.cSectionPixels - Info.cDonePixels);\
	Info.nPastSrcX = Info.nNowSrcX;\
	Info.nStartSrcX = Info.nNowSrcX;\
	Info.pStartData++;\
	switch( Info.cSectionType ){\
	case RLE_CODE_COMPRESS:\
		Info.pStartData += Info.nBytesPerPixel;\
		break;\
	case RLE_CODE_NORMAL:\
		Info.pStartData += Info.cSectionSize;\
		break;\
	}\
	Info.pNowData = Info.pStartData;\
	Info.cSectionSize = (unsigned char)(*Info.pNowData & ~RLE_CODE_MASKBIT);\
	Info.cSectionType = (unsigned char)(*Info.pNowData & RLE_CODE_MASKBIT);\
	Info.pNowData++;\
	if( Info.cSectionType == RLE_CODE_COMPRESS ){\
		Info.gcColor = *Info.pNowData;\
		Info.gcColor &= 0x0007;\
	}\
	Info.cSectionPixels = Info.cSectionSize;\
	Info.cDonePixels = 0;\
}\

#define Line_StartLine( Info, pGHeader )\
{\
	Info.nStartSrcX = 0;\
	Info.nNowSrcX = 0;\
	Info.nPastSrcX = 0;\
}\

#define Line_CarriageReturn( Info, pGHeader )\
{\
	Info.cDonePixels = (unsigned char)(Info.cDonePixels + (pGHeader->nWidth - Info.nNowSrcX));\
	if( Info.cSectionType == RLE_CODE_NORMAL ){\
		Info.pNowData += (pGHeader->nWidth - Info.nNowSrcX) * Info.nBytesPerPixel;\
	}\
	Info.nStartSrcX = 0;\
	Info.nNowSrcX = 0;\
	Info.nPastSrcX = 0;\
}\

#define Line_GoNextLine( Info, pGHeader )\
{\
	short nLoop;\
	short nWork;\
	nLoop = 1;\
	for( ;nLoop; ){\
		nWork = (short)(Info.cSectionPixels - Info.cDonePixels);\
		if( (short)(Info.nNowSrcX+nWork) == pGHeader->nWidth ){\
			Line_NextSection( Info, pGHeader );\
			Line_StartLine( Info, pGHeader );\
			nLoop = 0;\
		}else if( (short)(Info.nNowSrcX+nWork) < pGHeader->nWidth ){\
			Line_NextSection( Info, pGHeader );\
		}else{\
			Line_CarriageReturn( Info, pGHeader );\
			nLoop = 0;\
		}\
	}\
}\

#else/* __GS_INLINE_FUNC__ */
static void Line_NextSection( LineInfo* Info, GRFHeader *pGHeader )
{
#ifdef CHECK_PARAMETER
	if (Info == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pGHeader == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	/* X座標を進める */
	Info->nNowSrcX = (short)(Info->nStartSrcX + Info->cSectionPixels - Info->cDonePixels);
	Info->nPastSrcX = Info->nNowSrcX;
	Info->nStartSrcX = Info->nNowSrcX;

	/*===== GRF関係 =====*/
	Info->pStartData++;/* 識別子をとばす */
	switch( Info->cSectionType ){
	case RLE_CODE_COMPRESS:
		Info->pStartData += Info->nBytesPerPixel;/* 色データ分とばす */
		break;
	case RLE_CODE_NORMAL:
		Info->pStartData += Info->cSectionSize;/* サイズ分とばす */
		break;
	}
	Info->pNowData = Info->pStartData;
	Info->cSectionSize = (unsigned char)(*Info->pNowData & ~RLE_CODE_MASKBIT);
	Info->cSectionType = (unsigned char)(*Info->pNowData & RLE_CODE_MASKBIT);
	Info->pNowData++;/* ヘッダはとばしておく */

	/* 連続データなら色情報も取っておく */
	if( Info->cSectionType == RLE_CODE_COMPRESS ){
		Info->gcColor = *Info->pNowData;
		Info->gcColor &= 0x0007;
	}
	Info->cSectionPixels = Info->cSectionSize;
	Info->cDonePixels = 0;
}
static void Line_StartLine( LineInfo* Info, GRFHeader *pGHeader )
{
#ifdef CHECK_PARAMETER
	if (Info == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pGHeader == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	Info->nStartSrcX = 0;
	Info->nNowSrcX = 0;
	Info->nPastSrcX = 0;
}
static void Line_CarriageReturn( LineInfo* Info, GRFHeader *pGHeader )
{
#ifdef CHECK_PARAMETER
	if (Info == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pGHeader == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	Info->cDonePixels += (pGHeader->nWidth - Info->nNowSrcX);

	/* 不連続データならオフセットも次へ */
	if( Info->cSectionType == RLE_CODE_NORMAL ){
		Info->pNowData += (pGHeader->nWidth - Info->nNowSrcX) * Info->nBytesPerPixel;
	}
	Info->nStartSrcX = 0;
	Info->nNowSrcX = 0;
	Info->nPastSrcX = 0;
}
static void Line_GoNextLine( LineInfo* Info, GRFHeader *pGHeader )
{
	short nLoop;
	short nWork;

#ifdef CHECK_PARAMETER
	if (Info == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pGHeader == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	/***************************************************/
	/* 横ループ とにかく１ライン終わるまでループする */
	nLoop = 1;
	for( ;nLoop; ){
		nWork = Info->cSectionPixels - Info->cDonePixels;
		if( Info->nNowSrcX+nWork == pGHeader->nWidth ){
			Line_NextSection( Info, pGHeader );
			Line_StartLine( Info, pGHeader );
			nLoop = 0;
		}else if( Info->nNowSrcX+nWork < pGHeader->nWidth ){
			Line_NextSection( Info, pGHeader );
		}else{
			Line_CarriageReturn( Info, pGHeader );
			nLoop = 0;
		}
	}
}
#endif/* __GS_INLINE_FUNC__ */


static short GDDrawPhysicalGrfZoom( HGDRAW hDraw, GRFHeader *pGHeader, unsigned char *pData, short nX, short nY, short nXmin, short nYmin, short nXmax, short nYmax, short bClip )
{
	short i;
	GDraw *pgdDraw;
	GRect grClipRect;
	short bDraw;

	short nDstY, nSrcY;
/* 	short nPastSrcY; */
	short nDstX, nSrcX;
	short nPastSrcX;

	short nDstWidth, nDstHeight;
	short nSrcWidth, nSrcHeight;
	
	short nE_Y, nE_X;
	short nInc_Y, nInc_X;
	short nDec_Y, nDec_X;

	short nWork;

	short nLoop;
	long lStartX; 
	long lEndX; 
	long lPastX; 
	short nDATSrcWidth;
	short nDATDstWidth;
	GPoint p;
	GColor gcColor=0;
	short bDATDraw;

	/*===== GRF関係 =====*/
	LineInfo DrawingLine;/* 現在描画中スキャンラインの情報 */
	LineInfo PastLine;/* 前回描画したスキャンラインの情報 */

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
	grClipRect = pgdDraw->grClipRect;

	nSrcWidth = pGHeader->nWidth;
	nDstWidth = (short)(nXmax - nXmin+1);
	nSrcHeight = pGHeader->nHeight;
	nDstHeight = (short)(nYmax - nYmin+1);

	nInc_Y = (short)(nSrcHeight <<1);			/* *2 = Y方向増分値 */
	nDec_Y = (short)(nDstHeight <<1);				/* *2 = Y方向補正値 */
	/* nSrcY = nPastSrcY = 0; */
	nSrcY = 0;
	nE_Y = (short)(nDstHeight * -1);					/* Y方向誤差 */

	/*===== GRF関係 =====*/
	Line_InitInfo( &DrawingLine, pGHeader );



	/***************************************************/
	/* 縦ループ */
	for( nDstY = nYmin; nDstY <= nYmax ; nDstY++ ){

		PastLine = DrawingLine;	/* 前回描画ラインを保存 */
		/* 縦のクリッピング */
		/* クリップチェック無し　もしくは　クリップ範囲内なので描画していい */
		bDraw = (short)(!bClip);
		if( !bDraw ){
			if( (nDstY >= grClipRect.nYmin) && (nDstY <= grClipRect.nYmax) ){
				bDraw = 1;
			}
		}

		lPastX = -1; 
		/***************************************************/
		/* 横ループ とにかく１ライン終わるまでループする */
		nLoop = 1;
		for( ; nLoop; ){

			if( bDraw ){


			/*===== GRF関係 =====*/
				switch( DrawingLine.cSectionType ){
#if		(GD_USE_IMAGE_TRANS == 0)
				case RLE_CODE_BLANK:
					break;
#endif/*(GD_USE_IMAGE_TRANS == 0)*/
				case RLE_CODE_NORMAL:
					nWork = (short)(DrawingLine.cSectionPixels - DrawingLine.cDonePixels);

					if( DrawingLine.nNowSrcX+nWork < pGHeader->nWidth ){
						/* 描画する */
						lStartX = (long)DrawingLine.nNowSrcX*(long)nDstWidth/(long)nSrcWidth;
						lEndX = (long)(DrawingLine.nNowSrcX+nWork-1)*(long)nDstWidth/(long)nSrcWidth;
					}else{
						lStartX = (long)DrawingLine.nNowSrcX*(long)nDstWidth/(long)nSrcWidth;
						lEndX = (long)(pGHeader->nWidth-1)*(long)nDstWidth/(long)nSrcWidth;
					}
					lStartX+=nXmin;
					lEndX+=nXmin;


					nDATSrcWidth = (short)(DrawingLine.cSectionPixels-DrawingLine.cDonePixels-1);
					nDATDstWidth = (short)(lEndX-lStartX);

					nInc_X = (short)(nDATSrcWidth <<1);			/* *2 = X方向増分値 */
					nDec_X = (short)(nDATDstWidth <<1);				/* *2 = X方向補正値 */
					nSrcX = nPastSrcX = 0;
					nE_X = (short)(-nDATDstWidth);					/* X方向誤差 */
					for( nDstX = (short)lStartX; nDstX <= (short)lEndX; nDstX++ ){

						bDATDraw = 1;
						if( bClip ){
							GPTSetPoint( &p, nDstX, nDstY );
							if( !GRPointInRect( &p, &pgdDraw->grClipRect ) ){
								bDATDraw = 0;
							}
						}
						if( bDATDraw ){
							/* 描画 */
							if( nSrcX == nPastSrcX ){
								gcColor =  DrawingLine.pNowData[nSrcX];
								gcColor &= 0x0007;
							}else{
								short cnt;
								for( cnt=nPastSrcX; cnt<=nSrcX; cnt++ ){
									gcColor =  DrawingLine.pNowData[cnt];
									gcColor &= 0x0007;
									if( gcColor ){
										break;
									} 
								}
							}
							GDMPlotPixel( hDraw, pgdDraw->hDrawVram, 
								nDstX, nDstY, 
								gcColor, pgdDraw->nDrawingMode );
						}
					
						nE_X = (short)(nE_X + nInc_X);
						if( nDec_X > 0 ){
							for( ;nE_X > 0; ){
								nSrcX++;
								nE_X = (short)(nE_X - nDec_X);
							}
						}
						if( nWork != nSrcX ){/* X座標が変わったら前回X座標を更新する */
							/* 次のX座標へデータのポインタを進める */
							nPastSrcX = nSrcX;
						}
					}


					lPastX = lEndX;
					break;
				case RLE_CODE_COMPRESS:
					nWork = (short)(DrawingLine.cSectionPixels - DrawingLine.cDonePixels);

					if( DrawingLine.nNowSrcX+nWork < pGHeader->nWidth ){
						/* 描画する */
						lStartX = (long)DrawingLine.nNowSrcX*(long)nDstWidth/(long)nSrcWidth;
						lEndX = (long)(DrawingLine.nNowSrcX+nWork-1)*(long)nDstWidth/(long)nSrcWidth;
					}else{
						lStartX = (long)DrawingLine.nNowSrcX*(long)nDstWidth/(long)nSrcWidth;

						lEndX = (long)(pGHeader->nWidth-1)*(long)nDstWidth/(long)nSrcWidth;

					}
					lStartX+=nXmin;
					lEndX+=nXmin;

					if( lStartX >= 0 && lStartX <= lPastX ){
						lStartX = lPastX+1;
						if( lEndX < lStartX ){
							lEndX = lStartX;
						}
					}
					if( bClip ){
						if( (lStartX >= pgdDraw->grClipRect.nXmin && lStartX <= pgdDraw->grClipRect.nXmax)||
							(lEndX >= pgdDraw->grClipRect.nXmin && lEndX <= pgdDraw->grClipRect.nXmax)){
							if( lStartX < pgdDraw->grClipRect.nXmin ){
								lStartX = pgdDraw->grClipRect.nXmin;
							}
							if( lEndX > pgdDraw->grClipRect.nXmax ){
								lEndX = pgdDraw->grClipRect.nXmax;
							}

							if( lStartX >= lEndX ){
								GDMPlotPixel( hDraw, pgdDraw->hDrawVram, 
									(short)lStartX, nDstY, 
									DrawingLine.gcColor, pgdDraw->nDrawingMode );
							}else{
								GDMPlotPixels( hDraw, pgdDraw->hDrawVram, 
									(short)lStartX, nDstY, 
									DrawingLine.gcColor, pgdDraw->nDrawingMode,
									(short)(lEndX-lStartX+1) );
							}
						}
					}else{
							if( lStartX >= lEndX ){
								GDMPlotPixel( hDraw, pgdDraw->hDrawVram, 
									(short)lStartX, nDstY, 
									DrawingLine.gcColor, pgdDraw->nDrawingMode );
							}else{
								GDMPlotPixels( hDraw, pgdDraw->hDrawVram, 
									(short)lStartX, nDstY, 
									DrawingLine.gcColor, pgdDraw->nDrawingMode,
									(short)(lEndX-lStartX+1) );
							}
					}

					lPastX = lEndX;
					break;
				}
			}


			nWork = (short)(DrawingLine.cSectionPixels - DrawingLine.cDonePixels);
#ifdef __GS_INLINE_FUNC__
			if( DrawingLine.nNowSrcX+nWork == pGHeader->nWidth ){
				Line_NextSection( DrawingLine, pGHeader );
				Line_StartLine( DrawingLine, pGHeader );
				nLoop = 0;
			}else if( DrawingLine.nNowSrcX+nWork < pGHeader->nWidth ){
				Line_NextSection( DrawingLine, pGHeader );
			}else{
				Line_CarriageReturn( DrawingLine, pGHeader );
				nLoop = 0;
			}
#else/* __GS_INLINE_FUNC__ */
			if( DrawingLine.nNowSrcX+nWork == pGHeader->nWidth ){
				Line_NextSection( &DrawingLine, pGHeader );
				Line_StartLine( &DrawingLine, pGHeader );
				nLoop = 0;
			}else if( DrawingLine.nNowSrcX+nWork < pGHeader->nWidth ){
				Line_NextSection( &DrawingLine, pGHeader );
			}else{
				Line_CarriageReturn( &DrawingLine, pGHeader );
				nLoop = 0;
			}
#endif/* __GS_INLINE_FUNC__ */
		}

		/***************************************************/
		/* 縦の線形補完をして、次のY座標を求める */
		nWork = nSrcY;
		nE_Y = (short)(nE_Y + nInc_Y);
		if( nDec_Y > 0 ){
			for( ;nE_Y > 0; ){
				nSrcY++;
				nE_Y = (short)(nE_Y - nDec_Y);
			}
		}
		if( nWork != nSrcY ){/* Y座標が変わったら前回Y座標を更新する */
			/* 次のY座標へデータのポインタを進める */
				
			/*===== GRF関係 =====*/
			/* とにかくラインが終わるまで処理しているので、次のラインへ移動する */
			short loopCnt = (short)(nSrcY-nWork-1);
			if( *DrawingLine.pStartData != 0 ){
				/* 次セクションがあるなら */
				for( i=0; i<loopCnt; i++ ){
#ifdef __GS_INLINE_FUNC__
					Line_GoNextLine( DrawingLine, pGHeader );
#else/* __GS_INLINE_FUNC__ */
					Line_GoNextLine( &DrawingLine, pGHeader );
#endif/* __GS_INLINE_FUNC__ */
				}
			}else{
				/* 次セクションがないので前回描画ラインにする */
				DrawingLine = PastLine;
			}
/* 			nPastSrcY = (short)(nSrcY + 1); */
		}else{
			/*===== GRF関係 =====*/
			/* 前回のポインタをセットする */
			DrawingLine = PastLine;	/* 前回描画ラインを保存 */
		}
	}





/********************************************************/
/* 注意 */
/* 同じピクセルは描画しないように */
	
	
	
	return TRUE;
}
