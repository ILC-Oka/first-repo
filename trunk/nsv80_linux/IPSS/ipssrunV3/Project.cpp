// ============================================================================
// @(h) PROJECT.cpp 00.10.12 S.Nakata   OMRON.HSTの有無チェック追加
// @(h) PROJECT.cpp 00.10.11 s.nakamura フリッカSB21..23デフォルトを0に変更 
// @(h) PROJECT.cpp 00.10.13 s.nakamura アラーム・イベント自動画面切替え条件は0にする
// @(h) PROJECT.cpp 00.10.19 s.nakamura SW11/12の初期値を0にする
// @(h) PROJECT.cpp

// 修正履歴: 00/10/27 $SB/S$W初期化処理修正
// 			 00/10/27 ﾌﾟﾛｼﾞｪｸﾄﾛｰﾄﾞ時にｱﾗｰﾑﾌｧｲﾙ等読み出しｴﾗｰが発生した場合のﾘｶﾊﾞｰ処理追加
//			 00/11/22 T.Shimizu 起動画面番号を$SW0にセットするときのBCD対応を追加
//			 00/12/08 S.Nakata 監視ﾀｲﾏ値をSYSTEM.INIのものを使用するように変更
//			 02/09/25 T.Shimizu 起動時銘板を指定できるように変更

//	
//	プロジェクト
//	
#define	_OPT_PROTOS
#include "IPSSCommonInclude.h"
//#include <memory.h>
#include "pnltable.h"
#include "TagCheck.h"	//[NSV720]タグ照合対応
#include "RCDLLH.h"
#include "Omron_OEM.h"
#include "apt2api.h"
#include <unistd.h>
#include "utl2_win.h"
#ifdef DMALLOC
#include "dmalloc.h"
#endif

extern void WINAPI PNLFreePanelDataArrayRun(PPANEL_DATA *ppData,PPANEL_RUN_GLOBAL pprgGlobal,short nFreeFlag);

// 2006.06.01	[NSV6266A]イビデン対応
///2006.09.19 NT互換標準化対応 ウインドウ制御エリアのアドレス追加
extern int PNLLDGetSystemMemoryAddress(void *pHandle, PADDRESS_NUM pLocAddNumSB, ULONG *ulSbExgFlag, PADDRESS_NUM pLoAddNumSW, ULONG *ulSwExgFlag, PADDRESS_NUM pLocAddNumSE );
extern int GetHostID( PLOCAL_DEVICE pLocDev );


#include "apt2api.h"

extern COMMON_DATA 		*wincmn;			// OS-9専用共通データモジュール
/* 00/10/11 add (S) */
extern BOOL GetHostAllData( void* );
extern int WINAPI PNLRetryConfirmOM(char* cAdr,			/* ﾃﾞﾊﾞｲｽｱﾄﾞﾚｽ用ﾊﾞｯﾌｧのﾎﾟｲﾝﾀｰ				*/
							 short sDlgFlag);	  	/* 自動復帰ありの場合ｴﾗｰﾀﾞｲｱﾛｸﾞ表示/非表示 	*/
//========================================================================================
//  [NSV3 Porting] : PAge update flags
//========================================================================================

extern bool GetPageUpdateFlg();
extern void SetPageUpdateFlg( bool val );


/* 00/10/11 add (E) */

/*
   Local memory(B,W,D,F,S)のエリアを開放
*/
static void FreeLocalStaticMemory(PPANEL_RUN_GLOBAL pprgGlobal)
{
	ASSERT(pprgGlobal != NULL);

	if(pprgGlobal->getlocalmemory()){
		free(pprgGlobal->getlocalmemory());
	}
	pprgGlobal->setlocalmemory(NULL);
	pprgGlobal->setlocalmemorysize(0);
}
/*
   Local memory(B,W,D,F,S)のエリアを確保
*/
/* XXX */
static void AllocLocalStaticMemory(PPANEL_RUN_GLOBAL pprgGlobal)
{
	int i;
	ULONG ulSize,ulSizew;

	ulSize = 0;

	ASSERT(pprgGlobal != NULL);

	for(i=0;i<5;i++){
		pprgGlobal->setlocalmemoryhead(i, ulSize);
		ulSizew = pprgGlobal->getprojectdata()->ulMacroDevSize[i];
		switch(i){
		case 0:		/* B */
			ulSize += (ulSizew/8);
			break;
		case 1:		/* W */
			ulSize += (ulSizew*sizeof(short));
			break;
		case 2:		/* D */
			ulSize += (ulSizew*sizeof(long));
			break;
		case 3:		/* F */
			ulSize += (ulSizew*sizeof(double));
			break;
		case 4:		/* S */
			ulSize += (ulSizew*STATIC_SSIZE);
			break;
		}
	}
	if(ulSize > 0)
		pprgGlobal->setlocalmemory((BYTE*)malloc(ulSize));
	else
		pprgGlobal->setlocalmemory(NULL);
	if(pprgGlobal->getlocalmemory()){
		memset(pprgGlobal->getlocalmemory(),0,ulSize);
		pprgGlobal->setlocalmemorysize(ulSize);
	}
}

// ==========================================================================
/**
* PNLGetOpenProjectの説明 \n
* プロジェクトファイル(～.IPP) を検索して読み込む\n
* プロジェクトデータよりSB/SWの初期設定を行なう\n
* 起動時画面番号より画面データを読み出す\n
* 起動時銘板をセットする\n
* 
* @param	HWND				hWnd		I:ウィンドウハンドル
* @param	PPANEL_RUN_GLOBAL	pprgGlobal	I:ラン共通外部変数
* @param	_TCHAR				*ptcProj	I:プロジェクトファイル名\n
*											  起動時パラメータとして使用\n
*											  (NSでは未使用)\n
*
* @return	BOOL	TRUE : プロジェクトデータ読み込み成功\n
*					FALSE: プロジェクトデータ読み込み失敗
*
* @see		FrmWndProc
* @note		2004.04.26 NSV60 :BCD／BIN対応 \n
* @note		2005.09.08 NSV625:別モジュールから戻った場合は以前の画面を表示するように変更 \n
* @todo 1.	2006.06.01 [NSV6266]イビデン対応 \n
* @todo 2.	2006.08.07 [NSV6268]イビデン対応で割付チェックが入っていない場合の処理を修正 \n
* @todo 3.	2006.09.19 [NSV670]NT互換標準化対応 ウインドウ制御エリアのアドレス追加 \n
* @todo 4.	2006.10.13 [NSV660C]イビデン対応 \n
* @todo 5.	2006.11.07 [NSV660C]時刻合わせ情報を取得する

*/
// ==========================================================================
/* XXX */
void WINAPI PNLGetOpenProject(HWND hWnd, PPANEL_RUN_GLOBAL pprgGlobal, 
													_TCHAR *ptcProj)
{
	PANEL_SYSTEM *pnlSystem;                 //  システムデータ 
	int iTemp;
	short nPageNo,i;
	long lAdrCB,lAdrCW;

	CHAR szWorkPath[MAX_PATH+1];
	CHAR *lpWorkFile;
	int iRet;	// 00.10.11 K.Konomi 追加

// 2006.08.07	todo 2.
	BOOL bDispFlag = FALSE;
	///2006.10.12 getHostalldata引数用
	PANEL_USER_DLL	pudData;
	pudData.setprgGlobal( pprgGlobal );


//	/* IPPファイル検索 */
//	lpWorkFile = SearchIPP( szWorkPath );
	/* 新旧ファイル検索(IPP/ prj(XML)) */
	lpWorkFile = SearchPrjFile( szWorkPath );
#ifdef _DEBUG
	if(!lpWorkFile)
	{
		printf("SearchPrjFile(%s) failed\n", szWorkPath);
//===================================
// [NSV3 Porting] resolved system menu display issue
// while there is there is no project data planio #618
//===================================
#ifndef _LINUX
		assert(0);
#endif/*_LINUX*/
	}
#endif

	/* IPPが無ければ異常処理を行う */
	if( lpWorkFile == NULL )
	{
		wincmn->setfErrorReadIPP(TRUE);
		/* 00/10/20 エラーセット */
		SetLastError(PLACE_PROJECT_ERR);
		//	プロジェクト読みだしエラー
		PNLFrameContinIDUlong(pprgGlobal, IDS_PROJECT_ERR, 0);
		return;
	}

	/* HOSTﾃﾞｰﾀﾌｧｲﾙの有無ﾁｪｯｸ追加 00/10/11 add nakata  */
	/*****	HOSTデータ取得	*****/
	ASSERT(0);
	if (  GetHostAllData( &pudData ) == FALSE && !(wincmn->getfErrorReadIPP()))
	{
		TRACE16(("PNLGetOpenProject: GetHostAllData=%d getfErrorReadIPP=%d\n", GetHostAllData( &pudData ), wincmn->getfErrorReadIPP()));
		/* ファイル読み出しエラーが発生(00/10/03) */
		PNLRetryConfirmOM(NULL,99);
		wincmn->setfErrorReadIPP(TRUE);
		/* 00/10/20 エラーセット */
		SetLastError(PLACE_HOST_ERR);
		return ;
	}

	ASSERT(pprgGlobal != NULL);
	/* プロジェクトパス、プロジェクトファイル名を保存 */
	_stprintf(pprgGlobal->getprojectdatapath(), "%s", szWorkPath);
	_stprintf(pprgGlobal->getprojectpath(), "%s", szWorkPath );
	_stprintf(pprgGlobal->getprojectname(), "%s", lpWorkFile );
	
	//	選択されたのでプロジェクトロード
	pprgGlobal->setlanguage(pprgGlobal->getdefaultlanguage());	//	言語番号
	if ( PNLLoadProject(hWnd, pprgGlobal) == 1 )
	{
/*KIMURA 2001/12/26 ベクトルデータをメモリ上に保持する start */
int VECTBL_fill( AGSWINDOW_SYS *agsGS );
		VECTBL_fill( NULL );
/*KIMURA 2001/12/26 ベクトルデータをメモリ上に保持する end */

		/* NSV51:ビデオボード初期化(ForOmronRunInitProcsから処理タイミング変更) */
		PNLVideoInit( pprgGlobal );

		// todo 5.
		PNLGetConfigSetTime( pprgGlobal );

		PNLGetConfigFunctionKey(pprgGlobal);

		PNLGetExecNexTSInfo( pprgGlobal );   // **** NSV3 Porting

		/* 起動時銘板番号を取得して現在の銘板番号としてセットする 2002.09.26 T.Shimizu */
		pprgGlobal->copylanguage(&pprgGlobal->getprojectdata()->cOemPara[OEM_STARTLANG]);

#ifdef CPU_BIGEND
		IPSSChgEndian16((short *)pprgGlobal->getlanguageaddr());
#endif

		pnlSystem = &pprgGlobal->getprojectdata()->pnlSystem;

		/* 起動時銘板番号が銘板数以上だった場合は起動時銘板番号を[0]に補正する */
		if( pprgGlobal->getlanguage() >= pnlSystem->wLangNum )
		{
			pprgGlobal->setlanguage(0);
		}
		
		//========================================================================================
		//  [NSV3 Porting] : Version conditions
		//========================================================================================

		//				 Extract the position of the character string table open from the PNLLoadProject function
		//				 Changed to process after the nameplate at startup
		if( PNLGetNsdVersion((void *)pprgGlobal) >= 0x0700 )
		{	
			PANEL_USER_DLL pudData;
			pudData.setprgGlobal(pprgGlobal);
			if (IPSSOpenContents(&pudData, PANEL_CONTENTS_PROJECT, -1) == -1)
			{
				return ;
			}
		}
		// todo 7. 文字列テーブルオープン
		/* Local memoryを確保 */
		AllocLocalStaticMemory(pprgGlobal);

		// CB/CW initial data set  ---> ここに移動
		if(pprgGlobal->getprojectdata()->nSystemValueValid)
		{
			lAdrCB=pprgGlobal->getprojectdata()->pnlSystem.lCB;
			lAdrCW=pprgGlobal->getprojectdata()->pnlSystem.lCW;
			pprgGlobal->getprojectdata()->cSystemCB[PANEL_SYSCB_SHAPE_FLICKER0]=0;	/* 00.10.11 s.nakamura フリッカSB21..23デフォルトを0に変更 */
			pprgGlobal->getprojectdata()->cSystemCB[PANEL_SYSCB_SHAPE_FLICKER1]=0;	/* 00.10.11 s.nakamura フリッカSB21..23デフォルトを0に変更 */
			pprgGlobal->getprojectdata()->cSystemCB[PANEL_SYSCB_SHAPE_FLICKER2]=0;	/* 00.10.11 s.nakamura フリッカSB21..23デフォルトを0に変更 */
			/* 00/10/27 OMRON版領域を初期化($SB0-$SB63まで) */
			
			/// 2006.06.01	todo 1.
			ADDRESS_NUM addrDefaultSB = {0};

			ADDRESS_NUM addrDefaultSW = {0};
			ADDRESS_NUM addrDefaultSE = {0};
			/// todo 3.	2006.09.19 [NSV670] NT互換標準化  ウインドウ制御エリアのアドレス追加

			ULONG		ulSbExgFlag,ulSwExgFlag[2];

			PANEL_USER_DLL pudData;
			pudData.setprgGlobal(pprgGlobal);
			
			int nSBSWInit = 0;
			int nWork = 0;
			int n;
			char 	szBuf[256]="";
			
			n = IPSSGetPrivateProfileString("Initial", "SBSWInitial", 0, szBuf,256, "/fr0/etc/System.ini");

			if(n==0){
				nWork = 0;
			}
			else{
				nWork = atoi(szBuf);
			}

			if(nWork == 1)
			{
				int nCnt= PNLLDGetSystemMemoryAddress(	&pudData,
														&addrDefaultSB,
														&ulSbExgFlag,
														&addrDefaultSW,
														ulSwExgFlag,
														&addrDefaultSE );
				if( GetHostID(&addrDefaultSB.data.localdevDev) == 0 )
				{
					nSBSWInit = 0;
				}else{
					nSBSWInit = 1;
				}

			}
			else
			{
				nSBSWInit = 0;
			}
			
			pprgGlobal->setsbswinit(nSBSWInit);
			
// 2006.10.13	todo 4.
			int nAlarmLog = 0;
			n = IPSSGetPrivateProfileString("Initial", "AlarmLog", 0, szBuf,256, "/fr0/etc/System.ini");
			if(n==0)
			{
				nAlarmLog = 0;
			}
			else
			{
				nAlarmLog = atoi(szBuf);
				if(nAlarmLog != 0){
					nAlarmLog = 1;
				}
			}
			pprgGlobal->setalarmlogsave(nAlarmLog);

			///初期化処理(System.ini内 SBSWInitial = 1)が入っていた場合に初期化する。
			if( pprgGlobal->getsbswinit() == 1 )
			{
				BOOL bInit;
				/* 00/10/27 OMRON版領域を初期化($SB0-$SB47まで) */
				
				for(i=0;i<(PANEL_SYSCB_OM_AREA*16);i++)
				{
					bInit = FALSE;
					if(i >= 0 && i <= 1)
					{
						if(!(ulSbExgFlag&(1<<0)))
						{			// SB用登録
							bInit = TRUE;
						}
					}
					else if(i >= 2 && i <= 31)
					{
						if(!(ulSbExgFlag&(1<<1))) {			// SB用登録
							bInit = TRUE;
						}
					}else if(i >= 32 && i <= 47)
					{
						if(!(ulSbExgFlag&(1<<2)))
						{			// SB用登録
							bInit = TRUE;
						}
					}else if(i >= 48 && i <= 64){
						if(!(ulSbExgFlag&(1<<3))) {			// SB用登録
							bInit = TRUE;
						}
					}
					if(bInit == TRUE){
						PNLSetCB(pprgGlobal,(lAdrCB+PANEL_SYSMEM_OM_OFFSET+i),0,0);
					}
				}
				
				/* $SW0-$SW39まで初期化 */
				for(i=0;i<PANEL_SYSCW_OM_AREA;i++)
				{
					if(!(ulSwExgFlag[i/32]&(1<<i)))
					{
						// SW用登録
						PNLSetCWWord(pprgGlobal, (lAdrCW+PANEL_SYSMEM_OM_OFFSET+i), 0, 0);

					}
					else
					{
						if(i == 0){
							bDispFlag = TRUE;
						}

					}
				}
			}
			else
			{
				/* 00/10/27 OMRON版領域を初期化($SB0-$SB47まで) */
				for(i=0;i<(PANEL_SYSCB_OM_AREA*16);i++)
				{
					PNLSetCB(pprgGlobal,(lAdrCB+PANEL_SYSMEM_OM_OFFSET+i),0,0);
				}
				
				/* $SW0-$SW39まで初期化 */
				for(i=0;i<PANEL_SYSCW_OM_AREA;i++)
				{
					
					if( i == 0 && pprgGlobal->getNexTSPLCCheck() )
					{
						// NOP
					}
					else
					{
						PNLSetCWWord(pprgGlobal, (lAdrCW+PANEL_SYSMEM_OM_OFFSET+i), 0, 0);
					}
				}
			}
			
			// 2006.06.01	todo 1.
			if(pprgGlobal->getsbswinit() != 1)
			{
				for(i=0;i<MAX_SYSTEM_CB*2;i++)
				{
					PNLSetCB(pprgGlobal,lAdrCB+i,(WORD)pprgGlobal->getprojectdata()->cSystemCB[i],0);
				}
				
				PNLSetCB(pprgGlobal, lAdrCB+PANEL_SYSCB_ALARM_PAGE, 0, 0);			/* 00.10.13 s.nakamura アラーム・イベント自動画面切替え条件は0にする
				cSystemCB[PANEL_SYSCB_ALARM_PAGE]は消してはいけない		*/
				pprgGlobal->getprojectdata()->nSystemCW[PANEL_SYSCW_POPPAGE0]=0;
				pprgGlobal->getprojectdata()->nSystemCW[PANEL_SYSCW_POPPAGE1]=0;
				pprgGlobal->getprojectdata()->nSystemCW[PANEL_SYSCW_POPPAGE2]=0;

				// todo 8.
				if( !pprgGlobal->getNexTSPLCCheck() )
				{ 
					pprgGlobal->getprojectdata()->nSystemCW[PANEL_SYSCW_PAGEOUT] = 0;
				}

				pprgGlobal->getprojectdata()->nSystemCW[PANEL_SYSCW_LANGOUT] = pprgGlobal->getlanguage();
				
				pprgGlobal->getprojectdata()->nSystemCW[PANEL_SYSCW_ALIVE] = 0;
				pprgGlobal->getprojectdata()->nSystemCW[PANEL_SYSCW_NOOPE] = 0;


				if( !pprgGlobal->getNexTSPLCCheck() )
				{ 
					PNLSetCW(pprgGlobal,lAdrCW,MAX_SYSTEM_CW*sizeof(WORD)*2,pprgGlobal->getprojectdata()->nSystemCW,0);
					PNLReadVlinks(pprgGlobal, 0);		// 00.7.29 ここでもう１度SMEM read
				}

				// 2006.08.07	todo 2.
			}
			else
			{
				if(!(ulSwExgFlag[10/32]&(1<<10)))
				{
					// SW用登録
					short nLang = pprgGlobal->getlanguage();
					PNLSetCWWord(pprgGlobal, (lAdrCW+PANEL_SYSMEM_OM_OFFSET+PANEL_SYSCW_LANGOUT_OM), nLang, 0);
				}
			}
			
			// 2006.06.01	todo 1.
	}

// 00/08/08 add by Naka (S)
		/*KIMURA 2000/11/07 メモリチェック方法変更 start 00/11/13 エラー時の処理対応のため移動 */
		{
			extern u_int32 free_mem;
			void *start,*buffer;
			u_int32 size_a,min_alloc,num_segs,tot_mem;	size_a = 0;
			_os_get_blkmap(start,buffer,size_a,&min_alloc,&num_segs,&tot_mem,&free_mem);
		}
		/*KIMURA 2000/11/07 メモリチェック方法変更 end 00/11/13 エラー時の処理対応のため移動 */

		// NSV65:NSJの場合はNSJ用のプロジェクトデータであるかどうか確認する
		if( getNSJ() )
		{
			short	nNsType = PNLGetNsType( pprgGlobal );
			if( (nNsType < NS_TYPE_NSJ_MIN) || (nNsType > NS_TYPE_NSJ_MAX) )
			{
				PANEL_USER_DLL pudData;
				SetLastError(PLACE_NSJ_ERR);
				PNLFrameContinIDUlong(pprgGlobal, IDS_NSJ_ERROR, 0);
				memset( &pudData, 0x00, sizeof(PANEL_USER_DLL) );
				pudData.setprgGlobal(pprgGlobal);
				pprgGlobal->getstartcommand(0)( &pudData, 0, 0 );
				PNLSelectPage(hWnd, 0, (WPARAM)0, (LPARAM)0, pprgGlobal, SYS_MENU_PAGE);
				return;
			}
		}

		// 00/08/19 add by naka (S) : ﾌﾟﾛｼﾞｪｸﾄﾌｧｲﾙが壊れているとき、初期画面を一旦
		//                            表示してしまう不具合対策
		if( wincmn->getfErrorReadIPP() )
		{
			///	ｼｽﾃﾑﾒﾆｭｰ画面に直接切り換える
			/// NSV6:通信開始＆SB/SW監視登録
			PANEL_USER_DLL pudData;
			pudData.setprgGlobal(pprgGlobal);
			pprgGlobal->getstartcommand(0)( &pudData, 0, 0 );
			PNLSelectPage(hWnd, 0, (WPARAM)0, (LPARAM)0, pprgGlobal, SYS_MENU_PAGE);
			return;
		}

		// 00/08/19 add by naka (E)
		/// FGWとの同期をとるため、起動中画面を最初に表示させる
		/// 但し既に、$TR1001が０の場合は、すぐに表示する
		iRet = StartRunInit( hWnd, pprgGlobal );
		if(iRet != NO_ERROR )
		{
			return;		/* 00/11/13 ﾒﾓﾘﾁｪｯｸ後に抜けるように修正 */
		}

		//タグテーブルの照合
		int	tagListRequired=PNLCheckTagList();

		TRACE16(("PNLGetOpenProject: gettestmode()=%d getinitpage()=%d\n",pprgGlobal->gettestmode(), pprgGlobal->getinitpage()));
		if(pprgGlobal->gettestmode() && pprgGlobal->getinitpage() > 0)
		{
			//	プロジェクトの指定ページを読みだし
			iRet = PNLSelectPage(hWnd, 0, (WPARAM)0, (LPARAM)0, pprgGlobal, pprgGlobal->getinitpage() - 1);
			nPageNo = pprgGlobal->getinitpage() - 1;
			pprgGlobal->setinitpage(0);
		}
		else
		{
			// NSV625:表示するページ番号を取得する
			PANEL_USER_DLL pudData ;
			memset(&pudData,0,sizeof(PANEL_USER_DLL));
			pudData.setprgGlobal(pprgGlobal);
			nPageNo = PNLLoadUserPage( &pudData, pnlSystem->wStartScreen );
			if(TGCHK_NOT_NECESSARY != tagListRequired)
			{
				/// モニタストップ？
				if ( pprgGlobal->getrunwindow() != NULL )
				{
					PNLSetHistory(pprgGlobal->getrunwindow(), nPageNo);
				}

				/// 初期画面をグローバル領域にセットします。

				/// We will set the initial screen in the global area.
				wincmn->setnNowPage(SYS_MENU_EIP_TAG_CHECK);	// 呼び先ページ番号（システム設定用）

				// todo 8. PLCの値で起動する場合、戻り先画面番号は不要なので0にしておく
				if( ( ( pprgGlobal->getsbswinit() == 1 ) && bDispFlag )
				|| pprgGlobal->getNexTSPLCCheck() )
				{
					wincmn->setnBackPage( 0 );						
				}
				else
				{
					wincmn->setnBackPage(nPageNo);					// 呼び元ページ番号（システム設定用）
				}



				/// タグ照合のため、システムメニューに画面を切り替えます。
				iRet = PNLSelectPage(hWnd, 0, (WPARAM)0, (LPARAM)0, pprgGlobal, SYS_MENU_EIP_TAG_CHECK);
			}
			else
			{
				TRACE19(("PNLGetOpenProject:pprgGlobal->getsbswinit()=%d,bDispFlag=%d,pprgGlobal->getNexTSPLCCheck()=%d\n",pprgGlobal->getsbswinit(),bDispFlag,pprgGlobal->getNexTSPLCCheck()));
				if((pprgGlobal->getsbswinit() == 1) && bDispFlag)
				{
					nPageNo = IDOL_PANEL_NO;	///Connecting
				}

				else if( pprgGlobal->getNexTSPLCCheck() )
				{
					nPageNo = IDOL_PANEL_NO;	///Connecting
				}

//#ifndef _LINUX
				// 起動時の指定ページを読みだし
				iRet = PNLSelectPage(hWnd, 0, (WPARAM)0, (LPARAM)0, pprgGlobal, nPageNo );
//#endif //_LINUX
			}
		}

//#ifndef _LINUX
		if(!iRet){
			///00/10/20 エラーセット
			SetLastError(PLACE_PAGE_ERR);
			// 00.10.11 起動時の画面読み出しでエラーの時はシステムメニューを呼び出す。
			PNLSelectPage(hWnd, 0, (WPARAM)0, (LPARAM)0, pprgGlobal, SYS_MENU_PAGE);
		}
//#endif //_LINUX

		//	画面ヒストリに登録

		// 2006.08.07	todo 2.
		//// 2006.06.01	todo 1.
		if((pprgGlobal->getsbswinit() != 1) || !bDispFlag && !pprgGlobal->getNexTSPLCCheck())  // NSV3 Porting "&& condition")
		{
			// CB/CW initial data set  ---> マクロが走る前に移動
			if(pprgGlobal->getprojectdata()->nSystemValueValid)
			{
				lAdrCB=pprgGlobal->getprojectdata()->pnlSystem.lCB;
				lAdrCW=pprgGlobal->getprojectdata()->pnlSystem.lCW;
				// 2004-04-27	$SWのBCD／バイナリ対応
				PNLCnvSWBcdBin(pprgGlobal, TYPE_DISP, CNVTYPE_BIN2BCD, &nPageNo);
				PNLSetCW(pprgGlobal,lAdrCW+PANEL_SYSCW_PAGEOUT,sizeof(WORD),&nPageNo,0);
			}

		}

		else
		{
			// todo 8. 画面切換の更新フラグを落としておく
			SetPageUpdateFlg( false );
		}
		
		// todo 8. トラブルシュータ起動後のRUN起動の場合、銘板番号とパスワード設定を反映する
		PNLSetExecNexTSInfo( pprgGlobal );

		//	ウィンドウサイズを指定のサイズに変更
		if ( pnlSystem->wRunWindow == RUN_WINDOW_SCREEN )
		{
			//	全画面表示
			PNLSetFullScreen(hWnd, pprgGlobal, 1, iTemp);
			TRACE0(("PNLSetFullScreen return!!!\n"));
			return;
		}
		
		if ( pnlSystem->wRunWindow != RUN_WINDOW_SCREEN && pnlSystem->wRunWindow != RUN_WINDOW_MAX )
		{
			pprgGlobal->setchangewindowrect(1);		//	ウィンドウサイズ指定
		}
		
		//	全画面でないなら
		//	メニュー
		PNLSetMenu(hWnd, pprgGlobal, pnlSystem->nMenu, iTemp);
		
		//	タイトル
		PNLSetTitle(hWnd, pprgGlobal, pnlSystem->nTitle, iTemp);
		
		if ( pnlSystem->wRunWindow == RUN_WINDOW_MAX )
		{
			//	最大表示
			//	CEではここに来ない
			if ( ptcProj == NULL )	// Project指定時起動の時は後で最大化する
				ShowWindow(pprgGlobal->getframewindow(), SW_SHOWMAXIMIZED);
		}
	}

	TRACE0(("PNLLoadProject END!!\n"));
}

static void PNLLoadSheetData( PPANEL_RUN_GLOBAL pprgGlobal )
{
	int i;
	ULONG ulSheet;
	int lRet;

	ASSERT(pprgGlobal != NULL);

	pprgGlobal->setsheetinfo(pprgGlobal->getsheetorg());

	if( pprgGlobal->getsheetinfo() == 0 )
		return;

	ulSheet = 0x1;
	/// Ver6.60時点でシート32枚まで確認しているため、32毎までは変更する必要なし
	for( i = 0; i < MAX_SHEET_NO; i++, ulSheet = ulSheet << 1 ){
		if( pprgGlobal->getsheetinfo() & ulSheet ){
			lRet = PNLLoadMasterData( pprgGlobal,pprgGlobal->getprojectdatapath(), 
									  (short)i, pprgGlobal->getpagefileheadaddr(i), 
									  pprgGlobal->getpaneldataaddr(i), 0, 0);
			if( lRet != 0 ){
				pprgGlobal->setpagefilehead(i, NULL);
				pprgGlobal->setpaneldata(i, NULL);
				pprgGlobal->setsheetinfo(
				pprgGlobal->getsheetinfo() & (~ulSheet));
			}
		}
	}
}
static void PNLFreeSheetData( PPANEL_RUN_GLOBAL pprgGlobal )
{
	int i;
	ULONG ulSheet;

	ASSERT(pprgGlobal != NULL);

	if( pprgGlobal->getsheetinfo() == 0 )
		return;

	ulSheet = 0x1;

	/// Ver6.60時点でシート32枚まで確認しているため、32毎までは変更する必要なし
	for( i = 0; i < MAX_SHEET_NO; i++, ulSheet = ulSheet << 1 ){
		if( pprgGlobal->getpagefileheadaddr(i) != NULL ){
			FreePanelScreenHeader(pprgGlobal->getpagefilehead(i));//	ファイルヘッダ
			pprgGlobal->setpagefilehead(i, NULL);
		}
		if( pprgGlobal->getpaneldata(i) != NULL ){
			PNLFreePanelDataArrayRun(pprgGlobal->getpaneldata(i),pprgGlobal,1);
			free( pprgGlobal->getpaneldata(i) );
			pprgGlobal->setpaneldata(i, NULL);
		}
	}
}

static int getNSTypeName(char* bNsType)
{
	int		returnValue=0;


#ifdef _LINUX
char EntryValue [32] = {0}; /* entry value */
char EntryValue2 [32] = {0}; /* entry value (for NSH) */
	WORD				wlen;

	if(getNSType((char *)bNsType) != NULL){
//// Status setting
//		bNsType[5] = getLCDCOLtype();
//
//// RAM type check and setting of NS 5
//		if (bNsType[2] == '5') {
//			bNsType[7] = getRamAreaInfo();
//		}
//
//// Load NSJ setting
//		EntryValue[0] = getNSJ();
//		if( EntryValue[0] ){
//			if( bNsType[3] == ' ' ){
//				bNsType[3] = bNsType[2];
//			}else{
//				bNsType[6] = bNsType[5];
//				bNsType[5] = bNsType[4];
//				bNsType[4] = bNsType[3];
//				bNsType[3] = bNsType[2];
//			}
//			bNsType[2] = 'J';
//		}
//		else {
//// Load NSH setting
//			getNSHtype(EntryValue2);
//			if( EntryValue2[2] == 'H' ){
//				if( bNsType[3] == ' ' ){
//					bNsType[3] = bNsType[2];
//				}else{
//					bNsType[6] = bNsType[5];
//					bNsType[5] = bNsType[4];
//					bNsType[4] = bNsType[3];
//					bNsType[3] = bNsType[2];
//				}
//				bNsType[2] = 'H';
//			}
//		}
		wlen = strlen((char *)bNsType);
		bNsType[wlen-1] = getHWver();
	}
	else{
		returnValue = -1;
	}
#endif
	return returnValue;
}


typedef struct _NSINFOMATION{
CHAR szSysVer [4];    // system version */
CHAR szType [18]; 		/* model name */
unsigned short nProjVer; /* project version */
short nLang; /* language information */
CHAR szTransferHashCode [16]; /* Data transfer security password */
} NSINFOMATION;


extern int16 getLanguageNumber_ini(int32 *nLang);


static int SaveNSInfomation(PPROJECT_FILE pprjfileData)
{
	NSINFOMATION	nsInfo			= { 0 };
	FILE	*fp						= NULL;
	CHAR	szBuf[MAX_PATH+1]		= { 0 };
	CHAR 	tempBuf[MAX_PATH+1]		= { 0 };
	CHAR	szBuffer[18]		= { 0 };
	int32			nLang=0;
	int				returnValue=0;
	POMRON_OEM		pOmron = (POMRON_OEM)(pprjfileData->cOemPara);


// System version
	fp = fopen( "/fr0/sys/version", "rb" );
	if( fp != NULL )
	{
		while( fgets( szBuf, MAX_PATH, fp ) ){
// Acquire system version information
			strncpy((char *)tempBuf, szBuf, strlen("SystemProgram"));
			if( strcmp( "SystemProgram", (const char *)tempBuf) == 0 ){
				strncpy( (char *)nsInfo.szSysVer, &szBuf[ strlen("SystemProgram") + 1] , 4);
				break;
			}
		}
		fclose( fp );
	}
	else
	{
		returnValue=1;
	}
	fp = NULL;

	
// model name
	if(getNSTypeName(szBuffer)>=0)
	{
		if (strlen(szBuffer) > 0)
		{
			strncpy((char*)nsInfo.szType, (const char*)szBuffer, sizeof(nsInfo.szType));
		}
	}
	else
	{
		returnValue|=2;
	}
	
// project version
	memcpy( (void *)&(nsInfo.nProjVer), (void *)&(pprjfileData->cOemPara[OEM_PROJ_VER_OFFSET]), 2 );

//================================================================
// [NSv3 Porting] Acquiring current system language number
//================================================================
// Language information
#ifndef _LINUX
	if(getLanguageNumber_ini(&nLang) != 0){	/*言語情報取得*/
		returnValue|=4;
	}
#else
	nLang  = wincmn->getnSysLangType();
#endif
	nsInfo.nLang=(short)nLang;
// Change to little endian.
	IPSSChgEndian16((short *)&nsInfo.nLang);

// Password for data transfer security
	memcpy(&(nsInfo.szTransferHashCode[0]), &pprjfileData->cOemPara[OEM_TRANSFER_HASH_OFFSET], 16);
	
// Write to NSInformation file.
	fp = fopen("/r0/NSInformation", "wb" );
	if( fp != NULL )
	{
		fwrite( &nsInfo, sizeof(NSINFOMATION), 1, fp );
		fclose(fp);
	}
	else
	{
		returnValue|=8;
	}
	 

	return returnValue;
}

/////////////////////////////////////////////////////////////////////////////
/**
* PNLLoadProject(プロジェクトファイル読み出し)\n
*   IPPファイルを読み出してグローバル領域にポインタをセットする
*   NSV6:ﾌﾟﾛｼﾞｪｸﾄﾊﾞｰｼﾞｮﾝがVer1.10以前は日時ﾌｫｰﾏｯﾄ変更処理を呼び出す
*   NSV6:ﾌﾟﾛｼﾞｪｸﾄﾊﾞｰｼﾞｮﾝがVer6.00以降はHosttable.iniが無かったらエラーとする
*
* @param	HWND				hWnd		I:ｳｨﾝﾄﾞｳﾊﾝﾄﾞﾙ
* @param	PPANEL_RUN_GLOBAL	pprgGlobal	I:ラン共通外部変数
*
* @return	 int	1 : ﾌﾟﾛｼﾞｪｸﾄﾃﾞｰﾀ読み出し成功
*					0 : ﾌﾟﾛｼﾞｪｸﾄﾃﾞｰﾀ読み出し異常
* @note		[NSV640]折れ線グラフ改善編 折れ線グラフグループ情報初期化処理呼び出し
*
* @see PNLGetOpenProject
*/
int WINAPI PNLLoadProject(HWND hWnd, PPANEL_RUN_GLOBAL pprgGlobal)
{
	int iRet;
	int nPC = 0;
	int nCM;
	TIMESTAMP	tsNow;
	TCHAR		szMesTitle[64];
	PROJECT_FILE *pprjfileData;				//	プロジェクトデータ
	int lRet;
	
	// OMRON版OS9では、IPPファイルを検索
	CHAR szWorkPath[MAX_PATH+1];
	CHAR *lpWorkFile;

	ASSERT(pprgGlobal != NULL);

#ifndef _LINUX
	lpWorkFile = SearchIPP( szWorkPath );
#else
	lpWorkFile = SearchPrjFile( szWorkPath );
#endif
	_stprintf(pprgGlobal->getprojectdatapath(), "%s", szWorkPath);
	_stprintf(pprgGlobal->getprojectpath(), "%s", szWorkPath );
	_stprintf(pprgGlobal->getprojectname(), "%s", lpWorkFile );

/* XXX */
#if defined(_DEBUG) && 0
	FILE *fp;
	fp=fopen("path.txt", "wb");
	fprintf(fp,"FullPath : [%S]\n", szFullpath);
	fprintf(fp,"ProjPath : [%S]\n", pprgGlobal->getprojectdatapath());
	fprintf(fp,"ProjName : [%S]\n", pprgGlobal->getprojectname());
	fclose(fp);
#endif
	//	プロジェクトロード(共通関数)
	lRet = LoadPanelProjectDataRun(pprgGlobal->getprojectpath(), pprgGlobal->getprojectname(),
								   &pprjfileData, 0);

	if ( lRet != 0 )
	{
//KIMURA 2000/08/10 IPP読み込み異常処理 start
		wincmn->setfErrorReadIPP(TRUE);
		/* 00/10/20 エラーセット */
		SetLastError(PLACE_PROJECT_ERR);
//KIMURA 2000/08/10 IPP読み込み異常処理 end
		//	プロジェクト読みだしエラー
		PNLFrameContinIDUlong(pprgGlobal, IDS_PROJECT_ERR, lRet);
		TRACE16((":PNLLoadProject: LoadPanelProjectDataRun=%d \n", lRet));
		return(0);
	}
	iRet = 0;
	
#ifndef _UNICODE
	TCHAR szBuf[STRING_MAX];
	int i;
	// コメント
	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR*)pprjfileData->szComment,
							-1, szBuf, STRING_MAX, NULL, NULL);
	_tcscpy( pprjfileData->szComment, szBuf );
	
	// パスワード
	for(i=0;i<PASSWORD_MAX;i++ ) {
		WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR*)pprjfileData->szPassword[i],
								-1, szBuf, STRING_MAX, NULL, NULL);
		_tcscpy( pprjfileData->szPassword[i], szBuf );
	}
	// テキストエディタのパス
	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR*)pprjfileData->szExeNameTextEditor,
							-1, szBuf, STRING_MAX, NULL, NULL);
	_tcscpy( pprjfileData->szExeNameTextEditor, szBuf );
	// イメージエディタのパス
	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR*)pprjfileData->szExeNameImageEditor,
							-1, szBuf, STRING_MAX, NULL, NULL);
	_tcscpy( pprjfileData->szExeNameImageEditor, szBuf );
	// ネットワークＰＣ名
	for( i=0;i<MAX_NETPC;i++ ) {
		WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR*)pprjfileData->szNetPC[i],
								-1, szBuf, STRING_MAX, NULL, NULL);
		_tcscpy( pprjfileData->szNetPC[i], szBuf );
	}

	for(i=0;i<CM_MAX;i++){
		WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR*)pprjfileData->localDevice[i].szCMDLL,
								-1, szBuf, STRING_MAX, NULL, NULL);
		_tcscpy( pprjfileData->localDevice[i].szCMDLL, szBuf );
		WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR*)pprjfileData->localDevice[i].bDllArg,
								-1, szBuf, STRING_MAX, NULL, NULL);
		_tcscpy( (TCHAR*)pprjfileData->localDevice[i].bDllArg, szBuf );
	}
	for(i=0;i<UNIT_NUM;i++){		// 単位名称の変換
		WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR*)pprjfileData->unitData[i].szUniName,
							-1, szBuf, STRING_MAX, NULL, NULL);
		_tcscpy(pprjfileData->unitData[i].szUniName,szBuf);
	}
#endif

	pprgGlobal->setprojectdata(pprjfileData);
	if (pprjfileData->PnlCommonProject.PopFlag.bt.bIndirectPassword)	/* todo 4. [NS] 2014.09.16 パスワードの間接指定対応*/
	{
		pprgGlobal->setIndirectPasswordFlag(wincmn->getpwFlag());
	}

	/* NSV6:起動時に日時フォーマット変更処理を呼び出す */
	/// [NSV670] �����ꉻ�ɂ��s�v

	ChgDateTimeFormat( PNLGetNsdVersion(pprgGlobal) );


	/* NSV6:Ver6.0以降はHostTable.iniが無かったらエラーにする */
	if( PNLGetNsdVersion(pprgGlobal) >= 0x600 ){


//#ifdef _LINUX
//
//		if(access(MAKE_PROJ_PATH_APTR1"Hosttable.ini", 0) != 0) {
//
//#else //_LINUX
//		if(_access("/ro_fr0/etc/Hosttable.ini", 0) != 0) {
//#endif //_LINUX
//
//			/* �t�@�C���ǂݏo���G���[������ */
//			PNLRetryConfirmOM(NULL,99);
//			wincmn->setfErrorReadIPP(TRUE);
//			/* �z�X�g�t�@�C���G���[�Z�b�g */
//			SetLastError(PLACE_HOST_ERR);
//			return 0;
//		}

	}
	SaveNSInfomation(pprjfileData);
#ifndef NO_VLINKS
//#ifndef _LINUX
	if ( pprgGlobal->getvlinkssize(0, 0) < 
							(ULONG)pprjfileData->pnlSystem.lCBMax )
	{
		//	CBサイズがオーバー
		PNLFrameContinID(pprgGlobal, IDS_CB_SIZE_ERR);
		iRet = 1;
	}
	
	if ( pprgGlobal->getvlinkssize(0, 1) < 
							(ULONG)pprjfileData->pnlSystem.lCWMax )
	{
		//	CWサイズがオーバー
		PNLFrameContinID(pprgGlobal, IDS_CW_SIZE_ERR);
		iRet = 1;
	}
	
	if ( iRet != 0 )
	{
		TRACE16((":PNLLoadProject: iRet=%d\n", iRet));
		return(0);
	}

		
//#endif //_LINUX
#endif
	
	//	読みだし成功
	
	//	現在のバージョンではCMは0番目のみ
	nCM = 0;
	
	TRACE0(("PNLProjToGlobal Call\n"));
	//	プロジェクトデータから外部データへコピー
	PNLProjToGlobal(pprgGlobal);

	TRACE0(("PNLProjToGlobal End\n"));
	pprgGlobal->setinit(1);
	
	//	現在のカーソルモード、CATIONモードをセット
	if ( PNLSetCB(pprgGlobal, 
			pprgGlobal->getprojectdata()->pnlSystem.lCB + PANEL_SYSCB_CURCOROUT, 
			pprgGlobal->getcursormode(), nPC) == -1 )
	{
		//	失敗したのでプロジェクトデータ開放
		PNLReleaseProject(hWnd, pprgGlobal);
		return(0);
	}

	if ( PNLSetCB(pprgGlobal, 
		pprgGlobal->getprojectdata()->pnlSystem.lCB + PANEL_SYSCB_CAPTIONOUT, 
		pprgGlobal->getcaption(), nPC) == -1 )
	{
		//	失敗したのでプロジェクトデータ開放
		PNLReleaseProject(hWnd, pprgGlobal);
		return(0);
	}
	
	//	使用しているCMのサポートDLLをロード(現在は0のみ)
	PNLLoadCMDll(pprgGlobal, 0);
	//	ユーザ部品DLLを取得
	if ( PNLLoadUserDll(pprgGlobal) != 1 )
	{
		//	失敗したのでプロジェクトデータ開放
		PNLReleaseProject(hWnd, pprgGlobal);
		//	CMDLLもクローズ
		PNLCloseCMDll(pprgGlobal, nCM);
		return(0);
	}

	TRACE0(("procAlarmInit !!\n"));
	// Alarm file load
	if(pprgGlobal->isalarminit()){
		PANEL_USER_DLL pudData;// = {0};/* MMM *//* delete */
		int nRet,nSize[2];
		pudData.setprgGlobal(pprgGlobal);
		nSize[0] = pprgGlobal->getprojectdata()->pnlSystem.wAlarmRecord;
		nSize[1] = pprgGlobal->getprojectdata()->pnlSystem.wEventRecord;
		pprgGlobal->setalarmdata(pprgGlobal->alarminit(&pudData,
			pprgGlobal->getprojectdata()->pnlSystem.wAlarmFiles,nSize,&nRet,1));
		TRACE0(("procAlarmInit ret=%d\n", nRet));
//#ifndef _LINUX
		if(nRet && !wincmn->getfErrorReadIPP()){
			//	Alarm file読みだしエラー
			_stprintf( szMesTitle, ("Alarm") );
			PNLFrameContinIDTchar(pprgGlobal, IDS_PROJECT_ERRS, szMesTitle);
			wincmn->setfErrorReadIPP(TRUE);		/* 00/10/27 ｴﾗｰﾌﾗｸﾞ追加 	*/
			SetLastError(PLACE_PROJECT_ERR);	/* 00/10/27 ﾌﾟﾛｼﾞｪｸﾄｴﾗｰｾｯﾄ 	*/
			return(0);
		}
//#endif //_LINUX
	}
	TRACE0(("PNLInitDatalog !!\n"));
//KDEBUG
	// Data log initialize
	lRet = PNLInitDatalog(pprgGlobal);
	TRACE0(("PNLInitDatalog ret=%ld\n", lRet));
//#ifndef _LINUX
	if(lRet != 0 && !wincmn->getfErrorReadIPP()) {
		//	Datalog初期化エラー
		_stprintf( szMesTitle, ("Data log") );
		PNLFrameContinIDTchar(pprgGlobal, IDS_PROJECT_ERRS, szMesTitle);
		wincmn->setfErrorReadIPP(TRUE);		/* 00/10/27 ｴﾗｰﾌﾗｸﾞ追加 	*/
		SetLastError(PLACE_PROJECT_ERR);	/* 00/10/27 ﾌﾟﾛｼﾞｪｸﾄｴﾗｰｾｯﾄ 	*/
		return(0);
	}
//#endif //_LINUX
	// 操作ログ
	if(pprgGlobal->isopeloginit())
	{
		int nRet=0;
		int	mode=0;				// V8の時点では0固定（未使用）
		PANEL_USER_DLL pudData;// = {0};/* MMM *//* delete */
		pudData.setprgGlobal(pprgGlobal);
		pprgGlobal->opeloginit(&pudData,&nRet,mode);
//#ifndef _LINUX
		if( nRet < 0 ){	// 操作ログ初期化結果
			//	Operation log読みだしエラー
			_stprintf( szMesTitle, "Operation log" );
			PNLFrameContinIDTchar(pprgGlobal, IDS_PROJECT_ERRS, szMesTitle);
			wincmn->setfErrorReadIPP(TRUE);		/* 00/10/27 ｴﾗｰﾌﾗｸﾞ追加 	*/
			SetLastError(PLACE_PROJECT_ERR);	/* 00/10/27 ﾌﾟﾛｼﾞｪｸﾄｴﾗｰｾｯﾄ 	*/
			return(0);
		}
//#endif //_LINUX
	}

	// todo 3. NEXトラブルシュータ
	if(pprgGlobal->isnextsinit())
	{
		int nRet=0;
		int	mode=0;				// V8の時点では0固定（未使用）
		PANEL_USER_DLL pudData;
		pudData.setprgGlobal(pprgGlobal);
		pprgGlobal->nextsinit(&pudData,&nRet,mode);
		if( nRet < 0 ){	// 操作ログ初期化結果
			// Nex Trouble Shooter 読みだしエラー
			_stprintf( szMesTitle, "Trouble Shooter" );
			PNLFrameContinIDTchar(pprgGlobal, IDS_PROJECT_ERRS, szMesTitle);
			wincmn->setfErrorReadIPP(TRUE);
			SetLastError(PLACE_PROJECT_ERR);
			return(0);
		}
	}
	
	// Data block file load
	if(pprgGlobal->isdblockinit()){
		PANEL_USER_DLL pudData;// = {0};/* MMM *//* delete */
		int nRet;
		pudData.setprgGlobal(pprgGlobal);
		TRACE0(("DBlockInit Call\n"));
		pprgGlobal->setdatablockdata(pprgGlobal->dblockinit(&pudData, &nRet));
		TRACE0(("DBlockInit ret=%d\n", nRet));
//#ifndef _LINUX
		if(nRet){
			if(nRet > 0 && !wincmn->getfErrorReadIPP()) {
				// CSV file load error
				_stprintf( szMesTitle, ("Data block %d CSV file"), nRet );
				PNLFrameContinIDTchar(pprgGlobal, IDS_PROJECT_ERRS, szMesTitle);
				wincmn->setfErrorReadIPP(TRUE);		/* 00/10/27 ｴﾗｰﾌﾗｸﾞ追加 	*/
				SetLastError(PLACE_PROJECT_ERR);	/* 00/10/27 ﾌﾟﾛｼﾞｪｸﾄｴﾗｰｾｯﾄ 	*/
			} else {
				//	Data block file読みだしエラー
/* XXX */
				_stprintf( szMesTitle, ("Data block") );
				PNLFrameContinIDTchar(pprgGlobal, IDS_PROJECT_ERRS, szMesTitle);
				return(0);
			}
		}
//#endif //_LINUX
	}

	///[NSV640] 折れ線グラフ改善
	///折れ線グラフグループ情報初期化
	{
		PANEL_USER_DLL pudData;
		pudData.setprgGlobal( pprgGlobal );
		pprgGlobal->lgraphcmd( &pudData, LGRAPH_COMMAND_INIT, LGRAPH_NOT_USE, LGRAPH_NOT_USE );
	}

	/*todo 1. [NSV820]ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送対応*//*ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送初期化・設定読出*/
	{
		PANEL_USER_DLL	pudData;
		int				nRet = 0;
		pudData.setprgGlobal(pprgGlobal);
		/* Initialize device data transfer - Execute setup reading *//*ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送初期化・設定読出実行*/
		nRet = DevDataTranceInit(&pudData);

		if (0 != nRet && !wincmn->getfErrorReadIPP()) {
			/* Device data transfer initialization / setting read error *//*ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送初期化・設定読出ｴﾗｰ*/
			_stprintf( szMesTitle, "DevDataTrance" );
			PNLFrameContinIDTchar(pprgGlobal, IDS_PROJECT_ERRS, szMesTitle);
			wincmn->setfErrorReadIPP(TRUE);
			SetLastError(PLACE_PROJECT_ERR);
			return(0);
		}

	}
		TRACE0(("PNLGetVlinksBuf call\n"));
	//	VLINKS読みだしバッファ確保
	if ( PNLGetVlinksBuf(pprgGlobal, nPC) == 0 )
	{
		//	失敗したのでプロジェクトデータ開放
		PNLReleaseProject(hWnd, pprgGlobal);
		//	CMDLLもクローズ
		PNLCloseCMDll(pprgGlobal, nCM);
		return(0);
	}
	
	TRACE0(("PNLReadVlinksBuf call\n"));
	//	まず共有メモリを全点読みだす
	if ( PNLReadVlinks(pprgGlobal, nPC) < 0 )
	{
		//	失敗したのでプロジェクトデータ開放
		PNLReleaseProject(hWnd, pprgGlobal);
		//	共有メモリ読みだしバッファ開放
		PNLReleaseVlinksBuf(pprgGlobal, nPC);
		//	CMDLLもクローズ
		PNLCloseCMDll(pprgGlobal, nCM);
		return(0);							//	通信エラー
	}
	
	TRACE0(("PNLLoadSheetData call\n"));
	// '99.7.19 T.Sota シート読み出し
	PNLLoadSheetData( pprgGlobal );
	
	//	ロード済みフラグをセット
	pprgGlobal->setprojectload(1);
	
	//	今の時間最後の生存信号時間にする
	(void)_os_getime( &tsNow.time, &tsNow.tick );

	TRACE0(("pprgGlobal->hInstESMMng NULL? %p\n", pprgGlobal->getesmmanageinstance()));
	if( pprgGlobal->getesmmanageinstance() != NULL ){
		ESMMNGINITPROC procESMMngInit;

/* XXX */
		procESMMngInit = (ESMMNGINITPROC)GetProcAddress(pprgGlobal->getesmmanageinstance(),"ESMMngInit");
		if( procESMMngInit != NULL ){
			PANEL_USER_DLL pudData;// = {0};/* MMM *//* delete */
			pudData.setwnd(pprgGlobal->getmessagewindow());
			pudData.setprgGlobal(pprgGlobal);
			procESMMngInit( pprgGlobal->getmessagewindow(), pprgGlobal->getesmmanageinstance(), &pudData );
		}
	}
	// todo 6. 文字列テーブルオープン ↓
	if( PNLGetNsdVersion((void *)pprgGlobal) >= 0x0700 ){	
		PANEL_USER_DLL pudData;
		pudData.setprgGlobal(pprgGlobal);
		if (IPSSOpenContents(&pudData, PANEL_CONTENTS_PROJECT, -1) == -1) {
			TRACE16((":PNLLoadProject: IPSSOpenContents() == -1\n"));
			return 0;
		}
	}
	// todo6 文字列テーブルオープン ↑

	TRACE0(("PNLLoadProject !!\n"));
	return(1);
}

/////////////////////////////////////////////////////////////////////////////
/**
* PNLReleaseProject(プロジェクトの開放)\n
*
* @param	HWND				hWnd		I:ｳｨﾝﾄﾞｳﾊﾝﾄﾞﾙ
* @param	PPANEL_RUN_GLOBAL	pprgGlobal	I:ラン共通外部変数
*
* @return	 NONE
*
* @see PNLCloseProjConfirm
* @todo 1.  2007.07.10 [NSV700]：PROJECTコンテンツテーブルの開放処理追加
*/
void WINAPI PNLReleaseProject(HWND hWnd, PPANEL_RUN_GLOBAL pprgGlobal)
{
	ASSERT(pprgGlobal != NULL);

	// todo1. コンテンツテーブルのクローズ
	if( PNLGetNsdVersion((void *)pprgGlobal) >= 0x0700 ){	
		PANEL_USER_DLL pudData;
		memset(&pudData,0,sizeof(pudData));
		pudData.setprgGlobal(pprgGlobal);
		/// プロジェクトコンテンツ開放
		IPSSCloseContents(&pudData, PANEL_CONTENTS_PROJECT, -1) ;
	}
	//	ロード済みフラグをリセット
	pprgGlobal->setprojectload(0);
	
	//	プロジェクトデータの開放
	FreePanelProjectHeader(pprgGlobal->getprojectdata());
	
	if( pprgGlobal->getesmmanageinstance() != 0 ){
		ESMMNGQUITPROC procESMMngQuit; 				
		procESMMngQuit = (ESMMNGQUITPROC)GetProcAddress(pprgGlobal->getesmmanageinstance(),"ESMMngQuit");
		if( procESMMngQuit != NULL )
			procESMMngQuit();
	}
}

////////////////////////////////////////////////////////////////////////////////
// MODULE   : PNLProjToGlobal
// ABSTRACT : プロジェクトデータを外部データへコピー
// FUNCTION : none
// NOTE     : 
// RETURN   : 
// CREATE   : 98-09-22    普家浩文
// UPDATE   : none
void WINAPI PNLProjToGlobal(PPANEL_RUN_GLOBAL pprgGlobal)
{
	PROJECT_FILE *pprjfileData;				//	プロジェクトデータ
	
	ASSERT(pprgGlobal != NULL);

	pprjfileData = pprgGlobal->getprojectdata() ;
	
	if ( pprjfileData->pnlSystem.wRunWindow == RUN_WINDOW_SCREEN )
	{
		//	全面表示のときはタイトル、メニューは非表示
		pprgGlobal->settitle(0);			//	1:タイトル表示
		pprgGlobal->setmenu(0);			//	1:メニュー表示
	}
	else
	{
		pprgGlobal->setfullscreen(0);	//	1:フルスクリーン
	}
	
	//	共有メモリ点数を転送(現在は0番のPC=自PC)
	pprgGlobal->setcbmin(0, 0);
	pprgGlobal->setcbmax(0, PANEL_OM_DEF_SBSIZE);
	pprgGlobal->setcwmin(0, 0);
	pprgGlobal->setcwmax(0, PANEL_OM_DEF_SWSIZE);
	pprjfileData->pnlSystem.lCBMin = 0;
	pprjfileData->pnlSystem.lCBMax = PANEL_OM_DEF_SBSIZE;
	pprjfileData->pnlSystem.lCWMin = 0;
	pprjfileData->pnlSystem.lCWMax = PANEL_OM_DEF_SWSIZE;
	pprjfileData->pnlSystem.lCB = 0;
	pprjfileData->pnlSystem.lCW = 0;

	TRACE0(("PNLProjToGlobal lCB=[%ld-%ld],LCW=[%ld-%ld] lCB=%ld,lCW=%ld\n",
			pprgGlobal->getcbmin(0), pprgGlobal->getcbmax(0),
			pprgGlobal->getcwmin(0), pprgGlobal->getcwmax(0),
			pprjfileData->pnlSystem.lCB,pprjfileData->pnlSystem.lCW));
	//	共有メモリ通信
											//	メッセージ通信タイムアウト
	pprgGlobal->setmessagecommtime(
		pprjfileData->pnlSystem.ulMsgCommTime * 1000);
											//	メッセージ処理タイムアウト
	pprgGlobal->setmessagetranstime(
		pprjfileData->pnlSystem.ulMsgTrnsTime * 1000);
											//	共有メモリリトライ回数
	pprgGlobal->setretryvsmem(pprjfileData->pnlSystem.ulVsmemRetry);
	if ( pprgGlobal->getretryvsmem() < VSMEM_RETRYMIN )
		pprgGlobal->setretryvsmem(VSMEM_RETRY);
	if ( pprgGlobal->getmessagecommtime() < VSMEM_MSGCOMM_TIMEMIN )
		pprgGlobal->setmessagecommtime(VSMEM_MSGCOMM_TIMEOUT);
	if ( pprgGlobal->getmessagetranstime() < VSMEM_MSGTRNS_TIMEMIN )
		pprgGlobal->setmessagetranstime(VSMEM_MSGTRNS_TIMEOUT);
	
	//	タイマ
	if ( pprgGlobal->getvsmeminterval() < VSMEM_INTERVAL_MIN )
		pprgGlobal->setvsmeminterval(VSMEM_INTERVAL_MIN);
	if ( pprgGlobal->getcomminterval() < VSMEM_COMMINTERVAL_MIN )
		pprgGlobal->setcomminterval(VSMEM_COMMINTERVAL_MIN);

	TRACE0(("PNLProjToGlobal PNLSetCWWord Call add=%ld,value=%ld\n",
			pprjfileData->pnlSystem.lCW + 15, pprjfileData->nSystemCW[15]));
	//  終了指示
	pprgGlobal->setquittype((WORD)pprjfileData->nSystemCW[15]);
}



// MODULE   : PNLCloseProjConfirm
// ABSTRACT : �v���W�F�N�g�̏I���m�F�ƃv���W�F�N�g�I������
// FUNCTION : none
// NOTE     :
// RETURN   : 1:�I��
//            0:�L�����Z��
// CREATE   : 98-09-22    ���ƍ_��
// UPDATE   : none
/**
 * プロジェクト終了処理を行う関数です。\n
 * @param HWND hWnd \n
 *         I: ウィンドウハンドル
 * @param PPANEL_RUN_GLOBAL pprgGlobal \n
 *         I: PANEL用GLOBAL構造体のポインタ
 * @param int nMode \n
 *         I: 0:プロジェクトロード時エラー終了/1:ラン終了時
 * @return int 1:正常終了(プロジェクト未ロード)/0:終了キャンセル
 * @see FrameWndProc(),PNLGetOpenProject()
 * @note 2003.10.23 NSV6:ラン終了処理対応により、再デバッグする
 *		 [NSV640]折れ線グラフ改善編 折れ線グラフグループ情報破棄処理追加
*/
int WINAPI PNLCloseProjConfirm(HWND hWnd, PPANEL_RUN_GLOBAL pprgGlobal, int nMode)
{
	int nPC = 0;
	int nCM = 0;
	int i;
	static void  *pGlobal;						/* 00.11.28 add by Nakata 		*/

	ASSERT(pprgGlobal != NULL);

	if ( pprgGlobal->getprojectload() == 0 )
		return(1);						//	プロジェクト未ロード
	
	if(pprgGlobal->getframewindow() != pprgGlobal->getmessagewindow() || pprgGlobal->getlockquit()){
		return(0);						// 00.7.28 popup windowからmessage box表示中につきキャンセル	
	}
	for(i = 0; i < pprgGlobal->getmaxopen(); i++){
		if ( pprgGlobal->getchildrunwindow(i) && pprgGlobal->getchildrunwindow(i)->getonevent() == 1 && 
			 pprgGlobal->getchildrunwindow(i)->getoninput() == 1 && pprgGlobal->getchildrunwindow(i)->getcursor() != NULL ){
			// テンキーによる入力中に終了要求がきたとき
			if(pprgGlobal->getkeypadwindow()){
				DestroyWindow(pprgGlobal->getkeypadwindow());
				pprgGlobal->setkeypadwindow(NULL);
				pprgGlobal->setonremote(1);
				PostMessage(hWnd, WM_CLOSE, 0, 0L);
				return(0);						//	キャンセル
			}
		}
	}
	if(	pprgGlobal->getdatetimewindow()){
		// 日付時計入力中の時
		DestroyWindow(pprgGlobal->getdatetimewindow());
		pprgGlobal->setdatetimewindow(NULL);
		pprgGlobal->setonremote(1);
		PostMessage(hWnd, WM_CLOSE, 0, 0L);
		return(0);						//	キャンセル
	}
	if ( pprgGlobal->getonerror() == 0 && pprgGlobal->getonremote() == 0 
		 && pprgGlobal->getonerrorend() == 0)
	{
		if ( nMode == 1 )
		{
			pprgGlobal->setonremote(1);
		}
	}
	
	//	ロード中の画面終了
	/* 定周期実行マクロを終わらせる */
	pprgGlobal->setcyclicthreadquit(TRUE);
	/* 定周期実行マクロ(時刻指定)を終わらせる */
	pprgGlobal->settimeeventthreadquit(TRUE);
	short nWcnt;
	for(nWcnt = pprgGlobal->getmaxopen() - 1; nWcnt >= 0; nWcnt--){
		if(pprgGlobal->getchildrunwindow(nWcnt)){
			pGlobal = pprgGlobal;					/* 00.11.28 add by Nakata Sendmessage後にpprgGlobal=NULLとなってしまうので記憶しておく */
			SendMessage(pprgGlobal->getchildrunwindow(nWcnt)->getwnd(),WM_CLOSE,0,0L);
			pprgGlobal = (PPANEL_RUN_GLOBAL)pGlobal;/* 00.11.28 add by Nakata Sendmessage後にpprgGlobal=NULLとなってしまうので記憶しておく */
		}
	}
/* XXX */
	pprgGlobal->setrunwindow(NULL);
	if(pprgGlobal->getprojectdata()->dMacro.nCyclic &&
		pprgGlobal->getprojectdata()->dMacro.data[2][1].ulByteSize > 0 && 
		pprgGlobal->getprojectdata()->dMacro.data[2][1].pBuf){
		/* 定周期実行マクロを終わらせる */
		pprgGlobal->setcyclicthreadquit(TRUE);
		for(i=0;i<50;i++){
			Sleep(100);
			if(!pprgGlobal->getcyclicthreadquit()) break;
		}
	}
	if(pprgGlobal->getprojectdata()->dMacro.nTimeEvent &&
		pprgGlobal->getprojectdata()->dMacro.data[3][1].ulByteSize > 0 && 
		pprgGlobal->getprojectdata()->dMacro.data[3][1].pBuf){
		/* 定周期実行マクロ(時刻指定)を終わらせる */
		pprgGlobal->settimeeventthreadquit(TRUE);
		for(i=0;i<20;i++){
			Sleep(200);
			if(!pprgGlobal->gettimeeventthreadquit()) break;
		}
	}
	if(pprgGlobal->getprojectdata()->dMacro.nUnLoad &&
		pprgGlobal->getprojectdata()->dMacro.data[1][1].ulByteSize > 0 && 
		pprgGlobal->getprojectdata()->dMacro.data[1][1].pBuf){
		/* Project unloadマクロを実行する */
		PANEL_USER_DLL pudData;
		memset(&pudData,0,sizeof(pudData));
		pudData.setprgGlobal(pprgGlobal);
		IPSSCallMacroProgram(&pudData,&pprgGlobal->getprojectdata()->dMacro.data[1][1],-1,-1,IPSS_MACRO_PROJECT_UNLOAD,NULL);
	}
	/* Local memoryを開放 */
	FreeLocalStaticMemory(pprgGlobal);
	PNLFreeSheetData( pprgGlobal );
	
	// Alarm dataの開放
	if(pprgGlobal->isalarmquit()){
		PANEL_USER_DLL pudData;// = {0};/* MMM *//* delete */
		pudData.setprgGlobal(pprgGlobal);
		pprgGlobal->alarmquit(&pudData);
		pprgGlobal->setalarmdata(NULL);
	}
	// Datalogの終了
	PNLEndDatalog(pprgGlobal);
	// Data blockの開放
	if(pprgGlobal->isdblockquit()){
		PANEL_USER_DLL pudData;// = {0};/* MMM *//* delete */
		pudData.setprgGlobal(pprgGlobal);
		pprgGlobal->dblockquit(&pudData);
		pprgGlobal->setdatablockdata(NULL);
	}
	// 操作ログの終了
	if(pprgGlobal->isopelogquit()){
		PANEL_USER_DLL pudData;// = {0};/* MMM *//* delete */
		pudData.setprgGlobal(pprgGlobal);
		pprgGlobal->opelogquit(&pudData);
	}

	// todo 2. Release of NEX Troubleshooter // todo 2. NEXトラブルシュータの開放
	if(pprgGlobal->isnextsquit()){
		PANEL_USER_DLL pudData;
		pudData.setprgGlobal(pprgGlobal);
		pprgGlobal->nextsquit(&pudData);
	}
	///[NSV640] 折れ線グラフ改善
	///折れ線グラフグループ情報の開放
	{
		PANEL_USER_DLL pudData;
		pudData.setprgGlobal( pprgGlobal );
		pprgGlobal->lgraphcmd( &pudData, LGRAPH_COMMAND_QUIT, LGRAPH_NOT_USE, LGRAPH_NOT_USE );
	}
	/*todo 1.[NSV820]*/
	/*ﾃﾞﾊﾞｲｽﾃﾞｰﾀ転送情報の解放*/
	/* Release device data transfer information */
	{
		PANEL_USER_DLL pudData;
		pudData.setprgGlobal(pprgGlobal);
		DevDataTranceQuit(&pudData);
	}
	//	プロジェクトデータの開放
	PNLReleaseProject(hWnd, pprgGlobal);
	
	//	DLLの開放
	PNLReleaseUserDll(pprgGlobal->getdllamountaddr(), pprgGlobal->getdllinfoaddr());
	
	//	CMDLLをクローズ
	PNLCloseCMDll(pprgGlobal, nCM);

	//	共有メモリ読みだしバッファ開放
	PNLReleaseVlinksBuf(pprgGlobal, nPC);
	
	pprgGlobal->setlanguage(0);							//	言語番号
	
	return(1);							//	終了
}


// 00/08/09 add by Naka (S)
//
//  機能     : FGWとの同期中確認
//  
//  機能説明 : FGWとの同期処理に何の画面を表示しているか確認
//  
//  返り値   : 0:通常画面表示 1:起動中画面表示中 2:システムメニュー表示中 3:転送中画面表示中
//  
//  備考     : 起動中画面でｼｽﾃﾑﾒﾆｭｰへ移行したとき、ﾌﾟﾛｺﾝ、ﾃﾞﾊﾞｲｽﾓﾆﾀ、通信ﾃｽﾄへ切り替えないよう
//             にするため使用する
//  
short IPSSGetPanelStatus( void *pHandle )
{
	ASSERT(pHandle != NULL);

	PPANEL_RUN_GLOBAL pprgGlobal = ((PANEL_USER_DLL*)pHandle)->getprgGlobal();
	return(	pprgGlobal->getpanelstatus() );
}
// 00/08/09 add by Naka (E)
