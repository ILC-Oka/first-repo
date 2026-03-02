/** @file
	@brief エラー通知クラス・宣言部
*/
#ifndef  ___CNS_ERROR_H___
#define  ___CNS_ERROR_H___

#include "CprocCommonInclude.h"



#include "pipe.h"
#include "SharedMemory.h"
#include "ErrMemory.h"
#include "EventCtrl.h"


/**
	定数定義
*/
/// コマンド種別
typedef enum {
	CPROC_SYSTEM_ERROR = -4, ///< システムエラー
	MONITOR_CMD = 100,       ///< モニター(通常&SB/SW)
	WRITE_CMD,               ///< ユーザ操作の書き込み
	MACRO_CMD,               ///< マクロ(読み出し&書き込み)
	SB_SW_WRITE,             ///< SBSW書き込み
	USER_CMD,                ///< ユーザ指定コマンド
	CHECKTAG_CMD,				///< タグ照合/タグアドレス変換
	OTHER                    ///< その他(デフォルト)
}cprocCmdType;


/** @class
	@brief プロセス登録情報管理クラス
	Run、Trendprocの登録情報を管理する
	現状ではエラー情報の返却の用途のみなのでここで定義
*/
class CRegistInf{
public:
	CRegistInf(){}
	void init(){memset(useFlag, 0, MAX_PROC_NUM * sizeof(bool));}
	bool regist(int parm, bool registData){
		bool res = false;
		if (parm >= 0 && MAX_PROC_NUM >= parm ){
			useFlag[parm] = registData;
			res = true;
		}
		return res;
	}
	bool isRegist(int parm){
		if (parm < 0 || MAX_PROC_NUM <= parm ) return false;
		return useFlag[parm];
	}
	~CRegistInf(){}
private:
	static bool useFlag[MAX_PROC_NUM];
};


/** @class
	@brief エラー処理クラス
	共有メモリを介してCproc側からRun側にエラー情報を送受信するためのクラス
	送信側はエラー送信時にエラー処理終了イベントを待つので、エラー受信側は
	処理が終了した後にclear()を呼んでエラー処理終了を通知する必要がある。
*/
class CNSComError : public SharedMemory{
public:
	/// コンストラクタ
	CNSComError(CommProc* _com, EventCtrl *_event);
	/// デストラクタ
	virtual ~CNSComError(){}
	/// エラー情報のセット
	virtual bool set(unsigned short id, const BYTE* data, int proc = -1);
	/// エラー情報のセット
	virtual bool set(int _cmdType, short _hostId, const BYTE* _respBuf, int procNo);
	/// エラー情報のセット
	virtual bool set(int _cmdType, short _hostId, const BYTE* _respBuf, BYTE* finsAddr, int procNo);
	/// エラー情報のゲット
	virtual bool get(unsigned short id, BYTE* data, int proc = -1);
	virtual bool get(respCode* _respBuf, int proc);
	/// エラー情報のクリア
	virtual void clear();
	/// プロセス登録情報初期化
	virtual void initRegistInf(){proc.init();}
	/// プロセス登録
	virtual bool registProc(int number){ return proc.regist(number, true); }
	virtual bool cancelProc(int number){ return proc.regist(number, false); }
	/// 共有リソースの破棄
	virtual void destroy();
private:
	CommProc *errQ;  ///< エラー情報通信用オブジェクト
	EventCtrl *event;     ///< イベント用オブジェクト
	static semaphore  *emaMutex; ///< プロセス内排他制御用mutex
	CRegistInf proc;  ///< プロセス登録情報
};

/** @class
	@brief エラー処理クラス(通常エラー)
*/
class CNSError : public CNSComError{
public:
	CNSError();
	void sendEventToRun(){
		errEvent.send();
	}
	virtual ~CNSError(){}
private:
	Pipe   pipe;
	static EventCtrl  errEvent;
};

/** @class
	@brief エラー処理クラス(マクロエラー)
*/
class CNSMacroError : public CNSComError{
public:
	CNSMacroError();
	virtual void destroy();
	virtual ~CNSMacroError(){}
private:
	ErrMemory  memory;
	static EventCtrl macroEvent;
};
#endif //___CNS_ERROR_H___

