// ==========================================================================
// @(h) ComuConf.h 					ver 01.00 ( 1999.09.25 上原　智良 )

// @(s)
// 通信設定画面処理用ヘッダー
// 本ファイルは通信設定画面用関数で使用する
// 構造体に関するヘッダーファイルである。
//
// ==========================================================================
// 2002.12.14	CheckProtocol用の定義を追加	*A*

#ifndef _COMUCONF_H_INC
#define _COMUCONF_H_INC 1

#include <tchar.h>
#include "ProtUserFuncRun.h"
#include "apt2api.h"

// ==========================================================================
//	ユーザー定数定義
// ==========================================================================
#define CMU_PAGE_ADDRESS	405				///< 通信条件表示フレームのページ

#define CMU_NTLK_TIME_STR	5
#define CMU_NTLK_TIME_END	6
#define INF_SERVICE_END		",AreaCheck"

// CheckProtocolの引数
#define	CP_A	0x01	// シリアルポートAのチェック
#define	CP_B	0x02	// シリアルポートBのチェック
#define	CP_ALL	0x03	// 全てチェック

#define	KEY_BTN_DWN		0	// [NSV660]▽ボタン押下
#define	KEY_BTN_UP		1	// [NSV660]△ボタン押下

/// 通信ボーレートテーブル
const int baud_table[]={0,2400,4800,9600,19200,38400,57600,115200,76800,0};	

/// NS15 オムロン系のプロトコル設定画面番号
const WORD PAGE_SYSMENU_COMM = 4006;
/// NS15 オムロン系のプロトコル設定画面番号
const WORD PAGE_SYSMENU_PROTOCOL_OMRON = 4010;
/// NS15 マルチベンダ系のプロトコル設定画面番号
const WORD PAGE_SYSMENU_PROTOCOL_MULTIVENDER = 4040;

/// NS15プロトコル画面かどうかの判別
inline bool ISXGAProtocolSysPage( int nPage )
{
	if( nPage == PAGE_SYSMENU_PROTOCOL_OMRON || nPage == PAGE_SYSMENU_PROTOCOL_MULTIVENDER ){
		return true;
	}else{
		return false;
	}
}

/// FinsGateway設定情報(実体はComuConf.cpp)
extern FGW_INF sFgwInf;

/// XGA解像度の判別用
inline bool IsXGAResolution()
{
	if( getResolution() == 'X' ){
		return true;
	}else{
		return false;
	}
}


// ==========================================================================
//	ＩＮＩ情報
// ==========================================================================
/* FgwNTLK.iniへのタイムアウト設定書き込みを追加 2000.11.08 */
/* リトライ回数はFgwNTLK.iniには書きこまない     2000.11.24 */

/// 通信設定iniファイル情報 
const PROFILE_INF	CmuCnf[] = {
/* 0 */	{ _T("/fr0/etc/System.ini"),	_T("Com"),	_T("MessageInterval"),	_T("200"),	INITYP_SHORT,	AD_PTMEM,	1},
	    { _T("/fr0/etc/System.ini"),	_T("Com"),	_T("TimeOut"),		_T("3"),	INITYP_SHORT,	AD_TIMEOUT,	1},
	    { _T("/fr0/etc/System.ini"),	_T("Com"),	_T("RetryCnt"),		_T("3"),	INITYP_SHORT,	AD_RETRY,	1},
	    { _T("/fr0/etc/System.ini"),	_T("Com"),	_T("AutoRevert"),	_T("True"),	INITYP_TEXT,	AD_AUTORET,	1},
	    { _T("/fr0/etc/Barcode.ini"),   _T("Barcode"),	_T("Enter"),	_T("Auto"),	INITYP_TEXT,	AD_ABAR_ENTRY,	1},

/* 5 */ { _T("/fr0/etc/FgwNtlk.ini"),	_T("NTLK0"),_T("TimeOut"),		_T("3"),	INITYP_TIMEOUT,	AD_TIMEOUT,	1},
	    { _T("/fr0/etc/FgwNtlk.ini"),	_T("NTLK1"),_T("TimeOut"),		_T("3"),	INITYP_TIMEOUT,	AD_TIMEOUT,	1},
		/* CLKステータス読み出し追加 2002.10.21 */
/* 7 */	{ _T("/fr0/etc/CLK.ini"),		_T("CLK"),	_T("STATUS"),		_T("OFF"),	INITYP_TEXT,	AD_CLK_STAT,1},
		{ _T("/fr0/etc/CLK.ini"),		_T("CLK"),	_T("VariableOffset"),	_T("0"),INITYP_SHORT,	AD_CLK_STATADR,1},
};

/// CmuIniの設定指定番号
typedef enum {
	DF1_ERRCHK_PORTA = 62,		///< 62:ポートA エラーチェック
	DF1_ERRCHK_PORTB,			///< 63:ポートB エラーチェック
	DF1_DUPLEX_PORTA,			///< 64:ポートA 二重通信モード
	DF1_DUPLEX_PORTB,			///< 65:ポートB 二重通信モード
	DF1_NODENO_PORTA,			///< 66:ポートA 自ノードアドレス
	DF1_NODENO_PORTB,			///< 67:ポートB 自ノードアドレス
} _CMU_INI_INFO;

/// 各種PLC機種・通信設定iniファイル情報
const INI_INF	CmuIni[] = {
/* 0 */	{ "/fr0/etc/FgwAPT.ini",	"Services",	"Services",		"RUT0,RUT1,CPU_UNIT,HSV0,HSV1" },

/* 1 */	{ "/fr0/etc/FgwHlk.ini",	"HLK0",		"ComSet",		"9600,7,2,E" },
		{ "/fr0/etc/FgwNtlk.ini",	"NTLK0",	"ComSet",		"38400,8,2,0" },
		{ "/fr0/etc/NtlPrtTbl.ini",	"NTLK0",	"\0",			"1,NTLinkCS1,1:n,1,CS1-CPU" },
		{ "/fr0/etc/Barcode.ini",	"Barcode",	"ComSet",		"9600,7,2,E" },

/* 5 */	{ "/fr0/etc/FgwHlk.ini",	"HLK1",		"ComSet",		"9600,7,2,E" },
		{ "/fr0/etc/FgwNtlk.ini",	"NTLK1",	"ComSet",		"38400,8,2,O" },
		{ "/fr0/etc/NtlPrtTbl.ini",	"NTLK1",	"\0",			"1,NTLinkCS1,1:n,1,CS1-CPU" },
		{ "/fr0/etc/Barcode.ini",	"Barcode",	"ComSet",		"9600,7,2,E" },

/* 9 */	{ "/fr0/etc/FgwAPT.ini",	"RouteTable",	"LocalNetworks",	"1,17" },
		{ "/fr0/etc/ETN.ini",		"FINS",		"NodeID",		"1" },
		{ "/fr0/etc/ETN.ini",		"FINS",		"UdpPortNumber","0" },
		{ "/fr0/etc/System.ini",	"Ethernet",	"IPAddress",	"0.0.0.0" },
		{ "/fr0/etc/System.ini",	"Ethernet",	"SubnetMask",	"0.0.0.0" },
		{ "/fr0/etc/System.ini",	"Ethernet",	"IPRouter",		"0.0.0.0" },

/*15 */	{ "/fr0/etc/ETN.ini",		"IpTable",	"IpTable",		"0,0.0.0.0" },
		/* 2001.06.21 追加 読出し専用としてCheckNTLKInit(),ForOmronSystemCheck()関数で使用する(S) */
/*16 */	{ "/fr0/etc/FgwAPT.ini",	"Services",	"Services",		"RUT0,RUT1,CPU_UNIT,HSV0,HSV1" },
		{ "/fr0/etc/NtlPrtTbl.ini",	"NTLK0",	"\0",			"1,NTLinkCS1,1:n,1,CS1-CPU" },
		{ "/fr0/etc/NtlPrtTbl.ini",	"NTLK1",	"\0",			"1,NTLinkCS1,1:n,1,CS1-CPU" },
		/* 2001.06.21 追加 CheckNTLKInit(),ForOmronSystemCheck()関数で使用する(E) */
		/* CLK設定追加 2001.08.01 */
/*19 */	{ "/fr0/etc/CLK.ini",		"CLK",		"NodeID",		"1" },
		{ "/fr0/etc/CLK.ini",		"CLK",		"Baudrate",		"0" },
/*21 */	{ "/fr0/etc/ETN.ini",		"LinkSpeed","SetID",		"0" },
		// 三菱プロコンポート用設定		*A*
/*22 */	{ "/fr0/etc/FgwHlk.ini",	"MPRO0",	"ComSet",	"19200,8,1,O" },
		{ "/fr0/etc/FgwHlk.ini",	"MPRO0",	"FX-2PIF",	"Disable"	  },
		{ "/fr0/etc/FgwHlk.ini",	"MPRO1",	"ComSet",	"19200,8,1,O" },
		{ "/fr0/etc/FgwHlk.ini",	"MPRO1",	"FX-2PIF",	"Disable"	  },
		// 温調ユニット用設定			*B*
/*26 */	{ "/fr0/etc/FgwHlk.ini",	"THERMO0",	"ComSet",	"9600,7,2,E" },
		{ "/fr0/etc/FgwHlk.ini",	"THERMO1",	"ComSet",	"9600,7,2,E" },
		// メモリリンクユニット用設定	*B*
/*28 */	{ "/fr0/etc/FgwHlk.ini",	"MEMLINK0",	"ComSet",		"9600,7,2,E" },
		{ "/fr0/etc/FgwHlk.ini",	"MEMLINK0",	"FlowControl",	"None" },
		{ "/fr0/etc/FgwHlk.ini",	"MEMLINK0",	"Response",		"No" },
		{ "/fr0/etc/FgwHlk.ini",	"MEMLINK1",	"ComSet",		"9600,7,2,E" },
		{ "/fr0/etc/FgwHlk.ini",	"MEMLINK1",	"FlowControl",	"None" },
		{ "/fr0/etc/FgwHlk.ini",	"MEMLINK1",	"Response",		"No" },
/*34 */	{ "/fr0/etc/System.ini",	"PLCboard",	"PLCboard",		"0" },
		// モデム用設定 NSV6
/*35 */	{ "/fr0/etc/FgwAPTHsvM.ini","HSVM0",	"ComSet",		"38400,8,1,N" },
		{ "/fr0/etc/FgwAPTHsvM.ini","HSVM1",	"ComSet",		"38400,8,1,N" },
		// NSJ用設定 NSV7
/*37 */	{ "/fr0/etc/System.ini",	"NSJ",		"NSJ",		"0" },
/*38 */	{ "/fr0/etc/FgwAPT.ini",	"UnitID",	"ETN",		"17" },
/*39 */	{ "/fr0/etc/FgwAPT.ini",	"UnitID",	"RUN",		"51" },

		// [NSV660] ﾏﾙﾁﾍﾞﾝﾀﾞ設定(MVEN 共通)
/*40 */	{ "/fr0/etc/FgwHlk.ini",	"MVEN0",	"ComSet",		"19200,8,1,O" },
		{ "/fr0/etc/FgwHlk.ini",	"MVEN0",	"CpuType",		"FX" },
		{ "/fr0/etc/FgwHlk.ini",	"MVEN1",	"ComSet",		"19200,8,1,O" },
		{ "/fr0/etc/FgwHlk.ini",	"MVEN1",	"CpuType",		"FX" },

		// [NSV660] ﾏﾙﾁﾍﾞﾝﾀﾞ設定(三菱ＦＸ)
/*44 */	{ "/fr0/etc/FgwHlk.ini",	"MVEN0",	"McalNo",		"0" },
		{ "/fr0/etc/FgwHlk.ini",	"MVEN0",	"McpuNo",		"255" },
		{ "/fr0/etc/FgwHlk.ini",	"MVEN1",	"McalNo",		"0" },
		{ "/fr0/etc/FgwHlk.ini",	"MVEN1",	"McpuNo",		"255" },
		// [NSV660] ﾏﾙﾁﾍﾞﾝﾀﾞ設定(Siemens)
/*48 */	{ "/fr0/etc/FgwHlk.ini",	"MVEN0",	"MPIAddr_PT",	"1" },
		{ "/fr0/etc/FgwHlk.ini",	"MVEN0",	"MPIAddr_PLC",	"2" },
		{ "/fr0/etc/FgwHlk.ini",	"MVEN0",	"MPIAddr_MAX",	"31" },
		{ "/fr0/etc/FgwHlk.ini",	"MVEN0",	"SlotNo_CPU",	"2" },
		{ "/fr0/etc/FgwHlk.ini",	"MVEN0",	"RackNo_PLC",	"0" },
/*53 */	{ "/fr0/etc/FgwHlk.ini",	"MVEN1",	"MPIAddr_PT",	"1" },
		{ "/fr0/etc/FgwHlk.ini",	"MVEN1",	"MPIAddr_PLC",	"2" },
		{ "/fr0/etc/FgwHlk.ini",	"MVEN1",	"MPIAddr_MAX",	"31" },
		{ "/fr0/etc/FgwHlk.ini",	"MVEN1",	"SlotNo_CPU",	"2" },
		{ "/fr0/etc/FgwHlk.ini",	"MVEN1",	"RackNo_PLC",	"0" },
		// [NSV660]新温調ユニット用設定
/*58 */	{ "/fr0/etc/FgwHlk.ini",	"CWAYF0",	"ComSet",	"9600,7,2,E" },
		{ "/fr0/etc/FgwHlk.ini",	"CWAYF1",	"ComSet",	"9600,7,2,E" },
		// [NSV660] ﾏﾙﾁﾍﾞﾝﾀﾞ設定(三菱ＦＸ)
/*60 */	{ "/fr0/etc/FgwHlk.ini",	"MVEN0",	"WaitTime",		"7" },
		{ "/fr0/etc/FgwHlk.ini",	"MVEN1",	"WaitTime",		"7" },
		// [NSV700E] RockWell DF1
/*62 */	{ "/fr0/etc/FgwHlk.ini",	"MVEN0",	"ErrorCheck",	"CRC-16" },
		{ "/fr0/etc/FgwHlk.ini",	"MVEN1",	"ErrorCheck",	"CRC-16" },
/*64 */	{ "/fr0/etc/FgwHlk.ini",	"MVEN0",	"Duplex",		"FULL" },
		{ "/fr0/etc/FgwHlk.ini",	"MVEN1",	"Duplex",		"FULL" },
/*66 */	{ "/fr0/etc/FgwHlk.ini",	"MVEN0",	"DF1MyNodeNo",	"0" },
		{ "/fr0/etc/FgwHlk.ini",	"MVEN1",	"DF1MyNodeNo",	"0" },
#ifdef _LINUX
		//NSv3: addition of VNC and FTP password
/*68 */	{ "/etc/.Password.ini", "VNC", "MonitorPassword", "" },
		{ "/etc/.Password.ini", "VNC", "OperationPassword", "" },
		{ "/etc/.Password.ini", "VNC", "MaxClients", "0" },
		{ "/etc/.Password.ini", "FTP", "Password", "" },
#endif		
	
};

/// CmuCnf登録数
#define CMU_CNF_NUM				sizeof( CmuCnf )/sizeof( PROFILE_INF )
/// CmuIni登録数
#define CMU_INIDATA_NUM			sizeof( CmuIni )/sizeof( INI_INF )

// ==========================================================================
//	関数定義
// ==========================================================================
void SetLocalNet( char *pBuf );
void SetLocalNet_NSJ( char *pBuf );
short CheckPrVersion(void *pvPnlHndl, short *nProtocol, short nKeyBtn, short nPort );

#endif		// _COMUCONF_H_INC
