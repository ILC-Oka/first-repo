/** @file
	@brief モニターデータ用共有メモリ処理クラス・宣言部
*/
#ifndef  __RUNMEMORY_H__
#define  __RUNMEMORY_H__

#include "SharedMemory.h"
#include "string.h"
#include "sema.h"

/**
@todo 暫定 
常時モニタ共有メモリ情報格納構造体
*/
typedef struct {
	int proc;
	int channelNum;
} usualMemAreaInf;

/** @class
	@brief モニターデータ用共有メモリ処理クラス
*/
class RunMemory : public SharedMemory{
public:
	///コンストラクタ
	RunMemory() : data_area(getPoint()){}
	///デストラクタ
	virtual ~RunMemory(){}
	virtual bool set(unsigned short id, const BYTE* data, int proc = -1);
	virtual bool set(unsigned short id, const BYTE* data, int cmd, int proc);
	virtual bool get(unsigned short id, BYTE* data, int proc = -1);
	virtual void clear();
	void resetCommandID(){ 
		Sema sem(getPoint()->sem);
		if (data_area->commandID == INT_MAX) data_area->commandID = 0;
		else data_area->commandID++; 
	}
	bool registUsualMonitor(int proc, int num);
	int registRunMonitor(){
		Sema sem(getPoint()->sem);
		data_area->monitorRegistCount++;
		if (data_area->commandID == INT_MAX) data_area->commandID = 0;
		return ++data_area->commandID;
	}
	void completeRunMonitor(){
		Sema sem(getPoint()->sem);
		memset(data_area->monotorHost, 0 , MONITOR_REQUEST_PER_BIT * sizeof(WORD));
		data_area->monitorRegistCount--;
	}
	bool isRegist() {
		Sema sem(getPoint()->sem);
		return (data_area->monitorRegistCount == 0);
	}
	bool hasAllResult();
	void setMonitorID(short host);
	void setGotSign(short host);
	void setAllGotSign();
	int getCommandID(){
		Sema sem(getPoint()->sem);
		return data_area->commandID;
    }
	void incresePriorReqCnt(){
		Sema sem(getPoint()->priReqSem);
		data_area->priorRequestCount++;
	}
	void decresePriorReqCnt(){
		Sema sem(getPoint()->priReqSem);
		data_area->priorRequestCount--;
	}
	unsigned short getPriorReqCount(){
		Sema sem(getPoint()->priReqSem);
		return data_area->priorRequestCount;
	};
	void setStopCommandFlag(bool flag){
		Sema sem(getPoint()->stopCmdSem);
		data_area->stopCommandFlag = flag;
	}
	bool getStopCommandFlag(){
		Sema sem(getPoint()->stopCmdSem);
		return data_area->stopCommandFlag;
	}
	void setStopMonitorNotice(bool flag){
		Sema sem(getPoint()->stopCmdSem);
		data_area->cprocStopMonitorNotice = flag;
	}
	bool getStopMonitorNotice(){
		Sema sem(getPoint()->stopCmdSem);
		return data_area->cprocStopMonitorNotice;
	}
	void setHlk(bool parm) {
		Sema sem(getPoint()->sem);
		data_area->hlk = parm;
	}
	bool getHlk() {
		Sema sem(getPoint()->sem);
		return data_area->hlk;
	}
	void setTagCmpStartSignal(bool flag){
		Sema sem(getPoint()->tagCmpSem);
		data_area->tagCmpStartSignal = flag;
	}
	bool getTagCmpStartSignal(){
		Sema sem(getPoint()->tagCmpSem);
		return data_area->tagCmpStartSignal;
	}
	// PLCの値をSBSWに反映するためのフラグget,set
	void setSBSWInitialFlg( bool flg ){
		Sema sem(getPoint()->SBSWInitalFlgSem);
		data_area->SBSWInitalFlg = flg;
	}
	bool getSBSWInitialFlg(){
		Sema sem(getPoint()->SBSWInitalFlgSem);
		return data_area->SBSWInitalFlg;
	}
	
	void setHostStatus(bool flag, short hostID){
		Sema sem(getPoint()->HostStatusSem);
		data_area->HostStatus[hostID] = flag;
	}
	bool getHostStatus(short hostID){
		Sema sem(getPoint()->HostStatusSem);
		return data_area->HostStatus[hostID];
	}
	// APT12-013対応 モニタ登録有無フラグ操作
	void setMonitorRegistFlag( short hostID );
	bool getMonitorRegistFlag( short hostID );
	void resetMonitorRegistFlag( void );
	void setUsualMonitorRegistFlag( short hostID );
	bool getUsualMonitorRegistFlag( short hostID );
	void resetUsualMonitorRegistFlag( void );
	bool getAllMonitorRegistFlag( short hostID );

	/**
		@brief タイムアウトしているホストがいるかどうかチェックする
		@note. 2011.02.15 [APT10-051] 通信エラー中にパスワードダイアログが表示されない
	*/
	bool getTimeOutCheck( void ){
		Sema sem(getPoint()->HostStatusSem);
		for( int i = 0; i < sizeof( data_area->HostStatus )/sizeof( bool ); i++ ){
			if( data_area->HostStatus[i] ){
				return true;
			}
		}
		return false;
	}

private:
	memory_area *data_area;  ///< 共有メモリエリア
	usualMemAreaInf info[2];  ///< 常時モニタ共有メモリ情報
};

#endif //__SHAREDMEMORY_H__
