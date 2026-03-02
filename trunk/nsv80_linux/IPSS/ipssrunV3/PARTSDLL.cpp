// ============================================================================
// @(h) PARTSDLL.cpp

//	
//	部品ＤＬＬ初期化・終了
//	
#include "IPSSCommonInclude.h"
#include "RCDLLH.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

#ifdef _UNICODE
typedef struct _PANEL_PARTSDLL_INFO2{
	IPPINEWPARTSPROC procIppiNewParts;
	IPPIDELETEPARTSPROC procIppiDeleteParts;
	IPPIONCOMMANDPROC procIppiOnCommand;
	IPPIONREFRESHPROC procIppiOnRefresh;
	IPPIONEVENTPROC procIppiOnEvent;
}PANEL_PARTSDLL_INFO2, *PPANEL_PARTSDLL_INFO2;
#endif /* _UNICODE*/

/**
 * 部品のDLLの読出しを行う関数です。\n
 * 但し、NS本体ランでは、部品の関数名をそれぞれ定義する。\n
 *
 * @param PPANEL_RUN_GLOBAL pprgGlobal \n
 *         I: RUN専用Global構造体のポインター  \n
 * @param int nPlace \n
 *         I: 呼び出し場所（0固定：NS未使用）  \n
 *
 * @return int NO_ERROR			:正常終了\n
 *             SMEM_ERR_NO_MEM	:メモリ確保失敗 \n
 *
 * @see FrameWndProc()
 *
 */
int WINAPI PNLLoadPartsDll( PPANEL_RUN_GLOBAL pprgGlobal, int nPlace )
{

#define	NUM_PARTS	26
	static PANEL_PARTSDLL_INFO2	PartsInfo2[NUM_PARTS] = {
/*01*/{  PB_IPPINewParts,  PB_IPPIDeleteParts,  PB_IPPIOnCommand,  PB_IPPIOnRefresh,  PB_IPPIOnEvent },	// ON/OFFボタン
/*02*/{  PBW_IPPINewParts, PBW_IPPIDeleteParts, PBW_IPPIOnCommand, PBW_IPPIOnRefresh, PBW_IPPIOnEvent },	// WORDボタン
/*03*/{  PBC_IPPINewParts, PBC_IPPIDeleteParts, PBC_IPPIOnCommand, PBC_IPPIOnRefresh, PBC_IPPIOnEvent },	// コマンドボタン
/*04*/{  PL_IPPINewParts,  PL_IPPIDeleteParts,  PL_IPPIOnCommand,  PL_IPPIOnRefresh,  PL_IPPIOnEvent },	// Bitランプ
/*05*/{  PLW_IPPINewParts, PLW_IPPIDeleteParts, PLW_IPPIOnCommand, PLW_IPPIOnRefresh, PLW_IPPIOnEvent },	// WORDランプ
/*06*/{  LBL_IPPINewParts, LBL_IPPIDeleteParts, LBL_IPPIOnCommand, LBL_IPPIOnRefresh, LBL_IPPIOnEvent },	// ラベル表示
/*07*/{  NUM_IPPINewParts, NUM_IPPIDeleteParts, NUM_IPPIOnCommand, NUM_IPPIOnRefresh, NUM_IPPIOnEvent },	// 数値表示入力
/*08*/{  STR_IPPINewParts, STR_IPPIDeleteParts, STR_IPPIOnCommand, STR_IPPIOnRefresh, STR_IPPIOnEvent },	// 文字列表示入力
/*09*/{  ALM_IPPINewParts, ALM_IPPIDeleteParts, ALM_IPPIOnCommand, ALM_IPPIOnRefresh, ALM_IPPIOnEvent },	// アラーム表示
/*10*/{  ALH_IPPINewParts, ALH_IPPIDeleteParts, ALH_IPPIOnCommand, ALH_IPPIOnRefresh, ALH_IPPIOnEvent },	// アラーム履歴
/*11*/{  DAT_IPPINewParts, DAT_IPPIDeleteParts, DAT_IPPIOnCommand, DAT_IPPIOnRefresh, DAT_IPPIOnEvent },	// 日付
/*12*/{  TIM_IPPINewParts, TIM_IPPIDeleteParts, TIM_IPPIOnCommand, TIM_IPPIOnRefresh, TIM_IPPIOnEvent },	// 時間
/*13*/{  BMP_IPPINewParts, BMP_IPPIDeleteParts, BMP_IPPIOnCommand, BMP_IPPIOnRefresh, BMP_IPPIOnEvent },	// ビットマップ表示
/*14*/{  LEV_IPPINewParts, LEV_IPPIDeleteParts, LEV_IPPIOnCommand, LEV_IPPIOnRefresh, LEV_IPPIOnEvent },	// レベル表示
/*15*/{  ANA_IPPINewParts, ANA_IPPIDeleteParts, ANA_IPPIOnCommand, ANA_IPPIOnRefresh, ANA_IPPIOnEvent },	// アナログメータ
/*16*/{  LST_IPPINewParts, LST_IPPIDeleteParts, LST_IPPIOnCommand, LST_IPPIOnRefresh, LST_IPPIOnEvent },	// リスト表示
/*17*/{  LIG_IPPINewParts, LIG_IPPIDeleteParts, LIG_IPPIOnCommand, LIG_IPPIOnRefresh, LIG_IPPIOnEvent },	// 折れ線グラフ
/*18*/{  SUM_IPPINewParts, SUM_IPPIDeleteParts, SUM_IPPIOnCommand, SUM_IPPIOnRefresh, SUM_IPPIOnEvent },	// サムロータリＳＷ
/*19*/{  DTL_IPPINewParts, DTL_IPPIDeleteParts, DTL_IPPIOnCommand, DTL_IPPIOnRefresh, DTL_IPPIOnEvent },	// データログ
/*20*/{  DBT_IPPINewParts, DBT_IPPIDeleteParts, DBT_IPPIOnCommand, DBT_IPPIOnRefresh, DBT_IPPIOnEvent },	// データブロックテーブル
#if 0
/*21*/{  DBS_IPPINewParts, DBS_IPPIDeleteParts, DBS_IPPIOnCommand, DBS_IPPIOnRefresh, DBS_IPPIOnEvent },	// データブロック選択
/*22*/{  DBF_IPPINewParts, DBF_IPPIDeleteParts, DBF_IPPIOnCommand, DBF_IPPIOnRefresh, DBF_IPPIOnEvent },	// データブロックフィールド
/*23*/{  DBC_IPPINewParts, DBC_IPPIDeleteParts, DBC_IPPIOnCommand, DBC_IPPIOnRefresh, DBC_IPPIOnEvent },	// データブロックコマンド
#endif
/*21*/{  VDO_IPPINewParts, VDO_IPPIDeleteParts, VDO_IPPIOnCommand, VDO_IPPIOnRefresh, VDO_IPPIOnEvent },	// ビデオ表示
/*22*/{  DEV_IPPINewParts, DEV_IPPIDeleteParts, DEV_IPPIOnCommand, DEV_IPPIOnRefresh, DEV_IPPIOnEvent },	// デバイスライブラリ部品
/*23*/{  TMP_IPPINewParts, TMP_IPPIDeleteParts, TMP_IPPIOnCommand, TMP_IPPIOnRefresh, TMP_IPPIOnEvent },	// テンポラリ入力部品
/*24*/{  LDR_IPPINewParts, LDR_IPPIDeleteParts, LDR_IPPIOnCommand, LDR_IPPIOnRefresh, LDR_IPPIOnEvent },	// 連続線描画部品
/*25*/{  MBL_IPPINewParts, MBL_IPPIDeleteParts, MBL_IPPIOnCommand, MBL_IPPIOnRefresh, MBL_IPPIOnEvent },	// マルチファンクション部品
/*26*/{  CNT_IPPINewParts, CNT_IPPIDeleteParts, CNT_IPPIOnCommand, CNT_IPPIOnRefresh, CNT_IPPIOnEvent },	// マルチファコンテンツ部品
};

	static PANEL_PARTSDLL_INFO	PartsInfo[NUM_PARTS] ;

	int		i;
	_TCHAR	szBuf[MAX_PATH+1];
	PPANEL_PARTSDLL_INFO	pppdiDll;

	for (i=0; i<NUM_PARTS ; i++ )	{
		PartsInfo[i].szFile[0] = '\0';		  		//	DLLファイル名
		PartsInfo[i].hInstanceDll = (HINSTANCE)0;	//	インスタンスハンドル
		PartsInfo[i].szIDString[0] = '\0';			//	DLL識別子
		PartsInfo[i].procIppiNewParts = (IPPINEWPARTSPROC)PartsInfo2[i].procIppiNewParts;
		PartsInfo[i].procIppiDeleteParts = (IPPIDELETEPARTSPROC)PartsInfo2[i].procIppiDeleteParts;
		PartsInfo[i].procIppiOnCommand = (IPPIONCOMMANDPROC)PartsInfo2[i].procIppiOnCommand;
		PartsInfo[i].procIppiOnRefresh = (IPPIONREFRESHPROC)PartsInfo2[i].procIppiOnRefresh;
		PartsInfo[i].procIppiOnEvent = (IPPIONEVENTPROC)PartsInfo2[i].procIppiOnEvent;
	}

	// 領域確保
	pppdiDll = (PPANEL_PARTSDLL_INFO)malloc( sizeof(PANEL_PARTSDLL_INFO)*NUM_PARTS );
	if( pppdiDll == NULL ) {
		//	メモリなし
		PNLFrameContinIDUlong(pprgGlobal, 
							IDS_OUTOF_MEMORY, PLACE_USRDLL_BUF);
		return( SMEM_ERR_NO_MEM );
	}
	memcpy( pppdiDll, &PartsInfo[0], sizeof(PANEL_PARTSDLL_INFO)*NUM_PARTS );

	for( i = 0; i < NUM_PARTS; i++ ) {
		pppdiDll[i].procIppiOnCommand( NULL, IPPI_COMMAND_GET_PARTS_NAME, NULL, szBuf );
		_tcscpy( pppdiDll[i].szIDString, szBuf );
	}

	ASSERT(pprgGlobal != NULL);

	pprgGlobal->setmaxparts(NUM_PARTS);
	pprgGlobal->setpartsdllinfo(pppdiDll);
	return( NO_ERROR );

}

int PNLPartsInitFunc( PPANEL_RUN_WINDOW pprwGlobal ,PPANEL_DATA ppdOrg ) 
{
	int i,iRet;
	PANEL_USER_DLL pudData;
	long lRet;
	BOOL bRet;
	PPANEL_DATA *pppdTemp;
    PANEL_CONTENTS pnlContents;                 //  動画毎の実データポインタ 
    PPANEL_TABLE_RUN ppnlTableRun;              //  表動画データ 
    PPANEL_FRAME_RUN ppnlFrameRun;              //  フレーム動画データ 
    PPANEL_TABLE_USER_RUN ppnlTableUserRun;     //  表USER動画データ 
	int iMax;
	int wPage;

	ASSERT(pprwGlobal != NULL);
	ASSERT(ppdOrg != NULL);

	pudData.setprwGlobal(pprwGlobal);
	pudData.setprgGlobal(pprwGlobal->getrunglobal());
	pudData.setpdData(ppdOrg);
	pudData.setpppdPage(pprwGlobal->getpdpage());

    pnlContents = ppdOrg->pnlContents;
	iRet = 0;
	switch(ppdOrg->wType){
	case ACT_TABLE:				//  表動画
		ppnlTableRun = pnlContents.ppnlTableRun;
	
		//	表内部の部品表示
		iMax = (int)ppnlTableRun->nXCell * (int)ppnlTableRun->nYCell;
		pppdTemp = ppnlTableRun->pppnldataCell;
		if ( pppdTemp == NULL )
			return iRet;
	
		//	再帰呼出をする
		for ( i = 0 ; i < iMax ; i++ ){
			if ( pppdTemp[i] == NULL )
				break;
			PNLPartsInitFunc(pprwGlobal, pppdTemp[i]);
		}
		break;
	case ACT_FRAME:				//  フレーム動画 
		iRet = 1;
		ppnlFrameRun = pnlContents.ppnlFrameRun;
		if ( ppnlFrameRun->ppppnldataCell == NULL )
			return 0;
		for ( wPage  = 0 ; wPage < ppnlFrameRun->wPageMax ; wPage++ )
		{
			//	フレーム内部の部品
		    iMax = (int)ppnlFrameRun->pwActNumInPage[wPage];
			pppdTemp = ppnlFrameRun->ppppnldataCell[wPage];
			if ( pppdTemp == NULL )
				continue;
			
			//	再帰呼出をする
			for ( i = 0 ; i < iMax ; i++ ){
				if ( pppdTemp[i] == NULL )
					break;
				PNLPartsInitFunc(pprwGlobal, pppdTemp[i]);
			}
		}
		break;
	case ACT_USER:				//  ユーザ定義動画 
		break;
	case ACT_TABLE_USER:		//  表USER動画 
		ppnlTableUserRun = pnlContents.ppnlTableUserRun;
	
		//	表内部の部品表示
		iMax = (int)ppnlTableUserRun->nXCell * (int)ppnlTableUserRun->nYCell;
		pppdTemp = ppnlTableUserRun->pppnldataCell;
		if ( pppdTemp == NULL )
			return(iRet);
	
		//	再帰呼出をする
		for ( i = 0 ; i < iMax ; i++ ){
			if ( pppdTemp[i] == NULL )
				break;
			PNLPartsInitFunc(pprwGlobal, pppdTemp[i]);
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
		break;
	case ACT_GROUP:		// Group
		break;
	default:
		i = ppdOrg->ulSizeOfData;	// ここにDLL index no.がセットされている

		if( pprwGlobal->getrunglobal()->getpartsdllinfoaddr(i)->procIppiOnCommand != NULL ){
			bRet = pprwGlobal->getrunglobal()->getpartsdllinfoaddr(i)->procIppiOnCommand(
						&pudData, IPPI_COMMAND_INIT_PARTS, NULL, &lRet);
		}

		break;
	}

	return iRet;
}

int WINAPI PNLPartsInit(  PPANEL_RUN_WINDOW pprwGlobal )
{
	PPANEL_DATA *pppdTemp;
	int i,iRet = 0;

	ASSERT(pprwGlobal != NULL);

	pppdTemp = pprwGlobal->getpdpage();
	if ( pppdTemp == NULL )
		return iRet;
	
	//	部品データのデフォルト
	for ( i = 0 ; i < (int)pprwGlobal->getpfgpage()->nTotalAct ; i++ )
	{
		if ( pppdTemp[i] == NULL )
			break;
		iRet |= PNLPartsInitFunc(  pprwGlobal, pppdTemp[i]);
	}
	return iRet;
}

void PNLPartsQuitFunc(  PPANEL_RUN_WINDOW pprwGlobal ,PPANEL_DATA ppdOrg )
{
	int i;
	PANEL_USER_DLL pudData;
	long lRet;
	BOOL bRet;
	PPANEL_DATA *pppdTemp;
    PANEL_CONTENTS pnlContents;                 //  動画毎の実データポインタ 
    PPANEL_TABLE_RUN ppnlTableRun;              //  表動画データ 
    PPANEL_FRAME_RUN ppnlFrameRun;              //  フレーム動画データ 
    PPANEL_TABLE_USER_RUN ppnlTableUserRun;     //  表USER動画データ 
	int iMax;
	int wPage;

	ASSERT(pprwGlobal != NULL);
	ASSERT(ppdOrg != NULL);

	pudData.setprwGlobal(pprwGlobal);
	pudData.setprgGlobal(pprwGlobal->getrunglobal());
	pudData.setpdData(ppdOrg);
	pudData.setpppdPage(pprwGlobal->getpdpage());

    pnlContents = ppdOrg->pnlContents;
	switch(ppdOrg->wType){
	case ACT_TABLE:				//  表動画 
		ppnlTableRun = pnlContents.ppnlTableRun;
	
		//	表内部の部品表示
		iMax = (int)ppnlTableRun->nXCell * (int)ppnlTableRun->nYCell;
		pppdTemp = ppnlTableRun->pppnldataCell;
		if ( pppdTemp == NULL )
			return;
	
		//	再帰呼出をする
		for ( i = 0 ; i < iMax ; i++ ){
			if ( pppdTemp[i] == NULL )
				break;
			PNLPartsQuitFunc(pprwGlobal, pppdTemp[i]);
		}
		break;
	case ACT_FRAME:				//  フレーム動画 
		ppnlFrameRun = pnlContents.ppnlFrameRun;
		if ( ppnlFrameRun->ppppnldataCell == NULL )
			return;
		for ( wPage  = 0 ; wPage < ppnlFrameRun->wPageMax ; wPage++ )
		{
			//	フレーム内部の部品
		    iMax = (int)ppnlFrameRun->pwActNumInPage[wPage];
			pppdTemp = ppnlFrameRun->ppppnldataCell[wPage];
			if ( pppdTemp == NULL )
				continue;
			
			//	再帰呼出をする
			for ( i = 0 ; i < iMax ; i++ ){
				if ( pppdTemp[i] == NULL )
					break;
				PNLPartsQuitFunc(pprwGlobal, pppdTemp[i]);
			}
		}
		break;
	case ACT_USER:				//  ユーザ定義動画 
		break;
	case ACT_TABLE_USER:		//  表USER動画 
		ppnlTableUserRun = pnlContents.ppnlTableUserRun;
	
		//	表内部の部品表示
		iMax = (int)ppnlTableUserRun->nXCell * (int)ppnlTableUserRun->nYCell;
		pppdTemp = ppnlTableUserRun->pppnldataCell;
		if ( pppdTemp == NULL )
			return;
	
		//	再帰呼出をする
		for ( i = 0 ; i < iMax ; i++ ){
			if ( pppdTemp[i] == NULL )
				break;
			PNLPartsQuitFunc(pprwGlobal, pppdTemp[i]);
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
		break;
	case ACT_GROUP:		// Group
		break;
	default:
		i = ppdOrg->ulSizeOfData;	// ここにDLL index no.がセットされている
		if( pprwGlobal->getrunglobal()->getpartsdllinfoaddr(i)->procIppiOnCommand != NULL ){
			bRet = pprwGlobal->getrunglobal()->getpartsdllinfoaddr(i)->procIppiOnCommand(
						&pudData, IPPI_COMMAND_QUIT_PARTS, NULL, &lRet);
		}
		break;
	}
}

void WINAPI PNLPartsQuit(  PPANEL_RUN_WINDOW pprwGlobal )
{
	PPANEL_DATA *pppdTemp;
	int i;

	ASSERT(pprwGlobal != NULL);

	pppdTemp = pprwGlobal->getpdpage();
	if ( pppdTemp == NULL )
		return;
	
	//	部品データのデフォルト
	for ( i = 0 ; i < (int)pprwGlobal->getpfgpage()->nTotalAct ; i++ )
	{
		if ( pppdTemp[i] == NULL )
			break;
		PNLPartsQuitFunc( pprwGlobal, pppdTemp[i]);
	}
}
