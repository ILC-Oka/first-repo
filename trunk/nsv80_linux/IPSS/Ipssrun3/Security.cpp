// ============================================================================
// @(h) Security.cpp		NS_Ver6.6	( 2005.12.02 S.Nakata )

// ============================================================================
// @(s) セキュリティ処理共通関数群
//  

// ============================================================================
/**
 * @file Security.cpp
 *  セキュリティ処理共通関数群
 *
*/

// ============================================================================


#include "IPSSCommonInclude.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

extern COMMON_DATA *wincmn;

#define SECYRITY_PRINT   0  ///< エラー情報出力用
#if SECYRITY_PRINT
#define SECYRITY_TRACE printf
#else
#define SECYRITY_TRACE noFunc
#endif

/* ======================================================================== */
/**
 * IPSSCheckLoginLevelの説明\n
 * ログインレベル検査を行う関数
 *
 * @param void *pHandle		I: 部品ハンドル
 * @param WORD nPassword	I: パスワードレベル
 *
 * @return int 0:レベル有効／1:レベル未達
 *
 * @see IPSSPasswordStringCheck()
 * @note 2005.12.02 [NSV660] セキュリティ機能対応
 */
int IPSSCheckLoginLevel(
					void *pHandle,  // 部品ハンドル
					WORD nPassword) //パスワードレベル
{
	WORD 	wNum=0;
	short 	sRet=0;
	int 	nPC = 0;
	long 	lAdrCW=PANEL_SYSMEM_OM_OFFSET;
	
SECYRITY_TRACE("IPSSCheckLoginLevel nLoginOption=%d nPassword=%d\n",((PANEL_USER_DLL*)pHandle)->getprgGlobal()->GetnLoginOption(),nPassword);
	/// ﾛｸﾞｲﾝ機能が設定されているか確認
	if( ((PANEL_USER_DLL*)pHandle)->getprgGlobal()->GetnLoginOption() == 0 ||
		nPassword ==0 || nPassword>PASSWORD_MAX ) {
SECYRITY_TRACE("IPSSCheckLoginLevel[0] no check\n");
		return 1;
	}

	wNum=IPSSGetLoginLevel(pHandle);
	/// 現在のﾛｸﾞｲﾝﾚﾍﾞﾙと同等以上か確認
	if( wNum==0 || nPassword>wNum ) {
SECYRITY_TRACE("IPSSCheckLoginLevel NG\n");
		return 1;
	}
SECYRITY_TRACE("IPSSCheckLoginLevel[1] OK\n");
	return 0;
}

/* ======================================================================== */
/**
 * IPSSSetLoginLevelの説明\n
 * ログインレベル設定を行う関数である。
 *
 * @param void *pHandle		I: 部品ハンドル
 * @param WORD nPassword	I: パスワードレベル
 *
 * @exception なし
 * @return int 1:設定完了/0:設定不可
 * @see IPSSInputPassword()
 * @note 2005.12.02 [NSV660] セキュリティ機能対応
*/
int IPSSSetLoginLevel(
					void *pHandle,  // 部品ハンドル
					WORD nPassword) //パスワードレベル
{
	int 	nPC = 0;
	WORD 	wNum=0;
	short 	sRet=0;
	long 	lAdrCB=PANEL_SYSMEM_OM_OFFSET;
	long 	lAdrCW=PANEL_SYSMEM_OM_OFFSET;

	/// ﾛｸﾞｲﾝ機能が設定されているか確認
SECYRITY_TRACE("IPSSSetLoginLevel nLoginOption=%d nPassword=%d\n",((PANEL_USER_DLL*)pHandle)->getprgGlobal()->GetnLoginOption(),nPassword);
	if( ((PANEL_USER_DLL*)pHandle)->getprgGlobal()->GetnLoginOption() == 0 ||
		nPassword ==0 || nPassword>PASSWORD_MAX ) {
SECYRITY_TRACE("IPSSSetLoginLevel no check\n");
		return 0;
	}

	/// ﾛｸﾞｲﾝﾚﾍﾞﾙが低い場合は再設定しない
	wNum=IPSSGetLoginLevel(pHandle);
	/// 現在のﾛｸﾞｲﾝﾚﾍﾞﾙと同等以上か確認
	if( wNum!=0 && nPassword<wNum ) {
SECYRITY_TRACE("IPSSSetLoginLevel no set\n");
		return 1;
	}
	/// $SB54-58にﾛｸﾞｲﾝﾚﾍﾞﾙをｾｯﾄする
SECYRITY_TRACE("IPSSSetLoginLevel ");
	for (int i=0; i< PASSWORD_MAX; i++ ) {
		if( nPassword>i ) {
			PNLSetCB(((PANEL_USER_DLL*)pHandle)->getprgGlobal(), (lAdrCB+PANEL_SYSCB_LOGIN_LEVEL1+i), 1, nPC);
SECYRITY_TRACE("$SB%d[On],",PANEL_SYSCB_LOGIN_LEVEL1+i);
		} else {
			PNLSetCB(((PANEL_USER_DLL*)pHandle)->getprgGlobal(), (lAdrCB+PANEL_SYSCB_LOGIN_LEVEL1+i), 0, nPC);
SECYRITY_TRACE("$SB%d[Off],",PANEL_SYSCB_LOGIN_LEVEL1+i);
		}
	}

	/// $SW39にﾛｸﾞｲﾝﾚﾍﾞﾙをｾｯﾄする
	((PANEL_USER_DLL*)pHandle)->getprgGlobal()->SetnLoginLevel(nPassword);
	PNLCnvSWBcdBin(((PANEL_USER_DLL*)pHandle)->getprgGlobal(), TYPE_LOGIN, CNVTYPE_BIN2BCD, &nPassword);
	PNLSetCWWord(((PANEL_USER_DLL*)pHandle)->getprgGlobal(), (lAdrCW+PANEL_SYSCW_LOGIN), nPassword, nPC);
SECYRITY_TRACE("$SW39[%d]\n",nPassword);

	/// ﾛｸﾞｱｳﾄ監視する場合、現在時刻をｾｯﾄしておく
	((PANEL_USER_DLL*)pHandle)->getprgGlobal()->SettsLogoutLastTime();	// ﾛｸﾞｱｳﾄ監視ありか確認し時刻設定

	return 1;
}

/* ======================================================================== */
/**
 * PNLLogoutCheckの説明\n
 * ログアウト検査を行う関数である。（ココで実処理を行う）
 *
 * @param PPANEL_RUN_GLOBAL pprgGlobal		I: プロジェクトデータのポインタ
 *
 * @exception なし
 * @return int 1:ログアウト実行/0:ログアウトなし
 * @see IPSSLogoutCheck(),CheckScreenSaver()
 * @note    2005.12.02 [NSV660] セキュリティ機能対応
 * @todo 1. 2006.04.17 [NSV660] ｼｽﾃﾑﾒﾓﾘのﾛｸﾞｲﾝﾚﾍﾞﾙ確認処理追加
 * @todo 2. 2015.05.12 [NSV893] 特定の日付時刻時にパスワード認証がすぐに解除されてしまう件対応
*/
#ifndef _LINUX
static FILETIME add_minute (const FILETIME * ft, int minute)
{
    ULONGLONG ull = *(const ULONGLONG *)ft;
    ull += (ULONGLONG)minute * 60 * 1000 * 1000 * 10;
    return *(FILETIME *)&ull;
}
#endif
int PNLLogoutCheck(PPANEL_RUN_GLOBAL pprgGlobal)
{
	int 	i,nPC = 0;
	WORD 	wPassword=0, wk;
	short 	sRet=0;
	long 	lAdrCB=PANEL_SYSMEM_OM_OFFSET;
	long 	lAdrCW=PANEL_SYSMEM_OM_OFFSET;
	
	/// todo 1. 実際のﾛｸﾞｲﾝと$SWのﾚﾍﾞﾙとがあっているか確認する(仕様追加)
	wPassword = PNLGetCWWord(pprgGlobal, (lAdrCW+PANEL_SYSCW_LOGIN), nPC);
	sRet = PNLCnvSWBcdBin(pprgGlobal, TYPE_LOGIN, CNVTYPE_BCD2BIN, &wPassword);
	if(sRet) {
		if( wPassword != pprgGlobal->GetnLoginLevel() ) {
			/// 現在のﾚﾍﾞﾙと食い違っているため$SW39にﾛｸﾞｲﾝﾚﾍﾞﾙを再ｾｯﾄする
			wk = pprgGlobal->GetnLoginLevel();
			PNLCnvSWBcdBin(pprgGlobal, TYPE_LOGIN, CNVTYPE_BIN2BCD, &wk);
			PNLSetCWWord(pprgGlobal, (lAdrCW+PANEL_SYSCW_LOGIN), wk, nPC);
		}
	}
	for (i=0; i< PASSWORD_MAX; i++ ) {
		/// $SB54-58のﾛｸﾞｲﾝﾚﾍﾞﾙを確認して食い違っていたら再ｾｯﾄする
		if( pprgGlobal->GetnLoginLevel()>i ) { 
			if( !(PNLGetCB(pprgGlobal, (lAdrCB+PANEL_SYSCB_LOGIN_LEVEL1+i), nPC))) {
				PNLSetCB(pprgGlobal, (lAdrCB+PANEL_SYSCB_LOGIN_LEVEL1+i), 1, nPC);
			}
		} else {
			if((PNLGetCB(pprgGlobal, (lAdrCB+PANEL_SYSCB_LOGIN_LEVEL1+i), nPC)) ) {
				PNLSetCB(pprgGlobal, (lAdrCB+PANEL_SYSCB_LOGIN_LEVEL1+i), 0, nPC);
			}
		}
	}

	/// ﾛｸﾞｲﾝ機能及びﾛｸﾞｱｳﾄ時間が設定されているか確認
	if( pprgGlobal->GetnLoginOption() == 0 ||
		pprgGlobal->GetnLogoutTime()==0 ) {
		return 0;
	}

	/// ﾛｸﾞｲﾝしていなければ、監視必要なし
	if( !pprgGlobal->GetnLoginLevel() ) {
		return 0;
	}
	/// ﾛｸﾞｱｳﾄ監視可能か確認(現在表示中画面がﾕｰｻﾞ画面のみ)
#ifdef _LINUX
	if(  (PNLIsSystemMenu(pprgGlobal, pprgGlobal->getchildrunwindow(0)->getcrntpage())) ||
		CheckSystemDialog( CHK_SYSDLG_DISP ) || CheckSystemDialog( CHK_MSGBOX_DISP ) ) {
#else
	BOOL	bInput=FALSE;
	for(i = pprgGlobal->getmaxopen() - 1; i >= 0; i--){
		if(pprgGlobal->getchildrunwindow(i) && pprgGlobal->getchildrunwindow(i)->getoninput()==1 && pprgGlobal->getchildrunwindow(i)->getcursor()){
			/* 入力中 */
			bInput = TRUE;
			break;
		}
	}
	if( wincmn->getnSysMenuFlag() == 1 || bInput ||
		 pprgGlobal->getmessageboxopend() == 1  || pprgGlobal->getdatetimewindow() ||
		 pprgGlobal->gethPopMenu() ) {
#endif
		return 0;
	}
	
	/// ﾛｸﾞｱｳﾄ監視時間経過しているか確認する
#ifdef	_LINUX
	// todo 2. 2015/05/12 特定の日付時刻時にパスワード認証がすぐに解除されてしまう件、対策
	// ※比較するワーク変数がオーバーフローしており、最上位ビットがONした場合、負の値となって
	// しまうため、正しく比較ができなくなる。
	// PNLTimeMillisecond()関数を使用し、差分値を取得して比較するように修正
	TIMESTAMP	tsNow={0};
	TIMESTAMP	*tsLast;
	time_t 		t_now;
	u_int32		tick;
	long		tmNow	= 0;		/* 経過時間(ms単位) */

	(void)_os_getime( &t_now, &tick );
	tsNow.time  = t_now;
	tsNow.tick  = tick;
	tsLast=pprgGlobal->GettsLogoutLastTime();

	/// 時刻を引いた後にチッック値を計算し値が循環することを防ぐ方法で経過msec求める
	tmNow = PNLTimeMillisecond(tsLast, &tsNow);

	/* 指定時間を経過しているか確認。GetnLogoutTime()の単位は分なので、msにするために60*1000をかけて計算する。 */
//	printf("PNLLogoutCheck(2) now[%ld]>=last[%ld]\n",tmNow,pprgGlobal->GetnLogoutTime()*60*1000);
	if ( tmNow >= (pprgGlobal->GetnLogoutTime()*60*1000) ) {
		/// ﾛｸﾞｱｳﾄ時間経過しているのでﾛｸﾞｱｳﾄ処理実行
		return PNLLogout(pprgGlobal);
	} else {
		return 0;
	}

#else
	FILETIME	ftNow,ftLast;
	SYSTEMTIME 	stNow;
	GetSystemTime(&stNow);				//	現在時間取得
	SystemTimeToFileTime(&stNow, &ftNow);

	memcpy(&ftLast,pprgGlobal->GettsLogoutLastTime(),sizeof(FILETIME));
	
	ftLast = add_minute(&ftLast,pprgGlobal->GetnLogoutTime());

#ifdef SECYRITY_PRINT
{
TCHAR szBuf[256];
SYSTEMTIME 	stLast;
FileTimeToSystemTime(&ftLast, &stLast);
_stprintf(szBuf,_T("stLast %02d:%02d:%02d->"),
				stLast.wHour,stLast.wMinute,stLast.wSecond);
OutputDebugString(szBuf);
_stprintf(szBuf,_T("stNow %02d:%02d:%02d\n"),
				stNow.wHour,stNow.wMinute,stNow.wSecond);
OutputDebugString(szBuf);
}
#endif
	if( CompareFileTime(&ftNow,&ftLast) > 0 ) {
		/// ﾛｸﾞｱｳﾄ時間経過しているのでﾛｸﾞｱｳﾄ処理実行
		return PNLLogout(pprgGlobal);
	} else {
		return 0;
	}
#endif
}

/* ======================================================================== */
/**
 * IPSSLogoutCheckの説明\n
 * ログアウト検査を行う関数である。(実際は、PNLLogoutCheck()で処理)
 *
 * @param void *pHandle		I: 部品ハンドル
 *
 * @exception なし
 * @return int 1:ログアウト実行/0:ログアウトなし
 * @see CheckScreenSaver(
 * @note 2005.12.02 [NSV660] セキュリティ機能対応
*/
int IPSSLogoutCheck(
					void *pHandle)  // 部品ハンドル
{
	return PNLLogoutCheck(((PANEL_USER_DLL*)pHandle)->getprgGlobal());
}

/* ======================================================================== */
/**
 * PNLLogoutの説明\n
 * ログアウト設定を行う関数である。(実態はココ)
 *
 * @param PPANEL_RUN_GLOBAL pprgGlobal		I: プロジェクトデータのポインタ
 *
 * @return int 1:ログアウト設定OK/0:ログアウト設定NG
 * @see IPSSLogout()
 * @note 2005.12.02 [NSV660] セキュリティ機能対応
*/
int PNLLogout(PPANEL_RUN_GLOBAL pprgGlobal)
{
	int 	nPC = 0;
	long 	lAdrCB=PANEL_SYSMEM_OM_OFFSET;
	long 	lAdrCW=PANEL_SYSMEM_OM_OFFSET;
	
	/// ﾛｸﾞｲﾝ機能が設定されているか確認
SECYRITY_TRACE("PNLLogout nLoginOption=%d\n", pprgGlobal->GetnLoginOption());
	if( pprgGlobal->GetnLoginOption() == 0 ) {
		return 0;
	}

	/// $SB54-58にﾛｸﾞｲﾝﾚﾍﾞﾙをｾｯﾄする
	for (int i=0; i< PASSWORD_MAX; i++ ) {
		PNLSetCB(pprgGlobal, (lAdrCB+PANEL_SYSCB_LOGIN_LEVEL1+i), 0, nPC);
	}

	/// $SW39にﾛｸﾞｲﾝﾚﾍﾞﾙをｾｯﾄする
	PNLSetCWWord(pprgGlobal, (lAdrCW+PANEL_SYSCW_LOGIN), 0, nPC);
	pprgGlobal->SetnLoginLevel(0);

	/// ﾛｸﾞｱｳﾄ監視する場合、現在時刻をｾｯﾄしておく
	if( pprgGlobal->GetnLogoutTime()>0 ) {	// ﾛｸﾞｱｳﾄ監視ありか確認
		pprgGlobal->CleartsLogoutLastTime();
	}
	
	/// ﾛｸﾞｱｳﾄ画面へ切替指定があれば、指定画面へ切り替える。
	if( pprgGlobal->GetnLogoutChangeScreen() &&
		(pprgGlobal->getchildrunwindow(0)->getcrntpage()!=pprgGlobal->GetnLogoutChangeScreenNo()) ){
SECYRITY_TRACE("PNLLogout Page[%d]\n",pprgGlobal->GetnLogoutChangeScreenNo());
		//	画面ヒストリに登録
		PNLSetHistory(pprgGlobal->getchildrunwindow(0), pprgGlobal->GetnLogoutChangeScreenNo());
		//	ページ切り替え
		PostMessage(pprgGlobal->getframewindow(), WM_USER_PAGE, 0, (LPARAM)pprgGlobal->GetnLogoutChangeScreenNo());
	}
	
	return 1;
}

/* ======================================================================== */
/**
 * IPSSLogoutの説明\n
 * ログアウト設定を行う関数である。（実態は、PNLLogout())\n
 * ※ログインしていなければ、ログアウト処理を行わない。
 *
 * @param void *pHandle		I: 部品ハンドル
 *
 * @return int 1:ログアウト設定OK/0:ログアウト設定NG
 * @see EventParts()
 * @note 2005.12.02 [NSV660] セキュリティ機能対応
*/
int IPSSLogout(
				void *pHandle)  // 部品ハンドル
{
	/// ﾛｸﾞｲﾝしていたらﾛｸﾞｱｳﾄする
	if( IPSSGetLoginLevel(pHandle) > 0 ) {
		return PNLLogout(((PANEL_USER_DLL*)pHandle)->getprgGlobal());
	} else {
		return 0;
	}

}

/* ======================================================================== */
/**
 * IPSSSetLogoutLastTimeの説明\n
 * ログアウト検査開始時刻を更新する関数である。\n
 *
 * @param void *pHandle		I: 部品ハンドル
 *
 * @return none
 * @see 
 * @note 2005.12.02 [NSV660] セキュリティ機能対応
*/
void IPSSSetLogoutLastTime(
				void *pHandle)  // 部品ハンドル
{
	((PANEL_USER_DLL*)pHandle)->getprgGlobal()->SettsLogoutLastTime();
SECYRITY_TRACE("IPSSSetLogoutLastTime\n");
}

/* ======================================================================== */
/**
 * IPSSGetLoginLevelの説明\n
 * ログインレベルを取得する関数である。
 *
 * @param void *pHandle		I: 部品ハンドル
 *
 * @return WORD 0=ﾛｸﾞｲﾝなし,1-5=ﾛｸﾞｲﾝﾚﾍﾞﾙ
 * @see 
 * @note 2005.12.02 [NSV660] セキュリティ機能対応
*/
WORD IPSSGetLoginLevel(
				void *pHandle)  // 部品ハンドル
{
	/// ﾛｸﾞｲﾝｵﾌﾟｼｮﾝなしのときは、ﾛｸﾞｲﾝなし
	if( ((PANEL_USER_DLL*)pHandle)->getprgGlobal()->GetnLoginOption() == 0 ) {
		return 0;
	}
	return ((PANEL_USER_DLL*)pHandle)->getprgGlobal()->GetnLoginLevel();
}
