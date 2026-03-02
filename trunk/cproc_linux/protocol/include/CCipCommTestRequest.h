/** @file
	@brief プロトコルレイヤ・CommTestService CIP通信テスト送受信要求クラス・宣言部
*/
#ifndef __CCIP_CIPCOMMTEST_REQUEST_H__
#define __CCIP_CIPCOMMTEST_REQUEST_H__ 

#include "nsconst.h"
#include "CCIPRequest.h"
#include "CCIPPort.h"
#include "UserCmdMemory.h"

using namespace configdata;



/** @class
	@brief プロトコルレイヤ・CommTestService CIP通信テスト送受信要求 レスポンスクラス・宣言部
*/
class CCipCommTestResponse : public CNSResponseSetter {
public:
	CCipCommTestResponse(){}
	virtual bool set(short _host, unsigned char *buf, int size, int _cmdType, int hostType,unsigned char* finsAddr = 0);
	virtual ~CCipCommTestResponse(){}
	void setRecvMessageID( DWORD _id ){ recv_messageID = _id; };

private:
	DWORD	recv_messageID;
};



/** @class
	@brief プロトコルレイヤ・CommTestService CIP通信テスト送受信要求 コマンドクラス・宣言部
*/
class CCipCommTestRequest : public CNSRequest {
public:
	/// コンストラクタ
	CCipCommTestRequest(){}

	/// 純仮想関数の関数定義(未使用分)
	virtual void setCmdType(int _type){}
	virtual bool call(CNSRequest* _req){return false;}
	virtual bool canRun(){return true;}
	virtual bool setData(const BYTE* _data, int len, AddressDataType& regData){return false;}
	virtual bool setOptimizedData(CBinBuff* priorInf, CBinBuff* nomalInf, CBinBuff* dwordInf){return false;}
	virtual bool setCmdOrderChangeRequest(int hostId, BYTE* chnlData){return true;}
	virtual bool setWriteResponseData(BYTE buf[], const short data[], int dataNum){return true;}
	virtual bool setWriteResponseBit(BYTE buf[], const short data[], int dataNum){return true;}

	/// クラス変数初期化
	virtual void clear();

	/// ホスト情報の取得
	void setPLCConfig( char*pcSend, unsigned long bufSize );

	/// クラス変数初期化
	void makeCmd( char*pcSend, unsigned long bufSize );

	/// リクエスト内容の実行
	virtual bool call();

	/// デストラクタ
	virtual ~CCipCommTestRequest(){}

private:
	/// レスポンス返却
//	bool setResponse(const BYTE* resp, int respLen);

private:
	CCIPPort	commTestPort;
	PLCConfig	testPLCConfig;
	BYTE*		cmndPtr;
	size_t		sendLen;
};

#endif //__CCIP_CIPCOMMTEST_REQUEST_H__
