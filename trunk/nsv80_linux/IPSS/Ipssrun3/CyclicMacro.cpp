// ============================================================================
// @(h) CyclicMacro.cpp
/*
//	
//	定期マクロ発行処理関数群
//
*/	

#include "IPSSCommonInclude.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

//////////////////////////////////////////////////////////////////////////////
/**
* PNLIsCyclicMacro\n
* 画面上の部品に対して定期マクロ発行する部品がある問い掛ける。
*
* @param	PPANEL_DATA ppdOrg				I : 部品データ
* @param	PPANEL_RUN_GLOBAL pprgGlobal	I : RUN共通情報
* @param	int	nWinId						I : 対象ウィンドウ番号
* @param	int *pnExecCount				O : 定期マクロ発行部品数をプラスして返す
* @param	int nMode						I : 0=ｶｳﾝﾄ/1=登録/2=ﾘｾｯﾄ要求
*
* @return	short	  0  : なし/1  : あり
*
* @see IPSSDoCyclicMacroStart
* @note NSV60で新規作成(個数は、pprgGlobal->nDoCyclicWaitCountにｾｯﾄされる)
*/
int WINAPI PNLIsCyclicMacro( PPANEL_DATA ppdOrg, PPANEL_RUN_GLOBAL pprgGlobal,	
							 int nWinId, int *pnExecCount, int nMode)
{
	PPANEL_RUN_WINDOW pprwGlobal;
	PANEL_USER_DLL pudData;
	long lRet;
	BOOL bRet;
    PANEL_CONTENTS pnlContents;                 //  動画毎の実データポインタ 
    PPANEL_FRAME_RUN ppnlFrameRun;              //  フレーム動画データ 
	PPANEL_DATA *pppdTemp;
	int i;
	int iMax;
	WORD wPage;	/* int wPage */					///[NSV6.261] ﾌﾚｰﾑﾍﾟｰｼﾞ取得関数のｴﾗｰｺｰﾄﾞが0xFFFF.
												///			  ﾌﾚｰﾑﾍﾟｰｼﾞ範囲外ﾁｪｯｸをWORD型で統一するため,WORD型に変更する 2005.10.03
	WORD wPageMax; /* int wPageMax */
	int nRet=0;
	
#ifdef _LINUX
	pprwGlobal = pprgGlobal->getchildrunwindow(nWinId);
	pudData.setprwGlobal(pprwGlobal);
	pudData.setprgGlobal(pprgGlobal);
	pudData.setpdData(ppdOrg);
	pudData.setpppdPage(pprwGlobal->getpdpage());
#else
	pprwGlobal = pprgGlobal->pprwGlobalTb[nWinId];
	pudData.pprwGlobal = pprwGlobal;
	pudData.pprgGlobal = pprgGlobal;
	pudData.ppdData = ppdOrg;
	pudData.pppdPage = pprwGlobal->pppdPage;
#endif
	//	各部品毎にデータセット
    pnlContents = ppdOrg->pnlContents;          //  動画毎の実データポインタ 
	switch(ppdOrg->wType){
	case ACT_TABLE:				//  表動画 
	case ACT_USER:				//  ユーザ定義動画 
	case ACT_TABLE_USER:		//  表USER動画 
		break;
	case ACT_FRAME:				//  フレーム動画 
		ppnlFrameRun = pnlContents.ppnlFrameRun;
#ifdef _LINUX
		if( pprgGlobal->gettestmode() ){	  	// TEST RUN
#else
		if( pprgGlobal->nTestMode ){			// TEST RUN
#endif
			/// TEST RUNは、全ﾌﾚｰﾑをﾓﾆﾀ登録しているので全ﾌﾚｰﾑ中
			/// に登録されている定期ﾏｸﾛを登録する
			wPage=PNLGetFramePage(ppdOrg,pprwGlobal,1);
			wPage = 0;
			wPageMax = ppnlFrameRun->wPageMax;
		}else{
			wPage = PNLGetFramePage(ppdOrg,pprwGlobal,0);
			if ( wPage < 0 || wPage >= ppnlFrameRun->wPageMax ){
				//	範囲外
				break;
			}
			wPageMax = wPage+1;
		}
		//	フレーム内部の部品
		for ( ; wPage < wPageMax ; wPage++ ){
			iMax = (int)ppnlFrameRun->pwActNumInPage[wPage];
			pppdTemp = ppnlFrameRun->ppppnldataCell[wPage];
			if ( pppdTemp == NULL ){	//♪
				break;
			}
			//	再帰呼出をする
//printf("PNLIsCyclicMacro ACT_FRAME wPage=%d,iMax=%d,nMode=%d\n",wPage,iMax,nMode);
			if( nMode == 2 ) {nMode |= 0x80; }			// ﾌﾚｰﾑ切替要求時1ｼｮｯﾄを未実施にする
			for ( i = 0 ; i < iMax ; i++ ){
				if ( pppdTemp[i] == NULL )
					break;
				if( PNLIsCyclicMacro(pppdTemp[i], pprgGlobal, nWinId, pnExecCount, nMode) ) {
					nRet=1;
				}
			}
		}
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
		break;
	default:
		i = ppdOrg->ulSizeOfData;	// ここにDLL index no.がセットされている
#ifdef _LINUX
		if( pprgGlobal->getpartsdllinfoaddr(i)->procIppiOnCommand != NULL ){
#else
		if( pprgGlobal->pppdiDll[i].procIppiOnCommand != NULL ){
#endif
				lRet = 0;
				/// 部品に定期マクロあるかどうか問いかける
#ifdef _LINUX
				bRet = pprgGlobal->getpartsdllinfoaddr(i)->procIppiOnCommand(
											&pudData, IPPI_COMMAND_IS_CYCLIC, &nMode, &lRet);
#else
				bRet = pprgGlobal->pppdiDll[i].procIppiOnCommand (
											&pudData, IPPI_COMMAND_IS_CYCLIC, &nMode, &lRet);
#endif
//printf("PNLIsCyclicMacro procIppiOnCommand(id:%d) bret=%d,lRet=%d\n",ppdOrg->wType,bRet,lRet);
				if( !bRet && (lRet>0) ) {
					/// 実行個数をインクリメントする
					(*pnExecCount)++;
					nRet = 1;
					if( nMode ) {				// 定期ﾏｸﾛ実行部品登録
						PCYCLIC_LIST pList=NULL;
#ifdef _LINUX
						pList=pprgGlobal->get_pDoCyclicWaitList();
						if(pList) {
							pList[pprgGlobal->get_nDoCyclicWaitCount()].nWinID=nWinId;
							pList[pprgGlobal->get_nDoCyclicWaitCount()].nCycleExecute=lRet;		// 実行種別ｾｯﾄ
							pList[pprgGlobal->get_nDoCyclicWaitCount()].ppdMacroData=ppdOrg;
							iMax = pprgGlobal->get_nDoCyclicWaitCount();
//printf("PNLIsCyclicMacro procIppiOnCommand pList[%d]=%p\n",pprgGlobal->get_nDoCyclicWaitCount(),ppdOrg);
							pprgGlobal->set_nDoCyclicWaitCount((++iMax));
						}
#else
						pList=pprgGlobal->pDoCyclicWaitList;
						if( pList ) {
							pList[pprgGlobal->nDoCyclicWaitCount].nWinID=nWinId;
							pList[pprgGlobal->nDoCyclicWaitCount].nCycleExecute=lRet;		// 実行種別ｾｯﾄ
							pList[pprgGlobal->nDoCyclicWaitCount].ppdMacroData=ppdOrg;
							pprgGlobal->nDoCyclicWaitCount++;
						}
#endif
						nRet = 1;
					}
				}
		}
		break;
	}
	return(nRet);
}


//////////////////////////////////////////////////////////////////////////////
/**
 * 定期マクロ発行初期化処理を行う関数です。\n
 * @param PPANEL_RUN_GLOBAL	pprgGlobal	I:RUN共通情報構造体
 * @param	int nType					I:0=画面切替/1=ﾌﾚｰﾑ切替
 * @return なし
 * @note 2004.04.23[NSV6]本ﾊﾞｰｼﾞｮﾝではﾃﾞﾊﾞｲｽﾗｲﾌﾞﾗﾘ部品のみ対象とする\n
 * @todo 
*/
void IPSSDoCyclicMacroStart( void *pHandle, int nType )
{
	int	i,j,nMax,nCnt;
	PPANEL_RUN_GLOBAL pprgGlobal=NULL;
	PPANEL_DATA 	*ppnlTemp=NULL;
	PAGE_FILE_HEAD	*ppfhPage=NULL;
	int nMode;
	
	if ( pHandle == NULL ) {
		return;
	}
	/// 定期マクロ発行用変数初期化
	/// 定期実行サイクル数=0
	/// 次回実行番号=0
#ifdef _LINUX
	pprgGlobal 	= ((PANEL_USER_DLL*)pHandle)->getprgGlobal();
	if ( pprgGlobal == NULL ) {
		return;
	}
	pprgGlobal->set_nDoCyclicMacroNum(0);
	pprgGlobal->set_nDoCyclicId(0);
	pprgGlobal->set_nDoCyclicWaitCount(0);
	if(pprgGlobal->get_pDoCyclicWaitList()) {
		free(pprgGlobal->get_pDoCyclicWaitList());
	}
	pprgGlobal->set_pDoCyclicWaitList(NULL);
	/// 定期マクロ発行する部品がいくつあるか確認
	/// ベース＋ポップアップウィンドウ数分ループ
	nCnt=0;
	for( i = 0; i < pprgGlobal->getmaxopen() ; i++ ){
		if ( pprgGlobal->getchildrunwindow(i) == NULL ){
			continue;
		}
		ppfhPage = pprgGlobal->getchildrunwindow(i)->getpfgpage();
		if( ppfhPage->nDeviceLib ) {
			ppnlTemp = pprgGlobal->getchildrunwindow(i)->getpdpage();
			nMax     = pprgGlobal->getchildrunwindow(i)->getpfgpage()->nTotalAct;
			///	ウィンドウ内の全部品に通知する
			for( j = 0; j < nMax; j++ ){
				if( ppnlTemp[j] == NULL ){
					break;
				}
				PNLIsCyclicMacro(ppnlTemp[j], pprgGlobal, i, &nCnt ,0 );
//printf("IPSSDoCyclicMacroStart nCnt=%d\n",nCnt);
			}
		}
	}
	/// 定期マクロ発行する部品を実行順に登録する
	if( nCnt > 0 ) {
		PCYCLIC_LIST pList;
		pList = (PCYCLIC_LIST)malloc( sizeof(CYCLIC_LIST)*nCnt);
		if( pList ) {
			nCnt=0;
			pprgGlobal->set_pDoCyclicWaitList(pList);
			nMode = 1;
			if( nType==1 && pprgGlobal->get_nCyclicReset() ) {
				nMode=2;
			}
//printf("IPSSDoCyclicMacroStart pList=%p\n",pprgGlobal->get_pDoCyclicWaitList());
			for( i = 0; i < pprgGlobal->getmaxopen() ; i++ ){
				if ( pprgGlobal->getchildrunwindow(i) == NULL ){
					continue;
				}
				ppfhPage = pprgGlobal->getchildrunwindow(i)->getpfgpage();
				if( ppfhPage->nDeviceLib ) {
					ppnlTemp = pprgGlobal->getchildrunwindow(i)->getpdpage();
					nMax     = pprgGlobal->getchildrunwindow(i)->getpfgpage()->nTotalAct;
					///	ウィンドウ内の全部品に通知する
					for( j = 0; j < nMax; j++ ){
						if( ppnlTemp[j] == NULL ){
							break;
						}
						PNLIsCyclicMacro(ppnlTemp[j], pprgGlobal, i, &nCnt ,nMode );
					}
				}
			}
		}
	}
	pprgGlobal->set_nCyclicReset(0);
#else
	pprgGlobal 	= ((PANEL_USER_DLL*)pHandle)->pprgGlobal;
	if ( pprgGlobal == NULL ) {
		return;
	}
	pprgGlobal->nDoCyclicMacroNum=0;
	pprgGlobal->nDoCyclicWaitCount=0;
	pprgGlobal->nDoCyclicId=0;
	if(pprgGlobal->pDoCyclicWaitList) {
		free(pprgGlobal->pDoCyclicWaitList);
	}
	pprgGlobal->pDoCyclicWaitList=NULL;
	/// 定期マクロ発行する部品がいくつあるか確認
	/// ベース＋ポップアップウィンドウ数分ループ
	nCnt=0;
	for( i = 0; i < pprgGlobal->nMaxOpen ; i++ ){
		if ( pprgGlobal->pprwGlobalTb[i] == NULL ){
			continue;
		}
		ppfhPage = pprgGlobal->pprwGlobalTb[i]->ppfhPage;
		if( ppfhPage->nDeviceLib ) {
			ppnlTemp = pprgGlobal->pprwGlobalTb[i]->pppdPage;
			nMax     = pprgGlobal->pprwGlobalTb[i]->ppfhPage->nTotalAct;
			///	ウィンドウ内の全部品に通知する
			for( j = 0; j < nMax; j++ ){
				if( ppnlTemp[j] == NULL ){
					break;
				}
				PNLIsCyclicMacro(ppnlTemp[j], pprgGlobal, i, &nCnt ,0 );
			}
		}
	}
	if( nCnt > 0 ) {
		PCYCLIC_LIST pList;
		pList = (PCYCLIC_LIST)malloc( sizeof(CYCLIC_LIST)*nCnt);
		if( pList ) {
			nCnt=0;
			pprgGlobal->pDoCyclicWaitList=pList;
			nMode = 1;
			if( nType==1 && pprgGlobal->nCyclicReset ) {
				nMode = 2;
			}
			for( i = 0; i < pprgGlobal->nMaxOpen ; i++ ){
				if ( pprgGlobal->pprwGlobalTb[i] == NULL ){
					continue;
				}
				ppfhPage = pprgGlobal->pprwGlobalTb[i]->ppfhPage;
				if( ppfhPage->nDeviceLib ) {
					ppnlTemp = pprgGlobal->pprwGlobalTb[i]->pppdPage;
					nMax     = pprgGlobal->pprwGlobalTb[i]->ppfhPage->nTotalAct;
					///	ウィンドウ内の全部品に通知する
					for( j = 0; j < nMax; j++ ){
						if( ppnlTemp[j] == NULL ){
							break;
						}
						PNLIsCyclicMacro(ppnlTemp[j], pprgGlobal, i, &nCnt ,nMode );
					}
				}
			}
		}
	}
	pprgGlobal->nCyclicReset = 0;
#endif

}

//////////////////////////////////////////////////////////////////////////////
/**
 * 定期マクロ発行終了処理を行う関数です。\n
 * @param PPANEL_RUN_GLOBAL	pprgGlobal	I:RUN共通情報構造体
 * @param	int nType					I:0=画面切替/1=ﾌﾚｰﾑ切替
 * @return なし
 * @note 2004.04.23[NSV6]本ﾊﾞｰｼﾞｮﾝではﾃﾞﾊﾞｲｽﾗｲﾌﾞﾗﾘ部品のみ対象とする
 * @todo 
*/
void IPSSDoCyclicMacroEnd( void *pHandle, int nType )
{
	PPANEL_RUN_GLOBAL pprgGlobal;
	if ( pHandle == NULL ) {
		return;
	}
#ifdef _LINUX
	pprgGlobal 	= ((PANEL_USER_DLL*)pHandle)->getprgGlobal();
	if ( pprgGlobal == NULL ) {
		return;
	}
	if(pprgGlobal->get_pDoCyclicWaitList()) {
//printf("IPSSDoCyclicMacroEnd free=%p,nMode=%d\n",pprgGlobal->get_pDoCyclicWaitList(),nMode);
		if( nType ) {
			pprgGlobal->set_nCyclicReset(1);
		}
		free(pprgGlobal->get_pDoCyclicWaitList());
	}
	pprgGlobal->set_nDoCyclicMacroNum(0);
	pprgGlobal->set_nDoCyclicId(0);
	pprgGlobal->set_nDoCyclicWaitCount(0);
	pprgGlobal->set_pDoCyclicWaitList(NULL);
#else
	pprgGlobal 	= ((PANEL_USER_DLL*)pHandle)->pprgGlobal;
	if ( pprgGlobal == NULL ) {
		return;
	}
	if( pprgGlobal->pDoCyclicWaitList ) {
		if( nType ) {
			pprgGlobal->nCyclicReset=1;
		}
		free(pprgGlobal->pDoCyclicWaitList);
	}
	pprgGlobal->nDoCyclicMacroNum=0;
	pprgGlobal->nDoCyclicWaitCount=0;
	pprgGlobal->nDoCyclicId=0;
	pprgGlobal->pDoCyclicWaitList=NULL;
#endif

}

//////////////////////////////////////////////////////////////////////////////
/**
 * 定期マクロ発行実行処理を行う関数です。\n
 * @param PPANEL_RUN_GLOBAL	pprgGlobal I:RUN共通情報構造体
 * @return TRUE:実行あり/FALSE:実行なし
 * @note 2004.04.23[NSV6]本ﾊﾞｰｼﾞｮﾝではﾃﾞﾊﾞｲｽﾗｲﾌﾞﾗﾘ部品のみ対象とする
 * @todo 1. 2004.06.17 [NSV6]1ｼｮｯﾄ実行方式追加
 * @todo 2. 2004.08.20 [NSV6]1ｼｮｯﾄ実行は、定期発行前にまとめて処理するように変更
*/
BOOL IPSSDoCyclicMacroExec( void *pHandle )
{
	PPANEL_RUN_GLOBAL pprgGlobal;
	PAGE_FILE_HEAD	*ppfhPage;
	PPANEL_RUN_WINDOW pprwGlobal;
	PCYCLIC_LIST pList=NULL;
	int Index,nWinId;
	PPANEL_DATA ppdOrg=NULL;
	PANEL_USER_DLL pudData;
	long lRet=0;
	BOOL bRet=FALSE;
	int nMonitorCycle;

	if ( pHandle == NULL ) {
		return(FALSE);
	}
#ifdef _LINUX
	pprgGlobal 	= ((PANEL_USER_DLL*)pHandle)->getprgGlobal();
	if ( pprgGlobal == NULL ) {
		return(FALSE);
	}
	/// 定期マクロ発行がある場合、指定周期になった場合順次実行
//printf("IPSSDoCyclicMacroExec Count=%d\n",pprgGlobal->get_nDoCyclicWaitCount());
	if( pprgGlobal->get_nDoCyclicWaitCount() > 0 ) {

		// 1ｼｮｯﾄﾏｸﾛを先に実行させる
		pList  = pprgGlobal->get_pDoCyclicWaitList();
		for(int i=0;i<pprgGlobal->get_nDoCyclicWaitCount();i++) {
			if( pList[i].nCycleExecute==2 ) {
				nWinId = pList[i].nWinID;	// WindowsID取得
				ppdOrg = pList[i].ppdMacroData;// 定期ﾏｸﾛ実行部品取得
				Index = ppdOrg->ulSizeOfData;		// DLL Index取得
	
				if( pprgGlobal->getpartsdllinfoaddr(Index)->procIppiOnCommand != NULL ){
					pprwGlobal = pprgGlobal->getchildrunwindow(nWinId);
					pudData.setprwGlobal(pprwGlobal);
					pudData.setprgGlobal(pprgGlobal);
					pudData.setpdData(ppdOrg);
					pudData.setpppdPage(pprwGlobal->getpdpage());
					lRet = 0;
					/// 部品にマクロ実行要求を発行する
					bRet = pprgGlobal->getpartsdllinfoaddr(Index)->procIppiOnCommand(
												&pudData, IPPI_COMMAND_DO_CYCLIC, NULL, &lRet);
						if( !bRet && (lRet>0) ) {
//printf("IPSSDoCyclicMacroExec(1ｼｮｯﾄ) procIppiOnCommand bRet=%d,lret=%d,nDoCyclicId=%d,MacroNum=%d\n",bRet,lRet,i+1,pprgGlobal->get_nDoCyclicWaitCount());
							bRet = TRUE;
						}
				}
			}
		}
		
		/// ベースのモニタ周期を取得する
		ppfhPage = pprgGlobal->getchildrunwindow(0)->getpfgpage();
		Index = pprgGlobal->get_nDoCyclicMacroNum();
		pprgGlobal->set_nDoCyclicMacroNum((++Index));
		if( ppfhPage->nMonitorCycle==1 ) {			// 周期=1の時は、毎ｻｲｸﾙで動作させる
			nMonitorCycle = ppfhPage->nMonitorCycle;
		} else {
			nMonitorCycle = ppfhPage->nMonitorCycle*pprgGlobal->get_nCyclicConst();
		}
//printf("IPSSDoCyclicMacroExec nMonCycle(%d)<=CyclicNum(%d)\n",ppfhPage->nMonitorCycle*pprgGlobal->get_nCyclicConst(),pprgGlobal->get_nDoCyclicMacroNum() );
		if( (!ppfhPage->nMonitorCycle && 
			(1 < pprgGlobal->get_nDoCyclicMacroNum())) ||
			(ppfhPage->nMonitorCycle && 
			(nMonitorCycle < pprgGlobal->get_nDoCyclicMacroNum())) ) {
			/// 指定周期に達したので実行マクロ番号の部品に対して実行要求発行する
			pList  = pprgGlobal->get_pDoCyclicWaitList();
			for(int i=0;i<pprgGlobal->get_nDoCyclicWaitCount();i++) {
				if( pList[i].nCycleExecute==1 ) {
					nWinId = pList[i].nWinID;	// WindowsID取得
					ppdOrg = pList[i].ppdMacroData;// 定期ﾏｸﾛ実行部品取得
					Index = ppdOrg->ulSizeOfData;		// DLL Index取得
		
					if( pprgGlobal->getpartsdllinfoaddr(Index)->procIppiOnCommand != NULL ){
						pprwGlobal = pprgGlobal->getchildrunwindow(nWinId);
						pudData.setprwGlobal(pprwGlobal);
						pudData.setprgGlobal(pprgGlobal);
						pudData.setpdData(ppdOrg);
						pudData.setpppdPage(pprwGlobal->getpdpage());
						lRet = 0;
						/// 部品にマクロ実行要求を発行する
						bRet = pprgGlobal->getpartsdllinfoaddr(Index)->procIppiOnCommand(
													&pudData, IPPI_COMMAND_DO_CYCLIC, NULL, &lRet);
//printf("IPSSDoCyclicMacroExec(周期) procIppiOnCommand bRet=%d,lret=%d\n",bRet,lRet);
						if( !bRet && (lRet>0) ) {
//printf("IPSSDoCyclicMacroExec(周期) procIppiOnCommand bRet=%d,lret=%d,nDoCyclicId=%d,MacroNum=%d\n",bRet,lRet,i+1,pprgGlobal->get_nDoCyclicWaitCount());
							bRet = TRUE;
						}
						pprgGlobal->set_nDoCyclicMacroNum(0);
					}
				}
			}
		}
	}
#else
	pprgGlobal 	= ((PANEL_USER_DLL*)pHandle)->pprgGlobal;
	if ( pprgGlobal == NULL ) {
		return(FALSE);
	}
	/// 定期マクロ発行がある場合、指定周期になった場合順次実行
	if( pprgGlobal->nDoCyclicWaitCount > 0 ) {
		// todo 1. 1ｼｮｯﾄﾏｸﾛを先に実行させる
		pList  = pprgGlobal->pDoCyclicWaitList;
		for(int i=0;i<pprgGlobal->nDoCyclicWaitCount;i++) {
			if( pList[i].nCycleExecute==2 ) {
				nWinId = pList[i].nWinID;	// WindowsID取得
				ppdOrg = pList[i].ppdMacroData;// 定期ﾏｸﾛ実行部品取得
				Index = ppdOrg->ulSizeOfData;		// DLL Index取得
	
				if( pprgGlobal->pppdiDll[Index].procIppiOnCommand != NULL ){
					pprwGlobal = pprgGlobal->pprwGlobalTb[nWinId];
					pudData.pprwGlobal = pprwGlobal;
					pudData.pprgGlobal = pprgGlobal;
					pudData.ppdData = ppdOrg;
					pudData.pppdPage = pprwGlobal->pppdPage;
					lRet = 0;
					/// 部品にマクロ実行要求を発行する
					lRet = 0;
					bRet = pprgGlobal->pppdiDll[Index].procIppiOnCommand (
												&pudData, IPPI_COMMAND_DO_CYCLIC, NULL, &lRet);
	
					if( !bRet && (lRet>0) ) {
						bRet = TRUE;
					}
				}
			}
		}

		/// ベースのモニタ周期を取得する
		ppfhPage = pprgGlobal->pprwGlobalTb[0]->ppfhPage;
		pprgGlobal->nDoCyclicMacroNum++;
		if( ppfhPage->nMonitorCycle==1 ) {			// 周期=1の時は、毎ｻｲｸﾙで動作させる
			nMonitorCycle = ppfhPage->nMonitorCycle;
		} else {
			nMonitorCycle = ppfhPage->nMonitorCycle*pprgGlobal->nCyclicConst;
		}
		if( (!ppfhPage->nMonitorCycle && 
			 (1 < pprgGlobal->nDoCyclicMacroNum)) ||
			(ppfhPage->nMonitorCycle && 
			 (nMonitorCycle < pprgGlobal->nDoCyclicMacroNum)) ) {
			/// 指定周期に達したので実行マクロ番号の部品に対して実行要求発行する
			pList  = pprgGlobal->pDoCyclicWaitList;
			for(int i=0;i<pprgGlobal->nDoCyclicWaitCount;i++) {
				if( pList[i].nCycleExecute==1 ) {
					nWinId = pList[i].nWinID;	// WindowsID取得
					ppdOrg = pList[i].ppdMacroData;// 定期ﾏｸﾛ実行部品取得
			        Index = ppdOrg->ulSizeOfData;		// DLL Index取得

					if( pprgGlobal->pppdiDll[Index].procIppiOnCommand != NULL ){
						pprwGlobal = pprgGlobal->pprwGlobalTb[nWinId];
						pudData.pprwGlobal = pprwGlobal;
						pudData.pprgGlobal = pprgGlobal;
						pudData.ppdData = ppdOrg;
						pudData.pppdPage = pprwGlobal->pppdPage;
						lRet = 0;
						/// 部品にマクロ実行要求を発行する
						lRet = 0;
						bRet = pprgGlobal->pppdiDll[Index].procIppiOnCommand (
													&pudData, IPPI_COMMAND_DO_CYCLIC, NULL, &lRet);
		
						if( !bRet && (lRet>0) ) {
							bRet = TRUE;
						}
						pprgGlobal->nDoCyclicMacroNum=0;
					}
				}
			}
		}
	}
#endif
	return (bRet);
}

