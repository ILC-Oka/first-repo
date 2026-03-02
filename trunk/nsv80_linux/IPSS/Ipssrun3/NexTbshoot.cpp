/*! @file TbshootFile.cpp
	@brief NEX トラブルシュータ処理関連
*/



//#undef BOOLEAN
//#undef BOOL
#undef MAX_PATH
#undef MAKELONG
#include "IPSSCommonInclude.h"
#include "nsbs.h"
//#define BOOL C_BOOL
//#define BOOLEAN C_BOOLEAN
#include "Fgw/finsgw.h"
#include "Fgw/FgwGenlib.h"
#include "Fgw/FgwProfile.h"

#define FGW_H
//#include <windows.h>
//#include <winuser.h>
#define _OPT_PROTOS
//#include <tchar.h>
//#include <stdio.h>
//#include <stdlib.h>
//#include <string.h>
//#include <events.h>
//#include <types.h>
//#include <modes.h>
#undef DM_COPY					/* windef.hで定義されている */
//#include <sg_codes.h>			/* APT01-030 2001.06.07 */
//#include <srvcb.h>				/* APT01-030 2001.06.07 */
//#include "unix\stat.h"
//#include "winemu.h"
//#include "Run.h"
//#include "IPSSRun.h"
#include "AptComDef.h"

#include "apt2api.h"
#include "ns_launch.h"
#include "LancRst.h"	/* LANｺﾝﾄﾛｰﾗ有無・RESET用 */

#include "pnlalarm.h"
#include "Apt_CommRun.h"
#include "TbshootFile.h"
#include "pnltrend.h"
#include "PnlShare.h"
#include "ProtUserFuncRun.h"

#include "ConfigData.h"
extern unsigned char exit_run;//run exit flag ext app startup
extern COMMON_DATA 		*wincmn;			/* OS-9専用共通データモジュール	*/

extern int PNLLDGetSystemMemoryAddress(void *pHandle, PADDRESS_NUM pLocAddNumSB, ULONG *ulSbExgFlag,
	PADDRESS_NUM pLoAddNumSW, ULONG *ulSwExgFlag, PADDRESS_NUM pLocAddNumSE );


/**
 ホスト情報からタイムアウトとリトライカウントを取り出します。
 
 @param	PPANEL_RUN_GLOBAL	pprgGlobal	I:RUN全体の設定へのポインタ
 @param int*			pTimeout		O:タイムアウトを返すバッファ
 @param int*			pRetryCount		O:リトライ回数を返すバッファ
 @param	unsigned short	nCurrentPage	I:マルチファンクション起動時の画面番号
 
 @return	値が取得できた場合(OK):0
 			値が取得できなかった場合(NG):-1
 
 @note.
*/
static	short	getTimeOutAndRetryCount(PPANEL_RUN_GLOBAL pprgGlobal, int* pTimeOut, int* pRetryCount, unsigned short nCurrentPage)
{
	//NEXホストの情報を取得する
	ConfigData		cfg;
	if (NULL == cfg.getHostTable())
	{	// まだiniファイルから読み出してない場合
		// HostTable.iniから設定を読み出す。
		cfg.makeHostTable();
	}
	// 読出しが終わったら、ホスト情報を取得する。
	hostRegInfo		hostInfo;
	// マルチファンクション（ユーザ画面）からの起動かシステムメニュ画面からの起動か確認する。
	if( nCurrentPage > IDOL_PANEL_NO )
	{	// システムメニュからの起動の場合
		int	findFlag=0;
		int HostNum = (int)cfg.getHostNum();
		for( int i = 0; i < HostNum; i++ ){
			// ホスト情報を取得する。
			if (false != cfg.getHostInfo(cfg.getHostNumberByIndex(i), hostInfo))
			{	// ホスト情報が取れた場合
				// NEXかどうか確認します。
				if( PLC_TYPE_NJ == hostInfo.hostType )
				{	// NEXの場合
					// 見つかったのでフラグを立てる。
					findFlag=1;
					// 全てのホストで一番大きな値をiniファイルに書き込む。
					if(*pTimeOut < hostInfo.timeOut)
					{
						*pTimeOut=hostInfo.timeOut;
					}	// elseの場合は何もしない
					if(*pRetryCount < hostInfo.retryTime)
					{
						*pRetryCount=hostInfo.retryTime;
					}	// elseの場合は何もしない
				}	//else	// NEX以外の場合、トラブルシュータでは認識しないので、何もセットしません。
			}	//else	// ホスト情報が取れなければ、取れたところだけをチェックする。
		}
		// 設定が見つかったか確認します。
		if(0 == findFlag)
		{	// 見つからなかった場合（本来、ないはず。）
			// リトライとタイムアウトを書き込まない。
			return(-1);
		}	// 見つかった場合は既にセットされているので、ここでは何もしない。
	}
	else
	{	// マルチファンクションからの起動の場合
		if (false == cfg.getHostInfo(pprgGlobal->getTSConnectHostNo(), hostInfo))
		{	// 見つからなかった場合
			// リトライとタイムアウトを書き込まない。
			return(-1);
		}
		else
		{	// 見つかった場合
			// リトライとタイムアウトを見つかった値で書き込む。
			*pTimeOut=hostInfo.timeOut;
			*pRetryCount=hostInfo.retryTime;
		}
	}
	return 0;
}


/**
 CIPのルートパスからIPアドレスを取り出します。
 
 @param char*		IPTemp		O:IPアドレスを返すバッファ
 @param int			IPSize		I:IPアドレスを返すバッファのサイズ
 @param char*		routePath	I:ルートパス文字列（最大256byte、NULL必須）
 
 @return	なし
 
 @note.
*/
static	void	getRoutePathIPAddressFromHostTable(char* IPTemp, int IPSize, char* routePath)
{
	const	char*	delimiter={"\\"};
	const	char*	identifier={"tcp"};
	char*			ipAddress=NULL;
	char*			pathLast=NULL;

	// パスを小文字に変換します。
	strlwr(routePath);

	// 最初の"tcp"までpathを読み飛ばします。
	// HostTable.iniの内容はマルチバイトコードなのでstrstrを直接呼び出します。
	char*	pathTop = strstr(routePath,identifier);

	// "tcp"が見つかったか確認します。
	if(NULL == pathTop)
	{	// "tcp"が見つからなかった場合
		// 通常ありえませんが、とりあえず、NULL文字を返します。
		IPTemp[0]=(char)0;
	}
	else
	{	// "tcp"が見つかった場合
		while(NULL != pathTop)
		{
			// 現在のpathを保存します。
			pathLast=pathTop;
			// 次の"tcp"を探します。
			pathTop=strstr((pathTop+sizeof(identifier)),identifier);
		}
		// 2番目のpathがIPアドレスなので、それを取り出します。
		ipAddress = strtok(pathLast,delimiter);
		ipAddress = strtok(NULL,delimiter);
		strncpy(IPTemp,ipAddress,IPSize);
	}
}

/**
 対象のNEXホストのIPアドレスをHostTable.iniから文字列で取得する。
 
 @param pprgGlobal		I:ラン共通外部変数
 @param TbShootIni		O:Tbshoot.ini情報
 @param nCurrentPage	I:呼び出し元画面
 @param nHostNo			I:NEXホストID
 
 @return	short \n
 			-2 : ファイル作成失敗
 			-1 : パラメータ異常
 			0  : 正常終了
  
 @note. 2010.09.30 [NSV850] NEXトラブルシュータ対応
*/
static short GetNEXHostIPAddress( PPANEL_RUN_GLOBAL pprgGlobal, TBSHOOT_INI& TbShootIni, WORD nCurrentPage, WORD nHostNo )
{
	HOST_RUN HostRun = {0};
	char IPTemp[32] = {0};
	char IPTempPath[CIP_PATH_MAXSIZE]={0};
	ConfigData		cfg;
	hostRegInfo		hostInfo;
	if (NULL == cfg.getHostTable())
	{	// まだiniファイルから読み出してない場合
		// HostTable.iniから設定を読み出す。
		cfg.makeHostTable();
	}

	// IPアドレスのエリアを初期化する。
	strcpy( TbShootIni.systemMenu.ipAddress, "" );
	strcpy( TbShootIni.userPanel.ipAddress, "" );

	// ホストの情報を取得し、NEXホストの情報を保持しておく。
	if( nCurrentPage > IDOL_PANEL_NO )
	{	// システムメニュからの起動の場合
		// 登録されているホスト数分設定する
		int HostNum = (int)cfg.getHostNum();
		for( int i = 0; i < HostNum; i++ ){
			// ホスト情報を取得する。
			if (false != cfg.getHostInfo(cfg.getHostNumberByIndex(i), hostInfo))
			{	// ホスト情報が取れた場合
				// NEXかどうか確認します。
				if( PLC_TYPE_NJ == hostInfo.hostType )
				{	// NEXの場合
					// 通信設定がIPアドレスかルートパスか判別します。
					if(0 == hostInfo.cip_commSettingType)
					{	// IPアドレスの場合
						// そのままIPアドレスをセットします。
						sprintf( IPTemp, "%s,", hostInfo.ipAddress );
					}
					else
					{	// ルートパスの場合
						// ルートパスからIPアドレスを取得し、セットします。
						memset(IPTempPath,0,sizeof(IPTempPath));
						strcpy(IPTempPath,hostInfo.cip_Path);
						getRoutePathIPAddressFromHostTable(IPTemp,sizeof(IPTemp),IPTempPath);
						// 取得したIPアドレスの後ろに','をつける。
						strcat(IPTemp,",");
					}
					strcat( TbShootIni.systemMenu.ipAddress, IPTemp );
				}
				//else	// NEX以外の場合、トラブルシュータでは認識しないので、何もセットしません。
			}
			//else	// ホスト情報が取れなければ、取れたところだけを表示する。
		}
		// 最後のカンマを消す
		TbShootIni.systemMenu.ipAddress[strlen( TbShootIni.systemMenu.ipAddress ) - 1] = 0;
	}
	else
	{	/* ユーザ画面からの起動。 */
		// ホスト情報を取得する。
		if (false != cfg.getHostInfo(nHostNo, hostInfo))
		{	// ホスト情報が取れた場合
			// NEXかどうか確認します。
			if( PLC_TYPE_NJ == hostInfo.hostType )
			{	// NEXの場合
				// 通信設定がIPアドレスかルートパスか判別します。
				if(0 == hostInfo.cip_commSettingType)
				{	// IPアドレスの場合
					// そのままIPアドレスをセットします。
					strcpy( TbShootIni.userPanel.ipAddress, hostInfo.ipAddress );
				}
				else
				{	// ルートパスの場合
					// ルートパスからIPアドレスを取得し、セットします。
					strcpy(IPTempPath,hostInfo.cip_Path);
					getRoutePathIPAddressFromHostTable(IPTemp,sizeof(IPTemp),IPTempPath);
					strcpy( TbShootIni.userPanel.ipAddress, IPTemp );
				}
			}
			else
			{
				// エラーとし、IPアドレスは初期化されたままにする。
				return -1;
			}
		}
		else
		{	// ホスト情報が取れない場合
			// エラーとし、IPアドレスは初期化されたままにする。
			return -1;
		}
	}

	return 0;
}

/**
 トラブルシュータ終了後のRUN起動かどうかをチェックし、
 必要な情報を保持しておく。
 
 @param[in/out]	pprgGlobal RUN共通外部変数\n
 
 @return	short \n
  
 @note. 	2010.10.27 [NSV850] NEXトラブルシュータ対応
*/
bool PNLGetExecNexTSInfo( PPANEL_RUN_GLOBAL pprgGlobal )
{
	short	nPageNo = 0;
	char	cPageNo[16] = {"-1"};	/* ページ番号文字列 */
	FILE	*fp = NULL;			/* ファイルポインタ */
	short	nResult		= 0;
	short pageNoWork = 0;
	
	PANEL_USER_DLL pudData;
	pudData.setprgGlobal( pprgGlobal );
	ADDRESS_NUM addrDefaultSB = {0};
	ADDRESS_NUM addrDefaultSW = {0};
	ADDRESS_NUM addrDefaultSE = {0};
	ULONG		ulSbExgFlag,ulSwExgFlag[2];
	
	int nCnt=PNLLDGetSystemMemoryAddress(	&pudData,
											&addrDefaultSB,
											&ulSbExgFlag,
											&addrDefaultSW,
											ulSwExgFlag,
											&addrDefaultSE );
	POMRON_DEVICE pOmDev = ( POMRON_DEVICE )&addrDefaultSB.data.localdevDev;
	
	// PLC割付の無い場合は不要
	if( pOmDev->wHostID == 0 ){
		pprgGlobal->setNexTSPLCCheck( 0 );
	}
	
	/* ページ番号をファイルから読み出す */
	fp = fopen( RESTART_PAGE_FILE, "r" );
	if (fp != NULL) {
		if (fgets(cPageNo,sizeof(cPageNo),fp) == NULL) {
			
		}else {
			if(fgets(cPageNo,sizeof(cPageNo),fp) != NULL){
			}
			/// システムメニュー画面番号読込
			if(fgets(cPageNo,sizeof(cPageNo),fp) != NULL){
			}
			/// アラーム選択した画面番号
			if(fgets(cPageNo,sizeof(cPageNo),fp) != NULL){
			}
			/// アラーム選択した部品ID
			if(!nResult && fgets(cPageNo,sizeof(cPageNo),fp) != NULL){
			} else {
				nResult = -1;
			}
			/// アラーム選択した行番号
			if(!nResult && fgets(cPageNo,sizeof(cPageNo),fp) != NULL){
			} else {
				nResult = -1;
			}
			/// アラーム選択したスクロール行番号
			if(!nResult && fgets(cPageNo,sizeof(cPageNo),fp) != NULL){
			} else {
				nResult = -1;
			}
			/// アラーム選択したアラーム／イベントID番号
			if(!nResult && fgets(cPageNo,sizeof(cPageNo),fp) != NULL){
			} else {
				nResult = -1;
			}
			if( nResult == -1 ){
				pprgGlobal->setNexTSPLCCheck( 0 );
				pprgGlobal->setAfterExecNexTS( 0 );
			}
			/* 
			 * トラブルシュータからのフラグを取得する。
			 */
			WORD tsFlag = 0;
			if( fgets( cPageNo, sizeof( cPageNo ),fp ) != NULL ){
				tsFlag = atoi( cPageNo );
			}
			
			/* 異常詳細で表示する画面番号を取得する */
			if( fgets( cPageNo, sizeof( cPageNo ),fp ) != NULL ){
				// 異常詳細表示の場合は割付先を確認しない
				if( tsFlag == 1 ){
					pprgGlobal->setNexTSPLCCheck( 1 );
					pprgGlobal->setAfterExecNexTS( 1 );
				}else{
					pprgGlobal->setNexTSPLCCheck( 0 );
					pprgGlobal->setAfterExecNexTS( 1 );
				}
			}

			// 割付先アドレスの値を確認する
			if( tsFlag == 1 ){
				pprgGlobal->setNexTSPLCCheck( 1 );
				pprgGlobal->setAfterExecNexTS( 1 );
			}
		}
		
		fclose( fp );
		fp = NULL;
		
	}else{
		pprgGlobal->setNexTSPLCCheck( 0 );
		pprgGlobal->setAfterExecNexTS( 0 );
	}
#ifdef NB_V1 //暫定 ：6.6のツールチェイン対応 戻り値があるのにreturnしていない
	return (nResult == 0) ? true : false;
#endif
}

/**
 トラブルシュータ終了後のRUN起動の場合に必要な情報をセットしておく
 
 @param[in/out]	pprgGlobal RUN共通外部変数\n
 
 @return	short \n
  
 @note. 	2010.11.04 [NSV850] NEXトラブルシュータ対応
*/
bool PNLSetExecNexTSInfo( PPANEL_RUN_GLOBAL pprgGlobal )
{
	// トラブルシュータ起動後でない場合は無処理
	if( pprgGlobal->getAfterExecNexTS() == 0 ){
		return true;
	}

	WORD NamePlateNo = 0;
	char szBuf[64] = {0};
	int 	nPC = 0;
	long 	lAdrCB = PANEL_SYSMEM_OM_OFFSET;
	long 	lAdrCW = PANEL_SYSMEM_OM_OFFSET;
	
	// 保存されていたSW10（銘版番号）の値を取得します。
	PNLGetPrivateProfileString( "Common", "SW10Value", "0", szBuf, sizeof( szBuf ), TBSHOOT_INI_PATH );
	NamePlateNo = atoi( szBuf );
		
	// 銘板番号の設定
	PNLCnvSWBcdBin( pprgGlobal, TYPE_DISP, CNVTYPE_BIN2BCD, &NamePlateNo );
	PNLSetCWWord( pprgGlobal, ( lAdrCW + PANEL_SYSMEM_OM_OFFSET + PANEL_SYSCW_LANGOUT_OM ), NamePlateNo, 0 );

	// パスワード設定を確認します。
	if( pprgGlobal->GetnLoginOption() == 0 ) {
		// パスワード設定がレベル設定でなければ何もしません。
	}else{	
		WORD PassLevel = 0;
		// パスワード設定がレベル設定の場合はtbshoot.iniファイルから設定値を読み出して再設定します。
		PNLGetPrivateProfileString( "Common", "PassLevel", "0", szBuf, sizeof( szBuf ), TBSHOOT_INI_PATH );
		PassLevel = atoi( szBuf );
		// $SB54-58にﾛｸﾞｲﾝﾚﾍﾞﾙをｾｯﾄする
		for( int i = 0; i < PASSWORD_MAX; i++ ){
			if( PassLevel > i ) {
				PNLSetCB( pprgGlobal, ( lAdrCB + PANEL_SYSCB_LOGIN_LEVEL1 + i ), 1, nPC );
			} else {
				PNLSetCB( pprgGlobal, ( lAdrCB + PANEL_SYSCB_LOGIN_LEVEL1 + i ), 0, nPC );
			}
		}
	
		// $SW39にﾛｸﾞｲﾝﾚﾍﾞﾙをｾｯﾄする
		pprgGlobal->SetnLoginLevel( PassLevel );
		PNLCnvSWBcdBin( pprgGlobal, TYPE_LOGIN, CNVTYPE_BIN2BCD, &PassLevel );
		PNLSetCWWord( pprgGlobal, ( lAdrCW + PANEL_SYSCW_LOGIN ), PassLevel, nPC );
	
		// ﾛｸﾞｱｳﾄ監視する場合、現在時刻をｾｯﾄしておく
		pprgGlobal->SettsLogoutLastTime();	// ﾛｸﾞｱｳﾄ監視ありか確認し時刻設定
	}

	return true;
}

/**
 トラブルシュータの起動に必要なtbshoot.iniおよびLauncher.datへ情報を書き込む
 
 @param		pprgGlobal	I : I/O:ラン共通構造体
 @param		nPage		I:トラブルシュータ表示画面
	
 @return	bool
	
 @see		PNLPrepareSysPage(),PNLCheckNexError(),

 @note		2010.10.11 [NSV850] NEXトラブルシュータ対応
*/
short PNLSetNexTroubleShooterExecInfo( PPANEL_RUN_GLOBAL pprgGlobal, short nPage )
{
	// 表示中画面番号保存
	PNLSaveUserPage( pprgGlobal );

	// TbShoot.iniへトラブルシュータへ引き継ぐ情報を保存する
	short ret = PNLSaveInfo4TroubleShooter( pprgGlobal, nPage );
	if( ret == 0 ){
		pprgGlobal->set_nEventEndNo( EVENT_ID_SYS_NEX_TROUBLESHOOTER );
		exit_run = 1;
	}

	return ret;
}

/**
 トラブルシュータに必要な情報をTbShoot.cfgを元にTbshoot.iniに書き込む
 
 @param		pprgGlobal	I:ラン共通外部変数
 @param		nPage		I:トラブルシュータ表示画面

 @param		pTbShootCfg I:TbShoot.cfgの情報(グローバルデータ)
 
 @return	short \n
 			-2 : ファイル作成失敗
 			-1 : パラメータ異常
 			0  : 正常終了
 			
 @see		PNLPrepareSysPage
 @note.		2010.09.23 [NSV850]NEXトラブルシュータ化
*/
int PNLSaveInfo4TroubleShooter( PPANEL_RUN_GLOBAL pprgGlobal, short nPage )
{
#ifdef _LINUX
	// TbShoot.ini情報
	INI_INF TbShootIniTable[] = {
		/* 0 */		{ _T("/r0/etc/TbShoot.ini"),	_T(	"Common"),	_T("SystemLang"),	_T("1") },
		/* 1 */		{ _T("/r0/etc/TbShoot.ini"),	_T(	"Common"),	_T("ApplicationLang"),	_T("0") },
		/* 2 */		{ _T("/r0/etc/TbShoot.ini"),	_T(	"Common"),	_T("BindLangFlag"),	_T("0") },
		/* 3 */		{ _T("/r0/etc/TbShoot.ini"),	_T(	"Common"),	_T("LimitOperation"),	_T("0") },
		/* 4 */		{ _T("/r0/etc/TbShoot.ini"),	_T(	"UserPanel"),	_T("PanelID"),	_T("-1") },
		/* 5 */		{ _T("/r0/etc/TbShoot.ini"),	_T(	"UserPanel"),	_T("IPAddress"),	_T("") },
		/* 6 */		{ _T("/r0/etc/TbShoot.ini"),	_T(	"SystemMenu"),	_T("PanelID"),	_T("-1") },
		/* 7 */		{ _T("/r0/etc/TbShoot.ini"),	_T(	"SystemMenu"),	_T("IPAddress"),	_T("") },
		/* 8 */		{ _T("/r0/etc/TbShoot.ini"),	_T(	"Common"),		_T("SW0Value"),		_T("0") },
		/* 9 */		{ _T("/r0/etc/TbShoot.ini"),	_T(	"Common"),		_T("SW10Value"),	_T("0") },
		/* 10 */	{ _T("/r0/etc/TbShoot.ini"),	_T(	"Common"),		_T("PassLevel"),	_T("0") },
		/* 11 */	{ _T("/r0/etc/TbShoot.ini"),	_T(	"Common"),		_T("TimeOut"),	_T("3000") },
		/* 12 */	{ _T("/r0/etc/TbShoot.ini"),	_T(	"Common"),		_T("RetryCount"),	_T("5") },
	};
	short sRet=0;

	if( !pprgGlobal ){ return -1; }

	// TbShoot.cfgが無い場合は起動しない
	char szTemp[64] = {0};
	strcpy( szTemp, TBSHOOT_CFG_FILE );
	if( access( szTemp, 0 ) ){ return -3; }
	
	PROJECT_FILE* pprjfileData = pprgGlobal->getprojectdata();
	TBSHOOT_CONFIG* pTbShootCfg = pprgGlobal->getTbShootCfg();
	TBSHOOT_INI TbShootIni = {0};
	FILE* fpTbShootIni = fopen( TBSHOOT_INI_PATH, "w" );
	if( !fpTbShootIni ){ return -2; }
	
	fclose( fpTbShootIni );
	fpTbShootIni = NULL;

	// パスワード操作制限のチェック
	short nPasslevel = 0;
	if( pprgGlobal->GetnLoginOption() == 0 ) {
		nPasslevel = 0;
	}else{	
		nPasslevel = pprgGlobal->GetnLoginLevel();
	}

	// 再起動後に参照するためパスワードレベルを保持しておく
	TbShootIni.tbshootCommon.PassLevel = nPasslevel;
	if( 0 != pTbShootCfg->limitOperation.numOfOperation ){

		// 異常解除制限
		// ログクリア制限
		// ログ画面切換制限
		// 画面キャプチャ制限
		// CSV保存制限
		/* 操作制限ありのときだけビットを立てるため0で初期化する。 */
		TbShootIni.tbshootCommon.limitOpe = 0;
		unsigned long val = 1; //ビット書込み用変数

		for( int i = 0; i < pTbShootCfg->limitOperation.numOfOperation; i++, val = val << 1 ){
			/*
			 * 操作制限ありの時およびoperationFlagが0xFFのとき(常時操作制限)だけビットを立てる。
			 * なしの場合は0で初期化しているので処理不要。
			 */
			if( pTbShootCfg->limitOperation.operationTable[i].operationFlag > 0 )
			{	// フラグが0以外の時
				if( ( nPasslevel < pTbShootCfg->limitOperation.operationTable[i].operationLevel )					// レベルより小さい認証の場合
				|| 0xFF == pTbShootCfg->limitOperation.operationTable[i].operationFlag								// 常時制限の場合
				|| ( pTbShootCfg->limitOperation.operationTable[i].operationFlag == 1 && ( nPasslevel == 0 ) ) )	// 全レベル制限せずの設定で認証がされてない場合
				{
					TbShootIni.tbshootCommon.limitOpe |= val;
				}
			}
		}
	}

	// 銘板連動情報のチェック
	// 銘版連動はテーブルの数が0であっても、かならず何らかの設定があるはずなので、常時設定を行う。
	{
		long lAdrsCW = 0;
		unsigned short wNum = 0;
		unsigned short wLang = PNLGetCWWord( pprgGlobal, pprgGlobal->getprojectdata()->pnlSystem.lCW + PANEL_SYSCW_LANGOUT, 0 );
		short sNum = wLang;
		sRet = PNLCnvSWBcdBin( pprgGlobal, TYPE_PT, CNVTYPE_BCD2BIN, &sNum );
		switch( sRet ){
		case 0:		/* 変換エラー */
			// 現在の番号とする
			wNum = pprgGlobal->getlanguage();
			PNLCnvSWBcdBin(pprgGlobal, TYPE_PT, CNVTYPE_BIN2BCD, &wNum);
			PNLSetCWWord(pprgGlobal, lAdrsCW + PANEL_SYSCW_LANGOUT, wNum, 0);
			wLang = pprgGlobal->getlanguage();
			break;
		case 1: 	/* 変換成功 */
			if( ( sNum < 0 ) || ( sNum >= pprjfileData->pnlSystem.wLangNum ) ) {
				/* セットされている数値が範囲外の場合	*/
				wNum = pprgGlobal->getlanguage();
				PNLCnvSWBcdBin(pprgGlobal, TYPE_PT, CNVTYPE_BIN2BCD, &wNum);
				PNLSetCWWord(pprgGlobal, lAdrsCW + PANEL_SYSCW_LANGOUT, wNum, 0);
				wLang = pprgGlobal->getlanguage();
			}
			else {
				wLang = (WORD)sNum;
			}
			break;
		}

		// 再起動後に参照するため銘板番号を保持しておく
		TbShootIni.tbshootCommon.sw10Value = wLang;
		
		TbShootIni.tbshootCommon.bindLangFlag = pTbShootCfg->multiLanguage.relatedLangFlag;
		int i = 0;
		for( ; i < pTbShootCfg->multiLanguage.numOfTables; i++ ){
			if( wLang == pTbShootCfg->multiLanguage.langTable[i].userLangId ){
				TbShootIni.tbshootCommon.systemLang = pTbShootCfg->multiLanguage.langTable[i].sysytemLangId;
				TbShootIni.tbshootCommon.userLang =pTbShootCfg->multiLanguage.langTable[i].appFaultLangId;
				break;
			}
		}
		// テーブル上にない場合 @todo 
		if( i >= pTbShootCfg->multiLanguage.numOfTables ){
			TbShootIni.tbshootCommon.systemLang = LANG_ENG;	/* デフォルトコントローラ異常言語は英語 */
			TbShootIni.tbshootCommon.userLang = 0;			/* デフォルトユーザ異常言語は0（Language1） */
		}
		// NSのシステム言語連動設定の場合、NEXの対応する言語に連動する
		if( TbShootIni.tbshootCommon.bindLangFlag ){
			TbShootIni.tbshootCommon.systemLang = wincmn->getnSysLangType();
			// システム言語に従う場合に日本語以外は全て英語に統一する
			if( TbShootIni.tbshootCommon.systemLang > LANG_JPN ){
				TbShootIni.tbshootCommon.systemLang = LANG_ENG;
			}
		}
	}

	// 現在表示中画面番号および起動時画面番号
	char resolution = 0;
	resolution = getResolution();
	unsigned short nCurrentPage = pprgGlobal->getchildrunwindow( 0 )->getcrntpage();
	if( nCurrentPage > IDOL_PANEL_NO ){
		/* システムメニューからの起動。 */
		/* システムメニューの場合は画面は固定。 */
		if( resolution == 'Q' ){
			TbShootIni.systemMenu.panelId = NEX_TS_USER_ERROR_NODE_PAGE_NS5;
		}
		else{
			TbShootIni.systemMenu.panelId = NEX_TS_USER_ERROR_NODE_PAGE;
		}
		/* ユーザ画面側には-1を格納しておく。 */
		TbShootIni.userPanel.panelId = -1;
	}
	else{
		/* ユーザ画面からの起動。 */
		/* RUNのページ番号からGEN3のページ番号を格納する。 */
		unsigned short nTSInitPage = 0;
		switch( nPage ){
		/* NEXトラブルシュータ ユーザ異常画面 */
		case SYS_NEX_TS_USER_ERROR:
			if( resolution == 'Q' ){
				nTSInitPage = NEX_TS_USER_ERROR_PAGE_NS5;
			}
			else{
				nTSInitPage = NEX_TS_USER_ERROR_PAGE;
			}
			break;
		/* NEXトラブルシュータ ユーザログ画面 */
		case SYS_NEX_TS_USER_LOG:
			if( resolution == 'Q' ){
				nTSInitPage = NEX_TS_USER_LOG_PAGE_NS5;
			}
			else{
				nTSInitPage = NEX_TS_USER_LOG_PAGE;
			}
			break;
		/* NEXトラブルシュータ コントロール異常モジュール */
		case SYS_NEX_TS_CTRL_ERROR_MODULE:
			if( resolution == 'Q' ){
				nTSInitPage = NEX_TS_CTRL_ERROR_MODULE_PAGE_NS5;
			}
			else{
				nTSInitPage = NEX_TS_CTRL_ERROR_MODULE_PAGE;
			}
			break;
		/* NEXトラブルシュータ コントローラ異常画面 */
		case SYS_NEX_TS_CTRL_LOG:
			if( resolution == 'Q' ){
				nTSInitPage = NEX_TS_CTRL_LOG_PAGE_NS5;
			}
			else{
				nTSInitPage = NEX_TS_CTRL_LOG_PAGE;
			}
			break;
		/* NEXトラブルシュータ ユーザ異常ノード一覧画面 */
		case SYS_NEX_TS_USER_ERROR_NODE:
			if( resolution == 'Q' ){
				nTSInitPage = NEX_TS_USER_ERROR_NODE_PAGE_NS5;
			}
			else{
				nTSInitPage = NEX_TS_USER_ERROR_NODE_PAGE;
			}
			break;
		default:
			break;
		}
		TbShootIni.userPanel.panelId = nTSInitPage;
		/* システムメニュー側には-1を格納しておく。 */
		TbShootIni.systemMenu.panelId = -1;
	}

	// ホストのIPアドレスを取得する。
	GetNEXHostIPAddress( pprgGlobal, TbShootIni, nCurrentPage, pprgGlobal->getTSConnectHostNo() );

	// 現在の$SW0の値を取得
	WORD cw0Val = PNLGetCWWord( pprgGlobal, CHG_SYSMENU_SW0, 0 );
	unsigned short wNum = 0;
	short sNum = cw0Val;
	sRet = PNLCnvSWBcdBin( pprgGlobal, TYPE_PT, CNVTYPE_BCD2BIN, &sNum );
	switch( sRet ){
	case 0:		/* 変換エラー */
		cw0Val = 0;
		break;
	case 1: 	/* 変換成功 */
		if( ( sNum < 0 ) || ( sNum > PAGE_EXTSHEET_MIN ) ) {
			/* セットされている数値が範囲外の場合	*/
			cw0Val = 0;
		}
		else {
			cw0Val = (WORD)sNum;
		}
		break;
	}

	TbShootIni.tbshootCommon.sw0Value = cw0Val;

	// TbShoot.iniへの書き込み
	BOOL bRet = FALSE;
	char szWork[16*100+16] = {0};
	/* 全起動共通 */
	sprintf( szWork, "%d", TbShootIni.tbshootCommon.systemLang );
	bRet = WritePrivateProfileString(
		TbShootIniTable[0].szSct,
		TbShootIniTable[0].szKey,
		szWork,
		TbShootIniTable[0].szIni
	);
//=============================================================================================
// [NSV3 Porting] <On reset after language change in SysMenu .ini file was getting corrupted >
//=============================================================================================
#ifdef _LINUX
	sync();
#endif/*_LINUX*/
	if( !bRet ){
		return -1;
	}
	sprintf( szWork, "%d", TbShootIni.tbshootCommon.userLang );
	bRet = WritePrivateProfileString(
		TbShootIniTable[1].szSct,
		TbShootIniTable[1].szKey,
		szWork,
		TbShootIniTable[1].szIni
	);
//=============================================================================================
// [NSV3 Porting] <On reset after language chnage in SysMenu .ini file was getting corrupted >
//=============================================================================================
#ifdef _LINUX
	sync();
#endif/*_LINUX*/
	if( !bRet ){
		return -1;
	}
	sprintf( szWork, "%d", TbShootIni.tbshootCommon.bindLangFlag );
	bRet = WritePrivateProfileString(
		TbShootIniTable[2].szSct,
		TbShootIniTable[2].szKey,
		szWork,
		TbShootIniTable[2].szIni
	);
//=============================================================================================
// [NSV3 Porting] <On reset after language chnage in SysMenu .ini file was getting corrupted >
//=============================================================================================
#ifdef _LINUX
	sync();
#endif/*_LINUX*/
	if( !bRet ){
		return -1;
	}
	sprintf( szWork, "%d", TbShootIni.tbshootCommon.limitOpe );
	bRet = WritePrivateProfileString(
		TbShootIniTable[3].szSct,
		TbShootIniTable[3].szKey,
		szWork,
		TbShootIniTable[3].szIni
	);
//=============================================================================================
// [NSV3 Porting] <On reset after language change in SysMenu .ini file was getting corrupted >
//=============================================================================================
#ifdef _LINUX
	sync();
#endif/*_LINUX*/
	if( !bRet ){
		return -1;
	}
	/* ユーザ画面からの起動 */
	sprintf( szWork, "%d",TbShootIni.userPanel.panelId );
	bRet = WritePrivateProfileString(
		TbShootIniTable[4].szSct,
		TbShootIniTable[4].szKey,
		szWork,
		TbShootIniTable[4].szIni
	);
//=============================================================================================
// [NSV3 Porting] <On reset after language change in SysMenu .ini file was getting corrupted >
//=============================================================================================
#ifdef _LINUX
	sync();
#endif/*_LINUX*/
	if( !bRet ){
		return -1;
	}
	sprintf( szWork, "%s", TbShootIni.userPanel.ipAddress );
	bRet = WritePrivateProfileString(
		TbShootIniTable[5].szSct,
		TbShootIniTable[5].szKey,
		szWork,
		TbShootIniTable[5].szIni
	);
//=============================================================================================
// [NSV3 Porting] <On reset after language change in SysMenu .ini file was getting corrupted >
//=============================================================================================
#ifdef _LINUX
	sync();
#endif/*_LINUX*/
	if( !bRet ){
		return -1;
	}
	/* システムメニューからの起動 */
	sprintf( szWork, "%d", TbShootIni.systemMenu.panelId );
	bRet = WritePrivateProfileString(
		TbShootIniTable[6].szSct,
		TbShootIniTable[6].szKey,
		szWork,
		TbShootIniTable[6].szIni
	);
//=============================================================================================
// [NSV3 Porting] <On reset after language change in SysMenu .ini file was getting corrupted >
//=============================================================================================
#ifdef _LINUX
	sync();
#endif/*_LINUX*/
	if( !bRet ){
		return -1;
	}
	sprintf( szWork, "%s", TbShootIni.systemMenu.ipAddress );
	bRet = WritePrivateProfileString(
		TbShootIniTable[7].szSct,
		TbShootIniTable[7].szKey,
		szWork,
		TbShootIniTable[7].szIni
	);
//=============================================================================================
// [NSV3 Porting] <On reset after language change in SysMenu .ini file was getting corrupted >
//=============================================================================================
#ifdef _LINUX
	sync();
#endif/*_LINUX*/
	if( !bRet ){
		return -1;
	}
	sprintf( szWork, "%d", TbShootIni.tbshootCommon.sw0Value );	
	bRet = WritePrivateProfileString(
		TbShootIniTable[8].szSct,
		TbShootIniTable[8].szKey,
		szWork,
		TbShootIniTable[8].szIni
	);
//=============================================================================================
// [NSV3 Porting] <On reset after language change in SysMenu .ini file was getting corrupted >
//=============================================================================================
#ifdef _LINUX
	sync();
#endif/*_LINUX*/
	if( !bRet ){
		return -1;
	}
	sprintf( szWork, "%d", TbShootIni.tbshootCommon.sw10Value );	
	bRet = WritePrivateProfileString(
		TbShootIniTable[9].szSct,
		TbShootIniTable[9].szKey,
		szWork,
		TbShootIniTable[9].szIni
	);
//=============================================================================================
// [NSV3 Porting] <On reset after language change in SysMenu .ini file was getting corrupted >
//=============================================================================================
#ifdef _LINUX
	sync();
#endif/*_LINUX*/
	if( !bRet ){
		return -1;
	}
	sprintf( szWork, "%d", TbShootIni.tbshootCommon.PassLevel );	
	bRet = WritePrivateProfileString(
		TbShootIniTable[10].szSct,
		TbShootIniTable[10].szKey,
		szWork,
		TbShootIniTable[10].szIni
	);
//=============================================================================================
// [NSV3 Porting] <On reset after language change in SysMenu .ini file was getting corrupted >
//=============================================================================================
#ifdef _LINUX
	sync();
#endif/*_LINUX*/
	if( !bRet ){
		return -1;
	}

	// タイムアウトとリトライを取得しセットする。
	int	tsTimeOut=0;
	int	tsRetryCount=0;
	sRet=getTimeOutAndRetryCount(pprgGlobal,&tsTimeOut,&tsRetryCount,nCurrentPage);
	if(sRet<0)
	{	// タイムアウトが取得できなかった場合
		// iniファイルに書き込まずに戻る。
		return -1;
	}

	// タイムアウトの書き込み。
	sprintf( szWork, "%d", tsTimeOut );	
	bRet = WritePrivateProfileString(
		TbShootIniTable[11].szSct,
		TbShootIniTable[11].szKey,
		szWork,
		TbShootIniTable[11].szIni
	);
//=============================================================================================
// [NSV3 Porting] <On reset after language change in SysMenu .ini file was getting corrupted >
//=============================================================================================
#ifdef _LINUX
	sync();
#endif/*_LINUX*/
	if( !bRet ){
		return -1;
	}
	// リトライ回数の書き込み。
	sprintf( szWork, "%d", tsRetryCount );	
	bRet = WritePrivateProfileString(
		TbShootIniTable[12].szSct,
		TbShootIniTable[12].szKey,
		szWork,
		TbShootIniTable[12].szIni
	);
//=============================================================================================
// [NSV3 Porting] <On reset after language change in SysMenu .ini file was getting corrupted >
//=============================================================================================
#ifdef _LINUX
	sync();
#endif/*_LINUX*/
	if( !bRet ){
		return -1;
	}

#endif

	return NO_ERROR;
}
