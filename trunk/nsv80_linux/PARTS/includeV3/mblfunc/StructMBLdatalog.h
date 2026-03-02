// ==========================================================================
// @(h) StructMBLdatalog.h 

// @(s)
// データログ制御用ヘッダーファイル
//				 
// 作成     2006.07.21 (s.okui)

// 修正履歴
// 2006.07.21 s.okui	新規作成

#pragma pack(2)


/**
 *	prototype
 **/

long		MBLLoadDatalog( void* pHandle, void* pDlogCtrl, FILE* fp );
void		MBLSetAddressDatalog( void* pHandle, void* pData, short nSynchronized, short nType );
MBLRESULT	MBLFuncDatalog( void* pHandle, WORD wType, void* pData, short nSynchronized );
void*		MBLAllocDatalog( void* pHandle );
void		MBLFreeDatalog( void* pHandle, void* pData );


/**
 *	define
 **/

enum MBL_DATALOG_ACTION{
	MBL_DATALOG_START = 0,						// 再開
	MBL_DATALOG_STOP,							// 停止
	MBL_DATALOG_DELETE,							// ログデータ削除
	MBL_DATALOG_SAVE,							// 保存
	MBL_DATALOG_LOAD,							// 読出
	MBL_DATALOG_PAUSE,							// ポーズ
	MBL_DATALOG_CURSORDOWN,						// カーソル順移動
	MBL_DATALOG_CURSORUP,						// カーソル逆移動
};


/**
 *	structure
 **/

/*** データログ制御機能構造 (12byte) ***/
typedef struct _PANEL_MULTIFUNC_DATALOGCTRL{
	WORD			wStructSize;				// 本構造体のサイズ
	WORD			wAction;					// 動作
	WORD			wGroupID;					// 制御対象グループの番号
	WORD			wPartsID;					// 制御対象部品のID
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short	nInputDataOnGraph:1;		// ファイル入力データをグラフに重ねて表示するを有効にする
	unsigned short	xxx:15;						// 予約
#else
	unsigned short	xxx:15;						// 予約
	unsigned short	nInputDataOnGraph:1;		// ファイル入力データをグラフに重ねて表示するを有効にする
#endif
	unsigned short	xxx2;						// 予約
}PANEL_MULTIFUNC_DATALOGCTRL, *PPANEL_MULTIFUNC_DATALOGCTRL;


/*** データログ制御機能構造(RUN) ***/
typedef struct _PANEL_MULTIFUNC_DATALOGCTRL_RUN{
	WORD			wStructSize;				// 本構造体のサイズ
	WORD			wAction;					// 動作
	WORD			wGroupID;					// 制御対象グループの番号
	WORD			wPartsID;					// 制御対象部品のID
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short	nInputDataOnGraph:1;		// ファイル入力データをグラフに重ねて表示するを有効にする
	unsigned short	xxx:15;						// 予約
#else
	unsigned short	xxx:15;						// 予約
	unsigned short	nInputDataOnGraph:1;		// ファイル入力データをグラフに重ねて表示するを有効にする
#endif
	unsigned short	xxx2;						// 予約
}PANEL_MULTIFUNC_DATALOGCTRL_RUN, *PPANEL_MULTIFUNC_DATALOGCTRL_RUN;



/*** データログ制御機能構造(ENDIAN) ***/
typedef struct _PANEL_MULTIFUNC_DATALOGCTRL_END{
	WORD			wStructSize;				// 本構造体のサイズ
	WORD			wAction;					// 動作
	WORD			wGroupID;					// 制御対象グループの番号
	WORD			wPartsID;					// 制御対象部品のID
	short			nBitFld1;
	unsigned short	xxx2;						// 予約
}PANEL_MULTIFUNC_DATALOGCTRL_END, *PPANEL_MULTIFUNC_DATALOGCTRL_END;

#pragma pack()
