// ==========================================================================
// @(h) StructMBLpassword.h 

// @(s)
// パスワード機能用ヘッダーファイル
//				 
// 作成     2006.07.21 (s.okui)

// 修正履歴
// 2006.07.21 s.okui	新規作成

#pragma pack(2)

/**
 *	prototype
 **/

long		MBLLoadPassword( void* pHandle, void* pData, FILE* fp );
void		MBLSetAddressPassword( void* pHandle, void* pData, short nSynchronized, short nType );
MBLRESULT	MBLFuncPassword( void* pHandle, WORD wType, void* pData, short nSynchronized );
void*		MBLAllocPassword( void* pHandle );
void		MBLFreePassword( void* pHandle, void* pData );

/**
 *	define
 **/


/**
 *	structure
 **/

/*** パスワード機能情報構造体 (4byte) ***/
typedef struct _PANEL_MULTIFUNC_PASSWORD{
	WORD			wStructSize;			// 本構造体のサイズ
	WORD			wPassword;				// パスワード番号
}PANEL_MULTIFUNC_PASSWORD,*PPANEL_MULTIFUNC_PASSWORD;


/*** パスワード機能情報構造体(RUN) ***/
typedef struct _PANEL_MULTIFUNC_PASSWORD_RUN{
	WORD			wStructSize;			// 本構造体のサイズ
	WORD			wPassword;				// パスワード番号
}PANEL_MULTIFUNC_PASSWORD_RUN,*PPANEL_MULTIFUNC_PASSWORD_RUN;


/*** パスワード機能情報構造体(END) ***/
typedef struct _PANEL_MULTIFUNC_PASSWORD_END{
	WORD			wStructSize;			// 本構造体のサイズ
	WORD			wPassword;				// パスワード番号
}PANEL_MULTIFUNC_PASSWORD_END,*PPANEL_MULTIFUNC_PASSWORD_END;

#pragma pack()
