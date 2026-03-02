// ==========================================================================
// @(h) StructMBLpopup.h 

// @(s)
// ポップアップ画面制御機能用ヘッダーファイル
//				 
// 作成     2006.07.21 (s.okui)

// 修正履歴
// 2006.07.21 s.okui	新規作成

#pragma pack(2)

/**
 *	prototype
 **/

long		MBLLoadPopup( void* pHandle, void* pData, FILE* fp );
void		MBLSetAddressPopup( void* pHandle, void* pData, short nSynchronized, short nType );
MBLRESULT	MBLFuncPopup( void* pHandle, WORD wType, void* pData, short nSynchronized );
void*		MBLAllocPopup( void* pHandle );
void		MBLFreePopup( void* pHandle, void* pData );

/**
 *	define
 **/
enum MBL_POPUPCTRL_ACTION{
	MBL_POPUPCTRL_ACTION_OWNCLOSE = 0,			// 自画面クローズ
	MBL_POPUPCTRL_ACTION_CLOSE,					// 指定画面クローズ
	MBL_POPUPCTRL_ACTION_MOVE,					// 画面移動
};


/**
 *	structure
 **/

/*** ポップアップ画面制御機能構造体 (6byte) ***/
typedef struct _PANEL_MULTIFUNC_POPUPCTRL{
	WORD			wStructSize;				// 本構造体サイズ
	WORD			wNo;						// 画面番号(ポップアップ画面)
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short	nCntrl:2;					// 制御内容
	unsigned short	zzz:14;						// 予約
#else
	unsigned short	zzz:14;						// 予約
	unsigned short	nCntrl:2;					// 制御内容
#endif
}PANEL_MULTIFUNC_POPUPCTRL, *PPANEL_MULTIFUNC_POPUPCTRL;


/*** ポップアップ画面制御機能構造体(RUN) ***/
typedef struct _PANEL_MULTIFUNC_POPUPCTRL_RUN{
	WORD			wStructSize;				// 本構造体サイズ
	WORD			wNo;						// 画面番号(ポップアップ画面)
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short	nCntrl:2;					// 制御内容
	unsigned short	zzz:14;						// 予約
#else
	unsigned short	zzz:14;						// 予約
	unsigned short	nCntrl:2;					// 制御内容
#endif
}PANEL_MULTIFUNC_POPUPCTRL_RUN, *PPANEL_MULTIFUNC_POPUPCTRL_RUN;


/*** ポップアップ画面制御機能構造体(ENDIAN) ***/
typedef struct _PANEL_MULTIFUNC_POPUPCTRL_END{
	WORD			wStructSize;				// 本構造体サイズ
	WORD			wNo;						// 画面番号(ポップアップ画面)
	short			nBitFld1;
}PANEL_MULTIFUNC_POPUPCTRL_END, *PPANEL_MULTIFUNC_POPUPCTRL_END;

#pragma pack()
