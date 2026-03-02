// ==========================================================================
// @(h) StructMBLdatablock.h 

// @(s)
// データブロック制御機能用ヘッダーファイル
//				 
// 作成     2006.07.21 (s.okui)

// 修正履歴
// 2006.07.21 s.okui	新規作成

#pragma pack(2)

/**
 *	prototype
 **/

long		MBLLoadDatablock( void* pHandle, void* pDblkCtrl, FILE* fp );
void		MBLSetAddressDatablock( void* pHandle, void* pData, short nSynchronized, short nType );
MBLRESULT	MBLFuncDatablock( void* pHandle, WORD wType, void* pData, short nSynchronized );
void*		MBLAllocDatablock( void* pHandle );
void		MBLFreeDatablock( void* pHandle, void* pData );
MBLRESULT	MBLCommandDatablock( void* pHandle, void* pData, WORD wCommand, void* pParam, void* pResult, short nSynchronized);

/**
 *	define
 **/

/*** 動作 ***/
enum MBL_DBLK_ACTION{
	MBL_ACTION_DBLK_DIRECT = 0,				// CSV-PLC
	MBL_ACTION_DBLK_INDIRECT,				// CSV-PT-PLC
	MBL_ACTION_DBLK_COMMENT,				// コメント読出し
};

/*** PLC-CSV間設定 ***/
enum MBL_PLC_CSV_ACTION{
	DBLKCMD_DIRECT_CSV_PLC = 0,				// CSV->PLC
	DBLKCMD_DIRECT_PLC_CSV,					// PLC->CSV
	DBLKCMD_DIRECT_DELETE,					// CSV指定ﾚｺｰﾄﾞ削除	
};

/*** PLC-PT-CSV間設定 ***/
enum MBL_PLC_PT_CSV_ACTION{
	DBLKCMD_DIRECT_CSV_PT = 0,				// CSV->PLC
	DBLKCMD_DIRECT_PT_CSV,					// PLC->CSV
	DBLKCMD_DIRECT_PT_PLC,					// CSV指定ﾚｺｰﾄﾞ削除	
	DBLKCMD_DIRECT_PLC_PT,					// CSV指定ﾚｺｰﾄﾞ削除	
};

/*** PLC-PT-CSV間設定 ***/
enum MBL_DBLK_ACCESS{
	DBLK_ACCESS_CSV_PLC			=	11,		// CSV→PLC
	DBLK_ACCESS_CSV_PT			=	14,		// CSV→PTメモリ
	DBLK_ACCESS_RECCOMMENT		=	18,		// CSVからレコードコメント読出し
};

#define DBLK_FUNC_CMDBTN			1		// ボタンからのデータブロック制御


/**
 *	structure
 **/

/*** データブロック直接制御機能アドレス情報構造体 ***/
typedef struct _PANEL_DBLK_DIRECT_ADDRESS_RUN{
	ADDRESS_NUM	 TriggerAddress;				// トリガアドレス
	ADDRESS_NUM	 GroupIndirectAddress;			// グループ番号の間接指定アドレス
	ADDRESS_NUM	 RecordIndirectAddress;			// レコード番号の間接指定アドレス
	ADDRESS_NUM	 FilePlaceIndirectAddress;		// ファイル格納場所の間接指定アドレス
	ADDRESS_NUM	 FileSaveIndirectAddress;		// ファイル保存方法の間接指定アドレス

	NUM_NUM_RUN	 numrTriggerAddress;			// トリガアドレス(モニタ用)
	NUM_NUM_RUN	 numrGroupIndirectAddress;		// グループ番号の間接指定アドレス(モニタ用)
	NUM_NUM_RUN	 numrRecordIndirectAddress;		// レコード番号の間接指定アドレス(モニタ用)
	NUM_NUM_RUN	 numrFilePlaceIndirectAddress;	// ファイル格納場所の間接指定アドレス(モニタ用)
	NUM_NUM_RUN	 numrFileSaveIndirectAddress;	// ファイル保存方法の間接指定アドレス(モニタ用)
}PANEL_DBLK_DIRECT_ADDRESS_RUN, *PPANEL_DBLK_DIRECT_ADDRESS_RUN;
	

/*** データブロック直接指定制御機能情報構造 (16byte) ***/
typedef struct _PANEL_DBLK_DIRECT{
	unsigned short	nFunc;					// 制御内容

#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short	nTrigerFlag:1;			// コマンドボタン表示中に指定のアドレスONで実行
	unsigned short	nGroupNoIndirect:1;		// グループ番号を間接指定する
	unsigned short	nRecordNoIndirect:1;	// レコード番号を間接指定する
	unsigned short	nFilePlaceIndirect:1;	// ファイル格納場所を間接指定する
	unsigned short	nFileSaveIndirect:1;	// ファイル保存方法を間接指定する
	unsigned short	xxx:11;					// 予約
#else /* SH系 (上位から)*/
	unsigned short	xxx:11;					// 予約
	unsigned short	nFileSaveIndirect:1;	// ファイル保存方法を間接指定する
	unsigned short	nFilePlaceIndirect:1;	// ファイル格納場所を間接指定する
	unsigned short	nRecordNoIndirect:1;	// レコード番号を間接指定する
	unsigned short	nGroupNoIndirect:1;		// グループ番号を間接指定する
	unsigned short	nTrigerFlag:1;			// コマンドボタン表示中に指定のアドレスONで実行
#endif /* CPU_BIGEND */

	unsigned short	nGroupNo;				// グループ番号(1-100)
	unsigned short	nRecordNo;				// レコード番号(1-1000)
	unsigned short	nFilePlace;				// ファイル格納場所
	unsigned short	nFileSave;				// ファイル保存方法

	PANEL_DBLK_DIRECT_ADDRESS_RUN* pDirectAddress; 
} PANEL_DBLK_DIRECT, *PPANEL_DBLK_DIRECT;


/*** データブロック直接指定制御機能情報構造(ENDIAN) ***/
typedef struct _PANEL_DBLK_DIRECT_END{
	unsigned short	nFunc;					// 制御内容

	short			nBitFld1;

	unsigned short	nGroupNo;				// グループ番号(1-100)
	unsigned short	nRecordNo;				// レコード番号(1-1000)
	unsigned short	nFilePlace;				// ファイル格納場所
	unsigned short	nFileSave;				// ファイル保存方法
	
	PANEL_DBLK_DIRECT_ADDRESS_RUN* pDirectAddress; 
} PANEL_DBLK_DIRECT_END, *PPANEL_DBLK_DIRECT_END;


/*** データブロック間接指定制御機能アドレス情報構造体 ***/
typedef struct  _PANEL_DBLK_INDIRECT_ADDRESS_RUN{
	ADDRESS_NUM	 TriggerAddress;			// トリガアドレス
	ADDRESS_NUM	 GroupIndirectAddress;		// グループ番号の間接指定アドレス
	ADDRESS_NUM	 RecordIndirectAddress;	    // レコード番号の間接指定アドレス
	ADDRESS_NUM	 FilePlaceIndirectAddress;	// ファイル格納場所の間接指定アドレス
	ADDRESS_NUM	 PtMemoryAddress;			// PTメモリアドレス
	ADDRESS_NUM	 FileSaveIndirectAddress;	// ファイル保存方法の間接指定アドレス

	NUM_NUM_RUN  numrTriggerAddress;			// トリガアドレス(モニタ用)
	NUM_NUM_RUN  numrGroupIndirectAddress;		// グループ番号の間接指定アドレス(モニタ用)
	NUM_NUM_RUN  numrRecordIndirectAddress;	    // レコード番号の間接指定アドレス(モニタ用)
	NUM_NUM_RUN  numrFilePlaceIndirectAddress;	// ファイル格納場所の間接指定アドレス(モニタ用)
	NUM_NUM_RUN  numrPtMemoryAddress;			// PTメモリアドレス(モニタ用)
	NUM_NUM_RUN  numrFileSaveIndirectAddress;	// ファイル保存方法の間接指定アドレス(モニタ用)
}PANEL_DBLK_INDIRECT_ADDRESS_RUN, *PPANEL_DBLK_INDIRECT_ADDRESS_RUN;


/*** データブロック間接指定制御機能情報構造体 (16byte) ***/
typedef struct  _PANEL_DBLK_INDIRECT {
	unsigned short	nFunc;				    // 制御内容
												///< (0:CSV->PT, 1:PT->FILE)
												///< (2:PT->PLC, 3:PLC->PT )
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short	nTrigerFlag:1;		    // コマンドボタン表示中に指定のアドレスONで実行
	unsigned short	nGroupNoIndirect:1;	    // グループ番号を間接指定する
	unsigned short	nRecordNoIndirect:1;    // レコード番号を間接指定する
	unsigned short	nFilePlaceIndirect:1;   // ファイル格納場所を間接指定する
	unsigned short	nRecordComment:1;	    // レコードコメント
	unsigned short	nFileSaveIndirect:1;    // ファイル保存方法を間接指定する
	unsigned short	xxx:10;				    // 予約
#else /* SH系 (上位から)*/
	unsigned short	xxx:10;				    // 予約
	unsigned short	nFileSaveIndirect:1;    // ファイル保存方法を間接指定する
	unsigned short	nRecordComment:1;	    // レコードコメント
	unsigned short	nFilePlaceIndirect:1;   // ファイル格納場所を間接指定する
	unsigned short	nRecordNoIndirect:1;    // レコード番号を間接指定する
	unsigned short	nGroupNoIndirect:1;	    // グループ番号を間接指定する
	unsigned short	nTrigerFlag:1;		    // コマンドボタン表示中に指定のアドレスONで実行
#endif /* CPU_BIGEND */

	unsigned short	nGroupNo;				// グループ番号(1-100)
	unsigned short	nRecordNo;				// レコード番号(1-1000)
	unsigned short	nFilePlace;				// ファイル格納場所
	unsigned short	nFileSave;				// ファイル保存方法

	PANEL_DBLK_INDIRECT_ADDRESS_RUN* pIndirectAddress; 
} PANEL_DBLK_INDIRECT, *PPANEL_DBLK_INDIRECT;


/*** データブロック間接指定制御機能情報構造(ENDIAN) ***/
typedef struct _PANEL_DBLK_INDIRECT_END{
	unsigned short	nFunc;				    // 制御内容  

	short			nBitFld1;

	unsigned short	nGroupNo;				// グループ番号(1-100)
	unsigned short	nRecordNo;				// レコード番号(1-1000)
	unsigned short	nFilePlace;				// ファイル格納場所
	unsigned short	nFileSave;				// ファイル保存方法

	PANEL_DBLK_INDIRECT_ADDRESS_RUN* pIndirectAddress; 
} PANEL_DBLK_INDIRECT_END,*PPANEL_DBLK_INDIRECT_END;


/*** データブロックレコードコメント制御機能アドレス情報構造体 (72byte) ***/
typedef struct  _PANEL_DBLK_RECORDCOMMENT_ADDRESS_RUN{
	ADDRESS_NUM	 TriggerAddress;			// トリガアドレス
	ADDRESS_NUM	 GroupIndirectAddress;		// グループ番号の間接指定アドレス
	ADDRESS_NUM	 TopRecordIndirectAddress;	// 先頭レコード番号の間接指定アドレス
	ADDRESS_NUM	 FilePlaceIndirectAddress;	// ファイル格納場所の間接指定アドレス
	ADDRESS_NUM	 PtMemoryAddress;			// PTメモリアドレス
	ADDRESS_NUM	 LastRecordAddress;			// 最終レコード通知アドレス

	NUM_NUM_RUN  numrTriggerAddress;			// トリガアドレス(モニタ用)
	NUM_NUM_RUN  numrGroupIndirectAddress;		// グループ番号の間接指定アドレス(モニタ用)
	NUM_NUM_RUN  numrTopRecordIndirectAddress;	// 先頭レコード番号の間接指定アドレス(モニタ用)
	NUM_NUM_RUN  numrFilePlaceIndirectAddress;	// ファイル格納場所の間接指定アドレス(モニタ用)
	NUM_NUM_RUN  numrPtMemoryAddress;			// PTメモリアドレス(モニタ用)
	NUM_NUM_RUN  numrLastRecordAddress;			// 最終レコード通知アドレス(モニタ用)
} PANEL_DBLK_RECORDCOMMENT_ADDRESS_RUN,*PPANEL_DBLK_RECORDCOMMENT_ADDRESS_RUN;


/*** データブロックレコードコメント制御機能情報構造体 (14byte) ***/
typedef struct  _PANEL_DBLK_RECORDCOMMENT {
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short	nTrigerFlag:1;			// コマンドボタン表示中に指定のアドレスONで実行
	unsigned short	nGroupNoIndirect:1;		// グループ番号を間接指定する
	unsigned short	nTopRecordNoIndirect:1;	// 先頭レコード番号を間接指定する
	unsigned short	nFilePlaceIndirect:1;	// ファイル格納場所を間接指定する
	unsigned short	nLastRecordWrite:1;		// 最終レコード読出し時通知有無
	unsigned short	xxx:11;					// 予約
#else /* SH系 (上位から)*/
	unsigned short	xxx:11;					// 予約
	unsigned short	nLastRecordWrite:1;		// 最終レコード読出し時通知有無
	unsigned short	nFilePlaceIndirect:1;	// 先頭レコード番号を間接指定する
	unsigned short	nTopRecordNoIndirect:1;	// ファイル格納場所を間接指定する
	unsigned short	nGroupNoIndirect:1;		// グループ番号を間接指定する
	unsigned short	nTrigerFlag:1;			// コマンドボタン表示中に指定のアドレスONで実行
	
#endif /* CPU_BIGEND */

	unsigned short	nGroupNo;               // グループ番号(1-100)
	unsigned short	nTopRecordNo;			// 先頭レコード番号(1-1000)
	unsigned short	nReadRecordNum;			// 読出しレコード数
	unsigned short	nFilePlace;				// ファイル格納場所

	PANEL_DBLK_RECORDCOMMENT_ADDRESS_RUN* pRecordCommentAddress; 
}PANEL_DBLK_RECORDCOMMENT,*PPANEL_DBLK_RECORDCOMMENT;


/*** データブロックレコードコメント制御機能情報構造(ENDIAN) ***/
typedef struct _PANEL_DBLK_RECORDCOMMENT_END{
	short			nBitFld1;

	unsigned short	nGroupNo;               // グループ番号(1-100)
	unsigned short	nTopRecordNo;			// 先頭レコード番号(1-1000)
	unsigned short	nReadRecordNum;			// 読出しレコード数
	unsigned short	nFilePlace;				// ファイル格納場所

	PANEL_DBLK_RECORDCOMMENT_ADDRESS_RUN* pRecordCommentAddress; 
} PANEL_DBLK_RECORDCOMMENT_END, *PPANEL_DBLK_RECORDCOMMENT_END;


/*** データブロック制御機能情報構造体 (8byte) ***/
typedef struct _PANEL_MULTIFUNC_DBLKCTRL {
	WORD	wStructSize;					// 本構造体のサイズ
	WORD	wAction;						// 動作
	void*	ppnlDblk;						// データブロック制御情報のポインタ
}PANEL_MULTIFUNC_DBLKCTRL,*PPANEL_MULTIFUNC_DBLKCTRL;


/*** データブロック制御機能情報構造体(RUN) ***/
typedef struct  _PANEL_MULTIFUNC_DBLKCTRL_RUN{
	WORD	wStructSize;					// 本構造体のサイズ
	WORD	wAction;						// 動作

	// === 以下RUN用情報 ======================================================

	PANEL_DBLK_DIRECT*			pDirect;	// CSV-PLC間設定情報のポインタ
	PANEL_DBLK_INDIRECT*		pIndirect;	// CSV-PT-PLC間設定情報のポインタ
	PANEL_DBLK_RECORDCOMMENT*	pRecord;	// レコードコメント読出情報のポインタ
	
}PANEL_MULTIFUNC_DBLKCTRL_RUN, *PPANEL_MULTIFUNC_DBLKCTRL_RUN;


/*** データブロック制御機能情報構造体(ENDIAN) ***/
typedef struct  _PANEL_MULTIFUNC_DBLKCTRL_END{
	WORD	wStructSize;					// 本構造体のサイズ
	WORD	wAction;						// 動作	
}PANEL_MULTIFUNC_DBLKCTRL_END, *PPANEL_MULTIFUNC_DBLKCTRL_END;


/*** データブロック操作要求情報構造体 ***/
typedef struct _DBLK_CMDCTRL {
	short		nCallFunc;					// 呼び出し元機能(1=CMDBTN,2=Macro,3以降未定)
	short		nType;						// 操作要求種別 (DBLK_ACCESS_XXXに対応)
	short		nGroupNo;					// グループNo
	short		nRecNo;						// レコードNo
	short		nRecCnt;					// 処理対象レコード数
	short		nRecComment;				// 処理対象にレコードコメントを含むか(1=含む)
	short		nDrvType;					// ファイル格納場所(0=本体、1=CF)
	short		nSaveType;					// 保存方法(0=上書き、1=挿入)
	ADDRESS_NUM	addrPtMem;					// PTﾒﾓﾘのアドレス情報
	ADDRESS_NUM	addrLastRec;				// 最終レコード読出し通知アドレス情報
}DBLK_CMDCTRL,*PDBLK_CMDCTRL;


#pragma pack()
