/** @file
	[NSV821C] 2009.07.31 Modbusビット読出し対応 新規作成 kajikawa
	@brief プロトコルレイヤ・0101送信要求コマンドクラス・宣言部
*/
#ifndef __CFINS_0101BITREQUEST_H__
#define __CFINS_0101BITREQUEST_H__ 
#include <stdio.h>
#include <string.h>
#include "../commonLib/Include/utl_win.h"
#include "../commonLib/Include/os9000_dummy.h"
#include "maui_dummy.h"
#include "finsgateway_dummy.h"
#include <limits.h>
#include "nsconst.h"
#include "CFinsRequest.h"

using namespace configdata;

/** @class
	@brief プロトコルレイヤ・0101送信要求コマンドクラス・宣言部
*/
class CFins0101BitRequest : public CFinsRequest {
public:
	/// コンストラクタ
	CFins0101BitRequest();
	/// コンストラクタ
	CFins0101BitRequest(CNSPort *_port);
	/// ホスト情報の設定
	virtual void setHostInfo(PLCConfig& _plc){
		_plc.setFrameSize(_plc.get0101BitFrameSize());
		CFinsRequest::setHostInfo(_plc);
	}
	/// コマンド作成
	virtual bool setOptimizedData(CBinBuff* priorInf, CBinBuff* nomalInf, CBinBuff* dwordInf);
	virtual bool call();
	virtual void clear();
	/// 書き込みデータをレスポンスバッファにセット
	virtual bool setWriteResponseData(BYTE buf[], const short data[], int dataNum)
	{
		//このクラスでは書込み処理は行わない
		return false;
	}
	/// 書き込みデータ(Bit)をレスポンスバッファにセット
	virtual bool setWriteResponseBit(BYTE buf[], const short data[], int dataNum)
	{
		//このクラスでは書込み処理は行わない
		return false;
	}
	/// デストラクタ
	virtual ~CFins0101BitRequest(){}
private:

	bool setNextData(const BYTE *_data, int offset);

	bool setNewData(const BYTE *_data);
	bool call(BYTE *recBuf, size_t recBufSize, int *recSize, BYTE* addrInf);
	bool makeCmd(const BYTE* _buP, int len, int cntSize);
private:
	WORD   setNum;   ///< 読み出し要素数
	CBinBuff  nowCmdData; ///< 送信したチャネルデータ(for Optimize)
};
#endif //__CFINS_0101BITREQUEST_H__
