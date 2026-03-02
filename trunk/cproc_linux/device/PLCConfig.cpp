/** @file
	@brief PLC情報クラス・実装部
*/
#include "CprocCommonInclude.h"

#include "nsconst.h"
#include "PLCConfig.h"

using namespace nsconst;
/**
	@brief コンストラクタ
	@param finsAddr [in] Finsアドレス
	アドレスからホスト番号とポート番号の逆引きを行いホスト情報を作成する
*/
PLCConfig::PLCConfig(FINSADR  finsAdd)
{
	memset(static_cast<void*>(&hostInfo), 0, sizeof(hostInfo));
	if( false == getHostInfo(finsAdd.byNetAddr, finsAdd.byNodeAddr, finsAdd.byUnitAddr, hostInfo)){
		hostInfo.hostId = DEVICE_INIT_ERR;
		hostInfo.protocolType = DEVICE_INIT_ERR;
	}
}

/**
	@brief コンストラクタ
	@param _host [in] ホスト番号
*/
PLCConfig::PLCConfig(int _host)
{
	getHostConfig(_host);
}
/**
	@brief コンストラクタ
	@param hostName [in] ホスト名称
*/
PLCConfig::PLCConfig(char* hostName)
{
	memset(static_cast<void*>(&hostInfo), 0, sizeof(hostInfo));
	if( false == getHostInfo(hostName, hostInfo)){
		hostInfo.hostId = DEVICE_INIT_ERR;
		hostInfo.protocolType = DEVICE_INIT_ERR;
	}
}
/**
	@brief コピーコンストラクタ
	@param 
*/
PLCConfig::PLCConfig(const PLCConfig &ob)
{
	hostInfo = ob.hostInfo;
}

/**
	@brief Finsアドレスの取得
	@param _addr [in] Finsアドレスへの参照
	@retval 0 : 成功
	@retbal 0以外 : 失敗
*/
int PLCConfig::getFinsAddress(FINSADR &_addr)
{
	if(hostInfo.hostId < 0) return DEVICE_INIT_ERR;
	_addr.byNetAddr = hostInfo.netAddr;
	_addr.byNodeAddr = hostInfo.nodeAddr;
	/*2008.5.21*/
//	_addr.byUnitAddr = 0;
	_addr.byUnitAddr = hostInfo.unitAddr;
	return 0;
}

/**
	@brief =演算子オーバーロード
*/
PLCConfig& PLCConfig::operator=(const PLCConfig& ob)
{
	if(this == &ob) return  *this;
	hostInfo = ob.hostInfo;
	return *this;
}

/**
	@brief ホスト情報の取得
	@param hostNo ホスト番号
*/
void PLCConfig::getHostConfig(int hostNo)
{
	if( hostNo == SB_HOST_ID || hostNo == SW_HOST_ID ){
		getConfigData(hostNo, 0);
	} else {
		memset(static_cast<void*>(&hostInfo), 0, sizeof(hostInfo));
		if( false == getHostInfo(hostNo, hostInfo)){
			hostInfo.hostId = DEVICE_INIT_ERR;
			hostInfo.protocolType = DEVICE_INIT_ERR;
		}
	}
}

/**
	@brief コンフィグデータの取得
	@param _host [in] ステーション番号
	@param _port [in] ポート種別
	@todo 既に$SB/$SW用になってしまったので機能縮小できる
*/
void PLCConfig::getConfigData(int _host, int _port)
{
	memset(static_cast<void*>(&hostInfo), 0, sizeof(hostInfo));
	//共通設定を取得する
	//タイムアウト
	hostInfo.timeOut = getTable().getTimoutCycle();
	//リトライ回数
	hostInfo.retryTime = getTable().getRetryTimes();
	//自動復帰
	hostInfo.autoRevMode = (1 ==getTable().getAutoRevert()) ? true:false;
	//通信間隔
	hostInfo.comCycle  = getTable().getMonitorInterval();
	hostInfo.comSleepTime = DEFAULT_COM_SLEEPTIME;

	hostInfo.hostId = _host;
	hostInfo.protocol = _port;
	hostInfo.hostType = 0;
	if( _host >= 0){
		FINSADR address;
		if( getTable().getFinsAddress(_host, (void*)&address) < 0 ){
			hostInfo.hostId = DEVICE_INIT_ERR;
			hostInfo.protocol = DEVICE_INIT_ERR;
		} else {
			hostInfo.netAddr = (BYTE)address.byNetAddr;
			hostInfo.nodeAddr = (BYTE)address.byNodeAddr;
			hostInfo.unitAddr = (BYTE)address.byUnitAddr;
		}
		if(_host == SB_HOST_ID || _host == SW_HOST_ID){
			hostInfo.hostId = _host;
		}
	}
	if(hostInfo.hostId != DEVICE_INIT_ERR && _port >= 0 && _port < MAX_PORT_KIND){
		hostInfo.max_0101 = hostInfo.max_0104 = getTable().getFrameSize(_host);
		hostInfo.max_0102 = hostInfo.max_2301 = 1;
		if( _host == SB_HOST_ID || _host == SW_HOST_ID ){
			hostInfo.max_0101 = hostInfo.max_0104 = 100;
		}else{
			hostInfo.max_0102 = hostInfo.max_2301 = getTable().getFrameSize(_host);
		}
	}else{
		hostInfo.hostId = DEVICE_INIT_ERR;
		hostInfo.protocol = DEVICE_INIT_ERR;
	}
}


