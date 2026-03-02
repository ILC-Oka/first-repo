/** @file
	@brief プロトコルレイヤ・CCipFinsCapsuleService CIP-FINSカプセル送受信要求 クラス・宣言部
*/
#ifndef __CCIP_CIPFINSCAPSULE_REQUEST_H__
#define __CCIP_CIPFINSCAPSULE_REQUEST_H__ 

//#include "NSConst.h"
#include "CCIPRequest.h"
#include "ccipcommon.h"

//using namespace configdata;

/** @class
	@brief プロトコルレイヤ・CCipFinsCapsuleService CIP-FINSカプセル送受信要求 レスポンスクラス・宣言部
*/
class CCipFinsCapsuleResponse : public CCIPResponse {
public:
	CCipFinsCapsuleResponse(AddressDataType &_type, int proc, int cmd, CBinBuff *_chnlData, CBinBuff *_cmdData) : CCIPResponse(proc, cmd){}
	virtual bool set(short _host, unsigned char *buf, int size, int _cmdType, int hostType,unsigned char* finsAddr = 0);
	virtual ~CCipFinsCapsuleResponse(){}

private:
	bool setData(BYTE* buf, int len);
};



/** @class
	@brief プロトコルレイヤ・CCipFinsCapsuleService CIP-FINSカプセル送受信要求 コマンドクラス・宣言部
*/
class CCipFinsCapsuleRequest : public CCIPRequest {
public:
	/// コンストラクタ
	CCipFinsCapsuleRequest();
	CCipFinsCapsuleRequest(CNSPort* _port);

	/// ホスト情報の設定
	virtual void setHostInfo(PLCConfig& _plc){
		_plc.setFrameSize(_plc.getCIPFrameSize());
		CCIPRequest::setHostInfo(_plc);
	}

	/// 要求情報のデータ削除
	virtual void clear();

	/// 送信コマンドの生成
	virtual bool setData(const BYTE* _data, int len, AddressDataType& regData);

	/// 要求処理エントリ
	virtual bool call();

	/// デストラクタ
	virtual ~CCipFinsCapsuleRequest(){}

private:
	BYTE*		pFinsCmd;
	size_t		nFinsCmdLen;
};


#endif //__CCIP_CIPUSERCMD_REQUEST_H__
