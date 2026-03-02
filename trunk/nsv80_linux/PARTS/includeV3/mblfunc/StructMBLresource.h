// ==========================================================================
// @(h) StructMBLresource.h 

// @(s)
// リソース制御機能用ヘッダーファイル
//				 
// 作成     2006.07.21 (s.okui)

// 修正履歴
// 2006.07.21 s.okui	新規作成

#pragma pack(2)

/**
 *	prototype
 **/

long		MBLLoadResource( void* pHandle, void* pData, FILE* fp );
void		MBLSetAddressResource( void* pHandle, void* pData, short nSynchronized, short nType );
MBLRESULT	MBLFuncResource( void* pHandle, WORD wType, void* pData, short nSynchronized );
void*		MBLAllocResource( void* pHandle );
void		MBLFreeResource( void* pHandle, void* pData );
MBLRESULT 	MBLCommandResource( void* pHandle, void* pData, WORD wCommand, void* pParam, void* pResult, short nSynchronized);


/**
 *	define
 **/
enum MBL_CONTENTS_ACTION{
	MBL_CONTENTS_DIRECT = 0,					// 直接指定
	MBL_CONTENTS_INDIRECT,						// 間接指定
	MBL_CONTENTS_NEXT,							// 次へ
	MBL_CONTENTS_PREV,							// 前へ
};


/**
 *	structure
 **/

/***  コンテンツ制御機能構造体 ( byte) ***/
typedef struct _PANEL_MULTIFUNC_CONTENTSCTRL{
	WORD			wStructSize;				// 本構造体サイズ
	WORD			wAction;					// 動作
	ADDRESS_NUM		addrContentsNum;			// コンテンツ番号
}PANEL_MULTIFUNC_CONTENTSCTRL, *PPANEL_MULTIFUNC_CONTENTSCTRL;


/***  コンテンツ制御機能構造体(RUN) ***/
typedef struct _PANEL_MULTIFUNC_CONTENTSCTRL_RUN{
	WORD			wStructSize;				// 本構造体サイズ
	WORD			wAction;					// 動作
	ADDRESS_NUM		addrContentsNum;			// コンテンツ番号
	// === 以下RUN用情報 ======================================================

	NUM_NUM_RUN		numrContentsNum;			// 設定値(モニタ用)
}PANEL_MULTIFUNC_CONTENTSCTRL_RUN, *PPANEL_MULTIFUNC_CONTENTSCTRL_RUN;


/***  コンテンツ制御機能構造体(ENDIAN) ***/
typedef struct _PANEL_MULTIFUNC_CONTENTSCTRL_END{
	WORD			wStructSize;				// 本構造体サイズ
	WORD			wAction;					// 動作
	ADDRESS_NUM		addrContentsNum;			// コンテンツ番号
}PANEL_MULTIFUNC_CONTENTSCTRL_END, *PPANEL_MULTIFUNC_CONTENTSCTRL_END;

#pragma pack()
