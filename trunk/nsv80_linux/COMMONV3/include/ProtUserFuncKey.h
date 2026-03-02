// ==========================================================================
// @(h) ProtUserFuncKey.h 			ver 01.00 ( 2000.02.11  )

// @(s)
// 仮想キーユーザ関数Run用ヘッダー
// プロトタイプに関するヘッダーファイルである。
//
// ==========================================================================

#ifndef _PROTUSERFUNCKEY_H_INC
#define _PROTUSERFUNCKEY_H_INC 1

// ==========================================================================
//	定数宣言
// ==========================================================================


// ==========================================================================
//	プロトタイプ宣言
// ==========================================================================
/* ----- OmKeyR.cpp ----- */
short FNC_VK_GetDllInfo(HWND, HINSTANCE, short*, short*, short*);
short FNC_VK_GetPartsInfo(HWND, HINSTANCE, short, _TCHAR*, _TCHAR*, DWORD*);
short OmKeyInit(void*);
short OmKeyRefresh(void*);
short OmKeyOnEvent(void*);
short OmListExOnEvent(void*);		// [NSV670] 中国語ｷｰﾎﾞｰﾄﾞ対応

#endif								// _PROTUSERFUNCKEY_H_INC
