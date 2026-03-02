// ==========================================================================
// @(h) StructMBLmacro.h 

// @(s)
// マクロ機能用ヘッダーファイル
//				 
// 作成     2006.07.21 (s.okui)

// 修正履歴
// 2006.07.21 s.okui	新規作成

#pragma pack(2)

/**
 *	prototype
 **/
void*		MBLAllocMacro( void* pHandle );
void		MBLFreeMacro( void* pHandle, void* pData );
long		MBLLoadMacro( void* pHandle, void* pData, FILE* fp );
void		MBLSetAddressMacro( void* pHandle, void* pData, short nSynchronized, short nType );
MBLRESULT	MBLFuncMacro( void* pHandle, WORD wType, void* pData, short nSynchronized );

/**
 *	define
 **/


/**
 *	structure
 **/

/*** マクロ機能情報構造体 (18byte) ***/
typedef struct _PANEL_MULTIFUNC_MACRO{
	WORD			wStructSize;				// 本構造体のサイズ
	IPSS_MACRO		dMacro[2];					// マクロ設定状態
												//  [0]:テキストデータ
												//  [1]:バイナリデータ
}PANEL_MULTIFUNC_MACRO, *PPANEL_MULTIFUNC_MACRO;


/*** マクロ機能情報構造体(RUN) ***/
typedef struct _PANEL_MULTIFUNC_MACRO_RUN{
	WORD			wStructSize;				// 本構造体のサイズ
	IPSS_MACRO		dMacro[2];					// マクロ設定状態
												//  [0]:テキストデータ
												//  [1]:バイナリデータ
}PANEL_MULTIFUNC_MACRO_RUN, *PPANEL_MULTIFUNC_MACRO_RUN;


/*** マクロ機能情報構造体(ENDIAN) ***/
typedef struct _PANEL_MULTIFUNC_MACRO_END{
	WORD			wStructSize;				// 本構造体のサイズ
	IPSS_MACRO		dMacro[2];					// マクロ設定状態
												//  [0]:テキストデータ
												//  [1]:バイナリデータ
}PANEL_MULTIFUNC_MACRO_END, *PPANEL_MULTIFUNC_MACRO_END;

#pragma pack()

