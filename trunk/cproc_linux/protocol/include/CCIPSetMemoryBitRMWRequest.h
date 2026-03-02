/** @file
	@brief プロトコルレイヤ・CCIPSetMemoryBitRMWRequest(Read Modify Write)ブロック送信要求コマンドクラス・宣言部
*/
#ifndef __CCIP_SETMEMORYBITRMW_REQUEST_H__
#define __CCIP_SETMEMORYBITRMW_REQUEST_H__ 

#include "nsconst.h"
#include "CCIPRequest.h"
using namespace configdata;

/** @class
	@brief プロトコルレイヤ・CCIPSetMemoryBitRMWRequestブロック送信要求コマンドクラス・宣言部
*/
class CCIPSetMemoryBitRMWRequest : public CCIPRequest {
public:
	/// コンストラクタ
	CCIPSetMemoryBitRMWRequest();
	/// コンストラクタ
	CCIPSetMemoryBitRMWRequest(CNSPort *_port);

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

	/// デストラクタ
	virtual ~CCIPSetMemoryBitRMWRequest()
	{
		if( resObj != NULL )
		{
			delete resObj;
			resObj=NULL;
		}
	};

private:
	bool setStartData( BYTE *address);
	/// コマンドを作成する。
	int getCmdBuf( BYTE* _buf );

private:
	CNSResponseSetter*  resObj;  ///<応答解析用オブジェクトのポインタ
};

#endif //__CCIP_SETMEMORYBITRMW_REQUEST_H__
