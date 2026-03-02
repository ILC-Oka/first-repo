// ============================================================================
// @(h) MOUSE.cpp 2001.03.23 S.Nakata V1.02対応
// @(h) MOUSE.cpp 2000.10.4 s.nakamura 入力禁止を修正
// @(h) MOUSE.cpp 2000.10.4 s.nakamura $SB20の機能をカット
// @(h) MOUSE.cpp

// 修正履歴: 2000.10.31 T.Shimizu 画面切り替えをOFFｲﾍﾞﾝﾄにしたので不要箇所削除（ﾁｬﾀﾘ対策）
// 修正履歴: 2000.12.04 S.Nakata  ﾊﾟｽﾜｰﾄﾞｷｬﾝｾﾙ時(SendMessageでWM_CLOSE)pprgGlobal壊れる件対策
// 修正履歴: 2000.12.08 S.Nakata  $SB19による制御時、画面切替えﾛｯｸしておくように修正
// 修正履歴: 2000.12.25 T.Shimizu ﾎﾞﾀﾝに数値を重ねて入力ﾊﾟｯﾄﾞを開閉した後、ﾎﾞﾀﾝﾀｯﾁ不可になる件対策
// 修正履歴: 2001.03.23 S.Nakata  ﾌﾚｰﾑﾀﾌﾞ切替え不可となる不具合修正（V1.02対応）
// 修正履歴: 2001.04.10 T.Shimizu  タブ無しフレームの時は元々の関数を使用する（V1.02対応）
// 修正履歴: 2001.04.23 S.Nakata   タブ内の部品に関しても元々の関数を使用する（V1.02対応）
// 修正履歴: 2001.10.03 T.Shimizu  タッチ対象外時のタッチチェック戻り値変更（Sony No9対応）
// 修正履歴: 2001.12.20 S.Nakata   部品上に表を重ねた場合の不具合修正（APT01-077対応）

//	
//	子ウィンドウ マウスクリック処理
//
// Date: 2018.08.17 ver 1.1 [NSV3 Porting]: Agiliad
#include "IPSSCommonInclude.h"
#include "PnlDlog.h"
#include "RCDLLH.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

// prottype define
#define RADIO_MODE_START	2
#define KEYIN_PARTS_TYPE	3
#define OUT_OF_RECT_TYPE	5
#define FRAME_DISPTAB_TYPE	8		// 表示中のタブ押下
#define FRAME_TAB_TYPE		9		// フレームの切替タブ押下
#define LOCAL_WRITE_GO		10		// Local device の書き込みが必要
#define PRECHECK_BEEPOFF	11		// タッチ音個別off指定有り 2003.02.25

#ifdef _LINUX
extern COMMON_DATA *wincmn;			// 00.9.4 K.Konomi 追加
extern BOOL fPageChange;
//===================================
// [NSV3 Porting]
//===================================
#ifdef _LINUX
extern bool bTouchCheck;			//externing variable to get the mouse move touch status
#endif/*_LINUX*/
/* FFBM-1381 フレーム上の部品にも対応 (パラメータ追加)*/
short PNLTouchCheck(HWND hwnd, PPANEL_DATA ppdOrg, WORD wType, point *ptMouse, rect *prectFrame,PPANEL_RUN_WINDOW pprwGlobal);	// 00.9.2 引数追加
#ifdef SH_4
typedef struct _PDORGSEL {
	WORD wType;
	long lSelected;
	rect rectR;
} PDORGSEL; 
#endif /* SH_4 */
#endif/* _LINUX */

#ifdef NB_V1
/* Issue No.38 ON残り対応 */
/* ON残り対応のため、変数を追加*/
static short mRet_bk = 0;			// PNLMouseMove関数の前回の戻り値
static point ptMouse_bk = {0};		// 前回（部品領域内だった時点）のマウス（タッチ）座標
#endif

/**
* PNLChkWithTouchOutSubの説明 \n
* 同時押し禁止の部品がタッチONされているかを確認する \n
*
* @param PPANEL_RUN_WINDOW	pprwGlobal	I:画面別共通構造体
* @param PPANEL_DATA		*pppdPage 	I:部品データ
* @param PPANEL_DATA 		ppdOrg		I:イベント検査中部品ヘッダ
*
* @return short		0 : イベント処理未実施\n
*						1 : イベント処理実施\n
* @note	2007-07-26 [NSV700] NSV7で新規追加、パラメータ追加し自分自身は検査しないようにする
*/
BOOL PNLChkWithTouchOutSub( PPANEL_RUN_WINDOW pprwGlobal, PPANEL_DATA* pppdPage, PPANEL_DATA ppdOrg)
{
	PPANEL_USER_DLL		ppudData		= NULL;
	PPANEL_FRAME_RUN	ppnlFrameRun	= NULL;
	PPANEL_TABLE_RUN	ppnlTableRun	= NULL; 
	BOOL				bExist			= FALSE;
	WORD				wPage			= 0;
	int					i				= 0;
	int					index			= 0;
	long				lRet			= 0;
	
	if( !pppdPage ){
		return FALSE;
	}
	
	for( i = 0; pppdPage[i]; i++ ){
		switch( pppdPage[i]->wType ){
		case ACT_TABLE:		//  表動画
		case ACT_TABLE_USER://  表動画
			ppnlTableRun = pppdPage[i]->pnlContents.ppnlTableRun;			
			bExist = PNLChkWithTouchOutSub( pprwGlobal, ppnlTableRun->pppnldataCell,ppdOrg );
			if( bExist ){ return bExist; }
			break;
		case ACT_FRAME:		//  フレーム動画
		case ACT_FRAME_USER://  フレーム動画
			ppnlFrameRun = pppdPage[i]->pnlContents.ppnlFrameRun;
			//	表示ページ番号
			wPage = PNLGetFramePage( pppdPage[i],pprwGlobal,0 );
			if ( wPage >= ppnlFrameRun->wPageMax ){				
				return FALSE;	//	範囲外
			}
			bExist = PNLChkWithTouchOutSub( pprwGlobal, ppnlFrameRun->ppppnldataCell[wPage],ppdOrg );
			if( bExist ){ return bExist; }
			break;
		case ACT_USER:		//  ユーザ定義動画
		case ACT_RECT:		// 矩形
		case ACT_OVAL:		// 円
		case ACT_LINE:		// 直線
		case ACT_POLY:		// 多角形
		case ACT_PIE:		// 扇形
		case ACT_ARC:		// 円弧
		case ACT_LINES:		// 連続直線
		case ACT_GROUP:		// Group
		case ACT_ALLOW:		// NSV62:矢印図形
			break;			
		default:
			/// 2007.07.26 自分自身は、検査しない
			if( pppdPage[i] == ppdOrg ){	
				break;
			}
			index = pppdPage[i]->ulSizeOfData;	// ここにDLL index no.がセットされている
			if( pprwGlobal->getrunglobal()->getpartsdllinfoaddr(index)->procIppiOnEvent != NULL ){				
				PANEL_USER_DLL pudData;// = {0};/* MMM *//* delete */
				pudData.setprwGlobal(pprwGlobal);
				pudData.setprgGlobal(pprwGlobal->getrunglobal());
				pudData.setpdData(pppdPage[i]);
				pudData.setpppdPage(pppdPage);				
				pudData.setwnd(pprwGlobal->getwnd());
				
				lRet = 0;
				pprwGlobal->getrunglobal()->getpartsdllinfoaddr( pppdPage[i]->ulSizeOfData )->procIppiOnEvent(
					&pudData, IPPI_EVENT_CHECK_WITHTOUCHOUT , NULL, &lRet );
				if( lRet == 1 ){
					return TRUE;
				}
			}
			break;
		}
	}
	
	return FALSE;
}

/**
* PNLChkWithTouchOutの説明 \n
* 同時押し禁止の部品がタッチONされているかを確認する \n
*
* @param PPANEL_RUN_WINDOW	pprwGlobal	I:画面別共通構造体
* @param PPANEL_DATA ppdOrg			I:イベント検査中部品ヘッダ
*
* @return short		0 : イベント処理未実施\n
*						1 : イベント処理実施\n
* @note	2007-07-26 [NSV700] NSV7で新規追加、パラメータ追加し自分自身は検査しないようにする
*/
BOOL PNLChkWithTouchOut( PPANEL_RUN_WINDOW pprwGlobal, PPANEL_DATA ppdOrg )
{
	return PNLChkWithTouchOutSub( pprwGlobal, pprwGlobal->getpdpage(), ppdOrg );
}

#ifdef _LINUX		// 00.10.27 K.Konomi 選択フラグの強制クリアを追加
/* 2001.03.23 add by S.Nakata (S) */
/*---------------------------------------------------------------------------
//
//  機能     : フレームページ番号取得処理
//  
//  機能説明 : タッチされたフラームのページ番号を返す
//  
//  戻り値   : フレームページ番号
//
//  備考     : タッチカウントで使用
//
----------------------------------------------------------------------------*/
static WORD PNLGetChangeFramePage(PPANEL_DATA ppdOrg,		//
								  point *ptMouse, 			// マウス押下位置
								  PPANEL_FRAME_RUN ppnlAct)	// ﾌﾚｰﾑ動画構造体のﾎﾟｲﾝﾀｰ
{
	WORD wPage = USHRT_MAX;
	
	ASSERT(ppnlAct != NULL);
	
	if(ppnlAct->nWithTab){
		rect	rTab;
		int nMaxPage,nWidth,nHeight;
		nMaxPage = ppnlAct->wPageMax;
		nHeight = (ppnlAct->nTabHeight+1)*18;
		switch(ppnlAct->nDirection){
		case 0:		// top
			rTab.Xmin = ppdOrg->rBounds.Xmin+1;
			rTab.Xmax = ppdOrg->rBounds.Xmax-2;
			rTab.Ymin = ppdOrg->rBounds.Ymin+1;
			rTab.Ymax = ppdOrg->rBounds.Ymin+1+nHeight;
			break;
		case 1:		// down
			rTab.Xmin = ppdOrg->rBounds.Xmin+1;
			rTab.Xmax = ppdOrg->rBounds.Xmax-2;
			rTab.Ymin = ppdOrg->rBounds.Ymax-2-nHeight;
			rTab.Ymax = ppdOrg->rBounds.Ymax-2;
			break;
		case 2:		// left
			rTab.Xmin = ppdOrg->rBounds.Xmin+1;
			rTab.Xmax = ppdOrg->rBounds.Xmin+1+nHeight;
			rTab.Ymin = ppdOrg->rBounds.Ymin+1;
			rTab.Ymax = ppdOrg->rBounds.Ymax-2;
			break;
		case 3:		// right
			rTab.Xmin = ppdOrg->rBounds.Xmax-2-nHeight;
			rTab.Xmax = ppdOrg->rBounds.Xmax-2;
			rTab.Ymin = ppdOrg->rBounds.Ymin+1;
			rTab.Ymax = ppdOrg->rBounds.Ymax-2;
			break;
		}
		if(point_in_rect(ptMouse,&rTab) == 1){		// Tab area
			ASSERT(ptMouse != NULL);
			if(ppnlAct->nDirection < 2){
				nWidth = (rTab.Xmax - rTab.Xmin)/nMaxPage;
				if(nWidth == 0) nWidth = 1;
				wPage = (ptMouse->X - rTab.Xmin)/nWidth;
			} else {
				nWidth = (rTab.Ymax - rTab.Ymin)/nMaxPage;
				if(nWidth == 0) nWidth = 1;
				wPage = (ptMouse->Y - rTab.Ymin)/nWidth;
			}
		}
	}
	return (wPage);
}
/* 2001.03.23 add by S.Nakata (E) */
//
// 画面内の全ての選択フラグ(nSelected)を０にする。このフラグが残っていると
// 仮想キーボードがでない。（同時押し禁止のロジックのため）
//
void PNLClearAllSelectFlag(PPANEL_DATA *pppdTemp,int iSize)
{
	int i,j,iMax;
	PPANEL_DATA *pppdTempw;
	PANEL_CONTENTS pnlContents;    				//  動画のデータポインタ
	
	if(pppdTemp == NULL) return;
	
	ASSERT(iSize >= 0);
	
	for ( i = 0 ; i < (int)iSize ; i++ ){
		if(pppdTemp[i] == NULL )
			break;
		if(pppdTemp[i]->nSelected){				// 選択中？
			pppdTemp[i]->nSelected = 0;
			pppdTemp[i]->cDownUp = 0;
			pppdTemp[i]->cDownUpOrg = 0;		// [NSV700]保持用ｶｳﾝﾀ領域ｸﾘｱ
		}
		if(pppdTemp[i]->wType == ACT_TABLE || pppdTemp[i]->wType == ACT_TABLE_USER){
			PPANEL_TABLE_RUN ppnlAct;      	    		//  表動画データ
			pnlContents = pppdTemp[i]->pnlContents;
			ppnlAct = pnlContents.ppnlTableRun;
			iMax = (int)ppnlAct->nXCell * (int)ppnlAct->nYCell;
			pppdTempw = ppnlAct->pppnldataCell;
			if ( pppdTempw == NULL ) continue;
			PNLClearAllSelectFlag(pppdTempw,iMax);
		}
		if(pppdTemp[i]->wType == ACT_FRAME){
			PPANEL_FRAME_RUN ppnlAct;      	    		//  フレーム動画データ
			pnlContents = pppdTemp[i]->pnlContents;
			ppnlAct = pnlContents.ppnlFrameRun;
			for(j=0;j<ppnlAct->wPageMax;j++){
				//	フレーム内部の部品
				iMax = (int)ppnlAct->pwActNumInPage[j];
				pppdTempw = ppnlAct->ppppnldataCell[j];
				if ( pppdTempw == NULL ) continue;	// no data
				PNLClearAllSelectFlag(pppdTempw,iMax);
			}
		}
	}
}
//
// 全画面内の全ての選択フラグ(nSelected)を０にする。このフラグが残っていると
// 仮想キーボードがでない or 部品を選択できない。（同時押し禁止のロジックのため）
//
void PNLClearAllWinSelectFlag(PPANEL_RUN_GLOBAL pprgGlobal,HWND hWnd)
{
	int k;
	
	ASSERT(pprgGlobal != NULL);
	
	for(k = 0; k < pprgGlobal->getmaxopen(); k++){
		if(pprgGlobal->getchildrunwindow(k) && pprgGlobal->getchildrunwindow(k)->getwnd() != hWnd){
			PNLClearAllSelectFlag(pprgGlobal->getchildrunwindow(k)->getpdpage(),pprgGlobal->getchildrunwindow(k)->getpfgpage()->nTotalAct);
		}
	}
}
#endif

/**
* PNLEventFrameの説明（フレームのイベント処理）\n
* フレーム上にタッチイベント要求があった場合にフレーム内の各部品に対してイベント処理を行う\n
* フレーム自体が入力禁止状態の場合はフレーム内に部品へタッチできない\n
*   NSV5:フレーム制御フラグのA/B接点対応\n
*
* @param HWND				hWnd		I:ウィンドウハンドル
* @param PPANEL_DATA		ppdOrg		I:フレームの部品ヘッダ
* @param PPANEL_RUN_WINDOW	pprwGlobal	I:画面別共通構造体
* @param int				nType		I:イベント種別\n
* @param point*				ptMouse		I:タッチ座標
* @param WORD				wKey		I:ホットキー（未使用）
* @param rect				*prectFrame	I:部品が属する矩形範囲(フレームなのでNULL)
* @param PPANEL_DATA		ppdTable	I:表の部品ヘッダ
* @param WORD				wCellX		I:表のＸ位置
* @param WORD				wCellY		I:表のＹ位置
* @param short				sRetType	I:プリチェック結果
*
* @return short		0 : イベント処理未実施\n
*					1 : イベント処理実施\n
* @note		2004-04-26 NSV6 BCD／BIN対応 \n
*/
static short WINAPI PNLEventFrame(HWND hWnd, PPANEL_DATA ppdOrg, 
								  PPANEL_RUN_WINDOW pprwGlobal, int nType, point *ptMouse, 
								  WORD wKey, rect *prectFrame,
								  PPANEL_DATA ppdTable, WORD wCellX, WORD wCellY,short sRetType)
{
	PPANEL_RUN_GLOBAL pprgGlobal;
    PPANEL_FRAME_RUN ppnlAct = NULL;      	    		//  フレーム動画データ
	PANEL_CONTENTS pnlContents = {0};    				//  動画のデータポインタ
	PPANEL_DATA* pppdTemp = NULL;
	ULONG ulTemp = 0;
	int i = 0,j = 0,k = 0,iIndex = 0;
	int iMax = 0;
	WORD wPage = 0;	/* int wPage */					///[NSV6.261] ﾌﾚｰﾑﾍﾟｰｼﾞ取得関数のｴﾗｰｺｰﾄﾞが0xFFFF.
	///			  ﾌﾚｰﾑﾍﾟｰｼﾞ範囲外ﾁｪｯｸをWORD型で統一するため,WORD型に変更する 2005.10.03
	rect rectR = {0};
	short sRet = 0;
	short nTabFrame=0;							// APT02-072  2002.10.23
	
	ASSERT(ppdOrg != NULL);
	ASSERT(pprwGlobal != NULL);
	
	pprgGlobal = pprwGlobal->getrunglobal();
    pnlContents = ppdOrg->pnlContents;
	ppnlAct = pnlContents.ppnlFrameRun;
	
	//	入力許可を確認
	if ( ppdOrg->nDisped == 0 )
		return sRet;							//	非表示中
	//  NSV5:B接対応
	if ( IPSSIsCtrlFlag(&ppnlAct->numrCtrlInput,ppnlAct->nIndirectInput) == 0 ){
		return sRet;							//	入力禁止中
	}
	//	表示ページ番号
	wPage = PNLGetFramePage(ppdOrg,pprwGlobal,0);
	if ( wPage >= ppnlAct->wPageMax )
	{
		//	範囲外
		return sRet;							//	非表示
	}
	
	if(ppnlAct->nWithTab){
		rect	rTab;
		int nMaxPage,nWidth,nHeight,nPage,iRet;
		nMaxPage = ppnlAct->wPageMax;
		nHeight = (ppnlAct->nTabHeight+1)*18;
		switch(ppnlAct->nDirection){
		case 0:		// top
			rTab.Xmin = ppdOrg->rBounds.Xmin+1;
			rTab.Xmax = ppdOrg->rBounds.Xmax-2;
			rTab.Ymin = ppdOrg->rBounds.Ymin+1;
			rTab.Ymax = ppdOrg->rBounds.Ymin+1+nHeight;
			break;
		case 1:		// down
			rTab.Xmin = ppdOrg->rBounds.Xmin+1;
			rTab.Xmax = ppdOrg->rBounds.Xmax-2;
			rTab.Ymin = ppdOrg->rBounds.Ymax-2-nHeight;
			rTab.Ymax = ppdOrg->rBounds.Ymax-2;
			break;
		case 2:		// left
			rTab.Xmin = ppdOrg->rBounds.Xmin+1;
			rTab.Xmax = ppdOrg->rBounds.Xmin+1+nHeight;
			rTab.Ymin = ppdOrg->rBounds.Ymin+1;
			rTab.Ymax = ppdOrg->rBounds.Ymax-2;
			break;
		case 3:		// right
			rTab.Xmin = ppdOrg->rBounds.Xmax-2-nHeight;
			rTab.Xmax = ppdOrg->rBounds.Xmax-2;
			rTab.Ymin = ppdOrg->rBounds.Ymin+1;
			rTab.Ymax = ppdOrg->rBounds.Ymax-2;
			break;
		}
		if(point_in_rect(ptMouse,&rTab) == 1){		// Tab area
			/* 表示中ページのタブか確認する 2002.10.14 */
			if(nType == PRECHECK_EVENT){
				nTabFrame = 1;	/* タブ内がタッチされた */
				sRet = FRAME_TAB_TYPE;
				if(ppnlAct->nDirection < 2){
					nWidth = (rTab.Xmax - rTab.Xmin)/nMaxPage;
					if(nWidth == 0) nWidth = 1;
					nPage = (ptMouse->X - rTab.Xmin)/nWidth;
				} else {
					nWidth = (rTab.Ymax - rTab.Ymin)/nMaxPage;
					if(nWidth == 0) nWidth = 1;
					nPage = (ptMouse->Y - rTab.Ymin)/nWidth;
				}
				if(nPage >= nMaxPage){ nPage = nMaxPage-1; }
				/* フレーム切替用のタブの場合はフレームタブ処理とする */
				if(nPage != wPage){
					return( FRAME_TAB_TYPE );
				}
			}
			/* フレーム切替タブ押下中はタブ処理中とする */
			else if(nType == PRECHECK_OFF_EVENT){
				nTabFrame = 1;	/* タブ内がタッチされた */
				/* フレーム切り替えタブ押下中の時はカウントあり */
				if(ppdOrg->cDownUp > 0){
					return( FRAME_TAB_TYPE );
				}
			}
			
			
			//$$$$Ver1.10不具合対応  D.tanigawa NS_V11-79 対応<<
			// フレームタブ上のMOUSE_OFF イベントをとらない
			/* ON/OFFのプリチェックとイベント処理を行う 2002.10.14 */
			if( (nType!=MOUSE_ON_EVENT ) &&
				(nType!=MOUSE_ON_DELAY ) &&
				(nType!=MOUSE_OFF_EVENT) &&
				(nType!=MOUSE_OFF_DELAY) &&
				(nType!=PRECHECK_EVENT ) &&
				(nType!=PRECHECK_OFF_EVENT) ){
				return sRet;
			}
			if(nType == MOUSE_ON_EVENT || nType == MOUSE_ON_DELAY){
				if(ppnlAct->nDirection < 2){
					nWidth = (rTab.Xmax - rTab.Xmin)/nMaxPage;
					if(nWidth == 0) nWidth = 1;
					nPage = (ptMouse->X - rTab.Xmin)/nWidth;
				} else {
					nWidth = (rTab.Ymax - rTab.Ymin)/nMaxPage;
					if(nWidth == 0) nWidth = 1;
					nPage = (ptMouse->Y - rTab.Ymin)/nWidth;
				}
				if(nPage >= nMaxPage) nPage = nMaxPage-1;
				if(nPage != wPage){		// frame page change
					
					// 2004-04-27	$SWのBCD／バイナリ対応
					WORD wPageWork = (WORD)nPage;
					PNLCnvIndirectBcdBin(pprgGlobal, TYPE_PAGENO, CNVTYPE_BIN2BCD, &wPageWork);
					nPage = (int)wPageWork;
					
					iRet = PNLWriteAddress(pprwGlobal,&ppnlAct->addressPage,(ULONG)nPage,ppnlAct->numrPage.wLocalNum);
					if(iRet != 1)		// error 
						return sRet;
					
					if( PNLIsWordAddressNum( &ppnlAct->addressPage ) ){
						return LOCAL_WRITE_GO;
					} else {
						// 00/07/26 mod by naka (S) :OS9では、WM_TIMERでの処理をサポートしていないため
#ifndef _LINUX
						// すぐにフレームページ切換
						PostMessage(pprgGlobal->getframewindow(),WM_TIMER,FRAME_TIMER,0);
#endif
						// 00/07/26 mod by naka (E)
						return 1;
					}
				}
			}
			//$$$$Ver1.10不具合対応  D.tanigawa NS_V11-79 対応>>
		}
	}
	//	フレーム内部の部品
	iMax = (int)ppnlAct->pwActNumInPage[wPage];
	pppdTemp = ppnlAct->ppppnldataCell[wPage];
	if ( pppdTemp == NULL )
		return sRet;
	
	pprwGlobal->setclipframe(&ppdOrg->rBounds);
	//	再帰呼出をする
	PNLOffsetRect(&ppdOrg->rBounds, &rectR, prectFrame);
	for ( i = 0 ; i < iMax ; i++ )
	{
		if ( pppdTemp[i] == NULL )
			break;
	}
#ifndef _LINUX		// 2点押し対策 00.9.2 K.Konomi
	if( nType == MOUSE_ON_EVENT || nType == MOUSE_ON_DELAY || nType == MOUSE_OFF_EVENT || nType == MOUSE_OFF_DELAY || nType == KEY_ON_EVENT )
	{
		//前回表示ページでのクリック情報によりフレーム切り替えでアプリケーションエラーとなる件修正 ariyoshi 2000.7.25 ↓
		if(pprwGlobal->geteventparts() != -1)
			//前回表示ページでのクリック情報によりフレーム切り替えでアプリケーションエラーとなる件修正 ariyoshi 2000.7.25 ↑
			i = pprwGlobal->geteventparts() + 1;
	}
#endif
	
	for ( j = i-1 ; j >=0 ; j-- )	// 番号の大きいほう（画面の上のほう）から調べる
	{
		/* V104-005 フレーム上のグループのイベントは無視する 2001.06.08 T.Shimizu */
		if( pppdTemp[j] ){
			if ( pppdTemp[j]->wType == ACT_GROUP ){
				continue;
			}
		}else{
			continue;
		}
		
		if( nType == RADIO_OFF_EVENT ){
			if( ppdOrg->wGroupIndex != pppdTemp[j]->wGroupIndex ) continue;
			sRet = PNLEvent(hWnd, pppdTemp[j], pprwGlobal, RADIO_OFF_EVENT, 
				ptMouse, wKey, &rectR, ppdOrg, wCellX, wCellY,sRetType);
			
#ifdef _LINUX
		} else {
			/* フレーム内のONイベントでテーブルの時は再度プリチェックする 2002.10.10 */
			if( (nType==MOUSE_ON_EVENT || nType == MOUSE_ON_DELAY) && 
				((pppdTemp[j]->wType==ACT_TABLE) || (pppdTemp[j]->wType==ACT_TABLE_USER)) ){
				sRet = PNLEvent(hWnd, pppdTemp[j], pprwGlobal, PRECHECK_EVENT, ptMouse, wKey, 
					&rectR, ppdTable, wCellX, wCellY, 0);
				/* イベント処理しないテーブルなら次のフレーム内部品へ */
				if( sRet == 0 ){
					continue;
				}
			}
			
			sRet = PNLEvent(hWnd, pppdTemp[j], pprwGlobal, nType, ptMouse, wKey, 
				&rectR, ppdTable, wCellX, wCellY,sRetType);
			
			if( sRet >= 1 ){
#else
			}else if ( (sRet = PNLEvent(hWnd, pppdTemp[j], pprwGlobal, nType, ptMouse, wKey,
				&rectR, ppdTable, wCellX, wCellY,sRetType)) >= 1 ){
#endif
				if( sRet == RADIO_MODE_START ){
					iIndex = j;
					for( k = 0; k < iMax; k++ ){
						if ( pppdTemp[k] == NULL )
							break;
						if( k == iIndex) continue;
						if(pppdTemp[k]->wGroupIndex != pppdTemp[iIndex]->wGroupIndex) continue;
						PNLEvent(hWnd, pppdTemp[k], pprwGlobal, RADIO_OFF_EVENT, 
							ptMouse, wKey, &rectR, ppdOrg, wCellX, wCellY,sRetType);
					}
					ppdOrg->wGroupIndex = pppdTemp[iIndex]->wGroupIndex;
				}
#ifdef _LINUX
				/* フレーム内で２点押ししている場合があるので矩形範囲外なら次の部品をチェック */
				/* 2002.11.06 T.Shimizu */
				if((nType==PRECHECK_OFF_EVENT) && (sRet==OUT_OF_RECT_TYPE)){
					continue;
				}
				// APT02-116 以下の処理が必要(ﾀﾌﾞ付きﾌﾚｰﾑ修正時に誤って削除していた) 2003.02.03 T.Shimizu */
				if( nType == PRECHECK_EVENT || nType == PRECHECK_EVENT_ON_DELAY ){
					ppnlAct->nEventParts = j;			// 2003.10.02 Fallos不具合：ﾌﾚｰﾑ毎に保持するように修正
				} else {
					// 00.12.4 K.Konomi Frame内で重なっているときにはPRECHECKでOKの位置まで実行する
					// 2003.10.02 Fallos不具合：ﾌﾚｰﾑ毎に保持するように修正
					if(ppnlAct->nEventParts != -1 && j != ppnlAct->nEventParts){
						if( nType == MOUSE_ON_EVENT || nType == MOUSE_ON_DELAY ){	// 2点押しチェックにかかるので関係ないものはクリアしておく
							if( pppdTemp[j] ){
								pppdTemp[j]->nSelected = 0;
							}else{
								continue;
							}
						}
						/* NSV602:ﾌﾚｰﾑ内でPRECHECK_OFFがOKならその部品を処理する         */
						/*        (部品2点押しの場合があるので無条件にcontinueしてはﾀﾞﾒ) */
						if((nType==PRECHECK_OFF_EVENT || 
							nType == PRECHECK_EVENT_ON_DELAY || nType == PRECHECK_EVENT_OFF_DELAY) && (sRet==1)){
							break;
						}
						continue;
					}
				}
#else
				if( nType == PRECHECK_EVENT || nType == PRECHECK_EVENT_ON_DELAY ){
					pprwGlobal->seteventparts(j);
				}
#endif
				break;
#ifdef _LINUX
			}
#endif
		}
	}
	pprwGlobal->setclipframe(NULL);
	
	/* PRECHECKでタブ上が押されてタブ上にイベント処理する部品が無かった場合はタブ上の処理で返す */
	if( ((nType==PRECHECK_EVENT)     && nTabFrame && (sRet==0)) ||
		((nType==PRECHECK_EVENT_ON_DELAY)		&& nTabFrame && (sRet==0)) ||
		((nType==PRECHECK_OFF_EVENT) && nTabFrame && (sRet==0||sRet==OUT_OF_RECT_TYPE) && ppnlAct->nTabCnt>0) ||
		((nType==PRECHECK_EVENT_OFF_DELAY) && nTabFrame && (sRet==0||sRet==OUT_OF_RECT_TYPE) && ppnlAct->nTabCnt>0) ){
		sRet = FRAME_DISPTAB_TYPE;
	}
	
	return sRet;
}
// MODULE   : PNLEventTbl
// ABSTRACT : 表のイベント実行
// FUNCTION : none
// NOTE     : 
// RETURN   : 
// CREATE   : 98-10-07    普家浩文
// UPDATE   : none
static short WINAPI PNLEventTable(HWND hWnd, PPANEL_DATA ppdOrg, 
								  PPANEL_RUN_WINDOW pprwGlobal, int nType, point *ptMouse, 
								  WORD wKey, rect *prectFrame,
								  PPANEL_DATA ppdTable, WORD wCellX, WORD wCellY,short sRetType)
{
	PPANEL_RUN_GLOBAL pprgGlobal;
    PPANEL_TABLE_RUN ppnlAct;      	    		//  表動画データ
    PANEL_CONTENTS pnlContents;    				//  動画のデータポインタ
	PPANEL_DATA *pppdTemp;
	ULONG ulTemp = 0;
	int i,j,iIndex;
	int iMax;
	rect rectR;
	short sRet = 0;
	
	ASSERT(ppdOrg != NULL);
	ASSERT(pprwGlobal != NULL);
	
	pprgGlobal = pprwGlobal->getrunglobal();
    pnlContents = ppdOrg->pnlContents;
	ppnlAct = pnlContents.ppnlTableRun;
	
	//	入力許可を確認
	if ( ppdOrg->nDisped == 0 )
		return sRet;									//	非表示中
	
	//	表内部の部品
	iMax = (int)ppnlAct->nXCell * (int)ppnlAct->nYCell;
	pppdTemp = ppnlAct->pppnldataCell;
	if ( pppdTemp == NULL )
		return sRet;
	
	//	再帰呼出をする
	PNLOffsetRect(&ppdOrg->rBounds, &rectR, prectFrame);
	for ( i = 0 ; i < iMax ; i++ )
	{
		wCellX = i % ppnlAct->nXCell;
		wCellY = i / ppnlAct->nXCell;
		if ( pppdTemp[i] == NULL )
			break;
		if( nType == RADIO_OFF_EVENT ){
			if( ppdOrg->wGroupIndex != pppdTemp[i]->wGroupIndex ) continue;
			sRet = PNLEvent(hWnd, pppdTemp[i], pprwGlobal, RADIO_OFF_EVENT, 
				ptMouse, wKey, &rectR, ppdOrg, wCellX, wCellY,sRetType);
		}
		else if ( (sRet = PNLEvent(hWnd, pppdTemp[i], pprwGlobal, nType, ptMouse, wKey, 
			&rectR, ppdOrg, wCellX, wCellY,sRetType)) >= 1 ){
			if( sRet == RADIO_MODE_START ){
				iIndex = i;
				for( j = 0; j < iMax; j++ ){
					wCellX = j % ppnlAct->nXCell;
					wCellY = j / ppnlAct->nXCell;
					if ( pppdTemp[j] == NULL )
						break;
					if( j == iIndex) continue;
					if(pppdTemp[j]->wGroupIndex != pppdTemp[iIndex]->wGroupIndex) continue;
					PNLEvent(hWnd, pppdTemp[j], pprwGlobal, RADIO_OFF_EVENT, 
						ptMouse, wKey, &rectR, ppdOrg, wCellX, wCellY,sRetType);
				}
				ppdOrg->wGroupIndex = pppdTemp[iIndex]->wGroupIndex;
			}
			break;
		}
	}
	return sRet;
}
/**
 部品のイベントチェック
 部品の座標をチェックして、部品上にあればイベントの処理を行う。

 @param HWND				hWnd		I:ウィンドウハンドル
 @param PPANEL_DATA			ppdOrg		I:未使用
 @param PPANEL_RUN_WINDOW	pprwGlobal	I:RUN共通ウィンドウ別情報
 @param int					nType		I:イベントのタイプ
 @param point				ptMouse		I:押下座標
 @param WORD				wKey		I:ホットキーのキー種類
 @param rect				prectFrame	I:フレーム矩形情報
 @param PPANEL_DATA			ppdTable	I:表情報
 @param WORD				wCellX		I:
 @param WORD				wCellY		I:
 @param short				sRetType	I:

 @return short   : 0:該当部品でない
			  		1:該当部品として処理した
					2:該当部品として処理した(Radio OFF処理が必要)

 @see		PNLChildWndProc
 @author	98-09-30    普家浩文

 @todo 1.	2003.12.11 2点押しでﾊﾟｽﾜｰﾄﾞを開く場合、ﾀｯﾁ全ｸﾘｱｰ処理が動作していたので削除
 @todo 2.	2004.05.25 APT03-096 ﾏｸﾛで画面切替させるとﾛｯｸする不具合修正
 @todo 3.	2008.07.31 [NSV810] NS15 ｱﾅﾛｸﾞﾀｯﾁﾊﾟﾈﾙ対応
 @todo 4.	2011.04.01 [APT10-062] NS15でフォーカスを伴うとON残りする件を修正
 @todo 5. 2016.03.10 [APT15-021] 操作ログ機能改善対応（シート上部品を区別する）
*/
short WINAPI PNLEvent(HWND hWnd, PPANEL_DATA ppdOrg, PPANEL_RUN_WINDOW pprwGlobal, 
					  int nType, point *ptMouse, WORD wKey, rect *prectFrame, 
					  PPANEL_DATA ppdTable, WORD wCellX, WORD wCellY,short sRetType)
{
	rect rectR;
	POINT pointMouse;
	UINT i;
	PANEL_USER_DLL pudData;
	IPPI_DRAW_PARTS idpDraw;
	long lRet=0;
	BOOL bRet=FALSE;
	WORD wType;
	short sRet=0;
	rect rectChk;			/* APT01-60 タッチポイントチェック用 2001.05.30 T.Shimizu */
	
	if( ppdOrg == NULL ) return 0;

	/*KIMURA 2001/12/25 通信１サイクル待つ start */
	/* 画面描画が終わらない間はコマンドボタン以外は動かない */
	/* APT30-003 ポップアップ画面の入力は許可する 2002.11.19 T.Shimizu */
	ASSERT(pprwGlobal != NULL);
	
	if( (!pprwGlobal->getrunglobal()->getcompletefirstdraw()) && ( CheckSystemDialog( CHK_POPUP_DISP ) == 0) )
	{
		if( ( ppdOrg->wType != ACT_BUTTON3 )&& ( ppdOrg->wType != ACT_BUTTON3_USER ) )
		{
			return (0);			// todo 2. ﾘﾀｰﾝ値が不定値であったため、ﾘﾀｰﾝ0で返すように修正
		}
	}
	/*KIMURA 2001/12/25 通信１サイクル待つ end */
	pudData.setprwGlobal(pprwGlobal);
	pudData.setprgGlobal(pprwGlobal->getrunglobal());
	pudData.setpdData(ppdOrg);
	pudData.setpppdPage(pprwGlobal->getpdpage());
	pudData.setpFrame(prectFrame);
	pudData.setpdTable(ppdTable);
	pudData.setcellX(wCellX);
	pudData.setcellY(wCellY);
	pudData.setwnd(hWnd);
	
	//	まずはイベントタイプのチェック
	switch(nType)
	{
	case MOUSE_ON_EVENT:		//	マウスクリック
		//	枠内か確認
		PNLOffsetRect(&ppdOrg->rBounds, &rectR, prectFrame);
		/* point_in_rect範囲補正 2001.05.30 T.Shimizu ↓*/
		memcpy( &rectChk, &rectR, sizeof(rect) );
		rectChk.Xmax -= 1;
		rectChk.Ymax -= 1;
		if ( point_in_rect(ptMouse, &rectChk) != 1 )
			/* point_in_rect範囲補正 2001.05.30 T.Shimizu ↑*/
			return(0);								//	違う
		ppdOrg->nSelected = 1;
		wType = IPPI_EVENT_MOUSE_ON;
		break;
	case MOUSE_ON_DELAY:		// ONディレイ
		//	枠内か確認
		PNLOffsetRect(&ppdOrg->rBounds, &rectR, prectFrame);
		/* point_in_rect範囲補正 2001.05.30 T.Shimizu ↓*/
		memcpy( &rectChk, &rectR, sizeof(rect) );
		rectChk.Xmax -= 1;
		rectChk.Ymax -= 1;
		if ( point_in_rect(ptMouse, &rectChk) != 1 )
			/* point_in_rect範囲補正 2001.05.30 T.Shimizu ↑*/
			return(0);								//	違う
		ppdOrg->nSelected = 1;
		wType = IPPI_EVENT_MOUSE_ON;
		break;
	case MOUSE_OFF_EVENT:		//	マウスリリース
		//2000.09.01 OS/9 ２点押し対策
#ifdef _LINUX
		/* 表やフレームの時は２つ以上押されている時があるのでオフ処理をしてみなければならない */
		if(ppdOrg->wType == ACT_TABLE || ppdOrg->wType == ACT_TABLE_USER || ppdOrg->wType == ACT_FRAME){
			ppdOrg->nSelected = 0;
			wType = IPPI_EVENT_MOUSE_OFF;
			break;
		} else {
			if(ppdOrg->cDownUp > 0){	// この部品はまだOffではない
				return(0);
			}
		}
#endif
		//	マウスクリック中か確認
		if ( ppdOrg->nSelected == 0 )
			return(0);								//	違う
		ppdOrg->nSelected = 0;
		wType = IPPI_EVENT_MOUSE_OFF;
		break;
	case MOUSE_OFF_DELAY:		//	マウスリリース
		//2000.09.01 OS/9 ２点押し対策
#ifdef _LINUX
		/* 表やフレームの時は２つ以上押されている時があるのでオフ処理をしてみなければならない */
		if(ppdOrg->wType == ACT_TABLE || ppdOrg->wType == ACT_TABLE_USER || ppdOrg->wType == ACT_FRAME){
			ppdOrg->nSelected = 0;
			wType = IPPI_EVENT_MOUSE_OFF;
			break;
		} else {
			if(ppdOrg->cDownUp > 0){	// この部品はまだOffではない
				return(0);
			}
		}
#endif
		//	マウスクリック中か確認
		if ( ppdOrg->nSelected == 0 )
			return(0);								//	違う
		ppdOrg->nSelected = 0;
		wType = IPPI_EVENT_MOUSE_OFF;
		break;
	case KEY_ON_EVENT:			//	ホットキー
		if ( wKey != ppdOrg->wKey )
		{
			//	ホットキーが違うときでも、表・フレームは次を検索
			if ( ppdOrg->wType == ACT_TABLE ||			//  表動画
				ppdOrg->wType == ACT_FRAME||		//  フレーム動画
				ppdOrg->wType == ACT_TABLE_USER ||	//  表動画
				ppdOrg->wType == ACT_FRAME_USER	)	//  フレーム動画
				break;
			return(0);								//	違う
		}
		wType = IPPI_EVENT_HOT_KEY;
		break;
	case RADIO_OFF_EVENT:
		wType = IPPI_EVENT_RADIO_OFF;
		break;
	case PRECHECK_EVENT:		//	部品が指定の座標を含んでいるかを調べる
		//	枠内か確認
		if( sRetType == 0 ){
			PNLOffsetRect(&ppdOrg->rBounds, &rectR, prectFrame);
			/* point_in_rect範囲補正 2001.05.30 T.Shimizu ↓*/
			memcpy( &rectChk, &rectR, sizeof(rect) );
			rectChk.Xmax -= 1;
			rectChk.Ymax -= 1;
			if ( point_in_rect(ptMouse, &rectChk) != 1){
				/* point_in_rect範囲補正 2001.05.30 T.Shimizu ↑*/
				return(0);								//	違う
			}
		}
		
		/* 同時押し禁止の部品がタッチONされていれば，タッチ操作を無効とする */
		if((ppdOrg->wType == ACT_TABLE || ppdOrg->wType == ACT_TABLE_USER || ppdOrg->wType == ACT_FRAME) ){
			/// 表／フレームの場合は、同時押しから除外する。
			;
		} else {
			if( PNLChkWithTouchOut( pprwGlobal,ppdOrg ) ){
				/// 同時押し設定あり
				return 0;
			}
		}
		
		wType = IPPI_EVENT_PRECHECK;
		break;
	case PRECHECK_OFF_EVENT:	//	部品が前回イベントを実行したか調べる
		TRACE0(("PNLEvent "
			"PRECHECK_OFF_EVENT(wID=%d) ppdOrg=%p,nSelected=%d\n",
			ppdOrg->wID, ppdOrg, ppdOrg->nSelected));
		if(ppdOrg->nSelected){
			PNLOffsetRect(&ppdOrg->rBounds, &rectR, prectFrame);
			/* point_in_rect範囲補正 2001.05.30 T.Shimizu ↓*/
			memcpy( &rectChk, &rectR, sizeof(rect) );
			rectChk.Xmax -= 1;
			rectChk.Ymax -= 1;
			if ( point_in_rect(ptMouse, &rectChk) != 1 ) {
				return OUT_OF_RECT_TYPE;	// 部品外の位置でマウスオフ
			}
			/* point_in_rect範囲補正 2001.05.30 T.Shimizu ↑*/
			return 1;
		} else {
			//2000.09.01 OS/9 ２点押し対策
#ifdef _LINUX
			/* 表やフレームの時は２つ以上押されている時があるのでオフ処理をしてみなければならない */
			if(ppdOrg->wType == ACT_TABLE || ppdOrg->wType == ACT_TABLE_USER || ppdOrg->wType == ACT_FRAME){
				PNLOffsetRect(&ppdOrg->rBounds, &rectR, prectFrame);
				/* point_in_rect範囲補正 2001.05.30 T.Shimizu ↓*/
				memcpy( &rectChk, &rectR, sizeof(rect) );
				rectChk.Xmax -= 1;
				rectChk.Ymax -= 1;
				if ( point_in_rect(ptMouse, &rectChk) != 1 ) {
					return 0;	// 部品外の位置でマウスオフ
				}
				/* point_in_rect範囲補正 2001.05.30 T.Shimizu ↑*/
				return 1;
			}
			/// todo . 2007.08.02 [NSV700] ONディレイ中からONイベント送信前にOFFｲﾍﾞﾝﾄ
			/// がきた場合、nSelectedフラグがOFFされるため、元タッチカウンタで判断する
			if( ppdOrg->cDownUpOrg > 0 ) {
				//printf("PRECHECK_OFF_EVENT ppdOrg->cDownUpOrg[%d]\n",ppdOrg->cDownUpOrg );
				PNLOffsetRect(&ppdOrg->rBounds, &rectR, prectFrame);
				memcpy( &rectChk, &rectR, sizeof(rect) );
				rectChk.Xmax -= 1;
				rectChk.Ymax -= 1;
				if ( point_in_rect(ptMouse, &rectChk) != 1 ) {
					return OUT_OF_RECT_TYPE;	// 部品外の位置でマウスオフ
				}
				return 1;
			}
//====================================================
// [NSV3 Porting] 
// making bTouchCheck to false since the buttonpress count is zero
// so forcefully making this flag false
// In PNLChangePageEvent() function when there is compulsive off or Page change event occurs
// button press count and selection variable is made zero and
// to avoid posting the msg when there is mouse move event after PNLChangePageEvent()
//====================================================	
#ifdef _LINUX		
			if(ppdOrg->bTouchCheck)
				ppdOrg->bTouchCheck = false;
#endif/*_LINUX*/				
#endif
			return 0;
		}
		break;
	case PRECHECK_EVENT_ON_DELAY:		//	ONディレイ対象部品か調べる
		//	枠内か確認
		if( sRetType == 0 ){
			PNLOffsetRect(&ppdOrg->rBounds, &rectR, prectFrame);
			/* point_in_rect範囲補正 2001.05.30 T.Shimizu ↓*/
			memcpy( &rectChk, &rectR, sizeof(rect) );
			rectChk.Xmax -= 1;
			rectChk.Ymax -= 1;
			if ( point_in_rect(ptMouse, &rectChk) != 1)
				/* point_in_rect範囲補正 2001.05.30 T.Shimizu ↑*/
				return(0);								//	違う
		}
		wType = IPPI_EVENT_PRECHECK_ON_DELAY;
		break;
	case PRECHECK_EVENT_OFF_DELAY:	//	部品が前回イベントを実行したか調べる
		if(ppdOrg->nSelected){
			PNLOffsetRect(&ppdOrg->rBounds, &rectR, prectFrame);
			/* point_in_rect範囲補正 2001.05.30 T.Shimizu ↓*/
			memcpy( &rectChk, &rectR, sizeof(rect) );
			rectChk.Xmax -= 1;
			rectChk.Ymax -= 1;
			if ( point_in_rect(ptMouse, &rectChk) != 1 ){
				return OUT_OF_RECT_TYPE;	// 部品外の位置でマウスオフ
			}
			/* point_in_rect範囲補正 2001.05.30 T.Shimizu ↑*/
			wType = IPPI_EVENT_PRECHECK_OFF_DELAY;
		} else {
			//2000.09.01 OS/9 ２点押し対策
#ifdef _LINUX
			/* 表やフレームの時は２つ以上押されている時があるのでオフ処理をしてみなければならない */
			if(ppdOrg->wType == ACT_TABLE || ppdOrg->wType == ACT_TABLE_USER || ppdOrg->wType == ACT_FRAME){
				PNLOffsetRect(&ppdOrg->rBounds, &rectR, prectFrame);
				/* point_in_rect範囲補正 2001.05.30 T.Shimizu ↓*/
				memcpy( &rectChk, &rectR, sizeof(rect) );
				rectChk.Xmax -= 1;
				rectChk.Ymax -= 1;
				if ( point_in_rect(ptMouse, &rectChk) != 1 ) return 0;	// 部品外の位置でマウスオフ
				/* point_in_rect範囲補正 2001.05.30 T.Shimizu ↑*/
				return 1;
			}
#endif
			return 0;
		}
		break;
	case NEXT_EVENT:			// 表の次セルイベント
		wType = IPPI_EVENT_NEXTCELL;
		break;
	case CURSOR_EVENT:			// 表の次セルイベント
		wType = IPPI_EVENT_CURSOR;
		break;
	default:
		return 0;
	}
	//	各部品のイベント実行
	switch (ppdOrg->wType) {
	case ACT_TABLE:				//  表動画
	case ACT_TABLE_USER:		//  表動画
		sRet = PNLEventTable(hWnd, ppdOrg, pprwGlobal, nType, ptMouse,
			wKey, prectFrame, ppdTable, wCellX, wCellY,sRetType);
		break;
	case ACT_FRAME:				//  フレーム動画
	case ACT_FRAME_USER:		//  フレーム動画
		sRet = PNLEventFrame(hWnd, ppdOrg, pprwGlobal, nType, ptMouse,
			wKey, prectFrame, ppdTable, wCellX, wCellY,sRetType);
		break;
	case ACT_USER:				//  ユーザ定義動画
		sRet = PNLEventUser(hWnd, ppdOrg, pprwGlobal, nType, ptMouse,
			wKey, prectFrame, ppdTable, wCellX, wCellY);
		break;
	case ACT_RECT:		// 矩形
	case ACT_OVAL:		// 円
	case ACT_LINE:		// 直線
	case ACT_POLY:		// 多角形
	case ACT_PIE:		// 扇形
	case ACT_ARC:		// 円弧
	case ACT_LINES:		// 連続直線
	case ACT_ALLOW:		// NSV62:矢印図形
		/* ﾌﾚｰﾑ上で図形の選択中ﾌﾗｸﾞがONする件対策 2003.05.14 T.Shimizu */
		ppdOrg->nSelected = 0;
		break;
	case ACT_GROUP:		// Group
		/* ﾌﾚｰﾑ上で図形の選択中ﾌﾗｸﾞがONする件対策 2003.05.14 T.Shimizu */
		ppdOrg->nSelected = 0;
		break;
	default:
		if(sRetType == KEYIN_PARTS_TYPE && 
			(nType == MOUSE_ON_EVENT || nType == MOUSE_ON_DELAY || nType==NEXT_EVENT || nType==CURSOR_EVENT || nType == KEY_ON_EVENT)){	// 文字、数値入力タイプ
			// DLL内から入力開始モード司令を出されることを予定してセットしておく
			/* todo 7. APT14-015　
				フレーム部品をイベント処理する時、フレーム部品内の原点からのオフセット
				データをセットしていたため、フレーム部品それ自体のオフセットと部品内原点
				からのオフセットの両方が適用されてしまい、位置がずれてしまっていた。
				そのためオフセットをセットする処理を削除した。
			*/
			pprwGlobal->settable(ppdTable);			//	カーソルフォーカス親表
			pprwGlobal->setcell(wCellX, wCellY);	//	カーソルフォーカス表位置
			pprwGlobal->setcursor(ppdOrg);			//	カーソルフォーカス動画
			pprwGlobal->setcursorframe(pprwGlobal->getclipframe());
		}
		pudData.setx(ptMouse->X);
		pudData.sety(ptMouse->Y);
		idpDraw.hWnd = hWnd;
		PNLOffsetRect(&ppdOrg->rBounds, &rectR, prectFrame);
		PNLGenRect2Rect(  &rectR, &idpDraw.r );
		i = ppdOrg->ulSizeOfData;	// ここにDLL index no.がセットされている
		if( pprwGlobal->getrunglobal()->getpartsdllinfoaddr(i)->procIppiOnEvent != NULL ){
#if DEBUGMASK & DEBUG0
			if(nType == MOUSE_ON_EVENT)
				printf(" On event page=%d [id=%d] 0x%x\n",
				pprwGlobal->getcrntpage(), ppdOrg->wID, &lRet);
			if(nType == MOUSE_OFF_EVENT)
				printf(" Off event page=%d [id=%d] 0x%x\n",
				pprwGlobal->getcrntpage(), ppdOrg->wID, &lRet);
#endif /* DEBUGMASK & DEBUG0 */
			// 00.10.19 K.Konomi 実行直前でログを取る
#ifdef _LINUX
			if(ppdOrg->nOpeLog && pprwGlobal->getcrntpage()<IDOL_PANEL_NO){		// 00.10.20 K.Konomi Sysytem pageはLog無し
#else
			if(ppdOrg->nOpeLog){
#endif
				if(nType == MOUSE_ON_EVENT){
					// todo 5. [APT15-021]シート上の部品操作ログを区別させるため、シートNoをパラメータで渡す。
					if( ppdOrg->nMaster ) {
						PNLAddDatalog(pprwGlobal->getrunglobal(),OPERATION_LOG_TYPE,pprwGlobal->getcrntpage(),ppdOrg->wID,
							IPSS_MACRO_CLICK_ON,0,ppdOrg->wSheetNo);
					} else {
						PNLAddDatalog(pprwGlobal->getrunglobal(),OPERATION_LOG_TYPE,pprwGlobal->getcrntpage(),ppdOrg->wID,
							IPSS_MACRO_CLICK_ON,0,0);
					}
				} else if(nType == MOUSE_OFF_EVENT){
					// todo 5. [APT15-021]シート上の部品操作ログを区別させるため、シートNoをパラメータで渡す。
					if( ppdOrg->nMaster ) {
						PNLAddDatalog(pprwGlobal->getrunglobal(),OPERATION_LOG_TYPE,pprwGlobal->getcrntpage(),ppdOrg->wID,
							IPSS_MACRO_CLICK_OFF,0,ppdOrg->wSheetNo);
					} else {
						PNLAddDatalog(pprwGlobal->getrunglobal(),OPERATION_LOG_TYPE,pprwGlobal->getcrntpage(),ppdOrg->wID,
							IPSS_MACRO_CLICK_OFF,0,0);
					}
				}
			}

			// todo 3. [NSV810] NS15 ﾏｳｽ移動処理に備えて、ON中の部品ﾃﾞｰﾀを保持する
			// todo 4. フォーカスセット時の部品情報の上書きを防ぐ
//====================================================
// [NSV3 Porting] 
// Added if true condition because
// The on Event data is stored and used for Mouse movement process handling for NS15 device(On Data is accessed in PNLMouseMove() function)
// Since IPSSIsAnalogTouchPanel() checks XGA(1024x768) resolution and returns true
// if display resolution is not XGA then returns false which in terms mouse movement handling is not done
// In NS devices MAUI generates Mouse Down and Up events respectively while dragging hence managing on and Off event correctly
// Which is not handled in Xlib library instead used 'Motion Events' for Mouse drag handle(for which PNLMouseMove() fucntion is used)
//====================================================			
#ifndef _LINUX
			if( IPSSIsAnalogTouchPanel() ){
#else
			if(true){
#endif
				if(nType == MOUSE_ON_EVENT){

					// todo 4.
					if( !pprwGlobal->getrunglobal()->getFocusFlg() && ppdOrg != pprwGlobal->getppdOnData() ){
						/// todo 3. [NSV810] NS15 ﾏｳｽ移動処理に備えて、ON中の部品ﾃﾞｰﾀを保持する
						pprwGlobal->setppdOnData(ppdOrg);
						/// todo 3. [NSV810] NS15 ON中部品のフレーム領域を保持する
						pprwGlobal->setrectFram( prectFrame );
//====================================================
// [NSV3 Porting] setting true to  mouse move Touch check flag globaly 
// and corresponding parts flag
//====================================================
#ifdef _LINUX
						PnlSetTouchFlags(ppdOrg,true);
#endif/*_LINUX*/						
					}
				} else if(nType == MOUSE_OFF_EVENT){				
					// todo 4.
					if( pprwGlobal->getrunglobal()->getFocusFlg()/* && !pprwGlobal->getoninput()*/ ){
						// 余計にPostMessageされているためここで、一度スルーしておく
						pprwGlobal->getrunglobal()->setFocusFlg( 0 );
					}else{
						/// todo 3. [NSV810] NS15 OFFされたので保持していたON中の部品ﾃﾞｰﾀを解除する
						pprwGlobal->setppdOnData(NULL);
						/// todo 3. [NSV810] NS15 ON中部品のフレーム領域をクリアする
						pprwGlobal->setrectFram( NULL );
//====================================================
// [NSV3 Porting] setting false to  mouse move Touch check global flag 
// and corresponding parts flag
//====================================================
#ifdef _LINUX		
						PnlSetTouchFlags(ppdOrg,false);
#endif/*_LINUX*/
					}
				}
			}

			sRet = 1;
			lRet = 0;	// 00.10.10 K.Konomi data clear
			bRet = pprwGlobal->getrunglobal()->getpartsdllinfoaddr(i)->procIppiOnEvent(
				&pudData, wType , &idpDraw, &lRet);
			TRACE0(("     procIppiOnEvent "
				"page=%d nType=%d ret=%d lRet=%d 0x%x\n",
				pprwGlobal->getcrntpage(), nType, bRet, lRet, &lRet));
			if(bRet){
				if(lRet == RADIO_MODE_START)		// ラジオグループOFF処理
					sRet = (short)lRet;
				if(lRet == LOCAL_WRITE_GO)
					sRet = (short)lRet;
			}
			if(nType == PRECHECK_EVENT || 
				nType == PRECHECK_EVENT_ON_DELAY || nType == PRECHECK_EVENT_OFF_DELAY) {
				return (short)lRet;	// 無効時(lRet==0)は０としてリターンする
			}
															// 1:イベント受付OK 3:文字、数値入力する
		}
		break;
	} // end switch

	///	各部品のイベント実行
	/// todo 1.ON残り対策処理をココで行う
	if((nType == MOUSE_ON_EVENT || nType == MOUSE_ON_DELAY ) && lRet < 0) {
		/// 00.10.9 K.Konomi Password,書込確認 cancelにつき後のOffeventは不要
		wincmn->setuiEventChkTbl(0, 0);
		ppdOrg->cDownUp = 0;		// on,off count = 0にする
		ppdOrg->cDownUpOrg = 0;		// [NSV700] 保持用on,off count = 0にする
		ppdOrg->nSelected = 0;		// 00.10.31 K.Konomi 選択フラグを落としておく
		/* 00.12.04 ﾊﾟｽﾜｰﾄﾞｷｬﾝｾﾙ(強制的にｼｽﾃﾑﾒﾆｭｰへ移行時)pprgGlobal領域が壊れるために一時記憶しておいた値使用 */
		pprwGlobal->setrunglobal(pudData.getprgGlobal());				/* 00.12.04 add by Nakata */
//====================================================
// [NSV3 Porting] setting false to  mouse move Touch check global flag 
// and corresponding parts flag
//====================================================
#ifdef _LINUX
		PnlSetTouchFlags(ppdOrg,false);
#endif/*_LINUX*/		
	}

	return(sRet);	
}

// MODULE   : PNLMouseLeft
// ABSTRACT : 部品のマウスクリックチェック表示
// FUNCTION : none
// NOTE     : 
// RETURN   : 
// CREATE   : 98-09-30    普家浩文
// UPDATE   : none
/**
* PNLMouseLeftの説明\n
* タッチイベント受け取り時に座標からタッチイベントを行なう元も手前（上側）に\n
* ある部品を検索してタッチイベントを渡す\n
* NS用として１つの部品に複数のタッチイベントがあった場合はタッチカウント処理\n
* を行い１つの部品に何度もタッチイベントを渡さないようにしている\n
* NS用タッチカウント処理をプリチェック後に変更(2002.10.09 T.Shimizu)\n
* 部品タッチ時のビープ音有無を個別に制御できる仕組み追加(2003.02.25 T.Shimizu)\n
*
* @param HWND				hWnd		I:ウィンドウハンドル
* @param UINT				message		I:未使用
* @param WPARAM				uParam		I:未使用
* @param LPARAM				lParam		I:タッチ座標(X:LOW, Y=HI)
* @param PPANEL_RUN_WINDOW	pprwGlobal	I:RUN共通ウィンドウ別情報
* @param WORD				int			I:タッチイベント種別\n
*										  1)MOUSE_ON_EVENT	タッチＯＮイベント\n
*										  2)MOUSE_OFF_EVENT	タッチＯＦＦイベント\n
*										  3)MOUSE_ON_DELAY	タッチＯＮディレイイベント\n
*										  4)MOUSE_OFF_DELAY	タッチＯＦＦディレイイベント\n
*
* @return int	0 : タッチイベント処理しない\n
*				1 : タッチイベント処理する\n
*
* @see	PNLChildWndProc
* @todo 1.	2007.12.21 [NSV710]日本電産ｷｮｰﾘ向けﾀｯﾁｽｲｯﾁ排他制御ﾌﾗｸﾞ対応\n
* @todo 2.	2008.01.09 [NSV710]$SB19がONしている場合、MFのONﾃﾞｨﾚｲでﾃﾞｨﾚｲ完了の\n
*								ONｲﾍﾞﾝﾄが無視されてしまう件対応\n
* @todo 3.	2008.07.15 [NSV810]NS15ｱﾅﾛｸﾞﾀｯﾁﾊﾟﾈﾙ対応処理追加
* @todo 4.	2008.07.17 [NSV810] NS15画面切換性能改善対応
* @todo 5.	2008.12.10 [NSV900] 文字列入力改善（KYB要望）
* @todo 6.	2010.11.11 [APT10-025] 数値・文字列入力タッチ時にBeep音が鳴る件の修正
* @todo 7.	2011.04.11 [APT10-049] ファンクションキーを受け付けなくなる不具合を修正
* @todo 8.	2014.09.16 パスワードの間接指定対応
* @todo 9.  2026/01/21 ON残り対応
* @note		2004-04-26 NSV6 BCD／BIN対応 \n
*/
int WINAPI PNLMouseLeft(HWND hWnd, UINT message, WPARAM uParam, LPARAM lParam,
						PPANEL_RUN_WINDOW pprwGlobal, WORD wType)
{
	PPANEL_DATA *pppdTemp;
	PPANEL_RUN_GLOBAL pprgGlobal;
	PROJECT_FILE *pprjfileData;				//	プロジェクトデータ
	int i,iIndex,iRet;
	int nType,nCheck;
	point ptMouse;
	short sRet,sRetType;
	long lAdrCB,lAdrCW;
	int nPC = 0;
	WORD fDblClick;
	rect r1,r2;
	BOOL bCancelInput = FALSE;
	PPANEL_DATA ppdCancelData,ppdWk,ppdWkTb,ppdCancelTableData;
	WORD wCancelXY[2],wCancelWk[2];
	rect rCancel,rCancelWk,*prCancel,*prCancelWk;
	_TCHAR szInputWk[300],szInputWk1[300];
#ifdef _LINUX
	int 	bForceOff=FALSE;
	short	nret;
	BOOL	bTouchBeep=TRUE;	/* タッチ音個別off用 2003.02.25 */
#endif
	short sNum;
	rect rectChk;			/* APT01-060 タッチポイントチェック用      2001.05.30 T.Shimizu */
	rect *prectCursorFrame;	/* APT03-078 ﾌﾚｰﾑ内の数値入力がｷｬﾝｾﾙされる 2004.05.25 T.Shimizu */
	rect *prectWk;			/* APT03-078 ﾌﾚｰﾑ内の数値入力がｷｬﾝｾﾙされる 2004.05.25 T.Shimizu */

#ifdef NB_V1
/* Issue No.38 ON残り対応 */
/* ON残り対応のため、変数を追加*/
	short mRet;				/* PNLMouseMove関数の戻り値 */
#endif			
	
	if ( pprwGlobal == NULL )
		return(0);
	pprgGlobal = pprwGlobal->getrunglobal();
	if ( pprgGlobal == NULL )
		return(0);
	pppdTemp = pprwGlobal->getpdpage();
	if ( pppdTemp == NULL )
		return(0);
	
	/* APT20-364 エラーでシステムメニューに移行する場合は入力禁止とする */
	if (wincmn->getnErrToSysMenu()){
		return(0);
	}
	
	//	マウス位置
	ptMouse.X = (short)LOWORD(lParam);
	ptMouse.Y = (short)HIWORD(lParam);
#ifdef _LINUX
	if(ptMouse.Y & 0x8000){		// 00.9.10 K.Konomi MsgBoxやDialog close時のOff event発行時はOn counterが１より大きくても0にする
		ptMouse.Y &= 0x7fff;
		bForceOff = TRUE;
	}
#endif
	//	スクロール対応
	ptMouse.X = ptMouse.X + (short)pprwGlobal->getviewHscrollpos();
	ptMouse.Y = ptMouse.Y + (short)pprwGlobal->getviewVscrollpos();
	
	pprjfileData = pprgGlobal->getprojectdata() ;
	lAdrCB = pprjfileData->pnlSystem.lCB;
	lAdrCW = pprjfileData->pnlSystem.lCW;
	if(wType == MOUSE_ON_EVENT || wType == MOUSE_ON_DELAY ){

		/*todo 1.[NSV710]*/
		/*ﾀｯﾁｽｲｯﾁ排他制御ﾌﾗｸﾞを確認し、ﾌﾗｸﾞONなら、してﾀｯﾁｲﾍﾞﾝﾄを無視する*/
		if (0 < PNLGetTouchCtrlFlg(pprgGlobal)) {
			/*MF部品に対して強制OFF送信*/
			PANEL_USER_DLL		pudData;
			memset(&pudData, '\0', sizeof(PANEL_USER_DLL));
			pudData.setprwGlobal(pprwGlobal);
			pudData.setprgGlobal(pprgGlobal);
			IPSSEventCompulsionRelease(&pudData);
			/*ﾀｯﾁｲﾍﾞﾝﾄを処理しない*/
			return(0);
		}

		if(PNLGetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_DISABLE, nPC)){	// 全ての入力禁止
#ifdef _LINUX
			if(wincmn->getChild_Dataaddr(SYS_DLG_NO)->child_hwnd == NULL &&		// 00.10.4 K.Konomi Password入力中はロックしない
				wincmn->getChild_Dataaddr(TKEY_WIN_NO)->child_hwnd == NULL &&	// 00.11.24 K.Konomi 数値・文字入力中は無視
				wincmn->getChild_Dataaddr(FKEY_WIN_NO)->child_hwnd == NULL){
#endif
				/*todo 2. 2008.01.09 [NSV710]*/
				/*MF部品に対して強制OFF送信*/
				PANEL_USER_DLL		pudData;
				memset(&pudData, '\0', sizeof(PANEL_USER_DLL));
				pudData.setprwGlobal(pprwGlobal);
				pudData.setprgGlobal(pprgGlobal);
				IPSSEventCompulsionRelease(&pudData);
				
				// 2004-04-27	$SWのBCD／バイナリ対応
				sNum = PNLGetCWWord(pprgGlobal, lAdrCW + PANEL_SYSCW_DISABLE, nPC);
				PNLCnvSWBcdBin(pprgGlobal, TYPE_PT, CNVTYPE_BCD2BIN, &sNum);
				/* todo 8. パスワードの間接指定対応 */
				//間接指定のパスワード処理
				if ((sNum == pprgGlobal->getIndirectPWInfo()->wLevel)
					&&(1 == pprgGlobal->getIndirectPasswordFlag())) {		//0：間接指定を使用しない;1：間接指定
					PNLGetIndirectPasswordData((void*)&pudData,  pprgGlobal);
				}

				if ((sNum >= 1) && (sNum <= PASSWORD_MAX)) {
					if ( pprjfileData->szPassword[sNum - 1][0] != '\0' ){
						r1.Xmin=r1.Xmax=ptMouse.X;
						r1.Ymin=r1.Ymax=ptMouse.Y;
#ifdef _LINUX
						r1.Xmax++;		// 00.10.25 K.Konomi 押したところに出ないので修正
#endif
						memset(&r2,0,sizeof(r2));
						pprgGlobal->setlockpagechange(1);	/* 00.12.08 add by Nakata 画面切替えﾛｯｸしておく */
						if(PNLInputPassword(hWnd, pprgGlobal, sNum - 1,&r1,&r2)==0)
						{
							pprgGlobal->setlockpagechange(0);/* 00.12.08 add by Nakata 画面切替えﾛｯｸ開放 	*/
							return 0;	// error
						}
						pprgGlobal->setlockpagechange(0);	/* 00.12.08 add by Nakata 画面切替えﾛｯｸ開放 	*/
					}
				}
				PNLSetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_DISABLE,0, nPC);
				return 0;	// 入力禁止を解除
				
#ifdef _LINUX
			}
#endif
		}
		PNLSetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_MOUSE,1, nPC);
		PNLSetCWWord(pprgGlobal, lAdrCW + PANEL_SYSCW_CURSOR_X,(WORD)ptMouse.X, nPC);
		PNLSetCWWord(pprgGlobal, lAdrCW + PANEL_SYSCW_CURSOR_Y,(WORD)ptMouse.Y, nPC);
	}
	if(wType == MOUSE_OFF_EVENT || wType == MOUSE_OFF_DELAY)
		PNLSetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_MOUSE,0, nPC);
	fDblClick = wType & 0x8000;
	wType &= 0x7fff;
	//	数値・文字入力中
	if ( wType == MOUSE_ON_EVENT || wType == MOUSE_ON_DELAY )
	{
		if ( pprwGlobal->getoninput() == 1 && pprwGlobal->getcursor() != NULL )
		{
			if ( pprwGlobal->getcursor()->nInput == 1 )
			{
				if(pprwGlobal->getrunglobal()->getcursormode() == 1 || pprwGlobal->getcursor()->nInputMode==1){	// カーソルモード
					rect rectR,rectR1;
					//	枠内か確認
					// 2000.2.12
					PNLOffsetRect(&pprwGlobal->getcursor()->rBounds, &rectR1, pprwGlobal->getcursorframe());
					if(pprwGlobal->gettable())
						PNLOffsetRect(&rectR1, &rectR, &pprwGlobal->gettable()->rBounds);
					else
						PNLOffsetRect(&rectR1, &rectR, NULL);
					/* point_in_rect範囲補正 2001.05.30 T.Shimizu ↓*/
					memcpy( &rectChk, &rectR, sizeof(rect) );
					rectChk.Xmax -= 1;
					rectChk.Ymax -= 1;
					if ( point_in_rect(&ptMouse, &rectChk) != 1){		// 入力中以外の場所
						/* point_in_rect範囲補正 2001.05.30 T.Shimizu ↑*/
						// V3ではマクロ実行後やめる SEND**命令のため
						bCancelInput = TRUE;
						ppdCancelData = pprwGlobal->getcursor();		// 今入力中の部品を覚えておく
						prectCursorFrame = pprwGlobal->getcursorframe();// APT03-078 今入力中のﾌﾚｰﾑ情報を覚えておく
						ppdCancelTableData = pprwGlobal->gettable();	// 今入力中のTable部品を覚えておく 2000.2.13
						wCancelXY[0] = pprwGlobal->getcellx();
						wCancelXY[1] = pprwGlobal->getcelly();
						if(pprwGlobal->getframepointer())
							memcpy(&rCancel,pprwGlobal->getframepointer(),sizeof(rect));
						prCancel = pprwGlobal->getframepointer();
						pprwGlobal->getinput(szInputWk);
						/* NSV6:正常終了なら入力を続けるｲﾍﾞﾝﾄ(CANCEL_EVENT4)を渡す */
						if(PNLStringEnter(pprwGlobal, CANCEL_EVENT4)<0)	// 入力をcheck
							return 0;	// error
						/* V40DB_5354 PNLStringEnterでPANEL_SYSCB_INPUTがOFFするので再度ONする 2003.03.28 */
						PNLSetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_INPUT,1, nPC);
						pprwGlobal->setcursor(ppdCancelData);			// 今入力中の部品を入力モードに
						pprwGlobal->setcursorframe(prectCursorFrame);	// APT03-078 今入力中のﾌﾚｰﾑ情報を戻す
						pprwGlobal->settable(ppdCancelTableData);		// 今入力中のTable部品に 2000.2.13
						pprwGlobal->setcell(wCancelXY[0], wCancelXY[1]);
						pprwGlobal->setframepointer(prCancel);
						if(pprwGlobal->getframepointer())
							pprwGlobal->copyframepointer(&rCancel);
						pprwGlobal->setoninput(1);
						pprwGlobal->getcursor()->nInput = 1;       //  入力中
					} else {
						return 0;
					}
				} else {
					//	todo 6. [APT10-025]数値・文字入力部品にタッチした時にBeep音が鳴る件 2010.11.11
					//	押し方によっては一度押しただけでもBeep音が鳴ってしまう為、Beep音を鳴らさないようにMessageBeepの処理を削除する
					//	入力中なのでだめ
					//MessageBeep(MB_ICONASTERISK);
					return(0);
				}
			} else {
				//	まだ１文字も入力していない
				//	したがって、入力をキャンセル
				pprwGlobal->getcursor()->nInput = 0;       //  1:入力中(ラン)
				PNLStringEnter(pprwGlobal, CANCEL_EVENT);
			}
		}
	}
	
	/// todo 3. [NSV810]NS15マウス移動イベント処理検査を行う	
#ifdef NB_V1
/* Issue No.38 ON残り対応 */
	mRet = PNLMouseMove(hWnd, message, uParam, lParam, pprwGlobal, wType);
	/* printf("Debug Message : PNLMouseMove Ret=%d Bak=%d\n",mRet,mRet_bk); */
	/* PNLMouseMove関数の動作と戻り値を拡張し、マウス位置とON部品の状態の判断に使用する */
	/* mRet=0 : PNLMouseMove関数の処理対象外（MOUSE_ON_EVENT等を想定）　*/
	/* mRet=1 : ON部品が画面上にない */
	/* mRet=2 : ON部品が画面上にあり、マウス位置がON部品の領域内にある */
	/* mRet=3 : ON部品が画面上にあり、マウス位置がON部品の領域外にある */
	/* mRet_bk : 前回のPNLMouseMove関数の戻り値 */
	if(((mRet == 3) && (mRet_bk == 2)) || ((mRet == 3) && (mRet_bk == 0))){ 
		if((wType == MOUSE_OFF_EVENT) || (wType == MOUSE_OFF_DELAY)){
			if((ptMouse.X != ptMouse_bk.X) || (ptMouse.Y != ptMouse_bk.Y)){
				/* printf("Debug Message : ON Parts Error Recovery !!\n"); */
				ptMouse.X = ptMouse_bk.X;
				ptMouse.Y = ptMouse_bk.Y;;
				/* printf("Debug Message : Point OverWrite:%d,%d\n",ptMouse.X,ptMouse.Y); */
			}
		}
	}
	mRet_bk = mRet;
	if((wType == MOUSE_MOVE_EVENT) || (wType == MOUSE_ON_EVENT) || (wType == MOUSE_ON_DELAY)){
		ptMouse_bk.X = ptMouse.X;
		ptMouse_bk.Y = ptMouse.Y;;
		/* printf("Debug Message : Point BackUp:%d,%d\n",ptMouse_bk.X,ptMouse_bk.Y); */
	}
	if(mRet != 0){
		if((wType == MOUSE_MOVE_EVENT)){
			/* printf("Debug Message : Mouse Exit Processing\n"); */
			return(0);
		}
	}
#else
	if( PNLMouseMove(hWnd, message, uParam, lParam,
							pprwGlobal, wType) != 0 ) {
		/// 選択中部品以外にタッチが移動されたため、部品キャンセル処理実行する
		return(0);
	}
#endif			

	pprwGlobal->setsendmacro(0);
	pprwGlobal->setpagechangemacro(0);
	sRetType = 0;
	iIndex = -1;
	if( wType == MOUSE_OFF_EVENT ){
		nCheck = PRECHECK_OFF_EVENT;
	}else if( wType == MOUSE_ON_DELAY ){
		nCheck = PRECHECK_EVENT_ON_DELAY;
	}else if( wType == MOUSE_OFF_DELAY ){
		nCheck = PRECHECK_EVENT_OFF_DELAY;
	}else{
		nCheck = PRECHECK_EVENT;
	}
	
	TRACE0(("nCheck = %d(OFF_EVENT=%d)\n", nCheck, MOUSE_OFF_EVENT));
	
	/*=======================================================================*/
	/* 画面上の部品数分ループしタッチ処理を行なう部品を特定する              */
	/*=======================================================================*/
	for ( i = 0 ; i < (int)pprwGlobal->getpfgpage()->nTotalAct ; i++ )
	{
		/* 部品情報が無い場合には処理しない */
		if ( pppdTemp[i] == NULL ){
			break;
		}
		
		/* プリチェックでタッチイベント処理する部品か確認する */
		if ( (sRet = PNLEvent(hWnd, pppdTemp[i], pprwGlobal,
			nCheck, &ptMouse, 0, NULL, NULL, 0, 0, 0)) > 0 ){
			if((wType == MOUSE_OFF_EVENT || wType == MOUSE_OFF_DELAY )&& iIndex >=0){
				if(sRet==OUT_OF_RECT_TYPE){
					//2000.09.01 OS/9 ２点押し対策
#ifndef _LINUX
					pppdTemp[i]->nSelected = 0;		// 不要なオフｲﾍﾞﾝﾄはクリア
#endif /* _LINUX */
				} else {
#ifdef _LINUX
					// 00.11.28 K.Konomi Frameの下の部品を有効にする
					if(pppdTemp[i]->wType == ACT_FRAME){
						nret = PNLEventFrame(hWnd, pppdTemp[i], pprwGlobal, nCheck, &ptMouse,
							0, NULL, NULL, 0, 0, 0 );
						if ( (nret==0) || (nret==OUT_OF_RECT_TYPE) ){
							continue;
						}
					}
					
					/* APT01-077  2001.12.20 mod by S.Nakata
					部品の上に表を重ねると、部品のOFFイベント処理が実行されないため、
					以下の条件を追加
					*/
					/* V200CB-020 表内の各部品をプリチェックする 2002.02.21 T.Shimizu */
					if(pppdTemp[i]->wType == ACT_TABLE || pppdTemp[i]->wType == ACT_TABLE_USER ){
						nret = PNLEventTable(hWnd, pppdTemp[i], pprwGlobal, nCheck, &ptMouse,
							0, NULL, NULL, 0, 0, 0 );
						if ( nret == 0 ){
							continue;
						}
					}
#endif
					iIndex = i;		//	部品あり
					sRetType = sRet;
				}
			} else {
				/* NSV602:部品範囲外をタッチした場合は部品なし 2004.08.30 */
				if( sRet == OUT_OF_RECT_TYPE ){
					continue;
				}
				/* Ver4 部品のタッチ音有無を個別に制御する 2003.02.25 */
				if( sRet == PRECHECK_BEEPOFF ){
					bTouchBeep = FALSE;
					sRet = 1;
				} else {
					bTouchBeep = TRUE;
				}
				iIndex = i;		//	部品あり
				sRetType = sRet;
			}
		}
	}
	
#ifdef _LINUX
	/*=======================================================================*/
	/* プリチェックでタッチイベント処理対象部品が有りならタッチカウント処理  */
	/* 2002.10.09 T.Shimizu                                                  */
	/*=======================================================================*/
	if(iIndex>=0){
		/// todo 3. [NSV810]NS15対応アナログタッチパネルの場合、タッチカウント処理不要だが、
		/// MFのディレイ操作時の必要な処理があり、呼び出すこととする。
		short nrc;
		nrc = PNLTouchCheck( hWnd, pppdTemp[iIndex], (bForceOff)? (wType|0x8000):wType, &ptMouse, NULL ,pprwGlobal);	// 00.9.2 引数追加
		/* nrcが[0]以外なら処理不要 */
		if ( nrc!=0 ){
			return (0);
		}
		/* ONｲﾍﾞﾝﾄを受け取ったｳｨﾝﾄﾞｳを保持する(入力確定ｷｰﾀｯﾁｶｳﾝﾄｸﾘｱ対策) 2003.02.14 */
		if( wType==MOUSE_ON_EVENT || wType == MOUSE_ON_DELAY){
			/* APT40P-012NG APT40P-014対策が不充分･･･ﾊﾟｽﾜｰﾄﾞ･ﾎﾟｯﾌﾟｱｯﾌﾟﾒﾆｭｰ･ｷｰ入力時のみとする */
			if( wincmn->getuiEventChkTbl(0) & TOUCH_ON_EVENT_POST ){
				wincmn->sethWndEnter(pprwGlobal->getwnd());
			}
		}
	}
#endif
	
	/*=======================================================================*/
	/* タッチイベント処理実行                                                */
	/*=======================================================================*/
	if(iIndex < 0){
		if(bCancelInput){		// 2000.2.12
			// 元の表示で描き直す
			AGSWINDOW_SYS *agsGS = NULL;
			PNLDispInputString(pprwGlobal, pprwGlobal->getcursor(),
				pprwGlobal->getframepointer(), pprwGlobal->gettable(),
				pprwGlobal->getcellx(), pprwGlobal->getcelly(),2);
			PNLGetAgs(pprwGlobal);
			agsGS = pprwGlobal->getgsGlobal();
			/// todo 4. [NSV810]NS15画面切換性能改善：先頭部品の重なり情報を渡す
			PNLDispAllPageRect(pprwGlobal->getwnd(), pprwGlobal, agsGS,
				&pprwGlobal->getcursor()->rBounds, pprwGlobal->getframepointer(), pppdTemp[0]->pOverLapParts,0);
		}
#ifdef _LINUX
		if(bForceOff && ( wType == MOUSE_OFF_EVENT || wType == MOUSE_OFF_DELAY )){
			/* 最新のONｲﾍﾞﾝﾄを受け取ったｳｨﾝﾄﾞｳはｸﾘｱしない(入力確定ｷｰﾀｯﾁｶｳﾝﾄｸﾘｱ対策) 2003.02.14 */
			PNLClearAllWinSelectFlag(pprgGlobal,wincmn->gethWndEnter());
			wincmn->sethWndEnter(NULL);
		}
#endif
		return 0;
	}
#ifdef _LINUX
	/// [APT04-113] 2008/02/28 対策として ここの条件にMSGBOX終了時の条件
	/// && (wincmn->getuiEventChkTbl(0)!=(TOUCH_ON_EVENT_SET|TOUCH_ON_EVENT_POST)) を追加する。
	///printf("PNLEvent PNLTouchCheck getonevent=%d,bForceOff=%d,getuiEventChkTbl=%d\n",pprwGlobal->getonevent(),bForceOff,wincmn->getuiEventChkTbl(0));
	//	if(pprwGlobal->getonevent()){	// 00.10.10 K.Konomi 再入禁止
	if( pprwGlobal->getonevent() &&
		wincmn->getuiEventChkTbl(0)!=(TOUCH_ON_EVENT_SET|TOUCH_ON_EVENT_POST) ){	// 00.10.10 K.Konomi 再入禁止
		if(bForceOff && ( wType == MOUSE_OFF_EVENT || wType == MOUSE_OFF_DELAY )){
			/* 最新のONｲﾍﾞﾝﾄを受け取ったｳｨﾝﾄﾞｳはｸﾘｱしない(入力確定ｷｰﾀｯﾁｶｳﾝﾄｸﾘｱ対策) 2003.02.14 */
			PNLClearAllWinSelectFlag(pprgGlobal,wincmn->gethWndEnter());
			wincmn->sethWndEnter(NULL);
		}
		return 0;
	}
#endif
	
	if(sRetType == OUT_OF_RECT_TYPE)
		sRetType = 1;
	// 部品の重なりを許しているので後のほうの部品に対して実行する
	nType = (int)wType;						//	1:マウスON 0:マウスOFF 10:キー
	pprwGlobal->setonevent(1);				//	イベント処理中
	iRet = 0;
	//	ｲﾍﾞﾝﾄ追加
	if( ( wType == MOUSE_ON_EVENT || wType == MOUSE_ON_DELAY )&& pprgGlobal->getpadonevent() != NULL )
		(pprgGlobal->getpadonevent())();
#ifdef _LINUX		// 00.9.6 K.Konomi 入力可能部品へタッチオン時にﾌﾞｻﾞｰを鳴らす
//====================================================
// [NSV3 Porting] <added for focus change and buzzer while dragging mouse on part>
//====================================================
#ifndef _LINUX
	if( wincmn->getfTouchSound() && ( wType == MOUSE_ON_EVENT || wType == MOUSE_ON_DELAY ) && !wincmn->getnNoCheckStartInput()) {
#else /* _LINUX */
	if(( wincmn->getfTouchSound() && ( wType == MOUSE_ON_EVENT || wType == MOUSE_ON_DELAY ) && !wincmn->getnNoCheckStartInput())||
	   (wincmn->getfTouchSound() && ( wType == MOUSE_ON_EVENT || wType == MOUSE_ON_DELAY ) && bTouchCheck)){
#endif /* _LINUX */
		// 00/05/22 add タッチONのときは、エラーと区別するためwParam=1を立てる
		// 00.11.24 K.Konomi SetFocusのイベント時はブザーは鳴らさない
		/* Ver4 部品のタッチ音有無を個別に制御する 2003.02.25 */
		if( bTouchBeep ){
			wincmn->setwParam(0);	//[NSV3 Porting]: SysMenuSwitch (workaround)
			MessageBeep(MB_ICONASTERISK);
		}
	}
#endif
	sRet = PNLEvent(hWnd, pppdTemp[iIndex], pprwGlobal, nType, &ptMouse, 0, NULL, NULL, 0, 0,sRetType);
	
	/// todo. 2005.06.21 APT05-026:表に数値部品が設定してあるとき通信ｴﾗｰが発生するとﾛｯｸする不具合対策
	if( !pprgGlobal->ischildrunwindow(pprwGlobal) ) {
		iRet = 0;				// pprwGlobalがなくなった場合、この後の処理継続できないため終了する。
		goto END_EVNT;
	}
	
	TRACE0(("PNLEvent 2 nType=%d,ret=%d\n", nType, sRet));
	if(sRet == LOCAL_WRITE_GO) iRet = 1;
	if(sRet == RADIO_MODE_START){	// radio OFF
		for ( i = 0 ; i < (int)pprwGlobal->getpfgpage()->nTotalAct ; i++ )
		{
			if ( pppdTemp[i] == NULL )
				break;
			if( pppdTemp[i]->wType == ACT_TABLE ||  pppdTemp[i]->wType == ACT_TABLE_USER ){
				if( i == iIndex) continue;
				pppdTemp[i]->wGroupIndex = pppdTemp[iIndex]->wGroupIndex;
				sRet = PNLEventTable(hWnd, pppdTemp[i], pprwGlobal, RADIO_OFF_EVENT, &ptMouse,
					0, NULL, NULL, 0, 0,sRetType);
			}else if( pppdTemp[i]->wType == ACT_FRAME ||  pppdTemp[i]->wType == ACT_FRAME_USER ){
				if( i == iIndex) continue;
				pppdTemp[i]->wGroupIndex = pppdTemp[iIndex]->wGroupIndex;
				sRet = PNLEventFrame(hWnd, pppdTemp[i], pprwGlobal, RADIO_OFF_EVENT, &ptMouse,
					0, NULL, NULL, 0, 0,sRetType);
			}else{
				if( i == iIndex) continue;
				if(pppdTemp[i]->wGroupIndex != pppdTemp[iIndex]->wGroupIndex) continue;
				sRet = PNLEvent(hWnd, pppdTemp[i], pprwGlobal,RADIO_OFF_EVENT, &ptMouse, 0, NULL, NULL, 0, 0, sRetType);
			}
			/// todo. 2005.06.21 APT05-026:表に数値部品が設定してあるとき通信ｴﾗｰが発生するとﾛｯｸする不具合対策
			BOOL bflag=FALSE;
			for (int nPopNo=0 ; nPopNo < wincmn->getchild_cnt() ; nPopNo++) {
				if( (pprgGlobal->getchildrunwindow(nPopNo) ) &&
					(pprgGlobal->getchildrunwindow(nPopNo) == pprwGlobal) ){
					bflag=TRUE;
				}
			}
			if( !bflag ) {			/// pprwGlobalがなくなった場合、この後の処理継続できないため終了する。
				iRet = 0;
				goto END_EVNT;
			}
			if(sRet == LOCAL_WRITE_GO) iRet = 1;
		}
	}
	pprwGlobal->setonevent(0);				//	イベント処理終了
#ifdef PANEL_VER3
	if(bCancelInput && !pprwGlobal->getsendmacro()){
		if(pprwGlobal->getcursor() == NULL){		// 2000.2.12
			// 別の部品が入力モードになったわけでは無いのでもとの入力はやめる
			PNLStringEnter(pprwGlobal, (pprwGlobal->getpagechangemacro())? CANCEL_EVENT3:CANCEL_EVENT);
		} else {
			ppdWk = pprwGlobal->getcursor();			// 今度の入力中の部品
			prectWk = pprwGlobal->getcursorframe();		// APT03-078 今度の入力中のﾌﾚｰﾑ
			ppdWkTb = pprwGlobal->gettable();			// 今度の入力中の部品Table 2000.2.13
			wCancelWk[0] = pprwGlobal->getcellx();
			wCancelWk[1] = pprwGlobal->getcelly();
			prCancelWk = pprwGlobal->getframepointer();
			if(pprwGlobal->getframepointer())
				memcpy(&rCancelWk,pprwGlobal->getframepointer(),sizeof(rect));
			pprwGlobal->setcursor(ppdCancelData);			// 元入力中の部品をキャンセル
			pprwGlobal->setcursorframe(prectCursorFrame);	// APT03-078 元のﾌﾚｰﾑ情報をｷｬﾝｾﾙ
			pprwGlobal->settable(ppdCancelTableData);		// 今入力中のTable部品に 2000.2.13
			pprwGlobal->setcell(wCancelXY[0], wCancelXY[1]);
			pprwGlobal->setframepointer(prCancel);
			if(pprwGlobal->getframepointer())
				pprwGlobal->copyframepointer(&rCancel);
			pprwGlobal->getinput(szInputWk1);
			pprwGlobal->setinput(szInputWk);
			PNLStringEnter(pprwGlobal, (pprwGlobal->getpagechangemacro())? CANCEL_EVENT3:CANCEL_EVENT);
			/* V40DB_5354 PNLStringEnterでPANEL_SYSCB_INPUTがOFFするので再度ONする 2003.03.28 */
			if( ppdWk->nInput == 1 ){
				PNLSetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_INPUT,1, nPC);
			}
			pprwGlobal->setinput(szInputWk1);

			/// todo 5. [NSV900] 文字列入力時カーソルを先頭にする場合、カーソル位置は更新しない
			if ( !pprgGlobal->getStrIOInput() ) {
				pprwGlobal->setcursorpos(_tcslen(szInputWk1));
			}
			
			pprwGlobal->setcursor(ppdWk);			// 今度の入力中の部品
			pprwGlobal->setcursorframe(prectWk);	// APT03-078 今度の入力中のﾌﾚｰﾑ
			pprwGlobal->settable(ppdWkTb);			// 今度の入力中の部品Table 2000.2.13
			pprwGlobal->setcell(wCancelWk[0], wCancelWk[1]);
			pprwGlobal->setframepointer(prCancelWk);
			if(pprwGlobal->getframepointer())
				pprwGlobal->copyframepointer(&rCancelWk);
			pprwGlobal->setoninput(1);
			//カーソルモード選択不可
			EnableMenuItem(pprgGlobal->getmenuwindow(), IDM_CURSOR_MODE,MF_GRAYED);

			// todo 6. 入力中で無い場合には入力中状態フラグを解除する
			if ( ppdWk->nInput == 0 ) {
				pprwGlobal->setoninput(0);
			}
		}
	}
#endif
END_EVNT:
#ifdef _LINUX
	if(bForceOff && ( wType == MOUSE_OFF_EVENT || wType == MOUSE_OFF_DELAY )){
		/* 最新のONｲﾍﾞﾝﾄを受け取ったｳｨﾝﾄﾞｳはｸﾘｱしない(入力確定ｷｰﾀｯﾁｶｳﾝﾄｸﾘｱ対策) 2003.02.14 */
		PNLClearAllWinSelectFlag(pprgGlobal,wincmn->gethWndEnter());
	}
	/* NSV6:入力中状態を初期化中から開始にする */
	if( pprgGlobal->get_nTmpChange() == TMPCHG_INIT ){
		pprgGlobal->set_nTmpChange( TMPCHG_START );
	}
#else
	/* NSV6:入力中状態を初期化中から開始にする */
	if( pprgGlobal->nTmpChange == TMPCHG_INIT ){
		pprgGlobal->nTmpChange = TMPCHG_START;
	}
#endif
	
	/* OFFｲﾍﾞﾝﾄを受けたら最新のONｲﾍﾞﾝﾄ受け取りﾊﾝﾄﾞﾙをｸﾘｱする 2003.02.14 */
	if( wType==MOUSE_OFF_EVENT || wType == MOUSE_OFF_DELAY ){
		wincmn->sethWndEnter(NULL);
	}
	
	if(fDblClick) return (iRet+1);
	return(iRet);
}



// MODULE   : PNLChangeEventCode
// ABSTRACT : 内部コードからユーザ通知コードへ変換
// FUNCTION : none
// NOTE     : 
// RETURN   : 
// CREATE   : 98-09-30    普家浩文
// UPDATE   : none
short WINAPI PNLChangeEventCode(WORD wInternal)
{
	switch(wInternal)
	{
	case MOUSE_OFF_EVENT:		//	マウスOFF
	case MOUSE_ON_EVENT:		//	マウスON
	case MOUSE_OFF_DELAY:		//  ONディレイ
	case MOUSE_ON_DELAY:		//  OFFディレイ
		return(0);
	case KEY_ON_EVENT:			//	キー入力
		return(1);
	case NEXT_EVENT:			//	次検索
		return(2);
	case CURSOR_EVENT:			//	カーソル移動検索
		return(3);
	}
	return(-1);
}





// MODULE   : PNLMouseRight
// ABSTRACT : 右クリックによる入力中断
// FUNCTION : none
// NOTE     : 
// RETURN   : 
// CREATE   : 98-10-21    普家浩文
// UPDATE   : none
int WINAPI PNLMouseRight(HWND hWnd, UINT message, WPARAM uParam, LPARAM lParam,
						 PPANEL_RUN_WINDOW pprwGlobal, WORD wType)
{
	PPANEL_RUN_GLOBAL pprgGlobal;
	PPANEL_DATA *pppdTemp;
	
	if ( pprwGlobal == NULL )
		return(0);
	pprgGlobal = pprwGlobal->getrunglobal();
	if ( pprgGlobal == NULL )
		return(0);
	pppdTemp = pprwGlobal->getpdpage();
	if ( pppdTemp == NULL )
		return(0);
	
	//	数値・文字入力中であれば、キャンセル
	if ( pprwGlobal->getoninput() == 1 && pprwGlobal->getcursor() != NULL )
	{
		//	したがって、入力をキャンセル
		pprwGlobal->getcursor()->nInput = 0;       //  1:入力中(ラン)
		PNLStringEnter(pprwGlobal, CANCEL_EVENT);
	}
	return(1);
}


#ifdef _LINUX
/**
* PNLTouchCheckの説明 (NS専用)\n
* 部品毎のタッチカウント処理\n
* タッチON/OFFイベントに対するタッチ回数を加減算しチャタリを防止する\n
* タッチＯＮイベント時はタッチ数［０から１］に変更時に部品処理実行とする\n
* タッチＯＦＦイベント時はタッチ数［１から０］に変更時に部品処理実行とする\n
* NS用タッチカウント処理をプリチェック後に変更(2002.10.09 T.Shimizu)\n
*
* @param HWND				hWnd		I:ウィンドウハンドル
* @param PPANEL_DATA		ppdOrg		I:チェックする部品情報のポインタ
* @param WORD				wType		I:タッチイベント種別\n
*										  1)MOUSE_ON_EVENT	タッチＯＮイベント\n
*										  2)MOUSE_OFF_EVENT	タッチＯＦＦイベント
*										  3)MOUSE_ON_DELAY	タッチＯＮディレイイベント\n
*										  4)MOUSE_OFF_DELAY	タッチＯＦＦディレイイベント
* @param point				*ptMouse	I:タッチ座標
* @param rect				*prectFrame	I:オフセット
* @param PPANEL_RUN_WINDOW	pprwGlobal	I:RUN共通ウィンドウ別情報
*
* @return int	0 : 部品処理実行\n
*				1 : チャタリ防止中\n
*				2 : ページ切替中 (現在未使用)\n
*				3 : タッチ対象外 (座標が部品範囲外, タッチイベント処理しない部品)\n
*
* @see	PNLMouseLeft
*/
/* XXX */
short PNLTouchCheck(HWND hWnd, PPANEL_DATA ppdOrg, WORD wType, point *ptMouse, rect *prectFrame ,PPANEL_RUN_WINDOW pprwGlobal)
{
	
	rect rectR;
	UINT i;
	static PDORGSEL pdOrgSel={0};
	unsigned long 	ulCalc;
	TIMESTAMP 		tsNow;
	int iMax;
	short nrc,nrc1;
	PANEL_CONTENTS pnlContents;    				//  動画のデータポインタ
	PPANEL_DATA *pppdTemp;
	int bForceOff = FALSE;
	
	short sRet;
	short nret;
	int nType,nCheck;
	int iIndex=-1;
	rect rectChk;			/* APT01-60 タッチポイントチェック用 2001.05.30 T.Shimizu */
	if( wType == MOUSE_OFF_EVENT ){
		nCheck = PRECHECK_OFF_EVENT;
	}else if( wType == MOUSE_ON_DELAY ){
		nCheck = PRECHECK_EVENT_ON_DELAY;
	}else if( wType == MOUSE_OFF_DELAY ){
		nCheck = PRECHECK_EVENT_OFF_DELAY;
	}else{
		nCheck = PRECHECK_EVENT;
	}
	
	/*=========================================================================*/
	/*	部品上がタッチされたか確認する										   */
	/*=========================================================================*/
	/* 通常表示のとき */
	ASSERT(ppdOrg != NULL);
	
	PNLOffsetRect(&ppdOrg->rBounds, &rectR, prectFrame);
	/* point_in_rect範囲補正 2001.05.30 T.Shimizu */
	memcpy( &rectChk, &rectR, sizeof(rect) );
	rectChk.Xmax -= 1;
	rectChk.Ymax -= 1;
	
	/* タッチ対象外の戻り値変更は[3] (Sony No9) 2001.10.03 */
	if ( point_in_rect(ptMouse, &rectChk) != 1 ){
		return(3);								//	違う
	}
	TRACE0(("PNLTouchCheck 範囲確認 ptMouse=%d,%d rect=%d,%d タッチ数=%d\n",
		ptMouse->X, ptMouse->Y, rectR.Xmin, rectR.Xmax, ppdOrg->cDownUp));
	/*=========================================================================*/
	/* 表に対しての処理を追加 00.9.2 K.Konomi	                               */
	/*=========================================================================*/
	if(ppdOrg->wType == ACT_TABLE || ppdOrg->wType == ACT_TABLE_USER){
		PPANEL_TABLE_RUN ppnlAct;      	    		//  表動画データ
		pnlContents = ppdOrg->pnlContents;
		ppnlAct = pnlContents.ppnlTableRun;
		iMax = (int)ppnlAct->nXCell * (int)ppnlAct->nYCell;
		pppdTemp = ppnlAct->pppnldataCell;
		if ( pppdTemp == NULL ) return(0);
		PNLOffsetRect(&ppdOrg->rBounds, &rectR, prectFrame);
		nrc1 = 0;
		for ( i = 0 ; i < iMax ; i++ ){
			if ( pppdTemp[i] == NULL ){
				break;
			}
			/* 表がイベント処理対象なので表内でタッチイベントがあった座標の部品に */
			/* タッチカウント処理を行なう。座標範囲外ならタッチカウントしない     */
			nrc = PNLTouchCheck( hWnd, pppdTemp[i], wType, ptMouse, &rectR ,pprwGlobal);
			if(nrc == 3){ continue; }
			if(nrc != 0){ nrc1 = nrc; }
		}
		return nrc1;
	}
	
	/*=========================================================================*/
	/* フレームに対しての処理を追加 00.9.2 K.Konomi	                           */
	/* プリチェックしてからタッチカウントする仕組みに変更 2002.10.09 T.Shimizu */
	/*=========================================================================*/
	if(ppdOrg->wType == ACT_FRAME){
		PPANEL_FRAME_RUN ppnlAct;      	    		//  フレーム動画データ
		WORD wPage;	/* int wPage */					///[NSV6.261] ﾌﾚｰﾑﾍﾟｰｼﾞ取得関数のｴﾗｰｺｰﾄﾞが0xFFFF.
		///			  ﾌﾚｰﾑﾍﾟｰｼﾞ範囲外ﾁｪｯｸをWORD型で統一するため,WORD型に変更する 2005.10.03
		pnlContents = ppdOrg->pnlContents;
		ppnlAct = pnlContents.ppnlFrameRun;
		
		/* フレーム切替用のタブの時はフレーム自体をカウントする            */
		/* カウント中はカウント処理を続ける                                */
		/* →１度離すまで切替先の部品をタッチできなくするため   2002.10.14 */
		if(ppnlAct->nWithTab){
			sRet = PNLEvent(hWnd, ppdOrg, pprwGlobal, nCheck, ptMouse, 0, NULL, NULL, 0, 0, 0);
			if( nCheck == PRECHECK_EVENT ){
				ppnlAct->nTabCnt++;
//====================================================
// [NSV3 Porting] added for touch ON processing for frame tab
//====================================================
#ifdef _LINUX
		if(ppdOrg->wType == ACT_FRAME){
			// todo 4.
//			if( /*!pprwGlobal->getrunglobal()->getFocusFlg() && */ppdOrg != pprwGlobal->getppdOnData() ){
				/// todo 3. [NSV810] NS15 ﾏｳｽ移動処理に備えて、ON中の部品ﾃﾞｰﾀを保持する
//				pprwGlobal->setppdOnData(ppdOrg);
				/// todo 3. [NSV810] NS15 ON中部品のフレーム領域を保持する
//				pprwGlobal->setrectFram( prectFrame );
				pprwGlobal->setppdOnFrameData(ppdOrg);
				PnlSetTouchFlags(ppdOrg,true);
//			}
		}
#endif/*_LINUX*/
			} else if( (nCheck==PRECHECK_OFF_EVENT) && (ppnlAct->nTabCnt>0) ){
				ppnlAct->nTabCnt--;
//===========================================================================================
// [NSV3 Porting] added for touch OFF processing(added frame tab touch counter condition).
//===========================================================================================
#ifdef _LINUX
		if(ppdOrg->wType == ACT_FRAME && ppnlAct->nTabCnt == 0){
			// todo 4.
//			if( /*!pprwGlobal->getrunglobal()->getFocusFlg() && */ppdOrg == pprwGlobal->getppdOnData() ){
				/// todo 3. [NSV810] NS15 ﾏｳｽ移動処理に備えて、ON中の部品ﾃﾞｰﾀを保持する
//				pprwGlobal->setppdOnData(NULL);
//				/// todo 3. [NSV810] NS15 ON中部品のフレーム領域を保持する
//				pprwGlobal->setrectFram( NULL );
				pprwGlobal->setppdOnFrameData(NULL);
				PnlSetTouchFlags(ppdOrg,false);
//			}
		}
#endif/*_LINUX*/
			}
			if( (sRet==FRAME_TAB_TYPE) || (ppdOrg->cDownUp!=0) ){
				goto CHECK_START;
			}
			/* 表示中フレームのタブ上にタッチ処理する部品が無い時は処理無しとする 2002.10.28 */
			else if( sRet==FRAME_DISPTAB_TYPE ){
//==============================================================================
//[NSV3 Porting]: Bug fix for Planio 624 NumIO was not display after a click
//==============================================================================
#ifdef _LINUX
				return(3);
#else
				return( 0 );
#endif
			}
		}
		
		//	表示ページ番号
		/* 2001.03.23 add by S.Nakata (S) */
		/* 切替えたﾌﾚｰﾑ番号を取得するように変更 */
		/* タブ無しフレームの時は元々の関数を使用する 2001.04.10 T.Shimizu ↓*/
		if(ppnlAct->nWithTab){
			wPage = PNLGetChangeFramePage(ppdOrg, ptMouse, ppnlAct);
			/* 2001.04.23 add by S.Nakata : ﾌﾚｰﾑ内部品のピキピキ対策 (S) */
			if(wPage==0xFFFF) {
				/* エラー時以前の処理を使用する */
				wPage = PNLGetFramePage(ppdOrg,pprwGlobal,0);
			}
			/* 2001.04.23 add by S.Nakata : ﾌﾚｰﾑ内部品のピキピキ対策 (E) */
		} else {
			wPage = PNLGetFramePage(ppdOrg,pprwGlobal,0);
		}
		/* タブ無しフレームの時は元々の関数を使用する 2001.04.10 T.Shimizu ↑*/
		/* 2001.03.23 add by S.Nakata (E) */
		
		/* フレームページが正しく無い場合は処理しない */
		if ( wPage >= ppnlAct->wPageMax ){
			return 0;	// out of page
		}
		
		/* フレーム情報取得 */
		iMax = (int)ppnlAct->pwActNumInPage[wPage];
		pppdTemp = ppnlAct->ppppnldataCell[wPage];
		if ( pppdTemp == NULL ) return 0;	// no data
		PNLOffsetRect(&ppdOrg->rBounds, &rectR, prectFrame);
		
		/* フレーム内部品にタッチイベント処理する部品があるか検索する */
		nrc1 = 0;
		for(i=0;i<iMax;i++){
			if ( pppdTemp[i] == NULL ){
				break;
			}
			
			/* プリチェックでタッチイベント処理する部品か確認する */
			if ( (sRet = PNLEvent(hWnd, pppdTemp[i], pprwGlobal, 
				nCheck, ptMouse, 0, &rectR, NULL, 0, 0, 0)) > 0 ){
				if((wType == MOUSE_OFF_EVENT || wType == MOUSE_OFF_DELAY ) && iIndex >=0){
					if(sRet!=OUT_OF_RECT_TYPE){
						if( (pppdTemp[i]->wType==ACT_TABLE) || (pppdTemp[i]->wType==ACT_TABLE_USER) ){
							nret = PNLEventTable(hWnd, pppdTemp[i], pprwGlobal, nCheck, ptMouse, 
								0, &rectR, NULL, 0, 0, 0 );
							if ( nret == 0 ){
								continue;
							}
						}
						iIndex = i;		//	部品あり
					}
				} else {
					iIndex = i;		//	部品あり
				}
			}
		}
		if( iIndex >= 0 ){
			/* イベント処理する部品があるのでタッチカウントする */
			nrc1 = PNLTouchCheck( hWnd, pppdTemp[iIndex], wType, ptMouse, &rectR ,pprwGlobal);
		}
		return(nrc1);
	}
	
	/*=======================================================================*/
	/* 図形、ラベル、ランプ、ビットマップはタッチチェックしない              */
	/* APT01-067 フレームのタッチが効かなくなる件対応 2001.05.29 T.Shimizu ↓*/
	/*           図形にタッチカウントがあったため                            */
	/* APT01-074 ラベルとビットマップもタッチカウントしない                  */
	/* V110_3－46 不具合修正 : ﾌﾚｰﾑ上にBMP部品を非表示にした場合、			 */
	/*            ﾀｲﾌﾟがACT_BITMAP_USERとなる対策                            */
	/*=======================================================================*/
//==============================================================================
//[NSV3 Porting]: Bug fix for Planio 624 NumIO was not display after a click
//==============================================================================
#ifdef _LINUX
	if( ((ppdOrg->wType >= ACT_RECT)  && (ppdOrg->wType <= ACT_GROUP))  ||
#else
	if( (ppdOrg->wType >= ACT_RECT)  && (ppdOrg->wType <= ACT_GROUP)  ||
#endif
		(ppdOrg->wType == ACT_LABEL) ||
		(ppdOrg->wType == ACT_LAMP)	  || (ppdOrg->wType == ACT_LAMP_USER) ||
		(ppdOrg->wType == ACT_BITMAP) || (ppdOrg->wType == ACT_BITMAP_USER) ){
		/* タッチ対象外の戻り値変更は[3] (Sony No9) 2001.10.03 */
		return(3);
	}
	
CHECK_START:
	/* 00.9.10 K.Konomi MsgBoxやDialog close時のOff event発行時はOn counterが１より大きくても0にする */
	if(wType & 0x8000){
		wType &= 0x7fff;
		bForceOff = TRUE;
	}
	
	/********************************************************************************/
	/*	部品タッチＯＮ時															*/
	/********************************************************************************/
	if (wType == MOUSE_ON_EVENT || wType == MOUSE_ON_DELAY) {
		
		if(	ppdOrg->cDownUp==0 ) {
			/* 最初の部品の情報を保管 */
			// 00.9.4 K.Konomi MsgBoxなどを開いた後にoff eventが消える件の対策
			if((wincmn->getuiEventChkTbl(0) & TOUCH_ON_EVENT_POST)== 0){		// 00.9.30 K.Konomi Passward後のPosteventのため
				wincmn->setuiEventChkTbl(0, TOUCH_ON_EVENT_SET);
				wincmn->setuiEventChkTbl(1, ptMouse->X);
				wincmn->setuiEventChkTbl(2, ptMouse->Y);
				wincmn->setuiEventChkTbl(3, (UINT)pprwGlobal->getwnd());
			}
		}
		ppdOrg->cDownUp++;
//====================================================
// [NSV3 Porting] setting true to  mouse move Touch check global flag 
// and corresponding parts flag
//====================================================
#ifdef _LINUX		
		PnlSetTouchFlags(ppdOrg,true);
#endif/*_LINUX*/		
		TRACE0(("PNLTouchCheck ON タッチ数=%d[wID=%d] f=%d xy=%d,%d\n",
			ppdOrg->cDownUp, ppdOrg->wID,
			wincmn->getuiEventChkTbl(0), wincmn->getuiEventChkTbl(1),
			wincmn->getuiEventChkTbl(2)));
		/* タッチカウンタが[1]になった時だけON処理する */
		if( ppdOrg->cDownUp != 1 ){
			return(1);
		} else {
			return(0);
		}
	}
	/********************************************************************************/
	/*	部品タッチＯＦＦ時															*/
	/********************************************************************************/
	else if (wType == MOUSE_OFF_EVENT || wType == MOUSE_OFF_DELAY) {
		TRACE0(("PNLTouchCheck OFF 減算前(%d)\n", ppdOrg->cDownUp));
		if( ppdOrg->cDownUp > 0 ) {
			ppdOrg->cDownUp--;
			if(bForceOff && ppdOrg->cDownUp){	// 00.9.10 K.Konomi MsgBoxやDialog close時のOff event発行時はOn counterが１より大きくても0にする
				ppdOrg->cDownUp = 0;
//====================================================
// [NSV3 Porting] for handling tab off event processing
//====================================================
#ifdef _LINUX
if(ppdOrg->wType == ACT_FRAME){
	// todo 4.
//	if( pprwGlobal->getrunglobal()->getFocusFlg()/* && !pprwGlobal->getoninput()*/ ){
//		// 余計にPostMessageされているためここで、一度スルーしておく
//		pprwGlobal->getrunglobal()->setFocusFlg( 0 );
//	}else{
//		/// todo 3. [NSV810] NS15 OFFされたので保持していたON中の部品ﾃﾞｰﾀを解除する
//		pprwGlobal->setppdOnData(NULL);
//		/// todo 3. [NSV810] NS15 ON中部品のフレーム領域をクリアする
//		pprwGlobal->setrectFram( NULL );
//	}
	pprwGlobal->setppdOnFrameData(NULL);
}
#endif/*_LINUX*/
//====================================================
// [NSV3 Porting] setting false to  mouse move Touch check global flag 
// and corresponding parts flag
//====================================================
#ifdef _LINUX		
		PnlSetTouchFlags(ppdOrg,false);
#endif/*_LINUX*/				
			}
			TRACE0(("PNLTouchCheck OFF タッチ数=%d[wID=%d]\n",
				ppdOrg->cDownUp, ppdOrg->wID));
			/* タッチカウンタが[0]になった時にOFF処理する */
			if( ppdOrg->cDownUp != 0 ) {
				return (1);
			} else {
				ppdOrg->cDownUp = 0;
//====================================================
// [NSV3 Porting] for handling tab off event processing
//====================================================
#ifdef _LINUX
if(ppdOrg->wType == ACT_FRAME){
	// todo 4.
//	if( pprwGlobal->getrunglobal()->getFocusFlg()/* && !pprwGlobal->getoninput()*/ ){
//		// 余計にPostMessageされているためここで、一度スルーしておく
//		pprwGlobal->getrunglobal()->setFocusFlg( 0 );
//	}else{
//		/// todo 3. [NSV810] NS15 OFFされたので保持していたON中の部品ﾃﾞｰﾀを解除する
//		pprwGlobal->setppdOnData(NULL);
//		/// todo 3. [NSV810] NS15 ON中部品のフレーム領域をクリアする
//		pprwGlobal->setrectFram( NULL );
//	}
	pprwGlobal->setppdOnFrameData(NULL);
}
#endif/*_LINUX*/
//====================================================
// [NSV3 Porting] setting false to  mouse move Touch check global flag 
// and corresponding parts flag
//====================================================
#ifdef _LINUX		
		PnlSetTouchFlags(ppdOrg,false);
#endif/*_LINUX*/	
				// 00.9.4 K.Konomi MsgBoxなどを開いた後にoff eventが消える件の対策
				if((wincmn->getuiEventChkTbl(0) & TOUCH_ON_EVENT_POST)== 0){		// 00.9.30 K.Konomi Passward後のPosteventのため
					wincmn->setuiEventChkTbl(0, 0);
					/* 仮想ｷｰでは無い場合は保持しているｳｨﾝﾄﾞｳﾊﾝﾄﾞﾙをｸﾘｱする 2003.03.26 */
					/* (仮想ｷｰの場合はEnterｷｰにOFFｲﾍﾞﾝﾄを送る必要があるため) */
					if( (HWND)wincmn->getuiEventChkTbl(3) != wincmn->gethWndVkey() ){
						wincmn->setuiEventChkTbl(3, NULL);	/* ﾌﾗｸﾞｸﾘｱ時にｳｨﾝﾄﾞｳﾊﾝﾄﾞﾙもｸﾘｱする */
					}
				}
				if(bForceOff){			// 00.9.30 K.Konomi MsgBox,Dialog close時のLbuttonUp時に対象の部品のOff eventが必ず走るようにする
					// ボタンにパスワードを割り付けた時、モニタ登録が走ってPNLSetLocalDevice()でnselectedがoffされてしまうため
					ppdOrg->nSelected = 1;
				}
				/* 強制OFF送信用ﾌﾗｸﾞをｸﾘｱ 2003.02.17 */
				if(wincmn->getnPostOff()){
					wincmn->setnPostOff(0);
				}
			}
		} else {
			/// todo . [NSV700] 2007.08.02 : ONディレイ完了時、タッチOFFイベントが入った場合
			/// 保持しているカウンターを減算しておく
			if( ppdOrg->cDownUpOrg > 0 ) {
				ppdOrg->cDownUpOrg--;
			}
			//printf("off 1???wType[%d],cDownUp[%d],cDownUpOrg[%d]...",wType,ppdOrg->cDownUp,ppdOrg->cDownUpOrg);
//====================================================
// [NSV3 Porting] for handling tab off event processing
//====================================================
#ifdef _LINUX
if(ppdOrg->wType == ACT_FRAME){
//	// todo 4.
//	if( pprwGlobal->getrunglobal()->getFocusFlg()/* && !pprwGlobal->getoninput()*/ ){
//		// 余計にPostMessageされているためここで、一度スルーしておく
//		pprwGlobal->getrunglobal()->setFocusFlg( 0 );
//	}else{
//		/// todo 3. [NSV810] NS15 OFFされたので保持していたON中の部品ﾃﾞｰﾀを解除する
//		pprwGlobal->setppdOnData(NULL);
//		/// todo 3. [NSV810] NS15 ON中部品のフレーム領域をクリアする
//		pprwGlobal->setrectFram( NULL );
//	}
	pprwGlobal->setppdOnFrameData(NULL);
}
#endif/*_LINUX*/
//====================================================
// [NSV3 Porting] setting false to  mouse move Touch check global flag 
// and corresponding parts flag
//====================================================
#ifdef _LINUX
		PnlSetTouchFlags(ppdOrg,false);
#endif/*_LINUX*/	
		}

		return (0);
	}
	
	return (0);
}

/*-------------------------------------------------------------------------
//  
//  機能     : InputModeフラグを設定する
//  
//  機能説明 : データブロックで標準キーボード以外を設定した場合に
//  		   確定を行わないと他の処理が動作しなくなるため
//  		   PANEL_DATAのnInputModeを設定するようにする
//  
//  返り値   : なし
//
//  作成     : 2002.01.16 T.Shimizu
-------------------------------------------------------------------------*/
void SetCursorInoutMode(
						void *pHandle,
						short nFlg		)
{
	PPANEL_USER_DLL	pudData = (PPANEL_USER_DLL)pHandle;
	PPANEL_DATA		ppdOrg;
	
	ASSERT(pHandle != NULL);
	
	ppdOrg = pudData->getpdData();
	ppdOrg->nInputMode = nFlg;
}

#endif /* _LINUX */
