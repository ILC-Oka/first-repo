// ==========================================================================
// @(h) ProtUserDefRun.h 			ver 01.00 ( 1999.11.06 上原　智良 )

// @(s)
// ユーザ定義Run用ヘッダー
// 本ファイルはユーザ定義部品の関数の
// プロトタイプに関するヘッダーファイルである。
//
// ==========================================================================

#ifndef _PROTUSERDEFRUN_H_INC
#define _PROTUSERDEFRUN_H_INC 1

#include	<tchar.h>

/* ----- UserDef.cpp ----- */
short DEF_GetDllInfo(HWND, HINSTANCE, short*, short*, short*);
short DEF_GetPartsInfo(HWND, HINSTANCE, short, _TCHAR*, _TCHAR*, DWORD*);


/* ----- PrcnComm.cpp ----- */
short PRCNCOMMOnEvent(void*);
short PRCNCOMMTimer(void*);

/* ----- DmonComm.cpp ----- */
short DMONCOMMInit(void*);
short DMONCOMMOnEvent(void*);
short DMONCOMMTimer(void*);

/* ----- LCDCheck.cpp ----- */
short LCDCHECKInit(void*);
short LCDCHECKRefresh(void*);
short LCDCHECKOnEvent(void*);
short LCDCHECKTimer(void*);

#endif								// _PROTUSERDEFRUN_H_INC
