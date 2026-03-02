/** @file
	@brief プロトコルレイヤ・GetVariableMultipleByAccessKey送信要求コマンドクラス・宣言部
*/
#ifndef __CCIP_CCIPGETVARIABLEMULTIPLEBYACCESSKEY_REQUEST_H__
#define __CCIP_CCIPGETVARIABLEMULTIPLEBYACCESSKEY_REQUEST_H__ 

#include "nsconst.h"
#include "CCIPRequest.h"
#include "ccipcommon.h"
using namespace configdata;

/** @class
	@brief プロトコルレイヤ・CCIPGetVariableMultipleByAccessKeyRequest送信要求コマンドクラス・宣言部
*/
class CCIPGetVariableMultipleByAccessKeyRequest : public CCIPRequest {
public:
	/// コンストラクタ
	CCIPGetVariableMultipleByAccessKeyRequest();
	/// コンストラクタ
	CCIPGetVariableMultipleByAccessKeyRequest(CNSPort *_port);
	/// デストラクタ
	virtual ~CCIPGetVariableMultipleByAccessKeyRequest(){};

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
		CIP_DEBUG_PRINT( "CCIPGetVariableMultipleByAccessKeyRequest::setWriteResponseData dataNum=%d\n", dataNum );
		return CCIPRequest::setWriteResponseData(buf, data, dataNum, channelData,type);
	}
	/// 書き込みデータ(Bit)をレスポンスバッファにセット
	virtual bool setWriteResponseBit(BYTE buf[], const short data[], int dataNum){
		CIP_DEBUG_PRINT( "CCIPGetVariableMultipleByAccessKeyRequest::setWriteResponseBit dataNum=%d\n", dataNum );
		return CCIPRequest::setWriteResponseBit(buf, data, dataNum, channelData, type);
	}

protected:	
	bool call(BYTE *recBuf, size_t recBufSize, int *recSize, BYTE* addrInf );

private:
	bool makeCmd( int nFrameSize, const BYTE* buf, int len );

private:
	const int size;   ///< レスポンスバッファのサイズ
	CBinBuff 	reserveFinsCmdData; ///< 送信したチャネルデータ(Optimize後)全Request(FINSフォーマットデータ)
	CBinBuff 	reserveCIPCmdDataType; ///< 送信したチャネルデータの全型情報
	CBinBuff	reserveCmdDataPos; ///<reserveCmdDataの1Requestの開始位置(WORD単位)
	CBinBuff	reserveCmdDataPosPack; ///<reserveCmdDataの1Requestの開始位置(パック単位)
	CBinBuff 	reserveCIPBOOLChk; ///< BOOL型のレスポンスデータの全補正情報
	CBinBuff  	nowFinsCmdData; ///< 送信したチャネルデータ(Optimize後)
	CBinBuff 	nowCIPCmdDataType; ///< 送信したチャネルデータの型情報

public:
	CBinBuff 	nowSendCIPCmd; ///< 送信したコマンド
	CBinBuff 	nowCIPBOOLChk; ///< BOOL型のレスポンスデータの補正情報
};
#endif //__CCIP_CCIPGETVARIABLEMULTIPLEBYACCESSKEY_REQUEST_H__
