/** @file
	@brief  書き込み用Finsデバイスサービスクラス・宣言部
*/
#ifndef ___CFINS_WRITE_SERVICE_H___
#define ___CFINS_WRITE_SERVICE_H___

#include "CFinsService.h"
#include "CFinsMessageQueue.h"

/** @class
	@brief 書き込み用Finsデバイスサービスクラス
	書き込み要求が来た場合に実行されるサービス
*/
class CFinsWriteService : public CFinsService{
public:
	/// コンストラクタ
	CFinsWriteService(){}
	/// デストラクタ
	virtual ~CFinsWriteService(){}
	virtual int exec(char *pcSend, unsigned long bufSize, unsigned long kind);
private:
	CFinsMessageQueue q;  ///< ネットワークレイヤへの送信キュー
	virtual BYTE* decode(BYTE* _host,DecodeInf& inf);
	virtual BYTE* setDecodeData(DecodeInf& inf, int dataCount, BYTE* _data, CNSRequestBuf* request, bool& errorFlag);
	virtual bool setAdvanceData();
	virtual bool sendError(int code, short host);
	virtual bool sendError(int code, short host, BYTE* _finsAddr );
};

#endif //___CFINS_WRITE_SERVICE_H___


