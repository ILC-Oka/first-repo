// ============================================================================
// @(h) main.cpp 		Ver 8.00 ( 2008.06.18 OMRON-HMI )
// @(h) main.cpp 		Ver 7.00 ( 2007.09.17 ILC )
// @(h) main.cpp 		Ver 6.00 ( 2004.07.07 ILC )
// @(h) main.cpp 		Ver 5.00 ( 2003.10.22 ILC )
// @(h) main.cpp 		Ver 4.00 ( 2003.03.31 ILC )
// @(h) main.cpp 		Ver 3.00 ( 2002.11.18 ILC )
// @(h) main.cpp 		Ver 2.00 ( 2001.08.01 ILC )
// @(h) main.cpp 		Ver 1.02 ( 2001.03.27 ILC )
// @(h) main.cpp 		

//	
// @(s) INTAPANEL メイン関数とフレームウィンドウ作成
//	

// 修正履歴: 01/02/21 APT RUN V1.01対応(BCD小数点対応)
// 修正履歴: 01/03/27 APT RUN V1.02対応
// 修正履歴: 01/03/29 APT RUN V1.10対応
// 修正履歴: 01/03/29 APT RUN V1.10対応
// 修正履歴: 01/08/01 APT RUN V2.00対応(ﾎﾟｯﾌﾟｱｯﾌﾟ属性変更)
// 修正履歴: 01/10/05 APT RUN V1.21対応(ソニー不具合対応)
// 修正履歴: 01/11/06 APT RUN V1.30(品質改善版)
// 修正履歴: 02/05/20 APT RUN V2.03(ビットマップ処理変更版)
// 修正履歴: 02/06/10 APT RUN V2.04(ソニー、ヤナギヤ不具合対応)
// 修正履歴: 02/06/26 APT RUN V2.10(MN通信接続汎用化不具合対応)
// 修正履歴: 02/08/21 APT RUN V2.11(APT02-032不具合対応)
// 修正履歴: 02/08/31 APT RUN V2.12(ｻｸﾗｲｸﾞﾗﾌｨｯｸﾗﾍﾞﾙ不具合対応)
// 修正履歴: 02/09/04 APT RUN V2.13(ｻｸﾗｲｸﾞﾗﾌｨｯｸﾏｸﾛ不具合対応)
// 修正履歴: 02/09/05 APT RUN V3.00(α版)
// 修正履歴: 02/11/07 V2.14～V2.23までの修正を反映済み
// 修正履歴: 02/11/08 APT RUN V3.00(α2'版)
// 修正履歴: 02/11/18 V2.24反映済み

// �C������: 02/11/07 V2.14�`V2.23�܂ł̏C���𔽉f�ς�
// �C������: 02/11/08 APT RUN V3.00(��2'��)
// �C������: 02/11/18 V2.24���f�ς�
// �C������: 02/11/28 ڸ�گ���ýĂ̕s����C��
// �C������: 02/12/06 PT�������͈́A�}�N�����g���C�����ύX
// �C������: 03/03/31 APT RUN V4.00
// �C������: 03/10/22 APT RUN V5.00
// �C������: 04/07/07 APT RUN V6.00
#include "runv3commoninclude.h"
#include <unistd.h>
#include "t_buzzer.h"			/* ブザーAPI追加       2001.05.14 T.Shimizu */

#include "AptComDef.h"
#include "page_list_utilities.h"
#include "RCDLLH.h"
#include "apt2api.h"
#if DEBUGMASK & DEBUG0
#include <memory.h>
#ifndef NB_V1 //デバック用
#include <types.h>
#endif
#endif /* DEBUGMASK & DEBUG0 */

#ifdef DMALLOC
#include "dmalloc.h"
#endif

////////////////////////////////////////////////////////////////////////////////////////////////////
#ifdef _CURSOR_ON
void CreateCursor(HWND hWnd);
void ShowCursor(HWND hWnd, BOOLEAN fact);
#endif//_CURSOR_ON

typedef int(__stdcall *STOPCORERUN)(short,PPANEL_RUN_GLOBAL);

extern VOID GetSystemRegisterOM(SHORT nno, PPANEL_RUN_GLOBAL pprgGlobal,  WNDCLASSW *wc);
extern void FrameWndProc(const WIN_MSG *message, void *user_data);

//NSv3 :[NSV3 Porting]
//Added for Two touch point detection
#ifdef _LINUX
extern int NSV3_TOUCH_PIC;
extern void OpenTouchDriver();
extern bool SysMenuStartTwoPntTouch(PPANEL_RUN_GLOBAL pprgGlobal);
#endif

////////////////////////////////////////////////////////////////////////////////////////////////////
PPANEL_RUN_GLOBAL pprgGlobalData;		//	アプリケーション共通外部変数
extern COMMON_DATA 		*wincmn;			// OS-9専用共通データモジュール
extern HWND hFrameWnd;		// 00.9.26 K.Konomi Frame windowのhandleを記憶するため

//====================================================
// [NSV3 Porting] <reason for porting>
//====================================================
#ifdef _LINUX
extern bool bTouchCheck;		//extern variable to get mouse move touch check
extern int iTwoTouch[2][2];		//holds touchID and corner number while two touch on corners
#endif/*_LINUX*/

#ifdef _CHK_MEM
#include <memory.h>
#include <types.h>
int get_free_mem( void );
int get_free_mem_all( char *memo )
{
#ifndef _LINUX
	int main_mem=get_free_mem( );
	void *start,*buffer;
	u_int32 size_a,min_alloc,num_segs,tot_mem,free_mem;	size_a = 0;
	_os_get_blkmap(start,buffer,size_a,&min_alloc,&num_segs,&tot_mem,&free_mem);
	printf("***** %s memory MAIN_free_size[%d(,%d, K)] VRAM_free_size[%d(,%d,K)] *****\n", memo,main_mem,main_mem/1024,(free_mem-main_mem),(free_mem-main_mem)/1024);
	return ( (int) free_mem );
#else// NB_V1 //暫定 ：6.6のツールチェイン対応 戻り値があるのにreturnしていない
	return 0;
#endif
}
#endif

/***************************************************************************

		BOOL InitApplication (HINSTANCE hInstance)

****************************************************************************/
static BOOL InitApplication (PPANEL_RUN_GLOBAL pprgGlobal)
{
    WNDCLASS wc;
	BOOL f;

	ASSERT(pprgGlobal != NULL);
	//	フレームウィンドウのレジスタクラス作成
    wc.style = CS_DBLCLKS ;
    wc.lpfnWndProc = (WNDPROC) FrameWndProc;
    wc.cbClsExtra = 0;
    wc.cbWndExtra = 0;
    wc.hInstance = pprgGlobal->getpanelinstance();

    wc.lpszMenuName = NULL;
    wc.lpszClassName = pprgGlobal->getapplicationname();
	
	f = (RegisterClass(&wc));
	if ( f == FALSE )
		return (f);

	//	子ウィンドウクライアントのレジスタクラス作成
    wc.style = CS_HREDRAW | CS_VREDRAW | CS_DBLCLKS;
    wc.lpfnWndProc = (WNDPROC) PNLChildWndProc;
    wc.cbClsExtra = 0;
    wc.cbWndExtra = 0;
    wc.hInstance = pprgGlobal->getpanelinstance();
    wc.hIcon = NULL;
    wc.hbrBackground = (HBRUSH) NULL;
    wc.lpszMenuName = NULL;
    wc.lpszClassName = pprgGlobal->getchildname();
	
	f = (RegisterClass(&wc));
	int i;
	for(i = 1; i < pprgGlobal->getmaxopen(); i++){
	    wc.lpszClassName = pprgGlobal->getpopupchildname(i - 1);
		f = (RegisterClass(&wc));
	}

// 00/07/29 add by Naka (S) :ｼｽﾃﾑﾀﾞｲｱﾛｸﾞ画面定義
#ifdef _LINUX
	for(i = pprgGlobal->getmaxopen(); i < MAX_CHILD; i++){
		GetSystemRegisterOM(i, pprgGlobal, &wc);
		f = (RegisterClass(&wc));
	}
#endif /* _LINUX*/
// 00/07/29 add by Naka (E)

    return f;
}
/*****************************************************************************

		BOOL fProj
		InitInstance(HINSTANCE hInstance, int nCmdShow)

  ***************************************************************************/

static BOOL InitInstance(PPANEL_RUN_GLOBAL pprgGlobal, int nCmdShow)
{
	HWND hWnd;
	RECT rc;
	/// [NSV800] include競合回避
	short InitCom(PPANEL_RUN_GLOBAL pprgGlobal);


#ifdef _CHK_MEM	/* memoryの空き容量を算出 */
	get_free_mem_all( "Main InitCom(S)");
#endif
#ifdef _LINUX
	InitCom(pprgGlobal);
#endif _LINUX
	
#ifdef _CHK_MEM	/* memoryの空き容量を算出 */
	get_free_mem_all( "Main InitCom(E)");
#endif
	ASSERT(pprgGlobal != NULL);
	//	デスクトップサイズを取得
    pprgGlobal->setdesktopwidth(320);
    pprgGlobal->setdesktopheight(200);
	TRACE0(("DiskTop size w=%d,h=%d\n",
			pprgGlobal->getdesktopwidth(), pprgGlobal->getdesktopheight()));

#ifndef _LINUX
#ifndef _WIN32_WCE
	//	メニューをロードする
	if ( pprgGlobal->getdebugmode() == 1 )
		pprgGlobal->setmenuwindow(LoadMenu(pprgGlobal->getresourceinstance(),
										   MAKEINTRESOURCE(IDR_MENU2)));
	else
		pprgGlobal->setmenuwindow(LoadMenu(pprgGlobal->getresourceinstance(),
										   MAKEINTRESOURCE(IDR_MENU1)));
#endif
#endif	// !LINUX
#ifdef _CHK_MEM	/* memoryの空き容量を算出 */
	get_free_mem_all( "Main CreateWindow(S)");
#endif
	
#ifdef _WIN32_WCE
	hWnd = CreateWindow(pprgGlobal->getapplicationname(), pprgGlobal->getframetitle(),
                         WS_VISIBLE | WS_CAPTION | WS_SYSMENU | WS_CLIPCHILDREN,
	                     0,0,CW_USEDEFAULT,CW_USEDEFAULT,
	                     NULL, NULL, pprgGlobal->getpanelinstance(),
						 NULL);
#else
	SetImageCache(5*1024*1024);  //[NSV3 Porting] : setting cache of 5MB for imblib to image draw
	hWnd = CreateWindow(pprgGlobal->getapplicationname(), pprgGlobal->getframetitle(),
                         WS_VISIBLE | WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN,
	                     0,0,CW_USEDEFAULT,CW_USEDEFAULT,
	                     NULL, pprgGlobal->getmenuwindow(), pprgGlobal->getpanelinstance(),
						 NULL);
#endif
	
#ifdef _CHK_MEM	/* memoryの空き容量を算出 */
	get_free_mem_all( "Main CreateWindow(E)");
#endif
    if (hWnd == 0)   					// フレームウィンドウハンドル
		return (FALSE);
#ifdef _UNICODE
	if (IsWindow(hWnd) != TRUE)			//	正しいウィンドウハンドルか？
	    return (FALSE);
#endif
	
	TRACE0(("ROOT CreateWindows OK root id=0x%x(0x%x) !!!\n",
			hWnd->root, hWnd->now_win()));

	pprgGlobal->setframewindow(hWnd);		//	フレームWindowハンドル
	hFrameWnd = hWnd;					// 00.9.26 K.Konomi Frame windowのhandleを記憶する

    // Get the client area size, which is used to paint bisecting lines,
    // and determine the quadrant in which the user tapped the screen.
    GetClientRect(hWnd, &rc);
    pprgGlobal->setclientframewidth(rc.right);
    pprgGlobal->setclientframeheight(rc.bottom);
    ShowWindow(hWnd, SW_SHOW);
    UpdateWindow(hWnd);

#ifdef _CURSOR_ON
	CreateCursor(hWnd);
	ShowCursor(hWnd, TRUE);
#endif//_CURSOR_ON


    return(TRUE);                  // Window handle hWnd is valid.

}

/***************************************************************************

		int WINAPI WinMain (HINSTANCE hInstance, HINSTANCE hPrevInstance,
						   	 LPWSTR lpCmdLine ,UINT nCmdShow)

  **************************************************************************/
/**
 * RUNメイン処理関数です。\n
 * @param int argc \n
 *         I: ランへの引数の数(現在使用していない)
 * @param char *argv[] \n
 *         I:ランへの引数(現在使用していない)
 * @return int  0:正常終了/-1:起動失敗/-2:終了失敗
 * @see none
 * @note 2003.10.23 ラン終了処理組込みを行う
 * @todo 1 2004.09.01 [NSV6.2]MakeDataModでﾃﾞｰﾀﾓｼﾞｭｰﾙの作成に失敗していればｴﾗｰにする
 * @todo 2 2005.03.11 [NSV6.4]折れ線グラフグループ情報管理モジュールのロード
 * @todo 3 2006.06.19 [NSV7.0]リソースのデータモジュール化
 * @todo 4 2008.01.29 [NSV700M]外部ﾓｼﾞｭｰﾙ起動後にCFを差し込むと、RUNに戻るときにﾛｯｸする件に対応
*/
#ifdef MEMORY_DEBUG
#define verboseflag	flag.verbose
#define warnflag	flag.warn

#define malloc_called	called.malloc
#define calloc_called	called.calloc
#define realloc_called	called.realloc
#define free_called	called.free

#define malloc_success	success.malloc
#define calloc_success	success.calloc
#define realloc_success	success.realloc

#define paddingchar	padding.padchar
#define mallocpadding	padding.malloc
#define reallocpadding	padding.realloc
#define freepadding	padding.free

#define rc		nullreturn.randomcount
#define mallocrand	nullreturn.malloc
#define callocrand	nullreturn.calloc
#define reallocrand	nullreturn.realloc
#endif
int main(int argc, char *argv[])
{
#ifdef _DEBUG //NB_V1 デバック用
	usleep(3000 * 1000);
#endif
	xw::init(&argc, &argv);
#ifdef DMALLOC
	atexit( dmalloc_shutdown );
#endif
#ifdef _CHK_MEM	/* memoryの空き容量を算出 */
	get_free_mem_all( "Main Start");
#endif

#ifdef MEMORY_DEBUG
	MEMORY_INIT();
	setvbuf(stdout, NULL, _IONBF, 0);
	mem_config.verboseflag = (0);
//	mem_config.verboseflag = (0 | MALLOCCALLED | CALLOCCALLED | FREECALLED);
	printf("warn = %d, verbose = %d\n\n",
	       mem_config.warnflag, mem_config.verboseflag);
#endif

	PPANEL_RUN_GLOBAL pprgGlobal;		//	アプリケーション共通外部変数
	HINSTANCE hInstance;
    int nCmdShow=0;

    MSG msg;
	HINSTANCE hInstanceRC = 0;
	HINSTANCE hInstanceMacro = 0;
	HINSTANCE hInstanceAlarm = 0;
	HINSTANCE hInstanceTrend = 0;
	HINSTANCE hInstanceDBlock = 0;
	HINSTANCE hInstanceLGraph = 0;
	HINSTANCE hInstanceOpeLog = 0;
	HINSTANCE hInstanceNexTS = 0;

	int nExitCode=0;

	//@@@@@@@@@@@@@@@@@@@ DEBUG ストリームバッファに指定
	setbuf(stdout, 0);

#ifdef _CHK_MEM	/* memoryの空き容量を算出 */
	get_free_mem_all( "Main LinkData2PanelRunGlobal(S)");
#endif
	/*todo 4. 2008.01.29 [NSV700M]外部ﾓｼﾞｭｰﾙ起動後にCFを差し込むと、RUNに戻るときにﾛｯｸする件に対応*/
	DIR *p_dir = opendir("/h0");
	if (p_dir == NULL) {
		;	/*nop*/
	}
	else {
		closedir(p_dir);
	}
	/*
	 *	OS-9版では、prgGlobalをデータモジュールに展開しておきます。
	 */
	int mode;
	/* 00.12.14 mod by Nakata : 既存関数を使用するように修正
    /// 共有メモリー（データモジュール）とリンクする
    /// 最初にデータモジュールを作成する
    */
	wincmn = (COMMON_DATA *)LinkData2Common( &mode );
	if(wincmn ==NULL) {
		return(-1);
	}
	memset(wincmn, 0x00, sizeof(COMMON_DATA));

	pprgGlobalData = (PPANEL_RUN_GLOBAL)LinkData2PanelRunGlobal( &mode );
	if(pprgGlobalData ==NULL) {
		return(-1);
	}
	pprgGlobal = pprgGlobalData;

	/* PANEL_RUN_GLOBAL共通変数を0でクリア	2000.10.5 s.nakamura		*/
	memset(pprgGlobal, 0, sizeof(PANEL_RUN_GLOBAL));
	/// todo 1. [NSV6.2]RUNでPANEL_RUN_GLOBALを作成してしまった場合は、ｴﾗｰとする
	if( mode==0 ) {
		pprgGlobal->setonerrorend(1);		// 通信ｴﾗｰ終了ﾌﾗｸﾞをONする
		pprgGlobal->setsystemquit(1);		// 終了用ｴﾗｰﾌﾗｸﾞをONする
	}

	/// [NSV670] ﾏﾙﾁﾊﾞｲﾄﾕﾆｺｰﾄﾞ変換用ﾃﾞｰﾀをﾛｰﾄﾞする（日英用をﾛｰﾄﾞ）
	LoadConvM_to_W( wincmn, 0 ) ;

#ifdef _CHK_MEM	/* memoryの空き容量を算出 */
	get_free_mem_all( "Main ForOmronRunInitWait(S)");
#endif
	/*
	 *	システム待機処理
	 */
   	ForOmronRunInitWait (pprgGlobal);
	/// [NSV670] リソースのデータモジュール化 m.sato
	/// ※まず、英語リソースとデフォルト言語のセット
	pprgGlobal->setresourceinstance( LoadMultLangResource( LANG_ENG ) );
#ifndef _LINUX
	if( !pprgGlobal->getresourceinstance() ){
		return -1;
	}
#endif //_LINUX

	wincmn->setresourceinstance( pprgGlobal->getresourceinstance() );
	wincmn->setnSysLangType(LANG_ENG);		/// 英語ｼｽﾃﾑ言語にしておく
	hInstanceRC = pprgGlobal->getresourceinstance();

	//	0でない初期値をセット
	pprgGlobal->setdefaultwindowstyle(0xffff);		//	デフォルトのウィンドウスタイル
	pprgGlobal->setextenddefaultwindowstyle(0xffff);	//	デフォルトの拡張スタイル
	pprgGlobal->setretryvsmem(VSMEM_RETRY);	//	共有メモリリトライ
	pprgGlobal->settitle(1);
	pprgGlobal->setmenu(1);
	pprgGlobal->setmaxopen(MAX_POPUP_CNT + 1);	// 00.10.16 K.Konomi 3をdefine

	//	トレースウィンドウ
	pprgGlobal->setbufferlines(PNL_DEBUG_LINES);
	pprgGlobal->setdebuggetdllinfo(1);
	pprgGlobal->setdebuggetpartsinfo(1);
	pprgGlobal->setdebuginit(1);
	pprgGlobal->setdebugquit(1);
	pprgGlobal->setdebugrefresh(1);
	pprgGlobal->setdebugonevent(1);
	pprgGlobal->setdebugoffevent(1);
	pprgGlobal->setdebugflickeron(1);
	pprgGlobal->setdebugflickeroff(1);
	pprgGlobal->setdebugconfirm(1);
	pprgGlobal->setdebuglistbar(1);
	pprgGlobal->setdebugnextcell(1);
	pprgGlobal->setdebugtimer(1);
	pprgGlobal->setdebugpostquery(1);
	pprgGlobal->setdebugmode(0);
	pprgGlobal->setdebugstop(1);

	//	デバッグ用構造体サイズ出力
	// NOP

	//	インスタンスをグローバルデータへセット
	pprgGlobal->setpanelinstance(hInstance);

	//	描画DLLのインスタンスを取得
	// NOP

	//	起動時引き数
	pprgGlobal->setcommandline(NULL);

	//	コマンドラインの解析
	if ( argc > 1 ) {
		PNLCommandLine(pprgGlobal, pprgGlobal->getcommandline());
	}

	//	OEMモードを取得する
	pprgGlobal->setoemmode(OEM_MODE_NSD);			//	00.12.20 0->7:NS-Dに

	//[NSV820] パスワードキーボード改善
	pprgGlobal->setnPageNum_PWD_POP( SYS_KEY_FULL_PASSWORD );

	//	アプリケーション名とタイトルをロード
	if ( pprgGlobal->getapplicationname()[0] == '\0' )	{		//	起動時に指定可能
		LoadString(hInstanceRC, IDS_APPNAME, pprgGlobal->getapplicationname(),
				   pprgGlobal->getapplicationnamelength());
	}
	_tcscpy(pprgGlobal->getframetitle(), pprgGlobal->getapplicationname());
	LoadString(hInstanceRC, IDS_CHILDNAME, pprgGlobal->getchildname(),
		       pprgGlobal->getchildnamelength());
	int i;
	_TCHAR szBuf[(APP_NAME_LEN+1)*2],szWk[10];
	for(i = 1; i < pprgGlobal->getmaxopen(); i++){		// popup window用 window nameをセット
		_tcscpy(szBuf,pprgGlobal->getchildname());
		_stprintf(szWk,(const char*)("%d"),i);
		_tcscat(szBuf,szWk);
		_tcscpy(pprgGlobal->getpopupchildname(i - 1), szBuf);
	}

	// Macro DLLをロード
	hInstanceMacro = (HINSTANCE)1;
	pprgGlobal->setmacroinstance(hInstanceMacro);
	if(hInstanceMacro){
		//	Macro実行関数エントリポイントを取得する
		pprgGlobal->setmacrorun((MACRORUNPROC)RunMacro);
	} else {
		pprgGlobal->setmacrorun(NULL);
	}

	// Alarm DLLをロード
	hInstanceAlarm = (HINSTANCE)1;
	pprgGlobal->setalarminstance(hInstanceAlarm);
	if(hInstanceAlarm){
		//	Alarm実行関数エントリポイントを取得する
		pprgGlobal->setalarmcall(
			(ALARMINITPROC)AlmInit,
			(ALARMQUITPROC)AlmQuit,
			(ALARMCHECKPROC)AlmCheck,
			(ALARMSAVEPROC)AlmSave,
			(ALARMSETPROC)AlmSetAddress,
			(ALARMMSGPROC)AlmGetMessage,
			(ALARMCLEARPROC)AlmClear);
	} else {
		pprgGlobal->setalarmcall(
			NULL, NULL, NULL, NULL, NULL, NULL, NULL);
	}

	// Trend DLLをロード
	hInstanceTrend = (HINSTANCE)1;
	pprgGlobal->settrendinstance(hInstanceTrend);
	if(hInstanceTrend){
		//	Trend実行関数エントリポイントを取得する
		pprgGlobal->settrendcall(
			(TRENDINITPROC)TrendInit,
			(TRENDQUITPROC)TrendQuit,
			(TRENDCHECKPROC)TrendCheck,
			(TRENDSETPROC)TrendSetAddress,
			(TRENDACCESSPROC)TrendDataAccess);
	} else {
			pprgGlobal->settrendcall(
				NULL, NULL, NULL, NULL, NULL);
	}

	// Opelog DLLをロード
	hInstanceOpeLog = (HINSTANCE)1;
	pprgGlobal->setopeloginstance(hInstanceOpeLog);
	if(hInstanceOpeLog){
		//	Trend実行関数エントリポイントを取得する
		pprgGlobal->setopelogcall(
			(OPELOGINITPROC)OpelogInitForRun,
			(OPELOGCHECKPROC)OpelogCheckForRun,
			(OPELOGSETPROC)OpelogSetAddressForRun,
			(OPELOGQUITPROC)OpelogQuitForRun );
	} else {
			pprgGlobal->setopelogcall(
				NULL, NULL, NULL, NULL);
	}

	hInstanceNexTS = (HINSTANCE)1;
	pprgGlobal->setnextsinstance(hInstanceNexTS);
	if( hInstanceNexTS ){
		pprgGlobal->setnextscall(
			( NEXTSINITPROC )NexTSInitForRun,
			( NEXTSCHECKPROC )NexTSCheckForRun,
			( NEXTSSETPROC )NexTSSetAddressForRun,
			( NEXTSQUITPROC )NexTSQuitForRun );
	} else {
			pprgGlobal->setnextscall( NULL, NULL, NULL, NULL );
	}

	// Data block DLLをロード
	hInstanceDBlock = (HINSTANCE)1;
	pprgGlobal->setdblockinstance(hInstanceDBlock);
	if(hInstanceDBlock){
		//	Trend実行関数エントリポイントを取得する
		pprgGlobal->setdblockcall(
			(DBLOCKINITPROC)DBlockInit,
			(DBLOCKQUITPROC)DBlockQuit,
			(DBLOCKCHECKPROC)DBlockCheck,
			(DBLOCKSETPROC)DBlockSetAddress,
			(DBLOCKACCESSPROC)DBlockAccess);
	} else {
		pprgGlobal->setdblockcall(
			NULL, NULL, NULL, NULL, NULL);
	}

	/// 折れ線グラフDLLロード
	hInstanceLGraph = ( HINSTANCE )1;
	pprgGlobal->setlgraphinstance( hInstanceLGraph );
	if( hInstanceLGraph ){
		//	折れ線グラフグループ関連関数エントリポイントを取得する
		pprgGlobal->setlgraphcmd( ( LGRAPHCMDPROC )LGraphCmd );
	} else {
		pprgGlobal->setlgraphcmd( NULL );
	}

	TRACE0(("InitApplication start!!\n"));

#ifdef _CHK_MEM	/* memoryの空き容量を算出 */
	get_free_mem_all( "Main InitApplication(S)");
#endif
	if (InitApplication(pprgGlobal) == FALSE)
	{
		if ( hInstanceRC != 0 )
			FreeLibrary(hInstanceRC);
		hInstanceRC = 0;
		return(-1);
	}


#ifdef _CHK_MEM	/* memoryの空き容量を算出 */
	get_free_mem_all( "Main InitInstance(S)");
#endif
	TRACE0(("InitInstance start!!\n"));
	//	ウィンドウ作成
    if (InitInstance(pprgGlobal, nCmdShow) == FALSE)
	{
		return(-1);
	}
#ifdef _CHK_MEM	/* memoryの空き容量を算出 */
	get_free_mem_all( "Main GetMessage (S)");
#endif
//=================================================
//NSv3 :[NSV3 Porting]
//=================================================
#ifdef _LINUX
	OpenTouchDriver();
	if(getResolution() == 'V')
		NSV3_TOUCH_PIC = 20;
	else
		NSV3_TOUCH_PIC = 16;
#endif
//====================================================
// [NSV3 Porting] making bTouchCheck false during starting 
//====================================================
#ifdef _LINUX
	bTouchCheck = false;
#endif/*_LINUX*/	
//====================================================
// [NSV3 Porting] clearing the Two touch array
//====================================================
#ifdef _LINUX
	memset(iTwoTouch,0,sizeof(iTwoTouch));
#endif/*_LINUX*/
	TRACE0(("GetMessage start!!\n"));
	//	メッセージループ
	bool first = true;
    while (GetMessage(&msg, NULL, 0, 0) == TRUE)
	{
    	if (first){
    		//sleep(1);
    		first = false;
    	}
		DispatchMessage(&msg);
    }

	/************************************************************************/
	/* 終了処理														  		*/
	/************************************************************************/
	/// [NSV670] ﾏﾙﾁﾊﾞｲﾄ／ﾕﾆｺｰﾄﾞ変換用ﾊﾝﾄﾞﾙ開放
	UnLoadConvM_to_W( wincmn ) ;
	if ( pprgGlobal->getresourceinstance() != 0 ) {
		UnLoadMultLangResource( pprgGlobal->getresourceinstance() );
	}
	hInstanceRC = 0;

#ifndef _LINUX
	if(hInstanceMacro)
		FreeLibrary(hInstanceMacro);
	if(hInstanceAlarm)
		FreeLibrary(hInstanceAlarm);
	if(hInstanceTrend)
		FreeLibrary(hInstanceTrend);
	if(hInstanceDBlock)
		FreeLibrary(hInstanceDBlock);
	if(hInstanceLGraph)
		FreeLibrary(hInstanceLGraph);
	if(hInstanceOpeLog)
		FreeLibrary(hInstanceOpeLog);
#endif
//printf("RunTerm \n");

	// 2003.10.24 NSV6:ラン終了処理を行い、その結果を返す。
	nExitCode=RunTerm();

#ifdef MEMORY_DEBUG
	printf("statistic:\n"
	       "\tcalled:\n"
	       "\t\tmalloc  = %d\n"
	       "\t\tcalloc  = %d\n"
	       "\t\trealloc = %d\n"
	       "\t\tfree    = %d\n"
	       "\tsuccess:\n"
	       "\t\tmalloc  = %d\n"
	       "\t\tcalloc  = %d\n"
	       "\t\trealloc = %d\n",
	       mem_config.malloc_called,
	       mem_config.calloc_called,
	       mem_config.realloc_called,
	       mem_config.free_called,
	       mem_config.malloc_success,
	       mem_config.calloc_success,
	       mem_config.realloc_success);

//	printf("\n\nno_free=%d\n",mem_config.malloc_called+mem_config.calloc_called-mem_config.free_called);

#endif

#ifdef _CHK_MEM	/* memoryの空き容量を算出 */
	get_free_mem_all( "Main End");
#endif

	/* NSV625:ランチャー用のイベントをセットする */
	PNLLauncherEvent( pprgGlobal->get_nEventEndNo() );
//printf("[%d]main PNLLauncherEvent nExitCode=%d\n",__LINE__,nExitCode);

	return (nExitCode);

}
