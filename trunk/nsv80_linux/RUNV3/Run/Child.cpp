// @(h) child.cpp 		2000.10.23 T.Shimizu ﾀｯﾁON-OFF、画面ｸﾛｰｽﾞ時のｽｸﾘｰﾝｾｰﾊﾞ解除処理を追加
// @(h) child.cpp 		2000.10.9 s.nakamura $SB3 は2点押しでのシステムメニュー移行禁止に仕様変更
// @(h) child.cpp 		2000.10.6 s.nakamura ポップアップ移動通知にBCD変換を追加 
// @(h) child.cpp 		
// @(h) child.cpp 		ver 01.01 ( 2000.08.24 S.Nakata )

// 修正履歴: xx/xx/xx 新規
// 修正履歴: 00/12/08  右下隅への移動制限及び、2点押しの確認座標を親からの相対座標を確認するように変更
// 修正履歴: 00/12/14  2点押しでのｼｽﾃﾑﾒﾆｭｰ移行時のﾀﾞｲｱﾛｸﾞをｸﾛｰｽﾞする関数ﾊﾟﾗﾒｰﾀを変更
// 修正履歴: 01/09/27  SONY向け不具合現象No.10の対応:ｳｨﾝﾄﾞｳが見つかれない場合に2点押しﾌﾗｸﾞ及び移動ﾌﾗｸﾞｸﾘｱｰ
// 修正履歴: 01/12/20  APT01-156不具合修正

//#define _STOP_TIMER
//#define COMMINTERVAL 	100

//	
//	子ウィンドウ メッセージ処理
//	
// ============================================================================
// [NSV3 Porting]	Date: 2019.07.18	Ver 02.01	Agiliad Technologies
// ============================================================================
#ifdef _OS9000
_asm("_sysedit: equ 800");		/* RUN �ذ����� V800 2008.04.01�� */
#endif //_OS9000

#ifdef NB_V1
#include <cstdint>
#endif
#include "runv3commoninclude.h"
#include "COLOR.h"
#include "apt2api.h"	/* �𑜓x�擾�p */
#include "RCDLLH.h"
#include "ipssrun.h"
#include "ProtUserFuncRun.h"	/* Issue No.29 システムメニュー、ダブルタップ対応 */
#include "run.h"				/* Issue No.29 システムメニュー、ダブルタップ対応 */
#ifdef DMALLOC
#include "dmalloc.h"
#endif
//===================================================
//NSv3 :[NSV3 Porting]
//===================================================
//Added for Two point touch System Menu start
#ifdef _LINUX
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <linux/input.h>
#include "LancRst.h"
#endif

#ifdef _CHK_MEM
int get_free_mem_all( char *memo );
#endif
//==============================================================
//[NSV3 Porting] declaration of button press confirm flag
//=============================================================
extern bool bBtnPressCnfrm;
extern bool bPbTouchCheck;
/****************************************************************************/
/* Debug																	*/
/****************************************************************************/
void debug_prn_status(WIN_STATUS *winstat, WIN_DEV_STATUS *windevstat)
{
	printf("Win_Status \n");
	printf("parent=%p\n",winstat->parent);
	printf("child_front =%p\n",winstat->child_front);
	printf("child_back  =%p\n",winstat->child_back);
	printf("sib_front_of=%p\n",winstat->sib_front_of);
	printf("sib_back_of =%p\n",winstat->sib_back_of);
	printf("state       =%d\n",winstat->state);
	printf("process_id  =%d\n",winstat->owner_pid);
	printf("focus_win   =%p\n",windevstat->focus_win);
	printf("root_win   =%p\n",windevstat->root_win);
	printf("\n");
}

// ==========================================================================
//	変数宣言
// ==========================================================================
extern PPANEL_RUN_GLOBAL pprgGlobalData;		//	アプリケーション共通外部変数
extern COMMON_DATA 		*wincmn;				// OS-9専用共通データモジュール

static short nDownPosX;
static short nDownPosY;
static short nBarCode=0;						// バーコードも対策 2000.12.07 ピリピリ暫定対策 2000.11.24

// ==========================================================================
//	関数宣言
// ==========================================================================
void Init1CycleFlags(void);						/* 性能改善：通信１サイクル終了フラグ初期化 */
int  Chk1CycleFlags(void);						/* 性能改善：通信１サイクル終了確認 */

BOOL ChildDrawBorder(HWND	hWnd,  AGSWINDOW_SYS	*agsGS,	 DWORD dwStyle,
					 GFX_POS x,	 GFX_POS y,	 GFX_DIMEN width, GFX_DIMEN height);
//======================================
//[NSV3 Porting] declaration of function
//======================================
BOOL SetKeepTimeSetting(PPANEL_RUN_GLOBAL pprgGlobal);
//=======================================================================================
//NSv3 :[NSV3 Porting] :Added for getting events from touch driver for SystemMenu display
//=======================================================================================
#ifdef _LINUX
#define EVENT_DEVICE    "/dev/input/touchscreen0"
int  Touch_fd;
int TouchX, TouchY;
int TouchDispWidth, TouchDispHeight;
double TouchWdRatio, TouchHtRatio;
int NSV3_TOUCH_PIC = 16;
int iCornerNum = 0;   //holds the corner number while touch Down event is detected
int iTwoTouch[2][2];  //To hold the Touch ID and Corner number where 0th column = TouchID, 1stColumn = corner
#ifdef NB_V1
/* Issue No.29 システムメニュー、ダブルタップ対応 */
#define DOUBLE_TAP_STATE_NONE	0	 		/* ダブルタップ状態（0:無操作）*/
#define DOUBLE_TAP_STATE_ON1	1	 		/* ダブルタップ状態（1:１回目ＯＮ）*/
#define DOUBLE_TAP_STATE_OFF1	2	 		/* ダブルタップ状態（2:１回目ＯＦＦ）*/
#define DOUBLE_TAP_STATE_ON2	3	 		/* ダブルタップ状態（3:２回目ＯＮ）*/
#define DOUBLE_TAP_STATE_OFF2	4	  		/* ダブルタップ状態（4:２回目ＯＦＦ）*/
static int DoubleTapState = 0;				/* ダブルタップ状態（0:無操作 1:１回目ＯＮ 2:１回目ＯＦＦ 3:２回目ＯＮ 4:２回目ＯＦＦ）*/
static unsigned long DoubleTapTime = 500;	/* ダブルタップ間隔、最大許容時間=500ms (仮値) */
extern short GetDoubleTapTimeFromIni();		/* ダブルタップ間隔値のINIファイルからの読み取り */
#endif
//====================================================================
// [NSV3 Porting] keeptime through sysmenu to open on two point touch
//====================================================================
static BOOL	keeptime_flag = FALSE;
//long long lStartKeepTime = 0, lCurrentKeepTime = 0;
time_t lStartKeepTime = 0, lCurrentKeepTime = 0;
point 		ptMouse_keeptime;

extern long long current_timestamp();
extern short GetKeepTime2CorenersFromIni();

bool SysMenuStartTwoPntTouch(::WIN_MSG maui_msg, PPANEL_RUN_GLOBAL pprgGlobal);
void OpenTouchDriver();
extern void PnlChildWinMoveEventChk();
int GetCornersTouched(int x, int y);
int CheckTwoTouchID(int TouchID);
extern void CheckTouchDragOnCorners(PPANEL_RUN_WINDOW pprwGlobal,WPARAM uParam, LPARAM lParam);
#endif

/* function prototypes for BCD Conversion(see also ipssapi.cpp) 2000.10.4 s.nakamura */
//short IPSSPNLConvBcd2BinShortForSW(WORD wBCD, short *psResult);
//short IPSSPNLConvBin2BcdShortForSW(short sBIN, WORD *pwResult);
//short IPSSChkScreenExist(short nNumber);
//VOID  Dm_MemTerm();
#define INP_KEY_R1          0xffd2
#define INP_KEY_R2          0xffd3
#define INP_KEY_R3          0xffd4
//==============================================================
// [NSV3 Porting] Added for avoiding screen release due to unwanted WIN_MSG_PTR events
// while window is being touched during screen saver is running
//==============================================================
#ifdef _LINUX
#define MAX_SCRNRLEASE_CNT 	20

int 	dScrnReleaseCnt = 0;
#endif/*_LINUX*/
//==============================================================
// [NSV3 Porting] extern variable to get mouse move touch check
//==============================================================
#ifdef _LINUX
extern bool bTouchCheck;		
#endif/*_LINUX*/
//==============================================================
// [NSV3 Porting] extern variable for LCD hardware check
//==============================================================
#ifdef _LINUX
extern	bool    bHFirstCheck;
#endif/*_LINUX*/
#ifdef _LINUX

//====================================================================
// [NSV3 Porting] used for checking whether left top and bottom is touched
// for 20 seconds to restart the system
//====================================================================
#ifdef _LINUX
static BOOL bResetFlag = FALSE;
//long long  lResetCurrentTime = 0;
time_t lResetStartTime,lResetCurrentTime;
LPARAM	lMoveParam = 0;
#endif/*_LINUX*/

#include "StructCmdBtn.h"
/****************************************************/
/* setFocusForKeyboard					  		    	*/
/* sets focus on parts for USB keyboard					   			*/
/* @parameters
/* I: Pointer to global structure of window		*/
/* II: Window handle		*/
/* III: keycode		*/
/* @return return value: NULL								*/
/* @note Date(2019.09.06) [NSV3]					*/
/****************************************************/
void setFocusForKeyboard(PPANEL_RUN_WINDOW pprwGlobal,HWND hWnd, WPARAM uParam)
{
	PPANEL_DATA *pppdTemp;
	PPANEL_DATA pData = NULL;
	PPANEL_DATA pBtnData = NULL;
	PANEL_USER_DLL pudData;
	void* pMem;
	WCHAR wCmdBtnName[5]={0x50,0x42,0x43};
//	WCHAR wMFBtnName[5]={0x46,0x4D};

	WORD wID;
	bool bFound =false;
	short sRet = 0;
	//===============================================================================================
	// [NSV3 Porting]: do not set focus if ESC key is pressed and system dialog or popup menu are open
	//================================================================================================
	if(uParam == 0x1b && !(CheckSystemDialog( CHK_SYSDLG_DISP )||CheckSystemDialog( CHK_POPUP_DISP )))
		return;
	if ( pprwGlobal == NULL )
		return;
	pppdTemp = pprwGlobal->getpdpage();
	if ( pppdTemp == NULL )
		return;
	for ( int i = 0 ; i < (int)pprwGlobal->getpfgpage()->nTotalAct ; i++ )
	{
		if ( pppdTemp[i] == NULL )
			break;
		pData = pppdTemp[i];
		if(wcscmp(pData->szPartsName,wCmdBtnName)==0 /*|| wcscmp(pData->szPartsName,wMFBtnName)==0*/)	//[NSV3 Porting] Temp input keyboard using multifunction button : TBD
		{
			pudData.setprwGlobal(pprwGlobal);
			pudData.setprgGlobal(pprwGlobal->getrunglobal());
			pudData.setpdData(pData);
			pudData.setpppdPage(pprwGlobal->getpdpage());
			pMem = &pudData;
			pBtnData = pData;
			PPANEL_BUTTON3_RUN btnPartsData = (PPANEL_BUTTON3_RUN)IPSSGetMyData(pMem);
			if( btnPartsData->func.KeyBtn.nDes == 1 ){

				if ( !((btnPartsData->func.KeyBtn.nType   == 1)&&
					   (btnPartsData->func.KeyBtn.wCode+1 == 7 ||
					    btnPartsData->func.KeyBtn.wCode+1 == 8) ) ){

						IPSSSetFocus( pMem, (short)btnPartsData->func.KeyBtn.wNo );
						bFound =true;
						wID = (short)btnPartsData->func.KeyBtn.wNo;
						break;
				}
			}
		}
	}
	if(bFound){
		for ( int i = 0 ; i < (int)pprwGlobal->getpfgpage()->nTotalAct ; i++ )
		{
			if ( pppdTemp[i] == NULL ){
						break;
			}
			pData = pppdTemp[i];
			if(wID == pData->wID){
				int dPosX,dPosY;
					dPosX = pData->rBounds.Xmin + ((pData->rBounds.Xmax - pData->rBounds.Xmin)/2);
					dPosY = pData->rBounds.Ymin + ((pData->rBounds.Ymax - pData->rBounds.Ymin)/2);
				LPARAM lParam1 = MAKELONG(dPosX, dPosY);
				short fTSound=wincmn->getfTouchSound();
				wincmn->setfTouchSound(0);			// reset for no buzzer sound during key press
				PNLMouseLeft(hWnd, WIN_MSG_BUTTON_DOWN, 0, lParam1,
									pprwGlobal,MOUSE_ON_EVENT);
				wincmn->setfTouchSound(fTSound);	// set to it's original value
				break;
			}
		}
	}
}
#endif
/* ======================================================================== */
/**
* 子ウィンドウ用メッセージ処理プロシージャ \n
* MAUIとWindowsエミュレーションのメッセージを処理する
*
* @param WIN_MSG	*message 	I : メッセージ情報
* @param void		*user_data 	I : 未使用
*
* @return			NONE
*
* @see				NONE
*
* @todo 1. 2000.11.24 ピリピリ暫定対策
* @todo 2. 2003.10.23 NSV6:ラン終了処理組込みを行う
* @todo 3. 2003.11.19 NSV6:ON残り対策（ﾒｯｾｰｼﾞ事前処理見直しも行う)
* @todo 4. 2004.05.24 NSV6:APT03-081不具合修正対策（ﾓｰﾀﾞﾙ画面閉じるときの検索方法修正)
* @todo 5. 2008.07.15 NSV810:NS15ｱﾅﾛｸﾞﾀｯﾁﾊﾟﾈﾙ対応
* @todo 6. 2008.08.12 [NSV8003]:APT08-035 OFFディレイON残り対策
*
* @note		2004-04-26 NSV6 BCD／BIN対応 \n
* 			2005.12.02 [NSV660] ログアウト監視用開始時刻の再設定を組み込む。
*/
void PNLChildWndProc (const WIN_MSG *message,
					  void 	*user_data)
{
	HWND 	hWnd ;
	WPARAM	uParam ;
	LPARAM	lParam ;
	LPARAM  lParam2 ;
	
	static PPANEL_RUN_WINDOW pprwGlobal = NULL;
	static PPANEL_RUN_WINDOW pprwGlobalTemp = NULL;		/* 00/11/08 add by nakata SendMessage要求対応 */
    PPANEL_RUN_GLOBAL pprgGlobal = pprgGlobalData;
	ULONG 	ulRet=0;
	RECT 	rectClip;
#ifndef	 _LINUX
    unsigned long ul;
    PAINTSTRUCT ps;
    HDC 	hdc;
	SYSTEMTIME stNow;
	BOOL 	bMessage = FALSE;
#endif
	const int 	nCM = 0;
	const int 	nPC = 0;
	//	ウィンドウハンドルのセット
	int 	i,nFound;
	short 	nWindowID;
	BOOL 	bCommRestart;		// 00.11.1 K.Konomi 追加
	
	rect 	r;
	RECT 	rectClient;
	
	WORD 	wNum;
	BOOL	bHiPriority=FALSE;
	WORD	wType;
	
	xw::Window win;
	win.Attach( message->any_win.win );

	/*------------------------------------------------------------------------------
	/// NSV6:4隅2点押しでのシステムメニュー起動確認を1番に行う
	--------------------------------------------------------------------------------*/
	//================================================================================
	//NSv3 :[NSV3 Porting] Added since sys menu handle is done in GetMessageW function
	//================================================================================
	#ifdef _LINUX
	if( PNLStartSysMenu( message ,pprgGlobal) ) {
		return ;												// 2点押しによりｼｽﾃﾑﾒﾆｭｰ画面に切り替え
	}
	#else
	//[NSV3 Porting]  remove if not required 
	if(SysMenuStartTwoPntTouch((::WIN_MSG)*message, pprgGlobal))
		return;

	#endif

	
	/*------------------------------------------------------------------------------
	/// メッセージのウィンドウＩＤから該当ウィンドウを検索処理を行う
	--------------------------------------------------------------------------------*/
	for(i=0;i<wincmn->getchild_cnt();i++){
		if( pprgGlobal->getchildrunwindow(i) && 
			pprgGlobal->getchildrunwindow(i)->getwnd()->win == win) {// 該当ウィンドウが見つかった場合
			pprwGlobal = pprgGlobal->getchildrunwindow(i);		// 該当PPRWGLOBAL構造体のﾎﾟｲﾝﾀを取得
			hWnd = pprgGlobal->getchildrunwindow(i)->getwnd();	// 該当HWND取得
			uParam = wincmn->getwParam();						// WINCMNにｾｯﾄされているパラメータ１取得
			lParam = wincmn->getlParam();						// WINCMNにｾｯﾄされているパラメータ２取得
//====================================================
// [NSV3 Porting]
// if there is mouse up event then check for any Window move
// event message is sent and if there is then post event up message
// checks whether child popup has any event on parts
//====================================================
#ifdef _LINUX
			if(message->any_win.wtype == WIN_MSG_BUTTON_UP){
				PnlChildWinMoveEventChk();
				if(bPbTouchCheck){
					bPbTouchCheck = false;
					lParam = MAKELONG(message->button.position.x, message->button.position.y);
					lParam2 = MAKELONG(message->button.root_pos.x, message->button.root_pos.y);
					SendMessage(pprwGlobal->getwnd(),WM_LBUTTONUP,  MK_LBUTTON, lParam2);
				}
			}
#endif
			if((message->any.type&0xff000000) != 0){			// 00.9.5 K.Konomi Postmessage後はすぐに実施する
				bHiPriority=TRUE;								// ユーザメッセージを優先して処理する
			}
			break;												// 該当画面見つかった
		}
	}
	
	if(i >= wincmn->getchild_cnt()){
		if ( (message->any.type&0xff000000) == WM_CREATE ){		// WM_CREATEﾒｯｾｰｼﾞの場合
			for(i=0;i<wincmn->getchild_cnt();i++){
				if( wincmn->getChild_Dataaddr(i)->child_hwnd != NULL ) {
					if(wincmn->getChild_Dataaddr(i)->child_hwnd->win == win ){
						hWnd = wincmn->getChild_Dataaddr(i)->child_hwnd;	// 該当HWND取得
						uParam = wincmn->getlParam();			// WINCMNにｾｯﾄされているパラメータ１取得
						lParam = wincmn->getlParam();			// WINCMNにｾｯﾄされているパラメータ２取得
						pprwGlobal = NULL;						// PPRWGLOBAL構造体は、WM_CREATE処理でALLOCする
						bHiPriority=TRUE;						// ユーザメッセージを優先して処理する
						break;
					}
				}
			}
			if(i >= wincmn->getchild_cnt()){
				TRACE2(("PNLChildWndProc 無効IDのため今回処理なし1 i=(%d) wtype=0x%02X\n",i,message->any.type));
				/* 2001.09.27 add by S.Nakata : SONY向け不具合現象No.10対応
				/// 2点押しﾌﾗｸﾞ、移動ﾌﾗｸﾞが残る可能性があり、両方ｸﾘｱｰする 
				*/
				point ptDumy;
				PNLClearSelectSysMenu( NO_DIALOG ,NULL,  ptDumy);
				return;
			}
		} else {
			
			// 初期表示orポップアップ画面表示時,WIN_MSG_CREATEメッセージ等のメッセージが送信されてくる
			TRACE2(("PNLChildWndProc 無効IDのため今回処理なし2 i=(%d) wtype=0x%02X\n",i,message->any.type));
			/* 2001.09.27 add by S.Nakata : SONY向け不具合現象No.10対応
			/// 2点押しﾌﾗｸﾞ、移動ﾌﾗｸﾞが残る可能性があり、両方ｸﾘｱｰする 
			*/

			//2014/10/24 ここでリターンしたしまうため、ＯＮ残りが発生する。イベントがＯＦＦイベントならリセット処理を行う必要がある。！！！
			// WIN_MSG_BUTTON_UPの場合、下に流すとロックしてしまう。ポップアップ画面がまだ表示しきっていないタイミングのため。
			// PNLOFFEventCheck()関数を用いて、ポップアップの下のウィンドウにOFFイベントを送信する処理を呼び出すようにし回避する

			point ptDumy;
			PNLClearSelectSysMenu( NO_DIALOG ,NULL,  ptDumy);
			if( message->any_win.wtype == WIN_MSG_BUTTON_UP ){
				
				lParam = MAKELONG(message->button.position.x, message->button.position.y);
				lParam2 = MAKELONG(message->button.root_pos.x, message->button.root_pos.y);
				/// 
				PNLOFFEventCheck(hWnd, WIN_MSG_BUTTON_UP,lParam,lParam2, pprgGlobal);
			}
			return;
		}
	}
	
	/*------------------------------------------------------------------------------
	/// タッチドライバー不具合対応（現在ないと思うが念のためいれておく：ピリピリ対策）
	--------------------------------------------------------------------------------*/
	if ( (message->any.type&0xff000000) == 0x00000000 ){
		if(message->any_win.wtype == WIN_MSG_BUTTON_DOWN){
			// todo 1. /* ピリピリ暫定対策 2000.11.24 ↓*/
			if ( nDownPosX == message->button.position.x &&
				nDownPosY == message->button.position.y ){
				TRACE2(("PNLChildWndProc ピリピリ対策のためイベント処理をしない\n"));
				return;
			} else {
				nDownPosX = message->button.position.x;
				nDownPosY = message->button.position.y;
			}
			// todo 1. /* ピリピリ暫定対策 2000.11.24 ↑*/
			// 00.12.1 K.Konomi MsgBoxがいっぱいのときにはイベント処理をしない
			MSG_MBOX_STATUS msgstat;
#ifndef _LINUX
			if(msg_get_mbox_status(&msgstat,hWnd->mbox)==SUCCESS){
				if(msgstat.free_entries < msgstat.num_entries/10){
					TRACE2(("PNLChildWndProc MsgBoxがいっぱいのときにはイベント処理をしない\n"));
					return;
				}
			}
#endif
		} else {
			/* ピリピリ暫定対策 2000.11.24 ↓*/
			nDownPosX = -1;
			nDownPosY = -1;
		}
	}
	
	/*------------------------------------------------------------------------------
	/// ポップアップ制御とモーダル制御を行う
	--------------------------------------------------------------------------------*/
	if ( bHiPriority == FALSE ) {
		int	ec;
		// モーダル画面確認＆制御処理
		lParam = MAKELONG(message->button.position.x, message->button.position.y);
		lParam2 = MAKELONG(message->button.root_pos.x, message->button.root_pos.y);
		ec=ModalWindowCtrl(hWnd, message->any_win.wtype,lParam,lParam2) ;
		if ( ec!=0 && ec !=1 ) {
			TRACE2(("ModalWindowCtrl 処理継続不可のため以下処理せずに抜ける  \n"));
			return; 			// 処理継続不可のため以下処理せずに抜ける
		}
		// ポップアップ画面、システムダイアログ表示確認＆制御処理
		ec=PopupWindowCtrl(hWnd, message->any_win.wtype,lParam,lParam2);
		if ( ec!=0 && ec !=1 ) {
			TRACE2(("PopupWindowCtrl 処理継続不可のため以下処理せずに抜ける  \n"));
			return; 			// 処理継続不可のため以下処理せずに抜ける
		}
	}
	
	/************************************************************************************/
	/*  MAUI_WINメッセージ処理															*/
	/************************************************************************************/
	/* MAUIメッセージでない場合にはWIN_MSG_XXX処理しないようにする 2000.11.22 */
	if ( !(message->any_win.com.type & 0xFF000000) ){
		switch (message->any_win.wtype) {
		case WIN_MSG_BUTTON_DOWN:
//====================================================
// [NSV3 Porting] Intializeing variable for LCD Hardware check
// And reseting screen release count
//====================================================		
#ifdef _LINUX
			bHFirstCheck = true;
			dScrnReleaseCnt = 0;
#endif/*_LINUX*/
			// 00.9.5 K.Konomi WM_CLOSE時はすぐにユーザメッセージを実施する
			if((message->any.type&0xff000000) == WM_CLOSE){
				break;
			}
			
			/* ウィンドウ情報がなければ処理しない */
			if ( pprwGlobal == NULL ) break;
			
			TRACE0(("↓---------- "
				"WIN_MSG_BUTTON_DOWN(hwnd=%p(win=%p),"
				"pprw=%p,pos(%d,%d)root(%d,%d)) ----------↓\n",
				hWnd, message->button.win, pprwGlobal,
				message->button.position.x, message->button.position.y,
				message->button.root_pos.x,
				message->button.root_pos.y));
			pprwGlobal->setmouseevent(0);
			
			/* イベント無監視時間に現在時間セット*/
			(void)_os_getime( &pprgGlobal->getlastevent()->time, &pprgGlobal->getlastevent()->tick );
			lParam = MAKELONG(message->button.position.x, message->button.position.y);
			lParam2 = MAKELONG(message->button.root_pos.x, message->button.root_pos.y);
			
			/* マウス押下エミュレート判断 左押下 or 右押下 */
			switch (message->button.button){
			case 1:		/* 左マウスボタン押下	*/
				// 計測用のprintf /////////////////////////////////////////////////////////////

				#ifdef CHK_TIM
				{
					time_t			tTime;
					u_int32			tTick;
					_os_getime( &tTime, &tTick );
					tTick &= 0x0000FFFF;
					printf("LBUTTON DOWN !         (%ld.%03ld)\n",
						tTime % 100000, tTick);
				}
				#endif /* CHK_TIM */
				TRACE9(("PNLMouseLeft MOUSE_ON_EVENT nOnEvent=%d,DlgFlg=%d\n",
					pprwGlobal->getonevent(), wincmn->getnDlgFlag()));

				if(pprwGlobal->getonevent()){	// 00.10.9 K.Konomi 再入禁止
					break;
				}
#ifndef NB_V1 //デバック用:有効化するとエラー発生する				
				#if DEBUGMASK & DEBUG0
				{
					MSG_MBOX_STATUS		mboxstat;
					msg_get_mbox_status(&mboxstat,hWnd->mbox);
					printf("    ChildWndProc "
						"mboxstat(free_entries=%ld(max=%ld))\n",
						mboxstat.free_entries,mboxstat.num_entries);
				}
				#endif /* DEBUGMASK & DEBUG0 */
#endif /* NA_V2 */						
				lMoveParam = lParam;
				/* 各部品のONイベント処理実行 */
				if(PNLMouseLeft(hWnd, message->button.wtype, message->button.button_state, lParam,
					pprwGlobal,MOUSE_ON_EVENT)){
					// 00.9.6 K.Konomi ﾌﾞｻﾞｰはPNLMouseLeft内で鳴らすように修正						
					PNLMessTimerProc(hWnd, pprwGlobal,1);		// Local deice write
				}

				/* 00.9.10 K.Konomi Event内のMsgBoxなどから戻った時はButton upをここからpostする */
				if(wincmn->getuiEventChkTbl(0) & TOUCH_ON_EVENT_POST){
					if(hWnd == wincmn->getChild_Dataaddr(SYS_DLG_NO)->child_hwnd ||
						hWnd == wincmn->getChild_Dataaddr(TKEY_WIN_NO)->child_hwnd ||
						hWnd == wincmn->getChild_Dataaddr(FKEY_WIN_NO)->child_hwnd){
						// 00.9.30 K.Konomi system dlgの時はPostしない
						break;
					}
					wincmn->setuiEventChkTbl(0, 0);
					
					/* ウィンドウ数分ループしてボタンアップするウィンドウを検索する */
					int j;
					for(j=0;j<MSG_WIN_NO;j++){
						/* ウィンドウハンドルでボタンアップするウィンドウか判断する */
						if(wincmn->getChild_Dataaddr(j)->child_hwnd == (HWND)wincmn->getuiEventChkTbl(3)){
							TRACE3(("post up Win=%d [%d:%d]\n",
								j, wincmn->getuiEventChkTbl(1),
								wincmn->getuiEventChkTbl(2)));
							if(wincmn->getuiEventChkTbl(1)==0xffff && wincmn->getuiEventChkTbl(2)==0xffff){
								/* 数値ダイアログを強制的に閉じる */
								PostMessage((HWND)wincmn->getuiEventChkTbl(3),WM_CLOSE,NULL,NULL);
							} else {
								/* APT02-006 PostMessageの場合、連打によりOFFイベントが別のONイベントの後になるため */
								/* SendMessageに置き換えてWM_LBUTTON_UPを発行する 2002.05.27 T.Shimizu              */
								SendMessage((HWND)wincmn->getuiEventChkTbl(3),WM_LBUTTONUP,MK_LBUTTON,
									(wincmn->getuiEventChkTbl(2) << 16)+wincmn->getuiEventChkTbl(1) | 0x80000000);
							}
							break;
						}
					}
				}
				/* APT04-053 ﾀｯﾁできなくなる件の対策 */
				/* ｲﾍﾞﾝﾄﾌﾗｸﾞがEVENT_POSTで無ければｳｨﾝﾄﾞｳの表示はされて無いのでｸﾘｱする */
				if(wincmn->getuiEventChkTbl(0) == TOUCH_ON_EVENT_SET){
					wincmn->setuiEventChkTbl(0, 0);
				}
				break;
			case 2:		/* 右マウスボタン押下	*/
				PNLMouseRight(hWnd, message->button.wtype, message->button.button_state, lParam,
					pprwGlobal,MOUSE_ON_EVENT);
				break;
			}
			break;
			
		case WIN_MSG_BUTTON_UP:
			if ( pprwGlobal == NULL ){
				break;
			}
//==================================================================
// [NSV3 Porting] reseting Screen Saver release count
//==================================================================
#ifdef _LINUX
			dScrnReleaseCnt = 0;
#endif/*_LINUX*/
			TRACE0(("↑---------- "
				"WIN_MSG_BUTTON_UP(hwnd=%p,pprw=%p,pos(%d,%d)root(%d,%d))"
				" ----------↑\n",
				hWnd, pprwGlobal,
				message->button.position.x, message->button.position.y,
				message->button.root_pos.x,
				message->button.root_pos.y));
			//	イベント無監視時間に現在時間セット
			(void)_os_getime( &pprgGlobal->getlastevent()->time, &pprgGlobal->getlastevent()->tick );
			lParam = MAKELONG(message->button.position.x, message->button.position.y);
			lParam2 = MAKELONG(message->button.root_pos.x, message->button.root_pos.y);
			
			switch (message->button.button){
			case 1:		/* 左マウスボタン放した	*/
				TRACE9(("PNLMouseLeft MOUSE_OFF_EVENT nOnEvent=%d,nDlgFlag=%d\n",
					pprwGlobal->getonevent(), wincmn->getnDlgFlag()));
				if(pprwGlobal->getonevent()){	// 00.10.9 K.Konomi 再入禁止
					break;
				}
				if(PNLMouseLeft(hWnd, message->button.wtype, 
					message->button.button_state, lParam,
					pprwGlobal,MOUSE_OFF_EVENT)) {
					PNLMessTimerProc(hWnd, pprwGlobal,1);	// Local deice write
				}
				/// NSV6:ON残り対策 ﾀｯﾁOFF時ﾓｰﾄﾞﾚｽ画面なら下の画面に対してOFF通知を行う
				PNLOFFEventCheck(hWnd, WIN_MSG_BUTTON_UP,lParam,lParam2, pprgGlobal);
				break;
			case 2:		/* 右マウスボタン放した */
				PNLMouseRight(hWnd, message->button.wtype, 
					message->button.button_state, lParam,
					pprwGlobal,MOUSE_OFF_EVENT);
				break;
			}
			break;

		case WIN_MSG_EXPOSE:
			/* 描画ウィンドウ情報がNULLならまだ表示されていないので処理しない */
			if(!pprwGlobal){
				break;
			}
#ifdef _LINUX
			// 00.11.21 K.Konomi Page切り替え時のPopup強制Close後にbase画面はWM_PAINTまで描画しないようにする
			if(wincmn->getnLockMsgExpose() && pprwGlobal->getwindowid()==0){			
				break;
			}
#endif
			/* 描画 */
			if ( pprwGlobal->getondispok() == 0 ){
				//	画面表示OKでない*/
				PNLGetAgs(pprwGlobal);
				set_rect( &r, message->expose.exposed.x,message->expose.exposed.y,
					message->expose.exposed.width+message->expose.exposed.x,
					message->expose.exposed.height+message->expose.exposed.y);
				if(pprwGlobal->getgsGlobal())
					draw_rect(pprwGlobal->getgsGlobal(), &r, 0, 0, 0, 0, agsREP);
			}
			
			if ( pprwGlobal->getondispok() == 1 ){
				/*	画面表示OKなので部品を表示 */
				// 00.9.6 K.Konomi OSから指定の領域のみを描く
				PNLGetAgs(pprwGlobal);
				set_rect( &r, message->expose.exposed.x,message->expose.exposed.y,
					message->expose.exposed.width+message->expose.exposed.x,
					message->expose.exposed.height+message->expose.exposed.y);
				clip_rect( pprwGlobal->getgsGlobal(), &r );		// 指定のｴﾘｱをclip
				GetClientRect(hWnd, &rectClient);
				rectClip.left   = message->expose.exposed.x;
				rectClip.top    = message->expose.exposed.y;
				rectClip.right  = message->expose.exposed.width+message->expose.exposed.x;
				rectClip.bottom = message->expose.exposed.height+message->expose.exposed.y;
				if(pprwGlobal->getwindowid() && !pprwGlobal->getpfgpage()->nNoTitleBar){
					/* 子画面のタイトルバー再描画*/
					ChildDrawBorder( hWnd, pprwGlobal->getgsGlobal(), WS_SYSMENU,
						(GFX_POS)0,	 (GFX_POS)0, rectClient.right, rectClient.bottom);
					// 再描画は枠内にする
					if(rectClip.left < GetSystemMetrics(SM_CXFRAME))
						rectClip.left = GetSystemMetrics(SM_CXFRAME);
					if(rectClip.top < GetSystemMetrics(SM_CYMINIMIZED))
						rectClip.top = GetSystemMetrics(SM_CYMINIMIZED);
					if(rectClip.right > rectClient.right-GetSystemMetrics(SM_CXFRAME)) 
						rectClip.right = rectClient.right-GetSystemMetrics(SM_CXFRAME);
					if(rectClip.bottom > rectClient.bottom-GetSystemMetrics(SM_CYFRAME))
						rectClip.bottom = rectClient.bottom-GetSystemMetrics(SM_CYFRAME);
				} else if(pprwGlobal->getwindowid()){
					/* 子画面の枠再描画 */
					ChildDrawBorder( hWnd, pprwGlobal->getgsGlobal(), 0,
						(GFX_POS)0,	 (GFX_POS)0, rectClient.right, rectClient.bottom);
					/* DB5577関連：ﾀｲﾄﾙ無しﾎﾟｯﾌﾟｱｯﾌﾟ画面上でﾎﾟｯﾌﾟｱｯﾌﾟ画面を */
					/*             移動した時の再描画範囲が小さいので補正   */
					rectClip.right  += 1;
					rectClip.bottom += 1;
				}
				TRACE0(("PNLDispAllPage(EXPOSE) "
					"hWnd=%p,win=%p,(%d,%d)(%d,%d) P%d\n",
					hWnd, hWnd->win,
					rectClip.left  ,
					rectClip.top   ,
					rectClip.right ,
					rectClip.bottom, pprwGlobal->getcrntpage()));
				/* APT01-201 枠線が切れる件対策（ポップアップ内描画不要判定追加）2002.04.03 T.Shimizu */
				if ( rectClip.left > rectClip.right  ||
					rectClip.top  > rectClip.bottom ){
					return;
				}
				
				/* EXPOSEで再描画する場合はclipFrameがNULLでなくてはいけない 2003.01.06 */
				pprwGlobal->setclipframe(NULL);
				PNLDispAllPage(hWnd, pprwGlobal, DRAW_ALL, &rectClip);
				return;
			}
			break;
			
		case WIN_MSG_KEY_DOWN:
			/* バーコードのピリピリ対策→ここでnBarCodeが[1]だとピリピリ異常発生中 2000.12.07 */
			if ( nBarCode == 1 ){
				return;
			}
			uParam = message->winkey.keysym;
			//========================================================================================
			//  [NSV3 Porting] : Arrow implementation
			//========================================================================================
#ifdef _LINUX			
			// NSV3 Porting: Keyboard Implementation: arrow keys
			if(uParam == 0xff51 || uParam == 0xff53){
				uParam&=0x00FF;
				PNLKeyDown(hWnd, uParam-0x2c, KEYMETHOD_BCR_FK, pprwGlobal);
				return;
			}
			// NSV3 Porting: Keyboard Implementation: DEL key
			if(uParam == 0x7f)
			{
				PNLKeyDown(hWnd, VK_DELETE, KEYMETHOD_BCR_FK, pprwGlobal);
				return;
			}
#endif
			if(pprwGlobal){
//====================================================
// [NSV3 Porting] <added to focus parts while inputting through USB keyboard>
//====================================================
#ifdef _LINUX
				setFocusForKeyboard(pprwGlobal,hWnd,uParam);
#endif
				// ファンクションキーの場合、ピリピリ対策の処理を行うと、
				// ファンクションキー同時押しができないのでnBarCodeは1にしない。
#ifndef _LINUX				// [NSV3 Porting]: Keyboard Implementation
				if ( ( INP_KEY_R1 != uParam ) && ( INP_KEY_R2 != uParam ) && ( INP_KEY_R3 != uParam )  )
				{
						nBarCode = 1;					/* バーコードピリピリ対策 2000.12.07 */
				}
#endif
				if(uParam & 0xff00) {			/* バーコードのコード調べる必要あり */
					/// @todo 5. 2008.07.25 NSV810:NS15ｱﾅﾛｸﾞﾀｯﾁﾊﾟﾈﾙ対応
					/// ﾌｧﾝｸｼｮﾝｷｰでの書き込みがあった場合は、書き込みから処理させる
					int iRet = PNLKeyDown(hWnd, uParam, KEYMETHOD_BCR_FK, pprwGlobal);	//[NSV830A]
					short sType=(iRet == LOCAL_WRITE_GO) ? 1:0;								// Local Device書込み実施かどうか
					PNLMessTimerProc(pprgGlobal->getframewindow(), pprwGlobal,sType);		// [NSV620]書込み済みなので描画から
				} else {
					if(uParam < 0x20){		// 00.9.28 K.Konomi Barcode readerからのEnter入力
						if(PNLKeyDown(hWnd, uParam, KEYMETHOD_BCR_FK, pprwGlobal) > 0)	{	// Ver3		//[NSV830A]
							PNLMessTimerProc(pprgGlobal->getframewindow(), pprwGlobal,0);	// [NSV620]書込み済みなので描画から
						}
					} else {
						PNLChar(hWnd, uParam, KEYMETHOD_BCR_FK, pprwGlobal);	//[NSV830A]
					}
				}
			}
			return;
			/* バーコードのピリピリ対策でUPメッセージも処理する 2000.12.07 */
			
		case WIN_MSG_KEY_UP:
			nBarCode = 0;
			if(pprwGlobal){
				/// @todo 5. 2008.07.25 NSV810:NS15ｱﾅﾛｸﾞﾀｯﾁﾊﾟﾈﾙ対応
				uParam = message->winkey.keysym;
				if(uParam & 0xff00) {
					if(PNLKeyUp(hWnd, uParam, 0, pprwGlobal) > 0)	{
						/// ﾌｧﾝｸｼｮﾝｷｰ処理実行された場合、書き込み処理実施
				PNLMessTimerProc(pprgGlobal->getframewindow(), pprwGlobal,1);		// Local Device書込み実施
					}
				} 
			}
			return;

		case WIN_MSG_DESTROY:
			return;
			
		case WIN_MSG_PTR:
			
			if(pprwGlobal){
				/// todo 5. [NSV810]NS15タッチ移動メッセージ処理を行う
				/// WM_CLOSE時はすぐにユーザメッセージを実施する
				if((message->any.type&0xff000000) == WM_CLOSE){
					break;
				}
				//[NSV3 Porting] check for button press while moving touch/mouse
				if(bBtnPressCnfrm){
//======================================================
// [NSV3 Porting] reseting Screen Saver release count
//======================================================
#ifdef _LINUX
				dScrnReleaseCnt = 0;
				//Added to check whether screen saver is activated or not
				//if screen saver is activated and drag event is present then
				//return else continue to execute next
				if ( wincmn->getfScreenSaver() == 2 )
					return;
#endif/*_LINUX*/
				lParam = MAKELONG(message->winptr.position.x, message->winptr.position.y);
//========================================================================================
// [NSV3 Porting] root window coordinates for checking overlapping popups in PNLMouseMove
//========================================================================================
#ifdef _LINUX
				lParam2 = MAKELONG(message->winptr.root_pos.x, message->winptr.root_pos.y);
				if(PNLMouseLeft(hWnd, message->winptr.wtype, lParam2, lParam,
					pprwGlobal,MOUSE_MOVE_EVENT)){
#else
				if(PNLMouseLeft(hWnd, message->winptr.wtype, 0, lParam,
					pprwGlobal,MOUSE_MOVE_EVENT)){
#endif
					PNLMessTimerProc(hWnd, pprwGlobal,0);									// 再描画から
#ifndef _LINUX
					}
#else
				}
//=====================================================
// [NSv3 Porting] added for checking Drag corners while there is no
// Parts data present in the CXDdata
//=====================================================
#ifdef _LINUX
				else{
					CheckTouchDragOnCorners(pprwGlobal,lParam2, lParam);
				}
#endif/*_LINUX*/
#endif
				}
				//[NSV3 Porting] porting bor screensaver release with mouse move
				else{
					dScrnReleaseCnt++;
					//confirming the screen release is done by only mouse pointer move
					if(dScrnReleaseCnt >= MAX_SCRNRLEASE_CNT){
						if ( wincmn->getfScreenSaver() == 2 ) {
							wincmn->setfScreenSaver(1);
							time(wincmn->getpStartTime());
						}
						dScrnReleaseCnt = 0;
					}
				}
			}
			return;

		default :
			break;
		}
	}
	
	/************************************************************************************/
	/*  ユーザーメッセージ処理															*/
	/************************************************************************************/
	if((message->any.type&0xff000000)) {
		// 00/08/13 mod by naka (S) : パラメータ全てキューイングするように変更
		if(!WinEmuReadParam( hWnd, message->any.type, &uParam, &lParam))
			return;
		// 00/08/13 mod by naka (E)
		TRACE0(("ChildWndProc type=0x%x(0x%x)\n",
			message->any.type, message->any.type&0xff000000));
		TRACE0(("msg=0x%X,uParam=0x%X, lParam=0x%X \n",
			(message->any.type & 0xff000000), uParam, lParam));
	} else {
		return;
	}

	TRACE16(("PNLChildWndProc:switch ((message->any.type(%d)&0xff000000))\n", message->any.type));

	switch ((message->any.type&0xff000000))
	{
	case WM_CREATE:
		
		#ifdef _CHK_MEM	/* memoryの空き容量を算出 */
		get_free_mem_all( "Child WM_CREATE(S)" );
		#endif
		
		//	ウィンドウ毎のグローバルデータメモリの確保
#ifndef _LINUX
		memmove(&ul, (void *)lParam, sizeof(void *));
#endif// _LINUX

		pprwGlobal = (PPANEL_RUN_WINDOW)calloc(1,sizeof(PANEL_RUN_WINDOW));
		if ( pprwGlobal == NULL )
		{
			//	メモリ不足
			pprwGlobal->setonerrormes(1);	//	通信エラーダイアログ表示中
			PNLFrameContinIDUlong(((PPANEL_RUN_WINDOW)lParam)->getrunglobal(), 
				IDS_OUTOF_MEMORY, PLACE_WINDOW_GLOBAL);
			TRACE16(("PNLChildWndProc:memoryNG\n"));
			return;
		}
		
#ifdef _LINUX
		memmove(pprwGlobal, (void *)lParam, sizeof(PANEL_RUN_WINDOW));
#else//_LINUX
		memmove(pprwGlobal, (void *)ul, sizeof(PANEL_RUN_WINDOW));
#endif//_LINUX
		
		pprwGlobal->setwnd(hWnd);
		
#ifndef _LINUX
		pprgGlobal = pprwGlobal->pprwGlobal;
#endif//!_LINUX
		
		pprwGlobal->getrunglobal()->setrunwindow(pprwGlobal);
		
		pprgGlobal->setchildrunwindow(pprwGlobal->getwindowid(), pprwGlobal);
//=======================================
//[NSV3 Porting]
//made window creation flag to false for indication
//of completion of processing of window creation posted message
//=======================================
#ifdef _LINUX		
		wincmn->setWinCreateStatus(false);
#endif/*_LINUX*/		
		pprgGlobal->setmodalwindow(NULL);
		TRACE9(("Reset hModalHwnd(1139) \n"));
		if(pprwGlobal->getwindowid() > 0 && !pprwGlobal->getpfgpage()->nModeless){
			pprgGlobal->setmodalwindow(hWnd);
			TRACE9(("Set hModalHwnd(1144) hWnd=%p\n",hWnd));
		}
		/*----------------------------------------------------------------------
		/// システムメニューは、モーダルウィンドウにする 
		------------------------------------------------------------------------*/
		if( pprwGlobal->getcrntpage()>=SYS_MENU_PAGE) {
			TRACE9(("Set hModalHwnd（SysMenu） hWnd=%p\n",hWnd));
			pprgGlobal->setmodalwindow(hWnd);
		}
		
		if(pprwGlobal->getwindowid() > 0 ){		// popup を topに
			
			SetWindowPos(hWnd,HWND_TOP,0,0,0,0,SWP_NOMOVE | SWP_NOSIZE);
			pprwGlobal->setpvmmsg(NULL);
			//	通信・描画の開始
			TRACE3(("PNLPageStart nWindowID=%d\n", pprwGlobal->getwindowid()));
			if ( PNLPageStart(pprwGlobal,FALSE) != 1 )
				return;						//	終了
			
			//	新しいページを共有メモリに通知
			if(pprwGlobal->getwindowid()-1 < PANEL_SYSCW_POPPAGE2-PANEL_SYSCW_POPPAGE){
				/* 2000.10.7 s.nakamura BCD変換処理を追加	*/
				if (pprwGlobal->getcrntpage() < IDOL_PANEL_NO) {
					// 2004-04-27	$SWのBCD／バイナリ対応
					wNum = pprwGlobal->getcrntpage();
					PNLCnvSWBcdBin(pprgGlobal, TYPE_POPUP, CNVTYPE_BIN2BCD, &wNum);
					TRACE0((">>>CHILD(3) "
						"pprwGlobal->getcrntpage()=%d wNum = %X\n",
						pprwGlobal->getcrntpage(), wNum));
					if ( PNLSetCWWord(pprgGlobal, 
						pprgGlobal->getprojectdata()->pnlSystem.lCW + PANEL_SYSCW_POPPAGE+pprwGlobal->getwindowid(), wNum, nPC) == -1 ) {
						return;						//	終了
					}
				}
				
			}
			
			//	現在すでに読んでいるデータをセット
			PNLSetDataAllPage(hWnd, pprwGlobal);
			
			/// todo 3.ﾓｰﾀﾞﾙﾎﾟｯﾌﾟｱｯﾌﾟ画面表示時、すべての画面に対して強制OFF通知処理実施
			/* APT04-050 ﾎﾟｯﾌﾟｱｯﾌﾟｳｨﾝﾄﾞｳ表示前に必ず強制OFF通知するのでSelectPageに移動 */
			///PNLEventClearCheck(hWnd, pprgGlobal, pprwGlobal, 1 );
			
		} else {
			pprwGlobal->setpvmmsg((PPANEL_VLK_MSG)malloc(sizeof(PANEL_VLK_MSG)));
			if(pprwGlobal->getpvmmsg() == NULL){
				PNLFrameContinIDUlong(pprgGlobal, IDS_OUTOF_MEMORY,PLACE_WINDOW_GLOBAL);
				return;						//	終了
			}
			pprwGlobal->setpvmmsgdata(0);
			//	通信バッファ排他セマフォを作成する
			pprwGlobal->getpvmmsg()->hRxTxCM = CreateMutex(NULL, (BOOL)TRUE, NULL);
			if ( pprwGlobal->getpvmmsg()->hRxTxCM == (HANDLE)NULL ){
				//	セマフォの作成に失敗
				ulRet = GetLastError();
				pprwGlobal->setonerrormes(1);	//	通信エラーダイアログ表示中
				PNLFrameContinID(pprgGlobal, IDS_MUTEX_ERR);
				return;						//	終了
			}
			
			//	受信データ保管バッファ排他セマフォを作成する
			pprwGlobal->getpvmmsg()->hVal = CreateMutex(NULL, (BOOL)TRUE, NULL);
			if ( pprwGlobal->getpvmmsg()->hVal == (HANDLE)NULL ){
				//	セマフォの作成に失敗
				ulRet = GetLastError();
				pprwGlobal->setonerrormes(1);	//	通信エラーダイアログ表示中
				PNLFrameContinID(pprgGlobal, IDS_MUTEX_ERR);
				return;						//	終了
			}
			
			//	CMとの接続を開始
			if ( PNLConnectCM(pprwGlobal, nCM, nPC) != 1 )
				return;	//	終了
#ifndef NB_V1 //デバック用:有効化するとエラー発生
			TRACE0(("PNLPageStart root=%p win=%p, gfx=%p!!\n",
				pprwGlobal->getwnd()->root, pprwGlobal->getwnd()->win,
				pprwGlobal->getwnd()->gfxdev));
#endif				
			//	通信・描画の開始
			TRACE3(("PNLPageStart nWindowID=%d\n", pprwGlobal->getwindowid()));
			if ( PNLPageStart(pprwGlobal,TRUE) != 1 )
				return;						//	終了
			
			/*KIMURA 2001/12/18 通信１サイクル待つ start */
			//通信１サイクルフラグ初期化
			Init1CycleFlags();
			/* 通信しない場合があるので初期化直後にチェックする 2002.04.07 T.Shimizu */
			if( Chk1CycleFlags() ){
				pprgGlobal->setcompletefirstdraw(TRUE);
			}
			/*KIMURA 2001/12/18 通信１サイクル待つ end */
			/* 2000.10.7 s.nakamura BCD変換処理を追加	*/
			/* ﾕｰｻﾞ画面のみ$SW0への書込み対応とする */
			if (pprwGlobal->getcrntpage() < IDOL_PANEL_NO) {
				// 2004-04-27	$SWのBCD／バイナリ対応
				wNum = pprwGlobal->getcrntpage();
				PNLCnvSWBcdBin(pprgGlobal, TYPE_DISP, CNVTYPE_BIN2BCD, &wNum);
				TRACE0((">>>CHILD(2) "
					"pprwGlobal->getcrntpage()=%d wNum = %X\n",
					pprwGlobal->getcrntpage(), wNum));
				if ( PNLSetCWWord(pprgGlobal, 
					pprgGlobal->getprojectdata()->pnlSystem.lCW + PANEL_SYSCW_PAGEOUT, wNum, nPC) == -1 ) {
					return;						//	終了
				}
			}
			
			
			TRACE0(("PNLSetDataAllPage!! timer=%d\n",
				pprgGlobal->getcomminterval()));
			//	現在すでに読んでいるデータをセット
			PNLSetDataAllPage(hWnd, pprwGlobal);
			
#ifndef _STOP_TIMER
			SetTimer(hWnd, PAGE_TIMER, pprgGlobal->getcomminterval(), NULL);
#endif
		}
		
		TRACE0(("PNLSetWindowsTitle Set\n"));
		//	ウィンドウタイトルセット
		PNLSetWindowTitle(pprgGlobal);
		
		TRACE0(("WM_CREATE END nNoTitleBar=%d!!!\n",
			pprwGlobal->getpfgpage()->nNoTitleBar));
#ifndef _LINUX
		break;
#endif /* _LINUX */
		
	case WM_PAINT:
		if(!pprwGlobal) break;
		if(wincmn->getnLockMsgExpose()){			// 00.11.21 K.Konomi Page切り替え時のPopup強制Close後にWM_PAINTまで描画しないようにする。ここで解除
			wincmn->setnLockMsgExpose(FALSE);
		}
		TRACE0(("WM_PAINT dispflag=%d P%d\n",
			pprwGlobal->getondispok(), pprwGlobal->getcrntpage()));
		//	描画
		if ( pprwGlobal->getondispok() == 0 )
		{
#ifdef	 _LINUX
			GetClientRect(hWnd, &rectClip);
			PNLGetAgs(pprwGlobal);
			if(pprwGlobal->getgsGlobal()){
				rect r;
				PNLRect2GenRect( &rectClip, &r );
				draw_rect(pprwGlobal->getgsGlobal(), &r, 0, 0, 0, 0, agsREP);
			}
#else
			//	画面表示OKでない
			hdc = BeginPaint(hWnd, &ps);
			Rectangle(hdc, 0, 0,pprwGlobal->getchildclientwidth(), 
				pprwGlobal->getchildclientheight());
			EndPaint(hWnd, &ps);
#endif // _LINUX
		}
		
		if ( pprwGlobal->getondispok() == 1 )
		{
#ifdef	 _LINUX
			if(uParam == 1){		// 00.9.20 K.Konomi InvalidateRectにて再描画エリアの指定あり
				if(wincmn->getinvalidateRectFlag()==0)
					break;	// 00.11.23 K.Konomi すでに表示済み
				memcpy(&rectClip,wincmn->getinvalidateRectaddr(),sizeof(RECT));
				if(wincmn->getinvalidateRectFlag()==2){	// 2回連続してPostされたため2回目の位置をシフトしておく
					wincmn->copyinvalidateRectpointer(wincmn->getinvalidateRectaddr2());
					wincmn->setinvalidateRectFlag(1);
				} else {
					wincmn->setinvalidateRectFlag(0);
				}
			} else {
				GetClientRect(hWnd, &rectClip);
			}
			if(pprwGlobal->getwindowid() && !pprwGlobal->getpfgpage()->nNoTitleBar){
				rectClip.left += GetSystemMetrics(SM_CXFRAME);
				rectClip.top += GetSystemMetrics(SM_CYMINIMIZED);
				rectClip.right -= GetSystemMetrics(SM_CXFRAME);
				rectClip.bottom -= GetSystemMetrics(SM_CYFRAME);
				// 00.10.13 K.Konomi 補正
				if(rectClip.left < GetSystemMetrics(SM_CXFRAME))
					rectClip.left = GetSystemMetrics(SM_CXFRAME);
				if(rectClip.top < GetSystemMetrics(SM_CYMINIMIZED))
					rectClip.top = GetSystemMetrics(SM_CYMINIMIZED);
				/* DB5577:ﾎﾟｯﾌﾟｱｯﾌﾟを移動した時に１ﾄﾞｯﾄ再描画範囲がずれるのでrectClipの補正を削除 */
				/*        背景描画処理(PNLDispBak)の補正も削除しﾃｽﾄﾗﾝとあわせた                   */
				if(rectClip.right >= pprwGlobal->getpfgpage()->nXScreen+GetSystemMetrics(SM_CXFRAME))
					rectClip.right = pprwGlobal->getpfgpage()->nXScreen+GetSystemMetrics(SM_CXFRAME);
				if(rectClip.bottom >= pprwGlobal->getpfgpage()->nYScreen+GetSystemMetrics(SM_CYMINIMIZED))
					rectClip.bottom = pprwGlobal->getpfgpage()->nYScreen+GetSystemMetrics(SM_CYMINIMIZED);
			}
			if(uParam != 1){
				pprwGlobal->setchildclientwidth(rectClip.right - rectClip.left);
				pprwGlobal->setchildclientheight(rectClip.bottom - rectClip.top);
			}
#else
			//	画面表示OK
			hdc = BeginPaint(hWnd, &ps);
			GetClipBox(hdc, &rectClip);
			EndPaint(hWnd, &ps);
#endif // _LINUX
			
			//	画面表示OKなので部品を表示
			rectClip.left = rectClip.left + pprwGlobal->getviewHscrollpos();
			rectClip.top = rectClip.top + pprwGlobal->getviewVscrollpos();
			rectClip.right = rectClip.right + pprwGlobal->getviewHscrollpos();
			rectClip.bottom = rectClip.bottom+pprwGlobal->getviewVscrollpos();

#ifdef NB_V1 //デバック用			
			TRACE0(("PNLDispAllPage(WM_PAINT)"
				" hWnd=%p win=(%p),(%d,%d)(%d,%d) P%d\n",
				hWnd, hWnd->win,
				rectClip.left  ,
				rectClip.top   ,
				rectClip.right ,
				rectClip.bottom, pprwGlobal->getcrntpage()));
#else //有効化するとエラー発生
			TRACE0(("PNLDispAllPage(WM_PAINT)"
				" hWnd=%p win=%p(%p),(%d,%d)(%d,%d) P%d\n",
				hWnd, hWnd->now_win,hWnd->win,
				rectClip.left  ,
				rectClip.top   ,
				rectClip.right ,
				rectClip.bottom, pprwGlobal->getcrntpage()));
#endif
			/// Page切換時、InvalidateRect関数が呼ばれ、強制描画がタイマより先に動くため、こちらにも初回描画処理入れる
			/// todo . [NSV810] NS15 画面切換性能改善：枠優先描画の場合、WM_PAINTが先に上がるため、ここでTIMERの初回描画と同じ処理にしておく
			if( pprwGlobal->getDrawStatus() == DRAWSTATUS_PREFERENCEDRAW_1ST
				|| pprwGlobal->getDrawStatus() == DRAWSTATUS_SYSTEMPOPUP_1ST
				|| pprwGlobal->getDrawStatus() == DRAWSTATUS_POPUP_1ST
				|| pprwGlobal->getDrawStatus() == DRAWSTATUS_PREFERENCEDRAW_2ND ){
				///[NSV820]画面切換性能改善:PNLSelectPage()の枠優先描画と同じ処理を行う。
				if( pprwGlobal->getDrawStatus() == DRAWSTATUS_PREFERENCEDRAW_2ND ){
					pprwGlobal->setDrawStatus(DRAWSTATUS_PREFERENCEDRAW_FORCEUPDATE);
				}
				PNLGetAgs(pprwGlobal);
				pprwGlobal->getgsGlobal()->do_offscreen = 1;
				GsLockDctx(pprwGlobal->getgsGlobal(), 1, rectClip.left, rectClip.top, rectClip.right - rectClip.left+1, rectClip.bottom - rectClip.top + 1);
				PNLDispAllPage(hWnd, pprwGlobal, DRAW_ALL, &rectClip);
				GsUnlockDctx(pprwGlobal->getgsGlobal());
			}else if( pprwGlobal->getDrawStatus() == DRAWSTATUS_DRAW_1ST || pprgGlobal->getcompletefirstdraw() ) {
				PNLDispAllPage( hWnd, pprwGlobal, DRAW_ALL, &rectClip);
			}
			return;
		}
		
#ifndef _LINUX
		// 画面表示OKでないとき何か不具合があり、意図的に下にいくようにしたのだろうか？？？？？
		break;
#endif

	case WM_LBUTTONDOWN:				//	左クリックダウン
	case WM_USER_ONDELAY:				//	ONディレイ
		pprwGlobal->setmouseevent(0);
		TRACE0(("↓---------- WM_LBUTTONDOWN "
			"uParam=%d,lParam=%x(x=%d,y=%d)------↓\n",
			uParam, lParam,LOWORD(lParam),HIWORD(lParam)));
#ifdef _LINUX
#ifndef NB_V1  // #241 最終的には必要な処理だと思うが暫定的に無効化する 
	
		//	イベント無監視時間に現在時間セット
		_os_getime( &pprgGlobal->getlastevent()->time, &pprgGlobal->getlastevent()->tick );
		if(pprwGlobal->getonevent()){	// 00.10.9 K.Konomi 再入禁止
			break;
		}

		wincmn->setnNoCheckStartInput(TRUE);		// 00.11.23 K.Konomi SetFocus時は2点押しチェックをしない
		if(PNLMouseLeft(hWnd, WIN_MSG_BUTTON_DOWN, uParam, lParam, pprwGlobal, MOUSE_ON_EVENT)){
			PNLMessTimerProc(hWnd, pprwGlobal,1);		// Local deice write
		}
		wincmn->setnNoCheckStartInput(FALSE);		// 00.11.23 K.Konomi SetFocus時は2点押しチェックをしない
		// 00.9.10 K.Konomi Event内のMsgBoxなどから戻った時はButton upをここからpostする
		if(wincmn->getuiEventChkTbl(0) & TOUCH_ON_EVENT_POST){
            // V400_25 ｼｽﾃﾑﾀﾞｲｱﾛｸﾞ表示中は表示元部品を強制OFFしてはいけない 2003.01.30 T.Shimizu
			if(hWnd == wincmn->getChild_Dataaddr(SYS_DLG_NO)->child_hwnd){
				break;
			}
			wincmn->setuiEventChkTbl(0, 0);
			int j;
			for(j=0;j<MSG_WIN_NO;j++){
				if(wincmn->getChild_Dataaddr(j)->child_hwnd == (HWND)wincmn->getuiEventChkTbl(3)){
					TRACE3(("post up1 %d[%d:%d]\n",
						j, wincmn->getuiEventChkTbl(1),
						wincmn->getuiEventChkTbl(2)));
					if(wincmn->getuiEventChkTbl(1)==0xffff && wincmn->getuiEventChkTbl(2)==0xffff){
						// 数値ダイアログを強制的に閉じる
						PostMessage((HWND)wincmn->getuiEventChkTbl(3),WM_CLOSE,NULL,NULL);
					} else {
						/* APT02-006 PostMessageの場合、連打によりOFFイベントが別のONイベントの後になるため */
						/* SendMessageに置き換えてWM_LBUTTON_UPを発行する 2002.05.27 T.Shimizu              */
						SendMessage((HWND)wincmn->getuiEventChkTbl(3),WM_LBUTTONUP,MK_LBUTTON,
							(wincmn->getuiEventChkTbl(2) << 16)+wincmn->getuiEventChkTbl(1) | 0x80000000);
					}
					break;
				}
			}
		}
		/// todo 2005.06.20 V6.22不具合見直し時に発見した不具合対応(上記同様箇所反映)
		/* APT04-053 ﾀｯﾁできなくなる件の対策 */
		/* ｲﾍﾞﾝﾄﾌﾗｸﾞがEVENT_POSTで無ければｳｨﾝﾄﾞｳの表示はされて無いのでｸﾘｱする */
		if(wincmn->getuiEventChkTbl(0) == TOUCH_ON_EVENT_SET){
			wincmn->setuiEventChkTbl(0, 0);
		}

#endif
#else /* _LINUX */

		MSG mTemp;
		while(1){
			if( !PeekMessage( &mTemp, hWnd, WM_LBUTTONDOWN, WM_LBUTTONDOWN, PM_REMOVE ) ){
				break;
			} 

			bMessage = TRUE;
			memcpy( &msg,&mTemp,sizeof(MSG));
			if( PeekMessage( &mTemp, hWnd, WM_LBUTTONDOWN, WM_LBUTTONDOWN, PM_NOREMOVE ) ){
				PeekMessage( &mTemp, hWnd, WM_LBUTTONUP, WM_LBUTTONUP, PM_REMOVE );
			}
		}
		//	イベント無監視時間に現在時間セット
		bMessage = FALSE;
		GetSystemTime(&stNow);
		SystemTimeToFileTime(&stNow, &pprgGlobal->ftLastEvent);
		
		if( bMessage ){
			if(PNLMouseLeft(hWnd, msg.message, msg.wParam, msg.lParam, pprwGlobal,MOUSE_ON_EVENT)){
				PNLMessTimerProc(hWnd, pprwGlobal,1);		// Local deice write
			}
		}else{
			if(pprwGlobal->getonevent()){	// 00.10.9 K.Konomi 再入禁止
				break;
			}
			if(PNLMouseLeft(hWnd, WIN_MSG_BUTTON_DOWN, uParam, lParam, pprwGlobal, MOUSE_ON_EVENT)){
				PNLMessTimerProc(hWnd, pprwGlobal,1);		// Local deice write
			}
		}

#endif /* !_LINUX */
		break;

	case WM_LBUTTONUP:					//	左クリックアップ
	case WM_USER_OFFDELAY:				//	ONディレイ
		//	イベント無監視時間に現在時間セット
		TRACE0(("↑---------- WM_LBUTTONUP "
			"uParam=%d,lParam=%x(x=%d y=%d) nOnEvent=%d------↑\n",
			uParam, lParam,
			LOWORD(lParam), HIWORD((lParam&0x7fffffff)),
			pprwGlobal->getonevent()));
#ifdef _LINUX
		_os_getime( &pprgGlobal->getlastevent()->time, &pprgGlobal->getlastevent()->tick );
#else /* _LINUX */
		GetSystemTime(&stNow);
		SystemTimeToFileTime(&stNow, &pprgGlobal->ftLastEvent);
#endif /* _LINUX */
		/// todo 5. [APT08-035] OFFディレイの場合、ここで中断してしまうと、ON残りしてしまうので、通すことにする
		if((message->any.type&0xff000000)!=WM_USER_OFFDELAY) {
			if(pprwGlobal->getonevent() && (lParam & 0x80000000)==0){	// 00.10.9 K.Konomi 再入禁止
				// lParamのMSB=1の時はMsgBox等を閉じた時の強制OFF要求のためPNLMouseLeftをcallしOn counterのクリアをする
				break;
			}
		}
		wType = ( message->any.type&0xff000000 == WM_USER_OFFDELAY ) ? MOUSE_OFF_DELAY : MOUSE_OFF_EVENT;
		if(PNLMouseLeft(hWnd, WIN_MSG_BUTTON_UP, uParam, lParam, pprwGlobal, wType))
			PNLMessTimerProc(hWnd, pprwGlobal,1);	// Local deice write
		break;
		
	case WM_CLOSE:

		#ifdef _CHK_MEM	/* memoryの空き容量を算出 */
		get_free_mem_all( "Child WM_CLOSE(S)" );
		#endif

		/* APT01-187 nOnEventがONの間はポップアップ画面のクローズをしない 2001.11.3 T.Shimizu↓ */
#ifdef _LINUX
		for (int nPopNo=1 ; nPopNo <= MAX_CHILD_WIN ; nPopNo++) {
			if( (pprgGlobal->getchildrunwindow(nPopNo) ) &&
				(pprgGlobal->getchildrunwindow(nPopNo)->getwnd() == hWnd) ){
				if ( pprgGlobal->getchildrunwindow(nPopNo)->getonevent() ){
					return;
				}
			}
		}
#endif /* _LINUX */
		/* APT01-187 nOnEventがONの間はポップアップ画面のクローズをしない 2001.11.3 T.Shimizu↑ */
		
		if(pprgGlobal->getframewindow() != pprgGlobal->getmessagewindow() || pprgGlobal->getlockquit() || 
			(pprwGlobal->getonevent() == 1 && pprgGlobal->getkeypadwindow()) ||
			pprgGlobal->getdatetimewindow()){
			/* -----------------------------------------------------------------
			/// 00.7.29msgbox,tenkey等ダイアログ表示中の終了要求は無視
			--------------------------------------------------------------------*/
			if(wincmn->getChild_Dataaddr(TKEY_WIN_NO)->child_hwnd == hWnd){
			/*--------------------------------------------------------------
			/// 00.9.10 K.Konomi 数値ダイアログのエラーメッセージ表示時は記憶しておいて後で閉じる
			/// 00.10.2 K.Konomi Message 関係不具合が直ったのでそのまま閉じる処理にする。
				----------------------------------------------------------------*/
				TRACE0(("Dialog close(WM_CLOSE)\n"));
				
			} else {
				TRACE0(("WM_CLOSE canceled(%x:%x)\n",
					pprgGlobal->getframewindow(), pprgGlobal->getmessagewindow()));
				return;
			}
		}
#ifdef _LINUX
		/*----------------------------------------------------------------------
		/// 00.10.4 K.Konomi システムメニューの時はクリアしない
		------------------------------------------------------------------------*/
		if(pprgGlobal->getchildrunwindow(0)->getcrntpage() < IDOL_PANEL_NO){
		/* 2001.12.19 mod by S.Nakata : APT01-156不具合修正 
		システムメニューから戻ると、画面０になってしまう不具合修正
		（仮想キーを閉じる場合は、再設定してはいけない）
			*/
			/* システムメニュー画面内で戻り先がセット済みの時は再設定しない */
			if ( wincmn->getnNowPage() > IDOL_PANEL_NO && wincmn->getnBackPage() < IDOL_PANEL_NO ) {
				;
			} else {
				wincmn->setnBackPage(-1);
				wincmn->setnNowPage(-1);
				if(pprwGlobal->getwindowid() > 0){	// popupを閉じる時はベース画面番号をセットしておく
					wincmn->setnBackPage(pprgGlobal->getchildrunwindow(0)->getcrntpage());
					wincmn->setnNowPage(pprgGlobal->getchildrunwindow(0)->getcrntpage());	// 00.11.1 K.Konomi 0pageに戻れなくなる
				}
			}
		}
#endif /* _LINUX */
		if(pprwGlobal->getwindowid() == 0){
			//	タイマを終了
			KillTimer(hWnd, PAGE_TIMER);
			// NSV6:ﾗﾝ終了処理対応 VECデータの開放(AGSWINDOW_SYSが必要なため)
			IPSSVECTBL_free();
		}
		/*----------------------------------------------------------------------
		/// popup windowを閉じる時にどのwindowにfocusを当てるかの処理を行う
		------------------------------------------------------------------------*/
		if(pprwGlobal->getwindowid() > 0){	
			nFound=FALSE;
#ifdef _LINUX
			TRACE0(("h=%X  ",hWnd));
			TRACE_LOOP0(kk, 0, 9,
				("[%d:%X]",
				kk, wincmn->getChild_Dataaddr(kk)->child_hwnd));
			TRACE0(("\n"));
			if(wincmn->getChild_Dataaddr(SYS_DLG_NO)->nstatus == WINDISP_ON && wincmn->getChild_Dataaddr(TKEY_WIN_NO)->child_hwnd == hWnd) {
				// ﾊﾟｽﾜｰﾄﾞ入力時のテンキーダイアログを閉じる時は元のDialogにﾌｫｰｶｽを当てる
				nFound = TRUE;
				SetForegroundWindow(wincmn->getChild_Dataaddr(SYS_DLG_NO)->child_hwnd);
			} else if(wincmn->getChild_Dataaddr(SYS_DLG_NO)->nstatus == WINDISP_ON && wincmn->getChild_Dataaddr(FKEY_WIN_NO)->child_hwnd == hWnd) {
				// 00.11.24 K.Konomi 数値入力中のﾊﾟｽﾜｰﾄﾞ入力時のテンキーダイアログを閉じる時は元のDialogにﾌｫｰｶｽを当てる
				nFound = TRUE;
				SetForegroundWindow(wincmn->getChild_Dataaddr(SYS_DLG_NO)->child_hwnd);
			} else if(wincmn->getChild_Dataaddr(FKEY_WIN_NO)->child_hwnd == hWnd && wincmn->getChild_Dataaddr(TKEY_WIN_NO)->child_hwnd) {	// 00.11.21 K.Konomi 元のダイアログが存在しているときのみ
				// 漢字テンキーダイアログを閉じる時は元の文字Dialogにﾌｫｰｶｽを当てる
				nFound = TRUE;
				SetForegroundWindow(wincmn->getChild_Dataaddr(TKEY_WIN_NO)->child_hwnd);
				pprgGlobal->setmodalwindow(wincmn->getChild_Dataaddr(TKEY_WIN_NO)->child_hwnd);	// 00.10.19 K.Konomi 元の文字キーボードをmodalに
			} else if(wincmn->getChild_Dataaddr(MSG_WIN_NO)->nstatus == WINDISP_ON){
				// 00.10.2 K.Konomi MsgBoxが開いている時
				int k;
				for(k=MSG_WIN_NO+MAX_MSG_WIN-1;k>=MSG_WIN_NO;k--){
					if(wincmn->getChild_Dataaddr(k)->nstatus == WINDISP_ON) break;
				}
				if(wincmn->getChild_Dataaddr(k)->child_hwnd){
					nFound = TRUE;
					SetForegroundWindow(wincmn->getChild_Dataaddr(k)->child_hwnd);
					TRACE9(("Setforeground MsgBox %d h=%X parent=%d\n",
						k, pprgGlobal->getmodalwindow(),
						wincmn->getnModalParentID()));
					pprgGlobal->setmodalwindow(NULL);
					if(wincmn->getnModalParentID()){			// 00.10.14 K.Konomi MsgBoxの親がPopupであればmodal/modelessをチェック
						i = wincmn->getnModalParentID();
						if(pprgGlobal->getchildrunwindow(i)){
							if(!pprgGlobal->getchildrunwindow(i)->getpfgpage()->nModeless) {
								pprgGlobal->setmodalwindow(pprgGlobal->getchildrunwindow(i)->getwnd());
								TRACE9(("Set hModalHwnd(MsgBox) hWnd=%p\n", hWnd));
							}
						}
					}
				}
			} else if(wincmn->getnModalParentID()){
				// 閉じようとしているsystem modal Windowを開いた元のWindowに戻る
				i = wincmn->getnModalParentID();
				if(pprgGlobal->getchildrunwindow(i) && i != pprwGlobal->getwindowid()){	// 00.10.14 K.Konomi 自分ではない時
					nFound = TRUE;
					// APT20CB-068不具合修正 mod by S.Nakata 2002.04.10
					// システムダイアログの場合も同様にフォーカスを変えない
					if(wincmn->getChild_Dataaddr(TKEY_WIN_NO)->child_hwnd ||
						wincmn->getChild_Dataaddr(FKEY_WIN_NO)->child_hwnd ||
						wincmn->getChild_Dataaddr(SYS_DLG_NO)->child_hwnd ) {
						// 00.12.5 K.Konomi まだ文字・数値入力中につきフォーカスは変えない
						;
					} else {
						SetForegroundWindow(pprgGlobal->getchildrunwindow(i)->getwnd());
						if(!pprgGlobal->getchildrunwindow(i)->getpfgpage()->nModeless){		// 00.9.8 K.Konomi set modal window
							TRACE9(("Set hModalHwnd(TKEY) hWnd=%p\n",hWnd));
							pprgGlobal->setmodalwindow(pprgGlobal->getchildrunwindow(i)->getwnd());
						}
					}
				}
				wincmn->setnModalParentID(0);
			}
			/*------------------------------------------------------------------
			/// System Modal Windowsかどうかしらべて、そうでなければ自分の下の
			/// Windowsを前にする
			--------------------------------------------------------------------*/
			if(!nFound){	// 00.10.19 K.Konomi system modal Windowはなかったので自分の下のpopupをfrontにする
// [NSV3 Porting]
#ifndef _LINUX
				WIN_ID nID;
#else
				xw::Window nID;
#endif
				// todo 4. [APT03-081] Topｳｨﾝﾄﾞｳから探すように修正（閉じるWindowsはどけて）
				nID=pprwGlobal->getwnd()->win;						// 今閉じようとしているWindow status
//================================================================
// [NSv3 Porting] Resolved Plano-401
//================================================================
#ifndef _LINUX
				HWND hTop=GetWindow(pprwGlobal->getwnd(),GW_CHILD);	// 最前面のWindow
#else
				HWND hTop= GetForegroundWindow();
#endif/*_LINUX*/
				if( hTop ) {
NEXT_FOUND:
				for(i = pprgGlobal->getmaxopen(); i > 0 ; i--){
					if( pprgGlobal->getchildrunwindow(i) ) {
						if( hTop->win != nID && 
							hTop->win == pprgGlobal->getchildrunwindow(i)->getwnd()->win){
							nFound = TRUE;
							SetForegroundWindow(hTop);
							if(!pprgGlobal->getchildrunwindow(i)->getpfgpage()->nModeless) {
								pprgGlobal->setmodalwindow(pprgGlobal->getchildrunwindow(i)->getwnd());
							} else {
								pprgGlobal->setmodalwindow(NULL);
							}
							break;
						}
					}
				}
				if( !nFound ){
//================================================================
// [NSv3 Porting] Resolved Plano-401
// Assigned NULL since GetWindow() returns null for GW_HWNDPREV
//================================================================
#ifndef _LINUX
					hTop=GetWindow(hTop,GW_HWNDPREV);
#else
					hTop=NULL;
#endif/*_LINUX*/
					if(hTop != NULL && hTop->win != pprgGlobal->getchildrunwindow(0)->getwnd()->win ){
						goto NEXT_FOUND;		// 下のWindowを確認
					}
				}
				}
				if(!nFound){
					pprgGlobal->setmodalwindow(NULL);
					// 00.9.20 K.Konomi popupが無くなったので今のﾍﾞｰｽ画面を履歴へセットする
					// 00.11.1 K.Konomi popupは登録しないので不要
#ifndef _LINUX
					win_set_focus(pprgGlobal->getchildrunwindow(0)->getwnd()->win);
#else
					pprgGlobal->getchildrunwindow(0)->getwnd()->win.SetFocus();
#endif
				}
				nFound = TRUE;
			}
#endif /* OS9000 */
			if(!nFound){	// system modal WindowはなかったのでTableの自分より後を探す   *** OS9000ではとおらない
				for(i = pprwGlobal->getwindowid() + 1; i < pprgGlobal->getmaxopen(); i++){
					if(pprgGlobal->getchildrunwindow(i)){
						nFound = TRUE;
						SetForegroundWindow(pprgGlobal->getchildrunwindow(i)->getwnd());
						if(!pprgGlobal->getchildrunwindow(i)->getpfgpage()->nModeless) {		// 00.9.8 K.Konomi set modal window
							pprgGlobal->setmodalwindow(pprgGlobal->getchildrunwindow(i)->getwnd());
							TRACE9(("Set hModalHwnd(ModalHwnd 1877) hWnd=%p\n",
								pprgGlobal->getmodalwindow()));
						}
						break;
					}
				}
			}
			if(!nFound){	// 自分より後ろにWindowはなかったのでTableの自分より前を探す	*** OS9000ではとおらない
				for(i=pprwGlobal->getwindowid()-1;i>0;i--){
					if(pprgGlobal->getchildrunwindow(i)){
						nFound = TRUE;
						SetForegroundWindow(pprgGlobal->getchildrunwindow(i)->getwnd());
						if(!pprgGlobal->getchildrunwindow(i)->getpfgpage()->nModeless) {		// 00.9.8 K.Konomi set modal window
							pprgGlobal->setmodalwindow(pprgGlobal->getchildrunwindow(i)->getwnd());
							TRACE9(("Set hModalHwnd(!nFound2 1892) hWnd=%p\n",
								pprgGlobal->getmodalwindow()));
						}
						break;
					}
				}
				if(!nFound){
					pprgGlobal->setmodalwindow(NULL);
					// 00.9.20 K.Konomi popupが無くなったので今のﾍﾞｰｽ画面を履歴へセットする
					// 00.11.1 K.Konomi popupは登録しないので不要
#ifndef _LINUX
					win_set_focus(pprgGlobal->getchildrunwindow(0)->getwnd()->win);
#else
					pprgGlobal->getchildrunwindow(0)->getwnd()->win.SetFocus();
#endif /* _LINUX */
				}
			}
		}
		pprwGlobal->getrunglobal()->setrunwindow(pprwGlobal);
		/*----------------------------------------------------------------------
		/// 画面を閉じる場合はスクリーンセーバー解除 2000.10.23 
		------------------------------------------------------------------------*/
		if ( wincmn->getfScreenSaver() == 2 ) {
			wincmn->setnSysTouchCnt(0);
			wincmn->setfScreenSaver(1);
			time(wincmn->getpStartTime());
		}
		/// [NSV660] ﾛｸﾞｱｳﾄ監視用開始時刻再ｾｯﾄ
		pprgGlobal->SettsLogoutLastTime();
		/* SendMessageによりﾎﾟｯﾌﾟｱｯﾌﾟ画面をCLOSEする場合、pprwGlobalがﾍﾞｰｽのﾎﾟｲﾝﾀｰと
		なる場合があり、一旦ワークに保管するようにした */
		pprwGlobalTemp = pprwGlobal;		/* 00/11/08 add by nakata	*/
		
		//	画面終了処理
		/// APT02-007(2) PNLPageEndにパラメータを追加する(通信設定領域解放有無)
		PNLPageEnd(pprwGlobal,lParam);
		
		pprwGlobal = pprwGlobalTemp;		/* 00/11/08 add by nakata	*/
		
		//	CMとの接続を終了
		nWindowID = 0;			// 00.11.1 K.Konomi ロジック修正
		bCommRestart = FALSE;
		if(pprwGlobal){
			nWindowID = pprwGlobal->getwindowid();
			if(lParam != 1)			// 通信を再開しない時はlParam=1にて呼ばれる
				bCommRestart=TRUE;
		}
		if( pprwGlobal != 0 && pprwGlobal->getwindowid() == 0){	// base windowの時CMとの接続解除
			PNLDisconnectCM(pprwGlobal, nCM, nPC);
		}
		
		if ( pprwGlobal != NULL )
		{
			if(pprwGlobal->getwindowid() == 0){
				//	排他セマフォを開放
				if ( pprwGlobal->getpvmmsg()->hRxTxCM != (HANDLE)NULL ) {
					CloseHandle(pprwGlobal->getpvmmsg()->hRxTxCM);
				}
				//	排他セマフォを開放
				if ( pprwGlobal->getpvmmsg()->hVal != (HANDLE)NULL ) {
					CloseHandle(pprwGlobal->getpvmmsg()->hVal);
				}
				//	排他セマフォを開放
				pprwGlobal->getpvmmsg()->hRxTxCM = (HANDLE)NULL;
				pprwGlobal->getpvmmsg()->hVal = (HANDLE)NULL;
				if(pprwGlobal->getpvmmsg()) { free(pprwGlobal->getpvmmsg()); }
				//	T.Sota	フォント高速化
				/* APT20-235 フォントは１個所（ベースウィンドウ）で管理するため、*/
				/* ウィンドウ毎のフォント情報解放は不要     2002.03.11 T.Shimizu */
				if( pprgGlobal->getrunwindow()->getfonthandlebuffer() != NULL ) {
					for( i = 0; i < pprwGlobal->getfontnum(); i++ ) {
						CloseHandle( pprwGlobal->getfonthandle(i) );
					}
					free( pprgGlobal->getrunwindow()->getfonthandlebuffer() );
					pprgGlobal->getrunwindow()->setfonthandlebuffer(NULL);
				}
				if( pprgGlobal->getrunwindow()->getfontinfobuffer() != NULL ) {
					free( pprgGlobal->getrunwindow()->getfontinfobuffer() );
					pprgGlobal->getrunwindow()->setfontinfobuffer(NULL);
				}
			}
			
			pprgGlobal->setchildrunwindow(pprwGlobal->getwindowid(), NULL);
			if ( nWindowID !=0 && pprwGlobal && pprwGlobal->getcrntpage() >= IDOL_PANEL_NO && pprwGlobal->getcrntpage() != 0xffff){	// 00.9.5 K.Konomi Sysytem用popup dialogを閉じる時は最大数を減らす
				pprgGlobal->addmaxopen(-1);
			}
			TRACE0(("### CLOSE %d:%d (max=%d)###\n",
				pprwGlobal->getwindowid(), nWindowID,
				pprgGlobal->getmaxopen()));
			//	メモリを開放
			free(pprwGlobal);
			pprwGlobal = NULL;
			
			/*------------------------------------------------------------------
			/// 2000.1.26  popup window close時はモニタ再開
			--------------------------------------------------------------------*/
			if(nWindowID != 0){
			/*--------------------------------------------------------------
			///	通信・描画の開始
				----------------------------------------------------------------*/
				pprgGlobal->setrunwindow(pprgGlobal->getchildrunwindow(0));	// 2000.2.24
				if(bCommRestart){
					PNLFrameStart(pprgGlobal->getchildrunwindow(0));
				}
#ifdef _LINUX
				/*--------------------------------------------------------------
				/// 自分が前面にいる場合、モーダルモードレスフラグ確認 
				----------------------------------------------------------------*/
				/* Sony No12 ポップアップ表示中にベースを切り替えると０になってしまうので不要          */
				/*           子ウィンドウ有無チェックは直後のhModalHwndで問題無い 2001.09.29 T.Shimizu */

				TRACE9(("Set hModalHwnd(nWoindowID>0 2059) "
					"nModalParentID=%d,hModalHwnd=%p,hWnd=%p\n",
					wincmn->getnModalParentID(),
					pprgGlobal->getmodalwindow(), hWnd));

				if( pprgGlobal->getmodalwindow() == hWnd ) {
					TRACE9(("ReSet hModalHwnd(nWoindowID>0 2013)\n"));
					/*--2001.06.09 NS_V11-044,104 不具合対応----------------
					/// ポップアップ画面からテンキー等開いて閉じた場合
					/// 再度モーダルウィンドウフラグを再セットする
					--------------------------------------------------------*/
					WIN_STATUS 	w;
//[NSV3 Porting]
#ifndef _LINUX
					WIN_ID 		nID;
#else
					xw::Window nID;
#endif
					/* Sony No12 Ver1.2のモーダル対策を入れる 2001.09.29 T.Shimizu↓ */
					/* 2001.08.11 add by S.Nakata APT01-107不具合対応 */
					if( (wincmn->getChild_Dataaddr(SYS_DLG_NO)->child_hwnd &&
						wincmn->getChild_Dataaddr(SYS_DLG_NO)->nstatus == WINDISP_ON) &&
						(wincmn->getChild_Dataaddr(TKEY_WIN_NO)->child_hwnd == hWnd ||
						wincmn->getChild_Dataaddr(FKEY_WIN_NO)->child_hwnd == hWnd  ) ){
						/*  SetForegroundWindow関数ですでにﾊﾟｽﾜｰﾄﾞ入力ﾀﾞｲｱﾛｸﾞにﾌｫｰｶｽが当たって
						いるのかもしれない。そのためﾃﾝｷｰ閉じようとしているにもかかわらず
						ﾎﾟｯﾌﾟｱｯﾌﾟ画面のWindowsIDが返される */
						HWND hDlgWnd;
						hDlgWnd = wincmn->getChild_Dataaddr(SYS_DLG_NO)->child_hwnd;	// 自分の直前のWindow ID
						nID = hDlgWnd->win;	    // 自分の直前のWindow ID
					} else if( wincmn->getChild_Dataaddr(FKEY_WIN_NO)->child_hwnd == hWnd &&
						wincmn->getChild_Dataaddr(TKEY_WIN_NO)->child_hwnd) {
						/* 漢字キークローズ時もﾊﾟｽﾜｰﾄﾞ入力＋ﾊﾟｽﾜｰﾄﾞ入力キーと同様の処理実施 */
						HWND hDlgWnd;
						hDlgWnd = wincmn->getChild_Dataaddr(TKEY_WIN_NO)->child_hwnd;	// 仮想フルキー
						nID = hDlgWnd->win;	    // 仮想フルキーのWindow ID
					} else {
//[NSV3 Porting]
#ifndef _LINUX
						win_get_win_status(&w,hWnd->win);	// 今閉じようとしているWindow status
						nID = w.sib_back_of;	// 自分の直前のWindow ID
#else
						nID = hWnd->win.GetBackSibling();
#endif
					}
					if(!nID.IsNull()){
						for(i = 1; i < pprgGlobal->getmaxopen(); i++){
							if(pprgGlobal->getchildrunwindow(i) && pprgGlobal->getchildrunwindow(i)->getwnd()->win == nID){
								nFound = TRUE;
								SetForegroundWindow(pprgGlobal->getchildrunwindow(i)->getwnd());
								if(!pprgGlobal->getchildrunwindow(i)->getpfgpage()->nModeless ) {
									/* モーダル指定されている */
									pprgGlobal->setmodalwindow(pprgGlobal->getchildrunwindow(i)->getwnd());
									TRACE9(("Set hModalHwnd(nWoindowID>0 2034)\n"));
								} else {
									/* モーダル指定されていない */
									pprgGlobal->setmodalwindow(NULL);
									TRACE9(("ReSet hModalHwnd(nWoindowID>0 2039)\n"));
								}
								break;
							}
						}
					} else {
					/* 自分より下にWindowsがいないか確認し、いなければクリアー
						いる場合は、その下のWindowハンドルをセット 				*/
						pprgGlobal->setmodalwindow(NULL);
					}
					/* Sony No12 Ver1.2のモーダル対策を入れる 2001.09.29 T.Shimizu↑ */
				}
				/* Sony No12 ポップアップ表示中にベースを切り替えると０になってしまうので不要          */
				/*           子ウィンドウ有無チェックは直後のhModalHwndで問題無い 2001.09.29 T.Shimizu */
				//					}
#endif /* _LINUX */
			}
			
#ifdef _LINUX
			/* 仮想ｷｰのｳｨﾝﾄﾞｳﾊﾝﾄﾞﾙをｸﾘｱする 2003.03.26 */
			if( hWnd == wincmn->gethWndVkey() ){ wincmn->sethWndVkey(NULL); }
			
			DestroyWindow(hWnd);
			/* 表でのフォーカス移動対策 2000.08.03 */
			if (wincmn->getpprwNextCell() != NULL && wincmn->getulNextCell() != 0 ){
				/* 次のセルにパスワード設定してある場合を考慮し、           */
				/* PostMessageしてWM_CLOSEを終わらせる 2002.10.03 T.Shimizu */
				PostMessage(pprgGlobalData->getframewindow(), WM_USER_NEXTCELL, 0, (LPARAM)wincmn->getulNextCell());
			} else {
				wincmn->setpprwNextCell(NULL);	// 00.12.12 K.Konomi 表入力中以外はクリアを追加
			}
			// 00/08/19 : ダイアログクローズ用に追加
			wincmn->setnDlgFlag( wincmn->getnDlgFlag() & (~DIALOG_DISPLAYED));		// 00.11.2 K.Konomi 表示中フラグを落とす
			
			/* 00.12.14 : 移動ﾊﾝﾄﾞﾙもﾘｾｯﾄしておく */
			if(pprgGlobal->getmovewindow()){
				pprgGlobal->setmovewindow(NULL);
			}
			
			// 2003.10.24 NSV6:ベース画面終了時、フレーム画面へ終了メッセージを通知する
			if( nWindowID == 0) {
				PostMessage(pprgGlobalData->getframewindow(), WM_CLOSE, 0, 0);
			}
			
#endif//_LINUX
			
		}

		#ifdef _CHK_MEM	/* memoryの空き容量を算出 */
		get_free_mem_all( "Child WM_CLOSE(E)" );
		#endif
		break;
		
	case WM_TIMER:
		if ( uParam == PAGE_TIMER ) {
			TRACE0(("WM_TIMER Message !!!\n"));
			PNLMessTimerProc(hWnd, pprwGlobal,0);
		}
		break;
		// popup windowからはこちら
	case WM_KEYDOWN:					//	キー入力
#ifndef _LINUX	// 00/06/13 反映 (S)
		if ( prgGlobal.getcursormode() == 1){			//	もしカーソルモードなら
			POINT pt;
			GetCursorPos(&pt);
			if(uParam == VK_RETURN && prgGlobal.pprwGlobal->getoninput() == 0){
				//	スクリーン座標系からクライアント位置へ変換 
				ScreenToClient(hWnd, &pt);
				PostMessage(hWnd,WM_LBUTTONDOWN,0,pt.x+(pt.y<<16));
				return(0);
			}
			if(uParam == VK_LEFT){
				if(pt.x > 0) pt.x -= (GetKeyState(VK_CONTROL)<0)? 1:16;
				if(pt.x < 0) pt.x = 0;
				SetCursorPos(pt.x,pt.y);
				return(0);
			}
			if(uParam == VK_RIGHT){
				pt.x += (GetKeyState(VK_CONTROL)<0)? 1:16;
				SetCursorPos(pt.x,pt.y);
				return(0);
			}
			if(uParam == VK_UP){
				if(pt.y > 0) pt.y -= (GetKeyState(VK_CONTROL)<0)? 1:16;
				if(pt.y < 0) pt.y = 0;
				SetCursorPos(pt.x,pt.y);
				return(0);
			}
			if(uParam == VK_DOWN){
				pt.y += (GetKeyState(VK_CONTROL)<0)? 1:16;
				SetCursorPos(pt.x,pt.y);
				return(0);
			}
		}
#endif /* _LINUX 00/06/13 反映 (E)*/

		// [NSV830]
		if(PNLKeyDown(hWnd, uParam, KEYMETHOD_USRTSW, pprgGlobal->getrunwindow()) > 0)		// Ver3
			PNLMessTimerProc(pprgGlobal->getframewindow(), pprgGlobal->getrunwindow(),0);		// [NSV620]書込み済みなので描画から
		break;

	case WM_CHAR:						//	キー入力処理
		// [NSV830]
		PNLChar(hWnd, uParam, KEYMETHOD_USRTSW, pprgGlobal->getrunwindow());
		break;

#ifndef _LINUX
	case WM_KEYUP:					//	キー入力
		if ( prgGlobal.getcursormode() == 1 && prgGlobal.pprwGlobal->getoninput() == 0){		//	もしカーソルモードなら
			if(uParam == VK_RETURN){
				POINT pt;
				GetCursorPos(&pt);
				//	スクリーン座標系からクライアント位置へ変換 
				ScreenToClient(hWnd, &pt);
				PostMessage(hWnd,WM_LBUTTONUP,0,pt.x+(pt.y<<16));
				return(0);
			}
		}
		break;

	case WM_PAGE_MACRO:
		{
			if(pprwGlobal->getcyclicthreadquit())
				break;
			PANEL_USER_DLL udData;
			memset(&udData,0,sizeof(udData));
			udData.setprgGlobal(&prgGlobal);
			udData.setprwGlobal(pprwGlobal);
			udData.setpppdPage(pprwGlobal->getpdpage());
			udData.setwnd(hWnd);
			if(uParam == 0){		// 一定周期のマクロ(test mode)
				pprwGlobal->setduringpagemacro(1);
				IPSSCallMacroProgram(&udData,&pprwGlobal->getpfgpage()->dMacro.data[2][1],pprwGlobal->getcrntpage(),-1,IPSS_MACRO_PAGE_CYCLIC,NULL);
				pprwGlobal->setduringpagemacro(0);
			}
		}
		break;
#endif//!_LINUX
	}
}

//NSv3: [NSV3 Porting]
//Opens the Touch driver file and gets the handle of driver file
void OpenTouchDriver()
{
	using xw::Display;
    char name[256] = "Unknown";

    if ((getuid ()) != 0) {
        fprintf(stderr, "You are not root! This may not work...\n");
        return EXIT_SUCCESS;
    }

    /* Open Device */
    Touch_fd = open(EVENT_DEVICE, O_RDONLY|O_NONBLOCK);
    if (Touch_fd == -1) {
        fprintf(stderr, "%s is not a vaild device\n", EVENT_DEVICE);
        return EXIT_FAILURE;
    }

    /* Print Device Name */
    ioctl(Touch_fd, EVIOCGNAME(sizeof(name)), name);

	Display& display = Display::GetDefault();
	int scrn = DefaultScreen(display.get());
	TouchDispWidth = DisplayWidth(display.get(),scrn);
	TouchDispHeight = DisplayHeight(display.get(),scrn);

	TouchWdRatio = ((double)TouchDispWidth)/1000;
	TouchHtRatio = ((double)TouchDispHeight)/1000;

}
bool checkcorners(int x, int y)
{
	rect  		rectR;
	xw::Rect 	winstat;
	point 		ptMouse;

	ptMouse.X = x;
	ptMouse.Y = y;

	winstat.SetTop(0);
	winstat.SetLeft(0);
	winstat.SetBottom(TouchDispHeight);
	winstat.SetRight(TouchDispWidth);


	rectR.Xmin = 1; rectR.Xmax = (NSV3_TOUCH_PIC*2);
	rectR.Ymin = 1; rectR.Ymax = (NSV3_TOUCH_PIC*2);
	if ( point_in_rect(&ptMouse, &rectR) == 1) {return true; }
	/// 左下  /
	rectR.Xmin = 1; rectR.Xmax = (NSV3_TOUCH_PIC*2);
	rectR.Ymin = winstat.height-(NSV3_TOUCH_PIC*2); rectR.Ymax = winstat.height;
	if ( point_in_rect(&ptMouse, &rectR) == 1) {return true; }
	/// 右上  /
	rectR.Xmin = winstat.width-(NSV3_TOUCH_PIC*2); rectR.Xmax = winstat.width;
	rectR.Ymin = 1; rectR.Ymax = (NSV3_TOUCH_PIC*2);
	if ( point_in_rect(&ptMouse, &rectR) == 1) {return true; }
	/// 右下  /
	rectR.Xmin = winstat.width-(NSV3_TOUCH_PIC*2); rectR.Xmax = winstat.width;
	rectR.Ymin = winstat.height-(NSV3_TOUCH_PIC*2); rectR.Ymax = winstat.height;
	if ( point_in_rect(&ptMouse, &rectR) == 1) {return true; }
#ifdef NB_V1 //暫定 ：6.6のツールチェイン対応 戻り値があるのにreturnしていない
	return false;
#endif
}
/****************************************************/
/* GetCornersTouched			  		    	*/
/* Function returns the corner number where touch is present else returns -1 	*/
/* @param int	x	: X Coordinate*/
/* @param int   y	: Y Coordinate*/
/* @return 							*/
/* 			-1 : No corners are touched */
/*    otherwise: corner number touch present*/
/* @note Date(2019.07.10) [NSV3]					*/
/****************************************************/
#ifdef _LINUX
int GetCornersTouched(int x, int y)
{
	point 		ptMouse;
	xw::Rect 	winstat;
	rect  		rectR;

	ptMouse.X = x;
	ptMouse.Y = y;

	xw::Display &display = xw::Display::GetDefault();
	int nScreen = display.DefScreen();
	int dispW = DisplayWidth(display.get(),nScreen);
	int dispH = DisplayHeight(display.get(),nScreen);

	winstat.SetTop(0);
	winstat.SetLeft(0);
	winstat.SetBottom(dispH);
	winstat.SetRight(dispW);

	rectR.Xmin = 1; rectR.Xmax = (NSV3_TOUCH_PIC*2);
	rectR.Ymin = 1; rectR.Ymax = (NSV3_TOUCH_PIC*2);
	if ( point_in_rect(&ptMouse, &rectR) == 1) {return 1; }
	/// 左下  /
	rectR.Xmin = 1; rectR.Xmax = (NSV3_TOUCH_PIC*2);
	rectR.Ymin = winstat.height-(NSV3_TOUCH_PIC*2); rectR.Ymax = winstat.height;
	if ( point_in_rect(&ptMouse, &rectR) == 1) {return 2; }
	/// 右上  /
	rectR.Xmin = winstat.width-(NSV3_TOUCH_PIC*2); rectR.Xmax = winstat.width;
	rectR.Ymin = 1; rectR.Ymax = (NSV3_TOUCH_PIC*2);
	if ( point_in_rect(&ptMouse, &rectR) == 1) {return 3; }
	/// 右下  /
	rectR.Xmin = winstat.width-(NSV3_TOUCH_PIC*2); rectR.Xmax = winstat.width;
	rectR.Ymin = winstat.height-(NSV3_TOUCH_PIC*2); rectR.Ymax = winstat.height;
	if ( point_in_rect(&ptMouse, &rectR) == 1) {return 4; }

	return -1;
}
/****************************************************/
/* CheckTwoTouchID			  		    	*/
/* Functio checks whether touch ID present 	*/
/* @param int	TouchID	: Current Touch ID*/
/* @return 							*/
/* 			-1 : No Touch ID */
/*    non zero : corner number touch present*/
/* @note Date(2019.07.10) [NSV3]					*/
/****************************************************/
int CheckTwoTouchID(int TouchID)
{
	for(int cnt=0; cnt<2; cnt++)
	{
		if(iTwoTouch[cnt][0] == TouchID)
			return cnt;
	}
	return -1;
}
#endif/*_LINUX*/

//==============================================
// [NSV3 Porting] keeptime flag initialization
//==============================================
void SetKeepTimeFlags(BOOL bflag)
{
	keeptime_flag = bflag;
	lStartKeepTime = 0;
	lCurrentKeepTime = 0;
}

//====================================================================
// [NSV3 Porting] keeptime through sysmenu to open on two point touch
//====================================================================
BOOL SetKeepTimeSetting(PPANEL_RUN_GLOBAL pprgGlobal)
{
	uint32_t ticks;
//	lCurrentKeepTime = current_timestamp();
	_os_getime(&lCurrentKeepTime,&ticks);
	//if eft top and bottom corners are pressed for 20 seconds then reset the system
	//if((bResetFlag) && ((lCurrentKeepTime - lResetStartTime) >= 20)){
	if(bResetFlag){

		_os_getime(&lResetCurrentTime,&ticks);
		if((lResetCurrentTime - lResetStartTime) >= 20){
			execute_reset();
		}
	}
	if((keeptime_flag == TRUE) &&
	   ((lCurrentKeepTime - lStartKeepTime) > (GetKeepTime2CorenersFromIni()/**1000*/)))
	{

	/* 2000.10.9 s.nakamura $SB3 は2点押しでのシステムメニュー移行禁止に仕様変更	*/

	/* APT04-136:ｼｽﾃﾑﾀﾞｲｱﾛｸﾞ表示途中でｼｽﾃﾑﾒﾆｭｰに行こうとした場合は行けなくする */
	if( (wincmn->getChild_Dataaddr(SYS_DLG_NO)->child_hwnd==NULL) && (wincmn->getnDlgFlag() & DIALOG_DISPLAYED) ){
		return (FALSE);
	}
//====================================================================
// [NSV3 Porting] Not required of clearing System menu check
//====================================================================
#ifndef _LINUX
	/* ２点押しカウンタクリアはPNLClearSelectSysMenu関数を使用する(drag_winもクリア) 2001.11.11 T.Shimizu */
	PNLClearSelectSysMenu( NO_DIALOG ,NULL, ptMouse_keeptime );
#endif/*_LINUX*/
	/* システムメニュー移行処理時のポップアップ消去 2000.08.08 */
	/* ForOmron内のポップアップクローズ処理呼び出し 2000.11.01 */
	if (wincmn->getnSysStyle() & 0x80)	{			/* 00/12/14 add by nakata */
		SystemDialogClose(5);				/* 00/12/14 通信ｴﾗｰの終了処理に任せる */
	} else {
		SystemDialogClose(0);				/* 00/11/05 全て閉じる*/
	}
	/// 2003.11.20 念のため強制OFF通知処理要求を発行しておく
	if( pprgGlobal->getchildrunwindow(0) ) {		// 該当PPRWGLOBAL構造体のﾎﾟｲﾝﾀを取得
		PNLEventClearCheck(pprgGlobal->getchildrunwindow(0)->getwnd(), pprgGlobal, pprgGlobal->getchildrunwindow(0), 1 );
	}
	/* 2点押しでｼｽﾃﾑﾒﾆｭｰ切り替え中に設定する */
	wincmn->set_nReqSysMenu( TRUE );


	if( getResolution() == 'Q' ){	/* NS5は従来どおりのメニュー画面とする */
		PostMessage(pprgGlobal->getframewindow(), WM_USER_PAGE, 0, (LPARAM)SYS_MENU_PAGE);
	}else{
		PostMessage(pprgGlobal->getframewindow(), WM_USER_PAGE, 0, (LPARAM)SYS_MENU_SPECIAL);
	}
	SetKeepTimeFlags(FALSE);
#ifdef NB_V1
/* Issue No.29 システムメニュー、ダブルタップ対応 */
	DoubleTapState = DOUBLE_TAP_STATE_NONE;
	/* printf("Debug Message : DoubleTapState = Clear\n"); */
#endif
	return (TRUE);

	}
#ifdef NB_V1 //暫定 ：6.6のツールチェイン対応 戻り値があるのにreturnしていない
	return (TRUE);
#endif
}


//NSv3 : [NSV3 Porting]
//Checking the Corner point touch and returning false or true based on 
//Proper events and Touch on corners
bool SysMenuStartTwoPntTouch(::WIN_MSG maui_msg, PPANEL_RUN_GLOBAL pprgGlobal)
{
    struct input_event ev;

	size_t ev_size;
	static uint8_t chksys = 0;
	TouchX = (TouchDispWidth/2);
	TouchY = (TouchDispHeight/2);
	chksys = 0;

	if(maui_msg.any_win.wtype != -1){
		if(	PNLStartSysMenu(&maui_msg,pprgGlobal))
			return true;
		else
			return false;
	}


	if(Touch_fd != -1){
		ev_size = sizeof(struct input_event);
		ssize_t size;
		int i;
		while(true)
		{
			size = read(Touch_fd, &ev, ev_size);
			switch(ev.type)
			{
			case EV_ABS:
				if(ev.code == ABS_MT_POSITION_X){
					TouchX = ev.value;
					chksys = 1;
					continue;

				}
				else if(ev.code == ABS_MT_POSITION_Y){
					TouchY = ev.value;
					if(chksys==1)
					{
						chksys = 2;
						continue;
					}
				}
				break;
			case EV_KEY:
				if(ev.value != 0){
					maui_msg.button.wtype	= WIN_MSG_BUTTON_DOWN;
					maui_msg.button.root_pos.x = (int)(TouchX * TouchWdRatio);
					maui_msg.button.root_pos.y = (int)(TouchY * TouchHtRatio);
					//printf("touch down=============\n");
					//printf("chksys= = = = %d\n",chksys);
//====================================================================
// [NSV3 Porting] keeptime through sysmenu to open on two point touch
//====================================================================
					if(keeptime_flag == TRUE)
					{
						return SetKeepTimeSetting(pprgGlobal);
					}
//===================================================================================
// [NSV3 Porting] Display click should open the screen no and back to display button
//===================================================================================
					if ((chksys == 2) && maui_msg.button.root_pos.x > 0 && maui_msg.button.root_pos.y > 0 && pprgGlobal->gettestmode() & 0x0001){
						if(	PNLStartSysMenu(&maui_msg,pprgGlobal))
							return true;
					}
				    else if((chksys == 2) && (checkcorners(maui_msg.button.root_pos.x,maui_msg.button.root_pos.y))){
				    	//printf("PNLStartSysMenu------------\n");
						if(	PNLStartSysMenu(&maui_msg,pprgGlobal))
							return true;
				    }
				    else
				    	return false;
				}
				else{
					maui_msg.button.wtype	= WIN_MSG_BUTTON_UP;
					maui_msg.button.root_pos.x = (int)(TouchX * TouchWdRatio);
					maui_msg.button.root_pos.y = (int)(TouchY * TouchHtRatio);

					if(PNLStartSysMenu(&maui_msg,pprgGlobal))
						return false;
					else
						return false;
				}
				break;
			default :
//====================================================================
// [NSV3 Porting] keeptime through sysmenu to open on two point touch
//====================================================================
				if(keeptime_flag == TRUE)
				{
					return SetKeepTimeSetting(pprgGlobal);
				}
				return false;
				break;
			}

			if (size < ev_size) {
				fprintf(stderr, "Error size when reading\n");
				return false;
			}
		}

	}
	return false;
}

//=====================================================
// [NSv3 Porting] used to set the reset flag
//=====================================================
#ifdef _LINUX
void SetTwoTouchResetFlag(BOOL flag)
{
	bResetFlag = flag;
}
#endif/*_LINUX*/
//=====================================================
// [NSv3 Porting] function checks whehter left top and bottom
// corners are pressed or not returns true if pressed else false
//=====================================================
#ifdef _LINUX
bool CheckIfLeftTopBottomCornersPressed()
{
	if(wincmn->getnCornerSelectTbl(0) == 1 &&
	   wincmn->getnCornerSelectTbl(1) == 1)
		return true;
	else
		return false;
}
#endif/*_LINUX*/

/*--------------------------------------------------------------------------
//
//  機能     : システムメニュー起動確認
//  
//  機能説明 : 画面の4隅を2点押しされたか確認し、2点押しでｼｽﾃﾑﾒﾆｭｰ画面表示
//            [NS継承機]画面の4隅でのダブルタップでｼｽﾃﾑﾒﾆｭｰ画面表示を追加
//
//  返り値   : ０：実行／負：実行しない
//
//  備考     : スクリーンセーバの解除も行う
//
----------------------------------------------------------------------------*/
/**
* 4隅2点押しでのシステムメニュー画面切り替えを行う関数です \n
* 画面4隅（32×32矩形範囲内）を2点以上押下された場合、システムメニュー初期画面に切り換える。
* システムダイアログの制御を行う。
* @param WIN_MSG *message, \n
* 			I: MAUIメッセージ(WIN_MSG_BUTTON_DOWN/WIN_MSG_BUTTON_UPのみ処理する) \n
* @param PPANEL_RUN_GLOBAL pprgGlobal \n
* 			I: RUN専用GLOBAL構造体のポインタ  \n
*
* @return int  FALSE : 無処理
*		        TRUE  : 切換あり⇒呼び出し元処理継続中断する
*
* @see PNLChildWndProc()
* @todo 1. NSV6:ﾊﾟﾗﾒｰﾀ変更
* @todo 2. 2005.10.31 NSV624以降:ｽｸﾘｰﾝｾｰﾊﾞ中に$SW0で画面切替した場合、ﾀｯﾁｶｳﾝﾄが合わなくなる不具合対策
* @todo 3.	2007.12.21 [NSV710]日本電産ｷｮｰﾘ向けﾀｯﾁｽｲｯﾁ排他制御ﾌﾗｸﾞ対応\n
* @todo 4.	2008.07.17 [NSV810]NS15ｱﾅﾛｸﾞﾀｯﾁﾊﾟﾈﾙ用ｼｽﾃﾑﾒﾆｭｰ切換え追加
* @todo 5.	2009.08.20 [NSV8212]NS15で２点押し検査ﾃｰﾌﾞﾙのｶｳﾝﾀｰ加算を停止
* @todo 6.	2026.02.10 [NS継承機]システムメニュー、ダブルタップ対応\n
* @note 	Ver60 :ON残り対策時、処理見直しを行う。\n
* 			Ver625:２点押しで切り換える先を特殊画面に変更\n
* 			2005.12.02 [NSV660] ログアウト監視用開始時刻の再設定を組み込む。
*
*/
BOOL PNLStartSysMenu(const WIN_MSG *message,
					 PPANEL_RUN_GLOBAL pprgGlobal)
{
	xw::Rect 	winstat;
	point 	ptMouse;
	rect  	rectR;
	int			i,nsel;
	UINT 	msg_type  = message->any_win.wtype;	// ﾒｯｾｰｼﾞ用
#ifdef	NB_V1
	u_int32	tTicks;
#else
	time_t tTicks;
#endif
#ifdef NB_V1
/* Issue No.29 システムメニュー、ダブルタップ対応 */
static TIMESTAMP tsDoubleTapOn;					/* タップON時間 */
static TIMESTAMP tsDoubleTapOff;				/* タップOFF時間 */
static int DoubleTapCorner = 0;					/* ダブルタップ中の画面隅位置 */
unsigned long DoubleTapCalc = 0;				/* 時間差分 */
short DoubleTapTime_ini_value = 0;				/* ダブルタップ間隔値､INI読み込み用 */
#endif
//========================================================
// [NSv3 Porting] clearing the corner touch value
//========================================================
#ifdef _LINUX
	iCornerNum = 0;
#endif/*_LINUX*/
	
	if( pprgGlobal == NULL ) {
		return (TRUE);		// 処理を継続できない
	}

	//NSv3 :[NSV3 Porting]
	//removed since it is not required event is handled by touch driver only
	#ifdef _LINUX
	// ユーザメッセージがPOSTされているときは、そっちの処理を優先する
	if((message->any.type&0xff000000) != 0){
		return (FALSE);
	}
	#endif
	/*------------------------------------------------------------------------------
	/// タッチDOWN/OFF時の座標を調べる 
	--------------------------------------------------------------------------------*/
	// todo 4. [NSV810]NS15ｱﾅﾛｸﾞﾀｯﾁﾊﾟﾈﾙの場合、4隅をﾀﾞﾌﾞﾙｸﾘｯｸでｼｽﾃﾑﾒﾆｭｰ切換えとなる
	if( msg_type == WIN_MSG_KEY_DOWN ) {
		#ifdef DEBUG_KEY_DOWN
		FILE* fp = fopen("/r0/KEPT", "a");
		fprintf( fp, "KEY=%X\n", message->winkey.keysym );
		fclose( fp );
		#endif
		//キー入力のうち、画面４隅押しのメッセージ以外は、処理しない
		if( message->winkey.keysym!=(0xffe1) ) {
			return (FALSE);
		}
		/// 仮の座標を設定しておく
		ptMouse.X = ptMouse.Y = 1; 
		//========================================================================================
		//  [NSV3 Porting] : Keyboard implementation
		//========================================================================================
#ifndef _LINUX				//NSV3 Porting: removed for shift key(Keyboard Implementation)
		nsel = 2;
#endif
	} else {
		//タッチＯＮ／ＯＦＦのメッセージ以外は、処理しない
		if ( (msg_type != WIN_MSG_BUTTON_DOWN)
		&&   (msg_type != WIN_MSG_BUTTON_UP) ){
			return (FALSE);
		}
		ptMouse.X = (short)message->button.root_pos.x;
		ptMouse.Y = (short)message->button.root_pos.y;
		/* (X,Y) = (0,0)なら無視 */
		if ( ptMouse.X == 0 && ptMouse.Y == 0 ) {
			return (TRUE);
		}
	}
	//========================================================================================
	//  [NSV3 Porting] : window status
	//========================================================================================v
	//[NSV3 Porting]
#ifndef _LINUX
	win_get_win_status(&winstat, wincmn->getroot_hwnd()->root);
#else
	//NSv3 :[NSV3 Porting]
	//taking windows status
	#ifdef _LINUX
		wincmn->getroot_hwnd()->root.GetRect(winstat);
	#else
		//[NSV3 Porting] remove if not used
		winstat.SetTop(0);
		winstat.SetLeft(0);
		winstat.SetBottom(TouchDispHeight);
		winstat.SetRight(TouchDispWidth);
//		printf("top = %d, left = %d, bottom = %d, Right = %d \n",winstat.x, winstat.y, winstat.width,winstat.height);
	#endif
#endif
	
	switch (msg_type){
	case WIN_MSG_BUTTON_DOWN:
	case WIN_MSG_KEY_DOWN:				// todo 4. [NSV810]NS15ｼｽﾃﾑﾒﾆｭｰ切換え要求
		
		/// [NSV660] ﾛｸﾞｱｳﾄ監視用開始時刻再ｾｯﾄ
		pprgGlobal->SettsLogoutLastTime();
		/*--------------------------------------------------------------------------
		/// スクリーンセーバー解除用タッチONチェック 2000.10.23 
		----------------------------------------------------------------------------*/
		if ( wincmn->getfScreenSaver() == 2 ) {
			// todo 4. [NSV810]NS15ｱﾅﾛｸﾞﾀｯﾁﾊﾟﾈﾙ対応
//=============================================================
// [NSV3 Porting] removed since to release the screen saver while
// touching to two corners of HMI			
//=============================================================
#ifndef _LINUX
			if( !IPSSIsAnalogTouchPanel() ) {
				wincmn->setnSysTouchCnt( (wincmn->getnSysTouchCnt()+1) );
			}
			if ( WIN_MSG_BUTTON_DOWN == msg_type ){
				// スクリーンセーバー解除するので抜ける
				return (TRUE);
			}
#endif/*_LINUX*/
		}
//=============================================================
// [NSV3 Porting] removed, since screen saver is checked and released
// when proper corner touch is done	then only screen saver is released
//=============================================================
#ifndef _LINUX
		/* スクリーンセーバー時間リセット(PNLDragTitleBarClose関数から移動) */
		if ( wincmn->getfScreenSaver() ) {
			wincmn->setfScreenSaver(1);
			time(wincmn->getpStartTime());
		}
#endif/*_LINUX*/

		
		/*--------------------------------------------------------------------------
		/// テストモード時は、タッチされたらシステムメニュー画面へ戻る 
		----------------------------------------------------------------------------*/
		if ( ptMouse.X > 0 && ptMouse.Y > 0 && pprgGlobal->gettestmode() & 0x0001) {
			/* 画面読み込み中は戻れなくする 2000.12.13 */
			if ( pprgGlobal->getloadpage() != -1 ) { return (TRUE) ;}
			/* ページ変更メッセージをポスト */
			wincmn->setnNowPage(SYS_MENU_SAMPLE);
			PostMessage(pprgGlobal->getframewindow(), WM_USER_PAGE, 0, (LPARAM)wincmn->getnNowPage());
			pprgGlobal->setmessagevalid(0);
			return (TRUE);
		}
		/*--------------------------------------------------------------------------
		/// todo 3.[NSV710]ﾀｯﾁｽｲｯﾁ排他制御ﾌﾗｸﾞを確認し、ONならﾀｯﾁｲﾍﾞﾝﾄを無視する
		----------------------------------------------------------------------------*/
		if (0 < PNLGetTouchCtrlFlg(pprgGlobal)) {
			return (FALSE);
		}
		/*--------------------------------------------------------------------------
		/// スクリーンセーバ解除を有効にするため移動 2000.12.08 T.Shimizu
		/// 00.11.24 K.Konomi 入力禁止時は移行しない
		----------------------------------------------------------------------------*/
			if(PNLGetCB(pprgGlobal, PANEL_SYSCB_DISABLE+pprgGlobal->getprojectdata()->pnlSystem.lCB, 0) == 1) {
				return (FALSE);
		}
		
		/*--------------------------------------------------------------------------
		/// 押された位置が四隅に入っているか確認 
		----------------------------------------------------------------------------*/
		// todo 4. [NSV810]NS15ｱﾅﾛｸﾞﾀｯﾁﾊﾟﾈﾙ対応
		// todo 4. [NSV810]NS15ｼｽﾃﾑﾒﾆｭｰ切換え要求
		// todo 5. [NSV8212]NS15で画面隅ﾀｯﾁしているとﾀｯﾁ入力が効かなくなる件を対応(NS15はnselの加算処理は実行しない)
		if( (nsel != 2)&&(!IPSSIsAnalogTouchPanel()) ) {
			/* 左上  */
			rectR.Xmin = 1; rectR.Xmax = (NSV3_TOUCH_PIC*2);
			rectR.Ymin = 1; rectR.Ymax = (NSV3_TOUCH_PIC*2);
			if ( point_in_rect(&ptMouse, &rectR) == 1) {wincmn->setnCornerSelectTbl(0,1); iCornerNum = 1; }
			/* 左下  */
			rectR.Xmin = 1; rectR.Xmax = (NSV3_TOUCH_PIC*2);
			rectR.Ymin = winstat.height-(NSV3_TOUCH_PIC*2); rectR.Ymax = winstat.height;
			if ( point_in_rect(&ptMouse, &rectR) == 1) {wincmn->setnCornerSelectTbl(1,1); iCornerNum = 2; }
			/* 右上  */
			rectR.Xmin = winstat.width-(NSV3_TOUCH_PIC*2); rectR.Xmax = winstat.width;
			rectR.Ymin = 1; rectR.Ymax = (NSV3_TOUCH_PIC*2);
			if ( point_in_rect(&ptMouse, &rectR) == 1) {wincmn->setnCornerSelectTbl(2,1); iCornerNum = 3; }
			/* 右下  */
			rectR.Xmin = winstat.width-(NSV3_TOUCH_PIC*2); rectR.Xmax = winstat.width;
			rectR.Ymin = winstat.height-(NSV3_TOUCH_PIC*2); rectR.Ymax = winstat.height;
			if ( point_in_rect(&ptMouse, &rectR) == 1) {wincmn->setnCornerSelectTbl(3,1); iCornerNum = 4; }
#ifdef NB_V1
/* Issue No.29 システムメニュー、ダブルタップ対応 */
		/* システムメニュー内の場合、ダブルタップ状態をクリアする */ 
			if ( wincmn->getnNowPage() >= SYS_MENU_PAGE ) {
				DoubleTapState = DOUBLE_TAP_STATE_NONE;
				/* printf("Debug Message : DoubleTapState = Clear\n"); */
			}
			/* 画面四隅のどこかが押された */
			if ( iCornerNum != 0 ) {
				/* タップ間隔設定値確認（INIの値が壊れていた場合、システムメニューに入れなくなるのを防ぐ */
				DoubleTapTime_ini_value = GetDoubleTapTimeFromIni();
				DoubleTapTime = (int)DoubleTapTime_ini_value;
				if (DoubleTapTime < TOUCH_INTARVAL_MIN) {
					DoubleTapTime = TOUCH_INTARVAL_MIN;
				}
				/* 無操作から１回目のタップＯＮ */
				if (DoubleTapState == DOUBLE_TAP_STATE_NONE) {
					DoubleTapCorner = 0;
					tsDoubleTapOn.time = 0;
					tsDoubleTapOn.tick = 0;
					tsDoubleTapOff.time = 0;
					tsDoubleTapOff.tick = 0;
					/* printf("Debug Message : DoubleTapState = 0\n"); */
					(void)_os_getime( &tsDoubleTapOn.time, &tsDoubleTapOn.tick );
					ASSERT(0);
					DoubleTapState = DOUBLE_TAP_STATE_ON1;
					;
					DoubleTapCorner = iCornerNum;
					/* printf("Debug Message : DoubleTapState = 1\n"); */
				}
				/* １回目のタップＯＦＦから２回目のタップＯＮ */
				if (DoubleTapState == DOUBLE_TAP_STATE_OFF1)
				{
					(void)_os_getime( &tsDoubleTapOn.time, &tsDoubleTapOn.tick );
					ASSERT(0);
					DoubleTapCalc = PNLTimeMinus( &tsDoubleTapOn ,&tsDoubleTapOff );	/* 戻り値=msec */
					/* ２回目のタップＯＮで */
					/* タップ時間間隔が指定以上の場合は、これを１回目のタップＯＮに置き換える */
					/* 同じ隅の操作でない場合は、これを１回目のタップＯＮに置き換える */
					if (DoubleTapState == DOUBLE_TAP_STATE_OFF1) {
						if (( DoubleTapCalc > DoubleTapTime ) || ( DoubleTapCorner != iCornerNum )) {
							(void)_os_getime( &tsDoubleTapOn.time, &tsDoubleTapOn.tick );
							ASSERT(0);
							DoubleTapState = DOUBLE_TAP_STATE_ON1; /* ダブルタップ状態（1:１回目ＯＮ）*/
							DoubleTapCorner = iCornerNum;
							/* printf("Debug Message : DoubleTapState = 1\n"); */
						}
						else {
							/* ２回目のタップＯＮが有効の場合は、ダブルタップ確定 */
							DoubleTapState = DOUBLE_TAP_STATE_ON2; /* ダブルタップ状態（3:２回目ＯＮ）*/
							/* printf("Debug Message : DoubleTapState = 3\n"); */
						}
					}
				}
			}
			else {
				/* ダブルタップ未確定の場合は状態をリセットする */
				if (DoubleTapState < DOUBLE_TAP_STATE_ON2) {
					DoubleTapState = DOUBLE_TAP_STATE_NONE;
					DoubleTapCorner = 0;
					tsDoubleTapOn.time = 0;
					tsDoubleTapOn.tick = 0;
					tsDoubleTapOff.time = 0;
					tsDoubleTapOff.tick = 0;
					/* printf("Debug Message : DoubleTapState = 0\n"); */
				}
			}
#endif
			/*--------------------------------------------------------------------------
			/// 2点押しされたか？ 
			----------------------------------------------------------------------------*/
			for(i=0,nsel=0;i<4;i++) {
				if( wincmn->getnCornerSelectTbl(i) ) {nsel++;}
			}
//========================================================
// [NSv3 Porting] used to save the Touch ID and corner number where thouch is done
//========================================================
#ifdef _LINUX
			if(nsel > 0){
				if(iCornerNum != 0){
					for(int i1=0; i1<2; i1++){
						if(iTwoTouch[i1][1] == 0){
							iTwoTouch[i1][1] = iCornerNum;
							iTwoTouch[i1][0] = pprgGlobal->getchildrunwindow(0)->getwnd()->win.GetTouchID();
							break;
						}
					}
				}
			}
#endif/*_LINUX*/
#ifdef NB_V1
/* Issue No.29 システムメニュー、ダブルタップ対応 */
			/* ダブルタップ確定中は、２点押し確定中と同等にする */
			if (DoubleTapState >= DOUBLE_TAP_STATE_ON2) {
				nsel = 2;
			}
#endif
//===================================================================
//NSv3: [NSV3 Porting] Removed since since there is no msg from driver
//===================================================================
//added changes for two point touch
#ifndef _LINUX
			if ((nsel == 2)								// 画面４隅２点押し
			&& (wincmn->getnNowPage() < SYS_MENU_PAGE)	// ユーザ画面表示中
			&& (PNLGetCB(pprgGlobal, PANEL_SYSCB_PAGEDISABLE+PANEL_SYSMEM_OM_OFFSET, 0) != 1)){	// $SB3 == 1
				/// 2点押し中は、タッチＯＮイベント処理実施しない
				/// 入力ドライバーからシステムメニュー切替メッセージが上がるまで無視しておく
				return TRUE;
			}
			nsel = 0;
#endif
		}
		if ((nsel == 2)								// 画面４隅２点押し
		&& (wincmn->getnNowPage() < SYS_MENU_PAGE)	// ユーザ画面表示中
		&& (PNLGetCB(pprgGlobal, PANEL_SYSCB_PAGEDISABLE+PANEL_SYSMEM_OM_OFFSET, 0) != 1)){	// $SB3 == 1
//====================================================================
// [NSV3 Porting] keeptime through sysmenu to open on two point touch
//====================================================================
#ifdef _LINUX
			if(GetKeepTime2CorenersFromIni() != 0 && keeptime_flag == FALSE)
			{
				keeptime_flag = TRUE;
//				lStartKeepTime = current_timestamp();
				_os_getime(&lStartKeepTime,&tTicks);
				ptMouse_keeptime.X = ptMouse.X;
				ptMouse_keeptime.Y = ptMouse.Y;
				if(CheckIfLeftTopBottomCornersPressed() && (!bResetFlag))
				{
					SetTwoTouchResetFlag(TRUE);
					_os_getime(&lResetStartTime,&tTicks);
				}

				return FALSE;
			}
			else{
				if(CheckIfLeftTopBottomCornersPressed() && (!bResetFlag)){
					SetTwoTouchResetFlag(TRUE);
					_os_getime(&lResetStartTime,&tTicks);
				}
			}
			if(!keeptime_flag){
				lStartKeepTime = 0;
			}
#endif /*_LINUX*/
			/* 2000.10.9 s.nakamura $SB3 は2点押しでのシステムメニュー移行禁止に仕様変更	*/

			/* APT04-136:ｼｽﾃﾑﾀﾞｲｱﾛｸﾞ表示途中でｼｽﾃﾑﾒﾆｭｰに行こうとした場合は行けなくする */
			if( (wincmn->getChild_Dataaddr(SYS_DLG_NO)->child_hwnd==NULL) && (wincmn->getnDlgFlag() & DIALOG_DISPLAYED) ){
				return (FALSE);
			}
//====================================================================
// [NSV3 Porting] Not required of clearing System menu check 
//====================================================================			
#ifndef _LINUX
			/* ２点押しカウンタクリアはPNLClearSelectSysMenu関数を使用する(drag_winもクリア) 2001.11.11 T.Shimizu */
			PNLClearSelectSysMenu( NO_DIALOG ,NULL, ptMouse );
#endif/*_LINUX*/
			/* システムメニュー移行処理時のポップアップ消去 2000.08.08 */
			/* ForOmron内のポップアップクローズ処理呼び出し 2000.11.01 */
			if (wincmn->getnSysStyle() & 0x80)	{			/* 00/12/14 add by nakata */
				SystemDialogClose(5);				/* 00/12/14 通信ｴﾗｰの終了処理に任せる */
			} else {
				SystemDialogClose(0);				/* 00/11/05 全て閉じる*/
			}
			/// 2003.11.20 念のため強制OFF通知処理要求を発行しておく
			if( pprgGlobal->getchildrunwindow(0) ) {		// 該当PPRWGLOBAL構造体のﾎﾟｲﾝﾀを取得
				PNLEventClearCheck(pprgGlobal->getchildrunwindow(0)->getwnd(), pprgGlobal, pprgGlobal->getchildrunwindow(0), 1 );
			}

			/* 2点押しでｼｽﾃﾑﾒﾆｭｰ切り替え中に設定する */
			wincmn->set_nReqSysMenu( TRUE );
//====================================================================
// [NSV3 Porting] added changes for time checking while displaying the System menu
//====================================================================				
#ifndef _LINUX
			/* ページ変更メッセージをポスト(NSV625:切り換え先を特殊画面に変更) */
			if( getResolution() == 'Q' ){	/* NS5は従来どおりのメニュー画面とする */
				PostMessage(pprgGlobal->getframewindow(), WM_USER_PAGE, 0, (LPARAM)SYS_MENU_PAGE);
			}else{
				PostMessage(pprgGlobal->getframewindow(), WM_USER_PAGE, 0, (LPARAM)SYS_MENU_SPECIAL);
			}
			return (TRUE);
#else

			_os_getime(&lCurrentKeepTime,&tTicks);
			if((lCurrentKeepTime - lStartKeepTime) > (GetKeepTime2CorenersFromIni()/**1000*/))
			{
//===============================================
// [NSV3 Porting] released the screen saver after touching corners			
//===============================================
#ifdef _LINUX
				if ( wincmn->getfScreenSaver() ) {
					wincmn->setfScreenSaver(1);
					time(wincmn->getpStartTime());
				}
#endif/*_LINUX*/				
			/* ページ変更メッセージをポスト(NSV625:切り換え先を特殊画面に変更) */
			if( getResolution() == 'Q' ){	/* NS5は従来どおりのメニュー画面とする */
				PostMessage(pprgGlobal->getframewindow(), WM_USER_PAGE, 0, (LPARAM)SYS_MENU_PAGE);
			}else{
				PostMessage(pprgGlobal->getframewindow(), WM_USER_PAGE, 0, (LPARAM)SYS_MENU_SPECIAL);
			}
				SetKeepTimeFlags(FALSE);
			return (TRUE);
		}
			else
				return (FALSE);
#endif/*_LINUX*/
		}
//===================================================
// [NSV3 Porting] added since if there is no corners touch
// and two point touch time is not elapsed and screen saver is
// activated with mouse down event then return true
//===================================================
#ifdef _LINUX
		else{
			if ( wincmn->getfScreenSaver() == 2 ) {
				if ( WIN_MSG_BUTTON_DOWN == msg_type ){
					// スクリーンセーバー解除するので抜ける
					return (TRUE);
				}
			}
		}
#endif/*_LINUX*/
		break;

	case WIN_MSG_BUTTON_UP:
#ifdef NB_V1
/* Issue No.29 システムメニュー、ダブルタップ対応 */
		iCornerNum = 0;
#endif
		/// [NSV660] ﾛｸﾞｱｳﾄ監視用開始時刻再ｾｯﾄ
		pprgGlobal->SettsLogoutLastTime();
		/*--------------------------------------------------------------------------
		/// スクリーンセーバー解除用タッチOFFチェック 2000.10.23 
		----------------------------------------------------------------------------*/
		if ( wincmn->getfScreenSaver() == 2 ) {
			// todo 4. [NSV810]NS15ｱﾅﾛｸﾞﾀｯﾁﾊﾟﾈﾙ対応
			if( IPSSIsAnalogTouchPanel() ) {
				wincmn->setnSysTouchCnt( 0 );
				wincmn->setfScreenSaver(1);
				time(wincmn->getpStartTime());
			} else {
				wincmn->setnSysTouchCnt( (wincmn->getnSysTouchCnt()-1) );
				if ( wincmn->getnSysTouchCnt() <= 0 ){
					wincmn->setnSysTouchCnt( 0 );
					wincmn->setfScreenSaver(1);
					time(wincmn->getpStartTime());
				}
			}
			return (TRUE);
		}

//====================================================================
// [NSV3 Porting] set Reset flag to false while recieving Touch Up event
//====================================================================
#ifdef _LINUX
		if(bResetFlag){
			SetTwoTouchResetFlag(FALSE);
		}
#endif/*_LINUX*/


		/* スクリーンセーバー時間リセット(PNLDragTitleBarClose関数から移動) */
		// todo 4. [NSV810]NS15ｱﾅﾛｸﾞﾀｯﾁﾊﾟﾈﾙ対応
		// 
		if( IPSSIsAnalogTouchPanel() ) {
			wincmn->setnSysTouchCnt( 0 );			// todo 2. ﾀｯﾁｶｳﾝﾄされていればﾘｾｯﾄ
		} else {
			if ( wincmn->getnSysTouchCnt() > 0 ){
				wincmn->setnSysTouchCnt( 0 );			// todo 2. ﾀｯﾁｶｳﾝﾄされていればﾘｾｯﾄ
			}
		}
		if ( wincmn->getfScreenSaver() ) {
			wincmn->setfScreenSaver(1);
			time(wincmn->getpStartTime());
		}
		/*--------------------------------------------------------------------------
		/// 押された位置が四隅に入っているか確認 
		----------------------------------------------------------------------------*/
		// todo 4. [NSV810]NS15ｱﾅﾛｸﾞﾀｯﾁﾊﾟﾈﾙ対応
		if( IPSSIsAnalogTouchPanel() ) {
			return (FALSE);
		} else {
			/* 左上  */
//====================================================================
// [NSV3 Porting] keeptime through sysmenu to open on two point touch
//====================================================================
#ifdef _LINUX
			SetKeepTimeFlags(FALSE);
#endif /*_LINUX*/
			rectR.Xmin = 1; rectR.Xmax = (NSV3_TOUCH_PIC*2);
			rectR.Ymin = 1; rectR.Ymax = (NSV3_TOUCH_PIC*2);
			if ( point_in_rect(&ptMouse, &rectR) == 1) {
#ifdef _LINUX
				SetKeepTimeFlags(FALSE);
#endif /*_LINUX*/
				wincmn->setnCornerSelectTbl(0,0);
#ifdef NB_V1
/* Issue No.29 システムメニュー、ダブルタップ対応 */
				iCornerNum = 1;
#endif
			}
			/* 左下  */
			rectR.Xmin = 1; rectR.Xmax = (NSV3_TOUCH_PIC*2);
			rectR.Ymin = winstat.height-(NSV3_TOUCH_PIC*2); rectR.Ymax = winstat.height;
			if ( point_in_rect(&ptMouse, &rectR) == 1)	{
#ifdef _LINUX
			SetKeepTimeFlags(FALSE);
#endif /*_LINUX*/
				wincmn->setnCornerSelectTbl(1,0);
#ifdef NB_V1
/* Issue No.29 システムメニュー、ダブルタップ対応 */
				iCornerNum = 2;
#endif
			}
			/* 右上  */
			rectR.Xmin = winstat.width-(NSV3_TOUCH_PIC*2); rectR.Xmax = winstat.width;
			rectR.Ymin = 1; rectR.Ymax = (NSV3_TOUCH_PIC*2);
			if ( point_in_rect(&ptMouse, &rectR) == 1) {
#ifdef _LINUX
			SetKeepTimeFlags(FALSE);
#endif /*_LINUX*/
				wincmn->setnCornerSelectTbl(2,0);
#ifdef NB_V1
/* Issue No.29 システムメニュー、ダブルタップ対応 */
				iCornerNum = 3;
#endif
			}
			/* 右下  */
			rectR.Xmin = winstat.width-(NSV3_TOUCH_PIC*2); rectR.Xmax = winstat.width;
			rectR.Ymin = winstat.height-(NSV3_TOUCH_PIC*2); rectR.Ymax = winstat.height;
			if ( point_in_rect(&ptMouse, &rectR) == 1) {
#ifdef _LINUX
			SetKeepTimeFlags(FALSE);
#endif /*_LINUX*/
				wincmn->setnCornerSelectTbl(3,0);
#ifdef NB_V1
/* Issue No.29 システムメニュー、ダブルタップ対応 */
				iCornerNum = 4;
#endif
			}
//====================================================================
// [NSV3 Porting] Remove if not required 
//====================================================================				
#ifndef _LINUX
			//clearing all touch corner array since if there is any button up event
			for(int touchcnt=0; touchcnt<4; touchcnt++)
			{
				wincmn->setnCornerSelectTbl(touchcnt,0);
			}
#endif
#ifdef NB_V1
/* Issue No.29 システムメニュー、ダブルタップ対応 */
			/* 画面四隅のどこかが押された */
			if ( iCornerNum != 0 ) {
				/* １回目のタップＯＮからのタップＯＦＦ */
				if (DoubleTapState == DOUBLE_TAP_STATE_ON1) {
					(void)_os_getime( &tsDoubleTapOff.time, &tsDoubleTapOff.tick );
					ASSERT(0);
					DoubleTapCalc = PNLTimeMinus( &tsDoubleTapOff ,&tsDoubleTapOn );		/* 戻り値=msec */
					/* タップ時間間隔が指定以上、もしくは、同じ隅の操作でない場合はダブルタップステータスをリセットして仕切り直し*/
					if (( DoubleTapCalc > DoubleTapTime ) || ( DoubleTapCorner != iCornerNum )) {
						DoubleTapState = DOUBLE_TAP_STATE_NONE;
						DoubleTapCorner = 0;
						tsDoubleTapOn.time = 0;
						tsDoubleTapOn.tick = 0;
						tsDoubleTapOff.time = 0;
						tsDoubleTapOff.tick = 0;
						/* printf("Debug Message : DoubleTapState = 0\n"); */
					}
					else {
						DoubleTapState = DOUBLE_TAP_STATE_OFF1;
						/* printf("Debug Message : DoubleTapState = 2\n"); */
					}
				}
				/* ２回目のタップＯＮからのタップＯＦＦ */
				if (DoubleTapState == DOUBLE_TAP_STATE_ON2) {
					(void)_os_getime( &tsDoubleTapOff.time, &tsDoubleTapOff.tick );
					ASSERT(0);
					DoubleTapCalc = PNLTimeMinus( &tsDoubleTapOff ,&tsDoubleTapOn );		/* 戻り値=msec */
					/* タップ時間間隔が指定以内で、同じ隅の操作の場合、ダブルタップ状態に移行する */
					if (( DoubleTapCalc <= DoubleTapTime ) && ( DoubleTapCorner == iCornerNum )) {
						DoubleTapState = DOUBLE_TAP_STATE_OFF2;
						/* printf("Debug Message : DoubleTapState = 4\n"); */
					}
				}
			}
			else {
				/* ダブルタップ未確定の場合は状態をリセットする */
				if (DoubleTapState < DOUBLE_TAP_STATE_ON2) {
					DoubleTapState = DOUBLE_TAP_STATE_NONE;
					DoubleTapCorner = 0;
					tsDoubleTapOn.time = 0;
					tsDoubleTapOn.tick = 0;
					tsDoubleTapOff.time = 0;
					tsDoubleTapOff.tick = 0;
					/* printf("Debug Message : DoubleTapState = 0\n"); */
				}
			}
#endif
//====================================================================
// [NSV3 Porting] checking whether Touch ID of Up event is present in
// 'iTwoTouch' array if it is and corresponding corner flag is set then reset it.
//====================================================================
#ifdef _LINUX
		int TouchID = pprgGlobal->getchildrunwindow(0)->getwnd()->win.GetTouchID();
		for(int cnt=0; cnt<2; cnt++){
			if(iTwoTouch[cnt][0] == TouchID){
				iTwoTouch[cnt][0] = 0;
				if(wincmn->getnCornerSelectTbl((iTwoTouch[cnt][1] - 1)) == 1){
					wincmn->setnCornerSelectTbl((iTwoTouch[cnt][1] - 1),0);
				}
				iTwoTouch[cnt][1] = 0;
				break;
			}
		}
#endif/*_LINUX*/
		}		
		break;
	default:
		break;
	}
	return (FALSE);
	
}

/*--------------------------------------------------------------------------
//
//  機能     : 2点押しカウンタークリアー処理
//  
//  機能説明 : ダイアログ表示中、2点押しのカウンターをクリアーする
//            [NS継承機]ダブルタップの状態変数のクリアを追加
//
//  返り値   : ０：実行／負：実行しない
//
//  備考     : ポップアップメニュー、メッセージＢＯＸ関数よりＣａｌｌ
//
----------------------------------------------------------------------------*/
BOOL PNLClearSelectSysMenu(
	int  	nDialogNo, 		/* ダイアログ番号 		*/
	HWND	hwnd,			/* ウィンドウハンドル	*/
	point 	ptMouse)		/* タッチ座標 			*/
{
	xw::Rect 	winstat;
	int		i;
	rect  	rectR;
	int		nSel = 0;
	int		nMesBox = 0;

	TRACE2(("(%d)Select F", nDialogNo));
	TRACE2(("\n"));
	/* 2001.09.27 add by S.Nakata : SONY向け不具合現象No.10対応
	/// 移動フラグが残る可能性があり、移動フラグをクリアーする 
	/// ポップアップメニュー及びメッセージＢＯＸ以外
	*/
	if (nDialogNo == NO_DIALOG ||
		nDialogNo == SYS_DLG_NO) {
		for(i=0;i<4;i++)  {
			wincmn->setnCornerSelectTbl(i,0);
		}
		wincmn->setdrag_win( NULL );		/* 2001.09.28 移動用ｳｨﾝﾄﾞｳﾊﾝﾄﾞﾙもｸﾘｱｰする */
		wincmn->setnDragOn( 0 );
		wincmn->setnPopTouchCnt( 0 );
#ifdef NB_V1
		/* Issue No.29 システムメニュー、ダブルタップ対応 */
		DoubleTapState = DOUBLE_TAP_STATE_NONE;
		/* printf("Debug Message : DoubleTapState = Clear\n"); */
#endif
		TRACE2(("(%d)Select E", nDialogNo));
		TRACE2(("\n"));
		return TRUE;
	}
	
	ASSERT(hwnd != NULL);
	
	/* 2001.06.11 add by S.Nakata (S): NS_V11-032 不具合修正 -------------------
	/// ４隅を押した瞬間にﾎﾟｯﾌﾟｱｯﾌﾟﾒﾆｭｰ画面が表示された場合、ﾎﾟｯﾌﾟｱｯﾌﾟﾒﾆｭｰ側のﾒｯｾｰｼﾞ
	/// ﾙｰﾌﾟにﾀｯﾁOFFがとられてしまうため、２点押しのｶｳﾝﾀｰをｸﾘｱｰする（ﾒｯｾｰｼﾞBOXも同様
	//  に発生確率は低いが対応）
	*/
//	win_get_win_status(&winstat, hwnd->win);
	hwnd->win.GetRect(winstat);
	switch (nDialogNo){
	case POP_MENU_NO :			/* ポップアップ画面 */
		if ( (wincmn->getChild_Dataaddr(nDialogNo)->nstatus == WINDISP_ON) ) {
			/* 左上  */
			rectR.Xmin = 1; rectR.Xmax = (NSV3_TOUCH_PIC*2);
			rectR.Ymin = 1; rectR.Ymax = (NSV3_TOUCH_PIC*2);
			if ( point_in_rect(&ptMouse, &rectR) == 1){
				nSel = 1; 
			}
			/* 左下  */
			rectR.Xmin = 1; rectR.Xmax = (NSV3_TOUCH_PIC*2);
			rectR.Ymin = winstat.height-(NSV3_TOUCH_PIC*2); rectR.Ymax = winstat.height;
			if ( point_in_rect(&ptMouse, &rectR) == 1){
				nSel = 1; 
			}
			/* 右上  */
			rectR.Xmin = winstat.width-(NSV3_TOUCH_PIC*2); rectR.Xmax = winstat.width;
			rectR.Ymin = 1; rectR.Ymax = (NSV3_TOUCH_PIC*2);
			if ( point_in_rect(&ptMouse, &rectR) == 1){
				nSel = 1; 
			}
			/* 右下  */
			rectR.Xmin = winstat.width-(NSV3_TOUCH_PIC*2); rectR.Xmax = winstat.width;
			rectR.Ymin = winstat.height-(NSV3_TOUCH_PIC*2); rectR.Ymax = winstat.height;
			if ( point_in_rect(&ptMouse, &rectR) == 1){
				nSel = 1; 
			}
			if ( nSel ) {
				for(i=0;i<4;i++)  {wincmn->setnCornerSelectTbl(i,0);}
				/* 2001.09.27 SONY向け不具合現象No.10対応
				/// 移動フラグが残る可能性があり、移動フラグをクリアーする 
				*/
				wincmn->setdrag_win( NULL );		/* 2001.09.28 移動用ｳｨﾝﾄﾞｳﾊﾝﾄﾞﾙもｸﾘｱｰする */
				wincmn->setnDragOn( 0 );
				wincmn->setnPopTouchCnt( 0 );
#ifdef NB_V1
				/* Issue No.29 システムメニュー、ダブルタップ対応 */
				DoubleTapState = DOUBLE_TAP_STATE_NONE;
				/* printf("Debug Message : DoubleTapState = Clear\n"); */
#endif
				return TRUE;
			}
		}
		break;
	case MSG_WIN_NO  :					/* メッセージＢＯＸ 		*/
		nMesBox = 0;					/* メッセージボックス表示中 */
		for(i=MSG_WIN_NO;i<MSG_WIN_NO+MAX_MSG_WIN;i++) {
			if( wincmn->getChild_Dataaddr(i)->nstatus == WINDISP_ON) {
				nMesBox = 1;	// メッセージボックス表示中
				break;
			}
		}
		if ( nMesBox ) {
			/* 左上  */
			rectR.Xmin = 1; rectR.Xmax = (NSV3_TOUCH_PIC*2);
			rectR.Ymin = 1; rectR.Ymax = (NSV3_TOUCH_PIC*2);
			if ( point_in_rect(&ptMouse, &rectR) == 1){
				nSel = 1; 
			}
			/* 左下  */
			rectR.Xmin = 1; rectR.Xmax = (NSV3_TOUCH_PIC*2);
			rectR.Ymin = winstat.height-(NSV3_TOUCH_PIC*2); rectR.Ymax = winstat.height;
			if ( point_in_rect(&ptMouse, &rectR) == 1){
				nSel = 1; 
			}
			/* 右上  */
			rectR.Xmin = winstat.width-(NSV3_TOUCH_PIC*2); rectR.Xmax = winstat.width;
			rectR.Ymin = 1; rectR.Ymax = (NSV3_TOUCH_PIC*2);
			if ( point_in_rect(&ptMouse, &rectR) == 1){
				nSel = 1;
			}
			/* 右下  */
			rectR.Xmin = winstat.width-(NSV3_TOUCH_PIC*2); rectR.Xmax = winstat.width;
			rectR.Ymin = winstat.height-(NSV3_TOUCH_PIC*2); rectR.Ymax = winstat.height;
			if ( point_in_rect(&ptMouse, &rectR) == 1){
				nSel =1;
			}
			
			if ( nSel ) {
				for(i=0;i<4;i++)  {wincmn->setnCornerSelectTbl(i,0);}
				/* 2001.09.27 SONY向け不具合現象No.10対応
				/// 移動フラグが残る可能性があり、移動フラグをクリアーする 
				*/
				wincmn->setdrag_win( NULL );		/* 2001.09.28 移動用ｳｨﾝﾄﾞｳﾊﾝﾄﾞﾙもｸﾘｱｰする */
				wincmn->setnDragOn( 0 );
				wincmn->setnPopTouchCnt( 0 );
#ifdef NB_V1
/* Issue No.29 システムメニュー、ダブルタップ対応 */
				DoubleTapState = DOUBLE_TAP_STATE_NONE;
				/* printf("Debug Message : DoubleTapState = Clear\n"); */
#endif
				return TRUE;
			}
		}
		break;
	default :
		break;
	}
#ifdef NB_V1
/* Issue No.29 システムメニュー、ダブルタップ対応 */
	DoubleTapState = DOUBLE_TAP_STATE_NONE;
	/* printf("Debug Message : DoubleTapState = Clear\n"); */
#endif
	return FALSE;
}
