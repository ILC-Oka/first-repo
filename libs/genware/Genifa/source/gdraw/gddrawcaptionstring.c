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
*					(i) GCaption *pCaption;		:	キャプション情報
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
*					pStringがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値なし
*
*	<exception>:	メモリ確保の戻り値がNULLの場合:
*						メモリ確保異常(エラーコードGERROR_NO_MEM)
*						戻り値なし
*						すでに領域を確保しているものは開放する
*/
void	GDDrawCaptionString( HGDRAW hDraw, GRect *pBounds, GCaption *pCaption, GTCHAR *pString )
{
	typedef struct _strinfo {
		GTCHAR *p;
		int column;		/* 横文字数 */
		int width;		/* 横ピクセル数 */
	} StrInfo;
	short i;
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
	GPoint pt;

	GFontPattern patInfo;
	GFontPattern sizeInfo;
	/*********************/
	/* 元の値を保存       */
	GRect grOrgClipRect;			/* クリッピング矩形 */
	GColor	gcOrgPenColor;			/* 線色 */
	GColor	gcOrgOutlineColor;		/* 縁取り色 */
	GColor	gcOrgOptionColor;		/* スタイル色 */
	/*********************/

	GRect grPhysical;
	GDraw *pgdDraw;
	GVram *pgvVram;

	GRect grCharRect;		/* 一文字描画矩形領域 */
	short nCharX;			/* 一文字描画位置ｘ座標 */
	short nCharY;			/* 一文字描画位置ｙ座標 */
	short nCharWidth;		/* 一文字描画幅 */
	GRect grTmp;			/* クリッピング領域判定用 */

	short nXScale = 1;
	short nYScale = 1;

	unsigned char ucDirection;

	unsigned short usTextLeading = 0;

#ifdef CHECK_DRAW_HANDLE
	if (hDraw == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_DRAW_HANDLE);
		GDSetError (hDraw, GERROR_BAD_DRAW_HANDLE);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pBounds == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetError (hDraw, GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pCaption == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER); 
		GDSetError (hDraw, GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pString == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetError (hDraw, GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_GPI_FUNCTION
	if( gftFunctionTable.fpGPIGetFontPattern == NULL ){
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_GPI_FUNCTION );
		GDSetError (hDraw, GERROR_BAD_GPI_FUNCTION );
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_GPI_FUNCTION
	if( gftFunctionTable.fpGPIGetFontSizeInfo == NULL ){
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_GPI_FUNCTION );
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
	pgvVram = pgdDraw->hDrawVram;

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

	/*====================================================================*/
	/* 前準備 */
	/*====================================================================*/
	/* １文字の高さを取得する */
	nCharHeight = GDGetCharHeight( hDraw, (short)'A' );
	if( nCharHeight == 0 ) return;

	nCharHeight = (short)(nCharHeight * nYScale);

	/*  行間ピッチ取得 */
	usTextLeading = GDGetTextLeading( hDraw );

	/* XYの長さ */
	nXLen = (short)(grPhysical.nXmax - grPhysical.nXmin + 1);
	nYLen = (short)(grPhysical.nYmax - grPhysical.nYmin + 1);

	/*矩形高さから最大何行表示可能かを得る*/
	nMaxLine = (short)((nYLen+nCharHeight-1) / nCharHeight);

	/* 表示文字列の先頭ポインタを格納する配列をアロケートする */
	pStrInf = (StrInfo*)GMMemoryAlloc( GMEM_SPACE_GDRAW, 0, sizeof(StrInfo) * nMaxLine );
#ifdef CHECK_MEM
	if (pStrInf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_NO_MEM);
		GDSetError (hDraw, GERROR_NO_MEM);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	if( pStrInf == NULL ){
		return;	/*メモリを取得できない*/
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

	/*検索文字列が終わるか、最大行になるまでループ*/
	for( ;( *pChkPos ) && nDispLine < nMaxLine; ){
		/*１文字作成して横のサイズを取得する */

/*@Mukaiyama.ilc Mod 2008.03.28 >>*/
/*		if( (pChkPos[0]=='\r' && pChkPos[1]=='\n') || (pChkPos[0]=='\n') ){	*/
		/*OS9では'\n'は0x0dとなるので、数値で比較する*/
		if( (pChkPos[0]==0x0d && pChkPos[1]==0x0a) || (pChkPos[0]==0x0a) ){
/*@Mukaiyama.ilc Mod 2008.03.28 <<*/
			/* 改行 */
			pStrInf[nDispLine].column = nDispColumn;
			pStrInf[nDispLine].width = nStringWidth;
			pStrInf[nDispLine].p = pPastChkPos;

/*@Mukaiyama.ilc Mod 2008.03.28 >>*/
/*			if( pChkPos[0]=='\n' ){	*/
			/*OS9では'\n'は0x0dとなるので、数値で比較する*/
			if( pChkPos[0]==0x0a ){
/*@Mukaiyama.ilc Mod 2008.03.28 <<*/
				pChkPos++;/* \nがあったので */
			}else{
				pChkPos+=2;/* \r\nがあったので */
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
								+ ((sizeInfo.nWidth 
								  - sizeInfo.nLeftMargin 
								  - sizeInfo.nRightMargin) * nXScale));	/*文字列長*/

			}else{
				/* 不明なコードだが一応次のポインタへ移動 */
				pChkPos++;
			}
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
			/*  行間ピッチ処理追加 */
			nY = (short)(( nYLen - ( nDispLine * nCharHeight + ( usTextLeading * ( nDispLine - 1) ) ) ) / 2);
			break;
		case GCAPTION_POS_BOTTOM:
			/*  行間ピッチ処理追加 */
			nY = (short)(nYLen - ( nDispLine * nCharHeight + ( usTextLeading * ( nDispLine - 1) ) ) );
			break;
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
			nX = 0;
			break;
		case GCAPTION_POS_CENTER:
			nX = (short)(( nXLen - pStrInf[i].width ) / 2);
			break;
		case GCAPTION_POS_RIGHT:
			nX = (short)(nXLen - pStrInf[i].width);
			break;
		}

		/*１行*/
		GDMoveTo( hDraw, (short)(grPhysical.nXmin+nX), (short)(grPhysical.nYmin+nY) );
		
/*@Mukaiyama.ilc Mod 2008.03.28 >>*/
/*ORG		if( nDispLine == 1 && pgvVram->tFunctionTable.fpGPIDrawString != NULL && nXScale == 1 &&	nYScale == 1 ){	*/
		/*複数行も文字列描画で描く*/
		if (pgvVram->tFunctionTable.fpGPIDrawString != NULL && nXScale == 1 &&	nYScale == 1) {
			/*1行分のﾃﾞｰﾀを取得*/
			GTCHAR		szStrBuff[1024] = {0};
			short		sCol = pStrInf[i].column;
			if ((sizeof(szStrBuff)/(sizeof(szStrBuff[0]))) <= sCol) {
				sCol = (sizeof(szStrBuff)/(sizeof(szStrBuff[0]))) - 1;
			}
			_gtsncpy(szStrBuff, pStrInf[i].p, sCol);
/*@Mukaiyama.ilc Mod 2008.03.28 <<*/
			pt = pgdDraw->gptPenPosition;
			GPTMapToScreenPoint( hDraw, &pt );
/*@Mukaiyama.ilc Mod 2008.03.28 >>*/
#if 0
			pgvVram->tFunctionTable.fpGPIDrawString( hDraw, pStrInf[i].p, pt.nX, pt.nY, &hDraw->grClipRect );
#else
/*@Mukaiyama.ilc Mod 2008.05.02 >>*/
			nCharX = pt.nX;
			nCharY = pt.nY;
			nCharWidth = (short)pStrInf[i].width;
			GRSetRect(&grCharRect, nCharX, nCharY, (short)(nCharX + nCharWidth * nXScale), (short)(nCharY + nCharHeight * nYScale));
			if (GRInceptRect(&grCharRect, &pgdDraw->grClipRect, &grTmp)) {
				pgvVram->tFunctionTable.fpGPIDrawString( hDraw, szStrBuff, pt.nX, pt.nY, &grTmp );
			}
/*@Mukaiyama.ilc Mod 2008.05.02 <<*/
#endif
/*@Mukaiyama.ilc Mod 2008.03.28 <<*/
		}else{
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
		}
		/*次の行へ*/
		nY = (short)(nY + nCharHeight);		/* next line */
		/*  行間ピッチ処理追加 */
		nY = (short)(nY + usTextLeading);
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

void	GDDrawCaptionScrollString( HGDRAW hDraw, GRect *pBounds, GCaption *pCaption, GTCHAR *pString, short nStartPos, long lScrollPos )
{
	typedef struct _strinfo {
		GTCHAR *p;
		int column;		/* 横文字数 */
		int width;		/* 横ピクセル数 */
	} StrInfo;

	short i;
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

	GRect grPhysical;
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

#ifdef CHECK_DRAW_HANDLE
	if (hDraw == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_DRAW_HANDLE);
		GDSetError (hDraw, GERROR_BAD_DRAW_HANDLE);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pBounds == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetError (hDraw, GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pCaption == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetError (hDraw, GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pString == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetError (hDraw, GERROR_BAD_PARAMETER);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_GPI_FUNCTION
	if( gftFunctionTable.fpGPIGetFontPattern == NULL ){
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_GPI_FUNCTION );
		GDSetError (hDraw, GERROR_BAD_GPI_FUNCTION );
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_GPI_FUNCTION
	if( gftFunctionTable.fpGPIGetFontSizeInfo == NULL ){
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_GPI_FUNCTION );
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

	/*====================================================================*/
	/* 前準備 */
	/*====================================================================*/
	/* １文字の高さを取得する */
	nCharHeight = GDGetCharHeight( hDraw, (short)'A' );
	if( nCharHeight == 0 ) return;

	nCharHeight = (short)(nCharHeight * nYScale);

	/* XYの長さ */
	nXLen = (short)(grPhysical.nXmax - grPhysical.nXmin + 1);
	nYLen = (short)(grPhysical.nYmax - grPhysical.nYmin + 1);

	/*矩形高さから最大何行表示可能かを得る*/
	nMaxLine = (short)((nYLen+nCharHeight-1) / nCharHeight);

	/* 表示文字列の先頭ポインタを格納する配列をアロケートする */
	pStrInf = (StrInfo*)GMMemoryAlloc( GMEM_SPACE_GDRAW, 0, sizeof(StrInfo) * nMaxLine );
#ifdef CHECK_MEM
	if (pStrInf == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_NO_MEM);
		GDSetError (hDraw, GERROR_NO_MEM);
/* 		return;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	if( pStrInf == NULL ){
		return;	/*メモリを取得できない*/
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

	/*検索文字列が終わるか、最大行になるまでループ*/
	for( ;( *pChkPos ) && nDispLine < nMaxLine; ){
		/*１文字作成して横のサイズを取得する */
		if( (pChkPos[0]=='\r' && pChkPos[1]=='\n') || (pChkPos[0]=='\n') ){
			if( pChkPos[0]=='\n' ){
				pChkPos++;/* \nがあったので */
			}else{
				pChkPos+=2;/* \r\nがあったので */
			}
		}else{
			sizeInfo.pcChar = pChkPos;
			if( gftFunctionTable.fpGPIGetFontSizeInfo( pgdDraw->hFont, &sizeInfo ) ){
				/* なにか文字があったので次のポインタへ移動 */
				pChkPos = sizeInfo.pcNextChar;
				nDispColumn++;		/*文字数*/

				nStringWidth = (short)(nStringWidth 
								+ ((sizeInfo.nWidth 
								  - sizeInfo.nLeftMargin 
								  - sizeInfo.nRightMargin) * nXScale));	/*文字列長*/

			}else{
				/* 不明なコードだが一応次のポインタへ移動 */
				pChkPos++;
			}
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
		if( nStartPos == GCSCROLL_START_NOW ){
			switch( ucDirection ){
			case GCAPTION_POS_LEFT:
				nX = 0;
				break;
			case GCAPTION_POS_CENTER:
				nX = (short)(( nXLen - pStrInf[i].width ) / 2);
				break;
			case GCAPTION_POS_RIGHT:
				nX = (short)(nXLen - pStrInf[i].width);
				break;
			}
		}else{
			nX = nXLen;
		}

		nX = (short)(nX - (short)lScrollPos);

		/*１行*/
		GDMoveTo( hDraw, (short)(grPhysical.nXmin+nX), (short)(grPhysical.nYmin+nY) );
		
		patInfo.pcChar = pStrInf[i].p;
		for( j=0; j<pStrInf[i].column; j++ ){
			if( *patInfo.pcChar == '\r' ){
				patInfo.pcChar++;
			}
			if( *patInfo.pcChar == '\n' ){
				patInfo.pcChar++;
			}

			sizeInfo.pcChar = patInfo.pcChar;
			if( gftFunctionTable.fpGPIGetFontSizeInfo( pgdDraw->hFont, &sizeInfo ) ){
				pt = pgdDraw->gptPenPosition;
				GPTMapToScreenPoint( hDraw, &pt );
				nCharX = pt.nX;
				nCharY = pt.nY;
				nCharWidth = (short)(sizeInfo.nWidth 
								 - sizeInfo.nLeftMargin
								 - sizeInfo.nRightMargin);	/*1文字幅*/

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
					pgdDraw->gptPenPosition.nX = pgdDraw->gptPenPosition.nX + nCharWidth *nXScale;
				}
			}else{
				patInfo.pcChar++;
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

short _GDCalcCacheParameter( HGDRAW hDraw, GTCHAR *pString, short nDispWidth, GCacheTextManager *gcCacheMng, unsigned short *usCacheSize, short *nCacheStrLen );
void _GDDeletePrevCacheString( long lScrollPos, short nXScale, GCacheTextManager *gcCacheMng);
short _GDCreateNextCacheString( HGDRAW hDraw, GTCHAR *pString, long nX, short nXScale, short nClientWidth, GCacheTextManager *gcCacheMng);
/*
*
*   <history>:  0.00          インタフェース作成日
*				1.00			関数作成			
*
*	<summary>:	文字列キャッシュ生成
*
*	<parameter>:	(i) HGDRAW hDraw;					:	描画ハンドル
*					(i) GTCHAR *pString;				:	文字列
*					(i) GCacheTextManager *gcCacheMng;	:	キャッシュ管理情報
*					(i) unsigned short usIsAlloc;		:	メモリ確保の可否
*
*	<return>:	なし
*
*	<description>:	キャッシュ管理情報に含まれる情報と、文字列の内容からキャッシュの作成を
*					行う。
*
*	<exception>:	hDrawがNULLの場合:
*						描画ハンドル引数異常(エラーコードGERROR_BAD_DRAW_HANDLE)
*						戻り値なし
*
*	<exception>:	メモリ確保の戻り値がNULLの場合:
*						メモリ確保異常(エラーコードGERROR_NO_MEM)
*						戻り値なし
*						すでに領域を確保しているものは開放する
*/
short GDCreateCacheString( HGDRAW hDraw, GTCHAR *pString, short nDispWidth, GCacheTextManager *gcCacheMng, unsigned short usIsAlloc )
{
	short nStringWidth;			/*文字列の幅*/
	GTCHAR *pChkPosChar;			/*元文字列のどこを調査しているか*/
	GFontPattern patInfo;
	GDraw *pgdDraw;

	unsigned short usCacheSize = 0;		/* キャッシュ用領域サイズ */
	short nCacheStrLen = 0;	/* キャッシュ文字数 */

	short nXScale = 1;
	short nYScale = 1;
	int nCnt = 0;
	
	short i;
	char *pCacheAddress;
	unsigned short usPatternSize = 0;
	unsigned short usCacheCopySize = 0;
	unsigned short nCacheWidth = 0;
#ifdef CHECK_DRAW_HANDLE
	if ( hDraw == NULL ) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_DRAW_HANDLE);
		GDSetError (hDraw, GERROR_BAD_DRAW_HANDLE);
		return FALSE;
	}
#endif
#ifdef CHECK_PARAMETER
	if ( pString == NULL ) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetError (hDraw, GERROR_BAD_PARAMETER);
		return FALSE;
	}
#endif
#ifdef CHECK_GPI_FUNCTION
	if( gftFunctionTable.fpGPIGetFontPattern == NULL ){
		int nCondition = 1;
		GABORTERROR ( nCondition, GERROR_BAD_GPI_FUNCTION );
		GDSetError ( hDraw, GERROR_BAD_GPI_FUNCTION );
		return FALSE;
	}
#endif

	if( pString == NULL ) {
		return FALSE;
	}
	pgdDraw = ( GDraw* )hDraw;
	if( pgdDraw->hFont == NULL ){
		return FALSE;
	}

	if( ((GFontHandle*)pgdDraw->hFont )->nAttributeType == ATTR_TYPE_GFONTSTRUCT ) {
		if( ((GFontHandle*)pgdDraw->hFont)->pgfaAttribute->ucXScale > 0 )
			nXScale = ((GFontHandle*)pgdDraw->hFont)->pgfaAttribute->ucXScale;
		if( ((GFontHandle*)pgdDraw->hFont)->pgfaAttribute->ucYScale > 0 )
			nYScale = ( (GFontHandle*)pgdDraw->hFont )->pgfaAttribute->ucYScale;
	}

	/*====================================================================*/
	/* 前準備 */
	/*====================================================================*/
	if( usIsAlloc == TRUE ) {
		/* メモリ確保済みの場合、一度解放する */
		if( gcCacheMng->pFontCacheList != NULL ) {
			GMMemoryFree( GMEM_SPACE_GDRAW, 0, gcCacheMng->pFontCacheList );
		}
		if( gcCacheMng->pCache != NULL ) {
			GMMemoryFree( GMEM_SPACE_GDRAW, 0, gcCacheMng->pCache );
		}

		/* キャッシュに必要な文字数と領域サイズを算出する */
		if( _GDCalcCacheParameter( hDraw, pString, nDispWidth, gcCacheMng, &usCacheSize, &nCacheStrLen ) == FALSE ) {
			return FALSE;
		}

		/* キャッシュサイズ上限値チェック */
		if( usCacheSize > GCACHETEXT_CACHE_MAX ) {
			usCacheSize = GCACHETEXT_CACHE_MAX;
		}

		/* メモリ領域の確保 */
		gcCacheMng->pCache = ( char* )GMMemoryAlloc( GMEM_SPACE_GDRAW, 0, usCacheSize );
		if( gcCacheMng->pCache == NULL ) {
			return FALSE;
		}
		gcCacheMng->pFontCacheList = ( GFontCacheList* )GMMemoryAlloc( GMEM_SPACE_GDRAW, 0, sizeof(GFontCacheList) * nCacheStrLen );
		if( gcCacheMng->pFontCacheList == NULL ) {
			GMMemoryFree( GMEM_SPACE_GDRAW, 0, gcCacheMng->pCache );
			return FALSE;
		}

		gcCacheMng->nListNum = nCacheStrLen;
		gcCacheMng->usCacheSize = usCacheSize;
	}

	/*** 各行の先頭文字ポインタをセットする ***/
	/**********************/
	/* 初期化             */
	/**********************/
	nStringWidth = 0;
	pChkPosChar = pString;/* 縦が少ないと表示できない */

	pCacheAddress = gcCacheMng->pCache;

	patInfo.nBpp = 1;

	if( (gcCacheMng->usCacheType == GCACHETEXT_MODE_DISP) || (usIsAlloc == TRUE) ) {
		/*====================*/
		/* 文字取得           */
		/*====================*/
		/*検索文字列が終わるか、最大幅になるまでループ*/
		nCnt = 0;
		for( i=0; (*pChkPosChar != '\0');  i++){
			/********************/
			/* Font読み込み     */
			/********************/
			/*１文字作成して横のサイズを取得する */
			patInfo.pcChar = pChkPosChar;

			if( (*patInfo.pcChar == '\n') || (*patInfo.pcChar == '\r') ){
				if( gftFunctionTable.fpGPIGetFontPattern( pgdDraw->hFont, &patInfo ) ){
					pChkPosChar = patInfo.pcNextChar;
				}else{
					pChkPosChar++;
				}
				continue;
			}

			/* Font情報のロード */
			gftFunctionTable.fpGPIGetFontPattern( pgdDraw->hFont, &patInfo );
			/* Fontの情報バイト */
			usPatternSize = (unsigned short)( (( patInfo.nWidth * patInfo.nBpp +7)/8) * patInfo.nHeight );
	
			/* キャッシュ領域を使い切ったら処理を終了する */
			if( gcCacheMng->usCacheSize < (usCacheCopySize + usPatternSize )) {
				break;
			}

			/* キャッシュ文字数を越えた場合は、これ以上確保しない */
			if( nCnt >= gcCacheMng->nListNum ) {
				break;
			}

			/********************/
			/* リンクの情報登録 */
			/********************/
			/* Cache領域への書き込み */
			memcpy( pCacheAddress ,patInfo.pcPattern, usPatternSize*(sizeof( char )) ); 
	
			/* 横幅の登録 */
			gcCacheMng->pFontCacheList[nCnt].nWidth = patInfo.nWidth;
			gcCacheMng->pFontCacheList[nCnt].nLeftMargin = patInfo.nLeftMargin;
			gcCacheMng->pFontCacheList[nCnt].nRightMargin = patInfo.nRightMargin;
			gcCacheMng->nHeight = patInfo.nHeight;
	
			/* 書き込んだ位置の登録 */
			gcCacheMng->pFontCacheList[nCnt].usOffset = (unsigned short)(pCacheAddress - gcCacheMng->pCache);
	
			/********************/
			/* Next準備         */
			/********************/
			/* Cache書き込み位置の更新 */
			pCacheAddress += usPatternSize;
			usCacheCopySize = (unsigned short)(usCacheCopySize + usPatternSize);
			nCacheWidth = (short)(nCacheWidth + patInfo.nWidth * nXScale);
	
			/* なにか文字があったので次の文字へポインタへ移動 */
			nStringWidth = (short)(nStringWidth + (patInfo.nWidth * nXScale));	/*文字列長*/
			pChkPosChar = patInfo.pcNextChar;

			nCnt++;

			if( (nStringWidth >= nDispWidth) && (gcCacheMng->usCacheType == GCACHETEXT_MODE_DISP) ) {
				break;
			}
		}

		gcCacheMng->nCacheWidth = nCacheWidth;
		gcCacheMng->usCacheUsed = (unsigned short)(pCacheAddress - gcCacheMng->pCache);
		gcCacheMng->nCacheCharNum = (short)nCnt;
		gcCacheMng->nBpp = patInfo.nBpp;
		gcCacheMng->pChkPos = pChkPosChar;
	}

	/*====================*/
	/* CacheMng更新       */
	/*====================*/
	gcCacheMng->nOffsetWidth = 0;
//	gcCacheMng->nOffsetCharNum = 0;
	gcCacheMng->nStartList = 0;

	return TRUE;
}

/*
*
*   <history>:  0.00          インタフェース作成日
*				1.00			関数作成			
*
*	<summary>:	文字列キャッシュ解放
*
*	<parameter>:	(i) GCacheTextManager *gcCacheMng;	:	キャッシュ管理情報
*
*	<return>:	なし
*
*	<description>:	キャッシュ管理情報に含まれる情報と、文字列の内容からキャッシュの解放を
*					行う。
*
*	<exception>:	gcCacheMngがNULLの場合
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値なし
*
*	<exception>:	メモリ確保の戻り値がNULLの場合:
*						メモリ確保異常(エラーコードGERROR_NO_MEM)
*						戻り値なし
*						すでに領域を確保しているものは開放する
*/
void GDReleaseCacheString( GCacheTextManager *gcCacheMng )
{
#ifdef CHECK_PARAMETER
	if ( gcCacheMng == NULL ) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetGlobalError (GERROR_BAD_PARAMETER);
		return;
	}
#endif

	if( gcCacheMng->pFontCacheList != NULL ) {
		GMMemoryFree( GMEM_SPACE_GDRAW, 0, gcCacheMng->pFontCacheList );
	}

	if( gcCacheMng->pCache != NULL ) {
		GMMemoryFree( GMEM_SPACE_GDRAW, 0, gcCacheMng->pCache );
	}
}



/* スクロール版*/

void	GDDrawCacheCaptionScrollString( HGDRAW hDraw, GRect *pBounds, GCaption *pCaption, GTCHAR *pString, short nStartPos, long lScrollPos,GCacheTextManager *gcCacheMng )
{
	short nX=0;			/*表示位置*/
	short nY=0;			/*表示位置*/

	short nXLen;			/*矩形ＸＹ長さ*/
	short nYLen;			/*矩形ＸＹ長さ*/

	short nCharHeight;

	short nDrawLength;
	short nDrawPos;
	short isCacheEmpty = FALSE;

	GFontPattern patInfo;	/*	フォントパターン */
	/*********************/
	/* 元の値を保存       */
	GRect grOrgClipRect;			/* クリッピング矩形 */
	GColor	gcOrgPenColor;			/* 線色 */
	/*********************/

	GRect grPhysical;
	GDraw *pgdDraw;

	short nXScale = 1;
	short nYScale = 1;

	int i = 0;
#ifdef CHECK_DRAW_HANDLE
	if ( hDraw == NULL ) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_DRAW_HANDLE);
		GDSetError (hDraw, GERROR_BAD_DRAW_HANDLE);
		return;
	}
#endif
#ifdef CHECK_PARAMETER
	if ( pBounds == NULL ) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetError (hDraw, GERROR_BAD_PARAMETER);
		return;
	}
#endif
#ifdef CHECK_PARAMETER
	if ( pCaption == NULL ) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetError (hDraw, GERROR_BAD_PARAMETER);
		return;
	}
#endif
#ifdef CHECK_PARAMETER
	if ( pString == NULL ) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetError (hDraw, GERROR_BAD_PARAMETER);
		return;
	}
#endif
#ifdef CHECK_GPI_FUNCTION
	if( gftFunctionTable.fpGPIGetFontPattern == NULL ){
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_GPI_FUNCTION );
		GDSetError (hDraw, GERROR_BAD_GPI_FUNCTION );
		return;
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
	
	/*====================================================================*/
	/* 前準備 */
	/*====================================================================*/
	/* １文字の高さを取得する */
	nCharHeight = GDGetCharHeight( hDraw, (short)'A' );
	if( nCharHeight == 0 ) {
		return;
	}

	nCharHeight = (short)(nCharHeight * nYScale);

	/* XYの長さ */
	nXLen = (short)(grPhysical.nXmax - grPhysical.nXmin + 1);
	nYLen = (short)(grPhysical.nYmax - grPhysical.nYmin + 1);

	/*********************/
	/* 元の値を保存       */
	/* クリッピング */
	if( GDInceptClipRect( hDraw, &grPhysical, &grOrgClipRect ) == FALSE ){
		return;
	}

	gcOrgPenColor = pgdDraw->gcPenColor;			/* 線色 */

	GDSetPenColor( hDraw, pCaption->gcColor );

	/*** 各行の先頭文字ポインタをセットする ***/
	patInfo.pcChar = pString;/* 縦が少ないと表示できない */

	/*====================================================================*/
	/* 表示 */
	/*====================================================================*/
	/*** 縦位置調整 ***/
	switch( pCaption->ucVPosition ){
	case GCAPTION_POS_TOP:
		nY = 0;
		break;
	case GCAPTION_POS_CENTER:
		nY = (short)(( nYLen - nCharHeight ) / 2);
		break;
	case GCAPTION_POS_BOTTOM:
		nY = (short)(nYLen - nCharHeight);
		break;
	}
	
	/*** 横位置調整 ***/
	if( nStartPos == GCSCROLL_START_NOW ){
		nX = grPhysical.nXmin;
	}else{
		nX = (short)( grPhysical.nXmin + nXLen );
	}

	/* スクロール開始位置を考慮したスクロール量の算出 */
	nX = (short)( nX - (short)lScrollPos);

	/* 表示位置が、先頭文字分移動していたら、キャッシュ領域を更新する  */
	/* A: 先頭文字からスクロールしている部分(マイナス）:nX 
	   B: キャッシュの先頭文字までのOffset             :gcCacheMng->nOffsetWidth   
	   C: キャッシュの先頭文字の文字幅                 :gcCacheMng->pFontCacheList[gcCacheMng->nStartList].nWidth 
	   A+B+C <= 0 が成立する時に、現在の先頭文字は流れ終わっているため、キャッシュ領域を更新する */ 
	/* 部分キャッシュモードのときは、キャッシュ更新処理を行う */
	if( gcCacheMng->usCacheType == GCACHETEXT_MODE_DISP ) {
		/* キャッシュ先頭文字(複数)削除 */
		if(( nX + gcCacheMng->nOffsetWidth + gcCacheMng->pFontCacheList[gcCacheMng->nStartList].nWidth * nXScale ) < 0 ) {
			_GDDeletePrevCacheString( nX, nXScale, gcCacheMng);
		}
		/* キャッシュ文字取得判定 */
		if(( nX + gcCacheMng->nOffsetWidth + gcCacheMng->nCacheWidth ) < nXLen) {
			if( _GDCreateNextCacheString(hDraw, pString, nX, nXScale, nXLen, gcCacheMng) == FALSE ) {
				isCacheEmpty = TRUE;
			}
		}
	}

	GDMoveTo( hDraw, (short)(nX + gcCacheMng->nOffsetWidth), (short)(grPhysical.nYmin+nY) );

	/* GDDrawCharに渡すためのpatInfoの共通設定登録 */
	patInfo.nBpp =  gcCacheMng->nBpp;
	patInfo.nHeight = gcCacheMng->nHeight;

	nDrawPos = 0;
	/* キャッシュ領域を描画する */
	for( i = gcCacheMng->nStartList; i < (gcCacheMng->nStartList + gcCacheMng->nCacheCharNum); i++ ) {

		/* GDDrawCharに渡すためのpatInfoの登録 */
		patInfo.nWidth = gcCacheMng->pFontCacheList[i].nWidth;
		patInfo.nLeftMargin = gcCacheMng->pFontCacheList[i].nLeftMargin;
		patInfo.nRightMargin = gcCacheMng->pFontCacheList[i].nRightMargin;

		/* 描画領域内判定 */
		if( (( nX + nDrawPos + patInfo.nWidth * nXScale ) >= 0) || (( nX + nDrawPos ) < nXLen) ) {
			patInfo.pcPattern = gcCacheMng->pCache + gcCacheMng->pFontCacheList[i].usOffset;
			/* 1文字描画 */
			if( (nXScale == 1) && (nYScale == 1) ){
				GDDrawChar( hDraw, &patInfo );
			}else{
				GDDrawScaleChar( hDraw, &patInfo, nXScale, nYScale );
			}
		}
		nDrawPos = (short)(nDrawPos + patInfo.nWidth * nXScale);

	}

	if( isCacheEmpty == TRUE ) {
		/* キャッシュ描画ピクセル数の判定 */
		nDrawLength = (short)(nX + gcCacheMng->nOffsetWidth + gcCacheMng->nCacheWidth);

		patInfo.pcChar = gcCacheMng->pChkPos;

		/* キャッシュ領域 */
		while( nDrawLength < nXLen ) {

			/* Font情報のロード */
			if( gftFunctionTable.fpGPIGetFontPattern( pgdDraw->hFont, &patInfo ) ) {
				/* 1文字描画 */
				if( (nXScale == 1) && (nYScale == 1) ){
					GDDrawChar( hDraw, &patInfo );
				}else{
					GDDrawScaleChar( hDraw, &patInfo, nXScale, nYScale );
				}

				if( *patInfo.pcNextChar != 0 ) {
					/* 次文字用処理 */
					patInfo.pcChar = patInfo.pcNextChar;
					nDrawLength = (short)(nDrawLength + patInfo.nWidth * nXScale);
				} else {
					break;
				}

			} else {
				break;
			}
		}
	}

	/*********************/
	/* 元の値に戻す       */
	/* クリッピング */
	GDSetClipRect( hDraw, &grOrgClipRect );

	pgdDraw->gcPenColor = gcOrgPenColor;			/* 線色 */
}

/*
*
*   <history>:  0.00          インタフェース作成日
*				1.00			関数作成			
*
*	<summary>:	キャプション文字列描画
*
*	<parameter>:	(i) HGDRAW hDraw;			:	描画ハンドル
*					(i) GRect *pBounds;			:	矩形エリア
*					(i) GCaption *pCaption;		:	キャプション情報
*					(i) char *pString;			:	文字列
*
*	<return>:	キャッシュ取得結果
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
*					pStringがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値なし
*
*	<exception>:	メモリ確保の戻り値がNULLの場合:
*						メモリ確保異常(エラーコードGERROR_NO_MEM)
*						戻り値なし
*						すでに領域を確保しているものは開放する
*/
short _GDCreateNextCacheString( HGDRAW hDraw, GTCHAR *pString, long nX, short nXScale, short nClientWidth, GCacheTextManager *gcCacheMng)
{
	GFontPattern patInfo;
	GDraw *pgdDraw;
	short nPatternSize;
	GTCHAR *pChkPosChar;			/*元文字列のどこを調査しているか*/

	short nLastCharPos;
	short nResult = TRUE;

	if( pString == NULL ){
		return FALSE;
	}

	pgdDraw = (GDraw*)hDraw;
	if( pgdDraw->hFont == NULL ){
		return FALSE;
	}

	/**********************/
	/* 設定取得           */
	/**********************/
	/* 現在の最後の文字を取得 */
	nLastCharPos = (short)( gcCacheMng->nStartList + gcCacheMng->nCacheCharNum );
	pChkPosChar = gcCacheMng->pChkPos;

	/**********************/
	/* NextLoad文字の書込 */
	/**********************/
	for(;( *pChkPosChar ) && (( nX + gcCacheMng->nOffsetWidth + gcCacheMng->nCacheWidth ) < nClientWidth); ) {

		/* Fontデータ読み込み処理 */
		patInfo.pcChar = pChkPosChar;

		if( (*patInfo.pcChar == '\n') || (*patInfo.pcChar == '\r') ){
			if( gftFunctionTable.fpGPIGetFontPattern( pgdDraw->hFont, &patInfo ) ){
				pChkPosChar = patInfo.pcNextChar;
			}else{
				pChkPosChar++;
			}
			continue;
		}

		/* Font情報のロード */
		gftFunctionTable.fpGPIGetFontPattern( pgdDraw->hFont, &patInfo );

		/* Fontの情報バイト */
		nPatternSize = (short)((( patInfo.nWidth * patInfo.nBpp + 7 ) / 8) * patInfo.nHeight );

		/* キャッシュ最大サイズを越えた場合は、これ以上確保しない */
		if((gcCacheMng->usCacheUsed + nPatternSize) > gcCacheMng->usCacheSize ) {
			nResult = FALSE;
			break;
		}

		/* キャッシュ文字数を越えた場合は、これ以上確保しない */
		if(gcCacheMng->nCacheCharNum >= gcCacheMng->nListNum) {
			nResult = FALSE;
			break;
		}

		/**********************/
		/* Cacheデータ更新    */
		/**********************/
		/* Cache領域への書き込み */
		memcpy( (gcCacheMng->pCache + gcCacheMng->usCacheUsed), patInfo.pcPattern, nPatternSize * (sizeof(char))); 

		/* リンクの情報登録 */
		gcCacheMng->pFontCacheList[nLastCharPos].usOffset = gcCacheMng->usCacheUsed;
		gcCacheMng->pFontCacheList[nLastCharPos].nWidth = patInfo.nWidth;

		/******************/
		/* CacheMngの更新 */
		/******************/
		/* リストをインクリメントする */
		gcCacheMng->nCacheCharNum++;
		gcCacheMng->usCacheUsed = (unsigned short)(gcCacheMng->usCacheUsed + nPatternSize);
		gcCacheMng->nCacheWidth = (short)(gcCacheMng->nCacheWidth + patInfo.nWidth * nXScale);

		/* Next選択位置の設定 */
		pChkPosChar = patInfo.pcNextChar;

		nLastCharPos++;
	}
	gcCacheMng->pChkPos = pChkPosChar;

	return nResult;
}


/*
*
*   <history>:  0.00          インタフェース作成日
*				1.00			関数作成			
*
*	<summary>:	キャプション文字列描画
*
*	<parameter>:	(i) HGDRAW hDraw;			:	描画ハンドル
*					(i) GRect *pBounds;			:	矩形エリア
*					(i) GCaption *pCaption;		:	キャプション情報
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
*					pStringがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値なし
*
*	<exception>:	メモリ確保の戻り値がNULLの場合:
*						メモリ確保異常(エラーコードGERROR_NO_MEM)
*						戻り値なし
*						すでに領域を確保しているものは開放する
*/
void _GDDeletePrevCacheString( long nX, short nXScale, GCacheTextManager *gcCacheMng )
{
	short nPos;
	char *lAddress;
	char *lNextAddress;
	int nMoveSize;
	int nCacheSize;
	int i;
	
	short nLastCharPos;
	
	/* 先頭の不要な領域を全て削除する */
	while((nX + gcCacheMng->nOffsetWidth + gcCacheMng->pFontCacheList[gcCacheMng->nStartList].nWidth * nXScale) <= 0 ) {
		/* 現在の最後の文字を取得 */
		nLastCharPos = (short)( gcCacheMng->nStartList + gcCacheMng->nCacheCharNum );
		
		/* 先頭情報を取得 */
		nPos = gcCacheMng->nStartList;	/* 設定文字の先頭アドレス */
		
		/* それぞれのアドレスを取得する */
		lAddress = gcCacheMng->pCache + gcCacheMng->pFontCacheList[nPos].usOffset;		/* Cache先頭アドレス */
		lNextAddress = gcCacheMng->pCache + gcCacheMng->pFontCacheList[nPos+1].usOffset;/* Cache2文字目アドレス */
		nMoveSize = gcCacheMng->pFontCacheList[nPos+1].usOffset - gcCacheMng->pFontCacheList[nPos].usOffset;	/* 先頭から2文字までのアドレス長 */
		nCacheSize = gcCacheMng->usCacheUsed - gcCacheMng->pFontCacheList[nPos+1].usOffset;		/* 2文字から終端までのアドレス長 */
		
		/* キャッシュが不要(完全に画面外)の場合は処理を終了する */
		if(nCacheSize < 0) {
			break;
		}
		
		/**********************/
		/* 先頭位置変更       */
		/**********************/
		/* 先頭文字情報に該当する部分を更新する */
		if( gcCacheMng->nCacheCharNum > 0 ){
			gcCacheMng->nCacheCharNum--;
			gcCacheMng->nOffsetWidth = (short)( gcCacheMng->nOffsetWidth + ( gcCacheMng->pFontCacheList[nPos].nWidth * nXScale ) );
			gcCacheMng->nCacheWidth  = (short)( gcCacheMng->nCacheWidth - ( gcCacheMng->pFontCacheList[nPos].nWidth * nXScale ) );
		}
		
		/**********************/
		/* Cache移動          */
		/**********************/
		memcpy( lAddress, lNextAddress, nCacheSize * sizeof(char) );
		
		/**********************/
		/* リスト再構築       */
		/**********************/
		/* 各リストにあるアドレス位置情報を移動 */
		for(i = gcCacheMng->nStartList + 1; i < nLastCharPos; i++ ){
			gcCacheMng->pFontCacheList[i-1].nWidth = gcCacheMng->pFontCacheList[i].nWidth;
			gcCacheMng->pFontCacheList[i-1].usOffset = (unsigned short)(gcCacheMng->pFontCacheList[i].usOffset - nMoveSize);
		}
		
		/* 終端アドレス位置情報を移動 */
		gcCacheMng->usCacheUsed = (unsigned short)(gcCacheMng->usCacheUsed - nMoveSize);
	}
	
	return;
}


short _GDCalcCacheParameter( HGDRAW hDraw, GTCHAR *pString, short nDispWidth, GCacheTextManager *gcCacheMng, unsigned short *usCacheSize, short *nCacheStrLen )
{
	short nCharWidth;
	short nCharHeight;
	short nCharBpp;
	int nCharCacheSize;
	unsigned short nCacheSizeAll = 0;
	short nStrLen;

	GTCHAR szStdChar[2]={0};
	GFontPattern patInfo;
	GDraw *pgdDraw;
	pgdDraw = (GDraw*)hDraw;

	if( pgdDraw->hFont == NULL ){
		return FALSE;
	}

#ifndef _UNICODE
	szStdChar[0] = 'A';
#else
	szStdChar[0] = 0x0041u;
#endif

	switch( gcCacheMng->usCacheType ) {
		case GCACHETEXT_MODE_NONE:
			return TRUE;
		case GCACHETEXT_MODE_DISP:
			patInfo.pcChar = &(szStdChar[0]);
			if( gftFunctionTable.fpGPIGetFontPattern( pgdDraw->hFont, &patInfo ) ){
				/* 基準文字'A'の幅を取得 */
				nCharWidth = patInfo.nWidth;
				nCharHeight = patInfo.nHeight;
				nCharBpp = patInfo.nBpp;

				/* 'A'の幅から、キャッシュ幅内に表示可能な'A'の文字数＋１を算出 */
				nStrLen = (short)(nDispWidth / nCharWidth + 2);
				*nCacheStrLen = (short)nStrLen;

				/* キャッシュ領域を算出 */
				*usCacheSize = (unsigned short)(( ( (nCharWidth * nCharBpp) + 7 ) >> 3) * nCharHeight * nStrLen);
			} else {
				return FALSE;
			}
			break;
			
		case GCACHETEXT_MODE_ALL:
			/* 全文字キャッシュする場合 */
			nStrLen = 0;

			/* NULLになるまでループ */
			while( *pString ){
				patInfo.pcChar = pString;
		
				if( (*patInfo.pcChar == '\n') || (*patInfo.pcChar == '\r') ){
					if( gftFunctionTable.fpGPIGetFontPattern( pgdDraw->hFont, &patInfo ) ){
						pString = patInfo.pcNextChar;
					}else{
						pString++;
					}
					continue;
				}
				if( gftFunctionTable.fpGPIGetFontPattern( pgdDraw->hFont, &patInfo ) ){
					/* 幅を加える */
					nCharWidth = patInfo.nWidth;
					nCharHeight = patInfo.nHeight;
					nCharBpp = patInfo.nBpp;

					nStrLen++;

					nCharCacheSize = (int)(((nCharWidth * nCharBpp) + 7 ) >> 3) * nCharHeight * nStrLen;
					nCacheSizeAll = (unsigned short)(nCacheSizeAll + nCharCacheSize);

					/* 次のポインタへ移動 */
					pString = patInfo.pcNextChar;
				}else{
					/* 一応次のポインタへ移動 */
					pString++;
				}
			}

			*nCacheStrLen = nStrLen;
			*usCacheSize = nCacheSizeAll;
			break;
		default:
			break;
	}

	return TRUE;
}
