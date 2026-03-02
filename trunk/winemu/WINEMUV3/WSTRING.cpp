// @(h) WSTRING.c  [SAKAUE_2000_09_13 データの大小比較を追加する]
// @(h) WSTRING.c
//===========================================================================
// Intacore for OS-9
// Windows-NT emulate function module.
// Auther: K. Hara (Aug.12.'99)
//===========================================================================
//	wcsncmp
//	wtoi
//===========================================================================
#include "runv3commoninclude.h"

//---------------------------------------------------------------------------
//Parameters
//Return Values
//---------------------------------------------------------------------------
WCHAR	*wcscpy(WCHAR *string1, const WCHAR *string2)
{
	const WCHAR *	pSrc;
	      WCHAR *	pDst;

	ASSERT(string1 != NULL);
	ASSERT(string2 != NULL);

	for( pDst = string1, pSrc = string2; *pSrc != '\0' ; pDst++, pSrc++ ) {
		*pDst = *pSrc;
	}
	*pDst = '\0';

	return( string1 );
}

//////////////////////////////////////////////////////////////////////////////
/**
 * ??????????????????????R?s?[??????B\n
 * source ?????? count ???????? dest ??R?s?[??????? dest ????????B
 * count ??dest ?????????????A?R?s?[???????????????I?? NULL ???? (\0) ??t???????B
 * count ?? dest ?????????Adest ??? count ???????? NULL ?????????????????B
 *
 * @param	WCHAR*			dest	I:?R?s?[?????? \n
 * @param	const WCHAR*	source	I:?R?s?[???????? \n
 * @param	size_t 			count	I:?R?s?[???????? \n
 *
 * @return	WCAHR*		?R?s?[???????? (dest) ????????B \n
 *
 * @note	KIMURA 2000/03/31 ?J???}?\?????o??? start
 *			dst??NULL??t?????????Bsrc??dst????????????src???????VC?????^?C????\?[?X?????????B\n
 *
 * @todo 1.	2007.07.19 [NSV700] ????????R?[?h?????????????????????????????????????B\n
 * 					   wcscpy??\?[?X???p?????
 * @todo 2.	2007.09.13 [APT07-010] wcsncpy??d?l???????B????\?[?X?????B\n
 */
WCHAR *wcsncpy(WCHAR *dest, const WCHAR *source, size_t count)
{
	WCHAR *start = dest;
	ASSERT(source != NULL);
	ASSERT(dest != NULL);
	while (count && (*dest++ = *source++))    /* copy string */
		count--;
	if (count)                              /* pad out with zeroes */
		while (--count)
			*dest++ = '\0';
	return(start);
}
//KIMURA 2000/03/31 ?J???}?\?????o??? end

//---------------------------------------------------------------------------
//Parameters
//Return Values
//---------------------------------------------------------------------------
size_t	wcslen(const WCHAR *string)
{
	size_t	nResult = 0;

	ASSERT(string != NULL);

	for( ; *string != '\0'; string++ ) {
		nResult++;
	}

	return( nResult );
}

//---------------------------------------------------------------------------
//Parameters
//Return Values
//---------------------------------------------------------------------------
int	wcscmp(const WCHAR *string1, const WCHAR *string2)
{
/* XXX */
	// [SAKAUE_2000_09_13]
	// [データの大小比較を追加する]
	int				nResult = 0;
	const WCHAR *	pS1;
	const WCHAR *	pS2;
	WCHAR wS1;
	WCHAR wS2;

	ASSERT(string1 != NULL);
	ASSERT(string2 != NULL);

	for( pS1 = string1, pS2 = string2; ; pS1++, pS2++ ) {
		wS1 = (((DWORD)(*pS1 >> 8) & 0xffL) | ((DWORD)(*pS1 & 0xffL) << 8));
		wS2 = (((DWORD)(*pS2 >> 8) & 0xffL) | ((DWORD)(*pS2 & 0xffL) << 8));
		if( wS1 == '\0' ) {
			if(  wS2 == '\0' ) {
				nResult = 0;
				break;
			}
			else {
				nResult = lstrlenW( pS2 )*-1;
				break;
			}
		}
		else if( wS2 == '\0' ) {
			nResult = lstrlenW( pS1 );
			break;
		}
		else if( wS1 < wS2 ) {
			nResult--;
			break;
		}
		else if( wS1 > wS2 ) {
			nResult++;
			break;
		}
	}

	return( nResult );
}

//---------------------------------------------------------------------------
//Parameters
//Return Values
//---------------------------------------------------------------------------
int	wcsncmp(const WCHAR *string1, const WCHAR *string2,size_t count)
{
	int				nResult = 1;
	const WCHAR *	pS1;
	const WCHAR *	pS2;

	for( pS1 = string1, pS2 = string2; nResult < count; pS1++, pS2++ ) {
		if( *pS1 == '\0' ) {
			if(  *pS2 == '\0' ) {
				nResult = 0;
				break;
			}
			else {
				nResult = lstrlenW( pS2 )*-1;
				break;
			}
		}
		else if( *pS2 == '\0' ) {
			nResult = lstrlenW( pS1 );
			break;
		}
		else if( *pS1 != *pS2 ) {
			break;
		}
		else {
			nResult++;
		}
	}

	return( nResult );
}

//---------------------------------------------------------------------------
//Parameters
//Return Values
//---------------------------------------------------------------------------
int	_wcsicmp( const WCHAR *string1, const WCHAR *string2 )
{
	return( lstrcmpiW( (LPCWSTR)string1, (LPCWSTR)string2) );
}

//---------------------------------------------------------------------------
//Parameters
//Return Values
//---------------------------------------------------------------------------
WCHAR *wcscat(WCHAR *string1, const WCHAR *string2)
{
	WCHAR	*dest;

	// ??????I?[??????
	for( dest = string1; *dest != '\0'; dest++ );

	return( wcscpy( dest, string2 ) );
}

//---------------------------------------------------------------------------
//Parameters
//Return Values
//---------------------------------------------------------------------------
int	_wtoi(const WCHAR *string)
{
	char	szTemp[64];
	int		i;
	LPCWSTR	lpSrc = string;
	LPSTR	lpDst = &szTemp[0];

	for( i = 0; i < 63; i++ ) {
		if( *lpSrc == '\0' ) {		// 終端(ヌル)文字の確認
			break;
		}
		*lpDst++ = *lpSrc++;
	}
	*lpDst = '\0';

	return( atoi( &szTemp[0] ) );
}

/*///////////////////////////////////////////////////////////////////
// ???????????????
*/
void strupr( char *buf )
{
	while ( *buf != NULL ){
		*buf = toupper( (int)*buf );
		buf++;
	}
}
/*///////////////////////////////////////////////////////////////////
// ??????????????????
*/
void strlwr( char *buf )
{
	while ( *buf != NULL ){
		*buf = tolower( (int)*buf );
		buf++;
	}
}

/**
 * ???C?h??????? long ?????l????????? \n
 * @param const wchar_t *string \n
 *      	I: ??????????? \n
 *
 * @return long ???????????l \n
 *
 */
long _wtol( const WCHAR *string )
{
	char	szTemp[64];
	int		i;
	LPCWSTR	lpSrc = string;
	LPSTR	lpDst = &szTemp[0];

	for( i = 0; i < 63; i++ ) {
		if( *lpSrc == '\0' ) {		// ?I?[(?k??)??????m?F
			break;
}
		*lpDst++ = *lpSrc++;
	}
	*lpDst = '\0';

	return( atol( &szTemp[0] ) );
}

long int _wtoll( const WCHAR *string )
{
	char	szTemp[64];
	int		i;
	LPCWSTR	lpSrc = string;
	LPSTR	lpDst = &szTemp[0];

	for( i = 0; i < 63; i++ ) {
		if( *lpSrc == '\0' ) {		// ?I?[(?k??)??????m?F
			break;
}
		*lpDst++ = *lpSrc++;
	}
	*lpDst = '\0';

	return( atoll( &szTemp[0] ) );
}
/**
 * 文字列から指定文字列のある\n
 * source の最初の count 文字数を dest にコピーしてから dest を返します。
 * count がdest の長さ以下の場合は、コピーした文字列に自動的に NULL 文字 (\0) を付けません。
 * count が dest より長い場合は、dest には count の長さまで NULL 文字が埋め込まれます。
 *
 * @param	WCHAR*			dest	I:コピー先文字列 \n
 * @param	const WCHAR*	source	I:コピー元文字列 \n
 * @param	size_t 			count	I:コピー元文字列 \n
 *
 * @return	WCAHR*		コピー先の文字列 (dest) を返します。 \n
 *
 * @note	KIMURA 2000/03/31 カンマ表示が出ない start
 *			dstにNULLを付けてしまう。srcとdstが同じものの場合srcを壊すのでVCランタイムのソースに入れ替える。\n
 *
 * @todo 1.	2007.07.19 [NSV700] もともとのコードだと文字数がぴったりの場合しかうまくいかない。\n
 * 					   wcscpyのソースを流用し再作成
 * @todo 2.	2007.09.13 wcsncpyの仕様を取り違え。元のソースに戻す。\n
 */
WCHAR * wcstok(WCHAR *string, const WCHAR *control)
{
	WCHAR			*token = NULL, *pret = NULL;
	const	WCHAR	*ctl = NULL;
	static	WCHAR	*nextoken = NULL;
	/* If string==NULL, continue with previous string */
	if (!string) {
		string = nextoken;
	}
	/* Find beginning of token (skip over leading delimiters). Note that
	* there is no token iff this loop sets string to point to the terminal
	* null (*string == '\0') */
	/* 0x0A '\n' special deal */ 
	while (*string) {
/***		for (ctl = control; *ctl && *ctl != *string && *string != 0x0A; ctl++) {	***/
		for (ctl = control; *ctl && *ctl != *string; ctl++) {
			;
		}
		if (!*ctl) {
			break;
		}
		string++;
	}

	token = string;

	/* Find the end of the token. If it is not the end of the string,
	* put a null there. */
	for ( ; *string ; string++ ) {
/***		for (ctl = control; *ctl && *ctl != *string && *string != 0x0A; ctl++) {	***/
		for (ctl = control; *ctl && *ctl != *string; ctl++) {
			;
		}
		if (*ctl) {
			pret = string;
			*string++ = '\0';
			break;
		}
	}

	/* Update nextoken (or the corresponding field in the per-thread data
	* structure */
	nextoken = string;

	/* Determine if a token has been found. */
/***	if (token == string) {	***/
	if (token == string) {
		return NULL;
	}
	else {
		return pret;
	}
}

		
WCHAR *_wcsrev(WCHAR *str)
{
	return str;
}

/*********************************************************************************/
/* Function name:	wchar_search				  		    					 */
/* Function description	:to search the special char in the VNC FTP string		 */
/* @Parameters Function parameters description: whide char string as arguement	 */
/* @return return value: True if special char found/False if not foubd 			 */
/* @note Date(2019.07.11) [NSV3]***************************************************/
#ifdef _LINUX
bool wcs_spclchrsearch(short *t){
	wchar_t ch1='`',ch2='|',ch3 ='=';
	for(int i=0;i<wcslen(t);i++){
		if(t[i]==ch1||t[i]==ch2||t[i]==ch3)
		return true;

	}

	return false;

}
/*********************************************************************************/
/* Function name:	wcs_spacesearch				  		    					 */
/* Function description	:to search the space char in the VNC FTP string		 */
/* @Parameters Function parameters description: wide char string as arguement	 */
/* @return return value: True if space char found/False if not found 			 */
/* @note Date(2019.07.11) [NSV3]***************************************************/
bool wcs_spacesearch(short *t){			// function added for space char  search
	wchar_t ch1=' ',ch2=0x2000;			// 0x2000 for space char on virtual keyboard
		for(int i=0;i<wcslen(t);i++){
			//printf("char %d =;%c, %x ,%d \n ",i,t[i],t[i],t[i]);
			if(t[i]==ch1||t[i]==ch2)
			return true;

		}

		return false;

}
#endif
