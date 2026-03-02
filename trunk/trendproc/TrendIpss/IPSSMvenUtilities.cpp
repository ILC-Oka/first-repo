// ============================================================================
// @(h) IPSSMevnUtilites.cpp		NS_Ver7.00E	( 2007.11.06 S.Nakata )

// ============================================================================
// @(s) マルチベンダ用IPSSXXXの汎用的な関数を記述する
//  

// ============================================================================
/**
* @file  IPSSMevnUtilites.cpp
* マルチベンダ用IPSSXXXの汎用的な関数を記述する
*
*/

// ============================================================================
#include "TrendCommonInclude.h"
#include "TableIniFunc.h"
#include "Apt_CommRun.h"
#include "FgwProfile.h"
#include "ProtUserFuncRun.h"

/* FinsGatewayインクルード */
/*
#include "nsbs.h"
#define BOOL C_BOOL
#define BOOLEAN C_BOOLEAN
#include "FinsGW.h"
#include "FgwGenlib.h"
#undef BOOLEAN
#undef BOOL
#undef MAX_PATH

#define FGW_H
#include <windows.h>
#include <tchar.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#define _OPT_PROTOS
#include <modes.h>
#include <dir.h>
#include <io.h>
#include <dlogrun.h>
#include <PnlAlarm.h>
#include <PnlTrend.h>
#include <PnlShare.h>

#include "TableiniFunc.h"
#include <ipssrun.h>
#include "host.h"
#include "MultiVendor.h"
#include "Apt_CommRun.h"
#include "ProtUserFuncRun.h"
#include "ConfigData.h"
*/

#define IPSSMVENUTIL_DEBUG	0

//inline void noFunc(...){}
#if IPSSMVENUTIL_DEBUG
#define IPSSMVEN_DEBUG_PRINT printf
#else
#define IPSSMVEN_DEBUG_PRINT noFunc
#endif

//////////////////////////////////////////////////////////////////////////
/**
* 指定したiniファイルの情報を読み込む<BR>
*
* @param	INI_INF IniInf <BR>
* 			I:iniファイル情報 <BR>
* @param	char* pData <BR>
* 			O:読み込んだ設定 <BR>
* @return	int ec<BR>
*
* @see		NONE <BR>
* @note		2008.05.14 [NSV700L] SiemensでデータブロックのREALがおかしい不具合 新規作成
*			システムメニューの関数をTrendProcに移植
*/
static int GetIniData(
		INI_INF			IniInf,			// IniFile取得用情報
		char			*pData)			// 読み込み値
{
	short			nCnt = 0;
	DWORD			dwLen = 0;
	error_code		ec = 0;

	// 読み込みなので"ro"付きとする 2001.08.01
	char cIniFile[256] = {0};
	if ( (IniInf.szIni[1]=='f') && (IniInf.szIni[2]=='r') ){
		strcpy( cIniFile, "/" );
		strcat( cIniFile, &IniInf.szIni[1] );
	} else {
		strcpy( cIniFile, IniInf.szIni );
	}

	// iniファイルの読み込み
	if  ( IniInf.szKey[0] == NULL ){
		//ec = getLineOfTable( cIniFile, pData, IniInf.szSct, 1 );	/* 号機は１固定 */ //TBD no def in os9 need to add library
	}
	else{
		/* IPTableの情報は大きい場合があるためバッファ拡大 2000.09.04 */
		if ( strcmp( IniInf.szKey, "IpTable" ) ){ nCnt = SZ_INI_NORMAL;  }
		else									{ nCnt = SZ_INI_IPTABLE; }
		TRACE1(("GET2 INI Start [%s]\n", cIniFile));
		dwLen = GetPrivateProfileString( IniInf.szSct,
										 IniInf.szKey,
										 IniInf.szDef,
										 pData,
										 nCnt,
										 cIniFile);
		TRACE1(("GET2 : Sct=%s, Key=%s, Def=%s, Data=%s\n",
				IniInf.szSct, IniInf.szKey, IniInf.szDef, pData));
	}
	return( ec );
}

///////////////////////////////////////////////////////////////////////////////
/**
* IPSSGetHostSectionID() <BR>
* ホスト名からHostTable.iniのセクション番号（[HOSTxx]のxx部分）を返す関数です。 <BR>
*
* @param	HOST		Host <BR>
*		I：これから書き込むホストの情報。<BR>
*
* @return	int セクション番号 <BR>
*
* @note 2007.07.20	[NSV700] 対象のホストIDに書き込めない。NS-Runtimeから流用しNSJの処理を追加 <BR>
*		2008.01.18	[NSV800] 共通関数とするため、IPSSに移動。<BR>
*/
int IPSSGetHostSectionID( HOST* Host )
{
	#if  0

	///[NSV8] FB/16 : 修正案
	char		szHostNameMulti[128] = {0};
	WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, Host->szHostName, -1, szHostNameMulti, sizeof( szHostNameMulti ), NULL, NULL);

	ConfigData	cfg;
	hostRegInfo	hostReg;
	hostReg.hostId = 0;
	cfg.getHostInfo( szHostNameMulti, hostReg );
	TRACE0(("IPSSGetHostSectionID#hostNo=%d\n", hostReg.hostId));
	return	hostReg.hostId;

	#else

	char szHost[512]		= {0};
	INI_INF IniInfHostName = HostIni_Def[12];
	HOST hHostData = {0};
	
	// ホスト総数の取得
	int nHostNum = 0;
	char szHostNum[10] = {0};
	char szHostTablePass[_MAX_PATH] = {0};
	
	GetIniData( HostIni_Def[10], szHostNum );
	nHostNum = atoi( szHostNum );
	
	// ホスト数を取得し、その数分ループを行いセクションを見つける
	for( int i = HOSTTABLE_SECTION_TOP_NUMBER; i <= nHostNum + HOSTTABLE_SECTION_TOP_NUMBER; i++ ){
		char szHostID[10] = {0};
		char szHostNameFromIni[128] = {0};
		sprintf( szHostID, "%d", i );
		
		sprintf( szHost, IniInfHostName.szSct, szHostID );
		strcpy( IniInfHostName.szSct, szHost );
		
		// ホストID：iのホスト名の取得
		GetIniData( IniInfHostName, szHostNameFromIni );
		
		// 設定を書き込む先のホスト名
		char szHostNameMulti[128] = {0};
		WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, Host->szHostName, -1, szHostNameMulti, sizeof( szHostNameMulti ), NULL, NULL);
		
		// ホストIDとホスト情報のIDが一致？
		if( strcmp( szHostNameFromIni, szHostNameMulti ) == 0 ){
			// 指定のIDを返す
			return i;
			break;
		}else{
			// 再度フォーマット文字を初期化
			strcpy( IniInfHostName.szSct, _T("HOST%s") );
		}
		// NSJがあった場合、再度検索をかける。
		if( ExtGetHostName( NSJ_HOST_ID, &hHostData ) == 1 ){
			char szHostID[10] = {0};
			char szHostNameFromIni[128] = {0};
			sprintf( szHostID, "%d", i );
			
			sprintf( szHost, IniInfHostName.szSct, szHostID );
			strcpy( IniInfHostName.szSct, szHost );
			
			// ホストID：iのホスト名の取得
			GetIniData( IniInfHostName, szHostNameFromIni );
			
			// 設定を書き込む先のホスト名
			char szHostNameMulti[128] = {0};
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, Host->szHostName, -1, szHostNameMulti, sizeof( szHostNameMulti ), NULL, NULL);
			
			// ホストIDとホスト情報のIDが一致？
			if( strcmp( szHostNameFromIni, szHostNameMulti ) == 0 ){
				// 指定のIDを返す
				return i;
				break;
			}else{
				// 再度フォーマット文字を初期化
				strcpy( IniInfHostName.szSct, _T("HOST%s") );
			}
		}else{
			// NOP
		}
	}
	return 0;

	#endif
}

//////////////////////////////////////////////////////////////////////////
/**
* PLCのエンディアンがビッグエンディアンであるかどうかを返す。<BR>
*
* @param	void *pHandle <BR>
* 			I:部品ハンドル <BR>
* @param	POMRON_DEVICE pOmDev <BR>
* 			I:ホスト情報を取得したいアドレス <BR>
* @return	int <BR>
*			TRUE :ビッグエンディアンCPU <BR>
*			FALSE:リトルエンディアンCPU <BR>
*
* @see		NONE <BR>
* @note		2008.05.14 [NSV700L] SiemensでデータブロックのREALがおかしい不具合 新規作成
*			同様の関数がTrendProcにもあるので注意すること！！！！！
*/
BOOL PNLIsCPUBigEnd( PPANEL_RUN_GLOBAL pprgGlobal, PADDRESS_NUM pAddrNum )
{
	if( !pprgGlobal || !pAddrNum ){
		return FALSE;
	}
	
	HOST_RUN hostData = {0};
	POMRON_DEVICE pOmDev = ( POMRON_DEVICE )&pAddrNum->data.localdevDev;
	PNLLDGetHostRunData( pOmDev->wHostID, &hostData );
	
	// CPUのエンディアンがビッグエンディアンである場合TRUE
	switch( hostData.wTarget ){
		case PLC_TYPE_SS7:
			return TRUE;
			break;
		default:
			if( hostData.wDwordEndian == DWORD_END_INDEX_HL ){
				return TRUE;
			}
			break;
	}
	
	return FALSE;
}

