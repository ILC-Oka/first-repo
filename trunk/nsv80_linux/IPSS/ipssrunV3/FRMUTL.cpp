// ============================================================================
// @(h) FRMUTL.cpp

//	
//	フレーム内カーソル処理
//	

#include "IPSSCommonInclude.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

extern COMMON_DATA 		*wincmn;			// OS-9専用共通データモジュール

// MODULE   : PNLChangeWaitFramePage
// ABSTRACT : 指定のフレームにページ切替待ちがあれば切り替えを実施
// FUNCTION : none
// NOTE     : 
// RETURN   : 1:入力中  0:入力中でない
// CREATE   : 98-10-23    普家浩文
// UPDATE   : none
void WINAPI PNLChangeWaitFramePage(PPANEL_RUN_WINDOW pprwGlobal, PPANEL_DATA ppdOrg, 
														int *pnChangedCount)
{
	PPANEL_RUN_GLOBAL pprgGlobal;
    PPANEL_FRAME_RUN ppnlAct1;          			//  フレーム動画データ 
    PPANEL_FRAME_USER_RUN ppnlAct3;     			//  フレームUSER動画データ 
	PPANEL_DATA *pppdTemp;
	int i;
	int iMax;
	WORD wPage;	/* int wPage */					///[NSV6.261] ﾌﾚｰﾑﾍﾟｰｼﾞ取得関数のｴﾗｰｺｰﾄﾞが0xFFFF.
												///			  ﾌﾚｰﾑﾍﾟｰｼﾞ範囲外ﾁｪｯｸをWORD型で統一するため,WORD型に変更する 2005.10.03

	ASSERT(pprwGlobal != NULL);
	ASSERT(ppdOrg != NULL);

	pprgGlobal = pprwGlobal->getrunglobal();
	switch(ppdOrg->wType)
	{
		case ACT_FRAME:				//  フレーム動画 
			
			if ( PNLQueryFramePageInputAll(pprwGlobal, ppdOrg, 0) == 1 )
				return;										//	まだ待ち
			
			ppnlAct1 = ppdOrg->pnlContents.ppnlFrameRun;
			wPage = PNLGetFramePage(ppdOrg,pprwGlobal,0);
			if ( wPage >= ppnlAct1->wPageMax )
				return;										//	範囲外
			iMax = (int)ppnlAct1->pwActNumInPage[wPage];
			pppdTemp = ppnlAct1->ppppnldataCell[wPage];
			if ( pppdTemp == NULL )
				return;
			
			//	フレーム内部の部品チェック
			for ( i = 0 ; i < iMax ; i++ )
			{
				if ( pppdTemp[i] == NULL )
					continue;
				PNLChangeWaitFramePage(pprwGlobal, pppdTemp[i], 
														pnChangedCount);
			}
			if ( ppnlAct1->nWaitPage != 0 )
			{
				//	これはまたされているので切り替え
				
				//	入力をキャンセル
				PNLQueryFramePageInputAll(pprwGlobal, ppdOrg, 1);
				
				ppnlAct1->nWaitPage = 0;
				ppdOrg->nChanged = 1;
				(*pnChangedCount)++;
				
				//	フレーム内部品のオルタネート設定
				pprwGlobal->setonwaitframe(1);
				pprwGlobal->setframeorg(ppdOrg);
				PNLSetDataAllPage(pprwGlobal->getwnd(), pprwGlobal);
				pprwGlobal->setonwaitframe(0);
				pprwGlobal->setframeorg(NULL);
			}
			break;
		
		case ACT_FRAME_USER:		//  フレームUSER動画 
			
			if ( PNLQueryFramePageInputAll(pprwGlobal, ppdOrg, 0) == 1 )
				return;										//	まだ待ち
			
			ppnlAct3 = ppdOrg->pnlContents.ppnlFrameUserRun;
			wPage = PNLGetFramePage(ppdOrg,pprwGlobal,0);
			if ( wPage >= ppnlAct3->wPageMax )
				return;										//	範囲外
			iMax = (int)ppnlAct3->pwActNumInPage[wPage];
			pppdTemp = ppnlAct3->ppppnldataCell[wPage];
			if ( pppdTemp == NULL )
				return;
			
			//	フレーム内部の部品チェック
			for ( i = 0 ; i < iMax ; i++ )
			{
				if ( pppdTemp[i] == NULL )
					continue;
				PNLChangeWaitFramePage(pprwGlobal, pppdTemp[i], 
														pnChangedCount);
			}
			
			if ( ppnlAct3->nWaitPage != 0 )
			{
				//	これはまたされているので切り替え
				
				//	入力をキャンセル
				PNLQueryFramePageInputAll(pprwGlobal, ppdOrg, 1);
				
				ppnlAct3->nWaitPage = 0;
				ppdOrg->nChanged = 1;
				(*pnChangedCount)++;
				
				//	フレーム内部品のオルタネート設定
				pprwGlobal->setonwaitframe(1);
				pprwGlobal->setframeorg(ppdOrg);
				PNLSetDataAllPage(pprwGlobal->getwnd(), pprwGlobal);
				pprwGlobal->setonwaitframe(0);
				pprwGlobal->setframeorg(NULL);
			}
			break;
		
		default:
			return;
	}
	return;
}



// MODULE   : PNLChangeWaitFramePageAll
// ABSTRACT : 指定のフレームにページ切替待ちがあれば切り替えを実施
// FUNCTION : none
// NOTE     : 
// RETURN   : 1:入力中  0:入力中でない
// CREATE   : 98-10-23    普家浩文
// UPDATE   : none
void WINAPI PNLChangeWaitFramePageAll(PPANEL_RUN_WINDOW pprwGlobal)
{
	PPANEL_DATA *pppdTemp;
	PPANEL_RUN_GLOBAL pprgGlobal;
	int i;
	int nChangedCount = 0;

	ASSERT(pprwGlobal != NULL);

	pprgGlobal = pprwGlobal->getrunglobal();
	
	pppdTemp = pprwGlobal->getpdpage();
	if ( pppdTemp == NULL )
		return;
	
	for ( i = 0 ; i < (int)pprwGlobal->getpfgpage()->nTotalAct ; i++ )
	{
		if ( pppdTemp[i] == NULL )
			break;
		PNLChangeWaitFramePage(pprwGlobal, pppdTemp[i], &nChangedCount);
	}
	
	if ( nChangedCount != 0 )
	{
		//	ページ切り替えがあったので表示更新
		PNLDispAllPage(pprwGlobal->getwnd(), pprwGlobal, DRAW_CHANGED, NULL);
	}
}



// MODULE   : PNLQueryFramePageInput
// ABSTRACT : 指定の部品にカーソルがあるか？
//			  ただし、カーソルモードであれば入力中でもキャンセルし
//            カーソルを消去する(消去はnMode==1のときのみ)
// FUNCTION : none
// NOTE     : 
// RETURN   : 2:カーソルモード入力中  1:入力中  0:入力中でない
// CREATE   : 98-10-23    普家浩文
// UPDATE   : none
int WINAPI PNLQueryFramePageInput(PPANEL_RUN_WINDOW pprwGlobal, 
											PPANEL_DATA ppdOrg, int nMode)
{
	PPANEL_RUN_GLOBAL pprgGlobal;
    PPANEL_FRAME_RUN ppnlAct1;          			//  フレーム動画データ 
    PPANEL_TABLE_RUN ppnlAct2;              		//  表動画データ 
    PPANEL_FRAME_USER_RUN ppnlAct3;     			//  フレームUSER動画データ 
    PPANEL_TABLE_USER_RUN ppnlAct4;     			//  表USER動画データ 
	PPANEL_DATA *pppdTemp;
	int i;
	int iMax;
	WORD wPage;	/* int wPage */					///[NSV6.261] ﾌﾚｰﾑﾍﾟｰｼﾞ取得関数のｴﾗｰｺｰﾄﾞが0xFFFF.
												///			  ﾌﾚｰﾑﾍﾟｰｼﾞ範囲外ﾁｪｯｸをWORD型で統一するため,WORD型に変更する 2005.10.03
	int iRet;

	ASSERT(pprwGlobal != NULL);
	ASSERT(ppdOrg != NULL);

	pprgGlobal = pprwGlobal->getrunglobal();
	switch(ppdOrg->wType)
	{
		case ACT_TABLE:				//  表動画 
			ppnlAct2 = ppdOrg->pnlContents.ppnlTableRun;
			
			//	表内部の部品検索
			iMax = (int)ppnlAct2->nXCell * (int)ppnlAct2->nYCell;
			pppdTemp = ppnlAct2->pppnldataCell;
			if ( pppdTemp == NULL )
				return(0);
			
			//	再帰呼出をする
			for ( i = 0 ; i < iMax ; i++ )
			{
				if ( pppdTemp[i] == NULL )
					break;
				iRet = PNLQueryFramePageInput(pprwGlobal, pppdTemp[i], nMode);
				if ( iRet != 0 )
					return(iRet);
			}
			break;
		case ACT_FRAME:				//  フレーム動画 
			ppnlAct1 = ppdOrg->pnlContents.ppnlFrameRun;
			wPage = PNLGetFramePage(ppdOrg,pprwGlobal,0);
			if ( wPage >= ppnlAct1->wPageMax )
				return(0);									//	範囲外
			iMax = (int)ppnlAct1->pwActNumInPage[wPage];
			pppdTemp = ppnlAct1->ppppnldataCell[wPage];
			if ( pppdTemp == NULL )
				return(0);
			
			//	フレーム内部の部品チェック
			for ( i = 0 ; i < iMax ; i++ )
			{
				if ( pppdTemp[i] == NULL )
					continue;
				iRet = PNLQueryFramePageInput(pprwGlobal, pppdTemp[i], nMode);
				if ( iRet != 0 )
					return(iRet);
			}
			
			break;
		case ACT_TABLE_USER:		//  表USER動画 
			ppnlAct4 = ppdOrg->pnlContents.ppnlTableUserRun;
			
			//	表内部の部品検索
			iMax = (int)ppnlAct4->nXCell * (int)ppnlAct4->nYCell;
			pppdTemp = ppnlAct4->pppnldataCell;
			if ( pppdTemp == NULL )
				return(0);
			
			//	再帰呼出をする
			for ( i = 0 ; i < iMax ; i++ )
			{
				if ( pppdTemp[i] == NULL )
					break;
				iRet = PNLQueryFramePageInput(pprwGlobal, pppdTemp[i], nMode);
				if ( iRet != 0 )
					return(iRet);
			}
			break;
		case ACT_FRAME_USER:		//  フレームUSER動画 
			ppnlAct3 = ppdOrg->pnlContents.ppnlFrameUserRun;
			wPage = PNLGetFramePage(ppdOrg,pprwGlobal,0);
			if ( wPage >= ppnlAct3->wPageMax )
				return(0);									//	範囲外
			iMax = (int)ppnlAct3->pwActNumInPage[wPage];
			pppdTemp = ppnlAct3->ppppnldataCell[wPage];
			if ( pppdTemp == NULL )
				return(0);
			
			//	フレーム内部の部品チェック
			for ( i = 0 ; i < iMax ; i++ )
			{
				if ( pppdTemp[i] == NULL )
					continue;
				iRet = PNLQueryFramePageInput(pprwGlobal, pppdTemp[i], nMode);
				if ( iRet != 0 )
					return(iRet);
			}
			break;
		case ACT_RECT:		// 矩形
		case ACT_OVAL:		// 円
		case ACT_LINE:		// 直線
		case ACT_POLY:		// 多角形
		case ACT_PIE:		// 扇形
		case ACT_ARC:		// 円弧
		case ACT_LINES:		// 連続直線
			break;
		case ACT_GROUP:		// Group
			break;
		default:
			if ( ppdOrg->nCursor == 1 )
			{
				//	これが入力中
				if ( pprwGlobal->getonevent() == 1 ){
					return(1);		//	ダイアログ表示
				}
#ifdef _LINUX
				if(wincmn->getChild_Dataaddr(TKEY_WIN_NO)->child_hwnd ||
					wincmn->getChild_Dataaddr(POP_MENU_NO)->child_hwnd ||
					wincmn->getChild_Dataaddr(SYS_DLG_NO)->child_hwnd){
					return(1);		//	ダイアログ表示
				}
#endif
				//	カーソルモード入力中なのでキャンセル
				if ( nMode == 1 )
				{
					pprwGlobal->getcursor()->nInput = 0;       //  1:入力中(ラン)
					PNLStringEnter(pprwGlobal, CANCEL_EVENT);
				}
				return(2);
			} else {		// 00.12.1 K.Konomi 条件追加
				/// 2008/10/01 NSV810　ＣＢ１２５不具合を修正するには、これを取る必要がある
				/// フレーム外で表示されるＭＳＧＢＯＸなどは、ここではじく必要が
				/// ないと思われるので、今後市場で指摘された場合、はずす
				if ( pprwGlobal->getonevent() == 1 ){
					return(1);		//	ダイアログ表示中
				}
			}
			return(0);
			break;
	}
	return(0);
}



// MODULE   : PNLQueryFramePageInputAll
// ABSTRACT : 指定のフレームの現在ページに入力中の数値・文字があるか？
//			  ただし、カーソルモードであれば入力中でもキャンセルし
//            カーソルを消去する(消去はnMode==1のときのみ)
// FUNCTION : none
// NOTE     : 
// RETURN   : 1:入力中  0:入力中でない
// CREATE   : 98-10-23    普家浩文
// UPDATE   : none
int WINAPI PNLQueryFramePageInputAll(PPANEL_RUN_WINDOW pprwGlobal, 
											PPANEL_DATA ppdOrg, int nMode)
{
	PPANEL_DATA *pppdTemp;
	PPANEL_RUN_GLOBAL pprgGlobal;
    PPANEL_FRAME_RUN ppnlAct1;         			//  フレーム動画データ 
    PPANEL_FRAME_USER_RUN ppnlAct2;          	//  USERフレーム動画データ 
	int i;
	int iMax;
	WORD wPage;	/* int wPage */					///[NSV6.261] ﾌﾚｰﾑﾍﾟｰｼﾞ取得関数のｴﾗｰｺｰﾄﾞが0xFFFF.
												///			  ﾌﾚｰﾑﾍﾟｰｼﾞ範囲外ﾁｪｯｸをWORD型で統一するため,WORD型に変更する 2005.10.03
	WORD wPageMax; /* int wPageMax; */

	ASSERT(pprwGlobal != NULL);

	pprgGlobal = pprwGlobal->getrunglobal();
	if ( pprwGlobal->getoninput() == 0 && pprwGlobal->getonevent() == 0 )
		return(0);

	ASSERT(ppdOrg != NULL);
	
	wPage = 0;
	if ( ppdOrg->wType == ACT_FRAME )
	{
		ppnlAct1 = ppdOrg->pnlContents.ppnlFrameRun;
		wPageMax = ppnlAct1->wPageMax;
	}
	else if ( ppdOrg->wType == ACT_FRAME_USER )
	{
		ppnlAct2 = ppdOrg->pnlContents.ppnlFrameUserRun;
		wPageMax = ppnlAct2->wPageMax;
	}
	else
		return(0);								//	フレームでない
	//	表示ページ番号
	wPage = PNLGetFramePage(ppdOrg,pprwGlobal,0);
	if ( wPage >= wPageMax )
		return(0);									//	範囲外
	if ( ppdOrg->wType == ACT_FRAME )
	{
		iMax = (int)ppnlAct1->pwActNumInPage[wPage];
		pppdTemp = ppnlAct1->ppppnldataCell[wPage];
	}
	else
	{
		iMax = (int)ppnlAct2->pwActNumInPage[wPage];
		pppdTemp = ppnlAct2->ppppnldataCell[wPage];
	}
	if ( pppdTemp == NULL )
		return(0);
	
	//	フレーム内部の部品チェック
	for ( i = 0 ; i < iMax ; i++ )
	{
		if ( pppdTemp[i] == NULL )
			break;
		if ( PNLQueryFramePageInput(pprwGlobal, pppdTemp[i], nMode) != 0 )
			return(1);
	}
	return(0);
}



// MODULE   : PNLGetFramePage
// ABSTRACT : フレームページを取得
//			  待ちがある場合は、古ページ値を返す
// FUNCTION : none
// NOTE     : 
// RETURN   : 
// CREATE   : 98-10-22    普家浩文
// UPDATE   : NSV6.261	  戻り値をWORD型に変更
WORD WINAPI PNLGetFramePage(PPANEL_DATA ppdOrg, PPANEL_RUN_WINDOW pprwGlobal, short nUpdate)
{
    PPANEL_FRAME_RUN ppnlAct1;         			//  フレーム動画データ 
    PPANEL_FRAME_USER_RUN ppnlAct2;          	//  USERフレーム動画データ 
	WORD wPage;
	int iRet;
	PPANEL_RUN_GLOBAL pprgGlobal;				// 2004-04-27	追加
	short sRet = 0;

	ASSERT(ppdOrg != NULL);

	pprgGlobal = pprwGlobal->getrunglobal();	// 2004-04-27	追加

	wPage = 0;
	if ( ppdOrg->wType == ACT_FRAME )
	{
		ppnlAct1 = ppdOrg->pnlContents.ppnlFrameRun;
		if ( ppnlAct1->nWaitPage != 0 ){
			///[NSV6.261] ﾌﾚｰﾑﾍﾟｰｼﾞ番号の取得に失敗している場合は｢0xFFFF｣が入っているので,そのまま返す 2005.10.03
			wPage = ( ppnlAct1->nWaitPage == 0xFFFF ) ? wPage : ppnlAct1->nWaitPage - 1;
		}
		else{
			if( ppnlAct1->addressPage.nType == TYPE_NON && ppnlAct1->wPageMax == 1 ){
				//ページ数が１のときはページ切換アドレスが存在しない場合、0を返す（正常な処理)[NSV820]
				return(0);	
			}
			
			iRet = PNLIsNumrData(&ppnlAct1->numrPage, &wPage);
// 2004-04-27	$SWのBCD／バイナリ対応
			sRet = PNLCnvIndirectBcdBin(pprgGlobal, TYPE_PAGENO, CNVTYPE_BCD2BIN, &wPage);
			if(sRet == 0){
				return (0xFFFF);
			}

		}
	}
	else
	{
		ppnlAct2 = ppdOrg->pnlContents.ppnlFrameUserRun;
		if ( ppnlAct2->nWaitPage != 0 ){
			wPage = ppnlAct2->nWaitPage - 1;
			///[NSV6.261] ﾌﾚｰﾑﾍﾟｰｼﾞ番号の取得に失敗している場合は｢0xFFFF｣が入っているので,そのまま返す 2005.10.03
			wPage = ( ppnlAct1->nWaitPage == 0xFFFF ) ? wPage : ppnlAct2->nWaitPage - 1;
		}else{
			PNLIsNumrData(&ppnlAct2->numrPage, &wPage);

// 2004-04-27	$SWのBCD／バイナリ対応
			sRet = PNLCnvIndirectBcdBin(pprgGlobal, TYPE_PAGENO, CNVTYPE_BCD2BIN, &wPage);
			if(sRet == 0){
				return (0xFFFF);
			}

		}
	}
	if( iRet == -1 ){
		return (0xFFFF);
	}
	return(wPage);
}
