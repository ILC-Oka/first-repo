/** @file
	@brief ポートクラス（インターフェイス）・宣言部
*/

#ifndef  __CNS_PORT_H__
#define  __CNS_PORT_H__

#include "../device/PLCConfig.h"


/** @class
	@brief ポートクラス・宣言部
*/
class CNSPort{
public:
	/// コンストラクタ
	CNSPort(){}
	/// フレームサイズの取得
	/// ポート使用可能チェック
	virtual bool canFraming() = 0;
	/// Finsコマンドの送信
	virtual int send(const BYTE *command, size_t size) = 0;
	/// 送信したFinsコマンドの受信
	virtual int receive(BYTE *command, size_t size) = 0;
	/// コマンドの送受信と受信データの送信
	virtual int call(const BYTE *sendBuf, size_t sendSize, BYTE *recvBuf, size_t recvSize, PLCConfig&) = 0;
	/// コマンドの送受信と受信データの送信(Once)
	virtual int callOnce(const BYTE *sendBuf, size_t sendSize, BYTE *recvBuf, size_t recvSize, PLCConfig&) = 0;
	/// デストラクタ
	virtual ~CNSPort(){}
	//優先キュー投入中の排他制御用
	virtual void portLock()=0;
	virtual void portUnLock()=0;
	virtual void portLockForPriorReq()=0;
	virtual void portUnLockForPriorReq()=0;
	virtual void incrementPriReqCount()=0;

private:
};

#endif //__CNS_PORT_H__
