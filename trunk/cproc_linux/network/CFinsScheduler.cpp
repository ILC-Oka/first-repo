/** @file
	@brief ネットワークレイヤ・スケジューリング機能インターフェイス・実装部
*/

#include "CprocCommonInclude.h"

#include "CFinsScheduler.h"
#include "CNSPortManager.h"
#include "RunMemory.h"
#include "CFinsRequestManager.h"
#include "MutexLock.h"

using namespace protocolstate;

/**
	@brief 時間をmsecで取得する
	@param なし
	@lreturn 時間
*/
inline time_t  getTime()
{
	time_t timeT, answer;
	u_int32 msec;
	_os_getime(&timeT, &msec);
	//時刻はmsec単位で格納
	msec &= 0xFFFF;
	answer = (timeT*1000) + msec;
	return answer;
}

/**
	@breif コンストラクタ
	@param なし
*/
CFinsScheduler::CFinsScheduler()
{
	request = NULL;
}

/**
	@breif リクエストのクリア
	@param なし
*/
void CFinsScheduler::clearRequest()
{
	if (!request) return;
	CFinsRequestManager mngr;
	mngr.lockRequest();
	request->clear();
	mngr.unlockRequest();
}

/** 
	@brief 実行待ちリクエストオブジェクトの取り出し
	@return true/false
*/
bool  CFinsScheduler::dequeue()
{
	//優先キュー/通常キューのどちらかのキューからリクエストを取得する
	request = messageQueue.dequeue(targetQueue);
	if( request == NULL ){
		return false;
	}
	return true;
}
/** 
	@brief 実行待ちリクエストオブジェクトのエンキュー
	@return true/false
*/
bool  CFinsScheduler::enqueue()
{
	if( request == NULL ) return false;
	return messageQueue.enqueue(request);
}

/** 
	@brief リクエスト（モニター処理）オブジェクトをプールキューにセットする
	@return true/false
*/
bool  CFinsScheduler::spool()
{
	//常時モニターと通常モニターだけ繰り返す
	if( request->getCmdType() == MONITOR_CMD &&
		request->getComMode() != protocolstate::TRASH)
	{
		///時刻情報の設定
		time_t timeT = getTime();
		if(false == spoolQueue.enqueue(request, timeT)) return false;
		return true;
	} else {
		//投入し終わったので優先キューのコマンド数を減らす。
		if( targetQueue == PRIORQUEUE ){
			RunMemory mem;
			Thread_Unsuspendable lock;
			mem.decresePriorReqCnt();
		}
		clearRequest();
		return true;
	}
	return false;
}

/** 
	@brief メッセージオブジェクトをプールキューから取り出す
	コマンドモードのチェックとリクエスト処理
	@param flag [in] スケジューラ開始/停止フラグ
	@return true/false
*/
bool  CFinsScheduler::spoolCheck(bool& flag)
{
	time_t timeInfo;
	request = spoolQueue.dequeue(&timeInfo);
	if( request == NULL ) return false;

	switch (request->getComMode()){
	case protocolstate::TRASH:
	{
		CFinsRequestManager mngr;
		mngr.lockRequest();
		request->clear();
		mngr.unlockRequest();
		return false;
	}
	case protocolstate::STOP:
		spoolQueue.enqueue(request, timeInfo);
		return true;
	case protocolstate::MONITOR:
		if(!flag){
			{
				RunMemory mem;
				Thread_Unsuspendable lock;
				mem.setGotSign(request->getMonitorID());
			}
			spoolQueue.enqueue(request, timeInfo);
			return true;
		}
	}
	
	//正常の場合モニターキューにエンキューされる
	if (false == passTimeCheck(timeInfo)){
		//再びプールキュー
		spoolQueue.enqueue(request, timeInfo);
	}
	return true;
}

/**
	@brief 取り出したオブジェクトの通信タイミングをチェックする
	@param timeInfo [in] エンキュー時時刻情報
	@return true/false
*/
bool CFinsScheduler::passTimeCheck(time_t timeInfo)
{
	bool ret = false;
	//現在の時刻情報を取得
	time_t nowTime = getTime();
	if (nowTime < timeInfo) {
		//時間差が異常値でもキューにエンキュー
		enqueue();
		ret = true;
	} else if ((nowTime - timeInfo) >= request->getHostInfo().getComCycle()) {
		//現在時間 - エンキュー時時間が通信サイクル時間を越えてればエンキュー
		enqueue();
		ret = true;
	}
	return ret;
}

/**
	@brief 取り出したオブジェクトの通信タイミングをチェックする
	@param flag [in] スケジューラ開始/停止フラグ
*/
void  CFinsScheduler::scheduling(bool& flag)
{
	int cnt = spoolQueue.getObjNum();
	for(int i = 0; i < cnt; i++){
		spoolCheck(flag);
	}
	return;
}
/**
	@brief コマンド送受信実行
	常時モニタのときはキューを排他制御する
	(常時性を維持するため、他のホストに対するモニタが実行されないようにする)
*/
bool  CFinsScheduler::call()
{
	bool result;
	bool bCom = false;
	CNSPortManager portMgr;
	//常時モニタの時はロックする
	if( request->getComMode() == protocolstate::USUAL){

		// APT12-028 通信可能ホストのモニタ値更新速度が遅くなる場合がある件対応
		RunMemory mem;
		if( mem.getMonitorRegistFlag(request->getHostInfo().getHostNo()) 
			&& mem.getHostStatus(request->getHostInfo().getHostNo())){
			return true;
		}

		messageQueue.lock();
		bCom = true;
	}
	if( targetQueue == PRIORQUEUE ){
		portMgr.CatchPort(request->getHostInfo().getHostNo());
	}
	result = request->call(request);
	//ロック解除
	if(bCom == true){
		messageQueue.unLock();
	}

	if( targetQueue == PRIORQUEUE ){
		portMgr.ReleasePort(request->getHostInfo().getHostNo());
	}

	return result;
}

