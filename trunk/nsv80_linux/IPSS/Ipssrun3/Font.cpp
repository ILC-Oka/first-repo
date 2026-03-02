// @(h) Font.cpp		NS_Ver5.01	( 2004.05.06 T.Shimizu )

// ============================================================================
// @(s) フォント情報を取得する
//  
#include "IPSSCommonInclude.h"

#include "gs.h"
#include "font.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif
// 2007.06.26 前に描画した文字
// スケーラブルゴシックの場合、空白が来ると幅がかなり小さく計算されてしまい
// 流れ文字の長さが一定しない。そのため前に表示した文字を持っておき空白および、文字がない場合に
// 保持しておいた文字を使用して幅を取得する。
static TCHAR cPreChar = _T('\0');

/// システム言語取得用
extern COMMON_DATA *wincmn;

// �x�N�^�t�H���g�Ή� �t�H���g���Ƃ���ɑΉ�����ID
// �����̃t�H���g�̕��т͕ς��Ȃ����ƁI�I�i�}���`�R���e���c�Ńt�H���g�����܂��擾�ł��Ȃ��Ȃ�j
const FONT_INDEX font_index[] =
{
	{("Rough"),	NS_FONT_ROUGH},
	{("Standard"), NS_FONT_STANDARD},
	{("Fine"),		NS_FONT_FINE},
	{("ARP_MB_GOTHIC"),FONT_ARP_MB_GOTHIC},
	{("OMR_COOL_7SEG"),FONT_OMR_COOL_7SEG},
	{("NUMERAL_GOTHIC"),FONT_OMR_NUM_GOTHIC},		// 2007.07.03 [NSV700] �S�V�b�N�����ǉ�
};

/////////////////////////////////////////////
/**
 * IPSSGetFontWidthForFlowStringの説明\n
 * 半角１文字分の文字幅を取得する
 * （ラスタフォント以外は高さの半分とする）
 * @param void *pHandle \n
 *						I:部品ハンドル
 * @param IPSS_CAPTION 	*pCaption \n
 *						I:フォント情報
 * @param TCHAR* szString \n
 *						I:描画文字 \n
 * @return int : 文字幅（ドット単位）\n
 * @see なし
 * @todo 1.	2007.05.08 きれいなフォント対応 7セグ、スケーラブルフォントにも対応 \n
*/
int WINAPI IPSSGetFontWidthForFlowString( void* pHandle, IPSS_CAPTION* pCaption, TCHAR* szString )
{
	if( pHandle == NULL || pCaption == NULL || szString == NULL ){
		return 0;
	}

	error_code ErrorNo = 0;
	UNIFONT Font = IPSSGetFontHandle( pCaption->font.szFontName );
	BOOL nEmSize = FALSE;
	TCHAR szText[1025] = {0};
	_tcscpy( szText, szString );

	// todo 1. スケーラブルフォントは文字ごとに幅･高さが違う
	if( ext_txt_get_unifont_type( Font ) == EXT_TXT_GUT_ARPHIC_MOBILE ){
		// 文字がない場合には
		if( _tcslen( szText ) == 0 || szText[0] == 0x20 ){
			szText[0] = cPreChar;	
		}
		szText[1] = '\0';
		if( szText[0] != 0x20 ){
			cPreChar = szText[0];
		}
		// todo 1. 全角文字か半角文字かどうかチェックする。
		nEmSize = IPSSCheckEmSize( pHandle, szText[0] );	
	}else{
		// スケーラブルフォント以外は空白で半角幅を取得し描画
		szText[0] = 0x20;
		szText[1] = '\0';
	}

	//==============================================================
	//  [NSV3 Porting] : Font attributes
	//==============================================================
	u_int32 Attlib = 0;
	get_uc_font_size( pCaption->font.nFontPoint, pCaption->font.wFontStyle, Font, Attlib );		//[NSV3 Porting]
	size_t nLen = 1;
	GFX_DIMEN string_width = 0;
	GFX_DIMEN string_height = 0;
	
	// 1文字の幅取得
	ErrorNo = ext_txt_get_string_boundingbox( szText, &nLen, NULL, Attlib, Font,
										&string_width, &string_height, NULL);

	if( ErrorNo ){
		return  pCaption->font.nFontPoint;
	}else{
		// todo 1. 全角の場合長さを半分にする
		if( nEmSize ){
			return string_width/2;
		}else{
			return string_width;
		}
	}
	return 0;
}

		
#ifdef _LINUX
//////////////////////////////////////////////////////////////////
/**
* IPSSGetFontHandleの説明 \n
* 指定されたフォントのハンドルを取得する
* 
* @param	 TCHAR*	szFontName		
*						I:フォント名称\n
* @return	int		フォントのID\n
*
* @see		IPSSDrawCaptionEx2()
*
* @note.	2007.03.23 [NSV700]きれいなフォント対応 新規作成 \n
*/
UNIFONT IPSSGetFontHandle( TCHAR* szFontName )
{
	char	szFontNameOrg[256] = {0};
#ifdef _UNICODE
	WideCharToMultiByte( CP_ACP, WC_COMPOSITECHECK, (WCHAR*)szFontName, -1, szFontNameOrg, 256, NULL, NULL );
#else
	strcpy( szFontNameOrg, szFontName );	
#endif
	size_t i = 0;
	// フォントに応じたハンドルを返す
	for( i = 0; i < sizeof( font_index ) / sizeof( FONT_INDEX ); i++ ){
		if( strcmp( szFontNameOrg, font_index[i].szFontName ) == 0 ){
			//===============================================================
			//[NSV3 Porting]:: Font changes
			//===============================================================
			int mode = font_index[i].cIndex;		//[NSV3 Porting]: font index changes
			return create_unicode_font( mode );
//			return create_unicode_font( NS_FONT_STANDARD );			//[NSV3 Porting]: changes for standard change (temperary change)
		}
	}

	return create_unicode_font( NS_FONT_STANDARD );
}


//////////////////////////////////////////////////////////////////////////////
/**
* IPSSGetFontHeightの説明\n
* 表示するフォントの1文字の高さを取得する。\n
*
* @param void			*pHandle	I:部品ハンドル	\n
* @param IPSS_CAPTION*	pCaption	I:文字属性情報	\n
* @param TCHAR* 		szString	I:描画文字列	\n
*						
* @return	int	TRUEのみ
*
* @see 
*
* @todo 1.	2007.04.07 きれいなフォントの高さを取得できるように変更 \n
*
*/
int WINAPI IPSSGetFontHeight( void* pHandle, IPSS_CAPTION* pCaption, TCHAR* szString )
{
/* XXX */
	PPANEL_RUN_GLOBAL pprgGlobal = ((PANEL_USER_DLL*)pHandle)->getprgGlobal();
#ifdef _LINUX
	TCHAR	cFontNam[16];
	error_code ErrorNo = 0;
#endif /*OS9000*/
	ASSERT(pCaption != NULL);
	UNIFONT Font = IPSSGetFontHandle( pCaption->font.szFontName );
	//===============================================================
	//[NSV3 Porting]:: Font changes
	//===============================================================
		u_int32 Attlib = 0;
		get_uc_font_size( pCaption->font.nFontPoint, pCaption->font.wFontStyle, Font, Attlib );		//[NSV3 Porting]: Font Changes
		size_t nLen = 1;
		GFX_DIMEN string_width = 0;
		GFX_DIMEN string_height = 0;
		_TCHAR szText[10] = {0};
		// スケーラブルフォントは描画する文字列の長さを直接計算する。
		if( ext_txt_get_unifont_type( Font ) == EXT_TXT_GUT_ARPHIC_MOBILE ){
			szText[0] = szString[0];
		}else{
			// 空白を描画して取得する
			szText[0] = 0x20;
		}
		// 1文字の高さ取得
		ErrorNo = ext_txt_get_string_boundingbox( szText, &nLen, NULL, Attlib, Font,
											&string_width, &string_height, NULL);
		if( ErrorNo ){
			return  pCaption->font.nFontPoint;
		}else{
			return string_height;	
		}
}

	
//////////////////////////////////////////////////////////////////////////////
/**
* IPSSGetFontWidthの説明\n
* 表示するフォントの1文字の幅を取得する。
*
* @param void			*pHandle	I:部品ハンドル \n
* @param IPSS_CAPTION*	pCaption	I:文字属性情報 \n
* @param TCHAR*			szString	I:描画文字列 \n
*
* @return	int	TRUEのみ
* @see 
*
* @todo 1.	2007.04.07 きれいなフォントの高さを取得できるように変更 および引数追加\n
*
*/

int WINAPI IPSSGetFontWidth( void* pHandle, IPSS_CAPTION* pCaption, TCHAR* szString )
{
/* XXX */
	PPANEL_RUN_GLOBAL pprgGlobal = ((PANEL_USER_DLL*)pHandle)->getprgGlobal();
#ifdef _LINUX
	TCHAR	cFontNam[16];
#endif /*OS9000*/
	ASSERT(pCaption != NULL);
	error_code ErrorNo = 0;
	UNIFONT Font = IPSSGetFontHandle( pCaption->font.szFontName );
	//===============================================================
	//[NSV3 Porting]:: Font changes
	//===============================================================
	u_int32 Attlib = 0;
	get_uc_font_size( pCaption->font.nFontPoint, pCaption->font.wFontStyle, Font, Attlib );		//[NSV3 Porting]: Font changes
	size_t nLen = 1;
	GFX_DIMEN string_width = 0;
	GFX_DIMEN string_height = 0;
	TCHAR szText[10] = {0};
	TCHAR szTextNULL[10] = {0};
	TCHAR szTextSpace[10] = {0x20};
	szText[0] = szString[0];

	// 文字列がない場合空白の幅を取得しておく
	if( _tcscmp( szText, szTextNULL ) == 0 ){
		_tcscpy( szText, szTextSpace );
	}
	ErrorNo = ext_txt_get_string_boundingbox( szText, &nLen, NULL, Attlib, Font,
										&string_width, &string_height, NULL);
	if( ErrorNo ){
		return  pCaption->font.nFontPoint;
	}else{
		return string_width;
	}
}

/////////////////////////////////////////////////////////////////	
/**
 * IPSSGetStringWidth \n
 * 描画する文字列の幅を取得します。 \n
 *
 * @param	void*	pHandle \n
 *				I : IPPIハンドル \n
 * @param	IPSS_CAPTION*	pCaption \n
 *				I : 文字属性 \n
 * @param	TCHAR*	szString \n
 *				I : 長さを計算する文字列 \n
 *
 * @see		CNTSetupContents()
 * @return	int		指定した文字列の長さ（ドット数）\n
 *
 * @note	[NSV700] 2007.07.03 マルチコンテンツに使用（汎用関数として作成） \n
 *
 */
unsigned int WINAPI IPSSGetStringWidth( void* pHandle, IPSS_CAPTION* pCaption, TCHAR* szString )
{
	PPANEL_RUN_GLOBAL pprgGlobal = ((PANEL_USER_DLL*)pHandle)->getprgGlobal();

	/* パラメータチェック */
	if( !pCaption || !szString || !pHandle ){
		return 0;
	}
	
	ASSERT(pCaption != NULL);
	error_code ErrorNo = 0;
	UNIFONT Font = IPSSGetFontHandle( pCaption->font.szFontName );

	u_int32 Attlib = 0;
	get_uc_font_size( pCaption->font.nFontPoint, pCaption->font.wFontStyle, Font, Attlib );		
	size_t nLen = _tcslen( szString );

	GFX_DIMEN string_width = 0;
	GFX_DIMEN string_height = 0;

	// 1列の文字列の幅を取得
	ErrorNo = ext_txt_get_string_boundingbox( szString, &nLen, NULL, Attlib, Font,
										&string_width, &string_height, NULL );
	if( ErrorNo ){
		return  pCaption->font.nFontPoint;
	}else{
		return string_width;
	}
}	
#endif

/////////////////////////////////////////////////////////////////	
/**
 * IPSSCheckEmSize \n
 * 文字を半角か全角か判断します。\n
 *
 * @param	void*	pHandle \n
 *				I : IPPIハンドル \n
 * @param	TCHAR	szChar \n
 *				I : チェックする文字 \n
 *
 * @see		IPSSGetFontWidthForFlowString(),PNLGetFontLen()
 * @return	BOOL	FALSE：半角	\n
					TRUE：全角	\n
 *
 * @note	[NSV700] 2007.07.10 チェックの共通化のため作成（汎用関数として作成） \n
 *
 * @todo 1.	[NSV701] 2007.12.18 流れ文字対応 \n
 */
 
 /* 2007.12.18 高橋 */
 /* Wide char なのに言語によって処理を分岐しているのはおかしい。 */
 /* 半角文字の範囲もそもそも間違っている。Latin拡張A領域(0x0100～0x050F)なども */
 /* 全角の判定になっており、これらの文字を含むアラームを流すと、
 /* 後続のアラームと異様に感覚が空くと思われる。 */
BOOL IPSSCheckEmSize( void* pHandle, TCHAR szChar )
{
	if( pHandle == NULL || szChar == _T('\0') ){
		return 0;
	}

	BOOL nEmSize = FALSE;
	PPANEL_RUN_GLOBAL pprgGlobal = ((PANEL_USER_DLL*)pHandle)->getprgGlobal();

	// 全角文字か半角文字かどうかチェックする。
	short* nLang = wincmn->getpnSysLangType();

	switch( *nLang ){
	case LANG_JPN:
		/* FontDataに半角しか無いものは半角とする */
		if ( szChar <  0x00A0 || szChar > 0xFF61 ){			/* 半角データ*/
			nEmSize = FALSE;	/* 半角 */
		} else {
			nEmSize = TRUE;		/* 全角 */
		}
		break;
	
	// todo 1. 
	case LANG_ENG:
	default:
		/* APT20-289 システム言語が英語でSJISコードがあるとずれる 2002.02.05 T.Shimizu */
		if ( szChar <= 0x00FF ){	/* Latin1は半角 */
			nEmSize = FALSE;	/* 半角 */
		} else {
			nEmSize = TRUE;		/* 全角 */
		}
		break;
	}
	
	return nEmSize;
}
