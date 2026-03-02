/** @file
	@brief OS9タイムアウト処理
*/
#include "CprocCommonInclude.h"

#include "TimeOut.h"

//Linuxに移植するために暫定的に宣言する。（植田）
static void* _glob_data;

/** 
	@brief シグナル受信時に実行される
	@param  signal [in] 受信したシグナルコード
*/

//extern "C" void  sigEvent(signal_code signal)
extern "C" void  sigEvent()
{
	/* just ignore the signal */
	_os_rte();
}

/** 
	@brief タイムアウトセット
	@param   sig [in] 送信するシグナル
	@param   time[in] タイマー時間(tick)(※1sec=1000tick)
	@return  アラームID
*/
alarm_id  timerSet(signal_code sig, int time)
{
	alarm_id alm_id;
	if(_os_intercept(sigEvent,_glob_data) != 0){
		return false;
	}
	if(_os_alarm_set(&alm_id, sig, time) != 0 ){
		return false;
	}
	return alm_id;
}
/** 
	@brief タイムアウト解除
	@param アラームID
	@return true/false
*/
bool  timerCancel(alarm_id alm_id)
{
	if(_os_alarm_delete(alm_id) != 0){
		return false;
	}
	return true;
}
