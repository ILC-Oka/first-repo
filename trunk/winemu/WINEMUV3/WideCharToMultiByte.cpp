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

#ifdef DMALLOC
#include "dmalloc.h"
#endif

extern COMMON_DATA *wincmn;


typedef struct tagCnvTbl {
	WORD 		ColLin[0x100][0x100];				// ウィンドウメッセージ
} CNVTBL;
typedef CNVTBL *	PCNVTBL;

static	int WideCharToUtf8( const WCHAR *pUcsStr, int nUcsSize,	char *pUtf8Str,	int nMultiByteSize,	bool bBigEndian );
static	int Ucs2toUtf8( const WCHAR *pUcs2, int nUcsNumOfChar, char *pUtf8, int nMultiByteMaxSize,  bool bBigEndian );
//===============================================
// NSV3 Porting: added to swap data
//===============================================
#ifdef _LINUX
#define SWAPWORD(a)		((a>>8)&0xff)|((a<<8)&0xff00)
#endif
/**	@brief	ワイド文字をマルチバイト文字列に変換する
	@date	2007.7.17 OMRON HMI 高橋 繁体字中国語対応＆リファクタリングにより作成
	@return マルチバイト文字に変換され lpMultiByteStr に書き込まれたバイト数（自動で付加されるNULLの分を含む）
	@author	OMRON HMI 高橋

	ワイド文字をマルチバイト文字列に変換します。

	ワイド文字に対応するマルチバイト文字が存在しない場合は '?'(3Fh)に置き換えます。

	この関数は、変換が終了したあと、変換後のバイト数が cchMultiByte バイトに<!--
 -->達していない場合には、NULL を 1 または 2 バイト付加します。<!--
 -->付加される NULL のバイト数は、変換後のマルチバイト文字列のバイト数が奇数のときは 1 バイト、<!--
 -->偶数のときは 2 バイトです。

	返り値のバイト数には、自動的に付加された NULL のバイト数も含みます。従って、返り値は文字列の長さとは必ずしも一致しません。
*/
static inline int WideCharToMultiByteCore(
	LPCWSTR		lpWideCharStr,	/**< 変換元ワイド文字列 */
	const int	cchWideChar,	/**< 変換元ワイド文字列の文字数。-1を指定した場合はNULL終端されているものと見なして自動で計算される */
	LPSTR		lpMultiByteStr,	/**< 変換後のマルチバイト文字列を書き込むバッファ */
	const int	cchMultiByte	/**< 変換後のマルチバイト文字列を書き込むバッファのバイト数 */
)
{
	int nByteOfMbStrConverted = 0; //コンバートされたあとのマルチバイト文字列のバイト数
	// 変換テーブルの内容は、システム言語によって下表のようになる
	// 		システム言語 →		日本語			簡体字中国語		繁体字中国語	その他
	// pConversionTable			Unicode->SJIS	Unicode->GB2312		Unicode->BIG5	Unicode->SJIS
	// pConversionTable1252		---------------------- Unicode->ISO8859-1 -----------------------
	PCNVTBL  pConversionTable     = (PCNVTBL)wincmn->get_hInstance_DataPoint(wincmn->get_hInstanceWtoM(2));
	int      nLangType = wincmn->getnSysLangType();
	const int nRealLengthOfWcStr = cchWideChar>=0 ? cchWideChar : wcslen(lpWideCharStr)+1;

	TRACE19(("WideCharToMultiByteCore(%x,%x,%x):%d uMbChar=\n",((char *)lpWideCharStr)[0],((char *)lpWideCharStr)[1],((char *)lpWideCharStr)[2] , nRealLengthOfWcStr));
	
	nByteOfMbStrConverted = 0;
	for(int i=0; i<nRealLengthOfWcStr; ++i)
	{
		//変換表はUnicodeフルセット分用意されているので、まずは単純に表を引く
		WORD uMbChar;
		if ( (nLangType != LANG_JPN)  &&  (*lpWideCharStr <= 0x00FF) ) {
			uMbChar = (BYTE)((*lpWideCharStr)&0xFF);	//日本語以外の言語で0xFFまでの文字はLatin1252に従う
		} else {
			uMbChar = pConversionTable->ColLin[((*lpWideCharStr)>>8)&0xFF][(*lpWideCharStr)&0xFF];
			// [NSV3 Porting]: 9425 Debugging
//=====================================================
// NSV3 Porting: swap data loaded from conversion files
//=====================================================

			TRACE19((":%x",uMbChar));

#ifdef _LINUX
			if(((char *)&uMbChar)[0] == 0)
			{
				uMbChar = SWAPWORD(uMbChar);
			}
#endif
		}
		//変換後のキャラクタがシングルバイトの場合は1バイトだけ足す
		if ( uMbChar <= 0xFF ) {
			//nByteOfMbStrConvertedが0であれば必要バイト数のみ数えるためバッファには書き込まない
			if ( cchMultiByte != 0 ) {
				//変換後のバッファをはみ出す場合はここで終了
				if ( nByteOfMbStrConverted >= cchMultiByte ) { break; }
				//バッファに文字を書き込み、ポインタを1バイト先へ進める
				*(lpMultiByteStr++) = (BYTE)uMbChar;
			}
			++nByteOfMbStrConverted;
		} else {	//2バイト文字の場合は2バイト足す
			//nByteOfMbStrConvertedが0であれば必要バイト数のみ数えるためバッファには書き込まない
			if ( cchMultiByte != 0 ) {
				//変換後のバッファをはみ出す場合はここで終了
				if ( nByteOfMbStrConverted >= cchMultiByte - 1 ) { break; }
				//バッファに文字を書き込み、ポインタを2バイト先へ進める
//================================
// [NSV3 Porting]: 9425
//================================
#ifdef CPU_BIGEND
				*(lpMultiByteStr++) = *( ((LPCSTR)&uMbChar) );
				*(lpMultiByteStr++) = *( ((LPCSTR)&uMbChar) + 1 );
#else
#ifdef _LINUX
				*(lpMultiByteStr++) = *( ((LPCSTR)&uMbChar) );
				*(lpMultiByteStr++) = *( ((LPCSTR)&uMbChar) + 1 );

#else
				*(lpMultiByteStr++) = *( ((LPCSTR)&uMbChar) + 1 );
				*(lpMultiByteStr++) = *( ((LPCSTR)&uMbChar) );
#endif
#endif
			}
			nByteOfMbStrConverted += 2;
		}
		++lpWideCharStr;
	}
	if ( nByteOfMbStrConverted < cchMultiByte ) {
		*lpMultiByteStr = 0;	//終端にNULLを付加
		if ( ((nByteOfMbStrConverted & 0x0001) == 0 )  &&
		     nByteOfMbStrConverted + 1 < cchMultiByte
		) {	//変換後文字列のバイト数が偶数のときはさらにもう1つNULLを付加(データ管理をワード単位で行うNSの仕様による)
			*(lpMultiByteStr+1) = 0;
		}
	}
	//この直上のコードで付加されるNULLの分を足す
	nByteOfMbStrConverted += ((nByteOfMbStrConverted & 0x0001) == 0 ) ? 2 : 1;

	TRACE19(("\n"));
	return nByteOfMbStrConverted;
}


/**	@brief	ワイド文字をマルチバイト文字列に変換する
	@date	2007.7.17 OMRON HMI 高橋 繁体字中国語対応＆リファクタリングにより作成
	@return マルチバイト文字に変換され lpMultiByteStr に書き込まれたバイト数（自動で付加されるNULLの分を含む）
	@author	OMRON HMI 高橋

	ワイド文字をマルチバイト文字列に変換します。

	ワイド文字に対応するマルチバイト文字が存在しない場合は '?'(3Fh)に置き換えます。

	この関数は、変換が終了したあと、変換後のバイト数が cchMultiByte バイトに<!--
 -->達していない場合には、NULL を 1 または 2 バイト付加します。<!--
 -->付加される NULL のバイト数は、変換後のマルチバイト文字列のバイト数が奇数のときは 1 バイト、<!--
 -->偶数のときは 2 バイトです。

	返り値のバイト数には、自動的に付加された NULL のバイト数も含みます。従って、返り値は文字列の長さとは必ずしも一致しません。

	@note 2006.06.21 [NSV670] 変換テーブルをデータモジュール化する
 *	2009.11.17 N.II: UTF8の変換に対応。ただし、BigEndianのみ。TrendProcにも同じ機能の関数が存在しますが、そちらはUTF8対応は行いません。
 */
int	WideCharToMultiByte(UINT	CodePage,			/**< コードページ(NSでは無視される。NSではシステム言語により変換ルールを自動判定するため) */
						DWORD	dwFlags,			/**< 変換フラグ(NSでは無視される。NSでは変換不能文字を常に '?'(3Fh) に置き換えます) */
						LPCWSTR	lpWideCharStr, 		/**< 変換元ワイド文字列 */
						int		cchWideChar,		/**< 変換元ワイド文字列の文字数。-1を指定した場合はNULL終端されているものと見なして自動で計算される */
						LPSTR	lpMultiByteStr, 	/**< 変換後のマルチバイト文字列を書き込むバッファ */
						int		cchMultiByte,		/**< 変換後のマルチバイト文字列を書き込むバッファのバイト数（NULL分も含んだサイズを指定してください。） */
						LPCSTR	lpDefaultChar, 		/**< 変換不能文字を置き換えるためのデフォルト文字(NSでは無視される。NSでは変換不能文字を常に '?'(3Fh) に置き換えます) */
						LPBOOL	lpUsedDefaultChar)	/**< デフォルト文字が使用されたかどうかをここに取得します。(NSでは無視される) */
{
	if(CP_UTF8 == CodePage)
	{

		return WideCharToUtf8((const WCHAR*)lpWideCharStr, cchWideChar, (char*)lpMultiByteStr, cchMultiByte, true);
	}
	else
	{
		return WideCharToMultiByteCore(lpWideCharStr, cchWideChar, lpMultiByteStr, cchMultiByte);
	}
}


/**
 * @brief UTF-16(BE/LE) -> UTF-8 へ文字列のコード変換
 * @param char* pUtf8Str \n
 *		I:  変換元UTF-16文字列へのポインタ
 * @param int nMultiByteSize \n
 *		I:  文字列の長さ   -1:文字サイズを自動で取得する。
 * @param WCHAR* pUcsStr \n
 *		O:  バッファアドレス
 * @param int nUcsSize \n
 *		I: バッファサイズ(文字数＋NULL分確保すること)
 * @param bool bBigEndian \n
 *		I: ビッグエンディアンに変換するならtrue
 * @return int \n
 *		変換した文字数\n
 */
static	int WideCharToUtf8(
	const WCHAR *pUcsStr,
	int nUcsSize,
	char *pUtf8Str,
	int nMultiByteSize,
	bool bBigEndian )
{
	// 文字列が実体を持っているかチェック
	if( pUtf8Str == NULL || pUcsStr == NULL || nMultiByteSize <= 0 ){
		return 0;
	}
	// 文字列の長さが指定されているかチェック。-1なら自動取得。
	if( nUcsSize == -1 ){
		nUcsSize = 	wcslen(pUcsStr);
	}
	// 文字列の長さが0でないことをチェック。
    if( nUcsSize <= 0 ){
    	return 0;
    }

    return Ucs2toUtf8( pUcsStr, nUcsSize,pUtf8Str, nMultiByteSize, bBigEndian );
}

/**
 * @brief UTF-16(BE/LE) -> UTF-8 へ文字列のコード変換
 * @param WCHAR* pUcs2 \n
 *		I:  変換元UTF16（UCS2）文字列へのポインタ
 * @param int nUcsNumOfChar \n
 *		I:  文字列の長さ(文字数)
 * @param char* pUtf8 \n
 *		O:  変換後UTF-8文字列格納用バッファアドレス
 * @param int nMultiByteMaxSize \n
 *		I: 変換可能なバイト数
 * @param bool bBigEndian \n
 *		I: ビッグエンディアンに変換するならtrue
 * @return int \n
 *		変換した文字数\n
 */
static	int Ucs2toUtf8( const WCHAR *pUcs2, int nUcsNumOfChar, char *pUtf8, int nMultiByteMaxSize,  bool bBigEndian )
{
    int nUcs2=0;
    int nUtf8=0;
    WCHAR	ucsChar=0;

    for ( nUcs2=0; nUcs2 < nUcsNumOfChar; nUcs2++)
    {
        if ( !bBigEndian )
        {
			// リトルエンディアンにする処理
			char cHigh = ((pUcs2[nUcs2] >> 8) & 0x00ff);
			char cLow = (pUcs2[nUcs2] & 0x00ff);
			ucsChar = (cLow << 8) | cHigh;
		}
		else
		{
			ucsChar=pUcs2[nUcs2];
		}
		if ( ( ucsChar & 0xFF80) == 0x0000) {			// 1byte data?
			if(nUtf8 >= (nMultiByteMaxSize-1))			// -1はNULL文字の分
			{	// 書き込み先バッファが一杯でないかチェック
				break;
			}
			pUtf8[nUtf8]=(char)(ucsChar & 0x7f);
		    nUtf8 += 1;
		}
		else if ( ( ucsChar & 0xF800) == 0x0000)		// 2byte data?
		{
			if((nUtf8+1) >= (nMultiByteMaxSize-1))		// -1はNULL文字の分
			{	// 書き込み先バッファが一杯でないかチェック
				break;
			}
			pUtf8[nUtf8] = 0xC0 | ((ucsChar>>6)&0x001F);	//6-10bitを取り出す
		    nUtf8 += 1;
			pUtf8[nUtf8] = 0x80 | (ucsChar & 0x003F);		//0-5bitを取り出す
		    nUtf8 += 1;
		}
		else											// 3byte data?（元データがUCS2なので、3byte以上のデータはありえない。）
		{
			if((nUtf8+2) >= (nMultiByteMaxSize-1))		// -1はNULL文字の分
			{	// 書き込み先バッファが一杯でないかチェック
				break;
			}
			pUtf8[nUtf8] = 0xE0 | ((ucsChar>>12)&0x000F);	//12-15bitを取り出す
		    nUtf8 += 1;
			pUtf8[nUtf8] = 0x80 | ((ucsChar>>6)&0x003F);	//6-11bitを取り出す
		    nUtf8 += 1;
			pUtf8[nUtf8] = 0x80 | (ucsChar & 0x003F);		//0-5bitを取り出す
		    nUtf8 += 1;
		}
    }
    pUtf8[nUtf8] = '\0';

    return nUtf8;
}

#if 0
/**	@brief	???C?h???????}???`?o?C?g?????????????
	@date	2007.7.17 OMRON HMI ???? ?????????????????t?@?N?^?????O?????
	@return ?}???`?o?C?g???????????? lpMultiByteStr ???????????o?C?g???i??????t???????NULL????????j
	@author	OMRON HMI ????

	???C?h???????}???`?o?C?g???????????????B

	???C?h????????????}???`?o?C?g?????????????????? '?'(3Fh)??u??????????B

	????????A??????I??????????A??????o?C?g???? cchMultiByte ?o?C?g??<!--
 -->?B?????????????ANULL ?? 1 ????? 2 ?o?C?g?t????????B<!--
 -->?t??????? NULL ??o?C?g????A??????}???`?o?C?g???????o?C?g???????????? 1 ?o?C?g?A<!--
 -->?????????? 2 ?o?C?g????B

	???l??o?C?g?????A?????I??t?????? NULL ??o?C?g??????????B?]????A???l??????????????K????????v???????B

	@note 2006.06.21 [NSV670] ????e?[?u?????f?[?^???W???[????????
 */
int	WideCharToMultiByte(UINT	/*CodePage*/,			/**< ?R?[?h?y?[?W(NS???????????BNS???V?X?e??????????????[????????????????) */
						DWORD	/*dwFlags*/,			/**< ????t???O(NS???????????BNS??????s?\????????? '?'(3Fh) ??u?????????) */
						LPCWSTR	lpWideCharStr, 		/**< ????????C?h?????? */
						int		cchWideChar,		/**< ????????C?h?????????????B-1???w????????NULL?I?[???????????????????????v?Z????? */
						LPSTR	lpMultiByteStr, 	/**< ??????}???`?o?C?g???????????????o?b?t?@ */
						int		cchMultiByte,		/**< ??????}???`?o?C?g???????????????o?b?t?@??o?C?g?? */
						LPCSTR	/*lpDefaultChar*/, 		/**< ????s?\??????u???????????f?t?H???g????(NS???????????BNS??????s?\????????? '?'(3Fh) ??u?????????) */
						LPBOOL	/*lpUsedDefaultChar*/)	/**< ?f?t?H???g???????g?p???????????????????��??????B(NS???????????) */
{
	if(cchWideChar == -1)
	{
		cchWideChar = wcslen(lpWideCharStr);
	}

	if( lpMultiByteStr != NULL && lpWideCharStr != NULL && 0 < cchMultiByte )
	{
		//�I��������t�����鏈�����߂�ǂ������̂ŁA�͂��߂���o�͐�o�b�t�@��0���߂��Ă��܂����I
		memset(lpMultiByteStr, 0, cchMultiByte);

		//�v���g�^�C�v�Ȃ̂�ASCII�����݂̂̕ϊ�
		for( int idx=0; idx<cchWideChar; ++idx )
		{
			*lpMultiByteStr = (CHAR)(*lpWideCharStr);
			++lpMultiByteStr;
			++lpWideCharStr;
			if( *lpWideCharStr == L'\0')
				break;
		}
	}
	return 0;
}
#endif
