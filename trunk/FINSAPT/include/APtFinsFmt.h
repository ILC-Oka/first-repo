#define		FROM_PATH		"C:\\"
typedef			char		 CHAR;

//#define		SENDDMAXLEN		1024	/* MAXデータ長*/
//#define		SENDDMAXLEN		256	/* MAXデータ長*/
#define		SENDDMAXLEN		(28+512)/* MAXデータ長*/

#define		RSP_CMD1		0x32
#define		RSP_CMD2		0x25


// INIファイルディフォルト定義
#define CXD_DATA_PATH "/home/" STR(USER) "/NS_Linux"
#define	APT_FINSPRG_INI	"NSTrans.ini"

#define	PROJE_NAME			"Project.ipp"		// プロジェクトファイル名

#define	PROFILE_PATH		"/fr0/etc"			//
#define	PROFILE_R0_PATH		"/r0/etc"
//#define	PROFILE_PATH		"/fr1"			//
		
#define	APT_OS9					0x10		// OS-9
#define	APT_OS9_PATH			"/fr0/sys"

#define	APT_OS9ADD				0x20		// OS-9差分
//#define	APT_OS9ADD_PATH			"/fr0/SystemUpdate"
#define	APT_OS9ADD_PATH			"/fr0/bin"

#define	APT_RUN					0x30		// run
#define	APT_RUN_PATH			"/fr0/run"

#define	APT_ETC					0x40		// etc
#define	APT_ETC_PATH			"/fr0/etcsys"

#define	APT_FINSGATEWAY			0x50		// FINSGATEWAY用
#define	APT_FINSGATEWAY_PATH	"/fr0/fgw"

#define	APT_FONT				0x60		// フォント
#define	APT_FONT_PATH			"/fr0/font"

#define	APT_OTHER				0x99		// その他のプログラム用
#define	APT_OTHER_PATH			"/fr0/other"

#define	APT_DATA				0x70		// マニュアル類
#define	APT_DATA_PATH			"/fr0/data"

#define	APT_LDRMT				0x80		// ラダーモニタ
#define	APT_LDRMT_PATH			"/fr0/tool/ldrmt"

#define	APT_PROCON				0x81		// プロコン
#define	APT_PROCON_PATH			"/fr0/tool/procon"

#define	APT_CRTPRG				0xA0		// 表示プログラム
#define	APT_CRTPRG_PATH			"/fr1"
#define	APT_CRTPRG_PATH2		"/fr2"

#define	APT_CRTPRG2				0xA1		// 表示プログラム(/fr2）
#define	APT_PROFILE				0xA2		// 表示プログラム(INIファイル）

#define	APT_CFFILE				0xB0		// CF内ﾌｧｲﾙ
#define	APT_CFDIR				0xBF		// CF内ﾃﾞｨﾚｸﾄﾘ

/*NSJ*/
#define	MAXPATH	14
//#define	MAXPATH	11

#define		FILE_TYPE
#define		KEYWORD_ID		"A-PTVer01R0"
/*識別情報フォーマット	*/
/* パソコン-> A-PT		*/
/* レスポンス応答共通部	*/

#pragma pack(push,1)
typedef struct _APtSdComFmt{
	BYTE	bCmd1;
	BYTE	bCmd2;
	BYTE	bECode_h;
	BYTE	bECode_l;
	BYTE	bUuid[16];
	DWORD	dwDpid;
	DWORD	dwStatus;
} APtSdComFmt;
#pragma pack(pop)

#pragma pack(push,1)
typedef struct _APtIDFmt{
	BYTE	bCmd1;
	BYTE	bCmd2;
	BYTE	bUuid[18];
	DWORD	dwDpid;
} APtIDComFmt;
#pragma pack(pop)

/* A-PT ->パソコン */
#pragma pack(push,1)
typedef struct _APtIDRspFmt{
	BYTE	bCmd1;
	BYTE	bCmd2;
	BYTE	bECode_h;
	BYTE	bECode_l;
	BYTE	bUuid[16];
	DWORD	dwDpid;
	DWORD	dwStatus;
	BYTE	KeyWord[64];
} APtIDRspFmt;
#pragma pack(pop)

/* A-PT問合わせ情報フォーマット	*/
/* パソコン-> A-PT				*/
#pragma pack(push,1)
typedef struct _APtInfoFmt{
	BYTE	bCmd1;
	BYTE	bCmd2;
	BYTE	bUuid[16];
	DWORD	dwDpid;
} APtInfoFmt;
#pragma pack(pop)

/* A-PT問合わせ情報フォーマット	*/
/* パソコン-> A-PT				*/
#pragma pack(push,1)
typedef struct _APtInfoRvFmt{
	BYTE	bCmd1;
	BYTE	bCmd2;
	BYTE	bECode_h;
	BYTE	bECode_l;
	BYTE	bUuid[16];
	DWORD	dwDpid;
	DWORD	dwStatus;
	DWORD	dwVersion;		/* RUN 本体バージョン	*/
	DWORD	dwFRomCapa;		/* フラッシュROMの容量	*/
} APtInfoRvFmt;
#pragma pack(pop)

/* 本体内プロジェクト情報フォーマット	*/
/* パソコン-> A-PT				*/
#ifndef _LINUX //NSV3 Porting::Fix planio 320.
#pragma pack(push,1)
#endif
typedef struct _APtPrjInfoRvFmt{
	BYTE	bCmd1;
	BYTE	bCmd2;
	BYTE	bECode_h;
	BYTE	bECode_l;
	BYTE	bUuid[16];
	DWORD	dwDpid;
	DWORD	dwStatus;
	DWORD	dwDataVersion;		/* データバージョン	*/
	CHAR	cTittle[65];		/* 画面タイトル名	*/
	WORD	wSum;				/* チェックサム		*/
	CHAR	cPrjName[42];		/* プロジェクトファイル名	*/
} APtPrjInfoRvFmt;
//===============================
//[NSV3 Porting] Fix planio 320.
//===============================
#ifndef _LINUX
#pragma pack(pop)
#endif/*_LINUX*/

//#define	CRTINFOMAX	5
#define	CRTINFOMAX	1			//mogami
/* 画面情報一覧フォーマット	*/

// 送信データ部
#pragma pack(push,1)
typedef struct _APtCrtInfoRvFmt{
	BYTE	bCmd1;
	BYTE	bCmd2;
	BYTE	bUuid[16];
	DWORD	dwDpid;
	WORD	wSno;				/* シリアル番号*/
}APtCrtInfoRv;
#pragma pack(pop)

//#pragma pack(push,1)
typedef struct _APtCrtInfoSda{
	DWORD	dwVersion;			/* データバージョン		*/
	DWORD	dwPageNo;			/* 画面番号				*/
	BYTE	cTitle[128];		/* 画面タイトル			*/
	WORD	wSum;				/* チェックサム			*/
	BYTE	bPack;				/* 圧縮有無				*/
	BYTE	bDate[7];			/* 日付					*/
} stCrtInfoSDa;
//#pragma pack(pop)

//#pragma pack(push,1)
typedef struct _APtCrtInfoRspFmt{
	BYTE	bCmd1;
	BYTE	bCmd2;
	BYTE	bECode_h;
	BYTE	bECode_l;
	BYTE	bUuid[16];
	DWORD	dwDpid;
	DWORD	dwStatus;
	WORD	wSno;
	WORD	wNumber;			/* 格納ファイル情報数 */
	stCrtInfoSDa	stDa[CRTINFOMAX];	
} APtCrtInfoRspFmt;
//#pragma pack(pop)



/* 本体の画面サイズ情報フォーマット	*/
#pragma pack(push,1)
typedef struct _APtCrtSizeRvFmt{
	BYTE	bCmd1;
	BYTE	bCmd2;
	BYTE	bECode_h;
	BYTE	bECode_l;
	BYTE	bUuid[16];
	DWORD	dwDpid;
	DWORD	dwStatus;
	WORD	wSizeX;			/* 画面サイズ（横ピクセル数)	*/
	WORD	wSizeY;			/* 画面サイズ（縦ピクセル数)	*/
} APtCrtSizeRvFmt;
#pragma pack(pop)

#define	LANGU_MAX	100
/* 本体の言語種別情報一覧フォーマット	*/

#pragma pack(push,1)
typedef struct _APtLanguRvFmt{
	BYTE	bCmd1;
	BYTE	bCmd2;
	BYTE	bECode_h;
	BYTE	bECode_l;
	BYTE	bUuid[16];
	DWORD	dwDpid;
	DWORD	dwStatus;
	WORD	wNumber;				/* 情報数			*/
	DWORD	languNo[LANGU_MAX];		/* 言語種別番号		*/
} APtLanguRvFmt;
#pragma pack(pop)

/* 通信デバイスの可否問合わせ */
#pragma pack(push,1)
typedef struct _APtDevFmt{
	BYTE	bCmd1;
	BYTE	bCmd2;
	BYTE	bUuid[16];
	DWORD	dwDpid;
	BYTE	bDevInfo[128];		/* デバイス情報 */
} APtDevFmt;
#pragma pack(pop)

#pragma pack(push,1)
typedef struct _APtDevOkRvFmt{
	BYTE	bCmd1;
	BYTE	bCmd2;
	BYTE	bECode_h;
	BYTE	bECode_l;
	BYTE	bUuid[16];
	DWORD	dwDpid;
	DWORD	dwStatus;
	BYTE	bResult;				/* 通信デバイスの可否	*/
	BYTE	bdmy;					/* ﾀﾞﾐｰ */
} APtDevOkRvFmt;
#pragma pack(pop)

/* ファイルのチェックサム要求 */
#pragma pack(push,1)
typedef struct _APtFileChkSumFmt{
	APtIDComFmt		stCom;		/* 共通部			*/
	WORD	wFileType;			/* ファイルタイプ	*/
	BYTE	cFileName[128];		/* ファイル名称		*/
	BYTE	bSyubetu;			/* ファイル種別		*/
	BYTE	bDmy;
} APtFileChkSumFmt;
#pragma pack(pop)

#pragma pack(push,1)
typedef struct _APtFileChkSumRvFmt{
	BYTE	bCmd1;
	BYTE	bCmd2;
	BYTE	bECode_h;
	BYTE	bECode_l;
	BYTE	bUuid[16];
	DWORD	dwDpid;
	DWORD	dwStatus;
	WORD	wSum;					/* チェックサム値	*/
}APtFileChkSumRvFmt;
#pragma pack(pop)

/* 画面情報の削除要求 */
#pragma pack(push,1)
typedef struct _APtCrtPrjDelRvFmt{
	BYTE	bCmd1;
	BYTE	bCmd2;
	BYTE	bECode_h;
	BYTE	bECode_l;
	BYTE	bUuid[16];
	DWORD	dwDpid;
	DWORD	dwStatus;
} APtCrtPrjDelRvFmt;
#pragma pack(pop)


#define	DATE_LEN	7
/* 画面及びシステムファイルデータ情報	*/
#pragma pack(push,1)
typedef struct _APFileInfo{
	CHAR	Fname[128];			/* ファイル名称			*/
	DWORD	dwSize;				/* ファイルサイズ		*/
	BYTE	bDate[DATE_LEN];	/* 日付（BCD）			*/
	BYTE	bFSyubetu;			/* システムファイル種別	*/
} APFILEINFO;
#pragma pack(pop)

/* パソコン<-> A-PT	  */
#pragma pack(push,1)
typedef struct _APtFileInfoFmt{
	BYTE	bCmd1;
	BYTE	bCmd2;
	BYTE	bECode_h;
	BYTE	bECode_l;
	BYTE	bUuid[16];
	DWORD	dwDpid;				
	DWORD	dwStatus;			/* ステータス		*/
	WORD	wSidNo;				/* シリアル番号		*/
	WORD	wNumber;			/* ファイル情報数	*/
} APtFileInfoFmt;
#pragma pack(pop)

//#pragma pack(push,1)
typedef struct _APtFileInfoRvFmt{
	BYTE	bCmd1;
	BYTE	bCmd2;
	BYTE	bUuid[16];
	DWORD	dwDpid;
	WORD	wSidNo;				/* シリアル番号*/
}APtFileInfoRv;
//#pragma pack(pop)

/* パソコン<-> A-PT	*/
#pragma pack(push,1)
typedef struct _APtFileInfoSdFmt{
	APtFileInfoFmt	stCom;
	BYTE	bDat[SENDDMAXLEN-sizeof(APtFileInfoFmt)];	/* 一覧データ */
} APtFileInfoSdFmt;
#pragma pack(pop)

/*//////////////////////////////////*/
/* パソコン<-> A-PT					*/

#pragma pack(push,1)
typedef struct _APtRvComFmt{
	BYTE	bCmd1;
	BYTE	bCmd2;
	BYTE	bECode_h;
	BYTE	bECode_l;
	BYTE	bUuid[16];
	DWORD	dwDpid;				
	DWORD	dwStatus;			/* ステータス		*/
	WORD	wSidNo;				/* シリアル番号		*/
	WORD	wNumber;			/* ファイル情報数	*/
} APtFileComFmt;
#pragma pack(pop)

/* ファイルダウンロード		*/
/* パソコン -> A-PT			*/
#pragma pack(push,1)
typedef struct _APtFileDwnLoadFmt1{
	APtIDComFmt		stCom;
	WORD	wFileSum;
	WORD	wFileNo;		/* 転送ファイル番号	*/
	DWORD	dwF_TotalSize;	/* 転送ファイル総容量		*/
	WORD	wFileType;
	WORD	wSno;
	CHAR	cFileName[128];
	DWORD	dwSize;
	BYTE	date[7];
	BYTE	bSyubetu;
} APtFileDwnLoadFmt1;
#pragma pack(pop)

#pragma pack(push,1)
typedef struct _APTDwnHedFmt{
	WORD	wFileNo;
	WORD	wSno;
	WORD	wFlg;
//==============================================
//[NSV3 Porting] Resolve structure padding.
//==============================================
#ifdef _LINUX
	WORD 	dummy;
#endif/*_LINUX*/
	DWORD	dwSize;
}APtDwnHedFmt;
#pragma pack(pop)

#pragma pack(push,1)
typedef struct _APtFileDwnLoadFmt2{
	APtIDComFmt		stCom;
	APtDwnHedFmt	stDwnHedFmt;
	BYTE	date[SENDDMAXLEN-sizeof(APtFileInfoFmt)-sizeof(APtDwnHedFmt)];
} APtFileDwnLoadFmt2;
#pragma pack(pop)

//===========================================
//NSV3 porting : padding required
//===========================================
#ifndef _LINUX
#pragma pack(push,1)
#endif/*_LINUX*/
typedef struct _APtFileDwnLoadRspFmt1{
	BYTE	bCmd1;
	BYTE	bCmd2;
	BYTE	bECode_h;
	BYTE	bECode_l;
	BYTE	bUuid[16];
	DWORD	dwDpid;	
	DWORD	dwStatus;		/* ステータス		  */
	WORD	wFileNo;		/* 転送ファイル番号	  */
	WORD	wSno;			/* シリアル番号		  */
	WORD	wflg;			/* フラグ			  */
}APtFileDwnLoadRsp1;
#ifndef _LINUX
#pragma pack(pop)
#endif
/*//////////////////////////////////*/
/* Up Load							*/ 
/*----------------------------------*/
#pragma pack(push,1)
typedef struct _APtFileInfoUpFmt{
	BYTE	bCmd1;
	BYTE	bCmd2;
	BYTE	bECode_h;
	BYTE	bECode_l;
	BYTE	bUuid[16];
	DWORD	dwDpid;				
	DWORD	dwStatus;			/* ステータス	*/
	WORD	wSidNo;				/* シリアル番号	*/
	WORD	wNumber;			/* ファイル情報数*/
} APtFileInfoUpFmt;
#pragma pack(pop)

/* 属性要求コマンド	*/
#pragma pack(push,1)
typedef struct _APtUpLoadZokuRvFmt{
	APtIDComFmt		stCom;		/* 共通部			*/
	WORD	wFileSum;			/* 転送ファイル総数	*/
	WORD	wFileNo;			/* 転送ファイル番号	*/
	WORD	wSno;				/* シリアル番号		*/
	CHAR	cFileName[128];		/* ファイル名称		*/
	BYTE	bSyubetu;			/* ファイル種別		*/
	BYTE	bdmy;				/* ダミー			*/
} APtUpLoadZokuRvFmt;
#pragma pack(pop)

/* ファイルデータ要求 */
#pragma pack(push,1)
typedef struct _APTUpLoadDataRvFmt{
	APtIDComFmt		stCom;		/* 共通部				*/
	WORD	wFileNo;			/* ファイル番号			*/
	WORD	wSno;				/* シリアル番号			*/
	WORD	wFlg;				/* 1ファイル転送完了フラグ*/
	DWORD	dwStatus;			/* ステータス			*/
}APtUpLoadDataRvFmt;
#pragma pack(pop)

/* ファイル属性応答		*/
#pragma pack(push,1)
typedef struct _APTUpLoadZokuSdFmt{
	APtSdComFmt		stCom;		/* レスポンス応答共通部	*/
	WORD	wSno;				/* シリアル番号			*/
	CHAR	cFileName[128];		/* ファイル名称			*/
	DWORD	dwSize;				/* ファイルのサイズ		*/
	BYTE	date[7];			/* ファイルの日付		*/
	BYTE	bSyubetu;			/* ファイル種別			*/
}APtUpLoadZokuSdFmt;
#pragma pack(pop)

#pragma pack(push,1)
typedef struct _APtUpLoadDataHedSdFmt{
	WORD	wFileNo;			/* ファイル番号				*/
	WORD	wSno;				/* シリアル番号				*/
	WORD	wFlg;				/* 1ファイル転送完了フラグ	*/
//==========================================
// [NSV3 porting] dummy for pedding: FinsAPT
//==========================================
#ifdef _LINUX
	WORD 	dummy;
#endif/*_LINUX*/
	DWORD	dwSize;				/* 送信データ長				*/
} APtUpLoadDataHedSdFmt;
#pragma pack(pop)

/* ファイルデータ応答	*/
#pragma pack(push,1)
typedef struct _APtUpLoadDataSdFmt{
	APtSdComFmt		stCom;			/* レスポンス応答共通部		*/
	APtUpLoadDataHedSdFmt	stUpHedFmt;
	BYTE	date[SENDDMAXLEN-sizeof(APtSdComFmt)-sizeof(APtUpLoadDataHedSdFmt)];
} APtUpLoadDataSdFmt;
#pragma pack(pop)

/* リセット */
#pragma pack(push,1)
typedef struct _APtResetFrm{
	BYTE	bCmd1;
	BYTE	bCmd2;
/*	BYTE	bECode_h;
	BYTE	bECode_l;	*/
	BYTE	bUuid[16];
	DWORD	dwDpid;				
} APtResetFrm;
#pragma pack(pop)

#pragma pack(push,1)
typedef struct _APtResetOkFrm{
	BYTE	bCmd1;
	BYTE	bCmd2;
	BYTE	bECode_h;
	BYTE	bECode_l;
	BYTE	bUuid[16];
	DWORD	dwDpid;				
	DWORD	dwStatus;			/* ステータス	*/
} APtResetOkFrm;
#pragma pack(pop)

/* 本体のバージョン問い合わせ */
#pragma pack(push,1)
typedef struct _APtNsVersionFrm{
	BYTE	bCmd1;
	BYTE	bCmd2;
/*	BYTE	bECode_h;
	BYTE	bECode_l;	*/
	BYTE	bUuid[16];
	DWORD	dwDpid;				
} APtNsVersionFrm;
#pragma pack(pop)

#pragma pack(push,1)
typedef struct _APtNsVersionOkFrm{
	BYTE	bCmd1;
	BYTE	bCmd2;
	BYTE	bECode_h;
	BYTE	bECode_l;
	BYTE	bUuid[16];
	DWORD	dwDpid;
	DWORD	dwStatus;
	WORD	dVersion;
} APtNsVersionOkFrm;
#pragma pack(pop)

/* 機種名称問い合わせ */
#pragma pack(push,1)
typedef struct _APtNsTypeFrm{
	BYTE	bCmd1;
	BYTE	bCmd2;
/*	BYTE	bECode_h;
	BYTE	bECode_l;	*/
	BYTE	bUuid[16];
	DWORD	dwDpid;				
} APtNsTypeFrm;
#pragma pack(pop)

#pragma pack(push,1)
typedef struct _APtNsTypeOkFrm{
	BYTE	bCmd1;
	BYTE	bCmd2;
	BYTE	bECode_h;
	BYTE	bECode_l;
	BYTE	bUuid[16];
	DWORD	dwDpid;
	DWORD	dwStatus;
	BYTE	bNsType[18];
} APtNsTypeOkFrm;
#pragma pack(pop)

//↓01/09/03 mogami
// 170コマンド(CF内ファイル情報一覧)

//===============================================================================
// [NSV3 Porting]: Memory card content to show on Memory card Transfer Application
//===============================================================================
#ifdef _LINUX
typedef struct _APtCfInfoRvFmt{
	APtIDComFmt		stCom;
	WORD	wSno;				/* シリアル番号*/
}APtCfInfoRv;
#else
#pragma pack(push,1)
typedef struct _APtCfInfoRvFmt{
	APtIDComFmt		stCom;
	WORD	wSno;				/* シリアル番号*/
}APtCfInfoRv;
#pragma pack(pop)
#endif/*_LINUX*/
// 170レスポンス(CF内ファイル情報一覧)
#pragma pack(push,1)
typedef struct _APtCfInfoRspFmt{
	BYTE	bCmd1;
	BYTE	bCmd2;
	BYTE	bECode_h;
	BYTE	bECode_l;
	BYTE	bUuid[16];
	DWORD	dwDpid;	
	DWORD	dwStatus;
	WORD	wSno;
	WORD	wNumber;			/* 格納ファイル情報数 */
	struct{
		BYTE	cFileNum[128];	// ファイル名
		DWORD  	dwSize      ;	// ファイルサイズ
		BYTE	bDate[7]    ;	// 日付
		BYTE	bkind       ;	// ファイル種別
	}Data[1] ;
} APtCfInfoRspFmt;
#pragma pack(pop)

// 180コマンド(CF内ファイルのダウンロード1)
#pragma pack(push,1)
typedef struct _APtCfFileDwnLoadFmt1{
	APtIDComFmt		stCom;
	WORD	wFileSum;
	WORD	wFileNo;		/* 転送ファイル番号	*/
	DWORD	dwF_TotalSize;	/* 転送ファイル総容量		*/
	WORD	wFileType;
	WORD	wSno;
	CHAR	cFileName[128];
	DWORD	dwSize;
	BYTE	date[7];
	BYTE	bSyubetu;
} APtCfFileDwnLoadFmt1;
#pragma pack(pop)

#pragma pack(push,1)
typedef struct _APTCfDwnHedFmt{
	WORD	wFileNo;
	WORD	wSno;
	WORD	wFlg;
	DWORD	dwSize;
}APtCfDwnHedFmt;
#pragma pack(pop)

// 181コマンド(CF内ファイルのダウンロード2)
#pragma pack(push,1)
typedef struct _APtCfFileDwnLoadFmt2{
	APtIDComFmt		stCom;
	APtDwnHedFmt	stDwnHedFmt;
	BYTE	date[SENDDMAXLEN-sizeof(APtFileInfoFmt)-sizeof(APtDwnHedFmt)];
} APtCfFileDwnLoadFmt2;
#pragma pack(pop)

// 180,181レスポンス(CF内ファイルのダウンロード1,2)
#pragma pack(push,1)
typedef struct _APtCfFileDwnLoadRspFmt1{
	BYTE	bCmd1;
	BYTE	bCmd2;
	BYTE	bECode_h;
	BYTE	bECode_l;
	BYTE	bUuid[16];
	DWORD	dwDpid;	
	DWORD	dwStatus;		/* ステータス		  */
	WORD	wFileNo;		/* 転送ファイル番号	  */
	WORD	wSno;			/* シリアル番号		  */
	WORD	wflg;			/* フラグ			  */
}APtCfFileDwnLoadRsp1;
#pragma pack(pop)

// 190コマンド(CF内ファイルのアップロード,ファイル属性)
/* 属性要求コマンド	*/
#pragma pack(push,1)
typedef struct _APtCfUpLoadZokuRvFmt{
	APtIDComFmt		stCom;		/* 共通部			*/
	WORD	wFileSum;			/* 転送ファイル総数	*/
	WORD	wFileNo;			/* 転送ファイル番号	*/
	WORD	wSno;				/* シリアル番号		*/
	CHAR	cFileName[128];		/* ファイル名称		*/
	BYTE	bSyubetu;			/* ファイル種別		*/
	BYTE	bdmy;				/* ダミー			*/
} APtCfUpLoadZokuRvFmt;
#pragma pack(pop)

// 191コマンド(CF内ファイルのアップロード,ファイルデータ要求)
/* ファイルデータ要求 */
#pragma pack(push,1)
typedef struct _APTCfUpLoadDataRvFmt{
	APtIDComFmt		stCom;		/* 共通部				*/
	WORD	wFileNo;			/* ファイル番号			*/
	WORD	wSno;				/* シリアル番号			*/
	WORD	wFlg;				/* 1ファイル転送完了フラグ*/
}APtCfUpLoadDataRvFmt;
#pragma pack(pop)

// 190レスポンス(CF内ファイルのアップロード,ファイル属性)
/* ファイル属性応答		*/
#pragma pack(push,1)
typedef struct _APTCfUpLoadZokuSdFmt{
	APtSdComFmt		stCom;		/* レスポンス応答共通部	*/
	WORD	wSno;				/* シリアル番号			*/
	CHAR	cFileName[128];		/* ファイル名称			*/
	DWORD	dwSize;				/* ファイルのサイズ		*/
	BYTE	date[7];			/* ファイルの日付		*/
	BYTE	bSyubetu;			/* ファイル種別			*/
}APtCfUpLoadZokuSdFmt;
#pragma pack(pop)

#pragma pack(push,1)
typedef struct _APCftUpLoadDataHedSdFmt{
	WORD	wFileNo;			/* ファイル番号				*/
	WORD	wSno;				/* シリアル番号				*/
	WORD	wFlg;				/* 1ファイル転送完了フラグ	*/
	DWORD	dwSize;				/* 送信データ長				*/
} APtCfUpLoadDataHedSdFmt;
#pragma pack(pop)

// 191レスポンス(CF内ファイルのアップロード,ファイルデータ要求)
/* ファイルデータ応答	*/
#pragma pack(push,1)
typedef struct _APtCfUpLoadDataSdFmt{
	APtSdComFmt		stCom;			/* レスポンス応答共通部		*/
	APtUpLoadDataHedSdFmt	stUpHedFmt;
	BYTE	date[SENDDMAXLEN-sizeof(APtSdComFmt)-sizeof(APtUpLoadDataHedSdFmt)];
} APtCfUpLoadDataSdFmt;
#pragma pack(pop)

// 200コマンド(CF内ファイルの削除)
#pragma pack(push,1)
typedef struct _APTCfDeleteFileRvFmt{
	APtIDComFmt		stCom;		/* 共通部				*/
	CHAR	cFileName[128];		/* ファイル名称			*/
	BYTE	bSyubetu;			/* ファイル種別			*/
	BYTE	bdmy;				/* ダミー			*/
}APtCfDeleteFileRvFmt;
#pragma pack(pop)

// 200レスポンス(CF内ファイルの削除)
/* ファイルデータ応答	*/
#pragma pack(push,1)
typedef struct _APtCfDeleteFileSdFmt{
	APtSdComFmt		stCom;			/* レスポンス応答共通部		*/
} APtCfDeleteFileSdFmt;
#pragma pack(pop)

// 230コマンド(CF内ディレクトリ操作)
#pragma pack(push,1)
typedef struct _APTCfDirCrlRvFmt{
	APtIDComFmt		stCom;		/* 共通部				*/
	CHAR	cFileName[256];		/* ファイル名称			*/
	BYTE	bSyubetu;			/* ファイル種別			*/
	BYTE	bdmy;				/* ダミー			*/
}APtCfDirCrlRvFmt;
#pragma pack(pop)

// 230レスポンス(CF内ディレクトリ操作)
/* ファイルデータ応答	*/
#pragma pack(push,1)
typedef struct _APtCfDirCrlSdFmt{
	APtSdComFmt		stCom;			/* レスポンス応答共通部		*/
} APtCfDirCrlSdFmt;
#pragma pack(pop)
//↑01/09/03 mogami
/* コメント問い合わせ */

#pragma pack(push,1)
typedef struct _APtNsCommentTypeFrm{
	BYTE	bCmd1;
	BYTE	bCmd2;
/*	BYTE	bECode_h;
	BYTE	bECode_l;	*/
	BYTE	bUuid[16];
	DWORD	dwDpid;				
} APtNsCommentTypeFrm;
#pragma pack(pop)

#pragma pack(push,1)
typedef struct _APtNsCommentOkFrm{
	BYTE	bCmd1;
	BYTE	bCmd2;
	BYTE	bECode_h;
	BYTE	bECode_l;
	BYTE	bUuid[16];
	DWORD	dwDpid;
	DWORD	dwStatus;
	BYTE	bNsComment[128];
} APtNsCommentOkFrm;
#pragma pack(pop)

/* NS内プロジェクトバージョン取得 */
#pragma pack(push,1)
typedef struct _APtNsPrjVerTypeFrm{
	BYTE	bCmd1;
	BYTE	bCmd2;
/*	BYTE	bECode_h;
	BYTE	bECode_l;	*/
	BYTE	bUuid[16];
	DWORD	dwDpid;
} APtNsPrjVerTypeFrm;
#pragma pack(pop)

#pragma pack(push,1)
typedef struct _APtNsPrjVerOkFrm{
	BYTE	bCmd1;
	BYTE	bCmd2;
	BYTE	bECode_h;
	BYTE	bECode_l;
	BYTE	bUuid[16];
	DWORD	dwDpid;
	DWORD	dwStatus;
	WORD	dExist;
	WORD	dVersion;
	WORD	dLang;
	char	bType[18];
} APtNsPrjVerOkFrm;
#pragma pack(pop)

//↓05/04/06 iki
/* 260コマンド(セキュリティ問い合わせ)	*/
#pragma pack(push,1)
typedef struct _APtSecurityFrm{
	APtIDComFmt		stCom;			/* 共通部				*/
} APtSecurityFrm;
#pragma pack(pop)

#pragma pack(push,1)
typedef struct _APtSecurityRspFrm{
	APtSdComFmt		stCom;			/* レスポンス応答共通部						*/
	WORD	dDownPassExist;			/* ダウンロードパスワード存在する/しない	*/
	WORD	dUpPassExist;			/* アップロードパスワード存在する/しない	*/
} APtSecurityRspFrm;
#pragma pack(pop)

/* 270コマンド(パスワード認証)	*/
#pragma pack(push,1)
typedef struct _APtPasswordFrm{
	APtIDComFmt		stCom;			/* 共通部				*/
	CHAR	cPassword[32];			/* パスワードコード		*/
	WORD	dChkType;				/* パスワード種別		*/
} APtPasswordFrm;
#pragma pack(pop)

#pragma pack(push,1)
typedef struct _APtPasswordRspFrm{
	APtSdComFmt		stCom;			/* レスポンス応答共通部		*/
	WORD	dPassword;				/* パスワードOK/NG			*/
} APtPasswordRspFrm;
#pragma pack(pop)

/* 280コマンド(履歴クリア)		*/
#pragma pack(push,1)
typedef struct _APtEventClearFrm{
	APtIDComFmt		stCom;			/* 共通部				*/
} APtEventClearFrm;
#pragma pack(pop)

#pragma pack(push,1)
typedef struct _APtEventClearRspFrm{
	APtSdComFmt		stCom;			/* レスポンス応答共通部		*/
} APtEventClearRspFrm;
#pragma pack(pop)
//↑05/04/06 iki

/* 290コマンド(拡張コマンド)		*/
#pragma pack(push,1)
typedef struct _APtExtFrm{
	APtIDComFmt		stCom;			/* 共通部				*/
	WORD	wParam;					/* 動作パラメータ		*/
	WORD	wSubParam;				/* サブパラメータ		*/
	CHAR	cName[42];				/* パスワードコード		*/
} APtExtFrm;
#pragma pack(pop)

#pragma pack(push,1)
typedef struct _APtExtRspFrm{
	APtSdComFmt		stCom;			/* レスポンス応答共通部		*/
} APtExtRspFrm;
#pragma pack(pop)

/********************************************************************************/
/* 090114 ishihara	:ホスト情報読み出しコマンド追加のため						*/
/* 300コマンド(ホスト情報読み出し)												*/
#pragma pack(push,1)
typedef struct _APtHostRdFrm{
	APtIDComFmt		stCom;			/* 共通部					*/
	WORD	wDetReq;				/* 詳細リクエストコード		*/
	WORD	wRdStart;				/* 読み出し開始要素番号		*/
	WORD	wRdLength;				/* 読み出し要素数			*/
} APtHostRdFrm;
#pragma pack(pop)

#pragma pack(push,1)
typedef struct _APtHostRdRspFrm{
	APtSdComFmt		stCom;			/* レスポンス応答共通部		*/
	WORD			wTotalHosts;	/* 総要素数					*/
	WORD			wRdHosts;		/* 読み出し要素数			*/
	WORD			wEndFlag;		/* 終了フラグ				*/
	WORD			wRdBytes;		/* 読み出しバイト数			*/
	BYTE			args[1024];		/* 読み出しデータ部			*/
} APtHostRdRspFrm;
#pragma pack(pop)
/********************************************************************************/


/* Fins通信共通部デファイン定義	 */
#define	APTFINS_COMID1					0x32
#define	APTFINS_COMID2					0x25

#define	APTFINS_DPH_VERREQ				10		//	識別情報
#define	APTFINS_DPH_INFOREQ				20		//	PT情報の問い合わせ
#define	APTFINS_DPH_SYSINFOREQ			30		//	システムファイルのファイル情報一覧
#define	APTFINS_DPH_CRTLISTREQ			40		//	画面ファイルのファイル情報一覧
#define	APTFINS_DPH_DOWNLOADINFOREQ		50		//	ファイルダウンロード：ファイル属性
#define	APTFINS_DPH_DOWNLOADDATAREQ		51		//						：ファイルデータ
#define	APTFINS_DPH_UPLOADINFOREQ		60		//	ファイルアップロード：ファイル属性
#define	APTFINS_DPH_UPLOADDATAREQ		61		//						：ファイルデータ
#define	APTFINS_DPH_PRJINFOREQ			70		//	本体内プロジェクト情報
#define	APTFINS_DPH_CRTINFOREQ			80		//	画面情報一覧
#define	APTFINS_DPH_APTCRTSIZEREQ		90		//	本体の画面サイズ情報
#define	APTFINS_DPH_APTLANGUINFOREQ		100		//	本体の言語種別情報
#define	APTFINS_DPH_APTDEVCHKREQ		110		//	通信デバイスの可否
#define	APTFINS_DPH_APTCHKSUMREQ		120		//	通信ファイルのチェックサム
#define	APTFINS_DPH_APTCRTFILEDELREQ	130		//	画面ファイルの削除
#define	APTFINS_DPH_RESETREQ			140		//	リセット
#define	APTFINS_DPH_APTNSVERSION		150		//	本体のバージョン問い合わせ
#define	APTFINS_DPH_APTNSTYPE			160		//	機種名称問い合わせ

//↓01/09/03 mogami
#define	APTFINS_DPH_VERREQ_CF			11		//	CF用識別情報
#define	APTFINS_DPH_CFINFOREQ			170		//	CF用ファイル情報一覧
#define	APTFINS_DPH_DOWNLOADINFOREQ_CF	180		//	CF用ファイルダウンロード：ファイル属性
#define	APTFINS_DPH_DOWNLOADDATAREQ_CF	181		//							：ファイルデータ
#define	APTFINS_DPH_UPLOADINFOREQ_CF	190		//	CF用ファイルアップロード：ファイル属性
#define	APTFINS_DPH_UPLOADDATAREQ_CF	191		//							：ファイルデータ
#define	APTFINS_DPH_APTCRTFILEDELREQ_CF	200		//	CF用画面ファイルの削除
#define	APTFINS_DPH_APTCRTFILECPYREQ_CF	210		//	CF用画面ファイルのコピー
#define	APTFINS_DPH_APTCRTFILERENREQ_CF	220		//	CF用画面ファイル名変更
#define	APTFINS_DPH_APTCRTDIRCRLREQ_CF	230		//	CF用ディレクトリ操作
//↑01/09/03 mogami
#define	APTFINS_DPH_APTNSCOMMENT		240		//	コメント問い合わせ
#define	APTFINS_DPH_APTNSPRJVER			250		//	ＮＳ内プロジェクトバージョン問い合わせ

//↓05/04/06 iki
#define	APTFINS_DPH_APTSECURITY			260		//	セキュリティ問い合わせ
#define	APTFINS_DPH_APTPASSWORD			270		//	パスワード認証
#define	APTFINS_DPH_APTEVENTCLEAR		280		//	履歴クリア
//↑05/04/06 iki

//↓[NS V9]
#define	APTFINS_DPH_EXTCOMMAND			290		//	拡張コマンド
//↑[NS V9]
/********************************************************************************/
/* 090114 ishihara	:ホスト情報読み出しコマンド追加のため						*/
#define	APTFINS_DPH_HOSTINFRD			300		//	ホスト情報読み出し
/********************************************************************************/


/* 現在の動作モード	 */
#define	APTMODE_NON						0		/* Nonモード	Non mode					   */
#define	APTMODE_INFOREQ					1		/* APT問合わせ中	APT inquiry in progress				   */
#define	APTMODE_CRTLISTREQ				2		/* 画面ファイルのファイル情報一覧要求中*/
#define	APTMODE_SYSINFOREQ				3		/* システムファイルのファイル一覧要求中*/
#define	APTMODE_DOWNLOADREQ				4		/* ファイルのダウンロード要求中		   */
#define	APTMODE_UPLOADREQ				5		/* ファイルのアップロード要求中		   */
#define	APTMODE_DOWN_NEXTFILE			6		/* 次のファイルの要求待ち			   */
#define	APTMODE_UP_NEXTFILE				7		/* 次のファイルの要求待ち	 Wait for next file request		   */
#define	APTMODE_CRTINFOREQ				8		/* 画面情報一覧要求中	Screen information in one request			   */
#define	APTMODE_CFINFOREQ				9		/* CF内ファイル一覧要求中*/

/* 分割送信関数用 ステータス定義 */
#define		SD_END			0	/* 分割送信終了*/
#define		SD_CONTINUE		1	/* 分割送信中  */
#define		SD_NEXT			2	/* 次ファイル  */
#define		SD_ERR			-1

/* ファイル種別定義 *//*	add:hirakui[APT3]	*/
#define		FTYPE_SYS		1	/*	ｼｽﾃﾑﾌｧｲﾙ	*/
#define		FTYPE_SCRN		2	/*	画面ﾌｧｲﾙ	*/
#define		FTYPE_CF		3	/*	CFﾃﾞｰﾀﾌｧｲﾙ	*/

/*///// 内部定義  */
#pragma pack(push,1)
typedef struct _AptDirInfo{
	WORD	wFileNum;		/*ファイル総数			*/
	WORD	wNo;			/* 現在の送信数			*/
	WORD	wSdFNumMax;		/* 一回の送信ファイルMAX*/
}DIRINFO;
#pragma pack(pop)

/* ダウンロード処理用*/
#pragma pack(push,1)
typedef struct _AptDwnLoadInfo{
	APtFileDwnLoadFmt1	stSave;
	WORD	wNo;			/* 受信完了ファイル数				*/
	WORD	wSdFNumMax;		/* 一回の送信ファイルMAX			*/
	WORD	wSno;			/* 受信時のチェック用シーケンス番号	*/
	DWORD	dwOffsetByte;	/* 受信データ書き込み位置	Receive data write position		*/
	BOOL	fIniFile;		/* INIファイル識別フラグ(1:INIﾌｧｲﾙ)	*/
	FILE	*fp;			/* 一時保存ファイルポインタ			*/
	char	bTempPath[128];	/* 一時保存パス						*/
	char	bSavePath[128];	/* 格納先パス						*/
	size_t	write_size;		/* ファイル書込サイズ				*/
	BYTE	bKind;
}DWNLOADINFO;
#pragma pack(pop)

/* アップロード処理用 */
#pragma pack(push,1)
typedef struct _AptUpLoadInfo{
	APtUpLoadZokuRvFmt	stSave;
	APFILEINFO		stFile;
	BYTE	date[7];		/* ファイルの日付					*/
	BYTE	bSyubetu;		/* ファイル種別						*/
	WORD	wNo;			/* 送信完了ファイル数				*/
	WORD	wSno;			/* 送信時のチェック用シーケンス番号	*/
	WORD	wFdaLen;		/* 一回の最大送信データ長（ファイルデータのみ)*/
	WORD	wBunkatuSuu;	/* １ファイルの分割数				*/
	WORD	wBunkatuCnt;	/* １ファイルの分割送信数（送り終わった数)*/
	DWORD	dwRead_size;	/* １回に読み出すバイト長			*/
	WORD	wReadNum;		/* ファイル読出を行う回数			*/
	WORD	wSendNum;		/* １回の読み出しで送信する回数		*/
	WORD	wSendCnt;		/* １回の読み出しで送信した回数		*/
	BOOL	fIniFile;		/* INIファイル識別フラグ(1:INIﾌｧｲﾙ)	*/
	FILE	*fp;			/* 読出ファイルポインタ				*/
}UPLOADINFO;
#pragma pack(pop)

/* 送信元アドレス情報 */
#pragma pack(push,1)
typedef struct _AptSendPCInfo{
	BYTE	byRcvInfoReq;		/* A-PT問い合わせ情報の要求受信		*/
	BYTE	byNetAddr;			/* 送信元ネットワークアドレス		*/
	BYTE	byNodeAddr;			/* 送信元ネットノードアドレス		*/
	BYTE	byUnitAddr;			/* 送信元ネット号機番号				*/
}SENDPCINFO;
#pragma pack(pop)


/*//// エラー定後	*/
#define	FINS_DATA_HEADERERR		0x0001		/* Fins レスポンスヘッダーの作成エラー	 */
#define	FINS_DATA_IDERR			0x0002
#define	FINS_DATA_UUIDERR		0x0004		/* 未使用？ */

#define	FINS_NEW_ERR			0x0005		/* Fins_new		エラー			*/
#define	FINS_IPIOPEN_ERR		0x0006		/* IPIOpen		エラー			*/
#define	FINS_IPIOPENPRJ_ERR		0x2006		/* IPIOpenPrj	エラー			*/
#define FINS_NEXTFILE_TIMEOUT	0x0008		/* 次ファイル待ち中のタイムアウト */

/* 識別情報のエラー */
#define FINS_VER_SENDERR		0x0110

/* PT問い合わせ情報のエラー*/
#define	FINS_INFO_GETERR		0x03A1		/* PT問い合わせ情報取得エラー*/
#define	FINS_INFO_NETERR		0x2605		/* 異送信元エラー			*/
#define FINS_INFO_SENDERR		0x0210

/* システム／画面ファイル情報一覧のエラー */
#define FINS_DIRLIST_CRTERR		0x03A4		/* 画面ファイル情報作成エラー */
#define FINS_DIRLIST_SYSERR		0x03A5		/* システムファイル情報作成エラー */
#define FINS_DIRLIST_IDERR		0x0303		/* 他コマンド要求中 */
#define FINS_DIRLIST_TIMEOUT	0x0304		/* 受信タイムアウト */
#define FINS_DIRLIST_SENDERR	0x0310		/* 送信エラー */

/* ダウンロード時のエラー	*/
#define	FINS_DWNLOAD_SNNOERR	0x110C		/* ダウンロードシーケンス シーケンス番号エラー	 */
#define	FINS_DWNLOAD_FNOERR		0x110C		/* ダウンロードシーケンス ファイル番号エラー	 */
#define	FINS_DWNLOAD_TIMEOUT	0x0503		/* ダウンロードシーケンス中のタイムアウトエラー	 */
#define	FINS_DWNLOAD_MALLOC		0x03A5		/* ダウンロードアロケーションエラー				 */
#define	FINS_DWNLOAD_FILECRTERR	0x03A6		/* ダウンロードファイル作成エラー				 */
#define	FINS_DWNLOAD_FILEDATEERR	0x03A7	/* ダウンロードファイル日付設定エラー			 */
#define	FINS_DWNLOAD_FILENAMEERR	0x03AB	/* ダウンロードファイル名エラー					 */
#define	FINS_DWNLOAD_FILEDELERR	0x2108		/* ダウンロードファイル削除エラー				 */
#define	FINS_DWNLOAD_DISKFULL	0x2103		/* ダウンロード容量不足							 */
#define	FINS_DWNLOAD_WRTERR		0x2102		/* ダウンロードファイル書込エラー				 */
#define	FINS_DWNLOAD_SENDERR	0x0510		/* 送信エラー									 */
#define	FINS_DWNLOAD_SIZEERR	0x03A9		/* ファイルサイズエラー */
/* アップロード時のエラー  */
#define	FINS_UPLOAD_SNNOERR		0x110C		/* アップロードシーケンス シーケンス番号エラー	*/
#define	FINS_UPLOAD_FNOERR		0x110C		/* アップロードシーケンス ファイル番号エラー	*/
#define	FINS_UPLOAD_TIMEOUT		0x0603		/* アップロードシーケンス中のタイムアウトエラー	*/
#define	FINS_UPLOAD_MALLOC		0x03A5		/* アップロードアロケーションエラー				*/
#define	FINS_UPLOAD_FILEGETERR	0x03A6		/* アップロード情報獲得エラー					*/
#define	FINS_UPLOAD_SENDERR		0x0610		/* 送信エラー									*/

/* 本体内プロジェクト情報のエラー */
#define FINS_PRJ_GETERR			0x03A3		/* 画面タイトル取得エラー */
#define FINS_PRJ_SENDERR		0x0710		/* 送信エラー */

/* 画面情報一覧のエラー */
#define FINS_CRTINFO_MODEERR	0x0801		/* 他モードエラー */
#define FINS_CRTINFO_IDERR		0x0802		/* 他コマンド要求中 */
#define FINS_CRTINFO_SENDERR	0x0810		/* 送信エラー */

/* 画面サイズ情報のエラー */
#define FINS_CRTSIZE_GETERR		0x0301		/* 画面サイズ取得エラー */
#define FINS_CRTSIZE_SENDERR	0x0910		/* 送信エラー */

/* 言語識別情報のエラー */
#define FINS_LANGUAGE_SENDERR	0x1010		/* 送信エラー */

/* 通信デバイス可否のエラー */
#define FINS_COMDEV_SENDERR		0x1110		/* 送信エラー  */

/* 送信ファイルチェックサムのエラー */
#define FINS_CHKSUM_SENDERR		0x1210		/* 送信エラー  */

/* 画面ファイル全削除のエラー */
#define FINS_CRTDEL_DELERR		0x2108		/* 削除処理エラー  */
#define FINS_CRTDEL_SENDERR		0x1310		/* 送信エラー  */

/* バージョンテキストエラー */
#define FINS_VERSIONTXT_GETERR	0x0302		/* 言語情報取得エラー */

/* CF未装着 */
#define FINS_NOCF	  			0x03AC		/* CF未装着					*/
#define FINS_CF_DELERR			0x2108		/* CFﾌｧｲﾙ削除処理エラー		*/
#define FINS_CF_DIRMAKERR		0x210C		/* CFﾃﾞｨﾚｸﾄﾘ作成処理エラー  */
#define FINS_CF_DIRDELERR		0x210D		/* CFﾃﾞｨﾚｸﾄﾘ削除処理エラー  */
#define FINS_CF_DIRFILEXT		0x210E		/* CFﾃﾞｨﾚｸﾄﾘ削除ﾌｧｲﾙ存在	*/
#define	FINS_CF_DIRNOEXST		0x210F		/* 指定ｶﾚﾝﾄﾃﾞｨﾚｸﾄﾘ無し		*/


/********************************************************************************/
/* 090114 ishihara	:ホスト情報読み出しコマンド追加のため						*/
/* ホスト一覧読み出しエラー定義 */
#define FINS_NONERR_SUCCESS		0x0000		/* 正常終了                       */
#define FINS_SERVICE_NOTEXE		0x0402		/* サポートなしのため実行できない */

#define STATUS_RES_SUCCESS		0x0000		/* ステータス:正常                */
#define STATUS_RES_ERROR		0x0001		/* ステータス:異常                */
/********************************************************************************/




/* ファイルの時刻（BCD）*/
#pragma pack(push,1)
typedef struct FTime{
	BYTE	bYear[2];
	BYTE	bMth;
	BYTE	bDay;
	BYTE	bHr;
	BYTE	bMnt;
	BYTE	bSec;
	BYTE	bDmy;
} F_BCD_TIME;
#pragma pack(pop)
