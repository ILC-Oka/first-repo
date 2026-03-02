// ==========================================================================
// @(h) StructMBLshutdown.h 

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

long		MBLLoadShutdown( void* pHandle, void* pData, FILE * fp );
void		MBLSetAddressShutdown( void* pHandle, void* pData, short nSynchronized, short nType );
MBLRESULT	MBLFuncShutdown( void* pHandle, WORD wType, void* pData, short nSynchronized );
void*		MBLAllocShutdown( void* pHandle );
void		MBLFreeShutdown( void* pHandle, void* pData );

/**
 *	define
 **/


/**
 *	structure
 **/

/*** 終了機能構造体 (6byte) ***/
typedef struct _PANEL_MULTIFUNC_SHUTDOWN{
	WORD			wStructSize;				// 本構造体サイズ
	WORD			wAction;					// 動作
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short	nConfirm:1;					// 確認ダイアログを表示する0:しない1:する
	unsigned short	xxx:15;						// 予約
#else
	unsigned short	xxx:15;						// 予約
	unsigned short	nConfirm:1;					// 確認ダイアログを表示する0:しない1:する
#endif
}PANEL_MULTIFUNC_SHUTDOWN, *PPANEL_MULTIFUNC_SHUTDOWN;


/*** 終了機能構造体 (RUN) ***/
typedef struct _PANEL_MULTIFUNC_SHUTDOWN_RUN{
	WORD			wStructSize;				// 本構造体サイズ
	WORD			wAction;					// 動作
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short	nConfirm:1;					// 確認ダイアログを表示する0:しない1:する
	unsigned short	xxx:15;						// 予約
#else
	unsigned short	xxx:15;						// 予約
	unsigned short	nConfirm:1;					// 確認ダイアログを表示する0:しない1:する
#endif
}PANEL_MULTIFUNC_SHUTDOWN_RUN, *PPANEL_MULTIFUNC_SHUTDOWN_RUN;


/*** 終了機能構造体 (ENDIAN) ***/
typedef struct _PANEL_MULTIFUNC_SHUTDOWN_END{
	WORD			wStructSize;				// 本構造体サイズ
	WORD			wAction;					// 動作
	short			nBitFld1;
}PANEL_MULTIFUNC_SHUTDOWN_END, *PPANEL_MULTIFUNC_SHUTDOWN_END;

#pragma pack()
