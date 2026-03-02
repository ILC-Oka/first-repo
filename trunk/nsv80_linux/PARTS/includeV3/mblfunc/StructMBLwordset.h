// ==========================================================================
// @(h) StructMBLwordset.h 

// @(s)
// ワードセット機能用ヘッダーファイル
//				 
// 作成     2006.07.21 (s.okui)

// 修正履歴
// 2006.07.21 s.okui	新規作成

#pragma pack(2)

#include "StructMBLpopupmenu.h"

/**
 *	prototype
 **/
long		MBLLoadWordset( void* pHandle, void* pData, FILE* fp );
void		MBLSetAddressWordset( void* pHandle, void* pData, short nSynchronized, short nType );
MBLRESULT	MBLFuncWordset( void* pHandle, WORD wType, void* pData, short nSynchronized );
void*		MBLAllocWordset( void* pHandle );
void		MBLFreeWordset( void* pHandle, void* pData );
MBLRESULT 	MBLCommandWordset( void* pHandle, void* pData, WORD wCommand, void* pParam, void* pResult, short nSynchronized  );


/**
 *	define
 **/
#define SETSTRING_MAX_CHARACTER_LENGTH		256

/*** 動作 ***/
enum MBL_WORDSET_ACTION{
	MBL_WORDSET_VALUESET = 0,					// 値のセット
	MBL_WORDSET_VALUECOUNT,						// 値の増減
	MBL_WORDSET_POPUP,							// ポップアップメニュー表示
	MBL_WORDSET_CALC_AND,						// AND演算
	MBL_WORDSET_CALC_OR,						// OR演算
	MBL_WORDSET_CALC_XOR,						// XOR演算
	MBL_WORDSET_DIGIT_INC,						// 桁の加算
	MBL_WORDSET_DIGIT_DEC,						// 桁の減算
};

/**
 *	structure
 **/

/*** ワードセット機能情報構造体 (60byte) ***/
typedef struct _PANEL_MULTIFUNC_WORDSET{
	WORD			wStructSize;				// 本構造体サイズ
	WORD			wType;						// 数値の仕様
	WORD			wAction;					// 動作
	ADDRESS_NUM		addrWrite;					// 書込アドレス
	ADDRESS_NUM		addrValue;					// 設定値
	ADDRESS_NUM		addressUVal;				// 上限値用
	ADDRESS_NUM		addressLVal;				// 下限値用
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short	nUwrap:1;					// 上限値折り返し有無
	unsigned short	nLwrap:1;					// 下限値折り返し有無
	unsigned short	nDirection:1;				// メニュー表示位置
	unsigned short	xxx:13;						// 予約
#else
	unsigned short	xxx:13;						// 予約
	unsigned short	nDirection:1;				// メニュー表示位置
	unsigned short	nLwrap:1;					// 下限値折り返し有無
	unsigned short	nUwrap:1;					// 上限値折り返し有無
#endif
	PPANEL_MULTIFUNC_POPUP_MENU pPopup;			// ポップアップメニュー項目名のポインタ
}PANEL_MULTIFUNC_WORDSET, *PPANEL_MULTIFUNC_WORDSET;

/*** ワードセット機能情報構造体(RUN) ***/
typedef struct _PANEL_MULTIFUNC_WORDSET_RUN{
	WORD			wStructSize;				// 本構造体サイズ
	WORD			wType;						// 数値の仕様
	WORD			wAction;					// 動作
	ADDRESS_NUM		addrWrite;					// 書込アドレス
	ADDRESS_NUM		addrValue;					// 設定値
	ADDRESS_NUM		addressUVal;				// 上限値用
	ADDRESS_NUM		addressLVal;				// 下限値用
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short	nUwrap:1;					// 上限値折り返し有無
	unsigned short	nLwrap:1;					// 下限値折り返し有無
	unsigned short	nDirection:1;				// メニュー表示位置
	unsigned short	xxx:13;						// 予約
#else
	unsigned short	xxx:13;						// 予約
	unsigned short	nDirection:1;				// メニュー表示位置
	unsigned short	nLwrap:1;					// 下限値折り返し有無
	unsigned short	nUwrap:1;					// 上限値折り返し有無
#endif
	PPANEL_MULTIFUNC_POPUP_MENU ppnlPopup;			// ポップアップメニュー項目名のポインタ

	// === 以下RUN用情報 ======================================================
	
	NUM_NUM_RUN		numrWrite;					// 書込アドレス(モニタ用)
	NUM_NUM_RUN		numrValue;					// 設定値(モニタ用)
	NUM_NUM_RUN		numrUVal;					// 上限値(モニタ用)
	NUM_NUM_RUN		numrLVal;					// 下限値(モニタ用)
}PANEL_MULTIFUNC_WORDSET_RUN, *PPANEL_MULTIFUNC_WORDSET_RUN;


/*** ワードセット機能情報構造体(ENDIAN) ***/
typedef struct _PANEL_MULTIFUNC_WORDSET_END{
	WORD			wStructSize;				// 本構造体サイズ
	WORD			wType;						// 数値の仕様
	WORD			wAction;					// 動作
	ADDRESS_NUM		addrWrite;					// 書込アドレス
	ADDRESS_NUM		addrValue;					// 設定値
	ADDRESS_NUM		addressUVal;				// 上限値用
	ADDRESS_NUM		addressLVal;				// 下限値用
	short			nBitFld1;
	PPANEL_MULTIFUNC_POPUP_MENU ppnlPopup;			// ポップアップメニュー項目名のポインタ
}PANEL_MULTIFUNC_WORDSET_END, *PPANEL_MULTIFUNC_WORDSET_END;


#pragma pack()
