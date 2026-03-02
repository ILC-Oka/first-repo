#ifdef _WIN32_WCE
#define _TCHAR TCHAR
#endif

#pragma pack(2)

//  ==== ボタン動作 ====
#define SPBUTTON_ACTION_PAGE        0           //  ページ換え(固定/間接)
#define SPBUTTON_ACTION_PANELEND    1           //  PANEL終了 
#define SPBUTTON_ACTION_SYSEND      2           //  システム終了 
#define SPBUTTON_ACTION_PREV        3           //  操作画面戻す 
#define SPBUTTON_ACTION_NEXT        4           //  操作画面進める 
#define SPBUTTON_ACTION_PAGE_LIST	5			//	ページ換え(ポップアップ)
#define SPBUTTON_ACTION_HCOPY		6			//	ハードコピー
// 1999/09/28 Add by Y.Tsuji
#define SPBUTTON_ACTION_KEYBUTTON	7			//	キーボタン
#define SPBUTTON_ACTION_DATATRANS	8			//	データ転送
#define SPBUTTON_ACTION_POPUP		9			//	ポップアップ画面制御
#define SPBUTTON_ACTION_SYSMENU		10			//	システムメニュー
#define SPBUTTON_ACTION_BUZZER		11			//	ブザー停止
#define SPBUTTON_ACTION_NOP			12			//	無処理
// 1999/09/28 End;

// ビデオ部品制御 2001.07.27
#define SPBUTTON_ACTION_VIDEO_CAPTURE	13		//	[ビデオ表示] - キャプチャ
#define SPBUTTON_ACTION_VIDEO_CONTROL	14		//	[ビデオ表示] - 画質調整
#define SPBUTTON_ACTION_VIDEO_OUTPUT	15		//	[ビデオ表示] - 視覚ｾﾝｻｰｺﾝｿｰﾙ出力



// NSV62:データブロック操作
// (nAction2用設定値)
#define SPBUTTON_ACTION_DBLK_DIRECT		1		//	[ﾃﾞｰﾀﾌﾞﾛｯｸ操作] - CSV-PLC
#define SPBUTTON_ACTION_DBLK_INDIRECT	2		//	[ﾃﾞｰﾀﾌﾞﾛｯｸ操作] - CSV-PT-PLC
#define SPBUTTON_ACTION_DBLK_COMMENT	3		//	[ﾃﾞｰﾀﾌﾞﾛｯｸ操作] - ｺﾒﾝﾄ読出し
// [NSV660] セキュリティ機能対応
#define SPBUTTON_ACTION_LOGOUT			4		//	[ﾛｸﾞｱｳﾄ操作]

// (RUN実行用設定値)
#define SPBUTTON_ACTION_DBLK_DIRECT_RUN		16	//	[ﾃﾞｰﾀﾌﾞﾛｯｸ操作] - CSV-PLC
#define SPBUTTON_ACTION_DBLK_INDIRECT_RUN	17	//	[ﾃﾞｰﾀﾌﾞﾛｯｸ操作] - CSV-PT-PLC
#define SPBUTTON_ACTION_DBLK_COMMENT_RUN	18	//	[ﾃﾞｰﾀﾌﾞﾛｯｸ操作] - ｺﾒﾝﾄ読出し



// === NSV62:データブロック追加構造体設定値 ===
// PLC-CSV間設定
#define DBLKCMD_DIRECT_CSV_PLC			0		//	CSV->PLC
#define DBLKCMD_DIRECT_PLC_CSV			1		//	PLC->CSV
#define DBLKCMD_DIRECT_DELETE			2		//	CSV指定ﾚｺｰﾄﾞ削除
// PLC-PT-CSV間設定
#define DBLKCMD_DIRECT_CSV_PT			0		//	CSV->PT
#define DBLKCMD_DIRECT_PT_CSV			1		//	PT->CSV
#define DBLKCMD_DIRECT_PT_PLC			2		//	PT->PLC
#define DBLKCMD_DIRECT_PLC_PT			3		//	PLC->PT

//  ==== 設定ダイアログ内タイプ ====
#define ACTION_PAGE_NO     0           //  ページ換え(固定)
#define ACTION_PAGE_DEV    1           //  ページ換え(間接)
#define ACTION_PAGE_LIST   2           //  ページ換え(ポップアップ)
#define ACTION_PREV        3           //  操作画面戻す 
#define ACTION_NEXT        4           //  操作画面進める 
#define ACTION_PANELEND    5           //  PANEL終了 
#define ACTION_SYSEND      6           //  システム終了 
#define ACTION_HCOPY       7           //  ハードコピー

#define MAX_POPUP_MENU 32						//	ポップアップ項目最大数
#define MAX_POPUP_MENUNAME 20					//	ポップアップ項目名
#define MAX_WINDOW_SIZE_X 2560					//	最大ウィンドウサイズ（X方向）
#define MAX_WINDOW_SIZE_Y 1920					//	最大ウィンドウサイズ（Y方向）
#define MAX_CAPFILE_NAME 32						//	キャプチャーファイル名

//#define MY_VERSION	200
#define MY_VERSION	300

#define BUTTON_COLORS 2

#define BUTTON_TYPE_RECT		0				// ボタンタイプ矩形		// Add 2004/03/22
#define BUTTON_TYPE_OVAL		1				// ボタンタイプ丸型		// Add 2004/03/22
#define BUTTON_TYPE_IMAGE		2				// ボタンタイプ形状指定	// Add 2004/03/22

// コマンドボタン拡張情報構造体
typedef struct _PANEL_BUTTON3_OPTION{
	WORD			wStructSize;		// 本構造体のサイズ
	unsigned short	nTxtTable:1;		// 文字列テーブル使用有無
	unsigned short	nSetTxtTable:1;		// 文字列番号設定済みフラグ
	unsigned short	xxx:14;				// 予約
	WORD			wTxtIndex;			// テキストテーブルのインデックス
	ADDRESS_NUM		addrTxtChange;		// テキスト切換間接指定アドレス
} PANEL_BUTTON3_OPTION, *PPANEL_BUTTON3_OPTION;

// コマンドボタン拡張情報構造体(Endian変換用)
typedef struct _PANEL_BUTTON3_OPTION_END{
	WORD			wStructSize;		// 本構造体のサイズ
	short			nBitFld;
	WORD			wTxtIndex;			// テキストテーブルのインデックス
	ADDRESS_NUM		addrTxtChange;		// テキスト切換間接指定アドレス
} PANEL_BUTTON3_OPTION_END, *PPANEL_BUTTON3_OPTION_END;

//  特殊ボタン動作データ共用体 
typedef union _PANEL_BUTTON3_DATA {
    short nPage;                                //  ページ番号（ページ換用） 
    short nDialog;                              //  1:確認DIALOG表示(終了用) 
} PANEL_BUTTON3_DATA, *PPANEL_BUTTON3_DATA;

// Popup menu構造体
typedef struct _PANEL_POPUP_MENU {
#ifdef _UNICODE
	TCHAR szItem[PAGE_COMMENT_SIZE+1];			//	表示項目名
#else
	TCHAR szItem[(PAGE_COMMENT_SIZE+1)*2];			//	表示項目名
#endif
	short nPage;								//  ページ番号
} PANEL_POPUP_MENU, *PPANEL_POPUP_MENU;

//  ハードコピー構造体
typedef struct _PANEL_HCOPY {
    unsigned short nTitle   :1;                 //  タイトル有無
    unsigned short nDate    :1;                 //  日付有無
    unsigned short nTime    :1;                 //  時刻有無 
    unsigned short zzz      :13;                //  予約(0固定)
    
#ifdef _UNICODE
	TCHAR szItem[PAGE_COMMENT_SIZE+1];			//	表示項目名
#else
	TCHAR szItem[(PAGE_COMMENT_SIZE+1)*2];			//	表示項目名
#endif
    short nDateFormatType;                      //  銘板の種類(番号) 
    short nTimeFormatType;                      //  銘板の種類(番号) 
} PANEL_HCOPY, *PPANEL_HCOPY;

//  キーボタン構造体(26Byte)
typedef struct _PANEL_KEYBTN {
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
    unsigned short nDes     :4;                 //  送信先(0:ﾌｫｰｶｽ入力欄 1:指定入力欄)
    unsigned short nType    :4;                 //  送信ﾀｲﾌﾟ (0:銘板送信 1:制御ｺｰﾄﾞ 2:特定文字列 3:特定BINﾃﾞｰﾀ)
    unsigned short zzz      :8;                 //  予約(0固定)
#else /* SH系 (上位から)*/
    unsigned short zzz      :8;                 //  予約(0固定)
    unsigned short nType    :4;                 //  送信ﾀｲﾌﾟ (0:銘板送信 1:制御ｺｰﾄﾞ 2:特定文字列 3:特定BINﾃﾞｰﾀ)
    unsigned short nDes     :4;                 //  送信先(0:ﾌｫｰｶｽ入力欄 1:指定入力欄)
#endif /* CPU_BIGEND */
    WORD wNo;                                   //  送信先 画面番号／ID番号
    WORD wCode;                                 //  制御ｺｰﾄﾞ送信時の制御ｺｰﾄﾞ
    WORD wStrLen;                               //  特定文字列送信時の文字列長
    TCHAR *szSendStr;                           //         〃         文字列
    WORD wBinLen;                               //  特定文字列送信時のBINﾃﾞｰﾀ長(word単位)
    ADDRESS_NUM addressSendBin;                 //         〃         BINﾃﾞｰﾀ格納ｱﾄﾞﾚｽ
} PANEL_KETBTN, *PPANEL_KEYBTN;

//  データ転送構造体(26Byte)
typedef struct _PANEL_MEMCPY {
    WORD wLen;                                  //  転送ﾃﾞｰﾀ長(word単位)
    ADDRESS_NUM addressSrc;                     //  転送元ﾃﾞｰﾀ格納ｱﾄﾞﾚｽ
    ADDRESS_NUM addressDes;                     //  転送先ﾃﾞｰﾀ格納ｱﾄﾞﾚｽ
} PANEL_MEMCPY, *PPANEL_MEMCPY;

//  ポップアップ画面制御構造体(4Byte)
typedef struct _PANEL_POPUPCTRL {
    WORD wNo;                                  //  画面番号(ポップアップ画面)
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
    unsigned short nCntrl   :2;                 //  制御内容(0:画面終了 1:画面移動可)
    unsigned short zzz      :14;                //  予約(0固定)
#else /* SH系 (上位から)*/
    unsigned short zzz      :14;                //  予約(0固定)
    unsigned short nCntrl   :2;                 //  制御内容(0:画面終了 1:画面移動可)
#endif /* CPU_BIGEND */
} PANEL_POPUPCTRL, *PPANEL_POPUPCTRL;

// ビデオ制御用 ↓////////////////////////////////////////////////////////////
// 部品データの共用体funcに追加( 24Byte )
typedef struct _PANEL_VIDEO_CONTROL {
	WORD	wCtrlType;							// ビデオ制御種別
												// 13 : キャプチャ
												// 14 : 画質調整
												// 15 : 視覚ｾﾝｻｰｺﾝｿｰﾙ出力
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
    unsigned short nType  :1;                   // 更新方式
    unsigned short nPosLT :1;                   // 左上キャプチャ有無
    unsigned short nPosLB :1;                   // 左下キャプチャ有無
    unsigned short nPosRT :1;                   // 右上キャプチャ有無
    unsigned short nPosRB :1;                   // 右下キャプチャ有無
    unsigned short zzz    :11;                  //  予約(0固定)
#else /* SH系 (上位から)*/
    unsigned short zzz    :11;                  //  予約(0固定)
    unsigned short nPosRB :1;                   // 右下キャプチャ有無
    unsigned short nPosRT :1;                   // 右上キャプチャ有無
    unsigned short nPosLB :1;                   // 左下キャプチャ有無
    unsigned short nPosLT :1;                   // 左上キャプチャ有無
    unsigned short nType  :1;                   // 更新方式
#endif /* CPU_BIGEND */
	TCHAR	*pszFileLT;							// 左上ファイル名
	TCHAR	*pszFileLB;							// 左上ファイル名
	TCHAR	*pszFileRT;							// 左上ファイル名
	TCHAR	*pszFileRB;							// 左上ファイル名
    short	nOption1;							// 画質調整 : 調整項目No
												// 視覚ｾﾝｻｰ : 制御コード
	short   nOption2;							// 画質調整 : 調整量
} PANEL_VIDEO_CONTROL, *PPANEL_VIDEO_CONTROL;
// ビデオ制御用 ↑////////////////////////////////////////////////////////////

// データブロック制御用 ↓////////////////////////////////////////////////////
// 部品データの共用体funcに追加( 最大26Byte )
// NSV62以降はXML対応するのでﾘﾄﾙｴﾝﾃﾞｨｱﾝの設定は不要

// CSV-PLC間設定のアドレス情報
typedef struct _PANEL_DBLK_DIRECT_ADDRESS {
	ADDRESS_NUM TriggerAddress;					///< ﾄﾘｶﾞｱﾄﾞﾚｽ
	ADDRESS_NUM GroupIndirectAddress;			///< ｸﾞﾙｰﾌﾟ番号
	ADDRESS_NUM RecordIndirectAddress;			///< ﾚｺｰﾄﾞ番号
	ADDRESS_NUM FilePlaceIndirectAddress;		///< ﾌｧｲﾙ格納場所
	ADDRESS_NUM FileSaveIndirectAddress;		///< ﾌｧｲﾙ保存方法
} PANEL_DBLK_DIRECT_ADDRESS, *PPANEL_DBLK_DIRECT_ADDRESS;

// CSV-PT-PLC間設定のアドレス情報
typedef struct _PANEL_DBLK_INDIRECT_ADDRESS {
	ADDRESS_NUM TriggerAddress;					///< ﾄﾘｶﾞｱﾄﾞﾚｽ
	ADDRESS_NUM GroupIndirectAddress;			///< ｸﾞﾙｰﾌﾟ番号
	ADDRESS_NUM RecordIndirectAddress;			///< ﾚｺｰﾄﾞ番号
	ADDRESS_NUM FilePlaceIndirectAddress;		///< ﾌｧｲﾙ格納場所
	ADDRESS_NUM PtMemoryAddress;				///< PTﾒﾓﾘｱﾄﾞﾚｽ
	ADDRESS_NUM FileSaveIndirectAddress;		///< ﾌｧｲﾙ保存方法
} PANEL_DBLK_INDIRECT_ADDRESS, *PPANEL_DBLK_INDIRECT_ADDRESS;

// コメント読出し設定のアドレス情報
typedef struct _PANEL_DBLK_RECORDCOMMENT_ADDRESS {
	ADDRESS_NUM TriggerAddress;					///< ﾄﾘｶﾞｱﾄﾞﾚｽ
	ADDRESS_NUM GroupIndirectAddress;			///< ｸﾞﾙｰﾌﾟ番号
	ADDRESS_NUM TopRecordIndirectAddress;		///< 先頭ﾚｺｰﾄﾞ番号
	ADDRESS_NUM FilePlaceIndirectAddress;		///< ﾌｧｲﾙ格納場所
	ADDRESS_NUM PtMemoryAddress;				///< PTﾒﾓﾘｱﾄﾞﾚｽ
	ADDRESS_NUM LastRecordAddress;				///< 最終ﾚｺｰﾄﾞ通知ｱﾄﾞﾚｽ
} PANEL_DBLK_RECORDCOMMENT_ADDRESS, *PPANEL_DBLK_RECORDCOMMENT_ADDRESS;

// CSV-PLC間設定情報(nAction2=1) (16Byte)
typedef struct _PANEL_DBLK_DIRECT {
	short nFunc;								///< 制御内容
												///< (0:CSV->PLC, 1:PLC->FILE, 2:DEL)
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short nTrigerFlag:1;				///< ｺﾏﾝﾄﾞﾎﾞﾀﾝ表示中に指定ｱﾄﾞﾚｽONで実行(1:有)
	unsigned short nGroupNoIndirect:1;			///< ｸﾞﾙｰﾌﾟ番号間接指定有無(1:有)
	unsigned short nRecordNoIndirect:1;			///< ﾚｺｰﾄﾞ番号間接指定有無(1:有)
	unsigned short nFilePlaceIndirect:1;		///< ﾌｧｲﾙ格納場所間接指定有無(1:有)
	unsigned short nFileSaveIndirect:1;			///< ﾌｧｲﾙ保存方法間接指定有無(1:有)
	unsigned short xxx		:11;				///< 予約(0固定)
#else /* SH系 (上位から)*/
	unsigned short xxx		:11;				///< 予約(0固定)
	unsigned short nFileSaveIndirect:1;			///< ﾌｧｲﾙ保存方法間接指定有無(1:有)
	unsigned short nFilePlaceIndirect:1;		///< ﾌｧｲﾙ格納場所間接指定有無(1:有)
	unsigned short nRecordNoIndirect:1;			///< ﾚｺｰﾄﾞ番号間接指定有無(1:有)
	unsigned short nGroupNoIndirect:1;			///< ｸﾞﾙｰﾌﾟ番号間接指定有無(1:有)
	unsigned short nTrigerFlag:1;				///< ｺﾏﾝﾄﾞﾎﾞﾀﾝ表示中に指定ｱﾄﾞﾚｽONで実行(1:有)
#endif /* CPU_BIGEND */

	short nGroupNo;								///< ｸﾞﾙｰﾌﾟ番号(1-100)
	short nRecordNo;							///< ﾚｺｰﾄﾞ番号 (1-1000)
	short nFilePlace;							///< ﾌｧｲﾙ格納場所(0:本体,1:外部CF)
	short nFileSave;							///< ﾌｧｲﾙ保存方法(0:上書,1:挿入)
	PANEL_DBLK_DIRECT_ADDRESS *pAddress;		///< 設定ｱﾄﾞﾚｽ格納領域のﾎﾟｲﾝﾀ
} PANEL_DBLK_DIRECT, *PPANEL_DBLK_DIRECT;

// CSV-PT-PLC間設定情報(nAction2=2) (16Byte)
typedef struct _PANEL_DBLK_INDIRECT {
	short nFunc;								///< 制御内容
												///< (0:CSV->PT, 1:PT->FILE)
												///< (2:PT->PLC, 3:PLC->PT )
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short nTrigerFlag:1;				///< ｺﾏﾝﾄﾞﾎﾞﾀﾝ表示中に指定ｱﾄﾞﾚｽONで実行(1:有)
	unsigned short nGroupNoIndirect:1;			///< ｸﾞﾙｰﾌﾟ番号間接指定有無(1:有)
	unsigned short nRecordNoIndirect:1;			///< ﾚｺｰﾄﾞ番号間接指定有無(1:有)
	unsigned short nFilePlaceIndirect:1;		///< ﾌｧｲﾙ格納場所間接指定有無(1:有)
	unsigned short nRecordComment:1;			///< ﾚｺｰﾄﾞｺﾒﾝﾄ有無(1:有)
	unsigned short nFileSaveIndirect:1;			///< ﾌｧｲﾙ保存方法間接指定有無(1:有)
	unsigned short xxx		:10;				///< 予約(0固定)
#else /* SH系 (上位から)*/
	unsigned short xxx		:10;				///< 予約(0固定)
	unsigned short nFileSaveIndirect:1;			///< ﾌｧｲﾙ保存方法間接指定有無(1:有)
	unsigned short nRecordComment:1;			///< ﾚｺｰﾄﾞｺﾒﾝﾄ有無(1:有)
	unsigned short nFilePlaceIndirect:1;		///< ﾌｧｲﾙ格納場所間接指定有無(1:有)
	unsigned short nRecordNoIndirect:1;			///< ﾚｺｰﾄﾞ番号間接指定有無(1:有)
	unsigned short nGroupNoIndirect:1;			///< ｸﾞﾙｰﾌﾟ番号間接指定有無(1:有)
	unsigned short nTrigerFlag:1;				///< ｺﾏﾝﾄﾞﾎﾞﾀﾝ表示中に指定ｱﾄﾞﾚｽONで実行(1:有)
#endif /* CPU_BIGEND */

	short nGroupNo;								///< ｸﾞﾙｰﾌﾟ番号(1-100)
	short nRecordNo;							///< ﾚｺｰﾄﾞ番号 (1-1000)
	short nFilePlace;							///< ﾌｧｲﾙ格納場所(0:本体,1:外部CF)
	short nFileSave;							///< ﾌｧｲﾙ保存方法(0:上書,1:挿入)
	PANEL_DBLK_INDIRECT_ADDRESS *pAddress;	///< 設定ｱﾄﾞﾚｽ格納領域のﾎﾟｲﾝﾀ
} PANEL_DBLK_INDIRECT, *PPANEL_DBLK_INDIRECT;

// ﾚｺｰﾄﾞｺﾒﾝﾄ読出し設定情報(nAction2=3) (14Byte)
typedef struct _PANEL_DBLK_RECORDCOMMENT {
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short nTrigerFlag:1;				///< ｺﾏﾝﾄﾞﾎﾞﾀﾝ表示中に指定ｱﾄﾞﾚｽONで実行(1:有)
	unsigned short nGroupNoIndirect:1;			///< ｸﾞﾙｰﾌﾟ番号間接指定有無(1:有)
	unsigned short nTopRecordNoIndirect:1;		///< 先頭ﾚｺｰﾄﾞ番号間接指定有無(1:有)
	unsigned short nFilePlaceIndirect:1;		///< ﾌｧｲﾙ格納場所間接指定有無(1:有)
	unsigned short nLastRecordWrite:1;			///< 最終ﾚｺｰﾄﾞ読出し通知有無(1:有)
	unsigned short xxx		:11;				///< 予約(0固定)
#else /* SH系 (上位から)*/
	unsigned short xxx		:11;				///< 予約(0固定)
	unsigned short nLastRecordWrite:1;			///< 最終ﾚｺｰﾄﾞ読出し通知有無(1:有)
	unsigned short nFilePlaceIndirect:1;		///< ﾌｧｲﾙ格納場所間接指定有無(1:有)
	unsigned short nTopRecordNoIndirect:1;		///< 先頭ﾚｺｰﾄﾞ番号間接指定有無(1:有)
	unsigned short nGroupNoIndirect:1;			///< ｸﾞﾙｰﾌﾟ番号間接指定有無(1:有)
	unsigned short nTrigerFlag:1;				///< ｺﾏﾝﾄﾞﾎﾞﾀﾝ表示中に指定ｱﾄﾞﾚｽONで実行(1:有)
#endif /* CPU_BIGEND */

	short nGroupNo;								///< ｸﾞﾙｰﾌﾟ番号(1-100)
	short nTopRecordNo;							///< 先頭ﾚｺｰﾄﾞ番号 (1-1000)
	short nReadRecordNum;						///< 読出しﾚｺｰﾄﾞ数 (1-1000)
	short nFilePlace;							///< ﾌｧｲﾙ格納場所(0:本体,1:外部CF)
	PANEL_DBLK_RECORDCOMMENT_ADDRESS *pAddress;	///< 設定ｱﾄﾞﾚｽ格納領域のﾎﾟｲﾝﾀ
} PANEL_DBLK_RECORDCOMMENT, *PPANEL_DBLK_RECORDCOMMENT;
// データブロック制御用 ↑////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////
//  データ転送構造体
//  コマンドボタン動画構造体(BLDR用)
typedef struct _PANEL_BUTTON3 {
    unsigned short nAction  :4;                 ///<  特殊ボタン動作 
    unsigned short nLang    :8;                 ///<  言語数 
    unsigned short nState   :1;                 ///<  1:ボタンON状態(ラン)
	unsigned short nOnColFlag :1;				///<  1:押下銘版色指定有
	unsigned short nBmpData :1;					///<  1:Windowsフォント使用有
	unsigned short nFontFit :1;					///<  1:自動調整有
	WORD wConfID;								///<	確認メッセージID
//	VER2	<---

    BYTE bColor;                                ///<  色指定
    //Ver4 コマンドボタン押下時色替え 2002.12.09 >>
	//BYTE zzz;                                   ///<  予約(0固定)
	BYTE bOnCol;									///<	押下銘版色
	//Ver4 コマンドボタン押下時色替え 2002.12.09 <<
    ADDRESS_NUM addressCtrlInput;               ///<  制御：入力用 
    ADDRESS_NUM addressCtrlDisp;                ///<  制御：表示用 
    PANEL_BUTTON3_DATA pnlButton3Data;          ///<  データ 
    PPANEL_CAPTION1 pCaption;                   ///<  銘板情報へのポインタ 
   
	//  ここからユーザ拡張部品の情報
#ifdef _UNICODE
    TCHAR szLibName[BUTTON_LIBNAME_LENGTH+1];   ///<  ライブラリボタン名 
#else
    TCHAR szLibName[(BUTTON_LIBNAME_LENGTH+1)*2];   ///<  ライブラリボタン名 
#endif
    DWORD dwUserDataSize;                       ///<  ユーザデータサイズ
    void *pvUserData;                           ///<  ユーザデータポインタ

	//  ここからVER2の追加情報
    ADDRESS_NUM addressCtrlParts;               ///<  制御：動作有効/無効 
    ADDRESS_NUM addressCol1;                    ///<  色1用(間接指定でない場合は未使用)
#ifdef _UNICODE
    TCHAR szComment[MAX_COMMENT+1];              ///<  コメント 
#else
    TCHAR szComment[(MAX_COMMENT+1)*2];              ///<  コメント 
#endif
    BYTE bOutlineCol[3];                        ///<  0:左と上 1:右と下 2:枠の縁取り色
#ifdef _LINUX
	BYTE bDmy1;
#endif
    WORD wKey;                                  ///<  キー番号 
	WORD wFlickerIndex;							///<  フリッカ番号
    ADDRESS_NUM addressFlicker;                 ///<  フリッカ開始ﾀｲﾐﾝｸﾞ 
    unsigned short nPassword:5;                 ///<  パスワード番号
    unsigned short nFrameOnOff:1;		        ///<  高度な設定 銘板切換え間接指定有無
    unsigned short bIndirectFCol:1;	            ///<  高度な設定 文字色
    unsigned short bTouchBeepOff:1;		        ///<  タッチ音個別OFF(ON:0, OFF:1)
    unsigned short nOutlineSize :6;             ///<  枠の太さ
    unsigned short nOutline     :1;             ///<  枠の縁取り有無
    unsigned short yyy      :1;                 ///<  予約(0固定)
    ADDRESS_NUM addressCol;                     ///<  高度な設定 文字色
    ADDRESS_NUM addressFrame;                   ///<  高度な設定 銘板切換え間接指定
    ADDRESS_NUM addressPage;                    ///<  ページ間接指定(未使用の場合pnlButton3Dataに格納)
    ADDRESS_NUM addressPageNo;                  ///<  ページ番号書き込み用
	unsigned short nPopUpListNum:8;				///<	ポップアップリスト数
	unsigned short nDirection:1;				///<  ﾒﾆｭｰの表示位置
	unsigned short nIndirectInput:1;			///<  Ver5 入力許可B接点(0:ON時 1:OFF時)
	unsigned short nIndirectDisp:1;				///<  Ver5 表示/非表示B接点(0:ON時 1:OFF時)
	unsigned short nBcdFlag:1;					//  Ver6 ページ間接指定をBCDで行う(0:BCD 1:ﾊﾞｲﾅﾘ)
	unsigned short nConf:1;						//  Ver6 書込確認ダイアログ(0:表示なし 1:表示あり)
	unsigned short nType:2;						//  Ver6 コマンドボタン形状(0:矩形 1:丸型 2:形状指定)
	unsigned short zzzz:1;						//  Ver6 予約
	PPANEL_POPUP_MENU pPopMenu;					///<	ポップアップメニュー項目名
	PPANEL_HCOPY pHcopy;                       ///<  ハードコピー構造体

	//Ver3
	union {
		PANEL_KETBTN KeyBtn;                    ///<キーボタン構造体
		PANEL_MEMCPY MemCpy;                    ///<データ転送構造体
		PANEL_POPUPCTRL PopUpCtrl;              ///<ポップアップ画面制御構造体
		PANEL_VIDEO_CONTROL VideoCtrl;			///<ビデオ制御 2001.07.27
		PANEL_DBLK_DIRECT DblkDirect;			///< ﾃﾞｰﾀﾌﾞﾛｯｸ操作 - CSV-PLC間設定
		PANEL_DBLK_INDIRECT DblkInDirect;		///< ﾃﾞｰﾀﾌﾞﾛｯｸ操作 - CSV-PT-PLC間設定
		PANEL_DBLK_RECORDCOMMENT RecComment;	///< ﾃﾞｰﾀﾌﾞﾛｯｸ操作 - ﾚｺｰﾄﾞｺﾒﾝﾄ読出設定
	} func;
	
	IPSS_MACRO dMacro[2][2];
	WORD wFileCount;
	PPANEL_FILE pImageFile;
	BYTE bColor2;
	BYTE nAction2;								///< NSV62:ｺﾏﾝﾄﾞﾎﾞﾀﾝ機能追加(機能No16以降)
	ADDRESS_NUM addressCol2;
	unsigned short nMacroOn:1;
	unsigned short nMacroOff:1;
	unsigned short nOption:1;					///< 拡張情報有無
	unsigned short nSpare1:13;
} PANEL_BUTTON3, *PPANEL_BUTTON3;

//////////////////////////////////////////////////////////////////////////////
//  コマンドボタン動画構造体(RUN用)
typedef struct _PANEL_BUTTON3_RUN {
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
    unsigned short nAction  :4;                 ///<  ボタン動作 
    unsigned short nLang    :8;                 ///<  言語数 
    unsigned short nState   :1;                 ///<  1:ボタンON状態(ラン)
	unsigned short nOnColFlag :1;				///<  1:押下銘版色指定有
	unsigned short nBmpData :1;					///<  1:Windowsフォント使用有
	unsigned short nFontFit :1;					///<  1:自動調整有
#else /* SH系 (上位から)*/
	unsigned short nFontFit :1;					///<  1:自動調整有
	unsigned short nBmpData :1;					///<  1:Windowsフォント使用有
	unsigned short nOnColFlag :1;				///<  1:押下銘版色指定有
	unsigned short nState   :1;                 ///<  1:ボタンON状態(ラン)
    unsigned short nLang    :8;                 ///<  言語数 
    unsigned short nAction  :4;                 ///<  ボタン動作 
#endif /* CPU_BIGEND */

	WORD wConfID;								///<	確認メッセージID

    BYTE bColor;				                ///<  0:色指定1 ON 
    //Ver4 コマンドボタン押下時色替え 2002.12.09 >>
	//BYTE zzz;                                 ///<  予約(0固定)
	BYTE bOnCol;								///<	押下銘版色
	//Ver4 コマンドボタン押下時色替え 2002.12.09 <<
    ADDRESS_NUM addressCtrlInput;               ///<  制御：入力可/不可 
    ADDRESS_NUM addressCtrlDisp;                ///<  制御：表示/非表示 
    PANEL_BUTTON3_DATA pnlButton3Data;          ///<  データ 
    PPANEL_CAPTION1 pCaption;                   ///<  銘板情報へのポインタ 

    //  ここからユーザ拡張部品の情報
#ifdef _UNICODE
    TCHAR szLibName[BUTTON_LIBNAME_LENGTH+1];   ///<  ライブラリボタン名 ->
#else
    TCHAR szLibName[(BUTTON_LIBNAME_LENGTH+1)*2]; ///<  ライブラリボタン名 ->
#endif
												///<	ラン実行中は管理ポインタ
    DWORD dwUserDataSize;                       ///<  ユーザデータサイズ
    void *pvUserData;                           ///<  ユーザデータポインタ

    //  ここからRUNの情報
    NUM_NUM_RUN numrCtrlInput;       		    ///<  制御：入力用 
    NUM_NUM_RUN numrCtrlDisp; 	 	            ///<  制御：表示用 

	//  ここからVER2の追加情報
    ADDRESS_NUM addressCtrlParts;               ///<  制御：動作有効/無効 
    ADDRESS_NUM addressCol1;                    ///<  色1用(間接指定でない場合は未使用)
#ifdef _UNICODE
    TCHAR szComment[MAX_COMMENT+1];              ///<  コメント 
#else
    TCHAR szComment[(MAX_COMMENT+1)*2];              ///<  コメント 
#endif
    BYTE bOutlineCol[3];                        ///<  0:左と上 1:右と下 2:枠の縁取り色
	BYTE bDmy1;
    WORD wKey;                                  ///<  キー番号 
	WORD wFlickerIndex;							///<  フリッカ番号
    ADDRESS_NUM addressFlicker;                 ///<  フリッカ開始ﾀｲﾐﾝｸﾞ 
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
    unsigned short nPassword:5;                 ///<  パスワード番号
    unsigned short nFrameOnOff:1;		        ///<  高度な設定 銘板切換え間接指定有無
    unsigned short bIndirectFCol:1;	            ///<  高度な設定 文字色
    unsigned short bTouchBeepOff:1;		        ///<  タッチ音個別OFF(ON:0, OFF:1)
    unsigned short nOutlineSize :6;             ///<  枠の太さ
    unsigned short nOutline     :1;             ///<  枠の縁取り有無
    unsigned short yyy      :1;                 ///<  予約(0固定)
#else /* SH系 (上位から)*/
    unsigned short yyy      :1;                 ///<  予約(0固定)
    unsigned short nOutline     :1;             ///<  枠の縁取り有無
    unsigned short nOutlineSize :6;             ///<  枠の太さ
    unsigned short bTouchBeepOff:1;		        ///<  タッチ音個別OFF(ON:0, OFF:1)
    unsigned short bIndirectFCol:1;	            ///<  高度な設定 文字色
    unsigned short nFrameOnOff:1;		        ///<  高度な設定 銘板切換え間接指定有無
    unsigned short nPassword:5;                 ///<  パスワード番号
#endif /* CPU_BIGEND */
    ADDRESS_NUM addressCol;                     ///<  高度な設定 文字色
    ADDRESS_NUM addressFrame;                   ///<  高度な設定 銘板切換え間接指定
    ADDRESS_NUM addressPage;                    ///<  ページ間接指定(未使用の場合pnlButton3Dataに格納)
    ADDRESS_NUM addressPageNo;                  ///<  ページ番号書き込み用
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short nPopUpListNum:8;				///<	ポップアップリスト数
	unsigned short nDirection:1;				///<  ﾒﾆｭｰの表示位置
	unsigned short nIndirectInput:1;			///<  Ver5 入力許可B接点(0:ON時 1:OFF時)
	unsigned short nIndirectDisp:1;				///<  Ver5 表示/非表示B接点(0:ON時 1:OFF時)
	unsigned short nBcdFlag:1;					//  Ver6 ページ間接指定をBCDで行う(0:BCD 1:ﾊﾞｲﾅﾘ)
	unsigned short nConf:1;						//  Ver6 書込確認ダイアログ(0:表示なし 1:表示あり)
	unsigned short nType:2;						//  Ver6 コマンドボタン形状(0:矩形 1:丸型 2:形状指定)
	unsigned short zzzz:1;						//  Ver6 予約
#else /* SH系 (上位から)*/
	unsigned short zzzz:1;						//  Ver6 予約
	unsigned short nType:2;						//  Ver6 コマンドボタン形状(0:矩形 1:丸型 2:形状指定)
	unsigned short nConf:1;						//  Ver6 書込確認ダイアログ(0:表示なし 1:表示あり)
	unsigned short nBcdFlag:1;					//  Ver6 ページ間接指定をBCDで行う(0:BCD 1:ﾊﾞｲﾅﾘ)
	unsigned short nIndirectDisp:1;				///<  Ver5 表示/非表示B接点(0:ON時 1:OFF時)
	unsigned short nIndirectInput:1;			///<  Ver5 入力許可B接点(0:ON時 1:OFF時)
	unsigned short nDirection:1;				///<  ﾒﾆｭｰの表示位置
	unsigned short nPopUpListNum:8;				///<	ポップアップリスト数
#endif /* CPU_BIGEND */
	PPANEL_POPUP_MENU pPopMenu;					///<	ポップアップメニュー項目名
	PPANEL_HCOPY pHcopy;                        ///<  ハードコピー構造体

    //  ここからVer2 RUNの情報
    NUM_NUM_RUN numrCtrlParts;                 	///<  制御：動作有効/無効 
    NUM_NUM_RUN numrCol1; 	 				    ///<  色1用(間接指定でない場合は未使用)
    NUM_NUM_RUN numrFlicker; 	 				///<  フリッカ開始ﾀｲﾐﾝｸﾞ
    NUM_NUM_RUN numrFrame; 	 					///<  高度な設定 銘板切換え間接指定
    NUM_NUM_RUN numrCol;                        ///<  高度な設定 文字色
    NUM_NUM_RUN numrPage;	                    ///<  ページ間接指定(未使用の場合pnlButton3Dataに格納)
    NUM_NUM_RUN numrPageNo;                     ///<  ページ番号書き込み用
    unsigned short nChanged:1;	                ///<  
	unsigned short nOverlap:2;					///<	重なり描画	 0:他部品 1or2:自部品
												///<    1=描画しない、2=重なり描画終了
    unsigned short nDisp:1;	                    ///<  
    unsigned short nBlink:1;	                ///<  
	unsigned short nCommOK:1;					///< 00.8.10 追加
	unsigned short bFlickerIn:3;                ///< [NSV700]フリッカタイプ
	unsigned short zzz:7;						///<  予約
	short *nFontNum;

	//Ver3
	union {
		PANEL_KETBTN KeyBtn;                    ///<キーボタン構造体
		PANEL_MEMCPY MemCpy;                    ///<データ転送構造体
		PANEL_POPUPCTRL PopUpCtrl;              ///<ポップアップ画面制御構造体
		PANEL_VIDEO_CONTROL VideoCtrl;			///<ビデオ制御 2001.07.27
		PANEL_DBLK_DIRECT DblkDirect;			///< ﾃﾞｰﾀﾌﾞﾛｯｸ操作 - CSV-PLC間設定
		PANEL_DBLK_INDIRECT DblkInDirect;		///< ﾃﾞｰﾀﾌﾞﾛｯｸ操作 - CSV-PT-PLC間設定
		PANEL_DBLK_RECORDCOMMENT RecComment;	///< ﾃﾞｰﾀﾌﾞﾛｯｸ操作 - ﾚｺｰﾄﾞｺﾒﾝﾄ読出設定
	} func;

	IPSS_MACRO dMacro[2][2];
	WORD wFileCount;
	PPANEL_FILE pImageFile;
	BYTE bColor2;
	BYTE nAction2;								///< NSV62:ｺﾏﾝﾄﾞﾎﾞﾀﾝ機能追加(機能No16以降)
	ADDRESS_NUM addressCol2;
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short nMacroOn:1;
	unsigned short nMacroOff:1;
	unsigned short nOption:1;					///< 拡張情報有無
	unsigned short nSpare1:13;	
#else /* SH系 (上位から)*/
	unsigned short nSpare1:13;
	unsigned short nOption:1;					///< 拡張情報有無
	unsigned short nMacroOff:1;
	unsigned short nMacroOn:1;
#endif /* CPU_BIGEND */
	NUM_NUM_RUN numrCol2;
	unsigned short nSpare2;
	long lSize;									///< WindowsﾌｫﾝﾄのBMPｻｲｽﾞ
	void **pTTBitmap;							///< WindowsﾌｫﾝﾄのBMPﾃﾞｰﾀﾃｰﾌﾞﾙ

    // ここからNSV62 RUNの情報
	NUM_NUM_RUN numrTriger;						///< 実行ﾄﾘｶﾞ
	NUM_NUM_RUN numrGroupIndirect;				///< GroupNo
	NUM_NUM_RUN numrRecNoIndirect;				///< RecordNo
	NUM_NUM_RUN numrFilePlaceIndirect;			///< ﾌｧｲﾙ保存場所
	NUM_NUM_RUN numrSaveTypeIndirect;			///< ﾌｧｲﾙ保存方法

	PPANEL_BUTTON3_OPTION pOption;				///< 拡張情報ポインタ

} PANEL_BUTTON3_RUN, *PPANEL_BUTTON3_RUN;

/* ========================================================================= */

//  コマンドボタン動画構造体(BLDR Version 1 用)
typedef struct _PANEL_BUTTON3_V1 {
    unsigned short nAction  :4;                 //  特殊ボタン動作 
    unsigned short nLang    :8;                 //  言語数 
    unsigned short nState   :1;                 //  1:ボタンON状態(ラン)
    unsigned short xxx      :3;                 //  予約(0固定)
	WORD wConfID;								//	確認メッセージID
    BYTE bColor;                                //  色指定
    BYTE zzz;                                   //  予約(0固定)
    ADDRESS_NUM addressCtrlInput;               //  制御：入力用 
    ADDRESS_NUM addressCtrlDisp;                //  制御：表示用 
    PANEL_BUTTON3_DATA pnlButton3Data;          //  データ 
    PPANEL_CAPTION1 pCaption;                   //  銘板情報へのポインタ 
} PANEL_BUTTON3_V1, *PPANEL_BUTTON3_V1;

typedef struct _PANEL_BUTTON3_USER_V1 {
    unsigned short nAction  :4;                 //  特殊ボタン動作 
    unsigned short nLang    :8;                 //  言語数 
    unsigned short nState   :1;                 //  1:ボタンON状態(ラン)
    unsigned short xxx      :3;                 //  予約(0固定)
	WORD wConfID;								//	確認メッセージID
    BYTE bColor;                                //  色指定
    BYTE zzz;                                   //  予約(0固定)
    ADDRESS_NUM addressCtrlInput;               //  制御：入力用 
    ADDRESS_NUM addressCtrlDisp;                //  制御：表示用 
    PANEL_BUTTON3_DATA pnlButton3Data;          //  データ 
    PPANEL_CAPTION1 pCaption;                   //  銘板情報へのポインタ 
	//  ここからユーザ拡張部品の情報
#ifdef _UNICODE
    TCHAR szLibName[BUTTON_LIBNAME_LENGTH+1];   //  ライブラリボタン名 
#else
    TCHAR szLibName[(BUTTON_LIBNAME_LENGTH+1)*2];   //  ライブラリボタン名 
#endif
    DWORD dwUserDataSize;                       //  ユーザデータサイズ
    void *pvUserData;                           //  ユーザデータポインタ
} PANEL_BUTTON3_USER_V1, *PPANEL_BUTTON3_USER_V1;

//  コマンドボタン動画構造体(BLDR Version 1.2 用)
typedef struct _PANEL_BUTTON3_V12 {
    unsigned short nAction  :4;                 //  特殊ボタン動作 
    unsigned short nLang    :8;                 //  言語数 
    unsigned short nState   :1;                 //  1:ボタンON状態(ラン)
	unsigned short nWritePage	:1;             //  1:ページ切替え後ページ番号書込み
    unsigned short xxx      :2;                 //  予約(0固定)
	WORD wConfID;								//	確認メッセージID
    BYTE bColor;                                //  色指定
    BYTE zzz;                                   //  予約(0固定)
    ADDRESS_NUM addressCtrlInput;               //  制御：入力用 
    ADDRESS_NUM addressCtrlDisp;                //  制御：表示用 
    PANEL_BUTTON3_DATA pnlButton3Data;          //  データ 
    PPANEL_CAPTION1 pCaption;                   //  銘板情報へのポインタ 
    ADDRESS_NUM addressPage;					//	ページ間接指定用
    ADDRESS_NUM addressWritePage;				//	ページ書込み用
} PANEL_BUTTON3_V12, *PPANEL_BUTTON3_V12;

typedef struct _PANEL_BUTTON3_USER_V12 {
    unsigned short nAction  :4;                 //  特殊ボタン動作 
    unsigned short nLang    :8;                 //  言語数 
    unsigned short nState   :1;                 //  1:ボタンON状態(ラン)
	unsigned short nWritePage	:1;             //  1:ページ切替え後ページ番号書込み
    unsigned short xxx      :2;                 //  予約(0固定)
	WORD wConfID;								//	確認メッセージID
    BYTE bColor;                                //  色指定
    BYTE zzz;                                   //  予約(0固定)
    ADDRESS_NUM addressCtrlInput;               //  制御：入力用 
    ADDRESS_NUM addressCtrlDisp;                //  制御：表示用 
    PANEL_BUTTON3_DATA pnlButton3Data;          //  データ 
    PPANEL_CAPTION1 pCaption;                   //  銘板情報へのポインタ 
	//  ここからユーザ拡張部品の情報
#ifdef _UNICODE
    TCHAR szLibName[BUTTON_LIBNAME_LENGTH+1];   //  ライブラリボタン名 
#else
    TCHAR szLibName[(BUTTON_LIBNAME_LENGTH+1)*2];   //  ライブラリボタン名 
#endif
    DWORD dwUserDataSize;                       //  ユーザデータサイズ
    void *pvUserData;                           //  ユーザデータポインタ
    ADDRESS_NUM addressPage;					//	ページ間接指定用
    ADDRESS_NUM addressWritePage;				//	ページ書込み用
} PANEL_BUTTON3_USER_V12, *PPANEL_BUTTON3_USER_V12;

//  コマンドボタン動画構造体(BLDR用)
typedef struct _PANEL_BUTTON3_V2 {
    unsigned short nAction  :4;                 //  特殊ボタン動作 
    unsigned short nLang    :8;                 //  言語数 
    unsigned short nState   :1;                 //  1:ボタンON状態(ラン)
    unsigned short xxx      :3;                 //  予約(0固定)
	WORD wConfID;								//	確認メッセージID
//	VER2	<---

    BYTE bColor;                                //  色指定
    BYTE zzz;                                   //  予約(0固定)
    ADDRESS_NUM addressCtrlInput;               //  制御：入力用 
    ADDRESS_NUM addressCtrlDisp;                //  制御：表示用 
    PANEL_BUTTON3_DATA pnlButton3Data;          //  データ 
    PPANEL_CAPTION1 pCaption;                   //  銘板情報へのポインタ 
   
	//  ここからユーザ拡張部品の情報
#ifdef _UNICODE
    TCHAR szLibName[BUTTON_LIBNAME_LENGTH+1];   //  ライブラリボタン名 
#else
    TCHAR szLibName[(BUTTON_LIBNAME_LENGTH+1)*2];   //  ライブラリボタン名 
#endif
    DWORD dwUserDataSize;                       //  ユーザデータサイズ
    void *pvUserData;                           //  ユーザデータポインタ

	//  ここからVER2の追加情報
    ADDRESS_NUM addressCtrlParts;               //  制御：動作有効/無効 
    ADDRESS_NUM addressCol1;                    //  色1用(間接指定でない場合は未使用)
#ifdef _UNICODE
    TCHAR szComment[MAX_COMMENT+1];              //  コメント 
#else
    TCHAR szComment[(MAX_COMMENT+1)*2];              //  コメント 
#endif
    BYTE bOutlineCol[3];                        //  0:左と上 1:右と下 2:枠の縁取り色
    WORD wKey;                                  //  キー番号 
	WORD wFlickerIndex;							//  フリッカ番号
    ADDRESS_NUM addressFlicker;                 //  フリッカ開始ﾀｲﾐﾝｸﾞ 
    unsigned short nPassword:5;                 //  パスワード番号
    unsigned short nFrameOnOff:1;		        //  高度な設定 銘板切換え間接指定有無
    unsigned short bIndirectFCol:1;	            //  高度な設定 文字色
    unsigned short xxxx:1;		                //  予約(0固定)
    unsigned short nOutlineSize :6;             //  枠の太さ
    unsigned short nOutline     :1;             //  枠の縁取り有無
    unsigned short yyy      :1;                 //  予約(0固定)
    ADDRESS_NUM addressCol;                     //  高度な設定 文字色
    ADDRESS_NUM addressFrame;                   //  高度な設定 銘板切換え間接指定
    ADDRESS_NUM addressPage;                    //  ページ間接指定(未使用の場合pnlButton3Dataに格納)
    ADDRESS_NUM addressPageNo;                  //  ページ番号書き込み用
	unsigned short nPopUpListNum:8;				//	ポップアップリスト数
	unsigned short nDirection:1;				//  ﾒﾆｭｰの表示位置
	unsigned short zzzz:7;						//  予約
	PPANEL_POPUP_MENU pPopMenu;					//	ポップアップメニュー項目名
	PPANEL_HCOPY pHcopy;                        //  ハードコピー構造体
} PANEL_BUTTON3_V2, *PPANEL_BUTTON3_V2;


/*****************************************************************************/
/* Endian変換 */
// ビデオ制御用 ↓////////////////////////////////////////////////////////////
typedef struct _PANEL_VIDEO_CONTROL_END {
	WORD	wCtrlType;							// ビデオ制御種別
	short	nBitFld1;
	TCHAR	*pszFileLT;							// 左上ファイル名
	TCHAR	*pszFileLB;							// 左上ファイル名
	TCHAR	*pszFileRT;							// 左上ファイル名
	TCHAR	*pszFileRB;							// 左上ファイル名
    short	nOption1;							// 画質調整 : 調整項目No
												// 視覚ｾﾝｻｰ : 制御コード
	short   nOption2;							// 画質調整 : 調整量
} PANEL_VIDEO_CONTROL_END, *PPANEL_VIDEO_CONTROL_END;
// ビデオ制御用 ↑////////////////////////////////////////////////////////////

//  コマンドボタン動画構造体(BLDR用)
typedef struct _PANEL_BUTTON3_END {
	short	nBitFld1;
	WORD wConfID;								//	確認メッセージID
//	VER2	<---

    BYTE bColor;                                //  色指定
    BYTE zzz;                                   //  予約(0固定)
    ADDRESS_NUM addressCtrlInput;               //  制御：入力用 
    ADDRESS_NUM addressCtrlDisp;                //  制御：表示用 
    PANEL_BUTTON3_DATA pnlButton3Data;          //  データ 
    PPANEL_CAPTION1 pCaption;                   //  銘板情報へのポインタ 
   
	//  ここからユーザ拡張部品の情報
#ifdef _UNICODE
    TCHAR szLibName[BUTTON_LIBNAME_LENGTH+1];   //  ライブラリボタン名 
#else
    TCHAR szLibName[(BUTTON_LIBNAME_LENGTH+1)*2];   //  ライブラリボタン名 
#endif
    DWORD dwUserDataSize;                       //  ユーザデータサイズ
    void *pvUserData;                           //  ユーザデータポインタ

	//  ここからVER2の追加情報
    ADDRESS_NUM addressCtrlParts;               //  制御：動作有効/無効 
    ADDRESS_NUM addressCol1;                    //  色1用(間接指定でない場合は未使用)
#ifdef _UNICODE
    TCHAR szComment[MAX_COMMENT+1];              //  コメント 
#else
    TCHAR szComment[(MAX_COMMENT+1)*2];              //  コメント 
#endif
    BYTE bOutlineCol[3];                        //  0:左と上 1:右と下 2:枠の縁取り色
	BYTE bDmy;
    WORD wKey;                                  //  キー番号 
	WORD wFlickerIndex;							//  フリッカ番号
    ADDRESS_NUM addressFlicker;                 //  フリッカ開始ﾀｲﾐﾝｸﾞ 
	short	nBitFld2;
    ADDRESS_NUM addressCol;                     //  高度な設定 文字色
    ADDRESS_NUM addressFrame;                   //  高度な設定 銘板切換え間接指定
    ADDRESS_NUM addressPage;                    //  ページ間接指定(未使用の場合pnlButton3Dataに格納)
    ADDRESS_NUM addressPageNo;                  //  ページ番号書き込み用
	short	nBitFld3;
	PPANEL_POPUP_MENU pPopMenu;					//	ポップアップメニュー項目名
	PPANEL_HCOPY pHcopy;                       //  ハードコピー構造体
	//Ver3
	union {
		PANEL_KETBTN KeyBtn;                    ///< キーボタン構造体
		PANEL_MEMCPY MemCpy;                    ///< データ転送構造体
		PANEL_POPUPCTRL PopUpCtrl;              ///< ポップアップ画面制御構造体
		PANEL_VIDEO_CONTROL VideoCtrl;			///< ビデオ制御 2001.07.27
		PANEL_DBLK_DIRECT DblkDirect;			///< ﾃﾞｰﾀﾌﾞﾛｯｸ操作 - CSV-PLC間設定
		PANEL_DBLK_INDIRECT DblkInDirect;		///< ﾃﾞｰﾀﾌﾞﾛｯｸ操作 - CSV-PT-PLC間設定
		PANEL_DBLK_RECORDCOMMENT RecComment;	///< ﾃﾞｰﾀﾌﾞﾛｯｸ操作 - ﾚｺｰﾄﾞｺﾒﾝﾄ読出設定
	} func;
	
	IPSS_MACRO dMacro[2][2];
	WORD wFileCount;
	PPANEL_FILE pImageFile;
	BYTE bColor2;
	BYTE nAction2;								///< NSV62:ｺﾏﾝﾄﾞﾎﾞﾀﾝ機能追加(機能No16以降)
	ADDRESS_NUM addressCol2;
	short	nBitFld4;
} PANEL_BUTTON3_END, *PPANEL_BUTTON3_END;

#ifndef _LINUX
#pragma pack()
#endif
