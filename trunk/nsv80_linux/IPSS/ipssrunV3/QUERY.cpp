// ============================================================================
// @(h) QUERY.cpp

//	
//	ユーザDLLから呼び出される関数
//	

#ifdef _OS9000

#include "IPSSCommonInclude.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

// MODULE   : PNLQueryProc
// ABSTRACT : ユーザDLLより部品情報問い合わせ
// FUNCTION : none
// NOTE     : 
// RETURN   : 1:一致
//	          0:不一致
// CREATE   : 98-10-14    普家浩文
// UPDATE   : none
int WINAPI PNLSearchID(PPANEL_DATA ppdOrg, WORD wType, WORD wNum)
{
    PANEL_CONTENTS pnlContents;                 //  動画毎の実データポインタ 
    PPANEL_TABLE_RUN ppnlTableRun;              //  表動画データ 
    PPANEL_FRAME_RUN ppnlFrameRun;              //  フレーム動画データ 
    PPANEL_TABLE_USER_RUN ppnlTableUserRun;     //  表USER動画データ 
    PPANEL_FRAME_USER_RUN ppnlFrameUserRun;     //  フレームUSER動画データ 
	PPANEL_DATA *pppdTemp;
	int i;
	int iMax;
	int wPage;

	ASSERT(ppdOrg != NULL);

	if ( wNum == ppdOrg->wID )
	{
		if ( wType == 0xffff || ppdOrg->wType == wType )
			return(1);							//	bingo
	}

    pnlContents = ppdOrg->pnlContents;          //  動画毎の実データポインタ 
	switch(ppdOrg->wType)
	{
		case ACT_TABLE:				//  表動画 
			ppnlTableRun = pnlContents.ppnlTableRun;
			
			//	表内部の部品表示
			iMax = (int)ppnlTableRun->nXCell * 
										(int)ppnlTableRun->nYCell;
			pppdTemp = ppnlTableRun->pppnldataCell;
			
			//	再帰呼出をする
			for ( i = 0 ; i < iMax ; i++ )
			{
				if ( pppdTemp[i] == NULL )
					break;
				if ( PNLSearchID(pppdTemp[i], wType, wNum) == 1 )
					return(1);
			}
			
			break;
		case ACT_FRAME:				//  フレーム動画 
			ppnlFrameRun = pnlContents.ppnlFrameRun;
			
			//	表示ページ番号に関係なくおこなう
			if ( ppnlFrameRun->ppppnldataCell == NULL )
				return(0);
			for ( wPage  = 0 ; wPage < ppnlFrameRun->wPageMax ; wPage++ )
			{
				//	フレーム内部の部品
			    iMax = (int)ppnlFrameRun->pwActNumInPage[wPage];
				pppdTemp = ppnlFrameRun->ppppnldataCell[wPage];
				if ( pppdTemp == NULL )
					continue;
				
				//	再帰呼出をする
				for ( i = 0 ; i < iMax ; i++ )
				{
					if ( pppdTemp[i] == NULL )
						break;
					if ( PNLSearchID(pppdTemp[i], wType, wNum) == 1 )
						return(1);
				}
			}
			
			break;
		case ACT_TABLE_USER:		//  表USER動画 
			ppnlTableUserRun = pnlContents.ppnlTableUserRun;
			
			//	表内部の部品表示
			iMax = (int)ppnlTableUserRun->nXCell * 
										(int)ppnlTableUserRun->nYCell;
			pppdTemp = ppnlTableUserRun->pppnldataCell;
			
			//	再帰呼出をする
			for ( i = 0 ; i < iMax ; i++ )
			{
				if ( pppdTemp[i] == NULL )
					break;
				if ( PNLSearchID(pppdTemp[i], wType, wNum) == 1 )
					return(1);
			}
			break;
			
		case ACT_FRAME_USER:		//  フレームUSER動画 
			ppnlFrameUserRun = pnlContents.ppnlFrameUserRun;
			
			if ( ppnlFrameUserRun->ppppnldataCell == NULL )
				return(0);
			for ( wPage  = 0 ; wPage < ppnlFrameUserRun->wPageMax ; wPage++ )
			{
				//	フレーム内部の部品
			    iMax = (int)ppnlFrameUserRun->pwActNumInPage[wPage];
				pppdTemp = ppnlFrameUserRun->ppppnldataCell[wPage];
				if ( pppdTemp == NULL )
					continue;
				
				//	再帰呼出をする
				for ( i = 0 ; i < iMax ; i++ )
				{
					if ( pppdTemp[i] == NULL )
						break;
					if ( PNLSearchID(pppdTemp[i], wType, wNum) == 1 )
						return(1);
				}
			}
			break;
	}
	return(0);
}

// MODULE   : PNLQueryProc
// ABSTRACT : ユーザDLLより部品情報問い合わせ
// FUNCTION : none
// NOTE     : 
// RETURN   : NULL  :なし成功
//	          非NULL:部品情報へのアドレス
// CREATE   : 98-10-14    普家浩文
// UPDATE   : none

extern PPANEL_RUN_GLOBAL pprgGlobalData;	//	アプリケーション共通外部変数

void *PNLQueryProc(WORD *wType, WORD *wNum)
{
	PPANEL_RUN_GLOBAL pprgGlobal;
	PPANEL_RUN_WINDOW pprwGlobal;
	PPANEL_DATA *pppdTemp;
	int i;
	
	pprgGlobal = pprgGlobalData;	//	アプリケーション共通外部変数
	pprwGlobal = pprgGlobal->getrunwindow();
	
	if ( pprgGlobal->getprojectdata() == NULL )
		return(NULL);
	
	//	pprwGlobalDmyは初期画面時、ユーザ関数InitからPostQueryFuncが
	//	コールできない件に対応するため作成
	if ( pprwGlobal == NULL )
	{
		pprwGlobal = pprgGlobal->getdummyrunwindow();
		if ( pprwGlobal == NULL )
			return(NULL);
	}
	
	pppdTemp = pprwGlobal->getpdpage();
	if ( pppdTemp == NULL )
		return(NULL);
	
	for ( i = 0 ; i < (int)pprwGlobal->getpfgpage()->nTotalAct ; i++ )
	{
		if ( pppdTemp[i] == NULL )
			break;
		if ( PNLSearchID(pppdTemp[i], *wType, *wNum) == 1 )
			return(pppdTemp[i]);
	}
	
	return(NULL);
}

#endif//_OS9000
