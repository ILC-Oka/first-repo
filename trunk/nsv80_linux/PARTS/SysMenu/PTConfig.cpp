// ============================================================================
// @(h) PTConfig.cpp 		ver 01.01 ( 2000.10.10 清水　剛 )
// @(h) PTConfig.cpp 		ver 01.00 ( 1999.11.17 上原　智良 )

// @(s)
// PT動作設定画面関数群
// 本ファイルはPT動作設定画面で使用する
// 関数を集めたものである。
//
// ============================================================================

// 2000.10.10	輝度のＳＢへの反映処理を変更
// 2001.03.06	小型版対応（ｺﾝﾄﾗｽﾄ調整処理追加）
// 2002.01.06	Ver4:印刷関連の設定を追加
// ============================================================================

#include "runv3commoninclude.h"
//#include "nsbs.h"
//#include <windows.h>
//#include <winuser.h>
//#include <tchar.h>
//#include <stdlib.h>
//#include "Run.h"
//#include "IPSSRun.h"
#include "StructUserFunc.h"
#include "ProtUserFuncRun.h"
#include "resource.h"
#include "Apt_CommRun.h"
#include "LancRst.h"
#include "apt2api.h"

#include "apthwchk.h"
#include "t_buzzer.h"		/* ブザーAPI追加       				2001.06.12 */

//#include "winemu.h"
#include "extfont.h"		// きれいなフォント対応 2007.04.13

#include "ComuConf.h"		/*[NSV810]ｼｽﾃﾑﾒﾆｭｰXGA化追加仕様対応*/

#include <lcddisp.h>					/// 2008/10/17 [NSV811] ｱﾅﾝﾛｸﾞRGB出力対応
#include "brighter.h"					/// [NSV841] NS5LEDバックライト

#ifdef NB_V1
#include "CpyStrCmn.h"
#endif

/* __NBR__ -- */
#ifdef _LINUX
#define PRJ_PATH(X) (MAKE_PROJ_PATH_APTR1)
#else 
#define PRJ_PATH(X) (IPSSGetProjectPath(X))
#endif /* _LINUX */
/* -- __NBR__ */

// ==========================================================================
//	関数宣言
// ==========================================================================
extern bool isType_LED_BKL();
extern error_code hw_ck_backlight_bright_3(ULONG);
#ifdef _LINUX
extern error_code hw_ck_backlight_bright200(ULONG);
#endif
extern void kept_bright_recovery(short, short);
extern void clr_TR131_before();
extern void set_kept_user_brightFL();
extern void set_kept_user_bright(short,short);

// ==========================================================================
//	変数宣言
// ==========================================================================

extern COMMON_DATA *wincmn;			// OS-9専用共通データモジュール

// ==========================================================================
/**
* PT動作設定に関する設定内容の保存先を設定する。
* この構造体に追加することで初期処理時の$TRへのセットと保存処理時の
* INIファイルへの保存が行なわれる。
*/
// ==========================================================================
PROFILE_INF	AptCfg[] = {
	{ _T("/fr0/etc/System.ini"),	_T("Initial"),			_T("InitWait"),			_T("10"),	INITYP_SHORT,	AD_STRTIM,			1},		//	0
	{ _T("/fr0/etc/System.ini"),	_T("ScreenSaver"),		_T("Mode"),				_T("None"),	INITYP_TEXT,	AD_SCRONOFF,		1},		//	1
	{ _T("/fr0/etc/System.ini"),	_T("ScreenSaver"),		_T("Time"),				_T("10"),	INITYP_SHORT,	AD_SCRTIM,			1},		//	2
	{ _T("/fr0/etc/System.ini"),	_T("Initial"),			_T("TouchSound"),		_T("OFF"),	INITYP_TEXT,	AD_TSW,				1},		//	3
	{ _T("/fr0/etc/System.ini"),	_T("Initial"),			_T("Buzzer"),			_T("OFF"),	INITYP_TEXT,	AD_BZR,				1},		//	4
	{ _T("/fr0/etc/System.ini"),	_T("Initial"),			_T("BackLight"),		_T("High"),	INITYP_TEXT,	AD_BKLIGHT,			1},		//	5
	// 以下Ver8.41用に設定追加
	{ _T("/fr0/etc/System.ini"),	_T("Initial"),			_T("Brightness"),		_T("0"),	INITYP_SHORT,	AD_BKLIGHT32	,	1},		//	6
	// 以下Ver4用に設定追加
	{ _T("/fr0/etc/System.ini"),	_T("PRINTER"),			_T("CONTROL"),			_T("0"),	INITYP_SHORT,	ADPR_CONTROL,		1},		//	7
	{ _T("/fr0/etc/System.ini"),	_T("PRINTER"),			_T("TYPE"),				_T("0"),	INITYP_SHORT,	ADPR_TYPE,			1},		//	8
	// 以下Ver5用に設定追加
	{ _T("/fr0/etc/System.ini"),	_T("DeviceMonitor"),	_T("MonitorMode"),		_T("0"),	INITYP_SHORT,	AD_DEVMODE,			1},		//	9
	// 以下Ver6.2用に設定追加
	{ _T("/fr0/etc/System.ini"),	_T("PRINTER"),			_T("LandScape"),		_T("0"),	INITYP_SHORT,	AD_LANDSCAPE,		1},		//	10
	// 以下Ver6.6用に設定追加
	{ _T("/fr0/etc/System.ini"),	_T("ScreenChange"),		_T("ScreenChange"),		_T("0"),	INITYP_SHORT,	AD_ALARMMON_MODE,	1},		//	11
	// 以下Ver7.0用に設定追加
	{ _T("/fr0/etc/System.ini"),	_T("Font"),				_T("CJKPriority"),		_T("0"),	INITYP_SHORT,	AD_CJKPRIORITY,		1},		//	12
	/*[NSV700M]以下Ver7.00M用に設定追加*/
	{ _T("/fr0/etc/ptsetting.ini"),	_T("LadrMon"),			_T("ConfirmMessage"),	_T("0"),	INITYP_SHORT,	AD_EXEC_LDR_MON,	1},		//	13	//[NSV3 Porting]: to set time to keep pressing 2 corners
	// 以下Ver8.0用に設定追加
	{ _T("/fr0/etc/System.ini"),	_T("Tag"),				_T("TagCompMessage"),	_T("0"),	INITYP_SHORT,	AD_TAGMESS_MODE,	1},		//	14
//NSv3 porting: new ptsetting.ini file settings for save data destination frame-5 in PTsetting tab as per new SysMenu specs.
#ifdef _LINUX
	{ _T("/fr0/etc/ptsetting.ini"), _T("AlarmHist"),		_T("SaveDataDestination"),	_T("0"), INITYP_SHORT,	AD_PTCONFIG_SAVEDATADEST_ALARM,	1},		//15
	{ _T("/fr0/etc/ptsetting.ini"), _T("DataLog"),			_T("SaveDataDestination"),	_T("0"), INITYP_SHORT,	AD_PTCONFIG_SAVEDATADEST_DATAL,	1},		//16
	{ _T("/fr0/etc/ptsetting.ini"), _T("OperationLog"),		_T("SaveDataDestination"),	_T("0"), INITYP_SHORT,	AD_PTCONFIG_SAVEDATADEST_OPLOG,	1},		//17
	{ _T("/fr0/etc/ptsetting.ini"), _T("ErrorLog"),			_T("SaveDataDestination"),	_T("0"), INITYP_SHORT,	AD_PTCONFIG_SAVEDATADEST_ERLOG,	1},		//18
	{ _T("/fr0/etc/ptsetting.ini"), _T("DataBlock"),		_T("SaveDataDestination"),	_T("0"), INITYP_SHORT,	AD_PTCONFIG_SAVEDATADEST_DATAB,	1},		//19
	{ _T("/fr0/etc/ptsetting.ini"), _T("ScreenCapture"),	_T("SaveDataDestination"),	_T("0"), INITYP_SHORT,	AD_PTCONFIG_SAVEDATADEST_SCCAP,	1},		//20
	{ _T("/fr0/etc/ptsetting.ini"), _T("MacroFunction"),	_T("SaveDataDestination"),	_T("0"), INITYP_SHORT,	AD_PTCONFIG_SAVEDATADEST_MACRO,	1},		//21
	{ _T("/fr0/etc/ptsetting.ini"), _T("PlcDataTrace"),		_T("SaveDataDestination"),	_T("0"), INITYP_SHORT,	AD_PTCONFIG_SAVEDATADEST_PLCDT,	1},		//22
	{ _T("/fr0/etc/ptsetting.ini"), _T("NJTroubleshooter"),	_T("SaveDataDestination"),	_T("0"), INITYP_SHORT,	AD_PTCONFIG_SAVEDATADEST_NJTRB,	1},		//23
	{ _T("/fr0/etc/ptsetting.ini"), _T("LadderMonitor"),	_T("SaveDataDestination"),	_T("0"), INITYP_SHORT,	AD_PTCONFIG_SAVEDATADEST_LM,	1},		//24
	{ _T("/fr0/etc/ptsetting.ini"), _T("PTSetting"),		_T("Brightness200"),		_T("0"), INITYP_SHORT,	AD_BKLIGHT200,					1},		//25
#ifdef NB_V1
/* Issue No.29 システムメニュー、ダブルタップ対応 */
	{ _T("/fr0/etc/System.ini"),	_T("PT"),				_T("TouchInterval"),		_T("0"), INITYP_SHORT,	AD_TOUCH_INTERVAL,	1}					//26
#endif
#endif
};

//================================================================
//NSv3 :[NSV3 Porting]:for /r0/etc
//================================================================
PROFILE_INF	AptCfg_r0[] = {
		{ _T("/r0/etc/ptsetting.ini"), _T("AlarmHist"),		_T("SaveDataDestination"),	_T("0"), INITYP_SHORT,	AD_PTCONFIG_SAVEDATADEST_ALARM,	1},		//0
		{ _T("/r0/etc/ptsetting.ini"), _T("DataLog"),			_T("SaveDataDestination"),	_T("0"), INITYP_SHORT,	AD_PTCONFIG_SAVEDATADEST_DATAL,	1},		//1
		{ _T("/r0/etc/ptsetting.ini"), _T("OperationLog"),		_T("SaveDataDestination"),	_T("0"), INITYP_SHORT,	AD_PTCONFIG_SAVEDATADEST_OPLOG,	1},		//2
		{ _T("/r0/etc/ptsetting.ini"), _T("ErrorLog"),			_T("SaveDataDestination"),	_T("0"), INITYP_SHORT,	AD_PTCONFIG_SAVEDATADEST_ERLOG,	1},		//3
		{ _T("/r0/etc/ptsetting.ini"), _T("DataBlock"),		_T("SaveDataDestination"),	_T("0"), INITYP_SHORT,	AD_PTCONFIG_SAVEDATADEST_DATAB,	1},		//4
		{ _T("/r0/etc/ptsetting.ini"), _T("ScreenCapture"),	_T("SaveDataDestination"),	_T("0"), INITYP_SHORT,	AD_PTCONFIG_SAVEDATADEST_SCCAP,	1},		//5
		{ _T("/r0/etc/ptsetting.ini"), _T("MacroFunction"),	_T("SaveDataDestination"),	_T("0"), INITYP_SHORT,	AD_PTCONFIG_SAVEDATADEST_MACRO,	1},		//6
		{ _T("/r0/etc/ptsetting.ini"), _T("PlcDataTrace"),		_T("SaveDataDestination"),	_T("0"), INITYP_SHORT,	AD_PTCONFIG_SAVEDATADEST_PLCDT,	1},		//7
		{ _T("/r0/etc/ptsetting.ini"), _T("NJTroubleshooter"),	_T("SaveDataDestination"),	_T("0"), INITYP_SHORT,	AD_PTCONFIG_SAVEDATADEST_NJTRB,	1},		//8
		{ _T("/r0/etc/ptsetting.ini"), _T("LadderMonitor"),	_T("SaveDataDestination"),	_T("0"), INITYP_SHORT,	AD_PTCONFIG_SAVEDATADEST_LM,	1},		//9
};

//[NSV820]
//System.iniに保存することが正しいが、現時点ではCX-Designerが対応していないため、
//CX-Designerでの対応が完了するまで、一時的にPTSetting.iniに保存する。
PROFILE_INF	KeepTimeCfg = { _T("/fr0/etc/ptsetting.ini"), _T("SYSTEM_MENU"),	_T("KEEPTIME_2CORNERS"),_T("0"), INITYP_SHORT,	AD_SYSMENU_KEEPTIME,	1};	//[NSV3 Porting]: to set time to keep pressing 2 corners

/*[NSV700M]INIﾌｧｲﾙ項目追加、ﾘﾌｧｸﾀﾘﾝｸﾞにより移動*/
#define PTC_INIDATA_NUM			(sizeof(AptCfg) / sizeof(PROFILE_INF))
enum{
		g_nInitInitWaitSet		=  0
	,	g_nScrnSaverModeSet		=  1
	,	g_nScrnSaverTimeSet		=  2
	,	g_nTouchSoundSetting	=  3
	,	g_nBuzzerSetting		=  4
	,	g_nBackLightSetting		=  5	/*[NSV810]外部調光対応*/
	,	g_nBrightnessSetting	=  6	/*[NSV841]NS5LEDバックライト対応*/
	,	g_nPrinterLandScape		= 10	// ここまでは全ProjectVerで保存
	,	g_nAlarmScreenChange	= 11	// ProjectVer 660以降で保存
	,	g_nFont_CJKPriority		= 12	// ProjectVer 700以降で保存
	,	g_nLMonConfirmMessage	= 13	// 全ProjectVerで保存
	,	g_nTagCompMessage		= 14	// ProjectVer 800以降で保存
//NSv3 porting: for save data destination frame-5 in PTsetting tab as per new SysMenu specs.
#ifdef _LINUX
	,	g_nSaveDataDestAlarm	= 15
	,	g_nSaveDataDestDataL	= 16
	,	g_nSaveDataDestOpLog	= 17
	,	g_nSaveDataDestErLog	= 18
	,	g_nSaveDataDestDataB	= 19
	,	g_nSaveDataDestScCap	= 20
	,	g_nSaveDataDestMacro	= 21
	,	g_nSaveDataDestPlcDT	= 22
	,	g_nSaveDataDestNJTrb	= 23
	,	g_nSaveDataDestLM		= 24
	,	g_nBrightness200Setting	= 25
#ifdef NB_V1
/* Issue No.29 システムメニュー、ダブルタップ対応 */
	,	g_nTouchIntervalSetting	= 26
#endif
#endif
};

//================================================================
//NSv3 :[NSV3 Porting]:for /r0/etc
//================================================================
enum{
	g_nSaveDataDestAlarm_r0	= 0
	,	g_nSaveDataDestDataL_r0	= 1
	,	g_nSaveDataDestOpLog_r0	= 2
	,	g_nSaveDataDestErLog_r0	= 3
	,	g_nSaveDataDestDataB_r0	= 4
	,	g_nSaveDataDestScCap_r0	= 5
	,	g_nSaveDataDestMacro_r0	= 6
	,	g_nSaveDataDestPlcDT_r0	= 7
	,	g_nSaveDataDestNJTrb_r0	= 8
	,	g_nSaveDataDestLM_r0		= 9


};
static short	g_Cjk = 0;					/// CJK設定値保持用
static short	g_ScreenChange = 0;			/// ｱﾗｰﾑﾓﾆﾀ登録方式設定値保持用

// ==========================================================================
/**
* GetPTConfig(PT動作設定の初期化処理) \n
*   System.iniからPT動作設定情報を取得して$TRにセットする\n
*   NSV5:ﾃﾞﾊﾞｲｽﾓﾆﾀのﾓﾆﾀｵﾝﾘｰﾓｰﾄﾞ取得処理追加\n
*
* @param	void				*pvPnlHndl		I:部品ハンドル
* @param	PPANEL_RUN_GLOBAL	pprgGlobal		外部変数\n
*								(O:LCDタイプ)
*
* @return	なし\n
*
* @see		SYSTMENUInit
* @todo 1.	2007.05.15 [NSV700] CJK統合漢字優先順位/ｱﾗｰﾑﾓﾆﾀ登録方式追加 \n
* @todo 2.	2008.01.10 [NSV700M]ﾗﾀﾞｰﾓﾆﾀ切換確認ﾒｯｾｰｼﾞ表示ﾌﾗｸﾞ追加 \n
* @todo 3.	2008.01.31 [NSV800] kajikawa タグ更新通知メッセージ設定を追加 \n
* @todo 4.	2008.09.11 [NSV810] ﾀｯﾁ間隔設定対応 \n
* @todo 5.	2008.09.17 [NSV810] 外部調光対応 \n
* @todo 6.	2008.10.17 [NSV811] アナログRGB出力対応 \n
* @todo 7.	2026.02.10 [NS継承機]システムメニュー、ダブルタップ対応\n
*/
// ==========================================================================
void	GetPTConfig(
   		void			*pvPnlHndl)		// ユーザ部品インターフェース構造体
{
	ASSERT(pvPnlHndl != NULL);

	PPANEL_USER_DLL	pPnlData = (PPANEL_USER_DLL) pvPnlHndl;
	PPANEL_RUN_GLOBAL pprgGlobal = pPnlData->getprgGlobal();
	TCHAR			szIniFile[_MAX_PATH] = {0};
	short			nScrSvr=0;
	short			nBackCol=0;
	short			nNum=0;
	void			*pvBuf;
	WORD			wVersion=0;
	short			nCtl=0, nDispCtl=0;
#ifdef _LINUX
	short			sdDest=0;	//NSv3 porting: for frame-5 new SysMenu specs.
#endif

	/// iniファイル名を生成する
	_stprintf( szIniFile, _T("%s%s"), PRJ_PATH(pvPnlHndl), CMU_INI_FILENAME );

	/// 各種データを読み込む
	pvBuf = calloc(128, sizeof(char));		/*NSV700M*/
	for (nNum = 0 ; nNum < PTC_INIDATA_NUM ; nNum++) {
		/// todo 2. ｽｸﾘｰﾝｾｰﾊﾞ間接指定設定があれば、ｽｸﾘｰﾝｾ-ﾊﾞ設定有無と起動時間
		/// を$TRに書き込まない
		if( pprgGlobal->getScreenSaverIndirect() && (nNum==1 || nNum==2) ) {
			continue;
		}
		// iniファイルの読み込み
		GetIniFileData( pvPnlHndl,
						NULL,
						AptCfg[nNum],
						pvBuf );
	}
	free ( pvBuf );

	/// todo 2. ｽｸﾘｰﾝｾｰﾊﾞ間接指定設定があれば、間接指定表示に切り換える
	if( pprgGlobal->getScreenSaverIndirect() ) {
		char szHost_String[STRING_MAX_CHAR]="";
		char szAddr_String[STRING_MAX_CHAR]="";
		/// 間接指定ｱﾄﾞﾚｽが設定されているため、間接指定ｱﾄﾞﾚｽ表示に切り換える
		nCtl = 0;
		VLA_EvntWrite( SMEM_OM_SYS, AD_SCRSVR_INP_CTL, 1, &nCtl );
		nDispCtl = 1;
		VLA_EvntWrite( SMEM_OM_SYS, AD_SCRSVR_DSP_CTL, 1, &nDispCtl );
		/// 間接指定割付ｱﾄﾞﾚｽを文字列に変換し表示する
		PNLLDAddressDataIsConvertString( pvPnlHndl, 
				&((PPANEL_SCREENSAVER_INFO)pprgGlobal->getScreenSaverInfo())->AddrScreenSaver,
				szHost_String, szAddr_String) ;

		VLA_EvntWrite( SMEM_OM_SYS, AD_SCRSVR_HOST, 16, (short *)szHost_String );
		VLA_EvntWrite( SMEM_OM_SYS, AD_SCRSVR_ADDR, 16, (short *)szAddr_String );
		
	} else {
		// todo 2. 間接指定ｱﾄﾞﾚｽが設定されていないため、ｽｸﾘｰﾝｾｰﾊﾞ設定に切り換える
		nCtl = 1;
		VLA_EvntWrite( SMEM_OM_SYS, AD_SCRSVR_INP_CTL, 1, &nCtl );
		nDispCtl = 0;
		VLA_EvntWrite( SMEM_OM_SYS, AD_SCRSVR_DSP_CTL, 1, &nDispCtl );

		// ｽｸﾘｰﾝｾｰﾊﾞ起動時間の背景色設定
		VLA_EvntRead( SMEM_OM_SYS, AD_SCRONOFF, 1, &nScrSvr );
		if ( nScrSvr == 0 ) nBackCol = 7;
		else				nBackCol = 15;
		VLA_EvntWrite( SMEM_OM_SYS, AD_SCRBACK, 1, &nBackCol );
	}
	//========================================================================================
	//  [NSV3 Porting] :Contrast frame setting
	//========================================================================================
	/* コントラスト調整用フレーム表示有無追加 2001.03.06 T.Shimizu */
//	VLA_EvntWrite( SMEM_OM_SYS, AD_CONTRAST, 1, pprgGlobal->getlcdtypeaddr());	//[NSV3 Porting]: to not to display contrast frame in PT setting tab

	/// todo 1.	CJKとｱﾗｰﾑﾓﾆﾀ登録方式をバージョンにより表示する
	wVersion = IPSSGetProjectVersion( pvPnlHndl );
	
	/// todo 1. [NSV700] 2007.05.15
	if( wVersion < 0x660 ) {
		nBackCol = 8;		/* ｱﾗｰﾑﾓﾆﾀ登録表示項目の文字をｸﾞﾚｰにする */
		VLA_EvntWrite( SMEM_OM_SYS, AD_ALARMMON_STR_CTL, 1, &nBackCol );
		nCtl = 0;			/* ｱﾗｰﾑﾓﾆﾀ登録表示設定を非表示にする */
		VLA_EvntWrite( SMEM_OM_SYS, AD_ALARMMON_CTL, 1, &nCtl );
		g_ScreenChange = 0;
	} else {
		nBackCol = 0;		/* ｱﾗｰﾑﾓﾆﾀ登録表示項目の文字を黒にする */
		VLA_EvntWrite( SMEM_OM_SYS, AD_ALARMMON_STR_CTL, 1, &nBackCol );
		nCtl = 1;			/* ｱﾗｰﾑﾓﾆﾀ登録表示設定を表示にする */
		VLA_EvntWrite( SMEM_OM_SYS, AD_ALARMMON_CTL, 1, &nCtl );
		VLA_EvntRead( SMEM_OM_SYS, AD_ALARMMON_MODE, 1, &g_ScreenChange );
	}

	if( wVersion < 0x700 ) {
		nBackCol = 8;		/* CJK統合漢字優先順位の文字をｸﾞﾚｰにする */
		VLA_EvntWrite( SMEM_OM_SYS, AD_CJK_STR_CTL, 1, &nBackCol );
		nCtl = 0;			/* CJK統合漢字優先順位設定を入力禁止にし非表示にする */
		VLA_EvntWrite( SMEM_OM_SYS, AD_CJK_CTL, 1, &nCtl );
		VLA_EvntWrite( SMEM_OM_SYS, AD_CJK_DISP_CTL, 1, &nCtl );
		g_Cjk = 0;
	} else {
		char	cHWver;			/* ﾊｰﾄﾞｳｪｱﾊﾞｰｼﾞｮﾝ	*/
		cHWver = getHWver();
		if( cHWver == ( char )NULL ){
			cHWver = '1';
		}
		nBackCol = 0;		/* CJK統合漢字優先順位の文字を黒にする */
		nDispCtl = 1;		/* CJK統合漢字優先順位設定を表示にする */
		if( wincmn->getcResolution() != 'Q' && cHWver != '1'){
			nCtl = 1;			/* CJK統合漢字優先順位設定を入力許可にする */
		} else {
			nCtl = 0;			/* CJK統合漢字優先順位設定を入力禁止にする */
		}
		VLA_EvntWrite( SMEM_OM_SYS, AD_CJK_STR_CTL, 1, &nBackCol );
		VLA_EvntWrite( SMEM_OM_SYS, AD_CJK_CTL, 1, &nCtl );
		VLA_EvntWrite( SMEM_OM_SYS, AD_CJK_DISP_CTL, 1, &nDispCtl );
		VLA_EvntWrite( SMEM_OM_SYS, AD_CJKPRIORITY, 1, pprgGlobal->getCJKPrior() );
		VLA_EvntRead( SMEM_OM_SYS, AD_CJKPRIORITY, 1, &g_Cjk );
	}
	
	/*todo 2. [NSV700M]*/
	VLA_EvntRead( SMEM_OM_SYS, AD_EXEC_LDR_MON, 1, &nNum );
	pprgGlobal->setnLdrMonChange(nNum);
	
	/// todo 3 タグ更新通知メッセージ
	if( wVersion < 0x800 ) {
		nBackCol = 8;		/* タグ更新通知メッセージの文字をｸﾞﾚｰにする */
		VLA_EvntWrite( SMEM_OM_SYS, AD_TAGMESS_STR_CTL, 1, &nBackCol );
		nCtl = 0;			/* タグ更新通知メッセージ設定ボタンを非表示にする */
		VLA_EvntWrite( SMEM_OM_SYS, AD_TAGMESS_DISP_CTL, 1, &nCtl );
	} else {
		nBackCol = 0;		/* タグ更新通知メッセージの文字を黒にする */
		VLA_EvntWrite( SMEM_OM_SYS, AD_TAGMESS_STR_CTL, 1, &nBackCol );
		nCtl = 1;			/* タグ更新通知メッセージ設定ボタンを表示する */
		VLA_EvntWrite( SMEM_OM_SYS, AD_TAGMESS_DISP_CTL, 1, &nCtl );
	}

	/*todo 5. [NSV810]輝度設定確認*/
	VLA_EvntRead(SMEM_OM_SYS, AptCfg[g_nBackLightSetting].lAddr, AptCfg[g_nBackLightSetting].lNum, &nNum);
	if ((true != IsXGAResolution()) && (ZHW_CK_M2_BRT == nNum)) {	/*XGAでなく、外部調光設定の場合*/
		/*$TRの値を高輝度に変更*/
		nNum = ZHW_CK_H_BRT;
		VLA_EvntWrite(SMEM_OM_SYS, AptCfg[g_nBackLightSetting].lAddr, AptCfg[g_nBackLightSetting].lNum, &nNum);
		/*Sysytem.iniの値を高輝度に変更*/
		SetIniFileData( 
						pvPnlHndl,
						NULL,
						AptCfg[g_nBackLightSetting],
						(void *)&nNum
						);
	}

	/* [NSV841] NS5 32段階輝度値 */
	if ( wincmn->getBacklightType() != 0 ){
		// LEDバックライト機種
		short	nBright32;
		//========================================================================================
		//  [NSV3 Porting] :Brightness settings implementation
		//========================================================================================
#ifdef _LINUX	//Nsv3 porting : for 200 level brightness
		short nBright200;

		VLA_EvntRead(SMEM_OM_SYS, AptCfg[g_nBrightness200Setting].lAddr, AptCfg[g_nBrightness200Setting].lNum, &nBright200);
		if( (1 <= nBright200) && (nBright200 <= 199) ){
			VLA_EvntWrite(SMEM_OM_SYS, AptCfg[g_nBrightness200Setting].lAddr, AptCfg[g_nBrightness200Setting].lNum, &nBright200);
			clr_TR131_before();
			VLA_EvntWrite(SMEM_OM_SYS, AD_PTCONFIG_BKL_BRIGHT32, 1, &nBright200);
			kept_bright_recovery( 2, nBright200 );
			//NSv3 porting : to display correct level brightness
			nNum = 1;
			VLA_EvntWrite(SMEM_OM_SYS, AD_PTCONFIG_BKL_200_3, 1, &nNum);	//200 level dispaly on
			VLA_EvntWrite(SMEM_OM_SYS, AD_PTCONFIG_BKL_3_32, 1, &nNum);		//3 level display off
			nNum=0;
			VLA_EvntWrite(SMEM_OM_SYS, AD_PTCONFIG_BKL_32_200, 1, &nNum);	//32 level display off
			nNum=2;
			VLA_EvntWrite(SMEM_OM_SYS, AD_PTCONFIG_BKL_LEVEL, 1, &nNum);	//set $TR126=2 for next level
		}
		else{
#endif
			// Brightnessキーの設定値が1～32なら32段階輝度モード、それ以外なら3段階輝度モード
			VLA_EvntRead(SMEM_OM_SYS, AptCfg[g_nBrightnessSetting].lAddr, AptCfg[g_nBrightnessSetting].lNum, &nBright32);
			if ( (1 <= nBright32) && (nBright32 <= 32) ){
				// ３２段階輝度モード

				// バックライト輝度は３２段階で設定
				VLA_EvntWrite(SMEM_OM_SYS, AptCfg[g_nBrightnessSetting].lAddr, AptCfg[g_nBrightnessSetting].lNum, &nBright32);

				// PT動作設定内バックライト輝度調光値の前回値を無効値０とする
				// これにより、下の＄TR131の変更により輝度変更が行われる
				clr_TR131_before();

				// PT動作設定内バックライト輝度調光値をSystem.iniに格納された初期値とする
				// これにより輝度変更前でも、輝度＝設定表示値となる
				VLA_EvntWrite(SMEM_OM_SYS, AD_PTCONFIG_BKL_BRIGHT32, 1, &nBright32);

				// 設定変更前の輝度設定を退避
				kept_bright_recovery( 1, nBright32 );

				// 32段階調光の部品を表示（３段階調光の部品は非表示）
				// ３段階への切替ボタンを表示
//NSv3 porting : to display correct level brightness
#ifndef _LINUX
				nNum = 1;
				VLA_EvntWrite(SMEM_OM_SYS, AD_PTCONFIG_BKL_3_32, 1, &nNum);
#else
				nNum = 1;
				VLA_EvntWrite(SMEM_OM_SYS, AD_PTCONFIG_BKL_32_200, 1, &nNum);	//32 level display on
				VLA_EvntWrite(SMEM_OM_SYS, AD_PTCONFIG_BKL_3_32, 1, &nNum);		//3 level display off
				nNum=0;
				VLA_EvntWrite(SMEM_OM_SYS, AD_PTCONFIG_BKL_200_3, 1, &nNum);	//200 level display off
				nNum=1;
				VLA_EvntWrite(SMEM_OM_SYS, AD_PTCONFIG_BKL_LEVEL, 1, &nNum);	//set $TR126=1 for next level
#endif

			}else{
				// ３段階輝度モード

				// PT動作設定内バックライト輝度調光値は無効値の０にしておく
				nBright32 = 0;
				VLA_EvntWrite(SMEM_OM_SYS, AD_PTCONFIG_BKL_BRIGHT32, 1, &nBright32);

				// 設定変更前の輝度設定を退避
				kept_bright_recovery( 0, nNum );		//[NSV3 Porting]: TBD

				// ３段階調光の部品を表示（３２段階調光の部品は非表示）
				// ３段階への切替ボタンは非表示
//NSv3 porting : to display correct level brightness
#ifndef _LINUX
				nNum = 0;
				VLA_EvntWrite(SMEM_OM_SYS, AD_PTCONFIG_BKL_3_32, 1, &nNum);
#else
				nNum = 0;
				VLA_EvntWrite(SMEM_OM_SYS, AD_PTCONFIG_BKL_32_200, 1, &nNum);	//32 level display off
				VLA_EvntWrite(SMEM_OM_SYS, AD_PTCONFIG_BKL_3_32, 1, &nNum);		//3 level display on
				VLA_EvntWrite(SMEM_OM_SYS, AD_PTCONFIG_BKL_200_3, 1, &nNum);	//200 level display off
				VLA_EvntWrite(SMEM_OM_SYS, AD_PTCONFIG_BKL_LEVEL, 1, &nNum);	//set $TR126=0 for next level
#endif
			}
		}
		//32段階への切替ボタンは非表示・操作不可
		nNum = 1;
		VLA_EvntWrite(SMEM_OM_SYS, AD_PTCONFIG_BKL_to32, 1, &nNum);
	}else{
		// CCFLバックライト機種

		// ３段階調光の部品を表示
		nNum = 0;
		VLA_EvntWrite(SMEM_OM_SYS, AD_PTCONFIG_BKL_3_32, 1, &nNum);

		// ３２段階系のボタン類は全て非表示・操作不可
		// 32および200ステップシステムのすべてのボタンが隠れている/操作できない
		VLA_EvntWrite(SMEM_OM_SYS, AD_PTCONFIG_BKL_to32, 1, &nNum);
	}
	// ＮＳ１５／ＮＳ１５以外で異なる設定
	if (true == IsXGAResolution()) {
#ifndef NB_V1
/* Issue No.29 システムメニュー、ダブルタップ対応 */
		/*todo 4. [NSV810]ﾀｯﾁ間隔設定対応*/
		unsigned int	unTouch = 0;
//		hw_chk_get_double_click_interval_limit(&unTouch);			/*現在の設定取得*/		//[NSV3 Porting]: TBD
		if (unTouch > TOUCH_INTARVAL_MAX) {
			unTouch = TOUCH_INTARVAL_MAX;
		}
		else if (unTouch < TOUCH_INTARVAL_MIN) {
			unTouch = TOUCH_INTARVAL_MIN;
		}
		nNum = (short)unTouch;
		VLA_EvntWrite(SMEM_OM_SYS, AD_TOUCH_INTERVAL, 1, &nNum);	/*設定値保存*/
#endif
		// todo 6. [NSV811] アナログRGB出力状態取得
		int current_force_state=0;
//		get_rgb_out_force_disable_state( &current_force_state );			//[NSV3 Porting]: TBD
		/**<[out] 結果を受け取るためのBOOL変数ポインタ。0なら強制OFF無効、0以外なら強制OFF有効 */
		nNum = ( current_force_state ) ? (unsigned short)1 : 0;
		VLA_EvntWrite(SMEM_OM_SYS, AD_ANALOG_RGB_OUT, 1, &nNum);	/*設定値保存*/
	}else{
		// [NSV820] 画面４隅２点長押し対応
		int	nTouch = GetKeepTime2CorenersFromIni();
		nNum = (short)nTouch;
		VLA_EvntWrite(SMEM_OM_SYS, AD_SYSMENU_KEEPTIME, 1, &nNum);	/*設定値保存*/
	}
#ifdef NB_V1
	/* Issue No.29 システムメニュー、ダブルタップ対応 */
	unsigned int unTouch = 0;
	GetIniFileData(pvPnlHndl, NULL, AptCfg[g_nTouchIntervalSetting], &nNum);
	unTouch = (int)nNum;
	if (unTouch < TOUCH_INTARVAL_MIN)
	{
		unTouch = TOUCH_INTARVAL_MIN;
	}
	nNum = (short)unTouch;
	VLA_EvntWrite(SMEM_OM_SYS, AD_TOUCH_INTERVAL, 1, &nNum); /*設定値保存*/
#endif
///======================================================================================
// NSv3 porting: for new frame-5 in PTsetting Tab in SysMenu as per new SysMenu specs.
//=======================================================================================
#ifdef _LINUX
	GetIniFileData(pvPnlHndl,NULL,AptCfg[g_nSaveDataDestAlarm],&sdDest);
	GetIniFileData(pvPnlHndl,NULL,AptCfg[g_nSaveDataDestDataL],&sdDest);
	GetIniFileData(pvPnlHndl,NULL,AptCfg[g_nSaveDataDestOpLog],&sdDest);
	GetIniFileData(pvPnlHndl,NULL,AptCfg[g_nSaveDataDestErLog],&sdDest);
	GetIniFileData(pvPnlHndl,NULL,AptCfg[g_nSaveDataDestDataB],&sdDest);
	GetIniFileData(pvPnlHndl,NULL,AptCfg[g_nSaveDataDestScCap],&sdDest);
	GetIniFileData(pvPnlHndl,NULL,AptCfg[g_nSaveDataDestMacro],&sdDest);
	GetIniFileData(pvPnlHndl,NULL,AptCfg[g_nSaveDataDestPlcDT],&sdDest);
	GetIniFileData(pvPnlHndl,NULL,AptCfg[g_nSaveDataDestNJTrb],&sdDest);
	GetIniFileData(pvPnlHndl,NULL,AptCfg[g_nSaveDataDestLM],&sdDest);
#endif
}


// ==========================================================================
/**
* ConfirmSettingExternal \n
*   外部調光設定確認処理\n
* 
* @param	void		*pvPnlHndl		I:部品ハンドル \n
*
* @return	TRUE	：OK終了\n
*			FALSE	：ｷｬﾝｾﾙ終了\n
* @see		SetPTConfig
*
* @note		2008.09.11 [NSV810] 外部調光対応用に新規作成 \n
*/
// ==========================================================================
static	BOOL	ConfirmSettingExternal(
   		void			*pvPnlHndl)		// ユーザ部品インターフェース構造体
{
	PPANEL_USER_DLL		pPnlData = (PPANEL_USER_DLL) pvPnlHndl;
	PPANEL_RUN_GLOBAL	pprgGlobal = pPnlData->getprgGlobal();
	short				nRet = 0;
	BOOL				bRet = TRUE;
	short				nVal = 0;
	TCHAR				szTit[32] = {0};
	TCHAR				tcAllMsg[(STRING_MAX_CHAR*2)+1] = {0};
	TCHAR				tcMsg1[STRING_MAX_CHAR+1] = {0};
	TCHAR				tcMsg2[STRING_MAX_CHAR+1] = {0};
	char				szAllMsg[((STRING_MAX_CHAR*2)+1)*2] = {0};
	char				szMsg1[(STRING_MAX_CHAR+1)*2] = {0};
	char				szMsg2[(STRING_MAX_CHAR+1)*2] = {0};
	/*輝度設定取得*/
	VLA_EvntRead(SMEM_OM_SYS, AptCfg[g_nBackLightSetting].lAddr, AptCfg[g_nBackLightSetting].lNum, &nVal);
	if (ZHW_CK_M2_BRT != nVal) {
		return(TRUE);		/*外部調光でないので、処理続行*/
	}
	/*解像度ﾁｪｯｸ*/
	if (true != IsXGAResolution()) {	/*NS15以外は外部調光NG*/
		/*$TRの値を高輝度に変更*/
		nRet = ZHW_CK_H_BRT;
		VLA_EvntWrite(SMEM_OM_SYS, AptCfg[g_nBackLightSetting].lAddr, AptCfg[g_nBackLightSetting].lNum, &nRet);
		return(TRUE);
	}
	/*表示ﾀｲﾄﾙ取得*/
	LoadString(0, IDS_MSG_TITLE_CONFIRM, szTit, sizeof(szTit));
	/*続行確認ﾒｯｾｰｼﾞ取得 長いので2回に分けて取得する*/
	LoadString(0, IDS_CONFIRM_CONTINUE_EXTERNAL_1, tcMsg1, STRING_MAX_CHAR);
	LoadString(0, IDS_CONFIRM_CONTINUE_EXTERNAL_2, tcMsg2, STRING_MAX_CHAR);
	/*ﾏﾙﾁﾊﾞｲﾄ変換して、1つの文章に編集*/
	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, tcMsg1,
						-1, (LPSTR)szMsg1, (STRING_MAX_CHAR*2), NULL, NULL);
	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, tcMsg2,
						-1, (LPSTR)szMsg2, (STRING_MAX_CHAR*2), NULL, NULL);
	swprintf(tcAllMsg, "%s\n\n%s", szMsg1, szMsg2);
	/*続行確認ﾒｯｾｰｼﾞ表示*/
	nRet = MessageBox(pPnlData->getwnd(), tcAllMsg, szTit, MB_YESNO | MB_ICONQUESTION);
	if (nRet != IDYES) {
		return(FALSE);		/*ｷｬﾝｾﾙ終了*/
	}
	/*外部調光設定*/
	hw_ck_backlight_bright(ZHW_CK_M2_BRT);
	/*現在日時取得*/
	TIMESTAMP	tsNowTime = {0};
	_os_getime(&tsNowTime.time, &tsNowTime.tick);
	/*現在日時保存*/
	pprgGlobal->setexternalconfirmtime(tsNowTime);
	/*監視開始ﾌﾗｸﾞON*/
	pprgGlobal->setexternalconfirmstart(TRUE);
	/*設定保存確認ﾒｯｾｰｼﾞ取得*/
	memset(tcAllMsg, '\0', sizeof(tcAllMsg));
	LoadString(0, IDS_CONFIRM_SET_EXTERNAL, tcAllMsg, STRING_MAX_CHAR);
	/*設定保存確認ﾒｯｾｰｼﾞ表示*/
	nRet = MessageBox(pPnlData->getwnd(), tcAllMsg, szTit, MB_OK | MB_ICONQUESTION);
	/*監視開始日時ｸﾘｱ*/
	memset(&tsNowTime, '\0', sizeof(TIMESTAMP));
	pprgGlobal->setexternalconfirmtime(tsNowTime);
	/*監視開始ﾌﾗｸﾞOFF*/
	pprgGlobal->setexternalconfirmstart(FALSE);
	/*操作ﾁｪｯｸ*/
	if (nRet != IDOK) {		/*15秒間無操作、またはｷｬﾝｾﾙ*/
		/*元の輝度設定取得 INI→$TR*/
		char	szBuf[128] = {0};
		GetIniFileData(pvPnlHndl, NULL, AptCfg[g_nBackLightSetting], szBuf);
		/*輝度設定取得*/
		VLA_EvntRead(SMEM_OM_SYS, AptCfg[g_nBackLightSetting].lAddr, AptCfg[g_nBackLightSetting].lNum, &nVal);
		if (ZHW_CK_M2_BRT == nVal) {	/*元が外部調光なら高輝度に設定する*/
			nVal = ZHW_CK_H_BRT;
			VLA_EvntWrite(SMEM_OM_SYS, AptCfg[g_nBackLightSetting].lAddr, AptCfg[g_nBackLightSetting].lNum, &nVal);
		}
		/*元の輝度に戻す*/
		hw_ck_backlight_bright(nVal);
		/*選択は外部調光にする*/
		nVal = ZHW_CK_M2_BRT;
		VLA_EvntWrite(SMEM_OM_SYS, AptCfg[g_nBackLightSetting].lAddr, AptCfg[g_nBackLightSetting].lNum, &nVal);
		/*設定未保存通知ﾒｯｾｰｼﾞ取得*/
		memset(tcAllMsg, '\0', sizeof(tcAllMsg));
		LoadString(0, IDS_CONFIRM_CANCEL_EXTERNAL, tcAllMsg, STRING_MAX_CHAR);
		/*設定未保存通知ﾒｯｾｰｼﾞ表示*/
		MessageBox(pPnlData->getwnd(), tcAllMsg, szTit, MB_OK | MB_ICONQUESTION);
		/*ｷｬﾝｾﾙ終了*/
		bRet = FALSE;
	}
	else {
		/*書き込み続行*/
		bRet = TRUE;
	}

	return(bRet);
}

// ==========================================================================
/**
* SetPTConfig(PT動作設定の保存処理) \n
*   $TRにセットされているPT動作設定情報をSystem.ini保存する\n
*   保存した内容を現在の動作として反映する\n
*   NSV5:ﾃﾞﾊﾞｲｽﾓﾆﾀのﾓﾆﾀｵﾝﾘｰﾓｰﾄﾞ保存処理追加\n
*
* @param	void				*pvPnlHndl		I:部品ハンドル
*
* @return	なし\n
*
* @see		SYSTMENUOffEvent
* @todo 1.	2007.05.15 [NSV700] CJK統合漢字優先順位/ｱﾗｰﾑﾓﾆﾀ登録方式追加
* @todo 2.	2008.01.10 [NSV700M]ﾗﾀﾞｰﾓﾆﾀ切換確認ﾒｯｾｰｼﾞ表示ﾌﾗｸﾞ追加 \n
* @todo 3.	2008.01.31 [NSV800] kajikawa タグ更新通知メッセージ設定を追加 \n
* @todo 4.	2008.09.11 [NSV810] 外部調光対応 \n
* @todo 5.	2008.09.11 [NSV810] ﾀｯﾁ間隔設定対応 \n
* @todo 6.	2008.10.17 [NSV811] アナログRGB出力対応 \n
* @todo 7.	2026.02.10 [NS継承機]システムメニュー、ダブルタップ対応\n
*/
// ==========================================================================
void	SetPTConfig(
   		void			*pvPnlHndl)		// ユーザ部品インターフェース構造体
{
	ASSERT(pvPnlHndl != NULL);

	PPANEL_USER_DLL	pPnlData = (PPANEL_USER_DLL) pvPnlHndl;
	PPANEL_RUN_GLOBAL pprgGlobal = pPnlData->getprgGlobal();
	TCHAR			szIniFile[_MAX_PATH] = {0};
	short			nNum = 0;
	TCHAR			szBuf[128] = {0};
	TCHAR			szTit[32] = {0};
	int				nSts = 0;
	short			nRet=0;
	short			nFlg=0;
	short			nloop=PTC_INIDATA_NUM;
	WORD			wVersion=0;
	BOOL			bRestFlag=FALSE;
	short			nBrightMethod=0;
	short			nBright_Value=0;
#ifdef _LINUX
	short			sdDest=0;	//NSv3 porting: for frame-5 new SysMenu specs.
#endif

	// [NSV841] 32段階輝度変更中かを確認
	// 確認ダイアログ表示中に輝度復帰処理が発生した場合、
	// 確認ダイアログでYESを押下していれば、復帰前の設定値で書込を行なう
	VLA_EvntRead( SMEM_OM_SYS, AD_BKLIGHT32_RCVRY_CNT, 1, &nRet );
#ifndef _LINUX
	if ( nRet > 0 ){
#else
	if ( nRet >= 0 ){		//NSv3 porting: $TR39 always setting with 0
#endif
		// 復帰前の設定値を記憶
//NSv3 porting: to read brightness level
#ifndef _LINUX
		VLA_EvntRead( SMEM_OM_SYS, AD_PTCONFIG_BKL_3_32,   1, &nBrightMethod);
#else
		VLA_EvntRead( SMEM_OM_SYS, AD_PTCONFIG_BKL_LEVEL,   1, &nBrightMethod);		//NSv3 porting: reading $TR126 to get brightness level
#endif
		if ( 0 == nBrightMethod ){
			VLA_EvntRead( SMEM_OM_SYS, AD_BKLIGHT,   1, &nBright_Value );
#ifndef _LINUX
		}else{
			VLA_EvntRead( SMEM_OM_SYS, AD_BKLIGHT32, 1, &nBright_Value );
		}
#else		//NSv3 porting: to read 32 level or 200 level brightness value
		}else if(1 == nBrightMethod){
			VLA_EvntRead( SMEM_OM_SYS, AD_BKLIGHT32, 1, &nBright_Value );
		}else{
			VLA_EvntRead( SMEM_OM_SYS, AD_BKLIGHT200, 1, &nBright_Value );
		}
#endif
	}

/* 書き込み前には確認メッセージを表示する 2001.06.18 T.Shimizu↓ */
	LoadString( 0, IDS_WRITE_YESNO, szBuf, sizeof(szBuf) );
	LoadString( 0, IDS_MSB_CONFIRM, szTit, sizeof(szTit) );
	nRet = MessageBox( pPnlData->getwnd(), szBuf, szTit, MB_YESNO | MB_ICONQUESTION );
	/* APT20-338 MessageBox戻り値の判断をIDYESに変更 2002.02.20 T.Shimizu */
	if ( nRet != IDYES ) return;
/* 書き込み前には確認メッセージを表示する 2001.06.18 T.Shimizu↑ */

	/*todo 4．[NSV810] 外部調光対応*/
	if (FALSE == ConfirmSettingExternal(pvPnlHndl)) {
		/*ｷｬﾝｾﾙなら書き込み処理中断*/
		return;
	}

	// [NSV841] 確認ダイアログ表示中に32段階輝度復帰処理が実行されたかを確認
	VLA_EvntRead( SMEM_OM_SYS, AD_BKLIGHT32_RCVRY_CNT, 1, &nRet );
#ifndef _LINUX
	if( (0 == nRet) && (0 != nBright_Value) ){
#else
	if( (0 >= nRet) && (0 != nBright_Value) ){		//NSv3 porting
#endif
		// 確認ダイアログ表示中に輝度自動復帰が実行されたが、復帰前の設定に対して
		// OKボタンが押されたと解釈し、輝度復帰前の設定値で保存を行なう
//NSv3 porting: to read brightness level
#ifndef _LINUX
		VLA_EvntWrite( SMEM_OM_SYS, AD_PTCONFIG_BKL_3_32,   1, &nBrightMethod);
#else
		VLA_EvntWrite( SMEM_OM_SYS, AD_PTCONFIG_BKL_LEVEL,   1, &nBrightMethod);		//NSv3 porting: reading $TR126 to get brightness level
#endif
		if ( 0 == nBrightMethod ){
			VLA_EvntWrite( SMEM_OM_SYS, AD_BKLIGHT,   1, &nBright_Value );
#ifndef _LINUX
		}else{
			VLA_EvntWrite( SMEM_OM_SYS, AD_BKLIGHT32, 1, &nBright_Value );
		}
#else		//NSv3 porting: to write 32 level or 200 level brightness value
		}else if(1 == nBrightMethod){
			VLA_EvntWrite( SMEM_OM_SYS, AD_BKLIGHT32, 1, &nBright_Value );
		}else{
			VLA_EvntWrite( SMEM_OM_SYS, AD_BKLIGHT200, 1, &nBright_Value );
		}
#endif
	}

	/// iniファイル名を生成する
	_stprintf( szIniFile, _T("%s%s"), PRJ_PATH(pvPnlHndl), CMU_INI_FILENAME );

	// ３２段階輝度調整の自動復帰を解除する
	nRet = 0;
	VLA_EvntWrite( SMEM_OM_SYS, AD_BKLIGHT32_RCVRY_CNT, 1, &nRet );

	/// todo 1.	CJKとｱﾗｰﾑﾓﾆﾀ登録方式をバージョンにより表示する
	wVersion = IPSSGetProjectVersion( pvPnlHndl );
	
	/// todo 1. [NSV700] 2007.05.15 INIファイルへの書き込みをバージョンで判断する
	bRestFlag = FALSE;
	if( wVersion < 0x660 ) {
		nloop = g_nPrinterLandScape+1;
	} else {
		// ｱﾗｰﾑﾓﾆﾀ登録方式の反映
		VLA_EvntRead( SMEM_OM_SYS, AptCfg[g_nAlarmScreenChange].lAddr, AptCfg[g_nAlarmScreenChange].lNum, &nRet );
		if( nRet != g_ScreenChange ) {
			/// ｱﾗｰﾑﾓﾆﾀ登録更新する
			nloop = g_nAlarmScreenChange+1;
			bRestFlag = TRUE;
		} else {
			/// ｱﾗｰﾑﾓﾆﾀ登録反映しない
			nloop = g_nAlarmScreenChange;
		}
		if( wVersion >= 0x700 ) {
			/// CJK統合漢字優先順位の反映
			VLA_EvntRead( SMEM_OM_SYS, AptCfg[g_nFont_CJKPriority].lAddr, AptCfg[g_nFont_CJKPriority].lNum, &nRet );
			if( nRet != g_Cjk ) {
				/// ｱﾗｰﾑﾓﾆﾀ登録とCJKすべて更新する
				nloop = g_nFont_CJKPriority+1;
				bRestFlag = TRUE;
				// 再起動するので必要ないが、一応セットしておく
				ext_txt_set_cjk_priority( ( ext_txt_cjk_priority_t )g_Cjk );
			} else {
				if( nloop != g_nAlarmScreenChange ) {
					/// CJK統合漢字優先登録反映しない
					nloop = g_nFont_CJKPriority;
				}
			}
		}
	}
	/// 設定データを読み込んでiniファイルに書き込む
	for (nNum = 0 ; nNum < nloop ; nNum++) {
		/// todo 2. ｽｸﾘｰﾝｾｰﾊﾞ間接指定設定があれば、ｽｸﾘｰﾝｾｰﾊﾞ設定有無と起動時間
		/// を保存しない
		if( pprgGlobal->getScreenSaverIndirect() && (nNum==1 || nNum==2) ) {
			continue;
		}
		SetIniFileData( pvPnlHndl,
						NULL,
						AptCfg[nNum],
						(void *)szBuf );
	}

	/// スキップされた設定を後ろから書いていきます。
	/// 本来は上記forループの上の条件チェックに統合すべきなのかもしれませんが、スイッチが表示されたり消えたりする条件がはっきりしていないため、
	/// とりあえず、後ろに必要な設定を追加する形にしています。
	// 最大個数をindexに変換します。
	if( wVersion >= 0x800 )
	{
		/// タグ解決メッセージ表示設定のみを更新します。
		SetIniFileData( pvPnlHndl,
						NULL,
						AptCfg[g_nTagCompMessage],
						(void *)szBuf );
		/// タグ更新通知メッセージ設定の反映
		VLA_EvntRead( SMEM_OM_SYS, AD_TAGMESS_MODE, 1, &nRet );
		wincmn->setTagCheckMode(nRet);
	}

	/*todo 2. [NSV700M]*/
	// ラダーモニタ起動設定
	SetIniFileData( pvPnlHndl,
					NULL,
					AptCfg[g_nLMonConfirmMessage], 
					(void *)szBuf );
	VLA_EvntRead( SMEM_OM_SYS, AD_EXEC_LDR_MON, 1, &nRet );
	pprgGlobal->setnLdrMonChange(nRet);

	/* 実際の内部設定として反映する ====================================== */
	/* スクリーンセーバーモード */
	/// todo 2. ｽｸﾘｰﾝｾｰﾊﾞ間接指定設定があれば、保存しない
	if( !pprgGlobal->getScreenSaverIndirect() ) {
		VLA_EvntRead( SMEM_OM_SYS, AptCfg[g_nScrnSaverModeSet].lAddr, AptCfg[g_nScrnSaverModeSet].lNum, &nRet );
		wincmn->setfScreenSaver(nRet);
		wincmn->setfScreenSaverType(nRet);
		time(wincmn->getpStartTime());
		/* スクリーンセーバー起動時間 */
		VLA_EvntRead( SMEM_OM_SYS, AptCfg[g_nScrnSaverTimeSet].lAddr, AptCfg[g_nScrnSaverTimeSet].lNum, &nRet );
		wincmn->setlScreenSavrTime(nRet*60);	/* 秒単位なので分にする */
	}
	/* タッチ入力音 ON=1, OFF=0 */
	VLA_EvntRead( SMEM_OM_SYS, AptCfg[g_nTouchSoundSetting].lAddr, AptCfg[g_nTouchSoundSetting].lNum, &nRet );
	wincmn->setfTouchSound(nRet);
	/* ブザー音 ON=2, OFF=0, ERRON=1 ( ON<-->ERRON 2000.10.10 ) */
	VLA_EvntRead( SMEM_OM_SYS, AptCfg[g_nBuzzerSetting].lAddr, AptCfg[g_nBuzzerSetting].lNum, &nRet );
	wincmn->setnBuzzer(nRet);
	/* V110_2-5 ブザー設定をOFFにしてもブザーが鳴り続ける件修正 2001.06.12 T.Shimizu↓ */
	if( nRet != 2 ){
		buz_OFF();					/* ブザーをOFFする */
		wincmn->setwSB_12(0);			/* ブザー保持情報をクリアしSBのON状態に合わせて鳴らす */
		wincmn->setwSB_13(0);
		wincmn->setwSB_14(0);
	}
	/* V110_2-5 ブザー設定をOFFにしてもブザーが鳴り続ける件修正 2001.06.12 T.Shimizu↑ */

	// [NSV841] 32段階輝度の保存(設定無効時は0をセット)
	nNum = 0;
	//========================================================================================
	//  [NSV3 Porting] :TR$126 reading
	//========================================================================================
#ifndef _LINUX
	VLA_EvntRead(SMEM_OM_SYS, AD_PTCONFIG_BKL_3_32, 1, &nNum);
#else
	VLA_EvntRead(SMEM_OM_SYS, AD_PTCONFIG_BKL_LEVEL, 1, &nNum);			//NSv3 porting: reading $TR126 to get brightness level
#endif
	TRACE7(("AD_PTCONFIG_BKL_3_32=%d\n",nNum));
#ifdef _LINUX		//NSv3 porting: for 200 level
	if ( (nNum == 2) && wincmn->getBacklightType() ){
		nNum = 0;
		VLA_EvntRead(SMEM_OM_SYS, AptCfg[g_nBrightness200Setting].lAddr, AptCfg[g_nBrightness200Setting].lNum, &nNum);
		if( (nNum < 1) && (199 < nNum ) ){
			nNum = 0;
		}
		hw_ck_backlight_bright200(nNum);
		kept_bright_recovery( 2, nNum );
		set_kept_user_bright( 2, nNum );
		// $SW12に反映
		// ここまではBIN値なので、ユーザ設定の$SW12格納形式がBCDならBCD変換して格納
		if ( 0 == pprgGlobal->getbcdbinflag(TYPE_PT) ){
			// ユーザ設定の$SW12格納形式がBCDなので、BIN→BCD変換
			IPSSPNLConvBin2BcdShortForSW(nNum, (WORD*)&nNum);
		}
		PNLSetCWWord(pprgGlobal, PANEL_SYSMEM_OM_OFFSET + PANEL_SYSCW_LIGHT32, nNum, 0);
		SetIniFileData( pvPnlHndl, NULL, AptCfg[g_nBrightness200Setting], NULL );
	}
	else if ( (nNum == 1) && wincmn->getBacklightType() ){
#else
	if ( (nNum != 0) && wincmn->getBacklightType() ){
#endif
		// 32段階輝度の設定画面が選択されている状態

		// 設定されている32段階輝度の値を得る
		nNum = 0;
		VLA_EvntRead(SMEM_OM_SYS, AptCfg[g_nBrightnessSetting].lAddr, AptCfg[g_nBrightnessSetting].lNum, &nNum);
		if ( (nNum < 1) && (32 < nNum) ){
			nNum = 0;
		}
		TRACE7(("AD_BKLIGHT32=%d\n",nNum));

		// 設定保存した輝度設定をBIN形式で記憶
		kept_bright_recovery( 1, nNum );

		// 設定保存した輝度設定をBIN形式で記憶
		set_kept_user_bright( 1, nNum );

		// $SW12に反映
		// ここまではBIN値なので、ユーザ設定の$SW12格納形式がBCDならBCD変換して格納
		if ( 0 == pprgGlobal->getbcdbinflag(TYPE_PT) ){
			// ユーザ設定の$SW12格納形式がBCDなので、BIN→BCD変換
			IPSSPNLConvBin2BcdShortForSW(nNum, (WORD*)&nNum);
		}
		PNLSetCWWord(pprgGlobal, PANEL_SYSMEM_OM_OFFSET + PANEL_SYSCW_LIGHT32, nNum, 0);
//NSv3 porting: disable 200 level brightness
#ifdef _LINUX
		nNum = 0;
		VLA_EvntWrite(SMEM_OM_SYS, AptCfg[g_nBrightness200Setting].lAddr, AptCfg[g_nBrightness200Setting].lNum, &nNum);
		SetIniFileData( pvPnlHndl, NULL, AptCfg[g_nBrightness200Setting], NULL );
#endif

		// ３段階輝度の設定値は変更しない
		// $SB6～8は変更しない

		SetIniFileData( pvPnlHndl, NULL, AptCfg[g_nBrightnessSetting], NULL );
	}else{
		// ３段階輝度の設定画面が選択されている状態 or CFFLバックライト機種

		/* バックライト設定 H=4, M=3, L=1, 外部調光=2 */
		VLA_EvntRead( SMEM_OM_SYS, AptCfg[g_nBackLightSetting].lAddr, AptCfg[g_nBackLightSetting].lNum, &nRet );
		/*todo 4. [NSV810]外部調光対応 外部調光選択時には、$SB6～8全てをONする*/
		if ((true != IsXGAResolution()) && (ZHW_CK_M2_BRT == nRet)) {
			nRet = ZHW_CK_H_BRT;		/*XGAでないが外部調光設定の場合は、高輝度に変更*/
		}
		hw_ck_backlight_bright_3( nRet );
#ifdef _LINUX
		if ( 0 == pprgGlobal->getbcdbinflag(TYPE_PT) ){
					// ユーザ設定の$SW12格納形式がBCDなので、BIN→BCD変換
					IPSSPNLConvBin2BcdShortForSW(nRet, (WORD*)&nRet);
				}
#endif
		/*todo 4. [NSV810]外部調光対応 外部調光選択時には、$SB6～8全てをONする*/
		if ((true == IsXGAResolution()) && (ZHW_CK_M2_BRT == nRet)) {
			nFlg = 1;
			PNLSetCB(pprgGlobal, PANEL_SYSMEM_OM_OFFSET+PANEL_SYSCB_LIGHT1, nFlg, 0); /* 高輝度 */
			PNLSetCB(pprgGlobal, PANEL_SYSMEM_OM_OFFSET+PANEL_SYSCB_LIGHT2, nFlg, 0); /* 中輝度 */
			PNLSetCB(pprgGlobal, PANEL_SYSMEM_OM_OFFSET+PANEL_SYSCB_LIGHT3, nFlg, 0); /* 低輝度 */
		}
		else {
			/* VLA_EvntWriteからPNLSetCBに変更 2000.10.10 */
			nFlg = ((nRet & 0x0004) >> 2 );
			PNLSetCB(pprgGlobal, PANEL_SYSMEM_OM_OFFSET+PANEL_SYSCB_LIGHT1, nFlg, 0); /* 高輝度 */
			nFlg = ((nRet & 0x0002) >> 1 );
			PNLSetCB(pprgGlobal, PANEL_SYSMEM_OM_OFFSET+PANEL_SYSCB_LIGHT2, nFlg, 0); /* 中輝度 */
			if ( nRet == 1 ) nFlg = 1;
			else			 nFlg = 0;
			PNLSetCB(pprgGlobal, PANEL_SYSMEM_OM_OFFSET+PANEL_SYSCB_LIGHT3, nFlg, 0); /* 低輝度 */
		}

		// [NSV841]
		// 今保存した輝度設定を退避
		kept_bright_recovery( 0, nRet );

		// 設定保存した輝度設定を記憶
		set_kept_user_bright( 0, nRet );

		// Brightnessキーは0にする(３２段階設定を無効化)
		TRACE7(("AD_BKLIGHT32=0\n"));
		nNum = 0;
		VLA_EvntWrite(SMEM_OM_SYS, AptCfg[g_nBrightnessSetting].lAddr, AptCfg[g_nBrightnessSetting].lNum, &nNum);
		SetIniFileData( pvPnlHndl, NULL, AptCfg[g_nBrightnessSetting], NULL );
//NSv3 porting: disable 200 level brightness
#ifdef _LINUX
		VLA_EvntWrite(SMEM_OM_SYS, AptCfg[g_nBrightness200Setting].lAddr, AptCfg[g_nBrightness200Setting].lNum, &nNum);
		SetIniFileData( pvPnlHndl, NULL, AptCfg[g_nBrightness200Setting], NULL );
#endif

#ifndef _LINUX
		if (nRet == 1){
			nNum = BKL_LED_BRIGHT_LOW;
		}else if (nRet == 3){
			nNum = BKL_LED_BRIGHT_MID;
		}else{
			nNum = BKL_LED_BRIGHT_HIGH;
		}
		VLA_EvntWrite(SMEM_OM_SYS, AD_BKLIGHT32, 1, &nNum);
//NSv3 porting: applying changes to 200 level also

		if (nRet == 1){
			nNum = 128;
		}else if (nRet == 3){
			nNum = 160;
		}else{
			nNum = 199;
		}
		VLA_EvntWrite(SMEM_OM_SYS, AD_BKLIGHT200, 1, &nNum);
#endif
	}

	// [NSV841]
	// ＰＴ動作設定を抜けた時に元の輝度に戻さない(今設定した輝度をキープ)

	// NS15専用 およびNS15以外専用の設定
	if (true == IsXGAResolution()) {
#ifndef NB_V1
/* Issue No.29 システムメニュー、ダブルタップ対応 */
		/*todo 5. [NSV810]ﾀｯﾁ間隔設定対応*/
		VLA_EvntRead(SMEM_OM_SYS, AD_TOUCH_INTERVAL, 1, &nRet);	/*設定値取得*/
		unsigned int	unTouch = (unsigned int)nRet;
//		hw_chk_set_double_click_interval_limit(unTouch);		/*現在の設定取得*/
#endif
		// todo 6. [NSV811] アナログRGB出力状態設定
		VLA_EvntRead(SMEM_OM_SYS, AD_ANALOG_RGB_OUT, 1, &nRet);	/*設定値取得*/
		int new_force_state=(int)nRet;
//		set_rgb_out_force_disable( new_force_state );
		if(!new_force_state) {
			// RGB出力する場合、RGB出力をONする
//			enable_rgb_out();
		}
	}else{
		// [NSV820] 画面４隅２点長押し対応
		SetIniFileData( pvPnlHndl, NULL, KeepTimeCfg, (void *)szBuf );
		SetKeepTime2Coreners();
	}
#ifdef NB_V1
	/* Issue No.29 システムメニュー、ダブルタップ対応 */
	VLA_EvntRead(SMEM_OM_SYS, AD_TOUCH_INTERVAL, 1, &nRet); /*設定値取得*/
	unsigned int unTouch = (unsigned int)nRet;
	nRet = (short)unTouch;
	VLA_EvntWrite(SMEM_OM_SYS, AD_TOUCH_INTERVAL, 1, &nRet); /*設定値保存*/
	SetIniFileData(pvPnlHndl, NULL, AptCfg[g_nTouchIntervalSetting], &sdDest);
#endif

//==================================================================================
//NSv3 porting: for new frame-5 in PTsetting Tab in SysMenu as per new SysMenu specs.
//==================================================================================
#ifdef _LINUX
	SetIniFileData(pvPnlHndl,NULL,AptCfg[g_nSaveDataDestAlarm],&sdDest);
	SetIniFileData(pvPnlHndl,NULL,AptCfg[g_nSaveDataDestDataL],&sdDest);
	SetIniFileData(pvPnlHndl,NULL,AptCfg[g_nSaveDataDestOpLog],&sdDest);
	SetIniFileData(pvPnlHndl,NULL,AptCfg[g_nSaveDataDestErLog],&sdDest);
	SetIniFileData(pvPnlHndl,NULL,AptCfg[g_nSaveDataDestDataB],&sdDest);
	SetIniFileData(pvPnlHndl,NULL,AptCfg[g_nSaveDataDestScCap],&sdDest);
	SetIniFileData(pvPnlHndl,NULL,AptCfg[g_nSaveDataDestMacro],&sdDest);
	SetIniFileData(pvPnlHndl,NULL,AptCfg[g_nSaveDataDestPlcDT],&sdDest);
	SetIniFileData(pvPnlHndl,NULL,AptCfg[g_nSaveDataDestNJTrb],&sdDest);
	SetIniFileData(pvPnlHndl,NULL,AptCfg[g_nSaveDataDestLM],&sdDest);
	
	//================================================================
	//NSv3 :[NSV3 Porting]:write settings to /r0/etc/ptsettings.ini
	//================================================================
	SetIniFileData(pvPnlHndl,NULL,AptCfg_r0[g_nSaveDataDestAlarm_r0],&sdDest);
	SetIniFileData(pvPnlHndl,NULL,AptCfg_r0[g_nSaveDataDestDataL_r0],&sdDest);
	SetIniFileData(pvPnlHndl,NULL,AptCfg_r0[g_nSaveDataDestOpLog_r0],&sdDest);
	SetIniFileData(pvPnlHndl,NULL,AptCfg_r0[g_nSaveDataDestErLog_r0],&sdDest);
	SetIniFileData(pvPnlHndl,NULL,AptCfg_r0[g_nSaveDataDestDataB_r0],&sdDest);
	SetIniFileData(pvPnlHndl,NULL,AptCfg_r0[g_nSaveDataDestScCap_r0],&sdDest);
	SetIniFileData(pvPnlHndl,NULL,AptCfg_r0[g_nSaveDataDestMacro_r0],&sdDest);
	SetIniFileData(pvPnlHndl,NULL,AptCfg_r0[g_nSaveDataDestPlcDT_r0],&sdDest);
	SetIniFileData(pvPnlHndl,NULL,AptCfg_r0[g_nSaveDataDestNJTrb_r0],&sdDest);
	SetIniFileData(pvPnlHndl,NULL,AptCfg_r0[g_nSaveDataDestLM_r0],&sdDest);
#ifdef NB_V1
	/* Issue No.29 システムメニュー、ダブルタップ対応 */
	/* 現在のINIファイルをデフォルトにするためfr1へコピーする */
	system(STR_PTSE);
	system(STR_SYST);
	sync();
#endif
#endif
	/// todo 1. [NSV700] 再起動ﾌﾗｸﾞが立っていたら、ﾒｯｾｰｼﾞを変えて、YESで再起動させる
	if( bRestFlag ) {
		/// 終了メッセージを表示する
		nSts = LoadString( 0, IDS_PTCFG_WRT_END2, szBuf, sizeof(szBuf) );
		nSts = LoadString( 0, IDS_MSB_CONFIRM, szTit, sizeof(szTit) );
		if (IDYES == MessageBox( pPnlData->getwnd(), szBuf, szTit, MB_YESNO | MB_ICONQUESTION) ) {
			/// 再起動
			execute_reset();
			return ;
		}
	} else {
		/// 終了メッセージを表示する
		nSts = LoadString( 0, IDS_APTCFG_WRT_END, szBuf, sizeof(szBuf)  );
		nSts = LoadString( 0, IDS_MSB_CONFIRM, szTit, sizeof(szTit)  );
		MessageBox( pPnlData->getwnd(), szBuf, szTit, MB_OK );
	}
}

// ==========================================================================
/**
* GetKeepTime2CorenersFromIni\n
*   画面4隅2点長押しの設定時間をINIファイルから取得する\n
*   関数名のスペルを間違えている[Coreners⇒Corners]。
*
* @param	なし\n
*
* @return	画面4隅2点長押しの設定時間(単位：秒)\n
*/
// ==========================================================================

short GetKeepTime2CorenersFromIni()
{
	INI_INF		ini_inf;
	char		buf[SZ_INI_NORMAL];
#ifdef _LINUX
//	memcpy( &ini_inf, &KeepTimeCfg, sizeof(ini_inf) );		//[NSV3 Porting]: copying currect number of bytes
	strcpy(ini_inf.szIni,KeepTimeCfg.szIni);
	strcpy(ini_inf.szDef,KeepTimeCfg.szDef);
	strcpy(ini_inf.szKey,KeepTimeCfg.szKey);
	strcpy(ini_inf.szSct,KeepTimeCfg.szSct);
#else
	memcpy( &ini_inf, &KeepTimeCfg, sizeof(KeepTimeCfg) );
#endif
	GetIniData( ini_inf, buf );

	return	atoi( buf );
}

// ==========================================================================
/**
* GetDoubleTapTimeFromIni\n
*   画面4隅ダブルタップ間隔の設定時間をINIファイルから取得する\n
*
* @param	なし\n
*
* @return	画面4隅ダブルタップ間隔の設定時間(単位：ミリ秒)\n
*/
// ==========================================================================

short GetDoubleTapTimeFromIni()
{
	INI_INF ini_inf;
	char buf[SZ_INI_NORMAL] = { 0 };

	strcpy(ini_inf.szIni, AptCfg[g_nTouchIntervalSetting].szIni);
	strcpy(ini_inf.szDef, AptCfg[g_nTouchIntervalSetting].szDef);
	strcpy(ini_inf.szKey, AptCfg[g_nTouchIntervalSetting].szKey);
	strcpy(ini_inf.szSct, AptCfg[g_nTouchIntervalSetting].szSct);
	GetIniData(ini_inf, buf);

	return atoi(buf);
}
