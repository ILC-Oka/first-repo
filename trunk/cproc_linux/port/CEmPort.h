/** @file
	@brief イベントメモリ用ポートクラス・宣言部
*/

#ifndef  __CEM_PORT_H__
#define  __CEM_PORT_H__

#include "CFinsPort.h"
#include "MutexLock.h"

#include <nsbs.h>

/**
	定数定義
*/
const int CPROC_EM_HANDLE_NUM = 8;
enum {
	DOL_B,
	DOL_W,
	DOL_L,
	DOL_TR,
	DOL_HB,
	DOL_HW,
	DOL_GB,
	DOL_GW,
};
/** @class
	@brief Finsポートクラス
*/
class CEmPort : public CNSPort{
public:
	/// コンストラクタ
	CEmPort();
	/// ポート使用可能チェック
	virtual bool canFraming();
	/// Finsコマンドの送信
	virtual int send(const BYTE *command, size_t size);
	/// 送信したFinsコマンドの受信
	virtual int receive(BYTE *buf, size_t size);
	/// コマンドの送受信と受信データの送信
	virtual int call(const BYTE *sendBuf, size_t sendSize, BYTE *recvBuf, size_t recvSize, PLCConfig&);
	/// コマンドの送受信と受信データの送信
	virtual int callOnce(const BYTE *sendBuf, size_t sendSize, BYTE *recvBuf, size_t recvSize, PLCConfig&){return 0;};
	/// デストラクタ
	virtual ~CEmPort();
	//優先キュー投入中の排他制御用 イベントメモリは何もしない。
	virtual void portLock(){};
	virtual void portUnLock(){};
	virtual void portLockForPriorReq(){};
	virtual void portUnLockForPriorReq(){};
	virtual void incrementPriReqCount(){};
	/// [NSV670] ﾎﾟｰﾄ使用可能検査
	virtual int ComStateConfirm(const BYTE *sendBuf,BYTE *recvBuf,int recSize,	PLCConfig  &hostInf);
	virtual int ComStateResetConfirm(const BYTE *sendBuf,BYTE *recvBuf,int recSize,	PLCConfig  &hostInf);

private:
	HANDLE *h;  ///< FGWAPI用イベントハンドル
	pthread_mutex_t portCtrl;    ///< 排他制御用変数
};

#endif //__CEM_PORT_H__
