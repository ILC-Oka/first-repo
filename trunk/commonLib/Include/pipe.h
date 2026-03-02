/** @file
	@brief OS-9パイプ処理クラス・宣言部
*/
#ifndef  __PIPE_H__
#define  __PIPE_H__

#include "CommProc.h"
#include "mes_common.h"
using namespace CprocMessage;
#ifndef _LINUX
static const int DATA_BUF_SISE = 1024;  ///< パイプで使用するデータバッファの大きさ
static const char *EVENT_NAME_HEAD = "EVENT";  /// イベント名ヘッダ
#endif

/** @class
	@brief OS-9パイプ処理クラス
*/
class Pipe : public CommProc{
public:
	/// コンストラクタ
	Pipe();
	virtual error_code startComm(int no, size_t bufsize, int procID);
	virtual error_code recvData(void* msg, size_t size);
	virtual error_code recvData(void* msg, size_t size, MSG_BLOCK_TYPE type);
	virtual error_code sendData(void* msg, size_t size);
	virtual error_code sendData(void* msg, size_t size, MSG_PLACEMENT placement);
	virtual error_code endComm();
	error_code startComm(int no, size_t bufsize);
	error_code sendData(MESSAGE_BUF* msg, size_t size);
	/// デストラクタ
	~Pipe(){ endComm(); }
private:
#ifdef _LINUX
	int fd;
#else
	char pipeName[16];  ///< パイプ名
	char evettName[16];  ///< イベント名
	path_id pathId;  ///< パスID
	event_id eventId;  ///< イベントID
#endif
	int processID;    ///< プロセス識別用ID
};

#endif //__PIPE_H__
