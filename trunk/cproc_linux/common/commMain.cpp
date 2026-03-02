/** @file
	@brief 通信プロセスメイン処理
*/
#include "CprocCommonInclude.h"

#include "commsg.h"
#include "CCommFunc.h"
#include "pipe.h"
#include "CommQueue.h"
#include "Thread.h"

#include "CNSError.h"
#include "ConfigData.h"
#include "CNSPortPermit.h"
#include "mutex.h"

/**
	外部変数定義
*/
static MESSAGE_BUF buf;  ///< メッセージ受信バッファ
static CommQueue *message_com;  ///< メッセージ受信用パイプ
static CCommFunc func;  ///< 通信処理実行オブジェクト￥

using namespace CprocMessage;

extern bool readDecodeTable();
extern void emport_init();

/**
   @brief プロセス間通信オープン
   @return エラーコード
*/
int ComInit()
{
	emport_init();
	readDecodeTable();
	
	char name[] = "RUN_CPROC";
	CNSPortPermit port;  ///< データモジュールをリンク
	message_com = new CommQueue(name);
	if (!message_com)
	{
		return -1;
	}
	
	error_code err;
	err = message_com->startComm(toFinsMbox, sizeof(MESSAGE_BUF));
	if(err != SUCCESS && err != 0x10000)
	{
		return -1;
	}
	
	///エラー情報の初期化
	Thread_Unsuspendable lock;
	{
		CNSError obj;
		obj.initRegistInf();
	}
	///上位リンク使用設定
	ConfigData cfg;
	cfg.makeGeneralBit();
	return 0;
}


/**
   @brief メッセージ要求毎の処理
   @param kind   [in] メッセージ種別
   @param bufNum [in] バッファサイズ
   @param proc_id [in] プロセスID
   @param cmd_id [in] コマンドID
   @param pcSend [in] バッファ
   @return エラーコード
*/
static int SendMsgProc(
	TO_FINS_MSG_KIND kind,
	unsigned long bufNum,
	int proc_id,
	unsigned long cmd_id,
	char *pcSend
)
{
	func.exec(kind, bufNum,  proc_id, cmd_id, pcSend);

	return 0;
}

/**
   @brief 通信プロセスメイン処理
   @return 終了コード
*/

int commMain(void)
{
	error_code  err;
	char *tmp = NULL;
	CreateThread  thread;
	if (0 != ComInit())
	{
		printf("cominit error\n");
		return -1;
	}
	
	///SBSW用スレッド生成(SBSW)
	if( false == thread.SBSWStart() )
	{
		printf("SBSW Thread Error\n");
		return 0;
	}
	
	memset((char*)&buf, 0, sizeof(MESSAGE_BUF));
	while (1)
	{
		Thread_Unsuspendable lock;
		err = message_com->recvData(&buf, FINSMSG_SIZE, MSG_NOBLOCK);
		
		if( err != SUCCESS && err != EOS_EOF )
		{
			_SLEEP(1);
			continue;
		}
		
		if (buf.inf.head.type != MSG_TYPE_NONE)
		{
#if 1
			printf("kind=%d\n\n",buf.inf.kind);
#endif
			SendMsgProc(buf.inf.kind, buf.inf.bufSize, buf.inf.proc_ID, buf.inf.cmd_ID, buf.buf);
		}
		_SLEEP(1);
	}
	return 0;
}

