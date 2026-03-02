/** @file
	@brief モニタ制御用フラグ管理クラス・宣言部
*/
#ifndef  __MONITOR_CONTROL_H__
#define  __MONITOR_CONTROL_H__

#include "CNSService.h"
#include "CFinsRequestManager.h"
/** @class
	@brief モニタ制御用フラグ管理クラス
*/
class MonitorFlg {
public:
	MonitorFlg(){}
	~MonitorFlg(){}
	void  set(bool _setFlg);
	bool  get();
private:
	static  bool noticeFlg;
};

/** @class
	@brief モニタフラグチェッククラス
	$SB/$SWスレッドの動作制御で使用
*/
class MonitorControl{
public:
	MonitorControl(){}
	~MonitorControl(){}
	bool  isAct(){
		return monFlg.get();
	}
private:
	MonitorFlg     monFlg;
};


/** @class
	@brief モニタ停止用フラグ設定クラス
*/
class StartMonitor : public CNSService {
public:
	StartMonitor(){}
	virtual ~StartMonitor(){}
	virtual int exec(char *pcSend, unsigned long bufSize, unsigned long service);
private:
	MonitorFlg     monitorAct;
};

/** @class
	@brief モニタ停止用フラグ設定クラス
*/
class StopMonitor : public CNSService{
public:
	StopMonitor(){}
	virtual ~StopMonitor(){}
	virtual int exec(char *pcSend, unsigned long bufSize, unsigned long service);
private:
	MonitorFlg     monitorAct;
};

#endif //__MONITOR_CONTROL_H__
