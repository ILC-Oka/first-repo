/** @file
	@brief  モニタ用Finsデバイスサービスクラス・宣言部
*/
#ifndef ___CFINS_MONITOR_SERVICR_H___
#define ___CFINS_MONITOR_SERVICR_H___

#include "CFinsService.h"
#include "RunMemory.h"
#include "CFinsMessageQueue.h"
using namespace protocolstate;

/** @class
	@brief モニタ用Finsデバイスサービスクラス
	モニタ要求が来た場合に実行されるサービス
*/
class CFinsMonitorService : public CFinsService{
public:
	/// コンストラクタ
	CFinsMonitorService(){
		preRequestBuf = NULL;
		thePreRequest = NULL;
	}
	/// デストラクタ 
	virtual ~CFinsMonitorService(){
		if( p_Request != NULL ) free(p_Request);
		if( p_RequestBuf != NULL ) free(p_RequestBuf);
	}
	virtual int exec(char *pcSend, unsigned long bufSize, unsigned long serviceKind);
private:
	virtual bool setAdvanceData();
	virtual bool sendError(int code, short host);
	virtual bool sendError(int code, short host, BYTE* _finsAddr );
	virtual CNSRequestBuf* makeRequestBuf(unsigned long serviceKind, DecodeInf &decodeInf);
	virtual int createRequestObj(unsigned long serviceKind);
	virtual BYTE* setDecodeData(DecodeInf& inf, int dataCount, BYTE* _data, CNSRequestBuf* request, bool& errorFlag);
	CNSRequestBuf** preRequestBuf; ///< リクエスト作成用バッファ格納用配列
	CNSRequestBuf* thePreRequest; ///< 優先読出し用コマンド作成用バッファ
	bool makePriorReqestBuf(DecodeInf& inf,PLCConfig  &hostInfo);
	bool priorRequestAct(unsigned long serviceKind);
};

/** @class 
	@brief 通常モニタクラス
*/
class CFinsNomalMonitorService : public CFinsMonitorService{
public:
	CFinsNomalMonitorService(){}
/**
	@brief 通常モニタ処理実行
	@param pcSend [in] モニタ情報(RunのMON_CONTENTS並び)
	@param bufSize [in] pcSendのバッファサイズ
	@param serviceKind サービス種別(TO_FINS_MSG_KIND型(mes_common.h))
	@return モニタ登録したチャネル数

	@todo 1. 2012.07.03 [APT12-013] READHOSTWがエラーとなる件に際し処理の見直し、修正
*/
	virtual int exec(char *pcSend, unsigned long bufSize, unsigned long serviceKind)
	{
		CFinsRequestManager mngr;
		mngr.deleteMonitorCmd(getProcessID(), getCommandID());

		// todo 1. 画面ごとにモニタ登録状況は違うので、画面切替時にモニタ登録フラグを初期化する
		RunMemory mem;
		Thread_Unsuspendable lock;
		mem.resetMonitorRegistFlag();

		int num = CFinsMonitorService::exec(pcSend, bufSize, serviceKind);
		mem.completeRunMonitor();
		return num;
	}
	virtual ~CFinsNomalMonitorService(){}
private:
};

/** @class
	@brief 常時モニタクラス
*/
class CFinsUsualMonitorService : public CFinsMonitorService{
public:
	CFinsUsualMonitorService(){}
/**
	@brief 常時モニタ処理実行
	@param pcSend [in] モニタ情報(RunのMON_CONTENTS並び)
	@param bufSize [in] pcSendのバッファサイズ
	@param serviceKind サービス種別(TO_FINS_MSG_KIND型(mes_common.h))
	@return モニタ登録したチャネル数

	@todo 1. 2012.07.03 [APT12-013] READHOSTWがエラーとなる件に際し処理の見直し、修正
*/
	virtual int exec(char *pcSend, unsigned long bufSize, unsigned long serviceKind)
	{
		// todo 1. 常時ログのモニタ登録要求時に初期化する（タグ照合など）
		RunMemory mem;
		Thread_Unsuspendable lock;
		mem.resetUsualMonitorRegistFlag();

		int num = CFinsMonitorService::exec(pcSend, bufSize, serviceKind);
		mem.registUsualMonitor(getProcessID(), num);
		return num;
	}
	virtual ~CFinsUsualMonitorService(){}
private:
};
#endif //___CFINS_MONITOR_SERVICR_H___


