// ==========================================================================
// @(h) StructMBLkey.h 

// @(s)
// キー送信用ヘッダーファイル
//				 
// 作成     2006.07.21 (s.okui)

// 修正履歴
// 2006.07.21 s.okui	新規作成

#pragma pack(2)

/**
 *	prototype
 **/
long		MBLLoadKeybtn( void* pHandle, void* pData, FILE * fp );
void		MBLSetAddressKey( void* pHandle, void* pData, short nSynchronized, short nType );
MBLRESULT	MBLFuncKey( void* pHandle, WORD wType, void* pData, short nSynchronized );
void*		MBLAllocKey( void* pHandle );
void		MBLFreeKey( void* pHandle, void* pData );


/**
 *	define
 **/
#define KEYBTN_MAX_CHARACTER_LENGTH		256

/*** 動作 ***/
enum MBL_KEYBTN_ACTION{
	MBL_KEYBTN_ACTION_CAPTION = 0,				// 銘板送信
	MBL_KEYBTN_ACTION_CODE,						// 制御コード
	MBL_KEYBTN_ACTION_STRING,					// 特定文字列
	MBL_KEYBTN_ACTION_STRINGREF,				// 特定文字列(間接指定) 
};


/**
 *	structure
 **/

/*** キーボタン機能構造体 (28byte) ***/
typedef struct _PANEL_MULTIFUNC_KEYBTN{
	WORD			wStructSize;				// 本構造体サイズ
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short	nDes:4;						// 送信先
	unsigned short	nType:4;					// 送信ﾀｲﾌﾟ
	unsigned short	xxx:8;						// 予約
#else
	unsigned short	xxx:8;						// 予約
	unsigned short	nType:4;					// 送信ﾀｲﾌﾟ
	unsigned short	nDes:4;						// 送信先
#endif
	WORD			wNo;						// 送信先ID
	WORD			wCode;						// 制御ｺｰﾄﾞ送信時の制御ｺｰﾄﾞ
	WORD			wStrLen;					// 特定文字列送信時の文字列長
	WORD			wBinLen;					// 特定文字列送信時のﾃﾞｰﾀ長(word単位)
	ADDRESS_NUM		addressSendBin;				// 特定文字列送信時の指定アドレス
	TCHAR*			szSendStr;					// 特定文字列送信時の文字列ポインタ
}PANEL_MULTIFUNC_KEYBTN, *PPANEL_MULTIFUNC_KEYBTN;


/*** キーボタン機能構造体(RUN) ***/
typedef struct _PANEL_MULTIFUNC_KEYBTN_RUN{
	WORD			wStructSize;				// 本構造体サイズ
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short	nDes:4;						// 送信先
	unsigned short	nType:4;					// 送信ﾀｲﾌﾟ
	unsigned short	xxx:8;						// 予約
#else
	unsigned short	xxx:8;						// 予約
	unsigned short	nType:4;					// 送信ﾀｲﾌﾟ
	unsigned short	nDes:4;						// 送信先
#endif																													  
	WORD			wNo;						// 送信先ID
	WORD			wCode;						// 制御ｺｰﾄﾞ送信時の制御ｺｰﾄﾞ
	WORD			wStrLen;					// 特定文字列送信時の文字列長
	WORD			wBinLen;					// 特定文字列送信時のﾃﾞｰﾀ長(word単位)
	ADDRESS_NUM		addressSendBin;				// 特定文字列送信時の指定アドレス
	TCHAR*			szSendStr;					// 特定文字列送信時の文字列ポインタ
}PANEL_MULTIFUNC_KEYBTN_RUN, *PPANEL_MULTIFUNC_KEYBTN_RUN;


/*** キーボタン機能構造体(ENDIAN) ***/
typedef struct _PANEL_MULTIFUNC_KEYBTN_END{
	WORD			wStructSize;				// 本構造体サイズ
	short			nBitFld1;
	WORD			wNo;						// 送信先ID
	WORD			wCode;						// 制御ｺｰﾄﾞ送信時の制御ｺｰﾄﾞ
	WORD			wStrLen;					// 特定文字列送信時の文字列長
	WORD			wBinLen;					// 特定文字列送信時のﾃﾞｰﾀ長(word単位)
	ADDRESS_NUM		addressSendBin;				// 特定文字列送信時の指定アドレス
	TCHAR*			szSendStr;					// 特定文字列送信時の文字列ポインタ
}PANEL_MULTIFUNC_KEYBTN_END, *PPANEL_MULTIFUNC_KEYBTN_END;


#pragma pack()
