/**============================================================================
// このファイルはnScreenChgModeまでは、必ずdlogrun_global.hと同期させてください。
=============================================================================*/
#ifndef		__RUN_GLOBAL_H__
#define		__RUN_GLOBAL_H__

#include <string.h>
#include "SbSwExclusion.h"
#include "SetTime.h"
#include "ScreenSaver.h"		/// [NSV700A]日本電産ｷｮｰﾘ向けｽｸﾘｰﾝｾｰﾊﾞ間接指定対応時追加
#include "TouchControl.h"		/*[NSV710] 2007.12.20 日本電産ｷｮｰﾘ対応*/
#include "stdlib.h"
#include "TbshootFile.h"
#include "DevDataTrance.h"
#include "LoggingCtrlBit.h"


class _PANEL_RUN_GLOBAL;
typedef _PANEL_RUN_GLOBAL *PPANEL_RUN_GLOBAL;
/*[NS] 2014.09.16 パスワードの間接指定対応*/
//間接指定パスワード用構造体
typedef struct _PANEL_INDIRECT_PASSWORD_INFO{
	WORD wLevel;							//間接指定パスワードのレベル
	ADDRESS_NUM addrIndirectPassword;		//間接指定パスワードのアドレス
}PANEL_INDIRECT_PASSWORD_INFO, *PPANEL_INDIRECT_PASSWORD_INFO;

/// ラン外部変数構造体
/// 実行時に全体で必要な情報を保持する
typedef class _PANEL_RUN_GLOBAL{
#ifdef _LINUX
public:
#else //_LINUX
private:
#endif //_LINUX
	//	本来クライアントウィンドウが作成できれば、この子ウィンドウデータは
	//	グローバルにおいておく必要はない。
	//	ここにおいてあるのは、メニューメッセージがフレームにしか
	//	こないのでやむ得ない処理である。
	//	NTのみMDIをサポートするなら、クライアントウィンドウを作成し、
	//	クライアントの下に子ウィンドウを作成する。
	//	ただし、この場合ソースコードの多くが、共通化できない。
	struct _PANEL_RUN_WINDOW *pprwGlobal;	///<	子ウィンドウデータ
	int nMaxOpen;											///<  同時Openウィンドウ総数
	struct _PANEL_RUN_WINDOW *pprwGlobalTb[MAX_CHILDWIN+1];	///<  子ウィンドウデータ配列
	HWND hModalHwnd;										///<  モーダルウィンドウハンドル
	HWND hMoveHwnd;											///<  移動中ウィンドウハンドル
	//	pprwGlobalDmyは初期画面時、ユーザ関数InitからPostQueryFuncが
	//	コールできない件に対応するため作成
	struct _PANEL_RUN_WINDOW *pprwGlobalDmy;///<	子ウィンドウデータ
	
	HINSTANCE hInstancePanel;				///<	インスタンスハンドル
	HINSTANCE hInstancePanelRC;				///<	リソースインスタンスハンドル
	HINSTANCE hInstanceRK;					///<	仮想キーDLLハンドル
	VIRTUALKEYPROC RKDLLKeyboard;			///<	仮想キー関数ハンドル
	HINSTANCE hInstanceRTK;					///<	仮想テンキーDLLハンドル
	VIRTUALTKEYPROC RTKDLLTenKey;			///<	仮想テンキー関数ハンドル
	HINSTANCE hInstanceDraw;				///<	pnldrawインスタンス
	WORD wOEMMode;							///<	0:INTAPANEL ･･･ 7:NS
#ifdef _UNICODE
	// [NSV3 Porting]: larger sized message received
	_TCHAR szAppName[2*APP_NAME_LEN+1];		///<	アプリケーション名
	_TCHAR szFrameTitle[WINDOW_TITLE_LEN+1];///<	フレームWindowタイトル
	_TCHAR szChildName[2*APP_NAME_LEN+1];		///<	子ウィンドウレジスタ名
	_TCHAR szChildNameSub[MAX_CHILDWIN][2*APP_NAME_LEN+1];	///<	Popup子ウィンドウレジスタ名
#else
	_TCHAR szAppName[(APP_NAME_LEN+1)*2];		///<	アプリケーション名
	_TCHAR szFrameTitle[(WINDOW_TITLE_LEN+1)*2];///<	フレームWindowタイトル
	_TCHAR szChildName[(APP_NAME_LEN+1)*2];		///<	子ウィンドウレジスタ名
	_TCHAR szChildNameSub[MAX_CHILDWIN][(APP_NAME_LEN+1)*2];	///<	Popup子ウィンドウレジスタ名
#endif
	int iFrameWidth;						///<	フレームWindow幅
	int iFrameHeight;						///<	フレームWindow高さ
	int iFrameClientWidth;					///<	フレームWindowクライアント幅
	int iFrameClientHeight;					///<	フレームWindowクライアント高さ
	int iDeskTopWidth;						///<	フレームWindowクライアント幅
	int iDeskTopHeight;						///<	フレームWindowクライアント高さ
	int iCommandBarHight;					///<	コマンドバーの高さ
#ifdef _UNICODE
	_TCHAR szPath[PROJECT_NAME+1];			///<	プロジェクトデータパス名
	_TCHAR szProject[PROJECT_NAME+1];		///<	プロジェクト名
	_TCHAR szProjPath[PROJECT_NAME+1];		///<	プロジェクトパス名
#else
	_TCHAR szPath[(PROJECT_NAME+1)*2];		///<	プロジェクトデータパス名
	_TCHAR szProject[(PROJECT_NAME+1)*2];	///<	プロジェクト名
	_TCHAR szProjPath[(PROJECT_NAME+1)*2];	///<	プロジェクトパス名
#endif
	/* NOT USED */
	WORD wPrjDrv;							///<	プロジェクトドライブ
	HWND hWndFrame;							///<	フレームWindowハンドル
	HWND hWnd;								///<	Windowメッセージハンドル
	HMENU hMenu;							///<	メニューハンドル
	HWND hWndCommand;						///<	コマンドバーハンドル

	unsigned short nCursorMode :1;			///<	1:カーソルモード (直接入力=キーボード入力モード)
	unsigned short nTitle :1;				///<	1:タイトル表示
	unsigned short nMenu :1;				///<	1:メニュー表示
	unsigned short nFullScreen :1;			///<	1:フルスクリーン
	unsigned short nProjLoad :1;			///<	1:プロジェクトロード済み
	unsigned short nCaption :1;				///<	1:デバイス表示  0:通常表示
	unsigned short nOnError :1;				///<	通信エラーダイアログ表示中
	unsigned short nOnRemote :1;			///<	CBによる終了
	unsigned short nOnErrEnd:1;				///<	通信エラーによる終了中
	unsigned short nSysQuit:1;				///<	shutdown
	unsigned short nStopDblclk:1;			///<	ダブルクリック画面形状変更禁止
	unsigned short nChangeWin:1;			///<	ウィンドウ作成時にサイズ変更
	unsigned short nChangeWinRect:1;		///<	ウィンドウサイズ指定
	unsigned short nDebugMode :1;			///<	デバッグモード
	unsigned short nDebugGetDllInfo :1;		///<	デバッグ実行フラグ
	unsigned short nDebugGetPartsInfo :1;	///<	デバッグ実行フラグ

	unsigned short nDebugInit :1;			///<	デバッグ実行フラグ
	unsigned short nDebugQuit :1;			///<	デバッグ実行フラグ
	unsigned short nDebugReflesh :1;		///<	デバッグ実行フラグ
	unsigned short nDebugOnEvent :1;		///<	デバッグ実行フラグ
	unsigned short nDebugOffEvent :1;		///<	デバッグ実行フラグ
	unsigned short nDebugFlickerOn :1;		///<	デバッグ実行フラグ
	unsigned short nDebugFlickerOff :1;		///<	デバッグ実行フラグ
	unsigned short nDebugConfirm :1;		///<	デバッグ実行フラグ
	unsigned short nDebugListBar :1;		///<	デバッグ実行フラグ
	unsigned short nDebugNextCell :1;		///<	デバッグ実行フラグ
	unsigned short nDebugTimer :1;			///<	デバッグ実行フラグ
	unsigned short nDebugPostQuery :1;		///<	デバッグ実行フラグ
	unsigned short nStopDebug :1;			///<	デバッグの停止
	unsigned short nVerDetail :1;			///<	詳細バージョンモード
	unsigned short nWStart :1;				///<	重複起動許可モード
	unsigned short nF10KeyIsSys :1;			///<	F10キーをシステムキーとする

	unsigned short nLangChanged:1;			///<	言語変更フラグ
	unsigned short nRadiOld :1;				///<	ラジオボタンのOFFはOFFしない
	unsigned short nTestMode :1;			///<	1:TESTモード  (/T)
	unsigned short nOldVlinks :1;			///<	1:従来のVLINKSと通信時のフラグ
	unsigned short nSamePageChange :1;		///< 1:同じ画面への切換でもファイルをロードする (/C)	
	unsigned short nMessageValid :1;		///< 1:画面切換時に通信前に一度表示する (/M)
	unsigned short nInit :1;				///<	1:プロジェクトロード中 or 画面切り替え中
	unsigned short nFrameSet :1;			///<	1:フレーム番号取得中
	unsigned short nClearBack:1;			///<	予備（未使用･･･常に0）
	unsigned short nDefaultLang:4;			///<	初期言語（起動時言語番号･･･現在常に0）
	unsigned short nDebug5 :1;				///<	予備
	unsigned short nDispStatus:1;			///<	画面表示フラグ[NSV603B]より使用する(0:初回描画未/1:初回描画完了)
	unsigned short nCaptionHost:1;			///<	1:ホスト表示(デバイス表示時) 0:ホスト非表示


	WORD nWindowStyle;						///<	現在のウィンドウスタイル
	ULONG ulOrgStyle;						///<	デフォルトのウィンドウスタイル
	ULONG ulOrgExtStyle;					///<	デフォルトの拡張スタイル
	HANDLE hVlinks[MAX_NETPC];				///<	VLINKSハンドル
	int nVlinkNum[MAX_NETPC];				///<	VLINKS接続番号
	WORD *wSBSWCB[MAX_NETPC];				///<	共有メモリ読み出しバッファ
	WORD *wCW[MAX_NETPC];					///<	共有メモリ読み出しバッファ
	ULONG ulSBSWCBSize[MAX_NETPC];			///<	共有メモリ読みだしサイズ
	ULONG ulCWSize[MAX_NETPC];				///<	共有メモリ読みだしサイズ
	LONG lCBMin[MAX_NETPC];					///<	共有メモリサイズ
	LONG lCBMax[MAX_NETPC];					///<	共有メモリサイズ
	LONG lCWMin[MAX_NETPC];					///<	共有メモリサイズ
	LONG lCWMax[MAX_NETPC];					///<	共有メモリサイズ

	WORD wPCState[MAX_NETPC];				///<	NET PCの接続状態→[NSV6]ﾒﾓﾘﾘﾝｸ接続ﾌﾗｸﾞに使用する
	WORD wVsmemInterval;					///<	通信インターバル
	WORD wCommInterval;						///<	メッセージ通信インターバル
	WORD wLangNum;							///<	言語番号

	/* NOT USED */
	TIMESTAMP tsLastAlive;					///<	最後の生存信号発行時間
	TIMESTAMP tsLastEvent;					///<	最後のイベント発生時間
	/* NOT USED */
	TIMESTAMP tsLastUser;					///<	最後のユーザ定期処理発生時間
	ULONG ulVlinksSize[MAX_NETPC][4];		///<	VLINKSサイズ CB KB:CW KB:SB:SW
	ULONG ulVlinksReopenCount[MAX_NETPC];	///<	VLINKS再オープン回数
	ULONG ulMsgCommTime;					///<	メッセージ通信タイムアウト
	ULONG ulMsgTrnsTime;					///<	メッセージ処理タイムアウト
	ULONG ulVsmemRetry;						///<	共有メモリリトライ回数
#ifdef _UNICODE
	_TCHAR szInput[STRING_MAX_CHAR+2];		///<	入力文字列(PASSWORD)
#else
	_TCHAR szInput[(STRING_MAX_CHAR+2)*2];	///<	入力文字列(PASSWORD)
#endif
											///<	現在カーソル移動は不可(PASSWORD)
	WORD wCursorPos;						///<	文字入力位置(PASSWORD)
	WORD wMaxInput;							///<	入力文字列最大長(PASSWORD)
	WORD wInputLen;							///<	現在の文字列入力長(PASSWORD)
	ULONG ulMaxDll;							///<	DLL最大数
	ULONG ulMaxActInDll;					///<	DLL内最大部品数
	ULONG ulDllNum;							///<	DLL数
	PPANEL_DLL_INFO ppdiDll;				///<	DLL情報
	LPTSTR lptstrCommandLIne;				///<	起動時引き数
#ifdef _UNICODE
	_TCHAR szSysdir[_MAX_PATH+1];			///<	システムディレクトリ
	_TCHAR szDefProj[_MAX_PATH+1];			///<	自動起動プロジェクト
#else
	_TCHAR szSysdir[(_MAX_PATH+1)*2];		///<	システムディレクトリ
	_TCHAR szDefProj[(_MAX_PATH+1)*2];		///<	自動起動プロジェクト
#endif
	PROJECT_FILE *pprjfileData;				///<	プロジェクトデータ
	PPANEL_PASSWORD_DATA pppasswordData;	///<	パスワード入力ダイアログ用
	PPANEL_DATETIME ppdData;				///<	日付入力ダイアログ用
	HINSTANCE hInstanceCMDLL[MAX_CMID];		///<	CMDLLインスタンスハンドル
	PNLLDSTRUCT2STRING procStruct2String[MAX_CMID];				///<	アドレス文字列変換
	PNLLDSTRUCT2STRINGINDEX procStruct2StringIndex[MAX_CMID];	///<	アドレス文字列変換(with index)
	PNLLDSTRING2STRUCT procString2Struct[MAX_CMID];
	PNLLDOPEN procOpen[MAX_CMID];
	PNLLDCLOSE procClose[MAX_CMID];
	PNLLDSENDMSG procSendMsg[MAX_CMID];
	PNLLDRECVMSG procRecvMsg[MAX_CMID];
	PNLLDSTARTCM procStartCm[MAX_CMID];
	PNLLDERRORFUNC procErrorFunc[MAX_CMID];
	PNLLDDEVICEINFO procDeviceInfo[MAX_CMID];///< デバイス情報関数ポインタ
	ULONG ulMaxPartsDll;					///< 最大部品DLL数
	PPANEL_PARTSDLL_INFO pppdiDll;			///< 部品DLL情報
	void *pAlarm;							///< Alarm data
	short nInitPageNo;						///< 初期ページ番号

	//	以下ユーザDLLトレース用
	int iBufLines;							///<	デバッグウィンドウバッファ行
	int iBufLinesOn;						///<	デバッグウィンドウバッファ行
											///<	(ウィンドウ作成時の値)
	int iBufNow;							///<	デバッグウィンドウ現在行
	ULONG ulDebugWindow;					///<	デバッグスレッド
	HWND hWndDebug;							///<	デバッグウィンドウ
	int cxChar;								///<	1文字幅
	int cyChar;								///<	1文字高さ 
	int iDscOfst;							///<	補正
	int cyDesc;								///<	1行高さ
	int cxCaps;								///<	(デバッグ用)
	int cxTextTotal;						///<	(デバッグ用)
	int iHscrollMax;						///<	(デバッグ用)
	int iVscrollMax;						///<	(デバッグ用)
	int iHscrollPos;						///<	(デバッグ用)
	int iVscrollPos;						///<	(デバッグ用)
	int cxClient;							///<	(デバッグ用)
	int cyClient;							///<	(デバッグ用)
	int iBufStart;
	_TCHAR *ptcDebugBuf;					///<	デバッグ文字列へのポインタ
	ULONG ulSequence;						///<	ユーザ関数呼び出しID
	
	HINSTANCE hInstESMMng;					///<  共有ﾒﾓﾘ拡張領域ﾏﾈｰｼﾞｬﾊﾝﾄﾞﾙ
	ESMMNGPROC procESMMng;					///<  共有ﾒﾓﾘ拡張領域関数ﾌﾟﾛｾｽ
	WORD wQuitType;
	ULONG ulSheet;							///< シート情報
	ULONG ulSheetOrg;						///< シート情報
	PAGE_FILE_HEAD *ppfhPage[MAX_SHEET_NO];	///< シート画面ファイルヘッダ
	PPANEL_DATA *pppdPage[MAX_SHEET_NO];	///< シート画面データ
	WORD wSheetHead[MAX_SHEET_NO+1];		///< シートの部品数
	DWORD dwNewTime;						///< 初期化のみで未使用
	DWORD dwReadTime;						///< 初期化のみで未使用
	// OEMHAL
	HINSTANCE hOemhalInst;					///< OEM用DLLインスタンスハンドル
	OEMHALPADONEVENTPROC procPadOnEvent;
	OEMHALGETRESUMESTATEPROC procGetResumeState;
	OEMHALRESETRESUMESTATEPROC procResetResumeState;

	HINSTANCE hInstanceMacro;				///< Macro DLL インスタンスハンドル
	MACRORUNPROC procMacroRun;				///< Macro 実行関数
	short bCyclicThreadQuit;				///< Cyclic thread 終了フラグ
	short bTimeEventThreadQuit;				///< Time event thread 終了フラグ
	ULONG ulLocalStaticMemSize;				///< Local memory(B,W,D,F,S)のサイズ
	ULONG ulLocalStaticMemHead[16];			///< Local memoryエリアの先頭アドレス
	BYTE *pLocalStaticMem;					///< Local memoryエリア
	void *pOperationLog;					///< 操作ログデータ
	void *pMacroErrorLog;					///< マクロエラーログデータ
	void *pTrend;							///< Trendデータ
	void *pDBlock;							///< Data blockデータ

	HINSTANCE hInstanceAlarm;				///< Alarm DLL インスタンスハンドル
	ALARMINITPROC procAlarmInit;			///< Alarm Init実行関数
	ALARMQUITPROC procAlarmQuit;			///< Alarm Quit実行関数
	ALARMCHECKPROC procAlarmCheck;			///< Alarm Check実行関数
	ALARMSAVEPROC procAlarmSave;			///< Alarm Save実行関数
	ALARMSETPROC procAlarmSet;				///< Alarm Set実行関数
	ALARMMSGPROC procAlarmMsg;				///< Alarm Get message実行関数
	ALARMCLEARPROC procAlarmClear;			///< Alarm Clear実行関数

	HINSTANCE hInstanceTrend;				///< Trend DLL インスタンスハンドル
	TRENDINITPROC procTrendInit;			///< Trend Init実行関数
	TRENDQUITPROC procTrendQuit;			///< Trend Quit実行関数
	TRENDCHECKPROC procTrendCheck;			///< Trend Check実行関数
	TRENDSETPROC procTrendSet;				///< Trend Set実行関数
	TRENDACCESSPROC procTrendAccess;		///< Trend Access実行関数

	HINSTANCE hInstanceDBlock;				///< Data block DLL インスタンスハンドル
	DBLOCKINITPROC procDBlockInit;			///< Data block Init実行関数
	DBLOCKQUITPROC procDBlockQuit;			///< Data block Quit実行関数
	DBLOCKCHECKPROC procDBlockCheck;		///< Data block Check実行関数
	DBLOCKSETPROC procDBlockSet;			///< Data block Set実行関数
	DBLOCKACCESSPROC procDBlockAccess;		///< Data block Access実行関数

	HINSTANCE hInstanceOpelog;				///< [NSV720](Trend) Opelog DLL インスタンスハンドル
	OPELOGINITPROC procOpelogInit;			///< [NSV720](Trend) Opelog Init実行関数
	OPELOGCHECKPROC procOpelogCheck;		///< [NSV720](Trend) Opelog Check実行関数
	OPELOGSETPROC procOpelogSet;			///< [NSV720](Trend) Opelog Set実行関数
	OPELOGQUITPROC procOpelogQuit;			///< [NSV720](Trend) Opelog Quit実行関数

	HINSTANCE hInstanceNexTS;				///< [NSV850](Trend) Nex TroubleShooter 異常監視 DLL インスタンスハンドル
	NEXTSINITPROC procNexTSInit;			///< [NSV850](Trend) Nex TroubleShooter 異常監視 Init実行関数
	NEXTSCHECKPROC procNexTSCheck;			///< [NSV850](Trend) Nex TroubleShooter 異常監視 Check実行関数
	NEXTSSETPROC procNexTSSet;				///< [NSV850](Trend) Nex TroubleShooter 異常監視 Set実行関数
	NEXTSQUITPROC procNexTSQuit;			///< [NSV850](Trend) Nex TroubleShooter 異常監視 Quit実行関数

	/* NOT USED */
	DWORD dwCurrentLocale;					///< 標準の言語ID		2000.2.10
	PANEL_RSTFONT rstFont;					///< ラスタフォント	2000.2.21
	short nNewNumInput;						///< 0:従来の数値入力 1:拡張の数値入力
	short nDuringNewInput;					///< 1:拡張数値入力中 0:でない
	short nExpandMessageBox;				///< 拡張メッセージボックスフラグ
	HWND hWndKeyPad;						///< キーパッドダイアログのハンドル
	HWND hWndDateTime;						///< 日付・時計変更ダイアログのハンドル
	short nInputPopwType;					///< 数値・文字入力から呼ばれるポップアップの位置タイプ(2:画面左上 3:画面左下
											///< 4:画面右上 5:画面右下 6:画面中央 7:直接指定)
	short nInputPopwXY[2];					///< 数値・文字入力から呼ばれるポップアップの座標(nInputPopwType=7の時)
	short nLockPageChange;					///< CWによる自動ページ切換をロックする
	short nLockQuit;						///< システム終了をロックする	///<KONOMI_2000_08_03
	short nMsgBoxOpened;					///< MsgBoxが開いている	///<KONOMI_2000_08_03

// 2004-04-27	BCDバイナリ対応
	// $SWのBCD／バイナリフラグ(0:BCD  1:バイナリ)
	unsigned short nSWDispBin:1;				// 画面のBCD／バイナリフラグ
	unsigned short nSWpopupBin:1;			// ポップアップ画面のBCD／バイナリフラグ
	unsigned short nSWPtBin:1;				// PT動作制御のBCD／バイナリフラグ
	unsigned short nSWDataBin:1;				// 日付・時間のBCD／バイナリフラグ
	unsigned short nSWAlarmBin:1;			// アラーム／イベントのBCD／バイナリフラグ
	unsigned short nSWMacroBin:1;			// マクロのBCD／バイナリフラグ
	unsigned short nSWIndexBin:1;			// アドレス・インデックスのBCD／バイナリフラグ
	unsigned short nSWDataLogBin:1;			// データログのBCD／バイナリフラグ
	unsigned short nSWDataBlockBin:1;		// NSV62:データログのBCD／バイナリフラグ
	unsigned short nSWLoginLevelBin:1;			// NSV66:ログインレベルのBCD／バイナリフラグ

	// 間接指定のBCD／バイナリフラグ(0:ﾊﾞｲﾅﾘ  1:BCD)
	unsigned short nIndirectPageBcd:1;		// 画面／ページ指定のBCD／バイナリフラグ
	unsigned short nIndirectFileLineBcd:1;	// ファイル行指定のBCD／バイナリフラグ
	unsigned short nIndirectAlarmIDBcd:1;	// アラームIDのBCD／バイナリフラグ
	unsigned short nIndirectAlarmOptBcd:1;	// アラーム付属情報のBCD／バイナリフラグ
	unsigned short nDataLogCursorBCD:1;		// データログ時間軸用のBVD／バイナリフラグ
	unsigned short nMacroIndirectBCD:1;		// マクロ間接指定用のBCD／バイナリフラグ

	// $SWのBCD／バイナリフラグ(0:BCD  1:バイナリ)
	// 部品別のBCD／バイナリフラグ(0:ﾊﾞｲﾅﾘ  1:BCD)
	unsigned short nDataLineDrawBCD:1;		// NSV63:連続直線データのBCD／バイナリフラグ
	unsigned short	nSetTimeBin:1;			///< [NSV660C]時刻合わせ用BCD/BIN設定
	unsigned short	nContentsBin:1;			///< [NSV700]コンテンツ用BCD/BIN設定（現状バイナリ固定）
	unsigned short nLdrMonChange:1;			// [NSV700M] ｱﾗｰﾑ連動ﾗﾀﾞｰﾓﾆﾀ起動ﾌﾗｸﾞ(1:切換MSG表示あり/0:1:切換MSG表示なし)	
	/*2008.07.02 [NSV7003?]基本動作設定がない場合、NTリンク優先登録の処理をさせない件に対応 */
	unsigned short nSBHostSerialOmron:1;	/*$SB割付ﾎｽﾄOMRONﾌﾗｸﾞ*/
	unsigned short	nBcdBin:11;				///< 予約

	FILE*	fpStrContents;					///< [NSV70]文字列テーブルのファイルポインタ
	CONTENTS_PARAMETER*	pRecentContents;	///< [NSV70]最近開いた画面のテーブルのパラメータ

											//   === MSV6:テンポラリ入力関連 ===
	short nModeInput;						///< テンポラリ入力有無
	short nModeMax;							///< 入力最大値表示有無
	short nModeMin;							///< 入力最小値表示有無
	TCHAR szTempOrg[STRING_MAX_CHAR];		///< テンポラリ入力元の文字列
	TCHAR szTempInput[STRING_MAX_CHAR];		///< テンポラリ入力中の文字列
	TCHAR szTempMax[STRING_MAX_CHAR];		///< 入力最大値の文字列
	TCHAR szTempMin[STRING_MAX_CHAR];		///< 入力最小値の文字列
	PPANEL_DATA ppdTempStr;					///< テンポラリ入力中表示部品のポインタ
	PPANEL_DATA ppdTempMax;					///< 入力最大値表示部品のポインタ
	PPANEL_DATA ppdTempMin;					///< 入力最小値表示部品のポインタ
	short nTmpChange;						///< テンポラリ入力文字列の変化有無
	short nEchoBack;						///< *でのエコーバック有無
	WORD wCursor;							///< 入力中文字列のカーソル位置

	short nCyclicConst;						///< [NSV6]周期定数(デフォルト=5)
	short nDoCyclicMacroNum;				///< [NSV6]周期実行サイクル数
	short nDoCyclicWaitCount;				///< [NSV6]周期実行登録マクロ実行数
	short nDoCyclicId;						///< [NSV6]次回実行マクロ番号
	PCYCLIC_LIST pDoCyclicWaitList;			///< [NSV6]定期マクロ実行順
	short nCyclicReset ;					///< [NSV6]1ｻｲｸﾙ実行済みﾌﾗｸﾞﾘｾｯﾄ(0:未実施/1:次回初期化時ﾘｾｯﾄ)
	
	short	nLoadPage;						///< 読み込み中画面番号（-1なら読み込み中ではない）
	short	nSystem;						///< システム画面フラグ (画面番号4001～4083:1, 他:0)
	short	nPanelStaus;					///< 画面表示中フラグ
											///< 1:起動中画面表示 2:ｼｽﾃﾑ異常ﾒｯｾｰｼﾞBOX表示 3:ｼｽﾃﾑﾒﾆｭｰ表示(起動中)
											///< 4:転送画面表示   0:通常画面表示中
	short nInDataAllProj;					///< PNLSetDataAllProjのループ内フラグ (1:ループ中)
	short nInDataAllPage;					///< PNLSetDataAllPageのループ内フラグ (1:ループ中)

	short nLcdType;							///< 液晶タイプ (T:TFT, S:STN)
	/* NOT USED */
	short nLangType;						///< 言語番号 (0:日本語、1:英語... )
	/* 2001/12/18 通信１サイクル待つ */
	bool bCompleteFirstDraw;				///< 描画１回目実行フラグ True:１回目実行指示／False：1回目描画未実施
											///< Init1CycleFlags関数Call時Falseにする（ﾍﾞｰｽ画面切替時PNLPageSelect関数からCall）
											///< Chk1CycleFlags関数Callでﾎﾟｰﾄ毎通信ﾓﾆﾀ用bCompleteOneCycleフラグがすべてTRUEなら
											///< bCompleteFirstDraw=TRUEとする。
											///< ※ﾎﾟｯﾌﾟｱｯﾌﾟ画面表示では、ﾓﾆﾀに関係なくbCompleteFirstDraw＝TRUEとなる
	/* 2001/12/19 ベクトルデータをメモリ上に保持する*/
	VECTTABLE vecttable;					///< ベクトルテーブル
	/* 2001/12/29 サムチェックは各画面１回ずつ実施する */
	BYTE CheckPageStatus[PAGE_EXTSYSMENU_MAX];	///< チェックサム完了フラグ 0:サムチェック未完 1:サムチェック正常 2:サムチェック異常
	/* 2001/12/29 画面切り換え一回目はオフスクリーンをなくす */
	bool xxxx;								///< 未使用
	bool bDrawFirstTime;
	short nFirstFocus;						///< [Ver5ﾌｫｶｽ改善]0:未ﾌｫｰｶｽ/1:ﾌｫｰｶｽｾｯﾄ/2:ﾌｫｰｶｽｾｯﾄ済み
	short nCFRemainSize;					///< NSV6 ﾒﾓﾘｶｰﾄﾞ残容量警告ｻｲｽﾞ

	short nCSVnum;							///< NSV6 ﾛｰﾄﾞするCSVﾌｧｲﾙの数(最大10個)
	PANEL_CSVPARTS_INFO panelCSVinfo[MAX_CSV_NUM];	///< NSV6 CSV情報(ﾃﾞｰﾀﾛｸﾞ部品とCSVﾌｧｲﾙの関連)

	// [NSV6.1] YKK対応：プロジェクトトリガマクロ用に追加
	PNLLDPARA2STRUCT procPara2Struct[MAX_CMID];	///< [NSV6]ﾊﾟﾗﾒｰﾀからADDRESS構造体変換関数定義
	NUM_NUM_RUN	numrTriger[MAX_TRIGGER_NUM];	///< モニタ値保持用NUM_NUM_RUN（トリガ：1～5）
	NUM_NUM_RUN	numrValueChange[MAX_VALUE_NUM];	///< モニタ値保持用NUM_NUM_RUN（値変化：1～5）

	unsigned short	nTrigerExec	;			///<トリガマクロ実行1～5用フラグ0～4ﾋﾞｯﾄ：ﾏｸﾛ1～5の状況を示す0:無し 1:有り
	unsigned short	nValueChangeExec	;	///<値変化時マクロ実行1～5用フラグ0～4ﾋﾞｯﾄ：ﾏｸﾛ1～5の状況を示す0:無し 1:有り
	unsigned short	nValueSameExec	;		///<値 = 設定値時マクロ実行1～5用フラグ0～4ﾋﾞｯﾄ：ﾏｸﾛ1～5の状況を示す0:無し 1:有り
	unsigned short	nValueUpExec	;		///<値 > 設定致マクロ実行1～5用フラグ0～4ﾋﾞｯﾄ：ﾏｸﾛ1～5の状況を示す0:無し 1:有り
	unsigned short	nValueDownExec	;		///<値 < 設定致マクロ実行1～5用フラグ0～4ﾋﾞｯﾄ：ﾏｸﾛ1～5の状況を示す0:無し 1:有り

	int				nFinsResponse	;		///< FINSﾚｽﾎﾟﾝｽ格納場所
	int				nFinsErrorMode	;		///< 通信ｴﾗｰﾒｯｾｰｼﾞ表示ﾓｰﾄﾞ(0:表示する,1:表示しない)
	int32			nEndEventNo;			///< 終了時のランチャー用イベント番号

// 2006.02.17	[NSV660]NT互換開発
	short			nNTCompatible;			///< NT互換(0:なし 1:NT30/620ｼﾘｰｽﾞ(NT30/620モード含む) 2:NT31/631ｼﾘｰｽﾞ
	short			nWindowCtlArea;			///< ウインドウ制御エリアの設定（0:なし 1:あり）
											

	///[NSV640]折れ線グラフ改善編
	HINSTANCE				hInstanceLGraph;///< LGraphRun DLL インスタンスハンドル
	LGRAPHCMDPROC			procCmdLGraph;	///<折れ線グラフグループ情報要求関数(LGraphCmd())
	PPANEL_LGRAPH_GROUP		pLGraphLine[MAX_LGRAPH_GROUP];		///<折れ線グラフグループ情報
	long					lLGraphAddress[MAX_LGRAPH_GROUP];	///<折れ線グラフグループ$L格納位置

	void 			*pPlcAreaList;			///< [NSV7]通信ﾏﾙﾁﾍﾞﾝﾀﾞ用ﾃﾞｺｰﾄﾞ情報ﾃｰﾌﾞﾙ格納用領域
	
	///[NSV660]ｾｷｭﾘﾃｨ編
	PANEL_LOGIN_DATA	stLoginData;		///< [NSV660]ﾛｸﾞｲﾝ情報保持用
	// 2006.06.01	[NSV6266A]イビデン対応
	int				nSBSWInit;				///< 起動時のSBSW初期化動作(0:初期化する 1:初期化しない)
	
	// [APT05-048]画面切換時にフォーカスをセットする場合,テンポラリ入力部品に不定な値が表示される件対応
	BOOL bMonitorDone;						///< モニタ完了フラグ
											///< 受信済みフラグ(nValid)が全て立った時にこのフラグが立つ	

	// 2006.09.27	[NSV670]シリアル起動改善
	int nSerialInclusive;					///< 排他制御なしフラグ
	BOOL bIsHLK;							///< 上位リンクフラグ

	event_id	ev_id;						///<	ｲﾍﾞﾝﾄID番号保管用

	HANDLE hMem[2];							///<	PTメモリ接続ハンドル
	WORD whMemState;						///<	PTメモリ接続状態（00=接続なし/0x01:$L/0x02:$TR)

	///[NSV670]画面切換高速化対応
	void*			pShareData;				///< データログ／アラーム情報保持データモジュールのポインタ	
	short			nScreenChgMode;			///< 0 : 未確認
											///< 1 : 通常モード(アラームのモニタ処理をラン側で行う)
											///< 2 : 高速モード(アラームのモニタ処理をタスク側で行う)

	void* 			pOpeLogProject;	  		///< [NSV720] 2008.1.29 opelog.cfg格納メモリポインタ
	short nOpeLogRegistNum;					///< [NSV720] ユーザ操作ログ収集点数				
	void * pnumrOpelog;						///< [NSV720] ユーザ操作ログNUM_NUM_RUNポインタ  
	void *			pOpeLogHead;			///< [NSV720] 操作ログデータモジュール 						

	// [NSV850]NEXトラブルシュータ対応
	void*			pNexTSErrorInfo;		///< [NSV850] 異常監視用共有データ
	void*			pNexTSErrorInfoHead;	///< [NSV850] 異常監視用共有データモジュール

	TBSHOOT_CONFIG TbShootCfg;				///< [NSV850] TbShoot.cfg情報
	short		TSConnectHostNo;			///< [NSV850] トラブルシュータの接続ホスト（-1:システムメニューから -1以外:TS接続ホスト）
	short		nAfterExecNexTS;			///< [NSV850] トラブルシュータ終了後のRUN起動かどうか
	short		nNexTSPLCCheck;				///< [NSV850] トラブルシュータ終了時にPLCの値をチェックするかどうか

//#ifdef NS_TASK		// for TrendProc
	WORD wProjVerNo;						///< [NSV800] プロジェクトバージョン保持用
	NUM_NUM_RUN host;

	NUM_NUM_RUN* numTSErrStaTag;			///< [NSV850] NEXトラブルシュータ異常監視タグ _ErrSta(コントローラ異常)
	ADDRESS_NUM* TSErrStaTag;				///< [NSV850] NEXトラブルシュータ異常監視タグ _ErrSta(コントローラ異常)

	NUM_NUM_RUN* numTSAlarmFlgTag;			///< [NSV850] NEXトラブルシュータ異常監視タグ _AlarmFlg(ユーザ異常)
	ADDRESS_NUM* TSAlarmFlgTag;				///< [NSV850] NEXトラブルシュータ異常監視タグ _AlarmFlg(ユーザ異常)
//#else				// for RUN
	// 2006.10.13	[NSV660C]イビデン対応
	int				nAlarmLogSave;			///< [NSV660C]アラームログ保存先(0:従来どおり　1:NS本体)

	PANEL_SET_TIME	pnlSetTime;				///< [NSV660C]時刻合わせ情報

	/// 2006.12.22 [APT06-064] 温調不具合 2ワードアドレス対応 書込みの種別取得
	short nWriteType;						/// [APT06-064]書込み種別（0：書込みでない 1:予約 2:予約  3:WRITECMEM）
	
	short nAddrIndexType;					///< [NSV700E] 2007.10.19 DF1はアドレスにi0をつけた場合と、WRITECMEM時のアドレスインデックス値が違う。
											// インデックス処理の種別（0：通常のインデックス処理 1:予約 2:予約 3:WRITECMEMなどの同期書き込み処理）
	
	short nKeepOn;						///< [NSV700]エラー発生後継続実施フラグ
	short nCJKPrior;					///< [NSV700]CJK統合漢字優先順位 
	
	PAGE_FILE_HEAD_OPTION *ppfhPageOption[MAX_SHEET_NO];	///< [NSV700]シート画面ファイルヘッダオプション情報

// 2007.10.02	[NSV700A]日本電産ｷｮｰﾘ向けｽｸﾘｰﾝｾｰﾊﾞ間接指定対応
	PANEL_SCREENSAVER_INFO	pnlScreenSaver;	///< [NSV700A]ｽｸﾘｰﾝｾｰﾊﾞ情報

	/*[NSV710] 2007.12.21 日本電産ｷｮｰﾘ対応*/
	PANEL_TOUCH_CONTROL_INFO	pnlTouchCtrl;	/*[NSV710]ﾀｯﾁｽｲｯﾁ排他制御*/

	/*[NSV810] 2008.07.16 NS15ﾌｧﾝｸｼｮﾝｷｰ対応 */
	PANEL_FUNCKEY_DEVICE_INFO	pnlFunctionKeyInfo;	///< [NSV810] ﾌｧﾝｸｼｮﾝｷｰﾓﾆﾀ/非同期書き込み用保持領域

	short xxxxx;									///<未使用
	
	PPAGE_FILE_HEAD_OPTION_RUN ppfhOptionR[MAX_SHEET_NO];	///< [NSV810] RUN用画面ヘッダ情報へのポインタ

	/*[NSV810] 2008.09.11 ｼｽﾃﾑﾒﾆｭｰXGA化追加仕様 外部調光対応*/
	TIMESTAMP	tsConfirmTime;			/*外部調光設定確認開始時間*/
	BOOL		bConfirmStart;			/*外部調光設定確認開始ﾌﾗｸﾞ*/

	DATALOGGERFILE_CTRL_BIT_INFO pnlDataLoggerFileCtrlBitInfo; // データロガーファイル制御用ビット情報格納用バッファ
																// 2008.10.31 [NSV820]日圧向け個別対応
	
	// 2008/12/04 NT互換時の文字列入力改善対応
	unsigned short nStrIOInput;				// 文字列表示&入力部品からの入力通知フラグ

	/*[NSV820] 2008.12.18 ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送対応*/
	DEVICE_DATA_TRANCE_INFO		pnlDevDataTranceInfo;	///< [NSV820]ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送情報保持領域

	//[NSV820] 2008.12.16 パスワードキーボード改善
	WORD		wPageNum_PWD_POP;
	
	//[NSV820] 画面切換高速化
	DWORD		dwFistDrawTicks;	//先描きが完了したときの時間(チック数)
	BOOL		bSignalError;		//通信エラーフラグ
									//[枠優先描画をしたときの1回目の描画から2回目までの描画開始までの時間が設定値より長い場合は通信エラーと判断し、
									//[先描きされた部品の非表示判定に利用する。
	bool 		bCompleteNormalDraw;///< 描画NormlDraw完了フラグ
	
//#endif
	void*		pContentsOffsetInfo;		///< [NSV823B]PPANEL_CONTENTSID_OFFSETINFO(コンテンツオフセット情報)
	WORD		ContentsNum;				///< [NSV823B]表示中銘板におけるコンテンツ登録数

	BOOL		TimeSetflag;	/*APT10-015*/

	bool		SetFocusFlg;				///< [APT10-062]セットフォーカスフラグ（PostMessageによるWM_LBUTTONUPの検知）

	/*[NS] 2014.09.16 パスワードの間接指定対応*/
	PANEL_INDIRECT_PASSWORD_INFO IndirectPasswordInfo;	//間接指定パスワードINFO

public:
	/* method */
	void setrunwindow(struct _PANEL_RUN_WINDOW *window) {
		pprwGlobal = window;
	}
	struct _PANEL_RUN_WINDOW *getrunwindow() {
		return pprwGlobal;
	}

void setevent_id(event_id id) {
		ev_id = id;
	}
	event_id getevent_id() {
		return ev_id;
	}


	void setmaxopen(int num) {
		nMaxOpen = num;
	}
	void addmaxopen(int num) {
		nMaxOpen += num;
	}
	int getmaxopen() const {
		return nMaxOpen;
	}

	void setchildrunwindow(int id, struct _PANEL_RUN_WINDOW *window) {
		pprwGlobalTb[id] = window;
	}
	struct _PANEL_RUN_WINDOW *getchildrunwindow(int id) {
		return pprwGlobalTb[id];
	}
	struct _PANEL_RUN_WINDOW **getwholechildrunwindow() {
		return &pprwGlobalTb[0];
	}

	void setmodalwindow(HWND window) {
		hModalHwnd = window;
	}
	HWND getmodalwindow() {
		return hModalHwnd;
	}

	void setmovewindow(HWND window) {
		hMoveHwnd = window;
	}
	HWND getmovewindow() {
		return hMoveHwnd;
	}

	void setdummyrunwindow(struct _PANEL_RUN_WINDOW *window) {
		pprwGlobalDmy = window;
	}
	struct _PANEL_RUN_WINDOW *getdummyrunwindow() {
		return pprwGlobalDmy;
	}

	void setpanelinstance(HINSTANCE instance) {
		hInstancePanel = instance;
	}
	HINSTANCE getpanelinstance() {
		return hInstancePanel;
	}

	///デフォルト言語リソースのGet,Set
	void setresourceinstance(HINSTANCE instance) {
		hInstancePanelRC = instance;
	}
	HINSTANCE getresourceinstance() {
		return hInstancePanelRC;
	}


	///[NSV670]リソースのデータモジュール化 データモジュールのGET。
	void *get_hInstance_DataPoint(HINSTANCE hObject) {
		PEMU_HANDLE	pLom;
		if ( hObject == NULL ) {return NULL;}
		pLom = (PEMU_HANDLE)hObject;
		if( pLom->type!=WEM_HT_FILE ) {return NULL;}
		return pLom->loc.datamod.pmod;
	}


	void setkeyboardinstance(HINSTANCE instance) {
		hInstanceRK = instance;
	}
	HINSTANCE getkeyboardinstance() {
		return hInstanceRK;
	}

	void setkeyboardfunc(VIRTUALKEYPROC proc) {
		RKDLLKeyboard = proc;
	}
	VIRTUALKEYPROC getkeyboardfunc() {
		return RKDLLKeyboard;
	}

	void settenkeyinstance(HINSTANCE instance) {
		hInstanceRTK = instance;
	}
	HINSTANCE gettenkeyinstance() {
		return hInstanceRK;
	}

	void settenkeyfunc(VIRTUALTKEYPROC proc) {
		RTKDLLTenKey = proc;
	}
	VIRTUALTKEYPROC gettenkeyfunc() {
		return RTKDLLTenKey;
	}

	void setdrawinstance(HINSTANCE instance) {
		/* NOT CALLED */
		hInstanceDraw = instance;
	}
	HINSTANCE getdrawinstance() {
		return hInstanceDraw;
	}

	void setoemmode(WORD oem) {
		wOEMMode = oem;
	}
	WORD getoemmode() {
		return wOEMMode;
	}

	void setapplicationname(_TCHAR *name) {
		lstrcpy(szAppName, name);
	}
	_TCHAR *getapplicationname() {
		return &szAppName[0];
	}
	int getapplicationnamelength() const {
		return sizeof(szAppName) / sizeof(*szAppName);
	}

	void setframetitle(_TCHAR *name) {
		lstrcpy(szFrameTitle, name);
	}
	_TCHAR *getframetitle() {
		return &szFrameTitle[0];
	}
	int getframetiltelength() const {
		return sizeof(szFrameTitle) / sizeof(*szFrameTitle);
	}

	void setchildname(_TCHAR *name) {
		lstrcpy(szChildName, name);
	}
	_TCHAR *getchildname() {
		return &szChildName[0];
	}
	int getchildnamelength() const {
		return sizeof(szChildName) / sizeof(*szChildName);
	}

	void setpopupchildname(int num, _TCHAR *name) {
		lstrcpy(szChildNameSub[num], name);
	}
	_TCHAR *getpopupchildname(int num) {
		return &szChildNameSub[num][0];
	}

	void setframewidth(int width) {
		iFrameWidth = width;
	}
	int getframewidth() const {
		return iFrameWidth;
	}

	void setframeheight(int height) {
		iFrameHeight = height;
	}
	int getframeheight() const {
		return iFrameHeight;
	}

	void setclientframewidth(int width) {
		iFrameClientWidth = width;
	}
	int getclientframewidth() const {
		return iFrameClientWidth;
	}

	void setclientframeheight(int height) {
		iFrameClientHeight = height;
	}
	int getclientframeheight() const {
		return iFrameClientHeight;
	}

	void setdesktopwidth(int width) {
		iDeskTopWidth = width;
	}
	int getdesktopwidth() const {
		return iDeskTopWidth;
	}

	void setdesktopheight(int height) {
		iDeskTopHeight = height;
	}
	int getdesktopheight() const {
		return iDeskTopHeight;
	}

	void setcommandbarheight(int height) {
		iCommandBarHight = height;
	}
	int getcommandbarheight() const {
		return iCommandBarHight;
	}

	_TCHAR *getprojectdatapath() {
		return &szPath[0];
	}
	int getprojectdatapathlength() const {
		return sizeof(szPath) / sizeof(*szPath);
	}

	_TCHAR *getprojectname() {
		return &szProject[0];
	}

	_TCHAR *getprojectpath() {
		return &szProjPath[0];
	}

	void setprojectdatapath(_TCHAR *name) {
		lstrcpy(szPath, name);
	}

	void setframewindow(HWND window) {
		hWndFrame = window;
	}
	HWND getframewindow() {
		return hWndFrame;
	}

	void setmessagewindow(HWND window) {
		hWnd = window;
	}
	HWND getmessagewindow() {
		return hWnd;
	}

	void setmenuwindow(HMENU window) {
		hMenu = window;
	}
	HMENU getmenuwindow() {
		return hMenu;
	}

	void setcommandbarwindow(HWND window) {
		hWndCommand = window;
	}
	HWND getcommandbarwindow() {
		return hWndCommand;
	}

	void setcursormode(unsigned short val) {
		nCursorMode = val;
	}
	unsigned short getcursormode() const {
		return nCursorMode;
	}

	void settitle(unsigned short val) {
		nTitle = val;
	}
	unsigned short gettitle() const {
		return nTitle;
	}

	void setmenu(unsigned short val) {
		nMenu = val;
	}
	unsigned short getmenu() const {
		return nMenu;
	}

	void setfullscreen(unsigned short val) {
		nFullScreen = val;
	}
	unsigned short getfullscreen() const {
		return nFullScreen;
	}

	void setprojectload(unsigned short val) {
		nProjLoad = val;
	}
	unsigned short getprojectload() const {
		return nProjLoad;
	}

	void setcaption(unsigned short val) {
		nCaption = val;
	}
	unsigned short getcaption() const {
		return nCaption;
	}
	
	void setcaptionhost(unsigned short val) {// 2008.01.28	画面データ確認時のﾎｽﾄ名称表示／非表示機能対応
		nCaptionHost = val;
	}
	unsigned short getcaptionhost() const {// 2008.01.28	画面データ確認時のﾎｽﾄ名称表示／非表示機能対応
		return nCaptionHost;
	}
	void setonerror(unsigned short val) {
		nOnError = val;
	}
	unsigned short getonerror() const {
		return nOnError;
	}

	void setonremote(unsigned short val) {
		nOnRemote = val;
	}
	unsigned short getonremote() const {
		return nOnRemote;
	}

	void setonerrorend(unsigned short val) {
		nOnErrEnd = val;
	}
	unsigned short getonerrorend() const {
		return nOnErrEnd;
	}

	void setsystemquit(unsigned short val) {
		nSysQuit = val;
	}
	unsigned short getsystemquit() const {
		return nSysQuit;
	}

	void setblockdoubleclick(unsigned short val) {
		nStopDblclk = val;
	}
	unsigned short getblockdoubleclick() const {
		return nStopDblclk;
	}

	void setchangewindowsize(unsigned short val) {
		nChangeWin = val;
	}
	unsigned short getchangewindowsize() const {
		return nChangeWin;
	}

	void setchangewindowrect(unsigned short val) {
		nChangeWinRect = val;
	}
	unsigned short getchangewindowrect() const {
		return nChangeWinRect;
	}

	void setdebugmode(unsigned short val) {
		nDebugMode = val;
	}
	unsigned short getdebugmode() const {
		return nDebugMode;
	}

	void setdebuggetdllinfo(unsigned short val) {
		nDebugGetDllInfo = val;
	}
	unsigned short getdebuggetdllinfo() const {
		return nDebugGetDllInfo;
	}

	void setdebuggetpartsinfo(unsigned short val) {
		nDebugGetPartsInfo = val;
	}
	unsigned short getdebuggetpartsinfo() const {
		return nDebugGetPartsInfo;
	}

	void setdebuginit(unsigned short val) {
		nDebugInit = val;
	}
	unsigned short getdebuginit() const {
		return nDebugInit;
	}

	void setdebugquit(unsigned short val) {
		nDebugQuit = val;
	}
	unsigned short getdebugquit() const {
		return nDebugQuit;
	}

	void setdebugrefresh(unsigned short val) {
		nDebugReflesh = val;
	}
	unsigned short getdebugrefresh() const {
		return nDebugReflesh;
	}

	void setdebugonevent(unsigned short val) {
		nDebugOnEvent = val;
	}
	unsigned short getdebugonevent() const {
		return nDebugOnEvent;
	}

	void setdebugoffevent(unsigned short val) {
		nDebugOffEvent = val;
	}
	unsigned short getdebugoffevent() const {
		return nDebugOffEvent;
	}

	void setdebugflickeron(unsigned short val) {
		nDebugFlickerOn = val;
	}
	unsigned short getdebugflickeron() const {
		return nDebugFlickerOn;
	}

	void setdebugflickeroff(unsigned short val) {
		nDebugFlickerOff = val;
	}
	unsigned short getdebugflickeroff() const {
		return nDebugFlickerOff;
	}

	void setdebugconfirm(unsigned short val) {
		nDebugConfirm = val;
	}
	unsigned short getdebugconfirm() const {
		return nDebugConfirm;
	}

	void setdebuglistbar(unsigned short val) {
		nDebugListBar = val;
	}
	unsigned short getdebuglistbar() const {
		return nDebugListBar;
	}

	void setdebugnextcell(unsigned short val) {
		nDebugNextCell = val;
	}
	unsigned short getdebugnextcell() const {
		return nDebugNextCell;
	}

	void setdebugtimer(unsigned short val) {
		nDebugTimer = val;
	}
	unsigned short getdebugtimer() const {
		return nDebugTimer;
	}

	void setdebugpostquery(unsigned short val) {
		nDebugPostQuery = val;
	}
	unsigned short getdebugpostquery() const {
		return nDebugPostQuery;
	}

	void setdebugstop(unsigned short val) {
		nStopDebug = val;
	}
	unsigned short getdebugstop() const {
		return nStopDebug;
	}

	void setverbosedetail(unsigned short val) {
		nVerDetail = val;
	}
	unsigned short getverbosedetail() const {
		/* NOT USED */
		return nVerDetail;
	}

	void setmultistart(unsigned short val) {
		nWStart = val;
	}
	unsigned short getmultistart() const {
		return nWStart;
	}

	void setf10issys(unsigned short val) {
		nF10KeyIsSys = val;
	}
	unsigned short getf10issys() const {
		/* NOT USED */
		return nF10KeyIsSys;
	}

	void setlangchanged(unsigned short val) {
		nLangChanged = val;
	}
	unsigned short getlangchanged() const {
		/* NOT USED */
		return nLangChanged;
	}

	void setradiooff(unsigned short val) {
		nRadiOld = val;
	}
	unsigned short getradiooff() const {
		return nRadiOld;
	}

	void settestmode(unsigned short val) {
		nTestMode = val;
	}
	unsigned short gettestmode() const {
		return nTestMode;
	}

	void setoldvlinks(unsigned short val) {
		nOldVlinks = val;
	}
	unsigned short getoldvlinks() const {
		return nOldVlinks;
	}

	void setchangesamepage(unsigned short val) {
		nSamePageChange = val;
	}
	unsigned short getchangesamepage() const {
		return nSamePageChange;
	}

	void setmessagevalid(unsigned short val) {
		nMessageValid= val;
	}
	unsigned short getmessagevalid() const {
		return nMessageValid;
	}

	void setinit(unsigned short val) {
		nInit = val;
	}
	unsigned short getinit() const {
		return nInit;
	}

	void setframeset(unsigned short val) {
		nFrameSet = val;
	}
	unsigned short getframeset() const {
		return nFrameSet;
	}

	void setclearback(unsigned short val) {
		/* NOT USED */
		nClearBack = val;
	}
	unsigned short getclearback() const {
		return nClearBack;
	}

	void setdefaultlanguage(unsigned short val) {
		/* NOT USED */
		nDefaultLang = val;
	}
	unsigned short getdefaultlanguage() const {
		return nDefaultLang;
	}

	void setdebug5(unsigned short val) {
		nDebug5 = val;
	}
	unsigned short getdebug5() const {
		/* NOT USED */
		return nDebug5;
	}

	void setdisplaystatus(unsigned short val) {
		nDispStatus = val;
	}
	unsigned short getdisplaystatus() const {
		return nDispStatus;
	}

	void setwindowstyle(WORD style) {
		nWindowStyle = style;
	}
	WORD getwindowstyle() {
		return nWindowStyle;
	}

	void setdefaultwindowstyle(WORD style) {
		ulOrgStyle = style;
	}
	ULONG getdefaultwindowstyle() {
		return ulOrgStyle;
	}

	void setextenddefaultwindowstyle(WORD style) {
		ulOrgExtStyle = style;
	}
	WORD getextenddefaultwindowstyle() {
		return ulOrgExtStyle;
	}

	//////////////////////////////////////////////////////////////////////
	/// VLINKS I/F関連
	void sethMem(int num, HANDLE handle) {
		hMem[num] = handle;
	}
	HANDLE gethMem(int num) {
		return hMem[num];
	}
	void setvlinks(int num, HANDLE handle) {
		hVlinks[num] = handle;
	}
	HANDLE getvlinks(int num) {
		return hVlinks[num];
	}
	HANDLE *getvlinksaddr(int num) {
		return &hVlinks[num];
	}

	void setvlinknum(int num, int val) {
		nVlinkNum[num] = val;
	}
	int getvlinknum(int num) const {
		return nVlinkNum[num];
	}
	void setsbswcb(int num, WORD *val) {
#if SEM_LOCKCHECK ///セマフォデッドロックチェック用
	printf("SEM_LOCKCHECK %s, %d", __FILE__, __LINE__ );
#endif
		SbExclusion sema;  ///SB/SW領域排他制御(SB)
		wSBSWCB[num] = val;
	}
	WORD *getsbswcb(int num) {
		return wSBSWCB[num];
	}
	void *clearsbswcb(int num, char parm, size_t size) {
#if SEM_LOCKCHECK ///セマフォデッドロックチェック用
	printf("SEM_LOCKCHECK %s, %d", __FILE__, __LINE__ );
#endif
		SbExclusion sema;  ///SB/SW領域排他制御(SB)
		return memset(wSBSWCB[num], 0, size);
	}
	void *movesbswcb(int num, USHORT mark, void *src, size_t size) {
#if SEM_LOCKCHECK ///セマフォデッドロックチェック用
	printf("SEM_LOCKCHECK %s, %d", __FILE__, __LINE__ );
#endif
		SbExclusion sema;  ///SB/SW領域排他制御(SB)
		return memmove(wSBSWCB[num] + mark, src, size);
	}

	void setcw(int num, WORD *val) {
#if SEM_LOCKCHECK ///セマフォデッドロックチェック用
	printf("SEM_LOCKCHECK %s, %d", __FILE__, __LINE__ );
#endif
		SwExclusion sema;  ///SB/SW領域排他制御(SW)
		wCW[num] = val;
	}
	WORD *getcw(int num) {
		return wCW[num];
	}
	void *clearcw(int num, char parm, size_t size) {
#if SEM_LOCKCHECK ///セマフォデッドロックチェック用
	printf("SEM_LOCKCHECK %s, %d", __FILE__, __LINE__ );
#endif
		SwExclusion sema;  ///SB/SW領域排他制御(SW)
		return memset(wCW[num], parm, size);
	}

	void *movetocw(int num, ULONG mark, void *src, size_t size) {
#if SEM_LOCKCHECK ///セマフォデッドロックチェック用
	printf("SEM_LOCKCHECK %s, %d", __FILE__, __LINE__ );
#endif
		SwExclusion sema;  ///SB/SW領域排他制御(SW)
		return memmove(wCW[num] + mark, src, size);
	}

	void *movefromcw(void *src, int num, ULONG mark, size_t size) {
#if SEM_LOCKCHECK ///セマフォデッドロックチェック用
	printf("SEM_LOCKCHECK %s, %d", __FILE__, __LINE__ );
#endif
		SwExclusion sema;  ///SB/SW領域排他制御(SW)
		return memmove(src, wCW[num] + mark, size);
	}

	void setsbswcbsize(int num, ULONG val) {
		ulSBSWCBSize[num] = val;
	}
	ULONG getsbswcbsize(int num) {
		/* NOT USED */
		return ulSBSWCBSize[num];
	}

	void setcwsize(int num, ULONG val) {
		ulCWSize[num] = val;
	}
	ULONG getcwsize(int num) {
		return ulCWSize[num];
	}

	void setcbmin(int num, LONG val) {
		lCBMin[num] = val;
	}
	LONG getcbmin(int num) {
		return lCBMin[num];
	}

	void setcbmax(int num, LONG val) {
		lCBMax[num] = val;
	}
	LONG getcbmax(int num) {
		return lCBMax[num];
	}

	void setcwmin(int num, LONG val) {
		lCWMin[num] = val;
	}
	LONG getcwmin(int num) {
		return lCWMin[num];
	}

	void setcwmax(int num, LONG val) {
		lCWMax[num] = val;
	}
	LONG getcwmax(int num) {
		return lCWMax[num];
	}

	void setwPCState(int num, WORD val) {
		wPCState[num] = val;
	}
	WORD getwPCState(int num) {
		return wPCState[num];
	}
	
	void setvsmeminterval(WORD val) {
		wVsmemInterval = val;
	}
	WORD getvsmeminterval() {
		return wVsmemInterval;
	}
	void addvsmeminterval(WORD val) {
		wVsmemInterval += val;
	}

	void setcomminterval(WORD val) {
		wCommInterval = val;
	}
	WORD getcomminterval() {
		return wCommInterval;
	}

	void setlanguage(WORD val) {
		wLangNum = val;
	}
	WORD getlanguage() {
		return wLangNum;
	}
	WORD *getlanguageaddr() {
		return &wLangNum;
	}

/* XXX */ /* Why do you call "memcpy"? */
	void *copylanguage(void *src) {
		return memcpy(&wLangNum, src, sizeof(WORD));
	}

	TIMESTAMP *getlastevent() {
		return &tsLastEvent;
	}

	void setvlinkssize(int a, int b, ULONG val) {
		ulVlinksSize[a][b] = val;
	}
	ULONG getvlinkssize(int a, int b) {
		return ulVlinksSize[a][b];
	}

	void setvlinksreopencount(int num, ULONG val) {
		ulVlinksReopenCount[num] = val;
	}
	void incrementvlinksreopencount(int num) {
		ulVlinksReopenCount[num]++;
	}
	ULONG getvlinksreopencount(int num) {
		return ulVlinksReopenCount[num];
	}

	void setmessagecommtime(ULONG val) {
		ulMsgCommTime = val;
	}
	ULONG getmessagecommtime() {
		return ulMsgCommTime;
	}

	void setmessagetranstime(ULONG val) {
		ulMsgTrnsTime = val;
	}
	ULONG getmessagetranstime() {
		return ulMsgTrnsTime;
	}

	void setretryvsmem(ULONG val) {
		ulVsmemRetry = val;
	}
	ULONG getretryvsmem() {
		return ulVsmemRetry;
	}

	_TCHAR *getinput() {
		return &szInput[0];
	}
	void setinput(int num, _TCHAR parm) {
		szInput[num] = parm;
	}
	void *clearinput(char parm) {
		return memset(szInput, parm, sizeof(szInput));
	}
	void *shiftinput(){
		return memmove(&szInput[wCursorPos], &szInput[wCursorPos + 1], sizeof(szInput) * sizeof(_TCHAR));
	}

	void setcursorposition(WORD val) {
		wCursorPos = val;
	}
	void addcursorposition(int val) {
		wCursorPos += val;
	}
	WORD getcursorposition() {
		return wCursorPos;
	}

	void setmaxinputlength(WORD val) {
		wMaxInput = val;
	}
	WORD getmaxinputlength() {
		return wMaxInput;
	}

	void setinputlength(WORD val) {
		wInputLen = val;
	}
	void addinputlength(int val) {
		wInputLen += val;
	}

	WORD getinputlength() {
		return wInputLen;
	}

	void setmaxdll(ULONG val) {
		ulMaxDll = val;
	}
	ULONG getmaxdll() {
		return ulMaxDll;
	}

	void setmaxdllaction(ULONG val) {
		ulMaxActInDll = val;
	}
	ULONG getmaxdllaction() {
		return ulMaxActInDll;
	}

	void setdllamount(ULONG val) {
		ulDllNum = val;
	}
	ULONG getdllamount() {
		return ulDllNum;
	}
	ULONG *getdllamountaddr() {
		return &ulDllNum;
	}

	void setdllinfo(PPANEL_DLL_INFO val) {
		ppdiDll = val;
	}
	PPANEL_DLL_INFO getdllinfo() {
		return ppdiDll;
	}
	PPANEL_DLL_INFO getdllinfo(int num) {
		return &ppdiDll[num];
	}
	PPANEL_DLL_INFO *getdllinfoaddr() {
		return &ppdiDll;
	}
	void *movetodllinfo(void *dll, size_t size){
		return memmove(ppdiDll, dll, size);
	}

	void setcommandline(LPTSTR str) {
		lptstrCommandLIne = str;
	}
	LPTSTR getcommandline() {
		return lptstrCommandLIne;
	}

	_TCHAR *getsystemdirectory() {
		return &szSysdir[0];
	}
	void setsystemdirectory(int num, _TCHAR parm) {
		szSysdir[num] = parm;
	}
	
	_TCHAR *getdefaultproject() {
		return &szDefProj[0];
	}
	_TCHAR getdefaultproject(int num) {
		return szDefProj[num];
	}
	void copydefaultproject(LPCWSTR buffer) {
		lstrcpy(szDefProj, buffer);
	}

	void setprojectdata(PROJECT_FILE *val) {
		pprjfileData = val;
	}
	PROJECT_FILE *getprojectdata() {
		return pprjfileData;
	}

	void setpassworddata(PPANEL_PASSWORD_DATA val) {
		pppasswordData = val;
	}
	PPANEL_PASSWORD_DATA getpassworddata() {
		return pppasswordData;
	}

	void setdatedata(PPANEL_DATETIME val) {
		ppdData = val;
	}
	PPANEL_DATETIME getdatedata() {
		return ppdData;
	}

	/*[NS] 2014.09.16 パスワードの間接指定対応*/
	void setIndirectPWInfo(PPANEL_INDIRECT_PASSWORD_INFO val) {					//パスワード間接指定情報をセットする
		memcpy(&(IndirectPasswordInfo), val, sizeof(PANEL_INDIRECT_PASSWORD_INFO));
	}

	PPANEL_INDIRECT_PASSWORD_INFO getIndirectPWInfo() {							//パスワード間接指定情報のポインタを取得する
		return &(IndirectPasswordInfo);
	}

	unsigned short getIndirectPasswordFlag() {									//パスワード間接指定フラグを取得する(0：間接指定を使用しない;1：間接指定)
		return pprjfileData->PnlCommonProject.PopFlag.bt.bIndirectPassword;		
	}

	void setIndirectPasswordFlag(unsigned short flag) {									//パスワード間接指定フラグを取得する(0：間接指定を使用しない;1：間接指定)
		if (pprjfileData){
			 pprjfileData->PnlCommonProject.PopFlag.bt.bIndirectPassword = flag;		
		}
	}

	void setcmdllinstance(int num, HINSTANCE val) {
		hInstanceCMDLL[num] = val;
	}
	HINSTANCE getcmdllinstance(int num) {
		return hInstanceCMDLL[num];
	}

	void setstruct2string(int num, PNLLDSTRUCT2STRING val) {
		procStruct2String[num] = val;
	}
	PNLLDSTRUCT2STRING getstruct2string(int num) {
		return procStruct2String[num];
	}

	void setstruct2stringindex(int num, PNLLDSTRUCT2STRINGINDEX val) {
		procStruct2StringIndex[num] = val;
	}
	PNLLDSTRUCT2STRINGINDEX getstruct2stringindex(int num) {
		return procStruct2StringIndex[num];
	}

	void setstring2struct(int num, PNLLDSTRING2STRUCT val) {
		procString2Struct[num] = val;
	}
	PNLLDSTRING2STRUCT getstring2struct(int num) {
		return procString2Struct[num];
	}

	void setopen(int num, PNLLDOPEN val) {
		procOpen[num] = val;
	}
	PNLLDOPEN getopen(int num) {
		return procOpen[num];
	}

	void setclose(int num, PNLLDCLOSE val) {
		procClose[num] = val;
	}
	PNLLDCLOSE getclose(int num) {
		return procClose[num];
	}

	void setsendmessage(int num, PNLLDSENDMSG val) {
		procSendMsg[num] = val;
	}
	PNLLDSENDMSG getsendmessage(int num) {
		return procSendMsg[num];
	}

	void setreceivemessage(int num, PNLLDRECVMSG val) {
		procRecvMsg[num] = val;
	}
	PNLLDRECVMSG getreceivemessage(int num) {
		return procRecvMsg[num];
	}

	void setstartcommand(int num, PNLLDSTARTCM val) {
		procStartCm[num] = val;
	}
	PNLLDSTARTCM getstartcommand(int num) {
		return procStartCm[num];
	}

	void seterrorfunction(int num, PNLLDERRORFUNC val) {
		procErrorFunc[num] = val;
	}
	PNLLDERRORFUNC geterrorfunction(int num) {
		return procErrorFunc[num];
	}

	void setdeviceinfo(int num, PNLLDDEVICEINFO val) {
		procDeviceInfo[num] = val;
	}
	PNLLDDEVICEINFO getdeviceinfo(int num) {
		return procDeviceInfo[num];
	}


	void setmaxparts(ULONG val) {
		ulMaxPartsDll = val;
	}
	ULONG getmaxparts() {
		return ulMaxPartsDll;
	}

	void setpartsdllinfo(PPANEL_PARTSDLL_INFO val) {
		pppdiDll = val;
	}
	PPANEL_PARTSDLL_INFO getpartsdllinfo() {
		return pppdiDll;
	}
	PPANEL_PARTSDLL_INFO getpartsdllinfoaddr(int num) {
		return &pppdiDll[num];
	}

	void setalarmdata(void *val) {
		pAlarm = val;
	}
	void *getalarmdata() {
		return pAlarm;
	}

	void setinitpage(short val) {
		nInitPageNo = val;
	}
	short getinitpage() const {
		return nInitPageNo;
	}

	void setbufferlines(int val) {
		iBufLines = val;
	}
	int getbufferlines() const {
		return iBufLines;
	}

	void setbufferlineson(int val) {
		iBufLinesOn = val;
	}
	int getbufferlineson() const {
		return iBufLinesOn;
	}

	void setbuffernow(int val) {
		iBufNow = val;
	}
	int getbuffernow() const {
		return iBufNow;
	}

	void setdebugwindow(ULONG val) {
		ulDebugWindow = val;
	}
	ULONG getdebugwindow() {
		return ulDebugWindow;
	}

	/* the same name... sign... */
	void setdebughandler(HWND val) {
		hWndDebug = val;
	}
	HWND getdebughander() {
		return hWndDebug;
	}

	void setcharwitdh(int val) {
		cxChar = val;
	}
	int getcharwidth() const {
		return cxChar;
	}

	void setcharheight(int val) {
		cyChar = val;
	}
	int getcharheight() const {
		return cyChar;
	}

	void setdscoffset(int val) {
		iDscOfst = val;
	}
	int getdscoffset() const {
		return iDscOfst;
	}

	void setlineheight(int val) {
		cyDesc = val;
	}
	int getlineheight() const {
		return cyDesc;
	}

	void setcaps(int val) {
		cxCaps = val;
	}
	int getcaps() const {
		return cxCaps;
	}

	void settotaltext(int val) {
		cxTextTotal = val;
	}
	int gettotaltext() const {
		return cxTextTotal;
	}

	void sethscrollmax(int val) {
		iHscrollMax = val;
	}
	int gethscrollmax() const {
		return iHscrollMax;
	}

	void setvscrollmax(int val) {
		iVscrollMax = val;
	}
	int getvscrollmax() const {
		return iVscrollMax;
	}

	void sethscrollposition(int val) {
		iHscrollPos = val;
	}
	int gethscrollposition() const {
		return iHscrollPos;
	}
	void addhscrollposition(int val) {
		iHscrollPos += val;
	}

	void setvscrollposition(int val) {
		iVscrollPos = val;
	}
	int getvscrollposition() const {
		return iVscrollPos;
	}
	void addvscrollposition(int val) {
		iVscrollPos += val;
	}

	void setxclient(int val) {
		cxClient= val;
	}
	int getxclient() const {
		return cxClient;
	}

	void setyclient(int val) {
		cyClient = val;
	}
	int getyclient() const {
		return cyClient;
	}

	void setbufferstart(int val) {
		iBufStart = val;
	}
	int getbufferstart() const {
		return iBufStart;
	}

	void setdebugbuffer(_TCHAR *val) {
		ptcDebugBuf = val;
	}
	_TCHAR *getdebugbuffer(int num = 0) {
		return &ptcDebugBuf[num];
	}
	void *cleardebugbuffer(char parm, size_t size) {
		return memset(ptcDebugBuf, parm, size);
	}

	void setsequence(ULONG val) {
		ulSequence = val;
	}
	void incrementsequence() {
		ulSequence++;
	}
	ULONG getsequence() {
		return ulSequence;
	}

	void setesmmanageinstance(HINSTANCE val) {
		hInstESMMng = val;
	}
	HINSTANCE getesmmanageinstance() {
		return hInstESMMng;
	}

	void setesmmanage(ESMMNGPROC val) {
		procESMMng = val;
	}
	ESMMNGPROC getesmmanage() {
		return procESMMng;
	}

	void setquittype(WORD val) {
		wQuitType = val;
	}
	WORD getquittype() {
		return wQuitType;
	}

	void setsheetinfo(ULONG val) {
		ulSheet = val;
	}
	ULONG getsheetinfo() {
		return ulSheet;
	}

	void setsheetorg(ULONG val) {
		ulSheetOrg = val;
	}
	ULONG getsheetorg() {
		return ulSheetOrg;
	}

	void setpagefilehead(int num, PAGE_FILE_HEAD *val) {
		ppfhPage[num] = val;
	}
	PAGE_FILE_HEAD *getpagefilehead(int num) {
		return ppfhPage[num];
	}
	PAGE_FILE_HEAD **getpagefileheadaddr(int num) {
		return &ppfhPage[num];
	}

	void setpaneldata(int num, PPANEL_DATA *val) {
		pppdPage[num] = val;
	}
	PPANEL_DATA *getpaneldata(int num) {
		return pppdPage[num];
	}
	PPANEL_DATA **getpaneldataaddr(int num) {
		return &pppdPage[num];
	}

	void setsheetparts(int num, WORD val) {
		wSheetHead[num] = val;
	}
	WORD getsheetparts(int num) {
		return wSheetHead[num];
	}

	void setnewtime(DWORD val) {
		dwNewTime = val;
	}

	void setreadtime(DWORD val) {
		dwReadTime = val;
	}

	void setoemhandler(HINSTANCE val) {
		hOemhalInst = val;
	}
	HINSTANCE getoemhandler() {
		return hOemhalInst;
	}

	void setpadonevent(OEMHALPADONEVENTPROC val) {
		procPadOnEvent = val;
	}
	OEMHALPADONEVENTPROC getpadonevent() {
		return procPadOnEvent;
	}

	void setgetresumestate(OEMHALGETRESUMESTATEPROC val) {
		procGetResumeState = val;
	}

	void setresetresumestate(OEMHALRESETRESUMESTATEPROC val) {
		procResetResumeState = val;
	}

	void setmacroinstance(HINSTANCE val) {
		hInstanceMacro = val;
	}
	HINSTANCE getmacroinstance() {
		/* NOT USED */
		return hInstanceMacro;
	}

	void setmacrorun(MACRORUNPROC val) {
		procMacroRun = val;
	}
	MACRORUNPROC getmacrorun() {
		return procMacroRun;
	}

	void setcyclicthreadquit(short val) {
		bCyclicThreadQuit = val;
	}
	short getcyclicthreadquit() const {
		return bCyclicThreadQuit;
	}

	void settimeeventthreadquit(short val) {
		bTimeEventThreadQuit = val;
	}
	short gettimeeventthreadquit() const {
		return bTimeEventThreadQuit;
	}

	void setlocalmemorysize(ULONG val) {
		ulLocalStaticMemSize = val;
	}
	ULONG getlocalmemorysize() {
		/* NOT CALLED */
		return ulLocalStaticMemSize;
	}

	void setlocalmemoryhead(int num, ULONG val) {
		ulLocalStaticMemHead[num] = val;
	}
	ULONG getlocalmemoryhead(int num) {
		return ulLocalStaticMemHead[num];
	}

	void setlocalmemory(BYTE *val) {
		pLocalStaticMem = val;
	}
	BYTE *getlocalmemory() {
		return pLocalStaticMem;
	}

	void setoperationlog(void *val) {
		pOperationLog = val;
	}
	void *getoperationlog() {
		return pOperationLog;
	}

	void setmacroerrorlog(void *val) {
		pMacroErrorLog = val;
	}
	void *getmacroerrorlog() {
		return pMacroErrorLog;
	}

	void settrenddata(void *val) {
		pTrend = val;
	}
	void *gettrenddata() {
		return pTrend;
	}

	void setdatablockdata(void *val) {
		pDBlock = val;
	}
	void *getdatablockdata() {
		return pDBlock;
	}
	/* hoge */
	/* alarm function */
	void setalarminstance(HINSTANCE instance) {
		hInstanceAlarm = instance;
	}
	HINSTANCE getalarminstance() {
		return hInstanceAlarm;
	}
	void setalarmcall(ALARMINITPROC init,
			  ALARMQUITPROC quit,
			  ALARMCHECKPROC check,
			  ALARMSAVEPROC save,
			  ALARMSETPROC alarmset,
			  ALARMMSGPROC msg,
			  ALARMCLEARPROC clear) {
		procAlarmInit = init;
		procAlarmQuit = quit;
		procAlarmCheck = check;
		procAlarmSave = save;
		procAlarmSet = alarmset;
		procAlarmMsg = msg;
		procAlarmClear = clear;
	}
	bool isalarminit() {
		return procAlarmInit != NULL;
	}
	bool isalarmquit() {
		return procAlarmQuit != NULL;
	}
	bool isalarmcheck() {
		return procAlarmCheck != NULL;
	}
	bool isalarmsave() {
		return procAlarmSave != NULL;
	}
	bool isalarmset() {
		return procAlarmSet != NULL;
	}
	bool isalarmmsg() {
		return procAlarmMsg != NULL;
	}
	bool isalarmclear() {
		return procAlarmClear != NULL;
	}
	void *alarminit(void *handle, WORD ring, int *size, int *code, short mode) {
		return procAlarmInit(handle, ring, size, code, mode);
	}
	void alarmquit(void *handle) {
		procAlarmQuit(handle);
	}
#ifdef FILETIME_VERSION
	void alarmcheck(void *handle, FILETIME *time, WORD page, short mode) {
		procAlarmCheck(handle, time, page, mode);
	}
#else /* !FILETIME_VERSION */
	void alarmcheck(void *handle, time_t *time, WORD page, short mode) {
		procAlarmCheck(handle, time, page, mode);
	}
#endif /* FILETIME_VERSION */
	int alarmsave(void *handle, short type) {
		return procAlarmSave(handle, type);
	}
	void alarmset(void *handle, short type, short mode) {
		procAlarmSet(handle, type, mode);
	}
	int alarmmsg(void *handle, WORD id, WORD lang, TCHAR *message) {
		return procAlarmMsg(handle, id, lang, message);
	}
	void alarmclear(void *handle, short type) {
		procAlarmClear(handle, type);
	}

	/* trend function */
	void settrendinstance(HINSTANCE instance) {
		hInstanceTrend = instance;
	}
	HINSTANCE gettrendinstance() {
		return hInstanceTrend;
	}
	void settrendcall(
		TRENDINITPROC init,
		TRENDQUITPROC quit,
		TRENDCHECKPROC check,
		TRENDSETPROC trendset,
		TRENDACCESSPROC access) {
		procTrendInit = init;
		procTrendQuit = quit;
		procTrendCheck = check;
		procTrendSet = trendset;
		procTrendAccess = access;
	}
	bool istrendinit() {
		return procTrendInit != NULL;
	}
	bool istrendquit() {
		return procTrendQuit != NULL;
	}
	bool istrendcheck() {
		return procTrendCheck != NULL;
	}
	bool istrendset() {
		return procTrendSet != NULL;
	}
	bool istrendaccess() {
		return procTrendAccess != NULL;
	}
	void *trendinit(void *handle, int *result, int mode) {
		return procTrendInit(handle, result, mode);
	}
	void trendquit(void *handle) {
		procTrendQuit(handle);
	}
#ifdef FILETIME_VERSION
	void trendcheck(void *handle, FILETIME *time) {
		procTrendCheck(handle, time);
	}
#else /* !FILETIME_VERSION */
	void trendcheck(void *handle, TIMESTAMP *time, int type) {
		procTrendCheck(handle, time, type);
	}
#endif /* FILETIME_VERSION */
	void trendset(void *handle, short type) {
		procTrendSet(handle, type);
	}
	int trendaccess(void *handle, short type, short group) {
		return procTrendAccess(handle, type, group);
	}

	/* dblock function */
	void setdblockinstance(HINSTANCE instance) {
		hInstanceDBlock = instance;
	}
	HINSTANCE getdblockinstance() {
		return hInstanceDBlock;
	}
	void setdblockcall(
		DBLOCKINITPROC init,
		DBLOCKQUITPROC quit,
		DBLOCKCHECKPROC check,
		DBLOCKSETPROC dbset,
		DBLOCKACCESSPROC access) {
		procDBlockInit = init;
		procDBlockQuit = quit;
		procDBlockCheck = check;
		procDBlockSet = dbset;
		procDBlockAccess = access;
	}
	bool isdblockinit() {
		return procDBlockInit != NULL;
	}
	bool isdblockquit() {
		return procDBlockQuit != NULL;
	}
	bool isdblockcheck() {
		return procDBlockCheck != NULL;
	}
	bool isdblockset() {
		return procDBlockSet != NULL;
	}
	bool isdblockaccess() {
		return procDBlockAccess != NULL;
	}
	void *dblockinit(void *handle, int *result) {
		return procDBlockInit(handle, result);
	}
	void dblockquit(void *handle) {
		procDBlockQuit(handle);
	}
	void dblockcheck(void *handle) {
		procDBlockCheck(handle);
	}
	void dblockset(void *handle, short type) {
		procDBlockSet(handle, type);
	}
	int dblockaccess(void *handle, short type, short group) {
		return procDBlockAccess(handle, type, group);
	}

	PANEL_RSTFONT *getrastafont() {
		return &rstFont;
	}

	void setnumnewinput(short val) {
		nNewNumInput = val;
	}
	short getnumnewinput() const {
		return nNewNumInput;
	}

	void setduringnewinput(short val) {
		nDuringNewInput = val;
	}
	short getduringnewinput() const {
		return nDuringNewInput;
	}

	void setexpandmessagebox(short val) {
		nExpandMessageBox = val;
	}
	short getexpandmessagebox() const {
		return nExpandMessageBox;
	}

	void setkeypadwindow(HWND val) {
		hWndKeyPad = val;
	}
	HWND getkeypadwindow() {
		return hWndKeyPad;
	}

	void setdatetimewindow(HWND val) {
		hWndDateTime= val;
	}
	HWND getdatetimewindow() {
		return hWndDateTime;
	}

	void setinputpopuptype(short val) {
		nInputPopwType = val;
	}
	short getinputpopuptype() const {
		return nInputPopwType;
	}

	void setinputpopup(short x, short y) {
		nInputPopwXY[0] = x;
		nInputPopwXY[1] = y;
	}
	void addinputpopup(short x, short y) {
		nInputPopwXY[0] += x;
		nInputPopwXY[1] += y;
	}
	short getinputpopupx() const {
		return nInputPopwXY[0];
	}
	short getinputpopupy() const {
		return nInputPopwXY[1];
	}

	void setlockpagechange(short val) {
		nLockPageChange = val;
	}
	short getlockpagechange() const {
		return nLockPageChange;
	}

	void setlockquit(short val) {
		nLockQuit = val;
	}
	short getlockquit() const {
		return nLockQuit;
	}


	void setmessageboxopend(short val) {
		nMsgBoxOpened= val;
	}
	short getmessageboxopend() const {
		return nMsgBoxOpened;
	}

// 2004-04-27	BCDバイナリ対応
	void setbcdbinflag(short type, short val){
		switch(type){
		case 0:
			nSWDispBin = val;
			break;
		case 1:
			nSWpopupBin = val;
			break;
		case 2:
			nSWPtBin = val;
			break;
		case 3:
			nSWDataBin = val;
			break;
		case 4:
			nSWAlarmBin = val;
			break;
		case 5:
			nSWMacroBin = val;
			break;
		case 6:
			nSWIndexBin = val;
			break;
		case 7:
			nSWDataLogBin = val;
			break;
		case 8:
			nIndirectPageBcd = val;
			break;
		case 9:
			nIndirectFileLineBcd = val;
			break;
		case 10:
			nIndirectAlarmIDBcd = val;
			break;
		case 11:
			nIndirectAlarmOptBcd = val;
			break;
		case 12:
			nDataLogCursorBCD = val;
			break;
		case 13:
			nMacroIndirectBCD = val;
			break;
		case 14:	/* NSV62:ﾃﾞｰﾀﾌﾞﾛｯｸ操作結果ｴﾗｰNo */
			nSWDataBlockBin = val;
			break;
		case 15:	/* NSV63:連続線部品 */
			nDataLineDrawBCD = val;
			break;
		case 16:	/* NSV66:ﾛｸﾞｲﾝﾚﾍﾞﾙ */
			nSWLoginLevelBin = val;
			break;
		case 17:	/* NSV660C 時刻合わせ */
			nSetTimeBin	=val;
			break;
		case 18:	/* NSV700 コンテンツ（現状バイナリ固定） */
			nContentsBin = val;
			break;
		default:
			break;
		}
	}
	short getbcdbinflag(short type){
		short nRet = 0;
		switch(type){
		case 0:
			nRet = nSWDispBin;
			break;
		case 1:
			nRet = nSWpopupBin;
			break;
		case 2:
			nRet = nSWPtBin;
			break;
		case 3:
			nRet = nSWDataBin;
			break;
		case 4:
			nRet = nSWAlarmBin;
			break;
		case 5:
			nRet = nSWMacroBin;
			break;
		case 6:
			nRet = nSWIndexBin;
			break;
		case 7:
			nRet = nSWDataLogBin;
			break;
		case 8:
			nRet = nIndirectPageBcd;
			break;
		case 9:
			nRet = nIndirectFileLineBcd;
			break;
		case 10:
			nRet = nIndirectAlarmIDBcd;
			break;
		case 11:
			nRet = nIndirectAlarmOptBcd;
			break;
		case 12:
			nRet = nDataLogCursorBCD;
			break;
		case 13:
			nRet = nMacroIndirectBCD;
			break;
		case 14:	/* NSV62:ﾃﾞｰﾀﾌﾞﾛｯｸ操作結果ｴﾗｰNo */
			nRet = nSWDataBlockBin;
			break;
		case 15:	/* NSV63:連続線部品 */
			nRet = nDataLineDrawBCD;
			break;
		case 16:	/* NSV66:ﾛｸﾞｲﾝﾚﾍﾞﾙ */
			nRet = nSWLoginLevelBin;
			break;
		case 17:	/* NSV660C 時刻合わせ */
			nRet = nSetTimeBin;
			break;
		case 18:	/* NSV700 コンテンツ（現状バイナリ固定） */
			nRet = nContentsBin;
			break;
		case 19:	/* NSV700A ｽｸﾘｰﾝｾｰﾊﾞ間接指定 */
			nRet = pnlScreenSaver.nBcdBin;
			break;
		default:
			break;
		}
		return nRet;
	}

	// NSV6:テンポラリ入力対応
	// テンポラリ入力機能有無(Type 1=入力、2=最大、3=最小)
	void set_nModeTemp(short nType, short val){
		if( nType == 1 ){
			nModeInput = val;
		}else if( nType == 2 ){
			nModeMax = val;
		}else if( nType == 3 ){
			nModeMin = val;
		}
	}
	short get_nModeTemp(short nType) const {
		if( nType == 1 ){
			return nModeInput;
		}else if( nType == 2 ){
			return nModeMax;
		}else if( nType == 3 ){
			return nModeMin;
		}else{
			return -1;
		}
	}
	// テンポラリ入力元の文字列
	void set_szTempStr(short nType, TCHAR *val){
		if( val == NULL ){ return; }
		if( nType == 1 ){
			if( val==NULL ){
				szTempOrg[0]=0x00;
			}else{
				_tcscpy( szTempOrg, val );
			}
		}else if( nType == 2 ){
			if( val==NULL ){
				szTempMax[0]=0x00;
			}else{
				_tcscpy( szTempMax, val );
			}
		}else if( nType == 3 ){
			if( val==NULL ){
				szTempMin[0]=0x00;
			}else{
				_tcscpy( szTempMin, val );
			}
		}
	}
	TCHAR *get_szTempStr(short nType) const {
		if( nType == 1 ){
			return (TCHAR*)szTempOrg;
		}else if( nType == 2 ){
			return (TCHAR*)szTempMax;
		}else if( nType == 3 ){
			return (TCHAR*)szTempMin;
		}else{
			return NULL;
		}
	}
	// テンポラリ入力中の文字列
	void set_szTempInput(TCHAR *val){
		_tcscpy( szTempInput, val );
	}
	TCHAR * get_szTempInput() const {
		return (TCHAR*)szTempInput;
	}
	// テンポラリ入力部品のポインタ
	void set_TempPanelData(short nType, PPANEL_DATA val) {
		if( nType == 1 ){
			ppdTempStr = val;
		}else if( nType == 2 ){
			ppdTempMax = val;
		}else if( nType == 3 ){
			ppdTempMin = val;
		}
	}
	PPANEL_DATA get_TempPanelData(short nType) const {
		if( nType == 1 ){
			return ppdTempStr;
		}else if( nType == 2 ){
			return ppdTempMax;
		}else if( nType == 3 ){
			return ppdTempMin;
		}else{
			return NULL;
		}
	}
	// テンポラリ入力中文字列の変化有無
	void set_nTmpChange(short val){
		nTmpChange = val;
	}
	short get_nTmpChange() const {
		return nTmpChange;
	}
	// テンポラリ部品用エコーバック設定
	void set_nEchoBack(short val){
		nEchoBack = val;
	}
	short get_nEchoBack() const {
		return nEchoBack;
	}
	// テンポラリ部品用カーソル位置
	void set_wCursor(short val){
		wCursor = val;
	}
	WORD get_wCursor() const {
		return wCursor;
	}

	// 定期マクロ発行用
	short get_nCyclicConst() {
		return nCyclicConst;
	}
	void set_nCyclicConst(short val) {
		nCyclicConst=val;
	}
	short get_nDoCyclicMacroNum() {
		return nDoCyclicMacroNum;
	}
	void set_nDoCyclicMacroNum(short val) {
		nDoCyclicMacroNum=val;
	}
	short get_nDoCyclicWaitCount() {
		return nDoCyclicWaitCount;
	}
	void set_nDoCyclicWaitCount(short val) {
		nDoCyclicWaitCount=val;
	}
	short get_nDoCyclicId() {
		return nDoCyclicId;
	}
	void set_nDoCyclicId(short val) {
		nDoCyclicId=val;
	}
	void set_pDoCyclicWaitList(PCYCLIC_LIST pList) {
		pDoCyclicWaitList= pList;
	}
	PCYCLIC_LIST get_pDoCyclicWaitList() {
		return pDoCyclicWaitList;
	}

	void set_nCyclicReset(short val) {
		nCyclicReset=val;
	}
	short get_nCyclicReset() {
		return nCyclicReset;
	}

	void setloadpage(short val) {
		nLoadPage = val;
	}
	short getloadpage() const {
		return nLoadPage;
	}

	void setsystem(short val) {
		nSystem = val;
	}
	short getsystem() const {
		return nSystem;
	}

	void setpanelstatus(short val) {
		nPanelStaus = val;
	}
	short getpanelstatus() const {
		return nPanelStaus;
	}

	void setindataallproject(short val) {
		nInDataAllProj = val;
	}
	short getindataallproject() const {
		return nInDataAllProj;
	}

	void setindataallpage(short val) {
		nInDataAllPage = val;
	}
	short getindataallpage() const {
		return nInDataAllPage;
	}

	void setlcdtype(short val) {
		nLcdType = val;
	}
	short getlcdtype() const {
		return nLcdType;
	}
	short *getlcdtypeaddr() {
		return &nLcdType;
	}

	void setcompletefirstdraw(bool val) {
		bCompleteFirstDraw= val;
	}
	bool getcompletefirstdraw() const {
		return bCompleteFirstDraw;
	}

	VECTTABLE *getvecttableaddr() {
		return &vecttable;
	}
	void *clearvecttable(char parm) {
		return memset(&vecttable, parm, sizeof(VECTTABLE));
	}

	void setcheckpagestatus(int num, BYTE val) {
		CheckPageStatus[num] = val;
	}
	BYTE getcheckpagestatus(int num) {
		return CheckPageStatus[num];
	}
	BYTE *getcheckpagestatusaddr() {
		return CheckPageStatus;
	}
	BYTE *getcheckpagestatusaddr(int num) {
		return &CheckPageStatus[num];
	}
	void *clearcheckpagestatus(char parm) {
		return memset(CheckPageStatus, parm, sizeof(CheckPageStatus));
	}

	void setdrawfirsttime(bool val) {
		bDrawFirstTime = val;
	}
	bool getdrawfirsttime() const {
		return bDrawFirstTime;
	}
	
	unsigned short GetFirstFocus() const {
		return nFirstFocus;
	}

	void SetFirstFocus(unsigned short flag) {
		nFirstFocus = flag;
	}

	short GetCFRemainSize() const {
		return nCFRemainSize;
	}

	void SetCFRemainSize(short nSize) {
		nCFRemainSize = nSize;
	}

	void setCSVinfo( short nNum, PPANEL_CSVPARTS_INFO pInfo ) {
		nCSVnum = nNum;
		memcpy( panelCSVinfo, pInfo, nCSVnum * sizeof( PANEL_CSVPARTS_INFO ) );
	}

	void getCSVinfo( short* pNum, PPANEL_CSVPARTS_INFO pInfo ) {
		*pNum = nCSVnum;
		memcpy( pInfo, panelCSVinfo, nCSVnum * sizeof( PANEL_CSVPARTS_INFO ) );		
	}


	/// [NSV6.1]以降追加
	void setpara2struct(int num, PNLLDPARA2STRUCT val) {
		procPara2Struct[num] = val;
	}
	PNLLDPARA2STRUCT getpara2struct(int num) {
		return procPara2Struct[num];
	}

	void setnumrTriger( NUM_NUM_RUN	*numr ) {
		memcpy( numrTriger, numr, (MAX_TRIGGER_NUM * sizeof( NUM_NUM_RUN )) );
	}

	NUM_NUM_RUN *getnumrTriger() {
		return numrTriger;
	}

	void setnumrValueChange( NUM_NUM_RUN	*numr ) {
		memcpy( numrValueChange, numr, (MAX_VALUE_NUM * sizeof( NUM_NUM_RUN )) );
	}

	NUM_NUM_RUN *getnumrValueChange() {
		return numrValueChange;
	}

	unsigned short getnTrigerExec(){
		return	nTrigerExec	;
	}
	void setnTrigerExec( unsigned short val ) {
		nTrigerExec=val;
	}
	unsigned short getnValueChangeExec(){
		return	nValueChangeExec	;
	}
	void setnValueChangeExec( unsigned short val ) {
		nValueChangeExec=val;
	}

	unsigned short getnValueSameExec(){
		return	nValueSameExec	;		///<値 = 設定値時マクロ実行1～5用フラグ0～4ﾋﾞｯﾄ：ﾏｸﾛ1～5の状況を示す0:無し 1:有り
	}
	void setnValueSameExec( unsigned short val ) {
		nValueSameExec=val;
	}
	unsigned short getnValueUpExec(){
		return	nValueUpExec	;		///<値 = 設定値時マクロ実行1～5用フラグ0～4ﾋﾞｯﾄ：ﾏｸﾛ1～5の状況を示す0:無し 1:有り
	}
	void setnValueUpExec( unsigned short val ) {
		nValueUpExec=val;
	}
	unsigned short getnValueDownExec(){
		return	nValueDownExec	;		///<値 = 設定値時マクロ実行1～5用フラグ0～4ﾋﾞｯﾄ：ﾏｸﾛ1～5の状況を示す0:無し 1:有り
	}
	void setnValueDownExec( unsigned short val ) {
		nValueDownExec=val;
	}
	
	void setnFinsResponse( int val) {
		nFinsResponse=val;
	}
	int getnFinsResponse() {
		return nFinsResponse;
	}

	void setFinsErrorMode( int nMode ) {
		nFinsErrorMode = nMode;
	}
	int getFinsErrorMode() {
		return nFinsErrorMode;
	}

	///[NSV640]折れ線グラフ改善編 -->>
	void setlgraphinstance( HINSTANCE val ) {
		hInstanceLGraph = val;
	}
	HINSTANCE getlgraphinstance() {
		return hInstanceLGraph;
	}
	void setlgraphcmd( LGRAPHCMDPROC cmd ){
		procCmdLGraph = cmd;		
	}
	BOOL lgraphcmd( void* pHandle, short message, void* pParam, void* pResult ){
		if( !procCmdLGraph ){ return FALSE; }
		return procCmdLGraph( pHandle, message, pParam, pResult );
	}	
	void setlgraphinfo( WORD wGroup, PPANEL_LGRAPH_GROUP pInfo ){
		pLGraphLine[wGroup] = pInfo;
	}
	PPANEL_LGRAPH_GROUP getlgraphinfo( WORD wGroup ){
		return pLGraphLine[wGroup];
	}
	void setlgraphgroupaddress( WORD wGroup, long lAddress ){
		lLGraphAddress[wGroup] = lAddress;
	}
	long getlgraphgroupaddress( WORD wGroup ){
		return lLGraphAddress[wGroup];
	}
	///[NSV640]折れ線グラフ改善編 <<--

	void setpPlcAreaList(void *val) {
		pPlcAreaList = val;
	}
	void *getpPlcAreaList() {
		return pPlcAreaList;
	}

	/// todo 2005.06.24 [V624]V620見直し評価中に発見された不具合対策で追加
	bool ischildrunwindow( struct _PANEL_RUN_WINDOW *window) {
		for( int i=0;i<(MAX_CHILDWIN+1);i++) {
			if( (pprwGlobalTb[i] ) && (pprwGlobalTb[i] == window) ){
				return TRUE;
			}
		}
		return FALSE;
	}

	// NSV6243A:イベント番号の保存と取得
	void set_nEventEndNo( int32 nEvent ) {
		nEndEventNo = nEvent;
	}
	int get_nEventEndNo() {
		return nEndEventNo;
	}

	// NSV660:ログイン情報の保存と取得
	void SetnLoginOption(int val) {
		stLoginData.nLoginOption = val;
	}
	int GetnLoginOption() {
		return stLoginData.nLoginOption;
	}

	void SetnLogoutTime(int val) {
		stLoginData.nLogoutTime = val;
	}
	int GetnLogoutTime() {
		return stLoginData.nLogoutTime;
	}

	void SetnLogoutChangeScreen(int val) {
		stLoginData.nLogoutChangeScreen = val;
	}
	int GetnLogoutChangeScreen() {
		return stLoginData.nLogoutChangeScreen;
	}

	void SetnLogoutChangeScreenNo(int val) {
		stLoginData.nLogoutChangeScreenNo = val;
	}
	int GetnLogoutChangeScreenNo() {
		return stLoginData.nLogoutChangeScreenNo;
	}

	void SetnLoginLevel(int val) {
		stLoginData.nLoginLevel = val;
	}
	int GetnLoginLevel() {
		return stLoginData.nLoginLevel;
	}
// 2006.02.17	[NSV660]NT互換開発
	void setntcompatible(short nNT){
		nNTCompatible = nNT;
	}
	short getntcompatible(){
		return nNTCompatible;
	}
	///ウインドウ制御エリアの設定
	void SetWindowControlArea( short nWin ){
		nWindowCtlArea = nWin;
	}
	short GetWindowControlArea( ){
		return nWindowCtlArea;
	}

	void SettsLogoutLastTime() {
		TIMESTAMP _tsLast;
		if( stLoginData.nLoginOption && stLoginData.nLogoutTime > 0 ) {
			(void)_os_getime( &_tsLast.time, &_tsLast.tick );
			stLoginData.tsLastEvent = _tsLast;
		}
	}

	TIMESTAMP *GettsLogoutLastTime() {
		return &stLoginData.tsLastEvent;
	}

	void CleartsLogoutLastTime() {
		memset(&stLoginData.tsLastEvent,0,sizeof(TIMESTAMP));
	}
// 2006.06.01	[NSV6266A]イビデン対応
	void setsbswinit(int nSBSW)
	{
		nSBSWInit = nSBSW;
	}
	int getsbswinit()
	{
		return nSBSWInit;
	}

	void setMonitorDone( bool val ){
		bMonitorDone = val;
	}

	bool getMonitorDone(){
		return bMonitorDone;
	}

// 2006.09.27	[NSV670]シリアル起動改善
	int getSerialInclusive()
	{
		return nSerialInclusive;
	}
	void setSerialInclusive(int n){
		nSerialInclusive = n;
	}
	BOOL getIsHLK()
	{
		return bIsHLK;
	}
	void setIsHLK(BOOL b)
	{
		bIsHLK = b;
	}
	
	void setscreenchgmode( short val ){
		nScreenChgMode = val;
	}
	short getscreenchgmode(){
		return nScreenChgMode;
	}

	void setShareData( void* data ){
		pShareData = data;
	}

	void* getShareData(){
		return pShareData;
	}

	/// [NSV720]2008.01.29 opelog.cfg関係 START

	void setOpeLogMemory(void *val) {
		pOpeLogProject = val;
	}
	void *getOpeLogMemory( void ) {
		return pOpeLogProject;
	}
	/// [NSV720]2008.01.29 opelog.cfg関係 END

	/// [NSV720]2008.2.18 ユーザ操作ログ関係 START
	/* opelog function */
	void setopeloginstance(HINSTANCE instance) {
		hInstanceOpelog = instance;
	}
	HINSTANCE getopeloginstance() {
		return hInstanceOpelog;
	}
	void setopelogcall(
		OPELOGINITPROC init,
		OPELOGCHECKPROC check,
		OPELOGSETPROC opelogset,
		OPELOGQUITPROC quit ){
		procOpelogInit = init;
		procOpelogCheck = check;
		procOpelogSet = opelogset;
		procOpelogQuit = quit;
	}
	bool isopeloginit() {
		return procOpelogInit != NULL;
	}
	bool isopelogcheck() {
		return procOpelogCheck != NULL;
	}
	bool isopelogset() {
		return procOpelogSet != NULL;
	}
	bool isopelogquit() {
		return procOpelogQuit != NULL;
	}

	void *opeloginit(void *handle, int *result, int mode) {
		return procOpelogInit(handle, result, mode);
	}
	void opelogcheck(void *handle) {
		procOpelogCheck(handle);
	}
	void opelogset(void *handle, short type) {
		procOpelogSet(handle, type);
	}
	void opelogquit(void *handle) {
		procOpelogQuit(handle);
	}

	void setOpeLogRegistNum(short val) {
		nOpeLogRegistNum = val;
	}
	short getOpeLogRegistNum( void ) {
		return nOpeLogRegistNum;
	}
	void setOpeLogPointer(void * val) {
		pnumrOpelog = val;
	}
	void * getOpeLogPointer( void ) {
		return pnumrOpelog;
	}
	void setnumrOpelog( NUM_NUM_RUN	*numr, short index ) {
		if( index >= 0 && index < nOpeLogRegistNum ){
			memcpy( (char*)pnumrOpelog + sizeof( NUM_NUM_RUN ) * index, numr, sizeof( NUM_NUM_RUN ) );
		}
	}
	NUM_NUM_RUN *getnumrOpelog( short index ) {
		if( index >= 0 && index < nOpeLogRegistNum ){
			return (NUM_NUM_RUN*)((char*)pnumrOpelog + sizeof( NUM_NUM_RUN ) * index);
		}else{
			return NULL;
		}
	}
	void setOpeLogHead(void * val) {
		pOpeLogHead = val;
	}
	void *getOpeLogHead( void ) {
		return pOpeLogHead;
	}
/// [NSV720]2008.2.18 ユーザ操作ログ関係 END

	// [NSV850] 2010.10.17 NEXトラブルシュータ
	/* NEX Trouble Shooter function */
	void setnextsinstance(HINSTANCE instance) {
		hInstanceNexTS = instance;
	}
	HINSTANCE getnextsinstance() {
		return hInstanceNexTS;
	}
	void setnextscall(
		NEXTSINITPROC init,
		NEXTSCHECKPROC check,
		NEXTSSETPROC set,
		NEXTSQUITPROC quit ){
		procNexTSInit = init;
		procNexTSCheck = check;
		procNexTSSet = set;
		procNexTSQuit = quit;
	}
	bool isnextsinit() {
		return procNexTSInit != NULL;
	}
	bool isnextscheck() {
		return procNexTSCheck != NULL;
	}
	bool isnextsset() {
		return procNexTSSet != NULL;
	}
	bool isnextsquit() {
		return procNexTSQuit != NULL;
	}

	void *nextsinit(void *handle, int *result, int mode) {
		return procNexTSInit(handle, result, mode);
	}
	void nextscheck(void *handle) {
		procNexTSCheck(handle);
	}
	void nextsset(void *handle, short type) {
		procNexTSSet(handle, type);
	}
	void nextsquit(void *handle) {
		procNexTSQuit(handle);
	}
	void setNexErrorInfo( void* data ){
		pNexTSErrorInfo = data;
	}
	void* getNexErrorInfo(){
		return pNexTSErrorInfo;
	}
	void setNexErrorInfoHead( void* data ){
		pNexTSErrorInfoHead = data;
	}
	void* getNexErrorInfoHead(){
		return pNexTSErrorInfoHead;
	}
	// [NSV850]NEXトラブルシュータ
	TBSHOOT_CONFIG* getTbShootCfg( void ){
		return &TbShootCfg;
	}
	
	void setTSConnectHostNo( WORD num ){
		TSConnectHostNo = num;
	}
	WORD getTSConnectHostNo( void ){
		return TSConnectHostNo;
	}
	void setNexTSPLCCheck( short num ){
		nNexTSPLCCheck = num;
	}
	const short getNexTSPLCCheck( void ){
		if( nAfterExecNexTS ){
			return nNexTSPLCCheck;
		}else{
			return 0;
		}
	}
	void setAfterExecNexTS( short num ){
		nAfterExecNexTS = num;
	}
	const short getAfterExecNexTS( void ){
		return nAfterExecNexTS;
	}

// 2006.10.13	[NSV660C]イビデン対応
	void setalarmlogsave(int nAlarmLog)
	{
		nAlarmLogSave = nAlarmLog;
	}
	int getalarmlogsave()
	{
		return nAlarmLogSave;
	}

	/* 2006.11.07 [NSV660C]イビデン対応 時刻合わせ情報取得 */
	PPANEL_SET_TIME getSetTimeInfo(){
		return &pnlSetTime;
	}
	
	/// 2006.12.22 温調不具合対応 書込みの種別取得（0：書込みでない 3:WRITECMEM ）
	void setWriteType( short nType ){ 
		nWriteType = nType;
	}
	short getWriteType( void ){
		return nWriteType;
	}

	void setkeepon( short val ){
		nKeepOn = val;
	}

	short getkeepon(){
		return nKeepOn;
	}
	// 2007.04.13 CJK統合漢字優先順位
	void setCJKPrior( short val ){
		nCJKPrior = val;
	}

	short* getCJKPrior(){
		return &nCJKPrior;
	}

// todo 1. 2007.02.28 [NSV700] コンテンツ機能
	void setcontents(FILE* fpContents)
	{
		fpStrContents = fpContents;
	}
	
	FILE* getcontents()
	{
		return fpStrContents;
	}
	
	/**
	 * getscreencontents \n
	 * 画面のコンテンツのポインタを取得 \n
	 * @param	unsigned short				nContentsType \n
	 *									I : 種別 \n
	 *										PANEL_CONTENTS_STRING(0)	:文字列 \n
	 *										PANEL_CONTENTS_IMAGE(1)		:画像 \n
	 * @param	unsigned short				nPage \n
	 *									I : 画面番号	\n
	 * @param	unsigned short				nAttrType \n
	 *									I : 画面Attribute \n
	 *										PAGE_ATTRIBUTE_BASE(0)	:ベース画面 \n
	 *										PAGE_ATTRIBUTE_POPUP(1)	:ポップアップ画面 \n
	 *										PAGE_ATTRIBUTE_SHEET(2)	:シート画面 \n
	 * @return	FILE* \n
	 * @note	2007.02.05 [NSV700]新規作成 \n
	 * @todo 1.	2007.03.28 仕様変更により引数を追加 \n
	 *
	 */	
	FILE* getscreencontents(/*unsigned short nContentsType,*/ unsigned short nPage, 
		unsigned short nAttrType)
	{
		int i = 0;
		
		if( !pRecentContents ){
			return NULL;
		}

		// ファイルポインタを取得
		switch( nAttrType ){
		case PAGE_ATTRIBUTE_BASE/*0*/:							// ベース画面
			if( nPage == pRecentContents->BaseContents.wPageNo ) {
				return pRecentContents->BaseContents.fpContents;
			} 
			break;
		case PAGE_ATTRIBUTE_SHEET/*1*/:							// シート画面
			for ( i = 0; i < MAX_OPEN_MASTER_NUM && pRecentContents->MasterContents[i].fpContents; i++ ){
				if( nPage == pRecentContents->MasterContents[i].wPageNo ){
					return pRecentContents->MasterContents[i].fpContents;
				}
			}
			break;
		case PAGE_ATTRIBUTE_POPUP/*2*/:							//	ポップアップ画面
			for( i = 0; i < MAX_OPEN_POPUP_NUM; i++ ){
				if( nPage == pRecentContents->PopupContents[i].wPageNo ){
					return pRecentContents->PopupContents[i].fpContents;
				}
			}
			break;
		default:
			return NULL;
		}

		return NULL;
	}
	
	/**
	 * setscreencontents \n
	 * 画面のコンテンツのポインタを取得 \n
	 * @param	FILE*				fp \n
	 *									I : ファイルポインタ \n
	 *										オープン時にはこのファイルポインタをセットする。\n
	 *										NULLの場合はクローズする。\n
	 * @param	unsigned short				nPage \n
	 *									I : 画面番号	\n
	 * @param	unsigned short				nAttrType \n
	 *									I : 画面Attribute \n
	 *										PAGE_ATTRIBUTE_BASE(0)	:ベース画面 \n
	 *										PAGE_ATTRIBUTE_POPUP(1)	:ポップアップ画面 \n
	 *										PAGE_ATTRIBUTE_SHEET(2)	:シート画面 \n
	 *
	 * @note	2007.02.05 [NSV700]新規作成 \n
	 * @todo 1.	2007.07.27 [NSV700] ポップアップの取得処理を見直し。\n
	 * @todo 2.	2012.06.06 シートにコンテンツを設定した画面を開くとフリーズしたり、エラーが発生する件の修正\n
	 *
	 */	
	void setscreencontents( FILE* fp, unsigned short nPage, unsigned short nAttrType )
	{
		int i = 0;
		int j = 0;
		
		if ( fp != NULL && pRecentContents == NULL) {
			pRecentContents = ( CONTENTS_PARAMETER* )calloc( 1, sizeof( CONTENTS_PARAMETER ) );
			if (pRecentContents == NULL) {
				return;
			}
		}

		// コンテンツをセット
		// ベース画面
		switch(nAttrType) {
		case PAGE_ATTRIBUTE_BASE/*0*/:
			// ファイルをClosed
			if (fp == NULL) {
				nPage = (WORD)-1;
			}
			
			if( pRecentContents->BaseContents.fpContents ){
				fclose( pRecentContents->BaseContents.fpContents );
			}
			pRecentContents->BaseContents.fpContents = fp;
			pRecentContents->BaseContents.wPageNo = nPage;
			break;
			
		// シート画面
		case PAGE_ATTRIBUTE_SHEET/*1*/:	
			// ファイルが開かれてなければ何もしない。
			for( i = 0; i < MAX_OPEN_MASTER_NUM && pRecentContents->MasterContents[i].fpContents; i++ ){
				if( nPage == pRecentContents->MasterContents[i].wPageNo ){
					break;
				}
			}

			// �V�[�g��ʂɒT�����Ƃ��ł��Ȃ���
			if( !fp ){
				if( pRecentContents->MasterContents[i].fpContents ){
					fclose( pRecentContents->MasterContents[i].fpContents );
				}
				pRecentContents->MasterContents[i].fpContents = NULL;
				pRecentContents->MasterContents[i].wPageNo = (WORD)-1;
				return;
			}

			if (i == MAX_OPEN_MASTER_NUM-1) {	// 渡されてきたファイルポインタはMAX_OPEN_MASTER_NUM番目（一番新しい）にセットする。
				if (pRecentContents->MasterContents[i].fpContents) {
					fclose(pRecentContents->MasterContents[i].fpContents);
				}
				pRecentContents->MasterContents[i].fpContents = NULL;
				pRecentContents->MasterContents[i].wPageNo = (WORD)-1;
			} 

			memcpy(&pRecentContents->MasterContents[1], &pRecentContents->MasterContents[0], sizeof(CONTENTS_INFO)*i);
			pRecentContents->MasterContents[0].fpContents = fp;
			pRecentContents->MasterContents[0].wPageNo = nPage;
			break;
			
		//	todo 1. ポップアップ画面
		case PAGE_ATTRIBUTE_POPUP/*2*/:							
			// クローズ処理
			if( fp == NULL ){
				// 指定のページのファイルポインタがあるか確認
				for( i = 0; i < MAX_OPEN_POPUP_NUM; i++ ){
					if( pRecentContents->PopupContents[i].fpContents ){
						if( nPage == pRecentContents->PopupContents[i].wPageNo ){
							if( pRecentContents->PopupContents[i].fpContents ){
								fclose( pRecentContents->PopupContents[i].fpContents );
							}
							pRecentContents->PopupContents[i].fpContents = NULL;
							pRecentContents->PopupContents[i].wPageNo = (WORD)-1;
							return;
						}
					}
				}
				// クローズ指定の画面番号がない場合（通常ありえない）、全て破棄する。
				for( i = 0; i < MAX_OPEN_POPUP_NUM; i++  ){
					if( pRecentContents->PopupContents[i].fpContents ){
						fclose( pRecentContents->PopupContents[i].fpContents );
					}
					pRecentContents->PopupContents[i].fpContents = NULL;
					pRecentContents->PopupContents[i].wPageNo = (WORD)-1;
				}
			// オープンの処理
			}else{
				// 新しい画面番号の場合
				for( j = 0; j < MAX_OPEN_POPUP_NUM; j++  ){
					// コンテンツ情報をあいている場所にセット
					if( !pRecentContents->PopupContents[j].fpContents ){
						pRecentContents->PopupContents[j].fpContents = fp;
						pRecentContents->PopupContents[j].wPageNo = nPage;
						return;
					}
				}
				
				// 空きがない場合（通常ありえない）自分をクローズする。
				fclose( fp );
				fp = NULL;
			}

			break;

		default:
			break;
		}
	}

	// 画面のコンテンツ情報開放
	void freescreencontents( unsigned short nAttrType )
	{
		int i = 0;
		
		if (pRecentContents==NULL) {
			return ;
		}

		/// ベース画面
		if (pRecentContents->BaseContents.fpContents) {
			fclose(pRecentContents->BaseContents.fpContents);
			pRecentContents->BaseContents.fpContents = NULL;
			pRecentContents->BaseContents.wPageNo = (WORD)-1;
		}
		/// シート画面
		for (i=0; i<MAX_OPEN_MASTER_NUM ; i++) {
			if (pRecentContents->MasterContents[i].fpContents) {
				fclose(pRecentContents->MasterContents[i].fpContents);
				pRecentContents->MasterContents[i].fpContents = NULL;
				pRecentContents->MasterContents[i].wPageNo = (WORD)-1;
			}
		}
		//	ポップアップ画面
		for (i=0; i<MAX_OPEN_POPUP_NUM; i++) {
			if (pRecentContents->PopupContents[i].fpContents) {
				fclose(pRecentContents->PopupContents[i].fpContents);
				pRecentContents->PopupContents[i].fpContents = NULL;
				pRecentContents->PopupContents[i].wPageNo = (WORD)-1;
			}
		}

		free (pRecentContents);
		pRecentContents=NULL;

	}

	void setpagefileheadOption(int num, PAGE_FILE_HEAD_OPTION *val) {
		ppfhPageOption[num] = val;
	}
	PAGE_FILE_HEAD_OPTION *getpagefileheadOption(int num) {
		if( 0 <= num && num < MAX_SHEET_NO ) {
			// returnで返すポインタを勝手にfreeしないこと
			// setpagefileheadOption時にNULL判定しているのでfreeで落ちる
			return ppfhPageOption[num];
		} else {
			return NULL;
		}
	}
	
	/// 2007.10.19 DF1対応 インデックス種別設定･取得
	/// （0：通常のアドレスインデックスの場合 3:同期書き込み処理IPSSSetMemData ）
	void setAddrIndexType( short nType ){ 
		nAddrIndexType = nType;
	}
	short getAddrIndexType( void ){
		return nAddrIndexType;
	}

	/* 2007.10.02 [NSV700A]スクリーンセーバ情報取得 */
	PPANEL_SCREENSAVER_INFO getScreenSaverInfo(){
		return &pnlScreenSaver;
	}

	BOOL getScreenSaverIndirect(){
		return pnlScreenSaver.bIndirect;
	}

	/*[NSV710] 2007.12.21 日本電産ｷｮｰﾘ対応*/
	PPANEL_TOUCH_CONTROL_INFO getTouchCtrlInfo(){
		return &pnlTouchCtrl;
	}

	void setTouchCtrlInfo(PPANEL_TOUCH_CONTROL_INFO pTouchCtrl){
		memcpy(&pnlTouchCtrl, pTouchCtrl, sizeof(PANEL_TOUCH_CONTROL_INFO));
	}

	/* [NSV700M] MPDPﾗﾀﾞｰﾓﾆﾀ強化 */
	void setnLdrMonChange(short val) {
		nLdrMonChange = val;
	}

	short getnLdrMonChange() {
		return nLdrMonChange;
	}

	/*2008.07.02 [NSV7003?]基本動作設定がない場合、NTリンク優先登録の処理をさせない件に対応 >>*/
	/*$SB割付ﾎｽﾄがｼﾘｱﾙでかつｵﾑﾛﾝPLCかどうか*/
	void	setSBHostSerialOmron(short nval)	{nSBHostSerialOmron = nval;}
	short	getSBHostSerialOmron(void)			{return(nSBHostSerialOmron);}
	/*2008.07.02 [NSV7003?]基本動作設定がない場合、NTリンク優先登録の処理をさせない件に対応 <<*/

	/*[NSV810] 2008.07.16 ﾌｧﾝｸｼｮﾝｷｰ対応 */
	PPANEL_FUNCKEY_DEVICE_INFO getFunctionKeyInfo(){
		return &pnlFunctionKeyInfo;
	}

	void setTouchCtrlInfo(PPANEL_FUNCKEY_DEVICE_INFO pFuncInfo ){
		memcpy(&pnlFunctionKeyInfo, pFuncInfo, sizeof(PANEL_FUNCKEY_DEVICE_INFO));
	}

	short checkFunctionStatus(){
		short nCnt = 0;
		for (int i=0; i< FUNCKEY_MAX;i++ ) {
			if( pnlFunctionKeyInfo.sStatus[i] ) {
				nCnt++;
			}
		}
		return nCnt;
	}

	// [NSV810] RUN用画面ヘッダオプション情報
	void setsheetpagefileparts( int num, PPAGE_FILE_HEAD_OPTION_RUN pOptionR ){
		if( 0 <= num && num < MAX_SHEET_NO ) {
			// 2012.04.17 メモリリークするため、set前には必ずメモリ解放する
			freesheetpagefileparts( num );
			ppfhOptionR[num] = pOptionR;
		}
	}
	PPAGE_FILE_HEAD_OPTION_RUN getsheetpagefileparts( int num ){
		if( 0 <= num && num < MAX_SHEET_NO ) {
			return ppfhOptionR[num];
		} else {
			return NULL;
		}
	}
	void freesheetpagefileparts( int num ){
		if( 0 <= num && num < MAX_SHEET_NO ) {
			if( ppfhOptionR[num] ){
				free( ppfhOptionR[num]->pPageFileParts );
				ppfhOptionR[num]->pPageFileParts = NULL;
				free( ppfhOptionR[num] );
				ppfhOptionR[num] = NULL;
			}
		} else {
			return;
		}
	}	

	/*[NSV810] 2008.09.11 ｼｽﾃﾑﾒﾆｭｰXGA化追加仕様 外部調光対応*/
	void setexternalconfirmtime(TIMESTAMP tval) {
		tsConfirmTime = tval;
	}
	TIMESTAMP getexternalconfirmtime() {
		return(tsConfirmTime);
	}
	/*[NSV810] 2008.09.11 ｼｽﾃﾑﾒﾆｭｰXGA化追加仕様 外部調光対応*/
	void setexternalconfirmstart(BOOL bval) {
		bConfirmStart = bval;
	}
	BOOL getexternalconfirmstart() {
		return(bConfirmStart);
	}

	// 2008.10.31 [NSV820]日圧向け個別対応
	// 保存モードを保存する
	void setDataLoggerFileSaveMode(bool SaveMode) {
		pnlDataLoggerFileCtrlBitInfo.bDataLoggerFileSaveMode = SaveMode;
	}
	// 保存モードを取得
	bool getDataLoggerFileSaveMode() {
		return pnlDataLoggerFileCtrlBitInfo.bDataLoggerFileSaveMode;
	}
	// 制御用ビットのアドレス情報を保存する
	void setDataLoggerFileCtrlBitAddr(short Index, ADDRESS_NUM* pAddr) {
		pnlDataLoggerFileCtrlBitInfo.pnlDataLoggerFileCtrlBitAddr[Index] = *pAddr;
	}
	// 制御用ビットのアドレス情報を取得する
	ADDRESS_NUM* getDataLoggerFileCtrlBitAddr(short Index) {
		return &(pnlDataLoggerFileCtrlBitInfo.pnlDataLoggerFileCtrlBitAddr[Index]);
	}
	// 制御用ビットのモニタ登録情報を保存する
	short setDataLoggerFileCtrlBitNumr(short Index, NUM_NUM_RUN* pNum) {
		pnlDataLoggerFileCtrlBitInfo.pnlDataLoggerFileCtrlBitNumr[Index] = *pNum;
#ifdef NB_V1 //暫定 ：6.6のツールチェイン対応 戻り値があるのにreturnしていない
		return 0;
#endif
	}
	// 制御用ビットのモニタ登録情報を取得する
	NUM_NUM_RUN* getDataLoggerFileCtrlBitNumr(short Index) {
		return &(pnlDataLoggerFileCtrlBitInfo.pnlDataLoggerFileCtrlBitNumr[Index]);
	}
	
	// 2008/12/04 NT互換時の文字列入力改善対応
	// 文字列表示&入力部品からの入力通知フラグの値を取得する
	short getStrIOInput() {
		return nStrIOInput;
	}
	// 文字列表示&入力部品からの入力通知フラグの値を設定する
	void setStrIOInput(short InputFlag) {
		nStrIOInput = InputFlag;
	}

	/*[NSV820]ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送対応*/
	void*	getDevDataTranceInfo() {
		return(&pnlDevDataTranceInfo);
	};
	short	getDevDataTranceOpelogFlg() {
		return(pnlDevDataTranceInfo.pnlDevGroupHead.nOpelog);
	};
	WORD	getDevDataTranceGroupNum() {
		return(pnlDevDataTranceInfo.pnlDevGroupHead.wGroupNum);
	};
	void	setDevDataTranceExec(short nExecStatus) {
		pnlDevDataTranceInfo.nTranceExec = nExecStatus;
	};
	short	getDevDataTranceExec() {
		return(pnlDevDataTranceInfo.nTranceExec);
	};
	void	setDevDataTranceExecGroupIndex(WORD wGroupIndex) {
		pnlDevDataTranceInfo.wExecGroupIndex = wGroupIndex;
	};
	WORD	getDevDataTranceExecGroupIndex() {
		return(pnlDevDataTranceInfo.wExecGroupIndex);
	};
	void	setDevDataTranceExecItemIndex(WORD wItemIndex) {
		pnlDevDataTranceInfo.wExecItemIndex = wItemIndex;
	};
	void	incDevDataTranceExecItemIndex() {
		pnlDevDataTranceInfo.wExecItemIndex++;
	};
	WORD	getDevDataTranceExecItemIndex() {
		return(pnlDevDataTranceInfo.wExecItemIndex);
	};
	void	setDevDataTranceReadWrite(WORD wStatus) {
		pnlDevDataTranceInfo.wReadWrite = wStatus;
	};
	WORD	getDevDataTranceReadWrite() {
		return(pnlDevDataTranceInfo.wReadWrite);
	};

	void	setDevDataTranceAllExecuted(long lExecuted) {
		pnlDevDataTranceInfo.lAllExecuted = lExecuted;
	};
	long	getDevDataTranceAllExecuted() {
		return(pnlDevDataTranceInfo.lAllExecuted);
	};
	void	addDevDataTranceAllExecuted(long lExecuted) {
		pnlDevDataTranceInfo.lAllExecuted += lExecuted;
	};
	void	incDevDataTranceAllExecuted() {
		pnlDevDataTranceInfo.lAllExecuted++;
	};
	void	decDevDataTranceAllExecuted() {
		pnlDevDataTranceInfo.lAllExecuted--;
	};

	void	setDevDataTranceExecutedNum(WORD wNum) {
		pnlDevDataTranceInfo.wExecutedNum = wNum;
	};
	WORD	getDevDataTranceExecutedNum() {
		return(pnlDevDataTranceInfo.wExecutedNum);
	};
	void	addDevDataTranceExecutedNum(WORD wNum) {
		pnlDevDataTranceInfo.wExecutedNum += wNum;
	};
	void	incDevDataTranceExecutedNum() {
		pnlDevDataTranceInfo.wExecutedNum++;
	};
	void	decDevDataTranceExecutedNum() {
		pnlDevDataTranceInfo.wExecutedNum--;
	};
	void	setDevDataTranceCycleNum(WORD wCycle) {
		pnlDevDataTranceInfo.wCycleNum = wCycle;
	};
	void	incDevDataTranceCycleNum() {
		pnlDevDataTranceInfo.wCycleNum++;
	};
	WORD	getDevDataTranceCycleNum() {
		return(pnlDevDataTranceInfo.wCycleNum);
	};
	void	setDevDataTranceDataBuff(void *pBuff) {
		pnlDevDataTranceInfo.pTranceData = pBuff;
	};
	void*	getDevDataTranceDataBuff() {
		return(pnlDevDataTranceInfo.pTranceData);
	};
	void*	getDevDataTranceGroupInfoBuff() {
		return(pnlDevDataTranceInfo.pppnlDevGroupInfo);
	};
	void	clearDevDataTranceGroupInfoBuff() {
		pnlDevDataTranceInfo.pppnlDevGroupInfo = NULL;
	};
	void*	getDevDataTranceGroupInfo(WORD wGroupIndex) {
		if (NULL != pnlDevDataTranceInfo.pppnlDevGroupInfo) {
			return(pnlDevDataTranceInfo.pppnlDevGroupInfo[wGroupIndex]);
		}
		return(NULL);
	};
	void*	getDevDataTranceItemDataBuff() {
		return(pnlDevDataTranceInfo.pppnlDevItemData);
	};
	void	clearDevDataTranceItemDataBuff() {
		pnlDevDataTranceInfo.pppnlDevItemData = NULL;
	};
	void*	getDevDataTranceItemData(WORD wGroupIndex) {
		if (NULL != pnlDevDataTranceInfo.pppnlDevItemData) {
			return(pnlDevDataTranceInfo.pppnlDevItemData[wGroupIndex]);
		}
		return(NULL);
	};
	WORD	getDevDataTranceItemNum(WORD wGroupIndex) {
		if (NULL != pnlDevDataTranceInfo.pppnlDevItemData) {
			if (NULL != pnlDevDataTranceInfo.pppnlDevItemData[wGroupIndex]) {
				return(pnlDevDataTranceInfo.pppnlDevItemData[wGroupIndex]->pnlDevItemHead.wItemNum);
			}
		}
		return(0);
	};
	void*	getDevDataTranceItemInfoBuff(WORD wGroupIndex) {
		if (NULL != pnlDevDataTranceInfo.pppnlDevItemData) {
			if (NULL != pnlDevDataTranceInfo.pppnlDevItemData[wGroupIndex]) {
				return(pnlDevDataTranceInfo.pppnlDevItemData[wGroupIndex]->pppnlDevItemInfo);
			}
		}
		return(NULL);
	};
	void*	getDevDataTranceItemInfo(WORD wGroupIndex, WORD wItemIndex) {
		if (NULL != pnlDevDataTranceInfo.pppnlDevItemData) {
			if (NULL != pnlDevDataTranceInfo.pppnlDevItemData[wGroupIndex]) {
				if (NULL != pnlDevDataTranceInfo.pppnlDevItemData[wGroupIndex]->pppnlDevItemInfo) {
					return(pnlDevDataTranceInfo.pppnlDevItemData[wGroupIndex]->pppnlDevItemInfo[wItemIndex]);
				}
			}
		}
		return(NULL);
	};

	//[NSV900] 2008.12.16 パスワードキーボード改善
	void setnPageNum_PWD_POP(WORD wPageNum){
		wPageNum_PWD_POP = wPageNum;
	}
	WORD getnPageNum_PWD_POP(){
		return	wPageNum_PWD_POP;
	}

	//[NSV820] 画面切換高速化
	void setFistDrawTicks(DWORD ticks){
		dwFistDrawTicks = ticks;
	}
	DWORD getFistDrawTicks(){
		return	dwFistDrawTicks;
	}

	//[NSV820] 画面切換高速化
	void setSignalError(BOOL flag){
		bSignalError = flag;
	}
	BOOL getSignalError(){
		return	bSignalError;
	}
	
	void setCompleteNormalDraw(BOOL flag){
		bCompleteNormalDraw = flag;
	}
	BOOL getCompleteNormalDraw(){
		return	bCompleteNormalDraw;
	}
	// [NSV823B]コンテンツ性能改善
	void setContentsOffsetInfo(void* p){
		pContentsOffsetInfo = p;
	}
	void* getContentsOffsetInfo( void ){
		return	pContentsOffsetInfo;
	}
	void setContentsNum( WORD num ){
		ContentsNum = num;
	}
	WORD getContentsNum( void ){
		return	ContentsNum;
	}
	//ATPT10-015	
	void setTimeFlag(BOOL flag){
		TimeSetflag =  flag;
	}
	BOOL getTimeFlag(){
	return TimeSetflag;
	}
	///< [APT10-062]セットフォーカスフラグ（PostMessageによるWM_LBUTTONUPの検知）
	void setFocusFlg( bool flag ){
		SetFocusFlg = flag;
	}
	bool getFocusFlg(){
		return SetFocusFlg;
	}
	


	void setProjectVersion(WORD val) {
		wProjVerNo = val;
	}
	WORD getProjectVersion( void ) {
		return wProjVerNo;
	}
	// NSV850 NEX TS ErrSta
	void setnumTSErrStaTag( NUM_NUM_RUN* val ) {
		numTSErrStaTag = val;
	}
	NUM_NUM_RUN* getnumTSErrStaTag( void ) {
		return numTSErrStaTag;
	}
	void setTSErrStaTag( ADDRESS_NUM* val ) {
		TSErrStaTag = val;
	}
	ADDRESS_NUM* getTSErrStaTag( void ) {
		return TSErrStaTag;
	}
	// NSV850 NEX TS AlaramFlg
	void setnumTSAlarmFlgTag( NUM_NUM_RUN* val ) {
		numTSAlarmFlgTag = val;
	}
	NUM_NUM_RUN* getnumTSAlarmFlgTag( void ) {
		return numTSAlarmFlgTag;
	}
	void setTSAlarmFlgTag( ADDRESS_NUM* val ) {
		TSAlarmFlgTag = val;
	}
	ADDRESS_NUM* getTSAlarmFlgTag( void ) {
		return TSAlarmFlgTag;
	}


}PANEL_RUN_GLOBAL, *PPANEL_RUN_GLOBAL;


#endif		//__RUN_GLOBAL_H__
