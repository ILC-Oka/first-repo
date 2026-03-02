// @(h) GetTimeFormatW.c
/*
//===========================================================================
// Intacore for OS-9
// Windows-NT emulate function module.
// Auther: T. Shimizu (Aug.23.'99)
//===========================================================================
// GetTimeFormat 
//	The GetTimeFormat function formats a time as a time string for a specified
//	locale. The function formats either a specified time or the local system time. 
//===========================================================================
*/
#include "runv3commoninclude.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif


/*
//---------------------------------------------------------------------------
//Parameters
// LCID Locale					locale for which time is to be formatted 
// DWORD dwFlags				flags specifying function options 
// CONST SYSTEMTIME *lpTime		time to be formatted 
// LPCTSTR lpFormat				time format string 
// LPTSTR lpTimeStr				buffer for storing formatted string 
// int cchTime					size of buffer 
//
//Return Values
//	If the function succeeds, the return value is the number of bytes
//	(ANSI version) or characters (Unicode version) written to the lpTimeStr
//	buffer, or if the cchTime parameter is zero, the number of bytes or 
//	characters required to hold the formatted date string.
//---------------------------------------------------------------------------
*/

char	cTimeFlg[4][8] = {
"午前","午後","AM","PM"
};

/*****************************************************************************/
/**
* GetTimeFormatWの説明\n
* @todo 1.	2007.07.07 [NSV700] リソース化に伴い、擬似的日本語にする切換削除
*/
int SetTimeFormatLang( char *pAM, char *pPM ){
	strcpy( cTimeFlg[0], pAM );
	strcpy( cTimeFlg[1], pPM );
#ifdef NB_V1 //暫定 ：6.6のツールチェイン対応 戻り値があるのにreturnしていない
	return 0;
#endif
};
/* XXX *//* no use? */
int
WINAPI
GetTimeFormatW(
LCID     			Locale,
DWORD    			dwFlags,
CONST SYSTEMTIME 	*lpTime,
LPCWSTR				lpFormat,
LPWSTR				lpTimeStr,
int					cchTime)
{
	int			i;
	int			j;
	long		len;
	LPCWSTR		lpWk;
	WCHAR		cWk[16];
	wchar_t		wcTemp;
	WCHAR		*cForm;
	WORD		whour;
	WORD		wFlg = 0;
	short		nLangTemp=LANG_JPN;

	/********************************/
	/* 初期処理                     */
	/********************************/
	lpWk = (LPWSTR)lpFormat;
	len = lstrlenW( lpWk );
	if ( cchTime == 0 ) cchTime = 256;
	cForm = (WCHAR *)malloc( (cchTime+4)*2 );
	memset( cForm, 0x00, cchTime*2 );
	/// todo 1. [NSV700] 擬似的日本語モードにするとパフォーマンスが劣化するため削除(ﾘｿｰｽに日本語ﾘｿｰｽ埋め込む)
	/* APT20-218 日時処理中はシステム言語を擬似的に日本語にする 2002.02.07 T.Shimizu */
	/********************************/
	/* 時間から午前中か午後かを判断 */
	/********************************/
	whour = lpTime->wHour;
	if ( whour >= 12 ){
		whour -= 12;
		wFlg   = 1;
	}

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
		case 'h' :								/* 時間（12H）*/
			if( *(lpWk+1) == 'h' ){
				swprintf( cWk, "%02d", whour );
				lpWk += 1;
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
		case 'H' :								/* 時間（24H）*/
			if( *(lpWk+1) == 'H' ){
				swprintf( cWk, "%02d", lpTime->wHour );
				lpWk += 1;
			}
			else{
				swprintf( cWk, "%d", lpTime->wHour );
			}
			lstrcatW( cForm, cWk );
			j += lstrlenW( cWk );
			break;
		case 'm' :								/* 分 */
			if( *(lpWk+1) == 'm' ){
				swprintf( cWk, "%02d", lpTime->wMinute );
				lpWk += 1;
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
		case 's' :								/* 秒 */
			if( *(lpWk+1) == 's' ){
				swprintf( cWk, "%02d", lpTime->wSecond );
				lpWk += 1;
			}
			else{
				cForm[j] = *lpWk;
				cForm[j+1] = '\0';
				j++;
				break;
			}
			cWk[2]=0;
			lstrcatW( cForm, cWk );
			j += lstrlenW( cWk );
			break;
		case 't' :								/* 午前/午後 */
			if( *(lpWk+1) == 't' ){
				if ( wFlg == 0 ){
					swprintf( cWk, cTimeFlg[0] );
				} else {
					swprintf( cWk, cTimeFlg[1] );
				}
				lpWk += 1;
			}
			lstrcatW( cForm, cWk );
			j += lstrlenW( cWk );
			break;
		case 'T' :								/* AM/PM */
			if( *(lpWk+1) == 'T' ){
				if ( wFlg == 0 ){
					swprintf( cWk, cTimeFlg[2] );
				} else {
					swprintf( cWk, cTimeFlg[3] );
				}
				lpWk += 1;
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
		if( cchTime < j ){
			free( (void *)cForm );
			return( 0 );
		}
	}

	/* 作成した文字列をコピー */
	lstrcpyW( lpTimeStr, cForm );

	if(cForm != NULL) {
		free(cForm);
	}

	/// todo 1. [NSV700] 擬似的日本語モードにするとパフォーマンスが劣化するため削除(ﾘｿｰｽに日本語ﾘｿｰｽ埋め込む)
	/* APT20-218 日時処理中はシステム言語を擬似的に日本語にする 2002.02.07 T.Shimizu */
	return( j );
}

/*****************************************************************************/
/* XXX *//* no use? */
int
WINAPI
GetTimeFormatA(
LCID     			Locale,
DWORD    			dwFlags,
CONST SYSTEMTIME 	*lpTime,
LPCSTR				lpFormat,
LPSTR				lpTimeStr,
int					cchTime)
{
	int			i;
	int			j;
	long		len;
	LPCSTR		lpWk;
	char		cWk[16];
	char		*cForm;
	WORD		whour;
	WORD		wFlg = 0;

	/********************************/
	/* 初期処理                     */
	/********************************/
	lpWk = (LPCSTR)lpFormat;
	len = strlen( lpWk );
	if ( cchTime == 0 ) cchTime = 256;
	cForm = (char *)malloc( cchTime+4 );
	memset( cForm, 0x00, cchTime );

	/********************************/
	/* 時間から午前中か午後かを判断 */
	/********************************/
	whour = lpTime->wHour;
	if ( whour >= 12 ){
		whour -= 12;
		wFlg   = 1;
	}

	/********************************/
	/* フォーマットから変換         */
	/********************************/
	for( i=j=0 ; i<len ; i++ ){
		switch( *lpWk ){
		case 'h' :								/* 時間（12H）*/
			if( *(lpWk+1) == 'h' ){
				sprintf( cWk, "%02d", whour );
				lpWk += 1;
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
		case 'H' :								/* 時間（24H）*/
			if( *(lpWk+1) == 'H' ){
				sprintf( cWk, "%02d", lpTime->wHour );
				lpWk += 1;
			}
			else{
				sprintf( cWk, "%d", lpTime->wHour );
			}
			strcat( cForm, cWk );
			j += strlen( cWk );
			break;
		case 'm' :								/* 分 */
			if( *(lpWk+1) == 'm' ){
				sprintf( cWk, "%02d", lpTime->wMinute );
				lpWk += 1;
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
		case 's' :								/* 秒 */
			if( *(lpWk+1) == 's' ){
				sprintf( cWk, "%02d", lpTime->wSecond );
				lpWk += 1;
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
		case 't' :								/* 午前/午後 */
			if( *(lpWk+1) == 't' ){
				if ( wFlg == 0 ){
					sprintf( cWk, cTimeFlg[0] );
				} else {
					sprintf( cWk, cTimeFlg[1] );
				}
				lpWk += 1;
			}
			strcat( cForm, cWk );
			j += strlen( cWk );
			break;
		case 'T' :								/* AM/PM */
			if( *(lpWk+1) == 'T' ){
				if ( wFlg == 0 ){
					sprintf( cWk, cTimeFlg[2] );
				} else {
					sprintf( cWk, cTimeFlg[3] );
				}
				lpWk += 1;
			}
			strcat( cForm, cWk );
			j += strlen( cWk );
			break;
		default:
			cForm[j] = *lpWk;
			cForm[j+1] = '\0';
			j++;
			break;
		}
		lpWk++;

		/* バッファ不足エラー */
		if( cchTime < j ){
			free( cForm );
			return( 0 );
		}
	}

	/* 作成した文字列をコピー */
	strcpy( (char *)lpTimeStr, cForm );

// 00/08/13 Add by Jiang(S)
	if(cForm != NULL)
		free(cForm);
//	00/08/13 Add by Jiang(E)

	return( j );
}

