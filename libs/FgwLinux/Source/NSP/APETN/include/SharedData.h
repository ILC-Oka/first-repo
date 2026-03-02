/**
	@class SharedData.h
	@brief 各種設定値
*/
#ifndef __SHAREDDATA_H__
#define __SHAREDDATA_H__

#include "CommonDef.h"
#include "myfins.h"
#include "mytcp.h"
#include "MutexLock.h"
#include "Setting.h"
#include "finsgw.h"

/**
	@class SharedData
	@brief 設定値格納クラス(singleton pattern)
*/
class SharedData{
public  :
	~SharedData(){ finalize(); }

	// _ownInfo is TCP setting from .ini file or NULL 
	static SharedData* getInstance();

	void finalize();

	const char* getUnitName() const {return unitName;}
	uchar getUnitId() const { return unitId;}
	uint getHostCount() const {return hostCount;}
	const FINSADDR &getFinsAddr() const {return finsAddr;}
	HNET get_hFins() const { return	hFins; }

	const TCPHostInfo&	getHostInfo(int hostNo);
	ushort getPortNo( int hostNo ){ return getHostInfo(hostNo).portNo; }
	uint   getIpAddr( int hostNo ){ return getHostInfo(hostNo).ipAddr; }
	ushort getKeepAliveTime( int hostNo ){ return getHostInfo(hostNo).keepAliveTime; }
	ushort getSendBufferSize( int hostNo ){ return getHostInfo(hostNo).sendBufSize; }
	ushort getRecvBufferSize( int hostNo ){ return getHostInfo(hostNo).recvBufSize; }
	bool   isValidHost(int hostNo){ return getIndexHostNo(hostNo) >= 0; }
	int    getProtocol(int hostNo);
	int    getTimeoutMSec(int hostNo);
	uint   getConnWaitTime() { return tcpConnectionWaitTime; }
	
	// TCPHostInfo iterator function()
	void        		initIterator(){ nowIdx = 0; }
	bool				hasNext(){ return ((uint)nowIdx) < hostCount; }
	const TCPHostInfo&	next(){ return tcpHostInfo[nowIdx++]; }

	bool	isValid(){ return bIsValid; }	//test
private :
	SharedData(){ initialize(); }
	SharedData(SharedData& rhs);
	SharedData& operator=(const SharedData& rhs);
	bool loadOwnInfo( const char *_unitName);
	int loadHostsCount(int byNetAddr);
	bool loadHostsInfo(int byNetAddr);
	bool loadFinsHostInfo(FinsHostInfo *hostInfo, HostSetting *setting, int byNetAddr);
	bool loadTcpHostInfo(TCPHostInfo *hostInfo, HostSetting *setting);
	int getIndexHostNo(int hostNo);
	bool initFins();
#if defined(UNIT_TEST_MODE)
	public :
#endif
	bool initialize();
	
private :
	bool	bIsValid;					///クラス設定状態　true..正常、false..不正

	uint	hostCount;					///< 接続先デバイス数
	char	unitName[MaxUnitNameLen];	///<ユニット名//FgwApt.ini[APETN]SubProfile  何かおかしい？？
	uchar	unitId;  					///<ユニットID//FgwApt.ini[UnitID]APETN
	FINSADDR	finsAddr;   			///<自分のFinsアドレス
	HNET	hFins;
	uint	tcpSendBufSize;				///TCP送信用バッファサイズ
	uint	tcpRecvBufSize;				///TCP受信用バッファサイズ
	int     tcpConnectionWaitTime;       ///コネクションのリトライ間隔
	
	int nowIdx;  						///for iterator

	TCPHostInfo     *tcpHostInfo;		/// TCP用ホスト情報
	FinsHostInfo	*finsHostInfo;		/// Fins用ホスト情報
};

extern	SharedData*		SD;

#endif // __SHAREDDATA_H_
