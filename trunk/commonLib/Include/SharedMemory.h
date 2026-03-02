/** @file
	@brief OS-9共有メモリ処理クラス・宣言部
*/
#ifndef  __SHAREDMEMORY_H__
#define  __SHAREDMEMORY_H__

#include "nsconst.h"
#ifdef _LINUX
#include <semaphore.h>
#endif

// 2008.02.18 [NSV800] 播戸:未参照includeを削除

/**
	定数宣言
*/
#define AREA_NAME  "NS_SHAREDMEM"

/// 共有メモリ割当て定義
/// @todo 暫定的に固定値で割当てておく
#define RUN_AREA_MEM_SIZE   MAX_MONITOR_CANNELS * 2
#define LOG_AREA_MEM_SIZE   2000
#define ALARM_AREA_MEM_SIZE 1
#define MAX_PROC_NUM        3

const int MAX_AREADATA_NUM = RUN_AREA_MEM_SIZE;
const int MONITOR_REGIST_PER_BIT = 16;

#define RUN_AREA_MEM 0
#define LOG_AREA_MEM 3250 * 2
#define ALARM_AREA_MEM 4250
#define MAX_PROC_NUM 3

#define F_MESSAGEMAXLENGTH 64
const int MONITOR_REQUEST_PER_BIT = 13;
// 2008.02.18 [NSV800] 播戸:CIP-FINSカプセル化対応
const int NSSHARE_USERCMD_SZ = nsconst::RECEIVE_BUF_SIZE;

/**
	共有メモリ確保用構造体
*/
/**
	モニター用共有メモリ型構造体
*/
///汎用
typedef struct _inf_data{
	WORD id;
	WORD areaInf;
}inf_data;

///常時モニタ用
typedef struct _inf__usual_data{
	WORD id;
	WORD areaInf;
}inf_usual_data;


/**
	共有メモリ型構造体
*/
///Run用
typedef struct memory_area{
	semaphore  sem;  ///< モニター結果データ用セマフォ
	inf_data   data[MAX_AREADATA_NUM];  ///< モニター結果データ
	int        monitorRegistCount;  ///< Cprocが処理していないモニタ登録数
	int        commandID;  ///< コマンドID
	WORD		registedHost[MONITOR_REQUEST_PER_BIT];	///< モニタ登録を行ったホスト(1ホスト/1bitのビット配列)
	WORD		monotorHost[MONITOR_REQUEST_PER_BIT];	///< モニタ完了したホスト(1ホスト/1bitのビット配列)
	semaphore  macroSem;  ///< マクロ処理受信データ用セマフォ
	inf_data   dataMacro[LOG_AREA_MEM_SIZE];  ///< マクロ処理受信データ
	bool       macroUpdateFlag;  ///< マクロ処理受信データ更新フラグ
	semaphore  priReqSem;  ///< 優先コマンド数管理用セマフォ
	WORD       priorRequestCount;///< 送信待ち優先コマンド数
	semaphore  stopCmdSem;  ///< コマンド送信中止フラグ用セマフォ
	bool       stopCommandFlag;///< コマンド送信中止フラグ
	bool       cprocStopMonitorNotice; ///< 通信プロセスモニターストップ要求処理通知フラグ
	bool       hlk;  ///<上位リンク使用フラグ
	semaphore	tagCmpSem;								///< タグ照合開始信号用セマフォ
	bool		tagCmpStartSignal;						///< タグ照合開始信号
	semaphore	userCmdSem;								///< ユーザコマンド受信データ用セマフォ
	int			userCmdLen;								///< ユーザコマンド受信データのバイト長
	BYTE		dataUserCmd[NSSHARE_USERCMD_SZ];		///< ユーザコマンドの生レスポンスメッセージ
	semaphore	SBSWInitalFlgSem;						///< PLCからの値をSBSWに反映するフラグ用セマフォ
	bool		SBSWInitalFlg;							///< PLCからの値をSBSWに反映するフラグ(OFFで反映する)
	semaphore	HostStatusSem;							///< ホスト状態用セマフォ
	bool		HostStatus[256];						///< ホスト状態（0：異常なし 1:異常あり）
	semaphore	MonitorRegisterdSem;								///< [APT12-013] 通常モニタ登録用セマフォ
	WORD		MonitorRegisterdFlag[MONITOR_REGIST_PER_BIT];		///< [APT12-013] 指定ホストの通常モニタが登録されている事を示すフラグ（0：モニタ登録なし 1:モニタ登録あり）
	semaphore	UsualMonitorRegisterdSem;							///< [APT12-013] 常時ログ登録用セマフォ
	WORD		UsualMonitorRegisterdFlag[MONITOR_REGIST_PER_BIT];	///< [APT12-013] 指定ホストの常時ログが登録されている事を示すフラグ（0：モニタ登録なし 1:モニタ登録あり）
}memory_area;

///汎用
typedef struct _common_mem_area{
	semaphore  sem;  ///< モニター結果データ用セマフォ
	inf_data   data[LOG_AREA_MEM_SIZE];  ///< モニター結果データ
}common_mem_area;

///常時モニタ用
typedef struct _usual_mem_area{
	semaphore  sem;  ///< モニター結果データ用セマフォ
	inf_usual_data   data[LOG_AREA_MEM_SIZE];  ///< モニター結果データ
}usual_mem_area;

/**
	エラー情報通知に使用する構造体
*/
typedef struct  _respCode{  ///< エラー通知用構造体
	int			cmdType;	///< エラーコード
	short		hostId;		///< ホストID

//2008.02.25	
//	BYTE		endCode[4];	///< Finsコマンド終了コード
	BYTE		endCode[RESPCODE_ENDCODE_SIZE];	///< Fins/CIPコマンド終了コード

// 2006.05.21	CB291
//	BYTE		finsAddr[4];///< アドレス情報
	BYTE		finsAddr[RESPCODE_ADDRESS_SIZE];///< アドレス情報

}respCode;

/*
	共有メモリ確保用構造体
*/
typedef struct _errorCode{
#ifdef _LINUX
	sem_t sem;
#else
	semaphore  sem;		///< エラー情報取得用セマフォ
#endif
	bool  dataSetFlg;   ///< エラー情報セットフラグ
	respCode   errData; ///< エラー情報
}errorCode;


typedef enum {
	AREA_UNLOCK = 0,	///< 書き込み読み込みOK
	AREA_LOCKD			///< 書き込み読み込みNG
};

static const int MEM_AREA_POINT[MAX_PROC_NUM] = {
	RUN_AREA_MEM,    ///< Run用データメモリアクセス指定
	LOG_AREA_MEM,    ///< TrendProcf用データメモリアクセス指定
	ALARM_AREA_MEM,  ///< アラーム用データメモリアクセス指定(未使用)
};

/** @class
	@brief OS-9共有メモリ処理クラス
*/
class SharedMemory {
public:
	SharedMemory();
	///デストラクタ
	virtual ~SharedMemory(){}
	virtual bool set(unsigned short id, const BYTE* data, int proc = -1) = 0;
	virtual bool set(unsigned short id, const BYTE* data, int cmd, int proc){return true;}
	virtual bool get(unsigned short id, BYTE* data, int proc = -1) = 0;
	virtual void clear() = 0;
	virtual void destroy();
protected:
	///共有データ領域の取得
	memory_area* getPoint(void) {return data_area;}
	///常時モニタ用領域の取得
	usual_mem_area* getUsualPoint(void){return usual_area;}
private:
	static memory_area* data_area;  ///< Run用共有データ領域
	static usual_mem_area* usual_area;  ///< 常時ログ用共有データ領域(未使用)
};

#endif //__SHAREDMEMORY_H__
