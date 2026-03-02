/** @file
	@brief TAG照合/アドレス変換用クラス・宣言部
*/
#ifndef ___TAG_SERVICE_H___
#define ___TAG_SERVICE_H___

#include "CFinsService.h"

#include "mes_common.h"
using namespace CprocMessage;

/** @class
	@brief TAG照合/アドレス変換用設定値取得クラス
	@param  psSend  [in] 受信バッファ
*/
class TagService : public CNSService{
public:
	/// コンストラクタ
	TagService():p_Request(NULL),p_RequestBuf(NULL),p_MaxCount(0){}
	/// デストラクタ
	virtual ~TagService(){}

private:
	virtual BYTE* decode(BYTE* _host,DecodeInf& inf){return NULL;};
	virtual BYTE* setDecodeData(DecodeInf& inf, int dataCount, BYTE* _data, CNSRequestBuf* request, bool& errorFlag ){return NULL;};
	virtual CNSRequestBuf* makeRequestBuf(unsigned long serviceKind, DecodeInf &decodeInf){	return NULL;};
	virtual bool setAdvanceData(){return true;};

	virtual int createRequestObj(unsigned long serviceKind);
	virtual bool sendError(int code, short host);
	virtual int exec(char *pcSend, unsigned long bufSize, unsigned long serviceKind);

	CNSRequestBuf* makeRequestBuf( short nHostNo );

protected:
	/// リクエストオブジェクト取得
	CNSRequestBuf* getRequestBuf( short nHostNo, CNSRequestBuf *reqBuf[], int maxCount);
	/// リクエストオブジェクト作成
	int createRequest(unsigned long serviceKind, CNSRequest *request[], CNSRequestBuf *reqBuf[], int maxCount);
	/// Request作成
	int makeRequest(unsigned long serviceKind, char *pcSend, unsigned short bufNum);
	void deleteRequestBuf();
	/// リクエストBuf／リクエスト格納配列用メモリ確保
	bool setMaxRequestCount(int count);

private:
	/// リクエストBuf格納用
	CNSRequestBuf **p_RequestBuf;
	/// リクエスト格納用
	CNSRequest **p_Request;
	/// 格納配列の最大数
	int p_MaxCount;
	
	CFinsRequestManager mngr; ///< リクエスト
};

#endif //___TAG_SERVICE_H___

