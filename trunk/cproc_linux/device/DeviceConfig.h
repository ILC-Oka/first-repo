/** @file
	@brief デバイス初期設定クラス（インターフェイス）・宣言部
*/
#ifndef ___DEVICE_CONFIG_H___
#define ___DEVICE_CONFIG_H___

#include "ConfigData.h"

/**
定数定義
*/
const int DEVICE_INIT_ERR = -1;  ///< デバイス初期化エラー


/** @class
	@brief デバイス初期設定クラス
*/
class DeviceConfig {
public:
	/// コンストラクタ
	DeviceConfig(){}
	/// ホスト番号の取得
	virtual int getHostNo(void) const = 0;
	//ホストデータ取得部分
	bool getHostInfo(char* hostName, hostRegInfo &info){
		return table.getHostInfo(hostName, info);
	}
	bool getHostInfo(BYTE netAddr, BYTE nodeAddr, BYTE unitAddr, hostRegInfo &info){
		return table.getHostInfo(netAddr, nodeAddr, unitAddr, info);
	}
	bool getHostInfo(short hostNo, hostRegInfo &info){
		return table.getHostInfo(hostNo,info);
	}
	/// デストラクタ
	~DeviceConfig(){}
protected:
	/// ConfigDataオブジェクトへの参照を取得する
	const ConfigData& getTable() const { return table; }
private:
	static ConfigData table;  ///< コンフィグデータ共有メモリエリア
};

#endif //___DEVICE_CONFIG_H___


