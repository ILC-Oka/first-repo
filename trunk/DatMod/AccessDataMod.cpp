// ============================================================================
// @(h) AccessDatMod.CPP 	2006.09.27 

// @(s)
//    	データモジュールアクセス関数

// 修正履歴: 2006/09/27 新規
#if 0
#include "os2.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <io.h>

#include "apt_commRun.h"

#include <winemu.h>
#include <run.h>
#include <ipssrun.h>

#include <PnlAlarm.h>
#include <PnlTrend.h>
#include <PnlShare.h>
#include "pnlld.h"

#include "host.h"

#include "tableinifunc.h"

#undef IPSSChgEndianAdr
#endif //0
#include "runv3commoninclude.h"
/****************************************************************************/
/*	外部参照定義変数														*/
/****************************************************************************/
extern WORD  g_wTotalHostNum;
extern HOST *pHostDataGlobal;
extern int PNLGetPrivateProfileString( const char*, const char*, const char*, char *, int, const char* );
extern BOOL GetOneWord(char *cBuf,long *lHead,char *cWord);

void DMstrupr( char *s );
short CheckNTLinkCV(char* cSerial, char* cFileName );
short CheckHighCV(char* cSerial, char* cFileName);

static char* service_table[] = {
	"NTLK",		/* NTリンク */
	"HLK",		/* 上位リンク */
	"THERMO",	/* 温調ユニット */
	"CWAY",		/* 温調ユニット */
	"CWAYF",	/* 温調ユニット */
	"MPRO",		/* 三菱プロコン */
	"MVEN",		/* マルチベンダ */
	NULL,		
};

// 機能		:	文字列を大文字にする
//
// 返り値	:	なし
//
// 機能説明	:	
//
void DMstrupr( char *s )
{
	int i;

	if(!s){
		return;
	}

	for( i=0; s[i] != 0; i++ ){
		if( ( ( s[i] >= 'a' )&&( s[i] <= 'z' ) ) ){
			s[i] = s[i] + ('A'-'a');
		}
	}
}

/**
 * 画面切換高速モードを確認する \n
 * @param void *pData \n
 *			I: PANEL_RUN_GLOBALの構造体ポインタ
 * @return short \n
 *			1 : SCREEN_CHANGE_NORMAL	- 通常 \n
 *			2 : SCREEN_CHNAGE_HIGH		- 高速 \n
 * @note 2006.09.26[NSV670]画面切換高速化対応 新規作成 \n
 * @tdoto 1. 2007.02.20[NSV6651]ETN/CLKもINIの情報に従って、モードを切り換えるようにする \n
 *
 */
void PNLSetScreenChgMode( void* pData )
{
	int i = 0, j = 0;
	char cModeBuf[8] = {0};
	char cPlc[256] = {0};
	BOOL bCheckIni = FALSE;
	char szService[10] = {0};

	short nMode = 0;

	PPANEL_RUN_GLOBAL	pprgGlobal;
	PPANEL_SHARE_DATA	pShareData;

	pprgGlobal = ( PPANEL_RUN_GLOBAL )pData;
	pShareData = ( PPANEL_SHARE_DATA )pprgGlobal->getShareData();

	/* データモジュールの有無を確認 */
	if( !pShareData ){
		return;
	}

	/* FgwApt.iniからServiceを取得し、SerialA/SerialBを使用するかを判断する */
	PNLGetPrivateProfileString("Services", "Services", "", cPlc, 256, "/fr0/etc/FgwAPT.ini");
	for( i = 0; service_table[i] && !bCheckIni; i++ ){
		for( j = 0; j < 2 && !bCheckIni; j++ ){
			sprintf( szService, "%s%d", service_table[i], j );
			if( strstr( cPlc, szService ) ){
				bCheckIni = TRUE;
			}
		}
	}

	// todo 1. 通信方法に関わらずINIファイルからモードを取得する
	bCheckIni = TRUE;

	/* ScreenChangeキーの値から高速／標準を判断する	*/	
	if( bCheckIni ){

//=======================================================
//[NSV3 porting] : correcting the name of file for LINUX
//=======================================================
#ifdef _LINUX
		PNLGetPrivateProfileString("ScreenChange", "ScreenChange", "0", cModeBuf, 8, "/fr0/etc/System.ini");
#else
		PNLGetPrivateProfileString("ScreenChange", "ScreenChange", "0", cModeBuf, 8, "/fr0/etc/System.Ini");
#endif
		if(strcmp(cModeBuf,"1") == 0){
			pShareData->nScreenMode = SCREEN_CHANGE_HIGH;
		}else{
			pShareData->nScreenMode = SCREEN_CHANGE_NORMAL;
		}
	}else{
		pShareData->nScreenMode = SCREEN_CHANGE_HIGH;
	}	
}

/**
 * 画面切換高速モードを取得する \n
 * @param void *pData \n
 *			I: PANEL_RUN_GLOBALの構造体ポインタ
 * @return short \n
 *			0 : SCREEN_CHANGE_NONE		- 未確認 \n
 *			1 : SCREEN_CHANGE_NORMAL	- 通常 \n
 *			2 : SCREEN_CHNAGE_HIGH		- 高速 \n
 * @note 2006.09.13[NSV670]画面切換高速化対応 新規作成 \n
 *
 */
short PNLGetScreenChgMode( void* pData)
{
	PPANEL_RUN_GLOBAL	pprgGlobal;
	PPANEL_SHARE_DATA 	pShareData=NULL;

	pprgGlobal = ( PPANEL_RUN_GLOBAL )pData;
	pShareData = ( PPANEL_SHARE_DATA )pprgGlobal->getShareData();

	//データモジュールの有無を確認
	if(!pShareData){
		return SCREEN_CHANGE_NORMAL;
	}

	return pShareData->nScreenMode;	
}


