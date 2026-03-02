/** @file
	@brief プロトコルレイヤ・Identity送信要求コマンドクラス・宣言部
*/
#ifndef __CCIP_IDENTITY_REQUEST_H__
#define __CCIP_IDENTITY_REQUEST_H__ 

#include "nsconst.h"
#include "CCIPRequest.h"
#include "ccipcommon.h"
using namespace configdata;

#define IDENTITYREQUEST_NORMAL	0
#define IDENTITYREQUEST_PRIOR	1

/** @class
	@brief プロトコルレイヤ・CCIPIdentityRequest送信要求コマンドクラス・宣言部
*/
class CCIPIdentityRequest : public CCIPRequest {
public:
	/// コンストラクタ
	CCIPIdentityRequest( int _mode );
	/// コンストラクタ
	CCIPIdentityRequest( CNSPort *_port , int _mode );
	/// デストラクタ
	virtual ~CCIPIdentityRequest(){};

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
		return 0;
	}
	/// 書き込みデータ(Bit)をレスポンスバッファにセット
	virtual bool setWriteResponseBit(BYTE buf[], const short data[], int dataNum){
		return 0;
	}

protected:	
	bool call(BYTE *recBuf, size_t recBufSize, int *recSize );

private:
	bool makeCmd( int nFrameSize );

private:
	const int size;   ///< レスポンスバッファのサイズ
	int   mode;		  ///normal,prior
};
#endif //__CCIP_IDENTITY_REQUEST_H__
