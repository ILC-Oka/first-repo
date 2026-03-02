#include <genifa.h>
#include <gprivate.h>

extern GPIFunctionTable gftFunctionTable;

/*
*
*   <histroy>:  0.00         インタフェース作成	
*
*	<summary>:	指定文字列の横幅取得
*
*	<parameter>:	(i) HGDRAW　hDraw			:描画ハンドル
*					(i) char	*pszString		:文字列
*
*	<return>:	文字列の横幅
*
*	<description>:	pszStringで指定する文字列の横幅を取得する。
*
*	<exception>:	hDrawがNULLの場合:
*						描画ハンドル引数異常(エラーコードGERROR_BAD_DRAW_HANDLE)
*						戻り値:0
*					pszStringがNULLの場合:
*						ポインタ引数異常(エラーコードGERROR_BAD_PARAMETER)
*						戻り値:0
*/
/* short	GDGetStringWidth( HGDRAW hDraw, char *pszString ) */
short	GDGetStringWidth( HGDRAW hDraw, GTCHAR *pszString )
{
	short nWidth;
	GFontPattern sizeInfo;
	GDraw *pgdDraw;

#ifdef CHECK_DRAW_HANDLE
	if (hDraw == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_DRAW_HANDLE);
		GDSetError (hDraw, GERROR_BAD_DRAW_HANDLE);
/* 		return(0);	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pszString == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetError (hDraw, GERROR_BAD_PARAMETER);
/* 		return(0);	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_GPI_FUNCTION
	if( gftFunctionTable.fpGPIGetFontSizeInfo == NULL ){
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_GPI_FUNCTION );
		GDSetError (hDraw, GERROR_BAD_GPI_FUNCTION );
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	pgdDraw = (GDraw*)hDraw;

	nWidth = 0;
	/* NULLになるまでループ */
	while( *pszString ){
		sizeInfo.pcChar = pszString;

		if( *sizeInfo.pcChar == '\n' ){
/* 2004.08.21> Y.Kumano */
/* 			if( gftFunctionTable.fpGPIGetFontPattern( pgdDraw->hFont, &sizeInfo ) ){ */
			if( gftFunctionTable.fpGPIGetFontSizeInfo( pgdDraw->hFont, &sizeInfo ) ){
/* 2004.08.21< Y.Kumano */
				pszString = sizeInfo.pcNextChar;
			}else{
				pszString++;
			}
			continue;
		}
		/* if( GPIGetFontPattern( pgdDraw->hFont, &patInfo ) ){ */
/* 2004.08.21> Y.Kumano */
/* 		if( gftFunctionTable.fpGPIGetFontPattern( pgdDraw->hFont, &sizeInfo ) ){ */
		if( gftFunctionTable.fpGPIGetFontSizeInfo( pgdDraw->hFont, &sizeInfo ) ){
/* 2004.08.21< Y.Kumano */

/* 2004.09.07> プロポーショナル対応 */
			/* 幅を加える */
			/* nWidth = (short)(nWidth + sizeInfo.nWidth); */
			nWidth = (short)(nWidth + sizeInfo.nWidth - sizeInfo.nLeftMargin - sizeInfo.nRightMargin);
/* 2004.09.07< プロポーショナル対応 */
			
			/* 次のポインタへ移動 */
			pszString = sizeInfo.pcNextChar;
		}else{
			/* 一応次のポインタへ移動 */
			pszString++;
		}
	}
	return nWidth;
}

GPoint 	GDGetStringSize( HGDRAW hDraw, GTCHAR *pszString )
{
	short nHeight,nWidth;
	GFontPattern sizeInfo;
	GDraw *pgdDraw;
	GPoint pt={0};

#ifdef CHECK_DRAW_HANDLE
	if (hDraw == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_DRAW_HANDLE);
		GDSetError (hDraw, GERROR_BAD_DRAW_HANDLE);
/* 		return(pt);	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_PARAMETER
	if (pszString == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_PARAMETER);
		GDSetError (hDraw, GERROR_BAD_PARAMETER);
/* 		return(pt);	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
#ifdef CHECK_GPI_FUNCTION
	if( gftFunctionTable.fpGPIGetFontSizeInfo == NULL ){
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_GPI_FUNCTION );
		GDSetError (hDraw, GERROR_BAD_GPI_FUNCTION );
/* 		return pt;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
	}
#endif
	pgdDraw = (GDraw*)hDraw;

	nWidth = 0;
	nHeight = GDGetCharHeight( hDraw, 'A' );
	pt.nY = (short)(pt.nY + nHeight);
	/* NULLになるまでループ */
	while( *pszString ){
		sizeInfo.pcChar = pszString;

		/* if( GPIGetFontPattern( pgdDraw->hFont, &patInfo ) ){ */
		if( *sizeInfo.pcChar == '\n' ){
			if( pt.nX < nWidth ){
				pt.nX = nWidth;
			}
			pt.nY = (short)(pt.nY + nHeight);
			nWidth = 0;
/* 2004.08.21> Y.Kumano */
/* 			if( gftFunctionTable.fpGPIGetFontPattern( pgdDraw->hFont, &sizeInfo ) ){ */
			if( gftFunctionTable.fpGPIGetFontSizeInfo( pgdDraw->hFont, &sizeInfo ) ){
/* 2004.08.21< Y.Kumano */
				pszString = sizeInfo.pcNextChar;
			}else{
				pszString++;
			}
			continue;
		}
/* 2004.08.21> Y.Kumano */
/* 		if( gftFunctionTable.fpGPIGetFontPattern( pgdDraw->hFont, &sizeInfo ) ){ */
		if( gftFunctionTable.fpGPIGetFontSizeInfo( pgdDraw->hFont, &sizeInfo ) ){
/* 2004.08.21< Y.Kumano */

/* 2004.09.07> プロポーショナル対応 */
			/* 幅を加える */
			/* nWidth = (short)(nWidth + sizeInfo.nWidth); */
			nWidth = (short)(nWidth + sizeInfo.nWidth - sizeInfo.nLeftMargin - sizeInfo.nRightMargin);
/* 2004.09.07< プロポーショナル対応 */
			
			/* 次のポインタへ移動 */
			pszString = sizeInfo.pcNextChar;
		}else{
			/* 一応次のポインタへ移動 */
			pszString++;
		}
	}
	if( pt.nX < nWidth ){
		pt.nX = nWidth;
	}
	return pt;
}
