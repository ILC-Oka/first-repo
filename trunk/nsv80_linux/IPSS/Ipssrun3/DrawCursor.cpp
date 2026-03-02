// ============================================================================
// @(h) DrawCursor.cpp		NS_Ver5.0	( 2003.05.19 T.Shimizu )

// ============================================================================
// @(s) カーソル位置を示す直線を描画する
//  

// ============================================================================
/**
 * @file DrawCursor.cpp
 * 文字列入力中のカーソル位置を示す直線を描画する\n
 *
*/

// ============================================================================



#include "IPSSCommonInclude.h"
#include "gs.h"
#include "extfont.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

//////////////////////////////////////////////////////////////////////////////
/**
 * PNLGetFontLen\n
 *   指定された文字列の長さをドット数で返す\n
 *
 * @param	IPSS_CAPTION	*pCaption
 *					I:銘板情報
 * @param	TCHAR*			szString
 *					I:入力中文字列
 *
 * @return short	文字情報から取得する１文字の長さ（ドット数）\n
 *					パラメータ異常の場合は0\n
 *
 * @see \n
 * @todo 1.	2007.05.08 [NSV700]きれいなフォント対応 描画する文字列を渡す \n
 * @todo 2.	2007.06.16 全角の場合にはカーソルがずれるのでフォントの長さを半分にする。\n
 */
short PNLGetFontLen( void* pHandle, IPSS_CAPTION* pCaption, TCHAR* szString )
{
		/* パラメータチェック */
	if( !pCaption || !pHandle || !szString ){
		return( 0 );
	}

	short nFontWide = 0;
	short XSize = 0;
	char  cWork[1024] = {0};
	BOOL nEmSize = FALSE;	// 全角ならTRUE
	PPANEL_RUN_GLOBAL pprgGlobal = ( ( PPANEL_USER_DLL )( pHandle ) )->getprgGlobal();

	error_code ErrorNo = 0;
	UNIFONT Font = IPSSGetFontHandle( pCaption->font.szFontName );
	
	u_int32 Attlib = 0;
	get_uc_font_size( pCaption->font.nFontPoint, pCaption->font.wFontStyle, Font, Attlib );
	size_t nLen = 1;
	GFX_DIMEN string_width = 0;
	GFX_DIMEN string_height = 0;
	_TCHAR szText[10] = {0};
	

	// 2007.07.10 スケーラブルフォントのみ表示する文字列の幅を計算し取得する。
	// （スケーラブルフォントは他の文字と違って1文字1文字で微妙に幅が違うため。)
	if( ext_txt_get_unifont_type( Font ) == EXT_TXT_GUT_ARPHIC_MOBILE ){
		szText[0] = szString[0];
	}else{
		szText[0] = 0x20;
	}

	/* これから描画する１文字の幅を求める */
	szText[1] = '\0';
	if( _tcslen( szText ) == 0 ){
		szText[0] = 0x30;	// 仮に
	}
	
	// todo 2. 全角文字か半角文字かどうかチェックする。
	nEmSize = IPSSCheckEmSize( pHandle, szText[0] );
	
	// 1文字の幅を取得
	ErrorNo = ext_txt_get_string_boundingbox( szText, &nLen, NULL, Attlib, Font, 
										&string_width, &string_height, NULL );
	if( ErrorNo ){
		nFontWide = 0;
	}else{
		// todo 2. 全角の場合長さを半分にする
		if( nEmSize ){
			nFontWide = string_width/2;
		}else{
			nFontWide = string_width;
		}
	}		
	return( nFontWide );
}

//////////////////////////////////////////////////////////////////////////////
/**
 * IPSSDrawCursorの説明\n
 *   指定された銘板情報からサイズを算出してカーソル表示位置を算出する\n
 *   現在入力中の文字列からカーソル位置の文字を取得してカーソルの長さを\n
 *   算出する。\n
 *   カーソル表示位置にXOR色で直線を表示する。
 *
 * @param	void	*pHandle\n
 *					I:部品ハンドル
 * @param	AGSWINDOW_SYS	*agsGS\n
 *					I:GENIFA描画ハンドル
 * @param	TCHAR	*szInput
 *					I:入力中文字列
 * @param	IPSS_CAPTION	*pCaption
 *					I:銘板情報
 * @param	RECT	*rInside
 *					I:描画矩形
 * @param	short	nAsta
 *					I:エコーバック設定
 *
 * @return short -1 : パラメータ異常 \n
 *			      0 : 描画不要 \n
 *			      1 : 描画実行 \n
 *
 * @see \n
 * @todo 1.	2007.05.08	[NSV700] きれいなフォント対応 描画する文字列を渡して幅を取得する。\n
 * @todo 2.	2007.07.12	[APT06-081] キリル文字の動作がおかしい。カーソルの描画位置をライブラリからの幅取得に変更。\n 
 */
short IPSSDrawCursor(
	void				*pHandle,
	AGSWINDOW_SYS		*agsGS,
	TCHAR				*szInput,
	IPSS_CAPTION		*pCaption,
	RECT				rInside,
	short				nAsta)
{
	PPANEL_RUN_WINDOW pprwGlobal;
	short	nFontLen;
	short	nCur1,nCur2;
	char	cWork[1024];
	WCHAR	szWork[1024];
	WORD	wCurPos;

	/* パラメータチェック */
	if( (pHandle==NULL) || (agsGS==NULL) || (szInput==NULL) || (pCaption==NULL) ){
		return( -1 );
	}

	/* カーソルの位置を取得 */
	pprwGlobal = ((PANEL_USER_DLL*)pHandle)->getprwGlobal();
	wCurPos = pprwGlobal->getcursorpos();

#ifndef UNICODE
	/* Win9x系で[*]ｴｺｰﾊﾞｯｸ時はｶｰｿﾙ位置を全角/半角無視で求め直す */
	if( nAsta ){
		strcpy( cWork, pprwGlobal->getinput() );
		cWork[wCurPos] = 0x00;
		MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED,cWork,-1,szWork,1024);
		wCurPos = wcslen( szWork );
	}
#endif

	/* カーソルを描画する位置を算出する */
	if( wCurPos > 256 ){
		return( -1 );
	}
	// todo 1. 描画する文字列を渡す
	// 2007.07.10 初回表示はー1しない。
	if( wCurPos == 0 ){
		nFontLen = PNLGetFontLen( pHandle, pCaption, &szInput[wCurPos] );	
	}else{
		nFontLen = PNLGetFontLen( pHandle, pCaption, &szInput[wCurPos - 1] );
	}
	
	if( nFontLen == 0 ){
		return( -1 );
	}

	/* カーソルを表示する先頭側の文字位置を求める */
#ifdef UNICODE
	wcscpy( szWork, szInput );
	szWork[wCurPos] = 0x00;
	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK,(WCHAR*)szWork, -1,
						cWork, sizeof(cWork),NULL, NULL);
#else
	strcpy( cWork, szInput );
	cWork[wCurPos] = 0x00;
#endif
	nCur1 = (short)strlen( cWork );

	/* カーソルを表示する文字幅を求める */
#ifdef UNICODE
	wcscpy( szWork, &szInput[wCurPos] );
#else
	strcpy( cWork, &szInput[wCurPos] );
	MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED,cWork,-1,szWork,1024);
#endif
	szWork[1] = 0x00;
	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK,(WCHAR*)szWork, -1,
						cWork, sizeof(cWork),NULL, NULL);
	nCur2 = (short)strlen( cWork );

	/* カーソルの先頭と最後のオフセット座標を求める */
	/* カーソルの先頭と最後のオフセット座標を求める */
	// スケーラブルフォントはライブラリから幅を求める
	short nStrLen = 0;
	short nStrCurLen = 0;
	TCHAR szInputTemp[1024] = {0};
	_tcscpy( szInputTemp, szInput );
	
	// todo 2.	2007.07.12	[APT06-081] カーソル描画位置の計算変更
	if( nCur2 == 0 ){				/* 文字列の後 */
		nStrLen = IPSSGetStringWidth( pHandle, pCaption, szInput );
		nStrCurLen = IPSSGetStringWidth( pHandle, pCaption, &szInput[wCurPos] );
		nCur2 = nStrLen + nFontLen + 1;
		nCur1 = nStrLen + 1;
	}else{
		szInputTemp[wCurPos] = NULL;
		// カーソルの引き始めの位置までの文字列を求める。
		nStrLen = IPSSGetStringWidth( pHandle, pCaption, szInputTemp );
		nStrCurLen = IPSSGetStringWidth( pHandle, pCaption, szWork );
		nCur2 = nStrLen + nStrCurLen + 1;
		nCur1 = nStrLen + 1;
	}

	/* XORで直線を引いてカーソルとする */
	rInside.left   += 1;	/* 補正 */
	rInside.bottom -= 1;	/* 補正 */

	if( rInside.left+nCur1 > rInside.right ){
		return( 0 );	/* はみ出すので描画不要 */
	}
	if( rInside.left+nCur2 > rInside.right ){
		nCur2 = (short)(rInside.right - rInside.left);
	}

	drawing_mode(agsGS, agsXOR);
	pen_color(agsGS,0xFF);
	move_to( agsGS, (short)rInside.left+nCur1, (short)rInside.bottom );
	line_to( agsGS, (short)rInside.left+nCur2, (short)rInside.bottom );
	/* 長い場合はカーソルを太線にする */
	if( nFontLen >= 16 ){
		move_to( agsGS, (short)rInside.left+nCur1, (short)rInside.bottom-1 );
		line_to( agsGS, (short)rInside.left+nCur2, (short)rInside.bottom-1 );
	}
	drawing_mode(agsGS, agsREP);

	return( 1 );
}

