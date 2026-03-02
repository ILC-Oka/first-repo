/** @file	CodeUtility.h

	@brief	コードを書く際あると便利なマクロ・関数群
			便利だと思うマクロなどを追加していく。
			ただし、PANEL_RUN_GLOBALなど他のヘッダが必要になるようなものは、
			このファイルに記載するのは避けること。（どこでも使えるヘッダとするため）

	@note	2008.03.13 M.Sato 新規作成			
*/

#ifndef ___CODE_UTILITY_H___
#define ___CODE_UTILITY_H___

/// アロケートメモリ開放用マクロ
#define NS_MEM_FREE( p ) if( p ){ free( ( void* )p ); p = NULL;}
/// ファイルクローズ用マクロ
#define NS_FILE_CLOSE( p ) if( p ){ fclose( p ); p = NULL;}
/// delete用マクロ
#define NS_MEM_DELETE( p ) if( p ){ delete( p ); p = NULL;}

#ifndef _OS9000
	/// レジストリクローズ用マクロ
	#define NS_REG_CLOSE( p ) if( p ){ RegCloseKey( p ); p = NULL;}
	/// FreeLibrary用マクロ
	#define NS_FREE_LIBRARY( p ) if( p ){ FreeLibrary( ( HMODULE )p ); p = NULL;}
#endif

// 文字列変換マクロ
#ifndef __W2TCONV_H
#define __W2TCONV_H
	#if defined(_UNICODE) || defined(UNICODE)
		#define CONV_C2T(t, c, s) ((t)[0] = L'\0', MultiByteToWideChar(CP_ACP, MB_PRECOMPOSED, (c), -1, (LPWSTR)(t), (s)), (t))
		#define CONV_W2T(t, w, s) ((t)[0] = '\0', WideCharToMultiByte(CP_ACP, 0, (LPCWSTR)(w), -1, (t), (s), NULL, NULL), (t))
		#define CONV_T2W(w, t, s) (t)
	#else
		#define CONV_C2T(t, c, s) (c)
		#define CONV_W2T(t, w, s) ((t)[0] = '\0', WideCharToMultiByte(CP_ACP, 0, (LPCWSTR)(w), -1, (t), (s), NULL, NULL), (t))
		#define CONV_T2W(w, t, s) ((w)[0] = L'\0', MultiByteToWideChar(CP_ACP, MB_PRECOMPOSED, (t), -1, (LPWSTR)(w), (s)), (w))
	#endif
#endif


#endif //___CODE_UTILITY_H___
