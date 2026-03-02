/** @file
	@brief プロトコルレイヤ・0111送信要求コマンドクラス・宣言部
*/
#ifndef __CFINS_EX0111_0101REQUEST_H__
#define __CFINS_EX0111_0101REQUEST_H__ 
#include <stdio.h>
#include <string.h>
#include "../commonLib/Include/utl_win.h"
#include "../commonLib/Include/os9000_dummy.h"
#include "maui_dummy.h"
#include "finsgateway_dummy.h"
#include <limits.h>
#include "nsconst.h"
#include "CFinsRequest.h"
#include "CFins0111_0101Request.h"
//#include "ProtocolCommon.h"

using namespace configdata;

/** @clase
	@brief プロトコルレイヤ・0111送信要求コマンドクラス・宣言部
*/
class CFinsEx0111_0101Request : public CFinsRequest {
public:
	/// コンストラクタ
	CFinsEx0111_0101Request();
	/// コンストラクタ
	CFinsEx0111_0101Request(CNSPort *_port);
	/// ホスト情報の設定
	virtual void setHostInfo(PLCConfig& _plc){
		//0111FrameSizeをセットすると、通信モード「標準」（0111Max設定値：0）の際に、
		//作成した0101コマンドをバッファに追加するCFinsRequest::addでエラーになるため0101FrameSizeをセットする
		_plc.setFrameSize(_plc.get0101FrameSize());
		CFinsRequest::setHostInfo(_plc);
	}
	/// 優先処理対象アドレスとそれ以外のアドレスのセット	
	virtual bool setOptimizedData(CBinBuff* priorInf, CBinBuff* nomalInf, CBinBuff* dwordInf);
	
	virtual bool call();
	virtual void clear();

	/// デストラクタ
	virtual ~CFinsEx0111_0101Request(){};
	
private:
	bool sendEx0111Command(const BYTE* command, int cmdSize);
	bool sendEx0101Command(const BYTE* command, int cmdSize);
	bool commandSend(const BYTE* command, int commandSize, BYTE *recBuf, size_t recBufSize, int *recSize);
	
	//for Optimize
	int getDataInfoForEx0101Cmd(CBinBuff* cmdInfoBuf, CBinBuff* otherData);
	bool makeCmd(Cmd0101Info *info, int infoCnt,CBinBuff* cmdEx0111Data, int orderSize);
	bool makeEx0111Cmd(CBinBuff* cmdEx0111Data);
	
	/// 文字列アドレスをshort値に変換する
	unsigned short getAddressToShort(const BYTE* address){
		unsigned short parm;
		parm = (unsigned short)(address[3] << 8);
		parm += (unsigned short)address[4];
		return parm;
	}
	
	/// アドレス値にoffset値を加算
	void getNextAddress(BYTE* address,int offset){
		if( offset == 0 ) return;
		unsigned short parm = getAddressToShort(address);
		parm += offset;
		address[3] = (parm >> 8) & 0xff;
		address[4] = parm & 0xff;
	}
	/// アドレスの差を取得する(チャネル単位)
	unsigned short getGap(const BYTE* src, const BYTE* dst){
		unsigned short srcAdd =  getAddressToShort(src);
		unsigned short dstAdd =  getAddressToShort(dst);
		ASSERT(dstAdd >= srcAdd);
		return dstAdd - srcAdd;
	}
private:
	bool sendFlg;
};
#endif //__CFINS_0111_0101REQUEST_H__

