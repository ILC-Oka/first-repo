/*
	Data block RUN用 include file
*/
#ifdef _LINUX
#define MAKE_DBLK_PATH_CF			"/at0/dblk"	/* CF Path 1 */
	//===============================================================
	//[NSV3 Porting]:: USB Support
	//===============================================================
// NSV3 Porting: USB support
#define MAKE_DBLK_PATH_USB			"/uat0/dblk"
#define MAKE_DBLK_PATH_FR1 			"/fr1"		/* 本体内 */
//#define MAKE_DBLKH_PATH_SH4R2 	"/fr2"	/* FROM Path 2 */
#define MAKE_DBLKH_PATH_FNAME TEXT("dblk.cfg")			/*	Data block header設定ファイルフルパス生成用  */
#ifdef NB_V1//暫定 実際のファイルはDBが大文字なのでそうしておくが、どういう意図だったか確認したほうが良い
#define MAKE_DBLK_PATH_FNAME TEXT("DBlk%03d.cfg")		/*	Data block設定ファイルフルパス生成用 */		//NSV3 porting: to match file name 
#else
#define MAKE_DBLK_PATH_FNAME TEXT("dblk%03d.cfg")		/*	Data block設定ファイルフルパス生成用 */		//NSV3 porting: to match file name 
#endif
#else /*_LINUX*/
#define MAKE_DBLKH_PATH_FNAME TEXT("%s\\Dblk.cfg")			/*	Data block header設定ファイルフルパス生成用  */
#define MAKE_DBLK_PATH_FNAME TEXT("%s\\Dblk%03d.cfg")		/*	Data block設定ファイルフルパス生成用 */
#endif //_LINUX
/* 数値のタイプ(List選択番号) */
#define NUM_SEL_INT				0			/* 符号付きﾜｰﾄﾞ */
#define NUM_SEL_UINT			1			/* 符号なしﾜｰﾄﾞ */
#define NUM_SEL_DINT			2			/* 符号付き2ﾜｰﾄﾞ */
#define NUM_SEL_UDINT			3			/* 符号なし2ﾜｰﾄﾞ */
#define NUM_SEL_REAL			4			/* 実数 */
#define NUM_SEL_BCD2			5			/* BCD */
#define NUM_SEL_BCD2L			6			/* BCD2ﾜｰﾄﾞ */
#define NUM_SEL_BCD1S			7			/* 符号付きBCD(F) */
#define NUM_SEL_BCD1SL			8			/* 符号付きBCD2ﾜｰﾄﾞ(F) */
#define NUM_SEL_BCD2S			9			/* 符号付きBCD(1) */
#define NUM_SEL_BCD2SL			10			/* 符号付きBCD2ﾜｰﾄﾞ(1) */

#define NUM_SIZE_SHORT			0			/*  １ワード */
#define NUM_SIZE_LONG			1			/*  ２ワード */
#define NUM_SIZE_FLOAT			2			/*  実数 */
#define NUM_SIZE_BCD_SHORT		3			/*  ＢＣＤ１ワード */
#define NUM_SIZE_BCD_LONG		4			/*  ＢＣＤ２ワード */
#define NUM_SIZE_OB_SHORT		5			/*  OCT/BIN １ワード */
#define NUM_SIZE_OB_LONG		6			/*  OCT/BIN ２ワード */
#define NUM_SIZE_DOUBLE			7			///<   2003.07.30 DOUBLE型

// 2004/5/11アイコンのユーザ編集↓
#define ICON_DBLK_LOAD		0
#define ICON_DBLK_SAVE		1
#define ICON_DBLK_WRITE		2
#define ICON_DBLK_READ		3
#define ICON_DBLK_ADD		4
#define ICON_DBLK_DEL		5
// 2004/5/11アイコンのユーザ編集↑

// NSV7:データブロック操作機能番号
#define DBLK_ACCESS_LOAD		1			///< CSVデータ全読出し
#define DBLK_ACCESS_SAVE		2			///< CSVデータ全保存
#define DBLK_ACCESS_READ		3			///< PLCから読出し
#define DBLK_ACCESS_WRITE		4			///< PLCに書込み
#define DBLK_ACCESS_ADD			5			///< メモリ上に１レコード追加
#define DBLK_ACCESS_DEL			6			///< メモリ上から１レコード削除
#define DBLK_ACCESS_CFLOAD		7			///< CSVデータ全読出し(CF用)
#define DBLK_ACCESS_CFSAVE		8			///< CSVデータ全保存  (CF用)
#define DBLK_ACCESS_QUIT		99			///< CSV読出し領域開放
#define DBLK_ACCESS_CSV_PLC		11			///< CSV→PLC
#define DBLK_ACCESS_PLC_CSV		12			///< PLC→CSV
#define DBLK_ACCESST_DELETE		13			///< CSVから指定レコード削除
#define DBLK_ACCESS_CSV_PT		14			///< CSV→PTメモリ
#define DBLK_ACCESS_PT_CSV		15			///< PTメモリ→CSV
#define DBLK_ACCESS_PT_PLC		16			///< PTメモリ→PLC
#define DBLK_ACCESS_PLC_PT		17			///< PLC→PTメモリ
#define DBLK_ACCESS_RECCOMMENT	18			///< CSVからレコードコメント読出し

// NSV7:データブロック操作エラー番号
#define RET_DBLK_SUCCESS		0			///< データブロック操作成功
#define RET_DBLK_ERR_GROUP		10			///< ｸﾞﾙｰﾌﾟ範囲外
#define RET_DBLK_ERR_REC		11			///< ﾚｺｰﾄﾞ範囲外
#define RET_DBLK_ERR_RECMAX		12			///< 既に1000件登録済み
#define RET_DBLK_ERR_CSVOPEN	13			///< CSVﾌｧｲﾙｵｰﾌﾟﾝ異常
#define RET_DBLK_ERR_CSVMAKE	14			///< CSVﾌｧｲﾙ作成異常
#define RET_DBLK_ERR_CSVSAVE	15			///< CSVﾌｧｲﾙ保存異常
#define RET_DBLK_ERR_PLC		16			///< PLCとの通信異常
#define RET_DBLK_ERR_PTMEM		17			///< PTメモリ範囲異常
#define RET_DBLK_ERR_DRAM		18			///< メモリ不足

// NSV7:データブロック操作呼び出し元機能
#define DBLK_FUNC_CMDBTN		1			///< コマンドボタン
#define DBLK_FUNC_MACRO			2			///< (予約)マクロ

// データ用ＣＳＶファイルの１行最大文字数（これ以上の場合は正常に読み込めない）
#define MAX_CSVREAD				32768		///< CSV1レコード分読出し可能サイズ

#pragma pack(1)

/* RUN用データ */
typedef struct _PANEL_DBLOCK_FIELD_RUN {
	long lOffset;						/* field data offset */
	NUM_NUM_RUN numrWrite;				/* 書込アドレス				*/
	NUM_NUM_RUN numrRead;				/* 読出アドレス				*/
} PANEL_DBLOCK_FIELD_RUN,*PPANEL_DBLOCK_FIELD_RUN;

/* 各グループのデータ */
typedef struct _PANEL_DBLOCK_FILE {
	PANEL_DBLOCK_ITEM item;				/* item data */
	PPANEL_DBLOCK_SET pField;			/* field data */
	PPANEL_DBLOCK_FIELD_RUN pRun;		/* run data */
	void *pRecordBuf;					/* record data buffer */
	NUM_NUM_RUN numrInterLock;			/* file save interlock data */
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short nFirst:1;			/* 1:load時 */
	unsigned short nChanged:1;			/* 1:data changed */
	unsigned short nPartsAck:1;			/* 1:DBlock部品が変化を受け取った */
	unsigned short xxx:13;
#else /* SH系 (上位から)*/
	unsigned short xxx:13;
	unsigned short nPartsAck:1;			/* 1:DBlock部品が変化を受け取った */
	unsigned short nChanged:1;			/* 1:data changed */
	unsigned short nFirst:1;			/* 1:load時 */
#endif /* CPU_BIGEND */
	long lRecordLen;					/* tmp fileの1record長 */
	long lRecordCnt;					/* record総数 */
	long lRecordMax;					/* record最大数 */
	long lCurrent;						/* 現在のrecord位置(-1:data無し) */
	short nRecordCommentNum;			/* ﾚｺｰﾄﾞｺﾒﾝﾄの文字数(1-32) */
	short nRecordCommentFormat;			/* ﾚｺｰﾄﾞｺﾒﾝﾄの文字形式(0=Multibyte,1=Unicode) */
} PANEL_DBLOCK_FILE,*PPANEL_DBLOCK_FILE;

#define MAX_ID_PER_PAGE	10000

typedef struct _PANEL_DBLOCK_HINT {
	short nBlockNo;						/* 変化したBlock no. */
	long lRecordNo;						/* 変化したrecord no. */
	short nFieldNo;						/* 変化したfield no. */
	short nPageNo;						/* 変化したpage no. */
	short nPos[2];						/* 変化した部品座標  00.8.8 */
	unsigned long ulFlag[(MAX_ID_PER_PAGE+31)/32];	/* 変化フラグ */
} PANEL_DBLOCK_HINT,*PPANEL_DBLOCK_HINT;

// 2004/5/11アイコンのユーザ編集↓
typedef struct DBLK_ICON_INFO {
	WCHAR szIconFileName[6][12+1];		/* アイコンファイル名 */
}DBLK_ICON_INFO,*PDBLK_ICON_INFO;
// 2004/5/11アイコンのユーザ編集↓

/* NSV7:データブロック操作要求情報 */
typedef struct _DBLK_CMDCTRL {
	short		nCallFunc;				/* 呼び出し元機能(1=CMDBTN,2=Macro,3以降未定) */
	short		nType;					/* 操作要求種別 (DBLK_ACCESS_XXXに対応) */
	short		nGroupNo;				/* グループNo */
	short		nRecNo;					/* レコードNo */
	short		nRecCnt;				/* 処理対象レコード数 */
	short		nRecComment;			/* 処理対象にレコードコメントを含むか(1=含む) */
	short		nDrvType;				/* ファイル格納場所(0=本体、1=CF) */
	short		nSaveType;				/* 保存方法(0=上書き、1=挿入) */
	ADDRESS_NUM	addrPtMem;				/* PTﾒﾓﾘのアドレス情報 */
	ADDRESS_NUM	addrLastRec;			/* 最終レコード読出し通知アドレス情報 */
} DBLK_CMDCTRL,*PDBLK_CMDCTRL;

typedef struct _PANEL_DBLOCK_RUN {
	PANEL_DBLOCK head;							/* data block header */
	PPANEL_DBLOCK_FILE	pFile;					/* data block file data */
	PANEL_DBLOCK_HINT hint;						/* hint data */
// 2004/5/11アイコンのユーザ編集↓
	PDBLK_ICON_INFO pIconInfo;					/*アイコン情報*/
// 2004/5/11アイコンのユーザ編集↓
	DBLK_CMDCTRL CmdCtrl;						/*データブロック操作情報 */
} PANEL_DBLOCK_RUN,*PPANEL_DBLOCK_RUN;


/* NSV7:データブロック操作関数用プロトタイプ */
short DblkCmdEvent( void *, short, PPANEL_DBLOCK_RUN );
short DblkCsvToPlc( void *, PPANEL_DBLOCK_FILE, PDBLK_CMDCTRL, BYTE );
short DblkPlcToCsv( void *, PPANEL_DBLOCK_FILE, PDBLK_CMDCTRL, BYTE );
short DblkDelRec( void *, PPANEL_DBLOCK_FILE, PDBLK_CMDCTRL, BYTE );
short DblkCsvToPt( void *, PPANEL_DBLOCK_FILE, PDBLK_CMDCTRL, BYTE );
short DblkPtToCsv( void *, PPANEL_DBLOCK_FILE, PDBLK_CMDCTRL, BYTE );
short DblkPtToPlc( void *, PPANEL_DBLOCK_FILE, PDBLK_CMDCTRL );
short DblkPlcToPt( void *, PPANEL_DBLOCK_FILE, PDBLK_CMDCTRL );
short DblkReadComment( void *, PPANEL_DBLOCK_FILE, PDBLK_CMDCTRL, BYTE );

short DblkLoadOneRec( void *, TCHAR *, PDBLK_CMDCTRL, BYTE, WCHAR * );
short DblkSaveOneRec( void *, TCHAR *, PDBLK_CMDCTRL, BYTE, WCHAR *, long );
short DblkReadOneRec( void *, PPANEL_DBLOCK_FILE, short, char * );
short DblkWriteOneRec( void *, PPANEL_DBLOCK_FILE, short, char * );
short DblkGetOneRec( void *, PPANEL_DBLOCK_FILE, PDBLK_CMDCTRL, void * );
short DblkSetOneRec( void *, PPANEL_DBLOCK_FILE, PDBLK_CMDCTRL, void *, short );
short DblkCsvToMem( PPANEL_DBLOCK_FILE, WCHAR *, char *, short );
short DblkMemToCsv( PPANEL_DBLOCK_FILE, char *, WCHAR *, short );

BOOL GetOneWord(  char *,  long *, char * );
BOOL GetOneWordW( WCHAR *, long *, WCHAR * );
void ConvCSV( WCHAR *, char * );
void ConvCSVW( WCHAR *, WCHAR * );
short DblkSkipOtherRec( FILE *, short, BYTE );
short CsvCopyRec( FILE *, FILE *, short, BYTE, short * );
FILE *DblkCsvOpen( void *, TCHAR *, short, BYTE, char * );

short DblkGetMemData( void *, ADDRESS_NUM, short *, long, short, short, short, long * ,short);
short DblkSetMemData( void *, ADDRESS_NUM, short *, long, short, short, short, long * ,short);

int DblkTmpToOrg( char *, char * );

short DblkFWriteReturn( short nCode, void* pData, FILE* fp );

#pragma pack()
