/** @file
	@brief  通信設定取得クラス・宣言部
	設定値そのものはV6より前のバージョンでのみ使用
*/
#ifndef ___SETCONFIG_SERVICE_H___
#define ___SETCONFIG_SERVICE_H___

#include "CNSService.h"
#include "SbConfig.h"
#include "SwConfig.h"
#include "ConfigData.h"
#include "mes_common.h"

#include "Thread.h"

/** @class
	@brief  通信設定取得クラス
	@param  psSend  [in] 受信バッファ
	通信設定を取得＆セットする。
*/
class SetConfigService : public CNSService{
public:
	SetConfigService(){}
	virtual int exec(char* pcSend, unsigned long bufSize, unsigned long service)
	{
		MSG_HOST_INFO *valueP = (MSG_HOST_INFO *)pcSend;
		/// comConfig.makeHostTable()が呼ばれる前に処理する必要あり
		comConfig.setMemoryLinkInfo(valueP->memLnkKind);
		int ret;
		if(0 > valueP->hostCount){
			/// NSV600以降の画面データの場合(SETCONFIGパラメータのホスト数を-1に設定している)
			CIP_DEBUG_PRINT("make HostTable#reqHost<=0\n" );
			ret = comConfig.makeHostTable();
		} else {
			/// NSV600以前の画面データの場合
			comConfig.setTimoutCycle(valueP->timeout);
			comConfig.setRetryTimes(valueP->retry);
			comConfig.setMonitorInterval(valueP->interval);
			comConfig.setAutoRevert(valueP->autoRevert);
			/// [NSV8] 20080507 CB/138 : ホストテーブルを再生成する前に消去する
			CIP_DEBUG_PRINT("Clear HostTable\n" );
			comConfig.clearHostTable();
			CIP_DEBUG_PRINT("Rebuild HostTable from Omron.hst#reqHost=%d\n", valueP->hostCount );
			ret = comConfig.makeHostTableV5(valueP->hostCount,valueP->hosts);
		}
		short userHostCnt = comConfig.getUseHostCount();
		CIP_DEBUG_PRINT("SetConfigService::exec#threadStart#userHostCnt=%d\n", userHostCnt );
		monThread.threadStart( userHostCnt );
		return ret;
	}
	virtual ~SetConfigService(){}
private:
	ConfigData   comConfig;
	CreateThread    monThread;
};

#endif //___SETCONFIG_SERVICE_H___
