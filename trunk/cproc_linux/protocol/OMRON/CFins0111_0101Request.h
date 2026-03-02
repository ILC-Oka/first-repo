/** @file
	@brief プロトコルレイヤ・0111送信要求コマンドクラス・宣言部
*/
#ifndef __CFINS_0111_0101REQUEST_H__
#define __CFINS_0111_0101REQUEST_H__ 

#include "nsconst.h"
#include "CFinsRequest.h"
using namespace configdata;
/**
	0101コマンド解析用構造体
*/

typedef struct _Cmd0101Info{
	unsigned short cmdChnlCnt; ///< コマンドに入れる要素数(開始→終端の距離)
	unsigned short chnlCnt; ///< 読み出したいチャネル数
	const BYTE* data; ///< 開始アドレスが格納されているバッファのポインタ
}Cmd0101Info;

/** @clase
	@brief プロトコルレイヤ・0111送信要求コマンドクラス・宣言部
*/
class CFins0111_0101Request : public CFinsRequest {
public:
	/// コンストラクタ
	CFins0111_0101Request();
	/// コンストラクタ
	CFins0111_0101Request(CNSPort *_port);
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
	virtual ~CFins0111_0101Request(){};
	
private:
	bool send0111Command(const BYTE* command, int cmdSize);
	bool send0101Command(const BYTE* command, int cmdSize);
	bool commandSend(const BYTE* command, int commandSize, BYTE *recBuf, size_t recBufSize, int *recSize);
	
	//for Optimize
	int getDataInfoFor0101Cmd(CBinBuff* cmdInfoBuf, CBinBuff* otherData);
	bool makeCmd(Cmd0101Info *info, int infoCnt,CBinBuff* cmd0111Data, int orderSize);
	bool make0111Cmd(CBinBuff* cmd0111Data);
private:
	bool sendFlg;
};
#endif //__CFINS_0111_0101REQUEST_H__

