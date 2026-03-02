//
//	INTACORE HMI Ver3
//
//
//
//
//
//
// Date: 2018.08.17 ver 1.1 [NSV3 Porting]: Agiliad
#ifndef _PNLCOMM_INC
#define _PNLCOMM_INC 1

#ifdef	_LINUX
#if !defined(_TIME_H)
#include <time.h>
#endif
#endif//_LINUX
#include <genifa.h>

#ifdef _WIN32_WCE
#define _TCHAR TCHAR
#endif

//	VER2	--->
//	VER2マークがあるものはVer.2.00で変更・追加した内容である。
//	ただし、_TCHARについてはVER2では、TCHARに変更した。
//	これについてはVER2マークをつけていないので注意のこと。
//	*** 構造体追加時の注意 ***
//	構造体にメンバを追加するときは、これまでと互換性がなくならないように
//	注意すること。特に、ユーザDLLは現在の構造体を基に作成しており、
//	現在の構造体のメンバ位置をずらすことはできない
//	以下の構造体は、旧データとの互換のため、既存の範囲にメンバを追加せず、
//	構造体の最後に追加している。これらの構造体では、標準部品とユーザ部品で
//	コーディングの簡単のため、標準部品の構造体で、ユーザ部品の処理も実施する
//	ことはできない。特に注意すること。
//		数値部品、文字部品、リスト、特殊ボタン
//	*** S/W作成の注意 ***
//	プロジェクトファイルヘッダに、メッセージテーブル情報を記録すること
//	ただし、この構造体はプロジェクトヘッダ構造体には含まれない。
//	背景の色(リスト)と枠の色(文字、数値、リスト、ラベル、日付、時刻)を
//	追加したが、これらは、Ver1->Ver2への変換時にデフォルト色をセットすること
//	VER2	<---

//	VER2	--->


/////////////////////////////////////////////////////////////////////////////////////
// 定数定義
/////////////////////////////////////////////////////////////////////////////////////

#define MAX_PARTSDLL_NAME 16			//DLL識別名の長さ
#define ILC_PARTS_NAME_FRAME TEXT("$$ILC_FRAME")
#define ILC_PARTS_NAME_TABLE TEXT("$$ILC_TABLE")
#define ILC_PARTS_NAME_TABLEUSER TEXT("$$ILC_TABLEUSR")
#define ILC_PARTS_NAME_USER TEXT("$$ILC_USR")
//	VER2	<---
//	VER3 -->
#define ILC_PARTS_NAME_RECT TEXT("$$ILC_RECT")
#define ILC_PARTS_NAME_OVAL TEXT("$$ILC_OVAL")
#define ILC_PARTS_NAME_LINE TEXT("$$ILC_LINE")
#define ILC_PARTS_NAME_POLY TEXT("$$ILC_POLY")
#define ILC_PARTS_NAME_PIE TEXT("$$ILC_PIE")
#define ILC_PARTS_NAME_ARC TEXT("$$ILC_ARC")
#define ILC_PARTS_NAME_LINES TEXT("$$ILC_LINES")
#define ILC_PARTS_NAME_ALLOW TEXT("$$ILC_ALLOW")	///[NSV620] 2004.10.25 矢印図形追加
#define ILC_PARTS_NAME_GROUP TEXT("$$ILC_GROUP")
//	VER3 <--


#pragma pack(2)
//
//	動画種類
//	１～９９９９は、ILCで予約。１００００～がユーザに開放
//
#define ACT_BUTTON1 1									 //	 標準ボタン動画
#define ACT_BUTTON2 2									 //	 高機能ボタン動画
#define ACT_BUTTON3 3									 //	 特殊ボタン動画
#define ACT_LAMP	4									 //	 ランプ動画
#define ACT_STRING	5									 //	 文字列動画
#define ACT_NUM		6									 //	 数値動画
#define ACT_TABLE	7									 //	 表動画
#define ACT_DATE	8									 //	 日付動画
#define ACT_TIME	9									 //	 時間動画
#define ACT_LABEL  10									 //	 ラベル動画
#define ACT_FRAME  11									 //	 フレーム動画
#define ACT_LIST   12									 //	 リスト動画
#define ACT_USER   13									 //	 ユーザ定義動画
#define ACT_BITMAP 14									 //	 ビットマップ動画
#define ACT_VIDEO  26									 //	 ビデオ表示

// VER3 -->
#define ACT_RECT	100									// 矩形
#define ACT_OVAL	101									// 円・楕円
#define ACT_LINE	102									// 直線
#define ACT_ARC		103									// 円弧
#define ACT_POLY	104									// 多角形
#define ACT_PIE		105									// 扇形
#define ACT_LINES	106									// 連続直線
#define ACT_ALLOW	107									// 矢印 [NSV620] 2004.10.21
#define ACT_GROUP	999									// グループ
// VER3 <--

/* 2007.01.26 図形のフリッカ（PANEL_DATAのwFlickerIndex） */
#define SHAPE_FLICKER_LOW			11	// 図形のフリッカ（低速）
#define SHAPE_FLICKER_MIDDLE		12	// 図形のフリッカ（中速）
#define SHAPE_FLICKER_HIGH			13	// 図形のフリッカ（高速）

#define ACT_USER_BASE 1000								 //	 USER動画のベース値
#define ACT_BUTTON1_USER (ACT_BUTTON1+ACT_USER_BASE)	 //	 標準ボタンUSER動画
#define ACT_BUTTON2_USER (ACT_BUTTON2+ACT_USER_BASE)	 //	 高機能ボタンUSER動画
#define ACT_BUTTON3_USER (ACT_BUTTON3+ACT_USER_BASE)	 //	 特殊ボタンUSER動画
#define ACT_LAMP_USER	 (ACT_LAMP+ACT_USER_BASE)		 //	 ランプUSER動画
#define ACT_STRING_USER	 (ACT_STRING+ACT_USER_BASE)		 //	 文字列USER動画
#define ACT_NUM_USER	 (ACT_NUM+ACT_USER_BASE)		 //	 数値USER動画
#define ACT_TABLE_USER	 (ACT_TABLE+ACT_USER_BASE)		 //	 表USER動画
#define ACT_DATE_USER	 (ACT_DATE+ACT_USER_BASE)		 //	 日付USER動画
#define ACT_TIME_USER	 (ACT_TIME+ACT_USER_BASE)		 //	 時間USER動画
#define ACT_LABEL_USER	 (ACT_LABEL+ACT_USER_BASE)		 //	 ラベルUSER動画
#define ACT_FRAME_USER	 (ACT_FRAME+ACT_USER_BASE)		 //	 フレームUSER動画
#define ACT_LIST_USER	 (ACT_LIST+ACT_USER_BASE)		 //	 リストUSER動画
#define ACT_BITMAP_USER	 (ACT_BITMAP+ACT_USER_BASE)		 //	 ビットマップ動画

//Ver3 多言語対応 CSVインポート/エクスポート >>
#define UNICODE_HEADER			0xfeff
//Ver3 多言語対応 CSVインポート/エクスポート <<

//	プロジェクト定数定義
#define PROJECT_ID 0x08270943					//	プロジェクトファイルID
#define PAGE_ID 0x08270944						//	ページファイルID
#define PROJECT_VER_V1 1                        //  プロジェクトファイルVer.
//#define PROJECT_VER 0x200                     //  プロジェクトファイルVer.
// VER3 -->
#define PROJECT_VER_V2 0x200                    //  プロジェクトファイルVer.2
#define PROJECT_VER_0 0x300						//	プロジェクトファイルVer.3(初期ﾊﾞｰｼﾞｮﾝ)
#define PROJECT_VER 0x301						//	プロジェクトファイルVer.3(ﾁｪｯｸｻﾑ付加ﾊﾞｰｼﾞｮﾝ)
// VER3 <--
#define PAGE_VER_V1 1                           //  ページファイルVer. Ver1
// VER3 -->
#define PAGE_VER_V2 0x200                       //  ページファイルVer.2
#define PAGE_VER_0 0x200						//	ページファイルVer.3(初期ﾊﾞｰｼﾞｮﾝ)
#define PAGE_VER 0x301							//	ページファイルVer.3(ﾁｪｯｸｻﾑ付加ﾊﾞｰｼﾞｮﾝ)
// VER3 <--
#define PROJECT_COMMENT_SIZE 64					//	プロジェクトコメントサイズ
#define PAGE_COMMENT_SIZE 64					//	画面コメントサイズ
#define PAGE_MAX_IN_PROJECT_V2 256				//  １プロジェクト画面数
// VER3 -->
#define PAGE_MAX_IN_PROJECT 4000				//	１プロジェクト画面数
#define SYSTEM_PAGE_HEADNO	4000				//	システム画面先頭番号
// VER3 <--
#define PAGE_MAX_IN_FRAME 256					//	１フレーム内画面数
#define PAGE_MAX_IN_TABLE 256					//	１表内画面数
#define ACT_MAX_IN_PAGE 256						//	１画面内動画数(表・ﾌﾚｰﾑ含まない)
#define ACT_MAX_IN_PAGE_MAX 2048				//	１画面内動画数max(表・ﾌﾚｰﾑ含まない)
#define MAX_ALL_ACT_DEF 1024					//	１画面内動画数default(表・ﾌﾚｰﾑ含む)
#define MAX_ALL_ACT_MAX 2048					//	１画面内動画数max(表・ﾌﾚｰﾑ含む)
#define MAX_ALL_ACT_FRAME	10					///<１画面内フレーム最大数 2003.07.03 NSV5 5456不具合対応
#define FILE_NAME_MAX 12						//	ファイル名(拡張子込)
#define PASSWORD_MAX 5							//	パスワード登録数
#define PASSWORD_LEN 16							//	パスワード文字列長
#define BLINK_NUM 10							//	フリッカ種類
#define BLINK_SPEED_LEVEL 10					//	フリッカ速度の段階数
#define LOCAL_NUM 100							//	ローカルデバイス種類
#define UNIT_NUM 1000							//	単位種類
#define UNIT_NUM_FIXED 1018						//	単位種類 (固定倍率最大No)
#define FIXED_UNIT_NUM 12						//	固定倍率数		2003-09-08	Ver5固定倍率対応
#define FIXED_UNIT_NUM_V6 18					//	固定倍率数		2004-05-21	Ver6固定倍率対応
#define UNIT_LEN 8								//	単位文字列長
#define MAX_LANGUAGE 16							//	最大言語数
#define MAX_LANGUAGE_COMMENT 16					//	言語説明の文字数
#define MAX_NETPC 64							//	ネットワークPC最大数
#define PC_NAME_SIZE 15							//	ネットワークPC名
#define PANEL_VK 0x100							//	仮想キーコードオフセット
#define PANEL_CTRL 0x8000						//	Ctrl+キーコードオフセット
#define PANEL_SHIFT 0x4000						//	Shift+キーコードオフセット
#define USER_CYCLICTIME_MAX 10000				//	ユーザ関数呼出し周期MAX
#define CM_MAX 16								//	CMの最大数
#define PANEL_COL_MAX 256						//	色の最大数
#define MAX_SYSTEM_CB 16						//	システム共有メモリの占有点数(CB)
#define MAX_SYSTEM_CW 16						//	システム共有メモリの占有点数(CW)
//	VER2	--->
#define PROJECT_USER_DLL 10						//	プロジェクト別ユーザDLL数
#define MAX_MESSAGE_NUM 200						//	メッセージ最大数
#define MAX_WINDOW_SIZE_X 2560					//	最大ウィンドウサイズ（X方向）
#define MAX_WINDOW_SIZE_Y 1920					//	最大ウィンドウサイズ（Y方向）
#define MAX_TITLE_LEN 64						//	メッセージタイトル文字列長
#define MAX_MESSAGE_LEN 256						//	メッセージ文字列長
//	VER2	<---

//	ユーザDLL関数型
typedef void *(__stdcall *PNLQUERYPROC)(WORD*,WORD*);
typedef short(__stdcall *GETDLLINFOPROC)(HWND,HINSTANCE,short*,short*,short*);
typedef short(__stdcall *GETPARTSINFOPROC)(HWND,HINSTANCE,short,TCHAR*,TCHAR*,DWORD*);
#ifdef _LINUX
typedef short(__stdcall *XXXINITPROC)(void *);
typedef short(__stdcall *XXXQUITPROC)(void *);
typedef short(__stdcall *XXXREFLESHPROC)(void *);
typedef short(__stdcall *XXXONEVENTPROC)(void *);
typedef short(__stdcall *XXXOFFEVENTPROC)(void *);
typedef short(__stdcall *XXXFLICKERONPROC)(void *);
typedef short(__stdcall *XXXFLICKEROFFPROC)(void *);
typedef short(__stdcall *XXXCONFIRMPROC)(void *);
typedef short(__stdcall *XXXLISTBARPROC)(void *);
typedef short(__stdcall *XXXNEXTCELLPROC)(void *);
typedef short(__stdcall *POSTQUERYFUNCPROC)(PNLQUERYPROC);
typedef short(__stdcall *XXXTIMERPROC)(void *);
typedef short(__stdcall *XXXDIALOGPROC)(void *);
typedef short(__stdcall *XXXDRAWPROC)(void *);
typedef short(__stdcall *XXXBITMAPPROC)(void *);
typedef short(__stdcall *XXXENTRYPROC)(void *);
typedef short(__stdcall *XXXDEFAULTPROC)(void *);
typedef short(__stdcall *XXXSETDATAPROC)(void *);
typedef short(__stdcall *XXXREFLESHBACKPROC)(void *); /* 00/01/31 add */
#else /*LINUX*/
typedef short(__stdcall *XXXINITPROC)(struct _PANEL_USER_DLL *);
typedef short(__stdcall *XXXQUITPROC)(struct _PANEL_USER_DLL *);
typedef short(__stdcall *XXXREFLESHPROC)(struct _PANEL_USER_DLL *);
typedef short(__stdcall *XXXONEVENTPROC)(struct _PANEL_USER_DLL *);
typedef short(__stdcall *XXXOFFEVENTPROC)(struct _PANEL_USER_DLL *);
typedef short(__stdcall *XXXFLICKERONPROC)(struct _PANEL_USER_DLL *);
typedef short(__stdcall *XXXFLICKEROFFPROC)(struct _PANEL_USER_DLL *);
typedef short(__stdcall *XXXCONFIRMPROC)(struct _PANEL_USER_DLL *);
typedef short(__stdcall *XXXLISTBARPROC)(struct _PANEL_USER_DLL *);
typedef short(__stdcall *XXXNEXTCELLPROC)(struct _PANEL_USER_DLL *);
typedef short(__stdcall *POSTQUERYFUNCPROC)(PNLQUERYPROC);
typedef short(__stdcall *XXXTIMERPROC)(struct _PANEL_USER_DLL *);
typedef short(__stdcall *XXXDIALOGPROC)(struct _PANEL_USER_DLL *);
typedef short(__stdcall *XXXDRAWPROC)(struct _PANEL_USER_DLL *);
typedef short(__stdcall *XXXBITMAPPROC)(struct _PANEL_USER_DLL *);
typedef short(__stdcall *XXXENTRYPROC)(struct _PANEL_USER_DLL *);
typedef short(__stdcall *XXXDEFAULTPROC)(struct _PANEL_USER_DLL *);
typedef short(__stdcall *XXXSETDATAPROC)(struct _PANEL_USER_DLL *);
typedef short(__stdcall *XXXREFLESHBACKPROC)(struct _PANEL_USER_DLL *);
#endif /*LINUX*/

//	ユーザDLL関数名
#define GETDLLINFONAME "GetDllInfo"
#define GETPARTSINFONAME "GetPartsInfo"
#define INITNAME TEXT("Init")
#define QUITNAME TEXT("Quit")
#define REFLESHNAME TEXT("Refresh")
#define ONEVENTNAME TEXT("OnEvent")
#define OFFEVENTNAME TEXT("OffEvent")
#define FLICKERONNAME TEXT("FlickerOn")
#define FLICKEROFFNAME TEXT("FlickerOff")
#define CONFIRMNAME TEXT("Confirm")
#define LISTBARNAME TEXT("ListBar")
#define NEXTCELLNAME TEXT("NextCell")
#define ENTRYNAME TEXT("Entry")
#define DEFAULTNAME TEXT("Default")
#define POSTQUERYFUNCNAME "PostQueryFunc"
#define TIMERNAME TEXT("Timer")
#define DIALOGNAME TEXT("Dialog")
#define DRAWNAME TEXT("Draw")
#define BITMAPNAME TEXT("BitMap")
#define SETDATANAME TEXT("SetData")
#define REFLESHBACKNAME TEXT("RefreshBack")

//	共有メモリ通信
#define VSMEM_RETRY 3				//	共有メモリリトライ回数デフォルト
#define VSMEM_RETRYMIN 1			//	共有メモリリトライ回数最小
#define VSMEM_RETRYMAX 10000		//	共有メモリリトライ回数最大
#define VSMEM_MSGCOMM_TIMEOUT 3		//	メッセージ通信タイムアウトデフォルトs
#define VSMEM_MSGCOMM_TIMEMIN 1		//	メッセージ通信タイムアウト最小s
#define VSMEM_MSGCOMM_TIMEMAX 10000 //	メッセージ通信タイムアウト最大s
#define VSMEM_MSGTRNS_TIMEOUT 3		//	メッセージ処理タイムアウトデフォルトs
#define VSMEM_MSGTRNS_TIMEMIN 1		//	メッセージ処理タイムアウト最小s
#define VSMEM_MSGTRNS_TIMEMAX 10000 //	メッセージ処理タイムアウト最大s
#define VSMEM_INTERVAL 200			//	共有メモリ通信間隔ms
#define VSMEM_INTERVAL_MIN 100		//	共有メモリ通信間隔最小ms
#define VSMEM_INTERVAL_MAX 10000	//	共有メモリ通信間隔最大ms
#ifdef _LINUX
/* 2001.05.15 mod by S.Nakata 性能改善により最低値=2msに変更*/
#define VSMEM_COMMINTERVAL 2		//	メッセージ通信確認間隔ms 01.05.15変更
#define VSMEM_COMMINTERVAL_MIN 2	//	メッセージ通信確認最小ms 01.05.15変更
#define VSMEM_COMMINTERVAL_MAX 200	//	メッセージ通信確認最大ms
#else //_LINUX
#define VSMEM_COMMINTERVAL 200		//	メッセージ通信確認間隔ms
#define VSMEM_COMMINTERVAL_MIN 100	//	メッセージ通信確認最小ms
#define VSMEM_COMMINTERVAL_MAX 10000//	メッセージ通信確認最大ms
#endif //_LINUX

#ifdef _LINUX
#if (defined SH_4) || 1			//[NSV3 Porting]: to resolve SH_4
#define MAKE_ICON_PATH		  TEXT("/fr0/run")	/* 2001.06.22 正式 */
#define MAKE_SYSTEM_PATH	  TEXT("/fr0")	/* @@@とりあえず@@@ */

#ifndef STR
#define STR(a) _STR(a)
#define _STR(a) #a
#endif

//===============================================================
//[NSV3 Porting]:: File name path changes
//===============================================================
#ifdef _LINUX											//[NSV3 Porting]: to define CXDdata path
#define MAKE_PROJ_PATH_APTR1  "/fr1"
#define MAKE_PROJ_PATH_APTR2  "/fr2"
#else //_LINUX
#define MAKE_PROJ_PATH_APTR1  TEXT("/fr1")	/* FROMﾊﾟｽ1(2001.06.22 正式) */
#define MAKE_PROJ_PATH_APTR2  TEXT("/fr2")	/* FROMﾊﾟｽ2 */
#endif //_LINUX

#define MAKE_PROJ_NAME_APT	TEXT("Project")
#define MAKE_PROJ_FNAME_APT	 TEXT("Project.IPP")
#define MAKE_PROJ_FNAME_TMP	 TEXT("/Project0.tmp")
#define MAKE_PROJ_CMPFNAME_TMP	 TEXT("/r0/ILC")
/*KIMURA 2000/10/04 圧縮保存しているシートがひらかない start*/
/* シート用のtmpファイル名追加 */
#define MAKE_PROJ_CMPFNAME_TMP_S	 TEXT("/r0/ILC_S")
/*KIMURA 2000/10/04 圧縮保存しているシートがひらかない end*/
#else
#define MAKE_PROJ_PATH_APT	TEXT("/h0")
#define MAKE_PROJ_NAME_APT	TEXT("Project")
#define MAKE_PROJ_FNAME_APT	 TEXT("/h0/Project.IPP")
#endif
#endif /*_LINUX*/

#define PRJECT_EXT TEXT("IPP")					// プロジェクト拡張子
#define PAGE_EXT TEXT("IPW")					// 画面拡張子
#define PAGE_NAME TEXT("PNLPG%03X")				// 画面ファイル名(PNLPG0xx)
#ifdef	_LINUX
	#define MAKE_PROJ_PATH_FNAME_T  TEXT("%s/%s")			// ƒvƒƒWƒFƒNƒgƒtƒ@ƒCƒ‹ƒtƒ‹ƒpƒX¶¬—p //REM__ TBD: need to remove this line after porting ipssapi.cpp
	#define MAKE_PROJ_PATH_FNAME  TEXT("%s/%s")			// プロジェクトファイルフルパス生成用
	#define MAKE_PAGE_PATH_FNAME  TEXT("%s/PNLPG%03X.IPW")	// 画面ファイルフルパス生成用
	#define MAKE_PAGE_PATH_FNAMEL TEXT("%s/PNLPG%04X.IPW")	// [NSV7]4桁対応の画面ﾌｧｲﾙﾊﾟｽ生成用
	#define MAKE_SYSPAGE_PATH	  TEXT("/fr0/run/Pnlpg%03X.ipw")	// システムメニュー画面用フルパス
	#define MAKE_SYSPAGE_PATHL	  TEXT("/fr0/run/Pnlpg%04X.ipw")	//[NSV7]4桁対応のｼｽﾃﾑﾒﾆｭｰ画面用フルパス
	#define MAKE_IPC_PATH_FNAMEL TEXT("%s/PACKEDDATA.IPC")	// 転送高速化対応の画面データﾌｧｲﾙﾊﾟｽ生成用
#else //_LINUX
	#define MAKE_PROJ_PATH_FNAME  TEXT("%s\\%s.IPP")			// プロジェクトファイルフルパス生成用
	#define MAKE_PAGE_PATH_FNAME  TEXT("%s\\PNLPG%03X.IPW") // 画面ファイルフルパス生成用
	#define MAKE_PAGE_PATH_FNAMEL TEXT("%s\\PNLPG%04X.IPW") // [NSV7]4桁対応の画面ﾌｧｲﾙﾊﾟｽ生成用
	#define MAKE_IPC_PATH_FNAMEL TEXT("%s\\PACKEDDATA.IPC")	// 転送高速化対応の画面データﾌｧｲﾙﾊﾟｽ生成用
#endif //_LINUX

#define INTAPARTS TEXT("INTAPARTS\\")

//	動画共通定数
//	==== デバイスアドレス ====
#define DEVICE_NAME_LENGTH			20			//	名前の長さ

//	==== 銘板 ====
#define CAPTION_MAX_LENGTH		   64			//	銘板の長さ
#define CAPTION_ATTR_CENTER			0			//	中央
#define CAPTION_ATTR_TOP			1			//	上寄せ
#define CAPTION_ATTR_BOTTOM			2			//	下
#define CAPTION_ATTR_LEFT			1			//	左
#define CAPTION_ATTR_RIGHT			2			//	右

//	==== フォント ====
#define FONT_NAME_LENGTH			32			//	フォント名の長さ
#define FONT_STYLE_NORMAL			0x0000		//	標準
#define FONT_STYLE_ITALIC			0x0001		//	斜体
#define FONT_STYLE_BOLD				0x0002		//	太字

//	==== アドレスタイプ ====
#define TYPE_NON 0								//	型未決定
#define TYPE_CHAR 1								//	char型
#define TYPE_BYTE 2								//	byte(unsigned char)型
#define TYPE_SHORT 3							//	short型
#define TYPE_WORD 4								//	WORD(unsigned short)型
#define TYPE_LONG 5								//	long型
#define TYPE_ULONG 6							//	unsigned long型
#define TYPE_FLOAT 7							//	float型
#define TYPE_DOUBLE 8							//	double型
#define TYPE_LINT 9								//	long long
#define TYPE_ULINT 10							//	unsigned long long
#define TYPE_CB 11                         		//  共有メモリCB
#define TYPE_LOCAL 12							//	ローカルデバイス
#define TYPE_LOCALL 13							//	ローカルデバイス
#define TYPE_FILE 14							//	ファイル
#define TYPE_LOCALLL 15							//	ローカルデバイス
#define TYPE_RESERVE1 16						  //  (予約)
#define TYPE_RESERVE2 17						 //	 (予約)
#define TYPE_SB 18								//	共有メモリSB
#define TYPE_SW 19								//	共有メモリSW

#define TYPE_TAGDEVICE		128						// タグ変数			0x80
#define TYPE_TAGDEVICE_BOOL 129						// タグ変数(BYTE)	0x81
#define TYPE_TAGDEVICE_BYTE 130						// タグ変数(BYTE)	0x82
#define TYPE_TAGDEVICE_WORD 131						// タグ変数(WORD)	0x83
#define TYPE_TAGDEVICE_LONG 132						// タグ変数(LONG)	0x84
#define TYPE_TAGDEVICE_LONGLONG 133					// タグ変数(L_LONG)	0x85


//	==== 数値動画数値サイズタイプ ====
#define NUM_SIZE_SHORT 0						//
#define NUM_SIZE_LONG  1						//
#define NUM_SIZE_FLOAT 2						//
#define NUM_SIZE_MAX NUM_SIZE_FLOAT				//

//	==== 基数タイプ ====
#define CARDINAL_10 0							//	10進数
#define CARDINAL_16 1							//	16進数
#define CARDINAL_MAX CARDINAL_16				//	最大

//	==== 仮想キー表示位置 ====
#define KEYPOS_AUTO 0							//	自動計算
#define KEYPOS_WIN_LEFT_TOP 1					//	ウィンドウの左上
#define KEYPOS_WIN_RIGHT_TOP 2					//	ウィンドウの右上
#define KEYPOS_WIN_LEFT_BOTTOM 3				//	ウィンドウの左下
#define KEYPOS_WIN_RIGHT_BOTTOM 4				//	ウィンドウの右下
#define KEYPOS_WIN_CENTER 5						//	ウィンドウの中央
#define KEYPOS_INPUT 6							//	直接指定
#define KEYPOS_MAX KEYPOS_INPUT					//	仮想キー位置最大値

//	==== キーボードタイプ ====
#define STRING_KEY_FULL				0			//	フルキーボード
#define STRING_KEY_TENKEY1_DEC		1			//	0-9,.
#define STRING_KEY_TENKEY1_HEX		2			//	0-9,A-F,.
#define STRING_KEY_TENKEY2_DEC		3			//	0-9,.,-,+
#define STRING_KEY_TENKEY2_HEX		4			//	0-9,A-F,.,-,+
#define STRING_KEY_TENKEY3_DEC		5			//	0-9,.,-,+,*,/
#define STRING_KEY_TENKEY3_HEX		6			//	0-9,A-F,.,-,+,*,/
#define STRING_KEY_MAX STRING_KEY_TENKEY3_HEX	//	最大

//	==== RUNウィンドウサイズ ====
#define RUN_WINDOW_SCREEN 0						//	全面
#define RUN_WINDOW_MAX 2						//	最大化
#define RUN_WINDOW_NORMAL 1						//	ウィンドウ

//	==== ユーザ部品 ====
#define DLL_NAME_MAX 12							//	DLL名長拡張子含む
#define DLLPARTS_NAME_MAX 8						//	DLL部品名長
#define USER_PARTS_TYPE 1						//	DLL種類：ユーザ部品
#define USER_DEFINE_TYPE 2						//	DLL種類：ユーザ定義エリア
//	VER2	--->
#define USER_PROJ_TYPE 3						//	DLL種類：ﾌﾟﾛｼﾞｪｸﾄ部品
//	VER2	<---
#define USER_PARTS_COMMENT_MAX 64				//	ユーザ部品コメント
#define MAX_PARTS_DLL	10						//	DLL最大数
#define MAX_PARTS_IN_DLL 100					//	1DLL内最大部品数

#define STRING_MAX_CHAR			  256			//	最大文字数

//	=================================================================
//	フレーム
//	=================================================================
#define FRAME_MAX_PAGE 256						//	最大ページ

//	=================================================================
//	表項目数
//	=================================================================
#define TABLE_MAX_X 30							//	最大X個数
#define TABLE_MAX_Y 40							//	最大X数

//	=================================================================
//	フリッカ
//	=================================================================
//	==== フリッカタイプ ====
#define BLINK_TYPE_1				0			//	枠１ドット
#define BLINK_TYPE_3				1			//	枠３ドット
#define BLINK_TYPE_5				2			//	枠５ドット
#define BLINK_TYPE_ALL				3			//	全体
#define BLINK_TYPE_STR				4			//	文字列

// 2006.12.30 [NSV700] Added by langxj
//	==== フリッカ色タイプ ====
#define FLICKER_REVERSECOLOR		0			// 表示色と反転色を交互に表示
#define FLICKER_DISPLAYPARTS		1			// 表示／非表示を交互に表示
#define FLICKER_SPECIFYCOLOR		2			// 指定色を表示
//	==== フリッカ色タイプ ====

//	==== フリッカタイミング ====
#define BLINK_TIMING 10
#define BLINK_TIMING0 200
#define BLINK_TIMING1 400
#define BLINK_TIMING2 600
#define BLINK_TIMING3 800
#define BLINK_TIMING4 1000
#define BLINK_TIMING5 1200
#define BLINK_TIMING6 1400
#define BLINK_TIMING7 1600
#define BLINK_TIMING8 1800
#define BLINK_TIMING9 2000

#define LD_DLL_ARG_SIZE 24						// CMサポートDLLに渡すパラメータサイズ

//	==== ボタンその他 ====
#define BUTTON_LIBNAME_LENGTH		25			//	ライブラリ名の長さ
												//	xxxxxxxx.xxx::xxxxxxxx
												//	ファイル.拡張子::部品名

//	アイコン
#define PANEL_ICONASTERISK 0					// ｉ
#define PANEL_ICONEXCLAMATION 1					// ！
#define PANEL_ICONSTOP 2						// ×
#define PANEL_ICONQUESTION 3					// ？
#define PANEL_MAX_ICON PANEL_ICONQUESTION		// ？

// 画面切換モード
#define SCREEN_CHANGE_NONE		0
#define SCREEN_CHANGE_NORMAL	1
#define SCREEN_CHANGE_HIGH		2


#ifdef	_LINUX
#ifndef _TIMESTAMP
#define _TIMESTAMP
// OS-9でFILETIMEの変わりに使用する
typedef struct tagTIMESTAMP {
	time_t		time;		// ｸﾞﾘﾆｯｼﾞ標準時1970年1月1日からの秒数
	u_int32		tick;		// ﾃｨｯｸ値
} TIMESTAMP;
#endif//_TIMESTAMP
#endif//_LINUX


// [NSV810]NS15 システム共通設定用ファンクションキー設定定義
#define MAX_SYS_FUNC_KEY				3			// ファンクションキー設定最大個数

//	==== ユニコードID ====
#ifndef PARTS_CHARCODE_MULTIBYTE		// PartsComm.hでもdefineしているので、2重defineしないようにifndefをつける。
#define PARTS_CHARCODE_MULTIBYTE		(0)		// 文字コードマルチバイト
#define PARTS_CHARCODE_UTF16			(1)		// 文字コードUTF16(UCS2)
#define PARTS_CHARCODE_UTF8				(2)		// 文字コードUTF8

#define PARTS_GET_CHARCODE_TYPE(pMem)	((0!=pMem->nUnicode)?((0!=pMem->nUnicodeType)?(PARTS_CHARCODE_UTF8):(PARTS_CHARCODE_UTF16)):PARTS_CHARCODE_MULTIBYTE)

#define UNIT_SIZE_OF_UTF8				(3)		// UTF8の1文字あたりのデータサイズは3byteとする。
#endif


/////////////////////////////////////////////////////////////////////////////////////
// 構造体定義
/////////////////////////////////////////////////////////////////////////////////////

// ADDRESS_NUMおよびNUM_NUM_RUNで、CHANNEL型にBYTE/CHAR型を格納するための共用体
// LittleEndianではbData==(char)wDataが成り立つのに対し、
// BigEndianではbData==(char)(wData>>8)となる。そのため、bDataの代わりにwDataの下位バイトにデータ格納する
typedef union _CHNL_BYTE {
	char	c[2];
	BYTE	b[2];
	WORD	w;
	short	s;
} CHNL_BYTE;

//	ローカルデバイス定義構造体
// 注意)ﾌﾟﾛｼﾞｪｸﾄﾌｧｲﾙで使用の構造体のため大きさは変更しないようにしてください
typedef struct _LOCAL_DEVICE_LIST{
	short sCmID;								//	ＣＭのＣＭ－ＩＤ
#ifdef _UNICODE
	TCHAR szCMDLL[FILE_NAME_MAX+1];				//	CMサポートDLL名8+3文字
#else	//_UNICODE
	TCHAR szCMDLL[(FILE_NAME_MAX+1)*2];				//	CMサポートDLL名8+3文字
#endif	//_UNICODE
	BYTE   bDllArg[LD_DLL_ARG_SIZE];			//	CMサポートDLLに渡すパラメータ
}LOCAL_DEVICE_LIST, *PLOCAL_DEVICE_LIST;

/// ローカルデバイス用構造体
typedef struct _LOCAL_DEVICE {
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short bIndex :1;					//	1:INDEX指定あり
	unsigned short xx1 :1;						//	(未使用)
	unsigned short nCmNo :4;					//	CM NO.(0:CM1 ～ 15:CM16)
	unsigned short xx2 :10;						//	(未使用)
	unsigned short nIndexNo :8;					//	INDEX番号(0～9)
	unsigned short xx3 :8;						//	(未使用)
#else /* SH系 (上位から)*/
	unsigned short xx2 :10;						//	(未使用)
	unsigned short nCmNo :4;					//	CM NO.(0:CM1 ～ 15:CM16)
	unsigned short xx1 :1;						//	(未使用)
	unsigned short bIndex :1;					//	1:INDEX指定あり
	unsigned short xx3 :8;						//	(未使用)
	unsigned short nIndexNo :8;					//	INDEX番号(0～9)
#endif /* CPU_BIGEND */
	WORD xx4;									//	(未使用)
	long xx5;									//	(未使用)
}LOCAL_DEVICE, *PLOCAL_DEVICE;

//  ���[�J���f�o�C�X�\����
typedef struct _LOCAL_DEV{
#ifndef CPU_BIGEND /* Intel�n (���ʂ���)*/
    unsigned short nNetworkFg:1;                //  1:�l�b�g���[�N�w�肠��
    unsigned short nStationFg:1;                //  1:�ǔԎw�肠��
    unsigned short nCmNo:4;                     //  CM NO.(0:CM1 �` 15:CM16)
    unsigned short nDev:8;						//	�f�o�C�X���
	unsigned short xxx:2;                       //  �\��(0�Œ�)
#else /* SH�n (��ʂ���)*/
	unsigned short xxx:2;                       //  �\��(0�Œ�)
    unsigned short nDev:8;						//	�f�o�C�X���
    unsigned short nCmNo:4;                     //  CM NO.(0:CM1 �` 15:CM16)
    unsigned short nStationFg:1;                //  1:�ǔԎw�肠��
    unsigned short nNetworkFg:1;                //  1:�l�b�g���[�N�w�肠��
#endif /* CPU_BIGEND */
	WORD wNetwork;								//	�l�b�g���[�N�ԍ�
	WORD wStation;								//	�ǔ�
    long lAddress;                              //  �A�h���X
}LOCAL_DEV, *PLOCAL_DEV;

typedef struct _BIT_CW{						//	CW/SWのビット指定構造体
	long lCW;								//	共有メモリCW
	WORD wBit;								//	ビット番号（０～１５）
}BIT_CW, *PBIT_CW;

typedef struct _CB_INDEX{					//	CB/SBのINDEX指定構造体
	long lCB;								//	共有メモリCB
	BYTE nIndex;							//	INDEX番号（０～９）
}CB_INDEX, *PCB_INDEX;

typedef struct _CW_INDEX{					//	CW/SWのINDEX指定構造体
	long lCW;								//	共有メモリCW
	BYTE nIndex;							//	INDEX番号（０～９）
}CW_INDEX, *PCW_INDEX;

typedef struct _BIT_CW_INDEX{				//	CW/SWのビット,INDEX指定構造体
	long lCW;								//	共有メモリCW
	WORD wBit;								//	ビット番号（０～１５）
	BYTE nIndex;							//	INDEX番号（０～９）
}BIT_CW_INDEX, *PBIT_CW_INDEX;


//	ネットワークVLINKS共有メモリ構造体
typedef struct _ADDR_NET_VLINKS{
	short nHostID;								//	ホストコンピュータID
	long  lNum;									//	共有メモリ番号
}ADDR_NET_VLINKS, *PADDR_NET_VLINKS;


//	アドレス or 数値共用体 or FILE
typedef struct _ADDRESS_NUM_FILE{
	unsigned short nType:8;						//	アドレスタイプ
	unsigned short nValid:1;					//	1:データ値が有効(RUN)
	unsigned short xxx:7;						//	アドレスタイプ
	union _DATA1{
		char cData;								//	char型
		BYTE bData;								//	byte(unsigned char)型
		short sData;							//	short型
		WORD wData;								//	WORD(unsigned short)型
		long lData;								//	long型
		unsigned long ulData;					//	unsigned long型
		float fData;							//	float型
		double dData;							//	double型
		long lCB;								//	共有メモリCB
		long lCW;								//	共有メモリCW
		ADDR_NET_VLINKS addrnetAddr;            //  ネットワークVLINKS
		LOCAL_DEVICE localdevDev;				//	ローカルデバイス
		BIT_CW bitCW;							//  CWのビット指定構造体
		CB_INDEX indexCB;						//  CB/SBのINDEX指定構造体
		CW_INDEX indexCW;						//  CW/SWのINDEX指定構造体
		BIT_CW_INDEX indexbitCW;				//  CW/SWのビット,INDEX指定構造体
#ifdef _UNICODE
		TCHAR szFile[FILE_NAME_MAX+1];			//	ファイル
#else	//_UNICODE
		TCHAR szFile[(FILE_NAME_MAX+1)*2];          //  ファイル
#endif	//_UNICODE
	} data;
}ADDRESS_NUM_FILE, *PADDRESS_NUM_FILE;


//	数値共用体
typedef struct _NUM_NUM{
	unsigned short nType:8;						//	アドレスタイプ
	unsigned short nValid:1;					//	1:データ値が有効(RUN)
	unsigned short nInit:1;						//	1:初期化済み(RUN)
	unsigned short nNum:1;						//	1:定数 NSV603X(RUN)
	unsigned short xxx:5;						//	予備
	union _DATA2{
		char			cData;					//	char型
		BYTE			bData;					//	byte(unsigned char)型
		short			sData;					//	short型
		WORD			wData;					//	WORD(unsigned short)型
		long			lData;					//	long型
		unsigned long	ulData;					//	unsigned long型
		float			fData;					//	float型
		double			dData;					//	double型
		LONGLONG		llData;					//  long long型
		ULONGLONG		ullData;				//  unsigned long long型
		long			lCB;					//	共有メモリCB
		long			lCW;					//	共有メモリCW
		BIT_CW bitCW;							//  CWのビット指定構造体
		CB_INDEX indexCB;						//  CB/SBのINDEX指定構造体
		CW_INDEX indexCW;						//  CW/SWのINDEX指定構造体
		BIT_CW_INDEX indexbitCW;				//  CW/SWのビット,INDEX指定構造体
	} data;
}NUM_NUM, *PNUM_NUM;


//	数値共用体(ラン専用)
typedef struct _NUM_NUM_RUN{
	unsigned short nType:8;						//	アドレスタイプ
	unsigned short nValid:1;					//	1:データ値が有効(RUN)
	unsigned short nInit:1;						//	1:初期化済み
	unsigned short nNum:1;						//	1:定数 NSV603X
	unsigned short xxx:5;						//	予備
	union _DATA4{
		//===============================================================
		//[NSV3 Porting]:: SINT NUMIO issue
		//===============================================================
#ifndef _LINUX
		char			cData;					//	char型
#else
		signed char		cData;					//	char型		//[NSV3 Porting]: for SINT NUMIO issue
#endif
		BYTE			bData;					//	byte(unsigned char)型
		short			sData;					//	short型
		WORD			wData;					//	WORD(unsigned short)型
		long			lData;					//	long型
		unsigned long	ulData;					//	unsigned long型
		float			fData;					//	float型
		double			dData;					//	double型
		LONGLONG		llData;					//  long long型
		ULONGLONG		ullData;				//  unsigned long long型

		long			lCB;					//	共有メモリCB
		long			lCW;					//	共有メモリCW
		BIT_CW bitCW;							//  CWのビット指定構造体
		CB_INDEX indexCB;						//  CB/SBのINDEX指定構造体
		CW_INDEX indexCW;						//  CW/SWのINDEX指定構造体
		BIT_CW_INDEX indexbitCW;				//  CW/SWのビット,INDEX指定構造体
		CHNL_BYTE		uCHN_B;					//	WORD_BYTE変換
	} data;
	WORD wLocalNum;								//	ローカルDVの登録番号
}NUM_NUM_RUN, *PNUM_NUM_RUN;


//	アドレス or 数値共用体
typedef struct _ADDRESS_NUM{
	unsigned short nType:8;						//	アドレスタイプ
	unsigned short nValid:1;					//	1:データ値が有効(RUN)
	unsigned short xxx:7;						//	アドレスタイプ
	union _DATA3{
		char			cData;					//	char型
		BYTE			bData;					//	byte(unsigned char)型
		short			sData;					//	short型
		WORD			wData;					//	WORD(unsigned short)型
		long			lData;					//	long型
		unsigned long	ulData;					//	unsigned long型
		float			fData;					//	float型
		double			dData;					//	double型
		LONGLONG		llData;					//  long long型
		ULONGLONG		ullData;				//  unsigned long long型
		long			lCB;					//	共有メモリCB
		long			lCW;					//	共有メモリCW
        ADDR_NET_VLINKS addrnetAddr;            //  ネットワークVLINKS
		LOCAL_DEVICE	localdevDev;			//	ローカルデバイス
		BIT_CW bitCW;							//  CWのビット指定構造体
		CB_INDEX indexCB;						//  CB/SBのINDEX指定構造体
		CW_INDEX indexCW;						//  CW/SWのINDEX指定構造体
		BIT_CW_INDEX indexbitCW;				//  CW/SWのビット,INDEX指定構造体
		CHNL_BYTE		uCHN_B;					//	WORD_BYTE変換
	} data;
}ADDRESS_NUM, *PADDRESS_NUM;


#if 0
//This one is defined in StructCmdBtn.h
//	特殊ボタン動作データ共用体
typedef union _PANEL_BUTTON3_DATA {
	short nPage;								//	ページ番号（ページ換用）
	short nDialog;								//	1:確認DIALOG表示(終了用)
	short nPageListNum;							//	ポップアップメニュー数

} PANEL_BUTTON3_DATA, *PPANEL_BUTTON3_DATA;
#endif
// 2006.12.29 [NSV700] -> 2007/04/27 データ定義が逆なので修正
//	フリッカデータ構造体
typedef struct _PANEL_BLINK {
	ADDRESS_NUM addressCtrlDisp;		// フリッカ制御
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short	wSpeed:4;			// フリッカ速度(0=200ms～9=2000ms)
	unsigned short	xxx:3;				// 予約
	unsigned short	nLineColor:1;		// 線色指定		0:無し	   1:有り
	unsigned short	nBackColor:1;		// 背景色指定	0:指定無し 1:指定有り
	unsigned short	nLabelColor:1;		// 文字色指定	0:指定無し 1:指定有り
	unsigned short	nDispType:2;		// 0:部品全体	1:銘板
	unsigned short	wFlickerType:4;		// フリッカタイプ
										// 0:表示色と反転色を交互に表示
										// 1:表示／非表示を交互に表示
										// 2:指定色を表示
#else /* SH系 (上位から)*/
	unsigned short	wFlickerType:4;		// フリッカタイプ
										// 0:表示色と反転色を交互に表示
										// 1:表示／非表示を交互に表示
										// 2:指定色を表示
	unsigned short	nDispType:2;		// 0:部品全体	1:銘板
	unsigned short	nLabelColor:1;		// 文字色指定	0:指定無し 1:指定有り
	unsigned short	nBackColor:1;		// 背景色指定	0:指定無し 1:指定有り
	unsigned short	nLineColor:1;		// 線色指定		0:無し	   1:有り
	unsigned short	xxx:3;				// 予約
	unsigned short	wSpeed:4;			// フリッカ速度(0=200ms～9=2000ms)
#endif /* CPU_BIGEND */
	WORD	wType;						// フリッカタイプ 0:1ﾄﾞｯﾄ 1:3ﾄﾞｯﾄ 2:5ﾄﾞｯﾄ3:全体 4:全体（枠除く）
}PANEL_BLINK, *PPANEL_BLINK;

//	フォント指定構造体
typedef struct _PANEL_FONT {
#ifdef _UNICODE
	WORD szFontName[FONT_NAME_LENGTH+1];		//	フォント名
#else	//_UNICODE
	TCHAR szFontName[(FONT_NAME_LENGTH+1)*2];        //  フォント名
#endif	//_UNICODE
	short nFontPoint;							//	フォントのポイント数
	WORD wFontStyle;							//	フォントスタイル
	BYTE bFontColor;							//	フォントの色
} PANEL_FONT, *PPANEL_FONT;


//	銘板指定構造体(文字列あり)
typedef struct _PANEL_CAPTION1 {
	WORD nStrlen;								//	銘板文字列長
	TCHAR *pszCaption;							//	銘板文字列へのポインタ
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short nCaptionAttrH : 4;			//	銘板の位置 横
	unsigned short nCaptionOfstH : 8;			//	銘板の位置 横オフセット
	unsigned short xxx : 4;						//	予約(0固定)
	unsigned short nCaptionAttrV : 4;			//	銘板の位置 縦
	unsigned short nCaptionOfstV : 8;			//	銘板の位置 縦オフセット
	unsigned short yyy : 4;						//	予約(0固定)
#else /* SH系 (上位から)*/
	unsigned short xxx : 4;						//	予約(0固定)
	unsigned short nCaptionOfstH : 8;			//	銘板の位置 横オフセット
	unsigned short nCaptionAttrH : 4;			//	銘板の位置 横
	unsigned short yyy : 4;						//	予約(0固定)
	unsigned short nCaptionOfstV : 8;			//	銘板の位置 縦オフセット
	unsigned short nCaptionAttrV : 4;			//	銘板の位置 縦
#endif /* CPU_BIGEND */
	PANEL_FONT font;							//	フォント情報
} PANEL_CAPTION1, *PPANEL_CAPTION1;


//	銘板指定構造体(文字列無し)
typedef struct _PANEL_CAPTION2 {
#ifndef CPU_BIGEND
	unsigned short nCaptionAttrH : 4;			//	銘板の位置 横
	unsigned short nCaptionOfstH : 8;			//	銘板の位置 横オフセット
	unsigned short xxx : 4;						//	予約(0固定)
	unsigned short nCaptionAttrV : 4;			//	銘板の位置 縦
	unsigned short nCaptionOfstV : 8;			//	銘板の位置 縦オフセット
	unsigned short yyy : 4;						//	予約(0固定)
#else
	unsigned short xxx : 4;						//	予約(0固定)
	unsigned short nCaptionOfstH : 8;			//	銘板の位置 横オフセット
	unsigned short nCaptionAttrH : 4;			//	銘板の位置 横
	unsigned short yyy : 4;						//	予約(0固定)
	unsigned short nCaptionOfstV : 8;			//	銘板の位置 縦オフセット
	unsigned short nCaptionAttrV : 4;			//	銘板の位置 縦
#endif /* CPU_BIGEND */
	PANEL_FONT font;							//	フォント情報
} PANEL_CAPTION2, *PPANEL_CAPTION2;


//	銘板指定構造体(数値指定型)
typedef struct _PANEL_CAPTION3 {
	short nFormatType;							//	銘板の種類(番号)
#ifndef CPU_BIGEND
	unsigned short nCaptionAttrH : 4;			//	銘板の位置 横
	unsigned short nCaptionOfstH : 8;			//	銘板の位置 横オフセット
	unsigned short xxx : 4;						//	予約(0固定)
	unsigned short nCaptionAttrV : 4;			//	銘板の位置 縦
	unsigned short nCaptionOfstV : 8;			//	銘板の位置 縦オフセット
	unsigned short yyy : 4;						//	予約(0固定)
#else
	unsigned short xxx : 4;						//	予約(0固定)
	unsigned short nCaptionOfstH : 8;			//	銘板の位置 横オフセット
	unsigned short nCaptionAttrH : 4;			//	銘板の位置 横
	unsigned short yyy : 4;						//	予約(0固定)
	unsigned short nCaptionOfstV : 8;			//	銘板の位置 縦オフセット
	unsigned short nCaptionAttrV : 4;			//	銘板の位置 縦
#endif /* CPU_BIGEND */
	PANEL_FONT font;							//	フォント情報
} PANEL_CAPTION3, *PPANEL_CAPTION3;


//	銘板指定構造体(リストデータ型)
typedef struct _PANEL_CAPTION4 {
	ADDRESS_NUM_FILE addressList;				//	リストデータ(SMEM/FILE)
#ifndef CPU_BIGEND
	unsigned short nCaptionAttrH : 4;			//	銘板の位置 横
	unsigned short nCaptionOfstH : 8;			//	銘板の位置 横オフセット
	unsigned short xxx : 4;						//	予約(0固定)
	unsigned short nCaptionAttrV : 4;			//	銘板の位置 縦
	unsigned short nCaptionOfstV : 8;			//	銘板の位置 縦オフセット
	unsigned short yyy : 4;						//	予約(0固定)
#else
	unsigned short xxx : 4;						//	予約(0固定)
	unsigned short nCaptionOfstH : 8;			//	銘板の位置 横オフセット
	unsigned short nCaptionAttrH : 4;			//	銘板の位置 横
	unsigned short yyy : 4;						//	予約(0固定)
	unsigned short nCaptionOfstV : 8;			//	銘板の位置 縦オフセット
	unsigned short nCaptionAttrV : 4;			//	銘板の位置 縦
#endif /* CPU_BIGEND */
	PANEL_FONT font;							//	フォント情報
} PANEL_CAPTION4, *PPANEL_CAPTION4;

//	銘板指定構造体(デバイス指定型)
typedef struct _PANEL_CAPTION5 {
	ADDRESS_NUM addressData;					//	表示データ用
#ifndef CPU_BIGEND
	unsigned short nCaptionAttrH : 4;			//	銘板の位置 横
	unsigned short nCaptionOfstH : 8;			//	銘板の位置 横オフセット
	unsigned short xxx : 4;						//	予約(0固定)
	unsigned short nCaptionAttrV : 4;			//	銘板の位置 縦
	unsigned short nCaptionOfstV : 8;			//	銘板の位置 縦オフセット
	unsigned short yyy : 4;						//	予約(0固定)
#else
	unsigned short xxx : 4;						//	予約(0固定)
	unsigned short nCaptionOfstH : 8;			//	銘板の位置 横オフセット
	unsigned short nCaptionAttrH : 4;			//	銘板の位置 横
	unsigned short yyy : 4;						//	予約(0固定)
	unsigned short nCaptionOfstV : 8;			//	銘板の位置 縦オフセット
	unsigned short nCaptionAttrV : 4;			//	銘板の位置 縦
#endif /* CPU_BIGEND */
	PANEL_FONT font;							//	フォント情報
} PANEL_CAPTION5, *PPANEL_CAPTION5;

//	表動画構造体(BLDR)
typedef struct _PANEL_TABLE {
	WORD wType;									//	動画のタイプ
#ifndef CPU_BIGEND
	unsigned short nXCell	:8;					//	横項目数
	unsigned short nYCell	:8;					//	縦項目数
	unsigned short nTopLabel:1;					//	最上行項目フラグ
	unsigned short nLeftLabel:1;				//	最左列項目フラグ
	unsigned short nAddressDir:1;				//	アドレス加算方向 0:横 1:縦
	unsigned short nNext	:2;					//	フォーカス移動方向 0:無し 1:右 2:下
	unsigned short xxx		:11;				//	予約(0固定)
#else
	unsigned short nYCell	:8;					//	縦項目数
	unsigned short nXCell	:8;					//	横項目数
	unsigned short xxx		:11;				//	予約(0固定)
	unsigned short nNext	:2;					//	フォーカス移動方向 0:無し 1:右 2:下
	unsigned short nAddressDir:1;				//	アドレス加算方向 0:横 1:縦
	unsigned short nLeftLabel:1;				//	最左列項目フラグ
	unsigned short nTopLabel:1;					//	最上行項目フラグ
#endif /* CPU_BIGEND */
	long lAddressAdd;							//	アドレス加算数
	struct _PANEL_DATA **pppnldataCell;			  //  動画毎のpointer-pointer
} PANEL_TABLE, *PPANEL_TABLE;


//	表動画構造体(RUN)
typedef struct _PANEL_TABLE_RUN {
	WORD wType;									//	動画のタイプ
#ifndef CPU_BIGEND
	unsigned short nXCell	:8;					//	横項目数
	unsigned short nYCell	:8;					//	縦項目数
	unsigned short nTopLabel:1;					//	最上行項目フラグ
	unsigned short nLeftLabel:1;				//	最左列項目フラグ
	unsigned short nAddressDir:1;				//	アドレス加算方向 0:横 1:縦
	unsigned short nNext	:2;					//	フォーカス移動方向 0:無し 1:右 2:下
	unsigned short xxx		:11;				//	予約(0固定)
#else
	unsigned short nYCell	:8;					//	縦項目数
	unsigned short nXCell	:8;					//	横項目数
	unsigned short xxx		:11;				//	予約(0固定)
	unsigned short nNext	:2;					//	フォーカス移動方向 0:無し 1:右 2:下
	unsigned short nAddressDir:1;				//	アドレス加算方向 0:横 1:縦
	unsigned short nLeftLabel:1;				//	最左列項目フラグ
	unsigned short nTopLabel:1;					//	最上行項目フラグ
#endif /* CPU_BIGEND */
	long lAddressAdd;							//	アドレス加算数
	struct _PANEL_DATA **pppnldataCell;			  //  動画毎のpointer-pointer
	//	ここにRUNでのみ使用する変数を必要に応じて追加する
} PANEL_TABLE_RUN, *PPANEL_TABLE_RUN;


//	表USER動画構造体(BLDR)
typedef struct _PANEL_TABLE_USER {
	WORD wType;									//	動画のタイプ
#ifndef CPU_BIGEND
	unsigned short nXCell	:8;					//	横項目数
	unsigned short nYCell	:8;					//	縦項目数
	unsigned short nTopLabel:1;					//	最上行項目フラグ
	unsigned short nLeftLabel:1;				//	最左列項目フラグ
	unsigned short nAddressDir:1;				//	アドレス加算方向 0:横 1:縦
	unsigned short nNext	:2;					//	フォーカス移動方向 0:無し 1:右 2:下
	unsigned short xxx		:11;				//	予約(0固定)
#else
	unsigned short nYCell	:8;					//	縦項目数
	unsigned short nXCell	:8;					//	横項目数
	unsigned short xxx		:11;				//	予約(0固定)
	unsigned short nNext	:2;					//	フォーカス移動方向 0:無し 1:右 2:下
	unsigned short nAddressDir:1;				//	アドレス加算方向 0:横 1:縦
	unsigned short nLeftLabel:1;				//	最左列項目フラグ
	unsigned short nTopLabel:1;					//	最上行項目フラグ
#endif /* CPU_BIGEND */
	long lAddressAdd;							//	アドレス加算数
	struct _PANEL_DATA **pppnldataCell;			//	動画毎のpointer-pointer
#ifdef _UNICODE
	TCHAR szLibName[BUTTON_LIBNAME_LENGTH+1];	//	ライブラリボタン名
#else	//_UNICODE
	TCHAR szLibName[(BUTTON_LIBNAME_LENGTH+1)*2];   //  ライブラリボタン名
#endif	//_UNICODE
	DWORD dwUserDataSize;						//	ユーザデータサイズ
	void *pvUserData;							//	ユーザデータポインタ
} PANEL_TABLE_USER, *PPANEL_TABLE_USER;


//	表USER動画構造体(RUN)
typedef struct _PANEL_TABLE_USER_RUN {
	WORD wType;									//	動画のタイプ
#ifndef CPU_BIGEND
	unsigned short nXCell	:8;					//	横項目数
	unsigned short nYCell	:8;					//	縦項目数
	unsigned short nTopLabel:1;					//	最上行項目フラグ
	unsigned short nLeftLabel:1;				//	最左列項目フラグ
	unsigned short nAddressDir:1;				//	アドレス加算方向 0:横 1:縦
	unsigned short nNext	:2;					//	フォーカス移動方向 0:無し 1:右 2:下
	unsigned short xxx		:11;				//	予約(0固定)
#else
	unsigned short nYCell	:8;					//	縦項目数
	unsigned short nXCell	:8;					//	横項目数
	unsigned short xxx		:11;				//	予約(0固定)
	unsigned short nNext	:2;					//	フォーカス移動方向 0:無し 1:右 2:下
	unsigned short nAddressDir:1;				//	アドレス加算方向 0:横 1:縦
	unsigned short nLeftLabel:1;				//	最左列項目フラグ
	unsigned short nTopLabel:1;					//	最上行項目フラグ
#endif /* CPU_BIGEND */
	long lAddressAdd;							//	アドレス加算数
	struct _PANEL_DATA **pppnldataCell;			//	動画毎のpointer-pointer
#ifdef _UNICODE
	TCHAR szLibName[BUTTON_LIBNAME_LENGTH+1];   //  ライブラリボタン名 ->
#else	//_UNICODE
	TCHAR szLibName[(BUTTON_LIBNAME_LENGTH+1)*2];   //  ライブラリボタン名 ->
#endif	//_UNICODE
												//	ラン実行中は管理ポインタ
    DWORD dwUserDataSize;                       //  ユーザデータサイズ
	void *pvUserData;							//	ユーザデータポインタ
	//	ここにRUNでのみ使用する変数を必要に応じて追加する
} PANEL_TABLE_USER_RUN, *PPANEL_TABLE_USER_RUN;


//	ユーザ定義動画構造体(BLDR)
typedef struct _PANEL_USER {
	ADDRESS_NUM addressCtrlInput;				//	制御：入力用
	ADDRESS_NUM addressCtrlDisp;				//	制御：表示用
	WORD wCycle;								//	ユーザ関数呼出し周期
	long lCBMin;								//	使用CB範囲
	long lCBMax;								//	使用CB範囲
	long lCWMin;								//	使用CW範囲
	long lCWMax;								//	使用CW範囲
#ifdef _UNICODE
	TCHAR szLibName[BUTTON_LIBNAME_LENGTH+1];	//	ライブラリ名
#else	//_UNICODE
	TCHAR szLibName[(BUTTON_LIBNAME_LENGTH+1)*2];   //  ライブラリ名
#endif	//_UNICODE
	DWORD dwUserDataSize;						//	ユーザデータサイズ
	void *pvUserData;							//	ユーザデータポインタ
} PANEL_USER, *PPANEL_USER;


//	ユーザ定義動画構造体(RUN)
typedef struct _PANEL_USER_RUN {
	ADDRESS_NUM addressCtrlInput;				//	制御：入力用
	ADDRESS_NUM addressCtrlDisp;				//	制御：表示用
	WORD wCycle;								//	ユーザ関数呼出し周期
	long lCBMin;								//	使用CB範囲
	long lCBMax;								//	使用CB範囲
	long lCWMin;								//	使用CW範囲
	long lCWMax;								//	使用CW範囲
//KIMURA 99/07/07 MBCS対応
#ifdef _UNICODE
	TCHAR szLibName[BUTTON_LIBNAME_LENGTH+1];   //  ライブラリボタン名 ->
#else	//_UNICODE
	TCHAR szLibName[(BUTTON_LIBNAME_LENGTH+1)*2];   //  ライブラリボタン名 ->
#endif	//_UNICODE
												//	ラン実行中は管理ポインタ
    DWORD dwUserDataSize;                       //  ユーザデータサイズ
	void *pvUserData;							//	ユーザデータポインタ
	//	ここにRUNでのみ使用する変数を必要に応じて追加する
	NUM_NUM_RUN numrCtrlInput;					//	制御：入力用
	NUM_NUM_RUN numrCtrlDisp;					//	制御：表示用
	BYTE *pbCBData;								//	CBデータ
	BYTE *pbCWData;								//	CWデータ
#ifdef _LINUX
	TIMESTAMP tsLast;							//	最後に定周期呼出された時間
#else //_LINUX
	FILETIME ftLast;							//	最後に定周期呼出された時間
#endif //_LINUX

//	VER2	--->
//	ここより再度ビルダ・ラン共通
//	これは新規追加のため、ファイル読み出し注意(構造体サイズ変更)
	short nPopUpListNum;						//	ポップアップリスト数
	unsigned short nChangeFactor:2;
	unsigned short nSpare:14;
	char www[2];								//	予約(0固定)
//	VER2	<---

} PANEL_USER_RUN, *PPANEL_USER_RUN;

//	フレーム動画構造体(BLDR)
typedef struct _PANEL_FRAME{
	ADDRESS_NUM addressPage;					//	表示ページ用
	ADDRESS_NUM addressCtrlInput;				//	制御：入力用
	ADDRESS_NUM addressCtrlDisp;				//	制御：表示用
	WORD wPage;									//	編集ページ番号
	WORD wPageMax;								//	最大ページ数
	WORD *pwActNumInPage;						//	各ページﾉ動画数
	struct _PANEL_DATA ***ppppnldataCell;		//	動画毎のpointer-pointer
// VER3 -->
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short nWithTab:1;					//	0:Normal 1:TAB付きフレーム
	unsigned short nTabHeight:3;				//	TABの高さ/16-1(Pixels)
	unsigned short nColor	 :8;				//	TABの背景色
	unsigned short nDirection:2;				//	LABELの位置(0:上 1:下 2:左 3:右)
	unsigned short nIndirectInput	:1;			//	Ver5 入力許可B接点(0:ON時 1:OFF時)
	unsigned short nIndirectDisp	:1;			//	Ver5 表示/非表示B接点(0:ON時 1:OFF時)
#else /* SH系 (上位から)*/
	unsigned short nIndirectDisp	:1;			//	Ver5 表示/非表示B接点(0:ON時 1:OFF時)
	unsigned short nIndirectInput	:1;			//	Ver5 入力許可B接点(0:ON時 1:OFF時)
	unsigned short nDirection:2;				//	LABELの位置(0:上 1:下 2:左 3:右)
	unsigned short nColor	 :8;				//	TABの背景色
	unsigned short nTabHeight:3;				//	TABの高さ/16-1(Pixels)
	unsigned short nWithTab:1;					//	0:Normal 1:TAB付きフレーム
#endif /* CPU_BIGEND */
// VER3 <--
}PANEL_FRAME, *PPANEL_FRAME;


//	フレーム動画構造体(RUN)
typedef struct _PANEL_FRAME_RUN{
	ADDRESS_NUM addressPage;					//	表示ページ用
	ADDRESS_NUM addressCtrlInput;				//	制御：入力用
	ADDRESS_NUM addressCtrlDisp;				//	制御：表示用
	WORD wPage;									//	編集ページ番号
	WORD wPageMax;								//	最大ページ数
	WORD *pwActNumInPage;						//	各ページﾉ動画数
	struct _PANEL_DATA ***ppppnldataCell;		//	動画毎のpointer-pointer
// VER3 -->
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short nWithTab:1;					//	0:Normal 1:TAB付きフレーム
	unsigned short nTabHeight:3;				//	LABELの高さ/16-1(Pixels)
	unsigned short nColor	 :8;				//	TABの背景色
	unsigned short nDirection:2;				//	LABELの位置(0:上 1:下 2:左 3:右)
	unsigned short nIndirectInput	:1;			//	Ver5 入力許可B接点(0:ON時 1:OFF時)
	unsigned short nIndirectDisp	:1;			//	Ver5 表示/非表示B接点(0:ON時 1:OFF時)
#else /* SH系 (上位から)*/
	unsigned short nIndirectDisp	:1;			//	Ver5 表示/非表示B接点(0:ON時 1:OFF時)
	unsigned short nIndirectInput	:1;			//	Ver5 入力許可B接点(0:ON時 1:OFF時)
	unsigned short nDirection:2;				//	LABELの位置(0:上 1:下 2:左 3:右)
	unsigned short nColor	 :8;				//	TABの背景色
	unsigned short nTabHeight:3;				//	LABELの高さ/16-1(Pixels)
	unsigned short nWithTab:1;					//	0:Normal 1:TAB付きフレーム
#endif /* CPU_BIGEND */
// VER3 <--
	//	ここにRUNでのみ使用する変数を必要に応じて追加する
	NUM_NUM_RUN numrPage;						//	表示ページ用
	NUM_NUM_RUN numrCtrlInput;					//	制御：入力用
	NUM_NUM_RUN numrCtrlDisp;					//	制御：表示用
	WORD nWaitPage;								//	頁替待ち用
	unsigned short nChangeFactor:2;
	unsigned short nSpare:14;
	short nTabCnt;								// タブ付きフレームONカウンタ
	short nEventParts;							///< フレーム内のイベント受取部品の配列番号保持用 2003.10.02
}PANEL_FRAME_RUN, *PPANEL_FRAME_RUN;


//	フレームUSER動画構造体(BLDR) --- 未使用
typedef struct _PANEL_FRAME_USER{
	ADDRESS_NUM addressPage;					//	表示ページ用
	ADDRESS_NUM addressCtrlInput;				//	制御：入力用
	ADDRESS_NUM addressCtrlDisp;				//	制御：表示用
	WORD wPage;									//	編集ページ番号
	WORD wPageMax;								//	最大ページ数
	WORD *pwActNumInPage;						//	各ページﾉ動画数
	struct _PANEL_DATA ***ppppnldataCell;		//	動画毎のpointer-pointer
	unsigned short xxx		:16;				//	予約(0固定)
#ifdef _UNICODE
	TCHAR szLibName[BUTTON_LIBNAME_LENGTH+1];	//	ライブラリ名
#else	//_UNICODE
	TCHAR szLibName[(BUTTON_LIBNAME_LENGTH+1)*2];   //  ライブラリ名
#endif	//_UNICODE
	DWORD dwUserDataSize;						//	ユーザデータサイズ
	void *pvUserData;							//	ユーザデータポインタ
}PANEL_FRAME_USER, *PPANEL_FRAME_USER;


//	フレームUSER動画構造体(RUN) --- 未使用
typedef struct _PANEL_FRAME_USER_RUN{
	ADDRESS_NUM addressPage;					//	表示ページ用
	ADDRESS_NUM addressCtrlInput;				//	制御：入力用
	ADDRESS_NUM addressCtrlDisp;				//	制御：表示用
	WORD wPage;									//	編集ページ番号
	WORD wPageMax;								//	最大ページ数
	WORD *pwActNumInPage;						//	各ページﾉ動画数
	struct _PANEL_DATA ***ppppnldataCell;		//	動画毎のpointer-pointer
	unsigned short xxx		:16;				//	予約(0固定)
#ifdef _UNICODE
	TCHAR szLibName[BUTTON_LIBNAME_LENGTH+1];   //  ライブラリボタン名 ->
#else	//_UNICODE
	TCHAR szLibName[(BUTTON_LIBNAME_LENGTH+1)*2];   //  ライブラリボタン名 ->
#endif	//_UNICODE
												//	ラン実行中は管理ポインタ
    DWORD dwUserDataSize;                       //  ユーザデータサイズ
	void *pvUserData;							//	ユーザデータポインタ
	//	ここにRUNでのみ使用する変数を必要に応じて追加する
	NUM_NUM_RUN numrPage;						//	表示ページ用
	NUM_NUM_RUN numrCtrlInput;					//	制御：入力用
	NUM_NUM_RUN numrCtrlDisp;					//	制御：表示用
	WORD nWaitPage;								//	頁替待ち用
}PANEL_FRAME_USER_RUN, *PPANEL_FRAME_USER_RUN;


//	プロジェクト別ユーザDLL構造体(BLDR/RUN共通)
// 注意)ﾌﾟﾛｼﾞｪｸﾄﾌｧｲﾙで使用の構造体のため大きさは変更しないようにしてください
typedef struct _PANEL_USER_PROJECT {
	ADDRESS_NUM addressCtrlValid;				//	制御：入力用(未使用)
	WORD wCycle;								//	ユーザ関数呼出し周期
	long lCBMin;								//	使用CB範囲(未使用)
	long lCBMax;								//	使用CB範囲(未使用)
	long lCWMin;								//	使用CW範囲(未使用)
	long lCWMax;								//	使用CW範囲(未使用)
#ifdef _UNICODE
	TCHAR szLibName[BUTTON_LIBNAME_LENGTH+1];   //  ライブラリボタン名 ->
#else	//_UNICODE
	TCHAR szLibName[(BUTTON_LIBNAME_LENGTH+1)*2];   //  ライブラリボタン名 ->
#endif	//_UNICODE
												//	ラン実行中は管理ポインタ
	char xxx[40];								//	予約(0)
    DWORD dwUserDataSize;                       //  ユーザデータサイズ
	void *pvUserData;							//	ユーザデータポインタ
	//	以下ランで使用
	NUM_NUM_RUN numrCtrlInputValid;				//	制御：入力用(未使用)
	BYTE *pbCBData;								//	CBデータ(未使用)
	BYTE *pbCWData;								//	CWデータ(未使用)
#ifdef _LINUX
	TIMESTAMP tsLast;							//	最後に定周期呼出された時間
#else //_LINUX
	FILETIME ftLast;							//	最後に定周期呼出された時間
#endif //_LINUX
	char yyy[40];								//	予約(0)
} PANEL_USER_PROJECT, *PPANEL_USER_PROJECT;

//	VER2	<---
//	VER3 -->
// マクロ関連定義
#define MAX_MACRO_CHAR	1024	// マクロの最大文字数(WORD単位)
#define MAX_MACRO_OBJ	1024	// マクロの最大オブジェクト数(LONG単位)
typedef struct _PANEL_MACRO {
	ULONG ulByteSize;			// pDataのバイトサイズ
	void *pBuf;					// データ格納エリア
}PANEL_MACRO,*PPANEL_MACRO;

typedef struct _PROJECT_MACRO {
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short nLoad:1;		// Project Load時のマクロ有り無し	(data[0][])
	unsigned short nUnLoad:1;	// Project Unload時のマクロ有り無し (data[1][])
	unsigned short nCyclic:1;	// 定周期実行マクロ有り無し			(data[2][])
	unsigned short nTimeEvent:1;// 指定時刻毎の実行マクロ有り無し	(data[3][])
	unsigned short nAlarmOn:1;	// アラームON時の実行マクロ有り無し (data[4][])
	unsigned short nAlarmOff:1; // アラームOFF時の実行マクロ有り無し(data[5][])
	unsigned short xxx:10;		// 予約(0固定)
#else /* SH系 (上位から)*/
	unsigned short xxx:10;		// 予約(0固定)
	unsigned short nAlarmOff:1; // アラームOFF時の実行マクロ有り無し(data[5][])
	unsigned short nAlarmOn:1;	// アラームON時の実行マクロ有り無し (data[4][])
	unsigned short nTimeEvent:1;// 指定時刻毎の実行マクロ有り無し	(data[3][])
	unsigned short nCyclic:1;	// 定周期実行マクロ有り無し			(data[2][])
	unsigned short nUnLoad:1;	// Project Unload時のマクロ有り無し (data[1][])
	unsigned short nLoad:1;		// Project Load時のマクロ有り無し	(data[0][])
#endif /* CPU_BIGEND */
	ULONG ulCyclicTime;			// 定周期実行マクロ実行間隔(ms)
	short nHour;				// 指定時刻毎の実行マクロの時間(0-23)
	short nMinute;				// 指定時刻毎の実行マクロの分(0-59)
	ULONG ulInterval;			// 指定時刻毎の実行マクロ実行間隔(min)
	unsigned short	nValueMacro;	// [NSV6.1]値変化時マクロ1-5の設定有無(RUN未使用)
	unsigned short	nValueComp;		// [NSV6.1]値比較マクロ1-5の設定有無(RUN未使用)
	unsigned short	nTriggerMacro;	// [NSV6.1]トリガマクロ設定有無
	unsigned short	nValueChange;	// [NSV6.1]値変化時マクロ1-5の有無
	unsigned short	nValueSame;		// [NSV6.1]値 = 設定致マクロ1-5の有無
	unsigned short	nValueUp;		// [NSV6.1]値 > 設定致マクロ1-5の有無
	unsigned short	nValueDown;		// [NSV6.1]値 < 設定致マクロ1-5の有無
	short dummy[3];				// 予約(0固定) [NSV6.1]10->3
	PANEL_MACRO data[8][2];		// マクロ  0-5を使用 [][0]:Text [][1]:Object
}PROJECT_MACRO,*PPROJECT_MACRO;

typedef struct _PAGE_MACRO {
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short nLoad:1;		// Project Load時のマクロ有り無し	(data[0][])
	unsigned short nUnLoad:1;	// Project Unload時のマクロ有り無し (data[1][])
	unsigned short nCyclic:1;	// 定周期実行マクロ有り無し			(data[2][])
	unsigned short xxx:13;		// 予約(0固定)
#else /* SH系 (上位から)*/
	unsigned short xxx:13;		// 予約(0固定)
	unsigned short nCyclic:1;	// 定周期実行マクロ有り無し			(data[2][])
	unsigned short nUnLoad:1;	// Project Unload時のマクロ有り無し (data[1][])
	unsigned short nLoad:1;		// Project Load時のマクロ有り無し	(data[0][])
#endif /* CPU_BIGEND */
	ULONG ulCyclicTime;			// 定周期実行マクロ実行間隔(ms)
	short dummy[3];				// 予約(0固定)
	PANEL_MACRO data[4][2];		// マクロ  0-2を使用 [][0]:Text [][1]:Object
}PAGE_MACRO,*PPAGE_MACRO;

// [NSV6.1] プロジェクトトリガ設定
// [NSV611] ﾌﾟﾛｼﾞｪｸﾄﾄﾘｶﾞﾏｸﾛ数変更対応
typedef struct _PROJECT_TRIGER_INFO {
	unsigned short	nTiming;		// トリガマクロ1-5のON時動作 0:ON時に実行しない 1: ON時に実行する
	ADDRESS_NUM addrTrigger[5];		// トリガ１～5用アドレス
	ADDRESS_NUM addrValueChage[5];	// 値変化時マクロ１～5用アドレス
	unsigned short	nDataType[5];	// 格納形式 格納形式(0-9)
	ADDRESS_NUM addrCompValue[5];	// 値変化時マクロ1～5用設定値
	PANEL_MACRO dataTrigger[5][2];		// トリガマクロマクロ[][0]:Text、[][1]:Object
	PANEL_MACRO dataValueChange[5][2];	// 値変化時1-5,値=設定値マクロ1-5,値>設定値マクロ1-5,値<設定値マクロ1-5
										// マクロマクロ[][0]:Text、[][1]:Object
	PANEL_MACRO dataValueSame[5][2];	// 値=設定値マクロ1-5,値=設定値マクロ1-5,値>設定値マクロ1-5,値<設定値マクロ1-5
										// マクロマクロ[][0]:Text、[][1]:Object
	PANEL_MACRO dataValueUp[5][2];		// 値>設定値マクロ1-5,値=設定値マクロ1-5,値>設定値マクロ1-5,値<設定値マクロ1-5
										// マクロマクロ[][0]:Text、[][1]:Object
	PANEL_MACRO dataValueDown[5][2];	// 値<設定値マクロ1-5,値=設定値マクロ1-5,値>設定値マクロ1-5,値<設定値マクロ1-5
										// マクロマクロ[][0]:Text、[][1]:Object
} PROJECT_TRIGER_INFO, * PPROJECT_TRIGER_INFO;

// 図形関連定義
#define MAX_SHAPE_POINTS	1024	// 多角形・連続直線の最大点数
#define LINE_RIGHTUP	1			// 右上がり直線
#define LINE_RIGHTDOWN	0			// 右下がり直線
#define SHAPE_DEF_FNAME TEXT("ShapeDef.dat")

/* Ver5 機能改善編(太線・面取り対応) 2003.07.3 Start */
// 線スタイル
#define LINE_TYPE_SOLID			0	/// 実線
#define LINE_TYPE_DOTTED		1	/// 破線
#define LINE_TYPE_BROKEN		2	/// 点線
#define LINE_TYPE_1DOT_CHAIN	3	/// 1点鎖線
#define LINE_TYPE_2DOT_CHAIN	4	/// 2点鎖線

// 面取り方法
#define RCUT_TYPE_NONE			0	/// 無し
#define RCUT_TYPE_ROUND			1	/// 角丸
#define RCUT_TYPE_CUT			2	/// カット
/* Ver5 機能改善編(太線・面取り対応) 2003.07.3 End */

///[NSV620] 2004.11.02
///矢印関連の定義
#define PANEL_ALLOW_LENGTH		8	/// 矢印の長さ
#define PANEL_ALLOW_ANGLE		30	/// 矢印の角度

typedef struct _PANEL_SHAPE_PARA {
	BYTE bPenWidth;			// 線の幅
	BYTE bPenPattern;		// 線パターン
	WORD wFgColor;			// 前景色
	WORD wBkColor;			// 背景色(塗りつぶしパターン指定時)
	short nPenColor;		// 線の色(-1:外枠無し)
	short nFill;			// 塗りつぶしパターン(-1:塗りつぶし無し)
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short n3D:1;			// 3D表示有り無し
	unsigned short nShadow:1;		// 影有り無し
	unsigned short nOptWidth:5;		// 3Dの幅/影の幅 (0=無し)
	unsigned short n3DOutline:1;	// 3Dの枠線有り無し
	unsigned short nShadowDir:3;	// 影の位置 (0:左上 1:右上 2:左下 3:右下 4-7:空き)
	unsigned short nRCut:2;			// NSV5:面取り設定 (0:無し 1:扇型 2:カット)
	//unsigned short xxx:2;			// 空き
	unsigned short nUnder:1;		// RUN用(自部品より下の部品描画用) [NSV700] 2007.01.19
	unsigned short xxx:1;			// 空き
	unsigned short nOverlap:1;		// RUN用(重なりﾁｪｯｸ用)
#else /* SH系 (上位から)*/
	unsigned short nOverlap:1;		// RUN用(重なりﾁｪｯｸ用)
	unsigned short xxx:1;			// 空き
	unsigned short nUnder:1;		// RUN用(自部品より下の部品描画用) [NSV700] 2007.01.19
	unsigned short nRCut:2;			// NSV5:面取り設定 (0:無し 1:扇型 2:カット)
	unsigned short nShadowDir:3;	// 影の位置 (0:左上 1:右上 2:左下 3:右下 4-7:空き)
	unsigned short n3DOutline:1;	// 3Dの枠線有り無し
	unsigned short nOptWidth:5;		// 3Dの幅/影の幅 (0=無し)
	unsigned short nShadow:1;		// 影有り無し
	unsigned short n3D:1;			// 3D表示有り無し
#endif /* CPU_BIGEND */
	BYTE bOptCol1;			// Option色1  3D:左上
	BYTE bOptCol2;			// Option色2  3D:右下
	BYTE bOptCol3;			// Option色3  3D:枠の色
	BYTE bOptCol4;			// Option色4  影の色
	short nRCutSize;		// NSV5:面取りのサイズ（半径）
	short wType;			// NSV62:PANEL_DATAのwTypeをｾｯﾄする
}PANEL_SHAPE_PARA,*PPANEL_SHAPE_PARA;

typedef struct _PANEL_SHAPE_LINE {
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short nDirection:1;		// line 0:右下がり 1:右上がり
	unsigned short nArrowDirection:1;	// 矢印の向き 0:左 1:右
	unsigned short nArrow:4;			// 0:直線 1- 矢印Type
	unsigned short nnn:10;				// 予約
#else /* SH系 (上位から)*/
	unsigned short nnn:10;				// 予約
	unsigned short nArrow:4;			// 0:直線 1- 矢印Type
	unsigned short nArrowDirection:1;	// 矢印の向き 0:左 1:右
	unsigned short nDirection:1;		// line 0:右下がり 1:右上がり
#endif /* CPU_BIGEND */
} PANEL_SHAPE_LINE,*PPANEL_SHAPE_LINE;

///[NSV620] 2004.10.21
///矢印図形構造体
typedef struct _PANEL_SHAPE_ALLOW {		/* 26byte */
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short	nStart:2;			// 始点位置
										//	0:左上,1:左下,2:右下,3:右上
	unsigned short	nAllowStyle:2;		// 矢印スタイル
										//	0:矢印なし,1:始点矢印,2:終点矢印,3:両端矢印
	unsigned short	xxx:12;				// 予約
#else /* SH系 (上位から)*/
	unsigned short	xxx:12;				// 予約
	unsigned short	nAllowStyle:2;		// 矢印スタイル
										//	0:矢印なし,1:始点矢印,2:終点矢印,3:両端矢印
	unsigned short	nStart:2;			// 始点位置
										//	0:左上,1:左下,2:右下,3:右上
#endif /* CPU_BIGEND */
	point			pts[6];				// 点							　pts[0]
										//	[0]:始点					　／＼
										//	[1]:終点				pts[2] │ pts[3]
										//	[2]:矢印1(始点1)			　 │
										//	[3]:矢印1(始点2)			　 │
										//	[4]:矢印2(終点1)			　 │
										//	[5]:矢印2(終点2)		pts[4] │ pts[5]
										//								　＼／
										//								　pts[1]
}PANEL_SHAPE_ALLOW, *PPANEL_SHAPE_ALLOW;

typedef struct _PANEL_SHAPE_DATA {
	void *p;				// free
	PANEL_SHAPE_LINE is_line;// line
	struct is_arc	is_arc; // arc ,pie
	poly is_poly;			// polygon,lines
}PANEL_SHAPE_DATA,*PPANEL_SHAPE_DATA;

typedef struct _PANEL_SHAPE {
	WORD wVersion;			// 図形のバージョン
	PANEL_SHAPE_PARA para;	// 図形パラメータ
	union SHAPE_DATA{ /* 34byte */
		PANEL_SHAPE_DATA data;			// 矩形,円,楕円,直線,円弧,多角形,扇型,連続直線
		PANEL_SHAPE_ALLOW allow;		// 矢印 [NSV620] 2004.10.21
	} shape_data;
}PANEL_SHAPE,*PPANEL_SHAPE;
//	VER3 <--


//	システムデータ構造体
// 注意)ﾌﾟﾛｼﾞｪｸﾄﾌｧｲﾙで使用の構造体のため大きさは変更しないようにしてください
typedef struct _PANEL_SYSTEM {
	WORD wRunWindow;							//	RUNのWindowsサイズ(0:全画面 1:ウィンドウ 2:最大)
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short nMenu:1;						//	1:メニュー表示
	unsigned short nTitle:1;					//	1:タイトル表示
	unsigned short nStatus:1;					//	1:ステータス表示
	unsigned short nToolBar:1;					//	1：ツールバー表示
	unsigned short xxx:12;						//	予約(0)
#else /* SH系 (上位から)*/
	unsigned short xxx:12;						//	予約(0)
	unsigned short nToolBar:1;					//	1：ツールバー表示
	unsigned short nStatus:1;					//	1:ステータス表示
	unsigned short nTitle:1;					//	1:タイトル表示
	unsigned short nMenu:1;						//	1:メニュー表示
#endif /* CPU_BIGEND */
	WORD wLangNum;								//	対応言語数
	WORD wLogNum;								//	ログ件数	(not used)
	WORD wLogFileNum;							//	ログファイル数	(not used)
#ifdef _UNICODE
	TCHAR szLangName[MAX_LANGUAGE][MAX_LANGUAGE_COMMENT];	//	言語の説明
#else	//_UNICODE
    TCHAR szLangName[MAX_LANGUAGE][MAX_LANGUAGE_COMMENT*2];   //  言語の説明
#endif	//_UNICODE
	long lCB;									//	システム共有メモリAddr
	long lCW;									//	システム共有メモリAddr
	long lCBMin;								//	INTAPANELアクセスCB
	long lCBMax;								//	INTAPANELアクセスCB
	long lCWMin;								//	INTAPANELアクセスCW
	long lCWMax;								//	INTAPANELアクセスCW
	WORD wVsmemInterval;						//	共有メモリ通信間隔ms
	WORD wCommInterval;							//	メッセージ通信間隔ms
	ULONG ulMsgCommTime;						//	メッセージ通信タイムアウト(sec)
	ULONG ulMsgTrnsTime;						//	メッセージ処理タイムアウト(sec)
	ULONG ulVsmemRetry;							//	共有メモリリトライ回数
	RECT rectWindow;							//	RUNウィンドウサイズ
	WORD wStartScreen;							//	起動時画面番号

	unsigned short nChkType:8;					//	0:ｱｸﾃｨﾌﾞな画面のみ 1:全ての画面 2:画面保存時に実行
	unsigned short nChkOpen:1;					//	1:ﾁｪｯｸ完了時ｴﾗｰﾍﾟｰｼﾞを開く
	unsigned short nChkFlg_xxx:7;				//	予備
	unsigned short nChkItem;					//	ﾁｪｯｸ項目*10+予備

	BYTE bTouchAreaXlen;						//	Touch反応ポイント横幅
	BYTE bTouchAreaYlen;						//	Touch反応ポイント高さ
	BYTE bTouchAreaXoff;						//	Touch反応ポイントX座標
	BYTE bTouchAreaYoff;						//	Touch反応ポイントY座標
	WORD wAlarmRecord;							//	Alarm record数
	WORD wEventRecord;							//	Event record数
	WORD wAlarmFiles;							//	Alarm File 数(0:ﾘﾝｸﾞ無し 1:ﾘﾝｸﾞ有り)
	WORD wOpeLogRecord;							//	操作ﾛｸﾞ record数
	WORD wOpeLogFiles;							//	操作ﾛｸﾞ File 数(0:ﾘﾝｸﾞ無し 1:ﾘﾝｸﾞ有り)
	WORD wErrLogRecord;							//	Errorﾛｸﾞ record数
	WORD wErrLogFiles;							//	Errorﾛｸﾞ File 数(0:ﾘﾝｸﾞ無し 1:ﾘﾝｸﾞ有り)
	BYTE bCCode;								///< [NSV4]文字コード(0:マルチバイト 1:ユニコード) Ver4 多言語対応 2002.12.10
	BYTE nCsvForm;								///< [NSV5]CSVﾌｫｰﾏｯﾄ形式(0:縦軸ｱﾄﾞﾚｽ/1:縦軸時間) 2003.08.12 機能改善
	BYTE nCsvTimeForm;							///< [NSV6]CSV時刻ﾌｫｰﾏｯﾄ形式(0:時刻/1:経過時刻) 2004.03.03 ﾃﾞｰﾀﾛｸﾞ機能強化
	BYTE bDummy[7];								///< 拡張用(未使用 全0)
}PANEL_SYSTEM, *PPANEL_SYSTEM;


//	単位構造体
typedef struct _PANEL_UNIT {
	WORD wId;									//	単位ID
#ifdef _UNICODE
	TCHAR szUniName[UNIT_LEN+1];				//	単位文字列
#else	//_UNICODE
    TCHAR szUniName[(UNIT_LEN+1)*2];                //  単位文字列
#endif	//_UNICODE
	NUM_NUM numProp;							//	倍率用
	NUM_NUM numOfst;							//	オフセット用
}PANEL_UNIT, *PPANEL_UNIT;


///	 動画データ構造体(各動画毎)
typedef union _PANEL_CONTENTS {
	VOID *vContents;
	PPANEL_TABLE ppnlTable;						///<  表動画データ
	PPANEL_FRAME ppnlFrame;						///<  フレーム動画データ
	PPANEL_TABLE_USER ppnlTableUser;			///<  表USER動画データ
	PPANEL_FRAME_USER ppnlFrameUser;			///<  フレームUSER動画データ
	PPANEL_USER ppnlUser;						///<  ユーザ定義動画データ
	PPANEL_TABLE_RUN ppnlTableRun;				///<  表動画データ
	PPANEL_FRAME_RUN ppnlFrameRun;				///<  フレーム動画データ
	PPANEL_TABLE_USER_RUN ppnlTableUserRun;		///<  表USER動画データ
	PPANEL_FRAME_USER_RUN ppnlFrameUserRun;		///<  フレームUSER動画データ
	PPANEL_USER_RUN ppnlUserRun;				///<  ユーザ定義動画データ
	// VER3 -->
	PPANEL_SHAPE ppnlShape;						///< 図形
	// VER3 <--
}PANEL_CONTENTS, PPANEL_CONTENTS;

///////////////////////////////////////////////////////////////////////////////////////////////////////
/// 部品重なり情報構造体 [NSV810] 画面切換性能改善対応時に追加
/// PANEL_DATAの後ろに部品重なりがあれば重なりデータ分追加される
typedef struct _PANEL_OVERLAP_PARTS {
	WORD	wStructSize;							// 本構造体のサイズ
	WORD	wOnOverlapNum;							// 自部品上に重なりがある部品の個数(0-3000)
	WORD	wUnderOverlapNum;						// 自部品下に重なりがある部品の個数(0-3000)
	WORD	*pOnOverlapArrayNo;						// 自部品上に重なりがある部品配列番号情報
	WORD	*pUnderOverlapArrayNo;					// 自部品下に重なりがある部品配列番号情報
}PANEL_OVERLAP_PARTS,*PPANEL_OVERLAP_PARTS;

/// RUN用部品重なり情報構造体 [NSV810] 画面切換性能改善対応時に追加
typedef struct _PANEL_OVERLAP_PARTS_RUN {
#ifdef	CPU_BIGEND
	unsigned short	nMaster:1;						// シートの部品かどうかのフラグ(0:画面,1:ｼｰﾄ)
	unsigned short	nFrame:1;						// フレーム部品かどうかのフラグ(0:通常の部品,1:フレーム)
	unsigned short	nTable:1;						// 表部品かどうかのフラグ(0:通常の部品,1:表)
	unsigned short	ndummy:13;						// 予約
#else
	unsigned short	ndummy:13;						// 予約
	unsigned short	nFrame:1;						// フレーム部品かどうかのフラグ(0:通常の部品,1:フレーム)
	unsigned short	nTable:1;						// 表部品かどうかのフラグ(0:通常の部品,1:表)
	unsigned short	nMaster:1;						// シートの部品かどうかのフラグ(0:画面,1:ｼｰﾄ)
#endif

	WORD			wOnOverlapNum;					// 自部品上に重なりがある部品の個数(0-3000)
	WORD			wUnderOverlapNum;				// 自部品下に重なりがある部品の個数(0-3000)
	PPANEL_OVERLAP_PARTS pOverLap;					// 重なり描画情報
	PWORD			pOnOverlapArrayNo;				// 自部品上に重なりがある部品配列番号情報
	PWORD			pUnderOverlapArrayNo;			// 自部品下に重なりがある部品配列番号情報

	WORD			nDispIndex;						// 自部品の描画インデックス位置

}PANEL_OVERLAP_PARTS_RUN,*PPANEL_OVERLAP_PARTS_RUN;


///	 動画構造体
/**
* <選択中フラグ=nSelected と タッチカウンタ=cDownUpの複合条件について> \n
*	・タッチカウンタが0→1に変化し、ONイベントを部品に通知した場合にnSelectedフラグがONする \n
*	  タッチカウンタが1→0に変化し、nSelectedフラグがON場合にnSelectedフラグをOFFにして部品にOFFイベントを通知する \n
*	・デバイス登録時にタッチカウンタが0であればnSelectedフラグを初期化する\n
*	・以下の条件の場合には選択中フラグとタッチカウンタをセットする\n
*	  1)フレーム切り替え発生時ON中のボタンをOFFしてnSelectedとcDownUpに0をセット\n
*	  2)表やテーブルに自体に対するOFFイベントの場合はnSelectedに0をセットして中の部品へOFF通知する\n
*	  3)パスワード設定時にOFFイベントが上がるように強制OFFイベント発行時はnSelectedを1にセット\n
*		パスワード入力のキャンセル時にてnSelectedとcDownUpに0をセット
*/
typedef struct _PANEL_DATA {
	WORD wType;									//	動画のタイプ
	WORD wID;									//	動画のID(画面毎に一意)
	rect rBounds;								//	動画の位置と大きさ
	WORD wKey;									//	キー番号
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short wGroupIndex:8;				//	ラジオグループ番号
	unsigned short zzz		  :8;				//	予約(0固定)
#else /* SH系 (上位から)*/
	unsigned short zzz		  :8;				//	予約(0固定)
	unsigned short wGroupIndex:8;				//	ラジオグループ番号
#endif /* CPU_BIGEND */
	WORD wFlickerIndex;							//	フリッカ番号
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short nPassword:5;					//	パスワード番号
	unsigned short nSelected:1;					//	1:選択中
	unsigned short nCursor:1;					//	1:カーソル表示中(ラン)
	unsigned short nInput:1;					//	1:入力中(ラン)
	unsigned short nChanged:1;					//	1:変化フラグ(ラン)
	unsigned short nDisped:1;					//	1:表示中(ラン)
	unsigned short nBlink:1;					//	1:フリッカON
	unsigned short nTabled:1;					//	1:表内部部品
	unsigned short nChangedBlink:1;				//	1:フリッカ変化(ラン)
	unsigned short nChangedBar:1;				//	1:リストバー変化(ラン)

//	VER2	--->
	unsigned short nMaster:1;					//	1:マスタページ部品
	unsigned short nInitDll:1;					//	予約(0)
//	VER2	<---
#else /* SH系 (上位から)*/
	unsigned short nInitDll:1;					//	予約(0)
	unsigned short nMaster:1;					//	1:マスタページ部品
	unsigned short nChangedBar:1;				//	1:リストバー変化(ラン)
	unsigned short nChangedBlink:1;				//	1:フリッカ変化(ラン)
	unsigned short nTabled:1;					//	1:表内部部品
	unsigned short nBlink:1;					//	1:フリッカON
	unsigned short nDisped:1;					//	1:表示中(ラン)
	unsigned short nChanged:1;					//	1:変化フラグ(ラン)
	unsigned short nInput:1;					//	1:入力中(ラン)
	unsigned short nCursor:1;					//	1:カーソル表示中(ラン)
	unsigned short nSelected:1;					//	1:選択中
	unsigned short nPassword:5;					//	パスワード番号
#endif /* CPU_BIGEND */

	WORD wTableID;								//	表内部部品時は表ID、グループ内部品時はグループID(VER3)
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short nExtDraw:1;					//	拡張用(1:拡張描画あり)
	unsigned short nExtType:4;					//	拡張用(枠の種類)
	unsigned short nExtFat:3;					//	拡張用(枠の大きさ)
	unsigned short nErr:1;						//	1:エラーあり
	unsigned short nOnOff:1;					//	0:PB OFF 1:PB ON
// VER3-->
	unsigned short nOpeLog:1;					//	操作ログ(0:無 1:有)
	unsigned short nInputMode:1;				//	数値文字入力モード(0:RUNの入力ﾓｰﾄﾞと同じ 1:いつも直接入力)
	unsigned short nAtDraw:1;					//	[NSV810]自部品先書きフラグ（0：しない、1:する）
	unsigned short nOverlap:1;					//	[NSV810]自部品重なり情報有無（0：なし、1:あり）
	unsigned short yyy:2;						//	予約(0)
// VER3<--
#else /* SH系 (上位から)*/
	unsigned short yyy:2;						//	予約(0)
	unsigned short nOverlap:1;					//	[NSV810]自部品重なり情報有無（0：なし、1:あり）
	unsigned short nAtDraw:1;					//	[NSV810]自部品先書きフラグ（0：しない、1:する）
	unsigned short nInputMode:1;				//	数値文字入力モード(0:RUNの入力ﾓｰﾄﾞと同じ 1:いつも直接入力)
	unsigned short nOpeLog:1;					//	操作ログ(0:無 1:有)
	unsigned short nOnOff:1;					//	0:PB OFF 1:PB ON
	unsigned short nErr:1;						//	1:エラーあり
	unsigned short nExtFat:3;					//	拡張用(枠の大きさ)
	unsigned short nExtType:4;					//	拡張用(枠の種類)
	unsigned short nExtDraw:1;					//	拡張用(1:拡張描画あり)
#endif /* CPU_BIGEND */
	PANEL_CONTENTS pnlContents;					//	動画毎の実データポインタ

//	VER2	--->
#ifdef _UNICODE
	WCHAR szPartsName[MAX_PARTSDLL_NAME+1]; //DLLの識別名
#else	//_UNICODE
	TCHAR szPartsName[(MAX_PARTSDLL_NAME+1)*2];	//DLLの識別名
#endif	//_UNICODE
	ULONG ulSizeOfData;//pdataのサイズ ファイル上はこの構造体の後に続きます

	short nVersion;								//部品バージョン
#ifdef _LINUX
	short cDownUp;								// タッチカウントに使用 00.11.20 K.Konomi char -> short
	short cDownUpOrg;							// [NSV700]ディレイ前のタッチカウント保持に使用
	void* pOverLapParts;		// [NSV810]画面切換高速化対応部品重なり情報のポインタ
	WORD wSheetNo;                          	///< todo. [APT15-021]操作ログシート対応（予約2ByteをシートNo格納用に使用する）
//===================================
// [NSV3 Porting]//added for confirming part is touched while dragging the mouse
//===================================
#ifdef _LINUX
	bool bTouchCheck;
#endif /*_LINUX*/
//===================================
// [NSV3 Porting]//added for confirming part is touched while dragging the mouse
//===================================
#ifdef _LINUX	
	bool bMovedOnWndow;
#endif /*_LINUX*/	
#else /* _LINUX */
	char cReserve[10];							// 予約(0)
#endif /* _LINUX */
//	VER2	<---
}PANEL_DATA, *PPANEL_DATA;





typedef struct _PANEL_MESSAGE{
	WORD wVersion;				//バージョン
	int lItemNum;				//登録点数(200)
	int lang;					//言語数 1～16
	PANEL_FONT pFont[16];		//言語数分確保
} PANEL_MESSAGE,*PPANEL_MESSAGE;

//	メッセージテーブル文字列構造体
typedef struct _PANEL_MESSAGE_CAPTION {
	WORD wTitleLen;								//	タイトル長
	WORD wMessageLen;							//	メッセージ長
	TCHAR *pszTitle;							//	タイトル
	TCHAR *pszMessage;							//	メッセージ
} PANEL_MESSAGE_CAPTION, *PPANEL_MESSAGE_CAPTION;

//	メッセージテーブル構造体(BLDR/RUN共通)
typedef struct _PANEL_MESSAGE_TABLE {
	WORD wMessageID;							//	メッセージID
	BYTE bType;									//	予約(0)
	BYTE bIcon;									//	アイコン種類
	BYTE bButton;								//	ボタン種類(予約:4)
	BYTE bDfltButton;							//	デフォルトボタン
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short nLang		: 8;			//	言語数
	unsigned short xxx			: 8;			//	予約(0)
#else /* SH系 (上位から)*/
	unsigned short xxx			: 8;			//	予約(0)
	unsigned short nLang		: 8;			//	言語数
#endif /* CPU_BIGEND */
	char yyy[6];								//	予約(0)
	PANEL_MESSAGE_CAPTION pCaption[MAX_LANGUAGE];			//	キャプション
} PANEL_MESSAGE_TABLE, *PPANEL_MESSAGE_TABLE;

/////////////////////////////////////////////////////////////////////////////////////
//	アラーム／イベント保持情報構造体 size=12Byte
// [NSV800] 松下PDP対応版で新規追加
typedef struct _ALARM_MAINTE_INFO {
	WORD	wStartScreen;			// 起動画面番号（０～３９９９）
	WORD	wPageNo;				// 画面番号（０～３９９９）
	WORD	wID;					// 部品ID（０～１０２４）
	short	nSelect;				// 行番号（０～４９９９)
	short	nTop;					// スクロール行番号（０～）
	WORD	wItemID;				// アラーム／イベントID番号（０～４９９９）
} ALARM_MAINTE_INFO, *PALARM_MAINTE_INFO;


/////////////////////////////////////////////////////////////////////////////////////
//	システム共通設定用ファンクションキー保持情報構造体 size=36Byte
// [NSV810] NS15対応版で新規追加※SYSTEM.INIに格納されいてるので起動時読み込みここに展開する
typedef struct _PANEL_FUNCTIONKEY_INFO {
	ADDRESS_NUM addrFunctionKey[MAX_SYS_FUNC_KEY];		// ファンクションキー用アドレス
} PANEL_FUNCTIONKEY_INFO, *PPANEL_FUNCTIONKEY_INFO;



/////////////////////////////////////////////////////////////////////////////////////
//	NSランタイム情報
// [NSR] NS本体では未使用領域（ダミーデータで埋めておく）
typedef struct _PANEL_WIN_RUNTIME {
	BYTE	dummy[2048];
} PANEL_WIN_RUNTIME;

typedef struct _PANEL_COMMON_PROJECT {
	union{
		WORD	wd;
		struct	bPopFlag_ {
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
			unsigned short	bUserKeypadLevel1:1;		//レベル1のポップアップ画面使用有無 (0:システム標準キーパッド/1:ユーザPOPUP画面)
			unsigned short	bUserKeypadLevel2:1;		//レベル2のポップアップ画面使用有無 (0:システム標準キーパッド/1:ユーザPOPUP画面)
			unsigned short	bUserKeypadLevel3:1;		//レベル3のポップアップ画面使用有無 (0:システム標準キーパッド/1:ユーザPOPUP画面)
			unsigned short	bUserKeypadLevel4:1;		//レベル4のポップアップ画面使用有無 (0:システム標準キーパッド/1:ユーザPOPUP画面)
			unsigned short	bUserKeypadLevel5:1;		//レベル5のポップアップ画面使用有無 (0:システム標準キーパッド/1:ユーザPOPUP画面)
			unsigned short	bIndirectPassword:1;		//パスワード間接指定フラグをRUN起動時にSYSTEM.INIから取得し保持する(0：間接指定を使用しない/1：間接指定)[NS] 2014.09.16 パスワードの間接指定対応
			unsigned short	xxx:10;						//(予約)
#else
			unsigned short	xxx:10;						//(予約)
			unsigned short	bIndirectPassword:1;		//パスワードレベル間接指定フラグをRUN起動時にSYSTEM.INIから取得し保持する(0：間接指定を使用しない/1：間接指定)[NS] 2014.09.16 パスワードの間接指定対応
			unsigned short	bUserKeypadLevel5:1;		//レベル5のポップアップ画面使用有無 (0:システム標準キーパッド/1:ユーザPOPUP画面)
			unsigned short	bUserKeypadLevel4:1;		//レベル4のポップアップ画面使用有無 (0:システム標準キーパッド/1:ユーザPOPUP画面)
			unsigned short	bUserKeypadLevel3:1;		//レベル3のポップアップ画面使用有無 (0:システム標準キーパッド/1:ユーザPOPUP画面)
			unsigned short	bUserKeypadLevel2:1;		//レベル2のポップアップ画面使用有無 (0:システム標準キーパッド/1:ユーザPOPUP画面)
			unsigned short	bUserKeypadLevel1:1;		//レベル1のポップアップ画面使用有無 (0:システム標準キーパッド/1:ユーザPOPUP画面)
#endif
		} bt;
	} PopFlag;

	WORD			nPasswordPopupPage[PASSWORD_MAX];		//パスワード入力用ポップアップ画面番号(0～3999:ユーザ指定ポップアップ画面番号）

} PANEL_COMMON_PROJECT;

/////////////////////////////////////////////////////////////////////////////////////
//	プロジェクトファイル構造体
typedef struct _PROJECT_FILE {
	DWORD dwProjectID;								//	ファイルID=0x08270943
	WORD wProjectVer;								//	ファイルバージョン
	ULONG ulHeaderSize;								//	ヘッダ構造体サイズ
#ifdef _UNICODE
	TCHAR szComment[PROJECT_COMMENT_SIZE+1];		//	プロジェクトコメント
	TCHAR szPassword[PASSWORD_MAX][PASSWORD_LEN+1]; //	パスワード
#else	//_UNICODE
    TCHAR szComment[(PROJECT_COMMENT_SIZE+1)*2];        //  プロジェクトコメント
    TCHAR szPassword[PASSWORD_MAX][(PASSWORD_LEN+1)*2]; //  パスワード
#endif	//_UNICODE
	PANEL_SYSTEM pnlSystem;							//	システムデータ
	LOCAL_DEVICE_LIST localDevice[CM_MAX];			//	登録CMの情報

	short nSystemValueValid;						//	1:システムCB/CW有効
	char cSystemCB[MAX_SYSTEM_CB*2];				//	システムCB値(*2は予備)
	short nSystemCW[MAX_SYSTEM_CB*2];				//	システムCW値(*2は予備)
	PANEL_USER_PROJECT pupUser[PROJECT_USER_DLL];	//	プロジェクトユーザDLL
	short nMouseHide;								//	1:ﾏｳｽ消す
	unsigned short nEndFocus : 1;					//	0:はい / 1:いいえ
	unsigned short nXXX : 10;						//	0:はい / 1:いいえ
	unsigned short nHotKeySet:1;					//	0:ホットキー設定無し 1:あり
	unsigned short nShapeLineSize:1;				//	0:図形の線の太さ無し 1:あり
	unsigned short nShapePattern:1;					//	0:図形塗りつぶしパターン無し 1:あり
	unsigned short nNotSmemUsed:1;					//	0:共有メモリあり 1:無し
	unsigned short nValidCtrlFlag:1;				//	0:有効・無効フラグ無し 1:あり
	unsigned char cDefaultColors[32];				//	よく使う色 15色しか使いません
	unsigned short nColorDialogType : 1;			//	0:よく使う色 1:256カラー
	unsigned short XXX_nPropertyDialog : 1;			//	未使用!!  1:貼付け後すぐにプロパティダイアログを開く
	unsigned short nOverlapParts : 1;				//	0:部品の重なり許可 1:重なり禁止
	unsigned short XXX_nDeleteCheck : 1;			//	未使用!!  0:削除確認無し 1:削除確認付き
	unsigned short XXX_nSmallID:1;					//	未使用!!  ID付き表示のフォント 0:Notmal 1:Small
	unsigned short nHighLevelSet:1;					//	プロパティ設定の高度な設定有り(1)/無し(0)
	unsigned short nAlarmSet:2;						//	アラーム機能有り(1=標準)/無し(0)
	unsigned short nLogSet:2;						//	データログ機能有り(1=標準)/無し(0)
	unsigned short nDblockSet:2;					//	データブロック機能有り(1=標準)/無し(0)
	unsigned short nSpFont:2;						//	0:True Type Fontのみ 1:ラスタフォントのみ 2:Both
	unsigned short nPrjUnload:1;					//	Project Unload Macro有り(1)/無し(0)
	unsigned short nTouchArea:1;					//	Touch反応ﾎﾟｲﾝﾄ指定有り(1)/無し(0)
	long lDefaultSizeX;								//	画面サイズデフォルト 横
	long lDefaultSizeY;								//	画面サイズデフォルト 縦

#ifdef _UNICODE
	TCHAR szExeNameTextEditor[260];					//	テキストエディタのパス
	TCHAR szExeNameImageEditor[260];				//	イメージエディタのパス
#else	//_UNICODE
	TCHAR szExeNameTextEditor[260*2];                 //  テキストエディタのパス
	TCHAR szExeNameImageEditor[260*2];                //  イメージエディタのパス
#endif	//_UNICODE
	ULONG nNowLang;									//	言語NO.
	short nDefaultBGColor;							//	デフォルト背景色
	short sSetSelect;								//	Sheetページ適用情報作成済み(1:済み)
	short sSelect[PAGE_MAX_IN_PROJECT_V2];			//	Sheetページ適用情報
	ADDRESS_NUM addressDef[2];						//	デフォルト通信アドレス
	long lDefaultPopupSizeX;						// Popup画面サイズデフォルト 横
	long lDefaultPopupSizeY;						// Popup画面サイズデフォルト 縦
	ULONG ulPopupAttr[4096/32];						// Popup画面属性
	long lPageMax;									// 画面ページの最大数
	PROJECT_MACRO dMacro;							// マクロデータ
	ULONG ulMacroDevSize[16];						// マクロローカル変数の点数
													// 0:B 1:W 2:D 3:F 4:S 5-15:未使用
	short sSheetSelect[4000-PAGE_MAX_IN_PROJECT_V2];	// Sheetページ適用情報(256P以降)
	WORD wPartsMax;									// 部品最大数（表・ﾌﾚｰﾑ内は含まない）
	WORD wAllPartsMax;								// 部品最大数（表・ﾌﾚｰﾑ内は含む）
	short nLogMax;									// データログ、操作ログ最大容量(Kbytes) (0> 制限無し)
	short nScreenSaveType;							// 画面イメージファイル保存方法
	short nSumCheckType;							// サムチェックの実行方法(0:しない 1:ﾌﾟﾛｼﾞｪｸﾄﾛｰﾄﾞ時一括 2:画面ﾛｰﾄﾞ時)
	DWORD dwBldMajorVersion;						// 作成されたビルダのファイルバージョン(Major)
	DWORD dwBldMinorVersion;						// 作成されたビルダのファイルバージョン(Minor)
	PROJECT_TRIGER_INFO ProjTrigerInfo2;			/// [NSV6.1]プロジェクトトリガマクロ設定情報(6～10)
	PANEL_WIN_RUNTIME cWinInfo;						/// [NSR] : NS本体では前詰め
	PANEL_COMMON_PROJECT PnlCommonProject;			/// [NSV900]パスワードキーボード改善
	unsigned char page_flags[PAGE_MAX_IN_PROJECT/8];/// [NSV700]画面有無ﾌﾗｸﾞ(4000画面分)
	ALARM_MAINTE_INFO	AlarmMaintInfo;				/// [NSV800]アラーム/イベント保持情報(12Byte)
	PANEL_FUNCTIONKEY_INFO FunctionKeyInfo;			/// [NSV810]システム共通設定用イネーブルキー情報(36byte)
	char xxx[2314];									/// 予約(0) 4916->4416[NSV700]->4404[NSV800]->4368[NSV810]->4356[NSV900]
	char cOemPara[4096];							/// OEM情報 4096 Byte

	short sCmID[CM_MAX];							//	各ＣＭのＣＭ－ＩＤ(未使用)
	PANEL_UNIT unitData[UNIT_NUM];					//	単位
#ifdef _UNICODE
	TCHAR szNetPC[MAX_NETPC][PC_NAME_SIZE+1];		//	ネットワークPC名(現在未使用)
#else	//_UNICODE
    TCHAR szNetPC[MAX_NETPC][(PC_NAME_SIZE+1)*2];       //  ネットワークPC名(現在未使用)
#endif	//_UNICODE
	//	既定値(BLDRでの設定デフォルト)
	short nDataNormal;								//	標準動画部品既定値の数
	short nDataUser;								//	USER動画部品既定値の数
	short nModify;									//	1:データ修正あり
	WORD wMaxPage;									//	画面最大ページ数
	WORD wStrType;									//	予約(0のこと)
	ULONG ulMaxDll;									//	DLLの最大数
	ULONG ulMaxActInDll;							//	DLL内部品最大数
	WORD wMaxAct;									//	画面内最大部品数
	BYTE bDummy[28];								//	拡張用(未使用 全0)

	void* pProjTriggerInfo;							//	NSV610 ﾌﾟﾛｼﾞｪｸﾄﾄﾘｶﾞ情報

//	VER2	--->
//	ヘッダ構造体には含まれないが、この後ろに部品既定値情報が含まれる
//	ヘッダ構造体には含まれないが、さらに後ろにメッセージテーブル情報が含まれる
//テキストにするのでとりあえずカット	PANEL_MESSAGE_TABLE szMessageTable[MAX_LANGUAGE][MAX_MESSAGE_NUM];
//	VER2	<---

} PROJECT_FILE, *PPROJECT_FILE;

/// フリッカ色構造体
typedef struct _PANEL_BLINK_COLOR {
	WORD	wLabelColorParts;	// フリッカ時文字色
	WORD	wBackColorParts;	// フリッカ時背景色
	WORD	wLineColorShape;	// フリッカ時線色
} PANEL_BLINK_COLOR, *PPANEL_BLINK_COLOR;

/// 部品IDとZオーダーの情報構造体
/// PAGE_FILE_HEAD_OPTIONの後ろに部品数(PAGE_FILE_HEAD_OPTIONのwOrderNum分)追加
/// この構造体の配列番号自体がZオーダーとなる（フレーム、表内の部品全てを含むZオーダー）
typedef struct _PAGE_FILE_PARTS{
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short nTableParts:1;					// 1:表内部品 0:表内部品以外
	unsigned short nFrameParts:1;					// 1:フレーム内部品 0:フレーム内部品以外
	unsigned short xxx:14;							// 予約
#else
	unsigned short xxx:14;							// 予約
	unsigned short nFrameParts:1;					// 1:フレーム内部品 0:フレーム内部品以外
	unsigned short nTableParts:1;					// 1:表内部品 0:表内部品以外
#endif
	WORD wPartsID;									// 部品ID
}PAGE_FILE_PARTS, *PPAGE_FILE_PARTS;

/// RUN用部品IDとZオーダーの情報構造体
typedef struct _PAGE_FILE_PARTS_RUN{
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short nTableParts:1;					// 1:表内部品 0:表内部品以外
	unsigned short nFrameParts:1;					// 1:フレーム内部品 0:フレーム内部品以外
	unsigned short nZOrder:14;						// 部品のZオーダー
#else
	unsigned short nZOrder:14;						// 部品のZオーダー
	unsigned short nFrameParts:1;					// 1:フレーム内部品 0:フレーム内部品以外
	unsigned short nTableParts:1;					// 1:表内部品 0:表内部品以外
#endif
	WORD wPartsID;									// 部品ID
}PAGE_FILE_PARTS_RUN, *PPAGE_FILE_PARTS_RUN;

///////////////////////////////////////////////////////////////////////////////////////////////////////
/// 画面ヘッダ拡張構造体
typedef struct _PAGE_FILE_HEAD_OPTION {
	WORD	wStructSize;							// 本構造体のサイズ
	PANEL_BLINK_COLOR	pnlBlinkColor[BLINK_NUM];	// フリッカ色情報

#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short	nContents:1;					// コンテンツ機能有無
													// 0:無し
													// 1:有り（画面上にマルチコンテンツ部品が配置されている）
	unsigned short	nAlarm:1;						// コンテンツ機能のアラーム連動有無0:無し1:有り
	unsigned short	nContentsControl:1;				// コンテンツ外部制御有無
	unsigned short	xxx:13;							// 予約
#else /* SH系 (上位から)*/
	unsigned short	xxx:13;							// 予約
	unsigned short	nContentsControl:1;				// コンテンツ外部制御有無
	unsigned short	nAlarm:1;						// コンテンツ機能のアラーム連動有無0:無し1:有り
	unsigned short	nContents:1;					// コンテンツ機能有無
													// 0:無し
													// 1:有り（画面上にマルチコンテンツ部品が配置されている）

#endif /* CPU_BIGEND */
	WORD	wContentsNum;							// 最大コンテンツ数
	WORD	wAlarmContents;							// アラーム解除時／未選択時に使用するコンテンツ番号
	ADDRESS_NUM addrContents;						// コンテンツ切換アドレス
	ADDRESS_NUM addrControl;						// コンテンツ外部制御アドレス

	/// [NSV810]NS15用定義追加。NV810未満、NS15でない場合は格納されない
	ADDRESS_NUM addrFunctionKeyF1;					// [NSV810]画面/シート設定用ファンクションキーＦ１
	ADDRESS_NUM addrFunctionKeyF2;					// [NSV810]画面/シート設定用ファンクションキーＦ２
	ADDRESS_NUM addrFunctionKeyF3;					// [NSV810]画面/シート設定用ファンクションキーＦ３
	WORD wOrderNum;									// [NSV810]Zオーダ順部品ID配列個数（0から1024）
}PAGE_FILE_HEAD_OPTION,*PPAGE_FILE_HEAD_OPTION;

///////////////////////////////////////////////////////////////////////////////////////////////////////
/// RUN用画面ヘッダ拡張構造体
typedef struct _PAGE_FILE_HEAD_OPTION_RUN {
	WORD	wStructSize;							// 本構造体のサイズ
	PANEL_BLINK_COLOR	pnlBlinkColor[BLINK_NUM];	// フリッカ色情報

#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short	nContents:1;					// コンテンツ機能有無
													// 0:無し
													// 1:有り（画面上にマルチコンテンツ部品が配置されている）
	unsigned short	nAlarm:1;						// コンテンツ機能のアラーム連動有無0:無し1:有り
	unsigned short	nContentsControl:1;				// コンテンツ外部制御有無
	unsigned short	nDrawOverlap:1;					// [NSV810]部品重なり情報(0:なし、1:あり)
	unsigned short	nOverDrawType:1;				// 重なり描画処理種別
													// 0:CX-Dの設定に依存
													// 1:既存の重なり描画処理
	unsigned short	xxx:11;							// 予約
#else /* SH系 (上位から)*/
	unsigned short	xxx:11;							// 予約
	unsigned short	nOverDrawType:1;				// 重なり描画処理種別
													// 0:CX-Dの設定に依存
													// 1:既存の重なり描画処理
	unsigned short	nDrawOverlap:1;					// [NSV810]部品重なり情報(0:なし、1:あり)
	unsigned short	nContentsControl:1;				// コンテンツ外部制御有無
	unsigned short	nAlarm:1;						// コンテンツ機能のアラーム連動有無0:無し1:有り
	unsigned short	nContents:1;					// コンテンツ機能有無
													// 0:無し
													// 1:有り（画面上にマルチコンテンツ部品が配置されている）

#endif /* CPU_BIGEND */
	WORD	wContentsNum;							// 最大コンテンツ数
	WORD	wAlarmContents;							// アラーム解除時／未選択時に使用するコンテンツ番号
	ADDRESS_NUM addrContents;						// コンテンツ切換アドレス
	ADDRESS_NUM addrControl;						// コンテンツ外部制御アドレス

	/// [NSV810]NS15用定義追加。NV810未満、NS15でない場合は格納されない
	ADDRESS_NUM addrEnableKeyF1;					// [NSV810]画面/シート設定用イネーブルキーＦ１
	ADDRESS_NUM addrEnableKeyF2;					// [NSV810]画面/シート設定用イネーブルキーＦ２
	ADDRESS_NUM addrEnableKeyF3;					// [NSV810]画面/シート設定用イネーブルキーＦ３
	WORD wOrderNum;									// [NSV810]Zオーダ順部品ID配列個数（0から1024）
	PPAGE_FILE_PARTS_RUN pPageFileParts;			// [NSV810]部品IDとZオーダーの設定情報配列へのポインタ

}PAGE_FILE_HEAD_OPTION_RUN,*PPAGE_FILE_HEAD_OPTION_RUN;

///////////////////////////////////////////////////////////////////////////////////////////////////////
//	画面ファイルヘッダ構造体
typedef struct _PAGE_FILE_HEAD {
	DWORD dwPageID;								//	ファイルID=0x08270943
	WORD wPageVer;								//	ファイルバージョン
	ULONG ulHeaderSize;							//	ヘッダ構造体サイズ
	short nXScreen;								//	画面のサイズ（セル） 横
	short nYScreen;								//	画面のサイズ（セル） 縦
	short nTotalAct;							//	全動画部品の数(除くフレーム内)
	short nTotalActInFrame;						//	フレーム内ﾉ全動画部品の数
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short nModeless:1;					//	0:Modal 1:Modeless
	unsigned short nAutoClose:1;				//	1:画面切換時に自動Close
	unsigned short nFixWinSize:1;				//	1:ｳｨﾝﾄﾞｳｻｲｽﾞ固定
	unsigned short nNoTitleBar:1;				//	1:ﾀｲﾄﾙﾊﾞｰ無し
	unsigned short nOption:1;					//	 拡張情報有無0:無し1:有り（Ver7.0以降）
	unsigned short zzz:11;						//	予約（未使用 全部０）
#else /* SH系 (上位から)*/
	unsigned short zzz:11;						//	予約（未使用 全部０）
	unsigned short nOption:1;					//	 拡張情報有無0:無し1:有り（Ver7.0以降）
	unsigned short nNoTitleBar:1;				//	1:ﾀｲﾄﾙﾊﾞｰ無し
	unsigned short nFixWinSize:1;				//	1:ｳｨﾝﾄﾞｳｻｲｽﾞ固定
	unsigned short nAutoClose:1;				//	1:画面切換時に自動Close
	unsigned short nModeless:1;					//	0:Modal 1:Modeless
#endif /* CPU_BIGEND */
	short nPopupPos;							//	0:中央 1:左上 2:左下 3:右上 4:右下 5:任意
	short nPopupX;								//	任意指定時のX座標
	short nPopupY;								//	任意指定時のY座標
	short nSheetOption;							//	ｼｰﾄ適用状態（0:Ver6.5まで/1:Ver6.6以降) [NSV660]
	ULONG ulSheetAplly;							//	ｼｰﾄ適用情報（32枚対応) [NSV660]
	PAGE_FILE_HEAD_OPTION*	pOption;			//	2007.1.5 [NSV700] 拡張情報のポインタ
	short nDummy1;								//	(未使用 全0) 6→3 [NSV660]
	short nFrame;								//	フレーム動画の数
	PPAGE_FILE_HEAD_OPTION_RUN pOptionRun;		//	[NSV810]NS15 RUN用画面拡張情報へのポインタ
	short sDummy2[25];							//	拡張用(未使用 全0) [NSV810] 27->25

	TCHAR szComment[PAGE_COMMENT_SIZE+1];		//	画面コメント(必ず１文字以上設定)
	TCHAR szDwgName[FILE_NAME_MAX+1];			//	背景描画ファイル名
	PANEL_BLINK pnlBlink[BLINK_NUM];			//	フリッカデータ
	short nModify;								//	1:データ修正あり
	WORD wBackCol;								//	背景色
	BYTE bErr;									//	1:エラーあり

	BYTE xxx;									//	拡張用(未使用 全0)
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short nRunSize:1;					//	1:ランで強制的に画面サイズ
	unsigned short nDrawPreference:1;			//	0:全ての部品一斉表示、1:図形、枠を優先表示
	unsigned short nInputFocus:1;				//	[Ver5ﾌｫｰｶｽ改善]入力ﾌｫｰｶｽ設定(0:なし／1:あり)
	unsigned short nInputMode:1;				//	[Ver5ﾌｫｰｶｽ改善]ﾌｫｰｶｽのｵｰﾄﾘﾋﾟｰﾄ(0:なし／1:あり)
	unsigned short yyy:12;						//	予約0
#else /* SH系 (上位から)*/
	unsigned short yyy_L:4;						//	[Ver5ﾌｫｰｶｽ改善]予約0：保存画面のLOWBYTE側
	unsigned short nInputMode:1;				//	[Ver5ﾌｫｰｶｽ改善]ﾌｫｰｶｽのｵｰﾄﾘﾋﾟｰﾄ(0:なし／1:あり)
	unsigned short nInputFocus:1;				//	[Ver5ﾌｫｰｶｽ改善]入力ﾌｫｰｶｽ設定(0:なし／1:あり)
	unsigned short nDrawPreference:1;			//	0:全ての部品一斉表示、1:図形、枠を優先表示
	unsigned short nRunSize:1;					//	1:ランで強制的に画面サイズ
	unsigned short yyy_H:8;						//	予約0
#endif /* CPU_BIGEND */
	long lGridX;								//	横グリッドサイズ
	long lGridY;								//	縦グリッドサイズ
#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short nGridEnable:1;				//	グリッド有効無効
	unsigned short nGridDisp:1;					//	グリッド表示・非表示
	unsigned short nGridType:1;					//	グリッドタイプ
	unsigned short nDispMaster:1;				//	Sheet部品表示
	unsigned short nDispMode:1;					  //  ON/OFF表示
	unsigned short nDispTouchArea:1;			//	Touch反応ｴﾘｱ表示・非表示
	unsigned short nFilePack:1;					//	File圧縮
	unsigned short nAutoZoom:1;					//	ズーム自動調整
	unsigned short nDispType:8;					  //  0x0001:ID表示 0x0002:デバイス表示
#else /* SH系 (上位から)*/
	unsigned short nDispType:8;					  //  0x0001:ID表示 0x0002:デバイス表示
	unsigned short nAutoZoom:1;					//	ズーム自動調整
	unsigned short nFilePack:1;					//	File圧縮
	unsigned short nDispTouchArea:1;			//	Touch反応ｴﾘｱ表示・非表示
	unsigned short nDispMode:1;					  //  ON/OFF表示
	unsigned short nDispMaster:1;				//	Sheet部品表示
	unsigned short nGridType:1;					//	グリッドタイプ
	unsigned short nGridDisp:1;					//	グリッド表示・非表示
	unsigned short nGridEnable:1;				//	グリッド有効無効
#endif /* CPU_BIGEND */
	unsigned short nMasterEnable;				//	マスタページ有効無効
												//各bit onoff で判定
	unsigned short nWinSizeXmin;				//	編集時のrect
	unsigned short nWinSizeYmin;				//	編集時のrect
	unsigned short nWinSizeXmax;				//	編集時のrect
	unsigned short nWinSizeYmax;				//	編集時のrect
	unsigned short nWinType;					//	編集時のウインドウタイプ
	short nZoom;								//	Zoom倍率%

#ifndef CPU_BIGEND /* Intel系 (下位から)*/
	unsigned short nDeviceLib:1;				//< [NSV3]画面毎ﾃﾞﾊﾞｲｽﾗｲﾌﾞﾗﾘ登録ﾌﾗｸﾞ
	unsigned short nMonitorCycle:4;				//< [NSV6]モニタ周期
	unsigned short xyz:11;						//< 予約（0固定)SAPのnMonitorCycleで使用されている！！！
#else /* SH系 (上位から)*/
	unsigned short xyz:11;						//< 予約（0固定)SAPのnMonitorCycleで使用されている！！！
	unsigned short nMonitorCycle:4;				//< [NSV6]モニタ周期
	unsigned short nDeviceLib:1;				//< [NSV3]画面毎ﾃﾞﾊﾞｲｽﾗｲﾌﾞﾗﾘ登録ﾌﾗｸﾞ
#endif /* CPU_BIGEND */

	BYTE bDummy[2];								//< 拡張用(未使用 全0)
	PAGE_MACRO dMacro;							// Page Macro data
} PAGE_FILE_HEAD, *PPAGE_FILE_HEAD;

//////////////////////////////////////////////////////////////////////////////
//以下、ローカルデバイスDLLアクセス関数用
//////////////////////////////////////////////////////////////////////////////

#define LD_DLL_COMMENT 32				// CM名の長さ
#define MAX_CM_DLL 10					// 最大CM DLL数
#define PNLCMCNF "PNLCM.CFG"			// 使用可能CM定義ファイル

//	CMサポートDLL関数型
typedef int (__stdcall *PNLLDSTRUCT2STRING)(void*,struct _LOCAL_DEVICE*,TCHAR*,WORD);
typedef int (__stdcall *PNLLDSTRING2STRUCT)(void*,TCHAR*,struct _LOCAL_DEVICE*,void*);
typedef int (__stdcall *PNLLDOFFSET)(void*,struct _LOCAL_DEVICE*,void*,long);
typedef int (__stdcall *PNLLDINFO)(void*,short,void*,TCHAR*);
typedef int (__stdcall *PNLLDDIALOG)(void*,TCHAR*,void*);
// T.Sota	追加
typedef int (__stdcall *PNLLDISWORDORBIT)(void*,struct _LOCAL_DEVICE*);
typedef int (__stdcall *PNLLDCOMPAREDEVICE)(void*,struct _LOCAL_DEVICE*,struct _LOCAL_DEVICE*);
typedef int (__stdcall *PNLLDSTRUCT2STRINGINDEX)(void*,struct _LOCAL_DEVICE*,TCHAR*,long,WORD);
typedef int (__stdcall *PNLLDSTARTCM)(void*,short,short);
typedef int (__stdcall *PNLLDOPEN)(void*);
typedef int (__stdcall *PNLLDCLOSE)(void*);
typedef int (__stdcall *PNLLDSENDMSG)(void*,ULONG,ULONG,ULONG,ULONG,ULONG,CHAR*,ULONG,ULONG );
typedef int (__stdcall *PNLLDRECVMSG)( void *,ULONG,ULONG*,ULONG*,ULONG*,CHAR*,ULONG );
typedef int (__stdcall *PNLLDERRORFUNC)( void *,ULONG,ULONG,ULONG,ULONG,ULONG );
typedef int (__stdcall *PNLLDDIALOG2)(void*,TCHAR*,void*,ULONG);
typedef int (__stdcall *PNLLDDEVICEINFO)(void*,BOOL,WORD,WORD*);
typedef int (__stdcall *PNLLDPARA2STRUCT)(void*, short, short, long, short, short,ADDRESS_NUM*);


//	CMサポートDLL関数名
#define LDSTRUCT2STRING TEXT("PNLLDStringFromLDStruct")
#define LDSTRING2STRUCT TEXT("PNLLDStructFromLDStrings")
#define LDOFFSET		TEXT("PNLLDOffset")
#define LDINFO			TEXT("PNLLDInfo")
#define LDDIALOG		TEXT("PNLLDdialog")
#define LDISWORDORBIT	TEXT("PNLLDIsWordOrBit")
#define LDCOMPAREDEVICE TEXT("PNLLDCompareDevice")
#define LDSTRUCT2STRINGINDEX TEXT("PNLLDStringFromLDStructIndex")
#define LDSTARTCM		TEXT("PNLLDStartCM")
#define LDOPEN			TEXT("PNLLDOpen")
#define LDCLOSE			TEXT("PNLLDClose")
#define LDSENDMSG		TEXT("VLA_ExSendMsg")
#define LDRECVMSG		TEXT("VLA_ExRecvMsg")
#define LDERRORFUNC		TEXT("PNLLDErrorFunc")
#define LDDIALOG2		TEXT("PNLLDdialog2")
#define LDDEVICEINFO	TEXT("PNLLDDeviceInfo")
#define LDPARA2STRUCT	TEXT("PNLLDStructFromLDPara")


#define LD_PROCTYPE_STRUCT2STRING 0		// 構造体→文字列関数ポインタ取得
#define LD_PROCTYPE_STRING2STRUCT 1		// 文字列→構造体関数ポインタ取得
#define LD_PROCTYPE_OFFSET 2			// オフセット関数ポインタ取得
#define LD_PROCTYPE_INFO 3				// インフォメーション関数ポインタ取得
#define LD_PROCTYPE_DIALOG 4			// デバイス設定ダイアログ関数ポインタ取得
#define LD_PROCTYPE_ISWORDORBIT 5		// デバイス設定ダイアログ関数ポインタ取得
#define LD_PROCTYPE_COMPAREDEVICE 6		// デバイス設定ダイアログ関数ポインタ取得
#define LD_PROCTYPE_STRUCT2STRINGINDEX 7// 構造体→文字列関数ポインタ取得(INDEX付き)
#define LD_PROCTYPE_STARTCM 8			// CM起動関数ポインタ取得
#define LD_PROCTYPE_OPEN 9			// CM起動関数ポインタ取得
#define LD_PROCTYPE_CLOSE 10			// CM起動関数ポインタ取得
#define LD_PROCTYPE_SENDMSG 11			// CM起動関数ポインタ取得
#define LD_PROCTYPE_RECVMSG 12			// CM起動関数ポインタ取得
#define LD_PROCTYPE_ERRORFUNC 13			// CM起動関数ポインタ取得
#define LD_PROCTYPE_DIALOG2 14			// デバイス設定ダイアログ関数ポインタ取得
#define LD_PROCTYPE_DEVICEINFO 15		// デバイス情報関数ポインタ取得

typedef struct _LD_CM_DATA {
#ifdef _UNICODE
	_TCHAR szCmName[LD_DLL_COMMENT+1];	// CM名
	_TCHAR szDllName[FILE_NAME_MAX+1];	// CMサポートDLL名8+3文字
#else	//_UNICODE
	_TCHAR szCmName[(LD_DLL_COMMENT+1)*2];	// CM名
	_TCHAR szDllName[(FILE_NAME_MAX+1)*2];	// CMサポートDLL名8+3文字
#endif	//_UNICODE
	BYTE   bDllArg[LD_DLL_ARG_SIZE];	// CMサポートDLLに渡すパラメータデータ
	HINSTANCE hInstanceDll;				// インスタンスハンドル
	PNLLDSTRUCT2STRING procToString;	// 構造体→文字列関数ポインタ
	PNLLDSTRING2STRUCT procToStruct;	// 文字列→構造体関数ポインタ
	PNLLDOFFSET procOffset;				// オフセット関数ポインタ
	PNLLDINFO procInfo;					// インフォメーション関数ポインタ

	//以下 設定ダイアログDLL情報
#ifdef _UNICODE
	_TCHAR szDllName2[FILE_NAME_MAX+1]; // CMサポートDLL名8+3文字
#else	//_UNICODE
	_TCHAR szDllName2[(FILE_NAME_MAX+1)*2];	// CMサポートDLL名8+3文字
#endif	//_UNICODE
	HINSTANCE hInstanceDll2;			// インスタンスハンドル
	PNLLDDIALOG procDialog;				// デバイス設定ダイアログ関数ポインタ
	PNLLDDIALOG2 procDialog2;			// デバイス設定ダイアログ関数ポインタ
	PNLLDDEVICEINFO procDeviceInfo;		// デバイス情報関数ポインタ

	//追加分
	PNLLDISWORDORBIT procWorB;
	PNLLDCOMPAREDEVICE procCompare;
	PNLLDSTRUCT2STRINGINDEX procToStringIndex;	// 構造体→文字列関数ポインタ(INDEX付き)
	PNLLDSTARTCM procStartCM;					// CM起動関数ポインタ取得

	PNLLDOPEN procOpen;
	PNLLDCLOSE procClose;
	PNLLDSENDMSG procSendMsg;
	PNLLDRECVMSG procRecvMsg;
	PNLLDERRORFUNC procErrorFunc;
} LD_CM_DATA ,*PLD_CM_DATA;

typedef struct _LD_CM_STRUCT {
	WORD wNum;					// CM数
	PLD_CM_DATA pCmData;
} LD_CM_STRUCT, *PLD_CM_STRUCT;

extern int	PNLLDLoadCmDll(PLD_CM_STRUCT pldcmStruct);
extern void PNLLDReleaseCmDll(PLD_CM_STRUCT pldcmStruct);
// ABSTRACT : ﾛｰｶﾙﾃﾞﾊﾞｲｽ構造体から文字列を作成
extern int PNLLDStructToString(void *pHandle,PLOCAL_DEVICE pldStruct,_TCHAR *pzString,PLOCAL_DEVICE_LIST pldlData,PLD_CM_STRUCT pldcmStruct);
// ABSTRACT : 文字列からﾛｰｶﾙﾃﾞﾊﾞｲｽ構造体を作成
extern int PNLLDStringToStruct(void *pHandle,_TCHAR *pzString,PLOCAL_DEVICE pldStruct,PLOCAL_DEVICE_LIST pldlData,PLD_CM_STRUCT pldcmStruct);
// ABSTRACT : ﾛｰｶﾙﾃﾞﾊﾞｲｽ構造体にオフセットをかける
extern int PNLLDStructOffset(void *pHandle,PLOCAL_DEVICE pldStruct,long lOffset,PLOCAL_DEVICE_LIST pldlData,PLD_CM_STRUCT pldcmStruct);
// ABSTRACT : ﾛｰｶﾙﾃﾞﾊﾞｲｽ表示画面での表示文字列取得
extern int PNLLDGetInfoString(void *pHandle,short sListNo,short sNo,_TCHAR *szInfoStr,PLD_CM_STRUCT pldcmStruct);
// ABSTRACT : ﾃﾞﾊﾞｲｽ設定ﾀﾞｲｱﾛｸﾞ表示
extern int PNLLDDeviceDialog(void *pHandle,short sListNo,_TCHAR *szDeviStr,PLOCAL_DEVICE_LIST pldlData,PLD_CM_STRUCT pldcmStruct);
extern int PNLLDDeviceDialog2(void *pHandle,short sListNo,_TCHAR *szDeviStr,PLOCAL_DEVICE_LIST pldlData,PLD_CM_STRUCT pldcmStruct,ULONG Exflag);

extern int PNLLDIsWordOrBit(void *pHandle, PLOCAL_DEVICE pldStruct,PLOCAL_DEVICE_LIST pldlData,PLD_CM_STRUCT pldcmStruct);

extern int PNLLDCompareDevice(void *pHandle, PLOCAL_DEVICE pldStruct1, PLOCAL_DEVICE pldStruct2,PLOCAL_DEVICE_LIST pldlData,PLD_CM_STRUCT pldcmStruct);
extern int PNLLDDeviceInfo(void *pHandle, short sListNo, _TCHAR *szDeviStr ,WORD *Stat ,PLOCAL_DEVICE pldStruct,PLOCAL_DEVICE_LIST pldlData,PLD_CM_STRUCT pldcmStruct);
extern int PNLLDStructFromLDPara(  void *pHandle, short h, short ch, long addr, short r, short nFlag,ADDRESS_NUM *pAddrNum);

//	ファイルデータ構造体
typedef struct _PANEL_FILE{
	WORD nStrlen;								//	ファイル名の長さ
	TCHAR *pszFileName;							//	ファイルへのポインタ
}PANEL_FILE,*PPANEL_FILE;

/* NSV6 ﾃﾞｰﾀﾛｸﾞ部品のCSVﾌｧｲﾙの関連 2004.06.17 */
#define MAX_CSV_NUM		10
typedef struct _PANEL_CSVPARTS_INFO {
	WORD	wPage;								///< 画面番号
	WORD	wID;								///< 部品ID
	WCHAR	szFilePath[MAX_PATH];				///< CSVﾌｧｲﾙのﾊﾟｽ
} PANEL_CSVPARTS_INFO, *PPANEL_CSVPARTS_INFO;

// 2004-07-20	NSV610
///NSV611 ﾌﾟﾛｼﾞｪｸﾄﾄﾘｶﾞﾏｸﾛ数変更対応
#define MAX_TRIGGER_NUM 10						// [NSV611]ﾌﾟﾛｼﾞｪｸﾄﾄﾘｶﾞ最大個数
#define MAX_VALUE_NUM	10						// [NSV611]ﾌﾟﾛｼﾞｪｸﾄ変化時最大個数
typedef struct _BITCHANGE_MACRO{
	BOOL		bBitChange;
	ADDRESS_NUM addrBitChange;
	PANEL_MACRO dMacro[2];
	BOOL		bTriggerOn;
	BOOL		bTriggerOff;
}BITCHANGE_MACRO, *PBITCHANGE_MACRO;

typedef struct _WORDCHANGE_MACRO{
	BOOL		bWordChange;					/// 値変化ﾏｸﾛ設定有無
	ADDRESS_NUM addrWordChange;					/// 通信ｱﾄﾞﾚｽ
	BOOL		bChange;						/// 値変化時ﾏｸﾛ使用有無
	BOOL		bCompare;						/// 値比較ﾏｸﾛ設定有無
	short		nDataType;						/// 格納形式
	ADDRESS_NUM addrValue;						/// 設定値
	BOOL		bSame;							/// 値 = 設定値ﾏｸﾛ使用有無
	BOOL		bUp;							/// 値 > 設定値ﾏｸﾛ使用有無
	BOOL		bDown;							/// 値 < 設定値ﾏｸﾛ使用有無
	PANEL_MACRO dMacro[4][2];					/// ﾏｸﾛ情報( 0:値変化,1:=,2:>,3:< )
}WORDCHANGE_MACRO, *PWORDCHANGE_MACRO;

#pragma pack()


#endif											//	#ifdef _PNLCOMM_INC



