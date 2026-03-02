/** 
	@file SharedData.cpp
	@brief
 *
 *  Created on: 2010/05/18
 *      Author: aimnext
 */
#include <stdio.h>
#include <netdb.h>
#include <arpa/inet.h>
#include "ApEtn.h"
#include "myprofile.h"
#include "Setting.h"
#include "SharedData.h"

/**
 @brief  シングルトンクラスのインスタンス取得関数
 @param 	なし
 @return 	SharedData&
 */
SharedData* SharedData::getInstance()
{
	static SharedData	obj;		 //instance
	return &obj;
}

/**
 @brief  初期化処理
 		各iniファイルを読み込み、本クラスのデータに登録する
 @param 	なし
 @return 	なし
 */
bool SharedData::initialize()
{
	// set common information
	if ( !loadOwnInfo(ComuUnitName) ) {
		return false;
	}

	// HostTable.iniに登録されたModbus/TCPホスト数を数える(領域確保用)
	hostCount = loadHostsCount( finsAddr.byNetAddr );

	// get hosts information memory
	finsHostInfo = (FinsHostInfo *) new uchar[ hostCount * sizeof(FinsHostInfo) ];
	if( finsHostInfo == NULL ){
		return false;
	}

	tcpHostInfo = (TCPHostInfo *) new uchar[ hostCount * sizeof(TCPHostInfo) ];
	if(tcpHostInfo == NULL){
		return false;
	}

	// set hosts information
	if (!loadHostsInfo( finsAddr.byNetAddr ) ) {
		return false;
	}

	// set hosts information
	if (!initFins() ) {
		return false;
	}

	return true;
}

/**
 @brief  終了処理
 @param 	なし
 @return 	なし
 */
void SharedData::finalize()
{
	if (finsHostInfo){
		delete [] finsHostInfo;
		finsHostInfo = NULL;
	}

	if (tcpHostInfo){
		delete [] tcpHostInfo;
		tcpHostInfo = NULL;
	}
}

/**
 @brief  共通情報の取得
 @param const char *_unitName	[i]	：通信ユニット名
 @return bool	処理結果	true..成功、false..失敗
 */
bool SharedData::loadOwnInfo( const char *_unitName )
{
	char rootProfile[MaxFileNameLen];
	char subProfile[MaxFileNameLen];
	int  intBuf;
	Setting setting;	 

	strcpy(rootProfile, ComuProfileFile);

	// set setting file = FgwApt.ini
	setting.setSettingFile(rootProfile);
	setting.getVal( _unitName, SubProfileEntry, subProfile, MaxValueLen);
	
	// get unit Id
	if( ! setting.getVal( UnitIdSection, _unitName, &intBuf ) ){
		intBuf = 40;
		ERROR_PRINT("use fafault:%d as unitID\n",intBuf);
	}
	unitId = static_cast< uchar > ( intBuf );
	
	// get Net Address
	if( ! setting.getMapKey( NetAddrTableSection, NetAddrTableEntry, &intBuf, static_cast<int>(unitId)) ){
		intBuf = 118;
		ERROR_PRINT("use fafault:%d as NetAddr\n",intBuf);
	}
	finsAddr.byNetAddr = static_cast<uchar>(intBuf);

	/// set setting file = ApEtn.ini
	setting.setSettingFile(subProfile);

	// get Node Address
	if( ! setting.getVal( FinsSection, NodeIDEntry, &intBuf ) ){
		intBuf = 1;
		ERROR_PRINT("use fafault:%d as NodeAddr\n",intBuf);
	}
	finsAddr.byNodeAddr = static_cast<uchar>(intBuf);
	finsAddr.byUnitAddr = 0;

	// get TCP Buffer Size
	if( ! setting.getVal( TCPSection, TCPSendBufferSizeEntry, &intBuf ) ){
		intBuf = 1024;
		ERROR_PRINT("use fafault:%d as TCP Send BufSz\n",intBuf);
	}
	tcpSendBufSize = static_cast<uint>(intBuf);

	if( ! setting.getVal( TCPSection, TCPRecvBufferSizeEntry, &intBuf ) ){
		intBuf = 1536;
		ERROR_PRINT("use fafault:%d as TCP Recv BufSz\n",intBuf);
	}
	tcpRecvBufSize = static_cast<uint>(intBuf);

	// get TCP Connextion Wait Time (if failed.)
	if(!setting.getVal(TCPSection, TcpConnWaitTimeEntry, &intBuf)){
		intBuf = 20;
		ERROR_PRINT("use fafault:%d as TCP Recv BufSz\n",intBuf);
	}
	tcpConnectionWaitTime = static_cast<uint>(intBuf);
	
	// set unitName
	strcpy(unitName , _unitName);
	return true;
}

/**
 @brief  対象ホスト数の取得
 @param int	byNetAddr		[i]		：検索対象ネットワークアドレス
 @return int	対象ホスト数
 */
int SharedData::loadHostsCount(int byNetAddr)
{
	HostSetting setting;
	setting.setSettingFile( ProfileFile ); 
	setting.setScanParam( NetAddrEntry , static_cast<int> ( byNetAddr ) );  
	int  intBuf;
	int i=0;
	while( setting.scanNext() ){
		// get Protocol
		if( ! setting.getCurrentHostInfo( ProtocolTypeEntry, &intBuf ) ){
			return false;
		}

		if ( intBuf == 35 ){
			///modbusTCP のホストのみ登録
			i++;
		}
	}
	return i;
}

/**
 @brief  ホスト設定情報の取得
 @param int	byNetAddr		[i]		：検索対象ネットワークアドレス
 @return bool	処理結果	true..成功、false..失敗
 */
bool SharedData::loadHostsInfo(int byNetAddr)
{
	HostSetting setting;

	setting.setSettingFile( ProfileFile ); 
	setting.setScanParam( NetAddrEntry , static_cast<int> ( byNetAddr ) );  

	int  intBuf;
	int i=0;
	while( setting.scanNext() ){
		// get Protocol
		if( ! setting.getCurrentHostInfo( ProtocolTypeEntry, &intBuf ) ){
			return false;
		}

		if ( intBuf == 35 ){
			///modbusTCP のホストのみ登録
			if ( !loadFinsHostInfo(&finsHostInfo[i], &setting, byNetAddr) ) {
				return false;
			}
			if ( !loadTcpHostInfo(&tcpHostInfo[i], &setting) ) {
				return false;
			}

			i++;
		}
	}

	return true;
}

/**
 @brief  ホスト毎のFINS設定情報の取得
 @param iFinsHostInfo *hostInfo	[o]	：取得情報格納エリア
		HostSetting *setting	[i]	：iniファイル読み込みクラス
		int byNetAddr			[i]	：ネットワークアドレス
 @return bool	処理結果	true..成功、false..失敗
 */
bool SharedData::loadFinsHostInfo(FinsHostInfo *hostInfo, HostSetting *setting, int byNetAddr)
{
	int  intBuf;

	// get Protocol
	if( ! setting->getCurrentHostInfo( ProtocolTypeEntry, &intBuf ) ){
		return false;
	}
	hostInfo->protocol = static_cast < uchar > ( intBuf );

	// get Net Addr
	hostInfo->finsAddr.byNetAddr = byNetAddr;

	 // get Node Addr
	if( ! setting->getCurrentHostInfo( NodeAddrEntry, &intBuf ) ){
		return false;
	}
	hostInfo->finsAddr.byNodeAddr = static_cast < uchar > ( intBuf );
	hostInfo->finsAddr.byUnitAddr = 0;

	// get TimeOut
	if( ! setting->getCurrentHostInfo( TimeOutEntry, &intBuf ) ){
		return false;
	}
	hostInfo->timeoutMSec = intBuf;

	return true;
}

/**
 @brief  ホスト毎のTCP設定情報の取得
 @param iFinsHostInfo *hostInfo	[o]	：取得情報格納エリア
		HostSetting *setting	[i]	：iniファイル読み込みクラス
 @return bool	処理結果	true..成功、false..失敗
 */
bool SharedData::loadTcpHostInfo(TCPHostInfo *hostInfo, HostSetting *setting)
{
	 // get Node Addr
	int  hostNoBuf;
	if(!setting->getCurrentHostInfo(NodeAddrEntry , &hostNoBuf)){
		return false;
	}
	// get IP Addr
	char ipAddrBuf[32];
	if(!setting->getCurrentHostInfo(IpAddrEntry, ipAddrBuf)){
		return false;
	}
	// get TCP Port Number
	int portBuf;
	if(!setting->getCurrentHostInfo(TCPPortEntry, &portBuf)){
		return false;
	}
	// get TCP Keep-Alive Time
	int keepAlive;
	if(!setting->getCurrentHostInfo(TCPKeepAliveEntry, &keepAlive)){
		return false;
	}
	
	///hostInfoは定数と変数を分ける
	hostInfo->hostNo		= static_cast < uchar > ( hostNoBuf );
	hostInfo->ipAddr		= inet_addr(ipAddrBuf);
	hostInfo->portNo		= static_cast < ushort > ( portBuf );
	hostInfo->keepAliveTime	= static_cast < ushort > ( keepAlive );

	int bufSize;
	hostInfo->sendBufSize = setting->getCurrentHostInfo(TCPSendBufferSizeEntry, &bufSize)
		? bufSize : tcpSendBufSize;

	hostInfo->recvBufSize = setting->getCurrentHostInfo(TCPSendBufferSizeEntry, &bufSize)
		? bufSize : tcpRecvBufSize;

	return true;
}


/**
 @brief  プロトコル情報の取得
 @param int	nodeNo			[i]	：対象ノード番号
 @return int	プロトコル番号
 */
int SharedData::getProtocol(int nodeNo)
{
	uint i;
	for ( i=0 ; i < hostCount ; i++){
		if ( finsHostInfo[i].finsAddr.byNodeAddr == nodeNo ) {
			return finsHostInfo[i].protocol;
		}
	}
	ERROR_PRINT("error %s %d\n",__FILE__,__LINE__);
	return APETN_FATAL_ERROR;
}

/**
 @brief  タイムアウト情報（msec）の取得
 @param int	nodeNo			[i]	：対象ホスト番号
 @return int	タイムアウト時間
 */
int SharedData::getTimeoutMSec(int nodeNo)
{
	uint i;
	for (i=0 ; i < hostCount ; i++){
		if ( finsHostInfo[i].finsAddr.byNodeAddr == nodeNo ) {
			return finsHostInfo[i].timeoutMSec;
		}
	}
	ERROR_PRINT("error %s %d\n",__FILE__,__LINE__);
	return APETN_FATAL_ERROR;
}

/**
 @brief  ホストＴＣＰ情報の取得
 @param int	hostNo			[i]	：対象ホスト番号
 @return int	ＴＣＰ情報
 */
const TCPHostInfo &SharedData::getHostInfo(int hostNo)
{
	int i = getIndexHostNo(hostNo);
	if( i >= 0 )  
		return *(tcpHostInfo + i);
	else{
		static const TCPHostInfo invalidHostInfo =
		{
			-1,	//int     hostNo;       // -1 if not initialized yet  Hosttable.ini[HOST(%d)]NodeAddr
			0,	//uint    ipAddr;       // const inet_Addr()後の[Host's ip Address]  Hosttable.ini[HOST(%d)]IpAddress
			0,	//ushort  portNo;       // const Host port No  Hosttable.ini[HOST(%d)]TcpPortNumber
			0,	//ushort  keepAliveTime;// keepAlive timeout second.Hosttable.ini[HOST(%d)]TCPKeepAliveTime 
			0,	//ushort  sendBufSize;  ///
			0,	//ushort  recvBufSize;  ///
		};

		return invalidHostInfo;
	}
}


/**
 @brief  対象ホスト番号のデータインデックス取得
 @param int	hostNo			[i]	：対象ホスト番号
 @return int	0以上..インデックス、負数..取得失敗
 */
int SharedData::getIndexHostNo(int hostNo)
{
	uint i;
	for( i=0 ; i < hostCount ; i++){
		if( tcpHostInfo[i].hostNo == hostNo )
			break;			
	}

	if( i < hostCount )
		return i;

	ERROR_PRINT("error %s %d\n",__FILE__,__LINE__);
	return APETN_FATAL_ERROR;
}

/**
	@brief Finsリソースの初期化
*/
bool SharedData::initFins()
{
	uint	id = getUnitId();
	LPCSTR	nm = (LPCSTR)getUnitName();
	DBGTRACE("FinsUnitID:%d Name:%s\n", id, nm );
	hFins = Fins_new( id, nm );
	
	if( hFins == 0 ) {
		ERROR_PRINT( "Error: Failed to get fins connection \n");
		ERROR_PRINT( "fins unit id : %d , fins unit name : %s \n", id, nm);
		return false;
	}

	// set as NSP ?
	int err = Fins_changeNetworkProvider(hFins, static_cast<int>(  finsAddr.byNodeAddr ), PduMaxLen); 
	if( err != 0 ) {
		Fins_delete( hFins );
		ERROR_PRINT("Error: Fins_changeNetworkProvider failed \n");
		return false;
	}

	return true;
}

