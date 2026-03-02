#include <stdlib.h>
#include <string.h>
#include <genifa.h>
#include <gprivate.h>

/*
*
*   <histroy>:  0.00          インタフェース作成日
*				1.00			関数作成			
*
*	<summary>:	キャプション文字列描画
*
*	<parameter>:	(i) HGDRAW hDraw;			:	描画ハンドル
*					(i) GRect *pBounds;			:	矩形エリア
*					(i) GCaption *pCaption;		:	銘板情報
*					(i) char *pString;			:	文字列
*					(i) long lCursorPos;		:	文字カーソル表示位置
*					(i) char *pString;			:	文字列
*
*	<return>:	なし
*
*	<description>:	pBoundsの矩形領域におさまるようにpCaptionの設定に従い
*					pString文字列を描画する。
*
*	<exception>:	hDrawがNULLの場合:
*						描画ハンドル引数異常(エラーコードGERROR_BAD_DRAW_HANDLE)
*						戻り値なし
*					pBoundsがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値なし
*					pCaptionがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値なし
*					pCursorがNULLの場合:
*						カーソル表示なし
*					pStringがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値なし
*
*	<exception>:	メモリ確保の戻り値がNULLの場合:
*						メモリ確保異常(エラーコードGERROR_NO_MEM)
*						戻り値なし
*						すでに領域を確保しているものは開放する
*/
void	GDDrawCaptionCursorString( HGDRAW hDraw, GRect *pBounds, GCaption *pCaption, GCursor *pCursor, long lCursorPos, GTCHAR *pString )
{
	typedef struct _strinfo {
		/* char *p; */
		GTCHAR *p;
		int column;		/* 横文字数 */
		int width;		/* 横ピクセル数 */
		int cursor;		/* カーソル位置 */
	} StrInfo;
	short i,n;
	int j = 0;
	short nX=0;			/*表示位置*/
	short nY=0;			/*表示位置*/

	short nXLen;			/*矩形ＸＹ長さ*/
	short nYLen;			/*矩形ＸＹ長さ*/

	short nCharHeight;
	short nMaxLine;				/*最大表示可能行数*/
	StrInfo *pStrInf;		/*各行表示文字列先頭ポインタ*/

	short nDispLine;		/*表示行数*/
	/* 以下各行の */
	short nStringWidth;		/*文字列の幅*/
	short nDispColumn;		/*文字数*/
	GTCHAR *pChkPos;			/*元文字列のどこを調査しているか*/
	GTCHAR *pPastChkPos;		/*前回　元文字列のどこを調査していたか*/

	GFontPattern patInfo;
	GFontPattern sizeInfo;
	
	/*********************/
	/* 元の値を保存       */
	GRect grOrgClipRect;			/* クリッピング矩形 */
	GColor	gcOrgPenColor;			/* 線色 */
	GColor	gcOrgOutlineColor;		/* 縁取り色 */
	GColor	gcOrgOptionColor;		/* スタイル色 */
	/*********************/

	GRect grCursor;
	long lCursor;
	/* char szDummyBuffer[2] = " "; */
	GTCHAR szDummyBuffer[2] = {0x20,0x00};

	GRect grPhysical;
	
	short nCursorX = 0;
	short nCursorY = 0;
	short nOffsetCursorX;
	StrInfo *pStrInfCursor = NULL;
	
	GDraw *pgdDraw;
	GPoint pt;
	GRect grCharRect;		/* 一文字描画矩形領域 */
	short nCharX;			/* 一文字描画位置ｘ座標 */
	short nCharY;			/* 一文字描画位置ｙ座標 */
	short nCharWidth;		/* 一文字描画幅 */
	GRect grTmp;			/* クリッピング領域判定用 */

	short nXScale = 1;
	short nYScale = 1;

	unsigned char ucDirection;
	
	short nSpaceWidth = 0;
	short nSpaceHeight = 0;
	short nCursorWidth = 0;
	short nCursorHeight = 0;

#ifdef CHECK_DRAW_HANDLE
	if (hDraw == NULL) {
		int nCondition = 1;
		GABORTERROR(nCondition,GERROR_BAD_DRAW_HANDLE);
		GDSetError (hDraw, GERROR_BAD_DRAW_HANDLE);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pBounds == NULL) {
		int nCondition = 1;
		GABORTERROR(nCondition,GERROR_BAD_PARAMETER);
		GDSetError (hDraw, GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pCaption == NULL) {
		int nCondition = 1;
		GABORTERROR(nCondition,GERROR_BAD_PARAMETER);
		GDSetError (hDraw, GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pString == NULL) {
		int nCondition = 1;
		GABORTERROR(nCondition,GERROR_BAD_PARAMETER);
		GDSetError (hDraw, GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_GPI_FUNCTION
	if( gftFunctionTable.fpGPIGetFontPattern == NULL ){
		int nCondition = 1;
		GABORTERROR(nCondition,GERROR_BAD_GPI_FUNCTION);
		GDSetError (hDraw, GERROR_BAD_GPI_FUNCTION );
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_GPI_FUNCTION
	if( gftFunctionTable.fpGPIGetFontSizeInfo == NULL ){
		int nCondition = 1;
		GABORTERROR(nCondition,GERROR_BAD_GPI_FUNCTION);
		GDSetError (hDraw, GERROR_BAD_GPI_FUNCTION );
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif

	if( pString == NULL) {
		return;
	}
	pgdDraw = (GDraw*)hDraw;
	if( pgdDraw->hFont == NULL ){
		return;
	}

	if( ((GFontHandle*)pgdDraw->hFont)->nAttributeType == ATTR_TYPE_GFONTSTRUCT ){
		if( ((GFontHandle*)pgdDraw->hFont)->pgfaAttribute->ucXScale > 0 )
			nXScale = ((GFontHandle*)pgdDraw->hFont)->pgfaAttribute->ucXScale;
		if( ((GFontHandle*)pgdDraw->hFont)->pgfaAttribute->ucYScale > 0 )
			nYScale = ((GFontHandle*)pgdDraw->hFont)->pgfaAttribute->ucYScale;
	}

	/* マージン調整 */
	GRDuplicateRect( pBounds, &grPhysical );
	grPhysical.nXmin = (short)(grPhysical.nXmin + pCaption->nLeftMargin);
	grPhysical.nXmax = (short)(grPhysical.nXmax - pCaption->nRightMargin);
	grPhysical.nYmin = (short)(grPhysical.nYmin + pCaption->nTopMargin);
	grPhysical.nYmax = (short)(grPhysical.nYmax - pCaption->nBottomMargin);
	if( grPhysical.nXmin > grPhysical.nXmax ){
		return;
	}
	if( grPhysical.nYmin > grPhysical.nYmax ){
		return;
	}

	if( _gtslen( pString ) == 0 ){
		if( lCursorPos == 0 ){
			pString = szDummyBuffer;
		}
	}
	/*====================================================================*/
	/* 前準備 */
	/*====================================================================*/
	/* 文字の幅/高さの基準値を小文字の'E'で取得する */
	nCharWidth = GDGetCharWidth(hDraw, (short)'E');
	if(nCharWidth == 0) {
		return;
	}
	nCharHeight = GDGetCharHeight( hDraw, (short)'E' );
	if(nCharHeight == 0) {
		return;
	}
	nCharWidth  = (short)(nCharWidth  * nXScale);
	nCharHeight = (short)(nCharHeight * nYScale);

	/* スペース時の文字の幅と文字の高さを取得 */
	nSpaceWidth = (short)(GDGetCharWidth(hDraw, (short)' ')  * nXScale);
	nSpaceHeight = (short)(GDGetCharHeight( hDraw, (short)' ' )  * nYScale);

	/* カーソルの幅、高さ設定 */
	switch( hDraw->ucCursorType ){
		case GSCREEN_CURSOR_TYPE_H2:
			nCursorHeight = 1;
			break;
		case GSCREEN_CURSOR_TYPE_H1:
			nCursorHeight = 0;
			break;
		case GSCREEN_CURSOR_TYPE_V2:
			nCursorWidth = 1;
			break;
		case GSCREEN_CURSOR_TYPE_V1:
			nCursorWidth = 0;
			break;
	}


	/* XYの長さ */
	nXLen = (short)(grPhysical.nXmax - grPhysical.nXmin + 1);
	nYLen = (short)(grPhysical.nYmax - grPhysical.nYmin + 1);

	/*矩形高さから最大何行表示可能かを得る*/
	nMaxLine = (short)((nYLen+nCharHeight-1) / nCharHeight);

	/* 表示文字列の先頭ポインタを格納する配列をアロケートする */
	pStrInf = (StrInfo*)GMMemoryAlloc( GMEM_SPACE_GDRAW, 0, sizeof(StrInfo) * (nMaxLine + 1) );
#ifdef CHECK_MEM
	if (pStrInf == NULL) {
		int nCondition = 1;
		GABORTERROR(nCondition,GERROR_NO_MEM);
		GDSetError (hDraw, GERROR_NO_MEM);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	if( pStrInf == NULL ){
		return;	/*メモリを取得できない*/
	}

	for( n = 0; n <= nMaxLine; n++ ){
		pStrInf[n].cursor = -1;
	}

	/*********************/
	/* 元の値を保存       */
	/* クリッピング */
	if( GDInceptClipRect( hDraw, &grPhysical, &grOrgClipRect ) == FALSE ){
		GMMemoryFree( GMEM_SPACE_GDRAW, 0, pStrInf );
		return;
	}

	gcOrgPenColor = pgdDraw->gcPenColor;			/* 線色 */
	GDSetPenColor( hDraw, pCaption->gcColor );

	gcOrgOutlineColor = pgdDraw->gcOutlineColor;	/* 縁取り線 */
	GDSetOutlineColor( hDraw, pCaption->gcOutlineColor );

	gcOrgOptionColor = pgdDraw->gcOptionColor;	/* 縁取り線 */
	GDSetOptionColor( hDraw, pCaption->gcOptionColor );
	/*********************/


	/*** 各行の先頭文字ポインタをセットする ***/
	nStringWidth = 0;
	nDispLine = 0;
	nDispColumn = 0;
	pChkPos = pString;/* 縦が少ないと表示できない */
	pPastChkPos = pChkPos;

	lCursor = 0;
	if( lCursorPos == 0 ){
		pStrInf[nDispLine].cursor = nDispColumn;
	}
	/*検索文字列が終わるか、最大行になるまでループ*/
	for( ;( *pChkPos ); ){
		/*１文字作成して横のサイズを取得する */
		if( (pChkPos[0]=='\r' && pChkPos[1]=='\n') || (pChkPos[0]=='\n') ){
			/* 改行 */
			pStrInf[nDispLine].column = nDispColumn;
			pStrInf[nDispLine].width = nStringWidth;
			pStrInf[nDispLine].p = pPastChkPos;

			if( pChkPos[0]=='\n' ){
				pChkPos++;/* \nがあったので */
				lCursor++;
			}else{
				pChkPos+=2;/* \r\nがあったので */
				lCursor+=2;
			}
			pPastChkPos = pChkPos;
			nDispColumn = 0;
			nStringWidth = 0;
			nDispLine++;
		}else{
			sizeInfo.pcChar = pChkPos;
			if( gftFunctionTable.fpGPIGetFontSizeInfo( pgdDraw->hFont, &sizeInfo ) ){
				/* なにか文字があったので次のポインタへ移動 */
				pChkPos = sizeInfo.pcNextChar;
				nDispColumn++;		/*文字数*/

				nStringWidth = (short)(nStringWidth 
								+ (sizeInfo.nWidth 
								 - sizeInfo.nLeftMargin
								 - sizeInfo.nRightMargin)
								 * nXScale);	/*文字列長*/

				lCursor++;
			}else{
				/* 不明なコードだが一応次のポインタへ移動 */
				pChkPos++;
				lCursor++;
			}
		}
		if( lCursor == lCursorPos ){
			pStrInf[nDispLine].cursor = nDispColumn;
			nCursorX = nStringWidth;
			nCursorY = (short)(nDispLine * nCharHeight);
			pStrInfCursor = &pStrInf[nDispLine];
		}
		//カーソルが先頭の場合も２文字目以降と同じ処理で表示位置調整するため
		//　次の条件でpStrInfCursorをセットする
		else if( (lCursorPos == 0)&&(lCursor==1) ){
			pStrInf[nDispLine].cursor = 0;
			nCursorX = 0;
			nCursorY = (short)(nDispLine * nCharHeight);
			pStrInfCursor = &pStrInf[nDispLine];
		}
	}
	/* 残りの行 */
	if( nDispColumn != 0 ){
		pStrInf[nDispLine].column = nDispColumn;
		pStrInf[nDispLine].width = nStringWidth;
		pStrInf[nDispLine].p = pPastChkPos;
		nDispLine++;
	}
	/*====================================================================*/
	/* 表示 */
	/*====================================================================*/
	/*** 縦位置調整 ***/
	if( nDispLine > nMaxLine ){	/* 高さが表示欄を越えるなら上から表示 */
		nY = 0;
	}else{
		switch( pCaption->ucVPosition ){
		case GCAPTION_POS_TOP:
			nY = 0;
			break;
		case GCAPTION_POS_CENTER:
			nY = (short)(( nYLen - nDispLine * nCharHeight ) / 2);
			break;
		case GCAPTION_POS_BOTTOM:
			nY = (short)(nYLen - nDispLine * nCharHeight);
			break;
		}
	}

	/* カーソルを表示させるために位置調整 */
	/* 縦位置 */
	nCursorY = (short)(nCursorY + nY);
	if( nCursorY < 0 ){
		nY = (short)(nY - nCursorY);
	}else if( nCursorY + nCharHeight > nYLen ){
		nY = (short)(nY - (( nCursorY + nCharHeight) - nYLen));
	}
	
	/* 横位置 */
	// character read direction >>
	ucDirection = pCaption->ucHPosition ;
	if(((GFontHandle*)pgdDraw->hFont)->pgfaAttribute->ucDirection == 1){
		switch( ucDirection ){
		case GCAPTION_POS_LEFT:
			ucDirection = GCAPTION_POS_RIGHT;
			break;
		case GCAPTION_POS_RIGHT:
			ucDirection = GCAPTION_POS_LEFT;
			break;
		default:
			ucDirection = GCAPTION_POS_CENTER;
			break;
		}
	}
	// character read direction <<
	if( pStrInfCursor == NULL ){
		if( ucDirection == GCAPTION_POS_RIGHT ){
			nOffsetCursorX = 1;
		}else{
			nOffsetCursorX = 0;
		}
	}else{

		switch( ucDirection ){
		case GCAPTION_POS_LEFT:
			nX = 0;
			break;
		case GCAPTION_POS_CENTER:
			nX = (short)(( nXLen - pStrInfCursor->width ) / 2);
			break;
		case GCAPTION_POS_RIGHT:
			nX = (short)(nXLen - pStrInfCursor->width);
			break;
		}
		nCursorX = (short)(nCursorX + nX);
		nOffsetCursorX = 0;
		if( nCursorX < 0 ){
			nOffsetCursorX = (short)(nOffsetCursorX - nCursorX);
		}else if( nCursorX + 4 > nXLen ){
			nOffsetCursorX = (short)(nOffsetCursorX - (( nCursorX + 4 ) - nXLen));
		}
	}

	/* 各行について横位置を調整しながら表示 */
	// character read direction >>
	ucDirection = pCaption->ucHPosition ;
	if(((GFontHandle*)pgdDraw->hFont)->pgfaAttribute->ucDirection == 1){
		switch( ucDirection ){
		case GCAPTION_POS_LEFT:
			ucDirection = GCAPTION_POS_RIGHT;
			break;
		case GCAPTION_POS_RIGHT:
			ucDirection = GCAPTION_POS_LEFT;
			break;
		default:
			ucDirection = GCAPTION_POS_CENTER;
			break;
		}
	}
	// character read direction <<
	for( i=0; i<nDispLine; i++ ){
		/*** 横位置調整 ***/
		switch( ucDirection ){
		case GCAPTION_POS_LEFT:
			nX = nOffsetCursorX;
			break;
		case GCAPTION_POS_CENTER:
			nX = (short)(( nXLen - pStrInf[i].width ) / 2 + nOffsetCursorX);
			break;
		case GCAPTION_POS_RIGHT:
			nX = (short)(nXLen - pStrInf[i].width + nOffsetCursorX);
			break;
		}

		/*１行*/
		GDMoveTo( hDraw, (short)(grPhysical.nXmin+nX), 
							(short)(grPhysical.nYmin+nY) );
		
		patInfo.pcChar = pStrInf[i].p;
		for( j=0; j<pStrInf[i].column; j++ ){
			sizeInfo.pcChar = patInfo.pcChar;
			if( gftFunctionTable.fpGPIGetFontSizeInfo( pgdDraw->hFont, &sizeInfo ) ){
				pt = pgdDraw->gptPenPosition;
				GPTMapToScreenPoint( hDraw, &pt );
				nCharX = pt.nX;
				nCharY = pt.nY;
				nCharWidth = (short)(sizeInfo.nWidth 
								 - sizeInfo.nLeftMargin
								 - sizeInfo.nRightMargin);	/*1文字幅*/

				if( j == pStrInf[i].cursor ){
					if(pCursor != NULL) {
						if(pCursor->ucType & 0x80) {
							GDShowCaret(hDraw,
										 (short)(pCursor->ucType & 0x7F),
										 pCursor->gcColor,
										 hDraw->gptPenPosition.nX, 
										 hDraw->gptPenPosition.nY, 
										 nCharWidth,
										 nCharHeight);
						}
						else {
							if (hDraw->ucCursorType==GSCREEN_CURSOR_TYPE_H2 
								|| hDraw->ucCursorType==GSCREEN_CURSOR_TYPE_H1 ) {
								GRSetRect( &grCursor, pgdDraw->gptPenPosition.nX, 
									pgdDraw->gptPenPosition.nY+nCharHeight-1-nCursorHeight, 
									(short)(pgdDraw->gptPenPosition.nX + nCharWidth-1), 
									(short)(pgdDraw->gptPenPosition.nY+nCharHeight - 1));
							}else{
								GRSetRect( &grCursor, pgdDraw->gptPenPosition.nX, 
									 pgdDraw->gptPenPosition.nY, 
									 (short)(pgdDraw->gptPenPosition.nX + nCursorWidth), 
									 (short)(pgdDraw->gptPenPosition.nY + nCharHeight - 1) );
							}
							GDSetPenColor( hDraw, NO_DRAW_COLOR );
							GDSetFillPattern( hDraw, FILL_FORE_COLOR ); 
							GDSetForeColor( hDraw, pCursor->gcColor ); 
							GDDrawRect( hDraw, &grCursor );
							/* 線色を元に戻す */
							GDSetPenColor( hDraw, pCaption->gcColor );
						}
					}
				}

				GRSetRect( &grCharRect, nCharX, nCharY, (short)(nCharX + nCharWidth * nXScale), (short)(nCharY + nCharHeight * nYScale));
				if(GRInceptRect(&grCharRect, &pgdDraw->grClipRect, &grTmp)) {
					/* 一文字描画 */
					if( gftFunctionTable.fpGPIGetFontPattern( pgdDraw->hFont, &patInfo ) ){
						if( nXScale == 1 &&	nYScale == 1 ){
							GDDrawChar( hDraw, &patInfo );
						} else {
							GDDrawScaleChar( hDraw, &patInfo, nXScale, nYScale );
						}
						patInfo.pcChar = patInfo.pcNextChar;
					} else {
						patInfo.pcChar++;
					}
				} else {
					/* 文字列ポインタを次に進める */
					patInfo.pcChar = sizeInfo.pcNextChar;
					
					/* ペン位置を文字幅だけ進める */
					pgdDraw->gptPenPosition.nX = pgdDraw->gptPenPosition.nX + nCharWidth * nXScale;
				}
			}else{
				patInfo.pcChar++;
			}
		}
		if( j == pStrInf[i].cursor ){
			if(pCursor != NULL) {
				if(pCursor->ucType & 0x80) {
					GDShowCaret(hDraw,
								 (short)(pCursor->ucType & 0x7F),
								 pCursor->gcColor,
								 hDraw->gptPenPosition.nX, 
								 hDraw->gptPenPosition.nY, 
								 nCharWidth,
								 nCharHeight);
				}
				else {
					if (hDraw->ucCursorType==GSCREEN_CURSOR_TYPE_H2 
						|| hDraw->ucCursorType==GSCREEN_CURSOR_TYPE_H1 ) {
						GRSetRect( &grCursor, pgdDraw->gptPenPosition.nX, 
							pgdDraw->gptPenPosition.nY+nSpaceHeight-1-nCursorHeight, 
							(short)(pgdDraw->gptPenPosition.nX + nSpaceWidth-1), 
							(short)(pgdDraw->gptPenPosition.nY+nSpaceHeight - 1));
					}else{
						GRSetRect( &grCursor, pgdDraw->gptPenPosition.nX, 
							 pgdDraw->gptPenPosition.nY, 
							 (short)(pgdDraw->gptPenPosition.nX + nCursorWidth), 
							 (short)(pgdDraw->gptPenPosition.nY + nSpaceHeight - 1) );
					}
					GDSetPenColor( hDraw, NO_DRAW_COLOR );
					GDSetFillPattern( hDraw, FILL_FORE_COLOR ); 
					GDSetForeColor( hDraw, pCursor->gcColor ); 
					GDDrawRect( hDraw, &grCursor );
				}
			}
		}
		/*次の行へ*/
		nY = (short)(nY + nCharHeight);		/* next line */
	}


	/*********************/
	/* 元の値に戻す       */
	/* クリッピング */
	GDSetClipRect( hDraw, &grOrgClipRect );

	pgdDraw->gcPenColor = gcOrgPenColor;			/* 線色 */
	pgdDraw->gcOutlineColor = gcOrgOutlineColor;	/* 縁取り線 */
	pgdDraw->gcOptionColor = gcOrgOptionColor;		/* スタイル色 */
	/*********************/

	GMMemoryFree( GMEM_SPACE_GDRAW, 0, pStrInf );
}
