// @(h) CreateFontIndirectW.c
//===========================================================================
// Intacore for OS-9
// Windows-NT emulate function module.
// Auther: K. Hara (Aug.12.'99)
//===========================================================================
// CreateFontIndirect 
//	The function creates a logical font that has the characteristics 
//	specified in the specified structure. The font can subsequently be 
//	selected as the current font for any device context. 
//===========================================================================

#include "runv3commoninclude.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

/*/////////////////////////////////////////////////////////////////////////////
//
//	機能		：フォント名番号取得
//
//	機能説明	：フォント名より作成するフォント番号を返す
//
//	返り値		：　０＝Ｒｏｕｇｈｔフォント
//				　　１＝Ｓｔａｎｄａｒｄフォント
//				　　２＝Ｆｉｎｅフォント
//				　　-1＝パラメータ異常
//
//	備考		：
//
* @todo 1. とりあえず FONT_NAME_STANDARD
*/
short em_get_ucm_font_mode(TCHAR *pszFontName)
{
	char szFName[LF_FACESIZE+1];

	ASSERT(pszFontName != NULL);

	/* ﾌｫﾝﾄﾌｪｲｽ名を確認 */
	if( pszFontName[0] == '\0' ) {
		return( -1 );
	}

	WideCharToMultiByte( CP_ACP, 0, pszFontName, -1, &szFName[0], LF_FACESIZE, NULL, NULL );
	szFName[LF_FACESIZE] = '\0';

	TRACE0(("em_get_ucm_font_mode strncmp(org:[%s],[%s],%d)\n",
			szFName, FONT_NAME_FINE, LF_FACESIZE));
	if      (!strncmp(szFName,FONT_NAME_FINE,LF_FACESIZE))		return(FONT_NAME_FINE_MODE);
	else if (!strncmp(szFName,FONT_NAME_STANDARD,LF_FACESIZE))	return(FONT_NAME_STANDARD_MODE);
	else if (!strncmp(szFName,FONT_NAME_ROUGHT,LF_FACESIZE))    return(FONT_NAME_ROUGHT_MODE);
	//todo 1
	else {
		return(FONT_NAME_STANDARD_MODE);
	}
	//todo 1
	return (-1);
}

//---------------------------------------------------------------------------
//Parameters
//	lplf		pointer to logical font structure 
//Return Values
//	If the function succeeds, the return value is a handle to a logical font. 
//	If the function fails, the return value is NULL. 
//---------------------------------------------------------------------------
/**
* @todo 1. とりあえず固定で
*/
/* XXX */ /* no use? */
HFONT	CreateFontIndirectW(CONST LOGFONTW *lplf)
{
	return 0;
}
