/** @file
	@brief  Finsデバイスサービスクラス・宣言部
*/
#ifndef ___CFINS_SERVICE_H___
#define ___CFINS_SERVICE_H___

#include "CNSService.h"
#include "CFinsRequestManager.h"
#include "CFinsDecoder.h"
#include "ConfigData.h"
#include "MonitorControl.h"
#include "CNSRequestBuf.h"
#include "CFinsMessageQueue.h"

#include <nsbs.h>
///エラー情報
#define UNKNOWN_HOST		-1 ///< 該当ホストなし
#define COMMAND_NOTFOUND	-2 ///< 該当コマンドなし
#define REQUEST_MAKE_ERROR	-3 ///< リクエスト生成時エラー
#define ENQUEUE_EORROR  	-4 ///< リクエストエンキューエラー
#define DATATYPE_ERROR  	-5 ///< 部品のデータタイプとタグリストのデータタイプの不一致エラー
#define NOTAG_ERROR			-6 ///< アドレス解決失敗エラー


CNSRequestBuf* createRequestBuf(unsigned long serviceKind, DecodeInf &inf, PLCConfig &hostInfo);
/** @class
	@brief Finsデバイスサービスクラス
	Finsプロトコルを利用する接続デバイスに応じたサービスの実行するためのインターフェイス
*/
class CFinsService : public CNSService{
private:
	CFinsRequestManager mngr; ///< リクエスト
	virtual BYTE* decode(BYTE* _host,DecodeInf& inf);
	virtual BYTE* setDecodeData(DecodeInf& inf, int dataCount, BYTE* _data, CNSRequestBuf* request, bool& errorFlag);
	virtual CNSRequestBuf* makeRequestBuf(unsigned long serviceKind, DecodeInf &decodeInf);
	virtual int createRequestObj(unsigned long serviceKind);
	virtual bool setAdvanceData(){return true;};
	virtual bool sendError(int code, short host){return true;};
	virtual bool sendError(int code, short host, BYTE* _finsAddr ){return true;};

	/// [APT12-013] ホストのモニタ登録状態をチェックし、リクエストを破棄するかどうかをチェックする
	int CheckHostErrorStatus( unsigned long serviceKind, short host, short hostID, unsigned short bufNum, int _index );
	enum
	{
		OK_SERVICE_REQUEST,		// 0
		NG_SERVICE_REQUEST,		// 1
		GET_NEXT_SERVICE_REQUEST	// 2
	};
protected:
	/// 優先モニタ対象データ登録
	bool setPriorMonitorChnl(int hostID, BYTE* chnlData);
	/// リクエストオブジェクト取得
	CNSRequestBuf* getRequestBuf(unsigned long serviceKind, DecodeInf &inf, PLCConfig &host, CNSRequestBuf *reqBuf[], int maxCount);
	/// リクエストオブジェクト作成
	int createRequest(unsigned long serviceKind, CNSRequest *request[], CNSRequestBuf *reqBuf[], int maxCount);
	/// Request作成
	int makeRequest(unsigned long serviceKind, char *pcSend, unsigned short bufNum);
	/// RequetBufクラス削除(delete)
	void deleteRequestBuf();
	/// リクエストBuf／リクエスト格納配列用メモリ確保
	bool setMaxRequestCount(int count);
	/// リクエストBuf格納用
	CNSRequestBuf **p_RequestBuf;
	/// リクエスト格納用
	CNSRequest **p_Request;
	/// 格納配列の最大数
	int p_MaxCount;
public:
	/// コンストラクタ
	CFinsService():p_Request(NULL),p_RequestBuf(NULL),p_MaxCount(0){}
	/// デストラクタ
	virtual ~CFinsService(){}
};

/** @class
	@brief モニタ停止・開始自動制御
	通常モニタ、$SB/$SWモニタの停止と開始を実行する。
	コンストラクタで停止、デストラクタで開始を実行。
*/
class CAutoMonitorControler {
public:
	///コンストラクタ
	CAutoMonitorControler() : sbswRestartFlag(false){
		if (sbswMonitor.get()){  ///< $SB/$SWが停止している場合は制御しない
			sbswMonitor.set(false);
			sbswRestartFlag = true;
		}
		mngr.stopNomalMonitor();
	}
	///デストラクタ
	~CAutoMonitorControler(){
		if (sbswRestartFlag){
			sbswMonitor.set(true);
		}
		mngr.restartNomalMonitor();
	}
private:
	MonitorFlg sbswMonitor;
	CFinsRequestManager mngr;
	bool sbswRestartFlag;
};

#endif //___CFINS_SERVICE_H___


