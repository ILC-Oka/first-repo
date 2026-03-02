//	@(h) OnEvent.cpp

// @(s)
//		Command ﾎﾞﾀﾝ部品のﾒﾝﾊﾞ関数群
//		本ファイルはINTAPANEL RUNの
//		Commandﾎﾞﾀﾝ部品に関するOnEvent関数群を集めたものである。
//

// 修正履歴
// 2000.09.04 K.Konomi ﾍﾟｰｼﾞ切換はOff eventで実行するように修正
// 2001.07.30 T.Shimizu ビデオ制御機能追加
//
//

#include "partscommoninclude.h"
#include "StructCmdBtn.h"
#include "CmdBtnRun.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

#define	SYS_MENU_PAGE		4002	/* APTシステムメニュー遷移時の画面番号 2000.10.11 */
#define	SYS_SWITCHBOX		4035	/* SwitchBox遷移時の画面番号           2002.09.20 */
#define	SYS_CAPTUREDISP		4029	/* キャプチャデータ遷移時の画面番号    2004.04.05 */
#define	SYS_TROUBLESHOOT	4402	/* NSJトラブルシューターの画面番号     2005.03.25 */
#ifdef _LINUX
void SetSampleDisp(	void *, short, short, short );
int  Dm_Init( short, short );
short VideoCap_Init( void* pHandle, short nPage );
short VideoCap_Quit( void* pHandle );
#endif

#define CMDBTN_PRINT   0  ///< エラー情報出力用
#if CMDBTN_PRINT
#define CMDBTN_TRACE printf
#else
#define CMDBTN_TRACE noFunc
#endif

/* [NSV6606] リトライ中に同期読み書きを行うと、ロック状態になる件対策 2006.11.25  */
#include "nsconst.h"
int WINAPI PNLStartMonitorControl(void *pHandle, int nMonFlag );
int WINAPI PNLStopMonitorControl(void *pHandle, int nMonFlag );

/////////////////////////////////////////////////////////////////////////////
/**
* ｺﾏﾝﾄﾞﾎﾞﾀﾝにVideo制御-視覚ｾﾝｻｰｺﾝﾄﾛｰﾙ-SHIFTが設定されているかﾁｪｯｸ\n
*
* @param	PPANEL_BUTTON3_RUN	partsData	I : 部品ハンドル \n
*
* @return	TRUE	:設定
*			FALSE	:別設定
*
* @see	EventParts
*
* @note		2008-09-06 NSV810 NS15対応ｼｽﾃﾑﾒﾆｭｰ　ｺﾏﾝﾄﾞﾎﾞﾀﾝのｵﾙﾀﾈｰﾄ化のため作成
*/
static	BOOL	IsVideoShiftSetting(PPANEL_BUTTON3_RUN partsData)
{
	if (NULL != partsData) {
		if (SPBUTTON_ACTION_VIDEO_OUTPUT == partsData->nAction) {
			if (VIDEO_CNS_SHIFT == partsData->func.VideoCtrl.nOption1) {
				return(TRUE);
			}
		}
	}
	return(FALSE);
}

/////////////////////////////////////////////////////////////////////////////
/**
* コマンドボタンで必要なイベント処理実施\n
*
* @param	void	*pHandle	I : 部品ハンドル
* @param	int		wParam		I : IPPIメッセージ番号
* @param	void	*lParam		I : メッセージのパラメータ格納エリア
* @param	void	*pResult	O : 結果格納エリア\n
*								[wParam=IPPI_EVENT_PRECHECK]\n
*								  1:イベント処理する\n
*								 11:イベント処理する・タッチ音off\n
*								[wParam=IPPI_EVENT_PRECHECK以外]\n
*								  0:正常終了\n
*								 -1:パスワードNG\n
*
* @return	BOOL : 常にTRUE
*
* @see	PBC_IPPIOnEvent
*
* @todo 1. 2001.12.27 del by S.Nakata : 以下の処理入れるとロックする（原因不明：不安要素）
* @todo 2. 2003.11.19 NSV6:ON残り対策(IPPI_EVENT_PAGECHANGE/IPPI_EVENT_FRAMECHANGE/IPPI_EVENT_COMPULSIVEOFFｲﾍﾞﾝﾄ要求対応)
* @todo 3. 2003.11.25 NSV6:ON残り対策(Ver4で一旦仕様削除したON/OFF色表示復活)
* @todo 4. 2003.12.10 NSV6:ON残り対策(OFF時ﾏｸﾛでｴﾗｰが発生した場合凹状態を戻して抜ける)
* @todo 5. 2007.11.06 [NSV700E] DF1且つSTｱﾄﾞﾚｽの場合ﾓﾆﾀの先頭は文字列長が入るため考慮する
* @todo 6. 2008.09.06 [NSV810] NS15対応ｼｽﾃﾑﾒﾆｭｰ SHIFTｷｰのｵﾙﾀﾈｰﾄ化対応
*
* @note		2003-07-11 NSV50:制御フラグのA/B接点対応\n
* 			2004-01-26 NSV51:視覚センサーコンソール出力でOFFイベントも処理するように変更\n
* 			2004-04-26 NSV60:BCD／BIN対応 \n
* 			2004-06-21 NSV62:データブロック操作処理追加 \n
* 			2005-03-22 NSV70:[NSJ]トラブルシュータ画面への切り換えに対応 \n
* 			2005.12.02 [NSV660] ﾛｸﾞｱｳﾄ機能処理を追加する。
*/
#ifdef _LINUX
static BOOL EventParts(
#else
BOOL EventParts(
#endif
	void* pHandle,	//(i)部品ハンドル
	int wParam,		//(i)メッセージ番号
	void* lParam,	//(i)メッセージのパラメータ格納エリア
	void* pResult)	//(o)結果格納エリア
{
	PPANEL_BUTTON3_RUN partsData;
	void* pMem;
	pMem = IPSSGetMyData(pHandle);
	partsData = (PPANEL_BUTTON3_RUN)pMem;
	short nPassword;
	RECT rBounds, rectFrame;
	ULONG ulTemp = 0;
	WORD wOffNoWrite=0;
	long *lRet;
	short nPage,nCurPage;
	short nret;					/* 間接指定ページ取得チェック用 2000.11.29 */
	int iRet;
	BOOL fPageWrite;
	AGSWINDOW_SYS *agsGS = NULL;
	short nAction;
	short nCode[2];
	short *nBuffer = NULL;
	void *pData;

	#ifdef	 _LINUX
	static void *pHandle1;		// 00.10.9 K.Konomi Password入力後に値がずれるので記憶しておく
	static int wParam1;			// 00.10.9 K.Konomi Password入力後に値がずれるので記憶しておく
	RECT rDraw;					// 押下時描画範囲
	rect rClip;					// 押下時クリップ範囲
	#else
	BOOL bOffDisp = FALSE;	// 00.12.18 K.Konomi OFF表示処理追加
	#endif
	// 00.9.4 K.Konomi ﾍﾟｰｼﾞ切換をOff eventにする
	short bPageChange;
#ifdef	NB_V1
	int	wParamTemp = 0;
#endif

	if(partsData->nAction==SPBUTTON_ACTION_PAGE || partsData->nAction==SPBUTTON_ACTION_PREV ||
		partsData->nAction==SPBUTTON_ACTION_NEXT || partsData->nAction==SPBUTTON_ACTION_SYSMENU ||	// 00.9.10 K.Konomi system menu切換もoff eventに
		partsData->nAction==SPBUTTON_ACTION_POPUP ){		//  00.9.27 K.Konomi popup制御もoff eventに
		bPageChange = TRUE;
	} else {
		bPageChange = FALSE;
	}

	lRet = (long *)pResult;
	*lRet = 0;

	if(!partsData->nCommOK){			// 00.8.10 通信後にイベントを有効にするため
		return TRUE;
	}

	//	入力許可を確認
	if ( IPSSIsNumrDisp(&partsData->numrCtrlParts) == 0){
		return TRUE;									//	無効時
	}

	//  NSV5:制御フラグＢ接対応
	if ( IPSSIsCtrlFlag(&partsData->numrCtrlInput,partsData->nIndirectInput) == 0 ){
		if( wParam==IPPI_EVENT_COMPULSIVEOFF ){			// 強制OFFは入力禁止でも可
			;
		}else{
			return TRUE;								//	入力禁止中
		}
	}

	if(wParam == IPPI_EVENT_PRECHECK){

		#ifdef _LINUX
		/* タッチ音を鳴らさない指定のチェック 2003.02.25 */
		if( partsData->bTouchBeepOff ){
			*lRet = PRECHECK_BEEPOFF;
		} else {
			*lRet = 1;
		}
		#else
		*lRet = 1;
		#endif

		return TRUE;		// 入力は受け付ける時
	}
	/// todo 2.ON残り対策 強制OFFの場合ｽﾃｰﾀｽをOFFにする
	switch(wParam) {
	case IPPI_EVENT_FRAMECHANGE:			// フレーム切り替え発生
	case IPPI_EVENT_PAGECHANGE:				// ページ切り替え発生

	#ifdef _LINUX
	case IPPI_EVENT_COMPULSIVEOFF:			// 強制OFFイベント発生
	#endif

		/*todo 6. [NSV810]SHIFTｷｰのｵﾙﾀﾈｰﾄ化対応*/
		if (IPSSIsAnalogTouchPanel() && IsVideoShiftSetting(partsData)) {	/*SHIFTｷｰ設定でｱﾅﾛｸﾞﾀｯﾁﾊﾟﾈﾙなら*/
			;	/*ｵﾙﾀﾈｰﾄのため無処理*/
		}
		else {
			if( partsData->nState ){
				partsData->nState = 0;		        // 0:ボタンOFF状態にする
				partsData->nChanged = 1;	        // ボタンＯＦＦを表示させる
			}
		}
		return TRUE;
		
	default:
		break;
	}



	//	パスワード確認
	// 00.9.4 K.Konomi ﾍﾟｰｼﾞ切換をOff eventにする
	if ( (wParam == IPPI_EVENT_MOUSE_ON  && !bPageChange)
	||	 (wParam == IPPI_EVENT_MOUSE_OFF &&  bPageChange)
	||   (wParam == IPPI_EVENT_HOT_KEY) )
	{
		nPassword = partsData->nPassword;
		if( IPSSPasswordStringCheck( pHandle, nPassword ) == 1 ){
			//	パスワードも登録がある
			IPSSGetMyRect( pHandle, &rBounds );
			IPSSGetMyFrame( pHandle, &rectFrame );

			#ifdef _LINUX		// 00.10.9 K.Konomi Password入力後に値がずれるので記憶しておく
			pHandle1 = pHandle;
			wParam1 = wParam;
			#endif

			if ( IPSSInputPassword(pHandle,	nPassword, &rBounds, &rectFrame) != 1 ){

				#ifdef _LINUX
				lRet = (long *)pResult;	// 00.10.9 K.Konomi Password入力後に値がずれるのでset
				#endif

				*lRet = -1;

				#ifdef	 _LINUX
				pHandle = pHandle1;	// 00.10.9 K.Konomi Password入力後に値がずれるのでset
				wParam = wParam1;

				/* APT20-236: partsDataをセットしていないと落ちるので再度生かす  2002.01.30 木村 */
                // todo 1
				partsData = (PPANEL_BUTTON3_RUN)IPSSGetMyData(pHandle);
				#endif

				// 00.9.30 K.Konomi 強制的にOFF表示する
				partsData->nState = 0;				// ﾊﾟｽﾜｰﾄﾞ間違えは、OFFにしておく
				if(partsData->nFrameOnOff == 0){	// 枠凹凸切り換え間接指定無し
					//  NSV5:制御フラグＢ接対応
					if ( IPSSIsNumrDisp(&partsData->numrCtrlParts) == 1 &&
						 IPSSIsCtrlFlag(&partsData->numrCtrlDisp,partsData->nIndirectDisp) == 1 ){
						IPSSGenifaGetAgs( pHandle, &agsGS );
						IPSSGetMyRect( pHandle, &rBounds );
						IPSSGetMyFrame( pHandle, &rectFrame );
						/* DB6077:丸型の場合は周辺を埋めるために背景も描画する */
						if( ( partsData->nType == BUTTON_TYPE_OVAL ) ||
							( ( partsData->nType == BUTTON_TYPE_IMAGE ) && ( !partsData->nOutlineSize ) && ( !partsData->nOutline ) ) ){
							IPSSDispBack( pHandle, &rBounds, &rectFrame );
						}
						IPSSDispAllPageRect(pHandle,  &rBounds, &rectFrame,0);
					}
				}
				return TRUE;						//	パスワード間違え
			}

			#ifdef _LINUX		// 00.10.9 K.Konomi Password入力後に値がずれるのでset
			pHandle = pHandle1;
			wParam = wParam1;
			/* APT20-236: partsDataをセットしていないと落ちるので再度生かす  2002.01.30 木村 */
            // todo 1
			partsData = (PPANEL_BUTTON3_RUN)IPSSGetMyData(pHandle);
            // todo 1
			#endif
		}
	}

	/* 画面切替改善：非表示部品の場合は表示変更を不要とする 2002.10.10 */
	/* パスワード入力画面を表示した時にちらつかないようにパスワード入力後に移動した */
	//  NSV5:制御フラグＢ接対応
	if( IPSSIsCtrlFlag(&partsData->numrCtrlDisp,partsData->nIndirectDisp) == 1 ){
		partsData->nChanged = 1;	        // ボタンＯＦＦを表示させる
	}



	//[ﾕｰｻﾞ関数]:ライブラリ
	if(partsData->szLibName[0]){
		iRet = 1;

		#ifdef _LINUX
		TRACE1(("PBC : UserFunc Event\n"));
		#endif

		IPSSSetMyExUsrData( pHandle , partsData->dwUserDataSize , partsData->pvUserData );
		switch(wParam){
		case IPPI_EVENT_MOUSE_ON:
			iRet = IPSSCallUserDllFunc(pHandle,IPPI_DLL_ON_EVENT,(TCHAR *)partsData->szLibName,0);
			break;
		case IPPI_EVENT_MOUSE_OFF:
			iRet = IPSSCallUserDllFunc(pHandle,IPPI_DLL_OFF_EVENT,(TCHAR *)partsData->szLibName,0);
			break;
		case IPPI_EVENT_HOT_KEY:
			iRet = IPSSCallUserDllFunc(pHandle,IPPI_DLL_KEY_EVENT,(TCHAR *)partsData->szLibName,0);
			break;
		}
		if(iRet != 1){
			return TRUE;
		}
	}



	/// ON/OFF時マクロ処理実行
	/* APT20-237: 上の処理に合わせる　ページ替えの場合はマウスオフで実行  2002.02.1 木村　(S) */
	// NSV660:ﾛｸﾞｱｳﾄ機能であれば、ﾍﾟｰｼﾞ切替ﾌﾗｸﾞをOff時にせずに独自でOff時処理する
	// partsData->nAction2に値がセットされたとき、partsData->nActionが0になり画面切替のｱｸｼｮﾝ番号と同じ
	// となりすべて画面切替ｱｸｼｮﾝとなってしまう
	// ※ﾃﾞｰﾀﾌﾞﾛｯｸ操作は、既に画面切替動作となってしまっているため保留。
	if( SPBUTTON_ACTION_LOGOUT == partsData->nAction2 ){		// ﾛｸﾞｱｳﾄ操作
		bPageChange = FALSE;	// ON時は、ON時ｱｸｼｮﾝのものを動作させる
	}

	if ( (wParam == IPPI_EVENT_MOUSE_ON  && !bPageChange)
	||	 (wParam == IPPI_EVENT_MOUSE_OFF &&  bPageChange)
	||	 (wParam == IPPI_EVENT_HOT_KEY)
	){
		if(partsData->nMacroOn && partsData->dMacro[0][1].ulByteSize > 0){	// 2000.2.15
			iRet = IPSSCallMacroProgram(pHandle,&partsData->dMacro[0][1],0,0,IPSS_MACRO_CLICK_ON,NULL);
			if(iRet != 0){
				/// todo 4. ON残り対策 2005.11.01:[NSV6243A]PLCﾃﾞｰﾀﾄﾚｰｽDEBUG時に発見
				partsData->nState = 0;		        //  0:ボタンOFF状態(ラン)
				partsData->nChanged = 1;
				return TRUE;
			}
		}
	} else if (wParam == IPPI_EVENT_MOUSE_OFF){
		if(partsData->nMacroOff && partsData->dMacro[1][1].ulByteSize > 0){	// 2000.2.15
			iRet = IPSSCallMacroProgram(pHandle,&partsData->dMacro[1][1],0,0,IPSS_MACRO_CLICK_OFF,NULL);
			if(iRet != 0){
				///todo 4. ON残り対策

				#ifdef _LINUX
				partsData->nState = 0;		        //  0:ボタンOFF状態(ラン)
				partsData->nChanged = 1;

				#else

				partsData->nState = 0;		        //  1:ボタンON状態(ラン)
				if(partsData->nFrameOnOff == 0){	// 枠凹凸切り換え間接指定無し
					if ( IPSSIsNumrDisp(&partsData->numrCtrlParts) == 1
						&& IPSSIsNumrDisp(&partsData->numrCtrlDisp) == 1 ){
						IPSSGenifaGetAgs( pHandle, &agsGS );
						IPSSGetMyRect( pHandle, &rBounds );
						IPSSGetMyFrame( pHandle, &rectFrame );
						IPSSDispAllPageRect(pHandle,  &rBounds, &rectFrame,0);
					}
				}
				#endif

				return TRUE;
			}
		}
	}



	//	マウスイベントなら再描画
	//	キーイベントは表示上無視
	if ( wParam == IPPI_EVENT_MOUSE_ON || wParam == IPPI_EVENT_MOUSE_OFF){
		/*todo 6. [NSV810]SHIFTｷｰのｵﾙﾀﾈｰﾄ化対応*/
		if( wParam == IPPI_EVENT_MOUSE_ON ) {
			if (IPSSIsAnalogTouchPanel() && IsVideoShiftSetting(partsData)) {	/*SHIFTｷｰ設定でｱﾅﾛｸﾞﾀｯﾁﾊﾟﾈﾙなら*/
				if (1 == partsData->nState) {		/*ONならOFF、OFFならONにする*/
					partsData->nState = 0;
				}else{
					partsData->nState = 1;
				}
			}
			else {
				partsData->nState = 1;		        //  1:ボタンON状態(ラン)
			}
		} else if( wParam == IPPI_EVENT_MOUSE_OFF ) {
			if (IPSSIsAnalogTouchPanel() && IsVideoShiftSetting(partsData)) {	/*SHIFTｷｰ設定でｱﾅﾛｸﾞﾀｯﾁﾊﾟﾈﾙなら*/
				return(TRUE);						/*MOUSE_OFFは何も処理しない*/
			}
			partsData->nState = 0;		        //  1:ボタンON状態(ラン)
		}
		if(partsData->nFrameOnOff == 0){	// 枠凹凸切り換え間接指定無し
			//  NSV5:制御フラグＢ接対応
			if ( IPSSIsNumrDisp(&partsData->numrCtrlParts) == 1
			&&	 IPSSIsCtrlFlag(&partsData->numrCtrlDisp,partsData->nIndirectDisp) == 1 ){
				IPSSGenifaGetAgs( pHandle, &agsGS );
				IPSSGetMyRect( pHandle, &rBounds );
				IPSSGetMyFrame( pHandle, &rectFrame );

				 #ifdef _LINUX
				/* NSV6:タッチした時に押下状態を示すために再描画を行う     */
				IPSSOffsetRect( &rBounds, &rDraw, &rectFrame );
				set_rect( &rClip, rDraw.left, rDraw.top, rDraw.right, rDraw.bottom );
				clip_rect( agsGS, &rClip );
				GsLockDctx( agsGS, 1, rDraw.left, rDraw.top, rDraw.right-rDraw.left, rDraw.bottom-rDraw.top );
				/* DB6077:丸型の場合は周辺を埋めるために背景も描画する */
				if( ( partsData->nType == BUTTON_TYPE_OVAL ) ||
					( ( partsData->nType == BUTTON_TYPE_IMAGE ) && ( !partsData->nOutlineSize ) && ( !partsData->nOutline ) ) ){
					IPSSDispBack( pHandle, &rBounds, &rectFrame );
				}
				#endif

				IPSSDispAllPageRect(pHandle,  &rBounds, &rectFrame,0);

				#ifdef _LINUX
				GsUnlockDctx( agsGS );
				#endif
			}
		}
	}



	// 00.9.4 K.Konomi ﾍﾟｰｼﾞ切換をOff eventにする
	// NSV660:ﾛｸﾞｱｳﾄ機能であれば、Off時処理する
	// partsData->nAction2に値がセットされたとき、partsData->nActionが0になり画面切替のｱｸｼｮﾝ番号と同じ
	// となりすべて画面切替ｱｸｼｮﾝとなってしまう
	// ※ﾃﾞｰﾀﾌﾞﾛｯｸ操作は、既に画面切替動作となってしまっているため保留。
	if( SPBUTTON_ACTION_LOGOUT == partsData->nAction2 ){		// ﾛｸﾞｱｳﾄ操作
		bPageChange = TRUE;	// OFF時に動作させる
	}

	if ( (wParam == IPPI_EVENT_MOUSE_ON  && !bPageChange)
	||	 (wParam == IPPI_EVENT_MOUSE_OFF &&  bPageChange)
	||	 (wParam == IPPI_EVENT_HOT_KEY)
	){
		//	確認ダイアログ表示し、OKであれば処理実行する
		// [S] <NSDV6 >書き込み確認ダイアログを表示 2004/03/26
		if ( partsData->nConf == 1 )				     //  1:書込確認DIALOG表示
		{
			iRet = 1;
			//	ユーザ確認をコール
			if(partsData->szLibName[0]){
				IPSSSetMyExUsrData( pHandle , partsData->dwUserDataSize , partsData->pvUserData );
				iRet = IPSSCallUserDllFunc(pHandle,IPPI_DLL_CONFIRM,partsData->szLibName,0);
			}
			if ( iRet < 0 || iRet >= 2 )
			{
				//	中止
				//	モーメンタリボタンではOFF時書き込みしないように、ここでフラグを立てておく
				/* 処理しない場合も表示ON状態をOFF状態に書き直す必要がある T.Shimizu 2000.12.08 */
				partsData->nState = 0;				// 0:ボタンOFF状態(ラン)
				partsData->nChanged = 1;			//	変化フラグON
				return TRUE;						//	処理終了
			}
			if ( iRet == 1 ){
				if(partsData->wConfID > 0){
					if ( IPSSMsbConfirmID(pHandle, partsData->wConfID) != 1 ){
						*lRet = -2;
						//	中止
						partsData->nState = 0;				// 0:ボタンOFF状態(ラン)
						partsData->nChanged = 1;			//	変化フラグON
						return TRUE;						//	処理終了
					}
				} else {
					//	デフォルトの確認
					#ifdef _LINUX
					if ( IPSSMsbYesNoID(pHandle, IDS_DO_EXEC ) != 1 )
					#else
					if ( IPSSMsbYesNoID(pHandle, IDS_DO_WRITE) != 1 )
					#endif
					{
						*lRet = -2;
						//	中止
						partsData->nState = 0;				// 0:ボタンOFF状態(ラン)
						partsData->nChanged = 1;			//	変化フラグON
						return TRUE;						//	処理終了
					}
				}
				/* DB6006:MsgBox表示後は表示を元に戻す */
				/*todo 6. [NSV810]SHIFTｷｰのｵﾙﾀﾈｰﾄ化対応*/
				if (!IPSSIsAnalogTouchPanel() || !IsVideoShiftSetting(partsData)) {	/*SHIFTｷｰ設定でない、またはｱﾅﾛｸﾞﾀｯﾁﾊﾟﾈﾙでない*/
					partsData->nState = 0;			// 0:ボタンOFF状態(ラン)
				}
				partsData->nChanged = 1;		//	変化フラグON
			}
		}
		// [E] <NSDV6 >書き込み確認ダイアログを表示 2004/03/26



		//	機能実施 //////////////////////////////////////////////////////////
		/* NSV620:nAction2が0以外ならnActionに関連する処理は行わない */
		/* NSV660:ﾛｸﾞｱｳﾄ機能であれば、ﾛｸﾞｱｳﾄ処理実行する */
		switch( partsData->nAction2 ){
		case SPBUTTON_ACTION_DBLK_DIRECT:		// ﾃﾞｰﾀﾌﾞﾛｯｸ操作(CSV-PLC)
		case SPBUTTON_ACTION_DBLK_INDIRECT:		// ﾃﾞｰﾀﾌﾞﾛｯｸ操作(CSV-PT-PLC)
		case SPBUTTON_ACTION_DBLK_COMMENT:		// ﾃﾞｰﾀﾌﾞﾛｯｸ操作(ｺﾒﾝﾄﾘｽﾄ呼出)
			DblkEvent( pHandle, partsData );
			return TRUE;
		case SPBUTTON_ACTION_LOGOUT:			// ﾛｸﾞｱｳﾄ操作[NSV660]
			CMDBTN_TRACE("EventParts wParam[%d]\n",wParam);
			IPSSLogout(pHandle);		// ﾛｸﾞｱｳﾄ処理実行
			return TRUE;
		default:
			break;
		}

		fPageWrite = FALSE;
		switch(partsData->nAction)
		{
		case SPBUTTON_ACTION_PAGE :         //  ページ換え
			if (IPSSIsNumrSet(&partsData->numrPage)){	// 間接指定
				nret = IPSSIsNumrData(&partsData->numrPage,&nPage);

				#ifdef _LINUX /* ユーザー拡張の場合はテストモード解除 2000.12.20 */
				/* 値未確定の場合は処理しない 2000.11.29 */
				if ( nret == -1 ){
					if(partsData->szLibName[0]){
						SetSampleDisp( pHandle, 0, 0, 1 );
					}
					return( TRUE );
				}
				#endif

				// 2004-04-27	$SWのBCD／バイナリ対応
				short sRet = IPSSCnvIndirectBcdBin(pHandle, TYPE_PAGENO, CNVTYPE_BCD2BIN, &nPage);
				if(sRet == 0){
					break;
				}

			} else {									// 直接指定

				#ifdef _LINUX
				/* 間接指定で値未確定の場合はここにくるのでValidチェック 2000.12.12 */
				if ( IPSSIsNumrValid(&partsData->numrPage) ){
					nPage = partsData->pnlButton3Data.nPage;
				} else {
					/* ユーザー拡張の場合はテストモード解除 2000.12.20 */
					if(partsData->szLibName[0]){
						SetSampleDisp( pHandle, 0, 0, 1 );
					}
					return( TRUE );
				}
				#else
				nPage = partsData->pnlButton3Data.nPage;
				#endif
			}

			// [NSV821] コマンドボタンの画面切換をパスワードキーボード表示中は無効にする(MBL部品での対応と一致させる)
			if ( IPSSPnlisUsingPWD_POP() ){
				break;
			}

			nCurPage = IPSSPnlCommandButton(pHandle,partsData->nAction,(int)nPage);
			if(nCurPage >=0) {
				fPageWrite = TRUE;
			}

			#ifndef _LINUX
			partsData->nState = 0;		        //  OFFにしておく 2000.2.18
			if(IPSSIsPopupPage(pHandle,nPage)>0){	// 01.3.15 K.Konomi Popupを開く時は押下表示を戻しておく
				bOffDisp = TRUE;	// 00.12.18 K.Konomi OFF表示処理追加
			}
			#endif
			break;

		case SPBUTTON_ACTION_PANELEND :     //  PANEL終了
		case SPBUTTON_ACTION_SYSEND :       //  システム終了
			if ( partsData->pnlButton3Data.nDialog == 1 ){
				if ( IPSSMsbYesNoID(pHandle,
					(partsData->nAction==SPBUTTON_ACTION_PANELEND)? IDS_PNL_CLOSE:IDS_SYS_CLOSE) != 1 ){
					return TRUE;								//	中止
				}
			}
			if( IPSSIsTestMode(pHandle ) ){
				if( partsData->nAction == SPBUTTON_ACTION_PANELEND )
					IPSSMsbContinueID( pHandle, IDS_PNL_CLOSE_TEST );
				if( partsData->nAction == SPBUTTON_ACTION_SYSEND )
					IPSSMsbContinueID( pHandle, IDS_SYS_CLOSE_TEST );
			} else {
				IPSSPnlCommandButton(pHandle,partsData->nAction,0);

				#ifndef _LINUX
				partsData->nState = 0;		        //  OFFにしておく 2000.12.18
				bOffDisp = TRUE;	// 00.12.18 K.Konomi OFF表示処理追加
				#endif
			}
			break;

		case SPBUTTON_ACTION_PREV :         //  操作画面戻す
		case SPBUTTON_ACTION_NEXT :         //  操作画面進める

			// [NSV821] コマンドボタンの画面切換をパスワードキーボード表示中は無効にする(MBL部品での対応と一致させる)
			if ( IPSSPnlisUsingPWD_POP() ){
				break;
			}

			nCurPage = IPSSPnlCommandButton(pHandle,partsData->nAction,0);
			if(nCurPage >=0){
				fPageWrite = TRUE;
			}

			#ifndef _LINUX
			partsData->nState = 0;		        //  OFFにしておく 2000.2.18
			bOffDisp = TRUE;	// 00.12.18 K.Konomi OFF表示処理追加
			#endif

			break;

		case SPBUTTON_ACTION_PAGE_LIST:		// Page list popup

			// [NSV821] コマンドボタンの画面切換をパスワードキーボード表示中は無効にする(MBL部品での対応と一致させる)
			if ( IPSSPnlisUsingPWD_POP() ){
				break;
			}

			{
			int iRet;
			int i,nSize;
			int nNoData=0;
			int nCurLang = IPSSGetCurrentLanguage(pHandle);
			LPCTSTR szItem[MAX_POPUP_MENU];
			nSize = partsData->nPopUpListNum;
			if(nSize <= 0){
				return TRUE;		// no data
			}
			IPSSGetMyRect( pHandle, &rBounds );
			IPSSGetMyFrame( pHandle, &rectFrame );
			for(i=0;i<nSize;i++){
				/* V200-106 メニューアイテムが無ければ処理しない 2002.01.18 T.Shimizu */
				if ( partsData->pPopMenu[i+nCurLang*nSize].szItem[0] == 0x0000 &&
					 partsData->pPopMenu[i+nCurLang*nSize].nPage     == 0      ){
					nNoData++;
				}
				szItem[i]=(LPCTSTR)&partsData->pPopMenu[i+nCurLang*nSize].szItem[0];
			}
			/* V200-106 メニューアイテムが無ければ処理しない 2002.01.18 T.Shimizu */
			if ( nNoData == nSize ){
				return( TRUE );
			}
			iRet = IPSSPopUpMenu(pHandle,nSize,partsData->nDirection,szItem,&rBounds,&rectFrame);
			if(iRet < 0){
				return TRUE;	// canceled
			}
			nPage = partsData->pPopMenu[iRet+nCurLang*nSize].nPage;	// 選ばれたページ番号
			nCurPage = IPSSPnlCommandButton(pHandle,SPBUTTON_ACTION_PAGE,nPage);
			if(nCurPage >=0)
				fPageWrite = TRUE;
			}

			#ifndef _LINUX
			partsData->nState = 0;		        //  OFFにしておく 2000.12.18
			bOffDisp = TRUE;	// 00.12.18 K.Konomi OFF表示処理追加
			#endif

			break;

		#ifndef	_LINUX
		case SPBUTTON_ACTION_HCOPY:			// hard copy
			if ( partsData->pnlButton3Data.nDialog == 1 ){
				if ( IPSSMsbYesNoID(pHandle,IDS_DO_HDCOPY) != 1 ){
					return TRUE;								//	中止
				}
				//[KONOMI_2000_07_25]
				//[Begin]
				partsData->nChanged = 1;
				IPSSReadAndDraw(pHandle);
				//[End]
			}
			if( IPSSIsTestMode(pHandle ) ){
				IPSSMsbContinueID( pHandle, IDS_HDCOPY_TEST );
				break;
			}
			TCHAR szDate[30*2],szTime[30*2],szDateTime[80*2];
			TCHAR szFormat[30*2];
			SYSTEMTIME stTime;

			szDateTime[0]=0;
			GetLocalTime( &stTime );
			if(partsData->pHcopy->nDate){
				switch(partsData->pHcopy->nDateFormatType){
				case 0:
					_tcscpy(szFormat,_T("yy年MM月dd日"));
					break;
				case 1:
					_tcscpy(szFormat,_T("MM月dd日"));
					break;
				case 2:
					_tcscpy(szFormat,_T("yy/MM/dd"));
					break;
				case 3:
					_tcscpy(szFormat,_T("MM/dd"));
					break;
				}
				GetDateFormat( LOCALE_SYSTEM_DEFAULT, 0, &stTime, szFormat, szDate, 30 );
				_tcscat(szDate,_T("  "));
			} else {
				szDate[0]=0;
			}
			if(partsData->pHcopy->nTime){
				switch(partsData->pHcopy->nTimeFormatType){
				case 0:
					_tcscpy(szFormat,_T("HH時mm分ss秒"));
					break;
				case 1:
					_tcscpy(szFormat,_T("HH時mm分"));
					break;
				case 2:
					_tcscpy(szFormat,_T("HH':'mm':'ss"));
					break;
				case 3:
					_tcscpy(szFormat,_T("hh':'mm':'ss tt"));
					break;
				case 4:
					_tcscpy(szFormat,_T("hh':'mm"));
					break;
				case 5:
					_tcscpy(szFormat,_T("hh':'mm tt"));
					break;
				}
				GetTimeFormat( LOCALE_SYSTEM_DEFAULT, 0, &stTime, szFormat, szTime, 30 );
			} else {
				szTime[0]=0;
			}
			_tcscat(szDateTime,szDate);
			_tcscat(szDateTime,szTime);
			// Y.Tsuji 95対応 >>
			IPSSHardCopy(pHandle,
				(partsData->pHcopy->nTitle)? (LPTSTR)partsData->pHcopy->szItem:NULL,
				(szDateTime[0])? szDateTime:NULL);
			// << Y.Tsuji 95対応
			break;
		#endif /*!_OS9000*/

		case SPBUTTON_ACTION_KEYBUTTON :         //  キーボタン
			if( partsData->func.KeyBtn.nDes == 0 ){
				nPage = -2;		// 2000.2.12
			}else if( partsData->func.KeyBtn.nDes == 1 ){

				/* V110_3-26 ID指定時「ENT」で入力確定できない件対応 2001.06.16 T.Shimizu↓ */
				if ( !((partsData->func.KeyBtn.nType   == 1)&&
					   (partsData->func.KeyBtn.wCode+1 == 7 ||
				        partsData->func.KeyBtn.wCode+1 == 8) ) ){
					IPSSSetFocus( pHandle, (short)partsData->func.KeyBtn.wNo );
				}
				/* V110_3-26 ID指定時「ENT」で入力確定できない件対応 2001.06.16 T.Shimizu↑ */

				nPage = -3;		// 00/08/30 Add by Jiang(S) Win版修正により変更
			}

			switch(partsData->func.KeyBtn.nType){
			case 0:
				nAction = 1;
				pData = NULL;
				break;
			case 1:
				nAction = 2;
				nCode[0] = partsData->func.KeyBtn.wCode+1;		// 2000.2.9 Bugfix
				nCode[1] = partsData->func.KeyBtn.wNo;
				pData = nCode;
				break;
			case 2:
				nAction = 0;
				pData = (void*)partsData->func.KeyBtn.szSendStr;
				if(partsData->func.KeyBtn.wStrLen == 0){	// 00.9.4 K.Konomi No data checck
					pData = NULL;
				}
				break;
			case 3:
				int nBufSize = 0;
				nAction = 3;	// 2000.2.15
				/// todo 5. DF1且つSTｱﾄﾞﾚｽかどうか判定
				if( IPSSCheckExistenceSTAdreess( pHandle, &partsData->func.KeyBtn.addressSendBin ) ) {
					nBufSize = partsData->func.KeyBtn.wBinLen + 1;		// ﾜｰﾄﾞ位置0分のサイズ加算
				} else {
					nBufSize = partsData->func.KeyBtn.wBinLen;
				}

				nBuffer = (short*)calloc(nBufSize+1,sizeof(short));	// 2000.2.15
				pData = (void*)nBuffer;

				/* [NSV6606] リトライ中に同期読み書きを行うと、ロック状態になる件対策 2006.11.25  */
				PNLStopMonitorControl( pHandle, ( MONITOR_MASK | SBSW_MASK ) );

				/// データ読み出し
				IPSSGetMemData( pHandle, &partsData->func.KeyBtn.addressSendBin,pData,nBufSize, 0, CHECK_BYTE_CHANNEL,false );

				PNLStartMonitorControl( pHandle, ( MONITOR_MASK | SBSW_MASK ) );

				/// todo 5. DF1且つSTｱﾄﾞﾚｽかどうか判定
				if( IPSSCheckExistenceSTAdreess( pHandle, &partsData->func.KeyBtn.addressSendBin ) ) {
					WORD 	nByte = 0;
					char *pBuf = (char *)pData;
					memcpy(&nByte, pBuf, sizeof(WORD));
					if( nByte < ((nBufSize-1)*2) ) {			// 格納ｻｲｽﾞが小さい場合
						memset(&pBuf[2+nByte],0,2);				// 終端にNULL入れる(UNICODEの場合考慮)
					}
					pData = (void*)&pBuf[2];
				}

				#ifndef _LINUX
				// [SAKAUE_2000_10_26]
				// [マルチバイトコード/ユニコードの上位下位8ビットを入れ換える]
				// [Start]
				WORD wMode = IPSSRcDllGetMode(pHandle);
				if(wMode == 7){	// NS-Designer
					WCHAR *wc=(WCHAR *)pData;
					for(long i=0;i<partsData->func.KeyBtn.wBinLen;i++){
						wc[i] = ((WORD)(wc[i] >> 8) & 0xffL) | ((WORD)(wc[i] & 0xffL) << 8);
					}
				}
				// [End]
				#endif

				break;
			}

			IPSSSendData2Parts( pHandle, nPage, nAction, pData);
			if( nBuffer != NULL ){
				free( nBuffer );
				nBuffer = NULL;
			}

			#ifndef _LINUX
			partsData->nState = 0;		        //  OFFにしておく 2000.2.18
			#endif

			if(nAction==2 && nCode[0]==8 && partsData->nFrameOnOff == 0){	// 枠凹凸切り換え間接指定無し

				#ifdef _LINUX
				//  NSV5:制御フラグＢ接対応
				if ( IPSSIsNumrDisp(&partsData->numrCtrlParts) == 1 &&
					 IPSSIsCtrlFlag(&partsData->numrCtrlDisp,partsData->nIndirectDisp) == 1 ){
					IPSSGenifaGetAgs( pHandle, &agsGS );
					IPSSGetMyRect( pHandle, &rBounds );
					IPSSGetMyFrame( pHandle, &rectFrame );
					/* DB6077:丸型の場合は周辺を埋めるために背景も描画する */
					if( ( partsData->nType == BUTTON_TYPE_OVAL ) ||
						( ( partsData->nType == BUTTON_TYPE_IMAGE ) && ( !partsData->nOutlineSize ) && ( !partsData->nOutline ) ) ){
						IPSSDispBack( pHandle, &rBounds, &rectFrame );
					}
					IPSSDispAllPageRect(pHandle,  &rBounds, &rectFrame,0);
				}

				#else

				bOffDisp = TRUE;	// 00.12.18 K.Konomi OFF表示処理追加

				#endif
			}
			break;

		case SPBUTTON_ACTION_DATATRANS :         //  データ転送
			nBuffer = (short*)calloc(partsData->func.MemCpy.wLen,sizeof(short));
			pData = (void*)nBuffer;
			IPSSGetMemData( pHandle, &partsData->func.MemCpy.addressSrc,pData,partsData->func.MemCpy.wLen, 0, CHECK_CHANNEL, false );
			IPSSSetMemData( pHandle, &partsData->func.MemCpy.addressDes,pData,partsData->func.MemCpy.wLen, 0, CHECK_CHANNEL, false );
			if( nBuffer != NULL ){
				free( nBuffer );
				nBuffer = NULL;
			}
			break;

		case SPBUTTON_ACTION_POPUP :			 //  ポップアップ画面制御
			if( partsData->func.PopUpCtrl.nCntrl == 0 )		// close myself
				nCurPage = IPSSPnlCommandButton(pHandle,6,-1);
			else if( partsData->func.PopUpCtrl.nCntrl == 1 )	// close specified page
				nCurPage = IPSSPnlCommandButton(pHandle,6,partsData->func.PopUpCtrl.wNo);
			else if( partsData->func.PopUpCtrl.nCntrl == 2 ){	// move
				// [NSV821] コマンドボタンの画面切換をパスワードキーボード表示中は無効にする(MBL部品での対応と一致させる)
				if ( IPSSPnlisUsingPWD_POP() ){
					break;
				}
				nCurPage = IPSSPnlCommandButton(pHandle,7,-1);	// 2000.2.17
			}
			break;

		case SPBUTTON_ACTION_SYSMENU :			 //  システムメニュー 4000ページを表示

		#ifdef _LINUX /* OS9000 */

			// [NSV820] FB59: パスワードキーボード上でコマンドボタン：システムメニュー移行は実行しない様にする
			if ( IPSSPnlisUsingPWD_POP() ){
				break;
			}

			/* 4002以下なら初期化画面、その他ならデバイスモニタ画面と判断し、
			   初期化処理後、指定した画面番号に切り替える 2002.09.27 T.Shimizu */
			nPage = partsData->pnlButton3Data.nPage;
			if( nPage <= SYS_MENU_PAGE ){			// ｼｽﾃﾑﾒﾆｭｰへ切り換える
				/* データ初期化画面への遷移 */
				nCurPage = IPSSPnlCommandButton(pHandle,SPBUTTON_ACTION_PAGE,SYS_MENU_PAGE);
			} else if( nPage == SYS_SWITCHBOX ){	// [NSV3] SwitchBox画面に切り換える
				/* デバイスモニタ画面への遷移 */
//========================================
// [NSV3 Porting] prevent from SWITCH BOX	
//========================================
#ifdef _LINUX
				return 0;
#else /*LINUX*/
				nret = Dm_Init( 1, nPage );
				if( nret == 1 ){
					nCurPage = IPSSPnlCommandButton(pHandle,SPBUTTON_ACTION_PAGE,nPage);
				} else {
					TCHAR	szTit[32];
					TCHAR	szMes[128];
					LoadString( IPSSGetDefaultResourceInstance( pHandle ), IDS_APPNAME, szTit, sizeof(szTit) );
					LoadString( IPSSGetDefaultResourceInstance( pHandle ), IDS_DMON_SWBOXERR, szMes, sizeof(szMes) );
					IPSSMessageBox(pHandle, szMes, szTit, MB_OK|MB_ICONEXCLAMATION);
					nCurPage = -1;
				}
#endif /*LINUX*/
			}else if( nPage == SYS_CAPTUREDISP ){	// [NSV6] ｷｬﾌﾟﾁｬﾃﾞｰﾀ表示画面に切り換える 2004.04.05 s.okui
				nret = VideoCap_Init( pHandle, 0 );
				if( nret == 1 ){
					nCurPage = IPSSPnlCommandButton(pHandle,SPBUTTON_ACTION_PAGE,nPage);
					if( nCurPage < 0 ){
						VideoCap_Quit( pHandle );
					}
				}else{
					break;
				}
			}else if( nPage == SYS_TROUBLESHOOT ){	// [NSV7] NSJﾄﾗﾌﾞﾙｼｭｰﾀｰ画面に切り換える
				nCurPage = IPSSPnlCommandButton(pHandle,SPBUTTON_ACTION_PAGE,nPage);
			}

			#else /*OS9000*/

			nCurPage = IPSSPnlCommandButton(pHandle,SPBUTTON_ACTION_PAGE,SYS_MENU_PAGE);

			#endif /*OS9000*/

			if(nCurPage >=0){
				fPageWrite = TRUE;
			}
			break;

		case SPBUTTON_ACTION_BUZZER :			 //  ブザー停止
			IPSSControlBuzzer(pHandle,0);
			break;

		#ifdef _LINUX
		case SPBUTTON_ACTION_VIDEO_CAPTURE :	//  ビデオキャプチャー
			nret = IPSSVideoCaption( pHandle, wParam, 0,
									 partsData->func.VideoCtrl.nType,
									 partsData->func.VideoCtrl.pszFileLT,
									 partsData->func.VideoCtrl.pszFileLB,
									 partsData->func.VideoCtrl.pszFileRT,
									 partsData->func.VideoCtrl.pszFileRB );
			if ( (nret != 0) && (nret != ERR_VIDEO_CAPTURE) ){
				IPSSVideoError( pHandle, nret, 1 );
			}
			break;

		case SPBUTTON_ACTION_VIDEO_CONTROL :	//  ビデオ画質調整
			nret = IPSSVideoDispControl( pHandle, wParam,
										 partsData->func.VideoCtrl.nOption1,
										 partsData->func.VideoCtrl.nOption2 );
			if ( nret != 0 ){
				IPSSVideoError( pHandle, nret, 1 );
			}
			break;

		case SPBUTTON_ACTION_VIDEO_OUTPUT :		//  視覚ｾﾝｻｰｺﾝｿｰﾙ出力
			/*todo 6. [NSV810]SHIFTｷｰのｵﾙﾀﾈｰﾄ化対応*/
#ifdef	NB_V1
			wParamTemp = wParam;
#else
			int		wParamTemp = wParam;
#endif
			if (IPSSIsAnalogTouchPanel() && IsVideoShiftSetting(partsData)) {	/*SHIFTｷｰ設定でｱﾅﾛｸﾞﾀｯﾁﾊﾟﾈﾙなら*/
				if (1 == partsData->nState) {
					wParamTemp = IPPI_EVENT_MOUSE_ON;
				}
				else {
					wParamTemp = IPPI_EVENT_MOUSE_OFF;
				}
			}
			nret = IPSSSensorConsoleOutput( pHandle, wParamTemp,
											partsData->func.VideoCtrl.nOption1 );
			if ( nret != 0 ){
				IPSSVideoError( pHandle, nret, 1 );
			}
			break;

		#endif /*OS9000*/

		case SPBUTTON_ACTION_NOP :			 //  無処理
		default :
			break;
		}

		if(fPageWrite){

			// 2004-04-27	$SWのBCD／バイナリ対応
			IPSSCnvIndirectBcdBin(pHandle, TYPE_PAGENO, CNVTYPE_BIN2BCD, &nCurPage);

			//	現在のページ番号書き込み実施

			#ifdef _LINUX /* OS-9版ではPageEndの時にWriteReceiveの待ちができないので一括にした R182 */
			/* [NSV6606] リトライ中に同期読み書きを行うと、ロック状態になる件対策 2006.11.25  */
			PNLStopMonitorControl( pHandle, ( MONITOR_MASK | SBSW_MASK ) );
			IPSSSetMemData(pHandle,&partsData->addressPageNo, (void*)&nCurPage,1,0, CHECK_CHANNEL, false );
			PNLStartMonitorControl( pHandle, ( MONITOR_MASK | SBSW_MASK ) );

			#else /*OS9000*/

			if ( IPSSDeviceWriteAddress( pHandle, &partsData->addressPageNo, nCurPage,
				partsData->numrPageNo.wLocalNum ) == -1 ){
				*lRet = -3;
				return TRUE;							//	エラー
			}

			#endif /*OS9000*/
		}


		#ifndef _LINUX
		if(bOffDisp){	    // 00.12.18 K.Konomi Page切り替え発生時はOFFのままになるのでここで再表示
			if(partsData->nFrameOnOff == 0){	// 枠凹凸切り換え間接指定無し
				if ( IPSSIsNumrDisp(&partsData->numrCtrlParts) == 1
					&& IPSSIsNumrDisp(&partsData->numrCtrlDisp) == 1 ){
					IPSSGenifaGetAgs( pHandle, &agsGS );
					IPSSGetMyRect( pHandle, &rBounds );
					IPSSGetMyFrame( pHandle, &rectFrame );
					IPSSDispAllPageRect(pHandle,  &rBounds, &rectFrame,0);
				}
			}
		}
		#else
		TRACE1(("PBC : Event Fnc OK!\n", partsData->nAction));
		#endif
	}

	#ifdef _LINUX
	// NSV20:視覚ｾﾝｻｰｺﾝｿｰﾙ出力の「SHIFT」の時はOFFイベント処理する 2001.07.30 T.Shimizu
	// NSV51:視覚ｾﾝｻｰｺﾝｿｰﾙ出力の場合は常にOFFイベントも処理する
	if ( (wParam==IPPI_EVENT_MOUSE_OFF) && (partsData->nAction==SPBUTTON_ACTION_VIDEO_OUTPUT) ){
		IPSSSensorConsoleOutput( pHandle, wParam, partsData->func.VideoCtrl.nOption1 );
	}
	#endif

	return TRUE;
}

/////////////////////////////////////////////////////////////////////////////
/**
* コマンドボタンのイベント処理
* @param	void	*pHandle \n
*			I : 部品ハンドル
* @param	int		wParam \n
*			I : IPPIイベント種別
* @param	void	*lParam \n
*			I : IPPIイベントパラメータ
* @param	void	*pResult \n
*			O : 結果格納エリア
* @return	BOOL \n
*			TRUE  : イベント処理実施、イベント処理不要 \n
*			FALSE : イベント処理異常
* @todo 1. 2003.11.19 NSV6:ON残り対策(IPPI_EVENT_PAGECHANGE/IPPI_EVENT_FRAMECHANGE/IPPI_EVENT_COMPULSIVEOFFｲﾍﾞﾝﾄ要求対応)
*/
#ifdef _LINUX
BOOL PBC_IPPIOnEvent(
#else
BOOL IPPIOnEvent(
#endif
	void* pHandle,	//(i)部品ハンドル
	int wParam,		//(i)メッセージ番号
	void* lParam,	//(i)メッセージのパラメータ格納エリア
	void* pResult)	//(o)結果格納エリア
{
	BOOL bFlag = 0;

	switch( wParam ){
		case IPPI_EVENT_MOUSE_ON:
		case IPPI_EVENT_MOUSE_OFF:
		case IPPI_EVENT_HOT_KEY:
		case IPPI_EVENT_PRECHECK:
		case IPPI_EVENT_FRAMECHANGE:				// todo 1.ﾌﾚｰﾑ切換要求
		case IPPI_EVENT_PAGECHANGE:					// todo 1.画面切替要求
#ifdef _LINUX
		case IPPI_EVENT_COMPULSIVEOFF:				// todo 1.強制OFFイベント発生
#endif
			bFlag = EventParts( pHandle, wParam, lParam, pResult );
			break;
		default:
			bFlag = TRUE;
			break;
	}

	return bFlag;
}
