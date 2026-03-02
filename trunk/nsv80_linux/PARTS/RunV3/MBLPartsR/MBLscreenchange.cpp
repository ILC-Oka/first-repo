// @(h) MBLfunc.cpp

// @(s) 
//		マルチボタンランプ部品のメンバ関数群
//		マルチ実行機能関数群を集めたものである。
//

// 作成     2006.07.20 (s.okui)

// 修正履歴
// 2006.07.20 s.okui	新規作成

#include "partscommoninclude.h"
#include "apt2api.h"
#include "ProtUserFuncRun.h"/*[NSV720]2008.2.14*/


#ifndef MAX_COMMENT 
#define MAX_COMMENT 32/*2008.2.14*/
#endif

#include "StructMBLParts.h"
#include "RCDLLH.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif /* OS9000 */

/**
 * MBLAllocScreenChangeの説明 \n
 * 画面切換機能情報の格納領域を確保する \n
 * @param	void*		pHandle \n
 *				I : 部品ハンドル \n
 * @return	void* \n
 *				確保した領域のポインタ \n
 */
void* MBLAllocScreenChange( void* pHandle )
{
	return calloc( 1, sizeof( PANEL_MULTIFUNC_SCREENCHANGE_RUN ) );
}

/**
 * MBLLoadScreenchangeの説明 \n
 * 画面切換機能情報の読出しを行う \n
 * @param void*			pHandle	\n
 *				I : 部品ハンドル \n
 * @param void*			pData \n
 *				I : 確認ダイアログ機能情報 \n
 * @param FILE*			fp \n
 *				I : ファイルポインタ \n
 * @return	long \n
 *			0 : ファイル読み出し成功 \n
 *			1 : ファイル読み出し失敗 \n
 */
long MBLLoadScreenchange( void* pHandle, void* pData, FILE* fp )			
{
	ASSERT(pData != NULL);

	PPANEL_MULTIFUNC_SCREENCHANGE_RUN 	pScreen	= NULL;
	PPANEL_MULTIFUNC_PARTS_RUN 			pMem 	= (PPANEL_MULTIFUNC_PARTS_RUN)IPSSGetMyData(pHandle);

	pScreen = ( PPANEL_MULTIFUNC_SCREENCHANGE_RUN )pData;

	// ファイルから画面切換機能情報取得
#ifdef SH_4
	if (get_PANEL_MULTIFUNC_SCREENCHANGE(pScreen, fp) != 1 ) {
#else /* SH_4 */
	if( MBLLoadStruct( pScreen, sizeof( PANEL_MULTIFUNC_SCREENCHANGE_RUN ), fp ) ){
#endif /* SH_4 */
		return 1;
	}

#ifdef CPU_BIGEND
	// 画面切換機能情報エンディアン変換
	chg_PANEL_MULTIFUNC_SCREENCHANGE(pScreen);
#endif /* CPU_BIGEND */

	pScreen->pPopup = NULL;

	if (pScreen->wAction == 2) {	 // ポップアップメニュー表示
		if (pScreen->addrValue.nType == TYPE_WORD && pScreen->addrValue.data.wData > 0) {
			// メニューあり
			short nSize = pScreen->addrValue.data.wData;
			PPANEL_MULTIFUNC_POPUP_MENU pPopup = (PPANEL_MULTIFUNC_POPUP_MENU)calloc(1, sizeof(PANEL_MULTIFUNC_POPUP_MENU)*pMem->nLang*nSize);
			if (pPopup == NULL) {
				return 1;
			}

			// ポップアップメニュー情報取得
#ifdef SH_4
			if (get_PANEL_MULTIFUNC_POPUP_MENU(pPopup, pMem->nLang*nSize, fp) != 1) {
#else /* SH_4 */
			if( IPSSfread( pPopup, sizeof( PANEL_MULTIFUNC_POPUP_MENU ) * pMem->nLang * nSize, 1, fp ) != 1 ){
#endif /* SH_4 */
				free(pPopup);
				pPopup = NULL;
				return 1;
			}
			
#ifdef CPU_BIGEND
			// ポップアップメニュー情報エンディアン変換
			for( short j = 0; j < pMem->nLang; j++ ){
				for( short k = 0 ; k < nSize; k++ ){
					for( short l = 0; l < PAGE_COMMENT_SIZE; l++ ){
						IPSSChgEndian16( ( short* )&pPopup[ j * nSize + k].szItem[l] );
					}
					IPSSChgEndianAdr( &pPopup[ j * nSize + k].addrValue );
				}
			}
#endif /* CPU_BIGEND */
			pScreen->pPopup = pPopup;
		}
	}
	return 0;
}

/**
 * MBLSetAddressScreenChangeの説明 \n
 * 画面切換機能情報のモニタ処理を行う \n
 * @param	void*		pHandle	\n
 *				I : 部品ハンドル \n
 * @param	void*		pData \n
 *				I : 画面切換機能情報 \n
 * @param	short		nSynchronized \n
 *				I : 同期／非同期 \n
 * @param	short		nType \n
 *				I : 処理種別 \n
 *					0 : モニタ情報作成 \n
 *					1 : モニタ登録 \n
 * @return	NONE \n
 */
void MBLSetAddressScreenChange( void* pHandle, void* pData, short nSynchronized, short nType )
{
	PPANEL_MULTIFUNC_SCREENCHANGE_RUN	pFunc	= NULL;
	
	pFunc	= ( PPANEL_MULTIFUNC_SCREENCHANGE_RUN )pData;

	/* モニタ情報作成 */
	if( nType == 0 ){
		if( pFunc->wAction == MBL_ACTION_INDIRECT ){
			IPSSDeviceAdrCopy2NumDefault( pHandle, &pFunc->numrValue, &pFunc->addrValue );
		}		
		if( !nSynchronized ){
			/* 画面番号通知 */
			if( pFunc->addrNotifyNo.nType == TYPE_LOCAL || IsTagDevice( pFunc->addrNotifyNo.nType ) ){
				//TAG_Deviceは、
				//IPSSDeviceAdr2Local内でエラーの判定処理を行い、
				//エラーメッセージを表示しているためチェックを行わない。
				IPSSDeviceAdrCopy2NumDefault( pHandle, &pFunc->numrNotifyNo, &pFunc->addrNotifyNo );
			}
		}
	/* モニタ登録 */
	}else{
		if( pFunc->wAction == MBL_ACTION_INDIRECT ){
			IPSSDeviceAdr2Local( pHandle, &pFunc->numrValue, &pFunc->addrValue, CHECK_CHANNEL );
		}		
		if( !nSynchronized ){
			/* 画面番号通知 */
			if( pFunc->addrNotifyNo.nType == TYPE_LOCAL || IsTagDevice( pFunc->addrNotifyNo.nType ) ){
				//TAG_Deviceは、
				//IPSSDeviceAdr2Local内でエラーの判定処理を行い、
				//エラーメッセージを表示しているためチェックを行わない。
				IPSSDeviceAdr2Local( pHandle, &pFunc->numrNotifyNo, &pFunc->addrNotifyNo, CHECK_CHANNEL );
			}
		}
	}
}

/**
  MBLFuncScreenChangeの説明 \n
  画面切換を行う \n
  @param	void*		pHandle	\n
 				I : 部品ハンドル \n
  @param	WORD		wType \n
 				I : 動作タイミング \n
  @param	void*		pData \n
 				I : 画面切換機能情報 \n
  @param	short		nSynchronized \n
 				I : 同期／非同期 \n
  @return	MBLRESULT \n
 				実施結果 \n
  @todo 1. 2007.10.15 [NSV700M]ｱﾗｰﾑ・ﾗﾀﾞｰﾓﾆﾀｰ連動対応 \n
  @todo 2. 2008.01.25 [NSV700M]MFがｼｰﾄ上にある場合の制御追加 \n
  @todo 3. 2010.09.27 [NSV850]NEXトラブルシュータ対応
 */
MBLRESULT MBLFuncScreenChange( void* pHandle, WORD wType, void* pData, short nSynchronized )
{
	ASSERT( pData != NULL );

	PPANEL_MULTIFUNC_SCREENCHANGE_RUN	pFunc		= NULL;
	
	short	nPage		= 0;
	WORD	nAction		= 0;
	short	nCurPage	= 0;
	int		iRet		= 0;
	int		nSize		= 0;
	int		i			= 0;
	int		nNoData		= 0;
	int		nCurLang	= 0;
	RECT	rBounds		= { 0 };
	RECT	rFrame		= { 0 };			
	LPCTSTR szItem[MAX_POPUP_MENU] = { 0 };		
	NUM_NUM_RUN numrValue = { 0 };
	TCHAR	szTit[32]	= {0};
	TCHAR	szMes[128]	= {0};

	pFunc = ( PPANEL_MULTIFUNC_SCREENCHANGE_RUN )pData;

	//[NSV820] パスワードキーボード改善: FB79
	if ( IPSSPnlisUsingPWD_POP(pHandle) ){
		return MBL_MULTIFUNC_RESULT( PANEL_FUNCTION_SCREEN, pFunc->wAction, PANEL_ERROR_CANCEL );
	}

	switch( pFunc->wAction ){
	case MBL_ACTION_PAGE:			// 0:指定画面
		nAction = MBL_ACTION_PAGE;
		nPage = pFunc->addrValue.data.wData;
		break;
	case MBL_ACTION_INDIRECT:		// 1:間接指定
		// 間接指定アドレスの値取得
		if( MBLGetMemData( pHandle, &pFunc->addrValue, &pFunc->numrValue, nSynchronized, CHECK_CHANNEL ) < 0 ){
			return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_SCREEN, pFunc->wAction, PANEL_ERROR_READ );			
		}
		nPage = pFunc->numrValue.data.wData;		
		// $SWのBCD／バイナリ対応
		if( IPSSCnvIndirectBcdBin( pHandle, TYPE_PAGENO, CNVTYPE_BCD2BIN, &nPage ) == 0 ){
			return MBL_MULTIFUNC_RESULT( PANEL_FUNCTION_SCREEN, pFunc->wAction, PANEL_ERROR_SCREENCHANGE );
		}
		nAction = MBL_ACTION_PAGE;
		break;
	case MBL_ACTION_PAGE_LIST:		// 2:ポップアップページ選択形式
		{			
			nCurLang = IPSSGetCurrentLanguage( pHandle );
			nSize = pFunc->addrValue.data.wData;
			if( nSize <= 0 ){
				return MBL_MULTIFUNC_RESULT( PANEL_FUNCTION_SCREEN, pFunc->wAction, PANEL_ERROR_CANCEL );
			}

			IPSSGetMyRect( pHandle, &rBounds );
			IPSSGetMyFrame( pHandle, &rFrame );
			for( i = 0; i < nSize; i++ ){
				szItem[i] = ( LPCTSTR )&pFunc->pPopup[i + nCurLang * nSize].szItem[0];
			}
			iRet = IPSSPopUpMenu( pHandle, nSize, pFunc->nDirection, szItem, &rBounds, &rFrame );
			if( iRet < 0 ){ 
				return MBL_MULTIFUNC_RESULT( PANEL_FUNCTION_SCREEN, pFunc->wAction, PANEL_ERROR_SCREENCHANGE );
			}

			nPage = pFunc->pPopup[iRet + nCurLang * nSize].addrValue.data.wData;	// 選ばれたページ番号
			nAction = MBL_ACTION_PAGE;
		}
		break;
	case MBL_ACTION_PREV:			// 3:操作画面戻す
		nAction = MBL_ACTION_PREV;
		nPage = 0;
		break;
	case MBL_ACTION_NEXT:			// 4:操作画面進める
		nAction = MBL_ACTION_NEXT;
		nPage = 0;
		break;
	case MBL_ACTION_NEXT_PAGE:		// 5:次ページ
		nAction = 9;
		nPage = 0;
		break;
	case MBL_ACTION_PREV_PAGE:		// 6:前ページ
		nAction = 10;
		nPage = 0;
		break;	
	case MBL_SYS_MENU_PAGE:			// 4002:システムメニュ初期画面
		nAction = 0;
		nPage = MBL_SYS_MENU_PAGE;
		break;	
	//[NSV720]2008.1.29
	case MBL_SYS_OPE_LOG1:			// 4013:操作ログ画面（発生順）
#ifdef _LINUX
		Refresh_Sysmem();				// まずはクリア
		//一時ファイル作成処理
		MakOpeTxt( 0, NULL, (void*)( ( PPANEL_USER_DLL )pHandle )->getprgGlobal() );
#endif
		nAction = 0;
		nPage = MBL_SYS_OPE_LOG1;
		break;	
	//[NSV720]2008.1.29
	case MBL_SYS_OPE_LOG2:			// 4014:操作ログ画面（頻度順）
#ifdef _LINUX
		Refresh_Sysmem();				// まずはクリア
		//一時ファイル作成処理
		MakOpeTxt( 1, NULL, (void*)( ( PPANEL_USER_DLL )pHandle )->getprgGlobal() );
#endif
		nAction = 0;
		nPage = MBL_SYS_OPE_LOG2;
		break;	
	case MBL_SYS_SWITCHBOX:			// 4035:スチッチボックス
//========================================
// [NSV3 Porting] prevent from SWITCH BOX	
//========================================
#ifdef _LINUX
		return 0;
#else
		nAction = 0;
		nPage = MBL_SYS_SWITCHBOX;
#ifdef _LINUX
		if( Dm_Init( 1, nPage ) != 1 ) {
			LoadString( IPSSGetDefaultResourceInstance( pHandle ), IDS_APPNAME, szTit, sizeof(szTit) );
			LoadString( IPSSGetDefaultResourceInstance( pHandle ), IDS_DMON_SWBOXERR, szMes, sizeof(szMes) );
			IPSSMessageBox(pHandle, szMes, szTit, MB_OK|MB_ICONEXCLAMATION);
			return MBL_MULTIFUNC_RESULT( PANEL_FUNCTION_SCREEN, pFunc->wAction, PANEL_ERROR_SCREENCHANGE );
		}
#endif
#endif /*LINUX*/
		break;	
	case MBL_SYS_CAPTUREDISP:		// 4029:ビデオキャプチャー
		nAction = 0;
		nPage = MBL_SYS_CAPTUREDISP;
		
#ifdef _LINUX
		if( VideoCap_Init( pHandle, 0 ) != 1 ) {
			return MBL_MULTIFUNC_RESULT( PANEL_FUNCTION_SCREEN, pFunc->wAction, PANEL_ERROR_SCREENCHANGE );
		}
#endif
		break;	
	case MBL_SYS_TROUBLE:			// 4402:トラブルシュータ
		if( getNSJ() ){
			nAction = 0;
			nPage = MBL_SYS_TROUBLE;
		} else {
			return MBL_MULTIFUNC_RESULT( PANEL_FUNCTION_SCREEN, pFunc->wAction, PANEL_ERROR_SCREENCHANGE );
		}
		break;
	case MBL_SYS_LADDERMONITOR:		// 4036:ラダーモニタ機能
		//todo 1. 2007.10.15 >>
		{
			//QVGAﾁｪｯｸ
			BOOL bIsQVGA = IPSSIsQVGA();
			if (bIsQVGA) {
				//QVGA(NS5,NSHの場合は無処理)
				return MBL_MULTIFUNC_RESULT(PANEL_FUNCTION_SCREEN, pFunc->wAction, PANEL_ERROR_SCREENCHANGE);
			}
			//選択ｱﾗｰﾑ情報ﾁｪｯｸ
			short	nID = 0;
			nID = IPSSGetAlarmMentenancePartsID(pHandle);
			if (0 > nID) {
				//ｴﾗｰ
				if (-1 == nID) {
					//ｴﾗｰのため無処理
					return MBL_MULTIFUNC_RESULT(PANEL_FUNCTION_SCREEN, pFunc->wAction, PANEL_ERROR_SCREENCHANGE);
				}
				//選択ｱﾗｰﾑ情報が他画面のものの場合
				else {
					//選択ｱﾗｰﾑ情報初期化
					IPSSResetAlarmMentenanceInfo(pHandle);
					//ｾｯﾄされている情報が他画面のもののため、同一画面上のｱﾗｰﾑ部品に選択ｱﾗｰﾑ情報を設定させる
					IPSSSetAlarmInfoAlmHist(pHandle);
				}
			}
			else {
				/*todo 2. 2008.1.25 [NSV700M]*/
				/*自分がｼｰﾄ上かﾁｪｯｸ*/
				if (IPSSGetPartsInMaster(pHandle)) {
					//シート上のため、選択ｱﾗｰﾑ情報初期化
					IPSSResetAlarmMentenanceInfo(pHandle);
				}
				else {
					/*ﾌﾚｰﾑ内で表示中か、ｼｰﾄのものかﾁｪｯｸ*/
					BOOL	bRet = FALSE;
					bRet = IPSSIsIndicateParts(pHandle, (WORD)nID);
					if (!bRet) {
						//非表示、シート上のため、選択ｱﾗｰﾑ情報初期化
						IPSSResetAlarmMentenanceInfo(pHandle);
					}
				}
			}
			//画面切換実施
			nAction = 0;
			nPage = MBL_SYS_LADDERMONITOR;
		}
		//todo 1. 2007.10.15 <<
		break;	
	case MBL_SYS_PROCON_CS:			// 4037:プロコン機能(CS)
//====================================
// [NSV3 Porting] prevent from PROCON
//====================================
#ifdef _LINUX
		return 0;
#else
		nAction = 0;
		nPage = MBL_SYS_PROCON_CS;
#endif /*LINUX*/
		break;	
	case MBL_SYS_PROCON_C:			// 4038:プロコン機能(C)
//====================================
// [NSV3 Porting] prevent from PROCON
//====================================
#ifdef _LINUX
		return 0;
#else
		nAction = 0;
		nPage = MBL_SYS_PROCON_C;
#endif /*LINUX*/
		break;	
	case MBL_SYS_DATATRACE:			// 4501:データトレース機能
		nAction = 0;
		nPage = MBL_SYS_DATATRACE;
		if( IPSSPrepareSysPage(pHandle, (short)nPage, CHG_SYSMENU_CMDBTN) < 0 ) {
			LoadString( 0, IDS_PROJECT_ERR, szMes, sizeof(szMes) );
			LoadString( 0, IDS_APPNAME, szTit, sizeof(szTit) );
			IPSSMessageBox(pHandle, szMes, szTit, MB_OK|MB_ICONEXCLAMATION);
			return MBL_MULTIFUNC_RESULT( PANEL_FUNCTION_SCREEN, pFunc->wAction, PANEL_ERROR_SCREENCHANGE );
		}
		break;

	// todo 3.
	case MBL_SYS_NEX_TS_USER_ERROR:				// 4508:トラブルシュータ機能(ユーザ異常)
	case MBL_SYS_NEX_TS_USER_LOG:				// 4509:トラブルシュータ機能(ユーザイベントログ)
	case MBL_SYS_NEX_TS_CTRL_ERROR_MODULE:		// 4510:トラブルシュータ機能(コントローラ異常機能モジュール)
	case MBL_SYS_NEX_TS_CTRL_LOG:				// 4511:トラブルシュータ機能(コントローライベントログ)
	case MBL_SYS_NEX_TS_USER_ERROR_NODE:		// 4512:トラブルシュータ機能(ユーザ異常ノード一覧)
		{
			/* 設定されたホストがNEXかチェックを行う。 */
			HOST_RUN hostData = {0};
			PNLLDGetHostRunData( pFunc->addrValue.data.wData, &hostData );
			if( hostData.wTarget != PLC_TYPE_NJ ){
				break;
			}
		}
		nAction = 0;
		nPage = pFunc->wAction;
		if( IPSSPrepareSysPage(pHandle, (short)nPage, CHG_SYSMENU_CMDBTN) < 0 ) {
			LoadString( 0, IDS_PROJECT_ERR, szMes, sizeof(szMes) );
			LoadString( 0, IDS_APPNAME, szTit, sizeof(szTit) );
			IPSSMessageBox( pHandle, szMes, szTit, MB_OK|MB_ICONEXCLAMATION );
			return MBL_MULTIFUNC_RESULT( PANEL_FUNCTION_SCREEN, pFunc->wAction, PANEL_ERROR_SCREENCHANGE );
		}
		// TS接続先ホストIDのセット
		IPSSSetConnectTSHostNo( pHandle, pFunc->addrValue.data.wData );
		break;

	default:
		printf("MBLFuncScreenChange 未サポート(wAction=%d)\n",pFunc->wAction);
		break;
	}
//printf("IPSSPnlCommandButton\n");

	// 画面切換
	nCurPage = IPSSPnlCommandButton( pHandle, nAction, ( int )nPage );
	if( nCurPage < 0 ){
		if( pFunc->wAction == MBL_SYS_CAPTUREDISP ) {
			VideoCap_Quit( pHandle );
		}
		return MBL_MULTIFUNC_RESULT( PANEL_FUNCTION_SCREEN, pFunc->wAction, PANEL_ERROR_SCREENCHANGE );
	}
//printf("nCurPage =%ld\n", nCurPage);

	/* 画面番号通知 */
	if( IPSSIsWordAddressNum( &pFunc->addrNotifyNo ) ){
		// $SWのBCD／バイナリ対応
		IPSSCnvIndirectBcdBin( pHandle, TYPE_PAGENO, CNVTYPE_BIN2BCD, &nCurPage );
		//	現在のページ番号書き込み実施
		memcpy( &numrValue, &pFunc->numrNotifyNo, sizeof( NUM_NUM_RUN ) );
		numrValue.data.wData = nCurPage;
		if( MBLSetMemData( pHandle, &pFunc->addrNotifyNo, &numrValue, nSynchronized, CHECK_CHANNEL ) < 0 ){
			return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_SCREEN, pFunc->wAction, PANEL_ERROR_WRITE );
		}
	}
//printf("Exit MBLSC\n");

	return MBL_MULTIFUNC_RESULT( PANEL_FUNCTION_SCREEN, pFunc->wAction, nCurPage );
}

/**
 * MBLFreeScreenChangeの説明 \n
 * 画面切換機能情報の破棄を行う \n
 * @param	void*	pHandle	\n
 *				I : 部品ハンドル \n
 * @param	void*	pData \n
 *				I : 画面切換機能情報 \n
 * @return	NONE \n
 */
void MBLFreeScreenChange( void* pHandle, void* pData )
{
	PPANEL_MULTIFUNC_SCREENCHANGE_RUN	pFunc = NULL;
	
	pFunc = ( PPANEL_MULTIFUNC_SCREENCHANGE_RUN )pData;

	MBL_MEM_FREE( pFunc->pPopup );	
}

/**
 * MBLCommandScreenChangeの説明 \n
 * 画面切換機能に対する要求処理 \n
 * @param	void*	pHandle	\n
 *				I : 部品ハンドル \n
 * @param	void*	pData \n
 *				I : ビットセット機能情報 \n
 * @param	WORD	wCommand \n
 *				I : 要求種別 \n
 * @param	void*	pParam \n
 *				I : 付加情報 \n
 * @param	void*	pResult \n
 *				O : 結果 \n
 * @param	short		nSynchronized \n
 *				I : 同期／非同期 \n
 * @return	MBLRESULT \n
 *				実施結果
 */
MBLRESULT MBLCommandScreenChange( void* pHandle, void* pData, WORD wCommand, void* pParam, void* pResult, short nSynchronized)
{
	PPANEL_MULTIFUNC_SCREENCHANGE_RUN	pFunc		= NULL;

	pFunc = ( PPANEL_MULTIFUNC_SCREENCHANGE_RUN )pData;

	/* 引数チェック */
	if( !pHandle || !pFunc ){
		return MBL_MULTIFUNC_ERROR( PANEL_FUNCTION_SCREEN, 0, PANEL_ERROR_BUG );
	}

	switch( wCommand ){
	case MBL_COMMAND_GETACTION:
		/// 非同期の場合のみモニタ値を取得しておく
		if ( nSynchronized==0 ) {
			switch( pFunc->wAction ){
			case MBL_ACTION_INDIRECT:		// 1:間接指定
				MBLGetMemData( pHandle, &pFunc->addrValue, &pFunc->numrValue, nSynchronized, CHECK_CHANNEL ) ;
				break;
			default:
				break;
			}
		}
		break;
	case MBL_COMMAND_SETACTION:
		break;
	default:
		break;
	}
	
	return MBL_MULTIFUNC_RESULT( PANEL_FUNCTION_SCREEN, pFunc->wAction, 0 );
}
