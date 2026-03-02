// ============================================================================
// @(h) Touch.cpp

//	
//	タッチ入力関連の関数群
//	

#include "IPSSCommonInclude.h"
#include "ComuConf.h"
#include "StructOnOffBtn.h"
#ifdef DMALLOC
#include "dmalloc.h"
#endif


// ==========================================================================
//	変数宣言
// ==========================================================================
extern COMMON_DATA 			*wincmn;
extern PPANEL_RUN_GLOBAL 	pprgGlobalData;
//===================================
// [NSV3 Porting]
//===================================
#ifdef _LINUX
bool			bTouchCheck = false;    //defined for touch check while dragging mouse
bool 			bPbTouchCheck = false;
extern bool		bBtnPressCnfrm;			//externing variable for checking the button is pressed before dragging
extern bool		bHTouchCheck;			//externing for Touch hardware check
extern bool 	bFrontWinByMove;
extern LPARAM	lMoveParam;
#endif/*_LINUX*/
//===================================
// [NSV3 Porting] added for checking whether mouse 
// drag on window is done and posting proper messages
//===================================
#ifdef _LINUX
void PnlChildWinMoveEventChk();
#endif/*_LINUX*/

void CheckTouchDragOnCorners(PPANEL_RUN_WINDOW pprwGlobal,WPARAM uParam, LPARAM lParam);
extern int GetCornersTouched(int x, int y);
extern int CheckTwoTouchID(int TouchID);
/**
 * ＯＦＦイベントを通知する必要があるかどうか検査し、必要あればＯＦＦイベントを通知する関数です \n
 * ＭＳＧＢＯＸ、システムダイアログをＣＬＯＳＥする場合、モードレス画面表示時画面下にＯＮ状態の部品が\n
 * あればＯＦＦイベントを通知する。
 * @param HWND hWnd \n
 * 			I: 対象ウィンドウ・ハンドル \n
 * @param WIN_MSG_TYPE wtype \n
 * 			I: メッセージ・タイプ(WIN_MSG_BUTTON_DOWN/WIN_MSG_BUTTON_UPのみ処理する) \n
 * @param LPARAM lParam \n
 * 			I: メッセージ・パラメータ(タッチＯＮ／ＯＦＦ時の座標)・・・未使用 \n
 * @param LPARAM lParam2 \n
 * 			I: メッセージ・パラメータ(タッチＯＮ／ＯＦＦ時の座標：ベース画面からの相対座標)  \n
 * @param PPANEL_RUN_GLOBAL pprgGlobal \n
 * 			I: RUN専用GLOBAL構造体のポインタ  \n
 *
 * @return int  0 : 無処理\n
 *		        1 : 正常終了\n
 *		       -1 : 異常終了\n
 *
 * @see  PNLChildWndProc\n
 * @todo 
 * @note NSV6ON残り対策時に追加。
 *
 */
int WINAPI PNLOFFEventCheck(HWND hWnd, WIN_MSG_TYPE wtype,LPARAM lParam,LPARAM lParam2, PPANEL_RUN_GLOBAL pprgGlobal)
{
	int	i;
#ifndef _LINUX
	WIN_STATUS 	winstat;
#else
	xw::Rect winstat;
#endif

	point 	root_pos,win_pos;
	
	/*-------------------------------------------------------------------------------------------
	///  事前検査
	---------------------------------------------------------------------------------------------*/
	if(hWnd==NULL || pprgGlobal==NULL ) {
		return (-1);
	}
	
	/// 操作画面がモーダル画面かどうか検査
	if( pprgGlobal->getmodalwindow() == hWnd ) {
		return (0);										// ﾓｰﾀﾞﾙ画面表示なので処理しない
	}
	
	//タッチＯＦＦのメッセージ以外は、処理しない
	if ( wtype != WIN_MSG_BUTTON_UP ) {
		return (0);
	}
	
	/*-------------------------------------------------------------------------------------------
	///  自分の下の画面に対してタッチＯＦＦ通知を行う
	---------------------------------------------------------------------------------------------*/
	root_pos.X  = (GFX_POS)LOWORD(lParam2);
	root_pos.Y  = (GFX_POS)HIWORD(lParam2);
	for(i = 0; i < pprgGlobal->getmaxopen(); i++){
		if(pprgGlobal->getchildrunwindow(i) && pprgGlobal->getchildrunwindow(i)->getwnd() != hWnd){
			/// ポップアップ画面に対してＯＦＦ通知を送信する
#ifndef _LINUX
			win_get_win_status(&winstat, pprgGlobal->getchildrunwindow(i)->getwnd()->win);
#else
			pprgGlobal->getchildrunwindow(i)->getwnd()->win.GetRect(winstat);
#endif
			if( (root_pos.X > winstat.x) && (root_pos.Y > winstat.y) ) {
				/// 画面がタッチした位置にある場合のみ通知。
				win_pos.X = root_pos.X - winstat.x;
				win_pos.Y = root_pos.Y - winstat.y;
				PostMessage(pprgGlobal->getchildrunwindow(i)->getwnd(),WM_LBUTTONUP,MK_LBUTTON,
													((win_pos.Y << 16)+(win_pos.X/* | 0x80000000*/)) );
			}
			
		}
	}

	return (1);
}

/**
 * ＯＮ状態をクリアーする必要があるかどうか検査し、必要あれば強制ＯＦＦ処理要求を通知する関数です \n
 * モーダル画面を表示する場合に呼び出し、各部品に対してIPPI_EVENT_COMPULSIVEOFFイベント要求を発行する。
 * @param HWND hWnd \n
 * 			I: 対象ウィンドウ・ハンドル \n
 * @param PPANEL_RUN_GLOBAL pprgGlobal \n
 * 			I: RUN専用GLOBAL構造体のポインタ  \n
 * @param PPANEL_RUN_WINDOW pprwGlobal \n
 * 			I: ウィンドウ毎GLOBAL構造体のポインタ  \n
 * @param int mode \n
 * 			I: 処理モード 0:ﾓｰﾀﾞﾙ画面のみ/1:すべて対象(後でOFFするもの以外)/2:指定画面対象(後でOFFするもの含む) \n
 *
 * @return int  0 : 無処理\n
 *		        1 : 正常終了\n
 *		       -1 : 異常終了\n
 *
 * @see  PNLChildWndProc(), ForOmronSystemCheck(),MessageBoxWndProc(),PopupMenuWndProc()\n
 * @todo 1. 2008.08.01 [NSV810] NS15 ｱﾅﾛｸﾞﾀｯﾁﾊﾟﾈﾙ対応 ﾀｯﾁON中部品情報保持領域をｸﾘｱする処理追加
 * @note NSV6ON残り対策時に追加。
 *
 */
int WINAPI PNLEventClearCheck(HWND hWnd, PPANEL_RUN_GLOBAL pprgGlobal, PPANEL_RUN_WINDOW pprwGlobal, int mode )
{
	int i,j,nMax;
	PPANEL_DATA *ppnlTemp;

	/*-------------------------------------------------------------------------------------------
	///  事前検査
	---------------------------------------------------------------------------------------------*/
	if(hWnd==NULL || pprgGlobal==NULL || pprwGlobal==NULL) {
		return (-1);
	}

	/// 今からOPENする画面がモーダル画面かどうか検査
	switch( mode ) {
	case  0 :				// ﾓｰﾀﾞﾙ画面のみの場合か？
		if( pprgGlobal->getmodalwindow()!=hWnd ) {
			return (0);										// ﾓｰﾄﾞﾚｽ画面表示なので処理しない
		}
		break;
	case  2 :				// 入力中のものを強制OFFする？
#ifdef _MOVEPOPW
		if( wincmn->getuiEventChkTbl(0) == (TOUCH_ON_EVENT_SET|TOUCH_ON_EVENT_POST)) {
			// 画面が移動されているため、移動分OFFSETかける
			wincmn->setuiEventChkTbl(1, wincmn->getuiEventChkTbl(1)+OFFSET_X);
			wincmn->setuiEventChkTbl(2, wincmn->getuiEventChkTbl(2)+OFFSET_Y);
		} else {
			wincmn->setuiEventChkTbl(0, 0);
			wincmn->setuiEventChkTbl(3, NULL);
		}
#endif
		/* APT04-053:ONｲﾍﾞﾝﾄ終了時にｸﾘｱするのでPOST時はここではｸﾘｱ禁止 */
		if( (wincmn->getuiEventChkTbl(0) & TOUCH_ON_EVENT_POST) == 0 ){
			wincmn->setuiEventChkTbl(0, 0);
			wincmn->setuiEventChkTbl(3, NULL);
		}
		break;
	default:
		break;
	}
	/*-------------------------------------------------------------------------------------------
	///  全表示中部品に強制ＯＦＦ通知を行う
	---------------------------------------------------------------------------------------------*/
	if( mode != 2 ) {
		/// すべての画面が対象
		PNLChangePage( pprwGlobal, NULL, 0, IPPI_EVENT_COMPULSIVEOFF );
	} else {
		/// todo 3. [NSV810]NS15 ﾌｧﾝｸｼｮﾝｷｰのON残り対策
		if( IPSSIsAnalogTouchPanel() ) {
			/// ファンクションキーがON中ならOFF通信しステータスを０にする
			PNLFunctionKeyClearEvent( pprgGlobal );
		}

		/// 指定されたウィンドウにある部品のみ強制OFFする
		ppnlTemp = pprwGlobal->getpdpage();
		nMax     = pprwGlobal->getpfgpage()->nTotalAct;
		///	ウィンドウ内の全部品に通知する
		for( i = 0; i < nMax; i++ ){
			if( ppnlTemp[i] == NULL ){
				break;
			}
			PNLChangePageEvent( pprgGlobal,pprwGlobal, ppnlTemp[i], 
									(IPPI_EVENT_COMPULSIVEOFF | 0x8000), NULL, NULL, 0, 0 );
		}
	}
	return (1);
}

/**
 * IPSSIsAnalogTouchPanelの説明 \n
 * タッチパネルがアナログかデジタルかを返す \n
 * @param	なし \n
 * @return	BOOL \n
 *				TRUE	:アナログタッチパネル \n
 *				FALSE	:デジタルタッチパネル \n
 * @note [NSV810] XGA(NS15)は、ｱﾅﾛｸﾞﾀｯﾁﾊﾟﾈﾙのみなので、解像度で判断する
 */
BOOL IPSSIsAnalogTouchPanel()
{
	char	cResolution = 0;	//解像度(QVGAとそれ以外の識別用)

	/// アナログタッチパネルかどうかは、現状解像度で判断する
	return IsXGAResolution();
}
#ifdef _LINUX
/****************************************************/
/* PnlClearTouchFlags			  		    	*/
/* Function clears the Touch check flag			*/
/* @param PPANEL_DATA		pData		: Parts data pointer */
/* @param bool 				bState		: Flag status*/
/* @return	void \n								*/
/* @note Date(2019.07.10) [NSV3]					*/
/****************************************************/
void PnlSetTouchFlags(PPANEL_DATA pData, bool bState)
{
	pData->bTouchCheck = bState;
	bTouchCheck 	   = bState;
}

/****************************************************/
/* PnlChildWinMoveEventChk			  		    			*/
/* Function checks if there is message is posted while dragging the mouse on window */
/* if it is then post Mouse down event on particular part, function is called when */
/* when there is mouse up event	 */
/* @note Date(2019.08.13) [NSV3]						*/
/****************************************************/
void PnlChildWinMoveEventChk()
{
	int i,j;
	PPANEL_RUN_WINDOW pprwGlobalTemp= NULL;
	PPANEL_RUN_GLOBAL pprgGlobal 	= pprgGlobalData;
	HWND hRootWinH 					= wincmn->getroot_hwnd();
	HWND hTempWinH					= NULL;
	PPANEL_DATA *pppdTemp;
	PPANEL_DATA pData 				= NULL;

	//Getting the Next Root window Handle
	for( i=0; i < wincmn->getchild_wc_cnt(); i++){
		//comparing parent window of child with main root window if it is same
		//then current Window handle is next root window handle
		if(wincmn->getChild_Dataaddr(i)->child_hwnd->win.GetParentWin() == hRootWinH->win.get()){
			break;
		}
	}

	for( j=i+1; j < wincmn->getchild_wc_cnt(); j++){
		hTempWinH = wincmn->getChild_Dataaddr(j)->child_hwnd;
		if(hTempWinH == NULL) continue;

		//Getting window panel information for corresponding window handle
		for(int cnt=0; cnt < wincmn->getchild_cnt(); cnt++){
			if( pprgGlobal->getchildrunwindow(cnt) &&
				pprgGlobal->getchildrunwindow(cnt)->getwnd()->win == hTempWinH->win) {
				pprwGlobalTemp = pprgGlobal->getchildrunwindow(cnt);
				if(pprwGlobalTemp == NULL)
					continue;
				//getting panel page data
				pppdTemp = pprwGlobalTemp->getpdpage();
				if ( pppdTemp == NULL )
					return;

				//finding on which part the mouse dragged
				for ( int k = 0 ; k < (int)pprwGlobalTemp->getpfgpage()->nTotalAct ; k++ )
				{
					if ( pppdTemp[k] == NULL ){
						break;
					}
					pData = pppdTemp[k];
					//if(pData->bTouchCheck)
					if(pData->bMovedOnWndow)
					{
						point pOffPoint;
						pOffPoint.X = pData->rBounds.Xmin + ((pData->rBounds.Xmax - pData->rBounds.Xmin)/2);
						pOffPoint.Y = pData->rBounds.Ymin + ((pData->rBounds.Ymax - pData->rBounds.Ymin)/2);
						SendMessage(pprwGlobalTemp->getwnd(),WM_LBUTTONUP,    MK_LBUTTON, (pOffPoint.Y << 16)+pOffPoint.X);
						pData->bTouchCheck = false;
						pData->bMovedOnWndow = false;
					}
				}
			}
		}
	}
}
/****************************************************/
/* ConvertWcharToCharString			  		    	*/
/* function converts wide char string to char string 	*/
/* @param char*				dst			: holds the converted string*/
/* @param WCHAR* 			src			: Source widechar string*/
/* @note Date(2019.07.10) [NSV3]					*/
/****************************************************/
void ConvertWcharToCharString(char* dst, WCHAR* src)
{
	int len = wcslen(src);
	int cnt = 0;
	while(cnt<len)
	{
		dst[cnt] = (char)src[cnt];
		cnt++;
	}
	dst[cnt] = 0;
}

/****************************************************/
/* PnlIsTopWindow			  		    			*/
/* Function checks whether window is on top of the stack*/
/* @param HWND					  Hwin			: Window Handle*/
/* @param std::vector<xw::Window> child			: list of window stack*/
/* @return	bool \n								*/
/* 				false : Hwin not on top of stack	*/
/*				true  : Hwin on top of stack		*/
/* @note Date(2019.08.13) [NSV3]					*/
/****************************************************/
bool PnlIsTopWindow(HWND Hwin, std::vector<xw::Window> child)
{
	xw::Window  wCurWin;
	int dElemCnt = 0;
	if((dElemCnt = child.size()) == 0)
		return false;
	//get the index number of current window in stack
	for(int cnt = 0; cnt<dElemCnt; cnt++)
	{
		wCurWin = child.at(cnt);
		if(wCurWin.get() == Hwin->win.get()){
			if(cnt == dElemCnt-1){
				return true;
			}
		}
	}
	return false;
}
/****************************************************/
/* PnlRestackWindows			  		    			*/
/* Fucntion restacks the Hwin on top of the window stack*/
/* @param HWND					  Hwin			: Window Handle*/
/* @param std::vector<xw::Window> child			: list of window stack*/
/* @note Date(2019.08.13) [NSV3]					*/
/****************************************************/
void PnlRestackWindows(HWND Hwin, std::vector<xw::Window> child){
	int dElemCnt = 0;
	xw::Window wCurWin;
	xw::Display& display = xw::Display::GetDefault();
	xw::Window win = display.DefRootWindow();
	std::vector<xw::Window> RestackChild;

	if((dElemCnt = child.size()) == 0)
		return;

	RestackChild.push_back( Hwin->win );
	//get the index number of current window in stack
	for(int cnt = dElemCnt-1; cnt>=0; cnt--)
	{
		wCurWin = child.at(cnt);
		if(wCurWin.get() == Hwin->win.get()){
			continue;
		}
		RestackChild.push_back( wCurWin );
	}
	win.RestackWindows(RestackChild,dElemCnt);
}

/****************************************************/
/* PnlChkOverlapWindow			  		    			*/
/* Function checks the window overlaping and returns the */
/* and returns the stack position of upper window in overlap region*/
/* @param HWND					  Hwin			: Window Handle*/
/* @param std::vector<xw::Window> child			: list of window stack*/
/* @param point					  ptMouse		: Mouse Point*/
/* @return	int  \n								*/
/* 				-1	   		: Non window overlaping	*/
/*				Nonzero  	: stacking number of window*/
/* @note Date(2019.08.13) [NSV3]					*/
/****************************************************/
int PnlChkOverlapWindow(HWND Hwin, std::vector<xw::Window> child, point ptMouse)
{
	rect 		rCurWinrect;
	rect 		rWinrect;
	rect 		rDstrect;
	int  		dElemCnt, cnt, dCurWinPos = -1;
	xw::Window  wCurWin;
	if((dElemCnt = child.size()) == 0)
		return -1;

	rCurWinrect = GetWinDimension(Hwin->win);

	//get the index number of current window in stack
	for(cnt = 0; cnt<dElemCnt; cnt++)
	{
		wCurWin = child.at(cnt);
		if(wCurWin.get() == Hwin->win.get()){
			dCurWinPos = cnt;
			break;
		}
	}
	//check for window overlap and get the index pos of upper window
	//in overlap region
	for(cnt = 0; cnt<dElemCnt; cnt++){
		wCurWin = child.at(cnt);
		if(wCurWin.get() == Hwin->win.get()) continue;
		rWinrect = GetWinDimension(wCurWin);
		incept_rect(&rCurWinrect, &rWinrect, &rDstrect);
		if(point_in_rect(&ptMouse, &rDstrect) == 1){
			if(cnt > dCurWinPos ) dCurWinPos = cnt;
		}
	}

	return dCurWinPos;

}
/****************************************************/
/* PnlChkMoveOnWindow			  		    			*/
/* function checks whether mouse moves over window by dragging */
/* and posts the Button down or up event on the part	 */
/* @param PPANEL_RUN_WINDOW	pprwGlobal	: RUN common window information*/
/* @param WPARAM 			uParam		: Button state (content of button.button_state in MAUI message)*/
/* @param LPARAM 			lParam		: Touch coordinates (X: LOW, Y = HI)*/
/* @return	bool \n								*/
/* 				false : mouse not moved over window		*/
/*				true  : Mouse moved over window			*/
/* @note Date(2019.08.13) [NSV3]						*/
/****************************************************/
bool PnlChkMoveOnWindow(PPANEL_RUN_WINDOW pprwGlobal,WPARAM uParam, LPARAM lParam)
{
	int i,j;
	point 				ptMouse		= {0};				// マウス座標保持用ワーク
	point 				ptMouseW	= {0};				// マウス座標保持用ワーク
	std::vector<xw::Window> child;
	xw::Window Parent;
	xw::Window StackWin;

	if ( pprwGlobal == NULL )
		return(0);
	PPANEL_DATA *pppdTemp;
	PPANEL_DATA pData 				= NULL;
	rect 		*prectFrame 		= NULL;
	PPANEL_RUN_GLOBAL pprgGlobal 	= pprgGlobalData;
	PPANEL_RUN_WINDOW pprwGlobalTemp= NULL;
	HWND hCurWinH 					= pprwGlobal->getwnd();
	HWND hRootWinH 					= wincmn->getroot_hwnd();
	HWND hRoot1WinH 				= NULL;
	HWND hTempWinH 					= NULL;
	bool ret						= false;
	rect rPrect,rCurRect,rTempRect;
#ifndef _LINUX
	ptMouse.X = (short)LOWORD(lParam);
	ptMouse.Y = (short)HIWORD(lParam);
#else
	ptMouse.X = (short)LOWORD(uParam);
	ptMouse.Y = (short)HIWORD(uParam);
#endif
	//Getting the current Win handle dimension
	rCurRect = GetWinDimension(hCurWinH->win);

	//Getting the Next Root window Handle
	for( i=0; i < wincmn->getchild_wc_cnt(); i++){
		//comparing parent window of child with main root window if it is same
		//then current Window handle is next root window handle
		if(wincmn->getChild_Dataaddr(i)->child_hwnd->win.GetParentWin() == hRootWinH->win.get()){
			hRoot1WinH = wincmn->getChild_Dataaddr(i)->child_hwnd;
			hRoot1WinH->win.QueryTree(&Parent,&child);
			break;
		}
	}

	//if current window handle is same as first next root window
	//then return with false
#ifndef _LINUX
	if(hRoot1WinH == hCurWinH) return false;
#endif

	//if curren winhandle is not equal to root handle
	//then check for that mouse is moved outside the child window
	//if it is outside of the child window then continue with the next execution
	if(hCurWinH != hRoot1WinH){
		//Geting child window dimension
		rTempRect = GetWinDimension(hCurWinH->win);
		if(PnlIsTopWindow(hCurWinH, child)){

			if( point_in_rect(&ptMouse, &rTempRect) == 1)
				return false;
		}
	}

	//searching for window other than first root window
	//where mouse moves on
	int index;
	for( j=i+1; j < wincmn->getchild_wc_cnt(); j++){
		hTempWinH = wincmn->getChild_Dataaddr(j)->child_hwnd;
		if(hTempWinH == NULL) continue;
		//if child window handle is same as the current window handle
		//then continue with the next child
		//if((hTempWinH == hCurWinH)||(hTempWinH == hRoot1WinH)) continue; // TBD
		if(hTempWinH == hRoot1WinH) continue;

		//Geting child window dimension
		rTempRect = GetWinDimension(hTempWinH->win);


		//get the child window information and check whether
		//touch point is moved on particular part
		if( point_in_rect(&ptMouse, &rTempRect) != 1)
			continue;
		//===============================================================
		//[NSV3 Porting]:: Overlap changes
		//===============================================================

		index = PnlChkOverlapWindow(hTempWinH, child, ptMouse);
		if(index == -1)
			SetForegroundWindow(hTempWinH);
		else{
			StackWin = child.at(index);
			for(int cnt1=i+1; cnt1 < wincmn->getchild_wc_cnt(); cnt1++){
				hTempWinH = wincmn->getChild_Dataaddr(cnt1)->child_hwnd;
				if(hTempWinH == NULL) continue;
				if(hTempWinH->win.get() == StackWin.get())
					break;
			}
			SetForegroundWindow(hTempWinH);
		}
		PnlRestackWindows(hTempWinH,child);
		break;
	}
	if(j >= wincmn->getchild_wc_cnt()) return false;
	if(hTempWinH == hRoot1WinH) return false;
	ret = true;
		//Getting window panel information for corresponding window handle
		for(int cnt=0; cnt < wincmn->getchild_cnt(); cnt++){
			if( pprgGlobal->getchildrunwindow(cnt) &&
				pprgGlobal->getchildrunwindow(cnt)->getwnd()->win == hTempWinH->win) {
				//Geting child window dimension
				rTempRect = GetWinDimension(hTempWinH->win);
				//calculating mouse point according to current window
				ptMouseW.X = ptMouse.X - rTempRect.Xmin;
				ptMouseW.Y = ptMouse.Y - rTempRect.Ymin;
				pprwGlobalTemp = pprgGlobal->getchildrunwindow(cnt);
				if(pprwGlobalTemp == NULL)
					continue;
				//getting panel page data
				pppdTemp = pprwGlobalTemp->getpdpage();
				if ( pppdTemp == NULL )
					return(0);

				//finding on which part the mouse dragged
				for ( int k = 0 ; k < (int)pprwGlobalTemp->getpfgpage()->nTotalAct ; k++ )
				{
					if ( pppdTemp[k] == NULL ){
						break;
					}
					pData = pppdTemp[k];

					if ( (PNLEvent(pprwGlobalTemp->getwnd(), pppdTemp[k], pprwGlobalTemp,
							PRECHECK_EVENT, &ptMouseW, 0, NULL, NULL, 0, 0, 0)) > 0 ){
						PNLOffsetRect(&pppdTemp[k]->rBounds, &rPrect, prectFrame);
						if( point_in_rect(&ptMouseW, &rPrect) != 1)
							continue;
						if(!pData->bMovedOnWndow){

/*TBD : Need to add code for overlap part checking is remaining*/

							pData->bTouchCheck = true;
							pData->bMovedOnWndow = true;
							//if moves on part then send Mouse down and up event on part
							SendMessage(pprwGlobalTemp->getwnd(),WM_LBUTTONDOWN,  MK_LBUTTON, (ptMouseW.Y << 16)+ptMouseW.X);
//							PostMessage(pprwGlobalTemp->getwnd(),WM_LBUTTONUP,    MK_LBUTTON, (ptMouseW.Y << 16)+ptMouseW.X);

						}
						ret = true;
						break;
					}
					else{
						if(pData->bMovedOnWndow)
						{
							point pOffPoint;
							pOffPoint.X = pData->rBounds.Xmin + ((pData->rBounds.Xmax - pData->rBounds.Xmin)/2);
							pOffPoint.Y = pData->rBounds.Ymin + ((pData->rBounds.Ymax - pData->rBounds.Ymin)/2);
							SendMessage(pprwGlobalTemp->getwnd(),WM_LBUTTONUP,    MK_LBUTTON, (pOffPoint.Y << 16)+pOffPoint.X);
							pData->bTouchCheck = false;
							pData->bMovedOnWndow =false;
						}
					}
				}
			}
		}
	return ret;
}

/****************************************************/
/* PnlChkMouseMovePartEnter			  		    	*/
/* function used to check whether mouse is entered	*/
/* in parts region displayed and depending on ON or OFF */
/* status of the part MouseUp or MouseDown message is posted*/
/* @param PPANEL_RUN_WINDOW	pprwGlobal	: RUN common window information*/
/* @param WPARAM 			uParam		: Button state (content of button.button_state in MAUI message)*/
/* @param LPARAM 			lParam		: Touch coordinates (X: LOW, Y = HI)*/
/* @return	short \n								*/
/* 				0 : Mouse not entered on part		*/
/*				1 : Mouse entered on part			*/
/* @note Date(2019.07.10) [NSV3]					*/
/****************************************************/
short PnlChkMouseMovePartEnter(PPANEL_RUN_WINDOW pprwGlobal,WPARAM uParam, LPARAM lParam)
{
	PPANEL_DATA *pppdTemp;
	PPANEL_DATA pData 		= NULL;
	point 		ptMouse		= {0};
	point		ptOffPoint  = {0};
	rect 		rectR;
	rect 		*prectFrame = NULL;
	rect 		rectChk;


	if ( pprwGlobal == NULL )
		return(0);
//============================================================================
// [NSV3 Porting] <Changes done to avoid touch event control to other windows>
//============================================================================
#ifndef _LINUX
//checking Window handle with current event handle window
//if event is not on modal window then return
	if( pprwGlobal->getrunglobal()->getmodalwindow() != NULL &&
		pprwGlobal->getrunglobal()->getmodalwindow() != pprwGlobal->getwnd()){
		return(0);
	}
//checking if mouse is entered on another window
//and checking if mouse is moved on particular part
//and if it is then returns the true else returns the false
	if(PnlChkMoveOnWindow(pprwGlobal,uParam,lParam))
	{
		return 1;
	}
#else
//checking if mouse is entered on another window
//and checking if mouse is moved on particular part
//and if it is then returns the true else returns the false
	if(PnlChkMoveOnWindow(pprwGlobal,uParam,lParam))
	{
		return 1;
	}
//checking Window handle with current event handle window
//if event is not on modal window then return
	if( pprwGlobal->getrunglobal()->getmodalwindow() != NULL &&
		pprwGlobal->getrunglobal()->getmodalwindow() != pprwGlobal->getwnd()){
		return(0);
	}
#endif/*_LINUX*/
	pppdTemp = pprwGlobal->getpdpage();
	if ( pppdTemp == NULL )
		return(0);

	ptMouse.X = (short)LOWORD(lParam);
	ptMouse.Y = (short)HIWORD(lParam);

	for ( int i = 0 ; i < (int)pprwGlobal->getpfgpage()->nTotalAct ; i++ )
	{
		if ( pppdTemp[i] == NULL ){
			break;
		}
		pData = pppdTemp[i];
		if ( (PNLEvent(pprwGlobal->getwnd(), pppdTemp[i], pprwGlobal,
				PRECHECK_EVENT, &ptMouse, 0, NULL, NULL, 0, 0, 0)) > 0 ){

			PNLOffsetRect(&pppdTemp[i]->rBounds, &rectR, prectFrame);
			memcpy( &rectChk, &rectR, sizeof(rect) );
			rectChk.Xmax -= 1;
			rectChk.Ymax -= 1;
			if ( point_in_rect(&ptMouse, &rectChk) != 1){
				continue;
			}
			else{
				ptOffPoint.X = (short)rectChk.Xmin+((rectChk.Xmax-rectChk.Xmin)/2);
				ptOffPoint.Y = (short)rectChk.Ymin+((rectChk.Ymax-rectChk.Ymin)/2);
				//checkes the status of part on or not 
				if((pData->cDownUp > 0) && (pData->nSelected == 1)){
					//checks if mouse move button down message is posted
					if(pData->bTouchCheck)
					{
						//changed the button move touch to false
						PnlSetTouchFlags(pData,false);
//						SendMessage(pprwGlobal->getwnd(),WM_LBUTTONUP,  MK_LBUTTON, (ptOffPoint.Y << 16)+ptOffPoint.X); //TBD : To check
						PostMessage(pprwGlobal->getwnd(),WM_LBUTTONUP,  MK_LBUTTON, (ptMouse.Y << 16)+ptMouse.X);
					}
				}
				else{
					char *cpIDstr = (char*)malloc(10);
					ConvertWcharToCharString(cpIDstr,pData->szPartsName);
					PPANEL_BUTTON1_RUN pb = (PPANEL_BUTTON1_RUN)pData->pnlContents.vContents;
					if((strcmp(cpIDstr,"PB") == 0) && (pb->nAction == BUTTON_ACTION_MOMENTARY))
					{
						if(!bPbTouchCheck){
						if(pData->bTouchCheck)
							pData->bTouchCheck = false;
						bPbTouchCheck = true;
						PostMessage(pprwGlobal->getwnd(),WM_LBUTTONDOWN,  MK_LBUTTON, (ptMouse.Y << 16)+ptMouse.X);
//						PostMessage(pprwGlobal->getwnd(),WM_LBUTTONUP,  MK_LBUTTON, (ptMouse.Y << 16)+ptMouse.X);
						}
					}
					else if((pData->wType == ACT_FRAME) && (!pData->bTouchCheck) && (bBtnPressCnfrm)){
						PnlSetTouchFlags(pData,true);
//						SendMessage(pprwGlobal->getwnd(),WM_LBUTTONDOWN,  MK_LBUTTON, (ptOffPoint.Y << 16)+ptOffPoint.X);//TBD : To check
						SendMessage(pprwGlobal->getwnd(),WM_LBUTTONDOWN,  MK_LBUTTON, (ptMouse.Y << 16)+ptMouse.X);
//						SendMessage(pprwGlobal->getwnd(),WM_LBUTTONUP,  MK_LBUTTON, (ptMouse.Y << 16)+ptMouse.X);
					}
					//parts status ON or OFF and chekes whether button is pressed before mouse move
					//else if((strcmp(cpIDstr,"PB") != 0) && (pb->nAction != BUTTON_ACTION_MOMENTARY) && (!pData->bTouchCheck) && (bBtnPressCnfrm)){
					else if((!pData->bTouchCheck) && (bBtnPressCnfrm)){
						//changed the button move touch to true
						PnlSetTouchFlags(pData,true);
//						SendMessage(pprwGlobal->getwnd(),WM_LBUTTONDOWN,  MK_LBUTTON, (ptOffPoint.Y << 16)+ptOffPoint.X);//TBD : To check
						PostMessage(pprwGlobal->getwnd(),WM_LBUTTONDOWN,  MK_LBUTTON, (ptMouse.Y << 16)+ptMouse.X);
					}
					free(cpIDstr);
				}

				return 1;
			}
		}
	}
	return 0;
}
/****************************************************/
/* PnlChkMouseMovePartOverlapEnter			  		    	*/
/* fucntion checks whether parts are overlapped or not 	*/
/* If touch is dragged on overlapped region then event will */
/* be posted on that particular part						*/
/* @param PPANEL_RUN_WINDOW	pprwGlobal	: RUN common window information*/
/* @param WPARAM 			uParam		: Button state (content of button.button_state in MAUI message)*/
/* @param LPARAM 			lParam		: Touch coordinates (X: LOW, Y = HI)*/
/* @param PPANEL_DATA		ppdOnData	: On Parts data		*/
/* @return	short \n								*/
/* 				0 : Parts are not overlapped		*/
/*				1 : parts are overlapped and message is posted	*/
/* @note Date(2019.07.10) [NSV3]					*/
/****************************************************/
bool PnlChkMouseMovePartOverlapEnter(PPANEL_RUN_WINDOW pprwGlobal,WPARAM uParam, LPARAM lParam, PPANEL_DATA ppdOnData)
{
	PPANEL_DATA *pppdTemp;
	PPANEL_DATA pData 		= NULL;
	point 		ptMouse		= {0};
	point 		ptOffPoint	= {0};				// OFF座標
	rect 		rectR,rectO,rectD;
	rect 		*prectFrame = NULL;
	rect 		rectChk;

	if ( pprwGlobal == NULL )
		return(0);
	pppdTemp = pprwGlobal->getpdpage();
	if ( pppdTemp == NULL )
		return(0);


	ptMouse.X = (short)LOWORD(lParam);
	ptMouse.Y = (short)HIWORD(lParam);
	PNLOffsetRect(&ppdOnData->rBounds, &rectO, prectFrame);
	ptOffPoint.X = (short)rectChk.Xmin+((rectChk.Xmax-rectChk.Xmin)/2);
	ptOffPoint.Y = (short)rectChk.Ymin+((rectChk.Ymax-rectChk.Ymin)/2);

	for ( int i = 0 ; i < (int)pprwGlobal->getpfgpage()->nTotalAct ; i++ )
	{
		if ( pppdTemp[i] == NULL ){
			break;
		}
		pData = pppdTemp[i];
		if ( (PNLEvent(pprwGlobal->getwnd(), pppdTemp[i], pprwGlobal,
				PRECHECK_EVENT, &ptMouse, 0, NULL, NULL, 0, 0, 0)) > 0 ){

			if(pData->wID == ppdOnData->wID)
				continue;

			PNLOffsetRect(&pppdTemp[i]->rBounds, &rectR, prectFrame);
			memcpy( &rectChk, &rectR, sizeof(rect) );
			rectChk.Xmax -= 1;
			rectChk.Ymax -= 1;
			if(incept_rect(&rectChk, &rectO, &rectD)){
				if((ppdOnData->bTouchCheck) && (pData->wID > ppdOnData->wID)){
					//PostMessage(pprwGlobal->getwnd(),WM_LBUTTONUP,  MK_LBUTTON, (ptOffPoint.Y << 16)+ptOffPoint.X);
					SendMessage(pprwGlobal->getwnd(),WM_LBUTTONUP,  MK_LBUTTON, (ptOffPoint.Y << 16)+ptOffPoint.X);
					PnlSetTouchFlags(ppdOnData,false);
					//changed the button move touch to true
					//PostMessage(pprwGlobal->getwnd(),WM_LBUTTONDOWN,  MK_LBUTTON, (ptMouse.Y << 16)+ptMouse.X);
					SendMessage(pprwGlobal->getwnd(),WM_LBUTTONDOWN,  MK_LBUTTON, (ptMouse.Y << 16)+ptMouse.X);
					PnlSetTouchFlags(pData,true);
					return true;
				}
			}
		}
	}
	return false;
}
/****************************************************/
/* PnlChkTwoPartsTouch			  		    	*/
/* function checks whether other part is touched while 	*/
/* current part remains touched (i.e. bBtnPressCnfrm == true)  */
/* if part touched other than current then returns the true else returns false*/
/* @param PPANEL_RUN_WINDOW	pprwGlobal	: RUN common window information*/
/* @param WPARAM 			uParam		: Button state (content of button.button_state in MAUI message)*/
/* @param LPARAM 			lParam		: Touch coordinates (X: LOW, Y = HI)*/
/* @param PPANEL_DATA		ppdOnData	: Current On Parts data		*/
/* @return	bool \n								*/
/* 				false : Parts is not touched other than current		*/
/*				true  : Parts is being touched other than current	*/
/* @note Date(2019.08.08) [NSV3]					*/
/****************************************************/
bool PnlChkTwoPartsTouch(PPANEL_RUN_WINDOW pprwGlobal,WPARAM uParam, LPARAM lParam, PPANEL_DATA ppdOnData)
{
	PPANEL_DATA *pppdTemp;
	PPANEL_DATA pData 		= NULL;
	point 		ptMouse		= {0};
	rect 		*prectFrame = NULL;
	rect 		rectChk,rectR,rectP1,rectP2;

	if ( pprwGlobal == NULL )
		return(0);
	pppdTemp = pprwGlobal->getpdpage();
	if ( pppdTemp == NULL )
		return(0);


	ptMouse.X = (short)LOWORD(lParam);
	ptMouse.Y = (short)HIWORD(lParam);
	PNLOffsetRect(&ppdOnData->rBounds, &rectP1, prectFrame);
	for ( int i = 0 ; i < (int)pprwGlobal->getpfgpage()->nTotalAct ; i++ )
	{
		if ( pppdTemp[i] == NULL ){
			break;
		}
		pData = pppdTemp[i];
		if ( (PNLEvent(pprwGlobal->getwnd(), pppdTemp[i], pprwGlobal,
				PRECHECK_EVENT, &ptMouse, 0, NULL, NULL, 0, 0, 0)) > 0 ){

			PNLOffsetRect(&pppdTemp[i]->rBounds, &rectR, prectFrame);
			//check if same part is touched if it is then check for the
			//other parts on the screen
			if((rectR.Xmin == rectP1.Xmin) && (rectR.Xmax == rectP1.Xmax) &&
			   (rectR.Ymin == rectP1.Ymin) && (rectR.Ymax == rectP1.Ymax))
				continue;
			memcpy( &rectChk, &rectR, sizeof(rect) );
			rectChk.Xmax -= 1;
			rectChk.Ymax -= 1;
			if((point_in_rect(&ptMouse, &rectChk) == 1) && (bBtnPressCnfrm)){
					return true;
			}
		}
	}
	return false;
}





/****************************************************/
/* CheckTouchDragOnCorners			  		    	*/
/* Function checks whether touch drag is on corners of display 	*/
/* @param PPANEL_RUN_WINDOW	pprwGlobal	: RUN common window information*/
/* @param WPARAM 			uParam		: Button state (content of button.button_state in MAUI message)*/
/* @param LPARAM 			lParam		: Touch coordinates (X: LOW, Y = HI)*/
/* @note Date(2019.07.10) [NSV3]					*/
/****************************************************/
void CheckTouchDragOnCorners(PPANEL_RUN_WINDOW pprwGlobal,WPARAM uParam, LPARAM lParam)
{
	point 		ptMouse	= {0};
	int			iCornersTouch;
	int 		iTouchID;
	int 		iCornerTouchID;
	WIN_MSG 	maui_msg;
	PPANEL_RUN_GLOBAL pprgGlobal = pprgGlobalData;

	memset( &maui_msg, 0x00, sizeof(WIN_MSG));

	ptMouse.X = (short)LOWORD(lParam);
	ptMouse.Y = (short)HIWORD(lParam);
	iTouchID = pprwGlobal->hWnd->win.GetTouchID();

	iCornersTouch = GetCornersTouched(ptMouse.X, ptMouse.Y);
	//if Touch Drag present in corner area of display
	if(iCornersTouch != -1)
	{
		//if TouchID not present then send the TouchDown event
		if(CheckTwoTouchID(iTouchID) == -1)
		{
			maui_msg.any_win.wtype = WIN_MSG_BUTTON_DOWN;
			maui_msg.any_win.win = pprwGlobal->hWnd->win.get();
			maui_msg.any_win.windev = pprwGlobal->hWnd->win.GetDisplay();

			maui_msg.button.wtype = WIN_MSG_BUTTON_DOWN;
			maui_msg.button.win = pprwGlobal->hWnd->win.get();
			maui_msg.button.windev = pprwGlobal->hWnd->win.GetDisplay();
			maui_msg.button.root_pos.x = ptMouse.X;
			maui_msg.button.root_pos.y = ptMouse.Y;
			maui_msg.button.position.x = ptMouse.X;
			maui_msg.button.position.y = ptMouse.Y;

			PNLStartSysMenu(&maui_msg, pprgGlobal);
		}
	}
	else{ //If touch drag is outside of Corners
		//if Touch ID present then send Touch UP event
		if(CheckTwoTouchID(iTouchID) != -1)
		{
			maui_msg.any_win.wtype = WIN_MSG_BUTTON_UP;
			maui_msg.any_win.win = pprwGlobal->hWnd->win.get();
			maui_msg.any_win.windev = pprwGlobal->hWnd->win.GetDisplay();

			maui_msg.button.wtype = WIN_MSG_BUTTON_UP;
			maui_msg.button.win = pprwGlobal->hWnd->win.get();
			maui_msg.button.windev = pprwGlobal->hWnd->win.GetDisplay();
			maui_msg.button.root_pos.x = ptMouse.X;
			maui_msg.button.root_pos.y = ptMouse.Y;
			maui_msg.button.position.x = ptMouse.X;
			maui_msg.button.position.y = ptMouse.Y;

			PNLStartSysMenu(&maui_msg, pprgGlobal);
		}
	}
}
#endif/*_LINUX*/

/**
 * PNLMouseMoveの説明 \n
 * マウス移動メッセージ処理 \n
 * @param HWND				hWnd		I:ウィンドウハンドル
 * @param UINT				message		I:タッチＯＮ(=1)／ＯＦＦ(=0)（ＭＡＵＩメッセージのbutton.wtypeの値）
 * @param WPARAM			uParam		I:ボタンの状態（ＭＡＵＩメッセージのbutton.button_stateの内容）
 * @param LPARAM			lParam		I:タッチ座標(X:LOW, Y=HI)
 * @param PPANEL_RUN_WINDOW	pprwGlobal	I:RUN共通ウィンドウ別情報
 * @param WORD				int			I:タッチイベント種別\n
 *										  1)MOUSE_ON_EVENT	タッチＯＮイベント\n
 *										  2)MOUSE_OFF_EVENT	タッチＯＦＦイベント\n
 *										  3)MOUSE_ON_DELAY	タッチＯＮディレイイベント\n
 *										  4)MOUSE_OFF_DELAY	タッチＯＦＦディレイイベント\n
 *										  5)MOUSE_MOVE_EVENT　タッチ移動イベント\n
 * @return	short \n
 *				0	:マウス移動以外の場合
 *				1	:マウス移動の場合
 *
 * 			Issue No.38 ON残り対応が有効の場合、関数の戻り値が拡張されます
 * 				0	:タッチ移動／タッチＯＦＦ以外の場合
 * 				1	:タッチ移動／タッチＯＦＦで、押下中の部品がない場合
 * 				2	:タッチ移動／タッチＯＦＦで、押下中の部品があり、タッチ座標がその部品領域内の場合
 * 				3	:タッチ移動／タッチＯＦＦで、押下中の部品があり、タッチ座標がその部品領域外の場合
 *				タッチＯＦＦの場合は、タッチ座標と部品状態を取得した時点で関数を終了します（部品ＯＦＦ等は行いません）
 * 				これは、タッチＯＦＦ時の部品ＯＦＦ処理は、呼び出し元のMouse.cppにあるからです
 *
 * @note [NSV810] 部品押下中の矩形範囲を超えた場合、押下中部品をＯＦＦさせる。
 */
short WINAPI PNLMouseMove(HWND hWnd, UINT message, WPARAM uParam, LPARAM lParam,
							PPANEL_RUN_WINDOW pprwGlobal, WORD wType)
{
	short				sRet		= 0;
	PPANEL_DATA 		ppdOnData	= NULL;				// 画面データ用ワーク
	PPANEL_DATA 		ppdOnFrameData	= NULL;				// 画面データ用ワーク
	point 				ptMouse		= {0};				// マウス座標保持用ワーク
	point 				ptOffPoint	= {0};				// OFF座標
	rect 				rectR		= {0};				// タッチポイントチェック用
	rect				rectChk		= {0};				// タッチポイントチェック用
	rect				rectChk1	= {0};				// タッチポイントチェック用
	int 				i;
	rect				rectFram	= {0};				// フレーム部品領域
	bool				bForcedOff	= FALSE;			// 強制OFFﾌﾗｸﾞ

	/// マウス移動もしくは、押下中でなければ処理しない。
	if( !pprwGlobal || wType != MOUSE_MOVE_EVENT || message != WIN_MSG_PTR) {
#ifdef NB_V1
/* Issue No.38 ON残り対応 */
/* ON残り対応として、MOUSE_OFF_EVENTの場合も、関数の前半のON部品検出判定を行うように修正 */
		if(( wType == MOUSE_OFF_EVENT) || (wType == MOUSE_OFF_DELAY)){
			/* printf("Debug Message : Touch in MOUSE_OFF\n"); */
		}
		else{
			/* printf("Debug Message : Touch Not Processing\n"); */
			return 0;
		}
#else
		return 0;
#endif			
	}
#ifdef NB_V1
/* Issue No.38 ON残り対応 */
	sRet = 1;
#endif			

//==============================================================
// [NSv3 porting] added changes for checking corners touch while mouse draging	
//==============================================================
#ifdef _LINUX	
	CheckTouchDragOnCorners(pprwGlobal,uParam, lParam);
#endif/*_LINUX*/	
	/// ON中の部品データを取得する
	ppdOnData = pprwGlobal->getppdOnData();
	ppdOnFrameData = pprwGlobal->getppdOnFrameData();
	if( ppdOnData == NULL && ppdOnFrameData == NULL ) {
		/// 他のウィンドウにON中の部品があるかもしれないので、確認する
		PPANEL_RUN_GLOBAL 	pprgGlobal = pprwGlobal->getrunglobal();
		for(i = 0; i < pprgGlobal->getmaxopen(); i++){
			if(pprgGlobal->getchildrunwindow(i) && pprgGlobal->getchildrunwindow(i)->getppdOnData() ){
				pprwGlobal = pprgGlobal->getchildrunwindow(i);
				ppdOnData = pprwGlobal->getppdOnData();
				bForcedOff=TRUE;
				break;
			}
		}
		if( ppdOnData == NULL ) {
//====================================================
// [NSV3 Porting] 
// Function added to check if mouse moves to any part after dragging
// and posts the msg according to state of the part
//====================================================		
#ifdef _LINUX	
			PnlChkMouseMovePartEnter(pprwGlobal,uParam, lParam);
#endif/*_LINUX*/			
			lMoveParam = lParam;
			return 1;
		}
	}

#ifndef NB_V1
/* Issue No.38 ON残り対応 */
	/* ON残り対応で関数の途中終了箇所を増やすため、害がない程度に領域確保を後ろにずらす */
	char* 	 cpIDstr = (char*)malloc(10);//"THW";;
#endif

	// ON中部品データのフレーム領域を取得する
	pprwGlobal->getrectFram( &rectFram );

	///	マウス座標位置取得
	ptMouse.X = (short)LOWORD(lParam);
	ptMouse.Y = (short)HIWORD(lParam);
	
	///	スクロール量を補正しておく(NS本体は不要)
	ptMouse.X += (short)pprwGlobal->getviewHscrollpos();
	ptMouse.Y += (short)pprwGlobal->getviewVscrollpos();
#ifndef _LINUX
	/// 選択中部品矩形内からタッチ座標が外れたかどうか確認
	/// 選択中部品の矩形座標をフレーム分も考慮した座標に変換する
	PNLOffsetRect( &ppdOnData->rBounds, &rectR, &rectFram );
	/// point_in_rect範囲は、１ドット補正が必要
	memcpy( &rectChk, &rectR, sizeof(rect) );
#else
	if(ppdOnData){
		/// 選択中部品矩形内からタッチ座標が外れたかどうか確認
		/// 選択中部品の矩形座標をフレーム分も考慮した座標に変換する
		PNLOffsetRect( &ppdOnData->rBounds, &rectR, &rectFram );
		/// point_in_rect範囲は、１ドット補正が必要
		memcpy( &rectChk, &rectR, sizeof(rect) );
	}
	rectR		= {0};
	if(ppdOnFrameData){
		/// 選択中部品矩形内からタッチ座標が外れたかどうか確認
		/// 選択中部品の矩形座標をフレーム分も考慮した座標に変換する
//		PNLOffsetRect( &ppdOnFrameData->rBounds, &rectR, &rectFram );
		/// point_in_rect範囲は、１ドット補正が必要
		memcpy( &rectChk1, &ppdOnFrameData->rBounds, sizeof(rect) );
	}
#endif/*_LINUX*/
	rectChk.Xmax -= 1;
	rectChk.Ymax -= 1;
#ifdef NB_V1
/* Issue No.38 ON残り対応 */
/* ON残り対応のため、関数の戻り値を拡張 */
/* MOUSE_OFF_EVENTの場合、ここまでの処理を行い、マウス座標とON部品の状態を返す */
	if(point_in_rect(&ptMouse, &rectChk) == 1){
		/* printf("Debug Message : Touch UseOnParts in Parts\n"); */
		sRet = 2;
	}
	else{
		/* printf("Debug Message : Touch UseOnParts out Parts\n"); */
		sRet = 3;
	}
	if(( wType == MOUSE_OFF_EVENT) || (wType == MOUSE_OFF_DELAY)){
		/* printf("Debug Message : Touch Exit Processing From MOUSE_OFF\n"); */
		return sRet;
	}
#endif			

#ifdef NB_V1
/* Issue No.38 ON残り対応 */
	/* ON残り対応で追加した関数の途中終了箇所のあとで領域確保を行うように変更 */
	char* 	 cpIDstr = (char*)malloc(10);//"THW";;
#endif

	if (( point_in_rect(&ptMouse, &rectChk) != 1 || bForcedOff ) && ppdOnData){
		/// オフさせる座標を求める（部品の中心）
		ptOffPoint.X = (short)rectChk.Xmin+((rectChk.Xmax-rectChk.Xmin)/2);
		ptOffPoint.Y = (short)rectChk.Ymin+((rectChk.Ymax-rectChk.Ymin)/2);
//====================================================
// [NSV3 Porting] 
// checkes if mouse move button down message is posted or not
// depending its status mouse move button up message is posted
//====================================================
#ifdef _LINUX
		if(ppdOnData->bTouchCheck){
			rectFram	= {0};
			pprwGlobal->getrectFram( &rectFram );
			if(&rectFram != NULL){
				//SendMessage(pprwGlobal->getwnd(),WM_LBUTTONUP,  MK_LBUTTON, ((ptOffPoint.Y+rectFram.Ymin)<< 16)+(ptOffPoint.X+rectFram.Xmin));
				SendMessage(pprwGlobal->getwnd(),WM_LBUTTONUP,  MK_LBUTTON, (ptOffPoint.Y << 16)+ptOffPoint.X);
				if(ppdOnData->wType == ACT_LABEL){
					pprwGlobal->setppdOnData(NULL);
				}
			}
			else{
//			PostMessage(pprwGlobal->getwnd(),WM_LBUTTONUP,  MK_LBUTTON, (ptOffPoint.Y << 16)+ptOffPoint.X); //TBD : To be check
			SendMessage(pprwGlobal->getwnd(),WM_LBUTTONUP,  MK_LBUTTON, (ptOffPoint.Y << 16)+ptOffPoint.X);
			}
			PnlSetTouchFlags(ppdOnData,false);
//====================================================
// [NSV3 Porting] : TBD -> since some scinarios need to handle
//checks whether two parts are being touched if it is, then
//send the touch down and up event on another part
//====================================================
#ifndef _LINUX
			if(PnlChkTwoPartsTouch(pprwGlobal,uParam, lParam, ppdOnData)){
//				PostMessage(pprwGlobal->getwnd(),WM_LBUTTONDOWN,  MK_LBUTTON, (ptMouse.Y << 16)+ptMouse.X);
//				PostMessage(pprwGlobal->getwnd(),WM_LBUTTONUP,  MK_LBUTTON, (ptMouse.Y << 16)+ptMouse.X);
				SendMessage(pprwGlobal->getwnd(),WM_LBUTTONDOWN,  MK_LBUTTON, (ptMouse.Y << 16)+ptMouse.X);
				SendMessage(pprwGlobal->getwnd(),WM_LBUTTONUP,  MK_LBUTTON, (ptMouse.Y << 16)+ptMouse.X);
			}
#endif
		}
		if(ppdOnFrameData){
			 if(point_in_rect(&ptMouse, &rectChk1) != 1 || bForcedOff){
					ptOffPoint.X = (short)rectChk1.Xmin+((rectChk1.Xmax-rectChk1.Xmin)/2);
					ptOffPoint.Y = (short)rectChk1.Ymin+((rectChk1.Ymax-rectChk1.Ymin)/2);
					SendMessage(pprwGlobal->getwnd(),WM_LBUTTONUP,  MK_LBUTTON, (ptOffPoint.Y << 16)+ptOffPoint.X);
					PnlSetTouchFlags(ppdOnFrameData,false);
			 }
			else if(((ppdOnFrameData->wType == ACT_FRAME)) && (ppdOnFrameData->pnlContents.ppnlFrameRun->nTabCnt > 0)){
				SendMessage(pprwGlobal->getwnd(),WM_LBUTTONUP,  MK_LBUTTON, (ptMouse.Y << 16)+ptMouse.X);
				SendMessage(pprwGlobal->getwnd(),WM_LBUTTONDOWN,  MK_LBUTTON, (ptMouse.Y << 16)+ptMouse.X);
			}
		}
#else/*_LINUX*/
		PostMessage(pprwGlobal->getwnd(),WM_LBUTTONUP,  MK_LBUTTON, (ptOffPoint.Y << 16)+ptOffPoint.X);
#endif/*_LINUX*/		
	}
	else if (ppdOnFrameData){
		if( point_in_rect(&ptMouse, &rectChk1) != 1 || bForcedOff )
		{
			ptOffPoint.X = (short)rectChk1.Xmin+((rectChk1.Xmax-rectChk1.Xmin)/2);
			ptOffPoint.Y = (short)rectChk1.Ymin+((rectChk1.Ymax-rectChk1.Ymin)/2);
			//SendMessage(pprwGlobal->getwnd(),WM_LBUTTONUP,  MK_LBUTTON, (ptOffPoint.Y << 16)+ptOffPoint.X);
			SendMessage(pprwGlobal->getwnd(),WM_LBUTTONUP,  MK_LBUTTON, lMoveParam);
			SendMessage(pprwGlobal->getwnd(),WM_LBUTTONDOWN,  MK_LBUTTON, (ptMouse.Y << 16)+ptMouse.X);
			PnlSetTouchFlags(ppdOnFrameData,false);
		}
		else if(((ppdOnFrameData->wType == ACT_FRAME)) && (ppdOnFrameData->pnlContents.ppnlFrameRun->nTabCnt > 0)){
			//SendMessage(pprwGlobal->getwnd(),WM_LBUTTONUP,  MK_LBUTTON, (ptMouse.Y << 16)+ptMouse.X);
			SendMessage(pprwGlobal->getwnd(),WM_LBUTTONUP,  MK_LBUTTON, lMoveParam);
			SendMessage(pprwGlobal->getwnd(),WM_LBUTTONDOWN,  MK_LBUTTON, (ptMouse.Y << 16)+ptMouse.X);
		}
	}
	else{
		if(ppdOnData){
			if(!PnlChkMouseMovePartOverlapEnter(pprwGlobal,uParam, lParam, ppdOnData)){
				ConvertWcharToCharString(cpIDstr,ppdOnData->szPartsName);
				if(ppdOnData->wType == ACT_TABLE || ppdOnData->wType == ACT_TABLE_USER || ppdOnData->wType == ACT_FRAME ||
						(strcmp(cpIDstr,"THW") == 0)|| (strcmp(cpIDstr,"LST") == 0) || (strcmp(cpIDstr,"DTBL") == 0) ||
						(strcmp(cpIDstr,"ALS") == 0)|| (strcmp(cpIDstr,"CNT") == 0)){
	//====================================================================================================================================
	// [NSV3 Porting] Using condition for frame tab touch counter so that when  touch goes out of part, the part should not become freeze
	//====================================================================================================================================
	#ifdef _LINUX
					if(((ppdOnData->wType == ACT_FRAME)) && (ppdOnData->pnlContents.ppnlFrameRun->nTabCnt > 0)){
						SendMessage(pprwGlobal->getwnd(),WM_LBUTTONDOWN,  MK_LBUTTON, (ptMouse.Y << 16)+ptMouse.X);
						SendMessage(pprwGlobal->getwnd(),WM_LBUTTONUP,  MK_LBUTTON, (ptMouse.Y << 16)+ptMouse.X);
					}else{
						SendMessage(pprwGlobal->getwnd(),WM_LBUTTONUP,  MK_LBUTTON, (ptMouse.Y << 16)+ptMouse.X);
						SendMessage(pprwGlobal->getwnd(),WM_LBUTTONDOWN,  MK_LBUTTON, (ptMouse.Y << 16)+ptMouse.X);
				}
	#else
					SendMessage(pprwGlobal->getwnd(),WM_LBUTTONUP,  MK_LBUTTON, (ptMouse.Y << 16)+ptMouse.X);
					SendMessage(pprwGlobal->getwnd(),WM_LBUTTONDOWN,  MK_LBUTTON, (ptMouse.Y << 16)+ptMouse.X);
	#endif/*_LINUX*/
				}
			}
		}
	}
//====================================================
// [NSV3 Porting] added for LCD hardware check
//====================================================
#ifdef _LINUX
	if(bHTouchCheck){
		SendMessage(pprwGlobal->getwnd(),WM_LBUTTONUP,  MK_LBUTTON, (ptMouse.Y << 16)+ptMouse.X);
		SendMessage(pprwGlobal->getwnd(),WM_LBUTTONDOWN,  MK_LBUTTON, (ptMouse.Y << 16)+ptMouse.X);
	}
#endif/*_LINUX*/
//[NSV3 Porting] Not required for mouse drag other than current window::TBD
#if 0
//====================================================================
// [NSV3 Porting]
//check if mouse drag is entered on any window other than the current
//window and check if mouse is on any part and send the event
//====================================================================
	PnlChkMoveOnWindow(pprwGlobal,uParam, lParam);
#endif
	lMoveParam = lParam;
	free(cpIDstr);
#ifdef NB_V1
/* Issue No.38 ON残り対応 */
/* ON残り対応のため拡張した戻り値を返す*/
	return (sRet);
#else
	return 1;		// 部品内にいるので何もしない
#endif			
}

