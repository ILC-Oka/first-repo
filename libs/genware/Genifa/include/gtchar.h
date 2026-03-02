#ifndef _GTCHAR_H_
#define _GTCHAR_H_

#include "string.h"
#ifndef	WIN32
//#include "WinEmu.h"
#endif

#ifdef _UNICODE	/*  ユニコード */
#ifdef	WIN32
typedef  wchar_t GTCHAR;
#else /*WIN32*/
typedef unsigned short GTCHAR;
#endif/*WIN32*/

#define _GTEXT(text) L##text

#define _gtscat 	wcscat
#define _gtscmp 	wcscmp
#define _gtscpy 	wcscpy
#define _gtsicmp 	wcsicmp
#define _gtslen 	wcslen
#define _gtsncat 	wcsncat
#define _gtsncmp 	wcsncmp
#define _gtsncpy 	wcsncpy
#define _gtsnicmp	wcsnicmp

#define _sgtprintf	swprintf
#define _sgtscanf	swscanf

#else /*  マルチバイト */
typedef char		GTCHAR; 		

#define _GTEXT(text) text

#define _gtscat 	strcat
#define _gtscmp 	strcmp
#define _gtscpy 	strcpy
#define _gtsicmp 	stricmp
#define _gtslen 	strlen
#define _gtsncat 	strncat
#define _gtsncmp 	strncmp
#define _gtsncpy 	strncpy
#define _gtsnicmp	strnicmp

#define _sgtprintf	sprintf
#define _sgtscanf	sscanf

#endif

#endif /* _GTCHAR_H_ */

