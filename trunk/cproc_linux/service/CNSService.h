/** @file
	@brief  デバイスサービスクラス（インターフェイス）・宣言部
*/
#ifndef ___CNS_SERVICE_H___
#define ___CNS_SERVICE_H___

#include <nsbs.h>
#include "mes_common.h"
#include "nsconst.h"

using namespace CprocMessage;

/** @class
	@brief デバイスサービスクラス
	接続デバイスに応じたサービスの実行するためのインターフェイス
*/
class CNSService {
public:
	/// コンストラクタ
	CNSService(){}
	/// デストラクタ
	virtual ~CNSService(){}
	/// サービスの実行
	virtual int exec(char *pcSend, unsigned long bufSize, unsigned long serviceKind) = 0;
	void setProcessID(int _pid){processID = _pid;}
	int  getProcessID(){return processID;}
	void setCommandID(unsigned long _cid){cmdID = _cid;}
	int  getCommandID(){return cmdID;}
private:
	int processID;  ///< 通信先識別用プロセスID
	unsigned long cmdID;      ///< コマンドID
};

#endif //___CNS_SERVICE_H___


