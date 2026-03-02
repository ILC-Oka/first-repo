/** @file
	@brief デバイスレイヤ・コマンド作成用バッファクラス・宣言部
*/
#ifndef  __CCIP_NEX_REQUEST_BUF_H__
#define  __CCIP_NEX_REQUEST_BUF_H__

#include "CNSRequestBuf.h"

/** @class
	@brief デバイスレイヤ・コマンド作成用バッファクラス
	通常モニタデータセット時使用
*/
class CCIPNEXRequestBuf : public CNSRequestBuf {
public:
	/// コンストラクタ
	CCIPNEXRequestBuf(){
		preRegAddress = NULL;
		dwordAddress = NULL;
	}
	CCIPNEXRequestBuf(int cmdFormat, int serialFlg):CNSRequestBuf(cmdFormat, serialFlg){
		preRegAddress = NULL;
		dwordAddress = NULL;
	}
	/// 送信コマンド情報のセット
	virtual bool setData(unsigned short _id, const BYTE *_data, short typeLen);

	///登録アドレス情報の取得(データ長)
	virtual int getDataLen(){return regAddressData.getLen();};
	///登録アドレス情報の取得(データ)
	virtual const BYTE* getDataBuf(){return regAddressData.getBuffer();};
	///登録アドレス情報の取得
	virtual AddressDataType& getRegAddressInfo(){return type;};
	/// 優先処理対象用バッファの取得
	virtual CBinBuff* getPriorAddressBuf();
	/// 優先処理以外のバッファの取得
	virtual CBinBuff* getNomarlAddressBuf();
	/// 2ワード扱いのデータバッファ取得
	virtual CBinBuff* getDwordAddressBuf();

	/// デストラクタ
	virtual ~CCIPNEXRequestBuf(){

	}
private:

};

#endif //__CCIP_NEX_REQUEST_BUF_H__

