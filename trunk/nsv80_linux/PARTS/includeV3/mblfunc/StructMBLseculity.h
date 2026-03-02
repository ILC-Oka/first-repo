// ==========================================================================
// @(h) StructMBLseculity.h 

// @(s)
// セキュリティ機能用ヘッダーファイル
//				 
// 作成     2006.07.21 (s.okui)

// 修正履歴
// 2006.07.21 s.okui	新規作成

#pragma pack(2)

/**
 *	prototype
 **/

long		MBLLoadSeculity( void* pHandle, void* pData, FILE* fp );
void		MBLSetAddressSeculity( void* pHandle, void* pData, short nSynchronized, short nType );
MBLRESULT	MBLFuncSeculity( void* pHandle, WORD wType, void* pData, short nSynchronized );
void*		MBLAllocSeculity( void* pHandle );
void		MBLFreeSeculity( void* pHandle, void* pData );

/**
 *	define
 **/


/**
 *	structure
 **/

/*** セキュリティ機能情報構造体 (4byte) ***/
typedef struct _PANEL_MULTIFUNC_SECULITY{
	WORD			wStructSize;			// 本構造体のサイズ
	WORD			wAction;				// 動作
}PANEL_MULTIFUNC_SECULITY,*PPANEL_MULTIFUNC_SECULITY;


/*** セキュリティ機能情報構造体(RUN) ***/
typedef struct _PANEL_MULTIFUNC_SECULITY_RUN{
	WORD			wStructSize;			// 本構造体のサイズ
	WORD			wAction;				// 動作
}PANEL_MULTIFUNC_SECULITY_RUN,*PPANEL_MULTIFUNC_SECULITY_RUN;


/*** セキュリティ機能情報構造体(ENDIAN) ***/
typedef struct _PANEL_MULTIFUNC_SECULITY_END{
	WORD			wStructSize;			// 本構造体のサイズ
	WORD			wAction;				// 動作
}PANEL_MULTIFUNC_SECULITY_END,*PPANEL_MULTIFUNC_SECULITY_END;

#pragma pack()
