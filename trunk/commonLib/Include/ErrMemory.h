/** @file
	@brief エラー情報共有メモリ処理クラス・宣言部
*/
#ifndef  __ERRMEMORY_H__
#define  __ERRMEMORY_H__

#include "CommProc.h"

struct _errorCode;
typedef struct _errorCode errorCode;

#define MACRO_ERROR_MEMORY "MACRO_ERROR_MEMORY"
/** @class
	@brief エラー情報共有メモリ処理クラス
*/
class ErrMemory : public CommProc{
public:
	/// コンストラクタ
	ErrMemory();
	virtual error_code startComm(int no, size_t bufsize);
	virtual error_code recvData(void* msg, size_t size);
	virtual error_code recvData(void* msg, size_t size, MSG_BLOCK_TYPE type);
	virtual error_code sendData(void* msg, size_t size);
	virtual error_code sendData(void* msg, size_t size, MSG_PLACEMENT placement);
	virtual error_code endComm();
	/// デストラクタ
	virtual ~ErrMemory();
	void destroy();
private:
	static errorCode*    errorInfo;  ///< エラー情報構造体
};

#endif //__PIPE_H__
