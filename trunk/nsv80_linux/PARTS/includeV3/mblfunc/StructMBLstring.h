// ==========================================================================
// @(h) StructMBLstring.h 

// @(s)
// 文字列セット機能用ヘッダーファイル
//				 
// 作成     2006.07.21 (s.okui)

// 修正履歴
// 2006.07.21 s.okui	新規作成

#pragma pack(2)

/**
 *	prototype
 **/

long		MBLLoadString( void* pHandle, void* pData, FILE* fp );
void		MBLSetAddressString( void* pHandle, void* pData, short nSynchronized, short nType );
MBLRESULT	MBLFuncString( void* pHandle, WORD wType, void* pData, short nSynchronized );
void*		MBLAllocString( void* pHandle );
void		MBLFreeString( void* pHandle, void* pData );

/**
 *	define
 **/
#define MBL_STRINGSET_MAX	256

enum MBL_STRINGSET_WAY{
	MBL_STRINGSET_NONE = 0,
	MBL_STRINGSET_SPACE,
	MBL_STRINGSET_NULL,
};

/**
 *	structure
 **/

/*** 文字列セット機能構造体 (22byte) ***/
typedef struct _PANEL_MULTIFUNC_SETSTRING{
	WORD			wStructSize;				// 本構造体サイズ
	ADDRESS_NUM		addrStart;					// 書込アドレス
	WORD			wStrLenMax;					// 最大文字列長
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short	nCode:1;					// 文字コード
	unsigned short	nSwap:1;					// 上位／下位バイトを入れ替えてセット
	unsigned short	nWay:2;						// 不足文字数分の扱い
	unsigned short	nStrLen:11;					// 保存文字列長。
	unsigned short	nUnicodeType:1;				// Unicode 0:UTF16,1:UTF8
#else
	unsigned short	nUnicodeType:1;				// Unicode 0:UTF16,1:UTF8
	unsigned short	nStrLen:11;					// 保存文字列長。
	unsigned short	nWay:2;						// 不足文字数分の扱い
	unsigned short	nSwap:1;					// 上位／下位バイトを入れ替えてセット
	unsigned short	nCode:1;					// 文字コード
#endif
	WCHAR*			szSendStr;					// 文字列ポインタ
}PANEL_MULTIFUNC_SETSTRING, *PPANEL_MULTIFUNC_SETSTRING;


/*** 文字列セット機能構造体(RUN) ***/
typedef struct _PANEL_MULTIFUNC_SETSTRING_RUN{
	WORD			wStructSize;				// 本構造体サイズ
	ADDRESS_NUM		addrStart;					// 書込アドレス
	WORD			wStrLenMax;					// 最大文字列長
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short	nUnicode:1;					// 文字コード 0:マルチバイト 1:ユニコード
	unsigned short	nSwap:1;					// 上位／下位バイトを入れ替えてセット
	unsigned short	nWay:2;						// 不足文字数分の扱い
	unsigned short	nStrLen:11;					// 保存文字列長。
	unsigned short	nUnicodeType:1;				// Unicode 0:UTF16,1:UTF8
#else
	unsigned short	nUnicodeType:1;				// Unicode 0:UTF16,1:UTF8
	unsigned short	nStrLen:11;					// 保存文字列長。
	unsigned short	nWay:2;						// 不足文字数分の扱い
	unsigned short	nSwap:1;					// 上位／下位バイトを入れ替えてセット
	unsigned short	nUnicode:1;					// 文字コード 0:マルチバイト 1:ユニコード
#endif
	WCHAR*			szSendStr;					// 文字列ポインタ

	NUM_NUM_RUN		numrStart;					// 書込アドレス(モニタ用)
}PANEL_MULTIFUNC_SETSTRING_RUN, *PPANEL_MULTIFUNC_SETSTRING_RUN;


/*** 文字列セット機能構造体(ENDIAN) ***/
typedef struct _PANEL_MULTIFUNC_SETSTRING_END{
	WORD			wStructSize;				// 本構造体サイズ
	ADDRESS_NUM		addrStart;					// 書込アドレス
	WORD			wStrLen;					// 文字列長
	short			nBitFld1;	
	WCHAR*			szSendStr;					// 文字列のポインタ
}PANEL_MULTIFUNC_SETSTRING_END, *PPANEL_MULTIFUNC_SETSTRING_END;

#pragma pack()
