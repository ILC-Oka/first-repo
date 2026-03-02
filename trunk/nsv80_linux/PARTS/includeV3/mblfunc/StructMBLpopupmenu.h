// ==========================================================================
// @(h) StructMBLpopupmenu.h 

// @(s)
// ポップアップメニュー用ヘッダーファイル
//				 
#if !defined(_PANELMULTIFUNCPOPUPMENU)
#define _PANELMULTIFUNCPOPUPMENU

#pragma pack(2)

/**
 *	define
 **/
#define MULTIFUNC_PAGE_COMMENT_SIZE		65

/**
 *	structure
 **/

/*** ポップアップメニュー情報構造体 ***/
typedef struct _PANEL_MULTIFUNC_POPUP_MENU{
#ifdef _UNICODE
	TCHAR szItem[MULTIFUNC_PAGE_COMMENT_SIZE];			//	表示項目名
#else
	TCHAR szItem[(MULTIFUNC_PAGE_COMMENT_SIZE)*2];		//	表示項目名
#endif
	ADDRESS_NUM		addrValue;
}PANEL_MULTIFUNC_POPUP_MENU, *PPANEL_MULTIFUNC_POPUP_MENU;


#pragma pack()

#endif
