// ==========================================================================
// @(h) StructMBLnone.h 

// @(s)
// 無処理機能用ヘッダーファイル
//				 
// 作成     2006.07.21 (s.okui)

// 修正履歴
// 2006.07.21 s.okui	新規作成

#pragma pack(2)

/**
 *	prototype
 **/
long		MBLLoadNone( void* pHandle, void* pData, FILE* fp );
void		MBLSetAddressNone( void* pHandle, void* pData, short nSynchronized, short nType );
MBLRESULT	MBLFuncNone( void* pHandle, WORD wType, void* pData, short nSynchronized );
void*		MBLAllocNone( void* pHandle );
void		MBLFreeNone( void* pHandle, void* pData );


/**
 *	define
 **/


/**
 *	structure
 **/

/*** 無処理機能構造体 (2byte) ***/
typedef struct _PANEL_MULTIFUNC_NONE{
	WORD			wStructSize;				// 本構造体サイズ
}PANEL_MULTIFUNC_NONE, *PPANEL_MULTIFUNC_NONE;


/*** 無処理機能構造体(RUN) ***/
typedef struct _PANEL_MULTIFUNC_NONE_RUN{
	WORD			wStructSize;				// 本構造体サイズ
}PANEL_MULTIFUNC_NONE_RUN, *PPANEL_MULTIFUNC_NONE_RUN;

/*** 無処理機能構造体(ENDIAN) ***/
typedef struct _PANEL_MULTIFUNC_NONE_END{
	WORD			wStructSize;				// 本構造体サイズ
}PANEL_MULTIFUNC_NONE_END, *PPANEL_MULTIFUNC_NONE_END;

#pragma pack()
