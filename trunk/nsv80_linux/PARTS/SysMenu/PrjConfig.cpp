// ============================================================================
// @(h) PrjConfig.cpp 		ver 01.01 ( 2000.09.07 清水　剛 )
// @(h) PrjConfig.cpp 		ver 01.00 ( 1999.11.25 上原　智良 )

// @(s)
// プロジェクト設定画面関数群
// 本ファイルはプロジェクト設定画面で使用する
// 関数を集めたものである。
//
// ============================================================================

// 2000.09.07	起動画面のエンディアン変換を共通処理へ移動
// 2000.10.18	$SB/$SWのアドレス表示方法変更
// ============================================================================
// ============================================================================
// [NSV3 Porting]	Date: 2019.07.03	Ver 02.01	Agiliad Technologies
// ============================================================================
#include "runv3commoninclude.h"
//#include "nsbs.h"
//#include <windows.h>
//#include <winuser.h>
//#include <string.h>
//#include <stdlib.h>
//#include <tchar.h>
//#include "Run.h"
//#include "IPSSRun.h"
#include "StructUserFunc.h"
#include "ProtUserFuncRun.h"
#include "resource.h"
#include "host.h"
#include "WinToOs9.h"
#include "apt2api.h"

#ifdef NB_V1
#include "CpyStrCmn.h"
#endif

//#include "winemu.h"
extern COMMON_DATA 		*wincmn;			// OS-9専用共通データモジュール

// ==========================================================================
//	関数宣言
// ==========================================================================
short	PNLLDGetSysAddress( PPANEL_RUN_GLOBAL, char *, short, short );
void	GetSystemMemoryHostName( PPANEL_RUN_GLOBAL pprgGlobal, int nType, char *pcHostNam, int nHostNameSize );

// ==========================================================================
//	変数宣言
// ==========================================================================

static PROJECT_FILE		mPrjData;

#define PRJC_INIDATA_NUM			9
PROFILE_INF	PrjCfg[PRJC_INIDATA_NUM] = {
/* 0 */	{ _T("/fr0/etc/FgwAPT.ini"),	_T("EmMemory_$SB"),	_T("FinsAddress"),    _T("0.0.0"), INITYP_TEXT, 700, 1 },
/* 1 */	{ _T("/fr0/etc/FgwAPT.ini"),	_T("EmMemory_$SB"),	_T("VariableType"),   _T("00"),    INITYP_TEXT, 700, 1 },
/* 2 */	{ _T("/fr0/etc/FgwAPT.ini"),	_T("EmMemory_$SB"),	_T("VariableOffset"), _T("0"),  INITYP_TEXT, 700, 1 },
/* 3 */	{ _T("/fr0/etc/FgwAPT.ini"),	_T("EmMemory_$SW"),	_T("FinsAddress"),    _T("0.0.0"), INITYP_TEXT, 700, 1 },
/* 4 */	{ _T("/fr0/etc/FgwAPT.ini"),	_T("EmMemory_$SW"),	_T("VariableType"),   _T("02"),    INITYP_TEXT, 700, 1 },
/* 5 */	{ _T("/fr0/etc/FgwAPT.ini"),	_T("EmMemory_$SW"),	_T("VariableOffset"), _T("0"),  INITYP_TEXT, 700, 1 },
/* 6 */	{ _T("/fr0/etc/FgwAPT.ini"),	_T("EmMemory_$SE"),	_T("FinsAddress"),    _T("0.0.0"), INITYP_TEXT, 700, 1 }, /* [NSV700]$SE */
/* 7 */	{ _T("/fr0/etc/FgwAPT.ini"),	_T("EmMemory_$SE"),	_T("VariableType"),   _T("02"),    INITYP_TEXT, 700, 1 }, /* [NSV700]$SE */
/* 8 */	{ _T("/fr0/etc/FgwAPT.ini"),	_T("EmMemory_$SE"),	_T("VariableOffset"), _T("0"),  INITYP_TEXT, 700, 1 }, /* [NSV700]$SE */
};

//=======================================================================
// [NSV3 Porting] definition for writing Enable/Disable for Barcode order
//=======================================================================
#ifdef _LINUX
PROFILE_INF	AptCfg_Barcode = {_T("/fr0/etc/ptsetting.ini"), _T("InputorderBarcode"),_T("Barcodeinporder"),		_T("0"), INITYP_SHORT,	AD_BCR_INPORDER,				1};
#endif /*LINUX*/

// ==========================================================================
/**
* GetPrjConfigの説明 \n
* プロジェクト設定画面のデータをProjectFileより読み込んで表示用 \n
* アドレス（$TR）にセットする\n
* NSV5:QVGAの場合はシステムメモリの表示を２行に分けるように変更\n
* 
* @param	void			*pHandle		0:部品ハンドル
* @param	PROJECT_FILE	mPrjData		外部変数
*											(I:プロジェクトデータ構造体)\n
*
* @return	なし\n
*
* @see		SYSTMENUOffInit
*
* @todo 1.	2007.02.02 [NSV671]SiemensのDBが表示できない。
* @todo 2.	2007.05.15 [NSV700]NT互換ﾌﾟﾛｼﾞｪｸﾄ時は、$SEの割付ｱﾄﾞﾚｽを表示する。
*/
// ==========================================================================
void	GetPrjConfig(
   		void			*pvPnlHndl)		// ユーザ部品インターフェース構造体
{
	ASSERT(pvPnlHndl != NULL);

	PPANEL_USER_DLL	pPnlData = (PPANEL_USER_DLL) pvPnlHndl;
	TCHAR			szPrjFile[_MAX_PATH];
	TCHAR			*pPrjName=NULL;
	short			nLangMax=0;
	short			nLangNo=0;
	short			nlen=0;
	char			cFins[32];
	char			cBuff[64];
	char			cOffset[32];
	char			cDisp[64];
	BOOL			bret=0;
#ifdef CPU_BIGEND
	short			i;
	short			j;
#endif /*CPU_BIGEND*/
	short			nNtCompat=0;

	/// プロジェクトファイル名を取得する
	pPrjName = IPSSGetProjectFileName(pvPnlHndl);
	_tcscpy( szPrjFile, pPrjName );

	/* 起動時にプロジェクトデータが無い場合の処理追加 2000.10.19 */
	if ( szPrjFile[3] == 0x0030 ){	/* fr0ならば起動時にプロジェクト無し */
		LoadString( 0, IDS_NO_PROJECT, mPrjData.szComment, sizeof(mPrjData.szComment)  );
		VLA_EvntWrite( SMEM_OM_SYS, AD_PRJTIT, PROJECT_COMMENT_SIZE, (short *)mPrjData.szComment );
		return;
	}

	/// プロジェクトデータを読み込む
	bret = GetProjectFileData( szPrjFile, &mPrjData );

	/* 初期化してプロジェクトデータが無い場合の処理追加 2000.10.19 */
	if ( bret == FALSE ){
		LoadString( 0, IDS_NO_PROJECT, mPrjData.szComment, sizeof(mPrjData.szComment) );
		VLA_EvntWrite( SMEM_OM_SYS, AD_PRJTIT, PROJECT_COMMENT_SIZE, (short *)mPrjData.szComment );
		return;
	}
	
#ifdef CPU_BIGEND
	/* 表示のみの項目のエンディアン変換 */
	/* コメント */
	for( i=0 ; i<PROJECT_COMMENT_SIZE ; i++ ){
		IPSSChgEndian16( (short *)&mPrjData.szComment[i] );
		/* NULLで変換終了 2001.05.24 T.Shimizu */
		if ( mPrjData.szComment[i] == 0x0000 ) break;
	}
	/* 残りをNULL埋めする 2001.05.24 T.Shimizu */
	for( ; i<PROJECT_COMMENT_SIZE ; i++ ){
		mPrjData.szComment[i] = 0x0000;
	}

	/* 銘板名称 */
	IPSSChgEndian16( (short *)&mPrjData.pnlSystem.wLangNum );
	for( i=0 ; i<mPrjData.pnlSystem.wLangNum ; i++ ){
		for( j=0 ; j<MAX_LANGUAGE_COMMENT ; j++ ){
			if ( mPrjData.pnlSystem.szLangName[i][j] == 0x0000 ) break;
			IPSSChgEndian16( (short *)&mPrjData.pnlSystem.szLangName[i][j] );
		}
	}

	TRACE_W2M1(cwk, 128, mPrjData.pnlSystem.szLangName[0], -1,
			   ("LangInfo : Num=%d, Name[0]=%s\n",
				mPrjData.pnlSystem.wLangNum, cwk));

	/* 起動画面番号の変換は共通処理へ移動(To CommFunc.cpp) 2000.09.07 */
	IPSSChgEndian16( (short *)&mPrjData.pnlSystem.wAlarmRecord );	// アラーム関連情報
	IPSSChgEndian16( (short *)&mPrjData.pnlSystem.wEventRecord );
	IPSSChgEndian16( (short *)&mPrjData.pnlSystem.wAlarmFiles );
	IPSSChgEndian16( (short *)&mPrjData.pnlSystem.wOpeLogRecord );	// データログ関連情報
	IPSSChgEndian16( (short *)&mPrjData.pnlSystem.wOpeLogFiles );
	IPSSChgEndian16( (short *)&mPrjData.pnlSystem.wErrLogRecord );	// エラーログ情報
	IPSSChgEndian16( (short *)&mPrjData.pnlSystem.wErrLogFiles );
#endif /*CPU_BIGEND*/

	/// データを$TRに書き込む
	// プロジェクトコメント
	VLA_EvntWrite( SMEM_OM_SYS, AD_PRJTIT, PROJECT_COMMENT_SIZE, (short *)mPrjData.szComment );
	// 対応言語数
	VLA_EvntWrite( SMEM_OM_SYS, AD_MBNCNT, 1, (short *)&mPrjData.pnlSystem.wLangNum );
	// 表示言語番号、最大言語番号
/* 言語番号表示は仕様より削除 2000.09.09 */
	nLangMax = mPrjData.pnlSystem.wLangNum - 1;
	VLA_EvntWrite( SMEM_OM_SYS, AD_MBNMAX, 1, (short *)&nLangMax );
	// 言語説明
/* 言語番号表示は仕様より削除 2000.09.09 */
	// 起動画面番号
	VLA_EvntWrite( SMEM_OM_SYS, AD_FIRSTDSP, 1, (short *)&mPrjData.pnlSystem.wStartScreen );

	// 起動銘板番号 2002.09.26 T.Shimizu
	VLA_EvntWrite( SMEM_OM_SYS, AD_STARTLANG, 1, (short *)&mPrjData.cOemPara[OEM_STARTLANG] );

	/* 入力ﾊﾟｯﾄﾞ使用時のﾊﾞｰｺｰﾄﾞ入力 */
	unsigned short tmp = (unsigned short)(mPrjData.cOemPara[OEM_BCR_INPUT_BYTE] & OEM_BCR_INPUT_BIT);
	short bDisableBCR = (tmp == 0) ? 0: 1; //0: 許可 1:禁止
	VLA_EvntWrite( SMEM_OM_SYS, AD_BCR_INPUT, 1, (short *)&bDisableBCR );

//========================================================================================
// [NSV3 Porting] For Barcode input order, read value from file and write it to the memory
//========================================================================================
#ifdef _LINUX
	WORD	wBarIO = 0;
	GetIniFileData( pvPnlHndl, NULL, AptCfg_Barcode, &wBarIO );
#endif /*_LINUX*/
	
	// データ記録方式
	VLA_EvntWrite( SMEM_OM_SYS, AD_ALMPAT, 1, (short *)&mPrjData.pnlSystem.wAlarmFiles );
	VLA_EvntWrite( SMEM_OM_SYS, AD_OPEPAT, 1, (short *)&mPrjData.pnlSystem.wOpeLogFiles );
//  データログは各部品にて設定されるためプロジェクトで１つでは無い
	VLA_EvntWrite( SMEM_OM_SYS, AD_MCRPAT, 1, (short *)&mPrjData.pnlSystem.wErrLogFiles );

	/// todo 2. [NSV700] NT互換ﾌﾟﾛｼﾞｪｸﾄかどうか判断し、表示項目を切り替える
	if( ((PPANEL_USER_DLL)pvPnlHndl)->getprgGlobal()->getntcompatible() ) {
		nNtCompat = 1;
	} else {
		nNtCompat = 0;
	}
	VLA_EvntWrite( SMEM_OM_SYS, AD_NTCOMPAT, 1, (short *)&nNtCompat );

	// ＄ＳＢ割付
	memset( cDisp, 0x00, 64 );
	/* $SB_割付ﾎｽﾄ取得 */
	GetSystemMemoryHostName( ((PPANEL_USER_DLL)pvPnlHndl)->getprgGlobal(), 0, cDisp, sizeof(cDisp) );
	/* $SB_割付ｱﾄﾞﾚｽ取得 */
	PNLLDGetSysAddress( ((PPANEL_USER_DLL)pvPnlHndl)->getprgGlobal(), cBuff, 0, 1 );
	/* NSV5:QVGAの場合は２段に分けて表示する */
	if( wincmn->getcResolution() == 'Q' ){
		VLA_EvntWrite( SMEM_OM_SYS, AD_SB,  12, (short *)cDisp );
		/// todo 1.	2007.02.02 32文字使用
		VLA_EvntWrite( SMEM_OM_SYS, AD_SB2, 16, (short *)cBuff );
	}else{
		strcat( cDisp, cBuff );
		VLA_EvntWrite( SMEM_OM_SYS, AD_SB, 32, (short *)cDisp );
	}
	TRACE1(("$SB SET : %s\n", cDisp));

	// ＄ＳＷ割付
	memset( cDisp, 0x00, 64 );
	/* $SW_割付ﾎｽﾄ取得 */
	GetSystemMemoryHostName( ((PPANEL_USER_DLL)pvPnlHndl)->getprgGlobal(), 1, cDisp, sizeof(cDisp) );
	/* $SW_割付ｱﾄﾞﾚｽ取得 */
	PNLLDGetSysAddress( ((PPANEL_USER_DLL)pvPnlHndl)->getprgGlobal(), cBuff, 1, 1 );
	/* NSV5:QVGAの場合は２段に分けて表示する */
	if( wincmn->getcResolution() == 'Q' ){
		VLA_EvntWrite( SMEM_OM_SYS, AD_SW,  12, (short *)cDisp );
		/// todo 1.	2007.02.02 32文字使用
		VLA_EvntWrite( SMEM_OM_SYS, AD_SW2, 16, (short *)cBuff );
	}else{
		strcat( cDisp, cBuff );
		VLA_EvntWrite( SMEM_OM_SYS, AD_SW, 32, (short *)cDisp );
	}
	/// todo 2. [NSV700] NT互換ﾌﾟﾛｼﾞｪｸﾄの場合、$SE割付ｱﾄﾞﾚｽを表示する
	if( nNtCompat ) {
		/* $SE_割付ﾎｽﾄ取得 */
		if( ((PPANEL_USER_DLL)pvPnlHndl)->getprgGlobal()->GetWindowControlArea() ) {
			/// 設定あり
			GetSystemMemoryHostName( ((PPANEL_USER_DLL)pvPnlHndl)->getprgGlobal(), 2, cDisp, sizeof(cDisp) );
			/* $SE_割付ｱﾄﾞﾚｽ取得 */
			PNLLDGetSysAddress( ((PPANEL_USER_DLL)pvPnlHndl)->getprgGlobal(), cBuff, 2, 1 );
		} else {
			/// 空白（未設定）
			memset( cDisp, 0x00, sizeof(cDisp) );
			memset( cBuff, 0x00, sizeof(cBuff) );
		}
		/* NSV5:QVGAの場合は２段に分けて表示する */
		if( wincmn->getcResolution() == 'Q' ){
			VLA_EvntWrite( SMEM_OM_SYS, AD_SE,  12, (short *)cDisp );
			VLA_EvntWrite( SMEM_OM_SYS, AD_SE2, 16, (short *)cBuff );
		}else{
			strcat( cDisp, cBuff );
			VLA_EvntWrite( SMEM_OM_SYS, AD_SE, 32, (short *)cDisp );
		}
	}

	TRACE1(("$SW SET : %s\n", cDisp));
}

// ==========================================================================
/**
* SetPrjConfigの説明 \n
* プロジェクト設定画面のデータをアドレス（$TR）より取得してプロジェクト \n
* データをファイルに保存する\n
* 
* @param	void			*pHandle		0:部品ハンドル
* @param	PROJECT_FILE	mPrjData		外部変数
*											(I:プロジェクトデータ構造体)\n
*
* @return	なし\n
*
* @see		SYSTMENUOffEvent
*/
// ==========================================================================
void	SetPrjConfig(
   		void			*pvPnlHndl)		// ユーザ部品インターフェース構造体
{
	ASSERT(pvPnlHndl != NULL);

	PPANEL_USER_DLL		pPnlData = (PPANEL_USER_DLL) pvPnlHndl;
	PPANEL_RUN_GLOBAL	pprgGlobal = pPnlData->getprgGlobal();
	TCHAR			szPrjFile[_MAX_PATH];
	TCHAR			*pPrjName;
	TCHAR			szBuf[128];
	TCHAR			szTit[32];
	int				nSts = 0;
	BOOL			bret;
	short			nRet;

	/* 書き込み前には確認メッセージを表示する 2001.06.18 T.Shimizu */
	LoadString( 0, IDS_WRITE_YESNO, szBuf, sizeof(szBuf) );
	LoadString( 0, IDS_MSB_CONFIRM, szTit, sizeof(szTit) );
	nRet = MessageBox( pPnlData->getwnd(), szBuf, szTit, MB_YESNO | MB_ICONQUESTION );
	/* APT20-338 MessageBox戻り値の判断をIDYESに変更 2002.02.20 T.Shimizu */
	if ( nRet != IDYES ){ return; }

	/// プロジェクトファイル名を取得
	pPrjName = IPSSGetProjectFileName(pvPnlHndl);
	_tcscpy( szPrjFile, pPrjName );

	/* 起動時にプロジェクトデータ 2000.10.19 */
	if ( szPrjFile[3] == 0x0030 ){	/* fr0ならば起動時にプロジェクト無し */
		nSts = LoadString( 0, IDS_APPNAME, szTit, sizeof(szTit) );
		nSts = LoadString( 0, IDS_NO_PROJECTDAT, szBuf, sizeof(szBuf) );
		MessageBox( pPnlData->getwnd(), szBuf, szTit, MB_OK | MB_ICONINFORMATION );
		return;
	}

	/// 設定データを読み込んでプロジェクトファイルに書き込む
	bret = GetProjectFileData( szPrjFile, &mPrjData );

	/* 初期化してプロジェクトデータが無い場合の処理追加 2000.10.19 */
	if ( bret == FALSE ){
		nSts = LoadString( 0, IDS_APPNAME, szTit, sizeof(szTit) );
		nSts = LoadString( 0, IDS_NO_PROJECTDAT, szBuf, sizeof(szBuf) );
		MessageBox( pPnlData->getwnd(), szBuf, szTit, MB_OK | MB_ICONINFORMATION );
		return;
	}

	// 起動画面番号
	VLA_EvntRead( SMEM_OM_SYS, AD_FIRSTDSP, 1, (short *)&mPrjData.pnlSystem.wStartScreen );

	// 起動銘板番号 2002.09.26 T.Shimizu
	VLA_EvntRead( SMEM_OM_SYS, AD_STARTLANG, 1, (short *)&mPrjData.cOemPara[OEM_STARTLANG] );

	/* 入力ﾊﾟｯﾄﾞ使用時のﾊﾞｰｺｰﾄﾞ入力 */
	short TRValue = 0;
	VLA_EvntRead( SMEM_OM_SYS, AD_BCR_INPUT, 1, &TRValue );
	if (TRValue == 1) //バーコード入力無効
	{
		mPrjData.cOemPara[OEM_BCR_INPUT_BYTE] |= OEM_BCR_INPUT_BIT;
		pprgGlobal->getprojectdata()->cOemPara[OEM_BCR_INPUT_BYTE] |= OEM_BCR_INPUT_BIT;
	}
	else              //バーコード入力有効
	{
		mPrjData.cOemPara[OEM_BCR_INPUT_BYTE] &= ~OEM_BCR_INPUT_BIT;
		pprgGlobal->getprojectdata()->cOemPara[OEM_BCR_INPUT_BYTE] &= ~OEM_BCR_INPUT_BIT;
	}

	// Project file へ書き込む
	bret = SetProjectFileData( szPrjFile, &mPrjData );
	TRACE1(("ProjectFile Data Save (bret=%d)\n", bret));
	
//========================================================================================
// [NSV3 Porting] For Barcode input order, read value from memory and write it to the file
//========================================================================================
#ifdef _LINUX
	WORD	wBarIO = 0;
	SetIniFileData(pvPnlHndl, NULL, AptCfg_Barcode, &wBarIO);
#endif /*_LINUX*/

#ifdef NB_V1
	/* HMIIMP-2409 システムメニュー対応 */
	/* 現在のINIファイルをデフォルトにするためfr1へコピーする */
	system(STR_PTSE);
#endif

	/// 終了メッセージを表示する
	if ( bret ){
		nSts = LoadString( 0, IDS_MSB_CONFIRM, szTit, sizeof(szTit) );
		nSts = LoadString( 0, IDS_PRJCFG_WRT_END, szBuf, sizeof(szBuf) );
		MessageBox( pPnlData->getwnd(), szBuf, szTit, MB_OK );
	} else {
		nSts = LoadString( 0, IDS_APPNAME, szTit, sizeof(szTit) );
		nSts = LoadString( 0, IDS_MSG_SAVEERROR, szBuf, sizeof(szBuf) );
		MessageBox( pPnlData->getwnd(), szBuf, szTit, MB_OK | MB_ICONERROR );
	}
	TRACE1(("プロジェクトデータ書き込み完了\n"));
}

// ==========================================================================
//
// 機能		:	表示言語コメントの切換
//
// 返り値	:	無し
//
// 機能説明	:	変更された表示言語番号のコメントを切り替える
//
// 備考		:	
//
// ==========================================================================
void	ClickNowLangUpDn(
   		void			*pvPnlHndl)		// ユーザ部品インターフェース構造体
{
	PPANEL_USER_DLL	pPnlData = (PPANEL_USER_DLL) pvPnlHndl;
	ULONG			ulLang;

#ifdef _LINUX
	// 表示言語番号を取得する
	short	nLangNo;
	VLA_EvntRead( SMEM_OM_SYS, AD_MBNNO, 1, (short *)&nLangNo );
	// 言語説明をセットする
	VLA_EvntWrite( SMEM_OM_SYS, AD_MBNNAM, MAX_LANGUAGE_COMMENT, (short *)mPrjData.pnlSystem.szLangName[nLangNo] );
#else /*_LINUX*/
	/// 表示言語番号を取得する
	ulLang = IPSSVsmGetCWULong( pvPnlHndl, 66, 0);

	// 言語説明をセットする
	IPSSVsmSetCW( pvPnlHndl, 70, MAX_LANGUAGE_COMMENT*2, mPrjData.pnlSystem.szLangName[ulLang], 0);
#endif /*_LINUX*/

}
