// ============================================================================
// @(h) AlterPsw.cpp 		ver 01.00 ( 1999.11.26 上原　智良 )

// @(s)
// パスワード設定画面関数群
// 本ファイルはパスワード設定画面で使用する
// 関数を集めたものである。
//
// ============================================================================

// 2000.10.18	メッセージボックスのタイトル追加
// ============================================================================

#include "runv3commoninclude.h"
//#include "nsbs.h"
//#include <windows.h>
////#include <winuser.h>
//#include <tchar.h>
#define _OPT_PROTOS
//#include <stdio.h>
//#include <stdlib.h>
//#include <string.h>
////#include <modes.h>
//#include "run.h"
//#include "ipssrun.h"
#include "StructUserFunc.h"
#include "ProtUserFuncRun.h"
#include "resource.h"

#ifdef NB_V1
#include "CpyStrCmn.h"
#endif

//inline void noFunc(...){}
#define PASSWORD_PRINT   0  ///< エラー情報出力用
#if PASSWORD_PRINT
#define PASSWORD_TRACE printf
#else
#define PASSWORD_TRACE noFunc
#endif

// ==========================================================================
//	関数宣言
// ==========================================================================


// ==========================================================================
//	変数宣言
// ==========================================================================

static PROJECT_FILE		mPswData;
static BOOL				mbRetPopUp = FALSE;

#define PSW_INIDATA_NUM			5
PROFILE_INF	AptPsw_r[PSW_INIDATA_NUM] = {
	{ _T("/fr0/etc/System.ini"),_T("Password"),	_T("PasswordMode"),	_T("0"),INITYP_SHORT,AD_PASSFUNC,	1},
	{ _T("/fr0/etc/System.ini"),_T("Password"),	_T("TimeOutCheck"),	_T("0"),INITYP_SHORT,AD_LGOUTTM,	1},
	{ _T("/fr0/etc/System.ini"),_T("Password"),	_T("TimeOut"),		_T("0"),INITYP_SHORT,AD_LGOUTTMVAL,	1},
	{ _T("/fr0/etc/System.ini"),_T("Password"),	_T("ChangeScreen"),	_T("0"),INITYP_SHORT,AD_LGOUTPAGE,	1},
	{ _T("/fr0/etc/System.ini"),_T("Password"),	_T("LogoutScreen"),	_T("0"),INITYP_SHORT,AD_LGOUTPAGENO,1},
};
PROFILE_INF	AptPsw_w[PSW_INIDATA_NUM] = {
	{ _T("/fr0/etc/System.ini"),_T("Password"),	_T("PasswordMode"),	_T("0"),INITYP_SHORT,AD_PASSFUNC,	1},
	{ _T("/fr0/etc/System.ini"),_T("Password"),	_T("TimeOutCheck"),	_T("0"),INITYP_SHORT,AD_LGOUTTM,	1},
	{ _T("/fr0/etc/System.ini"),_T("Password"),	_T("TimeOut"),		_T("0"),INITYP_SHORT,AD_LGOUTTMVAL,	1},
	{ _T("/fr0/etc/System.ini"),_T("Password"),	_T("ChangeScreen"),	_T("0"),INITYP_SHORT,AD_LGOUTPAGE,	1},
	{ _T("/fr0/etc/System.ini"),_T("Password"),	_T("LogoutScreen"),	_T("0"),INITYP_SHORT,AD_LGOUTPAGENO,1},
};

// ==========================================================================
/**
* GetNowPassWord(パスワード用初期化処理) \n
*   パスワードをプロジェクトファイルより読み込んで表示用\n
*   アドレスにセットする
* 
* @param	void				*pvPnlHndl		I:部品ハンドル
*
* @return	無し
*
* @see		SYSTMENUInit
* @note  2005.12.01 [NSV660] ﾛｸﾞｲﾝ機能情報を取得する処理を追加する。
* @todo 1. 2015.03.07 [NSV880] パスワード間接指定時の設定不可にする
*/
void	GetNowPassWord(
   		void			*pvPnlHndl)		// ユーザ部品インターフェース構造体
{
	ASSERT(pvPnlHndl != NULL);

	PPANEL_USER_DLL	pPnlData = (PPANEL_USER_DLL) pvPnlHndl;
	TCHAR			szPrjFile[_MAX_PATH];
	int				nNum;
	long			lAddr;
#ifdef _LINUX
	short			nLev = 0;
	TCHAR			szPass[PASSWORD_LEN+1];
#endif /*LINUX*/
	TCHAR			szBuf[128];
	WORD			wVersion;
	short			nBackCol,nCtrl;

	wVersion = IPSSGetProjectVersion( pvPnlHndl ) ;
	
	// PopUp画面から戻ったときは読み込まない
	if ( mbRetPopUp == FALSE ) {
		/// プロジェクトファイル名を取得する
		_tcscpy( szPrjFile, IPSSGetProjectFileName(pvPnlHndl) );

		/// プロジェクトデータを読み込む
		GetProjectFileData( szPrjFile, &mPswData );

		/// データをCWに書き込む
/* 設定済みのパスワードはメモリ上にのみ持つ */

	}

	/// [NSV660] ﾛｸﾞｲﾝ情報を読み込み$TRに保持する
	if( wVersion >= 0x0660 ){
		for (nNum = 0 ; nNum < PSW_INIDATA_NUM ; nNum++) {
			// iniファイルの読み込み
			GetIniFileData( pvPnlHndl,
							NULL,
							AptPsw_r[nNum],
							szBuf);
		}
	}
	/// 選択レベルを初期化する
#ifdef _LINUX
	memset( szPass, 0x00, (PASSWORD_LEN+1)*2 );
	VLA_EvntWrite( SMEM_OM_SYS, AD_OLDPASS, PASSWORD_LEN+1, (short *)szPass );
	VLA_EvntWrite( SMEM_OM_SYS, AD_NEWPASS, PASSWORD_LEN+1, (short *)szPass );
	VLA_EvntWrite( SMEM_OM_SYS, AD_CHKPASS, PASSWORD_LEN+1, (short *)szPass );
	VLA_EvntWrite( SMEM_OM_SYS, AD_PASSLEV, 1, (short *)&nLev );
	VLA_EvntWrite( SMEM_OM_SYS, AD_PASSFRAME, 1, (short *)&nLev );	// [NSV660]
	if( wVersion < 0x0660 )	{nLev=0;} 	// 機能選択ﾎﾞﾀﾝ非表示
	else 					{nLev=1;}	// 機能選択ﾎﾞﾀﾝ表示
	VLA_EvntWrite( SMEM_OM_SYS, AD_PASSSEITCH, 1, (short *)&nLev );	// [NSV660]
	// [NSV660]機能選択によりﾀｲﾑｱｳﾄ/ﾛｸﾞｱｳﾄ時画面切替設定により入力制御する。
	VLA_EvntRead( SMEM_OM_SYS, AD_PASSFUNC, 1, &nLev );
	if( nLev == 0 ) {
		nBackCol = 7;
		VLA_EvntWrite( SMEM_OM_SYS, AD_LGOUTTM, 1, &nLev );
		VLA_EvntWrite( SMEM_OM_SYS, AD_LOGOUTCTLTM, 1, &nBackCol );
		VLA_EvntWrite( SMEM_OM_SYS, AD_LGOUTPAGE, 1, &nLev );
		VLA_EvntWrite( SMEM_OM_SYS, AD_LOGOUTCTLNO, 1, &nBackCol );
		nBackCol = 8;
		VLA_EvntWrite( SMEM_OM_SYS, AD_LOGOUTCTLCP, 1, &nBackCol );
	} else {
		VLA_EvntRead( SMEM_OM_SYS, AD_LGOUTTM, 1, &nLev );
		if( nLev == 0 )	{nBackCol = 7;}
		else			{nBackCol = 15;}
		VLA_EvntWrite( SMEM_OM_SYS, AD_LOGOUTCTLTM, 1, &nBackCol );
		VLA_EvntRead( SMEM_OM_SYS, AD_LGOUTPAGE, 1, &nLev );
		if( nLev == 0 )	{nBackCol = 7;}
		else			{nBackCol = 15;}
		VLA_EvntWrite( SMEM_OM_SYS, AD_LOGOUTCTLNO, 1, &nBackCol );
		nBackCol=0;
		VLA_EvntWrite( SMEM_OM_SYS, AD_LOGOUTCTLCP, 1, &nBackCol );
	}
	/// [NSV660]ﾛｸﾞｲﾝﾚﾍﾞﾙによりﾎﾞﾀﾝを制御する
	if( wVersion >= 0x0660 ){
		nLev=IPSSGetLoginLevel(pvPnlHndl);
		/// ﾛｸﾞｲﾝｵﾌﾟｼｮﾝなしのときは、ﾛｸﾞｲﾝなし
		if( !nLev && ((PANEL_USER_DLL*)pvPnlHndl)->getprgGlobal()->GetnLoginOption() == 0 ) { nLev=PASSWORD_MAX; }
	} else {
		nLev=PASSWORD_MAX;
	}
	for (int i=0; i< PASSWORD_MAX; i++ ) {
		if( nLev>i ) 	{nCtrl=1;}
		else 			{nCtrl=0;}
		// todo 1. パスワード間接指定の場合、設定禁止する
		if( wVersion >= 0x0880 ){
			if ( (((PANEL_USER_DLL*)pvPnlHndl)->getprgGlobal()->getIndirectPasswordFlag())
				&& ((i + 1) == ((PANEL_USER_DLL*)pvPnlHndl)->getprgGlobal()->getIndirectPWInfo()->wLevel) )
			{
				nCtrl=0;
			}
		}
		VLA_EvntWrite( SMEM_OM_SYS, AD_PASSLEVEL1+i, 1, &nCtrl );
	}

#else /*_LINUX*/
	IPSSVsmSetCWShort( pvPnlHndl, AD_PASSLEV, 0, 0 );
#endif /*_LINUX*/
	mbRetPopUp = FALSE;

}

// ==========================================================================
/**
* SetNewPassWord(パスワードの保存処理) \n
*   パスワード設定画面で変更されたパスワードをプロジェクト\n
*   ファイルに書き込む
* 
* @param	void				*pvPnlHndl		I:部品ハンドル
*
* @return	無し
*
* @see		SYSTMENUOffEvent
* @todo 1.  2000.08.24  パスワードサイズにPASSWORD_LENを使用するよう修正
* @todo 2.  2012.12.26  [APT12-041] パスワード更新時、レベル機能が無効になる不具合修正
* @note		2005.12.01  [NSV660] ログイン機能設定情報を保存する処理を追加する。
*/
void	SetNewPassWord(
   		void			*pvPnlHndl)		// ユーザ部品インターフェース構造体
{
	ASSERT(pvPnlHndl != NULL);

	PPANEL_USER_DLL	  pPnlData   = (PPANEL_USER_DLL)pvPnlHndl;
	PPANEL_RUN_GLOBAL pprgGlobal = pPnlData->getprgGlobal();
	TCHAR			szPrjFile[_MAX_PATH];
	int				nret;
	int				nNum;
	int				nSts = 0;
	long			lAddr;
	short			nLevel;
	short			i;
	BOOL			bret;
	TCHAR			szBuf[128];
	TCHAR			szTit[64];
	TCHAR			szPassOld[(PASSWORD_LEN+1)*2];
	TCHAR			szPassNew[(PASSWORD_LEN+1)*2];
	TCHAR			szPassCnf[(PASSWORD_LEN+1)*2];
	char			cwk[256];

	WORD			wVersion;
	short			nFrame;
	TCHAR 			szNum[(STRING_MAX_CHAR+1)];
	
	wVersion = IPSSGetProjectVersion( pvPnlHndl );
	VLA_EvntRead( SMEM_OM_SYS, AD_PASSFRAME, 1, &nFrame );
	if( wVersion>=0x660 && nFrame >= 1 ) {
		/// プロジェクトバージョン660以上且つ、機能選択設定フレーム画面から呼ばれた場合（nFrame==1）
		/// 機能設定の更新のみを行う（パスワード設定は更新しない）

		/// パスワード変更確認を表示する
		nSts = LoadString( 0, IDS_PSWALT_WRT_END, szBuf, sizeof(szBuf) );
		nSts = LoadString( 0, IDS_MSB_CONFIRM, szTit, sizeof(szTit));
		nSts = MessageBox( pPnlData->getwnd(), szBuf, szTit, MB_YESNO | MB_ICONQUESTION );
		if ( nSts != IDYES ) return;
		
		/// [NSV660] ログイン情報をINIファイルに書き込む(/r0,/fr0両方)
		/// ﾀｲﾑｱｳﾄ設定がなしの場合、時間初期化
		VLA_EvntRead( SMEM_OM_SYS, AD_LGOUTTM, 1, &nLevel );
		if( !nLevel ) {
			nLevel=1;	// todo . 2006.04.20 Default=1 CB/142不具合対策
			VLA_EvntWrite( SMEM_OM_SYS, AD_LGOUTTMVAL, 1, &nLevel );
		} else {
			VLA_EvntRead( SMEM_OM_SYS, AD_LGOUTTMVAL, 1, &nLevel );
			if( nLevel<1 ) {			// ﾀｲﾑｱｳﾄ値は、１以上
				_stprintf(szNum,"%d",nLevel);
				IPSSMsbContinueID2String(pvPnlHndl, IDS_INVALID_INPUT,szNum, szNum);
				return;
			}
		}
		/// 画面切替設定がなしの場合、画面番号初期化
		VLA_EvntRead( SMEM_OM_SYS, AD_LGOUTPAGE, 1, &nLevel );
		if( !nLevel ) {
			VLA_EvntWrite( SMEM_OM_SYS, AD_LGOUTPAGENO, 1, &nLevel );
		}
		for (nNum = 0 ; nNum < PSW_INIDATA_NUM ; nNum++) {
			SetIniFileData( pvPnlHndl,
							NULL,
							AptPsw_r[nNum],
							(void *)szBuf);
			SetIniFileData( pvPnlHndl,
							NULL,
							AptPsw_w[nNum],
							(void *)szBuf );
		}
#ifdef NB_V1
		/* HMIIMP-2409 システムメニュー対応 */
		/* 現在のINIファイルをデフォルトにするためfr1へコピーする */
		system(STR_SYST);
		sync();
#endif
		/// 現在の設定を更新する
		VLA_EvntRead( SMEM_OM_SYS, AD_PASSFUNC, 1, &nLevel );
		pprgGlobal->SetnLoginOption( nLevel );
		VLA_EvntRead( SMEM_OM_SYS, AD_LGOUTTM, 1, &nLevel );
		if( nLevel ) {		// ﾛｸﾞｱｳﾄ有り?
			VLA_EvntRead( SMEM_OM_SYS, AD_LGOUTTMVAL, 1, &nLevel );
			pprgGlobal->SetnLogoutTime( nLevel );	// ﾛｸﾞｱｳﾄあり
		} else {
			pprgGlobal->SetnLogoutTime( 0 );		// ﾛｸﾞｱｳﾄなし
		}
		VLA_EvntRead( SMEM_OM_SYS, AD_LGOUTPAGE, 1, &nLevel );
		pprgGlobal->SetnLogoutChangeScreen( nLevel );
		VLA_EvntRead( SMEM_OM_SYS, AD_LGOUTPAGENO, 1, &nLevel );
		pprgGlobal->SetnLogoutChangeScreenNo( nLevel);
		if( pprgGlobal->GetnLogoutTime()>0 ) {	// ﾛｸﾞｱｳﾄ監視ありか確認
			pprgGlobal->SettsLogoutLastTime();
		} else {
			pprgGlobal->CleartsLogoutLastTime();
		}

		nSts = LoadString( 0, IDS_PSWCFG_WRT_OK, szBuf, sizeof(szBuf));
		WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szBuf, -1,
							cwk, 128, NULL, NULL);
		_stprintf( szBuf, cwk, nLevel );
		nSts = LoadString( 0, IDS_MSB_CONFIRM, szTit, sizeof(szTit));
		MessageBox( pPnlData->getwnd(), szBuf, szTit, MB_OK );
		/// 状態を最新にする。
		GetNowPassWord( pvPnlHndl );
//		return ;	// APT12-041：レベル付パスワード機能不具合修正時に下にelseを付加したので、条件から抜けたら関数から抜けるようになり、このreturnは不要となった。
	}else {	/// if(wVersion<0x660 || nFrame < 1)
		/// パスワード設定フレーム画面から呼ばれた場合（バージョンに関係なし）
		/// もしくはバージョンが6.6より前の場合（バージョンが6.6より前の場合、レベル設定機能自体が存在しない。）
		/// パスワード設定の更新のみを行う（機能設定の更新は行わない）

		/// プロジェクトファイル名を取得する
		_tcscpy( szPrjFile, IPSSGetProjectFileName(pvPnlHndl) );

		/* プロジェクトデータが無い場合の処理追加 2000.10.19 */
		WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szPrjFile, -1, cwk, 256, NULL, NULL);
		nret = access( cwk, 0 );
		if ( cwk[3] == 0x30 || nret != 0 ){	/* fr0ならば起動時にプロジェクト無し */
			nSts = LoadString( 0, IDS_APPNAME, szTit, sizeof(szTit) );
			nSts = LoadString( 0, IDS_NO_PROJECTDAT, szBuf, sizeof(szBuf) );
			MessageBox( pPnlData->getwnd(), szBuf, szTit, MB_OK | MB_ICONINFORMATION );
			return;
		}

		/* 変更するパスワードレベルを取得 */
		VLA_EvntRead( SMEM_OM_SYS, AD_PASSLEV, 1, &nLevel );
		if ( nLevel < 1 || nLevel > 5 ){
			nSts = LoadString( 0, IDS_PSWALT_SEL_CNF, szBuf, sizeof(szBuf) );
			nSts = LoadString( 0, IDS_MSB_CONFIRM, szTit, sizeof(szTit) );
			nSts = MessageBox( pPnlData->getwnd(), szBuf, szTit, MB_OK | MB_ICONINFORMATION );
			return;
		}
		else{
			/// パスワード変更確認を表示する
			nSts = LoadString( 0, IDS_PSWALT_WRT_END, szBuf, sizeof(szBuf) );
			nSts = LoadString( 0, IDS_MSB_CONFIRM, szTit, sizeof(szTit) );
			nSts = MessageBox( pPnlData->getwnd(), szBuf, szTit, MB_YESNO | MB_ICONQUESTION );
			/* APT20-338 MessageBox戻り値の判断をIDYESに変更 2002.02.20 T.Shimizu */
			if ( nSts != IDYES ) return;
		}

		/* パスワードバッファクリア 2000.08.24 */
		memset( (void *)szPassOld, 0x00, (PASSWORD_LEN+1)*2 );
		memset( (void *)szPassNew, 0x00, (PASSWORD_LEN+1)*2 );
		memset( (void *)szPassCnf, 0x00, (PASSWORD_LEN+1)*2 );

		/* 旧パスワードを取得＆チェック */
		VLA_EvntRead( SMEM_OM_SYS, AD_OLDPASS, PASSWORD_LEN, (short *)szPassOld );
		nSts = _tcscmp( szPassOld, mPswData.szPassword[nLevel-1] );
		if ( nSts != 0 ){
			nSts = LoadString( 0, IDS_APPNAME, szTit, sizeof(szTit));
			nSts = LoadString( 0, IDS_PSWALT_ERR_OLD, szBuf, sizeof(szBuf) );
			MessageBox( pPnlData->getwnd(), szBuf, szTit, MB_OK | MB_ICONINFORMATION);
			return;
		}

		/* 新パスワード取得＆チェック */
		VLA_EvntRead( SMEM_OM_SYS, AD_NEWPASS, PASSWORD_LEN, (short *)szPassNew );
		VLA_EvntRead( SMEM_OM_SYS, AD_CHKPASS, PASSWORD_LEN, (short *)szPassCnf );
		nSts = _tcscmp( szPassNew, szPassCnf );
		if ( nSts != 0 ){
			nSts = LoadString( 0, IDS_APPNAME, szTit, sizeof(szTit));
			nSts = LoadString( 0, IDS_PSWALT_ERR_CNF, szBuf, sizeof(szBuf) );
			MessageBox( pPnlData->getwnd(), szBuf, szTit, MB_OK | MB_ICONINFORMATION );
			return;
		}
		memcpy( mPswData.szPassword[nLevel-1], szPassNew, (PASSWORD_LEN+1)*2 );

		/* 使用中のプロジェクトデータ領域にもコピーする 2000.10.16 */
		memcpy( pprgGlobal->getprojectdata()->szPassword[nLevel-1], szPassNew, (PASSWORD_LEN+1)*2 );

		/// パスワードを構造体より取得する
#ifndef _LINUX		
		for ( nNum=0, lAddr=ADR_PSW_LVL1 ; nNum<PASSWORD_MAX ; nNum++, lAddr+=PASSWORD_LEN ) {
			IPSSVsmGetCW( pvPnlHndl, lAddr, PASSWORD_LEN*2,
							(void *) mPswData.szPassword[nNum], 0);
		}
#endif /*_LINUX*/

		/// 選択レベルを初期化する
		memset( szPassOld, 0x00, (PASSWORD_LEN+1)*2 );
		memset( szPassNew, 0x00, (PASSWORD_LEN+1)*2 );
		memset( szPassCnf, 0x00, (PASSWORD_LEN+1)*2 );
		VLA_EvntWrite( SMEM_OM_SYS, AD_OLDPASS, PASSWORD_LEN, (short *)szPassOld );
		VLA_EvntWrite( SMEM_OM_SYS, AD_NEWPASS, PASSWORD_LEN, (short *)szPassNew );
		VLA_EvntWrite( SMEM_OM_SYS, AD_CHKPASS, PASSWORD_LEN, (short *)szPassCnf );

		// Project file へ書き込む
		bret = SetProjectFileData( szPrjFile, &mPswData );

		/// 終了メッセージを表示する
		if ( bret ){
			/// todo 2. Ver6.6より前の場合のみ初期化するよう条件追加
			if( wVersion<0x660 ) {
				/// [NSV660]ﾛｸﾞｲﾝｵﾌﾟｼｮﾝ初期化しておく
				pprgGlobal->SetnLoginOption( 0 );
			}
			nSts = LoadString( 0, IDS_PSWALT_ALT_OK, szBuf, sizeof(szBuf));
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szBuf, -1,
								cwk, 128, NULL, NULL);
			_stprintf( szBuf, cwk, nLevel );
			nSts = LoadString( 0, IDS_MSB_CONFIRM, szTit, sizeof(szTit));
			MessageBox( pPnlData->getwnd(), szBuf, szTit, MB_OK );
		} else {
			nSts = LoadString( 0, IDS_APPNAME, szTit, sizeof(szTit) );
			nSts = LoadString( 0, IDS_MSG_SAVEERROR, szBuf, sizeof(szBuf));
			MessageBox( pPnlData->getwnd(), szBuf, szTit, MB_OK | MB_ICONERROR );
		}
	}
}

// ==========================================================================
//
// 機能		:	PT動作設定の保存
//
// 返り値	:	無し
//
// 機能説明	:	PT動作設定画面で設定された各種データをiniファイルに
//				書き込む
//
// 備考		:	
//
// ==========================================================================
void	ClickLevelBtn(
   		void			*pvPnlHndl,		// ユーザ部品インターフェース構造体
		short			nLvlNo)			// 選択されたレベル番号
{
	ASSERT(pvPnlHndl != NULL);

	PPANEL_USER_DLL	pPnlData = (PPANEL_USER_DLL) pvPnlHndl;
}

// ==========================================================================
//
// 機能		:	パスワード入力の初期化
//
// 返り値	:	無し
//
// 機能説明	:	パスワード設定画面で変更されたパスワードをプロジェクト
//				ファイルに書き込む
//
// 備考		:	
//
// ==========================================================================
void	ClearPassWord(
   		void			*pvPnlHndl)		// ユーザ部品インターフェース構造体
{
	ASSERT(pvPnlHndl != NULL);

	PPANEL_USER_DLL	pPnlData = (PPANEL_USER_DLL) pvPnlHndl;
	TCHAR			*szPsw;
	int				nNum;
	long			lAddr;

	/// パスワードをクリアする
	szPsw = (TCHAR *)calloc( PASSWORD_LEN, sizeof(TCHAR) );
	memset( szPsw, 0x00, (PASSWORD_LEN+1)*2 );
	VLA_EvntWrite( SMEM_OM_SYS, AD_OLDPASS, PASSWORD_LEN+1, (short *)szPsw );
	VLA_EvntWrite( SMEM_OM_SYS, AD_NEWPASS, PASSWORD_LEN+1, (short *)szPsw );
	VLA_EvntWrite( SMEM_OM_SYS, AD_CHKPASS, PASSWORD_LEN+1, (short *)szPsw );
	VLA_EvntWrite( SMEM_OM_SYS, AD_PASSLEV, 1, (short *)szPsw );
	free( szPsw );

}

