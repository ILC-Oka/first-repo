// ==========================================================================
// @(h) StructMBLconfirm.h 

// @(s)
// 確認ダイアログ機能用ヘッダーファイル
//				 
// 作成     2006.07.21 (s.okui)

// 修正履歴
// 2006.07.21 s.okui	新規作成

#pragma pack(2)

/**
 *	prototype
 **/

long		MBLLoadConfirm( void* pHandle, void* pData, FILE* fp );
void		MBLSetAddressConfirm( void* pHandle, void* pData, short nSynchronized, short nType );
MBLRESULT	MBLFuncConfirm( void* pHandle, WORD wType, void* pData, short nSynchronized );
void*		MBLAllocConfirm( void* pHandle );
void		MBLFreeConfirm( void* pHandle, void* pData );

/**
 *	define
 **/


/**
 *	structure
 **/

/*** 確認ダイアログ機能情報構造体 (4byte) ***/
typedef struct _PANEL_MULTIFUNC_CONFIRM{
	WORD			wStructSize;			// 本構造体のサイズ
	WORD			wConfID;				// メッセージID
}PANEL_MULTIFUNC_CONFIRM,*PPANEL_MULTIFUNC_CONFIRM;


/*** 確認ダイアログ機能情報構造体(RUN) ***/
typedef struct _PANEL_MULTIFUNC_CONFIRM_RUN{
	WORD			wStructSize;			// 本構造体のサイズ
	WORD			wConfID;				// メッセージID
}PANEL_MULTIFUNC_CONFIRM_RUN,*PPANEL_MULTIFUNC_CONFIRM_RUN;


/*** 確認ダイアログ機能情報構造体(ENDIAN) ***/
typedef struct _PANEL_MULTIFUNC_CONFIRM_END{
	WORD			wStructSize;			// 本構造体のサイズ
	WORD			wConfID;				// メッセージID
}PANEL_MULTIFUNC_CONFIRM_END,*PPANEL_MULTIFUNC_CONFIRM_END;

#pragma pack()
