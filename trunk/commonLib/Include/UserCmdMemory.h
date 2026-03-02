/** @file
	@brief CPROC→RUN応答時プロセス間通信用OS-9共有メモリ(ユーザコマンド用)処理クラス・宣言部
*/
#ifndef  __USER_CMD_MEMORY_H__
#define  __USER_CMD_MEMORY_H__

#include "SharedMemory.h"
#include "EventCtrl.h"

/** @class
	@brief CPROC→RUN応答時プロセス間通信用OS-9共有メモリ(ユーザコマンド用)処理クラス
*/
class UserCmdMemory :public SharedMemory{
public:
	UserCmdMemory():mem_point(getPoint()){}
	virtual ~UserCmdMemory(){}
	virtual bool set( unsigned short id, const BYTE* data, int proc = -1){return true;}
	virtual bool get( unsigned short id, BYTE* data, int proc = -1){return true;}
	virtual void clear();
	bool hasResult();
	bool areaLock();
	bool areaUnlock();
	void setUpdateLength(int _len);
	int getUpdateLength();
	bool setMessage( const BYTE* data, size_t len );
	bool getMessage( BYTE* data, size_t len );
	char* getMessagePtr(void){ return (char*)(mem_point->dataUserCmd); }
private:
	memory_area*  mem_point;  ///共有データ領域
	static EventCtrl event;   ///データセット通知用
};

#endif //__USER_CMD_MEMORY_H__
