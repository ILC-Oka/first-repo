/** @file
	@brief プロトコルレイヤ・0104送信要求コマンドクラス・宣言部
*/
#ifndef __CFINS_SIEMENS0104REQUEST_H__
#define __CFINS_SIEMENS0104REQUEST_H__ 

#include "nsconst.h"
#include "CFinsRequest.h"
using namespace configdata;

/** @class
	@brief プロトコルレイヤ・0104送信要求コマンドクラス・宣言部
*/
class CFinsSiemens0104Request : public CFinsRequest {
public:
	/// コンストラクタ
	CFinsSiemens0104Request();
	/// コンストラクタ
	CFinsSiemens0104Request(CNSPort *_port);
	/// ホスト情報の設定
	virtual void setHostInfo(PLCConfig& _plc){
		_plc.setFrameSize(_plc.get0104FrameSize());
		CFinsRequest::setHostInfo(_plc);
	}
	/// 優先処理対象アドレスとそれ以外のアドレスのセット	
	virtual bool setOptimizedData(CBinBuff* priorInf, CBinBuff* nomalInf, CBinBuff* dwordInf);
	virtual bool call();
	virtual void clear();
	/// 書き込みデータをレスポンスバッファにセット
	virtual bool setWriteResponseData(BYTE buf[], const short data[], int dataNum)
	{
		return CFinsRequest::setWriteResponseData(buf, data, dataNum, channelData,type);
	}
	/// 書き込みデータ(Bit)をレスポンスバッファにセット
	virtual bool setWriteResponseBit(BYTE buf[], const short data[], int dataNum)
	{
		return CFinsRequest::setWriteResponseBit(buf, data, dataNum, channelData,type);
	}
	/// デストラクタ
	virtual ~CFinsSiemens0104Request(){};
private:
	bool call(BYTE *recBuf, size_t recBufSize, int *recSize);
	bool makeCmd(const BYTE* buf, int len, int frameSize);
private:
	const int size;   ///< レスポンスバッファのサイズ
	CBinBuff  nowCmdData; ///< 送信したチャネルデータ
};
#endif //__CFINS_SIEMENS0104REQUEST_H__
