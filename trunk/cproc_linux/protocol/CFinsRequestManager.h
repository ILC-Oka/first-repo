/** @file
	@brief リクエストオブジェクト管理クラス（インターフェイス）
	プロトコル、ポート、ホストの各情報からリクエストオブジェクト
*/

#ifndef  ___CFINS_REQUEST_MANAGER_H___
#define  ___CFINS_REQUEST_MANAGER_H___

#include "nsconst.h"
#include "CNSPort.h"
#include "CNSPortManager.h"
#include "CNSRequest.h"
#include "CNSDecoder.h"
#include "MutexLock.h"

#include <nsbs.h>

/** @class
	@brief リクエストオブジェクト管理クラス
	空きリクエストオブジェクトを取得し、コマンド送受信のための
	ポート情報を付加して返す。
*/
class CFinsRequestManager {
public:
	/// コンストラクタ
	CFinsRequestManager();
	/// リクエストオブジェクトの取得
	CNSRequest *get(DecodeInf &inf, int protocol, int portType, int serialFlg, unsigned long kind, bool bAutoRevMode );
	/// リフレッシュ(NO_USING → STANDBY)
	void refreash(int proc);
	/// コマンド削除(モニターコマンド)(画面切換時)
	int deleteMonitorCmd(int proc, unsigned long targetCmdID);
	/// モニタコマンド以外のコマンドを削除する(常時コマンド以外)(システムメニュー起動時)
	int deletePriorCmd(int proc, unsigned long targetCmdID);
	/// コマンドフォーマットタイプの取得
	int selectCmdFormat(DecodeInf &inf, int protocol, int portType, unsigned long kind, bool bAutoRevMode );
	/// モニタ停止
	void stopNomalMonitor(void);
	/// モニタ再開
	void restartNomalMonitor(void);
	/// 常時モニタ停止
	void stopUsualMonitor(void);
	/// 常時モニタ再開
	void restartUsualMonitor(void);
	/// 常時モニタ停止低速モード
	void slowUsualMonitor(void);
	/// デストラクタ
	~CFinsRequestManager(){}
	/// コマンド削除
	bool cmdClear();
	/// 優先モニタチャネルの登録
	bool setPriorMonitorChnl(int hostID, BYTE* chnlData);
	/// 書き込みデータの共有メモリへの反映
	bool setWriteResponseData(BYTE buf[], const short data[], int dataNum, short host);
	/// 書き込みデータ(Bit)の共有メモリへの反映
	bool setWriteResponseBit(BYTE buf[], const short data[], int dataNum, short host);
	/// リクエストオブジェクト排他制御
	void lockRequest(){
		MutexFunc mtx;
		mtx.lock(&cmdProtectMutex);
	}
	void unlockRequest(){
		MutexFunc mtx;
		mtx.unlock(&cmdProtectMutex);
	}
	/// Reuquestオブジェクトの生成
	CNSRequest* get( unsigned long kind, int cmdFormat, short host, int portType );
/**
	@biref ポートオブジェクトの取得
	@param _protocol [in] プロトコル番号
	@param _hostNo [in] ホスト番号
	@param _portNo [in] ポート識別番号
	@return ポートオブジェクトへのポインタ
*/
	CNSPort *getPort(int _protcol, int _hostNo, int _portNo){
		return portMngr.get(_protcol, _hostNo, _portNo);
	}
private:
	CNSRequest* getRequestObj(CNSRequest* cmdObj[], int requestType, int maxObjCnt);
	int deleteCmdObj(CNSRequest* cmdObj[], int proc, int cmdID, int maxObjCnt);
	CNSRequest* getRequestObjAccType(unsigned long kind, int cmdFormat);
	int eraseCmdObj(CNSRequest* cmdObj[], int maxObjCnt);
	int getRequestTypeCaseOldHost(DecodeInf &inf, int requsetKind);
	
	int		selectCmdFormatEIPTagAutoRevMode( unsigned long kind );
	bool	IsEIPTagAutoRevMode( int protocol, bool bAutoRevMode );
	
private:
	CNSPortManager portMngr;  /// ポートマネージャー
	/// コマンド保持用配列
	static  pthread_mutex_t  cmdProtectMutex ;								///< コマンド配列保護用Mutex
	static CNSRequest* monitorObj[2][MONITOR_OBJTYPE][MAX_MONITOROBJ_NUM];	///< 通常/常時モニター用
	static CNSRequest* shmemMonObj[2][MAX_SHMEMOBJ_NUM];					///< 通常/常時SBSWモニタ用
	static CNSRequest* priorObj[PRIOR_OBJTYPE][MAX_PRIOROBJ_NUM];			///< 優先コマンド
};

#endif //___CFINS_REQUEST_MANAGER_H___
