// ============================================================================
// @(h) HostTableWrite.cpp 		ver 06.00 ( 2004.03.17 清水　剛 )

// @(s)
// HostTable.iniファイルを更新するための処理
// 本ファイルは通信設定画面で使用する関数を集めたものである。
//
// ============================================================================

// 2004.03.17	新規作成
// ============================================================================

#include "runv3commoninclude.h"
//#include "nsbs.h"
//#include <windows.h>
//#include <winuser.h>
//#include <tchar.h>
//#include <stdlib.h>
//#include <string.h>
//#include "Run.h"
//#include "IPSSRun.h"
#include "Apt_CommRun.h"
#include "StructUserFunc.h"
#include "ProtUserFuncRun.h"
#include "resource.h"
#include "ComuConf.h"
#include "AptComDef.h"
#include "host.h"
#include "LancRst.h"

#include "nsconst.h"
#include "ConfigData.h"

// ==========================================================================
//	定数
// ==========================================================================
#define INI_SERIALPR_NOUSE		-1
#define INI_SERIALPR_PTMEM		0
#define INI_SERIALPR_NTLK_1		1
#define INI_SERIALPR_NTLK_N		2
#define INI_SERIALPR_ETN		3		/* Ethernet or CLK */
#define INI_SERIALPR_MPROC		4
#define INI_SERIALPR_THERMO		5
#define INI_SERIALPR_HLK		6
#define INI_SERIALPR_SENSOR		7

// ==========================================================================
//	変数宣言
// ==========================================================================
INI_INF	HostIni[] = {	/* HostTable.iniの情報 */
/* 0 */	{ _T("/fr0/etc/Hosttable.ini"),	_T("HOST2"),	_T("Protocol"),	_T("2") },
/* 1 */	{ _T("/fr0/etc/Hosttable.ini"),	_T("HOST3"),	_T("Protocol"),	_T("2") },
/* 2 */	{ _T("/fr0/etc/Hosttable.ini"),	_T("Hosts"),	_T("Hosts"),	_T("3") },
/* 3 */	{ _T("/fr0/etc/Hosttable.ini"),	_T("HOST"),		_T("TimeOut"),	_T("3000") },
/* 4 */	{ _T("/fr0/etc/Hosttable.ini"),	_T("HOST"),		_T("RetryCnt"),	_T("5") },
/* 5 */	{ _T("/fr0/etc/Hosttable.ini"),	_T("HOST"),		_T("AutoRevert"),	_T("1") },
/* 6 */	{ _T("/fr0/etc/Hosttable.ini"),	_T("HOST"),		_T("0111Max"),	_T("127") },
/* 7 */	{ _T("/fr0/etc/Hosttable.ini"),	_T("HOST"),		_T("NetAddr"),	_T("1") },	/* [NSV672] */
/* 8 */	{ _T("/fr0/etc/Hosttable.ini"),	_T("HOST"),		_T("NodeAddr"),	_T("1") },	/* [NSV672] */
/* 9 */	{ _T("/fr0/etc/Hosttable.ini"),	_T("HOST"),		_T("HostType"),	_T("1") },	/* [NSV672] */
/* 10 */{ _T("/fr0/etc/Hosttable.ini"),	_T("Hosts"),	_T("Hosts"),	_T("2") },		/* [NSV700] ホストの総数 */
/* 11 */{ _T("/fr0/etc/Hosttable.ini"),	_T("HOST%s"),	_T("HostNumber"),	_T("0") },	/* [NSV700] ホストID */
/* 12 */{ _T("/fr0/etc/Hosttable.ini"),	_T("HOST%s"),	_T("HostName"),	_T("0") },		/* [NSV700] ホスト名*/
/* 13 */{ _T("/fr0/etc/Hosttable.ini"),	_T("HOST%s"),	_T("Protocol"), _T("0") },			/* [NSV800] プロトコル番号*/
/* 14 */{ _T("/fr0/etc/Hosttable.ini"),		_T("HOST%s"),	_T("IpAddress"), _T("0.0.0.0") },	/* [NSV800] IPアドレス*/
/* 15 */{ _T("/fr0/etc/Hosttable.ini"),	_T("HOST%s"),	_T("CommunicationPass"), _T("0") },	/* [NSV800] ルートパス*/
/* 16 */{ _T("/fr0/etc/Hosttable.ini"),	_T("HOST%s"),	_T("CipCommSettingType"), _T("0") },/* [NSV800] ルートパスの選択フラグ*/

};

// ==========================================================================
//	extern宣言
// ==========================================================================
extern BOOL GetHostFromHostID( WORD wHostID, HOST *hData );


/****************************************************************************/
/**
* SetSerialInfo(シリアルポートの情報を書き換える) \n
*   ・プロトコル番号
*   プロトコル種別の番号と書き込む番号\n
*   1:使用しない	→ -1
*   2:NT Link 1:1	→ 1\n
*   3:NT Link 1:N	→ 2\n
*   4:MPROC			→ 4\n
*   5:BCR			→ 変更不要\n
*   6:THERMO		→ 5\n
*   7:MEMLINK		→ 変更不要\n
*   8:HLK			→ 6\n
*   9:MODEM			→ 変更不要\n
*  10:SENSOR		→ 7\n
* 
* @param	void		*pvPnlHndl		I:部品ハンドル
* @param	short		nHostNo			I:シリアルAorB (A=2, B=3)
* @param	short		nProtocol		I:プロトコル種別の番号
* @param	char		*pBuf			I:文字列用バッファ
*
* @return	short	0 : 書込み無し\n
*					1 : 書込み有り
*
* @see		SetProfieComuInf
*/
short SetSerialInfo(
	void	*pvPnlHndl,
	short	nType,
	short	nProtocol,
	char	*pBuf){

	short	nSerialNo;

	/* パラメータチェック */
	if( (pvPnlHndl==NULL) || (pBuf==NULL) ){
		return 0;
	}

	/* プロトコル種別によりHostTable.iniのプロトコルNoを求める */
	switch( nProtocol ){
	case PRT_NONE:		/* 使用しない */
		nSerialNo = -1;
		break;
	case PRT_NTLK1:		/* NT Link 1:1 */
		nSerialNo = 1;
		break;
	case PRT_NTLKN:		/* NT Link 1:N */
		nSerialNo = 2;
		break;
	case PRT_MPRO:		/* 三菱PLC */
		nSerialNo = 4;
		break;
	case PRT_THERMO:	/* 温調 */
		nSerialNo = 5;
		break;
	case PRT_HLK:		/* 上位リンク */
		nSerialNo = 6;
		break;
	case PRT_SENSOR:	/* センサー */
		nSerialNo = 7;
		break;
	case PRT_MVEN_SI:	/* [NSV660]マルチベンダ(Siemense) */
		nSerialNo = 11;
		break;
	case PRT_MVEN_FX:	/* [NSV660]マルチベンダ(三菱FX) */
		nSerialNo = 12;
		break;
	default:			/* その他：変更不要 */
		return 0;
		break;
	}

	/* HOST2(SerialA), HOST3(SerialB)の[Protocol]を変更する */
	sprintf( pBuf, _T("%d"), nSerialNo );
	if( nType == 2 ){
		SetIniData( HostIni[0], pBuf );
	}else{
		SetIniData( HostIni[1], pBuf );
	}

	/* HOST2(SerialA), HOST3(SerialB)の[0111MAX]を変更する */
	if( (nProtocol==PRT_NTLK1) ||	/* NT Link 1:1 */
		(nProtocol==PRT_NTLKN) ||	/* NT Link 1:N */
		(nProtocol==PRT_HLK)   ){	/* 上位リンク  */
		/* 0111のMAX数をセットする */
		if( nProtocol == PRT_HLK ){
			sprintf( pBuf, _T("128") );	/* 上位リンク */
		}else{
			sprintf( pBuf, _T("127") );	/* NT Link */
		}
		/* 0111MAXに値を書き込む */
		sprintf( HostIni[6].szSct, _T("HOST%d"), nType );
		SetIniData( HostIni[6], pBuf );
	}

	return 1;
}

/****************************************************************************/
/**
* SetRetryInfo(通信設定書込み) \n
*   ・タイムアウト時間、リトライ回数、自動復帰を全てのホスト情報に書き込む
* 
* @param	void		*pvPnlHndl		I:部品ハンドル
* @param	FGW_INF		sFgwInf			I:通信設定情報
* @param	char		*pBuf			I:文字列読み出し用バッファ
*
* @return	なし
*
* @see		SetProfieComuInf
*/
void SetRetryInfo(
	void	*pvPnlHndl,
	FGW_INF	sFgwInf,
	char	*pBuf )
{
	short	nHostCnt;
	short	nTimeOut;
	short	nRetryCnt;
	short	nAutoRevert;
	short	i;

	/* パラメータチェック */
	if( (pvPnlHndl==NULL) || (pBuf==NULL) ){
		return;
	}

	/* ﾎｽﾄの数を取得 */
	GetIniData( HostIni[2], pBuf );
	nHostCnt = atoi( pBuf );
	if( nHostCnt < 3 ){ return; }

	/* ﾀｲﾑｱｳﾄ値、ﾘﾄﾗｲ回数、自動復帰の設定を取得 */
	VLA_EvntRead( SMEM_OM_SYS, AD_TIMEOUT, 1, (PSHORT)&nTimeOut );
	VLA_EvntRead( SMEM_OM_SYS, AD_RETRY,   1, (PSHORT)&nRetryCnt );
	VLA_EvntRead( SMEM_OM_SYS, AD_AUTORET, 1, (PSHORT)&nAutoRevert );

	for( i=1 ; i<nHostCnt ; i++ ){
		/* ﾀｲﾑｱｳﾄ値が変わっていたら書き込む */
		if( sFgwInf.nTimeOut != nTimeOut ){
			sprintf( HostIni[3].szSct, _T("HOST%d"), (i+1) );
			sprintf( pBuf, _T("%d"), (long)nTimeOut * 1000 );
			SetIniData( HostIni[3], pBuf );
		}
		/* ﾘﾄﾗｲ回数が変わっていたら書き込む */
		if( sFgwInf.nRetryCnt != nRetryCnt ){
			sprintf( HostIni[4].szSct, _T("HOST%d"), (i+1) );
			sprintf( pBuf, _T("%d"), nRetryCnt );
			SetIniData( HostIni[4], pBuf );
		}
		/* 自動復帰設定が変わっていたら書き込む */
		if( sFgwInf.nAutoRevert != nAutoRevert ){
			sprintf( HostIni[5].szSct, _T("HOST%d"), (i+1) );
			sprintf( pBuf, _T("%d"), nAutoRevert );
			SetIniData( HostIni[5], pBuf );
		}
	}

	return;
}

/****************************************************************************/
/**
* SetEtnClkHostInfo(イーサネット／ＣＬＫホスト設定書込み) \n
*   ・ネットワークアドレス、ノードアドレス、ＰＬＣ機種を該当ホスト情報に書き込む
* @param	HOST		*pHostInfo		I:更新するHOST情報
* @return	なし
* @see		SettingHostInfo_Write
* @note 	2007.04.18 [NSV672] ﾎｽﾄ設定変更対応で実装
* 
* @todo 1.	2007.07.20 [NSV700] セクションの取得方法を変更 \n
*/
void SetEtnClkHostInfo(
	void	*pHostInfo )
{
	char	szBuf[16] ={0};
	HOST	*pHost	= NULL;
	WORD	wPlcType	= 0;		// HOSTTABLE.INI用ｺｰﾄﾞ

	/* パラメータチェック */
	if( (pHostInfo==NULL) ){
		return;
	}
	pHost = (HOST*)pHostInfo;
	// todo 1. セクション番号の取得
	int nSectionNo = GetHostSectionID( *pHost );
	
	// もしセクションの取得に失敗した場合、余計なところに設定を書くとまずいのでリターンする。
	if( nSectionNo == 0 ){
		return;
	}

	/// ネットワークアドレス更新
	sprintf( HostIni[7].szSct, _T("HOST%d"), nSectionNo );
	sprintf( szBuf, _T("%d"), pHost->wNetwork);
	SetIniData( HostIni[7], szBuf );

	/// ノードアドレス更新
	sprintf( HostIni[8].szSct, _T("HOST%d"), nSectionNo );
	sprintf( szBuf, _T("%d"), pHost->wNode);
	SetIniData( HostIni[8], szBuf );

	/// 機種コード更新
/* 
	現在イーサネット及びＣＬＫは、以下の機種のみ対応
	 1 SYSMAC CS/CJシリーズ
	 2 SYSMAC CVシリーズ
	21 Trajexia (モーションコントローラ、OEEローカル商品)  [Sep.28.2006, 高橋]
	31 SYSMAC CJ2シリーズ  [2008.01.30 kajikawa]
	35 SYSMAC NJシリーズ   [2009.10.03 kajikawa]
*/
	switch (pHost->wTarget) {
	case PLC_TYPE_CS1:		// CS/CJ
		wPlcType = 1;
		break;
	case PLC_TYPE_CV:		// CV
		wPlcType = 2;
		break;

//	case PLC_TYPE_TRAJEXIA:		// OMRON Trajexia
//	case PLC_TYPE_CJ2:
//	case PLC_TYPE_NJ:
	default :
		wPlcType = pHost->wTarget;
		break;
	}

	sprintf( HostIni[9].szSct, _T("HOST%d"), nSectionNo );
	sprintf( szBuf, _T("%d"), wPlcType);
	SetIniData( HostIni[9], szBuf );

	return;
}


///////////////////////////////////////////////////////////////////////////////
/**
* GetHostSectionID() \n
* ホスト名からHostTable.iniのセクション番号（[HOSTxx]のxx部分）を返す関数です。 \n
*
* @param	HOST		Host \n
*		I：これから書き込むホストの情報。\n
*
* @return	int セクション番号 \n
*
* @note 2007.07.20	[NSV700] 対象のホストIDに書き込めない。NS-Runtimeから流用しNSJの処理を追加\n
*/
int GetHostSectionID( HOST Host )
{
	char szHost[512]		= {0};
	INI_INF IniInfHostName = HostIni[12];
	HOST hHostData = {0};

	// ホスト総数の取得
	int nHostNum = 0;
	char szHostNum[10] = {0};
	char szHostTablePass[_MAX_PATH] = {0};

	GetIniData( HostIni[10], szHostNum );
	nHostNum = atoi( szHostNum );
	
	// ホスト数を取得し、その数分ループを行いセクションを見つける
	for( int i = HOSTTABLE_SECTION_TOP_NUMBER; i <= nHostNum; i++ ){
		if( GetHostFromHostID( i - 1, &hHostData ) == 1 ){
			char szHostID[10] = {0};
			char szHostNameFromIni[128] = {0};
			sprintf( szHostID, "%d", i );
//==============================================================
// [NSV3 Porting] 10305 : to access Hosttable.ini from the path 
//							"/f0/etc/Hosttable.ini"	
//=============================================================			

			
#ifdef _LINUX
			strcpy(IniInfHostName.szIni, HostIni[12].szIni);
			sprintf( szHost,"HOST%s", szHostID );
#else			

			sprintf( szHost, IniInfHostName.szSct, szHostID );
#endif
			strcpy( IniInfHostName.szSct, szHost );
			
			// ホストID：iのホスト名の取得
			GetIniData( IniInfHostName, szHostNameFromIni );

			// 設定を書き込む先のホスト名
			char szHostNameMulti[128] = {0};
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, Host.szHostName, -1, szHostNameMulti, sizeof( szHostNameMulti ), NULL, NULL);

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
		}else if( GetHostFromHostID( NSJ_HOST_ID, &hHostData ) == 1 ){
			char szHostID[10] = {0};
			char szHostNameFromIni[128] = {0};
			sprintf( szHostID, "%d", i );

			sprintf( szHost, IniInfHostName.szSct, szHostID );
			strcpy( IniInfHostName.szSct, szHost );
			
			// ホストID：iのホスト名の取得
			GetIniData( IniInfHostName, szHostNameFromIni );

			// 設定を書き込む先のホスト名
			char szHostNameMulti[128] = {0};
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, Host.szHostName, -1, szHostNameMulti, sizeof( szHostNameMulti ), NULL, NULL);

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
}

void SetCipIpRouteInfo( void *pHostInfo, short sIpAddress[4])
{
	char	szBuf[SZ_INI_NORMAL] ={0};
	HOST	*pHost	= NULL;

	ChgIP_Num2Str( szBuf, sIpAddress );
	//パラメータチェック 
	if( (pHostInfo==NULL) ){
		return;
	}
	pHost = (HOST*)pHostInfo;
	// todo 1. セクション番号の取得
	int nSectionNo = GetHostSectionID( *pHost );

	// もしセクションの取得に失敗した場合、余計なところに設定を書くとまずいのでリターンする。
	if( nSectionNo == 0 ){
		return;
	}

	/// IPアドレスの更新
	sprintf( HostIni[14].szSct, _T("HOST%d"), nSectionNo );
	SetIniData( HostIni[14], szBuf );

	return;
}

void SetCipIpAddressInfo( int nHostNo, short ipAddress[4] )
{
	if( nHostNo <= 0 ){
		return;
	}

	ConfigData	cfg;
	int		xn;

	for ( xn = 0; xn < cfg.getHostNum(); xn++ ){
		if(nHostNo==(cfg.getHostTable())[xn].hostId){
			/// IPアドレスの取得
			char _strIpAddress[EIP_IPADDRESS_SIZE];
			ChgIP_Num2Str( _strIpAddress, ipAddress );
			strcpy( const_cast<char*>((cfg.getHostTable())[xn].ipAddress), _strIpAddress );
			return;
		}
	}

	return;

}

void GetCipIpRouteInfo( int nHostNo, short ipAddress[4], char routepath[], short &Ip_Route)
{
	if( nHostNo <= 0 ){
		return;
	}
	
	ConfigData	cfg;
	int		xn;

	for ( xn = 0; xn < cfg.getHostNum(); xn++ ){
		if(nHostNo==(cfg.getHostTable())[xn].hostId){
			Ip_Route=(cfg.getHostTable())[xn].cip_commSettingType;
			
			if( Ip_Route == 1){	/// ルートパスの取得
				strcpy( routepath, (cfg.getHostTable())[xn].cip_Path );
			}
			else{	/// IPアドレスの取得
				ChgIP_Str2Num( (cfg.getHostTable())[xn].ipAddress, ipAddress );
			}
		return;
		}
	}

	return;

}

void GetProtocolInfo( int nHostNo, int &protocolNo )
{

	if( nHostNo <= 0 ){
		return;
	}
	
	ConfigData	cfg;
	int		xn;

	for ( xn = 0; xn < cfg.getHostNum(); xn++ ){
		
		if(nHostNo==(cfg.getHostTable())[xn].hostId){
			protocolNo=(cfg.getHostTable())[xn].protocol;
			return;
		}
	}
	
	return;
}
