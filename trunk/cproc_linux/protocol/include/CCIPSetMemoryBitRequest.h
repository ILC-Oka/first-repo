/** @file
	@brief プロトコルレイヤ・ビット指定SetMemory送信要求コマンドクラス・宣言部
*/
#ifndef  __CCIP_SETMEMORYBIT_REQUEST_H__
#define  __CCIP_SETMEMORYBIT_REQUEST_H__


#include "nsconst.h"
#include "CCIPRequest.h"
using namespace configdata;

/** @class
	@brief プロトコルレイヤ・ビット指定SetMemory送信要求コマンドクラス・宣言部
*/
class CCIPSetMemoryBitRequest : public CCIPRequest {
public:
	/// コンストラクタ
	CCIPSetMemoryBitRequest();
	/// コンストラクタ
	CCIPSetMemoryBitRequest(CNSPort *_port);

	/// ホスト情報の設定
	virtual void setHostInfo(PLCConfig& _plc){
		_plc.setFrameSize(_plc.getCIPFrameSize());
		CCIPRequest::setHostInfo(_plc);
	}

	/// アドレス情報等コマンドのセット（キューセット前に呼び出される）
	virtual bool setData(const BYTE* _data, int len, AddressDataType& regData);
	/// コマンド送受信とレスポンスデータを渡す処理（キューセット後に呼び出される）
	virtual bool call();
	/// コマンドクリア（終了処理）
	virtual void clear();
	/// コマンドタイプの設定とレスポンスオブジェクトの生成(書き込みコマンド用)
	virtual void setCmdType(int _type){
		CNSRequest::setCmdType(_type);
		CCIPRequest::getWriteRespObj(&resObj, _type);
	}

	unsigned long getGapBit(const BYTE* src, const BYTE* dst){
		unsigned long srcAdd =  getAddressToBit(src);
		unsigned long dstAdd =  getAddressToBit(dst);
		return dstAdd - srcAdd;
	}

	/// 文字列アドレスとshort値に変換する(ビット換算値)
	unsigned long getAddressToBit(const BYTE* address){
		unsigned long parm;
		parm = (unsigned long)(address[1] << 12);
		parm += (unsigned long)(address[2] << 4 );
		parm += (unsigned long)address[3];
		return parm;
	}
	
	/// デストラクタ
	virtual ~CCIPSetMemoryBitRequest()
	{
		if( resObj != NULL )
		{
			delete resObj;
			resObj=NULL;
		}
	};

private:
	bool setStartData( BYTE *address, BYTE bData );
private:
	CNSResponseSetter*  resObj;  ///< レスポンス解析用オブジェクトのポインタ
};

#endif //__CCIP_SETMEMORYBIT_REQUEST_H__
