/** @file
	@brief マクロ用・0101送信要求コマンドクラス・宣言部
*/
#ifndef __CMACRO_0101BITREQUEST_H__
#define __CMACRO_0101BITREQUEST_H__ 

#include "NSConst.h"
#include "CFinsRequest.h"

/** @class
	@brief マクロ用・0101送信要求コマンドクラス・宣言部
*/
class CMacro0101BitRequest : public CFinsRequest {
public:
	CMacro0101BitRequest();
	CMacro0101BitRequest(CNSPort *_port);
	/// ホスト情報の設定
	virtual void setHostInfo(PLCConfig& _plc){
		_plc.setFrameSize(_plc.get0101BitFrameSize());
		CFinsRequest::setHostInfo(_plc);
	}
	/// 優先処理対象アドレスとそれ以外のアドレスのセット
	virtual bool setOptimizedData(CBinBuff* priorInf, CBinBuff* nomalInf, CBinBuff* dwordInf);
	/// アドレス情報のセット
	virtual bool setData(const BYTE* _data, int len, AddressDataType& regData);
	/// コマンド送受信の実行
	virtual bool call();
	/// コマンドクリア
	virtual void clear();
	virtual ~CMacro0101BitRequest(){}
private:
};
#endif //__CMACRO_0101BITREQUEST_H__
