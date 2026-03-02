// @(h) DialogBoxParam.c        ver 1.0 ( '00.08.19 S.Nakata )

// @(s)
//    	Intacore for OS-9対応 Window-NT エミュレート関数群
//		本関数は、Intacore for OS-9対応 Window-NT エミュレート関数に関する
//      関数群を集めたものである。
//
//      KIMURA 2000/09/04 パスワードデータのTRアドレスがおかしい
/*KIMURA 2000/09/29 パスワードエラー時にクリアしていない*/
//
//===========================================================================
// Intacore for OS-9
// Windows-NT emulate function module.
// Auther: K. Hara (Aug.12.'99)
//===========================================================================
// DialogBoxParam 
//	The function creates a modal dialog box from a dialog box template 
//	resource. Before displaying the dialog box, the function passes an 
//	application-defined value to the dialog box procedure as the lParam 
//	parameter of the WM_INITDIALOG message. An application can use this value 
//	to initialize dialog box controls. 
//===========================================================================
#include "runv3commoninclude.h"
#include "RCDLLH.h"
#ifdef DMALLOC
#include "dmalloc.h"
#endif

extern COMMON_DATA 		*wincmn;			// OS-9専用共通データモジュール
#define TR_DATE_ADR	900
#define TR_DATE_NUM	10
#define TR_PASS_ADR	910
#define TR_PASS_NUM	16
#define SYS_BIG_DATETIME_WIDTH	268		// 大きい時計・日付設定の幅
#define SYS_BIG_DATETIME_HIGHT  252		// 大きい時計・日付設定の高さ
#define SYS_DATETIME_WIDTH	236			// 小さい時計・日付設定の幅
#define SYS_DATETIME_HIGHT  220			// 小さい時計・日付設定の高さ
#define SYS_PASSWORD_WIDTH	220
#define SYS_PASSWORD_HIGHT  120

#define SWAPWORD(a)		((a>>8)&0xff)|((a<<8)&0xff00)
extern bool getTimeOutCheck( void );
extern int Chk1CycleFlags(void);

//
//  機能     : ダイアログ表示位置
//  
//  機能説明 : ダイアログ表示位置を決める
//  
//  備考     :
//  
static void WINAPI SetDlgPos(SHORT nDlgNo, RECT *prTg)
{
	RECT rScreen;
	int iScreenX, iScreenY;
	int x, y;
	int ye;
	RECT rTarget;
	RECT rDialog;

	ASSERT(prTg != NULL);

	//	隠したくない位置が指定されているか？
	if ( prTg->left == prTg->right &&
			prTg->top == prTg->bottom )
		return;

	//	画面の大きさ
	rScreen.left = 0;
	rScreen.top = 0;
	rScreen.right = GetSystemMetrics(SM_CXSCREEN);
	rScreen.bottom = GetSystemMetrics(SM_CYSCREEN);

	//	ダイアログの大きさ
	if(nDlgNo >= SYS_DATETIME_PAGE ) {		// 00.10.12 K.Konomi 大きいダイアログサポート
		rDialog.left=0;
		rDialog.top=0;
		if(nDlgNo == SYS_DATETIME_PAGE || nDlgNo == SYS_DATETIME_PAGE+2){	// 普通の大きさ
			rDialog.right=SYS_DATETIME_WIDTH;
			rDialog.bottom=SYS_DATETIME_HIGHT+GetSystemMetrics(SM_CYMINIMIZED);
		} else {	// 大きいdialog
			rDialog.right=SYS_BIG_DATETIME_WIDTH;
			rDialog.bottom=SYS_BIG_DATETIME_HIGHT+GetSystemMetrics(SM_CYMINIMIZED);
		}
	} else {
		rDialog.left=0;
		rDialog.top=0;
		rDialog.right=SYS_PASSWORD_WIDTH;
		rDialog.bottom=SYS_PASSWORD_HIGHT+GetSystemMetrics(SM_CYMINIMIZED);
	}

	x = rDialog.right - rDialog.left;
	y = rDialog.bottom - rDialog.top;
	iScreenX = rScreen.right;
	iScreenY = rScreen.bottom;

	rTarget = *prTg;

	//	まず下に表示可能か？
	if ( rTarget.bottom + y < iScreenY )
	{
		//	OK
		rDialog.top    = rTarget.bottom;
		rDialog.bottom = rDialog.top + y;
		//	ターゲットの左にそろえられるか？
		if ( rTarget.left + x < iScreenX )
		{
			//	OK
			rDialog.left  = rTarget.left;
			rDialog.right = rDialog.left + x;
			goto move;
		}
		else
		{
			//	右端をウィンドウの右端にそろえる
			rDialog.right = iScreenX;
			rDialog.left  = rDialog.right - x;
			goto move;
		}
	}

	//	下に入らないので上を確認
	if ( rTarget.top - y >= 0 )
	{
		//	OK
		rDialog.bottom = rTarget.top;
		rDialog.top    = rDialog.bottom - y;
		//	ターゲットの左にそろえられるか？
		if ( rTarget.left + x < iScreenX )
		{
			//	OK
			rDialog.left  = rTarget.left;
			rDialog.right = rDialog.left + x;
			goto move;
		}
		else
		{
			//	右端をウィンドウの右端にそろえる
			rDialog.right = iScreenX;
			rDialog.left  = rDialog.right - x;
			goto move;
		}
	}

	//	上に入らないので右を確認
	if ( rTarget.right + x < iScreenX )
	{
		//	OK
		rDialog.left  = rTarget.right;
		rDialog.right = rDialog.left + x;

		//	ターゲットの右に並ぶよう高さを調整
		ye = iScreenY - ( rTarget.top + y );	//	下にはみ出る量
		if ( ye >= 0 )
		{
			//	はみ出ない
			rDialog.top    = rTarget.top;
			rDialog.bottom = rDialog.top + y;
			goto move;
		}
		else
		{
			//	はみ出るので補正
			rDialog.bottom = iScreenY;
			rDialog.top    = rDialog.bottom - y;
			goto move;
		}
	}

	//	右に入らないので左を確認
	if ( rTarget.left - x >= 0 )
	{
		//	OK
		rDialog.right = rTarget.left;
		rDialog.left  = rDialog.right - x;

		//	ターゲットの左に並ぶよう高さを調整
		ye = iScreenY - ( rTarget.top + y );	//	下にはみ出る量
		if ( ye >= 0 )
		{
			//	はみ出ない
			rDialog.top    = rTarget.top;
			rDialog.bottom = rDialog.top + y;
			goto move;
		}
		else
		{
			//	はみ出るので補正
			rDialog.bottom = iScreenY;
			rDialog.top    = rDialog.bottom - y;
			goto move;
		}
	}

	//	どこにも入らないので、一番隠れるのが少ないところとする
	ye = iScreenX / 2;
	if ( rDialog.left >= ye )
	{
		//	ターゲットは画面右にあるので左に表示
		rDialog.right = x;
		rDialog.left  = 0;

		//	ターゲットの左に並ぶよう高さを調整
		ye = iScreenY - ( rTarget.top + y );	//	下にはみ出る量
		if ( ye >= 0 )
		{
			//	はみ出ない
			rDialog.top    = rTarget.top;
			rDialog.bottom = rDialog.top + y;
			goto move;
		}
		else
		{
			//	はみ出るので補正
			rDialog.bottom = iScreenY;
			rDialog.top    = rDialog.bottom - y;
			goto move;
		}
	}

	if ( rDialog.right <= ye )
	{
		//	ターゲットは画面左にあるので右に表示
		rDialog.right = iScreenX;
		rDialog.left  = rDialog.right - x;

		//	ターゲットの左に並ぶよう高さを調整
		ye = iScreenY - ( rTarget.top + y );	//	下にはみ出る量
		if ( ye >= 0 )
		{
			//	はみ出ない
			rDialog.top    = rTarget.top;
			rDialog.bottom = rDialog.top + y;
			goto move;
		}
		else
		{
			//	はみ出るので補正
			rDialog.bottom = iScreenY;
			rDialog.top    = rDialog.bottom - y;
			goto move;
		}
	}

	//	ターゲットは画面中央を挟んでいる
	if ( ye - rDialog.left < rDialog.right - ye )
	{
		//	左にはみ出す方が短い
		rDialog.right = x;
		rDialog.left  = 0;

		//	ターゲットの左に並ぶよう高さを調整
		ye = iScreenY - ( rTarget.top + y );	//	下にはみ出る量
		if ( ye >= 0 )
		{
			//	はみ出ない
			rDialog.top    = rTarget.top;
			rDialog.bottom = rDialog.top + y;
			goto move;
		}
		else
		{
			//	はみ出るので補正
			rDialog.bottom = iScreenY;
			rDialog.top    = rDialog.bottom - y;
			goto move;
		}
	}
	else
	{
		//	右にはみ出す方が短い
		rDialog.right = iScreenX;
		rDialog.left  = rDialog.right - x;

		//	ターゲットの左に並ぶよう高さを調整
		ye = iScreenY - ( rTarget.top + y );	//	下にはみ出る量
		if ( ye >= 0 )
		{
			//	はみ出ない
			rDialog.top    = rTarget.top;
			rDialog.bottom = rDialog.top + y;
			goto move;
		}
		else
		{
			//	はみ出るので補正
			rDialog.bottom = iScreenY;
			rDialog.top    = rDialog.bottom - y;
			goto move;
		}
	}

move:;
	//	ダイアログ表示位置をセット
	// wincmn->setrErea( RECT( rDialog.left, rDialog.top, rDialog.right, rDialog.bottom) );/* MMM */
	if( rDialog.top  < 0 ){ rDialog.top  = 0; }
	if( rDialog.left < 0 ){ rDialog.left = 0; }
	wincmn->getrEreaaddr()->left = rDialog.left;
	wincmn->getrEreaaddr()->top = rDialog.top;
	wincmn->getrEreaaddr()->right = rDialog.right;
	wincmn->getrEreaaddr()->bottom = rDialog.bottom;
	TRACE3(("DialogBoxParam 表示位置 (%d,%d)-(%d,%d)\n",
			rDialog.left, rDialog.top, rDialog.right, rDialog.bottom));
}

//---------------------------------------------------------------------------
//Parameters
//	hInstance		handle to application instance 
//	lpTemplateName	identifies dialog box template 
//	hWndParent		handle to owner window 
//	lpDialogFunc	pointer to dialog box procedure 
//	dwInitParam		initialization value 
//Return Values
//	If the function succeeds, the return value is the value of the nResult 
//	parameter specified in the call to the EndDialog function used to 
//	terminate the dialog box. 
//	If the function fails, the return value is -1. 
//---------------------------------------------------------------------------
/**
	@brief ダイアログ作成処理

	@param hInstance [in] インスタンス
	@param lpTemplateName [in] ダイアログ名称
	@param hWndParent [in] 親ウインドウのハンドル
	@param lpDialogFunc [in] ダイアログのプロシージャ
	@param dwInitParam [in] 初期パラメータ

	@todo 1. 2011.01.11 [APT10-015] 時刻、日付からの表示の場合、パスワード設定があるとダイアログが表示されない
	@todo 2. 2011.02.15 [APT10-051] 通信エラー中にパスワードダイアログが表示されない
*/
int DialogBoxParamW(HINSTANCE hInstance, LPCTSTR lpTemplateName, HWND hWndParent,
					DLGPROC lpDialogFunc, LPARAM dwInitParam)
{
	static int	nDialogBoxParamCnt=0;
	MSG 	msg;
	short	nPage;
	PPANEL_RUN_GLOBAL 		pprgGlobal = NULL;
	static PPANEL_DATETIME	ppdData;				// 00.10.4 K.Konomi staticをつけた
	PPANEL_PASSWORD_DATA 	pppasswordData;
	_TCHAR 	szPass[STRING_MAX+1] = {0};
	_TCHAR 	szWork[STRING_MAX+1] = {0};
	int		len;
	static int nParentID;		// 00.9.12 K.Konomi 親のWindow IDをセット staticじゃないとgoto時に壊れる
	static int lTempNo;			// 00.11.2 K.Konomi Template no.を記憶しておく
	int i;

	USER_DATA	user_data;

	/// 同一画面2回呼び出し禁止
	if( nDialogBoxParamCnt>0 ) return (-1);

	/// パラメータ確認
	if( dwInitParam == NULL ) return(-1);
	if( hWndParent == NULL ) return(-1);

	/// APT02-033 画面切り替え中はキャンセル 2002.07.24 T.Shimizu
	if ( wincmn->getPageChangePostedFlag() ){
		return( IDCANCEL );
	}
	/// 2009/12/14 モニタが1周期終わらない間は、表示をキャンセルする
	/// ※モニタ値がすべて有効になり、１サイクル完了したらＯＫ
//	extern int Chk1CycleFlags(void);
	pprgGlobal = (PPANEL_RUN_GLOBAL)dwInitParam;
	PPANEL_RUN_WINDOW pprwGlobal = pprgGlobal->getchildrunwindow(0);
	//printf("DialogBoxParamgetMonitorDone=%d,Chk1CycleFlags=%d,getframeset=%d\n",pprgGlobal->getMonitorDone(),Chk1CycleFlags(),pprgGlobal->getframeset());
	//printf("pprgGlobal->getTimeFlag()=%d,lpTemplateName=%d getTimeOutCheck( %d )Chk1CycleFlags( %d )\n",pprgGlobal->getTimeFlag(),(int)lpTemplateName,getTimeOutCheck(),Chk1CycleFlags());

	// todo 1. 時刻、日付からの表示の場合、パスワード設定があるとモニタ完了フラグが落ちているため下記の処理を通さない
	// todo 2. タイムアウトしているホストがいる場合はダイアログを表示するために以下の処理を通さない
	if( !pprgGlobal->getTimeFlag() && !getTimeOutCheck() ){
		if( !pprgGlobal->getMonitorDone() || !Chk1CycleFlags() ){
			//		printf("<<<<<<<<<<<<<<<<<<<<<<<<<<<<<< DialogBoxParam Cancel getMonitorDone=%d,Chk1CycleFlags=%d,getframeset=%d,getdebug5=%d!!!! >>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>\n\n",pprgGlobal->getMonitorDone(),Chk1CycleFlags(),pprgGlobal->getframeset());
			return( IDCANCEL );
		} else {
			//	現在すでに読んでいるデータをセットし、フレーム切替あれば、ダイアログ表示をキャンセルし
			// フレーム切替を行う。
			//	printf("DialogBoxParamget PNLSetDataAllPage Call -------------->\n");
			int nrc = PNLSetDataAllPage(pprwGlobal->getwnd(), pprwGlobal);
			//	printf("DialogBoxParamget PNLSetDataAllPage rc=%d,getDrawStatus=%d\n",nrc);
			if( nrc == 2 ) {
				//			printf("<<<<<<<<<<<<<<<<<<<<<<<<<<<<<< DialogBoxParam Cancel PNLSetDataAllPage Frame Change!!!!  >>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>\n\n");
				return( IDCANCEL );
			}
		}
	}

/* 2001.11.03 APT01-183不具合修正 Add by S.Nakata(S) */
/* 既に親のｳｨﾝﾄﾞｳのCLOSE要求がﾒｯｾｰｼﾞQに入っていた場合、処理しない */
	for(i=0;i<wincmn->getnParaCount();i++){
		memcpy(&user_data,wincmn->getpUserBuf(i),sizeof(USER_DATA));
		if(user_data.hWnd == hWndParent &&
			user_data.message == WM_CLOSE) {
			return(-1);
		}
	}
/* 2001.11.03 APT01-183不具合修正 Add by S.Nakata(E) */

	// 00.9.12 K.Konomi 親のWindow IDをセット
	nParentID = wincmn->getnModalParentID();

	// 00.9.3 K.Konomi 強制終了する不具合を改修
	pprgGlobal = (PPANEL_RUN_GLOBAL)dwInitParam;

	lTempNo = (int)lpTemplateName;

RETRY_DIALG:;

	TRACE3(("DialogBoxParam lpTemplateName=%d\n", lpTemplateName));

	/// 本来NT版では、PNLInputTimeDlgProcﾌﾟﾛｼｼﾞｬのWM_INITDIALOGﾒｯｾｰｼﾞで処理していたことをここで行う
	wincmn->setStyleMsg( wincmn->getStyleMsg() | WS_POPUP );			// 仮想キーボード用画面をポップアップ画面として開く

	if(lTempNo == IDD_DATE || lTempNo == IDD_TIME )  {
		nPage=(lTempNo == IDD_DATE)? SYS_DATETIME_PAGE:(SYS_DATETIME_PAGE+2);
		ppdData = pprgGlobal->getdatedata();
		if(ppdData->wDate & 0x100){		// 00.10.12 K.Konomi 大きいダイアログ対応
			nPage++;
		}
		SetDlgPos(nPage,&ppdData->rErea);
	} else {
		if(lTempNo == IDD_PASSWORD) {
			nPage=SYS_PASSWORD_PAGE;
			pppasswordData = pprgGlobal->getpassworddata();
			SetDlgPos(nPage, &pppasswordData->rErea);
		} else {
			return (-1);
		}
	}

	TRACE3(("DialogBoxParam rErea(%d,%d)-(%d,%d) Page=%d\n",
		   wincmn->getrEreaaddr()->left, wincmn->getrEreaaddr()->top,
		   wincmn->getrEreaaddr()->right, wincmn->getrEreaaddr()->bottom, nPage ));

	/// ダイアログ表示フラグON
	nDialogBoxParamCnt = 1;
	// 00.9.12 K.Konomi 親のWindow IDをセット
	wincmn->setnModalParentID(nParentID);
	//	数値入力モードへ移行

	PostMessage(pprgGlobal->getframewindow(), WM_USER_PAGE, 0, (LPARAM)nPage);

	/// ダイアログ表示中フラグON
	wincmn->setnDlgFlag(DIALOG_DISPLAYED | IN_DIALOG_FUNCTION);		// 00.11.2 K.Konomi フラグ追加
	wincmn->setbEndFlag(-1);		// clear OK/Cancel flag 00.11.30 K.Konomi 初期値を変更

	// 2004.05.12 No5941不具合修正 ﾌﾚｰﾑ上の部品からMSGBOX表示時に描画されない不具合対策
	extern PPANEL_RUN_GLOBAL pprgGlobalData;		//	アプリケーション共通外部変数
	PANEL_USER_DLL usrdll;
	rect *r0=NULL;
	if(pprgGlobalData && pprgGlobalData->getchildrunwindow(0) ){
		usrdll.setprgGlobal(pprgGlobalData);
		usrdll.setprwGlobal(pprgGlobalData->getchildrunwindow(0));
		r0 = usrdll.getprwGlobal()->getclipframe();
		usrdll.getprwGlobal()->setclipframe(NULL);		// ﾌﾚｰﾑ用ｸﾘｯﾌﾟｸﾘｱ
	}
	//	メインループからダイアログ用メッセージループへ
    while (GetMessage(&msg,
    				   NULL,
    				   0, 0) == TRUE)
	{
		DispatchMessage(&msg);

		/// WM_CLOSEでOFFにされる
		if ( !(wincmn->getnDlgFlag() & DIALOG_DISPLAYED) ){
			if(wincmn->getChild_Dataaddr(SYS_DLG_NO)->child_hwnd){
				wincmn->setnDlgFlag( wincmn->getnDlgFlag() | DIALOG_DISPLAYED );		// 00.9.4 Password用文字入力ダイアログを閉じた時は抜けない
				wincmn->setbEndFlag(-1);		// clear OK/Cancel flag 00.11.30 K.Konomi 初期値を変更
			} else {
				break;
			}
		}
    }
	if (r0){
		usrdll.getprwGlobal()->setclipframe(r0);		// // ﾌﾚｰﾑ用ｸﾘｯﾌﾟ戻す
	}

	/* 2001.09.28 add by S.Nakata : SONY向け不具合現象No.10対応
	/// 移動フラグが残る可能性があり、移動フラグをクリアーする
	*/
	point ptDumy;
	PNLClearSelectSysMenu( SYS_DLG_NO, NULL, ptDumy );

	nDialogBoxParamCnt = 0;
//	00/08/30 Add by Jiang(S)	00/9/3 K.Konomi  SMEMもｸﾘｱしておく
	if( wincmn->getbEndFlag() == 0){
		if(wincmn->getChild_Dataaddr(TKEY_WIN_NO)->child_hwnd){
			for(i = 1;i < pprgGlobal->getmaxopen() + 1; i++){
				if(pprgGlobal->getchildrunwindow(i)){
					if(pprgGlobal->getchildrunwindow(i)->getcrntpage()==SYS_KEY_FULL_PASSWORD){
						// 00.11.21 K.Konomi 入力開始とキャンセルの同時押し対策(パスワード入力キーダイアログを閉じる)
						PostMessage(pprgGlobal->getchildrunwindow(i)->getwnd(),WM_CLOSE,0,0);
						break;
					}
				}
			}
		}
		// 00.9.3 Cancel時もバッファはクリアしておく
		memset(szPass,0,sizeof(szPass));
		ASSERT(0);
		VLA_EvntWrite(SMEM_OM_TR,TR_DATE_ADR, TR_DATE_NUM, (PSHORT)szPass);
		ASSERT(0);
		VLA_EvntWrite(SMEM_OM_TR,TR_PASS_ADR, TR_PASS_NUM, (PSHORT)szPass);
		wincmn->setnDlgFlag(0);		// 00.11.2 K.Konomi Clear dilog flag
		return(IDCANCEL);	// Cancel
	}
//	00/08/30 Add by Jiang(S)
	/// 設定された値を検査する
	if(lTempNo == IDD_DATE || lTempNo == IDD_TIME )  {
		/// $TR900にﾃﾞｰﾀが入っていれば、入力値として検査する
// 00/08/29 Mod  入力したﾃﾞｰﾀはmultibyteため
ASSERT(0);
		VLA_EvntRead(SMEM_OM_TR, TR_DATE_ADR, TR_DATE_NUM, (PSHORT)szWork);
//=======================================================================================
// [NSV3 Porting] SWAP required for string display input handling (reading date/time).
// [NSV3 Porting] Donot swap if in system menu.
//=======================================================================================
		#ifdef _LINUX
		if(!PNLIsSystemMenu(pprgGlobal,-1) ){
				for (int i = 0;szWork[i] != 0;i++)
					szWork[i] = SWAPWORD(szWork[i]);
		}
		#endif
//=======================================================================================
// [NSV3 Porting] to resolve core dump in Date/Time
//=======================================================================================
#ifndef _LINUX
		MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, (LPSTR)szWork,
					sizeof(szWork), szPass, sizeof(szPass) );
#else
		MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, (LPSTR)szWork,
					strlen((LPSTR)szWork), szPass, sizeof(szPass) );
#endif
// 00/08/29 Mod
		len = lstrlen(szPass);
		/// 2000.08.22 or 15.20.00
		if(lTempNo == IDD_DATE){
			if ( PNLCheckInputDate(pprgGlobal, &ppdData->stInput,
									szPass ) == 0 )
			{
				//	入力フォーマットが違う
				PNLContinID(pprgGlobal->getframewindow(), pprgGlobal->getresourceinstance(),
						pprgGlobal->getapplicationname(), IDS_DATE_ERR);
				goto RETRY_DIALG;
			}
		} else {
			//	時刻フォーマットチェック
			if ( PNLCheckInputTime(pprgGlobal, &ppdData->stInput,
									szPass ) == 0 )
			{
				//	入力フォーマットが違う
				PNLContinID(pprgGlobal->getframewindow(), pprgGlobal->getresourceinstance(),
						pprgGlobal->getapplicationname(), IDS_TIME_ERR);
				goto RETRY_DIALG;
			}
		}

	} else if(lTempNo == IDD_PASSWORD) {
		/// $TR910にﾃﾞｰﾀが入っていれば、入力値として検査する
		ASSERT(0);
		VLA_EvntRead(SMEM_OM_TR, TR_PASS_ADR, TR_PASS_NUM, (PSHORT)szWork);
//=======================================================================================
// [NSV3 Porting] SWAP required for string display input handling (reading password)
//=======================================================================================
#ifdef _LINUX
		for (int i = 0;szWork[i] != 0;i++)
			szWork[i] = SWAPWORD(szWork[i]);
#endif
//=======================================================================================
// [NSV3 Porting] to resolve core dump in Password
//=======================================================================================
#ifndef _LINUX
		MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, (LPSTR)szWork,
					sizeof(szWork), szPass, sizeof(szPass) );
#else
		MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, (LPSTR)szWork,
					strlen((LPSTR)szWork), szPass, sizeof(szPass) );
#endif

// 00/08/29 Mod  入力したﾃﾞｰﾀはmultibyteため
		len = lstrlen(szPass);
// 00.9.20 K.Konomi 文字列が無しの時もチェックする必要がある
		pppasswordData = pprgGlobal->getpassworddata();
		if ( lstrcmp(szPass, pppasswordData->pszPassword) != 0 )
		{
			PNLContinID(pprgGlobal->getframewindow(), pprgGlobal->getresourceinstance(),
				pprgGlobal->getapplicationname(), IDS_PASSWORD_ERR);
/*KIMURA 2000/09/29 パスワードエラー時にクリアしていない start*/
			memset(szPass,0,sizeof(szPass));
			ASSERT(0);
			VLA_EvntWrite(SMEM_OM_TR,TR_PASS_ADR, TR_PASS_NUM, (PSHORT)szPass);
/*KIMURA 2000/09/29 パスワードエラー時にクリアしていない end*/

			pppasswordData->wInputNum++;
			if ( pppasswordData->wInputNum >= PASSWORD_RETRY )
			{
				PNLContinID(pprgGlobal->getframewindow(), pprgGlobal->getresourceinstance(),
					pprgGlobal->getapplicationname(), IDS_PASSWORD_ERR3);
				// 00.9.4 K.Konomi ﾊﾟｽﾜｰﾄﾞﾃﾞｰﾀをｸﾘｱする
				memset(szPass,0,sizeof(szPass));
				ASSERT(0);
				VLA_EvntWrite(SMEM_OM_TR,TR_PASS_ADR, TR_PASS_NUM, (PSHORT)szPass);
				wincmn->setnDlgFlag(0);		// 00.11.2 K.Konomi Clear dilog flag
				return( 0 );
			}
			goto RETRY_DIALG;
		}
	}
// 00/08/29 Add by Jiang(S) ( Temp buffer(TR900/TR910)zero clear)
	memset(szPass,0,sizeof(szPass));
	ASSERT(0);
	VLA_EvntWrite(SMEM_OM_TR,TR_DATE_ADR, TR_DATE_NUM, (PSHORT)szPass);
	ASSERT(0);
	VLA_EvntWrite(SMEM_OM_TR,TR_PASS_ADR, TR_PASS_NUM, (PSHORT)szPass);
// 00/08/29 Add by Jiang(E) ( Temp buffer(TR900/TR910)zero clear)

	wincmn->setnDlgFlag(0);		// 00.11.2 K.Konomi Clear dilog flag

	return( IDOK );
}
#ifndef UNICODE
int	DialogBoxParamA(HINSTANCE hInstance, LPCSTR lpTemplateName, HWND hWndParent ,
					DLGPROC lpDialogFunc, LPARAM dwInitParam)
{
	return( -1 );
}
#endif /* UNICODE */
