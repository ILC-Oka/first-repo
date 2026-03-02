/** @file
	@brief プロトコルレイヤ・0104送信要求コマンドクラス・宣言部
*/
#ifndef __CFINS_USERCMD_REQUEST_H__
#define __CFINS_USERCMD_REQUEST_H__ 

#include "nsconst.h"
#include "CFinsRequest.h"

/** @class
	@brief プロトコルレイヤ・0104送信要求コマンドクラス・宣言部
*/
class CFinsUserCmdRequest : public CFinsRequest {
public:
	/// コンストラクタ
	CFinsUserCmdRequest();
	/// コンストラクタ
	CFinsUserCmdRequest(CNSPort *_port);
	virtual bool call();
	/// ホスト情報の設定
	virtual void setHostInfo(PLCConfig& _plc){
		int frameSize = (_plc.getHostNo() >= 0) ? 1 : 0;
		_plc.setFrameSize(frameSize);
		CFinsRequest::setHostInfo(_plc);
	}
	/// アドレス情報のセット
	virtual bool setData(const BYTE* _data, int len, AddressDataType& regData);

	/// デストラクタ
	virtual ~CFinsUserCmdRequest(){};
private:
	/// [NSV800] 20080324 FINSもCPROC経由通信
	bool sendRecv(BYTE *recBuf, size_t recBufSize, int *recSize);
};
#endif //__CFINS_USERCMD_REQUEST_H__
