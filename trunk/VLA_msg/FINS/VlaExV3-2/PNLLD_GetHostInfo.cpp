//==================================================================================
/** @file	PNLLD_GetHostInfo.cpp			(2008.01.21 M.Sato PNLLD.cppより分割)

	@brief	ホスト情報に関連した処理関数群
*/

// FinsGatewayインクルード
// Date: 2018-08-22 ver 2.01 [NSV3 Porting]: Agiliad

#define	 _OPT_PROTOS
#include "VlaCommonInclude.h"
#include "PNLLD_.h"
#include "Mlkcom.h"
#undef IPSSChgEndianAdr

#ifdef DMALLOC
#include "dmalloc.h"
#endif

using namespace CprocMessage;

/****************************************************************************/
/*	外部参照定義関数														*/
/****************************************************************************/
/****************************************************************************/
/*	ローカル変数定義														*/
/****************************************************************************/
/****************************************************************************/
/*	定数定義																*/
/****************************************************************************/
/****************************************************************************/
/*	外部参照定義変数														*/
/****************************************************************************/
extern PPANEL_RUN_GLOBAL pprgData;	///< 2006.09.20 アプリケーション共通外部変数
extern WORD  g_wTotalHostNum;
extern HOST *pHostDataGlobal;
extern HOST_RUN *pHostDataRunGlobal;
extern short nOmronHost;			/* NSV6:OMRON.HST有無ﾌﾗｸﾞ (1=有り、0=無し)*/

/****************************************************************************/
/*	private(Static)関数														*/
/****************************************************************************/
///////////////////////////////////////////////////////////////////////////
/**
* GetEndianInfoFromHostTableIni関数の説明\n
* Hosttable.iniからエンディアン情報を取得し、グローバルHOST情報構造体にセットする。
*
* @param	INI_INF*	IniData \n
*					I:Iniファイル情報構造体 \n
* @param	 HOST*		HostData \n
*					O:ホスト情報構造体 \n
*
* @return	short 0：正常
*
* @note		2008.1.21 Modbus RTU対応 新規作成 \n
* 
*/
// [NSV800] FB/16: 起動時ホストテーブル検索時間短縮(セクション文字列を引数に追加)
static short GetEndianInfoFromHostTableIni( INI_INF* IniData, HOST_RUN* HostData, char* szSection )
{
	char szBufMbCharEnd[256]	= {0};
	char szBufDwordEnd[256]		= {0};

	// ダブルワードのエンディアン情報取得
	GetPrivateProfileString( szSection, IniData[13].szKey, IniData[13].szDef,
							szBufDwordEnd, sizeof( szBufDwordEnd ), IniData[13].szIni );
	RemoveExtraR(szBufDwordEnd);		//[NSV3 Porting]: to remove extra '\r' from buffer
	int i = 0;
	for( i = 0; i < sizeof( DwordEndTable )/sizeof( INI_DATA_TABLE ); i++  ){
		if( strcmp( szBufDwordEnd, DwordEndTable[i].szIniData ) == 0 ){
			HostData->wDwordEndian = DwordEndTable[i].nData;
			break;
		}
	}
	if( i >= sizeof( DwordEndTable )/sizeof( INI_DATA_TABLE ) ){
		HostData->wDwordEndian = 0;
	}
	// マルチバイト文字列のエンディアン情報取得
	GetPrivateProfileString( szSection, IniData[14].szKey, IniData[14].szDef,
							szBufMbCharEnd, sizeof( szBufMbCharEnd ), IniData[14].szIni );
	RemoveExtraR(szBufMbCharEnd);		//[NSV3 Porting]: to remove extra '\r' from buffer
	
	for( i = 0; i < sizeof( MbCharEndTable )/sizeof( INI_DATA_TABLE ); i++  ){
		if( strcmp( szBufMbCharEnd, MbCharEndTable[i].szIniData ) == 0 ){
			HostData->wEndian = MbCharEndTable[i].nData;
			break;
		}
	}
	if( i >= sizeof( MbCharEndTable )/sizeof( INI_DATA_TABLE ) ){
		HostData->wEndian = 0;
	}
	
	return 0;
}
///////////////////////////////////////////////////////////////////////////
/**
* Hosttable.iniから読み出し最大パケット数情報を取得し、
* グローバルHOST情報構造体にセットする。
*
* @param	INI_INF*	IniData \n
*					I:Iniファイル情報構造体 \n
* @param	 HOST*		HostData \n
*					O:ホスト情報構造体 \n
*
* @return	short 0：正常
*
* @note		2008.1.21 Modbus RTU対応 新規作成 \n
*/
// [NSV800] FB/16: 起動時ホストテーブル検索時間短縮(セクション文字列を引数に追加)
#ifdef NB_V1 //暫定 ：6.6のツールチェイン対応 戻り値があるのにreturnしていない
static void GetFins0101CmdNum( INI_INF* IniData, HOST_RUN* HostData, char* szSection )
#else
static short GetFins0101CmdNum( INI_INF* IniData, HOST_RUN* HostData, char* szSection )
#endif
{
	char szBufCmdNum[256]	= {0};

	// 0101MAX情報取得
	GetPrivateProfileString( szSection, IniData[15].szKey, IniData[15].szDef,
							szBufCmdNum, sizeof( szBufCmdNum ), IniData[15].szIni );
	RemoveExtraR(szBufCmdNum);		//[NSV3 Porting]: to remove extra '\r' from buffer
	
	int nCmdNum = atoi( szBufCmdNum );
	if( nCmdNum == 0 ){
		nCmdNum = MAX_COMM_PACKET_NUM;
	}
	
	HostData->Max0101CmdNum = nCmdNum;
}

///////////////////////////////////////////////////////////////////////////
/**
 Hosttable.iniから読み出したIPアドレスをグローバルHOST情報構造体にセットする。

 @param	INI_INF*	IniData \n
					I:Iniファイル情報構造体 \n
 @param	 HOST*		HostData \n
					O:ホスト情報構造体 \n

 @return	short 0：正常

 @note		2010.09.30 [NSV850] NEXトラブルシュータ対応
*/
#ifdef NB_V1 //暫定 ：6.6のツールチェイン対応 戻り値があるのにreturnしていない
static void GetIPaddress( INI_INF* IniData, HOST_RUN* HostData, char* szSection )
#else
static short GetIPaddress( INI_INF* IniData, HOST_RUN* HostData, char* szSection )
#endif
{
	char szBufCmdNum[256]	= {0};

	// IPアドレス情報取得
#ifndef _LINUX
	GetPrivateProfileString( szSection, IniData[16].szKey, IniData[16].szDef,
							szBufCmdNum, sizeof( szBufCmdNum ), IniData[16].szIni );
#else
	GetPrivateProfileString( szSection, "IpAddress", "0.0.0.0",		//NSV3 porting: to have IpAddress : CIPCore
								szBufCmdNum, sizeof( szBufCmdNum ), IniData[0].szIni );
	RemoveExtraR(szBufCmdNum);		//[NSV3 Porting]: to remove extra '\r' from buffer
#endif

	strncpy( HostData->IPAddress, szBufCmdNum, ( sizeof( HostData->IPAddress ) - 1 ) / sizeof( char ) );
}

// [NSV800] FB/16: 起動時ホストテーブル検索時間短縮
// セクションの取得
static void getHostSectionString(char* szSection, HOST_RUN* HostData)
{
	HOST Host = {0};
	memcpy( ( void* )&Host, HostData, sizeof( HOST ) );
	int nSectionNo = IPSSGetHostSectionID( &Host );
	sprintf( szSection, HostIni_Def[13].szSct, nSectionNo );
}

///////////////////////////////////////////////////////////////////////////
/**
* GetHostTableData関数の説明\n
* omron.hstから取得したホスト情報よりHosttable.iniから設定情報を取得し、
* HOST情報構造体にセットする関数です。
*
* @param	WORD	wHostNum \n
*					I:ホスト総数 \n
* @param	 HOST*		HostData \n
*					O:ホスト情報構造体 \n
*
* @return	none
*
* @note		2008.1.21 Modbus RTU対応 新規作成 \n
* @todo 1.	2010.09.30 [NSV850] NEXトラブルシュータ対応
*/
static void GetHostTableData( WORD wHostNum )
{
	// HostTable.iniのデータテーブルを取得
	int nIniDataNum = sizeof( HostIni_Def )/sizeof( INI_INF );
	INI_INF* HostTableIni = ( INI_INF* )calloc( nIniDataNum, sizeof( INI_INF ) );
	if( !HostTableIni ){ return; }
	memcpy( HostTableIni, HostIni_Def, nIniDataNum * sizeof( INI_INF ) );
		
	for( int i = 0; i < wHostNum; i++ ){
		// [NSV800] FB/16: 起動時ホストテーブル検索時間短縮
		char szSection[256] = {0};
		getHostSectionString( szSection, &pHostDataRunGlobal[i] );

		// Modbus機器(32,33)以上の機種番号
		// ホストごとにエンディアン情報を取得する
		if( ISMODBUS( pHostDataRunGlobal[i].wTarget ) ){
			GetEndianInfoFromHostTableIni( HostTableIni, &pHostDataRunGlobal[i], szSection );
		}else if( IS_CPU_BIG_END( pHostDataRunGlobal[i].wTarget ) ){
			// SiemensPLCはビッグエンディアン
			pHostDataRunGlobal[i].wDwordEndian = DWORD_END_INDEX_HL;
		}else{
			pHostDataRunGlobal[i].wDwordEndian = 0;
			pHostDataRunGlobal[i].wEndian = 0;
		}

		// 0101MAXの値を取得
		GetFins0101CmdNum( HostTableIni, &pHostDataRunGlobal[i], szSection );

		// todo 1. IPアドレスを取得
		GetIPaddress( HostTableIni, &pHostDataRunGlobal[i], szSection );
	}
	
	IPSS_MEM_FREE( HostTableIni );
}

///////////////////////////////////////////////////////////////////////////
/**
* グローバルに保持しているHOST情報をグローバルのHOST_RUN情報にコピーする
*
* @param	none
*			
* @return	none
*
* @note		2008.1.24 Modbus RTU対応 新規作成 \n
*/
static void CopyHostDataToRun( void )
{
	if( !pHostDataGlobal || !pHostDataRunGlobal ){
		return;
	}
	
	// HOST構造体からHOST_RUN構造体にコピー
	for( int i = 0; i < g_wTotalHostNum; i++ ){
		pHostDataRunGlobal[i].wHostID = pHostDataGlobal[i].wHostID;
		// [NSV3 Porting]: 9425
//		_tcscpy( pHostDataRunGlobal[i].szHostName, pHostDataGlobal[i].szHostName );
		wcscpy( pHostDataRunGlobal[i].szHostName, pHostDataGlobal[i].szHostName );
		pHostDataRunGlobal[i].wNetwork = pHostDataGlobal[i].wNetwork;
		pHostDataRunGlobal[i].wNode = pHostDataGlobal[i].wNode;
		pHostDataRunGlobal[i].wTarget = pHostDataGlobal[i].wTarget;
		pHostDataRunGlobal[i].hNextHost = pHostDataGlobal[i].hNextHost;
	}

}

/****************************************************************************/
/*	public関数																*/
/****************************************************************************/

/// ホストの総数を返す関数
WORD PNLLDGetHostTotalNum()
{
	return g_wTotalHostNum;
}

///////////////////////////////////////////////////////////////////////////
/**
* GetHostAllData関数の説明\n
* ホスト登録情報からデータ取得 \n
* ホスト登録情報（OMRON.HST）から登録データをメモリー領域へ展開する\n
* PLCのエンディアン情報のみHostTable.iniから情報を取得する。\n
*
* @param	void*	pHandle \n
*					I:部品ハンドル \n
*
* @return	BOOL TRUE：正常／FALSE：エラー
*
* @see		TermCom()
* @note	
* 
* @todo 1.	2008.01.21 [NSV800]HostTable.iniからエンディアンを取得する。
*								RUN専用のHOST情報構造体を確保する
*/
BOOL GetHostAllData( void* pHandle )
{
	size_t		ret = 0;
	FILE		*fp = NULL;
	HOST_FILE_HEADER hfHeader = {0};
	CHAR szSubProjectPath[64] = {0};
	int	i;
	
#ifdef SH_4
	char	*phData_dmy = NULL;
	HOST 	*pHost		= NULL;
#endif /* SH_4 */
	
	sprintf( szSubProjectPath,"%s",FromPathCheck(HOST_PROJ_FNAME, 0) );
	fp = fopen( szSubProjectPath, "rb" );
	
	if( fp == NULL ){		/* V650:NSJ対応→omron.hstが無い場合はﾃﾞﾌｫﾙﾄﾌｧｲﾙを開いてみる */
		fp = fopen( HOST_NSJ_DEFNAME, "rb" );
	}
	
	if( fp != NULL ){
		ret = fread( &hfHeader,sizeof(HOST_FILE_HEADER),1,fp );
		if (ret != 1) {			/* 00/10/13 異常確認追加 */
			IPSS_FILE_CLOSE(fp);
			return FALSE;
		}
		
#ifdef CPU_BIGEND
		IPSSChgEndian32( (long *)&hfHeader.dwFileID );
#endif /* CPU_BIGEND */
		
		if(  hfHeader.dwFileID != HOST_FILE_ID ){
			IPSS_FILE_CLOSE(fp);
			return FALSE;
		}
		
#ifdef CPU_BIGEND
		IPSSChgEndian16( (short *)&hfHeader.wFileVersion );
#endif /* CPU_BIGEND */
		
		if( hfHeader.wFileVersion != HOST_FILE_VERSION ){
			IPSS_FILE_CLOSE(fp);
			return FALSE;
		}
		
#ifdef CPU_BIGEND
		IPSSChgEndian16( (short *)&hfHeader.wTotalHost );
#endif /* CPU_BIGEND */						//[NSV3 Porting]: to resolve segmentation fault
#ifdef SH_4
		
		phData_dmy = (char *)calloc(1,SZ_HOST_INFO);
		if (phData_dmy == NULL) {			/* 00/10/13 異常確認追加 */
			IPSS_FILE_CLOSE(fp);
			return FALSE;
		}
#endif /* SH_4 */
		g_wTotalHostNum = hfHeader.wTotalHost;
		
		if(g_wTotalHostNum==0) {						/* 00/10/16 登録数０でも正常 */
			
#ifdef SH_4
			IPSS_MEM_FREE(phData_dmy);
#endif /* SH_4 */
			
			IPSS_FILE_CLOSE(fp);
			return TRUE;
		}
		/*XXXYYY*/
		pHostDataGlobal = ( HOST * )calloc( g_wTotalHostNum, sizeof( HOST ) );
		// todo 1. 
		pHostDataRunGlobal = ( HOST_RUN * )calloc( g_wTotalHostNum, sizeof( HOST_RUN ) );
		
		if ( pHostDataGlobal == NULL || !pHostDataRunGlobal ){			/* 00/10/13 異常確認追加 */
#ifdef SH_4
			IPSS_MEM_FREE( phData_dmy );
#endif /* SH_4 */
			IPSS_FILE_CLOSE(fp);
			return FALSE;
		}
		pHost = pHostDataGlobal;
		TRACE0(("GetHostAllData Total Host %d(%p)\n",
			g_wTotalHostNum, pHostDataGlobal));
		
		for( i = 0; i < hfHeader.wTotalHost; i++ ){
#ifdef SH_4
			ret = fread( phData_dmy, SZ_HOST_INFO,1,fp );
			if (ret != 1) {			/* 00/10/13 異常確認追加 */
#ifdef SH_4
				IPSS_MEM_FREE(phData_dmy);
#endif /* SH_4 */
				IPSS_FILE_CLOSE(fp);
				return FALSE;
			}
			cpy_HOST_TABLE( (void *)pHost, (void *)phData_dmy );
#ifdef CPU_BIGEND
			chg_HOST_TABLE( (void *)pHost );
#endif /* CPU_BIGEND */
			
			pHost++;
			
#else /* SH_4 */
			ret = fread( pHostDataGlobal, sizeof(HOST)*g_wTotalHostNum,1,fp );
			if (ret != 1) {			/* 00/10/13 異常確認追加 */
#ifdef SH_4
				IPSS_MEM_FREE(phData_dmy);
#endif /* SH_4 */
				IPSS_FILE_CLOSE(fp);
				return FALSE;
			}
			break;
#endif /* SH_4 */
		}
#ifdef SH_4
		IPSS_MEM_FREE(phData_dmy);
#endif /* SH_4 */
		IPSS_FILE_CLOSE(fp);
	}else{
		/* NSV6:OMRON.HSTが無い場合はﾌﾟﾛｼﾞｪｸﾄが無いことを示すために[0]をｾｯﾄ */
		nOmronHost = 0;
		return FALSE;
	}

	
	// todo 1. RUN用ホスト情報取得
	CopyHostDataToRun();
	// todo 1. Hosttable.iniからのホスト情報取得
	GetHostTableData( g_wTotalHostNum );
	
	return TRUE;
}


/**
* 通信専用用ホスト登録情報メモリの開放を行う関数です。\n
* @param none
* @return BOOL TRUE:正常終了
* @see TermCom()
* @note 2003.10.23 NSV6:ラン終了処理対応により、再デバッグ実施\n
*/
BOOL ReleaseHostAllData( void )
{
	IPSS_MEM_FREE( pHostDataGlobal );
	IPSS_MEM_FREE( pHostDataRunGlobal );
	
	return TRUE;
}


/*--------------------------------------------------------------------------
//
//  機能     : ホスト登録情報検索１（メモリーから検索）
//  
//  機能説明 : 指定されたホストＩＤでホスト登録情報を検索する
//  
//  返り値   : TRUE：見つかった／FALSE：見つからなかった
//
//  備考     : GetHostAllData()関数によりメモリー上に展開された情報から検索
//
----------------------------------------------------------------------------*/
BOOL GetHostName( 	void *pHandle,			// (i)部品ハンドル
						WORD wHostID,			/* ホストID						*/
						HOST *hData )			/* ホスト情報構造体のﾎﾟｲﾝﾀ		*/
{
	int i;
	int nCM=0;
	WORD	wInfo;
	
	if ( !hData ) {
		return FALSE;
	}
	
	/* メモリリンク対応 ↓ */
	/* メモリリンク対応のため、ﾎｽﾄID=0時は割り付けホスト名称をセットする */
	if(wHostID == 0 ) {
		memset( hData, 0x00, sizeof(HOST) );
		PPANEL_USER_DLL ppudData = (PPANEL_USER_DLL)pHandle;
		if( ppudData ) { return (FALSE);}
		PPANEL_RUN_GLOBAL pprgGlobal;
		pprgGlobal = ppudData->getprgGlobal();
		if(!pprgGlobal) {return (FALSE);}
		/// 割り付けﾎｽﾄ名称を取得する
		if( pprgGlobal && pprgGlobal->getdeviceinfo(nCM) != NULL ){
			pprgGlobal->getdeviceinfo(nCM)( pHandle, TRUE, 0, &wInfo ); 
			/*				:wInfo = ３３３３２２２２１１１１ｘ１１１     ｘは予約		*/
			/*				:        ↑      ↑      ~~~~~~~~  ↑↑↑					*/
			/*				:        ｜      ｜      入力形式  ｜｜0:BITﾃﾞﾊﾞｲｽ  1:不可	*/
			/*				:        ｜      デバイス型        ｜└0:WORDﾃﾞﾊﾞｲｽ 1:不可	*/
			/*				:        ベンダ                    └－0:RW 1:ReadOnly		*/
			/*				: 		0000:OMRON-PLC										*/
			/*				: 		0001:MITSUBISHI-PLC									*/
			/*				: 		0010:MEMLINK_A 										*/
			/*				: 		0011:MEMLINK_B 										*/
			if( (wInfo&0xf000 & 0x2000) ) {
				/* ｼﾘｱﾙAに接続されている */
				// 2007.07.12 リソースデータモジュール化 0を渡してデフォルトのインスタンスを取得
				LoadString( 0, STR_SERIALA_NO, hData->szHostName, MAX_HOST_NAME+2);
			} else if ( (wInfo&0xf000 & 0x3000) ) {
				/* ｼﾘｱﾙBに接続されている */
				// 2007.07.12 リソースデータモジュール化 0を渡してデフォルトのインスタンスを取得
				LoadString( 0, STR_SERIALB_NO, hData->szHostName, MAX_HOST_NAME+2);
			}
		}
		/* 見つからないとしておく(PTメモリとして返すため) */
		return FALSE;
		
	}
	/* メモリリンク対応 ↑ */
	
	/* 00/11/06 ホスト情報クリアー */
	memset( hData, 0x00, sizeof(HOST) );
	hData->wHostID 	= ERR_STN;
	hData->wNetwork = ERR_NET_ADDR;
	hData->wNode    = ERR_NODE_ADDR;
	hData->wTarget  = ERR_UNIT_ADDR;
	
	if( g_wTotalHostNum == 0 ) {
		return FALSE;
	}
	for( i = 0; i < g_wTotalHostNum; i++ ){
		if( pHostDataGlobal[i].wHostID==wHostID ){
			memcpy( hData,&pHostDataGlobal[i],sizeof(HOST) );
			break;
		}
	}
	if( i == g_wTotalHostNum ) {
		return FALSE;
	}
	return TRUE;
}

/**
* 指定のホストIDが存在するかをチェックする \n
* @param	void*	pHandle \n
*						I : ハンドル \n
* @param	WORD	wHostID \n
*						I : ホスト番号 \n
* @return	BOOL \n
*					TRUE  : 有り \n
*					FALSE : 無し \n
*
*/
BOOL PNLCheckHostID( void* pHandle, WORD wHostID )
{
	HOST hData;
	
	if( !pHandle ){ return FALSE; }
	///内部ﾒﾓﾘの場合TRUEを返す
	if( wHostID == 0 ){ return TRUE; }
	return GetHostName( pHandle, wHostID, &hData );
}

/**
* 指定のホスト番号が存在するかをチェックする \n
* @param	void*	pHandle \n
*						I : ハンドル \n
* @param	WORD	wHostNo \n
*						I : ホスト番号 \n
* @return	WORD \n
*					0 >		: ホストID \n
*					0		: 内部メモリ \n
*					0xFFFF	: ホスト無し \n
* @note 1. 2005.10.06 新規作成
*
*/
WORD PNLCheckHostNo( void* pHandle, WORD wHostNo )
{
	BOOL bExist		= FALSE;
	WORD wHostID	= 0xFFFF;	
	int i;
	
	if( !pHandle ){ return wHostID; }
	
	///内部ﾒﾓﾘの場合｢0｣を返す
	if( wHostNo == 0 ){ return 0; }
	
	if( pHostDataGlobal && wHostNo != 0 ){
		HOST *p= pHostDataGlobal;
		for( i = 1;i <= g_wTotalHostNum; i++ ){
			if( i == wHostNo && p ){
				wHostID = p->wHostID;
				break;
			}
			p++;
		}
	}
	
	return wHostID;
}


/**
* ネットワークアドレス／ノードアドレスよりホストIDを取得する関数である。 \n
* @param	short sSNA \n
*			I:ネットワークアドレス \n
* @param	short sSA1 \n
*			I:ノードアドレス \n
* @param	short sSA2 \n
*			I:号機番号 \n
* @return	BOOL \n
*			TRUE :正常終了 \n
*			FALSE:異常終了 \n
* @see		getSbSwConfigV6() \n
* @note	2006.03.01	[NSV660]マルチベンダ(Siemens)対応 \n
* @note	2007.06.02	[NSV700]マルチベンダ(横河FA-M3)対応 \n
*/
short NetAddr2HostID(short sSNA,	/* PLCﾈｯﾄﾜｰｸｱﾄﾞﾚｽ 	*/
					 short sSA1,	/* PLCﾉｰﾄﾞ番号 		*/
					 short sSA2)	/* PLC号機番号 		*/
{
	ASSERT((sSNA>=0)&&(sSNA<256));
	ASSERT((sSA1>=0)&&(sSA1<256));
	ASSERT((sSA2>=0)&&(sSA2<256));
	
	int	i;
	if( sSNA == 0 && sSA1 == 0 ) {
		/* PTﾒﾓﾘｰの場合、局番０で返す */
		return 0;
	}
	
	/* 登録数０？ */
	if( g_wTotalHostNum == 0 ) {
		return 0;
	}
	/* 登録情報から検索 */
	for( i = 0; i < g_wTotalHostNum; i++ ) {
		if (ISFA_M3(pHostDataGlobal[i].wTarget)) {	// FA-M3
			if ((pHostDataGlobal[i].wNetwork == sSNA) &&
				(((pHostDataGlobal[i].wNode & 0xFF00) >> 8) == sSA1) &&
				((pHostDataGlobal[i].wNode & 0x00FF) == sSA2)) {
				return ( pHostDataGlobal[i].wHostID );
			}
		}
		else {
			if( pHostDataGlobal[i].wNetwork == sSNA &&
				pHostDataGlobal[i].wNode    == sSA1 ) {
				/*			pHostDataGlobal[i].wTarget  == sSA2 ) {*/
				return ( pHostDataGlobal[i].wHostID );
			}
		}
	}
	/* 見つからない？ */
	if( i == g_wTotalHostNum ) {
		return 0;
	}
#ifdef NB_V1 //暫定 ：6.6のツールチェイン対応 戻り値があるのにreturnしていない
	return 0;//ここに来ることはない
#endif
}

/**
* ホストIDよりホスト情報を取得する関数である。 \n
* @param	WORD wHostID \n
*			I:ホストID \n
* @param	HOST *hData \n
*			O:ホスト情報構造体へのポインタ \n
* @return	BOOL \n
*			TRUE :正常終了 \n
*			FALSE:異常終了 \n
* @see		getSbSwConfigV6() \n
* @note	2006.03.01	[NSV660]マルチベンダ(Siemens)対応 \n
*/
BOOL GetHostFromHostID( WORD wHostID,			/* ホストID						*/
					   HOST *hData )			/* ホスト情報構造体のﾎﾟｲﾝﾀ		*/
{
	int i;
	int nCM=0;
	
	if ( !hData ) {
		return FALSE;
	}
	
	memset( hData, 0x00, sizeof(HOST) );
	hData->wHostID 	= ERR_STN;
	hData->wNetwork = ERR_NET_ADDR;
	hData->wNode    = ERR_NODE_ADDR;
	hData->wTarget  = ERR_UNIT_ADDR;
	
	if( g_wTotalHostNum == 0 ) {
		return FALSE;
	}
	for( i = 0; i < g_wTotalHostNum; i++ ){
		if( pHostDataGlobal[i].wHostID==wHostID ){
			memcpy( hData,&pHostDataGlobal[i],sizeof(HOST) );
			break;
		}
	}
	if( i == g_wTotalHostNum ) {
		return FALSE;
	}
	return TRUE;
}

/**
* ホストIDよりRUN用のホスト情報を取得する関数である。 \n
* 
* @param	WORD wHostID \n
*			I:ホストID \n
* @param	HOST *hData \n
*			O:ホスト情報構造体へのポインタ \n
*
* @return	BOOL \n
*			TRUE :正常終了 \n
*			FALSE:異常終了 \n
* @see		 \n
* @note		2008.01.24 [NSV800] Modbus RTU対応
*/
BOOL PNLLDGetHostRunData( WORD wHostID, HOST_RUN *hData )
{
	int i	 = 0;
	int nCM	 = 0;

	if ( !hData ) {
		return FALSE;
	}

	/* メモリリンク対応のため、ﾎｽﾄID=0時は割り付けホスト名称をセットする */
	if(wHostID == 0 ) {
		memset( hData, 0x00, sizeof(HOST) );
		/// 割り付けﾎｽﾄ名称を取得する
		i = GetMemLinkConnection();
		if( i == 0 ) {
			/* ｼﾘｱﾙAに接続されている */
			LoadString( 0, STR_SERIALA_NO, hData->szHostName, MAX_HOST_NAME+2);
		} else if ( i==1 ) {
			/* ｼﾘｱﾙBに接続されている */
			LoadString( 0, STR_SERIALB_NO, hData->szHostName, MAX_HOST_NAME + 2 );
		}
		/* 見つからないとしておく(PTメモリとして返すため) */
		return FALSE;

	}


	memset( ( void* )hData, 0, sizeof( HOST_RUN ) );
	
	hData->wHostID 	= ERR_STN;
	hData->wNetwork = ERR_NET_ADDR;
	hData->wNode    = ERR_NODE_ADDR;
	hData->wTarget  = ERR_UNIT_ADDR;

	if( g_wTotalHostNum == 0 ) {
		return FALSE;
	}
	
	// 対象のホストIDのホストを検索する
	for( i = 0; i < g_wTotalHostNum; i++ ){
			if( pHostDataRunGlobal[i].wHostID == wHostID ){
				memcpy( hData, &pHostDataRunGlobal[i], sizeof( HOST_RUN ) );
				break;
			}
	}
	if( i >= g_wTotalHostNum ) {
		return FALSE;
	}
	
	return TRUE;
}

/**
* 全てのホストをなめてNEXホストの登録があるかどうかを確認します \n
* 
* @param	なし \n
*
* @return	BOOL \n
*			TRUE :NEXホスト有り \n
*			FALSE:NEXホスト無し \n
* @see		 \n
* @note
*/
BOOL PNLLDCheckNexHost()
{
	BOOL	returnValue=FALSE;
	// 対象のホストIDのホストを検索する
	for( int i = 0; i < g_wTotalHostNum; i++ ){
		if( PLC_TYPE_NJ == pHostDataRunGlobal[i].wTarget ){
			returnValue=TRUE;
			break;
		}
	}
	return returnValue;
}

/**
* 引数で指定されたIDのホストがNEXホストかどうかを確認します。 \n
* 
* @param	WORD	ホストID \n
*
* @return	BOOL \n
*			TRUE :NEXホスト \n
*			FALSE:NEXホストでない \n
* @see		 \n
* @note
*/
BOOL PNLLDIsNexHost( WORD wHostID )
{
	BOOL	returnValue=FALSE;
	// 対象のホストIDのホストを検索する
	for( int i = 0; i < g_wTotalHostNum; i++ ){
		if( pHostDataRunGlobal[i].wHostID == wHostID ){
			if(PLC_TYPE_NJ == pHostDataRunGlobal[i].wTarget){
				returnValue=TRUE;
			}
			break;
		}
	}
	return returnValue;
}

/**
* pHostDataRunGlobalのindexからRUN用のホスト情報を取得する関数である。 \n
* 
* @param	WORD wHostIndex \n
*			I:ホスト情報のindex \n
* @param	HOST *hData \n
*			O:ホスト情報構造体へのポインタ \n
*
* @return	BOOL \n
*			TRUE :正常終了 \n
*			FALSE:異常終了 \n
* @see		 \n
* @note
*/
BOOL PNLLDGetHostRunDataByIndex( WORD wHostIndex, HOST_RUN *hData )
{
	BOOL	returnValue=FALSE;
	if((wHostIndex<g_wTotalHostNum) && (NULL != hData))
	{
		memcpy( hData, &pHostDataRunGlobal[wHostIndex], sizeof( HOST_RUN ) );
		returnValue=TRUE;
	}
	//elseの場合は何もせずFALSEを返す。
	return returnValue;
}
