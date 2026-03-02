// ============================================================================
// @(h) DmonFunc.cpp 		ver 03.00 ( 2002.08.19 清水　剛 )
// @(h) DmonFunc.cpp 		ver 01.01 ( 2000.09.19 清水　剛 )
// @(h) DmonFunc.cpp 		ver 01.00 ( 1999.09.27 上原　智良 )

// @(s)
// デバイスモニタ画面用関数群
// 本ファイルはデバイスモニタ画面用の
// ラン用関数を集めたものである。
// オムロンNSシリーズ専用のため[#ifdefOS9000]無し
//
// ============================================================================

/**
* @file DmonFUnc.cpp
* デバイスモニタ用のユーザ拡張イベント処理 \n
* Init、Quit、ON、OFF、Refreshの各イベントを処理する \n
* デバイスモニタ用の拡張処理では描画の専用処理は無いのでRefreshは処理しない
*
*/


// 2000.09.19	画面切り換えをOFFイベントで行うよう仕様変更したため
//				デバイスモニタ関連の画面遷移不可のチェックをOFFイベントへ移動
// 2000.11.03	ポップアップの開くボタンを２つ押してから離した場合に
//				片方のボタンが押せなくなる状態の対応
// 2002.08.19	SiwtchBox機能追加
// ============================================================================

#include "runv3commoninclude.h"
//#include "nsbs.h"
//#include <windows.h>
//#include <tchar.h>
//#include "Run.h"
//#include "IPSSRun.h"
#include "host.h"
#include "Apt_CommRun.h"
#include "StructUserFunc.h"
#include "ProtUserFuncRun.h"
#include "StructDevMon.h"
//#include "winemu.h"



// ==========================================================================
//	関数宣言
// ==========================================================================

// ==========================================================================
//	変数宣言
// ==========================================================================
extern UF_DMON_CONF	*pDmonConf;			/* デバイスモニタ管理情報	        */
extern HWND			hWndSys;			/* ベース画面のハンドル		        */

static unsigned long ulKeep;			/* イベント番号保持		            */
										/* ON-OFFの整合をとるために使う     */
static short	nStsKeep;				/* ONイベント時状態保持		        */
										/* OFF処理をする／しない判断用	    */
static short	nSelNo;					/* 選択中番号				        */
static short	nJump;					/* 連続モニタのJUMPボタン押下判断用 */
static short	nSwBoxInit;				/* SwitchBox初期化ﾌﾗｸﾞ              */

static inline bool isInRange( unsigned long ulFunc, int iMin, int iMax ){
	return	( (((unsigned long)(iMin)) <= ulFunc) && (ulFunc <= ((unsigned long)(iMax))) );
}

// ==========================================================================
/**
* DMONFUNCInitの説明 \n
* デバイスモニタ用拡張部品の初期処理 \n
*
* @param	void			*pvPnlHndl		I:部品インターフェース構造体 \n
* @param	PUF_DMON_FUNC	pudtBuf			IPSSGetMyExUsrData関数で取得 \n
*							(I:pudtBuf->unDmonFunc･･･拡張機能番号)\n
*
* @return	int\n
*					0:	部品初期処理正常終了（0のみ）\n
*
*/
// ==========================================================================
short	DMONFUNCInit (
		void			*pvPnlHndl)	// ユーザ部品インターフェース構造体
{
	PUF_DMON_FUNC	pudtBuf;			// ユーザデータの構造体
	PUF_DMON_FUNC	pudtBufx;			// ユーザデータの構造体
	DWORD			lwSize;				// ユーザデータのサイズ
	short			nSts = 0;			// 本関数のリターンステータス
	unsigned long	ulFunc;

	/// ユーザ関数のデータポインタを取得する
	pudtBuf = (PUF_DMON_FUNC)IPSSGetMyExUsrData(pvPnlHndl, &lwSize, (void**)&pudtBufx);

	/// 指定された機能を処理する
	ulFunc = pudtBuf->unDmonFunc;
	IPSSChgEndian32( (long *)&ulFunc );

	/* 初期化イベント処理	================================================== */
	if ( isInRange( ulFunc, DMN_SEL1, DMN_SEL14) ){
		ClrTouchCnt( pvPnlHndl );
	}

	switch (ulFunc) {
	case DMN_CHG1:						// 登録モニタ起動時処理
		TRACE1(("SYSMENU INIT_EVENT : DMN_CHG1\n"));
		Refresh_Sysmem();				// まずはクリア
		Dm_SetDmonDisp( MONDSP_ENTRY );
		break;

	case DMN_SQMN_JUMP:					// [連続モニタ] - ジャンプ
		TRACE1(("SYSMENU INIT_EVENT : DMN_SQMN_JUMP\n"));
		Refresh_Sysmem_Dm(MONDSP_MON100);	// まずはクリア
		// 連続モニタ起動時処理
		Dm_SetDmonDisp( MONDSP_MON100 );
		break;

	case DMN_FAIL_CANCEL:				// [故障情報] -	故障解除
		TRACE1(("SYSMENU INIT_EVENT : DMN_FAIL_CANCEL\n"));
		Refresh_Sysmem();				// まずはクリア
		// 故障情報起動時処理
		Dm_SetDmonDisp( MONDSP_ERROR );
		break;

	case DMN_CHWN_BACK:					// [チャネル選択] - 戻るボタン (PLC選択戻るボタンでも使用)
		if ( NULL == pDmonConf ){
			return	0;
		}
		// [NSV8] CB/11 通信処理をCPROC実行としたため、FGWイベントが入らず待ち続けてしまう
		#if 0
		TRACE1(("SYSMENU INIT_EVENT : DMN_CHWN_BACK:waiting nRcvWait!=FALSE\n"));
		/* モニタコマンドを受信するまでループして待つ */
		while ( pDmonConf->nRcvWait == TRUE ){
			Sleep( 10 );
		}
		TRACE1(("SYSMENU INIT_EVENT : DMN_CHWN_BACK:break nRcvWait\n"));
		#endif
		/* 受信したら、ポップアップ表示中はモニタコマンドを出さないようにする */
		pDmonConf->nRcvWait = TRUE;
		break;

	case DMN_SBX_CHGMONTYPE:			// [SwitchBox] - モニタタイプ変更ボタン
		/* NSV5:SwitcBoxデータが未ｸﾘｱなら処理不要(QVGA画面用) */
		if( nSwBoxInit == 0 ){
			TRACE1(("SBX INIT\n"));
			Refresh_Sysmem_Dm(MONDSP_SWBOX);	// まずはクリア
			Dm_SetDmonDisp( MONDSP_SWBOX );		// 画面変更
			SBX_Init();							// SwitchBox初期化
			nSwBoxInit = 1;
		}
		break;

	default:
		break;
	}

	return (nSts);

}

// ==========================================================================
/**
* DMONFUNCQuitの説明 \n
* デバイスモニタ用拡張部品の終了時処理 \n
* Ver5:QVGA画面の場合はQuit処理でSwitchBox終了処理を行なわない
*
* @param	void			*pvPnlHndl		I:部品インターフェース構造体 \n
* @param	PUF_DMON_FUNC	pudtBuf			IPSSGetMyExUsrData関数で取得 \n
*							(I:pudtBuf->unDmonFunc･･･拡張機能番号)\n
*
* @return	int\n
*					0:	部品終了処理正常終了（0のみ）\n
*
*/
// ==========================================================================
short	DMONFUNCQuit (
		void			*pvPnlHndl)	// ユーザ部品インターフェース構造体
{
	PUF_DMON_FUNC	pudtBuf;			// ユーザデータの構造体
	PUF_DMON_FUNC	pudtBufx;			// ユーザデータの構造体
	DWORD			lwSize;				// ユーザデータのサイズ
	unsigned long	ulFunc;

	/// ユーザ関数のデータポインタを取得する
	pudtBuf = (PUF_DMON_FUNC)IPSSGetMyExUsrData(pvPnlHndl, &lwSize, (void**)&pudtBufx);

	/// 指定された機能を処理する
	ulFunc = pudtBuf->unDmonFunc;
	IPSSChgEndian32( (long *)&ulFunc );

	/* 終了イベント処理	==================================================== */
	switch (ulFunc) {
	case DMN_CHWN_BACK:					// [チャネル選択] - 戻るボタン
										//   (ホスト選択、モード選択、
										//　　ジャンプの戻るボタンも併用)
		/* [×]押下で閉じた場合の対応 2000.10.17 */
		if ( NULL != pDmonConf ){
			pDmonConf->nCntWait = 1;		/* 画面切り換え時のWait回数 */
			pDmonConf->nRcvWait = FALSE;	/* モニタコマンドを出せるようにする */
		}
		break;
		
	case DMN_SBX_CHGMONTYPE:			// [SwitchBox] - モニタタイプ変更ボタン
		// SwitchBox終了処理
		/* NSV5:QVGA以外の場合は[ﾌｧｲﾙ選択]のQuit処理でSwitchBox終了処理を行なう */
		if ( NULL != pDmonConf ){
			if( pDmonConf->nEntMonCnt != DMON_ENTRYCNT_Q ){
				SBX_Quit();
				nSwBoxInit = 0;
			}
		}
		break;

	default:
		break;
	}

	return	0;

}

// ==========================================================================
/**
* DMONFUNCOnEventの説明 \n
* デバイスモニタ用拡張部品のタッチＯＮイベント処理 \n
* 基本的にONイベント又はOFFイベントを取得し、デバイスモニタの各機能を動作させる
*
* @param	void			*pvPnlHndl		I:部品インターフェース構造体 \n
* @param	PUF_DMON_FUNC	pudtBuf			IPSSGetMyExUsrData関数で取得 \n
*							(I:pudtBuf->unDmonFunc･･･拡張機能番号)\n
*
* @return	int\n
*					0:	通常の部品機能を処理しない\n
*					1:	通常の部品機能を処理する\n
*
*/
// ==========================================================================
short	DMONFUNCOnEvent (
		void			*pvPnlHndl)	// ユーザ部品インターフェース構造体
{
	PUF_DMON_FUNC	pudtBuf, pudtBufx;	// ユーザデータの構造体
	DWORD			lwSize;				// ユーザデータのサイズ
	short			nSts = 1;			// 本関数のリターンステータス
	unsigned long	ulFunc;
	TCHAR			szMes[128];
	TCHAR			szTit[64];

	/// ユーザ関数のデータポインタを取得する
	pudtBuf = (PUF_DMON_FUNC)IPSSGetMyExUsrData(pvPnlHndl, &lwSize, (void**)&pudtBufx);

	/// 指定された機能を処理する
	ulFunc = pudtBuf->unDmonFunc;
	IPSSChgEndian32( (long *)&ulFunc );

	/* タッチＯＮイベント処理	============================================ */
	TRACE1(("DMON : OnEvent (Func=%ld)\n", ulFunc));

	/* JUMPボタンと何か別のボタンを同時押下した場合の対策 2000.11.03 */
	if ( nJump == 10 && ulFunc != DMN_SQMN_JUMP  ||
		 nJump == 11 && ulFunc != DMN_SQMN_JUMP2 ){
		ClrTouchCnt( pvPnlHndl );
		return( 0 );
	}

	/* 画面切り換えがOFFイベントとなったので以下POPUP表示を移動      */
	/* [ホスト選択]、[モード変更]、[デバイス選択]、[変更] 2000.09.19 */
	/* チェックを先に行い結果を保持してOFFイベント処理するよう変更 2000.10.02 */
	/* ホスト選択 */
	if ( isInRange( ulFunc, DMN_SEL1, DMN_SEL14)
	/* モード変更 */
	 ||  isInRange( ulFunc, DMN_MOD1, DMN_MOD14)
	/* デバイス選択 */
	 ||  isInRange( ulFunc, DMN_DEV1, DMN_DEV14) ){
		ulKeep = ulFunc;
		ClrTouchCnt( pvPnlHndl );
		return( nSts );
	}

	/* 変更画面呼び出し */
	if ( isInRange( ulFunc, DMN_CHG1, DMN_CHG14 ) ){
		nSts = (short)Dm_MonChgCheck( pvPnlHndl, (ulFunc - (unsigned long)DMN_CHG1) );
		nStsKeep = nSts;
		return( nSts );
	}

	/* ビットセット */
	if ( isInRange( ulFunc, DMN_DCHG0, DMN_DCHG15) ){
		nSts = (short)Dm_MonChangeBit( ulFunc - (unsigned long)DMN_DCHG0 );
		return( nSts );
	}

	/* SwitchBox ステータス変更 */
	if ( isInRange( ulFunc, DMN_SBX_STAT1_1, DMN_SBX_STAT2_16 ) ){
		nSts = (short)SBX_ChgStat( ulFunc - (unsigned long)DMN_SBX_STAT1_1 );
		ClrTouchCnt( pvPnlHndl );
		return( nSts );
	}

	/* SwitchBox 変更画面呼び出し */
	if ( isInRange( ulFunc, DMN_SBX_CHGCH1, DMN_SBX_CHGCH2 ) ){
		nSts = (short)SBX_ChangeInit( (ulFunc - (unsigned long)DMN_SBX_CHGCH1), 0 );
		nStsKeep = nSts;
		ulKeep = ulFunc;
		ClrTouchCnt( pvPnlHndl );
		return( nSts );
	}

	switch (ulFunc) {
	case DMN_SQMN_JUMP:					// [連続モニタ] - ジャンプ（上）
		nSts = Dm_Mon100JumpS(0);
		if ( nSts != 0 ) nJump = 10;
		else			 ClrTouchCnt( pvPnlHndl );
		break;

	case DMN_SQMN_JUMP2:				// [連続モニタ] - ジャンプ（下）
		nSts = Dm_Mon100JumpS(1);
		if ( nSts != 0 ) nJump = 11;
		else			 ClrTouchCnt( pvPnlHndl );
		break;

	case DMN_SQMN_PRVPG:				// [連続モニタ] - ページ替え（前）
		Dm_Mon100Scr( 0, 0 );
		break;

	case DMN_SQMN_NXTPG:				// [連続モニタ] - ページ替え（次）
		Dm_Mon100Scr( 0, 1 );
		break;

	case DMN_SQMN_PRVPG2:				// [連続モニタ] - ページ替え（前）
		Dm_Mon100Scr( 1, 0 );
		break;

	case DMN_SQMN_NXTPG2:				// [連続モニタ] - ページ替え（次）
		Dm_Mon100Scr( 1, 1 );
		break;

	case DMN_DEV:						// [連続モニタ] - ジャンプ設定
		Dm_Mon100JumpE(nSelNo);
		break;

	case DMN_FAIL_PCMOD:				// [故障情報] - PLCモード
		nSts = Dm_ModeChangeInit( 0 );
		break;

	case DMN_FAIL_CANCEL:				// [故障情報] -	故障解除
		Dm_ErrCancel( pvPnlHndl );
		break;

	case DMN_PCWN_WRT:					// [ホスト選択] - 書込ボタン
		Dm_SelectHost( pvPnlHndl );
		if ( NULL != pDmonConf ){
			pDmonConf->nCntWait = WAIT_DISP;/* 画面切り換え時のWait回数 */
			pDmonConf->nRcvWait = FALSE;
		}
		break;

	case DMN_PCWN_UP:					// [ホスト選択] - アップ
		Dm_ScrHost(-1);
		break;

	case DMN_PCWN_DOWN:					// [ホスト選択] - ダウン
		Dm_ScrHost(1);
		break;

	case DMN_MDWN_RUN:					// [モード選択] - 運転ボタン
		nSts = Dm_ModeChange( PLCMODE_RUN );
		break;

	case DMN_MBWM_MON:					// [モード選択] - モニタボタン
		nSts = Dm_ModeChange( PLCMODE_MON );
		break;

	case DMN_MBWN_PRG:					// [モード選択] - プログラムボタン
		nSts = Dm_ModeChange( PLCMODE_PRG );
		break;

	case DMN_CHWN_WRT:					// [チャネル選択] - 書込
		nSts = Dm_SelectDev(nSelNo);
		/* NS_V11-054 チャネルMAX値チェック追加 2001.06.07 T.Shimizu↓ */
		if ( nSts == -1 ) nSts = 0;
		else			  nSts = 1;
		nStsKeep = nSts;
		/* NS_V11-054 チャネルMAX値チェック追加 2001.06.07 T.Shimizu↑ */
		break;

	case DMN_CHWN_UP:					// [チャネル選択] - アップ
		Dm_ScrDevInfo(-1);
		break;

	case DMN_CHWN_DOWN:					// [チャネル選択] - ダウン
		Dm_ScrDevInfo(1);
		break;

	case DMN_DCHGWRT:					// [変更] - 書込
		nSts = Dm_MonChangeWrite( NULL );
		nStsKeep = nSts;
		break;

	case DMN_DCHGWM1:					// [変更] - ワード
	case DMN_DCHGWM2:					// [変更] - ビット
	case DMN_DCHGWM3:					// [変更] - 強制セット
	case DMN_DCHGWM4:					// [変更] - 強制リセット
	case DMN_DCHGWM5:					// [変更] - 強制解除
		nSts = Dm_MonChangeMode( pvPnlHndl, (ulFunc - (unsigned long)DMN_DCHGWM1) );
		break;

	// 以降SwitchBox関連 //////////////////////////////////////////////////////
	case DMN_SBX_MAKELIST:				// [SwitchBox] - ファイル選択ボタン
		/* V30_DB_5027 タッチカウンタのクリアを追加 2002.12.17 */
		ClrTouchCnt( pvPnlHndl );
		nSts = SBX_MakeSBTList();
		if( nSts < 0 ){
			// SBTファイルリスト作成異常
			nSts = 0;
		} else {
			// SBTファイル作成 又は SBTは既にある
			nSts = 1;
		}
		break;

	case DMN_SBX_CHGMONTYPE:			// [SwitchBox] - モニタタイプ変更
		SBX_ChgMonitorType();
		break;

	case DMN_SBX_SCRUP:					// [SwitchBox] - [＜]ボタン
		SBX_Scroll(0);
		break;

	case DMN_SBX_SCRDOWN:				// [SwitchBox] - [＞]ボタン
		SBX_Scroll(1);
		break;

	case DMN_SBX_SELSBT:				// [SBTﾌｧｲﾙ選択] - 選択ボタン
		nSts = SBX_Check();
		if( nSts == 1 ){
			nSts = SBX_SelectSBT();
			if( nSts <= 0 ){
				// SBTファイル情報読出し異常(グループリスト取得失敗)
				LoadString( 0, IDS_DMON_TITLE,  szTit, sizeof(szTit) );
				LoadString( 0, IDS_DMON_SBTERR, szMes, sizeof(szMes) );
				MessageBox( hWndSys, szMes, szTit, MB_OK|MB_ICONINFORMATION );
				nSts = 0;
			}
		}
		break;

	case DMN_SBX_SELGROUP:				// [ｸﾞﾙｰﾌﾟ選択] - 選択ボタン
		nSts = SBX_Check();
		if( nSts == 1 ){
			nSts = SBX_SelectGroup();
			if( nSts <= 0 ){
				// SBTファイル情報読出し異常(グループ情報取得失敗)
				LoadString( 0, IDS_DMON_TITLE,  szTit, sizeof(szTit) );
				LoadString( 0, IDS_DMON_SBTERR, szMes, sizeof(szMes) );
				MessageBox( hWndSys, szMes, szTit, MB_OK|MB_ICONINFORMATION );
				nSts = 0;
			}
		}
		break;

	case DMN_SBX_POPGRP:	// SwitchBox グループ選択表示
	case DMN_SBX_COMMENT:	// SwitchBox グループコメント
		ulKeep = ulFunc;
		ClrTouchCnt( pvPnlHndl );
		break;

	default:
		break;
	}

	return (nSts);

}

// ==========================================================================
/**
* DMONFUNCOffEventの説明 \n
* デバイスモニタ用拡張部品のタッチＯＦＦイベント処理 \n
* 基本的にONイベント又はOFFイベントを取得し、デバイスモニタの各機能を動作させる\n
* NSV5:QVGA画面のSwitchBoxでは[ﾃﾞﾊﾞｲｽﾓﾆﾀ終了]ボタン押下でﾒﾓﾘ解放処理を行なう\n
* NSV5:［ﾃﾞﾊﾞｲｽﾓﾆﾀ終了］押下時に$Lにデバイスモニタ設定情報を保存する
*
* @param	void			*pvPnlHndl		I:部品インターフェース構造体 \n
* @param	PUF_DMON_FUNC	pudtBuf			IPSSGetMyExUsrData関数で取得 \n
*							(I:pudtBuf->unDmonFunc･･･拡張機能番号)\n
*
* @return	int\n
*					0:	通常の部品機能を処理しない\n
*					1:	通常の部品機能を処理する\n
*
*/
// ==========================================================================
short	DMONFUNCOffEvent (
		void			*pvPnlHndl)	// ユーザ部品インターフェース構造体
{
	PUF_DMON_FUNC	pudtBuf, pudtBufx;	// ユーザデータの構造体
	DWORD			lwSize;				// ユーザデータのサイズ
	short			nSts = 1;			// 本関数のリターンステータス
	unsigned long	ulFunc;
	TCHAR			szMes[128];
	TCHAR			szTit[64];

	/// ユーザ関数のデータポインタを取得する
	pudtBuf = (PUF_DMON_FUNC)IPSSGetMyExUsrData(pvPnlHndl, &lwSize, (void**)&pudtBufx);

	/// 指定された機能を処理する
	ulFunc = pudtBuf->unDmonFunc;
	IPSSChgEndian32( (long *)&ulFunc );

	/* タッチＯＦＦイベント処理	============================================ */
	TRACE1(("DMON : OffEvent (Func=%ld) \n", ulFunc));
	/* JUMPボタンと何か別のボタンを同時押下した場合の対策 2000.11.03 */
	if ( nJump == 10 && ulFunc != DMN_SQMN_JUMP  ||
		 nJump == 11 && ulFunc != DMN_SQMN_JUMP2 ){
		return( 0 );
	}

	/* 画面切り換えがOFFイベントとなったのでONイベントから移動 2000.09.19 */
	/* ホスト選択 */
	if ( isInRange( ulFunc, DMN_SEL1, DMN_SEL14) ){
		TRACE1(("     <<<<< <OFF> DMON HOST SELECT WINDOW [%ld] >>>>>\n",
				ulFunc - (unsigned long)DMN_SEL1));
		/* APT20-197 ON-OFFの整合性をチェックするように変更 2002.03.06 T.Shimizu */
		if( ulKeep != ulFunc ){
			return(0);
		}
		nSts = (short)Dm_InitHostInfo( ulFunc - (unsigned long)DMN_SEL1 );
		if ( nSts ) ClrTouchCnt( pvPnlHndl );
		ulKeep = 0;
		return( nSts );
	}

	/* モード変更 */
	if ( isInRange( ulFunc, DMN_MOD1, DMN_MOD14 ) ){
		/* APT20-197 ON-OFFの整合性をチェックするように変更 2002.03.06 T.Shimizu */
		if( ulKeep != ulFunc ){
			return(0);
		}
		nSts = Dm_ModeChangeInit( ulFunc - (unsigned long)DMN_MOD1 );
		if ( nSts ) ClrTouchCnt( pvPnlHndl );
		ulKeep = 0;
		return( nSts );
	}

	/* デバイス選択 */
	if ( isInRange( ulFunc, DMN_DEV1, DMN_DEV14 ) ){
		/* APT20-197 ON-OFFの整合性をチェックするように変更 2002.03.06 T.Shimizu */
		if( ulKeep != ulFunc ){
			return(0);
		}
		nSts = Dm_SetDevInfo( ulFunc - (unsigned long)DMN_DEV1 );
		if ( nSts == 1 ){
			nSelNo = (short)(ulFunc - (unsigned long)DMN_DEV1);
		}
		TRACE1(("     "
				"<<<<< [OFF_EVENT] DMON Device Select WINDOW [%ld] >>>>>\n",
				nSelNo));
		ulKeep = 0;
		return( nSts );
	}

	/* 変更画面呼び出し */
	if ( isInRange( ulFunc, DMN_CHG1, DMN_CHG14) ){
		/* APT20-156 メッセージボックス表示前にRUNなら変更画面に行かない 2002.02.01 T.Shimizu */
		if ( nStsKeep != 1 ){
			return( 0 );
		}
		nSts = (short)Dm_MonChangeInit( pvPnlHndl, (ulFunc - (unsigned long)DMN_CHG1) );
		return( nSts );
	}

	switch (ulFunc) {
	case DMN_SQMN_JUMP:					// [連続モニタ] - ジャンプ（上）
		nSts = Dm_Mon100JumpS(0);
		nJump  = 0;
		nSelNo = 0;
		break;
		
	case DMN_SQMN_JUMP2:				// [連続モニタ] - ジャンプ（下）
		nSts = Dm_Mon100JumpS(1);
		nJump  = 0;
		nSelNo = 1;
		break;
		
	case DMN_FAIL_PCMOD:				// [故障情報] - PLCモード
		/* ONイベントから移動 2000.09.29 */
		nSts = Dm_ModeChangeInit( 0 );
		break;
		
	case DMN_CHWN_WRT:					// [チャネル選択] - 書込
		nSts = nStsKeep;				/* NS_V11-054 2001.06.07 */
		if ( nSts == 0 ){
			LoadString( 0, IDS_DMON_TITLE,  szTit, sizeof(szTit) );
			LoadString( 0, IDS_DMON_DEV_OVER, szMes, sizeof(szMes) );
			MessageBox( hWndSys, szMes, szTit, MB_OK|MB_ICONINFORMATION );
		}
		break;
		
	case DMN_DCHGWRT:					// [変更] - 書込
		nSts = nStsKeep;
		break;
		
	case DMN_SBX_END:					// [SwitchBox] - QVGA用
		/* NSV5:QVGAの場合はSwitchBoxから他のﾃﾞﾊﾞｲｽﾓﾆﾀ画面へ移る時に終了処理を行う */
		if ( NULL != pDmonConf ){
			if( pDmonConf->nEntMonCnt == DMON_ENTRYCNT_Q ){
				SBX_Quit();
				nSwBoxInit = 0;
			}
		}
		break;
		
	case DMN_END:						// [全体] - デバイスモニタ終了
		/* NSV5:QVGAでSwitchBox画面表示中はSwitchBox終了処理を行う */
		if ( NULL != pDmonConf ){
			if( (pDmonConf->nEntMonCnt==DMON_ENTRYCNT_Q) && (nSwBoxInit==1) ){
				SBX_Quit();
				nSwBoxInit = 0;
			}
		}
		/* NSV5:デバイスモニタ終了時にデバイスモニタ設定情報を保存する */
		Dm_Save();
		break;

	/* SwitchBox 変更画面呼び出し */
	case DMN_SBX_CHGCH1:
	case DMN_SBX_CHGCH2:
		if ( nStsKeep != 1 ){
			return	0;
		}
		nSts = (short)SBX_ChangeInit( (short)(ulFunc - DMN_SBX_CHGCH1), 1 );
		break;

	case DMN_SBX_POPGRP:	// SwitchBox グループ選択表示
	case DMN_SBX_COMMENT:	// SwitchBox グループコメント
		if ( ulKeep != ulFunc ){
			return	0;
		}
		ulKeep = 0;
		break;

	default:
		break;
	}

	return (nSts);

}
