/** @file
	@brief マクロ用・0104送信要求コマンドクラス・宣言部
*/
#ifndef __CMACRO_SIEMENS0104REQUEST_H__
#define __CMACRO_SIEMENS0104REQUEST_H__ 
#include <stdio.h>
#include <string.h>
#include "../commonLib/Include/utl_win.h"
#include "../commonLib/Include/os9000_dummy.h"
#include "maui_dummy.h"
#include "finsgateway_dummy.h"
#include <limits.h>
#include "nsconst.h"
#include "CFinsRequest.h"

/** @class
	@brief マクロ用・0104送信要求コマンドクラス・宣言部
*/
class CMacroSiemens0104Request : public CFinsRequest {
public:
	CMacroSiemens0104Request();
	CMacroSiemens0104Request(CNSPort *_port);
	/// ホスト情報の設定
	virtual void setHostInfo(PLCConfig& _plc){
		_plc.setFrameSize(MAX_DATA_NUM);
		CFinsRequest::setHostInfo(_plc);
	}
	/// 優先処理対象アドレスとそれ以外のアドレスのセット
	virtual bool setOptimizedData(CBinBuff* priorInf, CBinBuff* nomalInf, CBinBuff* dwordInf);
	/// アドレス情報のセット
	virtual bool setData(const BYTE* _data, int len, AddressDataType& regData);
	/// コマンド送受信の実行
	virtual bool call();
	/// コマンドクリア
	virtual void clear();

// 2006.02.01	[NSV660]マルチベンダ対応(Siemens)
// Gap取得処理をシーメンス用にカスタマイズ
	/// 文字列アドレスとshort値に変換する
	unsigned short getAddressToShort(const BYTE* address){
		unsigned short parm;
		parm = (unsigned short)(address[3] << 8);
		parm += (unsigned short)address[4];
		return parm;
	}
	/// アドレス値にoffset値を加算したアドレスを文字列に変換する
	virtual void getNextAddress(BYTE* address,int offset){
		if( offset == 0 ) return;
		unsigned short parm = getAddressToShort(address);
		parm += offset;
		address[3] = (parm >> 8) & 0xff;
		address[4] = parm & 0xff;
	}
	/// アドレスの差を取得する(チャネル単位)
	virtual unsigned short getGap(const BYTE* src, const BYTE* dst){
		unsigned short srcAdd =  getAddressToShort(src);
		unsigned short dstAdd =  getAddressToShort(dst);
		return dstAdd - srcAdd;
	}

	virtual ~CMacroSiemens0104Request(){}
private:

};
#endif //__CMACRO_SIEMENS0104REQUEST_H__
