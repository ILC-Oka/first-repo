/** @file
	@brief Finsポートクラス・宣言部
*/

#ifndef  __CFINS_PORT_H__
#define  __CFINS_PORT_H__

#include "CNSPort.h"
#include "CFinsCmd.h"
#include "../network/TimeOut.h"
#include "MutexLock.h"

/**
	定数定義
*/

/** @class
	@brief Finsポートクラス
*/
class CFinsPort : public CNSPort{
public:
	/// コンストラクタ
	CFinsPort();
	/// ポート使用可能チェック
	virtual bool canFraming();
	/// Finsコマンドの送信
	virtual int send(const BYTE *command, size_t size);
	/// 送信したFinsコマンドの受信
	virtual int receive(BYTE *buf, size_t size);
	/// コマンドの送受信と受信データの送信
	virtual int call(const BYTE *sendBuf, size_t sendSize, BYTE *recvBuf, size_t recvSize, PLCConfig&);
	/// [NSV800] 20080324 FINSもCPROC経由通信
	/// コマンドの送受信と受信データの送信(Once)
	virtual int callOnce(const BYTE *sendBuf, size_t sendSize, BYTE *recvBuf, size_t recvSize, PLCConfig&);
	/// デストラクタ
	virtual ~CFinsPort(){
		pthread_mutex_destroy(&portCtrl);
		pthread_mutex_destroy(&dataMutex);
	}
	///
	virtual void portLock();
	virtual void portUnLock();
	virtual void portLockForPriorReq();
	virtual void portUnLockForPriorReq();
	virtual void incrementPriReqCount();
	virtual void sendResetCmd(PLCConfig& hostInf);
protected:
	bool sendCommand(const BYTE *sendBuf, size_t sendSize, BYTE *recvBuf, size_t recvSize, PLCConfig&, int& recSize);
	CFinsCmd fins;    ///< finsコマンド送受信APIオブジェクト
private:
	FINSADR dstAddress;  ///< Finsアドレス
	pthread_mutex_t portCtrl;    ///< ポート使用するときの排他制御用変数
	pthread_mutex_t dataMutex;    ///< 情報を参照するときの排他制御用変数
	bool bPortLock; ///< mutexLock中フラグ
	unsigned short priorReqCount; ///< ホストあたりの優先コマンド数
};

#endif //__CFINS_PORT_H__
