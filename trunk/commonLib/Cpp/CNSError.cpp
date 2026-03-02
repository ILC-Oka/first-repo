/** @file
	@brief エラー通知クラス・実装部
*/
#include "CprocCommonInclude.h"

#include "CNSError.h"
#include "nsconst.h"

#include "MutexLock.h"
#include "sema.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

/**
	定数定義
*/
const  int COMPIPE_ID = 32;
static const char* MACRO_ERROR_EVENT = "MACRO_ERROR_EVENT";  ///< パイプ通信用イベント名(マクロエラー用)



/**
	外部変数定義
*/
semaphore * CNSComError::emaMutex = NULL;
EventCtrl CNSError::errEvent((char*)CPROC_ERROR_EVENT);///< エラー情報アクセスイベント
EventCtrl CNSMacroError::macroEvent((char*)MACRO_ERROR_EVENT); ///< エラー情報アクセスイベント
//ErrMemory CNSMacroError::memory(MACRO_ERROR_MEMORY);   ///< エラー情報セット用メモリ

bool CRegistInf::useFlag[MAX_PROC_NUM];  ///<登録プロセス情報

using namespace nsconst;

/** 
	@brief コンストラクタ
*/
CNSComError::CNSComError(CommProc* _com, EventCtrl* _event)
 : errQ(_com), event(_event)
{
	if (NULL == emaMutex){
		emaMutex = (semaphore *)malloc(sizeof(semaphore));
		if (emaMutex){
			memset(emaMutex, 0, sizeof(semaphore));
			_os_sema_init(emaMutex);
		}
	}
}

/** 
	@brief  エラー情報クリア
	Run側でエラーメッセージ画面消去時に呼ぶ
*/
void  CNSComError::clear()
{
#ifndef NO_USE_ERROR_EVENT
	///エラー処理終了イベントを発生させる
//	event->clear();
#endif
}

/** 
	@brief  エラー情報設定
	@param  id [in] ホストID
	@param  data [in] エラーコード(FINSの終了コード)
	@param  proc [in] プロセス番号
	非通信エラーの場合に使用
*/
//====================================================================================================
// [NSV3 Porting] <Syncing previously written msg in serial comm. i in POSIX shared obj with producer>
//====================================================================================================
//[NSV3 Porting] proc is a private member of class CNSComError, so changing name of last param in this function
#ifdef _LINUX
bool  CNSComError::set(unsigned short id, const BYTE* data, int proc_1)
#else
bool  CNSComError::set(unsigned short id, const BYTE* data, int proc)
#endif/*_LINUX*/
{
#ifdef _LINUX
	if (true == proc.isRegist(0))
		return;
#endif/*_LINUX*/
	Sema sem(*emaMutex);
	respCode  info;
	info.cmdType = CPROC_SYSTEM_ERROR;
	info.hostId = id;
	memcpy(info.endCode, data, RESPCODE_ENDCODE_SIZE);
	if (0 != errQ->startComm(COMPIPE_ID, sizeof(info))) return false;
	int code = errQ->sendData(static_cast<void*>(&info), sizeof(info));
	if (0 != errQ->endComm()) {
		code = -1;
	}
	return (code == 0) ? true : false;
}

/** 
	@brief  エラー情報取得
	@param  id [in] ホストID
	@param  data [in] エラーコード(FINSの終了コード)
	@param  proc [in] プロセス番号
	未使用
*/
bool  CNSComError::get(unsigned short id, BYTE* data, int proc)
{
	return true;
}

/** 
	@brief  エラー情報設定
	@param  _cmdType [in] コマンド種別
	@param  _hostId  [in] ホスト番号
	@param  _respBuf [in] セットする情報(FINSコマンドのレスポンス)
	@param  procNo [in] プロセスID(Run/Trendproc)
	@return true/false
*/
bool  CNSComError::set(int _cmdType, short _hostId, const BYTE* _respBuf, int procNo)
{
//	BYTE zero[] = {0, 0, 0, 0};
	BYTE zero[RESPCODE_ADDRESS_SIZE] = {0, 0, 0, 0, 0, 0};
	return this->set(_cmdType, _hostId, _respBuf, zero, procNo);
}

/** 
	@brief  エラー情報設定
	@param  _cmdType [in] コマンド種別
	@param  _hostId  [in] ホスト番号
	@param  _respBuf [in]  セットする情報
	@param  finsAddr [in] FINSアドレス
	@param  procNo [in] プロセスID(Run/Trendproc)
	@return true/false
*/
bool  CNSComError::set(int _cmdType, short _hostId, const BYTE* _respBuf, BYTE* finsAddr, int procNo)
{
	respCode  info;
	if( _respBuf == NULL ) return false;
	info.cmdType = _cmdType;
	info.hostId = _hostId;
	memcpy(info.endCode, _respBuf, RESPCODE_ENDCODE_SIZE);
// 2006.05.21	CB291
//	memcpy(info.finsAddr, finsAddr, 4);
	memcpy(info.finsAddr, finsAddr, RESPCODE_ADDRESS_SIZE);
	
	int code;
	Sema sem(*emaMutex);
	for (int i=0; i<MAX_PROC_NUM; i++){
		if (false == proc.isRegist(i)) continue;
		if (0 == errQ->startComm(COMPIPE_ID + i, sizeof(info))){
			code = errQ->sendData(static_cast<void*>(&info), sizeof(info));
			if (0 != errQ->endComm()) {
				code = -1;
			}
		}
	}
#ifndef NO_USE_ERROR_EVENT
	///ここでRun側エラー処理終了イベントを待つ
	if (0 == procNo){
//		event->wait();
	}
#endif
	return (code == 0) ? true : false;
}

/** 
	@brief  エラー情報取得
	@param  [out] _respBuf 取得する情報
	@param  [in] proc プロセスID(Run/Trendproc)
	@return true/false
*/
bool  CNSComError::get(respCode* _respBuf, int proc)
{
	if( _respBuf == NULL ) return false;
	Sema sem(*emaMutex);
	if (0 != errQ->startComm(COMPIPE_ID + proc, sizeof(respCode) * MAX_HOST_NUM))
	{
		return false;
	}
	int code = errQ->recvData(static_cast<void*>(_respBuf), sizeof(respCode));
	if (0 != errQ->endComm()) {
		code = -1;
	}
	return (code == 0) ? true : false;
}

/**
	@brief 共有リソースの破棄
	_os_sema_termシステムコールは呼ばない
	UltraCリファレンスマニュアル参照のこと
*/
void CNSComError::destroy()
{
	if (emaMutex) free(emaMutex);
	emaMutex = NULL;
}

/**
	@brief コンストラクタ
*/
CNSError::CNSError():
CNSComError(&pipe, &errEvent)
{
}

/**
	@brief コンストラクタ
*/
CNSMacroError::CNSMacroError(): 
CNSComError(&memory, &macroEvent)
{
}

/**
	@brief 共有リソースの破棄
	_os_sema_termシステムコールは呼ばない
	UltraCリファレンスマニュアル参照のこと
*/
void CNSMacroError::destroy()
{
	memory.destroy();
	CNSComError::destroy();
}
