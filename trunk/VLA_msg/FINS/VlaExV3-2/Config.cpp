// ============================================================================
// @(h) Config.cpp        ver 1.05 ( '00.10.10 S.Nakata )
// @(h) Config.cpp        ver 1.04 ( '00.10.04 kimura nakamura )
// @(h) Config.cpp        ver 1.03 ( '00.10.02 S.Nakata )
// @(h) Config.cpp        ver 1.02 ( '00.09.05 S.Nakata )
// @(h) Config.cpp        ver 1.01 ( '00.09.04 S.Nakata )
// @(h) Config.cpp        ver 1.00 ( '95.08.23 ILC )

// @(s)
//  Communication Manager環境ファイル読み出し
//

// 修正履歴: 00/09/06 ｽｸﾘｰﾝｾｰﾊﾞ復帰処理でﾊﾞｯｸﾗｲﾄ点灯するように修正
// 修正履歴: 00/09/04 ＥＭのバンク８～Ｃに割り付けた場合、ＣＩＯに変更されてしまう不具合修正
// 修正履歴: 00/10/02 $SB/$SWでチャネル種別仕様変更についきデバイスタイプ変換関数追加
// 修正履歴: 00/10/04 ポップアップ位置取得時キャスト処理追加 
// 修正履歴: 00/10/04 2000.10.4 S.Nakamura 稼動状況はここでは処理しない、SBSW更新処理で処理するため削除 
// 修正履歴: 00/10/10 ﾁｬﾈﾙ種別からﾃﾞﾊﾞｲｽﾀｲﾌﾟに変換する関数追加
// 修正履歴: 00/10/23 SYSTEM.INI読み込みタイミングを変更
// 修正履歴: 00/12/08 ﾍﾟｰｼﾞﾀｲﾑｱｳﾄ値をmsec単位に変更
// 修正履歴: 02/12/13 defineを使用するように変更	*A*
// Date: 2018-08-22 ver 2.01 [NSV3 Porting]: Agiliad

//#define _DEBUG

/********************************************************************
*																	*
*																	*
*	Communication Manager環境ファイル読み出し						*
*																	*
*																	*
*												H.Fuke '95.08.23～	*
********************************************************************/
/* FinsGatewayインクルード */

#define	 _OPT_PROTOS
#include "VlaCommonInclude.h"

#include "VLC_WIN.h"
#include "VLCM.h"
#include "C200com.h"
#include "ComuConf.h"

/*[NS] 2014.09.16 パスワードの間接指定対応*/
#include "ConfigData.h"
#include "apt2api.h"


#ifdef DMALLOC
#include "dmalloc.h"
#endif

#define bin_to_bcd(n) ((((u_int16)(n) / (u_int16)10) << 4)\
         + (((u_int16)(n) % (u_int16)10) & 0x0F))

/****************************************************************************/
/*	外部参照定義変数														*/
/****************************************************************************/
extern PPANEL_RUN_GLOBAL pprgGlobalData;	/* アプリケーション共通外部変数	*/
extern COMMON_DATA 		*wincmn;			/* OS-9専用共通データモジュール	*/

extern 	CM_GLOBALS 		*pcmg;				/* CM用ｸﾞﾛｰﾊﾞﾙ構造体			*/
extern 	C200HCM_GLOBALS *pC200Hg;			/* C200H用ｸﾞﾛｰﾊﾞﾙ構造体			*/

/****************************************************************************/
/*	関数定義																*/
/****************************************************************************/
extern int	 PNLLDGetSysAddress(PPANEL_RUN_GLOBAL pprgGlobal,
							char *pcDev, short nType,short nFlag );
extern short GetMemLinkInfo( void );
extern int	 GetIniData(INI_INF	IniInf,char	*pData);
extern short GetSerialA(char *pBuff);
extern short GetSerialB(char *pBuff);
extern int HexUnDump( LPSTR lpszDump, void* pData, int nLength );/*[NS] 2014.09.16 パスワードの間接指定対応*/

/****************************************************************************/
/*	ローカル変数定義														*/
/****************************************************************************/	

/*
[Initial]
InitWait=2
TouchSound=ON
Buzzer=OFF
BackLight=Mid
[ScreenSaver]
Mode=ScreenOFF
Time=1
*/

/*[NSV700M]ﾗﾀﾞｰﾓﾆﾀ強化用に新規作成*/
INI_INF	Configuration_Info[] = {
	{ "/fr0/etc/ptsetting.ini",	"LadrMon",	"ConfirmMessage",	"0"},			//[NSV3 Porting]: temp change
};


/////////////////////////////////////////////////////////////////////////////
/**
 * System.iniファイルから値取得する関数 \n
 * /fr0/etc/system.iniから指定した番号に該当するキーから値を取得し返す\n
 * キーアサイン定義は、sys_keyに定義。
 * @param int nkey \n
 *         I: 取得する値のsys_keyアサイン番号
 *
 * @return	int 値
 *
 * @see ReadConfig
 * @note 	NSV70:ｽｸﾘｰﾝｾｰﾊﾞ禁止ﾋﾞｯﾄ($DB53)の対応を追加
 * @note	2005.12.02 [NSV660] ﾛｸﾞｲﾝ機能取得用を追加。
 *
 * @todo1.	2006.09.13	[NSV670] NT互換標準化対応
 * @todo2.	2007.04.21	[NSV700] $SW40用ｱﾗｰﾑｸﾘｱｵﾌﾟｼｮﾝBCD/BIN追加
 * @todo 3.	2008.09.11	[NSV810]ｼｽﾃﾑﾒﾆｭｰXGA化追加仕様　外部調光対応
 *
 */
long GetSystemInitValue( int nkey )
{
	char szBuf[256] = {0};
//==========================================================
//[NSV3 Porting]: code changes to read 200 level of brightness
//==========================================================
#ifdef _LINUX
	if(nkey == 200){
		GetPrivateProfileString(
						"PTSetting",				/*in :section,*/
						"Brightness200",			/*in :entry,*/
						"0",						/*in :defaultString,*/
						szBuf,						/*out:userbuf,*/
						256,						/*in :userbuflen,*/
						"/fr0/etc/ptsetting.ini"	/*in :filename*/
						);
	}
	else{
#endif
//@@@@@@@@	
		GetPrivateProfileString(
					sys_key[nkey].szKey1,	/*in :section,*/
					sys_key[nkey].szKey2,	/*in :entry,*/
					sys_key[nkey].szDefault,/*in :defaultString,*/
					szBuf,					/*out:userbuf,*/
					256,					/*in :userbuflen,*/
					SYSTEM_INI_FILE			/*in :filename*/
					);
#ifdef _LINUX
		}
#endif
	RemoveExtraR(szBuf);		//[NSV3 Porting]: to remove extra '\r' from buffer
	TRACE0(("GetInitWait(%s),nkey(%d)[%s,%s],default[%s],"
			"GetSystemInitValue=%s\n",
			SYSTEM_INI_FILE, nkey, sys_key[nkey].szKey1, sys_key[nkey].szKey2,
			sys_key[nkey].szDefault, szBuf));
	switch(nkey){
	case 0:
		if ( !strcmp(szBuf,"ON") ) return(1);
		else				  	   return(0);
		break;
	case 1:
		if ( !strcmp(szBuf,"ON") )    return(2);
		else
		if ( !strcmp(szBuf,"ERRON") ) return(1);
		else					      return(0);
		break;
		break;
	case 2:
		if ( !strcmp(szBuf,"High") )	return(0);	/*高輝度*/
		else
		if ( !strcmp(szBuf,"Mid") )		return(1);	/*中輝度*/
		/*todo 3. [NSV810]外部調光対応*/
		else
		if ( !strcmp(szBuf,"Out") )		return(3);	/*外部調光*/
		else							return(2);	/*低輝度("Low")*/
		break;
	case 3:
		if ( !strcmp(szBuf,"None") ) return(0);
		else						 return(1);
		break;
	case 4:	/* スクリーンセーバーのとき秒に直す */
		return( (long)( (atol(szBuf)*60)) );
	case 15:
	case 16:
	case 17:
	case 18:
	case 19:
	case 20:
	case 21:
	case 23: // 2003.04.09 add 
	case 24: // [NSV6]2003.04.09 add 
	case 26: // 2004-04-27	NSV6 BCD／バイナリフラグ追加	26-33
	case 27:
	case 28:
	case 29:
	case 30:
	case 31:
	case 32:
	case 33:
	case 34: // NSV65:ﾃﾞｰﾀﾌﾞﾛｯｸ操作結果(ｴﾗｰ番号)

/// todo1.	2006.09.13	[NSV670] NT互換標準化対応
/// Ver6.606ではNT互換は対応していないが、インデックスがずれるのでいれておく
	case 42: // NT互換

/// 2006.09.27	[NSV670]シリアル起動改善
	case 43:
		// 2007.04.13 統合優先順位
	case 44:

		return( (long)( (atol(szBuf))) );
	case 35: // [WinRun] システム言語
#ifndef _LINUX
		lValue = _ttol(szBuf);
		if(( lValue != RUN_SYS_LANG_JPN )&&( lValue != RUN_SYS_LANG_ENG )){
			lValue = _ttol( sys_key[35].szDefault );
		}
		return lValue;
#endif
	case 25:
	case 36:
	case 37:
	case 38:
	case 39:
	case 40:
	case 41:
	case 45:	// todo 2. [NSV700] $SW40のBCD/BIN取得
	case 46:	// NSV8 タグ照合時メッセージ表示フラグ取得
	case 47:	// NSV841 NS5LEDバックライト 32段階輝度値
//=================================================
//NSv3 porting : for 200 level brightness
//=================================================
#ifdef _LINUX
	case 200:
#endif
		return( (short)( (atol(szBuf))) );
	default:
		if ( !strcmp(szBuf,"False") ) return(0);
		else						  return(1);
		break;
	}
}

/* ======================================================================== */
/**
 * INIﾌｧｲﾙ情報ﾃｰﾌﾞﾙに指定されているINIﾌｧｲﾙから情報を取得する関数\n
 *
 * @param	INI_INF	ProInf	I:IniFile取得用情報
 * @param	char		*pvData	O:読み込み値
 *
 * @return	なし
 *
 * @see PNLReadConfig() 
 *
 * @note	2008.01.19 [NSV700M]ﾗﾀﾞｰﾓﾆﾀ強化用に新規作成 \n
 *			読み込み値を格納するバッファのサイズはチェックしないので
 *			サイズ不足の時は致命的なエラーが発生する
*/
void GetOtherIniFileData(INI_INF IniInf, char *pszData)
{
	DWORD			dwLen = 0;
	char			cWk[STRING_MAX] = {0};
	// iniファイルの読み込み
	dwLen = GetPrivateProfileString( IniInf.szSct,
									 IniInf.szKey,
									 IniInf.szDef,
									 cWk,
									 sizeof(cWk),
									 IniInf.szIni);
	RemoveExtraR(cWk);		//[NSV3 Porting]: to remove extra '\r' from buffer
	strcpy(pszData, cWk);
}

/*[NS] 2014.09.16 パスワードの間接指定対応*/
extern void cpy_LOCAL_DEVICE( void *pTo, void *pFrom );
extern void cpy_ADDRESS_NUM( void *pTo, void *pFrom );
/**
 * PNLGetIndirectPWConfig \n
 * System.iniからパスワード間接指定情報を取得する \n
 *
 * @param	PPANEL_RUN_GLOBAL	pprgGlobal	I:ラン共通外部変数
 * @param	TCHAR	*pszProjectPath \n
 *					I:プロジェクトフォルダの絶対パス \n
 *
 * @return	BOOL	正常時はTRUEを返す \n
 *					不正時はFALSEを返す \n
 */
BOOL PNLGetIndirectPWConfig(PPANEL_RUN_GLOBAL pprgGlobal){
	int			nkey					= 48;
	WORD 		wLevel					= 0;
	PANEL_INDIRECT_PASSWORD_INFO		paddIndirectPWInfo	= {0};
	ADDRESS_NUM							addAddressNumTmp	= {0};
	char szBuf[256] = {0};

//間接指定パスワードのレベルを取得
// パラメータチェック
	if(( nkey < 0 )||( nkey > sizeof( sys_key )/sizeof( sys_key[0] ) )){
		return FALSE;
	}
	GetPrivateProfileString(
					sys_key[nkey].szKey1,	/*in :section,*/
					sys_key[nkey].szKey2,	/*in :entry,*/
					sys_key[nkey].szDefault,/*in :defaultString,*/
					szBuf,					/*out:userbuf,*/
					256,					/*in :userbuflen,*/
					SYSTEM_INI_FILE			/*in :filename*/
					);
	RemoveExtraR(szBuf);		//[NSV3 Porting]: to remove extra '\r' from buffer
	TRACE0(("GetInitWait(%s),nkey(%d)[%s,%s],default[%s],"
				"GetSystemInitValue=%s\n",
				SYSTEM_INI_FILE, nkey, sys_key[nkey].szKey1, sys_key[nkey].szKey2,
				sys_key[nkey].szDefault, szBuf));

	wLevel = (WORD)atol(szBuf);
	if( wLevel > 5 || wLevel < 1 ){
		return FALSE;
		//wLevel = (WORD)atol(sys_key[nkey].szDefault);
	}
	paddIndirectPWInfo.wLevel = wLevel;

//間接指定パスワードのアドレスを取得
#ifdef _OS9000
		memset(szBuf, 0x00, 256);
#else /* _OS9000 */
		memset(szBuf, 0x00, _MAX_PATH+1);
#endif /* _OS9000 */
		nkey = 49;
		// パラメータチェック
		if(( nkey < 0 )||( nkey > sizeof( sys_key )/sizeof( sys_key[0] ) )){
			return FALSE;
		}

		GetPrivateProfileString(
						sys_key[nkey].szKey1,	/*in :section,*/
						sys_key[nkey].szKey2,	/*in :entry,*/
						sys_key[nkey].szDefault,/*in :defaultString,*/
						szBuf,					/*out:userbuf,*/
						256,					/*in :userbuflen,*/
						SYSTEM_INI_FILE			/*in :filename*/
						);
		RemoveExtraR(szBuf);		//[NSV3 Porting]: to remove extra '\r' from buffer
		TRACE0(("GetInitWait(%s),nkey(%d)[%s,%s],default[%s],"
				"GetSystemInitValue=%s\n",
				SYSTEM_INI_FILE, nkey, sys_key[nkey].szKey1, sys_key[nkey].szKey2,
				sys_key[nkey].szDefault, szBuf));

		/*通信アドレスダンプデータを変換*/
	    int nReadByteCount = HexUnDump(szBuf, (void *)(&(addAddressNumTmp)), sizeof(ADDRESS_NUM));
#ifdef SH_4
   cpy_ADDRESS_NUM(&(paddIndirectPWInfo.addrIndirectPassword),(void *)(ADDRESS_NUM*)(&(addAddressNumTmp)) );
#else
	memcpy(&(paddIndirectPWInfo.addrIndirectPassword), (void *)(&(addAddressNumTmp)), sizeof(ADDRESS_NUM));
#endif /* SH_4 */
#ifdef CPU_BIGEND
		IPSSChgEndianAdr((ADDRESS_NUM *)(&(paddIndirectPWInfo.addrIndirectPassword)));
#endif /* CPU_BIGEND */
	pprgGlobal->setIndirectPWInfo(&(paddIndirectPWInfo));
	
	return TRUE;

}


/* ======================================================================== */
/**
 * INIﾌｧｲﾙ情報ﾃｰﾌﾞﾙに指定されているINIﾌｧｲﾙに、ﾃﾞﾌｫﾙﾄ情報を書き込む関数\n
 *
 * @param	INI_INF	ProInf	I:IniFile取得用情報
 *
 * @return	なし
 *
 * @see PNLReadConfig() 
 *
 * @note	2008.01.19 [NSV700M]ﾗﾀﾞｰﾓﾆﾀ強化用に新規作成 \n
*/
void SetOtherIniFileDefData(INI_INF IniInf)
{
	DWORD			dwLen = 0;
	// iniファイルの書込み
	dwLen = WritePrivateProfileString( IniInf.szSct,
									   IniInf.szKey,
									   IniInf.szDef,
									   IniInf.szIni);
}

/* ======================================================================== */
/**
 * 初期情報をiniファイルから取得する関数\n
 * NSV5:wincmnに追加したスクリーンセーバの設定状態を保持するメンバをセットする
 *
 * @param	PPANEL_RUN_GLOBAL	pprgGlobal	I:ラン共通外部変数
 *
 * @return short		 ０固定
 *
 * @see InitCom() 
 * @todo 1. 2006.01.19 [NSJ654] 温調接続でﾘﾄﾗｲ回数が5回以下のときは5回にする \n
 * @todo 2.	2006.09.16 [NSV670] NT互換標準化対応 NT互換設定 \n
 * @todo 3. 2006.11.07 [NSV660C]時刻合わせ情報を取得する
 * @todo 4.	2007.04.13 [NSV700]CJK統合漢字優先順位 \n
 * @todo 5.	2007.10.02 [NSV700A]日本電産ｷｮｰﾘ向けｽｸﾘｰﾝｾｰﾊﾞ間接指定対応 \n
 * @todo 6.	2007.12.21 [NSV710]日本電産ｷｮｰﾘ向け\n
 * @todo 7.	2008.01.19 [NSV700M]ﾗﾀﾞｰﾓﾆﾀ強化 \n
 * @todo 8.	2008.11.03 [NSV820]日圧向け個別対応 \n
 * @todo 9. 2014.09.16 [WinRun] パスワードの間接指定対応
 * @note	2005.12.02 [NSV660] ﾛｸﾞｲﾝ機能取得用を追加。\n
*/
short PNLReadConfig(PPANEL_RUN_GLOBAL pprgGlobal)
{
	/* [NS] 2014.09.16 パスワードの間接指定対応 */
	if(PNLGetIndirectPWConfig(pprgGlobal) == FALSE){
		wincmn->setpwFlag(0);
	}else {
		wincmn->setpwFlag(1);
	}

	/*
	/// 各種システム設定 ( EntrySbSwMapから移動 2000.10.23 )
	*/
	/* タッチON */
	wincmn->setfTouchSound( (BOOL)GetSystemInitValue( 0 ) );
	/* ブザーON */
	wincmn->setnBuzzer( (BOOL)GetSystemInitValue( 1 ) );
	/* スクリーンセーバ */
	wincmn->setfScreenSaver( GetSystemInitValue( 3 ) );
	time( wincmn->getpStartTime() );
	wincmn->setlScreenSavrTime( GetSystemInitValue( 4 ) );
	/* NSV5:起動時のｽｸﾘｰﾝｾｰﾊﾞ設定を保持しておく */
	wincmn->setfScreenSaverType( wincmn->getfScreenSaver() );
	/* NSV8 タグ照合時のメッセージ表示モード */
	wincmn->setTagCheckMode( GetSystemInitValue( 46 ) );

	/* todo 5. [NSV700A]SYSTEM.INIのｽｸﾘｰﾝｾｰﾊﾞ間接指定情報取得 */
	if( wincmn->getlScreenSavrTime() < 60 ) { wincmn->setlScreenSavrTime( 60 ); } 
	PNLGetScreenSaverTimeConfig( pprgGlobal );

	/*todo 6. [NSV710]SYSTEM.INIのﾀｯﾁｽｲｯﾁ排他制御ﾌﾗｸﾞ間接指定情報取得*/
	PNLGetTouchCtrlConfig(pprgGlobal);

	/* todo 8. [NSV820]SYSTEM.INIの制御用ビットのアドレス情報取得 */
	PNLGetLoggingCtrlBitConfig(pprgGlobal);

	/*****	SMEMリトライは0-10000				*****/
	pcmg->sSMemRetry = (SHORT)max(pcmg->sSMemRetry, 0);
	pcmg->sSMemRetry = (SHORT)min(pcmg->sSMemRetry, 10000);
	
	/*****	CMIDは1-16							*****/
	pcmg->vopP.lCmId = max(pcmg->vopP.lCmId, 1);
	pcmg->vopP.lCmId = min(pcmg->vopP.lCmId, MAX_CM_ID);
	
	/*****	MAP表示フラグ0-1					*****/
	pcmg->sMapRep = (SHORT)max(pcmg->sMapRep, 0);
	pcmg->sMapRep = (SHORT)min(pcmg->sMapRep, 1);
	
	/*****	時間表示間隔0-3600					*****/
	pcmg->sTimeRep = (SHORT)max(pcmg->sTimeRep, 0);
	pcmg->sTimeRep = (SHORT)min(pcmg->sTimeRep, 3600);
	
	/*****	バッファサイズは1024-256*1024		*****/
	pcmg->vopP.lRxMsgBsize = max(pcmg->vopP.lRxMsgBsize, 1024);
	pcmg->vopP.lRxMsgBsize = min(pcmg->vopP.lRxMsgBsize, (MAX_MSG_BUF*1024L));
	
	/*****										*****/
	pcmg->lSemTime = max(pcmg->lSemTime, -1);
	pcmg->lSemTime = min(pcmg->lSemTime, 100000);
	
	/*****							*****/
	/*****	ユーザに通知			*****/
	/*****							*****/
	
	DPrintf(20);
	DPrintf(16, pcmg->vopP.szName);
	DPrintf(17, pcmg->vopP.lCmId);
	DPrintf(18, pcmg->sSMemRetry);
	
	// ＣＭＩＤに基づき、エラーセットデバイス・終了指示デバイス番号をセット 
									/*	エラー時、ＯＮするビット		*/
	pcmg->sErrSetDev.ulSBNo=(ULONG)(ERROR_SB_DEVICE+(pcmg->vopP.lCmId-1)*2);
									/*	エラー時、エラー番号格納ワード	*/
	pcmg->sErrSetDev.ulSWNo=(ULONG)(ERROR_SW_DEVICE+(pcmg->vopP.lCmId-1)*2);
									/*	全体終了指示デバイス			*/
	pcmg->ulQuitSBNo=(ULONG)(pcmg->sErrSetDev.ulSBNo+1);
	
	/// Msglog表示用オプション
	pcmg->sDebug2 = (short)GetSystemInitValue( 22 );	//[NSV3 Porting]

	/// 2003.04.09 add by 書き込みリトライMAX用オプション
	pcmg->lMaxRetryNum = GetSystemInitValue( 23 );

	wincmn->setfAutoRevert( GetSystemInitValue( 5 ) );
	pcmg->AutoRevert 		= wincmn->getfAutoRevert();	/* 自動復帰 */
	pcmg->ScreenTimeOut	  	= (short)GetSystemInitValue( 16 );	/*	画面切替えﾀｲﾑｱｳﾄ */	//[NSV3 Porting]

	/* 00.12.08 add by Nakata 画面切替えﾀｲﾑｱｳﾄ使用するように変更し、値をmsec単位にする */
	if ( pcmg->ScreenTimeOut == 0 ) {
		pcmg->ScreenTimeOut = 1000;			/* 0秒は、1秒にしておく(msec)	*/
	} else {
		pcmg->ScreenTimeOut *= 1000;		/* msec単位にする				*/
	}
	pC200Hg->lTimeOut 		= pcmg->TimeOut = (short)GetSystemInitValue( 17 )*1000;	/* mesc単位 */	//[NSV3 Porting]
	pC200Hg->sRetry 		= pcmg->RetryCnt  = (short)GetSystemInitValue( 18 );		/* ﾘﾄﾗｲ回数	*/	//[NSV3 Porting]

	/// メモリリンク: ﾒﾓﾘﾘﾝｸ用通信設定条件取得 2003.5.9
	GetMemLinkInfo();

	///NSV6 ﾒﾓﾘｶｰﾄﾞ残容量警告
	pprgGlobal->SetCFRemainSize( GetSystemInitValue( 25 ) );

	/// todo 1. [NSJ654] 温調接続があり、ﾘﾄﾗｲ回数が3回以下の場合ﾘﾄﾗｲ回数を3回にする
	if( pC200Hg->sRetry<THERMO_DEF_RETRY_TIMES ) {
		char 	szBuf[256],cRcv[128];
		// シリアルポートA接続が温調？
		GetIniData(CmuIni[0], cRcv);
		if( GetSerialA(cRcv) == PRT_THERMO || GetSerialB(cRcv) == PRT_THERMO) {
			pC200Hg->sRetry = pcmg->RetryCnt = THERMO_DEF_RETRY_TIMES;
		}
	}

	/// 2005.12.02 [NSV660] ログイン機能定義取得 37-41
	pprgGlobal->SetnLoginOption( GetSystemInitValue( 37 ) );
	if( GetSystemInitValue( 38 ) ) {	// ﾛｸﾞｱｳﾄ設定有無で判断
		pprgGlobal->SetnLogoutTime( GetSystemInitValue( 39 ) );
	} else {
		pprgGlobal->SetnLogoutTime( 0 );
	}
	pprgGlobal->SetnLogoutChangeScreen( GetSystemInitValue( 40 ) );
	pprgGlobal->SetnLogoutChangeScreenNo( GetSystemInitValue( 41 ) );
	if( pprgGlobal->GetnLogoutTime()>0 ) {	// ﾛｸﾞｱｳﾄ監視ありか確認
		pprgGlobal->SettsLogoutLastTime();
	} else {
		pprgGlobal->CleartsLogoutLastTime();
	}

	///todo.2 2006.09.16 [NSV670] NT互換標準化対応 NT互換設定 42
	pprgGlobal->setntcompatible( (short)GetSystemInitValue( 42 ) );	//[NSV3 Porting]
	
	/// 2006.09.27	[NSV670]シリアル起動改善
	int nWork;
	char szBuf[256] = {0};
	nWork = GetSystemInitValue(43);
	pprgGlobal->setSerialInclusive(nWork);
	pprgGlobal->setIsHLK(0);
	if(nWork == 1){
		GetPrivateProfileString("HOST2", "Protocol", "-1", szBuf, 256, "/fr0/etc/HostTable.ini");
		RemoveExtraR(szBuf);		//[NSV3 Porting]: to remove extra '\r' from buffer
		nWork = atoi(szBuf);
		if(nWork == 6){	// 上位リンク
			pprgGlobal->setIsHLK(1);
		} 
		GetPrivateProfileString("HOST3", "Protocol", "-1", szBuf, 256, "/fr0/etc/HostTable.ini");
		RemoveExtraR(szBuf);		//[NSV3 Porting]: to remove extra '\r' from buffer
		nWork = atoi(szBuf);
		if(nWork == 6){	// 上位リンク
			pprgGlobal->setIsHLK(1);
		} 
	}

	// todo 3.
	//PNLGetConfigSetTime( pprgGlobal );

	// todo 4. 2007.04.13 
	int n = GetSystemInitValue( 44 );
	pprgGlobal->setCJKPrior( (short)GetSystemInitValue( 44 ) );
	// 優先順位をセットしておく
	ext_txt_set_cjk_priority( ( ext_txt_cjk_priority_t )n );
	
	/*todo 7. [NSV700M]INIﾌｧｲﾙ読み込み追加*/
	for (int i = 0; i < ConfigInf_Max; i++) {
		char	szDataBuf[STRING_MAX] = {0};
		char	cResolution = 0;
		short	nVal = 0;
		/*INIﾌｧｲﾙ読み込み*/
		GetOtherIniFileData(Configuration_Info[i], szDataBuf);
		/*設定によりﾃﾞｰﾀ変換*/
		switch (i) {
		case ConfigInf_LadrMon:				/*ﾗﾀﾞｰﾓﾆﾀ起動確認ﾒｯｾｰｼﾞ表示ﾌﾗｸﾞ*/
			nVal = atoi(szDataBuf);
			/*設定が表示ありの場合、解像度をﾁｪｯｸ*/
#ifdef NB_V1
			{
#endif
			char	cResolution = getResolution();
			if ((cResolution == 'Q') && (nVal != 0)) {		/* QVGA(NS5)の場合かつnValが0でない場合（nValが0の場合はわざわざ0を書き込む必要はない＝書込みの頻度を減らしてCFを壊す可能性を下げる。）*/
															/* ただし、default値で0になっているケースもあるので、PTSetting.iniから値を読み出す時のdefault値は常に0であること。 */
				/*ﾌﾗｸﾞを強制OFF*/
				nVal = 0;
				/*INIﾌｧｲﾙを0初期化*/
				SetOtherIniFileDefData(Configuration_Info[i]);
			}
#ifdef NB_V1
			}
#endif
			pprgGlobal->setnLdrMonChange(nVal);
			break;
		default:
			break;
		}
	}

	return(0);
}

/* ======================================================================== */
/**
 * 指定した言語用リソースデータモジュールをロードする関数です。
 * @param	void*		pHandle \n
 *			I : 部品ハンドル \n
 * @param int nLangType \n
 *         I: 言語番号(0=日本語/1=英語/2=中国語)
 * @return	short			0：言語番号エラー 1:正常
 * @note	2006.07.08 [NSV670] 新規作成 \n
 */
extern PPANEL_RUN_GLOBAL	pprgGlobalData;		//	アプリケーション共通外部変数
short IPSSSetLangResource( void* pHandle, int nLangType )
{
	PPANEL_RUN_GLOBAL pprgGlobal;
#ifdef _DEBUG
printf("IPSSSetLangResource pHandle[%p],nLangType[%d]",pHandle,nLangType);
#endif
	if( !pHandle )	{ 
		pprgGlobal = pprgGlobalData;
	} else {
		pprgGlobal = ( ( PPANEL_USER_DLL )pHandle )->getprgGlobal();
	}

	return PNLSetLangResource( pprgGlobal, nLangType ) ;

}

short PNLSetLangResource( PPANEL_RUN_GLOBAL pprgGlobal, int nLangType )
{

#ifdef _DEBUG
printf(" PNLSetLangResource getnSysLangType[%d]\n",wincmn->getnSysLangType());
#endif
	if( wincmn->getnSysLangType() != nLangType ) {
		/// 現在のリソース情報（データモジュール、ロードモジュール）を開放する
		UnLoadMultLangResource( pprgGlobal->getresourceinstance() );
		/// 指定されたリソース情報（データモジュール、ロードモジュール）をロードする
		pprgGlobal->setresourceinstance( LoadMultLangResource( nLangType ) );
		if(!pprgGlobal->getresourceinstance()){
			return FALSE;
		}
		wincmn->setresourceinstance( pprgGlobal->getresourceinstance() );
		wincmn->setnSysLangType(nLangType);
	}
	return TRUE;

}

/********************************************************************
*																	*
*	待機時間取得        											*
*																	*
*	return       0:正常      										*
*			その他:エラー											*
*																	*
********************************************************************/
DWORD GetInitWait(void)
{
	char szBuf[256];
	long lWaitTime = 0L;

//@@@@@@@@	
	GetPrivateProfileString(
					"Initial",			/*in :section,*/
					"InitWait",			/*in :entry,*/
					"5",				/*in :defaultString,*/
					szBuf,				/*out:userbuf,*/
					256,				/*in :userbuflen,*/
					SYSTEM_INI_FILE		/*in :filename*/
					);
	RemoveExtraR(szBuf);		//[NSV3 Porting]: to remove extra '\r' from buffer
	TRACE0(("GetInitWait InitWait=%s\n", szBuf));

// 00/08/31 mod by naka (S) : 有効にする
	/* 2001.06.16 mod by S.Nakata(S) 
	/// RUNの待ち時間に変な値が入っていたら10秒にしておく
	*/
	lWaitTime 	= (long)atol(szBuf);
	if(lWaitTime < MIN_RUN_WAIT_TIME || lWaitTime > MAX_RUN_WAIT_TIME ) {
		lWaitTime = MAX_RUN_WAIT_TIME;
	}
	return( (DWORD)(lWaitTime*1000) );
	/* 2001.06.16 mod by S.Nakata(E) */
}

/*--------------------------------------------------------------------------
//
//  機能     : リトライ用設定値取得関数
//  
//  機能説明 : リトライ用に設定されている値を返す
//
//  返り値   :  1：ＯＫ ／ 0：失敗
//  
----------------------------------------------------------------------------*/
short GetComParam( short *nTimeOut, 	// タイムアウト値
				   short *nRetry,		// リトライ回数
				   short *nRecover ) 	// 自動復帰有無
{
	if(!pcmg) {
		return 0;
	}
	*nTimeOut 	= pcmg->TimeOut;
	*nRetry 	= pcmg->RetryCnt;
	*nRecover 	= pcmg->AutoRevert;
	return 1;
}


/*--------------------------------------------------------------------------
//
//  機能     : デバイスタイプ文字列変換関数
//  
//  機能説明 : 指定されたデバイスタイプ種別コードから文字列へ変換
//
//  返り値   :  1：ＯＫ ／ 0：失敗
//  
----------------------------------------------------------------------------*/
short DeviceCode2String(short nType,		/* SB/SW				*/
						char *String)		/* 変換先ﾊﾞｯﾌｧｰのﾎﾟｲﾝﾀｰ */
{
	return( PNLLDGetSysAddress(
			pprgGlobalData,			// 共通管理情報
   			String,					// デバイス文字列
			nType ,					// 種別 ( SB:0, SW:1 )
			0 ) );					// 割付ｱﾄﾞﾚｽ文字列表示ﾌﾗｸﾞ ( 0:無し, 1:あり )
}

/**
 * PNLGetPrivateProfileStringの説明\n
 * GetPrivateProfileStringのラッパー関数 \n
 * @param const char* section \n
 *			セクション \n
 * @param const char* entry \n
 *			エントリ \n
 * @param const char* def \n
 *			デフォルト \n
 * @param char* buf \n
 *			受け取りバッファ \n
 * @param int len \n
 *			バッファ長 \n
 * @param const char* filename \n
 *			ファイル名 \n
 * @return int \n
 *			結果 \n
 */
int PNLGetPrivateProfileString( const char* section, const char* entry, const char* def, char* buf, int len, const char* filename )
{
	//[NSV3 Porting]
	int iRet = GetPrivateProfileString( section, entry, def, buf, len, filename );
	RemoveExtraR(buf);		//[NSV3 Porting]: to remove extra '\r' from buffer
	return iRet;
}

/*--------------------------------------------------------------------------
//
//  機能     : 自動復帰モードの取得
//  
//  機能説明 : wincmnの呼べない場所で自動復帰モードを確認したい時に使用します。
//				自動復帰モードならtrueを返します。
//
//  返り値   :  true：自動復帰 ／ false：自動復帰無し
//  
----------------------------------------------------------------------------*/
bool PNLGetAutoRecoveryMode()
{
	if(NULL != wincmn)
	{
		return wincmn->getfAutoRevert();	/* 自動復帰 */
	}
	// default
	return false;
}
