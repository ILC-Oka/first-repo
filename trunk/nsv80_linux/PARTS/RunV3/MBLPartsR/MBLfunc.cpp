// @(h) MBLfunc.cpp

// @(s) 
//		マルチボタンランプ部品のメンバ関数群
//		マルチ実行機能関数群を集めたものである。
//

// 作成     2006.07.20 (s.okui)

// 修正履歴
// 2006.07.20 s.okui	新規作成

#include "partscommoninclude.h"
#include "StructMBLParts.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

#ifndef _LINUX
inline void noFunc(...){}
#define ASSERT noFunc
#endif /* LINUX */

extern PANEL_MULTI_FUNC_PROC mblproc[PANEL_FUNCTION_NUM];
/**
 * MBLSetupMultiFunctionの説明 \n
 * マルチ実行機能の関数テーブルを作成する \n
 *
 * @param void*					pHandle		I:部品ハンドル \n
 *
 * @return	TRUE  : 正常終了 \n
 * @return	FALSE : 異常発生 \n
 *
 * @see	MBL_IPPIOnCommand \n
 */
BOOL MBLSetupMultiFunction( void* pHandle )
{
	/* マクロ機能 */
	mblproc[PANEL_FUNCTION_MACRO].procAlloc			= MBLAllocMacro;
	mblproc[PANEL_FUNCTION_MACRO].procLoad			= MBLLoadMacro;
	mblproc[PANEL_FUNCTION_MACRO].procSetAddress	= MBLSetAddressMacro;
	mblproc[PANEL_FUNCTION_MACRO].procFunc			= MBLFuncMacro;
	mblproc[PANEL_FUNCTION_MACRO].procFree			= MBLFreeMacro;
	mblproc[PANEL_FUNCTION_MACRO].procCommand		= NULL;
	
	/* ビットセット機能 */
	mblproc[PANEL_FUNCTION_BITSET].procAlloc		= MBLAllocBitset;
	mblproc[PANEL_FUNCTION_BITSET].procLoad			= MBLLoadBitset;
	mblproc[PANEL_FUNCTION_BITSET].procSetAddress	= MBLSetAddressBitset;
	mblproc[PANEL_FUNCTION_BITSET].procFunc			= MBLFuncBitset;
	mblproc[PANEL_FUNCTION_BITSET].procFree			= MBLFreeBitset;
	mblproc[PANEL_FUNCTION_BITSET].procCommand		= MBLCommandBitset;

	/* ワードセット機能 */
	mblproc[PANEL_FUNCTION_WORDSET].procAlloc		= MBLAllocWordset;
	mblproc[PANEL_FUNCTION_WORDSET].procLoad		= MBLLoadWordset;
	mblproc[PANEL_FUNCTION_WORDSET].procSetAddress	= MBLSetAddressWordset;
	mblproc[PANEL_FUNCTION_WORDSET].procFunc		= MBLFuncWordset;
	mblproc[PANEL_FUNCTION_WORDSET].procFree		= MBLFreeWordset;
	mblproc[PANEL_FUNCTION_WORDSET].procCommand		= MBLCommandWordset;

	/* 画面切換機能 */
	mblproc[PANEL_FUNCTION_SCREEN].procAlloc		= MBLAllocScreenChange;
	mblproc[PANEL_FUNCTION_SCREEN].procLoad			= MBLLoadScreenchange;
	mblproc[PANEL_FUNCTION_SCREEN].procSetAddress	= MBLSetAddressScreenChange;
	mblproc[PANEL_FUNCTION_SCREEN].procFunc			= MBLFuncScreenChange;
	mblproc[PANEL_FUNCTION_SCREEN].procFree			= MBLFreeScreenChange;
	mblproc[PANEL_FUNCTION_SCREEN].procCommand		= MBLCommandScreenChange;

	/* ハードコピー機能 */
	mblproc[PANEL_FUNCTION_HARDCOPY].procAlloc		= NULL;
	mblproc[PANEL_FUNCTION_HARDCOPY].procLoad		= NULL;
	mblproc[PANEL_FUNCTION_HARDCOPY].procSetAddress	= NULL;
	mblproc[PANEL_FUNCTION_HARDCOPY].procFunc		= NULL;
	mblproc[PANEL_FUNCTION_HARDCOPY].procFree		= NULL;
	mblproc[PANEL_FUNCTION_HARDCOPY].procCommand	= NULL;

	/* 終了機能 */
	mblproc[PANEL_FUNCTION_EXIT].procAlloc			= NULL;
	mblproc[PANEL_FUNCTION_EXIT].procLoad			= NULL;
	mblproc[PANEL_FUNCTION_EXIT].procSetAddress		= NULL;
	mblproc[PANEL_FUNCTION_EXIT].procFunc			= NULL;
	mblproc[PANEL_FUNCTION_EXIT].procFree			= NULL;
	mblproc[PANEL_FUNCTION_EXIT].procCommand		= NULL;

	/* キー送信機能 */
	mblproc[PANEL_FUNCTION_KEYBTN].procAlloc		= MBLAllocKey;
	mblproc[PANEL_FUNCTION_KEYBTN].procLoad			= MBLLoadKeybtn;
	mblproc[PANEL_FUNCTION_KEYBTN].procSetAddress	= MBLSetAddressKey;
	mblproc[PANEL_FUNCTION_KEYBTN].procFunc			= MBLFuncKey;
	mblproc[PANEL_FUNCTION_KEYBTN].procFree			= MBLFreeKey;
	mblproc[PANEL_FUNCTION_KEYBTN].procCommand		= NULL;

	/* ポップアップ画面制御機能 */
	mblproc[PANEL_FUNCTION_POPUPCTRL].procAlloc		= MBLAllocPopup;
	mblproc[PANEL_FUNCTION_POPUPCTRL].procLoad		= MBLLoadPopup;
	mblproc[PANEL_FUNCTION_POPUPCTRL].procSetAddress= MBLSetAddressPopup;
	mblproc[PANEL_FUNCTION_POPUPCTRL].procFunc		= MBLFuncPopup;
	mblproc[PANEL_FUNCTION_POPUPCTRL].procFree		= MBLFreePopup;
	mblproc[PANEL_FUNCTION_POPUPCTRL].procCommand	= NULL;

	/* 無処理機能 */
	mblproc[PANEL_FUNCTION_NONE].procAlloc			= MBLAllocNone;
	mblproc[PANEL_FUNCTION_NONE].procLoad			= MBLLoadNone;
	mblproc[PANEL_FUNCTION_NONE].procSetAddress		= MBLSetAddressNone;
	mblproc[PANEL_FUNCTION_NONE].procFunc			= MBLFuncNone;
	mblproc[PANEL_FUNCTION_NONE].procFree			= MBLFreeNone;
	mblproc[PANEL_FUNCTION_NONE].procCommand		= NULL;

	/* 文字列セット機能 */
	mblproc[PANEL_FUNCTION_STRINGSET].procAlloc		= MBLAllocString;
	mblproc[PANEL_FUNCTION_STRINGSET].procLoad		= MBLLoadString;
	mblproc[PANEL_FUNCTION_STRINGSET].procSetAddress= MBLSetAddressString;
	mblproc[PANEL_FUNCTION_STRINGSET].procFunc		= MBLFuncString;
	mblproc[PANEL_FUNCTION_STRINGSET].procFree		= MBLFreeString;
	mblproc[PANEL_FUNCTION_STRINGSET].procCommand	= NULL;

	/* リソース制御機能 */
	mblproc[PANEL_FUNCTION_RESCTRL].procAlloc		= MBLAllocResource;
	mblproc[PANEL_FUNCTION_RESCTRL].procLoad		= MBLLoadResource;
	mblproc[PANEL_FUNCTION_RESCTRL].procSetAddress	= MBLSetAddressResource;
	mblproc[PANEL_FUNCTION_RESCTRL].procFunc		= MBLFuncResource;
	mblproc[PANEL_FUNCTION_RESCTRL].procFree		= MBLFreeResource;
	mblproc[PANEL_FUNCTION_RESCTRL].procCommand		= MBLCommandResource;

	/* アラーム制御機能 */
	mblproc[PANEL_FUNCTION_ALARMCTRL].procAlloc		= MBLAllocAlarm;
	mblproc[PANEL_FUNCTION_ALARMCTRL].procLoad		= MBLLoadAlarm;
	mblproc[PANEL_FUNCTION_ALARMCTRL].procSetAddress= MBLSetAddressAlarm;
	mblproc[PANEL_FUNCTION_ALARMCTRL].procFunc		= MBLFuncAlarm;
	mblproc[PANEL_FUNCTION_ALARMCTRL].procFree		= MBLFreeAlarm;
	mblproc[PANEL_FUNCTION_ALARMCTRL].procCommand	= NULL;

	/* データログ制御機能 */
	mblproc[PANEL_FUNCTION_DATALOG].procAlloc		= MBLAllocDatalog;
	mblproc[PANEL_FUNCTION_DATALOG].procLoad		= MBLLoadDatalog;
	mblproc[PANEL_FUNCTION_DATALOG].procSetAddress	= MBLSetAddressDatalog;
	mblproc[PANEL_FUNCTION_DATALOG].procFunc		= MBLFuncDatalog;
	mblproc[PANEL_FUNCTION_DATALOG].procFree		= MBLFreeDatalog;
	mblproc[PANEL_FUNCTION_DATALOG].procCommand		= NULL;

	/* ブザー制御機能 */
	mblproc[PANEL_FUNCTION_BUZZER].procAlloc		= MBLAllocBuzzer;
	mblproc[PANEL_FUNCTION_BUZZER].procLoad			= MBLLoadBuzzer;
	mblproc[PANEL_FUNCTION_BUZZER].procSetAddress	= MBLSetAddressBuzzer;
	mblproc[PANEL_FUNCTION_BUZZER].procFunc			= MBLFuncBuzzer;
	mblproc[PANEL_FUNCTION_BUZZER].procFree			= MBLFreeBuzzer;
	mblproc[PANEL_FUNCTION_BUZZER].procCommand		= NULL;

	/* ビデオ制御機能 */
	mblproc[PANEL_FUNCTION_VIDEOCTRL].procAlloc		= MBLAllocVideo;
	mblproc[PANEL_FUNCTION_VIDEOCTRL].procLoad		= MBLLoadVideo;
	mblproc[PANEL_FUNCTION_VIDEOCTRL].procSetAddress= MBLSetAddressVideo;
	mblproc[PANEL_FUNCTION_VIDEOCTRL].procFunc		= MBLFuncVideo;
	mblproc[PANEL_FUNCTION_VIDEOCTRL].procFree		= MBLFreeVideo;
	mblproc[PANEL_FUNCTION_VIDEOCTRL].procCommand	= NULL;

	/* データブロック制御機能 */
	mblproc[PANEL_FUNCTION_DBLKCTRL].procAlloc		= MBLAllocDatablock;
	mblproc[PANEL_FUNCTION_DBLKCTRL].procLoad		= MBLLoadDatablock;
	mblproc[PANEL_FUNCTION_DBLKCTRL].procSetAddress	= MBLSetAddressDatablock;
	mblproc[PANEL_FUNCTION_DBLKCTRL].procFunc		= MBLFuncDatablock;
	mblproc[PANEL_FUNCTION_DBLKCTRL].procFree		= MBLFreeDatablock;
	mblproc[PANEL_FUNCTION_DBLKCTRL].procCommand	= MBLCommandDatablock;

	/* セキュリティ機能 */
	mblproc[PANEL_FUNCTION_LOGOUT].procAlloc		= MBLAllocSeculity;
	mblproc[PANEL_FUNCTION_LOGOUT].procLoad			= MBLLoadSeculity;
	mblproc[PANEL_FUNCTION_LOGOUT].procSetAddress	= MBLSetAddressSeculity;
	mblproc[PANEL_FUNCTION_LOGOUT].procFunc			= MBLFuncSeculity;
	mblproc[PANEL_FUNCTION_LOGOUT].procFree			= MBLFreeSeculity;
	mblproc[PANEL_FUNCTION_LOGOUT].procCommand		= NULL;

	/* パスワード機能 */
	mblproc[PANEL_FUNCTION_PASSWORD].procAlloc		= MBLAllocPassword;
	mblproc[PANEL_FUNCTION_PASSWORD].procLoad		= MBLLoadPassword;
	mblproc[PANEL_FUNCTION_PASSWORD].procSetAddress	= MBLSetAddressPassword;
	mblproc[PANEL_FUNCTION_PASSWORD].procFunc		= MBLFuncPassword;
	mblproc[PANEL_FUNCTION_PASSWORD].procFree		= MBLFreePassword;
	mblproc[PANEL_FUNCTION_PASSWORD].procCommand	= NULL;

	/* 確認ダイアログ */
	mblproc[PANEL_FUNCTION_CONFIRM].procAlloc		= MBLAllocConfirm;
	mblproc[PANEL_FUNCTION_CONFIRM].procLoad		= MBLLoadConfirm;
	mblproc[PANEL_FUNCTION_CONFIRM].procSetAddress	= MBLSetAddressConfirm;
	mblproc[PANEL_FUNCTION_CONFIRM].procFunc		= MBLFuncConfirm;
	mblproc[PANEL_FUNCTION_CONFIRM].procFree		= MBLFreeConfirm;
	mblproc[PANEL_FUNCTION_CONFIRM].procCommand		= NULL;

	/* システムメニュー表示 */
	mblproc[PANEL_FUNCTION_SYSTEMMENU].procAlloc		= MBLAllocScreenChange;
	mblproc[PANEL_FUNCTION_SYSTEMMENU].procLoad			= MBLLoadScreenchange;
	mblproc[PANEL_FUNCTION_SYSTEMMENU].procSetAddress	= MBLSetAddressScreenChange;
	mblproc[PANEL_FUNCTION_SYSTEMMENU].procFunc			= MBLFuncScreenChange;
	mblproc[PANEL_FUNCTION_SYSTEMMENU].procFree			= MBLFreeScreenChange;
	mblproc[PANEL_FUNCTION_SYSTEMMENU].procCommand		= NULL;

	/* スクロール */
	mblproc[PANEL_FUNCTION_SCROLL].procAlloc		= MBLAllocScroll;
	mblproc[PANEL_FUNCTION_SCROLL].procLoad			= MBLLoadScroll;
	mblproc[PANEL_FUNCTION_SCROLL].procSetAddress	= MBLSetAddressScroll;
	mblproc[PANEL_FUNCTION_SCROLL].procFunc			= MBLFuncScroll;
	mblproc[PANEL_FUNCTION_SCROLL].procFree			= MBLFreeScroll;
	mblproc[PANEL_FUNCTION_SCROLL].procCommand		= NULL;

	/* [NSV720]操作ログクリア 2008.2.13 */
	mblproc[PANEL_FUNCTION_OPELOGCLEAR].procAlloc		= MBLAllocOpelog;
	mblproc[PANEL_FUNCTION_OPELOGCLEAR].procLoad		= MBLLoadOpelog;
	mblproc[PANEL_FUNCTION_OPELOGCLEAR].procSetAddress	= MBLSetAddressOpelog;
	mblproc[PANEL_FUNCTION_OPELOGCLEAR].procFunc		= MBLFuncOpelog;
	mblproc[PANEL_FUNCTION_OPELOGCLEAR].procFree		= MBLFreeOpelog;
	mblproc[PANEL_FUNCTION_OPELOGCLEAR].procCommand		= NULL;

	/* [NSV720]操作ログ保存 2008.2.13 */
	mblproc[PANEL_FUNCTION_OPELOGSAVE].procAlloc		= MBLAllocOpelog;
	mblproc[PANEL_FUNCTION_OPELOGSAVE].procLoad			= MBLLoadOpelog;
	mblproc[PANEL_FUNCTION_OPELOGSAVE].procSetAddress	= MBLSetAddressOpelog;
	mblproc[PANEL_FUNCTION_OPELOGSAVE].procFunc			= MBLFuncOpelog;
	mblproc[PANEL_FUNCTION_OPELOGSAVE].procFree			= MBLFreeOpelog;
	mblproc[PANEL_FUNCTION_OPELOGSAVE].procCommand		= NULL;

	/* [NSV720]操作ログ画面（発生順） 2008.1.29 */
	mblproc[PANEL_FUNCTION_SYS_OPELOG1].procAlloc		= MBLAllocScreenChange;
	mblproc[PANEL_FUNCTION_SYS_OPELOG1].procLoad		= MBLLoadScreenchange;
	mblproc[PANEL_FUNCTION_SYS_OPELOG1].procSetAddress	= MBLSetAddressScreenChange;
	mblproc[PANEL_FUNCTION_SYS_OPELOG1].procFunc		= MBLFuncScreenChange;
	mblproc[PANEL_FUNCTION_SYS_OPELOG1].procFree		= MBLFreeScreenChange;
	mblproc[PANEL_FUNCTION_SYS_OPELOG1].procCommand		= NULL;

	/* [NSV720]操作ログ画面（頻度順） 2008.1.29 */
	mblproc[PANEL_FUNCTION_SYS_OPELOG2].procAlloc		= MBLAllocScreenChange;
	mblproc[PANEL_FUNCTION_SYS_OPELOG2].procLoad		= MBLLoadScreenchange;
	mblproc[PANEL_FUNCTION_SYS_OPELOG2].procSetAddress	= MBLSetAddressScreenChange;
	mblproc[PANEL_FUNCTION_SYS_OPELOG2].procFunc		= MBLFuncScreenChange;
	mblproc[PANEL_FUNCTION_SYS_OPELOG2].procFree		= MBLFreeScreenChange;
	mblproc[PANEL_FUNCTION_SYS_OPELOG2].procCommand		= NULL;

	/* NEXトラブルシュータ対応 */
	mblproc[PANE_FUNCTION_SYS_TS].procAlloc			= MBLAllocScreenChange;
	mblproc[PANE_FUNCTION_SYS_TS].procLoad			= MBLLoadScreenchange;
	mblproc[PANE_FUNCTION_SYS_TS].procSetAddress	= MBLSetAddressScreenChange;
	mblproc[PANE_FUNCTION_SYS_TS].procFunc			= MBLFuncScreenChange;
	mblproc[PANE_FUNCTION_SYS_TS].procFree			= MBLFreeScreenChange;
	mblproc[PANE_FUNCTION_SYS_TS].procCommand		= NULL;

	return TRUE;
}

/**
 * MBLCanMultiFunctionBitChangeの説明 \n
 * マルチ実行機能の実行条件を満たしているか確認する \n
 *
 * @param void*					pHandle		I:部品ハンドル \n
 * @param ADDRESS_NUM*			addrTrigger	I:トリガアドレス \n
 * @param NUM_NUM_RUN*			numrTrigger	I:モニタ情報 \n
 * @param short					nBitAction	I:実行タイミング \n
 *
 * @return	TRUE  : 実行条件を満たしている \n
 * @return	FALSE : 実行条件を満たしていない \n
 *
 */
BOOL MBLCanMultiFunctionBitChange( void* pHandle, ADDRESS_NUM* addrTrigger, NUM_NUM_RUN* numrTrigger, short nBitAction )
{
	short	nCan	= 0;
	WORD	wData	= 0;
	short	nValid	= 0;

	nValid = numrTrigger->nValid;

	/* トリガアドレス */
	if( IPSSSetNumrData( pHandle, addrTrigger, numrTrigger, TYPE_NON ) ){
		if( nValid ){
			if( IPSSIsNumrSet( numrTrigger ) ){
				/* 値取得 */
				IPSSIsNumrData( numrTrigger, ( void* )&wData );
				wData = wData & 1;

				/* ON時／OFF時に実行 */
				if( nBitAction == 0 ){
					nCan = 1;
				/* ON時に実行 */
				}else if( nBitAction == 1 ){
					if( IPSSIsCtrlFlag( numrTrigger, 0 ) ){
						if( wData == 1 ){ 
							nCan = 1;
						}
					}
				/* OFF時に実行 */
				}else{ /* nBitAction == 2 */
					if( IPSSIsCtrlFlag( numrTrigger,1 ) ) {
						if( wData == 0 ) { 
							nCan = 1;
						}
					}
				}
			}
		}
	}

	return ( nCan ) ? TRUE : FALSE;
}

/**
 * MBLCanMultiFunctionWordChangeの説明 \n
 * マルチ実行機能の実行条件を満たしているか確認する \n
 *
 * @param void*					pHandle		I:部品ハンドル \n
 * @param ADDRESS_NUM*			addrTrigger	I:トリガアドレス \n
 * @param NUM_NUM_RUN*			numrTrigger	I:モニタ情報 \n
 * @param short					nWordAction	I:実行タイミング \n
 * @param ADDRESS_NUM			addrValue	I:設定値 \n
 *
 * @return	TRUE  : 実行条件を満たしている \n
 * @return	FALSE : 実行条件を満たしていない \n
 *
 */
BOOL MBLCanMultiFunctionWordChange( void* pHandle, ADDRESS_NUM* addrTrigger, NUM_NUM_RUN* numrTrigger, short nWordAction, ADDRESS_NUM* addrValue )
{
	short	nCan	= 0;
	NUM_NUM	numset	= { 0 };
	short nTrigger	= 0;
	short nValue	= 0;
	int	nValid		= 0;

	nValid = numrTrigger->nValid;

	/* トリガアドレス */
	if( IPSSSetNumrData( pHandle, addrTrigger, numrTrigger, TYPE_SHORT ) ){
		if( nValid ){
			if( IPSSIsNumrSet( numrTrigger ) ){
				if( nWordAction == BEHAVIOR_TYPE_CHANGE ){
					nCan = 1;
				}else{
					memcpy( &numset, addrValue, sizeof( NUM_NUM ) );
					numset.nValid = 1;

					IPSSIsNumrData( numrTrigger,( void* )&nTrigger );
					
					//NSV850 SINT対応 SINT/USINT/BYTE型の場合はchar型でキャストした値で判定する
					if(addrTrigger->nType == TYPE_TAGDEVICE_BYTE){
						nTrigger = (char)nTrigger;
					}
					IPSSIsNumData( &numset,	( void* )&nValue );

//printf("MBLCanMultiFunctionWordChange nWordAction=%d,nTrigger=%d,nValue=%d\n",nWordAction,nTrigger,nValue);
					switch( nWordAction ){
					case BEHAVIOR_TYPE_EQUAL:
						if( nTrigger == nValue ){ nCan = 1; }
						break;
					case BEHAVIOR_TYPE_NOTEQUAL:
						if( nTrigger != nValue ){ nCan = 1; }
						break;
					case BEHAVIOR_TYPE_GREATER:
						if( nTrigger > nValue ){ nCan = 1; }
						break;
					case BEHAVIOR_TYPE_GREATEREQUAL:
						if( nTrigger >= nValue ){ nCan = 1; }
						break;
					case BEHAVIOR_TYPE_LESS:
						if( nTrigger < nValue ){ nCan = 1; }
						break;
					case BEHAVIOR_TYPE_LESSEQUAL:
						if( nTrigger <= nValue ){ nCan = 1; }
						break;
					default:
						break;
					}			
				}
			}
		}
	}
	
	return ( nCan ) ? TRUE : FALSE;
}

/**
 * MBLIsVideoShiftFunctionの説明 \n
 * Video制御-視覚ｾﾝｻｰｺﾝﾄﾛｰﾙ-SHIFTが設定されているかﾁｪｯｸ \n
 *
 * @param void*		pHandle			I:部品ハンドル \n
 * @param WORD		wNum			I:ファンクション数 \n
 * @param WORD*		pwFuncIndex		I:ファンクションID \n
 * @param void**	pppnlFunc		I:ファンクション情報 \n
 *
 * @return	BOOL \n
 *				TRUE : 設定あり \n
 *				FALSE: 設定なし \n
 *
 * @note		2008-09-09 NSV810 NS15対応ｼｽﾃﾑﾒﾆｭｰ　Video制御ﾎﾞﾀﾝのｵﾙﾀﾈｰﾄ化のため作成
 */
BOOL MBLIsVideoShiftFunction(void* pHandle, WORD wNum, WORD* pwFuncIndex, void** pppnlFunc)
{
	WORD			wID		= 0;
	BOOL			bRet	= FALSE;
	int				i;
	/* 登録機能数分ループ */
	if (0 < wNum) {
		/*Video制御は後ろに設定されるため、後ろから検索する*/
		for (i = (wNum - 1); i >= 0; i--) {
			/*Video制御ﾁｪｯｸ*/
			if (PANEL_FUNCTION_VIDEOCTRL == pwFuncIndex[i]) {
				/*視覚ｾﾝｻｰｺﾝﾄﾛｰﾙ-SHIFT設定ﾁｪｯｸ*/
				if (TRUE == MBLIsVideoShiftSetting(pHandle, pppnlFunc[i])) {
					bRet = TRUE;
					break;
				}
			}
		}
	}
	return(bRet);
}

/**
 * MBLDoMultiFunctionの説明 \n
 * マルチ実行機能を実施する \n
 *
 * @param void*		pHandle			I:部品ハンドル \n
 * @param short		nKeepOn			I:継続実行 \n
 * @param short		nSynchronized	I:書込方法 \n
 * @param WORD		wType			I:カテゴリ(タッチON時／タッチOFF時／値変化時) \n
 * @param WORD		wNum			I:ファンクション数 \n
 * @param WORD*		pwFuncIndex		I:ファンクションID \n
 * @param void**	pppnlFunc		I:ファンクション情報 \n
 *
 * @return	BOOL \n
 *				TRUE : 正常終了 \n
 *				FALSE: 異常発生 \n
 * @todo 1. 2008/09/12 [APT08-035] MFの実行中フラグを部品毎に持たせるように修正
 */
BOOL MBLDoMultiFunction( void* pHandle, short nKeepOn, short nSynchronized, WORD wType, WORD wNum, WORD* pwFuncIndex, void** pppnlFunc )
{
	WORD			wID				= 0;
	BOOL			bRet			= TRUE;
	MBLRESULT		mblResult		= 0;
	int				i				= 0;

	/// todo 1. 部品毎に処理中フラグをONするように変更
	PPANEL_MULTIFUNC_PARTS_RUN	pData = ( PPANEL_MULTIFUNC_PARTS_RUN )IPSSGetMyData( pHandle );
	if( pData == NULL ){
		return FALSE;
	}

	pData->g_bMsgDisp	=	TRUE;

	/* 書き込みエラー発生後継続実行ステータスをセット */
	IPSSSetKeepOnStatus( pHandle, nKeepOn );

	/* 登録機能数分ループ */
	for( i = 0; i < wNum; i++ ){
		wID = pwFuncIndex[i];
		mblResult = mblproc[wID].procFunc( pHandle, wType, pppnlFunc[i], nSynchronized );

//printf("MBLDoMultiFunction mblproc[%d].procFunc(wType:%d) mblResult=%x, err=%x\n",wID,wType,mblResult,MBL_MULTIFUNC_GETERROR(mblResult));

		/* 正常終了 */
		if( MBL_MULTIFUNC_ISSUCCESS( mblResult ) ){
			;
		/* 異常発生 */
		}else{
			/* 書き込みエラー発生後も継続実行 */
			if( ( MBL_MULTIFUNC_GETERROR( mblResult ) == PANEL_ERROR_WRITE ||
				  MBL_MULTIFUNC_GETERROR( mblResult ) == PANEL_ERROR_READ) && nKeepOn  ){
				continue;
			}
			bRet = FALSE;
			break;
		}
	}

	/* 書き込みエラー発生後継続実行ステータスをリセット */
	IPSSSetKeepOnStatus( pHandle, 0 );

	pData->g_bMsgDisp	=	FALSE;

	return bRet;
}

/**
 * MBLDoMultiFunctionMomentaryOffの説明 \n
 * タッチON時に動作するビットセット機能のモーメンタリ動作のビットアドレスをOFFする \n
 *
 * @param void*							pHandle			I:部品ハンドル \n
 * @param PPANEL_MULTIFUNC_PARTS_RUN	pData			I:部品情報 \n
 * @param short							nSynchronized	I:書込方法 \n
 *
 * @return	BOOL \n
 *				TRUE : 実施した \n
 *				FALSE: 実施していない \n
 *
 * @see	MBLEventOff, MBLEventForceOff \n
 */
BOOL MBLDoMultiFunctionMomentaryOff( void* pHandle, PPANEL_MULTIFUNC_PARTS_RUN pData, short nSynchronized )
{
	PPANEL_MULTIFUNC_TOUCHON_RUN	ppnlTouchOn = NULL;
	MBLRESULT						mblResult	= NULL;
	WORD							wFuncID		= 0;
	WORD							wAction		= 0;
	BOOL							bRet		= FALSE;
	int								i			= 0;

	if( pData->ppnlTouchOn ){
		ppnlTouchOn = pData->ppnlTouchOn;
		for( i = 0; i < ppnlTouchOn->wNum; i++ ){
			if( mblproc[ppnlTouchOn->pwFuncID[i]].procCommand ){				
				mblResult = mblproc[ppnlTouchOn->pwFuncID[i]].procCommand( pHandle, ppnlTouchOn->pppnlFunc[i], 
									MBL_COMMAND_GETACTION, NULL, NULL, pData->nSynchronized  );
//printf("MBLDoMultiFunctionMomentaryOff mblproc[%d] mblResult=%x, err=%x\n",i,mblResult,MBL_MULTIFUNC_GETERROR(mblResult));
				if( MBL_MULTIFUNC_ISSUCCESS( mblResult ) ){
					/* ビットセット機能のモーメンタリ */
					if( ( MBL_MULTIFUNC_GETFUNC( mblResult )	== PANEL_FUNCTION_BITSET )	&&
						( MBL_MULTIFUNC_GETACTION( mblResult )	== MBL_ACTION_MOMENTARY )	){
						
						/* RESET動作に変更 */
						wAction = MBL_ACTION_RESET;
						mblproc[ppnlTouchOn->pwFuncID[i]].procCommand( pHandle, ppnlTouchOn->pppnlFunc[i], 
														MBL_COMMAND_SETACTION, &wAction, NULL, pData->nSynchronized  );

						/* OFF書き込み実施 */
						/* OFF書き込み時に同期書き込みを選択するとON残りしてしまう点を修正 20110225 */
//						mblproc[ppnlTouchOn->pwFuncID[i]].procFunc( pHandle, MULTIFUNC_CATEGORY_TOUCHOFF, ppnlTouchOn->pppnlFunc[i], 0 );
						mblproc[ppnlTouchOn->pwFuncID[i]].procFunc( pHandle, MULTIFUNC_CATEGORY_TOUCHOFF, ppnlTouchOn->pppnlFunc[i], pData->nSynchronized );

						/* 動作をモーメンタリに戻す */
						wAction = MBL_ACTION_MOMENTARY;
						mblproc[ppnlTouchOn->pwFuncID[i]].procCommand( pHandle, ppnlTouchOn->pppnlFunc[i], 
														MBL_COMMAND_SETACTION, &wAction, NULL, pData->nSynchronized  );

						bRet = TRUE;
					}
				}
			}
		}
	}

	return bRet;
}

/**
 * MBLDoMultiFunctionGroupOffの説明 \n
 * タッチON時に動作するビットセット機能のオルタネート、SET動作のビットアドレスをOFFする \n
 *
 * @param void*							pHandle			I:部品ハンドル \n
 * @param PPANEL_MULTIFUNC_PARTS_RUN	pData			I:部品情報 \n
 * @param short							nSynchronized	I:書込方法 \n
 *
 * @return	BOOL \n
 *				TRUE : 実施した \n
 *				FALSE: 実施していない \n
 *
 * @see	MBLEventRadioOff \n
 */
BOOL MBLDoMultiFunctionGroupOff( void* pHandle, PPANEL_MULTIFUNC_PARTS_RUN pData, short nSynchronized )
{
	PPANEL_MULTIFUNC_TOUCHON_RUN	ppnlTouchOn = NULL;
	MBLRESULT						mblResult	= NULL;
	WORD							wFuncID		= 0;
	WORD							wAction		= 0;
	WORD							wOrgAction	= 0;
	BOOL							bRet		= FALSE;
	int								i			= 0;

	if( pData->ppnlTouchOn ){
		ppnlTouchOn = pData->ppnlTouchOn;
		for( i = 0; i < ppnlTouchOn->wNum; i++ ){
			if( mblproc[ppnlTouchOn->pwFuncID[i]].procCommand ){				
				mblResult = mblproc[ppnlTouchOn->pwFuncID[i]].procCommand( pHandle, ppnlTouchOn->pppnlFunc[i], 
												MBL_COMMAND_GETACTION, NULL, NULL, pData->nSynchronized  );
//printf("MBLDoMultiFunctionGroupOff mblproc[%d] mblResult=%x, err=%x\n",i,mblResult,MBL_MULTIFUNC_GETERROR(mblResult));
				if( MBL_MULTIFUNC_ISSUCCESS( mblResult ) ){
					if( ( MBL_MULTIFUNC_GETFUNC( mblResult ) == PANEL_FUNCTION_BITSET ) ){
						wOrgAction = MBL_MULTIFUNC_GETACTION( mblResult );
						if( wOrgAction == MBL_ACTION_ALTERNATE || wOrgAction == MBL_ACTION_SET ){						
							/* RESET動作に変更 */
							wAction = MBL_ACTION_RESET;
							mblproc[ppnlTouchOn->pwFuncID[i]].procCommand( pHandle, ppnlTouchOn->pppnlFunc[i], 
												MBL_COMMAND_SETACTION, &wAction, NULL, pData->nSynchronized  );

							/* OFF書き込み実施 */
							/* OFF書き込み時に同期書き込みを選択するとON残りしてしまう点を修正 20110225 */
//							mblproc[ppnlTouchOn->pwFuncID[i]].procFunc( pHandle, MULTIFUNC_CATEGORY_TOUCHOFF, ppnlTouchOn->pppnlFunc[i], 0 );
							mblproc[ppnlTouchOn->pwFuncID[i]].procFunc( pHandle, MULTIFUNC_CATEGORY_TOUCHOFF, ppnlTouchOn->pppnlFunc[i], pData->nSynchronized );

							/* 動作を戻す */
							wAction = wOrgAction;
							mblproc[ppnlTouchOn->pwFuncID[i]].procCommand( pHandle, ppnlTouchOn->pppnlFunc[i], 
												MBL_COMMAND_SETACTION, &wAction, NULL, pData->nSynchronized  );

							bRet = TRUE;
						}
					}
				}
			}
		}
	}

	return bRet;
}

