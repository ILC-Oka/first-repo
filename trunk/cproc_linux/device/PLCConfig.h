/** @file
	@brief PLC情報クラス・宣言部
*/
#ifndef ___PLC_CONFIG_H___
#define ___PLC_CONFIG_H___

#include "DeviceConfig.h"

/**
定数定義
*/
typedef enum _netAddr{
	PTMEMORY = 0,  ///< PTメモリ指定
	SERIAL_A,      ///< シリアルA
	SERIAL_B,      ///< シリアルB
}netaddr;
const int MIN_ETHERNET_CLK_NO = 3;   ///< イーサネット or CLK

typedef enum _portKind{
	FINS_SERIAL = 0,  ///< シリアルポート
	FINS_OTHER        ///< PTメモリ、Ethernet、CLKポート
};

/** @class
	@brief PLC初期設定クラス
*/
class PLCConfig : public DeviceConfig{
public:
	/// コンストラクタ
	PLCConfig(){}
	PLCConfig(int _host);
	PLCConfig(FINSADR  finsAdd);
	PLCConfig(char* hostName);
	PLCConfig(const PLCConfig &ob);
	/// ホスト登録情報の取得
	void getHostConfig(int hostNo);
	///演算子のオーバーロード
	PLCConfig& operator=(const PLCConfig&);
	/// ポート番号の取得
	virtual int getProtocolType(void) const { return hostInfo.protocolType; }
	/// ホスト番号の取得
	virtual int getHostNo(void) const { return hostInfo.hostId; }
	///リトライ時間取得
	int getTimeOut() const {return hostInfo.timeOut;}
	///リトライ回数の取得
	int getRetryTime() const{return hostInfo.retryTime;}
	///リトライ回数の設定
	void setRetryTime(int _time){hostInfo.retryTime = _time;}
	///自動復帰有り無しの取得
	bool getAutoRevMode() const{return hostInfo.autoRevMode;}
	///自動復帰有り無しの設定
	void setAutoRevMode(bool _mode){hostInfo.autoRevMode = _mode;}
	///通信間隔の取得
	int  getComCycle() const{return hostInfo.comCycle;}
	int  getComSleepTime() const{return hostInfo.comSleepTime;}
	///通信間隔の設定
	void  setComCycle(int parm) {hostInfo.comCycle = parm;}
	///ホスト機種取得
	int  getHostType() const {return hostInfo.hostType;}
	/// 接続形態の取得
	int  getProtocol() const {return hostInfo.protocol;};
	///フレームサイズを取得する
	int getFrameSize() const{ return hostInfo.frameSize; }
	///フレームサイズを設定する
	void setFrameSize(int size){hostInfo.frameSize = size;}
	///0101コマンド用のMAXフレームサイズを取得する
	int get0101FrameSize(){return  hostInfo.max_0101;}
	///0102コマンド用のMAXフレームサイズを取得する
	int get0102FrameSize(){ return  hostInfo.max_0102;}
	///0104コマンド用のMAXフレームサイズを取得する
	int get0104FrameSize(){ return  hostInfo.max_0104;}
	///0111コマンド用のMAXフレームサイズを取得する
	int get0111FrameSize(){return  hostInfo.max_0111;}
	///2301コマンド用のMAXフレームサイズを取得する
	int get2301FrameSize(){ return hostInfo.max_2301;}

	/*[NSV821C] 2009.07.31 Modbusビット読出し対応 kajikawa*/
	///0101Modbusビット読出しコマンド用のMAXフレームサイズを取得する
	int get0101BitFrameSize(){ return hostInfo.bitmax_0101;}

	/// Finsアドレスの取得
	int getFinsAddress(FINSADR &);
	/// ホストデータのセット
	void setHostData(const hostRegInfo inf){ hostInfo = inf; }

// 2006.01.18	[NSV660]マルチベンダ(Siemens)対応
	BYTE getNetAddr(){ return hostInfo.netAddr; }
	BYTE getNodeAddr(){ return hostInfo.nodeAddr; }
	BYTE getUnitAddr() { return hostInfo.unitAddr; }

	/// 2007.07.11 CIP通信パス対応
	/// CIPホストへの通信パスの取得
	char* getCIP_Path(){return hostInfo.cip_Path; }
	/// CIPホストの通信パスサイズ（単位byte）の取得
	size_t getCIP_PathSize(){return strlen(hostInfo.cip_Path); }
	/// CIPホストへの通信パスの設定
	void setCIP_Path( char* path){ strcpy( hostInfo.cip_Path, path ); }
	/// CIPホストへのメッセージタイプの設定/取得
	int  getCIPMessageType(){return hostInfo.cip_messageType;}
	void setCIPMessageType(int typ){ hostInfo.cip_messageType = typ;}
	///CIPコマンド用のMAXフレームサイズの設定/取得
	int  getCIPFrameSize(){return hostInfo.max_cip;}
	void setCIPFrameSize(int siz){hostInfo.max_cip = siz;}

	bool getnoRetryTime() const{return hostInfo.noRetryTime;}

#ifdef NB_V1//暫定 ：6.6のツールチェイン対応 戻り値があるのにreturnしていない
	void setnoRetryTime(bool falg) {hostInfo.noRetryTime=falg;}
#else
	bool setnoRetryTime(bool falg) {hostInfo.noRetryTime=falg;}
#endif	

	
	/// デストラクタ
	virtual ~PLCConfig(){}
private:
	/// コンフィグからデータを取得する
	void getConfigData(int _host, int _port);
	hostRegInfo  hostInfo;  ///< ホスト情報
};

#endif //___PLC_CONFIG_H___
