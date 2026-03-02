/** @file
	@brief モニタ制御用フラグ管理クラス
*/
#include "CprocCommonInclude.h"
#include "MonitorControl.h"
#include "MutexLock.h"
#include "nsconst.h"
#include "RunMemory.h"
#include "CSpoolQueueManager.h"


// 2006.03.08	[NSV623A]NT互換開発
//SBSWデータセット用
#include "SbConfig.h"
#include "SwConfig.h"
#include "SeConfig.h"
#include "SBSWDataMemory.h"
//============================================
// [NSV3 Porting] SWAPLONG macro
//===========================================
#define	SWAPLONG(a)		(((a&0xff000000)>>24)|((a & 0xff0000)>>8)|((a & 0xff00)<<8)|((a&0xff)<<24))


static  pthread_mutex_t  ctrlFlg = PTHREAD_MUTEX_INITIALIZER;
bool MonitorFlg::noticeFlg = true;

/**
	@brief モニタ制御用フラグセット
*/
void  MonitorFlg::set(bool _setFlg)
{
	MutexLock   mutex(&ctrlFlg);
	noticeFlg = _setFlg;
}

/**
	@brief モニタ制御用フラグ取得
*/
bool  MonitorFlg::get()
{
	MutexLock   mutex(&ctrlFlg);
	return noticeFlg;
}

/**
	@brief モニタ開始
	@brief pcSend [in] 開始する処理の指定子
	@brief bufSize [in] メッセージバッファのサイズ(未使用)
	@brief service [in] (未使用)

	@todo1.	2006.09.16	[NSV670]NT互換開発
	@todo 2.	2011.02.12	[NSV850]NEXトラブルシュータ再起動後にPLCの値を反映する

*/
int StartMonitor::exec(char *pcSend, unsigned long bufSize, unsigned long service)
{
	int flag;
	memcpy(&flag, pcSend, sizeof(int));
//========================================================================================
//NSV3 Porting: Planio 497: Communication error was random by proper exiting nvs and swap the cmd buffer(Kind 4 & 5)
//========================================================================================
#ifdef _LINUX
	flag=SWAPLONG(flag);
#endif
/// 2006.09.16	[NSV670]NT互換開発
	//SBSWの情報をセットする
	SbConfig sbDataConfig;
	SwConfig swDataConfig;
	SeConfig seDataConfig;
	SbSwConfig* sbswConfig[3]={&sbDataConfig, &swDataConfig, &seDataConfig};
	if (flag & NT_COMPATIBLE_MASK){
		sbswConfig[0]->setRunSignalUpdate(1);
	}

	// todo 2. SBSWにPLCの値を反映
	if( flag & SBSW_INIT_MASK ){
		sbswConfig[0]->setInitialFlag( FALSE );
	}

	CSpoolQueueManager scheduler;
	if (flag & SCHEDULER_MASK){
		scheduler.start();
	}
	CFinsRequestManager mngr;
	if (flag & USUAL_MONITOR_MASK){
		mngr.restartUsualMonitor();
	}
	if (flag & MONITOR_MASK){
		mngr.restartNomalMonitor();
	}
	if (flag & SBSW_MASK){
		monitorAct.set(true);
	}
	return 1;
}

/**
	@brief モニタ停止
	@brief pcSend [in] 停止する処理の指定子
	@brief bufSize [in] メッセージバッファのサイズ(未使用)
	@brief service [in] (未使用)

  	@todo1.	2006.09.16	[NSV670]NT互換開発
*/
int StopMonitor::exec(char *pcSend, unsigned long bufSize, unsigned long service)
{
	int flag;
	memcpy(&flag, pcSend, sizeof(int));
//========================================================================================
//NSV3 Porting: Planio 497: Communication error was random by proper exiting nvs and swap the cmd buffer(Kind 4 & 5)
//========================================================================================
#ifdef _LINUX
	flag=SWAPLONG(flag);
#endif
	//SBSWの情報をセットする
	SbConfig sbDataConfig;
	SwConfig swDataConfig;
	SeConfig seDataConfig;
	SBDataMemory sbMemory;
	SWDataMemory swMemory;
	
	SbSwConfig* sbswConfig[3]={&sbDataConfig, &swDataConfig, &seDataConfig};
	SBSWDataMemory* sbswDataMemory[2] = {&sbMemory, &swMemory};

	if (flag & NT_COMPATIBLE_MASK){
		sbswConfig[0]->setRunSignalUpdate(0);
		sbMemory.runSignalOFF();
		_SLEEP(200);
	}

	CSpoolQueueManager scheduler;
	if (flag & SCHEDULER_MASK){
		scheduler.stop();
	}
	CFinsRequestManager mngr;

	if (flag & USUAL_MONITOR_SLOW){
		mngr.slowUsualMonitor();
	}
	if (flag & USUAL_MONITOR_MASK){
		mngr.stopUsualMonitor();
	}
	if (flag & MONITOR_MASK){
		mngr.stopNomalMonitor();
	}
	if (flag & SBSW_MASK){
		monitorAct.set(false);
	}
	//Stop要求終了通知ON
	Thread_Unsuspendable lock;
	RunMemory mem;
	mem.setStopMonitorNotice(true);
	return 1;
}
