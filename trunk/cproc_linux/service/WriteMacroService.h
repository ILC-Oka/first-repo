/** @file
	@brief  書き込み用Finsデバイスサービスクラス・宣言部
*/
#ifndef ___WRITE_MACRO_SERVICE_H___
#define ___WRITE_MACRO_SERVICE_H___

#include "CFinsWriteService.h"
#include "CFinsMessageQueue.h"

/** @class
	@brief 書き込み用Finsデバイスサービスクラス
	書き込み要求が来た場合に実行されるサービス
*/
class WriteMacroService : public CFinsWriteService{
private:
	virtual bool sendError(int code, short host);
	virtual bool setAdvanceData();
public:
	/// コンストラクタ
	WriteMacroService(){}
	/// デストラクタ
	virtual ~WriteMacroService(){}
};

#endif //___WRITE_MACRO_SERVICE_H___

