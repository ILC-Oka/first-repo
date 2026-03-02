/** @file
	@brief  モニタ用Finsデバイスサービス(コマンド削除)クラス・宣言部
*/
#ifndef ___CFINS_CMDDELETE_SERVICR_H___
#define ___CFINS_CMDDELETE_SERVICR_H___

#include "CNSService.h"
#include "RunMemory.h"
#include "CFinsRequestManager.h"
#include "CFinsMessageQueue.h"
#include "CNSRequest.h"

/** @class
	@brief コマンド削除用Finsデバイスサービスクラス
	コマンド削除要求が来た場合に実行されるサービス
*/
class CFinsCmdDeleteService : public CNSService{
public:
	/// コンストラクタ
	CFinsCmdDeleteService(){}
	/// デストラクタ 
	virtual ~CFinsCmdDeleteService(){}
	virtual int exec(char *pcSend, unsigned long bufSize,  unsigned long kind);
private:
};

#endif //___CFINS_CMDDELETE_SERVICR_H___


