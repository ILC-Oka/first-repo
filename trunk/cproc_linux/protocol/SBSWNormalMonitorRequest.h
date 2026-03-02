/** @file
	@brief プロトコルレイヤ・$SBデータ取得用クラス・宣言部
*/

#ifndef  __SBSW_NORMAL_MONITOR_REQUEST_H__
#define  __SBSW_NORMAL_MONITOR_REQUEST_H__

#include "CFinsRequest.h"
#include "SBSWDataGet.h"
#include "nsconst.h"
using namespace configdata;

/** @class
	@プロトコルレイヤ・コマンド実行クラスのインターフェイス・宣言部
*/
class SBSWNormalMonitorRequest :public CFinsRequest{
public:
	SBSWNormalMonitorRequest():CFinsRequest(4){}
	virtual ~SBSWNormalMonitorRequest(){}
	/// ホスト情報の設定
	virtual void setHostInfo(PLCConfig& _plc){
		_plc.setFrameSize(DEFAULT_COMMAND_LEN);
		CFinsRequest::setHostInfo(_plc);
	}
	virtual bool call();
	virtual bool canRun(){
		if( getCmdCount() > 0 ) return true;
		return false;
	}
	/// 優先処理対象アドレスとそれ以外のアドレスのセット	
	virtual bool setOptimizedData(CBinBuff* priorInf, CBinBuff* nomalInf, CBinBuff* dwordInf);

private:
};
#endif //__SBSW_NORMAL_MONITOR_REQUEST_H__
