// ==========================================================================
// @(h) StructMBLscroll.h 

// @(s)
// スクロール機能用ヘッダーファイル
//				 
// 作成     2007.01.12 (s.okui)

// 修正履歴
// 2007.01.12 s.okui	新規作成

#pragma pack(2)

/**
 *	prototype
 **/
long		MBLLoadScroll( void* pHandle, void* pData, FILE* fp );
void		MBLSetAddressScroll( void* pHandle, void* pData, short nSynchronized, short nType );
MBLRESULT	MBLFuncScroll( void* pHandle, WORD wType, void* pData, short nSynchronized );
void*		MBLAllocScroll( void* pHandle );
void		MBLFreeScroll( void* pHandle, void* pData );


/**
 *	define
 **/
enum MBL_SCROLL_ACTION{
	MBL_SCROLL_LEFT = 0,						// スクロールレフト(=0)
	MBL_SCROLL_RIGHT,							// スクロールライト(=1)
	MBL_SCROLL_UP,								// スクロールアップ(=2)
	MBL_SCROLL_DOWN,							// スクロールダウン(=3)
};


/**
 *	structure
 **/

/*** スクロール機能情報構造体 (10byte) ***/
typedef struct _PANEL_MULTIFUNC_SCROLL{
	WORD			wStructSize;				// 本構造体サイズ
	WORD			wAction;					// 動作
	WORD			wPartsID;					// 制御対象部品ID
	unsigned short	nScrollType;				// スクロール
	WORD			wScrollValue;				// スクロール量
}PANEL_MULTIFUNC_SCROLL, *PPANEL_MULTIFUNC_SCROLL;


/*** スクロール停止機能構造(RUN) ***/
typedef struct _PANEL_MULTIFUNC_SCROLL_RUN{
	WORD			wStructSize;				// 本構造体サイズ
	WORD			wAction;					// 動作
	WORD			wPartsID;					// 制御対象部品ID
	unsigned short	nScrollType;				// スクロール
	WORD			wScrollValue;				// スクロール量
}PANEL_MULTIFUNC_SCROLL_RUN, *PPANEL_MULTIFUNC_SCROLL_RUN;


/*** スクロール停止機能構造(ENDIAN) ***/
typedef struct _PANEL_MULTIFUNC_SCROLL_END{
	WORD			wStructSize;				// 本構造体サイズ
	WORD			wAction;					// 動作
	WORD			wPartsID;					// 制御対象部品ID
	unsigned short	nScrollType;				// スクロール
	WORD			wScrollValue;				// スクロール量
}PANEL_MULTIFUNC_SCROLL_END, *PPANEL_MULTIFUNC_SCROLL_END;

#pragma pack()
