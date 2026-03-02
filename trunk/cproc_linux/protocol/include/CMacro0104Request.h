/** @file
	@brief マクロ用・0101送信要求コマンドクラス・宣言部
*/
#ifndef __CMACRO_0104REQUEST_H__
#define __CMACRO_0104REQUEST_H__ 

#include "nsconst.h"
#include "CFinsRequest.h"

/** @class
	@brief マクロ用・0101送信要求コマンドクラス・宣言部
*/
class CMacro0104Request : public CFinsRequest {
public:
	CMacro0104Request();
	CMacro0104Request(CNSPort *_port);
	/// ホスト情報の設定
	/// _plc [in] 通信ホスト情報
	virtual void setHostInfo(PLCConfig& _plc){
		_plc.setFrameSize(MAX_DATA_NUM); //暫定:送信してみてからエラー通知する仕組みのため
		CFinsRequest::setHostInfo(_plc);
	}
	/// コマンド送受信
	virtual bool call();
	/// コマンドクリア
	virtual void clear();
	/// 優先処理対象アドレスとそれ以外のアドレスのセット
	virtual bool setOptimizedData(CBinBuff* priorInf, CBinBuff* nomalInf, CBinBuff* dwordInf);
	/// アドレス情報のセット
	virtual bool setData(const BYTE* _data, int len, AddressDataType& regData);

	virtual ~CMacro0104Request(){}
private:
};
#endif //__CMACRO_0101REQUEST_H__
