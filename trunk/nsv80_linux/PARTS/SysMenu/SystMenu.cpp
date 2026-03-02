// ============================================================================
// @(h) SystMenu.cpp 		ver 01.10 ( 2001.03.13 清水　剛 )
// @(h) SystMenu.cpp 		ver 01.01 ( 1999.09.04 清水　剛 )
// @(h) SystMenu.cpp 		ver 01.00 ( 1999.09.27 上原　智良 )

// @(s)
// システムメニュー画面用関数群
// 本ファイルはシステムメニュー画面用の
// ラン用関数を集めたものである。
//
// ============================================================================

// 2000.09.04	通信テスト前のメモリクリア処理追加
// 2000.09.05	画面データ確認の設定読み込み処理をOFF処理時時に変更
//				（コマンドボタンで画面切り換えをOFFイベント時としたため）
// 2000.09.07	ＡＰＴモデルチェック追加（Ethernet有無）
// 2000.10.03	バージョン情報表示呼び出し処理追加
// 2001.03.13	小型版対応／特殊処理起動対応
// 2008.01.28	画面データ確認時のﾎｽﾄ名称表示／非表示機能対応
// ============================================================================

#include "runv3commoninclude.h"
//#include "nsbs.h"
//#include <windows.h>
//#include <winuser.h>
//#include <string.h>
//#include <stdlib.h>
//#include <tchar.h>
#define _OPT_PROTOS
//#include <modes.h>
//#include "winemu.h"
//#include "Run.h"
//#include "IPSSRun.h"
#include "StructUserFunc.h"
#include "ProtUserFuncRun.h"
#ifndef _LINUX
#include "EmuIPSS.h"
#include "resource.h"
#endif
#include "apthwchk.h"		/* ハードウェアチェック用 2000.09.07 */
#include "ExtProg.h"		/* 外部プログラム実行用   2001.03.08 */
#include "ProtFinsMes.h"	/* 通信テスト用メッセージ初期化用 2001.12.15 */
#include "LancRst.h"		/* LANｺﾝﾄﾛｰﾗ有無・RESET用 */
#include "ComuConf.h"
#include "Video_API_l.h"	/* VIDEO設定 */
#include "TagCheck.h"		/* Tag照合用ヘッダ */

//#define DPRN

// ==========================================================================
//	関数宣言
// ==========================================================================
int		GetTypeFromHWInfo();


// ==========================================================================
//	変数宣言
// ==========================================================================
extern COMMON_DATA 	*wincmn;		/* OS-9専用共通データモジュール */
PPANEL_RUN_GLOBAL pprgGlobal = NULL;	/* アプリケーション共通外部変数 */

static short		nSmpDsp;
static short		nAdrDsp;
static short		nDispOn;
static short		nStsKeep;					/* ONイベント時状態保持    */
static short		nLogFile;
static short		nComuFlg;		/* NSV5:通信設定読み込みフラグ */
static short		nHostView=1;	/* ﾎｽﾄ名称表示切替フラグ */
//====================================================
// [NSV3 Porting] added for LCD hardware touch check
//====================================================
#ifdef _LINUX
bool				bHTouchCheck = false;
bool				bHFirstCheck = true;
#endif/*_LINUX*/
extern short CheckVenderProtocol(void *pvPnlHndl, unsigned char ucCFlag, int nKeyBtn );

// ==========================================================================
/**
* SYSTMENUInit(システムメニュー用ユーザ拡張関数の初期化イベント処理) \n
*   ユーザ関数が設定された部品の初期化イベント処理を実行する\n
* 
* @param	void				*pvPnlHndl		I:部品ハンドル
* @param	PPANEL_RUN_GLOBAL	pprgGlobal		外部変数\n
*								(I:テストモード)
*
* @return	0のみ\n
*
* @see		IPSSCallUserDllFunc
* @todo 1.	2007.04.16 [NSV700]:ホスト設定変更用初期化処理追加
* @todo 2.	2007.07.07 [NSV700]:多言語対応（特殊一覧日本語以外すべて英語にする）
* @todo 3.	[NSV802] NS15対応 プロトコル設定画面の場合はクリアしない
*/
// ==========================================================================
#ifndef _LINUX
extern "C" __declspec(dllexport)
#endif /*!LINUX*/
short	SYSTMENUInit (
		void			*pvPnlHndl)		// ユーザ部品インターフェース構造体
{
	ASSERT(pvPnlHndl != NULL);

	PUF_SYS_MENU	pudtBuf, pudtBufx;	// ユーザデータの構造体
	DWORD			lwSize;				// ユーザデータのサイズ
	PPANEL_USER_DLL	pPnlData = (PPANEL_USER_DLL) pvPnlHndl;
	short			nSts = 0;			// 本関数のリターンステータス
	UINT			ulFunc;
	short			nSPFuncNo = 0;		// 特殊機能選択番号	2001.03.08
	int32			nret32;				// 戻り値
	short			nVideoMode;			// ビデオモード 2002.04.01
	short			nVideoCh;			// ビデオ表示CH 2003.12.08
	u_int32			nLang=0;			// システム言語

	pprgGlobal = pPnlData->getprgGlobal();

	/// ユーザ関数のデータポインタを取得する
	TRACE1(("SYSTMENUInit : IPSSGetMyExUsrData\n"));
	pudtBuf = (PUF_SYS_MENU)IPSSGetMyExUsrData(pvPnlHndl, &lwSize, (void**)&pudtBufx);

	// todo 3. 
//	const WORD wCrntPage = pprgGlobal->getrunwindow()->getcrntpage();		//[NSV3 Porting]: getting null from getrunwindow()
	
	/// 指定された機能を処理する
#ifdef _LINUX
	ulFunc = pudtBuf->unSysFunc;
	IPSSChgEndian32( (long *)&ulFunc );
	TRACE1(("SYSTMENUInit : pudtBuf->unSysFunc=%d\n", ulFunc));
	switch (ulFunc) {
#else /*LINUX*/
	switch (pudtBuf->unSysFunc) {
#endif /*LINUX*/
	case SMN_NON:						// 機能選択なし
		break;

	/////////////////////////////////////////////////////////////////
	// データ初期化 (INIT EVENT)
	case SMN_INIT_PROJ:					// [データ初期化] - 画面データ初期化
		/* NSV5:QVGAの時はデータ初期化とシステム言語切り替えは別々 */
		if( wincmn->getcResolution() == 'Q' ){
			SetSampleDisp( pvPnlHndl, 0, 0, nHostView );	// TESTMODE:No ADDRDISP:No
			Refresh_Sysmem();					// まずはクリア
			SetAddMemSize();					// 増設メモリサイズ取得
		}
		break;
	case SMN_CHG_LANGUAGE:				// [データ初期化] - システム言語切替
		/* NSV5:システムメニュー先頭には必ずシステム言語切り替えが存在する */
		wincmn->setnErrToSysMenu(0);		// エラーによるシステムメニュー移行フラグOFF
		SetSampleDisp( pvPnlHndl, 0, 0, nHostView );	// TESTMODE:No ADDRDISP:No
		Refresh_Sysmem();					// まずはクリア
		SetAddMemSize();					// 増設メモリサイズ取得
		InitSystemLang();
		break;

	/////////////////////////////////////////////////////////////////
	// ＰＴ動作設定 (INIT EVENT)
	case SMN_PTACT_WRITE:				// [PT動作設定] - 設定書き込み
		SetSampleDisp( pvPnlHndl, 0, 0, nHostView );	// TESTMODE:No ADDRDISP:No
		Refresh_Sysmem();				// まずはクリア
		GetPTConfig( pvPnlHndl );
		break;

	/////////////////////////////////////////////////////////////////
	// プロジェクト設定 (INIT EVENT)
	case SMN_PJCNF_WRITE:				// [ﾌﾟﾛｼﾞｪｸﾄ設定] - 設定書き込み
		SetSampleDisp( pvPnlHndl, 0, 0, nHostView );	// TESTMODE:No ADDRDISP:No
		Refresh_Sysmem();				// まずはクリア
		GetPrjConfig( pvPnlHndl );
		break;

	/////////////////////////////////////////////////////////////////
	// パスワード設定 (INIT EVENT)
	case SMN_PASS_WRITE:				// [ﾊﾟｽﾜｰﾄﾞ設定] - 設定書き込み
		SetSampleDisp( pvPnlHndl, 0, 0, nHostView );	// TESTMODE:No ADDRDISP:No
		Refresh_Sysmem();				// まずはクリア
		GetNowPassWord( pvPnlHndl );
		break;

	/////////////////////////////////////////////////////////////////
	// 通信設定 (INIT EVENT)
	case SMN_COMU_WRITE:				// [通信設定] - 設定書き込み
		// todo 3. NS15のプロトコル画面の場合、すでに読み込んでいるため再読込みしない。
		if( nComuFlg == 0 ){
			SetSampleDisp( pvPnlHndl, 0, 0, nHostView );	// TESTMODE:No ADDRDISP:No
			Refresh_Sysmem();				// まずはクリア
			GetProfieComuInf( pvPnlHndl );
			TRACE1(("SYSTMENU : ComuInf End\n"));
			nComuFlg = 1;
		}
		break;
	case SMN_IPTBL_UP:	 				// [IPテーブルスクロールアップ]
		TRACE1(("Kick IP TABLE\n", ulFunc));
		InitIpTable();
		break;

	/////////////////////////////////////////////////////////////////
	// 画面確認 (INIT EVENT)
	case SMN_DSPDT_DISP:				// [画面データ確認] - 表示
		/* 確認表示から戻った場合はクリアしない 2000.11.29 */
		pprgGlobal = pPnlData->getprgGlobal();
		if ( pprgGlobal->gettestmode() == 0 ){
			Refresh_Sysmem();				// まずはクリア
		}
		VLA_EvntWrite( SMEM_OM_SYS, AD_DISPNO,  1, &nSmpDsp );
		VLA_EvntWrite( SMEM_OM_SYS, AD_ADRDISP, 1, &nAdrDsp );
		VLA_EvntWrite( SMEM_OM_TR, AD_HOSTDISP, 1, &nHostView );	// 2008.01.28 ﾎｽﾄ名称表示ON/OFF
		SetSampleDisp( pvPnlHndl, 0, 0, nHostView );	// TESTMODE:No ADDRDISP:No
		nDispOn = 0;
		break;

	/////////////////////////////////////////////////////////////////
	// 特殊画面 (INIT EVENT)
	case SMN_SPDSP_DSPLOG1:				// [特殊画面] - 画面表示履歴－発生順
		SetSampleDisp( pvPnlHndl, 0, 0, nHostView );	// TESTMODE:No ADDRDISP:No
		Refresh_Sysmem();				// まずはクリア
		nLogFile = 0;
		break;
	case SMN_TEST_SEND:					// [通信テスト] - 送信
		InitFinsMessage();				//   レスポンスメッセージ初期化
		break;
	case SMN_USB_UPDATE:				// [USBデバイス一覧] - 更新
		Refresh_Sysmem();				// Ver4 まずはクリア
		UsbDevUpdate(pvPnlHndl);
		break;

	/////////////////////////////////////////////////////////////////
	// ハードウェアチェック (INIT EVENT)
	case SMN_HRDCHK_LCD:				// [ﾊｰﾄﾞｳｪｱﾁｪｯｸ] - ＬＣＤチェック
		SetSampleDisp( pvPnlHndl, 0, 0, nHostView );	// TESTMODE:No ADDRDISP:No
//====================================================
// [NSV3 Porting] initializing Hardware check variables
//====================================================		
#ifdef _LINUX		
		bHTouchCheck = false;
		bHFirstCheck = false;
#endif/*_LINUX*/		
		break;
	case SMN_HRDCHK_TOUCH:				// [ﾊｰﾄﾞｳｪｱﾁｪｯｸ] - タッチスイッチチェック
//====================================================
// [NSV3 Porting] to support Touch Panel Calibrator
//====================================================		
#ifndef _LINUX
		InitTSW( pvPnlHndl );
#else		
		{
			short TR55;
			VLA_EvntRead( SMEM_OM_SYS, 55, 1, &TR55 );
			if(TR55 == 0){
				InitTSW( pvPnlHndl );
//====================================================
// [NSV3 Porting] initializing Hardware check variables
//====================================================						
				bHTouchCheck = true;
				bHFirstCheck = true;		
			}
			else{
//========================================================
// [NSV3 Porting] Added to avoid cursor display during Calibrator screen
//========================================================
#ifdef _LINUX
				DefineCursor(false);
				FlushDisplay();
#endif/*_LINUX*/


#ifdef NB_V1//暫定対応：キャリブレーションの設定ファイルが異なるため変更
				system("xinput_calibrator --no-timeout --misclick 10 --output-filename /etc/X11/xorg.conf.d/99-tslib-touch.conf");
				system("/usr/bin/CalibrationChk.sh");
#else
				system("xinput_calibrator --no-timeout --misclick 10 --output-filename /usr/local/XSGX/share/X11/xorg.conf.d/99-calibration.conf");
				system("/bin/CalibrationChk.sh");
#endif
				execute_reset();
			}

		}
#endif
		break;

	/////////////////////////////////////////////////////////////////
	// 特殊機能実行 (INIT EVENT) 2001.03.08 T.Shimizu
	case SMN_SPECIAL_FUNCTION:			// [特殊機能] - 起動
		// 特殊機能リストファイル(/r0/extprog.lst)作成
		// V200E-025 システム言語取得位置を変更 2002.01.15 T.Shimizu
		/// todo 2. [NSV700] 多言語対応：日本語以外すべて英語で表記させる
		nLang = (u_int32)wincmn->getnSysLangType();
		if ( wincmn->getnSysLangType() > LANG_JPN ) { nLang=LANG_ENG; }
		nret32 = getExtProgList( nLang );
		VLA_EvntWrite( SMEM_OM_SYS, AD_FUNCNO,  1, &nSPFuncNo );
		break;

	/////////////////////////////////////////////////////////////////
	// ビデオ調整書き込み (INIT EVENT) 2002.04.01 T.Shimizu
	case SMN_VIDEO_SET:					// [ビデオ調整] - 入力モード設定
	{									//[NSV3 Porting]: tp resolve cross initialization error
		nVideoMode = (short)IPSSVideoInputType( pvPnlHndl );
		VLA_EvntWrite( SMEM_OM_SYS, AD_VIDEOMODE, 1, &nVideoMode );
		VLA_EvntRead ( SMEM_OM_SYS, AD_VIDEOCH,   1, &nVideoCh );
		if( nVideoCh == 2 ){
			SetVideoFrame( VIDEO_RGB );
		}else{
			SetVideoFrame( VIDEO_VIDEO1 );
		}
		
		///[NSV626] ビデオモード設定対応 2005.11.09
		///$TR35にvideo.iniのdeinterlace_modeキーの値をｾｯﾄ
		char	cIniData[32]	= { 0 };
		int		nLen			= 0;
		short	nMode			= 0;

		nLen = PNLGetPrivateProfileString( "video", "deinterlace_mode", "0", cIniData, 32, "/r0/etc/video.ini");
		if( nLen > 0 ){ 
			nMode = atoi( cIniData );
			if( nMode < 0 || nMode > 2 ){ nMode = 0; }
		}
		VLA_EvntWrite( SMEM_OM_TR, AD_VIDEODISPMODE, 1, &nMode );
	}
		break;

	/////////////////////////////////////////////////////////////////
	// キャプチャデータ表示 (INIT EVENT) 2004.04.13 s.okui
	case SMN_CAPTURE_LEFTTOP:
	case SMN_CAPTURE_RIGHTTOP:
	case SMN_CAPTURE_LEFTBOTTOM:
	case SMN_CAPTURE_RIGHTBOTTOM:
		UnionDrawArea( pvPnlHndl, ulFunc );
		break;

	/////////////////////////////////////////////////////////////////
	// データトレース(ホスト選択) (INIT EVENT) 2005.09.29 s.okui
	case SMN_SELECTHOST_INIT:
		SelectHost_Init( pvPnlHndl );
		break;

	/////////////////////////////////////////////////////////////////
	// todo 1. 2007.04.16 [NSV700]ホスト設定変更 (INIT EVENT) 
	case SMN_HOSTDISP_INIT:
		SettingHostInfo_Init( pvPnlHndl );
		break;

	/////////////////////////////////////////////////////////////////
	// [タグ照合] - タグ照合開始	[NSV8_CIP]
	case SMN_TAGCHECK_PROGRESS:
		wincmn->setnErrToSysMenu(0);		// エラーによるシステムメニュー移行フラグをOFFすることにより、タッチをenableします。
		TgChkStartTagCheck(pvPnlHndl);		// タグ照合を開始します。
		break;

	/////////////////////////////////////////////////////////////////
	
	/////////////////////////////////////////////////////////////////
	// [タグ照合結果表示] - リストファイル作成	[NSV8_CIP]
	case SMN_TAGCMPER_DISP:			// 
		MakTagCompList();
		break;

	/////////////////////////////////////////////////////////////////
	// 処理なし
	default :
		break;
	}

	return (nSts);

}

// ==========================================================================
/**
* SYSTMENUQuit(システムメニュー用ユーザ拡張関数の終了イベント処理) \n
*   ユーザ関数が設定された部品の終了イベント処理を実行する\n
* 
* @param	void				*pvPnlHndl		I:部品ハンドル
*
* @return	0のみ\n
*
* @see		IPSSCallUserDllFunc
* @note		NSV7:IPｱﾄﾞﾚｽﾃｰﾌﾞﾙのﾃﾞｰﾀ領域解放ﾀｲﾐﾝｸﾞを変更
* @todo 1.	[NSV802] NS15対応 プロトコル設定画面の場合はクリアしない
*/
// ==========================================================================
short	SYSTMENUQuit (
		void			*pvPnlHndl)		// ユーザ部品インターフェース構造体
{
	ASSERT(pvPnlHndl != NULL);

	PUF_SYS_MENU	pudtBuf, pudtBufx;	// ユーザデータの構造体
	DWORD			lwSize;				// ユーザデータのサイズ
	PPANEL_USER_DLL	pPnlData = (PPANEL_USER_DLL) pvPnlHndl;
	short			nSts = 0;			// 本関数のリターンステータス（０：エラー無し）
	UINT			ulFunc;

	PPANEL_RUN_GLOBAL	pprgGlobal = pPnlData->getprgGlobal();

	/// ユーザ関数のデータポインタを取得する
	pudtBuf = (PUF_SYS_MENU)IPSSGetMyExUsrData(pvPnlHndl, &lwSize, (void**)&pudtBufx);
	if ( pudtBuf == NULL ) return( nSts );
	
	// todo 1. 
	const WORD wCrntPage = pprgGlobal->getrunwindow()->getcrntpage();

	/// 指定された機能を処理する
#ifdef _LINUX
	ulFunc = pudtBuf->unSysFunc;
	IPSSChgEndian32( (long *)&ulFunc );
	switch (ulFunc) {
#else /*LINUX*/
	switch (pudtBuf->unSysFunc) {
#endif /*LINUX*/

	/////////////////////////////////////////////////////////////////
	// 画面確認 (QUIT EVENT)
	case SMN_DSPDT_DISP:				// [画面データ確認] - 表示
		pprgGlobal = pPnlData->getprgGlobal();
		if ( nDispOn == 1 && pprgGlobal->gettestmode() ){
			SetSampleDisp( pvPnlHndl, nDispOn, nAdrDsp, nHostView );	// [表示]ボタン押下の場合はテストモード
		}
		break;

	/////////////////////////////////////////////////////////////////
	// 特殊画面選択 (QUIT EVENT)
	case SMN_SPDSP_DSPLOG1:				// [特殊画面] - 画面表示履歴－発生順
		/* 履歴表示への切り換えでなければ関連ファイル削除 */
		if ( nLogFile == 0 ){
			DelTempLogFile();
		}
		/* 外部プログラム起動リストを削除 2001.03.13 T.Shimizu */
		unlink( PROGLISTOUTPUT );
		break;

	/////////////////////////////////////////////////////////////////
	// 通信設定 (QUIT EVENT)
	case SMN_COMU_WRITE:				// [通信設定] - 設定書き込み
//====================================================
// [NSV3 Porting] Case statement with a declaration needs to be in block, planio 347
//====================================================
#ifdef _LINUX
	{
#endif //_LINUX
		// todo 1. NS15のプロトコル設定画面の切り替えおよび、
		// 通信設定からの詳細ボタン押下での画面切り替えは設定中なので終了処理を実行しない
		
		// 通信設定からのプロトコル設定画面への以降かどうかを$TRの値でチェック
		short nNowSetting = 0;
		VLA_EvntRead( SMEM_OM_SYS, AD_PROTOCOL_SET_XGA, 1, &nNowSetting );
		
		// 設定中であった場合処理しない
		if( nNowSetting ){ 
			// プロトコル設定ページからのフレームページの初期化
			if( ISXGAProtocolSysPage( wCrntPage ) ){
				short nFramePage = 0;
				VLA_EvntWrite(SMEM_OM_SYS, AD_FRAME, 1, (PSHORT)&nFramePage);
				nNowSetting = 0;
				VLA_EvntWrite( SMEM_OM_SYS, AD_PROTOCOL_SET_XGA, 1, &nNowSetting );
			}
			return nSts; 
		}
		
		FreeIpTable();					/* NSV7:IPｱﾄﾞﾚｽﾃｰﾌﾞﾙ領域解放 */
		nComuFlg = 0;					/* NSV5:通信設定読み込みﾌﾗｸﾞｸﾘｱ */
		// todo 1. 設定中フラグOFF
		nNowSetting = 0;
		VLA_EvntWrite( SMEM_OM_SYS, AD_PROTOCOL_SET_XGA, 1, &nNowSetting );

//====================================================
// [NSV3 Porting] Case statement with a declaration needs to be in block, planio 347
//====================================================
#ifdef _LINUX
	}
#endif //_LINUX
		
		
		break;

	/////////////////////////////////////////////////////////////////
	// ＩＰアドレステーブル (QUIT EVENT)
	case SMN_IPTBL_UP:	 				// [IPテーブルスクロールアップ]
		GetIpTable();					/* 画面設定情報を取得する */
		break;


	/////////////////////////////////////////////////////////////////
	// APT01-190 画面終了時にﾌﾟﾛｼﾞｪｸﾄﾏｸﾛﾃﾞｰﾀを解放する 2001.11.04 T.Shimizu
	// プロジェクト設定 (QUIT EVENT)
	// パスワード設定   (QUIT EVENT)
	case SMN_PJCNF_WRITE:				// [ﾌﾟﾛｼﾞｪｸﾄ設定] - 設定書き込み
	case SMN_PASS_WRITE:				// [ﾊﾟｽﾜｰﾄﾞ設定] - 設定書き込み
		FreeMacroData();
		break;

	/////////////////////////////////////////////////////////////////
	// NSV6 キャプチャデータ表示 2004.04.01 s.okui
	case SMN_CAPTURE_LEFTTOP:			// [キャプチャデータ表示] - 左上
		VideoCap_Quit( pvPnlHndl );
		break;

	/////////////////////////////////////////////////////////////////
	// 無し
	default	:
		break;
	}

	return (nSts);

}

// ==========================================================================
/**
* SYSTMENURefresh(システムメニュー用ユーザ拡張関数の描画イベント処理) \n
*   ユーザ関数が設定された部品の描画イベント処理を実行する\n
* 
* @param	void				*pvPnlHndl		I:部品ハンドル
*
* @return	1 : 標準の描画処理を行う\n
*			0 : 標準の描画処理を行わない\n
*
* @see		IPSSCallUserDllFunc
*/
// ==========================================================================
#ifndef _LINUX
extern "C" __declspec(dllexport)
#endif /*!LINUX*/
short	SYSTMENURefresh (
		void			*pvPnlHndl)		// ユーザ部品インターフェース構造体
{
	PUF_SYS_MENU	pudtBuf, pudtBufx;	// ユーザデータの構造体
	DWORD			lwSize;				// ユーザデータのサイズ
	PPANEL_USER_DLL	pPnlData = (PPANEL_USER_DLL) pvPnlHndl;
	short			nSts = 1;			// 本関数のリターンステータス
	UINT			ulFunc;

	/// ユーザ関数のデータポインタを取得する
	pudtBuf = (PUF_SYS_MENU)IPSSGetMyExUsrData(pvPnlHndl, &lwSize, (void**)&pudtBufx);

	/// 指定された機能を処理する
#ifdef _LINUX
	ulFunc = pudtBuf->unSysFunc;
	IPSSChgEndian32( (long *)&ulFunc );
	switch (ulFunc) {
#else /*LINUX*/
	switch (pudtBuf->unSysFunc) {
#endif /*_LINUX*/

	/////////////////////////////////////////////////////////////////
	case SMN_INIT_PROJ:					// [データ初期化] - 画面データ初期化
		TRACE1(("SYSTMENU : Refresh (SMN_INIT_PROJ)\n"));
		break;

	/////////////////////////////////////////////////////////////////
	case SMN_HRDCHK_TOUCH:				// [ﾊｰﾄﾞｳｪｱﾁｪｯｸ] - タッチスイッチチェック
		nSts = (short) DrawTSW( pvPnlHndl );
		break;

	/////////////////////////////////////////////////////////////////
	case SMN_PASS_ALTERPASS:			// [ﾊﾟｽﾜｰﾄﾞ設定] - 入力用共通
		SetPasswordFlg( pvPnlHndl );
		break;

	case SMN_PASS_LVL1SEL:				// [ﾊﾟｽﾜｰﾄﾞ設定] - レベル１選択
	case SMN_PASS_LVL2SEL:				// [ﾊﾟｽﾜｰﾄﾞ設定] - レベル２選択
	case SMN_PASS_LVL3SEL:				// [ﾊﾟｽﾜｰﾄﾞ設定] - レベル３選択
	case SMN_PASS_LVL4SEL:				// [ﾊﾟｽﾜｰﾄﾞ設定] - レベル４選択
	case SMN_PASS_LVL5SEL:				// [ﾊﾟｽﾜｰﾄﾞ設定] - レベル５選択
	case SMN_PASS_WRITE:				// [ﾊﾟｽﾜｰﾄﾞ設定] - 設定書き込み
		ClrPasswordFlg( pvPnlHndl );
		break;

	/////////////////////////////////////////////////////////////////
	// NSV6 キャプチャデータ表示 2004.04.01 s.okui
	case SMN_CAPTURE_ALLPAGE:			// [キャプチャデータ表示] - データ表示(全画面)
		DispCaptureData( pvPnlHndl, VCAP_DISP_ALLPAGE );
		nSts = 0;
		break;
	case SMN_CAPTURE_REALSIZE:			// [キャプチャデータ表示] - データ表示(原寸)
		DispCaptureData( pvPnlHndl, VCAP_DISP_REALSIZE );
		nSts = 0;
		break;
	case SMN_CAPTURE_LEFTTOP:			// [キャプチャデータ表示] - データ表示(左上)
		DispCaptureData( pvPnlHndl, VCAP_DISP_LEFTTOP );
		nSts = 0;
		break;
	case SMN_CAPTURE_RIGHTTOP:			// [キャプチャデータ表示] - データ表示(右上)
		DispCaptureData( pvPnlHndl, VCAP_DISP_RIGHTTOP );
		nSts = 0;
		break;
	case SMN_CAPTURE_LEFTBOTTOM:		// [キャプチャデータ表示] - データ表示(左下)
		DispCaptureData( pvPnlHndl, VCAP_DISP_LEFTBOTTOM );
		nSts = 0;
		break;
	case SMN_CAPTURE_RIGHTBOTTOM:		// [キャプチャデータ表示] - データ表示(右下)
		DispCaptureData( pvPnlHndl, VCAP_DISP_RIGHTBOTTOM );
		nSts = 0;
		break;	

	/////////////////////////////////////////////////////////////////
	// [タグ照合] - プログレスバー更新	[NSV8_CIP]
	case SMN_TAGCHECK_PROGRESS:
		TgChkRefreshTagCheck(pvPnlHndl);
		break;

	/////////////////////////////////////////////////////////////////
	// 処理なし
	default :
		break;
	}

	return (nSts);

}

// ==========================================================================
/**
* SYSTMENUOnEvent(システムメニュー用ユーザ拡張関数のタッチオンイベント処理) \n
*   ユーザ関数が設定された部品のタッチオンイベント処理を実行する\n
*   システムメニューの機能ID毎に専用の処理を実行する
* 
* @param	void				*pvPnlHndl		I:部品ハンドル
*
* @return	1 : 標準の描画処理を行う\n
*			0 : 標準の描画処理を行わない\n
*
* @see		IPSSCallUserDllFunc
* @note		NSV7:[NSJ]ｺﾝﾄﾛｰﾗ転送実行ﾁｪｯｸ関数の呼び出しを追加\n
* 			2006.02.14 [NSV660] 通信設定ｼﾘｱﾙA,B△ﾎﾞﾀﾝ追加
* @todo 1. 2007.04.16 [NSV700]:ホスト設定変更用ONイベント処理追加
*/
// ==========================================================================
/****************************************************************************/
/* 符号  : REV	:  作成者	  : 作成日 :				理由				*/
/*-------:------:-------------:--------:------------------------------------*/
/* *A*	 :	MV	: OSK 大貫	  :02/12/12:三菱通信設定用フレームへの切替処理	*/
/*		 :		:			  :		   :追加								*/
/*-------:------:-------------:--------:------------------------------------*/
/*		 :		:			  :		   :									*/
/****************************************************************************/
#ifndef _LINUX
extern "C" __declspec(dllexport)
#endif /*!LINUX*/
short	SYSTMENUOnEvent (
		void			*pvPnlHndl)		// ユーザ部品インターフェース構造体
{
	PUF_SYS_MENU	pudtBuf, pudtBufx;	// ユーザデータの構造体
	DWORD			lwSize;				// ユーザデータのサイズ
	short			nSts = 1;			// 本関数のリターンステータス
	UINT			ulFunc;
	short			nret;
	u_int8			bLANType;			/* Ethernetﾎﾟｰﾄ有無 */
	u_int32			data;				/* モデルチェック用 */

	/// ユーザ関数のデータポインタを取得する
	pudtBuf = (PUF_SYS_MENU)IPSSGetMyExUsrData(pvPnlHndl, &lwSize, (void**)&pudtBufx);

	/// 指定された機能を処理する
#ifdef _LINUX
	ulFunc = pudtBuf->unSysFunc;
	IPSSChgEndian32( (long *)&ulFunc );
	TRACE1(("SYSMENU : OnEvent(%ld)\n", ulFunc));
	switch (ulFunc) {
#else /*LINUX*/
	switch (pudtBuf->unSysFunc) {
#endif /*LINUX*/

	/////////////////////////////////////////////////////////////////
	// 通信設定 (ON EVENT)
	case SMN_IPTBL_UP:	 				// [IPテーブルスクロールアップ]
		ScrIpTable( -1 );
		break;
	case SMN_IPTBL_DOWN: 				// [IPテーブルスクロールダウン]
		ScrIpTable( 1 );
		break;

	/////////////////////////////////////////////////////////////////
	// 特殊画面選択 (ON EVENT)
	case SMN_SPDSP_DSPLOG1:				// [特殊画面] - 画面表示履歴－発生順
		TRACE1(("--- OpeLogDsp On [0] ---\n"));
		Refresh_Sysmem();				// まずはクリア
		nLogFile = 1;
		MakOpeTxt( 0, NULL, pprgGlobal );/*[NSV720]2008.3.11*/
		break;
	case SMN_SPDSP_DSPLOG2:				// [特殊画面] - 画面表示履歴－頻度順
		TRACE1(("--- OpeLogDsp On [1] ---\n"));
		Refresh_Sysmem();				// まずはクリア
		nLogFile = 1;
		MakOpeTxt( 1, NULL, pprgGlobal );/*[NSV720]2008.3.11*/
		break;
	case SMN_SPDSP_ALMLOG1:				// [特殊画面] - エラー（ID=アラーム履歴）－発生順
		TRACE1(("--- MakErrTxt On [0] ---\n"));
		Refresh_Sysmem();				// まずはクリア
		nLogFile = 1;
		MakErrTxt( 0, NULL );
		TRACE1(("--- End SMN_SPDSP_ALMLOG1 ---\n"));
		break;
	case SMN_SPDSP_ALMLOG2:				// [特殊画面] - エラー（ID=アラーム履歴）－頻度順
		TRACE1(("--- MakErrTxt On [1] ---\n"));
		Refresh_Sysmem();				// まずはクリア
		nLogFile = 1;
		MakErrTxt( 1, NULL );
		TRACE1(( "--- End SMN_SPDSP_ALMLOG2 ---\n"));
		break;
	case SMN_SPDSP_PRGCONS:				// [特殊画面] - ﾌﾟﾛｸﾞﾗﾐﾝｸﾞｺﾝｿｰﾙ
		/* 通信禁止チェック 2000.08.20 */
		nret = IPSSGetPanelStatus(pvPnlHndl);
		if ( nret == 3 ) return( 0 );
		Refresh_Sysmem();				// まずはクリア
		TRACE1(("\nPRCN Init Start\n"));
		nSts = Pr_Init();
		TRACE1(("PRCN Init Check(nSts=%d)", nSts));
		break;
	case SMN_SPDSP_DEVMON:				// [特殊画面] - デバイスモニタ
		/* 通信禁止チェック 2000.08.20 */
		nret = IPSSGetPanelStatus(pvPnlHndl);
		TRACE1(("\n ----- IPSSGetPanelStatus return=%d\n\n", nret));
		if ( nret == 3 ){
			nStsKeep=0;
			return( 0 );
		}
		Refresh_Sysmem();				// まずはクリア
		TRACE1(("\nDMON Init Start\n"));
		nSts = Dm_Init( 0, IPW_DEVICEMON );
		nStsKeep=nSts;
		TRACE1(("DMON Init Check(nSts=%d)\n", nSts));
		break;

	/////////////////////////////////////////////////////////////////
	// ＮＳＪ簡易バックアップ (ON EVENT)
	case SMN_NSJ_MEMCARD_TRANS:			// [NSJ] - 既存メモリカード転送
	case SMN_NSJ_CTRL_TRANS:			// [NSJ] - コントローラ側転送
		nSts = NSJ_ChkTrans();
		nStsKeep=nSts;
		break;

	/////////////////////////////////////////////////////////////////
	// ハードウェアチェック (ON EVENT)
	case SMN_HRDCHK_LED:				// [ﾊｰﾄﾞｳｪｱﾁｪｯｸ] - ＬＥＤチェック
	case SMN_HRDCHK_LCD:				// [ﾊｰﾄﾞｳｪｱﾁｪｯｸ] - ＬＣＤチェック
	case SMN_HRDCHK_BLIGHT:				// [ﾊｰﾄﾞｳｪｱﾁｪｯｸ] - バックライトチェック
		if( IsDspChg() ) return( 0 );
		break;
	case SMN_HRDCHK_TOUCH:				// [ﾊｰﾄﾞｳｪｱﾁｪｯｸ] - タッチスイッチチェック
		if( IsDspChg() ) return( 0 );
		nSts = (short) ClickTSWRect( pvPnlHndl );
		ClrTouchCnt( pvPnlHndl );
		break;

	/////////////////////////////////////////////////////////////////
	// 通信選択ボタン（ON EVENT）
	case SMN_COMU_ALNK:					//	[通信設定] - 上位リンクＡ（通信選択）代用
		CheckVenderProtocol(pvPnlHndl,CP_A,KEY_BTN_DWN);// ▽ボタン押下で選択プロトコル変更
		break;

	case SMN_COMU_ABAR:					//	[NSV660][通信設定] - バーコードA（通信選択）代用
		CheckVenderProtocol(pvPnlHndl,CP_A,KEY_BTN_UP);// △ボタン押下で選択プロトコル変更
		break;

	case SMN_COMU_BLNK:					//	[通信設定] - 上位リンクＢ（通信選択）代用
		CheckVenderProtocol(pvPnlHndl,CP_B,KEY_BTN_DWN);// ▽ボタン押下で選択プロトコル変更
		break;

	case SMN_COMU_BBAR:					//	[NSV660][通信設定] - バーコードB（通信選択）代用
		CheckVenderProtocol(pvPnlHndl,CP_B,KEY_BTN_UP);// △ボタン押下で選択プロトコル変更
		break;


	/////////////////////////////////////////////////////////////////
	// 通信設定用フレーム切り換え (ON EVENT)
	case SMN_COMU_ANON:					// [通信設定] - シリアルA 詳細	*A*
	case SMN_COMU_BNON:					// [通信設定] - シリアルB 詳細	*A*
		if( IsXGAResolution() ){
			ChangeXGAProtocolPage( pvPnlHndl, ulFunc );
		}else{
			ChangeProtocolPage( pvPnlHndl, ulFunc );
		}
		break;
		
	case SMN_COMU_ENON:					// [通信設定] - Ethernet 使用しない
	case SMN_COMU_CNON:					// [通信設定] - Controller Link 使用しない
		if ( ulFunc == SMN_COMU_CNON ){
			return( 0 );		/* CLK使用しない場合は処理無し */
		}
		ChangeNoUsePage( pvPnlHndl, ulFunc );
		break;

	case SMN_COMU_EUSE:					// [通信設定] - Ethernet 使用する
		bLANType = getLANcinfo();
		if(bLANType != 1){
			return( 0 );	/* XX00 Ethernet無しモデル */
		}
		ChangeEthernetPage( pvPnlHndl, ulFunc );
		break;
		
	case SMN_COMU_CUSE:					// [通信設定] - Controller Link 使用する
		TRACE1(("Frame Change(%d)\n", (ulFunc - SMN_COMU_ANON)));
		/* Ver4 APTモデルチェック（EtherNet有無）を関数で行なう 2003.01.06 */
		/* CLK切り換えチェック追加　2001.09.06 */
			VLA_EvntRead ( SMEM_OM_SYS, AD_CLK, 1, &nret );
			if( nret == 0 ){				
				return( 0 );	/* CLK設定変更禁止 */
			}
		ChangeCLKPage(pvPnlHndl, ulFunc);	/*A*/
		break;

	/////////////////////////////////////////////////////////////////
	// パスワード選択 (ON EVENT)
	case SMN_PASS_LVL1SEL:				// [ﾊﾟｽﾜｰﾄﾞ設定] - レベル１選択
	case SMN_PASS_LVL2SEL:				// [ﾊﾟｽﾜｰﾄﾞ設定] - レベル２選択
	case SMN_PASS_LVL3SEL:				// [ﾊﾟｽﾜｰﾄﾞ設定] - レベル３選択
	case SMN_PASS_LVL4SEL:				// [ﾊﾟｽﾜｰﾄﾞ設定] - レベル４選択
	case SMN_PASS_LVL5SEL:				// [ﾊﾟｽﾜｰﾄﾞ設定] - レベル５選択
#ifdef _LINUX
		ClickLevelBtn( pvPnlHndl, ulFunc-SMN_PASS_LVL1SEL );
#else
		ClickLevelBtn( pvPnlHndl, pudtBuf->unSysFunc-SMN_PASS_LVL1SEL );
#endif
		break;

	/////////////////////////////////////////////////////////////////
	// 通信テスト (ON EVENT)
	case SMN_SPDSP_CMTEST:				// [特殊画面] - 通信テスト
		/* 通信禁止チェック 2000.08.20 */
		nret = IPSSGetPanelStatus(pvPnlHndl);
		if ( nret == 3 ) return( 0 );
		TRACE1(("SYSTMENU : 通信テスト OnEvent\n"));
		Refresh_Sysmem();				// まずはクリア
		Ts_Init();
		break;
	case SMN_TEST_SEND:					// [通信テスト] - 送信
		TRACE1(("SYSTMENU : FinsTest OnEvent\n"));
		// [NSV800] CIP通信テスト対応
		Ts_SendRcv( pvPnlHndl );
		break;

	/////////////////////////////////////////////////////////////////
	// NSV6 キャプチャデータ表示 2004.04.01 s.okui
	case SMN_CAPTURE_ALLPAGE:
	case SMN_CAPTURE_REALSIZE:
	case SMN_CAPTURE_LEFTTOP:
	case SMN_CAPTURE_RIGHTTOP:
	case SMN_CAPTURE_LEFTBOTTOM:
	case SMN_CAPTURE_RIGHTBOTTOM:
		nSts = 0;
		break;

	/////////////////////////////////////////////////////////////////
	// データトレース(ホスト選択) 2005.09.29 s.okui
	case SMN_SELECTHOST_SCROLLUP:
		SelectHost_Scroll( SELECTHOST_SCROLL_UP );
		break;
	case SMN_SELECTHOST_SCROLLDOWN:
		SelectHost_Scroll( SELECTHOST_SCROLL_DOWN );
		break;

	/////////////////////////////////////////////////////////////////
	// todo 1. ホスト設定変更用スクロール処理追加
	case SMN_HOSTDISP_SCROLLUP:
		SettingHostInfo_Scroll( SELECTHOST_SCROLL_UP );
		break;
	case SMN_HOSTDISP_SCROLLDOWN:
		SettingHostInfo_Scroll( SELECTHOST_SCROLL_DOWN );
		break;
	default :
		break;
	}

	TRACE1(("--- ON EVENT End(%d) ---\n", nSts));
	return (nSts);

}

// ==========================================================================
/**
* SYSTMENUOffEvent(システムメニュー用ユーザ拡張関数のタッチオフイベント処理) \n
*   ユーザ関数が設定された部品のタッチオフイベント処理を実行する\n
*   システムメニューの機能ID毎に専用の処理を実行する
* 
* @param	void				*pvPnlHndl		I:部品ハンドル
*
* @return	1 : 標準の描画処理を行う\n
*			0 : 標準の描画処理を行わない\n
*
* @see		IPSSCallUserDllFunc
* @note		NSV7:[NSJ]ﾒﾓﾘｶｰﾄﾞ転送実行処理追加
* @todo 1. 2007.04.16 [NSV700]:ホスト設定変更用OFFイベント処理追加
*/
// ==========================================================================
/****************************************************************************/
/* 符号  : REV	:  作成者	  : 作成日 :				理由				*/
/*-------:------:-------------:--------:------------------------------------*/
/* *A*	 :	MV	: OSK 大貫	  :02/12/12:三菱通信設定用フレームへの切替処理	*/
/*		 :		:			  :		   :追加								*/
/*-------:------:-------------:--------:------------------------------------*/
/*		 :		:			  :		   :									*/
/****************************************************************************/
#ifndef _LINUX
extern "C" __declspec(dllexport)
#endif /*!LINUX*/
short	SYSTMENUOffEvent (
		void			*pvPnlHndl)		// ユーザ部品インターフェース構造体
{
	PUF_SYS_MENU	pudtBuf, pudtBufx;	// ユーザデータの構造体
	DWORD			lwSize;				// ユーザデータのサイズ
	short			nSts = 1;			// 本関数のリターンステータス
	UINT			ulFunc;

	RECT			rFrame;
	short			nPT;

	/// ユーザ関数のデータポインタを取得する
	pudtBuf = (PUF_SYS_MENU)IPSSGetMyExUsrData(pvPnlHndl, &lwSize, (void**)&pudtBufx);

	/// 指定された機能を処理する
#ifdef _LINUX
	ulFunc = pudtBuf->unSysFunc;
	IPSSChgEndian32( (long *)&ulFunc );
	switch (ulFunc) {
#else /*LINUX*/
	switch (pudtBuf->unSysFunc) {
#endif /*LINUX*/

	/////////////////////////////////////////////////////////////////
	// データ初期化 (OFF EVENT)
	case SMN_INIT_PROJ:					// [データ初期化] - 画面データ初期化
		TRACE1(("SYSTMENU : OffEvent (SMN_INIT_PROJ)\n"));
#ifndef _LINUX
 		InitPrjData(pvPnlHndl, 1);
#else
 		{
 			short TR54 = 0;
 			VLA_EvntRead( SMEM_OM_SYS, AD_SYSLANG+4, 1, &TR54 );
 			if(TR54==0)
 				InitPrjData(pvPnlHndl, 1);
 			else if(TR54==1)
 				InitMemoryCard(pvPnlHndl, 1);
 		}
#endif
		break;
	case SMN_INIT_DSPLOG:				// [データ初期化] - 画面表示履歴初期化
		InitDisplayLog(pvPnlHndl);
		break;
	case SMN_INIT_ALMLOG:				// [データ初期化] - アラーム履歴初期化
		InitAlarmLog(pvPnlHndl);
		break;
	case SMN_INIT_TRDDAT:				// [データ初期化] - トレンドデータ初期化
		InitTrendData(pvPnlHndl);
		break;
	case SMN_INIT_INPLOG:				// [データ初期化] - 入力履歴初期化
		InitInputLog(pvPnlHndl);
		break;
	case SMN_INIT_ERRLOG:				// [データ初期化] - エラー履歴初期化
		InitErrorLog(pvPnlHndl);
		break;
	case SMN_INIT_HBHW:					// [データ初期化] - HB/SW初期化
		InitHBHW(pvPnlHndl);
		break;
	case SMN_CHG_LANGUAGE:				// [データ初期化] - システム言語切替
		ChgSystemLanguage(pvPnlHndl);
		break;
	case SMN_SAVE_ALMLOG:				// [データ初期化] - アラーム履歴保存
		SaveAlarmLog(pvPnlHndl);
		break;
	case SMN_SAVE_TRDDAT:				// [データ初期化] - トレンドデータ保存
		SaveTrendData(pvPnlHndl);
		break;
	case SMN_SAVE_INPLOG:				// [データ初期化] - 入力履歴保存
		SaveInputLog(pvPnlHndl);
		break;
	case SMN_SAVE_ERRLOG:				// [データ初期化] - エラー履歴保存
		SaveErrorLog(pvPnlHndl);
		break;
	case SMN_CF_POWEROFF:				// [データ初期化] - メモリカード取外し
		//========================================================================================
		//  [NSV3 Porting] :event for SD and USB
		//========================================================================================
#ifndef _LINUX
		IPSSCFPullOut(pvPnlHndl,1);
#else		//NSv3 porting: taking event for removing MemoryCard and USB
	{
		short TR53 = 0;
		VLA_EvntRead( SMEM_OM_SYS, AD_SYSLANG+3, 1, &TR53 );
#ifdef NB_V1//暫定対応//TODO(NB_V1):SDカード対応する（現在はUSB固定のためTR53は無視）
		IPSSCFPullOut(pvPnlHndl,1);
#else
		if(TR53==0)
			IPSSCFPullOut(pvPnlHndl,1);
		else
			IPSSUSBPullOut(pvPnlHndl,1);
#endif//NB_V1:暫定対応		

	}
#endif
		break;

	/////////////////////////////////////////////////////////////////
	// ＰＴ動作設定 (OFF EVENT)
	case SMN_PTACT_WRITE:				// [PT動作設定] - 設定書き込み
		SetPTConfig( pvPnlHndl );
		break;

	/////////////////////////////////////////////////////////////////
	// プロジェクト設定 (OFF EVENT)
	case SMN_PJCNF_WRITE:				// [ﾌﾟﾛｼﾞｪｸﾄ設定] - 設定書き込み
		SetPrjConfig( pvPnlHndl );
		break;

	/////////////////////////////////////////////////////////////////
	// パスワード設定 (OFF EVENT)
	case SMN_PASS_WRITE:				// [ﾊﾟｽﾜｰﾄﾞ設定] - 設定書き込み
		SetNewPassWord( pvPnlHndl );
		break;

	/////////////////////////////////////////////////////////////////
	// 通信設定 (OFF EVENT)
	case SMN_COMU_WRITE:				// [通信設定] - 設定書き込み
		SetProfieComuInf( pvPnlHndl );
		break;

	/////////////////////////////////////////////////////////////////
	// 画面確認 (OFF EVENT)
	case SMN_DSPDT_DISP:				// [画面データ確認] - 表示
		TRACE1(( "--- DspCheck OFF (Addr Flg = %d)---\n", nAdrDsp));
		/* テストモード移行処理OFFイベントで実施 2000.10.18 */
		nDispOn = 1;
		VLA_EvntRead ( SMEM_OM_SYS, AD_DISPNO,  1, &nSmpDsp );
		VLA_EvntRead ( SMEM_OM_SYS, AD_ADRDISP, 1, &nAdrDsp );
		VLA_EvntRead ( SMEM_OM_TR,  AD_HOSTDISP,1, &nHostView);	// $TR33の値を読込 2008.01.28
		SetSampleDisp( pvPnlHndl, 1, 0, nHostView);// ﾎｽﾄ名称表示切替用の引数追加 2008.01.28
		break;

	/////////////////////////////////////////////////////////////////
	// 特殊画面 (OFF EVENT)
	case SMN_SPDSP_DEVMON:				// [特殊画面] - デバイスモニタ
		return( nStsKeep );
		break;
	case SMN_SPDSP_VERSION:				// [特殊画面] - バージョン表示
		VersionDisp(pvPnlHndl);			// バージョン表示処理追加 2000.10.03
		break;
	case SMN_USB_UPDATE:				// [USBデバイス一覧] - 更新
		UsbDevUpdate(pvPnlHndl);		// Ver4 USBデバイス名称の取得・表示
		break;

	/////////////////////////////////////////////////////////////////
	// ハードウェアチェック (OFF EVENT)
	case SMN_HRDCHK_TOUCH:				// [ﾊｰﾄﾞｳｪｱﾁｪｯｸ] - タッチスイッチチェック
		if( IsDspChg() ) return( 0 );
		break;

	/////////////////////////////////////////////////////////////////
	// ＮＳＪ簡易バックアップ (OFF EVENT)
	case SMN_NSJ_MEMCARD_TRANS:			// [NSJ] - 既存メモリカード転送実行
		if( nStsKeep ){
			nSts = NSJ_execPrg((u_int32)NSCFTRANSFER);
		}else{
			nSts = 0;
		}
		break;

	/////////////////////////////////////////////////////////////////
	// 通信設定用フレーム切り換え (OFF EVENT)
	case SMN_COMU_ANON:					// [通信設定] - シリアルA 詳細	*A*
	case SMN_COMU_BNON:					// [通信設定] - シリアルB 詳細	*A*
	case SMN_COMU_ENON:					// [通信設定] - Ethernet 使用しない
	case SMN_COMU_EUSE:					// [通信設定] - Ethernet 使用する
	case SMN_COMU_CNON:					// [通信設定] - Controller Link 使用しない
	case SMN_COMU_CUSE:					// [通信設定] - Controller Link 使用する
		/* フレーム切り換えで表示が切り換わらない場合がある件対策 2000.10.20 */
		/* APT20-414 NS-10,7の時の再描画範囲を変更 2002.03.05 T.Shimizu */
		nPT = GetTypeFromHWInfo();	
		if( nPT == 12 ){
			rFrame.left   = 400;
			rFrame.top    = 120;
			rFrame.right  = 760;
			rFrame.bottom = 492;
		} else if( nPT == 15 ){
			;			// NS15 ????
			rFrame.left   = 400;
			rFrame.top    = 120;
			rFrame.right  = 760;
			rFrame.bottom = 492;
		} else {
			rFrame.left   = 328;
			rFrame.top    = 124;
			rFrame.right  = 620;
			rFrame.bottom = 412;
		}
		IPSSDispAllPage( pvPnlHndl, DRAW_CHANGED, &rFrame );
		break;

	/////////////////////////////////////////////////////////////////
	// 言語番号UP/DOWN (OFF EVENT)
	case SMN_PJCNF_LANGUP:				// [ﾌﾟﾛｼﾞｪｸﾄ設定] - 表示言語番号UP
	case SMN_PJCNF_LANGDN:				// [ﾌﾟﾛｼﾞｪｸﾄ設定] - 表示言語番号DN
		ClickNowLangUpDn( pvPnlHndl );
		break;

	/////////////////////////////////////////////////////////////////
	// コントラスト調整 (OFF EVENT) 2001.03.07 T.Shimizu
	case SMN_CONTRAST_UP10:				// [ｺﾝﾄﾗｽﾄ調整] - +10段階
	case SMN_CONTRAST_UP1:				// [ｺﾝﾄﾗｽﾄ調整] - +1 段階
	case SMN_CONTRAST_DOWN1:			// [ｺﾝﾄﾗｽﾄ調整] - -1 段階
	case SMN_CONTRAST_DOWN10:			// [ｺﾝﾄﾗｽﾄ調整] - -10段階
		SysSetContrast( pvPnlHndl, (ulFunc-SMN_CONTRAST_UP10) );
		break;

	/////////////////////////////////////////////////////////////////
	// 特殊機能実行 (OFF EVENT) 2001.03.08 T.Shimizu
	case SMN_SPECIAL_FUNCTION:			// [特殊機能] - 起動
		SysDoExtProg( pvPnlHndl );
		break;

	/////////////////////////////////////////////////////////////////
	// ビデオ調整書き込み (OFF EVENT)
	case SMN_VIDEO_SET:					// [ビデオ調整] - 設定書き込み
		SetVideoCtrl( pvPnlHndl );
		break;

	/////////////////////////////////////////////////////////////////
	// ビデオ入力方式変更機能追加 (OFF EVENT) 2002.04.01 T.Shimizu
	case SMN_VIDEO_NTSC:				// [ビデオ調整] - NTSC方式に変更
		SetVideoMode( pvPnlHndl, 0 );
		break;

	case SMN_VIDEO_PAL:					// [ビデオ調整] - PAL方式に変更
		SetVideoMode( pvPnlHndl, 1 );
		break;

	/////////////////////////////////////////////////////////////////
	// ビデオCH変更 2003.12.10 (OFF EVENT) T.Shimizu
	case SMN_VIDEO_CH1:					// [ビデオ調整] - 1ch
		SetVideoCH( VIDEO_VIDEO1, 0 );
		break;
	case SMN_VIDEO_CH2:					// [ビデオ調整] - 2ch
		SetVideoCH( VIDEO_VIDEO2, 0 );
		break;
	case SMN_VIDEO_RGB:					// [ビデオ調整] - RGB
		SetVideoCH( VIDEO_RGB, -1 );
		IPSSPnlCommandButton( pvPnlHndl, 0, IPW_RGBDISP );
		break;

	/////////////////////////////////////////////////////////////////
	// ビデオのRGBのSYNC変更 (OFF EVENT) 2003.12.10 T.Shimizu
	case SMN_VIDEO_SYNC1:				// [ビデオ調整] - SYNC1
	case SMN_VIDEO_SYNC2:				// [ビデオ調整] - SYNC2
	case SMN_VIDEO_SYNC3:				// [ビデオ調整] - SYNC3
	case SMN_VIDEO_SYNC4:				// [ビデオ調整] - SYNC4
		SetVideoCH( VIDEO_RGB, (int)(ulFunc-SMN_VIDEO_SYNC1) );
		break;

	/////////////////////////////////////////////////////////////////
	// [NSV626] ビデオモード設定対応 2005.11.09
	// ビデオのモード変更 (OFF EVENT)
	case SMN_VIDEO_STANDARD:			// [ビデオ調整] - 標準
		SetVideoDispMode( pvPnlHndl, 0 );
		break;
	case SMN_VIDEO_SET1:				// [ビデオ調整] - 設定1
		SetVideoDispMode( pvPnlHndl, 1 );
		break;
	case SMN_VIDEO_SET2:				// [ビデオ調整] - 設定2
		SetVideoDispMode( pvPnlHndl, 2 );
		break;

	/////////////////////////////////////////////////////////////////
	// [NSV6262] RGB調整対応 2006.02.07
	// 位置調整 (OFF EVENT)
	case SMN_VIDEO_POSUP:				// [ビデオ調整] - 位置調整－上
		OffsetVideoPositionRGB( pvPnlHndl, 0, 1 );
		break;
	case SMN_VIDEO_POSDOWN:				// [ビデオ調整] - 位置調整－下
		OffsetVideoPositionRGB( pvPnlHndl, 0, -1 );
		break;
	case SMN_VIDEO_POSLEFT:				// [ビデオ調整] - 位置調整－左
		OffsetVideoPositionRGB( pvPnlHndl, 1, 0 );
		break;
	case SMN_VIDEO_POSRIGHT:		   	// [ビデオ調整] - 位置調整－右
		OffsetVideoPositionRGB( pvPnlHndl, -1, 0 );
		break;
	/////////////////////////////////////////////////////////////////

	// ビデオ調整終了
	case SMN_VIDEO_QUIT:				// [ビデオ調整] - 戻る
		/* 調整量を元に戻す */
		int nX,nY;
		GetVideoPositionRGB( pvPnlHndl, &nX, &nY );
		OffsetVideoPositionRGB( pvPnlHndl, ( -1 ) * nX, ( -1 ) * nY );
		break;

	/////////////////////////////////////////////////////////////////
	// NSV6 キャプチャデータ表示 2004.04.01 s.okui
	case SMN_CAPTURE_ALLPAGE:
	case SMN_CAPTURE_REALSIZE:
	case SMN_CAPTURE_LEFTTOP:
	case SMN_CAPTURE_RIGHTTOP:
	case SMN_CAPTURE_LEFTBOTTOM:
	case SMN_CAPTURE_RIGHTBOTTOM:
	case SMN_CAPTURE_REALDISP:
	case SMN_CAPTURE_DELETE:
	case SMN_CAPTURE_FILEUP:
	case SMN_CAPTURE_FILEDOWN:
	case SMN_CAPTURE_TIMEUP:
	case SMN_CAPTURE_TIMEDOWN:
	case SMN_CAPTURE_LASTPAGE:
	case SMN_CAPTURE_NEXTPAGE:
	case SMN_CAPTURE_LASTPAGES:
	case SMN_CAPTURE_NEXTPAGES:
	case SMN_CAPTURE_REALSIZEEND:
	case SMN_CAPTURE_ALLPAGECHANGE:
		nSts = CaptureDataEvent( pvPnlHndl, ulFunc );
		break;

	/////////////////////////////////////////////////////////////////
	// データトレース(ホスト選択) 2005.09.29 s.okui
	case SMN_SELECTHOST_SELECT:
		SelectHost_Select( pvPnlHndl );
		break;

	/////////////////////////////////////////////////////////////////
	// todo 1. ホスト設定変更用ＯＦＦイベント処理追加
	case SMN_HOSTDISP_SELECT:
		SettingHostInfo_Select( pvPnlHndl );
		break;

	/////////////////////////////////////////////////////////////////
	// CIP通信テスト用イベント処理追加 [2008/01/31 播戸]
	case SMN_COMTEST_HOSTINIT:
		// CIP通信テスト用ホスト選択ポップアップウィンドウのテーブル初期化
		SetHostInfo_TsCip( -1, SELECTHOST_REFRESH_NORMAL );
		break;
	case SMN_COMTEST_HOSTSELECT:
		// CIP通信テスト用ホスト選択のホスト選択処理
		SelectHost_Select_TsCip( pvPnlHndl );
		break;
	case SMN_COMTEST_HOSTUP:
		SelectHost_Scroll_TsCip( SELECTHOST_SCROLL_UP );
		break;
	case SMN_COMTEST_HOSTDOWN:
		// CIP通信テスト用のホスト選択画面：スクロールダウンボタン
		SelectHost_Scroll_TsCip( SELECTHOST_SCROLL_DOWN );
		break;

	/////////////////////////////////////////////////////////////////
	// 処理なし
	default:
		break;
	}

	return (nSts);

}
