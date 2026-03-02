/** @file
	@brief プロトコルレイヤ・0111送信要求コマンドクラス・宣言部
*/
#ifndef __CFINS_0111REQUEST_H__
#define __CFINS_0111REQUEST_H__ 

#include "nsconst.h"
#include "CFinsRequest.h"
using namespace configdata;

/** @clase
	@brief プロトコルレイヤ・0111送信要求コマンドクラス・宣言部
*/
class CFins0111Request : public CFinsRequest {
public:
	/// コンストラクタ
	CFins0111Request();
	/// コンストラクタ
	CFins0111Request(CNSPort *_port);
	/// ホスト情報の設定
	virtual void setHostInfo(PLCConfig& _plc){
		_plc.setFrameSize(_plc.get0111FrameSize());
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
	virtual ~CFins0111Request(){};
private:
	bool call(BYTE *recBuf, size_t recBufSize, int *recSize);
	bool sendCommand(int *recSize, BYTE* recBuf);
	bool makeCmd(const BYTE* buf, int len, int frameSize);
private:
	bool   sendFlg;  ///< QQ登録有効/無効判定フラグ
	CBinBuff  nowCmdData; ///< 送信したチャネルデータ

};
#endif //__CFINS_0111REQUEST_H__
