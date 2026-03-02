// @(h) WideCharToMultiByte.c  [SAKAUE_2000_10_02 文字列長が偶数の場合はさらに1バイトヌルを付加する]
// @(h) WideCharToMultiByte.c
//===========================================================================
// Intacore for OS-9
// Windows-NT emulate function module.
// Auther: K. Hara (Aug.12.'99)
//===========================================================================
// WideCharToMultiByte 
//	The function maps a wide-character string to a new character string. 
//	The new character string is not necessarily from a multibyte character set. 
//===========================================================================

#include "runv3commoninclude.h"
#include <assert.h>

#ifdef DMALLOC
#include "dmalloc.h"
#endif
#define SWAPWORD(a)		((a>>8)&0xff)|((a<<8)&0xff00)
extern COMMON_DATA *wincmn;
static	int Utf8ToWideChar(	const char *pUtf8Str,int nMultiByteSize,WCHAR *pUcsStr,int nUcsSize,bool bBigEndian );
static	int Utf8toUcs2( const char *pUtf8, int nMultiByteSize, WCHAR *pUcs2, int nUcsMaxNum, bool bBigEndian );
static	int GetUtf8toUtf16Size( const char *pUtf8, int nMultiByteSize );

/** @brief	ch で指定された文字を Unicode 文字に変換します
	@retval	0xFFFF		この文字は正当な1バイト文字ではありません
	@retval	0xFFFF以外	変換後の Unicode 文字コード
	@note	ch が2バイト文字の先行バイトである場合、この関数は 0xFFFF を返します
*/
#if !defined (__TEST_MODE)
	static
#endif
unsigned short ConvertSingleByteCharToWideCharJP(unsigned char ch)
{
	// 0x00～0x80 はそのまま unsigned short にキャストして返す
	if      (             ch<=0x80 ) return (unsigned short)ch;
	// 0x81～0x9F は2バイト文字の先行バイトにつき無効。
	// 0xA0も無効
	else if ( ch>=0x81 && ch<=0xA0 ) return 0xFFFF;
	// 0xA0 は私用領域にマップされる
//	else if ( ch==0xA0 )             return 0xF8F0;
	// 0xA1～0xDF は半角カナ。0xFEC0を加算すればUnicodeになる
	else if ( ch>=0xA1 && ch<=0xDF ) return (unsigned short)ch+0xFEC0;
	// 0xE0～0xFC はマルチバイトの先行バイト(JIS第二水準)または無効なキャラクタ
	// 0xFD～0xFF も無効
	else                             return 0xFFFF;
}

/** @brief	ch で指定された文字を Unicode 文字に変換します
	@retval	0xFFFF		この文字は正当な1バイト文字ではありません
	@retval	0xFFFF以外	変換後の Unicode 文字コード
	@note	ch が2バイト文字の先行バイトである場合、この関数は 0xFFFF を返します
*/
#if !defined (__TEST_MODE)
	static
#endif
unsigned short ConvertSingleByteCharToWideCharCH(unsigned char ch)
{
	// 0x00～0x7F はそのまま unsigned short にキャストして返す
	if      (             ch<=0x7F ) return (unsigned short)ch;
	// GB2312では、0x80にはユーロ記号が割り当てられている
	else if ( ch==0x80             ) return 0x20AC;
	// 0x81～はグリフなし
	else                             return 0xFFFF;
}

/** @brief	ch で指定された文字を Unicode 文字に変換します
	@retval	0xFFFF		この文字は正当な1バイト文字ではありません
	@retval	0xFFFF以外	変換後の Unicode 文字コード
	@note	ch が2バイト文字の先行バイトである場合、この関数は 0xFFFF を返します
*/
#if !defined (__TEST_MODE)
	static
#endif
unsigned short ConvertSingleByteCharToWideCharTW(unsigned char ch)
{
	// 0x00～0x80 はそのまま unsigned short にキャストして返す
	if   ( ch <= 0x80 ) return (unsigned short)ch;
	// 0x81以降はすべて無効
	else                return 0xFFFF;
}

/** @brief	ch で指定された文字を Unicode 文字に変換します
	@retval	0xFFFF		この文字は正当な1バイト文字ではありません
	@retval	0xFFFF以外	変換後の Unicode 文字コード
	@note	ch が2バイト文字の先行バイトである場合、この関数は 0xFFFF を返します
*/
#if !defined (__TEST_MODE)
	static
#endif
unsigned short ConvertSingleByteCharToWideChar1252(unsigned char ch)
{
	// 0x00～0x7F と 0xA0～0xFF はそのまま unsigned short にキャストして返す
	if ( ch <= 0x7F  &&  ch >= 0xA0 ) return (unsigned short)ch;
	
	// 0x80～0x9F は個別に処理する
	switch(ch) {
		case 0x80:	return 0x20AC;	break;
		case 0x82:	return 0x201A;	break;
		case 0x83:	return 0x0192;	break;
		case 0x84:	return 0x201E;	break;
		case 0x85:	return 0x2026;	break;
		case 0x86:	return 0x2020;	break;
		case 0x87:	return 0x2021;	break;
		case 0x88:	return 0x02C6;	break;
		case 0x89:	return 0x2030;	break;
		case 0x8A:	return 0x0160;	break;
		case 0x8B:	return 0x2039;	break;
		case 0x8C:	return 0x0152;	break;
		case 0x8E:	return 0x017D;	break;
		case 0x91:	return 0x2018;	break;
		case 0x92:	return 0x2019;	break;
		case 0x93:	return 0x201C;	break;
		case 0x94:	return 0x201D;	break;
		case 0x95:	return 0x2022;	break;
		case 0x96:	return 0x2013;	break;
		case 0x97:	return 0x2014;	break;
		case 0x98:	return 0x02DC;	break;
		case 0x99:	return 0x2122;	break;
		case 0x9A:	return 0x0161;	break;
		case 0x9B:	return 0x203A;	break;
		case 0x9C:	return 0x0153;	break;
		case 0x9E:	return 0x017E;	break;
		case 0x9F:	return 0x0178;	break;
		//上記以外の文字はそのままunsigned short にキャストして返す
		default: return (unsigned short)ch;
	}
}

/**	@brief	pch で指定された位置の文字が正当な ShiftJIS の 2 バイト文字である場合はワイド文字に変換します。

	@param	pch		[in]	ShiftJIS 文字列へのポインタ
	@param	table	[in]	ShiftJIS -> Unicode 変換テーブル
	@retval	0xFFFF		この文字は正当な 2 バイト文字ではありません
	@retval	0xFFFF以外	変換後の Unicode 文字コード
*/
#if !defined (__TEST_MODE)
	static
#endif
unsigned short ConvertDoubleByteCharToWideCharJP(LPCSTR pch, const unsigned short* table)
{
		unsigned char h = *(pch),  l=*(pch+1);
/*	if(((h>=0x81 && h<=0x9F) || (h>=0xE0 && h<=0xFC)  )  &&
		(l>=0x40 && l<=0xFC))
	{
		unsigned int row,col;
		row = (h>=0xE0) ? (h-0xC1) : (h-0x81);
		col = l-0x40;
		return table[row*189+col];
	} else {
		return 0xFFFF;
	}
*/

	if( l!=0x00 && ((h>=0x81 && h<=0x9F) || (h>=0xE0 && h<=0xFC)) ) {
		if(l>=0x40 && l<=0xFC) {
			unsigned int row,col;
			row = (h>=0xE0) ? (h-0xC1) : (h-0x81);
			col = l-0x40;
//=======================================================================================
// [NSV3 Porting] swap data loaded from conversion files
//=======================================================================================
#ifdef _LINUX
			return SWAPWORD(table[row*189+col]);
#else
			return table[row*189+col];
#endif
		} else {
			return 0x30FB;
		}
	} else {
		return 0xFFFF;
	}
}

/**	@brief	pch で指定された位置の文字が正当な Windows CP1252 の 2 バイト文字である場合はワイド文字に変換します。

	@param	pch		[in]	ShiftJIS 文字列へのポインタ
	@param	table	[in]	ShiftJIS -> Unicode 変換テーブル
	@retval	0xFFFF		この文字は正当な 2 バイト文字ではありません
	@retval	0xFFFF以外	変換後の Unicode 文字コード

	@note	Windows CP1252 は全てシングルバイト文字のため、この関数は常に 0xFFFF を返します。
*/
#if !defined (__TEST_MODE)
	static
#endif
unsigned short ConvertDoubleByteCharToWideChar1252(LPCSTR pch, const unsigned short* table)
{	//CP1252では、文字は常にシングルバイトと見なされる
	return 0xFFFF;
}

/**	@brief	pch で指定された位置の文字が正当な Big5-1984 の 2 バイト文字である場合はワイド文字に変換します。

	@param	pch		[in]	Big5-1984 文字列へのポインタ
	@param	table	[in]	Big5-1984 -> Unicode 変換テーブル
	@retval	0xFFFF		この文字は正当な 2 バイト文字ではありません
	@retval	0xFFFF以外	変換後の Unicode 文字コード
*/
#if !defined (__TEST_MODE)
	static
#endif
unsigned short ConvertDoubleByteCharToWideCharTW(LPCSTR pch, const unsigned short* table)
{
	unsigned char h = *pch,  l=*(pch+1);
/*	if(((h>=0xA1 && h<=0xC6) || (h>=0xC9 && h<=0xF9)  )  &&
	   ((l>=0x40 && l<=0x7E) || (l>=0xA1 && l<=0xFE)))
	{
		unsigned int row,col;
		row = (h>=0xC9) ? (h-0xA3) : (h-0xA1);
		col = (l>=0xA1) ? (l-0x62) : (l-0x40);
		return table[row*157+col];
	} else {
		return 0xFFFF;
	}
*/
	if( l!=0 && ((h>=0xA1 && h<=0xC6) || (h>=0xC9 && h<=0xF9)) ) {
		if((l>=0x40 && l<=0x7E) || (l>=0xA1 && l<=0xFE)) {
			unsigned int row,col;
			row = (h>=0xC9) ? (h-0xA3) : (h-0xA1);
			col = (l>=0xA1) ? (l-0x62) : (l-0x40);
//=======================================================================================
// [NSV3 Porting] swap data loaded from conversion files
//=======================================================================================
#ifdef _LINUX
			return SWAPWORD(table[row*157+col]);
#else
			return table[row*157+col];
#endif
		} else {
			return 0x003F;
		}
	} else {
		return 0xFFFF;
	}
}

/**	@brief	pch で指定された位置の文字が正当な GB2312-1980 の 2 バイト文字である場合はワイド文字に変換します。

	@param	pch		[in]	GB2312-1980 文字列へのポインタ
	@param	table	[in]	GB2312-1980 -> Unicode 変換テーブル
	@retval	0xFFFF		この文字は正当な 2 バイト文字ではありません
	@retval	0xFFFF以外	変換後の Unicode 文字コード
*/
#if !defined (__TEST_MODE)
	static
#endif
unsigned short ConvertDoubleByteCharToWideCharCH(LPCSTR pch, const unsigned short* table)
{
	unsigned char h = *pch,  l=*(pch+1);
/*	if( (h>=0xA1 && h<=0xFE) &&
		(l>=0xA1 && l<=0xFE) )
	{
		unsigned int row,col;
		row = h - 0xA1;
		col = l - 0xA1;
		return table[row*94+col];
	} else {
		return 0xFFFF;
	}
*/
	if( l!=0x00 && h>=0xA1 && h<=0xFE ) {
		if( l>=0xA1 && l<=0xFE ) {
			unsigned int row,col;
			row = h - 0xA1;
			col = l - 0xA1;
//=======================================================================================
// [NSV3 Porting] swap data loaded from conversion files
//=======================================================================================
#ifdef _LINUX
			return SWAPWORD(table[row*94+col]);
#else
			return table[row*94+col];
#endif
		} else {
			return 0x003F;
		}
	} else {
		return 0xFFFF;
	}
}

/**	2バイト文字を Unicode に変換する関数の型 */
typedef unsigned short (*ConvertDoubleByteCharToWideCharFuncType)(LPCSTR pch, const unsigned short* table);
/**	1バイト文字を Unicode に変換する関数の型 */
typedef unsigned short (*ConvertSingleByteCharToWideCharFuncType)(unsigned char ch);



#if !defined (__TEST_MODE)
	static
#endif
int MultiByteToWideCharCore(
	LPCSTR		lpMultiByteStr,	/**< [in]	変換元のマルチバイト文字列 */
	const int	cchMultiByte,	/**< [in]	マルチバイト文字列のバイト数。-1を指定すると、最初に出現したNULL文字までを変換する */
	LPWSTR		lpWideCharStr,	/**< [out]	変換後のワイド文字列が格納されるバッファ */
	const int	cchWideChar,	/**< [in]	変換後のワイド文字列が格納されるバッファのサイズ。0を指定すると、この関数は変換結果の格納に必要なバッファのサイズをワイド文字の字数単位で返す */
	COMMON_DATA* pCommonData	/**< [in]	現在使用中の COMMON_DATA 構造体へのポインタ */
)
{
	/**	各言語コードに対応する 2 バイト文字 -> Unicode 変換関数 */
	static const ConvertDoubleByteCharToWideCharFuncType ConvertDoubleByteCharToWideCharFunc[] =
	{
		ConvertDoubleByteCharToWideCharJP,		// 0:日本語
		ConvertDoubleByteCharToWideChar1252,	// 1:英語
		ConvertDoubleByteCharToWideChar1252,	// 2:イタリア語
		ConvertDoubleByteCharToWideChar1252,	// 3:スペイン語
		ConvertDoubleByteCharToWideChar1252,	// 4:ドイツ語
		ConvertDoubleByteCharToWideChar1252,	// 5:フランス語
		ConvertDoubleByteCharToWideCharCH,		// 6:簡体字中国語
		ConvertDoubleByteCharToWideCharTW,		// 7:繁体字中国語
	};
	/**	各言語コードに対応する 2 バイト文字 -> Unicode 変換関数 */
	static const ConvertSingleByteCharToWideCharFuncType ConvertSingleByteCharToWideCharFunc[] =
	{
		ConvertSingleByteCharToWideCharJP,		// 0:日本語
		ConvertSingleByteCharToWideChar1252,	// 1:英語
		ConvertSingleByteCharToWideChar1252,	// 2:イタリア語
		ConvertSingleByteCharToWideChar1252,	// 3:スペイン語
		ConvertSingleByteCharToWideChar1252,	// 4:ドイツ語
		ConvertSingleByteCharToWideChar1252,	// 5:フランス語
		ConvertSingleByteCharToWideCharCH,		// 6:簡体字中国語
		ConvertSingleByteCharToWideCharTW,		// 7:繁体字中国語
	};

	const unsigned short *table = (unsigned short *)pCommonData->get_hInstance_DataPoint(pCommonData->get_hInstanceMtoW(2));
	const int nRealLengthOfMbStr = cchMultiByte>=0 ? cchMultiByte : strlen((const char*)lpMultiByteStr);
	int nLangType = LANG_JPN; //デフォルトは日本語
	if ( wincmn ) { nLangType = wincmn->getnSysLangType(); }
	if ( nLangType > LANG_TAW ) { nLangType = LANG_JPN; }
	if ( table == NULL ) {  return 0;  }

	int nConvertedChar = 0; //<変換後の文字列の長さ
	for(int i=0; i<nRealLengthOfMbStr; ++i)
	{
		unsigned short wc;
		if( i+1 < nRealLengthOfMbStr &&  //2バイト以上の残りがあり、かつマルチバイト文字の場合は…
			(wc = ConvertDoubleByteCharToWideCharFunc[nLangType](lpMultiByteStr,table))!=0xFFFF
		){
			if ( cchWideChar != 0 ) {
				if ( nConvertedChar < cchWideChar ) {
					*(lpWideCharStr++) = wc;
					++nConvertedChar;
				} else {
					break;
				}
			} else {
				++nConvertedChar;
			}
			lpMultiByteStr+=2;
			++i; //<余分に1バイト処理した分を調整
		}
		//正しいシングルバイト文字の場合は…
		else if (
			(wc = ConvertSingleByteCharToWideCharFunc[nLangType](*lpMultiByteStr)) != 0xFFFF
		){	//2バイト文字ではないと判定された場合の処理
			if ( wc!=0xFFFF ) {
				//正しいシングルバイト文字だった
				if ( cchWideChar != 0 ) {
					if ( nConvertedChar < cchWideChar ) {
						*(lpWideCharStr++) = wc;
						++nConvertedChar;
					} else {
						break;
					}
				} else {
					++nConvertedChar;
				}
			} else {
				//正しいシングルバイト文字ではないので何もしない
			}
			++lpMultiByteStr;
		}
		else	//どうしようもない文字の場合は無視し，次の文字を処理する
		{
			++lpMultiByteStr;
		}
	}
	//変換結果の格納に必要なバッファを数えているときか，または
	//出力先バッファに余裕がある場合はNULLをつける (注:Windows版にはこの処理はない)
	if ( cchWideChar == 0 ) {
		++nConvertedChar; //最後に付加するNULL文字の分
	} else if ( nConvertedChar < cchWideChar ) {
		*lpWideCharStr = 0; //最後にNULLをつける
		++nConvertedChar; //付加したNULL文字の分
	}

	return nConvertedChar;
}




/**	@brief	マルチバイト文字列を、現在のシステム言語に従ってワイド文字列に変換します
	@author OMRON HMI 高橋大輔
	@date	2007.7.17
	@return	正常に変換でき、lpWideCharStr がさすバッファに書き込まれたワイド文字の字数。<!--
		-->ただし、cchWideChar に 0 を指定した場合は、変換結果の格納に必要なバッファのサイズ(単位:ワイド文字の字数)が返る。
	@note 2006.06.21 [NSV670] 変換ﾃｰﾌﾞﾙをﾃﾞｰﾀﾓｼﾞｭｰﾙ化する
 *	2009.11.17  N.II：UTF-8→UTF16（UCS2）変換機能を追加。ただし、ビッグエンディアンのみ対応。TrendProcにも同じ機能の関数が存在しますが、そちらはUTF8対応は行いません。
 */
int MultiByteToWideChar(
	UINT     	CodePage,		/**< [in]	コードページ（NSではシステム言語によって自動的に変換方法が決定されるため、このパラメータは無視される） */
	DWORD    	dwFlags,		/**< [in]	変換フラグ（NSではシステム言語によって自動的に変換方法が決定されるため、このパラメータは無視される） */
	LPCSTR		lpMultiByteStr,	/**< [in]	変換元のマルチバイト文字列 */
	const int	cchMultiByte,	/**< [in]	マルチバイト文字列のバイト数。-1を指定すると、最初に出現したNULL文字までを変換する */
	LPWSTR		lpWideCharStr,	/**< [out]	変換後のワイド文字列が格納されるバッファ */
	const int	cchWideChar		/**< [in]	変換後のワイド文字列が格納されるバッファのサイズ。0を指定すると、この関数は変換結果の格納に必要なバッファのサイズをワイド文字の字数単位で返す */
)
{
	if(CP_UTF8 == CodePage)
	{

		// NSではMultiByteToWideCharを呼ぶ場合、ビッグエンディアン固定。
		return Utf8ToWideChar((const char *)lpMultiByteStr,(int)cchMultiByte,(WCHAR*)lpWideCharStr,(int)cchWideChar,true);
	}
	else
	{

		return MultiByteToWideCharCore(lpMultiByteStr,cchMultiByte,lpWideCharStr,cchWideChar,wincmn);
	}
}


/**
 * @brief UTF-8 -> UTF-16(BE/LE) へ文字列のコード変換
 * @param char* pUtf8Str \n
 *		I:  変換元UTF-8文字列へのポインタ
 * @param int nMultiByteSize \n
 *		I:  文字列の長さ(byte)   -1:文字サイズを自動で取得する。
 * @param WCHAR* pUcsStr \n
 *		O:  バッファアドレス
 * @param int nUcsSize \n
 *		I: バッファサイズ
 * @param bool bBigEndian \n
 *		I: ビッグエンディアンに変換するならtrue
 * @return int \n
 *		変換した文字数\n
 *		TagListRead.cppにも同じ名前の関数があるが、返り値が異なるので注意。\n
 *		こちらの関数は、不正文字列を含む場合、変換できたところまでの文字列を返す。\n
 */
static	int Utf8ToWideChar(
	const char *pUtf8Str,
	int nMultiByteSize,
	WCHAR *pUcsStr,
	int nUcsSize,
	bool bBigEndian )
{
	if( pUtf8Str == NULL || pUcsStr == NULL || nUcsSize <= 0 ){
		return 0;
	}

	if( nMultiByteSize == -1 ){
	    nMultiByteSize = strlen(pUtf8Str);
	}
    if( nMultiByteSize <= 0 ){
    	return 0;
    }

    return Utf8toUcs2( pUtf8Str, nMultiByteSize, pUcsStr, nUcsSize, bBigEndian );
}

/**
 * @brief UTF-8 -> UTF-16(BE/LE) へ文字列のコード変換
 * @param char* pUtf8Str \n
 *		I:  変換元UTF-8文字列へのポインタ
 * @param int unsigned \n
 *		I:  文字列の長さ(byte)
 * @param WCHAR* pUcsStr \n
 *		O:  バッファアドレス
 * @param int nUcsMaxNum \n
 *		I: 変換可能なUTF-16文字数
 * @param bool bBigEndian \n
 *		I: ビッグエンディアンに変換するならtrue
 * @return int \n
 *		変換した文字数\n
 *		TagListRead.cppにも同じ名前の関数があるが、返り値が異なるので注意。\n
 *		こちらの関数は、不正文字列を含む場合、変換できたところまでの文字列を返す。\n
 */
static	int Utf8toUcs2( const char *pUtf8, int nMultiByteSize, WCHAR *pUcs2, int nUcsMaxNum, bool bBigEndian )
{
    int nUcs2 = 0;
    for ( int nUtf8=0; nUtf8 < nMultiByteSize;) {
		if ( ( pUtf8[nUtf8] & 0x80) == 0x00) {			// 最上位ビット = 0
		    pUcs2[nUcs2] = ( pUtf8[nUtf8] & 0x7f);
		    nUtf8 += 1;
		} else if ( ( pUtf8[nUtf8] & 0xe0) == 0xc0) { 	// 上位3ビット = 110
		    pUcs2[nUcs2] = ( pUtf8[nUtf8] & 0x1f) << 6;
		    pUcs2[nUcs2] |= ( pUtf8[nUtf8+1] & 0x3f);
		    nUtf8 += 2;
		} else if ( ( pUtf8[nUtf8] & 0xf0) == 0xe0) {	// 上位4ビット = 1110
		    pUcs2[nUcs2] = ( pUtf8[nUtf8] & 0x0f) << 12;
		    pUcs2[nUcs2] |= ( pUtf8[nUtf8+1] & 0x3f) << 6;
		    pUcs2[nUcs2] |= ( pUtf8[nUtf8+2] & 0x3f);
		    nUtf8 += 3;
		} else {										// 最上位ビット 11110以降 または不明なコード
		    pUcs2[nUcs2] = L'\0';
			return nUcs2;
		}

        if ( !bBigEndian ) {
			// リトルエンディアンにする処理
			char cHigh = ((pUcs2[nUcs2] >> 8) & 0x00ff);
			char cLow = (pUcs2[nUcs2] & 0x00ff);
			pUcs2[nUcs2] = (cLow << 8) | cHigh;
		}
		nUcs2 += 1;

		if( ( nUcsMaxNum - 1 ) < nUcs2 ){
			break;
		}
    }
    pUcs2[nUcs2] = L'\0';

    return nUcs2;
}


/**
 * @brief UTF-8 -> Unicode(UCS-2) へ変換したときのUnicodeの文字数を取得
 * @param char* pUtf8Str \n
 *		I:  変換元UTF-8文字列へのポインタ
 * @param int unsigned \n
 *		I:  文字列の長さ
 * @return int \n
 *		変換後の文字数（不正文字があった場合、その手前までの文字数。）\n
 *		TagListRead.cppにも同じ名前の関数があるが、返り値が異なるので注意。\n
 *		こちらの関数は、不正文字列を含む場合、変換できたところまでの文字列を返す。\n
 */
static	int GetUtf8toUtf16Size( const char *pUtf8, int nMultiByteSize )
{
    int nUcs2 = 0;
    for ( int nUtf8 = 0; nUtf8 < nMultiByteSize;) {
        if ( ( pUtf8[nUtf8] & 0x80) == 0x00) {			// 最上位ビット= 0
            nUtf8 += 1;
        } else if ( ( pUtf8[nUtf8] & 0xe0) == 0xc0) { 	// 上位3ビット = 110
            nUtf8 += 2;
        } else if ( ( pUtf8[nUtf8] & 0xf0) == 0xe0) {	// 上位4ビット = 1110
            nUtf8 += 3;
        } else {
        	return nUcs2;
        }
        nUcs2 += 1;
    }
    return nUcs2;
}
#if 0
/** @brief	ch �Ŏw�肳�ꂽ������ Unicode �����ɕϊ����܂�
	@retval	0xFFFF		���̕����͐�����1�o�C�g�����ł͂���܂���
	@retval	0xFFFF�ȊO	�ϊ���� Unicode �����R�[�h
	@note	ch ��2�o�C�g�����̐�s�o�C�g�ł���ꍇ�A���̊֐��� 0xFFFF ��Ԃ��܂�
*/
#if !defined (__TEST_MODE)
	static
#endif
unsigned short ConvertSingleByteCharToWideCharJP(unsigned char ch)
{
	// 0x00�`0x80 �͂��̂܂� unsigned short �ɃL���X�g���ĕԂ�
	if      (             ch<=0x80 ) return (unsigned short)ch;
	// 0x81�`0x9F ��2�o�C�g�����̐�s�o�C�g�ɂ������B
	// 0xA0������
	else if ( ch>=0x81 && ch<=0xA0 ) return 0xFFFF;
	// 0xA0 �͎��p�̈�Ƀ}�b�v�����
//	else if ( ch==0xA0 )             return 0xF8F0;
	// 0xA1�`0xDF �͔��p�J�i�B0xFEC0�����Z�����Unicode�ɂȂ�
	else if ( ch>=0xA1 && ch<=0xDF ) return (unsigned short)ch+0xFEC0;
	// 0xE0�`0xFC �̓}���`�o�C�g�̐�s�o�C�g(JIS��񐅏�)�܂��͖����ȃL�����N�^
	// 0xFD�`0xFF ������
	else                             return 0xFFFF;
}

/** @brief	ch �Ŏw�肳�ꂽ������ Unicode �����ɕϊ����܂�
	@retval	0xFFFF		���̕����͐�����1�o�C�g�����ł͂���܂���
	@retval	0xFFFF�ȊO	�ϊ���� Unicode �����R�[�h
	@note	ch ��2�o�C�g�����̐�s�o�C�g�ł���ꍇ�A���̊֐��� 0xFFFF ��Ԃ��܂�
*/
#if !defined (__TEST_MODE)
	static
#endif
unsigned short ConvertSingleByteCharToWideCharCH(unsigned char ch)
{
	// 0x00�`0x7F �͂��̂܂� unsigned short �ɃL���X�g���ĕԂ�
	if      (             ch<=0x7F ) return (unsigned short)ch;
	// GB2312�ł́A0x80�ɂ̓��[���L�������蓖�Ă��Ă���
	else if ( ch==0x80             ) return 0x20AC;
	// 0x81�`�̓O���t�Ȃ�
	else                             return 0xFFFF;
}

/** @brief	ch �Ŏw�肳�ꂽ������ Unicode �����ɕϊ����܂�
	@retval	0xFFFF		���̕����͐�����1�o�C�g�����ł͂���܂���
	@retval	0xFFFF�ȊO	�ϊ���� Unicode �����R�[�h
	@note	ch ��2�o�C�g�����̐�s�o�C�g�ł���ꍇ�A���̊֐��� 0xFFFF ��Ԃ��܂�
*/
#if !defined (__TEST_MODE)
	static
#endif
unsigned short ConvertSingleByteCharToWideCharTW(unsigned char ch)
{
	// 0x00�`0x80 �͂��̂܂� unsigned short �ɃL���X�g���ĕԂ�
	if   ( ch <= 0x80 ) return (unsigned short)ch;
	// 0x81�ȍ~�͂��ׂĖ���
	else                return 0xFFFF;
}

/** @brief	ch �Ŏw�肳�ꂽ������ Unicode �����ɕϊ����܂�
	@retval	0xFFFF		���̕����͐�����1�o�C�g�����ł͂���܂���
	@retval	0xFFFF�ȊO	�ϊ���� Unicode �����R�[�h
	@note	ch ��2�o�C�g�����̐�s�o�C�g�ł���ꍇ�A���̊֐��� 0xFFFF ��Ԃ��܂�
*/
#if !defined (__TEST_MODE)
	static
#endif
unsigned short ConvertSingleByteCharToWideChar1252(unsigned char ch)
{
	// 0x00�`0x7F �� 0xA0�`0xFF �͂��̂܂� unsigned short �ɃL���X�g���ĕԂ�
	if ( ch <= 0x7F  &&  ch >= 0xA0 ) return (unsigned short)ch;
	
	// 0x80�`0x9F �͌ʂɏ�������
	switch(ch) {
		case 0x80:	return 0x20AC;	break;
		case 0x82:	return 0x201A;	break;
		case 0x83:	return 0x0192;	break;
		case 0x84:	return 0x201E;	break;
		case 0x85:	return 0x2026;	break;
		case 0x86:	return 0x2020;	break;
		case 0x87:	return 0x2021;	break;
		case 0x88:	return 0x02C6;	break;
		case 0x89:	return 0x2030;	break;
		case 0x8A:	return 0x0160;	break;
		case 0x8B:	return 0x2039;	break;
		case 0x8C:	return 0x0152;	break;
		case 0x8E:	return 0x017D;	break;
		case 0x91:	return 0x2018;	break;
		case 0x92:	return 0x2019;	break;
		case 0x93:	return 0x201C;	break;
		case 0x94:	return 0x201D;	break;
		case 0x95:	return 0x2022;	break;
		case 0x96:	return 0x2013;	break;
		case 0x97:	return 0x2014;	break;
		case 0x98:	return 0x02DC;	break;
		case 0x99:	return 0x2122;	break;
		case 0x9A:	return 0x0161;	break;
		case 0x9B:	return 0x203A;	break;
		case 0x9C:	return 0x0153;	break;
		case 0x9E:	return 0x017E;	break;
		case 0x9F:	return 0x0178;	break;
		//��L�ȊO�̕����͂��̂܂�unsigned short �ɃL���X�g���ĕԂ�
		default: return (unsigned short)ch;
	}
}

/**	@brief	pch �Ŏw�肳�ꂽ�ʒu�̕����������� ShiftJIS �� 2 �o�C�g�����ł���ꍇ�̓��C�h�����ɕϊ����܂��B

	@param	pch		[in]	ShiftJIS ������ւ̃|�C���^
	@param	table	[in]	ShiftJIS -> Unicode �ϊ��e�[�u��
	@retval	0xFFFF		���̕����͐����� 2 �o�C�g�����ł͂���܂���
	@retval	0xFFFF�ȊO	�ϊ���� Unicode �����R�[�h
*/
#if !defined (__TEST_MODE)
	static
#endif
unsigned short ConvertDoubleByteCharToWideCharJP(LPCSTR pch, const unsigned short* table)
{
	unsigned char h = *pch,  l=*(pch+1);
/*	if(((h>=0x81 && h<=0x9F) || (h>=0xE0 && h<=0xFC)  )  &&
		(l>=0x40 && l<=0xFC))
	{
		unsigned int row,col;
		row = (h>=0xE0) ? (h-0xC1) : (h-0x81);
		col = l-0x40;
		return table[row*189+col];
	} else {
		return 0xFFFF;
	}
*/
	if( l!=0x00 && ((h>=0x81 && h<=0x9F) || (h>=0xE0 && h<=0xFC)) ) {
		if(l>=0x40 && l<=0xFC) {
			unsigned int row,col;
			row = (h>=0xE0) ? (h-0xC1) : (h-0x81);
			col = l-0x40;
			return table[row*189+col];
		} else {
			return 0x30FB;
		}
	} else {
		return 0xFFFF;
	}
}

/**	@brief	pch �Ŏw�肳�ꂽ�ʒu�̕����������� Windows CP1252 �� 2 �o�C�g�����ł���ꍇ�̓��C�h�����ɕϊ����܂��B

	@param	pch		[in]	ShiftJIS ������ւ̃|�C���^
	@param	table	[in]	ShiftJIS -> Unicode �ϊ��e�[�u��
	@retval	0xFFFF		���̕����͐����� 2 �o�C�g�����ł͂���܂���
	@retval	0xFFFF�ȊO	�ϊ���� Unicode �����R�[�h

	@note	Windows CP1252 �͑S�ăV���O���o�C�g�����̂��߁A���̊֐��͏�� 0xFFFF ��Ԃ��܂��B
*/
#if !defined (__TEST_MODE)
	static
#endif
unsigned short ConvertDoubleByteCharToWideChar1252(LPCSTR pch, const unsigned short* table)
{	//CP1252�ł́A�����͏�ɃV���O���o�C�g�ƌ��Ȃ����
	return 0xFFFF;
}

/**	@brief	pch �Ŏw�肳�ꂽ�ʒu�̕����������� Big5-1984 �� 2 �o�C�g�����ł���ꍇ�̓��C�h�����ɕϊ����܂��B

	@param	pch		[in]	Big5-1984 ������ւ̃|�C���^
	@param	table	[in]	Big5-1984 -> Unicode �ϊ��e�[�u��
	@retval	0xFFFF		���̕����͐����� 2 �o�C�g�����ł͂���܂���
	@retval	0xFFFF�ȊO	�ϊ���� Unicode �����R�[�h
*/
#if !defined (__TEST_MODE)
	static
#endif
unsigned short ConvertDoubleByteCharToWideCharTW(LPCSTR pch, const unsigned short* table)
{
	unsigned char h = *pch,  l=*(pch+1);
/*	if(((h>=0xA1 && h<=0xC6) || (h>=0xC9 && h<=0xF9)  )  &&
	   ((l>=0x40 && l<=0x7E) || (l>=0xA1 && l<=0xFE)))
	{
		unsigned int row,col;
		row = (h>=0xC9) ? (h-0xA3) : (h-0xA1);
		col = (l>=0xA1) ? (l-0x62) : (l-0x40);
		return table[row*157+col];
	} else {
		return 0xFFFF;
	}
*/
	if( l!=0 && ((h>=0xA1 && h<=0xC6) || (h>=0xC9 && h<=0xF9)) ) {
		if((l>=0x40 && l<=0x7E) || (l>=0xA1 && l<=0xFE)) {
			unsigned int row,col;
			row = (h>=0xC9) ? (h-0xA3) : (h-0xA1);
			col = (l>=0xA1) ? (l-0x62) : (l-0x40);
			return table[row*157+col];
		} else {
			return 0x003F;
		}
	} else {
		return 0xFFFF;
	}
}

/**	@brief	pch �Ŏw�肳�ꂽ�ʒu�̕����������� GB2312-1980 �� 2 �o�C�g�����ł���ꍇ�̓��C�h�����ɕϊ����܂��B

	@param	pch		[in]	GB2312-1980 ������ւ̃|�C���^
	@param	table	[in]	GB2312-1980 -> Unicode �ϊ��e�[�u��
	@retval	0xFFFF		���̕����͐����� 2 �o�C�g�����ł͂���܂���
	@retval	0xFFFF�ȊO	�ϊ���� Unicode �����R�[�h
*/
#if !defined (__TEST_MODE)
	static
#endif
unsigned short ConvertDoubleByteCharToWideCharCH(LPCSTR pch, const unsigned short* table)
{
	unsigned char h = *pch,  l=*(pch+1);
/*	if( (h>=0xA1 && h<=0xFE) &&
		(l>=0xA1 && l<=0xFE) )
	{
		unsigned int row,col;
		row = h - 0xA1;
		col = l - 0xA1;
		return table[row*94+col];
	} else {
		return 0xFFFF;
	}
*/
	if( l!=0x00 && h>=0xA1 && h<=0xFE ) {
		if( l>=0xA1 && l<=0xFE ) {
			unsigned int row,col;
			row = h - 0xA1;
			col = l - 0xA1;
			return table[row*94+col];
		} else {
			return 0x003F;
		}
	} else {
		return 0xFFFF;
	}
}

/**	2�o�C�g������ Unicode �ɕϊ�����֐��̌^ */
typedef unsigned short (*ConvertDoubleByteCharToWideCharFuncType)(LPCSTR pch, const unsigned short* table);
/**	1�o�C�g������ Unicode �ɕϊ�����֐��̌^ */
typedef unsigned short (*ConvertSingleByteCharToWideCharFuncType)(unsigned char ch);



#if !defined (__TEST_MODE)
	static
#endif
int MultiByteToWideCharCore(
	LPCSTR		lpMultiByteStr,	/**< [in]	�ϊ����̃}���`�o�C�g������ */
	const int	cchMultiByte,	/**< [in]	�}���`�o�C�g������̃o�C�g���B-1���w�肷��ƁA�ŏ��ɏo������NULL�����܂ł�ϊ����� */
	LPWSTR		lpWideCharStr,	/**< [out]	�ϊ���̃��C�h�����񂪊i�[�����o�b�t�@ */
	const int	cchWideChar,	/**< [in]	�ϊ���̃��C�h�����񂪊i�[�����o�b�t�@�̃T�C�Y�B0���w�肷��ƁA���̊֐��͕ϊ����ʂ̊i�[�ɕK�v�ȃo�b�t�@�̃T�C�Y�����C�h�����̎����P�ʂŕԂ� */
	COMMON_DATA* pCommonData	/**< [in]	���ݎg�p���� COMMON_DATA �\���̂ւ̃|�C���^ */
)
{
	/**	�e����R�[�h�ɑΉ����� 2 �o�C�g���� -> Unicode �ϊ��֐� */
	static const ConvertDoubleByteCharToWideCharFuncType ConvertDoubleByteCharToWideCharFunc[] = 
	{
		ConvertDoubleByteCharToWideCharJP,		// 0:���{��
		ConvertDoubleByteCharToWideChar1252,	// 1:�p��
		ConvertDoubleByteCharToWideChar1252,	// 2:�C�^���A��
		ConvertDoubleByteCharToWideChar1252,	// 3:�X�y�C����
		ConvertDoubleByteCharToWideChar1252,	// 4:�h�C�c��
		ConvertDoubleByteCharToWideChar1252,	// 5:�t�����X��
		ConvertDoubleByteCharToWideCharCH,		// 6:�ȑ̎�������
		ConvertDoubleByteCharToWideCharTW,		// 7:�ɑ̎�������
	};
	/**	�e����R�[�h�ɑΉ����� 2 �o�C�g���� -> Unicode �ϊ��֐� */
	static const ConvertSingleByteCharToWideCharFuncType ConvertSingleByteCharToWideCharFunc[] = 
	{
		ConvertSingleByteCharToWideCharJP,		// 0:���{��
		ConvertSingleByteCharToWideChar1252,	// 1:�p��
		ConvertSingleByteCharToWideChar1252,	// 2:�C�^���A��
		ConvertSingleByteCharToWideChar1252,	// 3:�X�y�C����
		ConvertSingleByteCharToWideChar1252,	// 4:�h�C�c��
		ConvertSingleByteCharToWideChar1252,	// 5:�t�����X��
		ConvertSingleByteCharToWideCharCH,		// 6:�ȑ̎�������
		ConvertSingleByteCharToWideCharTW,		// 7:�ɑ̎�������
	};

	const unsigned short *table = (unsigned short *)pCommonData->get_hInstance_DataPoint(pCommonData->get_hInstanceMtoW(2));
	const int nRealLengthOfMbStr = cchMultiByte>=0 ? cchMultiByte : strlen((const char*)lpMultiByteStr);
	int nLangType = LANG_JPN; //�f�t�H���g�͓��{��
	if ( wincmn ) { nLangType = wincmn->getnSysLangType(); }
	if ( nLangType > LANG_TAW ) { nLangType = LANG_JPN; }
	if ( table == NULL ) {  return 0;  }

	int nConvertedChar = 0; //<�ϊ���̕�����̒���
	for(int i=0; i<nRealLengthOfMbStr; ++i)
	{
		unsigned short wc;
		if( i+1 < nRealLengthOfMbStr &&  //2�o�C�g�ȏ�̎c�肪����A���}���`�o�C�g�����̏ꍇ�́c
			(wc = ConvertDoubleByteCharToWideCharFunc[nLangType](lpMultiByteStr,table))!=0xFFFF
		){
			if ( cchWideChar != 0 ) {
				if ( nConvertedChar < cchWideChar ) {
					*(lpWideCharStr++) = wc;
					++nConvertedChar;
				} else {
					break;
				}
			} else {
				++nConvertedChar;
			}
			lpMultiByteStr+=2;
			++i; //<�]����1�o�C�g�����������𒲐�
		}
		//�������V���O���o�C�g�����̏ꍇ�́c
		else if (
			(wc = ConvertSingleByteCharToWideCharFunc[nLangType](*lpMultiByteStr)) != 0xFFFF
		){	//2�o�C�g�����ł͂Ȃ��Ɣ��肳�ꂽ�ꍇ�̏���
			if ( wc!=0xFFFF ) {
				//�������V���O���o�C�g����������
				if ( cchWideChar != 0 ) {
					if ( nConvertedChar < cchWideChar ) {
						*(lpWideCharStr++) = wc;
						++nConvertedChar;
					} else {
						break;
					}
				} else {
					++nConvertedChar;
				}
			} else {
				//�������V���O���o�C�g�����ł͂Ȃ��̂ŉ������Ȃ�
			}
			++lpMultiByteStr;
		}
		else	//�ǂ����悤���Ȃ������̏ꍇ�͖������C���̕�������������
		{
			++lpMultiByteStr;
		}
	}
	//�ϊ����ʂ̊i�[�ɕK�v�ȃo�b�t�@�𐔂��Ă���Ƃ����C�܂���
	//�o�͐�o�b�t�@�ɗ]�T������ꍇ��NULL������ (��:Windows�łɂ͂��̏����͂Ȃ�)
	if ( cchWideChar == 0 ) {
		++nConvertedChar; //�Ō�ɕt������NULL�����̕�
	} else if ( nConvertedChar < cchWideChar ) {
		*lpWideCharStr = 0; //�Ō��NULL������
		++nConvertedChar; //�t������NULL�����̕�
	}

	return nConvertedChar;
}




/**	@brief	�}���`�o�C�g��������A���݂̃V�X�e������ɏ]���ă��C�h������ɕϊ����܂�
	@author OMRON HMI �������
	@date	2007.7.17
	@return	����ɕϊ��ł��AlpWideCharStr �������o�b�t�@�ɏ������܂ꂽ���C�h�����̎����B<!--
		-->�������AcchWideChar �� 0 ���w�肵���ꍇ�́A�ϊ����ʂ̊i�[�ɕK�v�ȃo�b�t�@�̃T�C�Y(�P��:���C�h�����̎���)���Ԃ�B
	@note 2006.06.21 [NSV670] �ϊ�ð��ق��ް�Ӽޭ�ى�����
 */
int MultiByteToWideChar(
	UINT     	CodePage,		/**< [in]	�R�[�h�y�[�W�iNS�ł̓V�X�e������ɂ���Ď����I�ɕϊ����@�����肳��邽�߁A���̃p�����[�^�͖��������j */
	DWORD    	dwFlags,		/**< [in]	�ϊ��t���O�iNS�ł̓V�X�e������ɂ���Ď����I�ɕϊ����@�����肳��邽�߁A���̃p�����[�^�͖��������j */
	LPCSTR		lpMultiByteStr,	/**< [in]	�ϊ����̃}���`�o�C�g������ */
	const int	cchMultiByte,	/**< [in]	�}���`�o�C�g������̃o�C�g���B-1���w�肷��ƁA�ŏ��ɏo������NULL�����܂ł�ϊ����� */
	LPWSTR		lpWideCharStr,	/**< [out]	�ϊ���̃��C�h�����񂪊i�[�����o�b�t�@ */
	const int	cchWideChar		/**< [in]	�ϊ���̃��C�h�����񂪊i�[�����o�b�t�@�̃T�C�Y�B0���w�肷��ƁA���̊֐��͕ϊ����ʂ̊i�[�ɕK�v�ȃo�b�t�@�̃T�C�Y�����C�h�����̎����P�ʂŕԂ� */
)
{
#ifndef _LINUX
	return MultiByteToWideCharCore(lpMultiByteStr,cchMultiByte,lpWideCharStr,cchWideChar,wincmn);
#else //_LINUX
	CodePage, dwFlags;	//�����̈����͎g�p���Ȃ�
	assert(cchWideChar % sizeof(WCHAR) == 0);

	int idx = 0;
	
	if (lpWideCharStr == NULL) //[NSV3 Porting] :: lpWideCharStr == NULL:: planio bug #142
	{
		idx = strlen(lpMultiByteStr);

		return (idx % 2) ? idx+1 : idx;
	}
	
	while( cchMultiByte == -1 || idx < cchMultiByte )
	{
		//if( idx < (cchWideChar/sizeof(WCHAR)) )
		if( idx < (cchWideChar) )  // [NSV3 Porting]: To read all characters upto null character
		{
			//ASCII�����̂ݕϊ�����Ƃ����O��
			lpWideCharStr[idx] = (WCHAR)lpMultiByteStr[idx];
		}
		idx++;
		if( lpMultiByteStr[idx] == '\0' && lpWideCharStr != NULL )
		{
			lpWideCharStr[idx] = (WCHAR)lpMultiByteStr[idx];  // [NSV3 Porting]: Terminate with null character
			break;
		}
	}
	return idx;
#endif //_LINUX
}
#endif
