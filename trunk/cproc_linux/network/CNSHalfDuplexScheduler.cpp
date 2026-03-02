/** @file
	@brief ネットワークレイヤ・スケジューリング機能(Half)・実装部
*/
#include "CprocCommonInclude.h"
#include "CNSHalfDuplexScheduler.h"
/** 
	@brief コンストラクタ
*/
CNSHalfDuplexScheduler::CNSHalfDuplexScheduler()
{
	setTargetQueueType(ROUTINQUEUE); //デフォルトは通常キュー
}

/** 
	@brief スレッドメイン処理
*/
void  CNSHalfDuplexScheduler::dispatch()
{

	for(;;)
	{
		///メッセージを取得
		if( dequeue() == true ){
			if (isTRASH()){
				clearRequest();
				continue;
			}
			if( canRun() == true ){
				call();
			}
			///@todo 取り出したオブジェクトを再びエンキューする
			spool();
		}
		_SLEEP(1);
	}
	return;
}

