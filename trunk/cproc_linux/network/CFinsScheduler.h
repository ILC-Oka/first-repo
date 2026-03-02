/** @file
	@brief ネットワークレイヤ・スケジューリング機能・宣言部
*/
#ifndef  __CFINS_SCHEDULER_H__
#define  __CFINS_SCHEDULER_H__

#include "CNSScheduler.h"
#include "CFinsMessageQueue.h"
#include "CFinsSpoolQueue.h"
#include "CNSRequest.h"
#include "mes_common.h"

using namespace CprocMessage;

/** @class
	@brief ネットワークレイヤ・スケジューリング機能クラス・宣言部
*/
class CFinsScheduler:public CNSScheduler{
public:
	/// コンストラクタ
	CFinsScheduler();
	/// デストラクタ
	virtual ~CFinsScheduler(){}
	/// スケジューリング処理実行
	virtual  void dispatch()=0;
protected:
	/// コマンド送受信可/不可チェック
	bool  canRun(){
		if (request){
			return request->canRun();
		} else {
			return false;
		}
	}
	bool  isTRASH(){
		if (request){
			return request->getComMode() == protocolstate::TRASH;
		} else {
			return false;
		}
	}
	void  clearRequest();
	bool  call();
	bool  dequeue();
	bool  enqueue();
	bool  spoolCheck(bool& flag);
	bool  spool();
	bool passTimeCheck(time_t timeInfo);
	void scheduling(bool& flag);
	void setTargetQueueType(int type){targetQueue = type; };
private:
	CNSRequest* request;  ///< コマンド送受信を実行するリクエストオブジェクトへのポインタ
	CFinsMessageQueue messageQueue;  ///< リクエストオブジェクト実行待ちキュー
	CFinsSpoolQueue spoolQueue;  ///< モニター処理済みリクエストオブジェクト退避キュー
	int targetQueue;  ///< 優先キューor通常キュー識別子
};

#endif   //__CFINS_SCHEDULER_H__
