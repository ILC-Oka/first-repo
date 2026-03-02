/** @file
	@brief Finsポートクラス・宣言部
*/

#ifndef  __CFINS_TIMER_PORT_H__
#define  __CFINS_TIMER_PORT_H__


#include "CFinsPort.h"
#include "TimeOut.h"
#include "MutexLock.h"

#include <nsbs.h>

/**
	定数定義
*/
const signal_code DEFAULT_SIGNAL_CODE = 128;


/** @class
	@brief Finsポートクラス(タイマー監視)
*/
class CFinsTimerPort : public CFinsPort{
public:
	/// コンストラクタ
	CFinsTimerPort(){};
	/// コマンドの送受信と受信データの送信
	virtual int call(const BYTE *sendBuf, size_t sendSize, BYTE *recvBuf, size_t recvSize, PLCConfig&);
	/// [NSV800] 20080324 FINSもCPROC経由通信
	/// コマンドの送受信と受信データの送信
	virtual int callOnce(const BYTE *sendBuf, size_t sendSize, BYTE *recvBuf, size_t recvSize, PLCConfig&);
	/// デストラクタ
	virtual ~CFinsTimerPort(){};
private:
};

#endif //__CFINS_TIMER_PORT_H__
