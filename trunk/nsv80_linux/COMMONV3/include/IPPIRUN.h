// @(h) IPPIRUN.h

// @(s) 
//		IPPI I/F関数群のヘッダファイル
//		本ファイルはINTAPANEL RUNのIPPI I/F用ヘッダファイルである。
//
//
//		作成日	:	'99.02.10
//
//		作成者	:	曽田 智敬
//
#ifndef __ILC_INTAPANEL_IPPIRUN_H__
#define __ILC_INTAPANEL_IPPIRUN_H__

#define IPPI_COMMAND_GET_PARTS_INFO 0			//部品情報取得要求
#define IPPI_COMMAND_GET_PARTS_NAME 1			//部品識別名称取得要求
#define IPPI_COMMAND_READ_PARTS 2				//部品データのファイル読込み要求
#define IPPI_COMMAND_INIT_PARTS 3				//部品初期化要求
#define IPPI_COMMAND_QUIT_PARTS 4				//部品終了処理要求
#define IPPI_COMMAND_SET_DEVICE_DEFAULT 5		//部品使用デバイス初期化処理要求
#define IPPI_COMMAND_SET_DEVICE_LOCAL 6			//部品使用ローカルデバイス初期化処理要求
#define IPPI_COMMAND_SET_DEVICE_DATA 7			//部品使用デバイスモニタ値取得処理
#define IPPI_COMMAND_GET_CAPTION 8				//現在表示されている銘板文字列取得要求
#define IPPI_COMMAND_GET_INPUTNO 50				//NSV5:部品の入力フォーカス移動順序取得要求
#define IPPI_COMMAND_IS_TEMPIN 51				//NSV6:テンポラリ入力項目の確認
#define IPPI_COMMAND_START_TEMPIN 52			//NSV6:テンポラリ入力対象部品に設定
#define IPPI_COMMAND_IS_CYCLIC 60				///<NSV6:定期発行マクロ確認要求
#define IPPI_COMMAND_DO_CYCLIC 61				///<NSV6:定期発行マクロ実行要求
#define IPPI_COMMAND_CHECK_MOMENTARY 70			///[松下PDP対応] モーメンタリチェック要求 2005.04.26
#define IPPI_COMMNAD_CHECK_INPUTTYPE 71			///[APT05-048]入力方法チェック 2005.10.25
#define IPPI_COMMAND_SET_ALMHISTINFO 72			///[NS700M]松下PDP対応ラダーモニター起動改善

#define IPPI_REFRESH_CHANGED 0					//値変化による部品再描画要求
#define IPPI_REFRESH_DRAW 1						//部品再描画処理要求
#define IPPI_REFRESH_OVERLAP 2					//重ねあわせによる領域再描画処理
#define IPPI_REFRESH_FLICKER_ON 3				//部品フリッカON描画処理要求
#define IPPI_REFRESH_FLICKER_OFF 4				//部品フリッカOFFによる描画処理要求
#define IPPI_REFRESH_DRAW_DEVICE 5				///<[NSV700]部品デバイス描画処理要求(SAPのみ)

#define IPPI_EVENT_MOUSE_ON 0					//部品マウスオンイベント処理要求
#define IPPI_EVENT_MOUSE_OFF 1					//部品マウスオフイベント処理要求
#define IPPI_EVENT_HOT_KEY 2					//部品ホットキーイベント処理要求
#define IPPI_EVENT_INPUT_CANCEL 3				//部品フォーカスキャンセルイベント処理要求
#define IPPI_EVENT_INPUT_END 4					//部品フォーカス終了イベント処理要求
#define IPPI_EVENT_KEY_INPUT 5					//部品文字入力処理要求
#define IPPI_EVENT_RADIO_OFF 6					//部品ラジオグループオフ処理要求
#define IPPI_EVENT_PRECHECK  7					//部品入力有効・無効確認要求
#define IPPI_EVENT_NEXTCELL	 8					// 表の次セル選択
#define IPPI_EVENT_CURSOR	 9					// 表の次セル選択
#define IPPI_EVENT_FRAMECHANGE 10				//フレーム切換イベント
#define IPPI_EVENT_PAGECHANGE 11				//ページ切換イベント
#define IPPI_EVENT_SENDCMD	 12					// SENDCMDによる命令送信
#define IPPI_EVENT_PRECHECK_ON_DELAY  13		// 部品入力有効・無効確認要求(ディレイON専用)
#define IPPI_EVENT_PRECHECK_OFF_DELAY 14		// 部品入力有効・無効確認要求(ディレイON専用)
#define IPPI_EVENT_CHECK_WITHTOUCHOUT 15		// 同時押し禁止確認要求
#define IPPI_EVENT_SENDCMD_PAGEUP	118			// SENDCMDによる命令送信(PageUp)
#define IPPI_EVENT_SENDCMD_PAGEDN	119			// SENDCMDによる命令送信(PageDown)
#define IPPI_EVENT_SENDCMD_LINEUP	120			// SENDCMDによる命令送信(LineUp)
#define IPPI_EVENT_SENDCMD_LINEDN	121			// SENDCMDによる命令送信(LineDown)
#define IPPI_EVENT_SENDCMD_SCRRIGHT	122			// SENDCMDによる命令送信(Scroll right)
#define IPPI_EVENT_SENDCMD_SCRLEFT	123			// SENDCMDによる命令送信(Scroll left)

/* マルチファンクションから送信するコマンド */
#define IPPI_EVENT_SENDCMD_ALARM_HOME				200
#define IPPI_EVENT_SENDCMD_ALARM_END				201
#define IPPI_EVENT_SENDCMD_ALARM_NEXT				202
#define IPPI_EVENT_SENDCMD_ALARM_PREV				203
#define IPPI_EVENT_SENDCMD_ALARM_SORTTIMEUP			204
#define IPPI_EVENT_SENDCMD_ALARM_SORTTIMEDOWN		205
#define IPPI_EVENT_SENDCMD_ALARM_SORTOCCURUP		206
#define IPPI_EVENT_SENDCMD_ALARM_SORTOCCURDOWN		207
#define IPPI_EVENT_SENDCMD_ALARM_SORTPRIOLITYUP		208
#define IPPI_EVENT_SENDCMD_ALARM_SORTPRIOLITYDOWN	209
#define IPPI_EVENT_SENDCMD_ALARM_CONFIRM			210
#define IPPI_EVENT_SENDCMD_ALARM_DELETE				211
#define IPPI_EVENT_SENDCMD_ALARM_ALLCONFIRM			212
#define IPPI_EVENT_SENDCMD_ALARM_CANCEL				213
#define IPPI_EVENT_SENDCMD_ALARM_DISPCHANGE			214
#define IPPI_EVENT_SENDCMD_ALARM_PRINT				215

#define IPPI_EVENT_SENDCMD_DATALOG_PAUSE			300
#define IPPI_EVENT_SENDCMD_DATALOG_LOAD				301
#define IPPI_EVENT_SENDCMD_DATALOG_CURSORUP			302
#define IPPI_EVENT_SENDCMD_DATALOG_CURSORDOWN		303

#define IPPI_EVENT_SENDCMD_SCROLL_LEFT				400
#define IPPI_EVENT_SENDCMD_SCROLL_RIGHT				401
#define IPPI_EVENT_SENDCMD_SCROLL_UP				402
#define IPPI_EVENT_SENDCMD_SCROLL_DOWN				403
#define IPPI_EVENT_COMPULSIVEOFF					90		///<強制ＯＦＦイベント
#define IPPI_EVENT_COMPULSION_RELEASE				91		///<[NSV700] MFに対して強制ＯＦＦイベント

#define IPPI_DLL_INIT		0					// ユーザＤＬＬの初期化関数呼び出し
#define IPPI_DLL_QUIT		1					// ユーザＤＬＬの終了関数呼び出し
#define IPPI_DLL_ON_EVENT	2					// ユーザＤＬＬのMOUSE ON関数呼び出し
#define IPPI_DLL_OFF_EVENT	3					// ユーザＤＬＬのMOUSE OFF関数呼び出し
#define IPPI_DLL_REFRESH	4					// ユーザＤＬＬのRefresh関数呼び出し
#define IPPI_DLL_CONFIRM	5					// ユーザＤＬＬの確認メッセージ関数呼び出し
#define IPPI_DLL_KEY_EVENT  6					// ユーザＤＬＬのHOT KEY関数呼び出し
#define IPPI_DLL_FLICKER_ON  7					// ユーザＤＬＬのFlicker On関数呼び出し
#define IPPI_DLL_FLICKER_OFF 8					// ユーザＤＬＬのFlicker Off関数呼び出し
#define IPPI_DLL_LISTBAR 9					// ユーザＤＬＬのFlicker Off関数呼び出し
#define IPPI_DLL_SETDATA 10					// ユーザＤＬＬのFlicker Off関数呼び出し
#define IPPI_DLL_ENTRY 12					// ユーザＤＬＬのFlicker Off関数呼び出し
#define IPPI_DLL_DEFAULT 13					// ユーザＤＬＬのFlicker Off関数呼び出し

// IPPIOnEvent の特殊な戻り値
#define RADIO_MODE_START	2		// RADIO butoon OFF処理が必要
#define KEYIN_PARTS_TYPE	3		// Key入力を行う動画である
#define LOCAL_WRITE_GO		10		// Local device の書き込みが必要
#define PRECHECK_BEEPOFF	11		// タッチ音を鳴らさない指定有り 2003.02.25

/// 2006.12.28 [NSV700] add by langxj
//  ==== フリッカタイプ ====
#define FLICKER_REVERSECOLOR        0			// 表示色と反転色を交互に表示																	
#define FLICKER_DISPLAYPARTS	    	1			// 表示／非表示を交互に表示
#define FLICKER_SPECIFYCOLOR        2			// 指定色を表示
//  ==== フリッカタイプ ====
#define FLICKER_NORMAL 0					// 排他制御をしない状態
#define FLICKER_PARTS_HIDE  1					// 自部品を描画しない状態
#define FLICKER_LABEL_HIDE  2					// 銘板のみ表示しない状態
#define FLICKER_PARTSCOLOR_SPECIFICATION 3		// 部品を指定色で表示する状態
#define FLICKER_LABELCOLOR_SPECIFICATION 4		// 銘板を指定色で表示する状態
#define FLICKER_BOTHCOLOR_SPECIFICATION 5		// 部品と銘板を指定色で表示する状態

typedef struct _IPPI_PARTSINFO {
#ifdef _UNICODE
	TCHAR pszBitMap[32];	//(o)DLLリソースに含まれるビットマップ名を返します。
#else
	TCHAR pszBitMap[32*2];	//(o)DLLリソースに含まれるビットマップ名を返します。
#endif
							//   (ビットマップは、32*32ドットのものとしてください)
	short szVersion;		//(o)部品バージョン
#ifdef _UNICODE
	TCHAR szName[64];		//(o)部品の説明
#else
	TCHAR szName[64*2];		//(o)部品の説明
#endif
} IPPI_PARTSINFO, *PIPPI_PARTSINFO;

typedef struct _IPPI_DRAW_PARTS {
	HWND hWnd;
	HINSTANCE hInst;
	RECT r;		//(i)再描画矩形
	long lDispIndex;
} IPPI_DRAW_PARTS,*PIPPI_DRAW_PARTS;

/*** アラーム／イベント履歴表示部品I/F情報構造体 ***/
typedef struct _IPPI_ALARMCTRL_INFO{
	short			nCtrl;						// 制御コード	
	RECT			rPartsRect;					// 部品領域
}IPPI_ALARMCTRL_INFO, *PIPPI_ALARMCTRL_INFO;

/*** データロググラフ部品I/F情報構造体 ***/
typedef struct _IPPI_DATALOGCTRL_INFO{
	short			nCtrl;						// 制御コード	
	short			nInputDataOnGraph;			// ファイル入力データをグラフに重ねて表示するを有効にする
	RECT			rPartsRect;					// 部品領域
}IPPI_DATALOGCTRL_INFO, *PIPPI_DATALOGCTRL_INFO;


/*** スクロール制御I/F情報構造体 ***/
typedef struct _IPPI_SCROLL_INFO{
	short			nCtrl;						// 制御コード
	WORD			wType;						// 種別
												//  0 : 1ページ
												//  1 : 半ページ
												//  2 : 指定量

	WORD			wValue;						// スクロール量	
}IPPI_SCROLL_INFO, *PIPPI_SCROLL_INFO;


#ifdef PANEL_VER3
typedef long(__stdcall *DFCFUNCPROC)(void*,_TCHAR *szArg);
#endif

typedef long(__stdcall *DFCFUNCPROC)(void*,_TCHAR *szArg);


//////////////////////////////////////////////////////////////////////////////////
#ifndef _LINUX
__declspec(dllexport) void* IPPINewParts(
			void* pHandle);	//(o)部品ハンドル

__declspec(dllexport) void IPPIDeleteParts(
			void* pHandle);	//(i)部品ハンドル

__declspec(dllexport) BOOL IPPIOnCommand(
			void* pHandle,	//(i)部品ハンドル
			int wParam,		//(i)メッセージ番号
			void* lParam,	//(i)メッセージのパラメータ格納エリア
			void* pResult);	//(o)結果格納エリア
			
__declspec(dllexport) BOOL IPPIOnRefresh(
			void* pHandle,	//(i)部品ハンドル
			int wParam,		//(i)メッセージ番号
			void* lParam,	//(i)メッセージのパラメータ格納エリア
			void* pResult);	//(o)結果格納エリア

__declspec(dllexport) BOOL IPPIOnEvent(
			void* pHandle,	//(i)部品ハンドル
			int wParam,		//(i)メッセージ番号
			void* lParam,	//(i)メッセージのパラメータ格納エリア
			void* pResult);	//(o)結果格納エリア
			
#endif //_LINUX

#endif	//__ILC_INTAPANEL_IPPIRUN_H__
