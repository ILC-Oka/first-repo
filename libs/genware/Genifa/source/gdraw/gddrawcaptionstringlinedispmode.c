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
*					矩形領域の枠幅を超えた文字は折り返して表示される。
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
*					todo 1 2011/5/18 スタティックテキストの上にウインドウを表示した時の描画不具合を修正
*/
void	GDDrawCaptionStringLineDispMode( HGDRAW hDraw, GRect *pBounds, GCaption *pCaption, GTCHAR *pString )
{
	typedef struct _strinfo {
		GTCHAR *p;
		int column;			/* 横文字数 */
		int width;			/* 横ピクセル数 */
	} StrInfo;

	short i;
	int j = 0;
	short nX=0;				/*表示位置*/
	short nY=0;				/*表示位置*/

	short nXLen;			/*矩形ＸＹ長さ*/
	short nYLen;			/*矩形ＸＹ長さ*/

	short nCharHeight;
	short nMaxLine;			/*最大表示可能行数*/
	StrInfo *pStrInf;		/*各行表示文字列先頭ポインタ*/

	short nDispLine;		/*表示行数*/
	/* 以下各行の */
	short nStringWidth;		/*文字列の幅*/
	short nTmpStringWidth;	/*文字列の幅比較用 */
	short nDispColumn;		/*文字数*/
	GTCHAR *pChkPos;		/*元文字列のどこを調査しているか*/
	GTCHAR *pPastChkPos;	/*前回　元文字列のどこを調査していたか*/
	GPoint pt;

	GFontPattern patInfo;
	GFontPattern sizeInfo;
	/*********************/
	/* 元の値を保存       */
	GRect grOrgClipRect;			/* クリッピング矩形 */
	GColor gcOrgPenColor;			/* 線色 */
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

		if( (pChkPos[0]=='\r' && pChkPos[1]=='\n') || (pChkPos[0]=='\n') ){
			/* 改行 */
			pStrInf[nDispLine].column = nDispColumn;
			pStrInf[nDispLine].width = nStringWidth;
			pStrInf[nDispLine].p = pPastChkPos;

			if( pChkPos[0]=='\n' ){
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
				/* 文字列幅を取得 */
				nTmpStringWidth = (short)(nStringWidth 
								+ ((sizeInfo.nWidth 
								  - sizeInfo.nLeftMargin 
								  - sizeInfo.nRightMargin) * nXScale));	/*文字列長*/

				if( nTmpStringWidth > nXLen ){
					/* 折り返しを行う */
					pStrInf[nDispLine].column = nDispColumn;
					pStrInf[nDispLine].width = nStringWidth;
					pStrInf[nDispLine].p = pPastChkPos;

					pChkPos = sizeInfo.pcChar;
					pPastChkPos = pChkPos;

					nDispColumn = 0;
					nStringWidth = 0;
					nDispLine++;
				}else{
					/* 折り返しをしない場合は次の文字へ進む */
					pChkPos = sizeInfo.pcNextChar;
					nDispColumn++;
					nStringWidth = nTmpStringWidth;
				}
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
			/* nY = (short)(( nYLen - nDispLine * nCharHeight ) / 2); */
			nY = (short)(( nYLen - ( nDispLine * nCharHeight + ( usTextLeading * ( nDispLine - 1) ) ) ) / 2);
			break;
		case GCAPTION_POS_BOTTOM:
/*			y = r->bottom-r->top+1 - row * nYPoint;*/
			/*  行間ピッチ処理追加 */
			/*  nY = (short)(nYLen - nDispLine * nCharHeight); */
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
		
		/*todo1 >>*/
		/*複数行も文字列描画で描く*/
		if (pgvVram->tFunctionTable.fpGPIDrawString != NULL && nXScale == 1 &&	nYScale == 1) {
			/*1行分のﾃﾞｰﾀを取得*/
			GTCHAR		szStrBuff[1024] = {0};
			short		sCol = pStrInf[i].column;
			if ((sizeof(szStrBuff)/(sizeof(szStrBuff[0]))) <= sCol) {
				sCol = (sizeof(szStrBuff)/(sizeof(szStrBuff[0]))) - 1;
			}
			_gtsncpy(szStrBuff, pStrInf[i].p, sCol);

			pt = pgdDraw->gptPenPosition;
			GPTMapToScreenPoint( hDraw, &pt );
			
			/*@todo1>>*/
			/*クリッピング処理を追加*/
			nCharX = pt.nX;
			nCharY = pt.nY;
			nCharWidth = (short)pStrInf[i].width;
			GRSetRect(&grCharRect, nCharX, nCharY, (short)(nCharX + nCharWidth * nXScale), (short)(nCharY + nCharHeight * nYScale));
			if (GRInceptRect(&grCharRect, &pgdDraw->grClipRect, &grTmp)) {
				pgvVram->tFunctionTable.fpGPIDrawString( hDraw, szStrBuff, pt.nX, pt.nY, &grTmp );
			}
		}else{
			patInfo.pcChar = pStrInf[i].p;
			for( j=0; j<pStrInf[i].column; j++ ){
				if( gftFunctionTable.fpGPIGetFontPattern( pgdDraw->hFont, &patInfo ) ){
					if( nXScale == 1 && nYScale == 1 ){
						GDDrawChar( hDraw, &patInfo );
					}else{
						GDDrawScaleChar( hDraw, &patInfo, nXScale, nYScale );
					}
					patInfo.pcChar = patInfo.pcNextChar;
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
