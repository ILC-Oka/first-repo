// ==========================================================================
// @(h) StructMBLbitset.h 

// @(s)
// ビットセット機能用ヘッダーファイル
//				 
// 作成     2006.07.21 (s.okui)

// 修正履歴
// 2006.07.21 s.okui	新規作成

#pragma pack(2)

/**
 *	prototype
 **/
long		MBLLoadBitset( void* pHandle, void* pData, FILE* fp );
void		MBLSetAddressBitset( void* pHandle, void* pData, short nSynchronized, short nType );
MBLRESULT	MBLFuncBitset( void* pHandle, WORD wType, void* pData, short nSynchronized );
void*		MBLAllocBitset( void* pHandle );
void		MBLFreeBitset( void* pHandle, void* pData );
MBLRESULT 	MBLCommandBitset( void* pHandle, void* pData, WORD wCommand, void* pParam, void* pResult, short nSynchronized  );

/**
 *	define
 **/

/*** 動作 ***/
enum MBL_BITSET_ACTION{
	MBL_ACTION_MOMENTARY = 0,					// モーメンタリ 
	MBL_ACTION_ALTERNATE,						// オルタネート 
	MBL_ACTION_SET,								// セット 
	MBL_ACTION_RESET,							// リセット 
};


/**
 *	structure
 **/

/*** ビットセット機能情報構造体 (16byte) ***/
typedef struct _PANEL_MULTIFUNC_BITSET{
	WORD			wStructSize;				// 本構造体サイズ
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short	nAction:4;					// ボタン動作
	unsigned short	xxx:12;						// 予約
#else
	unsigned short	xxx:12;						// 予約
	unsigned short	nAction:4;					// ボタン動作
#endif
	ADDRESS_NUM		addrWrite;					// 書込アドレス
}PANEL_MULTIFUNC_BITSET, *PPANEL_MULTIFUNC_BITSET;


/*** ビットセット機能情報構造体(RUN) ***/
typedef struct _PANEL_MULTIFUNC_BITSET_RUN{
	WORD			wStructSize;				// PANEL_MULTIFUNC_BITSET構造体のサイズ
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short	nAction:4;					// ボタン動作
	unsigned short	xxx:12;						// 予約
#else
	unsigned short	xxx:12;						// 予約
	unsigned short	nAction:4;					// ボタン動作
#endif
	ADDRESS_NUM		addrWrite;					// 書込アドレス

	// === 以下RUN用情報 ======================================================

	NUM_NUM_RUN		numrWrite;					// 書込アドレス(モニタ用)
}PANEL_MULTIFUNC_BITSET_RUN, *PPANEL_MULTIFUNC_BITSET_RUN;


/*** ビットセット機能情報構造体(ENDIAN) ***/
typedef struct _PANEL_MULTIFUNC_BITSET_END{
	WORD			wStructSize;				// PANEL_MULTIFUNC_BITSET構造体のサイズ
	short			nBitFld1;
	ADDRESS_NUM		addrWrite;					// 書込アドレス
}PANEL_MULTIFUNC_BITSET_END, *PPANEL_MULTIFUNC_BITSET_END;

#pragma pack()
