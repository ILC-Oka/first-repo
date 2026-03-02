/** @file
	@brief  通信テスト実行クラス・宣言部
*/
#ifndef ___COMM_TEST_SERVICE_H___
#define ___COMM_TEST_SERVICE_H___

#include "CFinsService.h"
#include "CCipCommTestRequest.h"

#include <nsbs.h>
#include "mes_common.h"
using namespace CprocMessage;

/** @class
	@brief 通信テスト実行クラス
*/
class CommTestService : public CNSService{
public:
	/// コンストラクタ
	CommTestService(){}

	/// 通信テストサービス実行
	virtual int exec(char *pcSend, unsigned long bufSize, unsigned long serviceKind);

	/// デストラクタ
	virtual ~CommTestService(){}

private:
	void pseudoNetworkLayer(char* pcSend, unsigned long bufSize);

private:
	CCipCommTestRequest*	request;
};

#endif //___COMM_TEST_SERVICE_H___
