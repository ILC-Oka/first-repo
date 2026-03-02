#ifndef __UTL2_WIN_H___
#define __UTL2_WIN_H___

typedef WIN_MSG MSG;
typedef MSG *PMSG, NEAR *NPMSG, FAR *LPMSG;

typedef WIN_CALLBACK WNDPROC;

#define __stdcall
#define __cdecl
#define NAME_MAX				255
#define APP_NAME_MAX			32		// アプリ名#define	MAX_WIN_BASE
#define MAX_WIN_BASE			1		// 子画面親ｳｨﾝﾄﾞｳ最大ｳｨﾝﾄﾞｳ個数
#define MAX_CHILD_WIN			3		// 子画面最大ｳｨﾝﾄﾞｳ個数
#define MAX_KEY_WIN			2		// TenKey、FullKey最大ｳｨﾝﾄﾞｳ個数
#define MAX_MSG_WIN			10		// ﾒｯｾｰｼﾞBOX最大ｳｨﾝﾄﾞｳ個数		// 00.9.8 K.Konomi 複数MsgBox対応
#define MAX_POP_MENU			1		// PopUp選択最大ｳｨﾝﾄﾞｳ個数
#define MAX_SYS_DLG			1		// ｼｽﾃﾑﾀﾞｲｱﾛｸﾞ最大ｳｨﾝﾄﾞｳ個数
#define MAX_CHILD				(MAX_WIN_BASE+MAX_CHILD_WIN+MAX_KEY_WIN+MAX_MSG_WIN+MAX_POP_MENU+MAX_SYS_DLG)
#define MBOX_MAX_CNT			300				/* MW回答待ち 8/4 // メールボックスに格納できるメッセージ数の最大値。*/
#define _MAX_PATH   			260 /* max. length of full pathname */

#define _MAX_EXT    			256 /* max. length of extension component */
#define _MAX_PATH  			260 /* max. length of full pathname */
#define _MAX_DRIVE  			3   /* max. length of drive component */
#define _MAX_DIR    			256 /* max. length of path component */
#define _MAX_FNAME  			256 /* max. length of file name component */

#define IDS_DO_EXEC			10078		// Ver6 2004/05/12
#define IDS_PNL_CLOSE          10035
#define IDS_SYS_CLOSE          10036
#define IDS_PNL_CLOSE_TEST     10067		// Ver3
#define IDS_APPNAME            1
#define IDS_DMON_SWBOXERR		35271	/* SwitchBox移行不可 */
#define IDS_SYS_CLOSE_TEST     10068		// Ver3

#define LANG_JPN				0		// 言語番号 - 日本語
#define LANG_ENG				1		// 言語番号 - 英語
#define LANG_CHN				6		/* 言語番号 - 中国語(簡体字)*/
#define LANG_TAW				7		/* 言語番号 - 中国語(繁体字)*/

#define TOUCH_ON_EVENT_POST	2		// uiEventChkTbl[]の値をPostする必要あり

#define TKEY_WIN_NO			4		// TenKeyｳｨﾝﾄﾞｳ用配列ｾｯﾄ位置
#define FKEY_WIN_NO			5		// FullKeyｳｨﾝﾄﾞｳ用配列ｾｯﾄ位置
#define SYS_DLG_NO				7		// ｼｽﾃﾑﾀﾞｲｱﾛｸﾞ最大ｳｨﾝﾄﾞｳ配列ｾｯﾄ位置		// 00.9.8 K.Konomi 複数MsgBox対応
#define MSG_WIN_NO				8		// ﾒｯｾｰｼﾞBOX最大ｳｨﾝﾄﾞｳ配列ｾｯﾄ位置		// 00.9.8 K.Konomi 複数MsgBox対応
#define POP_MENU_NO			6		// PopUp選択最大ｳｨﾝﾄﾞｳ配列ｾｯﾄ位置		// 00.9.8 K.Konomi 複数MsgBox対応
#define ROOT_WIN_NO			9		// Rootｳｨﾝﾄﾞｳ用配列ｾｯﾄ位置		not used


#define FINS_SEND_ERROR1		0x100	// FisnSendData関数エラー /* 01/11/05 add by nakata */
#define FINS_SEND_ERROR2		0x200	// FisnSendData関数エラー /* 01/11/05 add by nakata */

#define SYS_LANG_NUM_V1		8		// システム言語数 [NSV700]V1ﾊｰﾄﾞも銘板数8
#define SYS_LANG_NUM_V2		8		// システム言語数 [NSV700]V2ﾊｰﾄﾞ以降は、銘板数8

#define WINDISP_ON				1		// 子画面表示ﾌﾗｸﾞON
#define WINDISP_OFF			0		// 子画面表示ﾌﾗｸﾞOFF

#define WIN_COLOR_BLUE  		9
#define WIN_COLOR_WHITE 		15

#define FONT_NAME_STANDARD_T	("Standard")

#define MAIN_NUM_COLORS		256			// Total number of colors
#define MAX_ALM_TIMER			4			// Total number of ｱﾗｰﾑID

#define TOUCH_ON_EVENT_SET		1		// uiEventChkTbl[]に値をセット
#define TOUCH_ON_EVENT_POST	2		// uiEventChkTbl[]の値をPostする必要あり

#define CHK_ALL_DISP			1		/* すべてのウィンドウ画面表示確認（ベース含む） */
#define CHK_POPUP_DISP			3		/* ﾎﾟｯﾌﾟｱｯﾌﾟ画面表示確認 */
#define CHK_MSGBOX_DISP		4		/* MSGBOX表示確認 */

// メモリリンク 2003.5.9
#define	STR_SERIALA_NO		17		// SerialA名称
#define	STR_SERIALB_NO		18		// SerialB名称

/* md: バックライト輝度 下記のうちのどれか */
#define ZHW_CK_H_BRT			4
#define ZHW_CK_M_BRT			3
#define ZHW_CK_L_BRT			1
#define ZHW_CK_OFF_BRT			0

/* 輝度設定 */
error_code hw_ck_backlight_bright(u_int16 md);
/* ﾊﾞｯｸﾗｲﾄ制御情報 */
#define LIGHTOFF_DELAY			3		// ﾊﾞｯｸﾗｲﾄ消灯待ち時間

#define	NO_DIALOG			-1

#define DIALOG_DISPLAYED		1		// dialog box 表示中
#define IN_DIALOG_FUNCTION	2		// dialog ??????s??
enum tagMES_TIM_SIG {
	MESSAGE_SIG = 256,		/* MESSAGE�p  	 */
	FRAME_TIMER_SIG,		/* FRAME_TIMER�p */
	USER_TIMER_SIG,			/* USER_TIMER�p  */
	PAGE_TIMER_SIG,			/* PAGE_TIMER�p  */
};
enum{
	KEYMETHOD_BCR_FK = 0
,	KEYMETHOD_USRTSW = 1
};
typedef struct tagWNDCLASSA {
    UINT        style;
    WNDPROC     lpfnWndProc;
    int         cbClsExtra;
    int         cbWndExtra;
    HINSTANCE   hInstance;
    HICON       hIcon;
    HCURSOR     hCursor;
    HBRUSH      hbrBackground;
    LPCSTR      lpszMenuName;
    LPCSTR      lpszClassName;
} WNDCLASSA, *PWNDCLASSA, FAR *LPWNDCLASSA;

typedef struct tagWNDCLASSW {
    UINT        style;
    WNDPROC     lpfnWndProc;
    int         cbClsExtra;
    int         cbWndExtra;
    HINSTANCE   hInstance;
    HICON       hIcon;
    HCURSOR     hCursor;
    HBRUSH      hbrBackground;
    LPCWSTR     lpszMenuName;
    LPCWSTR     lpszClassName;
} WNDCLASSW, *PWNDCLASSW, FAR *LPWNDCLASSW;
typedef WNDCLASSW WNDCLASS;
typedef PWNDCLASSW PWNDCLASS;

typedef struct tagHWND HWND_HANDLE;
typedef HWND_HANDLE* HWND;


WINGDIAPI int  WINAPI SelectClipRgn(HDC, HRGN);
WINGDIAPI COLORREF WINAPI SetTextColor(HDC, COLORREF);
WINGDIAPI BOOL  WINAPI SetWindowOrgEx(HDC, int, int, LPPOINT);
WINGDIAPI HFONT   WINAPI CreateFontIndirectW(CONST LOGFONTW *);
WINGDIAPI BOOL WINAPI DeleteObject(HGDIOBJ);
#define CreateFontIndirect  CreateFontIndirectW

#define CreateWindowW(lpClassName, lpWindowName, dwStyle, x, y, nWidth, nHeight, hWndParent, hMenu, hInstance, lpParam)\
CreateWindowExW(0L, lpClassName, lpWindowName, dwStyle, x, y, nWidth, nHeight, hWndParent, hMenu, hInstance, lpParam)
#define CreateWindow  CreateWindowW
WINUSERAPI HWND WINAPI CreateWindowExW( DWORD dwExStyle, LPCWSTR lpClassName, LPCWSTR lpWindowName,DWORD dwStyle,int X,int Y,int nWidth,int nHeight, HWND hWndParent , HMENU hMenu, HINSTANCE hInstance, LPVOID lpParam);
#define CreateWindowEx  CreateWindowExW


int WINAPI GetWindowTextW( HWND hWnd, LPWSTR lpString, int nMaxCount);
#define DrawText  DrawTextW
#define GetWindowText  GetWindowTextW


WINUSERAPI BOOL WINAPI IsWindow(HWND hWnd);
WINUSERAPI BOOL WINAPI MoveWindow( HWND hWnd,int X,int Y,int nWidth,int nHeight,BOOL bRepaint);
WINUSERAPI BOOL WINAPI MoveWindow(HWND hWnd,int X,int Y,int nWidth,int nHeight,BOOL bRepaint);
WINUSERAPI BOOL WINAPI SetRect( LPRECT lprc,int xLeft,int yTop,int xRight,int yBottom);
WINUSERAPI BOOL WINAPI DestroyWindow(HWND hWnd);
WINUSERAPI LONG WINAPI GetWindowLongW(HWND hWnd,int nIndex);
WINUSERAPI LONG WINAPI SetWindowLongW(HWND hWnd,int nIndex, LONG dwNewLong);
WINUSERAPI BOOL WINAPI SetMenu(HWND hWnd,HMENU hMenu);
WINUSERAPI BOOL WINAPI GetWindowRect( HWND hWnd, LPRECT lpRect);
WINUSERAPI int WINAPI DialogBoxParamW( HINSTANCE hInstance, LPCTSTR lpTemplateName, HWND hWndParent ,DLGPROC lpDialogFunc, LPARAM dwInitParam);
WINUSERAPI BOOL WINAPI ShowScrollBar(HWND hWnd,int wBar, BOOL bShow);
WINUSERAPI BOOL WINAPI IsIconic(HWND hWnd);
WINUSERAPI int WINAPI DrawTextW( HDC hDC, LPCWSTR lpString, int nCount, LPRECT lpRect, UINT uFormat);
WINUSERAPI BOOL WINAPI DestroyMenu( HMENU hMenu);
WINUSERAPI BOOL WINAPI ClientToScreen( HWND hWnd, LPPOINT lpPoint);
WINUSERAPI BOOL WINAPI InvalidateRect( HWND hWnd , CONST RECT *lpRect, BOOL bErase);
WINUSERAPI BOOL WINAPI SetForegroundWindow( HWND hWnd);
WINUSERAPI BOOL WINAPI ShowWindow( HWND hWnd, int nCmdShow);
WINUSERAPI DWORD WINAPI CheckMenuItem( HMENU hMenu, UINT uIDCheckItem, UINT uCheck);
WINUSERAPI HMENU WINAPI CreatePopupMenu(VOID);
WINUSERAPI BOOL WINAPI EnableMenuItem( HMENU hMenu, UINT uIDEnableItem, UINT uEnable);
WINUSERAPI BOOL WINAPI MessageBeep( UINT uType );
WINUSERAPI int WINAPI GetSystemMetrics( int nIndex );
WINUSERAPI BOOL WINAPI SetWindowPos(HWND hWnd, HWND hWndInsertAfter,int X,int Y,int cx,int cy, UINT uFlags);
WINUSERAPI BOOL WINAPI TrackPopupMenu(HMENU hMenu,UINT uFlags,int x,int y,int nReserved,HWND hWnd,CONST RECT *prcRect);
WINUSERAPI BOOL WINAPI AppendMenuW( HMENU hMenu, UINT uFlags, UINT uIDNewItem, LPCWSTR lpNewItem );
WINUSERAPI int WINAPI LoadStringW( HINSTANCE hInstance, UINT uID, LPWSTR lpBuffer, int nBufferMax);
WINUSERAPI int WINAPI MessageBoxW( HWND hWnd ,LPCWSTR lpText, LPCWSTR lpCaption, UINT uType);
WINUSERAPI HWND WINAPI GetParent(HWND hWnd);
WINUSERAPI BOOL WINAPI PostMessageW( HWND hWnd, UINT Msg, WPARAM wParam, LPARAM lParam );
WINUSERAPI LRESULT WINAPI SendMessageW(HWND hWnd,UINT Msg,WPARAM wParam,LPARAM lParam);
WINUSERAPI BOOL WINAPI PeekMessageW( LPMSG lpMsg, HWND hWnd, UINT wMsgFilterMin, UINT wMsgFilterMax, UINT wRemoveMsg);
WINUSERAPI HDC WINAPI GetDC( HWND hWnd);
WINUSERAPI int WINAPI ReleaseDC( HWND hWnd, HDC hDC);
WINUSERAPI HWND WINAPI GetWindow( HWND hWnd, UINT uCmd);
WINUSERAPI HWND WINAPI GetForegroundWindow(VOID);
WINUSERAPI BOOL WINAPI IsWindowVisible(HWND hWnd);
WINUSERAPI int WINAPI GetClassNameW( HWND hWnd, LPWSTR lpClassName, int nMaxCount);
WINUSERAPI HWND WINAPI FindWindowW(LPCWSTR lpClassName ,LPCWSTR lpWindowName);
WINUSERAPI BOOL WINAPI GetClientRect( HWND hWnd, LPRECT lpRect);
WINUSERAPI UINT WINAPI SetTimer(HWND hWnd , UINT nIDEvent, UINT uElapse, TIMERPROC lpTimerFunc);
WINUSERAPI BOOL WINAPI KillTimer( HWND hWnd, UINT uIDEvent);
WINUSERAPI VOID WINAPI PostQuitMessage(int nExitCode);
WINUSERAPI ATOM WINAPI RegisterClassW(CONST WNDCLASSW *lpWndClass);
WINUSERAPI BOOL WINAPI GetMessageW( LPMSG lpMsg, HWND hWnd , UINT wMsgFilterMin, UINT wMsgFilterMax);
WINUSERAPI BOOL WINAPI UpdateWindow(HWND hWnd);
WINUSERAPI LONG WINAPI DispatchMessageW( CONST MSG *lpMsg);
void InitPopupMenu(int nExtFunc, void *pExtFunc);
#define GetWindowLong  GetWindowLongW
#define SetWindowLong  SetWindowLongW
#define DialogBoxParam  DialogBoxParamW
#define DrawText  DrawTextW
#define AppendMenu  AppendMenuW
#define LoadString  LoadStringW
#define MessageBox  MessageBoxW
#define PostMessage  PostMessageW
#define SendMessage  SendMessageW
#define PeekMessage  PeekMessageW
#define GetClassName  GetClassNameW
#define FindWindow  FindWindowW
#define RegisterClass  RegisterClassW
#define GetMessage  GetMessageW
#define DispatchMessage  DispatchMessageW


WINBASEAPI int WINAPI WideCharToMultiByte(UINT CodePage, DWORD dwFlags, LPCWSTR  lpWideCharStr, int cchWideChar, LPSTR lpMultiByteStr, int cchMultiByte, LPCSTR lpDefaultChar, LPBOOL lpUsedDefaultChar);
WINBASEAPI int WINAPI MultiByteToWideChar(UINT CodePage, DWORD dwFlags, LPCSTR lpMultiByteStr, int cchMultiByte, LPWSTR lpWideCharStr, int cchWideChar);
WINBASEAPI DWORD WINAPI WaitForSingleObject( HANDLE hHandle, DWORD dwMilliseconds );
WINBASEAPI BOOL WINAPI ReleaseMutex( HANDLE hMutex );
WINBASEAPI VOID WINAPI SetLastError( DWORD dwErrCode );
//===========================================
//[NSV3 Porting] removed sleep.cpp file planio : 629
//===========================================
#ifndef _LINUX
WINBASEAPI VOID WINAPI Sleep( DWORD dwMilliseconds );
#endif
WINBASEAPI VOID WINAPI GetLocalTime( LPSYSTEMTIME lpSystemTime );
WINBASEAPI BOOL WINAPI FreeLibrary( HMODULE hLibModule );
WINBASEAPI HMODULE WINAPI LoadLibraryW( LPCWSTR lpLibFileName );
WINBASEAPI FARPROC WINAPI GetProcAddress( HMODULE hModule, LPCSTR lpProcName );
WINBASEAPI int WINAPI lstrcmpW( LPCWSTR lpString1, LPCWSTR lpString2 );
WINBASEAPI int WINAPI lstrcmpiW(LPCWSTR lpString1,LPCWSTR lpString2);
WINBASEAPI LPWSTR WINAPI lstrcpyW( LPWSTR lpString1, LPCWSTR lpString2 );
WINBASEAPI int WINAPI lstrlenW( LPCWSTR lpString );
WINBASEAPI VOID WINAPI GetSystemTime( LPSYSTEMTIME lpSystemTime );
WINBASEAPI int WINAPI GetDateFormatW( LCID Locale, DWORD dwFlags, CONST SYSTEMTIME *lpDate, LPCWSTR lpFormat, LPWSTR lpDateStr, int cchDate);
WINBASEAPI int WINAPI GetTimeFormatW( LCID     Locale, DWORD    dwFlags, CONST SYSTEMTIME *lpTime, LPCWSTR lpFormat, LPWSTR  lpTimeStr, int cchTime);
WINBASEAPI BOOL WINAPI SetLocalTime( CONST SYSTEMTIME *lpSystemTime );
WINBASEAPI BOOL WINAPI CreateDirectoryW( LPCWSTR lpPathName, LPSECURITY_ATTRIBUTES lpSecurityAttributes );
WINBASEAPI DWORD WINAPI GetLastError(VOID);
WINBASEAPI HANDLE WINAPI CreateMutexW(LPSECURITY_ATTRIBUTES lpMutexAttributes, BOOL bInitialOwner, LPCWSTR lpName );
WINBASEAPI BOOL WINAPI CloseHandle( HANDLE hObject );
#define LoadLibrary  LoadLibraryW
#define lstrcmp  lstrcmpW
#define lstrcmpi  lstrcmpiW
#define lstrcpy  lstrcpyW
#define lstrlen  lstrlenW
#define GetDateFormat  GetDateFormatW
#define GetTimeFormat  GetTimeFormatW
#define CreateDirectory  CreateDirectoryW
#define CreateMutex  CreateMutexW


#define MAKEINTRESOURCEW(i) (LPWSTR)((DWORD)((WORD)(i)))
#define MAKEINTRESOURCE  MAKEINTRESOURCEW

short _isnan_os9( float *pfnum );
void __cdecl fgetws_init();
WCHAR * __cdecl fgetws(WCHAR *, int, FILE *);
int __cdecl fputws( const WCHAR *, FILE *);
int __cdecl fgetws_seek(FILE *stream, long offset, int orgin, int nFlag);	// 2004-04-20	Ver6 CSVオフセット保存対応

short _finite_os9( double *pdnum );

// todo1.[NSV7] データモジュール用構造体
typedef struct tagUNIRES {
	mh_com		*mh;				// ﾓｼﾞｭｰﾙﾊﾝﾄﾞﾙ
	void 		*pmod;				// ﾃﾞｰﾀﾓｼﾞｭｰﾙﾎﾟｲﾝﾀ
} UNIRES;
typedef UNIRES *	PUNIRES;

// Ver4 フォント情報構造体変更(S_UNICODE_LINK→UNIFONT)
typedef struct tagEMU_HANDLE {
	int			type;				// ﾊﾝﾄﾞﾙﾀｲﾌﾟ
	char		szName[NAME_MAX+1];	// ﾊﾝﾄﾞﾙ名
	union {
		event_id	event;			// ｲﾍﾞﾝﾄｾﾏﾌｫID
		UNIFONT 	font;			// UNICODE ﾌｫﾝﾄｵﾌﾞｼﾞｪｸﾄ
		HWND	    hWnd;			// OS9ｳｨﾝﾄﾞｳ情報
		UNIRES		datamod;		// ﾃﾞｰﾀﾓｼﾞｭｰﾙ情報
	} loc;
} EMU_HANDLE;
typedef EMU_HANDLE *	PEMU_HANDLE;

// 00/08/05 add by naka (S) : CallBack関数へのユーザーデータ領域定義
typedef struct tagUser_Data {
	HWND		hWnd;					// ウィンドウハンドル
	UINT 		message;				// ウィンドウメッセージ
	WPARAM		wParam;					// WORD パラメータメッセージ
	LPARAM		lParam;					// LONG パラメータメッセージ
} USER_DATA;
typedef USER_DATA *	PUSER_DATA;


typedef struct tagChild_Data {
// 00/07/29 add by Naka (S) : 設計見直しにより管理テーブル修正
	SHORT	    nstatus;				// 画面ｽﾃｰﾀｽ　0:未表示/1:表示中
	PEMU_HANDLE	hObject;				// ハンドル
	WNDCLASSW	child_wc;				// 子ウィンドウクラス定義
// 00/07/29 add by Naka (E)
	HWND		child_hwnd;				// 子ウィンドウハンドル
	LPCWSTR 	lpString;				// ウィンドウタイトル
	TCHAR		szAppName[APP_NAME_MAX];// ｱﾌﾟﾘｹｰｼｮﾝ名
	VOID 		*user_data;				// CallBack関数へのパラメータ使用の場合利用
	VOID		*pTemp;					// ﾃﾝﾎﾟﾗﾘｰﾎﾟｲﾝﾀｰ
} CHILD_DATA;
typedef CHILD_DATA *	PCHILD_DATA;

/*
typedef struct _FILE {
	HANDLE hFile;		//	handle of this file
	BOOL nType;			//	0:binary 1:text ...now 0 only 
	BYTE* fbuff;
	long fsize;
	size_t fseekp;
}FILE;
*/

#ifdef _LINUX
#ifndef	_TIMESTAMP
#define	_TIMESTAMP
// OS-9でFILETIMEの変わりに使用する
typedef struct tagTIMESTAMP {
	time_t		time;		// ｸﾞﾘﾆｯｼﾞ標準時1970年1月1日からの秒数
	u_int32		tick;		// ﾃｨｯｸ値
} TIMESTAMP;
#endif//_TIMESTAMP
#endif //_LINUX

enum tagHTYPE {
	WEM_HT_SEMAPHORE = 1,			// semaphore
	WEM_HT_EVENT,					// event object
	WEM_HT_MUTEX,					// mutex object
	WEM_HT_PROCESS,					// process
	WEM_HT_THREAD,					// thread
	WEM_HT_FILE,					// file
	WEM_HT_HWND,					// Window Handle
	WEM_HT_FONT,					// font object
	WEM_HT_RC,						// ﾘｿｰｽ object
};


typedef class tagCOMMON_DATA {
public:
	DWORD	    StyleMsg;				/* 起動Windowスタイル 	*/
	WIN_ID 		root_mgr;				// WINMGR ﾙｰﾄｳｨﾝﾄﾞｳID
	GFX_DIMEN   win_titleh;				// 画面タイトル高さ
	GFX_DIMEN   mgr_width;				// 画面最大幅
	GFX_DIMEN	mgr_height;				// 画面最大高さ
	MSG_MBOX_ID mgr_mbox;				/* Mailbox ID 			*/
	UINT		nLinkCount;				// ﾘﾝｸ数
	UINT		root_wc_cnt;			// 親ウィンドウクラス定義数		// 00/07/29 add by Naka : 設計見直しにより管理テーブル修正
	WNDCLASSW	root_wc;				// 親ウィンドウクラス定義
	UINT		child_wc_cnt;			// 子ウィンドウクラス定義数
	ULONG		ulNextCell;				// 次のセルの方向				// 00/08/05 add by Naka : 表用制御に追加
	VOID        *pprwNextCell;			// 表のPPRWGLOBALのポインター	// 00/08/05 add by Naka : 表用制御に追加
	PEMU_HANDLE	hObject;				// 親エミュレートハンドル		// 00/07/29 add by Naka : 設計見直しにより管理テーブル修正
	HWND		root_hwnd;				// 親ウィンドウハンドル
	UINT		child_cnt;				// 子ウィンドウ数
	CHILD_DATA	Child_Data[MAX_CHILD];	// 子ウィンドウ情報
	FILE		*fpipe;					// メッセージパラメータ用パイプハンドル
	SHORT		nParaCount;				// 現在パラメータ格納数
	WPARAM		wParam;					// WORD パラメータメッセージ
	LPARAM		lParam;					// LONG パラメータメッセージ

	CHAR		now_sig_arr[5];			// シグナル管理テーブル(MESSAGE_SIG,FRAME_TIMER_SIG,USER_TIMER_SIG,PAGE_TIMER_SIG,予備)

	SHORT		nSysMenuFlag;			// システムメニュー起動中=1		// 00/08/05 add by Naka : システムメニュー呼び出し中フラグ
	SHORT		nBackPage;				// 呼び元ページ番号（システム設定用）
	SHORT		nNowPage;				// 呼び先ページ番号（システム設定用）

	SHORT		nNowError1;				// エラー１
	SHORT		nNowError2;				// エラー２
	void*		pNowError;				// エラー(汎用的に使用できるように、ポインタとします。)
	SHORT		nCommFlag1;				// 通信用1(1:プロコン)
	SHORT		nCommFlag2;				// 通信用2
	SHORT	    nPageFlag;				/* ページ切り替えフラグ */
	SHORT	    nSysStyle;				/* システムメニュー起動スタイル 0:通常/1:popup	*/
	RECT 		rErea;					// 矩形エリア
										// .left .top .right .bottom
	time_t 		StartTime ;				///< ｼｽﾃﾑ起動時間
										///< fScreenSaver=1のときｽｸﾘｰﾝｾｰﾊﾞの監視開始時間として使用する
	BOOL 		fTouchSound ;			// ﾀｯﾁ音
	int 		fScreenSaver ;			///< ｽｸﾘｰﾝｾｰﾊﾞ
										/// fScreenSaverは、ｽｸﾘｰﾝｾｰﾊﾞ制御ﾌﾗｸﾞ。ｽｸﾘｰﾝｾｰﾊﾞを制御実行しているのは、SB/SWﾀｲﾏｰ処理(PNLCommTimerProc)
										/// でfScreenSaverﾌﾗｸﾞの状態とStartTimeからの経過時間により実行される。
										/// fScreenSaverフラグの取りうる値
										/// ０：スクリーンセーバを使用しない
										/// １：スクリーンセーバを使用する。監視状態(StartTimeからの経過時間を監視）
										/// ２：スクリーンセーバを使用する。スクリーンセーバ中（画面ﾀｯﾁ操作で監視状態にする）
	long 		lScreenSavrTime ;		// ｽｸﾘｰﾝｾｰﾊﾞ起動時間
	SHORT 		nBuzzer ;				// ﾌﾞｻﾞｰ音
	BOOL    	fAutoRevert;			// 自動復帰（0/1）

	PVOID       pSBSW;					// $SB/$SW監視用ポインター
	PVOID		pTemp1;					// ワークポインター１
	PVOID		pTemp2;					// ワークポインター２

	short 		nNowStn;				//	Port
	short		nNowCmd1;				//	Finsコマンドタイプ
	short		nNowCmd2;				//	Finsコマンドタイプ

	BOOL		fErrorReadIPP;			// KIMURA 2000/08/10 IPP読み込み異常処理

	short 		nNowi32Value;			// 現在のイベント処理番号
	short 		nDlgFlag;				// 00/08/30 Jiang 日付／時刻設定用ダイアログ用	 00.11.2 K.Konomi B0,B1に意味付け
	short 		bEndFlag;				// 00/08/30 Jiang 日付／時刻設定用ダイアログ用
	short 		nMacroProjectLoad;		// 00/10/12 S.Nakata ﾌﾟﾛｼﾞｪｸﾄﾛｰﾄﾞ時ﾏｸﾛ実行用(0:不可／１：可)
	short 		nLoadDefaultTrend;		// 00/09/23 S.Nakata ﾃﾞﾌｧﾙﾄﾄﾚﾝﾄﾞﾌｧｲﾙﾛｰﾄﾞ？(=0x01:ﾃﾞﾌｫﾙﾄﾌｧｲﾙﾛｰﾄﾞ中)
										// 0x02=ｱﾗｰﾑﾛｰﾄﾞされている
	TIMESTAMP 	tsNow;
	TIMESTAMP  	tsLast;
	BOOL 		bRtnFlag;

	UINT		uiEventChkTbl[4];		// 00.9.4 K.Konomi タッチオフ処理用に追加 [0]:flag [1]:x [2]:y [3]:window handle

	short		nModalParentID;			// 00.9.11 K.Konomi system modal dialogの元のwindow ID(pprwGlobalTb[n])
	RECT		invalidateRect;			// 00.9.20 K.Konomi InvalidateRect()での矩形指定用
	RECT		invalidateRect2;		// 00.9.20 K.Konomi InvalidateRect()での矩形指定用
	short		invalidateRectFlag;		// 00.9.20 K.Konomi InvalidateRect()での矩形指定用Flag
	short		PageChangePostedFlag;	// 00.9.21 K.Konomi PageChange messageがPostされてMainが受け取るまでの間ON

	USER_DATA   *pUserBuf;				// 00.9,26 K.Konomi PostMessageのwParam,lParam用のバッファ

	HWND		hWnd4MoveMsgBox;		// 00.10.2 K.Konomi MsgBox移動用のハンドル

	short		nNowErrorBeep;			// 00.10.10 s.nakamura ERRORでBEEP中フラグ
	short		nNowMsgBox;				// 00.10.24 s.nakamura MessageBoxW表示中フラグ
	short		nLockMsgExpose;			// 00.11.21 K.Konomi Page切り替え時のPopup強制Close後にWM_PAINTまで描画しないようにする
	short		nNoCheckStartInput;		// 00.11.23 K.Konomi SetFocus時は2点押しチェックをしない
	short		nNoMoveMsgBox;			// 00.12.6 K.Konomi MsgBox移動禁止フラグ

										// 以降、Version1.10用に追加
	WORD		wSB_12;					// 01.05.20 T.Shimizu ブザー用SB保持領域（連続）
	WORD		wSB_13;					// 01.05.20 T.Shimizu ブザー用SB保持領域（単音）
	WORD		wSB_14;					// 01.05.20 T.Shimizu ブザー用SB保持領域（長音）

										// 以降、Version2.00用に追加
	short		nVideoBoard;			// 01.07.24 T.Shimizu ビデオボード装着有無
	void		*VideoInfo;				// 01.07.24 T.Shimizu ビデオ情報構造体用ポインタ
	short		nVideoCapture;			// 01.07.24 T.Shimizu ビデオキャプチャー中
	short		nShiftFlg;				// 01.07.24 T.Shimizu 視覚ｾﾝｻｰｺﾝｿｰﾙのSHIFTフラグ

	short		nSysLangCnt;			// 01.12.14 T.Shimizu システム言語数   (System.iniのLangNum)
	short		nSysLangType;			// 01.12.14 T.Shimizu システム言語番号 (0:Jpn, 1:Eng, ...)

										// 以降、Version2.00品質改善用に追加
	short 		nWaitMsgbox;			// 02.01.16 S.Nakata ﾒｯｾｰｼﾞBOX表示待機用ﾌﾗｸﾞ (0:なし, 1:待機中)
	WPARAM 		nWaitMsgboxuParam;		// 02.01.16 S.Nakata ﾒｯｾｰｼﾞBOX表示待機用ﾊﾟﾗﾒｰﾀ1
	LPARAM 		nWaitMsgboxlParam;		// 02.01.16 S.Nakata ﾒｯｾｰｼﾞBOX表示待機用ﾊﾟﾗﾒｰﾀ2

	short 		nInitMsgbox;			// 02.02.07 T.Shimizu 起動時メッセージボックス表示済みフラグ

										// 性能改善2用に追加
	short 		nErrToSysMenu;			// 02.02.25 T.Shimizu エラーによるシステムメニュー移行

	short		nSysCaptureSet;			// 02.10.02 $SB24によるビデオキャプチャ保存方法
										//			(-1:実施しない、0:停止、1:更新)
	short		nSysCaptureStat;		// 02.10.02 $SB24によるビデオキャプチャ状態

										// Ver4 不具合対応
	HWND		hWndEnter;				// 03.02.14 キー送信後で画面を閉じる場合にセット
	short		nPostOff;				// 03.02.17 ON中にﾎﾟｯﾌﾟｱｯﾌﾟ画面表示の場合の強制OFF送信用
	HWND		hWndVkey;				// 03.03.26 仮想ｷｰﾎﾞｰﾄﾞのEnterｷｰON残り対策用

										// Ver5対応
	int 		fScreenSaverType;		///< iniのｽｸﾘｰﾝｾｰﾊﾞ設定(ﾊﾞｯｸﾗｲﾄ消去後戻す時に使用)
	char		cResolution;			///< 画面サイズ(S=SVGA, V=VGA, Q=QVGA)
	
										///< Ver6対応
	int			nExitCode;				///< 終了コードPostQuitMessage()関数でｾｯﾄされる
	u_int32		done;					///< 処理終了フラグ(0:ラン処理中/1:ラン処理終了)
	short		nTransBackPage;			///< 転送開始時呼び元ページ番号(転送完了後、元に戻る画面番号保持用)

	xw::Window	*drag_win ;				///< ﾎﾟｯﾌﾟｱｯﾌﾟ画面移動用WIN-ID(≠NULL:移動するWindowsID)
	int			nDragOn ;				///< 最初にﾀｯﾁされたかどうかを示す(0:ﾀｯﾁなし/1:最初/2:移動中)
	int			nPopTouchCnt;			///< ﾎﾟｯﾌﾟｱｯﾌﾟ画面用ﾀｯﾁｶｳﾝﾀｰ
	int			nCmdTouchCnt;			///< ｺﾏﾝﾄﾞﾎﾞﾀﾝによる移動用ﾀｯﾁｶｳﾝﾀｰ
	int			nMenuTouchCnt;			///< ﾎﾟｯﾌﾟｱｯﾌﾟﾒﾆｭｰ用ﾀｯﾁｶｳﾝﾀｰ
	int			nMsgTouchCnt;			///< ﾒｯｾｰｼﾞﾎﾞｯｸｽ用ﾀｯﾁｶｳﾝﾀｰ
	int			nSysTouchCnt;			///< ｽｸﾘｰﾝｾｰﾊﾞ解除用ﾀｯﾁｶｳﾝﾀｰ
	BOOL		nCornerSelect[4];		///< 4隅押下状態(0:OFF/1:ON)
	short		nReqSysMenu;			///< ｼｽﾃﾑﾒﾆｭｰ切り替え要求ﾌﾗｸﾞ
	HINSTANCE 	hInstanceMtoW[3];		///< [NSV670] ﾏﾙﾁﾊﾞｲﾄ→ﾕﾆｺｰﾄﾞ変換ﾃｰﾌﾞﾙ用ｲﾝｽﾀﾝｽﾊﾝﾄﾞﾙ
	HINSTANCE 	hInstanceWtoM[3];		///< [NSV670] ﾕﾆｺｰﾄﾞ→ﾏﾙﾁﾊﾞｲﾄ変換ﾃｰﾌﾞﾙ用ｲﾝｽﾀﾝｽﾊﾝﾄﾞﾙ
	HINSTANCE 	hInstanceRC;			///< [NSV670] ﾘｿｰｽ退避用ｲﾝｽﾀﾝｽﾊﾝﾄﾞﾙ

										// Ver8 EIPタグ通信対応
	int			tagCheckMessageDisp;	///< PLCとNSでタグのRevisionIDが異なる場合、メッセージ表示してから、照合を開始するためのフラグ。（0 when there is user keyboard popup with
	bool		nBacklightType;
	unsigned short pwFlag;
//=================================================
//[NSV3 Porting]
//added for window open handling while multiple potmessages is done
//for window handle	
//=================================================	
#ifdef _LINUX	
	bool 		bWinCreate;
#endif	
public:
	tagCOMMON_DATA() {
		memset(this, 0, sizeof(*this));
	}

	unsigned short getpwFlag()
	{
		return pwFlag;
	}

	void setpwFlag(unsigned short flag)
	{
		pwFlag = flag;
	}
	void setStyleMsg(DWORD _StyleMsg) {
		StyleMsg = _StyleMsg;
	}
	DWORD getStyleMsg() const {
		return StyleMsg;
	}

	void setroot_mgr(WIN_ID _root_mgr) {
		root_mgr = _root_mgr;
	}
	WIN_ID getroot_mgr() const {
		return root_mgr;
	}

	void setwin_titleh(GFX_DIMEN _win_titleh) {
		win_titleh = _win_titleh;
	}
	GFX_DIMEN getwin_titleh() const {
		return win_titleh;
	}

	void setmgr_width(GFX_DIMEN _mgr_width) {
		mgr_width = _mgr_width;
	}
	GFX_DIMEN getmgr_width() const {
		return mgr_width;
	}

	void setmgr_height(GFX_DIMEN _mgr_height) {
		mgr_height = _mgr_height;
	}
	GFX_DIMEN getmgr_height() const {
		return mgr_height;
	}

	void setmgr_mbox(MSG_MBOX_ID _mgr_mbox) {
		mgr_mbox = _mgr_mbox;
	}
	MSG_MBOX_ID getmgr_mbox() const {
		return mgr_mbox;
	}

	void setnLinkCount(UINT _nLinkCount) {
		nLinkCount = _nLinkCount;
	}
	UINT getnLinkCount() const {
		return nLinkCount;
	}

	void setroot_wc_cnt(UINT _root_wc_cnt) {
		root_wc_cnt = _root_wc_cnt;
	}
	UINT getroot_wc_cnt() const {
		return root_wc_cnt;
	}

	void setroot_wc(WNDCLASSW _root_wc) {
		root_wc = _root_wc;
	}
	WNDCLASSW getroot_wc() const {
		return root_wc;
	}
	WNDCLASSW *getproot_wc() {
		return &root_wc;
	}
	void *copyroot_wcpointer(const WNDCLASSA *wc) {
		return memcpy( &root_wc, wc, sizeof(WNDCLASSA));
	}
	void *copyroot_wcpointer(const WNDCLASSW *wc) {
		return memcpy( &root_wc, wc, sizeof(WNDCLASSW));
	}

	void setchild_wc_cnt(UINT _child_wc_cnt) {
		child_wc_cnt = _child_wc_cnt;
	}
	UINT getchild_wc_cnt() const {
		return child_wc_cnt;
	}
	UINT incrementchild_wc_cnt() {
		return child_wc_cnt++;
	}
	UINT decrementchild_wc_cnt() {
		return child_wc_cnt--;
	}

	void setulNextCell(ULONG _ulNextCell) {
		ulNextCell = _ulNextCell;
	}
	ULONG getulNextCell() const {
		return ulNextCell;
	}

	void setpprwNextCell(VOID *_pprwNextCell) {
		pprwNextCell = _pprwNextCell;
	}
	VOID *getpprwNextCell() const {
		return pprwNextCell;
	}

	void sethObject(PEMU_HANDLE _hObject) {
		hObject = _hObject;
	}
	PEMU_HANDLE gethObject() const {
		return hObject;
	}

	void setroot_hwnd(HWND _root_hwnd) {
		root_hwnd = _root_hwnd;
	}
	HWND getroot_hwnd() const {
		return root_hwnd;
	}

	void setchild_cnt(UINT _child_cnt) {
		child_cnt = _child_cnt;
	}
	UINT getchild_cnt() const {
		return child_cnt;
	}

	void setChild_Data(int num, CHILD_DATA _Child_Data) {
		Child_Data[num] = _Child_Data;
	}
	CHILD_DATA getChild_Data(int num) {
		return Child_Data[num];
	}
	CHILD_DATA *getChild_Dataaddr(int num) {
		return &Child_Data[num];
	}

	void setfpipe(FILE *_fpipe) {
		fpipe = _fpipe;
	}
	FILE *getfpipe() const {
		return fpipe;
	}

	void setnParaCount(SHORT _nParaCount) {
		nParaCount = _nParaCount;
	}
	SHORT getnParaCount() const {
		return nParaCount;
	}
	SHORT incrementnParaCount() {
		return nParaCount++;
	}
	SHORT decrementnParaCount() {
		return nParaCount--;
	}

	void setwParam(WPARAM _wParam) {
		wParam = _wParam;
	}
	WPARAM getwParam() const {
		return wParam;
	}

	void setlParam(LPARAM _lParam) {
		lParam = _lParam;
	}
	LPARAM getlParam() const {
		return lParam;
	}

	void setnow_sig_arr(int num, CHAR _now_sig_arr) {
		now_sig_arr[num] = _now_sig_arr;
	}
	CHAR getnow_sig_arr(int num) {
		return now_sig_arr[num];
	}
	void incrementnow_sig_arr(int num) {
		now_sig_arr[num]++;
	}
	void decrementnow_sig_arr(int num) {
		now_sig_arr[num]--;
	}
	void addnow_sig_arr(int num, int val) {
		now_sig_arr[num] += val;
	}

	void setnSysMenuFlag(SHORT _nSysMenuFlag) {
		nSysMenuFlag = _nSysMenuFlag;
	}
	SHORT getnSysMenuFlag() const {
		return nSysMenuFlag;
	}

	void setnBackPage(SHORT _nBackPage) {
		nBackPage = _nBackPage;
	}
	SHORT getnBackPage() const {
		return nBackPage;
	}

	void setnNowPage(SHORT _nNowPage) {
		nNowPage = _nNowPage;
	}
	SHORT getnNowPage() const {
		return nNowPage;
	}

	void setnNowError1(SHORT _nNowError1) {
		nNowError1 = _nNowError1;
	}
	SHORT getnNowError1() const {
		return nNowError1;
	}

	void setnNowError2(SHORT _nNowError2) {
		nNowError2 = _nNowError2;
	}
	SHORT getnNowError2() const {
		return nNowError2;
	}

	void setnNowResponseBufer(void* _pErr) {
		pNowError = _pErr;
	}
	void* getnNowResponseBufer() const {
		return pNowError;
	}

	void setnCommFlag1(SHORT _nCommFlag1) {
		nCommFlag1 = _nCommFlag1;
	}
	SHORT getnCommFlag1() const {
		return nCommFlag1;
	}

	void setnCommFlag2(SHORT _nCommFlag2) {
		nCommFlag2 = _nCommFlag2;
	}
	SHORT getnCommFlag2() const {
		return nCommFlag2;
	}

	void setnPageFlag(SHORT _nPageFlag) {
		nPageFlag = _nPageFlag;
	}
	SHORT getnPageFlag() const {
		return nPageFlag;
	}

	void setnSysStyle(SHORT _nSysStyle) {
		nSysStyle = _nSysStyle;
	}
	SHORT getnSysStyle() const {
		return nSysStyle;
	}

	void setrErea(RECT _rErea) { // RECT WINDEF.H
		rErea = _rErea;
	}
	RECT getrErea() const {
		return rErea;
	}
	RECT *getrEreaaddr() {
		return &rErea;
	}

	void setStartTime(time_t _StartTime) {
		StartTime = _StartTime;
	}
	time_t getStartTime() const {
		return StartTime;
	}
	time_t *getpStartTime() {
		return &StartTime;
	}

	void setfTouchSound(BOOL _fTouchSound) {
		fTouchSound = _fTouchSound;
	}
	BOOL getfTouchSound() const {
		return fTouchSound;
	}

	void setfScreenSaver(int _fScreenSaver) {
		fScreenSaver = _fScreenSaver;
	}
	int getfScreenSaver() const {
		return fScreenSaver;
	}

	void setlScreenSavrTime(long _lScreenSavrTime) {
		lScreenSavrTime = _lScreenSavrTime;
	}
	long getlScreenSavrTime() const {
		return lScreenSavrTime;
	}

	void setnBuzzer(SHORT _nBuzzer) {
		nBuzzer = _nBuzzer;
	}
	SHORT getnBuzzer() const {
		return nBuzzer;
	}

	void setfAutoRevert(BOOL _fAutoRevert) {
		fAutoRevert = _fAutoRevert;
	}
	BOOL getfAutoRevert() const {
		return fAutoRevert;
	}

	void setpSBSW(PVOID _pSBSW) {
		pSBSW = _pSBSW;
	}
	PVOID getpSBSW() const {
		return pSBSW;
	}

	void setpTemp1(PVOID _pTemp1) {
		pTemp1 = _pTemp1;
	}
	PVOID getpTemp1() const {
		return pTemp1;
	}

	void setpTemp2(PVOID _pTemp2) {
		pTemp2 = _pTemp2;
	}
	PVOID getpTemp2() const {
		return pTemp2;
	}

	void setnNowStn(short _nNowStn) {
		nNowStn = _nNowStn;
	}
	short getnNowStn() const {
		return nNowStn;
	}

	void setnNowCmd1(short _nNowCmd1) {
		nNowCmd1 = _nNowCmd1;
	}
	short getnNowCmd1() const {
		return nNowCmd1;
	}

	void setnNowCmd2(short _nNowCmd2) {
		nNowCmd2 = _nNowCmd2;
	}
	short getnNowCmd2() const {
		return nNowCmd2;
	}

	void setfErrorReadIPP(BOOL _fErrorReadIPP) {
		fErrorReadIPP = _fErrorReadIPP;
	}
	BOOL getfErrorReadIPP() const {
		return fErrorReadIPP;
	}

	void setnNowi32Value(short _nNowi32Value) {
		nNowi32Value = _nNowi32Value;
	}
	short getnNowi32Value() const {
		return nNowi32Value;
	}

	void setnDlgFlag(short _nDlgFlag) {
		nDlgFlag = _nDlgFlag;
	}
	short getnDlgFlag() const {
		return nDlgFlag;
	}

	void setbEndFlag(short _bEndFlag) {
		bEndFlag = _bEndFlag;
	}
	short getbEndFlag() const {
		return bEndFlag;
	}

	void setnMacroProjectLoad(short _nMacroProjectLoad) {
		nMacroProjectLoad = _nMacroProjectLoad;
	}
	short getnMacroProjectLoad() const {
		return nMacroProjectLoad;
	}

	void setnLoadDefaultTrend(short _nLoadDefaultTrend) {
		nLoadDefaultTrend = _nLoadDefaultTrend;
	}
	short getnLoadDefaultTrend() const {
		return nLoadDefaultTrend;
	}

	void settsNow(TIMESTAMP _tsNow) {
		tsNow = _tsNow;
	}
	TIMESTAMP gettsNow() const {
		return tsNow;
	}

	void settsLast(TIMESTAMP _tsLast) {
		tsLast = _tsLast;
	}
	TIMESTAMP gettsLast() const {
		return tsLast;
	}

	void setbRtnFlag(BOOL _bRtnFlag) {
		bRtnFlag = _bRtnFlag;
	}
	BOOL getbRtnFlag() const {
		return bRtnFlag;
	}

	void setuiEventChkTbl(int num, UINT _uiEventChkTbl) {
		uiEventChkTbl[num] = _uiEventChkTbl;
	}
	UINT getuiEventChkTbl(int num) {
		return uiEventChkTbl[num];
	}

	void setnModalParentID(short _nModalParentID) {
		nModalParentID = _nModalParentID;
	}
	short getnModalParentID() const {
		return nModalParentID;
	}

	void setinvalidateRect(RECT _invalidateRect) {
		invalidateRect = _invalidateRect;
	}
	RECT getinvalidateRect() const {
		return invalidateRect;
	}
	RECT *getinvalidateRectaddr() {
		return &invalidateRect;
	}
	void *copyinvalidateRectpointer(const RECT *lpRect) {
		return memcpy( &invalidateRect, lpRect, sizeof(RECT));
	}

	void setinvalidateRect2(RECT _invalidateRect2) {
		invalidateRect2 = _invalidateRect2;
	}
	RECT getinvalidateRect2() const {
		return invalidateRect2;
	}
	RECT *getinvalidateRectaddr2() {
		return &invalidateRect2;
	}
	void *copyinvalidateRect2pointer(const RECT *lpRect) {
		return memcpy( &invalidateRect2, lpRect, sizeof(RECT));
	}

	void setinvalidateRectFlag(short _invalidateRectFlag) {
		invalidateRectFlag = _invalidateRectFlag;
	}
	short getinvalidateRectFlag() const {
		return invalidateRectFlag;
	}

	void setPageChangePostedFlag(short _PageChangePostedFlag) {
		PageChangePostedFlag = _PageChangePostedFlag;
	}
	short getPageChangePostedFlag() const {
		return PageChangePostedFlag;
	}

	void setpUserBuf(USER_DATA *_pUserBuf) {
		pUserBuf = _pUserBuf;
	}
	USER_DATA *getpUserBuf() {
		return pUserBuf;
	}
	USER_DATA *getpUserBuf(int num) {
		return &pUserBuf[num];
	}
	void *copyUserBufpointer(int num1, int num2) {
		return memcpy( &pUserBuf[num1], &pUserBuf[num2], sizeof(USER_DATA));
	}
	void *copyUserBufpointer(int num, USER_DATA *user_data) {
		return memcpy( &pUserBuf[num], user_data, sizeof(USER_DATA));
	}
	void *clearpUserBuf() {
		return memset( pUserBuf, 0, MBOX_MAX_CNT * sizeof(USER_DATA));
	}

	void sethWnd4MoveMsgBox(HWND _hWnd4MoveMsgBox) {
		hWnd4MoveMsgBox = _hWnd4MoveMsgBox;
	}
	HWND gethWnd4MoveMsgBox() const {
		return hWnd4MoveMsgBox;
	}

	void setnNowErrorBeep(short _nNowErrorBeep) {
		nNowErrorBeep = _nNowErrorBeep;
	}
	short getnNowErrorBeep() const {
		return nNowErrorBeep;
	}

	void setnNowMsgBox(short _nNowMsgBox) {
		nNowMsgBox = _nNowMsgBox;
	}
	short getnNowMsgBox() const {
		return nNowMsgBox;
	}

	void setnLockMsgExpose(short _nLockMsgExpose) {
		nLockMsgExpose = _nLockMsgExpose;
	}
	short getnLockMsgExpose() const {
		return nLockMsgExpose;
	}

	void setnNoCheckStartInput(short _nNoCheckStartInput) {
		nNoCheckStartInput = _nNoCheckStartInput;
	}
	short getnNoCheckStartInput() const {
		return nNoCheckStartInput;
	}

	void setnNoMoveMsgBox(short _nNoMoveMsgBox) {
		nNoMoveMsgBox = _nNoMoveMsgBox;
	}
	short getnNoMoveMsgBox() const {
		return nNoMoveMsgBox;
	}

	void setwSB_12(WORD _wSB_12) {
		wSB_12 = _wSB_12;
	}
	WORD getwSB_12() const {
		return wSB_12;
	}

	void setwSB_13(WORD _wSB_13) {
		wSB_13 = _wSB_13;
	}
	WORD getwSB_13() const {
		return wSB_13;
	}

	void setwSB_14(WORD _wSB_14) {
		wSB_14 = _wSB_14;
	}
	WORD getwSB_14() const {
		return wSB_14;
	}

	void setnVideoBoard(short _nVideoBoard) {
		nVideoBoard = _nVideoBoard;
	}
	short getnVideoBoard() const {
		return nVideoBoard;
	}

	void setVideoInfo(void *_VideoInfo) {
		VideoInfo = _VideoInfo;
	}
	void *getVideoInfo() const {
		return VideoInfo;
	}
	void *copyVideoInfopointer(VIDEO_CAPT *_VideoInfo) const {
		return memcpy( VideoInfo, _VideoInfo, sizeof(VIDEO_CAPT) );
	}
	void *clearVideoInfo() {
		return memset( VideoInfo, 0x00, sizeof(VIDEO_CAPT) );
	}
	void setnVideoCapture(short _nVideoCapture) {
		nVideoCapture = _nVideoCapture;
	}
	short getnVideoCapture() const {
		return nVideoCapture;
	}

	void setnShiftFlg(short _nShiftFlg) {
		nShiftFlg = _nShiftFlg;
	}
	short getnShiftFlg() const {
		return nShiftFlg;
	}

	void setnSysLangCnt(short _nSysLangCnt) {
		nSysLangCnt = _nSysLangCnt;
	}
	short getnSysLangCnt() const {
		return nSysLangCnt;
	}

	void setnSysLangType(short _nSysLangType) {
		nSysLangType = _nSysLangType;
	}
	short getnSysLangType() const {
		return nSysLangType;
	}
	short *getpnSysLangType() {
		return &nSysLangType;
	}

	void setnWaitMsgbox(short _nWaitMsgbox) {
		nWaitMsgbox = _nWaitMsgbox;
	}
	short getnWaitMsgbox() const {
		return nWaitMsgbox;
	}

	void setnWaitMsgboxuParam(WPARAM _nWaitMsgboxuParam) {
		nWaitMsgboxuParam = _nWaitMsgboxuParam;
	}
	WPARAM getnWaitMsgboxuParam() const {
		return nWaitMsgboxuParam;
	}

	void setnWaitMsgboxlParam(LPARAM _nWaitMsgboxlParam) {
		nWaitMsgboxlParam = _nWaitMsgboxlParam;
	}
	LPARAM getnWaitMsgboxlParam() const {
		return nWaitMsgboxlParam;
	}

	void setnInitMsgbox(short _nInitMsgbox) {
		nInitMsgbox = _nInitMsgbox;
	}
	short getnInitMsgbox() const {
		return nInitMsgbox;
	}

	void setnErrToSysMenu(short _nErrToSysMenu) {
		nErrToSysMenu = _nErrToSysMenu;
	}
	short getnErrToSysMenu() const {
		return nErrToSysMenu;
	}

	void setnSysCaptureSet(short _nSysCaptureSet) {
		nSysCaptureSet = _nSysCaptureSet;
	}
	short getnSysCaptureSet() const {
		return nSysCaptureSet;
	}

	void setnSysCaptureStat(short _nSysCaptureStat) {
		nSysCaptureStat = _nSysCaptureStat;
	}
	short getnSysCaptureStat() const {
		return nSysCaptureStat;
	}

	HWND gethWndEnter() const {
		return hWndEnter;
	}
	void sethWndEnter(HWND _hWndEnter) {
		hWndEnter = _hWndEnter;
	}

	short getnPostOff() const {
		return nPostOff;
	}
	void setnPostOff(short _nPostOff) {
		nPostOff = _nPostOff;
	}

	HWND gethWndVkey() const {
		return hWndVkey;
	}
	void sethWndVkey(HWND _hWndVkey) {
		hWndVkey = _hWndVkey;
	}

	/* NSV5:スクリーンセーバ方法設定／取得 */
	void setfScreenSaverType(int nType) {
		fScreenSaverType = nType;
	}
	int getfScreenSaverType() const {
		return fScreenSaverType;
	}

	/* NSV5:画面サイズ設定／取得 */
	void setcResolution(char cType) {
		cResolution = cType;
	}
	char getcResolution() const {
		return cResolution;
	}

	/* NSV6:処理終了フラグ設定／取得 */
	void setDoneFlag(u_int32 nFlag) {
		done = nFlag;
	}
	u_int32 getDoneFlag() const {
		return done;
	}
	
	void setnExitCode(int nCode) {
		nExitCode = nCode;
	}
	int getnExitCode() const {
		return nExitCode;
	}

	void setnTransBackPage(short nPage) {
		nTransBackPage = nPage;
	}
	short getnTransBackPage() const {
		return nTransBackPage;
	}

	/* NSV6:移動制御関連フラグ設定／取得 */
	void setdrag_win(xw::Window *win) {
		drag_win = win;
	}
	xw::Window* getdrag_win() const {
		return drag_win;
	}
	void setnDragOn(int no) {
		nDragOn = no;
	}
	int getnDragOn() const {
		return nDragOn;
	}
	void setnPopTouchCnt(int nCnt) {
		nPopTouchCnt = nCnt;
	}
	int getnPopTouchCnt() const {
		return nPopTouchCnt;
	}
	void setnCmdTouchCnt(int nCnt) {
		nCmdTouchCnt = nCnt;
	}
	int getnCmdTouchCnt() const {
		return nCmdTouchCnt;
	}
	void setnMenuTouchCnt(int nCnt) {
		nMenuTouchCnt = nCnt;
	}
	int getnMenuTouchCnt() const {
		return nMenuTouchCnt;
	}
	void setnMsgTouchCnt(int nCnt) {
		nMsgTouchCnt = nCnt;
	}
	int getnMsgTouchCnt() const {
		return nMsgTouchCnt;
	}
	void setnSysTouchCnt(int nCnt) {
		nSysTouchCnt = nCnt;
	}
	int getnSysTouchCnt() const {
		return nSysTouchCnt;
	}
	void setnCornerSelectTbl(int num, BOOL f) {
		nCornerSelect[num] = f;
	}
	BOOL getnCornerSelectTbl(int num) {
		return nCornerSelect[num];
	}

	void set_nReqSysMenu(short nFlg) {
		nReqSysMenu = nFlg;
	}
	int get_nReqSysMenu() const {
		return nReqSysMenu;
	}

	void set_hInstanceMtoW(int num, HINSTANCE hInstance) {
		hInstanceMtoW[num] = hInstance;
	}

	HINSTANCE get_hInstanceMtoW(int num) {
		return hInstanceMtoW[num] ;
	}

	void *get_hInstance_DataPoint(HINSTANCE hObject) {
		PEMU_HANDLE	pLom = NULL;
		if ( hObject == NULL ) {return NULL;}
		pLom = (PEMU_HANDLE)hObject;
		if( pLom->type==WEM_HT_FILE || pLom->type==WEM_HT_RC) {
			return pLom->loc.datamod.pmod;
		} else {
			return NULL;
		}
	}
	
	void set_hInstanceWtoM(int num, HINSTANCE hInstance) {
		hInstanceWtoM[num] = hInstance;
	}

	HINSTANCE get_hInstanceWtoM(int num) {
		return hInstanceWtoM[num] ;
	}

	/// 言語リソースのGet,Set
	void setresourceinstance(HINSTANCE instance) {
		hInstanceRC = instance;
	}
	HINSTANCE getresourceinstance() {
		return hInstanceRC;
	}

	/// V8 タグ照合時に、メッセージ表示する/しないを決めるフラグを取得するための関数。
	int getTagCheckMode()
	{
		return tagCheckMessageDisp;
	}
	/// V8 タグ照合時に、メッセージ表示する/しないを決めるフラグを設定するための関数。
	void setTagCheckMode(int mode)
	{
		tagCheckMessageDisp=mode;
	}

	void setBacklightType(bool val) {
		nBacklightType = val;
	}
	bool getBacklightType() const {
		return nBacklightType;
	}
//=================================================
//[NSV3 Porting]
//added for window open handling while multiple potmessages is done
//for window handle	
//=================================================
#ifdef _LINUX	
	void setWinCreateStatus(bool flag)
	{
		bWinCreate = flag;
	}

	bool getWinCreateStatus()
	{
		return bWinCreate;
	}
#endif/*_LINUX*/	
} COMMON_DATA;
typedef COMMON_DATA *	PCOMMON_DATA;

//実装部はFromIO.c
char *FromPathCheck(const char *fname, int mode);

//実装部はFromIO.c
char *MakeFromPath1(const char *fname, int mode);// /fr1 アクセス用のパスを作成する

//実装部はFromIO.c
char *MakeFromPath2(const char *fname, int mode);// /fr2 アクセス用のパスを作成する

char *SearchPrjFile( char *lpPath );

#ifdef _LINUX
#define stricmp strcasecmp
#else
int	stricmp(LPCSTR lpString1, LPCSTR lpString2);
#endif

int CheckSystemDialog( short nmode );

void SystemDialogClose( short nmode );

void SetPopupMenuStatus(HMENU hMenu, 
						short nPopMenuColor, short nPopMenuSize, short nPopMenuBack, short nPopupMenuSeparate );


//ここからダミー関数プロトタイプ宣言　ダミーutl2_win_dummy.cpp
int	swprintf(WCHAR *buffer, const char *format, ...);
WCHAR	*wcscpy(WCHAR *string1, const WCHAR *string2);
WCHAR *wcscat(WCHAR *string1, const WCHAR *string2);
size_t	wcslen(const WCHAR *string);
int	wcsncmp(const WCHAR *string1, const WCHAR *string2,size_t count);
WCHAR *wcsncpy(WCHAR *dest, const WCHAR *source, size_t count);
int	wcscmp(const WCHAR *string1, const WCHAR *string2);
int	swscanf(const WCHAR *buffer, const CHAR *format, void *val);
int	swscanf3(const WCHAR *buffer, const CHAR *format, void *val1, void *val2, void *val3);
int	swscanf6(const WCHAR *buffer, const CHAR *format, void *val1, void *val2, void *val3, void *val4, void *val5, void *val6);
int	_wcsicmp( const WCHAR *string1, const WCHAR *string2 );
void strupr( char *buf );

void strlwr( char *buf );
FILE * _wfopen(const WCHAR *fname, const WCHAR *atr);

///WINEMUV3/DataMod/Datamod.cpp ダミー関数→datamodule_dummy.hですでに宣言されている
//void *LinkData2SBGlobals( int *lpmode );
///WINEMUV3/DataMod/Datamod.cpp ダミー関数→datamodule_dummy.hですでに宣言されている
//void *LinkData2SWGlobals( int *lpmode );
///WINEMUV3/DataMod/Datamod.cpp ダミー関数→datamodule_dummy.hですでに宣言されている
//void UnLinkData2SBGlobals(void);
///WINEMUV3/DataMod/Datamod.cpp ダミー関数→datamodule_dummy.hですでに宣言されている
//void UnLinkData2SWGlobals(void);
///WINEMUV3/DataMod/Datamod.cpp ダミー関数→datamodule_dummy.hですでに宣言されている
//void *LinkData2C200HGlobals( int *lpmode );
///WINEMUV3/DataMod/Datamod.cpp ダミー関数→datamodule_dummy.hですでに宣言されている
//void *LinkData2CmGlobals( int *lpmode );
///WINEMUV3/DataMod/Datamod.cpp ダミー関数
HINSTANCE LoadMultLangResource( int nLangType );
///WINEMUV3/DataMod/Datamod.cpp ダミー関数
void UnLoadMultLangResource( HINSTANCE hInstance );
///WINEMUV3/DataMod/Datamod.cpp ダミー関数→datamodule_dummy.hですでに宣言されている
//void UnLinkData2C200HGlobals(void);
///WINEMUV3/DataMod/Datamod.cpp ダミー関数→datamodule_dummy.hですでに宣言されている
//void UnLinkData2CMRetBufGlobals(void);

///WINEMUV3/DataMod/Datamod.cpp ダミー関数→datamodule_dummy.hですでに宣言されている
//void UnLinkData2CmGlobals(void);
///WINEMUV3/iswdigit.c
typedef unsigned int wint_t;
int	iswdigit(wint_t c);
///WINEMUV3/iswdigit.c
int	iswxdigit(wint_t c);


int	_wtoi(const WCHAR *string);
long	_wtol(const WCHAR *string);
long int _wtoll( const WCHAR *string );
//マルチバイト／ユニコード変換テーブル用データモジュールアンロード　ダミー関数
void UnLoadConvM_to_W( COMMON_DATA *wincmn );

//マルチバイト／ユニコード変換テーブル用データモジュールロード ダミー関数
void LoadConvM_to_W( COMMON_DATA *wincmn, int nLangType );

//メッセージボックス専用ウィンドウプロシジャ処理を行う関数です。
void MessageBoxWndProc(	const WIN_MSG *message, void *user_data);

//ポップアップメニュー専用ウィンドウプロシジャ処理を行う関数です。
void PopupMenuWndProc(const WIN_MSG *message, void *user_data);

//Windowsエミュレート終了処理およびMAUIの終了処理を行う\n
int WinEmuTerm( void );

//モーダルに設定されたポップアップ画面に対して制御を行う関数です \n
int ModalWindowCtrl(HWND hWnd, WIN_MSG_TYPE wtype,LPARAM lParam,LPARAM lParam2);

//タイトルバー付きポップアップ画面の移動およびCLOSE制御を行う関数です \n
int PopupWindowCtrl(HWND hWnd, WIN_MSG_TYPE wtype,LPARAM lParam,LPARAM lParam2);

//  機能     : メッセージパラメータをパイプから読み出す
BOOL	WinEmuReadParam( HWND hWnd, UINT Msg, WPARAM *wpParam, LPARAM *lpParam);

//win commonのデータモジュールをリンクする→datamodule_dummy.hですでに宣言されている
//void *LinkData2Common( int *lpmode );


//pprgGlobalのデータモジュールを作成する→datamodule_dummy.hですでに宣言されている
//void *LinkData2PanelRunGlobal( int *lpmode );

/*
 * [NSV3 Porting]: to remove extra '\r' from buffer getting from GetPrivateProfileString()
 */
void RemoveExtraR(char *sBuf);

//NSV3 Porting : For display of operation log
void replaceRwithN(char *sBuf);

//実装部はLoadLibraryW.c
PEMU_HANDLE CreateNamedHandle(char *pszName, int nType);

LPWSTR lstrcatW(LPWSTR lpString1, LPCWSTR lpString2);

void ChgDateTimeFormat( WORD wVersion );
#define	CNT_DATETIME				55

int	DispMessageFile(HWND hWnd,				/* ����޳�����						*/
					LPCSTR lpFile, 			/* ү���ޕ�������߲���				*/
					UINT uType);				/* ��������							*/

short SerchFile(short nFileNo, short nDrive, char *pExtName, char *pFileName );

#define CHK_ALL_DISP		1		/* すべてのウィンドウ画面表示確認（ベース含む） */
#define CHK_SYSDLG_DISP	2		/* ｼｽﾃﾑ系ﾀﾞｲｱﾛｸﾞ表示確認 */
#define CHK_POPUP_DISP		3		/* ﾎﾟｯﾌﾟｱｯﾌﾟ画面表示確認 */
#define CHK_MSGBOX_DISP	4		/* MSGBOX表示確認 */


#define WINDISP_OFF		0		// 子画面表示ﾌﾗｸﾞOFF
#define WINDISP_ON			1		// 子画面表示ﾌﾗｸﾞON


#define TKEY_WIN_NO		4		// TenKeyｳｨﾝﾄﾞｳ用配列ｾｯﾄ位置
#define MSG_WIN_NO			8		// ﾒｯｾｰｼﾞBOX最大ｳｨﾝﾄﾞｳ配列ｾｯﾄ位置		// 00.9.8 K.Konomi 複数MsgBox対応
//#define POP_MENU_NO		6		// PopUp選択最大ｳｨﾝﾄﾞｳ配列ｾｯﾄ位置		// 00.9.8 K.Konomi 複数MsgBox対応

#define NULLREGION         1

#define FONT_NAME_FINE				"Fine"
#define FONT_NAME_STANDARD			"Standard"
#define FONT_NAME_ROUGHT			"Rough"
#define FONT_NAME_FINE_MODE		2
#define FONT_NAME_STANDARD_MODE	1
#define FONT_NAME_ROUGHT_MODE		0

#define WIN_COLOR_BLACK 	0
#define WIN_TITLE_COLOR	1
#define WIN_COLOR_MGREY 	7
#define WIN_COLOR_DGREY 	8
#define WIN_COLOR_WHITE 	15
#define WIN_BACK_COLOR	 	WIN_COLOR_MGREY

#define	WEM_EXT_MUTEX		".MUT"

// データモジュール用構造体
#define PANEL_RUN_GLOBAL_DATA_NAME 	"PANEL_RUN_GLOBAL"
#define COMMON_DATA_NAME				"WINMGR_COMMON"
#define CM_GLOBALS_DATA_NAME		"CM_GLOBALS"
#define C200H_GLOBALS_DATA_NAME		"C200H_GLOBALS"
#define C200H_RETBUF_DATA_NAME 		"CM_RETBUF"

#define NS_RC_PATH				"/fr0/font"

#define LD_RESOUCE_FILE_NAME	"%s/RC_%01d.gz"	///< ???\?[?X?t?@?C???????p

#define RESOUCE_FILE_NAME 		"RC_%01d.dat"	///< ???\?[?X?t?@?C???????p

#define RESOUCE_FILE_JPN 		"RC_JP.dat"		///<	???{???\?[?X?t?@?C??

#define RESOUCE_FILE_ENG 		"RC_en_us.dat"	///<	?p???\?[?X?t?@?C??

#define	RESOUCE_FILE_CHN 		"RC_China.dat"	///<	???????\?[?X?t?@?C??

// [NSV3 Porting]: 9425
#define LD_M_TO_W_FILE_NAME		"/fr0/font/%s.bin"
#define NS_M_TO_W_ASC_FN		"NS_M_TO_W_ASC"
#define NS_M_TO_W_Latin1_FN		"NS_M_TO_W_Latin1"
#define NS_M_TO_W_FN			"NS_M_TO_W"
#define NS_W_TO_M_FN 			"NS_W_TO_M"
#define NS_W_TO_M_Latin1_FN 	"NS_W_TO_M_Latin1"

#define NS_M_TO_W_CH_FN 		"NS_M_TO_W_CH"
#define NS_W_TO_M_CH_FN 		"NS_W_TO_M_CH"
#define NS_W_TO_M_CH_Latin1_FN "NS_W_TO_M_CH_Latin1"

#define NS_M_TO_W_TW_FN 		"NS_M_TO_W_TW"
#define NS_W_TO_M_TW_FN 		"NS_W_TO_M_TW"

//====================================================
// [NSV3 Porting] planio 383: special char search in string
// added function prototype for space character search
//====================================================

#ifdef _LINUX
bool wcs_spclchrsearch(short *);
bool wcs_spacesearch(short *);  
#endif

#endif //__UTL2_WIN_H___
