/** @file
	@brief プロトコルレイヤ・CCIPSetVariableMultipleByAccessKeyRequestブロック送信要求コマンドクラス・宣言部
*/
#ifndef __CCIP_CCIPSETVARIABLEMULTIPLEBYACCESSKEY_BITREQUEST_H__
#define __CCIP_CCIPSETVARIABLEMULTIPLEBYACCESSKEY_BITREQUEST_H__ 

#include "nsconst.h"
#include "CCIPRequest.h"
using namespace configdata;

/** @class
	@brief プロトコルレイヤ・CCIPSetVariableMultipleByAccessKeyBitRequestブロック送信要求コマンドクラス・宣言部
*/
class CCIPSetVariableMultipleByAccessKeyBitRequest : public CCIPRequest {
public:
	/// コンストラクタ
	CCIPSetVariableMultipleByAccessKeyBitRequest();
	/// コンストラクタ
	CCIPSetVariableMultipleByAccessKeyBitRequest(CNSPort *_port);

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
	virtual ~CCIPSetVariableMultipleByAccessKeyBitRequest()
	{
		if( resObj != NULL )
		{
			delete resObj;
			resObj=NULL;
		}
	};

private:
	bool setStartData( BYTE *address, unsigned short wData, AddressDataType& regData);

private:
	CNSResponseSetter*  resObj;  ///<応答解析用オブジェクトのポインタ
	
	CBinBuff 	reserveAccessKeyData; ///< 送信したチャネルデータ(Optimize後)全Request(CIPフォーマットデータ)
	CBinBuff 	reserveAccessKeyDataPos;///<reserveAccessKeyDataの1Requestの開始位置(WORD単位)
};

#endif //__CCIP_CCIPSETVARIABLEMULTIPLEBYACCESSKEY_BITREQUEST_H__
