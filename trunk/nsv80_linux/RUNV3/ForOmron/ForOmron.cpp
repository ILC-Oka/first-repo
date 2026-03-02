/*
 *@file ForOmron.cpp
 *OMRON A-PT専用関数を集めたもの
*/
// ============================================================================
//@(h) ForOmron.cpp    		ver 02.01 ( 2018.07.13 Agiliad )
// @(h) ForOmron.cpp    	ver 02.00 ( 2001.07.26 T.Shimizu )
// @(h) ForOmron.cpp    	ver 01.10 ( 2001.03.09 T.Shimizu )
// @(h) ForOmron.cpp    	ver 01.05 ( 2000.10.16 S.Nakata )
// @(h) ForOmron.cpp    	ver 01.04 ( 2000.10.12 S.Nakata )
// @(h) ForOmron.cpp    	ver 01.03 ( 2000.10.03 Z.Jiang )
// @(h) ForOmron.cpp    	ver 01.02 ( 2000.09.12 Z.Jiang )
// @(h) ForOmron.cpp 		ver 01.01 ( 2000.09.10 S.Nakata )
// @(h) ForOmron.cpp 		ver 01.00 ( 2000.02.13 S.Nakata )
//
// @(s) OMRON専用関数群
//  

// 修正履歴: 00/09/10 システムメニュー画面表示の判定式修正
// 修正履歴: 00/09/12 内部メモリ異常ﾒｯｾｰｼﾞ追加
// 修正履歴: 00/10/03 Fins用通信エラーダイアログ表示関数パラメータ追加
// 修正履歴: 00.10.10 エラービープ中にSWによるビープが走らないよう制御その他ビープ関係をデバッグ s.nakamura
// 修正履歴: 00.10.11 s.nakamura 優先処理登録のコメントをはずした
// 修正履歴: 00.10.11 s.nakamura 輝度調整と点滅を再デバッグ
// 修正履歴: 00.10.11 z.Jiang 異常時SysMenuへ切換可
// 修正履歴: 00.10.12 S.Nakata Connecting画面表示時、ﾌﾟﾛｼﾞｪｸﾄﾏｸﾛ実行不可
// 修正履歴: 2000.10.12 s.nakamura PNLGetAndResetCBをGetとsetの2つに分けて終了を通知(履歴関係)
// 修正履歴: 2000.10.12 s.nakamura システムメニュー中はバックライト点滅しないよう処理追加
// 修正履歴: 2000.10.13 s.nakamura データログ初期化:コード不完全につき、システムメニューの処理と同等に変更
// 修正履歴: 2000.10.16 S.Nakata 異常ﾀﾞｲｱﾛｸﾞ表示中に2点押しでｼｽﾃﾑﾒﾆｭｰへ移行する場合、全てのﾎﾟｯﾌﾟｱｯﾌﾟ画面終了させる
// 修正履歴: 2000.10.17 T.Shimizu テストモードの場合はスクリーンセーバを起動しない
// 修正履歴: 2000.10.17 T.Shimizu スクリーンセーバ起動時にスクリーンセーバ用ポップアップを表示する
// 修正履歴: 2000.10.17 s.nakamura 年月日曜日(SW14～17)を初期セット、年月日曜日(SW14～17)に変化があれば書き込み
// 修正履歴: 2000.10.19 s.nakamura 通信エラー中もスクリーンセーバ解除が処理できるようスクリーンセーバ処理をForOmronSystemCheck()から分離
// 修正履歴: 2000.10.19 s.nakamura エラーダイアログ中はバックライト点滅しないよう変更
// 修正履歴: 2000.10.20 S.Nakata 起動時ｴﾗｰが発生した場合、ｼｽﾃﾑﾒﾆｭｰ画面から通常画面に戻るとき再度ｴﾗｰ表示させる
// 修正履歴: 2000.10.23 T.Shimizu スクリーンセーバの解除はシステム画面時も実施する
// 修正履歴: 2000.10.23 s.nakamura バックライト点滅の際に、バックライト状況ビットの通知追加
// 修正履歴: 2000.10.24 s.nakamura ポップアップ移動時のスクリーンセーバー解除を実装
// 修正履歴: 2000.10.24 s.nakamura メッセージボックス表示中はスクリーンセーバ起動しない
// 修正履歴: 2000.10.24 s.nakamura エラーダイアログ中はバックライト点滅しないよう変更をダイアログ中はバックライト点滅しないよう変更に修正
// 修正履歴: 2000.10.25 S.Nakata 通信エラーダイアログ表示時、MB_ICONINFORMATIONではなくMB_ICONERRORとする。(ブザーを鳴らす仕様に変更)
// 修正履歴: 2000.10.26 T.Shimizu 通信エラーダイアログからシステムメニューを表示する場合はシステムダイアログを閉じる
// 修正履歴: 2000.10.28 T.Shimizu 起動画面が無い場合のシステムメニュー終了処理修正
// 修正履歴: 2000.11.27 S.Nakata ﾎﾟｯﾌﾟｱｯﾌﾟ画面の上に、ﾎﾟｯﾌﾟｱｯﾌﾟ画面が表示されているときSWで移動されたときの再描画修正
// 修正履歴: 2000.12.07 S.Nakata 転送画面へ移行時、ﾎﾟｯﾌﾟｱｯﾌﾟ画面等のｸﾛｰｽﾞする順番を守るように修正
// 修正履歴: 2000.12.08 S.Nakata 優先登録のﾁｪｯｸｻﾑ値の付けるのを止める(FGWで行う)及び通信監視ﾀｲﾏ値をSYSTEM.INIのものを使用するように修正
// 修正履歴: 2000.12.14 S.Nakata 複数MSGBOXの終了対応
// 修正履歴: 2001.03.09 T.Shimizu 液晶タイプ取得とコントラスト調整処理追加（小型版対応）
// 修正履歴: 2001.05.14 T.Shimizu ブザー鳴動処理の初期化／SBでのブザー処理
// 修正履歴: 2001.07.26 T.Shimizu ビデオ情報の初期化処理追加
// 修正履歴: 2001.08.01 S.Nakata $SB18監視追加
// 修正履歴: 2001.12.20 S.Nakata システムダイアログ表示中確認関数追加
// ============================================================================
// [NSV3 Porting]	Date: 2019.07.03	Ver 02.01	Agiliad Technologies
// ============================================================================
#ifdef NB_V1
#include <cstdint>
#endif
#include "runv3commoninclude.h"
#include "AptComDef.h"			/// APT通信用共通定義  2002.06.27 S.Nakata
#include "apt2api.h"			/* APT小型版対応時追加 2001.03.07 T.Shimizu */
#include "t_buzzer.h"			/* ブザーAPI追加       2001.05.14 T.Shimizu */
#include "TagCheck.h"			/* タグ照合用 */
#include "LancRst.h"			/* LANｺﾝﾄﾛｰﾗ有無・RESET用 */
#include "lprstart.h"			/* プリンタ用 */
#include "ProtUserFuncRun.h"
#include "ComuConf.h"
#include "RCDLLH.h"
#include "TagUtl.h"
#include "RunResponseBuf.h"
#ifdef DMALLOC
#include "dmalloc.h"
#endif
#include"brighter.h"
#define PASSWORD_PRINT   0  ///< エラー情報出力用
#if PASSWORD_PRINT
#define PASSWORD_TRACE printf
#else
#define PASSWORD_TRACE noFunc
#endif

#define BATLOWFLG	0xA807E81E
//====================================================
// [NSV3 Porting] APIfor reading FRAM
//====================================================
#ifdef _LINUX
extern "C" uint32_t readFram( uint32_t adrs, uint32_t bytes, uint8_t *data );
#endif

//==============================
// [NSV3 Porting] <swap macro>
//==============================
#ifdef _LINUX
#define SWAPWORD(a) ((a>>8)&0xff)|((a<<8)&0xff00)
#endif/*_LINUX*/

// ==========================================================================
//	関数宣言
// ==========================================================================
extern DWORD 	GetInitWait(void);
extern long 	GetSystemInitValue( int nkey );
extern void 	GetSystemRegisterOM(SHORT nno, PPANEL_RUN_GLOBAL pprgGlobal, WNDCLASSW *wc);
extern SHORT 	WINAPI VLA_TR0000( VOID );
extern SHORT 	WINAPI VLA_TR1001( VOID );
extern VOID 	APTReStart( VOID );
extern void 	unexpected( char *str, long l );
extern short 	Fs_PlcEntry( char *pcBuff, short nPLC );
extern short 	Fs_PlcRelease( char *pcBuff, short nPLC );
extern void resetSBSWInitialFlg();

/*[NSV810]*/
static	void	SetBackLight(
								PPANEL_RUN_GLOBAL	pprgGlobal,		/*RUNｸﾞﾛｰﾊﾞﾙ領域のﾎﾟｲﾝﾀｰ*/
								BYTE				*pcCheckSB,		/*前回設定値*/
								WORD				*pcCheckSW
								);
static	bool	ConfirmExternalSetting(
										PPANEL_RUN_GLOBAL	pprgGlobal		/*RUNｸﾞﾛｰﾊﾞﾙ領域のﾎﾟｲﾝﾀｰ*/
										);
static	void	CheckSerialBPortSwitchStatus(
											PPANEL_RUN_GLOBAL	pprgGlobal		/*RUNｸﾞﾛｰﾊﾞﾙ領域のﾎﾟｲﾝﾀｰ*/
											);

/* 2002.02.19 add by S.Nakata */
extern int Set1CycleFlags( short nport, BOOL bFlag );
extern int Chk1CycleFlags(void);

BOOL Dm_MemInit();							// NSV5:デバイスモニタ設定情報取り出し */
VOID Dm_MemTerm();							// NSV6:ｼｽﾃﾑﾒﾆｭｰ関連開放
int getNSBBasic();
// ==========================================================================
//	変数宣言
// ==========================================================================
extern COMMON_DATA 		*wincmn;			// OS-9専用共通データモジュール
extern PPANEL_RUN_GLOBAL pprgGlobalData;		//	アプリケーション共通外部変数

/*[NSV841] LEDバックライト対応*/
static DMOD_BKL_LED*	pBKL_LED = NULL;					//	BRIGHTERとの共有データモジュールへのリンクポインタ
static short			TR131_before = 0;
static short			kept_user_brightMd = 0;
static short			kept_user_brightVl = 0;


// ===========================================================================

/*[NSV851] NS8-12 LEDバックライト対応: hw_check_LEDtype()による識別レジスタ２の読出に変更 */
/*[NSV841] LEDバックライト対応*/
// 新旧ハードウェア識別
// 戻り値: true  : 新ハードウェア( LEDバックライト機種)
// 戻り値: false : 旧ハードウェア(CCFLバックライト機種)
extern "C" u_int32	hw_check_LEDtype(void);

//[NSV3 Porting]:Brightness
bool isType_LED_BKL(){
	return	(/*0 != hw_check_LEDtype()*/1); // hardcoded backlight type to LED
}



/*[NSV841] LEDバックライト対応*/
// ３段階の輝度step調整のラッパー
// 引数は1～4で、4=高輝度⇔1=低輝度、マクロ定数はZHW_CK_**_BRT
// LEDバックライト機種とCCFLバックライト機種でそれぞれの輝度調整関数を呼び出す。
//
// LEDバックライト機種では、３段階の輝度step調整をBrighterに依頼する
// CCFLバックライト機種では、直接ポートI/O制御ライブラリ関数を呼び出す
error_code	hw_ck_backlight_bright_3( ULONG step3 )
{
	// [NSV851] BRIGHTER共有データモジュールのリンク方法ミスによる是正
	if ( pBKL_LED && pBKL_LED->proc_id && wincmn->getBacklightType() ){
		pBKL_LED->method = 1;
		pBKL_LED->value  = step3;
		_os_send( pBKL_LED->proc_id, SIGNAL_BKL_LED );
	}else{
		hw_ck_backlight_bright( step3 );
	}

	return	0;
}

/*[NSV841] LEDバックライト対応*/
// ３２段階の輝度step調整をBrighterに依頼する
// step32 : 1 - 32
error_code	hw_ck_backlight_bright32( ULONG step32 )
{
	// [NSV851] BRIGHTER共有データモジュールのリンク方法ミスによる是正
	if ( pBKL_LED && pBKL_LED->proc_id && wincmn->getBacklightType() ){
		pBKL_LED->method = 2;
		pBKL_LED->value = step32;
		_os_send( pBKL_LED->proc_id, SIGNAL_BKL_LED );
	}

	return	0;
}
error_code	hw_ck_backlight_bright200( ULONG step200 )
{
	// [NSV851] BRIGHTER共有データモジュールのリンク方法ミスによる是正
	if ( pBKL_LED && pBKL_LED->proc_id && wincmn->getBacklightType() ){
		pBKL_LED->method = 3;
		pBKL_LED->value = step200;
		_os_send( pBKL_LED->proc_id, SIGNAL_BKL_LED );
	}

	return	0;
}


// ===========================================================================
// システムメニュのPT動作設定で、32段階のバックライト輝度変更後、
// 保存せずに、30秒以上経過、もしくは、別画面切換時に、前に設定保存
// したバックライト輝度に復帰させる処理

/*[NSV841] LEDバックライト対応*/
// 32段階調光変更前のバックライト輝度設定値を記憶
void kept_bright_recovery( short method, short nBright ){
	VLA_EvntWrite(SMEM_OM_SYS, AD_PTCONFIG_BKL_RCVR_METHOD, 1, &method  );
	VLA_EvntWrite(SMEM_OM_SYS, AD_PTCONFIG_BKL_RCVR_VALUE,  1, &nBright );
}


// 32段階調光後に設定保存しないまま、PT動作設定画面を抜ける時に元の輝度設定に戻す
void do_bright_recovery(){
	// ユーザ画面で最後に設定された輝度に戻す。
	// ＰＴ動作設定で設定保存した場合は復帰値を書き換えておくこと
	if ( kept_user_brightMd == 0 ){
		hw_ck_backlight_bright_3( kept_user_brightVl );
#ifndef _LINUX
	}else {
		hw_ck_backlight_bright32( kept_user_brightVl );
	}
#else
	}else if( kept_user_brightMd == 1){
		hw_ck_backlight_bright32( kept_user_brightVl );
	}else {
		hw_ck_backlight_bright200( kept_user_brightVl );
	}
#endif
}


void set_kept_user_bright(short Md, short Vl){
	kept_user_brightMd = Md;
	kept_user_brightVl = Vl;
}

void clr_TR131_before(){
	TR131_before = 0;
}

#define IPW_PTCONFIG					4003	/* PT動作設定 */

// 表示中のベース画面がシステムメニュー：ＰＴ動作設定画面かどうかを返す
inline bool isBasePage_PTConfig(PPANEL_RUN_GLOBAL pprgGlobal){
	if ( NULL == pprgGlobal->getchildrunwindow(0) ){
		return	false;
	}
	return	(IPW_PTCONFIG == pprgGlobal->getchildrunwindow(0)->getcrntpage());
}


// ===========================================================================


// [NSV6]2004.07.03(No6290) NS5で画面ｷｬﾌﾟﾁｬが正常に取れない暫定対策のため関数追加（MAUI不具合か？）
	//ダミー関数を作成するため、コンパイル対象外
static error_code open_gfx_dev(GFX_DEV_ID *ret_gfxdev)
{
    error_code ec=SUCCESS;
    char devname[CDB_MAX_DNAME];
    /* Clear device ID in case we get an error */
    *ret_gfxdev = NULL;
    if ((ec = cdb_get_ddr(CDB_TYPE_GRAPHIC, 1, devname, NULL)) != SUCCESS) {
        printf("Failed to find the graphic device name in the CDB ec=%d\n",ec);
    }
    /* Open the device */
    if ((ec = gfx_open_dev(ret_gfxdev, devname)) != SUCCESS) {
        printf( "Failed to open graphic device [%s] ec=%d\n", devname,ec);
    }
    return ec;
}
/// todo 2008.09.06  NSV810 ｼｽﾃﾑﾒﾆｭｰXGA化追加仕様 高輝度対応版(NS12の高輝度対応版ソースコード移植)
void	LCD_DISPLAYENABLE(WORD n);

// ==========================================================================
//
// 機能		:	待機処理
//
// 返り値	:	なし
//
// 機能説明	:
//
// 備考		:
//
// ==========================================================================
VOID ForOmronRunInitWait (PPANEL_RUN_GLOBAL pprgGlobal)
{
	TRACE0(("RunInitWait sleep=%ld\n", GetInitWait()));
	ASSERT(0);
	Sleep(GetInitWait());

	ASSERT(pprgGlobal != NULL);

	/* 00/12/08 mod by naka :通信監視ﾀｲﾏｰをSYSTEM.INIから取得するように変更
	/// SYSTEM.INIからCommTimeIntervalの値を取り出す
	*/
	ASSERT(0);
	pprgGlobal->setcomminterval(GetSystemInitValue(15));	// ﾓﾆﾀ用
	pprgGlobal->setvsmeminterval(GetSystemInitValue(19));	// SB/SW用

/*KIMURA 2001/12/19 ベクトルデータをメモリ上に保持する start */
	//ベクトルテーブルを初期化する
	pprgGlobalData->clearvecttable(0);
/*KIMURA 2001/12/19 ベクトルデータをメモリ上に保持する end */
/*KIMURA 2001/12/29 サムチェックは各画面１回ずつ実施する start */
	//サムチェックフラグをクリアしておく
	pprgGlobalData->clearcheckpagestatus(0);
/*KIMURA 2001/12/29 サムチェックは各画面１回ずつ実施する end */
}

// ==========================================================================
/**
* ForOmronRunInitProcsの説明 \n
* NS本体起動時の初期処理実行関数 \n
* NSV50:画面サイズを取得して保持しておくようにする\n
* NSV51:ビデオボード初期化をPNLGetOepnProjectに移動\n
*
* @param	PPANEL_RUN_GLOBAL	*pprgGlobal		I/O:RUN共通外部変数 \n
*
* @return	short	常に０\n
* @todo 1. 2004.04.26[NSV6]定期ﾏｸﾛ用周期定数取得
* @todo 2. 2006.06.21[NSV670]多言語(ﾏﾙﾁﾊﾞｲﾄ/ﾕﾆｺｰﾄﾞをﾃﾞｰﾀﾓｼﾞｭｰﾙ化)
*
*/
// ==========================================================================
short  ForOmronRunInitProcs (PPANEL_RUN_GLOBAL pprgGlobal)
{
	int		nRet;
//===================================================================================
//[NSV3 Porting]: If no user data on hmi default english keyboard selected Planio 641
//					Fix for FTP/VNC Password keyboard
//===================================================================================
#ifdef _LINUX
	CHAR szWorkPath[MAX_PATH+1];					
	CHAR *lpWorkFile;
#endif
	ASSERT(pprgGlobal != NULL);

	/**********************************************************************/
	/*	フォント初期化												  	  */
	/**********************************************************************/
	ext_txt_draw_wcs_init();

	/**********************************************************************/
	/*	ブザー処理初期化 (2001.05.14 T.Shimizu)						  	  */
	/**********************************************************************/
	buz_init();

	// [NSV841] LEDバックライト対応
	/**********************************************************************/
	/* 液晶バックライトタイプ取得										  */
	/**********************************************************************/
	if ( isType_LED_BKL() ){
		wincmn->setBacklightType(1);

		/**********************************************************************/
		/* BRIGHTER制御用データモジュールのリンク							  */
		/**********************************************************************/
		pBKL_LED = (DMOD_BKL_LED*)LinkDataMod_BKL_LED();

		// System.iniのBrightnessキーの値を取得
		//========================================================================================
		//  [NSV3 Porting] :brightness adjustment
		//========================================================================================
#ifdef _LINUX	//NSv3 porting : for 200 level brightness
		nRet = GetSystemInitValue( 200 );
		if ( (1 <= nRet) && (nRet <= 199) ){
			hw_ck_backlight_bright200( nRet );
		}
		else{
#endif
		nRet = GetSystemInitValue( 47 );
		if ( (1 <= nRet) && (nRet <= 32) ){
			// 32段階のバックライト輝度設定が有効なので、輝度を設定する
			// プロジェクトなしエラーダイアログも指定輝度で表示
			hw_ck_backlight_bright32( nRet );
		}
#ifdef _LINUX	//NSv3 porting : for 200 level brightness
		}
#endif
	} else {
		wincmn->setBacklightType(0);
	}

	/**********************************************************************/
	/* 液晶タイプ取得 (APT小型版対応時追加 2001.03.06 T.Shimizu)          */
	/**********************************************************************/
	pprgGlobal->setlcdtype((short)getLCDtype());
	if ( pprgGlobal->getlcdtype() != 'T' ){
		pprgGlobal->setlcdtype(1);
	} else {
		pprgGlobal->setlcdtype(0);
	}

	/**********************************************************************/
	/* 画面サイズ取得 (NSV5:NS5対応 2003.07.24 T.Shimizu)                 */
	/**********************************************************************/
	wincmn->setcResolution(getResolution());

	/**********************************************************************/
	/* 言語番号と言語数を取得 (日英対応 2001.12.15 T.Shimizu)             */
	/**********************************************************************/
	wincmn->setnSysLangCnt(PNLGetSysLangNum());
	/// [NSV670] 2006.07.08 リソース用データモジュールを切り替える
	
//===================================================================================
//[NSV3 Porting]: If no user data on hmi default english keyboard selected Planio 641
//				  Fix for FTP/VNC Password keyboard
//===================================================================================	
#ifdef _LINUX
	lpWorkFile = SearchPrjFile( szWorkPath );
	if ( lpWorkFile == NULL ){			
		short nLang = LANG_ENG;
		VLA_EvntWrite( SMEM_OM_TR, AD_SYSTEMLANG, 1, &nLang );
		PNLSetLangResource( pprgGlobal, LANG_ENG );
	}
	else{
 	PNLSetLangResource( pprgGlobal, GetSystemLang() );
	}
#else	
	PNLSetLangResource( pprgGlobal, GetSystemLang() );
#endif/*_LINUX*/

	/// todo 2. [NSV670] 多言語(ﾏﾙﾁﾊﾞｲﾄ/ﾕﾆｺｰﾄﾞをﾃﾞｰﾀﾓｼﾞｭｰﾙ化)
	if( wincmn->getnSysLangType() == LANG_CHN || wincmn->getnSysLangType() == LANG_TAW ) {
		/// ﾏﾙﾁﾊﾞｲﾄ／ﾕﾆｺｰﾄﾞ変換用ﾊﾝﾄﾞﾙ開放
		UnLoadConvM_to_W( wincmn ) ;
		/// ﾏﾙﾁﾊﾞｲﾄﾕﾆｺｰﾄﾞ変換用ﾃﾞｰﾀをﾛｰﾄﾞする（中国語用をﾛｰﾄﾞ）
		LoadConvM_to_W( wincmn, wincmn->getnSysLangType() ) ;
	}

	/**********************************************************************/
	/* V200CB-015 性能改善関連フラグ初期化実施 2002.02.20 T.Shimizu       */
	/**********************************************************************/
	pprgGlobal->setcompletefirstdraw(FALSE);
	//pprgGlobal->setdrawfirsttime(TRUE);
	pprgGlobal->setCompleteNormalDraw(FALSE);

	/// todo 1. [NSV6]SYSTEM.INIから周期定数取得(ﾃﾞﾌｫﾙﾄ=5)
	pprgGlobal->set_nCyclicConst(GetSystemInitValue(24));

	// [APT05-048]画面切換時にフォーカスをセットする場合,テンポラリ入力部品に不定な値が表示される件対応
	// モニタ開始時にモニタ完了フラグを下ろしておく
	pprgGlobal->setMonitorDone( FALSE );
	//SetKeepTime2Coreners();	// INIファイルの設定値をタッチパネルドライバに通知  //sysmenu file function
	return (0);
}

// ==========================================================================
/**
* errChkGetEipErrorIdの説明 \n
* Ethernet IP関連のエラー判別を行い、表示するメッセージ内容を決めます。 \n
* また、メッセージ出す出さない、自動復帰などの設定も決めます。
* この関数はautoRevertFlagの値を変更するため、errChkCheckHighPriorityCommandより前に呼んではいけません。
*
* @param	short	sDlgFlag		コマンドID \n
* @param	short&	sSysMenu		O:処理終了後システムメニューに移行するフラグ（0:しない/1:する） \n
* @param	short&	sRecover		O:表示リカバーするフラグ（0:しない/1:する） \n
* @param	short&	sAuto			O:エラー回復時に自動復帰するフラグ（0:しない/1:する） \n
* @param	int&	nMode			O:メッセージを変更するためのフラグ。多分必要ない。（0固定） \n
* @param	BOOL&	autoRevertFlag	O:エラーの回復状態フラグ。強制的にメッセージ出したり出さなかったりするために使用。（出さない時はTRUEかつsAuto=1に設定） \n
*
* @return	DWORD	メッセージID \n
* @todo 1. 作成 N.Ii 2008.03.14
*
*/
// ==========================================================================
static	DWORD	errChkGetEipErrorId(short sDlgFlag, short& sSysMenu, short& sRecover, short& sAuto, int& nMode, BOOL& autoRevertFlag)
{
	DWORD	dwID=IDS_FINSCOM_OMERR1;

	// default値を設定します。
   	sSysMenu = 1;							/* OKでｼｽﾃﾑﾒﾆｭｰへ移行		*/
   	sRecover = 0;							/* ﾘｶﾊﾞｰ処理なし			*/
   	sAuto 	 = 0;							/* 自動復帰OFF				*/
	nMode = 0;

	// エラー内容をチェックします。
	BYTE*	respBuff = (BYTE*)(wincmn->getnNowResponseBufer());
	BYTE	gen = respBuff[4];
	BYTE	additionSize = respBuff[5];

	if(((BYTE)TGCHK_COMM_REVISION_ERROR == gen) && ((BYTE)TGCHK_COMM_NO_ADDITION == additionSize))
	{	/* RevisionIDが異なる場合、タグが不一致である可能性があるため、必ずタグ解決を行わなければなりません。 */
		dwID = IDS_EIPCOM_REVISION_ID_ERR;		/* Ethernet IPのRevision ID不一致エラー */
		/// フラグをチェックして、メッセージ非表示モード(0)ならダイアログを表示しないようにフラグを立てる。
		if(	0 == wincmn->getTagCheckMode() )
		{
			/* ダイアログを表示させないため、設定を変更する。 */
			autoRevertFlag=TRUE;
		   	sAuto 	 = 1;							/* 自動復帰ON				*/
		}
		/// MACROの場合は別経路でこの関数が呼ばれます。
		//  その呼び元では、Revision IDエラーの場合、別の余分なエラーダイアログを出してしまいます。
		//  そのため、Revision IDエラーであることを呼び元に伝え、余分なエラーダイアログを出さないようにしています。
		if(MACRO_RETRY_CONFIRM == (int)sDlgFlag)
		{
			// Revision IDエラーをセットします。
			PNLTgChkSetMacroResult((int)TGCHK_MACRO_REVISION_ERROR);
		}
	}
	else if(!memcmp(&respBuff[4],EIPCOM_SUBRANGE_ERROR_RESPCODE, sizeof(EIPCOM_SUBRANGE_ERROR_RESPCODE)))
	{	/* サブレンジ設定されている変数に範囲外の値を入力した場合のエラーダイアログ表示 */
		dwID = IDS_EIPCOM_SUBRANGE_ERR;
		sSysMenu=0;
	}
	else
	{	/* EIPの例外処理 */
		dwID = IDS_FINSCOM_OMERR1;
	}
	return dwID;
}


// ==========================================================================
/**
* errChkGetAddressStringの説明 \n
* CPROCから返ってきた情報（エリアID、アドレス、ビット情報）を元にアドレス文字列を取得します。
* 拡張FINSの場合、（エリアID、ブロック番号、アドレス、ビット情報）を元にアドレス文字列を取得します。
*
* @param	PANEL_USER_DLL	pudData			ユーザ画面情報 \n
* @param	char*			cAdr			FINSのアドレスが保存されている \n
* @param	char*			sztxtbuf		変換後の文字列を返すためのバッファ。（マルチバイト文字列用。上位層から渡される。） \n
* @param	int				bufSize			変換後の文字列を返すためのバッファのサイズ。（マルチバイト文字列用。上位層から渡される。） \n
* @param	HOST			hData			ホスト情報 \n
*
 * @return void \n
* @todo 1. 作成 N.Ii 2010.02.25
*
*/
// ==========================================================================
static	void	errChkGetAddressString(	PANEL_USER_DLL pudData, char* cAdr, char* szAddress, int bufSize, HOST hData)
{
	ADDRESS_NUM AddrNum = {0};				// アドレス表示用
	_TCHAR szAddressW[STRING_MAX] = {0};	// アドレス用バッファ
	int nCM = 0;
	PNLLDSTRUCT2STRING procStruct2String = pprgGlobalData->getstruct2string(nCM);
	short ch = 0, r = 0;
	long block = 0, addr = 0;
	// 画面番号,ﾎｽﾄ名,割付ｱﾄﾞﾚｽ及び,最後に発生したｴﾗｰをﾒｯｾｰｼﾞに追加
	ch = ( cAdr[0] & 0xFF );
	// 拡張FINSコマンド使用の機種(ブロック番号付き)
	if( IS_EXT_REQUEST_TARGET( hData.wTarget ) ){
		block = ((cAdr[1] & 0xFF) << 8) | (cAdr[2] & 0xFF);
		addr = ((cAdr[3] & 0xFF) << 8) | (cAdr[4] & 0xFF);
		r = (cAdr[5] & 0xFF);
		PNLLDStructFromLDPara2(&pudData, hData.wHostID, hData.wTarget, block, ch, addr, r, &AddrNum);
	// 上記以外の通常のFINSコマンド
	}else{
		addr = ((cAdr[1] & 0xFF) << 8) | (cAdr[2] & 0xFF);
		r = (cAdr[3] & 0xFF);
		PNLLDStructFromLDPara2(&pudData, hData.wHostID, hData.wTarget, 0, ch, addr, r, &AddrNum);
	}
	procStruct2String( &pudData, &AddrNum.data.localdevDev, szAddressW, 1 );
	// アドレス文字列が取得できたか確認します。
	if( (_TCHAR)0 == szAddressW[0] )
	{	// 先頭文字が0だった場合、アドレスまたはタグ名が取得できなかったとします。
		// その場合は"????"を表示します。
		sprintf( szAddress, EMSG_STRING_PRINT_FORMAT_MB, EMSG_MISSING_ADDRESS_MESSAGE_MB );
		// アドレスは_stprintfの引数になるため、MultiByte文字列とします。
	}
	else
	{
		CHAR szAddressTemp[STRING_MAX] = {0};	// アドレス用バッファ
		CHAR*	pHostEnd;
		WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szAddressW,
					-1, (LPSTR)szAddressTemp, bufSize, NULL, NULL);
		/* もしホスト名が付いているなら外す。 */
		pHostEnd = strchr( szAddressTemp, ':' );
		if(NULL == pHostEnd)
		{	// ホスト名が見つからなかった場合
			pHostEnd=szAddressTemp;
		}
		else
		{	// ホストが見つかった場合
			// ':'の次の文字を先頭の文字とします。
			pHostEnd++;
		}
		strcpy(szAddress,pHostEnd);
	}
}
// ==========================================================================
/**
* errChkGetTagStringの説明 \n
* CPROCから返ってきた情報（KeyID）をもとにタグ名を取得します。
*
* @param	char*	cAdr			FINSのアドレスが保存されている \n
* @param	char*	sztxtbuf		変換後の文字列を返すためのバッファ。（マルチバイト文字列用。上位層から渡される。） \n
*
 * @return void \n
* @todo 1. 作成 N.Ii 2010.02.25
*
*/
// ==========================================================================
static	void	errChkGetTagString(char* cAdr, char* szAddress)
{
	unsigned long	keyId = 0;
	if(0 != cAdr)
	{
		// Boundaryの問題があるのでキャストはしません。memcpyの方が速いならそちらを使ってください。
		keyId =( ((unsigned long)(cAdr[3]) & (unsigned long)TGCHK_BYTE_MASK)
			  | (((unsigned long)(cAdr[2])<<TGCHK_BYTE_SHIFT) & (unsigned long)TGCHK_WORD_MASK)
			  | (((unsigned long)(cAdr[1])<<TGCHK_WORD_SHIFT) & (unsigned long)TGCHK_BYTE_WORD_MASK)
			  |  ((unsigned long)(cAdr[0])<<TGCHK_BYTE_AND_WORD_SHIFT) );
	}
	// タグ名を取得します。
	PNLTgChkGetTagNameById( wincmn->getnNowStn(), keyId, szAddress, TGCHK_TAGNAMESIZE );
	if( (CHAR)0 == szAddress[0] )
	{	// 先頭文字が0だった場合、アドレスまたはタグ名が取得できなかったとします。
		// その場合は"????"を表示します。
		sprintf( szAddress, EMSG_STRING_PRINT_FORMAT_MB, EMSG_MISSING_ADDRESS_MESSAGE_MB );
		// アドレスは_stprintfの引数になるため、MultiByte文字列とします。
	}
}
// ==========================================================================
/**
* errChkCheckHighPriorityCommandの説明 \n
* 優先順位の高いコマンドのエラー処理を行います。 \n
* 通常エラーの場合、Err1とErr2の値で処理が決まりますが、一部のコマンドで、かつ
* エラーが発生した場合、無条件で最優先の処理を行うケースがあります。
* この関数では、それらの高優先度コマンドチェックと、その処理を行います。
* 引数のひとつがマルチバイト文字列用バッファなのは、_stprintfのinputがマルチバ
* イトであるためです。
*
* @param	char*	cAdr			FINSのアドレスが保存されている \n
* @param	short	sDlgFlag		コマンドID \n
* @param	_TCHAR*	szMes			表示するメッセージのフォーマットを読み出すためのバッファ。（上位層から渡される。） \n
* @param	_TCHAR*	szBuf			表示するメッセージのフォーマットを読み出すためのバッファ。（上位層から渡される。） \n
* @param	CHAR*	sztxtbuf		表示するメッセージのフォーマットをセットするためのバッファ。（マルチバイト文字列用。上位層から渡される。） \n
* @param	BOOL&	autoRevertFlag	O:エラーの回復状態フラグ。強制的にメッセージ出したり出さなかったりするために使用。（出さない時はTRUEかつsAuto=1に設定） \n
*
 * @return int  1:IDOK / 2:IDCANCEL / 6:IDYES / 7:IDNO / 0:ｼｽﾃﾑﾒﾕｰ強制切替 \n
* @todo 1. 作成 N.Ii 2008.03.17
*
*/
// ==========================================================================
static	int	errChkCheckHighPriorityCommand(char* cAdr, short sDlgFlag, _TCHAR* szMes, _TCHAR* szBuf, CHAR* sztxtbuf, BOOL& autoRevertFlag)
{
	CHAR szname[(MAX_HOST_NAME+1)*2];		/* 2002.01.31 mod by S.Nakata : UNICODE分必要 */
	HOST hData;

	switch( sDlgFlag )
	{
		case HOST_FILE_ERROR_CONFIRM:		// ホストファイルのオープンのエラー
			PNLLoadStringGlobal(pprgGlobalData, IDS_FINSCOM_OMERR6, szMes);
			PNLFrameMessageStr(pprgGlobalData, szMes,
						MB_OK | MB_APPLMODAL | MB_ICONERROR, MB_ICONASTERISK);		/* 00/10/24 異常ｱｲｺﾝ表示に変更 */

			/// システム異常ダイアログ表示後、システムメニュー
			/* 00/10/11 ページ切換msgをpost可FlagをSet */
	 		if(wincmn->getPageChangePostedFlag())
	 		{
	 			wincmn->setPageChangePostedFlag(false);
	 		}

			/* 00/10/11 ページ切換msgをpost可FlagをSet */
			PostMessage(pprgGlobalData->getframewindow(), WM_USER_PAGE, 0, (LPARAM)SYS_MENU_PAGE);

			/// 強制ｼｽﾃﾑﾒﾆｭｰ移行のため、この後自動でｼｽﾃﾑﾒﾆｭｰ画面に切り替わる
			return 0;
		case TAGTYPE_ERROR_CONFIRM:			// 画面データとタグリストでタグの型が異なるエラー
			{

			/* ホスト名称を検索 */
			memset(	szname, 0x00, (MAX_HOST_NAME+1)*2);

			/*	TAGTYPE_ERROR_CONFIRMはEIPのエラーなので、$B,$W異常の場合は考慮しません。 */
			ExtGetHostName(wincmn->getnNowStn(),&hData);
			if((TCHAR)0 == hData.szHostName[0])
			{	// 先頭文字が0だった場合、ホスト名が取れなかったとします。
				// その場合は"???"を表示します。
				sprintf( szname, EMSG_STRING_PRINT_FORMAT_MB, EMSG_MISSING_HOST_MESSAGE_MB );
				// ホスト名は_stprintfの引数になるため、MultiByte文字列とします。
			}
			else
			{
				/* 2002.02.26 APT_MN_001不具合対応 MAX_HOST_NAME→(MAX_HOST_NAME*2) */
				WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, hData.szHostName,
									-1, (LPSTR)szname, (MAX_HOST_NAME*2), NULL, NULL);
			}

			// タグ名の取得
			CHAR szAddress[STRING_MAX];		// タグ名用バッファ
			memset(szAddress, 0x00, STRING_MAX*sizeof(CHAR));

			unsigned long	keyId = 0;
			if(0 != cAdr)
			{
				// Boundaryの問題があるのでキャストはしません。memcpyの方が速いならそちらを使ってください。
#ifdef _LINUX				
				memcpy(&keyId,cAdr,sizeof(unsigned long));
#else				
				keyId =( ((unsigned long)(cAdr[3]) & (unsigned long)TGCHK_BYTE_MASK)
					  | (((unsigned long)(cAdr[2])<<TGCHK_BYTE_SHIFT) & (unsigned long)TGCHK_WORD_MASK)
					  | (((unsigned long)(cAdr[1])<<TGCHK_WORD_SHIFT) & (unsigned long)TGCHK_BYTE_WORD_MASK)
					  |  ((unsigned long)(cAdr[0])<<TGCHK_BYTE_AND_WORD_SHIFT) );
#endif					  
			}
			// タグ名を取得します。
			PNLTgChkGetTagNameById( wincmn->getnNowStn(), keyId, szAddress, TGCHK_TAGNAMESIZE );
			if( (CHAR)0 == szAddress[0] )
			{	// 先頭文字が0だった場合、アドレスまたはタグ名が取得できなかったとします。
				// その場合は"????"を表示します。
				sprintf( szAddress, EMSG_STRING_PRINT_FORMAT_MB, EMSG_MISSING_ADDRESS_MESSAGE_MB );
				// アドレスは_stprintfの引数になるため、MultiByte文字列とします。
			}

			/// 現在表示中の画面がシステム画面かどうかを確認します。
			if( pprgGlobalData->getrunwindow()->getcrntpage() >= SYS_MENU_PAGE )
			{
				if((pprgGlobalData->getrunwindow()->getcrntpage() == SYS_MENU_EIP_TAG_CHECK)
				|| (pprgGlobalData->getrunwindow()->getcrntpage() == SYS_MENU_EIP_TAG_RESULT))
				{	// タグ照合画面ならメッセージ表示します。
					// メッセージフォーマットを読み出します。
					PNLLoadStringGlobal(pprgGlobalData, IDS_EIPCOM_OMERR4_FOR_SYSMENU, szBuf);
					WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szBuf,
										-1, (LPSTR)sztxtbuf, STRING_MAX_CHAR, NULL, NULL);
					/// 画面番号、ホスト名、タグ名をメッセージに追加。
#ifdef _OS9000   //VS2005ビルド環境構築のため　有賀　2008.8.5
					_stprintf(szMes, sztxtbuf,
											szname,											// ホスト名
											szAddress);										// タグ名
#else					 //VS2005ビルド環境構築のため　有賀　2008.8.5
					_stprintf(szMes, (const char*)sztxtbuf,
											szname,											// ホスト名
											szAddress);										// タグ名
#endif //_OS9000 VS2005ビルド環境構築のため　有賀　2008.8.5
				}
				else
				{	// システム画面でかつタグ照合に関係ない画面なら何もせずに戻ります。
					return 0;
				}
			}
			else
			{
				// メッセージフォーマットを読み出します。
				PNLLoadStringGlobal(pprgGlobalData, IDS_FINSCOM_OMERR4, szBuf);
				WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szBuf,
									-1, (LPSTR)sztxtbuf, STRING_MAX_CHAR, NULL, NULL);
				/// 画面番号、ホスト名、タグ名をメッセージに追加。
#ifdef _OS9000   //VS2005ビルド環境構築のため　有賀　2008.8.5
				_stprintf(szMes, sztxtbuf,
										pprgGlobalData->getrunwindow()->getcrntpage(), 	// 画面番号
										szname,											// ホスト名
										szAddress);										// タグ名
#else					 //VS2005ビルド環境構築のため　有賀　2008.8.5
				_stprintf(szMes, (const char *)sztxtbuf,
										pprgGlobalData->getrunwindow()->getcrntpage(), 	// 画面番号
										szname,											// ホスト名
										szAddress);										// タグ名
#endif //_OS9000 VS2005ビルド環境構築のため　有賀　2008.8.5
			}

			// メッセージダイアログを表示します。
			PNLFrameMessageStr(pprgGlobalData, szMes,
						(MB_OK | MB_APPLMODAL | MB_ICONERROR), MB_ICONASTERISK);		/* 00/10/24 異常ｱｲｺﾝ表示に変更 */

			/* 00/10/11 ページ切換msgをpost可FlagをSet */
			PostMessage(pprgGlobalData->getframewindow(), WM_USER_PAGE, 0, (LPARAM)SYS_MENU_PAGE);

			/// 強制ｼｽﾃﾑﾒﾆｭｰ移行のため、この後自動でｼｽﾃﾑﾒﾆｭｰ画面に切り替わる
			return 0;
			}
		case TAGLISTCFG_ERROR_CONFIRM:			// タグリストが無い場合のエラー
			{
			// メッセージフォーマットを読み出します。
			PNLLoadStringGlobal(pprgGlobalData, IDS_FINSCOM_OMERR1, szBuf);
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szBuf,
								-1, (LPSTR)sztxtbuf, STRING_MAX_CHAR, NULL, NULL);

			/* ホスト名称を検索 */
			memset(	(void *)szname, 0x00, (MAX_HOST_NAME+1)*2);

			/*	TAGTYPE_ERROR_CONFIRMはEIPのエラーなので、$B,$W異常の場合は考慮しません。 */
			ExtGetHostName(wincmn->getnNowStn(),&hData);
			if((TCHAR)0 == hData.szHostName[0])
			{	// 先頭文字が0だった場合、ホスト名が取れなかったとします。
				// その場合は"???"を表示します。
				sprintf( szname, EMSG_STRING_PRINT_FORMAT_MB, EMSG_MISSING_HOST_MESSAGE_MB );
				// ホスト名は_stprintfの引数になるため、MultiByte文字列とします。
			}
			else
			{
				/* 2002.02.26 APT_MN_001不具合対応 MAX_HOST_NAME→(MAX_HOST_NAME*2) */
				WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, hData.szHostName,
									-1, (LPSTR)szname, (MAX_HOST_NAME*2), NULL, NULL);
			}
#ifdef _OS9000   //VS2005ビルド環境構築のため　有賀　2008.8.5
			/// 画面番号、ホスト名、タグ名をメッセージに追加。
			_stprintf(szMes, sztxtbuf,
									pprgGlobalData->getrunwindow()->getcrntpage(), 	// 画面番号
									szname);										// ホスト名
#else  //VS2005ビルド環境構築のため　有賀　2008.8.5
			_stprintf(szMes, (const char*)sztxtbuf,
									pprgGlobalData->getrunwindow()->getcrntpage(), 	// 画面番号
									szname);										// ホスト名
#endif  //VS2005ビルド環境構築のため　有賀　2008.8.5
			// メッセージダイアログを表示します。
			PNLFrameMessageStr(pprgGlobalData, szMes,
						(MB_OK | MB_APPLMODAL | MB_ICONERROR), MB_ICONASTERISK);		/* 00/10/24 異常ｱｲｺﾝ表示に変更 */

			/* 00/10/11 ページ切換msgをpost可FlagをSet */
			PostMessage(pprgGlobalData->getframewindow(), WM_USER_PAGE, 0, (LPARAM)SYS_MENU_PAGE);

			/// 強制ｼｽﾃﾑﾒﾆｭｰ移行のため、この後自動でｼｽﾃﾑﾒﾆｭｰ画面に切り替わる
			return 0;
			}
		case TAGNAME_RETRY_CONFIRM:			// タグ解決コマンドエラー
			{	// タグ解決エラーだった場合、画面切り替えさせるよう、フラグを立てます。
			// TagCheckの方の処理になるため、こちらではフラグを立てること以外、何もしません。

			// エラー内容をチェックします。
			BYTE*	respBuff = (BYTE*)(wincmn->getnNowResponseBufer());
			if(NULL == respBuff)
			{	//通常ありえませんが、もしバッファに何もセットされていなかった場合は、通信エラーを表示します。
				PNLTgChkSetCommunicationError(TGCHK_STATUS_ERROR);
				return IDOK;
			}
			BYTE  gen = respBuff[4];

			/// HOSTが設定変更中かどうか、確認します。
			if(((BYTE)TGCHK_COMM_OBJECT_STATE_CONFLICT_ERROR == gen)
			&& ((BYTE)TGCHK_COMM_HOST_IS_DOWNLOADED_ERROR_SUB_H == respBuff[7])
			&& ((BYTE)TGCHK_COMM_HOST_IS_DOWNLOADED_ERROR_SUB_L == respBuff[6]) )
			{	// 設定変更中の場合、画面を切り替えずにそのまま待ち続けるため、特殊エラーを設定します。
				PNLTgChkSetCommunicationError(TGCHK_STATUS_HOST_IS_DOWNLOADED);
			}
			else if(((BYTE)TGCHK_COMM_OBJECT_STATE_CONFLICT_ERROR == gen)
			&& ((BYTE)TGCHK_COMM_HOST_DB_IS_BROKEN_ERROR_SUB_H == respBuff[7])
			&& ((BYTE)TGCHK_COMM_HOST_DB_IS_BROKEN_ERROR_SUB_L == respBuff[6]) )
			{	// ホスト側タグDBが壊れている場合
				// その時点でエラーを表示します。
				PNLTgChkSetCommunicationError(TGCHK_STATUS_ERROR);
			}
			else
			{	// それ以外の通信エラーの場合は、画面を結果表示画面に切り替えて、通信エラーを表示します。
				// ただし、AutoRevertがtrueの場合は結果画面を表示せずに通常運転に戻ります。
				if(TRUE == autoRevertFlag)
				{	// 自動復帰ありの場合TGCHK_STATUS_AUTO_RECOVERYを返して、タグ照合画面を終了させます。
					PNLTgChkSetCommunicationError(TGCHK_STATUS_AUTO_RECOVERY);
				}
				else
				{	// 自動復帰なしの場合ERRORを返して結果表示画面を表示させます。
					PNLTgChkSetCommunicationError(TGCHK_STATUS_ERROR);
				}
			}
			return IDOK;
			}
		default:

			break;
	}
	return -1;
}

// ==========================================================================
/**
* errChkGetEipErrorIdの説明 \n
* FINSとEthernetIPのエラー判別を行い、表示するメッセージ内容を決めます。 \n
* また、メッセージ出す出さない、自動復帰などの設定も決めます。
*
* @param	char*	cAdr			FINSのアドレスが保存されている \n
* @param	short	sDlgFlag		コマンドID \n
* @param	short&	sSysMenu		O:処理終了後システムメニューに移行するフラグ（0:しない/1:する） \n
* @param	short&	sRecover		O:表示リカバーするフラグ（0:しない/1:する） \n
* @param	short&	sAuto			O:エラー回復時に自動復帰するフラグ（0:しない/1:する） \n
* @param	int&	nMode			O:メッセージを変更するためのフラグ。多分必要ない。（0固定） \n
* @param	BOOL&	autoRevertFlag	O:エラーの回復状態フラグ。強制的にメッセージ出したり出さなかったりするために使用。（出さない時はTRUEかつsAuto=1に設定） \n
*
* @return	DWORD	メッセージID \n
* @todo 1. 作成 N.Ii 2008.03.14
*
*/
// ==========================================================================
static	DWORD	errChkGetErrorMessageId(char* cAdr, short sDlgFlag, short&	sSysMenu,short&	sRecover,short&	sAuto,int&	nMode,BOOL&	autoRevertFlag)
{
	DWORD	dwID=IDS_FINSCOM_OMERR1;

	if(wincmn->getnNowError1() == 0x11 && wincmn->getnNowError2() == 0x01 ||	/* ﾁｬﾈﾙ種別なし		*/
	   wincmn->getnNowError1() == 0x11 && wincmn->getnNowError2() == 0x03 ||	/* ｱﾄﾞﾚｽ範囲外		*/
	   wincmn->getnNowError1() == 0x11 && wincmn->getnNowError2() == 0x04 ||	/* ｱﾄﾞﾚｽ範囲ｵｰﾊﾞｰ	*/
	   wincmn->getnNowError1() == 0x21 && wincmn->getnNowError2() == 0x01 ||	/* ﾘｰﾄﾞｵﾝﾘｰ			*/
	   wincmn->getnNowError1() == 0x21 && wincmn->getnNowError2() == 0x02 ||	/* ﾌﾟﾛﾃｸﾄ中			*/
	   wincmn->getnNowError1() == 0x21 && wincmn->getnNowError2() == 0x03 ||	/* 登録不可			*/
	   wincmn->getnNowError1() == 0x7F /*EM_MEM_ERROR*/){				/*	$B,$W異常ﾒｯｾｰｼﾞ */
	   	sSysMenu = 1;							/* OKでｼｽﾃﾑﾒﾆｭｰへ移行		*/
	   	sRecover = 0;							/* ﾘｶﾊﾞｰ処理なし			*/
	   	sAuto 	 = 0;							/* 自動復帰OFF				*/
	   	if(cAdr==NULL) {
	   		/* 割付ｱﾄﾞﾚｽが正しくない時 */
	  	 	dwID = IDS_FINSCOM_OMERR1; 			/*	設定異常アドレスなし	*/
		} else {
	   		/* QQ登録もしくは、QQ読み出しで割付ｱﾄﾞﾚｽが正しくない時 */
			dwID = IDS_FINSCOM_OMERR4;			/*	設定異常アドレス付き 	*/
		}
	}
	else if(wincmn->getnNowError1() == 0x02 && wincmn->getnNowError2() == 0x05){
		/* タイムアウトレスポンス */
		sSysMenu = 0;							/* OKでﾘﾄﾗｲ実行				*/
		sRecover = 1;							/* ﾘｶﾊﾞｰ処理実行			*/
		sAuto 	 = 1;							/* 自動復帰ON				*/

		/// V2.1 書込み異常時のﾒｯｾｰｼﾞ変更 2002.06.26 add by S.Nakata
		switch(sDlgFlag) {
		case WRITE_RETRY_CONFIRM:			/// ﾕｰｻﾞ操作での書込み受信処理関数からの呼び出し
			dwID = IDS_FINSCOM_OMERR7;		/// 書込みTimeOut文字列IDｾｯﾄ
			break;
		case SYSMEM_RETRY_CONFIRM:			/// SB/SW書込み受信関数からの呼び出し
			dwID = IDS_FINSCOM_OMERR8;		/// ＄SB/SWの書込みTimeOut文字列IDｾｯﾄ
			break;
		default :							/// ﾓﾆﾀ受信処理からの呼び出し
			dwID = IDS_FINSCOM_OMERR2;		/// TimeOut文字列IDｾｯﾄ
			break;
		}

	}
	else if(wincmn->getnNowError1() == 0x20 && wincmn->getnNowError2() == 0x03){
		/* QQ読み出し時、登録ﾃﾞｰﾀなしﾚｽﾎﾟﾝｽ */
		sSysMenu = 0;							/* OKでﾘﾄﾗｲ実行				*/
		sRecover = 1;							/* ﾘｶﾊﾞｰ処理実行			*/
	   	sAuto 	 = 0;							/* 自動復帰OFF				*/
		dwID = (DWORD)-1;								/* ﾒｯｾｰｼﾞなし				*/
	}
	else if(wincmn->getnNowError1() == 0x03 && wincmn->getnNowError2() == 0x01 ||	/* 通信ｺﾝﾄﾛｰﾗ異常	*/
			wincmn->getnNowError1() == 0x10 && wincmn->getnNowError2() == 0x04){	/* ｺﾏﾝﾄﾞﾌｫｰﾏｯﾄｴﾗｰ	*/
		sSysMenu = 0;							/* Yesでﾘﾄﾗｲ実行			*/
		sRecover = 1;							/* ﾘｶﾊﾞｰ処理実行			*/
		sAuto 	 = 1;							/* 自動復帰ON				*/

		/// V2.1 書込み異常時のﾒｯｾｰｼﾞ変更 2002.06.27 T.Shimizu
		switch(sDlgFlag) {
		case WRITE_RETRY_CONFIRM:			/// ﾕｰｻﾞ操作での書込み受信処理関数からの呼び出し
			dwID = IDS_FINSCOM_OMERR9;		/// 書込み通信エラー文字列IDｾｯﾄ
			break;
		case SYSMEM_RETRY_CONFIRM:			/// SB/SW書込み受信関数からの呼び出し
			dwID = IDS_FINSCOM_OMERR10;		/// ＄SB/SWの書込み通信エラー文字列IDｾｯﾄ
			break;
		default :							/// ﾓﾆﾀ受信処理からの呼び出し
			dwID = IDS_FINSCOM_OMERR3;		/// 通信エラー文字列IDｾｯﾄ
			break;
		}
	}
 	else if(wincmn->getnNowError1() == FINS_SEND_ERR1 && wincmn->getnNowError2() == FINS_SEND_RESP_ERR){
 		/* 書込み送信時エラー(ﾚｽﾎﾟﾝｽｺｰﾄﾞがエラー) */
		sSysMenu = 0;							/* Yesでﾘﾄﾗｲ実行			*/
		sRecover = 1;							/* ﾘｶﾊﾞｰ処理実行			*/
		sAuto 	 = 1;							/* 自動復帰ON				*/
		/// V2.1 書込み異常時のﾒｯｾｰｼﾞ変更 2002.06.27 T.Shimizu
		switch(sDlgFlag) {
		case WRITE_RETRY_CONFIRM:			/// ﾕｰｻﾞ操作での書込み受信処理関数からの呼び出し
			dwID = IDS_FINSCOM_OMERR9;		/// 書込み通信エラー文字列IDｾｯﾄ
			break;
		case SYSMEM_RETRY_CONFIRM:			/// SB/SW書込み受信関数からの呼び出し
			dwID = IDS_FINSCOM_OMERR10;		/// ＄SB/SWの書込み通信エラー文字列IDｾｯﾄ
			break;
		default :							/// ﾓﾆﾀ受信処理からの呼び出し
			dwID = IDS_FINSCOM_OMERR3;		/// 通信エラー文字列IDｾｯﾄ
			break;
		}
		nMode = 0;
	}
	else if(wincmn->getnNowError1() == FINS_SEND_ERR1 && wincmn->getnNowError2() == FINS_SEND_ERR){
		/* 00/11/06 送信エラー(FinsSend関数からのエラー) */
	   	sSysMenu = 1;							/* OKでｼｽﾃﾑﾒﾆｭｰへ移行		*/
	   	sRecover = 0;							/* ﾘｶﾊﾞｰ処理なし			*/
	   	sAuto 	 = 0;							/* 自動復帰OFF				*/
		dwID = IDS_FINSCOM_OMERR5;
		nMode = 0;
	}
	else if(wincmn->getnNowError1() == FINS_SEND_ERR1 && wincmn->getnNowError2() == UNKNOWN_HOST_ERR){
		/* 00/11/06 送信エラー(FinsSend関数からのエラー) */
	   	sSysMenu = 1;							/* OKでｼｽﾃﾑﾒﾆｭｰへ移行		*/
	   	sRecover = 0;							/* ﾘｶﾊﾞｰ処理なし			*/
	   	sAuto 	 = 0;							/* 自動復帰OFF				*/
		dwID = IDS_FINSCOM_OMERR6;
		nMode = 0;
	}
 	else if(wincmn->getnNowError1() == 0x200 && wincmn->getnNowError2() == 0x200){	/*Datasize un-match*/
		sSysMenu = 0;							/* OKでﾘﾄﾗｲ実行				*/
		sRecover = 1;							/* ﾘｶﾊﾞｰ処理実行			*/
	   	sAuto 	 = 0;							/* 自動復帰OFF				*/
		dwID = (DWORD)-1;								/* ﾒｯｾｰｼﾞなし				*/
	}
	else if(wincmn->getnNowError1() == 0x7E)
	{	/* EIPエラーの場合、0x7EXXのエラーが返ります。 */
		dwID = errChkGetEipErrorId(sDlgFlag,sSysMenu,sRecover,sAuto,nMode,autoRevertFlag);
	}
	else{
		sSysMenu = 0;				  //システムメニューヘ移行0:No,1:Yes
		sRecover = 1;				  //復帰処理有り無し 0:なし,1:あり
		sAuto = 1;					  //自動復帰
		/// V2.1 書込み異常時のﾒｯｾｰｼﾞ変更 2002.06.27 T.Shimizu
		switch(sDlgFlag) {
		case WRITE_RETRY_CONFIRM:			/// ﾕｰｻﾞ操作での書込み受信処理関数からの呼び出し
			dwID = IDS_FINSCOM_OMERR9;		/// 書込み通信エラー文字列IDｾｯﾄ
			break;
		case SYSMEM_RETRY_CONFIRM:			/// SB/SW書込み受信関数からの呼び出し
			dwID = IDS_FINSCOM_OMERR10;		/// ＄SB/SWの書込み通信エラー文字列IDｾｯﾄ
			break;
		default :							/// ﾓﾆﾀ受信処理からの呼び出し
			dwID = IDS_FINSCOM_OMERR3;		/// 通信エラー文字列IDｾｯﾄ
			break;
		}
	}
	return dwID;
}

// ==========================================================================
/**
* errChkRecoverDisplayの説明 \n
* リカバリーフラグが立っていた時の処理。 \n
* 画面の再描画を行う。
*
* @param	void \n
*
* @return	void \n
* @todo 1. 作成 N.Ii 2008.03.14
*
*/
// ==========================================================================
static	void	errChkRecoverDisplay()
{
	/* NS構造改善 */
	/* マクロエラー時のResetCS1Mode削除(通信側で行うため) */
	/* 2002.02.19 add by S.Nakata : V200-10,11不具合修正 */
	/* 画面切替時通信エラーが発生した場合、他のポートの描画はさせる */
	/* リカバー処理以外は、システムメニューに移行するので必要なし */
	int	nret=0;
	short	stn = wincmn->getnNowStn();

	if(stn==NS_NODE_EVT_NUM)		nret=Set1CycleFlags( NS_PORT_EVT_NUM, TRUE );
	else if(stn==NS_NODE_A_NUM) 	nret=Set1CycleFlags( NS_PORT_A_NUM, TRUE );
	else if(stn==NS_NODE_B_NUM) 	nret=Set1CycleFlags( NS_PORT_B_NUM, TRUE );
	else 							nret=Set1CycleFlags( NS_PORT_ETN_NUM, TRUE );

	/// MN2-002 2002.07.03 mod by S.Nakata
	/// 通信エラーが発生した場合、ﾌﾗｸﾞすべてONなら初期描画フラグをONにし描画を行う。
	if( Chk1CycleFlags() ) {
		pprgGlobalData->setcompletefirstdraw(true);
	}

	/* 2002.02.20 add by S.Nakata : QQ登録で失敗した場合強制的に再描画実行する */
	if(nret==2) {
		InvalidateRect(pprgGlobalData->getrunwindow()->getwnd(), NULL, TRUE);
	}
}

// ==========================================================================
/**
* errChkGetErrorMessageByIdの説明 \n
* メッセージIDからエラー文字列を取得します。 \n
* 通常エラーの場合、Err1とErr2の値で処理が決まりますが、一部のコマンドで、かつ
* エラーが発生した場合、無条件で最優先の処理を行うケースがあります。
* この関数では、それらの高優先度コマンドチェックと、その処理を行います。
* 引数のひとつがマルチバイト文字列用バッファなのは、_stprintfのinputがマルチバ
* イトであるためです。
*
* @param	char*	cAdr			FINSのアドレスが保存されている \n
* @param	_TCHAR*	szMes			表示するメッセージのフォーマットを読み出すためのバッファ。（上位層から渡される。） \n
* @param	_TCHAR*	szBuf			表示するメッセージのフォーマットを読み出すためのバッファ。（上位層から渡される。） \n
* @param	CHAR*	sztxtbuf		表示するメッセージのフォーマットをセットするためのバッファ。（マルチバイト文字列用。上位層から渡される。） \n
*
* @return int  1:IDOK / 2:IDCANCEL / 6:IDYES / 7:IDNO / 0:ｼｽﾃﾑﾒﾕｰ強制切替（現状は常に-1を返す。） \n
* @todo 1. 作成 N.Ii 2008.03.17
*
*/
// ==========================================================================
static	int errChkGetErrorMessageById(int nMode, DWORD dwID, char*	cAdr, _TCHAR* szMes, _TCHAR* szBuf, CHAR* sztxtbuf)
{
	PANEL_USER_DLL pudData;
	HOST hData;
	int nCM = 0;

	CHAR szname[(MAX_HOST_NAME+1)*2];		/* 2002.01.31 mod by S.Nakata : UNICODE分必要 */
	_TCHAR szBuf2[STRING_MAX+1];
	CHAR sztxtbuf2[STRING_MAX+1];
	short	stn = wincmn->getnNowStn();

	//取得したバッファを0で初期化します。
	memset(	szname, 0x00, (MAX_HOST_NAME+1)*2);
	memset(	szBuf2, 0x00, (STRING_MAX+1)*sizeof(_TCHAR));
	memset(	sztxtbuf2, 0x00, (STRING_MAX+1)*sizeof(CHAR));

	/// 指定IDの文字列を取得する
	PNLLoadStringGlobal(pprgGlobalData, dwID, szBuf);

	/// 指定ﾒｯｾｰｼﾞにエラーコードなどを追加
	switch(dwID)
	{
//	default:
	case IDS_FINSCOM_OMERR1:
		WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szBuf,
							-1, (LPSTR)sztxtbuf, STRING_MAX_CHAR, NULL, NULL);
		if(wincmn->getnNowError1() == 0x7F) {/*EM_MEM_ERROR*/
			/*	$B,$W異常ﾒｯｾｰｼﾞ用のﾎｽﾄ名称(PTﾒﾓﾘ)を取得する */
			LoadString((HINSTANCE)pprgGlobalData->getresourceinstance(), PT_MEM_NO,
							szMes, STRING_MAX);
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szMes,
								-1, (LPSTR)szname, STRING_MAX, NULL, NULL);
		} else {
			/* PLCへの割付の場合、割付ﾎｽﾄ名称検索 */
			ASSERT(0);
			ExtGetHostName(stn,&hData);
			if((TCHAR)0 == hData.szHostName[0])
			{	// 先頭文字が0だった場合、ホスト名が取れなかったとします。
				// その場合は"???"を表示します。
				sprintf( szname, EMSG_STRING_PRINT_FORMAT_MB, EMSG_MISSING_HOST_MESSAGE_MB );
				// ホスト名は_stprintfの引数になるため、MultiByte文字列とします。
			}
			else
			{
				/* 2002.03.05 mod by S.Nakata : 変換サイズ修正*/
				WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, hData.szHostName,
									-1, (LPSTR)szname, (MAX_HOST_NAME*2), NULL, NULL);
			}
		}

		/// MRES,SRESもしくはGen､Addを追加します。
		if(0 == IPSSCheckHostType(stn))
		{	// FINSの場合、MRES,SRESを読み出します。
			PNLLoadStringGlobal(pprgGlobalData, IDS_FINSCOM_OMERR3_1, szBuf2);
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szBuf2,
								-1, (LPSTR)sztxtbuf2, STRING_MAX_CHAR, NULL, NULL);
			strcat(sztxtbuf,sztxtbuf2);
			/// ﾎｽﾄ名及び,最後に発生したｴﾗｰをﾒｯｾｰｼﾞに追加
#ifdef _OS9000
			_stprintf(szMes, sztxtbuf, pprgGlobalData->getrunwindow()->getcrntpage(),
									szname, wincmn->getnNowError1(),wincmn->getnNowError2());
#else //_OS9000
			_stprintf(szMes, (const char*)sztxtbuf, pprgGlobalData->getrunwindow()->getcrntpage(),
									szname, wincmn->getnNowError1(),wincmn->getnNowError2());
#endif //_OS9000

		}
		else
		{	// EIPの場合、Gen,Addを読み出します。
			PNLLoadStringGlobal(pprgGlobalData, IDS_EIPCOM_OMERR3_1, szBuf2);
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szBuf2,
								-1, (LPSTR)sztxtbuf2, STRING_MAX_CHAR, NULL, NULL);
			strcat(sztxtbuf,sztxtbuf2);
			BYTE*	respBuff = (BYTE*)(wincmn->getnNowResponseBufer());
			BYTE	gen = respBuff[4];
			BYTE	additionSize = respBuff[5];
			BYTE	addition1 = respBuff[7];	//Additional ErrorはLH順でバッファに入っているのでHLに並べ替えます。
			BYTE	addition2 = respBuff[6];
			/// ﾎｽﾄ名及び,最後に発生したｴﾗｰをﾒｯｾｰｼﾞに追加
#ifdef _OS9000
			_stprintf(szMes, sztxtbuf, pprgGlobalData->getrunwindow()->getcrntpage(),
									szname, gen,additionSize,addition1,addition2);
#else //_OS9000
			_stprintf(szMes, (const char*)sztxtbuf, pprgGlobalData->getrunwindow()->getcrntpage(),
									szname, gen,additionSize,addition1,addition2);
#endif //_OS9000
		}

		break;
	case IDS_FINSCOM_OMERR2:			/// 読出時ﾀｲﾑｱｳﾄﾒｯｾｰｼﾞ
	/// V2.1 書込み異常時のﾒｯｾｰｼﾞ変更 2002.06.26 add by S.Nakata
	case IDS_FINSCOM_OMERR7:			/// 書込時ﾀｲﾑｱｳﾄﾒｯｾｰｼﾞ
	case IDS_FINSCOM_OMERR8:			/// $SBSW書込み時ﾀｲﾑｱｳﾄﾒｯｾｰｼﾞ
		/* 2002.01.31 mod by S.Nakata : M:N対応によりｴﾗｰﾒｯｾｰｼﾞにﾎｽﾄ名追加 */
		WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szBuf,
							-1, (LPSTR)sztxtbuf, STRING_MAX_CHAR, NULL, NULL);
		if(wincmn->getnNowError1() == 0x7F) {/*EM_MEM_ERROR*/
			/*	$B,$W異常ﾒｯｾｰｼﾞ用のﾎｽﾄ名称(PTﾒﾓﾘ)を取得する */
			LoadString((HINSTANCE)pprgGlobalData->getresourceinstance(), PT_MEM_NO,
							szMes, STRING_MAX);
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szMes,
								-1, (LPSTR)szname, STRING_MAX, NULL, NULL);
		} else {
			/* PLCへの割付の場合、割付ﾎｽﾄ名称検索 */
			ASSERT(0);
			ExtGetHostName(stn,&hData);
			if((TCHAR)0 == hData.szHostName[0])
			{	// 先頭文字が0だった場合、ホスト名が取れなかったとします。
				// その場合は"???"を表示します。
				sprintf( szname, EMSG_STRING_PRINT_FORMAT_MB, EMSG_MISSING_HOST_MESSAGE_MB );
				// ホスト名は_stprintfの引数になるため、MultiByte文字列とします。
			}
			else
			{
				/* 2002.02.26 APT_MN_001不具合対応 MAX_HOST_NAME→(MAX_HOST_NAME*2) */
				WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, hData.szHostName,
									-1, (LPSTR)szname, (MAX_HOST_NAME*2), NULL, NULL);
			}
		}
		/// ﾎｽﾄ名を追加
#ifdef _OS9000
		_stprintf(szMes, sztxtbuf, szname);
#else //_OS9000
		_stprintf(szMes, (const char*)sztxtbuf, szname);
#endif //_OS9000
		break;
	case IDS_FINSCOM_OMERR3:
	case IDS_FINSCOM_OMERR5:		/* 00/11/06 FinsSendｴﾗｰ追加		*/
	/// V2.1 書込み異常時のﾒｯｾｰｼﾞ変更 2002.06.26 add by S.Nakata
	case IDS_FINSCOM_OMERR9:			/// 書込時ﾀｲﾑｱｳﾄﾒｯｾｰｼﾞ
	case IDS_FINSCOM_OMERR10:			/// $SBSW書込み時ﾀｲﾑｱｳﾄﾒｯｾｰｼﾞ
		if( nMode==1){
			// 読み出した表示用メッセージをマルチバイトに変換します。
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szBuf,
								-1, (LPSTR)sztxtbuf, STRING_MAX_CHAR, NULL, NULL);
			/* 2002.01.31 mod by S.Nakata : M:N対応によりｴﾗｰﾒｯｾｰｼﾞにﾎｽﾄ名追加 */
			if(wincmn->getnNowError1() == 0x7F) {/*EM_MEM_ERROR*/
				/*	$B,$W異常ﾒｯｾｰｼﾞ用のﾎｽﾄ名称(PTﾒﾓﾘ)を取得する */
				LoadString((HINSTANCE)pprgGlobalData->getresourceinstance(), PT_MEM_NO,
								szMes, STRING_MAX);
				WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szMes,
									-1, (LPSTR)szname,  (MAX_HOST_NAME*2), NULL, NULL);
			} else {
				/* PLCへの割付の場合、割付ﾎｽﾄ名称検索 */
				ASSERT(0);
				ExtGetHostName(stn,&hData);
				if((TCHAR)0 == hData.szHostName[0])
				{	// 先頭文字が0だった場合、ホスト名が取れなかったとします。
					// その場合は"???"を表示します。
					sprintf( szname, EMSG_STRING_PRINT_FORMAT_MB, EMSG_MISSING_HOST_MESSAGE_MB );
					// ホスト名は_stprintfの引数になるため、MultiByte文字列とします。
				}
				else
				{
					WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, hData.szHostName,
										-1, (LPSTR)szname,  (MAX_HOST_NAME*2), NULL, NULL);
				}
			}
			/* MRES SRES用に改行コードを追加 */
			strcat(sztxtbuf,"\n");
			/* MRES SRESを追加 */
			if(0 == IPSSCheckHostType(stn))
			{	// FINSの場合、MRES,SRESを読み出します。
				PNLLoadStringGlobal(pprgGlobalData, IDS_FINSCOM_OMERR3_1, szBuf2);
				WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szBuf2,
									-1, (LPSTR)sztxtbuf2, STRING_MAX_CHAR, NULL, NULL);
				strcat(sztxtbuf,sztxtbuf2);
				/// ﾎｽﾄ名,割付ｱﾄﾞﾚｽ及び,最後に発生したｴﾗｰをﾒｯｾｰｼﾞに追加
#ifdef _OS9000
				_stprintf(szMes, sztxtbuf, szname,wincmn->getnNowError1(),wincmn->getnNowError2());
#else //_OS9000
				_stprintf(szMes, (const char*)sztxtbuf, szname,wincmn->getnNowError1(),wincmn->getnNowError2());
#endif //_OS9000
			}
			else
			{	// EIPの場合、Gen,Addを読み出します。


				BYTE*	respBuff = (BYTE*)(wincmn->getnNowResponseBufer());
				BYTE	gen = respBuff[4];
				BYTE	additionSize = respBuff[5];
				BYTE	addition1 = respBuff[7];	//Additional ErrorはLH順でバッファに入っているのでHLに並べ替えます。
				BYTE	addition2 = respBuff[6];
				if((DATA_BYTE_SIZE_ERRID == addition1)
				 &&(DATA_BYTE_SIZE_ERRID == addition2))
				{	/* Addtion1,2共に0x80だった場合、NEX専用の特殊エラー */
					/// ﾎｽﾄ名のみ表示となる。
					_stprintf(szMes, sztxtbuf, szname);
				}
				else
				{
					PNLLoadStringGlobal(pprgGlobalData, IDS_EIPCOM_OMERR3_1, szBuf2);
					WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szBuf2,
										-1, (LPSTR)sztxtbuf2, STRING_MAX_CHAR, NULL, NULL);
					strcat(sztxtbuf,sztxtbuf2);
				/// ﾎｽﾄ名及び,最後に発生したｴﾗｰをﾒｯｾｰｼﾞに追加
				_stprintf(szMes, (const char*)sztxtbuf, szname, gen,additionSize,addition1,addition2);
				}
			}
		}else{
			/* 2002.01.31 mod by S.Nakata : M:N対応によりｴﾗｰﾒｯｾｰｼﾞにﾎｽﾄ名追加 */
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szBuf,
								-1, (LPSTR)sztxtbuf, STRING_MAX_CHAR, NULL, NULL);
			if(wincmn->getnNowError1() == 0x7F) {/*EM_MEM_ERROR*/
				/*	$B,$W異常ﾒｯｾｰｼﾞ用のﾎｽﾄ名称(PTﾒﾓﾘ)を取得する */
				LoadString((HINSTANCE)pprgGlobalData->getresourceinstance(), PT_MEM_NO,
								szMes, STRING_MAX);
				WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szMes,
									-1, (LPSTR)szname,  (MAX_HOST_NAME*2), NULL, NULL);
			} else {
				/* PLCへの割付の場合、割付ﾎｽﾄ名称検索 */
				ASSERT(0);
				ExtGetHostName(stn,&hData);
				if((TCHAR)0 == hData.szHostName[0])
				{	// 先頭文字が0だった場合、ホスト名が取れなかったとします。
					// その場合は"???"を表示します。
					sprintf( szname, EMSG_STRING_PRINT_FORMAT_MB, EMSG_MISSING_HOST_MESSAGE_MB );
					// ホスト名は_stprintfの引数になるため、MultiByte文字列とします。
				}
				else
				{
					WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, hData.szHostName,
										-1, (LPSTR)szname,  (MAX_HOST_NAME*2), NULL, NULL);
				}
			}
			/// ﾎｽﾄ名を追加
#ifdef _OS9000
			_stprintf(szMes, sztxtbuf, szname);
#else //_OS9000
			_stprintf(szMes, (const char*)sztxtbuf, szname);
#endif //_OS9000
		}
		break;
	case IDS_FINSCOM_OMERR6:		/* 00/11/06 FinsSendｴﾗｰ追加		*/
		if( nMode==1){
			///	追加分メッセージ内容取得
			PNLLoadStringGlobal(pprgGlobalData, dwID+1, szBuf2);
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szBuf2,
								-1, (LPSTR)sztxtbuf2, STRING_MAX_CHAR, NULL, NULL);
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szBuf,
								-1, (LPSTR)sztxtbuf, STRING_MAX_CHAR, NULL, NULL);
			strcat(sztxtbuf,sztxtbuf2);
			/// 最後に発生したｴﾗｰをﾒｯｾｰｼﾞに追加
#ifdef _OS9000
			_stprintf(szMes, sztxtbuf, wincmn->getnNowError1(),wincmn->getnNowError2());
#else //_OS9000
			_stprintf(szMes, (const char*)sztxtbuf, wincmn->getnNowError1(),wincmn->getnNowError2());
#endif //_OS9000
		}else{
			_tcscpy(szMes, szBuf);
		}
		break;
	case IDS_FINSCOM_OMERR4:
		{
		_TCHAR szAddressW[STRING_MAX] = {0};	// アドレス用バッファ
		CHAR szAddress[STRING_MAX] = {0};		// アドレス用バッファ
		ADDRESS_NUM AddrNum = {0};				// アドレス表示用
		pudData.setprgGlobal( pprgGlobalData );
		PNLLDSTRUCT2STRING procStruct2String = pprgGlobalData->getstruct2string(nCM);

		WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szBuf,
							-1, (LPSTR)sztxtbuf, STRING_MAX_CHAR, NULL, NULL);

		if(wincmn->getnNowError1() == 0x7F) {/*EM_MEM_ERROR*/
			/*	$B,$W異常ﾒｯｾｰｼﾞ用のﾎｽﾄ名称(PTﾒﾓﾘ)を取得する */
			LoadString((HINSTANCE)pprgGlobalData->getresourceinstance(), PT_MEM_NO,
							szMes, STRING_MAX);
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szMes,
								-1, (LPSTR)szname, STRING_MAX, NULL, NULL);
		} else {
			ASSERT(0);
			// ホスト情報を取得します。
			ExtGetHostName(stn,&hData);
			if((TCHAR)0 == hData.szHostName[0])
			{	// 先頭文字が0だった場合、ホスト名が取れなかったとします。
				// その場合は"???"を表示します。
				sprintf( szname, EMSG_STRING_PRINT_FORMAT_MB, EMSG_MISSING_HOST_MESSAGE_MB );
				// ホスト名は_stprintfの引数になるため、MultiByte文字列とします。
			}
			else
			{
				/* 2002.03.05 mod by S.Nakata : 変換サイズ修正*/
				WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, hData.szHostName,
									-1, (LPSTR)szname, (MAX_HOST_NAME*2), NULL, NULL);
			}
		}

		short ch = 0, r = 0;
		long block = 0, addr = 0;

		// 画面番号,ﾎｽﾄ名,割付ｱﾄﾞﾚｽ及び,最後に発生したｴﾗｰをﾒｯｾｰｼﾞに追加
		ch = ( cAdr[0] & 0xFF );
		// 拡張FINSコマンド使用の機種(ブロック番号付き)
		if( IS_EXT_REQUEST_TARGET( hData.wTarget ) ){
			block = ((cAdr[1] & 0xFF) << 8) | (cAdr[2] & 0xFF);
			addr = ((cAdr[3] & 0xFF) << 8) | (cAdr[4] & 0xFF);
			r = (cAdr[5] & 0xFF);
			PNLLDStructFromLDPara2(&pudData, hData.wHostID, hData.wTarget, block, ch, addr, r, &AddrNum);
		// 上記以外の通常のFINSコマンド
		}else{
			addr = ((cAdr[1] & 0xFF) << 8) | (cAdr[2] & 0xFF);
			r = (cAdr[3] & 0xFF);
			PNLLDStructFromLDPara2(&pudData, hData.wHostID, hData.wTarget, 0, ch, addr, r, &AddrNum);
		}

		procStruct2String( &pudData, &AddrNum.data.localdevDev, szAddressW, 1 );
		if( (_TCHAR)0 == szAddressW[0] )
		{	// 先頭文字が0だった場合、アドレスまたはタグ名が取得できなかったとします。
			// その場合は"????"を表示します。
			sprintf( szAddress, EMSG_STRING_PRINT_FORMAT_MB, EMSG_MISSING_ADDRESS_MESSAGE_MB );
			// アドレスは_stprintfの引数になるため、MultiByte文字列とします。
		}
		else
		{
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szAddressW,
						-1, (LPSTR)szAddress, sizeof( szAddress ), NULL, NULL);
		}
		/// ホストタイプを判別します。
		if(0 == IPSSCheckHostType(stn))
		{	// FINSの場合

			PNLLoadStringGlobal(pprgGlobalData, IDS_FINSCOM_OMERR3_1, szBuf2);
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szBuf2,
								-1, (LPSTR)sztxtbuf2, STRING_MAX_CHAR, NULL, NULL);
			strcat(sztxtbuf,sztxtbuf2);
			/// ﾎｽﾄ名及び,最後に発生したｴﾗｰをﾒｯｾｰｼﾞに追加
#ifdef _OS9000
			_stprintf( szMes, sztxtbuf, pprgGlobalData->getrunwindow()->getcrntpage(), szname,
						szAddress, wincmn->getnNowError1(), wincmn->getnNowError2( ) );
#else //OS9000
			_stprintf( szMes, (const char*)sztxtbuf, pprgGlobalData->getrunwindow()->getcrntpage(), szname,
						szAddress, wincmn->getnNowError1(), wincmn->getnNowError2( ) );
#endif //_OS9000
		}
		else
		{	// EIPの場合
			PNLLoadStringGlobal(pprgGlobalData, IDS_EIPCOM_OMERR3_1, szBuf2);
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szBuf2,
								-1, (LPSTR)sztxtbuf2, STRING_MAX_CHAR, NULL, NULL);
			strcat(sztxtbuf,sztxtbuf2);
			BYTE*	respBuff = (BYTE*)(wincmn->getnNowResponseBufer());
			BYTE	gen = respBuff[4];
			BYTE	additionSize = respBuff[5];
			BYTE	addition1 = respBuff[7];	//Additional ErrorはLH順でバッファに入っているのでHLに並べ替えます。
			BYTE	addition2 = respBuff[6];
			// FindTagForFileで取得するタグ名はマルチバイトなので、そのまま使用可能です。
			/// ﾎｽﾄ名及び,最後に発生したｴﾗｰをﾒｯｾｰｼﾞに追加
#ifdef _OS9000
			_stprintf(szMes, sztxtbuf, pprgGlobalData->getrunwindow()->getcrntpage(),
									szname, szAddress, gen,additionSize,addition1,addition2);
#else //_OS9000
			_stprintf(szMes, (const char*)sztxtbuf, pprgGlobalData->getrunwindow()->getcrntpage(),
									szname, szAddress, gen,additionSize,addition1,addition2);
#endif //_OS9000
		}

		break;
		}
	case IDS_EIPCOM_REVISION_ID_ERR:			/// NSとPLCでRevision IDが異なる場合
		/* 2002.01.31 mod by S.Nakata : M:N対応によりｴﾗｰﾒｯｾｰｼﾞにﾎｽﾄ名追加 */
		WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szBuf,
							-1, (LPSTR)sztxtbuf, STRING_MAX_CHAR, NULL, NULL);
		/* PLCへの割付の場合、割付ﾎｽﾄ名称検索 */
		ASSERT(0);
		ExtGetHostName(stn,&hData);
		if((TCHAR)0 == hData.szHostName[0])
		{	// 先頭文字が0だった場合、ホスト名が取れなかったとします。
			// その場合は"???"を表示します。
			sprintf( szname, EMSG_STRING_PRINT_FORMAT_MB, EMSG_MISSING_HOST_MESSAGE_MB );
			// ホスト名は_stprintfの引数になるため、MultiByte文字列とします。
		}
		else
		{
			/* 2002.02.26 APT_MN_001不具合対応 MAX_HOST_NAME→(MAX_HOST_NAME*2) */
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, hData.szHostName,
								-1, (LPSTR)szname, (MAX_HOST_NAME*2), NULL, NULL);
		}
		/// ﾎｽﾄ名を追加
#ifdef _OS9000
		_stprintf(szMes, sztxtbuf, szname);
#else //_OS9000
		_stprintf(szMes, (const char*)sztxtbuf, szname);
#endif //_OS9000
		break;
	case IDS_EIPCOM_SUBRANGE_ERR:
		wcscpy(szMes,szBuf);
		break;
	}
	return -1;
}

// 00/07/23 add by naka (S)
/**
* Fins通信用エラー用異常処理関数です。\n
* 自動復帰なしの設定時、Fins通信処理でのエラーメッセージを表示する
 * @param char  *Adr \n
 *         I: ﾃﾞﾊﾞｲｽｱﾄﾞﾚｽ表示用ﾊﾞｯﾌｧのﾎﾟｲﾝﾀｰ
 * @param short  sDlgFlag \n
 *         I:ｴﾗｰﾀﾞｲｱﾛｸﾞ表示ﾌﾗｸﾞ \n
 *            0:自動復帰ありの場合は異常ﾀﾞｲｱﾛｸﾞを表示しない(ﾓﾆﾀ)\n
 *            1:自動復帰ありの場合は異常ﾀﾞｲｱﾛｸﾞを表示する（現在使用していない）\n
 *        V2.1追加必用   10:自動復帰ありの場合は異常ﾀﾞｲｱﾛｸﾞを表示しない（ﾕｰｻﾞ操作書込み処理からの呼出）\n
 *        V2.1追加必用   20:自動復帰ありの場合は異常ﾀﾞｲｱﾛｸﾞを表示しない（SB/SW書込み処理からの呼出）\n
 *           99:ホストファイルのOPENエラー時の通信異常処理\n
 *
 * @return long  1:IDOK / 2:IDCANCEL / 6:IDYES / 7:IDNO / 0:ｼｽﾃﾑﾒﾕｰ強制切替 \n
 *
 * @see FinsRetryConfirm()
*/
int WINAPI PNLRetryConfirmOM(char* cAdr,			/* ﾃﾞﾊﾞｲｽｱﾄﾞﾚｽ用ﾊﾞｯﾌｧのﾎﾟｲﾝﾀｰ				*/
							 short sDlgFlag)	  	/* 自動復帰ありの場合ｴﾗｰﾀﾞｲｱﾛｸﾞ表示/非表示 	*/
{
	int		nret=IDOK;
	CHAR 	sztxtbuf[1000]	= {0};
	_TCHAR 	szMes[1000]		= {0};
	_TCHAR 	szBuf[1000]		= {0};

	short 	stn = 0;
	int 	nMode = 0;
	DWORD 	dwID = 0;
	short 	sSysMenu = 0,sRecover = 0,sAuto = 0;
	static int nStatus = 0;				/* 2001.12.29 add by S.Nakata : ２点押しでｽﾃｰﾀｽが変わるため保存 */
	static void 	*pWinCmn = NULL;

	BOOL	autoRevertFlag = wincmn->getfAutoRevert();

	/// NSV6.1用FINSﾚｽﾎﾟﾝｽを保持する
	/// ReadHostB/ReadHostW/WriteHostB/WriteHostW命令ではﾒｯｾｰｼﾞを表示しない
	if( pprgGlobalData->getFinsErrorMode() ){
		pprgGlobalData->setnFinsResponse( ( wincmn->getnNowError1() << 8 ) | ( wincmn->getnNowError2() & 0xff ) );
		return IDOK;
	}

	/* 2002.05.16 通信エラー表示がちらつくため表示中は、実行しない */
	/// IDOKで返しておく。
	if ( wincmn->getnNowMsgBox() )
	{
	  	BYTE*	respBuff = (BYTE*)(wincmn->getnNowResponseBufer());
		/// ただし、エラーがRevisionIDエラーの場合は、モニタを止めてしまっているので、再開させる必要がある。
		if( (NULL != respBuff)									// response buffer is exist.
		&&  (0x7E == wincmn->getnNowError1()) )					// EIP error
		{
			BYTE	gen = respBuff[4];
			BYTE	additionSize = respBuff[5];

			/// RevisionIDエラーかどうかを確認します。
			if( ((BYTE)TGCHK_COMM_REVISION_ERROR == gen)			// Gen is Revision ID error 0x0C
			&&  ((BYTE)TGCHK_COMM_NO_ADDITION == additionSize) )	// Additional size is 0
			{	/// タグ照合フラグをセットします。
				if((pprgGlobalData->getrunwindow()->getwaitpage() != (SYS_MENU_PAGE+1))
				&& (pprgGlobalData->getrunwindow()->getwaitpage() != (SYS_MENU_SPECIAL+1)))
				{
					pprgGlobalData->getrunwindow()->setwaitpage((int)(SYS_MENU_EIP_TAG_CHECK+1));
				}
			}
		}
		return IDOK;
	}

	/*
	/// ホストファイルのオープンのエラー等、特殊エラー処理を行います。
	*/
	nret = errChkCheckHighPriorityCommand(cAdr,sDlgFlag,szMes,szBuf,sztxtbuf,autoRevertFlag);
	if( 0 <= nret )
	{	//返り値が0以上だったら、特殊エラーのため、そのまま返り値を上位に返します。
		return nret;
	}

	/*
	///	異常ｺｰﾄﾞから異常メッセージ振り分け
	*/
	nMode = 1;
	dwID = errChkGetErrorMessageId(cAdr, sDlgFlag, sSysMenu, sRecover, sAuto, nMode, autoRevertFlag);

	/// エラーの発生したホストIDを取得します。
    stn = wincmn->getnNowStn();

	// APT20-526 INDEX変更時にQQ登録再登録を行いエラーとなる場合があるので再度通信ｴﾗｰ表示
	// する場合処理しないようにする 2002.03.25 add by S.Nakata
	if ( pprgGlobalData->getonerror() == 1 ) {		//	通信エラーによる終了中
			return(IDOK);								/* 処理せずにリターン(OKで返す)		*/
		}

	/*
	/// リカバー処理実行（CS1モードきり変え）
	*/
	if(sRecover == 1){
		errChkRecoverDisplay();
	}

	/*
	/// 自動復帰のときは、メッセージボックス出さない
	*/
	if( ((!autoRevertFlag) && sAuto == 1)
	 || (sAuto == 0)
	 || (sDlgFlag == DLG_SHOW) )
	{
		///	メッセージ内容取得
		if(dwID != -1){
			/* 2002.01.15 add by S.Nakata -----------------------------------------
			/// メッセージボックスが表示されているか確認し、表示されていたらCLOSEする
			/// 通信異常は、メインで再度表示させる
			------------------------------------------------------------------------*/
			if( CheckSystemDialog( CHK_MSGBOX_DISP ) > 0 ) {
				for(int i=MSG_WIN_NO+MAX_MSG_WIN-1;i>=MSG_WIN_NO;i--){	// Close MsgBox
					if(wincmn->getChild_Dataaddr(i)->child_hwnd) {
						pWinCmn = wincmn;				/* Sendmessage後にwincmn=NULL防止策 */
						SendMessage(wincmn->getChild_Dataaddr(i)->child_hwnd,WM_CLOSE,0,0);
						wincmn = (PCOMMON_DATA)pWinCmn;
					}
				}
				/* PNLCommTimerProcで以下のﾌﾗｸﾞを監視し、MSGBOXが完全にCLOSE後Postする */
				wincmn->setnWaitMsgbox(1);
				wincmn->setnWaitMsgboxuParam(sDlgFlag);
				wincmn->setnWaitMsgboxlParam( (LPARAM)cAdr );

				/* 本関数パラメータそのままメインにPostしておく */
				return(IDOK);
			}

			/// メッセージ文字列を取得します。
			nret = errChkGetErrorMessageById(nMode, dwID, cAdr, szMes, szBuf, sztxtbuf);
			if(0 <= nret)
			{
				return nret;
			}

			/* 00.12.14 add by Nakata */
			if( sSysMenu == 1 ) {
				wincmn->setnSysStyle( wincmn->getnSysStyle() | 0x80 );			/* 終了後ｼｽﾃﾑﾒﾆｭｰへ行くのでﾌﾗｸﾞON	*/
			} else {
				if (wincmn->getnSysStyle() & 0x80)
						wincmn->setnSysStyle( wincmn->getnSysStyle() & ~(0x80) );	/* 終了後ｼｽﾃﾑﾒﾆｭｰへ行かないのでﾌﾗｸﾞOFF*/
			}

			/* M:N対応：モニタフラグのエラービットをONしておく */
			ASSERT(0);
			/// 指定メッセージダイアログ表示OKボタンのみ
			/* 2001.12.29 add by S.Nakata : ２点押しでｽﾃｰﾀｽが変わるため保存(S) */
			nStatus = pprgGlobalData->getpanelstatus();
			/* 2001.12.29 add by S.Nakata : ２点押しでｽﾃｰﾀｽが変わるため保存(E) */

			/// 2002.12.05 mod by S.Nakata
			/// 【仕様変更対応】マクロリトライ仕様に変更したため通信エラー表示中は、ＭＮ制御しない
			if ( sDlgFlag == MACRO_RETRY_CONFIRM ) {
					pprgGlobalData->setonerror(1);				///	通信エラーメッセージ表示中としてモニタ停止
			}
			/// 通信異常メッセージボックス表示を行う
			/// ﾎﾞﾀﾝｽﾀｲﾙによりﾘﾀｰﾝ値が変わる
			/// nret=1:IDOK / 2:IDCANCEL / 6:IDYES / 7:IDNO
			UINT sStyle = (MB_OK | MB_APPLMODAL | MB_ICONERROR);
			nret = PNLFrameMessageStr(pprgGlobalData, szMes, sStyle, MB_ICONASTERISK);

			/* 2001.12.29 add by S.Nakata : ２点押しでｽﾃｰﾀｽが変わるため保存(S) */
			pprgGlobalData->setpanelstatus(nStatus);
			/* 2001.12.29 add by S.Nakata : ２点押しでｽﾃｰﾀｽが変わるため保存(E) */

			// 2004.05.28 [NSV6] No6009、6047不具合対策（通信ｴﾗｰ時ON残り対策）
			for(int i=0;i<pprgGlobalData->getmaxopen();i++) {
				if(pprgGlobalData->getchildrunwindow(i)) {
					PNLEventClearCheck(pprgGlobalData->getchildrunwindow(i)->getwnd(),
										pprgGlobalData, pprgGlobalData->getchildrunwindow(i), 2 );
				}
			}
		}
	} else {
		/* 自動復帰ありでリターン */
		nret = AUTO_REVERT_ERROR_RESP;			/// =-1
	}

	/// IDS_FINSCOM_OMERROR1のときだけ、OKボタン押下後システムメニュー画面へ強制移行
	if(sSysMenu == 1) {								/* 00/11/06 ｼｽﾃﾑﾒﾆｭｰ移行ﾌﾗｸﾞ */

		/*	if(dwID==IDS_FINSCOM_OMERR1 || dwID == IDS_FINSCOM_OMERR4){*/
		/* 00/10/11 ページ切換msgをpost可FlagをSet */
 		if(wincmn->getPageChangePostedFlag()) {
 			wincmn->setPageChangePostedFlag(false);
 		}
		/* 00/10/21
		/// 異常ﾀﾞｲｱﾛｸﾞ表示中に転送画面が起動される場合があるので、その場合は、
		/// システムメニューへいってはいけない。
		*/
		if( wincmn->getnSysMenuFlag() == SYS_TENSO_IDOL_PAGE ) {
			SystemDialogClose(0);
			return IDOK;
		}
		
		/* APT20-364 ｴﾗｰによるｼｽﾃﾑﾒﾆｭｰ移行ﾌﾗｸﾞON 2002.02.25 T.Shimizu */
		wincmn->setnErrToSysMenu(1);

		/* 2000.10.26 : 通信エラーからシステムメニューを表示する場合はシステムダイアログを閉じる */
		/* 2001.12.29 mod by S.Nakata : ランプ系の値変化時ﾏｸﾛ実行の場合、ﾏｸﾛｴﾗｰなのか判別つかないため条件追加 */
		/* 2002.01.10 mod by S.Nakata : マクロ実行中ステータス追加し判断するように変更 */
		if ( pprgGlobalData->getrunwindow()->getonevent() == 1  || pprgGlobalData->getlockpagechange() ||
		     (pprgGlobalData->getpanelstatus() & MAC_RUN_FLAG)) {
			/* 00/11/09 マクロ処理(nOnEvent==1)でエラー発生時、ﾎﾟｯﾌﾟｱｯﾌﾟ画面は、後で閉じる */
			SystemDialogClose(1);
			pprgGlobalData->setpanelstatus(pprgGlobalData->getpanelstatus() | MAC_ERR_RUN_FLAG);/* ｴﾗｰﾀﾞｲｱﾛｸﾞ表示中にする	*/
			/* MAC_ERR_RUN_FLAG は、ﾏｸﾛｴﾗｰ表示後(MAINのWM_USER_PAGEのところ)ノーマルに戻す */
		} else {
			/* 00/11/09 通常の通信でエラー発生時、全てのﾎﾟｯﾌﾟｱｯﾌﾟ画面をここで閉じる */
			SystemDialogClose(0);
		}
		if(dwID == IDS_EIPCOM_REVISION_ID_ERR)
		{	/* EIPタグ照合エラーの場合タグ照合画面を表示 */
			// ただし、もし既に2点押しでシステムメニュー切り替え要求が来ていたら、何もせずに抜ける。
			// child.cppのPNLStartSysMenuで、WIN_MSG_BUTTON_DOWN処理にて2点押しの時の画面セットが行われるので、
			// そのときセットされる可能性のある画面をはじく。
			if((pprgGlobalData->getrunwindow()->getwaitpage() != (SYS_MENU_PAGE+1))
			&& (pprgGlobalData->getrunwindow()->getwaitpage() != (SYS_MENU_SPECIAL+1)))
			{
				PostMessage(pprgGlobalData->getframewindow(), WM_USER_PAGE, 0, (LPARAM)SYS_MENU_EIP_TAG_CHECK);
			}
			else
			{
				// システムメニュー待ち状態の場合、ポストメッセージではなく、TimerでSelectPageを直接呼びます。
				// つまりFrameWndProcを通らないので、タッチ無視フラグをリセットしません。
				// そのため、上で立ててしまっているタッチ無視フラグを、ここでリセットします（タッチ有効にします）。
				wincmn->setnErrToSysMenu(0);
			}
		}
		else
		{	/* それ以外のエラーの場合はこれまでと同じように、システムメニューのメインページを表示。 */
			PostMessage(pprgGlobalData->getframewindow(), WM_USER_PAGE, 0, (LPARAM)SYS_MENU_PAGE);
		}
		/// 強制ｼｽﾃﾑﾒﾆｭｰ移行のため、この後自動でｼｽﾃﾑﾒﾆｭｰ画面に切り替わる
		nret = 0;
	} else {
		/// 2002.12.10 mod by S.Nakata
		/// Fo032-5111 マクロでの異常時は、ダイアログ表示後に実施する
		/// リカバー処理実行（CS1モードきり変え）

/*  通信関係処理と見なし削除：NS構造改善  */

	}
	pprgGlobalData->setonerror(0);

	return(nret);
}

// 00/07/29 add by naka (S)-------------------------------------------------
//
//  機能     : システムダイアログ用クラスを設定
//
//  機能説明 : 仮想ｷｰ、ﾒｯｾｰｼﾞBOX、ﾎﾟｯﾌﾟｱｯﾌﾟ選択、ｼｽﾃﾑﾀﾞｲｱﾛｸﾞのクラス
//
//  返り値   : ０:続行 １:中断　－１：終了
//
//  備考     :
//--------------------------------------------------------------------------
void GetSystemRegisterOM(SHORT nno, PPANEL_RUN_GLOBAL pprgGlobal, WNDCLASSW *wc)
{
	_TCHAR szWk[10];

	ASSERT(wc != NULL);
	ASSERT(pprgGlobal != NULL);

	/// 共通クラス部分を設定
    wc->style = CS_HREDRAW | CS_VREDRAW | CS_DBLCLKS;
    wc->cbClsExtra = 0;
    wc->cbWndExtra = 0;
    wc->hInstance = pprgGlobal->getpanelinstance();
    wc->hIcon = NULL;
    wc->hCursor = NULL;
    wc->hbrBackground = (HBRUSH) NULL;
    wc->lpszMenuName = NULL;

	/// クラス名及び、CallBack関数定義部分設定
	if(nno >= MSG_WIN_NO && nno < MSG_WIN_NO+MAX_MSG_WIN){		// 00.9.8 K.Konomi 複数MsgBox対応
		/// [NSV670] 2006.07.08:多言語化に伴いﾘｿｰｽ化(リソース番号に変更)
		LoadString( ( HINSTANCE )pprgGlobal->getresourceinstance( ), MSGBOX_ID_NO,
				wincmn->getChild_Dataaddr(nno)->szAppName, APP_NAME_LEN);
		swprintf(szWk,("%d"),nno-MSG_WIN_NO);
		wcscat(wincmn->getChild_Dataaddr(nno)->szAppName,szWk);
	} else {
		/// [NSV670] 2006.07.08:多言語化に伴いﾘｿｰｽ化(リソース番号に変更)
		LoadString((HINSTANCE)pprgGlobal->getresourceinstance(), (NS_CHILDTK_ID_NO+nno-4),
				wincmn->getChild_Dataaddr(nno)->szAppName, APP_NAME_LEN);
	}
  	wc->lpszClassName = wincmn->getChild_Dataaddr(nno)->szAppName ;

	switch(nno){
	case TKEY_WIN_NO	:	// TenKeyｳｨﾝﾄﾞｳ用配列ｾｯﾄ位置
    	wc->lpfnWndProc = (WNDPROC) PNLChildWndProc;
		break;
	case FKEY_WIN_NO	:	// FullKeyｳｨﾝﾄﾞｳ用配列ｾｯﾄ位置
    	wc->lpfnWndProc = (WNDPROC) PNLChildWndProc;
		break;
	case MSG_WIN_NO		:	// ﾒｯｾｰｼﾞBOX最大ｳｨﾝﾄﾞｳ配列ｾｯﾄ位置
    	wc->lpfnWndProc = (WNDPROC) MessageBoxWndProc;
		break;
	case POP_MENU_NO	:	// PopUp選択最大ｳｨﾝﾄﾞｳ配列ｾｯﾄ位置
    	wc->lpfnWndProc = (WNDPROC) PopupMenuWndProc;
		break;
	case SYS_DLG_NO		:	// ｼｽﾃﾑﾀﾞｲｱﾛｸﾞ最大ｳｨﾝﾄﾞｳ配列ｾｯﾄ位置
    	wc->lpfnWndProc = (WNDPROC) PNLChildWndProc;
		break;
	default:
		if(nno >MSG_WIN_NO && nno < MSG_WIN_NO+MAX_MSG_WIN)		// 00.9.8 K.Konomi 複数MsgBox対応
	    	wc->lpfnWndProc = (WNDPROC) MessageBoxWndProc;
		break;
	}
}
// 00/07/29 add by naka (E)
// 00/08/22 add by Naka (S)-------------------------------------------------
//
//  機能     : 転送画面表示チェック
//
//  機能説明 : $TR0を監視転送画面のどのフューズか返す
//
//  返り値   : 0:転送未実施時 1:ダウンロード時 2:アップロード時 3:準備中 4:転送完了時
//
//  備考     : PNLGetOpenProject()関数へ組み込む
//--------------------------------------------------------------------------
/**
 * $TR0を監視し、転送画面に切り替えを行う関数です。\n
 * @param PPANEL_RUN_GLOBAL pprgGlobal \n
 *         I: PANEL用GLOBAL構造体のポインタ
 * @return int 0:転送未実施時 1:ダウンロード時 2:アップロード時 3:準備中 4:転送完了時 5:再起動時
 * @see StartRunCheck()
 * @note 2003.10.23 NSV6:転送画面から通常画面にもどることを可能とする。
*/
int	ForOmronTensoCheck(PPANEL_RUN_GLOBAL pprgGlobal)
{
	SHORT	nTenso;
	SHORT	nFlg;
	static void 	*pGlobal;						/* 00.12.06 add by Nakata		*/
	int 	i,nOnEvent = 0;

	/// パラメータ検査
	if( !pprgGlobal ) return(-1);

	/// ｼｽﾃﾑ画面番号取得
	nTenso=wincmn->getnSysMenuFlag();

	///  転送画面表示中か確認
	ASSERT(0);
	nFlg = VLA_TR0000();
#ifdef NB_V1
	nFlg = SWAPWORD(nFlg);
	//printf("nFlg=%04x nTenso=%04x\n", nFlg, nTenso);
#endif
	/// nFlg=0:通常画面表示
	if( nFlg==NO_TENSO_FLAG ) {
		// 2003.10.23 NSV6:転送中から元の画面に戻ったとき呼び出し元に戻る
		if( nTenso >= SYS_TENSO_IDOL_PAGE && nTenso <= SYS_TENSO_UPLD_PAGE ) {
			if ( wincmn->getnTransBackPage() == 0 ) {
				// ユーザ画面から転送画面に切り替わったとき、ユーザ画面に戻る。(0画面指定)
				wincmn->setnSysMenuFlag(0);
				PostMessage(pprgGlobal->getframewindow(), WM_USER_PAGE, 0, (LPARAM)0);
			} else {
				// システムメニュー画面から転送画面に切り替わったとき、システムメニュー保持画面に戻る
				PostMessage(pprgGlobal->getframewindow(), WM_USER_PAGE, 0, (LPARAM)wincmn->getnTransBackPage());
			}
		}
		/// 転送フラグがOFFなのでなにもしない
		return (NO_TENSO_FLAG) ;
	}

	/* 00.12.07 add by Nakata
	/// 待機中から転送画面移行時のみ、全てのﾎﾟｯﾌﾟｱｯﾌﾟ画面を閉じた後に転送画面表示
	*/
	if ( pprgGlobalData->getpanelstatus()&MAC_ERR_RUN_FLAG ) {
		pGlobal = pprgGlobal;
		SystemDialogClose( 4 );
		pprgGlobal = (PPANEL_RUN_GLOBAL)pGlobal;

		/* システムメニュー用チェックを実施 */
		SystemMenuPageCheck( pprgGlobal, SYS_TENSO_IDOL_PAGE );

		//	イベント中に待たされていたページ切り替えを実行
		PNLSelectPage(pprgGlobal->getframewindow(), 0, 0, 0, pprgGlobal, SYS_TENSO_IDOL_PAGE);
		pprgGlobal->setpanelstatus(pprgGlobal->getpanelstatus() & ~(MAC_ERR_RUN_FLAG));

	}

	/* 00.12.10 move by nakata
	/// 現在開いているPopup,Dialog,MsgBoxをすべて閉じる
	*/
	if( nFlg ) {
		pGlobal = pprgGlobal;
		/* 00.12.14 add by Nakata :通信ｴﾗｰ時は、通信ｴﾗｰﾀﾞｲｱﾛｸﾞよりCLOSE処理実行 */
		if (wincmn->getnSysStyle() & 0x80)
			SystemDialogClose(5);
		else
			SystemDialogClose(0);
		pprgGlobal = (PPANEL_RUN_GLOBAL)pGlobal;
	}
	
	/* APT01-214 2002.01.18 add by S.Nakata :どのWindowかで入力中かをチェックする。入力中でも切り替えない */
	nOnEvent = 0;
	for(i = 0; i < pprgGlobal->getmaxopen(); i++){
		if(pprgGlobal->getchildrunwindow(i) && pprgGlobal->getchildrunwindow(i)->getonevent() == 1){
			nOnEvent = 1;
			break;
		}
	}
	/* 2002.01.15 add by S.Nakata (品質改善対応) 通信エラー表示中に転送画面に切り替わらない対策 */
	if( CheckSystemDialog( CHK_ALL_DISP ) > 0 || nOnEvent ) {
		/* まだ何らかのウィンドウ画面が開いていたら次回再度CLOSEする*/
		/* もしくは、入力が完了するまで一旦まってあげる 			*/
		return (NO_TENSO_FLAG) ;
	}

	/// nFlg=3:転送準備中画面表示を行う
	if( nFlg==TENSO_IDOL_FLAG && nTenso!=SYS_TENSO_IDOL_PAGE) {
		// 2003.10.24 NSV6:ｼｽﾃﾑﾒﾆｭｰ画面から切り替わったかどうか確認
		if( nTenso < SYS_TENSO_IDOL_PAGE || nTenso > SYS_TENSO_UPLD_PAGE ) {
			wincmn->setnTransBackPage(nTenso);
		}
		/// ｼｽﾃﾑﾒﾆｭｰﾌﾗｸﾞに転送準備中画面番号を入れ、ｼｽﾃﾑﾒﾓﾘｰ監視を行わせないようにする
		wincmn->setnSysMenuFlag(SYS_TENSO_IDOL_PAGE);
		/* 00.12.14 add by Nakata :MSGBOXがすべて閉じてから画面切替えさせる */
		if ( wincmn->getnNowMsgBox() != 0 ) {
			wincmn->setnSysMenuFlag(0);
		} else {
			///	ページ変更メッセージをポスト
			PostMessage(pprgGlobal->getframewindow(), WM_USER_PAGE, 0, (LPARAM)SYS_TENSO_IDOL_PAGE);
		}
		return (TENSO_IDOL_FLAG);		/* 転送準備中画面表示 */
	} else
	/// nFlg=1:ダウンロード画面表示を行う
	if( nFlg==DOWNLOAD_FLAG && nTenso!=SYS_TENSO_DWNLD_PAGE) {
		// 2003.10.24 NSV6:ｼｽﾃﾑﾒﾆｭｰ画面から切り替わったかどうか確認
		if( nTenso < SYS_TENSO_IDOL_PAGE || nTenso > SYS_TENSO_UPLD_PAGE ) {
			wincmn->setnTransBackPage(nTenso);
		}
		/// ｼｽﾃﾑﾒﾆｭｰﾌﾗｸﾞに転送中画面番号を入れ、ｼｽﾃﾑﾒﾓﾘｰ監視を行わせないようにする
		wincmn->setnSysMenuFlag(SYS_TENSO_DWNLD_PAGE);
		///	ページ変更メッセージをポスト
		PostMessage(pprgGlobal->getframewindow(), WM_USER_PAGE, 0, (LPARAM)SYS_TENSO_DWNLD_PAGE);
		TRACE3(("*************ダウンロード画面表示**************\n"));
		return (DOWNLOAD_FLAG);			/* 転送中画面表示 */
	} else
	/// nFlg=2:アップロード画面表示を行う
	if( nFlg==UPLOAD_FLAG && nTenso!=SYS_TENSO_UPLD_PAGE) {
		// 2003.10.24 NSV6:ｼｽﾃﾑﾒﾆｭｰ画面から切り替わったかどうか確認
		if( nTenso < SYS_TENSO_IDOL_PAGE || nTenso > SYS_TENSO_UPLD_PAGE ) {
			wincmn->setnTransBackPage(nTenso);
		}
		/// ｼｽﾃﾑﾒﾆｭｰﾌﾗｸﾞにアップロード画面番号を入れ、ｼｽﾃﾑﾒﾓﾘｰ監視を行わせないようにする
		wincmn->setnSysMenuFlag(SYS_TENSO_UPLD_PAGE);
		///	ページ変更メッセージをポスト
		PostMessage(pprgGlobal->getframewindow(), WM_USER_PAGE, 0, (LPARAM)SYS_TENSO_UPLD_PAGE);
		TRACE3(("*************アップロード画面表示***********\n"));
		return (UPLOAD_FLAG);			/* アップロード画面表示 */
	} else
	/// nFlg=4:転送完了画面表示を行う
	if( nFlg==TENSO_FINISH_FLAG && nTenso!=SYS_TENSO_FINISH_PAGE) {
		// 2003.10.24 NSV6:ｼｽﾃﾑﾒﾆｭｰ画面から切り替わったかどうか確認
		if( nTenso < SYS_TENSO_IDOL_PAGE || nTenso > SYS_TENSO_UPLD_PAGE ) {
			wincmn->setnTransBackPage(nTenso);
		}
		/// ｼｽﾃﾑﾒﾆｭｰﾌﾗｸﾞに転送完了画面表示を入れ、ｼｽﾃﾑﾒﾓﾘｰ監視を行わせないようにする
		wincmn->setnSysMenuFlag(SYS_TENSO_FINISH_PAGE);
		///	ページ変更メッセージをポスト
		PostMessage(pprgGlobal->getframewindow(), WM_USER_PAGE, 0, (LPARAM)SYS_TENSO_FINISH_PAGE);
		TRACE3(("*************転送完了画面表示***********\n"));
		return (TENSO_FINISH_FLAG);		/* 転送完了画面表示 */
	} else
	/// nFlg=5:再起動を行う
	if( nFlg==APT_RESET_FLAG ) {
		/// ハードリセットを行う
		APTReStart();
		return (APT_RESET_FLAG);		/* 転送完了画面表示 */
	}

	/// 転送フラグに１から５以外の値が入ったときなにもしない
	return (NO_TENSO_FLAG) ;
}
// 00/08/22 add by Naka (E)

// 00/08/08 add by naka (S)-------------------------------------------------
/* ======================================================================== */
/**
* StartRunInitの説明\n
* ＮＳ専用の初期化処理を行う\n
* ・FGWとの同期をとるための初期処理\n
* ・$SB24によるビデオキャプチャ方法設定
* NSV5:ﾃﾞﾊﾞｲｽﾓﾆﾀ設定情報があれば$Lから取得する
*
* @param HWND				hWnd		I:ウィンドウハンドル
* @param PPANEL_RUN_GLOBAL	pprgGlobal	I/O:ラン共通構造体
* @param PPANEL_RUN_GLOBAL	wincmn		O:外部変数\n
*							(NS用共通構造体)
*
* @return short		NO_ERROR(0) : 正常起動可能･･･通常の起動画面表示へ
*					その他      : 正常起動不可･･･Connecting画面表示へ
*
* @see PNLGetOpenProject()
* @note		2004-04-26 NSV6 BCD／BIN対応 \n
* @todo 1. 2004.08.31 [NSV6.02]ﾃﾞｰﾀﾓｼﾞｭｰﾙ作成ｴﾗｰ対応
*/
SHORT StartRunInit( HWND 				hWnd, 			// ウィンドウハンドル
					PPANEL_RUN_GLOBAL 	pprgGlobal )	// ラン外部変数構造体のﾎﾟｲﾝﾀｰ
{
	SHORT	nRet;

	ASSERT(pprgGlobal != NULL);

	/* NSV5:デバイスモニタの設定情報があれば読み込む */
	Dm_MemInit();

	/* Connecting画面表示時は、ﾌﾟﾛｼﾞｪｸﾄﾛｰﾄﾞ時ﾏｸﾛ実行不可 */
	wincmn->setnMacroProjectLoad(0);		/* 00/10/12 ﾌﾟﾛｼﾞｪｸﾄﾛｰﾄﾞ時ﾏｸﾛ実行不可 */

	/* $SBによるビデオキャプチャ実施方法取得 2002.10.02 */
	wincmn->setnSysCaptureSet( PNLSysVideoCap( pprgGlobal ) );

//IPSS機能制限による除外
//#ifndef _LINUX
	/* BCD／バイナリフラグ取得 2004-04-27 */
	PNLInitBcdBin(pprgGlobal);
//#endif //_LINUX

	/// $TR1001の値を取得する（既に$TR1001が０のときは、すぐに通常画面表示を行う
	ASSERT(0);
	nRet = VLA_TR1001();

	// todo 1. [NSV6.02]終了用ｴﾗｰﾌﾗｸﾞをONの場合、ﾃﾞｰﾀﾓｼﾞｭｰﾙの作成に失敗しているため再起動させる
	if( pprgGlobal->getonerrorend()&&pprgGlobal->getsystemquit() ) {
		nRet=MAKE_DATAMOD_ERROR;
	}
	if(nRet==NO_ERROR) {
		/// 監視フラグを通常画面表示にする
		pprgGlobal->setpanelstatus(RUN_RUN_FLAG);
		/// SB/SW監視登録
		PANEL_USER_DLL pudData;
		pudData.setprgGlobal(pprgGlobal);
		pprgGlobal->getstartcommand(0)( &pudData, 0, 0 );
		wincmn->setnMacroProjectLoad(1);		/* 00/10/12 ﾌﾟﾛｼﾞｪｸﾄﾛｰﾄﾞ時ﾏｸﾛ実行可 */

		TRACE16(("StartRunInit:return(NO_ERROR)\n"));
		return(NO_ERROR);
	}
	/// 監視フラグを起動中にする
	pprgGlobal->setpanelstatus(IDOL_RUN_FLAG);
	// 00/08/29 add by naka (S) : FGW同期中通信しないようにフラグを立てる
	wincmn->setnSysMenuFlag(IDOL_PANEL_NO);

	/// 起動中画面表示
	PNLSelectPage(hWnd, 0, (WPARAM)0, (LPARAM)0, pprgGlobal, IDOL_PANEL_NO);
	TRACE3(("*************StartRunInit PNLSelectPage Page=%d**************\n",
			IDOL_PANEL_NO));
#ifndef _LINUX
	nRet = 0;
#endif //_LINUX

	TRACE16(("StartRunInit_end:nRet=%d\n",nRet));
	return(nRet);
}

//--------------------------------------------------------------------------
/**
* StartRunCheckの説明\n
*   FGWとの同期処理および転送画面への切換監視を行う関数です\n
* @param PPANEL_RUN_GLOBAL pprgGlobal	I:RUN専用Global領域
* @return short ０:正常終了/３，４，５，７：継続可能以上/その他:異常
* @see	PNLCommTimerProc
* @note	2003.09.10 [NSV5]BMPｷｬｯｼｭﾒﾓﾘをﾌﾗｯｼｭする監視処理追加
* @todo 1. 2004.08.31 [NSV6.02]ﾃﾞｰﾀﾓｼﾞｭｰﾙ作成ｴﾗｰ対応
* @todo 2. 2006.06.06 [NSV6266A]イビデン対応
* @todo 3. 2006.09.06 [NSV660A]イビデン対応：ﾍﾞｰｽ画面が正常になるまでSB/SWの処理行わないようにする
* @todo 4. 2007.10.22 [NSV700M]ｱﾗｰﾑ・ﾗﾀﾞｰﾓﾆﾀｰ連動対応
* @todo 5. 2011.03.01 [NSV850]NEXトラブルシュータ終了時の起動画面対応
*/
SHORT StartRunCheck( PPANEL_RUN_GLOBAL pprgGlobal )		// ラン外部変数構造体のﾎﾟｲﾝﾀｰ
{
	SHORT	nRet;
	SHORT 	nPageNo,nStatus;
	LONG 	lAdrCB,lAdrCW;
	_TCHAR 	szMes[STRING_MAX+1];
	CHAR 	sztxtbuf[STRING_MAX+1];
	PANEL_SYSTEM *pnlSystem;                 //  システムデータ
	SHORT			nFlg;

	/// パラメータ検査
	if( !pprgGlobal ) return(-1);
	
	// 2003.09.10 BMPｷｬｯｼｭ領域開放用$TRを監視
	VLA_EvntRead(SMEM_OM_TR, ADDR_CLEAR_BMP_TR, 1, &nFlg);
	if( nFlg ) {
		IPSSFlashImageMemory();
		nFlg = 0;
		VLA_EvntWrite(SMEM_OM_TR, ADDR_CLEAR_BMP_TR, 1, &nFlg);
	}

	/// 監視フラグを取り出す
	nStatus = pprgGlobal->getpanelstatus() ;

	/// 転送起動か監視する
	if ( (nRet=ForOmronTensoCheck(pprgGlobal)) != NO_TENSO_FLAG) {
		/// 監視フラグを転送画面表示中に変更する
		pprgGlobal->setpanelstatus(TEN_RUN_FLAG);
		return(nRet);
	}

	/// システムメニュー及び転送中処理の場合は、監視しない(通常画面表示中も)
	if( nStatus==RUN_RUN_FLAG ||
		nStatus==SYS_RUN_FLAG ||
		nStatus==TEN_RUN_FLAG) {
		/// todo 3. [NSV660A] Connecting中は、ｴﾗｰで返すSB/SWの処理させない
		PROJECT_FILE *pprjfileData = pprgGlobal->getprojectdata();	//	プロジェクトデータ
		short	sNum  = 0;
		WORD	wPageNo=0;
		if( ( pprgGlobal->getsbswinit() == 1 && pprgGlobal->getrunwindow()->getcrntpage() == IDOL_PANEL_NO )
		|| pprgGlobal->getNexTSPLCCheck() && pprgGlobal->getrunwindow()->getcrntpage() == IDOL_PANEL_NO ){
			// todo 5. モニタ数0の場合にはgetMonitorDoneがtrueにならない
			short nTotal = 0;
			for( WORD nWcnt = 0; nWcnt < pprgGlobal->getmaxopen(); nWcnt++ ){
				if( nWcnt == pprgGlobal->getrunwindow()->getwindowid() ){
					nTotal += pprgGlobal->getrunwindow()->getlocaldevnum(0);
				} else if(pprgGlobal->getchildrunwindow(nWcnt)){
					nTotal += pprgGlobal->getchildrunwindow(nWcnt)->getlocaldevnum(0);
				}
			}
			/// モニタが完了していないときは、処理しない
			if( !Chk1CycleFlags() || !pprgGlobal->getMonitorDone() ) {
				// 	todo 5. モニタが何も無い場合、getMonitorDoneがfalseのままなので、
				// 下記処理を通し画面を切り替える
				if( nTotal != 0 ){
					return -1;
				}
			}
			/// PLCの状態で起動するとき、ﾍﾞｰｽ画面がまだ正常に表示されていない(Connecting画面表示中)
			wPageNo = PNLGetCWWord(pprgGlobal, PANEL_SYSCW_PAGEOUT, 0);
			sNum = wPageNo;
			// todo 5. Connecting画面のままになることがあるのでエラーとしない
			switch( PNLCnvSWBcdBin( pprgGlobal, TYPE_DISP, CNVTYPE_BCD2BIN, &sNum ) ){
			case 0:		/* 変換エラー */
				// NOP
				break;
			default:
			case 1: 	/* 変換成功 */
				if( ( sNum < 0 ) || ( sNum > PAGE_EXTSHEET_MIN ) ) {
					/* セットされている数値が範囲外の場合	*/
					wPageNo = 0;
					pprgGlobal->getprojectdata()->nSystemCW[PANEL_SYSCW_PAGEOUT] = wPageNo;
					PNLCnvSWBcdBin(pprgGlobal, TYPE_DISP, CNVTYPE_BIN2BCD, &wPageNo);
					PNLSetCW( pprgGlobal, PANEL_SYSCW_PAGEOUT, sizeof( WORD ), &wPageNo, 0 );
			}
				else {
			wPageNo = (WORD)sNum;
				}
				break;
			}
			/// 画面番号がシステムメニューの画面の場合は、起動画面にする
			if( wPageNo == 0xFFFF ||  PNLIsSystemMenu( pprgGlobal, wPageNo ) != 0 ) {
				// NSV625:表示するページ番号を取得する
				//todo 4.[NSV700M]ｱﾗｰﾑ・ﾗﾀﾞｰﾓﾆﾀｰ連動対応
				PANEL_USER_DLL pudData;
				memset(&pudData,0,sizeof(PANEL_USER_DLL));
				pudData.setprgGlobal(pprgGlobal);
				pnlSystem = &pprgGlobal->getprojectdata()->pnlSystem;
				wPageNo = PNLLoadUserPage( &pudData, pnlSystem->wStartScreen );
				pprgGlobal->getprojectdata()->nSystemCW[PANEL_SYSCW_PAGEOUT] = wPageNo;
				PNLCnvSWBcdBin(pprgGlobal, TYPE_DISP, CNVTYPE_BIN2BCD, &wPageNo);
				PNLSetCW(pprgGlobal,PANEL_SYSCW_PAGEOUT,sizeof(WORD),&wPageNo,0);
				return (NO_ERROR);
			}
			/// 画面が存在するか確認する
			else if (IPSSChkScreenExist((short)wPageNo) == 0) {
				resetSBSWInitialFlg();
				return (-1);
			}
			/// ポップアップ画面は無効。
			else if( (PNLIsPopupPage(pprjfileData,wPageNo)!=0) ){
				resetSBSWInitialFlg();
				return (-1);
			}
		}
		return (NO_ERROR);
	}
	
	/* 00/10/16 システムメニュー画面表示時は、$TR1001は監視しない */
	if ( wincmn->getnSysMenuFlag() != IDOL_PANEL_NO ) {
		return (NO_ERROR);
	}
	
	/// $TR1001の値を取得する
	ASSERT(0);

	nRet = VLA_TR1001();

	TRACE3(("<<<<<<<<<<<<<<< StartRunCheck VLA_TR1001 nRet=%d "
			">>>>>>>>>>>>>>>>>>\n", nRet));
	// todo 1. [NSV6.02]終了用ｴﾗｰﾌﾗｸﾞをONの場合、ﾃﾞｰﾀﾓｼﾞｭｰﾙの作成に失敗しているため初期化ｴﾗｰを表示
	if( pprgGlobal->getonerrorend()&&pprgGlobal->getsystemquit() ) {
		nRet=MAKE_DATAMOD_ERROR;
	}
	/// ＄TR1001の値が０の場合、通常画面を表示させる。
	if(nRet==NO_ERROR){
		pnlSystem = &pprgGlobal->getprojectdata()->pnlSystem;
		if(pprgGlobal->gettestmode() && pprgGlobal->getinitpage() > 0){
			///	プロジェクトの指定ページを読みだし
			nPageNo = pprgGlobal->getinitpage() - 1;
			pprgGlobal->setinitpage(0);
		} else {
			///	プロジェクトの指定ページを読みだし
			nPageNo = pnlSystem->wStartScreen;
		}

		//タグテーブルの照合が必要かどうかを確認します。
		int	tagListRequired=PNLCheckTagList();
		if(TGCHK_NOT_NECESSARY != tagListRequired)
		{	// タグ照合が必要な場合
			if(pprgGlobal->getsbswinit() == 1 || pprgGlobal->getNexTSPLCCheck() ){
				nPageNo = IDOL_PANEL_NO;
			}
			// イビデン対応のケースの場合、タグ照合後の戻り先画面がConnecting画面になるようにします。そのため、elseではなく、一連の流れとしました。
			///	画面ヒストリに登録
			if ( pprgGlobal->getrunwindow() != NULL )
			{
				PNLSetHistory(pprgGlobal->getrunwindow(), nPageNo);
			}
			/// 初期画面をグローバル領域にセットします。
			wincmn->setnNowPage(SYS_MENU_EIP_TAG_CHECK);		// 呼び先ページ番号（システム設定用）
			wincmn->setnBackPage(nPageNo);				// 呼び元ページ番号（システム設定用）
			nPageNo=SYS_MENU_EIP_TAG_CHECK;				//切り替え先ページ番号をタグ照合画面に変更します。
		}
		else
		{	// タグ照合が不要な場合
// 2006.06.06	todo 2.
			if(pprgGlobal->getsbswinit() == 1 || pprgGlobal->getNexTSPLCCheck() ){
				nPageNo = IDOL_PANEL_NO;
			}else{

				TRACE3(("StartRunCheck pprw=%p,nPageNo=%d\n",
						pprgGlobal->getrunwindow(), nPageNo));
				///	画面ヒストリに登録
				if ( pprgGlobal->getrunwindow() != NULL )
					PNLSetHistory(pprgGlobal->getrunwindow(), nPageNo);

				/// CB/CW initial data set
				if(pprgGlobal->getprojectdata()->nSystemValueValid){
					lAdrCB=pprgGlobal->getprojectdata()->pnlSystem.lCB;
					lAdrCW=pprgGlobal->getprojectdata()->pnlSystem.lCW;
					pprgGlobal->getprojectdata()->nSystemCW[PANEL_SYSCW_PAGEOUT] = nPageNo;

// 2004-04-27	$SWのBCD／バイナリ対応
					PNLCnvSWBcdBin(pprgGlobal, TYPE_DISP, CNVTYPE_BIN2BCD, &nPageNo);
					PNLSetCW(pprgGlobal,lAdrCW+PANEL_SYSCW_PAGEOUT,sizeof(WORD),&nPageNo,0);
				}
// 2006.06.06	todo 2.
			}
		}

		/// SB/SW監視登録
		PANEL_USER_DLL pudData;
		pudData.setprgGlobal(pprgGlobal);
		pprgGlobal->getstartcommand(0)( &pudData, 0, 0 );
		TRACE3(("StartRunCheck nPageNo=%d\n", nPageNo));
		pprgGlobal->getrunwindow()->setcommmode(0);
		/*
		/// 通常処理可能となったので、ﾌﾟﾛｼﾞｪｸﾄﾏｸﾛを実行させる(画面切替え初期時に実行)
		*/
		wincmn->setnMacroProjectLoad(1);		/* 00/10/12 ﾌﾟﾛｼﾞｪｸﾄﾛｰﾄﾞ時ﾏｸﾛ実行可 */

		///	ページ変更メッセージをポスト
		PNLCnvSWBcdBin(pprgGlobal, TYPE_DISP, CNVTYPE_BCD2BIN, &nPageNo);	// No6252不具合修正
		PostMessage(pprgGlobal->getframewindow(), WM_USER_PAGE, 0, (LPARAM)nPageNo);

		/// 監視フラグを通常画面表示中に変更する
		pprgGlobal->setpanelstatus(RUN_RUN_FLAG);

		return(NO_ERROR);
	}

	switch (nRet) {
	case 3:				// 継続可能異常：ﾘﾄﾗｲ回数ｵｰﾊﾞｰ(初期監視時このｴﾗｰｺｰﾄﾞが入っている)
	case 4:				// 継続可能異常：FINSｴﾗｰﾚｽﾎﾟﾝｽ受信
	case 5:				// 継続可能異常：NTLinkｴﾗｰﾚｽﾎﾟﾝｽ受信
	case 7:				// 継続可能異常：不明な機種ｺｰﾄﾞ
		break;
	case 1: 			// 初期化に失敗しました
	case 2:				// シグナルが発生しました
	case 6: 			// バッファオーバーフローです
	case 8: 			// ＩＮＩファイルのオープンに失敗しました
	case 9: 			// ＩＮＩファイルにエントリーがありません
	case 10: 			// テンポラリーファイルの作成に失敗しました
	case 11: 			// プロファイルにセクションがありません
	case MAKE_DATAMOD_ERROR: 	// [NSv6.02]データモジュールの初期化に失敗
		/// 監視フラグをｼｽﾃﾑ異常ﾀﾞｲｱﾛｸﾞ画面表示中に変更する
		pprgGlobal->setpanelstatus(SYS_RUN_FLAG);

		/// 指定メッセージダイアログ表示OKボタンのみ
		// todo 1. [NSV6.02]ｴﾗｰｺｰﾄﾞが101の場合は、初期化ｴﾗｰ用ﾒｯｾｰｼﾞにする
		if( nRet == MAKE_DATAMOD_ERROR ) {
			LoadString((HINSTANCE)(HINSTANCE)pprgGlobalData->getresourceinstance(), IDS_INIT_ERROR_NO_1, szMes, STRING_MAX);
		} else {
		    LoadString((HINSTANCE)(HINSTANCE)pprgGlobalData->getresourceinstance(), (IDS_INIT_ERROR_NO_1+nRet-1), szMes, STRING_MAX);
		}
		WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szMes,
							-1, (LPSTR)sztxtbuf, STRING_MAX_CHAR, NULL, NULL);
		/// ｴﾗｰｺｰﾄﾞ追加
#ifdef _OS9000
		_stprintf(szMes, sztxtbuf, nRet);
#else //_OS9000
		_stprintf(szMes, (const char*)sztxtbuf, nRet);
#endif //_OS9000
		TRACE3(("------------  異常メッセージは,[%s],nRet=%d\n",
				sztxtbuf, nRet));
		PNLFrameMessageStr(pprgGlobalData, szMes,
					MB_OK | MB_APPLMODAL | MB_ICONERROR, MB_ICONASTERISK);		/* 00/10/24 異常ｱｲｺﾝ表示に変更 */
		// todo 1. [NSV6.02]リターンコードが１０１の場合は、NSを再起動させる。
		if( nRet == MAKE_DATAMOD_ERROR ) {
			/// NS再起動
			APTReStart();
			exit (APT_RESET_FLAG);
		} else {
		        /// システム異常ダイアログ表示後、システムメニュー
		        PostMessage(pprgGlobalData->getframewindow(), WM_USER_PAGE, 0, (LPARAM)SYS_MENU_PAGE);
		}
		break;
	default:			// 不明
		TRACE3(("＄TR1001に不明なエラーコードが入っている=%d\n", nRet));
		break;
	}
	return (nRet);
}



/////////////////////////////////////////////////////////////////////////////
/**
* SystemMenuPageCheck \n
*   システムメニューへの切り換え制御とシステムメニューからの戻り処理\n
*   システムメニューへ切り換える場合は戻り先を保存する
*
* @param	PPANEL_RUN_GLOBAL		*pprgGlobal		I:共通外部変数
* @param	LPARAM					lParam			I:切り換え先画面番号
*
* @return	LPARAM >=0      : 指定画面番号\n
* @return	LPARAM == -9999 : ｼｽﾃﾑﾒﾆｭｰの戻り先がﾎﾟｯﾌﾟｱｯﾌﾟ画面になっている\n
*
* @see		FrameWndProc[WM_USER_PAGE]、ForOmronTensoCheck
* @note		NSV7:[NSJ]ユーザ画面からトラブルシュータへの切り換えを許可
* @note 2005.09.06 V6243A:ﾕｰｻﾞ画面から切り換え可能なｼｽﾃﾑ画面に特殊画面とPLCﾃﾞｰﾀﾄﾚｰｽを追加
* @todo 1.	2004.05.21 [NSV6]高負荷画面でｼｽﾃﾑﾒﾆｭｰ上にﾎﾟｯﾌﾟｱｯﾌﾟ画面が表示されるため
*			ｼｽﾃﾑﾒﾆｭｰ切替時、なんらかPopup画面が開いていたら閉じる処理組み込む。
* @todo 2.	2005.10.13 [NSV627] CB1104指摘不具合対応(NSJ対応時に混入した不具合対応)
* @todo 3.	2006.02.22 [NSV660] APT05-103 市場不具合対応(ﾍﾞｰｽ画面+ﾎﾟｯﾌﾟｱｯﾌﾟ表示時ｽﾄﾛｰﾌﾞがONしない)
* @todo 4.	2006.11.16 NT互換ドライバ不具合 NT30/620のときは画面ストローブの立つ位置ををPage.cppの画面切り替えの位置に移動\n
*
*/
LPARAM SystemMenuPageCheck( PPANEL_RUN_GLOBAL	pprgGlobal,	// ラン外部変数構造体のﾎﾟｲﾝﾀｰ
							LPARAM				lParam )	// メッセージパラメータのポインター
{

	ASSERT(pprgGlobal != NULL);

	PROJECT_FILE *pProj = pprgGlobal->getprojectdata();			//	プロジェクトデータ
	int 	nPC = 0;
	long 	lAdrCB=PANEL_SYSMEM_OM_OFFSET;
	SHORT	wScreen;//[NSV720]2008.2.15

	TRACE3(("SystemMenuPageCheck lParam = %d,wCrntPage=%d,SW=%d\n",
			lParam, pprgGlobal->getrunwindow()->getcrntpage(),
			PNLGetCWWord(pprgGlobal, PANEL_SYSCW_POPPAGE0, 0)));

	/* V110_2-1 キーパッド表示途中のシステムメニュー移行設定 2001.06.15 T.Shimizu */
	if ( pprgGlobal->getrunwindow()->getcrntpage() != pprgGlobal->getchildrunwindow(0)->getcrntpage() )
	{
		pprgGlobal->setrunwindow(pprgGlobal->getchildrunwindow(0));
	}

	/*[NSV720]システムメニューから操作ログ画面が呼ばれたときは4008、以外は0をTR102に格納 2008.2.15*/
	if( lParam == SYS_MENU_OPELOG1 || lParam == SYS_MENU_OPELOG2 )
	{
		if( pprgGlobal->getchildrunwindow(0)->getcrntpage() == SYS_MENU_SPECIAL )
		{
			wScreen = SYS_MENU_SPECIAL;
		}
		else
		{
			/*2008.4.18 CB/67 画面番号に0をセットしても呼出元画面にもどらない仕様に変わっているので修正*/
//			wScreen = 0;
			wScreen = pprgGlobal->getchildrunwindow(0)->getcrntpage();
		}
		VLA_EvntWrite( SMEM_OM_TR, 102, 1, &wScreen );
	}

	/// 起動中画面表示中にシステムメニュー画面が表示された場合は、
	/// プロコン画面、デバイスモニタ画面、通信テスト画面は表示させない
	/// →システムメニューのユーザー関数で判断する（初期化処理が動作するから）
	if (pprgGlobal->getrunwindow()->getcrntpage() < SYS_MENU_PAGE &&
	    (lParam==SYS_SCREEN_SAVER_PAGE ||		/* スクリーンセーバ（システム画面）	  */
		 lParam==SYS_MENU_PAGE         ||		/* システムメニュー画面	              */
		 lParam==SYS_MENU_EIP_TAG_CHECK  ||		/* タグ照合画面			              */
		 lParam==SYS_MENU_EIP_TAG_RESULT ||		/* タグ照合結果表示画面	              */
		 lParam==SYS_SWITCHBOX         ||		/* SwitchBox画面 2002.09.27 T.Shimizu */
		 lParam==SYS_CAPTUREDISP       ||		/* キャプチャデータ表示画面 s.okui    */
		 lParam==SYS_TROUBLESHOOT      ||		/* [NSV7]トラブルシュータ */
		 lParam==SYS_MENU_SPECIAL      ||		/* NSV6243A:特殊画面(2点押し)           */
		 lParam==SYS_DATATRACE         ||		/* NSV6243A:PLCデータトレース           */
		 lParam==IDOL_PANEL_NO         ||		/* 起動中画面(00/08/08)	              */
		 lParam==SYS_TENSO_IDOL_PAGE) ) {		/* 転送準備中画面	                  */

		// todo 1. [NSV6]No6027不具合修正
		SystemDialogClose(0);				/* 全て閉じる*/
		if( VLA_TR1001()!= NO_ERROR)
		{
			/// [NSV6]まだ通信開始していないので開始する(Connectingで2点押しで切替)
			PANEL_USER_DLL pudData;
			pudData.setprgGlobal(pprgGlobal);
			pprgGlobal->getstartcommand(0)( &pudData, 0, 0 );
		}

		if ( (lParam == SYS_MENU_EIP_TAG_CHECK) && (pprgGlobal->getchildrunwindow(0)->getcrntpage() == IDOL_PANEL_NO ) )
		{
			// 切り替え先がタグ照合画面で現在の画面がConnecting画面なら既にStartRunCheckにてBackPageが設定されているので、ここでは何もしない。
			// もし起動時以外にConnecting画面を表示するケースを追加するなら、StartRunCheckの処理も見直すこと。
		}
		else
		{
			/* システムメニュー画面表示 */
			wincmn->setnNowPage(lParam);									// 呼び先ページ番号（システム設定用）
			wincmn->setnBackPage(pprgGlobal->getchildrunwindow(0)->getcrntpage());	// 呼び元ページ番号（システム設定用）
		}
		TRACE3((" >>> Disp System Menu : NowPage=%d, BackPage=%d\n", wincmn->getnNowPage(), wincmn->getnBackPage()));

	}
	else
	{
		/*
		/// 通常画面切替えの処理（システムメニューからの戻りは、0指定)
		*/
		TRACE3((" <<< From System Menu : lParam=%d, NowPage=%d, BackPage=%d\n", lParam, wincmn->getnNowPage(), wincmn->getnBackPage()));

		if(lParam<SYS_MENU_PAGE)
		{
			/* 通常画面操作 */
			if ( pprgGlobal->gettestmode() & 0x0001 )
			{
				/* テストモード */
			}
			else
			{
				/*2008.4.28 CB108*/
				LPARAM lParamBackup = 0;
				if( wincmn->getnNowPage() == SYS_MENU_OPELOG1 || wincmn->getnNowPage() == SYS_MENU_OPELOG2 )
				{
					lParamBackup = lParam;
					lParam = 0;
				}
				/* システムメニューから戻りときは、ページ０で指定されてくる */
				/* Ver3 先頭と数を定義して使用するように変更 2002.08.23 T.Shimizu */
				if( lParam==0 &&
					( (wincmn->getnNowPage()>=PAGE_SYSMENU_MIN) && (wincmn->getnNowPage()<=PAGE_SYSMENU_MAX) ||
					  (wincmn->getnNowPage()>=PAGE_EXTSYSMENU_MIN) && (wincmn->getnNowPage()<=PAGE_EXTSYSMENU_MAX) ||
					  (wincmn->getnNowPage()==-1) ) )
				{

					/// 2005.10.13 [CB1104]Connecting画面からｼｽﾃﾑﾒﾆｭｰ画面に行って戻ると解除されない不具合対応
					/// V6.24以降条件変更したが条件が足りないので追加
					if( wincmn->getnNowPage()!=IDOL_PANEL_NO )
					{

						/* 起動画面無しで直ぐにシステムメニュー終了した場合の対策 2000.10.28 */
						if( wincmn->getnNowPage()==-1 )
						{
							wincmn->setnNowPage(pprgGlobal->getrunwindow()->getcrntpage());
						}

						/* 00/10/20
						/// 最後に発生したエラーで再度エラーダイアログを表示する必要があるか判断
						*/
						switch ( GetLastError() )
						{
						case PLACE_PROJECT_ERR 	:	//	プロジェクトファイルロード時
							//	プロジェクト読みだしエラー
							PNLFrameContinIDUlong(pprgGlobal, IDS_PROJECT_ERR, 0);
							lParam = wincmn->getnNowPage() ;		// システムメニューへ戻る
							break;
						case PLACE_PAGE_ERR     :	//	画面ファイルロード時
							//	プロジェクトロード時に画面ファイル読みだしエラー
							PNLFrameContinIDUlong(pprgGlobal, IDS_PAGE_LOADERR, 0);
							lParam = wincmn->getnNowPage() ;		// システムメニューへ戻る
							break;
						case PLACE_HOST_ERR     :	//	ホスト設定ファイルロード時
							/* ファイル読み出しエラーが発生している */
							PNLRetryConfirmOM(NULL,99);
							lParam = wincmn->getnNowPage() ;		// システムメニューへ戻る
							break;
						case PLACE_NSJ_ERR     :	//	NSJデータの不整合
							PNLFrameContinIDUlong(pprgGlobal, IDS_NSJ_ERROR, 0);
							lParam = wincmn->getnNowPage() ;		// システムメニューへ戻る
							break;
						default:
							/* 通常画面へ戻る */
							if( wincmn->getnNowPage() == SYS_MENU_OPELOG1 || wincmn->getnNowPage() == SYS_MENU_OPELOG2 ){/*2008.4.28 CB108*/
								lParam = lParamBackup;
							}else{
								lParam = wincmn->getnBackPage() ;  	// 呼び元ページ番号（システム設定用）
							}
							wincmn->setnNowPage(lParam);		// 呼び先ページ番号（システム設定用）
							pprgGlobal->setsystem(0);			// 通常画面表示状態
							break;
						}
						/* 00.12.16 add by Nakata 通常画面へ戻る場合は常に落とす */
						if (wincmn->getnSysStyle() & 0x80)
						{
		 					wincmn->setnSysStyle( wincmn->getnSysStyle() & ~(0x80) );	/* 終了後ｼｽﾃﾑﾒﾆｭｰへ行かないのでﾌﾗｸﾞOFF*/
						}

						/* APT20-364 ｴﾗｰによるｼｽﾃﾑﾒﾆｭｰ移行ﾌﾗｸﾞOFF 2002.02.25 T.Shimizu */
						wincmn->setnErrToSysMenu(0);
					}
				}
			}
		}
		else
		{
			/* システムメニュー内操作 */
			if ( PNLIsSystemMenu(pprgGlobal,lParam) > 0 )
			{
				wincmn->setnNowPage(lParam);		// 呼び先ページ番号（システム設定用）
			}
		}
		
		// 00/08/09 add by naka (S) : ｼｽﾃﾒﾒﾆｭｰから再度起動中画面表示される場合
		if ( lParam==IDOL_PANEL_NO && pprgGlobal->getpanelstatus() == SYS_RUN_FLAG )
		{
			pprgGlobal->setpanelstatus(IDOL_RUN_FLAG);
		}
	}

	/* 00/09/10 判定式修正
	/// システムメニュー表示中フラグを更新する (システムメニューの画面番号を入れる)
	/// 画面番号がシステムメニュー画面の場合は、システムメモリ監視を行わない
	/// (但し仮想キーは、通信を行う)
	*/
	TRACE3(("wCrntPage=%d,NewPage=%d,popup=%d\n",pprgGlobal->getrunwindow()->getcrntpage(),PNLIsPopupPage(pProj, (short)lParam) ));

	if( lParam>=IDOL_PANEL_NO && PNLIsPopupPage(pProj, (short)lParam)==0 )
	{
		/* ｼｽﾃﾑﾒﾆｭｰ画面時、稼動状況ＯＦＦ(現状ｼｽﾃﾑﾒﾆｭ時監視しないので書き込むことができない) */
		wincmn->setnSysMenuFlag(lParam);
	}
	else
	{
		/* 通常画面 仮想キー表示時、ベース画面 は、ｼｽﾃﾑﾒﾆｭｰ画面番号以下となる */
		/* システム画面内ではSB/SWがOFFになるよう条件変更 2000.09.29 */
		if ( ( !pprgGlobal->gettestmode() &&
			   pprgGlobal->getrunwindow()->getcrntpage()<IDOL_PANEL_NO ) ||
			 ( !pprgGlobal->gettestmode() && lParam<IDOL_PANEL_NO)   )
		{

			/* 2001.12.27 add by S.Nakata : 品質改善ｼｽﾃﾑﾒﾆｭｰ上にﾎﾟｯﾌﾟｱｯﾌﾟ画面が表示される
			   不具合防止策 */
			if ( (pprgGlobal->getrunwindow()->getcrntpage()==SYS_MENU_PAGE) &&
			     (PNLIsPopupPage(pProj, (short)lParam)>0) )
			{

				/* ｼｽﾃﾑﾒﾆｭｰからの戻りがﾎﾟｯﾌﾟｱｯﾌﾟ画面は、おかしい */
				TRACE3(("<<<<<<<<<<<<<<<<<<<<<<<SYSTEM MENU ERROR !!!"
						">>>>>>>>>>>>>>>>>>>>>>>>>>>>>\n"));
				return( -9999 );
			}

			wincmn->setnSysMenuFlag(0);
			/* 00/10/05 仕様変更により
			/// ベース画面からベース画面への移行時のみ通知する
			/// ＯＦＦするのは、通信側で行う
			*/
			if ( (PNLIsPopupPage(pProj, (short)lParam)==0) &&
			     (pprgGlobal->getrunwindow()->getcrntpage()<IDOL_PANEL_NO)   &&
			 	 (lParam<IDOL_PANEL_NO) )
			 {
				/* ポップアップ画面以外通知(ｽｸﾘｰﾝｾｰﾊﾞもﾎﾟｯﾌﾟｱｯﾌﾟ) */
			 	 /// 2006.11.16 NT互換ドライバ不具合対応 NT30/620モード時にはPNLSelectPage内にて画面ストローブをON。
				if( pprgGlobal->getntcompatible() != 1 )
				{
					PNLSetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_PAGECHANGE, 1, nPC);
				}
			}
			else
			{
				/// todo 3. ﾍﾞｰｽ画面以外なにもしない。
			}
		}
	}
	TRACE3(("nSysMenuFlag=%d,lParam=%d\n", wincmn->getnSysMenuFlag(), lParam));

	return (lParam);
}
// 00/08/08 add by naka (E)

/* ======================================================================== */
/**
* APTReStartの説明\n
* NS本体のリセット処理を実施する
*
* @param なし
*
* @return なし
*
* @see ForOmronTensoCheck()
*/
VOID APTReStart( VOID )
{
	// Ver4 リセット処理を関数化する 2003.01.06
	execute_reset();

	/// ラン強制終了
	exit(0);


}
/* ======================================================================== */
/**
* JudgeSBHostTypeの説明\n
*	ＮＳ専用部分の$SB割付ﾎｽﾄがｼﾘｱﾙ接続でかつｵﾑﾛﾝPLCかどうかの判断を行う\n
*	結果はpprgGlobalにON/OFFで保存する
*
* @param PPANEL_RUN_GLOBAL	pprgGlobal	I/O:ラン共通構造体
*
* @return void
*
* @see ForOmronSystemCheck()
*
* @note	2008.07.02 [NSV7003?]CPU占有率が高くなる現象解消のため、ｼﾘｱﾙ優先登録処理は基本動作設定があり、
								かつｵﾑﾛﾝPLC限定となるようにするためにSB割付ﾎｽﾄの判断を行う
*/
static void	JudgeSBHostType(
							PPANEL_RUN_GLOBAL pprgGlobal
							)
{
	/*ｼｽﾃﾑﾒﾓﾘ割付情報取得*/
	ADDRESS_NUM		addr_num = {0};			/*ｱﾄﾞﾚｽ構造体*/
	POMRON_DEVICE	pOmDev = NULL;			/*OMRONデバイス*/
	HOST_RUN		hostRunData = {0};		/*RUN用のホスト情報*/
	BOOL			bGetHostRunData = FALSE;
	/*ﾌﾟﾛｼﾞｪｸﾄﾃﾞｰﾀからｼｽﾃﾑﾒﾓﾘのｱﾄﾞﾚｽ情報取得*/
	/*PNLLDGetSysAddress()から処理流用　変更時はどちらも修正を実施すること*/
	cpy_ADDRESS_NUM(&addr_num, &pprgGlobal->getprojectdata()->cOemPara[160]);
	IPSSChgEndianAdr(&addr_num);
	/*ｱﾄﾞﾚｽ情報からﾎｽﾄ情報取得*/
	pOmDev = (POMRON_DEVICE)&addr_num.data.localdevDev;
	bGetHostRunData = PNLLDGetHostRunData(pOmDev->wHostID, &hostRunData);
	/*$SB割付ﾎｽﾄが、ｼﾘｱﾙかつｵﾑﾛﾝPLCか判断  --> ﾎｽﾄID 1:SerialA 2:SerialB*/
	if ((pOmDev->wHostID == 1 || pOmDev->wHostID == 2) && bGetHostRunData && ISOMRON(hostRunData.wTarget)) {
		pprgGlobal->setSBHostSerialOmron(1);
	}
	else {
		pprgGlobal->setSBHostSerialOmron(0);
	}
}

/* 00/10/05 Config.cppから移動 (S)----------------------------------------- */

	static  BOOL    fScreen=FALSE;
	static  BOOL    _fOnOffBright = FALSE;			/* バックライト点滅中でOFF状態	*/
	static	WORD	_wBrightMode = ZHW_CK_H_BRT;	/* 現在の輝度	*/
	static  BOOL    fBlightOffCtrl = FALSE;			/* NSV50:ﾊﾞｯｸﾗｲﾄ消灯制御 */
	static	WORD	_wVideoDisp = 0;				/* NSV51:ビデオ表示制御	*/

	static  WORD	_Prt_Bit[5] = {0,0,0,0,0};		///< Ver4:プリンタ用Bit情報保持領域
	static  short	nPrtMode = 0;					/// NSV6 画面印刷/画面ｷｬﾌﾟﾁｬﾓｰﾄﾞ
													///	0:無処理,1:画面印刷,2画面ｷｬﾌﾟﾁｬ

/* ======================================================================== */
/**
* ForOmronSystemCheckの説明\n
* ＮＳ専用部分の＄ＳＢ／＄ＳＷの監視を行う\n
* NSV40:[$SB25-29]プリンタ関連の処理追加\n
* NSV51:[$SB15]ビデオ表示／非表示制御追加（MsgBox表示中は処理しない）
* NSV60:$SB35によるﾃﾞｰﾀﾛｸﾞｸﾘｱ処理時にｸﾞﾙｰﾌﾟ番号を指定できるように変更
*
* @param short				nmode		I:処理モード(0:監視／1:初期化)
* @param PPANEL_RUN_GLOBAL	pprgGlobal	I/O:ラン共通構造体
* @param PPANEL_RUN_GLOBAL	wincmn		I/O:外部変数\n
*							(NS用共通構造体)
*
* @return short		 0 : 正常終了（SB/SW処理完了）
*					-1 : ラン共通構造体ポインタ異常、処理モードが不明、NS15で外部調光設定中
*					 1 : 転送状態（転送中画面表示必要）
*					 2 : 転送状態（転送完了画面表示必要）
*
* @see PNLCommTimerProc()
*
* @todo 1.	2003.11.21 NSV6:ON残り対策 SWによりﾎﾟｯﾌﾟｱｯﾌﾟを移動した場合、その画面に対して強制OFF通知要求発行する
* @todo 2.	2004.10.18 NSV6.03:$SB34機能追加
* @todo 3.	2006.06.21 [NSV6268]イビデン対応
* @todo 4.	2006.09.13 [NSV670]NT互換開発 \n
* @todo 5.	2006.04.10 [NSV623A]NT互換開発 \n
* @todo 6.	2007.04.14 [NSV700]機種によらずﾃﾞﾌｫﾙﾄをﾃﾝﾎﾟﾗﾘｰ入力とすることと$SW40でのｱﾗｰﾑｸﾘｱｵﾌﾟｼｮﾝ対応
* @todo 7.	2008.07.01 [NSV7003?]CPU占有率が高くなる現象解消のため、ｼﾘｱﾙ優先登録処理は基本動作設定があり、
*									かつｵﾑﾛﾝPLC限定となるようにする
* @todo 8.	2008.09.03 [NSV810] video_lib.l,PRTstart.l修正されたため、NS5でも印刷・キャプチャ可能とする
* @todo 9.	2008.09.06 [NSV810] ｼｽﾃﾑﾒﾆｭｰXGA化追加仕様 高輝度対応追加
* @todo 10.	2008.09.11 [NSV8002]$SW40にｱﾗｰﾑｸﾘｱｵﾌﾟｼｮﾝ=4追加
* @todo 11.	2008.09.11 [NSV810] ｼｽﾃﾑﾒﾆｭｰXGA化追加仕様 外部調光対応
* @todo 12.	2008.09.11 [NSV810] ｼｽﾃﾑﾒﾆｭｰXGA化追加仕様 ｼﾘｱﾙBﾎﾟｰﾄ切替ｽｲｯﾁ状態表示対応
*
* @note 2003.09.11 [NSV5]NS5の場合の$SB18の初期値を変更\n
*       2004-04-26 NSV6 BCD／BIN対応 \n
* 		2005.12.02 [NSV660] ログアウト監視用開始時刻の再設定を組み込む。
*/

// FramSyncManager_Glue
extern "C" void FramSync_OnSystemCheck(PPANEL_RUN_GLOBAL pprgGlobal);

int	ForOmronSystemCheck( short nmode,						/* ０：監視／１：初期化 	*/
						 PPANEL_RUN_GLOBAL pprgGlobal)		/* RUNｸﾞﾛｰﾊﾞﾙ領域のﾎﾟｲﾝﾀｰ 	*/
{
	static  BOOL	fTenso=FALSE;
	static TIMESTAMP tsLast;
	static TIMESTAMP tsLast2;
	static 	short nc1;	//,nc2;
	static	char	_cData[16];								/* 年月日曜日の前回セット値	*/

/// todo 4.	2006.09.13 [NSV670]NT互換標準化対応
	static BOOL bSB10Change = FALSE;
	static BOOL bSB12Change = FALSE;
	static BOOL bSB13Change = FALSE;
	static BOOL bSB14Change = FALSE;
	static BOOL bSB25Change = FALSE;
	static BOOL bSB32Change = FALSE;

	int 			nPC = 0;
	long 			lAdrCB=PANEL_SYSMEM_OM_OFFSET;
	struct tm 		*tbuf;
	struct timeval val;
	unsigned long 	ulCalc;
//	unsigned long 	ulCalc2;
	TIMESTAMP 		tsNow;
	WORD 			wValue, wValue2, wValue3, wValue4, wValue5, wValue6;	/* wValue5追加 2003.02.05 */
	SHORT			nFlg;
	ULONG			ulTop;
	BYTE			cH,cL;
	short			nSize, nPROT;
	char			pcBuf[128];
	char			cData[16];
	static BYTE		cCheckSB[47];
	static WORD		cCheckSW[37];
	int				i,j;
	PANEL_USER_DLL 	pudData;
	short			nGroup;
	int				nret;
	WORD			nWindowID, wNum;
	short			sRet, sNum;
//	static BOOL 	buzzeron=FALSE;

// [NSV3 Porting]
	//WIN_STATUS 		winstat;
	xw::Rect winstat;
	int				X,Y;

	int				nRet;
	LPRSTFLGS		PrtFlags;		// Ver4:プリンタ用構造体
	LPRSTATUS		PrtStatus;		// Ver4:プリンタ稼動状況
	time_t			tBacklight;		// NSV5:ﾊﾞｯｸﾗｲﾄ消灯時間算出用

	BOOL			bMove = FALSE;
	P_VIDEO_CAPT	pVideoInfo; 	// NSV51:ビデオ情報
	short			nGrpChk;		// NSV60:ﾃﾞｰﾀﾛｸﾞのｸﾞﾙｰﾌﾟNo取得用

//	WORD			wSB49;			// $SB49の現在値
//	WORD			wSB50;			// $SB50の現在値
//	error_code		nCFState;		// NSV60:CF状態
//	error_code		nCFRet;			// NSV60:CF関数の戻り値
	short			nBatFlg;		// NSV60:ﾊﾞｯﾃﾘｰLOW
	WORD			wSW40;			// [NSV700]$SW40の現在値


	if( !pprgGlobal ) return(-1);

	pudData.setprgGlobal(pprgGlobal);
	
	switch (nmode) {
	/****************************************************************************/
	/* 監視モード 																*/
	/****************************************************************************/
	case 0:
		/*  転送画面表示中か確認 */
		ASSERT(0);
		VLA_EvntRead(SMEM_OM_TR, 0, 1, &nFlg);
		if( nFlg && fTenso==FALSE) {
			fTenso=TRUE;

			/* バックライトが消えていたらONする	00.10.19 s.nakamura	*/
			if (_fOnOffBright == FALSE) {
				LCD_DISPLAYENABLE(_wBrightMode);		// todo 9. 高輝度対応用関数Call
				_fOnOffBright = TRUE;
			}

			return(1);			/* 転送中画面表示 */
		} else if( !nFlg && fTenso ) {
			fTenso=FALSE;
			return(2);			/* 転送完了画面表示 */
		}
		
		/* タイム取得 */
		(void)_os_getime( &tsNow.time, &tsNow.tick );
		ASSERT(0);
		ulCalc = PNLTimeMinus(&tsNow ,&tsLast);		// ulCalc は msecで返される
		ASSERT(0);
//		ulCalc2 = PNLTimeMinus(&tsNow ,&tsLast2);		// ulCalc は msecで返される

		// [New Feature] FRAM Periodic Sync Check
		FramSync_OnSystemCheck(pprgGlobal);

		/* ------------------------------------------------------ */
		/* NSV6:バッテリー電圧低下($SB4) 2004.05.13               */
		/* ------------------------------------------------------ */
		wValue = PNLGetCB( pprgGlobal, lAdrCB + PANEL_SYSCB_BATTERYLOW, nPC );
//=====================================================================
// [NSV3 Porting] reading battery status from FRAM instead of getBatFLG()
//======================================================================
#ifndef _LINUX
		nBatFlg = getBatFLG();	///0:ﾊﾞｯﾃﾘｰ正常,1:ﾊﾞｯﾃﾘｰ低下
#else
		readFram(BATLOWFLG,2,(uint8_t*)&nBatFlg);
#endif
		///ﾊﾞｯﾃﾘｰ状態とSB4の値が異なる場合のみ通知
		if( nBatFlg != wValue ){
			PNLSetCB( pprgGlobal, lAdrCB + PANEL_SYSCB_BATTERYLOW, nBatFlg, nPC );
		}

		/* ------------------------------------------------------ */
		/* バックライト制御($SB9の処理、$SB10:ONの場合点滅)       */
		/* ------------------------------------------------------ */
		if ((wincmn->getnSysMenuFlag() == 0) && (wincmn->getnNowMsgBox() == 0)) {
										/* システムメニュー中ではない場合点滅(2000.10.12 s.nakamura)	*/
										/* 転送中もこのフラグがたつ		*/
										/* エラーダイアログ中ではない場合点滅(2000.10.19 s.nakamura)	*/
										/* エラーダイアログからダイアログ中ではない場合点滅に変更(2000.10.24 s.nakamura)	*/
			if (fScreen == FALSE) {
				/* 2000.10.11 s.nakamura スクリーンセーバ中でない場合に点滅	*/
				/* バックライトを点滅させる($SB10:ONの場合点滅) */
				wValue = PNLGetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_LIGHTMODE, nPC);

/// todo 4.	2006.09.13 [NSV670]NT互換標準化対応 バックライト初期化処理
				if( pprgGlobal->getntcompatible( ) > 0 ){
					if( bSB10Change == FALSE && wValue == 1 ){
						bSB10Change = TRUE;
					}
				}
/// todo 4.	2006.09.13 [NSV670]NT互換標準化対応 NT互換なしかつ$SB10=ON、または、NT互換ありかつ$SB10=OFFで点滅
				if( ( pprgGlobal->getntcompatible() == 0 && wValue ) ||
					( pprgGlobal->getntcompatible( ) > 0 && wValue == 0 && bSB10Change ) ){

					if ( ulCalc >= 1000 ) {
						if ( nc1&0x01 ) { nFlg=_wBrightMode;_fOnOffBright = TRUE;}
						else       	 { nFlg=ZHW_CK_OFF_BRT;_fOnOffBright = FALSE;}
						LCD_DISPLAYENABLE( nFlg );		// todo 9. 高輝度対応
						nc1++;
						/* 現在の時間取得 */
						(void)_os_getime( &tsLast.time, &tsLast.tick );

						/* バックライトビットの制御 2000.10.23 s.nakamura */
						if (_fOnOffBright == TRUE) {
							/* バックライト状況は、ON */
							PNLSetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_LIGHTINF, 0, nPC);
						}
						else {
							/* バックライト状況は、OFF */
							PNLSetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_LIGHTINF, 1, nPC);
						}
					}
				}
				else {
					/* バックライトが消えていたらONする
						(点滅でOFF時に点滅解除した場合にバックライトがOFFのままとなる
						件の対策)	2000.10.11 s.nakamura	*/
					if (_fOnOffBright == FALSE) {
						LCD_DISPLAYENABLE(_wBrightMode);	///todo 9. 高輝度対応
						_fOnOffBright = TRUE;
						/// バックライトビットの制御 2000.10.23
						PNLSetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_LIGHTINF, 0, nPC);
					}
				}

				/* NSV5:$SB9によるバックライト消灯制御 */
				if( PNLGetNsdVersion(pprgGlobal) >= 0x0500 ){
					wValue = PNLGetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_LIGHTOFF, nPC);
					if( wValue ){
						/* $SB9をﾎﾞﾀﾝでONした場合にﾀｯﾁOFFｲﾍﾞﾝﾄで開始時間が更新される件の対策 */
						if( wValue==fBlightOffCtrl ){
							tBacklight = time(NULL);
							tBacklight -= wincmn->getStartTime();
							if( tBacklight < (wincmn->getlScreenSavrTime()-LIGHTOFF_DELAY) ){
								fBlightOffCtrl = 0;
							}
						}
						/* $SB9がOFF→ONした場合ｽｸﾘｰﾝｾｰﾊﾞ開始時間を変更する(約3秒後に開始) */
						if( wValue!=fBlightOffCtrl ){
							tBacklight = time(NULL);
							tBacklight -= ( wincmn->getlScreenSavrTime() - LIGHTOFF_DELAY );
							wincmn->setStartTime( tBacklight );
							fBlightOffCtrl = (BOOL)wValue;
						}
					}
				}

			}
		}
		else {		/* システムメニュー中	*/
			/* バックライトが消えていたらONする	*/
			if (_fOnOffBright == FALSE) {
				LCD_DISPLAYENABLE(_wBrightMode);	///todo 9. 高輝度対応
				_fOnOffBright = TRUE;
				/* バックライトビットの制御 2000.10.23 s.nakamura */
				PNLSetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_LIGHTINF, 0, nPC);
			}
		}

		if (fScreen == FALSE) {		/* 2000.10.11 s.nakamura スクリーンセーバ中でない場合に輝度調整	*/
		/* ------------------------------------------------------ */
		/* 輝度調整 */
		/* ------------------------------------------------------ */
			/*todo 11. 2008.09.11 [NSV810]外部調光対応*/
			SetBackLight(pprgGlobal, cCheckSB, cCheckSW);
		}
		/* 2000.10.9 s.nakamura バックライト消灯機能はカット	*/
		/*todo 11. 2008.09.11 [NSV810]外部調光対応*/
		if (true == ConfirmExternalSetting(pprgGlobal)) {
			return(-1);
		}

		/*todo 12. 2008.09.11 [NSV810]ｼﾘｱﾙBﾎﾟｰﾄ切替ｽｲｯﾁ状態表示対応*/
		/* -----------------------------------------------------*/
		/* ｼﾘｱﾙBﾎﾟｰﾄ切替ｽｲｯﾁ状態表示							*/
		/* -----------------------------------------------------*/
		CheckSerialBPortSwitchStatus(pprgGlobal);

		/* ------------------------------------------------------ */
		/* ブザー制御				wincmn->nBuzzer OFF=0 ON=1 ERROR ON=2	*/
		/* ------------------------------------------------------ */
		if (( wincmn->getnBuzzer() == 2 ) && ( wincmn->getnNowErrorBeep() == 0)) {
				/* 00.10.10 エラービープ中にSWによるビープが走らないよう制御	*/
			/* ブザー */
			wValue = PNLGetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_BUZZER1, nPC);
			wValue2 = PNLGetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_BUZZER2, nPC);
			wValue3 = PNLGetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_BUZZER3, nPC);

/// todo 4.	2006.09.13 [NSV670]NT互換標準化対応
			if( pprgGlobal->getntcompatible( ) > 0 ){
				if( bSB12Change == FALSE ){
					if(wValue == 0){
						bSB12Change = TRUE;
					}else{
						wValue = 0;
					}
				}
				if( bSB13Change == FALSE ){
					if( wValue2 == 0 ){
						bSB13Change = TRUE;
					}else{
						wValue2 = 0;
					}
				}
				if( bSB14Change == FALSE ){
					if( wValue3 == 0 ){
						bSB14Change = TRUE;
					}else{
						wValue3 = 0;
					}
				}
			}

/* ブザー用ライブラリに対応した処理に変更 2001.05.20 T.Shimizu */
			if ( ( wValue  != wincmn->getwSB_12() ) ||
				 ( wValue2 != wincmn->getwSB_13() ) ||
				 ( wValue3 != wincmn->getwSB_14() ) ){
				if( wValue ){			/* ブザー連続音 */
					buz_ON();
				} else if ( wValue2 ){	/* ブザー短音 */
					buz_SHORT();
				} else if ( wValue3 ){	/* ブザー長音 */
					buz_LONG();
				} else {				/* ブザー音停止 */
					buz_OFF();
				}

				/* 変更されたSB内容を保存 */
				wincmn->setwSB_12(wValue);
				wincmn->setwSB_13(wValue2);
				wincmn->setwSB_14(wValue3);
			}
		}
		
		/*todo 7. 2008.07.01 [NSV7003?]基本動作設定がない場合、NTリンク優先登録の処理をさせない件に対応*/
		if (getNSBBasic() && pprgGlobal->getSBHostSerialOmron()) {
		/* ------------------------------------------------------ */
		/* ポートＡ NTリンク優先登録(1:N) */
		/* ------------------------------------------------------ */
		wValue = PNLGetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_NTLKA, nPC);
		if( wValue ){
			/// APT04-138不具合対応:現状NTLINKの性能上優先登録してしまうとSAPからのFINSｺﾏﾝﾄﾞ
			/// が通信ｴﾗｰを起こしてしまうため優先登録できないようにしておく
			/// 但し起動時初回の優先登録解除は実施
		} else {
			/// APT04-138不具合対応:Connecting画面からｼｽﾃﾑﾒﾆｭｰ画面に切替え時にｺﾏﾝﾄﾞ発行しない
			if ((wincmn->getnSysMenuFlag() == 0) && (wincmn->getnNowMsgBox() == 0)) {
				/* 00/11/21 毎回処理しないようにする */
				if( cCheckSB[PANEL_SYSCB_NTLKA] != 1 ) {
					/// PORT-A 処理優先登録解除を行う
					/* 2001.06.21 ro_fr0を使用する必要があるため、17番追加 */
					GetIniData( CmuIni[17], pcBuf );
					// 00/08/06 mod by Naka (S) : NTLink 1:Nのみとする
					GetCsvDat( pcBuf, cData, 3, 0 );
					if ( cData[2] == 'N' && cCheckSB[PANEL_SYSCB_NTLKA]!=1 ) {
						GetCsvDat( pcBuf, cData, 5, 0 );
						nPROT = ( cData[1] == 'S' ) ? 1 : 0;
						nSize= Fs_PlcRelease( pcBuf, nPROT );
						ASSERT(0);
							/*todo 7. ｴﾗｰﾁｪｯｸははずす*/
							IPSSFsPlcEntrySend((void *)&pudData, 1, pcBuf, nSize);
						}
						/*todo 7. ｴﾗｰﾁｪｯｸははずす*/
						cCheckSB[PANEL_SYSCB_NTLKA] = 1;
				}
			} else {
				cCheckSB[PANEL_SYSCB_NTLKA] = 1;
			}
		}
		/* ------------------------------------------------------ */
		/* ポートＢ NTリンク優先登録(1:N) */
		/* ------------------------------------------------------ */
		wValue = PNLGetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_NTLKB, nPC);
		if( wValue ){
			/// APT04-138不具合対応:現状NTLINKの性能上優先登録してしまうとSAPからのFINSｺﾏﾝﾄﾞ
			/// が通信ｴﾗｰを起こしてしまうため優先登録できないようにしておく
			/// 但し起動時初回の優先登録解除は実施
		} else {
			/// APT04-138不具合対応:Connecting画面からｼｽﾃﾑﾒﾆｭｰ画面に切替え時にｺﾏﾝﾄﾞ発行しない
			if ((wincmn->getnSysMenuFlag() == 0) && (wincmn->getnNowMsgBox() == 0)) {
				/* 00/11/21 毎回処理しないようにする */
				if( cCheckSB[PANEL_SYSCB_NTLKB] != 1 ) {
					/// PORT-B 処理優先登録解除を行う
					/* 2001.06.21 ro_fr0を使用する必要があるため、18番追加 */
					GetIniData( CmuIni[18], pcBuf );
					// 00/08/06 mod by Naka (S) : NTLink 1:Nのみとする
					GetCsvDat( pcBuf, cData, 3, 0 );
					if ( cData[2] == 'N' && cCheckSB[PANEL_SYSCB_NTLKB]!=1) {
						GetCsvDat( pcBuf, cData, 5, 0 );
						nPROT = ( cData[1] == 'S' ) ? 1 : 0;
						nSize= Fs_PlcRelease( pcBuf, nPROT );
						ASSERT(0);
							/*todo 7. ｴﾗｰﾁｪｯｸははずす*/
							IPSSFsPlcEntrySend((void *)&pudData, 2, pcBuf, nSize);
						}
						/*todo 7. ｴﾗｰﾁｪｯｸははずす*/
						cCheckSB[PANEL_SYSCB_NTLKB] = 1;
					}
			} else {
				cCheckSB[PANEL_SYSCB_NTLKB] = 1;
			}
		}
		}
		/* ------------------------------------------------------ */
		/* アラーム履歴初期化 */
		/* ------------------------------------------------------ */
		/* 2000.10.12 s.nakamura PNLGetAndResetCBをGetとsetの2つに分けて終了を通知	*/
		wValue = PNLGetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_ALARM_INIT, nPC);

/// todo 4.	2006.09.13 [NSV670]NT互換標準化対応
		if( pprgGlobal->getntcompatible( ) > 0 ){
			if( !bSB32Change ){
				if( wValue == 0 ){
					bSB32Change = TRUE;
				}else{
					wValue = 0;
				}
			}
		}

		if( wValue ){
			/// todo 6. [NSV700] $SW40ｱﾗｰﾑｸﾘｱｵﾌﾟｼｮﾝに対応する
			if( PNLGetNsdVersion(pprgGlobal) < 0x700 ){
				wSW40 = 0;					/// Ver7以下は、AllClear
			} else {
				/* 2000.10.12 s.nakamura PNLGetAndResetCBをGetとsetの2つに分けて終了を通知	*/
				wSW40 = PNLGetCWWord(pprgGlobal, lAdrCB + PANEL_SYSCW_ALARM_OP, nPC);
			}
			/// todo 10.	2008.09.11 [NSV8002]$SW40にｱﾗｰﾑｸﾘｱｵﾌﾟｼｮﾝ=4追加
			/// $SW40の値に従い、ｱﾗｰﾑｸﾘｱ処理をかえる
			switch (wSW40) {
			case ALARM_ALL_CLEAR:		// ｱﾗｰﾑ/ｲﾍﾞﾝﾄﾃﾞｰﾀで全てｸﾘｱ
				/* 00/10/05 関数で処理するように変更 */
				IPSSClearLog( (void *)&pudData, 0 );
				IPSSClearLog( (void *)&pudData, 1 );	/* 00.10.19 shimizu */
				IPSSClearLog( (void *)&pudData, 2 );
				IPSSClearLog( (void *)&pudData, 3 );	/* 00.10.19 shimizu */
				break;
			case ALARM_CLEAR_OP1:		// ｱﾗｰﾑ/ｲﾍﾞﾝﾄ解除ﾃﾞｰﾀで確認済みﾃﾞｰﾀｸﾘｱ
				IPSSClearLog( (void *)&pudData, 8 );
				break;
			case ALARM_CLEAR_OP2:		// ｱﾗｰﾑ/ｲﾍﾞﾝﾄ解除ﾃﾞｰﾀをｸﾘｱ
				IPSSClearLog( (void *)&pudData, 7 );
				break;
			case ALARM_CLEAR_OP3:		// ｱﾗｰﾑ/ｲﾍﾞﾝﾄ確認済みﾃﾞｰﾀｸﾘｱ
				IPSSClearLog( (void *)&pudData, 6 );
				break;
			case ALARM_CLEAR_OP4:		//todo 7. ｱﾗｰﾑ/ｲﾍﾞﾝﾄ確認済みﾃﾞｰﾀｸﾘｱ+発生回数=1
				IPSSClearLog( (void *)&pudData, 9 );
				break;
			default:
				break;
			}
			PNLSetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_ALARM_INIT, 0, nPC);
		}

		/* ------------------------------------------------------ */
		/* データログ初期化 */
		/* ------------------------------------------------------ */
		/* 2000.10.12 s.nakamura PNLGetAndResetCBをGetとsetの2つに分けて終了を通知	*/
		wValue = PNLGetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_INIT_DATALOG, nPC);
		if( wValue ){
			/* 2000.10.13 s.nakamura データログ初期化:コード不完全につき、システムメニューの処理と同等に変更	*/
			nGrpChk = 0;
			/* NSV6:ｸﾞﾙｰﾌﾟ指定の初期化を可能とする */
			if( PNLGetNsdVersion(pprgGlobal) >= 0x600 ){
				nGrpChk = (short)PNLGetCWWord(pprgGlobal, lAdrCB + PANEL_SYSCW_LOG_GROUP, nPC);

// 2004-04-27	$SWのBCD／バイナリ対応
				short sRet = PNLCnvSWBcdBin(pprgGlobal, TYPE_DATALOG, CNVTYPE_BCD2BIN, &nGrpChk);
				if(sRet == 0){
					nGrpChk = 0;

				}else if( (nGrpChk > 0) && (nGrpChk <= DLOG_GROUP_MAX) ){
					nGroup = nGrpChk - 1;
					nret = IPSSAccessTrendData( (void *)&pudData, 1, nGroup );
				}else{
					nGrpChk = 0;
				}
			}
			for( nGroup=0 ; nGrpChk==0 && nGroup<DLOG_GROUP_MAX ; nGroup++ ){
				nret = IPSSAccessTrendData( (void *)&pudData, 1, nGroup );
			}
			PNLSetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_INIT_DATALOG, 0, nPC);
		}

		/* ------------------------------------------------------ */
		/* 操作ログ初期化 */
		/* ------------------------------------------------------ */
		/* 2000.10.12 s.nakamura PNLGetAndResetCBをGetとsetの2つに分けて終了を通知	*/
		wValue = PNLGetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_INIT_OPELOG, nPC);
		if( wValue ){
			/* 00/10/05 関数で処理するように変更 */
			IPSSClearLog( (void *)&pudData, 4 );
			PNLSetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_INIT_OPELOG, 0, nPC);
		}

		/* エラーログ初期化 */
		/* 2000.10.12 s.nakamura PNLGetAndResetCBをGetとsetの2つに分けて終了を通知	*/
		wValue = PNLGetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_INIT_ERRLOG, nPC);
		if( wValue ){
			/* 00/10/05 関数で処理するように変更 */
			IPSSClearLog( (void *)&pudData, 5 );
			PNLSetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_INIT_ERRLOG, 0, nPC);
		}

		/* ------------------------------------------------------ */
		/* 現在日時($SW14-17) */
		/* ------------------------------------------------------ */
// 2004-04-27	$SWのBCD／バイナリ対応
//==================================================
//[NSV3 Porting] to get time and change endinaness
//==================================================
		if(pprgGlobal->getbcdbinflag(TYPE_DATE) == 0){
			// BCD(従来処理)
			gettimeofday( &val, NULL );
			struct tm *	gmt;
			tbuf = localtime( &(val.tv_sec) );
			cH = bin_to_bcd( (tbuf->tm_year >= 100) ?
					tbuf->tm_year-100 :  tbuf->tm_year);
			cL = bin_to_bcd(tbuf->tm_mon +1);
			cData[4] = cH;
			cData[5] = cL;

			cH = bin_to_bcd(tbuf->tm_mday);
			cL = bin_to_bcd(tbuf->tm_hour);
			cData[2] = cH;
			cData[3] = cL;

			cH = bin_to_bcd(tbuf->tm_min);
			cL = bin_to_bcd(tbuf->tm_sec);
			cData[0] = cH;
			cData[1] = cL;

			/* 曜日は、Loバイトに入れる(00/08/09 確認) */
			cL = bin_to_bcd(tbuf->tm_wday);
			cH = 0x00;
			cData[6] = cH;
			cData[7] = cL;
		}else{
			// バイナリ(新形式)
			gettimeofday( &val, NULL );
			struct tm *	gmt;
			tbuf = localtime( &(val.tv_sec) );
#ifdef _LINUX
			cData[4] = (tbuf->tm_year >= 100) ?
					tbuf->tm_year-100 :  tbuf->tm_year;
			cData[5] = tbuf->tm_mon + 1;

			cData[2] = tbuf->tm_mday;
			cData[3] = tbuf->tm_hour;

			cData[0] = tbuf->tm_min;
			cData[1] = tbuf->tm_sec;

			/* 曜日は、Loバイトに入れる */
			cData[7] = tbuf->tm_wday;
			cData[6] = 0x00;
#else
			cData[5] = (tbuf->tm_year >= 100) ?
					tbuf->tm_year-100 :  tbuf->tm_year;
			cData[4] = tbuf->tm_mon + 1;

			cData[3] = tbuf->tm_mday;
			cData[2] = tbuf->tm_hour;
			cData[1] = tbuf->tm_min;
			cData[0] = tbuf->tm_sec;
			cData[6] = tbuf->tm_wday;
			cData[7] = 0x00;
#endif
		}

		/* 年月日曜日に変化があれば書き込み 2000.10.17 s.nakamura */
		if ((cData[4] != _cData[4]) || (cData[5] != _cData[5])) {
			_cData[4] = cData[4];
			_cData[5] = cData[5];
			memcpy(&wNum, &(_cData[4]), sizeof(WORD));
//==================================================================
// [NSV3 Porting] swap required for date and time endianess issue
//==================================================================
#ifdef _LINUX
			wNum = SWAPWORD(wNum);
#endif
			PNLSetCWWord(pprgGlobal, PANEL_SYSCW_DATETIMEY + PANEL_SYSMEM_OM_OFFSET, wNum, nPC);
		}

		if ((cData[2] != _cData[2]) || (cData[3] != _cData[3])) {
			_cData[2] = cData[2];
			_cData[3] = cData[3];
			memcpy(&wNum, &(_cData[2]), sizeof(WORD));
			// [NSV3 Porting] swap required for date and time endianess issue
#ifdef _LINUX
			wNum = SWAPWORD(wNum);
#endif
			PNLSetCWWord(pprgGlobal, PANEL_SYSCW_DATETIMED + PANEL_SYSMEM_OM_OFFSET, wNum, nPC);
		}

		if ((cData[0] != _cData[0]) || (cData[1] != _cData[1])) {
			_cData[0] = cData[0];
			_cData[1] = cData[1];
			memcpy(&wNum, &(_cData[0]), sizeof(WORD));
// [NSV3 Porting] swap required for date and time endianess issue
#ifdef _LINUX
			wNum = SWAPWORD(wNum);
#endif
			PNLSetCWWord(pprgGlobal, PANEL_SYSCW_DATETIMEM + PANEL_SYSMEM_OM_OFFSET, wNum, nPC);
		}

		if ((cData[6] != _cData[6]) || (cData[7] != _cData[7])) {
			_cData[6] = cData[6];
			_cData[7] = cData[7];
			memcpy(&wNum, &(_cData[6]), sizeof(WORD));
// [NSV3 Porting] swap required for date and time endianess issue
#ifdef _LINUX
			wNum = SWAPWORD(wNum);
#endif
			PNLSetCWWord(pprgGlobal, PANEL_SYSCW_DATETIMEW + PANEL_SYSMEM_OM_OFFSET, wNum, nPC);
		}

		/* ------------------------------------------------------ */
		/* STN液晶の場合はコントラスト調整  2001.03.14 T.Shimizu  */
		/* ------------------------------------------------------ */
		if ( pprgGlobal->getlcdtype() == 1 ){
			wValue  = PNLGetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_CONTRAST_P10, nPC);
			wValue2 = PNLGetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_CONTRAST_P1,  nPC);
			wValue3 = PNLGetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_CONTRAST_M1,  nPC);
			wValue4 = PNLGetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_CONTRAST_M10, nPC);
			/* コントラスト調整実行 */
#ifndef _WINDOWS
			if( wValue ){				/* +10段階 */
				setContrast( 10, 0 );
			}
			else if( wValue2 ) {		/* +1 段階 */
				setContrast( 1, 0 );
			}
			else if( wValue3 ) {		/* -1 段階 */
				setContrast( 1, 1 );
			}
			else if( wValue4 ) {		/* -10段階 */
				setContrast( 10, 1 );
			}
#endif //!_WINDOWS
			/* コントラスト調整用$SBクリア */
			if ( wValue || wValue2 || wValue3 || wValue4 ){
				PNLSetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_CONTRAST_P10, 0, nPC);
				PNLSetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_CONTRAST_P1,  0, nPC);
				PNLSetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_CONTRAST_M1,  0, nPC);
				PNLSetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_CONTRAST_M10, 0, nPC);
			}
		}

		/* ------------------------------------------------------ */
		/* NSV51:ビデオ表示制御($SB15) 2003.12.04                 */
		/* 変化してﾒｯｾｰｼﾞﾎﾞｯｸｽが開いて無ければ処理する            */
		/* Ver5.10以降のみ有効とする                              */
		/* ------------------------------------------------------ */
		if( PNLGetNsdVersion(pprgGlobal) >= 0x0510 ){
			wValue = PNLGetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_VIDEO_DISP, nPC);
			if( wValue != _wVideoDisp && !CheckSystemDialog(CHK_MSGBOX_DISP) ){
				_wVideoDisp = wValue;
				pVideoInfo = (P_VIDEO_CAPT)wincmn->getVideoInfo();
				if ( pVideoInfo ){
					if( pVideoInfo->display == 1 ){
						video_through( (int)_wVideoDisp );
					}else if( wValue==1 ){
						/* ビデオ表示中で無い場合は0に書き戻す */
						PNLSetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_VIDEO_DISP, 0, nPC);
					}
				}
			}
		}

		/* ------------------------------------------------------ */
		/* ビデオキャプチャ($SB24) 2002.10.02                     */
		/* ------------------------------------------------------ */
//==============================================================
// [NSV3 Porting] <making behaviour of $SB24 as reserved bit
//==============================================================
#if 0
		wValue = PNLGetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_VIDEO_CAPTURE, nPC);
		/* ビデオキャプチャ実行する場合 */
		if( (wincmn->getnSysCaptureSet()==VDO_CAPSTOP   ) ||
			(wincmn->getnSysCaptureSet()==VDO_CAPUPDATE ) ){
			/* キャプチャ未実行状態 */
			if( wincmn->getnSysCaptureStat()==VDO_CAPNONE ){
				if( wValue ){
					/* ビデオキャプチャ実行 */
					TCHAR	szFileLT[64];
					TCHAR	szFileLB[64];
					TCHAR	szFileRT[64];
					TCHAR	szFileRB[64];
					/* 保存するファイル名を作成する */
					nret = PNLGetCaptureFile( pprgGlobal, szFileLT, szFileLB, szFileRT, szFileRB );
					if( nret == 1 ){
						IPSSVideoCaption( &pudData, 0, 0,
										  wincmn->getnSysCaptureSet(),
										  szFileLT, szFileLB, szFileRT, szFileRB );
						/* 成功時はビデオキャプチャ実行中に変更する */
						if ( wincmn->getnVideoCapture() == 1 ){
							wincmn->setnSysCaptureStat(VDO_CAPDOING);
						}
						/* キャプチャしなかった場合は$SB24をOFF、$SB47をON */
						else {
							PNLSetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_VIDEO_CAPTURE, 0, nPC);
							PNLSetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_LOG_ERR_OM,    1, nPC);
						}
					} else {
						/* 画面番号不正、pprgGLobalが無いなどの場合は$SB24をOFFする */
						/* 基本的にここにくることは無いはず                         */
						PNLSetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_VIDEO_CAPTURE, 0, nPC);
					}
				}
			}
			/* キャプチャ終了した */
			else if( wincmn->getnSysCaptureStat() == VDO_CAPEND ){
				/* 状態を未実行に変更する */
				wincmn->setnSysCaptureStat(VDO_CAPNONE);
				/* $SB24をOFFする */
				PNLSetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_VIDEO_CAPTURE, 0, nPC);
			}
		}
		/* ビデオキャプチャ実行しない場合は$SB24がONならOFFする */
		else {
			if( wValue ){
				PNLSetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_VIDEO_CAPTURE, 0, nPC);
			}
		}
#endif/*_LINUX*/
		/* ------------------------------------------------------ */
		/* Ver4:プリンタ/画面キャプチャ制御($SB25-29) 2003.01.06                 */
		/* ------------------------------------------------------ */
		if( pprgGlobal->getrunwindow() && pprgGlobal->getrunwindow()->getgsGlobal() ){
			/* 画面印刷開始 */
			wValue  = PNLGetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_PRT_START, nPC);

/// todo 4.	2006.09.13 [NSV670]NT互換標準化対応
			if( pprgGlobal->getntcompatible( ) > 0 ){
				if( bSB25Change == FALSE ){
					if( wValue == 0 ){
						bSB25Change = TRUE;
					}else{
						wValue = 0;
					}
				}
			}

			if(wValue && (wValue!=_Prt_Bit[0])){
				PrtFlags.start_HardCopy = LPR_START_UP;
				/* $SW11=1:画面ｷｬﾌﾟﾁｬ else 画面印刷  */
				wValue6 = PNLGetCWWord( pprgGlobal, lAdrCB + PANEL_SYSCW_PRINTMODE, nPC );
				if( wValue6 == 1 ){
					nPrtMode = 2;
					PrtFlags.sw_Copy2File = LPR_SW_FILE;
					/* NSV6:バージョンによって保存先を変更する */
					if( PNLGetNsdVersion( pprgGlobal ) < 0x600 ){
						PrtFlags.sw_FileSavePath = LPR_SW_LOG;		/* [/at0/log] */
					}else{
						PrtFlags.sw_FileSavePath = LPR_SW_CAPTURE;	/* [/at0/log/capture] */
					}
				}else{
					nPrtMode = 1;
					PrtFlags.sw_Copy2File = LPR_SW_PRINTER;
				}
			}else{
				PrtFlags.start_HardCopy = LPR_START_DOWN;
				PrtFlags.sw_Copy2File = LPR_SW_PRINTER;
			}
			_Prt_Bit[0] = wValue;
			/* 画面印刷停止 */
			wValue2 = PNLGetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_PRT_STOP,  nPC);
			if(wValue2 && (wValue2!=_Prt_Bit[1]))	{ PrtFlags.stop_HardCopy = LPR_START_UP;}
			else									{ PrtFlags.stop_HardCopy = LPR_START_DOWN;}
			_Prt_Bit[1] = wValue2;
			/* ﾌﾟﾘﾝﾀﾃｽﾄﾊﾟﾀｰﾝ印刷 */
			wValue3 = PNLGetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_PRT_TEST,  nPC);
			if(wValue3 && (wValue3!=_Prt_Bit[2]))	{ PrtFlags.start_TestPrint = LPR_START_UP;}
			else									{ PrtFlags.start_TestPrint = LPR_START_DOWN;}
			_Prt_Bit[2] = wValue3;
			/* ﾌﾟﾘﾝﾀﾍｯﾄﾞｸﾘｰﾆﾝｸﾞ */
			wValue4 = PNLGetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_PRT_CLEAN, nPC);
			if(wValue4 && (wValue4!=_Prt_Bit[3]))	{ PrtFlags.start_HeadClean = LPR_START_UP;}
			else									{ PrtFlags.start_HeadClean = LPR_START_DOWN;}
			_Prt_Bit[3] = wValue4;
			/* ﾌﾟﾘﾝﾀｽﾃｰﾀｽ取得開始 */
			wValue5 = PNLGetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_PRT_STATREAD, nPC);
			if(wValue5 && (wValue5!=_Prt_Bit[4]))	{ PrtFlags.start_StatRead = LPR_START_UP;}
			else									{ PrtFlags.start_StatRead = LPR_START_DOWN;}
			_Prt_Bit[4] = wValue5;

#ifdef DPRN
if( PrtFlags.start_HardCopy || PrtFlags.stop_HardCopy || PrtFlags.start_TestPrint || PrtFlags.start_HeadClean || PrtFlags.start_StatRead){
//if( pprgGlobal->pprwGlobal->agsGSGlobal ){
//	printf( "gfxdev=%08X\n", pprgGlobal->pprwGlobal->agsGSGlobal->gfxdev );
//}
printf( "Flg=%d,%d,%d,%d,%d,  Param=%X,%X,%X,%X,%X,%X\n", _Prt_Bit[0],_Prt_Bit[1],_Prt_Bit[2],_Prt_Bit[3],_Prt_Bit[4],
PrtFlags.start_HardCopy,PrtFlags.stop_HardCopy,PrtFlags.start_TestPrint,PrtFlags.start_HeadClean,PrtFlags.start_StatRead,PrtFlags.sw_Copy2File );
}
#endif

			/* 立ち上がり状態を印刷ﾀｽｸに渡してから印刷状態を取得する */
			if( wincmn->getcResolution() == 'Q' ){
				// [NSV6]2004.07.03(No6290) NS5は画面ｷｬﾌﾟﾁｬできないことにしておく
				if( PrtFlags.start_HardCopy == LPR_START_UP ) {
					PNLSetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_PRT_ERROR, (WORD)1, nPC);
					PrtFlags.start_HardCopy = 0;
				}
				nRet=-1;
			} else {
#ifdef _LINUX
				nRet = startLPR_TSK(PrtFlags,pprgGlobal->getrunwindow()->getgsGlobal()->gfxdev);
#endif //_LINUX
			}
			if( nRet == LPRTSK_START_SUCCESS ){
				checkLPR_BSY( &PrtStatus );
				wValue  = PNLGetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_PRT_STAT,  nPC);
				wValue2 = PNLGetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_PRT_ERROR, nPC);
				/* 毎回通知処理を行わないように現在値と比較し異なる場合のみ通知する */
				if( wValue != (WORD)PrtStatus.busy_PrintOut ){
					PNLSetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_PRT_STAT,  (WORD)PrtStatus.busy_PrintOut,  nPC);
					///NSV6 画面印刷/画面ｷｬﾌﾟﾁｬが完了したら,ﾓｰﾄﾞ(nPrtMode)を無処理にする
					///		画面ｷｬﾌﾟﾁｬの完了の場合は,ﾒﾓﾘｶｰﾄﾞの残容量を計算する.
					if( !PrtStatus.busy_PrintOut ){
						if( nPrtMode == 2 ){ PNLCheckCFRemain( pprgGlobal ); }
						nPrtMode = 0;
					}
				}
				if( wValue2 != (WORD)PrtStatus.error_Printer ){
					PNLSetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_PRT_ERROR, (WORD)PrtStatus.error_Printer, nPC);
				}
			}
		}

		/* ------------------------------------------------------ */
		/* Ver6:メモリカード制御($SB49-50) 2004.04.20             */
		/*	$SB49 - メモリカード電源OFF実行						  */
		/*	$SB50 - メモリカード取外し可能ステータス			  */
		/* ------------------------------------------------------ */
		IPSSCFPullOut( ( void* )&pudData, 0 );
#ifndef NB_V1//暫定対応//TODO(NB_V1):SDカード対応する
#ifdef _LINUX
		IPSSUSBPullOut( ( void* )&pudData, 0 );		//NSv3 porting: for USB detection
#endif
#endif /* NB_V1(暫定対応) */

//====================================================
// [NSV3 Porting] checked mouse connection 
//====================================================
#ifdef _LINUX
		IPSSMouseDetection();
#endif/*_LINUX*/		
//====================================================
// [NSV3 Porting] check if keyboard is connected
//====================================================
#ifdef _LINUX
		IPSSIsKeyboard();
#endif /*_LINUX*/
		/* ------------------------------------------------------ */
		/* todo 2.[NSV6.03]:$HB/$HW初期化($SB34) 2004.10.18		  */
		/*	$SB34 - $HB/$HW初期化実行						  	  */
		/* ------------------------------------------------------ */
		if( PNLGetNsdVersion( pprgGlobal ) >= 0x620 ){		// Ver6.1以降動作する
			wValue  = PNLGetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_HBHW_INIT,  nPC);
			if( wValue ) {
				PNLPTMemClear(  pprgGlobal, SMEM_OM_HB );	// $HB初期化
				PNLPTMemClear(  pprgGlobal, SMEM_OM_HW );	// $HW初期化
				PNLSetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_HBHW_INIT, 0, nPC);
			}
		}

		/* ------------------------------------------------------ */
		// 座標通知
		/* ------------------------------------------------------ */
		for(i=PANEL_SYSCW_POPPAGE0;i<=PANEL_SYSCW_POPPAGE2;i++){
// 2004-04-27	$SWのBCD／バイナリ対応
			wNum = PNLGetCWWord(pprgGlobal, i, nPC);
			sNum = wNum;
			sRet = PNLCnvSWBcdBin(pprgGlobal, TYPE_POPUP, CNVTYPE_BCD2BIN, &sNum);
			switch (sRet) {
			case 0:		/* BCDモードでBCDとして異常な値(AAAA等)		*/
				nWindowID = 0;
					/* timer.cppのサイクル監視で処理されるので、このケースを通るケースはない */
				break;
			case 1: 	/* BCDモードでBCDとして正しい		*/
			default:
				nWindowID = (WORD)sNum;
				break;
			}
			if ((nWindowID >= pprgGlobal->getprojectdata()->wMaxPage) || (nWindowID == 0)) {
				continue;
			}

			/// todo 1. NSV6:後でOFF通知する必要がある部品表示中は、SWによる移動は行わない。
			if( wincmn->getuiEventChkTbl(0) == (TOUCH_ON_EVENT_SET|TOUCH_ON_EVENT_POST)) {
				continue;
			}

			j = i-PANEL_SYSCW_POPPAGE0+1;
			/* 00/09/13
			/// システムメニュー画面は、監視しない
			*/
			if( pprgGlobal->getrunwindow()->getcrntpage()<IDOL_PANEL_NO ) {
				/* 00/09/19 条件追加
				/// ポップアップ画面がシステムメニュー画面でないか確認
				*/
				if(pprgGlobal->getchildrunwindow(j) && pprgGlobal->getchildrunwindow(j)->getcrntpage()<IDOL_PANEL_NO){
					// 座標通知
					bMove = FALSE;
					if (j==1){
// 2004-04-27	$SWのBCD／バイナリ対応
						wNum = PNLGetCWWord(pprgGlobal, PANEL_SYSMEM_OM_OFFSET + PANEL_SYSCW_POPPAGE0_X, nPC);
						sNum = wNum;
						sRet = PNLCnvSWBcdBin(pprgGlobal, TYPE_POPUP, CNVTYPE_BCD2BIN, &sNum);
						switch (sRet) {
						case 0:		/* BCDモードでBCDとして異常な値(AAAA等)		*/
							/* 元の値へ書き戻し	*/
							wNum = cCheckSW[PANEL_SYSCW_POPPAGE0_X];
							PNLCnvSWBcdBin(pprgGlobal, TYPE_POPUP, CNVTYPE_BIN2BCD, &wNum);
							PNLSetCWWord(pprgGlobal, PANEL_SYSMEM_OM_OFFSET + PANEL_SYSCW_POPPAGE0_X, wNum, nPC);
							X = cCheckSW[PANEL_SYSCW_POPPAGE0_X];
							break;
						case 1: 	/* BCDモードでBCDとして正しい		*/
						default:
							X = (WORD)sNum;
						}
						wNum = PNLGetCWWord(pprgGlobal, PANEL_SYSMEM_OM_OFFSET + PANEL_SYSCW_POPPAGE0_Y, nPC);
						sNum = wNum;
						sRet = PNLCnvSWBcdBin(pprgGlobal, TYPE_POPUP, CNVTYPE_BCD2BIN, &sNum);
						switch (sRet) {
						case 0:		/* BCDモードでBCDとして異常な値(AAAA等)		*/
							/* 元の値へ書き戻し	*/
							wNum = cCheckSW[PANEL_SYSCW_POPPAGE0_Y];
							PNLCnvSWBcdBin(pprgGlobal, TYPE_POPUP, CNVTYPE_BIN2BCD, &wNum);
							PNLSetCWWord(pprgGlobal, PANEL_SYSMEM_OM_OFFSET + PANEL_SYSCW_POPPAGE0_Y, wNum, nPC);
							Y = cCheckSW[PANEL_SYSCW_POPPAGE0_Y];
							break;
						case 1: 	/* BCDモードでBCDとして正しい		*/
						default:
							Y = (WORD)sNum;
						}
						if( cCheckSW[PANEL_SYSCW_POPPAGE0_X] != X ||
						    cCheckSW[PANEL_SYSCW_POPPAGE0_Y] != Y ) {
							/* 2004.08.17 移動直前に画面番号が0かチェックする(0なのでBIN/BCD無関係) */
							wNum = PNLGetCWWord(pprgGlobal, PANEL_SYSMEM_OM_OFFSET+PANEL_SYSCW_POPPAGE0_OM, nPC);
							if( wNum == 0 ){ continue; }

							SetWindowPos(pprgGlobal->getchildrunwindow(j)->getwnd(),0,(short)X,(short)Y,0,0,SWP_NOSIZE | SWP_NOZORDER);
							bMove = TRUE;
																			/* kimura(shortへキャスト)	*/
							/* 00/11/27 このﾎﾟｯﾌﾟｱｯﾌﾟ画面の上にﾎﾟｯﾌﾟｱｯﾌﾟ画面がある時は、再描画 */
#ifdef _OS9000
							win_get_win_status(&winstat, pprgGlobal->getchildrunwindow(j)->getwnd()->win);
							if(winstat1.sib_front_of) {
															InvalidateRect(pprgGlobal->getchildrunwindow(j)->getwnd(), NULL, TRUE);
														}
#endif //_OS9000
//@@@@
				/*[NSV3 Porting]:
				 	 	 	 bug Planio #106 :this is the replacement for above code of win_get_win_status()*/
							pprgGlobal->getchildrunwindow(j)->getwnd()->win.GetRect(winstat);
//printf("winstat child_front=%d,child_back=%d,sib_front_of=%d,sib_back_of=%d\n",winstat.child_front,winstat.child_back,winstat.sib_front_of,winstat.sib_back_of);


/* PLCからの通知が画面範囲外かチェックする場合（S) */
{
							if ( X >= 0 ) {
								if( (X+winstat.width) > GetSystemMetrics(SM_CXSCREEN) ) {
									X = (GFX_POS)(GetSystemMetrics(SM_CXSCREEN)-winstat.width);
									if (X < 0 ) X = 0;
// 2004-04-27	$SWのBCD／バイナリ対応
									wNum = X;
									PNLCnvSWBcdBin(pprgGlobal, TYPE_POPUP, CNVTYPE_BIN2BCD, &wNum);
									PNLSetCWWord(pprgGlobal, PANEL_SYSMEM_OM_OFFSET + PANEL_SYSCW_POPPAGE0_X, wNum, nPC);
								}
							} else {
								X = 0;
// 2004-04-27	$SWのBCD／バイナリ対応
								wNum = X;
								PNLCnvSWBcdBin(pprgGlobal, TYPE_POPUP, CNVTYPE_BIN2BCD, &wNum);
								PNLSetCWWord(pprgGlobal, PANEL_SYSMEM_OM_OFFSET + PANEL_SYSCW_POPPAGE0_X, wNum, nPC);
							}
							if ( Y >= 0 ) {
								if( (Y+winstat.height) > GetSystemMetrics(SM_CYSCREEN) ) {
									Y = (GFX_POS)(GetSystemMetrics(SM_CYSCREEN)-winstat.height);
									if (Y < 0 ) Y = 0;
// 2004-04-27	$SWのBCD／バイナリ対応
									wNum = Y;
									PNLCnvSWBcdBin(pprgGlobal, TYPE_POPUP, CNVTYPE_BIN2BCD, &wNum);
									PNLSetCWWord(pprgGlobal, PANEL_SYSMEM_OM_OFFSET + PANEL_SYSCW_POPPAGE0_Y, wNum, nPC);
								}
							} else {
								Y = 0;
// 2004-04-27	$SWのBCD／バイナリ対応
								wNum = Y;
								PNLCnvSWBcdBin(pprgGlobal, TYPE_POPUP, CNVTYPE_BIN2BCD, &wNum);
								PNLSetCWWord(pprgGlobal, PANEL_SYSMEM_OM_OFFSET + PANEL_SYSCW_POPPAGE0_Y, wNum, nPC);
							}
}
/* PLCからの通知が画面範囲外かチェックする場合（E) */
						    cCheckSW[PANEL_SYSCW_POPPAGE0_X] = X;
						    cCheckSW[PANEL_SYSCW_POPPAGE0_Y] = Y;

#ifdef _LINUX
							/* スクリーンセーバー解除 2000.10.24 */
							if ( wincmn->getfScreenSaver() == 2 ) {
								wincmn->setfScreenSaver(1);
								time(wincmn->getpStartTime());
							}
#endif /*OS9000*/
							/// [NSV660] ﾛｸﾞｱｳﾄ監視用開始時刻再ｾｯﾄ
							pprgGlobal->SettsLogoutLastTime();
PASSWORD_TRACE("SettsLogoutLastTime %s:%d\n",__FILE__,__LINE__);

						}
					} else
					if(j==2){
// 2004-04-27	$SWのBCD／バイナリ対応
						wNum = PNLGetCWWord(pprgGlobal, PANEL_SYSMEM_OM_OFFSET + PANEL_SYSCW_POPPAGE1_X, nPC);
						sNum = wNum;
						sRet = PNLCnvSWBcdBin(pprgGlobal, TYPE_POPUP, CNVTYPE_BCD2BIN, &sNum);
						switch (sRet) {
						case 0:		/* BCDモードでBCDとして異常な値(AAAA等)		*/
							/* 元の値へ書き戻し	*/
							wNum = cCheckSW[PANEL_SYSCW_POPPAGE1_X];
							PNLCnvSWBcdBin(pprgGlobal, TYPE_POPUP, CNVTYPE_BIN2BCD, &wNum);
							PNLSetCWWord(pprgGlobal, PANEL_SYSMEM_OM_OFFSET + PANEL_SYSCW_POPPAGE1_X, wNum, nPC);
							X = cCheckSW[PANEL_SYSCW_POPPAGE1_X];
							break;
						case 1: 	/* BCDモードでBCDとして正しい		*/
						default:
							X = (WORD)sNum;
						}
						wNum = PNLGetCWWord(pprgGlobal, PANEL_SYSMEM_OM_OFFSET + PANEL_SYSCW_POPPAGE1_Y, nPC);
						sNum = wNum;
						sRet = PNLCnvSWBcdBin(pprgGlobal, TYPE_POPUP, CNVTYPE_BCD2BIN, &sNum);
						switch (sRet) {
						case 0:		/* BCDモードでBCDとして異常な値(AAAA等)		*/
							/* 元の値へ書き戻し	*/
							wNum = cCheckSW[PANEL_SYSCW_POPPAGE1_Y];
							PNLCnvSWBcdBin(pprgGlobal, TYPE_POPUP, CNVTYPE_BIN2BCD, &wNum);
							PNLSetCWWord(pprgGlobal, PANEL_SYSMEM_OM_OFFSET + PANEL_SYSCW_POPPAGE1_Y, wNum, nPC);
							Y = cCheckSW[PANEL_SYSCW_POPPAGE1_Y];
							break;
						case 1: 	/* BCDモードでBCDとして正しい		*/
						default:
							Y = (WORD)sNum;
						}
						if( cCheckSW[PANEL_SYSCW_POPPAGE1_X] != X ||
						    cCheckSW[PANEL_SYSCW_POPPAGE1_Y] != Y ) {
							/* 2004.08.17 移動直前に画面番号が0かチェックする(0なのでBIN/BCD無関係) */
							wNum = PNLGetCWWord(pprgGlobal, PANEL_SYSMEM_OM_OFFSET+PANEL_SYSCW_POPPAGE1_OM, nPC);
							if( wNum == 0 ){ continue; }

							SetWindowPos(pprgGlobal->getchildrunwindow(j)->getwnd(),0,(short)X,(short)Y,0,0,SWP_NOSIZE | SWP_NOZORDER);
							bMove = TRUE;
																			/* kimura(shortへキャスト)	*/
#ifdef _OS9000  ////_OS9000  VS2005ビルド環境構築のため
							/* 00/11/27 このﾎﾟｯﾌﾟｱｯﾌﾟ画面の上にﾎﾟｯﾌﾟｱｯﾌﾟ画面がある時は、再描画 */
							win_get_win_status(&winstat, pprgGlobal->getchildrunwindow(j)->getwnd()->win);
							if(winstat.sib_front_of) {
								InvalidateRect(pprgGlobal->getchildrunwindow(j)->getwnd(), NULL, TRUE);
							}
#endif //_OS9000  VS2005ビルド環境構築のため

							//[NSV3 Porting]:
							pprgGlobal->getchildrunwindow(j)->getwnd()->win.GetRect(winstat);
/* PLCからの通知が画面範囲外かチェックする場合（S) */
{
							if ( X >= 0 ) {
								if( (X+winstat.width) > GetSystemMetrics(SM_CXSCREEN) ) {
									X = (GFX_POS)(GetSystemMetrics(SM_CXSCREEN)-winstat.width);
									if (X < 0 ) X = 0;
// 2004-04-27	$SWのBCD／バイナリ対応
									wNum = X;
									PNLCnvSWBcdBin(pprgGlobal, TYPE_POPUP, CNVTYPE_BIN2BCD, &wNum);
									PNLSetCWWord(pprgGlobal, PANEL_SYSMEM_OM_OFFSET + PANEL_SYSCW_POPPAGE1_X, wNum, nPC);
								}
							} else {
								X = 0;
// 2004-04-27	$SWのBCD／バイナリ対応
								wNum = X;
								PNLCnvSWBcdBin(pprgGlobal, TYPE_POPUP, CNVTYPE_BIN2BCD, &wNum);
								PNLSetCWWord(pprgGlobal, PANEL_SYSMEM_OM_OFFSET + PANEL_SYSCW_POPPAGE1_X, wNum, nPC);
							}
							if ( Y >= 0 ) {
								if( (Y+winstat.height) > GetSystemMetrics(SM_CYSCREEN) ) {
									Y = (GFX_POS)(GetSystemMetrics(SM_CYSCREEN)-winstat.height);
									if (Y < 0 ) Y = 0;
// 2004-04-27	$SWのBCD／バイナリ対応
									wNum = Y;
									PNLCnvSWBcdBin(pprgGlobal, TYPE_POPUP, CNVTYPE_BIN2BCD, &wNum);
									PNLSetCWWord(pprgGlobal, PANEL_SYSMEM_OM_OFFSET + PANEL_SYSCW_POPPAGE1_Y, wNum, nPC);
								}
							} else {
								Y = 0;
// 2004-04-27	$SWのBCD／バイナリ対応
								wNum = Y;
								PNLCnvSWBcdBin(pprgGlobal, TYPE_POPUP, CNVTYPE_BIN2BCD, &wNum);
								PNLSetCWWord(pprgGlobal, PANEL_SYSMEM_OM_OFFSET + PANEL_SYSCW_POPPAGE1_Y, wNum, nPC);
							}
}
/* PLCからの通知が画面範囲外かチェックする場合（E) */
						    cCheckSW[PANEL_SYSCW_POPPAGE1_X] = X;
						    cCheckSW[PANEL_SYSCW_POPPAGE1_Y] = Y;

#ifdef _LINUX
							/* スクリーンセーバー解除 2000.10.24 */
							if ( wincmn->getfScreenSaver() == 2 ) {
								wincmn->setfScreenSaver(1);
								time(wincmn->getpStartTime());
							}
#endif /*OS9000*/
							/// [NSV660] ﾛｸﾞｱｳﾄ監視用開始時刻再ｾｯﾄ
							pprgGlobal->SettsLogoutLastTime();
PASSWORD_TRACE("SettsLogoutLastTime %s:%d\n",__FILE__,__LINE__);

						}
					} else
					if(j==3) {
// 2004-04-27	$SWのBCD／バイナリ対応
						wNum = PNLGetCWWord(pprgGlobal, PANEL_SYSMEM_OM_OFFSET + PANEL_SYSCW_POPPAGE2_X, nPC);
						sNum = wNum;
						sRet = PNLCnvSWBcdBin(pprgGlobal, TYPE_POPUP, CNVTYPE_BCD2BIN, &sNum);
						switch (sRet) {
						case 0:		/* BCDモードでBCDとして異常な値(AAAA等)		*/
							/* 元の値へ書き戻し	*/
							wNum = cCheckSW[PANEL_SYSCW_POPPAGE2_X];
							PNLCnvSWBcdBin(pprgGlobal, TYPE_POPUP, CNVTYPE_BIN2BCD, &wNum);
							PNLSetCWWord(pprgGlobal, PANEL_SYSMEM_OM_OFFSET + PANEL_SYSCW_POPPAGE2_X, wNum, nPC);
							X = cCheckSW[PANEL_SYSCW_POPPAGE2_X];
							break;
						case 1: 	/* BCDモードでBCDとして正しい		*/
						default:
							X = (WORD)sNum;
						}
						wNum = PNLGetCWWord(pprgGlobal, PANEL_SYSMEM_OM_OFFSET + PANEL_SYSCW_POPPAGE2_Y, nPC);
						sNum = wNum;
						sRet = PNLCnvSWBcdBin(pprgGlobal, TYPE_POPUP, CNVTYPE_BCD2BIN, &sNum);
						switch (sRet) {
						case 0:		/* BCDモードでBCDとして異常な値(AAAA等)		*/
							/* 元の値へ書き戻し	*/
							wNum = cCheckSW[PANEL_SYSCW_POPPAGE2_Y];
							PNLCnvSWBcdBin(pprgGlobal, TYPE_POPUP, CNVTYPE_BIN2BCD, &wNum);
							PNLSetCWWord(pprgGlobal, PANEL_SYSMEM_OM_OFFSET + PANEL_SYSCW_POPPAGE2_Y, wNum, nPC);
							Y = cCheckSW[PANEL_SYSCW_POPPAGE2_Y];
							break;
						case 1: 	/* BCDモードでBCDとして正しい		*/
						default:
							Y = (WORD)sNum;
						}
						if( cCheckSW[PANEL_SYSCW_POPPAGE2_X] != X ||
						    cCheckSW[PANEL_SYSCW_POPPAGE2_Y] != Y ) {
							/* 2004.08.17 移動直前に画面番号が0かチェックする(0なのでBIN/BCD無関係) */
							wNum = PNLGetCWWord(pprgGlobal, PANEL_SYSMEM_OM_OFFSET+PANEL_SYSCW_POPPAGE2_OM, nPC);
							if( wNum == 0 ){ continue; }

							SetWindowPos(pprgGlobal->getchildrunwindow(j)->getwnd(),0,(short)X,(short)Y,0,0,SWP_NOSIZE | SWP_NOZORDER);
							bMove = TRUE;
																			/* kimura(shortへキャスト)	*/
#ifdef _OS9000  ////_OS9000  VS2005ビルド環境構築のため
							/* 00/11/27 このﾎﾟｯﾌﾟｱｯﾌﾟ画面の上にﾎﾟｯﾌﾟｱｯﾌﾟ画面がある時は、再描画 */
							win_get_win_status(&winstat, pprgGlobal->getchildrunwindow(j)->getwnd()->win);
							if(winstat.sib_front_of) {
								InvalidateRect(pprgGlobal->getchildrunwindow(j)->getwnd(), NULL, TRUE);
							}
#endif //_OS9000  VS2005ビルド環境構築のため

/* PLCからの通知が画面範囲外かチェックする場合（S) */
						//[NSV3 Porting]:
							pprgGlobal->getchildrunwindow(j)->getwnd()->win.GetRect(winstat);
{
							if ( X >= 0 ) {
								if( (X+winstat.width) > GetSystemMetrics(SM_CXSCREEN) ) {
									X = (GFX_POS)(GetSystemMetrics(SM_CXSCREEN)-winstat.width);
									if (X < 0 ) X = 0;
// 2004-04-27	$SWのBCD／バイナリ対応
									wNum = X;
									PNLCnvSWBcdBin(pprgGlobal, TYPE_POPUP, CNVTYPE_BIN2BCD, &wNum);
									PNLSetCWWord(pprgGlobal, PANEL_SYSMEM_OM_OFFSET + PANEL_SYSCW_POPPAGE2_X, wNum, nPC);
								}
							} else {
								X = 0;
// 2004-04-27	$SWのBCD／バイナリ対応
								wNum = X;
								PNLCnvSWBcdBin(pprgGlobal, TYPE_POPUP, CNVTYPE_BIN2BCD, &wNum);
								PNLSetCWWord(pprgGlobal, PANEL_SYSMEM_OM_OFFSET + PANEL_SYSCW_POPPAGE2_X, wNum, nPC);
							}
							if ( Y >= 0 ) {
								if( (Y+winstat.height) > GetSystemMetrics(SM_CYSCREEN) ) {
									Y = (GFX_POS)(GetSystemMetrics(SM_CYSCREEN)-winstat.height);
									if (Y < 0 ) Y = 0;
// 2004-04-27	$SWのBCD／バイナリ対応
									wNum = Y;
									PNLCnvSWBcdBin(pprgGlobal, TYPE_POPUP, CNVTYPE_BIN2BCD, &wNum);
									PNLSetCWWord(pprgGlobal, PANEL_SYSMEM_OM_OFFSET + PANEL_SYSCW_POPPAGE2_Y, wNum, nPC);
								}
							} else {
								Y = 0;
// 2004-04-27	$SWのBCD／バイナリ対応
								wNum = Y;
								PNLCnvSWBcdBin(pprgGlobal, TYPE_POPUP, CNVTYPE_BIN2BCD, &wNum);
								PNLSetCWWord(pprgGlobal, PANEL_SYSMEM_OM_OFFSET + PANEL_SYSCW_POPPAGE2_Y, wNum, nPC);
							}
}
/* PLCからの通知が画面範囲外かチェックする場合（E) */
						    cCheckSW[PANEL_SYSCW_POPPAGE2_X] = X;
						    cCheckSW[PANEL_SYSCW_POPPAGE2_Y] = Y;

#ifdef _LINUX
							/* スクリーンセーバー解除 2000.10.24 */
							if ( wincmn->getfScreenSaver() == 2 ) {
								wincmn->setfScreenSaver(1);
								time(wincmn->getpStartTime());
							}
#endif /*OS9000*/
							/// [NSV660] ﾛｸﾞｱｳﾄ監視用開始時刻再ｾｯﾄ
							pprgGlobal->SettsLogoutLastTime();
PASSWORD_TRACE("SettsLogoutLastTime %s:%d\n",__FILE__,__LINE__);

						}
					}


					// todo 1. NSV6:ON残り対策:SWで移動した場合、その画面の部品に対して強制OFF通知する
					if ( bMove ) {
						PNLEventClearCheck(pprgGlobal->getchildrunwindow(j)->getwnd(),
													pprgGlobal, pprgGlobal->getchildrunwindow(j),2);
						bMove = FALSE;
					}

				}
			}
		}

		/* -2001.08.01----------------------------------------
		/// 通常テンキー表示時 $SB18=ON → nNewNumInput=1
		/// テンポラリーテンキー表示時 $SB18=OFF : nNewNumInput=1
		------------------------------------------------------ 	*/
		wValue = PNLGetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_TMPKEY, nPC);
		if( cCheckSB[PANEL_SYSCB_TMPKEY] != wValue  ) {
			cCheckSB[PANEL_SYSCB_TMPKEY] = wValue;
			/* 2001.12.21 mod by S.Nakata : ﾃﾞﾌｫﾙﾄを通常仮想ｷｰにする*/
			if( wValue ) pprgGlobal->setnumnewinput(1);
			else 		 pprgGlobal->setnumnewinput(0);
		}
		break;
	/****************************************************************************/
	/* 起動時設定 																*/
	/****************************************************************************/
	case 1:

		/* 稼動状況 $SB1(ON)*/

// 2006.06.21	todo 3.
// $SB/$SWを初期化しないときは、初期値を入れない
		if(pprgGlobal->getsbswinit() != 1){

			/* バックライト状況 $SB11(ON)*/
			PNLSetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_LIGHTINF, 0, nPC);

			// [NSV841] LEDバックライト対応
			// System.iniのBrightnessキーの値を取得
			ulTop = GetSystemInitValue( 200 );
			//====================================================================
			//  [NSV3 Porting] : 200 brightness level
			//====================================================================
#ifdef _LINUX	//NSv3 porting: changes to read 200 level brightness
			if ( (1 <= ulTop) && (ulTop <= 199) && wincmn->getBacklightType() ){
				hw_ck_backlight_bright200( ulTop );
				// システムメモリをホストから取得できない場合用
				set_kept_user_bright( 2, ulTop );
				// $SW12に設定値を格納
				WORD	wNum = ulTop;
				if ( 0 == pprgGlobal->getbcdbinflag(TYPE_PT) ){
					// ユーザ設定の$SW12格納形式がBCDなら、BIN→BCD変換
					IPSSPNLConvBin2BcdShortForSW(wNum, &wNum);
				}
				PNLSetCWWord(pprgGlobal, PANEL_SYSMEM_OM_OFFSET + PANEL_SYSCW_LIGHT32, wNum, nPC);
				// $SB6/$SB67/$SB68は全てオフにする
				PNLSetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_LIGHT1, 0, nPC);
				PNLSetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_LIGHT2, 0, nPC);
				PNLSetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_LIGHT3, 0, nPC);

			}
			else{
				ulTop = GetSystemInitValue( 47 );
#endif
				if ( (1 <= ulTop) && (ulTop <= 32) && wincmn->getBacklightType() ){
					// 32段階のバックライト輝度設定が有効
					// 32段階のバックライト輝度調整
					hw_ck_backlight_bright32( ulTop );
					// システムメモリをホストから取得できない場合用
					set_kept_user_bright( 1, ulTop );
					// $SW12に設定値を格納
					WORD	wNum = ulTop;
					if ( 0 == pprgGlobal->getbcdbinflag(TYPE_PT) ){
						// ユーザ設定の$SW12格納形式がBCDなら、BIN→BCD変換
						IPSSPNLConvBin2BcdShortForSW(wNum, &wNum);
					}
					PNLSetCWWord(pprgGlobal, PANEL_SYSMEM_OM_OFFSET + PANEL_SYSCW_LIGHT32, wNum, nPC);
					// $SB6/$SB7/$SB8は全てオフにする
					PNLSetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_LIGHT1, 0, nPC);
					PNLSetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_LIGHT2, 0, nPC);
					PNLSetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_LIGHT3, 0, nPC);
				}else{
					// 32段階のバックライト輝度設定が無効
					/* 輝度調整 $SB6,7,8 */
					ASSERT(0);
					ulTop = (BOOL)GetSystemInitValue( 2 );
					switch(ulTop){
					case 0:				// 高輝度
                    default:
                        _wBrightMode = ZHW_CK_H_BRT;
                        PNLSetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_LIGHT1, 1, nPC);
                        break;
                    case 1:				// 中輝度
                    	_wBrightMode = ZHW_CK_M_BRT;
                    	PNLSetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_LIGHT2, 1, nPC);
                    	break;
                    case 2:				// 低輝度
                    	_wBrightMode = ZHW_CK_L_BRT;
                    	PNLSetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_LIGHT3, 1, nPC);
                    	break;
                    	/*todo 11. 2008.09.11 [NSV810]外部調光対応*/
                    case 3:				/*外部調光*/
                    	if (true == IsXGAResolution()) {
                    		_wBrightMode = ZHW_CK_M2_BRT;
                    		PNLSetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_LIGHT1, 1, nPC);
                    		PNLSetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_LIGHT2, 1, nPC);
                    		PNLSetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_LIGHT3, 1, nPC);
                    	}
                    	else {
                    		_wBrightMode = ZHW_CK_H_BRT;
                    		PNLSetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_LIGHT1, 1, nPC);
                    	}
                    	break;
					}
					TRACE3(("輝度調整 INI Value=%d, Set=%d\n", ulTop, _wBrightMode));
					hw_ck_backlight_bright_3( _wBrightMode );

					// [NSV841]
					// システムメモリをホストから取得できない場合用
					set_kept_user_bright( 0, _wBrightMode );
				}
				/* バックライトモード $SB10:(ON)*/
				/* 2000.10.10 s.nakamura ONのとき点滅に変更する	*/
				PNLSetCB(pprgGlobal, lAdrCB +  PANEL_SYSCB_LIGHTMODE, 0, nPC);
#if 0
			}else{
				// $SB/$SWの初期値設定は変更しないが、輝度の反映のみ実行
				if ( (1 <= ulTop) && (ulTop <= 32) && wincmn->getBacklightType() ){
					// 32段階のバックライト輝度設定が有効
					// 32段階のバックライト輝度調整
					hw_ck_backlight_bright32( ulTop );
				}
#endif
			}
		}

		/* 現在日時($SW14-17)を初期セット 2000.10.17 s.nakamura */
// 2004-04-27	$SWのBCD／バイナリ対応
//[NSV3 Porting] to get time and change endinaness
		if(pprgGlobal->getbcdbinflag(TYPE_DATE) == 0){
			// BCD(従来処理)
			gettimeofday( &val, NULL );
			struct tm *	gmt;
			tbuf = localtime( &(val.tv_sec) );
			cH = bin_to_bcd( (tbuf->tm_year >= 100) ?
					tbuf->tm_year-100 :  tbuf->tm_year);
			cL = bin_to_bcd(tbuf->tm_mon +1);
			_cData[4] = cL;
			_cData[5] = cH;
			memcpy(&wNum, &(_cData[4]), sizeof(WORD));
			PNLSetCWWord(pprgGlobal, PANEL_SYSCW_DATETIMEY + PANEL_SYSMEM_OM_OFFSET, wNum, nPC);

			cH = bin_to_bcd(tbuf->tm_mday);
			cL = bin_to_bcd(tbuf->tm_hour);
			_cData[2] = cL;
			_cData[3] = cH;
			memcpy(&wNum, &(_cData[2]), sizeof(WORD));
			PNLSetCWWord(pprgGlobal, PANEL_SYSCW_DATETIMED + PANEL_SYSMEM_OM_OFFSET, wNum, nPC);

			cH = bin_to_bcd(tbuf->tm_min);
			cL = bin_to_bcd(tbuf->tm_sec);
			_cData[0] = cL;
			_cData[1] = cH;
			memcpy(&wNum, &(_cData[0]), sizeof(WORD));
			PNLSetCWWord(pprgGlobal, PANEL_SYSCW_DATETIMEM + PANEL_SYSMEM_OM_OFFSET, wNum, nPC);

			/* 曜日は、Loバイトに入れる(00/08/09 確認) */
			cL = bin_to_bcd(tbuf->tm_wday);
			cH = 0x00;
			_cData[6] = cL;
			_cData[7] = cH;
			memcpy(&wNum, &(_cData[6]), sizeof(WORD));
			PNLSetCWWord(pprgGlobal, PANEL_SYSCW_DATETIMEW + PANEL_SYSMEM_OM_OFFSET, wNum, nPC);
		} else {
			// バイナリ(新形式)	todo 2004.09.17 DB6395不具合修正
			gettimeofday( &val, NULL );
			struct tm *	gmt;
			tbuf = localtime( &(val.tv_sec) );
			_cData[5] = (tbuf->tm_year >= 100) ?
					tbuf->tm_year-100 :  tbuf->tm_year;
			_cData[4] = tbuf->tm_mon + 1;
			memcpy(&wNum, &(_cData[4]), sizeof(WORD));
			PNLSetCWWord(pprgGlobal, PANEL_SYSCW_DATETIMEY + PANEL_SYSMEM_OM_OFFSET, wNum, nPC);

			_cData[3] = tbuf->tm_mday;
			_cData[2] = tbuf->tm_hour;
			memcpy(&wNum, &(_cData[2]), sizeof(WORD));
			PNLSetCWWord(pprgGlobal, PANEL_SYSCW_DATETIMED + PANEL_SYSMEM_OM_OFFSET, wNum, nPC);

			_cData[1] = tbuf->tm_min;
			_cData[0] = tbuf->tm_sec;
			memcpy(&wNum, &(_cData[0]), sizeof(WORD));
			PNLSetCWWord(pprgGlobal, PANEL_SYSCW_DATETIMEM + PANEL_SYSMEM_OM_OFFSET, wNum, nPC);

			/* 曜日は、Loバイトに入れる(00/08/09 確認) */
			_cData[6] = tbuf->tm_wday;
			_cData[7] = 0x00;
			memcpy(&wNum, &(_cData[6]), sizeof(WORD));
			PNLSetCWWord(pprgGlobal, PANEL_SYSCW_DATETIMEW + PANEL_SYSMEM_OM_OFFSET, wNum, nPC);
		}

		/* 現在の時間取得 */
		(void)_os_getime( &tsLast.time, &tsLast.tick );
		(void)_os_getime( &tsLast2.time, &tsLast2.tick );
		nc1=0;
//		nc2=0;
		memset ( &cCheckSB[0], 0x00, 47 );
		memset ( &cCheckSW[0], 0x00, 37 );

// 2006.06.21	todo 3.
// $SB/$SWを初期化しないときは、初期値を入れない
		if(pprgGlobal->getsbswinit() != 1){

			/* -2001.08.01------------------------------------------------
			// テンポラリーテンキー表示時 $SB18=OFF : nNewNumInput=0
			// ⇒2001.12.21 ﾃﾞﾌｫﾙﾄを通常仮想ｷｰにする
			// ⇒2003.09.11 NS5のみﾃﾞﾌｫﾙﾄをﾃﾝﾎﾟﾗﾘｷｰにする。
			//   $SB18=ON : nNewNumInput=1 (OMRON石原さん依頼：市田さん承認)
			// ⇒2007.04.14 機種によらずﾃﾞﾌｫﾙﾄをﾃﾝﾎﾟﾗﾘｷｰにする。
			------------------------------------------------------------*/
			if( PNLGetNsdVersion(pprgGlobal) < 0x0700 ){
				if( wincmn->getcResolution() == 'Q' ){
					// NS5のときのみﾃﾞﾌｫﾙﾄをﾃﾝﾎﾟﾗﾘｰ入力にする
					PNLSetCB(pprgGlobal, lAdrCB +  PANEL_SYSCB_TMPKEY, 1, nPC);
					pprgGlobal->setnumnewinput(1);
				} else {
					// NS5以外は、これまでどおり標準のﾃﾝｷｰ入力とする
					pprgGlobal->setnumnewinput(0);
				}
			} else {
				// todo 6. NSV7以降、機種によらずﾃﾞﾌｫﾙﾄをﾃﾝﾎﾟﾗﾘｰ入力にする
				PNLSetCB(pprgGlobal, lAdrCB +  PANEL_SYSCB_TMPKEY, 1, nPC);
				pprgGlobal->setnumnewinput(1);
			}
// 2006.06.21	todo 3.
		}

		/*todo 7. 2008.07.01 [NSV7003?]基本動作設定がない場合、NTリンク優先登録の処理をさせない件に対応*/
		JudgeSBHostType(pprgGlobal);
		break;
	/****************************************************************************/
	/* 不定																		*/
	/****************************************************************************/
	default :
		unexpected( "ForOmronSystemCheck ﾓｰﾄﾞｴﾗｰ", nmode );
		return -1;
	}

	return (0);
}


/////////////////////////////////////////////////////////////////////////////
/**
 * スクリーンセーバ制御関数 \n
 * スクリーンセーバの現在の状態、スクリーンセーバ待ち時間等により\n
 * スクリーンセーバの起動／解除を行なう\n
 * NSV5:$SB9によるバックライト消灯をスクリーンセーバ機能で実現する\
 *
 * @param PPANEL_RUN_GLOBAL pprgGlobal \n
 *         I: RUNグローバル領域のポインタ\n
 *
 * @return	0 : 無処理\n
 *			1 : スクリーンセーバ開始（バックライト消灯）
 *			2 : スクリーンセーバ解除（バックライト点灯）
 *
 * @see PNLCommTimerProc()
 * @note 	NSV70:ｽｸﾘｰﾝｾｰﾊﾞ禁止ﾋﾞｯﾄ($DB53)の対応を追加
 * @todo 1. 2007.10.02 [NSV700A]日本電産ｷｮｰﾘ向けｽｸﾘｰﾝｾｰﾊﾞ間接指定対応
 *
 */
static WORD wScreenLock;	/* ｽｸﾘｰﾝｾｰﾊﾞ禁止ﾌﾗｸﾞ(1=禁止) */
int	CheckScreenSaver( PPANEL_RUN_GLOBAL pprgGlobal )/* RUNｸﾞﾛｰﾊﾞﾙ領域のﾎﾟｲﾝﾀｰ 	*/
{
	int 			nPC = 0;
	long 			lAdrCB=PANEL_SYSMEM_OM_OFFSET;
	WORD			wCrntPage;
	time_t 			tm;
	int				nRetThis = 0;
	WORD			wValue;
	time_t			tBacklight;		/* NSV5 */

	ASSERT(pprgGlobal != NULL);

	/* ------------------------------------------------------ */
	/* スクリーンセーバ起動禁止確認 */
	/* ------------------------------------------------------ */
	if( wincmn->getfScreenSaverType() ){	/* ｽｸﾘｰﾝｾｰﾊﾞ有りの場合のみ禁止処理を行う */

		/// todo 1. [NSV700A]スクリーンセーバ起動時間間接指定対応
		/// 間接指定ｱﾄﾞﾚｽの値が変化した場合、起動開始時間および、起動時間を再セットする
		WORD wScreenSaverTime=0;
		if( PNLSetDataScreenSaverTime( pprgGlobal,
					pprgGlobal->getrunwindow(), &wScreenSaverTime ) == 1 ){
			wincmn->setlScreenSavrTime((wScreenSaverTime*60));	/* 分単位なので秒単位にする */
			time(wincmn->getpStartTime());						/* ｽｸﾘｰﾝｾｰﾊﾞ起動開始時間を現在時間に更新 */
		}

		wValue = PNLGetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_SCREEN_LOCK, nPC);
		if( wScreenLock != wValue ){
			wScreenLock = wValue;
			if( wScreenLock==0 ){
				/* 禁止ﾋﾞｯﾄがON→OFFしたら開始時間を再ｾｯﾄする */
				time(wincmn->getpStartTime());
			}else{
				/* 禁止ﾋﾞｯﾄがOFF→ONしてスクリーンセーバ中なら解除する */
				if ( wincmn->getfScreenSaver() == 2 ) {
					wincmn->setfScreenSaver(1);
				}
			}
		}
	}else{
		wScreenLock = 0;
	}

	/* ------------------------------------------------------ */
	/* スクリーンセーバ起動確認 */
	/* ------------------------------------------------------ */
	wCrntPage = pprgGlobal->getrunwindow()->getcrntpage();
	if ((wCrntPage < IDOL_PANEL_NO) &&		/* システム画面の場合はスクリーンセーバを制御しない */
		(pprgGlobal->gettestmode()==0) &&	/* テストモードの場合はスクリーンセーバを制御しない 2000.10.17 */
		(wincmn->getnNowMsgBox()==0) &&		/* メッセージボックス表示中はスクリーンセーバ制御しない 00.10.24 s.nakamura */
		(wScreenLock==0) ){					/* スクリーンセーバ禁止ﾋﾞｯﾄがONの時は制御しない　*/
		time(&tm);
		/* NSV5:$SB9(ﾊﾞｯｸﾗｲﾄ消灯制御)の値を取得 */
		wValue = PNLGetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_LIGHTOFF, nPC);
		if( wValue != fBlightOffCtrl ){
			/* $SB9がON→OFFした場合ｽｸﾘｰﾝｾｰﾊﾞ中なら解除する */
			if( wValue == 0 ){
				if( wincmn->getfScreenSaver() == 2 ){
					wincmn->setfScreenSaver(1);
				}
				time(wincmn->getpStartTime());
				fBlightOffCtrl = (BOOL)wValue;
			}
			else{
				/* ｽｸﾘｰﾝｾｰﾊﾞ無しの時に$SB9がONしたら起動時間を更新する */
				if( wincmn->getfScreenSaver() == 0 ){
					tBacklight = time(NULL);
					tBacklight -= ( wincmn->getlScreenSavrTime() - LIGHTOFF_DELAY );
					wincmn->setStartTime( tBacklight );
					fBlightOffCtrl = (BOOL)wValue;
				}
				/* ｽｸﾘｰﾝｾｰﾊﾞ中に$SB9がONした時は$SB9保持値を更新する */
				if( wincmn->getfScreenSaver() == 2 ){
					fBlightOffCtrl = (BOOL)wValue;
				}
			}
		}
		/* NSV5:$SB9がONの場合でｽｸﾘｰﾝｾｰﾊﾞ起動時間になっていたらｽｸﾘｰﾝｾｰﾊﾞを起動する */
		if ( ( (wincmn->getfScreenSaver()==1)  ||
			   (wValue==1)                  )&&
			 ( (tm - wincmn->getStartTime())>wincmn->getlScreenSavrTime() ) &&
			 ( wincmn->getfScreenSaver()!=2 ) ){		/* ｽｸﾘｰﾝｾｰﾊﾞ中では無い時だけ処理する */
			/*
			/// スクリーンセーバ画面表示
			*/
			wincmn->setfScreenSaver(2);			/* スクリーンセーバーモード */
			/* 00/05/27 消灯する */
			LCD_DISPLAYENABLE( ZHW_CK_OFF_BRT );	///todo 9. 高輝度対応
			/* バックライト状況は、ON */
			PNLSetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_LIGHTINF, 1, nPC);
			fScreen=TRUE;
			nRetThis = 1;						/* スクリーンセーバ開始 */
		}
	}
	/* スクリーンセーバの解除はシステム画面でも実施する 2000.10.23 */
	if ( nRetThis == 0 ) {
		/// スクリーンセーバ状態からスクリーンセーバ監視中の状態に変化した場合、
		/// (ﾀｯﾁ操作などで解除)スクリーンセーバを解除する
		if ( wincmn->getfScreenSaver()==1 && fScreen==TRUE ) {
			/* 00/09/06 修正
			/// スクリーンセーバ画面から復帰
			*/
			LCD_DISPLAYENABLE(_wBrightMode);	///todo 9. 高輝度対応

			/* バックライト状況は、OFF */
			PNLSetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_LIGHTINF, 0, nPC);
			fScreen=FALSE;

			/* NSV5:ﾊﾞｯｸﾗｲﾄ消灯制御をOFFしｽｸﾘｰﾝｾｰﾊﾞ状態を更新する */
			PNLSetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_LIGHTOFF, 0, nPC);

			/// todo 1. [NSV700A] スクリーンセーバ状態を更新する
			/// スクリーンセーバ起動時間が間接指定の場合、値により状態を変える
			/// 直接指定：スクリーンセーバ設定に従う（なし：監視なし／あり：監視中)
			/// 間接指定：ﾓﾆﾀ値結果で判断（無効な値：監視なし／有効な値：監視中)
			PNLScreenSaverStateUpdate( pprgGlobal );

			PNLClearAllWinSelectFlag(pprgGlobal,NULL);
			nRetThis = 2;						/* スクリーンセーバ解除 */
		}
	}
	return(nRetThis);
}


/*--------------------------------------------------------------------------
//
//  機能     : バックライト点滅中でOFF状態か検査
//
//  機能説明 : バックライト点滅中でOFF状態か検査
//
//  返り値   : TRUE=バックライト点滅中でOFF状態
//
//  備考     :
//
----------------------------------------------------------------------------*/
BOOL GetStat_fOnOffBright(void)
{
	return(_fOnOffBright);
}

/*--------------------------------------------------------------------------
//
//  機能     : 現在の輝度を取得
//
//  機能説明 : 現在の輝度を取得
//
//  返り値   : 現在の輝度
//
//  備考     :
//
----------------------------------------------------------------------------*/
WORD GetVal_wBrightMode(void)
{
	return(_wBrightMode);
}


/* ======================================================================== */
/**
* RunTermの説明\n
* ＮＳラン専用の終了処理を行う\n
* @param なし
* @return int WinEmuTerm()からの戻り値を返す
* @see main()
* @note 2003.10.24 NSV6:ラン終了処理対応時新規作成
*/
int RunTerm( void )
{
error_code ec;

	// ｼｽﾃﾑﾒﾆｭｰ関連開放
	Dm_MemTerm();

	// 通信関連開放
	TermCom();

	// 画像データの開放
	IPSSFlashImageMemory();

	// フォント解放
	ec=ext_txt_draw_wcs_term();

	// ブザー解放
	buz_term();

	// MAUI終了処理
	return( WinEmuTerm() );

}
/* ======================================================================== */
/////////////////////////////////////////////////////////////////////////////
/**
 * ﾊﾞｯｸﾗｲﾄ輝度設定関数 \n
 *
 * @param	PPANEL_RUN_GLOBAL	pprgGlobal \n
 *				I: RUNグローバル領域のポインタ\n
 * @param	BYTE				*pcCheckSB \n
 *				IO: 前回設定値のポインタ\n
 *
 * @return	なし\n
 *
 * @see		ForOmronSystemCheck()
 * @note 	[NSV810]ｼｽﾃﾑﾒﾆｭｰXGA化追加仕様 外部調光設定追加により新規作成
 *
 */
static	void	SetBackLight(
								PPANEL_RUN_GLOBAL	pprgGlobal,		/*RUNｸﾞﾛｰﾊﾞﾙ領域のﾎﾟｲﾝﾀｰ*/
								BYTE				*pcCheckSB,		/*前回設定値*/
								WORD				*pcCheckSW		/*前回設定値*/
								)
{
	int 	nPC = 0;
	long 	lAdrCB = PANEL_SYSMEM_OM_OFFSET;
	WORD	wValue = 0, wValue2 = 0, wValue3 = 0;
	// [NSV841] LEDバックライト対応
	if ( wincmn->getBacklightType() ){
		// LEDバックライト機種
		// $SB6-8の反映
		wValue  = PNLGetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_LIGHT1, nPC);
		wValue2 = PNLGetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_LIGHT2, nPC);
		wValue3 = PNLGetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_LIGHT3, nPC);
		if ( (pcCheckSB[PANEL_SYSCB_LIGHT1] != wValue)
		||   (pcCheckSB[PANEL_SYSCB_LIGHT2] != wValue2)
		||   (pcCheckSB[PANEL_SYSCB_LIGHT3] != wValue3)
		){
			// ＄SB6-8のいずれかが変化したら輝度変更
			pcCheckSB[PANEL_SYSCB_LIGHT1] = wValue;
			pcCheckSB[PANEL_SYSCB_LIGHT2] = wValue2;
			pcCheckSB[PANEL_SYSCB_LIGHT3] = wValue3;
			wValue  = (wValue  != 0) ? 4 : 0;
			wValue |= (wValue2 != 0) ? 2 : 0;
			wValue |= (wValue3 != 0) ? 1 : 0;
			switch( wValue ){
			case 1:		_wBrightMode = ZHW_CK_L_BRT;	break;	//$SB6-8 = OFF、OFF、ON
			case 2:												//$SB6-8 = OFF、ON、 OFF
			case 3:		_wBrightMode = ZHW_CK_M_BRT;	break;	//$SB6-8 = OFF、ON、 ON
			case 7:		_wBrightMode = ZHW_CK_M2_BRT;	break;	//$SB6-8 = 全部ON
			default:	_wBrightMode = ZHW_CK_H_BRT;	break;	//($SB6=ON または $SB6-8=OFF) ただし 全部ONを除く
			}
			hw_ck_backlight_bright_3( _wBrightMode );
			if( !pprgGlobal->gettestmode() && ! PNLIsSystemMenu(pprgGlobal,-1) ){
				set_kept_user_bright( 0, _wBrightMode );
			}
		}
		// $SW12の反映
		if ( isBasePage_PTConfig( pprgGlobal) ){
			// システムメニュ：ＰＴ動作設定画面においては、$SW12の代わりに$TR131を参照
			short	nBright32;
			VLA_EvntRead(SMEM_OM_SYS, AD_PTCONFIG_BKL_BRIGHT32, 1, &nBright32);
			if( TR131_before != nBright32 ){
				TR131_before = nBright32;
				//========================================================================================
				//  [NSV3 Porting] : brightness adjustment
				//========================================================================================
#ifdef _LINUX		//NSv3 porting : for 200 level brightness
				short brightnessLevel = GetSystemInitValue(200);
				if ((brightnessLevel == 0) && (0 != nBright32) && (nBright32 <= 32) ){
#else
				if ((0 != nBright32) && (nBright32 <= 32) ){
#endif
					// 32段階のバックライト輝度調整
					short bright_32 = GetSystemInitValue(47);
					short TR39_value, TR126_value;
					VLA_EvntRead( SMEM_OM_SYS, AD_BKLIGHT32_RCVRY_CNT, 1, &TR39_value );
					VLA_EvntRead( SMEM_OM_SYS, AD_PTCONFIG_BKL_LEVEL, 1, &TR126_value );
					if(TR126_value == 1)
					{
//====================================================
// [NSV3 Porting] changes for brightness rollback
//====================================================
#ifndef _LINUX
						hw_ck_backlight_bright32( nBright32 );
#endif /* _LINUX */
		}
					else if(TR126_value == 0)
					{
						hw_ck_backlight_bright_3( nBright32 );
					}
					if((bright_32!=0) && (TR39_value == 0) && (TR126_value==1)){
						VLA_EvntWrite(SMEM_OM_SYS, AD_BKLIGHT32, 1, &bright_32);
						hw_ck_backlight_bright32( nBright32 );
						short nNum =0;
						nNum = 0;
						VLA_EvntWrite(SMEM_OM_SYS, AD_PTCONFIG_BKL_200_3, 1, &nNum);	//200 level dispaly off
						nNum = 1;
						VLA_EvntWrite(SMEM_OM_SYS, AD_PTCONFIG_BKL_3_32, 1, &nNum);		//3 level display on
						VLA_EvntWrite(SMEM_OM_SYS, AD_PTCONFIG_BKL_32_200, 1, &nNum);	//32 level display off
						nNum=1;
						VLA_EvntWrite(SMEM_OM_SYS, AD_PTCONFIG_BKL_LEVEL, 1, &nNum);	//set $TR126=2 for next level
					}
					else if((bright_32==0) && (TR39_value == 0) && (TR126_value==0)){
						short level_3 = GetSystemInitValue(2);
						switch(level_3){
							case 0:
								level_3 = ZHW_CK_H_BRT;
								break;
							case 1:
								level_3 = ZHW_CK_M_BRT;
								break;
							case 2:
								level_3 = ZHW_CK_L_BRT;
								break;
							case 3:
								level_3 = ZHW_CK_M2_BRT;
								break;
						}
						VLA_EvntWrite(SMEM_OM_SYS, AD_BKLIGHT, 1, &level_3);
						hw_ck_backlight_bright_3( level_3 );
						short nNum =0;
						nNum = 0;
						VLA_EvntWrite(SMEM_OM_SYS, AD_PTCONFIG_BKL_200_3, 1, &nNum);	//200 level dispaly off
						VLA_EvntWrite(SMEM_OM_SYS, AD_PTCONFIG_BKL_3_32, 1, &nNum);		//3 level display off
						VLA_EvntWrite(SMEM_OM_SYS, AD_PTCONFIG_BKL_32_200, 1, &nNum);	//32 level display off
						nNum=0;
						VLA_EvntWrite(SMEM_OM_SYS, AD_PTCONFIG_BKL_LEVEL, 1, &nNum);	//set $TR126=2 for next level
					}
					else if (TR126_value == 1){
//====================================================
// [NSV3 Porting] changes for brightness rollback
//====================================================
#ifdef _LINUX

							VLA_EvntRead(SMEM_OM_SYS, AD_BKLIGHT32, 1, &nBright32);
							hw_ck_backlight_bright32( nBright32 );

#endif
					}
				}
#ifdef _LINUX		//NSv3 porting : for 200 level brightness
				else if((brightnessLevel != 0) && (0 != nBright32) && (nBright32 <= 199) ){

					short bright_200 = GetSystemInitValue(200);
					short TR39_value, TR126_value;
					VLA_EvntRead( SMEM_OM_SYS, AD_BKLIGHT32_RCVRY_CNT, 1, &TR39_value );
					VLA_EvntRead( SMEM_OM_SYS, AD_PTCONFIG_BKL_LEVEL, 1, &TR126_value );
					if(TR126_value == 1)
					{
						hw_ck_backlight_bright32( nBright32 );
					}
					else if(TR126_value == 0)
					{
						hw_ck_backlight_bright_3( nBright32 );
					}

					if((bright_200!=0) && (TR39_value == 0) && (TR126_value==2)){
							VLA_EvntWrite(SMEM_OM_SYS, AD_BKLIGHT200, 1, &bright_200);
							hw_ck_backlight_bright200( bright_200 );
							short nNum =0;
							nNum = 1;
							VLA_EvntWrite(SMEM_OM_SYS, AD_PTCONFIG_BKL_200_3, 1, &nNum);	//200 level dispaly off
							VLA_EvntWrite(SMEM_OM_SYS, AD_PTCONFIG_BKL_3_32, 1, &nNum);		//3 level display off
							nNum = 0;
							VLA_EvntWrite(SMEM_OM_SYS, AD_PTCONFIG_BKL_32_200, 1, &nNum);	//32 level display off
							nNum=2;
							VLA_EvntWrite(SMEM_OM_SYS, AD_PTCONFIG_BKL_LEVEL, 1, &nNum);	//set $TR126=2 for next level
					}
					else if((bright_200==0) && (TR39_value == 0) && (TR126_value==0)){
						short level_3 = GetSystemInitValue(2);
						switch(level_3){
						case 0:
							level_3 = ZHW_CK_H_BRT;
							break;
						case 1:
							level_3 = ZHW_CK_M_BRT;
							break;
						case 2:
							level_3 = ZHW_CK_L_BRT;
							break;
						case 3:
							level_3 = ZHW_CK_M2_BRT;
							break;
						}
						VLA_EvntWrite(SMEM_OM_SYS, AD_BKLIGHT, 1, &level_3);
						hw_ck_backlight_bright_3( level_3 );
						short nNum =0;
						nNum = 0;
						VLA_EvntWrite(SMEM_OM_SYS, AD_PTCONFIG_BKL_200_3, 1, &nNum);	//200 level dispaly off
						VLA_EvntWrite(SMEM_OM_SYS, AD_PTCONFIG_BKL_3_32, 1, &nNum);		//3 level display off
						VLA_EvntWrite(SMEM_OM_SYS, AD_PTCONFIG_BKL_32_200, 1, &nNum);	//32 level display off
						nNum=0;
						VLA_EvntWrite(SMEM_OM_SYS, AD_PTCONFIG_BKL_LEVEL, 1, &nNum);	//set $TR126=2 for next level
					}
					else if (TR126_value == 2){
						VLA_EvntWrite(SMEM_OM_SYS, AD_BKLIGHT200, 1, &nBright32);
						hw_ck_backlight_bright200( nBright32 );
					}
				}
#endif
			}
		}else{
			// システムメニュー中（画面確認も含む)の場合は反映しない
			// (画面確認の場合、ユーザ画面をテストモードで表示しているので注意)
			if( !pprgGlobal->gettestmode() && ! PNLIsSystemMenu(pprgGlobal,-1) ){
				// システムメニュ：ＰＴ動作設定画面以外では、$SW12の値変化を確認
				WORD	wValue32 = PNLGetCWWord(pprgGlobal, PANEL_SYSMEM_OM_OFFSET + PANEL_SYSCW_LIGHT32, nPC);
				if ( 1 == PNLCnvSWBcdBin(pprgGlobal, TYPE_PT, CNVTYPE_BCD2BIN, &wValue32) ){	//注：システムメニュー中は常にBIN扱い
					if( pcCheckSW[PANEL_SYSCW_LIGHT32] != wValue32 ){
						pcCheckSW[PANEL_SYSCW_LIGHT32]  = wValue32;
#ifndef _LINUX		//NSv3 porting : for 200 level brightness
						short brightnessLevel = GetSystemInitValue(200);
#ifdef _LINUX
						if( brightnessLevel == 0 ){
							if( GetSystemInitValue(47) == 0)
								return;
						}
#endif
						if ((brightnessLevel == 0) && (0 != wValue32) && (wValue32 <= 32) ){
#else
						if ((0 != wValue32) && (wValue32 <= 32) ){
#endif
							// 32段階のバックライト輝度調整
							hw_ck_backlight_bright32( wValue32 );
							set_kept_user_bright( 1, wValue32 );
						}
#ifndef _LINUX		//NSv3 porting: for 200 level brightness
						else if((brightnessLevel != 0) && (0 != wValue32) && (wValue32 <= 199) ){
							hw_ck_backlight_bright200( wValue32 );
							set_kept_user_bright( 2, wValue32 );
						}
#endif
					}
				}
			}
		}
	}else{
		// CCFLバックライト機種
		wValue  = PNLGetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_LIGHT1, nPC);
		wValue2 = PNLGetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_LIGHT2, nPC);
		wValue3 = PNLGetCB(pprgGlobal, lAdrCB + PANEL_SYSCB_LIGHT3, nPC);
		if ((0 != wValue) && (0 != wValue2) && (0 != wValue3)) {
			/*外部調光設定の場合、$SB6～8を全てONする*/
			if (
				( pcCheckSB[PANEL_SYSCB_LIGHT1] == 0 ) ||
				( pcCheckSB[PANEL_SYSCB_LIGHT2] == 0 ) ||
				( pcCheckSB[PANEL_SYSCB_LIGHT3] == 0 )
				) {
				hw_ck_backlight_bright_3( ZHW_CK_M2_BRT );
				_wBrightMode = ZHW_CK_M2_BRT;
				pcCheckSB[PANEL_SYSCB_LIGHT1]=1;
				pcCheckSB[PANEL_SYSCB_LIGHT2]=1;
				pcCheckSB[PANEL_SYSCB_LIGHT3]=1;
			}
		}
		else {
			/*todo 10. 2008.09.11 [NSV810]外部調光対応*/
			if (
				( pcCheckSB[PANEL_SYSCB_LIGHT1] != 0 ) &&
				( pcCheckSB[PANEL_SYSCB_LIGHT2] != 0 ) &&
				( pcCheckSB[PANEL_SYSCB_LIGHT3] != 0 )
				) {
				/*前回が外部調光($SB6～8が全てON)の場合、以降の更新を有効にするため、一旦0で初期化*/
				pcCheckSB[PANEL_SYSCB_LIGHT1]=0;
				pcCheckSB[PANEL_SYSCB_LIGHT2]=0;
				pcCheckSB[PANEL_SYSCB_LIGHT3]=0;
			}
			if( wValue ){
				if( pcCheckSB[PANEL_SYSCB_LIGHT1] == 0 ) {
					hw_ck_backlight_bright_3( ZHW_CK_H_BRT );
					_wBrightMode = ZHW_CK_H_BRT;
					pcCheckSB[PANEL_SYSCB_LIGHT1]=1;
					pcCheckSB[PANEL_SYSCB_LIGHT2]=0;
					pcCheckSB[PANEL_SYSCB_LIGHT3]=0;
				}
			}
			else if( wValue2 ) {
				if( pcCheckSB[PANEL_SYSCB_LIGHT2] == 0 ) {
					hw_ck_backlight_bright_3( ZHW_CK_M_BRT );
					_wBrightMode = ZHW_CK_M_BRT;
					pcCheckSB[PANEL_SYSCB_LIGHT1]=0;
					pcCheckSB[PANEL_SYSCB_LIGHT2]=1;
					pcCheckSB[PANEL_SYSCB_LIGHT3]=0;
				}
			}
			else if( wValue3 ) {
				if( pcCheckSB[PANEL_SYSCB_LIGHT3] == 0 ) {
					hw_ck_backlight_bright_3( ZHW_CK_L_BRT );
					_wBrightMode = ZHW_CK_L_BRT;
					pcCheckSB[PANEL_SYSCB_LIGHT1]=0;
					pcCheckSB[PANEL_SYSCB_LIGHT2]=0;
					pcCheckSB[PANEL_SYSCB_LIGHT3]=1;
				}
			}
			else {
				if( pcCheckSB[PANEL_SYSCB_LIGHT1] == 0 ) {
					hw_ck_backlight_bright_3( ZHW_CK_H_BRT );
					_wBrightMode = ZHW_CK_H_BRT;
					pcCheckSB[PANEL_SYSCB_LIGHT1]=1;
					pcCheckSB[PANEL_SYSCB_LIGHT2]=0;
					pcCheckSB[PANEL_SYSCB_LIGHT3]=0;
				}
			}
		}
	}
}
/////////////////////////////////////////////////////////////////////////////
/**
 * 外部調光設定確認監視関数 \n
 *
 * @param	PPANEL_RUN_GLOBAL	pprgGlobal \n
 *				I: RUNグローバル領域のポインタ\n
 *
 * @return	true	:処理実施\n
 *			false	:無処理\n
 *
 * @see		ForOmronSystemCheck()
 * @note 	[NSV810]ｼｽﾃﾑﾒﾆｭｰXGA化追加仕様 外部調光設定追加により新規作成
 *
 */
static	bool	ConfirmExternalSetting(
										PPANEL_RUN_GLOBAL	pprgGlobal		/*RUNｸﾞﾛｰﾊﾞﾙ領域のﾎﾟｲﾝﾀｰ*/
										)
{
	static void  *pGlobal = NULL;			/* 00.11.28 add by Nakata 	*/
	if ((true == IsXGAResolution()) && (0 != wincmn->getnSysMenuFlag())) {		/*ｼｽﾃﾑﾒﾆｭｰ表示中ﾁｪｯｸ*/
		/*外部調光設定確認経過ﾁｪｯｸ*/
		if (pprgGlobal->getexternalconfirmstart()) {		/*外部調光書き込み確認中*/
			TIMESTAMP	tsStartTime = pprgGlobal->getexternalconfirmtime();	/*開始日時*/
			TIMESTAMP	tsNowTime = {0};
			/*現在日時取得*/
			_os_getime(&tsNowTime.time, &tsNowTime.tick);
			/*差分取得*/
			unsigned long	ulCalc = PNLTimeMinus(&tsNowTime ,&tsStartTime);	/*ulCalc は msecで返される*/
			/*経過時間ﾁｪｯｸ*/
			if (EXTERNAL_CONFIRM_TIME < ulCalc) {
				/*Sendmessage後にpprgGlobal=NULLとなってしまうので記憶しておく*/
				pGlobal = (void*)pprgGlobal;
				/*確認画面強制終了*/
				SystemDialogClose(5);
				/*pprgGlobalを元に戻す*/
				pprgGlobal = (PPANEL_RUN_GLOBAL)pGlobal;
				/*ﾌﾗｸﾞOFF*/
				pprgGlobalData->setexternalconfirmstart(FALSE);
			}
			return(true);
		}
	}
	return(false);
}
/////////////////////////////////////////////////////////////////////////////
/**
 * ｼﾘｱﾙBﾎﾟｰﾄ切替ｽｲｯﾁ状態監視関数 \n
 *
 * @param	PPANEL_RUN_GLOBAL	pprgGlobal \n
 *				I: RUNグローバル領域のポインタ\n
 *
 * @return	true	:処理実施\n
 *			false	:無処理\n
 *
 * @see		ForOmronSystemCheck()
 * @note 	[NSV810]ｼｽﾃﾑﾒﾆｭｰXGA化追加仕様 ｼﾘｱﾙBﾎﾟｰﾄ切替ｽｲｯﾁ状態表示追加により新規作成
 *
 */
static	void	CheckSerialBPortSwitchStatus(
											PPANEL_RUN_GLOBAL	pprgGlobal		/*RUNｸﾞﾛｰﾊﾞﾙ領域のﾎﾟｲﾝﾀｰ*/
											)
{
	if ((true == IsXGAResolution()) && (0 != wincmn->getnSysMenuFlag())) {				/*ｼｽﾃﾑﾒﾆｭｰ表示中ﾁｪｯｸ*/
		if (PAGE_SYSMENU_COMM == pprgGlobal->getchildrunwindow(0)->getcrntpage()) {		/*通信設定画面表示中ﾁｪｯｸ*/
			int		nSwitch = SERIALB_RS_232_MODE;
			short	n232C = 0, n422A = 0, nLabel = 0;
			/*ｽｲｯﾁ状態取得*/
			hw_chk_get_serial_port_b_mode(&nSwitch);
			/*反映する$TRを設定*/
			switch (nSwitch) {
			case SERIALB_RS_232_MODE:
				n232C = 1;
				n422A = 0;
				nLabel = 1;
				break;
			case SERIALB_RS_422_MODE:
				n232C = 0;
				n422A = 1;
				nLabel = 1;
				break;
			default:
				n232C = 0;
				n422A = 0;
				nLabel = 0;
				break;
			}
			/*状態を$TRに反映*/
			VLA_EvntWrite(SMEM_OM_SYS, AD_SERIALB_SWITCH_232C, 1, &n232C);
			VLA_EvntWrite(SMEM_OM_SYS, AD_SERIALB_SWITCH_422A, 1, &n422A);
			VLA_EvntWrite(SMEM_OM_SYS, AD_SERIALB_SWITCH_LABEL, 1, &nLabel);
		}
	}
}
