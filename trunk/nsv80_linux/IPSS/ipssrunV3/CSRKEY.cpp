// ============================================================================
// @(h) CSRKEY.cpp

//	
//	カーソルキー入力処理
//	

#include "IPSSCommonInclude.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

int Chk1CycleFlags(void);

/* XXX */

// MODULE   : PNLSearchCursorMove
// ABSTRACT : WM_KEYDOWN カーソルキーメッセージ処理
// FUNCTION : none
// NOTE     : 
// RETURN   : 
// CREATE   : 98-10-21    普家浩文
// UPDATE   : none
/**
* PNLSearchCursorMoveの説明\n
* フォーカス移動先をデータ登録順から検索する処理\n
*   NSV5:フレーム制御フラグのA/B接点対応\n
*
* @param ULONG				ulKey		I:フォーカス移動方向
* @param PPANEL_RUN_WINDOW	pprwGlobal	I:画面別共通構造体
* @param int				nType		I:イベント種別\n
* @param PPANEL_DATA		ppdOrg		I:部品ヘッダ
* @param short				x			I:現在フォーカスのある部品のX座標
* @param short				y			I:現在フォーカスのある部品のY座標
* @param rect				*prectFrame	I:部品が属する矩形範囲(フレームなのでNULL)
* @param PPANEL_DATA		ppdTable	I:表の部品ヘッダ
* @param WORD				wCellX		I:表のＸ位置
* @param WORD				wCellY		I:表のＹ位置
*
* @return int		0 : フォーカスを受け取らない部品\n
*					1 : フォーカスを受け取る部品\n
*/
int WINAPI PNLSearchCursorMove(ULONG ulKey, PPANEL_RUN_WINDOW pprwGlobal, int nType, 
				PPANEL_DATA ppdOrg, short x, short y, rect *prectFrame, 
				PPANEL_DATA ppdTable, WORD wCellX, WORD wCellY)
{
    PANEL_CONTENTS pnlContents;                 //  動画毎の実データポインタ 
    PPANEL_TABLE_RUN ppnlTableRun;              //  表動画データ 
    PPANEL_FRAME_RUN ppnlFrameRun;              //  フレーム動画データ 
    PPANEL_TABLE_USER_RUN ppnlTableUserRun;     //  表USER動画データ 
    PPANEL_FRAME_USER_RUN ppnlFrameUserRun;     //  フレームUSER動画データ 
	PPANEL_DATA *pppdTemp;
	PAGE_FILE_HEAD *ppfhPage;					//	画面ファイルヘッダ
	int nXScreen;                             	//  画面のサイズ（セル） 横 
	int nYScreen;                             	//  画面のサイズ（セル） 縦 
	rect rectR;
	int nDistance;
	short x1, y1;
	int nRet;
	int i;
	int iMax;
	WORD wPage;	/* int wPage */					///[NSV6.261] ﾌﾚｰﾑﾍﾟｰｼﾞ取得関数のｴﾗｰｺｰﾄﾞが0xFFFF.
												///			  ﾌﾚｰﾑﾍﾟｰｼﾞ範囲外ﾁｪｯｸをWORD型で統一するため,WORD型に変更する 2005.10.03
	point ptMouse = {0};

	ASSERT(ppdOrg != NULL);

	//	各部品毎にデータセット
    pnlContents = ppdOrg->pnlContents;          //  動画毎の実データポインタ 
/* XXX */
	switch (ppdOrg->wType) 
	{
		case ACT_TABLE:				//  表動画 
			ppnlTableRun = pnlContents.ppnlTableRun;
			
			//	表内部の部品表示
			iMax = (int)ppnlTableRun->nXCell * 
										(int)ppnlTableRun->nYCell;
			pppdTemp = ppnlTableRun->pppnldataCell;
			if ( pppdTemp == NULL )
				return(0);
			
			if ( nType == NEXT_EVENT && pprwGlobal->gettable() != ppdOrg )
				return(0);						//	表のときは表のみ
			
			//	再帰呼出をする
			PNLOffsetRect(&ppdOrg->rBounds, &rectR, prectFrame);
			for ( i = 0 ; i < iMax ; i++ )
			{
				wCellX = i % ppnlTableRun->nXCell;
				wCellY = i / ppnlTableRun->nXCell;
				if ( pppdTemp[i] == NULL )
					break;
				PNLSearchCursorMove(ulKey, pprwGlobal, nType, pppdTemp[i], 
						x, y, &rectR, ppdOrg, wCellX, wCellY);
			}
			return(0);
			break;
			
		case ACT_FRAME:				//  フレーム動画 
			ppnlFrameRun = pnlContents.ppnlFrameRun;
			//  NSV5:B接対応
			if ( IPSSIsCtrlFlag(&ppnlFrameRun->numrCtrlDisp,ppnlFrameRun->nIndirectDisp) == 0 )
				return(0);
			if ( IPSSIsCtrlFlag(&ppnlFrameRun->numrCtrlInput,ppnlFrameRun->nIndirectInput) == 0 )
				return(0);
			
			//	表示ページ番号
			wPage = PNLGetFramePage(ppdOrg,pprwGlobal,0);
			if ( wPage >= ppnlFrameRun->wPageMax )
			{
				//	範囲外
				return(0);							//	非表示
			}
			
			//	フレーム内部の部品
		    iMax = (int)ppnlFrameRun->pwActNumInPage[wPage];
			pppdTemp = ppnlFrameRun->ppppnldataCell[wPage];
			if ( pppdTemp == NULL )
				return(0);

			pprwGlobal->setclipframe(&ppdOrg->rBounds);
			
			//	再帰呼出をする
			PNLOffsetRect(&ppdOrg->rBounds, &rectR, prectFrame);
			for ( i = 0 ; i < iMax ; i++ )
			{
				if ( pppdTemp[i] == NULL )
					break;
				PNLSearchCursorMove(ulKey, pprwGlobal, nType, pppdTemp[i], 
						x, y, &rectR, ppdTable, wCellX, wCellY);
			}
			pprwGlobal->setclipframe(NULL);
			return(0);
			break;
			
		case ACT_TABLE_USER:		//  表USER動画 
			ppnlTableUserRun = pnlContents.ppnlTableUserRun;
			
			//	表内部の部品表示
			iMax = (int)ppnlTableUserRun->nXCell * 
										(int)ppnlTableUserRun->nYCell;
			pppdTemp = ppnlTableUserRun->pppnldataCell;
			if ( pppdTemp == NULL )
				return(0);
			
			if ( nType == NEXT_EVENT && pprwGlobal->gettable() != ppdOrg )
				return(0);						//	表のときは表のみ
			
			//	再帰呼出をする
			PNLOffsetRect(&ppdOrg->rBounds, &rectR, prectFrame);
			for ( i = 0 ; i < iMax ; i++ )
			{
				wCellX = i % ppnlTableUserRun->nXCell;
				wCellY = i / ppnlTableUserRun->nXCell;
				if ( pppdTemp[i] == NULL )
					break;
				PNLSearchCursorMove(ulKey, pprwGlobal, nType, pppdTemp[i], 
						x, y, &rectR, ppdOrg, wCellX, wCellY);
			}
			return(0);
			break;
			
		case ACT_FRAME_USER:		//  フレームUSER動画 
			ppnlFrameUserRun = pnlContents.ppnlFrameUserRun;
			if ( PNLIsNumDisp(&ppnlFrameUserRun->numrCtrlDisp) == 0 )
				return(0);
			if ( PNLIsNumDisp(&ppnlFrameUserRun->numrCtrlInput) == 0 )
				return(0);
			
			//	表示ページ番号
			wPage = PNLGetFramePage(ppdOrg,pprwGlobal,0);
			///[NSV6.261] ﾌﾚｰﾑのﾍﾟｰｼﾞ番号の取得に失敗したら範囲外とする 2005.10.03
			if ( wPage >= ppnlFrameUserRun->wPageMax )
			{
				//	範囲外
				return(0);							//	非表示
			}
			
			//	フレーム内部の部品
		    iMax = (int)ppnlFrameUserRun->pwActNumInPage[wPage];
			pppdTemp = ppnlFrameUserRun->ppppnldataCell[wPage];
			if ( pppdTemp == NULL )
				return(0);
			
			//	再帰呼出をする
			PNLOffsetRect(&ppdOrg->rBounds, &rectR, prectFrame);
			for ( i = 0 ; i < iMax ; i++ )
			{
				if ( pppdTemp[i] == NULL )
					return(0);
				PNLSearchCursorMove(ulKey, pprwGlobal, nType, pppdTemp[i], 
						x, y, &rectR, ppdTable, wCellX, wCellY);
			}
			
			return(0);
			break;
		case ACT_RECT:		// 矩形
		case ACT_OVAL:		// 円
		case ACT_LINE:		// 直線
		case ACT_POLY:		// 多角形
		case ACT_PIE:		// 扇形
		case ACT_ARC:		// 円弧
		case ACT_LINES:		// 連続直線
		case ACT_ALLOW:		// NSV62:矢印図形
		case ACT_GROUP:		// Group
			return(0);
			break;
		default:
			if ( nType == NEXT_EVENT && ppdTable == NULL )
				return(0);						//	表のときは表のみ
			PNLOffsetRect(&ppdOrg->rBounds, &rectR, prectFrame);
			ptMouse.X = rectR.Xmin;
			ptMouse.Y = rectR.Ymin;
			// 入力可能か問い合わせる
			nRet = PNLEvent(pprwGlobal->getwnd(),ppdOrg, pprwGlobal, 
							PRECHECK_EVENT, &ptMouse, 0, prectFrame, 
							ppdTable, wCellX, wCellY,0);
			if(nRet == 3) break;		// 入力OK
			return(0);
	}
	
	
	//	今回の部品がそれぞれの方向で一番近いか？
	PNLOffsetRect(&ppdOrg->rBounds, &rectR, prectFrame);
	ppfhPage = pprwGlobal->getpfgpage();			//	画面ファイルヘッダ
	nXScreen = ppfhPage->nXScreen;             	//  画面のサイズ（セル） 横 
	nYScreen = ppfhPage->nYScreen;             	//  画面のサイズ（セル） 縦 
	x1 = rectR.Xmin;
	y1 = rectR.Ymin;
	switch(ulKey)
	{
		case VK_UP:				//	上
			if ( x1 < x )
			{
				//	この図形は左にある
				nDistance = (x - x1) * nYScreen + y - y1;
			}
			else if ( x1 == x )
			{
				//	この図形は線上にある
				if ( y1 < y )
				{
					//	この図形は上にある
					nDistance = y - y1;
				}
				else
				{
					//	この図形は下にある
					nDistance = nXScreen * nYScreen + y - y1;
				}
			}
			else
			{
				//	この図形は右にある
				nDistance = (nXScreen + x - x1) * nYScreen + y - y1;
			}
			break;
		case VK_DOWN:			//	下
			if ( x1 < x )
			{
				//	この図形は左にある
				nDistance = (nXScreen + x1 - x) * nYScreen + y1 - y;
			}
			else if ( x1 == x )
			{
				//	この図形は線上にある
				if ( y1 <= y )
				{
					//	この図形は上にある
					nDistance = nXScreen * nYScreen + y1 - y;
				}
				else
				{
					//	この図形は下にある
					nDistance = y1 - y;
				}
			}
			else
			{
				//	この図形は右にある
				nDistance = (x1 - x) * nYScreen + y1 - y;
			}
			break;
		case VK_RIGHT:			//	右
			if ( y1 < y )
			{
				//	この図形は上にある
				nDistance = (nYScreen + y1 - y) * nXScreen + x1 - x;
			}
			else if ( y1 == y )
			{
				//	この図形は線上にある
				if ( x1 <= x )
				{
					//	この図形は左にある
					nDistance = nYScreen * nXScreen + x1 - x;
				}
				else
				{
					//	この図形は右にある
					nDistance = x1 - x;
				}
			}
			else
			{
				//	この図形は下にある
				nDistance = (y1 - y) * nXScreen + x1 - x;
			}
			break;
		case VK_LEFT:			//	左
			if ( y1 < y )
			{
				//	この図形は上にある
				nDistance = (y - y1) * nXScreen + x - x1;
			}
			else if ( y1 == y )
			{
				//	この図形は線上にある
				if ( x1 < x )
				{
					//	この図形は左にある
					nDistance = x - x1;
				}
				else
				{
					//	この図形は右にある
					nDistance = nYScreen * nXScreen + x - x1;
				}
			}
			else
			{
				//	この図形は下にある
				nDistance = (nYScreen + y - y1) * nXScreen + x - x1;
			}
			break;
	}
	
	if ( pprwGlobal->getcursordistance() > nDistance )
	{
		//	今回のほうが近い
		pprwGlobal->setcursordistance(nDistance);
		pprwGlobal->setcursorsearch(ppdOrg);
		pprwGlobal->setrectcursorsearchpointer(prectFrame);
		if ( prectFrame != NULL )
		{
			pprwGlobal->setrectcursorsearch(prectFrame);
		}
		pprwGlobal->setcursorsearchtable(ppdTable);
		pprwGlobal->setcursorsearchcell(wCellX, wCellY);
		pprwGlobal->setcursorframe(pprwGlobal->getclipframe());
	}
	
	return(1);
}

// MODULE   : PNLSearchInputPosSub
// ABSTRACT : WM_KEYDOWN カーソルキーメッセージ処理
// FUNCTION : none
// NOTE     : 
// RETURN   : 
// CREATE   : 98-10-21    普家浩文
// UPDATE   : none
/**
* PNLSearchInputPosSubの説明\n
* フォーカス移動先を現在のフォーカス位置から検索する処理\n
*   NSV5:フレーム制御フラグのA/B接点対応\n
*
* @param ULONG				ulKey		I:フォーカス移動方向
* @param PPANEL_RUN_WINDOW	pprwGlobal	I:画面別共通構造体
* @param int				nType		I:イベント種別\n
* @param PPANEL_DATA		ppdOrg		I:部品ヘッダ
* @param short				x			I:現在フォーカスのある部品のX座標
* @param short				y			I:現在フォーカスのある部品のY座標
* @param rect				*prectFrame	I:部品が属する矩形範囲(フレームなのでNULL)
* @param PPANEL_DATA		ppdTable	I:表の部品ヘッダ
* @param WORD				wCellX		I:表のＸ位置
* @param WORD				wCellY		I:表のＹ位置
*
* @return int		0 : フォーカスを受け取らない部品\n
*					1 : フォーカスを受け取る部品\n
*/
int WINAPI PNLSearchInputPosSub(ULONG ulKey, PPANEL_RUN_WINDOW pprwGlobal, int nType, 
				PPANEL_DATA ppdOrg, short x, short y, rect *prectFrame, 
				PPANEL_DATA ppdTable, WORD wCellX, WORD wCellY)
{
    PANEL_CONTENTS pnlContents;                 //  動画毎の実データポインタ 
    PPANEL_TABLE_RUN ppnlTableRun;              //  表動画データ 
    PPANEL_FRAME_RUN ppnlFrameRun;              //  フレーム動画データ 
    PPANEL_TABLE_USER_RUN ppnlTableUserRun;     //  表USER動画データ 
	PPANEL_DATA *pppdTemp;
	PAGE_FILE_HEAD *ppfhPage;					//	画面ファイルヘッダ
	int nXScreen;                             	//  画面のサイズ（セル） 横 
	int nYScreen;                             	//  画面のサイズ（セル） 縦 
	rect rectR;
	int nDistance;
	short x1, y1;
	int nRet;
	int i;
	int iMax;
	WORD wPage;	/* int wPage */					///[NSV6.261] ﾌﾚｰﾑﾍﾟｰｼﾞ取得関数のｴﾗｰｺｰﾄﾞが0xFFFF.
												///			  ﾌﾚｰﾑﾍﾟｰｼﾞ範囲外ﾁｪｯｸをWORD型で統一するため,WORD型に変更する 2005.10.03
	point ptMouse = {0};

	ASSERT(ppdOrg != NULL);

	//	各部品毎にデータセット
    pnlContents = ppdOrg->pnlContents;          //  動画毎の実データポインタ 
/* XXX */
	switch (ppdOrg->wType) 
	{
		case ACT_TABLE:				//  表動画 
			ppnlTableRun = pnlContents.ppnlTableRun;
			
			//	表内部の部品表示
			iMax = (int)ppnlTableRun->nXCell * 
										(int)ppnlTableRun->nYCell;
			pppdTemp = ppnlTableRun->pppnldataCell;
			if ( pppdTemp == NULL )
				return(0);
			
			//	再帰呼出をする
			PNLOffsetRect(&ppdOrg->rBounds, &rectR, prectFrame);
			for ( i = 0 ; i < iMax ; i++ )
			{
				wCellX = i % ppnlTableRun->nXCell;
				wCellY = i / ppnlTableRun->nXCell;
				if ( pppdTemp[i] == NULL )
					break;
				PNLSearchInputPosSub(ulKey, pprwGlobal, nType, pppdTemp[i], 
						x, y, &rectR, ppdOrg, wCellX, wCellY);
			}
			return(0);
			break;
			
		case ACT_FRAME:				//  フレーム動画 
			ppnlFrameRun = pnlContents.ppnlFrameRun;
			//  NSV5:B接対応
			if ( IPSSIsCtrlFlag(&ppnlFrameRun->numrCtrlDisp,ppnlFrameRun->nIndirectDisp) == 0 )
				return(0);
			if ( IPSSIsCtrlFlag(&ppnlFrameRun->numrCtrlInput,ppnlFrameRun->nIndirectInput) == 0 )
				return(0);
			
			//	表示ページ番号
			wPage = PNLGetFramePage(ppdOrg,pprwGlobal,0);
			///[NSV6.261] ﾌﾚｰﾑのﾍﾟｰｼﾞ番号の取得に失敗したら範囲外とする 2005.10.03
			if ( wPage >= ppnlFrameRun->wPageMax )
			{
				//	範囲外
				return(0);							//	非表示
			}
			
			//	フレーム内部の部品
		    iMax = (int)ppnlFrameRun->pwActNumInPage[wPage];
			pppdTemp = ppnlFrameRun->ppppnldataCell[wPage];
			if ( pppdTemp == NULL )
				return(0);

			pprwGlobal->setclipframe(&ppdOrg->rBounds);
			
			//	再帰呼出をする
			PNLOffsetRect(&ppdOrg->rBounds, &rectR, prectFrame);
			for ( i = 0 ; i < iMax ; i++ )
			{
				if ( pppdTemp[i] == NULL )
					break;
				PNLSearchInputPosSub(ulKey, pprwGlobal, nType, pppdTemp[i], 
						x, y, &rectR, ppdTable, wCellX, wCellY);
			}
			pprwGlobal->setclipframe(NULL);
			return(0);
			break;
			
		case ACT_TABLE_USER:		//  表USER動画 
			ppnlTableUserRun = pnlContents.ppnlTableUserRun;
			
			//	表内部の部品表示
			iMax = (int)ppnlTableUserRun->nXCell * 
										(int)ppnlTableUserRun->nYCell;
			pppdTemp = ppnlTableUserRun->pppnldataCell;
			if ( pppdTemp == NULL )
				return(0);
			
			//	再帰呼出をする
			PNLOffsetRect(&ppdOrg->rBounds, &rectR, prectFrame);
			for ( i = 0 ; i < iMax ; i++ )
			{
				wCellX = i % ppnlTableUserRun->nXCell;
				wCellY = i / ppnlTableUserRun->nXCell;
				if ( pppdTemp[i] == NULL )
					break;
				PNLSearchInputPosSub(ulKey, pprwGlobal, nType, pppdTemp[i], 
						x, y, &rectR, ppdOrg, wCellX, wCellY);
			}
			return(0);
			break;
			
		case ACT_RECT:		// 矩形
		case ACT_OVAL:		// 円
		case ACT_LINE:		// 直線
		case ACT_POLY:		// 多角形
		case ACT_PIE:		// 扇形
		case ACT_ARC:		// 円弧
		case ACT_LINES:		// 連続直線
		case ACT_ALLOW:		// NSV62:矢印図形
		case ACT_GROUP:		// Group
			return(0);
			break;
		default:
			PNLOffsetRect(&ppdOrg->rBounds, &rectR, prectFrame);
			ptMouse.X = rectR.Xmin;
			ptMouse.Y = rectR.Ymin;
			// 入力可能か問い合わせる
			nRet = PNLEvent(pprwGlobal->getwnd(),ppdOrg, pprwGlobal, 
							PRECHECK_EVENT, &ptMouse, 0, prectFrame, 
							ppdTable, wCellX, wCellY,0);
			if(nRet == 3) break;		// 入力OK
			return(0);
	}
	
	
	//	今回の部品がそれぞれの方向で一番近いか？
	PNLOffsetRect(&ppdOrg->rBounds, &rectR, prectFrame);
	ppfhPage = pprwGlobal->getpfgpage() ;			//	画面ファイルヘッダ
	nXScreen = ppfhPage->nXScreen;             	//  画面のサイズ（セル） 横 
	nYScreen = ppfhPage->nYScreen;             	//  画面のサイズ（セル） 縦 
	switch(ulKey)
	{
		case VK_UP:				//	上
			x1 = rectR.Xmin+(rectR.Xmax-rectR.Xmin)/2;
			y1 = rectR.Ymin;
			if(y1 >= y) return 0;		/* 下 */
			nDistance = (x1-x)*(x1-x)*2+(y1-y)*(y1-y);
			break;
			if ( x1 < x )
			{
				//	この図形は左にある
				nDistance = (x - x1) * nYScreen + y - y1;
			}
			else if ( x1 == x )
			{
				//	この図形は線上にある
				if ( y1 < y )
				{
					//	この図形は上にある
					nDistance = y - y1;
				}
				else
				{
					//	この図形は下にある
					nDistance = nXScreen * nYScreen + y - y1;
				}
			}
			else
			{
				//	この図形は右にある
				nDistance = (nXScreen + x - x1) * nYScreen + y - y1;
			}
			break;
		case VK_DOWN:			//	下
			x1 = rectR.Xmin+(rectR.Xmax-rectR.Xmin)/2;
			y1 = rectR.Ymax;
			if(y1 <= y) return 0;		/* 上 */
			nDistance = (x1-x)*(x1-x)*2+(y1-y)*(y1-y);
			break;
			if ( x1 < x )
			{
				//	この図形は左にある
				nDistance = (nXScreen + x1 - x) * nYScreen + y1 - y;
			}
			else if ( x1 == x )
			{
				//	この図形は線上にある
				if ( y1 <= y )
				{
					//	この図形は上にある
					nDistance = nXScreen * nYScreen + y1 - y;
				}
				else
				{
					//	この図形は下にある
					nDistance = y1 - y;
				}
			}
			else
			{
				//	この図形は右にある
				nDistance = (x1 - x) * nYScreen + y1 - y;
			}
			break;
		case VK_RIGHT:			//	右
			x1 = rectR.Xmax;
			y1 = rectR.Ymin+(rectR.Ymax-rectR.Ymin)/2;
			if(x1 <= x) return 0;		/* 左 */
			nDistance = (x1-x)*(x1-x)+(y1-y)*(y1-y)*2;
			break;
			if ( y1 < y )
			{
				//	この図形は上にある
				nDistance = (nYScreen + y1 - y) * nXScreen + x1 - x;
			}
			else if ( y1 == y )
			{
				//	この図形は線上にある
				if ( x1 <= x )
				{
					//	この図形は左にある
					nDistance = nYScreen * nXScreen + x1 - x;
				}
				else
				{
					//	この図形は右にある
					nDistance = x1 - x;
				}
			}
			else
			{
				//	この図形は下にある
				nDistance = (y1 - y) * nXScreen + x1 - x;
			}
			break;
		case VK_LEFT:			//	左
			x1 = rectR.Xmin;
			y1 = rectR.Ymin+(rectR.Ymax-rectR.Ymin)/2;
			if(x1 >= x) return 0;		/* 右 */
			nDistance = (x1-x)*(x1-x)+(y1-y)*(y1-y)*2;
			break;
			if ( y1 < y )
			{
				//	この図形は上にある
				nDistance = (y - y1) * nXScreen + x - x1;
			}
			else if ( y1 == y )
			{
				//	この図形は線上にある
				if ( x1 < x )
				{
					//	この図形は左にある
					nDistance = x - x1;
				}
				else
				{
					//	この図形は右にある
					nDistance = nYScreen * nXScreen + x - x1;
				}
			}
			else
			{
				//	この図形は下にある
				nDistance = (nYScreen + y - y1) * nXScreen + x - x1;
			}
			break;
	}
	
	if ( pprwGlobal->getcursordistance() > nDistance )
	{
		//	今回のほうが近い
		pprwGlobal->setcursordistance(nDistance);
		pprwGlobal->setcursorsearch(ppdOrg);
		pprwGlobal->setrectcursorsearchpointer(prectFrame);
		if ( prectFrame != NULL )
		{
			pprwGlobal->setrectcursorsearch(prectFrame);
		}
		pprwGlobal->setcursorsearchtable(ppdTable);
		pprwGlobal->setcursorsearchcell(wCellX, wCellY);
		pprwGlobal->setcursorframe(pprwGlobal->getclipframe());
	}
	
	return(1);
}


// MODULE   : PNLCursorKeyDown
// ABSTRACT : WM_KEYDOWN カーソルキーメッセージ処理
// FUNCTION : none
// NOTE     : 
// RETURN   : 
// CREATE   : 98-10-21    普家浩文
// UPDATE   : none
void WINAPI PNLCursorKeyDown(ULONG ulKey, PPANEL_RUN_WINDOW pprwGlobal, int nType)
{
    PPANEL_TABLE_USER_RUN ppnlAct;         		//  USER表動画データ 
	PPANEL_RUN_GLOBAL pprgGlobal;
	PPANEL_DATA ppdOrg;
	rect rectR;
	rect *prectFrame;
	PPANEL_DATA ppdTable;
	WORD wCellX;
	WORD wCellY;
	WORD wNewCellX;
	WORD wNewCellY;
	PPANEL_DATA *pppdTemp;
	point ptMouse = {0};
	int i;
	int iRet;
	
	if ( pprwGlobal == NULL )
		return;									//	画面未ロード
	
	pprgGlobal = pprwGlobal->getrunglobal();
	if ( pprgGlobal == NULL )
		return;
	
	if ( pprwGlobal->getcursor() == NULL )		//	現在カーソルを持っていない
		return;
	
	if ( nType == CURSOR_EVENT )
	{
		if ( pprgGlobal->getcursormode() == 0 )		//	カーソルモードでない
			return;
		if ( pprwGlobal->getoninput() == 0 )		//	現在カーソルを持っていない
			return;
	}
	
	pppdTemp = pprwGlobal->getpdpage();
	if ( pppdTemp == NULL )
		return;
	
	if ( pprwGlobal->getcursor()->nInput == 1 )
	{
		//	入力中なのでだめ
		MessageBeep(MB_ICONASTERISK);
		return;
	}
	
	//	まだ１文字も入力していない
	//	したがって、入力をキャンセル
	if ( nType == CURSOR_EVENT )
	{
		pprwGlobal->getcursor()->nInput = 0;       //  1:入力中(ラン)
		PNLStringEnter(pprwGlobal, CANCEL_EVENT);
	}
	
	//	検索実施
	ppdOrg = pprwGlobal->getcursor();
/* XXX */
	pprwGlobal->setcursordistance(0x7fffffff);
	pprwGlobal->setcursorsearch(ppdOrg);
	pprwGlobal->setrectcursorsearch(pprwGlobal->getframepointer());
	pprwGlobal->setcursorsearchtable(pprwGlobal->gettable());
	pprwGlobal->setcursorsearchcell(pprwGlobal->getcellx(), pprwGlobal->getcelly());
	PNLOffsetRect(&ppdOrg->rBounds, &rectR, pprwGlobal->getframepointer());
	for ( i = 0 ; i < (int)pprwGlobal->getpfgpage()->nTotalAct ; i++ )
	{
		if ( pppdTemp[i] == NULL )
			break;
		PNLSearchCursorMove(ulKey, pprwGlobal, nType, pppdTemp[i], 
						rectR.Xmin, rectR.Ymin, NULL, NULL, 0, 0);
	}
	
	iRet = 1;
	if ( nType == NEXT_EVENT && pprwGlobal->gettable() != NULL )
	{
		if ( pprwGlobal->gettable()->wType == ACT_TABLE_USER )
		{
			//	表の次選択なので、ユーザ表のときは、ユーザDLLコール
			ppnlAct = pprwGlobal->gettable()->pnlContents.ppnlTableUserRun;
			iRet = PNLUserNextCell(pprgGlobal, pprgGlobal->getdllinfo(),
				(char *)ppnlAct->szLibName,
				ppdOrg, pprwGlobal->getframepointer(), pprwGlobal->gettable(),
				pprwGlobal->getcellx(), pprwGlobal->getcelly(),
				&wNewCellX, &wNewCellY,0,NULL);
			if ( iRet == 2 || iRet < 0 )
				return;
			if ( iRet == 0 )
			{
				ppdOrg = ppnlAct->pppnldataCell[wNewCellY*ppnlAct->nXCell+
												wNewCellX];
				prectFrame = pprwGlobal->getframepointer();
				ppdTable = pprwGlobal->gettable();
				wCellX = wNewCellX;
				wCellY = wNewCellY;
			}
		}
	}
	
	if ( iRet == 1 )
	{
		ppdOrg = pprwGlobal->getcursorsearch();
		prectFrame = pprwGlobal->getrectcursorsearchpointer();
		ppdTable = pprwGlobal->getcursorsearchtable();
		wCellX = pprwGlobal->getcursorsearchcellx();
		wCellY = pprwGlobal->getcursorsearchcelly();
	}
	
	//	新しい部品を選択
	PNLEvent(pprwGlobal->getwnd(),ppdOrg, pprwGlobal, 
			nType, &ptMouse, 0, prectFrame, 
			ppdTable, wCellX, wCellY,3);

}



// MODULE   : PNLCursorDisp
// ABSTRACT : カーソル表示なしからカーソル表示へ移行
// FUNCTION : none
// NOTE     : 
// RETURN   : 
// CREATE   : 98-10-26    普家浩文
// UPDATE   : none
void WINAPI PNLCursorDisp(PPANEL_RUN_WINDOW pprwGlobal)
{
	PPANEL_RUN_GLOBAL pprgGlobal;
	PPANEL_DATA *pppdTemp;
	point ptMouse = {0};
	PPANEL_DATA ppdOrg;
	rect *prectFrame;
	PPANEL_DATA ppdTable;
	WORD wCellX;
	WORD wCellY;
	int i;

	ASSERT(pprwGlobal != NULL);

	pprgGlobal = pprwGlobal->getrunglobal();
	pppdTemp = pprwGlobal->getpdpage();
	if ( pppdTemp == NULL )
		return;
/* XXX */
	pprwGlobal->setcursordistance(0x7fffffff);
	for ( i = 0 ; i < (int)pprwGlobal->getpfgpage()->nTotalAct ; i++ )
	{
		if ( pppdTemp[i] == NULL )
			break;
		PNLSearchCursorMove(VK_RIGHT, pprwGlobal, 
			CURSOR_EVENT, pppdTemp[i], -1, -1, NULL, 
			NULL, 0, 0);
	}
	
	if ( pprwGlobal->getcursordistance() != 0x7fffffff )
	{
		ppdOrg = pprwGlobal->getcursorsearch();
		prectFrame = pprwGlobal->getrectcursorsearchpointer();
		ppdTable = pprwGlobal->getcursorsearchtable();
		wCellX = pprwGlobal->getcursorsearchcellx();
		wCellY = pprwGlobal->getcursorsearchcelly();
		//	新しい部品を選択
		PNLEvent(pprwGlobal->getwnd(),ppdOrg, pprwGlobal, 
				CURSOR_EVENT, &ptMouse, 0, prectFrame, 
				ppdTable, wCellX, wCellY,3);
	}
}

// MODULE   : PNLSearchInputPos
// ABSTRACT : 指定の入力位置へ
// FUNCTION : 0:OK <>0:not found
// NOTE     : 
// RETURN   : 
// CREATE   : 99-10-9    K.Konomi
// UPDATE   : none
/**
 * 移動タイプで指定された方向の入力可能部品を検索して \n
 * フォーカスをあてる関数です。\n
 *
 * @param PPANEL_RUN_WINDOW pprwGlobal \n
 * 			I: ウィンドウ毎Global構造体のポインタ \n
 * @param short nType \n
 * 			I: 移動タイプ \n
 *				0 : ﾌｫｰｶｽ入力順序先頭(入力順序1以上)／画面左上の入力\n
 *				1 : 一番近い上方向の入力\n
 *				2 : 一番近い下方向の入力\n
 *				3 : 一番近い左方向の入力\n
 *				4 : 一番近い右方向の入力\n
 *				5 : ﾌｫｰｶｽ入力順序昇順(入力順序1以上)／登録昇順(入力順序0)\n
 *				6 : ﾌｫｰｶｽ入力順序昇順(入力順序1以上)／登録昇順(入力順序0)\n
 *				7 : ﾌｫｰｶｽ入力順序最後(入力順序1以上)\n
 *
 * @return int  0 : 入力位置に移動成功 \n
 *			   -1 : 入力位置に移動出来ない \n
 *
 * @see IPSSSendData2Parts(),PNLKeyDown() \n
 *
 * @todo 1. 2015/07/24 [APT14-015]  表内の場合は絶対座標に補正するように修正
 * @note V5より連続入力に対応するため、nType=5(登録昇順⇒入力昇順),=6(登録降順⇒入力降順)に変更する。\n
 */
int WINAPI PNLSearchInputPos(PPANEL_RUN_WINDOW pprwGlobal,short nType)
{
	PPANEL_RUN_GLOBAL pprgGlobal;
	PPANEL_DATA *pppdTemp;
	point ptMouse = {0};
	PPANEL_DATA ppdOrg;
	rect *prectFrame;
	PPANEL_DATA ppdTable;
	WORD wCellX;
	WORD wCellY;
	int i;
	short x,y,nID;
	short nNowNo;		// NSV5

	ASSERT(pprwGlobal != NULL);

	pprgGlobal = pprwGlobal->getrunglobal();
	pppdTemp = pprwGlobal->getpdpage();
	if ( pppdTemp == NULL )
		return -1;
	pprwGlobal->setcursordistance(0x7fffffff);

	/* NSV5:入力フォーカス移動順序指定 */
	/* 先頭、次、前、最後のみ対応      */
	nNowNo = PNLGetInputNo( pprwGlobal, pprwGlobal->getcursor() );
	if( (nNowNo>0) &&
		( (nType==0) || (nType==5) || (nType==6) || (nType==7) )){
		PNLSerchInputParts(pprwGlobal, nType, nNowNo );
	}
	else if(nType == 5){		/* 登録昇順 */
		if(pprwGlobal->getoninput()==1 && pprwGlobal->getcursor()){
			for ( i = 0 ; i < (int)pprwGlobal->getpfgpage()->nTotalAct ; i++ ){
				if ( pppdTemp[i] == NULL )	break;
				if(pppdTemp[i] == pprwGlobal->getcursor()){
					i++;
					break;
				}
			}
		} else {
			i=0;
		}
		for (  ; i < (int)pprwGlobal->getpfgpage()->nTotalAct ; i++ ){
			if ( pppdTemp[i] == NULL )	break;
			/* NSV5:移動順無しの時のみ処理する→移動順有りの場合はシートからベースに移動しているので中止する */
			if ( PNLGetInputNo( pprwGlobal, pppdTemp[i] ) > 0 ){ break; }
			if(PNLSearchCursorMove(VK_RIGHT, pprwGlobal, CURSOR_EVENT, pppdTemp[i], -1, -1, NULL, NULL, 0, 0)) break;
		}
	} else if(nType == 6){	/* 登録降順 */
		if(pprwGlobal->getoninput()==1 && pprwGlobal->getcursor()){
			for ( i = (int)pprwGlobal->getpfgpage()->nTotalAct-1;i>=0 ; i-- ){
				if ( pppdTemp[i] == NULL )	continue;
				if(pppdTemp[i] == pprwGlobal->getcursor()){
					i--;
					break;
				}
			}
		} else {
			i=pprwGlobal->getpfgpage()->nTotalAct-1;
		}
		for (;i>=0 ; i-- ){
			if ( pppdTemp[i] == NULL ) continue;
			if(PNLSearchCursorMove(VK_RIGHT, pprwGlobal, CURSOR_EVENT, pppdTemp[i], -1, -1, NULL, NULL, 0, 0)) break;
		}
	} else if(nType>=0 && nType<=4){
		switch(nType){
		case 0:			/* 画面左上の入力 */
			x = y = -1;
			break;
		case 1:			/* 一番近い上方向の入力 */
			if(pprwGlobal->getcursor()==NULL) return -1;
			x = pprwGlobal->getcursor()->rBounds.Xmin+(pprwGlobal->getcursor()->rBounds.Xmax - pprwGlobal->getcursor()->rBounds.Xmin)/2;
			y = pprwGlobal->getcursor()->rBounds.Ymin;
			nID = pprwGlobal->getcursor()->wID;
			break;
		case 2:			/* 一番近い下方向の入力 */
			if(pprwGlobal->getcursor()==NULL) return -1;
			x = pprwGlobal->getcursor()->rBounds.Xmin+(pprwGlobal->getcursor()->rBounds.Xmax - pprwGlobal->getcursor()->rBounds.Xmin)/2;
			y = pprwGlobal->getcursor()->rBounds.Ymax;
			nID = pprwGlobal->getcursor()->wID;
			break;
		case 3:			/* 一番近い左方向の入力 */
			if(pprwGlobal->getcursor()==NULL) return -1;
			x = pprwGlobal->getcursor()->rBounds.Xmin;
			y = pprwGlobal->getcursor()->rBounds.Ymin+(pprwGlobal->getcursor()->rBounds.Ymax - pprwGlobal->getcursor()->rBounds.Ymin)/2;
			nID = pprwGlobal->getcursor()->wID;
			break;
		case 4:			/* 一番近い右方向の入力 */
			if(pprwGlobal->getcursor()==NULL) return -1;
			x = pprwGlobal->getcursor()->rBounds.Xmax;
			y = pprwGlobal->getcursor()->rBounds.Ymin+(pprwGlobal->getcursor()->rBounds.Ymax - pprwGlobal->getcursor()->rBounds.Ymin)/2;
			nID = pprwGlobal->getcursor()->wID;
			break;
		}
// 2005.03.17	[WinRun] ソース統合
		if(nType>=1 && nType<=4){
			/* ﾌﾚｰﾑ内の場合は絶対座標に補正 */
			if( pprwGlobal->getcursorframe() ){
				x += pprwGlobal->getcursorframe()->Xmin;
				y += pprwGlobal->getcursorframe()->Ymin;
			}
			// todo 1. APT14-15  表内の場合は絶対座標に補正
			if ( pprwGlobal->gettable() ) {
				x += pprwGlobal->gettable()->rBounds.Xmin;
				y += pprwGlobal->gettable()->rBounds.Ymin;
			} 
		}

		for ( i = 0 ; i < (int)pprwGlobal->getpfgpage()->nTotalAct ; i++ ){
			if ( pppdTemp[i] == NULL )
			break;
			switch(nType){
			case 0:			/* 画面左上の入力 */
				PNLSearchCursorMove(VK_RIGHT, pprwGlobal, 
					CURSOR_EVENT, pppdTemp[i], x, y, NULL, NULL, 0, 0);
				break;
			case 1:			/* 一番近い上方向の入力 */
				if(pppdTemp[i]->wID != nID){
					PNLSearchInputPosSub(VK_UP, pprwGlobal, 
						CURSOR_EVENT, pppdTemp[i], x, y, NULL, NULL, 0, 0);
				}
				break;
			case 2:			/* 一番近い下方向の入力 */
				if(pppdTemp[i]->wID != nID){
					PNLSearchInputPosSub(VK_DOWN, pprwGlobal, 
						CURSOR_EVENT, pppdTemp[i], x, y, NULL, NULL, 0, 0);
				}
				break;
			case 3:			/* 一番近い左方向の入力 */
				if(pppdTemp[i]->wID != nID){
					PNLSearchInputPosSub(VK_LEFT, pprwGlobal, 
						CURSOR_EVENT, pppdTemp[i], x, y, NULL, NULL, 0, 0);
				}
				break;
			case 4:			/* 一番近い右方向の入力 */
				if(pppdTemp[i]->wID != nID){
					PNLSearchInputPosSub(VK_RIGHT, pprwGlobal, 
						CURSOR_EVENT, pppdTemp[i], x, y, NULL, NULL, 0, 0);
				}
				break;
			}
		}
	} else {
		return -1;
	}
	if ( pprwGlobal->getcursordistance() != 0x7fffffff )
	{
		if(pprwGlobal->getoninput()==1 && pprwGlobal->getcursor()){		/* 入力を止める */
			pprwGlobal->getcursor()->nInput = 0;       //  1:入力中(ラン)
			PNLStringEnter(pprwGlobal, CANCEL_EVENT1);
			if(pprwGlobal->getcursor() && pprwGlobal->getcursor()->nInput)	/* 入力エラー */
				return -1;
		}
		ppdOrg = pprwGlobal->getcursorsearch();
		prectFrame = pprwGlobal->getrectcursorsearchpointer();
		pprwGlobal->setclipframe(prectFrame);				/* NSV5:フレーム内で処理がおかしい件対策 */
		ppdTable = pprwGlobal->getcursorsearchtable();
		wCellX = pprwGlobal->getcursorsearchcellx();
		wCellY = pprwGlobal->getcursorsearchcelly();
		//	新しい部品を選択
		PNLEvent(pprwGlobal->getwnd(),ppdOrg, pprwGlobal, 
				CURSOR_EVENT, &ptMouse, 0, prectFrame, 
				ppdTable, wCellX, wCellY,3);
		// todo 1. APT14-015  表内の場合は絶対座標に補正
		if( pprwGlobal->gettable() != NULL)
		{
			prectFrame->Xmin -= (pprwGlobal->gettable())->rBounds.Xmin;
			prectFrame->Ymin -= (pprwGlobal->gettable())->rBounds.Ymin;
		}
		pprwGlobal->setclipframe(NULL);						/* NSV5:フレーム内で処理がおかしい件対策 */
		return 0;
	} else {
		// [Ver5.0ﾌｫｰｶｽ改善]フォーカス移動オプション対応/
		if(pprwGlobal->getpfgpage()->nInputMode){	// ｵｰﾄﾘﾋﾟｰﾄ
			switch(nType) {
			case 5:				// 昇順
				// 先頭入力位置へ
				return PNLSearchInputPos(pprwGlobal,0);
			case 6:				// 降順
				// 最後入力位置へ
				return PNLSearchInputPos(pprwGlobal,7);
			default:
				break;
			}
		}
		return -1;
	}
}


/**
 * 画面切換直後フォーカスを当てる処理 \n
 *
 * @param PPANEL_RUN_GLOBAL prpgGlobal \n
 *			I: ランGlobal構造体のポインタ \n
 * @param PPANEL_RUN_WINDOW pprwGlobal \n
 * 			I: ウィンドウ毎Global構造体のポインタ \n
 * @param WORD wID \n
 *			I : フォーカスをセットする部品ID \n
 *
 * @return int  1 : フォーカスをセットした \n
 *			    0 : フォーカスをセットしていない \n
 *				-1: 異常発生 \n
 * @see PNLReadReceive() \n
 *
 * @todo 1. 2006.05.24 [APT05-048] フォーカスセットは通信1サイクル待った後に行う
 *
 */
int PNLSetFirstFocus( PPANEL_RUN_GLOBAL pprgGlobal, PPANEL_RUN_WINDOW pprwGlobal, WORD wID )
{
	int					nResult				= 0;	
	BOOL				bMonitorDoneFlags	= FALSE;	// TRUE:モニタ完了を待つ必要あり,FALSE:なし
	WORD				wType				= 0;
	WORD				wTemp				= 0;
	PANEL_USER_DLL 		pudData;

	if( !pprgGlobal || !pprwGlobal ){
		return -1;
	}
	
	memset(&pudData,0,sizeof(pudData));
	pudData.setprwGlobal( pprgGlobal->getrunwindow() );
	pudData.setprgGlobal( pprgGlobal );
	pudData.setpppdPage( pprgGlobal->getrunwindow()->getpdpage() );

	// ﾌｫｰｶｽを移す部品の入力方法をﾁｪｯｸ
	if( PNLCheckFocusParts( pprwGlobal, pprgGlobal->getrunwindow()->getpdpage(), wID, &wType, &wTemp ) ){
		// 数値部品でﾃﾝﾎﾟﾗﾘ入力無しの場合,通信1ｻｲｸﾙ待たない
		if( wType == 0 && wTemp == 0x0000 ){
			;
		// 文字列部品,または数値部品でﾃﾝﾎﾟﾗﾘ入力有りの場合,通信1ｻｲｸﾙ待つ
		}else{
			bMonitorDoneFlags = TRUE;
		}
	}
	// 通信1ｻｲｸﾙ待つ必要があれば,待った後にﾌｫｰｶｽをｾｯﾄ
	if( bMonitorDoneFlags ){
		if( pprgGlobal->getMonitorDone() && Chk1CycleFlags() ){
			IPSSSetFocus( ( void* )&pudData,wID );		// 部品ＩＤにフォーカスセット
			nResult = 1;
		}
	}else{
		IPSSSetFocus((void *)&pudData,wID);		// 部品ＩＤにフォーカスセット
		nResult = 1;
	}

	return nResult;

}
