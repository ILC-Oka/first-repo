// @(h) GetDateFormatW.c
/*
//===========================================================================
// Intacore for OS-9
// Windows-NT emulate function module.
// Auther: T. Shimizu (Aug.23.'99)
//===========================================================================
// GetDateFormat 
//	The GetDateFormat function formats a date as a date string for a specified
//	locale. The function formats either a specified date or the local system date. 
//===========================================================================
*/
/*KIMURA 2000/09/29 日付入力後の表示まちがい 00年9月26日 月曜日26*/
/*KIMURA 2000/10/05 yyなのに４桁表示する*/
#include "runv3commoninclude.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

/*
//---------------------------------------------------------------------------
//Parameters
// LCID Locale					locale for which date is to be formatted 
// DWORD dwFlags				flags specifying function options 
// CONST SYSTEMTIME *lpDate		date to be formatted 
// LPCTSTR lpFormat				date format string 
// LPTSTR lpDateStr				buffer for storing formatted string 
// int cchDate					size of buffer 
//
//Return Values
//	If the function succeeds, the return value is the number of bytes
//	(ANSI version) or characters (Unicode version) written to the lpDateStr
//	buffer, or if the cchDate parameter is zero, the number of bytes or 
//	characters required to hold the formatted date string.
//---------------------------------------------------------------------------
*/

short	nLangSet = 1;		/* English */

char	cDayOfWeek_J[7][10] = {
"日曜日","月曜日","火曜日","水曜日","木曜日","金曜日","土曜日"
};

char	cDayOfWeek_E[7][10] = {
"Sunday","Monday","Tuesday","Wednesday","Thursday","Friday","Saturday"
};

char	cMonOfYear_E[12][16] = {
"January","February","March","April","May","June",
"July","August","September","October","November","December"
};

/*****************************************************************************/
/*****************************************************************************/
/**
* GetDateFormatWの説明\n
* @todo 1.	2007.07.07 [NSV700] リソース化に伴い、擬似的日本語にする切換削除
*/
int
WINAPI
GetDateFormatW(
LCID     			Locale,
DWORD    			dwFlags,
CONST SYSTEMTIME	*lpDate,
LPCWSTR				lpFormat,
LPWSTR				lpDateStr,
int					cchDate)
{
	int			i;
	int			j;
	long		len;
	LPCWSTR		lpWk;
	WCHAR		cWk[16];
	wchar_t		wcTemp;
	WCHAR		*cForm;
	short		nLangTemp=LANG_JPN;

	/********************************/
	/* 初期処理                     */
	/********************************/
	lpWk = (LPWSTR)lpFormat;
	len = lstrlenW( lpWk );
	if ( cchDate == 0 ) cchDate = 256;
	cForm = (WCHAR *)malloc( (cchDate+4)*2 );
	memset( cForm, 0x00, cchDate*2 );

	/// todo 1. [NSV700] 擬似的日本語モードにするとパフォーマンスが劣化するため削除(ﾘｿｰｽに日本語ﾘｿｰｽ埋め込む)
	/* APT20-218 日時処理中はシステム言語を擬似的に日本語にする 2002.02.07 T.Shimizu */

	/********************************/
	/* フォーマットから変換         */
	/********************************/
	for( i=j=0 ; i<len ; i++ ){
/*KIMURA 2000/09/29 日付入力後の表示まちがい 00年9月26日 月曜日26 start*/
/* フォーマット文字列がNULL なら終了する */
		if( *lpWk == 0 ){
			cForm[j] = '\0';
			break;
		}
/*KIMURA 2000/09/29 日付入力後の表示まちがい 00年9月26日 月曜日26 end*/
		switch( *lpWk ){
		case 'y' :								/* 年 */
/*KIMURA 2000/10/05 yyなのに４桁表示する start*/
/*			if( *(lpWk+3) == 'y' ){*/
/* チェックがあまい */
			if( (*(lpWk+1) == 'y') && (*(lpWk+2) == 'y') && (*(lpWk+3) == 'y') ){
/*KIMURA 2000/10/05 yyなのに４桁表示する end*/
				swprintf( cWk, "%04d", lpDate->wYear );
				lpWk += 3;
			}
			else if( *(lpWk+1) == 'y' ){
				swprintf( cWk, "%02d", lpDate->wYear%100 );
				lpWk += 1;
			}
			else{
				swprintf( cWk, "%d", lpDate->wYear%100 );
			}
			lstrcatW( cForm, cWk );
			j += lstrlenW( cWk );
			break;

		case 'm' :								/* 月 */
			if( *(lpWk+1) == 'm' ){
				swprintf( cWk, "%02d", lpDate->wMonth );
				lpWk += 1;
			}
			else{
				swprintf( cWk, "%d", lpDate->wMonth );
			}
			lstrcatW( cForm, cWk );
			j += lstrlenW( cWk );
			break;

		case 'M' :								/* 月 */
			if( *(lpWk+1) == 'M' && *(lpWk+2) == 'M' && *(lpWk+3) == 'M' ){
				MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, (LPSTR)cMonOfYear_E[lpDate->wMonth-1],
									 16, cWk, 16 );
				lpWk += 3;
			}
			else if( *(lpWk+1) == 'M' && *(lpWk+2) == 'M' ){
				MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, (LPSTR)cMonOfYear_E[lpDate->wMonth-1],
									 3, cWk, 16 );
				cWk[3] = '\0';
				lpWk += 2;
			}
			else{
				cForm[j] = *lpWk;
				cForm[j+1] = '\0';
				j++;
				break;
			}
			lstrcatW( cForm, cWk );
			j += lstrlenW( cWk );
			break;

		case 'd' :								/* 日 or 曜日 */
			if( *(lpWk+1) == 'd' && *(lpWk+2) == 'd' && *(lpWk+3) == 'd' ){
				MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, (LPSTR)cDayOfWeek_J[lpDate->wDayOfWeek], 6, cWk, 10 );
				lpWk += 3;
			}
			else if( *(lpWk+1) == 'd' && *(lpWk+2) == 'd' ){
				MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, (LPSTR)cDayOfWeek_J[lpDate->wDayOfWeek], 2, cWk, 10 );
				cWk[1] = '\0';
				lpWk += 2;
			}
			else if( *(lpWk+1) == 'd' ){
				swprintf( cWk, "%02d", lpDate->wDay );
				lpWk += 1;
			}
			else{
				swprintf( cWk, "%d", lpDate->wDay );
			}
			lstrcatW( cForm, cWk );
			j += lstrlenW( cWk );
			break;

		case 'D' :								/* 曜日 */
			if( *(lpWk+1) == 'D' && *(lpWk+2) == 'D' ){
				MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, (LPSTR)cDayOfWeek_E[lpDate->wDayOfWeek], 3, cWk, 10 );
				cWk[3] = '\0';
				lpWk += 2;
			} else {
				cForm[j] = *lpWk;
				cForm[j+1] = '\0';
				j++;
				break;
			}
			lstrcatW( cForm, cWk );
			j += lstrlenW( cWk );
			break;

		default:
			cForm[j] = *lpWk;
			cForm[j+1] = '\0';
			j++;
			break;
		}
		lpWk++;

		/* バッファ不足エラー */
		if( cchDate < j ){
			free( (void *)cForm );
			return( 0 );
		}
	}

	/* 作成した文字列をコピー */
	lstrcpyW( lpDateStr, cForm );
	if(cForm != NULL) {
		free(cForm);
	}

	/// todo 1. [NSV700] 擬似的日本語モードにするとパフォーマンスが劣化するため削除(ﾘｿｰｽに日本語ﾘｿｰｽ埋め込む)
	/* APT20-218 日時処理中はシステム言語を擬似的に日本語にする 2002.02.07 T.Shimizu */
	return( j );
}

/*****************************************************************************/
#ifndef UNICODE
int
WINAPI
GetDateFormatA(
LCID     			Locale,
DWORD    			dwFlags,
CONST SYSTEMTIME	*lpDate,
LPCSTR				lpFormat,
LPSTR				lpDateStr,
int					cchDate)
{
	int			i;
	int			j;
	long		len;
	LPCSTR		lpWk;
	char		cWk[16];
	char		*cForm;

	/********************************/
	/* 初期処理                     */
	/********************************/
	lpWk = (LPCSTR)lpFormat;
	len = strlen( lpWk );
	if ( cchDate == 0 ) cchDate = 256;
	cForm = (char *)malloc( cchDate+4 );
	memset( cForm, 0x00, cchDate );

	/********************************/
	/* フォーマットから変換         */
	/********************************/
	for( i=j=0 ; i<len ; i++ ){
		switch( *lpWk ){
		case 'y' :								/* 年 */
			if( (*(lpWk+1) == 'y') && (*(lpWk+2) == 'y') && (*(lpWk+3) == 'y') ){
				sprintf( cWk, "%04d", lpDate->wYear );
				lpWk += 3;
			}
			else if( *(lpWk+1) == 'y' ){
				sprintf( cWk, "%02d", lpDate->wYear%100 );
				lpWk += 1;
			}
			else{
				sprintf( cWk, "%d", lpDate->wYear%100 );
			}
			strcat( cForm, cWk );
			j += strlen( cWk );
			break;

		case 'm' :								/* 月 */
			if( *(lpWk+1) == 'm' ){
				sprintf( cWk, "%02d", lpDate->wMonth );
				lpWk += 1;
			}
			else{
				sprintf( cWk, "%d", lpDate->wMonth );
			}
			strcat( cForm, cWk );
			j += lstrlenW( cWk );
			break;

		case 'M' :								/* 月 */
			if( *(lpWk+1) == 'M' && *(lpWk+2) == 'M' && *(lpWk+3) == 'M' ){
				strcpy( cWk, cMonOfYear_E[lpDate->wMonth-1] );
				lpWk += 3;
			}
			else if( *(lpWk+1) == 'M' && *(lpWk+2) == 'M' ){
				strcpy( cWk, cMonOfYear_E[lpDate->wMonth-1] );
				cWk[3] = '\0';
				lpWk += 2;
			}
			else{
				cForm[j] = *lpWk;
				cForm[j+1] = '\0';
				j++;
				break;
			}
			strcat( cForm, cWk );
			j += strlen( cWk );
			break;

		case 'd' :								/* 日 */
			if( *(lpWk+1) == 'd' && *(lpWk+2) == 'd' && *(lpWk+3) == 'd' ){
				strcpy( cWk, cDayOfWeek_J[lpDate->wDayOfWeek] );
				lpWk += 3;
			}
			else if( *(lpWk+1) == 'd' ){
				sprintf( cWk, "%02d", lpDate->wDay );
				lpWk += 1;
			}
			else{
				sprintf( cWk, "%d", lpDate->wDay );
			}
			strcat( cForm, cWk );
			j += strlen( cWk );
			break;

		case 'D' :								/* 曜日 */
			if( *(lpWk+1) == 'D' && *(lpWk+2) == 'D' ){
				strcpy( cWk, cDayOfWeek_E[lpDate->wDayOfWeek] );
				cWk[3] = '\0';
				lpWk += 2;
			} else {
				cForm[j] = *lpWk;
				cForm[j+1] = '\0';
				j++;
				break;
			}
			lstrcatW( cForm, cWk );
			j += lstrlenW( cWk );
			break;

		default:
			cForm[j] = *lpWk;
			cForm[j+1] = '\0';
			j++;
			break;
		}
		lpWk++;

		/* バッファ不足エラー */
		if( cchDate < j ){
			free( cForm );
			return( 0 );
		}
	}

	/* 作成した文字列をコピー */
	strcpy( (char *)lpDateStr, cForm );
// 00/08/13
	if(cForm != NULL)
		free(cForm);
	return( j );
}
#endif /* UNICODE */

