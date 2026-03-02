/** @file
	@brief  モニタ用Finsデバイスサービス(コマンド削除)クラス・実装部
*/

#include "CprocCommonInclude.h"
#include "CFinsCmdDeleteService.h"

/**
 * @todo 1. APT06-076不具合対応：常時ﾛｸﾞかどうかの判断をプロセスIDで判断するように修正
 *
 */
int CFinsCmdDeleteService::exec(char *pcSend, unsigned long bufSize,  unsigned long kind)
{
	//プロセスIDとコマンドIDを指定する
	CFinsRequestManager mngr;
	mngr.refreash((int)getProcessID());  ///通常モニタをNO_USINGからSTANDBYに変更
	int result =  mngr.deleteMonitorCmd(getProcessID(), getCommandID());

	CFinsMessageQueue q;
	CNSRequest* req;

	/// キュー内オブジェクトの数(count)は初期化時に一度だけ取得する。
	int i = 0, count=0;
	for (i = 0, count = q.getObjCount(ROUTINQUEUE); i < count; i++){
		if (req = q.dequeue(ROUTINQUEUE)){
			/// todo 2007.01.31 [APT06-076] 常時ログは、protocolstateがSTOPとUSUALの場合があり条件足りない。
			/// プルセスIDで常時ログか判断するように修正
			if (req->getProcessID()==getProcessID())
			{
				req->clear();
			}
			else
			{
				q.enqueue(req);
			}
		}
	}

	RunMemory mem;
	Thread_Unsuspendable lock;
	mem.clear();

	return result;
}
