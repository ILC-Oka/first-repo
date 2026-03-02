// @(h) swprintf.c
//===========================================================================
// Intacore for OS-9
// Windows-NT emurate function module.
// Auther: K. Hara (Nov.06.'99)
//===========================================================================
// swprintf
//	書式付きデータを文字列に書き込みます。
//===========================================================================
#include "runv3commoninclude.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif


//---------------------------------------------------------------------------
//#define	MB_CUR_MAX	1024

//---------------------------------------------------------------------------
//Parameters
//	buffer		出力先
//	format		書式制御文字列 (ASCII Codeのみ対応.日本語不可)
//	argument	オプションの引数
//Return Values
//	swprintf 関数は、buffer に格納したワイド文字数を返します。この数には終端
//	の NULL ワイド文字は含まれません。
//---------------------------------------------------------------------------

int	swprintf(WCHAR *buffer, const char *format, ...)
{
	char	szchTemp[1024];
	char    szMC[1024];
	va_list	arg;
	int		i,j;

	///
	va_start( arg, format );
	vsprintf( &szchTemp[0], format, arg );
	va_end( arg );

	///
	return( MultiByteToWideChar( CP_ACP, 0, &szchTemp[0], -1, buffer, 1024 ) );
}