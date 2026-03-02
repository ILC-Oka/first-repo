// ============================================================================
// @(h) CommFunc.cpp 		ver 02.00 ( 2001.08.01 清水　剛 )
// @(h) CommFunc.cpp 		ver 01.10 ( 2001.03.07 清水　剛 )
// @(h) CommFunc.cpp 		ver 01.01 ( 2000.09.04 清水　剛 )
// @(h) CommFunc.cpp 		ver 01.00 ( 1999.11.17 上原　智良 )

// @(s)
// プロジェクト共通関数群
// 本ファイルはプロジェクト内で共通して使用する
// 関数を集めたものである。
//
// ============================================================================

// 2000.09.04	ｉｎｉからＩＰテーブル読み出し時サイズが足りなかったので修正
// 2000.09.07	プロジェクト読み込み時に起動画面番号もEndian変換行うように修正
// 2000.09.22	デバイスモニタ用のメモリクリア関数追加
// 2000.10.03	バージョン表示処理作成
// 2000.10.10	ブザー設定でON=2,ERRON=1に変更（他の処理との整合性をとった）
// 2000.10.11	INIの文字列取得→数値変換時にキーをチェックするよう変更
// 2000.10.16	プロジェクトデータにマクロがある場合の処理追加
// 2001.03.07	コントラスト調整用関数追加
// 2001.03.13	特殊機能起動処理に対応
// 2001.08.01	CLK用にINI_TEXTNUM構造体定義データ追加
// 2002.07.29	圧縮画面ﾌｧｲﾙ展開処理改良(Comp_Fread.hを追加)
// ============================================================================

#include "runv3commoninclude.h"
//#include "nsbs.h"
//#define BOOL C_BOOL
//#define BOOLEAN C_BOOLEAN
//#include "FinsGW.h"
//#include "FgwGenlib.h"
#include "sys/stat.h"
//Finsgateway
#include "finsgateway_dummy.h"
#include <Fgw/finsgw.h>
#include <Fgw/FgwGenlib.h>
#include <Fgw/FgwProfile.h>			//NSV3 Porting
//#undef BOOLEAN
//#undef BOOL
#undef MAX_PATH
#undef MAKELONG

#define FGW_H
//#include <windows.h>
//#include <winuser.h>
//#include <WINUSER.H>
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
#define SYS_LANG_NUM_V6				2		// システム言語数 [NSV700]V7以下は、言語数2
//#include "Run.h"
//#include "IPSSRun.h"
#include "ProtUserFuncRun.h"
#include "resource.h"
#include "Apt_CommRun.h"
#include "WinToOs9.h"

#include "TableIniFunc.h"

#include "apthwchk.h"		/* ハードウェアチェック用 2000.10.03 */
#include "apt2api.h"		/* コントラスト調整用     2001.03.07 */
#include "ExtProg.h"		/* 外部プログラム実行用   2001.03.08 */
#include "Video_API_l.h"	/* ビデオ表示用			  2003.12.09 */
// 2002.7.29 H.Ishihara
#include "comp_fread.h"		// 圧縮画面ﾌｧｲﾙ展開改良(Comp_Fread)用
#include "LancRst.h"		/* LANｺﾝﾄﾛｰﾗ有無・RESET用 */
#include "devview.h"		/* USBﾃﾞﾊﾞｲｽ一覧取得用    */
//#include "NS_Launch.h"		/* ランチャー機能用       */
#include "CodeUtility.h"
#include "ComuConf.h"
#include "getTypeLEDBKL.h"	/* NS5-SQ(LEDバックライト)機種 2010.12.28 */

#ifdef NB_V1
#include "CpyStrCmn.h"
#endif

#define SYS_DBG_PRINT   0  ///< エラー情報出力用
#if SYS_DBG_PRINT
//#include <LIB/appdbg.h>
//#define SCREENSAVER_TRACE appdbg_printf
#define SYS_DBG_TRACE printf
#else
#define SYS_DBG_TRACE noFunc
#endif

// ==========================================================================
//	定数
// ==========================================================================

// 小型版対応時にバージョン表示処理変更 2001.03.13 T.Shimizu
//#define STR_VERSION			"NS12-TS%s  ｼｽﾃﾑﾊﾞｰｼﾞｮﾝ %s"
//#define STR_VERSION				"%s  ｼｽﾃﾑﾊﾞｰｼﾞｮﾝ %s"

// ==========================================================================
//	関数宣言
// ==========================================================================
void WINAPI IPSSPnlSetCaption( HWND hWnd, void *hWindow, WORD wMode);
VOID		Dm_MemTerm();


// ==========================================================================
//	変数宣言
// ==========================================================================
static char *pOrg;		/* プロジェクト情報保持領域 */
static char	*pPrjMacro;	/* プロジェクトマクロ情報領域 */
static long	lMacroSize;	/* プロジェクトマクロサイズ */

#define VIDEO_POS_X			0			/* X軸方向 */
#define VIDEO_POS_Y			1			/* Y軸方向 */
static int nVideoChangePos[2] = { 0 };	/* [NSV6262]ビデオ表示位置調整量 */

extern COMMON_DATA 	*wincmn;		/* OS-9専用共通データモジュール */

// ==========================================================================
//	内部関数宣言
// ==========================================================================
/// クリアする$TRの領域を取得する
static inline const int GetTRClearArea()
{
	if( IsXGAResolution() ){
		return SZ_SYSMENU_XGA_TR;
	}else{
		return SZ_SYSMENU_TR;
	}
}


/* INIファイル設定値の文字対応 */
#define CNT_INI_TEXTNUM			19		/*2008.09.11 [NSV810]外部調光対応のため変更 18→19*/
INI_TEXTNUM IniTextNum[CNT_INI_TEXTNUM] = {
	{ "TouchSound",  "OFF",       0 },
	{ "TouchSound",  "ON",        1 },
	{ "Buzzer",      "OFF",       0 },
	{ "Buzzer",      "ON",        2 },
	{ "Buzzer",      "ERRON",     1 },
	{ "BackLight",   "High",      4 },
	{ "BackLight",   "Mid",       3 },
	{ "BackLight",   "Out",       2 },	/*2008.09.11 [NSV810]外部調光対応のため追加*/
	{ "BackLight",   "Low",       1 },
	{ "Mode",        "None",      0 },
	{ "Mode",        "ScreenOFF", 1 },
	{ "AutoRevert",  "False",     0 },
	{ "AutoRevert",  "True",      1 },
	{ "Enter",       "Auto",      0 },
	{ "Enter",       "Manual",    1 },
	{ "AutoStart",   "Auto",      0 },
	{ "AutoStart",   "Manual",    1 },
	{ "STATUS",      "ON",        1 },
	{ "STATUS",      "OFF",       2 },
};


/**
* システムメニュー用作業領域（$TR）のクリア
* システム関連用作業領域を０(ZERO)クリアする
* NS15以外:$TR30～$TR770 NS15:$TR30～$TR810
*
* @param	none
*
* @return	void none
*
* @todo 1.	2008.07.07 [NSV810] NS15対応 $TR領域の拡張
*/
void Refresh_Sysmem(){
	short	*pnClr = NULL;

	/* 画面切り換え許可 */
	SetDspChg( 1 );
	TRACE1(("SetDspChg OK\n"));

	pnClr = ( short* )calloc( 1, GetTRClearArea() * 2 );

	TRACE1(("Refresh_System_memory(%08X)\n", pnClr));
	if ( pnClr == NULL ) return;
	VLA_EvntWrite( SMEM_OM_SYS, ADR_SYSMENU_TR, GetTRClearArea(), pnClr );
	NS_MEM_FREE( pnClr );
}

// ==========================================================================
//
// 機能		:	システムメニュー用作業領域（$TR）のクリア
//
// 返り値	:	無し
//
// 機能説明	:	システム関連用作業領域を０(ZERO)クリアする
//				( $TR30 - $TR800 )
//				連続モニタの時は$TR500-699,850-869を0x0007にセットする
//
// 備考     :   2000.09.22追加
//
// ==========================================================================
void Refresh_Sysmem_Dm( short nType){
	short	*pnClr;
	short	j;

	/* 画面切り換え許可 */
	SetDspChg( 1 );
	pnClr = (short *)malloc( SZ_SYSMENU_TR * 2 );
	if ( pnClr == NULL ) return;
	memset( pnClr, 0x00, SZ_SYSMENU_TR*2 );
	if ( nType == 2 ){	/* 連続モニタ データ */
		for( j=470 ; j<670 ; j++ ){
			pnClr[j] = 0x0007;			/* 色間接指定を灰色に設定 */
		}
	}
	else if ( nType == 5 ){	/* SwitchBox データ */
		for( j=510 ; j<526 ; j++ ){
			pnClr[j] = 0x000F;			/* 色間接指定を白に設定 */
		}
	}

	/* $TRに書き込む($TR30から770CH分) */
	VLA_EvntWrite (SMEM_OM_SYS,ADR_SYSMENU_TR,SZ_SYSMENU_TR,pnClr);

	if ( nType == 2 ){	/* 連続モニタ アドレス */
		VLA_EvntWrite (SMEM_OM_SYS,850,20,&pnClr[470]);
	}
	else if ( nType == 5 ){	/* SwitchBox データ */
		VLA_EvntWrite (SMEM_OM_SYS,1300,600,pnClr);
	}
	free( pnClr );
}

// ==========================================================================
//
// 機能		:	IniFile情報の取得
//
// 返り値	:	無し
//
// 機能説明	:	IniFile情報構造体の内容に従ってIniFileから情報を取得し、
//				指定されたアドレスにデータを書き込む
//
// 備考		:	読み込み値を格納するバッファのサイズはチェックしないので
//				サイズ不足の時は致命的なエラーが発生する
//
// ==========================================================================
void	GetIniFileData(
		void			*pvPnlHndl,		// ユーザ部品インターフェース構造体
		TCHAR			*pszIniFile,	// IniFile名
		PROFILE_INF		ProInf,			// IniFile取得用情報
		void			*pvData)		// 読み込み値
{
	ASSERT(pvData != NULL);

	DWORD			dwLen;
	TCHAR			szBuf[128];
	int				nSts;
	short			nSht;
	short			i;

	// iniファイルの読み込み
#ifdef _LINUX
	char	cWk[128];
	char	cIniFile[_MAX_PATH];
	if ( pszIniFile != NULL ){
		WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, pszIniFile, -1, cWk, 128, NULL, NULL);
	} else {
		strcpy( cWk, ProInf.szIni );
	}
	// 読み込みなので"ro"付きとする 2001.08.01
	if ( (cWk[1]=='f') && (cWk[2]=='r') ){
		strcpy( cIniFile, "/" );			//NSV3 porting: currect path is /fr0
		strcat( cIniFile, &cWk[1] );
	} else {
		strcpy( cIniFile, cWk );
	}

	TRACE1(("GET1 INI Start [%s]\n", cIniFile));
	dwLen = GetPrivateProfileString( ProInf.szSct,
									 ProInf.szKey,
									 ProInf.szDef,
									 cWk,
									 sizeof(cWk),
									 cIniFile);
	RemoveExtraR(cWk);		//[NSV3 Porting]: to remove extra '\r' from buffer
	TRACE1(("GET1 : Sct=%s, Key=%s, Def=%s, Data=%s\n",
			ProInf.szSct, ProInf.szKey, ProInf.szDef, cWk));
	MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, cWk, -1, szBuf, 128 );
#else /*LINUX*/
	dwLen = GetPrivateProfileString( ProInf.szSct,
									 ProInf.szKey,
									 ProInf.szDef,
									 szBuf,
									 sizeof(szBuf),
									 pszIniFile);
#endif /*LINUX*/

/* XXX */
	// データ種別毎に処理をする
	switch (ProInf.nType) {


	case INITYP_SHORT:

		// shortに変換する
		nSht = (short) _ttoi(szBuf);
		// CW１点書き込み
		if ( ProInf.lAddr >= 0 )
#ifdef _LINUX
			VLA_EvntWrite (SMEM_OM_SYS,ProInf.lAddr,1,&nSht);
#else /*LINUX*/
			nSts = IPSSVsmSetCWShort( pvPnlHndl, ProInf.lAddr, nSht, 0 );
#endif /*LINUX*/
		*((short *)pvData) = nSht;
		break;


	case INITYP_IP:
		short	i, nNo, nPos;
		short	*pnIP;

		// IPアドレスを分解する
		nNo = nPos = 0;
		pnIP = (short *) calloc( ProInf.lNum, sizeof(short) );
		for (i=0 ; ; i++) {
			if ( szBuf[i] == _T('.') ) {
				szBuf[i] = NULL;
				*(pnIP+nNo) = _ttoi( &szBuf[nPos] );
				if ( *(pnIP+nNo) < 0 ) *(pnIP+nNo) = 0;
				if ( *(pnIP+nNo) > 255 ) *(pnIP+nNo) = 255;
				nPos = i + 1;
				nNo ++;
			}
			else if ( szBuf[i] == NULL ) {
				*(pnIP+nNo) = _ttoi( &szBuf[nPos] );
				if ( *(pnIP+nNo) < 0 ) *(pnIP+nNo) = 0;
				if ( *(pnIP+nNo) > 255 ) *(pnIP+nNo) = 255;
				break;
			}
		}
		// 分解したIPアドレスを書き込む
		if ( ProInf.lAddr >= 0 )
#ifdef _LINUX
			VLA_EvntWrite( SMEM_OM_SYS, ProInf.lAddr, ProInf.lNum, pnIP );
#else /*LINUX*/
			nSts = IPSSVsmSetCW( pvPnlHndl, ProInf.lAddr, ProInf.lNum*2, (void *) pnIP, 0);
#endif /*LINUX*/
		memcpy( pvData, pnIP, ProInf.lNum*2 );
		free( pnIP );
		break;


	case INITYP_UNITEXT:
		// CW書き込み
		if ( ProInf.lAddr >= 0 )
#ifdef _LINUX
			VLA_EvntWrite( SMEM_OM_SYS, ProInf.lAddr, ProInf.lNum, (short *)szBuf );
#else /*LINUX*/
			nSts = IPSSVsmSetCW( pvPnlHndl, ProInf.lAddr, ProInf.lNum*2, (void *) szBuf, 0);
#endif /*LINUX*/
		_tcscpy( (TCHAR *)pvData, szBuf );
		break;

	/* データ：short、INI設定：文字列の対応（文字列取出しと数値変換） */
	case INITYP_TEXT:
		nSht=0;
		for( i=0 ; i<CNT_INI_TEXTNUM ; i++ ){
			if ( (strcmp( ProInf.szKey, IniTextNum[i].szKey )) != 0 ) continue;
			if ( (strcmp( cWk, IniTextNum[i].szData )) == 0 ){
				nSht = IniTextNum[i].nData;
				break;
			}
		}
		if ( i == CNT_INI_TEXTNUM ){	/* 文字列の数値変換不要 */
			strcpy( (char *)pvData, cWk );
		} else {						/* 文字列を数値へ変換   */
#ifdef _LINUX
			VLA_EvntWrite (SMEM_OM_SYS,ProInf.lAddr,1,&nSht);
#else /*LINUX*/
			nSts = IPSSVsmSetCWShort( pvPnlHndl, ProInf.lAddr, nSht, 0 );
#endif /*LINUX*/
		}
		break;
	default :
		break;
	}
}

// ==========================================================================
//
// 機能		:	システム言語番号をシステムメニューに設定
//
// 返り値	:	なし
//
// 機能説明	:	$TR50に現在のシステム言語番号を設定する
//
// ==========================================================================
void InitSystemLang()
{
	VLA_EvntWrite( SMEM_OM_SYS, AD_SYSLANG, 1, wincmn->getpnSysLangType() );//	VLA_EvntWrite( SMEM_OM_SYS, AD_SYSLANG, 1, &wincmn->nSysLangType );
}


//////////////////////////////////////////////////////////////////////////////
/**
 * GetSystemLangの説明\n
 * システム言語番号取り出し\n
 * /r0/etc/system.iniからシステム言語番号を取得する
 *
 * @return short	システム言語番号	0:Japanese 1:English 2:Chinese\n
 *
 * @see				OmKeyOnEvent\n
 *					ForOmronRunInitProcs\n
 *
 *
 * @todo1.2006.5.26	[NSV7.0] キーボード中国語移植対応\n
 */
short GetSystemLang()
{
	char	cIniData[32] = {0};
	int		nLen = 0;
	short	nLang = LANG_ENG;
	short	nKeyboard = 0;

	nLen = GetPrivateProfileString( "Language", "LangNum", "0",
								 		 cIniData, 32, "/fr0/etc/System.ini");				//[NSV3 Porting]: correct location of file
	RemoveExtraR(cIniData);		//[NSV3 Porting]: to remove extra '\r' from buffer
	if ( nLen > 0 ){
		nLang = atoi( cIniData );
	} else {
		nLang = LANG_JPN;
	}

	///todo1.2006.5.26	今後の多言語対応に向け、処理を改造
	switch(nLang){
		case LANG_JPN:
			nLang = LANG_JPN;
			nKeyboard = 1;
//====================================================
// [NSV3 Porting] setting japanese keymap(while project loading) for hardware keyboard if system language is japanese
//====================================================
//#ifdef _LINUX
//			system("setxkbmap -rules /usr/local/XSGX/share/X11/xkb/rules/evdev -model jp106 -layout jp");
//#endif
			VLA_EvntWrite( SMEM_OM_TR, AD_SYSTEMLANG, 1, &nLang );
			VLA_EvntWrite (SMEM_OM_SYS,AD_KEYBORAD,1,&nKeyboard);
			TRACE1(("nLang = %d\n",nLang));
			break;
		case LANG_ENG:
			nLang = LANG_ENG;
			VLA_EvntWrite( SMEM_OM_TR, AD_SYSTEMLANG, 1, &nLang );
			TRACE1(("nLang = %d\n",nLang));
			break;
		case LANG_CHN:
			nLang = LANG_CHN;
			nKeyboard = 1;
			VLA_EvntWrite( SMEM_OM_TR, AD_SYSTEMLANG, 1, &nLang );
			VLA_EvntWrite (SMEM_OM_SYS,AD_KEYBORAD,1,&nKeyboard);
			TRACE1(("nLang = %d\n",nLang));
			break;
		default:///<システム言語最大数より大きい場合英語になる。
			VLA_EvntWrite( SMEM_OM_TR, AD_SYSTEMLANG, 1, &nLang );

			break;
	}

	return( nLang );
}

// ==========================================================================
/**
* ChgSystemLanguage(システム言語切換)\n
*   $TR50から切り替えるシステム言語番号を取得する
*   NSV6:ﾌﾟﾛｼﾞｪｸﾄﾊﾞｰｼﾞｮﾝがVer1.10以前の場合は日時ﾌｫｰﾏｯﾄ変更処理を呼び出す
*
* @param	 void*		pvPnlHndl	I:部品ハンドル
*
* @return	 なし
*
* @see SYSTMENUOffEvent
* @todo 1. 2005.11.01 [NSV623A] : ﾗﾀﾞｰﾓﾆﾀ高速起動対応
* @todo 2. 2005.12.08 [NSV660] : APT05-022 市場不具合修正
* @todo 3. 2006.06.21 [NSV670]多言語(ﾏﾙﾁﾊﾞｲﾄ/ﾕﾆｺｰﾄﾞをﾃﾞｰﾀﾓｼﾞｭｰﾙ化)
* @todo 4. 2006.5.26  [NSV700]  : 中国語キーボード移植対応
* @todo 5. 2007.7.19  [NSV700]  : 日英以外の言語切換は、Ver7以降とする
*/
// ==========================================================================
void ChgSystemLanguage(
	void			*pvPnlHndl )		// ユーザ部品インターフェース構造体
{
	ASSERT(pvPnlHndl != NULL);

	short	nNewLang 	= 0, nOrgLang = 0;
	short	nKeyboard 	= 0;
	int		nret 		= 0;
	char	cLang[8]	="";
	TCHAR	szTit[16]	={0};
	TCHAR	szMes[192]	={0};
	WORD	nMaxLang	=0;
	PPANEL_USER_DLL		pPnlData = (PPANEL_USER_DLL)pvPnlHndl;

	VLA_EvntRead( SMEM_OM_SYS, AD_SYSLANG, 1, &nNewLang );

	/* todo 5. プロジェクトバージョンにより、選択言語を制限する */
	/* システム言語数以上の値を取得した場合は何もしない */
	if( IPSSGetProjectVersion( pvPnlHndl ) < 0x700 ) {
		nMaxLang = SYS_LANG_NUM_V6;				/// Ver7以下は、日英のみ
	} else {
		nMaxLang = PNLGetSysLangNum();			/// Ver7以降は、8カ国
	}
	if ( nNewLang >= nMaxLang ){
		/* プロジェクトで未サポートの言語が指定されたのでエラーにする */
		LoadString( 0, IDS_APPNAME, szTit, sizeof(szTit) );
		LoadString( 0, IDS_LANG_ERROR, szMes, sizeof(szMes) );
		MessageBox( pPnlData->getwnd(), szMes, szTit, MB_OK );
		return;
	}

	/* 今のシステム言語と同じ場合は何もしない */
	if ( wincmn->getnSysLangType() == nNewLang ){
		return;
	}

	nOrgLang = wincmn->getnSysLangType();	/// 現在の言語保持
//====================================================
// [NSV3 Porting] setting keymap for hardware keyboard in accordance to the changed language
//====================================================
#ifdef _LINUX
	if(nOrgLang == LANG_JPN)   // set english keymap if new system language is not japanese
		system("setxkbmap -rules /usr/local/XSGX/share/X11/xkb/rules/evdev -model pc105 -layout us");
	if(nNewLang == LANG_JPN)  // set japanese keymap if new system language is japanese
		system("setxkbmap -rules /usr/local/XSGX/share/X11/xkb/rules/evdev -model jp106 -layout jp");
#endif
	/* 言語切り換え確認メッセージを表示する */
	LoadString( 0, IDS_APPNAME, szTit, sizeof(szTit) );
	LoadString( 0, IDS_CHG_SYSLANG, szMes, sizeof(szMes) );
	nret = MessageBox( pPnlData->getwnd(), szMes, szTit, MB_YESNO );
	/* APT20-338 MessageBox戻り値の判断をIDYESに変更 2002.02.20 T.Shimizu */
	if ( nret != IDYES ){
		return;
	}

	/* 言語切り換えを実施する */
	/// [NSV670] 2006.07.08 : 多言語化対応
	IPSSSetLangResource( pvPnlHndl, nNewLang );
	SetAddMemSize();					// 増設メモリサイズ取得
	sprintf( cLang, "%d", nNewLang );
	nret = WritePrivateProfileString( "Language",
									  "LangNum",
									  cLang,
									  "/fr0/etc/System.ini" );				//[NSV3 Porting]: correct location of file
//=============================================================================================
// [NSV3 Porting] <On reset after language change in SysMenu .ini file was getting corrupted >
//=============================================================================================
#ifdef _LINUX
	sync();
#endif/*_LINUX*/
	/* todo 1. 2005.11.01 [NSV623A]ﾗﾀﾞｰﾓﾆﾀへ切替えて戻ったとき/r0みて言語切替してしまうため/r0も変更しておく必要あり */
	nret = WritePrivateProfileString( "Language",
									  "LangNum",
									  cLang,
									  "/fr0/etc/System.ini" );				//[NSV3 Porting]: correct location of file
//=============================================================================================
// [NSV3 Porting] <On reset after language change in SysMenu .ini file was getting corrupted >
//=============================================================================================
#ifdef _LINUX
	sync();
#endif/*_LINUX*/
	// todo 2. ユーザが更新可能なようにパーミッション変更しておく
#ifndef _LINUX												// Not required
	chmod( "/fr0/etc/System.ini" , 0x0333 );				//[NSV3 Porting]: correct location of file
#endif

#ifdef NB_V1
	/* HMIIMP-2409 システムメニュー対応 */
	/* 現在のINIファイルをデフォルトにするためfr1へコピーする */
	system(STR_SYST);
#endif
	/* 仮想キーボードの日本語用キー表示有無設定 */
	///todo3.2006.5.26 中国語のときも&TR999に1を書き込む
	if ( nNewLang == LANG_JPN || nNewLang == LANG_CHN ){
		nKeyboard = 1;
	} else {
		nKeyboard = 0;
	}
	VLA_EvntWrite (SMEM_OM_SYS,AD_KEYBORAD,1,&nKeyboard);

	/* 言語番号を$TR998に保持 2005.10.03 */
	VLA_EvntWrite( SMEM_OM_TR, AD_SYSTEMLANG, 1, &nNewLang );

	/* NSV6:システム言語変更時に日時フォーマット変更処理を呼び出す */
	ChgDateTimeFormat( IPSSGetProjectVersion(pvPnlHndl) );

	/* ロードし直す必要がない場合は何もしない */
	/* 日・英・伊・独・仏・スペインは同一のグループなのでこの相互間での切り替えではロードし直さない */
	int nTmpLangOriginal = nOrgLang < LANG_CHN ? 0 : nOrgLang;
	int nTmpLangNew      = (wincmn->getnSysLangType()<LANG_CHN) ? 0 : wincmn->getnSysLangType();
	if ( nTmpLangOriginal != nTmpLangNew )
	{
		/// ﾏﾙﾁﾊﾞｲﾄ／ﾕﾆｺｰﾄﾞ変換用ﾊﾝﾄﾞﾙ開放
		UnLoadConvM_to_W( wincmn ) ;
		/// ﾏﾙﾁﾊﾞｲﾄﾕﾆｺｰﾄﾞ変換用ﾃﾞｰﾀをﾛｰﾄﾞする
		LoadConvM_to_W( wincmn, wincmn->getnSysLangType() ) ;
	}

	/* 言語切り換え終了メッセージを表示する */
	LoadString( 0, IDS_END_SYSLANG, szMes, sizeof(szMes) );
	MessageBox( pPnlData->getwnd(), szMes, szTit, MB_OK );
	IPSSDispAllPage( pvPnlHndl, 1, NULL );

	return;
}

// ==========================================================================
int	GetIniData(
		INI_INF			IniInf,			// IniFile取得用情報
		char			*pData)			// 読み込み値
{
	short			nCnt;
	DWORD			dwLen;
	error_code		ec = 0;

	// 読み込みなので"ro"付きとする 2001.08.01
	char cIniFile[64];
	if ( (IniInf.szIni[1]=='f') && (IniInf.szIni[2]=='r') ){
		strcpy( cIniFile, "/" );			//NSV3 porting: to have currect path /fr0/etc/System.ini
		strcat( cIniFile, &IniInf.szIni[1] );
	} else {
		strcpy( cIniFile, IniInf.szIni );
	}

	// iniファイルの読み込み
	if  ( IniInf.szKey[0] == NULL ){
		ec = getLineOfTable( cIniFile, pData, IniInf.szSct, 1 );	/* 号機は１固定 */
	}
	else{
		/* IPTableの情報は大きい場合があるためバッファ拡大 2000.09.04 */
		if ( !strcmp( IniInf.szKey, "IpTable" ) )					{ nCnt = SZ_INI_IPTABLE; }
		else if( !strcmp( IniInf.szKey, "CommunicationPass" ) )		{ nCnt = SZ_INI_ROUTEPATH; }//V800 CJ2対応 kajikawa
		else														{ nCnt = SZ_INI_NORMAL; }
		TRACE1(("GET2 INI Start [%s]\n", cIniFile));
		dwLen = GetPrivateProfileString( IniInf.szSct,
										 IniInf.szKey,
										 IniInf.szDef,
										 pData,
										 nCnt,
										 cIniFile);
		RemoveExtraR(pData);		//[NSV3 Porting]: to remove extra '\r' from buffer
		TRACE1(("GET2 : Sct=%s, Key=%s, Def=%s, Data=%s\n",
				IniInf.szSct, IniInf.szKey, IniInf.szDef, pData));
	}
	return( ec );
}

// ==========================================================================
//
// 機能		:	IniFileへの情報書き出し
//
// 返り値	:	無し
//
// 機能説明	:	IniFile情報構造体の内容に従ってIniFileから情報を取得し、
//				指定されたアドレスにデータを書き込む
//
// 備考		:	読み込み値を格納するバッファのサイズはチェックしないので
//				サイズ不足の時は致命的なエラーが発生する
//
/**
* @todo 1. 2005.12.08 [NSV660] : APT05-022 市場不具合修正
*/
// ==========================================================================
void SetIniFileData(
		void			*pvPnlHndl,		// ユーザ部品インターフェース構造体
		TCHAR			*pszIniFile,	// IniFile名
		PROFILE_INF		ProInf,			// IniFile取得用情報
		void			*pvData)		// 書き込み値
{
	ASSERT(pvData != NULL);

	BOOL			bRet;
	TCHAR			szBuf[128] = { '\0' };
	short			nSht;
	short			i;

/* XXX */
	// データ種別毎に処理をする
	switch (ProInf.nType) {

	case INITYP_SHORT:

		if ( ProInf.lAddr >= 0 )
#ifdef _LINUX
			VLA_EvntRead( SMEM_OM_SYS, ProInf.lAddr, 1, &nSht );
#else /*_LINUX*/
			nSht = IPSSVsmGetCWShort( pvPnlHndl, ProInf.lAddr, 0 );
#endif /*_LINUX*/
		else
			nSht = *((short *)pvData);
		_stprintf( szBuf, _T("%d"), nSht);
		break;

	case INITYP_IP:
		short	nIP[4];

		if ( ProInf.lAddr >= 0 )
#ifdef _LINUX
			VLA_EvntRead( SMEM_OM_SYS, ProInf.lAddr, ProInf.lNum, nIP );
#else /*_LINUX*/
			IPSSVsmGetCW( pvPnlHndl, ProInf.lAddr, ProInf.lNum*2, (void *) nIP, 0);
#endif /*_LINUX*/
		else
			memcpy( nIP, pvData, ProInf.lNum*2 );
		_stprintf( szBuf, _T("%d.%d.%d.%d"), nIP[0], nIP[1], nIP[2], nIP[3] );
		break;

	case INITYP_UNITEXT:
		memset( szBuf, 0, sizeof(szBuf) );
		if ( ProInf.lAddr >= 0 )
#ifdef _LINUX
			VLA_EvntRead( SMEM_OM_SYS, ProInf.lAddr, ProInf.lNum, (short *)szBuf );
#else /*_LINUX*/
			IPSSVsmGetCW( pvPnlHndl, ProInf.lAddr, ProInf.lNum*2, (void *) szBuf, 0);
#endif /*_LINUX*/
		else
			_tcscpy( szBuf, (TCHAR *)pvData);
		break;

	/* データ：short、INI設定：文字列の対応（数値を文字変換）*/
	case INITYP_TEXT:
		if ( ProInf.lAddr >= 0 ){
#ifdef _LINUX
			VLA_EvntRead( SMEM_OM_SYS, ProInf.lAddr, 1, &nSht );
#else /*_LINUX*/
			nSht = IPSSVsmGetCWShort( pvPnlHndl, ProInf.lAddr, 0 );
#endif /*_LINUX*/
		} else {
			nSht = *((short *)pvData);
		}

		for( i=0 ; i<CNT_INI_TEXTNUM ; i++ ){
			if ( (strcmp( ProInf.szKey, IniTextNum[i].szKey )) == 0 &&
			     nSht == IniTextNum[i].nData ){
				MultiByteToWideChar( CP_ACP, MB_PRECOMPOSED, IniTextNum[i].szData, -1, szBuf, 128 );
				break;
			}
		}
		break;

	/* データ：short(タイムアウト値＝タイムアウト値×1000-100) 2000.11.08 */
	case INITYP_TIMEOUT:
		if ( ProInf.lAddr >= 0 )
			VLA_EvntRead( SMEM_OM_SYS, ProInf.lAddr, 1, &nSht );
		else
			nSht = *((short *)pvData);
		nSht = (nSht * 1000) - 100;
		_stprintf( szBuf, _T("%d"), nSht);
		break;

	default :
		break;
	}

	// iniファイルに書き込む
#ifdef _LINUX
	char	cWk[128];
	char	cIniFile[_MAX_PATH];
	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szBuf, -1, cWk, 128, NULL, NULL);
	if ( pszIniFile != NULL )
		WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, pszIniFile, -1, cIniFile, 128, NULL, NULL);
	else
		strcpy( cIniFile, ProInf.szIni );
    TRACE1(("WriteINI1 : Sct=%s, Key=%s, Data=%s\n",
			ProInf.szSct, ProInf.szKey, cWk));
	bRet = WritePrivateProfileString( ProInf.szSct,
									  ProInf.szKey,
									  cWk,
									  cIniFile);
	// todo 1. ユーザが更新可能なようにパーミッション変更しておく
//=============================================================================================
// [NSV3 Porting] <On reset after language change in SysMenu .ini file was getting corrupted >
//=============================================================================================
#ifdef _LINUX
	sync();
#endif/*_LINUX*/	// todo 1. ユーザが更新可能なようにパーミッション変更しておく
#ifndef _LINUX							// not required
	chmod( cIniFile, 0x0333 );
#endif
#if DEBUGMASK & DEBUG1
{
struct stat Buf;
int nRet;
nRet = stat( cIniFile, &Buf );
printf( "stat Ret=%d, errno=%d\n", nRet, errno );
printf( "WriteINI1 : WritePrivateProfileString Ret=%d\n", bRet );
}
#endif /* DEBUGMASK & DEBUG1 */
#else /*LINUX*/
	bRet = WritePrivateProfileString( ProInf.szSct,
									  ProInf.szKey,
									  szBuf,
									  pszIniFile);
#endif /*LINUX*/

}

// ==========================================================================
/**
* @todo 1. 2005.12.08 [NSV660] : APT05-022 市場不具合修正
*/
int SetIniData(
		INI_INF			IniInf,			// IniFile取得用情報
		char			*pData)			// 読み込み値
{
	DWORD			dwLen;
	error_code		ec = 0;

	// iniファイルの書き出し
    TRACE1(("WriteINI2 : Sct=%s, Key=%s, Data=%s ",
			IniInf.szSct, IniInf.szKey, pData));
	if  ( IniInf.szKey[0] == NULL ){
		ec = setLineOfTable( IniInf.szIni, pData, IniInf.szSct, 1 );	/* 号機は１固定 */
	}
	else{
		dwLen = WritePrivateProfileString( IniInf.szSct,
										   IniInf.szKey,
										   pData,
										   IniInf.szIni);
//=============================================================================================
// [NSV3 Porting] <On reset after language change in SysMenu .ini file was getting corrupted >
//=============================================================================================
#ifdef _LINUX
	sync();
#endif/*_LINUX*/
	}

// 2006.06.13	CB/273対応
// if文のTRUE側を通ってもパーミッションを変更するようにする
	// todo 1. ユーザが更新可能なようにパーミッション変更しておく
#ifndef _LINUX
	chmod( IniInf.szIni, 0x0333 );
#endif
    TRACE1(("=> [Ret=%ld, ec=%ld]\n", dwLen, ec));

	return( ec );
}

// ==========================================================================
/**
* GetProjectFileDataの説明 \n
* 指定したファイル名をプロジェクトデータとして読み込む \n
* システムメニューで使用するデータのみエンディアン変換する\n
*
* @param	TCHAR			*szFile		I:プロジェクトファイル名
* @param	PROJECT_FILE	PrjData		O:プロジェクトデータ構造体\n
*
* @return	BOOL	TRUE : プロジェクトデータ読み込み成功\n
*					FALSE: プロジェクトデータ読み込み失敗
*
* @see		GetPrjConfig, GetNowPassWord
*/
// ==========================================================================
BOOL	GetProjectFileData(
		TCHAR			*szFile,		// Project File名
		PROJECT_FILE	*PrjData)		// Project File構造体
{
	ASSERT(szFile != NULL);
	ASSERT(PrjData != NULL);

	FILE	*fp;
	long	lBufSize = sizeof(PROJECT_FILE);
	long	lRdSize;
	BOOL	bRsts = FALSE;
	short	i;
	short	j;
	int 	nRet;
	struct	stat StatBuf;

	/// Project file read
#ifdef _LINUX
	char	cFile[_MAX_PATH];
	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szFile, -1, cFile, 128, NULL, NULL);
    TRACE1(("Project File Name : %s\n", cFile));
	/* プロジェクトマクロ情報初期化 2000.10.16 */
	if ( pPrjMacro ){
		free( pPrjMacro );
		pPrjMacro  = NULL;
	}
	lMacroSize = 0;

	/* ステータス取得 2000.10.16 */
	nRet = stat( cFile, &StatBuf );
	if (( fp = fopen( cFile, "rb" )) != NULL ) {
		if( pOrg == NULL ) pOrg = (char *)malloc(SZ_PROJECT_FILE);
		if( pOrg != NULL){
			if ( fread( (void *)pOrg, SZ_PROJECT_FILE, 1, fp ) == 1 ){
				cpy_PROJECT_FILE( (void *)PrjData, (void *)pOrg );
				/* パスワードと表示銘板番号のみ変換（書き込みの可能性あり） */
				/* ===== パスワード ===== */
				for( i=0 ; i<PASSWORD_MAX ; i++ ){
					for( j=0 ; j<PASSWORD_LEN ;	j++ ){
						IPSSChgEndian16( (short *)&PrjData->szPassword[i][j] );
					}
				}
				/* ===== 起動画面番号変換追加 2000.09.07 ===== */
				IPSSChgEndian16( (short *)&PrjData->pnlSystem.wStartScreen );
				/* ===== 起動銘板番号変換追加 2002.09.26 ===== */
				IPSSChgEndian16( (short *)&PrjData->cOemPara[OEM_STARTLANG] );

				bRsts = TRUE;
			}
			else{
				TRACE1(("Project File Read Error\n"));
				if ( pOrg ) free(pOrg);
				pOrg = NULL;
			}
		}
		/* プロジェクトマクロ情報読み込み 2000.10.16 */
		if ( StatBuf.st_size > SZ_PROJECT_FILE+1 ){
			lMacroSize = StatBuf.st_size - (SZ_PROJECT_FILE+1);
			TRACE1(("\n <<<<< Macro Size = %ld (Prj=%ld) >>>>>\n",
					lMacroSize, StatBuf.st_size));
			pPrjMacro = (char *)malloc(lMacroSize);
			TRACE1((" <<<<< Macro Buff = %08X >>>>>\n", pPrjMacro));
			if( pPrjMacro != NULL){
				nRet = fread( (void *)pPrjMacro, lMacroSize, 1, fp );
			}
			TRACE1((" <<<<< Macro Read = %08X [Size=%ld] [Ret=%ld] >>>>>\n\n",
					pPrjMacro, lMacroSize, nRet));
		}
		fclose( fp );
	}
	else{
		TRACE1(("Project File Open Error (%s)\n", cFile));
	}
#else /*_LINUX*/
	if (( fp = _tfopen( szFile, _T("rb") )) != NULL ) {
		lRdSize = fread( (void *)PrjData, sizeof(char), lBufSize, fp );
		fclose( fp );
		if ( lRdSize == lBufSize )
			bRsts = TRUE;
else
MessageBox( NULL, _T("Read size unmatch"), _T("GetProject"), MB_OK | MB_ICONINFORMATION );
	}
else
MessageBox( NULL, _T("Open Error"), _T("GetProject"), MB_OK | MB_ICONINFORMATION );
#endif /*_LINUX*/

	if ( bRsts == FALSE )
		memset( PrjData, 0, lBufSize );

	return ( bRsts );
}

// ==========================================================================
//
// 機能		:	プロジェクトファイル名が読み込み専用の場合は書き込み可にする
//
// 返り値	:	無し
//
// ==========================================================================
short CheckProjectFileName(
	char	*pFile )		// プロジェクトファイル名
{
	ASSERT(pFile != NULL);

	int		nlen;
	short	nDrvNo=1;

	nlen = strlen( pFile );
	if ( pFile[0]=='/' && pFile[1]=='r' && pFile[2]=='o' ){
		nlen -= 3;
		memmove( &pFile[1], &pFile[4], nlen );
	}
	if ( pFile[0]=='/' && pFile[1]=='f' && pFile[2]=='r' ){
		if ( pFile[3] == '1' ) nDrvNo = 1;
		else				   nDrvNo = 2;
		nlen -= 4;
		memmove( &pFile[0], &pFile[4], nlen+1 );
	}

	return( nDrvNo );
}
// ==========================================================================
//
// 機能		:	Project情報の保存
//
// 返り値	:	無し
//
// 機能説明	:	INTACORE Project file (.IPP) を保存する
//
// 備考		:
//
// ==========================================================================
BOOL	SetProjectFileData(
		TCHAR			*szFile,		// Project File名
		PROJECT_FILE	*PrjData)		// Project File構造体
{
	ASSERT(szFile != NULL);

	FILE	*fp;
	long	lBufSize = sizeof(PROJECT_FILE);
	long	lWtSize;
	BOOL	bRsts = FALSE;
	short	nDrvNo;

	/// Project file write
#ifdef _LINUX
	char	cFile[_MAX_PATH];
	char	cOrgName[_MAX_PATH];
	char	cPutName[_MAX_PATH];
	char	cTempName[_MAX_PATH];
	int		nlen;
	int     ret;

	path_id    		path;                     // パスID
	gs_diskfree_pb  freestat;                 // パラメータブロック

	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szFile, -1,
						cFile, 128, NULL, NULL);

	/* ドライブ番号を取得するように変更 2001.05.16 T.Shimizu */
#ifndef _LINUX
	nDrvNo = CheckProjectFileName( cFile );
	sprintf( cOrgName,  "/fr%d%s", nDrvNo, cFile );
#else
	sprintf( cOrgName,  "%s", cFile );				//[NSV3 Porting]: to have .IPP file name
#endif

	/* APT01-030 サイズチェック処理追加 2001.06.07 T.Shimizu */
	if ( nDrvNo == 1 ){
#ifndef _LINUX
		ret = _os_open("/fr1", FAM_DIR, &path);   		// fr1オープン
#else
		ret = access("/fr1", F_OK);				//[NSV3 Porting]: to check whether path available or not
#endif
		if( ret != 0 ){                           		// オープンエラー処理
			_os_close( path );                    		// fr1クローズ
		}else{
			_os_getstat(path,SS_DISKFREE,&freestat);	// /fr1のステータスを求める
			_os_close( path );                      	// /fr1クローズ
			/* freestat.bavailはﾌﾞﾛｯｸ数で1ﾌﾞﾛｯｸ512Byte 65KB以下なら/fr2に変更 */
			if ( freestat.bavail < 130 ){
				nDrvNo = 2;
			}
		}
	}
#ifndef _LINUX
	sprintf( cTempName, "/fr%d%s", nDrvNo, cFile );
	sprintf( cPutName,  "/fr%d%s", nDrvNo, MAKE_PROJ_FNAME_TMP );
#else
	sprintf( cTempName, "%s", cFile );									//[NSV3 Porting]
	sprintf( cPutName,  "%s", "/fr1/"MAKE_PROJ_FNAME_TMP );
#endif
	/* cOrgNamge:/fr1/Project.ipp, cTempName:/fr1/Project.ipp, cPutName:/fr0/Project0.tmp */
	/* 2001.05.30 mod by S.Nakata : APT01-xxx 5/28修正ﾚﾋﾞｭｰ結果反映 */

	/* パスワードと起動画面と表示銘板の変換はput_PROJECT_FILEで行われる*/
    TRACE1(("PrjFile = %s  Temp = %s Put = %s\n",
			cOrgName, cTempName, cPutName));
	/* /fr1/Project0.tmpに書き込む */
	if (( fp = fopen( cPutName, "wb" )) != NULL ) {
		lWtSize = put_PROJECT_FILE( (void *)pOrg, (void *)PrjData, fp,
									pPrjMacro, lMacroSize );
		fclose( fp );

		/* 失敗した場合 /fr1 なら /fr2 でリトライ 2001.05.16 T.Shimizu */
		if ( lWtSize == 1 ){
			bRsts = TRUE;
		} else {
WRITE_FR2:;
			if ( nDrvNo == 1 ){
				unlink( cPutName );
				sprintf( cPutName, "/fr2%s", MAKE_PROJ_FNAME_TMP );
				sprintf( cTempName, "/fr2%s", cFile );
				TRACE1(("PrjFile = %s  Temp = %s Put = %s\n",
						cOrgName, cTempName, cPutName));
				if (( fp = fopen( cPutName, "wb" )) != NULL ) {
					lWtSize = put_PROJECT_FILE( (void *)pOrg, (void *)PrjData, fp,
												pPrjMacro, lMacroSize );
					fclose( fp );
					if ( lWtSize == 1 ){
						bRsts = TRUE;
					}
				}
			}
		}
	} else {
		/* fopenでエラーとなることがあるようだ */
		goto WRITE_FR2;
	}
	Sleep( 100 );
	if ( bRsts == TRUE ){
		/* 成功 IPP削除後に、ﾃﾝﾎﾟﾗﾘｰから最終書き込み先IPPﾌｧｲﾙにﾘﾈｰﾑ */
		TRACE1(("OK PrjFile = %s  Temp = %s Put = %s\n", cOrgName, cTempName, cPutName));
#ifndef _LINUX		//[NSV3 Porting]: to resolve Planio 206
		if ( unlink( cOrgName ) != 0 ) return (FALSE);
#else
		struct stat stats;
		stat(cOrgName, &stats);
#endif
		if ( rename( cPutName, cTempName ) != 0 ) return (FALSE);
		//========================================================================================
		//  [NSV3 Porting] :Planio 206 resolved
		//========================================================================================
#ifdef _LINUX
		chmod(cTempName, stats.st_mode);		//[NSV3 Porting]: to resolve Planio 206
#endif
		Sleep( 100 );
	}
	else{
		TRACE1(("NG PrjFile = %s  Temp = %s Put = %s\n",
				cOrgName, cTempName, cPutName));
		/* 失敗 ﾃﾝﾎﾟﾗﾘｰﾌｧｲﾙ消去 */
		unlink( cPutName );
	}
#else /*LINUX*/
	if ( ( fp = _tfopen( szFile, _T("wb") ) ) != NULL ) {
		lWtSize = fwrite( (void *)PrjData, sizeof(char), lBufSize, fp );
		fclose( fp );
		if ( lWtSize == lBufSize )
			bRsts = TRUE;
else
MessageBox( NULL, _T("Write size unmatch"), _T("SetProject"), MB_OK | MB_ICONINFORMATION );
	}
else
MessageBox( NULL, _T("Open Error"), _T("SetProject"), MB_OK | MB_ICONINFORMATION );
#endif /*LINUX*/

	return ( bRsts );

}

// ==========================================================================
//
// 機能		:	Project情報のマクロデータ解放
//
// 返り値	:	無し
//
// 機能説明	:	INTACORE Project file (.IPP) から取得したマクロを解放する
//
// 備考		:	APT01-190対策
//
// ==========================================================================
BOOL	FreeMacroData()
{
	if ( pPrjMacro ){
		free( pPrjMacro );
		pPrjMacro  = NULL;
		lMacroSize = 0;
		TRACE1(("\n <<<<< Macro Data Clear! >>>>>\n\n", lMacroSize));
		return( TRUE );
	}
	return( FALSE );
}

// ==========================================================================
//
// 機能		:	サンプル画面表示設定
//
// 返り値	:	無し
//
// 機能説明	:	PANEL_RUN_GLOBAL構造体のnMessageValidフラグをＯＮして
//				画面サンプル表示可能状態とする
//
//				↓
//
//				テストモードの機能を使用したほうが良い（#define OLD_TEST）
//
// ==========================================================================
void	SetSampleDisp(
		void			*pvPnlHndl,		// ユーザ部品インターフェース構造体
		short			nSample,   		// サンプルON/OFF
		short			nCaption,		// アドレス表示ON/OFF
		short			nHostView )		// 2008.01.28 ﾎｽﾄ名称表示ON/OFF
{
	ASSERT(pvPnlHndl != NULL);

	PPANEL_USER_DLL		pPnlData = (PPANEL_USER_DLL) pvPnlHndl;
	PPANEL_RUN_GLOBAL	pprgGlobal = pPnlData->getprgGlobal();
	short				nwk;

	MSG				MsgSts;
	BOOL 			bRet;

	// テストモード設定／解除
	pprgGlobal->setmessagevalid(nSample  & 0x0001);
	pprgGlobal->settestmode(nSample  & 0x0001);
    TRACE1(("pprgGlobal=%08X, nTestMode=%04X, nMessageValid=%04X\n",
			pprgGlobal, pprgGlobal->gettestmode(), pprgGlobal->getmessagevalid()));

	// アドレス表示設定／解除
	if ( pprgGlobal->getcaption() != ( nCaption & 0x0001 ) ){
		pprgGlobal->setcaption( nCaption & 0x0001) ;
		pprgGlobal->setcaptionhost( nHostView & 0x0001);	// 2008.01.28 ﾎｽﾄ名称表示ON/OFF
		IPSSPnlSetCaption( 0, (void *)pprgGlobal->getrunwindow(), (WORD)nCaption&0x0001 );
	}
}

// ==========================================================================
//
// 機能		: コントラスト調整実行
//
// 返り値	: 常に０
//
// 備考     : 2001.03.07作成
//
// ==========================================================================
short SysSetContrast(
	void			*pvPnlHndl,		// ユーザ部品インターフェース構造体
	UINT 			ulContrast )	// コントラスト調整処理番号
{
	ASSERT(pvPnlHndl != NULL);

	PPANEL_USER_DLL		pPnlData = (PPANEL_USER_DLL) pvPnlHndl;
	TCHAR				szBuf[128];
	TCHAR				szTit[32];
	error_code			ec;

	switch ( ulContrast ){
		case 0 :	/* +10 */
			ec = setContrast( 10, 0 );
			break;
		case 1 :	/* +1  */
			ec = setContrast( 1, 0 );
			break;
		case 2 :	/* -1  */
			ec = setContrast( 1, 1 );
			break;
		case 3 :	/* -10 */
			ec = setContrast( 10, 1 );
			break;
		default :
			break;
	}

	if ( ec != SUCCESS ){
		LoadString( 0, IDS_CONTRAST_ERROR, szBuf, sizeof(szBuf) );
		LoadString( 0, IDS_APPNAME, szTit, sizeof(szTit) );
		MessageBox( pPnlData->getwnd(), szBuf, szTit, MB_OK );
	}
#ifdef NB_V1 //暫定 ：6.6のツールチェイン対応 戻り値があるのにreturnしていない
	return 0;
#endif
}

// ============================================================================
/**
 特殊機能一覧で選択された機能を実行する関数です。\n
 execExtProg()から返された値にもとづき実行する \n
 (0:ラン終了/4000～9999:指定画面に切換)
 @param void			*pvPnlHndl\n
         I:ユーザ部品インターフェース構造体のポインタ
 @return short 1:実行する/0:実行しない(現在なし)
 @see SYSTMENUOffEvent
 @todo 1. 2008.02.21 NSV800:ﾃﾞｰﾀﾄﾚｰｽを外部起動に変更
 @todo 2. 2008.07.18 [NSV810]XGAの場合、ﾃﾞﾊﾞｲｽﾓﾆﾀを外部起動に変更
 @todo 3. 2010.09.28 [NSV850]NEXトラブルシュータ対応。
 @note 2003.10.23 NSV60:ラン終了処理対応により、execExtProg()から０で戻された場合は\n
                        ベース画面にWM_CLOSEをポストするように対応
 @note 2003.11.25 NSV51:新ビデオボード用調整画面追加\n
 @note 2005.03.22 NSV70:[NSJ]トラブルシュータ切り換えを追加\n
 @note 2005.09.06 NSV625:ラダーモニタ、PLCデータトレース画面追加\n
 @note 2006.02.07 NSV6262:ユーザ調整量をリセットする\n
 @note 2006.02.08 NSV660:プロコン（ＣＳ／Ｃ）追加
**/
short SysDoExtProg(
	void			*pvPnlHndl )			// ユーザ部品インターフェース構造体
{
	ASSERT(pvPnlHndl != NULL);

	PPANEL_USER_DLL		pPnlData = (PPANEL_USER_DLL) pvPnlHndl;
	TCHAR				szBuf[512];
//====================================================
// [NSV3 Porting] to solve overwriting of buffer data by title longer than size of szTit
//====================================================
#ifndef _LINUX			
	TCHAR				szTit[32];
#else
	TCHAR				szTit[64];
#endif
	char				cMes[512];
	char				cbuff[128];
	short				nSPFuncNo;			// 特殊機能選択番号
	int32				lExtProg;			// 外部プログラム起動処理戻り値
	FILE				*fp;				// ファイルポインタ
	char				*pCheck;			// ファイルポインタ
	short				i;					// カウンタ
	short				nret;				// 関数戻り値
	short				nSts=1;				// 戻り値（実行ステータス）
	short				nSPChgNo;			// ｼｽﾃﾑﾒﾆｭｰ画面か外部APLか切替番号
	short				nWk;
	P_VIDEO_2CHRGB		pVideoRgb;			// ビデオ情報
	error_code			ec = 0;				// エラーコード
	event_id			ev_id = 0;			// イベントID
	int32				nEvValue  = 0;		// イベント番号

	VLA_EvntRead( SMEM_OM_SYS, AD_FUNCNO, 1, &nSPFuncNo );
	if ( nSPFuncNo >= 0 ){

		// 2003.10.30 NSV6:外部起動プログラム時、OFFSETを足した番号を渡す
		VLA_EvntRead( SMEM_OM_SYS, AD_FUNCHG, 1, &nSPChgNo );
		lExtProg = execExtProg( (u_int32)(nSPFuncNo+(nSPChgNo*EXTPROGLIST_ENTER)), 0, NULL );
		SYS_DBG_TRACE("execExtProg : nSPFuncNo=%d, nSPChgNo=%d, lExtProg=%ld\n",	nSPFuncNo, nSPChgNo, lExtProg);
		// 画面切り換え（ｼｽﾃﾑﾒﾆｭｰ）
		if ( lExtProg > 4000 ){
			// デバイスモニタ
			if ( lExtProg == IPW_DEVICEMON ){
				/*todo 2. [NSV810]ﾃﾞﾊﾞｲｽﾓﾆﾀ外部起動*/
				if ('X' == getResolution()) {
					/*XGAなら外部起動*/
					if (IPSSPrepareSysPage(pvPnlHndl, (short)SYS_DEVICEMONITOR, CHG_SYSMENU_SYSTEM) < 0) {
						LoadString(0, IDS_PROJECT_ERR, szBuf, sizeof(szBuf));
						LoadString(0, IDS_APPNAME, szTit, sizeof(szTit));
						MessageBox(pPnlData->getwnd(), szBuf, szTit, MB_OK|MB_ICONEXCLAMATION);
						return(nSts);
					}
					/// todo 1. ﾃﾞｰﾀﾄﾚｰｽを外部起動に変更したため、NS本体を終了させる。
					PostMessage(wincmn->getChild_Dataaddr(0)->child_hwnd,WM_CLOSE, 0, 0);	// ﾍﾞｰｽ画面にWM_CLOSEﾒｯｾｰｼﾞ送信
					return( nSts );
				}
				else {
					/*XGA以外なら画面切換*/
				nret = IPSSGetPanelStatus(pvPnlHndl);
				if ( nret == 3 ) return( nSts );
				Refresh_Sysmem();				// まずはクリア
				nret = Dm_Init( 0, IPW_DEVICEMON );
				if ( nret == 0 ) return( nSts );
			}
			}
			// 通信テスト
			else if ( lExtProg == IPW_FINSTEST ){
				nret = IPSSGetPanelStatus(pvPnlHndl);
				if ( nret == 3 ) return( nSts );
				Refresh_Sysmem();				// まずはクリア
				Ts_Init();
			}
			// ビデオ調整
			else if ( lExtProg == IPW_VIDEOCTRL ){
				// ビデオ有無確認 2002.01.18 T.Shimizu
				if ( wincmn->getVideoInfo() == NULL ){
					return( nSts );
				}
				// NSV51:2chRGB付きﾎﾞｰﾄﾞの場合は+4した画面番号を表示する
				if( wincmn->getnVideoBoard() == 3 ){
					lExtProg += 4;
					/* 特殊機能選択時は1chを表示する */
					nWk = 0;
					VLA_EvntWrite( SMEM_OM_SYS, AD_VIDEOCH, 1, &nWk );
					SetVideoFrame( VIDEO_VIDEO1 );
					/* ｸﾛｯｸ位相調整値をセットする */
					pVideoRgb = (P_VIDEO_2CHRGB)wincmn->getVideoInfo();
					nWk = pVideoRgb->clock;
					VLA_EvntWrite( SMEM_OM_SYS, AD_VIDEOCLOCK, 1, &nWk );
					/* [NSV6262] RGB調整対応 2006.02.07	*/
					/* ユーザ調整量をリセットする		*/
					SetVideoPositionRGB( pvPnlHndl, 0, 0 );
				}
			}
			// USBデバイス一覧
			else if ( lExtProg == IPW_USBDEVLIST ){
				;
			}
			// NSV6 キャプチャデータ表示
			else if ( lExtProg == IPW_CAPTUREDISP ){
				nret = VideoCap_Init( pvPnlHndl, IPW_SPECIAL );
				if( nret < 0 ){ return nSts; }
			}
			// NSV625:ラダーモニタ
			else if ( (lExtProg == SYS_LADDERMON) 				|| 	// [NSV626]内蔵ﾗﾀﾞｰﾓﾆﾀ
					  (lExtProg == SYS_LADDERMON+EXT_PRG_OFFSET) ||	// [NSV660]外部ﾗﾀﾞｰﾓﾆﾀ
					  (lExtProg == SYS_PROCON_CS) 				|| 	// [NSV660]内蔵CSﾌﾟﾛｺﾝ追加
					  (lExtProg == SYS_PROCON_C) 				|| 	// [NSV660]内蔵Cﾌﾟﾛｺﾝ追加
					  (lExtProg == SYS_PROCON_CS+EXT_PRG_OFFSET)|| 	// [NSV660]外部CSﾌﾟﾛｺﾝ追加(対応しない)
					  (lExtProg == SYS_PROCON_C+EXT_PRG_OFFSET)){	// [NSV660]外部Cﾌﾟﾛｺﾝ追加(対応しない)

				if(	  (lExtProg == SYS_PROCON_CS+EXT_PRG_OFFSET)|| 	// [NSV660]外部CSﾌﾟﾛｺﾝ追加(対応しない)
					  (lExtProg == SYS_PROCON_C+EXT_PRG_OFFSET)){	// [NSV660]外部Cﾌﾟﾛｺﾝ追加(対応しない)
					LoadString( 0, IDS_EXTPROG_ERROR, szBuf, sizeof(szBuf) );
					LoadString( 0, IDS_APPNAME, szTit, sizeof(szTit) );
					MessageBox( pPnlData->getwnd(), szBuf, szTit, MB_OK|MB_ICONEXCLAMATION );
					return( nSts );
				}
				IPSSPrepareSysPage(pvPnlHndl, (short)lExtProg, CHG_SYSMENU_SYSTEM);
				PostMessage(wincmn->getChild_Dataaddr(0)->child_hwnd,WM_CLOSE,0,0);	// ﾍﾞｰｽ画面にWM_CLOSEﾒｯｾｰｼﾞ送信
				return( nSts );
			}
			// NSV625:PLCデータトレース
			else if ( lExtProg == SYS_DATATRACE ){
				if( IPSSPrepareSysPage(pvPnlHndl, (short)lExtProg, CHG_SYSMENU_SYSTEM) < 0 ) {
					LoadString( 0, IDS_PROJECT_ERR, szBuf, sizeof(szBuf) );
					LoadString( 0, IDS_APPNAME, szTit, sizeof(szTit) );
					MessageBox( pPnlData->getwnd(), szBuf, szTit, MB_OK|MB_ICONEXCLAMATION );
					return( nSts );
				}
				/// todo 1. ﾃﾞｰﾀﾄﾚｰｽを外部起動に変更したため、NS本体を終了させる。
				PostMessage(wincmn->getChild_Dataaddr(0)->child_hwnd,WM_CLOSE,0,0);	// ﾍﾞｰｽ画面にWM_CLOSEﾒｯｾｰｼﾞ送信
				return( nSts );
			}
			// 2006.07.01 [NSV660] :メモリカード転送時確認メッセージを表示する。
			else if ( lExtProg == SYS_MEMORY_CARD_TRANSFER ){
					LoadString( 0, IDS_MEM_TRANS_MSG, szBuf, sizeof(szBuf) );
					LoadString( 0, IDS_MEM_TRANS_TITLE, szTit, sizeof(szTit) );
					ec = MessageBox( pPnlData->getwnd(), szBuf, szTit, MB_YESNO|MB_ICONINFORMATION );
					if( ec == IDYES ) {
						system("/fr0/sys/aptextchk_p01.sh &");		// extprog.cからそのまま移植
						return( nSts );
					} else {
						lExtProg=SYS_SPECIAL_SCREEN_NO;				// 特殊画面へ戻る
					}
				;
			}
			/* todo3. [NSV850]
			 * NEXトラブルシュータの画面を開く。
			 */
			else if( ( lExtProg >= SYS_NEX_TS_USER_ERROR )
				&& ( lExtProg <= SYS_NEX_TS_USER_ERROR_NODE ) )
			{
				/* NEXに接続されたホストがあるかチェックする。 */
				if( FALSE == PNLLDCheckNexHost() ){
					return 0;
				}
				if( IPSSPrepareSysPage( pvPnlHndl, ( short )lExtProg, CHG_SYSMENU_SYSTEM ) < 0 ){
					LoadString( 0, IDS_PROJECT_ERR, szBuf, sizeof( szBuf ) );
					LoadString( 0, IDS_APPNAME, szTit, sizeof( szTit ) );
					MessageBox( pPnlData->getwnd(), szBuf, szTit, ( MB_OK | MB_ICONEXCLAMATION ) );
					return nSts;
				}
			}
			IPSSPnlCommandButton( pvPnlHndl, 0, lExtProg );
		}
		// 起動失敗（標準メッセージ）
		else if ( lExtProg == -2 ){
			LoadString( 0, IDS_EXTPROG_ERROR, szBuf, sizeof(szBuf) );
			LoadString( 0, IDS_APPNAME, szTit, sizeof(szTit) );
			MessageBox( pPnlData->getwnd(), szBuf, szTit, MB_OK|MB_ICONEXCLAMATION );
		}
		// 起動失敗（メッセージファイル表示）
		else if ( lExtProg == -3 ){
			nret = DispMessageFile( pPnlData->getwnd(), (char *)R0_MESFILE, (UINT)MB_OK|MB_ICONEXCLAMATION );	//[NSV3 Porting]: TBD (declared in utl2_win.h but still error for declaration)
			if ( nret < 0 ){
				LoadString( 0, IDS_EXTPROG_ERROR, szBuf, sizeof(szBuf) );
				LoadString( 0, IDS_APPNAME, szTit, sizeof(szTit) );
				MessageBox( pPnlData->getwnd(), szBuf, szTit, MB_OK|MB_ICONEXCLAMATION );
			}
		}
		// 2003.10.23 NSV6:ラン終了し、外部プログラム起動
		else if ( lExtProg == 0 ){
			Dm_MemTerm();														// ﾃﾞﾊﾞｲｽﾓﾆﾀ用ﾜｰｸ領域開放
			PostMessage(wincmn->getChild_Dataaddr(0)->child_hwnd,WM_CLOSE,0,0);	// ﾍﾞｰｽ画面にWM_CLOSEﾒｯｾｰｼﾞ送信
		}
	}

	return( nSts );
}

// ============================================================================
/**
* VersionDispの説明 \n
* NS本体のバージョンを取得して表示する\n
* NS-Designerのデータバージョンを表示する(2002.10.10追加)\n
*   Ver4:Ethernetコントローラ有無チェック方法変更\n
* 	Ver5.01:開発中の日付表示を別ｱﾄﾞﾚｽに明示的に表示できるように変更\n
*
* @param	void				*pvPnlHndl		I:部品ハンドル
* @param	PPANEL_RUN_GLOBAL	pprgGlobal		外部変数\n
*								(I:データバージョン)
*
* @return	short	0のみ\n
*
* @see		SYSTMENUOffEvent
* @note		NSV7:[NSJ]専用バージョン表示関数呼び出し追加
*/
#define SZ_VERSIONINFO	20
#define SZ_DATEINFO		4
#define SZ_LANGINFO		10
#define SZ_DATAINFO		16
short VersionDisp(
	void			*pvPnlHndl )		// ユーザ部品インターフェース構造体
{
	ASSERT(pvPnlHndl != NULL);

	PPANEL_USER_DLL		pPnlData = (PPANEL_USER_DLL) pvPnlHndl;
	char	cBuff[256];		/* バッファ         */
	TCHAR	szBuf[128];		/* メッセージ文字列 */
	TCHAR	szTit[32];		/* タイトル文字列   */
	char	*pVerNo;		/* バージョン文字列 */
	char	*pNStype;		/* NS本体機種       */
	char	*pLang;			/* 言語情報         */
	char	cLcdType;		/* 液晶タイプ		*/
	char	cResolution;	/* 解像度			*/
	char	cHWver;			/* ﾊｰﾄﾞｳｪｱﾊﾞｰｼﾞｮﾝ	*/
	char	cNStype[32];	/* NS本体機種文字列 */
	char	cLang[16];		/* 言語情報文字列   */
	char	cVerNo[16];		/* バージョン       */
	char	cVerFormat[32];	/* バージョン       */
	u_int8	bLANType;		/* Ethernetﾎﾟｰﾄ有無 */
	char	cDate[16];		/* 日付情報         */
	char	*pDate;			/* 日付情報(開発中の識別用) */

	BYTE	ucMajor;
	BYTE	ucMinor;
	PPANEL_RUN_GLOBAL	pprgGlobal = pPnlData->getprgGlobal();

	/* NS機種ベース文字列取得 */
	memset( cNStype, 0x00, 32 );
	pNStype = getNSType(cNStype);
	/* バージョン文字列取得 */
	pVerNo  = getVersion(cVerNo);
	/* 言語情報取得 */
	pLang   = getLanguageType(cLang);

	if ( pNStype != NULL && pVerNo != NULL ){

		/* [NSV7]NSJ対応･･･NSJならNSJ用の処理へ */
		if( getNSJ() ){
			NSJ_VersionInfo( pVerNo );
		}else{
			/* 液晶タイプ取得 */
			cLcdType = getLCDtype();
			if ( isNS5SQ_LED() ) cLcdType = 'S';	// 2010/12/28 :
			if ( cLcdType == 0x00 ) cLcdType = '*';

			/* 解像度取得 */
			cResolution = getResolution();
			if ( cResolution == 0x00 ) cResolution = '*';

			/* Ver4 モデルタイプ取得を関数で行なう 2003.01.06 */
			bLANType = getLANcinfo();

			/* ベース文字列に液晶タイプと解像度を設定 */
			cNStype[5] = cLcdType;
			cNStype[6] = cResolution;

			/* [NSV620] ハードウェアバージョンを取得する 2005.11.11 下から移動 */
			cHWver = getHWver();
			if( cHWver != ( char )NULL ){
				cNStype[11] = cHWver;
			}

			/* 容量種別を取得する(NS8でcNSType[7]が'*'の場合のみ) */
			if( (cNStype[2]=='8') && (cNStype[7]=='*') ){
				/// todo 2005.11.11 [NSV6.53] NS8-V2時の形式表示
				if ( cHWver == '1' ){				// todo V1ハードのみ容量による形式作成する。
//					cNStype[7] = getDataAreaInfo( 3 );	//[NSV3 Porting]:
				} else {
					cNStype[7] = '0';
				}
			}

			/* 容量種別を取得する(NS5のみ) */
			if( cNStype[2]=='5' ){
				/// [NSV8] CB/129 : getRamAreaInfo()の戻り値は数値ではなく数値文字
				/// todo 2008.04.07 [NSV800]NS5-V2の64MiBメインメモリ拡張版の識別
				cNStype[7] = ( '1' == getRamAreaInfo() )
						? '1'			// NS5-V2のSDO-RAM32MiB→64MiB拡張
						: '0';			// NS5-V2のSDO-RAM32MiB または NS5-V1/-Vなし
			}

			if(bLANType==1){
				/* XX01 Ethernet有りモデル */
				cNStype[8] = '1';
			} else {
				/* XX00 Ethernet無しモデル */
				cNStype[8] = '0';
			}

			/* バージョン文字列作成、表示 */
			LoadString( 0, IDS_VERSION_FORMAT, szBuf, sizeof(szBuf) );
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szBuf, -1, cVerFormat, 32, NULL, NULL);
			sprintf( cBuff, cVerFormat, pNStype, pVerNo );
			VLA_EvntWrite( SMEM_OM_SYS, AD_VERSIONINFO, SZ_VERSIONINFO, (short *)cBuff );
		}

		/* NSV5.01:開発中の日付表示ができるようにする(Multibyte 8文字) */
		pDate = NULL;
		pDate = getDate(cDate);
		if( pDate != NULL ){
			VLA_EvntWrite( SMEM_OM_SYS, AD_DATEINFO, SZ_DATEINFO, (short *)pDate );
		}else{
			memset( cBuff, 0x00, SZ_DATEINFO*sizeof(short) );
			VLA_EvntWrite( SMEM_OM_SYS, AD_DATEINFO, SZ_DATEINFO, (short *)cBuff );
		}

		/* 言語情報表示 */
		/* 仕様変更 システム言語に従い言語を表示する 2002.03.13 T.Shimizu */
		/* オムロン回答待ち 2002.03.15 → 現状通り 2002.04.01 */
		if ( pLang != NULL ){
			VLA_EvntWrite( SMEM_OM_SYS, AD_LANGINFO, SZ_LANGINFO, (short *)pLang );
		}

		/* データバージョン文字列作成、表示 2002.10.10 */
		LoadString( 0, IDS_VERSION_DATA, szBuf, sizeof(szBuf) );
		WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, szBuf, -1, cVerFormat, 32, NULL, NULL);
		ucMajor = pprgGlobal->getprojectdata()->cOemPara[OEM_NSD_VER1];
		ucMinor = pprgGlobal->getprojectdata()->cOemPara[OEM_NSD_VER2];
		/* メジャーバージョンが[0]の時は[1]に変更する */
		if( ucMajor == 0x00 ){ ucMajor = 0x01; }
		sprintf( cBuff, cVerFormat, ucMajor, ucMinor );
		VLA_EvntWrite( SMEM_OM_SYS, AD_DATAINFO, SZ_DATAINFO, (short *)cBuff );

	} else {
		/* バージョン情報取得エラー表示 */
		LoadString( 0, IDS_VERFILE_ERROR, szBuf, sizeof(szBuf) );
		LoadString( 0, IDS_APPNAME, szTit, sizeof(szTit) );
		MessageBox( pPnlData->getwnd(), szBuf, szTit, MB_OK );
	}


	return( 0 );
}

// ==========================================================================
//
// 機能		:	画面切換禁止問い合わせ
//
// 返り値	:	0:画面切換許可　その他:画面切換禁止
//
// ==========================================================================
/**
* @todo 1.ブザーはテスト中、他のボタンを押下できないように改造済み \n
*/
short IsDspChg(){
	short	nFlg;

	/* 機能実行中の画面切り換え禁止 */
	VLA_EvntRead( SMEM_OM_SYS, AD_DSPCHGLOCK, 1, &nFlg );
	if ( nFlg == 0 ) return( 1 );

	return( 0 );
}

void SetDspChg( short nFlg ){
	/* 機能実行中の画面切り換え禁止／許可 */
	VLA_EvntWrite( SMEM_OM_SYS, AD_DSPCHGLOCK, 1, &nFlg );
}

// ==========================================================================
//
// 機能		:	パスワードフラグ設定
//
// 返り値	:	なし
//
// 機能説明 :   パスワード入力時に「＊」表示を行うようにする
//				nPassWordフラグ：１＝確定，２＝入力中
//
// ==========================================================================
void SetPasswordFlg(
		void			*pvPnlHndl )		// ユーザ部品インターフェース構造体
{
	PPANEL_USER_DLL	pPnlData = (PPANEL_USER_DLL) pvPnlHndl;
	AGSWINDOW_SYS	*agsGS;

	/// GENIFA 描画ハンドルを取得する
	IPSSGenifaGetAgs((void *)pvPnlHndl, &agsGS);
	/// パスワードフラグ設定
	if( IPSSIsInputMode(pvPnlHndl) ) agsGS->nPassWord = 2;
	else							 agsGS->nPassWord = 1;
}

// ==========================================================================
//
// 機能		:	パスワードフラグクリア
//
// 返り値	:	なし
//
// 機能説明 :   文字表示時に「＊」が表示されないようにする
//
// ==========================================================================
void ClrPasswordFlg(
		void			*pvPnlHndl )		// ユーザ部品インターフェース構造体
{
	PPANEL_USER_DLL	pPnlData = (PPANEL_USER_DLL) pvPnlHndl;
	AGSWINDOW_SYS	*agsGS;

	/// GENIFA 描画ハンドルを取得する
	IPSSGenifaGetAgs((void *)pvPnlHndl, &agsGS);
	/// パスワードフラグクリア
	agsGS->nPassWord = 0;
}

// ==========================================================================
//
// 機能		:	タッチカウンタクリア
//
// 機能説明 :   タッチカウンタを強制的に０に戻す
//
// ==========================================================================
void	ClrTouchCnt(
		void			*pvPnlHndl )		// ユーザ部品インターフェース構造体
{
	PPANEL_USER_DLL		pPnlData = (PPANEL_USER_DLL) pvPnlHndl;
	/* ポインタNULLチェック 2000.10.11 */
	if ( pPnlData == NULL ) return;
	if ( pPnlData->getpdData() == NULL ) return;
	pPnlData->getpdData()->cDownUp = 0;
}

// ==========================================================================
//
// 機能		:	システムメニュー用メッセージ表示
//
// 機能説明 :   システムメニュー中のメッセージボックスを表示する
//
// ==========================================================================
short Sys_MesBox(
		short		MesInfo,	// メッセージ情報
		char		*pMes )		// メッセージ文字列
{
	TCHAR	cTitle[64];
	TCHAR	cMes[256];
	short	nTitID;
	short	nMesID;

	nTitID = MesInfo & 0xFF00;
	nMesID = MesInfo & 0x00FF;

	// タイトル設定
	switch ( nTitID ){
		case MBT_PRCN :
			_stprintf( cTitle, "%s", TIT_PRCN );
			break;
		default :
			break;
	}

	// メッセージ文字列設定
	if ( pMes == NULL ){

		switch ( nMesID ){
			case MBM_TIMEOUT :
				_stprintf( cMes, "%s", MES_TIMEOUT );
				break;
			default :
				break;
		}
	} else {
		_stprintf( cMes, "%s", pMes );
	}

	// メッセージボックス表示
	MessageBox( 0, cMes, cTitle, MB_OK );

}

// ==========================================================================
/**
* SetVideoCtrl \n
* ビデオ調整書き込み処理 \n
* ビデオの画質調整結果を書き込む \n
*
* @param	void*		pvPnlHndl	ユーザ部品インタフェース構造体 \n
*
* @return	NONE \n
*
* @note		[NSV626]ビデオモード設定対応 2005.11.08  \n
* @see		SYSTMENUOffEvent() \n
* @todo 1. 2005.12.08 [NSV660] APT05-022 市場不具合修正
* @todo 2	[NSV6262]RGB調整対応 2006.02.07  \n
*/
// ==========================================================================
void SetVideoCtrl(
		void			*pvPnlHndl )		// ユーザ部品インターフェース構造体
{
	ASSERT(pvPnlHndl != NULL);

	short				nRet;
	TCHAR				szBuf[128];
	TCHAR				szTit[32];
	P_VIDEO_CAPT		pVideoInfo;
	PPANEL_USER_DLL		pPnlData = (PPANEL_USER_DLL)pvPnlHndl;
	PPANEL_RUN_GLOBAL	pprgGlobal = pPnlData->getprgGlobal();
	short				nVideoCh;
	BOOL				bRet[2]		= { 0 };
	char				cIniData[32]= { 0 };
	short				nMode		= 0;

	/* ビデオ情報取得 */
	pVideoInfo = (P_VIDEO_CAPT)wincmn->getVideoInfo();

	if ( pVideoInfo == NULL ){
		return;
	} else {
		video_through( 0 );			// ビデオ表示を一時停止
	}

	/* NSV51:CH番号を取得しておく */
	VLA_EvntRead( SMEM_OM_SYS, AD_VIDEOCH, 1, &nVideoCh );

	/* 画面書き込み確認 */
	LoadString( 0, IDS_WRITE_YESNO, szBuf, sizeof(szBuf) );
	LoadString( 0, IDS_MSB_CONFIRM, szTit, sizeof(szTit) );
	nRet = MessageBox( pPnlData->getwnd(), szBuf, szTit, MB_YESNO | MB_ICONQUESTION );
	/* APT20-338 MessageBox戻り値の判断をIDYESに変更 2002.02.20 T.Shimizu */
	if ( nRet != IDYES ){
		/* NSV51:RGBで無ければビデオ表示再開 */
		if( nVideoCh != 2 ){
			video_through( 1 );
			video_refresh( 1 );
		}
		return;
	}

	/* ビデオ設定情報書き込み */
//	nRet = video_writeSet( pVideoInfo );	//[NSV3 Porting]:

	///[NSV626] ビデオモード設定対応 2005.11.09
	VLA_EvntRead( SMEM_OM_TR, AD_VIDEODISPMODE, 1, &nMode );
	sprintf( cIniData, "%d", nMode );
	bRet[0] = WritePrivateProfileString( "video", "deinterlace_mode", cIniData, "/fr0/etc/video.ini" );
	bRet[1] = WritePrivateProfileString( "video", "deinterlace_mode", cIniData, "/r0/etc/video.ini" );
	// todo 1. ユーザが更新可能なようにパーミッション変更しておく
#ifndef _LINUX
	chmod( "/fr0/etc/video.ini" , 0x0333 );
#endif

	if ( nRet || !bRet[0] || !bRet[1] ){
		PNLVideoError(pprgGlobal, IDS_VIDEO_INIW_ERR, 0);
	} else {
		/// 終了メッセージを表示する
		LoadString( 0, IDS_VIDEO_INIW_END, szBuf, sizeof(szBuf) );
		LoadString( 0, IDS_MSB_CONFIRM, szTit, sizeof(szTit)  );
		MessageBox( pPnlData->getwnd(), szBuf, szTit, MB_OK );
	}

	/* todo 2. ユーザ調整量をリセットする */
	SetVideoPositionRGB( pvPnlHndl, 0, 0 );

	/* NSV51:RGBで無ければビデオ表示再開 */
	if( nVideoCh != 2 ){
		video_through( 1 );
		video_refresh( 1 );
	}
}

// ==========================================================================
//
// 機能		:	ビデオ入力方式変更
//
// 返り値	:	なし
//
// 機能説明 :   ビデオ入力方式をＮＴＳＣ－ＰＡＬで切り替える
//
// ==========================================================================
void SetVideoMode(
		void			*pvPnlHndl,		// ユーザ部品インターフェース構造体
		int				nMode )			// ビデオ入力方式
{
	P_VIDEO_CAPT			pVideoInfo;
	int						nOld;
	int						iRet;

	/* ビデオ設定情報取得 */
	pVideoInfo = (P_VIDEO_CAPT)wincmn->getVideoInfo();
	if ( pVideoInfo == NULL ){
		return;
	}

	/* モードが同じなら処理しない */
	if( nMode < 0 || nMode > 1 ){
		return;
	}
	if ( pVideoInfo->ntscPal == nMode ){
		return;
	}

	/* ビデオ表示一時終了 */
	video_through( 0 );

	/* モードを変更する */
	nOld = pVideoInfo->ntscPal;
	pVideoInfo->ntscPal = nMode;
	iRet = video_init( 1, pVideoInfo );
	if ( iRet != 0 ){
		pVideoInfo->ntscPal = nOld;
	}

	/* ビデオ表示再開 */
	video_through( 1 );
	video_refresh( 1 );

	return;
}
// ==========================================================================
/**
* SetVideoFrame(RGB付きビデオボード調整画面の初期化)\n
* RGB付きビデオボード調整画面で表示するフレームが付いている場合に表示する
* フレーム番号を設定する\n
* 新ビデオボード（RGB付き2ch）専用
*
* @param	 short		nCHType		CH種別(1=1ch,2=2ch,3=RGB)
*
* @return	 0 : CH設定完了
*			-1 : ビデオ表示情報無し
*
* @note NSV51で追加
* @see SYSTMENUInit()
*/
// ==========================================================================
void SetVideoFrame(int	nCHType)
{
	P_VIDEO_2CHRGB		pVideoRgb;
	short				nFrame;

	/* RGBの時はゲイン設定を表示、ｺﾝｿｰﾙ出力、入力ﾀｲﾌﾟは無し */
	if( nCHType==VIDEO_RGB ){
		video_through( 0 );
		nFrame = 1;
		VLA_EvntWrite( SMEM_OM_SYS, AD_VIDEOFRAME, 1, &nFrame );
		pVideoRgb = (P_VIDEO_2CHRGB)wincmn->getVideoInfo();
		if( pVideoRgb ){
			pVideoRgb->chType = nCHType;
		}
	}else{
		nFrame = 0;
		VLA_EvntWrite( SMEM_OM_SYS, AD_VIDEOFRAME, 1, &nFrame );
	}
	return;
}

// ==========================================================================
/**
* SetVideoCH(RGB付きビデオボードの表示CH設定)\n
* ビデオ部品表示中であることを前提とし、入力CHを切り換える\n
* RGB表示中の部品の場合はオプションをSyncの値として設定を変更する
* 新ビデオボード（RGB付き2ch）専用
*
* @param	 int		nCHType		CH種別(1=1ch,2=2ch,3=RGB)
* @param	 int		nOption		オプション設定\n
*									CH=RGB:SYNC値
*
* @return	 0 : CH設定完了
*			-1 : ビデオ表示情報無し
*
* @note NSV51で追加
* @see SYSTMENUOffEvent()
*/
// ==========================================================================
int SetVideoCH( int nCHType, int nOption )
{
	P_VIDEO_2CHRGB		pVideoRgb;
	int					nOld;
	int					nRet;
	short				nClock;

	pVideoRgb = (P_VIDEO_2CHRGB)wincmn->getVideoInfo();
	if( pVideoRgb ){
		if( ((nCHType==VIDEO_VIDEO1) || (nCHType==VIDEO_VIDEO2)) &&
			( pVideoRgb->chType != nCHType ) ){
			video_through( 0 );
			nOld = pVideoRgb->chType;
			pVideoRgb->chType = nCHType;
			nRet = video_init( 1, (P_VIDEO_CAPT)pVideoRgb );
			if ( nRet != 0 ){
				pVideoRgb->chType = nOld;
			}
			video_through( 1 );
			video_refresh( 1 );
		}else if( nCHType==VIDEO_RGB ){
			pVideoRgb->chType = nCHType;
			VLA_EvntRead( SMEM_OM_SYS, AD_VIDEOCLOCK, 1, &nClock );
			if( (nClock!=pVideoRgb->clock) && ((nOption==0) || (nOption==3)) ){
				nOld = pVideoRgb->clock;
				pVideoRgb->clock = nClock;
				nRet = video_init( 1, (P_VIDEO_CAPT)pVideoRgb );
				if ( nRet != 0 ){
					pVideoRgb->clock = nOld;
				}
			}
		}
		return 0;
	}else{
		return -1;
	}
}

// ==========================================================================
/**
* SetVideoDispMode \n
* ビデオモードを切り換える \n
* 新ビデオボードのみ使用する関数 \n
*
* @param	void*		pvPnlHndl	ユーザ部品インタフェース構造体 \n
* @param	int			nMode		モード(0:標準,1:設定1,2:設定2) \n
*
* @return	 0 : CH設定完了
*			-1 : ビデオ表示情報無し
*
* @note		[NSV626]ビデオモード設定対応 2005.11.08  \n
* @see		SYSTMENUOffEvent() \n
*/
// ==========================================================================
void SetVideoDispMode(
		void			*pvPnlHndl,		// ユーザ部品インターフェース構造体
		int				nMode )			// ビデオ入力方式
{
	P_VIDEO_CAPT			pVideoInfo	= NULL;
	int						nDispMode	= 0;
	int						nOld		= 0;
	int						iRet		= 0;

	///ﾋﾞﾃﾞｵ設定情報取得
	pVideoInfo = ( P_VIDEO_CAPT )wincmn->getVideoInfo();
	if ( pVideoInfo == NULL ){
		return;
	}

	///標準
	if( nMode == 0 ){
		///下位4～7ﾋﾞｯﾄ:1,下位0～3ﾋﾞｯﾄ:0
		nDispMode = 1 << 4;
	///設定1
	}else if( nMode == 1 ){
		///下位4～7ﾋﾞｯﾄ:0,下位0～3ﾋﾞｯﾄ:0
		nDispMode = 0;
	///設定2
	}else if( nMode == 2 ){
		///下位4～7ﾋﾞｯﾄ:0,下位0～3ﾋﾞｯﾄ:2
		nDispMode = 2;
	///範囲外
	}else{
		return;
	}

	if ( nDispMode == ( pVideoInfo->areaL_Lower & 0x000000ff ) ){
		return;
	}

	///ﾋﾞﾃﾞｵ表示一時終了
	video_through( 0 );

	///ﾓｰﾄﾞを変更する
	///pVideoInfo->areaL_Lower = pVideoRgb->nDmy4[0]
	nOld =  pVideoInfo->areaL_Lower;
	pVideoInfo->areaL_Lower &= 0xffffff00;
	pVideoInfo->areaL_Lower |= ( nDispMode & 0x000000ff );

	iRet = video_init( 1, pVideoInfo );
	if ( iRet != 0 ){
		pVideoInfo->areaL_Lower = nOld;
	}

	///ﾋﾞﾃﾞｵ表示再開
	video_through( 1 );
	video_refresh( 1 );

}

// ==========================================================================
/**
* UsbDevUpdate(USBデバイス一覧情報の取得)\n
*   USBデバイス名称を取得して$TRにセットする
*
* @param	 なし
*
* @return	 0 : USBデバイス一覧取得成功
*			-1 : USBデバイス一覧取得失敗
*
* @see SYSTMENUInit SYSTMENUOffEvent
*/
// ==========================================================================
int UsbDevUpdate(
		void			*pvPnlHndl )		// ユーザ部品インターフェース構造体
{
	char	szUsbSpace[32];
	int		nAddr;
	int		i;
	///	int		nRet;
		TCHAR	szMsg[256];
	///	TCHAR	szTit[32];

	USBDRIVERS	usbDrvNames = {0};
	USBDEVICES	usbDevNames = {0};

	PPANEL_USER_DLL		pPnlData = (PPANEL_USER_DLL)pvPnlHndl;
	if( pPnlData == NULL ){
		return( -1 );
	}

	/* USBﾃﾞﾊﾞｲｽ・ﾄﾞﾗｲﾊﾞ名称取得 */
	memset( szUsbSpace, 0x00, sizeof(szUsbSpace) );
#ifndef _LINUX
	UsbDeviceView(wincmn->getnSysLangType(), &usbDrvNames, &usbDevNames);
	if( nRet != 0 ){
		LoadString( hInstDll, IDS_USB_DEVERR, szBuf, sizeof(szBuf) );
		LoadString( hInstDll, IDS_APPNAME, szTit, sizeof(szTit) );
		MessageBox( pPnlData->hWnd, szBuf, szTit, MB_OK );
		return(-1);
	}
#else
	//=========================================================================================
	// [NSV3 Porting] : changes for USb Hub implimentation
	//=========================================================================================
#ifdef _LINUX

	char status_read[3];
	const char *str_status="80\n";

	//TCHAR			szBuf[STRING_MAX] = {0};
	TCHAR			szTit[32]={0};

	system("/bin/check_usb_regdump");
	FILE *fp_status=fopen("/etc/.checkusb_device","r");
	if(fp_status == NULL){
		printf("checkusb_device file open failed\n");
	}
	else
	{
		int result = fread(status_read,1,3,fp_status);
		fclose(fp_status);
	}

	if((!strcmp(str_status,status_read)))
	{

		/*char buf[]="USB Device not compatible";
		char title[] = "Do you want to Reboot ?";*/
		LoadString( 0, IDS_MSB_WARNING, szTit, sizeof(szTit) );
		LoadString( 0, IDS_USB_PORTERROR, szMsg, sizeof( szMsg ) );

		/*MultiByteToWideChar(0,0,buf,strlen(buf),szBuf,sizeof(szBuf));
		MultiByteToWideChar(0,0,title,strlen(title),szTit,sizeof(szTit));*/

		if (IDYES == MessageBox( pPnlData->getwnd(), szMsg, szTit, MB_YESNO | MB_ICONQUESTION) ) {
			// Ver4 リセット処理を関数化する 2003.01.06
			execute_reset();
		}else{
			system("echo 2-1 >  /sys/bus/usb/drivers/usb/unbind");
		}

	}
#endif
	//[NSV3 Porting] command to get full name of USB devices
	system("lsusb | grep -v 'hub' | cut -d' ' -f 7- > /fr0/.usb");
	struct stat st;
	stat("/fr0/.usb",&st);
	usbDrvNames.DriverMembers=0;
	usbDevNames.DeviceMembers=0;
	if(st.st_size!=0){
		FILE *fp=fopen("/fr0/.usb","r");
		if(fp!=NULL){
			char *line=NULL;
			size_t len;
			ssize_t read;
			int indx1=0;
			while((read = getline(&line,&len,fp)) != -1){
				usbDevNames.DeviceMembers++;
				strcpy(&usbDevNames.DeviceName[indx1++][0],line);
				//[NSV3 Porting] command to get Driver class name of USB devices
				system("lsusb -t | grep -v 'hub' | cut -d'=' -f3 | cut -d',' -f1 | uniq > /fr0/.usb1");
				stat("/fr0/.usb1",&st);
				if(st.st_size!=0){
					FILE *fp1 = fopen("/fr0/.usb1","r");
					if(fp1!=NULL){
						int indx2=0;
						while((read = getline(&line,&len,fp1)) != -1){
							if(line[0]==0x0a ) continue;		//[NSV3 Porting] escaping line if no Driver class name; specific case for USB webcam
							usbDrvNames.DriverMembers++;
							strupr(line);
							strcpy(&usbDrvNames.DriverName[indx2++][0],line);
						}
						fclose(fp1);
					}
				}
			}
			fclose(fp);
		}
	}
#endif

	// USBデバイス名称設定
	for( i=0 ; i<MAXMEMBERDEV ; i++ ){
		// USBデバイス名称表示($TRへ書き込み)
		nAddr = AD_USBROOT + (i*OFF_USBDEV);
		if( i < usbDevNames.DeviceMembers ){
			VLA_EvntWrite( SMEM_OM_SYS, nAddr, 20, (short *)usbDevNames.DeviceName[i] );
		} else {
			VLA_EvntWrite( SMEM_OM_SYS, nAddr, 20, (short *)szUsbSpace );
		}
	}

	// USBドライバ名称設定
	for( i=0 ; i<MAXMEMBERDRV ; i++ ){
		// USBドライバ名称表示($TRへ書き込み)
		nAddr = AD_USBDRV1 + (i*OFF_USBDRV);
		if( i < usbDrvNames.DriverMembers ){
			VLA_EvntWrite( SMEM_OM_SYS, nAddr, 10, (short *)usbDrvNames.DriverName[i] );
		} else {
			VLA_EvntWrite( SMEM_OM_SYS, nAddr, 10, (short *)szUsbSpace );
		}
	}

	return( 0 );
}

// ==========================================================================
/**
* FreeProjectFileDataの説明 \n
* プロジェクト情報保持領域の開放を行う関数です。
* @param	なし\n
* @return	なし
* @note 2003.10.31 NSV6:ラン終了処理対応により、新規追加
*/
// ==========================================================================
VOID	FreeProjectFileData( void )
{
	if ( pOrg ){
		free( pOrg );
		pOrg  = NULL;
	}
}


/**
 * SetVideoPositionRGB \n
 * ユーザによる調整量を設定する処理 \n
 * @param	void*		pvPnlHndl \n
 *				I : ユーザ部品インタフェース構造体 \n
 * @param	int			nX \n
 *				I : 水平方向調整量 \n
 * @param	int			nY \n
 *				I : 垂直方向調整量 \n
 * @param	int			nVideoChangePos[0](外部変数) \n
 *				O : 水平方向調整量 \n
 * @param	int			nVideoChangePos[1](外部変数) \n
 *				O : 垂直方向調整量 \n
 * @return	NONE \n
 * @see		SYSTMENUInit(), SetVideoCtrl() \n
 */
void SetVideoPositionRGB(
		void*			pvPnlHndl,
		int				nX,
		int				nY )
{
	/* 引数チェック */
	if( !pvPnlHndl ){ return; }

	/* 調整量設定 */
	nVideoChangePos[VIDEO_POS_X] = nX;
	nVideoChangePos[VIDEO_POS_Y] = nY;
}

/**
 * GetVideoPositionRGB \n
 * ユーザによる調整量を取得する処理 \n
 * @param	void*		pvPnlHndl \n
 *				I : ユーザ部品インタフェース構造体 \n
 * @param	int*		pX \n
 *				O : 水平方向調整量 \n
 * @param	int*		pY \n
 *				O : 垂直方向調整量 \n
 * @param	int			nVideoChangePos[0](外部変数) \n
 *				I : 水平方向調整量 \n
 * @param	int			nVideoChangePos[1](外部変数) \n
 *				I : 垂直方向調整量 \n
 * @return	NONE \n
 * @note	[NSV6262]RGB調整対応 2006.02.07 \n
 * @see		SYSTMENUOffEvent(), SetVideoCtrl() \n
 */
void GetVideoPositionRGB(
		void*			pvPnlHndl,
		int*			pX,
		int*			pY )
{
	/* 引数チェック */
	if( !pvPnlHndl ){ return; }

	/* 調整量取得 */
	if( pX ){
		*pX = nVideoChangePos[VIDEO_POS_X];
	}
	if( pY ){
		*pY = nVideoChangePos[VIDEO_POS_Y];
	}
}

/**
 * OffsetVideoPositionRGB \n
 * ユーザによる調整量を加算／減算する処理 \n
 * 調整量をビデオボード側にも反映する \n
 * @param	void*		pvPnlHndl \n
 *				I : ユーザ部品インタフェース構造体 \n
 * @param	int			nX \n
 *				I : 水平方向加算量 \n
 * @param	int			nY \n
 *				I : 垂直方向加算量 \n
 * @param	int			nVideoChangePos[0](外部変数) \n
 *				I : 水平方向調整量 \n
 * @param	int			nVideoChangePos[1](外部変数) \n
 *				I : 垂直方向調整量 \n
 * @return	NONE \n
 * @note	[NSV6262]RGB調整対応 2006.02.07 \n
 * @see		SYSTMENUOffEvent(), SetVideoCtrl() \n
 */
void OffsetVideoPositionRGB(
		void*			pvPnlHndl,
		int				nX,
		int				nY )
{
	int nSrc,nDest;

	/* 引数チェック */
	if( !pvPnlHndl ){ return; }

	/* 変更なしの場合は無処理 */
	if( !nX && !nY ){ return; }

	/* 補正値設定(video_lib.l) */
	if( nX ){
//		nSrc	= video_RGB_HVSet( 0, VIDEO_POS_X );	//[NSV3 Porting]:
//		nDest	= video_RGB_HVSet( nX, VIDEO_POS_X );	//[NSV3 Porting]:
		/* 補正値が変更されたら調整量更新 */
		if( nSrc != nDest ){
			nVideoChangePos[VIDEO_POS_X] += nX;
		}
	}
	if( nY ){
//		nSrc	= video_RGB_HVSet( 0, VIDEO_POS_Y );	//[NSV3 Porting]:
//		nDest	= video_RGB_HVSet( nY, VIDEO_POS_Y );	//[NSV3 Porting]:
		/* 補正値が変更されたら調整量更新 */
		if( nSrc != nDest ){
			nVideoChangePos[VIDEO_POS_Y] += nY;
		}
	}

	/* 補正値をレジスタに反映(video_lib.l) */
//	video_H_V_Set();		//[NSV3 Porting]:
}

// ==========================================================================
// [NSV820] 画面４隅２点長押し対応
// NS本体起動時および設定変更時にタッチパネルドライバに画面４隅２点長押しの設定値を通知
int		SetKeepTime2Coreners()
{
	#define SS_SYSMENU_DELAY		0x107

	path_id			path_id_tp0;
	error_code		ec;
	u_int32			keeptimeMilltime;

	// ptsetting.iniから設定値を取得
	int	keeptime = GetKeepTime2CorenersFromIni();
//	if( keeptime < 0 || AD_SYSMENU_KEEPTIME_UPLIMIT < keeptime  ){
//		keeptime = 0;
//	}

	// ドライバ側の精度はTICKS単位
	keeptimeMilltime = keeptime * CLOCKS_PER_SEC;

	ec = _os_open ( "/tp0", S_IREAD|S_IWRITE, &path_id_tp0 );
	if(ec!=SUCCESS) {
		#ifdef DEBUG_KEY_DOWN
		FILE* fp = fopen("/r0/KEPT", "a");
		fprintf( fp, "OPEN_ERROR=%X\n", ec );
		fclose( fp );
		#endif

		return ec;
	}

//	ec = _os_setstat ( path_id_tp0, SS_SYSMENU_DELAY, &keeptimeMilltime );		//[NSV3 Porting]:

	#ifdef DEBUG_KEY_DOWN
	_SLEEP(200);
	new_keeptime = 0x12345678;
	ec = _os_getstat ( path_id_tp0, SS_SYSMENU_DELAY, &keeptimeMilltime );
	#endif

	_os_close(path_id_tp0);

	#ifdef DEBUG_KEY_DOWN
	FILE* fp = fopen("/r0/KEPT", "a");
	fprintf( fp, "KEPT=%d\n", keeptimeMilltime );
	fclose( fp );
	#endif

	return	SUCCESS;
}


