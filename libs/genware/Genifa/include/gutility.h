#ifndef _UTIL_H_
#define _UTIL_H_

#ifdef __cplusplus
extern "C" {
#endif

#ifndef NULL
#define NULL	(0)
#endif

#ifndef TRUE
#define TRUE	(1)
#endif

#ifndef FALSE
#define FALSE	(0)
#endif

#ifndef max
#define max(x,y) (((x) > (y)) ? (x) : (y))
#endif

#ifndef min
#define min(x,y) (((x) > (y)) ? (y) : (x))
#endif

/* WinEmu.h などに記載してある以下のような定義が必要だった、
	"utl_win.h"をインクルードすることで対応する
 */
// typedef	unsigned char		BOOL;
// typedef	unsigned char		BYTE;
// typedef	unsigned short		WORD;
// typedef	unsigned short		WCHAR;
// typedef	unsigned short		USHORT;
// typedef	unsigned long		DWORD;
// typedef	WCHAR*				LPWSTR;
// typedef struct _SYSTEMTIME {
// 	WORD	wYear;
// 	WORD	wMonth;
// 	WORD	wDayOfWeek;
// 	WORD	wDay;
// 	WORD	wHour;
// 	WORD	wMinute;
// 	WORD	wSecond;
// 	WORD	wMilliseconds;
// } SYSTEMTIME, *PSYSTEMTIME, *LPSYSTEMTIME;

#include "utl_win.h"

/* 以下のような定義が必要だった、
	"os9000_dummy.h"をインクルードすることで対応する
 */
// typedef	unsigned long	error_code;
// typedef	unsigned long		u_int32;
//typedef	unsigned short	u_int16;
// typedef	long		int32;
//typedef	short	int16;
//typedef	unsigned char	u_int8;
#include "os9000_dummy.h"

#include <stdbool.h>
#include "WINNLS.h"


#ifdef __cplusplus
};
#endif

#ifndef GABS
#define GABS(x) (( (x) >= 0 ) ? (x): (-(x)))
#endif

#endif /* _UTIL_H_ */
