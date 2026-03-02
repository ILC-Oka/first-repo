#define APP_NAME_LEN 32						///<	アプリケーション名長
#define WINDOW_TITLE_LEN 64					///<	タイトル名長
#define PROJECT_NAME 260					///<	プロジェクト名長
#define STRING_MAX 260						///<	ロード文字列長
#define MAX_PAGE_HIST 33					///<	ページヒストリ最大  2000.2.10 +1

#define MAX_MESSAGE_COM 156672				///<	メッセージ通信バッファサイズ（sizeof(ENT_MON_HOST)*点数）
											///< [NSV6]61440→156672に拡張
#define PANEL_NAME TEXT("PANEL%d")			///<	VLINKS接続名

#define MAX_CHILDWIN	32					///< Popup windowの最大数
#define MAX_POPUP_CNT	3					///< 00.10.16 K.Konomi ユーザポップアップ画面の最大同時オープン数
#define MAX_SHEET_NO 32						///< シート最大枚数32枚(Ver660時点での最大数)

/* ﾒﾓﾘ管理情報 */
#define IMG_MEM_COLOR		0x8000			///< MemColor:画像情報保持領域
#define LOG_MEM_COLOR		0x8001			///< MemColor:データログ情報保持領域
#define IMG_SHADE_ID		0x8000			///< MemShade:画像情報用

#define HOST_ID_LEN 20						///<	ホストIDサイズ
#define MAX_CMID 16							///<	CM IDの最大数(1～MAX_CMID)

//	VLINKS通信エラーの場所
#define PLACE_OPEN    1000				///<	オープン時
#define PLACE_START   1010				///<	共有メモリ点数読み出し時
#define PLACE_RSBSWCB 1100				///<	SB・SW・CB読み出し時
#define PLACE_RCW     1110				///<	CW読み出し時
#define PLACE_WSB     1120				///<	SB書込み時
#define PLACE_WSW     1130				///<	SW書込み時
#define PLACE_WCB     1140				///<	CB書込み時
#define PLACE_WCW     1150				///<	CW書込み時
#define PLACE_CNCT_SEND   1200			///<	CM接続メッセージ送信時
#define PLACE_DCNCT_SEND  1210			///<	CM接続解除メッセージ送信時
#define PLACE_READ_SEND   1220			///<	読み出しメッセージ送信時
#define PLACE_WRITE_SEND  1230			///<	書込みしメッセージ送信時
#define PLACE_MON_SEND    1240			///<	登録メッセージ送信時
#define PLACE_DMON_SEND   1250			///<	登録解除メッセージ送信時
#define PLACE_START_SEND  1260			///<	モニタ開始メッセージ送信時
#define PLACE_STOP_SEND   1270			///<	モニタ停止メッセージ送信時
#define PLACE_CNCT_RECV1  1300			///<	CM接続メッセージ受信時
#define PLACE_CNCT_RECV2  1301			///<	CM接続メッセージ受信時内容
#define PLACE_DCNCT_RECV1 1310			///<	CM接続解除メッセージ受信時
#define PLACE_DCNCT_RECV2 1311			///<	CM接続解除メッセージ受信時内容
#define PLACE_READ_RECV1  1320			///<	読み出しメッセージ受信時
#define PLACE_READ_RECV2  1321			///<	読み出しメッセージ受信時内容

#define PLACE_MEM_RECV    1322			///<	ReadCmem要求時受信内容取得
#define PLACE_FINS_RECV   1323			///<	Finsﾏｸﾛ要求時受信内容取得

#define PLACE_WRITE_RECV1 1330			///<	書込みメッセージ受信時
#define PLACE_WRITE_RECV2 1331			///<	書込みメッセージ受信時内容
#define PLACE_MON_RECV1   1340			///<	登録メッセージ受信時
#define PLACE_MON_RECV2   1341			///<	登録メッセージ受信時内容
#define PLACE_DMON_RECV1  1350			///<	登録解除メッセージ受信時
#define PLACE_DMON_RECV2  1351			///<	登録解除メッセージ受信時内容
#define PLACE_START_RECV1 1360			///<	モニタ開始メッセージ受信時
#define PLACE_START_RECV2 1361			///<	モニタ開始メッセージ受信時内容
#define PLACE_STOP_RECV1  1370			///<	モニタ停止メッセージ受信時
#define PLACE_STOP_RECV2  1371			///<	モニタ停止メッセージ受信時内容

//	メモリ不足時発生箇所
#define PLACE_WINDOW_GLOBAL 2000		///<	ウィンドウ用メモリ確保時
#define PLACE_COMV          2100		///<	通信データ値保管メモリ確保時
#define PLACE_VLINKS_BUF    2110		///<	共有メモリ読み出しバッファ確保時
#define PLACE_DISP_ACT      2200		///<	描画用メモリ確保時
#define PLACE_USRDLL_BUF    2300		///<	ユーザDLL情報用メモリ確保時
#define PLACE_USRACT_BUF    2310		///<	ユーザ部品情報用メモリ確保時
#define PLACE_PAGELIST_BUF  2400		///<	ページリストメモリ確保時

//	ユーザDLL原因箇所
#define PLACE_DLLIFO_ERR      3000		///<	DLLIFO取得関数エラー
#define PLACE_DLLIFO_TYPEERR  3001		///<	DLLIFO種類エラー
#define PLACE_DLLIFO_OVERERR  3002		///<	部品数がオーバーエラー
#define PLACE_GETPATS_NOFUNC  3010		///<	部品取得関数なし
#define PLACE_GETPATS_ERR     3011		///<	部品取得関数エラー

// 00/10/20 add (S) : プロジェクトロード時エラー原因箇所
#ifdef _LINUX
#define PLACE_PROJECT_ERR 	4000		///<	プロジェクトファイルロード時
#define PLACE_PAGE_ERR      4100		///<	画面ファイルロード時
#define PLACE_HOST_ERR      4200		///<	ホスト設定ファイルロード時
#define PLACE_NSJ_ERR		4300		///<	NSJプロジェクト不整合
#endif
// 00/10/20 add (E)



#define TRENDDLL TEXT("TrendRun.Dll")	///<  Trend DLL
#define TRENDINIT "TrendInit"			///<  Trend Init実行関数
#define TRENDQUIT "TrendQuit"			///<  Trend Quit実行関数
#define TRENDSET "TrendSetAddress"		///<  Trend Set実行関数
#define TRENDCHECK "TrendCheck"			///<  Trend Check実行関数
#define TRENDACCESS "TrendDataAccess"	///<  Trend data access実行関数


#define OPELOGINIT "OpelogInit"			///<  [NSV720](Trend)Opelog Init実行関数
#define OPELOGSET "OpelogSetAddress"	///<  [NSV720](Trend)Opelog Set実行関数
#define OPELOGCHECK "OpelogCheck"		///<  [NSV720](Trend)Opelog Check実行関数
#define OPELOGQUIT "OpelogQuit"			///<  [NSV720](Trend)Opelog Quit実行関数


// PARTSDLL
#define IPPINEWPARTS		"IPPINewParts"
#define IPPIDELETEPARTS		"IPPIDeleteParts"
#define IPPIONCOMMAND		"IPPIOnCommand"
#define IPPIONREFRESH		"IPPIOnRefresh"
#define IPPIONEVENT			"IPPIOnEvent"

#define EXTSYSMENU_COUT		(300)			// 拡張ｼｽﾃﾑ画面300枚:4400～4699
#define PAGE_EXTSYSMENU_MIN	(4400)
#define PAGE_EXTSYSMENU_MAX	(PAGE_EXTSYSMENU_MIN+EXTSYSMENU_COUT-1)


/*****************************************************************************/
// RUN / 転送プログラム間 同期用
/*****************************************************************************/

#define IDOL_RUN_FLAG		1		///< 起動中画面表示中フラグ
#define ERR_RUN_FLAG		2		///< エラーダイアログ表示中フラグ
#define SYS_RUN_FLAG		3		///< システムメニュー表示中フラグ
#define TEN_RUN_FLAG		4		///< 転送中画面表示中フラグ
#define RUN_RUN_FLAG		0		///< 通常画面表示中フラグ
#define MAC_ERR_RUN_FLAG	0x80	///< 00/11/10 マクロエラーダイアログ表示中フラグ
#define MAC_RUN_FLAG	    0x40	///< 2001/01/10 マクロ実行中フラグ

#define NO_TENSO_FLAG 		0		///< 転送未実施時
#define DOWNLOAD_FLAG 		1		///< ダウンロード時
#define UPLOAD_FLAG 		2		///< アップロード時
#define TENSO_IDOL_FLAG 	3		///< アイドリング時（準備中）
#define TENSO_FINISH_FLAG 	4		///< 転送完了時
#define APT_RESET_FLAG 		5		///< 再起動


/*****************************************************************************/
// $L格納情報用
/*****************************************************************************/
/*
	(0:ｱﾗｰﾑ、1:操作、2:ﾏｸﾛｴﾗｰ、3:ﾃﾞｰﾀﾛｸﾞ、4:ﾃﾞﾊﾞｲｽﾓﾆﾀ, 5:ﾋﾞﾃﾞｵ情報, 6:折れ線ｸﾞﾗﾌ)
*/
#define		LALARM_LOG_NO		0
#define		LOPRE_LOG_NO		1
#define		LERROR_LOG_NO		2
#define		LDATA_LOG_NO		3
#define		LDEVMON_NO			4
#define		LVIDEO_INFO_NO		5
#define		LLGRAPH_LOG_NO		6

#define		MAKE_DATAMOD_ERROR		101			// [NSV6.02]ﾃﾞｰﾀﾓｼﾞｭｰﾙ作成ｴﾗｰ


///////////////////////////////////////////////

typedef void*(__stdcall *IPPINEWPARTSPROC)(void*);
#ifndef _LINUX
typedef void*(__stdcall *IPPIDELETEPARTSPROC)(void*);	///< Bugfix
#else //_LINUX
typedef void(__stdcall *IPPIDELETEPARTSPROC)(void*);
#endif //_LINUX
typedef BOOL(__stdcall *IPPIONCOMMANDPROC)(void*,int,void*,void*);
typedef BOOL(__stdcall *IPPIONREFRESHPROC)(void*,int,void*,void*);
typedef BOOL(__stdcall *IPPIONEVENTPROC)(void*,int,void*,void*);

//	仮想キーボード関数呼び出し型
typedef ULONG(__stdcall *VIRTUALKEYPROC)(HWND,HINSTANCE,WORD, RECT*);
typedef ULONG(__stdcall *VIRTUALTKEYPROC)(HWND,HINSTANCE,WORD, RECT*, _TCHAR *pszMin, _TCHAR *pszMax,_TCHAR *pszVal,void *pPara);

typedef void(__stdcall *ESMMNGINITPROC)(HWND, HINSTANCE, void* );
typedef void(__stdcall *ESMMNGPROC)(HWND, HINSTANCE, void* );
typedef void(__stdcall *ESMMNGQUITPROC)();

typedef int(__stdcall *OEMHALPADONEVENTPROC)(void);
typedef int(__stdcall *OEMHALGETRESUMESTATEPROC)(void);
typedef int(__stdcall *OEMHALRESETRESUMESTATEPROC)(void);

//  マクロ実行関数呼び出し
typedef int(__stdcall *MACRORUNPROC)(void*,int,void*,int,void *);

////////////////////////////////////////////////////////////////////////////////////
//  アラーム関数呼び出し
typedef void*(__stdcall *ALARMINITPROC)(void*,WORD,int *,int *,short);
typedef void(__stdcall *ALARMQUITPROC)(void*);
#ifdef FILETIME_VERSION
typedef void(__stdcall *ALARMCHECKPROC)(void*,FILETIME *,WORD,short);
#else
typedef void(__stdcall *ALARMCHECKPROC)(void*,time_t *,WORD,short);
#endif
typedef int(__stdcall *ALARMSAVEPROC)(void*,short nType);
typedef void(__stdcall *ALARMSETPROC)(void*,short,short);
typedef int(__stdcall *ALARMMSGPROC)(void*,WORD,WORD,TCHAR*);
typedef void(__stdcall *ALARMCLEARPROC)(void*,short);

////////////////////////////////////////////////////////////////////////////////////
//  トレンド関数呼び出し
typedef void*(__stdcall *TRENDINITPROC)(void*,int *,int);
typedef void(__stdcall *TRENDQUITPROC)(void*);

#ifdef FILETIME_VERSION
typedef void(__stdcall *TRENDCHECKPROC)(void*,FILETIME *);
#else
typedef void(__stdcall *TRENDCHECKPROC)(void*,TIMESTAMP *, int);
#endif

typedef void(__stdcall *TRENDSETPROC)(void*,short);
typedef int(__stdcall *TRENDACCESSPROC)(void*,short,short);

//  データブロック関数呼び出し
typedef void*(__stdcall *DBLOCKINITPROC)(void*,int *);
typedef void(__stdcall *DBLOCKQUITPROC)(void*);
typedef void(__stdcall *DBLOCKCHECKPROC)(void*);
typedef void(__stdcall *DBLOCKSETPROC)(void*,short);
typedef int(__stdcall *DBLOCKACCESSPROC)(void*,short,short);

//  折れ線グラフグループ関数呼び出し[NSV640]
typedef BOOL(__stdcall *LGRAPHCMDPROC)(void*,short,void*,void*);

////////////////////////////////////////////////////////////////////////////////////
//  [NSV720]操作ログ関数呼び出し 2008.2.18
typedef void*(__stdcall *OPELOGINITPROC)(void*,int *,int);
typedef void(__stdcall *OPELOGCHECKPROC)(void*);
typedef void(__stdcall *OPELOGSETPROC)(void*,short);
typedef void(__stdcall *OPELOGQUITPROC)(void*);

////////////////////////////////////////////////////////////////////////////////////
//  [NSV850]NEXトラブルシュータ異常監視用関数呼び出し 2010.10.17
typedef void*(__stdcall *NEXTSINITPROC)(void*,int *,int);
typedef void(__stdcall *NEXTSCHECKPROC)(void*);
typedef void(__stdcall *NEXTSSETPROC)(void*,short);
typedef void(__stdcall *NEXTSQUITPROC)(void*);

#ifdef	_LINUX
#ifndef	_TIMESTAMP
#define	_TIMESTAMP
/// OS-9でFILETIMEの変わりに使用する
typedef struct tagTIMESTAMP {
	time_t		time;		///< ｸﾞﾘﾆｯｼﾞ標準時1970年1月1日からの秒数
	u_int32		tick;		///< ﾃｨｯｸ値
} TIMESTAMP;
#endif//_TIMESTAMP
#endif//_LINUX


///	登録モニタ用構造体
typedef struct _ENT_MON_HOST{
	char szHost[HOST_ID_LEN];			///<	ホストID
	short nLen;							///<	データ長(2=short 4=long)
	short nPopupAttr;					///<	Popup画面属性(0:ﾍﾞｰｽ/1:ﾎﾟｯﾌﾟｱｯﾌﾟ)
} ENT_MON_HOST, *PENT_MON_HOST;


///	モニタデータ構造体
typedef union _DATA10{
	char			cData;				///<  char型
	BYTE			bData;				///<  byte(unsigned char)型
	short			sData;				///<  short型
	WORD			wData;				///<  WORD(unsigned short)型
	long			lData;				///<  long型
	unsigned long	ulData;				///<  unsigned long型
	float			fData;				///<  float型
	LONGLONG		llData;				///<  long long型
	ULONGLONG		ullData;			///<  unsigned long long型
	double			dData;				///<  double型
} DATA10;

/// モニタ用データ構造体
typedef struct _RECV_MON{
	unsigned short nType : 6;			///<	数値タイプ
	unsigned short nValid : 1;			///<	受信済み
	unsigned short nXmit : 1;			///<	書き込み要求
	unsigned short nSend: 1;			///<	書き込み送信済み
	unsigned short nSetReady : 1;		///<	[NSV6]送受信ﾃﾞｰﾀ同期用ﾌﾗｸﾞ
	unsigned short nLow : 1;			///<	[NSV700E] 2ワードアドレス 下位ワードを参照。
	unsigned short nHigh : 1;			///<	[NSV700E] 2ワードアドレス 上位ワードを参照。
	unsigned short xxx : 4;				///<	予約
	PADDRESS_NUM paddressV;				///<	書込み用デバイスアドレス
    DATA10 dataRx;						///<	読みだしデータ
    DATA10 dataTx;						///<	書き込みデータ
} RECV_MON, *PRECV_MON;


///	INTAPANEL情報構造体(VLINKS接続用)
typedef struct _PANEL_INFO{
	char xxx[512];
}PANEL_INFO, *PPANEL_INFO;


///	日付・時刻入力ダイアログ用構造体
typedef struct _PANEL_DATETIME{
	WORD wDate;							///<	0:時刻 1:日付
	RECT rErea;							///<	ターゲット矩形
	SYSTEMTIME stInput;					///<	入力時刻
}PANEL_DATETIME, *PPANEL_DATETIME;


///	ログイン情報用データ構造体[NSV660]
typedef struct _PANEL_LOGIN_DATA{
	short	nLoginOption;				///< ﾛｸﾞｲﾝ設定有無（0:なし/1:あり）
	short	nLogoutTime;				///< ﾀｲﾑｱｳﾄ時間（0-60分）
	short	nLogoutChangeScreen;		///< ﾛｸﾞｱｳﾄ時画面切替有無（0：なし/1:あり）
	short	nLogoutChangeScreenNo;		///< ﾛｸﾞｱｳﾄ時画面切替番号(0-3999)
	short	nLoginLevel;				///< ﾛｸﾞｲﾝﾚﾍﾞﾙ(0-5)
#ifdef	_LINUX
	TIMESTAMP tsLastEvent;				///< 最後に操作した時刻
#else //_LINUX
	FILETIME ftLastEvent;				///< 最後に操作した時刻
#endif//_LINUX
}PANEL_LOGIN_DATA, *PPANEL_LOGIN_DATA;

///	画面選択ダイアログ用
typedef struct _PANEL_COMMENTLIST{
	_TCHAR szPageList[PAGE_COMMENT_SIZE+10];
}PANEL_COMMENTLIST, *PPANEL_COMMENTLIST;

typedef struct _PANEL_PASGESEL_DATA{
	PPANEL_COMMENTLIST ppcList;				///<	ページリスト文字列
	WORD wSelPage;							///<	選択ページ
}PANEL_PASGESEL_DATA, *PPANEL_PASGESEL_DATA;


///	パスワード入力ダイアログ用データ構造体
typedef struct _PANEL_PASSWORD_DATA{
	_TCHAR *pszPassword;					//	チェックするパスワード
	void* pprwGlobal;						//	パスワードダイアログのPPANEL_RUN_WINDOW構造体ポインタ
	WORD wInputNum;							//	パスワード入力失敗回数
	WORD wLevel;							//  判定対象のパスワードレベル
	RECT rErea;								//	当該部品エリア
}PANEL_PASSWORD_DATA, *PPANEL_PASSWORD_DATA;


///	メッセージ通信用データ構造体
typedef struct _PANEL_VLK_MSG{
	BYTE bConnectCM[MAX_NETPC][MAX_CMID];	///<	CM接続状態
	ULONG ulSequence[MAX_NETPC][MAX_CMID];	///<	CM通信シーケンシャル
	WORD wLocal[MAX_NETPC][MAX_CMID];		///<	登録用ローカルデバイス個数
	PRECV_MON prmVal[MAX_NETPC][MAX_CMID];	///<	受信データ値保管
	char acRxTxCM[MAX_MESSAGE_COM];			///<	通信バッファ
	ULONG ulRcvSize[MAX_NETPC][MAX_CMID];	///<	受信サイズ
	HANDLE hRxTxCM;							///<	通信バッファ使用排他
	HANDLE hVal;							///<	受信データ保管バッファ使用排他
#ifdef	_LINUX
	TIMESTAMP tsLastSend;					///<	メッセージ送信時間
#else //_LINUX
	FILETIME ftLastSend;					///<	メッセージ送信時間
#endif//_LINUX
}PANEL_VLK_MSG, *PPANEL_VLK_MSG;


///	DLL内部品情報構造体
typedef struct _PANEL_DLL_ACTINFO{
	_TCHAR szActName[DLLPARTS_NAME_MAX+1];	///<	部品名
	unsigned short nProcInit:1;				///<	1:初期化関数初期化済
	unsigned short nProcQuit:1;				///<	1:終了関数実施済
	unsigned short xxx:14;					///<	予約
	
	XXXINITPROC procInit;					///<	初期化関数ポインタ
	XXXQUITPROC procQuit;					///<	終了関数ポインタ
	XXXREFLESHPROC procReflesh;				///<	描画関数ポインタ
	XXXONEVENTPROC procOnEvent;				///<	onイベント関数ポインタ
	XXXOFFEVENTPROC procOffEvent;			///<	offイベント関数ポインタ
	XXXFLICKERONPROC procFlickerOn;			///<	フリッカon関数ポインタ
	XXXFLICKEROFFPROC procFlickerOff;		///<	フリッカoff関数ポインタ
	XXXCONFIRMPROC procConfirm;				///<	確認関数ポインタ
	XXXLISTBARPROC procListBar;				///<	リストバー表示関数ポインタ
	XXXNEXTCELLPROC procNextCell;			///<	次セル選択関数ポインタ
	XXXTIMERPROC procTimer;					///<	タイマ択関数ポインタ
	XXXENTRYPROC procEntry;					///<	ローカルデバイス登録関数ポインタ
	XXXDEFAULTPROC procDefault;				///<	ローカルデバイス登録関数ポインタ
	XXXSETDATAPROC procSetData;				///<	ローカルデバイス登録関数ポインタ
	XXXREFLESHBACKPROC procRefleshBack;		///<	描画関数ポインタ
	DWORD dwDataSize;						///<	データサイズ
}PANEL_DLL_ACTINFO, *PPANEL_DLL_ACTINFO;


///	DLL情報構造体
typedef struct _PANEL_DLL_INFO{
	_TCHAR szFile[DLL_NAME_MAX+1];				///<	DLLファイル名
	HINSTANCE hInstanceDll;						///<	インスタンスハンドル
	GETDLLINFOPROC procGetDllInfoproc;			///<	DLL情報取得関数
	GETPARTSINFOPROC procGetPartsInfo;			///<	DLL内部品名取得関数
	POSTQUERYFUNCPROC procPostQueryFunc;		///<	部品アドレス取得関数
	ULONG ulActNum;								///<	部品数
	PPANEL_DLL_ACTINFO ppdaAction;				///<	部品情報への構造体
}PANEL_DLL_INFO, *PPANEL_DLL_INFO;	


typedef struct _PANEL_PARTSDLL_INFO{
	_TCHAR szFile[DLL_NAME_MAX+1];				///<	DLLファイル名
	HINSTANCE hInstanceDll;						///<	インスタンスハンドル
	_TCHAR szIDString[MAX_PARTSDLL_NAME+1];		///<	DLL識別子
	IPPINEWPARTSPROC procIppiNewParts;
	IPPIDELETEPARTSPROC procIppiDeleteParts;
	IPPIONCOMMANDPROC procIppiOnCommand;
	IPPIONREFRESHPROC procIppiOnRefresh;
	IPPIONEVENTPROC procIppiOnEvent;
}PANEL_PARTSDLL_INFO, *PPANEL_PARTSDLL_INFO;


typedef struct _PANEL_PARTS_INFO{
	WORD wID;
    unsigned short wGroupIndex:8;               ///<  ラジオグループ番号
    unsigned short zzz        :8;               ///<  予約(0固定)
    WORD wFlickerIndex;                         ///<  フリッカ番号
    unsigned short nPassword:5;                 ///<  パスワード番号
    unsigned short nSelected:1;                 ///<  1:選択中
    unsigned short nCursor:1;                   ///<  1:カーソル表示中(ラン)
    unsigned short nInput:1;                    ///<  1:入力中(ラン)
    unsigned short nChanged:1;                  ///<  1:変化フラグ(ラン)
    unsigned short nDisped:1;                   ///<  1:表示中(ラン)
    unsigned short nBlink:1;                    ///<  1:フリッカON
    unsigned short nTabled:1;                   ///<  1:表内部部品
    unsigned short nChangedBlink:1;             ///<  1:フリッカ変化(ラン)
    unsigned short nChangedBar:1;               ///<  1:リストバー変化(ラン)
}PANEL_PARTS_INFO, *PPANEL_PARTS_INFO;


typedef struct _PANEL_RSTFONT{
	HINSTANCE hInstanceDll;						///<	インスタンスハンドル
#ifdef _LINUX
	BOOL (__stdcall *IOEM_GetRasterFontName)(int i, LPSTR *pszFontName);
	BOOL (__stdcall *IOEM_GetRasterFontSize)(int i, LPSTR *pszFontName, int& XSize, int& YSize);
	BOOL (__stdcall *IOEM_GetRasterFontPatternSize)(LPSTR *pszFontName, int XSize, int YSize, long * plBufSize);
	BOOL (__stdcall *IOEM_GetRasterFontPattern)(LPSTR *pszFontName, int XSize, int YSize, WORD c, BOOL bSmooth,	void *p, int& nXPoint, int& nYPoint);
#else
	BOOL (_stdcall *IOEM_GetRasterFontName)(int i, LPSTR *pszFontName);
	BOOL (_stdcall *IOEM_GetRasterFontSize)(int i, LPSTR *pszFontName, int& XSize, int& YSize);
	BOOL (_stdcall *IOEM_GetRasterFontPatternSize)(LPSTR *pszFontName, int XSize, int YSize, long * plBufSize);
	BOOL (_stdcall *IOEM_GetRasterFontPattern)(LPSTR *pszFontName, int XSize, int YSize, WORD c, BOOL bSmooth,	void *p, int& nXPoint, int& nYPoint);
#endif /*OS9000*/
}PANEL_RSTFONT;
#define RSTFONT TEXT("o_rstfnt.dll")


/*KIMURA 2001/12/19 ベクトルデータをメモリ上に保持する start */
#define VECTNAMEMAX 43
#define VECTMAX 100
#define VECTMAXALLSIZE (100*1024)
#define VECTMAXONESIZE (20*1024)
/// VECファイル情報
typedef struct _VECTTABLE_FACTOR {
	char filenames[VECTNAMEMAX+1];	///<ファイル名
	int filesize;					///<ファイルサイズ
	rect rBounds;					///<VECデータの外接矩形
	disp_item *pdata;				///<VECデータへのポインタ
} VECTTABLE_FACTOR;

/// VECファイルテーブル
typedef struct _VECTTABLE {
	VECTTABLE_FACTOR vecdata[VECTMAX];	///<データ
	int allsize;					///<全ファイルサイズ
	int addidx;						///<追加用インデックス 0～99
	int delidx;						///<削除用インデックス 0～99
	int numentry;					///<登録数 0-100
} VECTTABLE;
/*KIMURA 2001/12/19 ベクトルデータをメモリ上に保持する end */


/// [NSV6]定期マクロ登録用リスト
typedef struct _CYCLIC_LIST {
	int	nWinID;						///< 定期マクロ部品のウィンドウID
	int	nCycleExecute;				///< =1 周期、=2 1ｼｮｯﾄ
	PPANEL_DATA ppdMacroData;		///< 定期マクロ部品のポインタ
} CYCLIC_LIST,*PCYCLIC_LIST;


typedef struct _CM_LD_INFO{
	int nPC;
	int nCM;
	PRECV_MON prmVal;
	ULONG *pulCount;
	ULONG *pulSize;
	PENT_MON_HOST pemhLocal;
}CM_LD_INFO,*PCM_LD_INFO;


#ifdef	_LINUX
#define DllImport
#define DllExport
#else //_LINUX
#define DllImport    __declspec( dllimport )
#define DllExport    __declspec( dllexport )
#endif //_LINUX
