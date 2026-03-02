#include <genifa.h>
#include <gprivate.h>

extern GPIFunctionTable gftFunctionTable;

/*
*
*   <histroy>:  0.00          インタフェース作成	
*
*	<summary>:	指定文字の横幅取得
*
*	<parameter>:	(i) HGDRAW　hDraw			:描画ハンドル
*					(i) short	nCharCode 		:文字コード
*
*	<return>:	文字の横幅
*
*	<description>:	指定した文字の横幅を現在のフォント設定で取得する。
*
*	<exception>:	hDrawがNULLの場合:
*						描画ハンドル引数異常(エラーコードGERROR_BAD_DRAW_HANDLE)
*						戻り値:0
*/
short	GDGetCharWidth( HGDRAW hDraw, short nCharCode )
{
	GFontPattern sizeInfo;
	GDraw *pgdDraw;
	/* char cChar[10]; */
	GTCHAR cChar[10];

#ifdef CHECK_DRAW_HANDLE
	if (hDraw == NULL) {
		int nCondition = 1;
		GABORTERROR (nCondition, GERROR_BAD_DRAW_HANDLE);
		GDSetError (hDraw, GERROR_BAD_DRAW_HANDLE);
/* 		return 0;	2006.02.10 デバッグオプション時の処理ルート変更を禁止 */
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

	*((short*)cChar) = nCharCode;
	sizeInfo.pcChar = cChar;

	/* if( GPIGetFontPattern( pgdDraw->hFont, &patInfo ) ){ */
/* 2004.08.21> Y.Kumano */
/* 	if( gftFunctionTable.fpGPIGetFontPattern( pgdDraw->hFont, &sizeInfo ) ){ */
	if( gftFunctionTable.fpGPIGetFontSizeInfo( pgdDraw->hFont, &sizeInfo ) ){
/* 2004.08.21< Y.Kumano */

/* 2004.09.07> プロポーショナル対応 */
	/* 	return sizeInfo.nWidth; */
	return (short)(sizeInfo.nWidth - sizeInfo.nLeftMargin - sizeInfo.nRightMargin);
/* 2004.09.07< プロポーショナル対応 */

	}
	return 0;
}
