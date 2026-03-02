// OS-9用のウィンドウ処理用インクルードファイル


#ifndef _WINDOWS_
#define _WINDOWS_

#include <stdio.h>

#define	__stdcall
#define	__cdecl

/*
 * Sizes for buffers used by the _makepath() and _splitpath() functions.
 * note that the sizes include space for 0-terminator
 */
#define _MAX_PATH   260 /* max. length of full pathname */
#define _MAX_DRIVE  3   /* max. length of drive component */
#define _MAX_DIR    256 /* max. length of path component */
#define _MAX_FNAME  256 /* max. length of file name component */
#define _MAX_EXT    256 /* max. length of extension component */

#include <MAUI/maui.h>

#include <windef.h>
#include <wchar.h>
#include <winbase.h>

#endif /* _WINDOWS_ */
