/** @file
	@brief プロトコルレイヤ・GetMemoryMultiple送信要求コマンドクラス・宣言部
*/
#ifndef __CCIP_GETMEMORYMULTIPLE_REQUEST_H__
#define __CCIP_GETMEMORYMULTIPLE_REQUEST_H__ 

#include "nsconst.h"
#include "CCIPRequest.h"
#include "ccipcommon.h"
using namespace configdata;

/** @class
	@brief プロトコルレイヤ・CCIPGetMemoryMultipleRequest送信要求コマンドクラス・宣言部
*/
class CCIPGetMemoryMultipleRequest : public CCIPRequest {
public:
	/// コンストラクタ
	CCIPGetMemoryMultipleRequest();
	/// コンストラクタ
	CCIPGetMemoryMultipleRequest(CNSPort *_port);
	/// デストラクタ
	virtual ~CCIPGetMemoryMultipleRequest(){};

	/// ホスト情報の設定
	virtual void setHostInfo(PLCConfig& _plc){
		_plc.setFrameSize(_plc.getCIPFrameSize());
		CCIPRequest::setHostInfo(_plc);
	}
	/// 優先処理対象アドレスとそれ以外のアドレスのセット	
	virtual bool setOptimizedData(CBinBuff* priorInf, CBinBuff* nomalInf, CBinBuff* dwordInf);
	virtual bool call();
	virtual void clear();
	/// 書き込みデータをレスポンスバッファにセット
	virtual bool setWriteResponseData(BYTE buf[], const short data[], int dataNum){
		CIP_DEBUG_PRINT( "CCIPGetMemoryMultipleRequest::setWriteResponseData dataNum=%d\n", dataNum );
		return CCIPRequest::setWriteResponseData(buf, data, dataNum, channelData,type);
	}
	/// 書き込みデータ(Bit)をレスポンスバッファにセット
	virtual bool setWriteResponseBit(BYTE buf[], const short data[], int dataNum){
		CIP_DEBUG_PRINT( "CCIPGetMemoryMultipleRequest::setWriteResponseBit dataNum=%d\n", dataNum );
		return CCIPRequest::setWriteResponseBit(buf, data, dataNum, channelData, type);
	}

protected:	
	bool call(BYTE *recBuf, size_t recBufSize, int *recSize, BYTE* addrInf );

private:
	bool makeCmd( int nFrameSize, const BYTE* buf, int len );

private:
	const int size;   ///< レスポンスバッファのサイズ
	CBinBuff 	reserveFinsCmdData; ///< 送信したチャネルデータ(Optimize後)全Request(FINSフォーマットデータ)
	CBinBuff	reserveCmdDataPos; ///<reserveCmdDataの1Requestの開始位置(WORD単位)
	CBinBuff  	nowFinsCmdData; ///< 送信したチャネルデータ(Optimize後)
	CBinBuff 	nowCIPCmdData; ///< 送信したチャネルデータ(Optimize後)全Request(CIPフォーマットデータ)
};
#endif //__CCIP_GETMEMORYMULTIPLE_REQUEST_H__
